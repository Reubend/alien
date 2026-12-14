% [Alien pure view (erlang) | 234 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_trmp_budget/0, xa_trmp_trec_tps/1, xa_trmp_trec_n/1, xa_trmp_trec_smaps/1, xa_trmp_ident_smaps/2, xa_trmp_trec_assocs/1, xa_trmp_trec/2, xa_trmp_mp_trec_p/1, xa_trmp_kw_p/1, xa_trmp_type_kw_p/1, xa_trmp_assoc_entry_p/1, xa_trmp_index_of/3, xa_trmp_pick/3, xa_trmp_zip_avl/3, xa_trmp_join/3, xa_trmp_tuple_show/1, xa_trmp_tuple_ident/1, xa_trmp_keys/2, xa_trmp_tuple_comp/2, xa_trmp_chk_tparams/4, xa_trmp_trait_form_p/1, xa_trmp_has_assoc_p/1, xa_trmp_nonident_super_p/2, xa_trmp_nonident_loop/2, xa_trmp_super_entry/5, xa_trmp_chk_arity/3, xa_trmp_super_idxs/5, xa_trmp_super_names_close/2, xa_trmp_snc_loop/5, xa_trmp_smap_names/2, xa_trmp_super_entries/6, xa_trmp_entry_member_p/2, xa_trmp_ident_names/3, xa_trmp_split_assocs/3, xa_trmp_add_trait/2, xa_trmp_method_dets/5, xa_trmp_dets_of/7, xa_trmp_param_mention/4, xa_trmp_mentions_p/3, xa_trmp_mentions_loop/3, xa_trmp_subst_mode/2, xa_trmp_pimpl_form_p/1, xa_trmp_impl_hdr/1, xa_trmp_impl_targets/1, xa_trmp_chk_rec_targets/2, xa_trmp_chk_rec_targets_loop/3, xa_trmp_rec_ivars/2, xa_trmp_impl_form_p/2, xa_trmp_parse_pattern/5, xa_trmp_all_in_p/2, xa_trmp_parse_patterns/6, xa_trmp_pattern_vars/2, xa_trmp_chk_linear/3, xa_trmp_chk_used/3, xa_trmp_chk_anchor/2, xa_trmp_pattern_comp/1, xa_trmp_patterns_comp/2, xa_trmp_pat_overlap_p/2, xa_trmp_overlap_p/2, xa_trmp_ip_of/2, xa_trmp_chk_overlap/4, xa_trmp_note_ip/4, xa_trmp_cars/2, xa_trmp_impl_env/6, xa_trmp_lower_impl/2, xa_trmp_reg_impl/3, xa_trmp_reg_pimpl/2, xa_trmp_notes/1, xa_trmp_note_dc/3, xa_trmp_cons_of/3, xa_trmp_unary_cons/2, xa_trmp_unary_cons_1/3, xa_trmp_close_cons/2, xa_trmp_close_loop/5, xa_trmp_con_key/1, xa_trmp_super_insts/3, xa_trmp_chk_supers/2, xa_trmp_chk_assoc_bounds/3, xa_trmp_first_unmet/4, xa_trmp_super_ok_p/4, xa_trmp_entail_pcps/4, xa_trmp_entail_ty/4, xa_trmp_mentions_cps_p/2, xa_trmp_ty_mentions_p/2, xa_trmp_chk_super_list/3, xa_trmp_pp_of/2, xa_trmp_closed_tuple_p/1, xa_trmp_pats_match/3, xa_trmp_match_pimpl/2, xa_trmp_wild/0, xa_trmp_want_get/1, xa_trmp_want_put/2, xa_trmp_want_clear/1, xa_trmp_want_hyg/2, xa_trmp_want_hyg1/2, xa_trmp_wild_p/1, xa_trmp_ptys/2, xa_trmp_want_ctor/4, xa_trmp_repeat/3, xa_trmp_map_wants/4, xa_trmp_want_fields/3, xa_trmp_want_owner_p/2, xa_trmp_unopt/1, xa_trmp_want_hyg_list/4, xa_trmp_note_fields/5, xa_trmp_field_tys/5, xa_trmp_field_ty_head_p/2, xa_trmp_rw_args_w/10, xa_trmp_want_hyg_unbound/3, xa_trmp_want_hyg_unbound1/3, xa_trmp_rw_call_args/6, xa_trmp_pair_tys/2, xa_trmp_match/5, xa_trmp_match_loop/4, xa_trmp_match_sym/6, xa_trmp_zip_pairs/3, xa_trmp_rec_pairs/3, xa_trmp_rec_pairs_loop/5, xa_trmp_match_args/7, xa_trmp_match_want/5, xa_trmp_opt_ty_p/1, xa_trmp_unbound/3, xa_trmp_scope_resolve/4, xa_trmp_scope_hits/5, xa_trmp_con_in_p/2, xa_trmp_agree_p/3, xa_trmp_tuple_of/4, xa_trmp_env_vals/3, xa_trmp_cur_fn/1, xa_trmp_tuple_open_p/2, xa_trmp_con_show/2, xa_trmp_chk_entailed/5, xa_trmp_entailed_p/5, xa_trmp_entail_tcps/5, xa_trmp_entail_traits/5, xa_trmp_entailed_p1/5, xa_trmp_entail_unary/5, xa_trmp_chk_proj_args/7, xa_trmp_inst_ptys/5, xa_trmp_rw_method/6, xa_trmp_rw_open_live/11, xa_trmp_erase_env/5, xa_trmp_open_c_p/3, xa_trmp_erase_loop/3, xa_trmp_pats_inst/3, xa_trmp_stub_call/4, xa_trmp_rw_conc/9, xa_trmp_no_impl/3, xa_trmp_has_impl_p/4, xa_trmp_chk_conc_supers/4, xa_trmp_split_where/1, xa_trmp_eq_con_p/1, xa_trmp_where_cons/7, xa_trmp_cons_vars/3, xa_trmp_vars_in/3, xa_trmp_merge_cps/5, xa_trmp_un_traits/3, xa_trmp_chk_hdr_determined/5, xa_trmp_chk_proj_entail/4, xa_trmp_chk_no_proj/4, xa_trmp_first_proj/2, xa_trmp_generic_cons/7, xa_trmp_generic_cons_1/7, xa_trmp_eq_types/2, xa_trmp_rw_if_args/5, xa_trmp_values_want/1, xa_trmp_nil_marks/2, xa_trmp_rw_keep/7, xa_trmp_match_gargs/7, xa_trmp_chk_gcons/6, xa_trmp_chk_gcons_mu/4, xa_trmp_fix_list/5, xa_trmp_chk_gcons_eq/5, xa_trmp_skolems_bound_p/2, xa_trmp_rw_generic/6, xa_trmp_ret_only_set/4, xa_trmp_scope_cons/3, xa_trmp_put_some/3, xa_trmp_def_tps/3, xa_trmp_eq_keys/4, xa_trmp_chk_tps/4, xa_trmp_cons_projs/3, xa_trmp_assoc_apps/3, xa_trmp_eq_rhs/2, xa_trmp_norm_list/4, xa_trmp_norm_prot/3, xa_trmp_tv_pfx/0, xa_trmp_tv_hide/2, xa_trmp_tv_hide1/2, xa_trmp_tv_unhide/1, xa_trmp_tv_unhide1/1, xa_trmp_fix_params/4, xa_trmp_spec_env/2, xa_trmp_spec_tps/5, xa_trmp_subst_cons/3, xa_trmp_subst_all/3, xa_trmp_meta2_trait/2, xa_trmp_meta2_methods/2, xa_trmp_meta2_assocs/2, xa_trmp_defaulted/2, xa_trmp_meta2_impl_p/2, xa_trmp_meta2_impl/2, xa_trmp_iface_inh_methods/5, xa_trmp_inh_loop/5, xa_trmp_ms_has_p/2, xa_trmp_iface_add_inherited/2, xa_trmp_inh_defs/3, xa_trmp_find_trait_form/2, xa_trmp_inh_stubs/3, xa_trmp_bind_env/2, xa_trmp_inh_stub_loop/7, xa_trmp_iface_ivars/2, xa_trmp_iface_pats/3, xa_trmp_iface_pcomp/2, xa_trmp_iface_methods/5, xa_trmp_iface_binds/2, xa_trmp_impl_meta_any/3, xa_trmp_trait_meta_any/2, xa_trmp_has_meta2_p/1, xa_trmp_seed_trait2/2, xa_trmp_seed_methods2/3, xa_trmp_seed_assocs/2, xa_trmp_unpub_pat/1, xa_trmp_unpub_pats/2, xa_trmp_pat_type/1, xa_trmp_pat_types/2, xa_trmp_seed_impl2/2, xa_trmp_super_spec_names/2, xa_trmp_super_spec_list/2, xa_trmp_seed_note_old/3, xa_trmp_seed_ivars/2, xa_trmp_seed_binds/2, xa_trmp_chk_not_seeded/4, xa_trmp_chk_seeded_defaults/5]).

%% Work budget shared by projection normalization, bound checking and parameterized-impl search per resolution.
xa_trmp_budget() ->
    4096.

%% Every type parameter of a trait record, in declaration order (a Wave-T11 record carries only the first).
xa_trmp_trec_tps(Trec) ->
    Tps = xa_nth_safe(4, Trec),
    case (is_list(Tps) andalso Tps =/= []) of
        true -> Tps;
        false -> [al_nth(1, Trec)]
    end.

%% Number of type parameters of a trait record.
xa_trmp_trec_n(Trec) ->
    xa_list_len(xa_trmp_trec_tps(Trec)).

%% Supertraits of a trait record as `(super-low index ...)` entries; a Wave-T11 record maps its identity supers.
xa_trmp_trec_smaps(Trec) ->
    Sm = xa_nth_safe(5, Trec),
    case (is_list(Sm) andalso Sm =/= []) of
        true -> Sm;
        false -> xa_trmp_ident_smaps(xa_nth_safe(3, Trec), nil)
    end.

%% Identity index maps `(s 0)` of the Wave-T11 supertrait names of a single-parameter trait.
xa_trmp_ident_smaps(Ss, Acc) ->
    case al_null((is_list(Ss) andalso Ss =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_ident_smaps(al_cdr(Ss), al_cons([al_car(Ss), 0], Acc))
    end.

%% Associated type declarations of a trait record, `((name-low disp (bound-low ...)) ...)`.
xa_trmp_trec_assocs(Trec) ->
    xa_nth_safe(6, Trec).

%% Trait record of a lowercase trait name, or nil.
xa_trmp_trec(Tlow, Ctx) ->
    H = xa_avl_get(("t:" ++ Tlow), Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end.

%% Tests whether a trait takes the Wave-T15 path: several parameters, associated types or index-mapped supers.
xa_trmp_mp_trec_p(Trec) ->
    al_pairp(xa_nth_safe(4, Trec)).

%% Tests whether a datum is a keyword symbol such as `:type` or `:where`.
xa_trmp_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (al_len(al_str(X)) > 1) andalso
        (al_at(al_str(X), 0) =:= 58)).

%% Tests whether a datum is the `:type` keyword that heads an associated type entry.
xa_trmp_type_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= ":type")).

%% Tests whether a trait or impl body entry is an associated type entry `(:type ...)`.
xa_trmp_assoc_entry_p(E) ->
    case (is_list(E) andalso E =/= []) of true -> xa_trmp_type_kw_p(al_car(E)); false -> nil end.

%% Position of a string in a list, or -1.
xa_trmp_index_of(S, Xs, I) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> -1;
        false -> case (S =:= al_car(Xs)) of
            true -> I;
            false -> xa_trmp_index_of(S, al_cdr(Xs), (I + 1))
        end
    end.

%% Elements of `xs` at each index of `is`, in index order (nil for an out-of-range index).
xa_trmp_pick(Xs, Is, Acc) ->
    case al_null((is_list(Is) andalso Is =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_pick(Xs, al_cdr(Is), al_cons(xa_nth_safe(al_car(Is), Xs), Acc))
    end.

%% AVL substitution binding each name of `ns` to the element of `tys` in the same position.
xa_trmp_zip_avl(Ns, Tys, Acc) ->
    case (al_null((is_list(Ns) andalso Ns =/= [])) orelse al_null((is_list(Tys) andalso Tys =/= []))) of
        true -> Acc;
        false -> xa_trmp_zip_avl(al_cdr(Ns), al_cdr(Tys), xa_avl_put(al_car(Ns), al_car(Tys), Acc))
    end.

%% Joins a list of strings with a separator.
xa_trmp_join(Xs, Sep, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (Acc =:= "") of
            true -> xa_trmp_join(al_cdr(Xs), Sep, al_car(Xs));
            false -> xa_trmp_join(al_cdr(Xs), Sep, (Acc ++ (Sep ++ al_car(Xs))))
        end
    end.

%% Display form of a type tuple in diagnostics: `(i64 str)`.
xa_trmp_tuple_show(Tys) ->
    format_sexp(Tys).

%% Canonical identity of a concrete type tuple: the Wave-T11 identity for one position, else the printed list
%% of the per-position structural keys (printing is injective under the One Reader rule).
xa_trmp_tuple_ident(Tys) ->
    case al_null(al_cdr(Tys)) of
        true -> xa_tr_ty_ident(al_car(Tys));
        false -> format_sexp(xa_trmp_keys(Tys, nil))
    end.

%% Structural keys of every type of a list.
xa_trmp_keys(Tys, Acc) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_keys(al_cdr(Tys), al_cons(xa_tr_ty_key(al_car(Tys)), Acc))
    end.

%% Mangled component of a type tuple: per-position components joined by `__`, or nil when one has none.
xa_trmp_tuple_comp(Tys, Acc) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> Acc;
        false -> C = xa_tr_ty_comp(al_car(Tys)),
        case (C =:= nil orelse C =:= []) of
            true -> nil;
            false -> case (Acc =:= nil orelse Acc =:= []) of
                true -> xa_trmp_tuple_comp(al_cdr(Tys), C);
                false -> xa_trmp_tuple_comp(al_cdr(Tys), (Acc ++ ("__" ++ C)))
            end
        end
    end.

%% Validates the type parameter list of a multi-parameter trait header into lowercase names.
xa_trmp_chk_tparams(Xs, Disp, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> error(("Trait error: malformed header of trait " ++ Disp));
            false -> P = al_car(Xs),
            Raw = case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                true -> al_str(P);
                false -> ""
            end,
            Low = string:lowercase(Raw),
            case al_truthy(xa_trmp_kw_p(P)) of
                true -> error(("Type error: keyword " ++ (Raw ++ " is not a type parameter")));
                false -> case al_truthy(xa_sym_bang_p(P)) of
                    true -> error(("Trait error: invalid effect parameter " ++ (Raw ++ (" in the header of trait " ++ Disp))));
                    false -> case ((Raw =:= "") orelse
                        al_truthy(xa_prim_type_name_p(Low)) orelse
                        (string_find(Raw, "/", 0) >= 0) orelse
                        (al_at(Raw, 0) =:= 32)) of
                        true -> error(("Trait error: invalid type parameter " ++ (case (Raw =:= "") of
    true -> format_sexp(P);
    false -> Raw
end ++ (" in trait " ++ Disp))));
                        false -> case al_truthy(xa_sb_has_p(Low, Seen)) of
                            true -> error(("Trait error: trait " ++ (Disp ++ (" declares type parameter " ++ (Raw ++ " twice")))));
                            false -> xa_trmp_chk_tparams(al_cdr(Xs), Disp, xa_avl_put(Low, true, Seen), al_cons(Low, Acc))
                        end
                    end
                end
            end
        end
    end.

%% Tests whether a trait declaration needs the Wave-T15 path: several header parameters, an associated type entry,
%% or a supertrait applied to anything but the trait's single parameter.
xa_trmp_trait_form_p(F) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_nth(1, F);
        false -> nil
    end,
    case (is_list(Hdr) andalso Hdr =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(Hdr)) of
                true ->
                    case al_pairp(al_cdr(Hdr)) of
                        true ->
                            case al_pairp(al_cdr(al_cdr(Hdr))) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case xa_trmp_kw_p(al_nth(1, Hdr)) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case xa_decl_name_bad_p(al_car(Hdr)) of
                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                _ ->
                                                    case xa_decl_name_bad_p(al_nth(1, Hdr)) of
                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                        _ ->
                                                            case xa_trmp_has_assoc_p(al_cdr(al_cdr(F))) of
                                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                                _ ->
                                                                    xa_trmp_nonident_super_p(al_cdr(al_cdr(F)), al_nth(1, Hdr))
                                                            end
                                                    end
                                            end
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether a trait body declares an associated type.
xa_trmp_has_assoc_p(Xs) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_trmp_assoc_entry_p(al_car(Xs))) of
            true -> true;
            false -> xa_trmp_has_assoc_p(al_cdr(Xs))
        end
    end.

%% Tests whether a `:super` clause applies a supertrait to anything other than the single parameter `tp`.
xa_trmp_nonident_super_p(Xs, Tp) ->
    case al_null(case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case al_truthy(xa_tr_super_kw_p(al_car(Xs))) of
                true ->
                    (al_pairp(al_cdr(Xs)) andalso al_pairp(al_nth(1, Xs)));
                false -> nil
            end;
        false -> nil
    end) of
        true -> nil;
        false ->
            Spec = al_nth(1, Xs),
            xa_trmp_nonident_loop(
                case is_atom(al_car(Spec)) of
                    true -> [Spec];
                    false -> Spec
                end,
                Tp
            )
    end.

%% Scans supertrait entries for one that is not a single-argument `(Super x)` (the Wave-T11 path validates those,
%% with its own diagnostics, when the declaring trait has one parameter).
xa_trmp_nonident_loop(Es, Tp) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Es)) andalso
            al_pairp(al_cdr(al_car(Es))) andalso
            al_null(al_cdr(al_cdr(al_car(Es))))) of
            true -> xa_trmp_nonident_loop(al_cdr(Es), Tp);
            false -> true
        end
    end.

%% Validates one `(Super tpi ... [E ...])` supertrait entry of a Wave-T15 trait into `(super-low index ...)`: the
%% supertrait must be declared, applied at its own arity, to parameters of the declaring trait (trailing effect
%% arguments, Wave-T18 rule 15, are validated and recorded by `xa-tref-super-effs`).
xa_trmp_super_entry(E, Disp, Low, Tps, Ctx) ->
    _Sh = case ((is_list(E) andalso E =/= []) andalso
        al_truthy(xa_proper_list_p(E)) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E))) andalso
        al_pairp(al_cdr(E))) of
        true -> true;
        false -> error(("Trait error: trait " ++ (Disp ++ " has a malformed :super clause")))
    end,
    Sdisp = al_str(al_car(E)),
    Slow = string:lowercase(Sdisp),
    _Self = case (Slow =:= Low) of
        true -> error(("Trait error: trait " ++ (Disp ++ " is its own supertrait")));
        false -> true
    end,
    Srec = xa_trmp_trec(Slow, Ctx),
    Prov = case (Srec =:= nil orelse Srec =:= []) of true -> xa_sb_has_p(" ?iface", Ctx); false -> nil end,
    _K = case ((Srec =:= nil orelse Srec =:= []) andalso (Prov =:= nil orelse Prov =:= [])) of
        true -> error(("Trait error: unknown supertrait " ++ (Sdisp ++ (" of trait " ++ Disp))));
        false -> true
    end,
    Targs = al_cdr(xa_tref_strip_app(E)),
    _Ar = case al_truthy(Prov) of
        true -> true;
        false -> xa_trmp_chk_arity(Sdisp, xa_trmp_trec_n(Srec), xa_list_len(Targs))
    end,
    Idx = xa_trmp_super_idxs(Targs, Tps, Sdisp, Disp, nil),
    _Cy = case al_truthy(xa_tr_eff_member_p(Low, xa_trmp_super_names_close([Slow], Ctx))) of
        true -> error(("Trait error: supertrait cycle between " ++ (Disp ++ (" and " ++ Sdisp))));
        false -> true
    end,
    al_cons(Slow, Idx).

%% Fails with the Section 2.9 arity diagnostic unless a trait application has the trait's own arity.
xa_trmp_chk_arity(Tdisp, Want, Got) ->
    case (Want =:= Got) of
        true -> true;
        false ->
            error(("Type error: trait " ++ (Tdisp ++ (" expects " ++ (al_str(Want) ++ (case (Want =:= 1) of
    true -> " type argument, got ";
    false -> " type arguments, got "
end ++ al_str(Got)))))))
    end.

%% Indices into the declaring trait's parameters of every argument of a supertrait entry.
xa_trmp_super_idxs(Xs, Tps, Sdisp, Disp, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Xs),
            I = case is_atom(A) of
                true -> xa_trmp_index_of(string:lowercase(al_str(A)), Tps, 0);
                false -> -1
            end,
            case (I < 0) of
                true -> error(("Trait error: supertrait " ++ (Sdisp ++ (" of trait " ++ (Disp ++ (" must be applied to type parameters of " ++ Disp))))));
                false -> xa_trmp_super_idxs(al_cdr(Xs), Tps, Sdisp, Disp, al_cons(I, Acc))
            end
    end.

%% Transitive supertrait names of a work list (each visited once, the walk bounded), over index-mapped records.
xa_trmp_super_names_close(Work, Ctx) ->
    xa_trmp_snc_loop(Work, Ctx, nil, nil, 0).

%% Breadth-first walk of `xa-trmp-super-names-close`.
xa_trmp_snc_loop(Work, Ctx, Seen, Acc, N) ->
    case (al_null((is_list(Work) andalso Work =/= [])) orelse (N > xa_tr_super_cap())) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_sb_has_p(al_car(Work), Seen)) of
            true -> xa_trmp_snc_loop(al_cdr(Work), Ctx, Seen, Acc, (N + 1));
            false -> R = xa_trmp_trec(al_car(Work), Ctx),
            xa_trmp_snc_loop(
                xa_append_fast(
                    al_cdr(Work),
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false -> xa_trmp_smap_names(xa_trmp_trec_smaps(R), nil)
                    end
                ),
                Ctx,
                xa_avl_put(al_car(Work), true, Seen),
                al_cons(al_car(Work), Acc),
                (N + 1)
            )
        end
    end.

%% Supertrait names of a list of index-mapped entries.
xa_trmp_smap_names(Sm, Acc) ->
    case al_null((is_list(Sm) andalso Sm =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_smap_names(al_cdr(Sm), al_cons(al_car(al_car(Sm)), Acc))
    end.

%% Validates every supertrait entry of a Wave-T15 trait, dropping an exact repeat.
xa_trmp_super_entries(Es, Disp, Low, Tps, Ctx, Acc) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            E = xa_trmp_super_entry(al_car(Es), Disp, Low, Tps, Ctx),
            xa_trmp_super_entries(
                al_cdr(Es),
                Disp,
                Low,
                Tps,
                Ctx,
                case al_truthy(xa_trmp_entry_member_p(E, Acc)) of
                    true -> Acc;
                    false -> al_cons(E, Acc)
                end
            )
    end.

%% Tests whether an index-mapped supertrait entry is already in a list.
xa_trmp_entry_member_p(E, Es) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> nil;
        false -> case (format_sexp(E) =:= format_sexp(al_car(Es))) of
            true -> true;
            false -> xa_trmp_entry_member_p(E, al_cdr(Es))
        end
    end.

%% Wave-T11 identity supertrait names of a single-parameter trait: entries applying a unary super to index 0.
xa_trmp_ident_names(Sm, N, Acc) ->
    case (al_null((is_list(Sm) andalso Sm =/= [])) orelse (N > 1)) of
        true -> lists:reverse(Acc);
        false -> case ((xa_list_len(al_car(Sm)) =:= 2) andalso (al_nth(1, al_car(Sm)) =:= 0)) of
            true -> xa_trmp_ident_names(al_cdr(Sm), N, al_cons(al_car(al_car(Sm)), Acc));
            false -> xa_trmp_ident_names(al_cdr(Sm), N, Acc)
        end
    end.

%% Splits a trait body into `(assoc-entries . method-entries)`, keeping source order inside each.
xa_trmp_split_assocs(Xs, As, Ms) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> al_cons(lists:reverse(As), lists:reverse(Ms));
        false -> case al_truthy(xa_trmp_assoc_entry_p(al_car(Xs))) of
            true -> xa_trmp_split_assocs(al_cdr(Xs), al_cons(al_car(Xs), As), Ms);
            false -> xa_trmp_split_assocs(al_cdr(Xs), As, al_cons(al_car(Xs), Ms))
        end
    end.

%% Validates the Wave-T15 trait form `(trait (T a b ...) [:super ...] [(:type A ...)] method ...)` into the trait
%% table, with its methods (`m:`) and associated type names (`at:`) in the program-wide member namespace.
xa_trmp_add_trait(F, Ctx) ->
    Hdr = al_nth(1, F),
    _Sh = case (al_truthy(xa_proper_list_p(F)) andalso
        (is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xa_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr)))) of
        true -> true;
        false -> error("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
    end,
    Disp = al_str(al_car(Hdr)),
    Low = string:lowercase(Disp),
    _Sp = xa_rec_chk_decl_name(Disp),
    _Nmok = case (al_truthy(xa_builtin_type_name_p(xa_tr_base_name(Low))) orelse
        al_null(xa_tr_qual_name_ok_p(Low)) orelse
        al_truthy(xa_decl_name_bad_p(al_car(Hdr)))) of
        true -> error(("Trait error: invalid trait name " ++ Disp));
        false -> true
    end,
    Eps = xa_tref_hdr_eps(al_cdr(Hdr), Disp, nil, nil),
    Thdr = xa_tref_hdr_types(al_cdr(Hdr), nil),
    _Np = case (is_list(Thdr) andalso Thdr =/= []) of
        true -> true;
        false -> error(("Trait error: trait " ++ (Disp ++ " expects at least 1 type parameter")))
    end,
    Tps = xa_trmp_chk_tparams(Thdr, Disp, nil, nil),
    _Dup = case al_truthy(xa_sb_has_p(("t:" ++ Low), Ctx)) of
        true -> error(("Trait error: duplicate trait " ++ Disp));
        false -> true
    end,
    Sp = xa_tr_split_super(al_cdr(al_cdr(F)), Disp),
    Smaps = xa_trmp_super_entries(al_car(Sp), Disp, Low, Tps, Ctx, nil),
    Sa = xa_trmp_split_assocs(al_cdr(Sp), nil, nil),
    Assocs = xa_trat_parse_decls(al_car(Sa), Disp, Low, Tps, Ctx, nil, nil),
    Ms = al_cdr(Sa),
    _M0 = case (is_list(Ms) andalso Ms =/= []) of
        true -> true;
        false -> error(("Trait error: trait " ++ (Disp ++ " declares no methods")))
    end,
    Ms2 = xa_trat_expand_bare_ms(Ms, Assocs, Tps, nil),
    Tp1 = case al_null(al_cdr(Tps)) of
        true -> al_car(Tps);
        false -> nil
    end,
    Actx = xa_trat_add_names(Assocs, Low, Ctx),
    Recs0 = xa_tr_exp_recs(xa_tr_parse_methods(Ms2, Disp, Tp1, Actx, nil, nil), Tps, Actx, nil),
    Recs = xa_trmp_method_dets(Recs0, Tps, Disp, Actx, nil),
    _Mm = xa_tr_chk_method_mods(Recs, xa_tr_name_mod(Low), Disp),
    Eff = xa_tref_with_super_effs(
        xa_tref_chk_trait(Recs, Eps, Disp),
        xa_tref_super_effs(al_car(Sp), Eps, Disp, Ctx, nil)
    ),
    Rec = xa_tref_trec_with_eff(
        [Disp, al_car(Tps), Recs, xa_trmp_ident_names(Smaps, xa_list_len(Tps), nil), Tps, Smaps, Assocs],
        Eff
    ),
    Ctx1 = xa_avl_put(("t:" ++ Low), Rec, Actx),
    xa_tr_add_methods(Recs, Low, Ctx1).

%% Determinacy and mention check of each method of a Wave-T15 trait: every trait parameter must occur in a
%% parameter type or the return type outside projection arguments. Slot 5 becomes the first-parameter dispatch
%% index of the first trait parameter (-1 when none) and slot 8 the record `((tp . arg-index-or-nil) ...)`.
xa_trmp_method_dets(Recs, Tps, Disp, Ctx, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Recs),
            Dets = xa_trmp_dets_of(Tps, al_nth(2, R), al_nth(3, R), al_nth(1, R), Disp, Ctx, nil),
            Single = al_null(al_cdr(Tps)),
            Idx = case al_truthy(Single) of
                true -> al_nth(5, R);
                false -> xa_tr_disp_idx(al_nth(2, R), al_car(Tps), 0)
            end,
            xa_trmp_method_dets(
                al_cdr(Recs),
                Tps,
                Disp,
                Ctx,
                al_cons([
                    al_nth(0, R),
                    al_nth(1, R),
                    al_nth(2, R),
                    al_nth(3, R),
                    al_nth(4, R),
                    Idx,
                    xa_nth_safe(6, R),
                    xa_nth_safe(7, R),
                    Dets
                ], Acc)
            )
    end.

%% Determinacy entries of one method: the first parameter whose type mentions each trait parameter, nil when only
%% the return type mentions it, and the Section 2.9 diagnostic when neither does.
xa_trmp_dets_of(Tps, Ps, Ret, Mdisp, Disp, Ctx, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tp = al_car(Tps),
            I = xa_trmp_param_mention(Ps, Tp, 0, Ctx),
            _M = case ((I >= 0) orelse al_truthy(xa_trmp_mentions_p(Ret, Tp, Ctx))) of
                true -> true;
                false -> error(("Trait error: method " ++ (Mdisp ++ (" of trait " ++ (Disp ++ (" does not mention type parameter " ++ Tp))))))
            end,
            xa_trmp_dets_of(
                al_cdr(Tps),
                Ps,
                Ret,
                Mdisp,
                Disp,
                Ctx,
                al_cons(al_cons(Tp, case (I >= 0) of
                    true -> I;
                    false -> nil
                end), Acc)
            )
    end.

%% Index of the first `(name . type)` parameter whose type mentions `tp` outside projections, or -1.
xa_trmp_param_mention(Ps, Tp, I, Ctx) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> -1;
        false -> case al_truthy(xa_trmp_mentions_p(al_cdr(al_car(Ps)), Tp, Ctx)) of
            true -> I;
            false -> xa_trmp_param_mention(al_cdr(Ps), Tp, (I + 1), Ctx)
        end
    end.

%% Tests whether a type expression mentions the type variable `tp` outside the arguments of a projection.
xa_trmp_mentions_p(Ty, Tp, Ctx) ->
    xa_trmp_mentions_loop([Ty], Tp, Ctx).

%% Explicit-stack walk of `xa-trmp-mentions-p`.
xa_trmp_mentions_loop(Stk, Tp, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xa_trmp_mentions_loop(Rem, Tp, Ctx);
                false -> case is_atom(X) of
                    true -> case (string:lowercase(al_str(X)) =:= Tp) of
                        true -> true;
                        false -> xa_trmp_mentions_loop(Rem, Tp, Ctx)
                    end;
                    false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xa_trat_proj_p(X, Ctx))) of
                        true -> xa_trmp_mentions_loop(Rem, Tp, Ctx);
                        false -> case (is_list(X) andalso X =/= []) of
                            true -> xa_trmp_mentions_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Tp, Ctx);
                            false -> xa_trmp_mentions_loop(Rem, Tp, Ctx)
                        end
                    end
                end
            end
    end.

%% Environment mode of `xa-tr-subst-tp` (a nil type parameter): with a `" ?bare"` entry the bare associated type
%% names of the map it holds are expanded, otherwise every trait parameter is substituted at once through the
%% AVL map `env`, which is how an impl of a multi-parameter trait instantiates its signatures and default bodies.
xa_trmp_subst_mode(Ty, Env) ->
    H = xa_avl_get(" ?bare", Env),
    Nm = xa_avl_get(" ?norm", Env),
    case (not (H =:= nil orelse H =:= [])) of
        true -> xa_trat_bare_ty(Ty, al_cdr(H));
        false -> case (Nm =:= nil orelse Nm =:= []) of
            true -> xa_tr_subst_env(Ty, Env);
            false -> N = al_cdr(Nm),
            xa_trat_normalize(
                xa_tr_subst_env(Ty, Env),
                al_nth(0, N),
                [al_nth(1, N), al_nth(2, N), al_nth(3, N)]
            )
        end
    end.

%% Tests whether an `(impl X Y ...)` form is parameterized: `Y` is a proper list headed by a symbol that is no
%% definition keyword (`def`, `defun`, `def-`, `defun-local`, by base name) and no keyword such as `:type`. Every
%% reader of impl headers shares this rule, so `(impl (T i64) (def- m ...))` is a concrete impl everywhere.
xa_trmp_pimpl_form_p(F) ->
    case al_pairp(al_cdr(F)) of
        true ->
            case al_pairp(al_cdr(al_cdr(F))) of
                true ->
                    case al_pairp(al_nth(1, F)) of
                        true ->
                            case al_pairp(al_nth(2, F)) of
                                true ->
                                    case al_truthy(xa_proper_list_p(al_nth(2, F))) of
                                        true ->
                                            (is_atom(al_car(al_nth(2, F))) andalso
                                                (not al_null(al_car(al_nth(2, F)))) andalso
                                                al_null(xa_trmp_kw_p(al_car(al_nth(2, F)))) andalso
                                                al_null(xa_str_in(
                                                    xa_tr_base_name(string:lowercase(al_str(al_car(al_nth(2, F))))),
                                                    "def",
                                                    "defun",
                                                    "def-",
                                                    "defun-local"
                                                )));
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

%% Trait application header of an impl form (`(Trait T ...)`), whichever of the two shapes it takes.
xa_trmp_impl_hdr(F) ->
    case al_truthy(xa_trmp_pimpl_form_p(F)) of
        true -> xa_tref_strip_app(al_nth(2, F));
        false -> case al_pairp(al_cdr(F)) of
            true -> xa_tref_strip_app(al_nth(1, F));
            false -> nil
        end
    end.

%% Target types of an impl form, `(T1 ... Tn)`.
xa_trmp_impl_targets(F) ->
    H = xa_trmp_impl_hdr(F),
    case (is_list(H) andalso H =/= []) of
        true -> al_cdr(H);
        false -> nil
    end.

%% Wave-T15 A+B: rejects an impl any of whose target positions is a structural record type, written directly or
%% through a type alias (impl variables shadow aliases of the same name). Records are not impl targets this wave.
xa_trmp_chk_rec_targets(F, Ctx) ->
    Ivs = case al_truthy(xa_trmp_pimpl_form_p(F)) of
        true -> xa_trmp_rec_ivars(al_nth(1, F), nil);
        false -> nil
    end,
    xa_trmp_chk_rec_targets_loop(xa_trmp_impl_targets(F), Ivs, Ctx).

%% Walks the target positions of `xa-trmp-chk-rec-targets`, expanding aliases before the record test.
xa_trmp_chk_rec_targets_loop(Tys, Ivs, Ctx) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> true;
        false -> case (al_truthy(xa_rec_type_p(al_car(Tys))) orelse
            (((is_atom(al_car(Tys)) andalso (not al_null(al_car(Tys)))) orelse
                    (al_pairp(al_car(Tys)) andalso
                        al_truthy(xa_proper_list_p(al_car(Tys))) andalso
                        is_atom(al_car(al_car(Tys))))) andalso
                al_truthy(xa_rec_type_p(xa_tr_exp_ty(al_car(Tys), Ivs, Ctx))))) of
            true -> error("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
            false -> xa_trmp_chk_rec_targets_loop(al_cdr(Tys), Ivs, Ctx)
        end
    end.

%% Lowercase names of a parameterized impl's variables, from `(a (b Trait ...) ...)`; malformed entries are skipped
%% here and reported by the impl's own validation.
xa_trmp_rec_ivars(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> xa_trmp_rec_ivars(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc));
            false -> case (al_pairp(al_car(Xs)) andalso
                is_atom(al_car(al_car(Xs))) andalso
                (not al_null(al_car(al_car(Xs))))) of
                true -> xa_trmp_rec_ivars(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(al_car(Xs)))), Acc));
                false -> xa_trmp_rec_ivars(al_cdr(Xs), Acc)
            end
        end
    end.

%% Tests whether an impl form takes the Wave-T15 lowering: its trait is a Wave-T15 trait, or its body binds an
%% associated type (rejected there when the trait declares none).
xa_trmp_impl_form_p(F, Ctx) ->
    H = xa_trmp_impl_hdr(F),
    Trec = case ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H)) andalso (not al_null(al_car(H)))) of
        true -> xa_trmp_trec(string:lowercase(al_str(al_car(H))), Ctx);
        false -> nil
    end,
    case case al_truthy(Trec) of true -> xa_trmp_mp_trec_p(Trec); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_trmp_has_assoc_p(
                case al_truthy(xa_trmp_pimpl_form_p(F)) of
                    true -> al_cdr(al_cdr(al_cdr(F)));
                    false -> al_cdr(al_cdr(F))
                end
            )
    end.

%% Parses one target position of an impl into its pattern; `ivs` names the impl's own variables.
xa_trmp_parse_pattern(Ty, Ivs, Tdisp, Tydisp, Ctx) ->
    Nm = xa_tr_tyname(Ty),
    case (al_truthy(Nm) andalso al_truthy(xa_str_in_list_p(Nm, Ivs))) of
        true -> [v, Nm];
        false -> case (al_truthy(Nm) andalso
            (al_truthy(xa_tr_prim_type_p(Nm)) orelse al_truthy(xa_sb_has_p(("ty:" ++ Nm), Ctx)))) of
            true -> [c, Ty];
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                al_truthy(xa_proper_list_p(Ty)) andalso
                is_atom(al_car(Ty)) andalso
                (not al_null(al_car(Ty))) andalso
                al_pairp(al_cdr(Ty)) andalso
                (is_list(Ivs) andalso Ivs =/= [])) of
                true -> H = string:lowercase(al_str(al_car(Ty))),
                Vs = xa_tr_lows(al_cdr(Ty), nil),
                _Ok = case ((xa_list_len(Vs) =:= xa_list_len(al_cdr(Ty))) andalso al_truthy(xa_trmp_all_in_p(Vs, Ivs))) of
                    true -> true;
                    false -> error(("Impl error: target " ++ (Tydisp ++ (" of trait " ++ (Tdisp ++ " must apply each constructor to distinct impl variables")))))
                end,
                _Ca = xa_tr_chk_ctor(H, xa_list_len(Vs), Tdisp, Tydisp, Ctx),
                [k | al_cons(H, Vs)];
                false -> error(("Impl error: invalid target type " ++ (xa_tr_ty_show(Ty) ++ (" for trait " ++ (Tdisp ++ case (is_list(Ivs) andalso Ivs =/= []) of
    true -> "";
    false -> "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)"
end)))))
            end
        end
    end.

%% Tests whether every name of `xs` occurs in `ys`.
xa_trmp_all_in_p(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_str_in_list_p(al_car(Xs), Ys)) of
            true -> xa_trmp_all_in_p(al_cdr(Xs), Ys);
            false -> nil
        end
    end.

%% Parses every target position of an impl into patterns.
xa_trmp_parse_patterns(Tys, Ivs, Tdisp, Tydisp, Ctx, Acc) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_trmp_parse_patterns(
                al_cdr(Tys),
                Ivs,
                Tdisp,
                Tydisp,
                Ctx,
                al_cons(xa_trmp_parse_pattern(al_car(Tys), Ivs, Tdisp, Tydisp, Ctx), Acc)
            )
    end.

%% Impl variables a list of patterns mentions, in order and with repeats.
xa_trmp_pattern_vars(Pats, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(al_car(Pats)) =:= v) of
            true -> xa_trmp_pattern_vars(al_cdr(Pats), al_cons(al_nth(1, al_car(Pats)), Acc));
            false -> case (al_car(al_car(Pats)) =:= k) of
                true -> xa_trmp_pattern_vars(al_cdr(Pats), xa_tr_rev_onto(lists:reverse(al_cdr(al_cdr(al_car(Pats)))), Acc));
                false -> xa_trmp_pattern_vars(al_cdr(Pats), Acc)
            end
        end
    end.

%% Linearity: no impl variable occurs twice across the target positions.
xa_trmp_chk_linear(Vs, Seen, Tdisp) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false -> case al_truthy(xa_sb_has_p(al_car(Vs), Seen)) of
            true -> error(("Impl error: impl variable " ++ (al_car(Vs) ++ (" occurs twice in the target of trait " ++ Tdisp))));
            false -> xa_trmp_chk_linear(al_cdr(Vs), xa_avl_put(al_car(Vs), true, Seen), Tdisp)
        end
    end.

%% Every declared impl variable must occur in the target, which is what binds it at an instance.
xa_trmp_chk_used(Ivs, Vs, Tdisp) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> true;
        false -> case al_truthy(xa_str_in_list_p(al_car(Ivs), Vs)) of
            true -> xa_trmp_chk_used(al_cdr(Ivs), Vs, Tdisp);
            false -> error(("Impl error: impl variable " ++ (al_car(Ivs) ++ (" does not occur in the target of trait " ++ Tdisp))))
        end
    end.

%% Anchoring: a parameterized impl needs at least one concrete or constructor position.
xa_trmp_chk_anchor(Pats, Tdisp) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> error(("Impl error: impl of " ++ (Tdisp ++ " must anchor at least one position")));
        false -> case (al_car(al_car(Pats)) =:= v) of
            true -> xa_trmp_chk_anchor(al_cdr(Pats), Tdisp);
            false -> true
        end
    end.

%% Mangled component of one pattern: a concrete type's component, a constructor's z-encoded head, or `zv`.
xa_trmp_pattern_comp(P) ->
    case (al_car(P) =:= c) of
        true -> xa_tr_ty_comp(al_nth(1, P));
        false -> case (al_car(P) =:= k) of
            true -> xa_tr_zenc(al_nth(1, P));
            false -> "zv"
        end
    end.

%% Component of a pattern tuple: per-position components joined by `__`.
xa_trmp_patterns_comp(Pats, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Acc;
        false ->
            xa_trmp_patterns_comp(
                al_cdr(Pats),
                case (Acc =:= nil orelse Acc =:= []) of
                    true -> xa_trmp_pattern_comp(al_car(Pats));
                    false -> (Acc ++ ("__" ++ xa_trmp_pattern_comp(al_car(Pats))))
                end
            )
    end.

%% Tests whether two target patterns unify: a variable unifies with anything, two concrete types iff equal, two
%% constructor patterns iff their heads (and arities) agree; a concrete named type never unifies with one.
xa_trmp_pat_overlap_p(P, Q) ->
    case ((al_car(P) =:= v) orelse (al_car(Q) =:= v)) of
        true -> true;
        false -> case ((al_car(P) =:= c) andalso (al_car(Q) =:= c)) of
            true -> (xa_tr_ty_key(al_nth(1, P)) =:= xa_tr_ty_key(al_nth(1, Q)));
            false -> case ((al_car(P) =:= k) andalso (al_car(Q) =:= k)) of
                true -> ((al_nth(1, P) =:= al_nth(1, Q)) andalso (xa_list_len(P) =:= xa_list_len(Q)));
                false -> nil
            end
        end
    end.

%% Tests whether two pattern tuples overlap position-wise (O(N)).
xa_trmp_overlap_p(Ps, Qs) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Qs =:= nil orelse Qs =:= [])) of
        true -> true;
        false -> case al_truthy(xa_trmp_pat_overlap_p(al_car(Ps), al_car(Qs))) of
            true -> xa_trmp_overlap_p(al_cdr(Ps), al_cdr(Qs));
            false -> nil
        end
    end.

%% Impl targets of one trait registered so far, `((patterns . tuple-display) ...)` (local and seeded).
xa_trmp_ip_of(Tlow, Ctx) ->
    H = xa_avl_get(("ip:" ++ Tlow), Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end.

%% Local coherence: rejects an impl whose target tuple unifies with one already registered for the trait.
xa_trmp_chk_overlap(Pats, Tydisp, Tdisp, Ips) ->
    case (Ips =:= nil orelse Ips =:= []) of
        true -> true;
        false -> case al_truthy(xa_trmp_overlap_p(Pats, al_car(al_car(Ips)))) of
            true -> error(("Impl error: overlapping impls of trait " ++ (Tdisp ++ (" for " ++ (al_cdr(al_car(Ips)) ++ (" and " ++ Tydisp))))));
            false -> xa_trmp_chk_overlap(Pats, Tydisp, Tdisp, al_cdr(Ips))
        end
    end.

%% Registers one impl target for the overlap check.
xa_trmp_note_ip(Tlow, Pats, Tydisp, Ctx) ->
    xa_avl_put(("ip:" ++ Tlow), al_cons(al_cons(Pats, Tydisp), xa_trmp_ip_of(Tlow, Ctx)), Ctx).

%% Names of an impl's `((name trait ...) ...)` variable declarations.
xa_trmp_cars(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_cars(al_cdr(Xs), al_cons(al_car(al_car(Xs)), Acc))
    end.

%% Substitution an impl of a Wave-T15 trait instantiates the trait's signatures with: every trait parameter
%% bound to its target type, plus the `" ?norm"` entry through which `xa-trmp-subst-mode` normalizes the
%% projections the substitution exposes (this impl's own bindings first, then every registered impl).
xa_trmp_impl_env(Tps, Targets, Tlow, Pats, Binds, Ctx) ->
    xa_avl_put(" ?norm", [Ctx, Tlow, Pats, Binds], xa_trmp_zip_avl(Tps, Targets, nil)).

%% Validates and lowers one impl of a Wave-T15 trait, concrete `(impl (T A B) ...)` or parameterized
%% `(impl (a (b Show)) (T (pair a b) str) ...)`, returning `(lowered-defs . ctx)`.
xa_trmp_lower_impl(F, Ctx) ->
    Pimpl = xa_trmp_pimpl_form_p(F),
    Hdr = xa_trmp_impl_hdr(F),
    _Sh = case (al_truthy(xa_proper_list_p(F)) andalso
        (is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xa_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))) andalso
        al_pairp(al_cdr(Hdr))) of
        true -> true;
        false -> error("Impl error: expected (impl (Trait T ...) (def method ((x T) ...) -> R body) ...)")
    end,
    Tdisp = al_str(al_car(Hdr)),
    Tlow = string:lowercase(Tdisp),
    Trec = xa_trmp_trec(Tlow, Ctx),
    _Tk = case (Trec =:= nil orelse Trec =:= []) of
        true -> error(("Impl error: unknown trait " ++ Tdisp));
        false -> true
    end,
    Targets = al_cdr(Hdr),
    _Ar = xa_trmp_chk_arity(Tdisp, xa_trmp_trec_n(Trec), xa_list_len(Targets)),
    Psplit = case al_truthy(Pimpl) of
        true -> xa_tref_pimpl_split(al_nth(1, F), Tdisp, nil, nil, nil);
        false -> nil
    end,
    Ivars0 = case al_truthy(Pimpl) of
        true -> xa_tr_pimpl_tps(al_car(Psplit), Tdisp, nil, nil);
        false -> nil
    end,
    _Ct = xa_tr_chk_pimpl_tps(Ivars0, Tdisp, Ctx),
    _Cs = xa_tref_chk_shorthand(Ivars0, ("impl of trait " ++ Tdisp), Ctx),
    Ivs = xa_trmp_cars(Ivars0, nil),
    Tydisp = case al_null(al_cdr(Targets)) of
        true -> xa_tr_ty_show(al_car(Targets));
        false -> xa_trmp_tuple_show(Targets)
    end,
    Ie = xa_tref_impl_eff(F, Trec, Tdisp, Tydisp, Pimpl, al_nth(1, Psplit), al_nth(2, Psplit), Ctx),
    Ivars = xa_tref_merge_ivars(Ivars0, al_nth(3, Ie), nil),
    Srecs = case al_null(al_nth(0, Ie)) of
        true -> al_nth(2, Trec);
        false -> xa_tref_sigma_recs(al_nth(2, Trec), al_nth(0, Ie), nil)
    end,
    Pats = xa_trmp_parse_patterns(Targets, Ivs, Tdisp, Tydisp, Ctx, nil),
    Pvs = xa_trmp_pattern_vars(Pats, nil),
    _Ln = xa_trmp_chk_linear(Pvs, nil, Tdisp),
    _Us = xa_trmp_chk_used(Ivs, Pvs, Tdisp),
    _An = case al_truthy(Pimpl) of
        true -> xa_trmp_chk_anchor(Pats, Tdisp);
        false -> true
    end,
    _Ov = xa_trmp_chk_overlap(Pats, Tydisp, Tdisp, xa_trmp_ip_of(Tlow, Ctx)),
    Sa = xa_trmp_split_assocs(
        case al_truthy(Pimpl) of
            true -> al_cdr(al_cdr(al_cdr(F)));
            false -> al_cdr(al_cdr(F))
        end,
        nil,
        nil
    ),
    Binds = xa_trat_parse_bindings(al_car(Sa), Trec, Tdisp, Tydisp, Ivs, Ctx, nil),
    Ds = xa_trat_expand_bare_ms(al_cdr(Sa), xa_trmp_trec_assocs(Trec), nil, Binds),
    Env = xa_trmp_impl_env(xa_trmp_trec_tps(Trec), Targets, Tlow, Pats, Binds, Ctx),
    Tycomp = case al_truthy(Pimpl) of
        true -> xa_trmp_patterns_comp(Pats, nil);
        false -> xa_trmp_tuple_comp(Targets, nil)
    end,
    Hps = case al_truthy(Pimpl) of
        true -> xa_tref_pimpl_hps(xa_tr_pimpl_hps(Ivars0, nil), al_nth(1, Psplit), al_nth(2, Psplit));
        false -> nil
    end,
    Lr = xa_tr_lower_methods(Ds, [Tdisp, nil, Srecs], Tlow, Tdisp, Tycomp, Tydisp, Env, Hps, nil, nil, Ctx),
    _Sdf = xa_trmp_chk_seeded_defaults(xa_nth_safe(7, Trec), al_cdr(Lr), Tdisp, Tlow, Ctx),
    Inh = xa_tr_inherit_methods(Srecs, al_cdr(Lr), Tlow, nil, Tdisp, Tycomp, Tydisp, Env, Hps, Ctx, nil),
    Info = [Tlow, Tdisp, Pats, Targets, Tydisp, Ivars, Binds, Tycomp],
    al_cons(xa_append_fast(al_car(Lr), Inh), xa_trmp_note_dc(
    Inh,
    xa_trmp_cons_of(al_cons(Tlow, Targets), Ivars, Ctx),
    xa_tr_note_inherited(
        Inh,
        xa_tr_name_mod(Tlow),
        xa_tref_reg(
            Tlow,
            Trec,
            Pimpl,
            xa_trmp_tuple_ident(Targets),
            Tycomp,
            Ie,
            xa_trmp_reg_impl(Info, Trec, Ctx)
        )
    )
)).

%% Registers one lowered Wave-T15 impl: its target for the overlap check, its concrete tuple (`i:`, `im:`,
%% `ab:`) or parameterized record (`pp:`, and `p:` for a single-parameter trait so Wave-T11 dispatch finds it),
%% and a note for the supertrait check that runs once the whole top level is lowered.
xa_trmp_reg_impl(Info, Trec, Ctx) ->
    Tlow = al_nth(0, Info),
    Pats = al_nth(2, Info),
    Targets = al_nth(3, Info),
    Tydisp = al_nth(4, Info),
    Ivars = al_nth(5, Info),
    Ctx1 = xa_avl_put(" ?mpimpls", al_cons(Info, xa_trmp_notes(Ctx)), xa_trmp_note_ip(Tlow, Pats, Tydisp, Ctx)),
    case (Ivars =:= nil orelse Ivars =:= []) of
        true ->
            Ident = xa_trmp_tuple_ident(Targets),
            xa_avl_put(
                ("ab:" ++ xa_tr_k2(Tlow, Ident)),
                al_nth(6, Info),
                xa_tr_reg_impl_methods(
                    al_nth(2, Trec),
                    Tlow,
                    Ident,
                    al_nth(7, Info),
                    xa_avl_put(("i:" ++ xa_tr_k2(Tlow, Ident)), Tydisp, Ctx1)
                )
            );
        false -> xa_trmp_reg_pimpl(Info, Ctx1)
    end.

%% Registers a parameterized Wave-T15 impl under `pp:<trait>` as `(patterns ivars tydisp binds comp targets)`.
xa_trmp_reg_pimpl(Info, Ctx) ->
    Tlow = al_nth(0, Info),
    Pats = al_nth(2, Info),
    Rec = [Pats, al_nth(5, Info), al_nth(4, Info), al_nth(6, Info), al_nth(7, Info), al_nth(3, Info)],
    Old = xa_avl_get(("pp:" ++ Tlow), Ctx),
    Ctx1 = xa_avl_put(
        ("pp:" ++ Tlow),
        al_cons(Rec, case (Old =:= nil orelse Old =:= []) of
            true -> nil;
            false -> al_cdr(Old)
        end),
        Ctx
    ),
    P0 = al_car(Pats),
    case (al_null(al_cdr(Pats)) andalso (al_car(P0) =:= k) andalso al_truthy(al_nth(7, Info))) of
        true ->
            xa_avl_put(
                ("p:" ++ xa_tr_k2(Tlow, al_nth(1, P0))),
                [al_nth(5, Info), al_cdr(al_cdr(P0)), al_car(al_nth(3, Info)), al_nth(4, Info), al_nth(6, Info)],
                Ctx1
            );
        false -> Ctx1
    end.

%% Wave-T15 impls noted for the supertrait check.
xa_trmp_notes(Ctx) ->
    H = xa_avl_get(" ?mpimpls", Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end.

%% Records the in-scope constraints of each inherited default method (`dc:<helper>`), which Section 2.6 step 3
%% resolves its still-undetermined trait calls against.
xa_trmp_note_dc(Ds, Cl, Ctx) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Ctx;
        false ->
            Nm = xa_tr_def_name(al_car(Ds)),
            xa_trmp_note_dc(
                al_cdr(Ds),
                Cl,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Ctx;
                    false -> xa_avl_put(("dc:" ++ Nm), Cl, Ctx)
                end
            )
    end.

%% Closed constraint set of an impl: its own trait application, the unary bounds of its variables, and the
%% supertrait closure of both, as `((trait-low . args) ...)`.
xa_trmp_cons_of(Self, Ivars, Ctx) ->
    xa_trmp_close_cons(al_cons(Self, xa_trmp_unary_cons(Ivars, nil)), Ctx).

%% Constraints `(trait-low var)` of `((var Trait ...) ...)` bound declarations.
xa_trmp_unary_cons(Cps, Acc) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_unary_cons(al_cdr(Cps), xa_trmp_unary_cons_1(al_car(al_car(Cps)), al_cdr(al_car(Cps)), Acc))
    end.

%% Pushes `(trait-low var)` for each trait of one variable's bound list.
xa_trmp_unary_cons_1(V, Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false -> xa_trmp_unary_cons_1(V, al_cdr(Ts), al_cons([string:lowercase(al_car(Ts)), al_sym(V)], Acc))
    end.

%% Supertrait closure of a constraint list through the index maps, each constraint kept once and the walk
%% bounded by `xa-tr-super-cap`.
xa_trmp_close_cons(Cs, Ctx) ->
    xa_trmp_close_loop(Cs, Ctx, nil, nil, 0).

%% Work-list walk of `xa-trmp-close-cons`.
xa_trmp_close_loop(Work, Ctx, Seen, Acc, N) ->
    case ((Work =:= nil orelse Work =:= []) orelse (N > xa_tr_super_cap())) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_sb_has_p(xa_trmp_con_key(al_car(Work)), Seen)) of
            true -> xa_trmp_close_loop(al_cdr(Work), Ctx, Seen, Acc, (N + 1));
            false -> C = al_car(Work),
            R = xa_trmp_trec(al_car(C), Ctx),
            More = case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_trmp_super_insts(xa_trmp_trec_smaps(R), al_cdr(C), nil)
            end,
            xa_trmp_close_loop(
                xa_append_fast(al_cdr(Work), More),
                Ctx,
                xa_avl_put(xa_trmp_con_key(C), true, Seen),
                al_cons(C, Acc),
                (N + 1)
            )
        end
    end.

%% Key of one constraint: its trait and the structural keys of its arguments.
xa_trmp_con_key(C) ->
    xa_tr_k2(al_car(C), format_sexp(xa_trmp_keys(al_cdr(C), nil))).

%% The supertrait constraints one constraint's arguments induce through a trait's index maps.
xa_trmp_super_insts(Sm, Args, Acc) ->
    case (Sm =:= nil orelse Sm =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_trmp_super_insts(
                al_cdr(Sm),
                Args,
                al_cons(al_cons(al_car(al_car(Sm)), xa_trmp_pick(Args, al_cdr(al_car(Sm)), nil)), Acc)
            )
    end.

%% Checks the supertrait obligations of every Wave-T15 impl the unit lowered, once the whole top level is lowered.
xa_trmp_chk_supers(Notes, Ctx) ->
    case (Notes =:= nil orelse Notes =:= []) of
        true -> true;
        false ->
            Info = al_car(Notes),
            Trec = xa_trmp_trec(al_nth(0, Info), Ctx),
            _C = xa_trmp_chk_super_list(xa_trmp_trec_smaps(Trec), Info, Ctx),
            _B = xa_trmp_chk_assoc_bounds(xa_trmp_trec_assocs(Trec), Info, Ctx),
            xa_trmp_chk_supers(al_cdr(Notes), Ctx)
    end.

%% Section 3.3 item 5: the type an impl binds each associated type to implements every bound the trait declares
%% on it (a bare impl variable through the impl's own constraints), checked once every impl is registered.
xa_trmp_chk_assoc_bounds(Assocs, Info, Ctx) ->
    case al_null((is_list(Assocs) andalso Assocs =/= [])) of
        true -> true;
        false ->
            A = al_car(Assocs),
            B = xa_trat_bind_of_base(al_car(A), al_nth(6, Info)),
            Bad = case (B =:= nil orelse B =:= []) of
                true -> nil;
                false -> xa_trmp_first_unmet(al_nth(2, A), B, al_nth(5, Info), Ctx)
            end,
            case (Bad =:= nil orelse Bad =:= []) of
                true -> xa_trmp_chk_assoc_bounds(al_cdr(Assocs), Info, Ctx);
                false -> error(("Impl error: associated type " ++ (al_nth(1, A) ++ (" of impl of trait " ++ (al_nth(1, Info) ++ (" for " ++ (al_nth(4, Info) ++ (" is bound to " ++ (xa_tr_ty_show(B) ++ (", which does not implement its bound " ++ xa_tr_trait_disp(Bad, Ctx)))))))))))
            end
    end.

%% The first trait of `trs` the type `ty` is not known to implement under the impl constraints `cps`, or nil.
xa_trmp_first_unmet(Trs, Ty, Cps, Ctx) ->
    case al_null((is_list(Trs) andalso Trs =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_trmp_entail_ty([al_car(Trs)], Ty, Cps, Ctx)) of
            true -> xa_trmp_first_unmet(al_cdr(Trs), Ty, Cps, Ctx);
            false -> al_car(Trs)
        end
    end.

%% Supertrait obligation of one Wave-T15 impl: a concrete impl needs a real impl of the required tuple (element
%% constraints of a matching parameterized impl included); a parameterized impl needs an impl whose own element
%% constraints its bounds entail (Section 2.4, mirroring `xa-tr-psuper-ok-p`).
xa_trmp_super_ok_p(Slow, Req, Info, Ctx) ->
    case al_null(al_nth(5, Info)) of
        true -> xa_trmp_has_impl_p(Slow, Req, Ctx, 0);
        false -> case (al_truthy(xa_trmp_closed_tuple_p(Req)) andalso
            al_truthy(xa_sb_has_p(("i:" ++ xa_tr_k2(Slow, xa_trmp_tuple_ident(Req))), Ctx))) of
            true -> true;
            false -> Pm = xa_trmp_match_pimpl(Req, xa_trmp_pp_of(Slow, Ctx)),
            case al_truthy(Pm) of
                true ->
                    xa_trmp_entail_pcps(al_nth(1, al_car(Pm)), al_cdr(Pm), al_nth(5, Info), Ctx);
                false -> nil
            end
        end
    end.

%% Tests that every element constraint `(var trait ...)` of a matched parameterized impl holds for the type its
%% variable is bound to, under the requiring impl's own constraints `cps`.
xa_trmp_entail_pcps(Scps, Env, Cps, Ctx) ->
    case al_null((is_list(Scps) andalso Scps =/= [])) of
        true -> true;
        false -> case al_truthy(xa_trmp_entail_ty(al_cdr(al_car(Scps)), al_cdr(xa_avl_get(al_car(al_car(Scps)), Env)), Cps, Ctx)) of
            true -> xa_trmp_entail_pcps(al_cdr(Scps), Env, Cps, Ctx);
            false -> nil
        end
    end.

%% Tests that a type implements every trait of `need`: an impl variable through the bounds `cps` declares for it
%% (supertrait closure included), a closed type through a real impl; any other open type entails nothing.
xa_trmp_entail_ty(Need, Ty, Cps, Ctx) ->
    Nm = case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> string:lowercase(al_str(Ty));
        false -> nil
    end,
    case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> case (al_truthy(Nm) andalso al_truthy(xa_tr_cp_assoc(Nm, Cps))) of
            true -> xa_tr_entail_one(Need, Ty, Cps, Ctx);
            false -> case al_truthy(xa_trmp_mentions_cps_p(Ty, Cps)) of
                true -> nil;
                false -> xa_tr_has_traits_p(Need, Ty, Ctx, 0)
            end
        end
    end.

%% Tests whether a type mentions a variable some constraint entry of `cps` declares.
xa_trmp_mentions_cps_p(Ty, Cps) ->
    case al_null((is_list(Cps) andalso Cps =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_trmp_ty_mentions_p([Ty], al_car(al_car(Cps)))) of
            true -> true;
            false -> xa_trmp_mentions_cps_p(Ty, al_cdr(Cps))
        end
    end.

%% Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of types.
xa_trmp_ty_mentions_p(Stk, Nm) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case is_atom(al_car(Stk)) of
            true -> case (al_truthy(al_car(Stk)) andalso (string:lowercase(al_str(al_car(Stk))) =:= Nm)) of
                true -> true;
                false -> xa_trmp_ty_mentions_p(al_cdr(Stk), Nm)
            end;
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_trmp_ty_mentions_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Nm);
                false -> xa_trmp_ty_mentions_p(al_cdr(Stk), Nm)
            end
        end
    end.

%% Fails closed when one Wave-T15 impl's target tuple lacks an impl of one of its trait's direct supertraits.
xa_trmp_chk_super_list(Sm, Info, Ctx) ->
    case (Sm =:= nil orelse Sm =:= []) of
        true -> true;
        false ->
            Slow = al_car(al_car(Sm)),
            Req = xa_trmp_pick(al_nth(3, Info), al_cdr(al_car(Sm)), nil),
            Srec = xa_trmp_trec(Slow, Ctx),
            Ok = case (Srec =:= nil orelse Srec =:= []) of
                true -> nil;
                false -> case al_truthy(xa_trmp_mp_trec_p(Srec)) of
                    true -> xa_trmp_super_ok_p(Slow, Req, Info, Ctx);
                    false -> case al_null(al_nth(5, Info)) of
                        true -> xa_tr_has_any_impl_p(Slow, al_car(Req), Ctx);
                        false -> xa_tr_psuper_ok_p(Slow, al_car(Req), al_nth(5, Info), Ctx)
                    end
                end
            end,
            case al_truthy(Ok) of
                true -> xa_trmp_chk_super_list(al_cdr(Sm), Info, Ctx);
                false ->
                    error(("Impl error: " ++ (case al_null(al_cdr(Req)) of
    true -> "type ";
    false -> "types "
end ++ (case al_null(al_cdr(Req)) of
    true -> xa_tr_ty_show(al_car(Req));
    false -> xa_trmp_tuple_show(Req)
end ++ (" must implement supertrait " ++ (xa_tr_trait_disp(Slow, Ctx) ++ (" required by " ++ al_nth(1, Info))))))))
            end
    end.

%% Parameterized impl records of a Wave-T15 trait, `((patterns ivars tydisp binds comp targets) ...)`.
xa_trmp_pp_of(Tlow, Ctx) ->
    H = xa_avl_get(("pp:" ++ Tlow), Ctx),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end.

%% Tests whether every type of a tuple has a canonical identity (no unknown position).
xa_trmp_closed_tuple_p(Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case al_null(xa_tr_ty_ident(al_car(Tys))) of
            true -> nil;
            false -> xa_trmp_closed_tuple_p(al_cdr(Tys))
        end
    end.

%% Matches a pattern tuple against a type tuple, returning the AVL binding of the impl variables or `'fail`.
xa_trmp_pats_match(Pats, Tys, Env) ->
    case ((Pats =:= nil orelse Pats =:= []) andalso (Tys =:= nil orelse Tys =:= [])) of
        true -> Env;
        false -> case ((Pats =:= nil orelse Pats =:= []) orelse al_null((is_list(Tys) andalso Tys =/= []))) of
            true -> fail;
            false -> P = al_car(Pats),
            Ty = al_car(Tys),
            Env1 = case (Ty =:= nil orelse Ty =:= []) of
                true -> fail;
                false -> case (al_car(P) =:= v) of
                    true -> xa_avl_put(al_nth(1, P), Ty, Env);
                    false -> case (al_car(P) =:= c) of
                        true -> case (xa_tr_ty_key(al_nth(1, P)) =:= xa_tr_ty_key(Ty)) of
                            true -> Env;
                            false -> fail
                        end;
                        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                            al_truthy(xa_proper_list_p(Ty)) andalso
                            (xa_tr_ty_head(Ty) =:= al_nth(1, P)) andalso
                            (xa_list_len(al_cdr(Ty)) =:= xa_list_len(al_cdr(al_cdr(P))))) of
                            true -> xa_trmp_zip_avl(al_cdr(al_cdr(P)), al_cdr(Ty), Env);
                            false -> fail
                        end
                    end
                end
            end,
            case (Env1 =:= fail) of
                true -> fail;
                false -> xa_trmp_pats_match(al_cdr(Pats), al_cdr(Tys), Env1)
            end
        end
    end.

%% The unique parameterized impl of a trait whose patterns match a tuple, as `(record . env)`, or nil.
xa_trmp_match_pimpl(Tys, Pps) ->
    case (Pps =:= nil orelse Pps =:= []) of
        true -> nil;
        false ->
            Env = xa_trmp_pats_match(al_car(al_car(Pps)), Tys, nil),
            case (Env =:= fail) of
                true -> xa_trmp_match_pimpl(Tys, al_cdr(Pps));
                false -> al_cons(al_car(Pps), Env)
            end
    end.

%% Wildcard marker an expected type carries for a callee type variable it cannot fix (`" ?want"` hygiene).
xa_trmp_wild() ->
    '__xat_w'.

%% Expected type of the expression being rewritten, or nil.
xa_trmp_want_get(Tps) ->
    H = xa_avl_get(" ?want", Tps),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end.

%% The mode map with `w` as the expected type (unchanged when both are nil, so want-free code pays nothing).
xa_trmp_want_put(Tps, W) ->
    case ((W =:= nil orelse W =:= []) andalso al_null(xa_trmp_want_get(Tps))) of
        true -> Tps;
        false -> xa_avl_put(" ?want", W, Tps)
    end.

%% The mode map with the expected type cleared.
xa_trmp_want_clear(Tps) ->
    xa_trmp_want_put(Tps, nil).

%% Replaces every callee type variable of `tpset` still free in an expected type by the wildcard, so a caller
%% variable can never be captured by a callee parameter of the same name.
xa_trmp_want_hyg(Ty, Tpset) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> case al_truthy(xa_sb_has_p(string:lowercase(al_str(Ty)), Tpset)) of
                true -> xa_trmp_wild();
                false -> Ty
            end;
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> al_cons(xa_trmp_want_hyg1(al_car(Ty), Tpset), xa_trmp_want_hyg1(al_cdr(Ty), Tpset));
                false -> Ty
            end
        end
    end.

%% Indirection keeping `xa-trmp-want-hyg` free of non-tail direct self-recursion.
xa_trmp_want_hyg1(Ty, Tpset) ->
    xa_trmp_want_hyg(Ty, Tpset).

%% Tests whether an inferred or expected type is imprecise and binds nothing: unknown, `any`, the wildcard, or a
%% bare container name.
xa_trmp_wild_p(Ty) ->
    case (Ty =:= nil orelse Ty =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Ty =:= 0) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case is_atom(Ty) of
                        true ->
                            xa_str_in(string:lowercase(al_str(Ty)), "any", "__xat_w", "map", "vec", "list", "pvec");
                        false -> nil
                    end
            end
    end.

%% Declared parameter types of a `((x T) ...)` / `(x ...)` binder list, nil for an untyped one.
xa_trmp_ptys(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_trmp_ptys(
                al_cdr(Ps),
                al_cons(case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
                    true -> al_nth(1, al_car(Ps));
                    false -> nil
                end, Acc)
            )
    end.

%% Expected types of the arguments of a constructor under the expected type `w` of the whole call (Section 2.6
%% table): `cons` / `list` / `vec` / `values` / `map` / `?` and struct or ADT constructors; nil when none.
xa_trmp_want_ctor(Hn0, N, W0, Ctx) ->
    Hn = xa_bi_name(Hn0),
    W = xa_trmp_unopt(W0),
    Wh = case ((is_list(W) andalso W =/= []) andalso is_atom(al_car(W))) of
        true -> string:lowercase(al_str(al_car(W)));
        false -> nil
    end,
    Wa = case (is_list(W) andalso W =/= []) of
        true -> al_cdr(W);
        false -> nil
    end,
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> case (Hn =:= "cons") of
            true -> case (Wh =:= "pair") of
                true -> [al_nth(0, Wa), xa_nth_safe(1, Wa)];
                false -> case (Wh =:= "list") of
                    true -> [al_car(Wa), W];
                    false -> nil
                end
            end;
            false -> case al_truthy(xa_str_in(Hn, "list", "vec")) of
                true -> case al_truthy(xa_str_in(Wh, "list", "vec", "pvec")) of
                    true -> xa_trmp_repeat(al_car(Wa), N, nil);
                    false -> case (Wh =:= "tuple") of
                        true -> Wa;
                        false -> nil
                    end
                end;
                false -> case (Hn =:= "values") of
                    true -> case (Wh =:= "values") of
                        true -> Wa;
                        false -> nil
                    end;
                    false -> case (Hn =:= "map") of
                        true -> case (Wh =:= "map") of
                            true -> xa_trmp_map_wants(xa_nth_safe(1, Wa), N, 0, nil);
                            false -> nil
                        end;
                        false -> case (Hn =:= "map-put") of
                            true -> case (Wh =:= "map") of
                                true -> [W, nil, xa_nth_safe(1, Wa)];
                                false -> nil
                            end;
                            false -> xa_trmp_want_fields(Hn0, W, Ctx)
                        end
                    end
                end
            end
        end
    end.

%% `n` copies of one expected type.
xa_trmp_repeat(X, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_trmp_repeat(X, (N - 1), al_cons(X, Acc))
    end.

%% Expected types of a `(map k v ...)` literal's arguments: nothing for each key, `v` for each value.
xa_trmp_map_wants(V, N, I, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_trmp_map_wants(
                V,
                N,
                (I + 1),
                al_cons(case ((I - (2 * al_div(I, 2))) =:= 1) of
                    true -> V;
                    false -> nil
                end, Acc)
            )
    end.

%% Expected types of the arguments of a struct constructor `make-T` or ADT variant: the declared field types,
%% with the owner's type parameters bound from the expected type and any other left as the wildcard.
xa_trmp_want_fields(Hn, W, Ctx) ->
    H = case xa_avl_get(("mkf:" ++ Hn), Ctx) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_avl_get(("vf:" ++ Hn), Ctx)
    end,
    case ((H =:= nil orelse H =:= []) orelse al_null(xa_trmp_want_owner_p(al_car(al_cdr(H)), W))) of
        true -> nil;
        false ->
            Tvs = al_car(al_cdr(al_cdr(H))),
            Env = xa_trmp_zip_avl(
                Tvs,
                case (is_list(W) andalso W =/= []) of
                    true -> al_cdr(W);
                    false -> nil
                end,
                nil
            ),
            xa_trmp_want_hyg_list(al_cdr(al_cdr(al_cdr(H))), Env, xa_str_list_to_avl(Tvs, nil), nil)
    end.

%% Tests whether an expected type names the type a constructor builds (its head or bare name), so an unrelated
%% expected type (a union, another struct) never lends the constructor its arguments.
xa_trmp_want_owner_p(Owner, W) ->
    Wh = case (is_atom(W) andalso (not (W =:= nil orelse W =:= []))) of
        true -> W;
        false -> case ((is_list(W) andalso W =/= []) andalso is_atom(al_car(W)) andalso (not al_null(al_car(W)))) of
            true -> al_car(W);
            false -> nil
        end
    end,
    case al_truthy(Wh) of true -> (string:lowercase(al_str(Wh)) =:= Owner); false -> nil end.

%% The payload type of an optional `(? T)` expected type; any other type unchanged.
xa_trmp_unopt(W) ->
    case ((is_list(W) andalso W =/= []) andalso
        is_atom(al_car(W)) andalso
        (al_str(al_car(W)) =:= "?") andalso
        al_pairp(al_cdr(W))) of
        true -> al_nth(1, W);
        false -> W
    end.

%% Instantiates and sanitizes each declared field type of `xa-trmp-want-fields`.
xa_trmp_want_hyg_list(Tys, Env, Tpset, Acc) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_trmp_want_hyg_list(
                al_cdr(Tys),
                Env,
                Tpset,
                al_cons(xa_trmp_want_hyg(xa_tr_subst_env(al_car(Tys), Env), Tpset), Acc)
            )
    end.

%% Records the ordered field types of a struct constructor or ADT variant (`mkf:` / `vf:`) for constructor wants.
xa_trmp_note_fields(Key, Owner, Tvs, Fields, Ctx) ->
    xa_avl_put(
        Key,
        [Owner | al_cons(Tvs, xa_trmp_field_tys(Fields, Tvs, (al_sub(Key, 0, 3) =:= "vf:"), Ctx, nil))],
        Ctx
    ).

%% Declared types of `(f T)` field entries, after alias expansion; nil for an untyped field. An ADT variant (`adt`)
%% may also list positional types.
xa_trmp_field_tys(Fs, Tvs, Adt, Ctx, Acc) ->
    case al_null((is_list(Fs) andalso Fs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            xa_trmp_field_tys(
                al_cdr(Fs),
                Tvs,
                Adt,
                Ctx,
                al_cons(case ((is_list(F) andalso F =/= []) andalso
                    al_pairp(al_cdr(F)) andalso
                    ((Adt =:= nil orelse Adt =:= []) orelse al_null(xa_trmp_field_ty_head_p(al_car(F), Ctx)))) of
                    true -> xa_tr_exp_ty(xa_nt_strip_marker(al_nth(1, F)), Tvs, Ctx);
                    false -> case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F))) of
                        true -> xa_tr_exp_ty(F, Tvs, Ctx);
                        false -> case (al_truthy(Adt) andalso
                            is_atom(F) andalso
                            (not (F =:= nil orelse F =:= [])) andalso
                            (al_truthy(xa_prim_type_name_p(string:lowercase(al_str(F)))) orelse
                                al_truthy(xa_str_in_list_p(string:lowercase(al_str(F)), Tvs)) orelse
                                al_truthy(xa_sb_has_p(("ty:" ++ string:lowercase(al_str(F))), Ctx)))) of
                            true -> xa_tr_exp_ty(F, Tvs, Ctx);
                            false -> nil
                        end
                    end
                end, Acc)
            )
    end.

%% Tests whether the head of a field entry names a type constructor, so `(list i64)` is a positional ADT field type
%% rather than a field named `list`.
xa_trmp_field_ty_head_p(H, Ctx) ->
    case is_atom(H) of
        true ->
            case (not (H =:= nil orelse H =:= [])) of
                true ->
                    case xa_builtin_type_ctor_p(string:lowercase(al_str(H))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_sb_has_p(("ty:" ++ string:lowercase(al_str(H))), Ctx)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Rewrites call arguments left to right, giving argument `i` the expected type of declared type `i` instantiated
%% with the bindings the earlier arguments gave the callee's type variables `tpset` (best effort, never failing);
%% returns `(arguments types state)` like `xa-tr-rw-args`.
xa_trmp_rw_args_w(Xs, Dts, Tpset, Ienv, Env, Tps, Ctx, St, Acc, Tacc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> [lists:reverse(Acc), lists:reverse(Tacc), St];
        false ->
            Dt = case (is_list(Dts) andalso Dts =/= []) of
                true -> al_car(Dts);
                false -> nil
            end,
            W = case (Dt =:= nil orelse Dt =:= []) of
                true -> nil;
                false -> xa_tr_subst_env(xa_trmp_want_hyg_unbound(Dt, Tpset, Ienv), Ienv)
            end,
            R = xa_tr_rw_expr(al_car(Xs), Env, xa_trmp_want_put(Tps, W), Ctx, St),
            Ienv1 = case ((Dt =:= nil orelse Dt =:= []) orelse (Tpset =:= nil orelse Tpset =:= [])) of
                true -> Ienv;
                false -> xa_tr_unify(Dt, al_nth(1, R), Tpset, Ienv)
            end,
            xa_trmp_rw_args_w(
                al_cdr(Xs),
                case (is_list(Dts) andalso Dts =/= []) of
                    true -> al_cdr(Dts);
                    false -> nil
                end,
                Tpset,
                Ienv1,
                Env,
                Tps,
                Ctx,
                al_nth(2, R),
                al_cons(al_nth(0, R), Acc),
                al_cons(al_nth(1, R), Tacc)
            )
    end.

%% Replaces each callee type variable of `tpset` that `ienv` does not bind yet by the wildcard, before the
%% bound ones are substituted, so a caller variable sharing a callee parameter's name is never wildcarded.
xa_trmp_want_hyg_unbound(Ty, Tpset, Ienv) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> Nm = string:lowercase(al_str(Ty)),
            case (al_truthy(xa_sb_has_p(Nm, Tpset)) andalso al_null(xa_avl_get(Nm, Ienv))) of
                true -> xa_trmp_wild();
                false -> Ty
            end;
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> al_cons(xa_trmp_want_hyg_unbound1(al_car(Ty), Tpset, Ienv), xa_trmp_want_hyg_unbound1(al_cdr(Ty), Tpset, Ienv));
                false -> Ty
            end
        end
    end.

%% Indirection keeping `xa-trmp-want-hyg-unbound` free of non-tail direct self-recursion.
xa_trmp_want_hyg_unbound1(Ty, Tpset, Ienv) ->
    xa_trmp_want_hyg_unbound(Ty, Tpset, Ienv).

%% Rewrites the arguments of one call with the expected types its callee gives them: an ordinary or plain generic
%% function's declared parameters, a trait method's parameters over the trait's type parameters, a constrained
%% generic's parameters, or a constructor's components under the call's own expected type.
xa_trmp_rw_call_args(Hn, Xs, Env, Tps, Ctx, St) ->
    Tc = xa_trmp_want_clear(Tps),
    W = xa_trmp_want_get(Tps),
    Fh = case al_truthy(xa_tr_env_has_p(Hn, Env)) of
        true -> nil;
        false -> xa_avl_get(("f:" ++ Hn), Ctx)
    end,
    Mh = case (al_truthy(Fh) orelse al_truthy(xa_tr_env_has_p(Hn, Env))) of
        true -> nil;
        false -> xa_avl_get(("m:" ++ Hn), Ctx)
    end,
    Gh = case (al_truthy(Fh) orelse al_truthy(Mh) orelse al_truthy(xa_tr_env_has_p(Hn, Env))) of
        true -> nil;
        false -> xa_avl_get(("g:" ++ Hn), Ctx)
    end,
    case al_truthy(xa_tr_env_has_p(Hn, Env)) of
        true -> xa_tr_rw_args(Xs, Env, Tc, Ctx, St, nil, nil);
        false -> case (al_truthy(xa_sb_has_p(("mkf:" ++ Hn), Ctx)) orelse al_truthy(xa_sb_has_p(("vf:" ++ Hn), Ctx))) of
            true -> xa_trmp_rw_args_w(
                Xs,
                xa_trmp_want_fields(Hn, xa_trmp_unopt(W), Ctx),
                nil,
                nil,
                Env,
                Tc,
                Ctx,
                St,
                nil,
                nil
            );
            false -> case al_truthy(Fh) of
                true -> xa_trmp_rw_args_w(
                    Xs,
                    xa_trmp_ptys(al_nth(0, al_cdr(Fh)), nil),
                    al_nth(2, al_cdr(Fh)),
                    nil,
                    Env,
                    Tc,
                    Ctx,
                    St,
                    nil,
                    nil
                );
                false -> case al_truthy(Mh) of
                    true -> Trec = xa_trmp_trec(al_cdr(Mh), Ctx),
                    Mrec = xa_tr_find_method(al_nth(2, Trec), Hn),
                    xa_trmp_rw_args_w(
                        Xs,
                        xa_trmp_pair_tys(al_nth(2, Mrec), nil),
                        xa_str_list_to_avl(xa_trmp_trec_tps(Trec), nil),
                        nil,
                        Env,
                        Tc,
                        Ctx,
                        St,
                        nil,
                        nil
                    );
                    false -> case al_truthy(Gh) of
                        true -> xa_trmp_rw_args_w(
                            Xs,
                            xa_trmp_ptys(al_nth(2, al_cdr(Gh)), nil),
                            al_nth(9, al_cdr(Gh)),
                            nil,
                            Env,
                            Tc,
                            Ctx,
                            St,
                            nil,
                            nil
                        );
                        false -> xa_trmp_rw_args_w(
                            Xs,
                            xa_trmp_want_ctor(Hn, xa_list_len(Xs), W, Ctx),
                            nil,
                            nil,
                            Env,
                            Tc,
                            Ctx,
                            St,
                            nil,
                            nil
                        )
                    end
                end
            end
        end
    end.

%% Declared types of a trait method's `(name . type)` parameter pairs.
xa_trmp_pair_tys(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_pair_tys(al_cdr(Ps), al_cons(al_cdr(al_car(Ps)), Acc))
    end.

%% Matches a declared type over the parameter set `tpset` against an inferred type. Unlike `xa-tr-unify` it fails
%% (returning `'fail`) on a constructor mismatch, an arity mismatch or a second binding of one parameter to a
%% different type key; imprecise inferred types are wildcards, and projections are skipped (matched last by the
%% caller once their arguments are bound). Returns the extended AVL environment.
xa_trmp_match(Pat, Ty, Tpset, Env, Ctx) ->
    xa_trmp_match_loop([al_cons(Pat, Ty)], Tpset, Env, Ctx).

%% Explicit-stack loop of `xa-trmp-match` over `(pattern . type)` pairs.
xa_trmp_match_loop(Stk, Tpset, Env, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Env;
        false ->
            Pat = al_car(al_car(Stk)),
            Ty = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            case ((Pat =:= nil orelse Pat =:= []) orelse al_truthy(xa_trmp_wild_p(Ty))) of
                true -> xa_trmp_match_loop(Rem, Tpset, Env, Ctx);
                false -> case (is_number(Pat) andalso (Pat =:= Ty)) of
                    true -> xa_trmp_match_loop(Rem, Tpset, Env, Ctx);
                    false -> case ((is_list(Pat) andalso Pat =/= []) andalso al_truthy(xa_trat_proj_p(Pat, Ctx))) of
                        true -> xa_trmp_match_loop(Rem, Tpset, Env, Ctx);
                        false -> case al_truthy(xa_tref_effarg_p(Pat)) of
                            true -> xa_trmp_match_loop(Rem, Tpset, Env, Ctx);
                            false -> case is_atom(Pat) of
                                true -> xa_trmp_match_sym(Pat, Ty, Rem, Tpset, Env, Ctx);
                                false -> case al_truthy(xa_tr_struct_ref_p(Pat)) of
                                    true -> xa_trmp_match_loop(al_cons(al_cons(al_nth(1, Pat), Ty), Rem), Tpset, Env, Ctx);
                                    false -> case (al_truthy(xa_rec_type_p(Pat)) andalso al_truthy(xa_rec_type_p(Ty))) of
                                        true -> Prs = xa_trmp_rec_pairs(Pat, Ty, true),
                                        case (Prs =:= fail) of
                                            true -> fail;
                                            false -> xa_trmp_match_loop(xa_tr_rev_onto(Prs, Rem), Tpset, Env, Ctx)
                                        end;
                                        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                                            (is_list(Ty) andalso Ty =/= []) andalso
                                            al_truthy(xa_proper_list_p(Pat)) andalso
                                            al_truthy(xa_proper_list_p(Ty)) andalso
                                            (xa_tr_ty_head(Pat) =:= xa_tr_ty_head(Ty)) andalso
                                            (xa_list_len(Pat) =:= xa_list_len(Ty))) of
                                            true -> xa_trmp_match_loop(xa_trmp_zip_pairs(al_cdr(Pat), al_cdr(Ty), Rem), Tpset, Env, Ctx);
                                            false -> fail
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% One symbol position of the checked matcher: binds or checks a parameter, or compares a concrete name.
xa_trmp_match_sym(Pat, Ty, Rem, Tpset, Env, Ctx) ->
    S = string:lowercase(al_str(Pat)),
    H = case al_truthy(xa_sb_has_p(S, Tpset)) of
        true -> xa_avl_get(S, Env);
        false -> nil
    end,
    case (al_truthy(xa_sb_has_p(S, Tpset)) andalso (H =:= nil orelse H =:= [])) of
        true -> xa_trmp_match_loop(Rem, Tpset, xa_avl_put(S, Ty, Env), Ctx);
        false -> case al_truthy(xa_sb_has_p(S, Tpset)) of
            true -> case (al_truthy(xa_trmp_wild_p(al_cdr(H))) orelse (xa_tr_ty_key(al_cdr(H)) =:= xa_tr_ty_key(Ty))) of
                true ->
                    xa_trmp_match_loop(
                        Rem,
                        Tpset,
                        case al_truthy(xa_trmp_wild_p(al_cdr(H))) of
                            true -> xa_avl_put(S, Ty, Env);
                            false -> Env
                        end,
                        Ctx
                    );
                false -> fail
            end;
            false -> case (S =:= xa_tr_ty_key(Ty)) of
                true -> xa_trmp_match_loop(Rem, Tpset, Env, Ctx);
                false -> case (S =:= "any") of
                    true -> xa_trmp_match_loop(Rem, Tpset, Env, Ctx);
                    false -> fail
                end
            end
        end
    end.

%% Pushes the position-wise `(pattern . type)` pairs of two argument lists onto the stack.
xa_trmp_zip_pairs(Ps, Ts, Rem) ->
    case (al_null((is_list(Ps) andalso Ps =/= [])) orelse al_null((is_list(Ts) andalso Ts =/= []))) of
        true -> Rem;
        false -> xa_trmp_zip_pairs(al_cdr(Ps), al_cdr(Ts), al_cons(al_cons(al_car(Ps), al_car(Ts)), Rem))
    end.

%% Structural records are order-insensitive: the `(pattern-field-type . field-type)` pairs of two record types
%% aligned by key label. With `strict` (the checked matcher) it is `'fail` on a different head, a required pattern
%% field the type lacks, or a closed pattern the type has extra fields for; otherwise only shared labels pair.
xa_trmp_rec_pairs(Pat, Ty, Strict) ->
    Pp = xa_rec_parse(Pat),
    Tfs = xa_rec_p_fields(xa_rec_parse(Ty)),
    R = xa_trmp_rec_pairs_loop(xa_rec_p_fields(Pp), Tfs, Strict, 0, nil),
    case (Strict =:= nil orelse Strict =:= []) of
        true -> al_cdr(R);
        false -> case ((al_car(R) =:= fail) orelse al_null((xa_rec_head_name(Pat) =:= xa_rec_head_name(Ty)))) of
            true -> fail;
            false -> case (al_null(xa_rec_p_open(Pp)) andalso (al_car(R) < xa_list_len(Tfs))) of
                true -> fail;
                false -> al_cdr(R)
            end
        end
    end.

%% Walk of `xa-trmp-rec-pairs` over the pattern's fields, returning `(matched-count . pairs)` or `('fail . nil)`.
xa_trmp_rec_pairs_loop(Pfs, Tfs, Strict, N, Acc) ->
    case (Pfs =:= nil orelse Pfs =:= []) of
        true -> al_cons(N, lists:reverse(Acc));
        false ->
            F = xa_rec_field_of(Tfs, al_car(al_car(Pfs))),
            case (not (F =:= nil orelse F =:= [])) of
                true -> xa_trmp_rec_pairs_loop(
                    al_cdr(Pfs),
                    Tfs,
                    Strict,
                    (N + 1),
                    al_cons(al_cons(al_nth(2, al_car(Pfs)), al_nth(2, F)), Acc)
                );
                false -> case (al_truthy(Strict) andalso al_truthy(al_nth(1, al_car(Pfs)))) of
                    true -> [fail];
                    false -> xa_trmp_rec_pairs_loop(al_cdr(Pfs), Tfs, Strict, N, Acc)
                end
            end
    end.

%% Matches every argument of a call against its declared parameter type, failing at the first contradiction with
%% the Section 2.9 argument diagnostic; projection-typed parameters are checked afterwards.
xa_trmp_match_args(Ps, Tys, Tpset, Env, Mdisp, I, Ctx) ->
    case (al_null((is_list(Ps) andalso Ps =/= [])) orelse al_null((is_list(Tys) andalso Tys =/= []))) of
        true -> Env;
        false ->
            Env1 = xa_trmp_match(al_cdr(al_car(Ps)), al_car(Tys), Tpset, Env, Ctx),
            case (Env1 =:= fail) of
                true -> error(("Type error: argument " ++ (al_str((I + 1)) ++ (" of trait method " ++ (Mdisp ++ (" expects " ++ (xa_tr_ty_show(xa_tr_subst_env(al_cdr(al_car(Ps)), Env)) ++ (" but got " ++ xa_tr_ty_show(al_car(Tys))))))))));
                false -> xa_trmp_match_args(al_cdr(Ps), al_cdr(Tys), Tpset, Env1, Mdisp, (I + 1), Ctx)
            end
    end.

%% Step 2: binds still-unbound parameters from the expected type against the declared return type; a mismatch
%% binds nothing (the typechecker reports it).
xa_trmp_match_want(Ret, Want, Tpset, Env, Ctx) ->
    case ((Want =:= nil orelse Want =:= []) orelse (Ret =:= nil orelse Ret =:= [])) of
        true -> Env;
        false ->
            W = case (al_truthy(xa_trmp_opt_ty_p(Want)) andalso al_null(xa_trmp_opt_ty_p(Ret))) of
                true -> al_nth(1, Want);
                false -> Want
            end,
            Env1 = xa_trmp_match(Ret, W, Tpset, Env, Ctx),
            case (Env1 =:= fail) of
                true -> Env;
                false -> Env1
            end
    end.

%% Tests whether a type is a `(? T)` nullable type: its value position expects `T` (Section 2.6 table).
xa_trmp_opt_ty_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (al_str(al_car(Ty)) =:= "?") andalso
        al_pairp(al_cdr(Ty))).

%% Names of the parameters of `tps` that `env` leaves unbound or bound only to a wildcard, in order.
xa_trmp_unbound(Tps, Env, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(begin
            H = xa_avl_get(al_car(Tps), Env),
            case (H =:= nil orelse H =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_trmp_wild_p(al_cdr(H))
            end
        end) of
            true -> xa_trmp_unbound(al_cdr(Tps), Env, al_cons(al_car(Tps), Acc));
            false -> xa_trmp_unbound(al_cdr(Tps), Env, Acc)
        end
    end.

%% Step 3: the unique in-scope constraint (`" ?cons"`) of trait `tlow` whose already-known positions match the
%% call binds the remaining parameters; zero or several matches leave them unbound.
xa_trmp_scope_resolve(Tlow, Ttps, Env, Tps) ->
    H = xa_avl_get(" ?cons", Tps),
    case ((H =:= nil orelse H =:= []) orelse al_null(xa_trmp_unbound(Ttps, Env, nil))) of
        true -> Env;
        false ->
            Hits = xa_trmp_scope_hits(Tlow, Ttps, Env, al_cdr(H), nil),
            case ((is_list(Hits) andalso Hits =/= []) andalso al_null(al_cdr(Hits))) of
                true -> xa_trmp_zip_avl(Ttps, al_cdr(al_car(Hits)), Env);
                false -> Env
            end
    end.

%% Constraints of trait `tlow` whose arguments agree with every bound parameter (distinct by key).
xa_trmp_scope_hits(Tlow, Ttps, Env, Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false -> case ((al_car(al_car(Cs)) =:= Tlow) andalso
            al_truthy(xa_trmp_agree_p(Ttps, al_cdr(al_car(Cs)), Env)) andalso
            al_null(xa_trmp_con_in_p(al_car(Cs), Acc))) of
            true -> xa_trmp_scope_hits(Tlow, Ttps, Env, al_cdr(Cs), al_cons(al_car(Cs), Acc));
            false -> xa_trmp_scope_hits(Tlow, Ttps, Env, al_cdr(Cs), Acc)
        end
    end.

%% Tests whether a constraint (by key) is in a list.
xa_trmp_con_in_p(C, Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> case (xa_trmp_con_key(C) =:= xa_trmp_con_key(al_car(Cs))) of
            true -> true;
            false -> xa_trmp_con_in_p(C, al_cdr(Cs))
        end
    end.

%% Tests whether every parameter `env` binds agrees with the constraint argument in its position.
xa_trmp_agree_p(Ttps, Args, Env) ->
    case (Ttps =:= nil orelse Ttps =:= []) of
        true -> true;
        false -> case al_null((is_list(Args) andalso Args =/= [])) of
            true -> nil;
            false -> case al_truthy(begin
                H = xa_avl_get(al_car(Ttps), Env),
                case (H =:= nil orelse H =:= []) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xa_trmp_wild_p(al_cdr(H)) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                (xa_tr_ty_key(al_cdr(H)) =:= xa_tr_ty_key(al_car(Args)))
                        end
                end
            end) of
                true -> xa_trmp_agree_p(al_cdr(Ttps), al_cdr(Args), Env);
                false -> nil
            end
        end
    end.

%% Step 4: the bound tuple of the trait's parameters, or the determinacy diagnostic for the first unbound one.
xa_trmp_tuple_of(Ttps, Env, Tdisp, Mdisp) ->
    Ub = xa_trmp_unbound(Ttps, Env, nil),
    case (is_list(Ub) andalso Ub =/= []) of
        true -> error(("Type error: cannot determine type parameter " ++ (al_car(Ub) ++ (" of trait " ++ (Tdisp ++ (" at call to " ++ (Mdisp ++ "; annotate the expected result type")))))));
        false -> xa_trmp_env_vals(Ttps, Env, nil)
    end.

%% Values `env` binds for each name, in order.
xa_trmp_env_vals(Ns, Env, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_env_vals(al_cdr(Ns), Env, al_cons(al_cdr(xa_avl_get(al_car(Ns), Env)), Acc))
    end.

%% Name of the definition being rewritten (diagnostics), from the mode map.
xa_trmp_cur_fn(Tps) ->
    H = xa_avl_get(" ?fn", Tps),
    case (H =:= nil orelse H =:= []) of
        true -> "this definition";
        false -> al_cdr(H)
    end.

%% Tests whether a type tuple mentions a type variable of the definition being rewritten.
xa_trmp_tuple_open_p(Tys, Tps) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> nil;
        false -> case al_truthy(xa_tr_ty_open_p(al_car(Tys), Tps)) of
            true -> true;
            false -> xa_trmp_tuple_open_p(al_cdr(Tys), Tps)
        end
    end.

%% Display of a constraint `(Trait T ...)`.
xa_trmp_con_show(Tdisp, Tys) ->
    format_sexp(al_cons(al_sym(Tdisp), Tys)).

%% Entailment of an open constraint inside a template: an in-scope constraint with the same key, or a
%% parameterized impl whose patterns match it and whose element constraints are themselves entailed.
xa_trmp_chk_entailed(Tlow, Tdisp, Tys, Tps, Ctx) ->
    case al_truthy(xa_trmp_entailed_p(Tlow, Tys, Tps, Ctx, 0)) of
        true -> true;
        false -> error(("Type error: constraint " ++ (xa_trmp_con_show(Tdisp, Tys) ++ (" is not entailed in " ++ xa_trmp_cur_fn(Tps)))))
    end.

%% Tests whether a constraint `(tlow tys ...)` holds inside a template: in scope, closed and implemented, or
%% matched by a parameterized impl of a Wave-T15 trait whose element constraints hold in turn (bounded depth).
xa_trmp_entailed_p(Tlow, Tys, Tps, Ctx, D) ->
    H = xa_avl_get(" ?cons", Tps),
    Trec = xa_trmp_trec(Tlow, Ctx),
    case (D > xa_tr_depth_cap()) of
        true -> nil;
        false -> case (al_truthy(H) andalso al_truthy(xa_trmp_con_in_p(al_cons(Tlow, Tys), al_cdr(H)))) of
            true -> true;
            false -> case al_null(xa_trmp_tuple_open_p(Tys, Tps)) of
                true -> xa_trmp_has_impl_p(Tlow, Tys, Ctx, 0);
                false -> case ((Trec =:= nil orelse Trec =:= []) orelse al_null(xa_trmp_mp_trec_p(Trec))) of
                    true -> xa_trmp_entail_unary(Tlow, al_car(Tys), Tps, Ctx, (D + 1));
                    false -> Pm = xa_trmp_match_pimpl(Tys, xa_trmp_pp_of(Tlow, Ctx)),
                    case al_truthy(Pm) of
                        true ->
                            xa_trmp_entail_tcps(al_nth(1, al_car(Pm)), al_cdr(Pm), Tps, Ctx, (D + 1));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Each element constraint `(var trait ...)` of a matched parameterized impl, entailed at its bound type.
xa_trmp_entail_tcps(Cps, Env, Tps, Ctx, D) ->
    case al_null((is_list(Cps) andalso Cps =/= [])) of
        true -> true;
        false -> case al_truthy(xa_trmp_entail_traits(
            al_cdr(al_car(Cps)),
            al_cdr(xa_avl_get(al_car(al_car(Cps)), Env)),
            Tps,
            Ctx,
            D
        )) of
            true -> xa_trmp_entail_tcps(al_cdr(Cps), Env, Tps, Ctx, D);
            false -> nil
        end
    end.

%% Each trait of a list entailed for one type inside a template.
xa_trmp_entail_traits(Trs, Ty, Tps, Ctx, D) ->
    case al_null((is_list(Trs) andalso Trs =/= [])) of
        true -> true;
        false -> case al_truthy(xa_trmp_entailed_p1(string:lowercase(al_car(Trs)), [Ty], Tps, Ctx, D)) of
            true -> xa_trmp_entail_traits(al_cdr(Trs), Ty, Tps, Ctx, D);
            false -> nil
        end
    end.

%% Indirection keeping `xa-trmp-entailed-p` free of non-tail direct self-recursion.
xa_trmp_entailed_p1(Tlow, Tys, Tps, Ctx, D) ->
    xa_trmp_entailed_p(Tlow, Tys, Tps, Ctx, D).

%% Entailment of an open single-parameter (Wave-T11) constraint the scope does not list: the parameterized impl of
%% the type's constructor (`p:`), or a matching Wave-T15 parameterized impl, exists AND each of its element
%% constraints is entailed in turn at the type arguments it binds.
xa_trmp_entail_unary(Tlow, Ty, Tps, Ctx, D) ->
    Head = case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xa_proper_list_p(Ty))) of
        true -> xa_tr_ty_head(Ty);
        false -> nil
    end,
    Pr = case (Head =:= nil orelse Head =:= []) of
        true -> nil;
        false -> xa_avl_get(("p:" ++ xa_tr_k2(Tlow, Head)), Ctx)
    end,
    Pm = case (Pr =:= nil orelse Pr =:= []) of
        true -> xa_trmp_match_pimpl([Ty], xa_trmp_pp_of(Tlow, Ctx));
        false -> nil
    end,
    case (not (Pr =:= nil orelse Pr =:= [])) of
        true -> case (xa_list_len(al_nth(1, al_cdr(Pr))) =:= xa_list_len(al_cdr(Ty))) of
            true ->
                xa_trmp_entail_tcps(
                    al_nth(0, al_cdr(Pr)),
                    xa_trmp_zip_avl(al_nth(1, al_cdr(Pr)), al_cdr(Ty), nil),
                    Tps,
                    Ctx,
                    D
                );
            false -> nil
        end;
        false -> case (not (Pm =:= nil orelse Pm =:= [])) of
            true -> xa_trmp_entail_tcps(al_nth(1, al_car(Pm)), al_cdr(Pm), Tps, Ctx, D);
            false -> nil
        end
    end.

%% Checks the projection-typed parameters of a resolved call once every trait parameter is bound.
xa_trmp_chk_proj_args(Ps, Tys, Env, Tps, Ctx, Mdisp, I) ->
    case (al_null((is_list(Ps) andalso Ps =/= [])) orelse al_null((is_list(Tys) andalso Tys =/= []))) of
        true -> true;
        false ->
            Dt = al_cdr(al_car(Ps)),
            Want = case al_truthy(xa_trat_has_proj_p(Dt, Ctx)) of
                true -> xa_trat_fix_ty(xa_tr_subst_env(Dt, Env), Tps, Ctx);
                false -> nil
            end,
            Got = al_car(Tys),
            case (al_truthy(Want) andalso
                al_null(xa_trat_has_proj_p(Want, Ctx)) andalso
                al_null(xa_trmp_wild_p(Got)) andalso
                al_null((xa_tr_ty_key(Want) =:= xa_tr_ty_key(Got)))) of
                true -> error(("Type error: argument " ++ (al_str((I + 1)) ++ (" of trait method " ++ (Mdisp ++ (" expects " ++ (xa_tr_ty_show(Want) ++ (" but got " ++ xa_tr_ty_show(Got)))))))));
                false -> xa_trmp_chk_proj_args(al_cdr(Ps), al_cdr(Tys), Env, Tps, Ctx, Mdisp, (I + 1))
            end
    end.

%% Instantiates every declared parameter type of a method at the trait parameter binding `env`, projections fixed.
xa_trmp_inst_ptys(Ps, Env, Tps, Ctx, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_trmp_inst_ptys(
                al_cdr(Ps),
                Env,
                Tps,
                Ctx,
                al_cons(xa_trat_fix_ty(xa_tr_subst_env(al_cdr(al_car(Ps)), Env), Tps, Ctx), Acc)
            )
    end.

%% Resolves one call of a Wave-T15 trait method: checked matching of the arguments, the expected type, in-scope
%% constraints, then a concrete impl, the unique matching parameterized impl, or (inside a template, on an open
%% tuple) a typed stub. Returns `(form type state)` like `xa-tr-rw-method`.
xa_trmp_rw_method(Hn, Args, Tys, Tps, Ctx, St) ->
    Tlow = al_cdr(xa_avl_get(("m:" ++ Hn), Ctx)),
    Trec = xa_trmp_trec(Tlow, Ctx),
    Tdisp = al_nth(0, Trec),
    Ttps = xa_trmp_trec_tps(Trec),
    Mrec = xa_tr_find_method(al_nth(2, Trec), Hn),
    Ps = al_nth(2, Mrec),
    Mdisp = al_nth(1, Mrec),
    _Ar = case (xa_list_len(Args) =:= xa_list_len(Ps)) of
        true -> true;
        false -> error(("Type error: trait method " ++ (Mdisp ++ (" expects " ++ (al_str(xa_list_len(Ps)) ++ " arguments")))))
    end,
    Tpset = xa_str_list_to_avl(Ttps, nil),
    Env0 = xa_trmp_match_args(Ps, Tys, Tpset, nil, Mdisp, 0, Ctx),
    Env1 = xa_trmp_match_want(al_nth(3, Mrec), xa_trmp_want_get(Tps), Tpset, Env0, Ctx),
    Env2 = xa_trmp_scope_resolve(Tlow, Ttps, Env1, Tps),
    Tuple = xa_trmp_tuple_of(Ttps, Env2, Tdisp, Mdisp),
    _Pj = xa_trmp_chk_proj_args(Ps, Tys, Env2, Tps, Ctx, Mdisp, 0),
    Rty = xa_trat_fix_ty(xa_tr_subst_env(al_nth(3, Mrec), Env2), Tps, Ctx),
    case al_null(xa_trmp_tuple_open_p(Tuple, Tps)) of
        true -> xa_trmp_rw_conc(Hn, Args, Tlow, Tdisp, Trec, Tuple, Rty, Ctx, St);
        false -> case al_truthy(xa_tr_abs_p(Tps)) of
            true -> _E = xa_trmp_chk_entailed(Tlow, Tdisp, Tuple, Tps, Ctx),
            xa_tref_stub(
                Tlow,
                Trec,
                Mrec,
                xa_trmp_inst_ptys(Ps, Env2, Tps, Ctx, nil),
                Rty,
                Args,
                Tuple,
                Tps,
                Ctx,
                St
            );
            false -> xa_trmp_rw_open_live(Hn, Args, Tlow, Tdisp, Trec, Tuple, Rty, Tps, Ctx, St, Mdisp)
        end
    end.

%% An open tuple in live code (an unconstrained generic, a row-polymorphic function, or a specialization that keeps
%% a free parameter) is compiled once for every instantiation, so it must never become a runtime stub: it resolves
%% to the unique parameterized impl that covers every instantiation (instantiated with each impl variable bound to
%% an open type erased to `any`), or is rejected at compile time.
xa_trmp_rw_open_live(Hn, Args, Tlow, Tdisp, Trec, Tuple, Rty, Tps, Ctx, St, Mdisp) ->
    Pm = xa_trmp_match_pimpl(Tuple, xa_trmp_pp_of(Tlow, Ctx)),
    Env = case (Pm =:= nil orelse Pm =:= []) of
        true -> fail;
        false -> xa_trmp_erase_env(al_car(al_car(Pm)), al_nth(1, al_car(Pm)), Tuple, al_cdr(Pm), Tps)
    end,
    case (Env =:= fail) of
        true -> error(("Type error: trait method " ++ (Mdisp ++ (" cannot be resolved at open type " ++ (xa_trmp_con_show(Tdisp, Tuple) ++ (" in " ++ (xa_trmp_cur_fn(Tps) ++ "; no impl covers every instantiation, so add a :where constraint")))))));
        false ->
            xa_trmp_rw_conc(
                Hn,
                Args,
                Tlow,
                Tdisp,
                Trec,
                xa_trmp_pats_inst(al_car(al_car(Pm)), Env, nil),
                Rty,
                Ctx,
                St
            )
    end.

%% Checks that a parameterized impl matched against an open tuple holds for every instantiation of the open
%% variables (no concrete position meets an open type, no constrained impl variable is bound to one) and returns
%% its binding with every open-bound impl variable erased to `any`; `'fail` otherwise.
xa_trmp_erase_env(Pats, Ivars, Tys, Env, Tps) ->
    case al_truthy(xa_trmp_open_c_p(Pats, Tys, Tps)) of
        true -> fail;
        false -> xa_trmp_erase_loop(Ivars, Env, Tps)
    end.

%% Tests whether some concrete pattern position of a match meets an open type.
xa_trmp_open_c_p(Pats, Tys, Tps) ->
    case ((Pats =:= nil orelse Pats =:= []) orelse al_null((is_list(Tys) andalso Tys =/= []))) of
        true -> nil;
        false -> case ((al_car(al_car(Pats)) =:= c) andalso al_truthy(xa_tr_ty_open_p(al_car(Tys), Tps))) of
            true -> true;
            false -> xa_trmp_open_c_p(al_cdr(Pats), al_cdr(Tys), Tps)
        end
    end.

%% Erases each impl variable bound to an open type to `any`, failing when that variable carries element constraints.
xa_trmp_erase_loop(Ivars, Env, Tps) ->
    case (Ivars =:= nil orelse Ivars =:= []) of
        true -> Env;
        false -> Nm = al_car(al_car(Ivars)),
        H = xa_avl_get(Nm, Env),
        case ((H =:= nil orelse H =:= []) orelse al_null(xa_tr_ty_open_p(al_cdr(H), Tps))) of
            true -> xa_trmp_erase_loop(al_cdr(Ivars), Env, Tps);
            false -> case al_pairp(al_cdr(al_car(Ivars))) of
                true -> fail;
                false -> xa_trmp_erase_loop(al_cdr(Ivars), xa_avl_put(Nm, any, Env), Tps)
            end
        end
    end.

%% Concrete tuple a pattern tuple denotes at an impl-variable binding (constructor heads as lowercase symbols).
xa_trmp_pats_inst(Pats, Env, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Pats),
            xa_trmp_pats_inst(
                al_cdr(Pats),
                Env,
                al_cons(case (al_car(P) =:= v) of
                    true -> al_cdr(xa_avl_get(al_nth(1, P), Env));
                    false -> case (al_car(P) =:= c) of
                        true -> al_nth(1, P);
                        false -> al_cons(al_sym(al_nth(1, P)), xa_trmp_env_vals(al_cdr(al_cdr(P)), Env, nil))
                    end
                end, Acc)
            )
    end.

%% Typed stub of a trait call on an open tuple inside a template's abstract check copy (`xa-tr-stub-call` with
%% the parameter types already instantiated).
xa_trmp_stub_call(Mrec, Ptys, Rty, Args) ->
    Fty = [fn, Ptys, Rty, xa_tr_stub_caps(al_nth(4, Mrec))],
    Lam = [
        lambda,
        xa_tr_stub_params(Ptys, 0, nil),
        '->',
        Rty,
        [error, ("unreachable trait method stub " ++ al_nth(1, Mrec))]
    ],
    Tmps = xa_tr_stub_tmps(Args, 0, nil),
    [
        'let',
        Tmps,
        [
            'let',
            [['__xat_stub', ['__xa_uniq', nil, Lam, [quote, Fty]]]],
            [funcall | al_cons('__xat_stub', xa_tr_binder_syms(Tmps, nil))]
        ]
    ].

%% Concrete resolution of a fully bound tuple: the concrete impl helper, else an instance of the unique matching
%% parameterized impl (element constraints and supertrait obligations checked per instance).
xa_trmp_rw_conc(Hn, Args, Tlow, Tdisp, Trec, Tuple, Rty, Ctx, St) ->
    Ident = xa_trmp_tuple_ident(Tuple),
    Im = case (Ident =:= nil orelse Ident =:= []) of
        true -> nil;
        false -> xa_avl_get(("im:" ++ xa_tr_k3(Tlow, Ident, Hn)), Ctx)
    end,
    Pm = case al_truthy(Im) of
        true -> nil;
        false -> xa_trmp_match_pimpl(Tuple, xa_trmp_pp_of(Tlow, Ctx))
    end,
    case (not (Im =:= nil orelse Im =:= [])) of
        true -> [al_cons(al_sym(al_cdr(Im)), Args), Rty, St];
        false -> case (Pm =:= nil orelse Pm =:= []) of
            true -> xa_trmp_no_impl(Tdisp, Tuple, Ctx);
            false -> Rec = al_car(Pm),
            _Sd = xa_trmp_chk_not_seeded(Rec, Tdisp, Tlow, Ctx),
            Ivars = al_nth(1, Rec),
            Itys = xa_tr_env_tys(Ivars, al_cdr(Pm), nil),
            _El = xa_tr_chk_impls(Ivars, Itys, Ctx),
            _Sp = xa_trmp_chk_conc_supers(xa_trmp_trec_smaps(Trec), Tuple, Tdisp, Ctx),
            Comp = xa_trmp_tuple_comp(Tuple, nil),
            _C = case (Comp =:= nil orelse Comp =:= []) of
                true -> error(("Type error: types " ++ (xa_trmp_tuple_show(Tuple) ++ (" cannot instantiate trait " ++ Tdisp))));
                false -> true
            end,
            Tmpl = xa_tr_bimpl_name(Tlow, al_nth(4, Rec), Hn),
            Own = xa_avl_get(("io:" ++ Tmpl), Ctx),
            Spec = xa_tr_impl_name_c(Tlow, Comp, Hn),
            St1 = xa_tr_enqueue(
                Tmpl,
                Spec,
                [Ident],
                Itys,
                al_cdr(Pm),
                case (Own =:= nil orelse Own =:= []) of
                    true -> nil;
                    false -> al_cdr(Own)
                end,
                St
            ),
            [al_cons(al_sym(Spec), Args), Rty, St1]
        end
    end.

%% Section 2.9 missing-impl diagnostic.
xa_trmp_no_impl(Tdisp, Tuple, Ctx) ->
    case al_null(al_cdr(Tuple)) of
        true -> error(("Type error: type " ++ (xa_tr_ty_disp_of(al_car(Tuple), Ctx) ++ (" does not implement trait " ++ Tdisp))));
        false -> error(("Type error: types " ++ (xa_trmp_tuple_show(Tuple) ++ (" do not implement trait " ++ Tdisp))))
    end.

%% Tests whether a concrete tuple implements a trait: a concrete impl, or the unique matching parameterized impl
%% whose element constraints hold in turn (the Wave-T11 test for a trait that is not a Wave-T15 trait).
xa_trmp_has_impl_p(Tlow, Tys, Ctx, D) ->
    Trec = xa_trmp_trec(Tlow, Ctx),
    case (Trec =:= nil orelse Trec =:= []) of
        true -> nil;
        false -> case al_null(xa_trmp_mp_trec_p(Trec)) of
            true -> case al_null(al_cdr(Tys)) of
                true ->
                    xa_tr_has_impl_p(Tlow, al_car(Tys), Ctx, D);
                false -> nil
            end;
            false -> case (D > xa_tr_depth_cap()) of
                true -> nil;
                false -> case al_truthy(xa_sb_has_p(("i:" ++ xa_tr_k2(Tlow, xa_trmp_tuple_ident(Tys))), Ctx)) of
                    true -> true;
                    false -> Pm = xa_trmp_match_pimpl(Tys, xa_trmp_pp_of(Tlow, Ctx)),
                    case al_truthy(Pm) of
                        true ->
                            xa_tr_has_cps_p(
                                al_nth(1, al_car(Pm)),
                                xa_tr_env_tys(al_nth(1, al_car(Pm)), al_cdr(Pm), nil),
                                Ctx,
                                (D + 1)
                            );
                        false -> nil
                    end
                end
            end
        end
    end.

%% Re-checks the supertrait obligations of a trait at the concrete tuple one parameterized impl is instantiated at.
xa_trmp_chk_conc_supers(Sm, Tuple, Tdisp, Ctx) ->
    case (Sm =:= nil orelse Sm =:= []) of
        true -> true;
        false ->
            Req = xa_trmp_pick(Tuple, al_cdr(al_car(Sm)), nil),
            case al_truthy(xa_trmp_has_impl_p(al_car(al_car(Sm)), Req, Ctx, 0)) of
                true -> xa_trmp_chk_conc_supers(al_cdr(Sm), Tuple, Tdisp, Ctx);
                false ->
                    error(("Type error: " ++ (case al_null(al_cdr(Req)) of
    true -> "type ";
    false -> "types "
end ++ (case al_null(al_cdr(Req)) of
    true -> xa_tr_ty_show(al_car(Req));
    false -> xa_trmp_tuple_show(Req)
end ++ (" must implement supertrait " ++ (xa_tr_trait_disp(al_car(al_car(Sm)), Ctx) ++ (" required by " ++ Tdisp)))))))
            end
    end.

%% The constraint tail of a generic header after `:where`, or nil.
xa_trmp_split_where(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Ps)) andalso
            (not al_null(al_car(Ps))) andalso
            (string:lowercase(al_str(al_car(Ps))) =:= ":where")) of
            true -> al_cdr(Ps);
            false -> xa_trmp_split_where(al_cdr(Ps))
        end
    end.

%% Tests whether a constraint is an equality constraint `(= (Assoc T ...) T)`.
xa_trmp_eq_con_p(C) ->
    ((is_list(C) andalso C =/= []) andalso
        is_atom(al_car(C)) andalso
        (not al_null(al_car(C))) andalso
        (al_str(al_car(C)) =:= "=")).

%% Parses the `:where` constraints of a header against the generic's type parameters `alltp`: returns
%% `(unary multi eqs)` where `unary` lists `(var trait-disp)` for a single-parameter constraint on a bare header
%% variable (the shorthand's meaning), `multi` every other trait constraint as `(trait-low . args)` and `eqs` the
%% equality constraints as `(projection . type)`.
xa_trmp_where_cons(Cs, Fname, Alltp, Ctx, Un, Mu, Eqs) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> [lists:reverse(Un), lists:reverse(Mu), lists:reverse(Eqs)];
        false ->
            C = al_car(Cs),
            case al_truthy(xa_trmp_eq_con_p(C)) of
                true -> case (al_truthy(xa_proper_list_p(C)) andalso
                    (xa_list_len(C) =:= 3) andalso
                    al_truthy(xa_trat_proj_p(al_nth(1, C), Ctx))) of
                    true ->
                        xa_trmp_where_cons(
                            al_cdr(Cs),
                            Fname,
                            Alltp,
                            Ctx,
                            Un,
                            Mu,
                            al_cons(al_cons(al_nth(1, C), al_nth(2, C)), Eqs)
                        );
                    false -> error(("Type error: malformed equality constraint " ++ (format_sexp(C) ++ (" in " ++ Fname))))
                end;
                false -> case al_null(case (is_list(C) andalso C =/= []) of
                    true ->
                        case al_truthy(xa_proper_list_p(C)) of
                            true ->
                                (is_atom(al_car(C)) andalso (not al_null(al_car(C))) andalso al_pairp(al_cdr(C)));
                            false -> nil
                        end;
                    false -> nil
                end) of
                    true -> error(("Type error: invalid constraint " ++ (format_sexp(C) ++ (" in " ++ Fname))));
                    false -> C_1 = al_cons(al_car(C), al_car(xa_tref_split_args(al_cdr(C)))),
                    Tdisp = al_str(al_car(C_1)),
                    Tlow = string:lowercase(Tdisp),
                    Trec = xa_trmp_trec(Tlow, Ctx),
                    _K = case (Trec =:= nil orelse Trec =:= []) of
                        true -> error(("Type error: unknown trait " ++ (Tdisp ++ (" in constraint of " ++ Fname))));
                        false -> true
                    end,
                    _A = xa_trmp_chk_arity(Tdisp, xa_trmp_trec_n(Trec), xa_list_len(al_cdr(C_1))),
                    A1 = al_nth(1, C_1),
                    Unary = case al_null(al_cdr(al_cdr(C_1))) of
                        true ->
                            case is_atom(A1) of
                                true ->
                                    case (not (A1 =:= nil orelse A1 =:= [])) of
                                        true ->
                                            xa_str_in_list_p(string:lowercase(al_str(A1)), Alltp);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    case al_truthy(Unary) of
                        true ->
                            xa_trmp_where_cons(
                                al_cdr(Cs),
                                Fname,
                                Alltp,
                                Ctx,
                                al_cons([string:lowercase(al_str(A1)), Tdisp], Un),
                                Mu,
                                Eqs
                            );
                        false -> xa_trmp_where_cons(al_cdr(Cs), Fname, Alltp, Ctx, Un, al_cons(al_cons(Tlow, al_cdr(C_1)), Mu), Eqs)
                    end
                end
            end
    end.

%% Header type variables a constraint list mentions (anywhere in its arguments).
xa_trmp_cons_vars(Cs, Alltp, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false -> xa_trmp_cons_vars(al_cdr(Cs), Alltp, xa_trmp_vars_in([al_cdr(al_car(Cs))], Alltp, Acc))
    end.

%% Header type variables occurring in a list of type expressions, accumulated into `acc` (no duplicates).
xa_trmp_vars_in(Stk, Alltp, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case is_atom(al_car(Stk)) of
            true -> S = case al_null(al_car(Stk)) of
                true -> "";
                false -> string:lowercase(al_str(al_car(Stk)))
            end,
            xa_trmp_vars_in(
                al_cdr(Stk),
                Alltp,
                case (al_truthy(xa_str_in_list_p(S, Alltp)) andalso al_null(xa_str_in_list_p(S, Acc))) of
                    true -> al_cons(S, Acc);
                    false -> Acc
                end
            );
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_trmp_vars_in([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Alltp, Acc);
                false -> xa_trmp_vars_in(al_cdr(Stk), Alltp, Acc)
            end
        end
    end.

%% Merges the shorthand constraints, the unary `:where` constraints and the variables the other constraints
%% mention into one `((var trait-disp ...) ...)` list in header declaration order: the constrained parameters a
%% specialization is keyed by.
xa_trmp_merge_cps(Alltp, Cps0, Un, Mvars, Acc) ->
    case (Alltp =:= nil orelse Alltp =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Alltp),
            H = xa_tr_cp_assoc(V, Cps0),
            Ts = xa_append_fast(
                case (H =:= nil orelse H =:= []) of
                    true -> nil;
                    false -> al_cdr(H)
                end,
                xa_trmp_un_traits(V, Un, nil)
            ),
            xa_trmp_merge_cps(
                al_cdr(Alltp),
                Cps0,
                Un,
                Mvars,
                case (al_truthy(H) orelse
                    (is_list(Ts) andalso Ts =/= []) orelse
                    al_truthy(xa_str_in_list_p(V, Mvars))) of
                    true -> al_cons(al_cons(V, Ts), Acc);
                    false -> Acc
                end
            )
    end.

%% Trait names the unary `:where` constraints give one variable.
xa_trmp_un_traits(V, Un, Acc) ->
    case (Un =:= nil orelse Un =:= []) of
        true -> lists:reverse(Acc);
        false -> case (V =:= al_car(al_car(Un))) of
            true -> xa_trmp_un_traits(V, al_cdr(Un), al_cons(al_nth(1, al_car(Un)), Acc));
            false -> xa_trmp_un_traits(V, al_cdr(Un), Acc)
        end
    end.

%% Header ambiguity check (Decision A10): every header type variable of a constrained generic must occur in a
%% parameter type or the return type outside projection arguments.
xa_trmp_chk_hdr_determined(Alltp, Ptys, Ret, Fname, Ctx) ->
    case (Alltp =:= nil orelse Alltp =:= []) of
        true -> true;
        false -> case (al_truthy(xa_trmp_mentions_p(Ptys, al_car(Alltp), Ctx)) orelse
            al_truthy(xa_trmp_mentions_p(Ret, al_car(Alltp), Ctx))) of
            true -> xa_trmp_chk_hdr_determined(al_cdr(Alltp), Ptys, Ret, Fname, Ctx);
            false -> error(("Type error: type parameter " ++ (al_car(Alltp) ++ (" of " ++ (Fname ++ " is not determined by its parameters or result (it appears only in :where or inside projections)")))))
        end
    end.

%% Projection entailment of a signature: every projection over header variables needs a constraint (with its
%% supertrait closure) of the trait owning the associated type at the same arguments.
xa_trmp_chk_proj_entail(Stk, Cl, Alltp, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_trmp_chk_proj_entail(al_cdr(Stk), Cl, Alltp, Ctx);
            false -> case (al_truthy(xa_trat_proj_p(al_car(Stk), Ctx)) andalso
                al_pairp(xa_trmp_vars_in([al_cdr(al_car(Stk))], Alltp, nil))) of
                true -> P = al_car(Stk),
                Tlow = xa_trat_owner(string:lowercase(al_str(al_car(P))), Ctx),
                case al_truthy(xa_trmp_con_in_p(al_cons(Tlow, al_cdr(P)), Cl)) of
                    true -> xa_trmp_chk_proj_entail(al_cons(al_cdr(P), al_cdr(Stk)), Cl, Alltp, Ctx);
                    false -> error(("Type error: projection " ++ (string:lowercase(format_sexp(P)) ++ (" requires a " ++ (xa_trmp_con_show(xa_tr_trait_disp(Tlow, Ctx), al_cdr(P)) ++ (" constraint on " ++ xa_tr_ty_show(al_nth(1, P))))))))
                end;
                false -> xa_trmp_chk_proj_entail(
                    [al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))],
                    Cl,
                    Alltp,
                    Ctx
                )
            end
        end
    end.

%% Rejects a projection in a signature outside a trait-constrained scope (a plain definition).
xa_trmp_chk_no_proj(Ptys, Ret, Fname, Ctx) ->
    P = xa_trmp_first_proj([Ptys, Ret], Ctx),
    case (P =:= nil orelse P =:= []) of
        true -> true;
        false -> error(("Type error: projection " ++ (string:lowercase(format_sexp(P)) ++ " used outside a trait-constrained scope")))
    end.

%% First projection inside a list of type expressions, or nil.
xa_trmp_first_proj(Stk, Ctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_trmp_first_proj(al_cdr(Stk), Ctx);
            false -> case al_truthy(xa_trat_proj_p(al_car(Stk), Ctx)) of
                true -> al_car(Stk);
                false -> xa_trmp_first_proj([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Ctx)
            end
        end
    end.

%% Signature analysis of one constrained generic `(def (f a b :where ...) ...)`: returns `(cps multi eqs)` with
%% `cps` the merged constrained parameters, after the ambiguity and projection-entailment checks.
xa_trmp_generic_cons(Hdr, Fname, Alltp, Cps0, Ps, Ret, Ctx) ->
    case (al_null(xa_sb_has_p(" ?hasat", Ctx)) andalso
        al_null(case (is_list(Hdr) andalso Hdr =/= []) of
            true ->
                xa_trmp_split_where(al_cdr(Hdr));
            false -> nil
        end)) of
        true -> _Hd = case (Cps0 =:= nil orelse Cps0 =:= []) of
            true -> true;
            false -> xa_trmp_chk_hdr_determined(Alltp, xa_trmp_ptys(Ps, nil), Ret, Fname, Ctx)
        end,
        [Cps0, nil, nil];
        false -> xa_trmp_generic_cons_1(Hdr, Fname, Alltp, Cps0, Ps, Ret, Ctx)
    end.

%% Full path of `xa-trmp-generic-cons` for a header with `:where` constraints or a program with associated types.
xa_trmp_generic_cons_1(Hdr, Fname, Alltp, Cps0, Ps, Ret, Ctx) ->
    Wc = xa_trmp_where_cons(
        case (is_list(Hdr) andalso Hdr =/= []) of
            true -> xa_trmp_split_where(al_cdr(Hdr));
            false -> nil
        end,
        Fname,
        Alltp,
        Ctx,
        nil,
        nil,
        nil
    ),
    Mu = al_nth(1, Wc),
    Eqs = al_nth(2, Wc),
    Mvars = xa_trmp_vars_in([xa_trmp_eq_types(Eqs, nil)], Alltp, xa_trmp_cons_vars(Mu, Alltp, nil)),
    Cps = xa_trmp_merge_cps(Alltp, Cps0, al_nth(0, Wc), Mvars, nil),
    Ptys = xa_trmp_ptys(Ps, nil),
    case (Cps =:= nil orelse Cps =:= []) of
        true ->
            _Np = xa_trmp_chk_no_proj(Ptys, Ret, Fname, Ctx),
            [nil, nil, nil];
        false ->
            _Hd = xa_trmp_chk_hdr_determined(Alltp, Ptys, Ret, Fname, Ctx),
            Cl = xa_trmp_close_cons(xa_append_fast(xa_trmp_unary_cons(Cps, nil), Mu), Ctx),
            _Pe = xa_trmp_chk_proj_entail([Ptys, Ret, xa_trmp_eq_types(Eqs, nil)], Cl, Alltp, Ctx),
            [Cps, Mu, Eqs]
    end.

%% Both sides of every equality constraint, as one list of types.
xa_trmp_eq_types(Eqs, Acc) ->
    case (Eqs =:= nil orelse Eqs =:= []) of
        true -> Acc;
        false -> xa_trmp_eq_types(al_cdr(Eqs), [al_car(al_car(Eqs)) | al_cons(al_cdr(al_car(Eqs)), Acc)])
    end.

%% Rewrites the arguments of an `if`: the test with no expected type, both branches with the form's own.
xa_trmp_rw_if_args(Args, Env, Tps, Ctx, St) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> [Args, nil, St];
        false ->
            Rt = xa_tr_rw_expr(al_car(Args), Env, xa_trmp_want_clear(Tps), Ctx, St),
            Rb = xa_trmp_rw_keep(al_cdr(Args), Env, Tps, Ctx, al_nth(2, Rt), nil, nil),
            [al_cons(al_nth(0, Rt), al_nth(0, Rb)), al_cons(al_nth(1, Rt), al_nth(1, Rb)), al_nth(2, Rb)]
    end.

%% Expected type of a `bind` / `mv-let` producer: `(values T1 ...)` when every binder is typed, else nil.
xa_trmp_values_want(Bnds) ->
    Ts = case al_truthy(xa_proper_list_p(Bnds)) of
        true -> xa_trmp_ptys(Bnds, nil);
        false -> nil
    end,
    case ((is_list(Ts) andalso Ts =/= []) andalso
        al_null(xa_str_in_list_p("nil", xa_trmp_nil_marks(Ts, nil)))) of
        true -> al_cons(values, Ts);
        false -> nil
    end.

%% Marks each element of a type list `"nil"` when absent, for the all-typed test.
xa_trmp_nil_marks(Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            xa_trmp_nil_marks(
                al_cdr(Ts),
                al_cons(case al_null(al_car(Ts)) of
                    true -> "nil";
                    false -> "t"
                end, Acc)
            )
    end.

%% Rewrites each expression of a list under the same mode map (expected type kept): the branches of an `if`.
xa_trmp_rw_keep(Xs, Env, Tps, Ctx, St, Acc, Tacc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> [lists:reverse(Acc), lists:reverse(Tacc), St];
        false ->
            R = xa_tr_rw_expr(al_car(Xs), Env, Tps, Ctx, St),
            xa_trmp_rw_keep(
                al_cdr(Xs),
                Env,
                Tps,
                Ctx,
                al_nth(2, R),
                al_cons(al_nth(0, R), Acc),
                al_cons(al_nth(1, R), Tacc)
            )
    end.

%% Checked matching of a constrained generic's arguments (used when it carries `:where` multi-parameter or
%% equality constraints), failing at the first contradiction.
xa_trmp_match_gargs(Ps, Tys, Tpset, Env, Fname, I, Ctx) ->
    case (al_null((is_list(Ps) andalso Ps =/= [])) orelse al_null((is_list(Tys) andalso Tys =/= []))) of
        true -> Env;
        false ->
            Dt = case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
                true -> al_nth(1, al_car(Ps));
                false -> nil
            end,
            Env1 = xa_trmp_match(Dt, al_car(Tys), Tpset, Env, Ctx),
            case (Env1 =:= fail) of
                true -> error(("Type error: argument " ++ (al_str((I + 1)) ++ (" of constrained generic " ++ (Fname ++ (" expects " ++ (xa_tr_ty_show(xa_tr_subst_env(Dt, Env)) ++ (" but got " ++ xa_tr_ty_show(al_car(Tys))))))))));
                false -> xa_trmp_match_gargs(al_cdr(Ps), al_cdr(Tys), Tpset, Env1, Fname, (I + 1), Ctx)
            end
    end.

%% Checks the multi-parameter and equality constraints of one constrained generic call at the binding `benv`:
%% inside a template an open constraint must be entailed, otherwise each must have an impl; each equality
%% constraint must hold after projection normalization.
xa_trmp_chk_gcons(Mu, Eqs, Benv, Tps, Ctx, Fname) ->
    _M = xa_trmp_chk_gcons_mu(Mu, Benv, Tps, Ctx),
    xa_trmp_chk_gcons_eq(Eqs, Benv, Tps, Ctx, Fname).

%% Multi-parameter constraint loop of `xa-trmp-chk-gcons`.
xa_trmp_chk_gcons_mu(Mu, Benv, Tps, Ctx) ->
    case (Mu =:= nil orelse Mu =:= []) of
        true -> true;
        false ->
            Tlow = al_car(al_car(Mu)),
            Tdisp = xa_tr_trait_disp(Tlow, Ctx),
            Args = xa_trmp_fix_list(al_cdr(al_car(Mu)), Benv, Tps, Ctx, nil),
            _C = case al_truthy(xa_trmp_tuple_open_p(Args, Tps)) of
                true -> xa_trmp_chk_entailed(Tlow, Tdisp, Args, Tps, Ctx);
                false -> case al_truthy(xa_trmp_has_impl_p(Tlow, Args, Ctx, 0)) of
                    true -> true;
                    false -> xa_trmp_no_impl(Tdisp, Args, Ctx)
                end
            end,
            xa_trmp_chk_gcons_mu(al_cdr(Mu), Benv, Tps, Ctx)
    end.

%% Instantiates each type of a list at `benv` and fixes its projections.
xa_trmp_fix_list(Tys, Benv, Tps, Ctx, Acc) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_trmp_fix_list(
                al_cdr(Tys),
                Benv,
                Tps,
                Ctx,
                al_cons(xa_trat_fix_ty(xa_tr_subst_env(al_car(Tys), Benv), Tps, Ctx), Acc)
            )
    end.

%% Equality constraint loop of `xa-trmp-chk-gcons`.
xa_trmp_chk_gcons_eq(Eqs, Benv, Tps, Ctx, Fname) ->
    case (Eqs =:= nil orelse Eqs =:= []) of
        true -> true;
        false ->
            Raw = xa_tr_subst_env(al_car(al_car(Eqs)), Benv),
            Lhs = xa_trat_fix_ty(Raw, Tps, Ctx),
            Rhs = xa_trat_fix_ty(xa_tr_subst_env(al_cdr(al_car(Eqs)), Benv), Tps, Ctx),
            case (xa_tr_ty_key(Lhs) =:= xa_tr_ty_key(Rhs)) of
                true -> xa_trmp_chk_gcons_eq(al_cdr(Eqs), Benv, Tps, Ctx, Fname);
                false -> error(("Type error: " ++ (xa_tr_ty_show(Raw) ++ (" is " ++ (xa_tr_ty_show(Lhs) ++ (", but " ++ (Fname ++ (" requires " ++ xa_tr_ty_show(Rhs)))))))))
            end
    end.

%% True when every synthetic Skolem symbol `__xat_at_*` occurring inside `stk` is declared in caller mode map `tps`.
xa_trmp_skolems_bound_p(Stk, Tps) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xa_trmp_skolems_bound_p(Rem, Tps);
                false -> case is_atom(X) of
                    true -> Nm = string:lowercase(al_str(X)),
                    case (al_truthy(string_eq_at(Nm, 0, xa_trat_skolem_pfx())) andalso al_null(xa_sb_has_p(Nm, Tps))) of
                        true -> nil;
                        false -> xa_trmp_skolems_bound_p(Rem, Tps)
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_trmp_skolems_bound_p([al_car(X) | al_cons(al_cdr(X), Rem)], Tps);
                        false -> xa_trmp_skolems_bound_p(Rem, Tps)
                    end
                end
            end
    end.

%% Resolves a call of a constrained generic to its monomorphized instance (or, inside a check copy, to the
%% callee's check copy): Wave-T11 unification, or checked matching when the generic carries `:where`
%% multi-parameter or equality constraints; then the expected type fixes still-unbound (return-only) parameters.
%% In abstract mode (`__xat__chk`), preserves associated-type and return-only return types via `__xa_uniq` so `gtyp`
%% never erases unbound callee Skolem or return-only parameters to gradual `any`.
xa_trmp_rw_generic(Hn, Args, Tys, Tps, Ctx, St) ->
    G = al_cdr(xa_avl_get(("g:" ++ Hn), Ctx)),
    Ps = al_nth(2, G),
    Cps = al_nth(8, G),
    Tpset = al_nth(9, G),
    Mu = xa_nth_safe(12, G),
    Eqs = xa_nth_safe(13, G),
    _Ar = case (xa_list_len(Args) =:= xa_list_len(Ps)) of
        true -> true;
        false -> error(("Type error: constrained generic " ++ (Hn ++ (" expects " ++ (al_str(xa_list_len(Ps)) ++ " arguments")))))
    end,
    Tyenv0 = case (al_truthy(Mu) orelse al_truthy(Eqs)) of
        true -> xa_trmp_match_gargs(Ps, Tys, Tpset, nil, Hn, 0, Ctx);
        false -> xa_tr_unify_params(Ps, Tys, Tpset, nil)
    end,
    Wset = case (al_truthy(Mu) orelse al_truthy(Eqs)) of
        true -> Tpset;
        false -> xa_trmp_ret_only_set(al_nth(10, G), xa_trmp_ptys(Ps, nil), Ctx, nil)
    end,
    Tyenv = case (al_truthy(al_nth(3, G)) andalso al_truthy(Wset)) of
        true -> xa_trmp_match_want(al_nth(4, G), xa_trmp_want_get(Tps), Wset, Tyenv0, Ctx);
        false -> Tyenv0
    end,
    Tyargs = xa_tr_cp_types(Cps, Tyenv, Hn, nil),
    Rty = xa_trat_fix_ty(
        case al_truthy(al_nth(3, G)) of
            true -> xa_tr_inst_ty(al_nth(4, G), Tyenv, Tpset);
            false -> nil
        end,
        Tps,
        Ctx
    ),
    Benv = xa_tr_bind_cps(Cps, Tyargs, nil),
    case al_truthy(xa_tr_abs_p(Tps)) of
        true ->
            _En = xa_tr_chk_entail(Cps, Tyargs, Tps, Ctx, Hn),
            _Mu = xa_trmp_chk_gcons(Mu, Eqs, Benv, Tps, Ctx, Hn),
            Econs = xa_nth_safe(14, G),
            Esig = case (Econs =:= nil orelse Econs =:= []) of
                true -> nil;
                false -> xa_tref_gen_sigma(Econs, Benv, Tps, Ctx, nil)
            end,
            Rty1 = case ((Rty =:= nil orelse Rty =:= []) orelse (Esig =:= nil orelse Esig =:= [])) of
                true -> Rty;
                false -> xa_tref_subst(Rty, Esig)
            end,
            Call = xa_tref_wrap_charge(
                xa_tref_gen_charge(G, Benv, Tps, Ctx),
                al_cons(al_sym(xa_tr_chk_name(Hn)), Args)
            ),
            NeedTy = case al_truthy(Rty1) of
                true ->
                    case al_truthy(al_nth(3, G)) of
                        true ->
                            case (not ((is_list(Rty1) andalso Rty1 =/= []) andalso
                                is_atom(al_car(Rty1)) andalso
                                (string:lowercase(al_str(al_car(Rty1))) =:= "values"))) of
                                true ->
                                    case al_truthy(xa_trmp_skolems_bound_p([Rty1], Tps)) of
                                        true ->
                                            case xa_trat_has_proj_p(al_nth(4, G), Ctx) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    (not al_null(xa_trmp_ret_only_set(al_nth(10, G), xa_trmp_ptys(Ps, nil), Ctx, nil)))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            [
                case al_truthy(NeedTy) of
                    true -> ['__xa_uniq', nil, Call, [quote, Rty1]];
                    false -> Call
                end,
                Rty1,
                St
            ];
        false ->
            Idents = xa_tr_cp_idents(Tyargs, Cps, Hn, nil),
            _Im = xa_tr_chk_impls(Cps, Tyargs, Ctx),
            _Mu_1 = xa_trmp_chk_gcons(Mu, Eqs, Benv, Tps, Ctx, Hn),
            Effenv = xa_tref_spec_effenv(
                xa_nth_safe(14, G),
                xa_tref_bang_names(al_nth(11, G), nil),
                xa_trmp_spec_env(Tyenv, Ctx),
                Hn,
                Ctx
            ),
            Rty1_1 = case ((Rty =:= nil orelse Rty =:= []) orelse (Effenv =:= nil orelse Effenv =:= [])) of
                true -> Rty;
                false -> xa_tref_subst(Rty, Effenv)
            end,
            Spec = xa_tr_spec_name(Hn, xa_tr_cp_comps(Tyargs, Cps, Hn, nil)),
            St1 = xa_tr_enqueue(Hn, Spec, Idents, Tyargs, nil, xa_trxu_gen_owner(Hn, Ctx), St),
            [al_cons(al_sym(Spec), Args), Rty1_1, St1]
    end.

%% Type parameters no parameter type mentions (return-only), as an AVL set: the only ones the expected type may
%% fix for a generic whose constraints are all single-parameter (Section 2.6.1 N = 1 parity).
xa_trmp_ret_only_set(Alltp, Ptys, Ctx, Acc) ->
    case (Alltp =:= nil orelse Alltp =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_trmp_mentions_p(Ptys, al_car(Alltp), Ctx)) of
            true -> xa_trmp_ret_only_set(al_cdr(Alltp), Ptys, Ctx, Acc);
            false -> xa_trmp_ret_only_set(al_cdr(Alltp), Ptys, Ctx, xa_avl_put(al_car(Alltp), true, Acc))
        end
    end.

%% Closed in-scope constraints of a template or default copy: its unary bounds, its multi-parameter constraints
%% and the `dc:` constraints Pass A recorded for an inherited default method, under the supertrait closure.
xa_trmp_scope_cons(Fnlow, G, Ctx) ->
    Dc = xa_avl_get(("dc:" ++ Fnlow), Ctx),
    xa_trmp_close_cons(
        xa_append_fast(
            case (G =:= nil orelse G =:= []) of
                true -> nil;
                false -> xa_append_fast(xa_trmp_unary_cons(al_nth(8, G), nil), xa_nth_safe(12, G))
            end,
            case (Dc =:= nil orelse Dc =:= []) of
                true -> nil;
                false -> al_cdr(Dc)
            end
        ),
        Ctx
    ).

%% Puts one entry into a mode map only when its value is non-nil.
xa_trmp_put_some(K, V, Tps) ->
    case (V =:= nil orelse V =:= []) of
        true -> Tps;
        false -> xa_avl_put(K, V, Tps)
    end.

%% Mode map of an ordinary definition: its name for diagnostics and, for an inherited default method, the
%% in-scope constraints of its impl (Section 2.6 step 3).
xa_trmp_def_tps(Fnlow, Tps, Ctx) ->
    Dc = xa_avl_get(("dc:" ++ Fnlow), Ctx),
    xa_trmp_put_some(
        " ?cons",
        case (Dc =:= nil orelse Dc =:= []) of
            true -> nil;
            false -> al_cdr(Dc)
        end,
        xa_avl_put(" ?fn", Fnlow, Tps)
    ).

%% Equality constraints as `((normalized-projection-key . type) ...)`, the shape `xa-trat-skolemize` reads.
xa_trmp_eq_keys(Eqs, Tps, Ctx, Acc) ->
    case (Eqs =:= nil orelse Eqs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_trmp_eq_keys(
                al_cdr(Eqs),
                Tps,
                Ctx,
                al_cons(al_cons(xa_tr_ty_key(xa_trmp_norm_prot(al_car(al_car(Eqs)), Tps, Ctx)), al_cdr(al_car(Eqs))), Acc)
            )
    end.

%% Mode map of a template's abstract check copy: diagnostics name, in-scope constraints, equality constraints,
%% the synthetic parameters of its open projections (with their bounds) and a `" ?sub"` whose `" ?fix"` entry
%% skolemizes local annotations. Returns `(mode-map . synthetic-header-symbols)`.
xa_trmp_chk_tps(Fnlow, G, Tps0, Ctx) ->
    Tps1 = xa_trmp_put_some(" ?cons", xa_trmp_scope_cons(Fnlow, G, Ctx), xa_avl_put(" ?fn", Fnlow, Tps0)),
    case al_null(xa_sb_has_p(" ?hasat", Ctx)) of
        true -> [Tps1];
        false ->
            Tps2 = xa_trmp_put_some(" ?eqs", xa_trmp_eq_keys(xa_nth_safe(13, G), Tps1, Ctx, nil), Tps1),
            Projs = xa_trat_collect_projs(
                [
                    al_nth(2, G),
                    al_nth(4, G),
                    al_nth(7, G),
                    xa_trmp_cons_projs(al_cdr(xa_avl_get(" ?cons", Tps1)), Ctx, nil),
                    xa_trmp_eq_rhs(xa_nth_safe(13, G), nil)
                ],
                Tps2,
                Ctx,
                nil,
                nil
            ),
            Sk = xa_trat_add_skolems(xa_trmp_norm_list(Projs, Tps2, Ctx, nil), Tps2, Ctx, nil),
            al_cons(xa_avl_put(" ?sub", xa_avl_put(" ?fix", al_cons(Ctx, al_car(Sk)), nil), al_car(Sk)), al_cdr(Sk))
    end.

%% Every projection `(Assoc T ...)` an in-scope constraint induces (one per associated type of its trait), so a
%% check copy declares a synthetic parameter for a projection a called method returns without the template ever
%% writing it.
xa_trmp_cons_projs(Cs, Ctx, Acc) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> Acc;
        false ->
            R = xa_trmp_trec(al_car(al_car(Cs)), Ctx),
            xa_trmp_cons_projs(
                al_cdr(Cs),
                Ctx,
                case (R =:= nil orelse R =:= []) of
                    true -> Acc;
                    false -> xa_trmp_assoc_apps(xa_trmp_trec_assocs(R), al_cdr(al_car(Cs)), Acc)
                end
            )
    end.

%% `(assoc . args)` for each associated type declaration of a list.
xa_trmp_assoc_apps(As, Args, Acc) ->
    case al_null((is_list(As) andalso As =/= [])) of
        true -> Acc;
        false -> xa_trmp_assoc_apps(al_cdr(As), Args, al_cons(al_cons(al_sym(al_car(al_car(As))), Args), Acc))
    end.

%% Right-hand sides of equality constraints `((projection . T) ...)`.
xa_trmp_eq_rhs(Eqs, Acc) ->
    case al_null((is_list(Eqs) andalso Eqs =/= [])) of
        true -> Acc;
        false -> xa_trmp_eq_rhs(al_cdr(Eqs), al_cons(al_cdr(al_car(Eqs)), Acc))
    end.

%% Normalizes each type of a list, the type parameters of `tps` protected (`xa-trmp-norm-prot`).
xa_trmp_norm_list(Tys, Tps, Ctx, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_norm_list(al_cdr(Tys), Tps, Ctx, al_cons(xa_trmp_norm_prot(al_car(Tys), Tps, Ctx), Acc))
    end.

%% Normalizes a type's projections with every bound type parameter of `tps` protected: a parameter is hidden behind
%% a reserved placeholder while impls are selected, so `(Elem a)` over a generic `a` never resolves against the impl
%% of a declared type `A` (type names are case-insensitive), then restored.
xa_trmp_norm_prot(Ty, Tps, Ctx) ->
    case al_truthy(xa_tr_ty_open_p(Ty, Tps)) of
        true -> xa_trmp_tv_unhide(xa_trat_normalize(xa_trmp_tv_hide(Ty, Tps), Ctx, nil));
        false -> xa_trat_normalize(Ty, Ctx, nil)
    end.

%% Reserved placeholder prefix of a protected type parameter (`__xat_` names are reserved to the compiler).
xa_trmp_tv_pfx() ->
    "__xat_tv_".

%% Replaces each type parameter of `tps` inside a type by its placeholder; a `(struct X)` reference names a
%% declared type and is kept.
xa_trmp_tv_hide(Ty, Tps) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> S = al_str(Ty),
            case ((al_len(S) > 0) andalso
                al_null((al_at(S, 0) =:= 32)) andalso
                al_truthy(xa_sb_has_p(string:lowercase(S), Tps))) of
                true -> al_sym((xa_trmp_tv_pfx() ++ S));
                false -> Ty
            end;
            false -> case al_truthy(xa_tr_struct_ref_p(Ty)) of
                true -> Ty;
                false -> case (is_list(Ty) andalso Ty =/= []) of
                    true -> al_cons(xa_trmp_tv_hide1(al_car(Ty), Tps), xa_trmp_tv_hide1(al_cdr(Ty), Tps));
                    false -> Ty
                end
            end
        end
    end.

%% Indirection keeping `xa-trmp-tv-hide` free of non-tail direct self-recursion.
xa_trmp_tv_hide1(Ty, Tps) ->
    xa_trmp_tv_hide(Ty, Tps).

%% Restores every placeholder of `xa-trmp-tv-hide` to its type parameter.
xa_trmp_tv_unhide(Ty) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> S = al_str(Ty),
            N = al_len(xa_trmp_tv_pfx()),
            case ((al_len(S) > N) andalso (al_sub(S, 0, N) =:= xa_trmp_tv_pfx())) of
                true -> al_sym(al_sub(S, N, al_len(S)));
                false -> Ty
            end;
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> al_cons(xa_trmp_tv_unhide1(al_car(Ty)), xa_trmp_tv_unhide1(al_cdr(Ty)));
                false -> Ty
            end
        end
    end.

%% Indirection keeping `xa-trmp-tv-unhide` free of non-tail direct self-recursion.
xa_trmp_tv_unhide1(Ty) ->
    xa_trmp_tv_unhide(Ty).

%% Fixes the projections of every declared parameter type of a binder list.
xa_trmp_fix_params(Ps, Tps, Ctx, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xa_trmp_fix_params(
                al_cdr(Ps),
                Tps,
                Ctx,
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P) | al_cons(xa_trat_fix_ty(al_nth(1, P), Tps, Ctx), al_cdr(al_cdr(P)))];
                    false -> P
                end, Acc)
            )
    end.

%% Substitution map of a specialization, with the `" ?fix"` entry normalizing the projections it exposes when
%% the program declares associated types.
xa_trmp_spec_env(Tyenv, Ctx) ->
    case al_truthy(xa_sb_has_p(" ?hasat", Ctx)) of
        true -> xa_avl_put(" ?fix", [Ctx], Tyenv);
        false -> Tyenv
    end.

%% Mode map of a specialization's body: substitution, diagnostics name and in-scope constraints instantiated.
xa_trmp_spec_tps(Fnlow, G, Tyenv, Tps0, Ctx) ->
    xa_trmp_put_some(
        " ?cons",
        xa_trmp_subst_cons(xa_trmp_scope_cons(Fnlow, G, Ctx), Tyenv, nil),
        xa_avl_put(" ?fn", Fnlow, xa_avl_put(" ?sub", Tyenv, Tps0))
    ).

%% Instantiates the arguments of each constraint of a list at a substitution.
xa_trmp_subst_cons(Cs, Env, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_trmp_subst_cons(
                al_cdr(Cs),
                Env,
                al_cons(al_cons(al_car(al_car(Cs)), xa_trmp_subst_all(al_cdr(al_car(Cs)), Env, nil)), Acc)
            )
    end.

%% Substitutes every type of a list.
xa_trmp_subst_all(Tys, Env, Acc) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_subst_all(al_cdr(Tys), Env, al_cons(xa_trat_subst_sub(al_car(Tys), Env), Acc))
    end.

%% Metadata record of a Wave-T15 trait the unit declares, from its validated trait table record.
xa_trmp_meta2_trait(Tlow, Trec) ->
    xa_append_fast(
        [
            '__xa_trait_meta2',
            Tlow,
            al_nth(0, Trec),
            xa_trmp_trec_tps(Trec),
            xa_trmp_meta2_methods(al_nth(2, Trec), nil),
            xa_trmp_trec_smaps(Trec),
            xa_trmp_meta2_assocs(xa_trmp_trec_assocs(Trec), nil),
            xa_trmp_defaulted(al_nth(2, Trec), nil)
        ],
        xa_tref_meta2_trait_slot(Trec)
    ).

%% Method tuples of a meta2 trait record (the contract slot always present).
xa_trmp_meta2_methods(Recs, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Recs),
            xa_trmp_meta2_methods(
                al_cdr(Recs),
                al_cons([al_nth(1, R), xa_tr_meta_params(al_nth(2, R), nil), al_nth(3, R), al_nth(4, R), xa_nth_safe(6, R)], Acc)
            )
    end.

%% Associated type tuples `("<assoc>" ("<bound>" ...))` of a meta2 trait record.
xa_trmp_meta2_assocs(As, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_meta2_assocs(al_cdr(As), al_cons([al_car(al_car(As)), al_nth(2, al_car(As))], Acc))
    end.

%% Names of the methods of a trait that carry a default body.
xa_trmp_defaulted(Recs, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(xa_nth_safe(7, al_car(Recs))) of
            true -> xa_trmp_defaulted(al_cdr(Recs), Acc);
            false -> xa_trmp_defaulted(al_cdr(Recs), al_cons(al_nth(0, al_car(Recs)), Acc))
        end
    end.

%% Tests whether an impl form publishes a meta2 record: several target positions, an associated type binding, a
%% bare-variable position, a Wave-T15 trait known to this unit, or a Wave-T18 effect slot. The last test reads the
%% impl form alone, so an effectful impl of a trait a sibling unit declares keeps its effects in the interface
%% instead of the effect-free Wave-T11 record, which importers would read as pure.
xa_trmp_meta2_impl_p(F, Ctx) ->
    H = xa_trmp_impl_hdr(F),
    Trec = case ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H)) andalso (not al_null(al_car(H)))) of
        true -> xa_trmp_trec(string:lowercase(al_str(al_car(H))), Ctx);
        false -> nil
    end,
    case (is_list(H) andalso H =/= []) of
        true ->
            case al_pairp(al_cdr(H)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(H))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case case al_truthy(Trec) of true -> xa_trmp_mp_trec_p(Trec); false -> nil end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case xa_trmp_has_assoc_p(
                                        case al_truthy(xa_trmp_pimpl_form_p(F)) of
                                            true -> al_cdr(al_cdr(al_cdr(F)));
                                            false -> al_cdr(al_cdr(F))
                                        end
                                    ) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case case al_truthy(xa_trmp_pimpl_form_p(F)) of true -> is_atom(al_nth(1, H)); false -> nil end of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    al_pairp(xa_tref_meta2_impl_slot(F))
                                            end
                                    end
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Declaration-only discovery of one impl's record (`xa-xif-discover-traits-impls`): patterns, published method
%% names, variable constraints and associated type bindings, read from the impl form alone (no trait or type
%% reference is resolved, so a sibling's trait or type stays a plain name).
xa_trmp_meta2_impl(F, Ctx) ->
    Pimpl = xa_trmp_pimpl_form_p(F),
    H = xa_trmp_impl_hdr(F),
    Tlow = string:lowercase(al_str(al_car(H))),
    Ivars = case al_truthy(Pimpl) of
        true -> xa_trmp_iface_ivars(xa_tref_pimpl_tparams(al_nth(1, F)), nil);
        false -> nil
    end,
    Ivs = xa_trmp_cars(Ivars, nil),
    Pats = xa_trmp_iface_pats(al_cdr(H), Ivs, nil),
    Comp = case al_truthy(Pimpl) of
        true -> xa_trmp_iface_pcomp(Pats, nil);
        false -> xa_trmp_tuple_comp(al_cdr(H), nil)
    end,
    Body = case al_truthy(Pimpl) of
        true -> al_cdr(al_cdr(al_cdr(F)));
        false -> al_cdr(al_cdr(F))
    end,
    Sa = xa_trmp_split_assocs(Body, nil, nil),
    case (Comp =:= nil orelse Comp =:= []) of
        true -> nil;
        false ->
            xa_append_fast(
                [
                    '__xa_impl_meta2',
                    Tlow,
                    Pats,
                    xa_trmp_iface_inh_methods(
                        xa_trmp_iface_methods(al_cdr(Sa), Tlow, Comp, Pimpl, nil),
                        Tlow,
                        Comp,
                        Pimpl,
                        Ctx
                    ),
                    Ivars,
                    xa_trmp_iface_binds(al_car(Sa), nil)
                ],
                xa_tref_meta2_impl_slot(F)
            )
    end.

%% A concrete impl's published method list extended with the trait's defaulted methods the impl inherits (their
%% helpers are compiled in this unit too); a parameterized impl's inherited methods are per-instance templates.
xa_trmp_iface_inh_methods(Ms, Tlow, Comp, Pimpl, Ctx) ->
    R = case al_truthy(Pimpl) of
        true -> nil;
        false -> xa_trmp_trec(Tlow, Ctx)
    end,
    case (R =:= nil orelse R =:= []) of
        true -> Ms;
        false -> xa_trmp_inh_loop(xa_trmp_defaulted(al_nth(2, R), nil), Ms, Tlow, Comp, Ms)
    end.

%% Appends `(name helper)` for each defaulted method name the method list lacks.
xa_trmp_inh_loop(Dfs, Ms, Tlow, Comp, Acc) ->
    case al_null((is_list(Dfs) andalso Dfs =/= [])) of
        true -> Acc;
        false -> case al_truthy(xa_trmp_ms_has_p(xa_tr_base_name(al_car(Dfs)), Ms)) of
            true -> xa_trmp_inh_loop(al_cdr(Dfs), Ms, Tlow, Comp, Acc);
            false -> xa_trmp_inh_loop(
                al_cdr(Dfs),
                Ms,
                Tlow,
                Comp,
                xa_append_fast(
                    Acc,
                    [[xa_tr_base_name(al_car(Dfs)), xa_tr_impl_name_c(Tlow, Comp, xa_tr_base_name(al_car(Dfs)))]]
                )
            )
        end
    end.

%% Tests whether a published method list names a method.
xa_trmp_ms_has_p(Nm, Ms) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (al_car(al_car(Ms)) =:= Nm) of
            true -> true;
            false -> xa_trmp_ms_has_p(Nm, al_cdr(Ms))
        end
    end.

%% Interface `def`s of a unit's impls plus, for each concrete Wave-T15 impl of a trait declared in the same unit,
%% one `def` per defaulted method it inherits, at its helper name with the trait's parameters instantiated at the
%% impl's targets, so a sibling calling an inherited method links against a published `S` stub.
xa_trmp_iface_add_inherited(Forms, Defs) ->
    xa_trmp_inh_defs(Forms, Forms, Defs).

%% Walk of `xa-trmp-iface-add-inherited`.
xa_trmp_inh_defs(Fs, Forms, Acc) ->
    case al_null((is_list(Fs) andalso Fs =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            Ok = case al_truthy(xa_trm_impl_form_p(F)) of
                true ->
                    case al_truthy(xa_trmp_iface_mp_impl_p(F)) of
                        true ->
                            al_null(xa_trmp_pimpl_form_p(F));
                        false -> nil
                    end;
                false -> nil
            end,
            H = case al_truthy(Ok) of
                true -> xa_trmp_impl_hdr(F);
                false -> nil
            end,
            Tf = case (al_truthy(H) andalso is_atom(al_car(H))) of
                true -> xa_trmp_find_trait_form(string:lowercase(al_str(al_car(H))), Forms);
                false -> nil
            end,
            xa_trmp_inh_defs(
                al_cdr(Fs),
                Forms,
                case (Tf =:= nil orelse Tf =:= []) of
                    true -> Acc;
                    false -> xa_append_fast(Acc, xa_trmp_inh_stubs(F, H, Tf))
                end
            )
    end.

%% The `(trait ...)` form of a unit declaring a trait, or nil.
xa_trmp_find_trait_form(Tlow, Fs) ->
    case al_null((is_list(Fs) andalso Fs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            is_atom(al_car(al_car(Fs))) andalso
            (string:lowercase(al_str(al_car(al_car(Fs)))) =:= "trait") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            al_pairp(al_nth(1, al_car(Fs))) andalso
            is_atom(al_car(al_nth(1, al_car(Fs)))) andalso
            (string:lowercase(al_str(al_car(al_nth(1, al_car(Fs))))) =:= Tlow)) of
            true -> al_car(Fs);
            false -> xa_trmp_find_trait_form(Tlow, al_cdr(Fs))
        end
    end.

%% Inherited-method `def`s of one concrete impl `f` (header `h`) of the trait form `tf`: the trait's parameters and
%% the impl's `(:type Assoc T)` bindings are both substituted, so a stub never names an associated type, and the
%% trait's effect parameters are instantiated at the impl's effect arguments (`xa-tref-sig-tail`).
xa_trmp_inh_stubs(F, H, Tf) ->
    Tlow = string:lowercase(al_str(al_car(H))),
    Comp = xa_trmp_tuple_comp(al_cdr(H), nil),
    Env0 = xa_trmp_zip_avl(xa_tr_lows(xa_tref_hdr_types(al_cdr(al_nth(1, Tf)), nil), nil), al_cdr(H), nil),
    Env = xa_trmp_bind_env(
        xa_trmp_iface_binds(al_car(xa_trmp_split_assocs(al_cdr(al_cdr(F)), nil, nil)), nil),
        Env0
    ),
    Have = xa_trmp_iface_methods(al_cdr(al_cdr(F)), Tlow, Comp, nil, nil),
    Sg = xa_trxu_impl_sigma(F, xa_tref_hdr_evars(al_cdr(al_nth(1, Tf)), nil)),
    case (Comp =:= nil orelse Comp =:= []) of
        true -> nil;
        false -> xa_trmp_inh_stub_loop(al_cdr(al_cdr(Tf)), Have, Tlow, Comp, Env, Sg, nil)
    end.

%% Adds each `("<assoc>" T)` binding to a substitution under its lowercase name and its unqualified base name.
xa_trmp_bind_env(Bs, Env) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Env;
        false ->
            xa_trmp_bind_env(
                al_cdr(Bs),
                xa_avl_put(
                    xa_tr_base_name(al_car(al_car(Bs))),
                    al_nth(1, al_car(Bs)),
                    xa_avl_put(al_car(al_car(Bs)), al_nth(1, al_car(Bs)), Env)
                )
            )
    end.

%% One `def` per default member of a trait body the impl does not define.
xa_trmp_inh_stub_loop(Ms, Have, Tlow, Comp, Env, Sg, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ms),
            Nm = case ((is_list(D) andalso D =/= []) andalso
                is_atom(al_car(D)) andalso
                al_truthy(xa_proper_list_p(D)) andalso
                al_pairp(al_cdr(D)) andalso
                al_pairp(al_cdr(al_cdr(D))) andalso
                al_truthy(xa_trm_def_head_p(string:lowercase(al_str(al_car(D)))))) of
                true -> xa_tr_base_name(string:lowercase(al_str(xa_def_hdr_name(al_nth(1, D)))));
                false -> nil
            end,
            xa_trmp_inh_stub_loop(
                al_cdr(Ms),
                Have,
                Tlow,
                Comp,
                Env,
                Sg,
                case ((Nm =:= nil orelse Nm =:= []) orelse al_truthy(xa_trmp_ms_has_p(Nm, Have))) of
                    true -> Acc;
                    false -> al_cons([def | al_cons(al_sym(xa_tr_impl_name_c(Tlow, Comp, Nm)), xa_tref_sig_tail(xa_tr_subst_env(al_cdr(al_cdr(D)), Env), Sg))], Acc)
                end
            )
    end.

%% `("<var>" "<trait>" ...)` entries of an impl's variable declarations, lowercased.
xa_trmp_iface_ivars(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Ps)) andalso (not al_null(al_car(Ps)))) of
            true -> xa_trmp_iface_ivars(al_cdr(Ps), al_cons([string:lowercase(al_str(al_car(Ps)))], Acc));
            false -> case (al_pairp(al_car(Ps)) andalso
                al_truthy(xa_proper_list_p(al_car(Ps))) andalso
                is_atom(al_car(al_car(Ps)))) of
                true -> xa_trmp_iface_ivars(al_cdr(Ps), al_cons(xa_tr_lows(al_car(Ps), nil), Acc));
                false -> xa_trmp_iface_ivars(al_cdr(Ps), Acc)
            end
        end
    end.

%% Published patterns of an impl's targets: a variable symbol, a `(ctor var ...)` list, or a concrete key string.
xa_trmp_iface_pats(Tys, Ivs, Acc) ->
    case al_null((is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Ty = al_car(Tys),
            Nm = xa_tr_tyname(Ty),
            xa_trmp_iface_pats(
                al_cdr(Tys),
                Ivs,
                al_cons(case (al_truthy(Nm) andalso al_truthy(xa_str_in_list_p(Nm, Ivs))) of
                    true -> al_sym(Nm);
                    false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                        (is_list(Ivs) andalso Ivs =/= []) andalso
                        is_atom(al_car(Ty))) of
                        true -> xa_tr_syms(xa_tr_lows(Ty, nil), nil);
                        false -> xa_tr_ty_key(Ty)
                    end
                end, Acc)
            )
    end.

%% Mangled component of published patterns, the parameterized-impl naming contract.
xa_trmp_iface_pcomp(Pats, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pats),
            C = case is_list(P) of
                true -> xa_tr_zenc(P);
                false -> case (is_list(P) andalso P =/= []) of
                    true -> xa_tr_zenc(al_str(al_car(P)));
                    false -> "zv"
                end
            end,
            xa_trmp_iface_pcomp(
                al_cdr(Pats),
                case (Acc =:= nil orelse Acc =:= []) of
                    true -> C;
                    false -> (Acc ++ ("__" ++ C))
                end
            )
    end.

%% `("<method>" "<mangled>")` pairs of the methods an impl block defines.
xa_trmp_iface_methods(Ds, Tlow, Comp, Pimpl, Acc) ->
    case al_null((is_list(Ds) andalso Ds =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            Nm = case ((is_list(D) andalso D =/= []) andalso
                is_atom(al_car(D)) andalso
                al_pairp(al_cdr(D)) andalso
                is_atom(al_nth(1, D)) andalso
                (not al_null(al_nth(1, D))) andalso
                al_truthy(xa_trm_def_head_p(string:lowercase(al_str(al_car(D)))))) of
                true -> xa_tr_base_name(string:lowercase(al_str(al_nth(1, D))));
                false -> nil
            end,
            xa_trmp_iface_methods(
                al_cdr(Ds),
                Tlow,
                Comp,
                Pimpl,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false ->
                        al_cons([
                    Nm,
                    case al_truthy(Pimpl) of
                        true -> xa_tr_bimpl_name(Tlow, Comp, Nm);
                        false -> xa_tr_impl_name_c(Tlow, Comp, Nm)
                    end
                ], Acc)
                end
            )
    end.

%% `("<assoc>" <type>)` pairs of an impl's associated type bindings.
xa_trmp_iface_binds(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_proper_list_p(al_car(Es))) andalso
            (xa_list_len(al_car(Es)) =:= 3) andalso
            is_atom(al_nth(1, al_car(Es)))) of
            true -> xa_trmp_iface_binds(
                al_cdr(Es),
                al_cons([string:lowercase(al_str(al_nth(1, al_car(Es)))), al_nth(2, al_car(Es))], Acc)
            );
            false -> xa_trmp_iface_binds(al_cdr(Es), Acc)
        end
    end.

%% Metadata record of one impl form: meta2 when it qualifies, else the Wave-T11 record.
xa_trmp_impl_meta_any(F, Hdr, Ctx) ->
    case al_truthy(xa_trmp_meta2_impl_p(F, Ctx)) of
        true -> xa_trmp_meta2_impl(F, Ctx);
        false -> xa_tr_impl_any_meta(F, Hdr)
    end.

%% Metadata record of one trait the unit declares: meta2 for a Wave-T15 trait, else the Wave-T11 record.
xa_trmp_trait_meta_any(Tlow, Ctx) ->
    Trec = xa_trmp_trec(Tlow, Ctx),
    case (al_truthy(Trec) andalso al_truthy(xa_trmp_mp_trec_p(Trec))) of
        true -> xa_trmp_meta2_trait(Tlow, Trec);
        false -> xa_tr_trait_meta(Tlow, Ctx)
    end.

%% Tests whether a metadata list carries a meta2 record.
xa_trmp_has_meta2_p(Ms) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ms)) andalso
            is_atom(al_car(al_car(Ms))) andalso
            al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Ms)))), "__xa_trait_meta2", "__xa_impl_meta2"))) of
            true -> true;
            false -> xa_trmp_has_meta2_p(al_cdr(Ms))
        end
    end.

%% Rebuilds a Wave-T15 trait record (and its member names) from a sibling unit's `__xa_trait_meta2` record. The
%% defaulted-method list rides in slot 7: those bodies are unit-local, so an impl here must define each of them.
xa_trmp_seed_trait2(F, Ctx) ->
    Tlow = al_nth(1, F),
    Tps = al_nth(3, F),
    Recs = xa_trmp_seed_methods2(al_nth(4, F), Tps, nil),
    Smaps = al_nth(5, F),
    Assocs = xa_trmp_seed_assocs(al_nth(6, F), nil),
    Rec = xa_tref_trec_with_eff(
        [
            al_nth(2, F),
            al_car(Tps),
            Recs,
            xa_trmp_ident_names(Smaps, xa_list_len(Tps), nil),
            Tps,
            Smaps,
            Assocs,
            al_nth(7, F)
        ],
        case al_pairp(xa_nth_safe(8, F)) of
            true -> al_cdr(al_nth(8, F));
            false -> nil
        end
    ),
    xa_trat_add_names(Assocs, Tlow, xa_tr_add_methods(Recs, Tlow, xa_avl_put(("t:" ++ Tlow), Rec, Ctx))).

%% Method records of a seeded meta2 trait.
xa_trmp_seed_methods2(Ms, Tps, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(Ms),
            Ps = xa_tr_seed_params(al_nth(1, M), nil),
            xa_trmp_seed_methods2(
                al_cdr(Ms),
                Tps,
                al_cons([
                    string:lowercase(al_nth(0, M)),
                    al_nth(0, M),
                    Ps,
                    al_nth(2, M),
                    al_nth(3, M),
                    xa_tr_disp_idx(Ps, al_car(Tps), 0),
                    xa_nth_safe(4, M),
                    nil,
                    nil
                ], Acc)
            )
    end.

%% Associated type declarations of a seeded meta2 trait.
xa_trmp_seed_assocs(As, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_trmp_seed_assocs(
                al_cdr(As),
                al_cons([al_car(al_car(As)), al_car(al_car(As)), al_nth(1, al_car(As))], Acc)
            )
    end.

%% Internal pattern of one published pattern.
xa_trmp_unpub_pat(P) ->
    case is_list(P) of
        true -> [c, al_sym(P)];
        false -> case (is_list(P) andalso P =/= []) of
            true -> al_cons(k, xa_tr_lows(P, nil));
            false -> [v, string:lowercase(al_str(P))]
        end
    end.

%% Internal patterns of a published pattern list.
xa_trmp_unpub_pats(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_unpub_pats(al_cdr(Ps), al_cons(xa_trmp_unpub_pat(al_car(Ps)), Acc))
    end.

%% Target type expression one published pattern stands for (display and component computation).
xa_trmp_pat_type(P) ->
    case is_list(P) of
        true -> al_sym(P);
        false -> case (is_list(P) andalso P =/= []) of
            true -> P;
            false -> P
        end
    end.

%% Display tuple of published patterns.
xa_trmp_pat_types(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_pat_types(al_cdr(Ps), al_cons(xa_trmp_pat_type(al_car(Ps)), Acc))
    end.

%% Registers a sibling unit's `__xa_impl_meta2` record: a concrete tuple dispatches like a local impl (its
%% helpers named by the shared contract), a parameterized one is recorded for coherence and rejected at
%% instantiation, since its templates are not published; both join the local overlap check.
xa_trmp_seed_impl2(F, Ctx) ->
    Tlow = al_nth(1, F),
    Trec = xa_trmp_trec(Tlow, Ctx),
    Pats = xa_trmp_unpub_pats(al_nth(2, F), nil),
    Tys = xa_trmp_pat_types(al_nth(2, F), nil),
    Tydisp = case al_null(al_cdr(Tys)) of
        true -> xa_tr_ty_show(al_car(Tys));
        false -> xa_trmp_tuple_show(Tys)
    end,
    Binds = xa_trmp_seed_binds(al_nth(5, F), nil),
    Ctx1 = xa_tref_seed_impl(F, Tlow, Trec, Pats, Tys, xa_trmp_note_ip(Tlow, Pats, Tydisp, Ctx)),
    case (Trec =:= nil orelse Trec =:= []) of
        true -> Ctx1;
        false -> case al_pairp(al_nth(4, F)) of
            true -> xa_trmp_reg_pimpl(
                [Tlow, al_nth(0, Trec), Pats, Tys, Tydisp, xa_trmp_seed_ivars(al_nth(4, F), nil), Binds, nil],
                Ctx1
            );
            false -> Ident = xa_trmp_tuple_ident(Tys),
            xa_avl_put(
                ("ab:" ++ xa_tr_k2(Tlow, Ident)),
                Binds,
                xa_tr_reg_impl_methods(
                    al_nth(2, Trec),
                    Tlow,
                    Ident,
                    xa_trmp_tuple_comp(Tys, nil),
                    xa_avl_put(("i:" ++ xa_tr_k2(Tlow, Ident)), Tydisp, Ctx1)
                )
            )
        end
    end.

%% Lowercase supertrait names of one `:super` spec: a bare name, an applied `(Eq a)` header, or a list of applied
%% headers `((Convert a b) (Convert b a))`, prepended to `acc` (interface triggers).
xa_trmp_super_spec_names(Sp, Acc) ->
    case (is_atom(Sp) andalso (not (Sp =:= nil orelse Sp =:= []))) of
        true -> al_cons(string:lowercase(al_str(Sp)), Acc);
        false -> case ((is_list(Sp) andalso Sp =/= []) andalso is_atom(al_car(Sp)) andalso (not al_null(al_car(Sp)))) of
            true -> al_cons(string:lowercase(al_str(al_car(Sp))), Acc);
            false -> case ((is_list(Sp) andalso Sp =/= []) andalso al_pairp(al_car(Sp))) of
                true -> xa_trmp_super_spec_list(Sp, Acc);
                false -> Acc
            end
        end
    end.

%% Names of each applied header of a supertrait list.
xa_trmp_super_spec_list(Es, Acc) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Es)) andalso
            is_atom(al_car(al_car(Es))) andalso
            (not al_null(al_car(al_car(Es))))) of
            true -> xa_trmp_super_spec_list(al_cdr(Es), al_cons(string:lowercase(al_str(al_car(al_car(Es)))), Acc));
            false -> xa_trmp_super_spec_list(al_cdr(Es), Acc)
        end
    end.

%% An old-shape `__xa_impl_meta` record of a sibling (published before the sibling saw the trait's record) for a
%% Wave-T15 trait still joins that trait's overlap and supertrait target list.
xa_trmp_seed_note_old(F, Trec, Ctx) ->
    case al_truthy(xa_trmp_mp_trec_p(Trec)) of
        true -> xa_trmp_note_ip(al_nth(1, F), [[c, al_sym(al_nth(2, F))]], al_nth(2, F), Ctx);
        false -> Ctx
    end.

%% `((var trait-disp ...) ...)` declarations of a seeded parameterized impl.
xa_trmp_seed_ivars(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_seed_ivars(al_cdr(Es), al_cons(al_cons(al_car(al_car(Es)), al_cdr(al_car(Es))), Acc))
    end.

%% `((assoc . type) ...)` bindings of a seeded impl.
xa_trmp_seed_binds(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trmp_seed_binds(al_cdr(Es), al_cons(al_cons(al_car(al_car(Es)), al_nth(1, al_car(Es))), Acc))
    end.

%% Fails when a call would instantiate a parameterized impl seeded from a sibling unit that published no template
%% (`__xa_pimpl_meta`) for it, with the sibling's refusal reason when it recorded one.
xa_trmp_chk_not_seeded(Rec, Tdisp, Tlow, Ctx) ->
    case al_null(al_nth(4, Rec)) of
        true ->
            Why = xa_trxu_pimpl_refusal(Tlow, xa_trmp_patterns_comp(al_nth(0, Rec), nil), Ctx),
            case al_truthy(Why) of
                true -> xa_trxu_refused(Tdisp, al_nth(2, Rec), Why);
                false -> error(("Type error: " ++ (Tdisp ++ (" " ++ (al_nth(2, Rec) ++ " from a sibling unit is a template; instantiating it here needs template transport")))))
            end;
        false -> true
    end.

%% Cross-unit default rule: an impl of a seeded trait defines every defaulted method itself unless the trait's unit
%% published the default (`__xa_tdef_meta`, inherited through `xa-trxu-inherit-x`).
xa_trmp_chk_seeded_defaults(Dl, Seen, Tdisp, Tlow, Ctx) ->
    case al_null((is_list(Dl) andalso Dl =/= [])) of
        true -> true;
        false -> case (al_truthy(xa_sb_has_p(al_car(Dl), Seen)) orelse
            al_truthy(xa_trxu_tdef_known_p(Tlow, al_car(Dl), Ctx)) orelse
            al_truthy(xa_sb_has_p(("tdn:" ++ xa_tr_k2(Tlow, xa_tr_base_name(al_car(Dl)))), Ctx))) of
            true -> xa_trmp_chk_seeded_defaults(al_cdr(Dl), Seen, Tdisp, Tlow, Ctx);
            false -> error(("Impl error: default method " ++ (al_car(Dl) ++ (" of trait " ++ (Tdisp ++ " is defined in another unit; define it in this impl")))))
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

