% [Alien pure view (erlang) | 126 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_gtyp_absorb_opaque_deep/2, xa_gtyp_absorb_opaque_loop/4, xa_gtyp_tp_fmt_name/1, xa_gtyp_tp_root_name/1, xa_gtyp_nom_pid_p/2, xa_gtyp_with_pid_noms/2, xa_gtyp_pid_noms/2, xa_gtyp_pid_fix/2, xa_gtyp_pid_pass/4, xa_gtyp_nom_fn_p/2, xa_gtyp_with_fn_noms/2, xa_gtyp_fn_noms/2, xa_gtyp_fn_fix/2, xa_gtyp_fn_pass/4, xa_gtyp_any_fn_p/2, xa_gtyp_type_has_fn_loop/2, xa_gtyp_type_has_fn_p/2, xa_gtyp_nom_nt_p/2, xa_gtyp_with_nt_noms/2, xa_gtyp_nt_noms/2, xa_gtyp_nt_fix/3, xa_gtyp_nt_pass/5, xa_gtyp_any_nt_p/2, xa_gtyp_type_has_nt_loop/3, xa_gtyp_type_has_nt_p/3, xa_gtyp_any_nt_subst_p/3, xa_gtyp_strict_nt_split_p/3, xa_gtyp_strict_any_nt_p/2, xa_gtyp_strict_keep_val_p/2, xa_gtyp_strict_any_keep_p/2, xa_gtyp_pair_list_kvs/4, xa_gtyp_map_from_pairs_hlist/3, xa_gtyp_join_strs_strict/3, xa_gtyp_tp_ref_kind/1, xa_gtyp_tp_derive_id/2, xa_gtyp_tp_elem/2, xa_gtyp_tp_derived/3, xa_gtyp_tp_scalar_ref_p/1, xa_gtyp_tp_poly_ref_p/1, xa_gtyp_tp_closed_join_p/1, xa_gtyp_tp_poly_view/3, xa_gtyp_join_fn/7, xa_gtyp_struct_tp_safe_loop/5, xa_gtyp_struct_tp_narrow_ok_p/3, xa_gtyp_tp_pred_kind/1, xa_gtyp_strict_pid_fix/5, xa_gtyp_any_typed_pid_p/2, xa_gtyp_deref_last_uv/2, xa_gtyp_push_or_compat_loop/4, xa_gtyp_push_or_pairs_loop/4, xa_gtyp_strict_pid_rebind_loop/4, xa_gtyp_strict_pid_or_erased_p/4, xa_gtyp_strict_pid_bare_erasure_loop/3, xa_gtyp_strict_pid_chk_erasure/5, xa_gtyp_has_inv_container_loop/2, xa_gtyp_has_inv_container_p/2, xa_gtyp_partition_inv_args/7, xa_gtyp_type_has_typed_pid_loop/2, xa_gtyp_type_has_bare_pid_loop/2, xa_gtyp_type_has_bare_pid_p/2, xa_gtyp_type_has_typed_pid_p/2, xa_gtyp_type_has_tp_loop/2, xa_gtyp_type_has_tp_p/2, xa_gtyp_strict_pid_merge2/5, xa_gtyp_bare_pid_p/1, xa_gtyp_pid_gradual_pair_p/2, xa_gtyp_pid_strict_join/2, xa_gtyp_eval_vecref_slot/10, xa_gtyp_append_join_strict/3, xa_gtyp_append_strict_elems/4, xa_gtyp_repeat_val/3, xa_gtyp_drop_n/2, xa_gtyp_eval_exprs/5, xa_gtyp_apply_peel_pairs/4, xa_gtyp_apply_args/6, xa_gtyp_apply_args_opt/7, xa_gtyp_apply_known_empty_p/5, xa_gtyp_proper_list_tail_all_p/4, xa_gtyp_proper_list_tail_ok_p/4, xa_gtyp_chk_apply_tail/4, xa_gtyp_chk_xatry_thunk/3, xa_gtyp_chk_append_args/3, xa_gtyp_any_nil_p/2, xa_gtyp_apply_strict_pos/7, xa_gtyp_eval_apply_like/6, xa_gtyp_strict_fold_acc_join/4, xa_gtyp_rec_val_type/3, xa_gtyp_merge_slot_closed/4, xa_gtyp_rec_merge_map/4, xa_gtyp_vecset_tuple_dyn/5, xa_gtyp_vecref_het_dyn/3, xa_gtyp_vecref_nom_dyn/5, xa_gtyp_any_tp_p/2, xa_gtyp_nom_struct_or_adt_p/1, xa_gtyp_close_or_join/3, xa_gtyp_adt_const_slot/6, xa_gtyp_hlist_elem/3, xa_gtyp_pair_spine/3, xa_gtyp_pair_nth_step/4, xa_gtyp_pair_elems/3, xa_gtyp_pair_nth/4, xa_gtyp_reverse_pair/3, xa_gtyp_seq_list_elem/3, xa_gtyp_eval_assoc_member/4, xa_gtyp_tuple_getor_dyn/6, xa_gtyp_xatry_ret/3, xa_gtyp_cont_at_12/5, xa_gtyp_hlist_car_res/4, xa_gtyp_hlist_cdr_keep_p/3, xa_gtrec_common_type_close/2, xa_gtrec_common_type_loop/3, xa_gtyp_vecset_het_arm/6, xa_gtyp_eval_vecref_or/9, xa_gtyp_eval_vecref_or_loop/8, xa_gtyp_eval_vecset_or/6, xa_gtyp_eval_vecset_or_loop/7, xa_gtyp_eval_vecref_tuple/6, xa_gtyp_eval_vecset_tuple/7, xa_gtyp_quoted_struct_tag/1, xa_gtyp_quoted_sym_tag/1, xa_gtyp_slot0_var/3, xa_gtyp_tuple_tag_may_p/3, xa_gtyp_narrow_tuple_tag_ms/4, xa_gtyp_narrow_struct_tag_env/5]).

%% Binds every unbound unification variable inside expected type `t2` to a fresh unforgeable opaque rigid type
%% `("tp" (nil . "#ap:<gid>"))` rather than gradual `any`, so a `--strict-types` `apply` mismatch on a rigid or
%% heterogeneous argument never erases the callee's return type into `any` and never collides with user names.
xa_gtyp_absorb_opaque_deep(T2, Dyn) ->
    xa_gtyp_absorb_opaque_loop([T2], al_car(Dyn), al_cdr(Dyn), 0).

%% Worker of `xa-gtyp-absorb-opaque-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes).
xa_gtyp_absorb_opaque_loop(Stk, Subst, Gid, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Subst, Gid);
        false ->
            _C = xa_gtyp_size_chk(N, (4 * xa_gtyp_size_lim())),
            T0 = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case al_null((is_list(T0) andalso T0 =/= [])) of
                true -> xa_gtyp_absorb_opaque_loop(Rem, Subst, Gid, (N + 1));
                false -> case (al_car(T0) =:= "uv") of
                    true -> xa_gtyp_absorb_opaque_loop(
                        Rem,
                        xa_avl_put(xa_gtyp_uv_key(al_nth(1, T0)), ["tp", al_cons(nil, ("#ap:" ++ al_str(Gid)))], Subst),
                        (Gid + 1),
                        (N + 1)
                    );
                    false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                        true -> Lits = xa_nth_safe(3, T0),
                        xa_gtyp_absorb_opaque_loop(
                            xa_rev_prepend(
                                al_nth(2, T0),
                                case (is_list(Lits) andalso Lits =/= []) of
                                    true -> xa_rev_prepend(Lits, Rem);
                                    false -> Rem
                                end
                            ),
                            Subst,
                            Gid,
                            (N + 1)
                        );
                        false -> case (al_car(T0) =:= "fn") of
                            true -> xa_gtyp_absorb_opaque_loop(
                                al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)),
                                Subst,
                                Gid,
                                (N + 1)
                            );
                            false -> case (al_car(T0) =:= "h") of
                                true -> Lits_1 = xa_nth_safe(2, T0),
                                xa_gtyp_absorb_opaque_loop(
                                    case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                        true -> xa_rev_prepend(Lits_1, Rem);
                                        false -> Rem
                                    end,
                                    Subst,
                                    Gid,
                                    (N + 1)
                                );
                                false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                    true -> xa_gtyp_absorb_opaque_loop(xa_rev_prepend(al_nth(1, T0), Rem), Subst, Gid, (N + 1));
                                    false -> case (al_car(T0) =:= "?") of
                                        true -> xa_gtyp_absorb_opaque_loop(al_cons(al_nth(1, T0), Rem), Subst, Gid, (N + 1));
                                        false -> case (al_car(T0) =:= "u") of
                                            true -> xa_gtyp_absorb_opaque_loop([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], Subst, Gid, (N + 1));
                                            false -> case (al_car(T0) =:= "vn") of
                                                true -> xa_gtyp_absorb_opaque_loop(al_cons(al_nth(2, T0), Rem), Subst, Gid, (N + 1));
                                                false -> xa_gtyp_absorb_opaque_loop(Rem, Subst, Gid, (N + 1))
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

%% Formats a rigid `"tp"` identifier: user names are strings, while derived opaque identifiers are `(root . path)` pairs
%% rendered in angle brackets (`<a#0>`, `<#ap:2>`) so diagnostics never visually alias user type-parameter names.
xa_gtyp_tp_fmt_name(Nm) ->
    case is_list(Nm) of
        true -> Nm;
        false -> case (is_list(Nm) andalso Nm =/= []) of
            true -> ("<" ++ (case is_list(al_car(Nm)) of
    true -> (al_car(Nm) ++ al_cdr(Nm));
    false -> al_cdr(Nm)
end ++ ">"));
            false -> "?"
        end
    end.

%% Extracts the root user type-parameter name from a rigid `"tp"` identifier (`("a" . "#0#v")` -> `"a"`, `"a"` -> `"a"`),
%% so effect-carrying marks in `" ?efftp"` apply to values unpacked from a refined rigid type parameter.
xa_gtyp_tp_root_name(Nm) ->
    case (is_list(Nm) andalso Nm =/= []) of
        true -> case is_list(al_car(Nm)) of
            true -> al_car(Nm);
            false -> ""
        end;
        false -> case is_list(Nm) of
            true -> Nm;
            false -> ""
        end
    end.

%% True when `t0` names a user struct or ADT in `" ?pidnoms"` whose declared fields transitively carry a typed `(pid M)`.
xa_gtyp_nom_pid_p(T0, Subst) ->
    Tbl = case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(" ?pidnoms", Subst, nil)
    end,
    case (not (Tbl =:= nil orelse Tbl =:= [])) of
        true ->
            begin
                Nm = xa_gtyp_claim_nom_name(T0),
                ((not (Nm =:= nil orelse Nm =:= [])) andalso (not al_null(maps:get(Nm, Tbl, nil))))
            end;
        false -> nil
    end.

%% `st0` with its typed-pid nominal table (`xa-gtyp-pid-noms` over `keys`) stored under `" ?pidnoms"` when non-empty.
xa_gtyp_with_pid_noms(Keys, St0) ->
    Tbl = xa_gtyp_pid_noms(Keys, St0),
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> St0;
        false -> al_put(St0, " ?pidnoms", Tbl)
    end.

%% Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a typed `(pid M)`.
xa_gtyp_pid_noms(Keys, St0) ->
    Decls = xa_gtyp_claim_decls(Keys, St0, nil),
    case (Decls =:= nil orelse Decls =:= []) of
        true -> nil;
        false -> xa_gtyp_pid_fix(Decls, nil)
    end.

%% Fixpoint loop of `xa-gtyp-pid-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
xa_gtyp_pid_fix(Decls, Tbl) ->
    R = xa_gtyp_pid_pass(Decls, Tbl, nil, nil),
    case al_truthy(al_nth(0, R)) of
        true -> xa_gtyp_pid_fix(al_nth(2, R), al_nth(1, R));
        false -> Tbl
    end.

%% One pass of `xa-gtyp-pid-fix`, returning `(moved-p tbl pending)`.
xa_gtyp_pid_pass(Decls, Tbl, Moved, Pend) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> [Moved, Tbl, Pend];
        false ->
            D = al_car(Decls),
            S0 = xa_avl_put(" ?pidnoms", Tbl, nil),
            case al_truthy(xa_gtyp_any_typed_pid_p(al_cdr(D), S0)) of
                true -> xa_gtyp_pid_pass(al_cdr(Decls), xa_avl_put(al_car(D), true, Tbl), true, Pend);
                false -> xa_gtyp_pid_pass(al_cdr(Decls), Tbl, Moved, al_cons(D, Pend))
            end
    end.

%% True when `t0` names a user struct or ADT in `" ?fnnoms"` whose declared fields transitively carry a function type.
xa_gtyp_nom_fn_p(T0, Subst) ->
    Tbl = case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(" ?fnnoms", Subst, nil)
    end,
    case (not (Tbl =:= nil orelse Tbl =:= [])) of
        true ->
            begin
                Nm = xa_gtyp_claim_nom_name(T0),
                ((not (Nm =:= nil orelse Nm =:= [])) andalso (not al_null(maps:get(Nm, Tbl, nil))))
            end;
        false -> nil
    end.

%% `st0` with its function-carrying nominal table (`xa-gtyp-fn-noms` over `keys`) stored under `" ?fnnoms"` when non-empty.
xa_gtyp_with_fn_noms(Keys, St0) ->
    Tbl = xa_gtyp_fn_noms(Keys, St0),
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> St0;
        false -> al_put(St0, " ?fnnoms", Tbl)
    end.

%% Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a `fn` type.
xa_gtyp_fn_noms(Keys, St0) ->
    Decls = xa_gtyp_claim_decls(Keys, St0, nil),
    case (Decls =:= nil orelse Decls =:= []) of
        true -> nil;
        false -> xa_gtyp_fn_fix(Decls, nil)
    end.

%% Fixpoint loop of `xa-gtyp-fn-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
xa_gtyp_fn_fix(Decls, Tbl) ->
    R = xa_gtyp_fn_pass(Decls, Tbl, nil, nil),
    case al_truthy(al_nth(0, R)) of
        true -> xa_gtyp_fn_fix(al_nth(2, R), al_nth(1, R));
        false -> Tbl
    end.

%% One pass of `xa-gtyp-fn-fix`, returning `(moved-p tbl pending)`.
xa_gtyp_fn_pass(Decls, Tbl, Moved, Pend) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> [Moved, Tbl, Pend];
        false ->
            D = al_car(Decls),
            S0 = xa_avl_put(" ?fnnoms", Tbl, nil),
            case al_truthy(xa_gtyp_any_fn_p(al_cdr(D), S0)) of
                true -> xa_gtyp_fn_pass(al_cdr(Decls), xa_avl_put(al_car(D), true, Tbl), true, Pend);
                false -> xa_gtyp_fn_pass(al_cdr(Decls), Tbl, Moved, al_cons(D, Pend))
            end
    end.

%% True when any type term in `ts` contains a function type (directly or inside a nominal's fields).
xa_gtyp_any_fn_p(Ts, Subst) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_type_has_fn_p(al_car(Ts), Subst)) of
            true -> true;
            false -> xa_gtyp_any_fn_p(al_cdr(Ts), Subst)
        end
    end.

%% Explicit-stack walk testing whether any dereferenced node of a type term is a function type or a nominal carrying one.
xa_gtyp_type_has_fn_loop(Stk, Subst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case (D =:= nil orelse D =:= []) of
                true -> xa_gtyp_type_has_fn_loop(Rem, Subst);
                false -> case is_list(D) of
                    true -> case al_truthy(xa_gtyp_nom_fn_p(D, Subst)) of
                        true -> true;
                        false -> xa_gtyp_type_has_fn_loop(Rem, Subst)
                    end;
                    false -> case (not (is_list(D) andalso D =/= [])) of
                        true -> xa_gtyp_type_has_fn_loop(Rem, Subst);
                        false -> case (al_car(D) =:= "fn") of
                            true -> true;
                            false -> case ((al_car(D) =:= "g") orelse (al_car(D) =:= "m")) of
                                true -> case al_truthy(xa_gtyp_nom_fn_p(D, Subst)) of
                                    true -> true;
                                    false ->
                                        S1 = xa_rev_prepend(al_nth(2, D), Rem),
                                        Lits = xa_nth_safe(3, D),
                                        S2 = case (is_list(Lits) andalso Lits =/= []) of
                                            true -> xa_rev_prepend(Lits, S1);
                                            false -> S1
                                        end,
                                        xa_gtyp_type_has_fn_loop(S2, Subst)
                                end;
                                false -> case (al_car(D) =:= "h") of
                                    true -> Lits_1 = xa_nth_safe(2, D),
                                    xa_gtyp_type_has_fn_loop(
                                        case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                            true -> xa_rev_prepend(Lits_1, Rem);
                                            false -> Rem
                                        end,
                                        Subst
                                    );
                                    false -> case ((al_car(D) =:= "?") andalso al_pairp(al_cdr(D))) of
                                        true -> xa_gtyp_type_has_fn_loop(al_cons(al_nth(1, D), Rem), Subst);
                                        false -> case al_truthy(xa_gtyp_or_p(D)) of
                                            true -> xa_gtyp_type_has_fn_loop(xa_rev_prepend(al_nth(1, D), Rem), Subst);
                                            false -> case al_truthy(xa_gtyp_vn_p(D)) of
                                                true -> xa_gtyp_type_has_fn_loop(al_cons(al_nth(2, D), Rem), Subst);
                                                false -> case ((al_car(D) =:= "u") andalso al_pairp(al_cdr(al_cdr(D)))) of
                                                    true -> xa_gtyp_type_has_fn_loop([al_nth(1, D) | al_cons(al_nth(2, D), Rem)], Subst);
                                                    false -> case ((al_car(D) =:= "values") andalso al_pairp(al_cdr(D))) of
                                                        true -> xa_gtyp_type_has_fn_loop(xa_rev_prepend(al_nth(1, D), Rem), Subst);
                                                        false -> xa_gtyp_type_has_fn_loop(Rem, Subst)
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

%% True iff type term `t0` contains a `fn` type directly or inside a container or user nominal's declared fields.
xa_gtyp_type_has_fn_p(T0, Subst) ->
    D = xa_gtyp_deref(T0, Subst),
    case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> case is_list(D) of
            true -> xa_gtyp_nom_fn_p(D, Subst);
            false -> case (not (is_list(D) andalso D =/= [])) of
                true -> nil;
                false -> xa_gtyp_type_has_fn_loop([D], Subst)
            end
        end
    end.

%% True when `t0` names a user struct or ADT in `" ?ntnoms"` whose declared fields transitively carry a newtype.
xa_gtyp_nom_nt_p(T0, St0) ->
    Tbl = case (St0 =:= nil orelse St0 =:= []) of
        true -> nil;
        false -> xa_sb_get_val(" ?ntnoms", St0)
    end,
    case (not (Tbl =:= nil orelse Tbl =:= [])) of
        true ->
            begin
                Nm = xa_gtyp_claim_nom_name(T0),
                ((not (Nm =:= nil orelse Nm =:= [])) andalso (not al_null(maps:get(Nm, Tbl, nil))))
            end;
        false -> nil
    end.

%% `st0` with its newtype-carrying nominal table (`xa-gtyp-nt-noms` over `keys`) stored under `" ?ntnoms"` when non-empty.
xa_gtyp_with_nt_noms(Keys, St0) ->
    case al_null(xa_nte_needed_p(St0)) of
        true -> St0;
        false ->
            Tbl = xa_gtyp_nt_noms(Keys, St0),
            case (Tbl =:= nil orelse Tbl =:= []) of
                true -> St0;
                false -> al_put(St0, " ?ntnoms", Tbl)
            end
    end.

%% Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a nominal newtype.
xa_gtyp_nt_noms(Keys, St0) ->
    Decls = xa_gtyp_claim_decls(Keys, St0, nil),
    case (Decls =:= nil orelse Decls =:= []) of
        true -> nil;
        false -> xa_gtyp_nt_fix(Decls, nil, St0)
    end.

%% Fixpoint loop of `xa-gtyp-nt-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
xa_gtyp_nt_fix(Decls, Tbl, St0) ->
    R = xa_gtyp_nt_pass(Decls, Tbl, St0, nil, nil),
    case al_truthy(al_nth(0, R)) of
        true -> xa_gtyp_nt_fix(al_nth(2, R), al_nth(1, R), St0);
        false -> Tbl
    end.

%% One pass of `xa-gtyp-nt-fix`, returning `(moved-p tbl pending)`.
xa_gtyp_nt_pass(Decls, Tbl, St0, Moved, Pend) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> [Moved, Tbl, Pend];
        false ->
            D = al_car(Decls),
            St1 = case (Tbl =:= nil orelse Tbl =:= []) of
                true -> St0;
                false -> al_put(St0, " ?ntnoms", Tbl)
            end,
            case al_truthy(xa_gtyp_any_nt_p(al_cdr(D), St1)) of
                true -> xa_gtyp_nt_pass(al_cdr(Decls), xa_avl_put(al_car(D), true, Tbl), St0, true, Pend);
                false -> xa_gtyp_nt_pass(al_cdr(Decls), Tbl, St0, Moved, al_cons(D, Pend))
            end
    end.

%% True when any type term in `ts` contains a nominal newtype (directly or inside a nominal's declared fields).
xa_gtyp_any_nt_p(Ts, St0) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_type_has_nt_p(al_car(Ts), St0, nil)) of
            true -> true;
            false -> xa_gtyp_any_nt_p(al_cdr(Ts), St0)
        end
    end.

%% Explicit-stack walk testing whether any dereferenced node of a type term is an erased newtype (`nt:` code,
%% generic newtype application, or a user nominal whose declared fields transitively carry a newtype).
xa_gtyp_type_has_nt_loop(Stk, St0, Subst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case (D =:= nil orelse D =:= []) of
                true -> xa_gtyp_type_has_nt_loop(Rem, St0, Subst);
                false -> case is_list(D) of
                    true -> case (al_truthy(xa_nt_code_p(D)) orelse al_truthy(xa_gtyp_nom_nt_p(D, St0))) of
                        true -> true;
                        false -> xa_gtyp_type_has_nt_loop(Rem, St0, Subst)
                    end;
                    false -> case (not (is_list(D) andalso D =/= [])) of
                        true -> xa_gtyp_type_has_nt_loop(Rem, St0, Subst);
                        false -> case ((al_car(D) =:= "g") orelse (al_car(D) =:= "m")) of
                            true -> case ((is_list(al_nth(1, D)) andalso (not al_null(xa_nt_rep(al_nth(1, D), St0)))) orelse
                                al_truthy(xa_gtyp_nom_nt_p(D, St0))) of
                                true -> true;
                                false ->
                                    S1 = xa_rev_prepend(al_nth(2, D), Rem),
                                    Lits = xa_nth_safe(3, D),
                                    S2 = case (is_list(Lits) andalso Lits =/= []) of
                                        true -> xa_rev_prepend(Lits, S1);
                                        false -> S1
                                    end,
                                    xa_gtyp_type_has_nt_loop(S2, St0, Subst)
                            end;
                            false -> case (al_car(D) =:= "h") of
                                true -> Lits_1 = xa_nth_safe(2, D),
                                xa_gtyp_type_has_nt_loop(
                                    case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                        true -> xa_rev_prepend(Lits_1, Rem);
                                        false -> Rem
                                    end,
                                    St0,
                                    Subst
                                );
                                false -> case ((al_car(D) =:= "?") andalso al_pairp(al_cdr(D))) of
                                    true -> xa_gtyp_type_has_nt_loop(al_cons(al_nth(1, D), Rem), St0, Subst);
                                    false -> case al_truthy(xa_gtyp_or_p(D)) of
                                        true -> xa_gtyp_type_has_nt_loop(xa_rev_prepend(al_nth(1, D), Rem), St0, Subst);
                                        false -> case al_truthy(xa_gtyp_vn_p(D)) of
                                            true -> xa_gtyp_type_has_nt_loop(al_cons(al_nth(2, D), Rem), St0, Subst);
                                            false -> case ((al_car(D) =:= "u") andalso al_pairp(al_cdr(al_cdr(D)))) of
                                                true -> xa_gtyp_type_has_nt_loop([al_nth(1, D) | al_cons(al_nth(2, D), Rem)], St0, Subst);
                                                false -> case ((al_car(D) =:= "fn") andalso al_pairp(al_cdr(al_cdr(D)))) of
                                                    true -> xa_gtyp_type_has_nt_loop(al_cons(al_nth(2, D), xa_rev_prepend(al_nth(1, D), Rem)), St0, Subst);
                                                    false -> case ((al_car(D) =:= "values") andalso al_pairp(al_cdr(D))) of
                                                        true -> xa_gtyp_type_has_nt_loop(xa_rev_prepend(al_nth(1, D), Rem), St0, Subst);
                                                        false -> xa_gtyp_type_has_nt_loop(Rem, St0, Subst)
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

%% True iff type term `t0` contains a nominal newtype anywhere inside it (directly or inside a user nominal's
%% declared fields; O(1) nil when the module declares no newtypes).
xa_gtyp_type_has_nt_p(T0, St0, Subst) ->
    case al_null(xa_nte_needed_p(St0)) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(T0, Subst),
            case (D =:= nil orelse D =:= []) of
                true -> nil;
                false -> case is_list(D) of
                    true -> case xa_nt_code_p(D) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_gtyp_nom_nt_p(D, St0)
                    end;
                    false -> case (not (is_list(D) andalso D =/= [])) of
                        true -> nil;
                        false -> xa_gtyp_type_has_nt_loop([D], St0, Subst)
                    end
                end
            end
    end.

%% True when any type term in `ts` contains a nominal newtype under substitution `subst`.
xa_gtyp_any_nt_subst_p(Ts, St0, Subst) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_type_has_nt_p(al_car(Ts), St0, Subst)) of
            true -> true;
            false -> xa_gtyp_any_nt_subst_p(al_cdr(Ts), St0, Subst)
        end
    end.

%% True under `--strict-types` when either side of an incompatible join carries a nominal newtype, so the join
%% closes to `(or d1 d2)` instead of widening to gradual `any` (`ja`) and silently forging erased newtypes.
xa_gtyp_strict_nt_split_p(D1, D2, Subst) ->
    case al_truthy(xa_gtyp_subst_strict_p(Subst)) of
        true ->
            begin
                St0 = xa_sb_get_val(" ?st0", Subst),
                case (not (St0 =:= nil orelse St0 =:= [])) of
                    true ->
                        case xa_gtyp_type_has_nt_p(D1, St0, Subst) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_gtyp_type_has_nt_p(D2, St0, Subst)
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% True under `--strict-types` when any slot type in `ts` carries a nominal newtype.
xa_gtyp_strict_any_nt_p(Ts, Subst) ->
    case al_truthy(xa_gtyp_subst_strict_p(Subst)) of
        true ->
            begin
                St0 = xa_sb_get_val(" ?st0", Subst),
                case (not (St0 =:= nil orelse St0 =:= [])) of
                    true ->
                        xa_gtyp_any_nt_subst_p(Ts, St0, Subst);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% True under `--strict-types` when type `r` carries a typed `(pid M)`, nominal newtype, or function type that
%% container/control-flow lookups must preserve instead of erasing to gradual `any`.
xa_gtyp_strict_keep_val_p(R, Subst) ->
    case al_truthy(xa_gtyp_subst_strict_p(Subst)) of
        true ->
            case xa_gtyp_type_has_typed_pid_p(R, Subst) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_gtyp_strict_any_nt_p([R], Subst) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_gtyp_type_has_fn_p(R, Subst)
                    end
            end;
        false -> nil
    end.

%% True under `--strict-types` when any type in `ts` carries a typed `(pid M)`, nominal newtype, or function type.
xa_gtyp_strict_any_keep_p(Ts, Subst) ->
    case al_truthy(xa_gtyp_subst_strict_p(Subst)) of
        true ->
            case xa_gtyp_any_typed_pid_p(Ts, Subst) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_gtyp_strict_any_nt_p(Ts, Subst) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_gtyp_any_fn_p(Ts, Subst)
                    end
            end;
        false -> nil
    end.

%% Extracts `(keys . vals)` from a list of pair types `("g" "pair" (K V))`, returning nil if any element is not a 2-slot pair.
xa_gtyp_pair_list_kvs(Xs, Subst, Ks, Vs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Ks), lists:reverse(Vs));
        false ->
            D = xa_gtyp_deref(al_car(Xs), Subst),
            case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= "g") andalso
                (al_nth(1, D) =:= "pair") andalso
                (xa_list_len(al_nth(2, D)) =:= 2)) of
                true ->
                    xa_gtyp_pair_list_kvs(
                        al_cdr(Xs),
                        Subst,
                        al_cons(al_nth(0, al_nth(2, D)), Ks),
                        al_cons(al_nth(1, al_nth(2, D)), Vs)
                    );
                false -> nil
            end
    end.

%% Under `--strict-types`, types `(map-from-pairs xs)` on a heterogeneous pair list `("h" "list" lits)` by closing
%% the key and value unions into `(map K V)` instead of erasing to untyped `map`; returns nil when elements are not pairs.
xa_gtyp_map_from_pairs_hlist(Lits, State, Dyn) ->
    Kvs = xa_gtyp_pair_list_kvs(Lits, al_car(Dyn), nil, nil),
    case (Kvs =:= nil orelse Kvs =:= []) of
        true -> nil;
        false ->
            Kr = xa_gtyp_close_or_join(al_car(Kvs), State, Dyn),
            Vr = xa_gtyp_close_or_join(al_cdr(Kvs), State, al_cdr(Kr)),
            al_cons(["g", "map", [al_car(Kr), al_car(Vr)]], al_cdr(Vr))
    end.

%% Joins two bare type names `d1` and `d2`, closing incompatible newtype joins to `(or d1 d2)` under `--strict-types`.
xa_gtyp_join_strs_strict(D1, D2, Subst) ->
    Jr = xa_gtyp_join_strs(D1, D2),
    case ((Jr =:= nil orelse Jr =:= []) andalso al_truthy(xa_gtyp_strict_nt_split_p(D1, D2, Subst))) of
        true -> xa_gtyp_mk_or_in([D1, D2], Subst);
        false -> xa_gtyp_join_keep_neg(Jr, D1, D2, Subst)
    end.

%% Returns the flow-refined kind string of a refined rigid type parameter `("tp" name kind)`, else `nil`.
xa_gtyp_tp_ref_kind(Tp) ->
    case ((is_list(Tp) andalso Tp =/= []) andalso
        (al_car(Tp) =:= "tp") andalso
        is_list(xa_nth_safe(2, Tp))) of
        true -> al_nth(2, Tp);
        false -> nil
    end.

%% Builds an unforgeable derived opaque identifier `(root . path)` (always a pair, never equal to any user type-parameter
%% string) from rigid parameter `tp` and suffix `sfx`.
xa_gtyp_tp_derive_id(Tp, Sfx) ->
    Nm = al_nth(1, Tp),
    case (is_list(Nm) andalso Nm =/= []) of
        true -> al_cons(al_car(Nm), (al_cdr(Nm) ++ Sfx));
        false -> al_cons(Nm, Sfx)
    end.

%% Builds an opaque rigid element type derived from rigid parameter `tp` and tag `sfx` (e.g. `"#0"`, `"#e"`, `"#v"`),
%% keeping unpacked container elements and call results closed against `send`, `(pid M)`, and concrete forging.
xa_gtyp_tp_elem(Tp, Sfx) ->
    ["tp", xa_gtyp_tp_derive_id(Tp, Sfx)].

%% Builds a derived opaque container rigid type with flow-refined kind `rk` (e.g. `"vec"`, `"map"`, `"pair"`, `"pvec"`).
xa_gtyp_tp_derived(Tp, Sfx, Rk) ->
    ["tp", xa_gtyp_tp_derive_id(Tp, Sfx), Rk].

%% True when refined kind `rk` is a scalar, packed numeric vector, or verified-safe concrete struct/ADT that cannot
%% carry an untyped `(pid M)` or closure payload, so directional upcasting and same-kind joins stay sound.
xa_gtyp_tp_scalar_ref_p(Rk) ->
    case is_list(Rk) of
        true ->
            case xa_str_in(
                Rk,
                "nil",
                "i64",
                "int",
                "num",
                "f64",
                "str",
                "sym",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec"
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_typ_is_struct_p(Rk)
            end;
        false -> nil
    end.

%% True when refined kind `rk` is a polymorphic container or callable (`pair`, `vec`, `map`, `pvec`, `future`, `fn`)
%% whose unpacked elements/results must stay opaque rigid types rather than erasing to gradual `any`.
xa_gtyp_tp_poly_ref_p(Rk) ->
    case is_list(Rk) of
        true ->
            xa_str_in(Rk, "pair", "vec", "map", "pvec", "future", "fn");
        false -> nil
    end.

%% True when `d` is an opaque derived element `("tp" (root . path))` or a polymorphic container/callable-refined rigid
%% parameter `("tp" a kind)`, whose incompatible branch joins must stay closed unions under `--strict-types`.
xa_gtyp_tp_closed_join_p(D) ->
    case (is_list(D) andalso D =/= []) of
        true ->
            case (al_car(D) =:= "tp") of
                true ->
                    case xa_gtyp_tp_poly_ref_p(xa_gtyp_tp_ref_kind(D)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_pairp(al_nth(1, D))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Structural container view of a polymorphic refined rigid parameter `tp` against expected type `dk0`: under
%% `--strict-types` (`strict-p`), binds open element variables to unforgeable opaque derived rigid types instead of
%% absorbing `any`; in gradual mode, keeps `any` element slots for box-idiom parity (`"fn"` never upcasts to `(fn ...)`).
xa_gtyp_tp_poly_view(Tp, Dk0, StrictP) ->
    Rk = xa_gtyp_tp_ref_kind(Tp),
    case (Rk =:= "pair") of
        true -> case ((is_list(Dk0) andalso Dk0 =/= []) andalso
            (al_car(Dk0) =:= "g") andalso
            (al_nth(1, Dk0) =:= "pair")) of
            true ->
                [
                    "g",
                    "pair",
                    case al_truthy(StrictP) of
                        true -> [xa_gtyp_tp_elem(Tp, "#0"), xa_gtyp_tp_elem(Tp, "#1")];
                        false -> [nil, nil]
                    end
                ];
            false ->
                [
                    "g",
                    "list",
                    [
                        case al_truthy(StrictP) of
                            true -> xa_gtyp_tp_elem(Tp, "#e");
                            false -> nil
                        end
                    ]
                ]
        end;
        false -> case (Rk =:= "vec") of
            true -> [
                "g",
                "vec",
                [
                    case al_truthy(StrictP) of
                        true -> xa_gtyp_tp_elem(Tp, "#e");
                        false -> nil
                    end
                ]
            ];
            false -> case (Rk =:= "map") of
                true -> [
                    "g",
                    "map",
                    case al_truthy(StrictP) of
                        true -> [xa_gtyp_tp_elem(Tp, "#k"), xa_gtyp_tp_elem(Tp, "#v")];
                        false -> [nil, nil]
                    end
                ];
                false -> case (Rk =:= "pvec") of
                    true -> [
                        "g",
                        "pvec",
                        [
                            case al_truthy(StrictP) of
                                true -> xa_gtyp_tp_elem(Tp, "#e");
                                false -> nil
                            end
                        ]
                    ];
                    false -> case (Rk =:= "future") of
                        true -> [
                            "g",
                            "future",
                            [
                                case al_truthy(StrictP) of
                                    true -> xa_gtyp_tp_elem(Tp, "#v");
                                    false -> nil
                                end
                            ]
                        ];
                        false -> nil
                    end
                end
            end
        end
    end.

%% Join two function types `d1`/`d2`: rejects unequal arities under `--strict-types`, meets parameters contravariantly,
%% joins effects, and continues on returns.
xa_gtyp_join_fn(D1, D2, Subst, Kstk, Dyn, N1, StrictP) ->
    P1 = al_nth(1, D1),
    P2 = al_nth(1, D2),
    case (not (xa_list_len(P1) =:= xa_list_len(P2))) of
        true -> error(("Strict type error: branches join function types " ++ (xa_gtyp_fmt_eval(D1, Subst, nil) ++ (" and " ++ (xa_gtyp_fmt_eval(D2, Subst, nil) ++ " with different arities")))));
        false ->
            Je = xa_gtyp_join_eff(xa_gtyp_fn_eff(D1), xa_gtyp_fn_eff(D2)),
            Mp = xa_gtyp_meet_param_list(P1, P2, Dyn, nil),
            case (not (Mp =:= nil orelse Mp =:= [])) of
                true -> xa_gtyp_join_eval(
                    al_nth(2, D1),
                    al_nth(2, D2),
                    al_cons([2, al_car(Mp), Je], Kstk),
                    al_cdr(Mp),
                    N1,
                    StrictP
                );
                false -> case al_truthy(xa_gtyp_subst_strict_p(Subst)) of
                    true -> error(("Strict type error: branches join function types " ++ (xa_gtyp_fmt_eval(D1, Subst, nil) ++ (" and " ++ (xa_gtyp_fmt_eval(D2, Subst, nil) ++ " whose parameter types admit no common argument")))));
                    false -> xa_gtyp_join_cont(xa_gtyp_join_keep_neg("fn", D1, D2, Subst), Kstk, Dyn, N1, StrictP)
                end
            end
    end.

%% Explicit-stack verifier checking whether a concrete non-generic struct/ADT has only closed, pid-free,
%% function-free, future-free, effect-free field types across nested nominals so compiler-generated `<base>-p` can
%% soundly refine a rigid `("tp" a)` or `("tp" a "vec")` to `("tp" a "struct:<base>")`.
xa_gtyp_struct_tp_safe_loop(Stk, St0, Subst, Seen, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case (N > xa_gtyp_size_lim()) of
            true -> nil;
            false -> T0 = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case ((T0 =:= nil orelse T0 =:= []) orelse (T0 =:= "__err__") orelse (T0 =:= "__het__")) of
                true -> nil;
                false -> case is_list(T0) of
                    true -> case al_truthy(xa_str_in(
                        T0,
                        "i64",
                        "int",
                        "num",
                        "f64",
                        "bool",
                        "str",
                        "sym",
                        "slice",
                        "strbuf",
                        "ext-bytes",
                        "mut-bytes",
                        "nil",
                        "i64-vec",
                        "f64-vec",
                        "f32-vec",
                        "i32-vec",
                        "u8-vec"
                    )) of
                        true -> xa_gtyp_struct_tp_safe_loop(Rem, St0, Subst, Seen, (N + 1));
                        false -> case al_truthy(xa_typ_is_struct_p(T0)) of
                            true -> Nm = al_sub(T0, 7, al_len(T0)),
                            case al_truthy(xa_sb_has_p(Nm, Seen)) of
                                true -> xa_gtyp_struct_tp_safe_loop(Rem, St0, Subst, Seen, (N + 1));
                                false -> case al_truthy(xa_gtyp_nom_claim_p(T0, Subst)) of
                                    true -> nil;
                                    false -> Tm = case (St0 =:= nil orelse St0 =:= []) of
                                        true -> nil;
                                        false -> xa_sb_get_val((" ?typmeta:" ++ Nm), St0)
                                    end,
                                    case ((Tm =:= nil orelse Tm =:= []) orelse (al_nth(0, Tm) > 0)) of
                                        true -> nil;
                                        false ->
                                            Raws = case al_truthy(al_nth(3, Tm)) of
                                                true -> xa_data_vars_raw_types(al_nth(2, Tm), nil);
                                                false -> al_nth(2, Tm)
                                            end,
                                            Fts = xa_gtyp_raw_list(Raws, nil, St0, nil),
                                            xa_gtyp_struct_tp_safe_loop(
                                                xa_rev_prepend(Fts, Rem),
                                                St0,
                                                Subst,
                                                xa_sb_put(Nm, true, Seen),
                                                (N + 1)
                                            )
                                    end
                                end
                            end;
                            false -> nil
                        end
                    end;
                    false -> case (not (is_list(T0) andalso T0 =/= [])) of
                        true -> nil;
                        false -> case (al_car(T0) =:= "?") of
                            true -> xa_gtyp_struct_tp_safe_loop(al_cons(al_nth(1, T0), Rem), St0, Subst, Seen, (N + 1));
                            false -> case al_truthy(xa_gtyp_or_p(T0)) of
                                true -> xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(al_nth(1, T0), Rem), St0, Subst, Seen, (N + 1));
                                false -> case al_truthy(xa_gtyp_vn_p(T0)) of
                                    true -> xa_gtyp_struct_tp_safe_loop(al_cons(al_nth(2, T0), Rem), St0, Subst, Seen, (N + 1));
                                    false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                                        true -> Nm_1 = al_nth(1, T0),
                                        As = al_nth(2, T0),
                                        case al_truthy(xa_str_in(Nm_1, "pid", "future")) of
                                            true -> nil;
                                            false -> case al_truthy(xa_str_in(Nm_1, "list", "vec", "pvec", "map", "pair", "tuple")) of
                                                true -> xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(As, Rem), St0, Subst, Seen, (N + 1));
                                                false -> case al_truthy(xa_gtyp_nom_claim_p(T0, Subst)) of
                                                    true -> nil;
                                                    false -> case al_truthy(xa_sb_has_p(Nm_1, Seen)) of
                                                        true -> xa_gtyp_struct_tp_safe_loop(xa_rev_prepend(As, Rem), St0, Subst, Seen, (N + 1));
                                                        false -> Tm_1 = case (St0 =:= nil orelse St0 =:= []) of
                                                            true -> nil;
                                                            false -> xa_sb_get_val((" ?typmeta:" ++ Nm_1), St0)
                                                        end,
                                                        case ((Tm_1 =:= nil orelse Tm_1 =:= []) orelse
                                                            al_truthy(xa_gtyp_tparams_has_eff_p(al_nth(1, Tm_1))) orelse
                                                            (xa_list_len(As) < al_nth(0, Tm_1))) of
                                                            true -> nil;
                                                            false ->
                                                                Tmap = xa_ta_bind_submap(al_nth(1, Tm_1), As, nil),
                                                                Raws_1 = case al_truthy(al_nth(3, Tm_1)) of
                                                                    true -> xa_data_vars_raw_types(al_nth(2, Tm_1), nil);
                                                                    false -> al_nth(2, Tm_1)
                                                                end,
                                                                Fts_1 = xa_gtyp_raw_list(Raws_1, Tmap, St0, nil),
                                                                xa_gtyp_struct_tp_safe_loop(
                                                                    xa_rev_prepend(Fts_1, xa_rev_prepend(As, Rem)),
                                                                    St0,
                                                                    Subst,
                                                                    xa_sb_put(Nm_1, true, Seen),
                                                                    (N + 1)
                                                                )
                                                        end
                                                    end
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
    end.

%% Reports whether compiler-generated `<base>-p` may refine a rigid `("tp" a)` or `("tp" a "vec")` to
%% `("tp" a "struct:<base>")`: `base` must be concrete (non-generic) with no effect claims, pids, closures,
%% futures, `any`, or bare containers anywhere in its transitive layout.
xa_gtyp_struct_tp_narrow_ok_p(Base, St0, Subst) ->
    xa_gtyp_struct_tp_safe_loop([("struct:" ++ Base)], St0, Subst, nil, 0).

%% Maps a non-`pid` 1-arg builtin type predicate to the flow-refined kind string stored on `("tp" a kind)`;
%% returns `nil` for `pidp` (keeping `(pid M)` closed against generic erasure). `numberp` tests exact integers
%% (fixnum or BigInt, excluding `f64`), so it refines rigid type parameters to `"int"`; only `fixnump` yields `"i64"`.
xa_gtyp_tp_pred_kind(Bn) ->
    case ((Bn =:= "vecp") orelse (Bn =:= "__xa_plain_vec_p")) of
        true -> "vec";
        false -> case (Bn =:= "pairp") of
            true -> "pair";
            false -> case (Bn =:= "stringp") of
                true -> "str";
                false -> case (Bn =:= "fixnump") of
                    true -> "i64";
                    false -> case (Bn =:= "integerp") of
                        true -> "int";
                        false -> case (Bn =:= "numberp") of
                            true -> "int";
                            false -> case (Bn =:= "f64p") of
                                true -> "f64";
                                false -> case (Bn =:= "symbolp") of
                                    true -> "sym";
                                    false -> case (Bn =:= "slicep") of
                                        true -> "slice";
                                        false -> case (Bn =:= "strbufp") of
                                            true -> "strbuf";
                                            false -> case (Bn =:= "ext-bytes-p") of
                                                true -> "ext-bytes";
                                                false -> case (Bn =:= "mut-bytes-p") of
                                                    true -> "mut-bytes";
                                                    false -> case (Bn =:= "i64-vecp") of
                                                        true -> "i64-vec";
                                                        false -> case (Bn =:= "f64-vecp") of
                                                            true -> "f64-vec";
                                                            false -> case (Bn =:= "f32-vecp") of
                                                                true -> "f32-vec";
                                                                false -> case (Bn =:= "i32-vecp") of
                                                                    true -> "i32-vec";
                                                                    false -> case (Bn =:= "u8-vecp") of
                                                                        true -> "u8-vec";
                                                                        false -> case (Bn =:= "pvecp") of
                                                                            true -> "pvec";
                                                                            false -> case (Bn =:= "mapp") of
                                                                                true -> "map";
                                                                                false -> case (Bn =:= "functionp") of
                                                                                    true -> "fn";
                                                                                    false -> case (Bn =:= "futurep") of
                                                                                        true -> "future";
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

%% `--strict-types` closure of generic instantiation (rev sol2-r61 MED-2 & rev-1-r57 MED-3): unification binds a type
%% variable on first sight and only checks later arguments gradually against it, so `(pick c (self) p)` with
%% `p : (pid i64)` bound `a` to the bare `pid` of `(self)`, erasing the protocol of the result. When an argument
%% carries a typed pid, every variable whose binding holds a bare `pid` where an argument supplies `(pid M)` (across
%% containers, `fn`, `tuple`/`vec`, `or`, `values`, and `(? ...)`) is rebound to their strict join (the typed protocol
%% wins, as in container and branch joins), and the call is re-checked under the new bindings, so two different
%% protocols meeting through `(self)` are rejected as they are in any other argument order.
xa_gtyp_strict_pid_fix(Hn, Args, Exps, State, Dyn) ->
    case (al_truthy(al_at(State, 10)) andalso al_truthy(xa_gtyp_any_typed_pid_p(Args, al_car(Dyn)))) of
        true ->
            Rb = xa_gtyp_strict_pid_rebind_loop(lists:reverse(xa_gtyp_push_pairs(Args, Exps, nil)), Dyn, 0, nil),
            case al_null(al_car(Rb)) of
                true -> Dyn;
                false ->
                    Dyn1 = al_cdr(Rb),
                    Dyn1r = al_cons(xa_avl_put(" ?spid_rechk", true, al_car(Dyn1)), al_cdr(Dyn1)),
                    R = xa_gtyp_arg_pairs_fit(Args, Exps, Dyn1r, 0),
                    case (al_car(R) < 0) of
                        true -> al_cons(xa_avl_put(" ?spid_rechk", nil, al_car(al_cdr(R))), al_cdr(al_cdr(R)));
                        false -> xa_gtyp_chk_arg_pairs_raise(Hn, Args, Exps, State, Dyn1r)
                    end
            end;
        false -> Dyn
    end.

%% True when any type term in `ts` contains a typed actor handle `(pid M)` (see `xa-gtyp-type-has-typed-pid-p`).
xa_gtyp_any_typed_pid_p(Ts, Subst) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_type_has_typed_pid_p(al_car(Ts), Subst)) of
            true -> true;
            false -> xa_gtyp_any_typed_pid_p(al_cdr(Ts), Subst)
        end
    end.

%% Follows a unification-variable chain from `tp` to its last variable (the one holding a non-variable binding or
%% none), or nil when `tp` is not a variable.
xa_gtyp_deref_last_uv(Tp, Subst) ->
    case ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "uv")) of
        true ->
            Val = maps:get(xa_gtyp_uv_key(al_nth(1, Tp)), Subst, nil),
            case ((is_list(Val) andalso Val =/= []) andalso (al_car(Val) =:= "uv")) of
                true -> xa_gtyp_deref_last_uv(Val, Subst);
                false -> Tp
            end;
        false -> nil
    end.

%% Pushes `(da . k)` for every union member `k` in `ks` compatible with `da` under `dyn` onto `stk`.
xa_gtyp_push_or_compat_loop(Da, Ks, Dyn, Stk) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Stk;
        false ->
            K = al_car(Ks),
            case al_truthy(al_car(xa_gtyp_compat_one(Da, K, Dyn))) of
                true -> xa_gtyp_push_or_compat_loop(Da, al_cdr(Ks), Dyn, al_cons(al_cons(Da, K), Stk));
                false -> xa_gtyp_push_or_compat_loop(Da, al_cdr(Ks), Dyn, Stk)
            end
    end.

%% Pushes compatible `(d . k)` pairs for every typed-pid-carrying member `d` of union `ds` against union `ks`.
xa_gtyp_push_or_pairs_loop(Ds, Ks, Dyn, Stk) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Stk;
        false ->
            D = al_car(Ds),
            case al_truthy(xa_gtyp_type_has_typed_pid_p(D, al_car(Dyn))) of
                true -> xa_gtyp_push_or_pairs_loop(al_cdr(Ds), Ks, Dyn, xa_gtyp_push_or_compat_loop(D, Ks, Dyn, Stk));
                false -> xa_gtyp_push_or_pairs_loop(al_cdr(Ds), Ks, Dyn, Stk)
            end
    end.

%% Explicit-stack walk of `(actual . expected)` argument pairs for `xa-gtyp-strict-pid-fix`: descends through matching
%% `(? T)`, `fn`, `values`, `or`, `tuple`/`vec`/`h`, `list`/`pair` and generic container shapes, and rebinds each type
%% variable of the expected side whose binding holds a bare `pid` while the actual side holds a typed pid to their
%% `xa-gtyp-strict-pid-merge2` join. Returns `(changed . dyn)`; bounded by `xa-gtyp-size-lim` visited pairs.
xa_gtyp_strict_pid_rebind_loop(Stk, Dyn, N, Chg) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > xa_gtyp_size_lim())) of
        true -> al_cons(Chg, Dyn);
        false ->
            Pr = al_car(Stk),
            Rem = al_cdr(Stk),
            Subst = al_car(Dyn),
            Ta = al_car(Pr),
            Tk = al_cdr(Pr),
            Da = xa_gtyp_deref(Ta, Subst),
            case ((Ta =:= nil orelse Ta =:= []) orelse
                (Tk =:= nil orelse Tk =:= []) orelse
                (Da =:= nil orelse Da =:= [])) of
                true -> xa_gtyp_strict_pid_rebind_loop(Rem, Dyn, (N + 1), Chg);
                false -> case ((is_list(Tk) andalso Tk =/= []) andalso (al_car(Tk) =:= "uv")) of
                    true -> Lv = xa_gtyp_deref_last_uv(Tk, Subst),
                    B = xa_gtyp_deref(Tk, Subst),
                    case ((B =:= nil orelse B =:= []) orelse al_truthy(xa_gtyp_open_uv_p(B))) of
                        true -> xa_gtyp_strict_pid_rebind_loop(Rem, Dyn, (N + 1), Chg);
                        false -> case (al_truthy(xa_gtyp_type_has_bare_pid_p(B, Subst)) andalso
                            al_truthy(xa_gtyp_type_has_typed_pid_p(Da, Subst))) of
                            true -> Mr = xa_gtyp_strict_pid_merge2(Da, B, B, Dyn, true),
                            case ((not al_null(al_car(Mr))) andalso
                                al_truthy(xa_gtyp_type_has_typed_pid_p(al_car(Mr), al_car(al_cdr(Mr))))) of
                                true ->
                                    xa_gtyp_strict_pid_rebind_loop(
                                        Rem,
                                        al_cons(xa_avl_put(xa_gtyp_uv_key(al_nth(1, Lv)), al_car(Mr), al_car(al_cdr(Mr))), al_cdr(al_cdr(Mr))),
                                        (N + 1),
                                        true
                                    );
                                false -> xa_gtyp_strict_pid_rebind_loop(Rem, Dyn, (N + 1), Chg)
                            end;
                            false -> xa_gtyp_strict_pid_rebind_loop(al_cons(al_cons(Da, B), Rem), Dyn, (N + 1), Chg)
                        end
                    end;
                    false -> case (not (is_list(Tk) andalso Tk =/= [])) of
                        true -> xa_gtyp_strict_pid_rebind_loop(Rem, Dyn, (N + 1), Chg);
                        false -> case (al_car(Tk) =:= "?") of
                            true -> xa_gtyp_strict_pid_rebind_loop(
                                al_cons(al_cons(case ((is_list(Da) andalso Da =/= []) andalso (al_car(Da) =:= "?")) of
                                    true -> al_nth(1, Da);
                                    false -> Da
                                end, al_nth(1, Tk)), Rem),
                                Dyn,
                                (N + 1),
                                Chg
                            );
                            false -> case al_truthy(xa_gtyp_or_p(Tk)) of
                                true -> Nstk = case al_truthy(xa_gtyp_or_p(Da)) of
                                    true -> xa_gtyp_push_or_pairs_loop(al_nth(1, Da), al_nth(1, Tk), Dyn, Rem);
                                    false -> xa_gtyp_push_or_compat_loop(Da, al_nth(1, Tk), Dyn, Rem)
                                end,
                                xa_gtyp_strict_pid_rebind_loop(Nstk, Dyn, (N + 1), Chg);
                                false -> case (not (is_list(Da) andalso Da =/= [])) of
                                    true -> xa_gtyp_strict_pid_rebind_loop(Rem, Dyn, (N + 1), Chg);
                                    false -> case al_truthy(xa_gtyp_or_p(Da)) of
                                        true -> xa_gtyp_strict_pid_rebind_loop(
                                            xa_air_opt_kd_add_ref_aliases(al_nth(1, Da), Tk, Rem),
                                            Dyn,
                                            (N + 1),
                                            Chg
                                        );
                                        false -> case ((al_car(Tk) =:= "fn") andalso
                                            (al_car(Da) =:= "fn") andalso
                                            (xa_list_len(al_nth(1, Tk)) =:= xa_list_len(al_nth(1, Da)))) of
                                            true -> xa_gtyp_strict_pid_rebind_loop(
                                                al_cons(al_cons(al_nth(2, Da), al_nth(2, Tk)), xa_gtyp_push_pairs(al_nth(1, Da), al_nth(1, Tk), Rem)),
                                                Dyn,
                                                (N + 1),
                                                Chg
                                            );
                                            false -> case ((al_car(Tk) =:= "values") andalso
                                                (al_car(Da) =:= "values") andalso
                                                (xa_list_len(al_nth(1, Tk)) =:= xa_list_len(al_nth(1, Da)))) of
                                                true -> xa_gtyp_strict_pid_rebind_loop(
                                                    xa_gtyp_push_pairs(al_nth(1, Da), al_nth(1, Tk), Rem),
                                                    Dyn,
                                                    (N + 1),
                                                    Chg
                                                );
                                                false -> case (((al_car(Tk) =:= "g") orelse (al_car(Tk) =:= "m")) andalso
                                                    ((al_car(Da) =:= "g") orelse (al_car(Da) =:= "m")) andalso
                                                    (al_nth(1, Tk) =:= al_nth(1, Da)) andalso
                                                    (xa_list_len(al_nth(2, Tk)) =:= xa_list_len(al_nth(2, Da)))) of
                                                    true -> xa_gtyp_strict_pid_rebind_loop(
                                                        xa_gtyp_push_pairs(al_nth(2, Da), al_nth(2, Tk), Rem),
                                                        Dyn,
                                                        (N + 1),
                                                        Chg
                                                    );
                                                    false -> case ((al_car(Tk) =:= "g") andalso
                                                        (al_nth(1, Tk) =:= "tuple") andalso
                                                        (al_car(Da) =:= "h") andalso
                                                        (al_nth(1, Da) =:= "vec")) of
                                                        true -> Lits = xa_nth_safe(2, Da),
                                                        Es = al_nth(2, Tk),
                                                        xa_gtyp_strict_pid_rebind_loop(
                                                            case ((is_list(Lits) andalso Lits =/= []) andalso (xa_list_len(Lits) =:= xa_list_len(Es))) of
                                                                true -> xa_gtyp_push_pairs(Lits, Es, Rem);
                                                                false -> Rem
                                                            end,
                                                            Dyn,
                                                            (N + 1),
                                                            Chg
                                                        );
                                                        false -> case ((al_car(Tk) =:= "g") andalso
                                                            (al_nth(1, Tk) =:= "tuple") andalso
                                                            (al_car(Da) =:= "g") andalso
                                                            (al_nth(1, Da) =:= "vec")) of
                                                            true -> Lits_1 = xa_nth_safe(3, Da),
                                                            Es_1 = al_nth(2, Tk),
                                                            xa_gtyp_strict_pid_rebind_loop(
                                                                case ((is_list(Lits_1) andalso Lits_1 =/= []) andalso (xa_list_len(Lits_1) =:= xa_list_len(Es_1))) of
                                                                    true -> xa_gtyp_push_pairs(Lits_1, Es_1, Rem);
                                                                    false -> case al_pairp(al_nth(2, Da)) of
                                                                        true -> xa_trdyn_push_ms(al_car(al_nth(2, Da)), Es_1, Rem);
                                                                        false -> Rem
                                                                    end
                                                                end,
                                                                Dyn,
                                                                (N + 1),
                                                                Chg
                                                            );
                                                            false -> case ((al_car(Tk) =:= "g") andalso
                                                                (al_nth(1, Tk) =:= "vec") andalso
                                                                (xa_list_len(al_nth(2, Tk)) =:= 1) andalso
                                                                (al_car(Da) =:= "g") andalso
                                                                (al_nth(1, Da) =:= "tuple")) of
                                                                true -> xa_gtyp_strict_pid_rebind_loop(
                                                                    xa_air_opt_kd_add_ref_aliases(al_nth(2, Da), al_car(al_nth(2, Tk)), Rem),
                                                                    Dyn,
                                                                    (N + 1),
                                                                    Chg
                                                                );
                                                                false -> case ((al_car(Tk) =:= "g") andalso
                                                                    ((al_nth(1, Tk) =:= "vec") orelse (al_nth(1, Tk) =:= "list")) andalso
                                                                    (xa_list_len(al_nth(2, Tk)) =:= 1) andalso
                                                                    (al_car(Da) =:= "h") andalso
                                                                    (al_nth(1, Da) =:= al_nth(1, Tk)) andalso
                                                                    al_pairp(xa_nth_safe(2, Da))) of
                                                                    true -> xa_gtyp_strict_pid_rebind_loop(
                                                                        xa_air_opt_kd_add_ref_aliases(al_nth(2, Da), al_car(al_nth(2, Tk)), Rem),
                                                                        Dyn,
                                                                        (N + 1),
                                                                        Chg
                                                                    );
                                                                    false -> case ((al_car(Tk) =:= "g") andalso
                                                                        (al_nth(1, Tk) =:= "list") andalso
                                                                        (xa_list_len(al_nth(2, Tk)) =:= 1) andalso
                                                                        (al_car(Da) =:= "g") andalso
                                                                        (al_nth(1, Da) =:= "pair") andalso
                                                                        (xa_list_len(al_nth(2, Da)) =:= 2)) of
                                                                        true -> xa_gtyp_strict_pid_rebind_loop(
                                                                            [al_cons(al_nth(0, al_nth(2, Da)), al_nth(0, al_nth(2, Tk))) | al_cons(al_cons(al_nth(1, al_nth(2, Da)), Tk), Rem)],
                                                                            Dyn,
                                                                            (N + 1),
                                                                            Chg
                                                                        );
                                                                        false -> xa_gtyp_strict_pid_rebind_loop(Rem, Dyn, (N + 1), Chg)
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

%% True when non-union `da` (carrying a typed pid) matches at least one member of union `ks` yet every compatible
%% member of `ks` erases a typed pid to bare `pid` (no preserving member such as `(pid M)` itself accepts `da`).
xa_gtyp_strict_pid_or_erased_p(Da, Ks, Dyn, AnyHit) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> AnyHit;
        false ->
            K = al_car(Ks),
            case al_truthy(al_car(xa_gtyp_compat_one(Da, K, Dyn))) of
                true ->
                    case al_truthy(xa_gtyp_strict_pid_bare_erasure_loop([al_cons(Da, K)], Dyn, 0)) of
                        true -> xa_gtyp_strict_pid_or_erased_p(Da, al_cdr(Ks), Dyn, true);
                        false -> nil
                    end;
                false -> xa_gtyp_strict_pid_or_erased_p(Da, al_cdr(Ks), Dyn, AnyHit)
            end
    end.

%% Explicit-stack walk detecting `--strict-types` typed-pid erasure into bare `pid` across direct calls, containers,
%% `values`, `tuple`/`vec`/`h`, `or`, and contravariant `fn` parameters (closing `M12`/`M40` generic `(fn (a) a)`
%% closures instantiated on `(self)` as well as higher-order contravariant erasure).
xa_gtyp_strict_pid_bare_erasure_loop(Stk, Dyn, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > xa_gtyp_size_lim())) of
        true -> nil;
        false ->
            Pr = al_car(Stk),
            Rem = al_cdr(Stk),
            Subst = al_car(Dyn),
            Da = xa_gtyp_deref(al_car(Pr), Subst),
            Dk = xa_gtyp_deref(al_cdr(Pr), Subst),
            case ((Da =:= nil orelse Da =:= []) orelse (Dk =:= nil orelse Dk =:= [])) of
                true -> xa_gtyp_strict_pid_bare_erasure_loop(Rem, Dyn, (N + 1));
                false -> case ((Dk =:= "pid") andalso al_truthy(xa_gtyp_type_has_typed_pid_p(Da, Subst))) of
                    true -> true;
                    false -> case ((is_list(Dk) andalso Dk =/= []) andalso (al_car(Dk) =:= "?")) of
                        true -> xa_gtyp_strict_pid_bare_erasure_loop(
                            al_cons(al_cons(case ((is_list(Da) andalso Da =/= []) andalso (al_car(Da) =:= "?")) of
                                true -> al_nth(1, Da);
                                false -> Da
                            end, al_nth(1, Dk)), Rem),
                            Dyn,
                            (N + 1)
                        );
                        false -> case ((is_list(Da) andalso Da =/= []) andalso (al_car(Da) =:= "?")) of
                            true -> xa_gtyp_strict_pid_bare_erasure_loop(al_cons(al_cons(al_nth(1, Da), Dk), Rem), Dyn, (N + 1));
                            false -> case al_truthy(xa_gtyp_or_p(Da)) of
                                true -> xa_gtyp_strict_pid_bare_erasure_loop(
                                    xa_air_opt_kd_add_ref_aliases(al_nth(1, Da), Dk, Rem),
                                    Dyn,
                                    (N + 1)
                                );
                                false -> case al_truthy(xa_gtyp_or_p(Dk)) of
                                    true -> case (al_truthy(xa_gtyp_type_has_typed_pid_p(Da, Subst)) andalso
                                        al_truthy(xa_gtyp_strict_pid_or_erased_p(Da, al_nth(1, Dk), Dyn, nil))) of
                                        true -> true;
                                        false -> xa_gtyp_strict_pid_bare_erasure_loop(Rem, Dyn, (N + 1))
                                    end;
                                    false -> case ((not (is_list(Da) andalso Da =/= [])) orelse (not (is_list(Dk) andalso Dk =/= []))) of
                                        true -> xa_gtyp_strict_pid_bare_erasure_loop(Rem, Dyn, (N + 1));
                                        false -> case ((al_car(Da) =:= "fn") andalso
                                            (al_car(Dk) =:= "fn") andalso
                                            (xa_list_len(al_nth(1, Da)) =:= xa_list_len(al_nth(1, Dk)))) of
                                            true -> xa_gtyp_strict_pid_bare_erasure_loop(
                                                al_cons(al_cons(al_nth(2, Da), al_nth(2, Dk)), xa_gtyp_push_pairs(al_nth(1, Dk), al_nth(1, Da), Rem)),
                                                Dyn,
                                                (N + 1)
                                            );
                                            false -> case ((al_car(Da) =:= "values") andalso
                                                (al_car(Dk) =:= "values") andalso
                                                (xa_list_len(al_nth(1, Da)) =:= xa_list_len(al_nth(1, Dk)))) of
                                                true -> xa_gtyp_strict_pid_bare_erasure_loop(
                                                    xa_gtyp_push_pairs(al_nth(1, Da), al_nth(1, Dk), Rem),
                                                    Dyn,
                                                    (N + 1)
                                                );
                                                false -> case (((al_car(Da) =:= "g") orelse (al_car(Da) =:= "m")) andalso
                                                    ((al_car(Dk) =:= "g") orelse (al_car(Dk) =:= "m")) andalso
                                                    (al_nth(1, Da) =:= al_nth(1, Dk)) andalso
                                                    (xa_list_len(al_nth(2, Da)) =:= xa_list_len(al_nth(2, Dk)))) of
                                                    true -> xa_gtyp_strict_pid_bare_erasure_loop(
                                                        xa_gtyp_push_pairs(al_nth(2, Da), al_nth(2, Dk), Rem),
                                                        Dyn,
                                                        (N + 1)
                                                    );
                                                    false -> case ((al_car(Dk) =:= "g") andalso
                                                        (al_nth(1, Dk) =:= "tuple") andalso
                                                        (al_car(Da) =:= "h") andalso
                                                        (al_nth(1, Da) =:= "vec")) of
                                                        true -> Lits = xa_nth_safe(2, Da),
                                                        Es = al_nth(2, Dk),
                                                        xa_gtyp_strict_pid_bare_erasure_loop(
                                                            case ((is_list(Lits) andalso Lits =/= []) andalso (xa_list_len(Lits) =:= xa_list_len(Es))) of
                                                                true -> xa_gtyp_push_pairs(Lits, Es, Rem);
                                                                false -> Rem
                                                            end,
                                                            Dyn,
                                                            (N + 1)
                                                        );
                                                        false -> case ((al_car(Dk) =:= "g") andalso
                                                            (al_nth(1, Dk) =:= "tuple") andalso
                                                            (al_car(Da) =:= "g") andalso
                                                            (al_nth(1, Da) =:= "vec")) of
                                                            true -> Lits_1 = xa_nth_safe(3, Da),
                                                            Es_1 = al_nth(2, Dk),
                                                            xa_gtyp_strict_pid_bare_erasure_loop(
                                                                case ((is_list(Lits_1) andalso Lits_1 =/= []) andalso (xa_list_len(Lits_1) =:= xa_list_len(Es_1))) of
                                                                    true -> xa_gtyp_push_pairs(Lits_1, Es_1, Rem);
                                                                    false -> case al_pairp(al_nth(2, Da)) of
                                                                        true -> xa_trdyn_push_ms(al_car(al_nth(2, Da)), Es_1, Rem);
                                                                        false -> Rem
                                                                    end
                                                                end,
                                                                Dyn,
                                                                (N + 1)
                                                            );
                                                            false -> case ((al_car(Dk) =:= "g") andalso
                                                                (al_nth(1, Dk) =:= "vec") andalso
                                                                (xa_list_len(al_nth(2, Dk)) =:= 1) andalso
                                                                (al_car(Da) =:= "g") andalso
                                                                (al_nth(1, Da) =:= "tuple")) of
                                                                true -> xa_gtyp_strict_pid_bare_erasure_loop(
                                                                    xa_air_opt_kd_add_ref_aliases(al_nth(2, Da), al_car(al_nth(2, Dk)), Rem),
                                                                    Dyn,
                                                                    (N + 1)
                                                                );
                                                                false -> case ((al_car(Dk) =:= "g") andalso
                                                                    ((al_nth(1, Dk) =:= "vec") orelse (al_nth(1, Dk) =:= "list")) andalso
                                                                    (xa_list_len(al_nth(2, Dk)) =:= 1) andalso
                                                                    (al_car(Da) =:= "h") andalso
                                                                    (al_nth(1, Da) =:= al_nth(1, Dk)) andalso
                                                                    al_pairp(xa_nth_safe(2, Da))) of
                                                                    true -> xa_gtyp_strict_pid_bare_erasure_loop(
                                                                        xa_air_opt_kd_add_ref_aliases(al_nth(2, Da), al_car(al_nth(2, Dk)), Rem),
                                                                        Dyn,
                                                                        (N + 1)
                                                                    );
                                                                    false -> case ((al_car(Dk) =:= "g") andalso
                                                                        (al_nth(1, Dk) =:= "list") andalso
                                                                        (xa_list_len(al_nth(2, Dk)) =:= 1) andalso
                                                                        (al_car(Da) =:= "g") andalso
                                                                        (al_nth(1, Da) =:= "pair") andalso
                                                                        (xa_list_len(al_nth(2, Da)) =:= 2)) of
                                                                        true -> xa_gtyp_strict_pid_bare_erasure_loop(
                                                                            [al_cons(al_nth(0, al_nth(2, Da)), al_nth(0, al_nth(2, Dk))) | al_cons(al_cons(al_nth(1, al_nth(2, Da)), Dk), Rem)],
                                                                            Dyn,
                                                                            (N + 1)
                                                                        );
                                                                        false -> case ((al_car(Dk) =:= "g") andalso
                                                                            (al_nth(1, Dk) =:= "pair") andalso
                                                                            (xa_list_len(al_nth(2, Dk)) =:= 2) andalso
                                                                            (al_car(Da) =:= "g") andalso
                                                                            (al_nth(1, Da) =:= "list") andalso
                                                                            (xa_list_len(al_nth(2, Da)) =:= 1)) of
                                                                            true -> xa_gtyp_strict_pid_bare_erasure_loop(
                                                                                [al_cons(al_nth(0, al_nth(2, Da)), al_nth(0, al_nth(2, Dk))) | al_cons(al_cons(Da, al_nth(1, al_nth(2, Dk))), Rem)],
                                                                                Dyn,
                                                                                (N + 1)
                                                                            );
                                                                            false -> xa_gtyp_strict_pid_bare_erasure_loop(Rem, Dyn, (N + 1))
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

%% Under `--strict-types`, rejects passing a typed `(pid M)` (or a container/closure carrying one) into a non-builtin
%% function or closure parameter of bare `pid` (or contravariantly passing `(fn (pid) ...)` where `(fn ((pid M)) ...)`
%% is expected).
xa_gtyp_strict_pid_chk_erasure(Hn, Args, Exps, State, Dyn) ->
    case (al_null(al_at(State, 10)) orelse
        (Args =:= nil orelse Args =:= []) orelse
        (Exps =:= nil orelse Exps =:= [])) of
        true -> true;
        false ->
            Ta = al_car(Args),
            Tk = al_car(Exps),
            case ((not (Ta =:= nil orelse Ta =:= [])) andalso
                (not (Tk =:= nil orelse Tk =:= [])) andalso
                al_truthy(xa_gtyp_strict_pid_bare_erasure_loop([al_cons(Ta, Tk)], Dyn, 0))) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected " ++ (xa_gtyp_fmt_eval(Tk, al_car(Dyn), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Ta, al_car(Dyn), nil)))))))));
                false -> xa_gtyp_strict_pid_chk_erasure(Hn, al_cdr(Args), al_cdr(Exps), State, Dyn)
            end
    end.

%% Explicit-stack walk testing whether an expected type contains a non-covariant container/nominal (`(pid M)`,
%% `(map K V)`, `(pair A B)`, `(future T)`, or a generic user type with an invariant/contravariant position) or a
%% function type directly or wrapped in `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, or `(values ...)`.
xa_gtyp_has_inv_container_loop(Stk, Subst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case (not (is_list(D) andalso D =/= [])) of
                true -> xa_gtyp_has_inv_container_loop(Rem, Subst);
                false -> case ((al_car(D) =:= "g") orelse (al_car(D) =:= "m")) of
                    true -> case (is_list(al_nth(1, D)) andalso
                        al_truthy(xa_gtyp_has_noncov_pos_p(
                            al_nth(1, D),
                            xa_gtyp_inv_mode(al_nth(1, D)),
                            0,
                            xa_list_len(al_nth(2, D)),
                            Subst
                        ))) of
                        true -> true;
                        false -> xa_gtyp_has_inv_container_loop(xa_rev_prepend(al_nth(2, D), Rem), Subst)
                    end;
                    false -> case (al_car(D) =:= "fn") of
                        true -> true;
                        false -> case ((al_car(D) =:= "?") andalso al_pairp(al_cdr(D))) of
                            true -> xa_gtyp_has_inv_container_loop(al_cons(al_nth(1, D), Rem), Subst);
                            false -> case al_truthy(xa_gtyp_or_p(D)) of
                                true -> xa_gtyp_has_inv_container_loop(xa_rev_prepend(al_nth(1, D), Rem), Subst);
                                false -> case ((al_car(D) =:= "values") andalso al_pairp(al_cdr(D))) of
                                    true -> xa_gtyp_has_inv_container_loop(xa_rev_prepend(al_nth(1, D), Rem), Subst);
                                    false -> xa_gtyp_has_inv_container_loop(Rem, Subst)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Tests whether expected type `tk` contains an invariant/contravariant container or function parameter.
xa_gtyp_has_inv_container_p(Tk, Subst) ->
    xa_gtyp_has_inv_container_loop([Tk], Subst).

%% Stably partitions parallel `(args, exps)` so every argument whose expected type contains a non-covariant container
%% precedes the remaining arguments, returning `(reordered-args . reordered-exps)`.
xa_gtyp_partition_inv_args(Args, Exps, Subst, InvA, InvE, RestA, RestE) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Exps =:= nil orelse Exps =:= [])) of
        true -> al_cons(xa_rev_prepend(InvA, xa_append_fast(lists:reverse(RestA), Args)), xa_rev_prepend(InvE, xa_append_fast(lists:reverse(RestE), Exps)));
        false -> case al_truthy(xa_gtyp_has_inv_container_p(al_car(Exps), Subst)) of
            true -> xa_gtyp_partition_inv_args(
                al_cdr(Args),
                al_cdr(Exps),
                Subst,
                al_cons(al_car(Args), InvA),
                al_cons(al_car(Exps), InvE),
                RestA,
                RestE
            );
            false -> xa_gtyp_partition_inv_args(
                al_cdr(Args),
                al_cdr(Exps),
                Subst,
                InvA,
                InvE,
                al_cons(al_car(Args), RestA),
                al_cons(al_car(Exps), RestE)
            )
        end
    end.

%% Explicit-stack walk testing whether any dereferenced node of a type term is a typed actor handle `("g" "pid" ...)`
%% or a user nominal in `" ?pidnoms"` whose declared fields transitively carry one, descending into heterogeneous
%% literal lists `("h" C lits)` and `"g" "vec"` literal element lists as well.
xa_gtyp_type_has_typed_pid_loop(Stk, Subst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case (D =:= nil orelse D =:= []) of
                true -> xa_gtyp_type_has_typed_pid_loop(Rem, Subst);
                false -> case is_list(D) of
                    true -> case al_truthy(xa_gtyp_nom_pid_p(D, Subst)) of
                        true -> true;
                        false -> xa_gtyp_type_has_typed_pid_loop(Rem, Subst)
                    end;
                    false -> case (not (is_list(D) andalso D =/= [])) of
                        true -> xa_gtyp_type_has_typed_pid_loop(Rem, Subst);
                        false -> case ((al_car(D) =:= "g") andalso (al_nth(1, D) =:= "pid")) of
                            true -> true;
                            false -> case ((al_car(D) =:= "g") orelse (al_car(D) =:= "m")) of
                                true -> case al_truthy(xa_gtyp_nom_pid_p(D, Subst)) of
                                    true -> true;
                                    false ->
                                        S1 = xa_rev_prepend(al_nth(2, D), Rem),
                                        Lits = xa_nth_safe(3, D),
                                        S2 = case (is_list(Lits) andalso Lits =/= []) of
                                            true -> xa_rev_prepend(Lits, S1);
                                            false -> S1
                                        end,
                                        xa_gtyp_type_has_typed_pid_loop(S2, Subst)
                                end;
                                false -> case (al_car(D) =:= "h") of
                                    true -> Lits_1 = xa_nth_safe(2, D),
                                    xa_gtyp_type_has_typed_pid_loop(
                                        case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                            true -> xa_rev_prepend(Lits_1, Rem);
                                            false -> Rem
                                        end,
                                        Subst
                                    );
                                    false -> case ((al_car(D) =:= "?") andalso al_pairp(al_cdr(D))) of
                                        true -> xa_gtyp_type_has_typed_pid_loop(al_cons(al_nth(1, D), Rem), Subst);
                                        false -> case al_truthy(xa_gtyp_or_p(D)) of
                                            true -> xa_gtyp_type_has_typed_pid_loop(xa_rev_prepend(al_nth(1, D), Rem), Subst);
                                            false -> case al_truthy(xa_gtyp_vn_p(D)) of
                                                true -> xa_gtyp_type_has_typed_pid_loop(al_cons(al_nth(2, D), Rem), Subst);
                                                false -> case ((al_car(D) =:= "u") andalso al_pairp(al_cdr(al_cdr(D)))) of
                                                    true -> xa_gtyp_type_has_typed_pid_loop([al_nth(1, D) | al_cons(al_nth(2, D), Rem)], Subst);
                                                    false -> case ((al_car(D) =:= "fn") andalso al_pairp(al_cdr(al_cdr(D)))) of
                                                        true -> xa_gtyp_type_has_typed_pid_loop(al_cons(al_nth(2, D), xa_rev_prepend(al_nth(1, D), Rem)), Subst);
                                                        false -> case ((al_car(D) =:= "values") andalso al_pairp(al_cdr(D))) of
                                                            true -> xa_gtyp_type_has_typed_pid_loop(xa_rev_prepend(al_nth(1, D), Rem), Subst);
                                                            false -> xa_gtyp_type_has_typed_pid_loop(Rem, Subst)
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

%% Explicit-stack walk testing whether any dereferenced node of a type term is the bare untyped `pid` of `self`,
%% `spawn` and `make-pid` (see `xa-gtyp-type-has-typed-pid-loop`).
xa_gtyp_type_has_bare_pid_loop(Stk, Subst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case (D =:= "pid") of
                true -> true;
                false -> case (not (is_list(D) andalso D =/= [])) of
                    true -> xa_gtyp_type_has_bare_pid_loop(Rem, Subst);
                    false -> case ((al_car(D) =:= "g") orelse (al_car(D) =:= "m")) of
                        true -> S1 = xa_rev_prepend(al_nth(2, D), Rem),
                        Lits = xa_nth_safe(3, D),
                        S2 = case (is_list(Lits) andalso Lits =/= []) of
                            true -> xa_rev_prepend(Lits, S1);
                            false -> S1
                        end,
                        xa_gtyp_type_has_bare_pid_loop(S2, Subst);
                        false -> case (al_car(D) =:= "h") of
                            true -> Lits_1 = xa_nth_safe(2, D),
                            xa_gtyp_type_has_bare_pid_loop(
                                case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                    true -> xa_rev_prepend(Lits_1, Rem);
                                    false -> Rem
                                end,
                                Subst
                            );
                            false -> case ((al_car(D) =:= "?") andalso al_pairp(al_cdr(D))) of
                                true -> xa_gtyp_type_has_bare_pid_loop(al_cons(al_nth(1, D), Rem), Subst);
                                false -> case al_truthy(xa_gtyp_or_p(D)) of
                                    true -> xa_gtyp_type_has_bare_pid_loop(xa_rev_prepend(al_nth(1, D), Rem), Subst);
                                    false -> case al_truthy(xa_gtyp_vn_p(D)) of
                                        true -> xa_gtyp_type_has_bare_pid_loop(al_cons(al_nth(2, D), Rem), Subst);
                                        false -> case ((al_car(D) =:= "u") andalso al_pairp(al_cdr(al_cdr(D)))) of
                                            true -> xa_gtyp_type_has_bare_pid_loop([al_nth(1, D) | al_cons(al_nth(2, D), Rem)], Subst);
                                            false -> case ((al_car(D) =:= "fn") andalso al_pairp(al_cdr(al_cdr(D)))) of
                                                true -> xa_gtyp_type_has_bare_pid_loop(al_cons(al_nth(2, D), xa_rev_prepend(al_nth(1, D), Rem)), Subst);
                                                false -> case ((al_car(D) =:= "values") andalso al_pairp(al_cdr(D))) of
                                                    true -> xa_gtyp_type_has_bare_pid_loop(xa_rev_prepend(al_nth(1, D), Rem), Subst);
                                                    false -> xa_gtyp_type_has_bare_pid_loop(Rem, Subst)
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

%% True iff type term `t0` contains the bare untyped `pid` anywhere inside it.
xa_gtyp_type_has_bare_pid_p(T0, Subst) ->
    xa_gtyp_type_has_bare_pid_loop([T0], Subst).

%% Fast predicate returning true iff type term `t0` contains a typed `(pid M)` anywhere inside it or in a nominal's fields.
xa_gtyp_type_has_typed_pid_p(T0, Subst) ->
    D = xa_gtyp_deref(T0, Subst),
    case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> case is_list(D) of
            true -> xa_gtyp_nom_pid_p(D, Subst);
            false -> case (not (is_list(D) andalso D =/= [])) of
                true -> nil;
                false -> xa_gtyp_type_has_typed_pid_loop([D], Subst)
            end
        end
    end.

%% Explicit-stack walk testing whether any dereferenced node of a type term is a rigid type parameter `("tp" ...)`.
xa_gtyp_type_has_tp_loop(Stk, Subst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case (not (is_list(D) andalso D =/= [])) of
                true -> xa_gtyp_type_has_tp_loop(Rem, Subst);
                false -> case (al_car(D) =:= "tp") of
                    true -> true;
                    false -> case ((al_car(D) =:= "g") orelse (al_car(D) =:= "m")) of
                        true -> S1 = xa_rev_prepend(al_nth(2, D), Rem),
                        Lits = xa_nth_safe(3, D),
                        S2 = case (is_list(Lits) andalso Lits =/= []) of
                            true -> xa_rev_prepend(Lits, S1);
                            false -> S1
                        end,
                        xa_gtyp_type_has_tp_loop(S2, Subst);
                        false -> case (al_car(D) =:= "h") of
                            true -> Lits_1 = xa_nth_safe(2, D),
                            xa_gtyp_type_has_tp_loop(
                                case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                    true -> xa_rev_prepend(Lits_1, Rem);
                                    false -> Rem
                                end,
                                Subst
                            );
                            false -> case ((al_car(D) =:= "?") andalso al_pairp(al_cdr(D))) of
                                true -> xa_gtyp_type_has_tp_loop(al_cons(al_nth(1, D), Rem), Subst);
                                false -> case al_truthy(xa_gtyp_or_p(D)) of
                                    true -> xa_gtyp_type_has_tp_loop(xa_rev_prepend(al_nth(1, D), Rem), Subst);
                                    false -> case al_truthy(xa_gtyp_vn_p(D)) of
                                        true -> xa_gtyp_type_has_tp_loop(al_cons(al_nth(2, D), Rem), Subst);
                                        false -> case ((al_car(D) =:= "u") andalso al_pairp(al_cdr(al_cdr(D)))) of
                                            true -> xa_gtyp_type_has_tp_loop([al_nth(1, D) | al_cons(al_nth(2, D), Rem)], Subst);
                                            false -> case ((al_car(D) =:= "fn") andalso al_pairp(al_cdr(al_cdr(D)))) of
                                                true -> xa_gtyp_type_has_tp_loop(al_cons(al_nth(2, D), xa_rev_prepend(al_nth(1, D), Rem)), Subst);
                                                false -> case ((al_car(D) =:= "values") andalso al_pairp(al_cdr(D))) of
                                                    true -> xa_gtyp_type_has_tp_loop(xa_rev_prepend(al_nth(1, D), Rem), Subst);
                                                    false -> xa_gtyp_type_has_tp_loop(Rem, Subst)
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

%% True iff type term `t0` contains a rigid type parameter `("tp" ...)` anywhere inside it.
xa_gtyp_type_has_tp_p(T0, Subst) ->
    D = xa_gtyp_deref(T0, Subst),
    case (not (is_list(D) andalso D =/= [])) of
        true -> nil;
        false -> xa_gtyp_type_has_tp_loop([D], Subst)
    end.

%% Joins two compatible types `d1` and `d2` after unification, preserving typed `(pid M)` protocols recursively across
%% nested containers under `--strict-types` (`strict-p`) instead of letting bare `pid` overwrite them; falls back to
%% `fb` with bottom slots filled from the partner (`xa-gtyp-bot-keep`) when `strict-p` is off or neither side mentions
%% a typed pid.
xa_gtyp_strict_pid_merge2(D1, D2, Fb, Dyn, StrictP) ->
    Fb1 = case (Fb =:= D2) of
        true -> xa_gtyp_bot_keep(D1, Fb, al_car(Dyn));
        false -> case (Fb =:= D1) of
            true -> xa_gtyp_bot_keep(D2, Fb, al_car(Dyn));
            false -> xa_gtyp_bot_keep(D1, xa_gtyp_bot_keep(D2, Fb, al_car(Dyn)), al_car(Dyn))
        end
    end,
    case (al_truthy(StrictP) andalso
        (al_truthy(xa_gtyp_type_has_typed_pid_p(D1, al_car(Dyn))) orelse
            al_truthy(xa_gtyp_type_has_typed_pid_p(D2, al_car(Dyn))))) of
        true ->
            Jr = xa_gtyp_join_eval(D1, D2, nil, Dyn, 0, true),
            case al_null(al_car(Jr)) of
                true -> al_cons(Fb1, Dyn);
                false -> al_cons(xa_gtyp_resolve_eval(al_car(Jr), al_car(al_cdr(Jr)), nil), al_cdr(Jr))
            end;
        false -> al_cons(Fb1, Dyn)
    end.

%% Tests for the bare untyped `pid` (the type of `self`, `spawn` and `make-pid` results) or its nullable `(? pid)`.
xa_gtyp_bare_pid_p(D) ->
    ((D =:= "pid") orelse
        ((is_list(D) andalso D =/= []) andalso
            (al_car(D) =:= "?") andalso
            al_pairp(al_cdr(D)) andalso
            (al_nth(1, D) =:= "pid"))).

%% True when a join meets a bare `pid` and a typed pid, a closed union of typed pids or a nullable one, in either
%% order: the gradual unification of the two takes whichever side comes last, which can drop the typed protocol.
xa_gtyp_pid_gradual_pair_p(D1, D2) ->
    case case al_truthy(xa_gtyp_bare_pid_p(D1)) of true -> xa_gtyp_typed_pids_p(D2); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_gtyp_bare_pid_p(D2)) of true -> xa_gtyp_typed_pids_p(D1); false -> nil end
    end.

%% `--strict-types` join of an `xa-gtyp-pid-gradual-pair-p` pair: the typed side, nullable when the bare side is,
%% so a container mixing a typed pid with `(self)` still checks every `send` read back out of it against the protocol.
xa_gtyp_pid_strict_join(D1, D2) ->
    D1Typed = xa_gtyp_typed_pids_p(D1),
    Typed = case al_truthy(D1Typed) of
        true -> D1;
        false -> D2
    end,
    Bare = case al_truthy(D1Typed) of
        true -> D2;
        false -> D1
    end,
    case (is_list(Bare) andalso Bare =/= []) of
        true -> xa_gtyp_mk_opt_k(Typed, true);
        false -> Typed
    end.

%% Resolve a literal slot read `(vec-ref|at target idx)` (`idx >= 1`) against struct/ADT metadata or match-narrowed
%% variant field types, falling back to `xa-gtyp-eval-vecref-prim` for primitive containers.
xa_gtyp_eval_vecref_slot(Hn, Arg0, Idx, T0, ArgsOrig, ArgVals, Env, St0, State, Dyn) ->
    Dyn1 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
    Vhit = case (is_atom(Arg0) andalso (not al_null(al_cdr(Env)))) of
        true -> xa_avl_get(al_str(Arg0), al_cdr(Env));
        false -> nil
    end,
    case ((not (Vhit =:= nil orelse Vhit =:= [])) andalso (Idx =< xa_list_len(al_cdr(Vhit)))) of
        true -> al_cons(al_nth((Idx - 1), al_cdr(Vhit)), Dyn1);
        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "g")) of
            true -> Tm = xa_sb_get_val((" ?typmeta:" ++ al_nth(1, T0)), St0),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> al_cons(nil, Dyn1);
                false -> case al_null(al_nth(3, Tm)) of
                    true -> Rawfields = al_nth(2, Tm),
                    case (Idx =< xa_list_len(Rawfields)) of
                        true ->
                            Tmap = xa_ta_bind_submap(al_nth(1, Tm), al_nth(2, T0), nil),
                            al_cons(xa_gtyp_raw_eval(al_nth((Idx - 1), Rawfields), Tmap, St0, nil), Dyn1);
                        false ->
                            al_cons(case al_truthy(al_at(State, 10)) of
    true -> "__unk__";
    false -> nil
end, Dyn1)
                    end;
                    false -> Tmap_1 = xa_ta_bind_submap(al_nth(1, Tm), al_nth(2, T0), nil),
                    xa_gtyp_adt_const_slot(al_nth(2, Tm), Idx, Tmap_1, St0, State, Dyn1)
                end
            end;
            false -> case (is_list(T0) andalso al_truthy(xa_typ_is_struct_p(T0))) of
                true -> Tm_1 = xa_sb_get_val((" ?typmeta:" ++ al_sub(T0, 7, al_len(T0))), St0),
                case ((not (Tm_1 =:= nil orelse Tm_1 =:= [])) andalso
                    al_null(al_nth(3, Tm_1)) andalso
                    (Idx =< xa_list_len(al_nth(2, Tm_1)))) of
                    true -> al_cons(xa_gtyp_raw_eval(al_nth((Idx - 1), al_nth(2, Tm_1)), xa_gtyp_tm_own_tmap(Tm_1), St0, nil), Dyn1);
                    false -> case ((not (Tm_1 =:= nil orelse Tm_1 =:= [])) andalso al_truthy(al_nth(3, Tm_1))) of
                        true -> xa_gtyp_adt_const_slot(al_nth(2, Tm_1), Idx, xa_gtyp_tm_own_tmap(Tm_1), St0, State, Dyn1);
                        false -> case ((not (Tm_1 =:= nil orelse Tm_1 =:= [])) andalso al_truthy(al_at(State, 10))) of
                            true -> al_cons("__unk__", Dyn1);
                            false -> xa_gtyp_nom_at_type(T0, Idx, Tm_1, St0, Dyn1)
                        end
                    end
                end;
                false -> case al_truthy(xa_gtyp_or_p(T0)) of
                    true -> xa_gtyp_eval_vecref_or(Hn, al_nth(1, T0), T0, Idx, ArgsOrig, ArgVals, Env, State, Dyn1);
                    false -> xa_gtyp_vecref_neg_chk(Hn, T0, Idx, State, xa_gtyp_eval_vecref_prim(T0, Dyn1))
                end
            end
        end
    end.

%% Joins a non-empty list of element types via `xa-gtyp-join2-strict` so `append` over typed pids or rigid type
%% parameters preserves their union under `--strict-types` instead of falling back to untyped `("h" "list")`.
xa_gtyp_append_join_strict(Xs, Acc, Dyn) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Acc, Dyn);
        false ->
            Jr = xa_gtyp_join2_strict(Acc, al_car(Xs), Dyn, true),
            case al_null(al_car(Jr)) of
                true -> al_cons(nil, al_cdr(Jr));
                false -> xa_gtyp_append_join_strict(al_cdr(Xs), al_car(Jr), al_cdr(Jr))
            end
    end.

%% Collects element types from `append` operands that are typed lists `("g" "list" (E))`, heterogeneous list literals
%% `("h" "list" lits)`, proper `("g" "pair" ...)` spines, `pairp`/`null`-refined rigid type parameters, or `"nil"`,
%% returning `(elems . t)` when any element carries a typed `(pid M)`, rigid `("tp" ...)`, nominal newtype, or function
%% type under `--strict-types`, else `nil`.
xa_gtyp_append_strict_elems(Xs, Subst, Acc, HasStrict) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case al_truthy(HasStrict) of
                true -> al_cons(lists:reverse(Acc), true);
                false -> nil
            end;
        false ->
            D = xa_gtyp_deref(al_car(Xs), Subst),
            case ((D =:= "nil") orelse (D =:= "__err__") orelse (xa_gtyp_tp_ref_kind(D) =:= "nil")) of
                true -> xa_gtyp_append_strict_elems(al_cdr(Xs), Subst, Acc, HasStrict);
                false -> case (xa_gtyp_tp_ref_kind(D) =:= "pair") of
                    true -> xa_gtyp_append_strict_elems(al_cdr(Xs), Subst, al_cons(xa_gtyp_tp_elem(D, "#e"), Acc), true);
                    false -> case ((is_list(D) andalso D =/= []) andalso
                        (al_car(D) =:= "g") andalso
                        (al_nth(1, D) =:= "list") andalso
                        (xa_list_len(al_nth(2, D)) =:= 1)) of
                        true -> El = al_car(al_nth(2, D)),
                        xa_gtyp_append_strict_elems(
                            al_cdr(Xs),
                            Subst,
                            al_cons(El, Acc),
                            case HasStrict of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case xa_gtyp_strict_keep_val_p(El, Subst) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xa_gtyp_type_has_tp_p(El, Subst)
                                    end
                            end
                        );
                        false -> case ((is_list(D) andalso D =/= []) andalso
                            (al_car(D) =:= "h") andalso
                            (al_nth(1, D) =:= "list") andalso
                            al_pairp(xa_nth_safe(2, D))) of
                            true -> Lits = xa_nth_safe(2, D),
                            xa_gtyp_append_strict_elems(
                                al_cdr(Xs),
                                Subst,
                                xa_rev_prepend(Lits, Acc),
                                case HasStrict of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case xa_gtyp_strict_any_keep_p(Lits, Subst) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                xa_gtyp_any_tp_p(Lits, Subst)
                                        end
                                end
                            );
                            false -> case ((is_list(D) andalso D =/= []) andalso
                                (al_car(D) =:= "g") andalso
                                (al_nth(1, D) =:= "pair") andalso
                                (xa_list_len(al_nth(2, D)) =:= 2)) of
                                true -> Sp = xa_gtyp_pair_spine(D, Subst, nil),
                                Es = al_car(Sp),
                                Tl = al_cdr(Sp),
                                All = case (Tl =:= "nil") of
                                    true -> Es;
                                    false -> case ((is_list(Tl) andalso Tl =/= []) andalso
                                        (al_car(Tl) =:= "g") andalso
                                        (al_nth(1, Tl) =:= "list") andalso
                                        (xa_list_len(al_nth(2, Tl)) =:= 1)) of
                                        true -> al_cons(al_car(al_nth(2, Tl)), Es);
                                        false -> case ((is_list(Tl) andalso Tl =/= []) andalso
                                            (al_car(Tl) =:= "h") andalso
                                            (al_nth(1, Tl) =:= "list") andalso
                                            al_pairp(xa_nth_safe(2, Tl))) of
                                            true -> xa_append_fast(xa_nth_safe(2, Tl), Es);
                                            false -> case (xa_gtyp_tp_ref_kind(Tl) =:= "pair") of
                                                true -> al_cons(xa_gtyp_tp_elem(Tl, "#e"), Es);
                                                false -> nil
                                            end
                                        end
                                    end
                                end,
                                case (All =:= nil orelse All =:= []) of
                                    true -> nil;
                                    false ->
                                        xa_gtyp_append_strict_elems(
                                            al_cdr(Xs),
                                            Subst,
                                            xa_rev_prepend(All, Acc),
                                            case HasStrict of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case xa_gtyp_strict_any_keep_p(All, Subst) of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            xa_gtyp_any_tp_p(All, Subst)
                                                    end
                                            end
                                        )
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Repeats `x` `n` times into a list tail-recursively.
xa_gtyp_repeat_val(N, X, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_gtyp_repeat_val((N - 1), X, al_cons(X, Acc))
    end.

%% Drops the first `n` elements of `xs` tail-recursively.
xa_gtyp_drop_n(N, Xs) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> Xs;
        false -> xa_gtyp_drop_n((N - 1), al_cdr(Xs))
    end.

%% Evaluates a list of AST expressions under `env`/`state`/`dyn`, returning `(types . dyn')`.
xa_gtyp_eval_exprs(Xs, Env, State, Dyn, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Dyn);
        false ->
            Er = xa_gtyp_eval(al_car(Xs), Env, nil, State, Dyn),
            xa_gtyp_eval_exprs(al_cdr(Xs), Env, State, al_cdr(Er), al_cons(al_car(Er), Acc))
    end.

%% Peels nested `("g" "pair" (A B))` cells off an `apply` tail argument to recover `rem-n` positional argument types,
%% returning `nil` when the tail structure does not match `rem-n`.
xa_gtyp_apply_peel_pairs(T0, RemN, Subst, Acc) ->
    D = xa_gtyp_deref(T0, Subst),
    case ((RemN =:= 0) andalso (D =:= "nil")) of
        true -> lists:reverse(Acc);
        false -> case ((RemN > 0) andalso
            (is_list(D) andalso D =/= []) andalso
            (al_car(D) =:= "g") andalso
            (al_nth(1, D) =:= "pair") andalso
            (xa_list_len(al_nth(2, D)) =:= 2)) of
            true -> xa_gtyp_apply_peel_pairs(
                al_nth(1, al_nth(2, D)),
                (RemN - 1),
                Subst,
                al_cons(al_nth(0, al_nth(2, D)), Acc)
            );
            false -> case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= "g") andalso
                (al_nth(1, D) =:= "list") andalso
                (xa_list_len(al_nth(2, D)) =:= 1)) of
                true -> xa_append_fast(lists:reverse(Acc), xa_gtyp_repeat_val(RemN, al_car(al_nth(2, D)), nil));
                false -> nil
            end
        end
    end.

%% Explicit-worklist extractor yielding `(elem-type . dyn')` for an `apply` spread tail across lists, heterogeneous
%% lists, proper pair spines, nullable lists, and unions of lists; returns `(nil . dyn')` if any member has unknown elements.
% local
xa_gtyp_apply_spread_loop(Stk, State, Dyn, Acc, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> case (Acc =:= nil orelse Acc =:= []) of
            true -> al_cons(nil, Dyn);
            false -> xa_gtyp_close_or_join(lists:reverse(Acc), State, Dyn)
        end;
        false -> case (N =< 0) of
            true -> al_cons(nil, Dyn);
            false -> D = xa_gtyp_deref(al_car(Stk), al_car(Dyn)),
            Rem = al_cdr(Stk),
            case (D =:= "nil") of
                true -> xa_gtyp_apply_spread_loop(Rem, State, Dyn, Acc, (N - 1));
                false -> case ((is_list(D) andalso D =/= []) andalso
                    (al_car(D) =:= "g") andalso
                    (al_nth(1, D) =:= "list") andalso
                    (xa_list_len(al_nth(2, D)) =:= 1)) of
                    true -> xa_gtyp_apply_spread_loop(Rem, State, Dyn, al_cons(al_car(al_nth(2, D)), Acc), (N - 1));
                    false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "h") andalso (al_nth(1, D) =:= "list")) of
                        true -> R = xa_gtyp_hlist_elem(xa_nth_safe(2, D), State, Dyn),
                        case al_null(al_car(R)) of
                            true -> al_cons(nil, al_cdr(R));
                            false -> xa_gtyp_apply_spread_loop(Rem, State, al_cdr(R), al_cons(al_car(R), Acc), (N - 1))
                        end;
                        false -> case ((is_list(D) andalso D =/= []) andalso
                            (al_car(D) =:= "g") andalso
                            (al_nth(1, D) =:= "pair") andalso
                            (xa_list_len(al_nth(2, D)) =:= 2)) of
                            true -> Es = xa_gtyp_pair_elems(D, State, al_car(Dyn)),
                            case al_null((is_list(Es) andalso Es =/= [])) of
                                true -> al_cons(nil, Dyn);
                                false -> xa_gtyp_apply_spread_loop(Rem, State, Dyn, xa_rev_prepend(Es, Acc), (N - 1))
                            end;
                            false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?") andalso al_pairp(al_cdr(D))) of
                                true -> xa_gtyp_apply_spread_loop(al_cons(al_nth(1, D), Rem), State, Dyn, Acc, (N - 1));
                                false -> case al_truthy(xa_gtyp_or_p(D)) of
                                    true -> xa_gtyp_apply_spread_loop(xa_rev_prepend(al_nth(1, D), Rem), State, Dyn, Acc, (N - 1));
                                    false -> al_cons(nil, Dyn)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Returns `(list arg-types orig-exprs dyn)` when `rem-vals` has a statically known wrong arity for `want`, else `nil`.
% local
xa_gtyp_apply_bad_arity(Want, RemVals, RemOrig, Env, State, Dyn) ->
    case (RemVals =:= nil orelse RemVals =:= []) of
        true -> nil;
        false ->
            Sv = xa_air_rt_s_split_last(RemVals, nil),
            Pvals = al_car(Sv),
            Lval = al_cdr(Sv),
            So = case (is_list(RemOrig) andalso RemOrig =/= []) of
                true -> xa_air_rt_s_split_last(RemOrig, nil);
                false -> [nil]
            end,
            Porig = al_car(So),
            Lorig = al_cdr(So),
            Npre = xa_list_len(Pvals),
            Dlval = xa_gtyp_deref(Lval, al_car(Dyn)),
            case (Npre > Want) of
                true -> [Pvals, Porig, Dyn];
                false -> case ((Lorig =:= nil orelse Lorig =:= []) orelse
                    (Dlval =:= "nil") orelse
                    ((is_list(Lorig) andalso Lorig =/= []) andalso
                        (al_car(Lorig) =:= quote) andalso
                        al_pairp(al_cdr(Lorig)) andalso
                        al_null(al_nth(1, Lorig)))) of
                    true -> case (Npre =:= Want) of
                        true -> nil;
                        false -> [Pvals, Porig, Dyn]
                    end;
                    false -> case ((is_list(Lorig) andalso Lorig =/= []) andalso
                        is_atom(al_car(Lorig)) andalso
                        (xa_bi_name(al_str(al_car(Lorig))) =:= "list") andalso
                        al_truthy(xa_gtyp_builtin_head_p(al_str(al_car(Lorig)), Env, State))) of
                        true -> Telems = al_cdr(Lorig),
                        case ((Npre + xa_list_len(Telems)) =:= Want) of
                            true -> nil;
                            false ->
                                Er = xa_gtyp_eval_exprs(Telems, Env, State, Dyn, nil),
                                [xa_append_fast(Pvals, al_car(Er)), xa_append_fast(Porig, Telems), al_cdr(Er)]
                        end;
                        false -> case ((is_list(Dlval) andalso Dlval =/= []) andalso
                            (al_car(Dlval) =:= "g") andalso
                            (al_nth(1, Dlval) =:= "pair") andalso
                            (xa_list_len(al_nth(2, Dlval)) =:= 2)) of
                            true -> Spn = xa_gtyp_pair_spine(Dlval, al_car(Dyn), nil),
                            case ((al_cdr(Spn) =:= "nil") andalso (not ((Npre + xa_list_len(al_car(Spn))) =:= Want))) of
                                true -> [xa_append_fast(Pvals, al_car(Spn)), nil, Dyn];
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% 6-arg entry point of `xa-gtyp-apply-args-opt` with `spread-p = nil` (for `strict-pid` and `vecn` callers).
xa_gtyp_apply_args(Ft, RemVals, RemOrig, Env, State, Dyn) ->
    xa_gtyp_apply_args_opt(Ft, RemVals, RemOrig, Env, State, Dyn, nil).

%% Reconstructs positional `(arg-types orig-exprs dyn' exact-p)` for `(apply fn prefix... tail)` against callee type
%% `ft` when `tail` is `nil`, a literal `(list ...)`, a typed/heterogeneous/union list (when `spread-p` is set), or a
%% `(pair ...)` chain; falls back to `ft`'s parameter types (`exact-p = nil`) on unknown tail shapes so
%% `xa-gtyp-chk-apply-claims` still binds open vars.
xa_gtyp_apply_args_opt(Ft, RemVals, RemOrig, Env, State, Dyn, SpreadP) ->
    Fps = al_nth(1, Ft),
    case (RemVals =:= nil orelse RemVals =:= []) of
        true -> [Fps, nil, Dyn, nil];
        false ->
            Want = xa_list_len(Fps),
            Sp = al_at(State, 10),
            Sv = xa_air_rt_s_split_last(RemVals, nil),
            Pvals = al_car(Sv),
            Lval = al_cdr(Sv),
            So = case (is_list(RemOrig) andalso RemOrig =/= []) of
                true -> xa_air_rt_s_split_last(RemOrig, nil);
                false -> [nil]
            end,
            Porig = al_car(So),
            Lorig = al_cdr(So),
            Npre = xa_list_len(Pvals),
            Dlval = xa_gtyp_deref(Lval, al_car(Dyn)),
            case ((Lorig =:= nil orelse Lorig =:= []) orelse
                (al_truthy(Sp) andalso al_truthy(SpreadP) andalso (Dlval =:= "nil")) orelse
                ((is_list(Lorig) andalso Lorig =/= []) andalso
                    (al_car(Lorig) =:= quote) andalso
                    al_pairp(al_cdr(Lorig)) andalso
                    al_null(al_nth(1, Lorig)))) of
                true -> case (al_truthy(Sp) orelse (Npre =:= Want)) of
                    true -> [Pvals, Porig, Dyn, true];
                    false -> [Fps, nil, Dyn, nil]
                end;
                false -> case ((is_list(Lorig) andalso Lorig =/= []) andalso
                    is_atom(al_car(Lorig)) andalso
                    (xa_bi_name(al_str(al_car(Lorig))) =:= "list") andalso
                    al_truthy(xa_gtyp_builtin_head_p(al_str(al_car(Lorig)), Env, State))) of
                    true -> Telems = al_cdr(Lorig),
                    Nt = xa_list_len(Telems),
                    case (al_truthy(Sp) orelse ((Npre + Nt) =:= Want)) of
                        true ->
                            Er = xa_gtyp_eval_exprs(Telems, Env, State, Dyn, nil),
                            [xa_append_fast(Pvals, al_car(Er)), xa_append_fast(Porig, Telems), al_cdr(Er), true];
                        false -> [Fps, nil, Dyn, nil]
                    end;
                    false -> case ((is_list(Dlval) andalso Dlval =/= []) andalso
                        (al_car(Dlval) =:= "g") andalso
                        (al_nth(1, Dlval) =:= "list") andalso
                        (xa_list_len(al_nth(2, Dlval)) =:= 1) andalso
                        (Npre =< Want)) of
                        true -> [
                            xa_append_fast(Pvals, xa_gtyp_repeat_val((Want - Npre), al_car(al_nth(2, Dlval)), nil)),
                            nil,
                            Dyn,
                            true
                        ];
                        false -> case ((is_list(Dlval) andalso Dlval =/= []) andalso
                            (al_car(Dlval) =:= "g") andalso
                            (al_nth(1, Dlval) =:= "pair") andalso
                            (xa_list_len(al_nth(2, Dlval)) =:= 2) andalso
                            (Npre =< Want)) of
                            true -> Peeled = xa_gtyp_apply_peel_pairs(Dlval, (Want - Npre), al_car(Dyn), nil),
                            case (not (Peeled =:= nil orelse Peeled =:= [])) of
                                true -> [xa_append_fast(Pvals, Peeled), nil, Dyn, true];
                                false -> case (al_truthy(Sp) andalso al_truthy(SpreadP)) of
                                    true -> Spn = xa_gtyp_pair_spine(Dlval, al_car(Dyn), nil),
                                    case (al_cdr(Spn) =:= "nil") of
                                        true -> [xa_append_fast(Pvals, al_car(Spn)), nil, Dyn, true];
                                        false ->
                                            Sr = xa_gtyp_apply_spread_loop([Dlval], State, Dyn, nil, 64),
                                            case (not al_null(al_car(Sr))) of
                                                true -> [xa_append_fast(Pvals, xa_gtyp_repeat_val((Want - Npre), al_car(Sr), nil)), nil, al_cdr(Sr), true];
                                                false -> case (Npre > 0) of
                                                    true -> [xa_append_fast(Pvals, xa_gtyp_drop_n(Npre, Fps)), nil, al_cdr(Sr), nil];
                                                    false -> [Fps, nil, al_cdr(Sr), nil]
                                                end
                                            end
                                    end;
                                    false -> case ((Npre > 0) andalso (Npre =< Want)) of
                                        true -> [xa_append_fast(Pvals, xa_gtyp_drop_n(Npre, Fps)), nil, Dyn, nil];
                                        false -> [Fps, nil, Dyn, nil]
                                    end
                                end
                            end;
                            false -> case (al_truthy(Sp) andalso
                                al_truthy(SpreadP) andalso
                                (Npre =< Want) andalso
                                (((is_list(Dlval) andalso Dlval =/= []) andalso
                                        (al_car(Dlval) =:= "h") andalso
                                        (al_nth(1, Dlval) =:= "list")) orelse
                                    al_truthy(xa_gtyp_or_p(Dlval)) orelse
                                    ((is_list(Dlval) andalso Dlval =/= []) andalso
                                        (al_car(Dlval) =:= "?") andalso
                                        al_pairp(al_cdr(Dlval))))) of
                                true -> Sr_1 = xa_gtyp_apply_spread_loop([Dlval], State, Dyn, nil, 64),
                                case (not al_null(al_car(Sr_1))) of
                                    true -> [
                                        xa_append_fast(Pvals, xa_gtyp_repeat_val((Want - Npre), al_car(Sr_1), nil)),
                                        nil,
                                        al_cdr(Sr_1),
                                        true
                                    ];
                                    false -> case (Npre > 0) of
                                        true -> [xa_append_fast(Pvals, xa_gtyp_drop_n(Npre, Fps)), nil, al_cdr(Sr_1), nil];
                                        false -> [Fps, nil, al_cdr(Sr_1), nil]
                                    end
                                end;
                                false -> case ((Npre > 0) andalso (Npre =< Want)) of
                                    true -> [xa_append_fast(Pvals, xa_gtyp_drop_n(Npre, Fps)), nil, Dyn, nil];
                                    false -> case (al_truthy(Sp) andalso (Npre > Want)) of
                                        true -> [Pvals, Porig, Dyn, true];
                                        false -> [Fps, nil, Dyn, nil]
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when `(apply f ...)` has no prefix arguments and a spread tail statically known to be empty (`nil`, `'()`,
%% `(list)`, or a `null`-refined type parameter).
xa_gtyp_apply_known_empty_p(RemVals, RemOrig, Env, State, Subst) ->
    case ((is_list(RemVals) andalso RemVals =/= []) andalso al_null(al_cdr(RemVals))) of
        true ->
            D = xa_gtyp_deref(al_car(RemVals), Subst),
            Lo = case (is_list(RemOrig) andalso RemOrig =/= []) of
                true -> al_car(RemOrig);
                false -> nil
            end,
            case (D =:= "nil") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (xa_gtyp_tp_ref_kind(D) =:= "nil") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (is_list(RemOrig) andalso RemOrig =/= []) of
                                true ->
                                    case (Lo =:= nil orelse Lo =:= []) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case ((is_list(Lo) andalso Lo =/= []) andalso
                                                (al_car(Lo) =:= quote) andalso
                                                al_pairp(al_cdr(Lo)) andalso
                                                al_null(al_nth(1, Lo))) of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case (is_list(Lo) andalso Lo =/= []) of
                                                        true ->
                                                            case is_atom(al_car(Lo)) of
                                                                true ->
                                                                    case (xa_bi_name(al_str(al_car(Lo))) =:= "list") of
                                                                        true ->
                                                                            case al_truthy(xa_gtyp_builtin_head_p(al_str(al_car(Lo)), Env, State)) of
                                                                                true ->
                                                                                    al_null(al_cdr(Lo));
                                                                                false -> nil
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
            end;
        false -> nil
    end.

%% True when every member of a union type `ms` is a valid proper-list tail for `apply`/`spawn`/`append`.
xa_gtyp_proper_list_tail_all_p(Ms, Subst, StrictP, N) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_truthy(xa_gtyp_proper_list_tail_ok_p(al_car(Ms), Subst, StrictP, N)) of
            true -> xa_gtyp_proper_list_tail_all_p(al_cdr(Ms), Subst, StrictP, N);
            false -> nil
        end
    end.

%% True when `t0` can be a proper list at runtime (`nil`, `list`, `(list T)`, proper `(pair ...)` spine, `?`/union of
%% proper lists, or gradual unknown/`uv`). Rejects non-lists (`i64`, `str`, `vec`, ...) and dotted pairs `(cons 1 2)`.
xa_gtyp_proper_list_tail_ok_p(T0, Subst, StrictP, N) ->
    case (N =< 0) of
        true -> true;
        false ->
            D = xa_gtyp_deref(T0, Subst),
            case ((D =:= nil orelse D =:= []) orelse
                (D =:= "__err__") orelse
                (D =:= "list") orelse
                (D =:= "nil") orelse
                (D =:= "pair")) of
                true -> true;
                false -> case al_null((is_list(D) andalso D =/= [])) of
                    true -> nil;
                    false -> case (al_car(D) =:= "uv") of
                        true -> true;
                        false -> case ((al_car(D) =:= "h") andalso (al_nth(1, D) =:= "list")) of
                            true -> true;
                            false -> case (((al_car(D) =:= "g") orelse (al_car(D) =:= "m")) andalso (al_nth(1, D) =:= "list")) of
                                true -> true;
                                false -> case ((al_car(D) =:= "g") andalso
                                    (al_nth(1, D) =:= "pair") andalso
                                    (xa_list_len(al_nth(2, D)) =:= 2)) of
                                    true -> xa_gtyp_proper_list_tail_ok_p(al_nth(1, al_nth(2, D)), Subst, StrictP, (N - 1));
                                    false -> case (al_car(D) =:= "?") of
                                        true -> xa_gtyp_proper_list_tail_ok_p(al_nth(1, D), Subst, StrictP, (N - 1));
                                        false -> case al_truthy(xa_gtyp_or_p(D)) of
                                            true -> xa_gtyp_proper_list_tail_all_p(al_nth(1, D), Subst, StrictP, (N - 1));
                                            false -> case (al_car(D) =:= "tp") of
                                                true -> Rk = xa_gtyp_tp_ref_kind(D),
                                                case al_truthy(StrictP) of
                                                    true -> ((Rk =:= "nil") orelse (Rk =:= "list") orelse (Rk =:= "pair"));
                                                    false ->
                                                        ((Rk =:= nil orelse Rk =:= []) orelse
                                                            (Rk =:= "nil") orelse
                                                            (Rk =:= "list") orelse
                                                            (Rk =:= "pair"))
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

%% Validates under `--strict-types` that the final spread argument of `apply` or `spawn` can be a proper list at
%% runtime, rejecting non-lists (`i64`, `str`, `vec`) and improper dotted pairs (`(cons 1 2)`).
xa_gtyp_chk_apply_tail(Hn, RemVals, State, Subst) ->
    case ((RemVals =:= nil orelse RemVals =:= []) orelse al_null(al_at(State, 10))) of
        true -> true;
        false ->
            Dlval = xa_gtyp_deref(al_cdr(xa_air_rt_s_split_last(RemVals, nil)), Subst),
            case al_truthy(xa_gtyp_proper_list_tail_ok_p(Dlval, Subst, true, 64)) of
                true -> true;
                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": " ++ (Hn ++ (" spread argument must be a typed list under --strict-types, got " ++ xa_gtyp_fmt_eval(Dlval, Subst, nil)))))))
            end
    end.

%% Validates that `xa-try`'s argument `ft` is a 0-argument callable (or gradual unknown/unification variable),
%% rejecting non-functions and non-nullary functions so runtime `xa-try expects a 0-arg function` cannot escape.
xa_gtyp_chk_xatry_thunk(Ft, State, Subst) ->
    D = xa_gtyp_deref(Ft, Subst),
    case ((D =:= nil orelse D =:= []) orelse (D =:= "fn") orelse (D =:= "__err__")) of
        true -> true;
        false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "uv")) of
            true -> true;
            false -> case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= "tp") andalso
                (xa_gtyp_tp_ref_kind(D) =:= "fn")) of
                true -> true;
                false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "fn")) of
                    true -> case al_pairp(al_nth(1, D)) of
                        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": xa-try expects a 0-argument thunk, got " ++ (al_str(xa_list_len(al_nth(1, D))) ++ "-arg function")))));
                        false -> true
                    end;
                    false -> error(("Type error in " ++ (al_at(State, 0) ++ (": xa-try expects a 0-argument thunk, got " ++ xa_gtyp_fmt_eval(D, Subst, nil)))))
                end
            end
        end
    end.

%% Rejects non-list or improper-pair arguments to `append` under `--strict-types` so `(append xs 42)` cannot be typed
%% as a proper `list` and crash downstream `car`/`cdr` with `Expected pair`.
xa_gtyp_chk_append_args(Xs, State, Subst) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_at(State, 10))) of
        true -> true;
        false ->
            D = xa_gtyp_deref(al_car(Xs), Subst),
            case al_truthy(xa_gtyp_proper_list_tail_ok_p(D, Subst, true, 64)) of
                true -> xa_gtyp_chk_append_args(al_cdr(Xs), State, Subst);
                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to append expected list, got " ++ xa_gtyp_fmt_eval(D, Subst, nil)))))
            end
    end.

%% True when any dereferenced type in `ts` is gradual `any` (`nil`).
xa_gtyp_any_nil_p(Ts, Subst) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_null(xa_gtyp_deref(al_car(Ts), Subst)) of
            true -> true;
            false -> xa_gtyp_any_nil_p(al_cdr(Ts), Subst)
        end
    end.

%% Positional `--strict-types` `apply`/`spawn` check covering both monomorphic and generic callees: exact positional
%% lists run `xa-gtyp-call-fn-type` so concrete and repeated-type-parameter mismatches never get swallowed, while
%% generic callees receiving an `any` element run `xa-gtyp-chk-apply-claims` first so open variables absorb opaque `#ap`.
xa_gtyp_apply_strict_pos(Hn, Ft0, RemVals, RemOrig, Env, State, Dyn) ->
    Ap = xa_gtyp_apply_args_opt(Ft0, RemVals, RemOrig, Env, State, Dyn, true),
    case al_truthy(al_nth(3, Ap)) of
        true ->
            case (al_truthy(xa_gtyp_has_uv_ge_p(al_nth(1, Ft0), 0, al_car(Dyn))) andalso
                al_truthy(xa_gtyp_any_nil_p(al_nth(0, Ap), al_car(al_nth(2, Ap))))) of
                true ->
                    Dyn1 = xa_gtyp_chk_apply_claims(Hn, RemVals, RemOrig, al_nth(1, Ft0), Env, State, al_nth(2, Ap)),
                    xa_gtyp_call_fn_type(Hn, Ft0, al_nth(0, Ap), al_nth(1, Ap), Env, State, Dyn1);
                false ->
                    R0 = xa_gtyp_call_fn_type(Hn, Ft0, al_nth(0, Ap), al_nth(1, Ap), Env, State, al_nth(2, Ap)),
                    Dyn1_1 = xa_gtyp_chk_apply_claims(Hn, RemVals, RemOrig, al_nth(1, Ft0), Env, State, al_cdr(R0)),
                    al_cons(al_car(R0), Dyn1_1)
            end;
        false ->
            Dyn1_2 = xa_gtyp_chk_apply_claims(Hn, RemVals, RemOrig, al_nth(1, Ft0), Env, State, al_nth(2, Ap)),
            xa_gtyp_call_fn_type(Hn, Ft0, al_nth(0, Ap), al_nth(1, Ap), Env, State, Dyn1_2)
    end.

%% Check an `apply`-shaped call (`apply` or strict-mode `spawn`) against callee type `ft0`: rejects non-function or
%% `functionp`-refined rigid callables with arguments (in every mode once the instance owes a negative effect
%% obligation, `xa-gtyp-tp-fn-neg-chk`), rejects untyped callables receiving typed `(pid ...)` under
%% `--strict-types`, validates the spread tail is a proper list, reconstructs positional arg types under
%% `--strict-types`, and checks claims/effects.
xa_gtyp_eval_apply_like(Hn, ArgsOrig, ArgVals, Env, State, Dyn) ->
    Ft0 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
    case ((is_list(Ft0) andalso Ft0 =/= []) andalso (al_car(Ft0) =:= "tp")) of
        true -> case (xa_gtyp_tp_ref_kind(Ft0) =:= "fn") of
            true ->
                case (al_truthy(al_at(State, 10)) andalso
                    (not al_truthy(xa_gtyp_apply_known_empty_p(
                        al_cdr(ArgVals),
                        case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
                            true -> al_cdr(ArgsOrig);
                            false -> nil
                        end,
                        Env,
                        State,
                        al_car(Dyn)
                    )))) of
                    true -> error(("Type error in " ++ (al_at(State, 0) ++ (": cannot " ++ (Hn ++ (" functionp-refined type parameter of type " ++ (xa_gtyp_fmt_eval(Ft0, al_car(Dyn), nil) ++ " with arguments under --strict-types")))))));
                    false ->
                        _Tl = xa_gtyp_chk_apply_tail(Hn, al_cdr(ArgVals), State, al_car(Dyn)),
                        _Ng = xa_gtyp_tp_fn_neg_chk(Hn, Ft0, State, al_car(Dyn)),
                        _Sl0 = case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
                            true -> xa_gtyp_chk_strict_lam_args([al_car(ArgsOrig)], nil, State, Dyn);
                            false -> true
                        end,
                        al_cons(case (Hn =:= "spawn") of
    true -> "pid";
    false -> case al_truthy(al_at(State, 10)) of
        true -> xa_gtyp_tp_elem(Ft0, "#r");
        false -> nil
    end
end, Dyn)
                end;
            false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected function, got " ++ xa_gtyp_fmt_eval(Ft0, al_car(Dyn), nil)))))))
        end;
        false -> case (al_truthy(al_at(State, 10)) andalso
            ((Ft0 =:= nil orelse Ft0 =:= []) orelse (Ft0 =:= "fn")) andalso
            al_truthy(xa_gtyp_any_typed_pid_p(al_cdr(ArgVals), al_car(Dyn)))) of
            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": cannot " ++ (Hn ++ " untyped callable to typed (pid ...) argument under --strict-types")))));
            false -> case ((is_list(Ft0) andalso Ft0 =/= []) andalso (al_car(Ft0) =:= "fn")) of
                true -> _Tl_1 = xa_gtyp_chk_apply_tail(Hn, al_cdr(ArgVals), State, al_car(Dyn)),
                Sp = al_at(State, 10),
                StrictPidArgs = case al_truthy(Sp) of
                    true ->
                        xa_gtyp_any_typed_pid_p(al_cdr(ArgVals), al_car(Dyn));
                    false -> nil
                end,
                StrictPid = case StrictPidArgs of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case case al_truthy(Sp) of
                            true ->
                                xa_gtyp_any_typed_pid_p(al_nth(1, Ft0), al_car(Dyn));
                            false -> nil
                        end of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case al_truthy(Sp) of
                                    true ->
                                        xa_gtyp_type_has_tp_p(["values", al_nth(1, Ft0)], al_car(Dyn));
                                    false -> nil
                                end
                        end
                end,
                HasVn = xa_vlu_type_has_vn_p(Ft0, al_car(Dyn)),
                IsRest = ((is_list(ArgsOrig) andalso ArgsOrig =/= []) andalso
                    is_atom(al_car(ArgsOrig)) andalso
                    (not al_null(al_car(ArgsOrig))) andalso
                    (not al_null(xa_sb_get((" ?rest:" ++ al_str(al_car(ArgsOrig))), al_at(State, 3))))),
                StrictPos = case al_truthy(Sp) of
                    true ->
                        ((HasVn =:= nil orelse HasVn =:= []) andalso
                            (IsRest =:= nil orelse IsRest =:= []) andalso
                            (not (al_truthy(xa_gtyp_has_uv_ge_p(al_nth(1, Ft0), 0, al_car(Dyn))) andalso
                                al_truthy(xa_gtyp_any_tp_p(al_cdr(ArgVals), al_car(Dyn))))));
                    false -> nil
                end,
                _Pe = case (al_truthy(StrictPidArgs) andalso
                    al_truthy(xa_gtyp_type_has_bare_pid_p(["values", al_nth(1, Ft0)], al_car(Dyn)))) of
                    true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" cannot pass typed (pid ...) to bare pid function " ++ xa_gtyp_fmt_eval(Ft0, al_car(Dyn), nil)))))));
                    false -> true
                end,
                _Sl0_1 = case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
                    true -> xa_gtyp_chk_strict_lam_args([al_car(ArgsOrig)], nil, State, Dyn);
                    false -> true
                end,
                RemOrig = case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
                    true -> al_cdr(ArgsOrig);
                    false -> nil
                end,
                R = case al_truthy(StrictPid) of
                    true -> Ap = xa_gtyp_apply_args(Ft0, al_cdr(ArgVals), RemOrig, Env, State, Dyn),
                    case al_truthy(al_nth(3, Ap)) of
                        true ->
                            R0 = xa_gtyp_call_fn_type(Hn, Ft0, al_nth(0, Ap), al_nth(1, Ap), Env, State, al_nth(2, Ap)),
                            Dyn1 = xa_gtyp_chk_apply_claims(Hn, al_cdr(ArgVals), RemOrig, al_nth(1, Ft0), Env, State, al_cdr(R0)),
                            al_cons(al_car(R0), Dyn1);
                        false ->
                            Tl = xa_gtyp_deref(al_cdr(xa_air_rt_s_split_last(al_cdr(ArgVals), nil)), al_car(Dyn)),
                            _Rt = case (al_truthy(Sp) andalso (is_list(Tl) andalso Tl =/= []) andalso (al_car(Tl) =:= "tp")) of
                                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": " ++ (Hn ++ (" spread argument must be a typed list under --strict-types, got " ++ xa_gtyp_fmt_eval(Tl, al_car(Dyn), nil)))))));
                                false -> true
                            end,
                            Dyn1_1 = xa_gtyp_chk_apply_claims(Hn, al_cdr(ArgVals), RemOrig, al_nth(1, Ft0), Env, State, al_nth(2, Ap)),
                            xa_gtyp_call_fn_type(Hn, Ft0, al_nth(0, Ap), al_nth(1, Ap), Env, State, Dyn1_1)
                    end;
                    false -> case al_truthy(HasVn) of
                        true -> xa_vlu_apply_vn(Hn, Ft0, ArgsOrig, ArgVals, Env, State, Dyn);
                        false -> case al_truthy(StrictPos) of
                            true -> xa_gtyp_apply_strict_pos(Hn, Ft0, al_cdr(ArgVals), RemOrig, Env, State, Dyn);
                            false -> Bad = case (al_truthy(Sp) andalso
                                (HasVn =:= nil orelse HasVn =:= []) andalso
                                (IsRest =:= nil orelse IsRest =:= [])) of
                                true -> xa_gtyp_apply_bad_arity(xa_list_len(al_nth(1, Ft0)), al_cdr(ArgVals), RemOrig, Env, State, Dyn);
                                false -> nil
                            end,
                            case (not (Bad =:= nil orelse Bad =:= [])) of
                                true -> xa_gtyp_call_fn_type(Hn, Ft0, al_nth(0, Bad), al_nth(1, Bad), Env, State, al_nth(2, Bad));
                                false ->
                                    Dyn1_2 = xa_gtyp_chk_apply_claims(Hn, al_cdr(ArgVals), RemOrig, al_nth(1, Ft0), Env, State, Dyn),
                                    xa_gtyp_call_fn_type(Hn, Ft0, al_nth(1, Ft0), nil, Env, State, Dyn1_2)
                            end
                        end
                    end
                end,
                case (Hn =:= "spawn") of
                    true -> al_cons("pid", al_cdr(R));
                    false -> R
                end;
                false -> case ((Ft0 =:= nil orelse Ft0 =:= []) orelse
                    (Ft0 =:= "fn") orelse
                    (Ft0 =:= "__err__") orelse
                    ((is_list(Ft0) andalso Ft0 =/= []) andalso (al_car(Ft0) =:= "uv"))) of
                    true -> _Tl_2 = xa_gtyp_chk_apply_tail(Hn, al_cdr(ArgVals), State, al_car(Dyn)),
                    nil;
                    false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected function, got " ++ xa_gtyp_fmt_eval(Ft0, al_car(Dyn), nil)))))))
                end
            end
        end
    end.

%% Joins a fold's initial accumulator type `tinit` and step-result type `tret`: preserves typed `(pid M)` protocols
%% (including nested containers) under `--strict-types` instead of letting bare `pid` overwrite them via gradual
%% unification.
xa_gtyp_strict_fold_acc_join(Tinit, Tret, Dyn, StrictP) ->
    case (Tinit =:= "__err__") of
        true -> al_cons(Tret, Dyn);
        false -> case (Tret =:= "__err__") of
            true -> al_cons(Tinit, Dyn);
            false -> case ((Tinit =:= nil orelse Tinit =:= []) orelse
                al_truthy(xa_gtyp_ea_p(Tinit)) orelse
                al_truthy(xa_gtyp_ja_p(Tinit))) of
                true -> al_cons(xa_gtyp_fold_unk_join(Tinit, Tret, al_car(Dyn)), Dyn);
                false -> case ((Tret =:= nil orelse Tret =:= []) orelse
                    al_truthy(xa_gtyp_ea_p(Tret)) orelse
                    al_truthy(xa_gtyp_ja_p(Tret))) of
                    true -> al_cons(xa_gtyp_fold_unk_join(Tret, Tinit, al_car(Dyn)), Dyn);
                    false -> case al_truthy(xa_gtyp_ja_wash_p(Tinit, Tret, al_car(Dyn))) of
                        true -> xa_gtyp_join2_strict(Tinit, Tret, Dyn, StrictP);
                        false -> case (al_truthy(StrictP) andalso al_truthy(xa_gtyp_pid_gradual_pair_p(Tinit, Tret))) of
                            true -> al_cons(xa_gtyp_pid_strict_join(Tinit, Tret), Dyn);
                            false -> Ur = xa_gtyp_unify_one(Tinit, Tret, Dyn),
                            case al_truthy(al_car(Ur)) of
                                true ->
                                    Dyn5 = al_cdr(Ur),
                                    xa_gtyp_strict_pid_merge2(Tinit, Tret, xa_gtyp_bot_keep(Tinit, Tret, al_car(Dyn5)), Dyn5, StrictP);
                                false ->
                                    Ur2 = xa_gtyp_unify_one(Tret, Tinit, Dyn),
                                    case al_truthy(al_car(Ur2)) of
                                        true ->
                                            Dyn5_1 = al_cdr(Ur2),
                                            xa_gtyp_strict_pid_merge2(
                                                Tret,
                                                Tinit,
                                                xa_gtyp_bot_keep(Tret, Tinit, al_car(Dyn5_1)),
                                                Dyn5_1,
                                                StrictP
                                            );
                                        false -> al_cons(["u", Tinit, Tret], Dyn)
                                    end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Summarizes the value type of a dereferenced record `tm` for map-level operations (`map-fold`, `map-merge`):
%% returns `('open . dyn)` for open records, `('empty . dyn)` for empty closed records, `('het . dyn)` for plain
%% non-effect heterogeneous records in gradual mode, or `(val-type . dyn)` (closed union when strict or carrying
%% effects, negative obligations, or typed pids).
xa_gtyp_rec_val_type(Tm, Dyn, StrictP) ->
    Fv = xa_gtrec_flat(Tm, al_car(Dyn)),
    Fs = xa_gtrec_f_fields(Fv),
    case al_truthy(xa_gtrec_f_open(Fv)) of
        true -> al_cons(open, Dyn);
        false ->
            Ftys = xa_gtrec_field_types(Fs, nil),
            case (Ftys =:= nil orelse Ftys =:= []) of
                true -> al_cons(empty, Dyn);
                false ->
                    Jr = xa_gtyp_join_list(Ftys, Dyn, StrictP),
                    Jv = al_car(Jr),
                    Dyn1 = al_cdr(Jr),
                    Sub = al_car(Dyn1),
                    case ((Jv =:= nil orelse Jv =:= []) orelse (Jv =:= "__het__") orelse al_truthy(xa_gtyp_ja_p(Jv))) of
                        true ->
                            case (al_truthy(StrictP) orelse
                                al_truthy(xa_gtyp_type_has_eff_p(Ftys)) orelse
                                al_truthy(xa_gtyp_any_neg_p(Ftys, Sub)) orelse
                                al_truthy(xa_gtyp_any_typed_pid_p(Ftys, Sub))) of
                                true -> al_cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(Ftys, Sub, nil)), Dyn1);
                                false -> al_cons(het, Dyn1)
                            end;
                        false -> al_cons(Jv, Dyn1)
                    end
            end
    end.

%% Joins two map key/value slot types `a` and `b` for record/map merging: closes heterogeneous joins to `(or a b)`
%% when `strict-p` or when either slot carries effects, negative obligations, or typed pids; returns `('wide . dyn)`
%% only in plain gradual mode.
xa_gtyp_merge_slot_closed(A, B, Dyn, StrictP) ->
    Jr = xa_gtyp_join2_strict(A, B, Dyn, true),
    Jv = al_car(Jr),
    Dyn1 = al_cdr(Jr),
    Sub = al_car(Dyn1),
    case (not ((Jv =:= nil orelse Jv =:= []) orelse (Jv =:= "__het__") orelse al_truthy(xa_gtyp_ja_p(Jv)))) of
        true -> al_cons(Jv, Dyn1);
        false ->
            PairLs = [A, B],
            case (al_truthy(StrictP) orelse
                al_truthy(xa_gtyp_type_has_eff_p(PairLs)) orelse
                al_truthy(xa_gtyp_any_neg_p(PairLs, Sub)) orelse
                al_truthy(xa_gtyp_any_typed_pid_p(PairLs, Sub))) of
                true -> al_cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(PairLs, Sub, nil)), Dyn1);
                false -> al_cons(wide, Dyn1)
            end
    end.

%% Merges a closed record `rec-t` with a typed or inferred map `map-t` (`("g"|"m" "map" (K V))`): returns
%% `(result-type . dyn)`, or `nil` when widening to bare `map` is required.
xa_gtyp_rec_merge_map(RecT, MapT, Dyn, StrictP) ->
    Rr = xa_gtyp_rec_val_type(RecT, Dyn, StrictP),
    case (al_car(Rr) =:= empty) of
        true -> al_cons(MapT, al_cdr(Rr));
        false -> case ((al_car(Rr) =:= open) orelse (al_car(Rr) =:= het)) of
            true -> nil;
            false -> Rv = al_car(Rr),
            Dyn1 = al_cdr(Rr),
            Mk = al_nth(0, al_nth(2, MapT)),
            Mv = al_nth(1, al_nth(2, MapT)),
            Rk = xa_gtyp_merge_slot_closed("sym", Mk, Dyn1, StrictP),
            case (al_car(Rk) =:= wide) of
                true -> nil;
                false ->
                    Rv2 = xa_gtyp_merge_slot_closed(Rv, Mv, al_cdr(Rk), StrictP),
                    case (al_car(Rv2) =:= wide) of
                        true -> nil;
                        false -> al_cons(["g", "map", [al_car(Rk), al_car(Rv2)]], al_cdr(Rv2))
                    end
            end
        end
    end.

%% Widens a variable-index update `(vec-set|put tup idx val)` when `val` does not fit every slot of `tup`: under
%% `--strict-types` (or whenever any slot/value carries positive effects or typed pids), produces
%% `(vec <joined-or-union>)` instead of `(vec any)` so slot types, effects, and `(pid M)` protocols stay sound,
%% while gradual negative-obligation cases keep `xa-gtyp-vecset-widen`.
xa_gtyp_vecset_tuple_dyn(T0, Ts, Tval, State, Dyn1) ->
    StrictP = al_at(State, 10),
    All = al_cons(Tval, Ts),
    Sub = al_car(Dyn1),
    MustClose = case StrictP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_gtyp_any_typed_pid_p(All, Sub) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_truthy(xa_gtyp_any_neg_p(All, Sub))) of
                        true ->
                            xa_gtyp_type_has_eff_p(All);
                        false -> nil
                    end
            end
    end,
    case (not al_truthy(MustClose)) of
        true -> al_cons(xa_gtyp_vecset_widen(T0, Tval, ["g", "vec", [nil]], Sub), Dyn1);
        false ->
            Jr = xa_gtyp_join_list(All, Dyn1, StrictP),
            Jt = al_car(Jr),
            Dyn2 = al_cdr(Jr),
            El = case ((Jt =:= nil orelse Jt =:= []) orelse (Jt =:= "__het__") orelse al_truthy(xa_gtyp_ja_p(Jt))) of
                true -> xa_gtyp_mk_or(xa_gtyp_resolve_list(All, al_car(Dyn2), nil));
                false -> Jt
            end,
            al_cons(["g", "vec", [El]], Dyn2)
    end.

%% Types a dynamic-index read of heterogeneous vector literal slots `lits`: closes to a union under `--strict-types`
%% for concrete slots (or whenever any slot carries typed pids, strict newtypes, or positive effects without negative
%% obligations), while keeping gradual `ja` (and `lib/result`'s rigid-`tp` dynamic-index coercion) otherwise.
xa_gtyp_vecref_het_dyn(Lits, State, Dyn1) ->
    Sub = al_car(Dyn1),
    case (not (is_list(Lits) andalso Lits =/= [])) of
        true -> al_cons(nil, Dyn1);
        false -> case ((al_truthy(al_at(State, 10)) andalso
                al_null(xa_gtyp_any_tp_p(Lits, Sub)) andalso
                al_null(xa_gtyp_any_nil_p(Lits, Sub))) orelse
            al_truthy(xa_gtyp_any_typed_pid_p(Lits, Sub)) orelse
            al_truthy(xa_gtyp_strict_any_nt_p(Lits, Sub)) orelse
            ((not al_truthy(xa_gtyp_any_neg_p(Lits, Sub))) andalso al_truthy(xa_gtyp_type_has_eff_p(Lits)))) of
            true -> Jr = xa_gtyp_join_list(Lits, Dyn1, al_at(State, 10)),
            Jt = al_car(Jr),
            Dyn2 = al_cdr(Jr),
            El = case ((Jt =:= nil orelse Jt =:= []) orelse (Jt =:= "__het__") orelse al_truthy(xa_gtyp_ja_p(Jt))) of
                true -> xa_gtyp_mk_or(xa_gtyp_resolve_list(Lits, al_car(Dyn2), nil));
                false -> Jt
            end,
            al_cons(El, Dyn2);
            false -> al_cons(xa_gtyp_mk_ja(xa_gtyp_resolve_list(Lits, Sub, nil)), Dyn1)
        end
    end.

%% Types a dynamic-index or slot-0 `(vec-ref|at nom idx)` on a nominal struct/ADT `t0`: slot 0 yields its header
%% type (`sym` for structs, `i64` for ADTs); a dynamic index under `--strict-types` (or when fields carry positive
%% effects without negative obligations, or typed pids) closes to the union of the header and all field types.
xa_gtyp_vecref_nom_dyn(Hn, T0, Idx, State, Dyn1) ->
    St0 = al_at(State, 3),
    Nm = case (is_list(T0) andalso al_truthy(xa_typ_is_struct_p(T0))) of
        true -> al_sub(T0, 7, al_len(T0));
        false -> case ((is_list(T0) andalso T0 =/= []) andalso
            (al_car(T0) =:= "g") andalso
            (not al_truthy(xa_str_in(al_nth(1, T0), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future"))) andalso
            al_null(xa_gtrec_name_p(al_nth(1, T0)))) of
            true -> al_nth(1, T0);
            false -> nil
        end
    end,
    Tm = case (Nm =:= nil orelse Nm =:= []) of
        true -> nil;
        false -> xa_sb_get_val((" ?typmeta:" ++ Nm), St0)
    end,
    case (Tm =:= nil orelse Tm =:= []) of
        true -> xa_gtyp_vecref_neg_chk(Hn, T0, Idx, State, xa_gtyp_eval_vecref_prim(T0, Dyn1));
        false ->
            HdrTy = case al_truthy(al_nth(3, Tm)) of
                true -> "i64";
                false -> "sym"
            end,
            case (is_number(Idx) andalso (not is_float(Idx)) andalso (Idx =:= 0)) of
                true -> al_cons(HdrTy, Dyn1);
                false ->
                    Tmap = case (is_list(T0) andalso T0 =/= []) of
                        true -> xa_ta_bind_submap(al_nth(1, Tm), al_nth(2, T0), nil);
                        false -> xa_gtyp_tm_own_tmap(Tm)
                    end,
                    Rawts = case al_truthy(al_nth(3, Tm)) of
                        true -> xa_data_vars_raw_types(al_nth(2, Tm), nil);
                        false -> al_nth(2, Tm)
                    end,
                    Ftys = xa_gtyp_raw_list(Rawts, Tmap, St0, nil),
                    All = al_cons(HdrTy, Ftys),
                    Sub = al_car(Dyn1),
                    case (al_truthy(al_at(State, 10)) orelse
                        al_truthy(xa_gtyp_any_typed_pid_p(All, Sub)) orelse
                        ((not al_truthy(xa_gtyp_any_neg_p(All, Sub))) andalso al_truthy(xa_gtyp_type_has_eff_p(All)))) of
                        true -> al_cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(All, Sub, nil)), Dyn1);
                        false -> xa_gtyp_vecref_neg_chk(Hn, T0, Idx, State, xa_gtyp_eval_vecref_prim(T0, Dyn1))
                    end
            end
    end.

%% True when any type term in `ts` contains a rigid type parameter `("tp" ...)`.
xa_gtyp_any_tp_p(Ts, Subst) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_type_has_tp_p(al_car(Ts), Subst)) of
            true -> true;
            false -> xa_gtyp_any_tp_p(al_cdr(Ts), Subst)
        end
    end.

%% True when dereferenced `t0` names a user struct or ADT (monomorphic `"struct:..."` or generic `("g" Name ...)`).
xa_gtyp_nom_struct_or_adt_p(T0) ->
    case case is_list(T0) of true -> xa_typ_is_struct_p(T0); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((is_list(T0) andalso T0 =/= []) andalso
                (al_car(T0) =:= "g") andalso
                (not al_truthy(xa_str_in(al_nth(1, T0), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future"))) andalso
                al_null(xa_gtrec_name_p(al_nth(1, T0))))
    end.

%% Joins a non-empty list of types `ts`, closing heterogeneous results to `(or ...)` so neither `--strict-types` nor
%% typed-pid/effect slots decay to `any`.
xa_gtyp_close_or_join(Ts, State, Dyn) ->
    Jr = xa_gtyp_join_list(Ts, Dyn, al_at(State, 10)),
    Jt = al_car(Jr),
    Dyn2 = al_cdr(Jr),
    El = case ((Jt =:= nil orelse Jt =:= []) orelse (Jt =:= "__het__") orelse al_truthy(xa_gtyp_ja_p(Jt))) of
        true -> xa_gtyp_mk_or(xa_gtyp_resolve_list(Ts, al_car(Dyn2), nil));
        false -> Jt
    end,
    al_cons(El, Dyn2).

%% Types a constant-index `(vec-ref|at adt idx)` (`idx >= 1`) on an ADT: collects slot `idx` across every variant
%% holding it and returns their union under `--strict-types` or when carrying typed pids/effects/negative obligations.
xa_gtyp_adt_const_slot(Vars, Idx, Tmap, St0, State, Dyn1) ->
    Nt = xa_gtyp_adt_held_slots(Vars, Idx, Tmap, St0, nil),
    case (Nt =:= nil orelse Nt =:= []) of
        true -> al_cons(case al_truthy(al_at(State, 10)) of
    true -> "__unk__";
    false -> nil
end, Dyn1);
        false -> case (al_truthy(al_at(State, 10)) orelse
            al_truthy(xa_gtyp_type_has_eff_p(Nt)) orelse
            al_truthy(xa_gtyp_any_typed_pid_p(Nt, al_car(Dyn1))) orelse
            al_truthy(xa_gtyp_any_neg_p(Nt, al_car(Dyn1)))) of
            true -> al_cons(case al_null(al_cdr(Nt)) of
    true -> al_car(Nt);
    false -> xa_gtyp_mk_or(Nt)
end, Dyn1);
            false -> al_cons(xa_gtyp_adt_slot_type(Vars, Idx, Tmap, St0), Dyn1)
        end
    end.

%% Types a read from a heterogeneous list `("h" "list" lits)`: closes `lits` to a union under `--strict-types` or when
%% any element carries typed pids or positive effects (without negative obligations), else returns gradual `any`.
xa_gtyp_hlist_elem(Lits, State, Dyn) ->
    Sub = al_car(Dyn),
    case ((is_list(Lits) andalso Lits =/= []) andalso
        (al_truthy(al_at(State, 10)) orelse
            al_truthy(xa_gtyp_any_typed_pid_p(Lits, Sub)) orelse
            ((not al_truthy(xa_gtyp_any_neg_p(Lits, Sub))) andalso al_truthy(xa_gtyp_type_has_eff_p(Lits))))) of
        true -> xa_gtyp_close_or_join(Lits, State, Dyn);
        false -> al_cons(nil, Dyn)
    end.

%% Walks a `("g" "pair" (A B))` chain tail-recursively, returning `(elems-in-order . terminal-tail)`.
xa_gtyp_pair_spine(T0, Subst, Acc) ->
    D = xa_gtyp_deref(T0, Subst),
    case ((is_list(D) andalso D =/= []) andalso
        (al_car(D) =:= "g") andalso
        (al_nth(1, D) =:= "pair") andalso
        (xa_list_len(al_nth(2, D)) =:= 2)) of
        true -> xa_gtyp_pair_spine(al_nth(1, al_nth(2, D)), Subst, al_cons(al_nth(0, al_nth(2, D)), Acc));
        false -> al_cons(lists:reverse(Acc), D)
    end.

%% Walks `idx` steps down a `("g" "pair" ...)` chain for constant-index `nth`/`elt`.
xa_gtyp_pair_nth_step(Cur, Idx, State, Dyn) ->
    D = xa_gtyp_deref(Cur, al_car(Dyn)),
    case (D =:= "nil") of
        true -> al_cons("nil", Dyn);
        false -> case ((is_list(D) andalso D =/= []) andalso
            (al_car(D) =:= "g") andalso
            (al_nth(1, D) =:= "pair") andalso
            (xa_list_len(al_nth(2, D)) =:= 2)) of
            true -> case (Idx == 0) of
                true -> al_cons(xa_gtyp_resolve_eval(al_nth(0, al_nth(2, D)), al_car(Dyn), nil), Dyn);
                false -> xa_gtyp_pair_nth_step(al_nth(1, al_nth(2, D)), (Idx - 1), State, Dyn)
            end;
            false -> case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= "g") andalso
                (al_nth(1, D) =:= "list") andalso
                (xa_list_len(al_nth(2, D)) =:= 1)) of
                true -> al_cons(xa_gtyp_resolve_eval(al_car(al_nth(2, D)), al_car(Dyn), nil), Dyn);
                false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "h") andalso (al_nth(1, D) =:= "list")) of
                    true -> xa_gtyp_hlist_elem(xa_nth_safe(2, D), State, Dyn);
                    false -> case (xa_gtyp_tp_ref_kind(D) =:= "pair") of
                        true -> al_cons(case al_truthy(al_at(State, 10)) of
    true -> xa_gtyp_tp_elem(D, "#e");
    false -> nil
end, Dyn);
                        false -> al_cons(nil, Dyn)
                    end
                end
            end
        end
    end.

%% Collects all element types of a proper `("g" "pair" ...)` spine (`nil` when improper/unknown).
xa_gtyp_pair_elems(T0, State, Subst) ->
    Sp = xa_gtyp_pair_spine(T0, Subst, nil),
    Es = al_car(Sp),
    Tl = al_cdr(Sp),
    case (Tl =:= "nil") of
        true -> Es;
        false -> case ((is_list(Tl) andalso Tl =/= []) andalso
            (al_car(Tl) =:= "g") andalso
            (al_nth(1, Tl) =:= "list") andalso
            (xa_list_len(al_nth(2, Tl)) =:= 1)) of
            true -> xa_append_fast(Es, [al_car(al_nth(2, Tl))]);
            false -> case ((is_list(Tl) andalso Tl =/= []) andalso
                (al_car(Tl) =:= "h") andalso
                (al_nth(1, Tl) =:= "list") andalso
                al_pairp(xa_nth_safe(2, Tl))) of
                true -> xa_append_fast(Es, xa_nth_safe(2, Tl));
                false -> case (xa_gtyp_tp_ref_kind(Tl) =:= "pair") of
                    true -> case al_truthy(al_at(State, 10)) of
                        true -> xa_append_fast(Es, [xa_gtyp_tp_elem(Tl, "#e")]);
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Types `(nth idx pair)` and `(elt pair idx)` on a `("g" "pair" ...)` chain: steps exact literal indices and closes
%% dynamic indices to a union under `--strict-types` or when elements carry typed pids/positive effects.
xa_gtyp_pair_nth(Idx, T0, State, Dyn) ->
    case (is_number(Idx) andalso (not is_float(Idx)) andalso (Idx >= 0)) of
        true -> xa_gtyp_pair_nth_step(T0, Idx, State, Dyn);
        false ->
            All = xa_gtyp_pair_elems(T0, State, al_car(Dyn)),
            case ((is_list(All) andalso All =/= []) andalso
                (al_truthy(al_at(State, 10)) orelse
                    al_truthy(xa_gtyp_any_typed_pid_p(All, al_car(Dyn))) orelse
                    ((not al_truthy(xa_gtyp_any_neg_p(All, al_car(Dyn)))) andalso
                        al_truthy(xa_gtyp_type_has_eff_p(All))))) of
                true -> xa_gtyp_close_or_join(All, State, Dyn);
                false -> al_cons(nil, Dyn)
            end
    end.

%% Types `(reverse p)` on a `("g" "pair" ...)` chain: preserves single-element `(pair A nil)` and joins multi-element
%% proper spines into `(list E)` (closing heterogeneous spines under `--strict-types` or typed-pid/effect elements).
xa_gtyp_reverse_pair(T0, State, Dyn) ->
    Sub = al_car(Dyn),
    Sp = xa_gtyp_pair_spine(T0, Sub, nil),
    Es = al_car(Sp),
    Tl = al_cdr(Sp),
    case ((Tl =:= "nil") andalso (is_list(Es) andalso Es =/= []) andalso al_null(al_cdr(Es))) of
        true -> al_cons(T0, Dyn);
        false ->
            All = xa_gtyp_pair_elems(T0, State, Sub),
            case (All =:= nil orelse All =:= []) of
                true -> al_cons(nil, Dyn);
                false ->
                    Jr = xa_gtyp_join_list(All, Dyn, al_at(State, 10)),
                    Jt = al_car(Jr),
                    Dyn1 = al_cdr(Jr),
                    case (Jt =:= "__het__") of
                        true -> case (al_truthy(al_at(State, 10)) orelse
                            al_truthy(xa_gtyp_any_typed_pid_p(All, al_car(Dyn1))) orelse
                            ((not al_truthy(xa_gtyp_any_neg_p(All, al_car(Dyn1)))) andalso
                                al_truthy(xa_gtyp_type_has_eff_p(All)))) of
                            true -> al_cons(["g", "list", [xa_gtyp_mk_or(xa_gtyp_resolve_list(All, al_car(Dyn1), nil))]], Dyn1);
                            false -> al_cons(xa_gtyp_mk_het_list(All, al_car(Dyn1)), Dyn1)
                        end;
                        false -> case (Jt =:= nil orelse Jt =:= []) of
                            true -> al_cons("list", Dyn1);
                            false -> al_cons(["g", "list", [Jt]], Dyn1)
                        end
                    end
            end
    end.

%% Extracts the element type of a typed list, proper pair spine, or heterogeneous list for `assoc`/`member`, or `nil`.
xa_gtyp_seq_list_elem(T1, State, Dyn) ->
    Uw = xa_gtyp_unwrap_opt_loop(T1, al_car(Dyn), nil),
    D = al_car(Uw),
    case ((is_list(D) andalso D =/= []) andalso
        (al_car(D) =:= "g") andalso
        (al_nth(1, D) =:= "list") andalso
        (xa_list_len(al_nth(2, D)) =:= 1)) of
        true -> al_cons(xa_gtyp_resolve_eval(al_car(al_nth(2, D)), al_car(Dyn), nil), Dyn);
        false -> case ((is_list(D) andalso D =/= []) andalso
            (al_car(D) =:= "g") andalso
            (al_nth(1, D) =:= "pair") andalso
            (xa_list_len(al_nth(2, D)) =:= 2)) of
            true -> All = xa_gtyp_pair_elems(D, State, al_car(Dyn)),
            case (is_list(All) andalso All =/= []) of
                true -> xa_gtyp_close_or_join(All, State, Dyn);
                false -> al_cons(nil, Dyn)
            end;
            false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "h") andalso (al_nth(1, D) =:= "list")) of
                true -> xa_gtyp_hlist_elem(xa_nth_safe(2, D), State, Dyn);
                false -> al_cons(nil, Dyn)
            end
        end
    end.

%% Types `(assoc k xs)` and `(member x xs)` on typed lists/pairs/heterogeneous lists: `assoc` returns `(? E)` under
%% `--strict-types` (or when elements carry typed pids); `member` returns `(list E)` when elements carry typed pids or
%% rigid type parameters (preserving `-> bool` predicate uses of `(member s strs)`), else falls back to gradual `any`.
xa_gtyp_eval_assoc_member(Hn, T1, State, Dyn) ->
    case (T1 =:= "nil") of
        true -> al_cons("nil", Dyn);
        false -> case ((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "tp")) of
            true -> case (xa_gtyp_tp_ref_kind(T1) =:= "nil") of
                true -> al_cons("nil", Dyn);
                false -> case (Hn =:= "assoc") of
                    true -> xa_gtyp_vecref_neg_chk(
                        Hn,
                        T1,
                        nil,
                        State,
                        al_cons(case al_truthy(al_at(State, 10)) of
                            true -> xa_gtyp_mk_opt(xa_gtyp_tp_elem(T1, "#0"));
                            false -> nil
                        end, Dyn)
                    );
                    false -> xa_gtyp_vecref_neg_chk(
                        Hn,
                        T1,
                        nil,
                        State,
                        al_cons(case al_truthy(al_at(State, 10)) of
                            true -> xa_gtyp_mk_opt(xa_gtyp_tp_derived(T1, "#m", "pair"));
                            false -> nil
                        end, Dyn)
                    )
                end
            end;
            false -> Er = xa_gtyp_seq_list_elem(T1, State, Dyn),
            El = al_car(Er),
            Dyn1 = al_cdr(Er),
            Sub = al_car(Dyn1),
            case (El =:= nil orelse El =:= []) of
                true -> nil;
                false -> case (Hn =:= "assoc") of
                    true -> case (al_truthy(al_at(State, 10)) orelse al_truthy(xa_gtyp_type_has_typed_pid_p(El, Sub))) of
                        true -> al_cons(xa_gtyp_mk_opt(El), Dyn1);
                        false -> nil
                    end;
                    false -> case (al_truthy(xa_gtyp_type_has_typed_pid_p(El, Sub)) orelse
                        al_truthy(xa_gtyp_strict_keep_val_p(El, Sub)) orelse
                        (al_truthy(al_at(State, 10)) andalso al_truthy(xa_gtyp_type_has_tp_p(El, Sub)))) of
                        true -> al_cons(["g", "list", [El]], Dyn1);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Types a dynamic-index `(vec-get-or tup idx def)` on a tuple: closes all slot types plus `def` to a union under
%% `--strict-types` or when any member carries typed pids/positive effects, preserving gradual fallback otherwise.
xa_gtyp_tuple_getor_dyn(Hn, T0, Ts, Tdef, State, Dyn1) ->
    All = al_cons(Tdef, Ts),
    Sub = al_car(Dyn1),
    case (al_truthy(al_at(State, 10)) orelse
        al_truthy(xa_gtyp_any_typed_pid_p(All, Sub)) orelse
        ((not al_truthy(xa_gtyp_any_neg_p(All, Sub))) andalso al_truthy(xa_gtyp_type_has_eff_p(All)))) of
        true -> xa_gtyp_close_or_join(All, State, Dyn1);
        false ->
            _K = xa_gtyp_neg_kept_chk(Hn, [T0, Tdef], nil, State, Sub),
            al_cons(nil, Dyn1)
    end.

%% Result type of `(xa-try thunk)` for evaluated thunk type `ft`: under `--strict-types`, returns the exact
%% disjoint tagged-tuple union `(or (tuple 'ok R) (tuple 'err str))` whenever the thunk has a known return type `R`
%% (or `(tuple 'err str)` for diverging `"__err__"`), so `(at r 1)` cannot erase `R` to gradual `any` while
%% `(if (eq (at r 0) 'ok) (at r 1) ...)` narrows `(at r 1)` cleanly to `R`.
xa_gtyp_xatry_ret(Ft, State, Subst) ->
    D = xa_gtyp_deref(Ft, Subst),
    case (al_truthy(al_at(State, 10)) andalso (is_list(D) andalso D =/= []) andalso (al_car(D) =:= "fn")) of
        true ->
            R = xa_gtyp_deref(al_nth(2, D), Subst),
            case (R =:= nil orelse R =:= []) of
                true -> "vec";
                false -> case (R =:= "__err__") of
                    true -> ["g", "tuple", ["sym:err", "str"]];
                    false -> Rr = xa_gtyp_resolve_eval(al_nth(2, D), Subst, nil),
                    xa_gtyp_mk_or([["g", "tuple", ["sym:ok", Rr]], ["g", "tuple", ["sym:err", "str"]]])
                end
            end;
        false -> "vec"
    end.

%% Continuation handler for `xa-gtyp-cont-at` kind-12 frames (`xa-try`, `catch-return`, `return-val`): runs
%% `xa-gtyp-chk-any-args` and preserves strict results of `xa-try` under `--strict-types`.
xa_gtyp_cont_at_12(Val, Fr, Rem, State, Dyn) ->
    Dyn1 = xa_gtyp_chk_any_args(al_at(Fr, 3), [Val], State, Dyn),
    Rt = case (al_at(Fr, 3) =:= "xa-try") of
        true -> xa_gtyp_xatry_ret(Val, State, al_car(Dyn1));
        false -> al_at(Fr, 1)
    end,
    xa_gtyp_cont(Rt, al_at(Fr, 2), Rem, State, Dyn1).

%% Types `car`/`cadr` on a heterogeneous list `base` (`("h" "list" lits)`), preserving optional wrapping `optp`.
xa_gtyp_hlist_car_res(Base, Optp, State, Dyn) ->
    R = xa_gtyp_hlist_elem(xa_nth_safe(2, Base), State, Dyn),
    al_cons(case al_null(al_car(R)) of
    true -> nil;
    false -> xa_gtyp_opt_res(al_car(R), Optp, al_car(al_cdr(R)))
end, al_cdr(R)).

%% True when `cdr`/`cddr` on heterogeneous list `base` should preserve its element list under `--strict-types`
%% (leaving negative-obligation lists to fail at `cdr` via `xa-gtyp-read-neg-chk`).
xa_gtyp_hlist_cdr_keep_p(Base, State, Subst) ->
    case (is_list(Base) andalso Base =/= []) of
        true ->
            case (al_car(Base) =:= "h") of
                true ->
                    case (al_nth(1, Base) =:= "list") of
                        true ->
                            case al_truthy(al_at(State, 10)) of
                                true ->
                                    al_null(xa_gtyp_eff_claim_neg_p(Base, Subst));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
%% protocols (or nominal newtypes, function types, or rigid type parameters under `--strict-types`) to `(or ...)` so
%% widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
xa_gtrec_common_type_close(Fields, Subst) ->
    Ct = xa_gtrec_common_type_loop(
        al_cdr(Fields),
        Subst,
        xa_gtyp_resolve_eval(al_nth(2, al_car(Fields)), Subst, nil)
    ),
    case (not (Ct =:= nil orelse Ct =:= [])) of
        true -> Ct;
        false ->
            Ftys = xa_gtrec_field_types(Fields, nil),
            case (al_truthy(xa_gtyp_any_typed_pid_p(Ftys, Subst)) orelse
                al_truthy(xa_gtyp_strict_any_keep_p(Ftys, Subst))) of
                true -> xa_gtyp_mk_or(xa_gtyp_resolve_list(Ftys, Subst, nil));
                false -> nil
            end
    end.

%% Worker of `xa-gtrec-common-type-close` checking whether every remaining field resolves to `acc`.
xa_gtrec_common_type_loop(Fields, Subst, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false -> case (xa_gtyp_resolve_eval(al_nth(2, al_car(Fields)), Subst, nil) =:= Acc) of
            true -> xa_gtrec_common_type_loop(al_cdr(Fields), Subst, Acc);
            false -> nil
        end
    end.

%% Types `(vec-set|put v idx val)` on bare `"vec"` or heterogeneous `("h" "vec" lits)`: preserves closed element unions
%% for literal heterogeneous vectors under `--strict-types` or when slots/value carry typed pids.
xa_gtyp_vecset_het_arm(Hn, T0, T1, Tval, State, Dyn) ->
    Dyn2 = xa_gtyp_chk_arg_pairs(Hn, [T1], ["i64"], State, Dyn),
    Lits = case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h")) of
        true -> xa_nth_safe(2, T0);
        false -> nil
    end,
    Sub = al_car(Dyn2),
    case ((is_list(Lits) andalso Lits =/= []) andalso
        (al_truthy(al_at(State, 10)) orelse
            al_truthy(xa_gtyp_any_typed_pid_p(al_cons(Tval, Lits), Sub)))) of
        true -> xa_gtyp_vecset_tuple_dyn(T0, Lits, Tval, State, Dyn2);
        false -> al_cons(xa_gtyp_vecset_widen(T0, Tval, "vec", Sub), Dyn2)
    end.

%% Types `at`/`vec-ref` on a closed union by checking negative-obligation refusal first, then joining each member's element type.
xa_gtyp_eval_vecref_or(Hn, Ms, T0, Idx, ArgsOrig, ArgVals, Env, State, Dyn) ->
    _Nc = xa_gtyp_vecref_neg_chk(Hn, T0, Idx, State, al_cons(nil, Dyn)),
    xa_gtyp_eval_vecref_or_loop(Hn, Ms, ArgsOrig, ArgVals, Env, State, Dyn, nil).

%% Worker of `xa-gtyp-eval-vecref-or`.
xa_gtyp_eval_vecref_or_loop(Hn, Ms, ArgsOrig, ArgVals, Env, State, Dyn, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> xa_mty_join_all(lists:reverse(Acc), nil, Dyn);
        false ->
            R = xa_gtyp_eval_vecref(Hn, ArgsOrig, al_cons(al_car(Ms), al_cdr(ArgVals)), Env, State, Dyn),
            xa_gtyp_eval_vecref_or_loop(
                Hn,
                al_cdr(Ms),
                ArgsOrig,
                ArgVals,
                Env,
                State,
                al_cdr(R),
                al_cons(al_car(R), Acc)
            )
    end.

%% Types `vec-set`/`put` on a closed union by checking the index and value against every member and joining the results.
xa_gtyp_eval_vecset_or(Hn, Ms, ArgsOrig, ArgVals, State, Dyn) ->
    xa_gtyp_eval_vecset_or_loop(Hn, Ms, ArgsOrig, ArgVals, State, Dyn, nil).

%% Worker of `xa-gtyp-eval-vecset-or`.
xa_gtyp_eval_vecset_or_loop(Hn, Ms, ArgsOrig, ArgVals, State, Dyn, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> xa_mty_join_all(lists:reverse(Acc), nil, Dyn);
        false ->
            R = xa_gtyp_eval_vecset(Hn, ArgsOrig, al_cons(al_car(Ms), al_cdr(ArgVals)), State, Dyn),
            xa_gtyp_eval_vecset_or_loop(
                Hn,
                al_cdr(Ms),
                ArgsOrig,
                ArgVals,
                State,
                al_cdr(R),
                al_cons(al_car(R), Acc)
            )
    end.

%% Types `at`/`vec-ref` on a tuple `("g" "tuple" ts)` with constant-index bounds checking or dynamic slot join.
xa_gtyp_eval_vecref_tuple(Hn, Idx, Ts, ArgVals, State, Dyn) ->
    Dyn1 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
    N = xa_list_len(Ts),
    case (is_number(Idx) andalso (not is_float(Idx))) of
        true ->
            Ridx = case (Idx < 0) of
                true -> (N + Idx);
                false -> Idx
            end,
            case ((Ridx < 0) orelse (Ridx >= N)) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": tuple index " ++ (al_str(Idx) ++ (" out of bounds for " ++ (al_str(N) ++ "-tuple")))))));
                false -> al_cons(xa_gtyp_resolve_eval(al_nth(Ridx, Ts), al_car(Dyn1), nil), Dyn1)
            end;
        false ->
            Jr = xa_gtyp_join_list(Ts, Dyn1, al_at(State, 10)),
            case ((al_car(Jr) =:= "__het__") andalso
                (al_truthy(al_at(State, 10)) orelse
                    al_truthy(xa_gtyp_type_has_eff_p(Ts)) orelse
                    al_truthy(xa_gtyp_any_neg_p(Ts, al_car(al_cdr(Jr)))) orelse
                    al_truthy(xa_gtyp_any_typed_pid_p(Ts, al_car(al_cdr(Jr)))))) of
                true -> al_cons(xa_gtyp_mk_or(xa_gtyp_resolve_list(Ts, al_car(al_cdr(Jr)), nil)), al_cdr(Jr));
                false ->
                    al_cons(case (al_car(Jr) =:= "__het__") of
    true -> xa_gtyp_mk_ja(xa_gtyp_resolve_list(Ts, al_car(al_cdr(Jr)), nil));
    false -> al_car(Jr)
end, al_cdr(Jr))
            end
    end.

%% Types `vec-set`/`put` on a tuple `t0 = ("g" "tuple" ts)` with constant-index bounds checking or dynamic slot update.
xa_gtyp_eval_vecset_tuple(Hn, T0, Idx, T1, Tval, State, Dyn) ->
    Dyn1 = xa_gtyp_chk_arg_pairs(Hn, [T1], ["i64"], State, Dyn),
    Ts = al_nth(2, T0),
    N = xa_list_len(Ts),
    case (is_number(Idx) andalso (not is_float(Idx))) of
        true ->
            Ridx = case (Idx < 0) of
                true -> (N + Idx);
                false -> Idx
            end,
            case ((Ridx < 0) orelse (Ridx >= N)) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": tuple index " ++ (al_str(Idx) ++ (" out of bounds for " ++ (al_str(N) ++ "-tuple")))))));
                false ->
                    Dyn2 = xa_gtyp_chk_arg_pairs(
                        Hn,
                        [Tval],
                        [xa_gtyp_bot_exp(Tval, al_nth(Ridx, Ts), al_car(Dyn1))],
                        State,
                        Dyn1
                    ),
                    al_cons(xa_gtyp_resolve_eval(
    ["g", "tuple", xa_gtyp_bot_keep_slots(Ts, Tval, Ridx, 0, al_car(Dyn2), nil)],
    al_car(Dyn2),
    nil
), Dyn2)
            end;
        false ->
            Fr = xa_gtyp_fits_all_slots(Ts, Tval, Dyn1),
            case al_truthy(al_car(Fr)) of
                true ->
                    al_cons(xa_gtyp_resolve_eval(
    ["g", "tuple", xa_gtyp_bot_keep_slots(Ts, Tval, nil, 0, al_car(al_cdr(Fr)), nil)],
    al_car(al_cdr(Fr)),
    nil
), al_cdr(Fr));
                false -> xa_gtyp_vecset_tuple_dyn(T0, Ts, Tval, State, Dyn1)
            end
    end.

%% Extracts the lowercase struct name from `(quote __struct_<name>)`, or nil.
xa_gtyp_quoted_struct_tag(Q) ->
    case ((is_list(Q) andalso Q =/= []) andalso
        (al_car(Q) =:= quote) andalso
        al_pairp(al_cdr(Q)) andalso
        al_null(al_cdr(al_cdr(Q))) andalso
        is_atom(al_nth(1, Q))) of
        true ->
            Qs = string:lowercase(al_str(al_nth(1, Q))),
            case ((al_len(Qs) >= 10) andalso (al_sub(Qs, 0, 9) =:= "__struct_")) of
                true -> al_sub(Qs, 9, al_len(Qs));
                false -> nil
            end;
        false -> nil
    end.

%% Extracts the lowercase symbol name from `(quote <sym>)`, or nil.
xa_gtyp_quoted_sym_tag(Q) ->
    case ((is_list(Q) andalso Q =/= []) andalso
        (al_car(Q) =:= quote) andalso
        al_pairp(al_cdr(Q)) andalso
        al_null(al_cdr(al_cdr(Q))) andalso
        is_atom(al_nth(1, Q)) andalso
        (not al_null(al_nth(1, Q)))) of
        true -> string:lowercase(al_str(al_nth(1, Q)));
        false -> nil
    end.

%% Extracts `(var-name . is-vecref)` from an unshadowed `(at v 0)` or `(vec-ref v 0)` expression, or nil.
xa_gtyp_slot0_var(E, Env, State) ->
    case ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        al_truthy(begin
            Bn = xa_bi_name(al_str(al_car(E))),
            case ((Bn =:= "vec-ref") orelse (Bn =:= "at")) of
                true ->
                    xa_gtyp_unshadowed_bi_p(al_str(al_car(E)), Env, State);
                false -> nil
            end
        end) andalso
        (xa_list_len(al_cdr(E)) =:= 2) andalso
        is_atom(al_nth(1, E)) andalso
        (not al_null(al_nth(1, E))) andalso
        (al_nth(2, E) =:= 0)) of
        true -> al_cons(al_str(al_nth(1, E)), (xa_bi_name(al_str(al_car(E))) =:= "vec-ref"));
        false -> nil
    end.

%% True when union member `m` is NOT a tagged tuple whose slot-0 singleton symbol provably differs from `tag`.
xa_gtyp_tuple_tag_may_p(M, Tag, Subst) ->
    D = xa_gtyp_deref(M, Subst),
    case ((is_list(D) andalso D =/= []) andalso
        (al_car(D) =:= "g") andalso
        (al_nth(1, D) =:= "tuple") andalso
        al_pairp(al_nth(2, D))) of
        true ->
            S0 = xa_gtyp_deref(al_car(al_nth(2, D)), Subst),
            case al_truthy(xa_sym_lit_p(S0)) of
                true -> (xa_sym_lit_name(S0) =:= Tag);
                false -> true
            end;
        false -> true
    end.

%% Filters closed-union members `ms` to those whose slot-0 tag can equal `tag`.
xa_gtyp_narrow_tuple_tag_ms(Ms, Tag, Subst, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_narrow_tuple_tag_ms(
                al_cdr(Ms),
                Tag,
                Subst,
                case al_truthy(xa_gtyp_tuple_tag_may_p(al_car(Ms), Tag, Subst)) of
                    true -> al_cons(al_car(Ms), Acc);
                    false -> Acc
                end
            )
    end.

%% Narrows a closed-union local in `env` on an unshadowed boxed-struct tag test `(eq (vec-ref v 0) '__struct_<base>)`
%% or tagged-tuple discriminant test `(eq (at|vec-ref v 0) '<sym>)`. Only `vec-ref` narrows structs because `at` also
%% indexes lists and pairs that can carry a struct tag symbol at index 0.
xa_gtyp_narrow_struct_tag_env(C, Mset, Env, State, Dyn) ->
    case ((is_list(C) andalso C =/= []) andalso
        is_atom(al_car(C)) andalso
        (xa_list_len(al_cdr(C)) =:= 2) andalso
        al_truthy(begin
            Rhn = al_str(al_car(C)),
            case (xa_bi_name(Rhn) =:= "eq") of
                true ->
                    xa_gtyp_unshadowed_bi_p(Rhn, Env, State);
                false -> nil
            end
        end)) of
        true ->
            A = al_nth(1, C),
            B = al_nth(2, C),
            Va = xa_gtyp_slot0_var(A, Env, State),
            Vb = case (Va =:= nil orelse Va =:= []) of
                true -> xa_gtyp_slot0_var(B, Env, State);
                false -> nil
            end,
            Vpr = case (not (Va =:= nil orelse Va =:= [])) of
                true -> Va;
                false -> Vb
            end,
            Vn = case (is_list(Vpr) andalso Vpr =/= []) of
                true -> al_car(Vpr);
                false -> nil
            end,
            IsVr = case (is_list(Vpr) andalso Vpr =/= []) of
                true -> al_cdr(Vpr);
                false -> nil
            end,
            Qexpr = case (not (Va =:= nil orelse Va =:= [])) of
                true -> B;
                false -> A
            end,
            Stag = case ((not (Vn =:= nil orelse Vn =:= [])) andalso al_truthy(IsVr)) of
                true -> xa_gtyp_quoted_struct_tag(Qexpr);
                false -> nil
            end,
            Qsym = case ((Vn =:= nil orelse Vn =:= []) orelse (not (Stag =:= nil orelse Stag =:= []))) of
                true -> nil;
                false -> xa_gtyp_quoted_sym_tag(Qexpr)
            end,
            case ((Vn =:= nil orelse Vn =:= []) orelse
                ((Stag =:= nil orelse Stag =:= []) andalso (Qsym =:= nil orelse Qsym =:= [])) orelse
                al_truthy(xa_sb_has_p(Vn, Mset))) of
                true -> Env;
                false ->
                    Hit = xa_avl_get(Vn, al_car(Env)),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Env;
                        false ->
                            Cur = xa_gtyp_deref_raw(al_cdr(Hit), al_car(Dyn)),
                            case al_null(xa_gtyp_or_p(Cur)) of
                                true -> Env;
                                false -> case (not (Stag =:= nil orelse Stag =:= [])) of
                                    true -> Sres = xa_gtyp_narrow_struct_type(Stag, Cur, true, true, true, al_car(Dyn), al_at(State, 3)),
                                    case (Sres =:= nil orelse Sres =:= []) of
                                        true -> Env;
                                        false -> xa_gtyp_env_put(Vn, al_cdr(Sres), Env)
                                    end;
                                    false -> Ms = al_nth(1, Cur),
                                    Kept = xa_gtyp_narrow_tuple_tag_ms(Ms, Qsym, al_car(Dyn), nil),
                                    case ((is_list(Kept) andalso Kept =/= []) andalso (xa_list_len(Kept) < xa_list_len(Ms))) of
                                        true ->
                                            xa_gtyp_env_put(
                                                Vn,
                                                case al_null(al_cdr(Kept)) of
                                                    true -> al_car(Kept);
                                                    false -> xa_gtyp_mk_or(Kept)
                                                end,
                                                Env
                                            );
                                        false -> Env
                                    end
                                end
                            end
                    end
            end;
        false -> Env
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

