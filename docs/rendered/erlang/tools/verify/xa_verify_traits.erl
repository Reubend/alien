% [Alien pure view (erlang) | 229 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_t9c_lc/1, xan_t9c_ty_key/1, xan_t9c_ty_mem_p/2, xan_t9c_scalar_type_p/1, xan_t9c_modeled_type_p/2, xan_t9c_type_expr_p/1, xan_t9c_type_exprs_p/1, xan_t9c_ty_head/1, xan_t9c_car_ty/1, xan_t9c_cdr_ty/1, xan_t9c_vec_elem_ty/1, xan_t9c_env_type_p/2, xan_t9c_mts_sfields/2, xan_t9c_mts_dfields/2, xan_t9c_mts_cands/2, xan_t9c_mts_seed/2, xan_t9c_mts_fields_ok_p/2, xan_t9c_mts_round/4, xan_t9c_mts_fix/3, xan_t9c_mts_add_nominal/2, xan_t9c_mts/2, xan_t9c_sop_fields/4, xan_t9c_sop_struct/3, xan_t9c_sop_var/3, xan_t9c_sop_vfields/3, xan_t9c_sop_data/3, xan_t9c_sops/2, xan_t9c_hex/1, xan_t9c_zenc_loop/4, xan_t9c_zenc/1, xan_t9c_last_uu/3, xan_t9c_meth_base/2, xan_t9c_impl_name/3, xan_t9c_inst_sfx/2, xan_t9c_inst_name/2, xan_t9c_impl_key/2, xan_t9c_meth_key/3, xan_t9c_gt_traits/1, xan_t9c_gt_mmap/1, xan_t9c_gt_implset/1, xan_t9c_gt_implmeth/1, xan_t9c_gt_gmap/1, xan_t9c_gt_rmap/1, xan_t9c_gt_imap/1, xan_t9c_gt_mts/1, xan_t9c_gt_smap/1, xan_t9c_hdr_name/1, xan_t9c_any_constraint_p/1, xan_t9c_constrained_hdr_p/1, xan_t9c_present_p/1, xan_t9c_push_vec/3, xan_t9c_scan_reserved/1, xan_t9c_has_letter_p/2, xan_t9c_syntax_name_p/1, xan_t9c_reserved_name_p/1, xan_t9c_refined_ty_p/1, xan_t9c_ty_base/1, xan_t9c_mtype_ok_p/3, xan_t9c_parse_mparams/6, xan_t9c_parse_contracts/3, xan_t9c_trec_supers/1, xan_t9c_mrec_default/1, xan_t9c_parse_method/4, xan_t9c_parse_default_method/4, xan_t9c_parse_method_sig/5, xan_t9c_parse_trait_item/4, xan_t9c_parse_methods/6, xan_t9c_reg_methods/3, xan_t9c_parse_super/4, xan_t9c_parse_supers_loop/6, xan_t9c_parse_supers/4, xan_t9c_super_add/4, xan_t9c_super_list/4, xan_t9c_super_closure/2, xan_t9c_check_super_types/4, xan_t9c_check_super_impls/4, xan_t9c_add_trait/4, xan_t9c_find_method/2, xan_t9c_params_match_p/4, xan_t9c_split_impl_tail/3, xan_t9c_binds_result_p/1, xan_t9c_parse_impl_def/5, xan_t9c_parse_impl_defs/7, xan_t9c_check_complete/4, xan_t9c_fill_defaults/8, xan_t9c_add_impl_type/3, xan_t9c_add_impl/6, xan_t9c_ty_depth/1, xan_t9c_ty_depth_list/2, xan_t9c_pimpl_depth_cap/0, xan_t9c_pimpl_cap/0, xan_t9c_pimpl_form_p/1, xan_t9c_tvs_all_used_p/2, xan_t9c_parse_pimpl/2, xan_t9c_pimpl_key/1, xan_t9c_check_pimpl_overlap/2, xan_t9c_bm_complete_p/2, xan_t9c_bounds_ok_p/4, xan_t9c_subst_def/4, xan_t9c_subst_defs/5, xan_t9c_pimpl_try/8, xan_t9c_pimpl_tys/5, xan_t9c_pimpl_round/5, xan_t9c_pimpl_fix/6, xan_t9c_demand_add/2, xan_t9c_demand_add_list/2, xan_t9c_collect_demand/2, xan_t9c_container_ty_p/1, xan_t9c_rest_param_p/1, xan_t9c_parse_trait_bounds/5, xan_t9c_parse_bounds_closed/3, xan_t9c_parse_ghdr/7, xan_t9c_parse_generic/2, xan_t9c_ret_ref_p/3, xan_t9c_ret_base/3, xan_t9c_def_ret/2, xan_t9c_fieldspecs_ok_p/1, xan_t9c_var_field_names/3, xan_t9c_data_names/2, xan_t9c_decl_names/1, xan_t9c_module_names/2, xan_t9c_add_decl_names/2, xan_t9c_collect_loop/10, xan_t9c_collect_pimpls/3, xan_t9c_emit_geninsts/3, xan_t9c_hdr_tvs/2, xan_t9c_add_sig/3, xan_t9c_check_name_clashes/3, xan_t9c_tuple_cons/3, xan_t9c_tuple_join/3, xan_t9c_filter_types/3, xan_t9c_intersect_types_loop/3, xan_t9c_intersect_types/2, xan_t9c_tuples/2, xan_t9c_check_constraints/3, xan_t9c_bind_tymap/3, xan_t9c_subst_ty/2, xan_t9c_subst_ty_list/3, xan_t9c_subst_params/4, xan_t9c_subst_binds/4, xan_t9c_subst_body/3, xan_t9c_subst_body_list/4, xan_t9c_subst_tail/4, xan_t9c_gret/2, xan_t9c_bool_op_p/1, xan_t9c_int_op_p/1, xan_t9c_str_op_p/1, xan_t9c_member_lc_p/2, xan_t9c_ring_op_p/1, xan_t9c_all_i64_p/3, xan_t9c_typeof/3, xan_t9c_ftypeof/3, xan_t9c_list_elements/4, xan_t9c_ftypeof_call/3, xan_t9c_sig_ret/4, xan_t9c_ty_tvs/3, xan_t9c_ty_tvs_list/3, xan_t9c_unify_ty/4, xan_t9c_unify_ty_list/4, xan_t9c_unify_params/6, xan_t9c_param_type/1, xan_t9c_solve_loop/7, xan_t9c_has_all_impls/3, xan_t9c_order_sol/6, xan_t9c_solve/4, xan_t9c_param_evidence_p/2, xan_t9c_param_env/3, xan_t9c_param_tvenv/3, xan_t9c_cmap/3, xan_t9c_drop_params/2, xan_t9c_drop_pat/2, xan_t9c_tag_pat/3, xan_t9c_check_shadow/3, xan_t9c_param_names/2, xan_t9c_pat_syms/2, xan_t9c_rw_atom/4, xan_t9c_rw_items/7, xan_t9c_tvs_union/2, xan_t9c_last_expr/1, xan_t9c_tvs_binds/5, xan_t9c_tvs_bind_all/3, xan_t9c_tvs_bind_vals/5, xan_t9c_tvs_items/4, xan_t9c_tvs_tree/4, xan_t9c_tvs_cond/4, xan_t9c_tvs_case/4, xan_t9c_tvs_match/5, xan_t9c_tvs_gen_ret/6, xan_t9c_tvs_of/3, xan_t9c_poly_scalar_builtin_p/1, xan_t9c_tvs_have_trait_p/3, xan_t9c_tvs_have_all_p/3, xan_t9c_tvs_bounds/3, xan_t9c_check_gen_args/7, xan_t9c_rw_binds/10, xan_t9c_rw_let/6, xan_t9c_rw_bind/6, xan_t9c_rw_lambda/6, xan_t9c_rw_clauses/8, xan_t9c_rw_case_clauses/7, xan_t9c_rw_case/6, xan_t9c_rw_match/6, xan_t9c_rw_trait_call/6, xan_t9c_check_recv_args/10, xan_t9c_rw_generic_call/6, xan_t9c_rw/6, xan_t9c_rw_params/7, xan_t9c_rw_def_body/9, xan_t9c_rw_tail/7, xan_t9c_emit_impl/6, xan_t9c_emit_inst/3, xan_t9c_emit_insts/4, xan_t9c_emit_def/2, xan_t9c_mask_mts/2, xan_t9c_mask_gt/2, xan_t9c_emit_loop/3, xan_t9c_rmap_defs/3, xan_t9c_rmap_impls/3, xan_t9c_rmap_insts/4, xan_t9c_build_imap/7, xan_t9c_tuple_count/4, xan_t9c_traits_first/1, xan_t9c_pick_traits/3, xan_t9c_desugar/2, xan_t9c_rmap_sops/3, xan_prepare_forms/1, xan_prepare_forms_1/1, xan_verify_forms/1, xan_verify_source/1]).

%% Canonical lowercase spelling of a trait, type, method, or binder symbol, used as the key of every T9C table.
xan_t9c_lc(X) ->
    string:lowercase(al_str(X)).

%% Canonical key of a type an impl may be written for. A named type keys by its lowercase spelling; a
%% container type keys by the lowercase rendering of its whole expression, so `(list i64)` names exactly one
%% impl and can never collide with a declared name (a declared name holds no parenthesis).
xan_t9c_ty_key(Ty) ->
    C = xan_canon_prim_type_expr(Ty),
    case is_atom(C) of
        true -> xan_t9c_lc(C);
        false -> string:lowercase(format_sexp(C))
    end.

%% Membership of a type in a list of types, compared by canonical key so container types compare structurally.
xan_t9c_ty_mem_p(Ty, Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> nil;
        false -> case (xan_t9c_ty_key(Ty) =:= xan_t9c_ty_key(al_car(Tys))) of
            true -> true;
            false -> xan_t9c_ty_mem_p(Ty, al_cdr(Tys))
        end
    end.

%% The scalars this verifier models exactly, the base case of every modelled type. Wave-T11 adds the exact
%% unbounded `int`; `num` and `f64` stay out, so an impl on either fails closed as unmodelled.
xan_t9c_scalar_type_p(S) ->
    ((S =:= "i64") orelse (S =:= "int") orelse (S =:= "bool") orelse (S =:= "str")).

%% Only types this verifier models exactly may carry a trait impl, so no obligation is discharged vacuously:
%% the modelled scalars plus the declared pure struct and data types collected in `mts`.
xan_t9c_modeled_type_p(Ty, Mts) ->
    case al_truthy(xan_name_sym_p(Ty)) of
        true ->
            begin
                S = xan_t9c_ty_key(Ty),
                case xan_t9c_scalar_type_p(S) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        maps:is_key(S, Mts)
                end
            end;
        false -> nil
    end.

%% A readable type expression: a plain symbol, or a proper list of such shapes and numeric lengths. Anything
%% else (a sigil, a qualified name, a value) is refused so no junk can reach the receiver resolver.
xan_t9c_type_expr_p(Ty) ->
    case al_truthy(xan_name_sym_p(Ty)) of
        true -> ((not al_truthy(xan_sym_bang_p(Ty))) andalso (not al_truthy(xan_has_slash_p(al_str(Ty)))));
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xan_proper_list_p(Ty))) of
            true -> xan_t9c_type_exprs_p(Ty);
            false -> nil
        end
    end.

%% Component check of `xan-t9c-type-expr-p`; a numeric component is the length of a `(vec T N)`.
xan_t9c_type_exprs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case is_number(al_car(Xs)) of
                true -> xan_t9c_type_exprs_p(al_cdr(Xs));
                false -> case (not al_truthy(xan_t9c_type_expr_p(al_car(Xs)))) of
                    true -> nil;
                    false -> xan_t9c_type_exprs_p(al_cdr(Xs))
                end
            end
        end
    end.

%% Canonical head of a container type expression, or the empty string for anything else.
xan_t9c_ty_head(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xan_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty)))) of
        true -> xan_t9c_lc(al_car(Ty));
        false -> ""
    end.

%% Type `car` reads: the element of a `(list T)` or `(pvec T)`, or the left component of a `(pair A B)`.
%% This mirrors the compiler's own `xa-tr-elem-ty`, so the verifier types the receiver it will lower.
xan_t9c_car_ty(Ty) ->
    H = xan_t9c_ty_head(Ty),
    N = xan_proper_list_len(Ty),
    case ((N =:= 2) andalso ((H =:= "list") orelse (H =:= "pvec"))) of
        true -> al_nth(1, Ty);
        false -> case ((N =:= 3) andalso (H =:= "pair")) of
            true -> al_nth(1, Ty);
            false -> nil
        end
    end.

%% Type `cdr` returns: a list spine keeps its own type, a `(pair A B)` yields its right component.
xan_t9c_cdr_ty(Ty) ->
    H = xan_t9c_ty_head(Ty),
    N = xan_proper_list_len(Ty),
    case ((N =:= 2) andalso (H =:= "list")) of
        true -> Ty;
        false -> case ((N =:= 3) andalso (H =:= "pair")) of
            true -> al_nth(2, Ty);
            false -> nil
        end
    end.

%% Element type `at`/`vec-ref` reads from a `(vec T)`, a length-indexed `(vec T N)`, or a `(pvec T)`.
xan_t9c_vec_elem_ty(Ty) ->
    H = xan_t9c_ty_head(Ty),
    N = xan_proper_list_len(Ty),
    case ((N =:= 2) andalso ((H =:= "vec") orelse (H =:= "pvec"))) of
        true -> al_nth(1, Ty);
        false -> case ((N =:= 3) andalso (H =:= "vec") andalso is_number(al_nth(2, Ty))) of
            true -> al_nth(1, Ty);
            false -> nil
        end
    end.

%% A type the receiver environment may carry: a modelled type, or a container of modelled types whose
%% elements `car`, `cdr`, `at` and `vec-ref` can be read back at a known type.
xan_t9c_env_type_p(Ty, Mts) ->
    case al_truthy(xan_t9c_modeled_type_p(Ty, Mts)) of
        true -> true;
        false -> case (not (is_list(Ty) andalso Ty =/= [])) of
            true -> nil;
            false -> H = xan_t9c_ty_head(Ty),
            N = xan_proper_list_len(Ty),
            case ((N =:= 2) andalso ((H =:= "list") orelse (H =:= "vec") orelse (H =:= "pvec"))) of
                true -> xan_t9c_env_type_p(al_nth(1, Ty), Mts);
                false -> case ((N =:= 3) andalso (H =:= "vec") andalso is_number(al_nth(2, Ty))) of
                    true -> xan_t9c_env_type_p(al_nth(1, Ty), Mts);
                    false -> case ((N =:= 3) andalso (H =:= "pair")) of
                        true -> case al_truthy(xan_t9c_env_type_p(al_nth(1, Ty), Mts)) of
                            true ->
                                xan_t9c_env_type_p(al_nth(2, Ty), Mts);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Field types one struct declaration declares, paired with a readability flag: a field spec that is not a
%% `(name type ...)` pair leaves the whole declaration unmodelled rather than modelled with a guessed field.
xan_t9c_mts_sfields(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not ((is_list(Fs) andalso Fs =/= []) andalso
            al_pairp(al_car(Fs)) andalso
            al_truthy(xan_proper_list_p(al_car(Fs))) andalso
            (xan_proper_list_len(al_car(Fs)) >= 2) andalso
            is_atom(al_car(al_car(Fs))) andalso
            (not al_null(al_car(al_car(Fs)))))) of
            true -> [nil];
            false -> xan_t9c_mts_sfields(al_cdr(Fs), al_cons(al_nth(1, al_car(Fs)), Acc))
        end
    end.

%% Field types of every variant of one data declaration, with the same readability flag.
xan_t9c_mts_dfields(Vars, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(true, Acc);
        false -> case al_truthy(xan_name_sym_p(al_car(Vars))) of
            true -> xan_t9c_mts_dfields(al_cdr(Vars), Acc);
            false -> case (al_pairp(al_car(Vars)) andalso
                al_truthy(xan_proper_list_p(al_car(Vars))) andalso
                is_atom(al_car(al_car(Vars))) andalso
                (not al_null(al_car(al_car(Vars))))) of
                true -> R = xan_t9c_mts_sfields(al_cdr(al_car(Vars)), nil),
                case al_null(al_car(R)) of
                    true -> [nil];
                    false -> xan_t9c_mts_dfields(al_cdr(Vars), xan_append_fast(Acc, al_cdr(R)))
                end;
                false -> [nil]
            end
        end
    end.

%% Candidate declared types with their field types. A parameterized header or an unreadable field shape is
%% left out of the candidate set, so such a type is never modelled and every impl on it fails closed.
xan_t9c_mts_cands(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xan_t9c_mts_cands(
                al_cdr(Forms),
                case (not ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xan_proper_list_p(F)) andalso
                    is_atom(al_car(F)) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xan_name_sym_p(al_car(al_cdr(F)))))) of
                    true -> Acc;
                    false ->
                        Hd = al_car(F),
                        Nm = al_car(al_cdr(F)),
                        case ((Hd =:= struct) orelse (Hd =:= defstruct)) of
                            true -> R = xan_t9c_mts_sfields(al_cdr(al_cdr(F)), nil),
                            case al_truthy(al_car(R)) of
                                true -> al_put(Acc, xan_t9c_lc(Nm), al_cdr(R));
                                false -> Acc
                            end;
                            false -> case (Hd =:= data) of
                                true -> R_1 = xan_t9c_mts_dfields(al_cdr(al_cdr(F)), nil),
                                case al_truthy(al_car(R_1)) of
                                    true -> al_put(Acc, xan_t9c_lc(Nm), al_cdr(R_1));
                                    false -> Acc
                                end;
                                false -> Acc
                            end
                        end
                end
            )
    end.

%% Seed the fixpoint with every candidate, which the removal rounds then narrow.
xan_t9c_mts_seed(Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false -> xan_t9c_mts_seed(al_cdr(Keys), al_put(Acc, al_car(Keys), true))
    end.

%% True when every field type of one candidate is a modelled scalar or a type still in the candidate set.
xan_t9c_mts_fields_ok_p(Tys, Cur) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (not (al_truthy(xan_name_sym_p(al_car(Tys))) andalso
            al_truthy(begin
                S = xan_t9c_lc(al_car(Tys)),
                case xan_t9c_scalar_type_p(S) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        maps:is_key(S, Cur)
                end
            end))) of
            true -> nil;
            false -> xan_t9c_mts_fields_ok_p(al_cdr(Tys), Cur)
        end
    end.

%% One removal round over the surviving set, dropping every type that declares an unmodelled field type.
xan_t9c_mts_round(Keys, Cands, Cur, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            xan_t9c_mts_round(
                al_cdr(Keys),
                Cands,
                Cur,
                case al_truthy(xan_t9c_mts_fields_ok_p(al_map_get_or(Cands, al_car(Keys), nil), Cur)) of
                    true -> al_put(Acc, al_car(Keys), true);
                    false -> Acc
                end
            )
    end.

%% Greatest fixpoint of the removal round: a declared type survives only when every field type is modelled,
%% so one unmodelled field (f64, pid, future, a container, an unknown name) removes its owner and every
%% type that reaches it, while mutually recursive declarations of modelled fields stay modelled.
xan_t9c_mts_fix(Cands, Cur, Fuel) ->
    Nxt = xan_t9c_mts_round(maps:keys(Cur), Cands, Cur, #{}),
    case ((al_len(Nxt) =:= al_len(Cur)) orelse (Fuel =< 0)) of
        true -> Nxt;
        false -> xan_t9c_mts_fix(Cands, Nxt, al_wrap((Fuel - 1)))
    end.

%% Adds the Wave-T21 newtypes over a modelled scalar (`xan-t21a-nominal-scalars`) as field-free candidates, so
%% `(impl (Trait UserId) ...)`, a struct field of such a type and the `dyn` ADT a `(pack-dyn Trait (make-port p))`
%% generates all resolve on the newtype's own nominal key.
xan_t9c_mts_add_nominal(Ks, Cands) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Cands;
        false -> xan_t9c_mts_add_nominal(al_cdr(Ks), al_put(Cands, al_car(Ks), nil))
    end.

%% Declared struct and data types (plus the nominal newtypes `nts`) this verifier models exactly, keyed by name.
xan_t9c_mts(Forms, Nts) ->
    Cands = xan_t9c_mts_add_nominal(maps:keys(Nts), xan_t9c_mts_cands(Forms, #{})),
    Ks = maps:keys(Cands),
    xan_t9c_mts_fix(Cands, xan_t9c_mts_seed(Ks, #{}), xan_proper_list_len(Ks)).

%% Result types of the accessors and functional updaters one struct declaration generates.
xan_t9c_sop_fields(Nstr, Nm, Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            Fnm = xan_t9c_lc(al_car(al_car(Fs))),
            Fty = al_nth(1, al_car(Fs)),
            xan_t9c_sop_fields(
                Nstr,
                Nm,
                al_cdr(Fs),
                al_put(case al_truthy(xan_t9c_type_expr_p(Fty)) of
                    true -> al_put(Acc, (Nstr ++ "-" ++ Fnm), Fty);
                    false -> Acc
                end, (Nstr ++ "-with-" ++ Fnm), Nm)
            )
    end.

%% Result types of every operation one struct declaration generates, so a trait call on a field read or on a
%% freshly constructed record resolves at the type the compiler gives it.
xan_t9c_sop_struct(Nm, Fs, Acc) ->
    Nstr = xan_t9c_lc(Nm),
    xan_t9c_sop_fields(
        Nstr,
        Nm,
        Fs,
        xan_t9c_put_sym_keys(xan_struct_make_syms(Nm), Nm, al_put(Acc, (Nstr ++ "-p"), bool))
    ).

%% Result types of the constructor, predicate and accessors of one data variant.
xan_t9c_sop_var(Dnm, V, Acc) ->
    case al_truthy(xan_name_sym_p(V)) of
        true -> al_put(al_put(Acc, xan_t9c_lc(V), Dnm), (xan_t9c_lc(V) ++ "-p"), bool);
        false ->
            Vstr = xan_t9c_lc(al_car(V)),
            xan_t9c_sop_vfields(Vstr, al_cdr(V), al_put(al_put(Acc, Vstr, Dnm), (Vstr ++ "-p"), bool))
    end.

%% Accessor result types of one data variant's fields.
xan_t9c_sop_vfields(Vstr, Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            Fnm = xan_t9c_lc(al_car(al_car(Fs))),
            Fty = al_nth(1, al_car(Fs)),
            xan_t9c_sop_vfields(
                Vstr,
                al_cdr(Fs),
                case al_truthy(xan_t9c_type_expr_p(Fty)) of
                    true -> al_put(Acc, (Vstr ++ "-" ++ Fnm), Fty);
                    false -> Acc
                end
            )
    end.

%% Result types of every operation one data declaration generates, variant by variant.
xan_t9c_sop_data(Nm, Vars, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Acc;
        false -> xan_t9c_sop_data(Nm, al_cdr(Vars), xan_t9c_sop_var(Nm, al_car(Vars), Acc))
    end.

%% Index the operations every readable struct and data declaration generates with their result types.
xan_t9c_sops(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xan_t9c_sops(
                al_cdr(Forms),
                case (not ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xan_proper_list_p(F)) andalso
                    is_atom(al_car(F)) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xan_name_sym_p(al_car(al_cdr(F)))))) of
                    true -> Acc;
                    false ->
                        Hd = al_car(F),
                        Nm = al_car(al_cdr(F)),
                        case ((Hd =:= struct) orelse (Hd =:= defstruct)) of
                            true -> R = xan_t9c_mts_sfields(al_cdr(al_cdr(F)), nil),
                            case al_truthy(al_car(R)) of
                                true -> xan_t9c_sop_struct(Nm, al_cdr(al_cdr(F)), Acc);
                                false -> Acc
                            end;
                            false -> case (Hd =:= data) of
                                true -> R_1 = xan_t9c_mts_dfields(al_cdr(al_cdr(F)), nil),
                                case al_truthy(al_car(R_1)) of
                                    true -> xan_t9c_sop_data(Nm, al_cdr(al_cdr(F)), al_put(Acc, (xan_t9c_lc(Nm) ++ "-p"), bool));
                                    false -> Acc
                                end;
                                false -> Acc
                            end
                        end
                end
            )
    end.

%% Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract.
xan_t9c_hex(V) ->
    al_sub("0123456789abcdef", V, al_wrap((V + 1))).

%% Z-encodes one lowercased name component exactly as the compiler's `xa-tr-zenc` does: `[a-y0-9]` is kept, `z`
%% doubles and every other byte becomes `z<hh>`, so components never contain `_` and the names are injective.
xan_t9c_zenc_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            xan_t9c_zenc_loop(
                S,
                al_wrap((I + 1)),
                N,
                (Acc ++ case (C =:= 122) of
                    true -> "zz";
                    false -> case (((C >= 97) andalso (C =< 122)) orelse ((C >= 48) andalso (C =< 57))) of
                        true -> al_sub(S, I, al_wrap((I + 1)));
                        false -> ("z" ++ xan_t9c_hex(al_div(C, 16)) ++ xan_t9c_hex(al_mod(C, 16)))
                    end
                end)
            )
    end.

%% Z-encoded component of a generated name.
xan_t9c_zenc(S) ->
    xan_t9c_zenc_loop(S, 0, al_len(S), "").

%% Index just past the last `__` of a flattened name, or 0 when it carries none. Module flattening joins a
%% module name to a member name with exactly that separator.
xan_t9c_last_uu(S, I, Last) ->
    case (al_wrap((I + 1)) >= al_len(S)) of
        true -> Last;
        false -> case ((al_at(S, I) =:= 95) andalso (al_at(S, al_wrap((I + 1))) =:= 95)) of
            true -> xan_t9c_last_uu(S, al_wrap((I + 2)), al_wrap((I + 2)));
            false -> xan_t9c_last_uu(S, al_wrap((I + 1)), Last)
        end
    end.

%% Method component of a lowered impl name: the method's own base name, with its trait's module prefix
%% stripped. The trait component already carries that prefix, so stripping it keeps the generated name both
%% injective and identical to the compiler's, which also names the method by its base name.
xan_t9c_meth_base(Trlc, Mlc) ->
    Cut = xan_t9c_last_uu(Trlc, 0, 0),
    case ((Cut > 0) andalso
        (al_len(Mlc) > Cut) andalso
        al_truthy(string_eq_at(Mlc, 0, al_sub(Trlc, 0, Cut)))) of
        true -> al_sub(Mlc, Cut, al_len(Mlc));
        false -> Mlc
    end.

%% Mangled name of a lowered impl method, the only entry point through which a trait call is ever verified. It is
%% the compiler's own `__xat_impl_<trait>_<type>_<method>` name, so a verified model names the binary's function.
xan_t9c_impl_name(Trlc, Tylc, Mlc) ->
    al_sym(("__xat_impl_" ++ xan_t9c_zenc(Trlc) ++ "_" ++ xan_t9c_zenc(Tylc) ++ "_" ++ xan_t9c_zenc(xan_t9c_meth_base(Trlc, Mlc)))).

%% Suffix accumulator naming one monomorphic instance, one `_<type>` per constrained type parameter.
xan_t9c_inst_sfx(Tys, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> Acc;
        false -> xan_t9c_inst_sfx(al_cdr(Tys), (Acc ++ "_" ++ xan_t9c_zenc(xan_t9c_ty_key(al_car(Tys)))))
    end.

%% Mangled name of one monomorphic instance of a constrained generic, for example max-of__xat_i64.
xan_t9c_inst_name(F, Tys) ->
    al_sym((al_str(F) ++ "__xat" ++ xan_t9c_inst_sfx(Tys, ""))).

%% Impl table key pairing a trait with the concrete type it is implemented for.
xan_t9c_impl_key(Trlc, Tylc) ->
    (Trlc ++ "|" ++ Tylc).

%% Impl table key of one lowered method inside a (trait, type) impl block.
xan_t9c_meth_key(Trlc, Tylc, Mlc) ->
    (Trlc ++ "|" ++ Tylc ++ "|" ++ Mlc).

%% Declared traits, keyed by canonical trait name.
xan_t9c_gt_traits(Gt) ->
    al_at(Gt, 0).

%% Owning trait of every globally unique trait method name.
xan_t9c_gt_mmap(Gt) ->
    al_at(Gt, 1).

%% Set of (trait, type) pairs that have an impl block.
xan_t9c_gt_implset(Gt) ->
    al_at(Gt, 2).

%% Lowered record of every impl method, keyed by trait, type, and method.
xan_t9c_gt_implmeth(Gt) ->
    al_at(Gt, 3).

%% Constrained generic records, keyed by canonical function name.
xan_t9c_gt_gmap(Gt) ->
    al_at(Gt, 5).

%% Declared return types of every callable name, used to infer trait receivers through calls.
xan_t9c_gt_rmap(Gt) ->
    al_at(Gt, 6).

%% Concrete type tuples each constrained generic is monomorphized at.
xan_t9c_gt_imap(Gt) ->
    al_at(Gt, 7).

%% Declared struct and data types this verifier models exactly, the types an impl may be written for.
xan_t9c_gt_mts(Gt) ->
    al_at(Gt, 8).

%% Signatures of the program's plain parametric defs, so a call through one still types its result.
xan_t9c_gt_smap(Gt) ->
    al_at(Gt, 9).

%% Name of a plain or parameterized def header without validating it, for error context and collision checks.
xan_t9c_hdr_name(Hdr) ->
    case is_atom(Hdr) of
        true -> Hdr;
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
            true -> al_car(Hdr);
            false -> nil
        end
    end.

%% Scan a def header's parameter list for a `(tyvar Trait ...)` constraint list that marks the header as constrained.
xan_t9c_any_constraint_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_truthy(xan_proper_list_p(al_car(Ps))) andalso
            (xan_proper_list_len(al_car(Ps)) >= 2)) of
            true -> true;
            false -> xan_t9c_any_constraint_p(al_cdr(Ps))
        end
    end.

%% A def header is a constrained generic exactly when it binds at least one (tyvar Trait) constraint pair.
xan_t9c_constrained_hdr_p(Hdr) ->
    case (is_list(Hdr) andalso Hdr =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(Hdr)) of
                true ->
                    case is_atom(al_car(Hdr)) of true -> xan_t9c_any_constraint_p(al_cdr(Hdr)); false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% True when a program uses any Wave-T9C form, so programs without traits take the untouched fast path.
xan_t9c_present_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (not (al_pairp(al_car(Forms)) andalso
            al_truthy(xan_proper_list_p(al_car(Forms))) andalso
            is_atom(al_car(al_car(Forms))))) of
            true -> xan_t9c_present_p(al_cdr(Forms));
            false -> F = al_car(Forms),
            case ((al_car(F) =:= trait) orelse (al_car(F) =:= impl)) of
                true -> true;
                false -> case (al_truthy(xan_def_head_p(al_car(F))) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xan_t9c_constrained_hdr_p(al_car(al_cdr(F))))) of
                    true -> true;
                    false -> xan_t9c_present_p(al_cdr(Forms))
                end
            end
        end
    end.

%% Push a vector literal's elements onto a traversal stack so the reserved-name scan sees vector contents too.
xan_t9c_push_vec(V, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xan_t9c_push_vec(V, al_wrap((I - 1)), al_cons(al_at(V, I), Acc))
    end.

%% Find any source symbol inside the reserved __xat_ namespace, which would let a program forge a lowered name.
xan_t9c_scan_reserved(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            case (is_list(E) andalso E =/= []) of
                true -> xan_t9c_scan_reserved([al_car(E) | al_cons(al_cdr(E), al_cdr(Stk))]);
                false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                    true -> xan_t9c_scan_reserved(xan_t9c_push_vec(E, al_wrap((al_len(E) - 1)), al_cdr(Stk)));
                    false -> case (is_atom(E) andalso
                        (not (E =:= nil orelse E =:= [])) andalso
                        al_truthy(xan_str_contains_p(xan_t9c_lc(E), "__xat_"))) of
                        true -> al_str(E);
                        false -> xan_t9c_scan_reserved(al_cdr(Stk))
                    end
                end
            end
    end.

%% True when a lowercased name holds at least one ASCII letter, so a punctuation operator never passes.
xan_t9c_has_letter_p(S, I) ->
    case (I >= al_len(S)) of
        true -> nil;
        false -> case ((al_at(S, I) >= 97) andalso (al_at(S, I) =< 122)) of
            true -> true;
            false -> xan_t9c_has_letter_p(S, al_wrap((I + 1)))
        end
    end.

%% Reader sugar, compiler special forms, declaration keywords, and standard macro heads: syntax the verifier
%% either models itself or refuses as unknown. Capturing one would turn a guard into an impl of the author's
%% choosing, so none of them may name a trait method or a constrained generic.
xan_t9c_syntax_name_p(S) ->
    ((S =:= "when") orelse
        (S =:= "unless") orelse
        (S =:= "assert") orelse
        (S =:= "defmacro") orelse
        (S =:= "quasiquote") orelse
        (S =:= "unquote") orelse
        (S =:= "unquote-splicing") orelse
        (S =:= "setq") orelse
        (S =:= "defvar") orelse
        (S =:= "while") orelse
        (S =:= "loop") orelse
        (S =:= "dotimes") orelse
        (S =:= "catch-return") orelse
        (S =:= "return-val") orelse
        (S =:= "future") orelse
        (S =:= "recv-match") orelse
        (S =:= "try") orelse
        (S =:= "xa-try") orelse
        (S =:= "throw") orelse
        (S =:= "newtype") orelse
        (S =:= "uniq") orelse
        (S =:= "if-let") orelse
        (S =:= "when-let") orelse
        (S =:= "and-let*") orelse
        (S =:= "cond-let") orelse
        (S =:= "let-ok") orelse
        (S =:= "let-result") orelse
        (S =:= "let-some") orelse
        (S =:= "doto") orelse
        (S =:= "do-with") orelse
        (S =:= "as->") orelse
        (S =:= "some->") orelse
        (S =:= "cond->") orelse
        (S =:= "->") orelse
        (S =:= "->>") orelse
        (S =:= "extern-c") orelse
        (S =:= "export-c") orelse
        (S =:= "law") orelse
        (S =:= "bidi-law") orelse
        (S =:= "verify-theorem") orelse
        (S =:= "with-arena") orelse
        (S =:= "par-let")).

%% A trait method or constrained generic may never take the name of a builtin, special form, declaration
%% keyword, contract clause, or standard macro: the rewriter resolves calls by head name, so such a name
%% would silently redirect ordinary calls (contracts included) to an impl and model a program the compiler
%% never produces. Operator-shaped and reserved-prefix names are refused structurally, not by enumeration.
xan_t9c_reserved_name_p(Nm) ->
    case xan_reserved_op_p(Nm) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                S = xan_t9c_lc(Nm),
                case (S =:= "type") of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case (S =:= "trait") of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                case (S =:= "impl") of
                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                    _ ->
                                        case (S =:= "result") of
                                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                            _ ->
                                                case (S =:= "->") of
                                                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                    _ ->
                                                        case (S =:= "&rest") of
                                                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                            _ ->
                                                                case (S =:= "_") of
                                                                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                    _ ->
                                                                        case (S =:= "t") of
                                                                            AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                            _ ->
                                                                                case (S =:= "nil") of
                                                                                    AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                    _ ->
                                                                                        case xan_builtin_type_name_p(S) of
                                                                                            AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                            _ ->
                                                                                                case xan_t9c_syntax_name_p(S) of
                                                                                                    AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                    _ ->
                                                                                                        case string_eq_at(S, 0, "__") of
                                                                                                            AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                            _ ->
                                                                                                                (not al_truthy(xan_t9c_has_letter_p(S, 0)))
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

%% True for an inline refinement type spelling `(T (>= result 0))`: a named base type followed by a
%% refinement predicate, read exactly as the compiler's return splitter reads it so a container type
%% such as `(list (list i64))` is never mistaken for one.
% -spec xan_t9c_refined_ty_p(any()) -> boolean().
xan_t9c_refined_ty_p(Ty) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(Ty)) of
                true ->
                    case (xan_proper_list_len(Ty) =:= 2) of
                        true ->
                            case al_truthy(xan_name_sym_p(al_car(Ty))) of
                                true ->
                                    xan_cc_ret_pred_head_p(al_car(al_cdr(Ty)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Base type of a possibly inline-refined spelling: the refinement rides into the lowered function,
%% while every trait/impl signature comparison looks at the base type alone.
xan_t9c_ty_base(Ty) ->
    case al_truthy(xan_t9c_refined_ty_p(Ty)) of
        true -> al_car(Ty);
        false -> Ty
    end.

%% A trait method parameter or return type is either the trait's own type variable or a modelled type.
xan_t9c_mtype_ok_p(Ty, Tvlc, Mts) ->
    B = xan_t9c_ty_base(Ty),
    case case al_truthy(xan_name_sym_p(B)) of true -> (xan_t9c_lc(B) =:= Tvlc); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xan_t9c_modeled_type_p(B, Mts)
    end.

%% Validate a trait method's typed parameter list: unique names, no sigils, and only modelled or self types.
xan_t9c_parse_mparams(Ps, Tvlc, Seen, Acc, Ctx, Mts) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> xan_err_cat("Malformed parameter list in ", Ctx);
            false -> P = al_car(Ps),
            case (not ((is_list(P) andalso P =/= []) andalso
                al_truthy(xan_proper_list_p(P)) andalso
                (xan_proper_list_len(P) =:= 2) andalso
                al_truthy(xan_name_sym_p(al_car(P))) andalso
                (not al_truthy(xan_sym_bang_p(al_car(P)))))) of
                true -> xan_err_cat("Every parameter must be a typed (name type) pair in ", Ctx);
                false -> case maps:is_key(xan_t9c_lc(al_car(P)), Seen) of
                    true -> xan_err_cat("Duplicate parameter in ", Ctx);
                    false -> case (xan_t9c_lc(al_car(P)) =:= "result") of
                        true -> xan_err_cat(
                            "A trait method may not name a parameter result (result names the return value in contracts) in ",
                            Ctx
                        );
                        false -> case (not al_truthy(xan_t9c_mtype_ok_p(al_nth(1, P), Tvlc, Mts))) of
                            true -> xan_err_cat("Unmodelled trait method parameter type in ", Ctx);
                            false -> xan_t9c_parse_mparams(
                                al_cdr(Ps),
                                Tvlc,
                                al_put(Seen, xan_t9c_lc(al_car(P)), true),
                                al_cons(P, Acc),
                                Ctx,
                                Mts
                            )
                        end
                    end
                end
            end
        end
    end.

%% Collect the requires/ensures clauses of a trait method, refusing bodies and any capability annotation.
xan_t9c_parse_contracts(Tail, Acc, Ctx) ->
    case (Tail =:= nil orelse Tail =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            C = al_car(Tail),
            case al_truthy(xan_cap_form_p(C)) of
                true -> xan_err_cat("Impure trait method: capability annotations are not allowed in ", Ctx);
                false -> case ((is_list(C) andalso C =/= []) andalso
                    al_truthy(xan_proper_list_p(C)) andalso
                    is_atom(al_car(C)) andalso
                    ((al_car(C) =:= requires) orelse (al_car(C) =:= ensures))) of
                    true -> xan_t9c_parse_contracts(al_cdr(Tail), al_cons(C, Acc), Ctx);
                    false -> xan_err_cat("Only requires/ensures clauses may follow the return type in ", Ctx)
                end
            end
    end.

%% Supertraits a trait declares, canonical and in declaration order.
xan_t9c_trec_supers(Trec) ->
    case (al_len(Trec) >= 4) of
        true -> al_at(Trec, 3);
        false -> nil
    end.

%% Default body of a trait method, or nil for a bodyless declaration an impl must supply.
xan_t9c_mrec_default(Mrec) ->
    case (al_len(Mrec) >= 5) of
        true -> al_at(Mrec, 4);
        false -> nil
    end.

%% Validate one bodyless trait method spec and return its (vec name params ret contracts nil) record.
xan_t9c_parse_method(Spec, Tvlc, Tname, Mts) ->
    Ctx = ("trait method in trait " ++ al_str(Tname)),
    case (not ((is_list(Spec) andalso Spec =/= []) andalso
        al_truthy(xan_proper_list_p(Spec)) andalso
        (xan_proper_list_len(Spec) >= 4))) of
        true -> xan_err_cat("Malformed ", Ctx);
        false -> case (not (al_truthy(xan_name_sym_p(al_car(Spec))) andalso
            (not al_truthy(xan_sym_bang_p(al_car(Spec)))) andalso
            (not al_truthy(xan_has_slash_p(al_str(al_car(Spec))))))) of
            true -> xan_err_cat("Invalid method name in ", Ctx);
            false -> case al_truthy(xan_t9c_reserved_name_p(al_car(Spec))) of
                true -> xan_err_cat("A trait method may not redefine a builtin or special name: ", al_str(al_car(Spec)));
                false -> case (not al_truthy(xan_proper_list_p(al_nth(1, Spec)))) of
                    true -> xan_err_cat("Malformed parameter list in ", (Ctx ++ (": " ++ al_str(al_car(Spec)))));
                    false -> case al_null(al_nth(1, Spec)) of
                        true -> xan_err_cat(
                            "A trait method needs a receiver parameter in ",
                            (Ctx ++ (": " ++ al_str(al_car(Spec))))
                        );
                        false -> case (not al_truthy(xan_arrow_sym_p(al_nth(2, Spec)))) of
                            true -> xan_err_cat("Missing -> return type in ", (Ctx ++ (": " ++ al_str(al_car(Spec)))));
                            false -> case (not al_truthy(xan_t9c_mtype_ok_p(al_nth(3, Spec), Tvlc, Mts))) of
                                true -> xan_err_cat("Unmodelled trait method return type in ", (Ctx ++ (": " ++ al_str(al_car(Spec)))));
                                false -> Mctx = (Ctx ++ (": " ++ al_str(al_car(Spec)))),
                                xan_let_ok(
                                    (pv(xan_t9c_parse_mparams(al_nth(1, Spec), Tvlc, #{}, nil, Mctx, Mts)))(cs(xan_t9c_parse_contracts(al_cdr(al_cdr(al_cdr(al_cdr(Spec)))), nil, Mctx))),
                                    case (not (xan_t9c_lc(al_nth(1, al_car(pv))) =:= Tvlc)) of
                                        true -> xan_err_cat("A trait method must take the trait type as its first parameter in ", Mctx);
                                        false -> al_cons(true, al_vec([al_car(Spec), pv, al_nth(3, Spec), cs, nil]))
                                    end
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validate one Wave-T11 default trait method `(def m ((x a) ...) -> R contract... body...)`. Its signature is
%% checked exactly as a bodyless spec; the body is kept so every impl that omits the method inherits it and
%% proves the trait's contracts at its own concrete type.
xan_t9c_parse_default_method(D, Tvlc, Tname, Mts) ->
    Ctx = ("default method in trait " ++ al_str(Tname)),
    case (not (al_truthy(xan_proper_list_p(D)) andalso (xan_proper_list_len(D) >= 5))) of
        true -> xan_err_cat("Malformed ", Ctx);
        false ->
            xan_let_ok(
                (mr(xan_t9c_parse_method_sig(al_cdr(D), Tvlc, Tname, Mts, Ctx)))(sp(
                    xan_t9c_split_impl_tail(
                        al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(D))))),
                        nil,
                        (Ctx ++ (": " ++ al_str(al_car(al_cdr(D)))))
                    )
                )),
                al_cons(true, al_vec([al_at(mr, 0), al_at(mr, 1), al_at(mr, 2), al_car(sp), al_cdr(sp)]))
            )
    end.

%% Shared signature check of a trait method, over the `(name params -> ret ...)` tail both the bodyless and
%% the default spellings share. It returns the record without contracts or body, which each caller fills in.
xan_t9c_parse_method_sig(Spec, Tvlc, Tname, Mts, Ctx) ->
    case (not ((is_list(Spec) andalso Spec =/= []) andalso
        al_truthy(xan_proper_list_p(Spec)) andalso
        (xan_proper_list_len(Spec) >= 4))) of
        true -> xan_err_cat("Malformed ", Ctx);
        false -> case (not (is_atom(al_car(Spec)) andalso
            (not al_null(al_car(Spec))) andalso
            (not (al_car(Spec) =:= true)) andalso
            (not al_truthy(xan_sym_bang_p(al_car(Spec)))) andalso
            (not al_truthy(xan_has_slash_p(al_str(al_car(Spec))))))) of
            true -> xan_err_cat("Invalid method name in ", Ctx);
            false -> case al_truthy(xan_t9c_reserved_name_p(al_car(Spec))) of
                true -> xan_err_cat("A trait method may not redefine a builtin or special name: ", al_str(al_car(Spec)));
                false -> case (not al_truthy(xan_proper_list_p(al_nth(1, Spec)))) of
                    true -> xan_err_cat("Malformed parameter list in ", (Ctx ++ (": " ++ al_str(al_car(Spec)))));
                    false -> case al_null(al_nth(1, Spec)) of
                        true -> xan_err_cat(
                            "A trait method needs a receiver parameter in ",
                            (Ctx ++ (": " ++ al_str(al_car(Spec))))
                        );
                        false -> case (not al_truthy(xan_arrow_sym_p(al_nth(2, Spec)))) of
                            true -> xan_err_cat("Missing -> return type in ", (Ctx ++ (": " ++ al_str(al_car(Spec)))));
                            false -> case (not al_truthy(xan_t9c_mtype_ok_p(al_nth(3, Spec), Tvlc, Mts))) of
                                true -> xan_err_cat("Unmodelled trait method return type in ", (Ctx ++ (": " ++ al_str(al_car(Spec)))));
                                false -> Mctx = (Ctx ++ (": " ++ al_str(al_car(Spec)))),
                                xan_let_ok(
                                    (pv(xan_t9c_parse_mparams(al_nth(1, Spec), Tvlc, #{}, nil, Mctx, Mts)))(),
                                    case (not (xan_t9c_lc(al_nth(1, al_car(pv))) =:= Tvlc)) of
                                        true -> xan_err_cat("A trait method must take the trait type as its first parameter in ", Mctx);
                                        false -> al_cons(true, al_vec([al_car(Spec), pv, al_nth(3, Spec)]))
                                    end
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% Dispatch one trait member to the bodyless or the default-method parser.
xan_t9c_parse_trait_item(Spec, Tvlc, Tname, Mts) ->
    case ((is_list(Spec) andalso Spec =/= []) andalso
        al_truthy(xan_proper_list_p(Spec)) andalso
        is_atom(al_car(Spec)) andalso
        al_truthy(xan_def_head_p(al_car(Spec)))) of
        true -> xan_t9c_parse_default_method(Spec, Tvlc, Tname, Mts);
        false -> xan_t9c_parse_method(Spec, Tvlc, Tname, Mts)
    end.

%% Validate every method spec of a trait, refusing duplicate method names inside the declaration.
xan_t9c_parse_methods(Ms, Tvlc, Tname, Seen, Acc, Mts) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (m(xan_t9c_parse_trait_item(al_car(Ms), Tvlc, Tname, Mts)))(),
                case maps:is_key(xan_t9c_lc(al_at(m, 0)), Seen) of
                    true -> xan_err_cat("Duplicate trait method ", (al_str(al_at(m, 0)) ++ (" in trait " ++ al_str(Tname))));
                    false ->
                        xan_t9c_parse_methods(
                            al_cdr(Ms),
                            Tvlc,
                            Tname,
                            al_put(Seen, xan_t9c_lc(al_at(m, 0)), true),
                            al_cons(m, Acc),
                            Mts
                        )
                end
            )
    end.

%% Register a trait's methods as globally unique call names so every trait call has exactly one owning trait.
xan_t9c_reg_methods(Ms, Trlc, Mmap) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(true, Mmap);
        false ->
            Mlc = xan_t9c_lc(al_at(al_car(Ms), 0)),
            case maps:is_key(Mlc, Mmap) of
                true -> xan_err_cat("Trait method name is not unique across traits: ", Mlc);
                false -> xan_t9c_reg_methods(al_cdr(Ms), Trlc, al_put(Mmap, Mlc, Trlc))
            end
    end.

%% Validate one `:super` entry `(Eq a)`: the supertrait must already be declared and must be applied to the
%% declaring trait's own type variable, which keeps a supertrait graph acyclic by construction (a trait can
%% only name traits declared before it).
xan_t9c_parse_super(E, Traits, Tvlc, Tname) ->
    case (not ((is_list(E) andalso E =/= []) andalso
        al_truthy(xan_proper_list_p(E)) andalso
        (xan_proper_list_len(E) =:= 2) andalso
        is_atom(al_car(E)) andalso
        is_atom(al_nth(1, E)))) of
        true -> xan_err_cat("Malformed :super entry in trait ", al_str(Tname));
        false -> case (not maps:is_key(xan_t9c_lc(al_car(E)), Traits)) of
            true -> xan_err_cat("Undeclared supertrait in trait ", (al_str(Tname) ++ (": " ++ al_str(al_car(E)))));
            false -> case (xan_t9c_lc(al_car(E)) =:= xan_t9c_lc(Tname)) of
                true -> xan_err_cat("A trait may not be its own supertrait: ", al_str(Tname));
                false -> case (not (xan_t9c_lc(al_nth(1, E)) =:= Tvlc)) of
                    true -> xan_err_cat("A supertrait must be applied to the trait's own type parameter in ", al_str(Tname));
                    false -> al_cons(true, xan_t9c_lc(al_car(E)))
                end
            end
        end
    end.

%% Collect every `:super` entry of one trait, refusing duplicates.
xan_t9c_parse_supers_loop(Es, Traits, Tvlc, Tname, Seen, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (sl(xan_t9c_parse_super(al_car(Es), Traits, Tvlc, Tname)))(),
                case maps:is_key(sl, Seen) of
                    true -> xan_err_cat("Duplicate supertrait in trait ", (al_str(Tname) ++ (": " ++ sl)));
                    false -> xan_t9c_parse_supers_loop(al_cdr(Es), Traits, Tvlc, Tname, al_put(Seen, sl, true), al_cons(sl, Acc))
                end
            )
    end.

%% Read a `:super` option in either the single `(Eq a)` or the grouped `((Eq a) (Show a))` spelling.
xan_t9c_parse_supers(Sv, Traits, Tvlc, Tname) ->
    case (not ((is_list(Sv) andalso Sv =/= []) andalso al_truthy(xan_proper_list_p(Sv)))) of
        true -> xan_err_cat("Malformed :super option in trait ", al_str(Tname));
        false -> case is_atom(al_car(Sv)) of
            true -> xan_t9c_parse_supers_loop([Sv], Traits, Tvlc, Tname, #{}, nil);
            false -> xan_t9c_parse_supers_loop(Sv, Traits, Tvlc, Tname, #{}, nil)
        end
    end.

%% Add one trait and all of its supertraits to a bound set, bounded by `fuel` so no table can loop the walk.
xan_t9c_super_add(Trlc, Traits, Acc, Fuel) ->
    case (Fuel =< 0) of
        true -> Acc;
        false -> case al_truthy(xan_type_member_p(Trlc, Acc)) of
            true -> Acc;
            false -> case (not maps:is_key(Trlc, Traits)) of
                true -> al_cons(Trlc, Acc);
                false -> xan_t9c_super_list(
                    xan_t9c_trec_supers(maps:get(Trlc, Traits, nil)),
                    Traits,
                    al_cons(Trlc, Acc),
                    al_wrap((Fuel - 1))
                )
            end
        end
    end.

%% Walk a list of supertraits during the closure.
xan_t9c_super_list(Trlcs, Traits, Acc, Fuel) ->
    case (Trlcs =:= nil orelse Trlcs =:= []) of
        true -> Acc;
        false -> xan_t9c_super_list(al_cdr(Trlcs), Traits, xan_t9c_super_add(al_car(Trlcs), Traits, Acc, Fuel), Fuel)
    end.

%% Transitive supertrait closure of a bound list: a bound on `Ord` grants every trait `Ord` declares as a
%% supertrait, so a supertrait method call inside a constrained generic is justified by the bound written.
xan_t9c_super_closure(Trlcs, Traits) ->
    lists:reverse(xan_t9c_super_list(Trlcs, Traits, nil, 64)).

%% Every concrete type carrying an impl of `trlc` must also carry one of each supertrait, so a trait call the
%% supertrait bound justifies always has a lowered target.
xan_t9c_check_super_types(Tys, Sups, Trlc, Implset) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> [true];
        false -> case (not al_truthy(xan_t9c_has_all_impls(Sups, xan_t9c_ty_key(al_car(Tys)), Implset))) of
            true -> xan_err_cat("Missing supertrait impl for ", (Trlc ++ (" at type " ++ xan_t9c_ty_key(al_car(Tys)))));
            false -> xan_t9c_check_super_types(al_cdr(Tys), Sups, Trlc, Implset)
        end
    end.

%% Check the supertrait obligation of every declared trait against the program's impl set.
xan_t9c_check_super_impls(Trkeys, Traits, Impltypes, Implset) ->
    case (Trkeys =:= nil orelse Trkeys =:= []) of
        true -> [true];
        false ->
            Sups = xan_t9c_trec_supers(maps:get(al_car(Trkeys), Traits, nil)),
            case (Sups =:= nil orelse Sups =:= []) of
                true -> xan_t9c_check_super_impls(al_cdr(Trkeys), Traits, Impltypes, Implset);
                false ->
                    xan_let_ok(
                        (a__c(
                            xan_t9c_check_super_types(
                                al_map_get_or(Impltypes, al_car(Trkeys), nil),
                                Sups,
                                al_car(Trkeys),
                                Implset
                            )
                        ))(),
                        xan_t9c_check_super_impls(al_cdr(Trkeys), Traits, Impltypes, Implset)
                    )
            end
    end.

%% Validate a (trait (Name a) [:super ...] method ...) declaration and register its globally unique method names.
xan_t9c_add_trait(F, Traits, Mmap, Mts) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    Rest = case al_pairp(al_cdr(F)) of
        true -> al_cdr(al_cdr(F));
        false -> nil
    end,
    SupP = ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (xan_t9c_lc(al_car(Rest)) =:= ":super") andalso
        al_pairp(al_cdr(Rest))),
    SupV = case al_truthy(SupP) of
        true -> al_car(al_cdr(Rest));
        false -> nil
    end,
    Ms = case al_truthy(SupP) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xan_proper_list_p(Hdr)) andalso
        (xan_proper_list_len(Hdr) =:= 2) andalso
        is_atom(al_car(Hdr)) andalso
        is_atom(al_nth(1, Hdr)))) of
        true -> al_cons(nil, "Invalid trait header: expected (trait (Name a) method ...)");
        false -> case (al_null(al_car(Hdr)) orelse
            (al_car(Hdr) =:= true) orelse
            al_truthy(xan_sym_bang_p(al_car(Hdr))) orelse
            al_truthy(xan_has_slash_p(al_str(al_car(Hdr)))) orelse
            al_truthy(xan_decl_reserved_type_name_p(xan_t9c_lc(al_car(Hdr))))) of
            true -> xan_err_cat("Invalid trait name: ", al_str(al_car(Hdr)));
            false -> case (al_null(al_nth(1, Hdr)) orelse
                (al_nth(1, Hdr) =:= true) orelse
                al_truthy(xan_sym_bang_p(al_nth(1, Hdr))) orelse
                al_truthy(xan_has_slash_p(al_str(al_nth(1, Hdr)))) orelse
                al_truthy(xan_builtin_type_name_p(xan_t9c_lc(al_nth(1, Hdr))))) of
                true -> xan_err_cat("Invalid trait type parameter in trait ", al_str(al_car(Hdr)));
                false -> case maps:is_key(xan_t9c_lc(al_car(Hdr)), Traits) of
                    true -> xan_err_cat("Duplicate trait declaration: ", al_str(al_car(Hdr)));
                    false -> case (Ms =:= nil orelse Ms =:= []) of
                        true -> xan_err_cat("Trait declares no methods: ", al_str(al_car(Hdr)));
                        false -> xan_let_ok(
                            (sups(
                                case al_truthy(SupP) of
                                    true -> xan_t9c_parse_supers(SupV, Traits, xan_t9c_lc(al_nth(1, Hdr)), al_car(Hdr));
                                    false -> [true]
                                end
                            ))(mr(xan_t9c_parse_methods(Ms, xan_t9c_lc(al_nth(1, Hdr)), al_car(Hdr), #{}, nil, Mts)), nm(xan_t9c_reg_methods(mr, xan_t9c_lc(al_car(Hdr)), Mmap))),
                            [true | al_cons(al_put(Traits, xan_t9c_lc(al_car(Hdr)), al_vec([al_car(Hdr), al_nth(1, Hdr), mr, sups])), nm)]
                        )
                    end
                end
            end
        end
    end.

%% Look up one method record of a trait by its canonical name.
xan_t9c_find_method(Ms, Mlc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (xan_t9c_lc(al_at(al_car(Ms), 0)) =:= Mlc) of
            true -> al_car(Ms);
            false -> xan_t9c_find_method(al_cdr(Ms), Mlc)
        end
    end.

%% Compare an impl member's typed parameters against the trait's, requiring identical names and substituted types.
xan_t9c_params_match_p(Ips, Tps, Tvlc, Tylc) ->
    case ((Ips =:= nil orelse Ips =:= []) andalso (Tps =:= nil orelse Tps =:= [])) of
        true -> true;
        false -> case ((Ips =:= nil orelse Ips =:= []) orelse (Tps =:= nil orelse Tps =:= [])) of
            true -> nil;
            false -> case (not (al_pairp(al_car(Ips)) andalso
                al_truthy(xan_proper_list_p(al_car(Ips))) andalso
                ((xan_proper_list_len(al_car(Ips)) =:= 2) orelse
                    ((xan_proper_list_len(al_car(Ips)) =:= 3) andalso
                        al_truthy(xan_cc_ret_pred_head_p(al_nth(2, al_car(Ips)))))) andalso
                is_atom(al_car(al_car(Ips))) andalso
                al_truthy(xan_t9c_type_expr_p(al_nth(1, al_car(Ips)))))) of
                true -> nil;
                false -> case (not (xan_t9c_lc(al_car(al_car(Ips))) =:= xan_t9c_lc(al_car(al_car(Tps))))) of
                    true -> nil;
                    false -> case (not (xan_t9c_ty_key(al_nth(1, al_car(Ips))) =:= case (xan_t9c_ty_key(al_nth(1, al_car(Tps))) =:= Tvlc) of
                        true -> Tylc;
                        false -> xan_t9c_ty_key(al_nth(1, al_car(Tps)))
                    end)) of
                        true -> nil;
                        false -> xan_t9c_params_match_p(al_cdr(Ips), al_cdr(Tps), Tvlc, Tylc)
                    end
                end
            end
        end
    end.

%% Split an impl member's tail into its contract clauses and its body, refusing capability annotations.
xan_t9c_split_impl_tail(Tail, Acc, Ctx) ->
    case (Tail =:= nil orelse Tail =:= []) of
        true -> xan_err_cat("Empty impl method body in ", Ctx);
        false -> case al_truthy(xan_cap_form_p(al_car(Tail))) of
            true -> xan_err_cat("Impure trait method: capability annotations are not allowed in ", Ctx);
            false -> case (al_pairp(al_car(Tail)) andalso
                al_truthy(xan_proper_list_p(al_car(Tail))) andalso
                is_atom(al_car(al_car(Tail))) andalso
                ((al_car(al_car(Tail)) =:= requires) orelse
                    (al_car(al_car(Tail)) =:= ensures) orelse
                    (al_car(al_car(Tail)) =:= decreases))) of
                true -> xan_t9c_split_impl_tail(al_cdr(Tail), al_cons(al_car(Tail), Acc), Ctx);
                false -> [true | al_cons(lists:reverse(Acc), Tail)]
            end
        end
    end.

%% Tests whether a parameter list binds the name `result`, which a contract reads as the return value.
xan_t9c_binds_result_p(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ps)) andalso
            is_atom(al_car(al_car(Ps))) andalso
            (not al_null(al_car(al_car(Ps)))) andalso
            (xan_t9c_lc(al_car(al_car(Ps))) =:= "result")) of
            true -> true;
            false -> case (is_atom(al_car(Ps)) andalso
                (not al_null(al_car(Ps))) andalso
                (xan_t9c_lc(al_car(Ps)) =:= "result")) of
                true -> true;
                false -> xan_t9c_binds_result_p(al_cdr(Ps))
            end
        end
    end.

%% Validate one impl member against its trait method spec and return its lowered record.
xan_t9c_parse_impl_def(D, Trec, Trlc, Tylc, Tname) ->
    Ctx = ("impl (" ++ (al_str(Tname) ++ (" " ++ (Tylc ++ ")")))),
    case (not ((is_list(D) andalso D =/= []) andalso
        al_truthy(xan_proper_list_p(D)) andalso
        (xan_proper_list_len(D) >= 6) andalso
        is_atom(al_car(D)) andalso
        (al_car(D) =:= def))) of
        true -> xan_err_cat("Every member must be a plain typed (def ...) method in ", Ctx);
        false -> case (not al_truthy(xan_name_sym_p(al_car(al_cdr(D))))) of
            true -> xan_err_cat("An impl method may not carry type parameters in ", Ctx);
            false -> case al_null(xan_t9c_find_method(al_at(Trec, 2), xan_t9c_lc(al_car(al_cdr(D))))) of
                true -> xan_err_cat("Unknown trait method in ", (Ctx ++ (": " ++ al_str(al_car(al_cdr(D))))));
                false -> Mrec = xan_t9c_find_method(al_at(Trec, 2), xan_t9c_lc(al_car(al_cdr(D)))),
                Mctx = (Ctx ++ (": " ++ al_str(al_car(al_cdr(D))))),
                Ps = al_nth(2, D),
                Tvlc = xan_t9c_lc(al_at(Trec, 1)),
                case (not al_truthy(xan_proper_list_p(Ps))) of
                    true -> xan_err_cat("Malformed parameter list in ", Mctx);
                    false -> case al_truthy(xan_t9c_binds_result_p(Ps)) of
                        true -> xan_err_cat(
                            "An impl method may not name a parameter result (result names the return value in contracts) in ",
                            Mctx
                        );
                        false -> case (not al_truthy(xan_t9c_params_match_p(Ps, al_at(Mrec, 1), Tvlc, Tylc))) of
                            true -> xan_err_cat("Impl method signature does not match its trait method in ", Mctx);
                            false -> case (not al_truthy(xan_arrow_sym_p(al_nth(3, D)))) of
                                true -> xan_err_cat("Missing -> return type in ", Mctx);
                                false -> case (not (xan_t9c_ty_key(xan_t9c_ty_base(al_nth(4, D))) =:= begin
                                    B = xan_t9c_ty_base(al_at(Mrec, 2)),
                                    case (xan_t9c_ty_key(B) =:= Tvlc) of
                                        true -> Tylc;
                                        false -> xan_t9c_ty_key(B)
                                    end
                                end)) of
                                    true -> xan_err_cat("Impl method return type does not match its trait method in ", Mctx);
                                    false -> xan_let_ok(
                                        (sp(xan_t9c_split_impl_tail(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(D))))), nil, Mctx)))(),
                                        al_cons(true, al_vec([
                                            al_car(al_cdr(D)),
                                            Ps,
                                            al_nth(4, D),
                                            xan_append_fast(al_at(Mrec, 3), al_car(sp)),
                                            al_cdr(sp),
                                            xan_t9c_impl_name(Trlc, Tylc, xan_t9c_lc(al_car(al_cdr(D))))
                                        ]))
                                    )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validate every member of an impl block and index the lowered records by trait, type, and method.
xan_t9c_parse_impl_defs(Ds, Trec, Trlc, Tylc, Tname, Seen, Implmeth) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> [true | al_cons(Seen, Implmeth)];
        false ->
            xan_let_ok(
                (r(xan_t9c_parse_impl_def(al_car(Ds), Trec, Trlc, Tylc, Tname)))(),
                begin
                    Mlc = xan_t9c_lc(al_at(r, 0)),
                    case maps:is_key(Mlc, Seen) of
                        true -> xan_err_cat("Duplicate impl method ", (Mlc ++ (" for " ++ Tylc)));
                        false ->
                            xan_t9c_parse_impl_defs(
                                al_cdr(Ds),
                                Trec,
                                Trlc,
                                Tylc,
                                Tname,
                                al_put(Seen, Mlc, true),
                                al_put(Implmeth, xan_t9c_meth_key(Trlc, Tylc, Mlc), r)
                            )
                    end
                end
            )
    end.

%% Verify that an impl block implements every method its trait declares, failing closed on a missing one.
%% A method the trait gives a Wave-T11 default body may be omitted: the default is instantiated instead.
xan_t9c_check_complete(Ms, Seen, Trlc, Tylc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> [true];
        false -> case (maps:is_key(xan_t9c_lc(al_at(al_car(Ms), 0)), Seen) orelse
            (not al_null(xan_t9c_mrec_default(al_car(Ms))))) of
            true -> xan_t9c_check_complete(al_cdr(Ms), Seen, Trlc, Tylc);
            false -> xan_err_cat(
                "Missing impl method ",
                (xan_t9c_lc(al_at(al_car(Ms), 0)) ++ (" for " ++ (Trlc ++ (" " ++ Tylc))))
            )
        end
    end.

%% Instantiate every default method an impl block omitted at that impl's concrete type, so the lowered
%% function the trait call resolves to exists and carries the trait's own contracts at that type.
xan_t9c_fill_defaults(Ms, Seen, Trlc, Tylc, Tyexpr, Tvlc, Implmeth, Mts) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(true, Implmeth);
        false ->
            M = al_car(Ms),
            Mlc = xan_t9c_lc(al_at(M, 0)),
            Body = xan_t9c_mrec_default(M),
            case (maps:is_key(Mlc, Seen) orelse (Body =:= nil orelse Body =:= [])) of
                true -> xan_t9c_fill_defaults(al_cdr(Ms), Seen, Trlc, Tylc, Tyexpr, Tvlc, Implmeth, Mts);
                false ->
                    Tymap = al_put(#{}, Tvlc, Tyexpr),
                    Rec = al_vec([
                        al_at(M, 0),
                        xan_t9c_subst_params(al_at(M, 1), Tymap, nil, Mts),
                        xan_t9c_subst_ty(al_at(M, 2), Tymap),
                        xan_t9c_subst_body_list(al_at(M, 3), Tymap, nil, Mts),
                        xan_t9c_subst_body_list(Body, Tymap, nil, Mts),
                        xan_t9c_impl_name(Trlc, Tylc, Mlc)
                    ]),
                    xan_t9c_fill_defaults(
                        al_cdr(Ms),
                        Seen,
                        Trlc,
                        Tylc,
                        Tyexpr,
                        Tvlc,
                        al_put(Implmeth, xan_t9c_meth_key(Trlc, Tylc, Mlc), Rec),
                        Mts
                    )
            end
    end.

%% Append one concrete type to a trait's impl list, keeping monomorphization deterministic.
xan_t9c_add_impl_type(Impltypes, Trlc, Ty) ->
    al_put(Impltypes, Trlc, xan_append_fast(al_map_get_or(Impltypes, Trlc, nil), [Ty])).

%% Validate an (impl (Trait Type) def ...) block and lower each member into a verifiable __xat_impl_ function.
xan_t9c_add_impl(F, Traits, Implset, Implmeth, Impltypes, Mts) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    Ds = case al_pairp(al_cdr(F)) of
        true -> al_cdr(al_cdr(F));
        false -> nil
    end,
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xan_proper_list_p(Hdr)) andalso
        (xan_proper_list_len(Hdr) =:= 2) andalso
        is_atom(al_car(Hdr)))) of
        true -> al_cons(nil, "Invalid impl header: expected (impl (Trait Type) def ...)");
        false -> case (not maps:is_key(xan_t9c_lc(al_car(Hdr)), Traits)) of
            true -> xan_err_cat("Impl for undeclared trait: ", al_str(al_car(Hdr)));
            false -> case (not al_truthy(xan_t9c_env_type_p(al_nth(1, Hdr), Mts))) of
                true -> xan_err_cat("Unmodelled trait type in impl of ", al_str(al_car(Hdr)));
                false -> case maps:is_key(xan_t9c_impl_key(xan_t9c_lc(al_car(Hdr)), xan_t9c_ty_key(al_nth(1, Hdr))), Implset) of
                    true -> xan_err_cat(
                        "Duplicate impl: ",
                        xan_t9c_impl_key(xan_t9c_lc(al_car(Hdr)), xan_t9c_ty_key(al_nth(1, Hdr)))
                    );
                    false -> case (Ds =:= nil orelse Ds =:= []) of
                        true -> xan_err_cat("Impl block declares no methods: ", al_str(al_car(Hdr)));
                        false -> Trlc = xan_t9c_lc(al_car(Hdr)),
                        Tylc = xan_t9c_ty_key(al_nth(1, Hdr)),
                        Trec = maps:get(Trlc, Traits, nil),
                        xan_let_ok(
                            (pr(xan_t9c_parse_impl_defs(Ds, Trec, Trlc, Tylc, al_car(Hdr), #{}, Implmeth)))(a__c(xan_t9c_check_complete(al_at(Trec, 2), al_car(pr), Trlc, Tylc)), fm(
                                xan_t9c_fill_defaults(
                                    al_at(Trec, 2),
                                    al_car(pr),
                                    Trlc,
                                    Tylc,
                                    al_nth(1, Hdr),
                                    xan_t9c_lc(al_at(Trec, 1)),
                                    al_cdr(pr),
                                    Mts
                                )
                            )),
                            al_cons(true, al_vec([
                                al_put(Implset, xan_t9c_impl_key(Trlc, Tylc), true),
                                fm,
                                xan_t9c_add_impl_type(
                                    Impltypes,
                                    Trlc,
                                    case is_atom(al_nth(1, Hdr)) of
                                        true -> al_sym(Tylc);
                                        false -> al_nth(1, Hdr)
                                    end
                                )
                            ]))
                        )
                    end
                end
            end
        end
    end.

%% Nesting depth of a type expression, the measure Wave-T11 caps when it monomorphizes a parameterized impl
%% on demand, so `(Ord (list a))` can never build an unbounded tower of list types.
xan_t9c_ty_depth(Ty) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xan_proper_list_p(Ty)))) of
        true -> 0;
        false -> al_wrap((1 + xan_t9c_ty_depth_list(al_cdr(Ty), 0)))
    end.

%% Deepest component of a container type expression.
xan_t9c_ty_depth_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            D = xan_t9c_ty_depth(al_car(Xs)),
            xan_t9c_ty_depth_list(
                al_cdr(Xs),
                case (D > Acc) of
                    true -> D;
                    false -> Acc
                end
            )
    end.

%% Deepest type a parameterized impl may be monomorphized at.
xan_t9c_pimpl_depth_cap() ->
    16.

%% Most monomorphic instances of parameterized impls one program may demand.
xan_t9c_pimpl_cap() ->
    64.

%% True for the Wave-T11 parameterized impl spelling `(impl ((a Ord)) (Ord (list a)) def ...)`, whose first
%% element is a constraint list rather than the `(Trait Type)` header of a plain impl.
xan_t9c_pimpl_form_p(F) ->
    case al_pairp(al_cdr(F)) of
        true ->
            case al_pairp(al_car(al_cdr(F))) of
                true ->
                    case al_truthy(xan_proper_list_p(al_car(al_cdr(F)))) of
                        true ->
                            al_pairp(al_car(al_car(al_cdr(F))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when every type parameter a parameterized impl binds really occurs in the type it implements, so no
%% instance is ever selected with an unsolved parameter.
xan_t9c_tvs_all_used_p(Tvs, Tmpl) ->
    case (Tvs =:= nil orelse Tvs =:= []) of
        true -> true;
        false -> case (not al_truthy(xan_type_member_p(xan_t9c_lc(al_car(Tvs)), xan_t9c_ty_tvs(Tmpl, Tvs, nil)))) of
            true -> nil;
            false -> xan_t9c_tvs_all_used_p(al_cdr(Tvs), Tmpl)
        end
    end.

%% Validate one parameterized impl and return its (vec trlc tyvars bounds template defs trait-sym) record.
xan_t9c_parse_pimpl(F, Traits) ->
    Cps = al_car(al_cdr(F)),
    Hdr = case al_pairp(al_cdr(al_cdr(F))) of
        true -> al_nth(2, F);
        false -> nil
    end,
    Ds = case al_pairp(al_cdr(al_cdr(F))) of
        true -> al_cdr(al_cdr(al_cdr(F)));
        false -> nil
    end,
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xan_proper_list_p(Hdr)) andalso
        (xan_proper_list_len(Hdr) =:= 2) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))))) of
        true -> al_cons(nil, "Invalid parameterized impl header: expected (impl ((a Trait)) (Trait (list a)) def ...)");
        false -> case (not maps:is_key(xan_t9c_lc(al_car(Hdr)), Traits)) of
            true -> xan_err_cat("Impl for undeclared trait: ", al_str(al_car(Hdr)));
            false -> case (Ds =:= nil orelse Ds =:= []) of
                true -> xan_err_cat("Impl block declares no methods: ", al_str(al_car(Hdr)));
                false -> xan_let_ok(
                    (hv(xan_t9c_parse_ghdr(Cps, Traits, al_car(Hdr), #{}, nil, nil, nil)))(),
                    begin
                        Tvs = al_at(hv, 0),
                        Tmpl = al_nth(1, Hdr),
                        case (not al_null(al_at(hv, 2))) of
                            true -> al_cons(nil, "A parameterized impl may not bind an effect parameter");
                            false -> case (Tvs =:= nil orelse Tvs =:= []) of
                                true -> al_cons(nil, "A parameterized impl must bind at least one constrained type parameter");
                                false -> case (not ((is_list(Tmpl) andalso Tmpl =/= []) andalso al_truthy(xan_t9c_type_expr_p(Tmpl)))) of
                                    true -> xan_err_cat("A parameterized impl needs a container type in impl of ", al_str(al_car(Hdr)));
                                    false -> case (not al_truthy(xan_t9c_tvs_all_used_p(Tvs, Tmpl))) of
                                        true -> xan_err_cat(
                                            "Every type parameter must occur in the implemented type in impl of ",
                                            al_str(al_car(Hdr))
                                        );
                                        false -> xan_let_ok(
                                            (pr(
                                                xan_t9c_parse_impl_defs(
                                                    Ds,
                                                    maps:get(xan_t9c_lc(al_car(Hdr)), Traits, nil),
                                                    xan_t9c_lc(al_car(Hdr)),
                                                    xan_t9c_ty_key(Tmpl),
                                                    al_car(Hdr),
                                                    #{},
                                                    #{}
                                                )
                                            ))(a__c(
                                                xan_t9c_check_complete(
                                                    al_at(maps:get(xan_t9c_lc(al_car(Hdr)), Traits, nil), 2),
                                                    al_car(pr),
                                                    xan_t9c_lc(al_car(Hdr)),
                                                    xan_t9c_ty_key(Tmpl)
                                                )
                                            )),
                                            al_cons(true, al_vec([xan_t9c_lc(al_car(Hdr)), Tvs, al_at(hv, 1), Tmpl, Ds, al_car(Hdr)]))
                                        )
                                    end
                                end
                            end
                        end
                    end
                )
            end
        end
    end.

%% Overlap key of a parameterized impl: its trait plus the head and arity of the type it implements. Two
%% impls sharing one would both match a single concrete type, so the later one is refused.
xan_t9c_pimpl_key(Pi) ->
    (al_at(Pi, 0) ++ "|" ++ xan_t9c_ty_head(al_at(Pi, 3)) ++ "/" ++ al_str(xan_proper_list_len(al_at(Pi, 3)))).

%% Reject a second parameterized impl whose type could match the same concrete types as an earlier one.
xan_t9c_check_pimpl_overlap(Pis, Seen) ->
    case (Pis =:= nil orelse Pis =:= []) of
        true -> [true];
        false -> case maps:is_key(xan_t9c_pimpl_key(al_car(Pis)), Seen) of
            true -> xan_err_cat("Overlapping parameterized impls for ", xan_t9c_pimpl_key(al_car(Pis)));
            false -> xan_t9c_check_pimpl_overlap(al_cdr(Pis), al_put(Seen, xan_t9c_pimpl_key(al_car(Pis)), true))
        end
    end.

%% True when every type parameter of a parameterized impl was solved by matching its type.
xan_t9c_bm_complete_p(Tvs, Bm) ->
    case (Tvs =:= nil orelse Tvs =:= []) of
        true -> true;
        false -> case (not maps:is_key(xan_t9c_lc(al_car(Tvs)), Bm)) of
            true -> nil;
            false -> xan_t9c_bm_complete_p(al_cdr(Tvs), Bm)
        end
    end.

%% True when every solved type argument of a parameterized impl implements the bounds declared on it, so an
%% instance is built only where each element type already carries the impls its methods will call.
xan_t9c_bounds_ok_p(Tvs, Trs, Bm, Implset) ->
    case ((Tvs =:= nil orelse Tvs =:= []) orelse (Trs =:= nil orelse Trs =:= [])) of
        true -> true;
        false -> case (not al_truthy(xan_t9c_has_all_impls(
            al_car(Trs),
            xan_t9c_ty_key(maps:get(xan_t9c_lc(al_car(Tvs)), Bm, nil)),
            Implset
        ))) of
            true -> nil;
            false -> xan_t9c_bounds_ok_p(al_cdr(Tvs), al_cdr(Trs), Bm, Implset)
        end
    end.

%% Substitute solved type arguments through one impl member, covering its parameter types, its return type
%% and every type position its contracts and body hold.
xan_t9c_subst_def(D, Tymap, Tvs, Mts) ->
    case (not ((is_list(D) andalso D =/= []) andalso
        al_truthy(xan_proper_list_p(D)) andalso
        (xan_proper_list_len(D) >= 4) andalso
        al_truthy(xan_proper_list_p(al_nth(2, D))))) of
        true -> D;
        false -> [al_car(D) | [al_car(al_cdr(D)) | al_cons(xan_t9c_subst_params(al_nth(2, D), Tymap, nil, Mts), xan_t9c_subst_tail(al_cdr(al_cdr(al_cdr(D))), Tymap, Tvs, Mts))]]
    end.

%% Substitute through every member of a parameterized impl block.
xan_t9c_subst_defs(Ds, Tymap, Tvs, Mts, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_t9c_subst_defs(
                al_cdr(Ds),
                Tymap,
                Tvs,
                Mts,
                al_cons(xan_t9c_subst_def(al_car(Ds), Tymap, Tvs, Mts), Acc)
            )
    end.

%% Monomorphize one parameterized impl at one demanded concrete type, or leave the tables untouched when the
%% type does not match its template or its element types do not carry the bounds it declares.
xan_t9c_pimpl_try(Pi, Ty, Traits, Implset, Implmeth, Impltypes, Genkeys, Mts) ->
    case (maps:is_key(xan_t9c_impl_key(al_at(Pi, 0), xan_t9c_ty_key(Ty)), Genkeys) orelse
        (xan_t9c_ty_depth(Ty) > xan_t9c_pimpl_depth_cap())) of
        true -> [true];
        false ->
            U = xan_t9c_unify_ty(al_at(Pi, 3), Ty, al_at(Pi, 1), #{}),
            case (al_null(al_car(U)) orelse
                (not al_truthy(xan_t9c_bm_complete_p(al_at(Pi, 1), al_cdr(U)))) orelse
                (not (xan_t9c_ty_key(xan_t9c_subst_ty(al_at(Pi, 3), al_cdr(U))) =:= xan_t9c_ty_key(Ty))) orelse
                (not al_truthy(xan_t9c_bounds_ok_p(al_at(Pi, 1), al_at(Pi, 2), al_cdr(U), Implset)))) of
                true -> [true];
                false -> case maps:is_key(xan_t9c_impl_key(al_at(Pi, 0), xan_t9c_ty_key(Ty)), Implset) of
                    true -> xan_err_cat(
                        "Overlapping parameterized and concrete impls for ",
                        xan_t9c_impl_key(al_at(Pi, 0), xan_t9c_ty_key(Ty))
                    );
                    false -> xan_t9c_add_impl(
                        [impl | al_cons([al_at(Pi, 5), Ty], xan_t9c_subst_defs(al_at(Pi, 4), al_cdr(U), al_at(Pi, 1), Mts, nil))],
                        Traits,
                        Implset,
                        Implmeth,
                        Impltypes,
                        Mts
                    )
                end
            end
    end.

%% Try every demanded type against one parameterized impl, accumulating the instances it produces.
xan_t9c_pimpl_tys(Pi, Tys, Traits, St, Mts) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> al_cons(true, St);
        false ->
            xan_let_ok(
                (r(
                    xan_t9c_pimpl_try(
                        Pi,
                        al_car(Tys),
                        Traits,
                        al_at(St, 0),
                        al_at(St, 1),
                        al_at(St, 2),
                        al_at(St, 6),
                        Mts
                    )
                ))(),
                case (r =:= nil orelse r =:= []) of
                    true -> xan_t9c_pimpl_tys(Pi, al_cdr(Tys), Traits, St, Mts);
                    false -> case (al_at(St, 3) >= xan_t9c_pimpl_cap()) of
                        true -> al_cons(nil, "Too many monomorphic instances of parameterized impls (limit 64)");
                        false -> xan_t9c_pimpl_tys(
                            Pi,
                            al_cdr(Tys),
                            Traits,
                            al_vec([
                                al_at(r, 0),
                                al_at(r, 1),
                                al_at(r, 2),
                                al_wrap((al_at(St, 3) + 1)),
                                true,
                                al_cons(al_cons(al_at(Pi, 0), xan_t9c_ty_key(al_car(Tys))), al_at(St, 5)),
                                al_put(al_at(St, 6), xan_t9c_impl_key(al_at(Pi, 0), xan_t9c_ty_key(al_car(Tys))), true)
                            ]),
                            Mts
                        )
                    end
                end
            )
    end.

%% One monomorphization round over every parameterized impl.
xan_t9c_pimpl_round(Pis, Tys, Traits, St, Mts) ->
    case (Pis =:= nil orelse Pis =:= []) of
        true -> al_cons(true, St);
        false ->
            xan_let_ok(
                (r(xan_t9c_pimpl_tys(al_car(Pis), Tys, Traits, St, Mts)))(),
                xan_t9c_pimpl_round(al_cdr(Pis), Tys, Traits, r, Mts)
            )
    end.

%% Monomorphize parameterized impls to a fixed point: each round may make a deeper type instantiable (an
%% `(Ord (list a))` impl gives `(list i64)` an impl, which the next round turns into `(list (list i64))`),
%% and the rounds stop at the depth cap or as soon as one adds nothing.
xan_t9c_pimpl_fix(Pis, Tys, Traits, St, Mts, Fuel) ->
    case ((Pis =:= nil orelse Pis =:= []) orelse (Fuel =< 0)) of
        true -> al_cons(true, St);
        false ->
            xan_let_ok(
                (r(
                    xan_t9c_pimpl_round(
                        Pis,
                        Tys,
                        Traits,
                        al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), al_at(St, 3), nil, al_at(St, 5), al_at(St, 6)]),
                        Mts
                    )
                ))(),
                case al_null(al_at(r, 4)) of
                    true -> al_cons(true, r);
                    false -> xan_t9c_pimpl_fix(Pis, Tys, Traits, r, Mts, al_wrap((Fuel - 1)))
                end
            )
    end.

%% Record one candidate receiver type and, so a nested instance can be built from the inside out, every
%% container type nested inside it.
xan_t9c_demand_add(Ty, Acc) ->
    case ((not (is_list(Ty) andalso Ty =/= [])) orelse
        (not al_truthy(xan_t9c_type_expr_p(Ty))) orelse
        al_truthy(xan_t9c_ty_mem_p(Ty, Acc))) of
        true -> Acc;
        false -> xan_t9c_demand_add_list(al_cdr(Ty), al_cons(Ty, Acc))
    end.

%% Walk the components of a collected type, recording the container types nested in it.
xan_t9c_demand_add_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xan_t9c_demand_add_list(al_cdr(Xs), xan_t9c_demand_add(al_car(Xs), Acc))
    end.

%% Collect every container type expression a program mentions, the only receiver types a trait call can
%% resolve to. Over-collection is harmless: a candidate that matches no template, or whose element types
%% carry no impl, simply builds nothing.
xan_t9c_collect_demand(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            E = al_car(Stk),
            case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                true -> xan_t9c_collect_demand(xan_t9c_push_vec(E, al_wrap((al_len(E) - 1)), al_cdr(Stk)), Acc);
                false -> case (not (is_list(E) andalso E =/= [])) of
                    true -> xan_t9c_collect_demand(al_cdr(Stk), Acc);
                    false -> case (not al_truthy(xan_proper_list_p(E))) of
                        true -> xan_t9c_collect_demand([al_car(E) | al_cons(al_cdr(E), al_cdr(Stk))], Acc);
                        false -> xan_t9c_collect_demand(
                            xan_rev_append(E, al_cdr(Stk)),
                            case al_truthy(xan_t9c_container_ty_p(E)) of
                                true -> xan_t9c_demand_add(E, Acc);
                                false -> Acc
                            end
                        )
                    end
                end
            end
    end.

%% True for a readable container type expression, the shape a parameterized impl's template can match.
xan_t9c_container_ty_p(E) ->
    case al_truthy(xan_t9c_type_expr_p(E)) of
        true ->
            begin
                H = xan_t9c_ty_head(E),
                ((H =:= "list") orelse (H =:= "vec") orelse (H =:= "pvec") orelse (H =:= "pair"))
            end;
        false -> nil
    end.

%% Detect a &rest parameter, which monomorphization does not model.
xan_t9c_rest_param_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Ps)) andalso (xan_t9c_lc(al_car(Ps)) =:= "&rest")) of
            true -> true;
            false -> xan_t9c_rest_param_p(al_cdr(Ps))
        end
    end.

%% Validate one type parameter's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds.
xan_t9c_parse_trait_bounds(Ts, Traits, Seen, Ctx, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Tr = al_car(Ts),
            case (not al_truthy(xan_name_sym_p(Tr))) of
                true -> xan_err_cat("Malformed trait constraint in ", Ctx);
                false -> case (not maps:is_key(xan_t9c_lc(Tr), Traits)) of
                    true -> xan_err_cat("Undeclared trait constraint in ", (Ctx ++ (": " ++ al_str(Tr))));
                    false -> case maps:is_key(xan_t9c_lc(Tr), Seen) of
                        true -> xan_err_cat("Duplicate trait constraint in ", (Ctx ++ (": " ++ al_str(Tr))));
                        false -> Tlc = xan_t9c_lc(Tr),
                        xan_t9c_parse_trait_bounds(al_cdr(Ts), Traits, al_put(Seen, Tlc, true), Ctx, al_cons(Tlc, Acc))
                    end
                end
            end
    end.

%% Trait bounds of one constrained type parameter, closed under supertraits: writing `(a Ord)` where `Ord`
%% declares `:super (Eq a)` bounds `a` by both, so a supertrait method call on `a` is justified and every
%% monomorphic instance is built only at types implementing the whole chain.
xan_t9c_parse_bounds_closed(Ts, Traits, Ctx) ->
    xan_let_ok(
        (bs(xan_t9c_parse_trait_bounds(Ts, Traits, #{}, Ctx, nil)))(),
        al_cons(true, xan_t9c_super_closure(bs, Traits))
    ).

%% Validate the parameters of a constrained generic header: every value parameter carries one or more trait bounds.
xan_t9c_parse_ghdr(Ps, Traits, Gname, Seen, Tvs, Trs, Eps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Tvs), lists:reverse(Trs), lists:reverse(Eps)]));
        false ->
            P = al_car(Ps),
            Ctx = ("constrained generic " ++ al_str(Gname)),
            case (is_atom(P) andalso al_truthy(xan_sym_bang_p(P))) of
                true -> case (not al_truthy(xan_eff_var_p(P))) of
                    true -> xan_err_cat("Invalid effect parameter in ", Ctx);
                    false -> case maps:is_key(xan_t9c_lc(P), Seen) of
                        true -> xan_err_cat("Duplicate effect parameter in ", Ctx);
                        false -> xan_t9c_parse_ghdr(
                            al_cdr(Ps),
                            Traits,
                            Gname,
                            al_put(Seen, xan_t9c_lc(P), true),
                            Tvs,
                            Trs,
                            al_cons(P, Eps)
                        )
                    end
                end;
                false -> case is_atom(P) of
                    true -> xan_err_cat("Every value type parameter must carry a trait constraint in ", Ctx);
                    false -> case (not ((is_list(P) andalso P =/= []) andalso
                        al_truthy(xan_proper_list_p(P)) andalso
                        (xan_proper_list_len(P) >= 2) andalso
                        is_atom(al_car(P)))) of
                        true -> xan_err_cat("Malformed type parameter constraint in ", Ctx);
                        false -> case (al_null(al_car(P)) orelse
                            (al_car(P) =:= true) orelse
                            al_truthy(xan_sym_bang_p(al_car(P))) orelse
                            al_truthy(xan_has_slash_p(al_str(al_car(P)))) orelse
                            al_truthy(xan_builtin_type_name_p(xan_t9c_lc(al_car(P))))) of
                            true -> xan_err_cat("Invalid constrained type parameter in ", Ctx);
                            false -> case maps:is_key(xan_t9c_lc(al_car(P)), Seen) of
                                true -> xan_err_cat("Duplicate type parameter in ", Ctx);
                                false -> xan_let_ok(
                                    (bnds(xan_t9c_parse_bounds_closed(al_cdr(P), Traits, Ctx)))(),
                                    xan_t9c_parse_ghdr(
                                        al_cdr(Ps),
                                        Traits,
                                        Gname,
                                        al_put(Seen, xan_t9c_lc(al_car(P)), true),
                                        al_cons(al_car(P), Tvs),
                                        al_cons(bnds, Trs),
                                        Eps
                                    )
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Validate a constrained generic def and return its (vec head name tyvars traits eparams params tail) record.
xan_t9c_parse_generic(F, Traits) ->
    Hdr = al_car(al_cdr(F)),
    Gname = xan_t9c_hdr_name(Hdr),
    Ps = al_nth(2, F),
    case ((Gname =:= nil orelse Gname =:= []) orelse
        (Gname =:= true) orelse
        al_truthy(xan_has_slash_p(al_str(Gname)))) of
        true -> al_cons(nil, "Invalid constrained generic function name");
        false -> case al_truthy(xan_t9c_reserved_name_p(Gname)) of
            true -> xan_err_cat("A constrained generic may not redefine a builtin or special name: ", al_str(Gname));
            false -> case (not al_truthy(xan_proper_list_p(Ps))) of
                true -> xan_err_cat("Malformed parameter list in constrained generic ", al_str(Gname));
                false -> case al_truthy(xan_t9c_rest_param_p(Ps)) of
                    true -> xan_err_cat("&rest is not supported in constrained generic ", al_str(Gname));
                    false -> xan_let_ok(
                        (hv(xan_t9c_parse_ghdr(al_cdr(Hdr), Traits, Gname, #{}, nil, nil, nil)))(),
                        al_cons(true, al_vec([al_car(F), Gname, al_at(hv, 0), al_at(hv, 1), al_at(hv, 2), Ps, al_cdr(al_cdr(al_cdr(F)))]))
                    )
                end
            end
        end
    end.

%% Unwrap an inline refined scalar return type `(T pred)` to `T` only when `T` is a modelled type or a
%% type variable in `tvs`, so parameterized types such as `(vec (or i64 str))` are never misread as refinements.
xan_t9c_ret_ref_p(Rt, Tvs, Mts) ->
    case (is_list(Rt) andalso Rt =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(Rt)) of
                true ->
                    case (xan_proper_list_len(Rt) =:= 2) of
                        true ->
                            case is_atom(al_car(Rt)) of
                                true ->
                                    case al_pairp(al_car(al_cdr(Rt))) of
                                        true ->
                                            case xan_t9c_modeled_type_p(al_car(Rt), Mts) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case (not (Tvs =:= nil orelse Tvs =:= [])) of
                                                        true ->
                                                            xan_t9c_member_lc_p(al_car(Rt), Tvs);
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
    end.

%% Unwrap an inline refined scalar return type `(T pred)` to its base symbol `T`, leaving other shapes untouched.
xan_t9c_ret_base(Rt, Tvs, Mts) ->
    case al_truthy(xan_t9c_ret_ref_p(Rt, Tvs, Mts)) of
        true -> al_car(Rt);
        false -> Rt
    end.

%% Declared return type of a plain def form, container types included, or nil when it declares none or is
%% itself parameterized: a parametric def is typed from its signature record, never from an open return type.
xan_t9c_def_ret(F, Mts) ->
    Tail = al_cdr(al_cdr(al_cdr(F))),
    case ((is_list(Tail) andalso Tail =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Tail))) andalso
        al_pairp(al_cdr(Tail)) andalso
        is_atom(al_car(al_cdr(F)))) of
        true ->
            Base = xan_t9c_ret_base(al_car(al_cdr(Tail)), nil, Mts),
            case al_truthy(xan_t9c_type_expr_p(Base)) of
                true -> Base;
                false -> nil
            end;
        false -> nil
    end.

%% A struct field spec must be a typed (name type) pair before its operator names can be derived.
xan_t9c_fieldspecs_ok_p(Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case (not (is_list(Es) andalso Es =/= [])) of
            true -> nil;
            false -> case (not (al_pairp(al_car(Es)) andalso
                al_truthy(xan_proper_list_p(al_car(Es))) andalso
                (xan_proper_list_len(al_car(Es)) >= 2) andalso
                is_atom(al_car(al_car(Es))))) of
                true -> nil;
                false -> xan_t9c_fieldspecs_ok_p(al_cdr(Es))
            end
        end
    end.

%% Accessor names a data variant's fields introduce.
xan_t9c_var_field_names(Vlc, Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            xan_t9c_var_field_names(
                Vlc,
                al_cdr(Fs),
                al_cons(al_sym((Vlc ++ "-" ++ xan_t9c_lc(al_car(al_car(Fs))))), Acc)
            )
    end.

%% Every call head a data declaration introduces: variant constructors, their predicates, and their accessors.
%% An unrecognized variant shape fails the whole program closed rather than leaving a capturable name.
xan_t9c_data_names(Vars, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(true, Acc);
        false -> case (is_atom(al_car(Vars)) andalso (not al_null(al_car(Vars)))) of
            true -> xan_t9c_data_names(
                al_cdr(Vars),
                [al_sym((xan_t9c_lc(al_car(Vars)) ++ "-p")) | al_cons(al_car(Vars), Acc)]
            );
            false -> case (al_pairp(al_car(Vars)) andalso
                al_truthy(xan_proper_list_p(al_car(Vars))) andalso
                is_atom(al_car(al_car(Vars))) andalso
                al_truthy(xan_t9c_fieldspecs_ok_p(al_cdr(al_car(Vars))))) of
                true -> Vlc = xan_t9c_lc(al_car(al_car(Vars))),
                xan_t9c_data_names(
                    al_cdr(Vars),
                    xan_t9c_var_field_names(
                        Vlc,
                        al_cdr(al_car(Vars)),
                        [al_sym((Vlc ++ "-p")) | al_cons(al_car(al_car(Vars)), Acc)]
                    )
                );
                false -> al_cons(nil, "Unsupported data variant shape in a program that declares traits")
            end
        end
    end.

%% Every call head a top-level declaration introduces, so no trait method or generic can capture one.
%% Declaration shapes this check cannot read fail closed: silence here would hand the rewriter a free name.
xan_t9c_decl_names(F) ->
    Hd = al_car(F),
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    Nm = xan_t9c_hdr_name(Hdr),
    Rest = case al_pairp(al_cdr(F)) of
        true -> al_cdr(al_cdr(F));
        false -> nil
    end,
    case (Nm =:= nil orelse Nm =:= []) of
        true -> [true];
        false -> case (Hd =:= data) of
            true -> xan_t9c_data_names(Rest, [Nm, al_sym((xan_t9c_lc(Nm) ++ "-p"))]);
            false -> case ((Hd =:= struct) orelse (Hd =:= defstruct)) of
                true -> case al_truthy(xan_t9c_fieldspecs_ok_p(Rest)) of
                    true -> [true | al_cons(Nm, xan_struct_op_syms(Nm, Rest))];
                    false -> al_cons(nil, "Unsupported struct field shape in a program that declares traits")
                end;
                false -> [true | [Nm]]
            end
        end
    end.

%% Names a module body contributes to the top level once it is flattened or imported unqualified.
xan_t9c_module_names(Body, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> al_cons(true, Acc);
        false ->
            F = al_car(Body),
            case (not ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                is_atom(al_car(F)))) of
                true -> xan_t9c_module_names(al_cdr(Body), Acc);
                false -> case ((al_car(F) =:= export) orelse (al_car(F) =:= 'export-c')) of
                    true -> xan_t9c_module_names(al_cdr(Body), xan_rev_append(al_cdr(F), Acc));
                    false -> case (al_truthy(xan_def_head_p(al_car(F))) orelse
                        (al_car(F) =:= struct) orelse
                        (al_car(F) =:= defstruct) orelse
                        (al_car(F) =:= data) orelse
                        (al_car(F) =:= type) orelse
                        (al_car(F) =:= 'extern-c')) of
                        true -> xan_let_ok(
                            (ns(xan_t9c_decl_names(F)))(),
                            xan_t9c_module_names(al_cdr(Body), xan_rev_append(ns, Acc))
                        );
                        false -> xan_t9c_module_names(al_cdr(Body), Acc)
                    end
                end
            end
    end.

%% Record declaration-introduced names in the clash table with no return type, so they only ever fail closed.
xan_t9c_add_decl_names(Syms, Defret) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Defret;
        false ->
            xan_t9c_add_decl_names(
                al_cdr(Syms),
                case is_atom(al_car(Syms)) of
                    true -> al_put(Defret, xan_t9c_lc(al_car(Syms)), [nil]);
                    false -> Defret
                end
            )
    end.

%% Collect every trait, impl, constrained generic, and plain def return type in one pass over the top level.
xan_t9c_collect_loop(Forms, Traits, Mmap, Implset, Implmeth, Impltypes, Gmap, Defret, Smap, Mts) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, al_vec([Traits, Mmap, Implset, Implmeth, Impltypes, Gmap, Defret, Smap]));
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                is_atom(al_car(F)))) of
                true -> xan_t9c_collect_loop(
                    al_cdr(Forms),
                    Traits,
                    Mmap,
                    Implset,
                    Implmeth,
                    Impltypes,
                    Gmap,
                    Defret,
                    Smap,
                    Mts
                );
                false -> case (al_car(F) =:= trait) of
                    true -> xan_let_ok(
                        (tr(xan_t9c_add_trait(F, Traits, Mmap, Mts)))(),
                        xan_t9c_collect_loop(
                            al_cdr(Forms),
                            al_car(tr),
                            al_cdr(tr),
                            Implset,
                            Implmeth,
                            Impltypes,
                            Gmap,
                            Defret,
                            Smap,
                            Mts
                        )
                    );
                    false -> case ((al_car(F) =:= impl) andalso al_truthy(xan_t9c_pimpl_form_p(F))) of
                        true -> xan_t9c_collect_loop(
                            al_cdr(Forms),
                            Traits,
                            Mmap,
                            Implset,
                            Implmeth,
                            Impltypes,
                            Gmap,
                            Defret,
                            Smap,
                            Mts
                        );
                        false -> case (al_car(F) =:= impl) of
                            true -> xan_let_ok(
                                (ir(xan_t9c_add_impl(F, Traits, Implset, Implmeth, Impltypes, Mts)))(),
                                xan_t9c_collect_loop(
                                    al_cdr(Forms),
                                    Traits,
                                    Mmap,
                                    al_at(ir, 0),
                                    al_at(ir, 1),
                                    al_at(ir, 2),
                                    Gmap,
                                    Defret,
                                    Smap,
                                    Mts
                                )
                            );
                            false -> case ((al_car(F) =:= struct) orelse
                                (al_car(F) =:= defstruct) orelse
                                (al_car(F) =:= data) orelse
                                (al_car(F) =:= type) orelse
                                (al_car(F) =:= 'extern-c') orelse
                                (al_car(F) =:= export) orelse
                                (al_car(F) =:= 'export-c') orelse
                                (al_car(F) =:= import)) of
                                true -> xan_let_ok(
                                    (ns(
                                        case ((al_car(F) =:= export) orelse (al_car(F) =:= 'export-c')) of
                                            true -> al_cons(true, al_cdr(F));
                                            false -> xan_t9c_decl_names(F)
                                        end
                                    ))(),
                                    xan_t9c_collect_loop(
                                        al_cdr(Forms),
                                        Traits,
                                        Mmap,
                                        Implset,
                                        Implmeth,
                                        Impltypes,
                                        Gmap,
                                        xan_t9c_add_decl_names(ns, Defret),
                                        Smap,
                                        Mts
                                    )
                                );
                                false -> case (al_car(F) =:= module) of
                                    true -> xan_let_ok(
                                        (ns(xan_t9c_module_names(al_cdr(al_cdr(F)), nil)))(),
                                        xan_t9c_collect_loop(
                                            al_cdr(Forms),
                                            Traits,
                                            Mmap,
                                            Implset,
                                            Implmeth,
                                            Impltypes,
                                            Gmap,
                                            xan_t9c_add_decl_names(al_cons(xan_t9c_hdr_name(al_car(al_cdr(F))), ns), Defret),
                                            Smap,
                                            Mts
                                        )
                                    );
                                    false -> case (al_truthy(xan_def_head_p(al_car(F))) andalso
                                        (xan_proper_list_len(F) >= 4) andalso
                                        al_truthy(xan_t9c_constrained_hdr_p(al_car(al_cdr(F))))) of
                                        true -> xan_let_ok(
                                            (g(xan_t9c_parse_generic(F, Traits)))(),
                                            case maps:is_key(xan_t9c_lc(al_at(g, 1)), Gmap) of
                                                true -> xan_err_cat("Duplicate constrained generic: ", al_str(al_at(g, 1)));
                                                false ->
                                                    xan_t9c_collect_loop(
                                                        al_cdr(Forms),
                                                        Traits,
                                                        Mmap,
                                                        Implset,
                                                        Implmeth,
                                                        Impltypes,
                                                        al_put(Gmap, xan_t9c_lc(al_at(g, 1)), g),
                                                        Defret,
                                                        Smap,
                                                        Mts
                                                    )
                                            end
                                        );
                                        false -> case (al_truthy(xan_def_head_p(al_car(F))) andalso
                                            (xan_proper_list_len(F) >= 4) andalso
                                            (not al_null(xan_t9c_hdr_name(al_car(al_cdr(F)))))) of
                                            true -> xan_t9c_collect_loop(
                                                al_cdr(Forms),
                                                Traits,
                                                Mmap,
                                                Implset,
                                                Implmeth,
                                                Impltypes,
                                                Gmap,
                                                al_put(Defret, xan_t9c_lc(xan_t9c_hdr_name(al_car(al_cdr(F)))), xan_t9c_def_ret(F, Mts)),
                                                xan_t9c_add_sig(F, Smap, Mts),
                                                Mts
                                            );
                                            false -> xan_t9c_collect_loop(
                                                al_cdr(Forms),
                                                Traits,
                                                Mmap,
                                                Implset,
                                                Implmeth,
                                                Impltypes,
                                                Gmap,
                                                Defret,
                                                Smap,
                                                Mts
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

%% Collect and validate every parameterized impl template of a program, in declaration order.
xan_t9c_collect_pimpls(Forms, Traits, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                is_atom(al_car(F)) andalso
                (al_car(F) =:= impl) andalso
                al_truthy(xan_t9c_pimpl_form_p(F)))) of
                true -> xan_t9c_collect_pimpls(al_cdr(Forms), Traits, Acc);
                false ->
                    xan_let_ok(
                        (pi(xan_t9c_parse_pimpl(F, Traits)))(),
                        xan_t9c_collect_pimpls(al_cdr(Forms), Traits, al_cons(pi, Acc))
                    )
            end
    end.

%% Emit the lowered functions of every impl the monomorphization fixpoint generated, in the order it built
%% them, so an instance of a parameterized impl is verified exactly like a hand-written one.
xan_t9c_emit_geninsts(Pairs, Gt, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Trlc = al_car(al_car(Pairs)),
            Tylc = al_cdr(al_car(Pairs)),
            Trec = maps:get(Trlc, xan_t9c_gt_traits(Gt), nil),
            xan_let_ok(
                (ds(xan_t9c_emit_impl(al_at(Trec, 2), Trlc, Tylc, xan_t9c_gt_implmeth(Gt), Gt, nil)))(),
                xan_t9c_emit_geninsts(al_cdr(Pairs), Gt, xan_rev_append(ds, Acc))
            )
    end.

%% Type variables of a plain parametric def header, effect variables excluded; nil when the header holds a
%% shape this pass does not read, which leaves the definition without a signature and its calls untyped.
xan_t9c_hdr_tvs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (not al_truthy(xan_name_sym_p(al_car(Xs)))) of
                true -> nil;
                false -> case al_truthy(xan_sym_bang_p(al_car(Xs))) of
                    true -> xan_t9c_hdr_tvs(al_cdr(Xs), Acc);
                    false -> xan_t9c_hdr_tvs(al_cdr(Xs), al_cons(al_car(Xs), Acc))
                end
            end
        end
    end.

%% Index one plain parametric def's signature, so a call through it types its result from the call site:
%% `(singletons xs nil)` on a `(list i64)` yields `(list (list i64))`, the receiver its caller dispatches on.
xan_t9c_add_sig(F, Smap, Mts) ->
    Hdr = al_car(al_cdr(F)),
    Nm = xan_t9c_hdr_name(Hdr),
    Tvs = case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xan_proper_list_p(Hdr))) of
        true -> xan_t9c_hdr_tvs(al_cdr(Hdr), nil);
        false -> nil
    end,
    Ps = al_nth(2, F),
    Tail = al_cdr(al_cdr(al_cdr(F))),
    Rt = case ((is_list(Tail) andalso Tail =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Tail))) andalso
        al_pairp(al_cdr(Tail))) of
        true -> xan_t9c_ret_base(al_car(al_cdr(Tail)), Tvs, Mts);
        false -> nil
    end,
    case ((Nm =:= nil orelse Nm =:= []) orelse
        (Tvs =:= nil orelse Tvs =:= []) orelse
        (Rt =:= nil orelse Rt =:= []) orelse
        (not al_truthy(xan_proper_list_p(Ps))) orelse
        (not al_truthy(xan_t9c_type_expr_p(Rt)))) of
        true -> Smap;
        false -> al_put(Smap, xan_t9c_lc(Nm), al_vec([Tvs, Ps, Rt]))
    end.

%% Refuse a trait method or generic whose name is also an ordinary definition, which would make a call ambiguous.
xan_t9c_check_name_clashes(Keys, Other, What) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> [true];
        false -> case maps:is_key(al_car(Keys), Other) of
            true -> xan_err_cat((What ++ " name collides with another definition: "), al_car(Keys));
            false -> xan_t9c_check_name_clashes(al_cdr(Keys), Other, What)
        end
    end.

%% Prefix one concrete type onto every tuple of the remaining constraints.
xan_t9c_tuple_cons(Ty, Rest, Acc) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> Acc;
        false -> xan_t9c_tuple_cons(Ty, al_cdr(Rest), al_cons(al_cons(Ty, al_car(Rest)), Acc))
    end.

%% Join one constraint's impl types with the tuples of the remaining constraints.
xan_t9c_tuple_join(Tys, Rest, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_t9c_tuple_join(al_cdr(Tys), Rest, xan_t9c_tuple_cons(al_car(Tys), Rest, Acc))
    end.

%% Filter a candidate concrete type list to those that also appear in `other`, preserving order.
xan_t9c_filter_types(Tys, Other, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xan_t9c_ty_mem_p(al_car(Tys), Other)) of
            true -> xan_t9c_filter_types(al_cdr(Tys), Other, al_cons(al_car(Tys), Acc));
            false -> xan_t9c_filter_types(al_cdr(Tys), Other, Acc)
        end
    end.

%% Concrete types implementing every trait in `tr-list`, in declaration order of the first trait.
xan_t9c_intersect_types_loop(Trs, Impltypes, Cur) ->
    case ((Trs =:= nil orelse Trs =:= []) orelse (Cur =:= nil orelse Cur =:= [])) of
        true -> Cur;
        false ->
            xan_t9c_intersect_types_loop(
                al_cdr(Trs),
                Impltypes,
                xan_t9c_filter_types(Cur, al_map_get_or(Impltypes, al_car(Trs), nil), nil)
            )
    end.

%% Concrete types satisfying all trait bounds of one constrained type parameter.
xan_t9c_intersect_types(TrList, Impltypes) ->
    case (TrList =:= nil orelse TrList =:= []) of
        true -> nil;
        false ->
            xan_t9c_intersect_types_loop(
                al_cdr(TrList),
                Impltypes,
                al_map_get_or(Impltypes, al_car(TrList), nil)
            )
    end.

%% Cartesian product of the impl types satisfying each constraint: the exact set of instances that must be verified.
xan_t9c_tuples(Trs, Impltypes) ->
    case (Trs =:= nil orelse Trs =:= []) of
        true -> [nil];
        false ->
            xan_t9c_tuple_join(
                xan_t9c_intersect_types(al_car(Trs), Impltypes),
                xan_t9c_tuples(al_cdr(Trs), Impltypes),
                nil
            )
    end.

%% Every constraint set of a generic needs at least one concrete type implementing all its traits.
xan_t9c_check_constraints(Trs, Impltypes, Gname) ->
    case (Trs =:= nil orelse Trs =:= []) of
        true -> [true];
        false -> case al_null(xan_t9c_intersect_types(al_car(Trs), Impltypes)) of
            true -> xan_err_cat(
                "Missing impl for trait constraint ",
                (al_car(al_car(Trs)) ++ (" of " ++ al_str(Gname)))
            );
            false -> xan_t9c_check_constraints(al_cdr(Trs), Impltypes, Gname)
        end
    end.

%% Bind a generic's type variables to one concrete tuple for substitution.
xan_t9c_bind_tymap(Tvs, Tys, Acc) ->
    case ((Tvs =:= nil orelse Tvs =:= []) orelse (Tys =:= nil orelse Tys =:= [])) of
        true -> Acc;
        false -> xan_t9c_bind_tymap(al_cdr(Tvs), al_cdr(Tys), al_put(Acc, xan_t9c_lc(al_car(Tvs)), al_car(Tys)))
    end.

%% Substitute concrete types for type variables inside one type expression.
xan_t9c_subst_ty(Ty, Tymap) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> al_map_get_or(Tymap, xan_t9c_lc(Ty), Ty);
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xan_proper_list_p(Ty))) of
            true -> xan_t9c_subst_ty_list(Ty, Tymap, nil);
            false -> Ty
        end
    end.

%% Substitute inside each element of a compound type expression.
xan_t9c_subst_ty_list(Tys, Tymap, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_t9c_subst_ty_list(al_cdr(Tys), Tymap, al_cons(xan_t9c_subst_ty(al_car(Tys), Tymap), Acc))
    end.

%% Substitute type variables in a typed or inline-refined parameter list, leaving parameter names untouched.
xan_t9c_subst_params(Ps, Tymap, Acc, Mts) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xan_t9c_subst_params(
                al_cdr(Ps),
                Tymap,
                al_cons(case ((is_list(P) andalso P =/= []) andalso
                    al_truthy(xan_proper_list_p(P)) andalso
                    (xan_proper_list_len(P) =:= 2) andalso
                    is_atom(al_car(P))) of
                    true -> [al_car(P), xan_t9c_subst_ty(al_nth(1, P), Tymap)];
                    false -> case ((is_list(P) andalso P =/= []) andalso
                        al_truthy(xan_proper_list_p(P)) andalso
                        (xan_proper_list_len(P) =:= 3) andalso
                        is_atom(al_car(P))) of
                        true -> [al_car(P), xan_t9c_subst_ty(al_nth(1, P), Tymap), xan_t9c_subst_body(al_nth(2, P), Tymap, Mts)];
                        false -> P
                    end
                end, Acc),
                Mts
            )
    end.

%% Substitute type variables in typed let binders, the only type positions a body can hold besides lambdas.
xan_t9c_subst_binds(Bs, Tymap, Acc, Mts) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bs),
            xan_t9c_subst_binds(
                al_cdr(Bs),
                Tymap,
                al_cons(case ((is_list(B) andalso B =/= []) andalso
                    al_truthy(xan_proper_list_p(B)) andalso
                    (xan_proper_list_len(B) =:= 2)) of
                    true ->
                        [
                            case (al_pairp(al_car(B)) andalso
                                al_truthy(xan_proper_list_p(al_car(B))) andalso
                                (xan_proper_list_len(al_car(B)) =:= 2) andalso
                                is_atom(al_car(al_car(B)))) of
                                true -> [al_car(al_car(B)), xan_t9c_subst_ty(al_nth(1, al_car(B)), Tymap)];
                                false -> al_car(B)
                            end,
                            xan_t9c_subst_body(al_nth(1, B), Tymap, Mts)
                        ];
                    false -> B
                end, Acc),
                Mts
            )
    end.

%% Substitute type variables in the type positions of a body expression, never touching value symbols so a
%% binder that happens to share a type variable's name keeps its meaning.
xan_t9c_subst_body(E, Tymap, Mts) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> E;
        false -> case (not al_truthy(xan_proper_list_p(E))) of
            true -> E;
            false -> case (not is_atom(al_car(E))) of
                true -> xan_t9c_subst_body_list(E, Tymap, nil, Mts);
                false -> case (al_car(E) =:= quote) of
                    true -> E;
                    false -> case (((al_car(E) =:= 'let') orelse (al_car(E) =:= 'let*') orelse (al_car(E) =:= 'par-let')) andalso
                        (xan_proper_list_len(E) >= 3) andalso
                        al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                        true -> [al_car(E) | al_cons(xan_t9c_subst_binds(al_car(al_cdr(E)), Tymap, nil, Mts), xan_t9c_subst_body_list(al_cdr(al_cdr(E)), Tymap, nil, Mts))];
                        false -> case (((al_car(E) =:= bind) orelse (al_car(E) =:= 'mv-let')) andalso
                            (xan_proper_list_len(E) >= 4) andalso
                            al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                            true -> [al_car(E) | [xan_t9c_subst_params(al_car(al_cdr(E)), Tymap, nil, Mts) | al_cons(xan_t9c_subst_body(al_nth(2, E), Tymap, Mts), xan_t9c_subst_body_list(al_cdr(al_cdr(al_cdr(E))), Tymap, nil, Mts))]];
                            false -> case ((al_car(E) =:= lambda) andalso
                                (xan_proper_list_len(E) >= 3) andalso
                                al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                                true -> [al_car(E) | al_cons(xan_t9c_subst_params(al_car(al_cdr(E)), Tymap, nil, Mts), xan_t9c_subst_tail(al_cdr(al_cdr(E)), Tymap, nil, Mts))];
                                false -> xan_t9c_subst_body_list(E, Tymap, nil, Mts)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Substitute inside each element of a body form list.
xan_t9c_subst_body_list(Es, Tymap, Acc, Mts) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_t9c_subst_body_list(
                al_cdr(Es),
                Tymap,
                al_cons(xan_t9c_subst_body(al_car(Es), Tymap, Mts), Acc),
                Mts
            )
    end.

%% Substitute type variables across a def tail, covering plain and refined return types and body type positions.
xan_t9c_subst_tail(Tail, Tymap, Tvs, Mts) ->
    case ((is_list(Tail) andalso Tail =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Tail))) andalso
        al_pairp(al_cdr(Tail))) of
        true ->
            Rt = al_car(al_cdr(Tail)),
            [al_car(Tail) | al_cons(case al_truthy(xan_t9c_ret_ref_p(Rt, Tvs, Mts)) of
    true -> [xan_t9c_subst_ty(al_car(Rt), Tymap), xan_t9c_subst_body(al_car(al_cdr(Rt)), Tymap, Mts)];
    false -> xan_t9c_subst_ty(Rt, Tymap)
end, xan_t9c_subst_body_list(al_cdr(al_cdr(Tail)), Tymap, nil, Mts))];
        false -> xan_t9c_subst_body_list(Tail, Tymap, nil, Mts)
    end.

%% Declared return base type of a constrained generic, before substitution.
xan_t9c_gret(G, Mts) ->
    Tail = al_at(G, 6),
    case ((is_list(Tail) andalso Tail =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Tail))) andalso
        al_pairp(al_cdr(Tail))) of
        true -> xan_t9c_ret_base(al_car(al_cdr(Tail)), al_at(G, 2), Mts);
        false -> nil
    end.

%% Total builtin predicates whose result is a boolean, keeping common receivers inferable. `and`/`or` are
%% deliberately absent: they return their last operand, not a boolean, so inferring bool from them is unsound.
xan_t9c_bool_op_p(S) ->
    ((S =:= "not") orelse
        (S =:= "null") orelse
        (S =:= "=") orelse
        (S =:= "<") orelse
        (S =:= ">") orelse
        (S =:= "<=") orelse
        (S =:= ">=") orelse
        (S =:= "fx=") orelse
        (S =:= "fx<") orelse
        (S =:= "fx>") orelse
        (S =:= "fx<=") orelse
        (S =:= "fx>=") orelse
        (S =:= "equal") orelse
        (S =:= "eq")).

%% Total builtin operators whose result is an exact integer.
xan_t9c_int_op_p(S) ->
    ((S =:= "fx+") orelse
        (S =:= "fx-") orelse
        (S =:= "fx*") orelse
        (S =:= "fxand") orelse
        (S =:= "fxor") orelse
        (S =:= "fxxor") orelse
        (S =:= "fxshl") orelse
        (S =:= "fxshr") orelse
        (S =:= "len") orelse
        (S =:= "string-length") orelse
        (S =:= "char-code")).

%% Total builtin operators whose result is a string.
xan_t9c_str_op_p(S) ->
    ((S =:= "cat") orelse (S =:= "str") orelse (S =:= "string-append")).

%% Membership test over a list of type variables by canonical name.
xan_t9c_member_lc_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (xan_t9c_lc(X) =:= xan_t9c_lc(al_car(Xs))) of
            true -> true;
            false -> xan_t9c_member_lc_p(X, al_cdr(Xs))
        end
    end.

%% Exact integer arithmetic is i64-typed only when every operand is already known to be an integer, so a float
%% or unknown operand never selects an impl.
xan_t9c_ring_op_p(S) ->
    ((S =:= "+") orelse (S =:= "-") orelse (S =:= "*")).

%% True when every argument expression statically types as i64 (an empty list counts), so a ring op stays i64.
xan_t9c_all_i64_p(Args, Env, Gt) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case (not (is_list(Args) andalso Args =/= [])) of
            true -> nil;
            false -> Ty = xan_t9c_typeof(al_car(Args), Env, Gt),
            case (not (Ty =:= nil orelse Ty =:= [])) of
                true ->
                    case (xan_t9c_lc(Ty) =:= "i64") of
                        true ->
                            xan_t9c_all_i64_p(al_cdr(Args), Env, Gt);
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Static type of an expression restricted to the modelled types an impl may be selected on; a container or
%% unknown type leaves the receiver unresolved, which fails the trait call closed.
xan_t9c_typeof(E, Env, Gt) ->
    Ty = xan_t9c_ftypeof(E, Env, Gt),
    case al_truthy(xan_t9c_env_type_p(Ty, xan_t9c_gt_mts(Gt))) of
        true -> Ty;
        false -> nil
    end.

%% Full static type of an expression, container types included: what `car`, `cdr`, `at` and `vec-ref` read
%% back out of a `(list T)`, `(vec T)`, `(vec T N)` or `(pair A B)`, and what solves a generic's type
%% arguments. Anything unknown stays nil, so every consumer of a type still fails closed.
xan_t9c_ftypeof(E, Env, Gt) ->
    case is_number(E) of
        true -> case al_truthy(xan_bigint_lit_p(E)) of
            true -> int;
            false -> i64
        end;
        false -> case is_list(E) of
            true -> str;
            false -> case (E =:= true) of
                true -> bool;
                false -> case (E =:= nil orelse E =:= []) of
                    true -> nil;
                    false -> case is_atom(E) of
                        true -> al_map_get_or(Env, xan_t9c_lc(E), nil);
                        false -> case (not (is_list(E) andalso E =/= [])) of
                            true -> nil;
                            false -> case (not al_truthy(xan_proper_list_p(E))) of
                                true -> nil;
                                false -> case (not is_atom(al_car(E))) of
                                    true -> nil;
                                    false -> xan_t9c_ftypeof_call(E, Env, Gt)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Homogeneous list literals supply the element type for a generic parameter `(list T)`.
xan_t9c_list_elements(Xs, Ty, Env, Gt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [list, Ty];
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (not (Ty =:= xan_t9c_ftypeof(al_car(Xs), Env, Gt))) of
                true -> nil;
                false -> xan_t9c_list_elements(al_cdr(Xs), Ty, Env, Gt)
            end
        end
    end.

%% Return type of a call: trait methods and generics resolve through their records, known functions through their
%% declared return type or signature, container reads through their receiver, and total builtins through a table.
xan_t9c_ftypeof_call(E, Env, Gt) ->
    Hd = al_car(E),
    Hlc = xan_t9c_lc(al_car(E)),
    case maps:is_key(Hlc, xan_t9c_gt_mmap(Gt)) of
        true -> Trec = maps:get(maps:get(Hlc, xan_t9c_gt_mmap(Gt), nil), xan_t9c_gt_traits(Gt), nil),
        Mrec = xan_t9c_find_method(al_at(Trec, 2), Hlc),
        case (Mrec =:= nil orelse Mrec =:= []) of
            true -> nil;
            false -> case (not (xan_t9c_lc(al_at(Mrec, 2)) =:= xan_t9c_lc(al_at(Trec, 1)))) of
                true -> al_at(Mrec, 2);
                false -> case (not al_pairp(al_cdr(E))) of
                    true -> nil;
                    false -> xan_t9c_typeof(al_car(al_cdr(E)), Env, Gt)
                end
            end
        end;
        false -> case maps:is_key(Hlc, xan_t9c_gt_gmap(Gt)) of
            true -> G = maps:get(Hlc, xan_t9c_gt_gmap(Gt), nil),
            Sol = xan_t9c_solve(G, al_cdr(E), Env, Gt),
            case al_null(al_car(Sol)) of
                true -> nil;
                false ->
                    Rt = xan_t9c_subst_ty(
                        xan_t9c_gret(G, xan_t9c_gt_mts(Gt)),
                        xan_t9c_bind_tymap(al_at(G, 2), al_cdr(Sol), #{})
                    ),
                    case al_truthy(xan_t9c_type_expr_p(Rt)) of
                        true -> Rt;
                        false -> nil
                    end
            end;
            false -> case maps:is_key(Hlc, xan_t9c_gt_smap(Gt)) of
                true -> xan_t9c_sig_ret(maps:get(Hlc, xan_t9c_gt_smap(Gt), nil), al_cdr(E), Env, Gt);
                false -> case maps:is_key(Hlc, xan_t9c_gt_rmap(Gt)) of
                    true -> maps:get(Hlc, xan_t9c_gt_rmap(Gt), nil);
                    false -> case ((Hd =:= list) andalso al_pairp(al_cdr(E))) of
                        true -> Ty = xan_t9c_ftypeof(al_car(al_cdr(E)), Env, Gt),
                        case al_truthy(Ty) of
                            true -> xan_t9c_list_elements(al_cdr(al_cdr(E)), Ty, Env, Gt);
                            false -> nil
                        end;
                        false -> case al_truthy(xan_t9c_bool_op_p(Hlc)) of
                            true -> bool;
                            false -> case al_truthy(xan_t9c_int_op_p(Hlc)) of
                                true -> i64;
                                false -> case al_truthy(xan_t9c_str_op_p(Hlc)) of
                                    true -> str;
                                    false -> case (al_truthy(xan_t9c_ring_op_p(Hlc)) andalso
                                        al_pairp(al_cdr(E)) andalso
                                        al_truthy(xan_t9c_all_i64_p(al_cdr(E), Env, Gt))) of
                                        true -> i64;
                                        false -> case ((xan_proper_list_len(E) =:= 2) andalso ((Hlc =:= "car") orelse (Hlc =:= "cdr"))) of
                                            true -> Rty = xan_t9c_ftypeof(al_car(al_cdr(E)), Env, Gt),
                                            case (Hlc =:= "car") of
                                                true -> xan_t9c_car_ty(Rty);
                                                false -> xan_t9c_cdr_ty(Rty)
                                            end;
                                            false -> case ((xan_proper_list_len(E) =:= 3) andalso ((Hlc =:= "at") orelse (Hlc =:= "vec-ref"))) of
                                                true -> xan_t9c_vec_elem_ty(xan_t9c_ftypeof(al_car(al_cdr(E)), Env, Gt));
                                                false -> case ((Hd =:= 'if') andalso (xan_proper_list_len(E) =:= 4)) of
                                                    true -> A = xan_t9c_ftypeof(al_nth(2, E), Env, Gt),
                                                    B = xan_t9c_ftypeof(al_nth(3, E), Env, Gt),
                                                    case ((not (A =:= nil orelse A =:= [])) andalso
                                                        (not (B =:= nil orelse B =:= [])) andalso
                                                        (xan_t9c_lc(A) =:= xan_t9c_lc(B))) of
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
        end
    end.

%% Result type of a call to a plain parametric def: its declared return type with every type parameter the
%% argument types solve substituted in, or nil while one stays open, exactly as the compiler's `xa-tr-inst-ret`.
xan_t9c_sig_ret(Sig, Args, Env, Gt) ->
    case (not (xan_proper_list_len(Args) =:= xan_proper_list_len(al_at(Sig, 1)))) of
        true -> nil;
        false ->
            U = xan_t9c_unify_params(al_at(Sig, 1), Args, al_at(Sig, 0), #{}, Env, Gt),
            case al_null(al_car(U)) of
                true -> nil;
                false ->
                    Rt = xan_t9c_subst_ty(al_at(Sig, 2), al_cdr(U)),
                    case (al_truthy(xan_t9c_type_expr_p(Rt)) andalso al_null(xan_t9c_ty_tvs(Rt, al_at(Sig, 0), nil))) of
                        true -> Rt;
                        false -> nil
                    end
            end
    end.

%% Lowercase names of the type variables of `tvs` a type expression mentions, so a constraint carried by a
%% container element is checked and an unsolved parameter is detected.
xan_t9c_ty_tvs(Ty, Tvs, Acc) ->
    case al_truthy(xan_name_sym_p(Ty)) of
        true -> case (al_truthy(xan_t9c_member_lc_p(Ty, Tvs)) andalso
            (not al_truthy(xan_type_member_p(xan_t9c_lc(Ty), Acc)))) of
            true -> al_cons(xan_t9c_lc(Ty), Acc);
            false -> Acc
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xan_proper_list_p(Ty))) of
            true -> xan_t9c_ty_tvs_list(Ty, Tvs, Acc);
            false -> Acc
        end
    end.

%% Component walk of `xan-t9c-ty-tvs`.
xan_t9c_ty_tvs_list(Xs, Tvs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xan_t9c_ty_tvs_list(al_cdr(Xs), Tvs, xan_t9c_ty_tvs(al_car(Xs), Tvs, Acc))
    end.

%% Bind type variables by matching one declared type against one inferred type, position by position, keeping
%% the first binding of each variable. Unknown components and shape mismatches bind nothing, so a type the
%% resolver cannot see through leaves its parameter unsolved and the call fails closed.
xan_t9c_unify_ty(Pty, Aty, Tvs, Bm) ->
    case (Aty =:= nil orelse Aty =:= []) of
        true -> al_cons(true, Bm);
        false -> case (is_atom(Pty) andalso
            (not (Pty =:= nil orelse Pty =:= [])) andalso
            al_truthy(xan_t9c_member_lc_p(Pty, Tvs))) of
            true -> Lc = xan_t9c_lc(Pty),
            case (maps:is_key(Lc, Bm) andalso
                (not (xan_t9c_ty_key(maps:get(Lc, Bm, nil)) =:= xan_t9c_ty_key(Aty)))) of
                true -> al_cons(nil, "Inconsistent type arguments at a parameter position");
                false -> case maps:is_key(Lc, Bm) of
                    true -> al_cons(true, Bm);
                    false -> al_cons(true, al_put(Bm, Lc, Aty))
                end
            end;
            false -> case is_atom(Pty) of
                true -> al_cons(true, Bm);
                false -> case ((is_list(Pty) andalso Pty =/= []) andalso
                    al_truthy(xan_proper_list_p(Pty)) andalso
                    (is_list(Aty) andalso Aty =/= []) andalso
                    al_truthy(xan_proper_list_p(Aty)) andalso
                    (xan_proper_list_len(Pty) =:= xan_proper_list_len(Aty)) andalso
                    is_atom(al_car(Pty)) andalso
                    is_atom(al_car(Aty)) andalso
                    (xan_t9c_lc(al_car(Pty)) =:= xan_t9c_lc(al_car(Aty)))) of
                    true -> xan_t9c_unify_ty_list(al_cdr(Pty), al_cdr(Aty), Tvs, Bm);
                    false -> al_cons(true, Bm)
                end
            end
        end
    end.

%% Component walk of `xan-t9c-unify-ty`.
xan_t9c_unify_ty_list(Ps, As, Tvs, Bm) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (As =:= nil orelse As =:= [])) of
        true -> al_cons(true, Bm);
        false ->
            xan_let_ok(
                (b1(xan_t9c_unify_ty(al_car(Ps), al_car(As), Tvs, Bm)))(),
                xan_t9c_unify_ty_list(al_cdr(Ps), al_cdr(As), Tvs, b1)
            )
    end.

%% Unify every declared parameter type of a signature with the inferred type of its argument.
xan_t9c_unify_params(Ps, Args, Tvs, Bm, Env, Gt) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> al_cons(true, Bm);
        false ->
            xan_let_ok(
                (b1(xan_t9c_unify_ty(xan_t9c_param_type(al_car(Ps)), xan_t9c_ftypeof(al_car(Args), Env, Gt), Tvs, Bm)))(),
                xan_t9c_unify_params(al_cdr(Ps), al_cdr(Args), Tvs, b1, Env, Gt)
            )
    end.

%% Extract the declared type from a typed `(name ty)` or inline-refined `(name ty pred)` parameter, or nil.
xan_t9c_param_type(P) ->
    case ((is_list(P) andalso P =/= []) andalso
        al_truthy(xan_proper_list_p(P)) andalso
        is_atom(al_car(P)) andalso
        al_truthy(begin
            N = xan_proper_list_len(P),
            ((N =:= 2) orelse (N =:= 3))
        end)) of
        true -> al_nth(1, P);
        false -> nil
    end.

%% Match declared parameter types against inferred argument types, binding each type variable consistently.
%% A parameter typed at a bare type variable must have an argument whose modelled type is known, exactly as
%% before; a parameter typed at a container of type variables is unified structurally, so `(xs (list a))`
%% solves `a` from a `(list i64)` argument and an unseen shape simply leaves the variable unsolved.
xan_t9c_solve_loop(Ps, Args, Env, Gt, Tvs, Bm, Gname) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> al_cons(true, Bm);
        false ->
            Pty = xan_t9c_param_type(al_car(Ps)),
            case (is_atom(Pty) andalso
                (not (Pty =:= nil orelse Pty =:= [])) andalso
                al_truthy(xan_t9c_member_lc_p(Pty, Tvs))) of
                true -> Tvlc = xan_t9c_lc(Pty),
                Aty = xan_t9c_typeof(al_car(Args), Env, Gt),
                case (Aty =:= nil orelse Aty =:= []) of
                    true -> xan_err_cat("Cannot infer the concrete type of an argument to constrained generic ", Gname);
                    false -> case (maps:is_key(Tvlc, Bm) andalso
                        (not (xan_t9c_ty_key(maps:get(Tvlc, Bm, nil)) =:= xan_t9c_ty_key(Aty)))) of
                        true -> xan_err_cat("Inconsistent type arguments for constrained generic ", Gname);
                        false -> xan_t9c_solve_loop(al_cdr(Ps), al_cdr(Args), Env, Gt, Tvs, al_put(Bm, Tvlc, Aty), Gname)
                    end
                end;
                false -> case al_null(xan_t9c_ty_tvs(Pty, Tvs, nil)) of
                    true -> xan_t9c_solve_loop(al_cdr(Ps), al_cdr(Args), Env, Gt, Tvs, Bm, Gname);
                    false -> U = xan_t9c_unify_ty(Pty, xan_t9c_ftypeof(al_car(Args), Env, Gt), Tvs, Bm),
                    case al_null(al_car(U)) of
                        true -> xan_err_cat("Inconsistent type arguments for constrained generic ", Gname);
                        false -> xan_t9c_solve_loop(al_cdr(Ps), al_cdr(Args), Env, Gt, Tvs, al_cdr(U), Gname)
                    end
                end
            end
    end.

%% True when `tylc` implements every trait in `tr-list`.
xan_t9c_has_all_impls(TrList, Tylc, Implset) ->
    case (TrList =:= nil orelse TrList =:= []) of
        true -> true;
        false -> case (not maps:is_key(xan_t9c_impl_key(al_car(TrList), Tylc), Implset)) of
            true -> nil;
            false -> xan_t9c_has_all_impls(al_cdr(TrList), Tylc, Implset)
        end
    end.

%% Order a solved binding into header order, checking every solution implements every trait bound on it.
xan_t9c_order_sol(Tvs, Trs, Bm, Gt, Gname, Acc) ->
    case (Tvs =:= nil orelse Tvs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not maps:is_key(xan_t9c_lc(al_car(Tvs)), Bm)) of
            true -> xan_err_cat("Unresolved type parameter in call to constrained generic ", Gname);
            false -> case (not al_truthy(xan_t9c_has_all_impls(
                al_car(Trs),
                xan_t9c_ty_key(maps:get(xan_t9c_lc(al_car(Tvs)), Bm, nil)),
                xan_t9c_gt_implset(Gt)
            ))) of
                true -> xan_err_cat("Missing impl for the type argument of constrained generic ", Gname);
                false -> xan_t9c_order_sol(
                    al_cdr(Tvs),
                    al_cdr(Trs),
                    Bm,
                    Gt,
                    Gname,
                    al_cons(maps:get(xan_t9c_lc(al_car(Tvs)), Bm, nil), Acc)
                )
            end
        end
    end.

%% Solve a constrained generic's type variables from the inferred argument types at one call site.
xan_t9c_solve(G, Args, Env, Gt) ->
    case (not (xan_proper_list_len(Args) =:= xan_proper_list_len(al_at(G, 5)))) of
        true -> xan_err_cat("Arity mismatch calling constrained generic ", al_str(al_at(G, 1)));
        false ->
            xan_let_ok(
                (bm(xan_t9c_solve_loop(al_at(G, 5), Args, Env, Gt, al_at(G, 2), #{}, al_str(al_at(G, 1)))))(),
                xan_t9c_order_sol(al_at(G, 2), al_at(G, 3), bm, Gt, al_str(al_at(G, 1)), nil)
            )
    end.

%% A map's annotation can solve a type argument without making a map a supported trait receiver.
xan_t9c_param_evidence_p(Ty, Mts) ->
    case xan_t9c_env_type_p(Ty, Mts) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (xan_t9c_ty_head(Ty) =:= "map") of
                true ->
                    case (xan_proper_list_len(Ty) =:= 3) of
                        true ->
                            case al_truthy(xan_t9c_env_type_p(al_nth(1, Ty), Mts)) of
                                true ->
                                    xan_t9c_env_type_p(al_nth(2, Ty), Mts);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Type environment of a typed or refined parameter list, holding the modelled types and the containers of
%% modelled types resolution can read an element back out of.
xan_t9c_param_env(Ps, Env, Mts) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Env;
        false ->
            P = al_car(Ps),
            Pty = xan_t9c_param_type(P),
            xan_t9c_param_env(
                al_cdr(Ps),
                case ((not (Pty =:= nil orelse Pty =:= [])) andalso al_truthy(xan_t9c_param_evidence_p(Pty, Mts))) of
                    true -> al_put(Env, xan_t9c_lc(al_car(P)), Pty);
                    false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                        true -> maps:remove(xan_t9c_lc(al_car(P)), Env);
                        false -> case is_atom(P) of
                            true -> maps:remove(xan_t9c_lc(P), Env);
                            false -> Env
                        end
                    end
                end,
                Mts
            )
    end.

%% Map each parameter whose declared type mentions type variables to those variables, so a trait or generic
%% call inside a generic body is checked against the constraints the header declares, element reads included:
%% a `(list a)` parameter carries `a` exactly as the compiler's template copy types `(car xs)` as `a`.
xan_t9c_param_tvenv(Ps, Tvs, Env) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Env;
        false ->
            P = al_car(Ps),
            Pty = xan_t9c_param_type(P),
            Ptvs = xan_t9c_ty_tvs(Pty, Tvs, nil),
            xan_t9c_param_tvenv(
                al_cdr(Ps),
                Tvs,
                case ((not (Ptvs =:= nil orelse Ptvs =:= [])) andalso
                    (is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P))) of
                    true -> al_put(Env, xan_t9c_lc(al_car(P)), Ptvs);
                    false -> Env
                end
            )
    end.

%% Constraint map of a generic header, pairing each type variable with the list of traits it must satisfy.
xan_t9c_cmap(Tvs, Trs, Acc) ->
    case ((Tvs =:= nil orelse Tvs =:= []) orelse (Trs =:= nil orelse Trs =:= [])) of
        true -> Acc;
        false -> xan_t9c_cmap(al_cdr(Tvs), al_cdr(Trs), al_put(Acc, xan_t9c_lc(al_car(Tvs)), al_car(Trs)))
    end.

%% Drop every parameter name from an environment so an inner binder is never read with an outer type.
xan_t9c_drop_params(Ps, Env) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Env;
        false ->
            P = al_car(Ps),
            xan_t9c_drop_params(
                al_cdr(Ps),
                case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> maps:remove(xan_t9c_lc(al_car(P)), Env);
                    false -> case is_atom(P) of
                        true -> maps:remove(xan_t9c_lc(P), Env);
                        false -> Env
                    end
                end
            )
    end.

%% Forget every symbol a match pattern may bind, so a shadowed binder is never given a stale type.
xan_t9c_drop_pat(Pat, Env) ->
    case (is_list(Pat) andalso Pat =/= []) of
        true -> xan_t9c_drop_pat(al_cdr(Pat), xan_t9c_drop_pat(al_car(Pat), Env));
        false -> case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= []))) of
            true -> maps:remove(xan_t9c_lc(Pat), Env);
            false -> Env
        end
    end.

%% Give every symbol a match pattern may bind the scrutinee's type-variable tags (or forget it when the scrutinee
%% carries none), so a value destructured out of a tagged scrutinee keeps every constraint the scrutinee carries.
xan_t9c_tag_pat(Pat, Tags, Env) ->
    case (Tags =:= nil orelse Tags =:= []) of
        true -> xan_t9c_drop_pat(Pat, Env);
        false -> case (is_list(Pat) andalso Pat =/= []) of
            true -> xan_t9c_tag_pat(al_cdr(Pat), Tags, xan_t9c_tag_pat(al_car(Pat), Tags, Env));
            false -> case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= [])) andalso (not (Pat =:= true))) of
                true -> al_put(Env, xan_t9c_lc(Pat), Tags);
                false -> Env
            end
        end
    end.

%% A local binder may never shadow a trait method or constrained generic name: the call head would then be
%% rewritten to a monomorphic target the binder was meant to hide.
xan_t9c_check_shadow(Names, Gt, Ctx) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> [true];
        false -> case (not is_atom(al_car(Names))) of
            true -> xan_t9c_check_shadow(al_cdr(Names), Gt, Ctx);
            false -> case maps:is_key(xan_t9c_lc(al_car(Names)), xan_t9c_gt_mmap(Gt)) of
                true -> xan_err_cat("A binder may not shadow trait method ", (al_str(al_car(Names)) ++ (" in " ++ Ctx)));
                false -> case maps:is_key(xan_t9c_lc(al_car(Names)), xan_t9c_gt_gmap(Gt)) of
                    true -> xan_err_cat(
                        "A binder may not shadow constrained generic ",
                        (al_str(al_car(Names)) ++ (" in " ++ Ctx))
                    );
                    false -> xan_t9c_check_shadow(al_cdr(Names), Gt, Ctx)
                end
            end
        end
    end.

%% Names bound by a parameter list, used by the shadowing check.
xan_t9c_param_names(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xan_t9c_param_names(
                al_cdr(Ps),
                case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> al_cons(al_car(P), Acc);
                    false -> case is_atom(P) of
                        true -> al_cons(P, Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Every symbol a pattern mentions, so a clause can never shadow a trait method name.
xan_t9c_pat_syms(Pat, Acc) ->
    case (is_list(Pat) andalso Pat =/= []) of
        true -> xan_t9c_pat_syms(al_cdr(Pat), xan_t9c_pat_syms(al_car(Pat), Acc));
        false -> case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= []))) of
            true -> al_cons(Pat, Acc);
            false -> Acc
        end
    end.

%% An atom is rewritten only to refuse a trait method or generic used as a value, which has no monomorphic target.
xan_t9c_rw_atom(E, Env, Gt, Ctx) ->
    case (not is_atom(E)) of
        true -> al_cons(true, E);
        false -> case (E =:= nil orelse E =:= []) of
            true -> al_cons(true, E);
            false -> case maps:is_key(xan_t9c_lc(E), Env) of
                true -> al_cons(true, E);
                false -> case maps:is_key(xan_t9c_lc(E), xan_t9c_gt_mmap(Gt)) of
                    true -> xan_err_cat("Trait method used as a value: ", (al_str(E) ++ (" in " ++ Ctx)));
                    false -> case maps:is_key(xan_t9c_lc(E), xan_t9c_gt_gmap(Gt)) of
                        true -> xan_err_cat("Constrained generic used as a value: ", (al_str(E) ++ (" in " ++ Ctx)));
                        false -> al_cons(true, E)
                    end
                end
            end
        end
    end.

%% Rewrite each element of a form list, preserving order.
xan_t9c_rw_items(Es, Env, Tvenv, Cmap, Gt, Ctx, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (x(xan_t9c_rw(al_car(Es), Env, Tvenv, Cmap, Gt, Ctx)))(),
                xan_t9c_rw_items(al_cdr(Es), Env, Tvenv, Cmap, Gt, Ctx, al_cons(x, Acc))
            )
    end.

%% Deduplicated union of two lowercase type-variable tag lists.
xan_t9c_tvs_union(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case al_truthy(xan_type_member_p(al_car(A), B)) of
            true -> xan_t9c_tvs_union(al_cdr(A), B);
            false -> xan_t9c_tvs_union(al_cdr(A), al_cons(al_car(A), B))
        end
    end.

%% Final expression of a non-empty body sequence, or nil when empty.
xan_t9c_last_expr(Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Es)) of
            true -> al_car(Es);
            false -> xan_t9c_last_expr(al_cdr(Es))
        end
    end.

%% Propagate type-variable tags across `let`/`let*`/`par-let` bindings for expression-level constraint tracking.
xan_t9c_tvs_binds(Bs, Seq, Itv, Ctv, Gt) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Ctv;
        false ->
            B = al_car(Bs),
            Ut = case al_truthy(Seq) of
                true -> Ctv;
                false -> Itv
            end,
            case (not ((is_list(B) andalso B =/= []) andalso
                al_truthy(xan_proper_list_p(B)) andalso
                (xan_proper_list_len(B) =:= 2))) of
                true -> xan_t9c_tvs_binds(al_cdr(Bs), Seq, Itv, Ctv, Gt);
                false ->
                    Nm = case (al_pairp(al_car(B)) andalso
                        al_truthy(xan_proper_list_p(al_car(B))) andalso
                        is_atom(al_car(al_car(B)))) of
                        true -> al_car(al_car(B));
                        false -> al_car(B)
                    end,
                    Tags = xan_t9c_tvs_of(al_nth(1, B), Ut, Gt),
                    Ntv = case (not is_atom(Nm)) of
                        true -> Ctv;
                        false -> case (Tags =:= nil orelse Tags =:= []) of
                            true -> maps:remove(xan_t9c_lc(Nm), Ctv);
                            false -> al_put(Ctv, xan_t9c_lc(Nm), Tags)
                        end
                    end,
                    xan_t9c_tvs_binds(al_cdr(Bs), Seq, Itv, Ntv, Gt)
            end
    end.

%% Give every binder of a `bind`/`mv-let` the same tag set, used when the producer is not a literal
%% `(values ...)` and the pass cannot say which component reaches which binder.
xan_t9c_tvs_bind_all(Ps, Tags, Env) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Env;
        false ->
            P = al_car(Ps),
            Nm = case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                true -> al_car(P);
                false -> case is_atom(P) of
                    true -> P;
                    false -> nil
                end
            end,
            xan_t9c_tvs_bind_all(
                al_cdr(Ps),
                Tags,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Env;
                    false -> case (Tags =:= nil orelse Tags =:= []) of
                        true -> maps:remove(xan_t9c_lc(Nm), Env);
                        false -> al_put(Env, xan_t9c_lc(Nm), Tags)
                    end
                end
            )
    end.

%% Propagate positional `(values ...)` type-variable tags into `bind`/`mv-let` binders.
xan_t9c_tvs_bind_vals(Ps, Vs, Itv, Ctv, Gt) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Ctv;
        false ->
            P = al_car(Ps),
            Nm = case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                true -> al_car(P);
                false -> case is_atom(P) of
                    true -> P;
                    false -> nil
                end
            end,
            Tags = case (is_list(Vs) andalso Vs =/= []) of
                true -> xan_t9c_tvs_of(al_car(Vs), Itv, Gt);
                false -> nil
            end,
            Ntv = case (Nm =:= nil orelse Nm =:= []) of
                true -> Ctv;
                false -> case (Tags =:= nil orelse Tags =:= []) of
                    true -> maps:remove(xan_t9c_lc(Nm), Ctv);
                    false -> al_put(Ctv, xan_t9c_lc(Nm), Tags)
                end
            end,
            xan_t9c_tvs_bind_vals(
                al_cdr(Ps),
                case (is_list(Vs) andalso Vs =/= []) of
                    true -> al_cdr(Vs);
                    false -> nil
                end,
                Itv,
                Ntv,
                Gt
            )
    end.

%% Union of the type-variable tags of every expression in a list.
xan_t9c_tvs_items(Es, Tvenv, Gt, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            xan_t9c_tvs_items(
                al_cdr(Es),
                Tvenv,
                Gt,
                xan_t9c_tvs_union(xan_t9c_tvs_of(al_car(Es), Tvenv, Gt), Acc)
            )
    end.

%% Union of the tags of every element of a form that is not a proper list with a symbol head (a call through a
%% computed head such as `((lambda (w) w) x)`, or an improper list), walked to its final cdr.
xan_t9c_tvs_tree(E, Tvenv, Gt, Acc) ->
    case (is_list(E) andalso E =/= []) of
        true -> xan_t9c_tvs_tree(al_cdr(E), Tvenv, Gt, xan_t9c_tvs_union(xan_t9c_tvs_of(al_car(E), Tvenv, Gt), Acc));
        false -> case (E =:= nil orelse E =:= []) of
            true -> Acc;
            false -> xan_t9c_tvs_union(xan_t9c_tvs_of(E, Tvenv, Gt), Acc)
        end
    end.

%% Union of type-variable tags produced across every clause of a `cond` expression: a clause's final body form, or
%% the test itself for a body-less clause, which returns the test's own value.
xan_t9c_tvs_cond(Cls, Tvenv, Gt, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            C = al_car(Cls),
            xan_t9c_tvs_cond(
                al_cdr(Cls),
                Tvenv,
                Gt,
                case (not ((is_list(C) andalso C =/= []) andalso al_truthy(xan_proper_list_p(C)))) of
                    true -> Acc;
                    false -> case al_null(al_cdr(C)) of
                        true -> xan_t9c_tvs_union(xan_t9c_tvs_of(al_car(C), Tvenv, Gt), Acc);
                        false -> xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(al_cdr(C)), Tvenv, Gt), Acc)
                    end
                end
            )
    end.

%% Union of type-variable tags produced across every clause body of a `case` expression.
xan_t9c_tvs_case(Cls, Tvenv, Gt, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            C = al_car(Cls),
            xan_t9c_tvs_case(
                al_cdr(Cls),
                Tvenv,
                Gt,
                case ((is_list(C) andalso C =/= []) andalso
                    al_truthy(xan_proper_list_p(C)) andalso
                    al_pairp(al_cdr(C))) of
                    true -> xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(al_cdr(C)), Tvenv, Gt), Acc);
                    false -> Acc
                end
            )
    end.

%% Union of type-variable tags produced across every arm body of a `match` (or `recv-match`) expression, each arm read
%% with its pattern binders carrying the scrutinee's tags `stags` (none for a received message).
xan_t9c_tvs_match(Cls, Stags, Tvenv, Gt, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            C = al_car(Cls),
            xan_t9c_tvs_match(
                al_cdr(Cls),
                Stags,
                Tvenv,
                Gt,
                case ((is_list(C) andalso C =/= []) andalso
                    al_truthy(xan_proper_list_p(C)) andalso
                    al_pairp(al_cdr(C))) of
                    true ->
                        Ntv = xan_t9c_tag_pat(al_car(C), Stags, Tvenv),
                        xan_t9c_tvs_union(xan_t9c_tvs_of(xan_t9c_last_expr(al_cdr(C)), Ntv, Gt), Acc);
                    false -> Acc
                end
            )
    end.

%% Collect type-variable tags of the arguments passed at parameter positions whose declared type mentions one
%% of the callee type variables in `gtvs`, the variables its return type is built from.
xan_t9c_tvs_gen_ret(Ps, Args, Gtvs, Tvenv, Gt, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Acc;
        false ->
            Pty = xan_t9c_param_type(al_car(Ps)),
            xan_t9c_tvs_gen_ret(
                al_cdr(Ps),
                al_cdr(Args),
                Gtvs,
                Tvenv,
                Gt,
                case al_null(xan_t9c_ty_tvs(Pty, Gtvs, nil)) of
                    true -> Acc;
                    false -> xan_t9c_tvs_union(xan_t9c_tvs_of(al_car(Args), Tvenv, Gt), Acc)
                end
            )
    end.

%% Compute all caller type variables an expression can evaluate to, closing constraint laundering. Binding forms carry
%% tags into their binders (`let`/`let*`/`par-let`, `bind`/`mv-let` over any producer, nested non-literal ones
%% included, `match` binders destructured out of a tagged scrutinee, `lambda` bodies), branching forms union their
%% arms, and a trait method or generic whose declared result is concrete carries none, nor does a total builtin of any
%% argument type with a fixed scalar result (`xan-t9c-poly-scalar-builtin-p`). Every other call or form
%% (containers such as `list`, `vec`, `pvec`, `vec-make`, `vec-set`, `append`, `reverse`, `pvec-push`, `pvec-set`,
%% accessors, helpers, closures and calls through a computed head) conservatively keeps the union of the tags of all
%% its subexpressions, so no wrapper can silently drop a constraint.
xan_t9c_tvs_of(E, Tvenv, Gt) ->
    case ((Tvenv =:= nil orelse Tvenv =:= []) orelse (al_len(Tvenv) =:= 0)) of
        true -> nil;
        false -> case (is_atom(E) andalso (not (E =:= nil orelse E =:= []))) of
            true -> al_map_get_or(Tvenv, xan_t9c_lc(E), nil);
            false -> case (not (is_list(E) andalso E =/= [])) of
                true -> nil;
                false -> case (not (al_truthy(xan_proper_list_p(E)) andalso is_atom(al_car(E)))) of
                    true -> xan_t9c_tvs_tree(E, Tvenv, Gt, nil);
                    false -> Hd = al_car(E),
                    Hlc = xan_t9c_lc(al_car(E)),
                    case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit') orelse (Hd =:= '__xan_float')) of
                        true -> nil;
                        false -> case ((Hd =:= 'if') andalso (xan_proper_list_len(E) =:= 4)) of
                            true -> xan_t9c_tvs_union(xan_t9c_tvs_of(al_nth(2, E), Tvenv, Gt), xan_t9c_tvs_of(al_nth(3, E), Tvenv, Gt));
                            false -> case (Hd =:= 'cond') of
                                true -> xan_t9c_tvs_cond(al_cdr(E), Tvenv, Gt, nil);
                                false -> case ((Hd =:= 'case') andalso (xan_proper_list_len(E) >= 2)) of
                                    true -> xan_t9c_tvs_case(al_cdr(al_cdr(E)), Tvenv, Gt, nil);
                                    false -> case ((Hd =:= match) andalso (xan_proper_list_len(E) >= 2)) of
                                        true -> xan_t9c_tvs_match(al_cdr(al_cdr(E)), xan_t9c_tvs_of(al_car(al_cdr(E)), Tvenv, Gt), Tvenv, Gt, nil);
                                        false -> case (Hd =:= 'recv-match') of
                                            true -> xan_t9c_tvs_match(al_cdr(E), nil, Tvenv, Gt, nil);
                                            false -> case (((Hd =:= progn) orelse (Hd =:= 'with-arena')) andalso al_pairp(al_cdr(E))) of
                                                true -> xan_t9c_tvs_of(xan_t9c_last_expr(al_cdr(E)), Tvenv, Gt);
                                                false -> case (Hd =:= values) of
                                                    true -> xan_t9c_tvs_items(al_cdr(E), Tvenv, Gt, nil);
                                                    false -> case (((Hd =:= 'let') orelse (Hd =:= 'let*') orelse (Hd =:= 'par-let')) andalso
                                                        (xan_proper_list_len(E) >= 3) andalso
                                                        al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                                                        true -> xan_t9c_tvs_of(
                                                            xan_t9c_last_expr(al_cdr(al_cdr(E))),
                                                            xan_t9c_tvs_binds(al_car(al_cdr(E)), (Hd =:= 'let*'), Tvenv, Tvenv, Gt),
                                                            Gt
                                                        );
                                                        false -> case (((Hd =:= bind) orelse (Hd =:= 'mv-let')) andalso
                                                            (xan_proper_list_len(E) >= 4) andalso
                                                            al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                                                            true -> Prod = al_nth(2, E),
                                                            Vs = case ((is_list(Prod) andalso Prod =/= []) andalso
                                                                al_truthy(xan_proper_list_p(Prod)) andalso
                                                                (al_car(Prod) =:= values)) of
                                                                true -> al_cdr(Prod);
                                                                false -> nil
                                                            end,
                                                            Base = xan_t9c_drop_params(al_car(al_cdr(E)), Tvenv),
                                                            Ntv = case (Vs =:= nil orelse Vs =:= []) of
                                                                true -> xan_t9c_tvs_bind_all(al_car(al_cdr(E)), xan_t9c_tvs_of(Prod, Tvenv, Gt), Base);
                                                                false -> xan_t9c_tvs_bind_vals(al_car(al_cdr(E)), Vs, Tvenv, Base, Gt)
                                                            end,
                                                            xan_t9c_tvs_of(xan_t9c_last_expr(al_cdr(al_cdr(al_cdr(E)))), Ntv, Gt);
                                                            false -> case ((Hd =:= lambda) andalso
                                                                (xan_proper_list_len(E) >= 3) andalso
                                                                al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                                                                true -> xan_t9c_tvs_of(
                                                                    xan_t9c_last_expr(al_cdr(al_cdr(E))),
                                                                    xan_t9c_drop_params(al_car(al_cdr(E)), Tvenv),
                                                                    Gt
                                                                );
                                                                false -> case maps:is_key(Hlc, xan_t9c_gt_mmap(Gt)) of
                                                                    true -> Trec = maps:get(maps:get(Hlc, xan_t9c_gt_mmap(Gt), nil), xan_t9c_gt_traits(Gt), nil),
                                                                    Mrec = xan_t9c_find_method(al_at(Trec, 2), Hlc),
                                                                    case ((not (Mrec =:= nil orelse Mrec =:= [])) andalso
                                                                        al_null(xan_t9c_ty_tvs(al_at(Mrec, 2), [al_at(Trec, 1)], nil))) of
                                                                        true -> nil;
                                                                        false -> xan_t9c_tvs_items(al_cdr(E), Tvenv, Gt, nil)
                                                                    end;
                                                                    false -> case maps:is_key(Hlc, xan_t9c_gt_gmap(Gt)) of
                                                                        true -> G = maps:get(Hlc, xan_t9c_gt_gmap(Gt), nil),
                                                                        Gr = xan_t9c_gret(G, xan_t9c_gt_mts(Gt)),
                                                                        Rtvs = xan_t9c_ty_tvs(Gr, al_at(G, 2), nil),
                                                                        case (Gr =:= nil orelse Gr =:= []) of
                                                                            true -> xan_t9c_tvs_items(al_cdr(E), Tvenv, Gt, nil);
                                                                            false -> case (Rtvs =:= nil orelse Rtvs =:= []) of
                                                                                true -> nil;
                                                                                false -> xan_t9c_tvs_gen_ret(al_at(G, 5), al_cdr(E), Rtvs, Tvenv, Gt, nil)
                                                                            end
                                                                        end;
                                                                        false -> case maps:is_key(Hlc, xan_t9c_gt_smap(Gt)) of
                                                                            true -> Sig = maps:get(Hlc, xan_t9c_gt_smap(Gt), nil),
                                                                            Rtvs_1 = xan_t9c_ty_tvs(al_at(Sig, 2), al_at(Sig, 0), nil),
                                                                            case (Rtvs_1 =:= nil orelse Rtvs_1 =:= []) of
                                                                                true -> nil;
                                                                                false -> xan_t9c_tvs_gen_ret(al_at(Sig, 1), al_cdr(E), Rtvs_1, Tvenv, Gt, nil)
                                                                            end;
                                                                            false -> case ((not maps:is_key(Hlc, Tvenv)) andalso
                                                                                maps:is_key(Hlc, xan_t9c_gt_rmap(Gt)) andalso
                                                                                al_truthy(begin
                                                                                    Rty = maps:get(Hlc, xan_t9c_gt_rmap(Gt), nil),
                                                                                    ((not (Rty =:= nil orelse Rty =:= [])) andalso (not al_truthy(xan_t9c_dynamic_ann_p(Rty))))
                                                                                end)) of
                                                                                true -> nil;
                                                                                false -> case (((Hlc =:= "get") orelse (Hlc =:= "map-get")) andalso
                                                                                    (not maps:is_key(Hlc, Tvenv)) andalso
                                                                                    (not maps:is_key(Hlc, xan_t9c_gt_rmap(Gt)))) of
                                                                                    true -> nil;
                                                                                    false -> case (al_truthy(xan_t9c_poly_scalar_builtin_p(Hlc)) andalso
                                                                                        (not maps:is_key(Hlc, Tvenv)) andalso
                                                                                        (not maps:is_key(Hlc, xan_t9c_gt_rmap(Gt)))) of
                                                                                        true -> nil;
                                                                                        false -> xan_t9c_tvs_items(E, Tvenv, Gt, nil)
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

%% Total builtins that accept a value of any type and return a fixed scalar type, so their result never carries a
%% caller type variable.
xan_t9c_poly_scalar_builtin_p(Hlc) ->
    case xat9_length_p(Hlc) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat9_predicate_p(Hlc) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (Hlc =:= "str")
            end
    end.

%% True when every caller type variable in `tvs` declares trait `trlc` in `cmap`.
xan_t9c_tvs_have_trait_p(Tvs, Trlc, Cmap) ->
    case (Tvs =:= nil orelse Tvs =:= []) of
        true -> true;
        false -> case (not al_truthy(xan_type_member_p(Trlc, al_map_get_or(Cmap, al_car(Tvs), nil)))) of
            true -> nil;
            false -> xan_t9c_tvs_have_trait_p(al_cdr(Tvs), Trlc, Cmap)
        end
    end.

%% True when every caller type variable in `tvs` declares every trait required in `req-trs`.
xan_t9c_tvs_have_all_p(Tvs, ReqTrs, Cmap) ->
    case (ReqTrs =:= nil orelse ReqTrs =:= []) of
        true -> true;
        false -> case (not al_truthy(xan_t9c_tvs_have_trait_p(Tvs, al_car(ReqTrs), Cmap))) of
            true -> nil;
            false -> xan_t9c_tvs_have_all_p(Tvs, al_cdr(ReqTrs), Cmap)
        end
    end.

%% Every trait bound the callee type variables of one parameter position carry, so a constraint required
%% through a container element is demanded of the caller exactly as one required directly is.
xan_t9c_tvs_bounds(Ptvs, GCmap, Acc) ->
    case (Ptvs =:= nil orelse Ptvs =:= []) of
        true -> Acc;
        false ->
            xan_t9c_tvs_bounds(
                al_cdr(Ptvs),
                GCmap,
                xan_append_fast(Acc, al_map_get_or(GCmap, al_car(Ptvs), nil))
            )
    end.

%% Verify that every argument carrying a caller type variable satisfies all trait bounds of the callee generic,
%% at a bare type-variable parameter and at a container of them alike, and reject a caller type variable passed
%% at a concrete (non-`any`) parameter that mentions no callee type variable.
xan_t9c_check_gen_args(Ps, Args, G, Tvenv, Cmap, Gt, Ctx) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> [true];
        false ->
            Pty = xan_t9c_param_type(al_car(Ps)),
            Ptvs = xan_t9c_ty_tvs(Pty, al_at(G, 2), nil),
            case (Ptvs =:= nil orelse Ptvs =:= []) of
                true ->
                    Epty = xat9_expand_ann(Pty, al_at(Gt, 11), #{}),
                    case ((not (Pty =:= nil orelse Pty =:= [])) andalso
                        (not al_truthy(xan_t9c_dynamic_ann_p(Epty))) andalso
                        (not al_null(xan_t9c_tvs_of(al_car(Args), Tvenv, Gt))) andalso
                        (not al_truthy(xan_t9c_arg_mixed_ok_p(Epty, al_car(Args), Tvenv, Gt)))) of
                        true ->
                            xan_err_cat(
                                "Unconstrained call to constrained generic ",
                                (al_str(al_at(G, 1)) ++ (" (caller type variable at concrete parameter) in " ++ Ctx))
                            );
                        false -> xan_t9c_check_gen_args(al_cdr(Ps), al_cdr(Args), G, Tvenv, Cmap, Gt, Ctx)
                    end;
                false ->
                    ArgTvs = xan_t9c_tvs_of(al_car(Args), Tvenv, Gt),
                    GCmap = xan_t9c_cmap(al_at(G, 2), al_at(G, 3), #{}),
                    ReqTrs = xan_t9c_tvs_bounds(Ptvs, GCmap, nil),
                    case (not al_truthy(xan_t9c_tvs_have_all_p(ArgTvs, ReqTrs, Cmap))) of
                        true -> xan_err_cat("Unconstrained call to constrained generic ", (al_str(al_at(G, 1)) ++ (" in " ++ Ctx)));
                        false -> xan_t9c_check_gen_args(al_cdr(Ps), al_cdr(Args), G, Tvenv, Cmap, Gt, Ctx)
                    end
            end
    end.

%% Rewrite let/let*/par-let bindings, extending the type environment with each binder's declared or inferred type.
%% A parallel `let` or `par-let` reads both environments from the entry scope, so one binder never sees another's tag.
xan_t9c_rw_binds(Bs, Cmap, Gt, Ctx, Seq, Ienv, Itv, Cenv, Ctv, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Acc), Cenv, Ctv]));
        false ->
            B = al_car(Bs),
            Ue = case al_truthy(Seq) of
                true -> Cenv;
                false -> Ienv
            end,
            Ut = case al_truthy(Seq) of
                true -> Ctv;
                false -> Itv
            end,
            case (not ((is_list(B) andalso B =/= []) andalso
                al_truthy(xan_proper_list_p(B)) andalso
                (xan_proper_list_len(B) =:= 2))) of
                true -> al_cons(nil, ("Malformed let binding in " ++ Ctx));
                false ->
                    xan_let_ok(
                        (iv(xan_t9c_rw(al_nth(1, B), Ue, Ut, Cmap, Gt, Ctx)))(),
                        begin
                            Nm = case (al_pairp(al_car(B)) andalso
                                al_truthy(xan_proper_list_p(al_car(B))) andalso
                                is_atom(al_car(al_car(B)))) of
                                true -> al_car(al_car(B));
                                false -> al_car(B)
                            end,
                            Dty = case (al_pairp(al_car(B)) andalso
                                al_truthy(xan_proper_list_p(al_car(B))) andalso
                                (xan_proper_list_len(al_car(B)) =:= 2)) of
                                true -> al_nth(1, al_car(B));
                                false -> nil
                            end,
                            Ty = case al_truthy(xan_t9c_env_type_p(Dty, xan_t9c_gt_mts(Gt))) of
                                true -> Dty;
                                false -> case (not (Dty =:= nil orelse Dty =:= [])) of
                                    true -> nil;
                                    false -> xan_t9c_ftypeof(al_nth(1, B), Ue, Gt)
                                end
                            end,
                            Tvs = xan_t9c_tvs_of(al_nth(1, B), Ut, Gt),
                            case (not is_atom(Nm)) of
                                true -> al_cons(nil, ("Malformed let binder in " ++ Ctx));
                                false -> case (maps:is_key(xan_t9c_lc(Nm), xan_t9c_gt_mmap(Gt)) orelse
                                    maps:is_key(xan_t9c_lc(Nm), xan_t9c_gt_gmap(Gt))) of
                                    true -> xan_err_cat("A let binder may not shadow a trait method or constrained generic: ", al_str(Nm));
                                    false -> xan_t9c_rw_binds(
                                        al_cdr(Bs),
                                        Cmap,
                                        Gt,
                                        Ctx,
                                        Seq,
                                        Ienv,
                                        Itv,
                                        case al_truthy(xan_t9c_env_type_p(Ty, xan_t9c_gt_mts(Gt))) of
                                            true -> al_put(Cenv, xan_t9c_lc(Nm), Ty);
                                            false -> maps:remove(xan_t9c_lc(Nm), Cenv)
                                        end,
                                        case (not (Tvs =:= nil orelse Tvs =:= [])) of
                                            true -> al_put(Ctv, xan_t9c_lc(Nm), Tvs);
                                            false -> maps:remove(xan_t9c_lc(Nm), Ctv)
                                        end,
                                        al_cons([al_car(B), iv], Acc)
                                    )
                                end
                            end
                        end
                    )
            end
    end.

%% Rewrite a let/let*/par-let form under the environment its own binders establish.
xan_t9c_rw_let(E, Env, Tvenv, Cmap, Gt, Ctx) ->
    xan_let_ok(
        (br(
            xan_t9c_rw_binds(
                al_car(al_cdr(E)),
                Cmap,
                Gt,
                Ctx,
                (al_car(E) =:= 'let*'),
                Env,
                Tvenv,
                Env,
                Tvenv,
                nil
            )
        ))(),
        xan_let_ok(
            (bod(xan_t9c_rw_items(al_cdr(al_cdr(E)), al_at(br, 1), al_at(br, 2), Cmap, Gt, Ctx, nil)))(),
            [true | [al_car(E) | al_cons(al_at(br, 0), bod)]]
        )
    ).

%% Rewrite a `bind`/`mv-let` form, rejecting shadowed trait/generic names and updating binder environments.
xan_t9c_rw_bind(E, Env, Tvenv, Cmap, Gt, Ctx) ->
    Ps = al_car(al_cdr(E)),
    Prod = al_nth(2, E),
    xan_let_ok(
        (a__s(xan_t9c_check_shadow(xan_t9c_param_names(Ps, nil), Gt, Ctx)))(pr(xan_t9c_rw(Prod, Env, Tvenv, Cmap, Gt, Ctx))),
        begin
            Vs = case ((is_list(Prod) andalso Prod =/= []) andalso
                al_truthy(xan_proper_list_p(Prod)) andalso
                (al_car(Prod) =:= values)) of
                true -> al_cdr(Prod);
                false -> nil
            end,
            Nenv = xan_t9c_param_env(Ps, Env, xan_t9c_gt_mts(Gt)),
            Ntv = case (Vs =:= nil orelse Vs =:= []) of
                true -> xan_t9c_tvs_bind_all(Ps, xan_t9c_tvs_of(Prod, Tvenv, Gt), xan_t9c_drop_params(Ps, Tvenv));
                false -> xan_t9c_tvs_bind_vals(Ps, Vs, Tvenv, xan_t9c_drop_params(Ps, Tvenv), Gt)
            end,
            xan_let_ok(
                (bod(xan_t9c_rw_items(al_cdr(al_cdr(al_cdr(E))), Nenv, Ntv, Cmap, Gt, Ctx, nil)))(),
                [true | [al_car(E) | [Ps | al_cons(pr, bod)]]]
            )
        end
    ).

%% Rewrite a lambda, typing its parameters and shadowing any outer binder of the same name.
xan_t9c_rw_lambda(E, Env, Tvenv, Cmap, Gt, Ctx) ->
    xan_let_ok(
        (a__s(xan_t9c_check_shadow(xan_t9c_param_names(al_car(al_cdr(E)), nil), Gt, Ctx)))(tl(
            xan_t9c_rw_items(
                al_cdr(al_cdr(E)),
                xan_t9c_param_env(al_car(al_cdr(E)), Env, xan_t9c_gt_mts(Gt)),
                xan_t9c_drop_params(al_car(al_cdr(E)), Tvenv),
                Cmap,
                Gt,
                Ctx,
                nil
            )
        )),
        [true | [al_car(E) | al_cons(al_car(al_cdr(E)), tl)]]
    ).

%% Rewrite each match clause body under an environment with the clause's pattern binders removed from the type
%% environment and given the scrutinee's type-variable tags `stags` (`xan-t9c-tag-pat`).
xan_t9c_rw_clauses(Cs, Stags, Env, Tvenv, Cmap, Gt, Ctx, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            C = al_car(Cs),
            case (not ((is_list(C) andalso C =/= []) andalso al_truthy(xan_proper_list_p(C)))) of
                true -> xan_t9c_rw_clauses(al_cdr(Cs), Stags, Env, Tvenv, Cmap, Gt, Ctx, al_cons(C, Acc));
                false ->
                    xan_let_ok(
                        (a__s(xan_t9c_check_shadow(xan_t9c_pat_syms(al_car(C), nil), Gt, Ctx)))(bod(
                            xan_t9c_rw_items(
                                al_cdr(C),
                                xan_t9c_drop_pat(al_car(C), Env),
                                xan_t9c_tag_pat(al_car(C), Stags, Tvenv),
                                Cmap,
                                Gt,
                                Ctx,
                                nil
                            )
                        )),
                        xan_t9c_rw_clauses(
                            al_cdr(Cs),
                            Stags,
                            Env,
                            Tvenv,
                            Cmap,
                            Gt,
                            Ctx,
                            al_cons(al_cons(al_car(C), bod), Acc)
                        )
                    )
            end
    end.

%% Rewrite each case clause body, leaving every clause key untouched: a key is matched literally, never called.
xan_t9c_rw_case_clauses(Cs, Env, Tvenv, Cmap, Gt, Ctx, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            C = al_car(Cs),
            case (not ((is_list(C) andalso C =/= []) andalso al_truthy(xan_proper_list_p(C)))) of
                true -> xan_t9c_rw_case_clauses(al_cdr(Cs), Env, Tvenv, Cmap, Gt, Ctx, al_cons(C, Acc));
                false ->
                    xan_let_ok(
                        (bod(xan_t9c_rw_items(al_cdr(C), Env, Tvenv, Cmap, Gt, Ctx, nil)))(),
                        xan_t9c_rw_case_clauses(
                            al_cdr(Cs),
                            Env,
                            Tvenv,
                            Cmap,
                            Gt,
                            Ctx,
                            al_cons(al_cons(al_car(C), bod), Acc)
                        )
                    )
            end
    end.

%% Rewrite a case form; its clause keys are data, so rewriting one would silently change which branch matches.
xan_t9c_rw_case(E, Env, Tvenv, Cmap, Gt, Ctx) ->
    xan_let_ok(
        (sc(xan_t9c_rw(al_car(al_cdr(E)), Env, Tvenv, Cmap, Gt, Ctx)))(cs(xan_t9c_rw_case_clauses(al_cdr(al_cdr(E)), Env, Tvenv, Cmap, Gt, Ctx, nil))),
        [true | [al_car(E) | al_cons(sc, cs)]]
    ).

%% Rewrite a match form, keeping its patterns verbatim; a `match` arm's binders carry the scrutinee's tags.
xan_t9c_rw_match(E, Env, Tvenv, Cmap, Gt, Ctx) ->
    xan_let_ok(
        (sc(xan_t9c_rw(al_car(al_cdr(E)), Env, Tvenv, Cmap, Gt, Ctx)))(cs(
            xan_t9c_rw_clauses(
                al_cdr(al_cdr(E)),
                case (al_car(E) =:= match) of
                    true -> xan_t9c_tvs_of(al_car(al_cdr(E)), Tvenv, Gt);
                    false -> nil
                end,
                Env,
                Tvenv,
                Cmap,
                Gt,
                Ctx,
                nil
            )
        )),
        [true | [al_car(E) | al_cons(sc, cs)]]
    ).

%% Resolve a trait method call to its lowered impl function, failing closed on arity, constraint, and impl gaps.
xan_t9c_rw_trait_call(E, Env, Tvenv, Cmap, Gt, Ctx) ->
    M = al_car(E),
    Mlc = xan_t9c_lc(al_car(E)),
    Trlc = maps:get(Mlc, xan_t9c_gt_mmap(Gt), nil),
    Trec = maps:get(Trlc, xan_t9c_gt_traits(Gt), nil),
    Mrec = xan_t9c_find_method(al_at(Trec, 2), Mlc),
    Args = al_cdr(E),
    case (not (xan_proper_list_len(Args) =:= xan_proper_list_len(al_at(Mrec, 1)))) of
        true -> xan_err_cat("Trait method call arity mismatch for ", (al_str(M) ++ (" in " ++ Ctx)));
        false -> case (not al_truthy(xan_t9c_tvs_have_trait_p(xan_t9c_tvs_of(al_car(Args), Tvenv, Gt), Trlc, Cmap))) of
            true -> xan_err_cat("Unconstrained trait method call: ", (al_str(M) ++ (" in " ++ Ctx)));
            false -> Rty = xan_t9c_typeof(al_car(Args), Env, Gt),
            Tvlc = xan_t9c_lc(al_at(Trec, 1)),
            case (Rty =:= nil orelse Rty =:= []) of
                true -> xan_err_cat(
                    "Unconstrained trait method call (receiver type unknown): ",
                    (al_str(M) ++ (" in " ++ Ctx))
                );
                false -> case (not maps:is_key(xan_t9c_impl_key(Trlc, xan_t9c_ty_key(Rty)), xan_t9c_gt_implset(Gt))) of
                    true -> xan_err_cat(
                        "Missing impl for trait method call ",
                        (al_str(M) ++ (" at type " ++ xan_t9c_ty_key(Rty)))
                    );
                    false -> xan_let_ok(
                        (a__r(
                            xan_t9c_check_recv_args(
                                al_at(Mrec, 1),
                                Args,
                                Tvlc,
                                Rty,
                                Trlc,
                                Env,
                                Tvenv,
                                Cmap,
                                Gt,
                                (al_str(M) ++ (" in " ++ Ctx))
                            )
                        ))(as(xan_t9c_rw_items(Args, Env, Tvenv, Cmap, Gt, Ctx, nil))),
                        [true | al_cons(xan_t9c_impl_name(Trlc, xan_t9c_ty_key(Rty), Mlc), as)]
                    )
                end
            end
        end
    end.

%% Every argument at a parameter the trait declares at its own type variable is a receiver: each must carry
%% the same modelled type and the same trait constraint, so one impl is selected for all of them exactly as
%% the compiler's own check copy demands. Non-receiver parameters declaring a concrete (non-`any`) type reject
%% arguments carrying a caller type variable.
xan_t9c_check_recv_args(Ps, Args, Tvlc, Rty, Trlc, Env, Tvenv, Cmap, Gt, What) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> [true];
        false -> case (not (is_atom(xan_t9c_param_type(al_car(Ps))) andalso
            (xan_t9c_lc(xan_t9c_param_type(al_car(Ps))) =:= Tvlc))) of
            true -> Pty = xan_t9c_param_type(al_car(Ps)),
            ArgTvs = xan_t9c_tvs_of(al_car(Args), Tvenv, Gt),
            case ((not (Pty =:= nil orelse Pty =:= [])) andalso
                (not al_null(xan_t9c_ty_tvs(Pty, [al_sym(Tvlc)], nil)))) of
                true -> case (not al_truthy(xan_t9c_tvs_have_trait_p(ArgTvs, Trlc, Cmap))) of
                    true -> xan_err_cat("Unconstrained trait method call: ", What);
                    false -> xan_t9c_check_recv_args(al_cdr(Ps), al_cdr(Args), Tvlc, Rty, Trlc, Env, Tvenv, Cmap, Gt, What)
                end;
                false -> case ((not (Pty =:= nil orelse Pty =:= [])) andalso
                    al_truthy(begin
                        Epty = xat9_expand_ann(Pty, al_at(Gt, 11), #{}),
                        ((not al_truthy(xan_t9c_dynamic_ann_p(Epty))) andalso
                            (not (ArgTvs =:= nil orelse ArgTvs =:= [])) andalso
                            (not al_truthy(xan_t9c_arg_mixed_ok_p(Epty, al_car(Args), Tvenv, Gt))))
                    end)) of
                    true -> xan_err_cat("Unconstrained trait method call (caller type variable at concrete parameter): ", What);
                    false -> xan_t9c_check_recv_args(al_cdr(Ps), al_cdr(Args), Tvlc, Rty, Trlc, Env, Tvenv, Cmap, Gt, What)
                end
            end;
            false -> case (not al_truthy(xan_t9c_tvs_have_trait_p(xan_t9c_tvs_of(al_car(Args), Tvenv, Gt), Trlc, Cmap))) of
                true -> xan_err_cat("Unconstrained trait method call: ", What);
                false -> case (not al_truthy(begin
                    Aty = xan_t9c_typeof(al_car(Args), Env, Gt),
                    (((not (Aty =:= nil orelse Aty =:= [])) andalso (xan_t9c_ty_key(Aty) =:= xan_t9c_ty_key(Rty))) orelse
                        (al_null(al_car(Args)) andalso (xan_t9c_ty_key(Rty) =:= "bool")))
                end)) of
                    true -> xan_err_cat("Inconsistent receiver types in trait method call ", What);
                    false -> xan_t9c_check_recv_args(al_cdr(Ps), al_cdr(Args), Tvlc, Rty, Trlc, Env, Tvenv, Cmap, Gt, What)
                end
            end
        end
    end.

%% Resolve a call to a constrained generic into the monomorphic instance its argument types select,
%% after checking that any caller type variable passed in satisfies the callee's trait bounds.
xan_t9c_rw_generic_call(E, Env, Tvenv, Cmap, Gt, Ctx) ->
    G = maps:get(xan_t9c_lc(al_car(E)), xan_t9c_gt_gmap(Gt), nil),
    xan_let_ok(
        (sol(xan_t9c_solve(G, al_cdr(E), Env, Gt)))(a__ck(xan_t9c_check_gen_args(al_at(G, 5), al_cdr(E), G, Tvenv, Cmap, Gt, Ctx)), as(xan_t9c_rw_items(al_cdr(E), Env, Tvenv, Cmap, Gt, Ctx, nil))),
        [true | al_cons(xan_t9c_inst_name(al_at(G, 1), sol), as)]
    ).

%% Rewrite one expression, resolving every trait method call and constrained generic call to a monomorphic target.
xan_t9c_rw(E, Env, Tvenv, Cmap, Gt, Ctx) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> xan_t9c_rw_atom(E, Env, Gt, Ctx);
        false -> case (not al_truthy(xan_proper_list_p(E))) of
            true -> al_cons(true, E);
            false -> case (not is_atom(al_car(E))) of
                true -> xan_t9c_rw_items(E, Env, Tvenv, Cmap, Gt, Ctx, nil);
                false -> case ((al_car(E) =:= quote) orelse
                    (al_car(E) =:= '__xa_vec_lit') orelse
                    (al_car(E) =:= '__xan_float')) of
                    true -> al_cons(true, E);
                    false -> case (((al_car(E) =:= 'let') orelse (al_car(E) =:= 'let*') orelse (al_car(E) =:= 'par-let')) andalso
                        (xan_proper_list_len(E) >= 3) andalso
                        al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                        true -> xan_t9c_rw_let(E, Env, Tvenv, Cmap, Gt, Ctx);
                        false -> case (((al_car(E) =:= bind) orelse (al_car(E) =:= 'mv-let')) andalso
                            (xan_proper_list_len(E) >= 4) andalso
                            al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                            true -> xan_t9c_rw_bind(E, Env, Tvenv, Cmap, Gt, Ctx);
                            false -> case ((al_car(E) =:= lambda) andalso
                                (xan_proper_list_len(E) >= 3) andalso
                                al_truthy(xan_proper_list_p(al_car(al_cdr(E))))) of
                                true -> xan_t9c_rw_lambda(E, Env, Tvenv, Cmap, Gt, Ctx);
                                false -> case (((al_car(E) =:= match) orelse (al_car(E) =:= 'recv-match')) andalso
                                    (xan_proper_list_len(E) >= 2)) of
                                    true -> xan_t9c_rw_match(E, Env, Tvenv, Cmap, Gt, Ctx);
                                    false -> case ((al_car(E) =:= 'case') andalso (xan_proper_list_len(E) >= 2)) of
                                        true -> xan_t9c_rw_case(E, Env, Tvenv, Cmap, Gt, Ctx);
                                        false -> case maps:is_key(xan_t9c_lc(al_car(E)), xan_t9c_gt_mmap(Gt)) of
                                            true -> xan_t9c_rw_trait_call(E, Env, Tvenv, Cmap, Gt, Ctx);
                                            false -> case maps:is_key(xan_t9c_lc(al_car(E)), xan_t9c_gt_gmap(Gt)) of
                                                true -> xan_t9c_rw_generic_call(E, Env, Tvenv, Cmap, Gt, Ctx);
                                                false -> xan_t9c_rw_items(E, Env, Tvenv, Cmap, Gt, Ctx, nil)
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

%% Rewrite trait/generic calls inside inline parameter refinement predicates `(name ty pred)`.
xan_t9c_rw_params(Ps, Env, Tvenv, Cmap, Gt, Ctx, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xan_proper_list_p(P)) andalso
                (xan_proper_list_len(P) =:= 3) andalso
                is_atom(al_car(P))) of
                true ->
                    xan_let_ok(
                        (pr(xan_t9c_rw(al_nth(2, P), Env, Tvenv, Cmap, Gt, Ctx)))(),
                        xan_t9c_rw_params(
                            al_cdr(Ps),
                            Env,
                            Tvenv,
                            Cmap,
                            Gt,
                            Ctx,
                            al_cons([al_car(P), al_nth(1, P), pr], Acc)
                        )
                    );
                false -> xan_t9c_rw_params(al_cdr(Ps), Env, Tvenv, Cmap, Gt, Ctx, al_cons(P, Acc))
            end
    end.

%% Rewrite a def's contract/body forms, binding `result` to the return type only inside `ensures` clauses.
xan_t9c_rw_def_body(Es, Env, Tvenv, Cmap, Gt, Ctx, RetTy, RetTvs, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            E = al_car(Es),
            IsEns = case (is_list(E) andalso E =/= []) of
                true ->
                    case al_truthy(xan_proper_list_p(E)) of
                        true ->
                            (is_atom(al_car(E)) andalso (xan_t9c_lc(al_car(E)) =:= "ensures"));
                        false -> nil
                    end;
                false -> nil
            end,
            EEnv = case (al_truthy(IsEns) andalso al_truthy(xan_t9c_env_type_p(RetTy, xan_t9c_gt_mts(Gt)))) of
                true -> al_put(Env, "result", RetTy);
                false -> Env
            end,
            ETv = case (al_truthy(IsEns) andalso (not (RetTvs =:= nil orelse RetTvs =:= []))) of
                true -> al_put(Tvenv, "result", RetTvs);
                false -> Tvenv
            end,
            xan_let_ok(
                (r(xan_t9c_rw(E, EEnv, ETv, Cmap, Gt, Ctx)))(),
                xan_t9c_rw_def_body(al_cdr(Es), Env, Tvenv, Cmap, Gt, Ctx, RetTy, RetTvs, al_cons(r, Acc))
            )
    end.

%% Rewrite a def tail starting after params: preserve `-> RetType` (rewriting inline refinement preds with `result`),
%% preserve any capability annotation, and rewrite contracts and body forms.
xan_t9c_rw_tail(Tl, Env, Tvenv, Cmap, Gt, Ctx, RetTvs) ->
    HasRet = case (is_list(Tl) andalso Tl =/= []) of
        true ->
            case al_truthy(xan_arrow_sym_p(al_car(Tl))) of true -> al_pairp(al_cdr(Tl)); false -> nil end;
        false -> nil
    end,
    Rt = case al_truthy(HasRet) of
        true -> al_car(al_cdr(Tl));
        false -> nil
    end,
    Mts = xan_t9c_gt_mts(Gt),
    IsRef = case al_truthy(HasRet) of true -> xan_t9c_ret_ref_p(Rt, nil, Mts); false -> nil end,
    Rbase = case al_truthy(HasRet) of
        true -> xan_t9c_ret_base(Rt, nil, Mts);
        false -> nil
    end,
    Rest1 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(Tl));
        false -> Tl
    end,
    REnv = case al_truthy(xan_t9c_env_type_p(Rbase, Mts)) of
        true -> al_put(Env, "result", Rbase);
        false -> Env
    end,
    RTv = case (not (RetTvs =:= nil orelse RetTvs =:= [])) of
        true -> al_put(Tvenv, "result", RetTvs);
        false -> Tvenv
    end,
    xan_let_ok(
        (rt2(
            case al_truthy(IsRef) of
                true ->
                    xan_let_ok(
                        (pr(xan_t9c_rw(al_car(al_cdr(Rt)), REnv, RTv, Cmap, Gt, Ctx)))(),
                        [true | [al_car(Rt), pr]]
                    );
                false -> al_cons(true, Rt)
            end
        ))(bd(xan_t9c_rw_def_body(Rest1, Env, Tvenv, Cmap, Gt, Ctx, Rbase, RetTvs, nil))),
        al_cons(true, case al_truthy(HasRet) of
            true -> [al_car(Tl) | al_cons(rt2, bd)];
            false -> bd
        end)
    ).

%% Emit the lowered functions of one impl block in the order its trait declares them, carrying the trait's
%% contracts ahead of the impl's own so every obligation of the trait is proved at the concrete type.
xan_t9c_emit_impl(Ms, Trlc, Tylc, Implmeth, Gt, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            R = maps:get(xan_t9c_meth_key(Trlc, Tylc, xan_t9c_lc(al_at(al_car(Ms), 0))), Implmeth, nil),
            Nm = al_at(R, 5),
            Env = xan_t9c_param_env(al_at(R, 1), #{}, xan_t9c_gt_mts(Gt)),
            Ctx = ("impl method " ++ al_str(Nm)),
            xan_let_ok(
                (a__s(xan_t9c_check_shadow(xan_t9c_param_names(al_at(R, 1), nil), Gt, Ctx)))(cs(xan_t9c_rw_def_body(al_at(R, 3), Env, #{}, #{}, Gt, Ctx, al_at(R, 2), nil, nil)), bd(xan_t9c_rw_items(al_at(R, 4), Env, #{}, #{}, Gt, Ctx, nil))),
                xan_t9c_emit_impl(
                    al_cdr(Ms),
                    Trlc,
                    Tylc,
                    Implmeth,
                    Gt,
                    al_cons([def | [Nm | [al_at(R, 1) | ['->' | al_cons(al_at(R, 2), xan_append_fast(cs, bd))]]]], Acc)
                )
            )
    end.

%% Emit one monomorphic instance of a constrained generic at a concrete type tuple.
xan_t9c_emit_inst(G, Tys, Gt) ->
    Tymap = xan_t9c_bind_tymap(al_at(G, 2), Tys, #{}),
    Nm = xan_t9c_inst_name(al_at(G, 1), Tys),
    Ps0 = xan_t9c_subst_params(al_at(G, 5), Tymap, nil, xan_t9c_gt_mts(Gt)),
    Env = xan_t9c_param_env(Ps0, #{}, xan_t9c_gt_mts(Gt)),
    Tvenv = xan_t9c_param_tvenv(al_at(G, 5), al_at(G, 2), #{}),
    Cmap = xan_t9c_cmap(al_at(G, 2), al_at(G, 3), #{}),
    Gret = xan_t9c_gret(G, xan_t9c_gt_mts(Gt)),
    RetTvs = xan_t9c_ty_tvs(Gret, al_at(G, 2), nil),
    Ctx = ("constrained generic instance " ++ al_str(Nm)),
    xan_let_ok(
        (a__s(xan_t9c_check_shadow(xan_t9c_param_names(Ps0, nil), Gt, Ctx)))(ps(xan_t9c_rw_params(Ps0, Env, Tvenv, Cmap, Gt, Ctx, nil)), tl(
            xan_t9c_rw_tail(
                xan_t9c_subst_tail(al_at(G, 6), Tymap, al_at(G, 2), xan_t9c_gt_mts(Gt)),
                Env,
                Tvenv,
                Cmap,
                Gt,
                Ctx,
                RetTvs
            )
        )),
        [true | [al_at(G, 0) | [case al_null(al_at(G, 4)) of
            true -> Nm;
            false -> al_cons(Nm, al_at(G, 4))
        end | al_cons(ps, tl)]]]
    ).

%% Emit every instance a constrained generic needs, one per concrete type tuple of its constraints.
xan_t9c_emit_insts(G, Tuples, Gt, Acc) ->
    case (Tuples =:= nil orelse Tuples =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (i(xan_t9c_emit_inst(G, al_car(Tuples), Gt)))(),
                xan_t9c_emit_insts(G, al_cdr(Tuples), Gt, al_cons(i, Acc))
            )
    end.

%% Rewrite an ordinary def in place so its parameter refinements, contracts, and body call lowered targets.
xan_t9c_emit_def(F, Gt0) ->
    Gt = xan_t9c_mask_gt(Gt0, al_car(al_cdr(F))),
    Ctx = ("function " ++ al_str(xan_t9c_hdr_name(al_car(al_cdr(F))))),
    Env = xan_t9c_param_env(al_nth(2, F), #{}, xan_t9c_gt_mts(Gt)),
    xan_let_ok(
        (a__s(xan_t9c_check_shadow(xan_t9c_param_names(al_nth(2, F), nil), Gt, Ctx)))(ps(xan_t9c_rw_params(al_nth(2, F), Env, #{}, #{}, Gt, Ctx, nil)), tl(xan_t9c_rw_tail(al_cdr(al_cdr(al_cdr(F))), Env, #{}, #{}, Gt, Ctx, nil))),
        [true | [al_car(F) | [al_car(al_cdr(F)) | al_cons(ps, tl)]]]
    ).

%% Remove one definition's own type parameter names from the modelled-type set.
xan_t9c_mask_mts(Names, Mts) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> Mts;
        false -> case al_truthy(xan_name_sym_p(al_car(Names))) of
            true -> xan_t9c_mask_mts(al_cdr(Names), maps:remove(xan_t9c_lc(al_car(Names)), Mts));
            false -> case (al_pairp(al_car(Names)) andalso
                is_atom(al_car(al_car(Names))) andalso
                (not al_null(al_car(al_car(Names))))) of
                true -> xan_t9c_mask_mts(al_cdr(Names), maps:remove(xan_t9c_lc(al_car(al_car(Names))), Mts));
                false -> xan_t9c_mask_mts(al_cdr(Names), Mts)
            end
        end
    end.

%% Table of one definition: inside a parameterized def its own type variables shadow any declared type of
%% the same name, so `(def (id a) ((x a)) -> a x)` never reads `a` as a declared struct and selects its impl.
xan_t9c_mask_gt(Gt, Hdr) ->
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xan_proper_list_p(Hdr)) andalso
        al_pairp(al_cdr(Hdr)))) of
        true -> Gt;
        false ->
            al_vec([
                al_at(Gt, 0),
                al_at(Gt, 1),
                al_at(Gt, 2),
                al_at(Gt, 3),
                al_at(Gt, 4),
                al_at(Gt, 5),
                al_at(Gt, 6),
                al_at(Gt, 7),
                xan_t9c_mask_mts(al_cdr(Hdr), xan_t9c_gt_mts(Gt)),
                al_at(Gt, 9),
                al_at(Gt, 10),
                al_at(Gt, 11)
            ])
    end.

%% Rewrite one top-level form at a time, replacing trait and impl blocks and constrained generics with lowerings.
xan_t9c_emit_loop(Forms, Gt, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                is_atom(al_car(F)))) of
                true -> xan_t9c_emit_loop(al_cdr(Forms), Gt, al_cons(F, Acc));
                false -> case (al_car(F) =:= trait) of
                    true -> xan_t9c_emit_loop(al_cdr(Forms), Gt, Acc);
                    false -> case ((al_car(F) =:= impl) andalso al_truthy(xan_t9c_pimpl_form_p(F))) of
                        true -> xan_t9c_emit_loop(al_cdr(Forms), Gt, Acc);
                        false -> case (al_car(F) =:= impl) of
                            true -> Trlc = xan_t9c_lc(al_car(al_car(al_cdr(F)))),
                            Tylc = xan_t9c_ty_key(al_nth(1, al_car(al_cdr(F)))),
                            Trec = maps:get(Trlc, xan_t9c_gt_traits(Gt), nil),
                            xan_let_ok(
                                (ds(xan_t9c_emit_impl(al_at(Trec, 2), Trlc, Tylc, xan_t9c_gt_implmeth(Gt), Gt, nil)))(),
                                xan_t9c_emit_loop(al_cdr(Forms), Gt, xan_rev_append(ds, Acc))
                            );
                            false -> case (al_truthy(xan_def_head_p(al_car(F))) andalso
                                (xan_proper_list_len(F) >= 4) andalso
                                al_truthy(xan_t9c_constrained_hdr_p(al_car(al_cdr(F))))) of
                                true -> G = maps:get(xan_t9c_lc(xan_t9c_hdr_name(al_car(al_cdr(F)))), xan_t9c_gt_gmap(Gt), nil),
                                xan_let_ok(
                                    (a__raw(xan_t9c_check_generic_raw(G, Gt)))(is(xan_t9c_emit_insts(G, maps:get(xan_t9c_lc(al_at(G, 1)), xan_t9c_gt_imap(Gt), nil), Gt, nil))),
                                    xan_t9c_emit_loop(al_cdr(Forms), Gt, xan_rev_append(is, Acc))
                                );
                                false -> case (al_truthy(xan_def_head_p(al_car(F))) andalso
                                    (xan_proper_list_len(F) >= 4) andalso
                                    al_truthy(xan_proper_list_p(al_nth(2, F)))) of
                                    true -> xan_let_ok((nf(xan_t9c_emit_def(F, Gt)))(), xan_t9c_emit_loop(al_cdr(Forms), Gt, al_cons(nf, Acc)));
                                    false -> xan_t9c_emit_loop(al_cdr(Forms), Gt, al_cons(F, Acc))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Seed the return-type table from the program's plain defs, keeping every readable declared return type.
xan_t9c_rmap_defs(Keys, Defret, Rmap) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Rmap;
        false ->
            V = maps:get(al_car(Keys), Defret, nil),
            xan_t9c_rmap_defs(
                al_cdr(Keys),
                Defret,
                al_put(Rmap, al_car(Keys), case al_truthy(xan_t9c_type_expr_p(V)) of
                    true -> V;
                    false -> nil
                end)
            )
    end.

%% Index the lowered impl functions with their concrete return types, so callers infer through a trait call.
xan_t9c_rmap_impls(Keys, Implmeth, Rmap) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Rmap;
        false ->
            R = maps:get(al_car(Keys), Implmeth, nil),
            xan_t9c_rmap_impls(
                al_cdr(Keys),
                Implmeth,
                al_put(Rmap, xan_t9c_lc(al_at(R, 5)), case al_truthy(xan_t9c_type_expr_p(al_at(R, 2))) of
                    true -> al_at(R, 2);
                    false -> nil
                end)
            )
    end.

%% Index every monomorphic instance with its substituted return type.
xan_t9c_rmap_insts(G, Tuples, Rmap, Mts) ->
    case (Tuples =:= nil orelse Tuples =:= []) of
        true -> Rmap;
        false ->
            Rt = xan_t9c_subst_ty(xan_t9c_gret(G, Mts), xan_t9c_bind_tymap(al_at(G, 2), al_car(Tuples), #{})),
            xan_t9c_rmap_insts(
                G,
                al_cdr(Tuples),
                al_put(Rmap, xan_t9c_lc(xan_t9c_inst_name(al_at(G, 1), al_car(Tuples))), case al_truthy(xan_t9c_type_expr_p(Rt)) of
                    true -> Rt;
                    false -> nil
                end),
                Mts
            )
    end.

%% Build the instance table of every constrained generic, bounding how many instances one program may demand.
xan_t9c_build_imap(Gkeys, Gmap, Impltypes, Imap, Rmap, Total, Mts) ->
    case (Gkeys =:= nil orelse Gkeys =:= []) of
        true -> [true | al_cons(Imap, Rmap)];
        false ->
            G = maps:get(al_car(Gkeys), Gmap, nil),
            xan_let_ok(
                (a__c(xan_t9c_check_constraints(al_at(G, 3), Impltypes, al_at(G, 1))))(),
                case (xan_t9c_tuple_count(al_at(G, 3), Impltypes, 1, 64) > 64) of
                    true -> al_cons(nil, "Too many monomorphic instances of constrained generics (limit 64)");
                    false ->
                        Tuples = xan_t9c_tuples(al_at(G, 3), Impltypes),
                        N = al_wrap((Total + xan_proper_list_len(Tuples))),
                        case (N > 64) of
                            true -> al_cons(nil, "Too many monomorphic instances of constrained generics (limit 64)");
                            false ->
                                xan_t9c_build_imap(
                                    al_cdr(Gkeys),
                                    Gmap,
                                    Impltypes,
                                    al_put(Imap, al_car(Gkeys), Tuples),
                                    xan_t9c_rmap_insts(G, Tuples, Rmap, Mts),
                                    N,
                                    Mts
                                )
                        end
                end
            )
    end.

%% Size of one generic's instance product, saturating at `cap` so a huge count is reported, never built.
xan_t9c_tuple_count(Trs, Impltypes, Acc, Cap) ->
    case (Trs =:= nil orelse Trs =:= []) of
        true -> Acc;
        false -> case (Acc > Cap) of
            true -> Acc;
            false -> xan_t9c_tuple_count(
                al_cdr(Trs),
                Impltypes,
                al_wrap((Acc * xan_proper_list_len(xan_t9c_intersect_types(al_car(Trs), Impltypes)))),
                Cap
            )
        end
    end.

%% Stable partition putting every trait declaration ahead of the rest of the program. Module flattening
%% hoists whole modules above the top level, so without this a module's impl or constrained generic could be
%% collected before the top-level trait it names. Traits keep their order among themselves, so a `:super`
%% still has to name a trait declared before it.
xan_t9c_traits_first(Forms) ->
    xan_append_fast(xan_t9c_pick_traits(Forms, true, nil), xan_t9c_pick_traits(Forms, nil, nil)).

%% One side of the trait partition: `want` selects the trait declarations, its negation everything else.
xan_t9c_pick_traits(Forms, Want, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            IsTr = case al_pairp(al_car(Forms)) of
                true ->
                    case al_truthy(xan_proper_list_p(al_car(Forms))) of
                        true ->
                            (is_atom(al_car(al_car(Forms))) andalso (al_car(al_car(Forms)) =:= trait));
                        false -> nil
                    end;
                false -> nil
            end,
            xan_t9c_pick_traits(
                al_cdr(Forms),
                Want,
                case ((al_truthy(Want) andalso al_truthy(IsTr)) orelse
                    ((Want =:= nil orelse Want =:= []) andalso (not al_truthy(IsTr)))) of
                    true -> al_cons(al_car(Forms), Acc);
                    false -> Acc
                end
            )
    end.

%% Desugar Wave-T9C traits, impls, and constrained generics into ordinary verifiable functions, or fail closed.
%% It runs after module flattening and thread expansion, so every trait, impl, method and constrained generic
%% it sees already carries its module-qualified name and every threaded receiver is explicit. `nts` holds the newtypes
%% over a modelled scalar, which carry impls on their own nominal key.
xan_t9c_desugar(Forms0, Nts) ->
    case (not al_truthy(xan_t9c_present_p(Forms0))) of
        true -> al_cons(true, Forms0);
        false ->
            xan_let_ok(
                (forms1(al_cons(true, Forms0)))(),
                begin
                    Forms = xan_t9c_traits_first(xan_norm_struct_forms(forms1, nil)),
                    Bad = xan_t9c_scan_reserved([Forms]),
                    case (not (Bad =:= nil orelse Bad =:= [])) of
                        true -> xan_err_cat("Reserved Wave-T9C name is not allowed in source: ", Bad);
                        false ->
                            Mts = xan_t9c_mts(Forms, Nts),
                            Sops = xan_t9c_sops(Forms, #{}),
                            xan_let_ok(
                                (c(xan_t9c_collect_loop(Forms, #{}, #{}, #{}, #{}, #{}, #{}, #{}, #{}, Mts)))(),
                                begin
                                    Traits = al_at(c, 0),
                                    Mmap = al_at(c, 1),
                                    Gmap = al_at(c, 5),
                                    Defret = al_at(c, 6),
                                    Smap = al_at(c, 7),
                                    xan_let_ok(
                                        (pis(xan_t9c_collect_pimpls(Forms, Traits, nil)))(a__po(xan_t9c_check_pimpl_overlap(pis, #{})), pst(
                                            xan_t9c_pimpl_fix(
                                                pis,
                                                xan_t9c_collect_demand([Forms], nil),
                                                Traits,
                                                al_vec([al_at(c, 2), al_at(c, 3), al_at(c, 4), 0, nil, nil, #{}]),
                                                Mts,
                                                xan_t9c_pimpl_depth_cap()
                                            )
                                        )),
                                        begin
                                            Implset = al_at(pst, 0),
                                            Implmeth = al_at(pst, 1),
                                            Impltypes = al_at(pst, 2),
                                            Geninsts = lists:reverse(al_at(pst, 5)),
                                            xan_let_ok(
                                                (a__c1(xan_t9c_check_name_clashes(maps:keys(Mmap), Defret, "Trait method")))(a__c2(xan_t9c_check_name_clashes(maps:keys(Gmap), Defret, "Constrained generic")), a__c3(xan_t9c_check_name_clashes(maps:keys(Mmap), Gmap, "Trait method")), a__c4(xan_t9c_check_super_impls(maps:keys(Traits), Traits, Impltypes, Implset)), im(
                                                    xan_t9c_build_imap(
                                                        maps:keys(Gmap),
                                                        Gmap,
                                                        Impltypes,
                                                        #{},
                                                        xan_t9c_rmap_sops(
                                                            maps:keys(Sops),
                                                            Sops,
                                                            xan_t9c_rmap_impls(maps:keys(Implmeth), Implmeth, xan_t9c_rmap_defs(maps:keys(Defret), Defret, #{}))
                                                        ),
                                                        0,
                                                        Mts
                                                    )
                                                )),
                                                begin
                                                    Tsigs = xat9_signatures(Forms, #{}),
                                                    Aerr = xat9_alias_error(Tsigs),
                                                    case al_truthy(Aerr) of
                                                        true -> al_cons(nil, Aerr);
                                                        false ->
                                                            Gt = al_vec([
                                                                Traits,
                                                                Mmap,
                                                                Implset,
                                                                Implmeth,
                                                                Impltypes,
                                                                Gmap,
                                                                al_cdr(im),
                                                                al_car(im),
                                                                Mts,
                                                                Smap,
                                                                xan_t9c_pmap(Forms, #{}),
                                                                Tsigs
                                                            ]),
                                                            xan_let_ok(
                                                                (main(xan_t9c_emit_loop(Forms, Gt, nil)))(gen(xan_t9c_emit_geninsts(Geninsts, Gt, nil))),
                                                                al_cons(true, xan_append_fast(gen, main))
                                                            )
                                                    end
                                                end
                                            )
                                        end
                                    )
                                end
                            )
                    end
                end
            )
    end.

%% Carry the result types of the operations a struct or data declaration generates into the return-type
%% table, never over a type a definition of the same name already supplied.
xan_t9c_rmap_sops(Keys, Sops, Rmap) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Rmap;
        false ->
            xan_t9c_rmap_sops(
                al_cdr(Keys),
                Sops,
                case al_null(al_map_get_or(Rmap, al_car(Keys), nil)) of
                    true -> al_put(Rmap, al_car(Keys), maps:get(al_car(Keys), Sops, nil));
                    false -> Rmap
                end
            )
    end.

%% Prepare & audit parsed AST forms -> (cons t (vec smap dmap vmap defuns fnmap laws tsigs cg sopmap recursion tmap norm-amap allowed effects)) | (cons nil err)
xan_prepare_forms(RawForms0) ->
    xan_let_ok((rf(xan_t21_refine_desugar(RawForms0)))(), xan_prepare_forms_1(rf)).

%% Prepare & audit forms after the Wave-T21 refinement front end (see `xan-prepare-forms`).
xan_prepare_forms_1(RawForms0) ->
    StructForms = xan_norm_struct_forms(RawForms0, nil),
    Nts = xan_t21a_nominal_scalars(StructForms),
    xan_let_ok(
        (t21af(xan_t21a_desugar(StructForms)))(t18f(xan_t18a_desugar(t21af)), nforms(
            case al_truthy(xan_mnorm_needed_p(t18f, nil)) of
                true -> xan_mnorm_eval(t18f, nil);
                false -> al_cons(true, t18f)
            end
        ), flat(xan_flatten_modules(nforms)), threaded(xan_expand_thread_forms(flat)), t21f(
            case al_truthy(xat21_has_dyn_p([threaded])) of
                true -> xan_t21_dyn_desugar(threaded, nforms, xan_t18b_compute_reach(threaded), Nts);
                false -> al_cons(true, threaded)
            end
        ), t18bf(xan_t18b_desugar(t21f)), t15f(xan_t15_desugar(t18bf)), forms(xan_t9c_desugar(t15f, Nts)), tav(xan_collect_type_arities(forms, #{}, #{}, nil, #{})), rr(xan_t12_collect_refines(al_at(tav, 2), al_at(tav, 0), al_at(tav, 1), #{})), rawmap(xan_t12_inherit_refines(al_at(tav, 2), xan_t12_max_ref_depth(), al_cdr(rr), al_car(rr))), a__ar(xan_t12_check_alias_refines(al_at(tav, 2), al_cdr(rr), rawmap)), namap0(xan_validate_and_norm_aliases(al_at(tav, 2), al_at(tav, 0), al_cdr(rr))), norm_amap(xan_t12_attach_refines(al_at(tav, 2), rawmap, namap0, #{})), dv(
            xan_collect_decls(
                forms,
                al_at(tav, 0),
                'norm-amap',
                #{},
                nil,
                #{},
                #{},
                nil,
                #{},
                nil,
                #{},
                #{},
                #{}
            )
        )),
        begin
            Tmap = al_at(tav, 0),
            Smap = al_at(dv, 0),
            Snames = al_at(dv, 1),
            Dmap = al_at(dv, 2),
            Vmap = al_at(dv, 3),
            Defuns = al_at(dv, 4),
            Fnmap = al_at(dv, 5),
            Laws = al_at(dv, 6),
            Effects = al_at(dv, 7),
            Allowed = al_at(dv, 8),
            xan_let_ok(
                (a__a1(xan_audit_all_defuns(Defuns, Allowed, Effects, Dmap, Smap, Vmap, Tmap, 'norm-amap')))(a__a2(xan_audit_all_laws(Laws, Allowed, Effects, Dmap, Smap, Vmap, #{}, Tmap, 'norm-amap'))),
                begin
                    Cg = xan_build_cg(Defuns, Fnmap, #{}),
                    Recursion = xan_cg_scan_typed(Defuns, Cg, #{}),
                    xan_let_ok(
                        (tsigs(xan_build_tsigs(Defuns, Smap, Dmap, Recursion, #{})))(),
                        al_cons(true, al_vec([
                            Smap,
                            Dmap,
                            Vmap,
                            Defuns,
                            Fnmap,
                            Laws,
                            tsigs,
                            Cg,
                            xan_build_sopmap(Snames, Smap, #{}),
                            Recursion,
                            Tmap,
                            'norm-amap',
                            Allowed,
                            Effects
                        ]))
                    )
                end
            )
        end
    ).

%% Master Verification Entrypoint for parsed AST forms
%% Returns (cons t (vec defun-cnt spec-cnt law-cnt vc-cnt cert-cnt)) | (cons nil err-msg)
xan_verify_forms(RawForms) ->
    xan_let_ok(
        (p(xan_prepare_forms(RawForms)))(),
        begin
            Smap = al_at(p, 0),
            Dmap = al_at(p, 1),
            Vmap = al_at(p, 2),
            Defuns = al_at(p, 3),
            Fnmap = al_at(p, 4),
            Laws = al_at(p, 5),
            Tsigs = al_at(p, 6),
            Cg = al_at(p, 7),
            Sopmap = al_at(p, 8),
            Tmap = al_at(p, 10),
            NormAmap = al_at(p, 11),
            xan_let_ok(
                (a__cv(xan_t12_check_call_vlens(Defuns, Fnmap)))(a__ec(xan_t12_check_eff_ctors_in(Defuns, Sopmap, Vmap, Smap, Dmap, Tsigs)), vd(
                    xan_verify_all_defuns(
                        Defuns,
                        Smap,
                        Dmap,
                        Vmap,
                        Fnmap,
                        Tsigs,
                        Cg,
                        Sopmap,
                        al_at(p, 9),
                        Tmap,
                        NormAmap,
                        0,
                        0,
                        0
                    )
                ), vl(xan_verify_all_laws(Laws, Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, Sopmap, Tmap, NormAmap, 0, 0, 0))),
                al_cons(true, al_vec([
                    xan_proper_list_len(Defuns),
                    al_at(vd, 0),
                    al_at(vl, 0),
                    al_wrap((al_at(vd, 1) + al_at(vl, 1))),
                    al_wrap((al_at(vd, 2) + al_at(vl, 2)))
                ]))
            )
        end
    ).

%% Parse an Alien source string with pure try-parse-lisp (failing closed on floats) and run full verification.
% -spec xan_verify_source(string()) -> xan_respair().
xan_verify_source(Src) ->
    xan_let_ok((forms(xan_parse_lisp(Src)))(), xan_verify_forms(xan_t18c_erase_forms(forms, nil))).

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

