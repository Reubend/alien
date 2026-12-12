% [Alien pure view (erlang) | 173 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_t12_max_union_arms/0, xan_t12_max_ref_depth/0, xan_t12_max_ref_preds/0, xan_t12_quoted_p/1, xan_t12_symlit_p/1, xan_t12_symlit_name/1, xan_t12_any_quoted_p/1, xan_t12_quoted_arms_ok_p/1, xan_t12_symlit_names/2, xan_t12_drop_quoted/2, xan_t12_or_symlits_ok_p/2, xan_t12_closed_symset_type_p/1, xan_t12_closed_symset_names/1, xan_t12_symset_kind/1, xan_t12_symset_k_p/1, xan_t12_symset_inf_p/1, xan_t12_sym_view/1, xan_t12_sym_lit_kind/1, xan_t12_names_subset_p/2, xan_t12_collect_symset_names/2, xan_t12_merge_names/2, xan_t12_drop_symsets/2, xan_t12_merge_symsets/1, xan_t12_sym_eq/2, xan_t12_sym_eqs/3, xan_t12_symset_fact/2, xan_t12_symset_type_fact/2, xan_t12_symset_param_facts/3, xan_t12_symset_ret_ens/1, xan_t12_case_default_p/1, xan_t12_case_key_list/1, xan_t12_case_has_default_p/1, xan_t12_case_check_keys/2, xan_t12_case_scan_clauses/3, xan_t12_case_add_cov/2, xan_t12_case_missing/2, xan_t12_case_symset_check/2, xan_t12_drop_sym_name/3, xan_t12_narrow_sym_kind/3, xan_t12_narrow_sym_eq_ests/5, xan_t12_narrow_sym_eq_loop/5, xan_t12_implicit_param_facts/2, xan_t12_implicit_ret_ens/1, xan_t12_term_kind_view/1, xan_t12_tylen_slot_p/2, xan_t12_tylen_slot_k_p/1, xan_t12_tylen_index/1, xan_t12_tylen_literal_index_p/1, xan_t12_tylen_var/2, xan_t12_tylen_op/1, xan_t12_strip_len_index/1, xan_t12_tvars_loop/3, xan_t12_elem_tvars/3, xan_t12_vlen_tvar_conflict/3, xan_t12_len_tvars/3, xan_t12_first_member/2, xan_t12_vlen_anchors/5, xan_t12_vlen_eqs/3, xan_t12_vlen_one/6, xan_t12_vlen_fold/8, xan_t12_vlen_sig_facts/5, xan_t12_bind_length_tps/4, xan_t12_bind_len_loop/2, xan_t12_caller_descrs/4, xan_t12_descr_str/1, xan_t12_call_descrs/6, xan_t12_descrs_agree/3, xan_t12_call_check_tps/6, xan_t12_call_lane_stats/8, xan_t12_call_float_check/6, xan_t12_last_of/1, xan_t12_let_rhss/2, xan_t12_let_denv/3, xan_t12_check_one_call/4, xan_t12_walk_calls/3, xan_t12_check_call_vlens/2, xan_t12_ctor_head_p/1, xan_t12_all_pairs_p/1, xan_t12_refine_shape_p/2, xan_t12_split_refine/5, xan_t12_pred_free_bad/2, xan_t12_collect_refines/4, xan_t12_inherit_one/4, xan_t12_inherit_refines/4, xan_t12_pred_mentions_loop/2, xan_t12_subst_pred/3, xan_t12_refine_facts/4, xan_t12_subst_pred_list/4, xan_t12_ref_close/5, xan_t12_attach_refines/4, xan_t12_type_refine/2, xan_t12_type_refine_in/3, xan_t12_mentions_refine_loop/3, xan_t12_data_ref_args_ok_p/3, xan_t12_data_ref_app_p/4, xan_t12_opt_type_refine_in/3, xan_t12_opt_type_refine/2, xan_t12_opt_wrap_facts/2, xan_t12_check_refine_pos_in/6, xan_t12_check_refine_pos/4, xan_t12_expand_data_arg/3, xan_t12_expand_data_args/4, xan_t12_expand_type/5, xan_t12_refine_param_facts_in/5, xan_t12_refine_param_facts/4, xan_t12_refine_ret_ens_in/4, xan_t12_refine_ret_ens/3, xan_t12_struct_valued_p/4, xan_t12_mk_refined_field/7, xan_t12_resolve_field_type/5, xan_t12_wrap_symset_field/1, xan_t12_fty_ref/1, xan_t12_fty_base/1, xan_t12_ref_k_p/1, xan_t12_ref_k_base/1, xan_t12_ref_k_ref/1, xan_t12_ref_k_make/3, xan_t12_kind_has_ref_p/1, xan_t12_kinds_have_ref_p/1, xan_t12_args_have_inv_p/1, xan_t12_field_ref/2, xan_t12_field_refs/3, xan_t12_prove_field_invs_in/7, xan_t12_prove_field_invs/6, xan_t12_prove_symset_args/6, xan_t12_accessor_sts/5, xan_t12_assume_ref_on_sts/6, xan_t12_match_field_invs/7, xan_t12_add_utd_facts/3, xan_t12_ev_utd_arg_loop/2, xan_t12_ev_utd_arg_p/2, xan_t12_fspecs_refined_p/1, xan_t12_variants_refined_p/1, xan_t12_kind_has_inv_p/3, xan_t12_ty_args_have_inv_p/1, xan_t12_ty_collect_inv_adts/3, xan_t12_tys_collect_inv_adts/3, xan_t12_fspecs_collect_inv_adts/3, xan_t12_smap_collect_inv_adts/4, xan_t12_vars_collect_inv_adts/3, xan_t12_dmap_collect_inv_adts/3, xan_t12_collect_inv_adts/4, xan_t12_defuns_collect_inv_adts/3, xan_t12_inv_ctor_p/4, xan_t12_params_have_inv_p/2, xan_t12_collect_inv_fns_loop/4, xan_t12_collect_inv_fns/2, xan_t12_eff_lam_pnames/2, xan_t12_eff_lam_body/1, xan_t12_walk_eff_list/7, xan_t12_walk_eff_binds/9, xan_t12_walk_eff_match/7, xan_t12_walk_eff_case/7, xan_t12_walk_eff_expr/7, xan_t12_check_eff_ctors_loop/5, xan_t12_check_eff_ctors_in/6, xan_t12_check_eff_ctors/3, xan_t12_raw_ref_loop/2, xan_t12_check_alias_refines/3, xan_t12_bad_binder_p/4, xan_t14_ty_inv_p/2, xan_t14_variant_ftys/2, xan_t14_fspec_ftys/2, xan_t14_inv_round/5, xan_t14_inv_fix/5, xan_t14_inv_types/2, xan_t14_kind_inv_in_p/2, xan_t14_slot_inv_p/2, xan_t14_slots_inv_p/2, xan_t14_ev_inv_ok_p/2, xan_t14_utd_inv_args/7, xan_t14_utd_inv_loop/6]).

%% Recognize any one-argument (quote X) form in type position so a non-symbol datum such as '3 or '(a b) is
%% diagnosed as a bad singleton symbol type instead of falling through to the generic invalid-type message.
%% Wave-T12 resource bounds. A closed symbol union is sorted by insertion and a refinement's predicates each
%% become a contract clause, so both are quadratic in the pipeline downstream: cap them so a pathological
%% annotation fails closed with a clear message instead of running the verifier out of time.
xan_t12_max_union_arms() ->
    512.

%% Longest chain of refinement aliases that may be closed over, matching the depth cap alien-lean and
%% alien-opt already apply to alias chains.
xan_t12_max_ref_depth() ->
    32.

%% Most predicates one refinement may declare, each of which becomes its own implicit contract clause.
xan_t12_max_ref_preds() ->
    64.

xan_t12_quoted_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(X)) of
                true ->
                    ((al_car(X) =:= quote) andalso (xan_proper_list_len(al_cdr(X)) =:= 1));
                false -> nil
            end;
        false -> nil
    end.

%% A singleton symbol literal type 'ok: a quoted real symbol with a non-empty name, never nil, t, a list, a
%% string or a number, matching the Wave-T12 grammar lock.
xan_t12_symlit_p(X) ->
    case al_truthy(xan_t12_quoted_p(X)) of
        true ->
            case al_truthy(xan_name_sym_p(al_car(al_cdr(X)))) of
                true ->
                    (al_len(al_str(al_car(al_cdr(X)))) > 0);
                false -> nil
            end;
        false -> nil
    end.

%% Member name of a singleton symbol literal type, case-folded exactly as the reader interns symbols.
xan_t12_symlit_name(X) ->
    string:lowercase(al_str(al_car(al_cdr(X)))).

%% True when at least one arm of a union is a quoted form, which switches the union onto the singleton-symbol path.
xan_t12_any_quoted_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_t12_quoted_p(al_car(Xs))) of
            true -> true;
            false -> xan_t12_any_quoted_p(al_cdr(Xs))
        end
    end.

%% True when every quoted arm of a union is a well-formed singleton symbol literal; non-quoted arms pass through.
xan_t12_quoted_arms_ok_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false -> case (al_truthy(xan_t12_quoted_p(al_car(Xs))) andalso (not al_truthy(xan_t12_symlit_p(al_car(Xs))))) of
            true -> nil;
            false -> xan_t12_quoted_arms_ok_p(al_cdr(Xs))
        end
    end.

%% Collect the sorted de-duplicated member names of a type's singleton symbol arms, failing closed on a repeat so
%% a union can never silently drop an arm.
xan_t12_symlit_names(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_cons(true, Acc);
        false -> case (xan_proper_list_len(Acc) > xan_t12_max_union_arms()) of
            true -> al_cons(nil, ("Singleton symbol union exceeds the " ++ al_str(xan_t12_max_union_arms()) ++ " arm cap"));
            false -> case (not al_truthy(xan_t12_symlit_p(al_car(Xs)))) of
                true -> xan_t12_symlit_names(al_cdr(Xs), Acc);
                false -> Nm = xan_t12_symlit_name(al_car(Xs)),
                case al_truthy(member(Nm, Acc)) of
                    true -> al_cons(nil, ("Duplicate singleton symbol union arm '" ++ Nm ++ "'"));
                    false -> xan_t12_symlit_names(al_cdr(Xs), xan_insert_str_sorted(Nm, Acc))
                end
            end
        end
    end.

%% Drop the singleton symbol arms of a union so the pre-existing ordinary member validator sees only ordinary types.
xan_t12_drop_quoted(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xan_t12_drop_quoted(
                al_cdr(Xs),
                case al_truthy(xan_t12_quoted_p(al_car(Xs))) of
                    true -> Acc;
                    false -> al_cons(al_car(Xs), Acc)
                end
            )
    end.

%% Gate the singleton symbol arms of a (or ...) type: every quoted arm must be a real symbol literal, the arms
%% must be pairwise distinct, and they are only admitted where the caller discharges the membership fact
%% (parameter, return, field and alias positions, never nested inside a container).
xan_t12_or_symlits_ok_p(Xs, AllowSymlit) ->
    case (not al_truthy(xan_t12_any_quoted_p(Xs))) of
        true -> true;
        false ->
            case (not (AllowSymlit =:= nil orelse AllowSymlit =:= [])) of
                true ->
                    case al_truthy(xan_t12_quoted_arms_ok_p(Xs)) of
                        true ->
                            (not al_null(al_car(xan_t12_symlit_names(Xs, nil))));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True for a type expression that is exactly a CLOSED singleton symbol union: 'ok, or an (or ...) whose arms are
%% all singleton symbol literals. Only a closed union carries a membership fact and drives case exhaustiveness.
xan_t12_closed_symset_type_p(Ty) ->
    case al_truthy(xan_t12_symlit_p(Ty)) of
        true -> true;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xan_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty)) andalso
            (string:lowercase(al_str(al_car(Ty))) =:= "or") andalso
            (xan_proper_list_len(al_cdr(Ty)) >= 2)) of
            true -> case al_truthy(xan_t12_quoted_arms_ok_p(al_cdr(Ty))) of
                true ->
                    (al_null(xan_t12_drop_quoted(al_cdr(Ty), nil)) andalso
                        (not al_null(al_car(xan_t12_symlit_names(al_cdr(Ty), nil)))));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Sorted de-duplicated member names of a closed singleton symbol type, or nil when the type is not one.
xan_t12_closed_symset_names(Ty) ->
    case al_truthy(xan_t12_symlit_p(Ty)) of
        true -> [xan_t12_symlit_name(Ty)];
        false -> case al_truthy(xan_t12_closed_symset_type_p(Ty)) of
            true -> R = xan_t12_symlit_names(al_cdr(Ty), nil),
            case al_null(al_car(R)) of
                true -> nil;
                false -> al_cdr(R)
            end;
            false -> nil
        end
    end.

%% Build the internal singleton-symbol-union kind from an already sorted de-duplicated member-name list.
xan_t12_symset_kind(Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> al_cons(symset, Names)
    end.

%% True for a singleton-symbol-union semantic kind: declared `(symset "a" ...)` or inferred/narrowed `(symset-inf "a" ...)`.
xan_t12_symset_k_p(K) ->
    ((is_list(K) andalso K =/= []) andalso
        ((al_car(K) =:= symset) orelse (al_car(K) =:= 'symset-inf')) andalso
        al_pairp(al_cdr(K)) andalso
        is_list(al_car(al_cdr(K)))).

%% True when a singleton-symbol-union kind comes from inference or flow narrowing rather than a declared annotation.
xan_t12_symset_inf_p(K) ->
    ((is_list(K) andalso K =/= []) andalso
        (al_car(K) =:= 'symset-inf') andalso
        al_pairp(al_cdr(K)) andalso
        is_list(al_car(al_cdr(K)))).

%% A singleton-symbol-union value is exactly a symbol at runtime, so every runtime value-shape query views one as
%% a plain sym; the closed membership refinement rides on the implicit requires fact, never on the runtime shape.
xan_t12_sym_view(K) ->
    case al_truthy(xan_t12_symset_k_p(K)) of
        true -> sym;
        false -> K
    end.

%% Semantic kind of a quoted symbol literal VALUE: an inferred singleton set holding that symbol, so a literal
%% flows into a declared singleton or closed-union type while staying open under a catch-all `case`.
xan_t12_sym_lit_kind(Qv) ->
    case al_truthy(xan_name_sym_p(Qv)) of
        true -> ['symset-inf' | [string:lowercase(al_str(Qv))]];
        false -> sym
    end.

%% True when every member of one sorted name list also appears in the other, the only direction along which a
%% singleton symbol union flows into another.
xan_t12_names_subset_p(As, Bs) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case al_truthy(member(al_car(As), Bs)) of
            true -> xan_t12_names_subset_p(al_cdr(As), Bs);
            false -> nil
        end
    end.

%% Collect the member names of every symset kind in a flattened union member list, merged and sorted.
xan_t12_collect_symset_names(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case al_truthy(xan_t12_symset_k_p(al_car(Ks))) of
            true -> xan_t12_collect_symset_names(al_cdr(Ks), xan_t12_merge_names(al_cdr(al_car(Ks)), Acc));
            false -> xan_t12_collect_symset_names(al_cdr(Ks), Acc)
        end
    end.

%% Fold one sorted name list into another, keeping the result sorted and de-duplicated.
xan_t12_merge_names(Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false -> xan_t12_merge_names(al_cdr(Ns), xan_insert_str_sorted(al_car(Ns), Acc))
    end.

%% Drop every symset member from a flattened union member list, preserving the order of the ordinary members.
xan_t12_drop_symsets(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_t12_drop_symsets(
                al_cdr(Ks),
                case al_truthy(xan_t12_symset_k_p(al_car(Ks))) of
                    true -> Acc;
                    false -> al_cons(al_car(Ks), Acc)
                end
            )
    end.

%% Merge every singleton-symbol member of a flattened union into ONE symset kind, so a closed union collapses to a
%% single symset and a mixed union such as (or 'ok str) keeps exactly one symset member beside its ordinary ones.
xan_t12_merge_symsets(Ks) ->
    Names = xan_t12_collect_symset_names(Ks, nil),
    case (Names =:= nil orelse Names =:= []) of
        true -> Ks;
        false -> al_cons(al_cons(symset, Names), xan_t12_drop_symsets(Ks, nil))
    end.

%% Build the eq test one union arm contributes to a subject's membership fact.
xan_t12_sym_eq(Subj, Nm) ->
    [eq, Subj, [quote, al_sym(Nm)]].

%% Build the per-arm eq tests of a closed union's membership fact, in sorted member order.
xan_t12_sym_eqs(Subj, Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_t12_sym_eqs(Subj, al_cdr(Names), al_cons(xan_t12_sym_eq(Subj, al_car(Names)), Acc))
    end.

%% Build the membership fact a closed singleton symbol type asserts about a subject term: a single eq test, or the
%% disjunction of the eq tests of the union's arms. This is the whole proof content of feature #4.
xan_t12_symset_fact(Subj, Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Names)) of
            true -> xan_t12_sym_eq(Subj, al_car(Names));
            false -> al_cons('or', xan_t12_sym_eqs(Subj, Names, nil))
        end
    end.

%% Membership fact contributed by one declared type when it is a closed singleton symbol type, else nil.
xan_t12_symset_type_fact(Ty, Subj) ->
    Ns = xan_t12_closed_symset_names(Ty),
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> xan_t12_symset_fact(Subj, Ns)
    end.

%% Collect, in parameter order, the membership facts a pure function's singleton symbol parameter types assume,
%% mirroring the literal length index: the entry guard establishes them, so assuming them is sound.
xan_t12_symset_param_facts(Names, Types, Acc) ->
    case ((Names =:= nil orelse Names =:= []) orelse (Types =:= nil orelse Types =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = xan_t12_symset_type_fact(al_car(Types), al_car(Names)),
            xan_t12_symset_param_facts(
                al_cdr(Names),
                al_cdr(Types),
                case (F =:= nil orelse F =:= []) of
                    true -> Acc;
                    false -> al_cons(F, Acc)
                end
            )
    end.

%% Build the membership obligation a singleton symbol return type adds, so the result is PROVEN to be a member of
%% the declared union rather than assumed.
xan_t12_symset_ret_ens(Ty) ->
    F = xan_t12_symset_type_fact(Ty, result),
    case (F =:= nil orelse F =:= []) of
        true -> nil;
        false -> [F]
    end.

%% True for a case clause head that is the catch-all marker t or else, which always satisfies coverage.
xan_t12_case_default_p(Keys) ->
    ((Keys =:= 'else') orelse (Keys =:= true)).

%% Normalize one case clause head into its list of literal key datums, matching the reader's key-list form.
xan_t12_case_key_list(Keys) ->
    case (is_list(Keys) andalso Keys =/= []) of
        true -> Keys;
        false -> case (Keys =:= nil orelse Keys =:= []) of
            true -> nil;
            false -> [Keys]
        end
    end.

%% True when any clause of a case is the t/else catch-all.
xan_t12_case_has_default_p(Cls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xan_t12_case_default_p(al_car(al_car(Cls))))) of
            true -> true;
            false -> xan_t12_case_has_default_p(al_cdr(Cls))
        end
    end.

%% Reject every case key that can never match a symbol-kinded scrutinee. A quoted key is the two-element LIST
%% (quote s) at runtime (case keys are unevaluated datums), so it never equals a symbol: it is named explicitly so
%% the author writes the bare key instead of getting a vacuously unreachable arm.
xan_t12_case_check_keys(Ks, Names) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> [true];
        false -> case al_truthy(xan_t12_quoted_p(al_car(Ks))) of
            true -> al_cons(nil, ("Quoted-symbol case key " ++ al_str(al_car(Ks)) ++ " can never match a symbol scrutinee (case keys are literal datums, so it is the list (quote " ++ al_str(al_car(al_cdr(al_car(Ks)))) ++ ")); write the bare key (" ++ al_str(al_car(al_cdr(al_car(Ks)))) ++ " ...)"));
            false -> case (not is_atom(al_car(Ks))) of
                true -> al_cons(nil, ("Case key " ++ al_str(al_car(Ks)) ++ " can never match a symbol scrutinee"));
                false -> case ((not (Names =:= nil orelse Names =:= [])) andalso
                    (not al_truthy(member(string:lowercase(al_str(al_car(Ks))), Names)))) of
                    true -> al_cons(nil, ("Unreachable case arm: key '" ++ al_str(al_car(Ks)) ++ "' is not a member of the closed symbol union of the scrutinee"));
                    false -> xan_t12_case_check_keys(al_cdr(Ks), Names)
                end
            end
        end
    end.

%% Validate every non-default clause of a case over a symbol-kinded scrutinee and accumulate the covered members.
xan_t12_case_scan_clauses(Cls, Names, Cov) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_cons(true, Cov);
        false ->
            Cl = al_car(Cls),
            case ((not (is_list(Cl) andalso Cl =/= [])) orelse al_truthy(xan_t12_case_default_p(al_car(Cl)))) of
                true -> xan_t12_case_scan_clauses(al_cdr(Cls), Names, Cov);
                false ->
                    xan_let_ok(
                        (a__k(xan_t12_case_check_keys(xan_t12_case_key_list(al_car(Cl)), Names)))(),
                        xan_t12_case_scan_clauses(
                            al_cdr(Cls),
                            Names,
                            xan_t12_case_add_cov(xan_t12_case_key_list(al_car(Cl)), Cov)
                        )
                    )
            end
    end.

%% Record the union members one clause's key list covers.
xan_t12_case_add_cov(Ks, Cov) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Cov;
        false ->
            xan_t12_case_add_cov(
                al_cdr(Ks),
                case is_atom(al_car(Ks)) of
                    true -> al_cons(string:lowercase(al_str(al_car(Ks))), Cov);
                    false -> Cov
                end
            )
    end.

%% Name the first member of a closed union no arm covers, or nil when the case is exhaustive.
xan_t12_case_missing(Names, Cov) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case al_truthy(member(al_car(Names), Cov)) of
            true -> xan_t12_case_missing(al_cdr(Names), Cov);
            false -> al_car(Names)
        end
    end.

%% Enforce feature #4's case rules on a scrutinee of symbol kind: declared 2+ member unions keep the
%% unreachable-arm check even under a `t`/`else` catch-all, while inferred/narrowed unions (`symset-inf`) and
%% lone singletons stay open under a catch-all (still rejecting quoted keys and enforcing coverage without one).
xan_t12_case_symset_check(Cls, Sk) ->
    K = xan_strip_utd(Sk),
    case al_truthy(xan_t12_symset_k_p(K)) of
        true -> Hasdef = xan_t12_case_has_default_p(Cls),
        Isopen = case al_truthy(Hasdef) of
            true ->
                case xan_t12_symset_inf_p(K) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not al_pairp(al_cdr(al_cdr(K))))
                end;
            false -> nil
        end,
        ChkNames = case al_truthy(Isopen) of
            true -> nil;
            false -> al_cdr(K)
        end,
        xan_let_ok(
            (cv(xan_t12_case_scan_clauses(Cls, ChkNames, nil)))(),
            begin
                Miss = case al_truthy(Hasdef) of
                    true -> nil;
                    false -> xan_t12_case_missing(al_cdr(K), cv)
                end,
                case (Miss =:= nil orelse Miss =:= []) of
                    true -> [true];
                    false -> al_cons(nil, ("Non-exhaustive case over closed symbol union: no arm covers '" ++ Miss ++ "' and there is no t/else arm"))
                end
            end
        );
        false -> case (K =:= sym) of
            true -> xan_t12_case_scan_clauses(Cls, nil, nil);
            false -> [true]
        end
    end.

%% Drop one symbol name from a sorted symset member list, used by false-branch `(eq x 'nm)` narrowing.
xan_t12_drop_sym_name(Ms, Nm, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ms) =:= Nm) of
            true -> xan_t12_drop_sym_name(al_cdr(Ms), Nm, Acc);
            false -> xan_t12_drop_sym_name(al_cdr(Ms), Nm, al_cons(al_car(Ms), Acc))
        end
    end.

%% Narrow one symbol-kinded variable binding under `(eq v 'nm)` / `(equal v 'nm)` and branch polarity.
xan_t12_narrow_sym_kind(K, Nm, Polarity) ->
    Utd = xan_utd_p(K),
    Bk = xan_strip_utd(K),
    Isopt = ((is_list(Bk) andalso Bk =/= []) andalso (al_car(Bk) =:= opt)),
    In = case al_truthy(Isopt) of
        true -> al_cdr(Bk);
        false -> Bk
    end,
    case al_truthy(xan_t12_symset_k_p(In)) of
        true -> Ms = al_cdr(In),
        case al_truthy(Polarity) of
            true ->
                case al_truthy(member(Nm, Ms)) of
                    true ->
                        Nk = ['symset-inf', Nm],
                        case al_truthy(Utd) of
                            true -> al_cons(utd, Nk);
                            false -> Nk
                        end;
                    false -> K
                end;
            false ->
                Rest = xan_t12_drop_sym_name(Ms, Nm, nil),
                case (Rest =:= nil orelse Rest =:= []) of
                    true -> K;
                    false ->
                        Nk0 = al_cons('symset-inf', Rest),
                        Nk1 = case al_truthy(Isopt) of
                            true -> al_cons(opt, Nk0);
                            false -> Nk0
                        end,
                        case al_truthy(Utd) of
                            true -> al_cons(utd, Nk1);
                            false -> Nk1
                        end
                end
        end;
        false -> case (al_truthy(Polarity) andalso (In =:= sym)) of
            true -> Nk_1 = ['symset-inf', Nm],
            case al_truthy(Utd) of
                true -> al_cons(utd, Nk_1);
                false -> Nk_1
            end;
            false -> K
        end
    end.

%% Narrow a local variable in `(env . state)` pairs through an `(eq v 's)` / `(equal 's v)` test.
xan_t12_narrow_sym_eq_ests(A, B, Polarity, Ests, Acc) ->
    V = case (is_atom(A) andalso al_truthy(xan_t12_symlit_p(B))) of
        true -> A;
        false -> case (is_atom(B) andalso al_truthy(xan_t12_symlit_p(A))) of
            true -> B;
            false -> nil
        end
    end,
    Nm = case (is_atom(A) andalso al_truthy(xan_t12_symlit_p(B))) of
        true -> xan_t12_symlit_name(B);
        false -> case (is_atom(B) andalso al_truthy(xan_t12_symlit_p(A))) of
            true -> xan_t12_symlit_name(A);
            false -> nil
        end
    end,
    case ((V =:= nil orelse V =:= []) orelse (Nm =:= nil orelse Nm =:= [])) of
        true -> Ests;
        false -> xan_t12_narrow_sym_eq_loop(V, Nm, Polarity, Ests, Acc)
    end.

%% Worker rewriting `v`'s kind in each `(env . state)` pair.
xan_t12_narrow_sym_eq_loop(V, Nm, Polarity, Ests, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Es = al_car(Ests),
            Env = al_car(Es),
            St = al_cdr(Es),
            case (not maps:is_key(V, Env)) of
                true -> xan_t12_narrow_sym_eq_loop(V, Nm, Polarity, al_cdr(Ests), al_cons(Es, Acc));
                false ->
                    Bk = maps:get(V, Env, nil),
                    Nk = xan_t12_narrow_sym_kind(al_cdr(Bk), Nm, Polarity),
                    xan_t12_narrow_sym_eq_loop(
                        V,
                        Nm,
                        Polarity,
                        al_cdr(Ests),
                        al_cons(al_cons(al_put(Env, V, al_cons(al_car(Bk), Nk)), St), Acc)
                    )
            end
    end.

%% Every implicit entry assumption a pure function's parameter types contribute, in declaration order: the
%% Wave-T9B literal length indexes first, then the Wave-T12 singleton symbol memberships.
xan_t12_implicit_param_facts(Names, Types) ->
    xan_append_fast(
        xan_tylen_param_facts(Names, Types, nil),
        xan_t12_symset_param_facts(Names, Types, nil)
    ).

%% Every implicit return obligation a function's return type contributes, so each is PROVEN, never assumed.
xan_t12_implicit_ret_ens(Ty) ->
    xan_append_fast(xan_tylen_ret_ens(Ty), xan_t12_symset_ret_ens(Ty)).

%% Term kinds the kernel compares structurally must never distinguish a closed singleton symbol union or refined
%% ADT type argument from the runtime kind it refines: the refinement lives in path hypotheses, never in a term's
%% runtime kind, so refined and unrefined values stay congruent in the SMT term table.
xan_t12_term_kind_view(K) ->
    case al_truthy(xan_t12_symset_k_p(K)) of
        true -> sym;
        false -> case al_truthy(xan_t12_ref_k_p(K)) of
            true -> xan_t12_term_kind_view(al_car(al_cdr(K)));
            false -> case (not (is_list(K) andalso K =/= [])) of
                true -> K;
                false -> al_cons(xan_t12_term_kind_view(al_car(K)), xan_t12_term_kind_view(al_cdr(K)))
            end
        end
    end.

%% A length slot the verifier admits in a validated type: today's literal index, or a Wave-T12 length VARIABLE
%% bound by the enclosing generic def/def- header. A free symbol is rejected, so no length is ever unanchored.
xan_t12_tylen_slot_p(X, TpSet) ->
    case xan_tylen_lit_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case al_truthy(xan_name_sym_p(X)) of
                true ->
                    ((not (TpSet =:= nil orelse TpSet =:= [])) andalso maps:is_key(X, TpSet));
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xan_t21c_lin_slot_p(X, TpSet)
            end
    end.

%% Length slot as seen when canonicalizing an ALREADY VALIDATED type into a kind, where the binding scope is no
%% longer available: the length never enters the kind, so admitting any bound name here loses nothing.
xan_t12_tylen_slot_k_p(X) ->
    case xan_tylen_lit_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xan_name_sym_p(X) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xan_t21c_lin_shape_p(X)
            end
    end.

%% The top-level length index expression of a length-indexed vector type, or nil when the type carries none.
xan_t12_tylen_index(Ty) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xan_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)))) of
        true -> nil;
        false ->
            Bs = xan_unbang_type_str(al_car(Ty)),
            N = xan_proper_list_len(al_cdr(Ty)),
            case ((Bs =:= "vec") andalso (N =:= 2)) of
                true -> al_nth(2, Ty);
                false -> case (al_truthy(xan_packed_vec_base_p(Bs)) andalso (N =:= 1)) of
                    true -> al_car(al_cdr(Ty));
                    false -> nil
                end
            end
    end.

%% True when a type's top-level length index is a literal, which keeps today's exact Wave-T9B behaviour and
%% today's exact error messages (including the hard float-lane rejection).
xan_t12_tylen_literal_index_p(Ty) ->
    xan_tylen_lit_p(xan_t12_tylen_index(Ty)).

%% The length VARIABLE a type's top-level index names, or nil when the index is literal, absent or unbound.
xan_t12_tylen_var(Ty, TpSet) ->
    Ix = xan_t12_tylen_index(Ty),
    case (al_truthy(xan_name_sym_p(Ix)) andalso
        (not (TpSet =:= nil orelse TpSet =:= [])) andalso
        maps:is_key(Ix, TpSet)) of
        true -> Ix;
        false -> nil
    end.

%% The length builtin modelling a length-indexed type's base, or nil for the unmodelled float lanes.
xan_t12_tylen_op(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
        true -> xan_tylen_len_op(xan_unbang_type_str(al_car(Ty)));
        false -> nil
    end.

%% Drop the top-level length index from a type so the remaining positions can be scanned for ordinary type
%% parameter uses; this is how a header symbol used as BOTH a length and an element type is caught.
xan_t12_strip_len_index(Ty) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xan_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)))) of
        true -> Ty;
        false ->
            Bs = xan_unbang_type_str(al_car(Ty)),
            N = xan_proper_list_len(al_cdr(Ty)),
            case ((Bs =:= "vec") andalso (N =:= 2)) of
                true -> [al_car(Ty), al_car(al_cdr(Ty))];
                false -> case (al_truthy(xan_packed_vec_base_p(Bs)) andalso (N =:= 1)) of
                    true -> [al_car(Ty)];
                    false -> Ty
                end
            end
    end.

%% Collect every bound type parameter a type expression mentions, with an explicit stack so deep types are safe.
xan_t12_tvars_loop(Stk, Tps, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_atom(E) andalso (not al_null(member(E, Tps)))) of
                true -> xan_t12_tvars_loop(Rem, Tps, al_cons(E, Acc));
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xan_t12_tvars_loop([al_car(E) | al_cons(al_cdr(E), Rem)], Tps, Acc);
                    false -> xan_t12_tvars_loop(Rem, Tps, Acc)
                end
            end
    end.

%% Collect the type parameters a signature uses in ordinary (non length-slot) positions.
xan_t12_elem_tvars(Tys, Tps, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> Acc;
        false ->
            xan_t12_elem_tvars(
                al_cdr(Tys),
                Tps,
                xan_t12_tvars_loop([xan_t12_strip_len_index(al_car(Tys))], Tps, Acc)
            )
    end.

%% Name the first header parameter used BOTH as a vector length index and as an ordinary type parameter, which
%% the Wave-T12 grammar forbids outright, or nil when the signature is clean.
xan_t12_vlen_tvar_conflict(Tys, Tps, TpSet) ->
    xan_t12_first_member(xan_t12_len_tvars(Tys, TpSet, nil), xan_t12_elem_tvars(Tys, Tps, nil)).

%% Collect the type parameters a signature uses as top-level vector length indexes.
xan_t12_len_tvars(Tys, TpSet, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> Acc;
        false -> xan_t12_len_tvars(al_cdr(Tys), TpSet, xan_t21c_type_len_vars(al_car(Tys), TpSet, Acc))
    end.

%% First element of one list that also occurs in the other, or nil when the two are disjoint.
xan_t12_first_member(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (not al_null(member(al_car(Xs), Ys))) of
            true -> al_car(Xs);
            false -> xan_t12_first_member(al_cdr(Xs), Ys)
        end
    end.

%% Collect, in declaration order, the (name . len-op) pairs of the parameters a length variable indexes on a base
%% whose length the verifier models; float lanes are skipped because no fact about them could ever be discharged.
xan_t12_vlen_anchors(Names, Types, Nv, TpSet, Acc) ->
    case ((Names =:= nil orelse Names =:= []) orelse (Types =:= nil orelse Types =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            V = xan_t12_tylen_var(al_car(Types), TpSet),
            Op = xan_t12_tylen_op(al_car(Types)),
            xan_t12_vlen_anchors(
                al_cdr(Names),
                al_cdr(Types),
                Nv,
                TpSet,
                case ((not (V =:= nil orelse V =:= [])) andalso
                    (V =:= Nv) andalso
                    (not (Op =:= nil orelse Op =:= []))) of
                    true -> al_cons(al_cons(al_car(Names), Op), Acc);
                    false -> Acc
                end
            )
    end.

%% Build the entry length-equality preconditions one length variable contributes: every later indexed parameter
%% must have the same modelled length as the anchor. Only the RELATION is assumed, never an absolute length,
%% which is exactly what the compiler's runtime entry guard establishes.
xan_t12_vlen_eqs(Anchor, Rest, Acc) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_t12_vlen_eqs(
                Anchor,
                al_cdr(Rest),
                al_cons(['=', [al_cdr(al_car(Rest)), al_car(al_car(Rest))], [al_cdr(Anchor), al_car(Anchor)]], Acc)
            )
    end.

%% Build the implicit requires and ensures one length variable of a signature contributes, failing closed when the
%% variable reaches the return type with no modelled anchor parameter to discharge it against.
xan_t12_vlen_one(Names, Types, RetTy, Nv, TpSet, Ctx) ->
    Anchors = xan_t12_vlen_anchors(Names, Types, Nv, TpSet, nil),
    RetV = xan_t12_tylen_var(RetTy, TpSet),
    RetOp = xan_t12_tylen_op(RetTy),
    RetHas = ((not (RetV =:= nil orelse RetV =:= [])) andalso (RetV =:= Nv)),
    case (al_truthy(RetHas) andalso (Anchors =:= nil orelse Anchors =:= [])) of
        true -> al_cons(nil, ("Length variable '" ++ al_str(Nv) ++ "' appears in the return type of " ++ Ctx ++ " with no modelled anchor parameter to discharge it"));
        false -> case (al_truthy(RetHas) andalso (RetOp =:= nil orelse RetOp =:= [])) of
            true -> al_cons(nil, ("Length variable '" ++ al_str(Nv) ++ "' appears in the return type of " ++ Ctx ++ " on an unmodelled float lane, where no length obligation can be discharged"));
            false -> [true | al_cons(xan_t12_vlen_eqs(al_car(Anchors), al_cdr(Anchors), nil), case (al_truthy(RetHas) andalso (not (RetOp =:= nil orelse RetOp =:= []))) of
    true -> [['=', [RetOp, result], [al_cdr(al_car(Anchors)), al_car(al_car(Anchors))]]];
    false -> nil
end)]
        end
    end.

%% Fold the implicit length contracts of every length variable of a signature into one (requires . ensures) pair.
xan_t12_vlen_fold(Names, Types, RetTy, Tps, TpSet, Ctx, Reqs, Ens) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> [true | al_cons(lists:reverse(Reqs), lists:reverse(Ens))];
        false ->
            xan_let_ok(
                (r(xan_t12_vlen_one(Names, Types, RetTy, al_car(Tps), TpSet, Ctx)))(),
                xan_t12_vlen_fold(
                    Names,
                    Types,
                    RetTy,
                    al_cdr(Tps),
                    TpSet,
                    Ctx,
                    xan_rev_append(al_car(r), Reqs),
                    xan_rev_append(al_cdr(r), Ens)
                )
            )
    end.

%% Whole-signature entry point for feature #5: reject a header symbol used as both a length index and an element
%% type, then return the implicit length preconditions and the implicit length return obligation.
xan_t12_vlen_sig_facts(Names, Types, RetTy, Tps, Ctx) ->
    case al_truthy(xan_t21c_sig_has_compound_p(Types, RetTy)) of
        true -> xan_t21c_vlen_sig_facts(Names, Types, RetTy, Tps, xan_mod_bind_syms(Tps, #{}), Ctx);
        false -> case (Tps =:= nil orelse Tps =:= []) of
            true -> [true | [nil]];
            false -> TpSet = xan_mod_bind_syms(Tps, #{}),
            AllTys = case (RetTy =:= nil orelse RetTy =:= []) of
                true -> Types;
                false -> (Types ++ [RetTy])
            end,
            Bad = xan_t12_vlen_tvar_conflict(AllTys, Tps, TpSet),
            case (not (Bad =:= nil orelse Bad =:= [])) of
                true -> al_cons(nil, ("Type parameter '" ++ al_str(Bad) ++ "' of " ++ Ctx ++ " is used as both a vector length index and an element type"));
                false -> xan_t12_vlen_fold(Names, Types, RetTy, Tps, TpSet, Ctx, nil, nil)
            end
        end
    end.

%% Bind every length-only type parameter of a callee to a placeholder kind so signature instantiation resolves
%% each formal: a length carries no value kind, and its agreement is enforced by the implicit entry precondition
%% plus the static call-site length check, never by kind inference.
xan_t12_bind_length_tps(Ptypes, RetTy, Tps, Bind) ->
    TpSet = xan_mod_bind_syms(Tps, #{}),
    xan_t12_bind_len_loop(
        xan_t12_len_tvars(
            case (RetTy =:= nil orelse RetTy =:= []) of
                true -> Ptypes;
                false -> (Ptypes ++ [RetTy])
            end,
            TpSet,
            nil
        ),
        Bind
    ).

%% Seed one placeholder binding per length variable that unification left unconstrained.
xan_t12_bind_len_loop(Lvs, Bind) ->
    case (Lvs =:= nil orelse Lvs =:= []) of
        true -> Bind;
        false ->
            xan_t12_bind_len_loop(
                al_cdr(Lvs),
                case maps:is_key(al_car(Lvs), Bind) of
                    true -> Bind;
                    false -> al_put(Bind, al_car(Lvs), int)
                end
            )
    end.

%% Static length descriptor of one caller parameter: a literal length taken from its declared type, or a rigid
%% length variable the caller's own header binds. Anything else stays UNKNOWN and is simply left to the ordinary
%% proof obligation, so an unknown never makes a call pass vacuously.
xan_t12_caller_descrs(Names, Types, TpSet, Acc) ->
    case ((Names =:= nil orelse Names =:= []) orelse (Types =:= nil orelse Types =:= [])) of
        true -> Acc;
        false ->
            Ix = xan_t12_tylen_index(al_car(Types)),
            D = case al_truthy(xan_tylen_lit_p(Ix)) of
                true -> al_cons(lit, Ix);
                false -> case (al_truthy(xan_name_sym_p(Ix)) andalso
                    (not (TpSet =:= nil orelse TpSet =:= [])) andalso
                    maps:is_key(Ix, TpSet)) of
                    true -> al_cons(rigid, Ix);
                    false -> nil
                end
            end,
            xan_t12_caller_descrs(
                al_cdr(Names),
                al_cdr(Types),
                TpSet,
                case (D =:= nil orelse D =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, al_car(Names), D)
                end
            )
    end.

%% Render a static length descriptor for a call-site mismatch message.
xan_t12_descr_str(D) ->
    case (al_car(D) =:= lit) of
        true -> al_str(al_cdr(D));
        false -> ("rigid " ++ al_str(al_cdr(D)))
    end.

%% Collect the known static descriptors a call site binds to one callee length variable, in argument order.
xan_t12_call_descrs(Ptypes, Args, Nv, TpSet, Denv, Acc) ->
    case ((Ptypes =:= nil orelse Ptypes =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            V = xan_t12_tylen_var(al_car(Ptypes), TpSet),
            D = case (is_atom(al_car(Args)) andalso
                (not (Denv =:= nil orelse Denv =:= [])) andalso
                maps:is_key(al_car(Args), Denv)) of
                true -> maps:get(al_car(Args), Denv, nil);
                false -> nil
            end,
            xan_t12_call_descrs(
                al_cdr(Ptypes),
                al_cdr(Args),
                Nv,
                TpSet,
                Denv,
                case ((not (V =:= nil orelse V =:= [])) andalso (V =:= Nv) andalso (not (D =:= nil orelse D =:= []))) of
                    true -> al_cons(D, Acc);
                    false -> Acc
                end
            )
    end.

%% Reject a call that would instantiate one length variable two different ways; equality is transitive, so
%% comparing consecutive descriptors is enough to force the whole list to agree.
xan_t12_descrs_agree(Ds, Nv, Fname) ->
    case ((Ds =:= nil orelse Ds =:= []) orelse al_null(al_cdr(Ds))) of
        true -> [true];
        false -> case (al_car(Ds) =:= al_car(al_cdr(Ds))) of
            true -> xan_t12_descrs_agree(al_cdr(Ds), Nv, Fname);
            false -> al_cons(nil, ("Call to " ++ al_str(Fname) ++ " instantiates length variable '" ++ al_str(Nv) ++ "' two different ways: " ++ xan_t12_descr_str(al_car(Ds)) ++ " and " ++ xan_t12_descr_str(al_car(al_cdr(Ds)))))
        end
    end.

%% Check every length variable one call instantiates.
xan_t12_call_check_tps(Tps, Ptypes, Args, TpSet, Denv, Fname) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> [true];
        false ->
            xan_let_ok(
                (a__u(xan_t12_call_float_check(al_car(Tps), Ptypes, Args, TpSet, Denv, Fname)))(a__r(
                    xan_t12_descrs_agree(
                        xan_t12_call_descrs(Ptypes, Args, al_car(Tps), TpSet, Denv, nil),
                        al_car(Tps),
                        Fname
                    )
                )),
                xan_t12_call_check_tps(al_cdr(Tps), Ptypes, Args, TpSet, Denv, Fname)
            )
    end.

%% Count, for one callee length variable, how many argument positions it binds, how many of those sit on a base
%% whose length the verifier models, and how many arguments have no statically known length descriptor.
xan_t12_call_lane_stats(Ptypes, Args, Nv, TpSet, Denv, Total, Modelled, Unknown) ->
    case ((Ptypes =:= nil orelse Ptypes =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> al_vec([Total, Modelled, Unknown]);
        false ->
            V = xan_t12_tylen_var(al_car(Ptypes), TpSet),
            case ((V =:= nil orelse V =:= []) orelse (not (V =:= Nv))) of
                true -> xan_t12_call_lane_stats(al_cdr(Ptypes), al_cdr(Args), Nv, TpSet, Denv, Total, Modelled, Unknown);
                false ->
                    xan_t12_call_lane_stats(
                        al_cdr(Ptypes),
                        al_cdr(Args),
                        Nv,
                        TpSet,
                        Denv,
                        al_wrap((Total + 1)),
                        case al_null(xan_t12_tylen_op(al_car(Ptypes))) of
                            true -> Modelled;
                            false -> al_wrap((Modelled + 1))
                        end,
                        case (is_atom(al_car(Args)) andalso
                            (not (Denv =:= nil orelse Denv =:= [])) andalso
                            maps:is_key(al_car(Args), Denv)) of
                            true -> Unknown;
                            false -> al_wrap((Unknown + 1))
                        end
                    )
            end
    end.

%% A length variable carried ONLY by unmodelled float lanes contributes no implicit precondition, so no proof
%% obligation would catch a disagreement the static descriptors cannot see. Such a call therefore fails closed
%% unless every argument bound to that variable has a statically known length.
xan_t12_call_float_check(Nv, Ptypes, Args, TpSet, Denv, Fname) ->
    St = xan_t12_call_lane_stats(Ptypes, Args, Nv, TpSet, Denv, 0, 0, 0),
    case ((al_at(St, 0) >= 2) andalso (al_at(St, 1) =:= 0) andalso (al_at(St, 2) > 0)) of
        true -> al_cons(nil, ("Call to " ++ al_str(Fname) ++ " binds length variable '" ++ al_str(Nv) ++ "' only to unmodelled float lanes, where no length obligation exists, and cannot tell the" ++ " argument lengths apart statically"));
        false -> [true]
    end.

%% Last element of a non-empty proper list, which is a let binding's right-hand side under every spelling.
xan_t12_last_of(Xs) ->
    case al_null(al_cdr(Xs)) of
        true -> al_car(Xs);
        false -> xan_t12_last_of(al_cdr(Xs))
    end.

%% Right-hand sides of a let binding list, which are still scanned for calls under the OUTER environment.
xan_t12_let_rhss(Bnds, Acc) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bnds),
            xan_t12_let_rhss(
                al_cdr(Bnds),
                case ((is_list(B) andalso B =/= []) andalso
                    al_truthy(xan_proper_list_p(B)) andalso
                    (xan_proper_list_len(B) >= 2)) of
                    true -> al_cons(xan_t12_last_of(B), Acc);
                    false -> Acc
                end
            )
    end.

%% Extend the call-site descriptor environment with let-bound aliases of a parameter, so renaming a vector
%% cannot hide a length disagreement from the static check. Every binding resolves against the OUTER
%% environment, which is exact for `let` and conservative (more UNKNOWN, never less) for `let*`.
xan_t12_let_denv(Bnds, Denv, Acc) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Bnds),
            xan_t12_let_denv(
                al_cdr(Bnds),
                Denv,
                case ((is_list(B) andalso B =/= []) andalso
                    al_truthy(xan_proper_list_p(B)) andalso
                    (xan_proper_list_len(B) >= 2) andalso
                    al_truthy(xan_name_sym_p(al_car(B))) andalso
                    is_atom(xan_t12_last_of(B)) andalso
                    (not (Denv =:= nil orelse Denv =:= [])) andalso
                    maps:is_key(xan_t12_last_of(B), Denv)) of
                    true -> al_put(Acc, al_car(B), maps:get(xan_t12_last_of(B), Denv, nil));
                    false -> Acc
                end
            )
    end.

%% Check one call form against the callee's length variables.
xan_t12_check_one_call(Hd, Args, Fnmap, Denv) ->
    D = maps:get(Hd, Fnmap, nil),
    Tps = al_at(D, 10),
    case (Tps =:= nil orelse Tps =:= []) of
        true -> [true];
        false -> xan_t12_call_check_tps(Tps, al_at(D, 2), Args, xan_mod_bind_syms(Tps, #{}), Denv, Hd)
    end.

%% Walk a caller's expressions for calls whose length variables the call site would instantiate two different
%% ways. Quoted data is skipped so a datum never looks like a call.
xan_t12_walk_calls(Stk, Fnmap, Denv) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [true];
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((not (is_list(E) andalso E =/= [])) orelse (not al_truthy(xan_proper_list_p(E)))) of
                true -> xan_t12_walk_calls(Rem, Fnmap, Denv);
                false -> case (al_car(E) =:= quote) of
                    true -> xan_t12_walk_calls(Rem, Fnmap, Denv);
                    false -> case (is_atom(al_car(E)) andalso
                        ((al_car(E) =:= 'let') orelse (al_car(E) =:= 'let*') orelse (al_car(E) =:= 'par-let')) andalso
                        (xan_proper_list_len(E) >= 2) andalso
                        al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                        true -> xan_let_ok(
                            (a__r(xan_t12_walk_calls(xan_t12_let_rhss(al_car(al_cdr(E)), nil), Fnmap, Denv)))(a__b(xan_t12_walk_calls(al_cdr(al_cdr(E)), Fnmap, xan_t12_let_denv(al_car(al_cdr(E)), Denv, Denv)))),
                            xan_t12_walk_calls(Rem, Fnmap, Denv)
                        );
                        false -> case (is_atom(al_car(E)) andalso
                            (not (Fnmap =:= nil orelse Fnmap =:= [])) andalso
                            maps:is_key(al_car(E), Fnmap)) of
                            true -> xan_let_ok(
                                (a__c(xan_t12_check_one_call(al_car(E), al_cdr(E), Fnmap, Denv)))(),
                                xan_t12_walk_calls(xan_append_fast(al_cdr(E), Rem), Fnmap, Denv)
                            );
                            false -> xan_t12_walk_calls(xan_append_fast(E, Rem), Fnmap, Denv)
                        end
                    end
                end
            end
    end.

%% Program-wide entry point for the static call-site length-agreement rule of feature #5.
xan_t12_check_call_vlens(Defuns, Fnmap) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> [true];
        false ->
            D = al_car(Defuns),
            Denv = xan_t12_caller_descrs(al_at(D, 1), al_at(D, 2), xan_mod_bind_syms(al_at(D, 10), #{}), #{}),
            xan_let_ok(
                (a__b(xan_t12_walk_calls(al_at(D, 9), Fnmap, Denv)))(),
                xan_t12_check_call_vlens(al_cdr(Defuns), Fnmap)
            )
    end.

%% Type heads that build a container, function or union type: a refinement's Base is never one of them, so this
%% list is what keeps `(pair i64 (vec i64))` from being mistaken for `(Base binder pred)`.
xan_t12_ctor_head_p(S) ->
    case (S =:= "vec") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (S =:= "vector") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (S =:= "list") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (S =:= "pvec") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (S =:= "map") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (S =:= "pair") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (S =:= "fn") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (S =:= "function") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (S =:= "?") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (S =:= "or") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (S =:= "tuple") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (S =:= "values") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (S =:= "future") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (S =:= "pid") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (S =:= "struct") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (S =:= "quote") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (S =:= "__xan_nom") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            xan_packed_vec_base_p(S)
                                                                                                                                    end
                                                                                                                            end
                                                                                                                    end
                                                                                                            end
                                                                                                    end
                                                                                            end
                                                                                    end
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

%% True when every element of a list is a pair, which is what a refinement's predicate tail must be.
xan_t12_all_pairs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (not al_pairp(al_car(Xs))) of
                true -> nil;
                false -> xan_t12_all_pairs_p(al_cdr(Xs))
            end
        end
    end.

%% Recognize the Wave-T12 refinement shape `(Base binder pred1 pred2 ...)`: a proper list of length >= 3 whose
%% head names an atomic or 0-arity type (never a container head and never a parameterized declared type), whose
%% second element is a fresh binder symbol, and whose tail is one or more predicate pairs.
xan_t12_refine_shape_p(Ty, Tmap) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(Ty)) of
                true ->
                    case (xan_proper_list_len(Ty) >= 3) of
                        true ->
                            case is_atom(al_car(Ty)) of
                                true ->
                                    case (not al_null(al_car(Ty))) of
                                        true ->
                                            case (not (al_car(Ty) =:= true)) of
                                                true ->
                                                    case (not al_truthy(xan_sym_bang_p(al_car(Ty)))) of
                                                        true ->
                                                            case (not al_truthy(xan_t12_ctor_head_p(xan_unbang_type_str(al_car(Ty))))) of
                                                                true ->
                                                                    case (not ((not (Tmap =:= nil orelse Tmap =:= [])) andalso
                                                                        maps:is_key(al_car(Ty), Tmap) andalso
                                                                        (xan_tmap_arity(Tmap, al_car(Ty)) > 0))) of
                                                                        true ->
                                                                            case al_truthy(xan_name_sym_p(al_car(al_cdr(Ty)))) of
                                                                                true ->
                                                                                    case (not al_truthy(xan_builtin_type_name_p(string:lowercase(al_str(al_car(al_cdr(Ty))))))) of
                                                                                        true ->
                                                                                            xan_t12_all_pairs_p(al_cdr(al_cdr(Ty)));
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
            end;
        false -> nil
    end.

%% Validate and split one refined alias target into its base type, binder and predicate list, rejecting the
%% parameterized and zero-predicate forms the grammar lock excludes.
xan_t12_split_refine(An, Tps, Ty, Tmap, Amap) ->
    Bad = xan_t12_pred_free_bad(al_cdr(al_cdr(Ty)), al_car(al_cdr(Ty))),
    case (not (Tps =:= nil orelse Tps =:= [])) of
        true -> al_cons(nil, ("Refinement type alias '" ++ al_str(An) ++ "' cannot take type parameters"));
        false -> case al_null(al_cdr(al_cdr(Ty))) of
            true -> al_cons(nil, ("Refinement type alias '" ++ al_str(An) ++ "' declares no predicate"));
            false -> case (xan_proper_list_len(al_cdr(al_cdr(Ty))) > xan_t12_max_ref_preds()) of
                true -> al_cons(nil, ("Refinement type alias '" ++ al_str(An) ++ "' declares more than " ++ al_str(xan_t12_max_ref_preds()) ++ " predicates"));
                false -> case al_truthy(xan_t12_bad_binder_p(al_car(al_cdr(Ty)), Tmap, Amap, An)) of
                    true -> al_cons(nil, ("Refinement binder '" ++ al_str(al_car(al_cdr(Ty))) ++ "' of type alias '" ++ al_str(An) ++ "' shadows a declared type or a builtin operation"));
                    false -> case (not (Bad =:= nil orelse Bad =:= [])) of
                        true -> al_cons(nil, ("Refinement type alias '" ++ al_str(An) ++ "' uses the free name '" ++ al_str(Bad) ++ "' in its predicate; a refinement may only constrain its own binder '" ++ al_str(al_car(al_cdr(Ty))) ++ "'"));
                        false -> al_cons(true, al_vec([al_car(al_cdr(Ty)), al_cdr(al_cdr(Ty)), al_car(Ty)]))
                    end
                end
            end
        end
    end.

%% Name the first symbol a predicate list uses as a VALUE (an argument position, never a call head, never inside
%% quoted data) other than its own binder or a name a predicate `let` binds (Wave-T21 Section 5.5, scope-aware via
%% the shared core). Such a name would mean different things at different use sites, so it is refused.
xan_t12_pred_free_bad(Stk, Binder) ->
    xan_t21_pred_free(Stk, Binder).

%% Walk every alias target, splitting the refined ones out into a raw refinement map and rewriting their alias
%% entry to its plain base type, so the pre-existing alias normalizer, cycle detector and size cap still run.
xan_t12_collect_refines(Anames, Tmap, Amap, Rawmap) ->
    case (Anames =:= nil orelse Anames =:= []) of
        true -> [true | al_cons(Rawmap, Amap)];
        false ->
            An = al_car(Anames),
            Arec = maps:get(An, Amap, nil),
            Tps = al_at(Arec, 0),
            Tgt = al_at(Arec, 1),
            case (not al_truthy(xan_t12_refine_shape_p(Tgt, Tmap))) of
                true -> xan_t12_collect_refines(al_cdr(Anames), Tmap, Amap, Rawmap);
                false ->
                    xan_let_ok(
                        (sp(xan_t12_split_refine(An, Tps, Tgt, Tmap, Amap)))(),
                        xan_t12_collect_refines(
                            al_cdr(Anames),
                            Tmap,
                            al_put(Amap, An, al_vec([Tps, al_at(sp, 2)])),
                            al_put(Rawmap, An, sp)
                        )
                    )
            end
    end.

%% A plain alias whose target is a bare refined alias must INHERIT that refinement, or the predicate would be
%% silently dropped: `(type A Port)` makes `A` an unprotected base type and `(type B (A q ...))` would then
%% conjoin only its own predicate. The synthetic record carries no predicate of its own and chains through its
%% base, so the closure in xan-t12-ref-close supplies the inherited ones.
xan_t12_inherit_one(Anames, Amap, Rawmap, Changed) ->
    case (Anames =:= nil orelse Anames =:= []) of
        true -> al_cons(Changed, Rawmap);
        false ->
            An = al_car(Anames),
            Arec = maps:get(An, Amap, nil),
            Tgt = case (Arec =:= nil orelse Arec =:= []) of
                true -> nil;
                false -> al_at(Arec, 1)
            end,
            case (maps:is_key(An, Rawmap) orelse
                (Arec =:= nil orelse Arec =:= []) orelse
                (not al_null(al_at(Arec, 0))) orelse
                (not is_atom(Tgt)) orelse
                (not maps:is_key(Tgt, Rawmap))) of
                true -> xan_t12_inherit_one(al_cdr(Anames), Amap, Rawmap, Changed);
                false ->
                    xan_t12_inherit_one(
                        al_cdr(Anames),
                        Amap,
                        al_put(Rawmap, An, al_vec(['__xan_refv', nil, Tgt])),
                        true
                    )
            end
    end.

%% Repeat the inheritance pass until it reaches a fixpoint, so a chain of plain aliases over a refined one keeps
%% its predicate at every link. One sweep adds at least one record, so the alias count bounds the iteration.
xan_t12_inherit_refines(Anames, Fuel, Amap, Rawmap) ->
    R = xan_t12_inherit_one(Anames, Amap, Rawmap, nil),
    case al_null(al_car(R)) of
        true -> al_cons(true, al_cdr(R));
        false -> case (Fuel =< 0) of
            true -> al_cons(nil, ("Plain alias chain over a refinement type alias is deeper than " ++ al_str(xan_t12_max_ref_depth()) ++ " links"));
            false -> xan_t12_inherit_refines(Anames, al_wrap((Fuel - 1)), Amap, al_cdr(R))
        end
    end.

%% Does a predicate mention a symbol anywhere outside a quoted datum? Used both to find the binder and to refuse
%% a substitution that would capture a name the predicate already uses.
xan_t12_pred_mentions_loop(Stk, S) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (E =:= S) of
                true -> true;
                false -> case ((is_list(E) andalso E =/= []) andalso
                    al_truthy(xan_proper_list_p(E)) andalso
                    (al_car(E) =:= quote)) of
                    true -> xan_t12_pred_mentions_loop(Rem, S);
                    false -> case (is_list(E) andalso E =/= []) of
                        true -> xan_t12_pred_mentions_loop([al_car(E) | al_cons(al_cdr(E), Rem)], S);
                        false -> xan_t12_pred_mentions_loop(Rem, S)
                    end
                end
            end
    end.

%% Rewrite a refinement predicate's binder to the concrete subject, leaving quoted data and shadowed `let`/`let*` scopes untouched.
xan_t12_subst_pred(P, Binder, Subj) ->
    case (P =:= Binder) of
        true -> Subj;
        false -> case ((is_list(P) andalso P =/= []) andalso
            al_truthy(xan_proper_list_p(P)) andalso
            (al_car(P) =:= quote)) of
            true -> P;
            false -> case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xan_proper_list_p(P)) andalso
                ((al_car(P) =:= 'let') orelse (al_car(P) =:= 'let*')) andalso
                (xan_proper_list_len(P) >= 3) andalso
                al_truthy(xan_proper_list_p(al_car(al_cdr(P))))) of
                true -> IsStar = (al_car(P) =:= 'let*'),
                Br = xan_t12_subst_let_binds(al_car(al_cdr(P)), Binder, Subj, IsStar, nil, nil),
                [al_car(P) | al_cons(al_car(Br), case al_truthy(al_cdr(Br)) of
    true -> al_cdr(al_cdr(P));
    false -> xan_t12_subst_pred_list(al_cdr(al_cdr(P)), Binder, Subj, nil)
end)];
                false -> case (is_list(P) andalso P =/= []) of
                    true -> al_cons(xan_t12_subst_pred(al_car(P), Binder, Subj), xan_t12_subst_pred(al_cdr(P), Binder, Subj));
                    false -> P
                end
            end
        end
    end.

%% Substitute `binder -> subj` across `let` / `let*` initializers while preserving binder names and stopping on `let*` shadowing.
% local
xan_t12_subst_let_binds(Bs, Binder, Subj, IsStar, Shad, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(lists:reverse(Acc), Shad);
        false ->
            B = al_car(Bs),
            Nb = case ((is_list(B) andalso B =/= []) andalso
                al_pairp(al_cdr(B)) andalso
                (not (al_truthy(IsStar) andalso al_truthy(Shad)))) of
                true -> [al_car(B) | al_cons(xan_t12_subst_pred(al_nth(1, B), Binder, Subj), al_cdr(al_cdr(B)))];
                false -> B
            end,
            Bn = case ((is_list(B) andalso B =/= []) andalso is_atom(al_car(B))) of
                true -> al_car(B);
                false -> case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B)) andalso is_atom(al_car(al_car(B)))) of
                    true -> al_car(al_car(B));
                    false -> nil
                end
            end,
            xan_t12_subst_let_binds(
                al_cdr(Bs),
                Binder,
                Subj,
                IsStar,
                case Shad of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Bn =:= Binder) end,
                al_cons(Nb, Acc)
            )
    end.

%% Instantiate every predicate of a refinement on a concrete subject. Substitution is capture-AVOIDING by
%% refusing to capture: when the subject name already occurs in the predicate the contract would silently change
%% meaning, so the whole annotation fails closed instead.
xan_t12_refine_facts(Ref, Subj, Ctx, Acc) ->
    Binder = al_at(Ref, 0),
    Preds = al_at(Ref, 1),
    case ((not (Subj =:= Binder)) andalso al_truthy(xan_t12_pred_mentions_loop(Preds, Subj))) of
        true -> al_cons(nil, ("Refinement predicate of " ++ Ctx ++ " already mentions '" ++ al_str(Subj) ++ "', so binding it would capture that name (rename the parameter or the predicate)"));
        false -> al_cons(true, xan_t12_subst_pred_list(Preds, Binder, Subj, Acc))
    end.

%% Substitute a refinement's binder across its whole predicate list.
xan_t12_subst_pred_list(Preds, Binder, Subj, Acc) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_t12_subst_pred_list(
                al_cdr(Preds),
                Binder,
                Subj,
                al_cons(xan_t12_subst_pred(al_car(Preds), Binder, Subj), Acc)
            )
    end.

%% Close one refined alias over its base chain: a chained alias such as (type PrivPort (Port p (<= p 1023)))
%% carries the CONJUNCTION of the base alias's predicates and its own, both expressed over its own binder. The
%% visiting set rejects a refinement cycle exactly as the alias cycle detector does for ordinary aliases.
xan_t12_ref_close(An, Rawmap, Visiting, Memo, Depth) ->
    case (Depth > xan_t12_max_ref_depth()) of
        true -> al_cons(nil, ("Refinement type alias chain deeper than " ++ al_str(xan_t12_max_ref_depth()) ++ " at '" ++ al_str(An) ++ "'"));
        false -> case maps:is_key(An, Visiting) of
            true -> al_cons(nil, ("Cyclic refinement type alias involving '" ++ al_str(An) ++ "'"));
            false -> case maps:is_key(An, Memo) of
                true -> al_cons(true, Memo);
                false -> case (not maps:is_key(An, Rawmap)) of
                    true -> al_cons(true, Memo);
                    false -> Rec = maps:get(An, Rawmap, nil),
                    Binder = al_at(Rec, 0),
                    Preds = al_at(Rec, 1),
                    Base = al_at(Rec, 2),
                    case (not maps:is_key(Base, Rawmap)) of
                        true -> al_cons(true, al_put(Memo, An, al_vec([Binder, Preds])));
                        false ->
                            xan_let_ok(
                                (m1(xan_t12_ref_close(Base, Rawmap, al_put(Visiting, An, true), Memo, al_wrap((Depth + 1)))))(),
                                begin
                                    Brec = maps:get(Base, m1, nil),
                                    case (Brec =:= nil orelse Brec =:= []) of
                                        true -> al_cons(true, al_put(m1, An, al_vec([Binder, Preds])));
                                        false ->
                                            xan_let_ok(
                                                (bf(xan_t12_refine_facts(Brec, Binder, ("type alias '" ++ al_str(An) ++ "'"), nil)))(),
                                                al_cons(true, al_put(m1, An, al_vec([Binder, xan_append_fast(bf, Preds)])))
                                            )
                                    end
                                end
                            )
                    end
                end
            end
        end
    end.

%% Close every refined alias over its base chain and attach the result to the normalized alias record, so the
%% type resolver can find a refinement by alias name without changing any existing signature.
xan_t12_attach_refines(Anames, Rawmap, NormAmap, Memo) ->
    case (Anames =:= nil orelse Anames =:= []) of
        true -> al_cons(true, NormAmap);
        false ->
            An = al_car(Anames),
            case (not maps:is_key(An, Rawmap)) of
                true -> xan_t12_attach_refines(al_cdr(Anames), Rawmap, NormAmap, Memo);
                false ->
                    xan_let_ok(
                        (m1(xan_t12_ref_close(An, Rawmap, #{}, Memo, 0)))(),
                        begin
                            Rec = maps:get(An, m1, nil),
                            Narec = maps:get(An, NormAmap, nil),
                            case ((Rec =:= nil orelse Rec =:= []) orelse (Narec =:= nil orelse Narec =:= [])) of
                                true -> xan_t12_attach_refines(al_cdr(Anames), Rawmap, NormAmap, m1);
                                false ->
                                    xan_t12_attach_refines(
                                        al_cdr(Anames),
                                        Rawmap,
                                        al_put(NormAmap, An, al_vec([al_at(Narec, 0), al_at(Narec, 1), Rec])),
                                        m1
                                    )
                            end
                        end
                    )
            end
    end.

%% The refinement a raw type expression carries, or nil: today exactly a bare reference to a refined alias.
xan_t12_type_refine(Ty, NormAmap) ->
    case (is_atom(Ty) andalso
        (not (NormAmap =:= nil orelse NormAmap =:= [])) andalso
        maps:is_key(Ty, NormAmap)) of
        true ->
            Rec = maps:get(Ty, NormAmap, nil),
            case (al_len(Rec) >= 3) of
                true -> al_at(Rec, 2);
                false -> nil
            end;
        false -> nil
    end.

%% Same as `xan-t12-type-refine`, respecting bound type parameters in `tp-set` so a type parameter shadows an alias.
xan_t12_type_refine_in(Ty, NormAmap, TpSet) ->
    case (is_atom(Ty) andalso (not (TpSet =:= nil orelse TpSet =:= [])) andalso maps:is_key(Ty, TpSet)) of
        true -> nil;
        false -> xan_t12_type_refine(Ty, NormAmap)
    end.

%% Does a raw type expression mention a refined alias anywhere at all (skipping bound type parameters in `tp-set`)?
xan_t12_mentions_refine_loop(Stk, NormAmap, TpSet) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_atom(E) andalso (not al_null(xan_t12_type_refine_in(E, NormAmap, TpSet)))) of
                true -> true;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xan_t12_mentions_refine_loop([al_car(E) | al_cons(al_cdr(E), Rem)], NormAmap, TpSet);
                    false -> xan_t12_mentions_refine_loop(Rem, NormAmap, TpSet)
                end
            end
    end.

%% True when every argument of a parameterized ADT type expression is either a bare refined alias or completely free
%% of refined aliases, so only direct generic-ADT arguments that the verifier discharges are admitted.
xan_t12_data_ref_args_ok_p(Args, NormAmap, TpSet) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case (not (is_list(Args) andalso Args =/= [])) of
            true -> nil;
            false -> case ((not al_null(xan_t12_type_refine_in(al_car(Args), NormAmap, TpSet))) orelse
                (not al_truthy(xan_t12_mentions_refine_loop([al_car(Args)], NormAmap, TpSet)))) of
                true -> xan_t12_data_ref_args_ok_p(al_cdr(Args), NormAmap, TpSet);
                false -> nil
            end
        end
    end.

%% True when `ty` is a top-level application of a declared parameterized `data` type whose arguments are each either
%% a bare refined alias or refinement-free, so constructors prove and match binders assume those predicates.
xan_t12_data_ref_app_p(Ty, Tmap, NormAmap, TpSet) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(Ty)) of
                true ->
                    case is_atom(al_car(Ty)) of
                        true ->
                            case al_truthy(xan_tmap_data_p(Tmap, al_car(Ty))) of
                                true ->
                                    case (xan_tmap_arity(Tmap, al_car(Ty)) > 0) of
                                        true ->
                                            xan_t12_data_ref_args_ok_p(al_cdr(Ty), NormAmap, TpSet);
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

%% The refinement a nullable `(? Alias)` type expression carries, skipping bound type parameters in `tp-set`.
xan_t12_opt_type_refine_in(Ty, NormAmap, TpSet) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xan_proper_list_p(Ty)) andalso
        (xan_proper_list_len(Ty) =:= 2) andalso
        is_atom(al_car(Ty)) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= "?")) of
        true -> xan_t12_type_refine_in(al_car(al_cdr(Ty)), NormAmap, TpSet);
        false -> nil
    end.

%% Wrapper preserving the 2-argument signature for callers without `tp-set`.
xan_t12_opt_type_refine(Ty, NormAmap) ->
    xan_t12_opt_type_refine_in(Ty, NormAmap, nil).

%% Wrap instantiated refinement predicates in a null guard `(or (null subj) ...)` for nullable `(? Alias)`.
xan_t12_opt_wrap_facts(Fs, Subj) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Fs)) of
            true -> [['or', [null, Subj], al_car(Fs)]];
            false -> [['or', [null, Subj], al_cons('and', Fs)]]
        end
    end.

%% A refined alias is admitted only where the caller discharges its predicate: the whole type (or nullable
%% `(? Alias)`) of a parameter or def return type, or a direct type argument of a top-level parameterized `data`
%% type there. Anywhere else the predicate would be erased, so it fails closed.
xan_t12_check_refine_pos_in(Ty, Tmap, NormAmap, TpSet, Ctx, AllowTop) ->
    Top = case al_truthy(AllowTop) of
        true ->
            case (not al_null(xan_t12_type_refine_in(Ty, NormAmap, TpSet))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not al_null(xan_t12_opt_type_refine_in(Ty, NormAmap, TpSet))) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xan_t12_data_ref_app_p(Ty, Tmap, NormAmap, TpSet) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xan_t18_ref_container_app_p(Ty, NormAmap, TpSet)
                            end
                    end
            end;
        false -> nil
    end,
    case (al_truthy(Top) orelse (not al_truthy(xan_t12_mentions_refine_loop([Ty], NormAmap, TpSet)))) of
        true -> al_cons(true, Ty);
        false -> al_cons(nil, ("Refinement type alias in " ++ Ctx ++ " where nothing discharges its predicate: " ++ al_str(Ty)))
    end.

%% Wrapper preserving the 4-argument signature for callers without `tmap` or `tp-set`.
xan_t12_check_refine_pos(Ty, NormAmap, Ctx, AllowTop) ->
    xan_t12_check_refine_pos_in(Ty, nil, NormAmap, nil, Ctx, AllowTop).

%% Expand one direct argument of a top-level generic `data` type, preserving a bare refined alias as an internal
%% `(__xan_ref base binder pred ...)` node so its invariant survives alias expansion into the ADT kind.
xan_t12_expand_data_arg(Arg, NormAmap, TpSet) ->
    Ref = xan_t12_type_refine_in(Arg, NormAmap, TpSet),
    case (Ref =:= nil orelse Ref =:= []) of
        true -> xan_expand_type(Arg, NormAmap, TpSet);
        false ->
            Base = al_at(maps:get(Arg, NormAmap, nil), 1),
            [true | ['__xan_ref' | [Base | al_cons(al_at(Ref, 0), al_at(Ref, 1))]]]
    end.

%% Expand all direct arguments of a top-level generic `data` type while preserving bare refined aliases.
xan_t12_expand_data_args(Args, NormAmap, TpSet, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (ea(xan_t12_expand_data_arg(al_car(Args), NormAmap, TpSet)))(),
                xan_t12_expand_data_args(al_cdr(Args), NormAmap, TpSet, al_cons(ea, Acc))
            )
    end.

%% Expand aliases in a type expression, preserving bare refined aliases placed directly in top-level generic `data`
%% arguments when `allow-top` is true so constructors and match binders can track and discharge their invariants.
xan_t12_expand_type(Ty, Tmap, NormAmap, TpSet, AllowTop) ->
    case (al_truthy(AllowTop) andalso al_truthy(xan_t12_data_ref_app_p(Ty, Tmap, NormAmap, TpSet))) of
        true -> xan_let_ok(
            (eargs(xan_t12_expand_data_args(al_cdr(Ty), NormAmap, TpSet, nil)))(),
            [true | al_cons(al_car(Ty), eargs)]
        );
        false -> case (al_truthy(AllowTop) andalso al_truthy(xan_t18_ref_container_app_p(Ty, NormAmap, TpSet))) of
            true -> xan_t18_expand_container_type(Ty, NormAmap, TpSet);
            false -> xan_expand_type(Ty, NormAmap, TpSet)
        end
    end.

%% Collect the implicit requires a function's refined parameter types contribute (including nullable `(? Alias)`),
%% reading the RAW parameter specs so the alias name, and therefore its predicate, is still visible before alias
%% expansion while respecting bound type parameters in `tp-set`.
xan_t12_refine_param_facts_in(Ps, NormAmap, TpSet, Ctx, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            P = al_car(Ps),
            case (is_atom(P) andalso (string:lowercase(al_str(P)) =:= "&rest")) of
                true -> al_cons(true, lists:reverse(Acc));
                false -> case ((is_list(P) andalso P =/= []) andalso
                    al_truthy(xan_proper_list_p(P)) andalso
                    (xan_proper_list_len(P) >= 2) andalso
                    al_truthy(xan_name_sym_p(al_car(P)))) of
                    true -> Ref = xan_t12_type_refine_in(al_car(al_cdr(P)), NormAmap, TpSet),
                    Oref = xan_t12_opt_type_refine_in(al_car(al_cdr(P)), NormAmap, TpSet),
                    case (not (Ref =:= nil orelse Ref =:= [])) of
                        true -> xan_let_ok(
                            (fs(xan_t12_refine_facts(Ref, al_car(P), Ctx, nil)))(),
                            xan_t12_refine_param_facts_in(al_cdr(Ps), NormAmap, TpSet, Ctx, xan_rev_append(fs, Acc))
                        );
                        false -> case (not (Oref =:= nil orelse Oref =:= [])) of
                            true -> xan_let_ok(
                                (fs(xan_t12_refine_facts(Oref, al_car(P), Ctx, nil)))(),
                                xan_t12_refine_param_facts_in(
                                    al_cdr(Ps),
                                    NormAmap,
                                    TpSet,
                                    Ctx,
                                    xan_rev_append(xan_t12_opt_wrap_facts(fs, al_car(P)), Acc)
                                )
                            );
                            false -> xan_t12_refine_param_facts_in(al_cdr(Ps), NormAmap, TpSet, Ctx, Acc)
                        end
                    end;
                    false -> xan_t12_refine_param_facts_in(al_cdr(Ps), NormAmap, TpSet, Ctx, Acc)
                end
            end
    end.

%% Wrapper preserving the 4-argument signature for callers without `tp-set`.
xan_t12_refine_param_facts(Ps, NormAmap, Ctx, Acc) ->
    xan_t12_refine_param_facts_in(Ps, NormAmap, nil, Ctx, Acc).

%% The implicit ensures a refined def return type (or nullable `(? Alias)`) contributes, skipping bound type
%% parameters in `tp-set`, so the result is PROVEN to satisfy the predicate instead of being assumed to.
xan_t12_refine_ret_ens_in(Ty, NormAmap, TpSet, Ctx) ->
    Ref = xan_t12_type_refine_in(Ty, NormAmap, TpSet),
    Oref = xan_t12_opt_type_refine_in(Ty, NormAmap, TpSet),
    case (not (Ref =:= nil orelse Ref =:= [])) of
        true -> xan_t12_refine_facts(Ref, result, Ctx, nil);
        false -> case (not (Oref =:= nil orelse Oref =:= [])) of
            true -> xan_let_ok(
                (fs(xan_t12_refine_facts(Oref, result, Ctx, nil)))(),
                al_cons(true, xan_t12_opt_wrap_facts(fs, result))
            );
            false -> [true]
        end
    end.

%% Wrapper preserving the 3-argument signature for callers without `tp-set`.
xan_t12_refine_ret_ens(Ty, NormAmap, Ctx) ->
    xan_t12_refine_ret_ens_in(Ty, NormAmap, nil, Ctx).

%% A raw positional write to a declared struct or ADT value could install a field violating a refinement
%% invariant, so it is named explicitly rather than falling through to the generic unmodelled-op message.
xan_t12_struct_valued_p(A, Env, Smap, Dmap) ->
    case is_atom(A) of
        true ->
            case (not (Env =:= nil orelse Env =:= [])) of
                true ->
                    case maps:is_key(A, Env) of
                        true ->
                            xan_t12_kind_has_inv_p(al_cdr(maps:get(A, Env, nil)), Smap, Dmap);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validate a refined field's base type and build its canonical internal form `(__xan_ref base binder pred ...)`.
%% The distinguished head keeps a refined field unambiguous everywhere a field type is inspected.
xan_t12_mk_refined_field(Base, Binder, Preds, Tmap, Amap, TpSet, Ctx) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> al_cons(nil, ("Refined field in " ++ Ctx ++ " declares no predicate"));
        false -> case (xan_proper_list_len(Preds) > xan_t12_max_ref_preds()) of
            true -> al_cons(nil, ("Refined field in " ++ Ctx ++ " declares more than " ++ al_str(xan_t12_max_ref_preds()) ++ " predicates"));
            false -> case al_truthy(xan_t12_bad_binder_p(Binder, Tmap, Amap, nil)) of
                true -> al_cons(nil, ("Refinement binder '" ++ al_str(Binder) ++ "' in " ++ Ctx ++ " shadows a declared type or a builtin operation"));
                false -> case (not al_null(xan_t12_pred_free_bad(Preds, Binder))) of
                    true -> al_cons(nil, ("Refined field in " ++ Ctx ++ " uses the free name '" ++ al_str(xan_t12_pred_free_bad(Preds, Binder)) ++ "' in its predicate; a refinement may only constrain its own binder '" ++ al_str(Binder) ++ "'"));
                    false -> case (not al_truthy(xan_type_expr_expanded_p(Base, Tmap, TpSet, TpSet, nil))) of
                        true -> al_cons(nil, ("Invalid base type of refined field in " ++ Ctx ++ ": " ++ al_str(Base)));
                        false -> case (not al_truthy(xan_tylen_free_loop([Base], TpSet))) of
                            true -> al_cons(nil, ("Refined field in " ++ Ctx ++ " may not carry a vector length index: " ++ al_str(Base)));
                            false -> [true | ['__xan_ref' | [Base | al_cons(Binder, Preds)]]]
                        end
                    end
                end
            end
        end
    end.

%% Resolve a struct or ADT field type, keeping any refinement attached so the constructor can PROVE it and the
%% accessor or match binder may ASSUME it. Refined aliases, nullable `(? Alias)`, and inline `(Base binder pred ...)`
%% are admitted; bound type parameters in `tp-set` always shadow same-named aliases.
xan_t12_resolve_field_type(Fty, Tmap, NormAmap, TpSet, Ctx) ->
    case (is_atom(Fty) andalso (not (TpSet =:= nil orelse TpSet =:= [])) andalso maps:is_key(Fty, TpSet)) of
        true -> al_cons(true, Fty);
        false ->
            Ref = xan_t12_type_refine_in(Fty, NormAmap, TpSet),
            Oref = xan_t12_opt_type_refine_in(Fty, NormAmap, TpSet),
            case (not (Ref =:= nil orelse Ref =:= [])) of
                true -> xan_t12_mk_refined_field(
                    al_at(maps:get(Fty, NormAmap, nil), 1),
                    al_at(Ref, 0),
                    al_at(Ref, 1),
                    Tmap,
                    NormAmap,
                    TpSet,
                    Ctx
                );
                false -> case (not (Oref =:= nil orelse Oref =:= [])) of
                    true -> xan_t12_mk_refined_field(
                        ['?', al_at(maps:get(al_car(al_cdr(Fty)), NormAmap, nil), 1)],
                        al_at(Oref, 0),
                        xan_t12_opt_wrap_facts(al_at(Oref, 1), al_at(Oref, 0)),
                        Tmap,
                        NormAmap,
                        TpSet,
                        Ctx
                    );
                    false -> case al_truthy(xan_t12_refine_shape_p(Fty, Tmap)) of
                        true -> case (not al_null(xan_t12_type_refine_in(al_car(Fty), NormAmap, TpSet))) of
                            true -> al_cons(nil, ("Inline refined field in " ++ Ctx ++ " may not refine another refinement alias; name the chained refinement with (type ...)"));
                            false ->
                                xan_let_ok(
                                    (base(xan_resolve_type_expr(al_car(Fty), Tmap, NormAmap, TpSet, TpSet, Ctx)))(),
                                    xan_t12_mk_refined_field(base, al_car(al_cdr(Fty)), al_cdr(al_cdr(Fty)), Tmap, NormAmap, TpSet, Ctx)
                                )
                        end;
                        false -> xan_let_ok(
                            (ef(xan_resolve_type_expr(Fty, Tmap, NormAmap, TpSet, TpSet, Ctx)))(),
                            al_cons(true, xan_t12_wrap_symset_field(ef))
                        )
                    end
                end
            end
    end.

%% A struct or ADT field whose type is a CLOSED singleton symbol union carries its membership exactly like a
%% feature #6 refinement: the constructor proves it and the accessor hands it downstream (SPEC feature #4).
xan_t12_wrap_symset_field(Ef) ->
    Ns = xan_t12_closed_symset_names(Ef),
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ef;
        false -> ['__xan_ref' | [Ef | ['__xan_symv' | [xan_t12_symset_fact('__xan_symv', Ns)]]]]
    end.

%% The (binder preds) refinement a canonical field type carries, or nil for an ordinary field.
xan_t12_fty_ref(Fty) ->
    case ((is_list(Fty) andalso Fty =/= []) andalso
        al_truthy(xan_proper_list_p(Fty)) andalso
        (al_car(Fty) =:= '__xan_ref') andalso
        (xan_proper_list_len(al_cdr(Fty)) >= 3)) of
        true -> al_vec([al_nth(2, Fty), al_cdr(al_cdr(al_cdr(Fty)))]);
        false -> nil
    end.

%% Strip the refinement wrapper from a field type, leaving the plain base every ordinary type query wants.
xan_t12_fty_base(Fty) ->
    case al_null(xan_t12_fty_ref(Fty)) of
        true -> Fty;
        false -> al_car(al_cdr(Fty))
    end.

%% True for the internal refined type-argument kind `(ref base-k binder pred1 ...)` carried inside generic ADT kinds.
xan_t12_ref_k_p(K) ->
    ((is_list(K) andalso K =/= []) andalso
        (al_car(K) =:= ref) andalso
        al_pairp(al_cdr(K)) andalso
        al_pairp(al_cdr(al_cdr(K)))).

%% Base semantic kind underlying a refined type-argument kind `(ref base-k binder pred1 ...)`.
xan_t12_ref_k_base(K) ->
    al_car(al_cdr(K)).

%% Refinement `(vec binder preds)` carried by a refined type-argument kind.
xan_t12_ref_k_ref(K) ->
    al_vec([al_car(al_cdr(al_cdr(K))), al_cdr(al_cdr(al_cdr(K)))]).

%% Build a canonical refined type-argument kind, alpha-normalizing the binder to `__xan_refv` when capture-free so
%% plain aliases over the same refinement share one structural kind.
xan_t12_ref_k_make(BaseK, Binder, Preds) ->
    case ((not (Binder =:= '__xan_refv')) andalso
        al_truthy(xan_t12_pred_mentions_loop(Preds, '__xan_refv'))) of
        true -> [ref | [BaseK | al_cons(Binder, Preds)]];
        false -> [ref | [BaseK | al_cons('__xan_refv', xan_t12_subst_pred_list(Preds, Binder, '__xan_refv', nil))]]
    end.

%% True when a semantic kind is or contains any refined type-argument kind `(ref ...)`.
xan_t12_kind_has_ref_p(K) ->
    case al_truthy(xan_t12_ref_k_p(K)) of
        true -> true;
        false -> case (not (is_list(K) andalso K =/= [])) of
            true -> nil;
            false -> case xan_t12_kind_has_ref_p(al_car(K)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xan_t12_kind_has_ref_p(al_cdr(K))
            end
        end
    end.

%% True when any kind in a list is or contains a refined type-argument kind `(ref ...)`.
xan_t12_kinds_have_ref_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t12_kind_has_ref_p(al_car(Ks))) of
            true -> true;
            false -> xan_t12_kinds_have_ref_p(al_cdr(Ks))
        end
    end.

%% True when any ADT type-argument kind carries a refinement or closed singleton symbol union invariant.
xan_t12_args_have_inv_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (al_truthy(xan_t12_ref_k_p(al_car(Ks))) orelse al_truthy(xan_t12_symset_k_p(al_car(Ks)))) of
            true -> true;
            false -> xan_t12_args_have_inv_p(al_cdr(Ks))
        end
    end.

%% Extract the `(vec binder preds)` invariant a field carries, from its own `(__xan_ref ...)` wrapper or from a bare
%% generic type parameter bound in `tp-bind` to a refined `(ref ...)` or closed `(symset ...)` kind.
xan_t12_field_ref(Fty, TpBind) ->
    Own = xan_t12_fty_ref(Fty),
    case (not (Own =:= nil orelse Own =:= [])) of
        true -> Own;
        false -> case (is_atom(Fty) andalso
            (not (TpBind =:= nil orelse TpBind =:= [])) andalso
            maps:is_key(Fty, TpBind)) of
            true -> K = maps:get(Fty, TpBind, nil),
            case al_truthy(xan_t12_ref_k_p(K)) of
                true -> xan_t12_ref_k_ref(K);
                false -> case al_truthy(xan_t12_symset_k_p(K)) of
                    true -> al_vec(['__xan_symv', [xan_t12_symset_fact('__xan_symv', al_cdr(K))]]);
                    false -> nil
                end
            end;
            false -> nil
        end
    end.

%% Collect per-field refinements for every `(name . type)` spec under `tp-bind` (used by constructor retyping).
xan_t12_field_refs(Fspecs, TpBind, Acc) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_t12_field_refs(
                al_cdr(Fspecs),
                TpBind,
                al_cons(xan_t12_field_ref(al_cdr(al_car(Fspecs)), TpBind), Acc)
            )
    end.

%% Prove the field invariants a constructor's or updater's arguments must satisfy, including invariants coming from
%% refined or closed-symbol-union type arguments bound in `tp-bind`.
xan_t12_prove_field_invs_in(Fspecs, TpBind, Aids, Aks, St, Genv, Ctx) ->
    case ((Fspecs =:= nil orelse Fspecs =:= []) orelse
        (Aids =:= nil orelse Aids =:= []) orelse
        (Aks =:= nil orelse Aks =:= [])) of
        true -> al_cons(true, St);
        false ->
            Ref = xan_t12_field_ref(al_cdr(al_car(Fspecs)), TpBind),
            case (Ref =:= nil orelse Ref =:= []) of
                true -> xan_t12_prove_field_invs_in(al_cdr(Fspecs), TpBind, al_cdr(Aids), al_cdr(Aks), St, Genv, Ctx);
                false ->
                    xan_let_ok(
                        (s1(
                            xan_vc_prove_preds_on_st(
                                al_at(Ref, 1),
                                al_put(#{}, al_at(Ref, 0), al_cons(al_car(Aids), al_car(Aks))),
                                xan_st_ev_off(St),
                                Genv,
                                ("field invariant of " ++ Ctx)
                            )
                        ))(),
                        xan_t12_prove_field_invs_in(
                            al_cdr(Fspecs),
                            TpBind,
                            al_cdr(Aids),
                            al_cdr(Aks),
                            xan_st_ev_restore(s1, St),
                            Genv,
                            Ctx
                        )
                    )
            end
    end.

%% Prove declared field invariants on monomorphic struct/updater arguments (no generic `tp-bind`).
xan_t12_prove_field_invs(Fspecs, Aids, Aks, St, Genv, Ctx) ->
    xan_t12_prove_field_invs_in(Fspecs, nil, Aids, Aks, St, Genv, Ctx).

%% Prove closed-symbol-union membership at a polymorphic call site whose instantiated parameter kind is a `symset`,
%% so an unvalidated value cannot enter a recursive generic callee without establishing membership.
xan_t12_prove_symset_args(Aids, Aks, Pkinds, St, Genv, Fname) ->
    case ((Aids =:= nil orelse Aids =:= []) orelse
        (Aks =:= nil orelse Aks =:= []) orelse
        (Pkinds =:= nil orelse Pkinds =:= [])) of
        true -> al_cons(true, St);
        false ->
            Pk = al_car(Pkinds),
            case (not al_truthy(xan_t12_symset_k_p(Pk))) of
                true -> xan_t12_prove_symset_args(al_cdr(Aids), al_cdr(Aks), al_cdr(Pkinds), St, Genv, Fname);
                false ->
                    F = xan_t12_symset_fact('__xan_symv', al_cdr(Pk)),
                    xan_let_ok(
                        (s1(
                            xan_vc_prove_preds_on_st(
                                [F],
                                al_put(#{}, '__xan_symv', al_cons(al_car(Aids), al_car(Aks))),
                                xan_st_ev_off(St),
                                Genv,
                                ("requires of " ++ al_str(Fname))
                            )
                        ))(),
                        xan_t12_prove_symset_args(
                            al_cdr(Aids),
                            al_cdr(Aks),
                            al_cdr(Pkinds),
                            xan_st_ev_restore(s1, St),
                            Genv,
                            Fname
                        )
                    )
            end
    end.

%% Assume a refined field's invariant on an accessor result, so downstream code may USE it. This is sound only
%% because every constructor of the type proved the same predicate for that field.
xan_t12_accessor_sts(Fty, Gid, Rk, St, Genv) ->
    Ref = xan_t12_fty_ref(Fty),
    case (Ref =:= nil orelse Ref =:= []) of
        true -> [true | [St]];
        false ->
            xan_let_ok(
                (sts(
                    xan_vc_assume_preds(
                        al_at(Ref, 1),
                        al_put(#{}, al_at(Ref, 0), al_cons(Gid, xan_strip_utd(Rk))),
                        [xan_st_ev_off(St)],
                        Genv
                    )
                ))(),
                al_cons(true, xan_st_ev_restore_list(sts, St, nil))
            )
    end.

%% Assume one field refinement `(vec binder preds)` on term `fid` across every state in `sts`, enforcing the branch cap.
xan_t12_assume_ref_on_sts(Ref, Fid, Fk, Sts, Genv, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            S = al_car(Sts),
            xan_let_ok(
                (ns(
                    xan_vc_assume_preds(
                        al_at(Ref, 1),
                        al_put(#{}, al_at(Ref, 0), al_cons(Fid, xan_strip_utd(Fk))),
                        [xan_st_ev_off(S)],
                        Genv
                    )
                ))(),
                begin
                    Nacc = xan_rev_append(xan_st_ev_restore_list(ns, S, nil), Acc),
                    case (xan_proper_list_len(Nacc) > 128) of
                        true -> al_cons(nil, "Verification failed: branch explosion limit (128) exceeded");
                        false -> xan_t12_assume_ref_on_sts(Ref, Fid, Fk, al_cdr(Sts), Genv, Nacc)
                    end
                end
            )
    end.

%% Assume every non-wildcard matched ADT variant field's declared invariant (and closed symbol-union membership) on the
%% unpacked field term IDs `fids`, mirroring `xan-t12-accessor-sts` for `match` binders on validated ADT values.
xan_t12_match_field_invs(Pats, Fspecs, TpBind, Fids, Fks, Sts, Genv) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> [true];
        false -> case ((Pats =:= nil orelse Pats =:= []) orelse
            (Fspecs =:= nil orelse Fspecs =:= []) orelse
            (Fids =:= nil orelse Fids =:= []) orelse
            (Fks =:= nil orelse Fks =:= [])) of
            true -> al_cons(true, Sts);
            false -> case (al_car(Pats) =:= '_') of
                true -> xan_t12_match_field_invs(al_cdr(Pats), al_cdr(Fspecs), TpBind, al_cdr(Fids), al_cdr(Fks), Sts, Genv);
                false -> Ref = xan_t12_field_ref(al_cdr(al_car(Fspecs)), TpBind),
                case (Ref =:= nil orelse Ref =:= []) of
                    true -> xan_t12_match_field_invs(al_cdr(Pats), al_cdr(Fspecs), TpBind, al_cdr(Fids), al_cdr(Fks), Sts, Genv);
                    false ->
                        xan_let_ok(
                            (sts1(xan_t12_assume_ref_on_sts(Ref, al_car(Fids), al_car(Fks), Sts, Genv, nil)))(),
                            xan_t12_match_field_invs(
                                al_cdr(Pats),
                                al_cdr(Fspecs),
                                TpBind,
                                al_cdr(Fids),
                                al_cdr(Fks),
                                sts1,
                                Genv
                            )
                        )
                end
            end
        end
    end.

%% Record an `utd-arg` path fact for every unvalidated constructor argument so nested `match` patterns on a freshly
%% constructed wrapper never launder an unvalidated inner ADT value into a trusted field invariant.
xan_t12_add_utd_facts(St, Aids, Aks) ->
    case ((Aids =:= nil orelse Aids =:= []) orelse (Aks =:= nil orelse Aks =:= [])) of
        true -> St;
        false -> case al_truthy(xan_utd_p(al_car(Aks))) of
            true -> xan_t12_add_utd_facts(xan_st_add_ev_fact(St, 'utd-arg', [al_car(Aids)]), al_cdr(Aids), al_cdr(Aks));
            false -> xan_t12_add_utd_facts(St, al_cdr(Aids), al_cdr(Aks))
        end
    end.

%% Scan an event log for an `utd-arg` fact tagging term ID `tid`.
xan_t12_ev_utd_arg_loop(Tid, Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> nil;
        false -> case ((al_at(al_car(Evs), 0) =:= 'utd-arg') andalso (al_car(al_at(al_car(Evs), 1)) =:= Tid)) of
            true -> true;
            false -> xan_t12_ev_utd_arg_loop(Tid, al_cdr(Evs))
        end
    end.

%% True when term `tid` was passed as an unvalidated constructor argument on this path.
xan_t12_ev_utd_arg_p(Tid, St) ->
    xan_t12_ev_utd_arg_loop(Tid, xan_st_evs(St)).

%% True when any field spec of a struct or ADT variant carries a refinement invariant.
xan_t12_fspecs_refined_p(Fspecs) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> nil;
        false -> case (not al_null(xan_t12_fty_ref(al_cdr(al_car(Fspecs))))) of
            true -> true;
            false -> xan_t12_fspecs_refined_p(al_cdr(Fspecs))
        end
    end.

%% True when any variant of an ADT carries a refined field.
xan_t12_variants_refined_p(Vs) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t12_fspecs_refined_p(al_cdr(al_car(Vs)))) of
            true -> true;
            false -> xan_t12_variants_refined_p(al_cdr(Vs))
        end
    end.

%% True when a semantic kind names a declared struct or ADT that carries at least one field invariant, which is
%% exactly when a raw positional write could forge a value no constructor would have been allowed to build.
xan_t12_kind_has_inv_p(K, Smap, Dmap) ->
    Kk = xan_strip_utd(K),
    case (not (is_list(Kk) andalso Kk =/= [])) of
        true -> nil;
        false -> case ((al_car(Kk) =:= struct) andalso
            (not (Smap =:= nil orelse Smap =:= [])) andalso
            maps:is_key(al_car(al_cdr(Kk)), Smap)) of
            true -> xan_t12_fspecs_refined_p(al_at(maps:get(al_car(al_cdr(Kk)), Smap, nil), 1));
            false -> case ((al_car(Kk) =:= data) andalso
                (not (Dmap =:= nil orelse Dmap =:= [])) andalso
                maps:is_key(al_car(al_cdr(Kk)), Dmap)) of
                true -> case xan_t12_variants_refined_p(al_at(maps:get(al_car(al_cdr(Kk)), Dmap, nil), 1)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xan_t12_args_have_inv_p(al_cdr(al_cdr(Kk)))
                end;
                false -> nil
            end
        end
    end.

%% True when any argument type expression in `args` is a refined wrapper or closed singleton symbol union.
xan_t12_ty_args_have_inv_p(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false -> case ((not al_null(xan_t12_fty_ref(al_car(Args)))) orelse
            al_truthy(xan_t12_closed_symset_type_p(al_car(Args)))) of
            true -> true;
            false -> xan_t12_ty_args_have_inv_p(al_cdr(Args))
        end
    end.

%% Record every generic ADT name in `ty` that is instantiated with a refined or closed-symbol-union type argument.
xan_t12_ty_collect_inv_adts(Ty, Dmap, Acc) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xan_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (not (Dmap =:= nil orelse Dmap =:= [])) andalso
        maps:is_key(al_car(Ty), Dmap) andalso
        al_truthy(xan_t12_ty_args_have_inv_p(al_cdr(Ty)))) of
        true -> al_put(Acc, al_car(Ty), true);
        false -> Acc
    end.

%% Scan a list of signature types for generic ADTs instantiated with refined or closed-symbol-union type arguments.
xan_t12_tys_collect_inv_adts(Tys, Dmap, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> Acc;
        false -> xan_t12_tys_collect_inv_adts(al_cdr(Tys), Dmap, xan_t12_ty_collect_inv_adts(al_car(Tys), Dmap, Acc))
    end.

%% Scan a list of `(name . type)` field specs for generic ADTs instantiated with refined or closed-symbol-union args.
xan_t12_fspecs_collect_inv_adts(Fspecs, Dmap, Acc) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> Acc;
        false ->
            xan_t12_fspecs_collect_inv_adts(
                al_cdr(Fspecs),
                Dmap,
                xan_t12_ty_collect_inv_adts(xan_t12_fty_base(al_cdr(al_car(Fspecs))), Dmap, Acc)
            )
    end.

%% Scan all struct declarations in `smap` for fields instantiating a generic ADT with invariants.
xan_t12_smap_collect_inv_adts(Snames, Smap, Dmap, Acc) ->
    case (Snames =:= nil orelse Snames =:= []) of
        true -> Acc;
        false ->
            Srec = maps:get(al_car(Snames), Smap, nil),
            xan_t12_smap_collect_inv_adts(
                al_cdr(Snames),
                Smap,
                Dmap,
                case (Srec =:= nil orelse Srec =:= []) of
                    true -> Acc;
                    false -> xan_t12_fspecs_collect_inv_adts(al_at(Srec, 1), Dmap, Acc)
                end
            )
    end.

%% Scan all variant field lists of one ADT for fields instantiating a generic ADT with invariants.
xan_t12_vars_collect_inv_adts(Vs, Dmap, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            xan_t12_vars_collect_inv_adts(
                al_cdr(Vs),
                Dmap,
                xan_t12_fspecs_collect_inv_adts(al_cdr(al_car(Vs)), Dmap, Acc)
            )
    end.

%% Scan all `data` declarations in `dmap` for variant fields instantiating a generic ADT with invariants.
xan_t12_dmap_collect_inv_adts(Dnames, Dmap, Acc) ->
    case (Dnames =:= nil orelse Dnames =:= []) of
        true -> Acc;
        false ->
            Drec = maps:get(al_car(Dnames), Dmap, nil),
            xan_t12_dmap_collect_inv_adts(
                al_cdr(Dnames),
                Dmap,
                case (Drec =:= nil orelse Drec =:= []) of
                    true -> Acc;
                    false -> xan_t12_vars_collect_inv_adts(al_at(Drec, 1), Dmap, Acc)
                end
            )
    end.

%% Collect every generic ADT name whose signature or struct/ADT field uses a refined or closed-symbol-union type
%% argument anywhere in the program, so effectful bodies cannot construct unchecked instances of those generic ADTs.
xan_t12_collect_inv_adts(Defuns, Smap, Dmap, Acc) ->
    A0 = case (Smap =:= nil orelse Smap =:= []) of
        true -> Acc;
        false -> xan_t12_smap_collect_inv_adts(maps:keys(Smap), Smap, Dmap, Acc)
    end,
    A1 = case (Dmap =:= nil orelse Dmap =:= []) of
        true -> A0;
        false -> xan_t12_dmap_collect_inv_adts(maps:keys(Dmap), Dmap, A0)
    end,
    xan_t12_defuns_collect_inv_adts(Defuns, Dmap, A1).

%% Collect generic ADTs instantiated with invariants across every defun's parameter and return types.
xan_t12_defuns_collect_inv_adts(Defuns, Dmap, Acc) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defuns),
            _Th1 = Acc,
            _Th2 = xan_t12_tys_collect_inv_adts(al_at(D, 2), Dmap, _Th1),
            _Th3 = xan_t12_ty_collect_inv_adts(al_at(D, 3), Dmap, _Th2),
            xan_t12_defuns_collect_inv_adts(al_cdr(Defuns), Dmap, _Th3)
    end.

%% Does a call head construct or functionally update a value whose type carries a declared or instantiated invariant?
xan_t12_inv_ctor_p(Hd, Sopmap, Vmap, InvAdts) ->
    case ((not (Sopmap =:= nil orelse Sopmap =:= [])) andalso maps:is_key(Hd, Sopmap)) of
        true -> D = maps:get(Hd, Sopmap, nil),
        case ((al_at(D, 0) =:= make) orelse (al_at(D, 0) =:= with)) of
            true ->
                case xan_t12_fspecs_refined_p(al_at(al_at(D, 2), 1)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        ((not (InvAdts =:= nil orelse InvAdts =:= [])) andalso maps:is_key(al_at(D, 1), InvAdts))
                end;
            false -> nil
        end;
        false -> case ((not (Vmap =:= nil orelse Vmap =:= [])) andalso maps:is_key(Hd, Vmap)) of
            true -> Vrec = maps:get(Hd, Vmap, nil),
            case xan_t12_fspecs_refined_p(al_at(Vrec, 2)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((not (InvAdts =:= nil orelse InvAdts =:= [])) andalso maps:is_key(al_at(Vrec, 0), InvAdts))
            end;
            false -> nil
        end
    end.

%% True when any parameter kind in `ks` carries an invariant: a closed symbol union, a refined kind, or a struct or
%% ADT kind that carries one through its declaration or type arguments (`inv-set` from `xan-t14-inv-types`).
xan_t12_params_have_inv_p(Ks, InvSet) ->
    xan_t14_kind_inv_in_p(Ks, InvSet).

%% Collect every typed pure function in `tsigs` whose entry assumes a precondition or invariant-bearing generic ADT
%% parameter, since a non-pure or effect-polymorphic body raises no proof obligations to discharge it.
xan_t12_collect_inv_fns_loop(Names, Tsigs, InvSet, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Names),
            Sig = maps:get(Nm, Tsigs, nil),
            HasInv = case (not (Sig =:= nil orelse Sig =:= [])) of
                true ->
                    case (not al_null(al_at(Sig, 3))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xan_t12_params_have_inv_p(al_at(Sig, 1), InvSet)
                    end;
                false -> nil
            end,
            xan_t12_collect_inv_fns_loop(
                al_cdr(Names),
                Tsigs,
                InvSet,
                case al_truthy(HasInv) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% Map every pure function requiring caller-discharged preconditions or invariant-carrying args to `t`; when any
%% declared type carries an invariant, the raw positional writes `vec-set` and `put` join the set, since an
%% effectful body could forge a payload with them.
xan_t12_collect_inv_fns(Tsigs, InvSet) ->
    Fns = case (Tsigs =:= nil orelse Tsigs =:= []) of
        true -> #{};
        false -> xan_t12_collect_inv_fns_loop(maps:keys(Tsigs), Tsigs, InvSet, #{})
    end,
    case (al_len(InvSet) =:= 0) of
        true -> Fns;
        false -> al_put(al_put(Fns, 'vec-set', true), put, true)
    end.

%% Extract parameter variable names from a lambda parameter list (bare, typed, refined, or `&rest`).
xan_t12_eff_lam_pnames(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Ps)) andalso al_truthy(xan_rest_kw_p(al_car(Ps)))) of
            true -> xan_t12_eff_lam_pnames(al_cdr(Ps), Acc);
            false -> case al_truthy(xan_name_sym_p(al_car(Ps))) of
                true -> xan_t12_eff_lam_pnames(al_cdr(Ps), al_put(Acc, al_car(Ps), true));
                false -> case (al_pairp(al_car(Ps)) andalso al_truthy(xan_name_sym_p(al_car(al_car(Ps))))) of
                    true -> xan_t12_eff_lam_pnames(al_cdr(Ps), al_put(Acc, al_car(al_car(Ps)), true));
                    false -> xan_t12_eff_lam_pnames(al_cdr(Ps), Acc)
                end
            end
        end
    end.

%% Skip optional `-> RetType` and `(!eff)` annotations at the head of a lambda body list.
xan_t12_eff_lam_body(Rest) ->
    R1 = case ((is_list(Rest) andalso Rest =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Rest))) andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    R2 = case ((is_list(R1) andalso R1 =/= []) andalso
        al_truthy(xan_cap_form_p(al_car(R1))) andalso
        al_pairp(al_cdr(R1))) of
        true -> al_cdr(R1);
        false -> R1
    end,
    R2.

%% Walk a list of expressions inside a non-pure body under lexical binder set `bnd`.
xan_t12_walk_eff_list(Xs, Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> [true];
        false ->
            xan_let_ok(
                (a__r(xan_t12_walk_eff_expr(al_car(Xs), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname)))(),
                xan_t12_walk_eff_list(al_cdr(Xs), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname)
            )
    end.

%% Walk `let`/`let*`/`par-let` binding RHSes (skipping type annotations) and return the extended binder map.
xan_t12_walk_eff_binds(Bs, Bnd, CurBnd, SeqP, Sopmap, Vmap, InvAdts, InvFns, Fname) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> al_cons(true, CurBnd);
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso
                al_truthy(xan_proper_list_p(B)) andalso
                (xan_proper_list_len(B) >= 2))) of
                true -> xan_t12_walk_eff_binds(al_cdr(Bs), Bnd, CurBnd, SeqP, Sopmap, Vmap, InvAdts, InvFns, Fname);
                false ->
                    Lp = case (xan_proper_list_len(B) =:= 2) of
                        true -> xan_let_lhs_parts(al_car(B));
                        false -> nil
                    end,
                    Vnm = case (not (Lp =:= nil orelse Lp =:= [])) of
                        true -> al_car(Lp);
                        false -> case al_truthy(xan_name_sym_p(al_car(B))) of
                            true -> al_car(B);
                            false -> nil
                        end
                    end,
                    Rhs = xan_t12_last_of(B),
                    EvalBnd = case al_truthy(SeqP) of
                        true -> CurBnd;
                        false -> Bnd
                    end,
                    xan_let_ok(
                        (a__r(xan_t12_walk_eff_expr(Rhs, EvalBnd, Sopmap, Vmap, InvAdts, InvFns, Fname)))(),
                        xan_t12_walk_eff_binds(
                            al_cdr(Bs),
                            Bnd,
                            case (Vnm =:= nil orelse Vnm =:= []) of
                                true -> CurBnd;
                                false -> al_put(CurBnd, Vnm, true)
                            end,
                            SeqP,
                            Sopmap,
                            Vmap,
                            InvAdts,
                            InvFns,
                            Fname
                        )
                    )
            end
    end.

%% Walk `match` clauses in a non-pure body, skipping constructor heads in patterns while checking guards and bodies.
xan_t12_walk_eff_match(Cls, Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> [true];
        false ->
            Sr = xan_split_match_clause(al_car(Cls)),
            case al_null(al_at(Sr, 0)) of
                true -> xan_t12_walk_eff_match(al_cdr(Cls), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname);
                false ->
                    Pvars = xan_pat_var_list(al_at(Sr, 1), Vmap, nil),
                    Bnd1 = xan_mod_bind_syms(Pvars, Bnd),
                    xan_let_ok(
                        (a__g(
                            case al_truthy(al_at(Sr, 2)) of
                                true -> xan_t12_walk_eff_expr(al_at(Sr, 3), Bnd1, Sopmap, Vmap, InvAdts, InvFns, Fname);
                                false -> [true]
                            end
                        ))(a__b(xan_t12_walk_eff_list(al_at(Sr, 4), Bnd1, Sopmap, Vmap, InvAdts, InvFns, Fname))),
                        xan_t12_walk_eff_match(al_cdr(Cls), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname)
                    )
            end
    end.

%% Walk `case` clauses in a non-pure body, skipping literal datum key lists and checking clause bodies.
xan_t12_walk_eff_case(Cls, Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> [true];
        false ->
            Cl = al_car(Cls),
            xan_let_ok(
                (a__b(
                    case (is_list(Cl) andalso Cl =/= []) of
                        true -> xan_t12_walk_eff_list(al_cdr(Cl), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname);
                        false -> [true]
                    end
                ))(),
                xan_t12_walk_eff_case(al_cdr(Cls), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname)
            )
    end.

%% Walk one expression in a non-pure or effect-polymorphic body, rejecting any unshadowed reference (direct call,
%% `funcall`, `apply`, `#'`, `pmap-vec`, or value use) to an invariant constructor/maker/updater or to a pure
%% function whose preconditions or refined generic-ADT parameters cannot be discharged in a non-pure body.
xan_t12_walk_eff_expr(E, Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname) ->
    case is_atom(E) of
        true -> case ((not (Bnd =:= nil orelse Bnd =:= [])) andalso maps:is_key(E, Bnd)) of
            true -> [true];
            false -> case al_truthy(xan_t12_inv_ctor_p(E, Sopmap, Vmap, InvAdts)) of
                true -> al_cons(nil, ("Effectful function '" ++ al_str(Fname) ++ "' builds or references '" ++ al_str(E) ++ "', whose type declares a field invariant: an effectful body raises no proof" ++ " obligations, so nothing could establish it (construct the value in a pure function)"));
                false -> case (((E =:= 'vec-set') orelse (E =:= put)) andalso
                    (not (InvFns =:= nil orelse InvFns =:= [])) andalso
                    maps:is_key(E, InvFns)) of
                    true -> al_cons(nil, ("Effectful function '" ++ al_str(Fname) ++ "' uses '" ++ al_str(E) ++ "' in a program whose declared types" ++ " carry field invariants: a raw positional write could forge such a payload (fail closed)"));
                    false -> case ((not (InvFns =:= nil orelse InvFns =:= [])) andalso maps:is_key(E, InvFns)) of
                        true -> al_cons(nil, ("Effectful function '" ++ al_str(Fname) ++ "' calls or references '" ++ al_str(E) ++ "', whose precondition or refined parameter invariant cannot be discharged in a" ++ " non-pure body (call it from a pure function)"));
                        false -> [true]
                    end
                end
            end
        end;
        false -> case ((not (is_list(E) andalso E =/= [])) orelse (not al_truthy(xan_proper_list_p(E)))) of
            true -> [true];
            false -> case (al_car(E) =:= quote) of
                true -> [true];
                false -> case (is_atom(al_car(E)) andalso
                    ((al_car(E) =:= 'let') orelse (al_car(E) =:= 'let*') orelse (al_car(E) =:= 'par-let')) andalso
                    (xan_proper_list_len(E) >= 2) andalso
                    al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                    true -> xan_let_ok(
                        (bnd1(
                            xan_t12_walk_eff_binds(
                                al_car(al_cdr(E)),
                                Bnd,
                                Bnd,
                                (al_car(E) =:= 'let*'),
                                Sopmap,
                                Vmap,
                                InvAdts,
                                InvFns,
                                Fname
                            )
                        ))(),
                        xan_t12_walk_eff_list(al_cdr(al_cdr(E)), bnd1, Sopmap, Vmap, InvAdts, InvFns, Fname)
                    );
                    false -> case (is_atom(al_car(E)) andalso
                        ((al_car(E) =:= bind) orelse (al_car(E) =:= 'mv-let')) andalso
                        (xan_proper_list_len(E) >= 4) andalso
                        al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                        true -> xan_let_ok(
                            (a__p_2(xan_t12_walk_eff_expr(al_nth(2, E), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname)))(),
                            xan_t12_walk_eff_list(
                                al_cdr(al_cdr(al_cdr(E))),
                                xan_t12_eff_lam_pnames(al_car(al_cdr(E)), Bnd),
                                Sopmap,
                                Vmap,
                                InvAdts,
                                InvFns,
                                Fname
                            )
                        );
                        false -> case (is_atom(al_car(E)) andalso
                            (al_car(E) =:= lambda) andalso
                            (xan_proper_list_len(E) >= 3) andalso
                            al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                            true -> xan_t12_walk_eff_list(
                                xan_t12_eff_lam_body(al_cdr(al_cdr(E))),
                                xan_t12_eff_lam_pnames(al_car(al_cdr(E)), Bnd),
                                Sopmap,
                                Vmap,
                                InvAdts,
                                InvFns,
                                Fname
                            );
                            false -> case (is_atom(al_car(E)) andalso (al_car(E) =:= match) andalso (xan_proper_list_len(E) >= 2)) of
                                true -> xan_let_ok(
                                    (a__s(xan_t12_walk_eff_expr(al_car(al_cdr(E)), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname)))(),
                                    xan_t12_walk_eff_match(al_cdr(al_cdr(E)), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname)
                                );
                                false -> case (is_atom(al_car(E)) andalso (al_car(E) =:= 'case') andalso (xan_proper_list_len(E) >= 2)) of
                                    true -> xan_let_ok(
                                        (a__s(xan_t12_walk_eff_expr(al_car(al_cdr(E)), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname)))(),
                                        xan_t12_walk_eff_case(al_cdr(al_cdr(E)), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname)
                                    );
                                    false -> case (is_atom(al_car(E)) andalso (al_car(E) =:= the) andalso (xan_proper_list_len(E) =:= 3)) of
                                        true -> xan_t12_walk_eff_expr(al_nth(2, E), Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname);
                                        false -> xan_t12_walk_eff_list(E, Bnd, Sopmap, Vmap, InvAdts, InvFns, Fname)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Walk all non-pure defuns rejecting unchecked invariant constructions and calls into invariant-assuming pure defs.
xan_t12_check_eff_ctors_loop(Defuns, Sopmap, Vmap, InvAdts, InvFns) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> [true];
        false ->
            D = al_car(Defuns),
            case (al_at(D, 4) =:= pure) of
                true -> xan_t12_check_eff_ctors_loop(al_cdr(Defuns), Sopmap, Vmap, InvAdts, InvFns);
                false ->
                    xan_let_ok(
                        (a__r(
                            xan_t12_walk_eff_list(
                                al_at(D, 9),
                                xan_mod_bind_syms(al_at(D, 1), #{}),
                                Sopmap,
                                Vmap,
                                InvAdts,
                                InvFns,
                                al_at(D, 0)
                            )
                        ))(),
                        xan_t12_check_eff_ctors_loop(al_cdr(Defuns), Sopmap, Vmap, InvAdts, InvFns)
                    )
            end
    end.

%% Program-wide guard: a declared or instantiated invariant may only be established or consumed where the kernel checks it.
xan_t12_check_eff_ctors_in(Defuns, Sopmap, Vmap, Smap, Dmap, Tsigs) ->
    InvSet = xan_t14_inv_types(Smap, Dmap),
    xan_t12_check_eff_ctors_loop(
        Defuns,
        Sopmap,
        Vmap,
        xan_t12_collect_inv_adts(Defuns, Smap, Dmap, InvSet),
        xan_t12_collect_inv_fns(Tsigs, InvSet)
    ).

%% Wrapper preserving the 3-argument signature for callers without `smap`, `dmap`, or `tsigs`.
xan_t12_check_eff_ctors(Defuns, Sopmap, Vmap) ->
    xan_t12_check_eff_ctors_loop(Defuns, Sopmap, Vmap, #{}, #{}).

%% Does a raw alias target mention any refinement alias name anywhere inside it?
xan_t12_raw_ref_loop(Stk, Rawmap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_atom(E) andalso (not (Rawmap =:= nil orelse Rawmap =:= [])) andalso maps:is_key(E, Rawmap)) of
                true -> true;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xan_t12_raw_ref_loop([al_car(E) | al_cons(al_cdr(E), Rem)], Rawmap);
                    false -> xan_t12_raw_ref_loop(Rem, Rawmap)
                end
            end
    end.

%% An alias target that MENTIONS a refinement without being one would expand to the bare base and erase the
%% predicate at every use of the alias, so it fails closed here beside the existing alias cycle and size checks.
%% A bare alias to a refined alias is not caught: the inheritance pass already gave it its own refinement.
xan_t12_check_alias_refines(Anames, Amap, Rawmap) ->
    case (Anames =:= nil orelse Anames =:= []) of
        true -> [true];
        false ->
            An = al_car(Anames),
            Arec = maps:get(An, Amap, nil),
            Tgt = case (Arec =:= nil orelse Arec =:= []) of
                true -> nil;
                false -> al_at(Arec, 1)
            end,
            case (maps:is_key(An, Rawmap) orelse
                (Arec =:= nil orelse Arec =:= []) orelse
                (not al_truthy(xan_t12_raw_ref_loop([Tgt], Rawmap)))) of
                true -> xan_t12_check_alias_refines(al_cdr(Anames), Amap, Rawmap);
                false -> al_cons(nil, ("Type alias '" ++ al_str(An) ++ "' mentions a refinement type alias where its predicate would be erased: " ++ al_str(Tgt)))
            end
    end.

%% Reject a refinement binder that shadows a declared nominal struct/ADT name or a builtin operation: the
%% predicate would then read as if it constrained that declaration rather than the refined value. Type aliases
%% (`amap`) are scoped per declaration and do not block binders in other aliases.
xan_t12_bad_binder_p(B, Tmap, Amap, Own) ->
    case (not (B =:= Own)) of
        true ->
            case ((not (Tmap =:= nil orelse Tmap =:= [])) andalso
                maps:is_key(B, Tmap) andalso
                ((Amap =:= nil orelse Amap =:= []) orelse (not maps:is_key(B, Amap)))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xan_reserved_op_p(B)
            end;
        false -> nil
    end.

%% True when a field type expression stores an invariant: a refinement or closed symbol union at any depth, or a
%% mention of a struct or ADT name already known to carry one.
xan_t14_ty_inv_p(Stk, InvSet) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Ty = al_car(Stk),
            case (not al_null(xan_t12_fty_ref(Ty))) of
                true -> true;
                false -> case al_truthy(xan_t12_closed_symset_type_p(Ty)) of
                    true -> true;
                    false -> case is_atom(Ty) of
                        true -> case ((not (Ty =:= nil orelse Ty =:= [])) andalso maps:is_key(Ty, InvSet)) of
                            true -> true;
                            false -> xan_t14_ty_inv_p(al_cdr(Stk), InvSet)
                        end;
                        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                            al_truthy(xan_proper_list_p(Ty)) andalso
                            (not (al_car(Ty) =:= quote))) of
                            true -> xan_t14_ty_inv_p(xan_rev_append(Ty, al_cdr(Stk)), InvSet);
                            false -> xan_t14_ty_inv_p(al_cdr(Stk), InvSet)
                        end
                    end
                end
            end
    end.

%% Field type expressions of every variant of one ADT record.
xan_t14_variant_ftys(Vs, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false -> xan_t14_variant_ftys(al_cdr(Vs), xan_t14_fspec_ftys(al_cdr(al_car(Vs)), Acc))
    end.

%% Field type expressions of a `(name . type)` field-spec list.
xan_t14_fspec_ftys(Fs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Acc;
        false -> xan_t14_fspec_ftys(al_cdr(Fs), al_cons(al_cdr(al_car(Fs)), Acc))
    end.

%% One fixpoint round: adds every struct or ADT name whose fields carry an invariant; returns (changed . set).
xan_t14_inv_round(Names, Smap, Dmap, Set, Changed) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Changed, Set);
        false ->
            Nm = al_car(Names),
            Ftys = case ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Nm, Smap)) of
                true -> xan_t14_fspec_ftys(al_at(maps:get(Nm, Smap, nil), 1), nil);
                false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Nm, Dmap)) of
                    true -> xan_t14_variant_ftys(al_at(maps:get(Nm, Dmap, nil), 1), nil);
                    false -> nil
                end
            end,
            case (maps:is_key(Nm, Set) orelse (not al_truthy(xan_t14_ty_inv_p(Ftys, Set)))) of
                true -> xan_t14_inv_round(al_cdr(Names), Smap, Dmap, Set, Changed);
                false -> xan_t14_inv_round(al_cdr(Names), Smap, Dmap, al_put(Set, Nm, true), true)
            end
    end.

%% Iterates the round until no name is added; bounded by the number of declarations.
xan_t14_inv_fix(Names, Smap, Dmap, Set, Fuel) ->
    R = xan_t14_inv_round(Names, Smap, Dmap, Set, nil),
    case (al_null(al_car(R)) orelse (Fuel =< 0)) of
        true -> al_cdr(R);
        false -> xan_t14_inv_fix(Names, Smap, Dmap, al_cdr(R), al_wrap((Fuel - 1)))
    end.

%% Every declared struct or ADT whose values carry a field invariant directly or through a nested field, so an
%% unchecked value of that type could break an invariant some `match` binder or accessor assumes.
xan_t14_inv_types(Smap, Dmap) ->
    Names = xan_rev_append(
        case (Smap =:= nil orelse Smap =:= []) of
            true -> nil;
            false -> maps:keys(Smap)
        end,
        case (Dmap =:= nil orelse Dmap =:= []) of
            true -> nil;
            false -> maps:keys(Dmap)
        end
    ),
    xan_t14_inv_fix(Names, Smap, Dmap, #{}, al_wrap((1 + xan_proper_list_len(Names)))).

%% True when a semantic kind carries an invariant anywhere: a refined or closed-union kind, or a struct or ADT kind
%% whose declaration (or any type argument) carries one.
xan_t14_kind_inv_in_p(Stk, InvSet) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            K = xan_strip_utd(al_car(Stk)),
            case (al_truthy(xan_t12_ref_k_p(K)) orelse
                al_truthy(xan_t12_symset_k_p(K)) orelse
                al_truthy(xan_t18_ref_container_kind_p(K))) of
                true -> true;
                false -> case (not ((is_list(K) andalso K =/= []) andalso al_truthy(xan_proper_list_p(K)))) of
                    true -> xan_t14_kind_inv_in_p(al_cdr(Stk), InvSet);
                    false -> case (((al_car(K) =:= struct) orelse (al_car(K) =:= data)) andalso
                        al_pairp(al_cdr(K)) andalso
                        maps:is_key(al_car(al_cdr(K)), InvSet)) of
                        true -> true;
                        false -> xan_t14_kind_inv_in_p(xan_rev_append(al_cdr(K), al_cdr(Stk)), InvSet)
                    end
                end
            end
    end.

%% True when a parameter or field slot stores a struct or ADT whose invariant the receiver assumes; a bare refined or
%% closed-union slot is excluded, since its `requires` is proved at every call site, and container elements stay
%% unvalidated in the receiver anyway.
xan_t14_slot_inv_p(K, InvSet) ->
    Kk = xan_strip_utd(K),
    case (not (is_list(Kk) andalso Kk =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_t18_ref_container_kind_p(Kk)) of
            true -> true;
            false -> case (((al_car(Kk) =:= struct) orelse (al_car(Kk) =:= data)) andalso al_pairp(al_cdr(Kk))) of
                true -> case maps:is_key(al_car(al_cdr(Kk)), InvSet) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xan_t14_kind_inv_in_p(al_cdr(al_cdr(Kk)), InvSet)
                end;
                false -> case (al_car(Kk) =:= opt) of
                    true -> xan_t14_slot_inv_p(al_cdr(Kk), InvSet);
                    false -> case ((al_car(Kk) =:= union) orelse (al_car(Kk) =:= tuple)) of
                        true -> xan_t14_slots_inv_p(al_cdr(Kk), InvSet);
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when any kind in a member list is an invariant-carrying slot.
xan_t14_slots_inv_p(Ks, InvSet) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_t14_slot_inv_p(al_car(Ks), InvSet)) of
            true -> true;
            false -> xan_t14_slots_inv_p(al_cdr(Ks), InvSet)
        end
    end.

%% True when term `tid` is a `match` binder whose field invariant was assumed from a validated scrutinee.
xan_t14_ev_inv_ok_p(Tid, Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> nil;
        false -> case ((al_at(al_car(Evs), 0) =:= 'inv-ok') andalso (al_car(al_at(al_car(Evs), 1)) =:= Tid)) of
            true -> true;
            false -> xan_t14_ev_inv_ok_p(Tid, al_cdr(Evs))
        end
    end.

%% Rejects an unvalidated argument for a slot that stores an invariant-carrying struct or ADT, unless the argument is
%% a `match` binder of a validated scrutinee: the receiver would otherwise assume the invariant of a value nothing
%% checked, laundering a forged payload into a trusted one.
xan_t14_utd_inv_args(Aks, Aids, St, Pkinds, Smap, Dmap, What) ->
    case (not al_truthy(xan_any_utd_p(Aks))) of
        true -> [true];
        false -> xan_t14_utd_inv_loop(Aks, Aids, xan_st_evs(St), Pkinds, xan_t14_inv_types(Smap, Dmap), What)
    end.

%% Walks argument kinds against slot kinds for `xan-t14-utd-inv-args`.
xan_t14_utd_inv_loop(Aks, Aids, Evs, Pkinds, InvSet, What) ->
    case ((Aks =:= nil orelse Aks =:= []) orelse
        (Pkinds =:= nil orelse Pkinds =:= []) orelse
        (Aids =:= nil orelse Aids =:= [])) of
        true -> [true];
        false -> case (al_truthy(xan_utd_p(al_car(Aks))) andalso
            al_truthy(xan_t14_slot_inv_p(al_car(Pkinds), InvSet)) andalso
            (not al_truthy(xan_t14_ev_inv_ok_p(al_car(Aids), Evs)))) of
            true -> al_cons(nil, ("Verification error: unvalidated argument passed to " ++ What ++ " where the slot type carries a field invariant nothing checked (fail closed)"));
            false -> xan_t14_utd_inv_loop(al_cdr(Aks), al_cdr(Aids), Evs, al_cdr(Pkinds), InvSet, What)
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

