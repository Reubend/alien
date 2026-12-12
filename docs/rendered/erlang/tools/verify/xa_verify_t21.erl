% [Alien pure view (erlang) | 282 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xat21_lc/1, xat21_plen_loop/2, xat21_plen/1, xat21_plist_p/1, xat21_name_p/1, xat21_is/2, xat21_form_p/2, xat21_def_head_p/1, xat21_eff_sym_p/1, xat21_eff_clause_p/1, xat21_all_eff_p/1, xat21_pure_clause_p/1, xat21_app/2, xat21_smem_p/2, xat21_sadd/2, xat21_hex/1, xat21_zenc_loop/4, xat21_zenc/1, xat21_contracts/2, xat21_req_ens/2, xat21_has_decreases_p/1, xat21_split_def/1, xat21_hdr_tvs/2, xat21_param/1, xat21_syms_loop/2, xat21_syms/1, xat21_fresh/3, xat21_parse_sig/1, xat21_parse_default/1, xat21_trait_items/5, xat21_parse_trait/1, xat21_effs_of/2, xat21_impl_items/3, xat21_defs_impure_p/1, xat21_parse_impl/2, xat21_decl_hdr/1, xat21_field_tys/2, xat21_variants/2, xat21_maker_names/3, xat21_add_makers/3, xat21_last_slash/3, xat21_empty_st/0, xat21_add_trait/2, xat21_add_mnames/3, xat21_add_type/2, xat21_add_ctors/3, xat21_add_def/2, xat21_collect_a/2, xat21_collect_b/2, xat21_collect/1, xat21_collect_nt/2, xat21_unrefine/1, xat21_type_head_p/1, xat21_norm_ty/3, xat21_norm_list/4, xat21_ty_key/2, xat21_ty_tvar/2, xat21_set_of/2, xat21_subst_ty/2, xat21_zip_sm/3, xat21_ty_bad/4, xat21_list_bad/4, xat21_name_bad/5, xat21_vars_bad/6, xat21_closure/3, xat21_closure_assocs/3, xat21_spec/1, xat21_spec_effs/2, xat21_known_effect_p/1, xat21_provably_pure_p/1, xat21_concrete_effect_p/1, xat21_spec_assocs/2, xat21_akey/4, xat21_gkey/2, xat21_env_bind/3, xat21_decl_ty/2, xat21_param_env/3, xat21_pat_env/4, xat21_pat_list_env/4, xat21_vars_env/3, xat21_elem_ty/1, xat21_gen_app/6, xat21_gen_app_loop/4, xat21_infer_tps/5, xat21_tyof/3, xat21_tyof_call/3, xat21_last/1, xat21_ctor_ty/4, xat21_binds_env/5, xat21_bind_all/2, xat21_walk_list/5, xat21_walk_let/4, xat21_walk_binds/6, xat21_walk_mv/4, xat21_walk_lambda/4, xat21_walk_params/5, xat21_walk_clauses/5, xat21_walk_case/5, xat21_acc_site/2, xat21_acc_factor/2, xat21_walk/4, xat21_special_head_p/1, xat21_walk_form/4, xat21_walk_pack/4, xat21_site_of/5, xat21_ty_bad_dyn/1, xat21_msg_d1/2, xat21_msg_d2/3, xat21_msg_d3/2, xat21_msg_d4/3, xat21_msg_d5/3, xat21_msg_d6/1, xat21_msg_d7/2, xat21_msg_d8/2, xat21_msg_d9/3, xat21_split_cap/0, xat21_inst_cap/0, xat21_mod_info/5, xat21_mod_traits/2, xat21_mod_exports/3, xat21_exp_hits/4, xat21_whole_p/1, xat21_base/1, xat21_meta_unit/1, xat21_meta_hit/2, xat21_str_mention_p/2, xat21_ext_import/2, xat21_closed_err/3, xat21_occ/4, xat21_params_dyn_p/1, xat21_walk_def/6, xat21_walk_impl_items/7, xat21_walk_impl/4, xat21_take/3, xat21_drop/2, xat21_walk_trait/4, xat21_walk_top/5, xat21_walk_all/8, xat21_rw_dyn/3, xat21_rw_dyn_list/4, xat21_groups/2, xat21_impls_of/3, xat21_has_pimpl_p/2, xat21_pat_match/4, xat21_find_impl/5, xat21_assoc_ok_p/4, xat21_ground_p/2, xat21_covariant_p/2, xat21_cov_loop/2, xat21_variance_ok_p/5, xat21_any_occ_ok_p/3, xat21_add_variant/4, xat21_has_variant_p/2, xat21_variants_of/6, xat21_add_impls/5, xat21_impure_method/2, xat21_first_eff_def/1, xat21_variant_err/3, xat21_check_group/5, xat21_dname/1, xat21_gpart/1, xat21_cname/2, xat21_wname/4, xat21_ctor_map/3, xat21_gen_data/2, xat21_gen_vars/3, xat21_assoc_subst/2, xat21_sub_params/5, xat21_arg_names/2, xat21_am_merge/2, xat21_am_merge_loop/3, xat21_var_am/4, xat21_mk_def/5, xat21_gen_wrappers/7, xat21_gen_arms/6, xat21_gen_dispatch/6, xat21_gen_assoc_items/6, xat21_gen_trait_impl/7, xat21_gen_all_wrappers/7, xat21_gen_all_dispatch/7, xat21_gen_group/5, xat21_gen_closure/9, xat21_tparam_site_p/2, xat21_uncovered_impl/3, xat21_build_table/10, xat21_wire_pk/3, xat21_finish_forms/6, xat21_cg_index/4, xat21_trait_defaults/2, xat21_cg_methods/6, xat21_sig_dec_p/2, xat21_sig_dec_loop/2, xat21_succ/2, xat21_succ_loop/3, xat21_bfs/3, xat21_chk_d8/2, xat21_d8_member/3, xat21_label_name/1, xat21_last_bar/3, xat21_label_trait/1, xat21_factor_size/3, xat21_max_size/4, xat21_chk_d9/4, xat21_has_dyn_p/1, xat21_gen_forms/3, xat21_dyn_desugar/3, xat21_dyn_desugar_nt/4, xan_t21_dyn_desugar/4, xat21_msg_r1/2, xat21_msg_r2/1, xat21_msg_r3/2, xat21_msg_free/2, xat21_msg_reserved/1, xat21_msg_dup/4, xat21_reserved_p/1, xat21_pred_binder_bad_p/1, xat21_msg_pred_binder/1, xat21_quote_form_p/1, xat21_decl_quote_p/1, xat21_decl_quote_list_p/1, xat21_msg_decl_quote/1, xat21_param_types/2, xat21_builtin_ty_p/1, xat21_refine_shape_p/2, xat21_all_lists_p/1, xat21_nested_refine/2, xat21_nested_list/2, xat21_impure_head_p/1, xat21_binder_head_p/1, xat21_kind_test/2, xat21_fresh_sym/1, xat21_rp/4, xat21_rp_list/5, xat21_rp_cond/5, xat21_rp_let/4, xat21_rp_binds/8, xat21_rp_beta/4, xat21_rp_beta_bind/6, xat21_beta_binds/7, xat21_and_tests/2, xat21_pred_free/2, xat21_pred_free_list/2, xat21_pred_free_cond/2, xat21_pred_free_let/5, xat21_env_bind_set/2, xat21_pred_free_bad/2, xat21_names_set/2, xat21_subst_sym/3, xat21_subst_cond/4, xat21_subst_list/4, xat21_bind_lhs_name/1, xat21_subst_binds/6, xat21_rf_conj/6, xat21_rs_with/3, xat21_rf_param/5, xat21_rf_checked/9, xat21_rf_params/6, xat21_rf_ret/5, xat21_unq/1, xat21_rf_scan/3, xat21_clauses_bad/3, xat21_pat_bad/3, xat21_pat_list_bad/3, xat21_binds_bad/3, xat21_params_bad/3, xat21_param_set/2, xat21_rf_def/4, xat21_rf_decl_ty/4, xat21_rf_fields/5, xat21_rf_variants/5, xat21_rf_items/5, xat21_rf_form/3, xat21_rf_forms/4, xat21_refine_desugar/1, xan_t21_refine_desugar/1, xan_t21_pred_free/2, xat21_guarded_p/3, xat21_param_types_map/2, xat21_st_good/0, xat21_st_refuted/0, xat21_st_bad/0, xat21_st_qbind/2]).

%% Short-circuiting Result binder `(cons ok val)` local to this shard, so it depends on no tool's macro.
% @macro
xat21_let_ok(Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> ([progn] ++ Body)
            end;
        false ->
            B = al_car(Bnds),
            ['let', [['res#', al_nth(1, B)]], ['if', [null, [car, 'res#']], 'res#', ['let', [[al_car(B), [cdr, 'res#']]], (['xat21-let-ok'] ++ [al_cdr(Bnds)] ++ Body)]]]
    end.

%% Canonical lowercase spelling of a symbol or type, the key of every table in this shard.
xat21_lc(X) ->
    string:lowercase(case is_atom(X) of
    true -> al_str(X);
    false -> format_sexp(X)
end).

%% Length of a proper list, or -1 for an improper one.
% -spec xat21_plen_loop(any(), integer()) -> integer().
xat21_plen_loop(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> N;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xat21_plen_loop(al_cdr(Xs), al_wrap((N + 1)));
            false -> -1
        end
    end.

%% Length of a proper list, or -1.
% -spec xat21_plen(any()) -> integer().
xat21_plen(Xs) ->
    xat21_plen_loop(Xs, 0).

%% True for a proper list (nil included).
% -spec xat21_plist_p(any()) -> boolean().
xat21_plist_p(Xs) ->
    (xat21_plen(Xs) >= 0).

%% True for a non-nil symbol other than `t`.
% -spec xat21_name_p(any()) -> boolean().
xat21_name_p(X) ->
    (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))).

%% True when `x` is the symbol spelled `name` (case-insensitively).
% -spec xat21_is(any(), string()) -> boolean().
xat21_is(X, Name) ->
    case al_truthy(xat21_name_p(X)) of true -> (xat21_lc(X) =:= Name); false -> nil end.

%% True when a form is a proper list headed by the symbol spelled `name`.
% -spec xat21_form_p(any(), string()) -> boolean().
xat21_form_p(F, Name) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xat21_plist_p(F)) of true -> xat21_is(al_car(F), Name); false -> nil end;
        false -> nil
    end.

%% True for a `def`-family head.
% -spec xat21_def_head_p(any()) -> boolean().
xat21_def_head_p(H) ->
    case xat21_is(H, "def") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat21_is(H, "defun") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xat21_is(H, "def-") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xat21_is(H, "defun-local")
                    end
            end
    end.

%% True for an effect symbol `!e` / `!io` (never the unique sigil `!T` of a type: those are lists or longer names
%% the caller never passes here).
% -spec xat21_eff_sym_p(any()) -> boolean().
xat21_eff_sym_p(X) ->
    case al_truthy(xat21_name_p(X)) of true -> string_eq_at(xat21_lc(X), 0, "!"); false -> nil end.

%% True for an effect clause: an effect symbol or a non-empty proper list of them.
% -spec xat21_eff_clause_p(any()) -> boolean().
xat21_eff_clause_p(X) ->
    case al_truthy(xat21_eff_sym_p(X)) of
        true -> true;
        false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xat21_plist_p(X))) of
            true -> xat21_all_eff_p(X);
            false -> nil
        end
    end.

%% True when every element of a proper list is an effect symbol.
% -spec xat21_all_eff_p(any()) -> boolean().
xat21_all_eff_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xat21_eff_sym_p(al_car(Xs))) of
            true -> xat21_all_eff_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% True when an effect clause names only `!pure`.
% -spec xat21_pure_clause_p(any()) -> boolean().
xat21_pure_clause_p(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> true;
        false -> case al_truthy(xat21_eff_sym_p(X)) of
            true -> (xat21_lc(X) =:= "!pure");
            false -> case (is_list(X) andalso X =/= []) of
                true -> case al_truthy(xat21_pure_clause_p(al_car(X))) of
                    true ->
                        xat21_pure_clause_p(al_cdr(X));
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Append two proper lists.
xat21_app(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> (A ++ B)
    end.

%% Membership of a string in a list of strings.
% -spec xat21_smem_p(string(), any()) -> boolean().
xat21_smem_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xat21_smem_p(S, al_cdr(Xs))
        end
    end.

%% Add a string to a list unless present, keeping first-seen order (the list is built reversed).
% -spec xat21_sadd(string(), any()) -> any().
xat21_sadd(S, Xs) ->
    case al_truthy(xat21_smem_p(S, Xs)) of
        true -> Xs;
        false -> al_cons(S, Xs)
    end.

%% Hex digit of a nibble.
% -spec xat21_hex(integer()) -> string().
xat21_hex(V) ->
    al_sub("0123456789abcdef", V, al_wrap((V + 1))).

%% Injective z-encoding loop: `[a-y0-9]` kept, every other byte (`z` included) written `z` plus two hex digits.
% -spec xat21_zenc_loop(string(), integer(), integer(), string()) -> string().
xat21_zenc_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            xat21_zenc_loop(
                S,
                al_wrap((I + 1)),
                N,
                (Acc ++ case (((C >= 97) andalso (C =< 121)) orelse ((C >= 48) andalso (C =< 57))) of
                    true -> al_sub(S, I, al_wrap((I + 1)));
                    false -> ("z" ++ xat21_hex(al_wrap(al_div(C, 16))) ++ xat21_hex(al_mod(C, 16)))
                end)
            )
    end.

%% Module-qualified z-encoding of a lowercased name or type key (`a/Point` and `b/Point` never collide).
% -spec xat21_zenc(string()) -> string().
xat21_zenc(S) ->
    xat21_zenc_loop(S, 0, al_len(S), "").

%% Leading clauses `(requires ...)` / `(ensures ...)` / `(decreases ...)` of a body, as a list.
xat21_contracts(Body, Acc) ->
    case ((is_list(Body) andalso Body =/= []) andalso
        al_pairp(al_car(Body)) andalso
        (al_truthy(xat21_is(al_car(al_car(Body)), "requires")) orelse
            al_truthy(xat21_is(al_car(al_car(Body)), "ensures")) orelse
            al_truthy(xat21_is(al_car(al_car(Body)), "decreases")))) of
        true -> xat21_contracts(al_cdr(Body), al_cons(al_car(Body), Acc));
        false -> lists:reverse(Acc)
    end.

%% Requires/ensures clauses only (a wrapper re-states them; termination stays with the impl).
xat21_req_ens(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xat21_is(al_car(al_car(Cs)), "decreases")) of
            true -> xat21_req_ens(al_cdr(Cs), Acc);
            false -> xat21_req_ens(al_cdr(Cs), al_cons(al_car(Cs), Acc))
        end
    end.

%% True when a contract list carries a `decreases` clause.
% -spec xat21_has_decreases_p(any()) -> boolean().
xat21_has_decreases_p(Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> case al_truthy(xat21_is(al_car(al_car(Cs)), "decreases")) of
            true -> true;
            false -> xat21_has_decreases_p(al_cdr(Cs))
        end
    end.

%% Split a `def` form `(def name params [-> R] [effects] body...)` into `(vec name params ret effects body)`.
xat21_split_def(F) ->
    Nm = case al_pairp(al_nth(1, F)) of
        true -> al_car(al_nth(1, F));
        false -> al_nth(1, F)
    end,
    R0 = al_cdr(al_cdr(al_cdr(F))),
    HasRet = case (is_list(R0) andalso R0 =/= []) of
        true ->
            case al_truthy(xat21_is(al_car(R0), "->")) of true -> al_pairp(al_cdr(R0)); false -> nil end;
        false -> nil
    end,
    Ret = case al_truthy(HasRet) of
        true -> al_car(al_cdr(R0));
        false -> nil
    end,
    R1 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(R0));
        false -> R0
    end,
    HasEff = case (is_list(R1) andalso R1 =/= []) of
        true ->
            case al_pairp(al_cdr(R1)) of true -> xat21_eff_clause_p(al_car(R1)); false -> nil end;
        false -> nil
    end,
    Eff = case al_truthy(HasEff) of
        true -> al_car(R1);
        false -> nil
    end,
    Body = case al_truthy(HasEff) of
        true -> al_cdr(R1);
        false -> R1
    end,
    al_vec([Nm, al_nth(2, F), Ret, Eff, Body]).

%% Header type variables of a generic def `(def (name a b :where ...) ...)`: the symbols before any keyword,
%% effect variables excluded.
xat21_hdr_tvs(Hdr, Acc) ->
    case (not (is_list(Hdr) andalso Hdr =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xat21_name_p(al_car(Hdr))) andalso
            al_truthy(string_eq_at(xat21_lc(al_car(Hdr)), 0, ":"))) of
            true -> lists:reverse(Acc);
            false -> case al_truthy(xat21_eff_sym_p(al_car(Hdr))) of
                true -> xat21_hdr_tvs(al_cdr(Hdr), Acc);
                false -> case al_truthy(xat21_name_p(al_car(Hdr))) of
                    true -> xat21_hdr_tvs(al_cdr(Hdr), al_cons(xat21_lc(al_car(Hdr)), Acc));
                    false -> case (al_pairp(al_car(Hdr)) andalso al_truthy(xat21_name_p(al_car(al_car(Hdr))))) of
                        true -> xat21_hdr_tvs(al_cdr(Hdr), al_cons(xat21_lc(al_car(al_car(Hdr))), Acc));
                        false -> xat21_hdr_tvs(al_cdr(Hdr), Acc)
                    end
                end
            end
        end
    end.

%% Name and type of one parameter spec: `x`, `(x T)` or `(x T pred)`; `(cons name type-or-nil)`.
xat21_param(P) ->
    case al_truthy(xat21_name_p(P)) of
        true -> [P];
        false -> case ((is_list(P) andalso P =/= []) andalso
            al_truthy(xat21_name_p(al_car(P))) andalso
            al_pairp(al_cdr(P))) of
            true -> al_cons(al_car(P), al_car(al_cdr(P)));
            false -> case ((is_list(P) andalso P =/= []) andalso al_truthy(xat21_name_p(al_car(P)))) of
                true -> [al_car(P)];
                false -> [nil]
            end
        end
    end.

%% Symbols mentioned anywhere in a tree (quoted data included: freshness must avoid every spelling).
xat21_syms_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case al_pairp(al_car(Stk)) of
            true -> xat21_syms_loop([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Acc);
            false -> case al_truthy(xat21_name_p(al_car(Stk))) of
                true -> xat21_syms_loop(al_cdr(Stk), al_put(Acc, xat21_lc(al_car(Stk)), true));
                false -> xat21_syms_loop(al_cdr(Stk), Acc)
            end
        end
    end.

%% Set (map) of every lowercased symbol spelling in a tree.
xat21_syms(Tree) ->
    xat21_syms_loop([Tree], #{}).

%% Fresh name `<base><k>` absent from a symbol set.
% -spec xat21_fresh(string(), any(), integer()) -> string().
xat21_fresh(Base, Used, K) ->
    S = (Base ++ al_str(K)),
    case maps:is_key(S, Used) of
        true -> xat21_fresh(Base, Used, al_wrap((K + 1)));
        false -> S
    end.

%% Method record of a trait signature item `(m params -> R [effects] contracts...)`:
%% `(vec name params ret effects contracts default-p)`.
xat21_parse_sig(It) ->
    R0 = al_cdr(al_cdr(It)),
    HasRet = case (is_list(R0) andalso R0 =/= []) of
        true ->
            case al_truthy(xat21_is(al_car(R0), "->")) of true -> al_pairp(al_cdr(R0)); false -> nil end;
        false -> nil
    end,
    Ret = case al_truthy(HasRet) of
        true -> al_car(al_cdr(R0));
        false -> nil
    end,
    R1 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(R0));
        false -> R0
    end,
    HasEff = case (is_list(R1) andalso R1 =/= []) of true -> xat21_eff_clause_p(al_car(R1)); false -> nil end,
    Eff = case al_truthy(HasEff) of
        true -> al_car(R1);
        false -> nil
    end,
    Cs = case al_truthy(HasEff) of
        true -> al_cdr(R1);
        false -> R1
    end,
    al_vec([al_car(It), al_nth(1, It), Ret, Eff, xat21_contracts(Cs, nil), nil]).

%% Method record of a trait default method `(def m params ...)`.
xat21_parse_default(It) ->
    Sd = xat21_split_def(It),
    al_vec([
        al_at(Sd, 0),
        al_at(Sd, 1),
        al_at(Sd, 2),
        al_at(Sd, 3),
        xat21_contracts(al_at(Sd, 4), nil),
        true
    ]).

%% Walk trait items, accumulating `(vec supers methods assocs)`; `in-super` consumes super specs after `:super`.
xat21_trait_items(Its, InSuper, Sups, Ms, Asc) ->
    case (not (is_list(Its) andalso Its =/= [])) of
        true -> al_vec([lists:reverse(Sups), lists:reverse(Ms), lists:reverse(Asc)]);
        false ->
            It = al_car(Its),
            case al_truthy(xat21_is(It, ":super")) of
                true -> xat21_trait_items(al_cdr(Its), true, Sups, Ms, Asc);
                false -> case ((is_list(It) andalso It =/= []) andalso
                    al_truthy(xat21_is(al_car(It), ":type")) andalso
                    al_pairp(al_cdr(It))) of
                    true -> xat21_trait_items(al_cdr(Its), nil, Sups, Ms, al_cons(xat21_lc(al_car(al_cdr(It))), Asc));
                    false -> case ((is_list(It) andalso It =/= []) andalso al_truthy(xat21_def_head_p(al_car(It)))) of
                        true -> xat21_trait_items(al_cdr(Its), nil, Sups, al_cons(xat21_parse_default(It), Ms), Asc);
                        false -> case (al_truthy(InSuper) andalso
                            (is_list(It) andalso It =/= []) andalso
                            al_truthy(xat21_name_p(al_car(It))) andalso
                            al_pairp(al_cdr(It)) andalso
                            al_truthy(xat21_name_p(al_car(al_cdr(It))))) of
                            true -> xat21_trait_items(al_cdr(Its), true, al_cons(xat21_lc(al_car(It)), Sups), Ms, Asc);
                            false -> case ((is_list(It) andalso It =/= []) andalso
                                al_truthy(xat21_name_p(al_car(It))) andalso
                                al_pairp(al_cdr(It)) andalso
                                al_truthy(xat21_plist_p(al_car(al_cdr(It))))) of
                                true -> xat21_trait_items(al_cdr(Its), nil, Sups, al_cons(xat21_parse_sig(It), Ms), Asc);
                                false -> xat21_trait_items(al_cdr(Its), nil, Sups, Ms, Asc)
                            end
                        end
                    end
                end
            end
    end.

%% Trait record `(vec name tvar-lc effect-params supers methods assocs form)` of `(trait (Name a !e ...) ...)`.
xat21_parse_trait(F) ->
    Hdr = al_nth(1, F),
    R = xat21_trait_items(al_cdr(al_cdr(F)), nil, nil, nil, nil),
    al_vec([
        al_car(Hdr),
        xat21_lc(al_car(al_cdr(Hdr))),
        xat21_effs_of(al_cdr(al_cdr(Hdr)), nil),
        al_at(R, 0),
        al_at(R, 1),
        al_at(R, 2),
        F
    ]).

%% Lowercased effect symbols of a header tail.
xat21_effs_of(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xat21_eff_sym_p(al_car(Xs))) of
            true -> xat21_effs_of(al_cdr(Xs), al_cons(xat21_lc(al_car(Xs)), Acc));
            false -> xat21_effs_of(al_cdr(Xs), Acc)
        end
    end.

%% Impl items: `(cons assoc-map method-defs)`.
xat21_impl_items(Its, Am, Ds) ->
    case (not (is_list(Its) andalso Its =/= [])) of
        true -> al_cons(Am, lists:reverse(Ds));
        false -> case (al_pairp(al_car(Its)) andalso
            al_truthy(xat21_is(al_car(al_car(Its)), ":type")) andalso
            (xat21_plen(al_car(Its)) >= 3)) of
            true -> xat21_impl_items(
                al_cdr(Its),
                al_put(Am, xat21_lc(al_nth(1, al_car(Its))), al_nth(2, al_car(Its))),
                Ds
            );
            false -> case (al_pairp(al_car(Its)) andalso al_truthy(xat21_def_head_p(al_car(al_car(Its))))) of
                true -> xat21_impl_items(al_cdr(Its), Am, al_cons(al_car(Its), Ds));
                false -> xat21_impl_items(al_cdr(Its), Am, Ds)
            end
        end
    end.

%% True when an impl method definition declares a non-pure effect clause.
% -spec xat21_defs_impure_p(any()) -> boolean().
xat21_defs_impure_p(Ds) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> case (not al_truthy(xat21_pure_clause_p(al_at(xat21_split_def(al_car(Ds)), 3)))) of
            true -> true;
            false -> xat21_defs_impure_p(al_cdr(Ds))
        end
    end.

%% Impl record `(vec trait-lc type type-key effect-args assoc-map defs pimpl-p form impure-p)`, or nil when the
%% form names no known trait. A parameterized impl `(impl (a :where ...) (T (Bx a)) ...)` is flagged pimpl.
xat21_parse_impl(F, Traits) ->
    H1 = al_nth(1, F),
    Conc = case (is_list(H1) andalso H1 =/= []) of
        true ->
            case al_truthy(xat21_name_p(al_car(H1))) of
                true ->
                    maps:is_key(xat21_lc(al_car(H1)), Traits);
                false -> nil
            end;
        false -> nil
    end,
    Hdr = case al_truthy(Conc) of
        true -> H1;
        false -> al_nth(2, F)
    end,
    Its = case al_truthy(Conc) of
        true -> al_cdr(al_cdr(F));
        false -> al_cdr(al_cdr(al_cdr(F)))
    end,
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xat21_name_p(al_car(Hdr))) andalso
        maps:is_key(xat21_lc(al_car(Hdr)), Traits) andalso
        al_pairp(al_cdr(Hdr)))) of
        true -> nil;
        false ->
            Ia = xat21_impl_items(Its, #{}, nil),
            Effs = al_cdr(al_cdr(Hdr)),
            al_vec([
                xat21_lc(al_car(Hdr)),
                al_car(al_cdr(Hdr)),
                xat21_lc(al_car(al_cdr(Hdr))),
                Effs,
                al_car(Ia),
                al_cdr(Ia),
                (not al_truthy(Conc)),
                F,
                case (not al_truthy(xat21_pure_clause_p(Effs))) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xat21_defs_impure_p(al_cdr(Ia))
                end
            ])
    end.

%% Name and type parameters of a declaration header `Name` or `(Name a ...)`.
xat21_decl_hdr(H) ->
    case (is_list(H) andalso H =/= []) of
        true -> al_cons(al_car(H), xat21_hdr_tvs(al_cdr(H), nil));
        false -> [H]
    end.

%% Field types of struct fields (`(f T)` or a bare `f`, typed `any`).
xat21_field_tys(Fs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Fs)) andalso al_pairp(al_cdr(al_car(Fs)))) of
            true -> xat21_field_tys(al_cdr(Fs), al_cons(al_car(al_cdr(al_car(Fs))), Acc));
            false -> case al_truthy(xat21_name_p(al_car(Fs))) of
                true -> xat21_field_tys(al_cdr(Fs), al_cons(any, Acc));
                false -> xat21_field_tys(al_cdr(Fs), Acc)
            end
        end
    end.

%% Variant table of a `data` declaration: ctor-lc -> field types.
xat21_variants(Vs, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false -> case al_truthy(xat21_name_p(al_car(Vs))) of
            true -> xat21_variants(al_cdr(Vs), al_put(Acc, xat21_lc(al_car(Vs)), nil));
            false -> case (al_pairp(al_car(Vs)) andalso al_truthy(xat21_name_p(al_car(al_car(Vs))))) of
                true -> xat21_variants(
                    al_cdr(Vs),
                    al_put(Acc, xat21_lc(al_car(al_car(Vs))), xat21_field_tys(al_cdr(al_car(Vs)), nil))
                );
                false -> xat21_variants(al_cdr(Vs), Acc)
            end
        end
    end.

%% Candidate maker names of a struct: `make-S`, plus `<q>/make-<s>` and `<q>__make-<s>` at every qualifier split,
%% covering both module flatteners (`m/S` in alien-lean, `m__S` in alien-verify). A user def of the same name wins in
%% `xat21-tyof-call`, so a candidate never overrides a declared return type.
% -spec xat21_maker_names(string(), integer(), any()) -> any().
xat21_maker_names(Nlc, I, Acc) ->
    case (I >= al_len(Nlc)) of
        true -> Acc;
        false -> case (al_at(Nlc, I) =:= 47) of
            true -> xat21_maker_names(
                Nlc,
                al_wrap((I + 1)),
                al_cons((al_sub(Nlc, 0, al_wrap((I + 1))) ++ "make-" ++ al_sub(Nlc, al_wrap((I + 1)), al_len(Nlc))), Acc)
            );
            false -> case (al_truthy(string_eq_at(Nlc, I, "__")) andalso (I > 0) andalso (al_wrap((I + 2)) < al_len(Nlc))) of
                true -> xat21_maker_names(
                    Nlc,
                    al_wrap((I + 1)),
                    al_cons((al_sub(Nlc, 0, al_wrap((I + 2))) ++ "make-" ++ al_sub(Nlc, al_wrap((I + 2)), al_len(Nlc))), Acc)
                );
                false -> xat21_maker_names(Nlc, al_wrap((I + 1)), Acc)
            end
        end
    end.

%% Register maker candidates.
xat21_add_makers(Ns, Nlc, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false -> xat21_add_makers(al_cdr(Ns), Nlc, al_put(Acc, al_car(Ns), Nlc))
    end.

%% Index of the last `/` in a string, or -1.
% -spec xat21_last_slash(string(), integer(), integer()) -> integer().
xat21_last_slash(S, I, Last) ->
    case (I >= al_len(S)) of
        true -> Last;
        false -> case (al_at(S, I) =:= 47) of
            true -> xat21_last_slash(S, al_wrap((I + 1)), I);
            false -> xat21_last_slash(S, al_wrap((I + 1)), Last)
        end
    end.

%% Fresh empty declaration table:
%% 0 traits, 1 impls (list), 2 structs, 3 datas, 4 aliases, 5 defs, 6 makers, 7 ctors, 8 method->trait,
%% 9 nominal aliases (Wave-T21 newtypes over a scalar, kept as their own type keys).
xat21_empty_st() ->
    al_vec([#{}, nil, #{}, #{}, #{}, #{}, #{}, #{}, #{}, #{}]).

%% Register one trait and its method names.
xat21_add_trait(St, F) ->
    Tr = xat21_parse_trait(F),
    Tlc = xat21_lc(al_at(Tr, 0)),
    al_put(al_put(St, 0, al_put(al_at(St, 0), Tlc, Tr)), 8, xat21_add_mnames(al_at(Tr, 4), Tlc, al_at(St, 8))).

%% Map each method name of a trait to the trait.
xat21_add_mnames(Ms, Tlc, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> xat21_add_mnames(al_cdr(Ms), Tlc, al_put(Acc, xat21_lc(al_at(al_car(Ms), 0)), Tlc))
    end.

%% Register one struct, data or alias declaration.
xat21_add_type(St, F) ->
    Hd = xat21_decl_hdr(al_nth(1, F)),
    Nlc = xat21_lc(al_car(Hd)),
    case (al_truthy(xat21_is(al_car(F), "struct")) orelse al_truthy(xat21_is(al_car(F), "defstruct"))) of
        true -> al_put(al_put(St, 2, al_put(al_at(St, 2), Nlc, al_vec([al_car(Hd), al_cdr(Hd), xat21_field_tys(al_cdr(al_cdr(F)), nil)]))), 6, xat21_add_makers(xat21_maker_names(Nlc, 0, [("make-" ++ Nlc)]), Nlc, al_at(St, 6)));
        false -> case al_truthy(xat21_is(al_car(F), "data")) of
            true -> Vm = xat21_variants(al_cdr(al_cdr(F)), #{}),
            al_put(al_put(St, 3, al_put(al_at(St, 3), Nlc, al_vec([al_car(Hd), al_cdr(Hd), Vm]))), 7, xat21_add_ctors(maps:keys(Vm), Nlc, al_at(St, 7)));
            false -> al_put(St, 4, al_put(al_at(St, 4), Nlc, al_vec([al_car(Hd), al_cdr(Hd), al_nth(2, F)])))
        end
    end.

%% Map every constructor of a data type to the type.
xat21_add_ctors(Ks, Nlc, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xat21_add_ctors(al_cdr(Ks), Nlc, al_put(Acc, al_car(Ks), Nlc))
    end.

%% Register one top-level def: `(vec name tvars params ret)`.
xat21_add_def(St, F) ->
    Sd = xat21_split_def(F),
    Tvs = case al_pairp(al_nth(1, F)) of
        true -> xat21_hdr_tvs(al_cdr(al_nth(1, F)), nil);
        false -> nil
    end,
    case al_truthy(xat21_name_p(al_at(Sd, 0))) of
        true -> al_put(St, 5, al_put(al_at(St, 5), xat21_lc(al_at(Sd, 0)), al_vec([al_at(Sd, 0), Tvs, al_at(Sd, 1), al_at(Sd, 2)])));
        false -> St
    end.

%% First pass: traits and types (impls need the trait table).
xat21_collect_a(Forms, St) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> St;
        false ->
            F = al_car(Forms),
            xat21_collect_a(
                al_cdr(Forms),
                case (not ((is_list(F) andalso F =/= []) andalso al_truthy(xat21_plist_p(F)) andalso al_pairp(al_cdr(F)))) of
                    true -> St;
                    false -> case (al_truthy(xat21_is(al_car(F), "trait")) andalso
                        al_pairp(al_nth(1, F)) andalso
                        al_truthy(xat21_name_p(al_car(al_nth(1, F))))) of
                        true -> xat21_add_trait(St, F);
                        false -> case (al_truthy(xat21_is(al_car(F), "struct")) orelse
                            al_truthy(xat21_is(al_car(F), "defstruct")) orelse
                            al_truthy(xat21_is(al_car(F), "data")) orelse
                            (al_truthy(xat21_is(al_car(F), "type")) andalso (xat21_plen(F) =:= 3))) of
                            true -> xat21_add_type(St, F);
                            false -> case al_truthy(xat21_def_head_p(al_car(F))) of
                                true -> xat21_add_def(St, F);
                                false -> St
                            end
                        end
                    end
                end
            )
    end.

%% Second pass: impls.
xat21_collect_b(Forms, St) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_put(St, 1, lists:reverse(al_at(St, 1)));
        false ->
            F = al_car(Forms),
            Ir = case al_truthy(xat21_form_p(F, "impl")) of
                true -> xat21_parse_impl(F, al_at(St, 0));
                false -> nil
            end,
            xat21_collect_b(
                al_cdr(Forms),
                case (Ir =:= nil orelse Ir =:= []) of
                    true -> St;
                    false -> al_put(St, 1, al_cons(Ir, al_at(St, 1)))
                end
            )
    end.

%% Declaration table of a flattened program.
xat21_collect(Forms) ->
    xat21_collect_nt(Forms, #{}).

%% Declaration table of a flattened program whose 0-arity aliases named in `nts` are nominal newtypes: they keep
%% their own type key (never expanded to the base) and count as ground, so dispatch matches the compiler's.
xat21_collect_nt(Forms, Nts) ->
    xat21_collect_b(Forms, xat21_collect_a(Forms, al_put(xat21_empty_st(), 9, Nts))).

%% Base of an inline-refined spelling: `(T pred)` and `(T b pred ...)` read as `T`; anything else unchanged.
xat21_unrefine(Ty) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xat21_plist_p(Ty)) andalso
        al_truthy(xat21_name_p(al_car(Ty))) andalso
        al_pairp(al_cdr(Ty)))) of
        true -> Ty;
        false -> case ((xat21_plen(Ty) =:= 2) andalso
            al_pairp(al_car(al_cdr(Ty))) andalso
            al_truthy(xat21_name_p(al_car(al_car(al_cdr(Ty))))) andalso
            (not al_truthy(xat21_type_head_p(al_car(al_car(al_cdr(Ty))))))) of
            true -> al_car(Ty);
            false -> case ((xat21_plen(Ty) >= 3) andalso
                al_truthy(xat21_name_p(al_car(al_cdr(Ty)))) andalso
                al_pairp(al_nth(2, Ty))) of
                true -> al_car(Ty);
                false -> Ty
            end
        end
    end.

%% Container and type-constructor heads, which never start a refinement.
% -spec xat21_type_head_p(any()) -> boolean().
xat21_type_head_p(H) ->
    S = xat21_lc(H),
    ((S =:= "list") orelse
        (S =:= "vec") orelse
        (S =:= "map") orelse
        (S =:= "pvec") orelse
        (S =:= "set") orelse
        (S =:= "?") orelse
        (S =:= "or") orelse
        (S =:= "fn") orelse
        (S =:= "dyn") orelse
        (S =:= "record") orelse
        (S =:= "tuple") orelse
        (S =:= "values") orelse
        (S =:= "pair") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f64-vec") orelse
        (S =:= "u8-vec") orelse
        (S =:= "and")).

%% Normalize a type: expand 0-arity aliases (refined aliases to their base), recursively, with bounded fuel.
% -spec xat21_norm_ty(any(), any(), integer()) -> any().
xat21_norm_ty(Ty, St, Fuel) ->
    case (Fuel =< 0) of
        true -> Ty;
        false -> case al_truthy(xat21_name_p(Ty)) of
            true -> A = al_map_get_or(al_at(St, 4), xat21_lc(Ty), nil),
            case ((not (A =:= nil orelse A =:= [])) andalso
                al_null(al_at(A, 1)) andalso
                (not maps:is_key(xat21_lc(Ty), al_at(St, 9)))) of
                true -> xat21_norm_ty(xat21_unrefine(al_at(A, 2)), St, al_wrap((Fuel - 1)));
                false -> Ty
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                al_truthy(xat21_plist_p(Ty)) andalso
                al_truthy(xat21_name_p(al_car(Ty))) andalso
                maps:is_key(xat21_lc(al_car(Ty)), al_at(St, 4)) andalso
                (not al_null(al_at(maps:get(xat21_lc(al_car(Ty)), al_at(St, 4), nil), 1)))) of
                true -> A_1 = maps:get(xat21_lc(al_car(Ty)), al_at(St, 4), nil),
                xat21_norm_ty(
                    xat21_subst_ty(xat21_unrefine(al_at(A_1, 2)), xat21_zip_sm(al_at(A_1, 1), al_cdr(Ty), #{})),
                    St,
                    al_wrap((Fuel - 1))
                );
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                    al_truthy(xat21_plist_p(Ty)) andalso
                    (not al_truthy(xat21_is(al_car(Ty), "dyn")))) of
                    true -> xat21_norm_list(Ty, St, al_wrap((Fuel - 1)), nil);
                    false -> Ty
                end
            end
        end
    end.

%% Normalize every element of a type list.
% -spec xat21_norm_list(any(), any(), integer(), any()) -> any().
xat21_norm_list(Xs, St, Fuel, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xat21_norm_list(al_cdr(Xs), St, Fuel, al_cons(xat21_norm_ty(al_car(Xs), St, Fuel), Acc))
    end.

%% Canonical key of a type after alias normalization.
% -spec xat21_ty_key(any(), any()) -> string().
xat21_ty_key(Ty, St) ->
    xat21_lc(xat21_norm_ty(Ty, St, 16)).

%% First symbol of a type that is a type variable in `tvs` (a map of lowercased names), or nil.
xat21_ty_tvar(Ty, Tvs) ->
    case al_truthy(xat21_name_p(Ty)) of
        true -> case maps:is_key(xat21_lc(Ty), Tvs) of
            true -> xat21_lc(Ty);
            false -> nil
        end;
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> A = xat21_ty_tvar(al_car(Ty), Tvs),
            case (A =:= nil orelse A =:= []) of
                true -> xat21_ty_tvar(al_cdr(Ty), Tvs);
                false -> A
            end;
            false -> nil
        end
    end.

%% Map of a list of lowercased names.
xat21_set_of(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xat21_set_of(al_cdr(Xs), al_put(Acc, al_car(Xs), true))
    end.

%% Substitute type variables (lowercased keys of `sm`) in a type.
xat21_subst_ty(Ty, Sm) ->
    case al_truthy(xat21_name_p(Ty)) of
        true -> al_map_get_or(Sm, xat21_lc(Ty), Ty);
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> al_cons(xat21_subst_ty(al_car(Ty), Sm), xat21_subst_ty(al_cdr(Ty), Sm));
            false -> Ty
        end
    end.

%% Zip type parameters with arguments into a substitution map.
xat21_zip_sm(Ps, As, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (not (is_list(As) andalso As =/= []))) of
        true -> Acc;
        false -> xat21_zip_sm(al_cdr(Ps), al_cdr(As), al_put(Acc, al_car(Ps), al_car(As)))
    end.

%% D5 scan: the first of "dyn", "fn" or "any" a packed type mentions through its fields, elements, aliases and
%% nested declarations (bounded), or nil.
% -spec xat21_ty_bad(any(), any(), any(), integer()) -> any().
xat21_ty_bad(Ty, St, Seen, Fuel) ->
    case (Fuel =< 0) of
        true -> "any";
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> nil;
            false -> case al_truthy(xat21_name_p(Ty)) of
                true -> xat21_name_bad(xat21_lc(Ty), nil, St, Seen, Fuel);
                false -> case (not (is_list(Ty) andalso Ty =/= [])) of
                    true -> nil;
                    false -> case al_truthy(xat21_is(al_car(Ty), "dyn")) of
                        true -> "dyn";
                        false -> case al_truthy(xat21_is(al_car(Ty), "fn")) of
                            true -> "fn";
                            false -> case (al_truthy(xat21_name_p(al_car(Ty))) andalso
                                (maps:is_key(xat21_lc(al_car(Ty)), al_at(St, 2)) orelse
                                    maps:is_key(xat21_lc(al_car(Ty)), al_at(St, 3)) orelse
                                    maps:is_key(xat21_lc(al_car(Ty)), al_at(St, 4)))) of
                                true -> A = xat21_list_bad(al_cdr(Ty), St, Seen, Fuel),
                                case (A =:= nil orelse A =:= []) of
                                    true -> xat21_name_bad(xat21_lc(al_car(Ty)), al_cdr(Ty), St, Seen, Fuel);
                                    false -> A
                                end;
                                false -> xat21_list_bad(Ty, St, Seen, Fuel)
                            end
                        end
                    end
                end
            end
        end
    end.

%% D5 scan of a list of types.
% -spec xat21_list_bad(any(), any(), any(), integer()) -> any().
xat21_list_bad(Xs, St, Seen, Fuel) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> A = xat21_ty_bad(al_car(Xs), St, Seen, al_wrap((Fuel - 1))),
        case (A =:= nil orelse A =:= []) of
            true -> xat21_list_bad(al_cdr(Xs), St, Seen, Fuel);
            false -> A
        end
    end.

%% D5 scan of a declared name applied to `args`: struct fields, data variant fields and alias targets.
% -spec xat21_name_bad(string(), any(), any(), any(), integer()) -> any().
xat21_name_bad(Nlc, Args, St, Seen, Fuel) ->
    case (Nlc =:= "any") of
        true -> "any";
        false -> case (Nlc =:= "fn") of
            true -> "fn";
            false -> case maps:is_key(Nlc, Seen) of
                true -> nil;
                false -> case maps:is_key(Nlc, al_at(St, 2)) of
                    true -> S = maps:get(Nlc, al_at(St, 2), nil),
                    xat21_list_bad(
                        xat21_subst_ty(al_at(S, 2), xat21_zip_sm(al_at(S, 1), Args, #{})),
                        St,
                        al_put(Seen, Nlc, true),
                        al_wrap((Fuel - 1))
                    );
                    false -> case maps:is_key(Nlc, al_at(St, 3)) of
                        true -> D = maps:get(Nlc, al_at(St, 3), nil),
                        xat21_vars_bad(
                            maps:keys(al_at(D, 2)),
                            al_at(D, 2),
                            xat21_zip_sm(al_at(D, 1), Args, #{}),
                            St,
                            al_put(Seen, Nlc, true),
                            al_wrap((Fuel - 1))
                        );
                        false -> case maps:is_key(Nlc, al_at(St, 4)) of
                            true -> A = maps:get(Nlc, al_at(St, 4), nil),
                            xat21_ty_bad(
                                xat21_subst_ty(xat21_unrefine(al_at(A, 2)), xat21_zip_sm(al_at(A, 1), Args, #{})),
                                St,
                                al_put(Seen, Nlc, true),
                                al_wrap((Fuel - 1))
                            );
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% D5 scan of data variants.
% -spec xat21_vars_bad(any(), any(), any(), any(), any(), integer()) -> any().
xat21_vars_bad(Ks, Vm, Sm, St, Seen, Fuel) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            A = xat21_list_bad(xat21_subst_ty(maps:get(al_car(Ks), Vm, nil), Sm), St, Seen, Fuel),
            case (A =:= nil orelse A =:= []) of
                true -> xat21_vars_bad(al_cdr(Ks), Vm, Sm, St, Seen, Fuel);
                false -> A
            end
    end.

%% Supertrait closure of a trait in depth-first pre-order with first-visit de-duplication (Wave-T18 B8).
xat21_closure(Stk, St, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xat21_smem_p(al_car(Stk), Acc)) of
            true -> xat21_closure(al_cdr(Stk), St, Acc);
            false -> Tr = al_map_get_or(al_at(St, 0), al_car(Stk), nil),
            xat21_closure(
                xat21_app(
                    case (Tr =:= nil orelse Tr =:= []) of
                        true -> nil;
                        false -> al_at(Tr, 3)
                    end,
                    al_cdr(Stk)
                ),
                St,
                al_cons(al_car(Stk), Acc)
            )
        end
    end.

%% Associated-type names of a trait closure, in walk order.
xat21_closure_assocs(Tls, St, Acc) ->
    case (Tls =:= nil orelse Tls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tr = al_map_get_or(al_at(St, 0), al_car(Tls), nil),
            xat21_closure_assocs(
                al_cdr(Tls),
                St,
                case (Tr =:= nil orelse Tr =:= []) of
                    true -> Acc;
                    false -> xat21_app(lists:reverse(al_at(Tr, 5)), Acc)
                end
            )
    end.

%% Parse a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(vec trait-lc effects assoc-map)`.
xat21_spec(Spec) ->
    case (is_list(Spec) andalso Spec =/= []) of
        true ->
            al_vec([
                xat21_lc(al_car(Spec)),
                xat21_spec_effs(al_cdr(Spec), nil),
                xat21_spec_assocs(al_cdr(Spec), #{})
            ]);
        false -> al_vec([xat21_lc(Spec), nil, #{}])
    end.

%% Effect arguments of a dyn spec tail, one per effect parameter and kept raw: every tail element that is not an
%% associated-type binding `(= (A) T)`, so a nested effect list such as `((!fs))` is never dropped.
xat21_spec_effs(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xat21_is(al_car(al_car(Xs)), "="))) of
            true -> xat21_spec_effs(al_cdr(Xs), Acc);
            false -> xat21_spec_effs(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Concrete effect names the variance filter understands (`!pure` included).
% -spec xat21_known_effect_p(string()) -> boolean().
xat21_known_effect_p(S) ->
    ((S =:= "!pure") orelse
        (S =:= "!io") orelse
        (S =:= "!fs") orelse
        (S =:= "!fs-ro") orelse
        (S =:= "!fs-rw") orelse
        (S =:= "!net") orelse
        (S =:= "!exec") orelse
        (S =:= "!actors") orelse
        (S =:= "!jit") orelse
        (S =:= "!try") orelse
        (S =:= "!dyn") orelse
        (S =:= "!ffi")).

%% True when an effect argument is provably `!pure`: absent, or (nested lists of) `!pure` only. An effect variable,
%% an unknown name or any other shape is not provably pure, so the variance filter then excludes nothing.
% -spec xat21_provably_pure_p(any()) -> boolean().
xat21_provably_pure_p(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> true;
        false -> case al_truthy(xat21_name_p(X)) of
            true -> (xat21_lc(X) =:= "!pure");
            false -> case is_list(X) of
                true -> (X =:= "!pure");
                false -> case (is_list(X) andalso X =/= []) of
                    true -> case al_truthy(xat21_provably_pure_p(al_car(X))) of
                        true ->
                            xat21_provably_pure_p(al_cdr(X));
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when an impl effect argument names a concrete non-pure effect (anywhere in a nested list).
% -spec xat21_concrete_effect_p(any()) -> boolean().
xat21_concrete_effect_p(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> case al_truthy(xat21_name_p(X)) of
            true -> case al_truthy(xat21_known_effect_p(xat21_lc(X))) of
                true ->
                    (not (xat21_lc(X) =:= "!pure"));
                false -> nil
            end;
            false -> case (is_list(X) andalso X =/= []) of
                true -> case xat21_concrete_effect_p(al_car(X)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xat21_concrete_effect_p(al_cdr(X))
                end;
                false -> nil
            end
        end
    end.

%% Associated-type bindings `(= (A) Ty)` of a dyn spec tail.
xat21_spec_assocs(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Xs)) andalso
            al_truthy(xat21_is(al_car(al_car(Xs)), "=")) andalso
            (xat21_plen(al_car(Xs)) =:= 3)) of
            true -> A = al_nth(1, al_car(Xs)),
            xat21_spec_assocs(
                al_cdr(Xs),
                al_put(Acc, xat21_lc(
                    case (is_list(A) andalso A =/= []) of
                        true -> al_car(A);
                        false -> A
                    end
                ), al_nth(2, al_car(Xs)))
            );
            false -> xat21_spec_assocs(al_cdr(Xs), Acc)
        end
    end.

%% Canonical associated-type key of a binding map over a trait's closure assocs (declaration order).
% -spec xat21_akey(any(), any(), any(), string()) -> string().
xat21_akey(Names, Am, St, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xat21_akey(
                al_cdr(Names),
                Am,
                St,
                case maps:is_key(al_car(Names), Am) of
                    true -> (Acc ++ ";" ++ al_car(Names) ++ "=" ++ xat21_ty_key(maps:get(al_car(Names), Am, nil), St));
                    false -> Acc
                end
            )
    end.

%% Group key `trait|assocs` of a parsed spec.
% -spec xat21_gkey(any(), any()) -> string().
xat21_gkey(Sp, St) ->
    (al_at(Sp, 0) ++ "|" ++ xat21_akey(
    xat21_closure_assocs(xat21_closure([al_at(Sp, 0)], St, nil), St, nil),
    al_at(Sp, 2),
    St,
    ""
)).

%% Bind one name to a type (nil = unknown) in a scope map.
xat21_env_bind(Env, Nm, Ty) ->
    case al_truthy(xat21_name_p(Nm)) of
        true -> al_put(Env, xat21_lc(Nm), [Ty]);
        false -> Env
    end.

%% Type stored for a declared parameter or binder type: a `(vec 'tp a)` marker for a type variable in scope.
xat21_decl_ty(Ty, Tvs) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> case (al_truthy(xat21_name_p(Ty)) andalso maps:is_key(xat21_lc(Ty), Tvs)) of
            true -> al_vec([tp, xat21_lc(Ty)]);
            false -> xat21_unrefine(Ty)
        end
    end.

%% Scope of a parameter list.
xat21_param_env(Ps, Env, Tvs) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false -> P = xat21_param(al_car(Ps)),
        xat21_param_env(al_cdr(Ps), xat21_env_bind(Env, al_car(P), xat21_decl_ty(al_cdr(P), Tvs)), Tvs)
    end.

%% Forget every variable a `match` pattern binds, typing `(: v T)` binders with `T` and skipping constructor heads.
xat21_pat_env(Pat, Env, Tvs, St) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xat21_is(al_car(Pat), ":")) andalso
        (xat21_plen(Pat) =:= 3) andalso
        al_truthy(xat21_name_p(al_nth(1, Pat)))) of
        true -> xat21_env_bind(Env, al_nth(1, Pat), xat21_decl_ty(al_nth(2, Pat), Tvs));
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso al_truthy(xat21_is(al_car(Pat), "quote"))) of
            true -> Env;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso al_truthy(xat21_name_p(al_car(Pat)))) of
                true -> xat21_pat_list_env(al_cdr(Pat), Env, Tvs, St);
                false -> case (is_list(Pat) andalso Pat =/= []) of
                    true -> xat21_pat_env(al_cdr(Pat), xat21_pat_env(al_car(Pat), Env, Tvs, St), Tvs, St);
                    false -> case (al_truthy(xat21_name_p(Pat)) andalso
                        (not (xat21_lc(Pat) =:= "_")) andalso
                        (not maps:is_key(xat21_lc(Pat), al_at(St, 7)))) of
                        true -> xat21_env_bind(Env, Pat, nil);
                        false -> Env
                    end
                end
            end
        end
    end.

%% Bind variables across sub-patterns of a compound `match` pattern.
xat21_pat_list_env(Ps, Env, Tvs, St) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false -> xat21_pat_list_env(al_cdr(Ps), xat21_pat_env(al_car(Ps), Env, Tvs, St), Tvs, St)
    end.

%% Bind every name of an `mv-let` / `bind` binder list (with optional `(: v T)` or `(v T)` annotations).
xat21_vars_env(Vs, Env, Tvs) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Env;
        false -> case (al_pairp(al_car(Vs)) andalso
            al_truthy(xat21_is(al_car(al_car(Vs)), ":")) andalso
            (xat21_plen(al_car(Vs)) =:= 3) andalso
            al_truthy(xat21_name_p(al_nth(1, al_car(Vs))))) of
            true -> xat21_vars_env(
                al_cdr(Vs),
                xat21_env_bind(Env, al_nth(1, al_car(Vs)), xat21_decl_ty(al_nth(2, al_car(Vs)), Tvs)),
                Tvs
            );
            false -> case (al_pairp(al_car(Vs)) andalso
                al_truthy(xat21_name_p(al_car(al_car(Vs)))) andalso
                al_pairp(al_cdr(al_car(Vs)))) of
                true -> xat21_vars_env(
                    al_cdr(Vs),
                    xat21_env_bind(Env, al_car(al_car(Vs)), xat21_decl_ty(al_car(al_cdr(al_car(Vs))), Tvs)),
                    Tvs
                );
                false -> case al_truthy(xat21_name_p(al_car(Vs))) of
                    true -> xat21_vars_env(al_cdr(Vs), xat21_env_bind(Env, al_car(Vs), nil), Tvs);
                    false -> xat21_vars_env(al_cdr(Vs), Env, Tvs)
                end
            end
        end
    end.

%% Element type of a `(list T)`, `(vec T)` or `(pvec T)` type, or nil.
xat21_elem_ty(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        (xat21_plen(Ty) =:= 2) andalso
        (al_truthy(xat21_is(al_car(Ty), "list")) orelse
            al_truthy(xat21_is(al_car(Ty), "vec")) orelse
            al_truthy(xat21_is(al_car(Ty), "pvec")))) of
        true -> al_car(al_cdr(Ty));
        false -> nil
    end.

%% Infer type parameters of a generic constructor from argument types: `(S T1 ...)`, or a `(vec 'tp a)` marker
%% naming the first parameter left unresolved.
xat21_gen_app(Nm, Tps, Ftys, Args, Env, Cx) ->
    Sm = xat21_infer_tps(Ftys, Args, Env, Cx, #{}),
    xat21_gen_app_loop(Nm, Tps, Sm, nil).

%% Build the instance type or the unresolved marker.
xat21_gen_app_loop(Nm, Tps, Sm, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> al_cons(Nm, lists:reverse(Acc));
        false -> case maps:is_key(al_car(Tps), Sm) of
            true -> xat21_gen_app_loop(Nm, al_cdr(Tps), Sm, al_cons(maps:get(al_car(Tps), Sm, nil), Acc));
            false -> al_vec(['tp-unres', al_car(Tps)])
        end
    end.

%% Bind a field type that is exactly a type parameter to the argument's concrete type.
xat21_infer_tps(Ftys, Args, Env, Cx, Sm) ->
    case ((not (is_list(Ftys) andalso Ftys =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Sm;
        false ->
            At1 = xat21_tyof(al_car(Args), Env, Cx),
            xat21_infer_tps(
                al_cdr(Ftys),
                al_cdr(Args),
                Env,
                Cx,
                case (al_truthy(xat21_name_p(al_car(Ftys))) andalso
                    (not (At1 =:= nil orelse At1 =:= [])) andalso
                    (not (is_tuple(At1) andalso element(1, At1) =:= al_vec)) andalso
                    (not maps:is_key(xat21_lc(al_car(Ftys)), Sm))) of
                    true -> al_put(Sm, xat21_lc(al_car(Ftys)), At1);
                    false -> Sm
                end
            )
    end.

%% Static type of an expression, nil when unknown, or a `(vec 'tp a)` marker for a type variable.
xat21_tyof(E, Env, Cx) ->
    St = al_at(Cx, 0),
    case al_truthy(integerp(E)) of
        true -> i64;
        false -> case is_list(E) of
            true -> str;
            false -> case (E =:= true) of
                true -> bool;
                false -> case al_truthy(xat21_name_p(E)) of
                    true -> B = al_map_get_or(Env, xat21_lc(E), nil),
                    case (not (B =:= nil orelse B =:= [])) of
                        true -> al_car(B);
                        false -> case maps:is_key(xat21_lc(E), al_at(St, 7)) of
                            true -> xat21_ctor_ty(xat21_lc(E), nil, Env, Cx);
                            false -> nil
                        end
                    end;
                    false -> case (not ((is_list(E) andalso E =/= []) andalso
                        al_truthy(xat21_plist_p(E)) andalso
                        al_truthy(xat21_name_p(al_car(E))))) of
                        true -> nil;
                        false -> xat21_tyof_call(E, Env, Cx)
                    end
                end
            end
        end
    end.

%% Static type of a call form (see `xat21-tyof`).
xat21_tyof_call(E, Env, Cx) ->
    St = al_at(Cx, 0),
    H = xat21_lc(al_car(E)),
    Lhs = case al_truthy(xat21_special_head_p(al_car(E))) of
        true -> nil;
        false -> al_map_get_or(Env, H, nil)
    end,
    case (not (Lhs =:= nil orelse Lhs =:= [])) of
        true -> nil;
        false -> case ((H =:= "pack-dyn") andalso al_pairp(al_cdr(E))) of
            true -> [dyn, al_car(al_cdr(E))];
            false -> case maps:is_key(H, al_at(St, 5)) of
                true -> D = maps:get(H, al_at(St, 5), nil),
                case (al_null(al_at(D, 3)) orelse
                    (not al_null(xat21_ty_tvar(al_at(D, 3), xat21_set_of(al_at(D, 1), #{}))))) of
                    true -> nil;
                    false -> xat21_unrefine(al_at(D, 3))
                end;
                false -> case maps:is_key(H, al_at(St, 6)) of
                    true -> S = maps:get(maps:get(H, al_at(St, 6), nil), al_at(St, 2), nil),
                    case al_null(al_at(S, 1)) of
                        true -> al_at(S, 0);
                        false -> xat21_gen_app(al_at(S, 0), al_at(S, 1), al_at(S, 2), al_cdr(E), Env, Cx)
                    end;
                    false -> case maps:is_key(H, al_at(St, 7)) of
                        true -> xat21_ctor_ty(H, al_cdr(E), Env, Cx);
                        false -> case ((H =:= "car") orelse (H =:= "first")) of
                            true -> xat21_elem_ty(xat21_tyof(al_nth(1, E), Env, Cx));
                            false -> case (H =:= "nth") of
                                true -> xat21_elem_ty(xat21_tyof(al_nth(2, E), Env, Cx));
                                false -> case (H =:= "cdr") of
                                    true -> T1 = xat21_tyof(al_nth(1, E), Env, Cx),
                                    case al_null(xat21_elem_ty(T1)) of
                                        true -> nil;
                                        false -> T1
                                    end;
                                    false -> case (H =:= "progn") of
                                        true -> xat21_tyof(xat21_last(al_cdr(E)), Env, Cx);
                                        false -> case (((H =:= "let") orelse (H =:= "let*")) andalso al_pairp(al_cdr(E))) of
                                            true -> xat21_tyof(
                                                xat21_last(al_cdr(al_cdr(E))),
                                                al_car(xat21_binds_env(al_car(al_cdr(E)), Env, Cx, (H =:= "let*"), nil)),
                                                Cx
                                            );
                                            false -> case ((H =:= "if") andalso (xat21_plen(E) =:= 4)) of
                                                true -> A = xat21_tyof(al_nth(2, E), Env, Cx),
                                                B = xat21_tyof(al_nth(3, E), Env, Cx),
                                                case ((not (A =:= nil orelse A =:= [])) andalso
                                                    (not (is_tuple(A) andalso element(1, A) =:= al_vec)) andalso
                                                    (not (B =:= nil orelse B =:= [])) andalso
                                                    (xat21_ty_key(A, St) =:= xat21_ty_key(B, St))) of
                                                    true -> A;
                                                    false -> nil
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
    end.

%% Last element of a proper list.
xat21_last(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> xat21_last(al_cdr(Xs))
        end
    end.

%% Type of a data constructor application (generic data types infer their parameters).
% -spec xat21_ctor_ty(string(), any(), any(), any()) -> any().
xat21_ctor_ty(Clc, Args, Env, Cx) ->
    St = al_at(Cx, 0),
    D = maps:get(maps:get(Clc, al_at(St, 7), nil), al_at(St, 3), nil),
    case al_null(al_at(D, 1)) of
        true -> al_at(D, 0);
        false -> xat21_gen_app(al_at(D, 0), al_at(D, 1), maps:get(Clc, al_at(D, 2), nil), Args, Env, Cx)
    end.

%% Extend a scope with `let` bindings; `seq` threads earlier binders into later initializers (`let*`).
%% Returns `(cons env' inner-env-for-inits)` where the second is unused by callers that walk separately.
xat21_binds_env(Bs, Env, Cx, Seq, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> [xat21_bind_all(lists:reverse(Acc), Env)];
        false ->
            B = al_car(Bs),
            Nm = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B))) of
                true -> al_car(al_car(B));
                false -> case (is_list(B) andalso B =/= []) of
                    true -> al_car(B);
                    false -> B
                end
            end,
            Dty = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B)) andalso al_pairp(al_cdr(al_car(B)))) of
                true -> al_car(al_cdr(al_car(B)));
                false -> nil
            end,
            SrcEnv = case al_truthy(Seq) of
                true -> xat21_bind_all(lists:reverse(Acc), Env);
                false -> Env
            end,
            Ty = case (Dty =:= nil orelse Dty =:= []) of
                true ->
                    case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                        true -> xat21_tyof(al_nth(1, B), SrcEnv, Cx);
                        false -> nil
                    end;
                false -> xat21_decl_ty(Dty, al_at(Cx, 2))
            end,
            xat21_binds_env(al_cdr(Bs), Env, Cx, Seq, al_cons(al_cons(Nm, Ty), Acc))
    end.

%% Apply `(name . type)` pairs to a scope in order.
xat21_bind_all(Ps, Env) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Env;
        false -> xat21_bind_all(al_cdr(Ps), xat21_env_bind(Env, al_car(al_car(Ps)), al_cdr(al_car(Ps))))
    end.

%% Walk a list of expressions under one scope.
xat21_walk_list(Es, Env, Cx, Acc, Out) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(lists:reverse(Out), Acc);
        false -> case (not (is_list(Es) andalso Es =/= [])) of
            true -> al_cons(xat21_app(lists:reverse(Out), Es), Acc);
            false -> R = xat21_walk(al_car(Es), Env, Cx, Acc),
            xat21_walk_list(al_cdr(Es), Env, Cx, al_cdr(R), al_cons(al_car(R), Out))
        end
    end.

%% Walk `let` / `let*` / `par-let`: initializers in the outer (or threaded) scope, bodies in the extended one.
xat21_walk_let(E, Env, Cx, Acc) ->
    Seq = xat21_is(al_car(E), "let*"),
    Be = xat21_binds_env(al_car(al_cdr(E)), Env, Cx, Seq, nil),
    Ri = xat21_walk_binds(al_car(al_cdr(E)), Env, Cx, Acc, Seq, nil),
    Rb = xat21_walk_list(al_cdr(al_cdr(E)), al_car(Be), Cx, al_cdr(Ri), nil),
    al_cons([al_car(E) | al_cons(al_car(Ri), al_car(Rb))], al_cdr(Rb)).

%% Walk binding initializers, threading the scope for `let*`.
xat21_walk_binds(Bs, Env, Cx, Acc, Seq, Out) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> al_cons(lists:reverse(Out), Acc);
        false ->
            B = al_car(Bs),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true ->
                    R = xat21_walk(al_nth(1, B), Env, Cx, Acc),
                    Env2 = case al_truthy(Seq) of
                        true -> al_car(xat21_binds_env([B], Env, Cx, nil, nil));
                        false -> Env
                    end,
                    xat21_walk_binds(
                        al_cdr(Bs),
                        Env2,
                        Cx,
                        al_cdr(R),
                        Seq,
                        al_cons([al_car(B) | al_cons(al_car(R), al_cdr(al_cdr(B)))], Out)
                    );
                false -> xat21_walk_binds(al_cdr(Bs), Env, Cx, Acc, Seq, al_cons(B, Out))
            end
    end.

%% Walk `mv-let` / `bind`: `(head (vars) init body...)`, vars unknown-typed in the body.
xat21_walk_mv(E, Env, Cx, Acc) ->
    Ri = xat21_walk(al_nth(2, E), Env, Cx, Acc),
    Env2 = xat21_vars_env(al_nth(1, E), Env, al_at(Cx, 2)),
    Rb = xat21_walk_list(al_cdr(al_cdr(al_cdr(E))), Env2, Cx, al_cdr(Ri), nil),
    al_cons([al_car(E) | [al_nth(1, E) | al_cons(al_car(Ri), al_car(Rb))]], al_cdr(Rb)).

%% Walk `lambda`: typed or untyped parameters shadow the enclosing scope.
xat21_walk_lambda(E, Env, Cx, Acc) ->
    Penv = xat21_param_env(al_car(al_cdr(E)), Env, al_at(Cx, 2)),
    Rp = xat21_walk_params(al_car(al_cdr(E)), Penv, Cx, Acc, nil),
    Rb = xat21_walk_list(al_cdr(al_cdr(E)), Penv, Cx, al_cdr(Rp), nil),
    al_cons([al_car(E) | al_cons(al_car(Rp), al_car(Rb))], al_cdr(Rb)).

%% Walk the predicates of `(x T pred ...)` parameter specs (code under the parameter scope: a pack site may hide in
%% a parameter refinement), keeping names and types as written.
xat21_walk_params(Ps, Env, Cx, Acc, Out) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(xat21_app(lists:reverse(Out), Ps), Acc);
        false -> case (al_pairp(al_car(Ps)) andalso
            al_truthy(xat21_plist_p(al_car(Ps))) andalso
            (xat21_plen(al_car(Ps)) >= 3)) of
            true -> R = xat21_walk_list(al_cdr(al_cdr(al_car(Ps))), Env, Cx, Acc, nil),
            xat21_walk_params(
                al_cdr(Ps),
                Env,
                Cx,
                al_cdr(R),
                al_cons([al_car(al_car(Ps)) | al_cons(al_car(al_cdr(al_car(Ps))), al_car(R))], Out)
            );
            false -> xat21_walk_params(al_cdr(Ps), Env, Cx, Acc, al_cons(al_car(Ps), Out))
        end
    end.

%% Walk `match`-family clauses: pattern variables shadow; `(: v T)` binders carry `T`.
xat21_walk_clauses(Cs, Env, Cx, Acc, Out) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> al_cons(lists:reverse(Out), Acc);
        false -> case (not (al_pairp(al_car(Cs)) andalso al_truthy(xat21_plist_p(al_car(Cs))))) of
            true -> xat21_walk_clauses(al_cdr(Cs), Env, Cx, Acc, al_cons(al_car(Cs), Out));
            false -> Rb = xat21_walk_list(
                al_cdr(al_car(Cs)),
                xat21_pat_env(al_car(al_car(Cs)), Env, al_at(Cx, 2), al_at(Cx, 0)),
                Cx,
                Acc,
                nil
            ),
            xat21_walk_clauses(
                al_cdr(Cs),
                Env,
                Cx,
                al_cdr(Rb),
                al_cons(al_cons(al_car(al_car(Cs)), al_car(Rb)), Out)
            )
        end
    end.

%% Walk `case` clauses: keys are data, bodies are code.
xat21_walk_case(Cs, Env, Cx, Acc, Out) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> al_cons(lists:reverse(Out), Acc);
        false -> case (not al_pairp(al_car(Cs))) of
            true -> xat21_walk_case(al_cdr(Cs), Env, Cx, Acc, al_cons(al_car(Cs), Out));
            false -> Rb = xat21_walk_list(al_cdr(al_car(Cs)), Env, Cx, Acc, nil),
            xat21_walk_case(
                al_cdr(Cs),
                Env,
                Cx,
                al_cdr(Rb),
                al_cons(al_cons(al_car(al_car(Cs)), al_car(Rb)), Out)
            )
        end
    end.

%% Add a site or factor record to the accumulator.
xat21_acc_site(Acc, S) ->
    al_vec([al_cons(S, al_at(Acc, 0)), al_at(Acc, 1)]).

xat21_acc_factor(Acc, F) ->
    al_vec([al_at(Acc, 0), al_cons(F, al_at(Acc, 1))]).

%% Walk one expression.
xat21_walk(E, Env, Cx, Acc) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xat21_plist_p(E)))) of
        true -> al_cons(E, Acc);
        false -> case (not al_truthy(xat21_name_p(al_car(E)))) of
            true -> xat21_walk_list(E, Env, Cx, Acc, nil);
            false -> case al_truthy(xat21_special_head_p(al_car(E))) of
                true -> xat21_walk_form(E, Env, Cx, Acc);
                false -> case maps:is_key(xat21_lc(al_car(E)), Env) of
                    true -> xat21_walk_list(E, Env, Cx, Acc, nil);
                    false -> xat21_walk_form(E, Env, Cx, Acc)
                end
            end
        end
    end.

%% Special forms the compiler keeps special even when a local binder takes their name (a parameter named `let` or
%% `pack-dyn` does not turn `(let ...)` or `(pack-dyn ...)` into a call), so the walk never lets a binder shadow them.
% -spec xat21_special_head_p(any()) -> boolean().
xat21_special_head_p(H) ->
    S = xat21_lc(H),
    ((S =:= "quote") orelse
        (S =:= "pack-dyn") orelse
        (S =:= "let") orelse
        (S =:= "let*") orelse
        (S =:= "par-let") orelse
        (S =:= "mv-let") orelse
        (S =:= "bind") orelse
        (S =:= "lambda") orelse
        (S =:= "match") orelse
        (S =:= "recv-match") orelse
        (S =:= "case") orelse
        (S =:= "progn") orelse
        (S =:= "if") orelse
        (S =:= "cond") orelse
        (S =:= "and") orelse
        (S =:= "or")).

%% Walk a form headed by a symbol that is not a local binder.
xat21_walk_form(E, Env, Cx, Acc) ->
    H = xat21_lc(al_car(E)),
    case (H =:= "quote") of
        true -> al_cons(E, Acc);
        false -> case ((H =:= "pack-dyn") andalso (xat21_plen(E) =:= 3)) of
            true -> xat21_walk_pack(E, Env, Cx, Acc);
            false -> case (((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) andalso
                (xat21_plen(E) >= 2) andalso
                al_truthy(xat21_plist_p(al_car(al_cdr(E))))) of
                true -> xat21_walk_let(E, Env, Cx, Acc);
                false -> case (((H =:= "mv-let") orelse (H =:= "bind")) andalso (xat21_plen(E) >= 3)) of
                    true -> xat21_walk_mv(E, Env, Cx, Acc);
                    false -> case ((H =:= "lambda") andalso (xat21_plen(E) >= 2)) of
                        true -> xat21_walk_lambda(E, Env, Cx, Acc);
                        false -> case (((H =:= "match") orelse (H =:= "recv-match")) andalso (xat21_plen(E) >= 2)) of
                            true -> Rs = xat21_walk(al_car(al_cdr(E)), Env, Cx, Acc),
                            Rc = xat21_walk_clauses(al_cdr(al_cdr(E)), Env, Cx, al_cdr(Rs), nil),
                            al_cons([al_car(E) | al_cons(al_car(Rs), al_car(Rc))], al_cdr(Rc));
                            false -> case ((H =:= "case") andalso (xat21_plen(E) >= 2)) of
                                true -> Rs_1 = xat21_walk(al_car(al_cdr(E)), Env, Cx, Acc),
                                Rc_1 = xat21_walk_case(al_cdr(al_cdr(E)), Env, Cx, al_cdr(Rs_1), nil),
                                al_cons([al_car(E) | al_cons(al_car(Rs_1), al_car(Rc_1))], al_cdr(Rc_1));
                                false -> case (maps:is_key(H, al_at(al_at(Cx, 0), 8)) andalso al_pairp(al_cdr(E))) of
                                    true -> R = xat21_walk_list(
                                        al_cdr(E),
                                        Env,
                                        Cx,
                                        xat21_acc_factor(
                                            Acc,
                                            al_vec([
                                                al_at(Cx, 1),
                                                maps:get(H, al_at(al_at(Cx, 0), 8), nil),
                                                xat21_tyof(al_car(al_cdr(E)), Env, Cx)
                                            ])
                                        ),
                                        nil
                                    ),
                                    al_cons(al_cons(al_car(E), al_car(R)), al_cdr(R));
                                    false -> R_1 = xat21_walk_list(al_cdr(E), Env, Cx, Acc, nil),
                                    al_cons(al_cons(al_car(E), al_car(R_1)), al_cdr(R_1))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Resolve one pack site: its group, kind (`conc` or `tparam`), concrete type key or type variable, or a
%% D1/D2/D5 diagnostic, and rewrite it through the table when the group is generated.
xat21_walk_pack(E, Env, Cx, Acc) ->
    St = al_at(Cx, 0),
    Rx = xat21_walk(al_nth(2, E), Env, Cx, Acc),
    Sp = xat21_spec(al_nth(1, E)),
    Gk = xat21_gkey(Sp, St),
    Ty = xat21_tyof(al_nth(2, E), Env, Cx),
    Site = xat21_site_of(E, Sp, Gk, Ty, Cx),
    G = al_map_get_or(al_at(Cx, 3), Gk, nil),
    Out = case ((G =:= nil orelse G =:= []) orelse (not al_null(al_at(Site, 5)))) of
        true -> [al_car(E), al_nth(1, E), al_car(Rx)];
        false -> case (al_at(Site, 2) =:= tparam) of
            true -> [al_at(G, 2), al_car(Rx)];
            false -> C = al_map_get_or(al_at(G, 1), al_at(Site, 3), nil),
            case (C =:= nil orelse C =:= []) of
                true -> [al_car(E), al_nth(1, E), al_car(Rx)];
                false -> [C, al_car(Rx)]
            end
        end
    end,
    al_cons(Out, xat21_acc_site(al_cdr(Rx), Site)).

%% Site record `(vec group trait kind value ctx error type)`.
xat21_site_of(E, Sp, Gk, Ty, Cx) ->
    St = al_at(Cx, 0),
    Txt = ("(pack-dyn " ++ format_sexp(al_nth(1, E)) ++ " ...)"),
    Ctx = al_at(Cx, 1),
    Nty = case ((Ty =:= nil orelse Ty =:= []) orelse (is_tuple(Ty) andalso element(1, Ty) =:= al_vec)) of
        true -> Ty;
        false -> xat21_norm_ty(Ty, St, 16)
    end,
    Tv = case ((Nty =:= nil orelse Nty =:= []) orelse (is_tuple(Nty) andalso element(1, Nty) =:= al_vec)) of
        true -> nil;
        false -> xat21_ty_tvar(Nty, al_at(Cx, 2))
    end,
    case (Nty =:= nil orelse Nty =:= []) of
        true -> al_vec([Gk, al_at(Sp, 0), err, nil, Ctx, xat21_msg_d1(Txt, Ctx), nil, Txt]);
        false -> case ((is_tuple(Nty) andalso element(1, Nty) =:= al_vec) andalso
            (al_at(Nty, 0) =:= tp) andalso
            maps:is_key(al_at(Nty, 1), al_at(Cx, 2))) of
            true -> al_vec([Gk, al_at(Sp, 0), tparam, al_at(Nty, 1), Ctx, nil, nil, Txt]);
            false -> case (is_tuple(Nty) andalso element(1, Nty) =:= al_vec) of
                true -> al_vec([Gk, al_at(Sp, 0), err, nil, Ctx, xat21_msg_d2(Txt, Ctx, al_at(Nty, 1)), nil, Txt]);
                false -> case (not (Tv =:= nil orelse Tv =:= [])) of
                    true -> al_vec([Gk, al_at(Sp, 0), err, nil, Ctx, xat21_msg_d2(Txt, Ctx, Tv), nil, Txt]);
                    false -> case (not al_null(xat21_ty_bad_dyn(Nty))) of
                        true -> al_vec([
                            Gk,
                            al_at(Sp, 0),
                            err,
                            nil,
                            Ctx,
                            xat21_msg_d5(al_at(Sp, 0), xat21_lc(Nty), "dyn"),
                            nil,
                            Txt
                        ]);
                        false -> al_vec([Gk, al_at(Sp, 0), conc, xat21_lc(Nty), Ctx, nil, Nty, Txt])
                    end
                end
            end
        end
    end.

%% True when a type mentions `(dyn ...)` syntactically (packing a dyn value).
xat21_ty_bad_dyn(Ty) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> nil;
        false -> case al_truthy(xat21_is(al_car(Ty), "dyn")) of
            true -> true;
            false -> case xat21_ty_bad_dyn(al_car(Ty)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat21_ty_bad_dyn(al_cdr(Ty))
            end
        end
    end.

%% D1: the packed operand's concrete type is not statically determined.
% -spec xat21_msg_d1(string(), string()) -> string().
xat21_msg_d1(Txt, Ctx) ->
    ("Unmodelled dyn pack site: cannot determine the concrete type packed at " ++ Txt ++ " in " ++ Ctx).

%% D2: a type parameter is left unresolved (or the instance set has no match).
% -spec xat21_msg_d2(string(), string(), string()) -> string().
xat21_msg_d2(Txt, Ctx, A) ->
    ("Unmodelled dyn pack site: " ++ Txt ++ " in " ++ Ctx ++ " leaves type parameter " ++ A ++ " unresolved within the instance budget").

%% D3: a reached `(dyn T)` has an empty closed set.
% -spec xat21_msg_d3(string(), string()) -> string().
xat21_msg_d3(Tn, Ctx) ->
    ("Unmodelled dyn value: (dyn " ++ Tn ++ ") has no pack site in the verified program (needed by " ++ Ctx ++ ")").

%% D4: a packed type's method is impure.
% -spec xat21_msg_d4(string(), string(), string()) -> string().
xat21_msg_d4(Tn, Ty, M) ->
    ("Unmodelled dyn value: (dyn " ++ Tn ++ ") packs " ++ Ty ++ ", whose method " ++ M ++ " is impure").

%% D5: a packed type contains a dyn, fn or any value.
% -spec xat21_msg_d5(string(), string(), string()) -> string().
xat21_msg_d5(Tn, Ty, What) ->
    ("Unmodelled dyn value: (dyn " ++ Tn ++ ") packs " ++ Ty ++ ", which contains a " ++ What ++ " value").

%% D6: an exported trait in a partial program.
% -spec xat21_msg_d6(string()) -> string().
xat21_msg_d6(Tn) ->
    ("Unmodelled dyn value: (dyn " ++ Tn ++ ") is exported and the verified input is not a whole program, so its pack sites are not closed").

%% D7: a precompiled unit may pack the trait.
% -spec xat21_msg_d7(string(), string()) -> string().
xat21_msg_d7(Tn, U) ->
    ("Unmodelled dyn value: (dyn " ++ Tn ++ ") may be packed by precompiled unit " ++ U).

%% D8: recursion through a dispatcher without a measure on every member.
% -spec xat21_msg_d8(string(), string()) -> string().
xat21_msg_d8(F, Tn) ->
    ("Unmodelled dyn recursion: " ++ F ++ " reaches itself through (dyn " ++ Tn ++ ") with no termination measure").

%% D9: case-split budget or instance cap exceeded.
% -spec xat21_msg_d9(string(), string(), integer()) -> string().
xat21_msg_d9(Tn, Ctx, N) ->
    ("Unmodelled dyn value: (dyn " ++ Tn ++ ") in " ++ Ctx ++ " exceeds the closed-world budget (" ++ al_str(N) ++ " cases)").

%% Closed-world budgets: case splits per context (D9) and packed types per trait (instance fixpoint cap).
% -spec xat21_split_cap() -> integer().
xat21_split_cap() ->
    256.

% -spec xat21_inst_cap() -> integer().
xat21_inst_cap() ->
    64.

%% Module information of the pre-flattening program: `(vec exported-traits module-names imports meta-forms)`,
%% exported traits as qualified lowercase `m/t` names.
xat21_mod_info(Forms, Ex, Mods, Imps, Metas) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_vec([Ex, Mods, Imps, Metas]);
        false ->
            F = al_car(Forms),
            case (al_truthy(xat21_form_p(F, "module")) andalso
                al_pairp(al_cdr(F)) andalso
                al_truthy(xat21_name_p(al_car(al_cdr(F))))) of
                true -> R = xat21_mod_info(al_cdr(al_cdr(F)), nil, nil, Imps, Metas),
                xat21_mod_info(
                    al_cdr(Forms),
                    xat21_app(
                        xat21_mod_exports(
                            xat21_lc(al_car(al_cdr(F))),
                            al_cdr(al_cdr(F)),
                            xat21_mod_traits(al_cdr(al_cdr(F)), nil)
                        ),
                        Ex
                    ),
                    al_cons(xat21_lc(al_car(al_cdr(F))), Mods),
                    al_at(R, 2),
                    al_at(R, 3)
                );
                false -> case (al_truthy(xat21_form_p(F, "import")) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xat21_name_p(al_car(al_cdr(F))))) of
                    true -> xat21_mod_info(al_cdr(Forms), Ex, Mods, al_cons(xat21_lc(al_car(al_cdr(F))), Imps), Metas);
                    false -> case (al_truthy(xat21_form_p(F, "__xa_impl_meta")) orelse
                        al_truthy(xat21_form_p(F, "__xa_impl_meta2"))) of
                        true -> xat21_mod_info(al_cdr(Forms), Ex, Mods, Imps, al_cons(F, Metas));
                        false -> xat21_mod_info(al_cdr(Forms), Ex, Mods, Imps, Metas)
                    end
                end
            end
    end.

%% Lowercased base names of the traits a module body declares.
xat21_mod_traits(Body, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false -> case (al_truthy(xat21_form_p(al_car(Body), "trait")) andalso al_pairp(al_nth(1, al_car(Body)))) of
            true -> xat21_mod_traits(al_cdr(Body), al_cons(xat21_lc(al_car(al_nth(1, al_car(Body)))), Acc));
            false -> xat21_mod_traits(al_cdr(Body), Acc)
        end
    end.

%% Qualified names of the module's traits listed in its `(export ...)` clauses.
% -spec xat21_mod_exports(string(), any(), any()) -> any().
xat21_mod_exports(M, Body, Trs) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> nil;
        false -> case al_truthy(xat21_form_p(al_car(Body), "export")) of
            true -> xat21_app(
                xat21_exp_hits(M, al_cdr(al_car(Body)), Trs, nil),
                xat21_mod_exports(M, al_cdr(Body), Trs)
            );
            false -> xat21_mod_exports(M, al_cdr(Body), Trs)
        end
    end.

%% Exported names that are traits of the module.
% -spec xat21_exp_hits(string(), any(), any(), any()) -> any().
xat21_exp_hits(M, Xs, Trs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (al_truthy(xat21_name_p(al_car(Xs))) andalso al_truthy(xat21_smem_p(xat21_lc(al_car(Xs)), Trs))) of
            true -> xat21_exp_hits(
                M,
                al_cdr(Xs),
                Trs,
                [(M ++ "/" ++ xat21_lc(al_car(Xs))) | al_cons((M ++ "__" ++ xat21_lc(al_car(Xs))), Acc)]
            );
            false -> xat21_exp_hits(M, al_cdr(Xs), Trs, Acc)
        end
    end.

%% True when the flattened program defines `main` or `xa-cli-main` (a whole program).
% -spec xat21_whole_p(any()) -> boolean().
xat21_whole_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            al_truthy(xat21_def_head_p(al_car(al_car(Forms)))) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            (al_truthy(xat21_is(al_nth(1, al_car(Forms)), "main")) orelse
                al_truthy(xat21_is(al_nth(1, al_car(Forms)), "xa-cli-main")))) of
            true -> true;
            false -> xat21_whole_p(al_cdr(Forms))
        end
    end.

%% Base name of a qualified trait name (`m/t` -> `t`).
% -spec xat21_base(string()) -> string().
xat21_base(S) ->
    I = xat21_last_slash(S, 0, -1),
    case (I < 0) of
        true -> S;
        false -> al_sub(S, al_wrap((I + 1)), al_len(S))
    end.

%% Unit label of an impl metadata record: its first symbol or string, or `unknown`.
% -spec xat21_meta_unit(any()) -> string().
xat21_meta_unit(F) ->
    case (al_pairp(al_cdr(F)) andalso is_list(al_car(al_cdr(F)))) of
        true -> al_car(al_cdr(F));
        false -> case (al_pairp(al_cdr(F)) andalso al_truthy(xat21_name_p(al_car(al_cdr(F))))) of
            true -> xat21_lc(al_car(al_cdr(F)));
            false -> "unknown"
        end
    end.

%% D7 (impl records): the first metadata record mentioning the trait's name.
% -spec xat21_meta_hit(string(), any()) -> any().
xat21_meta_hit(Tn, Metas) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ss = xat21_syms(al_car(Metas)),
            case maps:is_key(Tn, Ss) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case maps:is_key(xat21_base(Tn), Ss) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xat21_str_mention_p([al_car(Metas)], xat21_base(Tn))
                    end
            end
        end) of
            true -> xat21_meta_unit(al_car(Metas));
            false -> xat21_meta_hit(Tn, al_cdr(Metas))
        end
    end.

%% True when a string literal in a tree mentions a name (impl records may carry names as strings).
% -spec xat21_str_mention_p(any(), string()) -> boolean().
xat21_str_mention_p(Stk, Nm) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> xat21_str_mention_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Nm);
            false -> case (is_list(al_car(Stk)) andalso (string_find(string:lowercase(al_car(Stk)), Nm, 0) >= 0)) of
                true -> true;
                false -> xat21_str_mention_p(al_cdr(Stk), Nm)
            end
        end
    end.

%% First import of a module the input does not define (a precompiled unit), or nil.
xat21_ext_import(Imps, Mods) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> nil;
        false -> case al_truthy(xat21_smem_p(al_car(Imps), Mods)) of
            true -> xat21_ext_import(al_cdr(Imps), Mods);
            false -> al_car(Imps)
        end
    end.

%% D6 / D7 for one trait: nil when closed, else the diagnostic.
% -spec xat21_closed_err(string(), any(), any()) -> any().
xat21_closed_err(Tn, Mi, Whole) ->
    Exported = xat21_smem_p(Tn, al_at(Mi, 0)),
    Mh = xat21_meta_hit(Tn, al_at(Mi, 3)),
    case (not (Mh =:= nil orelse Mh =:= [])) of
        true -> xat21_msg_d7(Tn, Mh);
        false -> case (al_truthy(Exported) andalso (not al_truthy(Whole))) of
            true -> xat21_msg_d6(Tn);
            false -> case (al_truthy(Exported) andalso (not al_null(xat21_ext_import(al_at(Mi, 2), al_at(Mi, 1))))) of
                true -> xat21_msg_d7(Tn, xat21_ext_import(al_at(Mi, 2), al_at(Mi, 1)));
                false -> nil
            end
        end
    end.

%% Occurrences `(vec group trait ctx effects assoc-map)` of every `(dyn spec)` and `(pack-dyn spec ...)` in a tree.
% -spec xat21_occ(any(), string(), any(), any()) -> any().
xat21_occ(Stk, Ctx, St, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (not (al_pairp(al_car(Stk)) andalso al_truthy(xat21_plist_p(al_car(Stk))))) of
            true -> xat21_occ(al_cdr(Stk), Ctx, St, Acc);
            false -> case al_truthy(xat21_is(al_car(al_car(Stk)), "quote")) of
                true -> xat21_occ(al_cdr(Stk), Ctx, St, Acc);
                false -> case ((al_truthy(xat21_is(al_car(al_car(Stk)), "dyn")) andalso (xat21_plen(al_car(Stk)) =:= 2)) orelse
                    (al_truthy(xat21_is(al_car(al_car(Stk)), "pack-dyn")) andalso (xat21_plen(al_car(Stk)) =:= 3))) of
                    true -> Sp = xat21_spec(al_nth(1, al_car(Stk))),
                    xat21_occ(
                        xat21_app(al_cdr(al_cdr(al_car(Stk))), al_cdr(Stk)),
                        Ctx,
                        St,
                        al_cons(al_vec([xat21_gkey(Sp, St), al_at(Sp, 0), Ctx, al_at(Sp, 1), al_at(Sp, 2)]), Acc)
                    );
                    false -> xat21_occ(xat21_app(al_car(Stk), al_cdr(Stk)), Ctx, St, Acc)
                end
            end
        end
    end.

%% True when a parameter list mentions a `dyn` type (a law quantifying over dyn keeps the Wave-T18 message).
% -spec xat21_params_dyn_p(any()) -> boolean().
xat21_params_dyn_p(Ps) ->
    (not al_null(xat21_occ([Ps], "", xat21_empty_st(), nil))).

%% Walk a def-like form `(head name params tail...)`: the tail is walked under the parameter scope.
% -spec xat21_walk_def(any(), any(), string(), any(), any(), any()) -> any().
xat21_walk_def(F, St, Ctx, Tvs, Table, Acc) ->
    Cx = al_vec([St, Ctx, Tvs, Table]),
    Penv = xat21_param_env(al_nth(2, F), #{}, Tvs),
    Rp = xat21_walk_params(al_nth(2, F), Penv, Cx, Acc, nil),
    R = xat21_walk_list(al_cdr(al_cdr(al_cdr(F))), Penv, Cx, al_cdr(Rp), nil),
    al_cons([al_car(F) | [al_nth(1, F) | al_cons(al_car(Rp), al_car(R))]], al_cdr(R)).

%% Walk the defs of an impl body (type variables of a parameterized impl header in scope).
% -spec xat21_walk_impl_items(any(), any(), string(), any(), any(), any(), any()) -> any().
xat21_walk_impl_items(Its, St, Ctx, Tvs, Table, Acc, Out) ->
    case (not (is_list(Its) andalso Its =/= [])) of
        true -> al_cons(lists:reverse(Out), Acc);
        false -> case (al_pairp(al_car(Its)) andalso
            al_truthy(xat21_def_head_p(al_car(al_car(Its)))) andalso
            (xat21_plen(al_car(Its)) >= 3)) of
            true -> R = xat21_walk_def(al_car(Its), St, Ctx, Tvs, Table, Acc),
            xat21_walk_impl_items(al_cdr(Its), St, Ctx, Tvs, Table, al_cdr(R), al_cons(al_car(R), Out));
            false -> case (al_pairp(al_car(Its)) andalso
                al_truthy(xat21_name_p(al_car(al_car(Its)))) andalso
                al_pairp(al_cdr(al_car(Its))) andalso
                al_truthy(xat21_plist_p(al_car(al_cdr(al_car(Its)))))) of
                true -> Penv = xat21_param_env(al_car(al_cdr(al_car(Its))), #{}, Tvs),
                Rp = xat21_walk_params(al_car(al_cdr(al_car(Its))), Penv, al_vec([St, Ctx, Tvs, Table]), Acc, nil),
                R_1 = xat21_walk_list(al_cdr(al_cdr(al_car(Its))), Penv, al_vec([St, Ctx, Tvs, Table]), al_cdr(Rp), nil),
                xat21_walk_impl_items(
                    al_cdr(Its),
                    St,
                    Ctx,
                    Tvs,
                    Table,
                    al_cdr(R_1),
                    al_cons([al_car(al_car(Its)) | al_cons(al_car(Rp), al_car(R_1))], Out)
                );
                false -> xat21_walk_impl_items(al_cdr(Its), St, Ctx, Tvs, Table, Acc, al_cons(al_car(Its), Out))
            end
        end
    end.

%% Walk one impl form.
xat21_walk_impl(F, St, Table, Acc) ->
    Ir = xat21_parse_impl(F, al_at(St, 0)),
    Conc = ((not (Ir =:= nil orelse Ir =:= [])) andalso (not al_truthy(al_at(Ir, 6)))),
    Nhead = case al_truthy(Conc) of
        true -> 2;
        false -> 3
    end,
    Tvs = case ((Ir =:= nil orelse Ir =:= []) orelse al_truthy(Conc)) of
        true -> #{};
        false -> xat21_set_of(xat21_hdr_tvs(al_nth(1, F), nil), #{})
    end,
    Ctx = case (Ir =:= nil orelse Ir =:= []) of
        true -> "impl";
        false -> ("impl " ++ al_at(Ir, 0) ++ " for " ++ al_at(Ir, 2))
    end,
    R = xat21_walk_impl_items(xat21_drop(F, Nhead), St, Ctx, Tvs, Table, Acc, nil),
    al_cons(xat21_app(xat21_take(F, Nhead, nil), al_car(R)), al_cdr(R)).

%% First `n` elements of a list.
% -spec xat21_take(any(), integer(), any()) -> any().
xat21_take(Xs, N, Acc) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> lists:reverse(Acc);
        false -> xat21_take(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% List without its first `n` elements.
% -spec xat21_drop(any(), integer()) -> any().
xat21_drop(Xs, N) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> Xs;
        false -> xat21_drop(al_cdr(Xs), al_wrap((N - 1)))
    end.

%% Walk the default methods of a trait (its type variable in scope).
xat21_walk_trait(F, St, Table, Acc) ->
    Hdr = al_nth(1, F),
    Tvs = xat21_set_of([xat21_lc(al_car(al_cdr(Hdr)))], #{}),
    R = xat21_walk_impl_items(
        al_cdr(al_cdr(F)),
        St,
        ("trait " ++ xat21_lc(al_car(Hdr))),
        Tvs,
        Table,
        Acc,
        nil
    ),
    al_cons([al_car(F) | al_cons(Hdr, al_car(R))], al_cdr(R)).

%% Walk one top-level form: `(vec new-form acc skipped-p occurrences)`. Unreached effect-only defs are kept as
%% written (Wave-T18 scrubs them later) but their pack sites still join the closed set; a law over a dyn
%% parameter is kept so the Wave-T18 message reports it.
xat21_walk_top(F, St, Reach, Table, Acc) ->
    case (not ((is_list(F) andalso F =/= []) andalso
        al_truthy(xat21_plist_p(F)) andalso
        al_truthy(xat21_name_p(al_car(F))))) of
        true -> al_vec([F, Acc, nil, nil]);
        false -> case (al_truthy(xat21_def_head_p(al_car(F))) andalso (xat21_plen(F) >= 3)) of
            true -> Nm = case al_pairp(al_nth(1, F)) of
                true -> al_car(al_nth(1, F));
                false -> al_nth(1, F)
            end,
            Lc = xat21_lc(Nm),
            Tvs = case al_pairp(al_nth(1, F)) of
                true -> xat21_set_of(xat21_hdr_tvs(al_cdr(al_nth(1, F)), nil), #{});
                false -> #{}
            end,
            R = xat21_walk_def(F, St, ("defun " ++ Lc), Tvs, Table, Acc),
            Reached = ((Reach =:= nil orelse Reach =:= []) orelse maps:is_key(Lc, Reach)),
            case al_truthy(Reached) of
                true -> al_vec([al_car(R), al_cdr(R), nil, xat21_occ([F], ("defun " ++ Lc), St, nil)]);
                false -> al_vec([F, al_vec([al_at(al_cdr(R), 0), al_at(Acc, 1)]), true, nil])
            end;
            false -> case al_truthy(xat21_is(al_car(F), "impl")) of
                true -> R_1 = xat21_walk_impl(F, St, Table, Acc),
                Ir = xat21_parse_impl(F, al_at(St, 0)),
                Ctx = case (Ir =:= nil orelse Ir =:= []) of
                    true -> "impl";
                    false -> ("impl " ++ al_at(Ir, 0) ++ " for " ++ al_at(Ir, 2))
                end,
                al_vec([al_car(R_1), al_cdr(R_1), nil, xat21_occ([F], Ctx, St, nil)]);
                false -> case (al_truthy(xat21_is(al_car(F), "trait")) andalso
                    al_pairp(al_nth(1, F)) andalso
                    al_pairp(al_cdr(al_nth(1, F)))) of
                    true -> R_2 = xat21_walk_trait(F, St, Table, Acc),
                    al_vec([
                        al_car(R_2),
                        al_cdr(R_2),
                        nil,
                        xat21_occ([F], ("trait " ++ xat21_lc(al_car(al_nth(1, F)))), St, nil)
                    ]);
                    false -> case ((al_truthy(xat21_is(al_car(F), "law")) orelse
                            al_truthy(xat21_is(al_car(F), "bidi-law")) orelse
                            al_truthy(xat21_is(al_car(F), "verify-theorem"))) andalso
                        (xat21_plen(F) >= 3)) of
                        true -> case al_truthy(xat21_params_dyn_p(al_nth(2, F))) of
                            true -> al_vec([F, Acc, true, nil]);
                            false ->
                                R_3 = xat21_walk_def(F, St, ("law " ++ xat21_lc(al_nth(1, F))), #{}, Table, Acc),
                                al_vec([al_car(R_3), al_cdr(R_3), nil, xat21_occ([F], ("law " ++ xat21_lc(al_nth(1, F))), St, nil)])
                        end;
                        false -> case (al_truthy(xat21_is(al_car(F), "struct")) orelse
                            al_truthy(xat21_is(al_car(F), "defstruct")) orelse
                            al_truthy(xat21_is(al_car(F), "data")) orelse
                            al_truthy(xat21_is(al_car(F), "type"))) of
                            true -> Ctx_1 = ("type " ++ xat21_lc(
    case al_pairp(al_nth(1, F)) of
        true -> al_car(al_nth(1, F));
        false -> al_nth(1, F)
    end
)),
                            R_4 = xat21_walk_list(al_cdr(F), #{}, al_vec([St, Ctx_1, #{}, Table]), Acc, nil),
                            al_vec([al_cons(al_car(F), al_car(R_4)), al_cdr(R_4), nil, xat21_occ([F], Ctx_1, St, nil)]);
                            false -> R_5 = xat21_walk(F, #{}, al_vec([St, "top-level", #{}, Table]), Acc),
                            al_vec([al_car(R_5), al_cdr(R_5), nil, xat21_occ([F], "top-level", St, nil)])
                        end
                    end
                end
            end
        end
    end.

%% Walk every form: `(vec new-forms acc skipped-flags occurrences)` in source order.
xat21_walk_all(Forms, St, Reach, Table, Acc, Out, Skips, Occs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_vec([lists:reverse(Out), Acc, lists:reverse(Skips), Occs]);
        false ->
            R = xat21_walk_top(al_car(Forms), St, Reach, Table, Acc),
            xat21_walk_all(
                al_cdr(Forms),
                St,
                Reach,
                Table,
                al_at(R, 1),
                al_cons(al_at(R, 0), Out),
                al_cons(al_at(R, 2), Skips),
                xat21_app(lists:reverse(al_at(R, 3)), Occs)
            )
    end.

%% Replace every `(dyn spec)` outside quoted data by its generated ADT name (groups absent from the table stay).
xat21_rw_dyn(E, St, Table) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> E;
        false -> case (not al_truthy(xat21_plist_p(E))) of
            true -> E;
            false -> case al_truthy(xat21_is(al_car(E), "quote")) of
                true -> E;
                false -> case (al_truthy(xat21_is(al_car(E), "dyn")) andalso (xat21_plen(E) =:= 2)) of
                    true -> G = al_map_get_or(Table, xat21_gkey(xat21_spec(al_nth(1, E)), St), nil),
                    case (G =:= nil orelse G =:= []) of
                        true -> E;
                        false -> al_at(G, 0)
                    end;
                    false -> xat21_rw_dyn_list(E, St, Table, nil)
                end
            end
        end
    end.

%% `xat21-rw-dyn` over a list.
xat21_rw_dyn_list(Xs, St, Table, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xat21_rw_dyn_list(al_cdr(Xs), St, Table, al_cons(xat21_rw_dyn(al_car(Xs), St, Table), Acc))
    end.

%% Groups of reached occurrences: group key -> `(vec trait first-ctx effect-lists assoc-map)`.
xat21_groups(Occs, Acc) ->
    case (Occs =:= nil orelse Occs =:= []) of
        true -> Acc;
        false ->
            O = al_car(Occs),
            G = al_map_get_or(Acc, al_at(O, 0), nil),
            xat21_groups(
                al_cdr(Occs),
                al_put(Acc, al_at(O, 0), case (G =:= nil orelse G =:= []) of
                    true -> al_vec([al_at(O, 1), al_at(O, 2), [al_at(O, 3)], al_at(O, 4)]);
                    false -> al_vec([al_at(G, 0), al_at(G, 1), al_cons(al_at(O, 3), al_at(G, 2)), al_at(G, 3)])
                end)
            )
    end.

%% Concrete impls of a trait (`pimpl` false), in source order.
% -spec xat21_impls_of(string(), any(), any()) -> any().
xat21_impls_of(Tn, Irs, Acc) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_at(al_car(Irs), 0) =:= Tn) andalso (not al_truthy(al_at(al_car(Irs), 6)))) of
            true -> xat21_impls_of(Tn, al_cdr(Irs), al_cons(al_car(Irs), Acc));
            false -> xat21_impls_of(Tn, al_cdr(Irs), Acc)
        end
    end.

%% True when a trait has a parameterized impl.
% -spec xat21_has_pimpl_p(string(), any()) -> boolean().
xat21_has_pimpl_p(Tn, Irs) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> nil;
        false -> case ((al_at(al_car(Irs), 0) =:= Tn) andalso al_truthy(al_at(al_car(Irs), 6))) of
            true -> true;
            false -> xat21_has_pimpl_p(Tn, al_cdr(Irs))
        end
    end.

%% One-way match of a parameterized impl type pattern against a concrete type: a substitution map or nil.
xat21_pat_match(Pat, Ty, Tvs, Sm) ->
    case (Sm =:= nil orelse Sm =:= []) of
        true -> nil;
        false -> case (al_truthy(xat21_name_p(Pat)) andalso maps:is_key(xat21_lc(Pat), Tvs)) of
            true -> B = al_map_get_or(Sm, xat21_lc(Pat), nil),
            case (B =:= nil orelse B =:= []) of
                true -> al_put(Sm, xat21_lc(Pat), Ty);
                false -> case (xat21_lc(B) =:= xat21_lc(Ty)) of
                    true -> Sm;
                    false -> nil
                end
            end;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso (is_list(Ty) andalso Ty =/= [])) of
                true -> xat21_pat_match(al_cdr(Pat), al_cdr(Ty), Tvs, xat21_pat_match(al_car(Pat), al_car(Ty), Tvs, Sm));
                false -> case ((Pat =:= nil orelse Pat =:= []) andalso (Ty =:= nil orelse Ty =:= [])) of
                    true -> Sm;
                    false -> case (al_truthy(xat21_name_p(Pat)) andalso
                        al_truthy(xat21_name_p(Ty)) andalso
                        (xat21_lc(Pat) =:= xat21_lc(Ty))) of
                        true -> Sm;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Impl serving trait `tn` at concrete type `ty` (key `ck`): an exact concrete impl, else a matching
%% parameterized impl (its instance), else nil.
% -spec xat21_find_impl(string(), string(), any(), any(), any()) -> any().
xat21_find_impl(Tn, Ck, Ty, St, Irs) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> nil;
        false -> case (not (al_at(al_car(Irs), 0) =:= Tn)) of
            true -> xat21_find_impl(Tn, Ck, Ty, St, al_cdr(Irs));
            false -> case ((not al_truthy(al_at(al_car(Irs), 6))) andalso
                (xat21_ty_key(al_at(al_car(Irs), 1), St) =:= Ck)) of
                true -> al_car(Irs);
                false -> case (al_truthy(al_at(al_car(Irs), 6)) andalso
                    (not al_null(xat21_pat_match(
                        al_at(al_car(Irs), 1),
                        Ty,
                        xat21_set_of(xat21_hdr_tvs(al_nth(1, al_at(al_car(Irs), 7)), nil), #{}),
                        al_put(#{}, "", true)
                    )))) of
                    true -> al_car(Irs);
                    false -> xat21_find_impl(Tn, Ck, Ty, St, al_cdr(Irs))
                end
            end
        end
    end.

%% Associated-type filter (O-M2): drop an impl only when one of its bindings provably differs from the group's.
% -spec xat21_assoc_ok_p(any(), any(), any(), any()) -> boolean().
xat21_assoc_ok_p(Ks, Am, Ir, St) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_truthy(al_at(Ir, 6)) of
            true -> true;
            false -> case (not maps:is_key(al_car(Ks), al_at(Ir, 4))) of
                true -> xat21_assoc_ok_p(al_cdr(Ks), Am, Ir, St);
                false -> case ((not (xat21_ty_key(maps:get(al_car(Ks), al_at(Ir, 4), nil), St) =:= xat21_ty_key(maps:get(al_car(Ks), Am, nil), St))) andalso
                    al_truthy(xat21_ground_p(xat21_norm_ty(maps:get(al_car(Ks), al_at(Ir, 4), nil), St, 16), St)) andalso
                    al_truthy(xat21_ground_p(xat21_norm_ty(maps:get(al_car(Ks), Am, nil), St, 16), St))) of
                    true -> nil;
                    false -> xat21_assoc_ok_p(al_cdr(Ks), Am, Ir, St)
                end
            end
        end
    end.

%% True when a normalized type mentions only builtin scalar names, container heads and declared struct / data names,
%% so two such types with different keys are provably different (no alias, type variable or unknown name left).
% -spec xat21_ground_p(any(), any()) -> boolean().
xat21_ground_p(Ty, St) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> true;
        false -> case al_truthy(integerp(Ty)) of
            true -> true;
            false -> case al_truthy(xat21_name_p(Ty)) of
                true -> S = xat21_lc(Ty),
                case (S =:= "i64") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (S =:= "int") of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case (S =:= "str") of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case (S =:= "bool") of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case (S =:= "sym") of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        case (S =:= "f64") of
                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                            _ ->
                                                                case (S =:= "num") of
                                                                    AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                    _ ->
                                                                        case (S =:= "any") of
                                                                            AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                            _ ->
                                                                                case xat21_type_head_p(Ty) of
                                                                                    AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                    _ ->
                                                                                        (maps:is_key(S, al_at(St, 2)) orelse
                                                                                            maps:is_key(S, al_at(St, 3)) orelse
                                                                                            maps:is_key(S, al_at(St, 9)))
                                                                                end
                                                                        end
                                                                end
                                                        end
                                                end
                                        end
                                end
                        end
                end;
                false -> case (is_list(Ty) andalso Ty =/= []) of
                    true -> case al_truthy(xat21_ground_p(al_car(Ty), St)) of
                        true ->
                            xat21_ground_p(al_cdr(Ty), St);
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when effect parameter `e` of a trait is covariant: it occurs in no method parameter or return type.
% -spec xat21_covariant_p(string(), any()) -> boolean().
xat21_covariant_p(E, Tr) ->
    xat21_cov_loop(E, al_at(Tr, 4)).

%% Covariance scan over method records.
% -spec xat21_cov_loop(string(), any()) -> boolean().
xat21_cov_loop(E, Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Ss = xat21_syms([al_at(al_car(Ms), 1), al_at(al_car(Ms), 2)]),
            maps:is_key(E, Ss)
        end) of
            true -> nil;
            false -> xat21_cov_loop(E, al_cdr(Ms))
        end
    end.

%% Effect-variance filter (Wave-T18 rule B10), applied only where it is provable: an impl with a concrete non-pure
%% effect argument at a covariant parameter can never be packed into a `dyn` type whose argument there is `!pure`.
%% Every other combination (effect variables, the `!fs` lattice, nested lists) keeps the impl (a larger closed set).
% -spec xat21_variance_ok_p(any(), any(), any(), any(), any()) -> boolean().
xat21_variance_ok_p(Ps, Ia, Oa, Tr, Ir) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (al_truthy(xat21_covariant_p(al_car(Ps), Tr)) andalso
            (not al_truthy(al_at(Ir, 6))) andalso
            al_truthy(xat21_provably_pure_p(
                case (is_list(Oa) andalso Oa =/= []) of
                    true -> al_car(Oa);
                    false -> nil
                end
            )) andalso
            al_truthy(xat21_concrete_effect_p(
                case (is_list(Ia) andalso Ia =/= []) of
                    true -> al_car(Ia);
                    false -> nil
                end
            ))) of
            true -> nil;
            false -> xat21_variance_ok_p(
                al_cdr(Ps),
                case (is_list(Ia) andalso Ia =/= []) of
                    true -> al_cdr(Ia);
                    false -> nil
                end,
                case (is_list(Oa) andalso Oa =/= []) of
                    true -> al_cdr(Oa);
                    false -> nil
                end,
                Tr,
                Ir
            )
        end
    end.

%% True when some occurrence of the group admits the impl by variance.
% -spec xat21_any_occ_ok_p(any(), any(), any()) -> boolean().
xat21_any_occ_ok_p(Effls, Tr, Ir) ->
    case (Effls =:= nil orelse Effls =:= []) of
        true -> nil;
        false -> case al_truthy(xat21_variance_ok_p(al_at(Tr, 2), al_at(Ir, 3), al_car(Effls), Tr, Ir)) of
            true -> true;
            false -> xat21_any_occ_ok_p(al_cdr(Effls), Tr, Ir)
        end
    end.

%% Add a variant `(vec type-key type impl)` unless already present.
xat21_add_variant(Vs, Ck, Ty, Ir) ->
    case al_truthy(xat21_has_variant_p(Vs, Ck)) of
        true -> Vs;
        false -> al_cons(al_vec([Ck, Ty, Ir]), Vs)
    end.

%% True when a variant list holds a type key.
% -spec xat21_has_variant_p(any(), string()) -> boolean().
xat21_has_variant_p(Vs, Ck) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Vs), 0) =:= Ck) of
            true -> true;
            false -> xat21_has_variant_p(al_cdr(Vs), Ck)
        end
    end.

%% Variants of a group from the concrete and type-parameter sites of its trait:
%% `(cons t (cons variants tparam-p))` or `(cons nil err)` (site diagnostics D1/D2/D5 first).
xat21_variants_of(Sites, Tn, G, St, Vs, Tp) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> [true | al_cons(lists:reverse(Vs), Tp)];
        false ->
            S = al_car(Sites),
            Tr = maps:get(Tn, al_at(St, 0), nil),
            case (not (al_at(S, 1) =:= Tn)) of
                true -> xat21_variants_of(al_cdr(Sites), Tn, G, St, Vs, Tp);
                false -> case (not al_null(al_at(S, 5))) of
                    true -> al_cons(nil, al_at(S, 5));
                    false -> case (al_at(S, 2) =:= tparam) of
                        true -> case al_truthy(xat21_has_pimpl_p(Tn, al_at(St, 1))) of
                            true -> al_cons(nil, xat21_msg_d2(al_at(S, 7), al_at(S, 4), al_at(S, 3)));
                            false ->
                                xat21_variants_of(
                                    al_cdr(Sites),
                                    Tn,
                                    G,
                                    St,
                                    xat21_add_impls(xat21_impls_of(Tn, al_at(St, 1), nil), G, Tr, St, Vs),
                                    true
                                )
                        end;
                        false -> Ir = xat21_find_impl(Tn, al_at(S, 3), al_at(S, 6), St, al_at(St, 1)),
                        case (Ir =:= nil orelse Ir =:= []) of
                            true -> al_cons(nil, xat21_msg_d2(al_at(S, 7), al_at(S, 4), al_at(S, 3)));
                            false -> case (al_truthy(xat21_assoc_ok_p(maps:keys(al_at(G, 3)), al_at(G, 3), Ir, St)) andalso
                                al_truthy(xat21_any_occ_ok_p(al_at(G, 2), Tr, Ir))) of
                                true -> xat21_variants_of(al_cdr(Sites), Tn, G, St, xat21_add_variant(Vs, al_at(S, 3), al_at(S, 6), Ir), Tp);
                                false -> xat21_variants_of(al_cdr(Sites), Tn, G, St, Vs, Tp)
                            end
                        end
                    end
                end
            end
    end.

%% Add every concrete impl of the trait that passes the filters (a pack at a type parameter, O-H2).
xat21_add_impls(Irs, G, Tr, St, Vs) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> Vs;
        false -> case (al_truthy(xat21_assoc_ok_p(maps:keys(al_at(G, 3)), al_at(G, 3), al_car(Irs), St)) andalso
            al_truthy(xat21_any_occ_ok_p(al_at(G, 2), Tr, al_car(Irs)))) of
            true -> xat21_add_impls(
                al_cdr(Irs),
                G,
                Tr,
                St,
                xat21_add_variant(Vs, xat21_ty_key(al_at(al_car(Irs), 1), St), al_at(al_car(Irs), 1), al_car(Irs))
            );
            false -> xat21_add_impls(al_cdr(Irs), G, Tr, St, Vs)
        end
    end.

%% Name of the first impure method of an impl (for D4), falling back to the trait's first method.
% -spec xat21_impure_method(any(), any()) -> string().
xat21_impure_method(Ir, Tr) ->
    D = xat21_first_eff_def(al_at(Ir, 5)),
    case (not (D =:= nil orelse D =:= [])) of
        true -> xat21_lc(D);
        false -> case al_pairp(al_at(Tr, 4)) of
            true -> xat21_lc(al_at(al_car(al_at(Tr, 4)), 0));
            false -> "?"
        end
    end.

%% Name of the first impl def declaring a non-pure effect clause, or nil.
xat21_first_eff_def(Ds) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> case (not al_truthy(xat21_pure_clause_p(al_at(xat21_split_def(al_car(Ds)), 3)))) of
            true -> al_at(xat21_split_def(al_car(Ds)), 0);
            false -> xat21_first_eff_def(al_cdr(Ds))
        end
    end.

%% D4 / D5 over the variants of one group: nil when every variant is pure and dyn/fn/any-free.
% -spec xat21_variant_err(string(), any(), any()) -> any().
xat21_variant_err(Tn, Vs, St) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> case al_truthy(al_at(al_at(al_car(Vs), 2), 8)) of
            true -> xat21_msg_d4(
                Tn,
                al_at(al_car(Vs), 0),
                xat21_impure_method(al_at(al_car(Vs), 2), maps:get(Tn, al_at(St, 0), nil))
            );
            false -> case (not al_null(xat21_ty_bad(al_at(al_car(Vs), 1), St, #{}, 24))) of
                true -> xat21_msg_d5(Tn, al_at(al_car(Vs), 0), xat21_ty_bad(al_at(al_car(Vs), 1), St, #{}, 24));
                false -> xat21_variant_err(Tn, al_cdr(Vs), St)
            end
        end
    end.

%% Check one group: `(cons t (cons variants tparam-p))` or `(cons nil diagnostic)`, in rule order
%% site diagnostics, D6/D7, D3, D9 (instance cap), D4, D5.
xat21_check_group(G, Sites, St, Mi, Whole) ->
    Tn = al_at(G, 0),
    case (not maps:is_key(Tn, al_at(St, 0))) of
        true -> al_cons(nil, xat21_msg_d3(Tn, al_at(G, 1)));
        false ->
            xat21_let_ok(
                (vr(xat21_variants_of(lists:reverse(Sites), Tn, G, St, nil, nil)))(),
                [begin
                    Vs = al_car(vr),
                    Ce = xat21_closed_err(Tn, Mi, Whole),
                    case (not (Ce =:= nil orelse Ce =:= [])) of
                        true -> al_cons(nil, Ce);
                        false -> case (Vs =:= nil orelse Vs =:= []) of
                            true -> al_cons(nil, xat21_msg_d3(Tn, al_at(G, 1)));
                            false -> case (xat21_plen(Vs) > xat21_inst_cap()) of
                                true -> al_cons(nil, xat21_msg_d9(Tn, al_at(G, 1), xat21_plen(Vs)));
                                false -> case (not al_null(xat21_variant_err(Tn, Vs, St))) of
                                    true -> al_cons(nil, xat21_variant_err(Tn, Vs, St));
                                    false -> al_cons(true, vr)
                                end
                            end
                        end
                    end
                end]
            )
    end.

%% Data type name of a group: `__xa_dyn_<trait>` plus `_<assoc-key>` when associated types are bound, each part
%% module-qualified and z-encoded (z-encoding never emits `_`, so the separator keeps the name injective).
% -spec xat21_dname(string()) -> string().
xat21_dname(Gk) ->
    ("__xa_dyn_" ++ xat21_gpart(Gk)).

%% Encoded group part `<trait>` or `<trait>_<assoc-key>`.
% -spec xat21_gpart(string()) -> string().
xat21_gpart(Gk) ->
    I = string_find(Gk, "|", 0),
    Tn = case (I < 0) of
        true -> Gk;
        false -> al_sub(Gk, 0, I)
    end,
    Ak = case (I < 0) of
        true -> "";
        false -> al_sub(Gk, al_wrap((I + 1)), al_len(Gk))
    end,
    case (al_len(Ak) =:= 0) of
        true -> xat21_zenc(Tn);
        false -> (xat21_zenc(Tn) ++ "_" ++ xat21_zenc(Ak))
    end.

%% Variant constructor of one packed type in a group.
% -spec xat21_cname(string(), string()) -> atom().
xat21_cname(Gk, Ck) ->
    al_sym(("__xa_dync_" ++ xat21_gpart(Gk) ++ "__" ++ xat21_zenc(Ck))).

%% Receiver wrapper name for one (group, packed type, trait, method).
% -spec xat21_wname(string(), string(), string(), string()) -> atom().
xat21_wname(Gk, Ck, Tn, M) ->
    al_sym(("__xa_dynw_" ++ xat21_gpart(Gk) ++ "__" ++ xat21_zenc(Ck) ++ "__" ++ xat21_zenc(Tn) ++ "__" ++ xat21_zenc(M))).

%% Constructor table `type-key -> ctor` of a variant list.
% -spec xat21_ctor_map(string(), any(), any()) -> any().
xat21_ctor_map(Gk, Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            xat21_ctor_map(
                Gk,
                al_cdr(Vs),
                al_put(Acc, al_at(al_car(Vs), 0), xat21_cname(Gk, al_at(al_car(Vs), 0)))
            )
    end.

%% `(data D (ctor (__xa_self C)) ...)`.
% -spec xat21_gen_data(string(), any()) -> any().
xat21_gen_data(Gk, Vs) ->
    [data | al_cons(al_sym(xat21_dname(Gk)), xat21_gen_vars(Gk, Vs, nil))].

%% Variant specs of the generated data type.
% -spec xat21_gen_vars(string(), any(), any()) -> any().
xat21_gen_vars(Gk, Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xat21_gen_vars(
                Gk,
                al_cdr(Vs),
                al_cons([xat21_cname(Gk, al_at(al_car(Vs), 0)), ['__xa_self', al_at(al_car(Vs), 1)]], Acc)
            )
    end.

%% Substitute associated types in a method type: a bare `A` or `(A tv)` becomes its binding.
xat21_assoc_subst(Ty, Am) ->
    case (al_truthy(xat21_name_p(Ty)) andalso maps:is_key(xat21_lc(Ty), Am)) of
        true -> maps:get(xat21_lc(Ty), Am, nil);
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            (xat21_plen(Ty) =:= 2) andalso
            al_truthy(xat21_name_p(al_car(Ty))) andalso
            maps:is_key(xat21_lc(al_car(Ty)), Am) andalso
            al_truthy(xat21_name_p(al_car(al_cdr(Ty))))) of
            true -> maps:get(xat21_lc(al_car(Ty)), Am, nil);
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> al_cons(xat21_assoc_subst(al_car(Ty), Am), xat21_assoc_subst(al_cdr(Ty), Am));
                false -> Ty
            end
        end
    end.

%% Parameter list with the receiver retyped to `rty` and the rest assoc-substituted.
xat21_sub_params(Ps, Rty, Am, First, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> P = al_car(Ps),
        Pr = xat21_param(P),
        xat21_sub_params(
            al_cdr(Ps),
            Rty,
            Am,
            nil,
            al_cons(case al_truthy(First) of
                true -> [al_car(Pr), Rty];
                false -> case (is_list(P) andalso P =/= []) of
                    true -> al_cons(al_car(P), xat21_assoc_subst(al_cdr(P), Am));
                    false -> P
                end
            end, Acc)
        )
    end.

%% Argument names of a parameter list.
xat21_arg_names(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xat21_arg_names(al_cdr(Ps), al_cons(al_car(xat21_param(al_car(Ps))), Acc))
    end.

%% Merge two assoc maps, the first winning.
xat21_am_merge(A, B) ->
    xat21_am_merge_loop(maps:keys(A), A, B).

xat21_am_merge_loop(Ks, A, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xat21_am_merge_loop(al_cdr(Ks), A, al_put(Acc, al_car(Ks), maps:get(al_car(Ks), A, nil)))
    end.

%% Assoc bindings a packed type supplies for trait `u`, merged over the group's.
% -spec xat21_var_am(any(), string(), any(), any()) -> any().
xat21_var_am(V, U, Gam, St) ->
    Ir = xat21_find_impl(U, al_at(V, 0), al_at(V, 1), St, al_at(St, 1)),
    xat21_am_merge(
        case (Ir =:= nil orelse Ir =:= []) of
            true -> #{};
            false -> al_at(Ir, 4)
        end,
        Gam
    ).

%% `(def name params [-> R] [contracts] body)`.
xat21_mk_def(Nm, Ps, Ret, Cs, Body) ->
    [def | [Nm | al_cons(Ps, xat21_app(
    case (Ret =:= nil orelse Ret =:= []) of
        true -> nil;
        false -> ['->', Ret]
    end,
    xat21_app(Cs, [Body])
))]].

%% Receiver wrappers of one method across a group's variants.
% -spec xat21_gen_wrappers(string(), any(), string(), any(), any(), any(), any()) -> any().
xat21_gen_wrappers(Gk, Vs, U, Mr, Gam, St, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            V = al_car(Vs),
            Am = xat21_var_am(V, U, Gam, St),
            Ps = xat21_sub_params(al_at(Mr, 1), al_at(V, 1), Am, true, nil),
            W = xat21_mk_def(
                xat21_wname(Gk, al_at(V, 0), U, xat21_lc(al_at(Mr, 0))),
                Ps,
                xat21_assoc_subst(al_at(Mr, 2), Am),
                xat21_req_ens(al_at(Mr, 4), nil),
                al_cons(al_at(Mr, 0), xat21_arg_names(Ps, nil))
            ),
            xat21_gen_wrappers(Gk, al_cdr(Vs), U, Mr, Gam, St, al_cons(W, Acc))
    end.

%% Match clauses of a dispatcher: one arm per variant calling its wrapper on the receiver.
% -spec xat21_gen_arms(string(), any(), string(), any(), any(), any()) -> any().
xat21_gen_arms(Gk, Vs, U, Mr, Rest, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vs),
            xat21_gen_arms(
                Gk,
                al_cdr(Vs),
                U,
                Mr,
                Rest,
                al_cons([
                    [xat21_cname(Gk, al_at(V, 0)), '__xa_r'],
                    [xat21_wname(Gk, al_at(V, 0), U, xat21_lc(al_at(Mr, 0))) | al_cons('__xa_r', Rest)]
                ], Acc)
            )
    end.

%% Dispatcher def of one method: a total `match` over the closed set.
% -spec xat21_gen_dispatch(string(), any(), string(), any(), any(), any()) -> any().
xat21_gen_dispatch(Gk, Vs, U, Mr, Gam, Dsym) ->
    Ps = xat21_sub_params(al_at(Mr, 1), Dsym, Gam, true, nil),
    Names = xat21_arg_names(Ps, nil),
    xat21_mk_def(
        al_at(Mr, 0),
        Ps,
        xat21_assoc_subst(al_at(Mr, 2), Gam),
        nil,
        [match | al_cons(al_car(Names), xat21_gen_arms(Gk, Vs, U, Mr, al_cdr(Names), nil))]
    ).

%% `(:type A T)` items an impl of trait `u` for the data type carries.
xat21_gen_assoc_items(As, Gam, Vs, U, St, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> lists:reverse(Acc);
        false -> B = case maps:is_key(al_car(As), Gam) of
            true -> maps:get(al_car(As), Gam, nil);
            false -> case (Vs =:= nil orelse Vs =:= []) of
                true -> nil;
                false -> al_map_get_or(xat21_var_am(al_car(Vs), U, #{}, St), al_car(As), nil)
            end
        end,
        xat21_gen_assoc_items(
            al_cdr(As),
            Gam,
            Vs,
            U,
            St,
            case (B =:= nil orelse B =:= []) of
                true -> Acc;
                false -> al_cons([':type', al_sym(al_car(As)), B], Acc)
            end
        )
    end.

%% Dispatchers and wrappers for every method of one trait of the closure: `(cons impl-form wrappers)`.
% -spec xat21_gen_trait_impl(string(), any(), string(), any(), any(), any(), any()) -> any().
xat21_gen_trait_impl(Gk, Vs, U, Gam, Dsym, Pk, St) ->
    Tr = maps:get(U, al_at(St, 0), nil),
    Ms = al_at(Tr, 4),
    Ws = xat21_gen_all_wrappers(Gk, Vs, U, Ms, Gam, St, nil),
    Ds = xat21_gen_all_dispatch(Gk, Vs, U, Ms, Gam, Dsym, nil),
    Pkd = case (Pk =:= nil orelse Pk =:= []) of
        true -> nil;
        false -> [xat21_mk_def(Pk, [['__xa_v', Dsym]], Dsym, nil, '__xa_v')]
    end,
    Its = xat21_app(xat21_gen_assoc_items(al_at(Tr, 5), Gam, Vs, U, St, nil), xat21_app(Ds, Pkd)),
    al_cons([impl | al_cons([al_at(Tr, 0), Dsym], Its)], Ws).

%% Wrappers of every method.
% -spec xat21_gen_all_wrappers(string(), any(), string(), any(), any(), any(), any()) -> any().
xat21_gen_all_wrappers(Gk, Vs, U, Ms, Gam, St, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false ->
            xat21_gen_all_wrappers(
                Gk,
                Vs,
                U,
                al_cdr(Ms),
                Gam,
                St,
                xat21_gen_wrappers(Gk, Vs, U, al_car(Ms), Gam, St, Acc)
            )
    end.

%% Dispatchers of every method.
% -spec xat21_gen_all_dispatch(string(), any(), string(), any(), any(), any(), any()) -> any().
xat21_gen_all_dispatch(Gk, Vs, U, Ms, Gam, Dsym, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xat21_gen_all_dispatch(
                Gk,
                Vs,
                U,
                al_cdr(Ms),
                Gam,
                Dsym,
                al_cons(xat21_gen_dispatch(Gk, Vs, U, al_car(Ms), Gam, Dsym), Acc)
            )
    end.

%% Generated forms of one group: `(vec data-form impls wrappers)`; the packer goes on the group trait's impl.
% -spec xat21_gen_group(string(), any(), any(), any(), any()) -> any().
xat21_gen_group(Gk, G, Vs, Pk, St) ->
    Dsym = al_sym(xat21_dname(Gk)),
    xat21_gen_closure(
        Gk,
        Vs,
        xat21_closure([al_at(G, 0)], St, nil),
        al_at(G, 3),
        Dsym,
        Pk,
        al_at(G, 0),
        St,
        al_vec([xat21_gen_data(Gk, Vs), nil, nil])
    ).

%% Walk the supertrait closure generating one impl per trait.
% -spec xat21_gen_closure(string(), any(), any(), any(), any(), any(), string(), any(), any()) -> any().
xat21_gen_closure(Gk, Vs, Tls, Gam, Dsym, Pk, Tn, St, Acc) ->
    case (Tls =:= nil orelse Tls =:= []) of
        true -> Acc;
        false ->
            R = xat21_gen_trait_impl(
                Gk,
                Vs,
                al_car(Tls),
                Gam,
                Dsym,
                case (al_car(Tls) =:= Tn) of
                    true -> Pk;
                    false -> nil
                end,
                St
            ),
            xat21_gen_closure(
                Gk,
                Vs,
                al_cdr(Tls),
                Gam,
                Dsym,
                Pk,
                Tn,
                St,
                al_vec([al_at(Acc, 0), al_cons(al_car(R), al_at(Acc, 1)), xat21_app(al_cdr(R), al_at(Acc, 2))])
            )
    end.

%% True when a trait has a type-parameter pack site.
% -spec xat21_tparam_site_p(string(), any()) -> any().
xat21_tparam_site_p(Tn, Sites) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> nil;
        false -> case ((al_at(al_car(Sites), 1) =:= Tn) andalso (al_at(al_car(Sites), 2) =:= tparam)) of
            true -> al_car(Sites);
            false -> xat21_tparam_site_p(Tn, al_cdr(Sites))
        end
    end.

%% Concrete impl of the trait missing from the variants (a type-parameter pack must cover every impl), or nil.
xat21_uncovered_impl(Irs, Vs, St) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> nil;
        false -> case al_truthy(xat21_has_variant_p(Vs, xat21_ty_key(al_at(al_car(Irs), 1), St))) of
            true -> xat21_uncovered_impl(al_cdr(Irs), Vs, St);
            false -> al_car(Irs)
        end
    end.

%% Build the rewrite table over all groups: `(cons t (vec table gens pk-map))` or the first diagnostic.
%% table: group key -> `(vec data-sym ctor-map packer size closure)`; pk-map: trait -> `(vec packer data-sym ctor-map)`.
xat21_build_table(Gks, Groups, Sites, St, Mi, Whole, Used, Table, Gens, Pkm) ->
    case (Gks =:= nil orelse Gks =:= []) of
        true -> al_cons(true, al_vec([Table, lists:reverse(Gens), Pkm]));
        false ->
            Gk = al_car(Gks),
            G = maps:get(Gk, Groups, nil),
            Tn = al_at(G, 0),
            xat21_let_ok(
                (vr(xat21_check_group(G, Sites, St, Mi, Whole)))(),
                [begin
                    Vs = al_car(vr),
                    Tps = xat21_tparam_site_p(Tn, Sites),
                    Unc = case (Tps =:= nil orelse Tps =:= []) of
                        true -> nil;
                        false -> xat21_uncovered_impl(xat21_impls_of(Tn, al_at(St, 1), nil), Vs, St)
                    end,
                    Pk = case (Tps =:= nil orelse Tps =:= []) of
                        true -> nil;
                        false -> al_sym(xat21_fresh(("xadynpack-" ++ xat21_zenc(Tn) ++ "-"), Used, 0))
                    end,
                    Cm = xat21_ctor_map(Gk, Vs, #{}),
                    Dsym = al_sym(xat21_dname(Gk)),
                    case (not (Unc =:= nil orelse Unc =:= [])) of
                        true -> al_cons(nil, xat21_msg_d2(al_at(Tps, 7), al_at(Tps, 4), al_at(Tps, 3)));
                        false -> case ((not (Tps =:= nil orelse Tps =:= [])) andalso maps:is_key(Tn, Pkm)) of
                            true -> al_cons(nil, xat21_msg_d2(al_at(Tps, 7), al_at(Tps, 4), al_at(Tps, 3)));
                            false -> xat21_build_table(
                                al_cdr(Gks),
                                Groups,
                                Sites,
                                St,
                                Mi,
                                Whole,
                                case (Pk =:= nil orelse Pk =:= []) of
                                    true -> Used;
                                    false -> al_put(Used, al_str(Pk), true)
                                end,
                                al_put(Table, Gk, al_vec([Dsym, Cm, Pk, xat21_plen(Vs), xat21_closure([Tn], St, nil)])),
                                al_cons(xat21_gen_group(Gk, G, Vs, Pk, St), Gens),
                                case (Pk =:= nil orelse Pk =:= []) of
                                    true -> Pkm;
                                    false -> al_put(Pkm, Tn, al_vec([Pk, Dsym, Cm]))
                                end
                            )
                        end
                    end
                end]
            )
    end.

%% Add the packer signature to a trait form and packer defs to its concrete impls.
xat21_wire_pk(F, St, Pkm) ->
    case (al_truthy(xat21_form_p(F, "trait")) andalso
        al_pairp(al_nth(1, F)) andalso
        maps:is_key(xat21_lc(al_car(al_nth(1, F))), Pkm)) of
        true -> P = maps:get(xat21_lc(al_car(al_nth(1, F))), Pkm, nil),
        xat21_app(F, [[al_at(P, 0), [['__xa_v', al_car(al_cdr(al_nth(1, F)))]], '->', al_at(P, 1)]]);
        false -> case al_truthy(xat21_form_p(F, "impl")) of
            true -> Ir = xat21_parse_impl(F, al_at(St, 0)),
            case ((Ir =:= nil orelse Ir =:= []) orelse
                al_truthy(al_at(Ir, 6)) orelse
                (not maps:is_key(al_at(Ir, 0), Pkm))) of
                true -> F;
                false ->
                    P_1 = maps:get(al_at(Ir, 0), Pkm, nil),
                    C = al_map_get_or(al_at(P_1, 2), xat21_ty_key(al_at(Ir, 1), St), nil),
                    xat21_app(
                        F,
                        [xat21_mk_def(al_at(P_1, 0), [['__xa_v', al_at(Ir, 1)]], al_at(P_1, 1), nil, [C, '__xa_v'])]
                    )
            end;
            false -> F
        end
    end.

%% Rewrite pass output: dyn types replaced and packers wired, skipped forms untouched.
xat21_finish_forms(Fs, Skips, St, Table, Pkm, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xat21_finish_forms(
                al_cdr(Fs),
                al_cdr(Skips),
                St,
                Table,
                Pkm,
                al_cons(case al_truthy(al_car(Skips)) of
                    true -> al_car(Fs);
                    false -> xat21_wire_pk(xat21_rw_dyn(al_car(Fs), St, Table), St, Pkm)
                end, Acc)
            )
    end.

%% Call-graph node index of a program: `(cons nodes targets)`. nodes: label -> `(vec body user-p decreases-p)`;
%% targets: symbol -> labels it may call (a trait method name reaches every impl and default of that method).
xat21_cg_index(Forms, St, Nodes, Tg) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Nodes, Tg);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xat21_def_head_p(al_car(F))) andalso
                (xat21_plen(F) >= 3) andalso
                al_truthy(xat21_name_p(
                    case al_pairp(al_nth(1, F)) of
                        true -> al_car(al_nth(1, F));
                        false -> al_nth(1, F)
                    end
                ))) of
                true -> Sd = xat21_split_def(F),
                Lc = xat21_lc(al_at(Sd, 0)),
                Lb = ("def:" ++ Lc),
                xat21_cg_index(
                    al_cdr(Forms),
                    St,
                    al_put(Nodes, Lb, al_vec([
                        al_at(Sd, 4),
                        (not al_truthy(string_eq_at(Lc, 0, "__xa_dyn"))),
                        xat21_has_decreases_p(xat21_contracts(al_at(Sd, 4), nil))
                    ])),
                    al_put(Tg, Lc, [Lb])
                );
                false -> case al_truthy(xat21_form_p(F, "impl")) of
                    true -> Ir = xat21_parse_impl(F, al_at(St, 0)),
                    case (Ir =:= nil orelse Ir =:= []) of
                        true -> xat21_cg_index(al_cdr(Forms), St, Nodes, Tg);
                        false ->
                            R = xat21_cg_methods(
                                al_at(Ir, 5),
                                ("m:" ++ al_at(Ir, 0) ++ "|" ++ al_at(Ir, 2) ++ "|"),
                                (not al_truthy(string_eq_at(al_at(Ir, 2), 0, "__xa_dyn"))),
                                maps:get(al_at(Ir, 0), al_at(St, 0), nil),
                                Nodes,
                                Tg
                            ),
                            xat21_cg_index(al_cdr(Forms), St, al_car(R), al_cdr(R))
                    end;
                    false -> case (al_truthy(xat21_form_p(F, "trait")) andalso al_pairp(al_nth(1, F))) of
                        true -> R_1 = xat21_cg_methods(
                            xat21_trait_defaults(al_cdr(al_cdr(F)), nil),
                            ("dm:" ++ xat21_lc(al_car(al_nth(1, F))) ++ "|"),
                            true,
                            al_map_get_or(al_at(St, 0), xat21_lc(al_car(al_nth(1, F))), nil),
                            Nodes,
                            Tg
                        ),
                        xat21_cg_index(al_cdr(Forms), St, al_car(R_1), al_cdr(R_1));
                        false -> xat21_cg_index(al_cdr(Forms), St, Nodes, Tg)
                    end
                end
            end
    end.

%% Default method defs of trait items.
xat21_trait_defaults(Its, Acc) ->
    case (not (is_list(Its) andalso Its =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Its)) andalso al_truthy(xat21_def_head_p(al_car(al_car(Its))))) of
            true -> xat21_trait_defaults(al_cdr(Its), al_cons(al_car(Its), Acc));
            false -> xat21_trait_defaults(al_cdr(Its), Acc)
        end
    end.

%% Register method nodes; a method counts as measured when its def or the trait signature has `decreases`.
% -spec xat21_cg_methods(any(), string(), any(), any(), any(), any()) -> any().
xat21_cg_methods(Ds, Pfx, User, Tr, Nodes, Tg) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> al_cons(Nodes, Tg);
        false ->
            Sd = xat21_split_def(al_car(Ds)),
            Mlc = xat21_lc(al_at(Sd, 0)),
            Lb = (Pfx ++ Mlc),
            Dec = case xat21_has_decreases_p(xat21_contracts(al_at(Sd, 4), nil)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat21_sig_dec_p(Tr, Mlc)
            end,
            xat21_cg_methods(
                al_cdr(Ds),
                Pfx,
                User,
                Tr,
                al_put(Nodes, Lb, al_vec([al_at(Sd, 4), User, Dec])),
                al_put(Tg, Mlc, al_cons(Lb, al_map_get_or(Tg, Mlc, nil)))
            )
    end.

%% True when the trait signature of a method carries `decreases`.
% -spec xat21_sig_dec_p(any(), string()) -> boolean().
xat21_sig_dec_p(Tr, Mlc) ->
    case (Tr =:= nil orelse Tr =:= []) of
        true -> nil;
        false -> xat21_sig_dec_loop(al_at(Tr, 4), Mlc)
    end.

% -spec xat21_sig_dec_loop(any(), string()) -> boolean().
xat21_sig_dec_loop(Ms, Mlc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (xat21_lc(al_at(al_car(Ms), 0)) =:= Mlc) of
            true -> xat21_has_decreases_p(al_at(al_car(Ms), 4));
            false -> xat21_sig_dec_loop(al_cdr(Ms), Mlc)
        end
    end.

%% Successor labels of a node.
% -spec xat21_succ(string(), any()) -> any().
xat21_succ(Lb, Idx) ->
    N = al_map_get_or(al_car(Idx), Lb, nil),
    case (N =:= nil orelse N =:= []) of
        true -> nil;
        false -> xat21_succ_loop(maps:keys(xat21_syms(al_at(N, 0))), al_cdr(Idx), nil)
    end.

xat21_succ_loop(Ks, Tg, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xat21_succ_loop(al_cdr(Ks), Tg, xat21_app(al_map_get_or(Tg, al_car(Ks), nil), Acc))
    end.

%% Reachable labels from a stack (excluding nothing; `seen` is the visited set).
xat21_bfs(Stk, Idx, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Seen;
        false -> case maps:is_key(al_car(Stk), Seen) of
            true -> xat21_bfs(al_cdr(Stk), Idx, Seen);
            false -> xat21_bfs(
                xat21_app(xat21_succ(al_car(Stk), Idx), al_cdr(Stk)),
                Idx,
                al_put(Seen, al_car(Stk), true)
            )
        end
    end.

%% D8: for every dispatcher on a cycle, every user member of its cycle needs a `decreases` clause.
xat21_chk_d8(Lbs, Idx) ->
    case (Lbs =:= nil orelse Lbs =:= []) of
        true -> [true];
        false -> case (not (al_truthy(string_eq_at(al_car(Lbs), 0, "m:")) andalso
            (string_find(al_car(Lbs), "|__xa_dyn", 0) >= 0))) of
            true -> xat21_chk_d8(al_cdr(Lbs), Idx);
            false -> Fwd = xat21_bfs(xat21_succ(al_car(Lbs), Idx), Idx, #{}),
            case (not maps:is_key(al_car(Lbs), Fwd)) of
                true -> xat21_chk_d8(al_cdr(Lbs), Idx);
                false ->
                    Bad = xat21_d8_member(maps:keys(Fwd), al_car(Lbs), Idx),
                    case (Bad =:= nil orelse Bad =:= []) of
                        true -> xat21_chk_d8(al_cdr(Lbs), Idx);
                        false -> al_cons(nil, xat21_msg_d8(Bad, xat21_label_trait(al_car(Lbs))))
                    end
            end
        end
    end.

%% First unmeasured user member of the cycle through `disp`, by display name, or nil.
% -spec xat21_d8_member(any(), string(), any()) -> any().
xat21_d8_member(Ls, Disp, Idx) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            N = al_map_get_or(al_car(Idx), al_car(Ls), nil),
            case (not (N =:= nil orelse N =:= [])) of
                true ->
                    case al_truthy(al_at(N, 1)) of
                        true ->
                            ((not al_truthy(al_at(N, 2))) andalso
                                maps:is_key(Disp, xat21_bfs(xat21_succ(al_car(Ls), Idx), Idx, #{})));
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xat21_label_name(al_car(Ls));
            false -> xat21_d8_member(al_cdr(Ls), Disp, Idx)
        end
    end.

%% Display name of a node label (`def:f` -> `f`, `m:t|c|m` -> `m`).
% -spec xat21_label_name(string()) -> string().
xat21_label_name(Lb) ->
    I = xat21_last_bar(Lb, 0, -1),
    case (I >= 0) of
        true -> al_sub(Lb, al_wrap((I + 1)), al_len(Lb));
        false -> al_sub(Lb, al_wrap((string_find(Lb, ":", 0) + 1)), al_len(Lb))
    end.

%% Index of the last `|`.
% -spec xat21_last_bar(string(), integer(), integer()) -> integer().
xat21_last_bar(S, I, Last) ->
    case (I >= al_len(S)) of
        true -> Last;
        false -> case (al_at(S, I) =:= 124) of
            true -> xat21_last_bar(S, al_wrap((I + 1)), I);
            false -> xat21_last_bar(S, al_wrap((I + 1)), Last)
        end
    end.

%% Trait of a method label `m:t|c|m`.
% -spec xat21_label_trait(string()) -> string().
xat21_label_trait(Lb) ->
    al_sub(Lb, 2, string_find(Lb, "|", 0)).

%% Closed-set size a dispatch factor may split on: its own group, or the largest group whose closure holds the
%% method's trait when the receiver type is unknown; 0 for a statically known non-dyn receiver.
xat21_factor_size(F, Table, St) ->
    Raw = case (al_null(al_at(F, 2)) orelse al_vecp(al_at(F, 2))) of
        true -> al_at(F, 2);
        false -> xat21_norm_ty(al_at(F, 2), St, 16)
    end,
    Ty = begin
        Uq = xat21_unq(Raw),
        case (Uq =:= nil orelse Uq =:= []) of
            true -> Raw;
            false -> Uq
        end
    end,
    case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xat21_is(al_car(Ty), "dyn"))) of
        true -> G = al_map_get_or(Table, xat21_gkey(xat21_spec(al_car(al_cdr(Ty))), St), nil),
        case (G =:= nil orelse G =:= []) of
            true -> 0;
            false -> al_at(G, 3)
        end;
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> xat21_max_size(maps:keys(Table), Table, al_at(F, 1), 0);
            false -> 0
        end
    end.

%% Largest group size whose supertrait closure contains a trait.
% -spec xat21_max_size(any(), any(), string(), integer()) -> integer().
xat21_max_size(Ks, Table, Tn, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            G = maps:get(al_car(Ks), Table, nil),
            xat21_max_size(
                al_cdr(Ks),
                Table,
                Tn,
                case (al_truthy(xat21_smem_p(Tn, al_at(G, 4))) andalso (al_at(G, 3) > M)) of
                    true -> al_at(G, 3);
                    false -> M
                end
            )
    end.

%% D9: the product of dispatch splits within one context stays within the case-split budget.
xat21_chk_d9(Fs, Table, St, Prods) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> [true];
        false ->
            F = al_car(Fs),
            N = xat21_factor_size(F, Table, St),
            case (N =< 1) of
                true -> xat21_chk_d9(al_cdr(Fs), Table, St, Prods);
                false ->
                    P = al_wrap((al_map_get_or(Prods, al_at(F, 0), 1) * N)),
                    case (P > xat21_split_cap()) of
                        true -> al_cons(nil, xat21_msg_d9(al_at(F, 1), al_at(F, 0), P));
                        false -> xat21_chk_d9(al_cdr(Fs), Table, St, al_put(Prods, al_at(F, 0), P))
                    end
            end
    end.

%% True when any `dyn` or `pack-dyn` form occurs outside quoted data.
% -spec xat21_has_dyn_p(any()) -> boolean().
xat21_has_dyn_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xat21_has_dyn_p(al_cdr(Stk));
            false -> case al_truthy(xat21_is(al_car(al_car(Stk)), "quote")) of
                true -> xat21_has_dyn_p(al_cdr(Stk));
                false -> case (al_truthy(xat21_is(al_car(al_car(Stk)), "dyn")) orelse
                    al_truthy(xat21_is(al_car(al_car(Stk)), "pack-dyn"))) of
                    true -> true;
                    false -> xat21_has_dyn_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))])
                end
            end
        end
    end.

%% Generated forms flattened: data types first, then the rewritten program, then wrappers and impls.
xat21_gen_forms(Gens, Datas, Rest) ->
    case (Gens =:= nil orelse Gens =:= []) of
        true -> al_cons(lists:reverse(Datas), Rest);
        false ->
            xat21_gen_forms(
                al_cdr(Gens),
                al_cons(al_at(al_car(Gens), 0), Datas),
                xat21_app(al_at(al_car(Gens), 2), xat21_app(lists:reverse(al_at(al_car(Gens), 1)), Rest))
            )
    end.

%% Closed-world `dyn` elimination over a module-flattened, thread-expanded program. `pre` is the program before
%% module flattening (exports, imports and impl records for D6/D7); `reach` maps the lowercased names of reached
%% defs (nil: every def is reached). Returns `(cons t forms)` or `(cons nil diagnostic)`; a program with no reached
%% `dyn` is returned unchanged so the Wave-T18 checks keep their messages for unmodelled shapes.
xat21_dyn_desugar(Forms, Pre, Reach) ->
    xat21_dyn_desugar_nt(Forms, Pre, Reach, #{}).

%% `xat21-dyn-desugar` with the nominal newtype aliases `nts` (lowercased names) kept as distinct packed types.
xat21_dyn_desugar_nt(Forms, Pre, Reach, Nts) ->
    case (not al_truthy(xat21_has_dyn_p([Forms]))) of
        true -> al_cons(true, Forms);
        false ->
            St = xat21_collect_nt(Forms, Nts),
            W1 = xat21_walk_all(Forms, St, Reach, #{}, al_vec([nil, nil]), nil, nil, nil),
            case al_null(al_at(W1, 3)) of
                true -> al_cons(true, Forms);
                false ->
                    xat21_let_ok(
                        (tab(
                            xat21_build_table(
                                maps:keys(xat21_groups(al_at(W1, 3), #{})),
                                xat21_groups(al_at(W1, 3), #{}),
                                al_at(al_at(W1, 1), 0),
                                St,
                                xat21_mod_info(Pre, nil, nil, nil, nil),
                                xat21_whole_p(Forms),
                                xat21_syms(Forms),
                                #{},
                                nil,
                                #{}
                            )
                        ))(a__d9(xat21_chk_d9(al_at(al_at(W1, 1), 1), al_at(tab, 0), St, #{}))),
                        [begin
                            W2 = xat21_walk_all(Forms, St, Reach, al_at(tab, 0), al_vec([nil, nil]), nil, nil, nil),
                            Body = xat21_finish_forms(al_at(W2, 0), al_at(W2, 2), St, al_at(tab, 0), al_at(tab, 2), nil),
                            Gf = xat21_gen_forms(al_at(tab, 1), nil, nil),
                            Out = xat21_app(al_car(Gf), xat21_app(Body, xat21_rw_dyn_list(al_cdr(Gf), St, al_at(tab, 0), nil))),
                            Idx = xat21_cg_index(Out, xat21_collect_nt(Out, Nts), #{}, #{}),
                            xat21_let_ok((a__d8(xat21_chk_d8(maps:keys(al_car(Idx)), Idx)))(), [al_cons(true, Out)])
                        end]
                    )
            end
    end.

%% `alien-verify` entry (Section 5.1): closed-world dyn elimination before the Wave-T18 pass; `nts` names the Wave-T21
%% newtypes over a scalar, which `alien-verify` models as 0-arity aliases but packs as their own nominal types.
xan_t21_dyn_desugar(Forms, Pre, Reach, Nts) ->
    xat21_dyn_desugar_nt(Forms, Pre, Reach, Nts).

%% R1: an inline refinement type in a position that is not modelled.
% -spec xat21_msg_r1(any(), string()) -> string().
xat21_msg_r1(Ty, Ctx) ->
    ("Unmodelled refinement: inline refinement type " ++ format_sexp(Ty) ++ " nested inside " ++ Ctx ++ " is not supported; declare a (type ...) alias").

%% R2: a lambda outside `(funcall (lambda ...) args)`.
% -spec xat21_msg_r2(string()) -> string().
xat21_msg_r2(Ctx) ->
    ("Unmodelled refinement predicate in " ++ Ctx ++ ": a lambda is supported only as (funcall (lambda ...) args)").

%% R3: an impure or unmodelled operation in a predicate.
% -spec xat21_msg_r3(string(), any()) -> string().
xat21_msg_r3(Ctx, Op) ->
    ("Unmodelled refinement predicate in " ++ Ctx ++ ": " ++ xat21_lc(Op) ++ " is not a pure modelled operation").

%% Free name in an inline refinement predicate (the binder-only rule's message, widened to the inline scope).
% -spec xat21_msg_free(string(), any()) -> string().
xat21_msg_free(Ctx, N) ->
    ("Refinement predicate in " ++ Ctx ++ " uses the free name '" ++ xat21_lc(N) ++ "'; an inline refinement may mention only its binder, the parameters, result and its own let-bound names").

%% Reserved binder spelling.
% -spec xat21_msg_reserved(any()) -> string().
xat21_msg_reserved(B) ->
    ("Invalid binder " ++ xat21_lc(B) ++ ": the __xa_ prefix is reserved").

%% Duplicate binder in a predicate `let` or `lambda`.
% -spec xat21_msg_dup(string(), any(), string(), string()) -> string().
xat21_msg_dup(What, Nm, Form, Ctx) ->
    ("Duplicate " ++ What ++ " " ++ xat21_lc(Nm) ++ " in " ++ Form ++ " in " ++ Ctx).

%% True for a user binder spelled with the reserved `__xa_` prefix.
% -spec xat21_reserved_p(any()) -> boolean().
xat21_reserved_p(B) ->
    case al_truthy(xat21_name_p(B)) of
        true ->
            string_eq_at(xat21_lc(B), 0, "__xa_");
        false -> nil
    end.

%% True for a binder name the compiler refuses with "Forbidden internal compiler op" (a refinement binder, a `let`,
%% `let*` or `par-let` name, a lambda, `mv-let` or `bind` binder, a pattern variable): a reserved name, or `quote`,
%% which it cannot bind, so both tools would otherwise verify a program that never builds.
% -spec xat21_pred_binder_bad_p(any()) -> boolean().
xat21_pred_binder_bad_p(B) ->
    case xat21_reserved_p(B) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xat21_name_p(B)) of true -> (xat21_lc(B) =:= "quote"); false -> nil end
    end.

%% Refusal text for xat21-pred-binder-bad-p.
% -spec xat21_msg_pred_binder(any()) -> string().
xat21_msg_pred_binder(B) ->
    case al_truthy(xat21_reserved_p(B)) of
        true -> xat21_msg_reserved(B);
        false -> "Invalid binder quote: the compiler cannot bind the name of the quote form"
    end.

%% True for a two-element `(quote x)` form, which the compiler's declaration check reads as a quoted type.
% -spec xat21_quote_form_p(any()) -> boolean().
xat21_quote_form_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xat21_is(al_car(X), "quote")) of
                true ->
                    (al_pairp(al_cdr(X)) andalso al_null(al_cdr(al_cdr(X))));
                false -> nil
            end;
        false -> nil
    end.

%% True when the symbol `quote` occurs in a declaration (a parameter spec or a return type) outside a two-element
%% `(quote x)` form: the compiler refuses it there, while a plain `(quote T)` parameter passes as a quoted type.
% -spec xat21_decl_quote_p(any()) -> boolean().
xat21_decl_quote_p(D) ->
    case al_truthy(xat21_name_p(D)) of
        true -> xat21_is(D, "quote");
        false -> case ((not (is_list(D) andalso D =/= [])) orelse al_truthy(xat21_quote_form_p(D))) of
            true -> nil;
            false -> xat21_decl_quote_list_p(D)
        end
    end.

%% `xat21-decl-quote-p` over each element of a list (a dotted tail included); a tail such as the `(quote 0)` of
%% `(> quote 0)` is never read as a quoted form.
% -spec xat21_decl_quote_list_p(any()) -> boolean().
xat21_decl_quote_list_p(Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case xat21_decl_quote_p(al_car(Xs)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat21_decl_quote_list_p(al_cdr(Xs))
            end;
        false -> xat21_decl_quote_p(Xs)
    end.

%% Refusal text for a signature that uses `quote` where the compiler's declaration check refuses it.
% -spec xat21_msg_decl_quote(string()) -> string().
xat21_msg_decl_quote(Ctx) ->
    ("Invalid quote in the signature of " ++ Ctx ++ ": the compiler refuses the quote symbol in a parameter or return type").

%% Declared parameterized type names (lowercased) of a program, modules included.
xat21_param_types(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Forms)) andalso al_truthy(xat21_is(al_car(al_car(Forms)), "module"))) of
            true -> xat21_param_types(al_cdr(Forms), xat21_param_types(al_cdr(al_cdr(al_car(Forms))), Acc));
            false -> case (al_pairp(al_car(Forms)) andalso
                al_pairp(al_cdr(al_car(Forms))) andalso
                al_pairp(al_nth(1, al_car(Forms))) andalso
                (al_truthy(xat21_is(al_car(al_car(Forms)), "struct")) orelse
                    al_truthy(xat21_is(al_car(al_car(Forms)), "defstruct")) orelse
                    al_truthy(xat21_is(al_car(al_car(Forms)), "data")) orelse
                    al_truthy(xat21_is(al_car(al_car(Forms)), "type"))) andalso
                al_truthy(xat21_name_p(al_car(al_nth(1, al_car(Forms)))))) of
                true -> xat21_param_types(al_cdr(Forms), al_put(Acc, xat21_lc(al_car(al_nth(1, al_car(Forms)))), true));
                false -> xat21_param_types(al_cdr(Forms), Acc)
            end
        end
    end.

%% Builtin and syntax type names a refinement binder may not take.
% -spec xat21_builtin_ty_p(any()) -> boolean().
xat21_builtin_ty_p(X) ->
    S = xat21_lc(X),
    case xat21_type_head_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((S =:= "i64") orelse
                (S =:= "int") orelse
                (S =:= "num") orelse
                (S =:= "number") orelse
                (S =:= "f64") orelse
                (S =:= "str") orelse
                (S =:= "bool") orelse
                (S =:= "sym") orelse
                (S =:= "any") orelse
                (S =:= "fixnum") orelse
                (S =:= "nil") orelse
                (S =:= "t"))
    end.

%% True for the inline refinement shape `(T b p1 ... pk)`: an atomic base (never a container head or a declared
%% parameterized type), a binder symbol that is not a type name, and one or more predicate lists.
% -spec xat21_refine_shape_p(any(), any()) -> boolean().
xat21_refine_shape_p(Ty, Ptys) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case al_truthy(xat21_plist_p(Ty)) of
                true ->
                    case (xat21_plen(Ty) >= 3) of
                        true ->
                            case al_truthy(xat21_name_p(al_car(Ty))) of
                                true ->
                                    case (not al_truthy(xat21_type_head_p(al_car(Ty)))) of
                                        true ->
                                            case (not maps:is_key(xat21_lc(al_car(Ty)), Ptys)) of
                                                true ->
                                                    case (not maps:is_key(xat21_base(xat21_lc(al_car(Ty))), Ptys)) of
                                                        true ->
                                                            case (not al_truthy(string_eq_at(xat21_lc(al_car(Ty)), 0, "!"))) of
                                                                true ->
                                                                    case al_truthy(xat21_name_p(al_car(al_cdr(Ty)))) of
                                                                        true ->
                                                                            case (not al_truthy(xat21_builtin_ty_p(al_car(al_cdr(Ty))))) of
                                                                                true ->
                                                                                    xat21_all_lists_p(al_cdr(al_cdr(Ty)));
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

%% True when every element is a non-empty proper list.
% -spec xat21_all_lists_p(any()) -> boolean().
xat21_all_lists_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xat21_plist_p(al_car(Xs)))) of
            true -> xat21_all_lists_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% First inline refinement nested anywhere inside a type (below its top), or nil.
xat21_nested_refine(Ty, Ptys) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> nil;
        false -> case (not al_truthy(xat21_plist_p(Ty))) of
            true -> nil;
            false -> xat21_nested_list(al_cdr(Ty), Ptys)
        end
    end.

xat21_nested_list(Xs, Ptys) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xat21_refine_shape_p(al_car(Xs), Ptys)) of
            true -> al_car(Xs);
            false -> A = xat21_nested_refine(al_car(Xs), Ptys),
            case (A =:= nil orelse A =:= []) of
                true -> xat21_nested_list(al_cdr(Xs), Ptys);
                false -> A
            end
        end
    end.

%% Heads a refinement predicate may never use (effects, mutation, dynamic calls): R3.
% -spec xat21_impure_head_p(any()) -> boolean().
xat21_impure_head_p(H) ->
    S = xat21_lc(H),
    ((S =:= "setq") orelse
        (S =:= "set!") orelse
        (S =:= "while") orelse
        (S =:= "funcall") orelse
        (S =:= "apply") orelse
        (S =:= "print") orelse
        (S =:= "println") orelse
        (S =:= "prin1") orelse
        (S =:= "write-file") orelse
        (S =:= "read-file") orelse
        (S =:= "sys-exec") orelse
        (S =:= "spawn") orelse
        (S =:= "send") orelse
        (S =:= "recv") orelse
        (S =:= "future") orelse
        (S =:= "await") orelse
        (S =:= "defvar") orelse
        (S =:= "error") orelse
        (S =:= "xa-try") orelse
        (S =:= "vec-set!") orelse
        (S =:= "put!") orelse
        (S =:= "push!")).

%% Binding builtins outside the Section 5.5 predicate grammar: the renamer never freshens their binders, so a
%% substituted subject or a renamed `let` name could land inside one and read the wrong binding (R3).
% -spec xat21_binder_head_p(any()) -> boolean().
xat21_binder_head_p(H) ->
    S = xat21_lc(H),
    ((S =:= "if-some") orelse
        (S =:= "when-some") orelse
        (S =:= "if-match") orelse
        (S =:= "when-match") orelse
        (S =:= "recv-match")).

%% Kind test of a typed lambda parameter (the compiler's parameter guard), or nil for an unsupported type (R2).
xat21_kind_test(Ty, V) ->
    S = case al_truthy(xat21_name_p(Ty)) of
        true -> xat21_lc(Ty);
        false -> ""
    end,
    case ((S =:= "i64") orelse (S =:= "fixnum")) of
        true -> [fixnump, V];
        false -> case (S =:= "int") of
            true -> [integerp, V];
            false -> case ((S =:= "num") orelse (S =:= "number")) of
                true -> [numberp, V];
                false -> case (S =:= "str") of
                    true -> [stringp, V];
                    false -> case (S =:= "sym") of
                        true -> [symbolp, V];
                        false -> case (S =:= "any") of
                            true -> true;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Rename/reduce state: `(vec used counter param-types)` (param-types: lowercased parameter -> type key, used to
%% drop a kind test the parameter guard already established); results are `(cons t (cons expr state))` or `(cons nil msg)`.
xat21_fresh_sym(Rs) ->
    S = xat21_fresh("__xa_rf", al_at(Rs, 0), al_at(Rs, 1)),
    al_cons(al_sym(S), al_vec([al_put(al_at(Rs, 0), S, true), al_wrap((al_at(Rs, 1) + 1)), al_at(Rs, 2)])).

%% Beta-reduce, rename and purity-check a predicate under renaming map `ren` (lowercased old -> new symbol).
% -spec xat21_rp(any(), any(), any(), string()) -> any().
xat21_rp(E, Ren, Rs, Ctx) ->
    case al_truthy(xat21_name_p(E)) of
        true -> [true | al_cons(al_map_get_or(Ren, xat21_lc(E), E), Rs)];
        false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xat21_plist_p(E)))) of
            true -> [true | al_cons(E, Rs)];
            false -> case al_truthy(xat21_is(al_car(E), "quote")) of
                true -> [true | al_cons(E, Rs)];
                false -> case al_pairp(al_car(E)) of
                    true -> case al_truthy(xat21_form_p(al_car(E), "lambda")) of
                        true -> al_cons(nil, xat21_msg_r2(Ctx));
                        false -> xat21_rp_list(E, Ren, Rs, Ctx, nil)
                    end;
                    false -> case al_truthy(xat21_is(al_car(E), "lambda")) of
                        true -> al_cons(nil, xat21_msg_r2(Ctx));
                        false -> case (al_truthy(xat21_is(al_car(E), "funcall")) andalso
                            al_pairp(al_cdr(E)) andalso
                            al_truthy(xat21_form_p(al_car(al_cdr(E)), "lambda"))) of
                            true -> xat21_rp_beta(E, Ren, Rs, Ctx);
                            false -> case al_truthy(xat21_impure_head_p(al_car(E))) of
                                true -> al_cons(nil, xat21_msg_r3(Ctx, al_car(E)));
                                false -> case ((al_truthy(xat21_is(al_car(E), "let")) orelse al_truthy(xat21_is(al_car(E), "let*"))) andalso
                                    (xat21_plen(E) >= 3) andalso
                                    al_truthy(xat21_plist_p(al_car(al_cdr(E))))) of
                                    true -> xat21_rp_let(E, Ren, Rs, Ctx);
                                    false -> case (al_truthy(xat21_is(al_car(E), "par-let")) orelse
                                        al_truthy(xat21_is(al_car(E), "mv-let")) orelse
                                        al_truthy(xat21_is(al_car(E), "bind")) orelse
                                        al_truthy(xat21_is(al_car(E), "match")) orelse
                                        al_truthy(xat21_is(al_car(E), "case")) orelse
                                        al_truthy(xat21_binder_head_p(al_car(E)))) of
                                        true -> al_cons(nil, xat21_msg_r3(Ctx, al_car(E)));
                                        false -> case al_truthy(xat21_is(al_car(E), "cond")) of
                                            true -> xat21_rp_cond(al_cdr(E), Ren, Rs, Ctx, nil);
                                            false -> xat21_let_ok(
                                                (r(xat21_rp_list(al_cdr(E), Ren, Rs, Ctx, nil)))(),
                                                [begin
                                                    Hd = case (al_truthy(xat21_name_p(al_car(E))) andalso (not al_truthy(xat21_special_head_p(al_car(E))))) of
                                                        true -> al_map_get_or(Ren, xat21_lc(al_car(E)), al_car(E));
                                                        false -> al_car(E)
                                                    end,
                                                    [true | al_cons(al_cons(Hd, al_car(r)), al_cdr(r))]
                                                end]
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

%% `xat21-rp` over a list.
% -spec xat21_rp_list(any(), any(), any(), string(), any()) -> any().
xat21_rp_list(Es, Ren, Rs, Ctx, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), Rs)];
        false ->
            xat21_let_ok(
                (r(xat21_rp(al_car(Es), Ren, Rs, Ctx)))(),
                [xat21_rp_list(al_cdr(Es), Ren, al_cdr(r), Ctx, al_cons(al_car(r), Acc))]
            )
    end.

%% `cond` clauses: every clause element, its test included, is a value position (renamed like any other).
% -spec xat21_rp_cond(any(), any(), any(), string(), any()) -> any().
xat21_rp_cond(Cs, Ren, Rs, Ctx, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> [true | al_cons(al_cons('cond', lists:reverse(Acc)), Rs)];
        false -> case (al_pairp(al_car(Cs)) andalso al_truthy(xat21_plist_p(al_car(Cs)))) of
            true -> xat21_let_ok(
                (r(xat21_rp_list(al_car(Cs), Ren, Rs, Ctx, nil)))(),
                [xat21_rp_cond(al_cdr(Cs), Ren, al_cdr(r), Ctx, al_cons(al_car(r), Acc))]
            );
            false -> al_cons(nil, xat21_msg_r3(Ctx, 'cond'))
        end
    end.

%% Rename `let` / `let*` binders: initializers under the outer (let) or growing (let*) map, bodies under the new one.
% -spec xat21_rp_let(any(), any(), any(), string()) -> any().
xat21_rp_let(E, Ren, Rs, Ctx) ->
    xat21_let_ok(
        (bs(xat21_rp_binds(al_car(al_cdr(E)), Ren, Ren, Rs, Ctx, xat21_is(al_car(E), "let*"), #{}, nil)))(),
        [begin
            Ren2 = al_at(bs, 1),
            Rs2 = al_at(bs, 2),
            xat21_let_ok(
                (body(xat21_rp_list(al_cdr(al_cdr(E)), Ren2, Rs2, Ctx, nil)))(),
                [[true | al_cons([al_car(E) | al_cons(al_at(bs, 0), al_car(body))], al_cdr(body))]]
            )
        end]
    ).

%% Binding list renaming: `(cons t (vec binds new-map state))`.
% -spec xat21_rp_binds(any(), any(), any(), any(), string(), any(), any(), any()) -> any().
xat21_rp_binds(Bs, Ren0, Ren, Rs, Ctx, Seq, Seen, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Acc), Ren, Rs]));
        false ->
            B = al_car(Bs),
            Nm = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B))) of
                true -> al_car(al_car(B));
                false -> case (is_list(B) andalso B =/= []) of
                    true -> al_car(B);
                    false -> B
                end
            end,
            case (not ((is_list(B) andalso B =/= []) andalso al_truthy(xat21_name_p(Nm)) andalso al_pairp(al_cdr(B)))) of
                true -> al_cons(nil, xat21_msg_r3(Ctx, 'let'));
                false -> case al_truthy(xat21_pred_binder_bad_p(Nm)) of
                    true -> al_cons(nil, xat21_msg_pred_binder(Nm));
                    false -> case ((not al_truthy(Seq)) andalso maps:is_key(xat21_lc(Nm), Seen)) of
                        true -> al_cons(nil, xat21_msg_dup("binding", Nm, "let", Ctx));
                        false -> case (al_pairp(al_car(B)) andalso
                            al_pairp(al_cdr(al_car(B))) andalso
                            al_truthy(xat21_refine_shape_p(al_car(al_cdr(al_car(B))), #{}))) of
                            true -> al_cons(nil, xat21_msg_r1(al_car(al_cdr(al_car(B))), Ctx));
                            false -> xat21_let_ok(
                                (iv(
                                    xat21_rp(
                                        al_nth(1, B),
                                        case al_truthy(Seq) of
                                            true -> Ren;
                                            false -> Ren0
                                        end,
                                        Rs,
                                        Ctx
                                    )
                                ))(),
                                [begin
                                    Fr = xat21_fresh_sym(al_cdr(iv)),
                                    Nb = case al_pairp(al_car(B)) of
                                        true -> [al_cons(al_car(Fr), al_cdr(al_car(B))), al_car(iv)];
                                        false -> [al_car(Fr), al_car(iv)]
                                    end,
                                    xat21_rp_binds(
                                        al_cdr(Bs),
                                        Ren0,
                                        al_put(Ren, xat21_lc(Nm), al_car(Fr)),
                                        al_cdr(Fr),
                                        Ctx,
                                        Seq,
                                        al_put(Seen, xat21_lc(Nm), true),
                                        al_cons(Nb, Acc)
                                    )
                                end]
                            )
                        end
                    end
                end
            end
    end.

%% Reduce `(funcall (lambda (p ...) body...) a ...)` to `let`, typed parameters keeping their kind test (R2 for
%% arity mismatch, `&rest`, a return annotation, a refined or unsupported parameter type).
% -spec xat21_rp_beta(any(), any(), any(), string()) -> any().
xat21_rp_beta(E, Ren, Rs, Ctx) ->
    Lam = al_car(al_cdr(E)),
    Ps = al_nth(1, Lam),
    Args = al_cdr(al_cdr(E)),
    Body = al_cdr(al_cdr(Lam)),
    case ((not al_truthy(xat21_plist_p(Ps))) orelse
        (not (xat21_plen(Ps) =:= xat21_plen(Args))) orelse
        (Body =:= nil orelse Body =:= []) orelse
        ((is_list(Body) andalso Body =/= []) andalso al_truthy(xat21_is(al_car(Body), "->")))) of
        true -> al_cons(nil, xat21_msg_r2(Ctx));
        false -> xat21_let_ok(
            (ra(xat21_rp_list(Args, Ren, Rs, Ctx, nil)))(bs(xat21_beta_binds(Ps, al_car(ra), nil, nil, Ctx, al_at(al_cdr(ra), 2), #{}))),
            [xat21_rp_beta_bind(
                al_car(bs),
                xat21_and_tests(
                    al_cdr(bs),
                    case al_null(al_cdr(Body)) of
                        true -> al_car(Body);
                        false -> al_cons(progn, Body)
                    end
                ),
                Ren,
                al_cdr(ra),
                Ctx,
                nil
            )]
        )
    end.

%% Bind the already-renamed arguments of a reduced lambda to fresh names (the arguments are never walked twice) and
%% rename, reduce and check the body under the extended map: `(cons t (cons (let ...) rs))`.
% -spec xat21_rp_beta_bind(any(), any(), any(), any(), string(), any()) -> any().
xat21_rp_beta_bind(Binds, Body, Ren, Rs, Ctx, Acc) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true ->
            xat21_let_ok(
                (rb(xat21_rp(Body, Ren, Rs, Ctx)))(),
                [[true | al_cons(['let', lists:reverse(Acc), al_car(rb)], al_cdr(rb))]]
            );
        false ->
            Fr = xat21_fresh_sym(Rs),
            xat21_rp_beta_bind(
                al_cdr(Binds),
                Body,
                al_put(Ren, xat21_lc(al_car(al_car(Binds))), al_car(Fr)),
                al_cdr(Fr),
                Ctx,
                al_cons([al_car(Fr), al_car(al_cdr(al_car(Binds)))], Acc)
            )
    end.

%% Let bindings and kind tests of a reduced lambda: `(cons t (cons binds tests))`.
% -spec xat21_beta_binds(any(), any(), any(), any(), string(), any(), any()) -> any().
xat21_beta_binds(Ps, Args, Bs, Ts, Ctx, Pts, Seen) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [true | al_cons(lists:reverse(Bs), lists:reverse(Ts))];
        false ->
            P = al_car(Ps),
            Nm = case ((is_list(P) andalso P =/= []) andalso (xat21_plen(P) =:= 2)) of
                true -> al_car(P);
                false -> P
            end,
            Ty = case ((is_list(P) andalso P =/= []) andalso (xat21_plen(P) =:= 2)) of
                true -> al_car(al_cdr(P));
                false -> nil
            end,
            case ((not al_truthy(xat21_name_p(Nm))) orelse al_truthy(xat21_is(Nm, "&rest"))) of
                true -> al_cons(nil, xat21_msg_r2(Ctx));
                false -> case al_truthy(xat21_pred_binder_bad_p(Nm)) of
                    true -> al_cons(nil, xat21_msg_pred_binder(Nm));
                    false -> case maps:is_key(xat21_lc(Nm), Seen) of
                        true -> al_cons(nil, xat21_msg_dup("parameter", Nm, "lambda", Ctx));
                        false -> case (not (is_list(P) andalso P =/= [])) of
                            true -> xat21_beta_binds(
                                al_cdr(Ps),
                                al_cdr(Args),
                                al_cons([Nm, al_car(Args)], Bs),
                                Ts,
                                Ctx,
                                Pts,
                                al_put(Seen, xat21_lc(Nm), true)
                            );
                            false -> case (not al_null(xat21_kind_test(Ty, Nm))) of
                                true -> xat21_beta_binds(
                                    al_cdr(Ps),
                                    al_cdr(Args),
                                    al_cons([Nm, al_car(Args)], Bs),
                                    begin
                                        K = xat21_kind_test(Ty, Nm),
                                        case ((K =:= true) orelse al_truthy(xat21_guarded_p(al_car(Args), Ty, Pts))) of
                                            true -> Ts;
                                            false -> al_cons(K, Ts)
                                        end
                                    end,
                                    Ctx,
                                    Pts,
                                    al_put(Seen, xat21_lc(Nm), true)
                                );
                                false -> al_cons(nil, xat21_msg_r2(Ctx))
                            end
                        end
                    end
                end
            end
    end.

%% `(and tests... body)` or `body` alone.
xat21_and_tests(Ts, Body) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Body;
        false -> al_cons('and', xat21_app(Ts, [Body]))
    end.

%% Scope-aware free-name scan (Section 5.5 rule 1): the first symbol in a value position (never a call head,
%% never quoted data, never a keyword) that is neither in `bound` nor bound by an enclosing predicate `let` /
%% `let*` (whose initializers are checked outside their own binding), or nil.
xat21_pred_free(E, Bound) ->
    case al_truthy(xat21_name_p(E)) of
        true -> case (maps:is_key(xat21_lc(E), Bound) orelse al_truthy(string_eq_at(xat21_lc(E), 0, ":"))) of
            true -> nil;
            false -> E
        end;
        false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xat21_plist_p(E)))) of
            true -> nil;
            false -> case al_truthy(xat21_is(al_car(E), "quote")) of
                true -> nil;
                false -> case ((al_truthy(xat21_is(al_car(E), "let")) orelse al_truthy(xat21_is(al_car(E), "let*"))) andalso
                    (xat21_plen(E) >= 3) andalso
                    al_truthy(xat21_plist_p(al_car(al_cdr(E))))) of
                    true -> xat21_pred_free_let(al_car(al_cdr(E)), al_cdr(al_cdr(E)), Bound, Bound, xat21_is(al_car(E), "let*"));
                    false -> case al_truthy(xat21_is(al_car(E), "cond")) of
                        true -> xat21_pred_free_cond(al_cdr(E), Bound);
                        false -> case al_pairp(al_car(E)) of
                            true -> xat21_pred_free_list(E, Bound);
                            false -> xat21_pred_free_list(al_cdr(E), Bound)
                        end
                    end
                end
            end
        end
    end.

%% Free-name scan over a list.
xat21_pred_free_list(Xs, Bound) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> A = xat21_pred_free(al_car(Xs), Bound),
        case (A =:= nil orelse A =:= []) of
            true -> xat21_pred_free_list(al_cdr(Xs), Bound);
            false -> A
        end
    end.

%% Free-name scan over `cond` clauses: clause tests and bodies are all value positions.
xat21_pred_free_cond(Cs, Bound) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cs)) andalso al_truthy(xat21_plist_p(al_car(Cs)))) of
            true -> A = xat21_pred_free_list(al_car(Cs), Bound),
            case (A =:= nil orelse A =:= []) of
                true -> xat21_pred_free_cond(al_cdr(Cs), Bound);
                false -> A
            end;
            false -> A_1 = xat21_pred_free(al_car(Cs), Bound),
            case (A_1 =:= nil orelse A_1 =:= []) of
                true -> xat21_pred_free_cond(al_cdr(Cs), Bound);
                false -> A_1
            end
        end
    end.

%% Free-name scan of a `let` / `let*`.
xat21_pred_free_let(Bs, Body, Outer, Bound, Seq) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> xat21_pred_free_list(Body, Bound);
        false ->
            B = al_car(Bs),
            Nm = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B))) of
                true -> al_car(al_car(B));
                false -> case (is_list(B) andalso B =/= []) of
                    true -> al_car(B);
                    false -> B
                end
            end,
            A = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true ->
                    xat21_pred_free(
                        al_nth(1, B),
                        case al_truthy(Seq) of
                            true -> Bound;
                            false -> Outer
                        end
                    );
                false -> nil
            end,
            case (not (A =:= nil orelse A =:= [])) of
                true -> A;
                false -> xat21_pred_free_let(al_cdr(Bs), Body, Outer, xat21_env_bind_set(Bound, Nm), Seq)
            end
    end.

%% Add a name to a bound set.
xat21_env_bind_set(Bound, Nm) ->
    case al_truthy(xat21_name_p(Nm)) of
        true -> al_put(Bound, xat21_lc(Nm), true);
        false -> Bound
    end.

%% Delegation target of the binder-only alias / field checks: the first free name of a predicate list closed over
%% `binders` (a list of symbols), with predicate-local `let` names bound in their bodies.
xat21_pred_free_bad(Preds, Binders) ->
    xat21_pred_free_list(Preds, xat21_names_set(Binders, #{})).

xat21_names_set(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xat21_names_set(al_cdr(Xs), xat21_env_bind_set(Acc, al_car(Xs)))
    end.

%% Substitute a symbol in value positions of an expression, preserving special-form heads, quotes, and let/let* shadowing.
xat21_subst_sym(E, From, To) ->
    case (al_truthy(xat21_name_p(E)) andalso (xat21_lc(E) =:= xat21_lc(From))) of
        true -> To;
        false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xat21_plist_p(E)))) of
            true -> E;
            false -> case al_truthy(xat21_is(al_car(E), "quote")) of
                true -> E;
                false -> case ((al_truthy(xat21_is(al_car(E), "let")) orelse al_truthy(xat21_is(al_car(E), "let*"))) andalso
                    (xat21_plen(E) >= 3) andalso
                    al_truthy(xat21_plist_p(al_car(al_cdr(E))))) of
                    true -> IsStar = xat21_is(al_car(E), "let*"),
                    Br = xat21_subst_binds(al_car(al_cdr(E)), From, To, IsStar, nil, nil),
                    Nbs = al_car(Br),
                    Shad = al_cdr(Br),
                    Nbody = case al_truthy(Shad) of
                        true -> al_cdr(al_cdr(E));
                        false -> xat21_subst_list(al_cdr(al_cdr(E)), From, To, nil)
                    end,
                    [al_car(E) | al_cons(Nbs, Nbody)];
                    false -> case al_truthy(xat21_is(al_car(E), "cond")) of
                        true -> al_cons(al_car(E), xat21_subst_cond(al_cdr(E), From, To, nil));
                        false -> case (al_truthy(xat21_name_p(al_car(E))) andalso al_truthy(xat21_special_head_p(al_car(E)))) of
                            true -> al_cons(al_car(E), xat21_subst_list(al_cdr(E), From, To, nil));
                            false -> xat21_subst_list(E, From, To, nil)
                        end
                    end
                end
            end
        end
    end.

%% Value-position substitution over `cond` clauses: every clause element (test included) is a value expression.
xat21_subst_cond(Cs, From, To, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Cs)) andalso al_truthy(xat21_plist_p(al_car(Cs)))) of
            true -> xat21_subst_cond(al_cdr(Cs), From, To, al_cons(xat21_subst_list(al_car(Cs), From, To, nil), Acc));
            false -> xat21_subst_cond(al_cdr(Cs), From, To, al_cons(xat21_subst_sym(al_car(Cs), From, To), Acc))
        end
    end.

%% Value-position substitution over a list of expressions.
xat21_subst_list(Xs, From, To, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xat21_subst_list(al_cdr(Xs), From, To, al_cons(xat21_subst_sym(al_car(Xs), From, To), Acc))
    end.

%% Binder symbol name of a `let` / `let*` entry (`x` or `(x T)`), or nil.
xat21_bind_lhs_name(Lhs) ->
    case al_truthy(xat21_name_p(Lhs)) of
        true -> Lhs;
        false -> case ((is_list(Lhs) andalso Lhs =/= []) andalso al_truthy(xat21_name_p(al_car(Lhs)))) of
            true -> al_car(Lhs);
            false -> nil
        end
    end.

%% Value-position substitution over `let` / `let*` binding initializers, stopping when `let*` shadows `from`.
%% Returns `(cons rewritten-binds shadowed-p)`.
xat21_subst_binds(Bs, From, To, IsStar, Shad, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(lists:reverse(Acc), Shad);
        false ->
            B = al_car(Bs),
            Nb = case ((is_list(B) andalso B =/= []) andalso
                al_pairp(al_cdr(B)) andalso
                (not (al_truthy(IsStar) andalso al_truthy(Shad)))) of
                true -> [al_car(B) | al_cons(xat21_subst_sym(al_nth(1, B), From, To), al_cdr(al_cdr(B)))];
                false -> B
            end,
            Bn = case (is_list(B) andalso B =/= []) of
                true -> xat21_bind_lhs_name(al_car(B));
                false -> nil
            end,
            Nshad = case Shad of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((not (Bn =:= nil orelse Bn =:= [])) andalso (xat21_lc(Bn) =:= xat21_lc(From)))
            end,
            xat21_subst_binds(al_cdr(Bs), From, To, IsStar, Nshad, al_cons(Nb, Acc))
    end.

%% Rename, reduce and substitute an inline refinement's predicates into one conjunction: `(cons t (cons q rs))`.
% -spec xat21_rf_conj(any(), any(), any(), any(), any(), string()) -> any().
xat21_rf_conj(Preds, Binder, Subj, Base, Rs, Ctx) ->
    xat21_let_ok(
        (r(xat21_rp_list(Preds, #{}, xat21_rs_with(Rs, xat21_lc(Binder), Base), Ctx, nil)))(),
        [begin
            Ps = xat21_subst_list(al_car(r), Binder, Subj, nil),
            [true | al_cons(case al_null(al_cdr(Ps)) of
            true -> al_car(Ps);
            false -> al_cons('and', Ps)
        end, al_vec([al_at(al_cdr(r), 0), al_at(al_cdr(r), 1), al_at(Rs, 2)]))]
        end]
    ).

%% State with one name's static type (lowercased) set in the parameter-type map, or removed when the type is not a
%% plain name, so a stale outer type never vouches for a kind test.
% -spec xat21_rs_with(any(), string(), any()) -> any().
xat21_rs_with(Rs, Nm, Ty) ->
    M = case al_null(al_at(Rs, 2)) of
        true -> #{};
        false -> al_at(Rs, 2)
    end,
    al_vec([
        al_at(Rs, 0),
        al_at(Rs, 1),
        case al_truthy(xat21_name_p(Ty)) of
            true -> al_put(M, Nm, xat21_lc(Ty));
            false -> maps:remove(Nm, M)
        end
    ]).

%% Rewrite one parameter spec: inline / nullable inline refinements to the binder form, binder-form predicates
%% renamed and reduced (a refused binder-form name rejected); R1 for a refinement nested below a container.
%% `(cons t (cons spec rs))`.
% -spec xat21_rf_param(any(), any(), any(), any(), string()) -> any().
xat21_rf_param(P, Ptys, Bound, Rs, Ctx) ->
    Nm = al_car(xat21_param(P)),
    case al_truthy(xat21_reserved_p(Nm)) of
        true -> al_cons(nil, xat21_msg_reserved(Nm));
        false -> case (not ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)))) of
            true -> [true | al_cons(P, Rs)];
            false -> case (al_null(al_cdr(al_cdr(P))) andalso al_truthy(xat21_refine_shape_p(al_car(al_cdr(P)), Ptys))) of
                true -> xat21_rf_checked(
                    Nm,
                    al_car(al_car(al_cdr(P))),
                    al_cdr(al_cdr(al_car(al_cdr(P)))),
                    al_car(al_cdr(al_car(al_cdr(P)))),
                    nil,
                    Ptys,
                    Bound,
                    Rs,
                    Ctx
                );
                false -> case (al_null(al_cdr(al_cdr(P))) andalso
                    al_pairp(al_car(al_cdr(P))) andalso
                    al_truthy(xat21_is(al_car(al_car(al_cdr(P))), "?")) andalso
                    (xat21_plen(al_car(al_cdr(P))) =:= 2) andalso
                    al_truthy(xat21_refine_shape_p(al_nth(1, al_car(al_cdr(P))), Ptys))) of
                    true -> Ty = al_nth(1, al_car(al_cdr(P))),
                    xat21_rf_checked(
                        Nm,
                        ['?', al_car(Ty)],
                        al_cdr(al_cdr(Ty)),
                        al_car(al_cdr(Ty)),
                        true,
                        Ptys,
                        Bound,
                        Rs,
                        Ctx
                    );
                    false -> case (not al_null(xat21_nested_refine(al_car(al_cdr(P)), Ptys))) of
                        true -> al_cons(nil, xat21_msg_r1(xat21_nested_refine(al_car(al_cdr(P)), Ptys), Ctx));
                        false -> case (al_pairp(al_cdr(al_cdr(P))) andalso al_truthy(xat21_pred_binder_bad_p(Nm))) of
                            true -> al_cons(nil, xat21_msg_pred_binder(Nm));
                            false -> case al_pairp(al_cdr(al_cdr(P))) of
                                true -> xat21_let_ok(
                                    (r(xat21_rp_list(al_cdr(al_cdr(P)), #{}, Rs, Ctx, nil)))(),
                                    [[true | al_cons([al_car(P) | al_cons(al_car(al_cdr(P)), al_car(r))], al_cdr(r))]]
                                );
                                false -> [true | al_cons(P, Rs)]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Build `(x T q)` (or the nullable form), checking reserved binders and predicate scope.
% -spec xat21_rf_checked(any(), any(), any(), any(), any(), any(), any(), any(), string()) -> any().
xat21_rf_checked(Nm, Base, Preds, Binder, Nullable, Ptys, Bound, Rs, Ctx) ->
    case al_truthy(xat21_pred_binder_bad_p(Binder)) of
        true -> al_cons(nil, xat21_msg_pred_binder(Binder));
        false ->
            xat21_let_ok(
                (c(
                    xat21_rf_conj(
                        Preds,
                        Binder,
                        Nm,
                        case (is_list(Base) andalso Base =/= []) of
                            true -> nil;
                            false -> Base
                        end,
                        Rs,
                        Ctx
                    )
                ))(),
                [begin
                    Free = xat21_pred_free(al_car(c), Bound),
                    case (not (Free =:= nil orelse Free =:= [])) of
                        true -> al_cons(nil, xat21_msg_free(Ctx, Free));
                        false ->
                            [true | al_cons([
                    Nm,
                    Base,
                    case al_truthy(Nullable) of
                        true -> ['or', [null, Nm], al_car(c)];
                        false -> al_car(c)
                    end
                ], al_cdr(c))]
                    end
                end]
            )
    end.

%% Rewrite a parameter list.
% -spec xat21_rf_params(any(), any(), any(), any(), string(), any()) -> any().
xat21_rf_params(Ps, Ptys, Bound, Rs, Ctx, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> [true | al_cons(xat21_app(lists:reverse(Acc), Ps), Rs)];
        false ->
            xat21_let_ok(
                (r(xat21_rf_param(al_car(Ps), Ptys, Bound, Rs, Ctx)))(),
                [xat21_rf_params(al_cdr(Ps), Ptys, Bound, al_cdr(r), Ctx, al_cons(al_car(r), Acc))]
            )
    end.

%% Rewrite a return type: `(T r p ...)` to `(T q)` with `r := result`; `(T pred)` predicates renamed; R1 nested.
% -spec xat21_rf_ret(any(), any(), any(), any(), string()) -> any().
xat21_rf_ret(Rt, Ptys, Bound, Rs, Ctx) ->
    case al_truthy(xat21_refine_shape_p(Rt, Ptys)) of
        true -> case al_truthy(xat21_pred_binder_bad_p(al_car(al_cdr(Rt)))) of
            true -> al_cons(nil, xat21_msg_pred_binder(al_car(al_cdr(Rt))));
            false ->
                xat21_let_ok(
                    (c(xat21_rf_conj(al_cdr(al_cdr(Rt)), al_car(al_cdr(Rt)), result, al_car(Rt), Rs, Ctx)))(),
                    [begin
                        Free = xat21_pred_free(al_car(c), al_put(Bound, "result", true)),
                        case (not (Free =:= nil orelse Free =:= [])) of
                            true -> al_cons(nil, xat21_msg_free(Ctx, Free));
                            false -> [true | al_cons([al_car(Rt), al_car(c)], al_cdr(c))]
                        end
                    end]
                )
        end;
        false -> case ((is_list(Rt) andalso Rt =/= []) andalso
            (xat21_plen(Rt) =:= 2) andalso
            al_truthy(xat21_name_p(al_car(Rt))) andalso
            (not al_truthy(xat21_type_head_p(al_car(Rt)))) andalso
            (not maps:is_key(xat21_lc(al_car(Rt)), Ptys)) andalso
            al_pairp(al_car(al_cdr(Rt))) andalso
            al_truthy(xat21_name_p(al_car(al_car(al_cdr(Rt))))) andalso
            (not al_truthy(xat21_type_head_p(al_car(al_car(al_cdr(Rt))))))) of
            true -> xat21_let_ok(
                (r(xat21_rp(al_car(al_cdr(Rt)), #{}, Rs, Ctx)))(),
                [[true | al_cons([al_car(Rt), al_car(r)], al_cdr(r))]]
            );
            false -> case (not al_null(xat21_nested_refine(Rt, Ptys))) of
                true -> al_cons(nil, xat21_msg_r1(xat21_nested_refine(Rt, Ptys), Ctx));
                false -> case al_truthy(xat21_refine_shape_p(xat21_unq(Rt), Ptys)) of
                    true -> al_cons(nil, xat21_msg_r1(Rt, Ctx));
                    false -> [true | al_cons(Rt, Rs)]
                end
            end
        end
    end.

%% Inner type of a nullable `(? T)`, else nil.
xat21_unq(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xat21_is(al_car(Ty), "?")) andalso
        (xat21_plen(Ty) =:= 2)) of
        true -> al_car(al_cdr(Ty));
        false -> nil
    end.

%% Body scan: reserved binders, refined `let` / `lambda` / `match` annotations (R1).
% -spec xat21_rf_scan(any(), any(), string()) -> any().
xat21_rf_scan(Stk, Ptys, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (not (al_pairp(al_car(Stk)) andalso al_truthy(xat21_plist_p(al_car(Stk))))) of
            true -> xat21_rf_scan(al_cdr(Stk), Ptys, Ctx);
            false -> case al_truthy(xat21_is(al_car(al_car(Stk)), "quote")) of
                true -> xat21_rf_scan(al_cdr(Stk), Ptys, Ctx);
                false -> E = al_car(Stk),
                Bad = case ((al_truthy(xat21_is(al_car(E), "let")) orelse
                        al_truthy(xat21_is(al_car(E), "let*")) orelse
                        al_truthy(xat21_is(al_car(E), "par-let"))) andalso
                    al_pairp(al_cdr(E)) andalso
                    al_truthy(xat21_plist_p(al_car(al_cdr(E))))) of
                    true -> xat21_binds_bad(al_car(al_cdr(E)), Ptys, Ctx);
                    false -> case (al_truthy(xat21_is(al_car(E), "lambda")) andalso
                        al_pairp(al_cdr(E)) andalso
                        al_truthy(xat21_plist_p(al_car(al_cdr(E))))) of
                        true -> xat21_params_bad(al_car(al_cdr(E)), Ptys, Ctx);
                        false -> case ((al_truthy(xat21_is(al_car(E), "mv-let")) orelse al_truthy(xat21_is(al_car(E), "bind"))) andalso
                            al_pairp(al_cdr(E)) andalso
                            al_truthy(xat21_plist_p(al_car(al_cdr(E))))) of
                            true -> xat21_params_bad(al_car(al_cdr(E)), Ptys, Ctx);
                            false -> case ((al_truthy(xat21_is(al_car(E), "match")) orelse al_truthy(xat21_is(al_car(E), "recv-match"))) andalso
                                (xat21_plen(E) >= 2)) of
                                true -> xat21_clauses_bad(al_cdr(al_cdr(E)), Ptys, Ctx);
                                false -> nil
                            end
                        end
                    end
                end,
                case (not (Bad =:= nil orelse Bad =:= [])) of
                    true -> Bad;
                    false -> xat21_rf_scan(xat21_app(E, al_cdr(Stk)), Ptys, Ctx)
                end
            end
        end
    end.

%% Reserved or refined binders in `match` / `recv-match` clause patterns.
% -spec xat21_clauses_bad(any(), any(), string()) -> any().
xat21_clauses_bad(Cs, Ptys, Ctx) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cs)) andalso al_truthy(xat21_plist_p(al_car(Cs)))) of
            true -> B = xat21_pat_bad(al_car(al_car(Cs)), Ptys, Ctx),
            case (not (B =:= nil orelse B =:= [])) of
                true -> B;
                false -> xat21_clauses_bad(al_cdr(Cs), Ptys, Ctx)
            end;
            false -> xat21_clauses_bad(al_cdr(Cs), Ptys, Ctx)
        end
    end.

%% Refused (reserved or `quote`) or refined binders in one `match` pattern.
% -spec xat21_pat_bad(any(), any(), string()) -> any().
xat21_pat_bad(Pat, Ptys, Ctx) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xat21_is(al_car(Pat), ":")) andalso
        (xat21_plen(Pat) =:= 3) andalso
        al_truthy(xat21_name_p(al_nth(1, Pat)))) of
        true -> Ty = al_nth(2, Pat),
        case al_truthy(xat21_pred_binder_bad_p(al_nth(1, Pat))) of
            true -> xat21_msg_pred_binder(al_nth(1, Pat));
            false -> case (al_truthy(xat21_refine_shape_p(Ty, Ptys)) orelse (not al_null(xat21_nested_refine(Ty, Ptys)))) of
                true -> xat21_msg_r1(Ty, Ctx);
                false -> nil
            end
        end;
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso al_truthy(xat21_is(al_car(Pat), "quote"))) of
            true -> nil;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso al_truthy(xat21_name_p(al_car(Pat)))) of
                true -> xat21_pat_list_bad(al_cdr(Pat), Ptys, Ctx);
                false -> case (is_list(Pat) andalso Pat =/= []) of
                    true -> A = xat21_pat_bad(al_car(Pat), Ptys, Ctx),
                    case (not (A =:= nil orelse A =:= [])) of
                        true -> A;
                        false -> xat21_pat_bad(al_cdr(Pat), Ptys, Ctx)
                    end;
                    false -> case al_truthy(xat21_pred_binder_bad_p(Pat)) of
                        true -> xat21_msg_pred_binder(Pat);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Scan sub-patterns of a compound `match` pattern.
% -spec xat21_pat_list_bad(any(), any(), string()) -> any().
xat21_pat_list_bad(Ps, Ptys, Ctx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false ->
            A = xat21_pat_bad(al_car(Ps), Ptys, Ctx),
            case (not (A =:= nil orelse A =:= [])) of
                true -> A;
                false -> xat21_pat_list_bad(al_cdr(Ps), Ptys, Ctx)
            end
    end.

%% Refused (reserved or `quote`) or refined `let` / `let*` / `par-let` binders: the compiler refuses such a name
%% plain or typed.
% -spec xat21_binds_bad(any(), any(), string()) -> any().
xat21_binds_bad(Bs, Ptys, Ctx) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> nil;
        false -> B = al_car(Bs),
        Nm = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B))) of
            true -> al_car(al_car(B));
            false -> case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end
        end,
        Ty = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B)) andalso al_pairp(al_cdr(al_car(B)))) of
            true -> al_car(al_cdr(al_car(B)));
            false -> nil
        end,
        case al_truthy(xat21_pred_binder_bad_p(Nm)) of
            true -> xat21_msg_pred_binder(Nm);
            false -> case ((not (Ty =:= nil orelse Ty =:= [])) andalso
                (al_truthy(xat21_refine_shape_p(Ty, Ptys)) orelse (not al_null(xat21_nested_refine(Ty, Ptys))))) of
                true -> xat21_msg_r1(Ty, Ctx);
                false -> xat21_binds_bad(al_cdr(Bs), Ptys, Ctx)
            end
        end
    end.

%% Refused or refined lambda / `mv-let` / `bind` binders; a two-element `(quote T)` binder passes, as the compiler
%% reads it as a quoted type.
% -spec xat21_params_bad(any(), any(), string()) -> any().
xat21_params_bad(Ps, Ptys, Ctx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> P = xat21_param(al_car(Ps)),
        case (al_truthy(xat21_pred_binder_bad_p(al_car(P))) andalso
            (not al_truthy(xat21_quote_form_p(al_car(Ps))))) of
            true -> xat21_msg_pred_binder(al_car(P));
            false -> case ((not al_null(al_cdr(P))) andalso
                (al_truthy(xat21_refine_shape_p(al_cdr(P), Ptys)) orelse
                    (not al_null(xat21_nested_refine(al_cdr(P), Ptys))))) of
                true -> xat21_msg_r1(al_cdr(P), Ctx);
                false -> xat21_params_bad(al_cdr(Ps), Ptys, Ctx)
            end
        end
    end.

%% Names of a parameter list as a bound set.
xat21_param_set(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> xat21_param_set(al_cdr(Ps), xat21_env_bind_set(Acc, al_car(xat21_param(al_car(Ps)))))
    end.

%% Rewrite a def-like form `(head name params [-> R] tail...)` (also trait signatures `(m params -> R ...)`, where
%% `off` is 1 instead of 2): parameters, return type, the compiler's `quote` declaration check and a body scan.
% -spec xat21_rf_def(any(), integer(), any(), any()) -> any().
xat21_rf_def(F, Off, Ptys, Rs0) ->
    Nm = al_nth(al_wrap((Off - 1)), F),
    Ctx = xat21_lc(
        case (is_list(Nm) andalso Nm =/= []) of
            true -> al_car(Nm);
            false -> Nm
        end
    ),
    Ps = al_nth(Off, F),
    Rest = xat21_drop(F, al_wrap((Off + 1))),
    Rt = case ((is_list(Rest) andalso Rest =/= []) andalso
        al_truthy(xat21_is(al_car(Rest), "->")) andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_car(al_cdr(Rest));
        false -> nil
    end,
    Rs = al_vec([
        al_at(Rs0, 0),
        al_at(Rs0, 1),
        case al_truthy(xat21_plist_p(Ps)) of
            true -> xat21_param_types_map(Ps, #{});
            false -> nil
        end
    ]),
    Bound = xat21_param_set(Ps, #{}),
    case (not al_truthy(xat21_plist_p(Ps))) of
        true -> [true | al_cons(F, Rs)];
        false ->
            xat21_let_ok(
                (pr(xat21_rf_params(Ps, Ptys, Bound, Rs, Ctx, nil)))(rr(
                    case ((is_list(Rest) andalso Rest =/= []) andalso
                        al_truthy(xat21_is(al_car(Rest), "->")) andalso
                        al_pairp(al_cdr(Rest))) of
                        true ->
                            xat21_rf_ret(
                                al_car(al_cdr(Rest)),
                                Ptys,
                                Bound,
                                xat21_rs_with(al_cdr(pr), "result", xat21_unrefine(Rt)),
                                Ctx
                            );
                        false -> [true | al_cons(nil, al_cdr(pr))]
                    end
                )),
                [begin
                    Bad = case (al_truthy(xat21_decl_quote_list_p(Ps)) orelse al_truthy(xat21_decl_quote_p(Rt))) of
                        true -> xat21_msg_decl_quote(Ctx);
                        false -> xat21_rf_scan([Rest], Ptys, Ctx)
                    end,
                    Rest2 = case ((is_list(Rest) andalso Rest =/= []) andalso
                        al_truthy(xat21_is(al_car(Rest), "->")) andalso
                        al_pairp(al_cdr(Rest))) of
                        true -> ['->' | al_cons(al_car(rr), al_cdr(al_cdr(Rest)))];
                        false -> Rest
                    end,
                    case (not (Bad =:= nil orelse Bad =:= [])) of
                        true -> al_cons(nil, Bad);
                        false -> [true | al_cons(xat21_app(xat21_take(F, Off, nil), al_cons(al_car(pr), Rest2)), al_cdr(rr))]
                    end
                end]
            )
    end.

%% Rename the predicates of a refinement-shaped type in a declaration (aliases, fields), keeping its binder.
% -spec xat21_rf_decl_ty(any(), any(), any(), string()) -> any().
xat21_rf_decl_ty(Ty, Ptys, Rs, Ctx) ->
    case (not al_truthy(xat21_refine_shape_p(Ty, Ptys))) of
        true -> [true | al_cons(Ty, Rs)];
        false -> case al_truthy(xat21_pred_binder_bad_p(al_car(al_cdr(Ty)))) of
            true -> al_cons(nil, xat21_msg_pred_binder(al_car(al_cdr(Ty))));
            false -> xat21_let_ok(
                (r(xat21_rp_list(al_cdr(al_cdr(Ty)), #{}, Rs, Ctx, nil)))(),
                [[true | al_cons([al_car(Ty) | al_cons(al_car(al_cdr(Ty)), al_car(r))], al_cdr(r))]]
            )
        end
    end.

%% Rename field refinements of a struct field list or a data variant's fields.
% -spec xat21_rf_fields(any(), any(), any(), string(), any()) -> any().
xat21_rf_fields(Fs, Ptys, Rs, Ctx, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> [true | al_cons(xat21_app(lists:reverse(Acc), Fs), Rs)];
        false -> case (al_pairp(al_car(Fs)) andalso (xat21_plen(al_car(Fs)) =:= 2)) of
            true -> xat21_let_ok(
                (r(xat21_rf_decl_ty(al_car(al_cdr(al_car(Fs))), Ptys, Rs, Ctx)))(),
                [xat21_rf_fields(al_cdr(Fs), Ptys, al_cdr(r), Ctx, al_cons([al_car(al_car(Fs)), al_car(r)], Acc))]
            );
            false -> xat21_rf_fields(al_cdr(Fs), Ptys, Rs, Ctx, al_cons(al_car(Fs), Acc))
        end
    end.

%% Rename field refinements of every data variant.
% -spec xat21_rf_variants(any(), any(), any(), string(), any()) -> any().
xat21_rf_variants(Vs, Ptys, Rs, Ctx, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> [true | al_cons(xat21_app(lists:reverse(Acc), Vs), Rs)];
        false -> case (al_pairp(al_car(Vs)) andalso al_truthy(xat21_name_p(al_car(al_car(Vs))))) of
            true -> xat21_let_ok(
                (r(xat21_rf_fields(al_cdr(al_car(Vs)), Ptys, Rs, Ctx, nil)))(),
                [xat21_rf_variants(
                    al_cdr(Vs),
                    Ptys,
                    al_cdr(r),
                    Ctx,
                    al_cons(al_cons(al_car(al_car(Vs)), al_car(r)), Acc)
                )]
            );
            false -> xat21_rf_variants(al_cdr(Vs), Ptys, Rs, Ctx, al_cons(al_car(Vs), Acc))
        end
    end.

%% Rewrite trait or impl items: defs, and (traits) method signatures.
xat21_rf_items(Its, Ptys, Rs, SigOk, Acc) ->
    case (not (is_list(Its) andalso Its =/= [])) of
        true -> [true | al_cons(xat21_app(lists:reverse(Acc), Its), Rs)];
        false -> case (al_pairp(al_car(Its)) andalso
            al_truthy(xat21_def_head_p(al_car(al_car(Its)))) andalso
            (xat21_plen(al_car(Its)) >= 3)) of
            true -> xat21_let_ok(
                (r(xat21_rf_def(al_car(Its), 2, Ptys, Rs)))(),
                [xat21_rf_items(al_cdr(Its), Ptys, al_cdr(r), SigOk, al_cons(al_car(r), Acc))]
            );
            false -> case (al_truthy(SigOk) andalso
                al_pairp(al_car(Its)) andalso
                al_truthy(xat21_name_p(al_car(al_car(Its)))) andalso
                al_pairp(al_cdr(al_car(Its))) andalso
                al_truthy(xat21_plist_p(al_car(al_cdr(al_car(Its))))) andalso
                (not al_truthy(string_eq_at(xat21_lc(al_car(al_car(Its))), 0, ":")))) of
                true -> xat21_let_ok(
                    (r(xat21_rf_def(al_car(Its), 1, Ptys, Rs)))(),
                    [xat21_rf_items(al_cdr(Its), Ptys, al_cdr(r), SigOk, al_cons(al_car(r), Acc))]
                );
                false -> xat21_rf_items(al_cdr(Its), Ptys, Rs, SigOk, al_cons(al_car(Its), Acc))
            end
        end
    end.

%% Rewrite one top-level or module form.
xat21_rf_form(F, Ptys, Rs) ->
    case (not ((is_list(F) andalso F =/= []) andalso
        al_truthy(xat21_plist_p(F)) andalso
        al_truthy(xat21_name_p(al_car(F))) andalso
        al_pairp(al_cdr(F)))) of
        true -> [true | al_cons(F, Rs)];
        false -> case al_truthy(xat21_is(al_car(F), "module")) of
            true -> xat21_let_ok(
                (r(xat21_rf_forms(al_cdr(al_cdr(F)), Ptys, Rs, nil)))(),
                [[true | al_cons([al_car(F) | al_cons(al_car(al_cdr(F)), al_car(r))], al_cdr(r))]]
            );
            false -> case (al_truthy(xat21_def_head_p(al_car(F))) andalso (xat21_plen(F) >= 3)) of
                true -> xat21_rf_def(F, 2, Ptys, Rs);
                false -> case al_truthy(xat21_is(al_car(F), "trait")) of
                    true -> xat21_let_ok(
                        (r(xat21_rf_items(al_cdr(al_cdr(F)), Ptys, Rs, true, nil)))(),
                        [[true | al_cons([al_car(F) | al_cons(al_car(al_cdr(F)), al_car(r))], al_cdr(r))]]
                    );
                    false -> case al_truthy(xat21_is(al_car(F), "impl")) of
                        true -> xat21_let_ok(
                            (r(xat21_rf_items(al_cdr(F), Ptys, Rs, nil, nil)))(),
                            [[true | al_cons(al_cons(al_car(F), al_car(r)), al_cdr(r))]]
                        );
                        false -> case (al_truthy(xat21_is(al_car(F), "type")) andalso (xat21_plen(F) =:= 3)) of
                            true -> xat21_let_ok(
                                (r(
                                    xat21_rf_decl_ty(
                                        al_nth(2, F),
                                        Ptys,
                                        Rs,
                                        ("type " ++ xat21_lc(
                                            case al_pairp(al_nth(1, F)) of
                                                true -> al_car(al_nth(1, F));
                                                false -> al_nth(1, F)
                                            end
                                        ))
                                    )
                                ))(),
                                [[true | al_cons([al_car(F), al_nth(1, F), al_car(r)], al_cdr(r))]]
                            );
                            false -> case (al_truthy(xat21_is(al_car(F), "struct")) orelse al_truthy(xat21_is(al_car(F), "defstruct"))) of
                                true -> xat21_let_ok(
                                    (r(xat21_rf_fields(al_cdr(al_cdr(F)), Ptys, Rs, "struct", nil)))(),
                                    [[true | al_cons([al_car(F) | al_cons(al_car(al_cdr(F)), al_car(r))], al_cdr(r))]]
                                );
                                false -> case al_truthy(xat21_is(al_car(F), "data")) of
                                    true -> xat21_let_ok(
                                        (r(xat21_rf_variants(al_cdr(al_cdr(F)), Ptys, Rs, "data", nil)))(),
                                        [[true | al_cons([al_car(F) | al_cons(al_car(al_cdr(F)), al_car(r))], al_cdr(r))]]
                                    );
                                    false -> Bad = xat21_rf_scan([F], Ptys, "top-level"),
                                    case (Bad =:= nil orelse Bad =:= []) of
                                        true -> [true | al_cons(F, Rs)];
                                        false -> al_cons(nil, Bad)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Rewrite a form list.
xat21_rf_forms(Fs, Ptys, Rs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> [true | al_cons(lists:reverse(Acc), Rs)];
        false ->
            xat21_let_ok(
                (r(xat21_rf_form(al_car(Fs), Ptys, Rs)))(),
                [xat21_rf_forms(al_cdr(Fs), Ptys, al_cdr(r), al_cons(al_car(r), Acc))]
            )
    end.

%% Refinement front end over a raw program (modules included): `(cons t forms)` or `(cons nil diagnostic)`.
xat21_refine_desugar(Forms) ->
    xat21_let_ok(
        (r(xat21_rf_forms(Forms, xat21_param_types(Forms, #{}), al_vec([xat21_syms(Forms), 0, nil]), nil)))(),
        [al_cons(true, al_car(r))]
    ).

%% `alien-verify` entry for Sections 5.4 and 5.5.
xan_t21_refine_desugar(Forms) ->
    xat21_refine_desugar(Forms).

%% `alien-verify` delegation target of the binder-only free-name checks (Section 5.5 rule 1).
xan_t21_pred_free(Preds, Binder) ->
    xat21_pred_free_bad(Preds, [Binder]).

%% True when a lambda argument is a parameter whose own declared type is exactly the lambda parameter's type, so
%% the parameter guard already established the kind test.
% -spec xat21_guarded_p(any(), any(), any()) -> boolean().
xat21_guarded_p(A, Ty, Pts) ->
    case al_truthy(xat21_name_p(A)) of
        true ->
            case (not (Pts =:= nil orelse Pts =:= [])) of
                true ->
                    case maps:is_key(xat21_lc(A), Pts) of
                        true ->
                            case al_truthy(xat21_name_p(Ty)) of
                                true ->
                                    (maps:get(xat21_lc(A), Pts, nil) =:= xat21_lc(Ty));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Parameter type map of a parameter list, for `xat21-guarded-p` (a return predicate adds `result` separately).
xat21_param_types_map(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> P = xat21_param(al_car(Ps)),
        xat21_param_types_map(
            al_cdr(Ps),
            case (al_truthy(xat21_name_p(al_car(P))) andalso al_truthy(xat21_name_p(al_cdr(P)))) of
                true -> al_put(Acc, xat21_lc(al_car(P)), xat21_lc(al_cdr(P)));
                false -> Acc
            end
        )
    end.

%% Closed-world dyn and refinement programs that must verify: `(vec name source)`.
xat21_st_good() ->
    [
        al_vec([
            "t21_d4_variance_ok",
            "(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn Source))) -> i64 (ensures (>= result 1)) (read-key d \"k\")) (def io-shell ((d Disk)) -> i64 !fs (progn (read-key (pack-dyn (Source !fs) d) \"k\") 0)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))"
        ]),
        al_vec([
            "t21_eff_refined_ret",
            "(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 1)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))"
        ]),
        al_vec([
            "t21_pos_assoc",
            "(trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct Nums (n i64)) (struct Ones (n i64)) (impl (Seq Nums) (:type Elem i64) (def first ((x Nums)) -> i64 5)) (impl (Seq Ones) (:type Elem i64) (def first ((x Ones)) -> i64 1)) (def head2 ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (>= result 1)) (first d)) (def main () -> i64 (+ (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Nums 4))) (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Ones 4)))))"
        ]),
        al_vec([
            "t21_dyn_closed_ok",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))"
        ]),
        al_vec([
            "t21_pos_dead_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))"
        ]),
        al_vec([
            "t21_pos_default",
            "(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (>= result 11)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))"
        ]),
        al_vec([
            "t21_pos_generic_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))"
        ]),
        al_vec([
            "t21_pos_module",
            "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))"
        ]),
        al_vec([
            "t21_pos_offset",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 0))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))"
        ]),
        al_vec([
            "t21_pos_super",
            "(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (>= result 4)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))"
        ]),
        al_vec([
            "t21_rf_pos_beta_let_arg",
            "(def f ((x i64 (funcall (lambda (q) (> q 0)) (let ((y x)) (+ y 1))))) -> (i64 (>= result 0)) x)"
        ]),
        al_vec([
            "t21_rf_pos_capture",
            "(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (< result 5)) y)"
        ]),
        al_vec([
            "t21_rf_pos_inline",
            "(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 0)) (/ x 2))"
        ]),
        al_vec([
            "t21_rf_pos_lambda",
            "(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 0)) x)"
        ]),
        al_vec([
            "t21_rf_pos_lambda_typed",
            "(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 0)) x)"
        ]),
        al_vec([
            "t21_rf_pos_let_alias",
            "(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 0)) a)"
        ]),
        al_vec([
            "t21_rf_pos_mod_param_type",
            "(module m (export MyPair make-MyPair MyPair-a) (struct (MyPair a b) (a a) (b b))) (import m) (struct Foo (v i64)) (def f ((p (m/MyPair Foo (list i64)))) -> (i64 (>= result 0)) 1)"
        ]),
        al_vec([
            "t21_rf_pos_params",
            "(def sub2 ((a (i64 q (and (> q 0) (< q 1000)))) (b (i64 p (and (< p a) (> p 0))))) -> (i64 r (> r 0)) (- a b))"
        ]),
        al_vec([
            "t21_pos_cross_dyn",
            "(trait (Get a) (get-val ((x a)) -> i64 (ensures (>= result 1)))) (trait (Use a) (use-it ((x a) (g (dyn Get))) -> i64 (ensures (>= result 1)))) (struct One (v i64)) (struct U1 (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Use U1) (def use-it ((x U1) (g (dyn Get))) -> i64 (get-val g))) (def run ((u (dyn Use)) (g (dyn Get))) -> (i64 (>= result 1)) (use-it u g)) (def main () -> i64 (run (pack-dyn Use (make-U1 0)) (pack-dyn Get (make-One 1))))"
        ]),
        al_vec([
            "t21_pos_match_ctor_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (data Opt (Non) (Som (v i64))) (impl (Get Opt) (def get-val ((x Opt)) -> i64 (match x ((Som v) 1) (Non 0)))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def f ((o Opt)) -> i64 (match o ((Som v) (run (pack-dyn Get (Som 1)))) (Non 0))) (def main () -> i64 (f (Som 1)))"
        ]),
        al_vec([
            "t21_rf_pos_callhead_let",
            "(def f ((x (i64 let (let ((y let)) (> y 0))))) -> (i64 (> result 0)) x)"
        ]),
        al_vec([
            "t21_rf_pos_callhead_if",
            "(def f ((x (i64 if (if (> if 0) t nil)))) -> (i64 (> result 0)) x)"
        ]),
        al_vec([
            "t21_rf_pos_quote_param",
            "(def f ((quote i64)) -> (i64 (> result 0)) (requires (> quote 0)) quote)"
        ]),
        al_vec([
            "t21_rf_pos_quote_param_inline",
            "(def f ((quote (i64 v (> v 0)))) -> (i64 (> result 0)) quote)"
        ])
    ].

%% Kernel negatives `(vec name source spec witness)`: the false contract must be refuted at theorem `spec`; a
%% non-nil `witness` is a Lean proposition (the claim's negation on a concrete packed value) proved by `decide`.
xat21_st_refuted() ->
    [
        al_vec([
            "t21_neg_alias_pred_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (type Sneaky (i64 x (> (run (pack-dyn Get (make-Two 0))) x))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]),
        al_vec([
            "t21_neg_assoc_palias",
            "(type (Id a) a) (trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct One (v i64)) (struct Two (v i64)) (impl (Seq One) (:type Elem i64) (def first ((x One)) -> i64 1)) (impl (Seq Two) (:type Elem (Id i64)) (def first ((x Two)) -> (Id i64) 2)) (def run ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (= result 1)) (first d)) (def main () -> i64 (+ (run (pack-dyn (Seq (= (Elem) i64)) (make-One 0))) (run (pack-dyn (Seq (= (Elem) i64)) (make-Two 0)))))",
            "run_spec",
            nil
        ]),
        al_vec([
            "t21_neg_dyn_const",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]),
        al_vec([
            "t21_neg_eff_refined_ret",
            "(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 3)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))",
            "run_spec",
            "¬ (run_typed (XaDynSource.__xa_dync_source__mem (Mem.mk 1)) ≥ 3)"
        ]),
        al_vec([
            "t21_neg_dyn_dead_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def dead () -> i64 (run (pack-dyn Get (make-Two 0)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]),
        al_vec([
            "t21_neg_default",
            "(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (<= result 20)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))",
            "hi_spec",
            "¬ (hi_typed (XaDynGreet.__xa_dync_greet__q (Q.mk 1)) ≤ 20)"
        ]),
        al_vec([
            "t21_neg_dyn_default_method_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64) (def mk2 ((x a)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 0)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]),
        al_vec([
            "t21_neg_dyn_generic_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]),
        al_vec([
            "t21_neg_dyn_impl_body_pack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]),
        al_vec([
            "t21_neg_module",
            "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))",
            "run_spec",
            nil
        ]),
        al_vec([
            "t21_neg_dyn_offset",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 -1))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) ≥ 0)"
        ]),
        al_vec([
            "t21_neg_shadow_lambda",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 !io (funcall (lambda ((x Two)) -> i64 (run (pack-dyn Get x))) (make-Two 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]),
        al_vec([
            "t21_neg_dyn_shadow_let",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 (let ((x (make-Two 0))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]),
        al_vec([
            "t21_neg_shadow_letstar",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((y i64)) -> i64 (let* ((x (make-One 1)) (x (make-Two 1))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]),
        al_vec([
            "t21_neg_super",
            "(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (= result 6)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))",
            "show_v_spec",
            "¬ (show_v_typed (XaDynShape.__xa_dync_shape__sq (Sq.mk 4)) = 6)"
        ]),
        al_vec([
            "t21_neg_dyn_two_values",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d1 (dyn Get)) (d2 (dyn Get))) -> (i64 (= result 0)) (- (get-val d1) (get-val d2))) (def main () -> i64 (run (pack-dyn Get (make-One 3)) (pack-dyn Get (make-Two 0))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__one (One.mk 0)) (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 0)"
        ]),
        al_vec([
            "t21_neg_refine_capture",
            "(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (> result 100)) y)",
            "f_spec",
            "¬ (f_typed 0 (by decide) > 100)"
        ]),
        al_vec([
            "t21_rf_neg_inline",
            "(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 10)) (/ x 2))",
            "half_spec",
            "¬ (half_typed 1 (by decide) ≥ 10)"
        ]),
        al_vec([
            "t21_rf_neg_lambda",
            "(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 1)) x)",
            "g_spec",
            "¬ (g_typed 1 (by decide) > 1)"
        ]),
        al_vec([
            "t21_rf_neg_lambda_typed",
            "(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 1)) x)",
            "g_spec",
            "¬ (g_typed 1 (by decide) > 1)"
        ]),
        al_vec([
            "t21_rf_neg_let_alias",
            "(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 1)) a)",
            "f_spec",
            "¬ (f_typed 1 (by decide) > 1)"
        ]),
        al_vec([
            "t21_neg_default_self_dyn",
            "(trait (Get a) (get-val ((x a)) -> i64) (def as-dyn ((x a)) -> (dyn Get) (pack-dyn Get x))) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (as-dyn (make-One 1))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ]),
        al_vec([
            "t21_neg_bind_typed_shadow",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def f ((a One)) -> i64 (bind ((a Two) (n i64)) (values (make-Two 0) 0) (run (pack-dyn Get a)))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 1))) (f (make-One 1))))",
            "run_spec",
            "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
        ])
    ].

%% Fail-closed programs `(vec name source expected-substring)` (D1 to D9, R1 to R3, reserved binders, free names).
xat21_st_bad() ->
    [
        al_vec([
            "t21_d1_match_shadow",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (data Opt (Non) (Som (v Two))) (def hide ((o Opt) (x One)) -> i64 (match o ((Som x) (run (pack-dyn Get x))) (_ 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "cannot determine the concrete type"
        ]),
        al_vec([
            "t21_d1_untyped",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def mk (x) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn get ...) in defun mk"
        ]),
        al_vec([
            "t21_d2_generic_struct",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (mk a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get (make-Bx x))) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "leaves type parameter a unresolved within the instance budget"
        ]),
        al_vec([
            "t21_d2_pimpl_tparam",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
            "leaves type parameter a unresolved within the instance budget"
        ]),
        al_vec([
            "t21_d3_nopack",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d))",
            "Unmodelled dyn value: (dyn get) has no pack site in the verified program (needed by defun run)"
        ]),
        al_vec([
            "t21_d4_impure",
            "(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn (Source !fs)))) -> i64 !fs (read-key d \"k\")) (def pure-run ((d (dyn (Source !fs)))) -> (i64 (>= result 0)) 0) (def main () -> i64 !fs (+ (run (pack-dyn (Source !fs) (make-Disk 1))) (run (pack-dyn (Source !fs) (make-Mem 1)))))",
            "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"
        ]),
        al_vec([
            "t21_d4_nested_effect_list",
            "(trait (Tag s) (tag ((x s)) -> i64)) (trait (Source s !e) :super (Tag s) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Tag Mem) (def tag ((x Mem)) -> i64 1)) (impl (Tag Disk) (def tag ((x Disk)) -> i64 2)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 2))) (def run ((d (dyn (Source ((!fs)))))) -> (i64 (= result 1)) (tag d)) (def main () -> i64 !io (+ (run (pack-dyn (Source ((!fs))) (make-Mem 1))) (run (pack-dyn (Source ((!fs))) (make-Disk 1)))))",
            "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"
        ]),
        al_vec([
            "t21_d5_any_field",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct ABox (f any)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get ABox) (def get-val ((x ABox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-ABox 1)))))",
            "which contains a any value"
        ]),
        al_vec([
            "t21_d5_fn_field",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct FBox (f (fn (i64) i64))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get FBox) (def get-val ((x FBox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-FBox (lambda ((v i64)) -> i64 v))))))",
            "Unmodelled dyn value: (dyn get) packs fbox, which contains a fn value"
        ]),
        al_vec([
            "t21_d6_exported",
            "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (import a) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def lib-use () -> i64 (run (pack-dyn a/Get (a/make-Pt 1))))",
            "is exported and the verified input is not a whole program, so its pack sites are not closed"
        ]),
        al_vec([
            "t21_d7_meta",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (__xa_impl_meta \"other_unit\" get three) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "Unmodelled dyn value: (dyn get) may be packed by precompiled unit"
        ]),
        al_vec([
            "t21_d8_rec",
            "(trait (Get a) (get-val ((x a) (n i64)) -> i64)) (struct One (v i64)) (def walk ((n i64)) -> i64 (if (<= n 0) 0 (get-val (pack-dyn Get (make-One 1)) (- n 1)))) (impl (Get One) (def get-val ((x One) (n i64)) -> i64 (walk n))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d 3)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
            "Unmodelled dyn recursion: walk reaches itself through (dyn get) with no termination measure"
        ]),
        al_vec([
            "t21_d9_budget",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (+ (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 3)))))",
            "exceeds the closed-world budget (512 cases)"
        ]),
        al_vec([
            "t21_thread_bad_pack_dyn",
            "(def f ((x i64)) -> i64 (ensures (= result x)) (->> x (pack-dyn Foo)))",
            "Invalid ->> step:"
        ]),
        al_vec([
            "t21_thread_bad_if_some",
            "(def f ((x (? i64))) -> i64 (->> x (if-some (v 1) v)))",
            "Invalid ->> step:"
        ]),
        al_vec([
            "t21_law_dyn",
            "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (law lget ((d (dyn Get))) (get-val d) (get-val d)) (def bad ((d (dyn Get))) -> i64 0) (def main () -> i64 (bad (pack-dyn Get (make-One 3))))",
            "(dyn get) in law lget"
        ]),
        al_vec(["t21_rf_free", "(def f ((x (i64 p (> p z)))) -> i64 x)", "uses the free name 'z'"]),
        al_vec([
            "t21_rf_r1_container",
            "(def f ((xs (list (i64 p (> p 0))))) -> i64 0)",
            "Unmodelled refinement: inline refinement type"
        ]),
        al_vec([
            "t21_rf_r1_let",
            "(def f ((x i64)) -> i64 (let (((y (i64 p (> p 0))) x)) y))",
            "Unmodelled refinement: inline refinement type"
        ]),
        al_vec([
            "t21_rf_r2",
            "(def f ((x i64 (let ((g (lambda (q) q))) (> x 0)))) -> i64 x)",
            "a lambda is supported only as (funcall (lambda ...) args)"
        ]),
        al_vec([
            "t21_rf_r3",
            "(def f ((x i64 (let ((y 1)) (setq y 2) (> x y)))) -> i64 x)",
            "setq is not a pure modelled operation"
        ]),
        al_vec([
            "t21_rf_r3_if_some",
            "(def f ((o (? i64)) (x (i64 b (if-some (x o) (< b x) t)))) -> (i64 (= result 0)) (if (null o) 0 1))",
            "if-some is not a pure modelled operation"
        ]),
        al_vec([
            "t21_rf_r3_when_some_let",
            "(def g ((o (? i64)) (x i64 (let ((y 100)) (or (null o) (when-some (y o) (< x y)))))) -> (i64 (< result 100)) (if (null o) 0 x))",
            "when-some is not a pure modelled operation"
        ]),
        al_vec([
            "t21_rf_r3_if_match",
            "(data Opt (Som (v i64)) (Non)) (def f ((o Opt) (x (i64 b (if-match (Som x) o (< b x) t)))) -> (i64 (= result 0)) (match o ((Som v) 1) (_ 0)))",
            "if-match is not a pure modelled operation"
        ]),
        al_vec([
            "t21_rf_reserved",
            "(def f ((x i64)) -> i64 (let ((__xa_q x)) __xa_q))",
            "Invalid binder __xa_q: the __xa_ prefix is reserved"
        ]),
        al_vec([
            "t21_rf_reserved_inline",
            "(def f ((x (i64 __xa_p (> __xa_p 0)))) -> i64 x)",
            "Invalid binder __xa_p: the __xa_ prefix is reserved"
        ]),
        al_vec([
            "t21_rf_reserved_type",
            "(type Bad (i64 __xa_v (> __xa_v 0))) (def f ((x Bad)) -> i64 x)",
            "Invalid binder __xa_v: the __xa_ prefix is reserved"
        ]),
        al_vec([
            "t21_rf_reserved_match",
            "(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> i64 (match o ((Som __xa_v) __xa_v) (_ 0)))",
            "Invalid binder __xa_v: the __xa_ prefix is reserved"
        ]),
        al_vec([
            "t21_rf_dup_let",
            "(def f ((x i64 (let ((y x) (y 5)) (> y 0)))) -> i64 x)",
            "Duplicate binding y in let"
        ]),
        al_vec([
            "t21_rf_dup_lambda",
            "(def f ((x i64 (funcall (lambda (q q) (> q 0)) x 5))) -> i64 x)",
            "Duplicate parameter q in lambda"
        ]),
        al_vec([
            "t21_rf_free_cond",
            "(def f ((x (i64 p (cond (z (> p 0)) (t (> p 1)))))) -> i64 x)",
            "uses the free name 'z'"
        ]),
        al_vec([
            "t21_rf_quote_binder",
            "(def f ((x (i64 quote (> quote 0)))) -> (i64 (> result 0)) x)",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ]),
        al_vec([
            "t21_rf_quote_let",
            "(def f ((x (i64 p (let ((QUOTE (> p 0))) quote)))) -> (i64 (> result 0)) x)",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ]),
        al_vec([
            "t21_rf_quote_ret",
            "(def f ((x i64)) -> (i64 quote (> quote 0)) (if (> x 0) x 1))",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ]),
        al_vec([
            "t21_rf_quote_lambda",
            "(def f ((x (i64 p (funcall (lambda (quote) (> quote 0)) p)))) -> (i64 (> result 0)) x)",
            "Invalid binder quote: the compiler cannot bind the name of the quote form"
        ]),
        xat21_st_qbind(
            "t21_rf_quote_requires_let",
            "(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((quote (> x 0))) quote)) x)"
        ),
        xat21_st_qbind(
            "t21_rf_quote_requires_let_uc",
            "(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((QUOTE (> x 0))) quote)) x)"
        ),
        xat21_st_qbind(
            "t21_rf_quote_ensures_let",
            "(def f ((x i64)) -> i64 (ensures (let ((quote (> result 0))) quote)) (if (> x 0) x 1))"
        ),
        xat21_st_qbind(
            "t21_rf_quote_ensures_letstar",
            "(def f ((x i64)) -> i64 (ensures (let* ((a (> result 0)) (quote a)) quote)) (if (> x 0) x 1))"
        ),
        xat21_st_qbind(
            "t21_rf_quote_decreases_let",
            "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (let ((quote n)) quote)) (if (= n 0) 0 (f (- n 1))))"
        ),
        xat21_st_qbind(
            "t21_rf_quote_body_let",
            "(def f ((x i64)) -> (i64 (> result 0)) (let ((quote 1)) (if (> x 0) x quote)))"
        ),
        xat21_st_qbind(
            "t21_rf_quote_body_letstar",
            "(def f ((x i64)) -> (i64 (> result 0)) (let* ((quote 1)) (if (> x 0) x quote)))"
        ),
        xat21_st_qbind(
            "t21_rf_quote_body_parlet",
            "(def f ((x i64)) -> (i64 (> result 0)) (par-let ((quote 1)) (if (> x 0) x quote)))"
        ),
        xat21_st_qbind(
            "t21_rf_quote_body_typed_let",
            "(def f ((x i64)) -> (i64 (> result 0)) (let (((quote i64) 1)) (if (> x 0) x quote)))"
        ),
        xat21_st_qbind(
            "t21_rf_quote_param_binder",
            "(def f ((quote i64 (> quote 0))) -> (i64 (> result 0)) quote)"
        ),
        xat21_st_qbind(
            "t21_rf_quote_param_binder_uc",
            "(def f ((QUOTE i64 (> quote 0))) -> (i64 (> result 0)) quote)"
        ),
        xat21_st_qbind(
            "t21_rf_quote_mv_let",
            "(def f ((x i64)) -> (i64 (> result 0)) (mv-let (quote b) (values 1 2) (if (> x 0) x quote)))"
        ),
        xat21_st_qbind(
            "t21_rf_quote_bind",
            "(def f ((x i64)) -> (i64 (> result 0)) (bind (quote b) (values 1 2) (if (> x 0) x quote)))"
        ),
        xat21_st_qbind(
            "t21_rf_quote_match",
            "(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> (i64 (>= result 0)) (match o ((Som quote) (if (> quote 0) quote 0)) (_ 0)))"
        ),
        al_vec([
            "t21_rf_quote_sig_param_pred",
            "(def f ((quote i64) (y i64 (> y quote))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
            "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
        ]),
        al_vec([
            "t21_rf_quote_sig_inline_pred",
            "(def f ((quote i64) (y (i64 v (> v quote)))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
            "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
        ]),
        al_vec([
            "t21_rf_quote_sig_ret_pred",
            "(def f ((quote i64)) -> (i64 (>= result quote)) quote)",
            "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
        ])
    ].

%% Fail-closed case `(vec name source text)` expecting the exact refused `quote` binder diagnostic.
% -spec xat21_st_qbind(string(), string()) -> any().
xat21_st_qbind(Name, Src) ->
    al_vec([Name, Src, "Invalid binder quote: the compiler cannot bind the name of the quote form"]).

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

