% [Alien pure view (erlang) | 89 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_vlu_subst_work/2, xa_vlu_subst_work_n/3, xa_vlu_subst_terms/4, xa_vlu_deref_len/2, xa_vlu_fresh_len/4, xa_vlu_fresh_terms/5, xa_vlu_inst_poly_len/4, xa_vlu_inst_poly_terms/5, xa_vlu_len_has_uv_ge_p/3, xa_vlu_terms_uv_ge_p/2, xa_vlu_len_has_uv_in_p/2, xa_vlu_terms_uv_in_p/2, xa_vlu_push_vars/2, xa_vlu_tmap_names/2, xa_vlu_tmap_names_loop/3, xa_vlu_note_tmap_names/2, xa_vlu_uv_disp_name/2, xa_vlu_map_disp_terms/3, xa_vlu_fmt_slot/2, xa_vlu_fmt_len/2, xa_vlu_type_has_vn_p/2, xa_vlu_has_vn_loop/3, xa_vlu_widen_call_ret/2, xa_vlu_widen_vn_eval/3, xa_vlu_widen_vn_cont/3, xa_vlu_facts/1, xa_vlu_add_fact/2, xa_vlu_param_facts/2, xa_vlu_ret_facts/2, xa_vlu_ret_or_facts/2, xa_vlu_with_facts/3, xa_vlu_tx_open/1, xa_vlu_tx_restore/2, xa_vlu_tx_add/3, xa_vlu_tx_absorb_len/2, xa_vlu_tx_absorb_terms/2, xa_vlu_tx_absorb_slot/2, xa_vlu_tx_absorb_type/2, xa_vlu_tx_absorb_loop/4, xa_vlu_div_exact/2, xa_vlu_div_terms/3, xa_vlu_split_flex/3, xa_vlu_solve_one_var/5, xa_vlu_solve_pass/5, xa_vlu_solve_fix/3, xa_vlu_any_absorbed_p/2, xa_vlu_chk_rem/3, xa_vlu_or_has_vn_p/2, xa_vlu_abs_merge/2, xa_vlu_abs_merge_ks/2, xa_vlu_strip_branches/2, xa_vlu_or_some_probe/6, xa_vlu_or_some/4, xa_vlu_filter_branches/6, xa_vlu_pick_disj/9, xa_vlu_push_branch_states/7, xa_vlu_replay_pairs/2, xa_vlu_search_disjs/3, xa_vlu_tx_commit/1, xa_vlu_tx_trial_ok_p/1, xa_vlu_tx_raise/2, xa_vlu_tx_commit_or_raise/1, xa_vlu_chk_arg_pairs_tmap/6, xa_vlu_apply_unk_tail/4, xa_vlu_apply_vn/7, xa_vlu_unshadowed_bi_p/3, xa_vlu_len_bi_kind/1, xa_vlu_var_vec_len/4, xa_vlu_len_expr/4, xa_vlu_le_eval/7, xa_vlu_le_cont/7, xa_vlu_env_bind_len/7, xa_vlu_bi_p/2, xa_vlu_or_vec_info/4, xa_vlu_vec_info/2, xa_vlu_tuple_elem/2, xa_vlu_tuple_elem_loop/3, xa_vlu_mk_vec_res/4, xa_vlu_elem_unify_nom/6, xa_vlu_eval_append/3, xa_vlu_eval_push/4, xa_vlu_push_chk_elem/6, xa_vlu_chk_idx_arg/4, xa_vlu_eval_slice/7, xa_vlu_eval_bi/7, xa_vlu_tp_operands/4, xa_vlu_tp_neg_chk/4, xa_vlu_mono_vec_kind/1, xa_vlu_mono_chk_bi/5]).

%% Expands a length slot under `subst` into a bounded work form `(list c0 terms)`
%% for solving and canonicalization; returns `nil` on budget overflow or unknown `nil`.
xa_vlu_subst_work(Slot, Subst) ->
    xa_vlu_subst_work_n(Slot, Subst, 16).

%% Depth-bounded worker of `xa-vlu-subst-work` following flexible variable chains safely.
xa_vlu_subst_work_n(Slot, Subst, Depth) ->
    case ((Slot =:= nil orelse Slot =:= []) orelse (Depth =< 0)) of
        true -> nil;
        false -> case al_truthy(xa_vecn_int_lit_p(Slot)) of
            true -> case al_truthy(xa_vlin_in_bound_p(Slot, 1073741824)) of
                true -> [Slot, nil];
                false -> nil
            end;
            false -> case al_truthy(xa_vecn_len_rigid_p(Slot)) of
                true -> [0, [al_cons(Slot, 1)]];
                false -> case al_truthy(xa_vecn_len_var_p(Slot)) of
                    true -> D = xa_gtyp_deref(Slot, Subst),
                    case (D =:= nil orelse D =:= []) of
                        true -> nil;
                        false -> case al_truthy(xa_vecn_len_var_p(D)) of
                            true -> [0, [al_cons(D, 1)]];
                            false -> xa_vlu_subst_work_n(D, Subst, (Depth - 1))
                        end
                    end;
                    false -> case al_truthy(xa_vlin_p(Slot)) of
                        true -> C0 = al_nth(1, Slot),
                        case al_truthy(xa_vlin_in_bound_p(C0, 1073741824)) of
                            true -> xa_vlu_subst_terms(al_nth(2, Slot), Subst, (Depth - 1), [C0, nil]);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Accumulates substituted linear terms into a work form using intermediate work arithmetic.
xa_vlu_subst_terms(Ts, Subst, Depth, Acc) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> nil;
        false -> case (Ts =:= nil orelse Ts =:= []) of
            true -> Acc;
            false -> It = al_car(Ts),
            Vw = xa_vlu_subst_work_n(al_car(It), Subst, Depth),
            Sw = xa_vlin_work_scale(Vw, al_cdr(It)),
            xa_vlu_subst_terms(al_cdr(Ts), Subst, Depth, xa_vlin_work_add(Acc, Sw))
        end
    end.

%% Dereferences any canonical length slot under `subst`, folding bound variables inside `"lin"`
%% and returning `nil` if a length variable resolved to `any` or overflowed the canonical bound.
xa_vlu_deref_len(L, Subst) ->
    case al_truthy(xa_vecn_int_lit_p(L)) of
        true -> L;
        false -> case al_truthy(xa_vecn_len_rigid_p(L)) of
            true -> L;
            false -> case al_truthy(xa_vecn_len_var_p(L)) of
                true -> D = xa_gtyp_deref(L, Subst),
                case (D =:= nil orelse D =:= []) of
                    true -> nil;
                    false -> case al_truthy(xa_vlin_p(D)) of
                        true -> xa_vlin_work_slot(xa_vlu_subst_work(D, Subst));
                        false -> D
                    end
                end;
                false -> case al_truthy(xa_vlin_p(L)) of
                    true -> xa_vlin_work_slot(xa_vlu_subst_work(L, Subst));
                    false -> L
                end
            end
        end
    end.

%% Refreshes every variable inside a `"lin"` slot via `tmap` and `uvmap`, returning `(slot uvmap gid)`.
xa_vlu_fresh_len(L, Tmap, Uvmap, Gid) ->
    xa_vlu_fresh_terms(al_nth(2, L), Tmap, Uvmap, Gid, [al_nth(1, L), nil]).

%% Worker of `xa-vlu-fresh-len` threading `uvmap`, `gid`, and the accumulated work form.
xa_vlu_fresh_terms(Ts, Tmap, Uvmap, Gid, Wacc) ->
    case (Wacc =:= nil orelse Wacc =:= []) of
        true -> [nil, Uvmap, Gid];
        false -> case (Ts =:= nil orelse Ts =:= []) of
            true -> [xa_vlin_work_slot(Wacc), Uvmap, Gid];
            false -> It = al_car(Ts),
            Fr = xa_vecn_fresh_len(al_car(It), Tmap, Uvmap, Gid),
            Fw = xa_vlin_parts(al_nth(0, Fr)),
            Sw = xa_vlin_work_scale(Fw, al_cdr(It)),
            xa_vlu_fresh_terms(al_cdr(Ts), Tmap, al_nth(1, Fr), al_nth(2, Fr), xa_vlin_work_add(Wacc, Sw))
        end
    end.

%% Instantiates lambda-local length UVs (`uid >= min_gid`) inside an atomic or compound length slot.
xa_vlu_inst_poly_len(L, MinGid, Uvmap, Gid) ->
    case (al_truthy(xa_vecn_len_var_p(L)) andalso (al_nth(1, L) >= MinGid)) of
        true -> Uk = al_str(al_nth(1, L)),
        Uh = xa_avl_get(Uk, Uvmap),
        case (not (Uh =:= nil orelse Uh =:= [])) of
            true -> [al_cdr(Uh), Uvmap, Gid];
            false ->
                Nv = ["uv", Gid],
                [Nv, xa_avl_put(Uk, Nv, Uvmap), (Gid + 1)]
        end;
        false -> case al_truthy(xa_vlin_p(L)) of
            true -> xa_vlu_inst_poly_terms(al_nth(2, L), MinGid, Uvmap, Gid, [al_nth(1, L), nil]);
            false -> [L, Uvmap, Gid]
        end
    end.

%% Worker of `xa-vlu-inst-poly-len` over `"lin"` coefficient terms.
xa_vlu_inst_poly_terms(Ts, MinGid, Uvmap, Gid, Wacc) ->
    case (Wacc =:= nil orelse Wacc =:= []) of
        true -> [nil, Uvmap, Gid];
        false -> case (Ts =:= nil orelse Ts =:= []) of
            true -> [xa_vlin_work_slot(Wacc), Uvmap, Gid];
            false -> It = al_car(Ts),
            Ir = xa_vlu_inst_poly_len(al_car(It), MinGid, Uvmap, Gid),
            Sw = xa_vlin_work_scale(xa_vlin_parts(al_nth(0, Ir)), al_cdr(It)),
            xa_vlu_inst_poly_terms(al_cdr(Ts), MinGid, al_nth(1, Ir), al_nth(2, Ir), xa_vlin_work_add(Wacc, Sw))
        end
    end.

%% Tests whether a length slot contains any unbound flexible variable with `uid >= min_gid`.
xa_vlu_len_has_uv_ge_p(L, MinGid, Subst) ->
    D = xa_vlu_deref_len(L, Subst),
    case al_truthy(xa_vecn_len_var_p(D)) of
        true -> (al_nth(1, D) >= MinGid);
        false -> case al_truthy(xa_vlin_p(D)) of
            true -> xa_vlu_terms_uv_ge_p(al_nth(2, D), MinGid);
            false -> nil
        end
    end.

%% Worker of `xa-vlu-len-has-uv-ge-p` scanning canonical `"lin"` terms.
xa_vlu_terms_uv_ge_p(Ts, MinGid) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_vecn_len_var_p(al_car(al_car(Ts)))) andalso
            (al_nth(1, al_car(al_car(Ts))) >= MinGid)) of
            true -> true;
            false -> xa_vlu_terms_uv_ge_p(al_cdr(Ts), MinGid)
        end
    end.

%% Tests whether a length slot mentions any flexible variable whose id string is in `uvset`.
xa_vlu_len_has_uv_in_p(L, Uvset) ->
    case (Uvset =:= nil orelse Uvset =:= []) of
        true -> nil;
        false -> case al_truthy(xa_vecn_len_var_p(L)) of
            true -> (not al_null(xa_sb_has_p(al_str(al_nth(1, L)), Uvset)));
            false -> case al_truthy(xa_vlin_p(L)) of
                true -> xa_vlu_terms_uv_in_p(al_nth(2, L), Uvset);
                false -> nil
            end
        end
    end.

%% Worker of `xa-vlu-len-has-uv-in-p` scanning `"lin"` terms.
xa_vlu_terms_uv_in_p(Ts, Uvset) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_vecn_len_var_p(al_car(al_car(Ts)))) andalso
            (not al_null(xa_sb_has_p(al_str(al_nth(1, al_car(al_car(Ts)))), Uvset)))) of
            true -> true;
            false -> xa_vlu_terms_uv_in_p(al_cdr(Ts), Uvset)
        end
    end.

%% Pushes every variable term of a `"lin"` alist onto an explicit traversal stack.
xa_vlu_push_vars(Ts, Rem) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Rem;
        false -> xa_vlu_push_vars(al_cdr(Ts), al_cons(al_car(al_car(Ts)), Rem))
    end.

%% Records `uv-key -> param-name` entries from a call's `tmap` for C4/C5/C6 diagnostic spelling.
xa_vlu_tmap_names(Tmap, Acc) ->
    case (Tmap =:= nil orelse Tmap =:= []) of
        true -> Acc;
        false -> xa_vlu_tmap_names_loop(maps:keys(Tmap), Tmap, Acc)
    end.

%% Worker of `xa-vlu-tmap-names` iterating over `tmap` keys.
xa_vlu_tmap_names_loop(Ks, Tmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Ks),
            V = maps:get(Nm, Tmap, nil),
            xa_vlu_tmap_names_loop(
                al_cdr(Ks),
                Tmap,
                case al_truthy(xa_vecn_len_var_p(V)) of
                    true -> xa_avl_put(xa_gtyp_uv_key(al_nth(1, V)), xa_gtyp_lr_plain(Nm), Acc);
                    false -> Acc
                end
            )
    end.

%% Merges `tmap` length display names into `subst`'s `" ?vlnames"` map when `tmap` is non-empty.
xa_vlu_note_tmap_names(Tmap, Subst) ->
    case (Tmap =:= nil orelse Tmap =:= []) of
        true -> Subst;
        false ->
            Nm = xa_vlu_tmap_names(
                Tmap,
                case (Subst =:= nil orelse Subst =:= []) of
                    true -> nil;
                    false -> maps:get(" ?vlnames", Subst, nil)
                end
            ),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> Subst;
                false -> xa_avl_put(" ?vlnames", Nm, Subst)
            end
    end.

%% Looks up the diagnostic display name of a flexible variable, falling back to `"_"`.
xa_vlu_uv_disp_name(U, Names) ->
    Hit = case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> xa_avl_get(xa_gtyp_uv_key(al_nth(1, U)), Names)
    end,
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cdr(Hit);
        false -> "_"
    end.

%% Replaces flexible variables inside a `"lin"` term list with their display strings for printing.
xa_vlu_map_disp_terms(Ts, Names, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Ts),
            V = al_car(It),
            Nv = case al_truthy(xa_vecn_len_var_p(V)) of
                true -> xa_vlu_uv_disp_name(V, Names);
                false -> case al_truthy(xa_vecn_len_rigid_p(V)) of
                    true -> al_nth(1, V);
                    false -> V
                end
            end,
            xa_vlu_map_disp_terms(al_cdr(Ts), Names, al_cons(al_cons(Nv, al_cdr(It)), Acc))
    end.

%% Formats a canonical length slot for user diagnostics, preserving signed ints and named variables.
xa_vlu_fmt_slot(Slot, Names) ->
    case (Slot =:= nil orelse Slot =:= []) of
        true -> "_";
        false -> case al_truthy(xa_vecn_int_lit_p(Slot)) of
            true -> al_str(Slot);
            false -> case al_truthy(xa_vecn_len_rigid_p(Slot)) of
                true -> al_nth(1, Slot);
                false -> case al_truthy(xa_vecn_len_var_p(Slot)) of
                    true -> xa_vlu_uv_disp_name(Slot, Names);
                    false -> case al_truthy(xa_vlin_p(Slot)) of
                        true -> Mapped = xa_vlu_map_disp_terms(al_nth(2, Slot), Names, nil),
                        xa_vlin_fmt_user(["lin", al_nth(1, Slot), Mapped]);
                        false -> al_str(Slot)
                    end
                end
            end
        end
    end.

%% Formats a length slot after dereferencing under `subst`, keeping `_` for unbound flexible vars
%% to preserve Wave-T12 argument diagnostics while printing `"lin"` slots in user-facing form.
xa_vlu_fmt_len(L, Subst) ->
    xa_vlu_fmt_slot(xa_vlu_deref_len(L, Subst), nil).

%% Tests whether a generic type term contains any `"vn"` length-indexed vector (bounded explicit stack).
xa_vlu_type_has_vn_p(Tp, Subst) ->
    xa_vlu_has_vn_loop([Tp], Subst, 0).

%% Worker of `xa-vlu-type-has-vn-p` walking compound generic type constructors.
xa_vlu_has_vn_loop(Stk, Subst, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 256)) of
        true -> nil;
        false ->
            T0 = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            N1 = (N + 1),
            case (not (is_list(T0) andalso T0 =/= [])) of
                true -> xa_vlu_has_vn_loop(Rem, Subst, N1);
                false -> case (al_car(T0) =:= "vn") of
                    true -> true;
                    false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                        true -> xa_vlu_has_vn_loop(xa_rev_prepend(al_nth(2, T0), Rem), Subst, N1);
                        false -> case (al_car(T0) =:= "fn") of
                            true -> xa_vlu_has_vn_loop(al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)), Subst, N1);
                            false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                true -> xa_vlu_has_vn_loop(xa_rev_prepend(al_nth(1, T0), Rem), Subst, N1);
                                false -> case (al_car(T0) =:= "?") of
                                    true -> xa_vlu_has_vn_loop(al_cons(al_nth(1, T0), Rem), Subst, N1);
                                    false -> case (al_car(T0) =:= "u") of
                                        true -> xa_vlu_has_vn_loop([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], Subst, N1);
                                        false -> xa_vlu_has_vn_loop(Rem, Subst, N1)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Widens any `"vn"` in a call result `r0` whose length still mentions an unbound UV from `terms`,
%% so an expected return type at the caller can never bind or invent a callee length variable.
xa_vlu_widen_call_ret(R0, Terms) ->
    case (not (is_list(R0) andalso R0 =/= [])) of
        true -> R0;
        false ->
            Uvset = xa_gtyp_collect_uvs_loop(Terms, nil),
            case (Uvset =:= nil orelse Uvset =:= []) of
                true -> R0;
                false -> xa_vlu_widen_vn_eval(R0, Uvset, nil)
            end
    end.

%% Explicit-stack walker widening only `"vn"` slots whose length contains a UV in `uvset`.
xa_vlu_widen_vn_eval(T0, Uvset, Kstk) ->
    case (not (is_list(T0) andalso T0 =/= [])) of
        true -> xa_vlu_widen_vn_cont(T0, Uvset, Kstk);
        false -> case (al_car(T0) =:= "vn") of
            true -> Len0 = case al_truthy(xa_vlu_len_has_uv_in_p(al_nth(3, T0), Uvset)) of
                true -> nil;
                false -> al_nth(3, T0)
            end,
            xa_vlu_widen_vn_eval(
                al_nth(2, T0),
                Uvset,
                al_cons([10, al_nth(1, T0), Len0, xa_nth_safe(4, T0)], Kstk)
            );
            false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                true -> As = al_nth(2, T0),
                case (As =:= nil orelse As =:= []) of
                    true -> xa_vlu_widen_vn_cont(T0, Uvset, Kstk);
                    false ->
                        xa_vlu_widen_vn_eval(
                            al_car(As),
                            Uvset,
                            al_cons([0, al_car(T0), al_nth(1, T0), nil, al_cdr(As)], Kstk)
                        )
                end;
                false -> case (al_car(T0) =:= "fn") of
                    true -> Ps = al_nth(1, T0),
                    Rt = al_nth(2, T0),
                    Ef = xa_gtyp_fn_eff(T0),
                    case (Ps =:= nil orelse Ps =:= []) of
                        true -> xa_vlu_widen_vn_eval(Rt, Uvset, al_cons([2, nil, Ef], Kstk));
                        false -> xa_vlu_widen_vn_eval(al_car(Ps), Uvset, al_cons([1, nil, al_cdr(Ps), Rt, Ef], Kstk))
                    end;
                    false -> case (al_car(T0) =:= "values") of
                        true -> Ts = al_nth(1, T0),
                        case (Ts =:= nil orelse Ts =:= []) of
                            true -> xa_vlu_widen_vn_cont(T0, Uvset, Kstk);
                            false -> xa_vlu_widen_vn_eval(al_car(Ts), Uvset, al_cons([5, nil, al_cdr(Ts), xa_nth_safe(2, T0)], Kstk))
                        end;
                        false -> case (al_car(T0) =:= "?") of
                            true -> xa_vlu_widen_vn_eval(al_nth(1, T0), Uvset, al_cons([6], Kstk));
                            false -> case al_truthy(xa_gtyp_or_p(T0)) of
                                true -> Ms = al_nth(1, T0),
                                xa_vlu_widen_vn_eval(al_car(Ms), Uvset, al_cons([9, nil, al_cdr(Ms), xa_nth_safe(2, T0)], Kstk));
                                false -> case (al_car(T0) =:= "u") of
                                    true -> xa_vlu_widen_vn_eval(al_nth(1, T0), Uvset, al_cons([3, al_nth(2, T0)], Kstk));
                                    false -> xa_vlu_widen_vn_cont(T0, Uvset, Kstk)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Continuation dispatcher for `xa-vlu-widen-vn-eval`.
xa_vlu_widen_vn_cont(Val, Uvset, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(3, Fr)),
                Rest = al_nth(4, Fr),
                case (Rest =:= nil orelse Rest =:= []) of
                    true -> xa_vlu_widen_vn_cont([al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone)], Uvset, Rem);
                    false ->
                        xa_vlu_widen_vn_eval(
                            al_car(Rest),
                            Uvset,
                            al_cons([0, al_nth(1, Fr), al_nth(2, Fr), Ndone, al_cdr(Rest)], Rem)
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                    Rest_1 = al_nth(2, Fr),
                    case (Rest_1 =:= nil orelse Rest_1 =:= []) of
                        true -> xa_vlu_widen_vn_eval(al_nth(3, Fr), Uvset, al_cons([2, lists:reverse(Ndone_1), al_nth(4, Fr)], Rem));
                        false ->
                            xa_vlu_widen_vn_eval(
                                al_car(Rest_1),
                                Uvset,
                                al_cons([1, Ndone_1, al_cdr(Rest_1), al_nth(3, Fr), al_nth(4, Fr)], Rem)
                            )
                    end;
                    false -> case (Kind =:= 2) of
                        true -> xa_vlu_widen_vn_cont(xa_gtyp_mk_fn(al_nth(1, Fr), Val, al_nth(2, Fr)), Uvset, Rem);
                        false -> case (Kind =:= 3) of
                            true -> xa_vlu_widen_vn_eval(al_nth(1, Fr), Uvset, al_cons([4, Val], Rem));
                            false -> case (Kind =:= 4) of
                                true -> xa_vlu_widen_vn_cont(["u", al_nth(1, Fr), Val], Uvset, Rem);
                                false -> case (Kind =:= 5) of
                                    true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                                    Rest_2 = al_nth(2, Fr),
                                    Expl = al_nth(3, Fr),
                                    case (Rest_2 =:= nil orelse Rest_2 =:= []) of
                                        true ->
                                            xa_vlu_widen_vn_cont(
                                                case al_truthy(Expl) of
                                                    true -> ["values", lists:reverse(Ndone_2), true];
                                                    false -> ["values", lists:reverse(Ndone_2)]
                                                end,
                                                Uvset,
                                                Rem
                                            );
                                        false -> xa_vlu_widen_vn_eval(al_car(Rest_2), Uvset, al_cons([5, Ndone_2, al_cdr(Rest_2), Expl], Rem))
                                    end;
                                    false -> case (Kind =:= 9) of
                                        true -> Ndone_3 = al_cons(Val, al_nth(1, Fr)),
                                        Rest_3 = al_nth(2, Fr),
                                        Inf = al_nth(3, Fr),
                                        case (Rest_3 =:= nil orelse Rest_3 =:= []) of
                                            true -> xa_vlu_widen_vn_cont(xa_gtyp_mk_or_k(lists:reverse(Ndone_3), Inf), Uvset, Rem);
                                            false -> xa_vlu_widen_vn_eval(al_car(Rest_3), Uvset, al_cons([9, Ndone_3, al_cdr(Rest_3), Inf], Rem))
                                        end;
                                        false -> case (Kind =:= 10) of
                                            true -> xa_vlu_widen_vn_cont(
                                                case al_null(al_nth(2, Fr)) of
                                                    true ->
                                                        case (al_nth(1, Fr) =:= "vec") of
                                                            true -> ["g", "vec", [Val]];
                                                            false -> al_nth(1, Fr)
                                                        end;
                                                    false -> xa_gtyp_mk_vn_k(al_nth(1, Fr), Val, al_nth(2, Fr), al_nth(3, Fr))
                                                end,
                                                Uvset,
                                                Rem
                                            );
                                            false -> xa_vlu_widen_vn_cont(xa_gtyp_mk_opt(Val), Uvset, Rem)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Returns the list of non-negativity length facts established by the enclosing function's entry guards.
xa_vlu_facts(Subst) ->
    case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(" ?vlfacts", Subst, nil)
    end.

%% Adds `l` to `acc` only when it is a compound length whose non-negativity is not already syntactic.
xa_vlu_add_fact(L, Acc) ->
    case (al_truthy(xa_vlin_p(L)) andalso al_null(xa_vlin_nonneg_syn_p(L))) of
        true -> al_cons(L, Acc);
        false -> Acc
    end.

%% Collects guaranteed non-negativity facts from top-level non-nullable `"vn"` parameter types.
xa_vlu_param_facts(Pts, Acc) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pts),
            xa_vlu_param_facts(
                al_cdr(Pts),
                case al_truthy(xa_gtyp_vn_p(P)) of
                    true -> xa_vlu_add_fact(al_nth(3, P), Acc);
                    false -> Acc
                end
            )
    end.

%% Collects guaranteed non-negativity facts from a function's return type (guarded at entry).
xa_vlu_ret_facts(Ret, Acc) ->
    case al_truthy(xa_gtyp_vn_p(Ret)) of
        true -> xa_vlu_add_fact(al_nth(3, Ret), Acc);
        false -> case ((is_list(Ret) andalso Ret =/= []) andalso (al_car(Ret) =:= "?")) of
            true -> xa_vlu_ret_facts(al_nth(1, Ret), Acc);
            false -> case al_truthy(xa_gtyp_or_p(Ret)) of
                true -> xa_vlu_ret_or_facts(al_nth(1, Ret), Acc);
                false -> Acc
            end
        end
    end.

%% Collects guaranteed non-negativity facts from every `"vn"` member of a union return type.
xa_vlu_ret_or_facts(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> xa_vlu_ret_or_facts(al_cdr(Ms), xa_vlu_ret_facts(al_car(Ms), Acc))
    end.

%% Attaches the enclosing definition's entry-guarded length facts to `dyn` under `" ?vlfacts"`.
xa_vlu_with_facts(Dyn, Ptypes, Ret) ->
    Fs = xa_vlu_ret_facts(Ret, xa_vlu_param_facts(Ptypes, nil)),
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Dyn;
        false -> al_cons(xa_avl_put(" ?vlfacts", Fs, al_car(Dyn)), al_cdr(Dyn))
    end.

%% Opens a new call-level length transaction on `dyn`, saving any outer transaction for restoration.
xa_vlu_tx_open(Dyn) ->
    S0 = al_car(Dyn),
    Outer = case (S0 =:= nil orelse S0 =:= []) of
        true -> nil;
        false -> maps:get(" ?vltx", S0, nil)
    end,
    al_cons(xa_avl_put(" ?vltx", [nil, nil, Outer, nil], S0), al_cdr(Dyn)).

%% Restores the outer transaction slot after a transaction finishes or rolls back.
xa_vlu_tx_restore(Subst, Outer) ->
    xa_avl_put(" ?vltx", Outer, Subst).

%% Records one length equation `(actual expected)` into the active transaction in `subst`.
xa_vlu_tx_add(L1, L2, Subst) ->
    Tx = maps:get(" ?vltx", Subst, nil),
    xa_avl_put(
        " ?vltx",
        [al_cons([L1, L2], al_nth(0, Tx)), al_nth(1, Tx), al_nth(2, Tx), al_nth(3, Tx)],
        Subst
    ).

%% Marks every flexible variable inside length slot `l` as absorbed by a gradual argument.
xa_vlu_tx_absorb_len(L, Abs) ->
    case al_truthy(xa_vecn_len_var_p(L)) of
        true -> xa_avl_put(xa_gtyp_uv_key(al_nth(1, L)), true, Abs);
        false -> case al_truthy(xa_vlin_p(L)) of
            true -> xa_vlu_tx_absorb_terms(al_nth(2, L), Abs);
            false -> Abs
        end
    end.

%% Worker of `xa-vlu-tx-absorb-len` over `"lin"` terms.
xa_vlu_tx_absorb_terms(Ts, Abs) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Abs;
        false -> xa_vlu_tx_absorb_terms(al_cdr(Ts), xa_vlu_tx_absorb_len(al_car(al_car(Ts)), Abs))
    end.

%% Marks flexible length variables inside a single length slot `l` as absorbed when a tx is active.
xa_vlu_tx_absorb_slot(L, Subst) ->
    Tx = case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(" ?vltx", Subst, nil)
    end,
    case (Tx =:= nil orelse Tx =:= []) of
        true -> Subst;
        false ->
            Abs1 = xa_vlu_tx_absorb_len(xa_vlu_deref_len(L, Subst), al_nth(1, Tx)),
            xa_avl_put(" ?vltx", [al_nth(0, Tx), Abs1, al_nth(2, Tx), al_nth(3, Tx)], Subst)
    end.

%% Marks every flexible length variable in `tk` as absorbed when a length transaction is active.
xa_vlu_tx_absorb_type(Tk, Subst) ->
    Tx = case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(" ?vltx", Subst, nil)
    end,
    case (Tx =:= nil orelse Tx =:= []) of
        true -> Subst;
        false ->
            Abs1 = xa_vlu_tx_absorb_loop([Tk], Subst, al_nth(1, Tx), 0),
            xa_avl_put(" ?vltx", [al_nth(0, Tx), Abs1, al_nth(2, Tx), al_nth(3, Tx)], Subst)
    end.

%% Explicit-stack walker recording all `"vn"` length variables inside a skipped gradual parameter type.
xa_vlu_tx_absorb_loop(Stk, Subst, Abs, N) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (N > 256)) of
        true -> Abs;
        false ->
            T0 = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            N1 = (N + 1),
            case (not (is_list(T0) andalso T0 =/= [])) of
                true -> xa_vlu_tx_absorb_loop(Rem, Subst, Abs, N1);
                false -> case (al_car(T0) =:= "vn") of
                    true -> xa_vlu_tx_absorb_loop(
                        al_cons(al_nth(2, T0), Rem),
                        Subst,
                        xa_vlu_tx_absorb_len(xa_vlu_deref_len(al_nth(3, T0), Subst), Abs),
                        N1
                    );
                    false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                        true -> xa_vlu_tx_absorb_loop(xa_rev_prepend(al_nth(2, T0), Rem), Subst, Abs, N1);
                        false -> case (al_car(T0) =:= "fn") of
                            true -> xa_vlu_tx_absorb_loop(al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)), Subst, Abs, N1);
                            false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                true -> xa_vlu_tx_absorb_loop(xa_rev_prepend(al_nth(1, T0), Rem), Subst, Abs, N1);
                                false -> case (al_car(T0) =:= "?") of
                                    true -> xa_vlu_tx_absorb_loop(al_cons(al_nth(1, T0), Rem), Subst, Abs, N1);
                                    false -> case (al_car(T0) =:= "u") of
                                        true -> xa_vlu_tx_absorb_loop([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], Subst, Abs, N1);
                                        false -> xa_vlu_tx_absorb_loop(Rem, Subst, Abs, N1)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Exact integer division of signed `x` by positive `d > 0`, returning `nil` when `d` does not divide `x`.
xa_vlu_div_exact(X, D) ->
    case (X =:= 0) of
        true -> 0;
        false -> case (X > 0) of
            true -> Q = al_div(X, D),
            case ((Q * D) =:= X) of
                true -> Q;
                false -> nil
            end;
            false -> Ax = (0 - X),
            Q_1 = al_div(Ax, D),
            case ((Q_1 * D) =:= Ax) of
                true -> (0 - Q_1);
                false -> nil
            end
        end
    end.

%% Divides every coefficient in `ts` by positive `d > 0`, returning `(t . quotients)` or `nil`.
xa_vlu_div_terms(Ts, D, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            It = al_car(Ts),
            Q = xa_vlu_div_exact(al_cdr(It), D),
            case (Q =:= nil orelse Q =:= []) of
                true -> nil;
                false -> xa_vlu_div_terms(al_cdr(Ts), D, al_cons(al_cons(al_car(It), Q), Acc))
            end
    end.

%% Partitions work-form terms into `(flex-terms . rigid-terms)`.
xa_vlu_split_flex(Ts, Flex, Rest) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(lists:reverse(Flex), lists:reverse(Rest));
        false ->
            It = al_car(Ts),
            case al_truthy(xa_vecn_len_var_p(al_car(It))) of
                true -> xa_vlu_split_flex(al_cdr(Ts), al_cons(It, Flex), Rest);
                false -> xa_vlu_split_flex(al_cdr(Ts), Flex, al_cons(It, Rest))
            end
    end.

%% Solves `a * u + (c0 + rest) = 0` for the single unbound flexible variable `u`, enforcing
%% exact divisibility, canonical bounds, and non-negativity under `facts`.
xa_vlu_solve_one_var(C0, U, A, Rest, Facts) ->
    D = case (A > 0) of
        true -> A;
        false -> (0 - A)
    end,
    Rhs = xa_vlin_work_scale(
        [C0, Rest],
        case (A > 0) of
            true -> -1;
            false -> 1
        end
    ),
    Qc = case (Rhs =:= nil orelse Rhs =:= []) of
        true -> nil;
        false -> xa_vlu_div_exact(al_car(Rhs), D)
    end,
    Qt = case (Qc =:= nil orelse Qc =:= []) of
        true -> nil;
        false -> xa_vlu_div_terms(al_nth(1, Rhs), D, nil)
    end,
    case (Rhs =:= nil orelse Rhs =:= []) of
        true -> [budget];
        false -> case ((Qc =:= nil orelse Qc =:= []) orelse (Qt =:= nil orelse Qt =:= [])) of
            true -> [mismatch];
            false -> Sol = xa_vlin_work_slot([Qc, al_cdr(Qt)]),
            case (Sol =:= nil orelse Sol =:= []) of
                true -> [budget];
                false -> case al_truthy(xa_vlin_nonneg_p(Sol, Facts)) of
                    true -> [bind, U, Sol];
                    false -> [neg, Sol, U]
                end
            end
        end
    end.

%% Runs one elimination pass over pending equations, binding every 1-variable equation found.
xa_vlu_solve_pass(Eqs, Subst, Facts, Rem, Prog) ->
    case (Eqs =:= nil orelse Eqs =:= []) of
        true -> [pass, Subst, lists:reverse(Rem), Prog];
        false ->
            Eq0 = al_car(Eqs),
            L1 = al_nth(0, Eq0),
            L2 = al_nth(1, Eq0),
            W1 = xa_vlu_subst_work(L1, Subst),
            W2 = xa_vlu_subst_work(L2, Subst),
            Diff = case (al_truthy(W1) andalso al_truthy(W2)) of
                true -> xa_vlin_work_add(W1, xa_vlin_work_scale(W2, -1));
                false -> nil
            end,
            case (Diff =:= nil orelse Diff =:= []) of
                true -> [budget, L1, L2];
                false ->
                    Sp = xa_vlu_split_flex(al_nth(1, Diff), nil, nil),
                    Fl = al_car(Sp),
                    Rg = al_cdr(Sp),
                    C0 = al_car(Diff),
                    case (Fl =:= nil orelse Fl =:= []) of
                        true -> case ((C0 =:= 0) andalso (Rg =:= nil orelse Rg =:= [])) of
                            true -> xa_vlu_solve_pass(al_cdr(Eqs), Subst, Facts, Rem, Prog);
                            false ->
                                S1 = xa_vlin_work_slot(W1),
                                S2 = xa_vlin_work_slot(W2),
                                [
                                    mismatch,
                                    case (S1 =:= nil orelse S1 =:= []) of
                                        true -> L1;
                                        false -> S1
                                    end,
                                    case (S2 =:= nil orelse S2 =:= []) of
                                        true -> L2;
                                        false -> S2
                                    end
                                ]
                        end;
                        false -> case al_null(al_cdr(Fl)) of
                            true -> U = al_car(al_car(Fl)),
                            A = al_cdr(al_car(Fl)),
                            Sr = xa_vlu_solve_one_var(C0, U, A, Rg, Facts),
                            Tag = al_car(Sr),
                            case (Tag =:= bind) of
                                true -> xa_vlu_solve_pass(
                                    al_cdr(Eqs),
                                    xa_vecn_bind_len(al_nth(1, Sr), al_nth(2, Sr), Subst),
                                    Facts,
                                    Rem,
                                    true
                                );
                                false -> case (Tag =:= neg) of
                                    true -> [neg, al_nth(1, Sr), al_nth(2, Sr)];
                                    false -> S1_1 = xa_vlin_work_slot(W1),
                                    S2_1 = xa_vlin_work_slot(W2),
                                    [
                                        Tag,
                                        case (S1_1 =:= nil orelse S1_1 =:= []) of
                                            true -> L1;
                                            false -> S1_1
                                        end,
                                        case (S2_1 =:= nil orelse S2_1 =:= []) of
                                            true -> L2;
                                            false -> S2_1
                                        end
                                    ]
                                end
                            end;
                            false -> xa_vlu_solve_pass(al_cdr(Eqs), Subst, Facts, al_cons(Eq0, Rem), Prog)
                        end
                    end
            end
    end.

%% Repeats one-variable elimination to a fixed point, returning `(ok subst rem)` or an error tuple.
xa_vlu_solve_fix(Eqs, Subst, Facts) ->
    Pr = xa_vlu_solve_pass(Eqs, Subst, Facts, nil, nil),
    case (not (al_car(Pr) =:= pass)) of
        true -> Pr;
        false ->
            S1 = al_nth(1, Pr),
            Rem = al_nth(2, Pr),
            Prog = al_nth(3, Pr),
            case ((Rem =:= nil orelse Rem =:= []) orelse (Prog =:= nil orelse Prog =:= [])) of
                true -> [ok, S1, Rem];
                false -> xa_vlu_solve_fix(Rem, S1, Facts)
            end
    end.

%% Tests whether any flexible variable in `fl` was touched by a gradual argument in `absorbed`.
xa_vlu_any_absorbed_p(Fl, Absorbed) ->
    case ((Fl =:= nil orelse Fl =:= []) orelse (Absorbed =:= nil orelse Absorbed =:= [])) of
        true -> nil;
        false -> case (not al_null(xa_sb_has_p(xa_gtyp_uv_key(al_nth(1, al_car(al_car(Fl)))), Absorbed))) of
            true -> true;
            false -> xa_vlu_any_absorbed_p(al_cdr(Fl), Absorbed)
        end
    end.

%% Checks remaining equations after fixed point: absorbs equations touching gradual arguments
%% and reports C4 for underdetermined equations among fully indexed arguments.
xa_vlu_chk_rem(Rem, Subst, Absorbed) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> [ok];
        false ->
            Eq0 = al_car(Rem),
            L1 = al_nth(0, Eq0),
            L2 = al_nth(1, Eq0),
            W1 = xa_vlu_subst_work(L1, Subst),
            W2 = xa_vlu_subst_work(L2, Subst),
            Diff = case (al_truthy(W1) andalso al_truthy(W2)) of
                true -> xa_vlin_work_add(W1, xa_vlin_work_scale(W2, -1));
                false -> nil
            end,
            case (Diff =:= nil orelse Diff =:= []) of
                true -> [budget, L1, L2];
                false ->
                    Fl = al_car(xa_vlu_split_flex(al_nth(1, Diff), nil, nil)),
                    case al_truthy(xa_vlu_any_absorbed_p(Fl, Absorbed)) of
                        true -> xa_vlu_chk_rem(al_cdr(Rem), Subst, Absorbed);
                        false ->
                            [
                                underdet,
                                xa_vlin_work_slot(W1),
                                xa_vlin_work_slot(W2),
                                al_car(al_nth(0, Fl)),
                                al_car(al_nth(1, Fl))
                            ]
                    end
            end
    end.

%% Tests whether any union member in `ms` contains a length-indexed `"vn"` vector.
xa_vlu_or_has_vn_p(Ms, Subst) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_vlu_type_has_vn_p(al_car(Ms), Subst)) of
            true -> true;
            false -> xa_vlu_or_has_vn_p(al_cdr(Ms), Subst)
        end
    end.

%% Merges all keys from absorbed-UV map `src` into `dst`.
xa_vlu_abs_merge(Src, Dst) ->
    case (Src =:= nil orelse Src =:= []) of
        true -> Dst;
        false -> case (Dst =:= nil orelse Dst =:= []) of
            true -> Src;
            false -> xa_vlu_abs_merge_ks(maps:keys(Src), Dst)
        end
    end.

%% Worker of `xa-vlu-abs-merge`.
xa_vlu_abs_merge_ks(Ks, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xa_vlu_abs_merge_ks(al_cdr(Ks), xa_avl_put(al_car(Ks), true, Dst))
    end.

%% Strips probe substitutions from collected union branches, leaving `(eqs abs disjs t1 m)`.
xa_vlu_strip_branches(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bs),
            xa_vlu_strip_branches(
                al_cdr(Bs),
                al_cons([al_nth(0, B), al_nth(1, B), al_nth(2, B), al_nth(4, B), al_nth(5, B)], Acc)
            )
    end.

%% Probes every member of an expected union `(or ...)` under `" ?vlrec"` recording mode,
%% keeping only branches that unify and stay locally feasible against `outer-eqs`.
xa_vlu_or_some_probe(T1, Ms, Subst, OuterEqs, N, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            _C = xa_gtyp_size_chk(N, (4 * xa_gtyp_size_lim())),
            M = al_car(Ms),
            Sprobe = xa_avl_put(" ?vlrec", true, xa_avl_put(" ?vltx", [nil, nil, nil, nil], Subst)),
            R = xa_gtyp_unify_loop_n([al_cons(T1, M)], Sprobe, N),
            case al_null(al_car(R)) of
                true -> xa_vlu_or_some_probe(T1, al_cdr(Ms), Subst, OuterEqs, (N + 1), Acc);
                false ->
                    Bs = al_cdr(R),
                    Btx = maps:get(" ?vltx", Bs, nil),
                    Beqs = lists:reverse(al_nth(0, Btx)),
                    CheckEqs = xa_append_fast(OuterEqs, Beqs),
                    Sbase = xa_avl_put(" ?vlrec", nil, xa_vlu_tx_restore(Subst, nil)),
                    Ok = ((CheckEqs =:= nil orelse CheckEqs =:= []) orelse
                        (al_car(xa_vlu_solve_fix(CheckEqs, Sbase, xa_vlu_facts(Sbase))) =:= ok)),
                    xa_vlu_or_some_probe(
                        T1,
                        al_cdr(Ms),
                        Subst,
                        OuterEqs,
                        (N + 1),
                        case al_truthy(Ok) of
                            true -> al_cons([Beqs, al_nth(1, Btx), al_nth(3, Btx), Bs, T1, M], Acc);
                            false -> Acc
                        end
                    )
            end
    end.

%% Handles `xa-gtyp-unify-or-some` inside an active length transaction: prunes infeasible
%% union members, commits unique surviving members inline, and defers 2+ feasible members as
%% a disjunction in `" ?vltx"` to be resolved by unit propagation and bounded search at commit.
xa_vlu_or_some(T1, Ms, Subst, N) ->
    Tx = maps:get(" ?vltx", Subst, nil),
    OuterEqs = lists:reverse(al_nth(0, Tx)),
    PrevRec = maps:get(" ?vlrec", Subst, nil),
    Bs = xa_vlu_or_some_probe(T1, Ms, Subst, OuterEqs, N, nil),
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(nil, Subst);
        false -> case al_null(al_cdr(Bs)) of
            true -> B = al_car(Bs),
            S1 = xa_avl_put(" ?vlrec", PrevRec, al_nth(3, B)),
            Neqs = xa_rev_prepend(al_nth(0, B), al_nth(0, Tx)),
            Nabs = xa_vlu_abs_merge(al_nth(1, B), al_nth(1, Tx)),
            Ndisjs = xa_append_fast(al_nth(2, B), al_nth(3, Tx)),
            al_cons(true, xa_avl_put(" ?vltx", [Neqs, Nabs, al_nth(2, Tx), Ndisjs], S1));
            false -> D = xa_vlu_strip_branches(Bs, nil),
            al_cons(true, xa_avl_put(
    " ?vltx",
    [al_nth(0, Tx), al_nth(1, Tx), al_nth(2, Tx), al_cons(D, al_nth(3, Tx))],
    Subst
))
        end
    end.

%% Filters branches of one disjunction to those locally feasible under `(subst, rem, facts)`.
xa_vlu_filter_branches(Bs, Subst, Rem, Facts, Acc, LastErr) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(lists:reverse(Acc), LastErr);
        false ->
            B = al_car(Bs),
            Res = xa_vlu_solve_fix(xa_append_fast(Rem, al_nth(0, B)), Subst, Facts),
            case (al_car(Res) =:= ok) of
                true -> xa_vlu_filter_branches(al_cdr(Bs), Subst, Rem, Facts, al_cons(B, Acc), LastErr);
                false -> xa_vlu_filter_branches(al_cdr(Bs), Subst, Rem, Facts, Acc, Res)
            end
    end.

%% Selects the disjunction with the fewest feasible branches (MRV + unit propagation: 0 prunes
%% immediately, 1 resolves deterministically without branching). Returns `(best-bs others err)`.
xa_vlu_pick_disj(Disjs, Subst, Rem, Facts, Before, BestC, BestBs, BestOthers, LastErr) ->
    case (Disjs =:= nil orelse Disjs =:= []) of
        true -> [BestBs, BestOthers, LastErr];
        false ->
            D = al_car(Disjs),
            Fr = xa_vlu_filter_branches(D, Subst, Rem, Facts, nil, LastErr),
            Fbs = al_car(Fr),
            Err1 = al_cdr(Fr),
            Cnt = xa_list_len(Fbs),
            Others = xa_append_fast(lists:reverse(Before), al_cdr(Disjs)),
            case (Cnt =:= 0) of
                true -> [nil, Others, Err1];
                false -> case ((BestC < 0) orelse (Cnt < BestC)) of
                    true -> case (Cnt =:= 1) of
                        true -> [Fbs, Others, Err1];
                        false -> xa_vlu_pick_disj(al_cdr(Disjs), Subst, Rem, Facts, al_cons(D, Before), Cnt, Fbs, Others, Err1)
                    end;
                    false -> xa_vlu_pick_disj(
                        al_cdr(Disjs),
                        Subst,
                        Rem,
                        Facts,
                        al_cons(D, Before),
                        BestC,
                        BestBs,
                        BestOthers,
                        Err1
                    )
                end
            end
    end.

%% Pushes candidate search states for each feasible branch onto `work` in source order.
xa_vlu_push_branch_states(Rbs, Subst, Rem, Abs, Others, Replays, Work) ->
    case (Rbs =:= nil orelse Rbs =:= []) of
        true -> Work;
        false ->
            B = al_car(Rbs),
            St = [
                Subst,
                xa_append_fast(Rem, al_nth(0, B)),
                xa_vlu_abs_merge(al_nth(1, B), Abs),
                xa_append_fast(al_nth(2, B), Others),
                al_cons(al_cons(al_nth(3, B), al_nth(4, B)), Replays)
            ],
            xa_vlu_push_branch_states(al_cdr(Rbs), Subst, Rem, Abs, Others, Replays, al_cons(St, Work))
    end.

%% Replays value-type unification pairs for every chosen union branch after lengths commit.
xa_vlu_replay_pairs(Replays, Subst) ->
    case (Replays =:= nil orelse Replays =:= []) of
        true -> al_cons(true, Subst);
        false ->
            Pr = al_car(Replays),
            S0 = xa_avl_put(" ?vlrec", nil, xa_vlu_tx_restore(Subst, nil)),
            R = xa_gtyp_unify_loop_n([Pr], S0, 0),
            case al_truthy(al_car(R)) of
                true -> xa_vlu_replay_pairs(al_cdr(Replays), al_cdr(R));
                false -> [nil | [replay, al_car(Pr), al_cdr(Pr)]]
            end
    end.

%% Explicit-stack bounded backtracking search with MRV unit propagation over deferred union
%% length disjunctions. Returns `(t . subst')` on the first consistent assignment or `(nil . err)`.
xa_vlu_search_disjs(Work, Budget, LastErr) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> al_cons(nil, case (LastErr =:= nil orelse LastErr =:= []) of
    true -> [mismatch, nil, nil];
    false -> LastErr
end);
        false -> case (Budget =< 0) of
            true -> [nil | [budget, nil, nil]];
            false -> St = al_car(Work),
            RestWork = al_cdr(Work),
            Subst = al_nth(0, St),
            Eqs = al_nth(1, St),
            Abs = al_nth(2, St),
            Disjs = al_nth(3, St),
            Replays = al_nth(4, St),
            Facts = xa_vlu_facts(Subst),
            Res = case (Eqs =:= nil orelse Eqs =:= []) of
                true -> [ok, Subst, nil];
                false -> xa_vlu_solve_fix(Eqs, Subst, Facts)
            end,
            case (not (al_car(Res) =:= ok)) of
                true -> xa_vlu_search_disjs(RestWork, (Budget - 1), Res);
                false ->
                    S1 = al_nth(1, Res),
                    Rem = al_nth(2, Res),
                    case (Disjs =:= nil orelse Disjs =:= []) of
                        true ->
                            Cr = xa_vlu_chk_rem(Rem, S1, Abs),
                            case (not (al_car(Cr) =:= ok)) of
                                true -> xa_vlu_search_disjs(RestWork, (Budget - 1), Cr);
                                false ->
                                    Rr = xa_vlu_replay_pairs(lists:reverse(Replays), S1),
                                    case al_truthy(al_car(Rr)) of
                                        true -> Rr;
                                        false -> xa_vlu_search_disjs(RestWork, (Budget - 1), al_cdr(Rr))
                                    end
                            end;
                        false ->
                            Pk = xa_vlu_pick_disj(Disjs, S1, Rem, Facts, nil, -1, nil, nil, LastErr),
                            case al_null(al_nth(0, Pk)) of
                                true -> xa_vlu_search_disjs(RestWork, (Budget - 1), al_nth(2, Pk));
                                false ->
                                    xa_vlu_search_disjs(
                                        xa_vlu_push_branch_states(
                                            lists:reverse(al_nth(0, Pk)),
                                            S1,
                                            Rem,
                                            Abs,
                                            al_nth(1, Pk),
                                            Replays,
                                            RestWork
                                        ),
                                        (Budget - 1),
                                        al_nth(2, Pk)
                                    )
                            end
                    end
            end
        end
    end.

%% Non-raising commit of the active transaction on `dyn`: returns `(t . dyn')` on success or `(nil . err)`.
xa_vlu_tx_commit(Dyn) ->
    S0 = al_car(Dyn),
    Tx = case (S0 =:= nil orelse S0 =:= []) of
        true -> nil;
        false -> maps:get(" ?vltx", S0, nil)
    end,
    case (Tx =:= nil orelse Tx =:= []) of
        true -> al_cons(true, Dyn);
        false ->
            Eqs = al_nth(0, Tx),
            Abs = al_nth(1, Tx),
            Outer = al_nth(2, Tx),
            Disjs = al_nth(3, Tx),
            case ((Eqs =:= nil orelse Eqs =:= []) andalso (Disjs =:= nil orelse Disjs =:= [])) of
                true -> [true | al_cons(xa_vlu_tx_restore(S0, Outer), al_cdr(Dyn))];
                false -> case (Disjs =:= nil orelse Disjs =:= []) of
                    true -> S1 = xa_vlu_tx_restore(S0, Outer),
                    Res = xa_vlu_solve_fix(lists:reverse(Eqs), S1, xa_vlu_facts(S1)),
                    case (not (al_car(Res) =:= ok)) of
                        true -> al_cons(nil, Res);
                        false ->
                            Cr = xa_vlu_chk_rem(al_nth(2, Res), al_nth(1, Res), Abs),
                            case (al_car(Cr) =:= ok) of
                                true -> [true | al_cons(al_nth(1, Res), al_cdr(Dyn))];
                                false -> al_cons(nil, Cr)
                            end
                    end;
                    false -> S1_1 = xa_avl_put(" ?vlrec", nil, xa_vlu_tx_restore(S0, nil)),
                    Sr = xa_vlu_search_disjs([[S1_1, lists:reverse(Eqs), Abs, lists:reverse(Disjs), nil]], 256, nil),
                    case al_truthy(al_car(Sr)) of
                        true -> [true | al_cons(xa_vlu_tx_restore(al_cdr(Sr), Outer), al_cdr(Dyn))];
                        false -> al_cons(nil, al_cdr(Sr))
                    end
                end
            end
    end.

%% Feasibility check for a single union alternative trial: rejects provably inconsistent,
%% non-divisible, or negative trials while allowing still-underdetermined multi-variable equations.
xa_vlu_tx_trial_ok_p(Subst) ->
    Tx = case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(" ?vltx", Subst, nil)
    end,
    case ((Tx =:= nil orelse Tx =:= []) orelse al_null(al_nth(0, Tx))) of
        true -> true;
        false ->
            S1 = xa_vlu_tx_restore(Subst, nil),
            Res = xa_vlu_solve_fix(lists:reverse(al_nth(0, Tx)), S1, xa_vlu_facts(S1)),
            (al_car(Res) =:= ok)
    end.

%% Raises the exact Wave-T21 C4, C5, C6, or C7 diagnostic for a failed length transaction.
xa_vlu_tx_raise(Err, Subst) ->
    Tag = al_car(Err),
    Names = case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(" ?vlnames", Subst, nil)
    end,
    case (Tag =:= underdet) of
        true -> A1 = al_nth(1, Err),
        A2 = al_nth(2, Err),
        S1 = xa_vlu_fmt_slot(
            case al_truthy(xa_vlin_p(A2)) of
                true -> A2;
                false -> A1
            end,
            Names
        ),
        S2 = xa_vlu_fmt_slot(
            case al_truthy(xa_vlin_p(A2)) of
                true -> A1;
                false -> A2
            end,
            Names
        ),
        U1 = xa_vlu_uv_disp_name(al_nth(3, Err), Names),
        U2 = xa_vlu_uv_disp_name(al_nth(4, Err), Names),
        error(("Type error: underdetermined length: cannot solve " ++ (S1 ++ (" = " ++ (S2 ++ (" for both " ++ (U1 ++ (" and " ++ (U2 ++ "; give one argument a known length")))))))));
        false -> case (Tag =:= neg) of
            true -> error(("Type error: length " ++ (xa_vlu_fmt_slot(al_nth(1, Err), Names) ++ (" inferred for " ++ (xa_vlu_uv_disp_name(al_nth(2, Err), Names) ++ " may be negative")))));
            false -> case (Tag =:= budget) of
                true -> error(("Type error: length " ++ (xa_vlu_fmt_slot(
    case al_truthy(xa_vlin_p(al_nth(2, Err))) of
        true -> al_nth(2, Err);
        false -> al_nth(1, Err)
    end,
    Names
) ++ " exceeds the length budget")));
                false -> case (Tag =:= replay) of
                    true -> error(("Type error: argument expected " ++ (xa_gtyp_fmt_eval(al_nth(2, Err), Subst, nil) ++ (", got " ++ xa_gtyp_fmt_eval(al_nth(1, Err), Subst, nil)))));
                    false -> error(("Type error: length mismatch: " ++ (xa_vlu_fmt_slot(al_nth(2, Err), Names) ++ (" vs " ++ xa_vlu_fmt_slot(al_nth(1, Err), Names)))))
                end
            end
        end
    end.

%% Commits the active transaction on `dyn` or raises the exact C4/C5/C6/C7 diagnostic.
xa_vlu_tx_commit_or_raise(Dyn) ->
    R = xa_vlu_tx_commit(Dyn),
    case al_truthy(al_car(R)) of
        true -> al_cdr(R);
        false -> xa_vlu_tx_raise(al_cdr(R), al_car(Dyn))
    end.

%% Runs `xa-gtyp-chk-arg-pairs` with `tmap` display names installed for length diagnostics.
xa_vlu_chk_arg_pairs_tmap(Hn, Args, Exps, Tmap, State, Dyn) ->
    case (Tmap =:= nil orelse Tmap =:= []) of
        true -> xa_gtyp_chk_arg_pairs(Hn, Args, Exps, State, Dyn);
        false ->
            S0 = al_car(Dyn),
            Prev = case (S0 =:= nil orelse S0 =:= []) of
                true -> nil;
                false -> maps:get(" ?vlnames", S0, nil)
            end,
            Dyn1 = al_cons(xa_vlu_note_tmap_names(Tmap, S0), al_cdr(Dyn)),
            Dyn2 = xa_gtyp_chk_arg_pairs(Hn, Args, Exps, State, Dyn1),
            al_cons(xa_avl_put(" ?vlnames", Prev, al_car(Dyn2)), al_cdr(Dyn2))
    end.

%% Replaces unknown-tail parameter slots carrying `"vn"` (without definite effect claims) with `nil`
%% so gradual absorption handles them cleanly instead of flagging C4 on partial prefix arguments.
xa_vlu_apply_unk_tail(Ps, Npre, Subst, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xa_vlu_apply_unk_tail(
                al_cdr(Ps),
                (Npre - 1),
                Subst,
                al_cons(case ((Npre =< 0) andalso
                    al_truthy(xa_vlu_type_has_vn_p(P, Subst)) andalso
                    al_null(xa_gtyp_eff_cast_bad_p(P, Subst))) of
                    true -> nil;
                    false -> P
                end, Acc)
            )
    end.

%% Handles `(apply fn ...)` when `ft0` mentions a length-indexed vector: reconstructs exact args
%% when possible and widens unresolved lengths when the spread tail is unknown.
xa_vlu_apply_vn(Hn, Ft0, ArgsOrig, ArgVals, Env, State, Dyn) ->
    RemOrig = case (is_list(ArgsOrig) andalso ArgsOrig =/= []) of
        true -> al_cdr(ArgsOrig);
        false -> nil
    end,
    Ap = xa_gtyp_apply_args(Ft0, al_cdr(ArgVals), RemOrig, Env, State, Dyn),
    case al_truthy(al_nth(3, Ap)) of
        true -> xa_gtyp_call_fn_type(Hn, Ft0, al_nth(0, Ap), al_nth(1, Ap), Env, State, al_nth(2, Ap));
        false ->
            Dyn1 = xa_gtyp_chk_apply_claims(Hn, al_cdr(ArgVals), RemOrig, al_nth(1, Ft0), Env, State, al_nth(2, Ap)),
            Npre = case al_pairp(al_cdr(ArgVals)) of
                true -> (xa_list_len(al_cdr(ArgVals)) - 1);
                false -> 0
            end,
            Av = xa_vlu_apply_unk_tail(al_nth(0, Ap), Npre, al_car(Dyn1), nil),
            R = xa_gtyp_call_fn_type(Hn, Ft0, Av, al_nth(1, Ap), Env, State, Dyn1),
            al_cons(xa_vlu_widen_call_ret(al_car(R), [Ft0]), al_cdr(R))
    end.

%% Verifies that `raw-hn` resolves to its builtin identity (not shadowed locally, in module defs,
%% or by an imported function signature).
xa_vlu_unshadowed_bi_p(RawHn, Env, State) ->
    case xa_bi_alias_p(RawHn) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (al_null(xa_avl_get(RawHn, al_car(Env))) andalso
                al_null(xa_sb_has_p(RawHn, al_at(State, 1))) andalso
                al_null(xa_gtyp_raw_signature(RawHn, State)) andalso
                al_null(xa_sb_has_p(RawHn, al_at(State, 2))))
    end.

%% Maps a vector-length builtin name to the vector family it measures (`'any` for polymorphic `len`).
xa_vlu_len_bi_kind(Bn) ->
    case (Bn =:= "len") of
        true -> any;
        false -> case (Bn =:= "vec-len") of
            true -> "vec";
            false -> case (Bn =:= "f64-vec-len") of
                true -> "f64-vec";
                false -> case (Bn =:= "i64-vec-len") of
                    true -> "i64-vec";
                    false -> case (Bn =:= "f32-vec-len") of
                        true -> "f32-vec";
                        false -> case (Bn =:= "i32-vec-len") of
                            true -> "i32-vec";
                            false -> case (Bn =:= "u8-vec-len") of
                                true -> "u8-vec";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Looks up the indexed length slot of a variable symbol `vsym` when `lk` matches its vector family.
xa_vlu_var_vec_len(Vsym, Lk, Env, Subst) ->
    case (al_null(is_atom(Vsym)) orelse (Vsym =:= nil orelse Vsym =:= [])) of
        true -> nil;
        false ->
            Bh = xa_avl_get(al_str(Vsym), al_car(Env)),
            case (Bh =:= nil orelse Bh =:= []) of
                true -> nil;
                false ->
                    Tv = xa_gtyp_deref(al_cdr(Bh), Subst),
                    case (al_truthy(xa_gtyp_vn_p(Tv)) andalso ((Lk =:= any) orelse (Lk =:= al_nth(1, Tv)))) of
                        true -> xa_vlu_subst_work(al_nth(3, Tv), Subst);
                        false -> case ((is_list(Tv) andalso Tv =/= []) andalso
                            (al_car(Tv) =:= "g") andalso
                            (al_nth(1, Tv) =:= "vec") andalso
                            ((Lk =:= any) orelse (Lk =:= "vec")) andalso
                            (not al_null(xa_gtyp_vec_lit_len(Tv)))) of
                            true -> [xa_gtyp_vec_lit_len(Tv), nil];
                            false -> case ((is_list(Tv) andalso Tv =/= []) andalso
                                (al_car(Tv) =:= "g") andalso
                                (al_nth(1, Tv) =:= "tuple") andalso
                                ((Lk =:= any) orelse (Lk =:= "vec"))) of
                                true -> [xa_list_len(al_nth(2, Tv)), nil];
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Reads a pure `i64` expression as a bounded canonical length slot, or `nil` if unanalyzable.
xa_vlu_len_expr(Expr, Env, State, Subst) ->
    xa_vlin_work_slot(xa_vlu_le_eval(Expr, Env, State, Subst, 1, 0, nil)).

%% Explicit-stack evaluator for `xa-vlu-len-expr` (bounded at depth <= 8, nodes <= 32).
xa_vlu_le_eval(Expr, Env, State, Subst, Depth, Nodes, Kstk) ->
    case ((Depth > 8) orelse (Nodes >= 32)) of
        true -> nil;
        false ->
            N1 = (Nodes + 1),
            case al_truthy(xa_vecn_int_lit_p(Expr)) of
                true -> case al_truthy(xa_vlin_in_bound_p(Expr, 1048576)) of
                    true -> xa_vlu_le_cont([Expr, nil], Env, State, Subst, Depth, N1, Kstk);
                    false -> nil
                end;
                false -> case (is_atom(Expr) andalso (not (Expr =:= nil orelse Expr =:= []))) of
                    true -> Nm = al_str(Expr),
                    Mset = al_at(State, 4),
                    Lh = case al_truthy(xa_sb_has_p(Nm, Mset)) of
                        true -> nil;
                        false -> xa_avl_get((" ?le:" ++ Nm), al_cdr(Env))
                    end,
                    case ((not (Lh =:= nil orelse Lh =:= [])) andalso (not al_null(al_cdr(Lh)))) of
                        true -> xa_vlu_le_cont(xa_vlu_subst_work(al_cdr(Lh), Subst), Env, State, Subst, Depth, N1, Kstk);
                        false -> nil
                    end;
                    false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                        is_atom(al_car(Expr)) andalso
                        al_truthy(xa_proper_list_p(Expr))) of
                        true -> RawHn = string:lowercase(al_str(al_car(Expr))),
                        Args = al_cdr(Expr),
                        Argc = xa_list_len(Args),
                        case al_null(xa_vlu_unshadowed_bi_p(RawHn, Env, State)) of
                            true -> nil;
                            false ->
                                Bn = xa_bi_name(RawHn),
                                Lk = case (Argc =:= 1) of
                                    true -> xa_vlu_len_bi_kind(Bn);
                                    false -> nil
                                end,
                                case (not (Lk =:= nil orelse Lk =:= [])) of
                                    true -> W = xa_vlu_var_vec_len(al_car(Args), Lk, Env, Subst),
                                    case (W =:= nil orelse W =:= []) of
                                        true -> nil;
                                        false -> xa_vlu_le_cont(W, Env, State, Subst, Depth, N1, Kstk)
                                    end;
                                    false -> case ((Bn =:= "+") andalso (Argc >= 2) andalso (Argc =< 8)) of
                                        true -> xa_vlu_le_eval(
                                            al_car(Args),
                                            Env,
                                            State,
                                            Subst,
                                            (Depth + 1),
                                            N1,
                                            al_cons([add, [0, nil], al_cdr(Args), Depth], Kstk)
                                        );
                                        false -> case ((Bn =:= "-") andalso (Argc =:= 2)) of
                                            true -> xa_vlu_le_eval(
                                                al_car(Args),
                                                Env,
                                                State,
                                                Subst,
                                                (Depth + 1),
                                                N1,
                                                al_cons([sub1, al_nth(1, Args), Depth], Kstk)
                                            );
                                            false -> case ((Bn =:= "*") andalso (Argc =:= 2)) of
                                                true -> case (al_truthy(xa_vecn_int_lit_p(al_car(Args))) andalso
                                                    (al_car(Args) >= 0) andalso
                                                    (al_car(Args) =< 1048576)) of
                                                    true -> xa_vlu_le_eval(
                                                        al_nth(1, Args),
                                                        Env,
                                                        State,
                                                        Subst,
                                                        (Depth + 1),
                                                        N1,
                                                        al_cons([mul, al_car(Args), Depth], Kstk)
                                                    );
                                                    false -> case (al_truthy(xa_vecn_int_lit_p(al_nth(1, Args))) andalso
                                                        (al_nth(1, Args) >= 0) andalso
                                                        (al_nth(1, Args) =< 1048576)) of
                                                        true -> xa_vlu_le_eval(
                                                            al_car(Args),
                                                            Env,
                                                            State,
                                                            Subst,
                                                            (Depth + 1),
                                                            N1,
                                                            al_cons([mul, al_nth(1, Args), Depth], Kstk)
                                                        );
                                                        false -> nil
                                                    end
                                                end;
                                                false -> nil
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

%% Continuation step of `xa-vlu-le-eval` combining `+`, `-`, and literal `*` work forms.
xa_vlu_le_cont(W, Env, State, Subst, Depth, Nodes, Kstk) ->
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> case (Kstk =:= nil orelse Kstk =:= []) of
            true -> W;
            false -> Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= add) of
                true -> Acc1 = xa_vlin_work_add(al_nth(1, Fr), W),
                Todo = al_nth(2, Fr),
                case (Acc1 =:= nil orelse Acc1 =:= []) of
                    true -> nil;
                    false -> case (Todo =:= nil orelse Todo =:= []) of
                        true -> xa_vlu_le_cont(Acc1, Env, State, Subst, al_nth(3, Fr), Nodes, Rem);
                        false -> xa_vlu_le_eval(
                            al_car(Todo),
                            Env,
                            State,
                            Subst,
                            (al_nth(3, Fr) + 1),
                            Nodes,
                            al_cons([add, Acc1, al_cdr(Todo), al_nth(3, Fr)], Rem)
                        )
                    end
                end;
                false -> case (Kind =:= sub1) of
                    true -> xa_vlu_le_eval(
                        al_nth(1, Fr),
                        Env,
                        State,
                        Subst,
                        (al_nth(2, Fr) + 1),
                        Nodes,
                        al_cons([sub2, W, al_nth(2, Fr)], Rem)
                    );
                    false -> case (Kind =:= sub2) of
                        true -> xa_vlu_le_cont(
                            xa_vlin_work_add(al_nth(1, Fr), xa_vlin_work_scale(W, -1)),
                            Env,
                            State,
                            Subst,
                            al_nth(2, Fr),
                            Nodes,
                            Rem
                        );
                        false -> xa_vlu_le_cont(xa_vlin_work_scale(W, al_nth(1, Fr)), Env, State, Subst, al_nth(2, Fr), Nodes, Rem)
                    end
                end
            end
        end
    end.

%% Records `vn`'s length-expression value in `env` when `vn` is never assigned via `setq`.
xa_vlu_env_bind_len(Vn, Rhs, Evalenv, Mset, State, Subst, Env) ->
    case (not al_null(xa_sb_has_p(Vn, Mset))) of
        true -> Env;
        false ->
            L = xa_vlu_len_expr(Rhs, Evalenv, State, Subst),
            case (L =:= nil orelse L =:= []) of
                true -> Env;
                false -> al_cons(al_car(Env), al_put(al_cdr(Env), (" ?le:" ++ Vn), L))
            end
    end.

%% Recognizes the six Wave-T21 length-aware vector builtins at their exact arities.
xa_vlu_bi_p(Hn, Argc) ->
    case ((Argc =:= 2) andalso
        al_truthy(xa_str_in(Hn, "vec-append", "vec-push", "vec-take", "vec-drop"))) of
        true -> true;
        false -> case ((Argc =:= 3) andalso (Hn =:= "vec-sub")) of
            true -> true;
            false -> case ((Argc =:= 1) andalso (Hn =:= "vec-tail")) of
                true -> true;
                false -> nil
            end
        end
    end.

%% Checks whether a closed-union member list consists solely of one vector family, returning `(fam elem nil nil)`.
xa_vlu_or_vec_info(Ms, Subst, Fam, Elem) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true ->
            case (Fam =:= nil orelse Fam =:= []) of
                true -> bad;
                false -> [Fam, Elem, nil, nil]
            end;
        false ->
            Mi = xa_vlu_vec_info(xa_gtyp_deref(al_car(Ms), Subst), Subst),
            case (not (is_list(Mi) andalso Mi =/= [])) of
                true -> bad;
                false -> case (Fam =:= nil orelse Fam =:= []) of
                    true -> xa_vlu_or_vec_info(al_cdr(Ms), Subst, al_nth(0, Mi), al_nth(1, Mi));
                    false -> case (not (Fam =:= al_nth(0, Mi))) of
                        true -> bad;
                        false -> E1 = case (Elem =:= al_nth(1, Mi)) of
                            true -> Elem;
                            false -> case ((not (Elem =:= nil orelse Elem =:= [])) andalso
                                (not al_null(al_nth(1, Mi))) andalso
                                (al_truthy(xa_gtyp_subst_strict_p(Subst)) orelse
                                    al_truthy(xa_gtyp_any_typed_pid_p([Elem, al_nth(1, Mi)], Subst)) orelse
                                    al_truthy(xa_gtyp_type_has_eff_p([Elem, al_nth(1, Mi)])) orelse
                                    al_truthy(xa_gtyp_any_neg_p([Elem, al_nth(1, Mi)], Subst)))) of
                                true -> xa_gtyp_mk_or(xa_gtyp_resolve_list([Elem, al_nth(1, Mi)], Subst, nil));
                                false -> nil
                            end
                        end,
                        xa_vlu_or_vec_info(al_cdr(Ms), Subst, Fam, E1)
                    end
                end
            end
    end.

%% Classifies a dereferenced operand for the six vector builtins into `(list fam elem len empty-p)`,
%% `'unk` (gradual/open UV), `'err` (bottom), or `'bad` (provably non-vector).
xa_vlu_vec_info(T0, Subst) ->
    case (T0 =:= nil orelse T0 =:= []) of
        true -> unk;
        false -> case (T0 =:= "__err__") of
            true -> err;
            false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "uv")) of
                true -> unk;
                false -> case al_truthy(xa_gtyp_vn_p(T0)) of
                    true -> Vl = xa_vlu_deref_len(al_nth(3, T0), Subst),
                    [
                        al_nth(1, T0),
                        al_nth(2, T0),
                        Vl,
                        ((al_nth(1, T0) =:= "vec") andalso al_null(al_nth(2, T0)) andalso (Vl =:= 0))
                    ];
                    false -> case (T0 =:= "vec") of
                        true -> ["vec", nil, nil, nil];
                        false -> case al_truthy(xa_vecn_packed_kind_p(T0)) of
                            true -> [T0, xa_vecn_packed_elem(T0), nil, nil];
                            false -> case ((is_list(T0) andalso T0 =/= []) andalso
                                (al_car(T0) =:= "g") andalso
                                (al_nth(1, T0) =:= "vec") andalso
                                (xa_list_len(al_nth(2, T0)) =:= 1)) of
                                true -> Ll = xa_gtyp_vec_lit_len(T0),
                                ["vec", al_car(al_nth(2, T0)), Ll, (xa_nth_safe(3, T0) =:= empty)];
                                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h") andalso (al_nth(1, T0) =:= "vec")) of
                                    true -> Ls = xa_nth_safe(2, T0),
                                    [
                                        "vec",
                                        case (is_list(Ls) andalso Ls =/= []) of
                                            true -> xa_vlu_tuple_elem(Ls, Subst);
                                            false -> nil
                                        end,
                                        case (is_list(Ls) andalso Ls =/= []) of
                                            true -> xa_list_len(Ls);
                                            false -> nil
                                        end,
                                        nil
                                    ];
                                    false -> case ((is_list(T0) andalso T0 =/= []) andalso
                                        (al_car(T0) =:= "g") andalso
                                        (al_nth(1, T0) =:= "tuple")) of
                                        true -> Es = al_nth(2, T0),
                                        ["vec", xa_vlu_tuple_elem(Es, Subst), xa_list_len(Es), (Es =:= nil orelse Es =:= [])];
                                        false -> case ((is_list(T0) andalso T0 =/= []) andalso
                                            (al_car(T0) =:= "tp") andalso
                                            (xa_gtyp_tp_ref_kind(T0) =:= "vec")) of
                                            true -> ["vec", nil, nil, nil];
                                            false -> case al_truthy(xa_gtyp_or_p(T0)) of
                                                true -> xa_vlu_or_vec_info(al_nth(1, T0), Subst, nil, nil);
                                                false -> bad
                                            end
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

%% Common element type of a tuple or heterogeneous vector when all slots agree nominally, closing to `(or ...)`
%% under `--strict-types` or when slots carry typed pids/effects/negative obligations, else `nil`.
xa_vlu_tuple_elem(Es, Subst) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false ->
            Same = xa_vlu_tuple_elem_loop(al_cdr(Es), xa_gtyp_deref(al_car(Es), Subst), Subst),
            case (not (Same =:= nil orelse Same =:= [])) of
                true -> Same;
                false -> case (al_truthy(xa_gtyp_subst_strict_p(Subst)) orelse
                    al_truthy(xa_gtyp_any_typed_pid_p(Es, Subst)) orelse
                    al_truthy(xa_gtyp_type_has_eff_p(Es)) orelse
                    al_truthy(xa_gtyp_any_neg_p(Es, Subst))) of
                    true -> xa_gtyp_mk_or(xa_gtyp_resolve_list(Es, Subst, nil));
                    false -> nil
                end
            end
    end.

%% Worker of `xa-vlu-tuple-elem`.
xa_vlu_tuple_elem_loop(Es, E0, Subst) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> E0;
        false -> case (xa_gtyp_deref(al_car(Es), Subst) =:= E0) of
            true -> xa_vlu_tuple_elem_loop(al_cdr(Es), E0, Subst);
            false -> nil
        end
    end.

%% Builds a length-indexed vector type when `len` is valid and non-negativity is entailed, else unindexed.
xa_vlu_mk_vec_res(Fam, Elem, Len, Facts) ->
    case ((not (Len =:= nil orelse Len =:= [])) andalso al_truthy(xa_vlin_nonneg_p(Len, Facts))) of
        true -> xa_gtyp_mk_vn_k(Fam, Elem, Len, inf);
        false -> case (not (Fam =:= "vec")) of
            true -> Fam;
            false -> case (Elem =:= nil orelse Elem =:= []) of
                true -> "vec";
                false -> ["g", "vec", [Elem]]
            end
        end
    end.

%% Unifies two `"vec"` element types nominally and invariantly for `vec-append`, returning `(elem . dyn')`.
xa_vlu_elem_unify_nom(E1, E2, Empty1, Empty2, State, Dyn) ->
    D1 = xa_gtyp_deref(E1, al_car(Dyn)),
    D2 = xa_gtyp_deref(E2, al_car(Dyn)),
    case (al_truthy(Empty1) andalso (D1 =:= nil orelse D1 =:= [])) of
        true -> al_cons(D2, Dyn);
        false -> case (al_truthy(Empty2) andalso (D2 =:= nil orelse D2 =:= [])) of
            true -> al_cons(D1, Dyn);
            false -> case ((D1 =:= nil orelse D1 =:= []) andalso (D2 =:= nil orelse D2 =:= [])) of
                true -> al_cons(nil, Dyn);
                false -> case (D1 =:= nil orelse D1 =:= []) of
                    true -> case al_truthy(xa_gtyp_eff_claim_neg_p(D2, al_car(Dyn))) of
                        true -> error(("Type error in " ++ (al_at(State, 0) ++ ": argument to vec-append cannot erase effect obligation")));
                        false -> al_cons(nil, Dyn)
                    end;
                    false -> case (D2 =:= nil orelse D2 =:= []) of
                        true -> case al_truthy(xa_gtyp_eff_claim_neg_p(D1, al_car(Dyn))) of
                            true -> error(("Type error in " ++ (al_at(State, 0) ++ ": argument to vec-append cannot erase effect obligation")));
                            false -> al_cons(nil, Dyn)
                        end;
                        false -> U1 = xa_gtyp_unify_one(D1, D2, Dyn),
                        case al_null(al_car(U1)) of
                            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-append element type mismatch: " ++ (xa_gtyp_fmt_eval(D1, al_car(Dyn), nil) ++ (" vs " ++ xa_gtyp_fmt_eval(D2, al_car(Dyn), nil)))))));
                            false ->
                                Dyn1 = al_cdr(U1),
                                U2 = xa_gtyp_unify_one(D2, D1, Dyn1),
                                case (al_truthy(al_car(U2)) andalso
                                    al_truthy(xa_gtyp_inv_eq_loop([al_cons(D1, D2)], al_car(al_cdr(U2))))) of
                                    true ->
                                        Dyn2 = al_cdr(U2),
                                        al_cons(xa_gtyp_resolve_eval(xa_gtyp_bot_keep(D1, D2, al_car(Dyn2)), al_car(Dyn2), nil), Dyn2);
                                    false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-append element type mismatch: " ++ (xa_gtyp_fmt_eval(D1, al_car(Dyn), nil) ++ (" vs " ++ xa_gtyp_fmt_eval(D2, al_car(Dyn), nil)))))))
                                end
                        end
                    end
                end
            end
        end
    end.

%% Types `(vec-append a b)` across all six vector families with nominal invariant element unification.
xa_vlu_eval_append(ArgVals, State, Dyn) ->
    Subst = al_car(Dyn),
    D1 = xa_gtyp_deref(al_nth(0, ArgVals), Subst),
    D2 = xa_gtyp_deref(al_nth(1, ArgVals), Subst),
    I1 = xa_vlu_vec_info(D1, Subst),
    I2 = xa_vlu_vec_info(D2, Subst),
    case (I1 =:= bad) of
        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-append expected vector, got " ++ xa_gtyp_fmt_eval(D1, Subst, nil)))));
        false -> case (I2 =:= bad) of
            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-append expected vector, got " ++ xa_gtyp_fmt_eval(D2, Subst, nil)))));
            false -> case ((not (is_list(I1) andalso I1 =/= [])) andalso (not (is_list(I2) andalso I2 =/= []))) of
                true -> al_cons(case ((I1 =:= err) orelse (I2 =:= err)) of
    true -> "__err__";
    false -> nil
end, Dyn);
                false -> case (not (is_list(I1) andalso I1 =/= [])) of
                    true -> F2 = al_nth(0, I2),
                    case ((F2 =:= "vec") andalso al_truthy(xa_gtyp_eff_claim_neg_p(al_nth(1, I2), Subst))) of
                        true -> error(("Type error in " ++ (al_at(State, 0) ++ ": argument to vec-append cannot erase effect obligation")));
                        false ->
                            al_cons(case (F2 =:= "vec") of
    true -> "vec";
    false -> F2
end, Dyn)
                    end;
                    false -> case (not (is_list(I2) andalso I2 =/= [])) of
                        true -> F1 = al_nth(0, I1),
                        case ((F1 =:= "vec") andalso al_truthy(xa_gtyp_eff_claim_neg_p(al_nth(1, I1), Subst))) of
                            true -> error(("Type error in " ++ (al_at(State, 0) ++ ": argument to vec-append cannot erase effect obligation")));
                            false ->
                                al_cons(case (F1 =:= "vec") of
    true -> "vec";
    false -> F1
end, Dyn)
                        end;
                        false -> case (not (al_nth(0, I1) =:= al_nth(0, I2))) of
                            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-append expected " ++ (al_nth(0, I1) ++ (", got " ++ xa_gtyp_fmt_eval(D2, Subst, nil)))))));
                            false -> Fam = al_nth(0, I1),
                            Er = case (Fam =:= "vec") of
                                true -> xa_vlu_elem_unify_nom(al_nth(1, I1), al_nth(1, I2), al_nth(3, I1), al_nth(3, I2), State, Dyn);
                                false -> al_cons(al_nth(1, I1), Dyn)
                            end,
                            Dyn1 = al_cdr(Er),
                            L1 = al_nth(2, I1),
                            L2 = al_nth(2, I2),
                            Lsum = case ((not (L1 =:= nil orelse L1 =:= [])) andalso (not (L2 =:= nil orelse L2 =:= []))) of
                                true -> xa_vlin_add(L1, L2);
                                false -> nil
                            end,
                            al_cons(xa_vlu_mk_vec_res(Fam, al_car(Er), Lsum, xa_vlu_facts(al_car(Dyn1))), Dyn1)
                        end
                    end
                end
            end
        end
    end.

%% Types `(vec-push v x)` across all six vector families, returning `(fam (+ L 1))` when `v` is indexed.
xa_vlu_eval_push(ArgsOrig, ArgVals, State, Dyn) ->
    Subst = al_car(Dyn),
    D0 = xa_gtyp_deref(al_nth(0, ArgVals), Subst),
    Tx = al_nth(1, ArgVals),
    Info = xa_vlu_vec_info(D0, Subst),
    case (Info =:= bad) of
        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-push expected vector, got " ++ xa_gtyp_fmt_eval(D0, Subst, nil)))));
        false -> case (not (is_list(Info) andalso Info =/= [])) of
            true -> _Sl = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
            al_cons(case (Info =:= err) of
    true -> "__err__";
    false -> nil
end, Dyn);
            false -> Fam = al_nth(0, Info),
            Elem = al_nth(1, Info),
            Len0 = al_nth(2, Info),
            Empty0 = al_nth(3, Info),
            _Sl_1 = xa_gtyp_chk_strict_lam_args(
                ArgsOrig,
                case ((Fam =:= "vec") andalso (not (Elem =:= nil orelse Elem =:= []))) of
                    true -> [nil, Elem];
                    false -> nil
                end,
                State,
                Dyn
            ),
            Er = xa_vlu_push_chk_elem(Fam, Elem, Empty0, Tx, State, Dyn),
            Dyn1 = al_cdr(Er),
            L1 = case (Len0 =:= nil orelse Len0 =:= []) of
                true -> nil;
                false -> xa_vlin_add(Len0, 1)
            end,
            al_cons(xa_vlu_mk_vec_res(Fam, al_car(Er), L1, xa_vlu_facts(al_car(Dyn1))), Dyn1)
        end
    end.

%% Checks the pushed element `tx` against `fam`/`elem`, returning `(result-elem . dyn')`.
xa_vlu_push_chk_elem(Fam, Elem, Empty0, Tx, State, Dyn) ->
    Dt = xa_gtyp_deref(Tx, al_car(Dyn)),
    case ((Fam =:= "f64-vec") orelse (Fam =:= "f32-vec")) of
        true -> Ur = xa_gtyp_compat_one(Tx, "num", Dyn),
        case al_truthy(al_car(Ur)) of
            true -> al_cons("f64", al_cdr(Ur));
            false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-push expected num, got " ++ xa_gtyp_fmt_eval(Tx, al_car(Dyn), nil)))))
        end;
        false -> case (not (Fam =:= "vec")) of
            true -> Ur_1 = xa_gtyp_compat_one(Tx, "i64", Dyn),
            case al_truthy(al_car(Ur_1)) of
                true -> al_cons("i64", al_cdr(Ur_1));
                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-push expected i64, got " ++ xa_gtyp_fmt_eval(Tx, al_car(Dyn), nil)))))
            end;
            false -> case (al_truthy(Empty0) andalso al_null(xa_gtyp_deref(Elem, al_car(Dyn)))) of
                true -> al_cons(case (Dt =:= "__err__") of
    true -> nil;
    false -> Dt
end, Dyn);
                false -> case al_null(xa_gtyp_deref(Elem, al_car(Dyn))) of
                    true -> case al_truthy(xa_gtyp_eff_claim_neg_p(Tx, al_car(Dyn))) of
                        true -> error(("Type error in " ++ (al_at(State, 0) ++ ": argument to vec-push cannot erase effect obligation")));
                        false -> al_cons(nil, Dyn)
                    end;
                    false -> Exp = xa_gtyp_bot_exp(Tx, Elem, al_car(Dyn)),
                    Ur_2 = xa_gtyp_compat_one(Tx, Exp, Dyn),
                    case al_truthy(al_car(Ur_2)) of
                        true ->
                            Dyn1 = al_cdr(Ur_2),
                            al_cons(xa_gtyp_resolve_eval(xa_gtyp_bot_keep(Tx, Elem, al_car(Dyn1)), al_car(Dyn1), nil), Dyn1);
                        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-push expected " ++ (xa_gtyp_fmt_eval(Elem, al_car(Dyn), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Tx, al_car(Dyn), nil)))))))
                    end
                end
            end
        end
    end.

%% Verifies an index argument of `vec-sub`/`vec-take`/`vec-drop` fits `i64`.
xa_vlu_chk_idx_arg(Hn, Ta, State, Dyn) ->
    Ur = xa_gtyp_compat_one(Ta, "i64", Dyn),
    case al_truthy(al_car(Ur)) of
        true -> al_cdr(Ur);
        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected i64, got " ++ xa_gtyp_fmt_eval(Ta, al_car(Dyn), nil)))))))
    end.

%% Types `vec-sub`, `vec-take`, `vec-drop`, and `vec-tail`, returning an indexed slice length only
%% when `0 <= lo`, `lo <= hi`, and `hi <= L` are all entailed under body facts.
xa_vlu_eval_slice(Hn, Argc, ArgsOrig, ArgVals, Env, State, Dyn) ->
    Subst = al_car(Dyn),
    D0 = xa_gtyp_deref(al_nth(0, ArgVals), Subst),
    Info = xa_vlu_vec_info(D0, Subst),
    case (Info =:= bad) of
        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected vector, got " ++ xa_gtyp_fmt_eval(D0, Subst, nil)))))));
        false ->
            Dyn1 = case (Hn =:= "vec-sub") of
                true -> xa_vlu_chk_idx_arg(
                    Hn,
                    al_nth(2, ArgVals),
                    State,
                    xa_vlu_chk_idx_arg(Hn, al_nth(1, ArgVals), State, Dyn)
                );
                false -> case ((Hn =:= "vec-take") orelse (Hn =:= "vec-drop")) of
                    true -> xa_vlu_chk_idx_arg(Hn, al_nth(1, ArgVals), State, Dyn);
                    false -> Dyn
                end
            end,
            case (not (is_list(Info) andalso Info =/= [])) of
                true ->
                    al_cons(case (Info =:= err) of
    true -> "__err__";
    false -> nil
end, Dyn1);
                false ->
                    Fam = al_nth(0, Info),
                    Elem = al_nth(1, Info),
                    Vlen = al_nth(2, Info),
                    S1 = al_car(Dyn1),
                    Facts = xa_vlu_facts(S1),
                    Lo = case (Hn =:= "vec-sub") of
                        true -> xa_vlu_len_expr(al_nth(1, ArgsOrig), Env, State, S1);
                        false -> case (Hn =:= "vec-take") of
                            true -> 0;
                            false -> case (Hn =:= "vec-drop") of
                                true -> xa_vlu_len_expr(al_nth(1, ArgsOrig), Env, State, S1);
                                false -> 1
                            end
                        end
                    end,
                    Hi = case (Hn =:= "vec-sub") of
                        true -> xa_vlu_len_expr(al_nth(2, ArgsOrig), Env, State, S1);
                        false -> case (Hn =:= "vec-take") of
                            true -> xa_vlu_len_expr(al_nth(1, ArgsOrig), Env, State, S1);
                            false -> Vlen
                        end
                    end,
                    Dres = case ((not (Vlen =:= nil orelse Vlen =:= [])) andalso
                        (not (Lo =:= nil orelse Lo =:= [])) andalso
                        (not (Hi =:= nil orelse Hi =:= []))) of
                        true -> xa_vlin_sub(Hi, Lo);
                        false -> nil
                    end,
                    Dtop = case (Dres =:= nil orelse Dres =:= []) of
                        true -> nil;
                        false -> xa_vlin_sub(Vlen, Hi)
                    end,
                    Ok = case (not (Dres =:= nil orelse Dres =:= [])) of
                        true ->
                            case (not (Dtop =:= nil orelse Dtop =:= [])) of
                                true ->
                                    case al_truthy(xa_vlin_nonneg_p(Lo, Facts)) of
                                        true ->
                                            case al_truthy(xa_vlin_nonneg_p(Dres, Facts)) of
                                                true ->
                                                    xa_vlin_nonneg_p(Dtop, Facts);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    al_cons(xa_vlu_mk_vec_res(
    Fam,
    Elem,
    case al_truthy(Ok) of
        true -> Dres;
        false -> nil
    end,
    Facts
), Dyn1)
            end
    end.

%% Dispatches the six Wave-T21 length-aware vector builtins in the generic checker. A `vecp`-refined type parameter
%% operand (`("tp" a "vec")`, `xa-vlu-tp-operands`) holds elements nothing types here: one whose instance owes a
%% negative effect obligation is refused as an element read of it is (`xa-vlu-tp-neg-chk`), and under
%% `--strict-types` the result stays an opaque vector derived from the parameter, as `vec-set` keeps it, rather than a
%% bare `vec`.
xa_vlu_eval_bi(Hn, Argc, ArgsOrig, ArgVals, Env, State, Dyn) ->
    Tps = xa_vlu_tp_operands(Hn, Argc, ArgVals, al_car(Dyn)),
    _Ng = xa_vlu_tp_neg_chk(Hn, Tps, State, Dyn),
    Res = case ((Hn =:= "vec-append") andalso (Argc =:= 2)) of
        true -> xa_vlu_eval_append(ArgVals, State, Dyn);
        false -> case ((Hn =:= "vec-push") andalso (Argc =:= 2)) of
            true -> xa_vlu_eval_push(ArgsOrig, ArgVals, State, Dyn);
            false -> xa_vlu_eval_slice(Hn, Argc, ArgsOrig, ArgVals, Env, State, Dyn)
        end
    end,
    case ((is_list(Tps) andalso Tps =/= []) andalso
        al_truthy(al_at(State, 10)) andalso
        (not (al_car(Res) =:= "__err__"))) of
        true -> al_cons(xa_gtyp_tp_derived(al_car(Tps), "#vx", "vec"), al_cdr(Res));
        false -> Res
    end.

%% The `vecp`-refined type parameter operands (`("tp" a "vec")`) of vector builtin `hn`: its receiver, and the second
%% vector of `vec-append`.
xa_vlu_tp_operands(Hn, Argc, ArgVals, Subst) ->
    D0 = xa_gtyp_deref(al_nth(0, ArgVals), Subst),
    D1 = case ((Hn =:= "vec-append") andalso (Argc =:= 2)) of
        true -> xa_gtyp_deref(al_nth(1, ArgVals), Subst);
        false -> nil
    end,
    R1 = case al_truthy(xa_gtyp_vec_tp_p(D1)) of
        true -> [D1];
        false -> nil
    end,
    case al_truthy(xa_gtyp_vec_tp_p(D0)) of
        true -> al_cons(D0, R1);
        false -> R1
    end.

%% Refuses vector builtin `hn` copying the elements of a type parameter operand of `tps` whose instance owes a negative
%% effect obligation (`xa-gtyp-vecref-neg-chk`); returns t otherwise.
xa_vlu_tp_neg_chk(Hn, Tps, State, Dyn) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> true;
        false ->
            _R = xa_gtyp_vecref_neg_chk(Hn, al_car(Tps), nil, State, al_cons(nil, Dyn)),
            xa_vlu_tp_neg_chk(Hn, al_cdr(Tps), State, Dyn)
    end.

%% Maps a mono-checker type code to its vector family string, `'unk`, or `'bad`.
xa_vlu_mono_vec_kind(T0) ->
    case ((T0 =:= 0) orelse (T0 =:= "__err__")) of
        true -> unk;
        false -> case al_truthy(xa_typ_is_vecn_p(T0)) of
            true -> xa_typ_vecn_kind(T0);
            false -> case al_truthy(xa_typ_is_tup_p(T0)) of
                true -> "vec";
                false -> case (is_list(T0) andalso ((T0 =:= "vec") orelse al_truthy(xa_vecn_packed_kind_p(T0)))) of
                    true -> T0;
                    false -> case al_truthy(xa_typ_is_opt_p(T0)) of
                        true -> xa_vlu_mono_vec_kind(xa_typ_opt_inner(T0));
                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= opt)) of
                            true -> unk;
                            false -> case al_truthy(xa_norm_or_desc_p(T0)) of
                                true -> unk;
                                false -> bad
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validates arguments of the six vector builtins in the default mono checker.
xa_vlu_mono_chk_bi(Hn, Argc, Args, Env, State) ->
    T0 = xa_typ_infer_val(al_nth(0, Args), Env, State),
    K0 = xa_vlu_mono_vec_kind(T0),
    case (K0 =:= bad) of
        true -> error(("Type error in " ++ (al_car(State) ++ (": argument to " ++ (Hn ++ (" expected vector, got " ++ xa_typ_name(T0)))))));
        false -> case ((Hn =:= "vec-append") andalso (Argc =:= 2)) of
            true -> T1 = xa_typ_infer_val(al_nth(1, Args), Env, State),
            K1 = xa_vlu_mono_vec_kind(T1),
            case (K1 =:= bad) of
                true -> error(("Type error in " ++ (al_car(State) ++ (": argument to vec-append expected vector, got " ++ xa_typ_name(T1)))));
                false -> case (is_list(K0) andalso is_list(K1) andalso (not (K0 =:= K1))) of
                    true -> error(("Type error in " ++ (al_car(State) ++ (": argument to vec-append expected " ++ (K0 ++ (", got " ++ xa_typ_name(T1)))))));
                    false -> true
                end
            end;
            false -> case ((Hn =:= "vec-push") andalso (Argc =:= 2)) of
                true -> T1_1 = xa_typ_infer_val(al_nth(1, Args), Env, State),
                case (is_list(K0) andalso
                    ((K0 =:= "f64-vec") orelse (K0 =:= "f32-vec")) andalso
                    (not al_truthy(xa_typ_compat_p(T1_1, "num")))) of
                    true -> error(("Type error in " ++ (al_car(State) ++ (": argument to vec-push expected num, got " ++ xa_typ_name(T1_1)))));
                    false -> case (is_list(K0) andalso
                        (not (K0 =:= "vec")) andalso
                        (not ((K0 =:= "f64-vec") orelse (K0 =:= "f32-vec"))) andalso
                        (not al_truthy(xa_typ_compat_p(T1_1, 1)))) of
                        true -> error(("Type error in " ++ (al_car(State) ++ (": argument to vec-push expected i64, got " ++ xa_typ_name(T1_1)))));
                        false -> true
                    end
                end;
                false -> case ((Hn =:= "vec-sub") andalso (Argc =:= 3)) of
                    true -> T1_2 = xa_typ_infer_val(al_nth(1, Args), Env, State),
                    T2 = xa_typ_infer_val(al_nth(2, Args), Env, State),
                    case (not al_truthy(xa_typ_compat_p(T1_2, 1))) of
                        true -> error(("Type error in " ++ (al_car(State) ++ (": argument to vec-sub expected i64, got " ++ xa_typ_name(T1_2)))));
                        false -> case (not al_truthy(xa_typ_compat_p(T2, 1))) of
                            true -> error(("Type error in " ++ (al_car(State) ++ (": argument to vec-sub expected i64, got " ++ xa_typ_name(T2)))));
                            false -> true
                        end
                    end;
                    false -> case (((Hn =:= "vec-take") orelse (Hn =:= "vec-drop")) andalso (Argc =:= 2)) of
                        true -> T1_3 = xa_typ_infer_val(al_nth(1, Args), Env, State),
                        case al_truthy(xa_typ_compat_p(T1_3, 1)) of
                            true -> true;
                            false -> error(("Type error in " ++ (al_car(State) ++ (": argument to " ++ (Hn ++ (" expected i64, got " ++ xa_typ_name(T1_3)))))))
                        end;
                        false -> true
                    end
                end
            end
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

