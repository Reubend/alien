% [Alien pure view (erlang) | 149 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_gtyp_join_unk/3, xa_gtyp_join_eval/6, xa_gtyp_join_het_keep/3, xa_gtyp_join_cont/5, xa_gtyp_join2/3, xa_gtyp_join2_strict/4, xa_gtyp_env_rebind/4, xa_gtyp_env_put/3, xa_gtyp_env_put_alias/6, xa_gtyp_refine_alias_chain/6, xa_gtyp_env_bind_params/3, xa_gtyp_adt_of_tag_p/2, xa_gtyp_adt_tag_other_safe_p/1, xa_gtyp_adt_tag_member_loop/5, xa_gtyp_adt_tag_member/4, xa_gtyp_refine_adt_var/5, xa_gtyp_unshadowed_bi_p/3, xa_gtyp_tag_eq_pair/3, xa_gtyp_fn_arity_pos_p/2, xa_gtyp_builtin_head_p/3, xa_gtyp_member_kind/1, xa_gtyp_member_kind_st/2, xa_gtyp_pred_kind_must_p/2, xa_gtyp_pred_kind_may_p/2, xa_gtyp_or_filter_may/4, xa_gtyp_or_filter_keep/4, xa_gtyp_narrow_or_pred/5, xa_gtyp_sp_member_must_p/2, xa_gtyp_sp_member_may_p/5, xa_gtyp_struct_boxed_p/2, xa_gtyp_or_filter_sp_may/6, xa_gtyp_or_filter_sp_keep/3, xa_gtyp_narrow_or_sp/7, xa_gtyp_narrow_struct_type/7, xa_gtyp_narrow_scalar_ok_p/2, xa_gtyp_vn_pred_match_p/2, xa_gtyp_narrow_pred_bn_p/1, xa_gtyp_u_members/2, xa_gtyp_u_unk_member_p/1, xa_gtyp_narrow_u_pred/5, xa_gtyp_narrow_nt_pred/5, xa_gtyp_narrow_pred_type/4, xa_gtyp_gen_pred_p/4, xa_gtyp_narrow_push/3, xa_gtyp_narrow_env_loop/4, xa_gtyp_if_then_env/4, xa_gtyp_if_else_env/4, xa_gtyp_case_arm_env/5, xa_gtyp_has_noncov_pos_p/5, xa_gtyp_arg_pairs_fit/4, xa_gtyp_arg_pairs_fit_loop/4, xa_gtyp_nth_front/2, xa_gtyp_nth_front_loop/3, xa_gtyp_chk_arg_pairs/5, xa_gtyp_chk_arg_pairs_raise/5, xa_gtyp_chk_arg_pairs_raise_loop/5, xa_gtyp_lit_ctor_expr_p/3, xa_gtyp_lit_elems_fit/3, xa_gtyp_lit_elem_fit/3, xa_gtyp_lit_fit/6, xa_gtyp_lit_fit_obl_list/6, xa_gtyp_lit_fit_obl/5, xa_gtyp_lit_args/7, xa_gtyp_lam_arg_provisional/4, xa_gtyp_chk_bi_args/6, xa_gtyp_is_list_like_p/1, xa_gtyp_is_vec_like_p/1, xa_gtyp_join_list_loop/5, xa_gtyp_typed_pids_p/1, xa_gtyp_typed_pid_all_p/1, xa_gtyp_join_list/3, xa_gtyp_join_list_keep_neg/2, xa_gtyp_eval_vec_elems/3, xa_gtyp_erase_unbound_uvs/3, xa_gtyp_vec_fields_fit_loop/3, xa_gtyp_vec_fields_fit_p/3, xa_gtyp_eval_vec/5, xa_gtyp_eval_vecref_prim/2, xa_gtyp_put_inferred_map/5, xa_gtyp_is_pvec_type_p/1, xa_gtyp_packed_vec_str_p/1, xa_gtyp_scalar_str_p/1, xa_gtyp_lit_list_len/3, xa_gtyp_type_has_eff_p/1, xa_gtyp_eff_nonempty_p/1, xa_gtyp_adt_slot_types/5, xa_gtyp_adt_slot_type/4, xa_gtyp_nonvec_known_p/1, xa_gtyp_nolen_known_p/1, xa_gtyp_noidx_known_p/1, xa_gtyp_gen_ctx_p/1, xa_gtyp_eval_vecref/6, xa_gtyp_eval_vecset_struct/9, xa_gtyp_slot_strict_fit_p/2, xa_gtyp_fits_all_slots/3, xa_gtyp_vecset_obl/3, xa_gtyp_vecset_widen/4, xa_gtyp_first_neg/2, xa_gtyp_neg_kept_chk/5, xa_gtyp_upd_keep_neg/4, xa_gtyp_has_err_p/1, xa_gtyp_rec_upd_keep_neg/4, xa_gtyp_put_inferred_map_chk/6, xa_gtyp_merge_inferred_maps/5, xa_gtyp_eval_vecset/5, xa_gtyp_quote_atom_type/1, xa_gtyp_quote_flat_list/4, xa_gtyp_quote_add_hds/4, xa_gtyp_quote_wd/2, xa_gtyp_quote_join1/4, xa_gtyp_quote_eval/3, xa_gtyp_quote_add_hds_raw/4, xa_gtyp_quote_close_hds/2, xa_gtyp_quote_elem_next/8, xa_gtyp_quote_cont_elem/4, xa_gtyp_quote_join_elem/9, xa_gtyp_quote_cont/3, xa_gtyp_all_nil_p/1, xa_gtyp_rawsig_untyped_p/1, xa_gtyp_own_uv_or_nil/2, xa_gtyp_eval_append_loop/3, xa_gtyp_eval_append/3, xa_gtyp_append_keep_neg/3, xa_gtyp_append_obl/3, xa_gtyp_non_pair_loop/1, xa_gtyp_non_pair_any_p/1, xa_gtyp_non_pair_p/1, xa_gtyp_unwrap_opt_loop/3, xa_gtyp_opt_res/3, xa_gtyp_non_num_loop/1, xa_gtyp_non_num_all_p/1, xa_gtyp_non_num_p/1, xa_gtyp_chk_num_args/4, xa_gtyp_num_res_join/2, xa_gtyp_num_res_type/3, xa_gtyp_std_poly_p/1, xa_gtyp_getor_elem_any_p/4, xa_gtyp_chk_getor_def/6, xa_gtyp_tuple_getor_slot/5, xa_gtyp_eval_std_poly/6, xa_gtyp_lit_nil_p/1, xa_gtyp_all_pid_p/1, xa_gtyp_send_or_msg/4]).

%% Joins opaque `"__unk__"` with `other`, preserving closed union only when `other` carries a negative effect obligation or typed pid.
xa_gtyp_join_unk(D1, D2, Subst) ->
    case (al_truthy(xa_gtyp_eff_claim_neg_p(D1, Subst)) orelse
        al_truthy(xa_gtyp_eff_claim_neg_p(D2, Subst)) orelse
        al_truthy(xa_gtyp_type_has_typed_pid_p(D1, Subst)) orelse
        al_truthy(xa_gtyp_type_has_typed_pid_p(D2, Subst))) of
        true -> xa_gtyp_mk_or_in([D1, D2], Subst);
        false -> "__unk__"
    end.

%% True when two `"fn"` types should route through `xa-gtyp-join-fn`: always for matching arities, and under
%% `--strict-types` for mismatched arities so incompatible joins fail closed instead of erasing to `any`.
% local
xa_gtyp_join_fn_ok_p(D1, D2, Subst) ->
    case (is_list(D1) andalso D1 =/= []) of
        true ->
            case (is_list(D2) andalso D2 =/= []) of
                true ->
                    case (al_car(D1) =:= "fn") of
                        true ->
                            case (al_car(D2) =:= "fn") of
                                true ->
                                    case (xa_list_len(al_nth(1, D1)) =:= xa_list_len(al_nth(1, D2))) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_gtyp_subst_strict_p(Subst)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Explicit-stack gradual join of two types (bounded by 4x `xa-gtyp-size-lim` visited nodes): widens `(any, T)` to `any`,
%% preserves explicit `(? T)`, joins `"nil"` via `xa-gtyp-join-nil-with`, joins `"values"`, `"g"`, `"fn"` and same-length
%% heterogeneous vector literal slots element-wise, unifies `"uv"`s, rejects two differing nominal effect arguments outright
%% (invariant), splits differing `(pid M)` to a closed union (`xa-gtyp-pid-split-p`), merges heterogeneous list literal
%% element types (`xa-gtyp-het-list-join`), and otherwise keeps the side the other unifies into, bottom-filled.
xa_gtyp_join_eval(T1, T2, Kstk, Dyn, N, StrictP) ->
    N1 = (N + 1),
    _C = xa_gtyp_size_chk_in(N1, (4 * xa_gtyp_size_lim()), al_car(Dyn)),
    Subst = al_car(Dyn),
    D1 = xa_gtyp_deref_raw(T1, Subst),
    D2 = xa_gtyp_deref_raw(T2, Subst),
    case (D1 =:= "__err__") of
        true -> xa_gtyp_join_cont(D2, Kstk, Dyn, N1, StrictP);
        false -> case (D2 =:= "__err__") of
            true -> xa_gtyp_join_cont(D1, Kstk, Dyn, N1, StrictP);
            false -> case ((D1 =:= "__unk__") orelse (D2 =:= "__unk__")) of
                true -> xa_gtyp_join_cont(xa_gtyp_join_unk(D1, D2, Subst), Kstk, Dyn, N1, StrictP);
                false -> case (((D1 =:= nil orelse D1 =:= []) orelse al_truthy(xa_gtyp_ea_p(D1))) andalso
                    (is_list(D2) andalso D2 =/= []) andalso
                    (al_car(D2) =:= "eff")) of
                    true -> xa_gtyp_join_cont(D2, Kstk, Dyn, N1, StrictP);
                    false -> case (((D2 =:= nil orelse D2 =:= []) orelse al_truthy(xa_gtyp_ea_p(D2))) andalso
                        (is_list(D1) andalso D1 =/= []) andalso
                        (al_car(D1) =:= "eff")) of
                        true -> xa_gtyp_join_cont(D1, Kstk, Dyn, N1, StrictP);
                        false -> case (al_truthy(xa_gtyp_ea_p(D1)) orelse al_truthy(xa_gtyp_ea_p(D2))) of
                            true -> xa_gtyp_join_cont(xa_gtyp_join_ea(D1, D2, Subst), Kstk, Dyn, N1, StrictP);
                            false -> case ((D1 =:= nil orelse D1 =:= []) orelse (D2 =:= nil orelse D2 =:= [])) of
                                true -> xa_gtyp_join_cont(xa_gtyp_join_any_claim(D1, D2, Subst), Kstk, Dyn, N1, StrictP);
                                false -> case (al_truthy(xa_gtyp_ja_p(D1)) orelse al_truthy(xa_gtyp_ja_p(D2))) of
                                    true -> xa_gtyp_join_cont(xa_gtyp_join_ja(D1, D2, Subst), Kstk, Dyn, N1, StrictP);
                                    false -> case (D1 =:= "nil") of
                                        true -> xa_gtyp_join_cont(
                                            xa_gtyp_join_keep_neg(xa_gtyp_join_nil_with(D2, StrictP), D1, D2, Subst),
                                            Kstk,
                                            Dyn,
                                            N1,
                                            StrictP
                                        );
                                        false -> case (D2 =:= "nil") of
                                            true -> xa_gtyp_join_cont(
                                                xa_gtyp_join_keep_neg(xa_gtyp_join_nil_with(D1, StrictP), D1, D2, Subst),
                                                Kstk,
                                                Dyn,
                                                N1,
                                                StrictP
                                            );
                                            false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                (al_car(D1) =:= "?") andalso
                                                (is_list(D2) andalso D2 =/= []) andalso
                                                (al_car(D2) =:= "?")) of
                                                true -> xa_gtyp_join_eval(
                                                    al_nth(1, D1),
                                                    al_nth(1, D2),
                                                    al_cons([4, case al_truthy(xa_nth_safe(2, D1)) of true -> xa_nth_safe(2, D2); false -> nil end], Kstk),
                                                    Dyn,
                                                    N1,
                                                    StrictP
                                                );
                                                false -> case ((is_list(D1) andalso D1 =/= []) andalso (al_car(D1) =:= "?")) of
                                                    true -> xa_gtyp_join_eval(al_nth(1, D1), D2, al_cons([4, xa_nth_safe(2, D1)], Kstk), Dyn, N1, StrictP);
                                                    false -> case ((is_list(D2) andalso D2 =/= []) andalso (al_car(D2) =:= "?")) of
                                                        true -> xa_gtyp_join_eval(D1, al_nth(1, D2), al_cons([4, xa_nth_safe(2, D2)], Kstk), Dyn, N1, StrictP);
                                                        false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                            (al_car(D1) =:= "values") andalso
                                                            (is_list(D2) andalso D2 =/= []) andalso
                                                            (al_car(D2) =:= "values")) of
                                                            true -> A1 = al_nth(1, D1),
                                                            A2 = al_nth(1, D2),
                                                            Expl = ((not al_null(xa_nth_safe(2, D1))) orelse (not al_null(xa_nth_safe(2, D2)))),
                                                            case ((A1 =:= nil orelse A1 =:= []) andalso (A2 =:= nil orelse A2 =:= [])) of
                                                                true -> xa_gtyp_join_cont(
                                                                    case al_truthy(Expl) of
                                                                        true -> ["values", nil, true];
                                                                        false -> ["values", nil]
                                                                    end,
                                                                    Kstk,
                                                                    Dyn,
                                                                    N1,
                                                                    StrictP
                                                                );
                                                                false -> case ((is_list(A1) andalso A1 =/= []) andalso (xa_list_len(A1) =:= xa_list_len(A2))) of
                                                                    true -> xa_gtyp_join_eval(
                                                                        al_car(A1),
                                                                        al_car(A2),
                                                                        al_cons([3, nil, al_cdr(A1), al_cdr(A2), Expl], Kstk),
                                                                        Dyn,
                                                                        N1,
                                                                        StrictP
                                                                    );
                                                                    false -> xa_gtyp_join_cont(xa_gtyp_join_keep_neg(nil, D1, D2, Subst), Kstk, Dyn, N1, StrictP)
                                                                end
                                                            end;
                                                            false -> case (((is_list(D1) andalso D1 =/= []) andalso (al_car(D1) =:= "values")) orelse
                                                                ((is_list(D2) andalso D2 =/= []) andalso (al_car(D2) =:= "values"))) of
                                                                true -> xa_gtyp_join_cont(xa_gtyp_join_keep_neg(nil, D1, D2, Subst), Kstk, Dyn, N1, StrictP);
                                                                false -> case (((is_list(D1) andalso D1 =/= []) andalso (al_car(D1) =:= "uv")) orelse
                                                                    ((is_list(D2) andalso D2 =/= []) andalso (al_car(D2) =:= "uv"))) of
                                                                    true -> Ur = xa_gtyp_unify_one(D1, D2, Dyn),
                                                                    case al_truthy(al_car(Ur)) of
                                                                        true -> xa_gtyp_join_cont(xa_gtyp_resolve_eval(D1, al_car(al_cdr(Ur)), nil), Kstk, al_cdr(Ur), N1, StrictP);
                                                                        false -> xa_gtyp_join_cont(xa_gtyp_join_keep_neg(nil, D1, D2, Subst), Kstk, Dyn, N1, StrictP)
                                                                    end;
                                                                    false -> case (al_truthy(xa_gtrec_term_p(D1)) orelse al_truthy(xa_gtrec_term_p(D2))) of
                                                                        true -> Jr = xa_gtrec_join(D1, D2, Dyn, StrictP),
                                                                        xa_gtyp_join_cont(
                                                                            xa_gtyp_join_keep_neg(al_car(Jr), D1, D2, al_car(al_cdr(Jr))),
                                                                            Kstk,
                                                                            al_cdr(Jr),
                                                                            N1,
                                                                            StrictP
                                                                        );
                                                                        false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                                            (al_car(D1) =:= "eff") andalso
                                                                            (is_list(D2) andalso D2 =/= []) andalso
                                                                            (al_car(D2) =:= "eff")) of
                                                                            true -> case (xa_gtyp_fmt_eff(D1) =:= xa_gtyp_fmt_eff(D2)) of
                                                                                true -> xa_gtyp_join_cont(D1, Kstk, Dyn, N1, StrictP);
                                                                                false -> error(("Type error: branches disagree on the invariant effect argument " ++ (xa_gtyp_fmt_eff(D1) ++ (" vs " ++ xa_gtyp_fmt_eff(D2)))))
                                                                            end;
                                                                            false -> case (al_truthy(StrictP) andalso al_truthy(xa_gtyp_pid_gradual_pair_p(D1, D2))) of
                                                                                true -> xa_gtyp_join_cont(xa_gtyp_pid_strict_join(D1, D2), Kstk, Dyn, N1, StrictP);
                                                                                false -> case (al_truthy(xa_gtyp_or_p(D1)) orelse
                                                                                    al_truthy(xa_gtyp_or_p(D2)) orelse
                                                                                    (not al_null(xa_sym_join_gen(D1, D2)))) of
                                                                                    true -> xa_gtyp_join_cont(xa_sym_join_or(D1, D2, Subst), Kstk, Dyn, N1, StrictP);
                                                                                    false -> case (al_truthy(xa_gtyp_vn_p(D1)) orelse al_truthy(xa_gtyp_vn_p(D2))) of
                                                                                        true -> xa_gtyp_join_cont(
                                                                                            xa_gtyp_join_keep_neg(xa_gtyp_join_vn(D1, D2, Subst), D1, D2, Subst),
                                                                                            Kstk,
                                                                                            Dyn,
                                                                                            N1,
                                                                                            StrictP
                                                                                        );
                                                                                        false -> case (is_list(D1) andalso is_list(D2)) of
                                                                                            true -> xa_gtyp_join_cont(xa_gtyp_join_strs_strict(D1, D2, Subst), Kstk, Dyn, N1, StrictP);
                                                                                            false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                                                                (is_list(D2) andalso D2 =/= []) andalso
                                                                                                (al_car(D1) =:= "tp") andalso
                                                                                                (al_car(D2) =:= "tp")) of
                                                                                                true -> xa_gtyp_join_cont(
                                                                                                    xa_gtyp_join_keep_neg(xa_gtyp_join_tp_tp(D1, D2, Subst), D1, D2, Subst),
                                                                                                    Kstk,
                                                                                                    Dyn,
                                                                                                    N1,
                                                                                                    StrictP
                                                                                                );
                                                                                                false -> case (al_null(xa_gtyp_subst_strict_p(Subst)) andalso
                                                                                                    ((al_truthy(xa_gtyp_vec_tp_p(D1)) andalso al_truthy(xa_gtyp_vec_any_p(D2, Subst))) orelse
                                                                                                        (al_truthy(xa_gtyp_vec_tp_p(D2)) andalso al_truthy(xa_gtyp_vec_any_p(D1, Subst))))) of
                                                                                                    true -> xa_gtyp_join_cont(xa_gtyp_join_keep_neg("vec", D1, D2, Subst), Kstk, Dyn, N1, StrictP);
                                                                                                    false -> case (al_truthy(xa_gtyp_tp_scalar_ref_p(xa_gtyp_tp_ref_kind(D1))) andalso
                                                                                                        (xa_gtyp_tp_ref_kind(D1) =:= D2)) of
                                                                                                        true -> xa_gtyp_join_cont(D2, Kstk, Dyn, N1, StrictP);
                                                                                                        false -> case (al_truthy(xa_gtyp_tp_scalar_ref_p(xa_gtyp_tp_ref_kind(D2))) andalso
                                                                                                            (xa_gtyp_tp_ref_kind(D2) =:= D1)) of
                                                                                                            true -> xa_gtyp_join_cont(D1, Kstk, Dyn, N1, StrictP);
                                                                                                            false -> case al_truthy(xa_gtyp_pid_split_p(D1, D2, Subst)) of
                                                                                                                true -> xa_gtyp_join_cont(xa_gtyp_mk_or_in([D1, D2], Subst), Kstk, Dyn, N1, StrictP);
                                                                                                                false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                                                                                    (is_list(D2) andalso D2 =/= []) andalso
                                                                                                                    ((al_car(D1) =:= "g") orelse (al_car(D1) =:= "m")) andalso
                                                                                                                    ((al_car(D2) =:= "g") orelse (al_car(D2) =:= "m")) andalso
                                                                                                                    (al_nth(1, D1) =:= al_nth(1, D2)) andalso
                                                                                                                    (xa_list_len(al_nth(2, D1)) =:= xa_list_len(al_nth(2, D2))) andalso
                                                                                                                    al_pairp(al_nth(2, D1))) of
                                                                                                                    true -> A1_1 = xa_gtyp_join_ev_args(al_nth(1, D1), al_nth(2, D1), al_nth(2, D2), 0, Subst, nil),
                                                                                                                    A2_1 = xa_gtyp_join_ev_args(al_nth(1, D1), al_nth(2, D2), al_nth(2, D1), 0, Subst, nil),
                                                                                                                    Knd = case ((al_car(D1) =:= "m") andalso (al_car(D2) =:= "m")) of
                                                                                                                        true -> 5;
                                                                                                                        false -> 0
                                                                                                                    end,
                                                                                                                    xa_gtyp_join_eval(
                                                                                                                        al_car(A1_1),
                                                                                                                        al_car(A2_1),
                                                                                                                        al_cons([Knd, al_nth(1, D1), nil, al_cdr(A1_1), al_cdr(A2_1)], Kstk),
                                                                                                                        Dyn,
                                                                                                                        N1,
                                                                                                                        StrictP
                                                                                                                    );
                                                                                                                    false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                                                                                        (is_list(D2) andalso D2 =/= []) andalso
                                                                                                                        (al_car(D1) =:= "g") andalso
                                                                                                                        (al_car(D2) =:= "g") andalso
                                                                                                                        (al_nth(1, D1) =:= "list") andalso
                                                                                                                        (xa_list_len(al_nth(2, D1)) =:= 1) andalso
                                                                                                                        (al_nth(1, D2) =:= "pair") andalso
                                                                                                                        (xa_list_len(al_nth(2, D2)) =:= 2) andalso
                                                                                                                        (xa_gtyp_deref(al_nth(1, al_nth(2, D2)), Subst) =:= "nil")) of
                                                                                                                        true -> xa_gtyp_join_eval(
                                                                                                                            al_car(al_nth(2, D1)),
                                                                                                                            al_car(al_nth(2, D2)),
                                                                                                                            al_cons([0, "list", nil, nil, nil], Kstk),
                                                                                                                            Dyn,
                                                                                                                            N1,
                                                                                                                            StrictP
                                                                                                                        );
                                                                                                                        false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                                                                                            (is_list(D2) andalso D2 =/= []) andalso
                                                                                                                            (al_car(D1) =:= "g") andalso
                                                                                                                            (al_car(D2) =:= "g") andalso
                                                                                                                            (al_nth(1, D1) =:= "pair") andalso
                                                                                                                            (xa_list_len(al_nth(2, D1)) =:= 2) andalso
                                                                                                                            (xa_gtyp_deref(al_nth(1, al_nth(2, D1)), Subst) =:= "nil") andalso
                                                                                                                            (al_nth(1, D2) =:= "list") andalso
                                                                                                                            (xa_list_len(al_nth(2, D2)) =:= 1)) of
                                                                                                                            true -> xa_gtyp_join_eval(
                                                                                                                                al_car(al_nth(2, D1)),
                                                                                                                                al_car(al_nth(2, D2)),
                                                                                                                                al_cons([0, "list", nil, nil, nil], Kstk),
                                                                                                                                Dyn,
                                                                                                                                N1,
                                                                                                                                StrictP
                                                                                                                            );
                                                                                                                            false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                                                                                                (is_list(D2) andalso D2 =/= []) andalso
                                                                                                                                (al_car(D1) =:= "g") andalso
                                                                                                                                (al_car(D2) =:= "g") andalso
                                                                                                                                (al_nth(1, D1) =:= "list") andalso
                                                                                                                                (xa_list_len(al_nth(2, D1)) =:= 1) andalso
                                                                                                                                (al_nth(1, D2) =:= "pair") andalso
                                                                                                                                (xa_list_len(al_nth(2, D2)) =:= 2)) of
                                                                                                                                true -> xa_gtyp_join_eval(["g", "pair", [al_car(al_nth(2, D1)), D1]], D2, Kstk, Dyn, N1, StrictP);
                                                                                                                                false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                                                                                                    (is_list(D2) andalso D2 =/= []) andalso
                                                                                                                                    (al_car(D1) =:= "g") andalso
                                                                                                                                    (al_car(D2) =:= "g") andalso
                                                                                                                                    (al_nth(1, D1) =:= "pair") andalso
                                                                                                                                    (xa_list_len(al_nth(2, D1)) =:= 2) andalso
                                                                                                                                    (al_nth(1, D2) =:= "list") andalso
                                                                                                                                    (xa_list_len(al_nth(2, D2)) =:= 1)) of
                                                                                                                                    true -> xa_gtyp_join_eval(D1, ["g", "pair", [al_car(al_nth(2, D2)), D2]], Kstk, Dyn, N1, StrictP);
                                                                                                                                    false -> case al_truthy(xa_gtyp_join_fn_ok_p(D1, D2, Subst)) of
                                                                                                                                        true -> xa_gtyp_join_fn(D1, D2, Subst, Kstk, Dyn, N1, StrictP);
                                                                                                                                        false -> case (is_list(D2) andalso
                                                                                                                                            (is_list(D1) andalso D1 =/= []) andalso
                                                                                                                                            ((al_car(D1) =:= "g") orelse (al_car(D1) =:= "m")) andalso
                                                                                                                                            al_truthy(xa_gtyp_gradual_compat_p(D1, D2))) of
                                                                                                                                            true -> xa_gtyp_join_cont(
                                                                                                                                                case al_truthy(xa_gtyp_eff_erase_bad_p(D1, Subst)) of
                                                                                                                                                    true -> xa_gtyp_mk_or_in([D1, xa_gtyp_norm_base(D2)], Subst);
                                                                                                                                                    false -> case ((not (StrictP =:= nil orelse StrictP =:= [])) andalso
                                                                                                                                                        (xa_gtyp_inv_mode(al_nth(1, D1)) =:= strict) andalso
                                                                                                                                                        al_null(xa_gtyp_claim_bot_p([D1], Subst))) of
                                                                                                                                                        true -> D1;
                                                                                                                                                        false -> xa_gtyp_join_keep_neg(xa_gtyp_norm_base(D2), D1, D2, Subst)
                                                                                                                                                    end
                                                                                                                                                end,
                                                                                                                                                Kstk,
                                                                                                                                                Dyn,
                                                                                                                                                N1,
                                                                                                                                                StrictP
                                                                                                                                            );
                                                                                                                                            false -> case (is_list(D1) andalso
                                                                                                                                                (is_list(D2) andalso D2 =/= []) andalso
                                                                                                                                                ((al_car(D2) =:= "g") orelse (al_car(D2) =:= "m")) andalso
                                                                                                                                                al_truthy(xa_gtyp_gradual_compat_p(D2, D1))) of
                                                                                                                                                true -> xa_gtyp_join_cont(
                                                                                                                                                    case al_truthy(xa_gtyp_eff_erase_bad_p(D2, Subst)) of
                                                                                                                                                        true -> xa_gtyp_mk_or_in([xa_gtyp_norm_base(D1), D2], Subst);
                                                                                                                                                        false -> case ((not (StrictP =:= nil orelse StrictP =:= [])) andalso
                                                                                                                                                            (xa_gtyp_inv_mode(al_nth(1, D2)) =:= strict) andalso
                                                                                                                                                            al_null(xa_gtyp_claim_bot_p([D2], Subst))) of
                                                                                                                                                            true -> D2;
                                                                                                                                                            false -> xa_gtyp_join_keep_neg(xa_gtyp_norm_base(D1), D1, D2, Subst)
                                                                                                                                                        end
                                                                                                                                                    end,
                                                                                                                                                    Kstk,
                                                                                                                                                    Dyn,
                                                                                                                                                    N1,
                                                                                                                                                    StrictP
                                                                                                                                                );
                                                                                                                                                false -> case (is_list(D2) andalso
                                                                                                                                                    (is_list(D1) andalso D1 =/= []) andalso
                                                                                                                                                    (al_car(D1) =:= "h") andalso
                                                                                                                                                    al_truthy(xa_gtyp_het_compat_str_p(D1, D2))) of
                                                                                                                                                    true -> xa_gtyp_join_cont(xa_gtyp_join_het_keep(D1, xa_gtyp_norm_base(D2), Subst), Kstk, Dyn, N1, StrictP);
                                                                                                                                                    false -> case (is_list(D1) andalso
                                                                                                                                                        (is_list(D2) andalso D2 =/= []) andalso
                                                                                                                                                        (al_car(D2) =:= "h") andalso
                                                                                                                                                        al_truthy(xa_gtyp_het_compat_str_p(D2, D1))) of
                                                                                                                                                        true -> xa_gtyp_join_cont(xa_gtyp_join_het_keep(D2, xa_gtyp_norm_base(D1), Subst), Kstk, Dyn, N1, StrictP);
                                                                                                                                                        false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                                                                                                                            (is_list(D2) andalso D2 =/= []) andalso
                                                                                                                                                            (al_car(D1) =:= "h") andalso
                                                                                                                                                            ((al_car(D2) =:= "g") orelse (al_car(D2) =:= "m")) andalso
                                                                                                                                                            al_truthy(xa_gtyp_het_compat_g_p(D1, D2, al_car(Dyn)))) of
                                                                                                                                                            true -> xa_gtyp_join_cont(xa_gtyp_join_het_keep(D1, D2, Subst), Kstk, Dyn, N1, StrictP);
                                                                                                                                                            false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                                                                                                                                (is_list(D2) andalso D2 =/= []) andalso
                                                                                                                                                                (al_car(D2) =:= "h") andalso
                                                                                                                                                                ((al_car(D1) =:= "g") orelse (al_car(D1) =:= "m")) andalso
                                                                                                                                                                al_truthy(xa_gtyp_het_compat_g_p(D2, D1, al_car(Dyn)))) of
                                                                                                                                                                true -> xa_gtyp_join_cont(xa_gtyp_join_het_keep(D2, D1, Subst), Kstk, Dyn, N1, StrictP);
                                                                                                                                                                false -> case ((is_list(D1) andalso D1 =/= []) andalso
                                                                                                                                                                    (is_list(D2) andalso D2 =/= []) andalso
                                                                                                                                                                    (al_car(D1) =:= "h") andalso
                                                                                                                                                                    (al_car(D2) =:= "h") andalso
                                                                                                                                                                    (al_nth(1, D1) =:= "list") andalso
                                                                                                                                                                    (al_nth(1, D2) =:= "list")) of
                                                                                                                                                                    true -> xa_gtyp_join_cont(xa_gtyp_het_list_join(D1, D2, Subst), Kstk, Dyn, N1, StrictP);
                                                                                                                                                                    false -> case (al_truthy(xa_gtyp_het_vec_slots_p(D1)) andalso
                                                                                                                                                                        al_truthy(xa_gtyp_het_vec_slots_p(D2)) andalso
                                                                                                                                                                        (xa_list_len(al_nth(2, D1)) =:= xa_list_len(al_nth(2, D2)))) of
                                                                                                                                                                        true -> L1 = al_nth(2, D1),
                                                                                                                                                                        L2 = al_nth(2, D2),
                                                                                                                                                                        xa_gtyp_join_eval(
                                                                                                                                                                            al_car(L1),
                                                                                                                                                                            al_car(L2),
                                                                                                                                                                            al_cons([6, nil, al_cdr(L1), al_cdr(L2)], Kstk),
                                                                                                                                                                            Dyn,
                                                                                                                                                                            N1,
                                                                                                                                                                            StrictP
                                                                                                                                                                        );
                                                                                                                                                                        false -> Jr_1 = xa_gtyp_join_eval_fallback(D1, D2, Subst, Dyn, StrictP),
                                                                                                                                                                        xa_gtyp_join_cont(
                                                                                                                                                                            xa_gtyp_join_keep_neg(al_car(Jr_1), D1, D2, Subst),
                                                                                                                                                                            Kstk,
                                                                                                                                                                            al_cdr(Jr_1),
                                                                                                                                                                            N1,
                                                                                                                                                                            StrictP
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

%% Join arm for two bare type names: numeric lattice, pair/list -> list, vec/struct -> vec, else nil.
% local
xa_gtyp_join_strs(D1, D2) ->
    S1 = xa_gtyp_norm_base(D1),
    S2 = xa_gtyp_norm_base(D2),
    case (S1 =:= S2) of
        true -> S1;
        false -> case (not al_null(xa_gtyp_num_join_base(S1, S2))) of
            true -> xa_gtyp_num_join_base(S1, S2);
            false -> case (((S1 =:= "pair") andalso (S2 =:= "list")) orelse ((S2 =:= "pair") andalso (S1 =:= "list"))) of
                true -> "list";
                false -> case (((S1 =:= "vec") andalso
                        al_truthy(xa_typ_is_struct_p(S2)) andalso
                        al_null(xa_trdyn_cty_name(S2))) orelse
                    ((S2 =:= "vec") andalso
                        al_truthy(xa_typ_is_struct_p(S1)) andalso
                        al_null(xa_trdyn_cty_name(S1)))) of
                    true -> "vec";
                    false -> nil
                end
            end
        end
    end.

%% Join arm for two `(tp ...)` type parameters: identical name keeps matching refined kind, otherwise closes
%% to a union under `--strict-types` or bottoms to `nil` in gradual mode.
% local
xa_gtyp_join_tp_tp(D1, D2, Subst) ->
    case (not (al_nth(1, D1) =:= al_nth(1, D2))) of
        true -> case al_truthy(xa_gtyp_subst_strict_p(Subst)) of
            true -> xa_gtyp_mk_or_in([xa_gtyp_strip_vec_tp(D1), xa_gtyp_strip_vec_tp(D2)], Subst);
            false -> nil
        end;
        false -> case ((not al_null(xa_gtyp_tp_ref_kind(D1))) andalso
            (xa_gtyp_tp_ref_kind(D1) =:= xa_gtyp_tp_ref_kind(D2))) of
            true -> D1;
            false -> ["tp", al_nth(1, D1)]
        end
    end.

%% Fallback join arm: try to unify each side into the other and keep the winner's bottom slots filled, or a closed
%% union under `--strict-types` when a typed pid or rigid type parameter would otherwise erase to `any`.
% local
xa_gtyp_join_eval_fallback(D1, D2, Subst, Dyn, StrictP) ->
    case al_truthy(xa_gtyp_ja_wash_p(D1, D2, Subst)) of
        true -> al_cons(nil, Dyn);
        false ->
            Ur = xa_gtyp_unify_one(D1, D2, Dyn),
            case al_truthy(al_car(Ur)) of
                true -> al_cons(xa_gtyp_bot_keep(D1, D2, al_car(al_cdr(Ur))), al_cdr(Ur));
                false ->
                    Ur2 = xa_gtyp_unify_one(D2, D1, Dyn),
                    case al_truthy(al_car(Ur2)) of
                        true -> al_cons(xa_gtyp_bot_keep(D2, D1, al_car(al_cdr(Ur2))), al_cdr(Ur2));
                        false ->
                            al_cons(case ((al_truthy(StrictP) andalso
        (al_truthy(xa_gtyp_type_has_typed_pid_p(D1, Subst)) orelse
            al_truthy(xa_gtyp_type_has_typed_pid_p(D2, Subst)))) orelse
    al_truthy(xa_gtyp_strict_nt_split_p(D1, D2, Subst)) orelse
    (al_truthy(xa_gtyp_subst_strict_p(Subst)) andalso
        (al_truthy(xa_gtyp_tp_closed_join_p(D1)) orelse
            al_truthy(xa_gtyp_tp_closed_join_p(D2)) orelse
            (al_truthy(xa_gtyp_type_has_tp_p(D1, Subst)) andalso
                al_truthy(xa_gtyp_type_has_bare_pid_p(D2, Subst))) orelse
            (al_truthy(xa_gtyp_type_has_tp_p(D2, Subst)) andalso
                al_truthy(xa_gtyp_type_has_bare_pid_p(D1, Subst)))))) of
    true -> xa_gtyp_mk_or_in([xa_gtyp_strip_vec_tp(D1), xa_gtyp_strip_vec_tp(D2)], Subst);
    false -> nil
end, Dyn)
                    end
            end
    end.

%% Branch join `r` of a heterogeneous type `h` with a bare or `any`-element container, kept when `h` owes a negative
%% effect obligation that `r` no longer does: a list joins as an element-less list owing both sides' obligations, any
%% other container as the closed union of both sides, so the obligation survives the join.
xa_gtyp_join_het_keep(H, R, Subst) ->
    case (al_null(xa_gtyp_eff_claim_neg_p(H, Subst)) orelse al_truthy(xa_gtyp_eff_claim_neg_p(R, Subst))) of
        true -> R;
        false -> case (al_nth(1, H) =:= "list") of
            true -> xa_gtyp_mk_h("list", nil, xa_gtyp_het_own_obl(H, Subst));
            false -> xa_gtyp_mk_or_in([H, R], Subst)
        end
    end.

%% Continuation step of `xa-gtyp-join-eval` rebuilding joined `"g"`, `"m"`, `"fn"`, `"values"`, heterogeneous vector and
%% `"?"` type terms while threading node count `n`.
xa_gtyp_join_cont(Val, Kstk, Dyn, N, StrictP) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Val, Dyn);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case ((Kind =:= 0) orelse (Kind =:= 5)) of
                true -> Ndone = al_cons(Val, al_nth(2, Fr)),
                R1 = al_nth(3, Fr),
                R2 = al_nth(4, Fr),
                case (R1 =:= nil orelse R1 =:= []) of
                    true ->
                        xa_gtyp_join_cont(
                            [
                                case (Kind =:= 5) of
                                    true -> "m";
                                    false -> "g"
                                end,
                                al_nth(1, Fr),
                                lists:reverse(Ndone)
                            ],
                            Rem,
                            Dyn,
                            N,
                            StrictP
                        );
                    false ->
                        xa_gtyp_join_eval(
                            al_car(R1),
                            al_car(R2),
                            al_cons([Kind, al_nth(1, Fr), Ndone, al_cdr(R1), al_cdr(R2)], Rem),
                            Dyn,
                            N,
                            StrictP
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                    R1_1 = al_nth(2, Fr),
                    R2_1 = al_nth(3, Fr),
                    case (R1_1 =:= nil orelse R1_1 =:= []) of
                        true ->
                            xa_gtyp_join_eval(
                                al_nth(4, Fr),
                                al_nth(5, Fr),
                                al_cons([2, lists:reverse(Ndone_1), al_nth(6, Fr)], Rem),
                                Dyn,
                                N,
                                StrictP
                            );
                        false ->
                            xa_gtyp_join_eval(
                                al_car(R1_1),
                                al_car(R2_1),
                                al_cons([1, Ndone_1, al_cdr(R1_1), al_cdr(R2_1), al_nth(4, Fr), al_nth(5, Fr), al_nth(6, Fr)], Rem),
                                Dyn,
                                N,
                                StrictP
                            )
                    end;
                    false -> case (Kind =:= 2) of
                        true -> xa_gtyp_join_cont(xa_gtyp_mk_fn(al_nth(1, Fr), Val, al_nth(2, Fr)), Rem, Dyn, N, StrictP);
                        false -> case (Kind =:= 3) of
                            true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                            R1_2 = al_nth(2, Fr),
                            R2_2 = al_nth(3, Fr),
                            Expl = al_nth(4, Fr),
                            case (R1_2 =:= nil orelse R1_2 =:= []) of
                                true ->
                                    xa_gtyp_join_cont(
                                        case al_truthy(Expl) of
                                            true -> ["values", lists:reverse(Ndone_2), true];
                                            false -> ["values", lists:reverse(Ndone_2)]
                                        end,
                                        Rem,
                                        Dyn,
                                        N,
                                        StrictP
                                    );
                                false ->
                                    xa_gtyp_join_eval(
                                        al_car(R1_2),
                                        al_car(R2_2),
                                        al_cons([3, Ndone_2, al_cdr(R1_2), al_cdr(R2_2), Expl], Rem),
                                        Dyn,
                                        N,
                                        StrictP
                                    )
                            end;
                            false -> case (Kind =:= 6) of
                                true -> Ndone_3 = al_cons(Val, al_nth(1, Fr)),
                                R1_3 = al_nth(2, Fr),
                                R2_3 = al_nth(3, Fr),
                                case (R1_3 =:= nil orelse R1_3 =:= []) of
                                    true -> xa_gtyp_join_cont(["h", "vec", lists:reverse(Ndone_3)], Rem, Dyn, N, StrictP);
                                    false ->
                                        xa_gtyp_join_eval(
                                            al_car(R1_3),
                                            al_car(R2_3),
                                            al_cons([6, Ndone_3, al_cdr(R1_3), al_cdr(R2_3)], Rem),
                                            Dyn,
                                            N,
                                            StrictP
                                        )
                                end;
                                false -> xa_gtyp_join_cont(xa_gtyp_mk_opt_k(Val, al_nth(1, Fr)), Rem, Dyn, N, StrictP)
                            end
                        end
                    end
                end
            end
    end.

%% Joins two branch types during generic inference: ignores `"__err__"`, unifies UVs, and widens gradual mismatches,
%% except that a side owing a negative effect obligation keeps it (`xa-gtyp-join-top-keep-neg`).
xa_gtyp_join2(T1, T2, Dyn) ->
    xa_gtyp_join_top_keep_neg(T1, T2, xa_gtyp_join_eval(T1, T2, nil, Dyn, 0, nil)).

%% Joins two branch types with explicit strictness flag `strict-p` (`t` promotes `"nil"` + `T` to `(? T)`), keeping a
%% negative effect obligation as `xa-gtyp-join2` does.
xa_gtyp_join2_strict(T1, T2, Dyn, StrictP) ->
    xa_gtyp_join_top_keep_neg(T1, T2, xa_gtyp_join_eval(T1, T2, nil, Dyn, 0, StrictP)).

%% Rebinds a local and replaces its variant/alias facts while advancing the binding version; a fresh (non-shadowing)
%% name skips the metadata updates, but a shadowing rebind always advances the version so stale aliases stay dead.
xa_gtyp_env_rebind(Vn, Tp, Alias, Env) ->
    Tm0 = al_car(Env),
    Shd = case (not (Tm0 =:= nil orelse Tm0 =:= [])) of true -> xa_sb_has_p(Vn, Tm0); false -> nil end,
    Tm = xa_avl_put(Vn, Tp, Tm0),
    Vt0 = al_cdr(Env),
    Vempty = ((Vt0 =:= nil orelse Vt0 =:= []) orelse (al_len(Vt0) =:= 0)),
    case (not al_truthy(Shd)) of
        true -> al_cons(Tm, case (not (Alias =:= nil orelse Alias =:= [])) of
    true -> xa_avl_put((" ?al:" ++ Vn), Alias, Vt0);
    false -> case (Vt0 =:= nil orelse Vt0 =:= []) of
        true -> #{};
        false -> Vt0
    end
end);
        false -> case al_truthy(Vempty) of
            true -> al_cons(Tm, al_put(case (Alias =:= nil orelse Alias =:= []) of
    true -> #{};
    false -> xa_avl_put((" ?al:" ++ Vn), Alias, #{})
end, (" ?ver:" ++ Vn), 1));
            false -> Vkey = (" ?ver:" ++ Vn),
            Ver = xa_sb_get_val(Vkey, Vt0),
            Nver = case (al_truthy(Ver) orelse al_truthy(xa_sb_has_p(Vkey, Vt0))) of
                true -> (Ver + 1);
                false -> 1
            end,
            Vt1 = case al_truthy(xa_sb_has_p(Vn, Vt0)) of
                true -> al_put(Vt0, Vn, nil);
                false -> Vt0
            end,
            Akey = (" ?al:" ++ Vn),
            Vt2 = case ((not (Alias =:= nil orelse Alias =:= [])) orelse al_truthy(xa_sb_has_p(Akey, Vt1))) of
                true -> al_put(Vt1, Akey, Alias);
                false -> Vt1
            end,
            Lkey = (" ?le:" ++ Vn),
            Vt3 = case al_truthy(xa_sb_has_p(Lkey, Vt2)) of
                true -> al_put(Vt2, Lkey, nil);
                false -> Vt2
            end,
            al_cons(Tm, al_put(Vt3, Vkey, Nver))
        end
    end.

%% Updates a variable's generic type and invalidates variant facts or aliases from its old binding.
xa_gtyp_env_put(Vn, Tp, Env) ->
    xa_gtyp_env_rebind(Vn, Tp, nil, Env).

%% Binds `vn` to `tp` and records a version-checked immutable alias to `rhs` when `rhs` is an unmutated local symbol.
xa_gtyp_env_put_alias(Vn, Tp, Rhs, Evalenv, Mset, Cenv) ->
    Alias = case (is_atom(Rhs) andalso
        (not (Rhs =:= nil orelse Rhs =:= [])) andalso
        al_null(xa_sb_has_p(Vn, Mset))) of
        true ->
            Rnm = al_str(Rhs),
            case ((not (Rnm =:= Vn)) andalso
                al_null(xa_sb_has_p(Rnm, Mset)) andalso
                al_truthy(xa_sb_has_p(Rnm, al_car(Evalenv)))) of
                true ->
                    Vt = al_cdr(Evalenv),
                    case ((Vt =:= nil orelse Vt =:= []) orelse (al_len(Vt) =:= 0)) of
                        true -> al_cons(Rnm, 0);
                        false ->
                            Evh = xa_sb_get((" ?ver:" ++ Rnm), Vt),
                            al_cons(Rnm, case (Evh =:= nil orelse Evh =:= []) of
    true -> 0;
    false -> al_cdr(Evh)
end)
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xa_gtyp_env_rebind(Vn, Tp, Alias, Cenv).

%% Propagates an ADT variant refinement along version-checked immutable `let` aliases (e.g., `match` scrutinee temps).
xa_gtyp_refine_alias_chain(Cur, Rt, Vfields, Env1, Vt1, Steps) ->
    Env2 = case (Rt =:= nil orelse Rt =:= []) of
        true -> Env1;
        false -> xa_avl_put(Cur, Rt, Env1)
    end,
    Vt2 = xa_avl_put(Cur, Vfields, Vt1),
    Ahit = case (Steps =< 0) of
        true -> nil;
        false -> xa_avl_get((" ?al:" ++ Cur), Vt2)
    end,
    case ((Ahit =:= nil orelse Ahit =:= []) orelse al_null(al_cdr(Ahit))) of
        true -> al_cons(Env2, Vt2);
        false ->
            Tgt = al_car(al_cdr(Ahit)),
            Ever = al_cdr(al_cdr(Ahit)),
            Vh = xa_avl_get((" ?ver:" ++ Tgt), Vt2),
            Aver = case (Vh =:= nil orelse Vh =:= []) of
                true -> 0;
                false -> al_cdr(Vh)
            end,
            case (Aver =:= Ever) of
                true -> xa_gtyp_refine_alias_chain(Tgt, Rt, Vfields, Env2, Vt2, (Steps - 1));
                false -> al_cons(Env2, Vt2)
            end
    end.

%% In-place `!map` fast builder for initial function parameter environments when `env` starts empty.
% local
% !unique: Tm: !map, -> !map
% -spec xa_gtyp_env_bind_params_u(any(), any(), map()) -> map().
xa_gtyp_env_bind_params_u(Params, Ptypes, Tm) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Tm;
        false ->
            xa_gtyp_env_bind_params_u(
                al_cdr(Params),
                case (Ptypes =:= nil orelse Ptypes =:= []) of
                    true -> nil;
                    false -> al_cdr(Ptypes)
                end,
                al_put(Tm, al_str(al_car(Params)), case (Ptypes =:= nil orelse Ptypes =:= []) of
                    true -> nil;
                    false -> al_car(Ptypes)
                end)
            )
    end.

%% Binds formal parameters to their instantiated generic types in the local generic type environment.
xa_gtyp_env_bind_params(Params, Ptypes, Env) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Env;
        false -> case (al_null(al_car(Env)) andalso al_null(al_cdr(Env))) of
            true -> al_cons(xa_gtyp_env_bind_params_u(Params, Ptypes, #{}), #{});
            false -> Tp = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> nil;
                false -> al_car(Ptypes)
            end,
            Rp = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> nil;
                false -> al_cdr(Ptypes)
            end,
            xa_gtyp_env_bind_params(al_cdr(Params), Rp, xa_gtyp_env_put(al_str(al_car(Params)), Tp, Env))
        end
    end.

%% Tests whether union member `m` is an instance of the ADT `dstr` (`"struct:<name>"`) a variant tag belongs to.
xa_gtyp_adt_of_tag_p(M, Dstr) ->
    ((is_list(M) andalso (M =:= Dstr)) orelse
        ((is_list(M) andalso M =/= []) andalso
            (al_car(M) =:= "g") andalso
            (("struct:" ++ al_nth(1, M)) =:= Dstr))).

%% Tests whether a closed-union member other than the matched ADT can never pass that ADT's `match` discriminant
%% test (a vector holding the variant's tag fixnum in slot 0): non-vectors fail `vecp`, a struct keeps a header symbol
%% in slot 0, and another ADT's variants carry other tags. A plain vector or tuple may hold that fixnum and a `pvec` is
%% opaque to the test's flat-vector reads (rejected on it), so they (or a member of unknown kind) block narrowing.
xa_gtyp_adt_tag_other_safe_p(M) ->
    K = xa_gtyp_member_kind(M),
    ((not (K =:= nil orelse K =:= [])) andalso
        (not al_truthy(xa_str_in(K, "vec", "tuple", "pvec")))).

%% Scans a closed union's members for the single instance of ADT `dstr`, returning it when every other member
%% is safe per `xa-gtyp-adt-tag-other-safe-p`, else nil. A newtype member is judged by its erased base, so one over
%% `dstr` itself (which passes the discriminant test) keeps the union whole.
xa_gtyp_adt_tag_member_loop(Ms, Dstr, Subst, Hit, St0) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Hit;
        false ->
            M = xa_gtyp_deref(al_car(Ms), Subst),
            Nt = xa_mty_nt_member_p(M, St0),
            Rm = case al_truthy(Nt) of
                true -> xa_mty_nt_rt_member(M, St0);
                false -> M
            end,
            case (al_truthy(Nt) andalso al_truthy(xa_gtyp_adt_of_tag_p(Rm, Dstr))) of
                true -> nil;
                false -> case al_truthy(xa_gtyp_adt_of_tag_p(M, Dstr)) of
                    true -> case (Hit =:= nil orelse Hit =:= []) of
                        true -> xa_gtyp_adt_tag_member_loop(al_cdr(Ms), Dstr, Subst, M, St0);
                        false -> nil
                    end;
                    false -> case al_truthy(case al_truthy(Nt) of
                        true -> xa_gtyp_adt_tag_other_safe_p(xa_mty_nt_base_str(Rm));
                        false -> xa_gtyp_adt_tag_other_safe_p(M)
                    end) of
                        true -> xa_gtyp_adt_tag_member_loop(al_cdr(Ms), Dstr, Subst, Hit, St0);
                        false -> nil
                    end
                end
            end
    end.

%% Member of a closed-union or nullable scrutinee type `vt` that a passed discriminant test for variant tag
%% `tagk` proves the value has (`(? (Opt i64))` or `(or (Opt i64) str)` -> `(Opt i64)`), or nil when `vt`
%% is neither or the tag cannot single one member out soundly.
xa_gtyp_adt_tag_member(Vt, Tagk, St0, Subst) ->
    Dstr = xa_sb_get_val(("datatag:" ++ al_str(Tagk)), St0),
    Isopt = ((is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= "?")),
    Inner = case al_truthy(Isopt) of
        true -> xa_gtyp_deref(al_nth(1, Vt), Subst);
        false -> Vt
    end,
    case (not is_list(Dstr)) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_or_p(Inner)) of
            true -> xa_gtyp_adt_tag_member_loop(al_nth(1, Inner), Dstr, Subst, nil, St0);
            false -> case (al_truthy(Isopt) andalso al_truthy(xa_gtyp_adt_of_tag_p(Inner, Dstr))) of
                true -> Inner;
                false -> nil
            end
        end
    end.

%% Refines a generic or concrete ADT variable's per-field types in `env` for discriminant `tagk` via `__xa_data_meta`.
%% A nullable or closed-union variable is first narrowed to the ADT member the passed tag test proves.
xa_gtyp_refine_adt_var(Vnm, Tagk, Env0, State, Dyn) ->
    Vhit = xa_avl_get(Vnm, al_car(Env0)),
    case (Vhit =:= nil orelse Vhit =:= []) of
        true -> Env0;
        false ->
            Vt0 = xa_gtyp_deref(al_cdr(Vhit), al_car(Dyn)),
            Um = xa_gtyp_adt_tag_member(Vt0, Tagk, al_at(State, 3), al_car(Dyn)),
            Vt = case (Um =:= nil orelse Um =:= []) of
                true -> Vt0;
                false -> Um
            end,
            Env = case (Um =:= nil orelse Um =:= []) of
                true -> Env0;
                false -> xa_gtyp_env_put(Vnm, Um, Env0)
            end,
            case (((is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= "g")) orelse
                (is_list(Vt) andalso al_truthy(xa_typ_is_struct_p(Vt)))) of
                true ->
                    Isgen = ((is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= "g")),
                    Tname = case al_truthy(Isgen) of
                        true -> al_nth(1, Vt);
                        false -> al_sub(Vt, 7, al_len(Vt))
                    end,
                    Targs = case al_truthy(Isgen) of
                        true -> al_nth(2, Vt);
                        false -> nil
                    end,
                    St0 = al_at(State, 3),
                    Dthit = xa_sb_get_val(("datatag:" ++ al_str(Tagk)), St0),
                    case ((not (Dthit =:= nil orelse Dthit =:= [])) andalso (Dthit =:= ("struct:" ++ Tname))) of
                        true ->
                            Dhit = xa_sb_get_val(("data:" ++ Tname), St0),
                            Tm = xa_sb_get_val((" ?typmeta:" ++ Tname), St0),
                            case ((not (Dhit =:= nil orelse Dhit =:= [])) andalso (not (Tm =:= nil orelse Tm =:= []))) of
                                true ->
                                    Base = al_car(Dhit),
                                    Idx = (Tagk - Base),
                                    Tparams = al_nth(1, Tm),
                                    Rawvars = al_nth(2, Tm),
                                    case ((Idx >= 0) andalso (Idx < xa_list_len(Rawvars))) of
                                        true ->
                                            Rawfields = al_cdr(al_nth(Idx, Rawvars)),
                                            Tmap = case al_truthy(Isgen) of
                                                true -> xa_gtyp_bind_tmap(Tparams, Targs, nil);
                                                false -> nil
                                            end,
                                            Vfields = xa_gtyp_raw_list(Rawfields, Tmap, St0, nil),
                                            Rt = case al_truthy(Isgen) of
                                                true ->
                                                    Vtmap = xa_gtyp_variant_tmap(Tparams, Rawfields, Tmap),
                                                    Ntargs = xa_gtyp_uvs_from_tmap(Tparams, Vtmap, nil),
                                                    ["g", Tname, Ntargs];
                                                false -> nil
                                            end,
                                            xa_gtyp_refine_alias_chain(Vnm, Rt, Vfields, al_car(Env), al_cdr(Env), 16);
                                        false -> Env
                                    end;
                                false -> Env
                            end;
                        false -> Env
                    end;
                false -> Env
            end
    end.

%% Verifies a builtin operator symbol in a refinement guard is unshadowed (either a `__xa_b_` alias or absent
%% from lexical `env` and module `funs`).
xa_gtyp_unshadowed_bi_p(RawHn, Env, State) ->
    case xa_bi_alias_p(RawHn) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (al_null(xa_avl_get(RawHn, al_car(Env))) andalso al_null(xa_sb_get(RawHn, al_at(State, 1))))
    end.

%% Extracts `(var-name . tag-int)` from an unshadowed ADT discriminant equality test `(eq|fx=|= (vec-ref v 0) k)`.
xa_gtyp_tag_eq_pair(Condexpr, Env, State) ->
    case ((is_list(Condexpr) andalso Condexpr =/= []) andalso
        is_atom(al_car(Condexpr)) andalso
        (xa_list_len(al_cdr(Condexpr)) =:= 2)) of
        true ->
            Rhn = al_str(al_car(Condexpr)),
            Hn = xa_bi_name(Rhn),
            case (((Hn =:= "eq") orelse (Hn =:= "fx=") orelse (Hn =:= "=")) andalso
                al_truthy(xa_gtyp_unshadowed_bi_p(Rhn, Env, State))) of
                true ->
                    A = al_nth(1, Condexpr),
                    B = al_nth(2, Condexpr),
                    case ((is_list(A) andalso A =/= []) andalso
                        is_atom(al_car(A)) andalso
                        (xa_bi_name(al_str(al_car(A))) =:= "vec-ref") andalso
                        al_truthy(xa_gtyp_unshadowed_bi_p(al_str(al_car(A)), Env, State)) andalso
                        (xa_list_len(al_cdr(A)) =:= 2) andalso
                        is_atom(al_nth(1, A)) andalso
                        (al_nth(2, A) =:= 0) andalso
                        is_number(B)) of
                        true -> al_cons(al_str(al_nth(1, A)), B);
                        false -> case ((is_list(B) andalso B =/= []) andalso
                            is_atom(al_car(B)) andalso
                            (xa_bi_name(al_str(al_car(B))) =:= "vec-ref") andalso
                            al_truthy(xa_gtyp_unshadowed_bi_p(al_str(al_car(B)), Env, State)) andalso
                            (xa_list_len(al_cdr(B)) =:= 2) andalso
                            is_atom(al_nth(1, B)) andalso
                            (al_nth(2, B) =:= 0) andalso
                            is_number(A)) of
                            true -> al_cons(al_str(al_nth(1, B)), A);
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether a type is a function type with at least one parameter (never a valid `xa-try` thunk).
xa_gtyp_fn_arity_pos_p(Tp, Dyn) ->
    D = xa_gtyp_deref(Tp, al_car(Dyn)),
    ((is_list(D) andalso D =/= []) andalso
        (al_car(D) =:= "fn") andalso
        al_pairp(al_cdr(D)) andalso
        al_pairp(al_nth(1, D))).

%% A call head still names the builtin (no local binding or module function shadows it), so a type test through it
%% may narrow its argument.
xa_gtyp_builtin_head_p(Hs, Env, State) ->
    (al_null(xa_sb_has_p(Hs, al_car(Env))) andalso al_null(xa_sb_has_p(Hs, al_at(State, 1)))).

%% Maps a canonical union member type to the runtime kind name predicate narrowing reasons about (a record is a
%% `map`), or `nil` when the member's runtime kind is not statically known (rigid type parameters, unification variables).
xa_gtyp_member_kind(M) ->
    case (M =:= "__unk__") of
        true -> nil;
        false -> case is_list(M) of
            true -> case al_truthy(xa_typ_is_struct_p(M)) of
                true -> "struct";
                false -> case al_truthy(xa_sym_lit_p(M)) of
                    true -> "sym";
                    false -> case (M =:= "i64b") of
                        true -> "int";
                        false -> M
                    end
                end
            end;
            false -> case al_null((is_list(M) andalso M =/= [])) of
                true -> nil;
                false -> case (al_car(M) =:= "fn") of
                    true -> "fn";
                    false -> case (al_car(M) =:= "vn") of
                        true -> al_nth(1, M);
                        false -> case al_truthy(xa_gtrec_term_p(M)) of
                            true -> "map";
                            false -> case ((al_car(M) =:= "g") orelse (al_car(M) =:= "m") orelse (al_car(M) =:= "h")) of
                                true -> C = al_nth(1, M),
                                case al_truthy(xa_str_in(C, "list", "vec", "pvec", "map", "pair", "future", "pid", "tuple")) of
                                    true -> C;
                                    false -> "struct"
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% `xa-gtyp-member-kind` as the runtime tests see a member: a newtype member (`xa-mty-nt-member-p`) has the kind of
%% its erased base (resolved through `st0`, a record base a `map` and a tuple a `tuple` by `xa-mty-nt-base-str`; `nil`
%% when the base is not known), since every test of the base passes the newtype's values as it passes the base's own.
xa_gtyp_member_kind_st(M, St0) ->
    case al_truthy(xa_mty_nt_member_p(M, St0)) of
        true ->
            S = xa_mty_nt_base_str(xa_mty_nt_rt_member(M, St0)),
            case (S =:= nil orelse S =:= []) of
                true -> nil;
                false -> xa_gtyp_member_kind(S)
            end;
        false -> xa_gtyp_member_kind(M)
    end.

%% Tests whether 1-arg builtin predicate `bn` is GUARANTEED true for every value of runtime kind `k`; the
%% conservative gaps (`numberp` vs `f64`, `fixnump` vs a 61..64-bit `allowbig` `i64`, `symbolp` vs `bool`, `pairp`
%% vs a `list`/`pair` that may be the empty list, `vecp` vs `pvec`, `__xa_plain_vec_p` vs raw `f64`/`i64` structs)
%% are what keeps false-branch union narrowing sound.
xa_gtyp_pred_kind_must_p(Bn, K) ->
    case (K =:= nil orelse K =:= []) of
        true -> nil;
        false -> case (Bn =:= "stringp") of
            true -> (K =:= "str");
            false -> case (Bn =:= "f64p") of
                true -> (K =:= "f64");
                false -> case (Bn =:= "numberp") of
                    true -> ((K =:= "i64") orelse (K =:= "int"));
                    false -> case (Bn =:= "integerp") of
                        true -> ((K =:= "i64") orelse (K =:= "int"));
                        false -> case (Bn =:= "symbolp") of
                            true -> (K =:= "sym");
                            false -> case (Bn =:= "slicep") of
                                true -> (K =:= "slice");
                                false -> case (Bn =:= "strbufp") of
                                    true -> (K =:= "strbuf");
                                    false -> case (Bn =:= "ext-bytes-p") of
                                        true -> (K =:= "ext-bytes");
                                        false -> case (Bn =:= "mut-bytes-p") of
                                            true -> (K =:= "mut-bytes");
                                            false -> case (Bn =:= "pidp") of
                                                true -> (K =:= "pid");
                                                false -> case (Bn =:= "pairp") of
                                                    true -> nil;
                                                    false -> case (Bn =:= "mapp") of
                                                        true -> (K =:= "map");
                                                        false -> case (Bn =:= "pvecp") of
                                                            true -> (K =:= "pvec");
                                                            false -> case (Bn =:= "functionp") of
                                                                true -> (K =:= "fn");
                                                                false -> case (Bn =:= "futurep") of
                                                                    true -> (K =:= "future");
                                                                    false -> case (Bn =:= "vecp") of
                                                                        true -> xa_str_in(K, "vec", "tuple", "struct");
                                                                        false -> case (Bn =:= "__xa_plain_vec_p") of
                                                                            true -> xa_str_in(K, "vec", "tuple");
                                                                            false -> case al_truthy(xa_str_in(Bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp")) of
                                                                                true -> (K =:= al_sub(Bn, 0, (al_len(Bn) - 1)));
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
    end.

%% Tests whether 1-arg builtin predicate `bn` CAN hold for some value of runtime kind `k` (unknown kinds always can).
xa_gtyp_pred_kind_may_p(Bn, K) ->
    case (K =:= nil orelse K =:= []) of
        true -> true;
        false -> case (Bn =:= "numberp") of
            true -> xa_str_in(K, "i64", "int", "num", "f64");
            false -> case (Bn =:= "integerp") of
                true -> xa_str_in(K, "i64", "int", "num");
                false -> case (Bn =:= "fixnump") of
                    true -> xa_str_in(K, "i64", "int", "num");
                    false -> case (Bn =:= "f64p") of
                        true -> ((K =:= "f64") orelse (K =:= "num"));
                        false -> case (Bn =:= "symbolp") of
                            true -> ((K =:= "sym") orelse (K =:= "bool"));
                            false -> case (Bn =:= "pairp") of
                                true -> ((K =:= "pair") orelse (K =:= "list"));
                                false -> case ((Bn =:= "vecp") orelse (Bn =:= "__xa_plain_vec_p")) of
                                    true -> xa_str_in(K, "vec", "tuple", "struct", "pvec");
                                    false -> xa_gtyp_pred_kind_must_p(Bn, K)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Keeps every union member whose runtime kind (`xa-gtyp-member-kind-st`) can satisfy `bn` (the true-branch partition).
xa_gtyp_or_filter_may(Bn, Ms, St0, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_or_filter_may(
                Bn,
                al_cdr(Ms),
                St0,
                case al_truthy(xa_gtyp_pred_kind_may_p(Bn, xa_gtyp_member_kind_st(al_car(Ms), St0))) of
                    true -> al_cons(xa_gtyp_or_refine_mem(Bn, al_car(Ms), true), Acc);
                    false -> Acc
                end
            )
    end.

%% Keeps every union member for which `bn` is not guaranteed true (the sound false-branch partition), refining a kept
%% `num` member to the half a failed numeric predicate leaves.
xa_gtyp_or_filter_keep(Bn, Ms, St0, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_or_filter_keep(
                Bn,
                al_cdr(Ms),
                St0,
                case al_truthy(xa_gtyp_pred_kind_must_p(Bn, xa_gtyp_member_kind_st(al_car(Ms), St0))) of
                    true -> Acc;
                    false -> al_cons(xa_gtyp_or_refine_mem(Bn, al_car(Ms), nil), Acc)
                end
            )
    end.

%% Narrows a closed-union local through a 1-arg builtin predicate, returning `(t . narrowed)` or `nil` when
%% the branch learns nothing; `isopt` re-adds `"nil"` on the false branch because no such predicate holds for `nil`.
xa_gtyp_narrow_or_pred(Bn, Ms, Isopt, Truth, St0) ->
    case al_truthy(Truth) of
        true ->
            Sel = xa_gtyp_or_filter_may(Bn, Ms, St0, nil),
            case (Sel =:= nil orelse Sel =:= []) of
                true -> nil;
                false -> case (al_null(al_cdr(Sel)) andalso al_pairp(al_car(Sel)) andalso (al_car(al_car(Sel)) =:= "tp")) of
                    true -> Rk = xa_gtyp_tp_pred_kind(Bn),
                    al_cons(true, case (Rk =:= nil orelse Rk =:= []) of
    true -> al_car(Sel);
    false -> ["tp", al_nth(1, al_car(Sel)), Rk]
end);
                    false -> al_cons(true, xa_gtyp_mk_or(Sel))
                end
            end;
        false ->
            Sel_1 = xa_gtyp_or_filter_keep(Bn, Ms, St0, nil),
            case (Sel_1 =:= Ms) of
                true -> nil;
                false -> case ((Sel_1 =:= nil orelse Sel_1 =:= []) andalso (Isopt =:= nil orelse Isopt =:= [])) of
                    true -> nil;
                    false -> al_cons(true, xa_gtyp_mk_or(
    case al_truthy(Isopt) of
        true -> al_cons("nil", Sel_1);
        false -> Sel_1
    end
))
                end
            end
    end.

%% Tests whether a union member is exactly the concrete or generic struct/ADT named `base`.
xa_gtyp_sp_member_must_p(Base, M) ->
    ((M =:= ("struct:" ++ Base)) orelse
        ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= "g") andalso (al_nth(1, M) =:= Base))).

%% Tests whether a union member could be the struct/ADT named `base`: an exact match (a newtype over `base`
%% included, read through its erased base), an unknown runtime kind, or (for a BOXED struct only) a vector/tuple
%% member whose slot-0 header kind can actually hold `base`'s tag (`xa-mty-vec-sym-p`).
xa_gtyp_sp_member_may_p(Base, M, Boxed, Subst, St0) ->
    K = xa_gtyp_member_kind_st(M, St0),
    Rm = xa_mty_nt_rt_member(M, St0),
    case xa_gtyp_sp_member_must_p(Base, Rm) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (K =:= nil orelse K =:= []) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not (Boxed =:= nil orelse Boxed =:= [])) of
                        true ->
                            case ((K =:= "vec") orelse (K =:= "tuple")) of
                                true ->
                                    begin
                                        Cx = [Subst, St0],
                                        xa_mty_vec_sym_p(Rm, xa_mty_hdr_kind(Base, Cx), Cx)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Reports whether the struct/ADT named `base` is BOXED (a tagged vector) rather than an unboxed raw
%% all-`i64` / all-`f64` struct; unknown names stay boxed, the conservative answer.
xa_gtyp_struct_boxed_p(Base, St0) ->
    Srec = xa_sb_get_val(("struct:" ++ Base), St0),
    case ((Srec =:= nil orelse Srec =:= []) orelse al_null(is_number(al_car(Srec)))) of
        true -> true;
        false ->
            Isgen = (not al_null(xa_sb_get_val((" ?gstruct:" ++ Base), St0))),
            Isf64 = case (Isgen =:= nil orelse Isgen =:= []) of
                true ->
                    xa_typ_all_f64_fields_p(al_cdr(Srec));
                false -> nil
            end,
            Isi64 = case (Isgen =:= nil orelse Isgen =:= []) of
                true ->
                    case (Isf64 =:= nil orelse Isf64 =:= []) of
                        true ->
                            xa_typ_all_i64_fields_p(al_cdr(Srec));
                        false -> nil
                    end;
                false -> nil
            end,
            ((Isf64 =:= nil orelse Isf64 =:= []) andalso (Isi64 =:= nil orelse Isi64 =:= []))
    end.

%% True-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate. On an unboxed raw struct, which no
%% plain vector can spoof, an opaque `"__unk__"` member becomes the struct itself: the test proves its value is one,
%% but not that it is a value of a newtype member over the struct, so it must not merge into one.
xa_gtyp_or_filter_sp_may(Base, Ms, Boxed, Subst, St0, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_or_filter_sp_may(
                Base,
                al_cdr(Ms),
                Boxed,
                Subst,
                St0,
                case ((Boxed =:= nil orelse Boxed =:= []) andalso (al_car(Ms) =:= "__unk__")) of
                    true -> al_cons(("struct:" ++ Base), Acc);
                    false -> case al_truthy(xa_gtyp_sp_member_may_p(Base, al_car(Ms), Boxed, Subst, St0)) of
                        true -> al_cons(al_car(Ms), Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% False-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate.
xa_gtyp_or_filter_sp_keep(Base, Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_or_filter_sp_keep(
                Base,
                al_cdr(Ms),
                case al_truthy(xa_gtyp_sp_member_must_p(Base, al_car(Ms))) of
                    true -> Acc;
                    false -> al_cons(al_car(Ms), Acc)
                end
            )
    end.

%% Narrows a closed-union local through a compiler-generated struct/ADT predicate; `boxed` says whether
%% the struct is a tagged vector, which decides if anonymous vector-shaped members survive the true branch.
xa_gtyp_narrow_or_sp(Base, Ms, Isopt, Truth, Boxed, Subst, St0) ->
    case al_truthy(Truth) of
        true ->
            Sel = xa_gtyp_or_filter_sp_may(Base, Ms, Boxed, Subst, St0, nil),
            case (Sel =:= nil orelse Sel =:= []) of
                true -> nil;
                false -> al_cons(true, xa_gtyp_mk_or(Sel))
            end;
        false ->
            Sel_1 = xa_gtyp_or_filter_sp_keep(Base, Ms, nil),
            case (xa_list_len(Sel_1) =:= xa_list_len(Ms)) of
                true -> nil;
                false -> case ((Sel_1 =:= nil orelse Sel_1 =:= []) andalso (Isopt =:= nil orelse Isopt =:= [])) of
                    true -> nil;
                    false -> al_cons(true, xa_gtyp_mk_or(
    case al_truthy(Isopt) of
        true -> al_cons("nil", Sel_1);
        false -> Sel_1
    end
))
                end
            end
    end.

%% Narrows a local's generic type under a genuine `<Struct>-p` / `<Data>-p` test, covering nullable, closed-union (a
%% fold's two-sided union included, member by member), and rigid `("tp" a)` / `("tp" a "vec")` locals; `strict`
%% requires an admissible source-level positive narrowing, `boxed` marks a tagged-vector layout (which does not narrow
%% rigid params under `--strict-types` because `<base>-p` is a tag-and-length check), and structs with effect claims
%% (or pids/closures/generics for rigid params) are never narrowed into.
xa_gtyp_narrow_struct_type(Base, Cur, Truth, Strict, Boxed, Subst, St0) ->
    Isopt = ((is_list(Cur) andalso Cur =/= []) andalso (al_car(Cur) =:= "?")),
    Inner0 = case al_truthy(Isopt) of
        true -> al_nth(1, Cur);
        false -> Cur
    end,
    Inner = case al_truthy(xa_gtyp_ea_p(Inner0)) of
        true -> nil;
        false -> Inner0
    end,
    case al_truthy(xa_gtyp_or_p(Inner)) of
        true -> xa_gtyp_narrow_or_sp(Base, al_nth(1, Inner), Isopt, Truth, Boxed, Subst, St0);
        false -> case al_truthy(xa_gtyp_ja_p(Inner)) of
            true -> case (al_truthy(xa_gtyp_nom_claim_p(("struct:" ++ Base), Subst)) orelse
                al_truthy(xa_gtyp_nom_negclaim_p(("struct:" ++ Base), Subst))) of
                true -> nil;
                false -> xa_gtyp_narrow_struct_type(Base, nil, Truth, Strict, Boxed, Subst, St0)
            end;
            false -> case ((is_list(Inner) andalso Inner =/= []) andalso (al_car(Inner) =:= "u")) of
                true -> Ms = xa_gtyp_u_members([Inner], nil),
                case al_truthy(xa_gtyp_u_unk_member_p(Ms)) of
                    true -> nil;
                    false -> xa_gtyp_narrow_or_sp(Base, Ms, Isopt, Truth, Boxed, Subst, St0)
                end;
                false -> case al_truthy(Truth) of
                    true -> case al_truthy(xa_gtyp_sp_member_must_p(Base, Inner)) of
                        true -> al_cons(true, Inner);
                        false -> case ((is_list(Inner) andalso Inner =/= []) andalso (al_car(Inner) =:= "tp")) of
                            true -> Rk = xa_gtyp_tp_ref_kind(Inner),
                            Sstr = ("struct:" ++ Base),
                            case (Rk =:= Sstr) of
                                true -> al_cons(true, Inner);
                                false -> case (((Rk =:= nil orelse Rk =:= []) orelse (Rk =:= "vec")) andalso
                                    al_null(xa_gtyp_nom_claim_p(Sstr, Subst)) andalso
                                    ((Strict =:= nil orelse Strict =:= []) orelse
                                        (((Boxed =:= nil orelse Boxed =:= []) orelse al_null(xa_gtyp_subst_strict_p(Subst))) andalso
                                            al_truthy(xa_gtyp_struct_tp_narrow_ok_p(Base, St0, Subst))))) of
                                    true -> [true | ["tp", al_nth(1, Inner), Sstr]];
                                    false -> nil
                                end
                            end;
                            false -> case (al_truthy(xa_gtyp_nom_claim_p(("struct:" ++ Base), Subst)) orelse
                                al_truthy(xa_gtyp_nom_negclaim_p(("struct:" ++ Base), Subst))) of
                                true -> nil;
                                false -> case (al_truthy(Boxed) andalso
                                    (not (Strict =:= nil orelse Strict =:= [])) andalso
                                    al_truthy(xa_gtyp_subst_strict_p(Subst)) andalso
                                    (not (Inner =:= "__err__"))) of
                                    true -> nil;
                                    false -> case ((Strict =:= nil orelse Strict =:= []) orelse
                                        (Inner =:= nil orelse Inner =:= []) orelse
                                        ((Boxed =:= nil orelse Boxed =:= []) andalso (Inner =:= "__unk__")) orelse
                                        (Inner =:= "vec") orelse
                                        (Inner =:= "__err__") orelse
                                        ((is_list(Inner) andalso Inner =/= []) andalso
                                            ((al_car(Inner) =:= "uv") orelse (al_car(Inner) =:= "u")))) of
                                        true -> al_cons(true, ("struct:" ++ Base));
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (al_truthy(Isopt) andalso al_truthy(xa_gtyp_sp_member_must_p(Base, Inner))) of
                        true -> al_cons(true, "nil");
                        false -> nil
                    end
                end
            end
        end
    end.

%% Reports whether `inner` is unknown (`any`/`__unk__`/`uv`/`u`/`__err__`) or already equal to `target` for safe positive narrowing.
xa_gtyp_narrow_scalar_ok_p(Inner, Target) ->
    ((Inner =:= nil orelse Inner =:= []) orelse
        (Inner =:= Target) orelse
        (Inner =:= "__err__") orelse
        (Inner =:= "__unk__") orelse
        ((is_list(Inner) andalso Inner =/= []) andalso
            ((al_car(Inner) =:= "uv") orelse (al_car(Inner) =:= "u")))).

%% Tests whether 1-arg builtin predicate `bn` is exactly the kind test of a length-indexed vector term, so
%% narrowing keeps the length index instead of collapsing to the unindexed kind.
xa_gtyp_vn_pred_match_p(Bn, Inner) ->
    case al_truthy(xa_gtyp_vn_p(Inner)) of
        true ->
            ((Bn =:= (al_nth(1, Inner) ++ "p")) orelse
                ((al_nth(1, Inner) =:= "vec") andalso (Bn =:= "__xa_plain_vec_p")));
        false -> nil
    end.

%% Names the 1-argument builtins `xa-gtyp-narrow-pred-type` actually narrows on. Every other builtin
%% (`len`, `f64-vec-len`, `vec-len`, ...) only reads its argument, so a truthy result says nothing about
%% the argument's type and must never narrow it (least of all to the bottom type `"__err__"`).
xa_gtyp_narrow_pred_bn_p(Bn) ->
    case (Bn =:= "strbufp") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_str_in(Bn, "stringp", "f64p", "numberp", "integerp", "fixnump", "symbolp", "slicep", "pidp") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_str_in(Bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_str_in(Bn, "pvecp", "mapp", "pairp", "functionp", "futurep") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_str_in(Bn, "vecp", "__xa_plain_vec_p")
                            end
                    end
            end
    end.

%% Members of the two-sided union `("u" a b)` a fold builds (`map-fold`, `pfold`), nested two-sided and closed unions
%% flattened in order.
xa_gtyp_u_members(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Stk)) andalso (al_car(al_car(Stk)) =:= "u")) of
            true -> xa_gtyp_u_members([al_nth(1, al_car(Stk)) | al_cons(al_nth(2, al_car(Stk)), al_cdr(Stk))], Acc);
            false -> case al_truthy(xa_gtyp_or_p(al_car(Stk))) of
                true -> xa_gtyp_u_members(xa_rev_prepend(lists:reverse(al_nth(1, al_car(Stk))), al_cdr(Stk)), Acc);
                false -> xa_gtyp_u_members(al_cdr(Stk), al_cons(al_car(Stk), Acc))
            end
        end
    end.

%% True when a member list holds an unknown member (`any`), which would absorb a narrowed union into `any`.
xa_gtyp_u_unk_member_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_null(al_car(Ms)) of
            true -> true;
            false -> xa_gtyp_u_unk_member_p(al_cdr(Ms))
        end
    end.

%% Narrows a fold's two-sided union `u` through 1-arg builtin predicate `bn` member by member, as a closed union narrows
%% (`xa-gtyp-narrow-or-pred`): a held `functionp` keeps `(fn (Port) i64)` rather than the bare `fn` that accepts every
%% argument, and a held test no member can pass leaves the branch dead (bottom). A union with an unknown member stays
%% as it is, so every use still checks it member by member.
xa_gtyp_narrow_u_pred(Bn, U, Isopt, Truth, St0) ->
    Ms = xa_gtyp_u_members([U], nil),
    case al_truthy(xa_gtyp_u_unk_member_p(Ms)) of
        true -> nil;
        false -> case (al_truthy(Truth) andalso al_null(xa_gtyp_or_filter_may(Bn, Ms, St0, nil))) of
            true -> al_cons(true, "__err__");
            false -> xa_gtyp_narrow_or_pred(Bn, Ms, Isopt, Truth, St0)
        end
    end.

%% Narrows a nominal newtype local `inner` (`"nt:<n>:<rk>"` or a generic newtype term) through 1-arg builtin predicate
%% `bn` by the runtime kind of its erased base (`xa-gtyp-member-kind-st`), as a closed union narrows a newtype member: a
%% held test keeps the newtype, its identity and the obligations its base owes, unless no base value can pass the test,
%% which leaves the branch dead (bottom); a failed test on `(? N)` leaves `nil` only when every base value passes it.
xa_gtyp_narrow_nt_pred(Bn, Inner, Isopt, Truth, St0) ->
    K = xa_gtyp_member_kind_st(Inner, St0),
    case al_truthy(Truth) of
        true -> al_cons(true, case al_truthy(xa_gtyp_pred_kind_may_p(Bn, K)) of
    true -> Inner;
    false -> "__err__"
end);
        false -> case (al_truthy(Isopt) andalso al_truthy(xa_gtyp_pred_kind_must_p(Bn, K))) of
            true -> al_cons(true, "nil");
            false -> nil
        end
    end.

%% Narrows a local variable's type `cur` when a 1-arg builtin predicate `bn` holds (`truth=t`) or fails (`truth=nil` on `(? T)`
%% or a closed union), refining rigid `("tp" a)` to `("tp" a kind)` under non-`pid` positive predicates (through a nullable
%% `(? ("tp" a))` too) while keeping `pidp` closed against `(pid M)` erasure. A fold's two-sided union is filtered
%% member by member and a newtype is read through its erased base (`xa-gtyp-narrow-u-pred`, `xa-gtyp-narrow-nt-pred`),
%% never traded for the predicate's bare kind. A non-predicate builtin narrows nothing.
xa_gtyp_narrow_pred_type(Bn, Cur, Truth, St0) ->
    Isopt = ((is_list(Cur) andalso Cur =/= []) andalso (al_car(Cur) =:= "?")),
    Inner0 = case al_truthy(Isopt) of
        true -> al_nth(1, Cur);
        false -> Cur
    end,
    Inner = case al_truthy(xa_gtyp_ea_p(Inner0)) of
        true -> nil;
        false -> Inner0
    end,
    case al_null(xa_gtyp_narrow_pred_bn_p(Bn)) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_or_p(Inner)) of
            true -> xa_gtyp_narrow_or_pred(Bn, al_nth(1, Inner), Isopt, Truth, St0);
            false -> case al_truthy(xa_gtyp_ja_p(Inner)) of
                true -> xa_gtyp_narrow_ja_pred(Bn, Inner, Isopt, Truth, St0);
                false -> case ((is_list(Inner) andalso Inner =/= []) andalso (al_car(Inner) =:= "u")) of
                    true -> xa_gtyp_narrow_u_pred(Bn, Inner, Isopt, Truth, St0);
                    false -> case al_truthy(xa_mty_nt_member_p(Inner, St0)) of
                        true -> xa_gtyp_narrow_nt_pred(Bn, Inner, Isopt, Truth, St0);
                        false -> case ((is_list(Inner) andalso Inner =/= []) andalso (al_car(Inner) =:= "tp")) of
                            true -> Rk = case al_truthy(Truth) of
                                true -> xa_gtyp_tp_pred_kind(Bn);
                                false -> nil
                            end,
                            case (not (Rk =:= nil orelse Rk =:= [])) of
                                true -> [true | ["tp", al_nth(1, Inner), Rk]];
                                false -> nil
                            end;
                            false -> case (Truth =:= nil orelse Truth =:= []) of
                                true -> case (al_truthy(Isopt) andalso
                                    (((Bn =:= "stringp") andalso (Inner =:= "str")) orelse
                                        ((Bn =:= "f64p") andalso (Inner =:= "f64")) orelse
                                        ((Bn =:= "numberp") andalso al_truthy(xa_str_in(Inner, "i64", "i64b", "int"))) orelse
                                        ((Bn =:= "integerp") andalso al_truthy(xa_str_in(Inner, "i64", "i64b", "int"))) orelse
                                        ((Bn =:= "symbolp") andalso ((Inner =:= "sym") orelse al_truthy(xa_sym_lit_p(Inner)))) orelse
                                        ((Bn =:= "slicep") andalso (Inner =:= "slice")) orelse
                                        ((Bn =:= "strbufp") andalso (Inner =:= "strbuf")) orelse
                                        ((Bn =:= "ext-bytes-p") andalso (Inner =:= "ext-bytes")) orelse
                                        ((Bn =:= "mut-bytes-p") andalso (Inner =:= "mut-bytes")) orelse
                                        ((Bn =:= "pidp") andalso
                                            ((Inner =:= "pid") orelse
                                                ((is_list(Inner) andalso Inner =/= []) andalso
                                                    (al_car(Inner) =:= "g") andalso
                                                    (al_nth(1, Inner) =:= "pid")))) orelse
                                        al_truthy(xa_gtyp_vn_pred_match_p(Bn, Inner)) orelse
                                        ((Bn =:= "i64-vecp") andalso (Inner =:= "i64-vec")) orelse
                                        ((Bn =:= "f64-vecp") andalso (Inner =:= "f64-vec")) orelse
                                        ((Bn =:= "f32-vecp") andalso (Inner =:= "f32-vec")) orelse
                                        ((Bn =:= "i32-vecp") andalso (Inner =:= "i32-vec")) orelse
                                        ((Bn =:= "u8-vecp") andalso (Inner =:= "u8-vec")) orelse
                                        ((Bn =:= "pvecp") andalso
                                            ((Inner =:= "pvec") orelse
                                                ((is_list(Inner) andalso Inner =/= []) andalso
                                                    (al_car(Inner) =:= "g") andalso
                                                    (al_nth(1, Inner) =:= "pvec")))) orelse
                                        ((Bn =:= "mapp") andalso
                                            ((Inner =:= "map") orelse
                                                al_truthy(xa_gtrec_term_p(Inner)) orelse
                                                ((is_list(Inner) andalso Inner =/= []) andalso
                                                    ((al_car(Inner) =:= "g") orelse (al_car(Inner) =:= "m")) andalso
                                                    (al_nth(1, Inner) =:= "map")))) orelse
                                        ((Bn =:= "pairp") andalso
                                            ((Inner =:= "pair") orelse
                                                ((is_list(Inner) andalso Inner =/= []) andalso
                                                    (al_car(Inner) =:= "g") andalso
                                                    (al_nth(1, Inner) =:= "pair")))) orelse
                                        ((Bn =:= "functionp") andalso
                                            ((Inner =:= "fn") orelse
                                                ((is_list(Inner) andalso Inner =/= []) andalso (al_car(Inner) =:= "fn")))) orelse
                                        ((Bn =:= "futurep") andalso
                                            ((Inner =:= "future") orelse
                                                ((is_list(Inner) andalso Inner =/= []) andalso
                                                    (al_car(Inner) =:= "g") andalso
                                                    (al_nth(1, Inner) =:= "future")))) orelse
                                        ((Bn =:= "vecp") andalso
                                            ((Inner =:= "vec") orelse
                                                (is_list(Inner) andalso al_truthy(xa_typ_is_struct_p(Inner))) orelse
                                                ((is_list(Inner) andalso Inner =/= []) andalso
                                                    (al_car(Inner) =:= "h") andalso
                                                    (al_nth(1, Inner) =:= "vec")) orelse
                                                ((is_list(Inner) andalso Inner =/= []) andalso
                                                    (al_car(Inner) =:= "g") andalso
                                                    (not al_truthy(xa_gtrec_name_p(al_nth(1, Inner)))) andalso
                                                    (not al_truthy(xa_str_in(al_nth(1, Inner), "list", "pair", "map", "pvec", "future", "pid")))))))) of
                                    true -> al_cons(true, "nil");
                                    false -> nil
                                end;
                                false -> case al_truthy(xa_gtyp_vn_p(Inner)) of
                                    true -> case al_truthy(xa_gtyp_vn_pred_match_p(Bn, Inner)) of
                                        true -> al_cons(true, Inner);
                                        false -> al_cons(true, "__err__")
                                    end;
                                    false -> case (Bn =:= "stringp") of
                                        true -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "str")) of
                                            true -> al_cons(true, "str");
                                            false -> al_cons(true, "__err__")
                                        end;
                                        false -> case (Bn =:= "f64p") of
                                            true -> case ((Inner =:= "num") orelse al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "f64"))) of
                                                true -> al_cons(true, "f64");
                                                false -> al_cons(true, "__err__")
                                            end;
                                            false -> case (Bn =:= "numberp") of
                                                true -> case al_truthy(xa_str_in(Inner, "i64", "i64b", "int", "num", "f64")) of
                                                    true -> al_cons(true, Inner);
                                                    false -> case (Inner =:= "__unk__") of
                                                        true -> al_cons(true, "int");
                                                        false -> nil
                                                    end
                                                end;
                                                false -> case (Bn =:= "integerp") of
                                                    true -> case (Inner =:= "i64") of
                                                        true -> al_cons(true, "i64");
                                                        false -> case al_truthy(xa_str_in(Inner, "i64b", "int", "num")) of
                                                            true -> al_cons(true, "int");
                                                            false -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "int")) of
                                                                true -> al_cons(true, "int");
                                                                false -> al_cons(true, "__err__")
                                                            end
                                                        end
                                                    end;
                                                    false -> case (Bn =:= "fixnump") of
                                                        true -> case (al_truthy(xa_str_in(Inner, "i64", "i64b", "int", "num")) orelse
                                                            al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "i64"))) of
                                                            true -> al_cons(true, "i64");
                                                            false -> al_cons(true, "__err__")
                                                        end;
                                                        false -> case (Bn =:= "symbolp") of
                                                            true -> case ((Inner =:= "bool") orelse (Inner =:= "nil")) of
                                                                true -> nil;
                                                                false -> case al_truthy(xa_sym_lit_p(Inner)) of
                                                                    true -> al_cons(true, Inner);
                                                                    false -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "sym")) of
                                                                        true -> al_cons(true, "sym");
                                                                        false -> al_cons(true, "__err__")
                                                                    end
                                                                end
                                                            end;
                                                            false -> case (Bn =:= "slicep") of
                                                                true -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "slice")) of
                                                                    true -> al_cons(true, "slice");
                                                                    false -> al_cons(true, "__err__")
                                                                end;
                                                                false -> case (Bn =:= "strbufp") of
                                                                    true -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "strbuf")) of
                                                                        true -> al_cons(true, "strbuf");
                                                                        false -> al_cons(true, "__err__")
                                                                    end;
                                                                    false -> case (Bn =:= "ext-bytes-p") of
                                                                        true -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "ext-bytes")) of
                                                                            true -> al_cons(true, "ext-bytes");
                                                                            false -> al_cons(true, "__err__")
                                                                        end;
                                                                        false -> case (Bn =:= "mut-bytes-p") of
                                                                            true -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "mut-bytes")) of
                                                                                true -> al_cons(true, "mut-bytes");
                                                                                false -> al_cons(true, "__err__")
                                                                            end;
                                                                            false -> case (Bn =:= "pidp") of
                                                                                true -> case (Inner =:= "__unk__") of
                                                                                    true -> al_cons(true, "__unk__");
                                                                                    false -> case ((is_list(Inner) andalso Inner =/= []) andalso
                                                                                        (al_car(Inner) =:= "g") andalso
                                                                                        (al_nth(1, Inner) =:= "pid")) of
                                                                                        true -> al_cons(true, Inner);
                                                                                        false -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "pid")) of
                                                                                            true -> al_cons(true, "pid");
                                                                                            false -> al_cons(true, "__err__")
                                                                                        end
                                                                                    end
                                                                                end;
                                                                                false -> case (Bn =:= "i64-vecp") of
                                                                                    true -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "i64-vec")) of
                                                                                        true -> al_cons(true, "i64-vec");
                                                                                        false -> al_cons(true, "__err__")
                                                                                    end;
                                                                                    false -> case (Bn =:= "f64-vecp") of
                                                                                        true -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "f64-vec")) of
                                                                                            true -> al_cons(true, "f64-vec");
                                                                                            false -> al_cons(true, "__err__")
                                                                                        end;
                                                                                        false -> case (Bn =:= "f32-vecp") of
                                                                                            true -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "f32-vec")) of
                                                                                                true -> al_cons(true, "f32-vec");
                                                                                                false -> al_cons(true, "__err__")
                                                                                            end;
                                                                                            false -> case (Bn =:= "i32-vecp") of
                                                                                                true -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "i32-vec")) of
                                                                                                    true -> al_cons(true, "i32-vec");
                                                                                                    false -> al_cons(true, "__err__")
                                                                                                end;
                                                                                                false -> case (Bn =:= "u8-vecp") of
                                                                                                    true -> case al_truthy(xa_gtyp_narrow_scalar_ok_p(Inner, "u8-vec")) of
                                                                                                        true -> al_cons(true, "u8-vec");
                                                                                                        false -> al_cons(true, "__err__")
                                                                                                    end;
                                                                                                    false -> case (Bn =:= "pvecp") of
                                                                                                        true -> case (Inner =:= "__unk__") of
                                                                                                            true -> [true | ["g", "pvec", ["__unk__"]]];
                                                                                                            false -> case ((Inner =:= "pvec") orelse
                                                                                                                ((is_list(Inner) andalso Inner =/= []) andalso
                                                                                                                    (al_car(Inner) =:= "g") andalso
                                                                                                                    (al_nth(1, Inner) =:= "pvec"))) of
                                                                                                                true -> al_cons(true, Inner);
                                                                                                                false -> case (Inner0 =:= nil orelse Inner0 =:= []) of
                                                                                                                    true -> nil;
                                                                                                                    false -> al_cons(true, "pvec")
                                                                                                                end
                                                                                                            end
                                                                                                        end;
                                                                                                        false -> case (Bn =:= "mapp") of
                                                                                                            true -> case (Inner =:= "__unk__") of
                                                                                                                true -> [true | ["g", "map", ["__unk__", "__unk__"]]];
                                                                                                                false -> case ((Inner =:= "map") orelse
                                                                                                                    al_truthy(xa_gtrec_term_p(Inner)) orelse
                                                                                                                    ((is_list(Inner) andalso Inner =/= []) andalso
                                                                                                                        ((al_car(Inner) =:= "g") orelse (al_car(Inner) =:= "m")) andalso
                                                                                                                        (al_nth(1, Inner) =:= "map"))) of
                                                                                                                    true -> al_cons(true, Inner);
                                                                                                                    false -> case (Inner0 =:= nil orelse Inner0 =:= []) of
                                                                                                                        true -> nil;
                                                                                                                        false -> al_cons(true, "map")
                                                                                                                    end
                                                                                                                end
                                                                                                            end;
                                                                                                            false -> case (Bn =:= "pairp") of
                                                                                                                true -> case (Inner =:= "__unk__") of
                                                                                                                    true -> [true | ["g", "pair", ["__unk__", "__unk__"]]];
                                                                                                                    false -> case ((Inner =:= "pair") orelse
                                                                                                                        (Inner =:= "list") orelse
                                                                                                                        ((is_list(Inner) andalso Inner =/= []) andalso
                                                                                                                            ((al_car(Inner) =:= "g") orelse (al_car(Inner) =:= "h")) andalso
                                                                                                                            ((al_nth(1, Inner) =:= "pair") orelse (al_nth(1, Inner) =:= "list")))) of
                                                                                                                        true -> al_cons(true, Inner);
                                                                                                                        false -> case (Inner0 =:= nil orelse Inner0 =:= []) of
                                                                                                                            true -> nil;
                                                                                                                            false -> al_cons(true, "pair")
                                                                                                                        end
                                                                                                                    end
                                                                                                                end;
                                                                                                                false -> case (Bn =:= "functionp") of
                                                                                                                    true -> case (Inner =:= "__unk__") of
                                                                                                                        true -> al_cons(true, "__unk__");
                                                                                                                        false -> case ((Inner =:= "fn") orelse
                                                                                                                            ((is_list(Inner) andalso Inner =/= []) andalso (al_car(Inner) =:= "fn"))) of
                                                                                                                            true -> al_cons(true, Inner);
                                                                                                                            false -> case (Inner0 =:= nil orelse Inner0 =:= []) of
                                                                                                                                true -> nil;
                                                                                                                                false -> al_cons(true, "fn")
                                                                                                                            end
                                                                                                                        end
                                                                                                                    end;
                                                                                                                    false -> case (Bn =:= "futurep") of
                                                                                                                        true -> case (Inner =:= "__unk__") of
                                                                                                                            true -> [true | ["g", "future", ["__unk__"]]];
                                                                                                                            false -> case ((Inner =:= "future") orelse
                                                                                                                                ((is_list(Inner) andalso Inner =/= []) andalso
                                                                                                                                    (al_car(Inner) =:= "g") andalso
                                                                                                                                    (al_nth(1, Inner) =:= "future"))) of
                                                                                                                                true -> al_cons(true, Inner);
                                                                                                                                false -> case (Inner0 =:= nil orelse Inner0 =:= []) of
                                                                                                                                    true -> nil;
                                                                                                                                    false -> al_cons(true, "future")
                                                                                                                                end
                                                                                                                            end
                                                                                                                        end;
                                                                                                                        false -> case ((Bn =:= "vecp") orelse (Bn =:= "__xa_plain_vec_p")) of
                                                                                                                            true -> case (Inner =:= "__unk__") of
                                                                                                                                true -> [true | ["g", "vec", ["__unk__"]]];
                                                                                                                                false -> case ((Inner =:= "vec") orelse
                                                                                                                                    (Inner =:= "pvec") orelse
                                                                                                                                    (is_list(Inner) andalso al_truthy(xa_typ_is_struct_p(Inner))) orelse
                                                                                                                                    ((is_list(Inner) andalso Inner =/= []) andalso
                                                                                                                                        (al_car(Inner) =:= "h") andalso
                                                                                                                                        (al_nth(1, Inner) =:= "vec")) orelse
                                                                                                                                    ((is_list(Inner) andalso Inner =/= []) andalso
                                                                                                                                        (al_car(Inner) =:= "g") andalso
                                                                                                                                        (not al_truthy(xa_gtrec_name_p(al_nth(1, Inner)))) andalso
                                                                                                                                        (not al_truthy(xa_str_in(al_nth(1, Inner), "list", "pair", "map", "future", "pid"))))) of
                                                                                                                                    true -> al_cons(true, Inner);
                                                                                                                                    false -> case (Inner0 =:= nil orelse Inner0 =:= []) of
                                                                                                                                        true -> nil;
                                                                                                                                        false -> al_cons(true, "vec")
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

%% Verifies that top-level `<base>-p` is the unmodified compiler-generated struct or ADT predicate (not a user redef).
xa_gtyp_gen_pred_p(Rhn, Base, Funs, St0) ->
    Frec = xa_sb_get_val(Rhn, Funs),
    case ((Frec =:= nil orelse Frec =:= []) orelse
        (not (al_nth(1, Frec) =:= 1)) orelse
        al_null(al_pairp(al_nth(3, Frec))) orelse
        (not al_null(al_cdr(al_nth(3, Frec))))) of
        true -> nil;
        false ->
            B0 = al_car(al_nth(3, Frec)),
            Srec = xa_sb_get_val(("struct:" ++ Base), St0),
            case ((not (Srec =:= nil orelse Srec =:= [])) andalso
                is_number(al_car(Srec)) andalso
                (al_car(Srec) >= 0)) of
                true -> Nf = al_car(Srec),
                Tag = al_sym(("__struct_" ++ Base)),
                Isgen = (not al_null(xa_sb_get_val((" ?gstruct:" ++ Base), St0))),
                Isf64 = case (Isgen =:= nil orelse Isgen =:= []) of
                    true ->
                        xa_typ_all_f64_fields_p(al_cdr(Srec));
                    false -> nil
                end,
                Isi64 = case (Isgen =:= nil orelse Isgen =:= []) of
                    true ->
                        case (Isf64 =:= nil orelse Isf64 =:= []) of
                            true ->
                                xa_typ_all_i64_fields_p(al_cdr(Srec));
                            false -> nil
                        end;
                    false -> nil
                end,
                case al_truthy(Isf64) of
                    true -> (B0 =:= ['__xa_raw_f64_struct_p', v, Nf, [quote, Tag]]);
                    false -> case al_truthy(Isi64) of
                        true -> (B0 =:= ['__xa_raw_i64_struct_p', v, Nf, [quote, Tag]]);
                        false -> case (is_list(B0) andalso B0 =/= []) of
                            true ->
                                case (al_car(B0) =:= 'and') of
                                    true ->
                                        case (xa_list_len(al_cdr(B0)) =:= 2) of
                                            true ->
                                                begin
                                                    P1 = al_nth(1, B0),
                                                    P2 = al_nth(2, B0),
                                                    case (is_list(P1) andalso P1 =/= []) of
                                                        true ->
                                                            case is_atom(al_car(P1)) of
                                                                true ->
                                                                    case (xa_list_len(al_cdr(P1)) =:= 1) of
                                                                        true ->
                                                                            case (al_nth(1, P1) =:= v) of
                                                                                true ->
                                                                                    case ((al_str(al_car(P1)) =:= "__xa_plain_vec_p") orelse (xa_bi_name(al_str(al_car(P1))) =:= "vecp")) of
                                                                                        true ->
                                                                                            case (is_list(P2) andalso P2 =/= []) of
                                                                                                true ->
                                                                                                    case (al_car(P2) =:= 'and') of
                                                                                                        true ->
                                                                                                            case (xa_list_len(al_cdr(P2)) =:= 2) of
                                                                                                                true ->
                                                                                                                    begin
                                                                                                                        P2a = al_nth(1, P2),
                                                                                                                        P2b = al_nth(2, P2),
                                                                                                                        ((is_list(P2a) andalso P2a =/= []) andalso
                                                                                                                            is_atom(al_car(P2a)) andalso
                                                                                                                            (xa_bi_name(al_str(al_car(P2a))) =:= "fx=") andalso
                                                                                                                            (xa_list_len(al_cdr(P2a)) =:= 2) andalso
                                                                                                                            (al_nth(2, P2a) =:= (Nf + 1)) andalso
                                                                                                                            al_pairp(al_nth(1, P2a)) andalso
                                                                                                                            is_atom(al_car(al_nth(1, P2a))) andalso
                                                                                                                            (xa_bi_name(al_str(al_car(al_nth(1, P2a)))) =:= "vec-len") andalso
                                                                                                                            (xa_list_len(al_cdr(al_nth(1, P2a))) =:= 1) andalso
                                                                                                                            (al_nth(1, al_nth(1, P2a)) =:= v) andalso
                                                                                                                            (is_list(P2b) andalso P2b =/= []) andalso
                                                                                                                            is_atom(al_car(P2b)) andalso
                                                                                                                            (xa_bi_name(al_str(al_car(P2b))) =:= "eq") andalso
                                                                                                                            (xa_list_len(al_cdr(P2b)) =:= 2) andalso
                                                                                                                            (al_nth(2, P2b) =:= [quote, Tag]) andalso
                                                                                                                            al_pairp(al_nth(1, P2b)) andalso
                                                                                                                            is_atom(al_car(al_nth(1, P2b))) andalso
                                                                                                                            (xa_bi_name(al_str(al_car(al_nth(1, P2b)))) =:= "vec-ref") andalso
                                                                                                                            (xa_list_len(al_cdr(al_nth(1, P2b))) =:= 2) andalso
                                                                                                                            (al_nth(1, al_nth(1, P2b)) =:= v) andalso
                                                                                                                            (al_nth(2, al_nth(1, P2b)) =:= 0))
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
                        end
                    end
                end;
                false -> case ((not (Srec =:= nil orelse Srec =:= [])) andalso
                    is_number(al_car(Srec)) andalso
                    (al_car(Srec) =:= -1) andalso
                    al_pairp(al_cdr(Srec))) of
                    true -> Drec = al_cdr(Srec),
                    Dbase = al_car(Drec),
                    Dhi = (Dbase + xa_list_len(al_nth(1, Drec))),
                    (B0 =:= [
    'if',
    [vecp, x],
    [
        'if',
        ['>=', ['vec-len', x], 1],
        [
            'let',
            [['__dt', ['vec-ref', x, 0]]],
            ['if', [numberp, '__dt'], ['if', ['>=', '__dt', Dbase], ['<', '__dt', Dhi], nil], nil]
        ],
        nil
    ],
    nil
]);
                    false -> nil
                end
            end
    end.

%% Pushes every condition in `xs` paired with polarity `truth` onto narrowing worklist `stk`.
xa_gtyp_narrow_push(Xs, Truth, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_gtyp_narrow_push(al_cdr(Xs), Truth, al_cons(al_cons(al_car(Xs), Truth), Stk))
    end.

%% Polarity-aware flow-sensitive type narrowing for `if`, `cond`, `and`, `or` handling nullable vars,
%% `(null x)`, `(not c)`, builtin type predicates, genuine `<struct>-p`/`<data>-p` predicates, and ADT tags.
xa_gtyp_narrow_env_loop(Stk, Env, State, Dyn) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Env;
        false ->
            It = al_car(Stk),
            C = al_car(It),
            Truth = al_cdr(It),
            Rem = al_cdr(Stk),
            Mset = al_at(State, 4),
            case (is_atom(C) andalso (not (C =:= nil orelse C =:= []))) of
                true -> Vnm = al_str(C),
                Hit = case al_truthy(xa_sb_has_p(Vnm, Mset)) of
                    true -> nil;
                    false -> xa_avl_get(Vnm, al_car(Env))
                end,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn);
                    false ->
                        Cur = xa_gtyp_deref(al_cdr(Hit), al_car(Dyn)),
                        case ((is_list(Cur) andalso Cur =/= []) andalso (al_car(Cur) =:= "?")) of
                            true ->
                                xa_gtyp_narrow_env_loop(
                                    Rem,
                                    xa_gtyp_env_put(
                                        Vnm,
                                        case al_truthy(Truth) of
                                            true -> al_nth(1, Cur);
                                            false -> "nil"
                                        end,
                                        Env
                                    ),
                                    State,
                                    Dyn
                                );
                            false -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn)
                        end
                end;
                false -> case (not ((is_list(C) andalso C =/= []) andalso is_atom(al_car(C)))) of
                    true -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn);
                    false -> Hd = al_car(C),
                    Args = al_cdr(C),
                    case Hd of
                        'and' -> case al_truthy(Truth) of
                            true -> xa_gtyp_narrow_env_loop(xa_gtyp_narrow_push(lists:reverse(Args), true, Rem), Env, State, Dyn);
                            false -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn)
                        end;
                        'or' -> case (Truth =:= nil orelse Truth =:= []) of
                            true -> xa_gtyp_narrow_env_loop(xa_gtyp_narrow_push(lists:reverse(Args), nil, Rem), Env, State, Dyn);
                            false -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                true -> xa_gtyp_narrow_env_loop(al_cons(al_cons(al_car(Args), true), Rem), Env, State, Dyn);
                                false -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn)
                            end
                        end;
                        'not' -> case (al_truthy(xa_gtyp_unshadowed_bi_p("not", Env, State)) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_null(al_cdr(Args))) of
                            true ->
                                xa_gtyp_narrow_env_loop(
                                    al_cons(al_cons(al_car(Args), (not al_truthy(Truth))), Rem),
                                    Env,
                                    State,
                                    Dyn
                                );
                            false -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn)
                        end;
                        null -> case (al_truthy(xa_gtyp_unshadowed_bi_p("null", Env, State)) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_null(al_cdr(Args)) andalso
                            is_atom(al_car(Args)) andalso
                            (not al_null(al_car(Args)))) of
                            true ->
                                Vnm_1 = al_str(al_car(Args)),
                                Hit_1 = case al_truthy(xa_sb_has_p(Vnm_1, Mset)) of
                                    true -> nil;
                                    false -> xa_avl_get(Vnm_1, al_car(Env))
                                end,
                                case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                                    true -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn);
                                    false ->
                                        Cur_1 = xa_gtyp_deref(al_cdr(Hit_1), al_car(Dyn)),
                                        case (al_truthy(Truth) andalso
                                            ((Cur_1 =:= nil orelse Cur_1 =:= []) orelse
                                                (Cur_1 =:= "nil") orelse
                                                (Cur_1 =:= "bool") orelse
                                                (Cur_1 =:= "__err__") orelse
                                                ((is_list(Cur_1) andalso Cur_1 =/= []) andalso
                                                    ((al_car(Cur_1) =:= "?") orelse (al_car(Cur_1) =:= "uv") orelse (al_car(Cur_1) =:= "u"))))) of
                                            true -> xa_gtyp_narrow_env_loop(Rem, xa_gtyp_env_put(Vnm_1, "nil", Env), State, Dyn);
                                            false -> case (al_truthy(Truth) andalso
                                                (is_list(Cur_1) andalso Cur_1 =/= []) andalso
                                                (al_car(Cur_1) =:= "tp")) of
                                                true -> xa_gtyp_narrow_env_loop(
                                                    Rem,
                                                    xa_gtyp_env_put(Vnm_1, ["tp", al_nth(1, Cur_1), "nil"], Env),
                                                    State,
                                                    Dyn
                                                );
                                                false -> case ((Truth =:= nil orelse Truth =:= []) andalso
                                                    (is_list(Cur_1) andalso Cur_1 =/= []) andalso
                                                    (al_car(Cur_1) =:= "?")) of
                                                    true -> xa_gtyp_narrow_env_loop(Rem, xa_gtyp_env_put(Vnm_1, al_nth(1, Cur_1), Env), State, Dyn);
                                                    false -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn)
                                                end
                                            end
                                        end
                                end;
                            false -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn)
                        end;
                        _ -> Rhn = al_str(Hd),
                        Bn = xa_bi_name(Rhn),
                        case ((Bn =:= "not") andalso
                            al_truthy(xa_gtyp_unshadowed_bi_p(Rhn, Env, State)) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_null(al_cdr(Args))) of
                            true -> xa_gtyp_narrow_env_loop(
                                al_cons(al_cons(al_car(Args), (not al_truthy(Truth))), Rem),
                                Env,
                                State,
                                Dyn
                            );
                            false -> case ((Bn =:= "null") andalso
                                al_truthy(xa_gtyp_unshadowed_bi_p(Rhn, Env, State)) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_null(al_cdr(Args)) andalso
                                is_atom(al_car(Args)) andalso
                                (not al_null(al_car(Args)))) of
                                true -> Vnm_2 = al_str(al_car(Args)),
                                Hit_2 = case al_truthy(xa_sb_has_p(Vnm_2, Mset)) of
                                    true -> nil;
                                    false -> xa_avl_get(Vnm_2, al_car(Env))
                                end,
                                case (Hit_2 =:= nil orelse Hit_2 =:= []) of
                                    true -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn);
                                    false ->
                                        Cur_2 = xa_gtyp_deref(al_cdr(Hit_2), al_car(Dyn)),
                                        case (al_truthy(Truth) andalso
                                            ((Cur_2 =:= nil orelse Cur_2 =:= []) orelse
                                                (Cur_2 =:= "nil") orelse
                                                (Cur_2 =:= "bool") orelse
                                                (Cur_2 =:= "__err__") orelse
                                                ((is_list(Cur_2) andalso Cur_2 =/= []) andalso
                                                    ((al_car(Cur_2) =:= "?") orelse (al_car(Cur_2) =:= "uv") orelse (al_car(Cur_2) =:= "u"))))) of
                                            true -> xa_gtyp_narrow_env_loop(Rem, xa_gtyp_env_put(Vnm_2, "nil", Env), State, Dyn);
                                            false -> case (al_truthy(Truth) andalso
                                                (is_list(Cur_2) andalso Cur_2 =/= []) andalso
                                                (al_car(Cur_2) =:= "tp")) of
                                                true -> xa_gtyp_narrow_env_loop(
                                                    Rem,
                                                    xa_gtyp_env_put(Vnm_2, ["tp", al_nth(1, Cur_2), "nil"], Env),
                                                    State,
                                                    Dyn
                                                );
                                                false -> case ((Truth =:= nil orelse Truth =:= []) andalso
                                                    (is_list(Cur_2) andalso Cur_2 =/= []) andalso
                                                    (al_car(Cur_2) =:= "?")) of
                                                    true -> xa_gtyp_narrow_env_loop(Rem, xa_gtyp_env_put(Vnm_2, al_nth(1, Cur_2), Env), State, Dyn);
                                                    false -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn)
                                                end
                                            end
                                        end
                                end;
                                false -> case ((is_list(Args) andalso Args =/= []) andalso
                                    al_null(al_cdr(Args)) andalso
                                    is_atom(al_car(Args)) andalso
                                    (not al_null(al_car(Args)))) of
                                    true -> Vnm_3 = al_str(al_car(Args)),
                                    Hit_3 = case al_truthy(xa_sb_has_p(Vnm_3, Mset)) of
                                        true -> nil;
                                        false -> xa_avl_get(Vnm_3, al_car(Env))
                                    end,
                                    case (Hit_3 =:= nil orelse Hit_3 =:= []) of
                                        true -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn);
                                        false ->
                                            Cur_3 = xa_gtyp_deref_raw(al_cdr(Hit_3), al_car(Dyn)),
                                            IsStdPvecp = ((Rhn =:= "pvecp") andalso
                                                al_null(xa_avl_get("pvecp", al_car(Env))) andalso
                                                (al_null(al_at(State, 13)) orelse al_null(xa_sb_get_val(" ?user_std:pvecp", al_at(State, 3))))),
                                            BiRes = case (al_truthy(xa_gtyp_unshadowed_bi_p(Rhn, Env, State)) orelse al_truthy(IsStdPvecp)) of
                                                true -> xa_gtyp_narrow_pred_num(Bn, Cur_3, Truth, al_at(State, 3));
                                                false -> nil
                                            end,
                                            case (not (BiRes =:= nil orelse BiRes =:= [])) of
                                                true -> xa_gtyp_narrow_env_loop(Rem, xa_gtyp_env_put(Vnm_3, al_cdr(BiRes), Env), State, Dyn);
                                                false ->
                                                    Rlen = al_len(Rhn),
                                                    case (al_truthy(al_at(State, 14)) andalso
                                                        (Rlen > 2) andalso
                                                        (al_at(Rhn, al_wrap((Rlen - 2))) =:= 45) andalso
                                                        ((al_at(Rhn, al_wrap((Rlen - 1))) =:= 112) orelse (al_at(Rhn, al_wrap((Rlen - 1))) =:= 80)) andalso
                                                        al_null(xa_avl_get(Rhn, al_car(Env)))) of
                                                        true ->
                                                            Low = string:lowercase(Rhn),
                                                            St0 = al_at(State, 3),
                                                            Base = al_sub(Low, 0, al_wrap((Rlen - 2))),
                                                            case ((al_truthy(xa_sb_has_p(("struct:" ++ Base), St0)) orelse
                                                                    al_truthy(xa_sb_has_p(("data:" ++ Base), St0))) andalso
                                                                al_truthy(xa_gtyp_gen_pred_p(Rhn, Base, al_at(State, 1), St0))) of
                                                                true ->
                                                                    Sres = xa_gtyp_narrow_struct_type(
                                                                        Base,
                                                                        Cur_3,
                                                                        Truth,
                                                                        true,
                                                                        xa_gtyp_struct_boxed_p(Base, St0),
                                                                        al_car(Dyn),
                                                                        St0
                                                                    ),
                                                                    case (Sres =:= nil orelse Sres =:= []) of
                                                                        true -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn);
                                                                        false -> xa_gtyp_narrow_env_loop(Rem, xa_gtyp_env_put(Vnm_3, al_cdr(Sres), Env), State, Dyn)
                                                                    end;
                                                                false -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn)
                                                            end;
                                                        false -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn)
                                                    end
                                            end
                                    end;
                                    false -> case (al_truthy(Truth) andalso
                                        al_truthy(xa_str_in(Bn, "has", "map-has")) andalso
                                        al_truthy(xa_gtyp_unshadowed_bi_p(Rhn, Env, State)) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        al_null(al_cdr(al_cdr(Args))) andalso
                                        is_atom(al_car(Args)) andalso
                                        (not al_null(al_car(Args))) andalso
                                        al_truthy(xa_rec_kw_lit_p(al_nth(1, Args))) andalso
                                        al_null(xa_sb_has_p(al_str(al_car(Args)), Mset))) of
                                        true -> xa_gtyp_narrow_env_loop(
                                            Rem,
                                            xa_gtrec_narrow_has_env(al_str(al_car(Args)), al_str(al_nth(1, al_nth(1, Args))), Env, Dyn),
                                            State,
                                            Dyn
                                        );
                                        false -> case (al_truthy(xa_str_in(Bn, "eq", "equal")) andalso
                                            al_truthy(xa_gtyp_unshadowed_bi_p(Rhn, Env, State)) andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            al_pairp(al_cdr(Args)) andalso
                                            al_null(al_cdr(al_cdr(Args))) andalso
                                            (not al_null(xa_sym_eq_test_pair(Args, al_at(State, 4))))) of
                                            true -> xa_gtyp_narrow_env_loop(Rem, xa_sym_narrow_eq_env(Args, Env, State, Dyn, Truth), State, Dyn);
                                            false -> case ((Rhn =:= "__xa_raw_f64_struct_p") orelse (Rhn =:= "__xa_raw_i64_struct_p")) of
                                                true -> Spr = xa_struct_match_test_pair(C),
                                                case ((Spr =:= nil orelse Spr =:= []) orelse al_truthy(xa_sb_has_p(al_car(Spr), Mset))) of
                                                    true -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn);
                                                    false ->
                                                        Vnm_4 = al_car(Spr),
                                                        Base_1 = al_cdr(Spr),
                                                        Hit_4 = xa_avl_get(Vnm_4, al_car(Env)),
                                                        case (Hit_4 =:= nil orelse Hit_4 =:= []) of
                                                            true -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn);
                                                            false ->
                                                                Cur_4 = xa_gtyp_deref_raw(al_cdr(Hit_4), al_car(Dyn)),
                                                                Sres_1 = xa_gtyp_narrow_struct_type(Base_1, Cur_4, Truth, nil, nil, al_car(Dyn), al_at(State, 3)),
                                                                case (Sres_1 =:= nil orelse Sres_1 =:= []) of
                                                                    true -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn);
                                                                    false -> xa_gtyp_narrow_env_loop(Rem, xa_gtyp_env_put(Vnm_4, al_cdr(Sres_1), Env), State, Dyn)
                                                                end
                                                        end
                                                end;
                                                false -> case (al_truthy(Truth) andalso (al_truthy(al_at(State, 14)) orelse (Bn =:= "eq"))) of
                                                    true -> Pr = case al_truthy(al_at(State, 14)) of
                                                        true -> xa_gtyp_tag_eq_pair(C, Env, State);
                                                        false -> nil
                                                    end,
                                                    case (not (Pr =:= nil orelse Pr =:= [])) of
                                                        true ->
                                                            xa_gtyp_narrow_env_loop(
                                                                Rem,
                                                                xa_gtyp_refine_adt_var(al_car(Pr), al_cdr(Pr), Env, State, Dyn),
                                                                State,
                                                                Dyn
                                                            );
                                                        false -> xa_gtyp_narrow_env_loop(Rem, xa_gtyp_narrow_struct_tag_env(C, Mset, Env, State, Dyn), State, Dyn)
                                                    end;
                                                    false -> xa_gtyp_narrow_env_loop(Rem, Env, State, Dyn)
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

%% Entry point refining `env` along the truthy branch of `condexpr`.
xa_gtyp_if_then_env(Condexpr, Env, State, Dyn) ->
    xa_gtyp_narrow_env_loop([al_cons(Condexpr, true)], Env, State, Dyn).

%% Entry point refining `env` along the falsy branch of `condexpr` (else-branch of `if`, subsequent `cond` arms, later `or` operands).
xa_gtyp_if_else_env(Condexpr, Env, State, Dyn) ->
    xa_gtyp_narrow_env_loop([[Condexpr]], Env, State, Dyn).

%% Refines a generic or concrete ADT scrutinee's per-field types inside a `case` arm (supporting unshadowed
%% `(vec-ref v 0)` and `match`-generated `(if _ (__xa_b_vec-ref v 0) -1)` scrutinees with non-negative tag).
xa_gtyp_case_arm_env(Scrut, Cl, Env, State, Dyn) ->
    case (al_pairp(al_car(Cl)) andalso al_null(al_cdr(al_car(Cl))) andalso is_number(al_car(al_car(Cl)))) of
        true ->
            Tagk = al_car(al_car(Cl)),
            IsIf = ((is_list(Scrut) andalso Scrut =/= []) andalso
                is_atom(al_car(Scrut)) andalso
                (al_str(al_car(Scrut)) =:= "if") andalso
                (xa_list_len(al_cdr(Scrut)) =:= 3)),
            S0 = case al_truthy(IsIf) of
                true ->
                    case ((Tagk >= 0) andalso (al_nth(3, Scrut) =:= -1)) of
                        true -> al_nth(2, Scrut);
                        false -> nil
                    end;
                false -> Scrut
            end,
            Rhn = case ((is_list(S0) andalso S0 =/= []) andalso is_atom(al_car(S0))) of
                true -> al_str(al_car(S0));
                false -> ""
            end,
            Shn = xa_bi_name(Rhn),
            case ((Shn =:= "vec-ref") andalso
                al_truthy(xa_gtyp_unshadowed_bi_p(Rhn, Env, State)) andalso
                (xa_list_len(al_cdr(S0)) =:= 2) andalso
                is_atom(al_nth(1, S0)) andalso
                (al_nth(2, S0) =:= 0)) of
                true -> xa_gtyp_refine_adt_var(al_str(al_nth(1, S0)), Tagk, Env, State, Dyn);
                false -> Env
            end;
        false -> Env
    end.

%% True when any type-argument position `idx .. n-1` of `name` is non-covariant (`'strict`, `'inv`, or `'contra`).
xa_gtyp_has_noncov_pos_p(Name, Mode, Idx, N, Subst) ->
    case (Idx >= N) of
        true -> nil;
        false -> case (not (xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst) =:= cov)) of
            true -> true;
            false -> xa_gtyp_has_noncov_pos_p(Name, Mode, (Idx + 1), N, Subst)
        end
    end.

%% Non-raising pass of `xa-gtyp-chk-arg-pairs` wrapped in a call-level length transaction: returns
%% `(-1 . dyn')` when every argument fits and the length system commits, else `(i . dyn)` rolled back.
xa_gtyp_arg_pairs_fit(Args, Exps, Dyn, I) ->
    R = xa_gtyp_arg_pairs_fit_loop(Args, Exps, xa_vlu_tx_open(Dyn), I),
    case (al_car(R) < 0) of
        true ->
            Cr = xa_vlu_tx_commit(al_cdr(R)),
            case al_truthy(al_car(Cr)) of
                true -> al_cons(-1, al_cdr(Cr));
                false -> al_cons(0, Dyn)
            end;
        false -> al_cons(al_car(R), Dyn)
    end.

%% Worker of `xa-gtyp-arg-pairs-fit` collecting length equations and gradual absorptions per argument.
xa_gtyp_arg_pairs_fit_loop(Args, Exps, Dyn, I) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Exps =:= nil orelse Exps =:= [])) of
        true -> al_cons(-1, Dyn);
        false ->
            Ta = al_car(Args),
            Tk = al_car(Exps),
            case al_truthy(xa_gtyp_arg_skip_p(Ta, Tk, Dyn)) of
                true ->
                    xa_gtyp_arg_pairs_fit_loop(
                        al_cdr(Args),
                        al_cdr(Exps),
                        case (Ta =:= nil orelse Ta =:= []) of
                            true -> al_cons(xa_vlu_tx_absorb_type(Tk, xa_gtyp_absorb_unk_deep(Tk, al_car(Dyn))), al_cdr(Dyn));
                            false -> Dyn
                        end,
                        (I + 1)
                    );
                false ->
                    Ur = xa_gtyp_compat_one(Ta, Tk, Dyn),
                    case al_truthy(al_car(Ur)) of
                        true -> xa_gtyp_arg_pairs_fit_loop(al_cdr(Args), al_cdr(Exps), al_cdr(Ur), (I + 1));
                        false -> al_cons(I, Dyn)
                    end
            end
    end.

%% Moves the 0-based element `i` of `xs` to the front while keeping all other elements in their original order.
xa_gtyp_nth_front(I, Xs) ->
    xa_gtyp_nth_front_loop(I, Xs, nil).

%% Tail-recursive worker of `xa-gtyp-nth-front`.
xa_gtyp_nth_front_loop(I, Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> xa_rev_prepend(Acc, Xs);
        false -> case (I =< 0) of
            true -> al_cons(al_car(Xs), xa_rev_prepend(Acc, al_cdr(Xs)));
            false -> xa_gtyp_nth_front_loop((I - 1), al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Unifies actual call argument types against expected parameter types during generic checking, raising capability
%% errors on function sub-effect mismatches and type errors on all other mismatches. A gradual `any` argument skips
%% the check unless the parameter makes a definite effect claim (`xa-gtyp-eff-cast-bad-p`), which it never satisfies;
%% the open parameter variables it meets become `any` (`xa-gtyp-absorb-unk-deep`). Arguments unify left to right; when
%% a failing argument's expected type contains an invariant, contravariant, or function parameter (directly or inside
%% `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, `(values ...)`), the call is retried from the
%% original substitution first with the failing argument moved to the front (handling e.g. `(two-s (Sink (? i64)) (Sink i64))`)
%% and then with all non-covariant arguments partitioned first. Under `--strict-types` a successful fit then goes through
%% `xa-gtyp-strict-pid-fix`, so a type variable bound to `(self)` first still takes a later `(pid M)` protocol. Message
%% 18 (`xa-nt-gchk-refined-args`) runs on the original substitution and again on the one the left-to-right fit reaches,
%% so an `any` argument also meets the refined newtype a later argument binds its parameter's variable to.
xa_gtyp_chk_arg_pairs(Hn, Args, Exps, State, Dyn) ->
    R = case al_truthy(xa_nt_gchk_refined_args(Args, Exps, State, Dyn)) of
        true -> xa_gtyp_arg_pairs_fit(Args, Exps, Dyn, 0);
        false -> nil
    end,
    _Nt = xa_nt_gchk_refined_args(Args, Exps, State, al_cdr(R)),
    case (al_car(R) < 0) of
        true -> xa_gtyp_strict_pid_fix(Hn, Args, Exps, State, al_cdr(R));
        false ->
            R2 = case ((al_car(R) > 0) andalso
                al_truthy(xa_gtyp_has_inv_container_p(al_nth(al_car(R), Exps), al_car(al_cdr(R))))) of
                true ->
                    Rf = xa_gtyp_arg_pairs_fit(
                        xa_gtyp_nth_front(al_car(R), Args),
                        xa_gtyp_nth_front(al_car(R), Exps),
                        Dyn,
                        0
                    ),
                    case (al_car(Rf) < 0) of
                        true -> Rf;
                        false ->
                            Part = xa_gtyp_partition_inv_args(Args, Exps, al_car(Dyn), nil, nil, nil, nil),
                            xa_gtyp_arg_pairs_fit(al_car(Part), al_cdr(Part), Dyn, 0)
                    end;
                false -> R
            end,
            case (al_car(R2) < 0) of
                true -> xa_gtyp_strict_pid_fix(Hn, Args, Exps, State, al_cdr(R2));
                false -> xa_gtyp_chk_arg_pairs_raise(Hn, Args, Exps, State, Dyn)
            end
    end.

%% Raising left-to-right pass of `xa-gtyp-chk-arg-pairs`: raises capability errors on function sub-effect
%% mismatches, type errors on argument mismatches (message 18 first, on the substitution the earlier arguments
%% reached), and C4/C5/C6/C7 diagnostics on length transaction failure.
xa_gtyp_chk_arg_pairs_raise(Hn, Args, Exps, State, Dyn) ->
    xa_gtyp_chk_arg_pairs_raise_loop(Hn, Args, Exps, State, xa_vlu_tx_open(Dyn)).

%% Worker of `xa-gtyp-chk-arg-pairs-raise` running inside the opened call length transaction.
xa_gtyp_chk_arg_pairs_raise_loop(Hn, Args, Exps, State, Dyn) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Exps =:= nil orelse Exps =:= [])) of
        true -> xa_vlu_tx_commit_or_raise(Dyn);
        false ->
            Ta = al_car(Args),
            Tk = al_car(Exps),
            case al_truthy(xa_gtyp_arg_skip_p(Ta, Tk, Dyn)) of
                true ->
                    xa_gtyp_chk_arg_pairs_raise_loop(
                        Hn,
                        al_cdr(Args),
                        al_cdr(Exps),
                        State,
                        case (Ta =:= nil orelse Ta =:= []) of
                            true -> al_cons(xa_vlu_tx_absorb_type(Tk, xa_gtyp_absorb_unk_deep(Tk, al_car(Dyn))), al_cdr(Dyn));
                            false -> Dyn
                        end
                    );
                false ->
                    Ur = xa_gtyp_compat_one(Ta, Tk, Dyn),
                    case al_truthy(al_car(Ur)) of
                        true -> xa_gtyp_chk_arg_pairs_raise_loop(Hn, al_cdr(Args), al_cdr(Exps), State, al_cdr(Ur));
                        false ->
                            Da = xa_gtyp_deref(Ta, al_car(Dyn)),
                            Dk = xa_gtyp_deref(Tk, al_car(Dyn)),
                            case ((is_list(Da) andalso Da =/= []) andalso
                                (al_car(Da) =:= "fn") andalso
                                (is_list(Dk) andalso Dk =/= []) andalso
                                (al_car(Dk) =:= "fn") andalso
                                (xa_list_len(al_nth(1, Da)) =:= xa_list_len(al_nth(1, Dk))) andalso
                                (not al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(Da), xa_gtyp_fn_eff(Dk))))) of
                                true -> error(("Capability error in " ++ (al_at(State, 0) ++ (": function effect " ++ (xa_gtyp_fmt_eff(xa_gtyp_fn_eff(Da)) ++ (" exceeds expected " ++ xa_gtyp_fmt_eff(xa_gtyp_fn_eff(Dk))))))));
                                false ->
                                    _Nt = xa_nt_gchk_refined(Ta, Tk, State, Dyn),
                                    _W = xa_gtrec_raise_why(State, Ta, Tk, al_car(Dyn)),
                                    error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected " ++ (xa_gtyp_fmt_eval(Tk, al_car(Dyn), nil) ++ (", got " ++ (xa_gtyp_fmt_eval(Ta, al_car(Dyn), nil) ++ xa_vecn_arg_len_note(Da, Dk, al_car(Dyn)))))))))))
                            end
                    end
            end
    end.

%% Recognizes an unshadowed list/vector literal constructor (`(list ...)`, `(vec ...)`, a quoted proper list or
%% vector, or a `#(...)` literal). The type the checker infers for such an expression lists exactly the element
%% types it is built from, so a heterogeneous one may be checked element by element against its expected type.
xa_gtyp_lit_ctor_expr_p(E, Env, State) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(E)) of
                true ->
                    case is_atom(al_car(E)) of
                        true ->
                            case (not al_null(al_car(E))) of
                                true ->
                                    begin
                                        Hs = string:lowercase(al_str(al_car(E))),
                                        case ((Hs =:= "list") orelse (Hs =:= "vec")) of
                                            true -> xa_gtyp_builtin_head_p(Hs, Env, State);
                                            false -> case (Hs =:= "quote") of
                                                true -> case al_pairp(al_cdr(E)) of
                                                    true ->
                                                        case al_pairp(al_nth(1, E)) of true -> xa_proper_list_p(al_nth(1, E)); false -> nil end;
                                                    false -> nil
                                                end;
                                                false -> case (Hs =:= "__xa_vec_lit") of
                                                    true -> true;
                                                    false -> nil
                                                end
                                            end
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Checks a heterogeneous literal's element types `es` one by one against the element type `u` of its expected
%% immutable `(list u)` / `(vec u)` container, returning `(ok . dyn)`.
xa_gtyp_lit_elems_fit(Es, U, Dyn) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(true, Dyn);
        false ->
            Ur = xa_gtyp_lit_elem_fit(al_car(Es), U, Dyn),
            case al_truthy(al_car(Ur)) of
                true -> xa_gtyp_lit_elems_fit(al_cdr(Es), U, al_cdr(Ur));
                false -> al_cons(nil, Dyn)
            end
    end.

%% One literal element type `te` against the expected element type `u` (`(ok . dyn)`): an element owing a negative
%% effect obligation fits only an element type that owes one too (never `any`, a bare container or a bare `fn`, which
%% would erase it); any other element meets `u` as usual (`xa-gtyp-compat-one`).
xa_gtyp_lit_elem_fit(Te, U, Dyn) ->
    case (al_truthy(xa_gtyp_eff_claim_neg_p(Te, al_car(Dyn))) andalso
        al_null(xa_gtyp_eff_claim_neg_p(U, al_car(Dyn)))) of
        true -> al_cons(nil, Dyn);
        false -> xa_gtyp_compat_one(Te, U, Dyn)
    end.

%% Accepts the list/vector literal `e`, whose inferred heterogeneous type is `ta`, as the expected `(list U)` /
%% `(vec U)` type `tk` of the same constructor when every element fits `U`, so `(list 1 "a")` is a
%% `(list (or i64 str))`. Only a literal qualifies: a bound variable's heterogeneous type may come from a join
%% that kept one branch's element types. Returns `(ok . dyn)`, `ok` nil when the rule does not apply.
xa_gtyp_lit_fit(E, Ta, Tk, Env, State, Dyn) ->
    Da = xa_gtyp_deref(Ta, al_car(Dyn)),
    Dk = xa_gtyp_deref(Tk, al_car(Dyn)),
    case ((is_list(Da) andalso Da =/= []) andalso
        (al_car(Da) =:= "h") andalso
        (not al_null(xa_gtyp_het_elems(Da))) andalso
        (is_list(Dk) andalso Dk =/= []) andalso
        (al_car(Dk) =:= "g") andalso
        (al_nth(1, Da) =:= al_nth(1, Dk)) andalso
        ((al_nth(1, Da) =:= "list") orelse
            ((al_nth(1, Da) =:= "vec") andalso
                (not al_null(xa_gtyp_het_distinct(xa_gtyp_het_elems(Da), al_car(Dyn), nil, 0))))) andalso
        (xa_list_len(al_nth(2, Dk)) =:= 1) andalso
        al_truthy(xa_gtyp_lit_ctor_expr_p(E, Env, State))) of
        true -> xa_gtyp_lit_elems_fit(xa_gtyp_het_elems(Da), al_car(al_nth(2, Dk)), Dyn);
        false -> xa_gtyp_lit_fit_obl_list(E, Da, Dk, Env, State, Dyn)
    end.

%% `xa-gtyp-lit-fit` for a `(list ...)` literal `e` whose inferred type `da` is an element-less heterogeneous list
%% owing obligations (slot 3) against an expected `(list U)` `dk` (xa-gtyp-lit-fit-obl), else `(nil . dyn)`.
xa_gtyp_lit_fit_obl_list(E, Da, Dk, Env, State, Dyn) ->
    case ((is_list(Da) andalso Da =/= []) andalso
        (al_car(Da) =:= "h") andalso
        (al_nth(1, Da) =:= "list") andalso
        al_pairp(xa_gtyp_het_obl(Da)) andalso
        (is_list(Dk) andalso Dk =/= []) andalso
        (al_car(Dk) =:= "g") andalso
        (al_nth(1, Dk) =:= "list") andalso
        (xa_list_len(al_nth(2, Dk)) =:= 1) andalso
        al_truthy(xa_gtyp_lit_ctor_expr_p(E, Env, State)) andalso
        (xa_bi_name(string:lowercase(al_str(al_car(E)))) =:= "list")) of
        true -> xa_gtyp_lit_fit_obl(al_cdr(E), al_car(al_nth(2, Dk)), Env, State, Dyn);
        false -> al_cons(nil, Dyn)
    end.

%% `xa-gtyp-lit-fit` for an element-less `(list e1 ... en)` literal owing obligations (`("h" "list" nil obl)`): the
%% element forms `es` are typed again one by one and each must fit `u`, so a declared `(list (or i64 (fn ...)))`
%% binder keeps the claim of every element. Returns `(ok . dyn)`.
xa_gtyp_lit_fit_obl(Es, U, Env, State, Dyn) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(true, Dyn);
        false ->
            Er = xa_gtyp_eval(al_car(Es), Env, nil, State, Dyn),
            Ur = xa_gtyp_lit_elem_fit(al_car(Er), U, al_cdr(Er)),
            case al_truthy(al_car(Ur)) of
                true -> xa_gtyp_lit_fit_obl(al_cdr(Es), U, Env, State, al_cdr(Ur));
                false -> al_cons(nil, Dyn)
            end
    end.

%% Replaces the type of every list/vector literal argument that `xa-gtyp-lit-fit` accepts with its expected type,
%% so the ordinary argument check that follows sees a fitting container (under `--strict-types` any typed `(pid M)`
%% inside the literal still updates bare-`pid` type variables before replacement and keeps the original literal type
%% when an un-rebound bare `pid` erasure remains so the call check rejects it), and gives an inline `lambda` argument
%% a provisional result variable (`xa-gtyp-lam-arg-provisional`); returns `(arg-types . dyn)`.
xa_gtyp_lit_args(Exprs, Tas, Tks, Env, State, Dyn, Acc) ->
    case (al_null((is_list(Exprs) andalso Exprs =/= [])) orelse
        (Tas =:= nil orelse Tas =:= []) orelse
        (Tks =:= nil orelse Tks =:= [])) of
        true -> al_cons(xa_append_fast(lists:reverse(Acc), Tas), Dyn);
        false ->
            Fr = xa_gtyp_lit_fit(al_car(Exprs), al_car(Tas), al_car(Tks), Env, State, Dyn),
            case al_truthy(al_car(Fr)) of
                true ->
                    Dyn1 = al_cdr(Fr),
                    Dyn2 = case (al_truthy(al_at(State, 10)) andalso
                        al_truthy(xa_gtyp_type_has_typed_pid_p(al_car(Tas), al_car(Dyn1)))) of
                        true ->
                            Rb = xa_gtyp_strict_pid_rebind_loop([al_cons(al_car(Tas), al_car(Tks))], Dyn1, 0, nil),
                            case al_truthy(al_car(Rb)) of
                                true -> al_cdr(Rb);
                                false -> Dyn1
                            end;
                        false -> Dyn1
                    end,
                    KeepOrig = case al_truthy(al_at(State, 10)) of
                        true ->
                            xa_gtyp_strict_pid_bare_erasure_loop([al_cons(al_car(Tas), al_car(Tks))], Dyn2, 0);
                        false -> nil
                    end,
                    xa_gtyp_lit_args(
                        al_cdr(Exprs),
                        al_cdr(Tas),
                        al_cdr(Tks),
                        Env,
                        State,
                        Dyn2,
                        al_cons(case al_truthy(KeepOrig) of
                            true -> al_car(Tas);
                            false -> al_car(Tks)
                        end, Acc)
                    );
                false ->
                    Pr = xa_gtyp_lam_arg_provisional(al_car(Exprs), al_car(Tas), al_car(Tks), Dyn),
                    xa_gtyp_lit_args(
                        al_cdr(Exprs),
                        al_cdr(Tas),
                        al_cdr(Tks),
                        Env,
                        State,
                        al_cdr(Pr),
                        al_cons(al_car(Pr), Acc)
                    )
            end
    end.

%% Gives an inline `lambda` argument `e` without a declared return type, whose body's type is still unknown (`nil`),
%% a fresh result variable while it meets an expected function type `tk` of its arity: `xa-gtyp-refine-lambda-args`
%% re-checks that body against the expected result right after the call's arguments unify, so the provisional `nil`
%% must not absorb the expected result's variables into `any` (`xa-gtyp-absorb-unk-deep`) the way a function value
%% of unknown result type does. Returns `(type . dyn)`.
xa_gtyp_lam_arg_provisional(E, Ta, Tk, Dyn) ->
    Da = xa_gtyp_deref(Ta, al_car(Dyn)),
    Dk = xa_gtyp_unwrap_opt(Tk, al_car(Dyn)),
    case ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (al_str(al_car(E)) =:= "lambda") andalso
        al_pairp(al_cdr(E)) andalso
        al_pairp(al_cdr(al_cdr(E))) andalso
        (is_list(Da) andalso Da =/= []) andalso
        (al_car(Da) =:= "fn") andalso
        al_null(al_nth(2, Da)) andalso
        (is_list(Dk) andalso Dk =/= []) andalso
        (al_car(Dk) =:= "fn") andalso
        (xa_list_len(al_nth(1, E)) =:= xa_list_len(al_nth(1, Dk))) andalso
        al_null(al_nth(2, xa_parse_lambda_hdr(al_cdr(E))))) of
        true ->
            Gid = al_cdr(Dyn),
            [xa_gtyp_mk_fn(al_nth(1, Da), ["uv", Gid], xa_gtyp_fn_eff(Da)) | al_cons(al_car(Dyn), (Gid + 1))];
        false -> al_cons(Ta, Dyn)
    end.

%% Unifies builtin call arguments, skipping unconstrained actuals before consulting the signature table.
%% `symbol-to-string` also accepts the bool and nil singletons alongside symbols, and open unification
%% variables stay unbound against widening numeric supertypes (`int`/`num`) so they are not over-widened.
xa_gtyp_chk_bi_args(Hn, Argc, Args, Idx, State, Dyn) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Dyn;
        false ->
            Ta = al_car(Args),
            Tk = case (Ta =:= nil orelse Ta =:= []) of
                true -> nil;
                false -> xa_gtyp_norm_base(xa_typ_builtin_arg_type(Hn, Argc, Idx))
            end,
            Da = case (Tk =:= nil orelse Tk =:= []) of
                true -> nil;
                false -> xa_gtyp_deref(Ta, al_car(Dyn))
            end,
            case ((Tk =:= nil orelse Tk =:= []) orelse
                (((Tk =:= "int") orelse (Tk =:= "num")) andalso
                    (is_list(Da) andalso Da =/= []) andalso
                    (al_car(Da) =:= "uv")) orelse
                ((Hn =:= "symbol-to-string") andalso
                    (Argc =:= 1) andalso
                    ((Da =:= "bool") orelse (Da =:= "nil")))) of
                true -> xa_gtyp_chk_bi_args(Hn, Argc, al_cdr(Args), (Idx + 1), State, Dyn);
                false ->
                    Ur = xa_gtyp_compat_one(Ta, Tk, Dyn),
                    case al_truthy(al_car(Ur)) of
                        true -> xa_gtyp_chk_bi_args(Hn, Argc, al_cdr(Args), (Idx + 1), State, al_cdr(Ur));
                        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected " ++ (xa_gtyp_fmt_eval(Tk, al_car(Dyn), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Ta, al_car(Dyn), nil)))))))))
                    end
            end
    end.

%% Tests whether a dereferenced type term is any kind of list (`"list"`, `("g" "list" _)`, `("h" "list")`).
xa_gtyp_is_list_like_p(T0) ->
    ((T0 =:= "list") orelse
        ((is_list(T0) andalso T0 =/= []) andalso
            ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "h")) andalso
            (al_nth(1, T0) =:= "list"))).

%% Tests whether a dereferenced type term is any kind of vector (`"vec"`, `("g" "vec"|"tuple" _)`, `("h" "vec" _)`).
xa_gtyp_is_vec_like_p(T0) ->
    ((T0 =:= "vec") orelse
        ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h") andalso (al_nth(1, T0) =:= "vec")) orelse
        ((is_list(T0) andalso T0 =/= []) andalso
            (al_car(T0) =:= "g") andalso
            ((al_nth(1, T0) =:= "vec") orelse (al_nth(1, T0) =:= "tuple")))).

%% Joins a non-empty list of element types under `dyn`, promoting `nil` + `T` to `(? T)`, widening mixed
%% list-of-lists / vec-of-vecs to `"list"` / `"vec"`, keeping typed pids of differing protocols apart as their
%% closed union, and returning `"__het__"` on unrelated concrete conflicts. A kept element type has its bottom slots
%% filled from the other (`xa-gtyp-bot-keep`), and under `--strict-types` (`strict-p`) a typed pid joined with a bare
%% lifecycle-only `pid` keeps its protocol at top level and recursively across nested containers whichever comes first.
xa_gtyp_join_list_loop(Xs, Acc, Hasany, Dyn, StrictP) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            al_cons(case (Hasany =:= ea) of
    true -> ["ea"];
    false -> case al_truthy(Hasany) of
        true -> nil;
        false -> Acc
    end
end, Dyn);
        false ->
            Subst = al_car(Dyn),
            D1 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(Acc, Subst))),
            D2 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(al_car(Xs), Subst))),
            case (D2 =:= "__err__") of
                true -> xa_gtyp_join_list_loop(al_cdr(Xs), D1, Hasany, Dyn, StrictP);
                false -> case (D1 =:= "__err__") of
                    true -> xa_gtyp_join_list_loop(al_cdr(Xs), D2, Hasany, Dyn, StrictP);
                    false -> case al_truthy(xa_gtyp_ea_p(D2)) of
                        true -> xa_gtyp_join_list_loop(al_cdr(Xs), D1, ea, Dyn, StrictP);
                        false -> case al_truthy(xa_gtyp_ea_p(D1)) of
                            true -> xa_gtyp_join_list_loop(al_cdr(Xs), D2, ea, Dyn, StrictP);
                            false -> case (D2 =:= nil orelse D2 =:= []) of
                                true -> xa_gtyp_join_list_loop(
                                    al_cdr(Xs),
                                    D1,
                                    case (Hasany =:= ea) of
                                        true -> ea;
                                        false -> true
                                    end,
                                    Dyn,
                                    StrictP
                                );
                                false -> case (D1 =:= nil orelse D1 =:= []) of
                                    true -> xa_gtyp_join_list_loop(
                                        al_cdr(Xs),
                                        D2,
                                        case (Hasany =:= ea) of
                                            true -> ea;
                                            false -> true
                                        end,
                                        Dyn,
                                        StrictP
                                    );
                                    false -> case al_truthy(xa_gtyp_ja_wash_p(D1, D2, Subst)) of
                                        true -> Jr = xa_gtyp_join2_strict(D1, D2, Dyn, StrictP),
                                        case (al_null(al_car(Jr)) orelse al_truthy(xa_gtyp_ja_p(al_car(Jr)))) of
                                            true -> al_cons("__het__", al_cdr(Jr));
                                            false -> xa_gtyp_join_list_loop(al_cdr(Xs), al_car(Jr), Hasany, al_cdr(Jr), StrictP)
                                        end;
                                        false -> case (al_truthy(xa_gtyp_ja_p(D1)) orelse al_truthy(xa_gtyp_ja_p(D2))) of
                                            true -> xa_gtyp_join_list_loop(al_cdr(Xs), xa_gtyp_mk_ja([D1, D2]), Hasany, Dyn, StrictP);
                                            false -> case ((D1 =:= "nil") andalso (D2 =:= "nil")) of
                                                true -> xa_gtyp_join_list_loop(al_cdr(Xs), "nil", Hasany, Dyn, StrictP);
                                                false -> case (D1 =:= "nil") of
                                                    true -> xa_gtyp_join_list_loop(al_cdr(Xs), xa_gtyp_mk_opt_k(D2, true), Hasany, Dyn, StrictP);
                                                    false -> case (D2 =:= "nil") of
                                                        true -> xa_gtyp_join_list_loop(al_cdr(Xs), xa_gtyp_mk_opt_k(D1, true), Hasany, Dyn, StrictP);
                                                        false -> case ((((is_list(D1) andalso D1 =/= []) andalso (al_car(D1) =:= "uv")) orelse
                                                                ((is_list(D2) andalso D2 =/= []) andalso (al_car(D2) =:= "uv"))) andalso
                                                            (not (D1 =:= D2))) of
                                                            true -> xa_gtyp_join_list_loop(
                                                                al_cdr(Xs),
                                                                D1,
                                                                case (Hasany =:= ea) of
                                                                    true -> ea;
                                                                    false -> true
                                                                end,
                                                                Dyn,
                                                                StrictP
                                                            );
                                                            false -> case (al_truthy(StrictP) andalso al_truthy(xa_gtyp_pid_gradual_pair_p(D1, D2))) of
                                                                true -> xa_gtyp_join_list_loop(al_cdr(Xs), xa_gtyp_pid_strict_join(D1, D2), Hasany, Dyn, StrictP);
                                                                false -> Ur = xa_gtyp_unify_one(D1, D2, Dyn),
                                                                case al_truthy(al_car(Ur)) of
                                                                    true ->
                                                                        Mr = xa_gtyp_strict_pid_merge2(D1, D2, D2, al_cdr(Ur), StrictP),
                                                                        xa_gtyp_join_list_loop(al_cdr(Xs), al_car(Mr), Hasany, al_cdr(Mr), StrictP);
                                                                    false ->
                                                                        Ur2 = xa_gtyp_unify_one(D2, D1, Dyn),
                                                                        case al_truthy(al_car(Ur2)) of
                                                                            true -> Mr_1 = xa_gtyp_strict_pid_merge2(D1, D2, D1, al_cdr(Ur2), StrictP),
                                                                            xa_gtyp_join_list_loop(al_cdr(Xs), al_car(Mr_1), Hasany, al_cdr(Mr_1), StrictP);
                                                                            false -> case (al_truthy(StrictP) andalso
                                                                                al_truthy(xa_gtyp_type_has_typed_pid_p(D1, Subst)) andalso
                                                                                al_truthy(xa_gtyp_type_has_typed_pid_p(D2, Subst))) of
                                                                                true -> Jr_1 = xa_gtyp_join_eval(D1, D2, nil, Dyn, 0, true),
                                                                                case ((not al_null(al_car(Jr_1))) andalso
                                                                                    (not al_truthy(xa_gtyp_ja_p(al_car(Jr_1)))) andalso
                                                                                    al_truthy(xa_gtyp_type_has_typed_pid_p(al_car(Jr_1), al_car(al_cdr(Jr_1))))) of
                                                                                    true -> xa_gtyp_join_list_loop(al_cdr(Xs), al_car(Jr_1), Hasany, al_cdr(Jr_1), StrictP);
                                                                                    false -> case (al_truthy(xa_gtyp_is_list_like_p(D1)) andalso al_truthy(xa_gtyp_is_list_like_p(D2))) of
                                                                                        true -> xa_gtyp_join_list_loop(al_cdr(Xs), "list", Hasany, Dyn, StrictP);
                                                                                        false -> case (al_truthy(xa_gtyp_is_vec_like_p(D1)) andalso al_truthy(xa_gtyp_is_vec_like_p(D2))) of
                                                                                            true -> xa_gtyp_join_list_loop(al_cdr(Xs), "vec", Hasany, Dyn, StrictP);
                                                                                            false -> al_cons("__het__", Dyn)
                                                                                        end
                                                                                    end
                                                                                end;
                                                                                false -> case (al_truthy(xa_gtyp_is_list_like_p(D1)) andalso al_truthy(xa_gtyp_is_list_like_p(D2))) of
                                                                                    true -> xa_gtyp_join_list_loop(al_cdr(Xs), "list", Hasany, Dyn, StrictP);
                                                                                    false -> case (al_truthy(xa_gtyp_is_vec_like_p(D1)) andalso al_truthy(xa_gtyp_is_vec_like_p(D2))) of
                                                                                        true -> xa_gtyp_join_list_loop(al_cdr(Xs), "vec", Hasany, Dyn, StrictP);
                                                                                        false -> case (al_truthy(xa_gtyp_typed_pids_p(D1)) andalso al_truthy(xa_gtyp_typed_pids_p(D2))) of
                                                                                            true -> xa_gtyp_join_list_loop(al_cdr(Xs), xa_gtyp_mk_or_in([D1, D2], Subst), Hasany, Dyn, StrictP);
                                                                                            false -> al_cons("__het__", Dyn)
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

%% Tests whether a dereferenced type is a typed pid `(pid M)`, a closed union of typed pids, or a nullable one
%% (a `nil` element joined first), so a container literal mixing protocols types its elements as their union
%% instead of the gradual heterogeneous `any`.
xa_gtyp_typed_pids_p(D) ->
    case al_truthy(xa_gtyp_or_p(D)) of
        true -> xa_gtyp_typed_pid_all_p(al_nth(1, D));
        false -> case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?") andalso al_pairp(al_cdr(D))) of
            true -> xa_gtyp_typed_pids_p(al_nth(1, D));
            false -> ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "g") andalso (al_nth(1, D) =:= "pid"))
        end
    end.

%% Tests whether every closed-union member is a typed pid `(pid M)`.
xa_gtyp_typed_pid_all_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Ms)) andalso
            (al_car(al_car(Ms)) =:= "g") andalso
            (al_nth(1, al_car(Ms)) =:= "pid")) of
            true -> xa_gtyp_typed_pid_all_p(al_cdr(Ms));
            false -> nil
        end
    end.

%% Entry point joining element types of a container literal into a single element type, `nil`, or `"__het__"`;
%% `strict-p` is the module's `--strict-types` flag (see `xa-gtyp-join-list-loop`).
xa_gtyp_join_list(Xs, Dyn, StrictP) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(nil, Dyn);
        false ->
            D0 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(al_car(Xs), al_car(Dyn)))),
            xa_gtyp_join_list_keep_neg(
                Xs,
                xa_gtyp_join_list_loop(
                    al_cdr(Xs),
                    D0,
                    case al_truthy(xa_gtyp_ea_p(D0)) of
                        true -> ea;
                        false -> case (D0 =:= nil orelse D0 =:= []) of
                            true -> true;
                            false -> nil
                        end
                    end,
                    Dyn,
                    StrictP
                )
            )
    end.

%% Join answer `jr` of the element types `xs`, made `"__het__"` when an element owes a negative effect obligation the
%% joined type no longer owes (an `any` sibling, or two list-like or vec-like elements widened to a bare container),
%% so the literal keeps each element's type (`xa-gtyp-mk-het-list` collects the obligation, a vector its slots).
xa_gtyp_join_list_keep_neg(Xs, Jr) ->
    R = al_car(Jr),
    Subst = al_car(al_cdr(Jr)),
    case ((R =:= "__het__") orelse
        (R =:= "__err__") orelse
        al_truthy(xa_gtyp_eff_claim_neg_p(R, Subst)) orelse
        al_null(xa_gtyp_any_neg_p(Xs, Subst))) of
        true -> Jr;
        false -> al_cons("__het__", al_cdr(Jr))
    end.

%% Infers the container type of an untagged `(vec ...)` call from its element types (`("g" "vec" (T) arg_vals)`
%% or `("h" "vec" arg_vals)`), preserving per-slot literal types for fixed-arity `(tuple ...)` checking; `strict-p`
%% is the `--strict-types` flag of the element join.
xa_gtyp_eval_vec_elems(ArgVals, Dyn, StrictP) ->
    case (ArgVals =:= nil orelse ArgVals =:= []) of
        true ->
            Gid = al_cdr(Dyn),
            [["g", "vec", [["uv", Gid]], empty] | al_cons(al_car(Dyn), (Gid + 1))];
        false ->
            Jr = xa_gtyp_join_list(ArgVals, Dyn, StrictP),
            Jt = al_car(Jr),
            Dyn1 = al_cdr(Jr),
            case (Jt =:= "__het__") of
                true -> al_cons(["h", "vec", ArgVals], Dyn1);
                false -> case (Jt =:= "__err__") of
                    true -> Gid_1 = al_cdr(Dyn1),
                    [["g", "vec", [["uv", Gid_1]], ArgVals] | al_cons(al_car(Dyn1), (Gid_1 + 1))];
                    false -> case (Jt =:= nil orelse Jt =:= []) of
                        true -> al_cons(["g", "vec", [nil], ArgVals], Dyn1);
                        false -> al_cons(["g", "vec", [Jt], ArgVals], Dyn1)
                    end
                end
            end
    end.

%% Replaces any unbound unification variables `("uv" ...)` left after constructor argument unification with
%% `nil` (`any`) while preserving phantom bottom `"__err__"` slots (e.g. `None`) and concrete types.
xa_gtyp_erase_unbound_uvs(Uvs, Subst, Acc) ->
    case (Uvs =:= nil orelse Uvs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = xa_gtyp_deref(al_car(Uvs), Subst),
            xa_gtyp_erase_unbound_uvs(
                al_cdr(Uvs),
                Subst,
                al_cons(case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "uv")) of
                    true -> nil;
                    false -> D
                end, Acc)
            )
    end.

%% Checks element-wise whether a candidate `(vec tag ...)` argument type list statically satisfies expected
%% field types without throwing on mismatch; returns `(ok . updated-dyn)`.
xa_gtyp_vec_fields_fit_loop(Vals, Exps, Dyn) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> al_cons(true, Dyn);
        false ->
            Subst = al_car(Dyn),
            Da = xa_gtyp_deref(al_car(Vals), Subst),
            Dk = xa_gtyp_deref(al_car(Exps), Subst),
            case ((Dk =:= nil orelse Dk =:= []) orelse (Dk =:= "bool")) of
                true -> xa_gtyp_vec_fields_fit_loop(al_cdr(Vals), al_cdr(Exps), Dyn);
                false -> case ((is_list(Dk) andalso Dk =/= []) andalso (al_car(Dk) =:= "uv")) of
                    true -> case (Da =:= nil orelse Da =:= []) of
                        true ->
                            xa_gtyp_vec_fields_fit_loop(
                                al_cdr(Vals),
                                al_cdr(Exps),
                                al_cons(xa_gtyp_absorb_unk_deep(Dk, Subst), al_cdr(Dyn))
                            );
                        false ->
                            Ur = xa_gtyp_unify_one(Da, Dk, Dyn),
                            case al_truthy(al_car(Ur)) of
                                true -> xa_gtyp_vec_fields_fit_loop(al_cdr(Vals), al_cdr(Exps), al_cdr(Ur));
                                false -> al_cons(nil, Dyn)
                            end
                    end;
                    false -> case ((Da =:= nil orelse Da =:= []) orelse (Da =:= "__err__")) of
                        true -> al_cons(nil, Dyn);
                        false -> case (is_list(Dk) andalso is_list(Da) andalso (not (Dk =:= Da))) of
                            true -> al_cons(nil, Dyn);
                            false -> Ur_1 = xa_gtyp_compat_one(Da, Dk, Dyn),
                            case al_truthy(al_car(Ur_1)) of
                                true -> xa_gtyp_vec_fields_fit_loop(al_cdr(Vals), al_cdr(Exps), al_cdr(Ur_1));
                                false -> al_cons(nil, Dyn)
                            end
                        end
                    end
                end
            end
    end.

%% Verifies length parity and element-wise static type fit for a candidate struct/ADT `(vec ...)` call.
xa_gtyp_vec_fields_fit_p(Vals, Exps, Dyn) ->
    case (not (xa_list_len(Vals) =:= xa_list_len(Exps))) of
        true -> al_cons(nil, Dyn);
        false -> xa_gtyp_vec_fields_fit_loop(Vals, Exps, Dyn)
    end.

%% Infers struct/ADT/`pvec` types for `(vec tag ...)` and raw struct constructors only when arity, layout,
%% and every element statically fit declared field types; otherwise infers untagged vector element types.
xa_gtyp_eval_vec(Hn, ArgsOrig, ArgVals, State, Dyn) ->
    St0 = al_at(State, 3),
    Fb = case (Hn =:= "vec") of
        true -> "vec";
        false -> nil
    end,
    case ((is_list(ArgsOrig) andalso ArgsOrig =/= []) andalso
        al_pairp(al_car(ArgsOrig)) andalso
        is_atom(al_car(al_car(ArgsOrig))) andalso
        (al_str(al_car(al_car(ArgsOrig))) =:= "quote") andalso
        al_pairp(al_cdr(al_car(ArgsOrig))) andalso
        al_null(al_cdr(al_cdr(al_car(ArgsOrig)))) andalso
        is_atom(al_nth(1, al_car(ArgsOrig)))) of
        true -> Qs = string:lowercase(al_str(al_nth(1, al_car(ArgsOrig)))),
        case ((Qs =:= "__pvec") andalso (Hn =:= "vec") andalso (xa_list_len(ArgsOrig) =:= 5)) of
            true -> al_cons("pvec", Dyn);
            false -> case ((al_len(Qs) >= 10) andalso (al_sub(Qs, 0, 9) =:= "__struct_")) of
                true -> Sname = al_sub(Qs, 9, al_len(Qs)),
                St = ("struct:" ++ Sname),
                Rec = xa_sb_get_val(St, St0),
                Tm = xa_sb_get_val((" ?typmeta:" ++ Sname), St0),
                case ((Rec =:= nil orelse Rec =:= []) orelse (al_car(Rec) < 0) orelse (Tm =:= nil orelse Tm =:= [])) of
                    true ->
                        case (Hn =:= "vec") of
                            true -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10));
                            false -> al_cons(nil, Dyn)
                        end;
                    false ->
                        Nt = al_nth(0, Tm),
                        Isgen = (Nt > 0),
                        Israwf64 = case (Isgen =:= nil orelse Isgen =:= []) of
                            true ->
                                xa_typ_all_f64_fields_p(al_cdr(Rec));
                            false -> nil
                        end,
                        Israwi64 = case (Israwf64 =:= nil orelse Israwf64 =:= []) of
                            true ->
                                case (Isgen =:= nil orelse Isgen =:= []) of
                                    true ->
                                        xa_typ_all_i64_fields_p(al_cdr(Rec));
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        Repok = case (Hn =:= "vec") of
                            true -> ((Israwf64 =:= nil orelse Israwf64 =:= []) andalso (Israwi64 =:= nil orelse Israwi64 =:= []));
                            false -> case (Hn =:= "__xa_raw_f64_struct") of
                                true -> Israwf64;
                                false -> Israwi64
                            end
                        end,
                        case (Repok =:= nil orelse Repok =:= []) of
                            true -> case (Hn =:= "vec") of
                                true -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10));
                                false -> al_cons(nil, Dyn)
                            end;
                            false -> case (Isgen =:= nil orelse Isgen =:= []) of
                                true -> Exps = xa_gtyp_raw_list(al_nth(2, Tm), nil, St0, nil),
                                Fit = xa_gtyp_vec_fields_fit_p(al_cdr(ArgVals), Exps, Dyn),
                                case al_truthy(al_car(Fit)) of
                                    true -> al_cons(St, al_cdr(Fit));
                                    false -> case (Hn =:= "vec") of
                                        true -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10));
                                        false -> al_cons(nil, Dyn)
                                    end
                                end;
                                false -> Tps = al_nth(1, Tm),
                                Fr = xa_gtyp_fresh_from_list(Tps, nil, al_cdr(Dyn)),
                                Tmap1 = al_car(Fr),
                                Dyn1 = al_cons(al_car(Dyn), al_cdr(Fr)),
                                Uvs = xa_gtyp_uvs_from_tmap(Tps, xa_gtyp_variant_tmap(Tps, al_nth(2, Tm), Tmap1), nil),
                                Exps_1 = xa_gtyp_raw_list(al_nth(2, Tm), Tmap1, St0, nil),
                                Fit0 = xa_gtyp_vec_fields_fit_p(al_cdr(ArgVals), Exps_1, Dyn1),
                                Fit_1 = case (al_truthy(al_car(Fit0)) andalso
                                    al_truthy(al_at(State, 10)) andalso
                                    al_truthy(xa_gtyp_any_typed_pid_p(al_cdr(ArgVals), al_car(al_cdr(Fit0))))) of
                                    true ->
                                        Rb = xa_gtyp_strict_pid_rebind_loop(
                                            lists:reverse(xa_gtyp_push_pairs(al_cdr(ArgVals), Exps_1, nil)),
                                            al_cdr(Fit0),
                                            0,
                                            nil
                                        ),
                                        case al_truthy(al_car(Rb)) of
                                            true -> xa_gtyp_vec_fields_fit_p(al_cdr(ArgVals), Exps_1, al_cdr(Rb));
                                            false -> Fit0
                                        end;
                                    false -> Fit0
                                end,
                                case al_truthy(al_car(Fit_1)) of
                                    true -> Dyn2 = al_cdr(Fit_1),
                                    Euvs = xa_gtyp_erase_unbound_uvs(Uvs, al_car(Dyn2), nil),
                                    al_cons(xa_gtyp_resolve_eval(["g", Sname, Euvs], al_car(Dyn2), nil), Dyn2);
                                    false -> case (Hn =:= "vec") of
                                        true -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10));
                                        false -> al_cons(nil, Dyn)
                                    end
                                end
                            end
                        end
                end;
                false -> case (Hn =:= "vec") of
                    true -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10));
                    false -> al_cons(nil, Dyn)
                end
            end
        end;
        false -> case ((Hn =:= "vec") andalso
            (is_list(ArgsOrig) andalso ArgsOrig =/= []) andalso
            is_number(al_car(ArgsOrig))) of
            true -> Tagk = al_car(ArgsOrig),
            Dstr = xa_sb_get_val(("datatag:" ++ al_str(Tagk)), St0),
            case (Dstr =:= nil orelse Dstr =:= []) of
                true -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10));
                false ->
                    Tname = al_sub(Dstr, 7, al_len(Dstr)),
                    Dhit = xa_sb_get_val(("data:" ++ Tname), St0),
                    Tm_1 = xa_sb_get_val((" ?typmeta:" ++ Tname), St0),
                    case ((Dhit =:= nil orelse Dhit =:= []) orelse (Tm_1 =:= nil orelse Tm_1 =:= [])) of
                        true -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10));
                        false ->
                            Base = al_car(Dhit),
                            Vmeta = al_nth(1, Dhit),
                            Idx = (Tagk - Base),
                            Rawvars = al_nth(2, Tm_1),
                            case ((Idx < 0) orelse (Idx >= xa_list_len(Vmeta)) orelse (Idx >= xa_list_len(Rawvars))) of
                                true -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10));
                                false ->
                                    Nt_1 = al_nth(0, Tm_1),
                                    case (Nt_1 =< 0) of
                                        true ->
                                            Exps_2 = xa_gtyp_raw_list(al_cdr(al_nth(Idx, Rawvars)), nil, St0, nil),
                                            Fit_2 = xa_gtyp_vec_fields_fit_p(al_cdr(ArgVals), Exps_2, Dyn),
                                            case al_truthy(al_car(Fit_2)) of
                                                true -> al_cons(Dstr, al_cdr(Fit_2));
                                                false -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10))
                                            end;
                                        false ->
                                            Tps_1 = al_nth(1, Tm_1),
                                            Fr_1 = xa_gtyp_fresh_from_list(Tps_1, nil, al_cdr(Dyn)),
                                            Tmap1_1 = al_car(Fr_1),
                                            Dyn1_1 = al_cons(al_car(Dyn), al_cdr(Fr_1)),
                                            Fields = al_cdr(al_nth(Idx, Rawvars)),
                                            Uvs_1 = xa_gtyp_uvs_from_tmap(Tps_1, xa_gtyp_variant_tmap(Tps_1, Fields, Tmap1_1), nil),
                                            Exps_3 = xa_gtyp_raw_list(Fields, Tmap1_1, St0, nil),
                                            Fit0_1 = xa_gtyp_vec_fields_fit_p(al_cdr(ArgVals), Exps_3, Dyn1_1),
                                            Fit_3 = case (al_truthy(al_car(Fit0_1)) andalso
                                                al_truthy(al_at(State, 10)) andalso
                                                al_truthy(xa_gtyp_any_typed_pid_p(al_cdr(ArgVals), al_car(al_cdr(Fit0_1))))) of
                                                true ->
                                                    Rb_1 = xa_gtyp_strict_pid_rebind_loop(
                                                        lists:reverse(xa_gtyp_push_pairs(al_cdr(ArgVals), Exps_3, nil)),
                                                        al_cdr(Fit0_1),
                                                        0,
                                                        nil
                                                    ),
                                                    case al_truthy(al_car(Rb_1)) of
                                                        true -> xa_gtyp_vec_fields_fit_p(al_cdr(ArgVals), Exps_3, al_cdr(Rb_1));
                                                        false -> Fit0_1
                                                    end;
                                                false -> Fit0_1
                                            end,
                                            case al_truthy(al_car(Fit_3)) of
                                                true ->
                                                    Dyn2_1 = al_cdr(Fit_3),
                                                    Euvs_1 = xa_gtyp_erase_unbound_uvs(Uvs_1, al_car(Dyn2_1), nil),
                                                    al_cons(xa_gtyp_resolve_eval(["g", Tname, Euvs_1], al_car(Dyn2_1), nil), Dyn2_1);
                                                false -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10))
                                            end
                                    end
                            end
                    end
            end;
            false -> case (Hn =:= "vec") of
                true -> xa_gtyp_eval_vec_elems(ArgVals, Dyn, al_at(State, 10));
                false -> al_cons(Fb, Dyn)
            end
        end
    end.

%% Returns the element type (`"i64"` or `"f64"`) for `at`/`vec-ref` on primitive indexable types
%% (`str`, `slice`, and packed typed vectors), `("ja" slots)` for dynamic reads of heterogeneous vector literals,
%% or `nil` otherwise.
xa_gtyp_eval_vecref_prim(T0, Dyn) ->
    case (is_list(T0) andalso
        ((T0 =:= "str") orelse
            (T0 =:= "slice") orelse
            (T0 =:= "i64-vec") orelse
            (T0 =:= "i32-vec") orelse
            (T0 =:= "u8-vec"))) of
        true -> al_cons("i64", Dyn);
        false -> case ((T0 =:= "f64-vec") orelse (T0 =:= "f32-vec")) of
            true -> al_cons("f64", Dyn);
            false -> case ((is_list(T0) andalso T0 =/= []) andalso
                (al_car(T0) =:= "h") andalso
                (al_nth(1, T0) =:= "vec") andalso
                al_pairp(xa_nth_safe(2, T0))) of
                true -> al_cons(xa_gtyp_mk_ja(xa_gtyp_resolve_list(al_nth(2, T0), al_car(Dyn), nil)), Dyn);
                false -> al_cons(nil, Dyn)
            end
        end
    end.

%% Merges one key or value slot `t0` into an inferred map builder slot `m0`, preserving join-synthesized `"ja"`
%% provenance on an empty builder's open variable and closing any `"ja"`-vs-negative-obligation slot via join.
% local
xa_gtyp_put_inferred_slot(T0, M0, Dyn, StrictP) ->
    Subst = al_car(Dyn),
    Dm = xa_gtyp_deref_raw(M0, Subst),
    case (M0 =:= "__het__") of
        true -> al_cons("__het__", Dyn);
        false -> case (al_truthy(xa_gtyp_open_uv_p(Dm)) andalso
            (al_truthy(xa_gtyp_ja_p(T0)) orelse al_truthy(xa_gtyp_ea_p(T0)))) of
            true -> [T0 | al_cons(xa_avl_put(xa_gtyp_uv_key(al_nth(1, Dm)), T0, Subst), al_cdr(Dyn))];
            false -> case al_truthy(xa_gtyp_ja_wash_p(T0, M0, Subst)) of
                true -> Jr = xa_gtyp_join2_strict(T0, M0, Dyn, true),
                case (al_null(al_car(Jr)) orelse al_truthy(xa_gtyp_ja_p(al_car(Jr)))) of
                    true -> al_cons("__het__", al_cdr(Jr));
                    false -> Jr
                end;
                false -> Ur = xa_gtyp_unify_one(T0, M0, Dyn),
                case al_truthy(al_car(Ur)) of
                    true -> xa_gtyp_strict_pid_merge2(T0, M0, M0, al_cdr(Ur), StrictP);
                    false ->
                        Jr_1 = xa_gtyp_join2_strict(T0, M0, Dyn, true),
                        case (al_null(al_car(Jr_1)) orelse al_truthy(xa_gtyp_ja_p(al_car(Jr_1)))) of
                            true -> al_cons("__het__", al_cdr(Jr_1));
                            false -> Jr_1
                        end
                end
            end
        end
    end.

%% Widens an inferred map-literal builder `("m" "map" (K V))` on `put`/`map-put`, promoting `nil` + `T` to `(? T)`,
%% preserving typed `(pid M)` protocols recursively under `--strict-types` (`strict-p`), and marking concrete
%% mismatches as `"__het__"` so heterogeneous option maps remain valid as `map` / `(map K any)`.
xa_gtyp_put_inferred_map(Margs, Tk0, Tv0, Dyn, StrictP) ->
    Tk = xa_sym_widen_deep(xa_gtyp_deref_raw(Tk0, al_car(Dyn))),
    Tv = xa_sym_widen_deep(xa_gtyp_deref_raw(Tv0, al_car(Dyn))),
    Rk = xa_gtyp_put_inferred_slot(Tk, al_nth(0, Margs), Dyn, StrictP),
    Nk = al_car(Rk),
    Dyn1 = al_cdr(Rk),
    Rv = xa_gtyp_put_inferred_slot(Tv, al_nth(1, Margs), Dyn1, StrictP),
    Nv = al_car(Rv),
    Dyn2 = al_cdr(Rv),
    al_cons(xa_gtyp_resolve_eval(["m", "map", [Nk, Nv]], al_car(Dyn2), nil), Dyn2).

%% Tests whether a dereferenced type term is bare `"pvec"` or parameterized `("g" "pvec" ...)`.
xa_gtyp_is_pvec_type_p(T0) ->
    ((T0 =:= "pvec") orelse
        ((is_list(T0) andalso T0 =/= []) andalso
            (al_car(T0) =:= "g") andalso
            (al_nth(1, T0) =:= "pvec"))).

%% Tests whether a base type string names a packed flat vector (`i64-vec`, `f64-vec`, `f32-vec`, `i32-vec`, `u8-vec`).
xa_gtyp_packed_vec_str_p(T0) ->
    case is_list(T0) of
        true ->
            xa_str_in(T0, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec");
        false -> nil
    end.

%% Tests whether a base type string names a non-container scalar type rejected by `vec-set`/`put`.
xa_gtyp_scalar_str_p(T0) ->
    case is_list(T0) of
        true ->
            case xa_sym_lit_p(T0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_str_in(
                        T0,
                        "i64",
                        "f64",
                        "bool",
                        "str",
                        "sym",
                        "slice",
                        "strbuf",
                        "ext-bytes",
                        "mut-bytes",
                        "pid",
                        "fn",
                        "future",
                        "nil"
                    )
            end;
        false -> nil
    end.

%% Length of a literal list argument (`(list e ...)`, `'(e ...)`, `nil`) written at a call site, or `nil`
%% when the argument is anything else or `list` is shadowed by a local or user definition.
xa_gtyp_lit_list_len(X, Env, State) ->
    case (X =:= nil orelse X =:= []) of
        true -> 0;
        false -> case (X =:= [quote, nil]) of
            true -> 0;
            false -> case al_null((is_list(X) andalso X =/= [])) of
                true -> nil;
                false -> case (is_atom(al_car(X)) andalso
                    (al_str(al_car(X)) =:= "quote") andalso
                    (xa_list_len(al_cdr(X)) =:= 1)) of
                    true -> Q = al_nth(1, X),
                    case ((is_list(Q) andalso Q =/= []) andalso al_truthy(xa_proper_list_p(Q))) of
                        true -> xa_list_len(Q);
                        false -> nil
                    end;
                    false -> case (is_atom(al_car(X)) andalso
                        al_truthy(xa_proper_list_p(X)) andalso
                        (xa_bi_name(al_str(al_car(X))) =:= "list") andalso
                        al_truthy(xa_gtyp_unshadowed_bi_p(al_str(al_car(X)), Env, State))) of
                        true -> xa_list_len(al_cdr(X));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Explicit-stack test for effect information anywhere inside an instantiated type term: a function type
%% carrying a non-empty effect annotation, or a bare effect argument. Only such a slot needs the precise
%% closed union below; every other slot keeps the gradual `any` the checker already produced, so inference
%% elsewhere is untouched.
xa_gtyp_type_has_eff_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            T0 = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(T0) andalso T0 =/= [])) of
                true -> xa_gtyp_type_has_eff_p(Rem);
                false -> case (al_car(T0) =:= "eff") of
                    true -> true;
                    false -> case ((al_car(T0) =:= "fn") andalso al_truthy(xa_gtyp_eff_nonempty_p(xa_gtyp_fn_eff(T0)))) of
                        true -> true;
                        false -> xa_gtyp_type_has_eff_p([al_car(T0) | al_cons(al_cdr(T0), Rem)])
                    end
                end
            end
    end.

%% Reports whether a parsed `("eff" mask evars)` record constrains anything at all (a capability bit or an
%% effect variable); `!pure` and a missing annotation both constrain nothing.
xa_gtyp_eff_nonempty_p(Ef) ->
    ((is_list(Ef) andalso Ef =/= []) andalso
        ((not (al_nth(1, Ef) =:= 0)) orelse al_pairp(al_nth(2, Ef)))).

%% Slot-`idx` raw field type of every ADT variant, instantiated under `tmap`; `nil` when any variant lacks
%% that slot, because then the read says nothing at all about the value.
xa_gtyp_adt_slot_types(Vars, Idx, Tmap, St0, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_pairp(al_car(Vars))) of
            true -> nil;
            false -> case (xa_list_len(al_cdr(al_car(Vars))) < Idx) of
                true -> nil;
                false -> xa_gtyp_adt_slot_types(
                    al_cdr(Vars),
                    Idx,
                    Tmap,
                    St0,
                    al_cons(xa_gtyp_raw_eval(al_nth((Idx - 1), al_cdr(al_car(Vars))), Tmap, St0, nil), Acc)
                )
            end
        end
    end.

%% Type of `(at adt idx)` when the variant is not statically known: the closed union of that slot across
%% every variant, so a callback read out of an effect-parameterized ADT keeps its effect instead of
%% decaying to gradual `any` and smuggling the capability past the checker. Slots that carry no effect at
%% all stay `any`, exactly as before, because `match` already refines them far more precisely.
xa_gtyp_adt_slot_type(Vars, Idx, Tmap, St0) ->
    Ts = xa_gtyp_adt_slot_types(Vars, Idx, Tmap, St0, nil),
    case ((Ts =:= nil orelse Ts =:= []) orelse al_null(xa_gtyp_type_has_eff_p(Ts))) of
        true -> nil;
        false -> xa_gtyp_mk_or(Ts)
    end.

%% Tests whether a dereferenced type can never hold a flat vector, tuple, struct or ADT value (the only values the
%% runtime `vec-len` accepts), so the call is rejected statically; unknown and rigid types stay gradual.
xa_gtyp_nonvec_known_p(T0) ->
    case is_list(T0) of
        true -> (not ((T0 =:= "vec") orelse
    (T0 =:= "__err__") orelse
    (T0 =:= "__het__") orelse
    al_truthy(xa_typ_is_struct_p(T0))));
        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
            true -> true;
            false -> case ((is_list(T0) andalso T0 =/= []) andalso ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m"))) of
                true -> xa_str_in(al_nth(1, T0), "list", "pair", "map", "pvec", "future", "pid");
                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h")) of
                    true -> (not (al_nth(1, T0) =:= "vec"));
                    false -> case al_truthy(xa_gtyp_vn_p(T0)) of
                        true -> (not (al_nth(1, T0) =:= "vec"));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Tests whether a dereferenced type (or a nullable type's payload) is a scalar, function, future or pid, or a closed
%% union with such a member, which the runtime `len` may reject; strings, slices, lists, maps, vectors and packed
%% vectors stay legal.
xa_gtyp_nolen_known_p(T0) ->
    case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
        true -> xa_gtyp_nolen_known_p(al_nth(1, T0));
        false -> case is_list(T0) of
            true -> xa_str_in(
                T0,
                "i64",
                "f64",
                "bool",
                "sym",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "pid",
                "fn",
                "future"
            );
            false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
                true -> true;
                false -> case ((is_list(T0) andalso T0 =/= []) andalso ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m"))) of
                    true -> xa_str_in(al_nth(1, T0), "future", "pid");
                    false -> case al_truthy(xa_gtyp_or_p(T0)) of
                        true -> xa_gtyp_or_non_len_p(al_nth(1, T0));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Tests whether a dereferenced type is a scalar, function, future, pid or map, or a closed union with a member the
%% runtime `at` never indexes (see `xa-gtyp-or-non-idx-p`); strings, slices, lists, pairs, vectors and packed
%% vectors stay legal.
xa_gtyp_noidx_known_p(T0) ->
    case is_list(T0) of
        true -> xa_str_in(
            T0,
            "i64",
            "f64",
            "bool",
            "sym",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "fn",
            "future",
            "map"
        );
        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
            true -> true;
            false -> case ((is_list(T0) andalso T0 =/= []) andalso ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m"))) of
                true -> xa_str_in(al_nth(1, T0), "map", "future", "pid");
                false -> case al_truthy(xa_gtyp_or_p(T0)) of
                    true -> xa_gtyp_or_non_idx_p(al_nth(1, T0));
                    false -> nil
                end
            end
        end
    end.

%% Tests whether the module runs full generic checking (`--strict-types` or any parameterized annotation), where a
%% builtin argument of a statically known wrong kind is rejected instead of left to the runtime check; untyped
%% modules stay gradual even when inference derives a precise type.
xa_gtyp_gen_ctx_p(State) ->
    (not al_null(xa_sb_has_p(" ?has_gen", al_at(State, 3)))).

%% Infers element/field types of `vec-ref`/`at`, handling `(tuple T1 ... TN)` constant-index bounds and slot types,
%% rejecting nullable `(? T)` and `pvec` (and non-vec targets on `vec-ref`), plus structs/ADTs/containers.
xa_gtyp_eval_vecref(Hn, ArgsOrig, ArgVals, Env, State, Dyn) ->
    St0 = al_at(State, 3),
    Arg0 = al_car(ArgsOrig),
    Idx = al_nth(1, ArgsOrig),
    T0 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
    _Dop = xa_trdyn_opaque_chk(Hn, T0, State),
    case (T0 =:= "__err__") of
        true -> al_cons("__err__", Dyn);
        false -> case al_truthy(xa_gtyp_is_pvec_type_p(T0)) of
            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" does not support pvec (use pvec-ref), got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))));
            false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected non-nullable container, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))));
                false -> case al_truthy(xa_gtyp_vn_p(T0)) of
                    true -> case ((Hn =:= "vec-ref") andalso al_null((al_nth(1, T0) =:= "vec"))) of
                        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-ref expected vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))));
                        false ->
                            Dyn1 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                            _B = xa_gtyp_chk_vecn_idx(
                                Hn,
                                case al_truthy(xa_gtyp_vn_inferred_p(T0)) of
                                    true -> nil;
                                    false -> Idx
                                end,
                                al_nth(3, T0),
                                State
                            ),
                            al_cons(xa_gtyp_resolve_eval(al_nth(2, T0), al_car(Dyn1), nil), Dyn1)
                    end;
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso
                        (al_car(T0) =:= "g") andalso
                        (al_nth(1, T0) =:= "tuple")) of
                        true -> xa_gtyp_eval_vecref_tuple(Hn, Idx, al_nth(2, T0), ArgVals, State, Dyn);
                        false -> case ((is_list(T0) andalso T0 =/= []) andalso
                            (al_car(T0) =:= "g") andalso
                            (xa_list_len(al_nth(2, T0)) =:= 1) andalso
                            (al_nth(1, T0) =:= "vec")) of
                            true -> Dyn1_1 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                            al_cons(xa_gtyp_resolve_eval(al_car(al_nth(2, T0)), al_car(Dyn1_1), nil), Dyn1_1);
                            false -> case ((is_list(T0) andalso T0 =/= []) andalso
                                (al_car(T0) =:= "g") andalso
                                (xa_list_len(al_nth(2, T0)) =:= 1) andalso
                                (al_nth(1, T0) =:= "list")) of
                                true -> case (Hn =:= "at") of
                                    true ->
                                        Dyn1_2 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                        al_cons(xa_gtyp_resolve_eval(al_car(al_nth(2, T0)), al_car(Dyn1_2), nil), Dyn1_2);
                                    false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-ref expected vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))
                                end;
                                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h")) of
                                    true -> case ((al_nth(1, T0) =:= "vec") orelse ((Hn =:= "at") andalso (al_nth(1, T0) =:= "list"))) of
                                        true ->
                                            Dyn1_3 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                            Lits = xa_nth_safe(2, T0),
                                            xa_gtyp_vecref_neg_chk(
                                                Hn,
                                                T0,
                                                Idx,
                                                State,
                                                case ((al_nth(1, T0) =:= "vec") andalso
                                                    (is_list(Lits) andalso Lits =/= []) andalso
                                                    is_number(Idx) andalso
                                                    (not is_float(Idx))) of
                                                    true ->
                                                        N = xa_list_len(Lits),
                                                        Ridx = case (Idx < 0) of
                                                            true -> (N + Idx);
                                                            false -> Idx
                                                        end,
                                                        case ((Ridx >= 0) andalso (Ridx < N)) of
                                                            true -> al_cons(xa_gtyp_resolve_eval(al_nth(Ridx, Lits), al_car(Dyn1_3), nil), Dyn1_3);
                                                            false -> al_cons(nil, Dyn1_3)
                                                        end;
                                                    false -> xa_gtyp_vecref_het_dyn(Lits, State, Dyn1_3)
                                                end
                                            );
                                        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))))
                                    end;
                                    false -> case ((Hn =:= "at") andalso (T0 =:= "nil")) of
                                        true -> Dyn1_4 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                        al_cons("nil", Dyn1_4);
                                        false -> case (T0 =:= "vec") of
                                            true -> Dyn1_5 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                            xa_gtyp_vecref_neg_chk(Hn, T0, Idx, State, al_cons(nil, Dyn1_5));
                                            false -> case al_truthy(xa_gtyp_vec_tp_p(T0)) of
                                                true -> Dyn1_6 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                                xa_gtyp_vecref_neg_chk(
                                                    Hn,
                                                    T0,
                                                    Idx,
                                                    State,
                                                    al_cons(case al_truthy(al_at(State, 10)) of
                                                        true -> xa_gtyp_tp_elem(T0, "#e");
                                                        false -> nil
                                                    end, Dyn1_6)
                                                );
                                                false -> case (is_list(xa_gtyp_tp_ref_kind(T0)) andalso
                                                    al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(T0)))) of
                                                    true -> Dyn1_7 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                                    Rk = xa_gtyp_tp_ref_kind(T0),
                                                    case (is_number(Idx) andalso (Idx >= 1)) of
                                                        true ->
                                                            Tm = xa_sb_get_val((" ?typmeta:" ++ al_sub(Rk, 7, al_len(Rk))), St0),
                                                            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                                                                al_null(al_nth(3, Tm)) andalso
                                                                (Idx =< xa_list_len(al_nth(2, Tm)))) of
                                                                true -> al_cons(xa_gtyp_raw_eval(al_nth((Idx - 1), al_nth(2, Tm)), xa_gtyp_tm_own_tmap(Tm), St0, nil), Dyn1_7);
                                                                false -> al_cons(xa_gtyp_norm_base(xa_typ_st_field(Rk, Idx, St0)), Dyn1_7)
                                                            end;
                                                        false ->
                                                            xa_gtyp_vecref_neg_chk(
                                                                Hn,
                                                                T0,
                                                                Idx,
                                                                State,
                                                                al_cons(case al_truthy(al_at(State, 10)) of
                                                                    true -> xa_gtyp_tp_elem(T0, "#e");
                                                                    false -> nil
                                                                end, Dyn1_7)
                                                            )
                                                    end;
                                                    false -> case ((Hn =:= "at") andalso (xa_gtyp_tp_ref_kind(T0) =:= "pair")) of
                                                        true -> Dyn1_8 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                                        xa_gtyp_vecref_neg_chk(
                                                            Hn,
                                                            T0,
                                                            Idx,
                                                            State,
                                                            al_cons(case al_truthy(al_at(State, 10)) of
                                                                true -> xa_gtyp_tp_elem(T0, "#e");
                                                                false -> nil
                                                            end, Dyn1_8)
                                                        );
                                                        false -> case ((Hn =:= "at") andalso
                                                            al_truthy(xa_str_in(
                                                                xa_gtyp_tp_ref_kind(T0),
                                                                "nil",
                                                                "str",
                                                                "slice",
                                                                "i64-vec",
                                                                "f64-vec",
                                                                "f32-vec",
                                                                "i32-vec",
                                                                "u8-vec"
                                                            ))) of
                                                            true -> Dyn1_9 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                                            Rk_1 = xa_gtyp_tp_ref_kind(T0),
                                                            case (Rk_1 =:= "nil") of
                                                                true -> al_cons("nil", Dyn1_9);
                                                                false -> xa_gtyp_eval_vecref_prim(Rk_1, Dyn1_9)
                                                            end;
                                                            false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "tp")) of
                                                                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (case (Hn =:= "at") of
    true -> " expected indexable, got ";
    false -> " expected vec, got "
end ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))));
                                                                false -> case ((Hn =:= "at") andalso
                                                                    (((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) orelse
                                                                        al_truthy(xa_gtyp_no_len_p(T0)) orelse
                                                                        (al_truthy(xa_gtyp_or_p(T0)) andalso al_truthy(xa_gtyp_or_non_len_p(al_nth(1, T0)))) orelse
                                                                        (al_truthy(xa_gtyp_noidx_known_p(T0)) andalso al_truthy(xa_gtyp_gen_ctx_p(State))))) of
                                                                    true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to at expected str, list, vec, typed vec, or slice, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))));
                                                                    false -> case ((Hn =:= "vec-ref") andalso
                                                                        (((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) orelse
                                                                            ((is_list(T0) andalso T0 =/= []) andalso
                                                                                ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) andalso
                                                                                al_truthy(xa_str_in(al_nth(1, T0), "map", "pair", "future", "pid"))) orelse
                                                                            (al_truthy(xa_gtyp_or_p(T0)) andalso al_truthy(xa_gtyp_or_non_vec_p(al_nth(1, T0)))) orelse
                                                                            (is_list(T0) andalso (not al_truthy(xa_typ_is_struct_p(T0)))))) of
                                                                        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-ref expected vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))));
                                                                        false -> case (is_number(Idx) andalso (Idx >= 1)) of
                                                                            true -> xa_gtyp_eval_vecref_slot(Hn, Arg0, Idx, T0, ArgsOrig, ArgVals, Env, St0, State, Dyn);
                                                                            false -> Dyn1_10 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                                                            case al_truthy(xa_gtyp_or_p(T0)) of
                                                                                true -> xa_gtyp_eval_vecref_or(Hn, al_nth(1, T0), T0, Idx, ArgsOrig, ArgVals, Env, State, Dyn1_10);
                                                                                false -> xa_gtyp_vecref_nom_dyn(Hn, T0, Idx, State, Dyn1_10)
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

%% Preserves a nominal struct only for a literal, in-bounds data slot and a value compatible with its field.
%% `vec any` carries no nominal type or field information, including for ADTs whose variant is unknown, and is also
%% the result when the field's type has a bottom slot (a phantom type argument) the stored value may fill.
xa_gtyp_eval_vecset_struct(Hn, Tp, Name, Targs, Idx, Tidx, Tval, State, Dyn) ->
    St0 = al_at(State, 3),
    Tm = xa_sb_get_val((" ?typmeta:" ++ Name), St0),
    _Seal = case (Tm =:= nil orelse Tm =:= []) of
        true -> true;
        false -> xa_ref_vecset_seal(Hn, Name)
    end,
    Dyn1 = xa_gtyp_chk_arg_pairs(Hn, [Tidx], ["i64"], State, Dyn),
    Wide = ["g", "vec", [nil]],
    case ((not (Tm =:= nil orelse Tm =:= [])) andalso
        al_null(al_nth(3, Tm)) andalso
        is_number(Idx) andalso
        al_truthy(xa_fixnum_fits(Idx)) andalso
        (Idx >= 1) andalso
        (Idx =< xa_list_len(al_nth(2, Tm)))) of
        true ->
            Tmap = xa_gtyp_bind_tmap(al_nth(1, Tm), Targs, nil),
            Expf = xa_gtyp_raw_eval(al_nth((Idx - 1), al_nth(2, Tm)), Tmap, St0, nil),
            case ((not al_null(xa_gtyp_deref(Expf, al_car(Dyn1)))) andalso
                al_null(xa_gtyp_deref(Tval, al_car(Dyn1)))) of
                true -> al_cons(Wide, Dyn1);
                false ->
                    Dyn2 = xa_gtyp_chk_arg_pairs(Hn, [Tval], [Expf], State, Dyn1),
                    al_cons(case al_truthy(xa_gtyp_has_bot_p(Expf, al_car(Dyn2))) of
    true -> Wide;
    false -> xa_gtyp_resolve_eval(Tp, al_car(Dyn2), nil)
end, Dyn2)
            end;
        false -> al_cons(Wide, Dyn1)
    end.

%% Explicit-stack strict-fit check for variable-index tuple updates: ensures `tval` does not rely on gradual `any` or
%% unparameterized container wildcards (`vec`, `list`, `fn`, `(vec any)`, etc.) to satisfy a more specific slot type.
xa_gtyp_slot_strict_fit_p(Stk, Subst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Pr = al_car(Stk),
            Rem = al_cdr(Stk),
            A = xa_gtyp_deref(al_car(Pr), Subst),
            B = xa_gtyp_deref(al_cdr(Pr), Subst),
            case ((B =:= nil orelse B =:= []) orelse (B =:= "__err__") orelse (A =:= "__err__")) of
                true -> xa_gtyp_slot_strict_fit_p(Rem, Subst);
                false -> case (A =:= nil orelse A =:= []) of
                    true -> nil;
                    false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "uv")) of
                        true -> xa_gtyp_slot_strict_fit_p(Rem, Subst);
                        false -> case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= "uv")) of
                            true -> xa_gtyp_slot_strict_fit_p(Rem, Subst);
                            false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "u")) of
                                true -> xa_gtyp_slot_strict_fit_p(
                                    [al_cons(al_nth(1, A), B) | al_cons(al_cons(al_nth(2, A), B), Rem)],
                                    Subst
                                );
                                false -> case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= "u")) of
                                    true -> xa_gtyp_slot_strict_fit_p(
                                        [al_cons(A, al_nth(1, B)) | al_cons(al_cons(A, al_nth(2, B)), Rem)],
                                        Subst
                                    );
                                    false -> case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= "?")) of
                                        true -> case (A =:= "nil") of
                                            true -> xa_gtyp_slot_strict_fit_p(Rem, Subst);
                                            false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "?")) of
                                                true -> xa_gtyp_slot_strict_fit_p(al_cons(al_cons(al_nth(1, A), al_nth(1, B)), Rem), Subst);
                                                false -> xa_gtyp_slot_strict_fit_p(al_cons(al_cons(A, al_nth(1, B)), Rem), Subst)
                                            end
                                        end;
                                        false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "?")) of
                                            true -> nil;
                                            false -> case (is_list(A) andalso
                                                (is_list(B) andalso B =/= []) andalso
                                                ((al_car(B) =:= "g") orelse (al_car(B) =:= "m") orelse (al_car(B) =:= "fn"))) of
                                                true -> case ((A =:= "nil") andalso (al_car(B) =:= "g") andalso (al_nth(1, B) =:= "list")) of
                                                    true -> xa_gtyp_slot_strict_fit_p(Rem, Subst);
                                                    false -> case (al_truthy(xa_typ_is_struct_p(A)) andalso
                                                        (al_car(B) =:= "g") andalso
                                                        (al_nth(1, B) =:= "vec") andalso
                                                        (xa_list_len(al_nth(2, B)) =:= 1) andalso
                                                        al_null(xa_gtyp_deref(al_car(al_nth(2, B)), Subst))) of
                                                        true -> xa_gtyp_slot_strict_fit_p(Rem, Subst);
                                                        false -> nil
                                                    end
                                                end;
                                                false -> case ((is_list(A) andalso A =/= []) andalso
                                                    (al_car(A) =:= "h") andalso
                                                    (is_list(B) andalso B =/= []) andalso
                                                    (al_car(B) =:= "g")) of
                                                    true -> case ((al_nth(1, A) =:= "vec") andalso (al_nth(1, B) =:= "tuple")) of
                                                        true -> Lits = xa_nth_safe(2, A),
                                                        Es = al_nth(2, B),
                                                        case ((is_list(Lits) andalso Lits =/= []) andalso (xa_list_len(Lits) =:= xa_list_len(Es))) of
                                                            true -> xa_gtyp_slot_strict_fit_p(xa_gtyp_push_pairs(Lits, Es, Rem), Subst);
                                                            false -> nil
                                                        end;
                                                        false -> case ((al_nth(1, A) =:= al_nth(1, B)) andalso
                                                            (xa_list_len(al_nth(2, B)) =:= 1) andalso
                                                            al_null(xa_gtyp_deref(al_car(al_nth(2, B)), Subst))) of
                                                            true -> xa_gtyp_slot_strict_fit_p(Rem, Subst);
                                                            false -> nil
                                                        end
                                                    end;
                                                    false -> case ((is_list(A) andalso A =/= []) andalso
                                                        (al_car(A) =:= "fn") andalso
                                                        (is_list(B) andalso B =/= []) andalso
                                                        (al_car(B) =:= "fn")) of
                                                        true -> case (xa_list_len(al_nth(1, A)) =:= xa_list_len(al_nth(1, B))) of
                                                            true ->
                                                                xa_gtyp_slot_strict_fit_p(
                                                                    al_cons(al_cons(al_nth(2, A), al_nth(2, B)), xa_gtyp_push_pairs(al_nth(1, B), al_nth(1, A), Rem)),
                                                                    Subst
                                                                );
                                                            false -> nil
                                                        end;
                                                        false -> case ((is_list(A) andalso A =/= []) andalso
                                                            (is_list(B) andalso B =/= []) andalso
                                                            ((al_car(A) =:= "g") orelse (al_car(A) =:= "m")) andalso
                                                            ((al_car(B) =:= "g") orelse (al_car(B) =:= "m"))) of
                                                            true -> case ((al_nth(1, A) =:= al_nth(1, B)) andalso
                                                                (xa_list_len(al_nth(2, A)) =:= xa_list_len(al_nth(2, B)))) of
                                                                true -> xa_gtyp_slot_strict_fit_p(
                                                                    xa_gtyp_push_g_args(
                                                                        al_nth(1, A),
                                                                        xa_gtyp_inv_mode(al_nth(1, A)),
                                                                        al_nth(2, A),
                                                                        al_nth(2, B),
                                                                        Subst,
                                                                        0,
                                                                        Rem
                                                                    ),
                                                                    Subst
                                                                );
                                                                false -> case ((al_nth(1, A) =:= "vec") andalso (al_nth(1, B) =:= "tuple")) of
                                                                    true -> Lits_1 = xa_nth_safe(3, A),
                                                                    Es_1 = al_nth(2, B),
                                                                    case ((is_list(Lits_1) andalso Lits_1 =/= []) andalso (xa_list_len(Lits_1) =:= xa_list_len(Es_1))) of
                                                                        true -> xa_gtyp_slot_strict_fit_p(xa_gtyp_push_pairs(Lits_1, Es_1, Rem), Subst);
                                                                        false -> nil
                                                                    end;
                                                                    false -> case ((al_nth(1, A) =:= "tuple") andalso
                                                                        (al_nth(1, B) =:= "vec") andalso
                                                                        (xa_list_len(al_nth(2, B)) =:= 1)) of
                                                                        true -> xa_gtyp_slot_strict_fit_p(xa_gtyp_push_all_to_one(al_nth(2, A), al_car(al_nth(2, B)), Rem), Subst);
                                                                        false -> case ((al_nth(1, A) =:= "pair") andalso
                                                                            (xa_list_len(al_nth(2, A)) =:= 2) andalso
                                                                            (al_nth(1, B) =:= "list") andalso
                                                                            (xa_list_len(al_nth(2, B)) =:= 1)) of
                                                                            true -> xa_gtyp_slot_strict_fit_p(
                                                                                [al_cons(al_nth(0, al_nth(2, A)), al_nth(0, al_nth(2, B))) | al_cons(al_cons(al_nth(1, al_nth(2, A)), B), Rem)],
                                                                                Subst
                                                                            );
                                                                            false -> nil
                                                                        end
                                                                    end
                                                                end
                                                            end;
                                                            false -> xa_gtyp_slot_strict_fit_p(Rem, Subst)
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

%% Non-constant-index `vec-set`/`put` on a tuple: `(t . dyn')` when the value strictly fits every slot type without
%% gradual wildcard downcasting (so no slot can be silently retyped), else `(nil . dyn)` to widen to `(vec any)`.
xa_gtyp_fits_all_slots(Ts, Tval, Dyn) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(true, Dyn);
        false -> case al_null(xa_gtyp_slot_strict_fit_p([al_cons(Tval, al_car(Ts))], al_car(Dyn))) of
            true -> al_cons(nil, Dyn);
            false -> Ur = xa_gtyp_compat_one(Tval, xa_gtyp_bot_exp(Tval, al_car(Ts), al_car(Dyn)), Dyn),
            case al_truthy(al_car(Ur)) of
                true -> xa_gtyp_fits_all_slots(al_cdr(Ts), Tval, al_cdr(Ur));
                false -> al_cons(nil, Dyn)
            end
        end
    end.

%% Obligations a vector update keeps: those of the container `t0` (a heterogeneous vector's own, a tuple's obligated
%% slots, or `t0` itself, as a type parameter marked owing one in a generic re-check) and of the stored value `tval`
%% (`xa-gtyp-het-obl-collect`); nil when none owes a negative effect claim.
xa_gtyp_vecset_obl(T0, Tval, Subst) ->
    Own = case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h")) of
        true -> xa_gtyp_het_own_obl(T0, Subst);
        false -> case ((is_list(T0) andalso T0 =/= []) andalso
            (al_car(T0) =:= "g") andalso
            (al_nth(1, T0) =:= "tuple")) of
            true -> xa_gtyp_het_obl_collect(al_nth(2, T0), Subst, nil);
            false -> xa_gtyp_het_obl_collect([T0], Subst, nil)
        end
    end,
    xa_gtyp_het_obl_union(Own, xa_gtyp_het_obl_collect([Tval], Subst, nil)).

%% Type of a `vec-set`/`put` that widens `t0` to the bare vector `wide`: an element-less heterogeneous vector owing
%% the obligations `xa-gtyp-vecset-obl` collects, so `(vec-set (vec 1 "a") 0 pure-g)` reads back no `any`.
xa_gtyp_vecset_widen(T0, Tval, Wide, Subst) ->
    Obl = xa_gtyp_vecset_obl(T0, Tval, Subst),
    case (is_list(Obl) andalso Obl =/= []) of
        true -> xa_gtyp_mk_h("vec", nil, Obl);
        false -> Wide
    end.

%% First type of `ts` owing a negative effect obligation (`xa-gtyp-eff-claim-neg-p`), else nil.
xa_gtyp_first_neg(Ts, Subst) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_eff_claim_neg_p(al_car(Ts), Subst)) of
            true -> al_car(Ts);
            false -> xa_gtyp_first_neg(al_cdr(Ts), Subst)
        end
    end.

%% Refuses a container update `hn` storing the types `ts` into a slot of type `r` when one of them owes a negative
%% effect obligation that `r` does not (a bare `map`, an `any` container or a `"__het__"` slot reads it back as `any`).
%% A slot demanding bottom where the obligation was owed accepts nothing there, so it stands (`xa-gtyp-join-keep-neg`).
xa_gtyp_neg_kept_chk(Hn, Ts, R, State, Subst) ->
    Bad = xa_gtyp_first_neg(Ts, Subst),
    case ((Bad =:= nil orelse Bad =:= []) orelse
        al_truthy(xa_gtyp_eff_claim_neg_p(R, Subst)) orelse
        al_truthy(xa_gtyp_bot_pos_loop([[R]], Subst, 0, nil))) of
        true -> true;
        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": " ++ (Hn ++ (" would widen " ++ (xa_gtyp_fmt_eval(Bad, Subst, nil) ++ ", which owes an effect obligation, to any (give the container a precise element type)")))))))
    end.

%% Answer `res` (`(type . dyn)`) of a container update `hn` storing `ts`, checked by `xa-gtyp-neg-kept-chk` against
%% the answer's own type (an `"__err__"` answer stands).
xa_gtyp_upd_keep_neg(Hn, Ts, Res, State) ->
    case ((al_car(Res) =:= "__err__") orelse al_truthy(xa_gtyp_has_err_p(Ts))) of
        true -> Res;
        false ->
            _K = xa_gtyp_neg_kept_chk(Hn, Ts, al_car(Res), State, al_car(al_cdr(Res))),
            Res
    end.

%% True when a type of `ts` is the diverging `"__err__"`: the update never returns, so nothing is stored.
xa_gtyp_has_err_p(Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case (al_car(Ts) =:= "__err__") of
            true -> true;
            false -> xa_gtyp_has_err_p(al_cdr(Ts))
        end
    end.

%% Record-site answer `res`: a `put`/`map-put`/`map-merge` is checked by `xa-gtyp-upd-keep-neg` over every argument, so
%% a record widened to a bare `map` keeps no obligation it cannot owe, and a `get`/`get-or` read (dynamic key into an
%% open record) by `xa-gtyp-neg-kept-chk` over the record and default, so neither is read back as `any`.
xa_gtyp_rec_upd_keep_neg(Hn, ArgVals, Res, State) ->
    case al_truthy(xa_str_in(Hn, "put", "map-put", "map-merge")) of
        true -> xa_gtyp_upd_keep_neg(Hn, ArgVals, Res, State);
        false -> case (al_truthy(xa_str_in(Hn, "get", "map-get", "get-or", "map-get-or")) andalso
            al_null(al_car(Res))) of
            true -> _K = xa_gtyp_neg_kept_chk(
                Hn,
                al_cons(al_car(ArgVals), al_cdr(al_cdr(ArgVals))),
                al_car(Res),
                State,
                al_car(al_cdr(Res))
            ),
            Res;
            false -> Res
        end
    end.

%% `xa-gtyp-put-inferred-map` with each new key and value slot checked (`xa-gtyp-neg-kept-chk`) against the stored
%% key or value and the builder's old slot, so neither obligation is widened to `"__het__"`.
xa_gtyp_put_inferred_map_chk(Hn, Margs, Tk, Tv, State, Dyn) ->
    Res = xa_gtyp_put_inferred_map(Margs, Tk, Tv, Dyn, al_at(State, 10)),
    R = al_car(Res),
    Subst = al_car(al_cdr(Res)),
    Sl = case ((is_list(R) andalso R =/= []) andalso
        al_truthy(xa_str_in(al_car(R), "m", "g")) andalso
        (xa_list_len(al_nth(2, R)) =:= 2)) of
        true -> al_nth(2, R);
        false -> [R, R]
    end,
    _K = xa_gtyp_neg_kept_chk(Hn, [Tk, al_nth(0, Margs)], al_nth(0, Sl), State, Subst),
    _V = xa_gtyp_neg_kept_chk(Hn, [Tv, al_nth(1, Margs)], al_nth(1, Sl), State, Subst),
    Res.

%% `map-merge` of two inferred map builders with slot types `a0`/`a1` (key, value): joins each slot (`"__het__"`
%% when the join fails) and refuses (`xa-gtyp-neg-kept-chk`) a slot whose join drops an obligation one side owes.
xa_gtyp_merge_inferred_maps(Hn, A0, A1, State, Dyn) ->
    Jk = xa_gtyp_join2_strict(al_nth(0, A0), al_nth(0, A1), Dyn, true),
    Nk = case (al_null(al_car(Jk)) orelse al_truthy(xa_gtyp_ja_p(al_car(Jk)))) of
        true -> "__het__";
        false -> al_car(Jk)
    end,
    Dyn1 = al_cdr(Jk),
    Jv = xa_gtyp_join2_strict(al_nth(1, A0), al_nth(1, A1), Dyn1, true),
    Nv = case (al_null(al_car(Jv)) orelse al_truthy(xa_gtyp_ja_p(al_car(Jv)))) of
        true -> "__het__";
        false -> al_car(Jv)
    end,
    Dyn2 = al_cdr(Jv),
    _K = xa_gtyp_neg_kept_chk(Hn, [al_nth(0, A0), al_nth(0, A1)], Nk, State, al_car(Dyn2)),
    _V = xa_gtyp_neg_kept_chk(Hn, [al_nth(1, A0), al_nth(1, A1)], Nv, State, al_car(Dyn2)),
    al_cons(xa_gtyp_resolve_eval(["m", "map", [Nk, Nv]], al_car(Dyn2), nil), Dyn2).

%% Types `vec-set`/`put` updates by collection kind, checking parameterized element types and struct fields; an updated
%% element, slot, key or value type keeps its bottom slots filled from the stored value (`xa-gtyp-bot-keep`).
xa_gtyp_eval_vecset(Hn, ArgsOrig, ArgVals, State, Dyn) ->
    T0 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
    _Dop = xa_trdyn_opaque_chk(Hn, T0, State),
    _Useal = xa_ref_vecset_or_seal(Hn, T0, al_at(State, 3)),
    Idx = al_nth(1, ArgsOrig),
    T1 = al_nth(1, ArgVals),
    Tval = al_nth(2, ArgVals),
    case (T0 =:= "__err__") of
        true -> al_cons("__err__", Dyn);
        false -> case al_truthy(xa_gtyp_is_pvec_type_p(T0)) of
            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" does not support pvec (use pvec-set), got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))));
            false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected non-nullable container, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))));
                false -> case al_truthy(xa_gtyp_vn_p(T0)) of
                    true -> Dyn1 = xa_gtyp_chk_arg_pairs(Hn, [T1], ["i64"], State, Dyn),
                    _B = xa_gtyp_chk_vecn_idx(
                        Hn,
                        case al_truthy(xa_gtyp_vn_inferred_p(T0)) of
                            true -> nil;
                            false -> Idx
                        end,
                        al_nth(3, T0),
                        State
                    ),
                    Dyn2 = xa_gtyp_chk_arg_pairs(Hn, [Tval], [xa_gtyp_bot_exp(Tval, al_nth(2, T0), al_car(Dyn1))], State, Dyn1),
                    case ((Hn =:= "vec-set") andalso al_null((al_nth(1, T0) =:= "vec"))) of
                        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-set expected vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))));
                        false ->
                            al_cons(xa_gtyp_resolve_eval(
    xa_gtyp_mk_vn_k(
        al_nth(1, T0),
        xa_gtyp_bot_keep(Tval, al_nth(2, T0), al_car(Dyn2)),
        al_nth(3, T0),
        xa_nth_safe(4, T0)
    ),
    al_car(Dyn2),
    nil
), Dyn2)
                    end;
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso
                        (al_car(T0) =:= "g") andalso
                        (al_nth(1, T0) =:= "tuple")) of
                        true -> xa_gtyp_eval_vecset_tuple(Hn, T0, Idx, T1, Tval, State, Dyn);
                        false -> case ((is_list(T0) andalso T0 =/= []) andalso
                            (al_car(T0) =:= "g") andalso
                            (xa_list_len(al_nth(2, T0)) =:= 1) andalso
                            (al_nth(1, T0) =:= "vec")) of
                            true -> El0 = al_car(al_nth(2, T0)),
                            Dyn2_1 = xa_gtyp_chk_arg_pairs(Hn, [T1, Tval], ["i64", xa_gtyp_bot_exp(Tval, El0, al_car(Dyn))], State, Dyn),
                            Mr = xa_gtyp_strict_pid_merge2(Tval, El0, El0, Dyn2_1, al_at(State, 10)),
                            al_cons(["g", "vec", [al_car(Mr)]], al_cdr(Mr));
                            false -> case ((T0 =:= "vec") orelse
                                ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h") andalso (al_nth(1, T0) =:= "vec"))) of
                                true -> xa_gtyp_vecset_het_arm(Hn, T0, T1, Tval, State, Dyn);
                                false -> case (al_truthy(xa_gtyp_vec_tp_p(T0)) orelse
                                    (is_list(xa_gtyp_tp_ref_kind(T0)) andalso
                                        al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(T0))))) of
                                    true -> Dyn2_2 = xa_gtyp_chk_arg_pairs(Hn, [T1], ["i64"], State, Dyn),
                                    al_cons(case al_truthy(al_at(State, 10)) of
    true -> xa_gtyp_tp_derived(T0, "#s", "vec");
    false -> xa_gtyp_vecset_widen(T0, Tval, ["g", "vec", [nil]], al_car(Dyn2_2))
end, Dyn2_2);
                                    false -> case ((is_list(T0) andalso T0 =/= []) andalso
                                        (al_car(T0) =:= "m") andalso
                                        (al_nth(1, T0) =:= "map") andalso
                                        (xa_list_len(al_nth(2, T0)) =:= 2)) of
                                        true -> case (Hn =:= "put") of
                                            true -> xa_gtyp_put_inferred_map_chk(Hn, al_nth(2, T0), T1, Tval, State, Dyn);
                                            false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-set expected vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))
                                        end;
                                        false -> case ((is_list(T0) andalso T0 =/= []) andalso
                                            (al_car(T0) =:= "g") andalso
                                            (al_nth(1, T0) =:= "map") andalso
                                            (xa_list_len(al_nth(2, T0)) =:= 2)) of
                                            true -> case (Hn =:= "put") of
                                                true ->
                                                    Dyn2_3 = xa_gtyp_chk_arg_pairs(
                                                        Hn,
                                                        [T1, Tval],
                                                        [
                                                            xa_gtyp_bot_exp(T1, al_nth(0, al_nth(2, T0)), al_car(Dyn)),
                                                            xa_gtyp_bot_exp(Tval, al_nth(1, al_nth(2, T0)), al_car(Dyn))
                                                        ],
                                                        State,
                                                        Dyn
                                                    ),
                                                    al_cons([
    "g",
    "map",
    [
        xa_gtyp_bot_keep(T1, al_nth(0, al_nth(2, T0)), al_car(Dyn2_3)),
        xa_gtyp_bot_keep(Tval, al_nth(1, al_nth(2, T0)), al_car(Dyn2_3))
    ]
], Dyn2_3);
                                                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-set expected vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))
                                            end;
                                            false -> case (T0 =:= "map") of
                                                true -> case (Hn =:= "put") of
                                                    true -> al_cons("map", Dyn);
                                                    false -> error(("Type error in " ++ (al_at(State, 0) ++ ": argument to vec-set expected vec, got map")))
                                                end;
                                                false -> case ((Hn =:= "put") andalso (xa_gtyp_tp_ref_kind(T0) =:= "map")) of
                                                    true -> al_cons(xa_gtyp_tp_derived(T0, "#p", "map"), Dyn);
                                                    false -> case ((Hn =:= "put") andalso al_truthy(xa_gtyp_packed_vec_str_p(xa_gtyp_tp_ref_kind(T0)))) of
                                                        true -> Rk = xa_gtyp_tp_ref_kind(T0),
                                                        El = case ((Rk =:= "f64-vec") orelse (Rk =:= "f32-vec")) of
                                                            true -> "f64";
                                                            false -> "i64"
                                                        end,
                                                        Dyn2_4 = xa_gtyp_chk_arg_pairs(Hn, [T1, Tval], ["i64", El], State, Dyn),
                                                        al_cons(Rk, Dyn2_4);
                                                        false -> case ((T0 =:= "list") orelse
                                                            (T0 =:= "pair") orelse
                                                            ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "tp")) orelse
                                                            ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) orelse
                                                            ((is_list(T0) andalso T0 =/= []) andalso
                                                                (al_car(T0) =:= "h") andalso
                                                                (al_nth(1, T0) =:= "list")) orelse
                                                            ((is_list(T0) andalso T0 =/= []) andalso
                                                                (al_car(T0) =:= "g") andalso
                                                                al_truthy(xa_str_in(al_nth(1, T0), "list", "pair", "future", "pid"))) orelse
                                                            (al_truthy(xa_gtyp_or_p(T0)) andalso al_truthy(xa_gtyp_or_non_vec_p(al_nth(1, T0)))) orelse
                                                            al_truthy(xa_gtyp_scalar_str_p(T0))) of
                                                            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (case (Hn =:= "put") of
    true -> " expected vec/map/packed-vec, got ";
    false -> " expected vec, got "
end ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))));
                                                            false -> case al_truthy(xa_gtyp_or_p(T0)) of
                                                                true -> xa_gtyp_eval_vecset_or(Hn, al_nth(1, T0), ArgsOrig, ArgVals, State, Dyn);
                                                                false -> case al_truthy(xa_gtyp_packed_vec_str_p(T0)) of
                                                                    true -> case (Hn =:= "put") of
                                                                        true ->
                                                                            El_1 = case ((T0 =:= "f64-vec") orelse (T0 =:= "f32-vec")) of
                                                                                true -> "f64";
                                                                                false -> "i64"
                                                                            end,
                                                                            Dyn2_5 = xa_gtyp_chk_arg_pairs(Hn, [T1, Tval], ["i64", El_1], State, Dyn),
                                                                            al_cons(T0, Dyn2_5);
                                                                        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-set expected vec, got " ++ T0))))
                                                                    end;
                                                                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "g")) of
                                                                        true -> xa_gtyp_eval_vecset_struct(Hn, T0, al_nth(1, T0), al_nth(2, T0), Idx, T1, Tval, State, Dyn);
                                                                        false -> case al_truthy(xa_typ_is_struct_p(T0)) of
                                                                            true -> xa_gtyp_eval_vecset_struct(Hn, T0, al_sub(T0, 7, al_len(T0)), nil, Idx, T1, Tval, State, Dyn);
                                                                            false -> al_cons(case (Hn =:= "vec-set") of
    true -> xa_gtyp_vecset_widen(T0, Tval, "vec", al_car(Dyn));
    false -> T0
end, Dyn)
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

%% Maps a non-pair, non-vector quoted atom to its static type tag (`nil` for non-fixnum bignums or unknown atoms).
xa_gtyp_quote_atom_type(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> "nil";
        false -> case (X =:= true) of
            true -> "bool";
            false -> case is_float(X) of
                true -> "f64";
                false -> case is_number(X) of
                    true -> xa_gtyp_int_lit_type(X);
                    false -> case is_list(X) of
                        true -> "str";
                        false -> case is_atom(X) of
                            true -> "sym";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Single-pass zero-frame type inference for a quoted proper list of atoms; returns `'fallback` if any element is
%% compound (`pairp`/`vecp`) or the list is improper.
xa_gtyp_quote_flat_list(Cur, Acc, Hasany, Hds) ->
    case (Cur =:= nil orelse Cur =:= []) of
        true -> case (Acc =:= "__het__") of
            true -> case (Hds =:= bad) of
                true -> ["h", "list"];
                false -> ["h", "list", lists:reverse(Hds)]
            end;
            false -> case al_truthy(Hasany) of
                true -> "list";
                false -> ["g", "list", [Acc]]
            end
        end;
        false -> case (not (is_list(Cur) andalso Cur =/= [])) of
            true -> fallback;
            false -> El = al_car(Cur),
            case ((is_list(El) andalso El =/= []) orelse (is_tuple(El) andalso element(1, El) =:= al_vec)) of
                true -> fallback;
                false ->
                    T1 = xa_gtyp_quote_atom_type(El),
                    Nhds = case (Hds =:= bad) of
                        true -> bad;
                        false -> case (T1 =:= nil orelse T1 =:= []) of
                            true -> bad;
                            false -> case al_truthy(xa_str_in_list_p(T1, Hds)) of
                                true -> Hds;
                                false -> al_cons(T1, Hds)
                            end
                        end
                    end,
                    case (Acc =:= init) of
                        true -> xa_gtyp_quote_flat_list(al_cdr(Cur), T1, (T1 =:= nil orelse T1 =:= []), Nhds);
                        false -> case (Acc =:= "__het__") of
                            true -> xa_gtyp_quote_flat_list(al_cdr(Cur), "__het__", Hasany, Nhds);
                            false -> case (T1 =:= nil orelse T1 =:= []) of
                                true -> xa_gtyp_quote_flat_list(al_cdr(Cur), Acc, true, Nhds);
                                false -> case (Acc =:= nil orelse Acc =:= []) of
                                    true -> xa_gtyp_quote_flat_list(al_cdr(Cur), T1, true, Nhds);
                                    false -> case (Acc =:= T1) of
                                        true -> xa_gtyp_quote_flat_list(al_cdr(Cur), Acc, Hasany, Nhds);
                                        false -> case (Acc =:= "nil") of
                                            true -> xa_gtyp_quote_flat_list(al_cdr(Cur), xa_gtyp_mk_opt_k(T1, true), Hasany, Nhds);
                                            false -> case (T1 =:= "nil") of
                                                true -> xa_gtyp_quote_flat_list(al_cdr(Cur), xa_gtyp_mk_opt_k(Acc, true), Hasany, Nhds);
                                                false -> case ((is_list(Acc) andalso Acc =/= []) andalso
                                                    (al_car(Acc) =:= "?") andalso
                                                    (al_nth(1, Acc) =:= T1)) of
                                                    true -> xa_gtyp_quote_flat_list(al_cdr(Cur), Acc, Hasany, Nhds);
                                                    false -> xa_gtyp_quote_flat_list(al_cdr(Cur), "__het__", Hasany, Nhds)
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

%% Incrementally tracks distinct closed element types for heterogeneous quoted lists up to `xa-gtyp-or-lim`.
xa_gtyp_quote_add_hds(Val, Subst, Hds, Hn) ->
    case (Hds =:= bad) of
        true -> al_cons(bad, Hn);
        false ->
            D = case (Subst =:= nil orelse Subst =:= []) of
                true -> Val;
                false -> xa_gtyp_deref(Val, Subst)
            end,
            case (D =:= nil orelse D =:= []) of
                true -> al_cons(bad, Hn);
                false -> case al_truthy(xa_gtyp_or_member_p(D, Hds)) of
                    true -> al_cons(Hds, Hn);
                    false -> case (Hn >= xa_gtyp_or_lim()) of
                        true -> al_cons(bad, Hn);
                        false -> case ((not is_list(D)) andalso al_null(xa_gtyp_het_closed_p([D], Subst, 0))) of
                            true -> al_cons(bad, Hn);
                            false -> al_cons(al_cons(D, Hds), al_wrap((Hn + 1)))
                        end
                    end
                end
            end
    end.

%% Widened, vec-tp-stripped and dereferenced form in which a quoted list element (or the running join) is joined.
xa_gtyp_quote_wd(Val, Subst) ->
    xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref(Val, Subst))).

%% One incremental join step matching `xa-gtyp-join-list-loop` for a quoted proper list element already widened to
%% `d2` (xa-gtyp-quote-wd); `acc` is never `"__het__"` here. Returns `(nacc nhasany ndyn)`.
xa_gtyp_quote_join1(Acc, Hasany, D2, Dyn) ->
    Subst = al_car(Dyn),
    case (Acc =:= init) of
        true -> [D2, (D2 =:= nil orelse D2 =:= []), Dyn];
        false -> case (D2 =:= "__err__") of
            true -> [Acc, Hasany, Dyn];
            false -> case (Acc =:= "__err__") of
                true -> [D2, Hasany, Dyn];
                false -> case (D2 =:= nil orelse D2 =:= []) of
                    true -> [Acc, true, Dyn];
                    false -> case (Acc =:= nil orelse Acc =:= []) of
                        true -> [D2, true, Dyn];
                        false -> D1 = xa_gtyp_quote_wd(Acc, Subst),
                        case ((D1 =:= "nil") andalso (D2 =:= "nil")) of
                            true -> ["nil", Hasany, Dyn];
                            false -> case (D1 =:= "nil") of
                                true -> [xa_gtyp_mk_opt_k(D2, true), Hasany, Dyn];
                                false -> case (D2 =:= "nil") of
                                    true -> [xa_gtyp_mk_opt_k(D1, true), Hasany, Dyn];
                                    false -> case ((((is_list(D1) andalso D1 =/= []) andalso (al_car(D1) =:= "uv")) orelse
                                            ((is_list(D2) andalso D2 =/= []) andalso (al_car(D2) =:= "uv"))) andalso
                                        (not (D1 =:= D2))) of
                                        true -> [D1, true, Dyn];
                                        false -> case (D1 =:= D2) of
                                            true -> [D1, Hasany, Dyn];
                                            false -> Ur = xa_gtyp_unify_one(D1, D2, Dyn),
                                            case al_truthy(al_car(Ur)) of
                                                true ->
                                                    Dyn1 = al_cdr(Ur),
                                                    [xa_gtyp_resolve_eval(D2, al_car(Dyn1), nil), Hasany, Dyn1];
                                                false ->
                                                    Ur2 = xa_gtyp_unify_one(D2, D1, Dyn),
                                                    case al_truthy(al_car(Ur2)) of
                                                        true -> Dyn1_1 = al_cdr(Ur2),
                                                        [xa_gtyp_resolve_eval(D1, al_car(Dyn1_1), nil), Hasany, Dyn1_1];
                                                        false -> case (al_truthy(xa_gtyp_is_list_like_p(D1)) andalso al_truthy(xa_gtyp_is_list_like_p(D2))) of
                                                            true -> ["list", Hasany, Dyn];
                                                            false -> case (al_truthy(xa_gtyp_is_vec_like_p(D1)) andalso al_truthy(xa_gtyp_is_vec_like_p(D2))) of
                                                                true -> ["vec", Hasany, Dyn];
                                                                false -> case (al_truthy(xa_gtyp_typed_pids_p(D1)) andalso al_truthy(xa_gtyp_typed_pids_p(D2))) of
                                                                    true -> [xa_gtyp_mk_or([D1, D2]), Hasany, Dyn];
                                                                    false -> ["__het__", Hasany, Dyn]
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

%% Explicit-stack type evaluator for quoted data literals (`'(...)`, `#(...)`, dotted pairs, atoms),
%% inferring parameterized `(list T)`/`(vec T)`/`(pair A B)` or heterogeneous `("h" C)` types with exact vector slots.
xa_gtyp_quote_eval(Qv, Kstk, Dyn) ->
    case (Qv =:= nil orelse Qv =:= []) of
        true -> xa_gtyp_quote_cont("nil", Kstk, Dyn);
        false -> case (Qv =:= true) of
            true -> xa_gtyp_quote_cont("bool", Kstk, Dyn);
            false -> case is_float(Qv) of
                true -> xa_gtyp_quote_cont("f64", Kstk, Dyn);
                false -> case is_number(Qv) of
                    true -> xa_gtyp_quote_cont(xa_gtyp_int_lit_type(Qv), Kstk, Dyn);
                    false -> case is_list(Qv) of
                        true -> xa_gtyp_quote_cont("str", Kstk, Dyn);
                        false -> case is_atom(Qv) of
                            true -> xa_gtyp_quote_cont(xa_sym_mk(al_str(Qv)), Kstk, Dyn);
                            false -> case (is_list(Qv) andalso Qv =/= []) of
                                true -> case (is_atom(al_car(Qv)) andalso (al_str(al_car(Qv)) =:= "__xa_vec_lit")) of
                                    true -> Elems = al_cdr(Qv),
                                    case (Elems =:= nil orelse Elems =:= []) of
                                        true ->
                                            Gid = al_cdr(Dyn),
                                            xa_gtyp_quote_cont(["g", "vec", [["uv", Gid]], empty], Kstk, al_cons(al_car(Dyn), (Gid + 1)));
                                        false -> xa_gtyp_quote_eval(al_car(Elems), al_cons([0, "vec", nil, al_cdr(Elems)], Kstk), Dyn)
                                    end;
                                    false -> Flat = xa_gtyp_quote_flat_list(Qv, init, nil, nil),
                                    case (not (Flat =:= fallback)) of
                                        true -> xa_gtyp_quote_cont(Flat, Kstk, Dyn);
                                        false -> case al_truthy(xa_proper_list_p(Qv)) of
                                            true -> xa_gtyp_quote_eval(al_car(Qv), al_cons([3, init, nil, nil, 0, al_cdr(Qv), nil], Kstk), Dyn);
                                            false -> xa_gtyp_quote_eval(al_car(Qv), al_cons([1, al_cdr(Qv)], Kstk), Dyn)
                                        end
                                    end
                                end;
                                false -> case (is_tuple(Qv) andalso element(1, Qv) =:= al_vec) of
                                    true -> xa_gtyp_quote_cont("vec", Kstk, Dyn);
                                    false -> xa_gtyp_quote_cont(nil, Kstk, Dyn)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Lazily tracks up to `xa-gtyp-or-lim` distinct element types of a quoted list without calling `xa-gtyp-het-closed-p`
%% until a conflict actually produces `"__het__"`.
xa_gtyp_quote_add_hds_raw(Val, Subst, Hds, Hn) ->
    case (Hds =:= bad) of
        true -> al_cons(bad, Hn);
        false ->
            D = xa_gtyp_deref(Val, Subst),
            case (D =:= nil orelse D =:= []) of
                true -> al_cons(bad, Hn);
                false -> case al_truthy(xa_gtyp_or_member_p(D, Hds)) of
                    true -> al_cons(Hds, Hn);
                    false -> case (Hn >= xa_gtyp_or_lim()) of
                        true -> al_cons(bad, Hn);
                        false -> al_cons(al_cons(D, Hds), al_wrap((Hn + 1)))
                    end
                end
            end
    end.

%% Validates every lazily collected distinct element type with `xa-gtyp-het-closed-p` once a quoted list turns `"__het__"`.
xa_gtyp_quote_close_hds(Xs, Subst) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null(xa_gtyp_het_closed_p([al_car(Xs)], Subst, 0)) of
            true -> nil;
            false -> xa_gtyp_quote_close_hds(al_cdr(Xs), Subst)
        end
    end.

%% Next step after a quoted list element left the running join `acc` unchanged: finish the list type or evaluate the
%% next element. `nrm` is `(subst)` once `acc` is known to be its own xa-gtyp-quote-wd form under that substitution.
xa_gtyp_quote_elem_next(Acc, Hasany, Nhds, Nhn, Todo, Rem, Dyn, Nrm) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true ->
            xa_gtyp_quote_cont(
                case (Acc =:= "__err__") of
                    true -> ["g", "list", [["uv", al_cdr(Dyn)]]];
                    false -> case (al_truthy(Hasany) orelse (Acc =:= nil orelse Acc =:= [])) of
                        true -> "list";
                        false -> ["g", "list", [Acc]]
                    end
                end,
                Rem,
                case (Acc =:= "__err__") of
                    true -> al_cons(al_car(Dyn), (al_cdr(Dyn) + 1));
                    false -> Dyn
                end
            );
        false -> xa_gtyp_quote_eval(al_car(Todo), al_cons([3, Acc, Hasany, Nhds, Nhn, al_cdr(Todo), Nrm], Rem), Dyn)
    end.

%% Joins one quoted proper-list element `val` into frame `fr` = `(3 acc hasany hds hn todo nrm)`. An element whose
%% type already equals `acc`, or whose widened type does while `acc` is its own widened form (checked once per
%% substitution), keeps `acc` without a join; `"__het__"` skips widening the element.
xa_gtyp_quote_cont_elem(Fr, Rem, Val, Dyn) ->
    Acc = al_nth(1, Fr),
    Hasany = al_nth(2, Fr),
    Hds = al_nth(3, Fr),
    Hn = al_nth(4, Fr),
    Todo = al_nth(5, Fr),
    Nrm = al_nth(6, Fr),
    WasHet = (Acc =:= "__het__"),
    Sval = case ((Acc =:= init) orelse al_truthy(WasHet) orelse (Val =:= nil orelse Val =:= [])) of
        true -> nil;
        false -> case is_list(Val) of
            true -> Val;
            false -> xa_gtyp_strip_vec_tp(Val)
        end
    end,
    case ((not (Sval =:= nil orelse Sval =:= [])) andalso (Sval =:= Acc)) of
        true ->
            Hr = case ((Hds =:= bad) orelse al_truthy(xa_gtyp_or_member_p(Val, Hds))) of
                true -> al_cons(Hds, Hn);
                false -> xa_gtyp_quote_add_hds_raw(Val, al_car(Dyn), Hds, Hn)
            end,
            xa_gtyp_quote_elem_next(Acc, Hasany, al_car(Hr), al_cdr(Hr), Todo, Rem, Dyn, Nrm);
        false ->
            Subst = al_car(Dyn),
            D2 = case al_truthy(WasHet) of
                true -> nil;
                false -> case is_list(Val) of
                    true -> Val;
                    false -> xa_gtyp_quote_wd(Val, Subst)
                end
            end,
            case ((not al_truthy(WasHet)) andalso
                (not (Acc =:= init)) andalso
                (not (Acc =:= nil orelse Acc =:= [])) andalso
                (not (Acc =:= "__err__")) andalso
                (D2 =:= Acc) andalso
                (((is_list(Nrm) andalso Nrm =/= []) andalso (al_car(Nrm) =:= Subst)) orelse
                    (xa_gtyp_quote_wd(Acc, Subst) =:= Acc))) of
                true ->
                    Hr_1 = case (Hds =:= bad) of
                        true -> al_cons(bad, Hn);
                        false -> xa_gtyp_quote_add_hds_raw(Val, Subst, Hds, Hn)
                    end,
                    xa_gtyp_quote_elem_next(Acc, Hasany, al_car(Hr_1), al_cdr(Hr_1), Todo, Rem, Dyn, [Subst]);
                false ->
                    xa_gtyp_quote_join_elem(
                        Acc,
                        Hasany,
                        Hds,
                        Hn,
                        Todo,
                        Rem,
                        Val,
                        Dyn,
                        case al_truthy(WasHet) of
                            true -> ["__het__", Hasany, Dyn];
                            false -> xa_gtyp_quote_join1(Acc, Hasany, D2, Dyn)
                        end
                    )
            end
    end.

%% Slow path of xa-gtyp-quote-cont-elem: folds the join result `jr` of one element into the distinct-type tracking
%% and finishes the list type or evaluates the next element.
xa_gtyp_quote_join_elem(Acc, Hasany, Hds, Hn, Todo, Rem, Val, Dyn, Jr) ->
    WasHet = (Acc =:= "__het__"),
    Nacc = al_nth(0, Jr),
    Nhasany = al_nth(1, Jr),
    Dyn1 = al_nth(2, Jr),
    Hr = case (Nacc =:= "__het__") of
        true -> H0 = case (al_truthy(WasHet) orelse
            (Hds =:= bad) orelse
            al_truthy(xa_gtyp_quote_close_hds(Hds, al_car(Dyn1)))) of
            true -> Hds;
            false -> bad
        end,
        xa_gtyp_quote_add_hds(Val, al_car(Dyn1), H0, Hn);
        false -> case (Hds =:= bad) of
            true -> al_cons(bad, Hn);
            false -> xa_gtyp_quote_add_hds_raw(Val, al_car(Dyn1), Hds, Hn)
        end
    end,
    Nhds = al_car(Hr),
    Nhn = al_cdr(Hr),
    case ((Nacc =:= "__het__") andalso (Nhds =:= bad)) of
        true -> xa_gtyp_quote_cont(["h", "list"], Rem, Dyn1);
        false -> case (Todo =:= nil orelse Todo =:= []) of
            true -> case (Nacc =:= "__het__") of
                true -> xa_gtyp_quote_cont(["h", "list", lists:reverse(Nhds)], Rem, Dyn1);
                false -> case (Nacc =:= "__err__") of
                    true -> Gid = al_cdr(Dyn1),
                    xa_gtyp_quote_cont(["g", "list", [["uv", Gid]]], Rem, al_cons(al_car(Dyn1), (Gid + 1)));
                    false -> case (al_truthy(Nhasany) orelse (Nacc =:= nil orelse Nacc =:= [])) of
                        true -> xa_gtyp_quote_cont("list", Rem, Dyn1);
                        false -> xa_gtyp_quote_cont(["g", "list", [Nacc]], Rem, Dyn1)
                    end
                end
            end;
            false -> xa_gtyp_quote_eval(
                al_car(Todo),
                al_cons([3, Nacc, Nhasany, Nhds, Nhn, al_cdr(Todo), nil], Rem),
                Dyn1
            )
        end
    end.

%% Continuation step for `xa-gtyp-quote-eval` joining quoted list/vector elements and assembling pair types.
xa_gtyp_quote_cont(Val, Kstk, Dyn) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Val, Dyn);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 3) of
                true -> xa_gtyp_quote_cont_elem(Fr, Rem, Val, Dyn);
                false -> case (Kind =:= 0) of
                    true -> Ctor = al_nth(1, Fr),
                    Ndone = al_cons(Val, al_nth(2, Fr)),
                    Todo = al_nth(3, Fr),
                    case (Todo =:= nil orelse Todo =:= []) of
                        true ->
                            Elems = lists:reverse(Ndone),
                            Jr = xa_gtyp_join_list(Elems, Dyn, nil),
                            Jt = al_car(Jr),
                            Dyn1 = al_cdr(Jr),
                            case (Jt =:= "__het__") of
                                true -> xa_gtyp_quote_cont(
                                    case (Ctor =:= "vec") of
                                        true -> ["h", Ctor, Elems];
                                        false -> xa_gtyp_mk_het_list(Elems, al_car(Dyn1))
                                    end,
                                    Rem,
                                    Dyn1
                                );
                                false -> case (Jt =:= "__err__") of
                                    true -> Gid = al_cdr(Dyn1),
                                    xa_gtyp_quote_cont(
                                        case (Ctor =:= "vec") of
                                            true -> ["g", Ctor, [["uv", Gid]], Elems];
                                            false -> ["g", Ctor, [["uv", Gid]]]
                                        end,
                                        Rem,
                                        al_cons(al_car(Dyn1), (Gid + 1))
                                    );
                                    false -> case (Jt =:= nil orelse Jt =:= []) of
                                        true -> xa_gtyp_quote_cont(
                                            case (Ctor =:= "vec") of
                                                true -> ["g", Ctor, [nil], Elems];
                                                false -> Ctor
                                            end,
                                            Rem,
                                            Dyn1
                                        );
                                        false -> xa_gtyp_quote_cont(
                                            case (Ctor =:= "vec") of
                                                true -> ["g", Ctor, [Jt], Elems];
                                                false -> ["g", Ctor, [Jt]]
                                            end,
                                            Rem,
                                            Dyn1
                                        )
                                    end
                                end
                            end;
                        false -> xa_gtyp_quote_eval(al_car(Todo), al_cons([0, Ctor, Ndone, al_cdr(Todo)], Rem), Dyn)
                    end;
                    false -> case (Kind =:= 1) of
                        true -> xa_gtyp_quote_eval(al_nth(1, Fr), al_cons([2, Val], Rem), Dyn);
                        false -> xa_gtyp_quote_cont(["g", "pair", [al_nth(1, Fr), Val]], Rem, Dyn)
                    end
                end
            end
    end.

%% Predicate returning `t` when every element in a raw parameter type list is `nil` (unannotated).
xa_gtyp_all_nil_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not al_null(al_car(Xs))) of
            true -> nil;
            false -> xa_gtyp_all_nil_p(al_cdr(Xs))
        end
    end.

%% Tests whether a recorded `" ?gfn:"` raw signature has no declared parameter or return type annotations.
xa_gtyp_rawsig_untyped_p(Ghit) ->
    case (Ghit =:= nil orelse Ghit =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_null(al_cdr(Ghit)) of true -> xa_gtyp_all_nil_p(al_car(Ghit)); false -> nil end
    end.

%% Erases a freshly allocated unification variable `("uv" gid)` to `nil` (`any`) when it remained unconstrained.
xa_gtyp_own_uv_or_nil(Rt, Gid) ->
    case ((is_list(Rt) andalso Rt =/= []) andalso (al_car(Rt) =:= "uv") andalso (al_nth(1, Rt) =:= Gid)) of
        true -> nil;
        false -> Rt
    end.

%% Unifies each `append` argument against `("g" "list" (elem-uv))`, returning `(nil . dyn)` on element mismatch
%% or heterogeneous list input.
xa_gtyp_eval_append_loop(Xs, ElemUv, Dyn) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, Dyn);
        false ->
            A0 = al_car(Xs),
            D0 = xa_gtyp_deref(A0, al_car(Dyn)),
            case ((is_list(D0) andalso D0 =/= []) andalso (al_car(D0) =:= "h")) of
                true -> al_cons(nil, Dyn);
                false ->
                    Ur = xa_gtyp_compat_one(A0, ["g", "list", [ElemUv]], Dyn),
                    case al_truthy(al_car(Ur)) of
                        true -> xa_gtyp_eval_append_loop(al_cdr(Xs), ElemUv, al_cdr(Ur));
                        false -> al_cons(nil, Dyn)
                    end
            end
    end.

%% Infers the result type of `(append ...)`, returning `("g" "list" (T))` when homogeneous, `"list"` if
%% unconstrained, or an element-less `("h" "list")` when operand element types conflict, which owes the union of the
%% operands' obligations (`xa-gtyp-append-obl`). Under `--strict-types` (`strict-p`), typed `(pid M)` protocols and
%% rigid type parameters survive recursively across operands regardless of order.
xa_gtyp_eval_append(ArgVals, Dyn, StrictP) ->
    case (ArgVals =:= nil orelse ArgVals =:= []) of
        true -> al_cons(nil, Dyn);
        false ->
            Se = case al_truthy(StrictP) of
                true -> xa_gtyp_append_strict_elems(ArgVals, al_car(Dyn), nil, nil);
                false -> nil
            end,
            case ((is_list(Se) andalso Se =/= []) andalso al_pairp(al_car(Se))) of
                true ->
                    Elems = al_car(Se),
                    Jr = xa_gtyp_join_list(Elems, Dyn, true),
                    Jt = al_car(Jr),
                    Dyn1 = al_cdr(Jr),
                    case (Jt =:= "__het__") of
                        true -> Uj = xa_gtyp_append_join_strict(al_cdr(Elems), al_car(Elems), Dyn),
                        case (al_null(al_car(Uj)) orelse al_truthy(xa_gtyp_ja_p(al_car(Uj)))) of
                            true ->
                                Closed = xa_gtyp_mk_or(xa_gtyp_resolve_list(Elems, al_car(al_cdr(Uj)), nil)),
                                al_cons(xa_gtyp_append_keep_neg(["g", "list", [Closed]], ArgVals, al_car(al_cdr(Uj))), al_cdr(Uj));
                            false -> al_cons(xa_gtyp_append_keep_neg(["g", "list", [al_car(Uj)]], ArgVals, al_car(al_cdr(Uj))), al_cdr(Uj))
                        end;
                        false -> case (Jt =:= nil orelse Jt =:= []) of
                            true -> al_cons(xa_gtyp_append_keep_neg("list", ArgVals, al_car(Dyn1)), Dyn1);
                            false -> al_cons(xa_gtyp_append_keep_neg(["g", "list", [Jt]], ArgVals, al_car(Dyn1)), Dyn1)
                        end
                    end;
                false ->
                    Gid = al_cdr(Dyn),
                    Uv = ["uv", Gid],
                    Dyn1_1 = al_cons(al_car(Dyn), (Gid + 1)),
                    Res = xa_gtyp_eval_append_loop(ArgVals, Uv, Dyn1_1),
                    case al_null(al_car(Res)) of
                        true -> al_cons(xa_gtyp_mk_h("list", nil, xa_gtyp_append_obl(ArgVals, al_car(Dyn), nil)), Dyn);
                        false ->
                            Dyn2 = al_cdr(Res),
                            Rt = xa_gtyp_resolve_eval(Uv, al_car(Dyn2), nil),
                            al_cons(xa_gtyp_append_keep_neg(
    case ((Rt =:= nil orelse Rt =:= []) orelse al_null(xa_gtyp_own_uv_or_nil(Rt, Gid))) of
        true -> "list";
        false -> ["g", "list", [Rt]]
    end,
    ArgVals,
    al_car(Dyn2)
), Dyn2)
                    end
            end
    end.

%% `append` result `r` kept as an element-less list owing the operands' obligations (`xa-gtyp-append-obl`) when an
%% operand owes one that `r` no longer does (an `any` element slot or a bare `list` absorbed it).
xa_gtyp_append_keep_neg(R, Ts, Subst) ->
    case al_truthy(xa_gtyp_eff_claim_neg_p(R, Subst)) of
        true -> R;
        false ->
            Obl = xa_gtyp_append_obl(Ts, Subst, nil),
            case (Obl =:= nil orelse Obl =:= []) of
                true -> R;
                false -> xa_gtyp_mk_h("list", nil, Obl)
            end
    end.

%% Union of the obligations the `append` operands `ts` owe: a heterogeneous operand's own (`xa-gtyp-het-own-obl`), the
%% element type of an obligated `(list E)`, or any other obligated operand type itself.
xa_gtyp_append_obl(Ts, Subst, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            D = xa_gtyp_deref(al_car(Ts), Subst),
            xa_gtyp_append_obl(
                al_cdr(Ts),
                Subst,
                case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "h")) of
                    true -> xa_gtyp_het_obl_union(Acc, xa_gtyp_het_own_obl(D, Subst));
                    false -> case al_null(xa_gtyp_eff_claim_neg_p(D, Subst)) of
                        true -> Acc;
                        false -> case ((is_list(D) andalso D =/= []) andalso
                            (al_car(D) =:= "g") andalso
                            (al_nth(1, D) =:= "list") andalso
                            (xa_list_len(al_nth(2, D)) =:= 1)) of
                            true -> xa_gtyp_het_obl_union(Acc, [xa_gtyp_resolve_eval(al_car(al_nth(2, D)), Subst, nil)]);
                            false -> xa_gtyp_het_obl_union(Acc, [xa_gtyp_resolve_eval(D, Subst, nil)])
                        end
                    end
                end
            )
    end.

xa_gtyp_non_pair_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            T0 = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((T0 =:= nil orelse T0 =:= []) orelse
                (T0 =:= "__err__") orelse
                (T0 =:= "nil") orelse
                (T0 =:= "pair") orelse
                (T0 =:= "list")) of
                true -> nil;
                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "uv")) of
                    true -> nil;
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "tp")) of
                        true -> case ((xa_gtyp_tp_ref_kind(T0) =:= "pair") orelse (xa_gtyp_tp_ref_kind(T0) =:= "nil")) of
                            true -> nil;
                            false -> xa_gtyp_non_pair_loop(Rem)
                        end;
                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?") andalso al_pairp(al_cdr(T0))) of
                            true -> xa_gtyp_non_pair_loop(al_cons(al_nth(1, T0), Rem));
                            false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h")) of
                                true -> case ((al_nth(1, T0) =:= "list") orelse (al_nth(1, T0) =:= "pair")) of
                                    true -> nil;
                                    false -> xa_gtyp_non_pair_loop(Rem)
                                end;
                                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "g")) of
                                    true -> case ((al_nth(1, T0) =:= "list") orelse (al_nth(1, T0) =:= "pair")) of
                                        true -> nil;
                                        false -> xa_gtyp_non_pair_loop(Rem)
                                    end;
                                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "u")) of
                                        true -> xa_gtyp_non_pair_loop([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)]);
                                        false -> case al_truthy(xa_gtyp_or_p(T0)) of
                                            true -> case al_truthy(xa_gtyp_non_pair_any_p(al_nth(1, T0))) of
                                                true -> true;
                                                false -> xa_gtyp_non_pair_loop(Rem)
                                            end;
                                            false -> xa_gtyp_non_pair_loop(Rem)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Tests whether any member of a closed union is statically known not to be a pair or list, so an
%% un-narrowed union never reaches `car` / `cdr`.
xa_gtyp_non_pair_any_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_non_pair_p(al_car(Ms))) of
            true -> true;
            false -> xa_gtyp_non_pair_any_p(al_cdr(Ms))
        end
    end.

%% Tests whether a dereferenced generic type term is statically known not to be a pair or list.
xa_gtyp_non_pair_p(T0) ->
    xa_gtyp_non_pair_loop([T0]).

%% Unwraps outer `("?" ...)` nullable wrappers through `subst`, returning `(inner . was-opt-p)`.
xa_gtyp_unwrap_opt_loop(T0, Subst, Optp) ->
    D = xa_gtyp_deref(T0, Subst),
    case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?") andalso al_pairp(al_cdr(D))) of
        true -> xa_gtyp_unwrap_opt_loop(al_nth(1, D), Subst, true);
        false -> al_cons(D, Optp)
    end.

%% Wraps a `car`/`cdr`/`cadr`/`cddr` element type with `nil` when its pair/list receiver was nullable (`optp`).
xa_gtyp_opt_res(Res, Optp, Subst) ->
    case al_truthy(Optp) of
        true -> xa_gtyp_join_nil_with(xa_gtyp_deref_raw(Res, Subst), true);
        false -> Res
    end.

%% Tail-recursive explicit-stack helper testing whether any branch of a union/type term is statically non-numeric.
xa_gtyp_non_num_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            T0 = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((T0 =:= nil orelse T0 =:= []) orelse
                (T0 =:= "__err__") orelse
                (T0 =:= "i64") orelse
                (T0 =:= "i64b") orelse
                (T0 =:= "f64") orelse
                (T0 =:= "int") orelse
                (T0 =:= "num") orelse
                al_truthy(xa_gtyp_num_base_p(xa_gtyp_tp_ref_kind(T0)))) of
                true -> xa_gtyp_non_num_loop(Rem);
                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "uv")) of
                    true -> xa_gtyp_non_num_loop(Rem);
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "u")) of
                        true -> xa_gtyp_non_num_loop([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)]);
                        false -> case al_truthy(xa_gtyp_or_p(T0)) of
                            true -> case al_truthy(xa_gtyp_non_num_all_p(al_nth(1, T0))) of
                                true -> true;
                                false -> xa_gtyp_non_num_loop(Rem)
                            end;
                            false -> true
                        end
                    end
                end
            end
    end.

%% Tests whether any member of a closed union is statically known to be non-numeric, so an un-narrowed
%% union never reaches an arithmetic builtin.
xa_gtyp_non_num_all_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_non_num_p(al_car(Ms))) of
            true -> true;
            false -> xa_gtyp_non_num_all_p(al_cdr(Ms))
        end
    end.

%% Tests whether a dereferenced generic type term is statically known to be non-numeric.
xa_gtyp_non_num_p(T0) ->
    xa_gtyp_non_num_loop([T0]).

%% Rejects any known non-numeric argument (including rigid `"tp"` vars) to `+`/`-`/`*`/`/`/`<`/`<=`/`>`/`>=`.
xa_gtyp_chk_num_args(Hn, Args, State, Dyn) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Dyn;
        false ->
            T0 = xa_gtyp_deref(al_car(Args), al_car(Dyn)),
            case al_truthy(xa_gtyp_non_num_p(T0)) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected numeric, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))));
                false -> xa_gtyp_chk_num_args(Hn, al_cdr(Args), State, Dyn)
            end
    end.

%% Least upper bound of two numeric scalar result types; `i64` and `f64` keep their legacy `f64` join (f64
%% wins on `+`/`-`/`*`/`/`), while any `int`/`num` operand mixed with `f64` widens to the exact-or-float `num`.
xa_gtyp_num_res_join(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case al_truthy(xa_gtyp_num_widen_ok_p(A, B)) of
            true -> B;
            false -> case al_truthy(xa_gtyp_num_widen_ok_p(B, A)) of
                true -> A;
                false -> case (((A =:= "i64") andalso (B =:= "f64")) orelse ((A =:= "f64") andalso (B =:= "i64"))) of
                    true -> "f64";
                    false -> "num"
                end
            end
        end
    end.

%% Infers the numeric result type by folding `xa-gtyp-num-res-join` over the argument types, starting from the
%% carried accumulator (`"i64"` for an empty argument list); any non-numeric argument makes the result gradual.
xa_gtyp_num_res_type(Args, Subst, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            T0 = xa_gtyp_deref(al_car(Args), Subst),
            B0 = case al_truthy(xa_gtyp_num_base_p(T0)) of
                true -> T0;
                false -> xa_gtyp_tp_ref_kind(T0)
            end,
            case al_truthy(xa_gtyp_num_base_p(B0)) of
                true -> xa_gtyp_num_res_type(al_cdr(Args), Subst, xa_gtyp_num_res_join(Acc, B0));
                false -> nil
            end
    end.

%% Identifies stdlib helpers with built-in polymorphic signatures, avoiding unrelated name comparisons.
xa_gtyp_std_poly_p(Hn) ->
    case (al_len(Hn) < 5) of
        true -> nil;
        false ->
            case al_at(Hn, 0) of
                112 -> xa_str_in(Hn, "pvec-empty", "pvecp", "pvec-len", "pvec-ref", "pvec-set", "pvec-push", "pvec-get-or");
                109 -> (Hn =:= "map-get-or");
                103 -> (Hn =:= "get-or");
                118 -> (Hn =:= "vec-get-or");
                108 -> (Hn =:= "list-head-or");
                116 -> (Hn =:= "try-parse-lisp");
                _ -> nil
            end
    end.

%% Helper for `*-get-or` / `list-head-or`: checks whether container `t0` had a concrete element type (or was an
%% empty literal `nil` / fresh-uv container) vs a gradual `any`/bare/container-of-`any` whose return stays `any`.
xa_gtyp_getor_elem_any_p(T0, Uv, Subst0, Subst1) ->
    D1 = xa_gtyp_deref(Uv, Subst1),
    ((is_list(D1) andalso D1 =/= []) andalso
        (al_car(D1) =:= "uv") andalso
        (al_nth(1, D1) =:= al_nth(1, Uv)) andalso
        (not (T0 =:= "nil")) andalso
        (not ((is_list(T0) andalso T0 =/= []) andalso
            (al_car(T0) =:= "g") andalso
            al_pairp(al_nth(2, T0)) andalso
            al_truthy(begin
                E0 = xa_gtyp_deref(al_car(al_nth(2, T0)), Subst0),
                ((is_list(E0) andalso E0 =/= []) andalso (al_car(E0) =:= "uv"))
            end)))).

%% Checks the fallback argument of `*-get-or` / `list-head-or` against container element type `ev`:
%% a `nil` fallback yields nullable `(? ev)` (via `xa-gtyp-join-nil-with`), while any other fallback
%% must unify with `ev` (preserving type-mismatch diagnostics), and the result keeps `ev` with its bottom slots
%% filled from the fallback (`xa-gtyp-bot-keep`), which the call returns when the element is missing.
xa_gtyp_chk_getor_def(Hn, Tdef, Ev, OwnGid, State, Dyn) ->
    Ddef = xa_gtyp_deref(Tdef, al_car(Dyn)),
    Dev = case (Ev =:= nil orelse Ev =:= []) of
        true -> nil;
        false -> xa_gtyp_deref(Ev, al_car(Dyn))
    end,
    case ((Ddef =:= "nil") andalso
        (not (Dev =:= nil orelse Dev =:= [])) andalso
        (not ((is_list(Dev) andalso Dev =/= []) andalso (al_car(Dev) =:= "uv")))) of
        true -> al_cons(xa_gtyp_join_nil_with(xa_gtyp_resolve_eval(Dev, al_car(Dyn), nil), true), Dyn);
        false -> case ((not (Ev =:= nil orelse Ev =:= [])) andalso
            al_truthy(xa_gtyp_ja_wash_p(Tdef, Ev, al_car(Dyn)))) of
            true -> Jr = xa_gtyp_join2_strict(Ev, Tdef, Dyn, true),
            Rt = al_car(Jr),
            al_cons(case (OwnGid =:= nil orelse OwnGid =:= []) of
    true -> Rt;
    false -> xa_gtyp_own_uv_or_nil(Rt, OwnGid)
end, al_cdr(Jr));
            false -> Dyn2 = xa_gtyp_chk_arg_pairs(Hn, [Tdef], [xa_gtyp_bot_exp(Tdef, Ev, al_car(Dyn))], State, Dyn),
            Rt0 = case (Ev =:= nil orelse Ev =:= []) of
                true -> nil;
                false -> xa_gtyp_bot_keep(Tdef, Ev, al_car(Dyn2))
            end,
            Mr = case (Rt0 =:= nil orelse Rt0 =:= []) of
                true -> al_cons(nil, Dyn2);
                false -> xa_gtyp_strict_pid_merge2(Tdef, Rt0, Rt0, Dyn2, al_at(State, 10))
            end,
            Rt_1 = al_car(Mr),
            al_cons(case (OwnGid =:= nil orelse OwnGid =:= []) of
    true -> Rt_1;
    false -> xa_gtyp_own_uv_or_nil(Rt_1, OwnGid)
end, al_cdr(Mr))
        end
    end.

%% Types an in-bounds constant-index tuple `vec-get-or` as the exact slot type `tk`: the exact-length tuple guard means
%% the default is never returned, but a non-`nil` default must still be compatible with `tk` (else a type error).
xa_gtyp_tuple_getor_slot(Hn, Tdef, Tk, State, Dyn) ->
    case (xa_gtyp_deref(Tdef, al_car(Dyn)) =:= "nil") of
        true -> al_cons(xa_gtyp_resolve_eval(Tk, al_car(Dyn), nil), Dyn);
        false ->
            Dyn2 = xa_gtyp_chk_arg_pairs(Hn, [Tdef], [Tk], State, Dyn),
            al_cons(xa_gtyp_resolve_eval(Tk, al_car(Dyn2), nil), Dyn2)
    end.

%% Polymorphic type inference and checking for embedded stdlib container helpers (`pvec-*`, `*-get-or`,
%% `list-head-or`, `try-parse-lisp`) when not shadowed by user code. An element read as `any` from a container owing a
%% negative effect obligation (a refined type parameter a generic re-check marks) is refused (`xa-gtyp-vecref-neg-chk`).
xa_gtyp_eval_std_poly(Hn, Argc, ArgsOrig, ArgVals, State, Dyn) ->
    case ((Hn =:= "pvec-empty") andalso (Argc =:= 0)) of
        true -> Gid = al_cdr(Dyn),
        [["g", "pvec", [["uv", Gid]]] | al_cons(al_car(Dyn), (Gid + 1))];
        false -> case ((Hn =:= "pvecp") andalso (Argc =:= 1)) of
            true -> al_cons("bool", Dyn);
            false -> case ((Hn =:= "pvec-len") andalso (Argc =:= 1)) of
                true -> Gid_1 = al_cdr(Dyn),
                Uv = ["uv", Gid_1],
                _Th1 = al_cons(al_car(Dyn), (Gid_1 + 1)),
                _Th2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [["g", "pvec", [Uv]]], State, _Th1),
                al_cons("i64", _Th2);
                false -> case ((Hn =:= "pvec-push") andalso (Argc =:= 2)) of
                    true -> T0 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                    case (xa_gtyp_tp_ref_kind(T0) =:= "pvec") of
                        true -> al_cons(xa_gtyp_tp_derived(T0, "#p", "pvec"), Dyn);
                        false ->
                            Gid_2 = al_cdr(Dyn),
                            Uv_1 = ["uv", Gid_2],
                            Pexp = ["g", "pvec", [Uv_1]],
                            Dyn1 = al_cons(al_car(Dyn), (Gid_2 + 1)),
                            Dyn2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Pexp, Uv_1], State, Dyn1),
                            Rt = xa_gtyp_resolve_eval(Uv_1, al_car(Dyn2), nil),
                            Mr = xa_gtyp_strict_pid_merge2(Rt, al_nth(1, ArgVals), Rt, Dyn2, al_at(State, 10)),
                            al_cons(["g", "pvec", [al_car(Mr)]], al_cdr(Mr))
                    end;
                    false -> case ((Hn =:= "pvec-ref") andalso (Argc =:= 2)) of
                        true -> Gid_3 = al_cdr(Dyn),
                        Uv_2 = ["uv", Gid_3],
                        Pexp_1 = ["g", "pvec", [Uv_2]],
                        Dyn1_1 = al_cons(al_car(Dyn), (Gid_3 + 1)),
                        Dyn2_1 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Pexp_1, "i64"], State, Dyn1_1),
                        Rt_1 = xa_gtyp_resolve_eval(Uv_2, al_car(Dyn2_1), nil),
                        xa_gtyp_vecref_neg_chk(
                            Hn,
                            xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                            nil,
                            State,
                            al_cons(xa_gtyp_own_uv_or_nil(Rt_1, Gid_3), Dyn2_1)
                        );
                        false -> case ((Hn =:= "pvec-set") andalso (Argc =:= 3)) of
                            true -> T0_1 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                            case (xa_gtyp_tp_ref_kind(T0_1) =:= "pvec") of
                                true ->
                                    Dyn1_2 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                    al_cons(xa_gtyp_tp_derived(T0_1, "#p", "pvec"), Dyn1_2);
                                false ->
                                    Gid_4 = al_cdr(Dyn),
                                    Uv_3 = ["uv", Gid_4],
                                    Pexp_2 = ["g", "pvec", [Uv_3]],
                                    Dyn1_3 = al_cons(al_car(Dyn), (Gid_4 + 1)),
                                    Dyn2_2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Pexp_2, "i64", Uv_3], State, Dyn1_3),
                                    Rt_2 = xa_gtyp_resolve_eval(Uv_3, al_car(Dyn2_2), nil),
                                    Mr_1 = xa_gtyp_strict_pid_merge2(Rt_2, al_nth(2, ArgVals), Rt_2, Dyn2_2, al_at(State, 10)),
                                    al_cons(["g", "pvec", [al_car(Mr_1)]], al_cdr(Mr_1))
                            end;
                            false -> case (((Hn =:= "map-get-or") orelse (Hn =:= "get-or")) andalso (Argc =:= 3)) of
                                true -> Tm = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                                case (xa_gtyp_tp_ref_kind(Tm) =:= "map") of
                                    true -> case al_truthy(al_at(State, 10)) of
                                        true ->
                                            Ev = xa_gtyp_tp_elem(Tm, "#v"),
                                            Tdef = xa_gtyp_deref(al_nth(2, ArgVals), al_car(Dyn)),
                                            case (Tdef =:= "nil") of
                                                true -> al_cons(xa_gtyp_join_nil_with(Ev, true), Dyn);
                                                false -> xa_gtyp_join2_strict(Ev, Tdef, Dyn, true)
                                            end;
                                        false ->
                                            _K = xa_gtyp_neg_kept_chk(Hn, [al_nth(2, ArgVals)], nil, State, al_car(Dyn)),
                                            xa_gtyp_vecref_neg_chk(Hn, Tm, nil, State, al_cons(nil, Dyn))
                                    end;
                                    false -> case ((is_list(Tm) andalso Tm =/= []) andalso
                                        ((al_car(Tm) =:= "m") orelse (al_car(Tm) =:= "g")) andalso
                                        (al_nth(1, Tm) =:= "map") andalso
                                        (xa_list_len(al_nth(2, Tm)) =:= 2)) of
                                        true -> Mk0 = xa_gtyp_deref(al_nth(0, al_nth(2, Tm)), al_car(Dyn)),
                                        Mv0 = xa_gtyp_deref(al_nth(1, al_nth(2, Tm)), al_car(Dyn)),
                                        Ek = case (Mk0 =:= "__het__") of
                                            true -> nil;
                                            false -> Mk0
                                        end,
                                        Ev_1 = case (Mv0 =:= "__het__") of
                                            true -> nil;
                                            false -> Mv0
                                        end,
                                        Dyn1_4 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], [Ek], State, Dyn),
                                        xa_gtyp_chk_getor_def(Hn, al_nth(2, ArgVals), Ev_1, nil, State, Dyn1_4);
                                        false -> Gid_5 = al_cdr(Dyn),
                                        Uk = ["uv", Gid_5],
                                        Uv_4 = ["uv", (Gid_5 + 1)],
                                        Mexp = ["g", "map", [Uk, Uv_4]],
                                        Dyn1_5 = al_cons(al_car(Dyn), (Gid_5 + 2)),
                                        Dyn1a = xa_gtyp_chk_arg_pairs(Hn, [al_nth(0, ArgVals), al_nth(1, ArgVals)], [Mexp, Uk], State, Dyn1_5),
                                        xa_gtyp_vecref_neg_chk(
                                            Hn,
                                            Tm,
                                            nil,
                                            State,
                                            case al_truthy(xa_gtyp_getor_elem_any_p(Tm, Uv_4, al_car(Dyn), al_car(Dyn1a))) of
                                                true ->
                                                    _K_1 = xa_gtyp_neg_kept_chk(Hn, [al_nth(2, ArgVals)], nil, State, al_car(Dyn1a)),
                                                    al_cons(nil, Dyn1a);
                                                false -> xa_gtyp_chk_getor_def(Hn, al_nth(2, ArgVals), Uv_4, (Gid_5 + 1), State, Dyn1a)
                                            end
                                        )
                                    end
                                end;
                                false -> case ((Hn =:= "vec-get-or") andalso (Argc =:= 3)) of
                                    true -> T0_2 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                                    case ((is_list(T0_2) andalso T0_2 =/= []) andalso
                                        (al_car(T0_2) =:= "g") andalso
                                        (al_nth(1, T0_2) =:= "tuple")) of
                                        true ->
                                            Dyn1_6 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                            Ts = al_nth(2, T0_2),
                                            N = xa_list_len(Ts),
                                            Idx = al_nth(1, ArgsOrig),
                                            Tdef_1 = al_nth(2, ArgVals),
                                            case (is_number(Idx) andalso (not is_float(Idx))) of
                                                true ->
                                                    Ridx = case (Idx < 0) of
                                                        true -> (N + Idx);
                                                        false -> Idx
                                                    end,
                                                    case ((Ridx < 0) orelse (Ridx >= N)) of
                                                        true -> al_cons(xa_gtyp_resolve_eval(Tdef_1, al_car(Dyn1_6), nil), Dyn1_6);
                                                        false -> xa_gtyp_tuple_getor_slot(Hn, Tdef_1, al_nth(Ridx, Ts), State, Dyn1_6)
                                                    end;
                                                false -> xa_gtyp_tuple_getor_dyn(Hn, T0_2, Ts, Tdef_1, State, Dyn1_6)
                                            end;
                                        false ->
                                            Gid_6 = al_cdr(Dyn),
                                            Uv_5 = ["uv", Gid_6],
                                            Vexp = ["g", "vec", [Uv_5]],
                                            Dyn1_7 = al_cons(al_car(Dyn), (Gid_6 + 1)),
                                            Dyn1a_1 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(0, ArgVals), al_nth(1, ArgVals)], [Vexp, "i64"], State, Dyn1_7),
                                            xa_gtyp_vecref_neg_chk(
                                                Hn,
                                                T0_2,
                                                nil,
                                                State,
                                                case al_truthy(xa_gtyp_getor_elem_any_p(T0_2, Uv_5, al_car(Dyn), al_car(Dyn1a_1))) of
                                                    true ->
                                                        _K_2 = xa_gtyp_neg_kept_chk(Hn, [al_nth(2, ArgVals)], nil, State, al_car(Dyn1a_1)),
                                                        al_cons(nil, Dyn1a_1);
                                                    false -> xa_gtyp_chk_getor_def(Hn, al_nth(2, ArgVals), Uv_5, Gid_6, State, Dyn1a_1)
                                                end
                                            )
                                    end;
                                    false -> case ((Hn =:= "pvec-get-or") andalso (Argc =:= 3)) of
                                        true -> T0_3 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                                        Gid_7 = al_cdr(Dyn),
                                        Uv_6 = ["uv", Gid_7],
                                        Pexp_3 = ["g", "pvec", [Uv_6]],
                                        Dyn1_8 = al_cons(al_car(Dyn), (Gid_7 + 1)),
                                        Dyn1a_2 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(0, ArgVals), al_nth(1, ArgVals)], [Pexp_3, "i64"], State, Dyn1_8),
                                        xa_gtyp_vecref_neg_chk(
                                            Hn,
                                            T0_3,
                                            nil,
                                            State,
                                            case al_truthy(xa_gtyp_getor_elem_any_p(T0_3, Uv_6, al_car(Dyn), al_car(Dyn1a_2))) of
                                                true ->
                                                    _K_3 = xa_gtyp_neg_kept_chk(Hn, [al_nth(2, ArgVals)], nil, State, al_car(Dyn1a_2)),
                                                    al_cons(nil, Dyn1a_2);
                                                false -> xa_gtyp_chk_getor_def(Hn, al_nth(2, ArgVals), Uv_6, Gid_7, State, Dyn1a_2)
                                            end
                                        );
                                        false -> case ((Hn =:= "list-head-or") andalso (Argc =:= 2)) of
                                            true -> T0_4 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                                            case ((is_list(T0_4) andalso T0_4 =/= []) andalso
                                                (al_car(T0_4) =:= "g") andalso
                                                (al_nth(1, T0_4) =:= "pair") andalso
                                                (xa_list_len(al_nth(2, T0_4)) =:= 2)) of
                                                true -> xa_gtyp_chk_getor_def(Hn, al_nth(1, ArgVals), al_nth(0, al_nth(2, T0_4)), nil, State, Dyn);
                                                false ->
                                                    Gid_8 = al_cdr(Dyn),
                                                    Uv_7 = ["uv", Gid_8],
                                                    Lexp = ["g", "list", [Uv_7]],
                                                    Dyn1_9 = al_cons(al_car(Dyn), (Gid_8 + 1)),
                                                    Dyn1a_3 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(0, ArgVals)], [Lexp], State, Dyn1_9),
                                                    xa_gtyp_vecref_neg_chk(
                                                        Hn,
                                                        T0_4,
                                                        nil,
                                                        State,
                                                        case al_truthy(xa_gtyp_getor_elem_any_p(T0_4, Uv_7, al_car(Dyn), al_car(Dyn1a_3))) of
                                                            true ->
                                                                _K_4 = xa_gtyp_neg_kept_chk(Hn, [al_nth(1, ArgVals)], nil, State, al_car(Dyn1a_3)),
                                                                al_cons(nil, Dyn1a_3);
                                                            false -> xa_gtyp_chk_getor_def(Hn, al_nth(1, ArgVals), Uv_7, Gid_8, State, Dyn1a_3)
                                                        end
                                                    )
                                            end;
                                            false -> case ((Hn =:= "try-parse-lisp") andalso (Argc =:= 1)) of
                                                true -> Dyn1_10 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, ["str"], State, Dyn),
                                                al_cons("vec", Dyn1_10);
                                                false -> al_cons(nil, Dyn)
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

%% Tests whether an AST expression is a literal empty list (`nil`, `'()`, or `(list)`).
xa_gtyp_lit_nil_p(E) ->
    ((E =:= nil orelse E =:= []) orelse
        ((is_list(E) andalso E =/= []) andalso
            (al_car(E) =:= quote) andalso
            al_pairp(al_cdr(E)) andalso
            al_null(al_nth(1, E))) orelse
        ((is_list(E) andalso E =/= []) andalso (al_car(E) =:= list) andalso al_null(al_cdr(E)))).

%% Tests whether every member of a closed union is a pid (bare or typed), so `send` / `monitor` accept it.
xa_gtyp_all_pid_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case ((al_car(Ms) =:= "pid") orelse
            (al_pairp(al_car(Ms)) andalso
                (al_car(al_car(Ms)) =:= "g") andalso
                (al_nth(1, al_car(Ms)) =:= "pid"))) of
            true -> xa_gtyp_all_pid_p(al_cdr(Ms));
            false -> nil
        end
    end.

%% Checks a sent message against the message type of every typed pid member of a union target.
xa_gtyp_send_or_msg(Ms, Msg, State, Dyn) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Dyn;
        false -> case (al_pairp(al_car(Ms)) andalso
            (al_car(al_car(Ms)) =:= "g") andalso
            (al_nth(1, al_car(Ms)) =:= "pid") andalso
            (xa_list_len(al_nth(2, al_car(Ms))) =:= 1)) of
            true -> xa_gtyp_send_or_msg(
                al_cdr(Ms),
                Msg,
                State,
                xa_gtyp_chk_arg_pairs("send", [Msg], [al_car(al_nth(2, al_car(Ms)))], State, Dyn)
            );
            false -> xa_gtyp_send_or_msg(al_cdr(Ms), Msg, State, Dyn)
        end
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

