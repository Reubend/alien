% [Alien pure view (erlang) | 229 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_tr_env_ty/2, xa_tr_env_has_p/2, xa_tr_chk_local/1, xa_tr_params_env/2, xa_tr_pat_env/2, xa_tr_ty_args/2, xa_tr_bind_ty_args/3, xa_tr_vecref_head_p/1, xa_tr_vecref_var/1, xa_tr_case_tag_var/1, xa_tr_case_arm_env/3, xa_tr_name_low/1, xa_tr_rawvar_tys/2, xa_tr_meta_tps/2, xa_tr_add_vtags/5, xa_tr_collect_dmeta/2, xa_tr_rawvar_list/2, xa_tr_collect_dmetas/2, xa_tr_ty_head/1, xa_tr_common_field_ty/4, xa_tr_vtag_field/2, xa_tr_dv_field/3, xa_tr_adt_field_ty/3, xa_tr_unbound_loop/3, xa_tr_inst_ty/3, xa_tr_join_ty/2, xa_tr_quote_ty/1, xa_tr_elem_ty/1, xa_tr_slot_tys/1, xa_tr_pair_tys/1, xa_tr_lit_idx/1, xa_tr_elem_read_head_p/1, xa_tr_elem_read_ty/2, xa_tr_car_ty/1, xa_tr_cdr_ty/1, xa_tr_list_ty_p/1, xa_tr_all_ty_p/2, xa_tr_uniform_ty/2, xa_tr_builtin_ty/2, xa_tr_rec_ty/3, xa_tr_rec_key/2, xa_tr_map_val_ty/3, xa_tr_map_read_ty/5, xa_tr_rec_read_ty/5, xa_tr_call_ty/5, xa_tr_inst_ret/4, xa_tr_unify/4, xa_tr_unify_pairs/3, xa_tr_unify1/4, xa_tr_unify_l/4, xa_tr_unify_params/4, xa_tr_cp_types/4, xa_tr_cp_idents/4, xa_tr_cp_comps/4, xa_tr_zip_env/3, xa_tr_env_tys/3, xa_tr_has_impl_p/4, xa_tr_has_pimpl_p/4, xa_tr_has_cps_p/4, xa_tr_has_traits_p/4, xa_tr_ty_disp_of/2, xa_tr_chk_one_impl/3, xa_tr_chk_impls/3, xa_tr_bind_cps/3, xa_tr_cp_member_p/2, xa_tr_free_tps/3, xa_tr_syms/2, xa_tr_eff_syms/2, xa_tr_subst_params/3, xa_tr_spec_owner_loop/2, xa_tr_enqueue/7, xa_tr_sub_of/1, xa_tr_abs_p/1, xa_tr_tv_bound_p/3, xa_tr_subst_binder/2, xa_tr_subst_plist/2, xa_tr_rw_args/7, xa_tr_rw_body/6, xa_tr_rw_bnds/8, xa_tr_rw_cls/8, xa_tr_rw_case_cls/7, xa_tr_rw_match_cls/6, xa_tr_chk_args/6, xa_tr_stub_ptys/4, xa_tr_stub_params/3, xa_tr_stub_tmps/3, xa_tr_stub_caps/1, xa_tr_stub_call/4, xa_tr_binder_syms/2, xa_tr_impl_hit/4, xa_tr_rw_method/6, xa_tr_rw_method_1/6, xa_tr_rw_bmethod/11, xa_tr_chk_conc_supers/4, xa_tr_chk_tv_traits/3, xa_tr_chk_abs_traits/3, xa_tr_chk_abs_loop/4, xa_tr_chk_entail/5, xa_tr_rw_generic/6, xa_tr_ty_open_p/2, xa_tr_ty_open_loop/2, xa_tr_rw_call/6, xa_tr_rw_lambda/6, xa_tr_values_tys/3, xa_tr_bind_params_env/3, xa_tr_rw_bind/7, xa_tr_rw_uniq/6, xa_tr_rw_mty_marker/6, xa_tr_mty_ty/3, xa_tr_sdx_ty/2, xa_tr_sdx_path/3, xa_tr_sdx_apply/2, xa_tr_mty_clip/2, xa_tr_field_ty/3, xa_tr_rw_uniq_ann/6, xa_tr_rw_form/8, xa_tr_lit_ty/1, xa_tr_rw_expr/5, xa_tr_cnames/4, xa_tr_hdr_cparams/3, xa_tr_chk_traits/4, xa_tr_chk_cparams/3, xa_tr_close_bounds/2, xa_tr_close_bounds_loop/3, xa_tr_push_supers/3, xa_tr_cps_with_supers/3, xa_tr_add_sig/2, xa_tr_collect_sigs/2, xa_tr_macro_names/2, xa_tr_macro_hit/2, xa_tr_macro_hit_ms/4, xa_tr_chk_macro_set/3, xa_tr_chk_macro_collide/2, xa_tr_chk_unqual_imports/3, xa_tr_chk_collisions/2, xa_tr_split_ret/1, xa_tr_rw_prefs/6, xa_tr_rw_ctrs/7, xa_tr_rw_sig_body/8, xa_tr_rw_def/4, xa_tr_make_spec/3, xa_tr_bounds_of/2, xa_tr_low_list/2, xa_tr_abs_tps/3, xa_tr_make_chk/3, xa_tr_drain/3, xa_tr_rw_top/4, xa_tr_rw_top1/3, xa_tr_last_xat/3, xa_tr_gen_qual_names/2, xa_tr_auth_counts/2, xa_tr_auth_priv/2, xa_tr_own_privs/2, xa_tr_auth_mod_loop/5, xa_tr_auth_mod/3, xa_tr_spec_owner_ks/3, xa_tr_own_ks_cons/3, xa_tr_own_ks/3, xa_tr_pass_b/2, xa_tr_pass_b_x/3, xa_mac_seed_struct_meta/2, xa_mac_seed_data_meta/2, xa_mac_meta_tparams/1, xa_mac_seed_is_priv_p/2, xa_mac_seed_pub_vmeta/3, xa_mac_seed_data_meta_vis/3, xa_mac_seed_metas_loop/4, xa_mac_seed_metas/3, xa_expand_macros_seeded/2, xa_expand_macros_seeded_x/6, xa_expand_seeded_pre_b/3, xa_prep_std_name_p/1, xa_std_twin_name_p/1, xa_prep_std_private_names/2, xa_prep_first_private_def/2, xa_prep_def_head_p/1, xa_prep_user_std_defs/2, xa_prep_std_missing/2, xa_prep_first_std_def/1, xa_prep_shadow_names/2, xa_prep_delim_p/2, xa_prep_rename_loop/4, xa_prep_rename_all/2, xa_bi_alias_p/1, xa_bi_name/1, xa_extern_c_p/2, xa_prep_rename_sub_loop/5, xa_prep_std_forms/1, xa_prep_std_forms_sn/1, xa_prep_has_xa_def_p/1, xa_prep_check_reserved_std/1, xa_prep_embed_std/1, xa_nvl_has_vec_list/2, xa_nvl_has_vec/1, xa_nvl_push_vec_elems/4, xa_nvl_rev_kids/2, xa_nvl_pk3/6, xa_nvl_list_len/2, xa_nvl_list_tail/1, xa_nvl_pop_n/3, xa_nvl_same_p/2, xa_nvl_f64_atom/2, xa_nvl_vec_mode/1, xa_nvl_modes/2, xa_nvl_visit_qq_pair/4, xa_nvl_visit_pair/4, xa_nvl_visit/4, xa_nvl_loop/2, xa_norm_vec_lits/1, xa_pub_std_name_p/1, xa_forms_use_std_p/1, xa_fe_flag_set/3, xa_fe_case_keys_has_vec/2, xa_fe_match_pats_has_vec/2, xa_chk_let_bnds_raw/2, xa_chk_cond_cls_raw/2, xa_chk_case_cls_raw/2, xa_fe_scan_expr/2, xa_fe_scan_defun/4, xa_fe_scan_form_b/6, xa_fe_scan_form/6, xa_nvl_forms_loop/3, xa_nvl_forms/1, xa_fe_scan_loop/2, xa_fe_scan_forms_opts/2, xa_fe_scan_rev_forms/4, xa_nvl_apply_tagged/2, xa_prep_forms_opts/3, xa_prep_forms_with/2]).

%% Returns the recorded gradual type of a local binding, or nil when it is unknown.
xa_tr_env_ty(Nm, Env) ->
    Hit = xa_avl_get(Nm, Env),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false -> al_cdr(Hit)
    end.

%% Tests whether a name is bound by an enclosing parameter, `let` or `lambda` binder, which shadows
%% both trait methods and constrained generics in head position.
xa_tr_env_has_p(Nm, Env) ->
    (not al_null(xa_avl_get(Nm, Env))).

%% Rejects a local binder taking a reserved `__xat_` name: locals shadow globals in head position, so such a
%% binder would capture the impl helper or specialization calls Pass B writes inside its scope.
xa_tr_chk_local(Nm) ->
    case al_truthy(xa_tr_reserved_name_p(Nm)) of
        true -> error(("Trait error: forbidden internal compiler name " ++ (Nm ++ ": the __xat_ prefix is reserved for trait lowering")));
        false -> Nm
    end.

%% Binds every parameter of a definition or lambda to its declared type for call-site inference.
xa_tr_params_env(Ps, Env) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            P = al_car(Ps),
            Nm = case is_atom(P) of
                true -> xa_tr_chk_local(string:lowercase(al_str(P)));
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> xa_tr_chk_local(string:lowercase(al_str(al_car(P))));
                    false -> nil
                end
            end,
            Ty = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> al_nth(1, P);
                false -> nil
            end,
            xa_tr_params_env(
                al_cdr(Ps),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Env;
                    false -> xa_avl_put(Nm, Ty, Env)
                end
            )
    end.

%% Binds every symbol of a `match` pattern as an unknown local so pattern binders shadow trait methods.
xa_tr_pat_env(Stk, Env) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Env;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xa_tr_pat_env(Rem, Env);
                false -> case is_atom(X) of
                    true -> xa_tr_pat_env(Rem, xa_avl_put(xa_tr_chk_local(string:lowercase(al_str(X))), nil, Env));
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_tr_pat_env([al_car(X) | al_cons(al_cdr(X), Rem)], Env);
                        false -> xa_tr_pat_env(Rem, Env)
                    end
                end
            end
    end.

%% Type arguments a scrutinee type supplies to its own declared type parameters: `(Box i64)` at owner `box`
%% yields `(i64)`, a bare `Box` or an unrelated type yields nil, leaving every parameter unbound.
xa_tr_ty_args(Ty, Owner) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xa_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= Owner)) of
        true -> al_cdr(Ty);
        false -> nil
    end.

%% Binds a user type's declared parameters to the scrutinee's type arguments, stopping at the shorter list.
xa_tr_bind_ty_args(Tps, Tys, Acc) ->
    case (al_null((is_list(Tps) andalso Tps =/= [])) orelse al_null((is_list(Tys) andalso Tys =/= []))) of
        true -> Acc;
        false -> xa_tr_bind_ty_args(al_cdr(Tps), al_cdr(Tys), xa_avl_put(al_car(Tps), al_car(Tys), Acc))
    end.

%% Tests whether a call head reads a vector slot, the shape the ADT `match` expansion emits for a field.
xa_tr_vecref_head_p(Hn) ->
    xa_str_in(Hn, "vec-ref", "__xa_b_vec-ref").

%% Lowercase name of the variable a constant-index vector read targets, or nil for any other expression.
xa_tr_vecref_var(E) ->
    case ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        al_truthy(xa_proper_list_p(E)) andalso
        al_truthy(xa_tr_vecref_head_p(string:lowercase(al_str(al_car(E))))) andalso
        al_pairp(al_cdr(E)) andalso
        is_atom(al_nth(1, E)) andalso
        (not al_null(al_nth(1, E))) andalso
        al_pairp(al_cdr(al_cdr(E))) andalso
        is_number(al_nth(2, E)) andalso
        al_null(is_float(al_nth(2, E)))) of
        true -> string:lowercase(al_str(al_nth(1, E)));
        false -> nil
    end.

%% Scrutinee variable of the tag-extraction expression the ADT `match` expansion puts in `case` key position
%% (`(if (and (vecp v) ...) (vec-ref v 0) -1)`), or nil for an ordinary `case`.
xa_tr_case_tag_var(E) ->
    case ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (string:lowercase(al_str(al_car(E))) =:= "if") andalso
        al_pairp(al_cdr(E)) andalso
        al_pairp(al_cdr(al_cdr(E)))) of
        true ->
            V = xa_tr_vecref_var(al_nth(2, E)),
            case (al_truthy(V) andalso (al_nth(2, al_nth(2, E)) =:= 0)) of
                true -> V;
                false -> nil
            end;
        false -> nil
    end.

%% Extends a `case` arm's environment with the single ADT tag it selects, under a key no source name can take.
xa_tr_case_arm_env(Sv, Keys, Env) ->
    case (al_truthy(Sv) andalso
        (is_list(Keys) andalso Keys =/= []) andalso
        al_truthy(xa_proper_list_p(Keys)) andalso
        is_number(al_car(Keys)) andalso
        al_null(is_float(al_car(Keys))) andalso
        al_null(al_cdr(Keys))) of
        true -> xa_avl_put((" ?tag:" ++ Sv), al_car(Keys), Env);
        false -> Env
    end.

%% Lowercase name of a metadata entry's variant, which arrives as a string or a symbol.
xa_tr_name_low(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> case is_list(X) of
            true -> string:lowercase(X);
            false -> case is_atom(X) of
                true -> string:lowercase(al_str(X));
                false -> nil
            end
        end
    end.

%% Declared field types of one variant of an expanded `__xa_data_meta`, by variant name.
xa_tr_rawvar_tys(Vname, Rvs) ->
    case al_null((is_list(Rvs) andalso Rvs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Rvs)) andalso (xa_tr_name_low(al_car(al_car(Rvs))) =:= Vname)) of
            true -> al_cdr(al_car(Rvs));
            false -> xa_tr_rawvar_tys(Vname, al_cdr(Rvs))
        end
    end.

%% Normalizes a metadata type-parameter list into lowercase names.
xa_tr_meta_tps(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tr_meta_tps(al_cdr(Xs), al_cons(xa_tr_name_low(al_car(Xs)), Acc))
    end.

%% Records `(owner tparams field-types)` under each variant's runtime tag.
xa_tr_add_vtags(Vm, Rvs, Owner, Tps, Ctx) ->
    case al_null((is_list(Vm) andalso Vm =/= [])) of
        true -> Ctx;
        false ->
            Ve = al_car(Vm),
            Vname = case (is_list(Ve) andalso Ve =/= []) of
                true -> xa_tr_name_low(al_nth(0, Ve));
                false -> nil
            end,
            Tag = case ((is_list(Ve) andalso Ve =/= []) andalso
                al_pairp(al_cdr(Ve)) andalso
                is_number(al_nth(1, Ve)) andalso
                al_null(is_float(al_nth(1, Ve)))) of
                true -> al_nth(1, Ve);
                false -> nil
            end,
            xa_tr_add_vtags(
                al_cdr(Vm),
                Rvs,
                Owner,
                Tps,
                case ((Vname =:= nil orelse Vname =:= []) orelse (Tag =:= nil orelse Tag =:= [])) of
                    true -> Ctx;
                    false -> xa_avl_put(("vtag:" ++ al_str(Tag)), [Owner, Tps, xa_tr_rawvar_tys(Vname, Rvs)], Ctx)
                end
            )
    end.

%% Indexes one expanded `__xa_data_meta` by variant tag, the only handle Pass B has on a lowered ADT pattern,
%% and by owning type so a field read the arm's tag does not cover can still resolve when every variant
%% declares the same type there (always so for the single-variant ADTs a nested pattern leaves untagged).
xa_tr_collect_dmeta(F, Ctx) ->
    Owner = xa_tr_name_low(al_nth(1, F)),
    Tps = xa_tr_meta_tps(
        case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F)))))) of
            true -> al_nth(5, F);
            false -> nil
        end,
        nil
    ),
    Rvs = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F))))))) of
        true -> al_nth(6, F);
        false -> nil
    end,
    case (Owner =:= nil orelse Owner =:= []) of
        true -> Ctx;
        false ->
            xa_tr_add_vtags(
                al_nth(3, F),
                Rvs,
                Owner,
                Tps,
                xa_avl_put(("dv:" ++ Owner), [Tps, xa_tr_rawvar_list(Rvs, nil)], Ctx)
            )
    end.

%% Field-type lists of every variant of an expanded `__xa_data_meta`, in declaration order.
xa_tr_rawvar_list(Rvs, Acc) ->
    case al_null((is_list(Rvs) andalso Rvs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_tr_rawvar_list(
                al_cdr(Rvs),
                al_cons(case al_pairp(al_car(Rvs)) of
                    true -> al_cdr(al_car(Rvs));
                    false -> nil
                end, Acc)
            )
    end.

%% Collects every expanded ADT's variant tags before Pass B rewrites the program.
xa_tr_collect_dmetas(Forms, Ctx) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Ctx;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                is_list(al_nth(1, F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "__xa_data_meta") andalso
                al_pairp(al_cdr(al_cdr(al_cdr(F))))) of
                true -> xa_tr_collect_dmetas(al_cdr(Forms), xa_tr_collect_dmeta(F, Ctx));
                false -> xa_tr_collect_dmetas(al_cdr(Forms), Ctx)
            end
    end.

%% Lowercase head name of a type expression: `box` for both `Box` and `(Box i64)`.
xa_tr_ty_head(Ty) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> string:lowercase(al_str(Ty));
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty)))) of
                true -> string:lowercase(al_str(al_car(Ty)));
                false -> nil
            end
        end
    end.

%% Field type every variant declares at index `i`, or nil when one lacks that field or they disagree.
xa_tr_common_field_ty(Vs, I, Cur, First) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> case al_truthy(First) of
            true -> nil;
            false -> Cur
        end;
        false -> Fty = xa_nth_safe(I, al_car(Vs)),
        case (Fty =:= nil orelse Fty =:= []) of
            true -> nil;
            false -> case ((First =:= nil orelse First =:= []) andalso al_null((xa_tr_ty_key(Fty) =:= xa_tr_ty_key(Cur)))) of
                true -> nil;
                false -> xa_tr_common_field_ty(al_cdr(Vs), I, Fty, nil)
            end
        end
    end.

%% `(owner tparams field-type)` of the field at index `i` of the variant the arm's tag selected.
xa_tr_vtag_field(Vt, I) ->
    Fty = xa_nth_safe(I, al_nth(2, Vt)),
    case (Fty =:= nil orelse Fty =:= []) of
        true -> nil;
        false -> [al_nth(0, Vt), al_nth(1, Vt), Fty]
    end.

%% The same, resolved from the scrutinee's own ADT type when every variant agrees at index `i`.
xa_tr_dv_field(Owner, I, Ctx) ->
    H = case (Owner =:= nil orelse Owner =:= []) of
        true -> nil;
        false -> xa_avl_get(("dv:" ++ Owner), Ctx)
    end,
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false ->
            Fty = xa_tr_common_field_ty(al_nth(1, al_cdr(H)), I, nil, true),
            case (Fty =:= nil orelse Fty =:= []) of
                true -> nil;
                false -> [Owner, al_nth(0, al_cdr(H)), Fty]
            end
    end.

%% Type of the ADT field a lowered `match` arm reads with `(vec-ref <scrutinee> <k>)`: the arm's tag names the
%% variant and the scrutinee's own type supplies its type arguments. nil whenever the shape, the variant or
%% the instantiation is unknown, which leaves the binding untyped exactly as before. A typed field-read marker
%% (`xa-mac-adt-fld-proj`) is seen through to the read it wraps.
xa_tr_adt_field_ty(E0, Env, Ctx) ->
    E = case ((is_list(E0) andalso E0 =/= []) andalso
        (al_car(E0) =:= '__xa_uniq') andalso
        al_truthy(xa_gtyp_mfld_spec(al_cdr(E0)))) of
        true -> al_nth(2, E0);
        false -> E0
    end,
    V = xa_tr_vecref_var(E),
    I = case (V =:= nil orelse V =:= []) of
        true -> -1;
        false -> (al_nth(2, E) - 1)
    end,
    case (I < 0) of
        true -> nil;
        false ->
            Vty = xa_tr_env_ty(V, Env),
            Th = xa_avl_get((" ?tag:" ++ V), Env),
            Vt = case (Th =:= nil orelse Th =:= []) of
                true -> nil;
                false -> xa_avl_get(("vtag:" ++ al_str(al_cdr(Th))), Ctx)
            end,
            Fr = case (Vt =:= nil orelse Vt =:= []) of
                true -> xa_tr_dv_field(xa_tr_ty_head(Vty), I, Ctx);
                false -> xa_tr_vtag_field(al_cdr(Vt), I)
            end,
            case (Fr =:= nil orelse Fr =:= []) of
                true -> nil;
                false ->
                    Tps = al_nth(1, Fr),
                    xa_tr_inst_ty(
                        al_nth(2, Fr),
                        xa_tr_bind_ty_args(Tps, xa_tr_ty_args(Vty, al_nth(0, Fr)), nil),
                        xa_str_list_to_avl(Tps, nil)
                    )
            end
    end.

%% Keeps the type parameters of `tpset` that `tyenv` leaves unbound.
xa_tr_unbound_loop(Ks, Tyenv, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case al_null(xa_avl_get(al_car(Ks), Tyenv)) of
            true -> xa_tr_unbound_loop(al_cdr(Ks), Tyenv, xa_avl_put(al_car(Ks), true, Acc));
            false -> xa_tr_unbound_loop(al_cdr(Ks), Tyenv, Acc)
        end
    end.

%% Instantiates a declared type over its own type parameters `tpset` bound by `tyenv`, or nil when it mentions a
%% parameter that stays unbound. Openness is decided before substitution, so an argument type that is one of
%% the caller's own type variables (a constrained generic's template check, where `a` may meet an ADT's `a`) is
%% never mistaken for an unbound parameter of the callee.
xa_tr_inst_ty(Raw, Tyenv, Tpset) ->
    case al_truthy(xa_tr_ty_open_p(Raw, xa_tr_unbound_loop(xa_avl_keys_stk([Tpset], nil), Tyenv, nil))) of
        true -> nil;
        false -> xa_tr_subst_env(Raw, Tyenv)
    end.

%% Joins the result types of two branches: identical types survive, anything else widens to unknown.
xa_tr_join_ty(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> nil;
        false -> case (B =:= nil orelse B =:= []) of
            true -> nil;
            false -> case (xa_tr_ty_key(A) =:= xa_tr_ty_key(B)) of
                true -> A;
                false -> nil
            end
        end
    end.

%% Type of a quoted datum, so dispatch resolves on quoted literal arguments too. `'t` is the boolean `t` and types
%% as `bool`, exactly as the typechecker (`xa-gtyp-quote-eval`) and the evaluator see it, never as `sym`.
xa_tr_quote_ty(Args) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            Q = al_car(Args),
            case (Q =:= nil orelse Q =:= []) of
                true -> nil;
                false -> case (Q =:= true) of
                    true -> bool;
                    false -> case is_list(Q) of
                        true -> str;
                        false -> case is_float(Q) of
                            true -> f64;
                            false -> case is_number(Q) of
                                true -> case al_truthy(xa_fixnum_fits(Q)) of
                                    true -> i64;
                                    false -> nil
                                end;
                                false -> case is_atom(Q) of
                                    true -> sym;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Element type of a `(list T)`, `(vec T)`, `(vec T N)` or `(pvec T)` container, used to see through `car` and
%% every constant-index element read. A fixed-size `(vec T N)` carries the same element type as `(vec T)`.
xa_tr_elem_ty(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xa_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        al_truthy(xa_str_in(string:lowercase(al_str(al_car(Ty))), "list", "vec", "pvec")) andalso
        ((xa_list_len(Ty) =:= 2) orelse
            ((xa_list_len(Ty) =:= 3) andalso (string:lowercase(al_str(al_car(Ty))) =:= "vec")))) of
        true -> al_nth(1, Ty);
        false -> nil
    end.

%% Component types of a positionally typed container: the two sides of a `(pair A B)` or the slots of a
%% `(tuple T0 T1 ...)`. nil for every other type expression, element containers included.
xa_tr_slot_tys(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xa_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty))) andalso
        al_truthy(xa_str_in(string:lowercase(al_str(al_car(Ty))), "pair", "tuple")) andalso
        al_pairp(al_cdr(Ty))) of
        true -> al_cdr(Ty);
        false -> nil
    end.

%% The two component types of a `(pair A B)`, nil for anything else: the shape `car` and `cdr` take apart.
xa_tr_pair_tys(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xa_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty))) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= "pair") andalso
        (xa_list_len(Ty) =:= 3)) of
        true -> al_cdr(Ty);
        false -> nil
    end.

%% Literal index of a constant-index element read `(at v 0)`, or -1 when the second argument is not a
%% non-negative fixnum literal; only a literal index can name a slot of a `pair` or `tuple`.
xa_tr_lit_idx(Args) ->
    I = xa_nth_safe(1, Args),
    case (is_number(I) andalso al_null(is_float(I)) andalso (I >= 0)) of
        true -> I;
        false -> -1
    end.

%% Call heads that read one element of a typed container: the slot readers `alien-verify` sees through, so a
%% receiver inferred here matches the one the verifier infers for the same call. `pvec-ref` is the persistent
%% vector's own reader, which `at` is statically rejected on.
xa_tr_elem_read_head_p(Hn) ->
    xa_str_in(Hn, "vec-ref", "at", "vec-get-or", "pvec-ref", "pvec-get", "pvec-get-or", "list-head-or").

%% Type one element read yields: the element type of a `(list T)` / `(vec T)` / `(vec T N)` / `(pvec T)`, or the
%% component a literal index selects inside a `(pair A B)` or `(tuple T0 ...)`. nil when the container type, or
%% the index into a positional one, is unknown, which leaves the call untyped exactly as before.
xa_tr_elem_read_ty(Cty, Args) ->
    E = xa_tr_elem_ty(Cty),
    case (not (E =:= nil orelse E =:= [])) of
        true -> E;
        false ->
            Slots = xa_tr_slot_tys(Cty),
            I = xa_tr_lit_idx(Args),
            case ((Slots =:= nil orelse Slots =:= []) orelse (I < 0)) of
                true -> nil;
                false -> xa_nth_safe(I, Slots)
            end
    end.

%% Type `car` reads: the element type of a container, or the left side of a `(pair A B)`.
xa_tr_car_ty(Cty) ->
    E = xa_tr_elem_ty(Cty),
    case (not (E =:= nil orelse E =:= [])) of
        true -> E;
        false ->
            P = xa_tr_pair_tys(Cty),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> al_nth(0, P)
            end
    end.

%% Type `cdr` reads: a `(list T)` spine keeps its own type and a `(pair A B)` yields `B`. A vector or tuple tail
%% has no type expression of its own, so it stays unknown.
xa_tr_cdr_ty(Cty) ->
    case al_truthy(xa_tr_list_ty_p(Cty)) of
        true -> Cty;
        false ->
            P = xa_tr_pair_tys(Cty),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> al_nth(1, P)
            end
    end.

%% Tests whether a type expression is a `(list T)` spine that `cdr` preserves.
xa_tr_list_ty_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= "list")).

%% Tests whether every type of a list equals `want`, used by the numeric builtin rules.
xa_tr_all_ty_p(Tys, Want) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (al_truthy(al_car(Tys)) andalso (xa_tr_ty_key(al_car(Tys)) =:= Want)) of
            true -> xa_tr_all_ty_p(al_cdr(Tys), Want);
            false -> nil
        end
    end.

%% The one type every element of an argument list shares, or nil when any is unknown or two disagree.
xa_tr_uniform_ty(Tys, First) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> First;
        false -> case al_null(al_car(Tys)) of
            true -> nil;
            false -> case (First =:= nil orelse First =:= []) of
                true -> xa_tr_uniform_ty(al_cdr(Tys), al_car(Tys));
                false -> case (xa_tr_ty_key(al_car(Tys)) =:= xa_tr_ty_key(First)) of
                    true -> xa_tr_uniform_ty(al_cdr(Tys), First);
                    false -> nil
                end
            end
        end
    end.

%% Conservative result types of the builtins monomorphization must see through to resolve dispatch.
xa_tr_builtin_ty(Hn, Tys) ->
    case al_truthy(xa_str_in(Hn, "len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte")) of
        true -> i64;
        false -> case al_truthy(xa_str_in(Hn, "cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp")) of
            true -> str;
            false -> case (Hn =:= "sym") of
                true -> sym;
                false -> case al_truthy(xa_str_in(
                    Hn,
                    "null",
                    "pairp",
                    "vecp",
                    "mapp",
                    "numberp",
                    "stringp",
                    "symbolp",
                    "f64p",
                    "not",
                    "equal",
                    "eq",
                    "<",
                    ">",
                    "<=",
                    ">=",
                    "=",
                    "fx<",
                    "fx>",
                    "fx<=",
                    "fx>=",
                    "fx=",
                    "f64<",
                    "f64>",
                    "f64="
                )) of
                    true -> bool;
                    false -> case al_truthy(xa_str_in(Hn, "f64+", "f64-", "f64*", "f64/", "float")) of
                        true -> f64;
                        false -> case (Hn =:= "list") of
                            true -> U = xa_tr_uniform_ty(Tys, nil),
                            case (U =:= nil orelse U =:= []) of
                                true -> nil;
                                false -> [list, U]
                            end;
                            false -> case (Hn =:= "vec") of
                                true -> U_1 = xa_tr_uniform_ty(Tys, nil),
                                case (U_1 =:= nil orelse U_1 =:= []) of
                                    true -> nil;
                                    false -> [vec, U_1]
                                end;
                                false -> case al_truthy(xa_str_in(Hn, "+", "-", "*")) of
                                    true -> case al_truthy(xa_tr_all_ty_p(Tys, "i64")) of
                                        true -> i64;
                                        false -> case al_truthy(xa_tr_all_ty_p(Tys, "f64")) of
                                            true -> f64;
                                            false -> nil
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

%% Resolves `ty` to a `(record ...)` / `(!record ...)` form, expanding top-level type aliases not shadowed by `tps`.
xa_tr_rec_ty(Ty, Tps, Ctx) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> case al_truthy(xa_rec_type_p(Ty)) of
            true -> Ty;
            false -> case al_null(xa_avl_get(" ?ta", Ctx)) of
                true -> nil;
                false -> Tvs = case (Tps =:= nil orelse Tps =:= []) of
                    true -> nil;
                    false -> xa_avl_keys_stk([Tps], nil)
                end,
                Et = xa_tr_exp_ty(Ty, Tvs, Ctx),
                case al_truthy(xa_rec_type_p(Et)) of
                    true -> Et;
                    false -> nil
                end
            end
        end
    end.

%% Keyword name `":k"` pinned by a record lookup's literal key argument or its singleton type, else nil.
xa_tr_rec_key(Arg, Kt) ->
    case ((is_list(Arg) andalso Arg =/= []) andalso
        is_atom(al_car(Arg)) andalso
        (string:lowercase(al_str(al_car(Arg))) =:= "quote") andalso
        al_pairp(al_cdr(Arg))) of
        true -> xa_rec_kw_name(al_nth(1, Arg));
        false -> case ((is_list(Kt) andalso Kt =/= []) andalso
            is_atom(al_car(Kt)) andalso
            (string:lowercase(al_str(al_car(Kt))) =:= "quote") andalso
            al_pairp(al_cdr(Kt))) of
            true -> xa_rec_kw_name(al_nth(1, Kt));
            false -> nil
        end
    end.

%% Value type `V` of a typed `(map K V)` / `(!map K V)` / `(&map K V)` (expanding type aliases), or nil.
xa_tr_map_val_ty(Ty, Tps, Ctx) ->
    Et = case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xa_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty)) andalso
            (xa_list_len(Ty) =:= 3) andalso
            al_truthy(xa_str_in(string:lowercase(al_str(al_car(Ty))), "map", "!map", "&map"))) of
            true -> Ty;
            false -> case al_null(xa_avl_get(" ?ta", Ctx)) of
                true -> nil;
                false -> Tvs = case (Tps =:= nil orelse Tps =:= []) of
                    true -> nil;
                    false -> xa_avl_keys_stk([Tps], nil)
                end,
                xa_tr_exp_ty(Ty, Tvs, Ctx)
            end
        end
    end,
    case ((is_list(Et) andalso Et =/= []) andalso
        al_truthy(xa_proper_list_p(Et)) andalso
        is_atom(al_car(Et)) andalso
        (xa_list_len(Et) =:= 3) andalso
        al_truthy(xa_str_in(string:lowercase(al_str(al_car(Et))), "map", "!map", "&map"))) of
        true -> xa_trat_fix_ty(al_nth(2, Et), Tps, Ctx);
        false -> nil
    end.

%% Value type inferred for `(get|map-get|get-or|map-get-or m k [d])` when `m` is a typed `(map K V)`:
%% `(? V)` for `get`/`map-get` or a literal-`nil` default, `V` for `get-or`/`map-get-or` when the default agrees.
xa_tr_map_read_ty(IsOr, Tys, Args, Tps, Ctx) ->
    Vt = case (is_list(Tys) andalso Tys =/= []) of
        true -> xa_tr_map_val_ty(al_car(Tys), Tps, Ctx);
        false -> nil
    end,
    case (Vt =:= nil orelse Vt =:= []) of
        true -> nil;
        false ->
            IsOpt = ((is_list(Vt) andalso Vt =/= []) andalso
                is_atom(al_car(Vt)) andalso
                (string:lowercase(al_str(al_car(Vt))) =:= "?")),
            Darg = xa_nth_safe(2, Args),
            Dty = xa_nth_safe(2, Tys),
            case ((IsOr =:= nil orelse IsOr =:= []) orelse (Darg =:= nil orelse Darg =:= [])) of
                true -> case al_truthy(IsOpt) of
                    true -> Vt;
                    false -> ['?', Vt]
                end;
                false -> case ((Dty =:= nil orelse Dty =:= []) orelse (xa_tr_ty_key(Dty) =:= xa_tr_ty_key(Vt))) of
                    true -> Vt;
                    false -> nil
                end
            end
    end.

%% Field or value type inferred for `(get r k)` / `(map-get r k)` (`is-or` nil) or `(get-or r k d)` /
%% `(map-get-or r k d)` (`is-or` t) on a record type (including aliases) or a typed `(map K V)`.
xa_tr_rec_read_ty(IsOr, Tys, Args, Tps, Ctx) ->
    Rty = case (is_list(Tys) andalso Tys =/= []) of
        true -> xa_tr_rec_ty(al_car(Tys), Tps, Ctx);
        false -> nil
    end,
    K = case (Rty =:= nil orelse Rty =:= []) of
        true -> nil;
        false -> xa_tr_rec_key(xa_nth_safe(1, Args), xa_nth_safe(1, Tys))
    end,
    F = case (K =:= nil orelse K =:= []) of
        true -> nil;
        false -> xa_rec_field_of(xa_rec_p_fields(xa_rec_parse(Rty)), K)
    end,
    case (F =:= nil orelse F =:= []) of
        true ->
            case (Rty =:= nil orelse Rty =:= []) of
                true -> xa_tr_map_read_ty(IsOr, Tys, Args, Tps, Ctx);
                false -> nil
            end;
        false ->
            Ft = xa_trat_fix_ty(al_nth(2, F), Tps, Ctx),
            Req = al_nth(1, F),
            Opt = ((Req =:= nil orelse Req =:= []) andalso
                ((IsOr =:= nil orelse IsOr =:= []) orelse al_null(xa_nth_safe(2, Args)))),
            case (al_truthy(Opt) andalso
                al_null(((is_list(Ft) andalso Ft =/= []) andalso
                    is_atom(al_car(Ft)) andalso
                    (string:lowercase(al_str(al_car(Ft))) =:= "?")))) of
                true -> ['?', Ft];
                false -> Ft
            end
    end.

%% Result type of an ordinary call: a declared return type, a constructor, an accessor, a container element read,
%% a structural record field read or a builtin. A plain generic's open return type (an ADT accessor's `a`) is
%% instantiated from the argument types at this call site, so reading a field of a `(Box i64)` yields `i64` and a
%% trait method can dispatch on it. `args` carries the call's own arguments, the only place a literal slot index
%% or record key can be read from.
xa_tr_call_ty(Hn0, Tys, Args, Tps, Ctx) ->
    Hn = xa_bi_name(Hn0),
    Fh = xa_avl_get(("f:" ++ Hn0), Ctx),
    Mk = xa_avl_get(("mk:" ++ Hn0), Ctx),
    Vr = xa_avl_get(("var:" ++ Hn0), Ctx),
    Ac = xa_avl_get(("acc:" ++ Hn0), Ctx),
    case (not (Fh =:= nil orelse Fh =:= [])) of
        true -> Rec = al_cdr(Fh),
        case al_null(al_nth(2, Rec)) of
            true -> al_nth(1, Rec);
            false -> xa_tr_inst_ret(al_nth(3, Rec), al_nth(0, Rec), Tys, al_nth(2, Rec))
        end;
        false -> case (not (Mk =:= nil orelse Mk =:= [])) of
            true -> al_sym(al_cdr(Mk));
            false -> case (not (Vr =:= nil orelse Vr =:= [])) of
                true -> al_sym(al_cdr(Vr));
                false -> case (not (Ac =:= nil orelse Ac =:= [])) of
                    true -> al_cdr(Ac);
                    false -> case ((Hn =:= "car") andalso (is_list(Tys) andalso Tys =/= [])) of
                        true -> xa_tr_car_ty(al_car(Tys));
                        false -> case ((Hn =:= "cdr") andalso (is_list(Tys) andalso Tys =/= [])) of
                            true -> xa_tr_cdr_ty(al_car(Tys));
                            false -> case (al_truthy(xa_tr_elem_read_head_p(Hn)) andalso (is_list(Tys) andalso Tys =/= [])) of
                                true -> xa_tr_elem_read_ty(al_car(Tys), Args);
                                false -> case (al_truthy(xa_str_in(Hn, "get", "map-get")) andalso (xa_list_len(Args) =:= 2)) of
                                    true -> xa_tr_rec_read_ty(nil, Tys, Args, Tps, Ctx);
                                    false -> case (al_truthy(xa_str_in(Hn, "get-or", "map-get-or")) andalso (xa_list_len(Args) =:= 3)) of
                                        true -> xa_tr_rec_read_ty(true, Tys, Args, Tps, Ctx);
                                        false -> xa_trxu_xf_ty(Hn0, Hn, Tys, Ctx)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Instantiates a generic function's declared return type from one call site's argument types; nil when the
%% result still mentions an unbound type parameter, exactly as an unannotated return does.
xa_tr_inst_ret(Rawret, Ps, Tys, Tpset) ->
    case (Rawret =:= nil orelse Rawret =:= []) of
        true -> nil;
        false -> xa_tr_inst_ty(Rawret, xa_tr_unify_params(Ps, Tys, Tpset, nil), Tpset)
    end.

%% Binds a type parameter to the first concrete argument type that reaches its declared position.
xa_tr_unify(Pat, Ty, Tpset, Tyenv) ->
    case (Pat =:= nil orelse Pat =:= []) of
        true -> Tyenv;
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> Tyenv;
            false -> case is_atom(Pat) of
                true -> S = string:lowercase(al_str(Pat)),
                case (al_truthy(xa_sb_has_p(S, Tpset)) andalso al_null(xa_avl_get(S, Tyenv))) of
                    true -> xa_avl_put(S, Ty, Tyenv);
                    false -> Tyenv
                end;
                false -> case (al_truthy(xa_rec_type_p(Pat)) andalso al_truthy(xa_rec_type_p(Ty))) of
                    true -> xa_tr_unify_pairs(xa_trmp_rec_pairs(Pat, Ty, nil), Tpset, Tyenv);
                    false -> case ((is_list(Pat) andalso Pat =/= []) andalso (is_list(Ty) andalso Ty =/= [])) of
                        true -> xa_tr_unify_l(al_cdr(Pat), al_cdr(Ty), Tpset, xa_tr_unify1(al_car(Pat), al_car(Ty), Tpset, Tyenv));
                        false -> Tyenv
                    end
                end
            end
        end
    end.

%% Unifies label-aligned `(pattern . type)` field pairs of two record types (records are order-insensitive).
xa_tr_unify_pairs(Prs, Tpset, Tyenv) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> Tyenv;
        false ->
            xa_tr_unify_pairs(
                al_cdr(Prs),
                Tpset,
                xa_tr_unify1(al_car(al_car(Prs)), al_cdr(al_car(Prs)), Tpset, Tyenv)
            )
    end.

%% Indirection keeping `xa-tr-unify` free of non-tail direct self-recursion.
xa_tr_unify1(Pat, Ty, Tpset, Tyenv) ->
    xa_tr_unify(Pat, Ty, Tpset, Tyenv).

%% Unifies the tails of two type expressions position by position.
xa_tr_unify_l(Ps, Ts, Tpset, Tyenv) ->
    case ((is_list(Ps) andalso Ps =/= []) andalso (is_list(Ts) andalso Ts =/= [])) of
        true -> xa_tr_unify_l(al_cdr(Ps), al_cdr(Ts), Tpset, xa_tr_unify1(al_car(Ps), al_car(Ts), Tpset, Tyenv));
        false -> Tyenv
    end.

%% Unifies every declared parameter type of a constrained generic with its inferred argument type.
xa_tr_unify_params(Ps, Tys, Tpset, Tyenv) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Tyenv;
        false ->
            Pty = case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
                true -> al_nth(1, al_car(Ps));
                false -> nil
            end,
            Aty = case (is_list(Tys) andalso Tys =/= []) of
                true -> al_car(Tys);
                false -> nil
            end,
            xa_tr_unify_params(
                al_cdr(Ps),
                case (is_list(Tys) andalso Tys =/= []) of
                    true -> al_cdr(Tys);
                    false -> nil
                end,
                Tpset,
                xa_tr_unify(Pty, Aty, Tpset, Tyenv)
            )
    end.

%% Resolves each constrained type parameter to the concrete type the call site inferred.
xa_tr_cp_types(Cps, Tyenv, Fname, Acc) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(al_car(Cps)),
            Hit = xa_avl_get(Nm, Tyenv),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> error(("Type error: cannot infer type argument " ++ (Nm ++ (" of constrained generic " ++ Fname))));
                false -> xa_tr_cp_types(al_cdr(Cps), Tyenv, Fname, al_cons(al_cdr(Hit), Acc))
            end
    end.

%% Rejects a type argument that cannot key one generated specialization, and returns the canonical identity of
%% each: a named type's own name, or the structural key of a constructor application such as `(list i64)`.
xa_tr_cp_idents(Tys, Cps, Fname, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = xa_tr_ty_ident(al_car(Tys)),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> error(("Type error: type " ++ (xa_tr_ty_show(al_car(Tys)) ++ (" cannot instantiate type parameter " ++ (al_car(al_car(Cps)) ++ (" of " ++ Fname))))));
                false -> xa_tr_cp_idents(al_cdr(Tys), al_cdr(Cps), Fname, al_cons(Nm, Acc))
            end
    end.

%% The mangled name component of each type argument of one instantiation, in declaration order.
xa_tr_cp_comps(Tys, Cps, Fname, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false ->
            C = xa_tr_ty_comp(al_car(Tys)),
            case (C =:= nil orelse C =:= []) of
                true -> error(("Type error: type " ++ (xa_tr_ty_show(al_car(Tys)) ++ (" cannot instantiate type parameter " ++ (al_car(al_car(Cps)) ++ (" of " ++ Fname))))));
                false -> xa_tr_cp_comps(al_cdr(Tys), al_cdr(Cps), Fname, al_cons(C, Acc))
            end
    end.

%% Binds the type parameters of a parameterized impl to the type arguments of one concrete target.
xa_tr_zip_env(Ns, Tys, Acc) ->
    case ((Ns =:= nil orelse Ns =:= []) orelse al_null((is_list(Tys) andalso Tys =/= []))) of
        true -> Acc;
        false -> xa_tr_zip_env(al_cdr(Ns), al_cdr(Tys), xa_avl_put(al_car(Ns), al_car(Tys), Acc))
    end.

%% The concrete type bound to each type parameter of a parameterized impl, in declaration order.
xa_tr_env_tys(Tps, Tyenv, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            H = xa_avl_get(al_car(al_car(Tps)), Tyenv),
            xa_tr_env_tys(
                al_cdr(Tps),
                Tyenv,
                al_cons(case (H =:= nil orelse H =:= []) of
                    true -> nil;
                    false -> al_cdr(H)
                end, Acc)
            )
    end.

%% Tests whether `ty` implements trait `tlow`: directly, through a registered impl of its own shape, or through
%% the parameterized impl of its constructor once every element constraint that impl declares holds in turn.
%% The recursion is bounded by the monomorphization depth cap, so a constraint chain that never bottoms out
%% fails closed here exactly as the instantiation it would have driven does.
xa_tr_has_impl_p(Tlow, Ty, Ctx, D) ->
    Ident = xa_tr_ty_ident(Ty),
    case (D > xa_tr_depth_cap()) of
        true -> nil;
        false -> case (al_truthy(Ident) andalso al_truthy(xa_sb_has_p(("i:" ++ xa_tr_k2(Tlow, Ident)), Ctx))) of
            true -> true;
            false -> xa_tr_has_pimpl_p(Tlow, Ty, Ctx, D)
        end
    end.

%% Resolution of one trait obligation through the parameterized impl of the type's own constructor.
xa_tr_has_pimpl_p(Tlow, Ty, Ctx, D) ->
    Head = case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xa_proper_list_p(Ty))) of
        true -> xa_tr_ty_head(Ty);
        false -> nil
    end,
    Pr = case (Head =:= nil orelse Head =:= []) of
        true -> nil;
        false -> xa_avl_get(("p:" ++ xa_tr_k2(Tlow, Head)), Ctx)
    end,
    case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false ->
            Rec = al_cdr(Pr),
            Args = al_cdr(Ty),
            case al_null((xa_list_len(al_nth(1, Rec)) =:= xa_list_len(Args))) of
                true -> nil;
                false ->
                    xa_tr_has_cps_p(
                        al_nth(0, Rec),
                        xa_tr_env_tys(al_nth(0, Rec), xa_tr_zip_env(al_nth(1, Rec), Args, nil), nil),
                        Ctx,
                        (D + 1)
                    )
            end
    end.

%% Tests every element constraint of a parameterized impl against the types one target binds to it.
xa_tr_has_cps_p(Tps, Tys, Ctx, D) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> true;
        false -> case al_truthy(xa_tr_has_traits_p(al_cdr(al_car(Tps)), al_car(Tys), Ctx, D)) of
            true -> xa_tr_has_cps_p(al_cdr(Tps), al_cdr(Tys), Ctx, D);
            false -> nil
        end
    end.

%% Tests every trait of one bound against a concrete element type; an element whose type stayed unknown
%% satisfies nothing.
xa_tr_has_traits_p(Traits, Ty, Ctx, D) ->
    case (Traits =:= nil orelse Traits =:= []) of
        true -> true;
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> nil;
            false -> case al_truthy(xa_tr_has_impl_p(string:lowercase(al_car(Traits)), Ty, Ctx, D)) of
                true -> xa_tr_has_traits_p(al_cdr(Traits), Ty, Ctx, D);
                false -> nil
            end
        end
    end.

%% Display name of a type in a diagnostic: a declared type's own spelling, or the type expression itself.
xa_tr_ty_disp_of(Ty, Ctx) ->
    Nm = xa_tr_tyname(Ty),
    case (Nm =:= nil orelse Nm =:= []) of
        true -> xa_tr_ty_show(Ty);
        false -> xa_tr_type_disp(Nm, Ctx)
    end.

%% Enforces every trait constraint of one type parameter against the registered impls, resolving a structured
%% type argument through the parameterized impl of its constructor.
xa_tr_chk_one_impl(Traits, Ty, Ctx) ->
    case (Traits =:= nil orelse Traits =:= []) of
        true -> true;
        false -> case al_truthy(xa_tr_has_impl_p(string:lowercase(al_car(Traits)), Ty, Ctx, 0)) of
            true -> xa_tr_chk_one_impl(al_cdr(Traits), Ty, Ctx);
            false -> error(("Type error: type " ++ (xa_tr_ty_disp_of(Ty, Ctx) ++ (" does not implement trait " ++ al_car(Traits)))))
        end
    end.

%% Enforces the trait constraints of every type parameter of one instantiation.
xa_tr_chk_impls(Cps, Tys, Ctx) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> true;
        false ->
            _C = xa_tr_chk_one_impl(al_cdr(al_car(Cps)), al_car(Tys), Ctx),
            xa_tr_chk_impls(al_cdr(Cps), al_cdr(Tys), Ctx)
    end.

%% Binds the constrained type parameters of a specialization to their concrete type arguments.
xa_tr_bind_cps(Cps, Tys, Tyenv) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> Tyenv;
        false -> xa_tr_bind_cps(al_cdr(Cps), al_cdr(Tys), xa_avl_put(al_car(al_car(Cps)), al_car(Tys), Tyenv))
    end.

%% Tests whether one type parameter carries a trait constraint on this generic.
xa_tr_cp_member_p(Nm, Cps) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> nil;
        false -> case (Nm =:= al_car(al_car(Cps))) of
            true -> true;
            false -> xa_tr_cp_member_p(Nm, al_cdr(Cps))
        end
    end.

%% Keeps the unconstrained type parameters of a generic, which survive into the specialized header.
xa_tr_free_tps(Alltp, Cps, Acc) ->
    case (Alltp =:= nil orelse Alltp =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_tr_cp_member_p(al_car(Alltp), Cps)) of
            true -> xa_tr_free_tps(al_cdr(Alltp), Cps, Acc);
            false -> xa_tr_free_tps(al_cdr(Alltp), Cps, al_cons(al_car(Alltp), Acc))
        end
    end.

%% Converts a list of type-parameter names back into header symbols.
xa_tr_syms(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_tr_syms(al_cdr(Xs), al_cons(al_sym(al_car(Xs)), Acc))
    end.

%% Converts effect-parameter names back into `!e` header symbols, so a specialization re-declares every effect
%% parameter its inherited capability spec still mentions.
xa_tr_eff_syms(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_tr_eff_syms(al_cdr(Xs), al_cons(al_sym(("!" ++ al_car(Xs))), Acc))
    end.

%% Substitutes the concrete type arguments into the declared parameter list of a specialization.
xa_tr_subst_params(Ps, Tyenv, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xa_tr_subst_params(
                al_cdr(Ps),
                Tyenv,
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P) | al_cons(xa_trat_subst_sub(al_nth(1, P), Tyenv), al_cdr(al_cdr(P)))];
                    false -> P
                end, Acc)
            )
    end.

%% Builds the canonical owner key `<fn>|<t1>|<t2>...` (each part `xa-tr-klen`, so injective) of a monomorphized instance
%% so two distinct concrete type-argument tuples whose z-encoded `<fn>__xat_...` symbols ever collide are detected.
xa_tr_spec_owner_loop(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_tr_spec_owner_loop(al_cdr(Names), (Acc ++ ("|" ++ xa_tr_klen(al_car(Names)))))
    end.

%% Queues one monomorphized instance, rejecting z-encoded specialization name collisions and depth cap
%% overflow. `benv` carries the complete type substitution of a parameterized impl's instance, which binds
%% every type parameter of its template rather than only the constrained ones; `owner` names the module that
%% wrote such an impl, so the generated helper keeps that module's privacy.
xa_tr_enqueue(Fnlow, Spec, Names, Tyargs, Benv, Owner, St) ->
    Okey = xa_tr_spec_owner_loop(Names, xa_tr_klen(Fnlow)),
    Prev = xa_avl_get(("s:" ++ Spec), al_nth(0, St)),
    case ((not (Prev =:= nil orelse Prev =:= [])) andalso (al_cdr(Prev) =:= Okey)) of
        true -> St;
        false -> case (not (Prev =:= nil orelse Prev =:= [])) of
            true -> error(("Impl error: trait specializations " ++ (al_cdr(Prev) ++ (" and " ++ (Okey ++ (" both generate " ++ (Spec ++ "; rename one so the generated names stay distinct")))))));
            false -> D = (al_nth(2, St) + 1),
            case (D > xa_tr_depth_cap()) of
                true -> error(("Type error: trait specialization depth exceeded while instantiating " ++ Fnlow));
                false ->
                    [
                        xa_avl_put(
                            ("s:" ++ Spec),
                            Okey,
                            case (Owner =:= nil orelse Owner =:= []) of
                                true -> al_nth(0, St);
                                false -> xa_avl_put(("so:" ++ Spec), Owner, al_nth(0, St))
                            end
                        ),
                        al_cons([Fnlow, Spec, Tyargs, D, Benv], al_nth(1, St)),
                        al_nth(2, St)
                    ]
            end
        end
    end.

%% Concrete type-parameter substitution of the specialization being rewritten, or nil outside one.
xa_tr_sub_of(Tps) ->
    H = xa_avl_get(" ?sub", Tps),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false -> al_cdr(H)
    end.

%% Tests whether the rewriter is walking a template's abstract check copy.
xa_tr_abs_p(Tps) ->
    xa_sb_has_p(" ?abs", Tps).

%% Tests whether a template type variable carries a given trait among its declared bounds (abstract mode only).
xa_tr_tv_bound_p(Nm, Tlow, Tps) ->
    H = xa_avl_get(Nm, Tps),
    case (not (H =:= nil orelse H =:= [])) of
        true ->
            case al_pairp(al_cdr(H)) of true -> xa_tr_eff_member_p(Tlow, al_cdr(H)); false -> nil end;
        false -> nil
    end.

%% Rewrites the declared type of one `(name T)` / `(name . T)` binder under a specialization's substitution.
xa_tr_subst_binder(V, Sub) ->
    case ((Sub =:= nil orelse Sub =:= []) orelse al_null((is_list(V) andalso V =/= []))) of
        true -> V;
        false -> case al_pairp(al_cdr(V)) of
            true -> [al_car(V) | al_cons(xa_trat_subst_sub(al_nth(1, V), Sub), al_cdr(al_cdr(V)))];
            false -> case al_null(al_cdr(V)) of
                true -> V;
                false -> al_cons(al_car(V), xa_trat_subst_sub(al_cdr(V), Sub))
            end
        end
    end.

%% Rewrites the declared types of a proper binder list (lambda parameters, `bind` binders) under a substitution.
xa_tr_subst_plist(Ps, Sub) ->
    case (al_truthy(Sub) andalso (is_list(Ps) andalso Ps =/= []) andalso al_truthy(xa_proper_list_p(Ps))) of
        true -> xa_tr_subst_params(Ps, Sub, nil);
        false -> Ps
    end.

%% Rewrites a list of argument expressions, returning `(arguments types state)`.
xa_tr_rw_args(Xs, Env, Tps, Ctx, St, Acc, Tacc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> [lists:reverse(Acc), lists:reverse(Tacc), St];
        false ->
            R = xa_tr_rw_expr(al_car(Xs), Env, xa_trmp_want_clear(Tps), Ctx, St),
            xa_tr_rw_args(
                al_cdr(Xs),
                Env,
                Tps,
                Ctx,
                al_nth(2, R),
                al_cons(al_nth(0, R), Acc),
                al_cons(al_nth(1, R), Tacc)
            )
    end.

%% Rewrites a body form list, returning `(forms type-of-last state)`.
xa_tr_rw_body(Xs, Env, Tps, Ctx, St, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> [lists:reverse(Acc), nil, St];
        false ->
            R = xa_tr_rw_expr(
                al_car(Xs),
                Env,
                case al_pairp(al_cdr(Xs)) of
                    true -> xa_trmp_want_clear(Tps);
                    false -> Tps
                end,
                Ctx,
                St
            ),
            case al_pairp(al_cdr(Xs)) of
                true -> xa_tr_rw_body(al_cdr(Xs), Env, Tps, Ctx, al_nth(2, R), al_cons(al_nth(0, R), Acc));
                false -> [lists:reverse(al_cons(al_nth(0, R), Acc)), al_nth(1, R), al_nth(2, R)]
            end
    end.

%% Rewrites `let` / `let*` / `par-let` bindings, extending the inference environment as it goes. Inside a
%% specialization each binder's declared type is instantiated, so `((tmp a) x)` binds `tmp` at the concrete type.
xa_tr_rw_bnds(Bnds, Ienv, Benv, Seq, Tps, Ctx, St, Acc) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> [lists:reverse(Acc), Benv, St];
        false ->
            B = al_car(Bnds),
            V = xa_tr_subst_binder(
                case (is_list(B) andalso B =/= []) of
                    true -> al_car(B);
                    false -> B
                end,
                xa_tr_sub_of(Tps)
            ),
            Init = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_nth(1, B);
                false -> nil
            end,
            Nm = case is_atom(V) of
                true -> xa_tr_chk_local(string:lowercase(al_str(V)));
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                    true -> xa_tr_chk_local(string:lowercase(al_str(al_car(V))));
                    false -> nil
                end
            end,
            Dty = case al_null((is_list(V) andalso V =/= [])) of
                true -> nil;
                false -> case al_pairp(al_cdr(V)) of
                    true -> al_nth(1, V);
                    false -> case al_null(al_cdr(V)) of
                        true -> nil;
                        false -> al_cdr(V)
                    end
                end
            end,
            R = xa_tr_rw_expr(Init, Ienv, xa_trmp_want_put(Tps, Dty), Ctx, St),
            Ity = case al_null(al_nth(1, R)) of
                true -> xa_tr_adt_field_ty(Init, Ienv, Ctx);
                false -> al_nth(1, R)
            end,
            Ty = case (Dty =:= nil orelse Dty =:= []) of
                true -> Ity;
                false -> Dty
            end,
            Benv2 = case (Nm =:= nil orelse Nm =:= []) of
                true -> Benv;
                false -> xa_avl_put(Nm, Ty, Benv)
            end,
            Nb = case (is_list(B) andalso B =/= []) of
                true -> [V | al_cons(al_nth(0, R), al_cdr(al_cdr(B)))];
                false -> B
            end,
            xa_tr_rw_bnds(
                al_cdr(Bnds),
                case al_truthy(Seq) of
                    true -> Benv2;
                    false -> Ienv
                end,
                Benv2,
                Seq,
                Tps,
                Ctx,
                al_nth(2, R),
                al_cons(Nb, Acc)
            )
    end.

%% Rewrites `cond` clauses, joining the result types of every arm.
xa_tr_rw_cls(Cls, Env, Tps, Ctx, St, Acc, Ty, First) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> [lists:reverse(Acc), Ty, St];
        false ->
            C = al_car(Cls),
            R = xa_tr_rw_body(
                case (is_list(C) andalso C =/= []) of
                    true -> C;
                    false -> nil
                end,
                Env,
                Tps,
                Ctx,
                St,
                nil
            ),
            xa_tr_rw_cls(
                al_cdr(Cls),
                Env,
                Tps,
                Ctx,
                al_nth(2, R),
                al_cons(case (is_list(C) andalso C =/= []) of
                    true -> al_nth(0, R);
                    false -> C
                end, Acc),
                case al_truthy(First) of
                    true -> al_nth(1, R);
                    false -> xa_tr_join_ty(Ty, al_nth(1, R))
                end,
                nil
            )
    end.

%% Rewrites `case` clause bodies while leaving the key datums of each clause intact; `sv` names the scrutinee
%% variable when this `case` is a lowered ADT `match`, so each arm knows the variant its tag selects.
xa_tr_rw_case_cls(Cls, Sv, Env, Tps, Ctx, St, Acc) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> [lists:reverse(Acc), St];
        false ->
            C = al_car(Cls),
            Benv = case (is_list(C) andalso C =/= []) of
                true -> xa_tr_case_arm_env(Sv, al_car(C), Env);
                false -> Env
            end,
            R = xa_tr_rw_body(
                case (is_list(C) andalso C =/= []) of
                    true -> al_cdr(C);
                    false -> nil
                end,
                Benv,
                Tps,
                Ctx,
                St,
                nil
            ),
            xa_tr_rw_case_cls(
                al_cdr(Cls),
                Sv,
                Env,
                Tps,
                Ctx,
                al_nth(2, R),
                al_cons(case (is_list(C) andalso C =/= []) of
                    true -> al_cons(al_car(C), al_nth(0, R));
                    false -> C
                end, Acc)
            )
    end.

%% Rewrites `match` clause bodies with every pattern binder bound as an unknown local.
xa_tr_rw_match_cls(Cls, Env, Tps, Ctx, St, Acc) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> [lists:reverse(Acc), St];
        false ->
            C = al_car(Cls),
            Benv = case (is_list(C) andalso C =/= []) of
                true -> xa_tr_pat_env([al_car(C)], Env);
                false -> Env
            end,
            R = xa_tr_rw_body(
                case (is_list(C) andalso C =/= []) of
                    true -> al_cdr(C);
                    false -> nil
                end,
                Benv,
                Tps,
                Ctx,
                St,
                nil
            ),
            xa_tr_rw_match_cls(
                al_cdr(Cls),
                Env,
                Tps,
                Ctx,
                al_nth(2, R),
                al_cons(case (is_list(C) andalso C =/= []) of
                    true -> al_cons(al_car(C), al_nth(0, R));
                    false -> C
                end, Acc)
            )
    end.

%% Checks every argument of a resolved trait method call against the instantiated signature.
xa_tr_chk_args(Ps, Tys, Tp, Dty, Mdisp, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            Want = xa_tr_subst_tp(al_cdr(al_car(Ps)), Tp, Dty),
            Got = case (is_list(Tys) andalso Tys =/= []) of
                true -> al_car(Tys);
                false -> nil
            end,
            case ((Got =:= nil orelse Got =:= []) orelse
                (xa_tr_ty_key(Want) =:= "any") orelse
                (xa_tr_ty_key(Got) =:= xa_tr_ty_key(Want))) of
                true ->
                    xa_tr_chk_args(
                        al_cdr(Ps),
                        case (is_list(Tys) andalso Tys =/= []) of
                            true -> al_cdr(Tys);
                            false -> nil
                        end,
                        Tp,
                        Dty,
                        Mdisp,
                        (I + 1)
                    );
                false -> error(("Type error: argument " ++ (al_str((I + 1)) ++ (" of trait method " ++ (Mdisp ++ (" expects " ++ (xa_tr_ty_show(Want) ++ (" but got " ++ xa_tr_ty_show(Got)))))))))
            end
    end.

%% Declared parameter types of a trait method instantiated at the receiver type.
xa_tr_stub_ptys(Ps, Tp, Dty, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tr_stub_ptys(al_cdr(Ps), Tp, Dty, al_cons(xa_tr_subst_tp(al_cdr(al_car(Ps)), Tp, Dty), Acc))
    end.

%% Typed stub parameters `((p0 T0) (p1 T1) ...)` over a list of parameter types.
xa_tr_stub_params(Ptys, I, Acc) ->
    case al_null((is_list(Ptys) andalso Ptys =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tr_stub_params(al_cdr(Ptys), (I + 1), al_cons([al_sym(("p" ++ al_str(I))), al_car(Ptys)], Acc))
    end.

%% Binds each argument of a stubbed call to a fresh `__xat_a<i>` temporary, returning the `let` binding list.
xa_tr_stub_tmps(Args, I, Acc) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_tr_stub_tmps(
                al_cdr(Args),
                (I + 1),
                al_cons([al_sym(("__xat_a" ++ al_str(I))), al_car(Args)], Acc)
            )
    end.

%% Capability clause re-declaring a trait method's normalized effects (lowercase `!cap` names) on its stub type, or
%% `!pure` when it is pure (omitting the 3rd `fn` slot would leave the stub unannotated and require `!dyn` in any
%% module that also has escaping effectful closures).
xa_tr_stub_caps(Effs) ->
    case (Effs =:= nil orelse Effs =:= []) of
        true -> '!pure';
        false -> case al_null(al_cdr(Effs)) of
            true -> al_sym(al_car(Effs));
            false -> xa_tr_syms(Effs, nil)
        end
    end.

%% Stands in for a trait method call on a template type variable inside the template's abstract check copy:
%%   (let ((__xat_a0 arg0) ...)
%%     (let ((__xat_stub (__xa_uniq nil (lambda ((p0 T0) ...) -> R (error ...)) '(fn (T0 ...) R !eff))))
%%       (funcall __xat_stub __xat_a0 ...)))
%% (the typed binder in the shape macro expansion gives every annotated `let`). The arguments are evaluated first,
%% outside every generated binder, and the declared function type carries the method's exact signature and
%% effects (`!pure` when pure) at that type variable, so the typechecker and capability checker see the call the
%% trait declares while no impl is chosen. The copy is never called, so the stub body never runs.
xa_tr_stub_call(Mrec, Tp, Dty, Args) ->
    Ptys = xa_tr_stub_ptys(al_nth(2, Mrec), Tp, Dty, nil),
    Rty = xa_tr_subst_tp(al_nth(3, Mrec), Tp, Dty),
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

%% The binder symbols of a `let` binding list, in order.
xa_tr_binder_syms(Bnds, Acc) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_tr_binder_syms(al_cdr(Bnds), al_cons(al_car(al_car(Bnds)), Acc))
    end.

%% Looks up the generated helper of one trait method at a concrete receiver type, named or structured.
xa_tr_impl_hit(Tlow, Dty, Hn, Ctx) ->
    Ident = xa_tr_ty_ident(Dty),
    case (Ident =:= nil orelse Ident =:= []) of
        true -> nil;
        false -> xa_avl_get(("im:" ++ xa_tr_k3(Tlow, Ident, Hn)), Ctx)
    end.

%% Resolves a concrete trait-method call directly to its impl helper, with zero runtime dispatch. A receiver
%% typed by a type parameter is only legal inside a template's abstract check copy, and only when the trait is
%% among that variable's declared bounds; it becomes a typed stub there (`xa-tr-stub-call`). A structured
%% receiver with no impl of its own shape goes to the parameterized impl of its constructor.
xa_tr_rw_method(Hn, Args, Tys, Tps, Ctx, St) ->
    case al_truthy(xa_trdyn_recv_p(Tys)) of
        true -> xa_trdyn_rw_call(Hn, Args, Tys, Ctx, St);
        false -> case al_truthy(xa_trmp_mp_trec_p(xa_trmp_trec(al_cdr(xa_avl_get(("m:" ++ Hn), Ctx)), Ctx))) of
            true -> xa_trmp_rw_method(Hn, Args, Tys, Tps, Ctx, St);
            false -> xa_tr_rw_method_1(Hn, Args, Tys, Tps, Ctx, St)
        end
    end.

%% The Wave-T11 receiver-dispatch path of `xa-tr-rw-method`.
xa_tr_rw_method_1(Hn, Args, Tys, Tps, Ctx, St) ->
    Tlow = al_cdr(xa_avl_get(("m:" ++ Hn), Ctx)),
    Trec = al_cdr(xa_avl_get(("t:" ++ Tlow), Ctx)),
    Tdisp = al_nth(0, Trec),
    Tp = al_nth(1, Trec),
    Mrec = xa_tr_find_method(al_nth(2, Trec), Hn),
    Ps = al_nth(2, Mrec),
    Mdisp = al_nth(1, Mrec),
    _Ar = case (xa_list_len(Args) =:= xa_list_len(Ps)) of
        true -> true;
        false -> error(("Type error: trait method " ++ (Mdisp ++ (" expects " ++ (al_str(xa_list_len(Ps)) ++ " arguments")))))
    end,
    Dty = al_nth(al_nth(5, Mrec), Tys),
    Dname = xa_tr_tyname(Dty),
    _U = case (Dty =:= nil orelse Dty =:= []) of
        true -> error(("Type error: cannot infer the receiver type of trait method " ++ Mdisp));
        false -> true
    end,
    Tvar = case al_truthy(Dname) of true -> xa_sb_has_p(Dname, Tps); false -> nil end,
    _Tv = case (al_truthy(Tvar) andalso al_null(xa_tr_tv_bound_p(Dname, Tlow, Tps))) of
        true -> error(("Type error: type parameter " ++ (Dname ++ (" lacks required trait constraint " ++ Tdisp))));
        false -> true
    end,
    Rty = xa_tr_subst_tp(al_nth(3, Mrec), Tp, Dty),
    _Ck = xa_tr_chk_args(Ps, Tys, Tp, Dty, Mdisp, 0),
    Impl = case al_truthy(Tvar) of
        true -> nil;
        false -> xa_tr_impl_hit(Tlow, Dty, Hn, Ctx)
    end,
    case al_truthy(Tvar) of
        true -> [xa_tr_stub_call(Mrec, Tp, Dty, Args), Rty, St];
        false -> case (not (Impl =:= nil orelse Impl =:= [])) of
            true -> [al_cons(al_sym(al_cdr(Impl)), Args), Rty, St];
            false -> xa_tr_rw_bmethod(
                Hn,
                Args,
                Tps,
                Ctx,
                St,
                Tlow,
                Tdisp,
                Tp,
                Mrec,
                xa_trdyn_disp_ty(Dty, Tlow, Tps, Ctx),
                Rty
            )
        end
    end.

%% Resolves a trait-method call whose receiver is a structured type through the parameterized impl of its
%% constructor: the impl's type parameters are bound from the receiver, every element constraint is enforced,
%% and the method template is monomorphized once per receiver type under the impl helper name of the shared
%% naming contract (`(Ord (list i64))` reaches `__xat_impl_ord_list_i64_cmp`). A recursive call on the same
%% receiver type finds that instance already queued, so the specialized body keeps its own tail recursion.
%% Inside a template's abstract check copy the call becomes a typed stub instead, once the bounds of the
%% template's own type variables are shown to cover the impl's element constraints.
xa_tr_rw_bmethod(Hn, Args, Tps, Ctx, St, Tlow, Tdisp, Tp, Mrec, Dty, Rty) ->
    Head = case ((is_list(Dty) andalso Dty =/= []) andalso al_truthy(xa_proper_list_p(Dty))) of
        true -> xa_tr_ty_head(Dty);
        false -> nil
    end,
    Pr = case (Head =:= nil orelse Head =:= []) of
        true -> nil;
        false -> xa_avl_get(("p:" ++ xa_tr_k2(Tlow, Head)), Ctx)
    end,
    _Im = case al_truthy(Pr) of
        true -> true;
        false -> case (al_truthy(Head) andalso al_truthy(xa_trxu_pimpl_refusal(Tlow, xa_tr_zenc(Head), Ctx))) of
            true -> xa_trxu_refused(Tdisp, xa_tr_ty_show(Dty), xa_trxu_pimpl_refusal(Tlow, xa_tr_zenc(Head), Ctx));
            false -> error(("Type error: type " ++ (xa_tr_ty_disp_of(Dty, Ctx) ++ (" does not implement trait " ++ Tdisp))))
        end
    end,
    Rec = al_cdr(Pr),
    Targs = al_nth(1, Rec),
    Tas = al_cdr(Dty),
    _Ar = case (xa_list_len(Targs) =:= xa_list_len(Tas)) of
        true -> true;
        false -> error(("Type error: type " ++ (xa_tr_ty_show(Dty) ++ (" does not implement trait " ++ Tdisp))))
    end,
    Tyenv = xa_tr_zip_env(Targs, Tas, nil),
    Itps = al_nth(0, Rec),
    Itys = xa_tr_env_tys(Itps, Tyenv, nil),
    case al_truthy(xa_tr_abs_p(Tps)) of
        true ->
            _En = xa_tr_chk_entail(Itps, Itys, Tps, Ctx, Tdisp),
            [xa_tr_stub_call(Mrec, Tp, Dty, Args), Rty, St];
        false ->
            _El = xa_tr_chk_impls(Itps, Itys, Ctx),
            _Sp = xa_tr_chk_conc_supers(xa_tr_all_supers(Tlow, Ctx), Dty, Tdisp, Ctx),
            Comp = xa_tr_ty_comp(Dty),
            _C = case (Comp =:= nil orelse Comp =:= []) of
                true -> error(("Type error: type " ++ (xa_tr_ty_show(Dty) ++ (" cannot instantiate trait " ++ Tdisp))));
                false -> true
            end,
            Tmpl = xa_tr_bimpl_name(Tlow, xa_tr_zenc(Head), Hn),
            Own = xa_avl_get(("io:" ++ Tmpl), Ctx),
            Spec = xa_tr_impl_name_c(Tlow, Comp, Hn),
            St1 = xa_tr_enqueue(
                Tmpl,
                Spec,
                [xa_tr_ty_ident(Dty)],
                Itys,
                Tyenv,
                case (Own =:= nil orelse Own =:= []) of
                    true -> nil;
                    false -> al_cdr(Own)
                end,
                St
            ),
            [al_cons(al_sym(Spec), Args), Rty, St1]
    end.

%% Re-checks every supertrait obligation at the concrete type one parameterized impl is instantiated for. Pass
%% A proves the obligation structurally over the whole constructor; this proves it again for the exact element
%% types the call supplies, so `(cmp (list (make-NoEq 1)) ...)` is rejected when `NoEq` has no `Eq` impl even
%% though `(list a)` does have one for every `a` that is `Eq`.
xa_tr_chk_conc_supers(Ss, Dty, Tdisp, Ctx) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_truthy(xa_tr_has_impl_p(al_car(Ss), Dty, Ctx, 0)) of
            true -> xa_tr_chk_conc_supers(al_cdr(Ss), Dty, Tdisp, Ctx);
            false -> error(("Type error: type " ++ (xa_tr_ty_show(Dty) ++ (" must implement supertrait " ++ (xa_tr_trait_disp(al_car(Ss), Ctx) ++ (" required by " ++ Tdisp))))))
        end
    end.

%% Requires every trait of a callee constraint among the bounds of the template type variable bound to it.
xa_tr_chk_tv_traits(Traits, Nm, Tps) ->
    case (Traits =:= nil orelse Traits =:= []) of
        true -> true;
        false -> case al_truthy(xa_tr_tv_bound_p(Nm, string:lowercase(al_car(Traits)), Tps)) of
            true -> xa_tr_chk_tv_traits(al_cdr(Traits), Nm, Tps);
            false -> error(("Type error: type parameter " ++ (Nm ++ (" lacks required trait constraint " ++ al_car(Traits)))))
        end
    end.

%% Entailment of one constraint by an open type argument inside a template's abstract check copy: the type's
%% constructor must carry a parameterized impl of the trait. The impl's own element constraints are enforced
%% when an instance is built, at the concrete types the caller supplies there.
xa_tr_chk_abs_traits(Traits, Ty, Ctx) ->
    H = case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xa_proper_list_p(Ty))) of
        true -> xa_tr_ty_head(Ty);
        false -> nil
    end,
    case (H =:= nil orelse H =:= []) of
        true -> error(("Type error: type " ++ (xa_tr_ty_show(Ty) ++ " cannot instantiate a trait-constrained type parameter")));
        false -> xa_tr_chk_abs_loop(Traits, Ty, H, Ctx)
    end.

%% Checks one open type argument against each trait of a bound, by the parameterized impls of its constructor.
xa_tr_chk_abs_loop(Traits, Ty, H, Ctx) ->
    case (Traits =:= nil orelse Traits =:= []) of
        true -> true;
        false -> case al_truthy(xa_sb_has_p(("p:" ++ xa_tr_k2(string:lowercase(al_car(Traits)), H)), Ctx)) of
            true -> xa_tr_chk_abs_loop(al_cdr(Traits), Ty, H, Ctx);
            false -> error(("Type error: type " ++ (xa_tr_ty_show(Ty) ++ (" does not implement trait " ++ al_car(Traits)))))
        end
    end.

%% Checks the trait constraints of one constrained generic call made inside a template's abstract check copy: a
%% type argument that is one of the template's own type variables must carry every trait the callee requires
%% (bounded polymorphism), a concrete one must be a named type implementing each of them, and a structured one
%% must have a parameterized impl of each.
xa_tr_chk_entail(Cps, Tys, Tps, Ctx, Fname) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> true;
        false ->
            Ty = al_car(Tys),
            Nm = xa_tr_tyname(Ty),
            _C = case (al_truthy(Nm) andalso al_truthy(xa_sb_has_p(Nm, Tps))) of
                true -> xa_tr_chk_tv_traits(al_cdr(al_car(Cps)), Nm, Tps);
                false -> case (not (Nm =:= nil orelse Nm =:= [])) of
                    true -> xa_tr_chk_one_impl(al_cdr(al_car(Cps)), Ty, Ctx);
                    false -> case (is_list(Ty) andalso Ty =/= []) of
                        true -> xa_tr_chk_abs_traits(al_cdr(al_car(Cps)), Ty, Ctx);
                        false -> error(("Type error: type " ++ (xa_tr_ty_show(Ty) ++ (" cannot instantiate type parameter " ++ (al_car(al_car(Cps)) ++ (" of " ++ Fname))))))
                    end
                end
            end,
            xa_tr_chk_entail(al_cdr(Cps), al_cdr(Tys), Tps, Ctx, Fname)
    end.

%% Rewrites a call of a constrained generic to its monomorphized instance, queueing the instance. Inside a
%% template's abstract check copy the call goes to the callee's own check copy instead, once the bounds of the
%% template's type variables are shown to cover the callee's constraints; no instance is queued from there.
xa_tr_rw_generic(Hn, Args, Tys, Tps, Ctx, St) ->
    xa_trmp_rw_generic(Hn, Args, Tys, Tps, Ctx, St).

%% Tests whether a substituted type still mentions an unbound type parameter, making it unusable.
xa_tr_ty_open_p(Ty, Tpset) ->
    xa_tr_ty_open_loop([Ty], Tpset).

%% Explicit-stack scan for leftover type parameters inside a substituted type expression.
xa_tr_ty_open_loop(Stk, Tpset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xa_tr_ty_open_loop(Rem, Tpset);
                false -> case is_atom(X) of
                    true -> case al_truthy(xa_sb_has_p(string:lowercase(al_str(X)), Tpset)) of
                        true -> true;
                        false -> xa_tr_ty_open_loop(Rem, Tpset)
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_tr_ty_open_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Tpset);
                        false -> xa_tr_ty_open_loop(Rem, Tpset)
                    end
                end
            end
    end.

%% Rewrites one call form, resolving trait methods and constrained generics by their argument types.
xa_tr_rw_call(Hn, E, Env, Tps, Ctx, St) ->
    R = xa_trmp_rw_call_args(Hn, al_cdr(E), Env, Tps, Ctx, St),
    case al_truthy(xa_tr_env_has_p(Hn, Env)) of
        true -> [al_cons(al_car(E), al_nth(0, R)), nil, al_nth(2, R)];
        false -> case al_truthy(xa_sb_has_p(("f:" ++ Hn), Ctx)) of
            true -> xa_trdyn_null_wrap(Hn, R, E, Env, Tps, Ctx);
            false -> case al_truthy(xa_sb_has_p(("m:" ++ Hn), Ctx)) of
                true -> xa_tr_rw_method(Hn, al_nth(0, R), al_nth(1, R), Tps, Ctx, al_nth(2, R));
                false -> case al_truthy(xa_sb_has_p(("g:" ++ Hn), Ctx)) of
                    true -> xa_tr_rw_generic(Hn, al_nth(0, R), al_nth(1, R), Tps, Ctx, al_nth(2, R));
                    false -> case (string_find(Hn, "__xat__chk", 0) >= 0) of
                        true -> error(("Trait error: forbidden internal compiler name " ++ (Hn ++ ": a template check copy is never callable")));
                        false -> xa_trdyn_null_wrap(Hn, R, E, Env, Tps, Ctx)
                    end
                end
            end
        end
    end.

%% Rewrites a `lambda`, binding its parameters before walking the body. Inside a specialization the parameter and
%% return annotations are instantiated at the concrete types.
xa_tr_rw_lambda(Hd, Args, Env, Tps, Ctx, St) ->
    Lh = xa_parse_lambda_hdr(Args),
    Sub = xa_tr_sub_of(Tps),
    Lps = xa_tr_subst_plist(al_nth(0, Lh), Sub),
    Lret = case (Sub =:= nil orelse Sub =:= []) of
        true -> al_nth(3, Lh);
        false -> xa_trat_subst_sub(al_nth(3, Lh), Sub)
    end,
    Benv = xa_tr_params_env(Lps, Env),
    R = xa_tr_rw_body(
        al_nth(4, Lh),
        Benv,
        xa_trmp_want_put(
            Tps,
            case al_truthy(al_nth(2, Lh)) of
                true -> Lret;
                false -> nil
            end
        ),
        Ctx,
        St,
        nil
    ),
    Pfx = case al_truthy(al_nth(2, Lh)) of
        true -> [Hd, Lps, '->', Lret];
        false -> [Hd, Lps]
    end,
    [xa_append_fast(Pfx, al_nth(0, R)), nil, al_nth(2, R)].

%% Positional value types produced by a `bind`/`mv-let` producer type (`(values T1 T2 ...)` -> `(T1 T2 ...)`,
%% any other concrete type -> `(T)`, nil -> nil), expanding top-level aliases when needed.
xa_tr_values_tys(Pty, Tps, Ctx) ->
    case (Pty =:= nil orelse Pty =:= []) of
        true -> nil;
        false ->
            Et = case ((is_list(Pty) andalso Pty =/= []) andalso
                is_atom(al_car(Pty)) andalso
                (string:lowercase(al_str(al_car(Pty))) =:= "values")) of
                true -> Pty;
                false -> case al_null(xa_avl_get(" ?ta", Ctx)) of
                    true -> Pty;
                    false -> xa_tr_exp_ty(
                        Pty,
                        case (Tps =:= nil orelse Tps =:= []) of
                            true -> nil;
                            false -> xa_avl_keys_stk([Tps], nil)
                        end,
                        Ctx
                    )
                end
            end,
            case ((is_list(Et) andalso Et =/= []) andalso
                al_truthy(xa_proper_list_p(Et)) andalso
                is_atom(al_car(Et)) andalso
                (string:lowercase(al_str(al_car(Et))) =:= "values")) of
                true -> al_cdr(Et);
                false -> [Et]
            end
    end.

%% Binds `bind`/`mv-let` parameters into `env`, keeping explicit `(x T)` annotations and filling bare binders
%% from the producer's positional `(values T1 T2 ...)` types `ptys`.
xa_tr_bind_params_env(Ps, Ptys, Env) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            P = al_car(Ps),
            Nm = case is_atom(P) of
                true -> xa_tr_chk_local(string:lowercase(al_str(P)));
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> xa_tr_chk_local(string:lowercase(al_str(al_car(P))));
                    false -> nil
                end
            end,
            Pty = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> al_car(Ptys);
                false -> nil
            end,
            Ty = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> al_nth(1, P);
                false -> Pty
            end,
            xa_tr_bind_params_env(
                al_cdr(Ps),
                case (is_list(Ptys) andalso Ptys =/= []) of
                    true -> al_cdr(Ptys);
                    false -> nil
                end,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Env;
                    false -> xa_avl_put(Nm, Ty, Env)
                end
            )
    end.

%% Rewrites `bind` / `mv-let`: the producer under the enclosing scope, the body with every bare or typed `(x T)`
%% binder in scope (declared type or positional type from `(values ...)`), taking the body's type.
xa_tr_rw_bind(Hd, Args, E, Env, Tps, Ctx, St) ->
    case al_null(((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> [E, nil, St];
        false ->
            Bnds = xa_tr_subst_plist(al_car(Args), xa_tr_sub_of(Tps)),
            Rp = xa_tr_rw_expr(al_nth(1, Args), Env, xa_trmp_want_put(Tps, xa_trmp_values_want(Bnds)), Ctx, St),
            Ptys = xa_tr_values_tys(al_nth(1, Rp), Tps, Ctx),
            Benv = case al_truthy(xa_proper_list_p(Bnds)) of
                true -> xa_tr_bind_params_env(Bnds, Ptys, Env);
                false -> xa_tr_pat_env([Bnds], Env)
            end,
            R = xa_tr_rw_body(al_cdr(al_cdr(Args)), Benv, Tps, Ctx, al_nth(2, Rp), nil),
            [[Hd | [Bnds | al_cons(al_nth(0, Rp), al_nth(0, R))]], al_nth(1, R), al_nth(2, R)]
    end.

%% Rewrites `__xa_uniq`, instantiating its quoted type annotation inside a specialization or normalizing any
%% associated-type projection it carries, and failing closed if an unresolved projection remains.
xa_tr_rw_uniq(Hd, Args, Env, Tps, Ctx, St) ->
    case al_truthy(xa_mty_marker_spec(Args)) of
        true -> xa_tr_rw_mty_marker(Hd, Args, Env, Tps, Ctx, St);
        false -> xa_tr_rw_uniq_ann(Hd, Args, Env, Tps, Ctx, St)
    end.

%% Rewrites a Wave-T18 pattern marker: the quoted spec gets the specialization's substitution (types inside type
%% patterns), the wrapped code is rewritten, and the local inferencer learns the binder's type from the spec.
xa_tr_rw_mty_marker(Hd, Args, Env, Tps, Ctx, St) ->
    Spec = xa_mty_marker_spec(Args),
    Sub = xa_tr_sub_of(Tps),
    Nspec = case al_truthy(Sub) of
        true -> xa_trat_subst_sub(Spec, Sub);
        false -> Spec
    end,
    R = xa_tr_rw_expr(al_nth(1, Args), Env, xa_trmp_want_clear(Tps), Ctx, St),
    [[Hd, nil, al_nth(0, R), nil, [quote, Nspec]], xa_tr_mty_ty(Nspec, al_nth(1, R), Env), al_nth(2, R)].

%% Raw type the local inferencer gives a marker: a type pattern's type (the wrapped type for `any`), the
%% non-`nil` part for `__xa_nn`, a single static descriptor's type for `__xa_msrc`, else the wrapped type.
xa_tr_mty_ty(Spec, Ity, Env) ->
    Hd = al_str(al_car(Spec)),
    case (Hd =:= "__xa_mty") of
        true -> xa_tr_mty_clip(Spec, Ity);
        false -> case (Hd =:= "__xa_nn") of
            true -> case (xa_mpat_hn(Ity) =:= "?") of
                true -> al_nth(1, Ity);
                false -> Ity
            end;
            false -> case (Hd =:= "__xa_msrc") of
                true -> case (al_pairp(al_cdr(Spec)) andalso al_null(al_cdr(al_cdr(Spec)))) of
                    true -> xa_tr_sdx_ty(al_nth(1, Spec), Env);
                    false -> nil
                end;
                false -> case (Hd =:= "__xa_many") of
                    true -> nil;
                    false -> Ity
                end
            end
        end
    end.

%% Raw type of a static descriptor (a variable, a type-pattern marker or a record field marker), else nil: the
%% marker path down to the root variable is collected, then applied innermost first.
xa_tr_sdx_ty(Sdx, Env) ->
    xa_tr_sdx_path(Sdx, nil, Env).

%% Collects the marker path of a descriptor (innermost step first) and types its root.
xa_tr_sdx_path(Sdx, Ops, Env) ->
    Spec = case ((is_list(Sdx) andalso Sdx =/= []) andalso (al_car(Sdx) =:= '__xa_uniq')) of
        true -> xa_mty_marker_spec(al_cdr(Sdx));
        false -> nil
    end,
    case (is_atom(Sdx) andalso (not (Sdx =:= nil orelse Sdx =:= []))) of
        true -> xa_tr_sdx_apply(Ops, xa_tr_env_ty(al_str(Sdx), Env));
        false -> case (Spec =:= nil orelse Spec =:= []) of
            true -> nil;
            false -> case (al_str(al_car(Spec)) =:= "__xa_mty") of
                true -> xa_tr_sdx_path(al_nth(2, Sdx), al_cons(Spec, Ops), Env);
                false -> case (al_str(al_car(Spec)) =:= "__xa_mfld") of
                    true -> xa_tr_sdx_path(al_nth(1, Spec), al_cons(Spec, Ops), Env);
                    false -> nil
                end
            end
        end
    end.

%% Applies collected descriptor steps to a root type.
xa_tr_sdx_apply(Ops, Ty) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Ty;
        false -> case (al_str(al_car(al_car(Ops))) =:= "__xa_mty") of
            true -> xa_tr_sdx_apply(al_cdr(Ops), xa_tr_mty_clip(al_car(Ops), Ty));
            false -> xa_tr_sdx_apply(
                al_cdr(Ops),
                xa_tr_field_ty(Ty, al_str(al_nth(2, al_car(Ops))), al_str(al_nth(3, al_car(Ops))))
            )
        end
    end.

%% Raw type of a type-pattern marker over a value of raw type `ity`: the pattern's type, or for `any` (a binder arm)
%% `ity` without its `?` once an earlier unguarded arm matched `nil`.
xa_tr_mty_clip(Spec, Ity) ->
    case al_null((is_atom(al_nth(1, Spec)) andalso (string:lowercase(al_str(al_nth(1, Spec))) =:= "any"))) of
        true -> al_nth(1, Spec);
        false -> case ((xa_mpat_hn(Ity) =:= "?") andalso al_truthy(xa_mpat_member_equal_p(["nil"], al_nth(2, Spec)))) of
            true -> al_nth(1, Ity);
            false -> Ity
        end
    end.

%% Raw type of field `k` (mode "req" / "opt" / "dflt") of a raw record or map type, else nil.
xa_tr_field_ty(Ty, K, Mode) ->
    case al_truthy(xa_rec_type_p(Ty)) of
        true -> F = assoc(K, xa_rec_p_fields(xa_rec_parse(Ty))),
        case (F =:= nil orelse F =:= []) of
            true -> nil;
            false -> case ((Mode =:= "opt") andalso al_null(al_nth(1, F))) of
                true -> ['?', al_nth(2, F)];
                false -> al_nth(2, F)
            end
        end;
        false -> case ((xa_mpat_hn(Ty) =:= "map") andalso (xa_list_len(Ty) =:= 3)) of
            true -> case (Mode =:= "opt") of
                true -> ['?', al_nth(2, Ty)];
                false -> al_nth(2, Ty)
            end;
            false -> nil
        end
    end.

%% Rewrites `__xa_uniq` with a quoted type annotation (see `xa-tr-rw-uniq`).
xa_tr_rw_uniq_ann(Hd, Args, Env, Tps, Ctx, St) ->
    Q0 = xa_nth_safe(2, Args),
    Qq = ((is_list(Q0) andalso Q0 =/= []) andalso
        is_atom(al_car(Q0)) andalso
        (al_str(al_car(Q0)) =:= "quote") andalso
        al_pairp(al_cdr(Q0))),
    Sub = xa_tr_sub_of(Tps),
    Qt = case al_truthy(Qq) of
        true ->
            case al_truthy(Sub) of
                true -> xa_trat_subst_sub(al_nth(1, Q0), Sub);
                false -> xa_trat_fix_ty(al_nth(1, Q0), Tps, Ctx)
            end;
        false -> nil
    end,
    _Up = case (al_truthy(Qq) andalso al_truthy(xa_trat_has_proj_p(Qt, Ctx))) of
        true -> error(("Type error: cannot resolve associated type projection " ++ format_sexp(Qt)));
        false -> true
    end,
    R = xa_trmp_rw_args_w(
        Args,
        [
            nil,
            case al_truthy(Qq) of
                true -> xa_trat_fix_ty(Qt, Tps, Ctx);
                false -> nil
            end
        ],
        nil,
        nil,
        Env,
        xa_trmp_want_clear(Tps),
        Ctx,
        St,
        nil,
        nil
    ),
    Chg = case al_truthy(Qq) of
        true ->
            case Sub of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_trat_has_proj_p(al_nth(1, Q0), Ctx)
            end;
        false -> nil
    end,
    Q = case al_truthy(Chg) of
        true -> [quote, Qt];
        false -> Q0
    end,
    Ra = al_nth(0, R),
    Na = case al_truthy(Chg) of
        true -> [al_car(Ra) | [al_nth(1, Ra) | al_cons(Q, al_cdr(al_cdr(al_cdr(Ra))))]];
        false -> Ra
    end,
    [
        al_cons(Hd, Na),
        case al_truthy(Qq) of
            true -> al_nth(1, Q);
            false -> xa_nth_safe(1, al_nth(1, R))
        end,
        al_nth(2, R)
    ].

%% Rewrites one compound form, dispatching the binding forms before ordinary calls.
xa_tr_rw_form(Hd, Hn, Args, E, Env, Tps, Ctx, St) ->
    case al_truthy(xa_str_in(Hn, "quote", "__xa_vec_lit")) of
        true -> [
            E,
            case (Hn =:= "quote") of
                true -> xa_tr_quote_ty(Args);
                false -> vec
            end,
            St
        ];
        false -> case al_truthy(xa_str_in(Hn, "let", "let*", "par-let")) of
            true -> Seq = (Hn =:= "let*"),
            Rb = xa_tr_rw_bnds(al_car(Args), Env, Env, Seq, xa_trmp_want_clear(Tps), Ctx, St, nil),
            R = xa_tr_rw_body(al_cdr(Args), al_nth(1, Rb), Tps, Ctx, al_nth(2, Rb), nil),
            [[Hd | al_cons(al_nth(0, Rb), al_nth(0, R))], al_nth(1, R), al_nth(2, R)];
            false -> case (Hn =:= "lambda") of
                true -> xa_tr_rw_lambda(Hd, Args, Env, Tps, Ctx, St);
                false -> case al_truthy(xa_str_in(Hn, "mv-let", "bind")) of
                    true -> xa_tr_rw_bind(Hd, Args, E, Env, Tps, Ctx, St);
                    false -> case (Hn =:= "if") of
                        true -> R_1 = xa_trmp_rw_if_args(Args, Env, Tps, Ctx, St),
                        [
                            al_cons(Hd, al_nth(0, R_1)),
                            case (xa_list_len(Args) =:= 3) of
                                true -> xa_tr_join_ty(al_nth(1, al_nth(1, R_1)), al_nth(2, al_nth(1, R_1)));
                                false -> nil
                            end,
                            al_nth(2, R_1)
                        ];
                        false -> case (Hn =:= "cond") of
                            true -> R_2 = xa_tr_rw_cls(Args, Env, Tps, Ctx, St, nil, nil, true),
                            [al_cons(Hd, al_nth(0, R_2)), al_nth(1, R_2), al_nth(2, R_2)];
                            false -> case (Hn =:= "case") of
                                true -> Rk = xa_tr_rw_expr(al_car(Args), Env, xa_trmp_want_clear(Tps), Ctx, St),
                                R_3 = xa_tr_rw_case_cls(al_cdr(Args), xa_tr_case_tag_var(al_car(Args)), Env, Tps, Ctx, al_nth(2, Rk), nil),
                                [[Hd | al_cons(al_nth(0, Rk), al_nth(0, R_3))], nil, al_nth(1, R_3)];
                                false -> case (Hn =:= "match") of
                                    true -> Rk_1 = xa_tr_rw_expr(al_car(Args), Env, xa_trmp_want_clear(Tps), Ctx, St),
                                    R_4 = xa_tr_rw_match_cls(al_cdr(Args), Env, Tps, Ctx, al_nth(2, Rk_1), nil),
                                    [[Hd | al_cons(al_nth(0, Rk_1), al_nth(0, R_4))], nil, al_nth(1, R_4)];
                                    false -> case (Hn =:= "recv-match") of
                                        true -> R_5 = xa_tr_rw_match_cls(Args, Env, Tps, Ctx, St, nil),
                                        [al_cons(Hd, al_nth(0, R_5)), nil, al_nth(1, R_5)];
                                        false -> case al_truthy(xa_str_in(Hn, "progn", "with-arena", "catch-return")) of
                                            true -> R_6 = xa_tr_rw_body(Args, Env, Tps, Ctx, St, nil),
                                            [al_cons(Hd, al_nth(0, R_6)), al_nth(1, R_6), al_nth(2, R_6)];
                                            false -> case ((Hn =:= "__xa_uniq") andalso al_truthy(xa_trdyn_mspec(Args))) of
                                                true -> xa_trdyn_rw_marker(Hd, Args, St);
                                                false -> case (Hn =:= "__xa_uniq") of
                                                    true -> xa_tr_rw_uniq(Hd, Args, Env, Tps, Ctx, St);
                                                    false -> case ((Hn =:= "pack-dyn") andalso al_truthy(xa_trdyn_pack_form_p(al_cons(Hd, Args)))) of
                                                        true -> xa_trdyn_rw_pack(Args, Env, Tps, Ctx, St);
                                                        false -> xa_tr_rw_call(Hn, E, Env, Tps, Ctx, St)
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

%% Receiver type of an integer literal during trait dispatch, matching `xa-typ-int-lit-type` exactly: a 61-bit
%% fixnum is `i64`; a BigInt literal still inside the signed 64-bit window stays unknown, because the
%% `allowbig` codegen path legitimately takes one where an `i64` is declared; anything wider is the exact
%% `int`, so `(sq 1000000000000000000000000)` dispatches to `(impl (Dbl int) ...)` instead of failing to infer
%% a receiver at all.
xa_tr_lit_ty(E) ->
    case al_truthy(xa_fixnum_fits(E)) of
        true -> i64;
        false -> case ((E >= -9223372036854775808) andalso (E =< 9223372036854775807)) of
            true -> nil;
            false -> int
        end
    end.

%% Rewrites one expression, returning `(rewritten-form inferred-type state)`.
xa_tr_rw_expr(E, Env, Tps, Ctx, St) ->
    case (E =:= nil orelse E =:= []) of
        true -> [E, nil, St];
        false -> case is_list(E) of
            true -> [E, str, St];
            false -> case is_float(E) of
                true -> [E, f64, St];
                false -> case is_number(E) of
                    true -> [E, xa_tr_lit_ty(E), St];
                    false -> case is_atom(E) of
                        true -> S = string:lowercase(al_str(E)),
                        case (al_truthy(xa_sb_has_p(("m:" ++ S), Ctx)) andalso al_null(xa_tr_env_has_p(S, Env))) of
                            true -> error(("Unbound variable: " ++ S));
                            false ->
                                [
                                    E,
                                    case (S =:= "t") of
                                        true -> bool;
                                        false -> xa_tr_env_ty(S, Env)
                                    end,
                                    St
                                ]
                        end;
                        false -> case al_null((is_list(E) andalso E =/= [])) of
                            true -> [E, nil, St];
                            false -> case al_null(is_atom(al_car(E))) of
                                true -> R = xa_tr_rw_args(E, Env, Tps, Ctx, St, nil, nil),
                                [al_nth(0, R), nil, al_nth(2, R)];
                                false -> xa_tr_rw_form(al_car(E), string:lowercase(al_str(al_car(E))), al_cdr(E), E, Env, Tps, Ctx, St)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validates a `(a Trait ...)` constraint list and returns its trait names.
xa_tr_cnames(Xs, Fname, Nm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            is_atom(al_car(Xs)) andalso
            al_null(al_null(al_car(Xs)))) of
            true -> xa_tr_cnames(al_cdr(Xs), Fname, Nm, al_cons(al_str(al_car(Xs)), Acc));
            false -> error(("Type error: invalid trait constraint on type parameter " ++ (Nm ++ (" of " ++ Fname))))
        end
    end.

%% Collects the trait-constrained type parameters of one `def` header in declaration order.
xa_tr_hdr_cparams(Ps, Fname, Acc) ->
    case (al_null((is_list(Ps) andalso Ps =/= [])) orelse al_truthy(xa_trmp_kw_p(al_car(Ps)))) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Ps)) of
            true -> xa_tr_hdr_cparams(
                al_cdr(Ps),
                Fname,
                al_cons(al_cons(string:lowercase(al_str(al_car(al_car(Ps)))), xa_tr_cnames(al_cdr(al_car(Ps)), Fname, al_str(al_car(al_car(Ps))), nil)), Acc)
            );
            false -> xa_tr_hdr_cparams(al_cdr(Ps), Fname, Acc)
        end
    end.

%% Fails closed when a constraint names a trait the program never declared.
xa_tr_chk_traits(Traits, Nm, Fname, Ctx) ->
    case (Traits =:= nil orelse Traits =:= []) of
        true -> true;
        false -> case al_truthy(xa_sb_has_p(("t:" ++ string:lowercase(al_car(Traits))), Ctx)) of
            true -> xa_tr_chk_traits(al_cdr(Traits), Nm, Fname, Ctx);
            false -> error(("Type error: unknown trait " ++ (al_car(Traits) ++ (" in constraint on type parameter " ++ (Nm ++ (" of " ++ Fname))))))
        end
    end.

%% Validates every constraint of one constrained generic header.
xa_tr_chk_cparams(Cps, Fname, Ctx) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> true;
        false ->
            _C = xa_tr_chk_traits(al_cdr(al_car(Cps)), al_car(al_car(Cps)), Fname, Ctx),
            xa_tr_chk_cparams(al_cdr(Cps), Fname, Ctx)
    end.

%% Bounds of one constrained type parameter with the transitive supertraits of each declared bound appended, so
%% a `(a Ord)` parameter of a generic whose trait declares `:super (Eq a)` also carries `Eq`: its body may call
%% a supertrait method on `a` directly and pass `a` on to a generic constrained by the supertrait alone.
xa_tr_close_bounds(Traits, Ctx) ->
    xa_tr_close_bounds_loop(Traits, Ctx, lists:reverse(Traits)).

%% Appends the supertrait closure of each declared bound onto the reversed bound list.
xa_tr_close_bounds_loop(Todo, Ctx, Acc) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_tr_close_bounds_loop(
                al_cdr(Todo),
                Ctx,
                xa_tr_push_supers(xa_tr_all_supers(string:lowercase(al_car(Todo)), Ctx), Ctx, Acc)
            )
    end.

%% Pushes one supertrait closure onto a reversed bound list, skipping the traits it already names.
xa_tr_push_supers(Ss, Ctx, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            xa_tr_push_supers(
                al_cdr(Ss),
                Ctx,
                case al_truthy(xa_tr_eff_member_p(al_car(Ss), xa_tr_low_list(Acc, nil))) of
                    true -> Acc;
                    false -> al_cons(xa_tr_trait_disp(al_car(Ss), Ctx), Acc)
                end
            )
    end.

%% Closes the bounds of every constrained type parameter of one generic header under supertraits.
xa_tr_cps_with_supers(Cps, Ctx, Acc) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_tr_cps_with_supers(
                al_cdr(Cps),
                Ctx,
                al_cons(al_cons(al_car(al_car(Cps)), xa_tr_close_bounds(al_cdr(al_car(Cps)), Ctx)), Acc)
            )
    end.

%% Records one definition as either a constrained generic template or a plain callable signature. Slot 11 keeps
%% the header's effect parameters, which `xa-parse-fn-hdr` reports apart from the type parameters of slot 10 and
%% which every specialization must re-declare for its own `!e` capability spec to parse. A method template of a
%% parameterized impl is always recorded as a template, even when the impl constrains none of its type
%% parameters, so one worklist monomorphizes constrained and unconstrained blanket impls alike.
xa_tr_add_sig(F, Ctx) ->
    Hdr = al_nth(1, F),
    Hi = xa_parse_fn_hdr(Hdr, "Function error"),
    Fname = al_nth(0, Hi),
    Alltp = al_nth(2, Hi),
    Eps = al_nth(3, Hi),
    Tpset = xa_str_list_to_avl(Alltp, nil),
    Cps0 = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> xa_tr_hdr_cparams(al_cdr(Hdr), Fname, nil);
        false -> nil
    end,
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
    Ret = case al_truthy(al_nth(0, Sig)) of
        true -> al_nth(1, Sig);
        false -> nil
    end,
    _C = xa_tr_chk_cparams(Cps0, Fname, Ctx),
    _Sh = xa_tref_chk_shorthand(Cps0, Fname, Ctx),
    Gc = case (al_truthy(xa_tr_bimpl_name_p(Fname)) andalso
        al_null(case (is_list(Hdr) andalso Hdr =/= []) of
            true ->
                xa_trmp_split_where(al_cdr(Hdr));
            false -> nil
        end)) of
        true -> [Cps0, nil, nil];
        false -> xa_trmp_generic_cons(Hdr, Fname, Alltp, Cps0, al_nth(2, F), Ret, Ctx)
    end,
    Cps1 = al_car(Gc),
    case ((Cps1 =:= nil orelse Cps1 =:= []) andalso al_null(xa_tr_bimpl_name_p(Fname))) of
        true ->
            xa_avl_put(
                ("f:" ++ Fname),
                [
                    al_nth(2, F),
                    case al_truthy(xa_tr_ty_open_p(Ret, Tpset)) of
                        true -> nil;
                        false -> Ret
                    end,
                    Tpset,
                    Ret
                ],
                Ctx
            );
        false ->
            xa_avl_put(
                ("g:" ++ Fname),
                [
                    al_car(F),
                    Hdr,
                    al_nth(2, F),
                    al_nth(0, Sig),
                    al_nth(1, Sig),
                    al_nth(2, Sig),
                    al_nth(3, Sig),
                    al_nth(4, Sig),
                    xa_tr_cps_with_supers(Cps1, Ctx, nil),
                    Tpset,
                    Alltp,
                    Eps,
                    al_nth(1, Gc),
                    al_nth(2, Gc),
                    xa_tref_hdr_econs(Hdr, Eps, Fname, Ctx)
                ],
                Ctx
            )
    end.

%% Collects every definition signature of the expanded program before monomorphization runs, reading a definition
%% left wrapped by module flattening through its `__xa_mod_top` wrapper, and records macro and FFI import names
%% (`x:`) so no trait method can take one.
xa_tr_collect_sigs(Forms, Ctx) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Ctx;
        false ->
            F0 = al_car(Forms),
            F = case ((is_list(F0) andalso F0 =/= []) andalso
                (al_car(F0) =:= '__xa_mod_top') andalso
                al_pairp(al_cdr(F0)) andalso
                al_pairp(al_cdr(al_cdr(F0)))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            Hn = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            case (al_truthy(xa_str_in(Hn, "defun", "defun-local", "def", "def-")) andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_cdr(al_cdr(F)))) of
                true -> xa_tr_collect_sigs(al_cdr(Forms), xa_tr_add_sig(F, Ctx));
                false -> case (al_truthy(xa_str_in(Hn, "defmacro", "extern-c")) andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_nth(1, F)) andalso
                    (not al_null(al_nth(1, F)))) of
                    true -> xa_tr_collect_sigs(
                        al_cdr(Forms),
                        xa_avl_put(("x:" ++ string:lowercase(al_str(al_nth(1, F)))), true, Ctx)
                    );
                    false -> xa_tr_collect_sigs(al_cdr(Forms), Ctx)
                end
            end
    end.

%% Lowercase names of the top-level `defmacro` forms of a program.
xa_tr_macro_names(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            (string:lowercase(al_str(al_car(al_car(Forms)))) =:= "defmacro") andalso
            is_atom(al_nth(1, al_car(Forms))) andalso
            (not al_null(al_nth(1, al_car(Forms))))) of
            true -> xa_tr_macro_names(
                al_cdr(Forms),
                xa_avl_put(string:lowercase(al_str(al_nth(1, al_car(Forms)))), true, Acc)
            );
            false -> xa_tr_macro_names(al_cdr(Forms), Acc)
        end
    end.

%% First `(method . trait)` of the top-level `trait` forms (and of the `__xa_trait_meta` records seeded from sibling
%% interfaces) whose method name is a user macro, or nil.
xa_tr_macro_hit(Forms, Mset) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            al_pairp(al_cdr(al_car(Forms)))) of
            true -> F = al_car(Forms),
            Hn = string:lowercase(al_str(al_car(F))),
            Hit = case ((Hn =:= "trait") andalso al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))) of
                true -> xa_tr_macro_hit_ms(al_cdr(al_cdr(F)), string:lowercase(al_str(al_car(al_nth(1, F)))), Mset, nil);
                false -> case (al_truthy(xa_str_in(Hn, "__xa_trait_meta", "__xa_trait_meta2")) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(F))))) andalso
                    is_list(al_nth(1, F))) of
                    true -> xa_tr_macro_hit_ms(xa_append_fast(al_nth(4, F), xa_nth_safe(6, F)), al_nth(1, F), Mset, true);
                    false -> nil
                end
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_tr_macro_hit(al_cdr(Forms), Mset);
                false -> Hit
            end;
            false -> xa_tr_macro_hit(al_cdr(Forms), Mset)
        end
    end.

%% First method of one trait's method list (source signatures, or metadata tuples when `meta`) named like a macro.
xa_tr_macro_hit_ms(Ms, Tlow, Mset, Meta) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false ->
            M = al_car(Ms),
            Nm = case (al_truthy(Meta) andalso (is_list(M) andalso M =/= []) andalso is_list(al_car(M))) of
                true -> string:lowercase(al_car(M));
                false -> case ((Meta =:= nil orelse Meta =:= []) andalso
                    al_truthy(xa_trmp_assoc_entry_p(M)) andalso
                    al_pairp(al_cdr(M)) andalso
                    is_atom(al_nth(1, M))) of
                    true -> string:lowercase(al_str(al_nth(1, M)));
                    false -> case ((Meta =:= nil orelse Meta =:= []) andalso
                        (is_list(M) andalso M =/= []) andalso
                        is_atom(al_car(M)) andalso
                        (not al_null(al_car(M)))) of
                        true -> string:lowercase(al_str(al_car(M)));
                        false -> nil
                    end
                end
            end,
            case (al_truthy(Nm) andalso al_truthy(xa_sb_has_p(Nm, Mset))) of
                true -> al_cons(Nm, Tlow);
                false -> xa_tr_macro_hit_ms(al_cdr(Ms), Tlow, Mset, Meta)
            end
    end.

%% Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is in `mset`.
xa_tr_chk_macro_set(Forms, Ifm, Mset) ->
    case (Mset =:= nil orelse Mset =:= []) of
        true -> true;
        false ->
            Hit = xa_tr_macro_hit(
                case (Ifm =:= nil orelse Ifm =:= []) of
                    true -> Forms;
                    false -> xa_append_fast(Forms, Ifm)
                end,
                Mset
            ),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> true;
                false -> error(("Trait error: method " ++ (al_car(Hit) ++ (" of trait " ++ (al_cdr(Hit) ++ (" collides with the definition of " ++ (al_car(Hit) ++ " in this unit")))))))
            end
    end.

%% Rejects a trait method named like a user macro before user macros are expanded and stripped: the macro would
%% silently rewrite every call of the method (and, through a seeded trait, a sibling unit's method) into its
%% expansion. Runs on the forms `xa-expand-user-macros-if` receives, with the sibling interface's metadata.
xa_tr_chk_macro_collide(Forms, Ifm) ->
    xa_tr_chk_macro_set(Forms, Ifm, xa_tr_macro_names(Forms, nil)).

%% Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is bound by an
%% unqualified top-level `(import ...)` in `unqual` (`name -> (mod . "mod/name")`).
xa_tr_chk_unqual_imports(Forms, Ifm, Unqual) ->
    case (Unqual =:= nil orelse Unqual =:= []) of
        true -> true;
        false ->
            Hit = xa_tr_macro_hit(
                case (Ifm =:= nil orelse Ifm =:= []) of
                    true -> Forms;
                    false -> xa_append_fast(Forms, Ifm)
                end,
                Unqual
            ),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> true;
                false ->
                    Uhit = xa_avl_get(al_car(Hit), Unqual),
                    Qn = case (Uhit =:= nil orelse Uhit =:= []) of
                        true -> al_car(Hit);
                        false -> al_cdr(al_cdr(Uhit))
                    end,
                    error(("Trait error: method " ++ (al_car(Hit) ++ (" of trait " ++ (al_cdr(Hit) ++ (" collides with imported " ++ (Qn ++ " in this unit")))))))
            end
    end.

%% Fails closed when a trait method takes the name of a definition, macro or FFI import of this unit (generated
%% struct and ADT helpers included), or a builtin, module-qualified or reserved name. A trait seeded from a
%% sibling unit's interface is checked as well: calls resolve by head name, so such a method would silently
%% capture every call of the existing function in this unit, a private `def-` helper or a builtin alike.
xa_tr_chk_collisions(Ks, Ctx) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case ((al_len(al_car(Ks)) > 2) andalso (al_sub(al_car(Ks), 0, 2) =:= "m:")) of
            true -> Nm = al_sub(al_car(Ks), 2, al_len(al_car(Ks))),
            Tlow = al_cdr(xa_avl_get(al_car(Ks), Ctx)),
            case (al_null(xa_tr_qual_name_ok_p(Nm)) orelse
                al_truthy(xa_tr_reserved_name_p(Nm)) orelse
                al_truthy(xa_tr_builtin_name_p(xa_tr_base_name(Nm)))) of
                true -> error(("Trait error: invalid method name " ++ (Nm ++ (" in trait " ++ Tlow))));
                false -> case (al_truthy(xa_sb_has_p(("f:" ++ Nm), Ctx)) orelse
                    al_truthy(xa_sb_has_p(("g:" ++ Nm), Ctx)) orelse
                    al_truthy(xa_sb_has_p(("x:" ++ Nm), Ctx))) of
                    true -> error(("Trait error: method " ++ (Nm ++ (" of trait " ++ (Tlow ++ (" collides with the definition of " ++ (Nm ++ " in this unit")))))));
                    false -> xa_tr_chk_collisions(al_cdr(Ks), Ctx)
                end
            end;
            false -> xa_tr_chk_collisions(al_cdr(Ks), Ctx)
        end
    end.

%% Splits a declared return spec into `(type . refinement-predicate)`: a two-element `(T pred)` whose predicate
%% mentions `result` or starts with a comparison or type predicate (the shapes `xa-split-ret-refinement-tp` reads as
%% refinements) yields its predicate; any other spec yields `(spec . nil)`.
xa_tr_split_ret(Rawret) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xa_proper_list_p(Rawret)) andalso
        al_pairp(al_cdr(Rawret)) andalso
        al_null(al_cdr(al_cdr(Rawret))) andalso
        al_pairp(al_nth(1, Rawret)) andalso
        is_atom(al_car(Rawret)) andalso
        (not al_null(al_car(Rawret))) andalso
        al_null(xa_str_in(string:lowercase(al_str(al_car(Rawret))), "values", "fn", "struct", "?", "tuple")) andalso
        (al_truthy(xa_ret_mentions_result_p(al_nth(1, Rawret))) orelse
            al_truthy(xa_ret_pred_head_p(al_nth(1, Rawret))))) of
        true -> al_cons(al_car(Rawret), al_nth(1, Rawret));
        false -> [Rawret]
    end.

%% Rewrites the refinement predicate of every `(x T pred)` parameter under the parameter environment, so a trait
%% call inside an inline refinement resolves like one in the body.
xa_tr_rw_prefs(Ps, Env, Tps, Ctx, St, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> [lists:reverse(Acc), St];
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xa_proper_list_p(P)) andalso
                al_pairp(al_cdr(P)) andalso
                al_pairp(al_cdr(al_cdr(P)))) of
                true ->
                    R = xa_tr_rw_expr(al_nth(2, P), Env, Tps, Ctx, St),
                    xa_tr_rw_prefs(
                        al_cdr(Ps),
                        Env,
                        Tps,
                        Ctx,
                        al_nth(2, R),
                        al_cons([al_car(P) | [al_nth(1, P) | al_cons(al_nth(0, R), al_cdr(al_cdr(al_cdr(P))))]], Acc)
                    );
                false -> xa_tr_rw_prefs(al_cdr(Ps), Env, Tps, Ctx, St, al_cons(P, Acc))
            end
    end.

%% Rewrites the leading `requires` / `ensures` / `decreases` clauses of a definition body, an `ensures` clause seeing
%% `result` at the declared return type through `renv`; returns `(clauses remaining-body state)`.
xa_tr_rw_ctrs(Body, Env, Renv, Tps, Ctx, St, Acc) ->
    case ((is_list(Body) andalso Body =/= []) andalso
        al_pairp(al_car(Body)) andalso
        is_atom(al_car(al_car(Body))) andalso
        (not al_null(al_car(al_car(Body)))) andalso
        al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Body)))), "requires", "ensures", "decreases"))) of
        true ->
            C = al_car(Body),
            R = xa_tr_rw_args(
                al_cdr(C),
                case (string:lowercase(al_str(al_car(C))) =:= "ensures") of
                    true -> Renv;
                    false -> Env
                end,
                Tps,
                Ctx,
                St,
                nil,
                nil
            ),
            xa_tr_rw_ctrs(
                al_cdr(Body),
                Env,
                Renv,
                Tps,
                Ctx,
                al_nth(2, R),
                al_cons(al_cons(al_car(C), al_nth(0, R)), Acc)
            );
        false -> [lists:reverse(Acc), Body, St]
    end.

%% Rewrites a definition's signature and body: parameter refinements, the return refinement `rpred` and the leading
%% contract clauses (both seeing `result` at the declared return type `rty`), then the body. Returns
%% `(params return-predicate body state)`.
xa_tr_rw_sig_body(Ps, Body, Env, Rty, Rpred, Tps, Ctx, St) ->
    Pr = xa_tr_rw_prefs(Ps, Env, Tps, Ctx, St, nil),
    Renv = xa_avl_put("result", Rty, Env),
    Rr = case (Rpred =:= nil orelse Rpred =:= []) of
        true -> [nil, nil, al_nth(1, Pr)];
        false -> xa_tr_rw_expr(Rpred, Renv, Tps, Ctx, al_nth(1, Pr))
    end,
    Cr = xa_tr_rw_ctrs(Body, Env, Renv, Tps, Ctx, al_nth(2, Rr), nil),
    Br = xa_tr_rw_body(
        al_nth(1, Cr),
        Env,
        xa_trmp_want_put(Tps, xa_trat_fix_ty(Rty, Tps, Ctx)),
        Ctx,
        al_nth(2, Cr),
        nil
    ),
    [al_nth(0, Pr), al_nth(0, Rr), xa_append_fast(al_nth(0, Cr), al_nth(0, Br)), al_nth(2, Br)].

%% Rewrites one ordinary definition under its parameter environment: inline refinements, contracts and body.
xa_tr_rw_def(F, Hi, Ctx, St) ->
    Ps = al_nth(2, F),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
    Spl = case al_truthy(al_nth(0, Sig)) of
        true -> xa_tr_split_ret(al_nth(1, Sig));
        false -> [nil]
    end,
    R = xa_tr_rw_sig_body(
        Ps,
        al_nth(4, Sig),
        xa_tr_params_env(Ps, nil),
        al_car(Spl),
        al_cdr(Spl),
        xa_trmp_def_tps(al_nth(0, Hi), xa_str_list_to_avl(al_nth(2, Hi), nil), Ctx),
        Ctx,
        St
    ),
    Ret = case al_null(al_cdr(Spl)) of
        true -> al_nth(1, Sig);
        false -> [al_car(Spl), al_nth(1, R)]
    end,
    Tail = case al_truthy(al_nth(2, Sig)) of
        true -> al_cons(al_nth(3, Sig), al_nth(2, R));
        false -> al_nth(2, R)
    end,
    Full = case al_truthy(al_nth(0, Sig)) of
        true -> ['->' | al_cons(Ret, Tail)];
        false -> Tail
    end,
    [[al_car(F) | [al_nth(1, F) | al_cons(al_nth(0, R), Full)]], al_nth(3, R)].

%% Builds one monomorphized instance of a constrained generic, rewriting its body at the bound types. The
%% specialized header keeps the unconstrained type parameters and every effect parameter of the template, so a
%% `!e` capability spec carried over from the template still names a declared effect variable. The body is
%% walked with the concrete substitution in `tps`, so its local `let`, `lambda`, `bind` and `__xa_uniq`
%% annotations are instantiated as well as its header. An instance of a parameterized impl's method template
%% carries its own complete substitution, which binds every type parameter of the template and leaves none
%% abstract in the generated helper.
xa_tr_make_spec(It, Ctx, St) ->
    Fnlow = al_nth(0, It),
    G = al_cdr(xa_avl_get(("g:" ++ Fnlow), Ctx)),
    Cps = al_nth(8, G),
    Benv = xa_nth_safe(4, It),
    Tyenv = xa_trmp_spec_env(
        case (Benv =:= nil orelse Benv =:= []) of
            true -> xa_tr_bind_cps(Cps, al_nth(2, It), nil);
            false -> xa_trdyn_unmark_env(al_nth(10, G), Benv)
        end,
        Ctx
    ),
    Rest = case (Benv =:= nil orelse Benv =:= []) of
        true -> xa_tr_free_tps(al_nth(10, G), Cps, nil);
        false -> xa_trdyn_marked_vars(al_nth(10, G), Benv, nil)
    end,
    Effenv = xa_tref_spec_effenv(xa_nth_safe(14, G), xa_tref_bang_names(al_nth(11, G), nil), Tyenv, Fnlow, Ctx),
    Gp = xa_tref_spec_parts(G, Effenv),
    Hps = xa_append_fast(
        xa_tr_syms(Rest, nil),
        xa_tr_eff_syms(xa_tref_undet(al_nth(11, G), Effenv, nil), nil)
    ),
    Nps = xa_tr_subst_params(al_nth(0, Gp), Tyenv, nil),
    Nhdr = case (Hps =:= nil orelse Hps =:= []) of
        true -> al_sym(al_nth(1, It));
        false -> al_cons(al_sym(al_nth(1, It)), Hps)
    end,
    Spl = case al_truthy(al_nth(3, G)) of
        true -> xa_tr_split_ret(al_nth(1, Gp));
        false -> [nil]
    end,
    Rty = xa_trat_subst_sub(al_car(Spl), Tyenv),
    R = xa_tr_rw_sig_body(
        Nps,
        al_nth(3, Gp),
        xa_tr_params_env(Nps, nil),
        Rty,
        al_cdr(Spl),
        xa_trmp_spec_tps(Fnlow, G, Tyenv, xa_str_list_to_avl(Rest, nil), Ctx),
        Ctx,
        [al_nth(0, St), al_nth(1, St), al_nth(3, It)]
    ),
    Ret = case al_null(al_cdr(Spl)) of
        true -> Rty;
        false -> [Rty, al_nth(1, R)]
    end,
    Tail = case (al_truthy(al_nth(5, G)) andalso al_null(xa_tref_pure_sym_p(al_nth(2, Gp)))) of
        true -> al_cons(al_nth(2, Gp), al_nth(2, R));
        false -> al_nth(2, R)
    end,
    Full = case al_truthy(al_nth(3, G)) of
        true -> ['->' | al_cons(Ret, Tail)];
        false -> Tail
    end,
    St2 = al_nth(3, R),
    [[al_nth(0, G) | [Nhdr | al_cons(al_nth(0, R), Full)]] | [al_nth(0, St2), al_nth(1, St2), al_nth(2, St)]].

%% Lowercase trait bounds of one type parameter of a template, or `t` when the template leaves it unconstrained.
xa_tr_bounds_of(Nm, Cps) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> true;
        false -> case (Nm =:= al_car(al_car(Cps))) of
            true -> xa_tr_low_list(al_cdr(al_car(Cps)), nil);
            false -> xa_tr_bounds_of(Nm, al_cdr(Cps))
        end
    end.

%% Lowercases every name of a list.
xa_tr_low_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_tr_low_list(al_cdr(Xs), al_cons(string:lowercase(al_car(Xs)), Acc))
    end.

%% Maps every type parameter of a template to its bounds for the abstract-mode rewriter.
xa_tr_abs_tps(Alltp, Cps, Acc) ->
    case (Alltp =:= nil orelse Alltp =:= []) of
        true -> Acc;
        false ->
            xa_tr_abs_tps(
                al_cdr(Alltp),
                Cps,
                xa_avl_put(al_car(Alltp), xa_tr_bounds_of(al_car(Alltp), Cps), Acc)
            )
    end.

%% Builds the abstract check copy `<fn>__xat__chk` of a constrained generic template: the template with its type
%% variables kept abstract (constraints dropped) and its body rewritten in abstract mode, where a trait call on a
%% type variable must be covered by that variable's bounds and becomes a typed stub, and a constrained generic
%% call checks its constraints and calls the callee's own check copy. Emitted as a private definition, the copy
%% is typechecked and capability-checked like any dead code, so a template is checked even when nothing calls
%% it, while the tree shaker drops the copy from the binary; nothing ever calls it.
xa_tr_make_chk(Fnlow, Ctx, St) ->
    G = al_cdr(xa_avl_get(("g:" ++ Fnlow), Ctx)),
    Alltp = al_nth(10, G),
    Ab = xa_trmp_chk_tps(Fnlow, G, xa_avl_put(" ?abs", true, xa_tr_abs_tps(Alltp, al_nth(8, G), nil)), Ctx),
    Tps = al_car(Ab),
    Hps = xa_append_fast(
        xa_tr_syms(Alltp, nil),
        xa_append_fast(al_cdr(Ab), xa_tr_eff_syms(al_nth(11, G), nil))
    ),
    Nhdr = al_cons(al_sym(xa_tr_chk_name(Fnlow)), Hps),
    Ps = xa_trmp_fix_params(al_nth(2, G), Tps, Ctx, nil),
    Ret0 = xa_trat_fix_ty(al_nth(4, G), Tps, Ctx),
    Spl = case al_truthy(al_nth(3, G)) of
        true -> xa_tr_split_ret(Ret0);
        false -> [nil]
    end,
    R = xa_tr_rw_sig_body(
        Ps,
        al_nth(7, G),
        xa_tr_params_env(Ps, nil),
        al_car(Spl),
        al_cdr(Spl),
        Tps,
        Ctx,
        St
    ),
    Ret = case al_null(al_cdr(Spl)) of
        true -> Ret0;
        false -> [al_car(Spl), al_nth(1, R)]
    end,
    Tail = case al_truthy(al_nth(5, G)) of
        true -> al_cons(al_nth(6, G), al_nth(2, R));
        false -> al_nth(2, R)
    end,
    Full = case al_truthy(al_nth(3, G)) of
        true -> ['->' | al_cons(Ret, Tail)];
        false -> Tail
    end,
    [['defun-local' | [Nhdr | al_cons(al_nth(0, R), Full)]], al_nth(3, R)].

%% Drains the specialization worklist, emitting each instance and queueing the ones it reaches.
xa_tr_drain(St, Ctx, Acc) ->
    case al_null(al_nth(1, St)) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            It = al_car(al_nth(1, St)),
            R = xa_tr_make_spec(It, Ctx, [al_nth(0, St), al_cdr(al_nth(1, St)), al_nth(2, St)]),
            xa_tr_drain(al_cdr(R), Ctx, al_cons(al_car(R), Acc))
    end.

%% Walks the top level, replacing each constrained generic template by its abstract check copy and rewriting
%% every other definition and expression; a form left wrapped by module flattening is rewritten inside its
%% `__xa_mod_top` wrapper the same way.
xa_tr_rw_top(Forms, Ctx, St, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [lists:reverse(Acc), St];
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (al_truthy(xa_str_in(Hn, "defun", "defun-local", "def", "def-")) andalso
                        al_pairp(al_cdr(al_cdr(F)))) of
                        true -> Hi = xa_parse_fn_hdr(al_nth(1, F), "Function error"),
                        R = case al_truthy(xa_sb_has_p(("g:" ++ al_nth(0, Hi)), Ctx)) of
                            true -> xa_tr_make_chk(al_nth(0, Hi), Ctx, St);
                            false -> xa_tr_rw_def(F, Hi, Ctx, St)
                        end,
                        xa_tr_rw_top(al_cdr(Forms), Ctx, al_nth(1, R), al_cons(al_nth(0, R), Acc));
                        false -> case al_truthy(xa_str_in(
                            Hn,
                            "export",
                            "extern-c",
                            "export-c",
                            "defmacro",
                            "__xa_mod_priv_meta",
                            "__xa_type_meta",
                            "__xa_struct_meta",
                            "__xa_data_meta"
                        )) of
                            true -> xa_tr_rw_top(al_cdr(Forms), Ctx, St, al_cons(F, Acc));
                            false -> case ((Hn =:= "__xa_mod_top") andalso al_pairp(al_cdr(al_cdr(F)))) of
                                true -> R_1 = xa_tr_rw_top1([al_nth(2, F)], Ctx, St),
                                xa_tr_rw_top(
                                    al_cdr(Forms),
                                    Ctx,
                                    al_nth(1, R_1),
                                    al_cons(['__xa_mod_top', al_nth(1, F), al_car(al_nth(0, R_1))], Acc)
                                );
                                false -> R_2 = xa_tr_rw_expr(F, nil, nil, Ctx, St),
                                xa_tr_rw_top(al_cdr(Forms), Ctx, al_nth(2, R_2), al_cons(al_nth(0, R_2), Acc))
                            end
                        end
                    end;
                false -> xa_tr_rw_top(al_cdr(Forms), Ctx, St, al_cons(F, Acc))
            end
    end.

%% Indirection keeping `xa-tr-rw-top` free of non-tail direct self-recursion.
xa_tr_rw_top1(Forms, Ctx, St) ->
    xa_tr_rw_top(Forms, Ctx, St, nil).

%% Start index of the last `__xat_` marker of a generated name: the split point between `<fn>` and its suffix.
xa_tr_last_xat(S, I, Best) ->
    J = string_find(S, "__xat_", I),
    case (J < 0) of
        true -> Best;
        false -> xa_tr_last_xat(S, (J + 1), J)
    end.

%% Lowercase names of the module-qualified definitions the trait passes generated (the specializations and check
%% copy of a module's constrained generic): exactly the `__xat_` names containing `/`, since user code can bind
%% no `__xat_` name and an impl helper name never contains `/`.
xa_tr_gen_qual_names(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Nm = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                al_truthy(xa_str_in(string:lowercase(al_str(al_car(F))), "defun", "defun-local", "def", "def-"))) of
                true -> xa_tr_def_name(F);
                false -> nil
            end,
            xa_tr_gen_qual_names(
                al_cdr(Forms),
                case (al_truthy(Nm) andalso
                    al_truthy(xa_tr_reserved_name_p(Nm)) andalso
                    (string_find(Nm, "/", 0) >= 0)) of
                    true -> al_cons(Nm, Acc);
                    false -> Acc
                end
            )
    end.

%% Grants one module authorization slot per generated module-qualified name.
xa_tr_auth_counts(Names, Ac) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Ac;
        false -> xa_tr_auth_counts(al_cdr(Names), xa_mod_ac_inc(("fn:" ++ al_car(Names)), Ac))
    end.

%% Gives each generated module-qualified name the privacy of its template: a specialization or check copy of a
%% module-private generic stays private to that module.
xa_tr_auth_priv(Names, Pm) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Pm;
        false ->
            Nm = al_car(Names),
            Tm = xa_avl_get(al_sub(Nm, 0, xa_tr_last_xat(Nm, 0, 0)), Pm),
            xa_tr_auth_priv(
                al_cdr(Names),
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Pm;
                    false -> xa_avl_put(Nm, al_cdr(Tm), Pm)
                end
            )
    end.

%% Carries the owning module of every impl helper Pass A lowered into the module privacy map, under the
%% `__xat_own:<helper>` keys the enforcement pass reads. A key of that shape names no symbol a program can
%% reference, so it extends the map without changing what it says about any name.
xa_tr_own_privs(Owners, Pm) ->
    case (Owners =:= nil orelse Owners =:= []) of
        true -> Pm;
        false ->
            xa_tr_own_privs(
                al_cdr(Owners),
                xa_avl_put(("__xat_own:" ++ al_car(al_car(Owners))), al_cdr(al_car(Owners)), Pm)
            )
    end.

%% Rewrites the first module privacy record with the generated names authorized and every module impl helper's
%% owning module recorded.
xa_tr_auth_mod_loop(Forms, Names, Owners, Done, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((Done =:= nil orelse Done =:= []) andalso
                (is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= '__xa_mod_priv_meta') andalso
                al_pairp(al_cdr(F))) of
                true ->
                    xa_tr_auth_mod_loop(
                        al_cdr(Forms),
                        Names,
                        Owners,
                        true,
                        al_cons([
                            '__xa_mod_priv_meta',
                            xa_tr_auth_priv(Names, xa_tr_own_privs(Owners, al_nth(1, F))),
                            xa_tr_auth_counts(Names, xa_nth_safe(2, F))
                        ], Acc)
                    );
                false -> xa_tr_auth_mod_loop(al_cdr(Forms), Names, Owners, Done, al_cons(F, Acc))
            end
    end.

%% Module flattening authorizes every `mod/name` definition it emits, and the enforcement pass rejects any other
%% one as forged. A constrained generic declared inside a `(module ...)` is specialized under its qualified
%% name, so the generated names are authorized here, keeping each owned by its module for privacy; the impl
%% helpers of a module's `(impl ...)` keep that module's privacy through their recorded owner, and `extra`
%% carries the same record for the helpers a module's parameterized impl was monomorphized into.
xa_tr_auth_mod(Forms, Ctx, Extra) ->
    Names = xa_tr_gen_qual_names(Forms, nil),
    Owners = xa_append_fast(xa_tr_own_ks(xa_avl_keys_stk([Ctx], nil), Ctx, nil), Extra),
    case ((Names =:= nil orelse Names =:= []) andalso (Owners =:= nil orelse Owners =:= [])) of
        true -> Forms;
        false -> xa_tr_auth_mod_loop(Forms, Names, Owners, nil, nil)
    end.

%% The owning module of every specialization Pass B built from a module's parameterized impl, read back from
%% the `so:` keys of the worklist state. Such a helper is named only when its instance is queued, so its owner
%% is carried through the worklist rather than through the trait table.
xa_tr_spec_owner_ks(Ks, Seen, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            xa_tr_spec_owner_ks(
                al_cdr(Ks),
                Seen,
                case ((al_len(K) > 3) andalso (al_sub(K, 0, 3) =:= "so:")) of
                    true -> al_cons(al_cons(al_sub(K, 3, al_len(K)), al_cdr(xa_avl_get(K, Seen))), Acc);
                    false -> Acc
                end
            )
    end.

%% Prepends `(nm . own)` to the impl-owner list, plus `((xa-tr-chk-name nm) . own)` for parameterized-impl
%% templates (`__xat_bimpl_*`) so their Pass B abstract check copies keep the impl or trait module's privacy.
xa_tr_own_ks_cons(Nm, Own, Acc) ->
    Acc1 = al_cons(al_cons(Nm, Own), Acc),
    case al_truthy(xa_tr_bimpl_name_p(Nm)) of
        true -> al_cons(al_cons(xa_tr_chk_name(Nm), Own), Acc1);
        false -> Acc1
    end.

%% The impl helpers a module's impl lowered to, each paired with the module that wrote it, read back from the
%% `io:` keys of the trait table.
xa_tr_own_ks(Ks, Ctx, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            xa_tr_own_ks(
                al_cdr(Ks),
                Ctx,
                case ((al_len(K) > 3) andalso (al_sub(K, 0, 3) =:= "io:")) of
                    true -> xa_tr_own_ks_cons(al_sub(K, 3, al_len(K)), al_cdr(xa_avl_get(K, Ctx)), Acc);
                    false -> Acc
                end
            )
    end.

%% Pass B entry point: rejects trait methods that would capture an existing name, then direct dispatch, one
%% abstract check copy per template, and every reachable monomorphized instance, appended in order.
xa_tr_pass_b(Forms, Ctx0) ->
    xa_tr_pass_b_x(Forms, nil, Ctx0).

%% Pass B over `forms` with Wave-T14 templates imported from sibling units (`extra`): their signatures join the
%% table, so calls in `forms` instantiate them, but they are neither rewritten nor given a check copy here (the
%% defining unit checked them), and only the instances reached from this unit's code are emitted.
xa_tr_pass_b_x(Forms00, Extra, Ctx0) ->
    Forms = xa_trxu_strip_tdefs(Forms00),
    Ctx = xa_tr_collect_sigs(
        case (Extra =:= nil orelse Extra =:= []) of
            true -> Forms;
            false -> xa_append_fast(Forms, Extra)
        end,
        xa_tr_collect_dmetas(Forms, Ctx0)
    ),
    _Col = xa_tr_chk_collisions(xa_avl_keys_stk([Ctx], nil), Ctx),
    _Atc = xa_trat_chk_def_collisions(xa_avl_keys_stk([Ctx], nil), Ctx),
    R = xa_tr_rw_top(Forms, Ctx, [nil, nil, 0], nil),
    D = xa_tr_drain(al_nth(1, R), Ctx, nil),
    Seen = al_nth(0, al_cdr(D)),
    Out = xa_append_fast(al_nth(0, R), xa_append_fast(al_car(D), xa_trdyn_thunk_forms(Seen))),
    xa_tr_auth_mod(
        case (Extra =:= nil orelse Extra =:= []) of
            true -> Out;
            false -> xa_append_fast(Out, xa_tgx_chk_stubs(Out, Extra, Ctx))
        end,
        Ctx,
        xa_tr_spec_owner_ks(xa_avl_keys_stk([Seen], nil), Seen, nil)
    ).

%% Seeds the macro table with a sibling module's `__xa_struct_meta` declaration for separate `.xao` compilation.
xa_mac_seed_struct_meta(F, Stbl) ->
    Nstr = al_nth(1, F),
    Nf = al_nth(2, F),
    Ftypes = case al_pairp(al_cdr(al_cdr(al_cdr(F)))) of
        true -> al_nth(3, F);
        false -> nil
    end,
    Ntparams = case (al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(F))))) andalso is_number(al_nth(4, F))) of
        true -> al_nth(4, F);
        false -> 0
    end,
    Tparams = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F))))))) of
        true -> al_nth(6, F);
        false -> nil
    end,
    Isf64raw = case (Ntparams =:= 0) of true -> xa_typ_all_f64_fields_p(Ftypes); false -> nil end,
    Isi64raw = case al_truthy(Isf64raw) of
        true -> nil;
        false -> case (Ntparams =:= 0) of true -> xa_typ_all_i64_fields_p(Ftypes); false -> nil end
    end,
    Rk = case al_truthy(Isf64raw) of
        true -> f64;
        false -> case al_truthy(Isi64raw) of
            true -> i64;
            false -> nil
        end
    end,
    St1 = xa_avl_put(("__typ_decl:" ++ Nstr), [nil, Ntparams, Tparams], Stbl),
    St2 = case (Rk =:= nil orelse Rk =:= []) of
        true -> St1;
        false -> xa_avl_put(("__struct_raw:" ++ Nstr), Rk, St1)
    end,
    xa_avl_put(Nstr, al_cons(al_sym(("__struct_" ++ Nstr)), Nf), St2).

%% Seeds the macro table with a sibling module's `__xa_data_meta` ADT tags and variants for separate `.xao` compilation,
%% failing closed when a different type already owns the same tag base (two units must never share a discriminant range).
xa_mac_seed_data_meta(F, Stbl) ->
    Tname = al_nth(1, F),
    Base = al_nth(2, F),
    Owner = xa_avl_get(("__data_base:" ++ al_str(Base)), Stbl),
    _Bchk = case ((Owner =:= nil orelse Owner =:= []) orelse (al_cdr(Owner) =:= Tname)) of
        true -> true;
        false -> error(("Data error: ADT tag base " ++ (al_str(Base) ++ (" is shared by " ++ (al_cdr(Owner) ++ (" and " ++ Tname))))))
    end,
    Vmeta = al_nth(3, F),
    Ntparams = case (al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(F))))) andalso is_number(al_nth(4, F))) of
        true -> al_nth(4, F);
        false -> 0
    end,
    Tparams = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F)))))) of
        true -> al_nth(5, F);
        false -> nil
    end,
    Rawvars = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F))))))) of
        true -> al_nth(6, F);
        false -> nil
    end,
    _Th1 = Stbl,
    _Th2 = xa_avl_put(("__data_base:" ++ al_str(Base)), Tname, _Th1),
    _Th3 = xa_avl_put(("__data_type:" ++ Tname), [Tname, Base, Vmeta, Ntparams, Tparams, Rawvars], _Th2),
    _Th4 = xa_avl_put(("__typ_decl:" ++ Tname), [true, Ntparams, Tparams], _Th3),
    xa_mac_data_put_vars(Vmeta, Tname, Base, Vmeta, _Th4).

%% Extracts the generic type-parameter list from either `__xa_struct_meta` or `__xa_data_meta`.
xa_mac_meta_tparams(F) ->
    case (al_car(F) =:= '__xa_struct_meta') of
        true -> case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F))))))) of
            true -> al_nth(6, F);
            false -> nil
        end;
        false -> case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F)))))) of
            true -> al_nth(5, F);
            false -> nil
        end
    end.

%% Checks whether a qualified name `mod/base` belongs to a sibling module in `seed-mods` that does NOT export `base`.
xa_mac_seed_is_priv_p(Nm, SeedMods) ->
    case (SeedMods =:= nil orelse SeedMods =:= []) of
        true -> nil;
        false ->
            Sl = xa_mod_last_slash(Nm, 0, -1),
            case (Sl =< 0) of
                true -> nil;
                false ->
                    Mhit = xa_avl_get(al_sub(Nm, 0, Sl), SeedMods),
                    case (Mhit =:= nil orelse Mhit =:= []) of
                        true -> nil;
                        false -> al_null(xa_sb_has_p(al_sub(Nm, (Sl + 1), al_len(Nm)), al_nth(0, al_cdr(Mhit))))
                    end
            end
    end.

%% Filters a sibling `__xa_data_meta` variant list to exclude module-private variants before registering `__data_var:` pattern heads.
xa_mac_seed_pub_vmeta(Vmeta, SeedMods, Acc) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ent = al_car(Vmeta),
            Vname = string:lowercase(al_car(Ent)),
            xa_mac_seed_pub_vmeta(
                al_cdr(Vmeta),
                SeedMods,
                case al_truthy(xa_mac_seed_is_priv_p(Vname, SeedMods)) of
                    true -> Acc;
                    false -> al_cons(Ent, Acc)
                end
            )
    end.

%% Registers a sibling `__xa_data_meta` into `stbl` while omitting module-private variants from pattern matching,
%% failing closed when a different type already owns the same tag base.
xa_mac_seed_data_meta_vis(F, SeedMods, Stbl) ->
    Tname = string:lowercase(al_nth(1, F)),
    Base = al_nth(2, F),
    Owner = xa_avl_get(("__data_base:" ++ al_str(Base)), Stbl),
    _Bchk = case ((Owner =:= nil orelse Owner =:= []) orelse (al_cdr(Owner) =:= Tname)) of
        true -> true;
        false -> error(("Data error: ADT tag base " ++ (al_str(Base) ++ (" is shared by " ++ (al_cdr(Owner) ++ (" and " ++ Tname))))))
    end,
    Vmeta = al_nth(3, F),
    Ntparams = case (al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(F))))) andalso is_number(al_nth(4, F))) of
        true -> al_nth(4, F);
        false -> 0
    end,
    Tparams = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F)))))) of
        true -> al_nth(5, F);
        false -> nil
    end,
    Rawvars = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F))))))) of
        true -> al_nth(6, F);
        false -> nil
    end,
    PubVmeta = case (SeedMods =:= nil orelse SeedMods =:= []) of
        true -> Vmeta;
        false -> xa_mac_seed_pub_vmeta(Vmeta, SeedMods, nil)
    end,
    S0 = xa_avl_put(
        ("__data_base:" ++ al_str(Base)),
        Tname,
        xa_avl_put(
            ("__data_type:" ++ Tname),
            [Tname, Base, Vmeta, Ntparams, Tparams, Rawvars],
            xa_avl_put(("__typ_decl:" ++ Tname), [true, Ntparams, Tparams], Stbl)
        )
    ),
    xa_mac_data_put_vars(PubVmeta, Tname, Base, Vmeta, S0).

%% Tail-recursive worker for `xa-mac-seed-metas` respecting sibling module export privacy from `seed-mods`.
xa_mac_seed_metas_loop(Ms, SeedMods, Stbl, Alltp) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> xa_avl_put("__all_tparams", Alltp, Stbl);
        false ->
            F = al_car(Ms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_struct_meta')) of
                true -> Nm = string:lowercase(al_nth(1, F)),
                S1 = case al_truthy(xa_mac_seed_is_priv_p(Nm, SeedMods)) of
                    true ->
                        xa_avl_put(
                            ("__typ_decl:" ++ Nm),
                            [
                                true,
                                case (al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(F))))) andalso is_number(al_nth(4, F))) of
                                    true -> al_nth(4, F);
                                    false -> 0
                                end,
                                xa_mac_meta_tparams(F)
                            ],
                            Stbl
                        );
                    false -> xa_mac_seed_struct_meta(F, Stbl)
                end,
                xa_mac_seed_metas_loop(al_cdr(Ms), SeedMods, S1, xa_str_list_to_avl(xa_mac_meta_tparams(F), Alltp));
                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_data_meta')) of
                    true -> xa_mac_seed_metas_loop(
                        al_cdr(Ms),
                        SeedMods,
                        xa_mac_seed_data_meta_vis(F, SeedMods, Stbl),
                        xa_str_list_to_avl(xa_mac_meta_tparams(F), Alltp)
                    );
                    false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_data_base')) of
                        true -> xa_mac_seed_metas_loop(
                            al_cdr(Ms),
                            SeedMods,
                            xa_avl_put(("__data_base_pin:" ++ string:lowercase(al_nth(1, F))), al_nth(2, F), Stbl),
                            Alltp
                        );
                        false -> case al_truthy(xa_nt_meta_form_p(F)) of
                            true -> xa_mac_seed_metas_loop(
                                al_cdr(Ms),
                                SeedMods,
                                xa_avl_put(("__typ_decl:" ++ al_nth(1, F)), [nil, al_nth(2, F), al_nth(3, F)], Stbl),
                                xa_str_list_to_avl(xa_nt_plain_tps(al_nth(3, F), nil), Alltp)
                            );
                            false -> xa_mac_seed_metas_loop(al_cdr(Ms), SeedMods, Stbl, Alltp)
                        end
                    end
                end
            end
    end.

%% Populates an initial macro table and `__all_tparams` set from cross-module interface metadata forms. A linker
%% `(__xa_data_base "name" base)` pin records the whole-program tag base the unit's own `data name` must take.
xa_mac_seed_metas(Ms, Stbl, Alltp) ->
    xa_nt_collect_bases(Ms, xa_mac_seed_metas_loop(Ms, xa_mod_ifm_mods(Ms, nil), Stbl, Alltp)).

%% Runs macro expansion seeded with sibling-module `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` interfaces for
%% incremental `.xao` builds.
xa_expand_macros_seeded(Forms0, Ifm) ->
    al_car(xa_expand_macros_seeded_x(Forms0, Ifm, nil, nil, nil, nil)).

%% Seeded expansion returning `(forms . linked)`. With `plan-p` it also plans the unit's Wave-T14 templates
%% (`xa-tgx-plan`) and returns the private functions they call, which the unit must compile as linkable symbols;
%% the sibling templates `tgen` (`__xa_tgen_meta` records, never part of `ifm`) join Pass B (`xa-tgx-inject`), and the
%% `xif-sig` items of `sigs` give Pass B the result types of sibling functions (`xa-trxu-seed-sigs`).
xa_expand_macros_seeded_x(Forms0, Ifm, Tgen, Privmap, PlanP, Sigs) ->
    case ((Ifm =:= nil orelse Ifm =:= []) andalso (Tgen =:= nil orelse Tgen =:= [])) of
        true -> xa_tgx_expand_plain(Forms0, Privmap, PlanP);
        false -> case (al_null(xa_mac_top_needs_p(Forms0)) andalso
            al_null(xa_ta_has_alias_p(Forms0, Ifm)) andalso
            al_null(xa_tr_needs_p(Forms0)) andalso
            al_null(xa_tr_ifm_needs_p(Ifm)) andalso
            (Tgen =:= nil orelse Tgen =:= [])) of
            true -> [xa_nt_rw_forms(Forms0, xa_mac_seed_metas(Ifm, nil, nil))];
            false -> Pre = xa_expand_seeded_pre_b(Forms0, Ifm, (not (Tgen =:= nil orelse Tgen =:= []))),
            Res0 = al_car(Pre),
            Pa = al_cdr(Pre),
            Lk = case (al_truthy(PlanP) andalso al_truthy(Pa)) of
                true -> al_cdr(xa_tgx_plan(Res0, Privmap, al_cdr(Pa)));
                false -> nil
            end,
            Imp = case (Pa =:= nil orelse Pa =:= []) of
                true -> nil;
                false -> xa_tgx_inject(Res0, Ifm, Tgen)
            end,
            al_cons(xa_mod_enforce_privs_opts(
    case (Pa =:= nil orelse Pa =:= []) of
        true -> Res0;
        false -> xa_tr_pass_b_x(Res0, Imp, xa_trxu_seed_sigs(Sigs, Ifm, xa_trxu_seed_b(Tgen, al_cdr(Pa))))
    end,
    nil
), Lk)
        end
    end.

%% Seeded expansion up to (not including) trait Pass B: `(res0 . pa)`, with `pa` the Pass A result or nil;
%% `force` runs the trait passes even for a unit whose own forms and interface metas need none.
xa_expand_seeded_pre_b(Forms0, Ifm, Force) ->
    _Pre = xa_mod_chk_privs_pre(Forms0),
    Need = case Force of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_tr_needs_p(Forms0) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_tr_ifm_needs_p(Ifm)
            end
    end,
    Pa = case al_truthy(Need) of
        true -> xa_tr_pass_a(Forms0, xa_trat_refined_seed_into(Forms0, xa_tr_seed_ctx(Ifm, nil)));
        false -> nil
    end,
    Forms = xa_trdyn_post_alias(
        xa_expand_type_aliases_if(
            case al_truthy(Need) of
                true -> al_car(Pa);
                false -> Forms0
            end,
            Ifm
        ),
        case al_truthy(Need) of
            true -> al_cdr(Pa);
            false -> nil
        end
    ),
    Seed = xa_mac_seed_metas(Ifm, nil, nil),
    Alltp = begin
        H = xa_avl_get("__all_tparams", Seed),
        case (H =:= nil orelse H =:= []) of
            true -> nil;
            false -> al_cdr(H)
        end
    end,
    St1 = xa_mac_collect_hdrs(Forms, Seed, Alltp),
    Stbl = xa_trat_mac_assoc_map(Pa, xa_nt_collect_bodies(Forms, xa_nt_collect_bases(Forms, St1))),
    al_cons(xa_mac_expand_top_loop(
    xa_nt_rw_forms(Forms, Stbl),
    Stbl,
    al_cons(1, xa_mac_used_names(Forms, nil)),
    nil
), Pa).

%% Reserved stdlib names: a program may define xa-std-* only when it carries the
%% complete genuine stdlib itself (the compiler compiling its own sources).
%% Predicate testing whether a symbol name starts with the reserved `xa-std-` embedded-stdlib prefix.
xa_prep_std_name_p(S) ->
    Low = string:lowercase(S),
    ((al_len(Low) >= 7) andalso (al_sub(Low, 0, 7) =:= "xa-std-")).

%% Private embedded-stdlib entry points that library code (`lib/result.aln`) calls directly so a user override of the
%% public name (`pvec-len`, `pvec-ref`, `try-parse-lisp`) cannot hijack it; any reference embeds the stdlib.
xa_std_twin_name_p(Nm) ->
    ((Nm =:= "xa-pvec-ok-p") orelse
        (Nm =:= "xa-pvec-len") orelse
        (Nm =:= "xa-pvec-ref") orelse
        (Nm =:= "xa-std-parse-lisp-try")).

%% Collects (as an AVL set) the lowercase names the embedded stdlib defines that are neither public API (users may
%% override `pvec-len`, `get-or`, ...) nor `xa-std-*` (guarded by the complete-stdlib rule): every private `xa-pvec-*`.
xa_prep_std_private_names(Std, Acc) ->
    case (Std =:= nil orelse Std =:= []) of
        true -> Acc;
        false ->
            F = al_car(Std),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F)) andalso
                al_truthy(xa_prep_def_head_p(string:lowercase(al_str(al_car(F)))))) of
                true ->
                    Nm = string:lowercase(al_str(al_nth(1, F))),
                    xa_prep_std_private_names(
                        al_cdr(Std),
                        case (al_truthy(xa_pub_std_name_p(Nm)) orelse al_truthy(xa_prep_std_name_p(Nm))) of
                            true -> Acc;
                            false -> xa_avl_put(Nm, true, Acc)
                        end
                    );
                false -> xa_prep_std_private_names(al_cdr(Std), Acc)
            end
    end.

%% Returns the first user top-level definition whose name is a private embedded-stdlib helper (which would replace
%% it for every stdlib caller, e.g. `xa-pvec-empty-node` hijacking `pvec-empty`), or nil.
xa_prep_first_private_def(Forms, Priv) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F0 = al_car(Forms),
            F = case ((is_list(F0) andalso F0 =/= []) andalso
                (al_car(F0) =:= '__xa_mod_top') andalso
                al_pairp(al_cdr(al_cdr(F0)))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            Nm = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            case ((not (Nm =:= nil orelse Nm =:= [])) andalso
                al_truthy(xa_prep_def_head_p(string:lowercase(al_str(al_car(F))))) andalso
                (not al_null(xa_sb_has_p(string:lowercase(al_str(Nm)), Priv)))) of
                true -> al_str(Nm);
                false -> xa_prep_first_private_def(al_cdr(Forms), Priv)
            end
    end.

%% Recognizes top-level value/function definition heads (`defun`, `defun-local`, `def`, `def-`, `defvar`).
xa_prep_def_head_p(Hn) ->
    ((Hn =:= "defun") orelse
        (Hn =:= "defun-local") orelse
        (Hn =:= "def") orelse
        (Hn =:= "def-") orelse
        (Hn =:= "defvar")).

%% Collects all `xa-std-*` definitions written by user code into an AVL set for complete-stdlib verification.
xa_prep_user_std_defs(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F0 = al_car(Forms),
            F = case ((is_list(F0) andalso F0 =/= []) andalso
                (al_car(F0) =:= '__xa_mod_top') andalso
                al_pairp(al_cdr(al_cdr(F0)))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    case (al_truthy(xa_prep_def_head_p(string:lowercase(al_str(al_car(F))))) andalso
                        al_pairp(al_cdr(F)) andalso
                        (not al_null(xa_def_hdr_name(al_nth(1, F)))) andalso
                        al_truthy(xa_prep_std_name_p(al_str(xa_def_hdr_name(al_nth(1, F)))))) of
                        true ->
                            xa_prep_user_std_defs(
                                al_cdr(Forms),
                                xa_avl_put(string:lowercase(al_str(xa_def_hdr_name(al_nth(1, F)))), true, Acc)
                            );
                        false -> xa_prep_user_std_defs(al_cdr(Forms), Acc)
                    end;
                false -> xa_prep_user_std_defs(al_cdr(Forms), Acc)
            end
    end.

%% Returns the first embedded-stdlib `xa-std-*` function missing from user code, or nil if the full stdlib is present.
xa_prep_std_missing(Std, Defs) ->
    case (Std =:= nil orelse Std =:= []) of
        true -> nil;
        false ->
            F = al_car(Std),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_nth(1, F)) andalso
                al_truthy(xa_prep_std_name_p(al_str(al_nth(1, F))))) of
                true ->
                    case al_null(xa_sb_has_p(string:lowercase(al_str(al_nth(1, F))), Defs)) of
                        true -> al_str(al_nth(1, F));
                        false -> xa_prep_std_missing(al_cdr(Std), Defs)
                    end;
                false -> xa_prep_std_missing(al_cdr(Std), Defs)
            end
    end.

%% Finds the first user-defined `xa-std-*` symbol name to report in reserved-name diagnostics.
xa_prep_first_std_def(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> "xa-std-";
        false ->
            F0 = al_car(Forms),
            F = case ((is_list(F0) andalso F0 =/= []) andalso
                (al_car(F0) =:= '__xa_mod_top') andalso
                al_pairp(al_cdr(al_cdr(F0)))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            Nm = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            case ((not (Nm =:= nil orelse Nm =:= [])) andalso
                al_truthy(xa_prep_def_head_p(string:lowercase(al_str(al_car(F))))) andalso
                al_truthy(xa_prep_std_name_p(al_str(Nm)))) of
                true -> al_str(Nm);
                false -> xa_prep_first_std_def(al_cdr(Forms))
            end
    end.

%% User programs may redefine builtin names (reverse, get, str, ...), including via generic headers
%% `(def (name tv...) ...)`. The embedded stdlib is compiled in the same namespace, so its calls to such
%% builtins are respelled __xa_b_<name> (always the real builtin) before it is parsed.
%% Collects builtin names redefined by user code so embedded-stdlib calls to them can be respelled `__xa_b_<name>`.
xa_prep_shadow_names(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F0 = al_car(Forms),
            F = case ((is_list(F0) andalso F0 =/= []) andalso
                (al_car(F0) =:= '__xa_mod_top') andalso
                al_pairp(al_cdr(al_cdr(F0)))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            Nm = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            case ((not (Nm =:= nil orelse Nm =:= [])) andalso
                al_truthy(xa_prep_def_head_p(string:lowercase(al_str(al_car(F))))) andalso
                al_null(al_null(xa_builtin_info(string:lowercase(al_str(Nm)))))) of
                true -> xa_prep_shadow_names(al_cdr(Forms), al_cons(string:lowercase(al_str(Nm)), Acc));
                false -> xa_prep_shadow_names(al_cdr(Forms), Acc)
            end
    end.

%% Tests whether the byte following a candidate builtin name in stdlib source text is a Lisp token delimiter.
xa_prep_delim_p(Txt, E) ->
    case (E >= al_len(Txt)) of
        true -> true;
        false ->
            C = al_at(Txt, E),
            ((C =:= 32) orelse (C =:= 10) orelse (C =:= 41) orelse (C =:= 9))
    end.

%% Rewrites all call-position occurrences of `(<builtin>` in embedded-stdlib source text to `(__xa_b_<builtin>`.
xa_prep_rename_loop(Txt, Pat, Pos, Acc) ->
    P = string_find(Txt, Pat, Pos),
    case (P < 0) of
        true -> xa_join_rev(al_cons(al_sub(Txt, Pos, al_len(Txt)), Acc));
        false ->
            E = (P + al_len(Pat)),
            case al_truthy(xa_prep_delim_p(Txt, E)) of
                true ->
                    xa_prep_rename_loop(
                        Txt,
                        Pat,
                        E,
                        [("(__xa_b_" ++ al_sub(Pat, 1, al_len(Pat))) | al_cons(al_sub(Txt, Pos, P), Acc)]
                    );
                false -> xa_prep_rename_loop(Txt, Pat, E, al_cons(al_sub(Txt, Pos, E), Acc))
            end
    end.

%% Applies `__xa_b_` call-site renaming across embedded-stdlib source text for every user-shadowed builtin.
xa_prep_rename_all(Txt, Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Txt;
        false -> xa_prep_rename_all(xa_prep_rename_loop(Txt, ("(" ++ al_car(Names)), 0, nil), al_cdr(Names))
    end.

%% Embedded-stdlib call sites (and value refs like (apply vec ...)) that a user definition would otherwise
%% hijack are spelled __xa_b_<builtin>; they always resolve to the real builtin, never a user def.
xa_bi_alias_p(Hname) ->
    ((al_len(Hname) > 7) andalso
        (al_at(Hname, 0) =:= 95) andalso
        (al_at(Hname, 1) =:= 95) andalso
        (al_sub(Hname, 0, 7) =:= "__xa_b_")).

%% Strips the internal `__xa_b_` builtin-alias prefix when present to recover the canonical builtin name.
xa_bi_name(Hname) ->
    case al_truthy(xa_bi_alias_p(Hname)) of
        true -> al_sub(Hname, 7, al_len(Hname));
        false -> Hname
    end.

%% True when `nm` is bound by a top-level `(extern-c ...)` of this module (` ?extern_c:<name>` in the struct table
%% `st`). Lowering resolves such a name before any builtin of the same name (xa-air-l-plan-call-opts), as a call and
%% as a value, so every effect, capability and purity check must read it as a foreign function (`!ffi`), never as the
%% builtin it shadows. A `__xa_b_` alias is never an `extern-c` name, so it keeps the builtin, exactly as in lowering.
xa_extern_c_p(Nm, St) ->
    case (not (St =:= nil orelse St =:= [])) of
        true ->
            case al_truthy(xa_sb_has_p(" ?has_extern_c", St)) of
                true ->
                    xa_sb_has_p((" ?extern_c:" ++ Nm), St);
                false -> nil
            end;
        false -> nil
    end.

%% Literal substring replacement loop used to rewrite `(apply vec ` to `(apply __xa_b_vec ` in embedded stdlib text.
xa_prep_rename_sub_loop(Txt, Pat, Rep, Pos, Acc) ->
    P = string_find(Txt, Pat, Pos),
    case (P < 0) of
        true -> xa_join_rev(al_cons(al_sub(Txt, Pos, al_len(Txt)), Acc));
        false ->
            E = (P + al_len(Pat)),
            xa_prep_rename_sub_loop(Txt, Pat, Rep, E, [Rep | al_cons(al_sub(Txt, Pos, P), Acc)])
    end.

%% Returns parsed embedded-stdlib forms, reparsing with `__xa_b_` aliases only when user code shadows a builtin.
xa_prep_std_forms(Expanded) ->
    xa_prep_std_forms_sn(xa_prep_shadow_names(Expanded, nil)).

%% Embedded-stdlib forms (xa-prep-std-forms) for the builtin names `names` user code shadows (xa-prep-shadow-names).
xa_prep_std_forms_sn(Names) ->
    Std0 = case (Names =:= nil orelse Names =:= []) of
        true -> xa_std_embedded_forms();
        false ->
            Txt0 = xa_std_embedded_text(),
            Txt1 = case al_truthy(xa_str_in_list_p("vec", Names)) of
                true -> xa_prep_rename_sub_loop(Txt0, "(apply vec ", "(apply __xa_b_vec ", 0, nil);
                false -> Txt0
            end,
            xa_std_parse_lisp(xa_prep_rename_all(Txt1, Names))
    end,
    al_cons(['__xa_std_begin'], xa_append_fast(Std0, [['__xa_std_end']])).

%% Cheap pre-filter for `xa-prep-check-reserved-std`: does any expanded top-level def name start with `xa-`?
xa_prep_has_xa_def_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F0 = al_car(Forms),
            F = case ((is_list(F0) andalso F0 =/= []) andalso
                (al_car(F0) =:= '__xa_mod_top') andalso
                al_pairp(al_cdr(al_cdr(F0)))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            Nm = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                al_truthy(xa_prep_def_head_p(string:lowercase(al_str(al_car(F)))))) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            Ns = case (Nm =:= nil orelse Nm =:= []) of
                true -> "";
                false -> string:lowercase(al_str(Nm))
            end,
            case ((al_len(Ns) >= 3) andalso (al_sub(Ns, 0, 3) =:= "xa-") andalso (not (Ns =:= "xa-cli-main"))) of
                true -> true;
                false -> xa_prep_has_xa_def_p(al_cdr(Forms))
            end
    end.

%% Enforces the same private-stdlib and partial-`xa-std-*` reservation as `xa-prep-embed-std` even when
%% `embed` is nil (e.g. `air-m4b` / JIT fast paths that skip stdlib prepending).
xa_prep_check_reserved_std(Expanded) ->
    case al_null(xa_prep_has_xa_def_p(Expanded)) of
        true -> Expanded;
        false ->
            Defs = xa_prep_user_std_defs(Expanded, nil),
            Std = xa_std_embedded_forms(),
            case (Defs =:= nil orelse Defs =:= []) of
                true ->
                    Pdef = xa_prep_first_private_def(Expanded, xa_prep_std_private_names(Std, nil)),
                    case (Pdef =:= nil orelse Pdef =:= []) of
                        true -> Expanded;
                        false -> error(("Reserved internal name: " ++ (Pdef ++ " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)")))
                    end;
                false ->
                    Miss = xa_prep_std_missing(Std, Defs),
                    case (Miss =:= nil orelse Miss =:= []) of
                        true -> Expanded;
                        false -> error(("Reserved internal name: " ++ (xa_prep_first_std_def(Expanded) ++ (" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing " ++ (Miss ++ ")")))))
                    end
            end
    end.

%% Prepends the embedded stdlib to expanded user forms (rejecting user redefinitions of its private helpers), or
%% validates a complete self-hosted stdlib when user defines `xa-std-*`.
xa_prep_embed_std(Expanded) ->
    Defs = xa_prep_user_std_defs(Expanded, nil),
    Std = xa_prep_std_forms(Expanded),
    case (Defs =:= nil orelse Defs =:= []) of
        true ->
            Pdef = xa_prep_first_private_def(Expanded, xa_prep_std_private_names(Std, nil)),
            case (Pdef =:= nil orelse Pdef =:= []) of
                true -> xa_append_fast(Std, Expanded);
                false -> error(("Reserved internal name: " ++ (Pdef ++ " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)")))
            end;
        false ->
            Miss = xa_prep_std_missing(Std, Defs),
            case (Miss =:= nil orelse Miss =:= []) of
                true -> Expanded;
                false -> error(("Reserved internal name: " ++ (xa_prep_first_std_def(Expanded) ++ (" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing " ++ (Miss ++ ")")))))
            end
    end.

%% Code handed to the compiler as DATA (xa-jit-sandbox / --eval-fast / daemon compile / --jit-aln forms parsed with the
%% stdlib parse-lisp) carries `#(...)` literals as real vector objects, whereas the file reader produces
%% (__xa_vec_lit ...) forms. Normalise them so a vector literal means the same thing on every path (quoted or not).
%% The same pass gives f64 literals (the readers return boxed f64 atoms for 1.5, -0.0, 1e5, ...) their meaning:
%% an f64 atom in code position becomes (quote <f64>) -- a boxed constant built once at init and typed "f64" -- an
%% f64 atom inside quoted data stays as is, and an f64 case key is a compile error (case keys compare with eq/equal
%% semantics that do not exist for floats; use if with f64= instead).
%% Visit kinds: 1 = code, 4 = quoted data, 5 = case clause, 6 = case key; frame kinds 2 / 3 rebuild a list / vec literal.
xa_nvl_has_vec_list(Xs, Rem) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> Hd = al_car(Xs),
        Tl = al_cdr(Xs),
        case ((is_tuple(Hd) andalso element(1, Hd) =:= al_vec) orelse is_float(Hd)) of
            true -> true;
            false -> case (is_list(Hd) andalso Hd =/= []) of
                true -> xa_nvl_has_vec_list(Tl, al_cons(Hd, Rem));
                false -> xa_nvl_has_vec_list(Tl, Rem)
            end
        end;
        false -> case ((is_tuple(Xs) andalso element(1, Xs) =:= al_vec) orelse is_float(Xs)) of
            true -> true;
            false -> xa_nvl_has_vec(Rem)
        end
    end.

%% Fast-path scan detecting whether an AST contains any raw vector or f64 literal atoms needing normalization.
xa_nvl_has_vec(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (not (is_list(Stk) andalso Stk =/= [])) of
            true -> ((is_tuple(Stk) andalso element(1, Stk) =:= al_vec) orelse is_float(Stk));
            false -> X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xa_nvl_has_vec_list(X, Rem);
                false -> case ((is_tuple(X) andalso element(1, X) =:= al_vec) orelse is_float(X)) of
                    true -> true;
                    false -> xa_nvl_has_vec(Rem)
                end
            end
        end
    end.

%% Pushes raw vector literal elements onto the normalization worklist in index order.
xa_nvl_push_vec_elems(V, I, Mode, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xa_nvl_push_vec_elems(V, (I - 1), Mode, al_cons(al_cons(Mode, al_at(V, I)), Acc))
    end.

%% Collects proper list spine elements in reverse order for `xa-nvl-pk3` worklist pushing.
xa_nvl_rev_kids(X, Acc) ->
    case (is_list(X) andalso X =/= []) of
        true -> xa_nvl_rev_kids(al_cdr(X), al_cons(al_car(X), Acc));
        false -> Acc
    end.

%% push the kids of list x (first kid ends on top); kid 0 gets visit kind ma, kid 1 mb, the rest mc
xa_nvl_pk3(Rev, I, Ma, Mb, Mc, Stk) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Stk;
        false ->
            M = case (I =:= 0) of
                true -> Ma;
                false -> case (I =:= 1) of
                    true -> Mb;
                    false -> Mc
                end
            end,
            xa_nvl_pk3(al_cdr(Rev), (I - 1), Ma, Mb, Mc, al_cons(al_cons(M, al_car(Rev)), Stk))
    end.

%% Counts the proper prefix length of a possibly dotted list during literal normalization.
xa_nvl_list_len(X, N) ->
    case (is_list(X) andalso X =/= []) of
        true -> xa_nvl_list_len(al_cdr(X), (N + 1));
        false -> N
    end.

%% Returns the terminal cdr (nil or dotted atom) of a list during literal normalization.
xa_nvl_list_tail(X) ->
    case (is_list(X) andalso X =/= []) of
        true -> xa_nvl_list_tail(al_cdr(X));
        false -> X
    end.

%% Pops `n` normalized values off the value stack and conses them onto `acc` to rebuild a list or vector literal.
xa_nvl_pop_n(N, Vals, Acc) ->
    case (N =:= 0) of
        true -> al_cons(Acc, Vals);
        false -> xa_nvl_pop_n((N - 1), al_cdr(Vals), al_cons(al_car(Vals), Acc))
    end.

%% True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write).
xa_nvl_same_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case ((is_list(A) andalso A =/= []) andalso
            (is_list(B) andalso B =/= []) andalso
            (al_car(A) =:= al_car(B))) of
            true -> xa_nvl_same_p(al_cdr(A), al_cdr(B));
            false -> nil
        end
    end.

%% Normalizes an f64 atom: stays bare inside quotes and quasiquote templates, errors as a `case` key,
%% and wraps in `(quote <f64>)` in code.
xa_nvl_f64_atom(Kind, X) ->
    case ((Kind =:= 4) orelse (Kind >= 10)) of
        true -> X;
        false -> case (Kind =:= 6) of
            true -> error("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)");
            false -> [quote, X]
        end
    end.

%% Chooses element visit mode for a raw vector literal (`6` inside `case` keys, same depth inside quasiquote, `4` otherwise).
xa_nvl_vec_mode(Kind) ->
    case (Kind =:= 6) of
        true -> Kind;
        false -> case (Kind >= 10) of
            true -> Kind;
            false -> 4
        end
    end.

%% visit modes of (kid0 kid1 kid2+) for a list visited with `kind` whose head symbol is hn
xa_nvl_modes(Kind, Hn) ->
    case (Kind =:= 4) of
        true -> [4, 4, 4];
        false -> case (Kind =:= 6) of
            true -> [6, 6, 6];
            false -> case (Kind =:= 5) of
                true -> [6, 1, 1];
                false -> case (Hn =:= "quote") of
                    true -> [1, 4, 4];
                    false -> case (Hn =:= "quasiquote") of
                        true -> [1, 10, 10];
                        false -> case (Hn =:= "case") of
                            true -> [1, 1, 5];
                            false -> case (Hn =:= "__xa_vec_lit") of
                                true -> [4, 4, 4];
                                false -> [1, 1, 1]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Schedules child normalization for a cons pair inside a quasiquote template (kind >= 10), keeping
%% `__xa_vec_lit` elements at `kind`, stepping depth on 1-arg `unquote`/`unquote-splicing`/`quasiquote`,
%% and walking ordinary pairs cons-by-cons so dotted tails and tail unquotes normalize accurately.
xa_nvl_visit_qq_pair(Kind, X, Stk, Vals) ->
    Hd = al_car(X),
    Tl = al_cdr(X),
    Hn = case is_atom(Hd) of
        true -> string:lowercase(al_str(Hd));
        false -> ""
    end,
    case (Hn =:= "__xa_vec_lit") of
        true -> N = xa_nvl_list_len(X, 0),
        Dtl = xa_nvl_list_tail(X),
        Stk1 = case (not (Dtl =:= nil orelse Dtl =:= [])) of
            true -> [al_cons(Kind, Dtl) | al_cons([7 | al_cons(N, X)], Stk)];
            false -> al_cons([2 | [N, nil, X]], Stk)
        end,
        xa_nvl_loop(xa_nvl_pk3(xa_nvl_rev_kids(X, nil), (N - 1), Kind, Kind, Kind, Stk1), Vals);
        false -> case (((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) andalso
            (is_list(Tl) andalso Tl =/= []) andalso
            al_null(al_cdr(Tl))) of
            true -> Nk = case (Kind =:= 10) of
                true -> 1;
                false -> (Kind - 1)
            end,
            xa_nvl_loop([al_cons(1, Hd) | [al_cons(Nk, al_car(Tl)) | al_cons([2 | [2, nil, X]], Stk)]], Vals);
            false -> case ((Hn =:= "quasiquote") andalso (is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                true -> xa_nvl_loop(
                    [al_cons(1, Hd) | [al_cons((Kind + 1), al_car(Tl)) | al_cons([2 | [2, nil, X]], Stk)]],
                    Vals
                );
                false -> xa_nvl_loop([al_cons(Kind, Hd) | [al_cons(Kind, Tl) | al_cons(al_cons(8, X), Stk)]], Vals)
            end
        end
    end.

%% Schedules child normalization for a cons list according to `xa-nvl-modes` and handles improper dotted tails.
xa_nvl_visit_pair(Kind, X, Stk, Vals) ->
    case (Kind >= 10) of
        true -> xa_nvl_visit_qq_pair(Kind, X, Stk, Vals);
        false ->
            N = xa_nvl_list_len(X, 0),
            Tl = xa_nvl_list_tail(X),
            Hn = case is_atom(al_car(X)) of
                true -> string:lowercase(al_str(al_car(X)));
                false -> ""
            end,
            Md = xa_nvl_modes(Kind, Hn),
            Stk1 = case ((not (Tl =:= nil orelse Tl =:= [])) andalso
                ((Kind =:= 4) orelse ((Kind =:= 6) andalso is_float(Tl)))) of
                true -> [al_cons(al_nth(2, Md), Tl) | al_cons([7 | al_cons(N, X)], Stk)];
                false -> al_cons([2 | [N, Tl, X]], Stk)
            end,
            xa_nvl_loop(
                xa_nvl_pk3(xa_nvl_rev_kids(X, nil), (N - 1), al_car(Md), al_nth(1, Md), al_nth(2, Md), Stk1),
                Vals
            )
    end.

%% Dispatches literal normalization on pairs, raw vectors (to `__xa_vec_lit`), f64 atoms, and pass-through atoms.
xa_nvl_visit(Kind, X, Stk, Vals) ->
    case (is_list(X) andalso X =/= []) of
        true -> xa_nvl_visit_pair(Kind, X, Stk, Vals);
        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
            true -> N = al_len(X),
            xa_nvl_loop(
                xa_nvl_push_vec_elems(X, (N - 1), xa_nvl_vec_mode(Kind), al_cons(al_cons(3, N), Stk)),
                Vals
            );
            false -> case is_float(X) of
                true -> xa_nvl_loop(Stk, al_cons(xa_nvl_f64_atom(Kind, X), Vals));
                false -> xa_nvl_loop(Stk, al_cons(X, Vals))
            end
        end
    end.

%% Explicit-stack driver normalizing raw `#(...)` vectors and f64 literals identically across file and
%% data-reader paths, reusing unchanged pairs by identity (`eq`) so shared datums never split.
xa_nvl_loop(Stk, Vals) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_car(Vals);
        false ->
            Fr = al_car(Stk),
            Kind = al_car(Fr),
            X = al_cdr(Fr),
            case (Kind =:= 2) of
                true -> Pr = xa_nvl_pop_n(al_car(X), Vals, al_nth(1, X)),
                xa_nvl_loop(
                    al_cdr(Stk),
                    al_cons(case al_truthy(xa_nvl_same_p(al_car(Pr), al_nth(2, X))) of
                        true -> al_nth(2, X);
                        false -> al_car(Pr)
                    end, al_cdr(Pr))
                );
                false -> case (Kind =:= 3) of
                    true -> Pr_1 = xa_nvl_pop_n(X, Vals, nil),
                    xa_nvl_loop(al_cdr(Stk), al_cons(al_cons('__xa_vec_lit', al_car(Pr_1)), al_cdr(Pr_1)));
                    false -> case (Kind =:= 7) of
                        true -> Pr_2 = xa_nvl_pop_n(al_car(X), al_cdr(Vals), al_car(Vals)),
                        xa_nvl_loop(
                            al_cdr(Stk),
                            al_cons(case al_truthy(xa_nvl_same_p(al_car(Pr_2), al_cdr(X))) of
                                true -> al_cdr(X);
                                false -> al_car(Pr_2)
                            end, al_cdr(Pr_2))
                        );
                        false -> case (Kind =:= 8) of
                            true -> A = al_car(al_cdr(Vals)),
                            D = al_car(Vals),
                            xa_nvl_loop(
                                al_cdr(Stk),
                                al_cons(case ((A =:= al_car(X)) andalso (D =:= al_cdr(X))) of
                                    true -> X;
                                    false -> al_cons(A, D)
                                end, al_cdr(al_cdr(Vals)))
                            );
                            false -> xa_nvl_visit(Kind, X, al_cdr(Stk), Vals)
                        end
                    end
                end
            end
    end.

%% Entry point normalizing raw vector and f64 literals per top-level form only when `xa-nvl-has-vec` detects them.
xa_norm_vec_lits(Forms) ->
    case al_truthy(xa_nvl_has_vec([Forms])) of
        true -> xa_nvl_forms(Forms);
        false -> Forms
    end.

%% Public embedded-stdlib functions (the only stdlib names user code may call; everything else in the stdlib is
%% xa-std-* internals). --jit-aln / xa-jit-call compile only embeds the stdlib when the program mentions one of them,
%% so an in-process JIT call stays a sub-millisecond operation.
xa_pub_std_name_p(Nm) ->
    ((Nm =:= "pvec-empty") orelse
        (Nm =:= "pvecp") orelse
        (Nm =:= "pvec-len") orelse
        (Nm =:= "pvec-ref") orelse
        (Nm =:= "pvec-set") orelse
        (Nm =:= "pvec-push") orelse
        (Nm =:= "map-get-or") orelse
        (Nm =:= "get-or") orelse
        (Nm =:= "vec-get-or") orelse
        (Nm =:= "pvec-get-or") orelse
        (Nm =:= "list-head-or") orelse
        (Nm =:= "try-parse-lisp")).

%% Fast scan testing whether JIT user forms reference public stdlib (`pvec-*`), its private library entry points
%% (`xa-std-twin-name-p`), or `unquote-splicing`, avoiding unneeded stdlib embedding. Raw `#(...)` vectors in
%% data-built forms (`xa-jit-call` input, not yet normalized) are searched too, since a quasiquoted vector
%% template evaluates its `,`/`,@` elements.
xa_forms_use_std_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xa_forms_use_std_p([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))]);
                false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                    true -> xa_forms_use_std_p(al_cons(xa_qq_vec_to_list(X, (al_len(X) - 1), nil), al_cdr(Stk)));
                    false -> case (is_atom(X) andalso al_truthy(xa_pub_std_name_p(string:lowercase(al_str(X))))) of
                        true -> true;
                        false -> case (is_atom(X) andalso al_truthy(xa_std_twin_name_p(string:lowercase(al_str(X))))) of
                            true -> true;
                            false -> case (is_atom(X) andalso (string:lowercase(al_str(X)) =:= "unquote-splicing")) of
                                true -> true;
                                false -> xa_forms_use_std_p(al_cdr(Stk))
                            end
                        end
                    end
                end
            end
    end.

%% Fused single-pass frontend scan flags: 1=has_vec/f64, 2=has_mod, 4=needs_mac, 8=has_uniq.
%% Sets a feature bit in the fused frontend scan bitmask when `condp` holds.
xa_fe_flag_set(Flags, Bit, Condp) ->
    case (al_truthy(Condp) andalso ((Flags band Bit) =:= 0)) of
        true -> (Flags bor Bit);
        false -> Flags
    end.

%% Checks `case` datum key lists for raw vector/f64 literals to set frontend bit 1.
xa_fe_case_keys_has_vec(Cls, Flags) ->
    case (not ((Flags band 1) =:= 0)) of
        true -> Flags;
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> Flags;
            false -> Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_nvl_has_vec([al_car(Cl)]))) of
                true -> (Flags bor 1);
                false -> xa_fe_case_keys_has_vec(al_cdr(Cls), Flags)
            end
        end
    end.

%% Checks `match`/`recv-match` patterns for raw vector/f64 literals to set frontend bit 1.
xa_fe_match_pats_has_vec(Cls, Flags) ->
    case (not ((Flags band 1) =:= 0)) of
        true -> Flags;
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> Flags;
            false -> Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_nvl_has_vec([al_car(Cl)]))) of
                true -> (Flags bor 1);
                false -> xa_fe_match_pats_has_vec(al_cdr(Cls), Flags)
            end
        end
    end.

%% Validates `let`/`let*` binding names and type annotations against forbidden internal ops while pushing
%% binding RHS expressions onto the frontend scan stack.
xa_chk_let_bnds_raw(Bnds, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Acc;
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> al_cons(Bnds, Acc);
            false -> B = al_car(Bnds),
            case (is_list(B) andalso B =/= []) of
                true ->
                    V = al_car(B),
                    _Ok = case is_atom(V) of
                        true -> case al_truthy(xa_chk_bad_bind_p(al_str(V), true)) of
                            true -> error(("Forbidden internal compiler op in user code: " ++ al_str(V)));
                            false -> true
                        end;
                        false -> case (is_list(V) andalso V =/= []) of
                            true -> Vn = al_car(V),
                            case is_atom(Vn) of
                                true ->
                                    _Vok = case al_truthy(xa_chk_bad_bind_p(al_str(Vn), true)) of
                                        true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Vn)));
                                        false -> true
                                    end,
                                    xa_chk_decl_loop(xa_chk_push_list(al_cdr(V), nil));
                                false -> xa_chk_decl_loop([V])
                            end;
                            false -> true
                        end
                    end,
                    xa_chk_let_bnds_raw(al_cdr(Bnds), xa_chk_push_list(al_cdr(B), Acc));
                false ->
                    _Ok_1 = case (is_atom(B) andalso al_truthy(xa_chk_bad_bind_p(al_str(B), true))) of
                        true -> error(("Forbidden internal compiler op in user code: " ++ al_str(B)));
                        false -> true
                    end,
                    xa_chk_let_bnds_raw(al_cdr(Bnds), Acc)
            end
        end
    end.

%% Flattens `cond` clause test and body expressions onto the frontend scan stack so `xa-fe-scan-expr` validates every subform.
xa_chk_cond_cls_raw(Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(Cls, Acc);
            false -> Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_chk_cond_cls_raw(al_cdr(Cls), xa_chk_push_list(Cl, Acc));
                false -> xa_chk_cond_cls_raw(al_cdr(Cls), al_cons(Cl, Acc))
            end
        end
    end.

%% Pushes `case` clause body expressions (skipping literal key datums) onto the frontend scan stack for `xa-fe-scan-expr`.
xa_chk_case_cls_raw(Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(Cls, Acc);
            false -> Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_chk_case_cls_raw(al_cdr(Cls), xa_chk_push_list(al_cdr(Cl), Acc));
                false -> xa_chk_case_cls_raw(al_cdr(Cls), al_cons(Cl, Acc))
            end
        end
    end.

%% Explicit-stack expression validator and feature-flag scanner for non-top-level forms; checks special-form
%% shapes/forbidden symbols and tracks literal-normalization (bit 1) and macro-expansion (bit 4) flags.
xa_fe_scan_expr(Stk, Flags) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Flags;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(Expr) of
                true -> Sn = al_str(Expr),
                case al_truthy(xa_chk_bad_val_sym_p(Sn)) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ Sn));
                    false -> xa_fe_scan_expr(Rem, Flags)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_fe_scan_expr(
                        Rem,
                        xa_fe_flag_set(
                            Flags,
                            1,
                            ((is_tuple(Expr) andalso element(1, Expr) =:= al_vec) orelse is_float(Expr))
                        )
                    );
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case is_atom(Hd) of
                        true ->
                            case Hd of
                                'if' -> N = xa_chk_plen(Args, 0),
                                case ((N < 2) orelse (N > 3)) of
                                    true ->
                                        case (N < 0) of
                                            true -> error("Malformed if: improper argument list");
                                            false -> error("Malformed if")
                                        end;
                                    false -> xa_fe_scan_expr(xa_chk_push_list(Args, Rem), Flags)
                                end;
                                'let' -> N_1 = xa_chk_plen(Args, 0),
                                case (N_1 < 0) of
                                    true -> error("Malformed let: improper argument list");
                                    false -> case (N_1 < 2) of
                                        true -> error("Malformed let");
                                        false -> Bnds = al_car(Args),
                                        _Sh = xa_chk_shape_let_bnds(Bnds, "let"),
                                        _Dp = xa_chk_dup_let_bnds(Bnds, nil, "let"),
                                        F1 = xa_fe_flag_set(Flags, 4, xa_mac_bnds_typed_p(Bnds)),
                                        F2 = xa_fe_flag_set(F1, 1, case ((F1 band 1) =:= 0) of true -> xa_nvl_has_vec(Bnds); false -> nil end),
                                        xa_fe_scan_expr(xa_chk_push_list(al_cdr(Args), xa_chk_let_bnds_raw(Bnds, Rem)), F2)
                                    end
                                end;
                                'let*' -> N_2 = xa_chk_plen(Args, 0),
                                case (N_2 < 0) of
                                    true -> error("Malformed let*: improper argument list");
                                    false -> case (N_2 < 2) of
                                        true -> error("Malformed let*");
                                        false -> Bnds_1 = al_car(Args),
                                        _Sh_1 = xa_chk_shape_let_bnds(Bnds_1, "let*"),
                                        F1_1 = xa_fe_flag_set(Flags, 4, xa_mac_bnds_typed_p(Bnds_1)),
                                        F2_1 = xa_fe_flag_set(
                                            F1_1,
                                            1,
                                            case ((F1_1 band 1) =:= 0) of true -> xa_nvl_has_vec(Bnds_1); false -> nil end
                                        ),
                                        xa_fe_scan_expr(xa_chk_push_list(al_cdr(Args), xa_chk_let_bnds_raw(Bnds_1, Rem)), F2_1)
                                    end
                                end;
                                'cond' -> case (xa_chk_plen(Args, 0) < 0) of
                                    true -> error("Malformed cond: improper argument list");
                                    false ->
                                        _Sh_2 = xa_chk_shape_cond_cls(Args),
                                        xa_fe_scan_expr(xa_chk_cond_cls_raw(Args, Rem), Flags)
                                end;
                                'case' -> N_3 = xa_chk_plen(Args, 0),
                                case (N_3 < 0) of
                                    true -> error("Malformed case: improper argument list");
                                    false -> case (N_3 < 1) of
                                        true -> error("case requires a key expression");
                                        false -> _Sh_3 = xa_chk_shape_case_cls(al_cdr(Args), nil),
                                        _Dp_1 = xa_chk_case_dups(al_cdr(Args), nil),
                                        F1_2 = xa_fe_case_keys_has_vec(al_cdr(Args), Flags),
                                        xa_fe_scan_expr(al_cons(al_car(Args), xa_chk_case_cls_raw(al_cdr(Args), Rem)), F1_2)
                                    end
                                end;
                                quote -> N_4 = xa_chk_plen(Args, 0),
                                case (N_4 < 0) of
                                    true -> error("Malformed quote: improper argument list");
                                    false -> case (not (N_4 =:= 1)) of
                                        true -> error("quote expects 1 arg");
                                        false -> F1_3 = xa_fe_flag_set(
                                            Flags,
                                            1,
                                            case ((Flags band 1) =:= 0) of true -> xa_nvl_has_vec(Args); false -> nil end
                                        ),
                                        xa_fe_scan_expr(Rem, F1_3)
                                    end
                                end;
                                AlCase_1 when AlCase_1 =:= 'and'; AlCase_1 =:= 'or'; AlCase_1 =:= progn; AlCase_1 =:= values; AlCase_1 =:= 'catch-return' -> case (xa_chk_plen(Args, 0) < 0) of
                                    true -> error(("Malformed " ++ (al_str(Hd) ++ ": improper argument list")));
                                    false -> xa_fe_scan_expr(xa_chk_push_list(Args, Rem), Flags)
                                end;
                                '->>' -> N_5 = xa_chk_plen(Args, 0),
                                case (N_5 < 0) of
                                    true -> error("Malformed ->>: improper argument list");
                                    false -> case (N_5 < 1) of
                                        true -> error("Syntax error: ->> requires at least 1 argument");
                                        false -> _Sh_4 = xa_chk_shape_thread_steps(al_cdr(Args)),
                                        xa_fe_scan_expr(xa_chk_push_list(Args, Rem), xa_fe_flag_set(Flags, 4, true))
                                    end
                                end;
                                AlCase_2 when AlCase_2 =:= quasiquote; AlCase_2 =:= defmacro; AlCase_2 =:= defvar; AlCase_2 =:= setq; AlCase_2 =:= while; AlCase_2 =:= module; AlCase_2 =:= import; AlCase_2 =:= defstruct; AlCase_2 =:= struct; AlCase_2 =:= data; AlCase_2 =:= type; AlCase_2 =:= export; AlCase_2 =:= defun; AlCase_2 =:= 'defun-local'; AlCase_2 =:= def; AlCase_2 =:= 'def-'; AlCase_2 =:= 'par-let'; AlCase_2 =:= match; AlCase_2 =:= 'recv-match'; AlCase_2 =:= lambda; AlCase_2 =:= 'mv-let'; AlCase_2 =:= bind; AlCase_2 =:= future; AlCase_2 =:= unquote; AlCase_2 =:= 'unquote-splicing'; AlCase_2 =:= map; AlCase_2 =:= 'with-arena'; AlCase_2 =:= 'return-val' -> xa_fe_scan_expr(Rem, xa_fe_scan_form(Hd, al_str(Hd), Args, nil, nil, Flags));
                                _ -> Raw = al_str(Hd),
                                N_6 = al_len(Raw),
                                case (N_6 =:= 0) of
                                    true -> xa_fe_scan_expr(xa_chk_push_proper_list(Args, Rem), Flags);
                                    false -> case (al_at(Raw, 0) =:= 95) of
                                        true -> xa_fe_scan_expr(Rem, xa_fe_scan_form(Hd, string:lowercase(Raw), Args, nil, nil, Flags));
                                        false -> case ((N_6 < 2) orelse (N_6 > 16)) of
                                            true -> xa_fe_scan_expr(xa_chk_push_proper_list(Args, Rem), Flags);
                                            false -> case al_at(Raw, 0) of
                                                AlCase_3 when AlCase_3 =:= 65; AlCase_3 =:= 66; AlCase_3 =:= 67; AlCase_3 =:= 68; AlCase_3 =:= 69; AlCase_3 =:= 70; AlCase_3 =:= 73; AlCase_3 =:= 76; AlCase_3 =:= 77; AlCase_3 =:= 79; AlCase_3 =:= 80; AlCase_3 =:= 81; AlCase_3 =:= 82; AlCase_3 =:= 83; AlCase_3 =:= 85; AlCase_3 =:= 86; AlCase_3 =:= 87 -> xa_fe_scan_expr(Rem, xa_fe_scan_form(Hd, string:lowercase(Raw), Args, nil, nil, Flags));
                                                AlCase_4 when AlCase_4 =:= 97; AlCase_4 =:= 98; AlCase_4 =:= 99; AlCase_4 =:= 100; AlCase_4 =:= 101; AlCase_4 =:= 102; AlCase_4 =:= 105; AlCase_4 =:= 108; AlCase_4 =:= 109; AlCase_4 =:= 111; AlCase_4 =:= 112; AlCase_4 =:= 113; AlCase_4 =:= 114; AlCase_4 =:= 115; AlCase_4 =:= 117; AlCase_4 =:= 118; AlCase_4 =:= 119 -> case al_truthy(xa_str_has_upper_p(Raw, 1, N_6)) of
                                                    true -> xa_fe_scan_expr(Rem, xa_fe_scan_form(Hd, string:lowercase(Raw), Args, nil, nil, Flags));
                                                    false ->
                                                        xa_fe_scan_expr(
                                                            xa_chk_push_proper_list(Args, Rem),
                                                            xa_fe_flag_set(Flags, 4, xa_mpat_bform_name_p(Raw))
                                                        )
                                                end;
                                                _ -> xa_fe_scan_expr(xa_chk_push_proper_list(Args, Rem), Flags)
                                            end
                                        end
                                    end
                                end
                            end;
                        false -> xa_fe_scan_expr(xa_chk_push_proper_list(Expr, Rem), Flags)
                    end
                end
            end
    end.

%% Fused frontend validator/scanner for top-level `def`/`defun` forms checking internal ops, types, and pass-need flags.
xa_fe_scan_defun(Hn, Args, Rem, Flags) ->
    Isgen = ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_car(Args))),
    Fn = case (is_list(Args) andalso Args =/= []) of
        true -> xa_def_hdr_name(al_car(Args));
        false -> nil
    end,
    F0 = xa_fe_flag_set(
        Flags,
        4,
        case Isgen of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                ((Hn =:= "def") orelse (Hn =:= "def-"))
        end
    ),
    case ((not (Fn =:= nil orelse Fn =:= [])) andalso
        al_pairp(al_cdr(Args)) andalso
        al_truthy(xa_chk_param_list_p(al_nth(1, Args)))) of
        true ->
            _Fnok = case al_truthy(xa_chk_bad_bind_p(al_str(Fn), nil)) of
                true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Fn)));
                false -> true
            end,
            _Hdok = case al_truthy(Isgen) of
                true -> xa_chk_decl_loop([al_car(Args)]);
                false -> true
            end,
            _Pok = xa_chk_typed_params(al_nth(1, Args)),
            Rest = al_cdr(al_cdr(Args)),
            _Rok = case al_truthy(xa_defun_has_ret_p(Rest)) of
                true -> xa_chk_decl_loop([al_nth(1, Rest)]);
                false -> true
            end,
            Sig = xa_split_defun_sig(Rest),
            _Cok = case al_null(al_nth(3, Sig)) of
                true -> true;
                false -> xa_chk_decl_loop([al_nth(3, Sig)])
            end,
            F1 = xa_fe_flag_set(
                F0,
                4,
                case al_nth(2, Sig) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case xa_mac_ret_needs_p(al_car(Sig), al_nth(1, Sig)) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xa_ref_needs_top_p([al_cons(defun, Args)])
                        end
                end
            ),
            F2 = xa_fe_flag_set(
                F1,
                1,
                case ((F1 band 1) =:= 0) of
                    true ->
                        xa_nvl_has_vec([al_nth(1, Args), al_nth(1, Sig)]);
                    false -> nil
                end
            ),
            Fntps = case al_truthy(Isgen) of
                true -> xa_str_list_to_avl(al_nth(2, xa_parse_fn_hdr(al_car(Args), "Function error")), nil);
                false -> nil
            end,
            Sp = case (al_truthy(al_car(Sig)) andalso al_pairp(al_nth(1, Sig))) of
                true -> xa_split_ret_refinement_tp(al_nth(1, Sig), nil, nil, Fntps);
                false -> [nil]
            end,
            S1 = xa_chk_push_list(al_nth(4, Sig), nil),
            S2 = case al_null(al_cdr(Sp)) of
                true -> S1;
                false -> al_cons(al_cdr(Sp), S1)
            end,
            xa_fe_scan_loop(Rem, xa_fe_scan_expr(S2, F2));
        false ->
            F1_1 = case ((not (Fn =:= nil orelse Fn =:= [])) andalso
                al_pairp(al_cdr(Args)) andalso
                al_pairp(al_cdr(al_cdr(Args)))) of
                true ->
                    Sig_1 = xa_split_defun_sig(al_cdr(al_cdr(Args))),
                    xa_fe_flag_set(
                        F0,
                        4,
                        case al_nth(2, Sig_1) of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                case xa_mac_params_need_p(al_nth(1, Args)) of
                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                    _ ->
                                        xa_mac_ret_needs_p(al_car(Sig_1), al_nth(1, Sig_1))
                                end
                        end
                    );
                false -> F0
            end,
            xa_fe_scan_loop(Rem, xa_fe_scan_expr(xa_chk_push_list(Args, nil), F1_1))
    end.

%% Fused single-pass dispatcher combining internal-op checks, `--pure` bans, module nesting checks, and pass-need flags.
xa_fe_scan_form_b(Hd, Hn, Args, Istop, Rem, Flags) ->
    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
        true -> F1 = xa_fe_flag_set(
            Flags,
            1,
            case ((Flags band 1) =:= 0) of true -> xa_nvl_has_vec(Args); false -> nil end
        ),
        xa_fe_scan_loop(Rem, F1);
        false -> case (Hn =:= "quasiquote") of
            true -> F1_1 = xa_fe_flag_set(Flags, 4, true),
            F2 = xa_fe_flag_set(
                F1_1,
                1,
                case ((F1_1 band 1) =:= 0) of true -> xa_nvl_has_vec(Args); false -> nil end
            ),
            case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                true -> xa_fe_scan_loop(xa_chk_push_qq_unq([al_cons(al_car(Args), 0)], Rem), F2);
                false -> xa_fe_scan_loop(Rem, F2)
            end;
            false -> case (al_truthy(Istop) andalso (Hn =:= "defmacro")) of
                true -> case ((is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    al_pairp(al_cdr(al_cdr(Args)))) of
                    true ->
                        _Mok = case (is_atom(al_car(Args)) andalso al_truthy(xa_chk_bad_bind_p(al_str(al_car(Args)), nil))) of
                            true -> error(("Forbidden internal compiler op in user code: " ++ al_str(al_car(Args))));
                            false -> true
                        end,
                        _Pok = xa_chk_defmacro_params_bad(al_nth(1, Args)),
                        F1_2 = xa_fe_flag_set(
                            Flags,
                            1,
                            case ((Flags band 1) =:= 0) of
                                true ->
                                    xa_nvl_has_vec([al_car(Args), al_nth(1, Args)]);
                                false -> nil
                            end
                        ),
                        xa_fe_scan_loop(xa_chk_push_exprs(al_cdr(al_cdr(Args)), nil, Rem), F1_2);
                    false -> xa_fe_scan_loop(Rem, Flags)
                end;
                false -> case al_truthy(xa_chk_bad_op_head_opts(Hn, (not ((Flags band 16) =:= 0)))) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ al_str(Hd)));
                    false -> case (Hn =:= "defvar") of
                        true -> _Ok = case ((is_list(Args) andalso Args =/= []) andalso
                            is_atom(al_car(Args)) andalso
                            al_truthy(xa_chk_bad_bind_p(al_str(al_car(Args)), nil))) of
                            true -> error(("Forbidden internal compiler op in user code: " ++ al_str(al_car(Args))));
                            false -> true
                        end,
                        error("Pure error: Alien is strictly pure; defvar is not supported");
                        false -> case (Hn =:= "setq") of
                            true -> _Ok_1 = case ((is_list(Args) andalso Args =/= []) andalso
                                is_atom(al_car(Args)) andalso
                                al_truthy(xa_chk_bad_bind_p(al_str(al_car(Args)), true))) of
                                true -> error(("Forbidden internal compiler op in user code: " ++ al_str(al_car(Args))));
                                false -> true
                            end,
                            error("Pure error: Alien is strictly pure; setq is not supported");
                            false -> case (Hn =:= "while") of
                                true -> error("Pure error: Alien is strictly pure; while is not supported");
                                false -> case (Hn =:= "module") of
                                    true -> case (Istop =:= nil orelse Istop =:= []) of
                                        true -> error("Module error: module must be at top level");
                                        false ->
                                            F1_3 = xa_fe_flag_set(Flags, 2, true),
                                            case (is_list(Args) andalso Args =/= []) of
                                                true -> xa_fe_scan_loop(al_cons([al_car(Args)], xa_chk_push_exprs(al_cdr(Args), true, Rem)), F1_3);
                                                false -> xa_fe_scan_loop(Rem, F1_3)
                                            end
                                    end;
                                    false -> case (Hn =:= "import") of
                                        true -> case (Istop =:= nil orelse Istop =:= []) of
                                            true -> error("Module error: (import ...) is only allowed at top level or inside (module ...)");
                                            false ->
                                                _Ok_2 = xa_chk_decl_loop(xa_chk_push_list(Args, nil)),
                                                F1_4 = xa_fe_flag_set(Flags, 2, true),
                                                F2_1 = xa_fe_flag_set(
                                                    F1_4,
                                                    1,
                                                    case ((F1_4 band 1) =:= 0) of true -> xa_nvl_has_vec(Args); false -> nil end
                                                ),
                                                xa_fe_scan_loop(Rem, F2_1)
                                        end;
                                        false -> case (al_truthy(Istop) andalso
                                            ((Hn =:= "defstruct") orelse (Hn =:= "struct") orelse (Hn =:= "data") orelse (Hn =:= "type"))) of
                                            true -> _Dok = xa_chk_decl_loop(xa_chk_push_list(xa_nt_decl_args(Hn, Args), nil)),
                                            F1_5 = xa_fe_flag_set(Flags, 4, true),
                                            F2_2 = xa_fe_flag_set(
                                                F1_5,
                                                1,
                                                case ((F1_5 band 1) =:= 0) of true -> xa_nvl_has_vec(Args); false -> nil end
                                            ),
                                            xa_fe_scan_loop(Rem, F2_2);
                                            false -> case (al_truthy(Istop) andalso (Hn =:= "trait")) of
                                                true -> F1_6 = xa_fe_flag_set(Flags, 4, true),
                                                F2_3 = xa_fe_flag_set(
                                                    F1_6,
                                                    1,
                                                    case ((F1_6 band 1) =:= 0) of true -> xa_nvl_has_vec(Args); false -> nil end
                                                ),
                                                xa_fe_scan_loop(xa_chk_trait_args(Args, Rem), F2_3);
                                                false -> case (al_truthy(Istop) andalso (Hn =:= "impl")) of
                                                    true -> case (is_list(Args) andalso Args =/= []) of
                                                        true ->
                                                            _Dok_1 = xa_chk_decl_loop([al_car(Args)]),
                                                            F1_7 = xa_fe_flag_set(Flags, 4, true),
                                                            F2_4 = xa_fe_flag_set(
                                                                F1_7,
                                                                1,
                                                                case ((F1_7 band 1) =:= 0) of true -> xa_nvl_has_vec(Args); false -> nil end
                                                            ),
                                                            xa_fe_scan_loop(xa_chk_push_exprs(al_cdr(Args), true, Rem), F2_4);
                                                        false -> error("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
                                                    end;
                                                    false -> case (al_truthy(Istop) andalso (Hn =:= "export")) of
                                                        true -> F1_8 = xa_fe_flag_set(
                                                            Flags,
                                                            1,
                                                            case ((Flags band 1) =:= 0) of true -> xa_nvl_has_vec(Args); false -> nil end
                                                        ),
                                                        xa_fe_scan_loop(xa_chk_syms_or_exprs(Args, nil, Rem), F1_8);
                                                        false -> case (al_truthy(Istop) andalso ((Hn =:= "extern-c") orelse (Hn =:= "export-c"))) of
                                                            true -> _Dok_2 = xa_chk_decl_loop(xa_chk_push_list(Args, nil)),
                                                            xa_fe_scan_loop(Rem, Flags);
                                                            false -> case (al_truthy(Istop) andalso
                                                                ((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-"))) of
                                                                true -> xa_fe_scan_defun(Hn, Args, Rem, Flags);
                                                                false -> case ((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) of
                                                                    true -> case (is_list(Args) andalso Args =/= []) of
                                                                        true ->
                                                                            F1_9 = xa_fe_flag_set(
                                                                                Flags,
                                                                                4,
                                                                                case (Hn =:= "par-let") of
                                                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                    _ ->
                                                                                        xa_mac_bnds_typed_p(al_car(Args))
                                                                                end
                                                                            ),
                                                                            F2_5 = xa_fe_flag_set(
                                                                                F1_9,
                                                                                1,
                                                                                case ((F1_9 band 1) =:= 0) of true -> xa_nvl_has_vec(al_car(Args)); false -> nil end
                                                                            ),
                                                                            xa_fe_scan_loop(xa_chk_push_exprs(al_cdr(Args), nil, xa_chk_let_bnds(al_car(Args), Rem)), F2_5);
                                                                        false -> xa_fe_scan_loop(xa_chk_push_exprs(Args, nil, Rem), xa_fe_flag_set(Flags, 4, (Hn =:= "par-let")))
                                                                    end;
                                                                    false -> case (Hn =:= "cond") of
                                                                        true -> xa_fe_scan_loop(xa_chk_cond_cls(Args, Rem), Flags);
                                                                        false -> case (Hn =:= "case") of
                                                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                                                true ->
                                                                                    F1_10 = xa_fe_case_keys_has_vec(al_cdr(Args), Flags),
                                                                                    xa_fe_scan_loop(al_cons([al_car(Args)], xa_chk_case_cls(al_cdr(Args), Rem)), F1_10);
                                                                                false -> xa_fe_scan_loop(xa_chk_push_exprs(Args, nil, Rem), Flags)
                                                                            end;
                                                                            false -> case (Hn =:= "match") of
                                                                                true -> F1_11 = xa_fe_flag_set(Flags, 4, true),
                                                                                case (is_list(Args) andalso Args =/= []) of
                                                                                    true ->
                                                                                        F2_6 = xa_fe_match_pats_has_vec(al_cdr(Args), F1_11),
                                                                                        xa_fe_scan_loop(al_cons([al_car(Args)], xa_chk_match_cls(al_cdr(Args), Rem)), F2_6);
                                                                                    false -> xa_fe_scan_loop(xa_chk_push_exprs(Args, nil, Rem), F1_11)
                                                                                end;
                                                                                false -> case (Hn =:= "recv-match") of
                                                                                    true -> _Th1 = true,
                                                                                    _Th2 = xa_fe_flag_set(Flags, 4, _Th1),
                                                                                    _Th3 = xa_fe_match_pats_has_vec(Args, _Th2),
                                                                                    xa_fe_scan_loop(xa_chk_recv_cls(Args, Rem), _Th3);
                                                                                    false -> case (Hn =:= "lambda") of
                                                                                        true -> case (is_list(Args) andalso Args =/= []) of
                                                                                            true ->
                                                                                                _Idok = xa_pure_id_chk(xa_ref_lam_strip_preds(al_car(Args))),
                                                                                                _Pok_1 = xa_chk_typed_params(al_car(Args)),
                                                                                                Lh = xa_parse_lambda_hdr(Args),
                                                                                                _Rok = case al_truthy(al_nth(2, Lh)) of
                                                                                                    true -> xa_chk_decl_loop([al_nth(3, Lh)]);
                                                                                                    false -> true
                                                                                                end,
                                                                                                F0 = xa_fe_flag_set(Flags, 4, xa_ref_lam_binders_need_p(al_car(Args))),
                                                                                                F1_12 = xa_fe_flag_set(
                                                                                                    F0,
                                                                                                    1,
                                                                                                    case ((F0 band 1) =:= 0) of
                                                                                                        true ->
                                                                                                            xa_nvl_has_vec([al_nth(0, Lh), al_nth(3, Lh)]);
                                                                                                        false -> nil
                                                                                                    end
                                                                                                ),
                                                                                                xa_fe_scan_loop(xa_chk_push_exprs(al_nth(4, Lh), nil, Rem), F1_12);
                                                                                            false -> xa_fe_scan_loop(xa_chk_push_exprs(Args, nil, Rem), Flags)
                                                                                        end;
                                                                                        false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                                                                            true -> F1_13 = xa_fe_flag_set(Flags, 4, (Hn =:= "bind")),
                                                                                            case (is_list(Args) andalso Args =/= []) of
                                                                                                true ->
                                                                                                    _Idok_1 = xa_pure_id_chk(al_car(Args)),
                                                                                                    _Pok_2 = xa_chk_typed_params(al_car(Args)),
                                                                                                    F2_7 = xa_fe_flag_set(
                                                                                                        F1_13,
                                                                                                        1,
                                                                                                        case ((F1_13 band 1) =:= 0) of true -> xa_nvl_has_vec([al_car(Args)]); false -> nil end
                                                                                                    ),
                                                                                                    xa_fe_scan_loop(xa_chk_push_exprs(al_cdr(Args), nil, Rem), F2_7);
                                                                                                false -> xa_fe_scan_loop(xa_chk_push_exprs(Args, nil, Rem), F1_13)
                                                                                            end;
                                                                                            false -> case ((Hn =:= "future") orelse
                                                                                                (Hn =:= "->>") orelse
                                                                                                (Hn =:= "unquote") orelse
                                                                                                (Hn =:= "unquote-splicing") orelse
                                                                                                ((Hn =:= "map") andalso al_truthy(xa_mac_even_len_p(Args)))) of
                                                                                                true -> xa_fe_scan_loop(xa_chk_push_proper_exprs(Args, nil, Rem), xa_fe_flag_set(Flags, 4, true));
                                                                                                false -> case (Hn =:= "with-arena") of
                                                                                                    true -> xa_fe_scan_loop(xa_chk_push_proper_exprs(Args, nil, Rem), xa_fe_flag_set(Flags, 8, true));
                                                                                                    false -> xa_fe_scan_loop(xa_chk_push_proper_exprs(Args, nil, Rem), Flags)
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

%% Runs shape, duplicate-binder, and fused frontend checks on one compound form.
xa_fe_scan_form(Hd, Hn, Args, Istop, Rem, Flags) ->
    _Shape = xa_chk_shape_form(Hn, Args),
    case (Hn =:= "quote") of
        true -> F1 = xa_fe_flag_set(
            Flags,
            1,
            case ((Flags band 1) =:= 0) of true -> xa_nvl_has_vec(Args); false -> nil end
        ),
        xa_fe_scan_loop(Rem, F1);
        false -> case (Hn =:= "__xa_vec_lit") of
            true -> case (xa_chk_plen(Args, 0) < 0) of
                true -> error("Malformed vector literal: improper argument list");
                false ->
                    F1_1 = xa_fe_flag_set(
                        Flags,
                        1,
                        case ((Flags band 1) =:= 0) of true -> xa_nvl_has_vec(Args); false -> nil end
                    ),
                    xa_fe_scan_loop(Rem, F1_1)
            end;
            false -> _Dup = xa_chk_dup_form(Hn, Args),
            xa_fe_scan_form_b(Hd, Hn, Args, Istop, Rem, Flags)
        end
    end.

%% Selectively normalizes vector/f64 literals per top-level form via `xa-nvl-loop`, skipping forms that
%% contain none and falling back on improper lists.
xa_nvl_forms_loop(Xs, Orig, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> F = al_car(Xs),
            Nf = case al_truthy(xa_nvl_has_vec([F])) of
                true -> xa_nvl_loop([al_cons(1, F)], nil);
                false -> F
            end,
            xa_nvl_forms_loop(al_cdr(Xs), Orig, al_cons(Nf, Acc));
            false -> xa_nvl_loop([al_cons(1, Orig)], nil)
        end
    end.

%% Entry point for vector/f64 literal normalization, dispatching single symbol-headed forms directly to
%% `xa-nvl-loop` and form lists through `xa-nvl-forms-loop`.
xa_nvl_forms(Forms0) ->
    case ((is_list(Forms0) andalso Forms0 =/= []) andalso is_atom(al_car(Forms0))) of
        true -> xa_nvl_loop([al_cons(1, Forms0)], nil);
        false -> xa_nvl_forms_loop(Forms0, Forms0, nil)
    end.

%% Explicit-stack single-pass frontend scan validating user forms and computing `(vec|mod|mac|uniq)` feature flags.
xa_fe_scan_loop(Stk, Flags) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Flags;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Top),
            Istop = al_cdr(Top),
            case is_atom(Expr) of
                true -> Sn = al_str(Expr),
                case al_truthy(xa_chk_bad_val_sym_p(Sn)) of
                    true -> error(("Forbidden internal compiler op in user code: " ++ Sn));
                    false -> xa_fe_scan_loop(Rem, Flags)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> F1 = xa_fe_flag_set(
                        Flags,
                        1,
                        ((is_tuple(Expr) andalso element(1, Expr) =:= al_vec) orelse is_float(Expr))
                    ),
                    xa_fe_scan_loop(Rem, F1);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case is_atom(Hd) of
                        true ->
                            case Hd of
                                'if' -> N = xa_chk_plen(Args, 0),
                                case ((N < 2) orelse (N > 3)) of
                                    true ->
                                        case (N < 0) of
                                            true -> error("Malformed if: improper argument list");
                                            false -> error("Malformed if")
                                        end;
                                    false -> xa_fe_scan_loop(xa_chk_push_exprs(Args, nil, Rem), Flags)
                                end;
                                AlCase_1 when AlCase_1 =:= 'and'; AlCase_1 =:= 'or'; AlCase_1 =:= progn; AlCase_1 =:= values; AlCase_1 =:= 'catch-return' -> case (xa_chk_plen(Args, 0) < 0) of
                                    true -> error(("Malformed " ++ (al_str(Hd) ++ ": improper argument list")));
                                    false -> xa_fe_scan_loop(xa_chk_push_exprs(Args, nil, Rem), Flags)
                                end;
                                AlCase_2 when AlCase_2 =:= quote; AlCase_2 =:= quasiquote; AlCase_2 =:= defmacro; AlCase_2 =:= defvar; AlCase_2 =:= setq; AlCase_2 =:= while; AlCase_2 =:= module; AlCase_2 =:= import; AlCase_2 =:= defstruct; AlCase_2 =:= struct; AlCase_2 =:= data; AlCase_2 =:= type; AlCase_2 =:= export; AlCase_2 =:= defun; AlCase_2 =:= 'defun-local'; AlCase_2 =:= def; AlCase_2 =:= 'def-'; AlCase_2 =:= trait; AlCase_2 =:= impl; AlCase_2 =:= 'let'; AlCase_2 =:= 'par-let'; AlCase_2 =:= 'let*'; AlCase_2 =:= 'cond'; AlCase_2 =:= 'case'; AlCase_2 =:= match; AlCase_2 =:= 'recv-match'; AlCase_2 =:= lambda; AlCase_2 =:= 'mv-let'; AlCase_2 =:= bind; AlCase_2 =:= future; AlCase_2 =:= '->>'; AlCase_2 =:= unquote; AlCase_2 =:= 'unquote-splicing'; AlCase_2 =:= map; AlCase_2 =:= 'with-arena'; AlCase_2 =:= 'return-val' -> xa_fe_scan_form(Hd, al_str(Hd), Args, Istop, Rem, Flags);
                                _ -> Raw = al_str(Hd),
                                N_1 = al_len(Raw),
                                case ((N_1 > 0) andalso
                                    (not (al_at(Raw, 0) =:= 95)) andalso
                                    al_null(xa_str_has_upper_p(Raw, 0, N_1))) of
                                    true ->
                                        xa_fe_scan_loop(
                                            xa_chk_push_proper_exprs(Args, nil, Rem),
                                            xa_fe_flag_set(Flags, 4, xa_mpat_bform_name_p(Raw))
                                        );
                                    false -> xa_fe_scan_form(Hd, string:lowercase(Raw), Args, Istop, Rem, Flags)
                                end
                            end;
                        false -> xa_fe_scan_loop(xa_chk_push_proper_exprs(Expr, nil, Rem), Flags)
                    end
                end
            end
    end.

%% Entry point executing the fused frontend validation and feature-flag scan (flag bit 16 allows host stash ops).
xa_fe_scan_forms_opts(Forms, AllowStash) ->
    xa_fe_scan_loop(
        xa_chk_push_exprs(Forms, true, nil),
        case al_truthy(AllowStash) of
            true -> 16;
            false -> 0
        end
    ).

%% Scans reversed top-level forms one by one in the exact order `xa-chk-push-exprs` pops them, recording which
%% individual forms set flag bit 1 (vector/f64 literal) so `xa-nvl-loop` skips all remaining forms.
xa_fe_scan_rev_forms(Rforms, BaseFlags, AllFlags, Tagged) ->
    case (Rforms =:= nil orelse Rforms =:= []) of
        true -> al_cons(AllFlags, Tagged);
        false ->
            F = al_car(Rforms),
            Ff = xa_fe_scan_loop([al_cons(F, true)], BaseFlags),
            xa_fe_scan_rev_forms(
                al_cdr(Rforms),
                BaseFlags,
                (AllFlags bor Ff),
                al_cons(al_cons(F, (not ((Ff band 1) =:= 0))), Tagged)
            )
    end.

%% Rebuilds top-level forms from `(form . has-vec)` tags, normalizing only forms that flagged bit 1.
xa_nvl_apply_tagged(Tagged, Acc) ->
    case (Tagged =:= nil orelse Tagged =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Tagged),
            F = al_car(It),
            xa_nvl_apply_tagged(
                al_cdr(Tagged),
                al_cons(case al_truthy(al_cdr(It)) of
                    true -> xa_nvl_loop([al_cons(1, F)], nil);
                    false -> F
                end, Acc)
            )
    end.

%% Frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding stdlib
%% and allowing host stash ops in trusted evaluator builds. A program the scan finds nothing to expand in still
%% runs the expansion when `xa-tr-needs-p` sees trait syntax or a binder taking the reserved `__xat_` namespace, so
%% Pass A's reserved-name check covers a program of plain `defun` / `defun-local` / `extern-c` forms too, and when
%% `xa-ref-needs-p` sees refinement syntax: a `defun`-only unit, or one whose modules a user-macro expansion already
%% flattened into `defun`s, skipped `xa-ref-desugar` and failed "Type i64 expects 0 type arguments" on valid specs.
xa_prep_forms_opts(Forms0, Embed, AllowStash) ->
    ProperTop = case (is_list(Forms0) andalso Forms0 =/= []) of
        true ->
            case al_pairp(al_cdr(Forms0)) of
                true ->
                    case (not is_atom(al_car(Forms0))) of true -> xa_proper_list_p(Forms0); false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    Sr = case al_truthy(ProperTop) of
        true ->
            xa_fe_scan_rev_forms(
                lists:reverse(Forms0),
                case al_truthy(AllowStash) of
                    true -> 16;
                    false -> 0
                end,
                case al_truthy(AllowStash) of
                    true -> 16;
                    false -> 0
                end,
                nil
            );
        false -> nil
    end,
    Flags = case al_truthy(ProperTop) of
        true -> al_car(Sr);
        false -> xa_fe_scan_forms_opts(Forms0, AllowStash)
    end,
    Forms = case ((Flags band 1) =:= 0) of
        true -> Forms0;
        false -> case al_truthy(ProperTop) of
            true -> xa_nvl_apply_tagged(al_cdr(Sr), nil);
            false -> xa_nvl_forms(Forms0)
        end
    end,
    Hasmod = (not ((Flags band 2) =:= 0)),
    Modded = case al_truthy(Hasmod) of
        true -> xa_expand_modules(Forms);
        false -> Forms
    end,
    Expanded = case al_truthy(Hasmod) of
        true -> xa_expand_macros(Modded);
        false -> case (not ((Flags band 4) =:= 0)) of
            true -> xa_expand_macros_body(Modded, 0);
            false -> case al_truthy(xa_tr_needs_p(Modded)) of
                true -> xa_expand_macros_body(Modded, 0);
                false -> case al_truthy(xa_ref_needs_p(Modded)) of
                    true -> xa_expand_macros_body(Modded, 0);
                    false -> Modded
                end
            end
        end
    end,
    case al_truthy(Embed) of
        true -> xa_prep_embed_std(Expanded);
        false -> xa_prep_check_reserved_std(Expanded)
    end.

%% Standard frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding the stdlib.
xa_prep_forms_with(Forms0, Embed) ->
    xa_prep_forms_opts(Forms0, Embed, nil).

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

