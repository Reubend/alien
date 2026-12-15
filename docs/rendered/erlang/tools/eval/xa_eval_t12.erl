% [Alien pure view (erlang) | 273 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xae_t12_quote_type_p/1, xae_t12_singleton_name/1, xae_t12_chk_singleton/1, xae_t12_singleton_pt/1, xae_t12_singleton_ok_p/2, xae_t12_lenvar_pt_p/1, xae_t12_lenvar_head/1, xae_t12_lenvar_var/1, xae_t12_lenvar_name/1, xae_t12_len_pfx/1, xae_t12_lenvar_pt/2, xae_t12_len_sym_p/1, xae_t12_chk_lenvar_scope/3, xae_t12_val_len/1, xae_t12_any_lenvar_p/1, xae_t12_lookup_lenvar/3, xae_t12_lenvar_loop/4, xae_t12_check_lenvars/3, xae_t12_rt_lenvar/3, xae_t12_refine_bad_head_p/1, xae_t12_all_pairs_p/1, xae_t12_binder_p/1, xae_t12_refine_shape_p/1, xae_t12_refine_base_p/3, xae_t12_refine_p/3, xae_t12_binder_tp_p/3, xae_t12_chk_binder_tp/3, xae_t12_raise_tapp/2, xae_t12_chk_binder_tp_own/3, xae_t12_subst_sym/3, xae_t12_structured_p/1, xae_t12_push_elems/2, xae_t12_mentions_p/2, xae_t12_rebind_pred/3, xae_t12_subst_preds/4, xae_t12_lvl_p/1, xae_t12_refine_merge/5, xae_t12_base_lvls/4, xae_t12_validate_refine/4, xae_t12_mod_refine_base_arity_p/5, xae_t12_mod_refine_base_p/3, xae_t12_maybe_refined_p/3, xae_t12_refine_of/3, xae_t12_preds_for/4, xae_t12_lvl_preds/4, xae_t12_lvl_lets/5, xae_t12_conj/1, xae_t12_values_ret_preds/5, xae_t12_ret_refine/3, xae_t12_check_typed_binder/4, xae_t12_check_bind_list/4, xae_t12_bind_ens_results/2, xae_t12_bind_ens_slots/3, xae_t12_ret_alias2/3, xae_t12_unrefine/2, xae_t12_unrefine_list/3, xae_t12_field_reqs/4, xae_t12_field_upd_reqs/3, xae_t12_tscope/1, xae_t12_base_type/3, xae_t12_trait_sig/5, xae_t12_trait_params/5, xae_t12_reqs_onto/2, xae_t12_trait_ret/3, xae_t12_ret_pred_form_p/3, xae_t12_mem_p/2, xae_t12_missing/3, xae_t12_mems_name/2, xae_t12_singleton_members/2, xae_t12_static_ty/4, xae_t12_union_nom/2, xae_t12_case_keys/3, xae_t12_reject_quoted_key/1, xae_t12_chk_case_keys/4, xae_t12_key_names/2, xae_t12_chk_case_arms/3, xae_t12_env_ty/2, xae_t12_drop_mem/3, xae_t12_eq_pair/1, xae_t12_narrow_sym_ty/3, xae_t12_narrow_env/3, xae_t12_find_tparam_idx/3, xae_t12_expr_ty/5, xae_t12_collect_fsigs/2, xae_t12_raw_param_tys/2, xae_t12_walk_list/5, xae_t12_bind_one/5, xae_t12_bind_params/5, xae_t12_walk_def/5, xae_t12_walk_lambda/5, xae_t12_walk_let/6, xae_t12_walk_letstar_bnds/6, xae_t12_walk_bnd_inits/5, xae_t12_bind_bnds/4, xae_t12_walk_bind/5, xae_t12_walk_cl_bodies/6, xae_t12_walk_if/5, xae_t12_walk_cond/5, xae_t12_walk_case/5, xae_t12_walk_store/6, xae_t12_walk_sc/6, xae_t12_walk/5, xae_t12_collect_noms/3, xae_t12_add_nom/2, xae_t12_fv_lim/0, xae_t12_fv_binder_head_p/1, xae_t12_fv_opaque_head_p/1, xae_t12_qq_form_p/1, xae_t12_qq_code/1, xae_t12_qq_holes/2, xae_t12_qq_push_vec/4, xae_t12_qq_push_elems/3, xae_t12_special_p/1, xae_t12_fv_literal_sym_p/1, xae_t12_fv_bnd_name/1, xae_t12_fv_add_names/2, xae_t12_fv_push_inits/3, xae_t12_fv_push_body/3, xae_t12_fv_push_inits_seq/3, xae_t12_fv_pat_var_p/2, xae_t12_collect_vars/2, xae_t12_put_vars/2, xae_t12_fv_pat_names/3, xae_t12_fv_def_head_p/1, xae_t12_recv_after_p/1, xae_t12_clause_binds/3, xae_t12_fv_push_clauses/5, xae_t12_fv_push_spec/4, xae_t12_ctr_elems/2, xae_t12_ctr_ref_elems/2, xae_t12_len_idx_p/1, xae_t12_fv_push_leaves/4, xae_t12_rec_leaves/2, xae_t12_rec_types/2, xae_t12_unwrap_opt/1, xae_t12_type_kids/2, xae_t12_spec_leaves/3, xae_t12_ctr_form_p/2, xae_t12_typed_bnd_p/1, xae_t12_fv_push_bnd_specs/5, xae_t12_fv_push_var_specs/4, xae_t12_fv_push_lam_refs/5, xae_t12_fv_push_param_refs/4, xae_t12_fv_push_binder/4, xae_t12_fv_lam_body/1, xae_t12_fv_add_head/4, xae_t12_fv_scan/6, xae_t12_fv_chk_preds/4, xae_t12_chk_alias_fv/4, xae_t12_rec_self_hit/4, xae_t12_rec_alias_set/1, xae_t12_type_forms/2, xae_t12_rec_alias_seed/2, xae_t12_rec_alias_fix/3, xae_t12_rec_alias_step/2, xae_t12_ctr_alias_set/3, xae_t12_ctr_rec_set/3, xae_t12_ctr_reaches_p/4, xae_t12_fv_chk_rec/4, xae_t12_names_alias/3, xae_t12_names_alias_loop/3, xae_t12_collect_ref_aliases/3, xae_t12_chk_aliases/4, xae_t12_hy_heads/3, xae_t12_free_refs/3, xae_t12_alias_part/5, xae_t12_rec_alias_part/4, xae_t12_ctr_alias_part/4, xae_t12_ctr_alias_rhs/3, xae_t12_ctr_full_parts/7, xae_t12_alias_parts/5, xae_t12_opt_type_p/1, xae_t12_values_type_p/1, xae_t12_hy_chk_ret/5, xae_t12_slot_specs/3, xae_t12_hy_first_hit/2, xae_t12_hy_chk/4, xae_t12_hy_chk_binders/5, xae_t12_hy_chk_def/3, xae_t12_hdr_tps/2, xae_t12_ctr_tps/2, xae_t12_hy_chk_fields/4, xae_t12_hy_chk_struct/2, xae_t12_hy_chk_vars/4, xae_t12_hy_chk_data/2, xae_t12_req_method_p/1, xae_t12_hy_trait/3, xae_t12_hy_program/3, xae_t12_tp_chk_type/4, xae_t12_tp_chk_loop/3, xae_t12_fn_type_p/1, xae_t12_tp_push_elems/2, xae_t12_rec_push/2, xae_t12_tail/2, xae_t12_nth_or/2, xae_t12_def_hs_p/1, xae_t12_arrow_p/1, xae_t12_sc_tps/3, xae_t12_sc_env_add/2, xae_t12_sc_env_put/2, xae_t12_sc_push_list/3, xae_t12_sc_push_decls/3, xae_t12_sc_walk/2, xae_t12_decl_hs_p/1, xae_t12_sc_decl/4, xae_t12_sc_chk_decl/4, xae_t12_sc_push_decl/5, xae_t12_sc_push_raw_leaves/4, xae_t12_sc_push/5, xae_t12_sc_push_inits/3, xae_t12_sc_push_seq/4, xae_t12_sc_push_bnd_specs/5, xae_t12_sc_push_var_specs/4, xae_t12_sc_push_def/5, xae_t12_sc_push_lam/5, xae_t12_skip_cap/2, xae_t12_sc_push_ret/5, xae_t12_sc_push_slots/4, xae_t12_sc_push_spec/4, xae_t12_sc_push_recal/6, xae_t12_sc_push_leaves/4, xae_t12_sc_push_specs/4, xae_t12_sc_push_fields/4, xae_t12_sc_push_vars/4, xae_t12_sc_push_body/3, xae_t12_sc_push_cls/4, xae_t12_sc_push_trait/4, xae_t12_sc_push_sig/4, xae_t12_sc_chk_node/4, xae_t12_sc_chk_sig/5, xae_t12_sc_chk_fields/3, xae_t12_sc_chk_variants/3, xae_t12_sc_chk_trait/3, xae_t12_typed_var_p/1, xae_t12_sc_chk_bnd/5, xae_t12_sc_chk_let/5, xae_t12_sc_chk_seq/4, xae_t12_sc_chk_vars/5, xae_t12_priv_hit/2, xae_t12_vec_onto/3, xae_t12_chk_exported/3, xae_t12_rec_reach/6, xae_t12_recal_name/3, xae_t12_recal_rhs/3, xae_t12_ctral_name/3, xae_t12_ctral_rhs/3, xae_t12_mod_rw_rtype/4, xae_mod_rw_type_lex/4, xae_t12_mod_ctr_p/3, xae_t12_mod_ctr_spec_p/3, xae_t12_mod_spec_leaf_p/4, xae_t12_ctr_spec_p/3, xae_t12_any_refine_p/3, xae_t12_wrap_type_p/1, xae_mod_rw_wrap_types/5, xae_t12_field_lex/1, xae_t12_mod_rw_field_tail/2, xae_mtp_rw_rtype/4, xae_mtp_rw_hole_items/5, xae_mtp_rw_rec_items/5, xae_mtp_rw_wrap_types/5, xae_t12_mtp_no_hole_tail_p/1, xae_t12_static_program/3]).

%% Recognizes the reader's spelling of a singleton symbol literal type: `'ok` arrives as `(quote ok)`.
% -spec xae_t12_quote_type_p(any()) -> boolean().
xae_t12_quote_type_p(Texpr) ->
    ((is_list(Texpr) andalso Texpr =/= []) andalso
        is_atom(al_car(Texpr)) andalso
        (not al_null(al_car(Texpr))) andalso
        (string:lowercase(al_str(al_car(Texpr))) =:= "quote") andalso
        al_pairp(al_cdr(Texpr)) andalso
        al_null(al_cdr(al_cdr(Texpr)))).

%% Lowercase payload name of a singleton type, or nil when the quoted payload cannot inhabit one
%% (a list, string, number, or the reserved nil/t/_ spellings).
xae_t12_singleton_name(Texpr) ->
    P = al_car(al_cdr(Texpr)),
    case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
        true ->
            Low = string:lowercase(al_str(P)),
            case ((Low =:= "nil") orelse (Low =:= "t") orelse (Low =:= "_")) of
                true -> nil;
                false -> Low
            end;
        false -> nil
    end.

%% Validates a singleton symbol literal type, returning its lowercase name and rejecting every other payload.
xae_t12_chk_singleton(Texpr) ->
    Low = xae_t12_singleton_name(Texpr),
    case (Low =:= nil orelse Low =:= []) of
        true -> xae_raise(("Type error: invalid singleton symbol literal type " ++ xae_format_sexp(Texpr) ++ " (only a plain symbol inhabits a singleton)"));
        false -> Low
    end.

%% Runtime descriptor of a validated singleton symbol literal type.
% -spec xae_t12_singleton_pt(any()) -> string().
xae_t12_singleton_pt(Texpr) ->
    ("sym:" ++ xae_t12_chk_singleton(Texpr)).

%% Guard for a `sym:<name>` descriptor: only that one symbol inhabits it (symbols are case-insensitive).
% -spec xae_t12_singleton_ok_p(string(), any()) -> boolean().
xae_t12_singleton_ok_p(Pt, V) ->
    (is_atom(V) andalso
        (not (V =:= nil orelse V =:= [])) andalso
        (string:lowercase(al_str(V)) =:= al_sub(Pt, 4, al_len(Pt)))).

%% Recognizes a length-variable vector descriptor `xlen:<head>:<var>`, built for `(f64-vec N)` with a symbolic N.
% -spec xae_t12_lenvar_pt_p(any()) -> boolean().
xae_t12_lenvar_pt_p(Pt) ->
    case is_list(Pt) of true -> xae_str_pfx_p(Pt, "xlen:"); false -> nil end.

%% Container head name of a length-variable descriptor (`vec`, `f64-vec`, `u8-vec`, ...).
% -spec xae_t12_lenvar_head(string()) -> string().
xae_t12_lenvar_head(Pt) ->
    al_sub(Pt, 5, string_find(Pt, ":", 5)).

%% Length-variable name carried by a length-variable descriptor.
% -spec xae_t12_lenvar_var(string()) -> string().
xae_t12_lenvar_var(Pt) ->
    al_sub(Pt, al_wrap((string_find(Pt, ":", 5) + 1)), al_len(Pt)).

%% Readable spelling of a length-indexed vector type for guard diagnostics.
% -spec xae_t12_lenvar_name(string()) -> string().
xae_t12_lenvar_name(Pt) ->
    ("(" ++ xae_t12_lenvar_head(Pt) ++ " " ++ xae_t12_lenvar_var(Pt) ++ ")").

%% Descriptor prefix a resolved concrete length uses, per length-indexed family.
% -spec xae_t12_len_pfx(string()) -> string().
xae_t12_len_pfx(Hd) ->
    case (Hd =:= "vec") of
        true -> "vecn:";
        false -> xae_typed_vec_pfx(Hd)
    end.

%% Builds the erased length-variable descriptor for one length-indexed container head.
% -spec xae_t12_lenvar_pt(string(), any()) -> string().
xae_t12_lenvar_pt(Hd, X) ->
    ("xlen:" ++ Hd ++ ":" ++ string:lowercase(al_str(X))).

%% True for a length index spelled as a header type variable rather than an integer literal: a plain symbol that
%% is not a builtin type name, so `(vec i64 str)` keeps reporting its own arity error.
% -spec xae_t12_len_sym_p(any()) -> boolean().
xae_t12_len_sym_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (not (X =:= true)) andalso
        (not al_truthy(xae_sym_bang_p(X))) andalso
        (not al_truthy(xae_known_type_sym_p(X)))).

%% Rejects a symbolic length index that no enclosing generic header declares, so a typo never erases silently.
xae_t12_chk_lenvar_scope(X, Tpset, Texpr) ->
    case (al_truthy(xae_t12_len_sym_p(X)) andalso
        (not al_truthy(xae_lr_tp_p(Tpset, string:lowercase(al_str(X)))))) of
        true -> xae_raise(("Type error: undeclared length variable " ++ string:lowercase(al_str(X)) ++ " in " ++ xae_format_sexp(Texpr)));
        false -> true
    end.

%% Element count of any length-indexed container value, or -1 when the value carries no length.
% -spec xae_t12_val_len(any()) -> integer().
xae_t12_val_len(V) ->
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true -> al_len(V);
        false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
            true -> al_len(V);
            false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                true -> al_len(V);
                false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                    true -> al_len(V);
                    false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                        true -> al_len(V);
                        false -> case al_truthy(xae_plain_vec_p(V)) of
                            true -> al_len(V);
                            false -> -1
                        end
                    end
                end
            end
        end
    end.

%% True when any parameter descriptor carries a length variable; the only case the entry equality check runs.
% -spec xae_t12_any_lenvar_p(any()) -> boolean().
xae_t12_any_lenvar_p(Pts) ->
    case (is_list(Pts) andalso Pts =/= []) of
        true ->
            case xae_t12_lenvar_pt_p(al_car(Pts)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t12_any_lenvar_p(al_cdr(Pts))
            end;
        false -> nil
    end.

%% Length bound to a length variable by the first parameter annotated with it, or -1 when none supplies one.
% -spec xae_t12_lookup_lenvar(string(), any(), any()) -> integer().
xae_t12_lookup_lenvar(Var, Pts, Vals) ->
    case ((Pts =:= nil orelse Pts =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
        true -> -1;
        false -> case (al_truthy(xae_t12_lenvar_pt_p(al_car(Pts))) andalso (xae_t12_lenvar_var(al_car(Pts)) =:= Var)) of
            true -> xae_t12_val_len(al_car(Vals));
            false -> xae_t12_lookup_lenvar(Var, al_cdr(Pts), al_cdr(Vals))
        end
    end.

%% Walks the parameter descriptors once, trapping as soon as two parameters sharing a length variable disagree.
% -spec xae_t12_lenvar_loop(any(), any(), any(), string()) -> any().
xae_t12_lenvar_loop(Pts, Vals, Seen, Cname) ->
    case ((Pts =:= nil orelse Pts =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
        true -> true;
        false -> case (not al_truthy(xae_t12_lenvar_pt_p(al_car(Pts)))) of
            true -> xae_t12_lenvar_loop(al_cdr(Pts), al_cdr(Vals), Seen, Cname);
            false -> Var = xae_t12_lenvar_var(al_car(Pts)),
            L = xae_t12_val_len(al_car(Vals)),
            Prev = maps:get(Var, Seen, nil),
            case (L < 0) of
                true -> xae_t12_lenvar_loop(al_cdr(Pts), al_cdr(Vals), Seen, Cname);
                false -> case (Prev =:= nil orelse Prev =:= []) of
                    true -> xae_t12_lenvar_loop(al_cdr(Pts), al_cdr(Vals), al_put(Seen, Var, L), Cname);
                    false -> case (Prev =:= L) of
                        true -> xae_t12_lenvar_loop(al_cdr(Pts), al_cdr(Vals), Seen, Cname);
                        false -> xae_raise(("Type error: length variable " ++ Var ++ " in " ++ Cname ++ ": expected " ++ al_str(Prev) ++ ", got " ++ al_str(L)))
                    end
                end
            end
        end
    end.

%% Entry guard enforcing that every parameter annotated with one length variable has the same length.
% -spec xae_t12_check_lenvars(any(), any(), string()) -> any().
xae_t12_check_lenvars(Pts, Vals, Cname) ->
    case al_truthy(xae_t12_any_lenvar_p(Pts)) of
        true -> xae_t12_lenvar_loop(Pts, Vals, #{}, Cname);
        false -> true
    end.

%% Resolves a `-> (f64-vec N)` return descriptor against the call's actual argument lengths so the exit guard
%% checks exactly the length the entry guard bound; every other return descriptor passes through untouched.
xae_t12_rt_lenvar(Rt, Pts, Vals) ->
    case (not al_truthy(xae_t12_lenvar_pt_p(Rt))) of
        true -> Rt;
        false ->
            Hd = xae_t12_lenvar_head(Rt),
            L = xae_t12_lookup_lenvar(xae_t12_lenvar_var(Rt), Pts, Vals),
            case (L < 0) of
                true -> Hd;
                false -> (xae_t12_len_pfx(Hd) ++ al_str(L))
            end
    end.

%% Heads that already spell a parameterized constructor or a quoted singleton, so they never base a refinement.
% -spec xae_t12_refine_bad_head_p(string()) -> boolean().
xae_t12_refine_bad_head_p(S) ->
    case xae_builtin_type_ctor_p(S) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xae_typed_vec_head_p(S) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((S =:= "quote") orelse (S =:= "record") orelse (S =:= "!record"))
            end
    end.

%% True when every element of a proper list is a pair, the shape each refinement predicate must have.
% -spec xae_t12_all_pairs_p(any()) -> boolean().
xae_t12_all_pairs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (not al_pairp(al_car(Xs))) of
                true -> nil;
                false -> xae_t12_all_pairs_p(al_cdr(Xs))
            end
        end
    end.

%% True for a usable refinement binder: a non-nil symbol that is not the reserved nil/t/_ spelling.
% -spec xae_t12_binder_p(any()) -> boolean().
xae_t12_binder_p(B) ->
    case is_atom(B) of
        true ->
            case (not (B =:= nil orelse B =:= [])) of
                true ->
                    begin
                        S = string:lowercase(al_str(B)),
                        ((not (S =:= "t")) andalso (not (S =:= "_")) andalso (not (S =:= "nil")))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Shape-only refinement test for the `!`-annotation pre-pass, which has no declaration scope to consult.
% -spec xae_t12_refine_shape_p(any()) -> boolean().
xae_t12_refine_shape_p(Texpr) ->
    case (is_list(Texpr) andalso Texpr =/= []) of
        true ->
            case (xae_proper_list_len_loop(Texpr, 0) >= 3) of
                true ->
                    case is_atom(al_car(Texpr)) of
                        true ->
                            case (not al_null(al_car(Texpr))) of
                                true ->
                                    case (not al_truthy(xae_sym_bang_p(al_car(Texpr)))) of
                                        true ->
                                            case (not al_truthy(xae_t12_refine_bad_head_p(string:lowercase(al_str(al_car(Texpr)))))) of
                                                true ->
                                                    case al_truthy(xae_t12_binder_p(al_car(al_cdr(Texpr)))) of
                                                        true ->
                                                            xae_t12_all_pairs_p(al_cdr(al_cdr(Texpr)));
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

%% True when a refinement head names a non-parameterized type: an atomic builtin, a 0-arity user type, or
%% another refinement alias.  This is what tells `(i64 p (>= p 0))` apart from `(Map2 k (list v))`.
% -spec xae_t12_refine_base_p(any(), any(), any()) -> boolean().
xae_t12_refine_base_p(Hd, Smap, Tpset) ->
    S = string:lowercase(al_str(Hd)),
    case (not maps:is_key(S, Tpset)) of
        true ->
            case xae_atomic_type_sym_p(Hd) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        Ar = xae_lookup_tdecl_arity(S, Smap),
                        ((not (Ar =:= nil orelse Ar =:= [])) andalso (Ar =:= 0))
                    end
            end;
        false -> nil
    end.

%% Recognizes a Wave-T12 refinement type expression `(Base b p1 ...)` in a declaration scope.
% -spec xae_t12_refine_p(any(), any(), any()) -> boolean().
xae_t12_refine_p(Texpr, Smap, Tpset) ->
    case al_truthy(xae_t12_refine_shape_p(Texpr)) of
        true ->
            xae_t12_refine_base_p(al_car(Texpr), Smap, Tpset);
        false -> nil
    end.

%% True when a refinement as WRITTEN in a scope binds a name of the scope's generic type parameters `tpset`. The guide
%% requires a binder that names no type or type parameter, and the compiler's `xa-ref-spec-kind` reads such a spec as
%% the type application it spells, so `(i64 a (even-p a))` under `(def (f a) ...)` is no refinement of `i64`. Only the
%% written annotation is tested: an alias body expanded into the scope keeps its own binder (`p` of
%% `(type Even (i64 p ...))` beside `(def (g p) ...)`).
% -spec xae_t12_binder_tp_p(any(), any(), any()) -> boolean().
xae_t12_binder_tp_p(Texpr, Smap, Tpset) ->
    case al_truthy(xae_t12_refine_p(Texpr, Smap, Tpset)) of
        true ->
            maps:is_key(string:lowercase(al_str(al_car(al_cdr(Texpr)))), Tpset);
        false -> nil
    end.

%% Rejects a written annotation whose refinement binder is a type parameter of its scope with the compiler's own
%% diagnostic for the type application it spells.
xae_t12_chk_binder_tp(Texpr, Smap, Tpset) ->
    case al_truthy(xae_t12_binder_tp_p(Texpr, Smap, Tpset)) of
        true -> xae_t12_raise_tapp(Texpr, Smap);
        false -> true
    end.

%% Raises the compiler's arity diagnostic for a refinement-shaped `(Base b pred ...)` read as the type application of
%% its 0-arity base, which names a type alias (`Type alias pos ...`) or any other type (`Type i64 ...`).
xae_t12_raise_tapp(Texpr, Smap) ->
    B = string:lowercase(al_str(al_car(Texpr))),
    xae_raise(
        ("Type error: Type " ++ case al_null(xae_lookup_alias(B, Smap)) of
            true -> "";
            false -> "alias "
        end ++ B ++ " expects 0 type arguments, got " ++ al_str(xae_proper_list_len_loop(al_cdr(Texpr), 0)))
    ).

%% `xae-t12-chk-binder-tp` for an annotation validated under `tpset`, which for a non-generic definition is the implicit
%% scope of every generic struct and ADT parameter (`__all_tparams`): such a name is no type parameter of the
%% definition, so the compiler reads `(i64 E (> E 0))` there as a refinement. The exact per-declaration scopes are
%% checked over the whole program by `xae-t12-sc-walk`.
xae_t12_chk_binder_tp_own(Texpr, Smap, Tpset) ->
    case (al_truthy(xae_t12_binder_tp_p(Texpr, Smap, Tpset)) andalso
        (not maps:is_key(string:lowercase(al_str(al_car(al_cdr(Texpr)))), al_map_get_or(Smap, '__all_tparams', #{})))) of
        true -> xae_t12_chk_binder_tp(Texpr, Smap, Tpset);
        false -> true
    end.

%% Substitutes a refinement binder throughout a predicate expression, leaving quoted and vector-literal data untouched.
% -spec xae_t12_subst_sym(any(), string(), any()) -> any().
xae_t12_subst_sym(E, From, To) ->
    case (is_atom(E) andalso
        (not (E =:= nil orelse E =:= [])) andalso
        (string:lowercase(al_str(E)) =:= From)) of
        true -> To;
        false -> case ((is_list(E) andalso E =/= []) andalso
            is_atom(al_car(E)) andalso
            (not al_null(al_car(E))) andalso
            al_truthy(begin
                Hs = string:lowercase(al_str(al_car(E))),
                ((Hs =:= "quote") orelse (Hs =:= "__xa_vec_lit"))
            end)) of
            true -> E;
            false -> case (is_list(E) andalso E =/= []) of
                true -> al_cons(xae_t12_subst_sym(al_car(E), From, To), xae_t12_subst_sym(al_cdr(E), From, To));
                false -> E
            end
        end
    end.

%% True when a predicate holds a binding, clause, template or definition form outside quoted data: such a form has
%% datum, pattern, binder or type positions where a plain rename of the binder rewrites what is not a reference.
% -spec xae_t12_structured_p(any()) -> boolean().
xae_t12_structured_p(Stk) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Hs = case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
                true -> string:lowercase(al_str(al_car(X)));
                false -> ""
            end,
            case (not (is_list(X) andalso X =/= [])) of
                true -> xae_t12_structured_p(al_cdr(Stk));
                false -> case ((Hs =:= "quote") orelse (Hs =:= "__xa_vec_lit")) of
                    true -> xae_t12_structured_p(al_cdr(Stk));
                    false -> case ((Hs =:= "let") orelse
                        (Hs =:= "let*") orelse
                        (Hs =:= "par-let") orelse
                        (Hs =:= "lambda") orelse
                        (Hs =:= "bind") orelse
                        (Hs =:= "mv-let") orelse
                        (Hs =:= "case") orelse
                        (Hs =:= "cond") orelse
                        (Hs =:= "match") orelse
                        (Hs =:= "recv-match") orelse
                        (Hs =:= "quasiquote") orelse
                        (Hs =:= "def") orelse
                        (Hs =:= "def-") orelse
                        (Hs =:= "defun") orelse
                        (Hs =:= "defun-local") orelse
                        (Hs =:= "defmacro")) of
                        true -> true;
                        false -> xae_t12_structured_p(xae_t12_push_elems(X, al_cdr(Stk)))
                    end
                end
            end
    end.

%% Pushes every element of a (possibly dotted) list onto a worklist, a dotted tail as one more element.
xae_t12_push_elems(Xs, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_t12_push_elems(al_cdr(Xs), al_cons(al_car(Xs), Stk));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Stk;
            false -> al_cons(Xs, Stk)
        end
    end.

%% True when a symbol named `nm` occurs anywhere in `e` (quoted data included, which only makes the test stricter).
% -spec xae_t12_mentions_p(any(), string()) -> boolean().
xae_t12_mentions_p(E, Nm) ->
    case (is_atom(E) andalso (not (E =:= nil orelse E =:= []))) of
        true -> (string:lowercase(al_str(E)) =:= Nm);
        false -> case (is_list(E) andalso E =/= []) of
            true -> case xae_t12_mentions_p(al_car(E), Nm) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t12_mentions_p(al_cdr(E), Nm)
            end;
            false -> nil
        end
    end.

%% Rewrites one predicate onto `to`. Renaming the binder keeps a plain call or operator predicate exactly as written
%% (and so its contract message), but two shapes bind the binder with a `let` instead, the capture-avoiding form the
%% compiler always emits: a predicate that already mentions `to` would capture the renamed binder (`(let ((x 1)) (= p
%% x))` on a parameter `x` became the tautology `(= x x)`), and a structured one would have a `case` key, a `match`
%% constructor or a type annotation renamed (`(case p ((p) t) ...)` keyed on `x` inverted the contract).
% -spec xae_t12_rebind_pred(any(), string(), any()) -> any().
xae_t12_rebind_pred(E, From, To) ->
    case ((is_atom(To) andalso
            (not (To =:= nil orelse To =:= [])) andalso
            (not (From =:= string:lowercase(al_str(To)))) andalso
            al_truthy(xae_t12_mentions_p(E, string:lowercase(al_str(To))))) orelse
        al_truthy(xae_t12_structured_p([E]))) of
        true -> ['let', [[al_sym(From), To]], E];
        false -> xae_t12_subst_sym(E, From, To)
    end.

%% Rewrites every predicate of a refinement's predicate list onto `to`.
% -spec xae_t12_subst_preds(any(), string(), any(), any()) -> any().
xae_t12_subst_preds(Ps, From, To, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t12_subst_preds(al_cdr(Ps), From, To, al_cons(xae_t12_rebind_pred(al_car(Ps), From, To), Acc))
    end.

%% Head of a chain level kept inside an expanded refinement: `(__xa_t12_lvl b p ...)` holds an inner alias's
%% predicates under that alias's OWN binder `b`, as the compiler's per-level `(binder . predicates)` lists do.
% -spec xae_t12_lvl_p(any()) -> boolean().
xae_t12_lvl_p(E) ->
    ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E))) andalso
        (string:lowercase(al_str(al_car(E))) =:= "__xa_t12_lvl") andalso
        al_pairp(al_cdr(E)) andalso
        is_atom(al_car(al_cdr(E))) andalso
        (not al_null(al_car(al_cdr(E))))).

%% Merges an expanded base into one refinement: a refined base contributes its chain levels first, each under its own
%% binder, so a chained alias reads as the conjunction of the whole chain with the outermost clause last. Renaming a
%% base's predicates onto this binder put them in its scope: `(type StartsA (NonEmpty len ...))` made `NonEmpty`'s
%% `(len s)` call the checked string, trapping "Not callable" on valid data and hiding the call from the R2 check.
xae_t12_refine_merge(Eb, B, Preds, Smap, Tpset) ->
    case al_truthy(xae_t12_refine_p(Eb, Smap, Tpset)) of
        true -> [al_car(Eb) | al_cons(B, (xae_t12_base_lvls(al_cdr(al_cdr(Eb)), al_car(al_cdr(Eb)), nil, nil) ++ Preds))];
        false -> [Eb | al_cons(B, Preds)]
    end.

%% Chain levels of an expanded refined base: its own levels as they are, then its outermost predicates gathered into
%% one level under its binder `bb`.
xae_t12_base_lvls(Ps, Bb, Lacc, Pacc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(case (Pacc =:= nil orelse Pacc =:= []) of
    true -> Lacc;
    false -> al_cons(['__xa_t12_lvl' | al_cons(Bb, lists:reverse(Pacc))], Lacc)
end);
        false -> case al_truthy(xae_t12_lvl_p(al_car(Ps))) of
            true -> xae_t12_base_lvls(al_cdr(Ps), Bb, al_cons(al_car(Ps), Lacc), Pacc);
            false -> xae_t12_base_lvls(al_cdr(Ps), Bb, Lacc, al_cons(al_car(Ps), Pacc))
        end
    end.

%% Validates a refinement in a type position: its base must be a legal non-parameterized type, and at least one
%% predicate must be present (the shape test already requires each to be a pair).
xae_t12_validate_refine(Texpr, Smap, Tpset, Effset) ->
    xae_validate_type_expr(al_car(Texpr), Smap, Tpset, Effset, nil, nil),
    case al_pairp(al_cdr(al_cdr(Texpr))) of
        true -> true;
        false -> xae_raise(("Type error: refinement " ++ xae_format_sexp(Texpr) ++ " needs at least one predicate"))
    end.

%% Module-pass check that a refinement head names a non-parameterized type, given the module rewriter's own
%% arity maps.  It is what keeps `(Pair2 k (list v))` on a two-parameter type from reading as a refinement.
% -spec xae_t12_mod_refine_base_arity_p(any(), any(), any(), any(), any()) -> boolean().
xae_t12_mod_refine_base_arity_p(Hd, Typs, Aliases, Modmap, Tpset) ->
    S = string:lowercase(al_str(Hd)),
    case (not maps:is_key(S, Tpset)) of
        true ->
            case xae_atomic_type_sym_p(Hd) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        Ar = xae_mod_lookup_type_arity(S, Typs, Aliases, Modmap),
                        ((not (Ar =:= nil orelse Ar =:= [])) andalso (Ar =:= 0))
                    end
            end;
        false -> nil
    end.

%% Same check against a module rewrite env, for the type and macro-template rewriters, the top-level types (slot 12)
%% included so a top-level refined base or two-parameter type is classified as the compiler does. The caller gates
%% this behind the cheap shape test, so the arity maps are only built for refinement-shaped nodes.
% -spec xae_t12_mod_refine_base_p(any(), any(), any()) -> boolean().
xae_t12_mod_refine_base_p(Hd, Tpset, Env) ->
    xae_t12_mod_refine_base_arity_p(
        Hd,
        map_merge(al_vec_get_or(Env, 12, #{}), xae_mod_all_types_map(Env)),
        al_at(Env, 5),
        al_at(Env, 6),
        Tpset
    ).

%% Cheap pre-test before any alias expansion: only a refinement expression itself, or a symbol naming a
%% non-generic alias, can expand into a refinement.  Every other annotation is left alone so a malformed one
%% keeps reporting its own diagnostic, in its own order.
% -spec xae_t12_maybe_refined_p(any(), any(), any()) -> boolean().
xae_t12_maybe_refined_p(Texpr, Smap, Tpset) ->
    case xae_t12_refine_p(Texpr, Smap, Tpset) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case is_atom(Texpr) of
                true ->
                    case (not (Texpr =:= nil orelse Texpr =:= [])) of
                        true ->
                            case (not al_truthy(xae_sym_bang_p(Texpr))) of
                                true ->
                                    case (not maps:is_key(string:lowercase(al_str(Texpr)), Tpset)) of
                                        true ->
                                            begin
                                                Arec = xae_lookup_alias(string:lowercase(al_str(Texpr)), Smap),
                                                ((not (Arec =:= nil orelse Arec =:= [])) andalso al_null(al_at(Arec, 0)))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Expands a surface type and, when it refines a base type, reports (binder-name . predicates); nil otherwise.
xae_t12_refine_of(Texpr, Smap, Tpset) ->
    case (not al_truthy(xae_t12_maybe_refined_p(Texpr, Smap, Tpset))) of
        true -> nil;
        false ->
            Et = xae_expand_type(Texpr, Smap, Tpset, #{}, #{}),
            case al_truthy(xae_t12_refine_p(Et, Smap, Tpset)) of
                true -> al_cons(string:lowercase(al_str(al_car(al_cdr(Et)))), al_cdr(al_cdr(Et)));
                false -> nil
            end
    end.

%% Refinement predicates of a type annotation rewritten onto a concrete name: a parameter, a field, `result`,
%% or a nullable `(? T)` wrapper (enforced whenever the value is non-nil).
xae_t12_preds_for(Texpr, Smap, Tpset, To) ->
    case ((is_list(Texpr) andalso Texpr =/= []) andalso
        is_atom(al_car(Texpr)) andalso
        (not al_null(al_car(Texpr))) andalso
        (string:lowercase(al_str(al_car(Texpr))) =:= "?") andalso
        al_pairp(al_cdr(Texpr)) andalso
        al_null(al_cdr(al_cdr(Texpr)))) of
        true ->
            Inner = xae_t12_preds_for(al_car(al_cdr(Texpr)), Smap, Tpset, To),
            case (Inner =:= nil orelse Inner =:= []) of
                true -> nil;
                false -> [['if', [null, To], true, xae_t12_conj(Inner)]]
            end;
        false ->
            R = xae_t12_refine_of(Texpr, Smap, Tpset),
            case (R =:= nil orelse R =:= []) of
                true ->
                    Rp = xae_t15_rec_refine_preds(Texpr, Smap, Tpset, To),
                    case (Rp =:= nil orelse Rp =:= []) of
                        true -> xae_t12e_ctr_preds_for(Texpr, Smap, Tpset, To, #{});
                        false -> Rp
                    end;
                false -> xae_t12_lvl_preds(al_cdr(R), al_car(R), To, nil)
            end
    end.

%% Rewrites a refinement's predicates onto `to`: a chain level's from that level's own binder, the outermost ones
%% from `b`, so no level is ever rebound under another level's binder.
% -spec xae_t12_lvl_preds(any(), string(), any(), any()) -> any().
xae_t12_lvl_preds(Ps, B, To, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xae_t12_lvl_p(al_car(Ps))) of
            true -> xae_t12_lvl_preds(
                al_cdr(Ps),
                B,
                To,
                xae_rev_append(
                    xae_t12_subst_preds(
                        al_cdr(al_cdr(al_car(Ps))),
                        string:lowercase(al_str(al_car(al_cdr(al_car(Ps))))),
                        To,
                        nil
                    ),
                    Acc
                )
            );
            false -> xae_t12_lvl_preds(al_cdr(Ps), B, To, al_cons(xae_t12_rebind_pred(al_car(Ps), B, To), Acc))
        end
    end.

%% One `(let ((b to)) p ...)` form per chain level of a refinement's predicate list, the outermost level last: the
%% capture-free shape the use-site hygiene scan reads, each level under its own binder exactly as the compiler's.
% -spec xae_t12_lvl_lets(any(), string(), any(), any(), any()) -> any().
xae_t12_lvl_lets(Ps, B, To, Acc, Outer) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(case (Outer =:= nil orelse Outer =:= []) of
    true -> Acc;
    false -> al_cons(['let' | al_cons([[al_sym(B), To]], lists:reverse(Outer))], Acc)
end);
        false -> case al_truthy(xae_t12_lvl_p(al_car(Ps))) of
            true -> xae_t12_lvl_lets(
                al_cdr(Ps),
                B,
                To,
                al_cons(['let' | al_cons([[al_car(al_cdr(al_car(Ps))), To]], al_cdr(al_cdr(al_car(Ps))))], Acc),
                Outer
            );
            false -> xae_t12_lvl_lets(al_cdr(Ps), B, To, Acc, al_cons(al_car(Ps), Outer))
        end
    end.

%% Conjoins a refinement's predicates into one expression (implicit conjunction), or nil when there are none.
xae_t12_conj(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Ps)) of
            true -> al_car(Ps);
            false -> al_cons('and', Ps)
        end
    end.

%% Collects refinement predicates for every slot of a multi-value `(values T0 T1 ...)` return annotation.
% -spec xae_t12_values_ret_preds(any(), integer(), any(), any(), any()) -> any().
xae_t12_values_ret_preds(Slots, Idx, Smap, Tpset, Acc) ->
    case (not (is_list(Slots) andalso Slots =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Rsym = case (Idx =:= 0) of
                true -> result;
                false -> al_sym(("__xa_cr" ++ al_str(Idx)))
            end,
            Ps = xae_t12_preds_for(al_car(Slots), Smap, Tpset, Rsym),
            xae_t12_values_ret_preds(al_cdr(Slots), al_wrap((Idx + 1)), Smap, Tpset, xae_rev_append(Ps, Acc))
    end.

%% Splits a refinement return annotation (`-> Port`, `-> (? Port)`, `-> (values Port ...)`, or inline) into its
%% base type and the conjunction of its predicates over `result` / `__xa_cr<k>`; nil when unrefined.
xae_t12_ret_refine(Rawret, Smap, Tpset) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        is_atom(al_car(Rawret)) andalso
        (not al_null(al_car(Rawret))) andalso
        (string:lowercase(al_str(al_car(Rawret))) =:= "values") andalso
        al_pairp(al_cdr(Rawret))) of
        true ->
            Vps = xae_t12_values_ret_preds(al_cdr(Rawret), 0, Smap, Tpset, nil),
            case (Vps =:= nil orelse Vps =:= []) of
                true -> nil;
                false -> al_cons(Rawret, xae_t12_conj(Vps))
            end;
        false ->
            Ps = xae_t12_preds_for(Rawret, Smap, Tpset, result),
            case (Ps =:= nil orelse Ps =:= []) of
                true -> nil;
                false ->
                    al_cons(case al_truthy(xae_t12_refine_p(Rawret, Smap, Tpset)) of
    true -> al_car(Rawret);
    false -> Rawret
end, xae_t12_conj(Ps))
            end
    end.

%% Enforces a typed `let` / `let*` / `bind` binder's refinement predicate under `--check-contracts`.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t12_check_typed_binder(any(), xae_lenv(), any(), string()) -> any().
xae_t12_check_typed_binder(Lhs, Lenv, Genv, Who) ->
    case (al_truthy(xae_genv_ctr(Genv)) andalso
        (is_list(Lhs) andalso Lhs =/= []) andalso
        is_atom(al_car(Lhs)) andalso
        (not al_null(al_car(Lhs))) andalso
        al_pairp(al_cdr(Lhs)) andalso
        al_null(al_cdr(al_cdr(Lhs)))) of
        true ->
            Smap = xae_genv_structs(Genv),
            Tsent = xae_lenv_find('__xa_tscope', Lenv),
            Tpset = case (Tsent =:= nil orelse Tsent =:= []) of
                true -> #{};
                false -> al_car(al_cdr(Tsent))
            end,
            Ps = xae_t12_preds_for(al_car(al_cdr(Lhs)), Smap, Tpset, al_car(Lhs)),
            case (Ps =:= nil orelse Ps =:= []) of
                true -> {values, true, Genv};
                false -> xae_check_contract_list(Ps, Lenv, Genv, Who, Who)
            end;
        false -> {values, true, Genv}
    end.

%% Enforces every refined typed binder of a `bind` / `mv-let` binder list under `--check-contracts`.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_t12_check_bind_list(any(), xae_lenv(), any(), string()) -> any().
xae_t12_check_bind_list(RawVars, Lenv, Genv, Who) ->
    case ((not al_truthy(xae_genv_ctr(Genv))) orelse (not (is_list(RawVars) andalso RawVars =/= []))) of
        true -> {values, true, Genv};
        false ->
            {values, _Ok, Ng} = xae_t12_check_typed_binder(al_car(RawVars), Lenv, Genv, Who),
            xae_t12_check_bind_list(al_cdr(RawVars), Lenv, Ng, Who)
    end.

%% Binds single or multi-value return slots (`result`, `__xa_cr1`, ...) into `call-lenv` for `ensures` checking.
% -spec xae_t12_bind_ens_results(any(), xae_lenv()) -> xae_lenv().
xae_t12_bind_ens_results(Res, CallLenv) ->
    case al_truthy(xae_mvp(Res)) of
        true -> xae_t12_bind_ens_slots(al_cdr(Res), 0, CallLenv);
        false -> al_cons(al_cons(result, xae_single(Res)), CallLenv)
    end.

%% Helper binding positional multi-value slots into `env` for `ensures` evaluation.
% -spec xae_t12_bind_ens_slots(any(), integer(), xae_lenv()) -> xae_lenv().
xae_t12_bind_ens_slots(Vals, Idx, Env) ->
    case (not (is_list(Vals) andalso Vals =/= [])) of
        true -> Env;
        false ->
            Rsym = case (Idx =:= 0) of
                true -> result;
                false -> al_sym(("__xa_cr" ++ al_str(Idx)))
            end,
            xae_t12_bind_ens_slots(al_cdr(Vals), al_wrap((Idx + 1)), al_cons(al_cons(Rsym, al_car(Vals)), Env))
    end.

%% Conjoins the predicates of a refined type heading a two-element `-> (T pred)` return ahead of its inline predicate,
%% given the `(base . pred)` split of that return, and strips the refinement off the base: `-> (Port (< result 100))`
%% checks `Port` as well, as the compiler's `xa-ref-rw-ret` does, where only the inline bound was checked and `(f 0)`
%% passed `--check-contracts`. The head may be any refined type, an inline spec `(i64 q (> q 0))` or a nullable
%% `(? Even)` / `(? (i64 q ...))` included: those were left out, so their predicates were silently dropped.
xae_t12_ret_alias2(Rp, Smap, Tpset) ->
    case al_null(al_cdr(Rp)) of
        true -> Rp;
        false ->
            Ps = xae_t12_preds_for(al_car(Rp), Smap, Tpset, result),
            case (Ps =:= nil orelse Ps =:= []) of
                true -> Rp;
                false -> al_cons(xae_t12_unrefine(al_car(Rp), Smap), xae_t12_conj((Ps ++ [al_cdr(Rp)])))
            end
    end.

%% A type expression with every refinement replaced by its base type, at any depth: the type a trait or impl
%% signature check compares, since the compiler desugars `(x Port)` and `(x (i64 r (> r 0)))` to an `i64` parameter
%% plus a contract before it compares an impl against its trait. A `fn` parameter list is a list of types, never
%% itself a refinement (`(i64 str (list i64))` only looks like one).
xae_t12_unrefine(Ty, Smap) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> Ty;
        false -> case al_truthy(xae_t12_refine_p(Ty, Smap, #{})) of
            true -> xae_t12_unrefine(al_car(Ty), Smap);
            false -> case (is_atom(al_car(Ty)) andalso
                (not al_null(al_car(Ty))) andalso
                al_pairp(al_cdr(Ty)) andalso
                al_pairp(al_car(al_cdr(Ty))) andalso
                al_truthy(begin
                    H = string:lowercase(al_str(al_car(Ty))),
                    ((H =:= "fn") orelse (H =:= "function"))
                end)) of
                true -> [al_car(Ty) | al_cons(xae_t12_unrefine_list(al_car(al_cdr(Ty)), Smap, nil), xae_t12_unrefine_list(al_cdr(al_cdr(Ty)), Smap, nil))];
                false -> xae_t12_unrefine_list(Ty, Smap, nil)
            end
        end
    end.

%% Spine walk of `xae-t12-unrefine` over the elements of one type expression (a dotted tail is kept as it is).
xae_t12_unrefine_list(Xs, Smap, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_t12_unrefine_list(al_cdr(Xs), Smap, al_cons(xae_t12_unrefine(al_car(Xs), Smap), Acc));
        false -> xae_rev_onto(Acc, Xs)
    end.

%% Constructor `requires` clauses for a declaration's fields: each refined field's predicates rewritten onto that
%% field's own constructor parameter, in field order.
xae_t12_field_reqs(RawFields, Fields, Smap, Tpset) ->
    case ((not (is_list(RawFields) andalso RawFields =/= [])) orelse
        (not (is_list(Fields) andalso Fields =/= []))) of
        true -> nil;
        false ->
            (case (al_pairp(al_car(RawFields)) andalso al_pairp(al_cdr(al_car(RawFields)))) of
    true -> xae_t12_preds_for(al_car(al_cdr(al_car(RawFields))), Smap, Tpset, al_car(Fields));
    false -> nil
end ++ xae_t12_field_reqs(al_cdr(RawFields), al_cdr(Fields), Smap, Tpset))
    end.

%% Per-field `requires` clauses for the generated functional updaters, rewritten onto the updater's reserved
%% `__xa_snv` parameter (the compiler's name): a user-visible `nv` was captured by a field predicate calling `nv`.
xae_t12_field_upd_reqs(RawFields, Smap, Tpset) ->
    case (not (is_list(RawFields) andalso RawFields =/= [])) of
        true -> nil;
        false ->
            al_cons(case (al_pairp(al_car(RawFields)) andalso al_pairp(al_cdr(al_car(RawFields)))) of
    true -> xae_t12_preds_for(al_car(al_cdr(al_car(RawFields))), Smap, Tpset, '__xa_snv');
    false -> nil
end, xae_t12_field_upd_reqs(al_cdr(RawFields), Smap, Tpset))
    end.

%% Lexical environment a generated struct or ADT helper closes over: the declaration's type parameters as the
%% `__xa_tscope` a generic definition's closure carries, so a field invariant's `(lambda ((y E)) ...)` validates `E` as
%% the parameter under `--check-contracts` instead of failing "unknown type e"; nil for a non-generic declaration.
xae_t12_tscope(Tpset) ->
    case (al_len(Tpset) =:= 0) of
        true -> nil;
        false -> [['__xa_tscope' | al_cons(Tpset, #{})]]
    end.

%% Base type of a refined annotation: its alias-expanded form with every refinement stripped, a `(struct X)` read as `X`.
xae_t12_base_type(Texpr, Smap, Tpset) ->
    xae_type_unstruct(xae_t12_unrefine(xae_expand_type(Texpr, Smap, Tpset, #{}, #{}), Smap)).

%% Desugars one trait method signature's refinements into the contract clauses the trait carries onto every impl of the
%% method, overriding or inheriting, as the compiler's `xa-ref-rw-trait` does: a refined `(x T)` parameter keeps its base
%% type plus a `(requires pred)` clause, a refined return (`-> Even`, `-> (i64 r (> r 0))`, a two-element `-> (Even pred)`)
%% its base type plus an `(ensures pred)` clause, ahead of the method's own contracts. Returns `#(params ret contracts)`.
%% Comparing the impl with the refined types left the predicates out: `(y (i64 p (> p 0)))` and `-> Even` were accepted
%% and silently dropped under `--check-contracts` while every compiled build rejected the impl.
xae_t12_trait_sig(Params, Ret, Ctrs, Smap, Tpset) ->
    {values, Ps, Reqs} = xae_t12_trait_params(Params, Smap, Tpset, nil, nil),
    Rr = xae_t12_trait_ret(Ret, Smap, Tpset),
    al_vec([
        Ps,
        case (Rr =:= nil orelse Rr =:= []) of
            true -> Ret;
            false -> al_car(Rr)
        end,
        (Reqs ++ (case (Rr =:= nil orelse Rr =:= []) of
            true -> nil;
            false -> [[ensures, al_cdr(Rr)]]
        end ++ Ctrs))
    ]).

%% Parameters of a trait method with each refined `(x T)` entry at its base type, and a `(requires p)` clause for every
%% predicate of each refined entry, in order. Any other entry stays verbatim for the parameter checks.
xae_t12_trait_params(Ps, Smap, Tpset, Pacc, Racc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> {values, lists:reverse(Pacc), lists:reverse(Racc)};
        false ->
            P = al_car(Ps),
            Preds = case ((is_list(P) andalso P =/= []) andalso
                is_atom(al_car(P)) andalso
                (not al_null(al_car(P))) andalso
                al_pairp(al_cdr(P)) andalso
                al_null(al_cdr(al_cdr(P)))) of
                true -> xae_t12_preds_for(al_car(al_cdr(P)), Smap, Tpset, al_car(P));
                false -> nil
            end,
            case (Preds =:= nil orelse Preds =:= []) of
                true -> xae_t12_trait_params(al_cdr(Ps), Smap, Tpset, al_cons(P, Pacc), Racc);
                false ->
                    xae_t12_trait_params(
                        al_cdr(Ps),
                        Smap,
                        Tpset,
                        al_cons([al_car(P), xae_t12_base_type(al_car(al_cdr(P)), Smap, Tpset)], Pacc),
                        xae_t12_reqs_onto(Preds, Racc)
                    )
            end
    end.

%% Pushes one `(requires p)` clause per predicate onto a reversed clause list.
xae_t12_reqs_onto(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> xae_t12_reqs_onto(al_cdr(Ps), al_cons([requires, al_car(Ps)], Acc))
    end.

%% Base type and `result` predicate of a refined trait method return, the split the compiler's `xa-ref-trait-ret` makes: a
%% refined alias or inline spec, or a two-element `(T pred)` over a refined type `T` (an alias, an inline spec or a
%% nullable `(? ...)` of either) whose `pred` is a call form or `result` (`xae-split-ret-refinement-tp`); nil for any
%% other return, a plain two-element `(T pred)` and an ill-formed `(Even b)` included, which stay in the signature as
%% written.
xae_t12_trait_ret(Ret, Smap, Tpset) ->
    Rr = xae_t12_ret_refine(Ret, Smap, Tpset),
    case (not (Rr =:= nil orelse Rr =:= [])) of
        true -> al_cons(xae_t12_base_type(Ret, Smap, Tpset), al_cdr(Rr));
        false -> case ((is_list(Ret) andalso Ret =/= []) andalso
            (xae_proper_list_len_loop(Ret, 0) =:= 2) andalso
            (not al_null(al_car(Ret))) andalso
            al_truthy(xae_t12_ret_pred_form_p(al_car(al_cdr(Ret)), Smap, Tpset))) of
            true -> Aps = xae_t12_preds_for(al_car(Ret), Smap, Tpset, result),
            case (Aps =:= nil orelse Aps =:= []) of
                true -> nil;
                false -> al_cons(xae_t12_base_type(al_car(Ret), Smap, Tpset), xae_t12_conj((Aps ++ [al_car(al_cdr(Ret))])))
            end;
            false -> nil
        end
    end.

%% True when the second element `p0` of a two-element `(T p0)` return can be its predicate, as
%% `xae-split-ret-refinement-tp` splits one: a call form, never a quoted datum `'foo` (a singleton type), or the bare
%% `result` unless a type parameter or a 0-arity type of that name hides it.
% -spec xae_t12_ret_pred_form_p(any(), any(), any()) -> boolean().
xae_t12_ret_pred_form_p(P0, Smap, Tpset) ->
    case ((is_list(P0) andalso P0 =/= []) andalso (not al_truthy(xae_t12_quote_type_p(P0)))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (P0 =:= result) of
                true ->
                    case (not maps:is_key("result", Tpset)) of
                        true ->
                            begin
                                Ar = xae_lookup_tdecl_arity("result", Smap),
                                ((Ar =:= nil orelse Ar =:= []) orelse (not (Ar =:= 0)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when a lowercase name is one of a closed union's singleton members.
% -spec xae_t12_mem_p(string(), any()) -> boolean().
xae_t12_mem_p(S, Mems) ->
    case (is_list(Mems) andalso Mems =/= []) of
        true ->
            case (al_car(Mems) =:= S) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t12_mem_p(S, al_cdr(Mems))
            end;
        false -> nil
    end.

%% Seed a string membership map from `keys` for O(N) missing-member scanning.
% local
xae_t12_key_set(Ks, M) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> M;
        false -> xae_t12_key_set(al_cdr(Ks), al_put(M, al_car(Ks), true))
    end.

%% Map-backed O(N) loop collecting uncovered singleton union members in declaration order.
% local
xae_t12_missing_set(Mems, Kset, Acc) ->
    case (not (is_list(Mems) andalso Mems =/= [])) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Mems), Kset) of
            true -> xae_t12_missing_set(al_cdr(Mems), Kset, Acc);
            false -> xae_t12_missing_set(al_cdr(Mems), Kset, al_cons(al_car(Mems), Acc))
        end
    end.

%% Members of a closed union that no `case` arm key covers, in declaration order.
xae_t12_missing(Mems, Keys, Acc) ->
    xae_t12_missing_set(Mems, xae_t12_key_set(Keys, #{}), Acc).

%% Collect `'member` chunks in O(N) time for singleton union formatting.
% local
xae_t12_mems_chunks(Mems, Acc) ->
    case (not (is_list(Mems) andalso Mems =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t12_mems_chunks(al_cdr(Mems), al_cons(("'" ++ al_car(Mems)), Acc))
    end.

%% Renders a singleton member list as the `'get | 'post` spelling used in every T12 case diagnostic.
% -spec xae_t12_mems_name(any(), string()) -> string().
xae_t12_mems_name(Mems, Acc) ->
    Joined = string_join(xae_t12_mems_chunks(Mems, nil), " | "),
    case (Acc =:= "") of
        true -> Joined;
        false -> case (Joined =:= "") of
            true -> Acc;
            false -> (Acc ++ " | " ++ Joined)
        end
    end.

%% Collects the singleton member names of a closed union, or nil when any member is not a singleton (a mixed
%% union such as `(or 'ok str)` is deliberately not exhaustiveness-checked).
xae_t12_singleton_members(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (not al_truthy(xae_t12_quote_type_p(al_car(Ms)))) of
            true -> nil;
            false -> Nm = xae_t12_singleton_name(al_car(Ms)),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false -> xae_t12_singleton_members(al_cdr(Ms), al_cons(Nm, Acc))
            end
        end
    end.

%% Static type of an already-expanded annotation for the T12 audits in O(N) without re-expanding nested containers.
% local
xae_t12_static_ty_exp(Et, Noms) ->
    case al_truthy(xae_t12_quote_type_p(Et)) of
        true -> Nm = xae_t12_singleton_name(Et),
        case (Nm =:= nil orelse Nm =:= []) of
            true -> nil;
            false -> [syms | [Nm]]
        end;
        false -> case ((is_list(Et) andalso Et =/= []) andalso is_atom(al_car(Et)) andalso (not al_null(al_car(Et)))) of
            true -> Hd = string:lowercase(al_str(al_car(Et))),
            case (Hd =:= "or") of
                true -> Ms = xae_t12_singleton_members(al_cdr(Et), nil),
                case (Ms =:= nil orelse Ms =:= []) of
                    true ->
                        Nm_1 = xae_t12_union_nom(al_cdr(Et), Noms),
                        case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                            true -> nil;
                            false -> al_cons(nom, Nm_1)
                        end;
                    false -> al_cons(syms, Ms)
                end;
                false -> case ((Hd =:= "?") andalso al_pairp(al_cdr(Et)) andalso al_null(al_cdr(al_cdr(Et)))) of
                    true -> In = xae_t12_static_ty_exp(al_car(al_cdr(Et)), Noms),
                    case (In =:= nil orelse In =:= []) of
                        true -> nil;
                        false -> al_cons(opt, In)
                    end;
                    false -> case (((Hd =:= "list") orelse (Hd =:= "vec") orelse (Hd =:= "pvec")) andalso al_pairp(al_cdr(Et))) of
                        true -> El = xae_t12_static_ty_exp(al_car(al_cdr(Et)), Noms),
                        case (El =:= nil orelse El =:= []) of
                            true -> nil;
                            false -> al_cons(cont, El)
                        end;
                        false -> case ((Hd =:= "pair") andalso
                            al_pairp(al_cdr(Et)) andalso
                            al_pairp(al_cdr(al_cdr(Et))) andalso
                            al_null(al_cdr(al_cdr(al_cdr(Et))))) of
                            true -> A = xae_t12_static_ty_exp(al_car(al_cdr(Et)), Noms),
                            B = xae_t12_static_ty_exp(al_nth(2, Et), Noms),
                            case ((A =:= nil orelse A =:= []) andalso (B =:= nil orelse B =:= [])) of
                                true -> nil;
                                false -> [pair | al_cons(A, B)]
                            end;
                            false -> nil
                        end
                    end
                end
            end;
            false -> case (is_atom(Et) andalso
                (not (Et =:= nil orelse Et =:= [])) andalso
                maps:is_key(string:lowercase(al_str(Et)), Noms)) of
                true -> al_cons(nom, string:lowercase(al_str(Et)));
                false -> nil
            end
        end
    end.

%% Static type of one annotation for the T12 audits, expanding aliases once at entry.
xae_t12_static_ty(Texpr, Smap, Tpset, Noms) ->
    xae_t12_static_ty_exp(xae_expand_type(Texpr, Smap, Tpset, #{}, #{}), Noms).

%% First declared struct or ADT member of a closed union, so narrowing a union away is not a back door into a
%% struct value: the store seal fires on `(or Pt1 Pt2)` exactly as it does on `Pt1`.
xae_t12_union_nom(Ms, Noms) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Ms)) andalso
            (not al_null(al_car(Ms))) andalso
            maps:is_key(string:lowercase(al_str(al_car(Ms))), Noms)) of
            true -> string:lowercase(al_str(al_car(Ms)));
            false -> xae_t12_union_nom(al_cdr(Ms), Noms)
        end
    end.

xae_t12_case_keys(Cls, Acc, Dflt) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> {values, lists:reverse(Acc), Dflt};
        false ->
            Cl = al_car(Cls),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xae_t12_case_keys(al_cdr(Cls), Acc, Dflt);
                false ->
                    Chd = al_car(Cl),
                    case (is_atom(Chd) andalso
                        (not (Chd =:= nil orelse Chd =:= [])) andalso
                        al_truthy(begin
                            S = string:lowercase(al_str(Chd)),
                            ((S =:= "else") orelse (S =:= "t"))
                        end)) of
                        true -> xae_t12_case_keys(al_cdr(Cls), Acc, true);
                        false -> case ((is_list(Chd) andalso Chd =/= []) andalso al_truthy(xae_case_proper_p(Chd))) of
                            true -> xae_t12_case_keys(al_cdr(Cls), xae_rev_append(Chd, Acc), Dflt);
                            false -> case (Chd =:= nil orelse Chd =:= []) of
                                true -> xae_t12_case_keys(al_cdr(Cls), Acc, Dflt);
                                false -> xae_t12_case_keys(al_cdr(Cls), al_cons(Chd, Acc), Dflt)
                            end
                        end
                    end
            end
    end.

%% Rejects the `(quote s)` key spelling: `case` datums are unevaluated, so it compares against a two-element
%% list and can never match the symbol the scrutinee holds.
xae_t12_reject_quoted_key(K) ->
    Nm = xae_t12_singleton_name(K),
    xae_raise(
        ("Type error: case key " ++ xae_format_sexp(K) ++ " never matches a symbol (case keys are unevaluated datums); write the bare key (" ++ case (Nm =:= nil orelse Nm =:= []) of
            true -> "sym";
            false -> Nm
        end ++ ")")
    ).

%% Checks each `case` key of a closed singleton-union scrutinee: non-members are unreachable and repeats are
%% duplicates, whether they repeat across arms or inside one arm's key list. `open` (a catch-all over a lone
%% singleton, matching the compiler's open dispatch) skips the reachability test but still rejects quoted
%% and repeated keys.
xae_t12_chk_case_keys(Keys, Mems, Seen, Open) ->
    case (not (is_list(Keys) andalso Keys =/= [])) of
        true -> true;
        false ->
            K = al_car(Keys),
            case al_truthy(xae_t12_quote_type_p(K)) of
                true -> xae_t12_reject_quoted_key(K);
                false -> case (al_truthy(Open) andalso (not (is_atom(K) andalso (not (K =:= nil orelse K =:= []))))) of
                    true -> xae_t12_chk_case_keys(al_cdr(Keys), Mems, Seen, Open);
                    false -> case (not (is_atom(K) andalso (not (K =:= nil orelse K =:= [])))) of
                        true -> xae_raise(("Type error: unreachable case arm key " ++ xae_format_sexp(K) ++ ": not a member of " ++ xae_t12_mems_name(Mems, "")));
                        false -> case maps:is_key(string:lowercase(al_str(K)), Seen) of
                            true -> xae_raise(("Type error: duplicate case arm key '" ++ string:lowercase(al_str(K))));
                            false -> case ((not al_truthy(Open)) andalso
                                (not al_truthy(xae_t12_mem_p(string:lowercase(al_str(K)), Mems)))) of
                                true -> xae_raise(("Type error: unreachable case arm key '" ++ string:lowercase(al_str(K)) ++ ": not a member of " ++ xae_t12_mems_name(Mems, "")));
                                false -> xae_t12_chk_case_keys(al_cdr(Keys), Mems, al_put(Seen, string:lowercase(al_str(K)), true), Open)
                            end
                        end
                    end
                end
            end
    end.

%% Lowercase names of the collected `case` keys, for the coverage comparison against the union's members.
xae_t12_key_names(Keys, Acc) ->
    case (not (is_list(Keys) andalso Keys =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t12_key_names(al_cdr(Keys), al_cons(string:lowercase(al_str(al_car(Keys))), Acc))
    end.

%% Full static audit of one `case` over a closed singleton union: key legality, then coverage when no default arm
%% absorbs the remaining members. Declared 2+ member unions (`inf` = nil) keep reachability under a catch-all,
%% while narrowed/inferred unions (`inf` = t) and lone singletons get the open scan.
% -spec xae_t12_chk_case_arms(any(), any(), boolean()) -> any().
xae_t12_chk_case_arms(Mems, Cls, Inf) ->
    {values, Keys, Dflt} = xae_t12_case_keys(Cls, nil, nil),
    xae_t12_chk_case_keys(
        Keys,
        Mems,
        #{},
        case al_truthy(Dflt) of
            true ->
                case Inf of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not al_pairp(al_cdr(Mems)))
                end;
            false -> nil
        end
    ),
    case al_truthy(Dflt) of
        true -> true;
        false ->
            Miss = xae_t12_missing(Mems, xae_t12_key_names(Keys, nil), nil),
            case (Miss =:= nil orelse Miss =:= []) of
                true -> true;
                false -> xae_raise(("Type error: non-exhaustive case over " ++ xae_t12_mems_name(Mems, "") ++ ": missing " ++ xae_t12_mems_name(Miss, "")))
            end
    end.

%% Looks up the audited static type a name carries in the current scope, or nil for anything untracked.
xae_t12_env_ty(X, Env) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> maps:get(string:lowercase(al_str(X)), Env, nil);
        false -> nil
    end.

%% Drops one member name from a closed singleton member list.
% -spec xae_t12_drop_mem(string(), any(), any()) -> any().
xae_t12_drop_mem(Nm, Mems, Acc) ->
    case (not (is_list(Mems) andalso Mems =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Mems) =:= Nm) of
            true -> xae_t12_drop_mem(Nm, al_cdr(Mems), Acc);
            false -> xae_t12_drop_mem(Nm, al_cdr(Mems), al_cons(al_car(Mems), Acc))
        end
    end.

%% Extracts `(var-key . sym-name)` from an `(eq x 's)` / `(equal 's x)` test, else nil.
xae_t12_eq_pair(Args) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))))) of
        true -> nil;
        false ->
            A = al_car(Args),
            B = al_car(al_cdr(Args)),
            An = case al_truthy(xae_t12_quote_type_p(A)) of
                true -> xae_t12_singleton_name(A);
                false -> nil
            end,
            Bn = case al_truthy(xae_t12_quote_type_p(B)) of
                true -> xae_t12_singleton_name(B);
                false -> nil
            end,
            case ((An =:= nil orelse An =:= []) andalso
                (not (Bn =:= nil orelse Bn =:= [])) andalso
                is_atom(A) andalso
                (not (A =:= nil orelse A =:= []))) of
                true -> al_cons(string:lowercase(al_str(A)), Bn);
                false -> case ((Bn =:= nil orelse Bn =:= []) andalso
                    (not (An =:= nil orelse An =:= [])) andalso
                    is_atom(B) andalso
                    (not (B =:= nil orelse B =:= []))) of
                    true -> al_cons(string:lowercase(al_str(B)), An);
                    false -> nil
                end
            end
    end.

%% Narrows a closed singleton union (or optional wrapper around one) under an equality test and branch polarity.
% -spec xae_t12_narrow_sym_ty(any(), string(), boolean()) -> any().
xae_t12_narrow_sym_ty(Ty, Nm, Pol) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> Ty;
        false -> case (al_car(Ty) =:= opt) of
            true -> In = xae_t12_narrow_sym_ty(al_cdr(Ty), Nm, Pol),
            case al_truthy(Pol) of
                true -> In;
                false -> case (In =:= nil orelse In =:= []) of
                    true -> nil;
                    false -> al_cons(opt, In)
                end
            end;
            false -> case ((al_car(Ty) =:= syms) orelse (al_car(Ty) =:= 'syms-inf')) of
                true -> Ms = al_cdr(Ty),
                case al_truthy(Pol) of
                    true ->
                        case al_truthy(xae_t12_mem_p(Nm, Ms)) of
                            true -> ['syms-inf' | [Nm]];
                            false -> Ty
                        end;
                    false ->
                        Rest = xae_t12_drop_mem(Nm, Ms, nil),
                        case (Rest =:= nil orelse Rest =:= []) of
                            true -> Ty;
                            false -> al_cons('syms-inf', Rest)
                        end
                end;
                false -> Ty
            end
        end
    end.

%% Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists.
% local
xae_t12_rev_prefix(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Acc;
        false -> xae_t12_rev_prefix(al_cdr(Cs), al_cons(al_car(Cs), Acc))
    end.

%% Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`.
% local
% -spec xae_t12_push_pol(any(), boolean(), any()) -> any().
xae_t12_push_pol(Rcs, Pol, Stk) ->
    case (Rcs =:= nil orelse Rcs =:= []) of
        true -> Stk;
        false -> xae_t12_push_pol(al_cdr(Rcs), Pol, al_cons(al_cons(al_car(Rcs), Pol), Stk))
    end.

%% Explicit-stack worker applying flow-sensitive narrowing for `if`/`cond`/`and`/`or`/`not`/`null`/`eq`/`equal`.
% local
xae_t12_narrow_work(Stk, Env) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (al_len(Env) =:= 0)) of
        true -> Env;
        false ->
            CondE = al_car(al_car(Stk)),
            Pol = al_cdr(al_car(Stk)),
            Rest = al_cdr(Stk),
            case (is_atom(CondE) andalso (not (CondE =:= nil orelse CondE =:= []))) of
                true -> K = string:lowercase(al_str(CondE)),
                Ty = maps:get(K, Env, nil),
                xae_t12_narrow_work(
                    Rest,
                    case (al_truthy(Pol) andalso (is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= opt)) of
                        true -> al_put(Env, K, al_cdr(Ty));
                        false -> Env
                    end
                );
                false -> case (not ((is_list(CondE) andalso CondE =/= []) andalso
                    is_atom(al_car(CondE)) andalso
                    (not al_null(al_car(CondE))))) of
                    true -> xae_t12_narrow_work(Rest, Env);
                    false -> Hn = string:lowercase(al_str(al_car(CondE))),
                    Args = al_cdr(CondE),
                    case maps:is_key(Hn, Env) of
                        true -> xae_t12_narrow_work(Rest, Env);
                        false -> case ((Hn =:= "not") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_null(al_cdr(al_cdr(CondE)))) of
                            true -> xae_t12_narrow_work(al_cons(al_cons(al_car(Args), (not al_truthy(Pol))), Rest), Env);
                            false -> case ((Hn =:= "and") andalso al_truthy(Pol)) of
                                true -> xae_t12_narrow_work(xae_t12_push_pol(xae_t12_rev_prefix(Args, nil), true, Rest), Env);
                                false -> case ((Hn =:= "or") andalso (not al_truthy(Pol))) of
                                    true -> xae_t12_narrow_work(xae_t12_push_pol(xae_t12_rev_prefix(Args, nil), nil, Rest), Env);
                                    false -> case ((Hn =:= "null") andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_null(al_cdr(Args)) andalso
                                        is_atom(al_car(Args)) andalso
                                        (not al_null(al_car(Args)))) of
                                        true -> K_1 = string:lowercase(al_str(al_car(Args))),
                                        Ty_1 = maps:get(K_1, Env, nil),
                                        xae_t12_narrow_work(
                                            Rest,
                                            case ((not al_truthy(Pol)) andalso
                                                (is_list(Ty_1) andalso Ty_1 =/= []) andalso
                                                (al_car(Ty_1) =:= opt)) of
                                                true -> al_put(Env, K_1, al_cdr(Ty_1));
                                                false -> Env
                                            end
                                        );
                                        false -> case ((Hn =:= "eq") orelse (Hn =:= "equal")) of
                                            true -> Pr = xae_t12_eq_pair(Args),
                                            case (Pr =:= nil orelse Pr =:= []) of
                                                true -> xae_t12_narrow_work(Rest, Env);
                                                false ->
                                                    Ty_2 = maps:get(al_car(Pr), Env, nil),
                                                    xae_t12_narrow_work(
                                                        Rest,
                                                        case (Ty_2 =:= nil orelse Ty_2 =:= []) of
                                                            true -> Env;
                                                            false -> al_put(Env, al_car(Pr), xae_t12_narrow_sym_ty(Ty_2, al_cdr(Pr), Pol))
                                                        end
                                                    )
                                            end;
                                            false -> xae_t12_narrow_work(Rest, Env)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Applies flow-sensitive narrowing for unshadowed `if` / `cond` / `and` / `or` / `not` / `null` / `eq` / `equal` to `env`.
% -spec xae_t12_narrow_env(any(), boolean(), any()) -> any().
xae_t12_narrow_env(CondE, Pol, Env) ->
    case (al_len(Env) =:= 0) of
        true -> Env;
        false -> xae_t12_narrow_work([al_cons(CondE, Pol)], Env)
    end.

%% Finds the parameter index whose raw type equals generic type parameter `tp`, or -1.
% -spec xae_t12_find_tparam_idx(any(), string(), integer()) -> integer().
xae_t12_find_tparam_idx(Ptys, Tp, Idx) ->
    case (not (is_list(Ptys) andalso Ptys =/= [])) of
        true -> -1;
        false -> case (is_atom(al_car(Ptys)) andalso
            (not al_null(al_car(Ptys))) andalso
            (string:lowercase(al_str(al_car(Ptys))) =:= Tp)) of
            true -> Idx;
            false -> xae_t12_find_tparam_idx(al_cdr(Ptys), Tp, al_wrap((Idx + 1)))
        end
    end.

%% Resolves the audited static type of a scrutinee expression: a local variable, unshadowed container read,
%% or unshadowed annotated/generic call.
xae_t12_expr_ty(E, Env, Fsigs, Smap, Noms) ->
    case (is_atom(E) andalso (not (E =:= nil orelse E =:= []))) of
        true -> maps:get(string:lowercase(al_str(E)), Env, nil);
        false -> case (not ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (not al_null(al_car(E))))) of
            true -> nil;
            false -> Hn = string:lowercase(al_str(al_car(E))),
            Args = al_cdr(E),
            case maps:is_key(Hn, Env) of
                true -> nil;
                false -> case ((Hn =:= "car") andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                    true -> Ct = xae_t12_expr_ty(al_car(Args), Env, Fsigs, Smap, Noms),
                    case ((is_list(Ct) andalso Ct =/= []) andalso (al_car(Ct) =:= cont)) of
                        true -> al_cdr(Ct);
                        false -> case ((is_list(Ct) andalso Ct =/= []) andalso (al_car(Ct) =:= pair)) of
                            true -> al_car(al_cdr(Ct));
                            false -> nil
                        end
                    end;
                    false -> case ((Hn =:= "cdr") andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                        true -> Ct_1 = xae_t12_expr_ty(al_car(Args), Env, Fsigs, Smap, Noms),
                        case ((is_list(Ct_1) andalso Ct_1 =/= []) andalso (al_car(Ct_1) =:= pair)) of
                            true -> al_cdr(al_cdr(Ct_1));
                            false -> nil
                        end;
                        false -> case (((Hn =:= "vec-ref") orelse (Hn =:= "pvec-ref") orelse (Hn =:= "at")) andalso
                            (is_list(Args) andalso Args =/= [])) of
                            true -> Ct_2 = xae_t12_expr_ty(al_car(Args), Env, Fsigs, Smap, Noms),
                            case ((is_list(Ct_2) andalso Ct_2 =/= []) andalso (al_car(Ct_2) =:= cont)) of
                                true -> al_cdr(Ct_2);
                                false -> nil
                            end;
                            false -> case ((Hn =:= "nth") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true -> Ct_3 = xae_t12_expr_ty(al_car(al_cdr(Args)), Env, Fsigs, Smap, Noms),
                                case ((is_list(Ct_3) andalso Ct_3 =/= []) andalso (al_car(Ct_3) =:= cont)) of
                                    true -> al_cdr(Ct_3);
                                    false -> nil
                                end;
                                false -> case maps:is_key(Hn, Fsigs) of
                                    true -> Sig = maps:get(Hn, Fsigs, nil),
                                    Tpset = al_at(Sig, 0),
                                    Ptys = al_at(Sig, 1),
                                    Rty = al_at(Sig, 2),
                                    case (Rty =:= nil orelse Rty =:= []) of
                                        true -> nil;
                                        false -> case (is_atom(Rty) andalso maps:is_key(string:lowercase(al_str(Rty)), Tpset)) of
                                            true -> Ix = xae_t12_find_tparam_idx(Ptys, string:lowercase(al_str(Rty)), 0),
                                            case ((Ix >= 0) andalso (Ix < xae_proper_list_len_loop(Args, 0))) of
                                                true -> xae_t12_expr_ty(al_nth(Ix, Args), Env, Fsigs, Smap, Noms);
                                                false -> nil
                                            end;
                                            false -> xae_t12_static_ty(Rty, Smap, Tpset, Noms)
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

%% Collects raw parameter/return types of top-level function definitions for call-return auditing.
xae_t12_collect_fsigs(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
                true -> xae_t12_collect_fsigs(al_cdr(Forms), Acc);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (((Hn =:= "progn") orelse (Hn =:= "module")) andalso al_truthy(xae_case_proper_p(F))) of
                        true -> xae_t12_collect_fsigs(al_cdr(Forms), xae_t12_collect_fsigs(al_cdr(F), Acc));
                        false -> case ((Hn =:= "__xa_mod_top") andalso (xae_proper_list_len_loop(F, 0) >= 3)) of
                            true -> xae_t12_collect_fsigs(al_cdr(Forms), xae_t12_collect_fsigs([al_nth(2, F)], Acc));
                            false -> case (((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) andalso
                                al_pairp(al_cdr(F)) andalso
                                al_pairp(al_cdr(al_cdr(F)))) of
                                true -> Hinfo = xae_parse_fn_hdr(al_car(al_cdr(F))),
                                Fnm = string:lowercase(al_str(al_at(Hinfo, 0))),
                                Tpset = al_at(Hinfo, 2),
                                Ptys = xae_t12_raw_param_tys(al_nth(2, F), nil),
                                Rest = al_cdr(al_cdr(al_cdr(F))),
                                Rty = case ((is_list(Rest) andalso Rest =/= []) andalso
                                    is_atom(al_car(Rest)) andalso
                                    (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
                                    al_pairp(al_cdr(Rest))) of
                                    true -> al_car(al_cdr(Rest));
                                    false -> nil
                                end,
                                xae_t12_collect_fsigs(al_cdr(Forms), al_put(Acc, Fnm, al_vec([Tpset, Ptys, Rty])));
                                false -> xae_t12_collect_fsigs(al_cdr(Forms), Acc)
                            end
                        end
                    end
            end
    end.

%% Extracts raw parameter type expressions (nil for untyped params) in positional order.
xae_t12_raw_param_tys(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xae_t12_raw_param_tys(
                al_cdr(Ps),
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> al_car(al_cdr(P));
                    false -> nil
                end, Acc)
            )
    end.

%% Walks a list of expressions for the T12 static audits.
xae_t12_walk_list(Xs, Env, Noms, Smap, Fsigs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_t12_walk(al_car(Xs), Env, Noms, Smap, Fsigs),
        xae_t12_walk_list(al_cdr(Xs), Env, Noms, Smap, Fsigs);
        false -> true
    end.

%% Records one typed binder's audited static type, forgetting any outer name it shadows.
xae_t12_bind_one(P, Env, Noms, Smap, Tpset) ->
    case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
        true -> al_put(Env, string:lowercase(al_str(P)), nil);
        false -> case ((is_list(P) andalso P =/= []) andalso
            is_atom(al_car(P)) andalso
            (not al_null(al_car(P))) andalso
            al_pairp(al_cdr(P))) of
            true -> al_put(Env, string:lowercase(al_str(al_car(P))), xae_t12_static_ty(al_car(al_cdr(P)), Smap, Tpset, Noms));
            false -> Env
        end
    end.

%% Extends a scope with every binder of a parameter or binder list, typed entries included.
xae_t12_bind_params(Ps, Env, Noms, Smap, Tpset) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            xae_t12_bind_params(
                al_cdr(Ps),
                xae_t12_bind_one(al_car(Ps), Env, Noms, Smap, Tpset),
                Noms,
                Smap,
                Tpset
            )
    end.

%% Audits a `def`/`def-`/`defun`/`defun-local` body under a scope built from its typed parameters.
xae_t12_walk_def(Args, Env, Noms, Smap, Fsigs) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (not al_pairp(al_cdr(Args)))) of
        true -> true;
        false ->
            Hinfo = xae_parse_fn_hdr(al_car(Args)),
            Tpset = al_at(Hinfo, 2),
            xae_t12_walk_list(
                al_cdr(al_cdr(Args)),
                xae_t12_bind_params(al_car(al_cdr(Args)), Env, Noms, Smap, Tpset),
                Noms,
                Smap,
                Fsigs
            )
    end.

%% Audits a `lambda` body under a scope extended with its own binders.
xae_t12_walk_lambda(Args, Env, Noms, Smap, Fsigs) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            xae_t12_walk_list(
                al_cdr(Args),
                xae_t12_bind_params(al_car(Args), Env, Noms, Smap, #{}),
                Noms,
                Smap,
                Fsigs
            )
    end.

%% Audits `let` / `let*` / `par-let`: sequential scope for `let*`, parallel scope for `let`/`par-let`.
xae_t12_walk_let(Hn, Args, Env, Noms, Smap, Fsigs) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false -> case (Hn =:= "let*") of
            true -> xae_t12_walk_letstar_bnds(al_car(Args), al_cdr(Args), Env, Noms, Smap, Fsigs);
            false -> xae_t12_walk_bnd_inits(al_car(Args), Env, Noms, Smap, Fsigs),
            xae_t12_walk_list(al_cdr(Args), xae_t12_bind_bnds(al_car(Args), Env, Noms, Smap), Noms, Smap, Fsigs)
        end
    end.

%% Walks `let*` bindings sequentially so each binding's static type is visible to later initializers.
xae_t12_walk_letstar_bnds(Bnds, Body, Env, Noms, Smap, Fsigs) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> xae_t12_walk_list(Body, Env, Noms, Smap, Fsigs);
        false ->
            B = al_car(Bnds),
            case (is_list(B) andalso B =/= []) of
                true -> xae_t12_walk_list(al_cdr(B), Env, Noms, Smap, Fsigs);
                false -> true
            end,
            xae_t12_walk_letstar_bnds(
                al_cdr(Bnds),
                Body,
                case (is_list(B) andalso B =/= []) of
                    true -> xae_t12_bind_one(al_car(B), Env, Noms, Smap, #{});
                    false -> Env
                end,
                Noms,
                Smap,
                Fsigs
            )
    end.

%% Walks the initializer expressions of a binding list.
xae_t12_walk_bnd_inits(Bnds, Env, Noms, Smap, Fsigs) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> true;
        false ->
            case al_pairp(al_car(Bnds)) of
                true -> xae_t12_walk_list(al_cdr(al_car(Bnds)), Env, Noms, Smap, Fsigs);
                false -> true
            end,
            xae_t12_walk_bnd_inits(al_cdr(Bnds), Env, Noms, Smap, Fsigs)
    end.

%% Extends a scope with every binding-list left-hand side, typed `(x T)` forms included.
xae_t12_bind_bnds(Bnds, Env, Noms, Smap) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Env;
        false ->
            xae_t12_bind_bnds(
                al_cdr(Bnds),
                case al_pairp(al_car(Bnds)) of
                    true -> xae_t12_bind_one(al_car(al_car(Bnds)), Env, Noms, Smap, #{});
                    false -> Env
                end,
                Noms,
                Smap
            )
    end.

%% Audits `bind` / `mv-let`: the producer in the outer scope, the body under the extended one.
xae_t12_walk_bind(Args, Env, Noms, Smap, Fsigs) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (not al_pairp(al_cdr(Args)))) of
        true -> true;
        false ->
            xae_t12_walk(al_car(al_cdr(Args)), Env, Noms, Smap, Fsigs),
            xae_t12_walk_list(
                al_cdr(al_cdr(Args)),
                xae_t12_bind_params(al_car(Args), Env, Noms, Smap, #{}),
                Noms,
                Smap,
                Fsigs
            )
    end.

%% Walks only the bodies of clause lists whose binders this audit does not model, with a cleared scope so a
%% pattern variable can never be mistaken for an outer binding.
% -spec xae_t12_walk_cl_bodies(any(), any(), any(), any(), any(), boolean()) -> any().
xae_t12_walk_cl_bodies(Cls, Env, Noms, Smap, Fsigs, Clear) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            case al_pairp(al_car(Cls)) of
                true ->
                    xae_t12_walk_list(
                        al_cdr(al_car(Cls)),
                        case al_truthy(Clear) of
                            true -> #{};
                            false -> Env
                        end,
                        Noms,
                        Smap,
                        Fsigs
                    );
                false -> true
            end,
            xae_t12_walk_cl_bodies(al_cdr(Cls), Env, Noms, Smap, Fsigs, Clear)
    end.

%% Audits `if` with flow-sensitive narrowing on both branches without re-traversing nested `and`/`or` tests.
xae_t12_walk_if(Args, Env, Noms, Smap, Fsigs) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            C = al_car(Args),
            HasT = al_pairp(al_cdr(Args)),
            HasF = al_pairp(al_cdr(al_cdr(Args))),
            MT = case al_truthy(HasT) of true -> xae_t12_sc_match_p(C, true, Env); false -> nil end,
            MF = case (not al_truthy(MT)) of
                true ->
                    case al_truthy(HasF) of true -> xae_t12_sc_match_p(C, nil, Env); false -> nil end;
                false -> nil
            end,
            case al_truthy(MT) of
                true -> Et = xae_t12_walk_narrow(C, true, Env, Noms, Smap, Fsigs),
                xae_t12_walk(al_car(al_cdr(Args)), Et, Noms, Smap, Fsigs),
                case al_truthy(HasF) of
                    true -> xae_t12_walk(al_nth(2, Args), xae_t12_narrow_env(C, nil, Env), Noms, Smap, Fsigs);
                    false -> true
                end;
                false -> case al_truthy(MF) of
                    true -> Ef = xae_t12_walk_narrow(C, nil, Env, Noms, Smap, Fsigs),
                    case al_truthy(HasT) of
                        true -> xae_t12_walk(al_car(al_cdr(Args)), xae_t12_narrow_env(C, true, Env), Noms, Smap, Fsigs);
                        false -> true
                    end,
                    xae_t12_walk(al_nth(2, Args), Ef, Noms, Smap, Fsigs);
                    false -> xae_t12_walk(C, Env, Noms, Smap, Fsigs),
                    case al_truthy(HasT) of
                        true -> xae_t12_walk(al_car(al_cdr(Args)), xae_t12_narrow_env(C, true, Env), Noms, Smap, Fsigs);
                        false -> true
                    end,
                    case al_truthy(HasF) of
                        true -> xae_t12_walk(al_nth(2, Args), xae_t12_narrow_env(C, nil, Env), Noms, Smap, Fsigs);
                        false -> true
                    end
                end
            end
    end.

%% Audits `cond` clauses sequentially, propagating negated test narrowings in O(N) without re-traversing `and`/`or`.
xae_t12_walk_cond(Cls, Env, Noms, Smap, Fsigs) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            More = al_pairp(al_cdr(Cls)),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xae_t12_walk_cond(al_cdr(Cls), Env, Noms, Smap, Fsigs);
                false ->
                    Test = al_car(Cl),
                    HasB = al_pairp(al_cdr(Cl)),
                    MT = case al_truthy(HasB) of true -> xae_t12_sc_match_p(Test, true, Env); false -> nil end,
                    MF = case (not al_truthy(MT)) of
                        true ->
                            case al_truthy(More) of true -> xae_t12_sc_match_p(Test, nil, Env); false -> nil end;
                        false -> nil
                    end,
                    case al_truthy(MT) of
                        true -> Et = xae_t12_walk_narrow(Test, true, Env, Noms, Smap, Fsigs),
                        xae_t12_walk_list(al_cdr(Cl), Et, Noms, Smap, Fsigs),
                        case al_truthy(More) of
                            true -> xae_t12_walk_cond(al_cdr(Cls), xae_t12_narrow_env(Test, nil, Env), Noms, Smap, Fsigs);
                            false -> true
                        end;
                        false -> case al_truthy(MF) of
                            true -> Ef = xae_t12_walk_narrow(Test, nil, Env, Noms, Smap, Fsigs),
                            case al_truthy(HasB) of
                                true -> xae_t12_walk_list(al_cdr(Cl), xae_t12_narrow_env(Test, true, Env), Noms, Smap, Fsigs);
                                false -> true
                            end,
                            xae_t12_walk_cond(al_cdr(Cls), Ef, Noms, Smap, Fsigs);
                            false -> xae_t12_walk(Test, Env, Noms, Smap, Fsigs),
                            case al_truthy(HasB) of
                                true -> xae_t12_walk_list(al_cdr(Cl), xae_t12_narrow_env(Test, true, Env), Noms, Smap, Fsigs);
                                false -> true
                            end,
                            case al_truthy(More) of
                                true -> xae_t12_walk_cond(al_cdr(Cls), xae_t12_narrow_env(Test, nil, Env), Noms, Smap, Fsigs);
                                false -> true
                            end
                        end
                    end
            end
    end.

%% Audits one `case`: its scrutinee, the arm keys when the scrutinee has a closed singleton-union type, and
%% every arm body.
xae_t12_walk_case(Args, Env, Noms, Smap, Fsigs) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            Ty = xae_t12_expr_ty(al_car(Args), Env, Fsigs, Smap, Noms),
            xae_t12_walk(al_car(Args), Env, Noms, Smap, Fsigs),
            case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= syms)) of
                true -> xae_t12_chk_case_arms(al_cdr(Ty), al_cdr(Args), nil);
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= 'syms-inf')) of
                    true -> xae_t12_chk_case_arms(al_cdr(Ty), al_cdr(Args), true);
                    false -> true
                end
            end,
            xae_t12_walk_cl_bodies(al_cdr(Args), Env, Noms, Smap, Fsigs, nil)
    end.

%% Statically rejects `(vec-set s i v)` / `(put s i v)` on a value whose static type is a declared struct or
%% ADT (a closed union with such a member included): structs are vectors at run time, so the write would reach
%% a field slot past its declared type and its invariant.  The seal is unconditional, matching the compiler,
%% `alien-verify` and `alien-lean`.
xae_t12_walk_store(Op, Args, Env, Noms, Smap, Fsigs) ->
    Ty = case (is_list(Args) andalso Args =/= []) of
        true -> xae_t12_env_ty(al_car(Args), Env);
        false -> nil
    end,
    case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= nom)) of
        true -> xae_raise(("Type error: " ++ (Op ++ (" on a value of struct or ADT type " ++ (al_cdr(Ty) ++ " is not allowed (it would bypass that type's declared field invariants)")))));
        false -> true
    end,
    xae_t12_walk_list(Args, Env, Noms, Smap, Fsigs).

%% True when `e` is an unshadowed `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form.
% local
% -spec xae_t12_sc_match_p(any(), boolean(), any()) -> boolean().
xae_t12_sc_match_p(E, Pol, Env) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case is_atom(al_car(E)) of
                true ->
                    case (not al_null(al_car(E))) of
                        true ->
                            begin
                                Hn = string:lowercase(al_str(al_car(E))),
                                ((Hn =:= case al_truthy(Pol) of
                                        true -> "and";
                                        false -> "or"
                                    end) andalso
                                    (not maps:is_key(Hn, Env)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Audits `e` and computes its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`.
% local
% -spec xae_t12_walk_narrow(any(), boolean(), any(), any(), any(), any()) -> any().
xae_t12_walk_narrow(E, Pol, Env, Noms, Smap, Fsigs) ->
    case al_truthy(xae_t12_sc_match_p(E, Pol, Env)) of
        true -> xae_t12_walk_sc_env(al_cdr(E), Pol, Env, Noms, Smap, Fsigs, true);
        false ->
            xae_t12_walk(E, Env, Noms, Smap, Fsigs),
            xae_t12_narrow_env(E, Pol, Env)
    end.

%% Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true.
% local
% -spec xae_t12_walk_sc_env(any(), boolean(), any(), any(), any(), any(), boolean()) -> any().
xae_t12_walk_sc_env(Args, Pol, Env, Noms, Smap, Fsigs, NeedEnv) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Env;
        false -> case (not al_pairp(al_cdr(Args))) of
            true -> case al_truthy(NeedEnv) of
                true -> xae_t12_walk_narrow(al_car(Args), Pol, Env, Noms, Smap, Fsigs);
                false ->
                    xae_t12_walk(al_car(Args), Env, Noms, Smap, Fsigs),
                    Env
            end;
            false -> xae_t12_walk_sc_env(
                al_cdr(Args),
                Pol,
                xae_t12_walk_narrow(al_car(Args), Pol, Env, Noms, Smap, Fsigs),
                Noms,
                Smap,
                Fsigs,
                NeedEnv
            )
        end
    end.

%% Audits short-circuit `and` / `or` operands sequentially, propagating truthy or falsy narrowings forward.
% -spec xae_t12_walk_sc(any(), boolean(), any(), any(), any(), any()) -> any().
xae_t12_walk_sc(Args, Pol, Env, Noms, Smap, Fsigs) ->
    xae_t12_walk_sc_env(Args, Pol, Env, Noms, Smap, Fsigs, nil),
    true.

%% Walks one expression for the Wave-T12 static audits, threading the scope of names whose static type is a
%% closed singleton union or a declared struct/ADT.
xae_t12_walk(E, Env, Noms, Smap, Fsigs) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> true;
        false -> case (not (is_atom(al_car(E)) andalso (not al_null(al_car(E))))) of
            true -> xae_t12_walk_list(E, Env, Noms, Smap, Fsigs);
            false -> Hn = string:lowercase(al_str(al_car(E))),
            Args = al_cdr(E),
            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit") orelse (Hn =:= "quasiquote")) of
                true -> true;
                false -> case (Hn =:= "pack-dyn") of
                    true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> xae_t12_walk(al_car(al_cdr(Args)), Env, Noms, Smap, Fsigs);
                        false -> true
                    end;
                    false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                        true -> xae_t12_walk_def(Args, Env, Noms, Smap, Fsigs);
                        false -> case (Hn =:= "lambda") of
                            true -> xae_t12_walk_lambda(Args, Env, Noms, Smap, Fsigs);
                            false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                true -> xae_t12_walk_let(Hn, Args, Env, Noms, Smap, Fsigs);
                                false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                    true -> xae_t12_walk_bind(Args, Env, Noms, Smap, Fsigs);
                                    false -> case (Hn =:= "if") of
                                        true -> xae_t12_walk_if(Args, Env, Noms, Smap, Fsigs);
                                        false -> case (Hn =:= "cond") of
                                            true -> xae_t12_walk_cond(Args, Env, Noms, Smap, Fsigs);
                                            false -> case ((Hn =:= "and") andalso (not maps:is_key("and", Env))) of
                                                true -> xae_t12_walk_sc(Args, true, Env, Noms, Smap, Fsigs);
                                                false -> case ((Hn =:= "or") andalso (not maps:is_key("or", Env))) of
                                                    true -> xae_t12_walk_sc(Args, nil, Env, Noms, Smap, Fsigs);
                                                    false -> case (Hn =:= "case") of
                                                        true -> xae_t12_walk_case(Args, Env, Noms, Smap, Fsigs);
                                                        false -> case (Hn =:= "vec-set") of
                                                            true -> xae_t12_walk_store("vec-set", Args, Env, Noms, Smap, Fsigs);
                                                            false -> case (Hn =:= "put") of
                                                                true -> xae_t12_walk_store("put", Args, Env, Noms, Smap, Fsigs);
                                                                false -> case (Hn =:= "match") of
                                                                    true -> case (is_list(Args) andalso Args =/= []) of
                                                                        true -> xae_t12_walk(al_car(Args), Env, Noms, Smap, Fsigs);
                                                                        false -> true
                                                                    end,
                                                                    xae_t12_walk_cl_bodies(al_cdr(Args), Env, Noms, Smap, Fsigs, true);
                                                                    false -> case (Hn =:= "recv-match") of
                                                                        true -> xae_t12_walk_cl_bodies(Args, Env, Noms, Smap, Fsigs, true);
                                                                        false -> case ((Hn =:= "struct") orelse
                                                                            (Hn =:= "defstruct") orelse
                                                                            (Hn =:= "data") orelse
                                                                            (Hn =:= "type") orelse
                                                                            (Hn =:= "trait") orelse
                                                                            (Hn =:= "export") orelse
                                                                            (Hn =:= "import") orelse
                                                                            (Hn =:= "defmacro")) of
                                                                            true -> true;
                                                                            false -> xae_t12_walk_list(Args, Env, Noms, Smap, Fsigs)
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Collects the lowercase names of every declared struct and ADT: the Wave-T12 struct-write seal is
%% unconditional, so a `vec-set` into any value whose static type is a declared `struct` or `data` type is
%% rejected here exactly as the compiler, `alien-verify` and `alien-lean` reject it, whether or not the
%% declaration carries a refinement field invariant.
xae_t12_collect_noms(Forms, Acc, Smap) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
                true -> xae_t12_collect_noms(al_cdr(Forms), Acc, Smap);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (((Hn =:= "progn") orelse (Hn =:= "module")) andalso al_truthy(xae_case_proper_p(F))) of
                        true -> xae_t12_collect_noms(al_cdr(Forms), xae_t12_collect_noms(al_cdr(F), Acc, Smap), Smap);
                        false -> case ((Hn =:= "__xa_mod_top") andalso (xae_proper_list_len_loop(F, 0) >= 3)) of
                            true -> xae_t12_collect_noms(al_cdr(Forms), xae_t12_collect_noms([al_nth(2, F)], Acc, Smap), Smap);
                            false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data")) andalso
                                al_pairp(al_cdr(F))) of
                                true -> xae_t12_collect_noms(al_cdr(Forms), xae_t12_add_nom(al_car(al_cdr(F)), Acc), Smap);
                                false -> xae_t12_collect_noms(al_cdr(Forms), Acc, Smap)
                            end
                        end
                    end
            end
    end.

%% Records one declaration header's lowercase type name, accepting both plain and generic `(Name T ...)` headers.
xae_t12_add_nom(Hdr, Acc) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        true -> al_put(Acc, string:lowercase(al_str(Hdr)), true);
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr)))) of
            true -> al_put(Acc, string:lowercase(al_str(al_car(Hdr))), true);
            false -> Acc
        end
    end.

%% Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
%% the check never turns a pathological but legal predicate into an evaluation error.  Mirrors
%% `xa-ref-fv-lim` in `src/xa_comp_refine.aln`.
xae_t12_fv_lim() ->
    2048.

%% Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
%% their expression positions are scanned (a `case` key and a `match` pattern are data). Mirrors the compiler's
%% `xa-ref-fv-binder-head-p` in `src/xa_comp_refine.aln`.
% -spec xae_t12_fv_binder_head_p(string()) -> boolean().
xae_t12_fv_binder_head_p(S) ->
    ((S =:= "let") orelse
        (S =:= "let*") orelse
        (S =:= "lambda") orelse
        (S =:= "par-let") orelse
        (S =:= "bind") orelse
        (S =:= "mv-let") orelse
        (S =:= "if-some") orelse
        (S =:= "when-some") orelse
        (S =:= "if-match") orelse
        (S =:= "when-match") orelse
        (S =:= "case") orelse
        (S =:= "match") orelse
        (S =:= "recv-match") orelse
        (S =:= "cond")).

%% Heads whose sub-expression the scan skips: `quote` and a vector literal, whose data are not expressions (a `quasiquote`
%% template is data too, but its holes are code: `xae-t12-qq-code`). Every other form has all of its arguments scanned,
%% so an unmodelled binder fails closed instead of waving the whole predicate through (a `case` or `match` anywhere in
%% it used to let `(case p ((0) t) (t (= p y)))` read the use site's `y`).
% -spec xae_t12_fv_opaque_head_p(string()) -> boolean().
xae_t12_fv_opaque_head_p(S) ->
    ((S =:= "quote") orelse (S =:= "__xa_vec_lit")).

%% True for a well-formed `(quasiquote T)` form. Mirrors the compiler's `xa-ref-qq-form-p`.
% -spec xae_t12_qq_form_p(any()) -> boolean().
xae_t12_qq_form_p(E) ->
    ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E))) andalso
        (string:lowercase(al_str(al_car(E))) =:= "quasiquote") andalso
        al_pairp(al_cdr(E)) andalso
        al_null(al_cdr(al_cdr(E)))).

%% The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, or nil for a malformed form. Every
%% other part of `T` is data, never a reference, a call or a `lambda`. Mirrors the compiler's `xa-ref-qq-code`.
xae_t12_qq_code(E) ->
    case al_truthy(xae_t12_qq_form_p(E)) of
        true -> xae_t12_qq_holes([al_cons(al_car(al_cdr(E)), 0)], nil);
        false -> nil
    end.

%% Collects the operands of the depth-0 holes of the templates on a `(template . depth)` worklist with the nesting depth
%% `xae-eval-qq` tracks: a nested backquote deepens a template, a hole at a positive depth only shallows it, and each
%% element of a vector literal is a template of its own, whether the reader gave it as a vector (`` `#(a ,y) ``, how
%% alien-eval reads `#(...)`) or as an `__xa_vec_lit` list. Mirrors the compiler's `xa-chk-push-qq-unq-raw`: dropping a
%% vector's holes let a free `y`, a captured `even-p` and a self-naming alias through every static check.
xae_t12_qq_holes(Stk, Acc) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Acc;
        false ->
            E = al_car(al_car(Stk)),
            D = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            Hs = case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
                true -> string:lowercase(al_str(al_car(E)));
                false -> ""
            end,
            One = ((is_list(E) andalso E =/= []) andalso al_pairp(al_cdr(E)) andalso al_null(al_cdr(al_cdr(E)))),
            case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                true -> xae_t12_qq_holes(xae_t12_qq_push_vec(E, al_wrap((al_len(E) - 1)), D, Rem), Acc);
                false -> case (not (is_list(E) andalso E =/= [])) of
                    true -> xae_t12_qq_holes(Rem, Acc);
                    false -> case (Hs =:= "__xa_vec_lit") of
                        true -> xae_t12_qq_holes(xae_t12_qq_push_elems(al_cdr(E), D, Rem), Acc);
                        false -> case (al_truthy(One) andalso ((Hs =:= "unquote") orelse (Hs =:= "unquote-splicing"))) of
                            true -> case (D =:= 0) of
                                true -> xae_t12_qq_holes(Rem, al_cons(al_car(al_cdr(E)), Acc));
                                false -> xae_t12_qq_holes(al_cons(al_cons(al_car(al_cdr(E)), al_wrap((D - 1))), Rem), Acc)
                            end;
                            false -> case (al_truthy(One) andalso (Hs =:= "quasiquote")) of
                                true -> xae_t12_qq_holes(al_cons(al_cons(al_car(al_cdr(E)), al_wrap((D + 1))), Rem), Acc);
                                false -> xae_t12_qq_holes([al_cons(al_car(E), D) | al_cons(al_cons(al_cdr(E), D), Rem)], Acc)
                            end
                        end
                    end
                end
            end
    end.

%% Pushes every element of a vector template, from index `i` down, onto a `(template . depth)` worklist.
% -spec xae_t12_qq_push_vec(any(), integer(), integer(), any()) -> any().
xae_t12_qq_push_vec(V, I, D, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xae_t12_qq_push_vec(V, al_wrap((I - 1)), D, al_cons(al_cons(al_at(V, I), D), Stk))
    end.

%% Pushes every element of a vector literal's element list onto a `(template . depth)` worklist, a dotted tail as one
%% more element.
% -spec xae_t12_qq_push_elems(any(), integer(), any()) -> any().
xae_t12_qq_push_elems(Xs, D, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_t12_qq_push_elems(al_cdr(Xs), D, al_cons(al_cons(al_car(Xs), D), Stk));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Stk;
            false -> al_cons(al_cons(Xs, D), Stk)
        end
    end.

%% Core special forms, which no local binding shadows: `(let ((or f)) (or a b))` still means the special form. Mirrors
%% the compiler's `xa-chk-shape-special-p`.
% -spec xae_t12_special_p(string()) -> boolean().
xae_t12_special_p(S) ->
    ((S =:= "if") orelse
        (S =:= "let") orelse
        (S =:= "par-let") orelse
        (S =:= "let*") orelse
        (S =:= "quote") orelse
        (S =:= "setq") orelse
        (S =:= "while") orelse
        (S =:= "lambda") orelse
        (S =:= "bind") orelse
        (S =:= "mv-let") orelse
        (S =:= "case") orelse
        (S =:= "cond") orelse
        (S =:= "defvar") orelse
        (S =:= "match") orelse
        (S =:= "recv-match") orelse
        (S =:= "def") orelse
        (S =:= "defun") orelse
        (S =:= "def-") orelse
        (S =:= "defun-local") orelse
        (S =:= "return-val") orelse
        (S =:= "progn") orelse
        (S =:= "and") orelse
        (S =:= "or") orelse
        (S =:= "with-arena") orelse
        (S =:= "catch-return") orelse
        (S =:= "values") orelse
        (S =:= "future") orelse
        (S =:= "->>") orelse
        (S =:= "quasiquote") orelse
        (S =:= "unquote") orelse
        (S =:= "unquote-splicing")).

%% Names that are values in their own right rather than references: `t`, `nil`, `_`, a keyword, an effect token.
% -spec xae_t12_fv_literal_sym_p(any()) -> boolean().
xae_t12_fv_literal_sym_p(X) ->
    case (X =:= nil orelse X =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (X =:= true) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    begin
                        S = string:lowercase(al_str(X)),
                        ((S =:= "t") orelse
                            (S =:= "nil") orelse
                            (S =:= "_") orelse
                            ((al_len(S) > 0) andalso ((al_at(S, 0) =:= 58) orelse (al_at(S, 0) =:= 33))))
                    end
            end
    end.

%% Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`).
xae_t12_fv_bnd_name(B) ->
    case is_atom(B) of
        true -> B;
        false -> case (not (is_list(B) andalso B =/= [])) of
            true -> nil;
            false -> case is_atom(al_car(B)) of
                true -> al_car(B);
                false -> case (al_pairp(al_car(B)) andalso is_atom(al_car(al_car(B)))) of
                    true -> al_car(al_car(B));
                    false -> nil
                end
            end
        end
    end.

%% Adds every name a binding or parameter list introduces to the scope map.
xae_t12_fv_add_names(Bs, Sc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Sc;
        false ->
            Nm = xae_t12_fv_bnd_name(al_car(Bs)),
            xae_t12_fv_add_names(
                al_cdr(Bs),
                case (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= []))) of
                    true -> al_put(Sc, string:lowercase(al_str(Nm)), true);
                    false -> Sc
                end
            )
    end.

%% Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`.
xae_t12_fv_push_inits(Bs, Sc, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            B = al_car(Bs),
            xae_t12_fv_push_inits(
                al_cdr(Bs),
                Sc,
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true -> al_cons(al_cons(al_nth(1, B), Sc), Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes every form of a body list onto the scan worklist under scope `sc`.
xae_t12_fv_push_body(Es, Sc, Stk) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> Stk;
        false -> xae_t12_fv_push_body(al_cdr(Es), Sc, al_cons(al_cons(al_car(Es), Sc), Stk))
    end.

%% Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names earlier
%% bindings introduce and no later one, so `(let* ((a y) (y 1)) (= p a))` cannot back-shadow the free `y`.
xae_t12_fv_push_inits_seq(Bs, Sc, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            B = al_car(Bs),
            Nm = xae_t12_fv_bnd_name(B),
            Nstk = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons(al_cons(al_nth(1, B), Sc), Stk);
                false -> Stk
            end,
            xae_t12_fv_push_inits_seq(
                al_cdr(Bs),
                case (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= []))) of
                    true -> al_put(Sc, string:lowercase(al_str(Nm)), true);
                    false -> Sc
                end,
                Nstk
            )
    end.

%% True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, no qualified constructor name and no ADT
%% variant (registered, or declared in the program under `__t12var:`). Mirrors the compiler's `xa-ref-pat-var-p`.
% -spec xae_t12_fv_pat_var_p(any(), any()) -> boolean().
xae_t12_fv_pat_var_p(X, Smap) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    case (not (X =:= true)) of
                        true ->
                            begin
                                S = string:lowercase(al_str(X)),
                                ((not (S =:= "_")) andalso
                                    (not (S =:= "t")) andalso
                                    (not (S =:= "nil")) andalso
                                    ((al_len(S) == 0) orelse (not (al_at(S, 0) =:= 58))) andalso
                                    (string_find(S, "/", 0) < 0) andalso
                                    al_null(xae_dvar_lookup(X, Smap)) andalso
                                    al_null(maps:get(al_sym(("__t12var:" ++ S)), Smap, nil)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Marks every ADT variant a program's `data` declarations introduce under `__t12var:<name>`, so the static scans
%% tell a nullary constructor pattern from a pattern variable before any `data` form is evaluated.
xae_t12_collect_vars(Forms, Smap) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Smap;
        false ->
            F = al_car(Forms),
            xae_t12_collect_vars(
                al_cdr(Forms),
                case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (not al_null(al_car(F))) andalso
                    al_truthy(xae_case_proper_p(F))) of
                    true ->
                        Hn = string:lowercase(al_str(al_car(F))),
                        case ((Hn =:= "progn") orelse (Hn =:= "module")) of
                            true -> xae_t12_collect_vars(al_cdr(F), Smap);
                            false -> case ((Hn =:= "__xa_mod_top") andalso (xae_proper_list_len_loop(F, 0) >= 3)) of
                                true -> xae_t12_collect_vars([al_nth(2, F)], Smap);
                                false -> case ((Hn =:= "data") andalso al_pairp(al_cdr(F))) of
                                    true -> xae_t12_put_vars(al_cdr(al_cdr(F)), Smap);
                                    false -> Smap
                                end
                            end
                        end;
                    false -> Smap
                end
            )
    end.

%% Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`).
xae_t12_put_vars(Vs, Smap) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Smap;
        false -> case (is_atom(al_car(Vs)) andalso (not al_null(al_car(Vs)))) of
            true -> xae_t12_put_vars(
                al_cdr(Vs),
                al_put(Smap, al_sym(("__t12var:" ++ string:lowercase(al_str(al_car(Vs))))), true)
            );
            false -> case (al_pairp(al_car(Vs)) andalso
                is_atom(al_car(al_car(Vs))) andalso
                (not al_null(al_car(al_car(Vs))))) of
                true -> xae_t12_put_vars(
                    al_cdr(Vs),
                    al_put(Smap, al_sym(("__t12var:" ++ string:lowercase(al_str(al_car(al_car(Vs)))))), true)
                );
                false -> xae_t12_put_vars(al_cdr(Vs), Smap)
            end
        end
    end.

%% Adds the variables a `match` pattern binds to the scope map, handling `record` puns/sub-patterns and `(: pat T)`
%% type patterns without treating keys, default expressions, or types as binders.
xae_t12_fv_pat_names(Stk, Smap, Sc) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Sc;
        false -> case al_pairp(al_car(Stk)) of
            true -> P = al_car(Stk),
            Hs = case (is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                true -> string:lowercase(al_str(al_car(P)));
                false -> ""
            end,
            case ((Hs =:= "") orelse (Hs =:= "quote") orelse (Hs =:= "__xa_vec_lit")) of
                true -> xae_t12_fv_pat_names(al_cdr(Stk), Smap, Sc);
                false -> case (Hs =:= "record") of
                    true -> xae_t12_fv_pat_names(xae_t12e_pat_rec_items(al_cdr(P), al_cdr(Stk)), Smap, Sc);
                    false -> case ((Hs =:= ":") andalso
                        al_truthy(xae_case_proper_p(P)) andalso
                        (xae_proper_list_len_loop(P, 0) =:= 3)) of
                        true -> xae_t12_fv_pat_names(al_cons(al_nth(1, P), al_cdr(Stk)), Smap, Sc);
                        false -> xae_t12_fv_pat_names(xae_t12_push_elems(al_cdr(P), al_cdr(Stk)), Smap, Sc)
                    end
                end
            end;
            false -> case al_truthy(xae_t12_fv_pat_var_p(al_car(Stk), Smap)) of
                true -> xae_t12_fv_pat_names(al_cdr(Stk), Smap, al_put(Sc, string:lowercase(al_str(al_car(Stk))), true));
                false -> xae_t12_fv_pat_names(al_cdr(Stk), Smap, Sc)
            end
        end
    end.

%% True for a `cond` / `case` catch-all clause head (`t` or `else`).
% -spec xae_t12_fv_def_head_p(any()) -> boolean().
xae_t12_fv_def_head_p(Hd) ->
    case is_atom(Hd) of
        true ->
            case (not (Hd =:= nil orelse Hd =:= [])) of
                true ->
                    begin
                        S = string:lowercase(al_str(Hd)),
                        ((S =:= "t") orelse (S =:= "else"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True for the `(:after ms)` head of a `recv-match` timeout clause, which binds nothing.
% -spec xae_t12_recv_after_p(any()) -> boolean().
xae_t12_recv_after_p(C0) ->
    ((is_list(C0) andalso C0 =/= []) andalso
        is_atom(al_car(C0)) andalso
        (not al_null(al_car(C0))) andalso
        (string:lowercase(al_str(al_car(C0))) =:= ":after")).

%% Scope a `match` / `recv-match` clause guard and body see: the clause pattern's variables, none for a bare `else`.
xae_t12_clause_binds(Pat, Smap, Sc) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> Sc;
        false -> xae_t12_fv_pat_names([Pat], Smap, Sc)
    end.

%% Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
%% `match` / `recv-match` (2: guard and body under the clause pattern's variables, an `(:after ms)` clause unscoped).
% -spec xae_t12_fv_push_clauses(any(), any(), integer(), any(), any()) -> any().
xae_t12_fv_push_clauses(Cls, Sc, Mode, Smap, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case (not al_pairp(al_car(Cls))) of
            true -> xae_t12_fv_push_clauses(al_cdr(Cls), Sc, Mode, Smap, al_cons(al_cons(al_car(Cls), Sc), Stk));
            false -> case (Mode =:= 0) of
                true -> xae_t12_fv_push_clauses(
                    al_cdr(Cls),
                    Sc,
                    Mode,
                    Smap,
                    xae_t12_fv_push_body(
                        case al_truthy(xae_t12_fv_def_head_p(al_car(al_car(Cls)))) of
                            true -> al_cdr(al_car(Cls));
                            false -> al_car(Cls)
                        end,
                        Sc,
                        Stk
                    )
                );
                false -> case (Mode =:= 1) of
                    true -> xae_t12_fv_push_clauses(
                        al_cdr(Cls),
                        Sc,
                        Mode,
                        Smap,
                        xae_t12_fv_push_body(al_cdr(al_car(Cls)), Sc, Stk)
                    );
                    false -> case al_truthy(xae_t12_recv_after_p(al_car(al_car(Cls)))) of
                        true -> xae_t12_fv_push_clauses(
                            al_cdr(Cls),
                            Sc,
                            Mode,
                            Smap,
                            xae_t12_fv_push_body(
                                al_cdr(al_car(al_car(Cls))),
                                Sc,
                                xae_t12_fv_push_body(al_cdr(al_car(Cls)), Sc, Stk)
                            )
                        );
                        false -> xae_t12_fv_push_clauses(
                            al_cdr(Cls),
                            Sc,
                            Mode,
                            Smap,
                            xae_t12e_fv_push_pat_code(
                                al_car(al_car(Cls)),
                                Sc,
                                Smap,
                                xae_t12_fv_push_body(al_cdr(al_car(Cls)), xae_t12_clause_binds(al_car(al_car(Cls)), Smap, Sc), Stk)
                            )
                        )
                    end
                end
            end
        end
    end.

%% Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
%% checks read it (`xae-t12-preds-for`), under the scope extended with its binder, and those of every field spec of an
%% inline record (`xae-t12-rec-leaves`) or element and key spec of a container (`xae-t12-ctr-elems`) under the same
%% scope, where the record or element check runs. Mirrors `xa-ref-fv-push-spec`.
xae_t12_fv_push_spec(Texpr, Sc, Smap, Stk) ->
    U = xae_t12_unwrap_opt(Texpr),
    case al_truthy(xae_t12_refine_p(U, Smap, #{})) of
        true -> xae_t12_fv_push_body(
            al_cdr(al_cdr(U)),
            al_put(Sc, string:lowercase(al_str(al_car(al_cdr(U)))), true),
            Stk
        );
        false -> case al_truthy(xae_t15_record_form_p(U)) of
            true -> xae_t12_fv_push_leaves(xae_t12_rec_leaves([U], nil), Sc, Smap, Stk);
            false -> case al_pairp(xae_t12_ctr_elems(U, Smap)) of
                true -> xae_t12_fv_push_leaves(xae_t12_ctr_elems(U, Smap), Sc, Smap, Stk);
                false -> Stk
            end
        end
    end.

%% The key and element types of a container annotation whose elements a Wave-T18D refinement may check: `(list E)`,
%% `(vec E)`, `(vec E N)`, `(pvec E)`, `(map K V)` and the unique `(!vec E)`, `(!vec E N)`, `(!map K V)`, unless the
%% unit declares a type of that head; nil for any other type. Mirrors the compiler's `xa-ref-ctr-elems`.
xae_t12_ctr_elems(U, Smap) ->
    case (not ((is_list(U) andalso U =/= []) andalso
        al_truthy(xae_case_proper_p(U)) andalso
        is_atom(al_car(U)) andalso
        (not al_null(al_car(U))))) of
        true -> nil;
        false ->
            H = string:lowercase(al_str(al_car(U))),
            N = xae_proper_list_len_loop(U, 0),
            case (not al_null(xae_lookup_tdecl_arity(H, Smap))) of
                true -> nil;
                false -> case ((N =:= 2) andalso
                    ((H =:= "list") orelse
                        (H =:= "vec") orelse
                        (H =:= "vector") orelse
                        (H =:= "pvec") orelse
                        (H =:= "!vec"))) of
                    true -> [al_car(al_cdr(U))];
                    false -> case ((N =:= 3) andalso
                        ((H =:= "vec") orelse (H =:= "vector") orelse (H =:= "!vec")) andalso
                        al_truthy(xae_t12_len_idx_p(al_nth(2, U)))) of
                        true -> [al_car(al_cdr(U))];
                        false -> case ((N =:= 3) andalso ((H =:= "map") orelse (H =:= "!map"))) of
                            true -> [al_car(al_cdr(U)), al_nth(2, U)];
                            false -> nil
                        end
                    end
                end
            end
    end.

%% `xae-t12-ctr-elems` of a non-unique container, whose element and key types the compiler refines (Wave-T18D); a
%% unique `(!vec E)` / `(!map K V)` carries no element refinement.
xae_t12_ctr_ref_elems(U, Smap) ->
    case ((is_list(U) andalso U =/= []) andalso
        is_atom(al_car(U)) andalso
        (not al_null(al_car(U))) andalso
        al_truthy(string_eq_at(al_str(al_car(U)), 0, "!"))) of
        true -> nil;
        false -> xae_t12_ctr_elems(U, Smap)
    end.

%% True for the length index of a length-indexed `(vec E N)`: an integer literal or a symbol (a header length
%% variable), as the compiler's `xa-ref-len-idx-p` reads it.
% -spec xae_t12_len_idx_p(any()) -> boolean().
xae_t12_len_idx_p(X) ->
    case integerp(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (is_list(X) andalso X =/= []) of
                        true ->
                            case al_truthy(xae_case_proper_p(X)) of
                                true ->
                                    (is_atom(al_car(X)) andalso
                                        (not al_null(al_car(X))) andalso
                                        ((al_str(al_car(X)) =:= "+") orelse
                                            (al_str(al_car(X)) =:= "-") orelse
                                            (al_str(al_car(X)) =:= "*")));
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% `xae-t12-fv-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record.
xae_t12_fv_push_leaves(Ts, Sc, Smap, Stk) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> Stk;
        false -> xae_t12_fv_push_leaves(al_cdr(Ts), Sc, Smap, xae_t12_fv_push_spec(al_car(Ts), Sc, Smap, Stk))
    end.

%% Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
%% `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead; an `&open`
%% row holds no type. Mirrors the compiler's `xa-ref-rec-leaves`.
xae_t12_rec_leaves(Stk, Acc) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Acc;
        false ->
            U = xae_t12_unwrap_opt(al_car(Stk)),
            case al_truthy(xae_t15_record_form_p(U)) of
                true -> xae_t12_rec_leaves(xae_t12_rec_types(al_cdr(U), al_cdr(Stk)), Acc);
                false -> xae_t12_rec_leaves(al_cdr(Stk), al_cons(U, Acc))
            end
    end.

%% Pushes the type of every `(:k T)` / `(:k :opt T)` item of a record's items onto `stk`.
xae_t12_rec_types(Items, Stk) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Items)) andalso
            al_truthy(xae_case_proper_p(al_car(Items))) andalso
            (xae_proper_list_len_loop(al_car(Items), 0) >= 2)) of
            true -> xae_t12_rec_types(al_cdr(Items), al_cons(al_car(lists:reverse(al_car(Items))), Stk));
            false -> xae_t12_rec_types(al_cdr(Items), Stk)
        end
    end.

%% The type inside every nullable `(? ...)` wrapper of a type annotation.
xae_t12_unwrap_opt(Texpr) ->
    case al_truthy(xae_t12_opt_type_p(Texpr)) of
        true -> xae_t12_unwrap_opt(al_car(al_cdr(Texpr)));
        false -> Texpr
    end.

%% The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
%% field types of an inline record (`xae-t12-rec-leaves`) or the key and element types of a container
%% (`xae-t12-ctr-elems`); nil for any other type. Mirrors the compiler's `xa-ref-type-kids`.
xae_t12_type_kids(U, Smap) ->
    case al_truthy(xae_t15_record_form_p(U)) of
        true -> xae_t12_rec_leaves([U], nil);
        false -> xae_t12_ctr_elems(U, Smap)
    end.

%% The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
%% and element types (`xae-t12-type-kids`): the positions whose refinement specs a record or element check runs.
%% Mirrors the compiler's `xa-ref-spec-leaves`.
xae_t12_spec_leaves(Stk, Smap, Acc) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Acc;
        false ->
            U = xae_t12_unwrap_opt(al_car(Stk)),
            Ks = xae_t12_type_kids(U, Smap),
            case (is_list(Ks) andalso Ks =/= []) of
                true -> xae_t12_spec_leaves((Ks ++ al_cdr(Stk)), Smap, Acc);
                false -> xae_t12_spec_leaves(al_cdr(Stk), Smap, al_cons(U, Acc))
            end
    end.

%% True for an alias target the compiler's container alias table holds besides a plain name: a container form
%% (`xae-t12-ctr-elems`) or a nullable `(? T)` (`xa-ref-talias-target-p`).
% -spec xae_t12_ctr_form_p(any(), any()) -> boolean().
xae_t12_ctr_form_p(Tg, Smap) ->
    case al_pairp(xae_t12_ctr_elems(Tg, Smap)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_t12_opt_type_p(Tg)
    end.

%% True for a typed `let` binding `((name T) init)`.
% -spec xae_t12_typed_bnd_p(any()) -> boolean().
xae_t12_typed_bnd_p(B) ->
    case (is_list(B) andalso B =/= []) of
        true ->
            case al_pairp(al_cdr(B)) of
                true ->
                    case al_null(al_cdr(al_cdr(B))) of true -> xae_t12_typed_var_p(al_car(B)); false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
%% binding list under the scope its check sees (`xae-eval-let-bnds-d`, `xae-eval-letstar-bnds-d`): the outer scope and
%% the binder itself, plus every earlier binder of a `let*`. Mirrors `xa-ref-fv-push-bnd-specs`.
% -spec xae_t12_fv_push_bnd_specs(any(), any(), boolean(), any(), any()) -> any().
xae_t12_fv_push_bnd_specs(Bs, Sc, Seq, Smap, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            Bsc = xae_t12_fv_add_names([al_car(Bs)], Sc),
            xae_t12_fv_push_bnd_specs(
                al_cdr(Bs),
                case al_truthy(Seq) of
                    true -> Bsc;
                    false -> Sc
                end,
                Seq,
                Smap,
                case al_truthy(xae_t12_typed_bnd_p(al_car(Bs))) of
                    true -> xae_t12_fv_push_spec(al_car(al_cdr(al_car(al_car(Bs)))), Bsc, Smap, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
%% every variable. Mirrors `xa-ref-fv-push-var-specs`.
xae_t12_fv_push_var_specs(Vs, Sc, Smap, Stk) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Stk;
        false -> case al_truthy(xae_t12_typed_var_p(al_car(Vs))) of
            true -> xae_t12_fv_push_var_specs(
                al_cdr(Vs),
                Sc,
                Smap,
                xae_t12_fv_push_spec(al_car(al_cdr(al_car(Vs))), Sc, Smap, Stk)
            );
            false -> xae_t12_fv_push_var_specs(al_cdr(Vs), Sc, Smap, Stk)
        end
    end.

%% Pushes the inline refinements of a `lambda`'s parameters (the `(x T pred)` slot and an inline spec's predicates)
%% and of its `->` return under its parameter scope: an inline spec's predicates, and the predicate of a two-element
%% `(Alias pred)` return over a 0-arity declared type under the scope plus `result`, which the compiled always-on guard
%% binds. Mirrors the compiler's `xa-ref-fv-push-lam-refs` and `xa-ref-fv-push-lam-ret`.
xae_t12_fv_push_lam_refs(Ps, Rest, Sc, Smap, Stk) ->
    Rr = case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (not al_null(al_car(Rest))) andalso
        (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_car(al_cdr(Rest));
        false -> nil
    end,
    S1 = case (Rr =:= nil orelse Rr =:= []) of
        true -> Stk;
        false -> case ((is_list(Rr) andalso Rr =/= []) andalso
            al_truthy(xae_case_proper_p(Rr)) andalso
            (xae_proper_list_len_loop(Rr, 0) =:= 2) andalso
            (al_pairp(al_car(Rr)) orelse
                (is_atom(al_car(Rr)) andalso
                    (not al_null(al_car(Rr))) andalso
                    al_truthy(begin
                        Ar = xae_lookup_tdecl_arity(string:lowercase(al_str(al_car(Rr))), Smap),
                        ((not (Ar =:= nil orelse Ar =:= [])) andalso (Ar =:= 0))
                    end))) andalso
            al_truthy(xae_t12_ret_pred_form_p(al_car(al_cdr(Rr)), Smap, #{}))) of
            true -> xae_t12_fv_push_spec(
                al_car(Rr),
                Sc,
                Smap,
                al_cons(al_cons(al_car(al_cdr(Rr)), al_put(Sc, "result", true)), Stk)
            );
            false -> xae_t12_fv_push_spec(Rr, Sc, Smap, Stk)
        end
    end,
    xae_t12_fv_push_param_refs(Ps, Sc, Smap, S1).

%% Pushes the inline refinements of every `lambda` parameter entry.
xae_t12_fv_push_param_refs(Ps, Sc, Smap, Stk) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
            true -> P = al_car(Ps),
            S1 = xae_t12_fv_push_spec(al_car(al_cdr(P)), Sc, Smap, Stk),
            xae_t12_fv_push_param_refs(
                al_cdr(Ps),
                Sc,
                Smap,
                case al_pairp(al_cdr(al_cdr(P))) of
                    true -> al_cons(al_cons(al_nth(2, P), Sc), S1);
                    false -> S1
                end
            );
            false -> xae_t12_fv_push_param_refs(al_cdr(Ps), Sc, Smap, Stk)
        end
    end.

%% Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
%% inline spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: alien-eval checks
%% each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use site's `y`.
xae_t12_fv_push_binder(E, Sc, Smap, Rem) ->
    Hs = string:lowercase(al_str(al_car(E))),
    Bs = case al_pairp(al_cdr(E)) of
        true -> al_car(al_cdr(E));
        false -> nil
    end,
    Nsc = xae_t12_fv_add_names(Bs, Sc),
    case (Hs =:= "lambda") of
        true -> xae_t12_fv_push_lam_refs(
            Bs,
            al_cdr(al_cdr(E)),
            Nsc,
            Smap,
            xae_t12_fv_push_body(xae_t12_fv_lam_body(E), Nsc, Rem)
        );
        false -> case ((Hs =:= "let") orelse (Hs =:= "par-let")) of
            true -> xae_t12_fv_push_bnd_specs(
                Bs,
                Sc,
                nil,
                Smap,
                xae_t12_fv_push_inits(Bs, Sc, xae_t12_fv_push_body(al_cdr(al_cdr(E)), Nsc, Rem))
            );
            false -> case (Hs =:= "let*") of
                true -> xae_t12_fv_push_bnd_specs(
                    Bs,
                    Sc,
                    true,
                    Smap,
                    xae_t12_fv_push_inits_seq(Bs, Sc, xae_t12_fv_push_body(al_cdr(al_cdr(E)), Nsc, Rem))
                );
                false -> case ((Hs =:= "if-some") orelse (Hs =:= "when-some")) of
                    true -> Sbs = case ((is_list(Bs) andalso Bs =/= []) andalso is_atom(al_car(Bs))) of
                        true -> [Bs];
                        false -> Bs
                    end,
                    Snsc = xae_t12_fv_add_names(Sbs, Sc),
                    Rest = al_cdr(al_cdr(E)),
                    ThenEs = case (Hs =:= "if-some") of
                        true ->
                            case (is_list(Rest) andalso Rest =/= []) of
                                true -> [al_car(Rest)];
                                false -> nil
                            end;
                        false -> Rest
                    end,
                    ElseEs = case ((Hs =:= "if-some") andalso (is_list(Rest) andalso Rest =/= [])) of
                        true -> al_cdr(Rest);
                        false -> nil
                    end,
                    xae_t12_fv_push_bnd_specs(
                        Sbs,
                        Sc,
                        true,
                        Smap,
                        xae_t12_fv_push_inits_seq(
                            Sbs,
                            Sc,
                            xae_t12_fv_push_body(ThenEs, Snsc, xae_t12_fv_push_body(ElseEs, Sc, Rem))
                        )
                    );
                    false -> case ((Hs =:= "if-match") orelse (Hs =:= "when-match")) of
                        true -> Pat = xae_t12_nth_or(1, E),
                        Scrut = xae_t12_nth_or(2, E),
                        Rest_1 = xae_t12_tail(3, E),
                        Psc = xae_t12_clause_binds(Pat, Smap, Sc),
                        ThenEs_1 = case (Hs =:= "if-match") of
                            true ->
                                case (is_list(Rest_1) andalso Rest_1 =/= []) of
                                    true -> [al_car(Rest_1)];
                                    false -> nil
                                end;
                            false -> Rest_1
                        end,
                        ElseEs_1 = case ((Hs =:= "if-match") andalso (is_list(Rest_1) andalso Rest_1 =/= [])) of
                            true -> al_cdr(Rest_1);
                            false -> nil
                        end,
                        xae_t12e_fv_push_pat_code(
                            Pat,
                            Sc,
                            Smap,
                            al_cons(al_cons(Scrut, Sc), xae_t12_fv_push_body(ThenEs_1, Psc, xae_t12_fv_push_body(ElseEs_1, Sc, Rem)))
                        );
                        false -> case ((Hs =:= "bind") orelse (Hs =:= "mv-let")) of
                            true -> xae_t12_fv_push_var_specs(
                                Bs,
                                Nsc,
                                Smap,
                                al_cons(al_cons(case al_pairp(al_cdr(al_cdr(E))) of
                                    true -> al_car(al_cdr(al_cdr(E)));
                                    false -> nil
                                end, Sc), xae_t12_fv_push_body(
                                    case al_pairp(al_cdr(al_cdr(E))) of
                                        true -> al_cdr(al_cdr(al_cdr(E)));
                                        false -> nil
                                    end,
                                    Nsc,
                                    Rem
                                ))
                            );
                            false -> case (Hs =:= "cond") of
                                true -> xae_t12_fv_push_clauses(al_cdr(E), Sc, 0, Smap, Rem);
                                false -> case (Hs =:= "case") of
                                    true -> al_cons(al_cons(Bs, Sc), xae_t12_fv_push_clauses(al_cdr(al_cdr(E)), Sc, 1, Smap, Rem));
                                    false -> case (Hs =:= "recv-match") of
                                        true -> xae_t12_fv_push_clauses(al_cdr(E), Sc, 2, Smap, Rem);
                                        false -> al_cons(al_cons(Bs, Sc), xae_t12_fv_push_clauses(al_cdr(al_cdr(E)), Sc, 2, Smap, Rem))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
%% tokens are types rather than expressions.
xae_t12_fv_lam_body(E) ->
    Rest = al_cdr(al_cdr(E)),
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (not al_null(al_car(Rest))) andalso
        (string:lowercase(al_str(al_car(Rest))) =:= "->")) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end.

%% Records call head `h` unless it names the binder, a name bound inside the predicate or a core special form.
xae_t12_fv_add_head(H, Bsym, Sc, Hs) ->
    S = string:lowercase(al_str(H)),
    case ((S =:= string:lowercase(al_str(Bsym))) orelse
        maps:is_key(S, Sc) orelse
        al_truthy(xae_t12_special_p(S))) of
        true -> Hs;
        false -> al_put(Hs, S, true)
    end.

%% Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
%% inside the predicate and a call head (a function name) may appear.  A refined alias is expanded at every
%% use site, so a free name would silently capture whatever the use site happens to bind under that name
%% (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns the
%% map `hs` extended with every free call head; a nil `ctx` only collects heads, and a `t` `ctx` every free value name
%% too (`xae-t12-free-refs`). Mirrors `xa-ref-fv-scan`.
% -spec xae_t12_fv_scan(any(), any(), any(), any(), any(), integer()) -> any().
xae_t12_fv_scan(Stk, Bsym, Ctx, Hs, Smap, N) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Hs;
        false -> case (N > xae_t12_fv_lim()) of
            true -> Hs;
            false -> It = al_car(Stk),
            E = al_car(It),
            Sc = al_cdr(It),
            Rem = al_cdr(Stk),
            case al_truthy(xae_t12_fv_literal_sym_p(E)) of
                true -> xae_t12_fv_scan(Rem, Bsym, Ctx, Hs, Smap, al_wrap((N + 1)));
                false -> case (is_atom(E) andalso
                    ((Ctx =:= nil orelse Ctx =:= []) orelse
                        (string:lowercase(al_str(E)) =:= string:lowercase(al_str(Bsym))) orelse
                        maps:is_key(string:lowercase(al_str(E)), Sc))) of
                    true -> xae_t12_fv_scan(Rem, Bsym, Ctx, Hs, Smap, al_wrap((N + 1)));
                    false -> case (is_atom(E) andalso (Ctx =:= true)) of
                        true -> xae_t12_fv_scan(
                            Rem,
                            Bsym,
                            Ctx,
                            al_put(Hs, string:lowercase(al_str(E)), true),
                            Smap,
                            al_wrap((N + 1))
                        );
                        false -> case is_atom(E) of
                            true -> xae_raise(("Type error: refinement predicate in " ++ (Ctx ++ (" references free variable " ++ (al_str(E) ++ ("; only the binder " ++ (al_str(Bsym) ++ " and function names may appear")))))));
                            false -> case (not (is_list(E) andalso E =/= [])) of
                                true -> xae_t12_fv_scan(Rem, Bsym, Ctx, Hs, Smap, al_wrap((N + 1)));
                                false -> case (not al_truthy(xae_case_proper_p(E))) of
                                    true -> xae_t12_fv_scan(Rem, Bsym, Ctx, Hs, Smap, al_wrap((N + 1)));
                                    false -> case (not is_atom(al_car(E))) of
                                        true -> xae_t12_fv_scan(xae_t12_fv_push_body(E, Sc, Rem), Bsym, Ctx, Hs, Smap, al_wrap((N + 1)));
                                        false -> case al_truthy(xae_t12_fv_opaque_head_p(string:lowercase(al_str(al_car(E))))) of
                                            true -> xae_t12_fv_scan(Rem, Bsym, Ctx, Hs, Smap, al_wrap((N + 1)));
                                            false -> case (string:lowercase(al_str(al_car(E))) =:= "quasiquote") of
                                                true -> xae_t12_fv_scan(
                                                    xae_t12_fv_push_body(xae_t12_qq_code(E), Sc, Rem),
                                                    Bsym,
                                                    Ctx,
                                                    Hs,
                                                    Smap,
                                                    al_wrap((N + 1))
                                                );
                                                false -> case al_truthy(xae_t12_fv_binder_head_p(string:lowercase(al_str(al_car(E))))) of
                                                    true -> xae_t12_fv_scan(xae_t12_fv_push_binder(E, Sc, Smap, Rem), Bsym, Ctx, Hs, Smap, al_wrap((N + 1)));
                                                    false -> xae_t12_fv_scan(
                                                        xae_t12_fv_push_body(al_cdr(E), Sc, Rem),
                                                        Bsym,
                                                        Ctx,
                                                        xae_t12_fv_add_head(al_car(E), Bsym, Sc, Hs),
                                                        Smap,
                                                        al_wrap((N + 1))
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

%% Runs the free-variable check over every predicate of one refined alias.
% -spec xae_t12_fv_chk_preds(any(), any(), string(), any()) -> any().
xae_t12_fv_chk_preds(Ps, Bsym, Ctx, Smap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false ->
            _R = xae_t12_fv_scan([al_cons(al_car(Ps), #{})], Bsym, Ctx, #{}, Smap, 0),
            xae_t12_fv_chk_preds(al_cdr(Ps), Bsym, Ctx, Smap)
    end.

%% Checks one `(type Name Target)` form in one of two passes, as the compiler orders them (`xa-ref-collect-refs` and
%% `xa-ref-fv-chk-type-forms`, then `xa-ref-chk-no-self`, `xa-ref-chk-rec-self` and `xa-ref-chk-ctr-self`): `mode` 0 runs
%% the free-variable check, so a refined target may only constrain its own binder, and the specs a record, container or
%% nullable target holds (`xae-t12-spec-leaves`: record fields, container elements and keys, at any depth) theirs;
%% `mode` 1 refuses a refined target's predicate naming a refined, record, container or plain alias (`bans` slot 0), a
%% record target's spec naming a record or plain alias or a container alias reaching a record alias (slot 1), and a
%% container alias's element spec naming a container, plain or record alias (slot 2), each its own included, rather than
%% re-entering an alias being expanded: `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` overflowed the
%% stack under `--check-contracts`. Reading record fields only, `(type BadCtr (vec (i64 p (= p y))))` and a record
%% field `(:v (vec (i64 p (= p y))))` read the caller's `y` here while every compiled build rejected them.
% -spec xae_t12_chk_alias_fv(any(), any(), any(), integer()) -> any().
xae_t12_chk_alias_fv(F, Smap, Bans, Mode) ->
    case (not ((is_list(F) andalso F =/= []) andalso
        (xae_proper_list_len_loop(F, 0) =:= 3) andalso
        (al_truthy(xae_t12_refine_shape_p(al_nth(2, F))) orelse
            al_truthy(xae_t15_record_form_p(al_nth(2, F))) orelse
            al_truthy(xae_t12_ctr_form_p(al_nth(2, F), Smap))))) of
        true -> true;
        false ->
            Tgt = al_nth(2, F),
            Hdr = al_nth(1, F),
            Nm = case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
                true -> string:lowercase(al_str(Hdr));
                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
                    is_atom(al_car(Hdr)) andalso
                    (not al_null(al_car(Hdr)))) of
                    true -> string:lowercase(al_str(al_car(Hdr)));
                    false -> ""
                end
            end,
            Tpset = case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xae_case_proper_p(Hdr))) of
                true -> xae_tparam_set(al_cdr(Hdr), #{});
                false -> #{}
            end,
            Rec = xae_t15_record_form_p(Tgt),
            Ctr = case (not al_truthy(Rec)) of true -> xae_t12_ctr_form_p(Tgt, Smap); false -> nil end,
            Hit = case (Mode =:= 0) of
                true -> nil;
                false -> case al_truthy(Rec) of
                    true -> xae_t12_rec_self_hit(xae_t12_spec_leaves([Tgt], Smap, nil), al_at(Bans, 1), Smap, Tpset);
                    false -> case (al_truthy(Ctr) andalso is_atom(Hdr)) of
                        true -> xae_t12_rec_self_hit(xae_t12_spec_leaves([Tgt], Smap, nil), al_at(Bans, 2), Smap, Tpset);
                        false -> case al_truthy(Ctr) of
                            true -> nil;
                            false -> case al_truthy(xae_t12_refine_base_p(al_car(Tgt), Smap, Tpset)) of
                                true -> xae_t12_names_alias(
                                    al_cdr(al_cdr(Tgt)),
                                    al_at(Bans, 0),
                                    string:lowercase(al_str(al_car(al_cdr(Tgt))))
                                );
                                false -> nil
                            end
                        end
                    end
                end
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> xae_raise(("Type error: refinement predicate of " ++ (Nm ++ (" may not name the refined type alias " ++ Hit))));
                false -> case (Mode =:= 1) of
                    true -> true;
                    false -> case (al_truthy(Rec) orelse al_truthy(Ctr)) of
                        true -> xae_t12_fv_chk_rec(xae_t12_spec_leaves([Tgt], Smap, nil), ("type " ++ Nm), Smap, Tpset);
                        false -> case (not al_truthy(xae_t12_refine_base_p(al_car(Tgt), Smap, Tpset))) of
                            true -> true;
                            false -> xae_t12_fv_chk_preds(al_cdr(al_cdr(Tgt)), al_car(al_cdr(Tgt)), ("type " ++ Nm), Smap)
                        end
                    end
                end
            end
    end.

%% First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
%% binder exempted, or nil. Mirrors the compiler's `xa-ref-rec-self-hit`.
xae_t12_rec_self_hit(Ts, Rset, Smap, Tpset) ->
    case ((not (is_list(Ts) andalso Ts =/= [])) orelse (al_len(Rset) =:= 0)) of
        true -> nil;
        false -> case al_truthy(xae_t12_refine_p(al_car(Ts), Smap, Tpset)) of
            true -> Hit = xae_t12_names_alias(
                al_cdr(al_cdr(al_car(Ts))),
                Rset,
                string:lowercase(al_str(al_car(al_cdr(al_car(Ts)))))
            ),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xae_t12_rec_self_hit(al_cdr(Ts), Rset, Smap, Tpset);
                false -> Hit
            end;
            false -> xae_t12_rec_self_hit(al_cdr(Ts), Rset, Smap, Tpset)
        end
    end.

%% The lowercase names of a program's record aliases, `(type Name (record ...))` generic or not, and to a fixed point
%% those of every alias whose target names one of them (`(type Cfg2 Cfg)`): the names whose use expands a record's field
%% contracts. Mirrors the compiler's `xa-ref-rec-alias-set`.
xae_t12_rec_alias_set(Forms) ->
    Tfs = xae_t12_type_forms(Forms, nil),
    xae_t12_rec_alias_fix(Tfs, xae_t12_rec_alias_seed(Tfs, #{}), 0).

%% Every three-element `(type Hdr Target)` form of a program, inside `progn`, `module` and `__xa_mod_top` wrappers too.
xae_t12_type_forms(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                al_truthy(xae_case_proper_p(F)))) of
                true -> xae_t12_type_forms(al_cdr(Forms), Acc);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "progn") orelse (Hn =:= "module")) of
                        true -> xae_t12_type_forms(al_cdr(Forms), xae_t12_type_forms(al_cdr(F), Acc));
                        false -> case ((Hn =:= "__xa_mod_top") andalso (xae_proper_list_len_loop(F, 0) >= 3)) of
                            true -> xae_t12_type_forms(al_cdr(Forms), xae_t12_type_forms([al_nth(2, F)], Acc));
                            false -> case ((Hn =:= "type") andalso (xae_proper_list_len_loop(F, 0) =:= 3)) of
                                true -> xae_t12_type_forms(al_cdr(Forms), al_cons(F, Acc));
                                false -> xae_t12_type_forms(al_cdr(Forms), Acc)
                            end
                        end
                    end
            end
    end.

%% The names of the record alias declarations among the `type` forms `tfs` added to `acc`.
xae_t12_rec_alias_seed(Tfs, Acc) ->
    case (not (is_list(Tfs) andalso Tfs =/= [])) of
        true -> Acc;
        false -> case al_truthy(xae_t15_record_form_p(al_nth(2, al_car(Tfs)))) of
            true -> xae_t12_rec_alias_seed(al_cdr(Tfs), xae_t12_add_nom(al_car(al_cdr(al_car(Tfs))), Acc));
            false -> xae_t12_rec_alias_seed(al_cdr(Tfs), Acc)
        end
    end.

%% Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes).
% -spec xae_t12_rec_alias_fix(any(), any(), integer()) -> any().
xae_t12_rec_alias_fix(Tfs, Set, N) ->
    Ns = xae_t12_rec_alias_step(Tfs, Set),
    case ((al_len(Ns) =:= al_len(Set)) orelse (N > 64)) of
        true -> Ns;
        false -> xae_t12_rec_alias_fix(Tfs, Ns, al_wrap((N + 1)))
    end.

%% One pass of `xae-t12-rec-alias-fix`.
xae_t12_rec_alias_step(Tfs, Set) ->
    case (not (is_list(Tfs) andalso Tfs =/= [])) of
        true -> Set;
        false ->
            Tg = al_nth(2, al_car(Tfs)),
            xae_t12_rec_alias_step(
                al_cdr(Tfs),
                case (is_atom(Tg) andalso
                    (not (Tg =:= nil orelse Tg =:= [])) andalso
                    maps:is_key(string:lowercase(al_str(Tg)), Set)) of
                    true -> xae_t12_add_nom(al_car(al_cdr(al_car(Tfs))), Set);
                    false -> Set
                end
            )
    end.

%% The lowercase names of the non-generic aliases the compiler's container alias table holds (`xa-ref-collect-ctr-aliases`):
%% every `(type Name T)` whose target is a container, a nullable `(? T)` or a plain name. A refined alias's predicate may
%% name none of them (`xa-ref-chk-no-self`), and a container alias's element spec no container one.
xae_t12_ctr_alias_set(Tfs, Smap, Acc) ->
    case (not (is_list(Tfs) andalso Tfs =/= [])) of
        true -> Acc;
        false ->
            Hdr = al_car(al_cdr(al_car(Tfs))),
            Tg = al_nth(2, al_car(Tfs)),
            xae_t12_ctr_alias_set(
                al_cdr(Tfs),
                Smap,
                case (is_atom(Hdr) andalso
                    (not (Hdr =:= nil orelse Hdr =:= [])) andalso
                    (al_truthy(xae_t12_ctr_form_p(Tg, Smap)) orelse
                        (is_atom(Tg) andalso (not (Tg =:= nil orelse Tg =:= [])) andalso (not (Tg =:= true))))) of
                    true -> al_put(Acc, string:lowercase(al_str(Hdr)), true);
                    false -> Acc
                end
            )
    end.

%% `rset` with every plain alias and every container or nullable alias reaching a record alias (`xae-t12-ctr-reaches-p`)
%% added: the names a record alias's field spec may not mention, as the compiler's record alias table and
%% `xa-ref-ctr-rec-set` give them, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
xae_t12_ctr_rec_set(Tfs, Smap, Acc) ->
    case (not (is_list(Tfs) andalso Tfs =/= [])) of
        true -> Acc;
        false ->
            Hdr = al_car(al_cdr(al_car(Tfs))),
            Tg = al_nth(2, al_car(Tfs)),
            Take = case is_atom(Hdr) of
                true ->
                    case (not (Hdr =:= nil orelse Hdr =:= [])) of
                        true ->
                            case (is_atom(Tg) andalso (not (Tg =:= nil orelse Tg =:= [])) andalso (not (Tg =:= true))) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(xae_t12_ctr_form_p(Tg, Smap)) of
                                        true ->
                                            xae_t12_ctr_reaches_p([Tg], Smap, #{}, 0);
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xae_t12_ctr_rec_set(
                al_cdr(Tfs),
                Smap,
                case al_truthy(Take) of
                    true -> al_put(Acc, string:lowercase(al_str(Hdr)), true);
                    false -> Acc
                end
            )
    end.

%% True when a type on the worklist names a record alias (`xae-t12-recal-name`), directly or through `(? ...)`, container
%% key and element types, inline record fields and container aliases (`xae-t12-ctral-rhs`), each alias followed once (at
%% most 4096 steps). Mirrors the compiler's `xa-ref-ctr-reaches-p`.
% -spec xae_t12_ctr_reaches_p(any(), any(), any(), integer()) -> boolean().
xae_t12_ctr_reaches_p(Stk, Smap, Seen, N) ->
    case ((not (is_list(Stk) andalso Stk =/= [])) orelse (N > 4096)) of
        true -> nil;
        false ->
            U = xae_t12_unwrap_opt(al_car(Stk)),
            Cn = xae_t12_ctral_name(U, Smap, #{}),
            case (not (xae_t12_recal_name(U, Smap, #{}) =:= "")) of
                true -> true;
                false -> case ((not (Cn =:= "")) andalso (not maps:is_key(Cn, Seen))) of
                    true -> xae_t12_ctr_reaches_p(
                        al_cons(xae_t12_ctral_rhs(Cn, Smap, 0), al_cdr(Stk)),
                        Smap,
                        al_put(Seen, Cn, true),
                        al_wrap((N + 1))
                    );
                    false -> xae_t12_ctr_reaches_p((xae_t12_type_kids(U, Smap) ++ al_cdr(Stk)), Smap, Seen, al_wrap((N + 1)))
                end
            end
    end.

%% Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
%% (`xae-t12-rec-leaves`), each spec's predicates against its own binder: a record alias is expanded at every use site
%% like a refined one, so `(type E (record (:k (i64 q (= q y)))))` read the caller's `y`. Mirrors `xa-ref-fv-chk-rec`.
% -spec xae_t12_fv_chk_rec(any(), string(), any(), any()) -> any().
xae_t12_fv_chk_rec(Ts, Ctx, Smap, Tpset) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t12_refine_p(al_car(Ts), Smap, Tpset)) of
            true -> xae_t12_fv_chk_preds(al_cdr(al_cdr(al_car(Ts))), al_car(al_cdr(al_car(Ts))), Ctx, Smap),
            xae_t12_fv_chk_rec(al_cdr(Ts), Ctx, Smap, Tpset);
            false -> xae_t12_fv_chk_rec(al_cdr(Ts), Ctx, Smap, Tpset)
        end
    end.

%% First refined-alias name mentioned anywhere inside a predicate, in a value or a type position alike; such a
%% predicate would re-enter the alias being expanded, so it fails closed instead of growing without bound.
%% The refinement's own binder is exempt: it is a local binding that may legally share an alias's spelling. Quoted data,
%% vector literals and the template part of a `quasiquote` are skipped, as the compiler's `xa-ref-names-alias-loop`
%% skips them: `'(Even b)` is data, and reading it as a mention rejected an alias the compiler accepts.
% -spec xae_t12_names_alias(any(), any(), string()) -> any().
xae_t12_names_alias(E, Rtab, Bnd) ->
    xae_t12_names_alias_loop([E], Rtab, Bnd).

%% Worklist half of `xae-t12-names-alias` over element forms only, as the compiler's scan: every element of a node is
%% pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
% -spec xae_t12_names_alias_loop(any(), any(), string()) -> any().
xae_t12_names_alias_loop(Stk, Rtab, Bnd) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Hs = case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (not al_null(al_car(E)))) of
                true -> string:lowercase(al_str(al_car(E)));
                false -> ""
            end,
            case (is_atom(E) andalso
                (not (E =:= nil orelse E =:= [])) andalso
                (not (string:lowercase(al_str(E)) =:= Bnd)) andalso
                maps:is_key(string:lowercase(al_str(E)), Rtab)) of
                true -> string:lowercase(al_str(E));
                false -> case (not (is_list(E) andalso E =/= [])) of
                    true -> xae_t12_names_alias_loop(al_cdr(Stk), Rtab, Bnd);
                    false -> case ((Hs =:= "quote") orelse (Hs =:= "__xa_vec_lit")) of
                        true -> xae_t12_names_alias_loop(al_cdr(Stk), Rtab, Bnd);
                        false -> case (Hs =:= "quasiquote") of
                            true -> xae_t12_names_alias_loop((xae_t12_qq_code(E) ++ al_cdr(Stk)), Rtab, Bnd);
                            false -> xae_t12_names_alias_loop(xae_t12_push_elems(E, al_cdr(Stk)), Rtab, Bnd)
                        end
                    end
                end
            end
    end.

%% Collects the lowercase name of every refined `(type Name (Base b pred ...))` alias in a program, so the
%% self-reference check knows which names re-enter a refinement.
xae_t12_collect_ref_aliases(Forms, Smap, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
                true -> xae_t12_collect_ref_aliases(al_cdr(Forms), Smap, Acc);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (((Hn =:= "progn") orelse (Hn =:= "module")) andalso al_truthy(xae_case_proper_p(F))) of
                        true -> xae_t12_collect_ref_aliases(al_cdr(Forms), Smap, xae_t12_collect_ref_aliases(al_cdr(F), Smap, Acc));
                        false -> case ((Hn =:= "__xa_mod_top") andalso (xae_proper_list_len_loop(F, 0) >= 3)) of
                            true -> xae_t12_collect_ref_aliases(
                                al_cdr(Forms),
                                Smap,
                                xae_t12_collect_ref_aliases([al_nth(2, F)], Smap, Acc)
                            );
                            false -> case ((Hn =:= "type") andalso
                                (xae_proper_list_len_loop(F, 0) =:= 3) andalso
                                al_truthy(xae_t12_refine_shape_p(al_nth(2, F)))) of
                                true -> xae_t12_collect_ref_aliases(al_cdr(Forms), Smap, xae_t12_add_nom(al_nth(1, F), Acc));
                                false -> xae_t12_collect_ref_aliases(al_cdr(Forms), Smap, Acc)
                            end
                        end
                    end
            end
    end.

%% Walks a whole expanded program applying the alias capture checks of pass `mode` (`xae-t12-chk-alias-fv`, under the
%% ban sets `bans`) to every `(type ...)` declaration, inside `progn`, `module` and rewritten `__xa_mod_top` wrappers alike.
% -spec xae_t12_chk_aliases(any(), any(), any(), integer()) -> any().
xae_t12_chk_aliases(Forms, Smap, Bans, Mode) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (((Hn =:= "progn") orelse (Hn =:= "module")) andalso al_truthy(xae_case_proper_p(F))) of
                        true -> xae_t12_chk_aliases(al_cdr(F), Smap, Bans, Mode);
                        false -> case ((Hn =:= "__xa_mod_top") andalso (xae_proper_list_len_loop(F, 0) >= 3)) of
                            true -> xae_t12_chk_aliases([al_nth(2, F)], Smap, Bans, Mode);
                            false -> case (Hn =:= "type") of
                                true -> xae_t12_chk_alias_fv(F, Smap, Bans, Mode);
                                false -> true
                            end
                        end
                    end;
                false -> true
            end,
            xae_t12_chk_aliases(al_cdr(Forms), Smap, Bans, Mode)
    end.

%% Free call heads of a predicate list: the function names its calls reach from the declaration site.
xae_t12_hy_heads(Ps, Smap, Hs) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Hs;
        false ->
            xae_t12_hy_heads(
                al_cdr(Ps),
                Smap,
                xae_t12_fv_scan([al_cons(al_car(Ps), #{})], nil, nil, Hs, Smap, 0)
            )
    end.

%% Free names of a predicate list: every function it calls and every value name it reads without binding it itself, a
%% function passed by value (`(funcall even-p y)`) included. Mirrors the compiler's `xa-ref-free-refs`.
xae_t12_free_refs(Ps, Smap, Hs) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Hs;
        false ->
            xae_t12_free_refs(
                al_cdr(Ps),
                Smap,
                xae_t12_fv_scan([al_cons(al_car(Ps), #{})], nil, true, Hs, Smap, 0)
            )
    end.

%% Alias-contributed predicates of a binder or return annotation over `to`, one `(let ((b to)) p ...)` per chain level
%% (`xae-t12-lvl-lets`): those of a refined alias name, of the refined alias base of an inline spec, of the inner type of
%% a nullable `(? T)`, of every field type of an inline record (`xae-t12-rec-leaves`), of every element and key type of a
%% container annotation (`xae-t12-ctr-elems`), every element predicate of a container alias (`xae-t12-ctr-alias-part`),
%% or (`ret`) of the type heading a two-element `(T pred)` return with a predicate-shaped `pred`
%% (`xae-t12-ret-pred-form-p`). A type parameter of `tpset` and any other annotation contribute nothing, and an inline
%% predicate belongs to its own use site. Scanning each level under its own binder, never the renamed predicates, keeps
%% `(p 1)` from reading as a call of `to`. Mirrors `xa-ref-alias-part`.
% -spec xae_t12_alias_part(any(), any(), any(), any(), boolean()) -> any().
xae_t12_alias_part(Rawt, Smap, Tpset, To, Ret) ->
    case al_truthy(xae_t12_opt_type_p(Rawt)) of
        true -> xae_t12_alias_part(al_car(al_cdr(Rawt)), Smap, Tpset, To, nil);
        false -> case al_truthy(xae_t15_record_form_p(Rawt)) of
            true -> xae_t12_alias_parts(xae_t12_rec_leaves([Rawt], nil), Smap, Tpset, To, nil);
            false -> case al_pairp(xae_t12_ctr_elems(Rawt, Smap)) of
                true -> xae_t12_alias_parts(xae_t12_ctr_elems(Rawt, Smap), Smap, Tpset, To, nil);
                false -> case (al_truthy(Ret) andalso
                    (is_list(Rawt) andalso Rawt =/= []) andalso
                    (xae_proper_list_len_loop(Rawt, 0) =:= 2) andalso
                    al_truthy(xae_t12_ret_pred_form_p(al_car(al_cdr(Rawt)), Smap, Tpset))) of
                    true -> xae_t12_alias_part(al_car(Rawt), Smap, Tpset, To, nil);
                    false -> R = case (is_atom(Rawt) andalso (not (Rawt =:= nil orelse Rawt =:= []))) of
                        true -> xae_t12_refine_of(Rawt, Smap, Tpset);
                        false -> case ((is_list(Rawt) andalso Rawt =/= []) andalso al_truthy(xae_t12_refine_p(Rawt, Smap, Tpset))) of
                            true -> xae_t12_refine_of(al_car(Rawt), Smap, Tpset);
                            false -> nil
                        end
                    end,
                    case (not (R =:= nil orelse R =:= [])) of
                        true -> xae_t12_lvl_lets(al_cdr(R), al_car(R), To, nil, nil);
                        false -> case (not (xae_t12_recal_name(Rawt, Smap, Tpset) =:= "")) of
                            true -> xae_t12_rec_alias_part(Rawt, Smap, Tpset, To);
                            false -> case (is_atom(Rawt) andalso (not (Rawt =:= nil orelse Rawt =:= []))) of
                                true -> xae_t12_ctr_alias_part(Rawt, Smap, Tpset, To);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Every field predicate of the record a record alias names (`(type E (record (:port Pos)))` or
%% `(type E (record (:port (i64 p (pos-p p)))))`, chained or generic), inline field specs included, plus any
%% alias-contributed predicates of a generic record alias's type arguments. Mirrors `xae-t12-ctr-alias-part`.
xae_t12_rec_alias_part(Rawt, Smap, Tpset, To) ->
    Nm = xae_t12_recal_name(Rawt, Smap, Tpset),
    Rhs = case (Nm =:= "") of
        true -> nil;
        false -> xae_t12_recal_rhs(Nm, Smap, 0)
    end,
    Arec = case (Nm =:= "") of
        true -> nil;
        false -> xae_lookup_alias(Nm, Smap)
    end,
    Rtps = case ((not (Arec =:= nil orelse Arec =:= [])) andalso al_pairp(al_at(Arec, 0))) of
        true -> xae_tparam_set(al_at(Arec, 0), Tpset);
        false -> Tpset
    end,
    Own = case (Rhs =:= nil orelse Rhs =:= []) of
        true -> nil;
        false -> xae_t12_ctr_full_parts([Rhs], Smap, Rtps, To, nil, al_put(#{}, Nm, true), 0)
    end,
    case (is_list(Rawt) andalso Rawt =/= []) of
        true -> (Own ++ xae_t12_alias_parts(al_cdr(Rawt), Smap, Tpset, To, nil));
        false -> Own
    end.

%% Every element and key predicate of the container a container alias name declares (`(type Evens (list Even))`,
%% chained or nullable), inline element specs included: the declaration is expanded at the use site. nil for a type
%% parameter of `tpset` or any other name. Mirrors the compiler's `xa-ref-ctr-alias-part`.
xae_t12_ctr_alias_part(Rawt, Smap, Tpset, To) ->
    Nm = string:lowercase(al_str(Rawt)),
    case maps:is_key(Nm, Tpset) of
        true -> nil;
        false ->
            Rhs = xae_t12_ctr_alias_rhs(Nm, Smap, 0),
            case (Rhs =:= nil orelse Rhs =:= []) of
                true -> nil;
                false -> xae_t12_ctr_full_parts([Rhs], Smap, Tpset, To, nil, al_put(#{}, Nm, true), 0)
            end
    end.

%% The target the non-generic alias `nm` declares, followed through plain and nullable alias chains (16 hops), when it
%% is a container or a nullable container whose elements may be refined; nil otherwise.
% -spec xae_t12_ctr_alias_rhs(string(), any(), integer()) -> any().
xae_t12_ctr_alias_rhs(Nm, Smap, N) ->
    Arec = case (N > 16) of
        true -> nil;
        false -> xae_lookup_alias(Nm, Smap)
    end,
    case ((Arec =:= nil orelse Arec =:= []) orelse (not al_null(al_at(Arec, 0)))) of
        true -> nil;
        false ->
            U = xae_t12_unwrap_opt(al_at(Arec, 1)),
            case al_pairp(xae_t12_ctr_ref_elems(U, Smap)) of
                true -> al_at(Arec, 1);
                false -> case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
                    true -> xae_t12_ctr_alias_rhs(string:lowercase(al_str(U)), Smap, al_wrap((N + 1)));
                    false -> nil
                end
            end
    end.

%% Worker of `xae-t12-ctr-alias-part` over a worklist of types as written: the predicate levels of every refined alias
%% and inline refinement spec found through `(? ...)` wrappers, container elements, record fields and container aliases
%% (each followed once, `seen`), one `(let ((b to)) p ...)` each, at most 512 steps.
% -spec xae_t12_ctr_full_parts(any(), any(), any(), any(), any(), any(), integer()) -> any().
xae_t12_ctr_full_parts(Todo, Smap, Tpset, To, Acc, Seen, N) ->
    case ((not (is_list(Todo) andalso Todo =/= [])) orelse (N > 512)) of
        true -> Acc;
        false ->
            U = xae_t12_unwrap_opt(al_car(Todo)),
            Rest = al_cdr(Todo),
            case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
                true -> Nm = string:lowercase(al_str(U)),
                R = xae_t12_refine_of(U, Smap, Tpset),
                Rnm = case ((not (R =:= nil orelse R =:= [])) orelse maps:is_key(Nm, Seen)) of
                    true -> "";
                    false -> xae_t12_recal_name(U, Smap, Tpset)
                end,
                Crhs = case ((not (R =:= nil orelse R =:= [])) orelse
                    (not (Rnm =:= "")) orelse
                    maps:is_key(Nm, Seen) orelse
                    maps:is_key(Nm, Tpset)) of
                    true -> nil;
                    false -> xae_t12_ctr_alias_rhs(Nm, Smap, 0)
                end,
                case (not (R =:= nil orelse R =:= [])) of
                    true -> xae_t12_ctr_full_parts(
                        Rest,
                        Smap,
                        Tpset,
                        To,
                        (Acc ++ xae_t12_lvl_lets(al_cdr(R), al_car(R), To, nil, nil)),
                        Seen,
                        al_wrap((N + 1))
                    );
                    false -> case (not (Rnm =:= "")) of
                        true -> Arec = xae_lookup_alias(Rnm, Smap),
                        Rtps = case ((not (Arec =:= nil orelse Arec =:= [])) andalso al_pairp(al_at(Arec, 0))) of
                            true -> xae_tparam_set(al_at(Arec, 0), Tpset);
                            false -> Tpset
                        end,
                        Acc1 = xae_t12_ctr_full_parts(
                            [xae_t12_recal_rhs(Rnm, Smap, 0)],
                            Smap,
                            Rtps,
                            To,
                            Acc,
                            al_put(Seen, Rnm, true),
                            al_wrap((N + 1))
                        ),
                        xae_t12_ctr_full_parts(Rest, Smap, Tpset, To, Acc1, al_put(Seen, Rnm, true), al_wrap((N + 1)));
                        false -> case (not (Crhs =:= nil orelse Crhs =:= [])) of
                            true -> xae_t12_ctr_full_parts(
                                al_cons(Crhs, Rest),
                                Smap,
                                Tpset,
                                To,
                                Acc,
                                al_put(Seen, Nm, true),
                                al_wrap((N + 1))
                            );
                            false -> xae_t12_ctr_full_parts(Rest, Smap, Tpset, To, Acc, Seen, al_wrap((N + 1)))
                        end
                    end
                end;
                false -> case (not (xae_t12_recal_name(U, Smap, Tpset) =:= "")) of
                    true -> Rnm_1 = xae_t12_recal_name(U, Smap, Tpset),
                    Acc1_1 = case maps:is_key(Rnm_1, Seen) of
                        true -> Acc;
                        false ->
                            Arec_1 = xae_lookup_alias(Rnm_1, Smap),
                            Rtps_1 = case ((not (Arec_1 =:= nil orelse Arec_1 =:= [])) andalso al_pairp(al_at(Arec_1, 0))) of
                                true -> xae_tparam_set(al_at(Arec_1, 0), Tpset);
                                false -> Tpset
                            end,
                            xae_t12_ctr_full_parts(
                                [xae_t12_recal_rhs(Rnm_1, Smap, 0)],
                                Smap,
                                Rtps_1,
                                To,
                                Acc,
                                al_put(Seen, Rnm_1, true),
                                al_wrap((N + 1))
                            )
                    end,
                    Acc2 = case (is_list(U) andalso U =/= []) of
                        true -> (Acc1_1 ++ xae_t12_alias_parts(al_cdr(U), Smap, Tpset, To, nil));
                        false -> Acc1_1
                    end,
                    xae_t12_ctr_full_parts(Rest, Smap, Tpset, To, Acc2, al_put(Seen, Rnm_1, true), al_wrap((N + 1)));
                    false -> case al_truthy(xae_t12_refine_p(U, Smap, Tpset)) of
                        true -> xae_t12_ctr_full_parts(
                            al_cons(al_car(U), Rest),
                            Smap,
                            Tpset,
                            To,
                            (Acc ++ xae_t12_lvl_lets(al_cdr(al_cdr(U)), string:lowercase(al_str(al_car(al_cdr(U)))), To, nil, nil)),
                            Seen,
                            al_wrap((N + 1))
                        );
                        false -> case al_pairp(xae_t12_ctr_ref_elems(U, Smap)) of
                            true -> xae_t12_ctr_full_parts(
                                (xae_t12_ctr_ref_elems(U, Smap) ++ Rest),
                                Smap,
                                Tpset,
                                To,
                                Acc,
                                Seen,
                                al_wrap((N + 1))
                            );
                            false -> case al_truthy(xae_t15_record_form_p(U)) of
                                true -> xae_t12_ctr_full_parts(
                                    (xae_t12_rec_leaves([U], nil) ++ Rest),
                                    Smap,
                                    Tpset,
                                    To,
                                    Acc,
                                    Seen,
                                    al_wrap((N + 1))
                                );
                                false -> xae_t12_ctr_full_parts(Rest, Smap, Tpset, To, Acc, Seen, al_wrap((N + 1)))
                            end
                        end
                    end
                end
            end
    end.

%% `xae-t12-alias-part` of every field type of an inline record (`xae-t12-rec-leaves`), appended in turn.
xae_t12_alias_parts(Ts, Smap, Tpset, To, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> Acc;
        false ->
            xae_t12_alias_parts(
                al_cdr(Ts),
                Smap,
                Tpset,
                To,
                (Acc ++ xae_t12_alias_part(al_car(Ts), Smap, Tpset, To, nil))
            )
    end.

%% True for a nullable `(? T)` type annotation.
% -spec xae_t12_opt_type_p(any()) -> boolean().
xae_t12_opt_type_p(Texpr) ->
    ((is_list(Texpr) andalso Texpr =/= []) andalso
        is_atom(al_car(Texpr)) andalso
        (not al_null(al_car(Texpr))) andalso
        (string:lowercase(al_str(al_car(Texpr))) =:= "?") andalso
        al_pairp(al_cdr(Texpr)) andalso
        al_null(al_cdr(al_cdr(Texpr)))).

%% True for a multi-value `(values T0 T1 ...)` return annotation.
% -spec xae_t12_values_type_p(any()) -> boolean().
xae_t12_values_type_p(Texpr) ->
    ((is_list(Texpr) andalso Texpr =/= []) andalso
        is_atom(al_car(Texpr)) andalso
        (not al_null(al_car(Texpr))) andalso
        (string:lowercase(al_str(al_car(Texpr))) =:= "values") andalso
        al_pairp(al_cdr(Texpr))).

%% Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
%% multi-value `(values T0 T1 ...)` return, slot `k` checked over `result` / `__xa_cr<k>` (`xae-t12-values-ret-preds`).
% -spec xae_t12_hy_chk_ret(any(), any(), any(), any(), string()) -> any().
xae_t12_hy_chk_ret(Rawret, Locals, Smap, Tpset, Ctx) ->
    case al_truthy(xae_t12_values_type_p(Rawret)) of
        true -> xae_t12_hy_chk_binders(xae_t12_slot_specs(al_cdr(Rawret), 0, nil), Locals, Smap, Tpset, Ctx);
        false -> xae_t12_hy_chk(xae_t12_alias_part(Rawret, Smap, Tpset, result, true), Locals, Smap, Ctx)
    end.

%% The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds.
% -spec xae_t12_slot_specs(any(), integer(), any()) -> any().
xae_t12_slot_specs(Slots, Idx, Acc) ->
    case (not (is_list(Slots) andalso Slots =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t12_slot_specs(
                al_cdr(Slots),
                al_wrap((Idx + 1)),
                al_cons([
                    case (Idx =:= 0) of
                        true -> result;
                        false -> al_sym(("__xa_cr" ++ al_str(Idx)))
                    end,
                    al_car(Slots)
                ], Acc)
            )
    end.

%% First key of `ks` that the local set binds, or nil.
xae_t12_hy_first_hit(Ks, Locals) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> nil;
        false -> case maps:is_key(al_car(Ks), Locals) of
            true -> al_car(Ks);
            false -> xae_t12_hy_first_hit(al_cdr(Ks), Locals)
        end
    end.

%% Rejects a contract whose alias predicates call a name a local binding of the expansion site shadows, with the
%% compiler's exact diagnostic: the synthesized `requires` / `ensures` would call that local instead.
% -spec xae_t12_hy_chk(any(), any(), any(), string()) -> any().
xae_t12_hy_chk(Ps, Locals, Smap, Ctx) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (al_len(Locals) =:= 0)) of
        true -> true;
        false ->
            Hit = xae_t12_hy_first_hit(maps:keys(xae_t12_hy_heads(Ps, Smap, #{})), Locals),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> true;
                false -> xae_raise(("Type error: refinement predicate expanded in " ++ Ctx ++ " calls " ++ Hit ++ ", which a local binding of the same name shadows there; rename that local"))
            end
    end.

%% Hygiene of every refined-alias binder of a parameter or field list against the local set.
% -spec xae_t12_hy_chk_binders(any(), any(), any(), any(), string()) -> any().
xae_t12_hy_chk_binders(Ps, Locals, Smap, Tpset, Ctx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            is_atom(al_car(al_car(Ps))) andalso
            (not al_null(al_car(al_car(Ps))))) of
            true -> xae_t12_hy_chk(
                xae_t12_alias_part(al_car(al_cdr(al_car(Ps))), Smap, Tpset, al_car(al_car(Ps)), nil),
                Locals,
                Smap,
                Ctx
            ),
            xae_t12_hy_chk_binders(al_cdr(Ps), Locals, Smap, Tpset, Ctx);
            false -> xae_t12_hy_chk_binders(al_cdr(Ps), Locals, Smap, Tpset, Ctx)
        end
    end.

%% Hygiene of one `def` / `defun` / `impl` or trait method: parameter predicates against the parameter names its
%% `requires` sees, the return predicate against those plus `result`. `(def f ((x Even) (even-p (fn (i64) bool))) ...)`
%% accepted an odd `Even` through the caller's `even-p` under `--check-contracts`. Its generic type parameters, and
%% `ctps` of an enclosing trait or parameterized impl, name no alias (`(def (id E) ((x E) (even-p i64)) ...)`).
xae_t12_hy_chk_def(F, Smap, Ctps) ->
    case (not (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F))))) of
        true -> true;
        false ->
            Ps = al_nth(2, F),
            Hdr = al_car(al_cdr(F)),
            Tpset = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> map_merge(Ctps, xae_t12_hdr_tps(al_cdr(Hdr), #{}));
                false -> Ctps
            end,
            Locals = xae_t12_fv_add_names(Ps, #{}),
            Ctx = (string:lowercase(al_str(al_car(F))) ++ " " ++ al_str(case (is_list(Hdr) andalso Hdr =/= []) of
    true -> al_car(Hdr);
    false -> Hdr
end)),
            After = al_cdr(al_cdr(al_cdr(F))),
            xae_t12_hy_chk_binders(Ps, Locals, Smap, Tpset, Ctx),
            case ((is_list(After) andalso After =/= []) andalso
                is_atom(al_car(After)) andalso
                (not al_null(al_car(After))) andalso
                (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                al_pairp(al_cdr(After))) of
                true -> xae_t12_hy_chk_ret(al_car(al_cdr(After)), al_put(Locals, "result", true), Smap, Tpset, Ctx);
                false -> true
            end
    end.

%% Adds the lowercase name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`,
%% without raising on a malformed entry (declaration validation reports those). Mirrors `xa-ref-tp-names`.
xae_t12_hdr_tps(Ps, Tps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Tps;
        false -> case (is_atom(al_car(Ps)) andalso (not al_null(al_car(Ps)))) of
            true -> xae_t12_hdr_tps(al_cdr(Ps), al_put(Tps, string:lowercase(al_str(al_car(Ps))), true));
            false -> case (al_pairp(al_car(Ps)) andalso
                is_atom(al_car(al_car(Ps))) andalso
                (not al_null(al_car(al_car(Ps))))) of
                true -> xae_t12_hdr_tps(al_cdr(Ps), al_put(Tps, string:lowercase(al_str(al_car(al_car(Ps)))), true));
                false -> xae_t12_hdr_tps(al_cdr(Ps), Tps)
            end
        end
    end.

%% Type parameters a `trait` or parameterized `impl` form gives its members: `(trait (C a) ...)` and `(impl ((a Ord))
%% (Ord (list a)) ...)` bind `a` in every method signature and body. Mirrors the compiler's `xa-ref-scope-tps`.
% -spec xae_t12_ctr_tps(any(), string()) -> any().
xae_t12_ctr_tps(F, Hn) ->
    case ((Hn =:= "trait") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_car(al_cdr(F)))) of
        true -> xae_t12_hdr_tps(al_cdr(al_car(al_cdr(F))), #{});
        false -> case ((Hn =:= "impl") andalso
            al_pairp(al_cdr(F)) andalso
            al_pairp(al_cdr(al_cdr(F))) andalso
            al_pairp(al_car(al_cdr(F))) andalso
            al_pairp(al_nth(2, F)) andalso
            is_atom(al_car(al_nth(2, F))) andalso
            (not al_null(al_car(al_nth(2, F)))) andalso
            (not al_truthy(begin
                H = string:lowercase(al_str(al_car(al_nth(2, F)))),
                ((H =:= "def") orelse (H =:= "defun"))
            end))) of
            true -> xae_t12_hdr_tps(al_car(al_cdr(F)), #{});
            false -> #{}
        end
    end.

%% Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every field
%% name, and the compiler's generated accessor `ensures` binds `result`.
% -spec xae_t12_hy_chk_fields(any(), any(), any(), string()) -> any().
xae_t12_hy_chk_fields(Fs, Smap, Tpset, Ctx) ->
    xae_t12_hy_chk_binders(Fs, al_put(xae_t12_fv_add_names(Fs, #{}), "result", true), Smap, Tpset, Ctx).

%% Hygiene of one `struct` / `defstruct`, its grouped field-list syntax unwrapped exactly as the evaluator does; its own
%% type parameters name no alias.
xae_t12_hy_chk_struct(F, Smap) ->
    case (not al_pairp(al_cdr(F))) of
        true -> true;
        false ->
            Hinfo = xae_parse_type_hdr(al_car(al_cdr(F)), "Struct error"),
            Tpset = xae_tparam_set(al_at(Hinfo, 2), #{}),
            xae_t12_hy_chk_fields(
                xae_defstruct_raw_fields(al_cdr(al_cdr(F)), Tpset, Smap),
                Smap,
                Tpset,
                ("struct " ++ string:lowercase(al_at(Hinfo, 0)))
            )
    end.

%% Hygiene of every variant of one `data` declaration under its type parameters `tpset`.
% -spec xae_t12_hy_chk_vars(any(), any(), any(), string()) -> any().
xae_t12_hy_chk_vars(Vs, Smap, Tpset, Ctx) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> true;
        false -> case al_pairp(al_car(Vs)) of
            true -> xae_t12_hy_chk_fields(
                xae_rewrite_fields_type_promote(al_cdr(al_car(Vs)), Smap, Tpset, nil),
                Smap,
                Tpset,
                Ctx
            ),
            xae_t12_hy_chk_vars(al_cdr(Vs), Smap, Tpset, Ctx);
            false -> xae_t12_hy_chk_vars(al_cdr(Vs), Smap, Tpset, Ctx)
        end
    end.

%% Hygiene of one `data` declaration.
xae_t12_hy_chk_data(F, Smap) ->
    Hinfo = xae_parse_type_hdr(al_car(al_cdr(F)), "Data error"),
    xae_t12_hy_chk_vars(
        al_cdr(al_cdr(F)),
        Smap,
        xae_tparam_set(al_at(Hinfo, 2), #{}),
        ("data " ++ string:lowercase(al_at(Hinfo, 0)))
    ).

%% True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
%% a parameter list and the return arrow. Mirrors the compiler's `xa-ref-req-method-p`.
% -spec xae_t12_req_method_p(any()) -> boolean().
xae_t12_req_method_p(M) ->
    ((is_list(M) andalso M =/= []) andalso
        is_atom(al_car(M)) andalso
        (not al_null(al_car(M))) andalso
        (not al_truthy(xae_impl_def_head_p(al_car(M)))) andalso
        al_pairp(al_cdr(M)) andalso
        (al_null(al_car(al_cdr(M))) orelse al_pairp(al_car(al_cdr(M)))) andalso
        al_pairp(al_cdr(al_cdr(M))) andalso
        is_atom(al_nth(2, M)) andalso
        (not al_null(al_nth(2, M))) andalso
        (al_str(al_nth(2, M)) =:= "->") andalso
        al_pairp(al_cdr(al_cdr(al_cdr(M))))).

%% Hygiene of every member of one trait body under its type parameters `ctps`, skipping a `:super <spec>` clause: a
%% default method as a definition, and a required method's refined parameters against its parameter names and its
%% refined return against those plus `result`, the scopes its carried contracts see in each impl. Mirrors the
%% compiler's `xa-ref-rw-trait-sig` check.
xae_t12_hy_trait(Ms, Smap, Ctps) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> true;
        false -> case (is_atom(al_car(Ms)) andalso
            (not al_null(al_car(Ms))) andalso
            (string:lowercase(al_str(al_car(Ms))) =:= ":super")) of
            true -> xae_t12_hy_trait(
                case al_pairp(al_cdr(Ms)) of
                    true -> al_cdr(al_cdr(Ms));
                    false -> nil
                end,
                Smap,
                Ctps
            );
            false -> case (al_pairp(al_car(Ms)) andalso al_truthy(xae_impl_def_head_p(al_car(al_car(Ms))))) of
                true -> xae_t12_hy_chk_def(al_car(Ms), Smap, Ctps),
                xae_t12_hy_trait(al_cdr(Ms), Smap, Ctps);
                false -> case al_truthy(xae_t12_req_method_p(al_car(Ms))) of
                    true -> M = al_car(Ms),
                    Locals = xae_t12_fv_add_names(al_car(al_cdr(M)), #{}),
                    Ctx = ("method " ++ string:lowercase(al_str(al_car(M)))),
                    xae_t12_hy_chk_binders(al_car(al_cdr(M)), Locals, Smap, Ctps, Ctx),
                    xae_t12_hy_chk_ret(al_nth(3, M), al_put(Locals, "result", true), Smap, Ctps, Ctx),
                    xae_t12_hy_trait(al_cdr(Ms), Smap, Ctps);
                    false -> xae_t12_hy_trait(al_cdr(Ms), Smap, Ctps)
                end
            end
        end
    end.

%% Applies the contract hygiene checks to every definition, `impl` / trait method, `struct` and `data` declaration
%% of an expanded program, inside `progn` and `__xa_mod_top` wrappers alike; `ctps` are the type parameters of an
%% enclosing trait or parameterized impl.
xae_t12_hy_program(Forms, Smap, Ctps) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                al_truthy(xae_case_proper_p(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "progn") orelse (Hn =:= "module")) of
                        true -> xae_t12_hy_program(al_cdr(F), Smap, Ctps);
                        false -> case (Hn =:= "impl") of
                            true -> xae_t12_hy_program(al_cdr(F), Smap, map_merge(Ctps, xae_t12_ctr_tps(F, Hn)));
                            false -> case (Hn =:= "trait") of
                                true -> xae_t12_hy_trait(al_cdr(al_cdr(F)), Smap, map_merge(Ctps, xae_t12_ctr_tps(F, Hn)));
                                false -> case ((Hn =:= "__xa_mod_top") andalso (xae_proper_list_len_loop(F, 0) >= 3)) of
                                    true -> xae_t12_hy_program([al_nth(2, F)], Smap, Ctps);
                                    false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                        true -> xae_t12_hy_chk_def(F, Smap, Ctps);
                                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                            true -> xae_t12_hy_chk_struct(F, Smap);
                                            false -> case ((Hn =:= "data") andalso al_pairp(al_cdr(F))) of
                                                true -> xae_t12_hy_chk_data(F, Smap);
                                                false -> true
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> true
            end,
            xae_t12_hy_program(al_cdr(Forms), Smap, Ctps)
    end.

%% Rejects a written type annotation the compiler reads as an ill-formed type application of a refinement's 0-arity base
%% (`xa-ref-spec-kind`), with its arity diagnostic: a refinement spec `(Base b pred ...)` whose binder `b` is a type
%% parameter of its scope `tps`, and a spec written anywhere but where the desugaring reads one, so inside a `fn` /
%% `or` / generic-struct argument, a unique container, a `lambda` return's `values` slot or an alias body's `(? T)`,
%% where alien-eval accepted it and dropped the predicate. The element and key types of a `list` / `vec` / `pvec` /
%% `map` in a refinement position are refinement positions themselves (Wave-T18D container-element refinements).
%% `mode` names where the annotation sits (`xae-t12-tp-chk-loop`). A refinement's own predicates are code, not types.
% -spec xae_t12_tp_chk_type(any(), any(), any(), integer()) -> any().
xae_t12_tp_chk_type(Texpr, Smap, Tps, Mode) ->
    xae_t12_tp_chk_loop([al_cons(Texpr, Mode)], Smap, Tps).

%% Worklist half of `xae-t12-tp-chk-type` over `(node . mode)` items. Mode 0 is a nested type position, which holds no
%% refinement; 1 is a parameter, field or typed binder, a refinement through any `(? T)`; 2 is a definition's return,
%% which adds each `(values ...)` slot and the head of a two-element `(T pred)` return (split as `xae-split-ret-refinement-tp`
%% splits it; a two-element type such as `(list T)` stays a type); 3 is a `lambda` return, which adds only that head; 4
%% is an alias body, a refinement only as it stands. A `(fn (P ...) R)` parameter list is a list of types, each a nested
%% type position, never itself a type node: `(i64 str (list i64))` only looks like a refinement, and reading it as one
%% rejected every valid `(fn (i64 str (list i64)) i64)` (`xae-t12-unrefine` reads it the same way). A Wave-T15 record in
%% any of the modes 1 to 4 makes each field type a mode-1 position (`xae-t12-rec-push`), as the compiler's record
%% desugaring reads it; read as nested type positions, every refined record field failed "Type i64 expects 0 type arguments".
xae_t12_tp_chk_loop(Stk, Smap, Tps) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> true;
        false ->
            X = al_car(al_car(Stk)),
            M = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xae_t12_tp_chk_loop(Rem, Smap, Tps);
                false -> case ((M >= 1) andalso (M =< 3) andalso al_truthy(xae_t12_opt_type_p(X))) of
                    true -> xae_t12_tp_chk_loop(al_cons(al_cons(al_car(al_cdr(X)), 1), Rem), Smap, Tps);
                    false -> case ((M >= 1) andalso al_truthy(xae_t15_record_form_p(X))) of
                        true -> xae_t12_tp_chk_loop(xae_t12_rec_push(al_cdr(X), Rem), Smap, Tps);
                        false -> case ((M =:= 2) andalso al_truthy(xae_t12_values_type_p(X))) of
                            true -> xae_t12_tp_chk_loop(xae_t12_qq_push_elems(al_cdr(X), 1, Rem), Smap, Tps);
                            false -> case (((M =:= 2) orelse (M =:= 3)) andalso
                                (xae_proper_list_len_loop(X, 0) =:= 2) andalso
                                al_truthy(xae_case_proper_p(X)) andalso
                                (not al_null(al_cdr(xae_split_ret_refinement_tp(X, Smap, Tps))))) of
                                true -> xae_t12_tp_chk_loop(al_cons(al_cons(al_car(X), 1), Rem), Smap, Tps);
                                false -> case al_truthy(xae_t12_fn_type_p(X)) of
                                    true -> xae_t12_tp_chk_loop(
                                        xae_t12_qq_push_elems(al_car(al_cdr(X)), 0, xae_t12_qq_push_elems(al_cdr(al_cdr(X)), 0, Rem)),
                                        Smap,
                                        Tps
                                    );
                                    false -> case ((M >= 1) andalso al_pairp(xae_t12_ctr_ref_elems(X, Smap))) of
                                        true -> xae_t12_tp_chk_loop(xae_t12_tp_push_elems(xae_t12_ctr_ref_elems(X, Smap), Rem), Smap, Tps);
                                        false -> case ((M =:= 0) andalso al_truthy(xae_t12_refine_p(X, Smap, Tps))) of
                                            true -> xae_t12_raise_tapp(X, Smap);
                                            false -> case al_truthy(xae_t12_binder_tp_p(X, Smap, Tps)) of
                                                true -> xae_t12_raise_tapp(X, Smap);
                                                false -> case (al_truthy(xae_t12_refine_p(X, Smap, Tps)) orelse
                                                    (is_atom(al_car(X)) andalso
                                                        (not al_null(al_car(X))) andalso
                                                        (string:lowercase(al_str(al_car(X))) =:= "quote"))) of
                                                    true -> xae_t12_tp_chk_loop(Rem, Smap, Tps);
                                                    false -> xae_t12_tp_chk_loop(xae_t12_qq_push_elems(X, 0, Rem), Smap, Tps)
                                                end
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

%% True for a `(fn (P ...) R [eff])` / `(function ...)` type with a parameter list.
% -spec xae_t12_fn_type_p(any()) -> boolean().
xae_t12_fn_type_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case is_atom(al_car(X)) of
                true ->
                    case (not al_null(al_car(X))) of
                        true ->
                            case al_pairp(al_cdr(X)) of
                                true ->
                                    case al_pairp(al_car(al_cdr(X))) of
                                        true ->
                                            begin
                                                H = string:lowercase(al_str(al_car(X))),
                                                ((H =:= "fn") orelse (H =:= "function"))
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

%% Pushes the element and key types of a container in a refinement position onto the `(node . mode)` worklist: each a
%% refinement position (mode 1), except an inline record, read through any `(? ...)`, whose refined fields the
%% compiler's element checks do not read, so it stays a nested type position (mode 0) as it was before Wave-T18D.
xae_t12_tp_push_elems(Es, Stk) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> Stk;
        false -> case al_truthy(xae_t15_record_form_p(xae_t12_unwrap_opt(al_car(Es)))) of
            true -> xae_t12_tp_push_elems(al_cdr(Es), al_cons(al_cons(al_car(Es), 0), Stk));
            false -> xae_t12_tp_push_elems(al_cdr(Es), al_cons(al_cons(al_car(Es), 1), Stk))
        end
    end.

%% Pushes the type of every `(:k T)` / `(:k :opt T)` field of a record's items onto the `(node . mode)` worklist as a
%% mode-1 position; an `&open` row and any malformed item push nothing (the record validator reports those).
xae_t12_rec_push(Items, Stk) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Items)) andalso
            al_truthy(xae_case_proper_p(al_car(Items))) andalso
            (xae_proper_list_len_loop(al_car(Items), 0) =:= 2)) of
            true -> xae_t12_rec_push(al_cdr(Items), al_cons(al_cons(al_car(al_cdr(al_car(Items))), 1), Stk));
            false -> case (al_pairp(al_car(Items)) andalso
                al_truthy(xae_case_proper_p(al_car(Items))) andalso
                (xae_proper_list_len_loop(al_car(Items), 0) =:= 3)) of
                true -> xae_t12_rec_push(al_cdr(Items), al_cons(al_cons(al_nth(2, al_car(Items)), 1), Stk));
                false -> xae_t12_rec_push(al_cdr(Items), Stk)
            end
        end
    end.

%% The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point.
% -spec xae_t12_tail(integer(), any()) -> any().
xae_t12_tail(K, X) ->
    case (K =:= 0) of
        true -> X;
        false -> case (is_list(X) andalso X =/= []) of
            true -> xae_t12_tail(al_wrap((K - 1)), al_cdr(X));
            false -> nil
        end
    end.

%% Element `k` of `x`, or nil past its end.
% -spec xae_t12_nth_or(integer(), any()) -> any().
xae_t12_nth_or(K, X) ->
    Tl = xae_t12_tail(K, X),
    case (is_list(Tl) andalso Tl =/= []) of
        true -> al_car(Tl);
        false -> nil
    end.

%% True for a `def` / `def-` / `defun` / `defun-local` head name.
% -spec xae_t12_def_hs_p(string()) -> boolean().
xae_t12_def_hs_p(Hs) ->
    ((Hs =:= "def") orelse (Hs =:= "def-") orelse (Hs =:= "defun") orelse (Hs =:= "defun-local")).

%% True when a definition or `lambda` tail starts with a `-> RetType` annotation.
% -spec xae_t12_arrow_p(any()) -> boolean().
xae_t12_arrow_p(Rest) ->
    ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (not al_null(al_car(Rest))) andalso
        (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
        al_pairp(al_cdr(Rest))).

%% Type parameters a declaration opens for everything inside it, added to `tps`: a generic definition, `trait`, generic
%% `struct` / `defstruct` / `data` or `type` header, and a parameterized `impl`. Only a form in declaration position is
%% a declaration (`xae-t12-sc-decl`). Mirrors `xa-ref-scope-tps`.
% -spec xae_t12_sc_tps(any(), string(), any()) -> any().
xae_t12_sc_tps(X, Hs, Tps) ->
    case ((al_truthy(xae_t12_def_hs_p(Hs)) orelse
            (Hs =:= "trait") orelse
            (Hs =:= "struct") orelse
            (Hs =:= "defstruct") orelse
            (Hs =:= "data") orelse
            (Hs =:= "type")) andalso
        al_pairp(al_cdr(X)) andalso
        al_pairp(al_car(al_cdr(X)))) of
        true -> xae_t12_hdr_tps(al_cdr(al_car(al_cdr(X))), Tps);
        false -> case (Hs =:= "impl") of
            true -> map_merge(Tps, xae_t12_ctr_tps(X, Hs));
            false -> Tps
        end
    end.

%% The walker scope `env` with the names a binder or parameter list introduces added to its value binders.
xae_t12_sc_env_add(Bs, Env) ->
    al_cons(xae_t12_fv_add_names(Bs, al_car(Env)), al_cdr(Env)).

%% The walker scope `env` with the one lowercase name `s` added to its value binders.
% -spec xae_t12_sc_env_put(string(), any()) -> any().
xae_t12_sc_env_put(S, Env) ->
    al_cons(al_put(al_car(Env), S, true), al_cdr(Env)).

%% Pushes every element of a (possibly dotted) form list under one scope; an atom tail holds no form.
xae_t12_sc_push_list(Xs, Env, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_t12_sc_push_list(al_cdr(Xs), Env, al_cons(al_cons(al_car(Xs), Env), Stk));
        false -> Stk
    end.

%% Pushes every element of a (possibly dotted) form list as a form in declaration position, a `#(form env)` item.
xae_t12_sc_push_decls(Xs, Env, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_t12_sc_push_decls(al_cdr(Xs), Env, al_cons(al_vec([al_car(Xs), Env]), Stk));
        false -> Stk
    end.

%% Explicit-stack walk of an expanded program over `(node . (locals . tps))` expression items and `#(form env)` items of
%% forms in declaration position (`xae-t12-sc-decl`), `locals` the value binders and `tps` the generic type parameters
%% in scope: every written type annotation is checked for a refinement binder naming a type parameter of its scope
%% (`xae-t12-tp-chk-type`), and every refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder for the
%% use-site hygiene of the check `xae-t12-check-typed-binder` runs, inside inline refinement predicates too, which are
%% code. Quoted data and vector literals hold no code, and a `quasiquote` only its holes. Mirrors the compiler's
%% `xa-ref-hy-walk`.
xae_t12_sc_walk(Stk, Smap) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> true;
        false -> case al_vecp(al_car(Stk)) of
            true -> xae_t12_sc_walk(
                xae_t12_sc_decl(al_at(al_car(Stk), 0), al_at(al_car(Stk), 1), al_cdr(Stk), Smap),
                Smap
            );
            false -> case (not al_pairp(al_car(al_car(Stk)))) of
                true -> xae_t12_sc_walk(al_cdr(Stk), Smap);
                false -> X = al_car(al_car(Stk)),
                Hs = case (is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
                    true -> string:lowercase(al_str(al_car(X)));
                    false -> ""
                end,
                Env = al_cdr(al_car(Stk)),
                case ((Hs =:= "quote") orelse (Hs =:= "__xa_vec_lit")) of
                    true -> xae_t12_sc_walk(al_cdr(Stk), Smap);
                    false -> case (Hs =:= "quasiquote") of
                        true -> xae_t12_sc_walk(xae_t12_sc_push_list(xae_t12_qq_code(X), Env, al_cdr(Stk)), Smap);
                        false -> xae_t12_sc_chk_node(X, Hs, Env, Smap),
                        xae_t12_sc_walk(xae_t12_sc_push(X, Hs, Env, al_cdr(Stk), Smap), Smap)
                    end
                end
            end
        end
    end.

%% True for a head that declares something in declaration position: a definition, `trait`, `impl`, macro, `struct`,
%% `data` or `type`.
% -spec xae_t12_decl_hs_p(string()) -> boolean().
xae_t12_decl_hs_p(Hs) ->
    case xae_t12_def_hs_p(Hs) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Hs =:= "trait") orelse
                (Hs =:= "impl") orelse
                (Hs =:= "defmacro") orelse
                (Hs =:= "struct") orelse
                (Hs =:= "defstruct") orelse
                (Hs =:= "data") orelse
                (Hs =:= "type"))
    end.

%% Checks and pushes one form in declaration position: a top-level form, an element of a `progn` / `module` or the form
%% of a `__xa_mod_top` wrapper there, or a member of an `impl` / `trait` body there. Only there does a definition,
%% `struct`, `data`, `type`, `trait` or `impl` head declare anything, opening its header's type parameters
%% (`xae-t12-sc-tps`); in an expression it calls a local of that name, whose arguments are code: `(type (+ 0 p) ...)`
%% read `p` as a type parameter and falsely rejected a spec binder `p`, and `(type (let (((a Even) y)) a))` dropped the
%% `let` from every check. Mirrors the compiler's `xa-ref-hy-push-decl`.
xae_t12_sc_decl(F, Env, Stk, Smap) ->
    Hs = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
        true -> string:lowercase(al_str(al_car(F)));
        false -> ""
    end,
    case ((Hs =:= "progn") orelse (Hs =:= "module")) of
        true -> xae_t12_sc_push_decls(al_cdr(F), Env, Stk);
        false -> case ((Hs =:= "__xa_mod_top") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
            true -> al_cons(al_vec([al_nth(2, F), Env]), Stk);
            false -> case (not al_truthy(xae_t12_decl_hs_p(Hs))) of
                true -> al_cons(al_cons(F, Env), Stk);
                false -> Denv = al_cons(al_car(Env), xae_t12_sc_tps(F, Hs, al_cdr(Env))),
                xae_t12_sc_chk_decl(F, Hs, Denv, Smap),
                xae_t12_sc_push_decl(F, Hs, Denv, Stk, Smap)
            end
        end
    end.

%% The declaration-scope checks one declaration owes: the types of a definition's parameters and return, of the fields
%% of a `struct` or of every `data` variant, of an alias body and of a `trait`'s required-method signatures
%% (`xae-t12-tp-chk-type`).
% -spec xae_t12_sc_chk_decl(any(), string(), any(), any()) -> any().
xae_t12_sc_chk_decl(F, Hs, Env, Smap) ->
    Tps = al_cdr(Env),
    case al_truthy(xae_t12_def_hs_p(Hs)) of
        true -> xae_t12_sc_chk_sig(xae_t12_nth_or(2, F), xae_t12_tail(3, F), Smap, Tps, 2);
        false -> case ((Hs =:= "struct") orelse (Hs =:= "defstruct")) of
            true -> xae_t12_sc_chk_fields(xae_defstruct_raw_fields(xae_t12_tail(2, F), Tps, Smap), Smap, Tps);
            false -> case (Hs =:= "data") of
                true -> xae_t12_sc_chk_variants(xae_t12_tail(2, F), Smap, Tps);
                false -> case ((Hs =:= "type") andalso (xae_proper_list_len_loop(F, 0) =:= 3)) of
                    true -> xae_t12_tp_chk_type(al_nth(2, F), Smap, Tps, 4);
                    false -> case (Hs =:= "trait") of
                        true -> xae_t12_sc_chk_trait(xae_t12_tail(2, F), Smap, Tps);
                        false -> true
                    end
                end
            end
        end
    end.

%% Pushes the code of one declaration under the scopes its checks see: a definition's parts (`xae-t12-sc-push-def`), an
%% `impl`'s members as declarations in turn, a `trait`'s members (`xae-t12-sc-push-trait`), a macro body under its
%% parameters, the field specs of a `struct` or of every `data` variant under the field names and `result`, the
%% predicates of a refined alias `(type Name (Base b pred ...))` under its binder, and those of each field spec of a
%% record alias `(type Name (record ...))`, generic or not, under the spec's binder and the alias's type parameters
%% (`xae-t12-sc-push-raw-leaves`): every use expands them, so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0)))
%% p)) t)))))` ran here while the compiler rejected `(R (list i64))`. A generic refined alias's predicates are read by
%% neither tool, and so not walked. Mirrors the compiler's `xa-ref-chk-rec-decls`.
% -spec xae_t12_sc_push_decl(any(), string(), any(), any(), any()) -> any().
xae_t12_sc_push_decl(F, Hs, Env, Stk, Smap) ->
    case al_truthy(xae_t12_def_hs_p(Hs)) of
        true -> xae_t12_sc_push_def(xae_t12_nth_or(2, F), xae_t12_tail(3, F), Env, Stk, Smap);
        false -> case (Hs =:= "impl") of
            true -> xae_t12_sc_push_decls(al_cdr(F), Env, Stk);
            false -> case (Hs =:= "trait") of
                true -> xae_t12_sc_push_trait(xae_t12_tail(2, F), Env, Stk, Smap);
                false -> case (Hs =:= "defmacro") of
                    true -> xae_t12_sc_push_list(al_cdr(F), xae_t12_sc_env_add(xae_t12_nth_or(2, F), Env), Stk);
                    false -> case ((Hs =:= "struct") orelse (Hs =:= "defstruct")) of
                        true -> xae_t12_sc_push_fields(
                            xae_defstruct_raw_fields(xae_t12_tail(2, F), al_cdr(Env), Smap),
                            Env,
                            Stk,
                            Smap
                        );
                        false -> case (Hs =:= "data") of
                            true -> xae_t12_sc_push_vars(xae_t12_tail(2, F), Env, Stk, Smap);
                            false -> case (not (xae_proper_list_len_loop(F, 0) =:= 3)) of
                                true -> Stk;
                                false -> case al_truthy(xae_t15_record_form_p(al_nth(2, F))) of
                                    true -> xae_t12_sc_push_raw_leaves(xae_t12_rec_leaves([al_nth(2, F)], nil), Env, Stk, Smap);
                                    false -> case (is_atom(al_car(al_cdr(F))) andalso
                                        (not al_null(al_car(al_cdr(F)))) andalso
                                        al_truthy(xae_t12_refine_p(al_nth(2, F), Smap, al_cdr(Env)))) of
                                        true -> xae_t12_sc_push_spec(al_nth(2, F), Env, Stk, Smap);
                                        false -> Stk
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Pushes the predicates of each refinement spec among a record's field types `ts` under `env` plus the spec's binder;
%% a field naming a record alias is left to that alias's own declaration walk.
xae_t12_sc_push_raw_leaves(Ts, Env, Stk, Smap) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> Stk;
        false -> case al_truthy(xae_t12_refine_p(al_car(Ts), Smap, al_cdr(Env))) of
            true -> xae_t12_sc_push_raw_leaves(
                al_cdr(Ts),
                Env,
                xae_t12_sc_push_list(
                    al_cdr(al_cdr(al_car(Ts))),
                    xae_t12_sc_env_put(string:lowercase(al_str(al_car(al_cdr(al_car(Ts))))), Env),
                    Stk
                ),
                Smap
            );
            false -> xae_t12_sc_push_raw_leaves(al_cdr(Ts), Env, Stk, Smap)
        end
    end.

%% Pushes the sub-forms of one expression node with the scope each sees, as the compiler's `xa-ref-hy-push` does: `let`
%% initializers outside and bodies inside the binders, `let*` initializers under the binders before them, each typed
%% binder's inline spec under the binders its check sees (`xae-t12-sc-push-bnd-specs`), `lambda` parts under its
%% parameters (`xae-t12-sc-push-lam`), `bind` / `mv-let` bodies and variable specs under their variables, `match` /
%% `recv-match` bodies under their binders, `case` bodies (never their keys), and every other sub-form under the node's
%% own scope. A definition, `struct`, `data`, `type` or `trait` head here is a call, whose arguments are code.
% -spec xae_t12_sc_push(any(), string(), any(), any(), any()) -> any().
xae_t12_sc_push(X, Hs, Env, Stk, Smap) ->
    case ((Hs =:= "let") orelse (Hs =:= "par-let")) of
        true -> xae_t12_sc_push_bnd_specs(
            xae_t12_nth_or(1, X),
            Env,
            nil,
            xae_t12_sc_push_inits(
                xae_t12_nth_or(1, X),
                Env,
                xae_t12_sc_push_list(xae_t12_tail(2, X), xae_t12_sc_env_add(xae_t12_nth_or(1, X), Env), Stk)
            ),
            Smap
        );
        false -> case (Hs =:= "let*") of
            true -> xae_t12_sc_push_bnd_specs(
                xae_t12_nth_or(1, X),
                Env,
                true,
                xae_t12_sc_push_seq(xae_t12_nth_or(1, X), Env, xae_t12_tail(2, X), Stk),
                Smap
            );
            false -> case ((Hs =:= "if-some") orelse (Hs =:= "when-some")) of
                true -> Bs0 = xae_t12_nth_or(1, X),
                Sbs = case ((is_list(Bs0) andalso Bs0 =/= []) andalso is_atom(al_car(Bs0))) of
                    true -> [Bs0];
                    false -> Bs0
                end,
                Rest = xae_t12_tail(2, X),
                ThenEs = case (Hs =:= "if-some") of
                    true ->
                        case (is_list(Rest) andalso Rest =/= []) of
                            true -> [al_car(Rest)];
                            false -> nil
                        end;
                    false -> Rest
                end,
                ElseEs = case ((Hs =:= "if-some") andalso (is_list(Rest) andalso Rest =/= [])) of
                    true -> al_cdr(Rest);
                    false -> nil
                end,
                xae_t12_sc_push_bnd_specs(
                    Sbs,
                    Env,
                    true,
                    xae_t12_sc_push_seq(Sbs, Env, ThenEs, xae_t12_sc_push_list(ElseEs, Env, Stk)),
                    Smap
                );
                false -> case (Hs =:= "lambda") of
                    true -> xae_t12_sc_push_lam(xae_t12_nth_or(1, X), xae_t12_tail(2, X), Env, Stk, Smap);
                    false -> case ((Hs =:= "bind") orelse (Hs =:= "mv-let")) of
                        true -> Benv = xae_t12_sc_env_add(xae_t12_nth_or(1, X), Env),
                        xae_t12_sc_push_var_specs(
                            xae_t12_nth_or(1, X),
                            Benv,
                            al_cons(al_cons(xae_t12_nth_or(2, X), Env), xae_t12_sc_push_list(xae_t12_tail(3, X), Benv, Stk)),
                            Smap
                        );
                        false -> case ((Hs =:= "if-match") orelse (Hs =:= "when-match")) of
                            true -> Pat = xae_t12_nth_or(1, X),
                            Scrut = xae_t12_nth_or(2, X),
                            Rest_1 = xae_t12_tail(3, X),
                            Penv = al_cons(xae_t12_clause_binds(Pat, Smap, al_car(Env)), al_cdr(Env)),
                            ThenEs_1 = case (Hs =:= "if-match") of
                                true ->
                                    case (is_list(Rest_1) andalso Rest_1 =/= []) of
                                        true -> [al_car(Rest_1)];
                                        false -> nil
                                    end;
                                false -> Rest_1
                            end,
                            ElseEs_1 = case ((Hs =:= "if-match") andalso (is_list(Rest_1) andalso Rest_1 =/= [])) of
                                true -> al_cdr(Rest_1);
                                false -> nil
                            end,
                            xae_t12e_sc_push_pat_code(
                                Pat,
                                Env,
                                Smap,
                                al_cons(al_cons(Scrut, Env), xae_t12_sc_push_list(ThenEs_1, Penv, xae_t12_sc_push_list(ElseEs_1, Env, Stk)))
                            );
                            false -> case (Hs =:= "match") of
                                true -> al_cons(al_cons(xae_t12_nth_or(1, X), Env), xae_t12_sc_push_cls(xae_t12_tail(2, X), Env, Stk, Smap));
                                false -> case (Hs =:= "recv-match") of
                                    true -> xae_t12_sc_push_cls(al_cdr(X), Env, Stk, Smap);
                                    false -> case (Hs =:= "case") of
                                        true -> al_cons(al_cons(xae_t12_nth_or(1, X), Env), xae_t12_sc_push_inits(xae_t12_tail(2, X), Env, Stk));
                                        false -> xae_t12_sc_push_list(X, Env, Stk)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Pushes the initializers of a `let` / `par-let` binding list under the outer scope.
xae_t12_sc_push_inits(Bs, Env, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false -> case al_pairp(al_car(Bs)) of
            true -> xae_t12_sc_push_inits(al_cdr(Bs), Env, xae_t12_sc_push_list(al_cdr(al_car(Bs)), Env, Stk));
            false -> xae_t12_sc_push_inits(al_cdr(Bs), Env, Stk)
        end
    end.

%% Pushes each `let*` initializer under the binders before it, then the body under all of them.
xae_t12_sc_push_seq(Bs, Env, Body, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> xae_t12_sc_push_list(Body, Env, Stk);
        false ->
            xae_t12_sc_push_seq(
                al_cdr(Bs),
                xae_t12_sc_env_add([al_car(Bs)], Env),
                Body,
                case al_pairp(al_car(Bs)) of
                    true -> xae_t12_sc_push_list(al_cdr(al_car(Bs)), Env, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
%% binding list under the scope its check sees: the outer scope and the binder itself, plus every earlier binder of a
%% `let*`. Left out, a `(let (((w Even) q)) w)` nested in such a spec escaped the hygiene and type-parameter checks.
% -spec xae_t12_sc_push_bnd_specs(any(), any(), boolean(), any(), any()) -> any().
xae_t12_sc_push_bnd_specs(Bs, Env, Seq, Stk, Smap) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            Benv = xae_t12_sc_env_add([al_car(Bs)], Env),
            xae_t12_sc_push_bnd_specs(
                al_cdr(Bs),
                case al_truthy(Seq) of
                    true -> Benv;
                    false -> Env
                end,
                Seq,
                case al_truthy(xae_t12_typed_bnd_p(al_car(Bs))) of
                    true -> xae_t12_sc_push_spec(al_car(al_cdr(al_car(al_car(Bs)))), Benv, Stk, Smap);
                    false -> Stk
                end,
                Smap
            )
    end.

%% Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
%% every variable.
xae_t12_sc_push_var_specs(Vs, Env, Stk, Smap) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Stk;
        false -> case al_truthy(xae_t12_typed_var_p(al_car(Vs))) of
            true -> xae_t12_sc_push_var_specs(
                al_cdr(Vs),
                Env,
                xae_t12_sc_push_spec(al_car(al_cdr(al_car(Vs))), Env, Stk, Smap),
                Smap
            );
            false -> xae_t12_sc_push_var_specs(al_cdr(Vs), Env, Stk, Smap)
        end
    end.

%% Pushes a definition's code under the scopes its contracts see: its parameters' inline refinements and its body
%% (each leading `ensures` clause under `result` too) under its parameters, and its `->` return refinement under those
%% plus `result` (`xae-t12-sc-push-ret`). `rest` is everything after the parameter list; a capability clause between the
%% return and the body is skipped as `xa-split-defun-sig` skips it, or the `ensures` behind `!io` lost `result`.
xae_t12_sc_push_def(Ps, Rest, Env, Stk, Smap) ->
    Penv = xae_t12_sc_env_add(Ps, Env),
    S1 = xae_t12_sc_push_specs(Ps, Penv, Stk, Smap),
    S2 = case al_truthy(xae_t12_arrow_p(Rest)) of
        true -> xae_t12_sc_push_ret(al_car(al_cdr(Rest)), Penv, nil, S1, Smap);
        false -> S1
    end,
    xae_t12_sc_push_body(
        xae_t12_skip_cap(
            case al_truthy(xae_t12_arrow_p(Rest)) of
                true -> al_cdr(al_cdr(Rest));
                false -> Rest
            end,
            true
        ),
        Penv,
        S2
    ).

%% Pushes a `lambda`'s code under the scopes the compiler's lowering gives it (`xa-ref-hy-push-lam`): its parameters'
%% inline refinements and its body under its parameters, its return refinement under those plus the guard's `__xa_lrr`.
%% A lambda carries no contract clauses, so a leading `(ensures ...)` in its body is a call, under no `result`.
xae_t12_sc_push_lam(Ps, Rest, Env, Stk, Smap) ->
    Penv = xae_t12_sc_env_add(Ps, Env),
    S1 = xae_t12_sc_push_specs(Ps, Penv, Stk, Smap),
    S2 = case al_truthy(xae_t12_arrow_p(Rest)) of
        true -> xae_t12_sc_push_ret(al_car(al_cdr(Rest)), xae_t12_sc_env_put("__xa_lrr", Penv), true, S1, Smap);
        false -> S1
    end,
    xae_t12_sc_push_list(
        xae_t12_skip_cap(
            case al_truthy(xae_t12_arrow_p(Rest)) of
                true -> al_cdr(al_cdr(Rest));
                false -> Rest
            end,
            true
        ),
        Penv,
        S2
    ).

%% A definition, `lambda` or required-method tail after its `->` return with a leading capability clause (`!io`,
%% `(!io !fs)`) dropped. A definition or `lambda` (`more`) has one only when another form follows it, as
%% `xa-defun-split-cap` reads it; a required method has no body, so its clause may end the tail (`xa-ref-sig-parts`).
% -spec xae_t12_skip_cap(any(), boolean()) -> any().
xae_t12_skip_cap(Xs, More) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_truthy(xae_trait_cap_form_p(al_car(Xs))) andalso
        ((not al_truthy(More)) orelse al_pairp(al_cdr(Xs)))) of
        true -> al_cdr(Xs);
        false -> Xs
    end.

%% Pushes the code of a `->` return annotation as the compiler reads it after desugaring (`xa-ref-hy-push-ret`): each
%% slot spec of a definition's `(values ...)` return, an inline spec read through any `(? ...)` and an inline record's,
%% record alias's, container's or container alias's specs (`xae-t12-sc-push-spec`) under `env` plus `result` for a
%% definition, whose `ensures` binds it, or `env` alone for a `lambda`; and both halves of a two-element `(T pred)`
%% return, `pred` under `env` plus `result` and the spec of `T` under the scope its half of the check sees, which
%% `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin (left out, a nested refined `let` there escaped the hygiene and
%% type-parameter checks). A one-field `(record (:k T))` is no `(T pred)`, and neither is a `(vec E)`: a `(map K V)`,
%% `(? (vec E))` or `(vec E N)` return was never walked, so a refined `let` in its element spec called a parameter
%% `even-p` here.
% -spec xae_t12_sc_push_ret(any(), any(), boolean(), any(), any()) -> any().
xae_t12_sc_push_ret(Rawret, Env, Lam, Stk, Smap) ->
    U = xae_t12_unwrap_opt(Rawret),
    Renv = case al_truthy(Lam) of
        true -> Env;
        false -> xae_t12_sc_env_put("result", Env)
    end,
    case ((not al_truthy(Lam)) andalso al_truthy(xae_t12_values_type_p(Rawret))) of
        true -> xae_t12_sc_push_slots(al_cdr(Rawret), Renv, Stk, Smap);
        false -> case (al_truthy(xae_t12_refine_p(U, Smap, al_cdr(Env))) orelse
            al_truthy(xae_t15_record_form_p(U)) orelse
            (not (xae_t12_recal_name(U, Smap, al_cdr(Env)) =:= "")) orelse
            (not (xae_t12_ctral_name(U, Smap, al_cdr(Env)) =:= "")) orelse
            al_pairp(xae_t12_ctr_elems(U, Smap))) of
            true -> xae_t12_sc_push_spec(U, Renv, Stk, Smap);
            false -> case ((not al_truthy(xae_t12_opt_type_p(Rawret))) andalso
                (is_list(Rawret) andalso Rawret =/= []) andalso
                (xae_proper_list_len_loop(Rawret, 0) =:= 2)) of
                true -> al_cons(al_cons(al_car(al_cdr(Rawret)), xae_t12_sc_env_put("result", Env)), xae_t12_sc_push_spec(al_car(Rawret), Renv, Stk, Smap));
                false -> Stk
            end
        end
    end.

%% Pushes the spec predicates of every slot of a `(values T0 T1 ...)` return under `env`.
xae_t12_sc_push_slots(Slots, Env, Stk, Smap) ->
    case (not (is_list(Slots) andalso Slots =/= [])) of
        true -> Stk;
        false -> xae_t12_sc_push_slots(al_cdr(Slots), Env, xae_t12_sc_push_spec(al_car(Slots), Env, Stk, Smap), Smap)
    end.

%% Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper,
%% under `env` plus its binder, and those of every field spec of an inline record (`xae-t12-rec-leaves`), of the record
%% a record alias or the container a container alias names (`xae-t12-sc-push-recal`) or of every element and key spec
%% of a container (`xae-t12-ctr-elems`) under `env`; any other annotation holds no code. Mirrors
%% `xa-ref-hy-push-spec`: stopping at a record let a nested `(let (((a Even) p)) ...)` in a `(record (:port (i64 p ...)))`
%% field call a local `even-p`, or name a type parameter, and stopping at a container alias did the same for its
%% element specs.
xae_t12_sc_push_spec(Texpr, Env, Stk, Smap) ->
    U = xae_t12_unwrap_opt(Texpr),
    case al_truthy(xae_t12_refine_p(U, Smap, al_cdr(Env))) of
        true -> xae_t12_sc_push_list(
            al_cdr(al_cdr(U)),
            xae_t12_sc_env_put(string:lowercase(al_str(al_car(al_cdr(U)))), Env),
            Stk
        );
        false -> case al_truthy(xae_t15_record_form_p(U)) of
            true -> xae_t12_sc_push_leaves(xae_t12_rec_leaves([U], nil), Env, Stk, Smap);
            false -> case ((not (xae_t12_recal_name(U, Smap, al_cdr(Env)) =:= "")) orelse
                (not (xae_t12_ctral_name(U, Smap, al_cdr(Env)) =:= ""))) of
                true -> xae_t12_sc_push_recal([U], #{}, Env, Stk, Smap, 0);
                false -> case al_pairp(xae_t12_ctr_elems(U, Smap)) of
                    true -> xae_t12_sc_push_leaves(xae_t12_ctr_elems(U, Smap), Env, Stk, Smap);
                    false -> Stk
                end
            end
        end
    end.

%% Pushes the spec code of the record a record alias names or the container a container alias names, as written
%% (`xae-t12-recal-rhs`, `xae-t12-ctral-rhs`): a binder typed with the alias has those specs checked at its own site, so a
%% refined `let`, `bind` or `lambda` nested in them takes the hygiene and type-parameter checks there; `(let (((a Even)
%% p)) ...)` in such a spec called a parameter `even-p` of the definition whose binder the alias typed. Nested inline
%% records and container key and element types are read in turn (`xae-t12-type-kids`), so a spec inside `(:v (vec (i64 p
%% ...)))` is walked too, and a record or container alias found there is expanded, each once (at most 512 steps).
%% Mirrors the compiler's `xa-ref-hy-push-recal`.
% -spec xae_t12_sc_push_recal(any(), any(), any(), any(), any(), integer()) -> any().
xae_t12_sc_push_recal(Todo, Seen, Env, Stk, Smap, N) ->
    case ((not (is_list(Todo) andalso Todo =/= [])) orelse (N > 512)) of
        true -> Stk;
        false ->
            U = xae_t12_unwrap_opt(al_car(Todo)),
            Nm = xae_t12_recal_name(U, Smap, al_cdr(Env)),
            Cn = case (Nm =:= "") of
                true -> xae_t12_ctral_name(U, Smap, al_cdr(Env));
                false -> ""
            end,
            Al = case (Nm =:= "") of
                true -> Cn;
                false -> Nm
            end,
            case ((not (Nm =:= "")) andalso (not maps:is_key(Nm, Seen))) of
                true -> xae_t12_sc_push_recal(
                    (xae_t12_rec_leaves([xae_t12_recal_rhs(Nm, Smap, 0)], nil) ++ al_cdr(Todo)),
                    al_put(Seen, Nm, true),
                    Env,
                    Stk,
                    Smap,
                    al_wrap((N + 1))
                );
                false -> case ((not (Cn =:= "")) andalso (not maps:is_key(Cn, Seen))) of
                    true -> xae_t12_sc_push_recal(
                        al_cons(xae_t12_ctral_rhs(Cn, Smap, 0), al_cdr(Todo)),
                        al_put(Seen, Cn, true),
                        Env,
                        Stk,
                        Smap,
                        al_wrap((N + 1))
                    );
                    false -> case (not (Al =:= "")) of
                        true -> xae_t12_sc_push_recal(al_cdr(Todo), Seen, Env, Stk, Smap, al_wrap((N + 1)));
                        false -> case al_truthy(xae_t12_refine_p(U, Smap, al_cdr(Env))) of
                            true -> xae_t12_sc_push_recal(
                                al_cdr(Todo),
                                Seen,
                                Env,
                                xae_t12_sc_push_list(
                                    al_cdr(al_cdr(U)),
                                    xae_t12_sc_env_put(string:lowercase(al_str(al_car(al_cdr(U)))), Env),
                                    Stk
                                ),
                                Smap,
                                al_wrap((N + 1))
                            );
                            false -> xae_t12_sc_push_recal(
                                (xae_t12_type_kids(U, Smap) ++ al_cdr(Todo)),
                                Seen,
                                Env,
                                Stk,
                                Smap,
                                al_wrap((N + 1))
                            )
                        end
                    end
                end
            end
    end.

%% `xae-t12-sc-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record.
xae_t12_sc_push_leaves(Ts, Env, Stk, Smap) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> Stk;
        false -> xae_t12_sc_push_leaves(al_cdr(Ts), Env, xae_t12_sc_push_spec(al_car(Ts), Env, Stk, Smap), Smap)
    end.

%% Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec predicates
%% and each `(x T pred)` predicate slot. Mirrors `xa-ref-hy-push-specs`.
xae_t12_sc_push_specs(Ps, Env, Stk, Smap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
            true -> xae_t12_sc_push_specs(
                al_cdr(Ps),
                Env,
                xae_t12_sc_push_list(
                    al_cdr(al_cdr(al_car(Ps))),
                    Env,
                    xae_t12_sc_push_spec(al_car(al_cdr(al_car(Ps))), Env, Stk, Smap)
                ),
                Smap
            );
            false -> xae_t12_sc_push_specs(al_cdr(Ps), Env, Stk, Smap)
        end
    end.

%% Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field name
%% and `result`, on top of `env`.
xae_t12_sc_push_fields(Fs, Env, Stk, Smap) ->
    xae_t12_sc_push_specs(Fs, xae_t12_sc_env_put("result", xae_t12_sc_env_add(Fs, Env)), Stk, Smap).

%% Pushes the field specs of every `data` variant, each under its own field names (`xae-t12-sc-push-fields`).
xae_t12_sc_push_vars(Vs, Env, Stk, Smap) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Stk;
        false -> case al_pairp(al_car(Vs)) of
            true -> xae_t12_sc_push_vars(
                al_cdr(Vs),
                Env,
                xae_t12_sc_push_fields(
                    xae_rewrite_fields_type_promote(al_cdr(al_car(Vs)), Smap, al_cdr(Env), nil),
                    Env,
                    Stk,
                    Smap
                ),
                Smap
            );
            false -> xae_t12_sc_push_vars(al_cdr(Vs), Env, Stk, Smap)
        end
    end.

%% Pushes a body: each leading `requires` / `ensures` / `decreases` clause (never the last form) under `env`, an
%% `ensures` one under `env` plus `result`, then the remaining forms under `env`.
xae_t12_sc_push_body(Body, Env, Stk) ->
    case ((is_list(Body) andalso Body =/= []) andalso
        al_pairp(al_cdr(Body)) andalso
        al_pairp(al_car(Body)) andalso
        is_atom(al_car(al_car(Body))) andalso
        (not al_null(al_car(al_car(Body)))) andalso
        al_truthy(begin
            H = string:lowercase(al_str(al_car(al_car(Body)))),
            ((H =:= "requires") orelse (H =:= "ensures") orelse (H =:= "decreases"))
        end)) of
        true ->
            xae_t12_sc_push_body(
                al_cdr(Body),
                Env,
                xae_t12_sc_push_list(
                    al_cdr(al_car(Body)),
                    case (string:lowercase(al_str(al_car(al_car(Body)))) =:= "ensures") of
                        true -> al_cons(al_put(al_car(Env), "result", true), al_cdr(Env));
                        false -> Env
                    end,
                    Stk
                )
            );
        false -> xae_t12_sc_push_list(Body, Env, Stk)
    end.

%% Pushes `match` / `recv-match` clauses: a guard and body under the variables the pattern binds, an `(:after ms)`
%% timeout clause under the outer scope. The pattern itself is data.
xae_t12_sc_push_cls(Cls, Env, Stk, Smap) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false -> case (not al_pairp(al_car(Cls))) of
            true -> xae_t12_sc_push_cls(al_cdr(Cls), Env, Stk, Smap);
            false -> case al_truthy(xae_t12_recv_after_p(al_car(al_car(Cls)))) of
                true -> xae_t12_sc_push_cls(al_cdr(Cls), Env, xae_t12_sc_push_list(al_car(Cls), Env, Stk), Smap);
                false -> xae_t12_sc_push_cls(
                    al_cdr(Cls),
                    Env,
                    xae_t12e_sc_push_pat_code(
                        al_car(al_car(Cls)),
                        Env,
                        Smap,
                        xae_t12_sc_push_list(
                            al_cdr(al_car(Cls)),
                            al_cons(xae_t12_clause_binds(al_car(al_car(Cls)), Smap, al_car(Env)), al_cdr(Env)),
                            Stk
                        )
                    ),
                    Smap
                )
            end
        end
    end.

%% Pushes a trait's members: a default `(def m ...)` as a declaration of its own and a required method's code
%% (`xae-t12-sc-push-sig`), skipping a `:super <spec>` clause.
xae_t12_sc_push_trait(Ms, Env, Stk, Smap) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Stk;
        false -> case (is_atom(al_car(Ms)) andalso
            (not al_null(al_car(Ms))) andalso
            (string:lowercase(al_str(al_car(Ms))) =:= ":super")) of
            true -> xae_t12_sc_push_trait(xae_t12_tail(2, Ms), Env, Stk, Smap);
            false -> case al_truthy(xae_t12_req_method_p(al_car(Ms))) of
                true -> xae_t12_sc_push_trait(al_cdr(Ms), Env, xae_t12_sc_push_sig(al_car(Ms), Env, Stk, Smap), Smap);
                false -> xae_t12_sc_push_trait(al_cdr(Ms), Env, al_cons(al_vec([al_car(Ms), Env]), Stk), Smap)
            end
        end
    end.

%% Pushes a required trait method's code under the scopes of the impls it is carried onto: its parameters' inline
%% refinements and its contract clauses under its parameters (`ensures` under `result` too), and its return refinement
%% under those plus `result`. Mirrors the compiler's `xa-ref-hy-push-sig`, which skips a capability clause before the
%% contracts (`xa-ref-sig-parts`): read as a body form, `!io` ended the clause walk and left `result` out of `ensures`.
xae_t12_sc_push_sig(M, Env, Stk, Smap) ->
    Penv = xae_t12_sc_env_add(al_car(al_cdr(M)), Env),
    S1 = xae_t12_sc_push_specs(al_car(al_cdr(M)), Penv, Stk, Smap),
    S2 = xae_t12_sc_push_ret(al_nth(3, M), Penv, nil, S1, Smap),
    xae_t12_sc_push_body((xae_t12_skip_cap(xae_t12_tail(4, M), nil) ++ [true]), Penv, S2).

%% The declaration-scope checks one walked expression node owes: the parameter and return types of a `lambda` and the
%% type and hygiene of every refined typed binder (`xae-t12-tp-chk-type`, `xae-t12-sc-chk-bnd`).
% -spec xae_t12_sc_chk_node(any(), string(), any(), any()) -> any().
xae_t12_sc_chk_node(X, Hs, Env, Smap) ->
    Tps = al_cdr(Env),
    case (Hs =:= "lambda") of
        true -> Ps = xae_t12_nth_or(1, X),
        Rest = xae_t12_tail(2, X),
        Locals = xae_t12_fv_add_names(Ps, al_car(Env)),
        xae_t12_sc_chk_sig(Ps, Rest, Smap, Tps, 3),
        xae_t12_hy_chk_binders(Ps, Locals, Smap, Tps, "lambda"),
        case al_truthy(xae_t12_arrow_p(Rest)) of
            true -> xae_t12_hy_chk_ret(al_car(al_cdr(Rest)), al_put(Locals, "__xa_lrr", true), Smap, Tps, "lambda");
            false -> true
        end;
        false -> case ((Hs =:= "let") orelse (Hs =:= "par-let")) of
            true -> xae_t12_sc_chk_let(xae_t12_nth_or(1, X), Hs, al_car(Env), Smap, Tps);
            false -> case (Hs =:= "let*") of
                true -> xae_t12_sc_chk_seq(xae_t12_nth_or(1, X), al_car(Env), Smap, Tps);
                false -> case ((Hs =:= "if-some") orelse (Hs =:= "when-some")) of
                    true -> Bs = xae_t12_nth_or(1, X),
                    case ((is_list(Bs) andalso Bs =/= []) andalso al_pairp(al_car(Bs))) of
                        true -> xae_t12_sc_chk_seq(Bs, al_car(Env), Smap, Tps);
                        false -> true
                    end;
                    false -> case ((Hs =:= "bind") orelse (Hs =:= "mv-let")) of
                        true -> xae_t12_sc_chk_vars(
                            xae_t12_nth_or(1, X),
                            Hs,
                            xae_t12_fv_add_names(xae_t12_nth_or(1, X), al_car(Env)),
                            Smap,
                            Tps
                        );
                        false -> true
                    end
                end
            end
        end
    end.

%% Checks the parameter types and the `->` return type of one `lambda` (`rmode` 3) or definition (`rmode` 2) signature.
% -spec xae_t12_sc_chk_sig(any(), any(), any(), any(), integer()) -> any().
xae_t12_sc_chk_sig(Ps, Rest, Smap, Tps, Rmode) ->
    xae_t12_sc_chk_fields(Ps, Smap, Tps),
    case al_truthy(xae_t12_arrow_p(Rest)) of
        true -> xae_t12_tp_chk_type(al_car(al_cdr(Rest)), Smap, Tps, Rmode);
        false -> true
    end.

%% Checks the type of every `(name T ...)` parameter or field spec of a list.
xae_t12_sc_chk_fields(Fs, Smap, Tps) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Fs)) andalso al_pairp(al_cdr(al_car(Fs)))) of
            true -> xae_t12_tp_chk_type(al_car(al_cdr(al_car(Fs))), Smap, Tps, 1),
            xae_t12_sc_chk_fields(al_cdr(Fs), Smap, Tps);
            false -> xae_t12_sc_chk_fields(al_cdr(Fs), Smap, Tps)
        end
    end.

%% Checks the field types of every variant of a `data` declaration.
xae_t12_sc_chk_variants(Vs, Smap, Tps) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> true;
        false -> case al_pairp(al_car(Vs)) of
            true -> xae_t12_sc_chk_fields(
                xae_rewrite_fields_type_promote(al_cdr(al_car(Vs)), Smap, Tps, nil),
                Smap,
                Tps
            ),
            xae_t12_sc_chk_variants(al_cdr(Vs), Smap, Tps);
            false -> xae_t12_sc_chk_variants(al_cdr(Vs), Smap, Tps)
        end
    end.

%% Checks the parameter and return types of every required method of a trait body.
xae_t12_sc_chk_trait(Ms, Smap, Tps) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t12_req_method_p(al_car(Ms))) of
            true -> xae_t12_sc_chk_fields(al_car(al_cdr(al_car(Ms))), Smap, Tps),
            xae_t12_tp_chk_type(al_nth(3, al_car(Ms)), Smap, Tps, 2),
            xae_t12_sc_chk_trait(al_cdr(Ms), Smap, Tps);
            false -> xae_t12_sc_chk_trait(al_cdr(Ms), Smap, Tps)
        end
    end.

%% True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list.
% -spec xae_t12_typed_var_p(any()) -> boolean().
xae_t12_typed_var_p(V) ->
    ((is_list(V) andalso V =/= []) andalso
        is_atom(al_car(V)) andalso
        (not al_null(al_car(V))) andalso
        al_pairp(al_cdr(V)) andalso
        al_null(al_cdr(al_cdr(V)))).

%% Checks one typed binder `(name T)` of form `hs`: its type's scope, and its alias-contributed predicates against
%% `locals`, the binders in scope where its contract check runs.
% -spec xae_t12_sc_chk_bnd(any(), string(), any(), any(), any()) -> any().
xae_t12_sc_chk_bnd(V, Hs, Locals, Smap, Tps) ->
    xae_t12_tp_chk_type(al_car(al_cdr(V)), Smap, Tps, 1),
    xae_t12_hy_chk(
        xae_t12_alias_part(al_car(al_cdr(V)), Smap, Tps, al_car(V), nil),
        Locals,
        Smap,
        (Hs ++ " binder " ++ string:lowercase(al_str(al_car(V))))
    ).

%% Checks a parallel `let` / `par-let`: each typed binding under the outer scope `locals` and the binder itself, the
%% scope its check sees, never a sibling's.
% -spec xae_t12_sc_chk_let(any(), string(), any(), any(), any()) -> any().
xae_t12_sc_chk_let(Bs, Hs, Locals, Smap, Tps) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Bs)) andalso al_truthy(xae_t12_typed_var_p(al_car(al_car(Bs))))) of
            true -> xae_t12_sc_chk_bnd(
                al_car(al_car(Bs)),
                Hs,
                al_put(Locals, string:lowercase(al_str(al_car(al_car(al_car(Bs))))), true),
                Smap,
                Tps
            ),
            xae_t12_sc_chk_let(al_cdr(Bs), Hs, Locals, Smap, Tps);
            false -> xae_t12_sc_chk_let(al_cdr(Bs), Hs, Locals, Smap, Tps)
        end
    end.

%% Checks a `let*`: each typed binding under the outer scope, every earlier binder and itself.
xae_t12_sc_chk_seq(Bs, Locals, Smap, Tps) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> true;
        false ->
            Nl = xae_t12_fv_add_names([al_car(Bs)], Locals),
            case (al_pairp(al_car(Bs)) andalso al_truthy(xae_t12_typed_var_p(al_car(al_car(Bs))))) of
                true -> xae_t12_sc_chk_bnd(al_car(al_car(Bs)), "let*", Nl, Smap, Tps);
                false -> true
            end,
            xae_t12_sc_chk_seq(al_cdr(Bs), Nl, Smap, Tps)
    end.

%% Checks a `bind` / `mv-let` variable list: every typed variable under `locals`, which binds all of them.
% -spec xae_t12_sc_chk_vars(any(), string(), any(), any(), any()) -> any().
xae_t12_sc_chk_vars(Vs, Hs, Locals, Smap, Tps) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t12_typed_var_p(al_car(Vs))) of
            true -> xae_t12_sc_chk_bnd(al_car(Vs), Hs, Locals, Smap, Tps),
            xae_t12_sc_chk_vars(al_cdr(Vs), Hs, Locals, Smap, Tps);
            false -> xae_t12_sc_chk_vars(al_cdr(Vs), Hs, Locals, Smap, Tps)
        end
    end.

%% First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil. A vector, the
%% reader's `#(...)` (a quasiquote's vector template holes included), is searched element by element.
xae_t12_priv_hit(Stk, Privmap) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> nil;
        false ->
            X = al_car(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xae_t12_priv_hit([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))], Privmap);
                false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                    true -> xae_t12_priv_hit(xae_t12_vec_onto(X, al_wrap((al_len(X) - 1)), al_cdr(Stk)), Privmap);
                    false -> case (is_atom(X) andalso
                        (not (X =:= nil orelse X =:= [])) andalso
                        (not al_null(xae_mod_priv_hit(string:lowercase(al_str(X)), Privmap)))) of
                        true -> xae_mod_priv_hit(string:lowercase(al_str(X)), Privmap);
                        false -> xae_t12_priv_hit(al_cdr(Stk), Privmap)
                    end
                end
            end
    end.

%% Pushes the elements of vector `v`, from index `i` down, onto a worklist.
% -spec xae_t12_vec_onto(any(), integer(), any()) -> any().
xae_t12_vec_onto(V, I, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xae_t12_vec_onto(V, al_wrap((I - 1)), al_cons(al_at(V, I), Stk))
    end.

%% Rejects an exported refined alias whose expanded predicate reaches a name its module keeps private: the predicate
%% is expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
%% over a `def-` helper `even-p` left `geo/Even` unusable everywhere outside `geo`. An exported record alias, generic or
%% not, takes the same check over the field specs its uses expand (`xae-t12-rec-reach`): over a private `pos-p`, `(type
%% Cfg (record (:port (i64 p (pos-p p)))))` ran here while every single-unit compiled build failed at the use; an exported
%% container alias takes it over its element specs, as a record's container fields do. Mirrors the compiler's
%% `xa-ref-chk-exported`.
xae_t12_chk_exported(Forms, Smap, Privmap) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            F = al_car(Forms),
            Ty = ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                (string:lowercase(al_str(al_car(F))) =:= "type") andalso
                (xae_proper_list_len_loop(F, 0) =:= 3)),
            Rec = case al_truthy(Ty) of true -> xae_t15_record_form_p(al_nth(2, F)); false -> nil end,
            Hdr = case al_truthy(Ty) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            Ctr = case al_truthy(Ty) of
                true ->
                    ((not al_truthy(Rec)) andalso (not (xae_t12_ctral_name(Hdr, Smap, #{}) =:= "")));
                false -> nil
            end,
            Nm = case (al_truthy(Ty) andalso is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
                true -> string:lowercase(al_str(Hdr));
                false -> case (al_truthy(Rec) andalso
                    (is_list(Hdr) andalso Hdr =/= []) andalso
                    is_atom(al_car(Hdr)) andalso
                    (not al_null(al_car(Hdr)))) of
                    true -> string:lowercase(al_str(al_car(Hdr)));
                    false -> ""
                end
            end,
            Pub = ((string_find(Nm, "/", 0) >= 0) andalso al_null(xae_mod_priv_hit(Nm, Privmap))),
            R = case (al_truthy(Pub) andalso (not al_truthy(Rec))) of
                true -> xae_t12_refine_of(Hdr, Smap, #{});
                false -> nil
            end,
            Hit = case (not al_truthy(Pub)) of
                true -> nil;
                false -> case (al_truthy(Rec) orelse al_truthy(Ctr)) of
                    true -> xae_t12_priv_hit(
                        xae_t12_rec_reach(
                            [al_nth(2, F)],
                            #{},
                            Smap,
                            case (is_list(Hdr) andalso Hdr =/= []) of
                                true -> xae_tparam_set(al_cdr(Hdr), #{});
                                false -> #{}
                            end,
                            nil,
                            0
                        ),
                        Privmap
                    );
                    false -> case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false -> xae_t12_priv_hit([al_cdr(R)], Privmap)
                    end
                end
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xae_t12_chk_exported(al_cdr(Forms), Smap, Privmap);
                false ->
                    Pn = al_car(Hit),
                    Sl = xae_mod_last_slash(Pn, 0, -1),
                    Mem = case (Sl < 0) of
                        true -> Pn;
                        false -> al_sub(Pn, al_wrap((Sl + 1)), al_len(Pn))
                    end,
                    xae_raise(("Module error: exported refined type alias " ++ Nm ++ " calls private symbol " ++ Mem ++ " of module " ++ al_cdr(Hit) ++ "; export " ++ Mem ++ " or keep the alias private"))
            end
    end.

%% The code a record or container type's check expands, as a list of predicate lists: each refinement spec's and refined
%% alias field or element type's predicates (`xae-t12-refine-of`, its alias chain included) and those of every record
%% alias (`xae-t12-recal-rhs`) and container alias (`xae-t12-ctral-rhs`) a field or element names, each alias expanded
%% once (at most 512 steps); a container's key and element types are read in turn. Mirrors the compiler's
%% `xa-ref-rec-reach`.
% -spec xae_t12_rec_reach(any(), any(), any(), any(), any(), integer()) -> any().
xae_t12_rec_reach(Todo, Seen, Smap, Tpset, Acc, N) ->
    case ((not (is_list(Todo) andalso Todo =/= [])) orelse (N > 512)) of
        true -> Acc;
        false ->
            U = xae_t12_unwrap_opt(al_car(Todo)),
            Nm = xae_t12_recal_name(U, Smap, Tpset),
            Cn = case (Nm =:= "") of
                true -> xae_t12_ctral_name(U, Smap, Tpset);
                false -> ""
            end,
            Al = case (Nm =:= "") of
                true -> Cn;
                false -> Nm
            end,
            case (al_truthy(xae_t15_record_form_p(U)) orelse al_pairp(xae_t12_ctr_elems(U, Smap))) of
                true -> xae_t12_rec_reach(
                    (xae_t12_type_kids(U, Smap) ++ al_cdr(Todo)),
                    Seen,
                    Smap,
                    Tpset,
                    Acc,
                    al_wrap((N + 1))
                );
                false -> case ((not (Al =:= "")) andalso maps:is_key(Al, Seen)) of
                    true -> xae_t12_rec_reach(al_cdr(Todo), Seen, Smap, Tpset, Acc, al_wrap((N + 1)));
                    false -> case (not (Nm =:= "")) of
                        true -> xae_t12_rec_reach(
                            (xae_t12_rec_leaves([xae_t12_recal_rhs(Nm, Smap, 0)], nil) ++ al_cdr(Todo)),
                            al_put(Seen, Nm, true),
                            Smap,
                            Tpset,
                            Acc,
                            al_wrap((N + 1))
                        );
                        false -> case (not (Cn =:= "")) of
                            true -> xae_t12_rec_reach(
                                al_cons(xae_t12_ctral_rhs(Cn, Smap, 0), al_cdr(Todo)),
                                al_put(Seen, Cn, true),
                                Smap,
                                Tpset,
                                Acc,
                                al_wrap((N + 1))
                            );
                            false -> R = xae_t12_refine_of(U, Smap, Tpset),
                            xae_t12_rec_reach(
                                al_cdr(Todo),
                                Seen,
                                Smap,
                                Tpset,
                                case (R =:= nil orelse R =:= []) of
                                    true -> Acc;
                                    false -> al_cons(al_cdr(R), Acc)
                                end,
                                al_wrap((N + 1))
                            )
                        end
                    end
                end
            end
    end.

%% Lowercase name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)` (`xae-t12-recal-rhs`), or ""; a type
%% parameter of `tpset` names no alias. Mirrors the compiler's `xa-ref-recal-name`.
% -spec xae_t12_recal_name(any(), any(), any()) -> string().
xae_t12_recal_name(U, Smap, Tpset) ->
    H = case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
        true -> U;
        false -> case ((is_list(U) andalso U =/= []) andalso
            al_truthy(xae_case_proper_p(U)) andalso
            is_atom(al_car(U)) andalso
            (not al_null(al_car(U))) andalso
            (not al_truthy(xae_t15_record_form_p(U)))) of
            true -> al_car(U);
            false -> nil
        end
    end,
    S = case (H =:= nil orelse H =:= []) of
        true -> "";
        false -> string:lowercase(al_str(H))
    end,
    case ((S =:= "") orelse maps:is_key(S, Tpset) orelse al_null(xae_t12_recal_rhs(S, Smap, 0))) of
        true -> "";
        false -> S
    end.

%% The record form alias `nm` declares, followed through plain and (for 0-arity aliases) nullable alias chains (16 hops)
%% and as written, or nil.
% -spec xae_t12_recal_rhs(string(), any(), integer()) -> any().
xae_t12_recal_rhs(Nm, Smap, N) ->
    Arec = case (N > 16) of
        true -> nil;
        false -> xae_lookup_alias(Nm, Smap)
    end,
    case (Arec =:= nil orelse Arec =:= []) of
        true -> nil;
        false ->
            Rhs = al_at(Arec, 1),
            U = case al_null(al_at(Arec, 0)) of
                true -> xae_t12_unwrap_opt(Rhs);
                false -> Rhs
            end,
            case al_truthy(xae_t15_record_form_p(U)) of
                true -> U;
                false -> case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
                    true -> xae_t12_recal_rhs(string:lowercase(al_str(U)), Smap, al_wrap((N + 1)));
                    false -> nil
                end
            end
    end.

%% Lowercase name of the container alias `u` names (`xae-t12-ctral-rhs`), or ""; a type parameter of `tpset` names no
%% alias. Mirrors the compiler's `xa-ref-ctral-name`.
% -spec xae_t12_ctral_name(any(), any(), any()) -> string().
xae_t12_ctral_name(U, Smap, Tpset) ->
    S = case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
        true -> string:lowercase(al_str(U));
        false -> ""
    end,
    case ((S =:= "") orelse maps:is_key(S, Tpset) orelse al_null(xae_t12_ctral_rhs(S, Smap, 0))) of
        true -> "";
        false -> S
    end.

%% The container or nullable `(? T)` form the non-generic alias `nm` declares (`xae-t12-ctr-form-p`), followed through
%% plain and nullable alias chains (16 hops) and as written, or nil: the targets of the compiler's container alias table.
% -spec xae_t12_ctral_rhs(string(), any(), integer()) -> any().
xae_t12_ctral_rhs(Nm, Smap, N) ->
    Arec = case (N > 16) of
        true -> nil;
        false -> xae_lookup_alias(Nm, Smap)
    end,
    case ((Arec =:= nil orelse Arec =:= []) orelse (not al_null(al_at(Arec, 0)))) of
        true -> nil;
        false ->
            U = xae_t12_unwrap_opt(al_at(Arec, 1)),
            case al_truthy(xae_t12_ctr_form_p(al_at(Arec, 1), Smap)) of
                true -> al_at(Arec, 1);
                false -> case (is_atom(U) andalso (not (U =:= nil orelse U =:= []))) of
                    true -> xae_t12_ctral_rhs(string:lowercase(al_str(U)), Smap, al_wrap((N + 1)));
                    false -> nil
                end
            end
    end.

%% Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
%% as an expression with `lex` and the binder in scope, so a predicate calling a module helper names it qualified
%% while a parameter or local of the same name stays the local.
xae_t12_mod_rw_rtype(Texpr, Tpset, Env, Lex) ->
    [xae_mod_rw_type(al_car(Texpr), Tpset, Env) | al_cons(al_car(al_cdr(Texpr)), xae_mod_rw_exprs(
    al_cdr(al_cdr(Texpr)),
    al_put(Lex, string:lowercase(al_str(al_car(al_cdr(Texpr)))), true),
    Env
))].

%% `xae-mod-rw-type` for an annotation inside lexical scope `lex` (parameters, enclosing locals). A refinement spec is
%% read through the `(? T)` and `(values T ...)` wrappers the checks read it through, through the field types of a
%% `(record ...)` (`xae-t15-mod-rw-record`) and through a container's key and element types (`xae-t12-mod-ctr-p`), keeping
%% `lex`: `xae-mod-rw-type` rewrote a spec there with an empty scope, so a parameter `lim` read by `(? (i64 p (funcall lim
%% p)))` became the module helper `m/lim`, and `(vec (i64 p (pos-p p)))` called a top-level `pos-p` instead of the
%% module's own. Mirrors the compiler's `xa-mod-rw-type-lex`.
xae_mod_rw_type_lex(Texpr, Tpset, Env, Lex) ->
    case al_truthy(xae_t21a_ntbase_p(Texpr)) of
        true -> ['xae-t21a-ntbase-tag', xae_mod_rw_type_lex(al_car(al_cdr(Texpr)), Tpset, Env, Lex)];
        false -> case al_truthy(xae_t12_wrap_type_p(Texpr)) of
            true -> al_cons(al_car(Texpr), xae_mod_rw_wrap_types(al_cdr(Texpr), Tpset, Env, Lex, nil));
            false -> case al_truthy(xae_t15_record_form_p(Texpr)) of
                true -> xae_t15_mod_rw_record(Texpr, Tpset, Env, Lex);
                false -> case al_truthy(xae_t12_mod_ctr_p(Texpr, Tpset, Env)) of
                    true -> al_cons(xae_mod_rw_type(al_car(Texpr), Tpset, Env), xae_mod_rw_wrap_types(al_cdr(Texpr), Tpset, Env, Lex, nil));
                    false -> case (al_truthy(xae_t12_refine_shape_p(Texpr)) andalso
                        al_truthy(xae_t12_mod_refine_base_p(al_car(Texpr), Tpset, Env))) of
                        true -> xae_t12_mod_rw_rtype(Texpr, Tpset, Env, Lex);
                        false -> xae_mod_rw_type(Texpr, Tpset, Env)
                    end
                end
            end
        end
    end.

%% True for a container annotation whose key and element types may carry refinement specs: a `list`, `vec`, `vector`,
%% `pvec` or `map` form, unique or length-indexed (`xae-t12-ctr-elems`), whose head names neither a type parameter nor a
%% type the module rewrite env sees. Mirrors the compiler's `xa-mod-ctr-type-p`.
% -spec xae_t12_mod_ctr_p(any(), any(), any()) -> boolean().
xae_t12_mod_ctr_p(Texpr, Tpset, Env) ->
    case (is_list(Texpr) andalso Texpr =/= []) of
        true ->
            case al_truthy(xae_case_proper_p(Texpr)) of
                true ->
                    case is_atom(al_car(Texpr)) of
                        true ->
                            case (not al_null(al_car(Texpr))) of
                                true ->
                                    begin
                                        H = string:lowercase(al_str(al_car(Texpr))),
                                        N = xae_proper_list_len_loop(Texpr, 0),
                                        case (((N =:= 2) andalso
                                                ((H =:= "list") orelse
                                                    (H =:= "vec") orelse
                                                    (H =:= "vector") orelse
                                                    (H =:= "pvec") orelse
                                                    (H =:= "!vec"))) orelse
                                            ((N =:= 3) andalso
                                                ((H =:= "vec") orelse (H =:= "vector") orelse (H =:= "!vec")) andalso
                                                al_truthy(xae_t12_len_idx_p(al_nth(2, Texpr)))) orelse
                                            ((N =:= 3) andalso ((H =:= "map") orelse (H =:= "!map")))) of
                                            true ->
                                                ((not maps:is_key(H, Tpset)) andalso
                                                    al_null(xae_mod_lookup_type_arity(
                                                        H,
                                                        map_merge(al_vec_get_or(Env, 12, #{}), xae_mod_all_types_map(Env)),
                                                        al_at(Env, 5),
                                                        al_at(Env, 6)
                                                    )));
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
    end.

%% True for a container annotation the module rewriter reads (`xae-t12-mod-ctr-p`) whose key or element types reach an
%% inline refinement spec through `(? T)` wrappers, inline record fields and nested containers: `-> (vec (i64 p (> p (len
%% result))))` is that container type, its spec reading `result`, while `-> (vec (non-empty result))` stays a `(T pred)`
%% return. Mirrors the compiler's `xa-mod-ctr-spec-p`.
% -spec xae_t12_mod_ctr_spec_p(any(), any(), any()) -> boolean().
xae_t12_mod_ctr_spec_p(Texpr, Tpset, Env) ->
    case al_truthy(xae_t12_mod_ctr_p(Texpr, Tpset, Env)) of
        true ->
            xae_t12_mod_spec_leaf_p(al_cdr(Texpr), Tpset, Env, 0);
        false -> nil
    end.

%% Worklist worker of `xae-t12-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (false past it).
% -spec xae_t12_mod_spec_leaf_p(any(), any(), any(), integer()) -> boolean().
xae_t12_mod_spec_leaf_p(Stk, Tpset, Env, N) ->
    case ((not (is_list(Stk) andalso Stk =/= [])) orelse (N > 4096)) of
        true -> nil;
        false ->
            U = xae_t12_unwrap_opt(al_car(Stk)),
            case (al_truthy(xae_t12_refine_shape_p(U)) andalso
                al_truthy(xae_t12_mod_refine_base_p(al_car(U), Tpset, Env))) of
                true -> true;
                false -> case al_truthy(xae_t15_record_form_p(U)) of
                    true -> xae_t12_mod_spec_leaf_p(xae_t12_rec_leaves([U], al_cdr(Stk)), Tpset, Env, al_wrap((N + 1)));
                    false -> case al_truthy(xae_t12_mod_ctr_p(U, Tpset, Env)) of
                        true -> xae_t12_mod_spec_leaf_p((al_cdr(U) ++ al_cdr(Stk)), Tpset, Env, al_wrap((N + 1)));
                        false -> xae_t12_mod_spec_leaf_p(al_cdr(Stk), Tpset, Env, al_wrap((N + 1)))
                    end
                end
            end
    end.

%% True for a container annotation (`xae-t12-ctr-elems`) whose key or element types reach an inline refinement spec
%% (`xae-t12-spec-leaves`), so the two-element return `-> (vec (i64 p (> p (len result))))` is the container type the
%% compiler's desugaring reads, not a `(T pred)` whose predicate `(i64 p ...)` failed `--check-contracts` with
%% `Unbound symbol: i64`.
% -spec xae_t12_ctr_spec_p(any(), any(), any()) -> boolean().
xae_t12_ctr_spec_p(Texpr, Smap, Tpset) ->
    Ks = xae_t12_ctr_elems(Texpr, Smap),
    case (is_list(Ks) andalso Ks =/= []) of
        true ->
            xae_t12_any_refine_p(xae_t12_spec_leaves(Ks, Smap, nil), Smap, Tpset);
        false -> nil
    end.

%% True when some type of `us` is a refinement spec in scope `smap` / `tpset` (`xae-t12-refine-p`).
% -spec xae_t12_any_refine_p(any(), any(), any()) -> boolean().
xae_t12_any_refine_p(Us, Smap, Tpset) ->
    case (not (is_list(Us) andalso Us =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t12_refine_p(al_car(Us), Smap, Tpset)) of
            true -> true;
            false -> xae_t12_any_refine_p(al_cdr(Us), Smap, Tpset)
        end
    end.

%% True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, as proper lists.
% -spec xae_t12_wrap_type_p(any()) -> boolean().
xae_t12_wrap_type_p(Texpr) ->
    case (is_list(Texpr) andalso Texpr =/= []) of
        true ->
            case al_truthy(xae_case_proper_p(Texpr)) of
                true ->
                    case al_pairp(al_cdr(Texpr)) of
                        true ->
                            case xae_t12_opt_type_p(Texpr) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xae_t12_values_type_p(Texpr)
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% `xae-mod-rw-type-lex` over the elements of a type wrapper under the same lexical scope.
xae_mod_rw_wrap_types(Ts, Tpset, Env, Lex, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_mod_rw_wrap_types(
                al_cdr(Ts),
                Tpset,
                Env,
                Lex,
                al_cons(xae_mod_rw_type_lex(al_car(Ts), Tpset, Env, Lex), Acc)
            )
    end.

%% Lexical scope a field type's refinement predicates see: the field's own name, bound by every generated contract.
xae_t12_field_lex(Sp) ->
    case (is_atom(al_car(Sp)) andalso (not al_null(al_car(Sp)))) of
        true -> al_put(#{}, string:lowercase(al_str(al_car(Sp))), true);
        false -> #{}
    end.

%% Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope; every
%% other spec tail stays verbatim for the field validator.
xae_t12_mod_rw_field_tail(Sp, Env) ->
    Tl = al_cdr(al_cdr(Sp)),
    case ((is_list(Tl) andalso Tl =/= []) andalso
        al_null(al_cdr(Tl)) andalso
        al_pairp(al_car(Tl)) andalso
        is_atom(al_car(Sp)) andalso
        (not al_null(al_car(Sp)))) of
        true -> [xae_mod_rw_expr(al_car(Tl), xae_t12_field_lex(Sp), Env)];
        false -> Tl
    end.

%% `xae-mtp-rw-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder
%% and has every predicate rewritten as template code with `sc` and the binder in scope, read through the `(? T)` and
%% `(values T ...)` wrappers, the field types of a `(record ...)` (`xae-mtp-rw-rec-items`) and a container's key and
%% element types (`xae-t12-mod-ctr-p`) too, unless a hole stands for part of the element list, and through each item
%% after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xae-mtp-rw-hole-items`). Mirrors the
%% compiler's `xa-mtp-rtype`.
xae_mtp_rw_rtype(Texpr, Mlex, Env, Sc) ->
    case ((is_list(Texpr) andalso Texpr =/= []) andalso
        al_truthy(xae_case_proper_p(Texpr)) andalso
        al_truthy(xae_mtp_hole_p(al_car(Texpr))) andalso
        al_truthy(xae_t12_mtp_no_hole_tail_p(al_cdr(Texpr)))) of
        true -> al_cons(xae_mtp_hole(al_car(Texpr), Mlex, Env), xae_mtp_rw_hole_items(al_cdr(Texpr), Mlex, Env, Sc, nil));
        false -> case (al_truthy(xae_t12_wrap_type_p(Texpr)) andalso
            al_truthy(xae_t12_mtp_no_hole_tail_p(al_cdr(Texpr)))) of
            true -> al_cons(al_car(Texpr), xae_mtp_rw_wrap_types(al_cdr(Texpr), Mlex, Env, Sc, nil));
            false -> case (al_truthy(xae_t15_record_form_p(Texpr)) andalso
                al_truthy(xae_case_proper_p(Texpr)) andalso
                al_truthy(xae_t12_mtp_no_hole_tail_p(al_cdr(Texpr)))) of
                true -> al_cons(al_car(Texpr), xae_mtp_rw_rec_items(al_cdr(Texpr), Mlex, Env, Sc, nil));
                false -> case (al_truthy(xae_t12_mod_ctr_p(Texpr, xae_mod_env_tpset(Env), Env)) andalso
                    al_truthy(xae_t12_mtp_no_hole_tail_p(al_cdr(Texpr)))) of
                    true -> al_cons(xae_mtp_rw_type(al_car(Texpr), Mlex, Env), xae_mtp_rw_wrap_types(al_cdr(Texpr), Mlex, Env, Sc, nil));
                    false -> case (al_truthy(xae_t12_refine_shape_p(Texpr)) andalso
                        al_truthy(xae_t12_mod_refine_base_p(al_car(Texpr), xae_mod_env_tpset(Env), Env))) of
                        true -> [xae_mtp_rw_type(al_car(Texpr), Mlex, Env) | al_cons(al_car(al_cdr(Texpr)), xae_mtp_list(al_cdr(al_cdr(Texpr)), xae_mtp_bind(al_car(al_cdr(Texpr)), Sc), Mlex, Env))];
                        false -> xae_mtp_rw_type(Texpr, Mlex, Env)
                    end
                end
            end
        end
    end.

%% Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
%% `xae-mtp-rw-rec-items` rewrites one (`,ty` may be `record`), any other item through `xae-mtp-rw-rtype` under template
%% scope `sc`. Mirrors the compiler's `xa-mtp-hole-items`.
xae_mtp_rw_hole_items(Items, Mlex, Env, Sc, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Items),
            xae_mtp_rw_hole_items(
                al_cdr(Items),
                Mlex,
                Env,
                Sc,
                al_cons(case ((is_list(A) andalso A =/= []) andalso
                    al_truthy(xae_case_proper_p(A)) andalso
                    is_atom(al_car(A)) andalso
                    (not al_null(al_car(A))) andalso
                    al_truthy(xae_t15_kw_sym_p(al_str(al_car(A))))) of
                    true -> al_car(xae_mtp_rw_rec_items([A], Mlex, Env, Sc, nil));
                    false -> xae_mtp_rw_rtype(A, Mlex, Env, Sc)
                end, Acc)
            )
    end.

%% Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xae-mtp-rw-rtype`
%% under template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
%% template type. Mirrors the compiler's `xa-mtp-rec-items`.
xae_mtp_rw_rec_items(Items, Mlex, Env, Sc, Acc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Items),
            N = case ((is_list(A) andalso A =/= []) andalso
                (not al_truthy(xae_mtp_hole_p(A))) andalso
                al_truthy(xae_case_proper_p(A))) of
                true -> xae_proper_list_len_loop(A, 0);
                false -> 0
            end,
            xae_mtp_rw_rec_items(
                al_cdr(Items),
                Mlex,
                Env,
                Sc,
                al_cons(case (N =:= 2) of
                    true -> [xae_mtp_rw_type(al_car(A), Mlex, Env), xae_mtp_rw_rtype(al_car(al_cdr(A)), Mlex, Env, Sc)];
                    false -> case (N =:= 3) of
                        true -> [
                            xae_mtp_rw_type(al_car(A), Mlex, Env),
                            xae_mtp_rw_type(al_car(al_cdr(A)), Mlex, Env),
                            xae_mtp_rw_rtype(al_nth(2, A), Mlex, Env, Sc)
                        ];
                        false -> xae_mtp_rw_type(A, Mlex, Env)
                    end
                end, Acc)
            )
    end.

%% `xae-mtp-rw-rtype` over the elements of a template type wrapper under the same template scope.
xae_mtp_rw_wrap_types(Ts, Mlex, Env, Sc, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_mtp_rw_wrap_types(
                al_cdr(Ts),
                Mlex,
                Env,
                Sc,
                al_cons(xae_mtp_rw_rtype(al_car(Ts), Mlex, Env, Sc), Acc)
            )
    end.

%% True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape the template
%% rewriter reads as one hole.
% -spec xae_t12_mtp_no_hole_tail_p(any()) -> boolean().
xae_t12_mtp_no_hole_tail_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false -> case al_truthy(xae_mtp_hole_p(Xs)) of
            true -> nil;
            false -> xae_t12_mtp_no_hole_tail_p(al_cdr(Xs))
        end
    end.

%% Runs the Wave-T12 static audits over a whole expanded program, after type declarations are prescanned and
%% every annotation has already been validated: the alias capture checks in the compiler's order (every free-variable
%% check, then the alias-mention checks), the exported-alias, hygiene and declaration-scope audits, then the walk. The
%% singleton-symbol and length-variable flow checks (`xae-t12s-program`, tools/eval/xa_eval_t12s.aln) run last.
xae_t12_static_program(Forms, Smap, Privmap) ->
    Vmap = xae_t12_collect_vars(Forms, Smap),
    Tfs = xae_t12_type_forms(Forms, nil),
    Rset = xae_t12_rec_alias_set(Forms),
    Cset = xae_t12_ctr_alias_set(Tfs, Vmap, #{}),
    Rtab = map_merge(map_merge(xae_t12_collect_ref_aliases(Forms, Smap, #{}), Rset), Cset),
    Bans = al_vec([Rtab, xae_t12_ctr_rec_set(Tfs, Vmap, Rset), map_merge(Cset, Rset)]),
    xae_t12_chk_aliases(Forms, Vmap, Bans, 0),
    xae_t12_chk_aliases(Forms, Vmap, Bans, 1),
    case (al_len(Privmap) =:= 0) of
        true -> true;
        false -> xae_t12_chk_exported(Forms, Smap, Privmap)
    end,
    xae_t12_hy_program(Forms, Vmap, #{}),
    xae_t12_sc_walk(xae_t12_sc_push_decls(Forms, al_cons(#{}, #{}), nil), Vmap),
    xae_t12_walk_list(
        Forms,
        #{},
        xae_t12_collect_noms(Forms, #{}, Smap),
        Smap,
        xae_t12_collect_fsigs(Forms, #{})
    ),
    xae_t12s_program(Forms, Smap).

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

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

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

