% [Alien pure view (erlang) | 237 fns, 0 structs | 0 effectful]
% effects: pmap=1
-module(alien_mod).
-export([xae_trait_key/1, xae_trait_m_key/1, xae_impl_key/2, xae_lookup_trait/2, xae_trait_of_method/2, xae_impl_fn_sym/3, xae_lookup_impl/3, xae_trait_method_rec/2, xae_impl_target_ok_p/2, xae_trait_tag_tyname/2, xae_trait_val_tyname/2, xae_trait_val_cands/2, xae_trait_cand_ok_p/2, xae_trait_pick_impl_val/4, xae_trait_name_cands/1, xae_trait_pick_impl/3, xae_trait_resolve_name/3, xae_trait_resolve_val/3, xae_tyname_sub_p/2, xae_tyname_join/2, xae_trait_val_fits_p/3, xae_trait_arg_key/3, xae_trait_join_keys/6, xae_trait_disp_key_trec/6, xae_trait_disp_key/5, xae_impl_par_key/2, xae_trait_sat_chk/6, xae_map_first_val/1, xae_trait_desc_head/2, xae_trait_desc_chk/7, xae_trait_tup_chk/8, xae_trait_slots_chk/8, xae_trait_user_par_chk/6, xae_trait_par_chk/4, xae_trait_supers_of/2, xae_trait_super_par_chk/3, xae_trait_param_want/4, xae_trait_chk_arg_loop/8, xae_trait_chk_arg_tys_trec/6, xae_trait_chk_arg_tys/5, xae_make_trait_disp/4, xae_parse_trait_hdr/2, xae_trait_self_idx/3, xae_trait_chk_params/5, xae_trait_cap_form_p/1, xae_trait_chk_contracts/3, xae_parse_trait_method/5, xae_trait_split_ctrs/2, xae_parse_trait_default/5, xae_list_head/2, xae_parse_trait_methods/6, xae_trait_register_methods/3, xae_trait_chk_free/3, xae_trait_chk_method_mods/2, xae_super_kw_p/1, xae_trait_body_items/1, xae_trait_item_head/1, xae_super_spec_entries/1, xae_parse_super_entries/5, xae_trait_split_super/3, xae_trait_chk_supers/3, xae_trait_chk_defaults/5, xae_eval_trait/2, xae_subst_tparam/3, xae_eff_names/2, xae_eff_member_p/2, xae_eff_subset_p/2, xae_eff_same_p/2, xae_eff_set/1, xae_eff_drop_pure/2, xae_eff_sub_spec_p/2, xae_ty_same_p/2, xae_ty_list_flows_p/3, xae_evar_key/1, xae_ty_args_flows_p/3, xae_fn_ty_flows_p/3, xae_ty_flows_p/3, xae_eff_union_arg/2, xae_syms_of/2, xae_ty_list_join/4, xae_ty_join/3, xae_evar_pol_or/2, xae_evar_flip/1, xae_evar_mark/4, xae_evar_walk_l/6, xae_evar_walk_args/8, xae_evar_walk/6, xae_evar_list/3, xae_evar_register/4, xae_evar_effps/2, xae_evar_expand/4, xae_field_types/2, xae_variant_field_types/2, xae_defun_cap_spec/1, xae_type_has_unique_p/1, xae_params_have_unique_p/1, xae_type_list_has_unique_p/2, xae_trait_chk_unique/4, xae_impl_def_head_p/1, xae_impl_chk_arity/5, xae_type_tree_proper_p/1, xae_struct_ref_type_p/1, xae_type_unstruct/1, xae_type_unstruct_list/2, xae_impl_sig_type/3, xae_impl_chk_type/11, xae_impl_chk_param_types/9, xae_params_bind_result_p/1, xae_trait_ctr_binds/3, xae_trait_wrap_preds/3, xae_trait_ctr_preds/4, xae_impl_chk_ret_pred/9, xae_t12_sig_pred/3, xae_trait_chk_ctr_capture/7, xae_trait_capture_hit/5, xae_trait_capture_key/3, xae_impl_build_method/8, xae_impl_methods_loop/9, xae_subst_param_types/4, xae_trait_default_form/3, xae_impl_fill_defaults/8, xae_trait_all_default_p/1, xae_impl_chk_supers/4, xae_impl_defer_supers/4, xae_impl_chk_pending/2, xae_t15_chk_pending/2, xae_impl_finish/8, xae_impl_chk_complete/4, xae_eval_impl/2, xae_impl_par_form_p/1, xae_impl_plain_hdr_p/2, xae_impl_par_ctor/2, xae_impl_par_chk_cons/4, xae_impl_first_unknown_trait/2, xae_impl_par_targs/6, xae_impl_par_chk_used/4, xae_impl_par_traits/3, xae_eval_impl_par/2, xae_tcon_params_of/3, xae_tcon_spec/3, xae_validate_constraint_traits/4, xae_validate_constraints/3, xae_tcon_chk_traits/4, xae_tcon_arg_vals/3, xae_tcon_bind_key/3, xae_tcon_bind_loop/5, xae_tcon_vals_chk/4, xae_tcon_val_traits_chk/4, xae_tcon_check_one/3, xae_tcon_check/3, xae_tcon_traits_of/2, xae_tcon_has_trait_p/2, xae_trait_closure/3, xae_tcall_pmap/5, xae_tcall_drop_let/2, xae_tcall_drop_params/2, xae_tcall_chk_args/4, xae_tcall_chk_call/4, xae_tcall_walk/3, xae_tcall_walk_let_bnds/5, xae_tcall_walk_cond/3, xae_tcall_walk_case/3, xae_tcall_drop_pat_loop/3, xae_tcall_drop_pat/3, xae_tcall_walk_match_cls/4, xae_tcall_walk_qq/4, xae_tcall_walk_one/3, xae_tcall_chk_body/5, xae_chk_not_trait_method/2, xae_xat_hex/1, xae_xat_sanitize_loop/4, xae_xat_sanitize/1, xae_xat_hex_val/1, xae_xat_unsanitize_loop/4, xae_xat_helper_trait/1, xae_xat_impl_name/3, xae_xat_rfind_loop/4, xae_xat_rfind/2, xae_xat_split_us/4, xae_xat_impls_all_p/3, xae_xat_spec_tys_ok_p/3, xae_xat_comp_type/2, xae_xat_comp_prim/2, xae_xat_comp_decl/2, xae_xat_comp_types/3, xae_xat_spec_lookup/2, xae_xat_heads/2, xae_xat_heads_l/2, xae_xat_heads_all/1, xae_xat_ty_known_p/2, xae_xat_tp_inferable_p/4, xae_xat_chk_cons/5, xae_xat_decl_tyname/3, xae_xat_dvar_owner/2, xae_xat_quote_ty/1, xae_xat_all_ty_p/2, xae_xat_call_ret_ty/3, xae_xat_shadow_params/4, xae_xat_pat_push/2, xae_xat_shadow_pat_loop/3, xae_xat_shadow_pat/3, xae_xat_trait_param_want/4, xae_xat_chk_trait_args/7, xae_xat_chk_gen_tp_ty/6, xae_xat_chk_gen_impls/5, xae_xat_arg_key/3, xae_xat_join_keys/6, xae_xat_disp_ty/7, xae_xat_audit_call/6, xae_xat_audit_args/5, xae_xat_audit_thread/6, xae_xat_audit_case_cls/4, xae_xat_audit_cond_cls/6, xae_xat_audit_match_cls/5, xae_xat_audit_let_bnds/6, xae_xat_audit_qq/5, xae_xat_audit_form/4, xae_xat_audit_seq/4, xae_xat_audit_def_parts/8]).

%% Registry key of a declared trait record inside the struct/type metadata map.
% -spec xae_trait_key(string()) -> atom().
xae_trait_key(Nm) ->
    al_sym(("__trait:" ++ Nm)).

%% Registry key mapping one trait method name back to the trait that declares it.
% -spec xae_trait_m_key(string()) -> atom().
xae_trait_m_key(Nm) ->
    al_sym(("__trait_m:" ++ Nm)).

%% Registry key of the method table of one (trait, concrete type) impl.
% -spec xae_impl_key(string(), string()) -> atom().
xae_impl_key(Tr, Ty) ->
    al_sym(("__impl:" ++ Tr ++ ":" ++ Ty)).

%% Reads a registered trait record #(name tparam methods), or nil when no trait owns the name.
% -spec xae_lookup_trait(string(), any()) -> any().
xae_lookup_trait(Nm, Smap) ->
    maps:get(xae_trait_key(Nm), Smap, nil).

%% Reads the trait that declares a method name, or nil when the symbol is not a trait method.
% -spec xae_trait_of_method(string(), any()) -> any().
xae_trait_of_method(Nm, Smap) ->
    maps:get(xae_trait_m_key(Nm), Smap, nil).

%% Global binding symbol holding one impl method's closure. The `__xae_b_` prefix is rejected in user source, so
%% the binding is unforgeable, and keeping the closure in the binding map (not in the type registry) leaves the
%% registry pure data that can cross an OS-thread actor snapshot.
% -spec xae_impl_fn_sym(string(), string(), string()) -> atom().
xae_impl_fn_sym(Tr, Ty, M) ->
    al_sym(("__xae_b_impl:" ++ Tr ++ ":" ++ Ty ++ ":" ++ M)).

%% Reads the method-name set of one impl, or nil when the type does not implement the trait.
% -spec xae_lookup_impl(string(), string(), any()) -> any().
xae_lookup_impl(Tr, Ty, Smap) ->
    maps:get(xae_impl_key(Tr, Ty), Smap, nil).

%% Finds one method record #(name params ret eff self-idx arity) of a trait by lowercase method name.
% -spec xae_trait_method_rec(any(), string()) -> any().
xae_trait_method_rec(Ms, Nm) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (al_at(al_car(Ms), 0) =:= Nm) of
            true -> al_car(Ms);
            false -> case (xae_base_name(al_at(al_car(Ms), 0)) =:= xae_base_name(Nm)) of
                true -> al_car(Ms);
                false -> xae_trait_method_rec(al_cdr(Ms), Nm)
            end
        end
    end.

%% Impl targets are the five primitive type names, the Wave-T11 numeric types int and num, and any struct or data
%% type already declared.
% -spec xae_impl_target_ok_p(string(), any()) -> boolean().
xae_impl_target_ok_p(Ty, Smap) ->
    ((Ty =:= "i64") orelse
        (Ty =:= "f64") orelse
        (Ty =:= "str") orelse
        (Ty =:= "sym") orelse
        (Ty =:= "bool") orelse
        (Ty =:= "int") orelse
        (Ty =:= "num") orelse
        (not al_null(maps:get(al_sym(("__stype:" ++ Ty)), Smap, nil))) orelse
        (not al_null(maps:get(al_sym(("__dtype:" ++ Ty)), Smap, nil)))).

%% Maps a struct tag symbol or ADT variant tag integer back to the declared type name used for impl lookup.
% -spec xae_trait_tag_tyname(any(), any()) -> string().
xae_trait_tag_tyname(Tg, Smap) ->
    case is_atom(Tg) of
        true -> S = string:lowercase(al_str(Tg)),
        case ((al_len(S) > 9) andalso (al_sub(S, 0, 9) =:= "__struct_")) of
            true -> al_sub(S, 9, al_len(S));
            false -> "vec"
        end;
        false -> case (is_number(Tg) andalso
            (not is_float(Tg)) andalso
            al_truthy(xae_fix61p(Tg)) andalso
            (Tg >= 1000)) of
            true -> Base = (Tg - al_mod((Tg - 1000), 64)),
            Nm = maps:get(al_sym(("__data_base:" ++ al_str(Base))), Smap, nil),
            case is_list(Nm) of
                true -> Nm;
                false -> "vec"
            end;
            false -> "vec"
        end
    end.

%% Concrete type name a value dispatches on: the five primitives plus the declared struct/data type of a tagged
%% instance (a BigInt names int). t and nil dispatch as bool (never as sym), matching the typechecker's view of
%% boolean literals. A persistent vector names pvec, never vec, since the compiler types it `(pvec T)`.
% -spec xae_trait_val_tyname(any(), any()) -> string().
xae_trait_val_tyname(V, Smap) ->
    case (V =:= nil orelse V =:= []) of
        true -> "bool";
        false -> case (V =:= true) of
            true -> "bool";
            false -> case is_float(V) of
                true -> "f64";
                false -> case is_number(V) of
                    true -> case al_truthy(xae_fix61p(V)) of
                        true -> "i64";
                        false -> "int"
                    end;
                    false -> case is_list(V) of
                        true -> "str";
                        false -> case is_atom(V) of
                            true -> "sym";
                            false -> case al_truthy(xae_raw_struct_p(V)) of
                                true -> Iv = xae_raw_struct_inner(V),
                                case (al_len(Iv) >= 1) of
                                    true -> xae_trait_tag_tyname(al_at(Iv, 0), Smap);
                                    false -> xae_type_name(V)
                                end;
                                false -> case (al_truthy(xae_plain_vec_p(V)) andalso al_truthy(al_vecp(V))) of
                                    true -> "pvec";
                                    false -> case al_truthy(xae_plain_vec_p(V)) of
                                        true -> case (al_len(V) >= 1) of
                                            true -> xae_trait_tag_tyname(al_at(V, 0), Smap);
                                            false -> xae_type_name(V)
                                        end;
                                        false -> xae_type_name(V)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Wave-T11 most-specific-impl rule. A value may dispatch to several impl keys; the candidates are listed most
%% specific first and the first registered impl wins: an exact i64 or f64 impl beats int, int beats num (a BigInt
%% starts at int and falls back to an i64 impl last, whose parameter guard then reports the i64 overflow as before),
%% nil is a bool before it is the empty list, and a cons is a list (only when it is a proper list, see
%% xae-trait-cand-ok-p) before it is a pair. A persistent vector is only a pvec: as in compiled code, an impl over
%% `(vec a)` never answers it.
xae_trait_val_cands(V, Smap) ->
    case (V =:= nil orelse V =:= []) of
        true -> ["bool", "list"];
        false -> case (V =:= true) of
            true -> ["bool"];
            false -> case is_float(V) of
                true -> ["f64", "num"];
                false -> case is_number(V) of
                    true -> case al_truthy(xae_fix61p(V)) of
                        true -> ["i64", "int", "num"];
                        false -> ["int", "num", "i64"]
                    end;
                    false -> case is_list(V) of
                        true -> ["str"];
                        false -> case is_atom(V) of
                            true -> ["sym"];
                            false -> case (is_list(V) andalso V =/= []) of
                                true -> ["list", "pair"];
                                false -> [xae_trait_val_tyname(V, Smap)]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Whether candidate key `c` really applies to the value: the list key takes nil and a cons whose cdr is nil or another
%% cons (one step, O(1), the same shallow view the `list` parameter guard takes), so a dotted `(cons 1 2)` is a pair.
% -spec xae_trait_cand_ok_p(string(), any()) -> boolean().
xae_trait_cand_ok_p(C, V) ->
    ((not (C =:= "list")) orelse
        (not (is_list(V) andalso V =/= [])) orelse
        al_null(al_cdr(V)) orelse
        al_pairp(al_cdr(V))).

%% First candidate key with a registered impl of the trait that applies to the runtime value, or nil.
% -spec xae_trait_pick_impl_val(string(), any(), any(), any()) -> any().
xae_trait_pick_impl_val(Tr, Cands, V, Smap) ->
    case (not (is_list(Cands) andalso Cands =/= [])) of
        true -> nil;
        false -> case ((not al_null(xae_lookup_impl(Tr, al_car(Cands), Smap))) andalso
            al_truthy(xae_trait_cand_ok_p(al_car(Cands), V))) of
            true -> al_car(Cands);
            false -> xae_trait_pick_impl_val(Tr, al_cdr(Cands), V, Smap)
        end
    end.

%% Static mirror of xae-trait-val-cands: the impl keys a value statically typed `ty` may select, most specific first.
% -spec xae_trait_name_cands(string()) -> any().
xae_trait_name_cands(Ty) ->
    case (Ty =:= "i64") of
        true -> ["i64", "int", "num"];
        false -> case (Ty =:= "int") of
            true -> ["int", "num"];
            false -> case (Ty =:= "f64") of
                true -> ["f64", "num"];
                false -> [Ty]
            end
        end
    end.

%% First candidate key holding a registered impl of the trait, or nil when none does.
% -spec xae_trait_pick_impl(string(), any(), any()) -> any().
xae_trait_pick_impl(Tr, Cands, Smap) ->
    case (not (is_list(Cands) andalso Cands =/= [])) of
        true -> nil;
        false -> case (not al_null(xae_lookup_impl(Tr, al_car(Cands), Smap))) of
            true -> al_car(Cands);
            false -> xae_trait_pick_impl(Tr, al_cdr(Cands), Smap)
        end
    end.

%% Impl key a statically typed value selects for a trait under the most-specific rule, or nil.
% -spec xae_trait_resolve_name(string(), string(), any()) -> any().
xae_trait_resolve_name(Tr, Ty, Smap) ->
    xae_trait_pick_impl(Tr, xae_trait_name_cands(Ty), Smap).

%% Impl key a runtime value selects for a trait under the most-specific rule, or nil.
% -spec xae_trait_resolve_val(string(), any(), any()) -> any().
xae_trait_resolve_val(Tr, V, Smap) ->
    xae_trait_pick_impl_val(Tr, xae_trait_val_cands(V, Smap), V, Smap).

%% Static numeric subtype order of type names (i64 <: int <: num, f64 <: num); any other name is only itself.
% -spec xae_tyname_sub_p(string(), string()) -> boolean().
xae_tyname_sub_p(A, B) ->
    ((A =:= B) orelse
        ((B =:= "int") andalso (A =:= "i64")) orelse
        ((B =:= "num") andalso ((A =:= "i64") orelse (A =:= "int") orelse (A =:= "f64")))).

%% Least upper bound of two type names in that order, or "" when they do not join (i64 and f64 stay a conflict).
% -spec xae_tyname_join(string(), string()) -> string().
xae_tyname_join(A, B) ->
    case al_truthy(xae_tyname_sub_p(A, B)) of
        true -> B;
        false -> case al_truthy(xae_tyname_sub_p(B, A)) of
            true -> A;
            false -> ""
        end
    end.

%% Whether a runtime value may stand where a trait signature demands type key `want`. An i64 slot takes any exact
%% integer so the impl's own parameter guard still reports a BigInt with the i64 overflow message.
% -spec xae_trait_val_fits_p(any(), string(), any()) -> boolean().
xae_trait_val_fits_p(V, Want, Smap) ->
    case case al_truthy(xae_eff_member_p(Want, xae_trait_val_cands(V, Smap))) of
        true ->
            xae_trait_cand_ok_p(Want, V);
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Want =:= "i64") andalso is_number(V))
    end.

%% Impl key of one argument for a trait: the impl it selects, else its own runtime type name.
% -spec xae_trait_arg_key(string(), any(), any()) -> string().
xae_trait_arg_key(Tr, V, Smap) ->
    K = xae_trait_resolve_val(Tr, V, Smap),
    case (K =:= nil orelse K =:= []) of
        true -> xae_trait_val_tyname(V, Smap);
        false -> K
    end.

%% Joins the impl keys of every argument a trait method declares with the trait's type variable, or "" on conflict.
% -spec xae_trait_join_keys(any(), any(), string(), string(), any(), string()) -> string().
xae_trait_join_keys(Ps, Args, Tp, Tr, Smap, Acc) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_pairp(al_cdr(P)) andalso
                is_atom(al_car(al_cdr(P))) andalso
                (not al_null(al_car(al_cdr(P)))) andalso
                (string:lowercase(al_str(al_car(al_cdr(P)))) =:= Tp)) of
                true ->
                    K = xae_trait_arg_key(Tr, al_car(Args), Smap),
                    J = case (Acc =:= "") of
                        true -> K;
                        false -> xae_tyname_join(Acc, K)
                    end,
                    case (J =:= "") of
                        true -> "";
                        false -> xae_trait_join_keys(al_cdr(Ps), al_cdr(Args), Tp, Tr, Smap, J)
                    end;
                false -> xae_trait_join_keys(al_cdr(Ps), al_cdr(Args), Tp, Tr, Smap, Acc)
            end
    end.

%% Wave-T11 order-independent dispatch: the impl is chosen from every argument declared with the trait's type
%% variable, joining their keys with the most-specific join of xae-tcon-bind-loop (fixnum with BigInt selects int,
%% an int or i64 with an f64 under a num impl selects num). When the keys do not join (or the join has no impl) the
%% self argument decides, and the argument checks then report the mismatch. Returns nil when no impl applies.
%% Fast trait dispatch helper reusing pre-fetched `trec` to avoid duplicate trait registry lookups and symbol interning.
% -spec xae_trait_disp_key_trec(any(), string(), string(), integer(), any(), any()) -> any().
xae_trait_disp_key_trec(Trec, Tr, M, Self, ArgVals, Smap) ->
    Rec = case (Trec =:= nil orelse Trec =:= []) of
        true -> nil;
        false -> xae_trait_method_rec(al_at(Trec, 2), M)
    end,
    J = case (Rec =:= nil orelse Rec =:= []) of
        true -> "";
        false -> xae_trait_join_keys(al_at(Rec, 1), ArgVals, al_at(Trec, 1), Tr, Smap, "")
    end,
    case ((not (J =:= "")) andalso (not al_null(xae_lookup_impl(Tr, J, Smap)))) of
        true -> J;
        false -> xae_trait_resolve_val(Tr, al_nth(Self, ArgVals), Smap)
    end.

%% Resolves the concrete impl type name for a trait method call via `xae-lookup-trait` and `xae-trait-disp-key-trec`.
% -spec xae_trait_disp_key(string(), string(), integer(), any(), any()) -> any().
xae_trait_disp_key(Tr, M, Self, ArgVals, Smap) ->
    xae_trait_disp_key_trec(xae_lookup_trait(Tr, Smap), Tr, M, Self, ArgVals, Smap).

%% Registry key of a parameterized impl's element constraints #(kind position-names position-traits).
% -spec xae_impl_par_key(string(), string()) -> atom().
xae_impl_par_key(Tr, Ty) ->
    al_sym(("__impl_par:" ++ Tr ++ ":" ++ Ty)).

%% Rejects a value at one parameterized-impl position whose type lacks an impl of a constraint trait, then checks the
%% selected impl's own element constraints, so `(list (list Point))` is validated down its head elements.
% -spec xae_trait_sat_chk(any(), string(), any(), string(), string(), any()) -> boolean().
xae_trait_sat_chk(V, Tpn, Traits, Tr, Key, Smap) ->
    case (not (is_list(Traits) andalso Traits =/= [])) of
        true -> true;
        false ->
            K = xae_trait_resolve_val(al_car(Traits), V, Smap),
            case (K =:= nil orelse K =:= []) of
                true -> xae_raise(("Type error: type " ++ xae_trait_val_tyname(V, Smap) ++ " does not implement trait " ++ al_car(Traits) ++ " (required by type parameter " ++ Tpn ++ " of impl " ++ Tr ++ " for " ++ Key ++ ")"));
                false ->
                    xae_trait_par_chk(al_car(Traits), K, V, Smap),
                    xae_trait_sat_chk(V, Tpn, al_cdr(Traits), Tr, Key, Smap)
            end
    end.

%% First value of a host map or wrapped nan-map (enumerating its keys), or the unbound sentinel when it is empty.
xae_map_first_val(M) ->
    Ks = maps:keys(case al_truthy(xae_nan_map_p(M)) of
    true -> xae_nan_map_base(M);
    false -> M
end),
    case (is_list(Ks) andalso Ks =/= []) of
        true -> maps:get(al_car(Ks), case al_truthy(xae_nan_map_p(M)) of
    true -> xae_nan_map_base(M);
    false -> M
end, nil);
        false -> case (al_truthy(xae_nan_map_p(M)) andalso al_pairp(xae_nan_map_entries(M))) of
            true -> al_cdr(al_car(xae_nan_map_entries(M)));
            false -> 'xae-unbound-sentinel'
        end
    end.

%% Head element a container-shaped slot is probed through (list car, vec/pvec slot 0, first map value), or the unbound
%% sentinel for an empty or mis-shaped container.
% -spec xae_trait_desc_head(atom(), any()) -> any().
xae_trait_desc_head(Kind, X) ->
    case (Kind =:= list) of
        true -> case (is_list(X) andalso X =/= []) of
            true -> al_car(X);
            false -> 'xae-unbound-sentinel'
        end;
        false -> case (Kind =:= map) of
            true -> case al_truthy(xae_mapp(X)) of
                true -> xae_map_first_val(X);
                false -> 'xae-unbound-sentinel'
            end;
            false -> case al_truthy(al_vecp(X)) of
                true -> al_vec_get_or(X, 0, 'xae-unbound-sentinel');
                false -> case (al_truthy(xae_plain_vec_p(X)) andalso (al_len(X) > 0)) of
                    true -> al_at(X, 0);
                    false -> 'xae-unbound-sentinel'
                end
            end
        end
    end.

%% Checks one slot value against its descriptor (see xae-gslot-desc). Directly typed positions (a bare parameter,
%% `(? u)`, the car and cdr of `(pair ...)`, tuple slots) are checked in full; a list/vec/pvec/map-valued position
%% probes only its head element (O(1) in its length); a later element is checked when dispatch reaches it.
% -spec xae_trait_desc_chk(any(), any(), any(), any(), string(), string(), any()) -> boolean().
xae_trait_desc_chk(X, D, Names, Trss, Tr, Key, Smap) ->
    case (is_number(D) andalso (D >= 0)) of
        true -> xae_trait_sat_chk(X, al_nth(D, Names), al_nth(D, Trss), Tr, Key, Smap);
        false -> case (not (is_list(D) andalso D =/= [])) of
            true -> true;
            false -> case (al_car(D) =:= opt) of
                true -> case (X =:= nil orelse X =:= []) of
                    true -> true;
                    false -> xae_trait_desc_chk(X, al_cdr(D), Names, Trss, Tr, Key, Smap)
                end;
                false -> case (al_car(D) =:= pair) of
                    true -> case (is_list(X) andalso X =/= []) of
                        true ->
                            case al_truthy(xae_trait_desc_chk(al_car(X), al_car(al_cdr(D)), Names, Trss, Tr, Key, Smap)) of
                                true ->
                                    xae_trait_desc_chk(al_cdr(X), al_cdr(al_cdr(D)), Names, Trss, Tr, Key, Smap);
                                false -> nil
                            end;
                        false -> true
                    end;
                    false -> case (al_car(D) =:= tup) of
                        true -> case al_truthy(xae_plain_vec_p(X)) of
                            true -> xae_trait_tup_chk(X, 0, al_cdr(D), Names, Trss, Tr, Key, Smap);
                            false -> true
                        end;
                        false -> H = xae_trait_desc_head(al_car(D), X),
                        case (H =:= 'xae-unbound-sentinel') of
                            true -> true;
                            false -> xae_trait_desc_chk(H, al_cdr(D), Names, Trss, Tr, Key, Smap)
                        end
                    end
                end
            end
        end
    end.

%% Checks the slots of a tuple value against per-position descriptors.
% -spec xae_trait_tup_chk(any(), integer(), any(), any(), any(), string(), string(), any()) -> boolean().
xae_trait_tup_chk(X, I, Ds, Names, Trss, Tr, Key, Smap) ->
    case ((not (is_list(Ds) andalso Ds =/= [])) orelse (I >= al_len(X))) of
        true -> true;
        false -> case al_truthy(xae_trait_desc_chk(al_at(X, I), al_car(Ds), Names, Trss, Tr, Key, Smap)) of
            true ->
                xae_trait_tup_chk(X, al_wrap((I + 1)), al_cdr(Ds), Names, Trss, Tr, Key, Smap);
            false -> nil
        end
    end.

%% Checks the field slots of a generic struct/ADT instance from slot i against their descriptors.
% -spec xae_trait_slots_chk(any(), any(), integer(), any(), any(), string(), string(), any()) -> boolean().
xae_trait_slots_chk(V, Descs, I, Names, Trss, Tr, Key, Smap) ->
    case ((not (is_list(Descs) andalso Descs =/= [])) orelse (I >= al_len(V))) of
        true -> true;
        false ->
            case al_truthy(xae_trait_desc_chk(al_at(V, I), al_car(Descs), Names, Trss, Tr, Key, Smap)) of
                true ->
                    xae_trait_slots_chk(V, al_cdr(Descs), al_wrap((I + 1)), Names, Trss, Tr, Key, Smap);
                false -> nil
            end
    end.

%% Element-constraint check of a generic struct or ADT value through its `__gslots:` descriptors.
% -spec xae_trait_user_par_chk(any(), string(), any(), any(), string(), any()) -> boolean().
xae_trait_user_par_chk(V, Key, Names, Trss, Tr, Smap) ->
    Gs = maps:get(al_sym(("__gslots:" ++ Key)), Smap, nil),
    case ((Gs =:= nil orelse Gs =:= []) orelse
        (not al_truthy(xae_plain_vec_p(V))) orelse
        (al_len(V) < 1)) of
        true -> true;
        false -> case (al_at(Gs, 0) =:= struct) of
            true -> xae_trait_slots_chk(V, al_at(Gs, 1), 1, Names, Trss, Tr, Key, Smap);
            false -> Tg = al_at(V, 0),
            Dt = maps:get(al_sym(("__dtype:" ++ Key)), Smap, nil),
            case (is_number(Tg) andalso
                (not is_float(Tg)) andalso
                (is_list(Dt) andalso Dt =/= []) andalso
                (Tg >= al_car(Dt)) andalso
                (Tg < (al_car(Dt) + al_cdr(Dt)))) of
                true -> xae_trait_slots_chk(V, al_nth((Tg - al_car(Dt)), al_at(Gs, 1)), 1, Names, Trss, Tr, Key, Smap);
                false -> true
            end
        end
    end.

%% Validates, for one value a trait dispatches through impl `key`, the element constraints of that impl and of the
%% impls the trait's supertraits select for the same value (so a `(Ord (list e))` call also meets the constraints of
%% the `(Eq (list e))` impl its supertrait needs). Wave-T11 rule: each dispatch to a parameterized impl checks the
%% values in directly typed positions in full and only the first element of each list, vector, pvec or map-valued
%% position (recursively through nested parameterized impls), so the check is O(1) in container length; any later
%% element of the wrong type is rejected when a trait method is dispatched on it. An empty container is vacuously valid.
% -spec xae_trait_par_chk(string(), string(), any(), any()) -> boolean().
xae_trait_par_chk(Tr, Key, V, Smap) ->
    Par = maps:get(xae_impl_par_key(Tr, Key), Smap, nil),
    case (Par =:= nil orelse Par =:= []) of
        true -> true;
        false ->
            Kind = al_at(Par, 0),
            Names = al_at(Par, 1),
            Trss = al_at(Par, 2),
            case (Kind =:= "list") of
                true -> xae_trait_desc_chk(V, al_cons(list, 0), Names, Trss, Tr, Key, Smap);
                false -> case ((Kind =:= "vec") orelse (Kind =:= "pvec")) of
                    true -> xae_trait_desc_chk(V, al_cons(vec, 0), Names, Trss, Tr, Key, Smap);
                    false -> case (Kind =:= "?") of
                        true -> xae_trait_desc_chk(V, al_cons(opt, 0), Names, Trss, Tr, Key, Smap);
                        false -> case (Kind =:= "pair") of
                            true -> xae_trait_desc_chk(V, [pair | al_cons(0, 1)], Names, Trss, Tr, Key, Smap);
                            false -> xae_trait_user_par_chk(V, Key, Names, Trss, Tr, Smap)
                        end
                    end
                end
            end
    end,
    xae_trait_super_par_chk(xae_trait_supers_of(Tr, Smap), V, Smap).

%% Direct supertraits of a declared trait (nil for an unknown one).
% -spec xae_trait_supers_of(string(), any()) -> any().
xae_trait_supers_of(Tr, Smap) ->
    Trec = xae_lookup_trait(Tr, Smap),
    case ((is_tuple(Trec) andalso element(1, Trec) =:= al_vec) andalso (al_len(Trec) >= 4)) of
        true -> al_at(Trec, 3);
        false -> nil
    end.

%% Runs the element-constraint check of the impl each supertrait selects for the value (a missing supertrait impl is
%% reported by the end-of-program supertrait audit instead).
% -spec xae_trait_super_par_chk(any(), any(), any()) -> boolean().
xae_trait_super_par_chk(Sups, V, Smap) ->
    case (not (is_list(Sups) andalso Sups =/= [])) of
        true -> true;
        false ->
            K = xae_trait_resolve_val(al_car(Sups), V, Smap),
            case (K =:= nil orelse K =:= []) of
                true -> true;
                false -> xae_trait_par_chk(al_car(Sups), K, V, Smap)
            end,
            xae_trait_super_par_chk(al_cdr(Sups), V, Smap)
    end.

%% Concrete type one trait method parameter demands at a dispatched call, or "" when the evaluator cannot compare
%% it against a runtime value: the trait's own type parameter resolves to the impl target, a bare primitive or
%% declared struct/data name stands for itself, and anything else (container, fn type, alias) is left to the
%% ordinary parameter guard.
% -spec xae_trait_param_want(any(), string(), string(), any()) -> string().
xae_trait_param_want(Pty, Tp, Ty, Smap) ->
    case ((not is_atom(Pty)) orelse (Pty =:= nil orelse Pty =:= [])) of
        true -> "";
        false ->
            Nm = string:lowercase(al_str(Pty)),
            case (Nm =:= Tp) of
                true -> Ty;
                false -> case (not al_null(xae_lookup_alias(Nm, Smap))) of
                    true -> "";
                    false -> case al_truthy(xae_impl_target_ok_p(Nm, Smap)) of
                        true -> Nm;
                        false -> ""
                    end
                end
            end
    end.

%% Rejects an argument whose runtime type cannot stand where the trait signature demands at a dispatched call: one
%% argument picks the impl, every comparable parameter must then fit the instantiated signature, and every
%% argument at the impl's own type is checked against a parameterized impl's element constraints.
% -spec xae_trait_chk_arg_loop(any(), any(), string(), string(), string(), string(), integer(), any()) -> boolean().
xae_trait_chk_arg_loop(Ps, Args, Tp, Ty, Tr, M, I, Smap) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> true;
        false -> P = al_car(Ps),
        V = al_car(Args),
        Want = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
            true -> xae_trait_param_want(al_car(al_cdr(P)), Tp, Ty, Smap);
            false -> ""
        end,
        case (Want =:= "") of
            true -> xae_trait_chk_arg_loop(al_cdr(Ps), al_cdr(Args), Tp, Ty, Tr, M, al_wrap((I + 1)), Smap);
            false -> case (not al_truthy(xae_trait_val_fits_p(V, Want, Smap))) of
                true -> xae_raise(("Type error: argument " ++ al_str(I) ++ " of trait method " ++ M ++ " expects " ++ Want ++ " but got " ++ xae_trait_val_tyname(V, Smap)));
                false -> case (Want =:= Ty) of
                    true -> xae_trait_par_chk(Tr, Ty, V, Smap);
                    false -> true
                end,
                xae_trait_chk_arg_loop(al_cdr(Ps), al_cdr(Args), Tp, Ty, Tr, M, al_wrap((I + 1)), Smap)
            end
        end
    end.

%% Gives a dispatched trait-method call the typechecker's argument-type diagnostic instead of the generic
%% parameter guard, so `alien-eval` rejects a mixed-type call with the same message the compiler emits.
%% Fast argument-type check reusing pre-fetched `trec` to skip redundant trait table interning.
% -spec xae_trait_chk_arg_tys_trec(any(), string(), string(), string(), any(), any()) -> boolean().
xae_trait_chk_arg_tys_trec(Trec, Tr, M, Ty, ArgVals, Smap) ->
    case (Trec =:= nil orelse Trec =:= []) of
        true -> true;
        false ->
            Rec = xae_trait_method_rec(al_at(Trec, 2), M),
            case (Rec =:= nil orelse Rec =:= []) of
                true -> true;
                false -> xae_trait_chk_arg_loop(al_at(Rec, 1), ArgVals, al_at(Trec, 1), Ty, Tr, M, 1, Smap)
            end
    end.

%% Checks dispatched trait-method arguments against the trait signature, delegating to `xae-trait-chk-arg-tys-trec`.
% -spec xae_trait_chk_arg_tys(string(), string(), string(), any(), any()) -> boolean().
xae_trait_chk_arg_tys(Tr, M, Ty, ArgVals, Smap) ->
    xae_trait_chk_arg_tys_trec(xae_lookup_trait(Tr, Smap), Tr, M, Ty, ArgVals, Smap).

%% Wraps a trait method in a dispatcher descriptor closure with pre-interned trait registry key and method symbol.
% -spec xae_make_trait_disp(string(), string(), integer(), integer()) -> xae_callable().
xae_make_trait_disp(Tr, M, Self, Ar) ->
    Desc = al_vec(['xae-trait-disp', Tr, M, Self, Ar, xae_trait_key(Tr), al_sym(M)]),
    fun() -> Desc end.

%% Validates the `(Name a)` header of a trait declaration, returning (values lowercase-name tparam).
xae_parse_trait_hdr(Hdr, Smap) ->
    case ((not (is_list(Hdr) andalso Hdr =/= [])) orelse
        (not al_truthy(xae_proper_list_p(Hdr))) orelse
        (not is_atom(al_car(Hdr))) orelse
        al_null(al_car(Hdr))) of
        true -> xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)");
        false ->
            Raw = al_str(al_car(Hdr)),
            _Sp = xae_t15_chk_no_lead_space(Raw),
            Low = string:lowercase(Raw),
            One = ((xae_proper_list_len_loop(Hdr, 0) =:= 2) andalso
                is_atom(al_car(al_cdr(Hdr))) andalso
                (not al_null(al_car(al_cdr(Hdr))))),
            Tplow = case al_truthy(One) of
                true -> string:lowercase(al_str(al_car(al_cdr(Hdr))));
                false -> ""
            end,
            case (not al_truthy(One)) of
                true -> xae_raise(("Trait error: trait " ++ Low ++ " expects exactly 1 type parameter"));
                false -> case al_truthy(xae_sym_bang_p(al_car(al_cdr(Hdr)))) of
                    true -> xae_raise(("Trait error: effect parameters are not supported in the header of trait " ++ Low));
                    false -> case al_truthy(xae_known_type_sym_p(al_car(al_cdr(Hdr)))) of
                        true -> xae_raise(("Trait error: invalid type parameter " ++ Tplow ++ " in trait " ++ Low));
                        false -> case (al_truthy(xae_sym_bang_p(al_car(Hdr))) orelse
                            al_truthy(xae_user_type_name_clash_p(al_sym(xae_base_name(Low)))) orelse
                            al_truthy(xae_t15_kw_sym_p(xae_base_name(Low))) orelse
                            (not al_truthy(xae_qual_name_ok_p(Low)))) of
                            true -> xae_raise(("Trait error: invalid trait name " ++ Low));
                            false -> case (not al_null(xae_lookup_trait(Low, Smap))) of
                                true -> xae_raise(("Trait error: duplicate trait " ++ Low));
                                false -> case ((not al_null(maps:get(al_sym(("__stype:" ++ Low)), Smap, nil))) orelse
                                    (not al_null(maps:get(al_sym(("__dtype:" ++ Low)), Smap, nil))) orelse
                                    (not al_null(xae_lookup_alias(Low, Smap)))) of
                                    true -> xae_raise(("Trait error: trait " ++ Low ++ " conflicts with an existing type"));
                                    false -> {values, Low, Tplow}
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Index of the first parameter declared with the trait's own type parameter (the dispatch position), or -1.
% -spec xae_trait_self_idx(any(), string(), integer()) -> integer().
xae_trait_self_idx(Ps, Tp, I) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> -1;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            is_atom(al_car(al_cdr(al_car(Ps)))) andalso
            (not al_null(al_car(al_cdr(al_car(Ps))))) andalso
            (string:lowercase(al_str(al_car(al_cdr(al_car(Ps))))) =:= Tp)) of
            true -> I;
            false -> xae_trait_self_idx(al_cdr(Ps), Tp, al_wrap((I + 1)))
        end
    end.

%% Validates every `(name type)` entry of a trait method signature inside the trait's type-parameter scope.
% -spec xae_trait_chk_params(any(), string(), string(), any(), any()) -> any().
xae_trait_chk_params(Ps, Mlow, Tname, Smap, Tpset) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> xae_raise(("Trait error: malformed parameter list of method " ++ Mlow ++ " in trait " ++ Tname));
            false -> P = al_car(Ps),
            case ((not (is_list(P) andalso P =/= [])) orelse
                (not (xae_proper_list_len_loop(P, 0) =:= 2)) orelse
                (not is_atom(al_car(P))) orelse
                al_null(al_car(P))) of
                true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " requires typed parameters ((x a) ...)"));
                false ->
                    xae_validate_and_expand_ret_type(al_car(al_cdr(P)), Smap, Tpset, #{}),
                    xae_trait_chk_params(al_cdr(Ps), Mlow, Tname, Smap, Tpset)
            end
        end
    end.

%% Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one.
% -spec xae_trait_cap_form_p(any()) -> boolean().
xae_trait_cap_form_p(X) ->
    case xae_sym_bang_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of true -> xae_sym_bang_p(al_car(X)); false -> nil end
    end.

%% Validates the `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses that may follow a trait method's return
%% type and effect clause, with the compiler's diagnostic for anything else.
% -spec xae_trait_chk_contracts(any(), string(), string()) -> boolean().
xae_trait_chk_contracts(Cs, Mlow, Tname) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Cs)) andalso
            al_truthy(xae_proper_list_p(al_car(Cs))) andalso
            is_atom(al_car(al_car(Cs))) andalso
            al_pairp(al_cdr(al_car(Cs))) andalso
            al_truthy(begin
                H = string:lowercase(al_str(al_car(al_car(Cs)))),
                ((H =:= "requires") orelse (H =:= "ensures") orelse (H =:= "decreases"))
            end)) of
            true -> xae_trait_chk_contracts(al_cdr(Cs), Mlow, Tname);
            false -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " has a malformed effect clause"))
        end
    end.

%% Parses one `(m ((x a) ...) -> T [!eff] [contracts ...])` trait method signature into
%% #(name params ret eff self-idx arity contracts), rejecting duplicates, names another trait already owns, and
%% signatures with no dispatchable parameter. Refined parameters and returns are kept at their base types with their
%% predicates moved into the contracts every impl inherits (`xae-t12-trait-sig`).
% -spec xae_parse_trait_method(any(), string(), string(), any(), any()) -> any().
xae_parse_trait_method(Msig, Tname, Tp, Seen, Smap) ->
    N = xae_proper_list_len_loop(Msig, 0),
    case ((not (is_list(Msig) andalso Msig =/= [])) orelse
        (not is_atom(al_car(Msig))) orelse
        al_null(al_car(Msig))) of
        true -> xae_raise(("Trait error: malformed method signature in trait " ++ Tname));
        false ->
            Mraw = al_str(al_car(Msig)),
            Mlow = string:lowercase(Mraw),
            Params = case (N >= 2) of
                true -> al_car(al_cdr(Msig));
                false -> nil
            end,
            Arrow = case (N >= 3) of
                true -> al_nth(2, Msig);
                false -> nil
            end,
            Ret = case (N >= 4) of
                true -> al_nth(3, Msig);
                false -> nil
            end,
            Tail = case (N >= 4) of
                true -> al_cdr(al_cdr(al_cdr(al_cdr(Msig))));
                false -> nil
            end,
            HasEff = case (is_list(Tail) andalso Tail =/= []) of
                true ->
                    xae_trait_cap_form_p(al_car(Tail));
                false -> nil
            end,
            Eff = case al_truthy(HasEff) of
                true -> al_car(Tail);
                false -> nil
            end,
            Ctrs = case al_truthy(HasEff) of
                true -> al_cdr(Tail);
                false -> Tail
            end,
            Tpset = xae_tparam_set([Tp], #{}),
            Owner = xae_trait_of_method(Mlow, Smap),
            case ((al_len(Mraw) =:= 0) orelse
                (not al_truthy(xae_qual_name_ok_p(Mlow))) orelse
                al_truthy(xae_sym_bang_p(al_car(Msig)))) of
                true -> xae_raise(("Trait error: invalid method name " ++ Mlow ++ " in trait " ++ Tname));
                false -> case maps:is_key(Mlow, Seen) of
                    true -> xae_raise(("Trait error: duplicate method " ++ Mlow ++ " in trait " ++ Tname));
                    false -> case (not (Owner =:= nil orelse Owner =:= [])) of
                        true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " collides with trait " ++ Owner));
                        false -> case ((N < 4) orelse (not is_atom(Arrow)) orelse (not (string:lowercase(al_str(Arrow)) =:= "->"))) of
                            true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " must declare a return type"));
                            false -> case (xae_proper_list_len_loop(Params, 0) < 1) of
                                true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " requires at least 1 parameter"));
                                false -> case al_truthy(xae_params_bind_result_p(Params)) of
                                    true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " may not name a parameter result (result names the return value in contracts)"));
                                    false -> _Rn = xae_chk_reserved_name(al_sym(Mlow)),
                                    _Ct = xae_trait_chk_contracts(Ctrs, Mlow, Tname),
                                    _Ef = xae_t18b_chk_method_eff(Eff, #{}, Mlow, Tname),
                                    _Uq = xae_trait_chk_unique(Params, Ret, Mlow, Tname),
                                    _Pc = xae_trait_chk_params(Params, Mlow, Tname, Smap, Tpset),
                                    _Rt = xae_validate_and_expand_ret_type(
                                        al_car(xae_split_ret_refinement(Ret, Smap, Tpset)),
                                        Smap,
                                        Tpset,
                                        #{}
                                    ),
                                    Self = xae_trait_self_idx(Params, Tp, 0),
                                    case (Self < 0) of
                                        true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " must take a parameter of type " ++ Tp));
                                        false ->
                                            Ds = xae_t12_trait_sig(Params, Ret, Ctrs, Smap, Tpset),
                                            al_vec([
                                                Mlow,
                                                al_at(Ds, 0),
                                                al_at(Ds, 1),
                                                Eff,
                                                Self,
                                                xae_proper_list_len_loop(Params, 0),
                                                al_at(Ds, 2)
                                            ])
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Splits the leading `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses off a default method's body.
xae_trait_split_ctrs(Xs, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_car(Xs)) andalso
        is_atom(al_car(al_car(Xs))) andalso
        (not al_null(al_car(al_car(Xs)))) andalso
        al_truthy(begin
            H = string:lowercase(al_str(al_car(al_car(Xs)))),
            ((H =:= "requires") orelse (H =:= "ensures") orelse (H =:= "decreases"))
        end)) of
        true -> xae_trait_split_ctrs(al_cdr(Xs), al_cons(al_car(Xs), Acc));
        false -> {values, lists:reverse(Acc), Xs}
    end.

%% Parses a Wave-T11 default method `(def m ((x a) ...) -> R [!eff] [contracts ...] body ...)`: its signature gets
%% every check a bodyless one gets, its body is validated in the trait's type scope, and the record gains slot 7
%% #(effect-clause-list body) that an impl omitting the method inherits. A capability form right after the return
%% type is always the effect clause, so `(def m ((x a)) -> i64 !io)` is a default with no body.
% -spec xae_parse_trait_default(any(), string(), string(), any(), any()) -> any().
xae_parse_trait_default(Dform, Tname, Tp, Seen, Smap) ->
    case ((xae_proper_list_len_loop(Dform, 0) < 3) orelse
        (not is_atom(al_car(al_cdr(Dform)))) orelse
        al_null(al_car(al_cdr(Dform)))) of
        true -> xae_raise(("Trait error: default method of trait " ++ Tname ++ " expects (def <method> ((x a) ...) -> R body ...)"));
        false ->
            After = al_cdr(al_cdr(al_cdr(Dform))),
            Tail = case ((is_list(After) andalso After =/= []) andalso al_pairp(al_cdr(After))) of
                true -> al_cdr(al_cdr(After));
                false -> nil
            end,
            HasEff = case (is_list(Tail) andalso Tail =/= []) of
                true ->
                    xae_trait_cap_form_p(al_car(Tail));
                false -> nil
            end,
            EffL = case al_truthy(HasEff) of
                true -> [al_car(Tail)];
                false -> nil
            end,
            Rest = case al_truthy(HasEff) of
                true -> al_cdr(Tail);
                false -> Tail
            end,
            {values, Ctrs, Body} = xae_trait_split_ctrs(Rest, nil),
            Sig = ([al_car(al_cdr(Dform)), al_nth(2, Dform)] ++ (xae_list_head(After, 2) ++ (EffL ++ Ctrs))),
            Rec = xae_parse_trait_method(Sig, Tname, Tp, Seen, Smap),
            case (not (is_list(Body) andalso Body =/= [])) of
                true -> xae_raise(("Trait error: default method " ++ al_at(Rec, 0) ++ " of trait " ++ Tname ++ " has no body"));
                false ->
                    _Bv = xae_validate_exprs_types(Body, Smap, xae_tparam_set([Tp], #{}), #{}),
                    al_vec([
                        al_at(Rec, 0),
                        al_at(Rec, 1),
                        al_at(Rec, 2),
                        al_at(Rec, 3),
                        al_at(Rec, 4),
                        al_at(Rec, 5),
                        al_at(Rec, 6),
                        al_vec([EffL, Body])
                    ])
            end
    end.

%% First n elements of a list (fewer when it is shorter).
% -spec xae_list_head(any(), integer()) -> any().
xae_list_head(Xs, N) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> nil;
        false -> al_cons(al_car(Xs), xae_list_head(al_cdr(Xs), al_wrap((N - 1))))
    end.

%% Parses every method signature or default method of a trait declaration in order, threading the duplicate set.
% -spec xae_parse_trait_methods(any(), string(), string(), any(), any(), any()) -> any().
xae_parse_trait_methods(Sigs, Tname, Tp, Seen, Smap, Acc) ->
    case (Sigs =:= nil orelse Sigs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Sigs) andalso Sigs =/= [])) of
            true -> xae_raise(("Trait error: malformed method list in trait " ++ Tname));
            false -> Rec = case (al_pairp(al_car(Sigs)) andalso al_truthy(xae_impl_def_head_p(al_car(al_car(Sigs))))) of
                true -> xae_parse_trait_default(al_car(Sigs), Tname, Tp, Seen, Smap);
                false -> xae_parse_trait_method(al_car(Sigs), Tname, Tp, Seen, Smap)
            end,
            xae_parse_trait_methods(
                al_cdr(Sigs),
                Tname,
                Tp,
                al_put(Seen, al_at(Rec, 0), true),
                Smap,
                al_cons(Rec, Acc)
            )
        end
    end.

%% Registers each method of a newly declared trait: its owning-trait metadata plus a global dispatcher binding.
% -spec xae_trait_register_methods(any(), string(), any()) -> any().
xae_trait_register_methods(Ms, Tname, Genv) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Genv;
        false ->
            Rec = al_car(Ms),
            Mlow = al_at(Rec, 0),
            _Th1 = xae_genv_with_structs(Genv, al_put(xae_genv_structs(Genv), xae_trait_m_key(Mlow), Tname)),
            _Th2 = xae_env_define_global(
                al_sym(Mlow),
                xae_make_trait_disp(Tname, Mlow, al_at(Rec, 4), al_at(Rec, 5)),
                _Th1
            ),
            xae_trait_register_methods(al_cdr(Ms), Tname, _Th2)
    end.

%% Rejects a trait method that would take over a special form or an existing global binding (a builtin, a
%% definition, an FFI import, a struct or ADT helper): its dispatcher would silently replace the binding, the
%% capture the compiler refuses with the same diagnostics.
% -spec xae_trait_chk_free(any(), string(), any()) -> any().
xae_trait_chk_free(Ms, Tname, Genv) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> true;
        false ->
            Mlow = al_at(al_car(Ms), 0),
            Mbase = xae_base_name(Mlow),
            V = al_map_get_or(xae_genv_bindings(Genv), al_sym(Mlow), 'xae-unbound-sentinel'),
            Bv = al_map_get_or(xae_genv_bindings(Genv), al_sym(Mbase), 'xae-unbound-sentinel'),
            case (al_truthy(xae_mac_reserved_p(Mbase)) orelse
                (al_truthy(functionp(Bv)) andalso
                    (not (Bv =:= 'xae-unbound-sentinel')) andalso
                    (al_at(Bv(), 0) =:= 'xae-builtin')) orelse
                (al_truthy(functionp(V)) andalso
                    (not (V =:= 'xae-unbound-sentinel')) andalso
                    (al_at(V(), 0) =:= 'xae-builtin'))) of
                true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " may not take the name of a builtin, special form or keyword"));
                false -> case (not (V =:= 'xae-unbound-sentinel')) of
                    true -> xae_raise(("Trait error: method " ++ Mlow ++ " of trait " ++ Tname ++ " collides with the definition of " ++ Mlow ++ " in this unit"));
                    false -> xae_trait_chk_free(al_cdr(Ms), Tname, Genv)
                end
            end
    end.

%% Fails closed when a trait method is not owned by the module declaring the trait: module flattening qualifies
%% every method of a trait declared inside `(module m ...)` with that module, so a method naming another one
%% could only come from a forged flattened form.
% -spec xae_trait_chk_method_mods(any(), string()) -> boolean().
xae_trait_chk_method_mods(Ms, Tname) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> true;
        false -> case (xae_name_mod(al_at(al_car(Ms), 0)) =:= xae_name_mod(Tname)) of
            true -> xae_trait_chk_method_mods(al_cdr(Ms), Tname);
            false -> xae_raise(("Trait error: method " ++ al_at(al_car(Ms), 0) ++ " of trait " ++ Tname ++ " is not owned by the module declaring the trait"))
        end
    end.

%% Recognizes the `:super` keyword that introduces a trait's supertrait clause.
% -spec xae_super_kw_p(any()) -> boolean().
xae_super_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= ":super")).

%% Method items of a trait body with its leading `:super <spec>` clause removed.
xae_trait_body_items(Xs) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xae_super_kw_p(al_car(Xs)))) of
        true ->
            case al_pairp(al_cdr(Xs)) of
                true -> al_cdr(al_cdr(Xs));
                false -> nil
            end;
        false -> Xs
    end.

%% Name symbol one trait body item declares: a signature's head, an associated type `(:type Name ...)`,
%% or a default `(def m ...)`'s method name, or nil.
xae_trait_item_head(M) ->
    case (not (is_list(M) andalso M =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(M)) andalso
            (not al_null(al_car(M))) andalso
            (string:lowercase(al_str(al_car(M))) =:= ":type") andalso
            al_pairp(al_cdr(M)) andalso
            is_atom(al_car(al_cdr(M))) andalso
            (not al_null(al_car(al_cdr(M))))) of
            true -> al_car(al_cdr(M));
            false -> case (al_truthy(xae_impl_def_head_p(al_car(M))) andalso
                al_pairp(al_cdr(M)) andalso
                is_atom(al_car(al_cdr(M))) andalso
                (not al_null(al_car(al_cdr(M))))) of
                true -> al_car(al_cdr(M));
                false -> case is_atom(al_car(M)) of
                    true -> al_car(M);
                    false -> nil
                end
            end
        end
    end.

%% Normalizes a `:super` spec, either one `(Eq a)` or a list `((Eq a) (Show a))`, into its list of entries.
xae_super_spec_entries(Spec) ->
    case ((is_list(Spec) andalso Spec =/= []) andalso
        is_atom(al_car(Spec)) andalso
        (not al_null(al_car(Spec)))) of
        true -> [Spec];
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso al_truthy(xae_proper_list_p(Spec))) of
            true -> Spec;
            false -> nil
        end
    end.

%% Validates each `(Name a)` supertrait entry (applied to the trait's own type parameter, no repeats) and returns the
%% lowercase supertrait names in declaration order.
% -spec xae_parse_super_entries(any(), string(), string(), any(), any()) -> any().
xae_parse_super_entries(Es, Tname, Tp, Seen, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Es),
            case (not ((is_list(E) andalso E =/= []) andalso
                (xae_proper_list_len_loop(E, 0) =:= 2) andalso
                is_atom(al_car(E)) andalso
                (not al_null(al_car(E))) andalso
                is_atom(al_car(al_cdr(E))) andalso
                (not al_null(al_car(al_cdr(E)))))) of
                true -> xae_raise(("Trait error: malformed supertrait " ++ xae_format_sexp(E) ++ " in trait " ++ Tname ++ " (expected (Super " ++ Tp ++ "))"));
                false ->
                    Sn = string:lowercase(al_str(al_car(E))),
                    case (not (string:lowercase(al_str(al_car(al_cdr(E)))) =:= Tp)) of
                        true -> xae_raise(("Trait error: supertrait " ++ Sn ++ " of trait " ++ Tname ++ " must be applied to type parameter " ++ Tp));
                        false -> case maps:is_key(Sn, Seen) of
                            true -> xae_raise(("Trait error: duplicate supertrait " ++ Sn ++ " in trait " ++ Tname));
                            false -> xae_parse_super_entries(al_cdr(Es), Tname, Tp, al_put(Seen, Sn, true), al_cons(Sn, Acc))
                        end
                    end
            end
    end.

%% Splits a trait body into (values supertrait-names method-items), parsing its optional leading `:super` clause.
% -spec xae_trait_split_super(any(), string(), string()) -> any().
xae_trait_split_super(Body, Tname, Tp) ->
    case ((is_list(Body) andalso Body =/= []) andalso al_truthy(xae_super_kw_p(al_car(Body)))) of
        true ->
            case (not al_pairp(al_cdr(Body))) of
                true -> xae_raise(("Trait error: :super of trait " ++ Tname ++ " names no supertrait"));
                false ->
                    Es = xae_super_spec_entries(al_car(al_cdr(Body))),
                    case (Es =:= nil orelse Es =:= []) of
                        true -> xae_raise(("Trait error: malformed :super clause in trait " ++ Tname));
                        false -> {values, xae_parse_super_entries(Es, Tname, Tp, #{}, nil), al_cdr(al_cdr(Body))}
                    end
            end;
        false -> {values, nil, Body}
    end.

%% Rejects a supertrait naming the trait itself or a trait that is not declared. Declared traits form an acyclic
%% graph (each is registered after its supertraits), so a longer cycle is caught by xae-trait-order before any
%% trait runs and can only reach here as an undeclared name.
% -spec xae_trait_chk_supers(any(), string(), any()) -> boolean().
xae_trait_chk_supers(Sups, Tname, Smap) ->
    case (not (is_list(Sups) andalso Sups =/= [])) of
        true -> true;
        false -> case (al_car(Sups) =:= Tname) of
            true -> xae_raise(("Trait error: supertrait cycle: " ++ Tname ++ " -> " ++ Tname));
            false -> case al_null(xae_lookup_trait(al_car(Sups), Smap)) of
                true -> xae_raise(("Trait error: unknown supertrait " ++ al_car(Sups) ++ " of trait " ++ Tname));
                false -> xae_trait_chk_supers(al_cdr(Sups), Tname, Smap)
            end
        end
    end.

%% Audits every default method body of a newly registered trait for trait calls on its type parameter: the trait
%% itself and its transitive supertraits are granted, any other trait's method is the unconstrained-call error.
% -spec xae_trait_chk_defaults(any(), string(), string(), any(), any()) -> boolean().
xae_trait_chk_defaults(Ms, Tname, Tp, Sups, Smap) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> true;
        false -> case ((al_len(al_car(Ms)) >= 8) andalso al_vecp(al_at(al_car(Ms), 7))) of
            true -> xae_tcall_chk_body(
                al_at(al_at(al_car(Ms), 7), 1),
                al_at(al_car(Ms), 1),
                xae_tparam_set([Tp], #{}),
                [[Tp | al_cons(Tname, Sups)]],
                Smap
            ),
            xae_trait_chk_defaults(al_cdr(Ms), Tname, Tp, Sups, Smap);
            false -> xae_trait_chk_defaults(al_cdr(Ms), Tname, Tp, Sups, Smap)
        end
    end.

%% Evaluates a `(trait (Name a) [:super spec] (m ((x a) ...) -> T) (def d ((x a) ...) -> T body) ...)` declaration,
%% registering the trait record #(name tparam methods supertraits), its method signatures and default bodies, and
%% one dispatcher per method. A trait with supertraits may declare no methods of its own.
xae_eval_trait(Args, Genv) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (not al_truthy(xae_proper_list_p(Args)))) of
        true -> xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)");
        false -> case al_truthy(xae_t18b_trait_has_eff_p(Args)) of
            true -> xae_t18b_eval_trait(Args, Genv);
            false -> case al_truthy(xae_t15_trait_needs_mp_p(Args)) of
                true -> xae_t15_eval_trait(Args, Genv);
                false -> Smap = xae_genv_structs(Genv),
                {values, Tname, Tp} = xae_parse_trait_hdr(al_car(Args), Smap),
                {values, Sups, Items} = xae_trait_split_super(al_cdr(Args), Tname, Tp),
                case ((not (is_list(Items) andalso Items =/= [])) andalso (Sups =:= nil orelse Sups =:= [])) of
                    true -> xae_raise(("Trait error: trait " ++ Tname ++ " declares no methods"));
                    false ->
                        _Sp = xae_trait_chk_supers(Sups, Tname, Smap),
                        Ms = xae_parse_trait_methods(Items, Tname, Tp, #{}, Smap, nil),
                        _Mm = xae_trait_chk_method_mods(Ms, Tname),
                        _Fr = xae_trait_chk_free(Ms, Tname, Genv),
                        G1 = xae_genv_with_structs(
                            Genv,
                            al_put(al_put(Smap, '__xat_any_trait', true), xae_trait_key(Tname), al_vec([Tname, Tp, Ms, Sups]))
                        ),
                        G2 = xae_trait_register_methods(Ms, Tname, G1),
                        _Dc = xae_trait_chk_defaults(Ms, Tname, Tp, Sups, xae_genv_structs(G2)),
                        {values, al_sym(Tname), G2}
                end
            end
        end
    end.

%% Substitutes a trait's type parameter with the impl's concrete type inside a surface type expression.
% -spec xae_subst_tparam(any(), string(), any()) -> any().
xae_subst_tparam(Texpr, Tp, Tysym) ->
    case (is_atom(Texpr) andalso
        (not (Texpr =:= nil orelse Texpr =:= [])) andalso
        (string:lowercase(al_str(Texpr)) =:= Tp)) of
        true -> Tysym;
        false -> case (is_list(Texpr) andalso Texpr =/= []) of
            true -> al_cons(xae_subst_tparam(al_car(Texpr), Tp, Tysym), xae_subst_tparam(al_cdr(Texpr), Tp, Tysym));
            false -> Texpr
        end
    end.

%% Flattens a capability specification into the list of effect names it mentions.
xae_eff_names(C0, Acc) ->
    case (C0 =:= nil orelse C0 =:= []) of
        true -> Acc;
        false -> case is_atom(C0) of
            true -> al_cons(string:lowercase(al_str(C0)), Acc);
            false -> case (is_list(C0) andalso C0 =/= []) of
                true -> xae_eff_names(al_cdr(C0), xae_eff_names(al_car(C0), Acc));
                false -> Acc
            end
        end
    end.

%% Membership test over flattened effect names.
% -spec xae_eff_member_p(string(), any()) -> boolean().
xae_eff_member_p(E, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (E =:= al_car(Xs)) of
            true -> true;
            false -> xae_eff_member_p(E, al_cdr(Xs))
        end
    end.

%% Containment test over flattened effect names.
% -spec xae_eff_subset_p(any(), any()) -> boolean().
xae_eff_subset_p(As, Bs) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> true;
        false -> case (not al_truthy(xae_eff_member_p(al_car(As), Bs))) of
            true -> nil;
            false -> xae_eff_subset_p(al_cdr(As), Bs)
        end
    end.

%% Compares two capability specifications as sets, so declaration order never decides agreement.
% -spec xae_eff_same_p(any(), any()) -> boolean().
xae_eff_same_p(A, B) ->
    Xs = xae_eff_names(A, nil),
    Ys = xae_eff_names(B, nil),
    case al_truthy(xae_eff_subset_p(Xs, Ys)) of true -> xae_eff_subset_p(Ys, Xs); false -> nil end.

%% Effect set of a capability specification or effect type argument: its effect names in source order with `!pure`
%% (no effect) dropped, so `!pure`, `()` and an absent clause all denote the empty set.
xae_eff_set(C0) ->
    xae_eff_drop_pure(lists:reverse(xae_eff_names(C0, nil)), nil).

%% Removes `!pure` from a flattened effect-name list.
xae_eff_drop_pure(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= "!pure") of
            true -> xae_eff_drop_pure(al_cdr(Xs), Acc);
            false -> xae_eff_drop_pure(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Wave-T11 covariant effects: whether effect argument `a` (a value's) performs no effect outside `b` (the expected
%% position's).
% -spec xae_eff_sub_spec_p(any(), any()) -> boolean().
xae_eff_sub_spec_p(A, B) ->
    xae_eff_subset_p(xae_eff_set(A), xae_eff_set(B)).

%% Case-insensitive structural identity of two type expressions (the pre-T11 impl signature comparison).
% -spec xae_ty_same_p(any(), any()) -> boolean().
xae_ty_same_p(A, B) ->
    (string:lowercase(xae_format_sexp(A)) =:= string:lowercase(xae_format_sexp(B))).

%% Pairwise xae-ty-flows-p over two type-argument lists of equal length.
% -spec xae_ty_list_flows_p(any(), any(), any()) -> boolean().
xae_ty_list_flows_p(Xs, Ys, Smap) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso (Ys =:= nil orelse Ys =:= [])) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso (is_list(Ys) andalso Ys =/= [])) of
            true -> case al_truthy(xae_ty_flows_p(al_car(Xs), al_car(Ys), Smap)) of
                true ->
                    xae_ty_list_flows_p(al_cdr(Xs), al_cdr(Ys), Smap);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Registry key of the per-type-parameter variance list of a struct or data type ('co for an effect parameter that
%% occurs only in positive positions of its fields, 'inv otherwise; value type parameters are always 'inv).
% -spec xae_evar_key(string()) -> atom().
xae_evar_key(Nm) ->
    al_sym(("__eff_var:" ++ Nm)).

%% Type-argument lists of one constructor under its variance list `vl`: an effect argument at a 'co position may widen
%% (subset), any other effect argument and every value type argument must match exactly.
% -spec xae_ty_args_flows_p(any(), any(), any()) -> boolean().
xae_ty_args_flows_p(Xs, Ys, Vl) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso (Ys =:= nil orelse Ys =:= [])) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso (is_list(Ys) andalso Ys =/= [])) of
            true -> case al_truthy(case (al_truthy(xae_eff_arg_shape_p(al_car(Xs))) andalso al_truthy(xae_eff_arg_shape_p(al_car(Ys)))) of
                true ->
                    case ((is_list(Vl) andalso Vl =/= []) andalso (al_car(Vl) =:= co)) of
                        true -> xae_eff_sub_spec_p(al_car(Xs), al_car(Ys));
                        false ->
                            case al_truthy(xae_eff_sub_spec_p(al_car(Xs), al_car(Ys))) of
                                true ->
                                    xae_eff_sub_spec_p(al_car(Ys), al_car(Xs));
                                false -> nil
                            end
                    end;
                false -> xae_ty_same_p(al_car(Xs), al_car(Ys))
            end) of
                true ->
                    xae_ty_args_flows_p(
                        al_cdr(Xs),
                        al_cdr(Ys),
                        case (is_list(Vl) andalso Vl =/= []) of
                            true -> al_cdr(Vl);
                            false -> nil
                        end
                    );
                false -> nil
            end;
            false -> nil
        end
    end.

%% Flow check of `(fn (A ...) R [eff])` bodies: parameters are contravariant, the result covariant, and the effect
%% clause covariant (an absent clause is the empty effect set).
% -spec xae_fn_ty_flows_p(any(), any(), any()) -> boolean().
xae_fn_ty_flows_p(Sa, Da, Smap) ->
    case (is_list(Sa) andalso Sa =/= []) of
        true ->
            case (is_list(Da) andalso Da =/= []) of
                true ->
                    case al_pairp(al_cdr(Sa)) of
                        true ->
                            case al_pairp(al_cdr(Da)) of
                                true ->
                                    case (al_null(al_car(Sa)) orelse al_pairp(al_car(Sa))) of
                                        true ->
                                            case (al_null(al_car(Da)) orelse al_pairp(al_car(Da))) of
                                                true ->
                                                    case (xae_proper_list_len_loop(Sa, 0) =< 3) of
                                                        true ->
                                                            case (xae_proper_list_len_loop(Da, 0) =< 3) of
                                                                true ->
                                                                    case al_truthy(xae_ty_list_flows_p(al_car(Da), al_car(Sa), Smap)) of
                                                                        true ->
                                                                            case al_truthy(xae_ty_flows_p(al_car(al_cdr(Sa)), al_car(al_cdr(Da)), Smap)) of
                                                                                true ->
                                                                                    xae_eff_sub_spec_p(
                                                                                        case al_pairp(al_cdr(al_cdr(Sa))) of
                                                                                            true -> al_car(al_cdr(al_cdr(Sa)));
                                                                                            false -> nil
                                                                                        end,
                                                                                        case al_pairp(al_cdr(al_cdr(Da))) of
                                                                                            true -> al_car(al_cdr(al_cdr(Da)));
                                                                                            false -> nil
                                                                                        end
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
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Wave-T11 covariant `!e`: whether a value of type `src` may flow where type `dst` is expected. Types agree by
%% case-insensitive structure except that an effect argument may widen (src's effect set a subset of dst's) only at a
%% position the declared type's variance marks 'co (its effect parameter occurs only positively, xae-evar-of), and a
%% fn type is contravariant in its parameters and covariant in its result and effects; every other effect argument
%% and every value type argument stays invariant. A narrower effect set flows into a wider position, never the reverse.
% -spec xae_ty_flows_p(any(), any(), any()) -> boolean().
xae_ty_flows_p(Src, Dst, Smap) ->
    case ((is_list(Src) andalso Src =/= []) andalso
        (is_list(Dst) andalso Dst =/= []) andalso
        is_atom(al_car(Src)) andalso
        is_atom(al_car(Dst)) andalso
        (not al_null(al_car(Src))) andalso
        (not al_null(al_car(Dst))) andalso
        al_truthy(xae_proper_list_p(Src)) andalso
        al_truthy(xae_proper_list_p(Dst)) andalso
        (string:lowercase(al_str(al_car(Src))) =:= string:lowercase(al_str(al_car(Dst))))) of
        true -> H = string:lowercase(al_str(al_car(Src))),
        case ((H =:= "fn") orelse (H =:= "function")) of
            true -> xae_fn_ty_flows_p(al_cdr(Src), al_cdr(Dst), Smap);
            false -> xae_ty_args_flows_p(al_cdr(Src), al_cdr(Dst), maps:get(xae_evar_key(H), Smap, nil))
        end;
        false -> xae_ty_same_p(Src, Dst)
    end.

%% Union of two effect sets as an effect argument: `!pure` when empty, the single effect, or the effect list.
xae_eff_union_arg(A, B) ->
    Xs = xae_pt_dedup((xae_eff_set(A) ++ xae_eff_set(B)), nil),
    case (Xs =:= nil orelse Xs =:= []) of
        true -> '!pure';
        false -> case al_null(al_cdr(Xs)) of
            true -> al_sym(al_car(Xs));
            false -> xae_syms_of(Xs, nil)
        end
    end.

%% Interns a list of effect-name strings as symbols.
xae_syms_of(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_syms_of(al_cdr(Xs), al_cons(al_sym(al_car(Xs)), Acc))
    end.

%% Joins the type arguments of one constructor under its variance list: effect arguments at 'co positions union
%% their sets, every other argument must be identical (equal effect sets for an invariant effect argument);
%% returns the marker 'xae-no-join when one argument pair has no join.
xae_ty_list_join(Xs, Ys, Vl, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso (Ys =:= nil orelse Ys =:= [])) of
        true -> lists:reverse(Acc);
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso (is_list(Ys) andalso Ys =/= [])) of
            true -> Co = ((is_list(Vl) andalso Vl =/= []) andalso (al_car(Vl) =:= co)),
            J = case (al_truthy(xae_eff_arg_shape_p(al_car(Xs))) andalso al_truthy(xae_eff_arg_shape_p(al_car(Ys)))) of
                true -> case (al_truthy(Co) orelse
                    (al_truthy(xae_eff_sub_spec_p(al_car(Xs), al_car(Ys))) andalso
                        al_truthy(xae_eff_sub_spec_p(al_car(Ys), al_car(Xs))))) of
                    true -> xae_eff_union_arg(al_car(Xs), al_car(Ys));
                    false -> 'xae-no-join'
                end;
                false -> case al_truthy(xae_ty_same_p(al_car(Xs), al_car(Ys))) of
                    true -> al_car(Xs);
                    false -> 'xae-no-join'
                end
            end,
            case (J =:= 'xae-no-join') of
                true -> J;
                false ->
                    xae_ty_list_join(
                        al_cdr(Xs),
                        al_cdr(Ys),
                        case (is_list(Vl) andalso Vl =/= []) of
                            true -> al_cdr(Vl);
                            false -> nil
                        end,
                        al_cons(J, Acc)
                    )
            end;
            false -> 'xae-no-join'
        end
    end.

%% Wave-T11 join of two effect-parameterized types under covariant `!e`: effect arguments of a shared constructor
%% join to the union of their effect sets where the constructor's variance allows it ('co), value type arguments must
%% agree (invariant), and anything else (fn types included) joins only when identical. Returns 'xae-no-join when the
%% types have no join.
xae_ty_join(A, B, Smap) ->
    case al_truthy(xae_ty_same_p(A, B)) of
        true -> A;
        false -> case ((is_list(A) andalso A =/= []) andalso
            (is_list(B) andalso B =/= []) andalso
            is_atom(al_car(A)) andalso
            is_atom(al_car(B)) andalso
            (not al_null(al_car(A))) andalso
            (not al_null(al_car(B))) andalso
            al_truthy(xae_proper_list_p(A)) andalso
            al_truthy(xae_proper_list_p(B)) andalso
            (string:lowercase(al_str(al_car(A))) =:= string:lowercase(al_str(al_car(B)))) andalso
            (not al_truthy(begin
                H = string:lowercase(al_str(al_car(A))),
                ((H =:= "fn") orelse (H =:= "function"))
            end))) of
            true -> Js = xae_ty_list_join(
                al_cdr(A),
                al_cdr(B),
                maps:get(xae_evar_key(string:lowercase(al_str(al_car(A)))), Smap, nil),
                nil
            ),
            case (Js =:= 'xae-no-join') of
                true -> Js;
                false -> al_cons(al_car(A), Js)
            end;
            false -> 'xae-no-join'
        end
    end.

%% Combines a recorded polarity (0 none, 1 positive, 2 negative, 3 both) with a new occurrence.
% -spec xae_evar_pol_or(integer(), integer()) -> integer().
xae_evar_pol_or(Old, Pol) ->
    case ((Old =:= 0) orelse (Old =:= Pol)) of
        true -> Pol;
        false -> 3
    end.

%% Opposite polarity of a contravariant position (both stays both).
% -spec xae_evar_flip(integer()) -> integer().
xae_evar_flip(Pol) ->
    case (Pol =:= 1) of
        true -> 2;
        false -> case (Pol =:= 2) of
            true -> 1;
            false -> 3
        end
    end.

%% Records one occurrence of an effect symbol at a polarity when it is one of the declaration's effect parameters.
% -spec xae_evar_mark(any(), integer(), any(), any()) -> any().
xae_evar_mark(X, Pol, Effps, Acc) ->
    Low = string:lowercase(al_str(X)),
    case maps:is_key(Low, Effps) of
        true -> al_put(Acc, Low, xae_evar_pol_or(al_map_get_or(Acc, Low, 0), Pol));
        false -> Acc
    end.

%% Walks a list of type expressions at one polarity.
% -spec xae_evar_walk_l(any(), integer(), any(), string(), any(), any()) -> any().
xae_evar_walk_l(Ts, Pol, Effps, Self, Smap, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> Acc;
        false ->
            xae_evar_walk_l(
                al_cdr(Ts),
                Pol,
                Effps,
                Self,
                Smap,
                xae_evar_walk(al_car(Ts), Pol, Effps, Self, Smap, Acc)
            )
    end.

%% Walks the arguments of a user type application: an effect argument at a 'co position of that type keeps the
%% polarity (the declaration being registered, `self`, is assumed covariant: positivity is then checked by its own
%% fields), any other effect argument and every value argument occur both ways (invariant).
% -spec xae_evar_walk_args(any(), any(), integer(), any(), string(), boolean(), any(), any()) -> any().
xae_evar_walk_args(As, Vl, Pol, Effps, Self, Isself, Smap, Acc) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> Acc;
        false ->
            P = case (al_truthy(xae_eff_arg_shape_p(al_car(As))) andalso
                (al_truthy(Isself) orelse ((is_list(Vl) andalso Vl =/= []) andalso (al_car(Vl) =:= co)))) of
                true -> Pol;
                false -> 3
            end,
            xae_evar_walk_args(
                al_cdr(As),
                case (is_list(Vl) andalso Vl =/= []) of
                    true -> al_cdr(Vl);
                    false -> nil
                end,
                Pol,
                Effps,
                Self,
                Isself,
                Smap,
                xae_evar_walk(al_car(As), P, Effps, Self, Smap, Acc)
            )
    end.

%% Polarity walk of one alias-expanded field type for effect-parameter variance: fn parameters are negative, a fn
%% result and effect clause keep the polarity, the mutable vec/map containers are invariant, the other builtin
%% constructors keep it, and user type arguments follow that type's own variance.
% -spec xae_evar_walk(any(), integer(), any(), string(), any(), any()) -> any().
xae_evar_walk(Ty, Pol, Effps, Self, Smap, Acc) ->
    case al_truthy(xae_sym_bang_p(Ty)) of
        true -> xae_evar_mark(Ty, Pol, Effps, Acc);
        false -> case (not (is_list(Ty) andalso Ty =/= [])) of
            true -> Acc;
            false -> case (not al_truthy(xae_proper_list_p(Ty))) of
                true -> Acc;
                false -> case al_truthy(xae_eff_arg_shape_p(Ty)) of
                    true -> xae_evar_walk_l(Ty, Pol, Effps, Self, Smap, Acc);
                    false -> case (not (is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty))))) of
                        true -> xae_evar_walk_l(Ty, 3, Effps, Self, Smap, Acc);
                        false -> H = xae_unbang_type_str(al_car(Ty)),
                        As = al_cdr(Ty),
                        case ((H =:= "fn") orelse (H =:= "function")) of
                            true -> A1 = xae_evar_walk_l(
                                case ((is_list(As) andalso As =/= []) andalso al_pairp(al_car(As))) of
                                    true -> al_car(As);
                                    false -> nil
                                end,
                                xae_evar_flip(Pol),
                                Effps,
                                Self,
                                Smap,
                                Acc
                            ),
                            A2 = case ((is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
                                true -> xae_evar_walk(al_car(al_cdr(As)), Pol, Effps, Self, Smap, A1);
                                false -> A1
                            end,
                            case ((is_list(As) andalso As =/= []) andalso
                                al_pairp(al_cdr(As)) andalso
                                al_pairp(al_cdr(al_cdr(As)))) of
                                true -> xae_evar_walk(al_car(al_cdr(al_cdr(As))), Pol, Effps, Self, Smap, A2);
                                false -> A2
                            end;
                            false -> case ((H =:= "vec") orelse (H =:= "map")) of
                                true -> xae_evar_walk_l(As, 3, Effps, Self, Smap, Acc);
                                false -> case al_truthy(xae_builtin_type_ctor_p(H)) of
                                    true -> xae_evar_walk_l(As, Pol, Effps, Self, Smap, Acc);
                                    false -> xae_evar_walk_args(
                                        As,
                                        maps:get(xae_evar_key(H), Smap, nil),
                                        Pol,
                                        Effps,
                                        Self,
                                        (H =:= Self),
                                        Smap,
                                        Acc
                                    )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Variance list of a declaration's type parameters from the polarities recorded for its effect parameters.
xae_evar_list(Tparams, Pols, Acc) ->
    case (not (is_list(Tparams) andalso Tparams =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_evar_list(
                al_cdr(Tparams),
                Pols,
                al_cons(case ((al_len(al_car(Tparams)) > 0) andalso
                    (al_at(al_car(Tparams), 0) =:= 33) andalso
                    (al_map_get_or(Pols, al_car(Tparams), 0) =< 1)) of
                    true -> co;
                    false -> inv
                end, Acc)
            )
    end.

%% Registers the variance of a struct/data declaration's effect parameters (nothing for one without any): an effect
%% parameter is covariant only when every occurrence in the alias-expanded field types is positive, and invariant as
%% soon as one occurrence is negative (a fn parameter) or under a mutable container (conservative, never inferred
%% partially).
% -spec xae_evar_register(any(), string(), any(), any()) -> any().
xae_evar_register(Smap, Nm, Tparams, Ftypes) ->
    Effps = xae_evar_effps(Tparams, #{}),
    case (al_len(Effps) =:= 0) of
        true -> Smap;
        false ->
            Pols = xae_evar_walk_l(
                xae_evar_expand(Ftypes, Smap, xae_tparam_set(Tparams, #{}), nil),
                1,
                Effps,
                Nm,
                Smap,
                #{}
            ),
            al_put(Smap, xae_evar_key(Nm), xae_evar_list(Tparams, Pols, nil))
    end.

%% The `!`-prefixed effect parameters of a declaration header as a set.
xae_evar_effps(Tparams, Acc) ->
    case (not (is_list(Tparams) andalso Tparams =/= [])) of
        true -> Acc;
        false -> case ((al_len(al_car(Tparams)) > 0) andalso (al_at(al_car(Tparams), 0) =:= 33)) of
            true -> xae_evar_effps(al_cdr(Tparams), al_put(Acc, al_car(Tparams), true));
            false -> xae_evar_effps(al_cdr(Tparams), Acc)
        end
    end.

%% Alias-expands each field type so an alias such as `(Cb !e)` contributes its fn type's polarities.
xae_evar_expand(Ts, Smap, Tpset, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_evar_expand(
                al_cdr(Ts),
                Smap,
                Tpset,
                al_cons(xae_expand_type(al_car(Ts), Smap, Tpset, #{}, #{}), Acc)
            )
    end.

%% Declared field types of a struct's or variant's raw field list (untyped fields contribute nothing).
xae_field_types(Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            xae_field_types(
                al_cdr(Fields),
                case (al_pairp(al_car(Fields)) andalso al_pairp(al_cdr(al_car(Fields)))) of
                    true -> al_cons(al_car(al_cdr(al_car(Fields))), Acc);
                    false -> Acc
                end
            )
    end.

%% Declared field types of every variant of a data declaration.
xae_variant_field_types(Vs, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false ->
            xae_variant_field_types(
                al_cdr(Vs),
                case al_pairp(al_car(Vs)) of
                    true -> xae_field_types(al_cdr(al_car(Vs)), Acc);
                    false -> Acc
                end
            )
    end.

%% Reads back the optional capability specification xae-split-defun-cap consumes, without validating it twice.
xae_defun_cap_spec(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
        true ->
            C0 = al_car(Rest),
            case (al_truthy(xae_sym_bang_p(C0)) orelse
                ((is_list(C0) andalso C0 =/= []) andalso al_truthy(xae_sym_bang_p(al_car(C0))))) of
                true -> C0;
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether a surface type expression mentions a `!` uniqueness annotation anywhere inside it. Any `!` type in a
%% type position (`!io` or `!vec` as a whole type, a `(!vec T)` head) counts, as in the compiler; only an effect
%% argument of a user-declared type (`(Router !io)`, `(Router (!io !fs))`) and a fn effect clause are not annotations.
% -spec xae_type_has_unique_p(any()) -> boolean().
xae_type_has_unique_p(Texpr) ->
    case al_truthy(xae_sym_bang_p(Texpr)) of
        true -> true;
        false -> case (not (is_list(Texpr) andalso Texpr =/= [])) of
            true -> nil;
            false -> case (not al_truthy(xae_proper_list_p(Texpr))) of
                true -> case xae_type_has_unique_p(al_car(Texpr)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xae_type_has_unique_p(al_cdr(Texpr))
                end;
                false -> case al_truthy(xae_sym_bang_p(al_car(Texpr))) of
                    true -> true;
                    false -> case al_truthy(xae_t18b_dyn_form_p(Texpr)) of
                        true -> xae_t18b_dyn_has_unique_p(Texpr);
                        false -> case (is_atom(al_car(Texpr)) andalso
                            (not al_null(al_car(Texpr))) andalso
                            al_truthy(begin
                                H = string:lowercase(al_str(al_car(Texpr))),
                                ((H =:= "fn") orelse (H =:= "function"))
                            end)) of
                            true -> case xae_type_list_has_unique_p(
                                case al_pairp(al_cdr(Texpr)) of
                                    true -> al_car(al_cdr(Texpr));
                                    false -> nil
                                end,
                                nil
                            ) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_pairp(al_cdr(Texpr)) of
                                        true ->
                                            case al_pairp(al_cdr(al_cdr(Texpr))) of
                                                true ->
                                                    xae_type_has_unique_p(al_car(al_cdr(al_cdr(Texpr))));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end;
                            false -> case (is_atom(al_car(Texpr)) andalso
                                (not al_null(al_car(Texpr))) andalso
                                (not al_truthy(xae_builtin_type_ctor_p(string:lowercase(al_str(al_car(Texpr))))))) of
                                true -> xae_type_list_has_unique_p(al_cdr(Texpr), true);
                                false -> xae_type_list_has_unique_p(Texpr, nil)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tests whether any `(name type)` entry of a signature parameter list has a uniqueness annotation in its type (a
%% malformed entry is checked as a whole, as before).
% -spec xae_params_have_unique_p(any()) -> boolean().
xae_params_have_unique_p(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> xae_type_has_unique_p(Ps);
        false -> case (al_pairp(al_car(Ps)) andalso is_atom(al_car(al_car(Ps))) andalso al_pairp(al_cdr(al_car(Ps)))) of
            true -> case xae_type_has_unique_p(al_cdr(al_car(Ps))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_params_have_unique_p(al_cdr(Ps))
            end;
            false -> case xae_type_has_unique_p(al_car(Ps)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xae_params_have_unique_p(al_cdr(Ps))
            end
        end
    end.

%% Element walk of xae-type-has-unique-p; with `eff-ok` an effect-argument element (a user type's `!e` slot) is skipped.
% -spec xae_type_list_has_unique_p(any(), boolean()) -> boolean().
xae_type_list_has_unique_p(Xs, EffOk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> xae_type_has_unique_p(Xs);
        false -> case (al_truthy(EffOk) andalso al_truthy(xae_eff_arg_shape_p(al_car(Xs)))) of
            true -> xae_type_list_has_unique_p(al_cdr(Xs), EffOk);
            false -> case al_truthy(xae_type_has_unique_p(al_car(Xs))) of
                true -> true;
                false -> xae_type_list_has_unique_p(al_cdr(Xs), EffOk)
            end
        end
    end.

%% Rejects a uniqueness annotation in a trait method signature: a trait method is dispatched, so no impl could
%% honour the affine ownership transfer the annotation promises.
% -spec xae_trait_chk_unique(any(), any(), string(), string()) -> boolean().
xae_trait_chk_unique(Params, Ret, Mlow, Tname) ->
    case (al_truthy(xae_params_have_unique_p(Params)) orelse al_truthy(xae_type_has_unique_p(Ret))) of
        true -> xae_raise(("Trait error: uniqueness annotation ! is not supported in the signature of method " ++ Mlow ++ " of trait " ++ Tname));
        false -> true
    end.

%% Recognizes the def spellings accepted for an impl method clause.
% -spec xae_impl_def_head_p(any()) -> boolean().
xae_impl_def_head_p(Hd) ->
    case is_atom(Hd) of
        true ->
            case (not (Hd =:= nil orelse Hd =:= [])) of
                true ->
                    begin
                        S = string:lowercase(al_str(Hd)),
                        ((S =:= "def") orelse (S =:= "def-") orelse (S =:= "defun") orelse (S =:= "defun-local"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Rejects an impl method whose parameter count differs from the trait signature.
% -spec xae_impl_chk_arity(any(), any(), string(), string(), string()) -> any().
xae_impl_chk_arity(Params, Rec, Mlow, Tname, Ty) ->
    N = xae_proper_list_len_loop(Params, 0),
    case (N =:= al_at(Rec, 5)) of
        true -> true;
        false -> xae_raise(("Impl error: method " ++ Mlow ++ " of trait " ++ Tname ++ " for " ++ Ty ++ " has the wrong parameter count (takes " ++ al_str(N) ++ ", trait declares " ++ al_str(al_at(Rec, 5)) ++ ")"))
    end.

%% Tests whether every list in a worklist of type annotation trees is proper: the alias expander walks nested lists
%% with car/cdr, so an unvalidated annotation holding a dotted pair anywhere must not reach it.
% -spec xae_type_tree_proper_p(any()) -> boolean().
xae_type_tree_proper_p(Stk) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> true;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xae_type_tree_proper_p(al_cdr(Stk));
            false -> case (xae_proper_list_len_loop(al_car(Stk), 0) < 0) of
                true -> nil;
                false -> xae_type_tree_proper_p((al_car(Stk) ++ al_cdr(Stk)))
            end
        end
    end.

%% Recognizes a `(struct X)` reference, the spelling alias expansion writes for a struct type.
% -spec xae_struct_ref_type_p(any()) -> boolean().
xae_struct_ref_type_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty))) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= "struct") andalso
        al_pairp(al_cdr(Ty)) andalso
        al_null(al_cdr(al_cdr(Ty))) andalso
        is_atom(al_car(al_cdr(Ty))) andalso
        (not al_null(al_car(al_cdr(Ty))))).

%% Replaces every `(struct X)` reference inside a type expression with `X`, as the compiler's xa-tr-unstruct does
%% before it compares signature types (a dotted tail is kept as it is).
xae_type_unstruct(Ty) ->
    case al_truthy(xae_struct_ref_type_p(Ty)) of
        true -> al_car(al_cdr(Ty));
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> xae_type_unstruct_list(Ty, nil);
            false -> Ty
        end
    end.

%% Spine walk of xae-type-unstruct over the elements of one type expression.
xae_type_unstruct_list(Xs, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_type_unstruct_list(al_cdr(Xs), al_cons(xae_type_unstruct(al_car(Xs)), Acc));
        false -> xae_rev_onto(Acc, Xs)
    end.

%% Alias-expanded, struct-unwrapped and refinement-stripped form of one side of an impl signature check, the type the
%% compiler's xa-tr-exp-ty gives it after desugaring refinements into contracts, with record fields in canonical key
%% order (records are field-order insensitive). A malformed annotation comes back unexpanded (the expander leaves it
%% to validation). The variables of `tpset` (a parameterized impl's own) shadow aliases of the same name, as in the
%% compiler.
xae_impl_sig_type(Texpr, Smap, Tpset) ->
    xae_t15_canon_ty(xae_t12_unrefine(xae_type_unstruct(xae_expand_type(Texpr, Smap, Tpset, #{}, #{})), Smap)).

%% Rejects an impl parameter or return type that is not the trait signature type with the type parameter bound
%% to the impl's concrete type. Both sides are compared as the compiler's xa-tr-ty-key compares them, by the
%% case-insensitive structure of their alias-expanded, struct-unwrapped forms: aliases and `(struct X)` spellings
%% agree, while a different type and a malformed one (`(fn i64 str)`, `(fn i64)`, `(list Bogus 1 2)`, `(1 2)`, an
%% annotation holding a dotted pair) never equal the validated trait type and are the compiler's mismatch, reported
%% before any later parameter validation. An alias arity error in the annotation is raised by the expansion, as
%% in the compiler. `pre` names the offending position and `verb` carries the compiler's wording for it. Wave-T11
%% makes positively occurring effect arguments covariant: an impl return may narrow the trait's effects and an impl
%% parameter may widen them (xae-ty-flows-p), so only the unsound direction is the mismatch. As in the compiler, the
%% trait type is alias-expanded with its own parameter shadowing aliases before the target is substituted, and the
%% impl's variables `btp` shadow aliases on the impl side.
% -spec xae_impl_chk_type(any(), any(), string(), string(), string(), string(), string(), any(), any(), boolean(), any()) -> any().
xae_impl_chk_type(Actual, Expected, Pre, Verb, Tname, Ty, Tp, Tysym, Smap, IsRet, Btp) ->
    Want = xae_impl_sig_type(
        xae_subst_tparam(
            xae_expand_type(
                xae_t15r_strip_refine(Expected, Smap, al_put(#{}, Tp, true)),
                Smap,
                al_put(#{}, Tp, true),
                #{},
                #{}
            ),
            Tp,
            Tysym
        ),
        Smap,
        Btp
    ),
    case (al_truthy(xae_type_tree_proper_p([Actual])) andalso
        al_truthy(begin
            Got = xae_impl_sig_type(xae_t15r_strip_refine(Actual, Smap, Btp), Smap, Btp),
            case al_truthy(IsRet) of
                true -> xae_ty_flows_p(Got, Want, Smap);
                false -> xae_ty_flows_p(Want, Got, Smap)
            end
        end)) of
        true -> true;
        false -> xae_raise(("Impl error: " ++ Pre ++ " of trait " ++ Tname ++ " for " ++ Ty ++ " " ++ Verb ++ " " ++ xae_format_sexp(Want) ++ ", got " ++ xae_format_sexp(Actual)))
    end.

%% Checks each parameter type of an impl method against the substituted trait signature in declaration order.
%% A `(name type pred)` entry is an inline parameter refinement (Wave-T11): its type is checked here and the
%% predicate becomes a `requires` of the lowered method, exactly as it does on a plain typed `def`.
% -spec xae_impl_chk_param_types(any(), any(), string(), string(), string(), string(), any(), any(), any()) -> any().
xae_impl_chk_param_types(Ps, Sigs, Mlow, Tname, Ty, Tp, Tysym, Smap, Btp) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Sigs) andalso Sigs =/= []))) of
        true -> true;
        false -> case ((not al_pairp(al_car(Ps))) orelse
            (not al_truthy(begin
                Pn = xae_proper_list_len_loop(al_car(Ps), 0),
                ((Pn =:= 2) orelse ((Pn =:= 3) andalso al_pairp(al_nth(2, al_car(Ps)))))
            end)) orelse
            (not is_atom(al_car(al_car(Ps)))) orelse
            al_null(al_car(al_car(Ps)))) of
            true -> xae_raise(("Impl error: method " ++ Mlow ++ " of trait " ++ Tname ++ " for " ++ Ty ++ " requires typed parameters"));
            false -> xae_impl_chk_type(
                al_car(al_cdr(al_car(Ps))),
                al_car(al_cdr(al_car(Sigs))),
                ("parameter " ++ string:lowercase(al_str(al_car(al_car(Ps)))) ++ " of method " ++ Mlow),
                "must have type",
                Tname,
                Ty,
                Tp,
                Tysym,
                Smap,
                nil,
                Btp
            ),
            xae_impl_chk_param_types(al_cdr(Ps), al_cdr(Sigs), Mlow, Tname, Ty, Tp, Tysym, Smap, Btp)
        end
    end.

%% Tests whether a parameter list binds the name `result`, the name contracts give the return value: a trait or impl
%% method parameter so named would be read by every `ensures` clause instead of the return value.
% -spec xae_params_bind_result_p(any()) -> boolean().
xae_params_bind_result_p(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Ps)) andalso
            (not al_null(al_car(Ps))) andalso
            (string:lowercase(al_str(al_car(Ps))) =:= "result")) of
            true -> true;
            false -> case (al_pairp(al_car(Ps)) andalso
                is_atom(al_car(al_car(Ps))) andalso
                (not al_null(al_car(al_car(Ps)))) andalso
                (string:lowercase(al_str(al_car(al_car(Ps)))) =:= "result")) of
                true -> true;
                false -> xae_params_bind_result_p(al_cdr(Ps))
            end
        end
    end.

%% Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
%% `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
xae_trait_ctr_binds(Tps, Ips, Acc) ->
    case ((not (is_list(Tps) andalso Tps =/= [])) orelse (not (is_list(Ips) andalso Ips =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            Tq = al_car(Tps),
            Iq = al_car(Ips),
            Tn = case ((is_list(Tq) andalso Tq =/= []) andalso is_atom(al_car(Tq)) andalso (not al_null(al_car(Tq)))) of
                true -> al_car(Tq);
                false -> nil
            end,
            In = case ((is_list(Iq) andalso Iq =/= []) andalso is_atom(al_car(Iq)) andalso (not al_null(al_car(Iq)))) of
                true -> al_car(Iq);
                false -> nil
            end,
            xae_trait_ctr_binds(
                al_cdr(Tps),
                al_cdr(Ips),
                case ((Tn =:= nil orelse Tn =:= []) orelse
                    (In =:= nil orelse In =:= []) orelse
                    (string:lowercase(al_str(Tn)) =:= string:lowercase(al_str(In))) orelse
                    (string:lowercase(al_str(Tn)) =:= "result")) of
                    true -> Acc;
                    false -> al_cons([Tn, In], Acc)
                end
            )
    end.

%% Wraps each contract predicate in the `let` of `binds` (when there is any).
xae_trait_wrap_preds(Ps, Binds, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_trait_wrap_preds(
                al_cdr(Ps),
                Binds,
                al_cons(case (Binds =:= nil orelse Binds =:= []) of
                    true -> al_car(Ps);
                    false -> ['let', Binds, al_car(Ps)]
                end, Acc)
            )
    end.

%% The predicates of every `requires` (kind "requires") or `ensures` clause of a trait method, in order, each in
%% scope of the trait's parameter names bound to the impl's: capture-free by construction, the meaning the
%% compiler and alien-lean's capture-avoiding substitution give the same contract.
% -spec xae_trait_ctr_preds(any(), string(), any(), any()) -> any().
xae_trait_ctr_preds(Cs, Kind, Binds, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Cs)) andalso
            is_atom(al_car(al_car(Cs))) andalso
            (string:lowercase(al_str(al_car(al_car(Cs)))) =:= Kind)) of
            true -> xae_trait_ctr_preds(
                al_cdr(Cs),
                Kind,
                Binds,
                xae_rev_append(xae_trait_wrap_preds(al_cdr(al_car(Cs)), Binds, nil), Acc)
            );
            false -> xae_trait_ctr_preds(al_cdr(Cs), Kind, Binds, Acc)
        end
    end.

%% Rejects an impl whose return does not carry exactly the signature predicate of the trait method's return, as the
%% compiler's signature check does: a plain two-element `-> (T pred)` predicate is part of a method signature, never
%% carried onto an impl, so an impl declared `-> T` was accepted with the trait's predicate silently dropped, and an impl
%% declared `-> (i64 (> result 0))` against a trait's `-> i64` or `-> Even` was accepted though every compiled build
%% refuses it. A refinement (`-> Even`, `-> (i64 r (> r 0))`) is an `ensures`, never part of the signature. The trait's
%% return is read in the trait's own type scope, where its parameter `a` never names a refined alias `A`.
% -spec xae_impl_chk_ret_pred(any(), any(), string(), string(), string(), string(), any(), any(), any()) -> any().
xae_impl_chk_ret_pred(Rawret, Tret, Mlow, Tname, Ty, Tp, Tysym, Smap, Btp) ->
    case (xae_t12_sig_pred(Rawret, Smap, Btp) =:= xae_t12_sig_pred(Tret, Smap, al_put(Btp, Tp, true))) of
        true -> true;
        false -> xae_raise(("Impl error: method " ++ Mlow ++ " of trait " ++ Tname ++ " for " ++ Ty ++ " must return " ++ xae_format_sexp(xae_subst_tparam(Tret, Tp, Tysym)) ++ ", got " ++ xae_format_sexp(Rawret)))
    end.

%% The predicate a `->` return keeps in a method signature: that of the plain two-element Wave-T11 `(T pred)` shape,
%% nil for a refinement the compiler carries as an `ensures` instead (`xae-t12-trait-ret`) and for any other return.
xae_t12_sig_pred(Rawret, Smap, Tpset) ->
    case al_null(xae_t12_trait_ret(Rawret, Smap, Tpset)) of
        true -> al_cdr(xae_split_ret_refinement_tp(Rawret, Smap, Tpset));
        false -> nil
    end.

%% Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
%% like any other free name they read, with the compiler's diagnostic (`xa-tr-chk-ctr-capture`): the clauses run inside
%% the impl, where that parameter shadows the name, so a trait method refined with `Even` (or written `(requires (even-p
%% y))` or `(requires (funcall even-p y))`) reached an impl parameter `even-p` instead. A trait parameter's name is
%% exempt: the carried clause rebinds it to the impl argument in its slot.
% -spec xae_trait_chk_ctr_capture(any(), any(), any(), string(), string(), string(), any()) -> any().
xae_trait_chk_ctr_capture(Cs, Tps, Ips, Mlow, Tname, Ty, Smap) ->
    Tset = xae_t12_fv_add_names(Tps, #{}),
    Iset = xae_t12_fv_add_names(Ips, #{}),
    Hit = xae_trait_capture_hit(Cs, Tset, Iset, Smap, nil),
    Vhit = case (Hit =:= nil orelse Hit =:= []) of
        true -> xae_trait_capture_hit(Cs, Tset, Iset, Smap, true);
        false -> nil
    end,
    case ((Hit =:= nil orelse Hit =:= []) andalso (Vhit =:= nil orelse Vhit =:= [])) of
        true -> true;
        false ->
            xae_raise(
                ("Impl error: a contract of method " ++ Mlow ++ " of trait " ++ Tname ++ " carried onto its impl for " ++ Ty ++ case (Hit =:= nil orelse Hit =:= []) of
                    true -> " references ";
                    false -> " calls "
                end ++ case (Hit =:= nil orelse Hit =:= []) of
                    true -> Vhit;
                    false -> Hit
                end ++ ", which an impl parameter of the same name shadows there; rename that parameter")
            )
    end.

%% First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
%% that `iset` binds and `tset` does not, or nil.
% -spec xae_trait_capture_hit(any(), any(), any(), any(), boolean()) -> any().
xae_trait_capture_hit(Cs, Tset, Iset, Smap, Refs) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cs)) andalso
            is_atom(al_car(al_car(Cs))) andalso
            (not al_null(al_car(al_car(Cs)))) andalso
            al_truthy(begin
                H = string:lowercase(al_str(al_car(al_car(Cs)))),
                ((H =:= "requires") orelse (H =:= "ensures"))
            end)) of
            true -> Ns = case al_truthy(Refs) of
                true -> xae_t12_free_refs(al_cdr(al_car(Cs)), Smap, #{});
                false -> xae_t12_hy_heads(al_cdr(al_car(Cs)), Smap, #{})
            end,
            Hit = xae_trait_capture_key(maps:keys(Ns), Tset, Iset),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xae_trait_capture_hit(al_cdr(Cs), Tset, Iset, Smap, Refs);
                false -> Hit
            end;
            false -> xae_trait_capture_hit(al_cdr(Cs), Tset, Iset, Smap, Refs)
        end
    end.

%% First key of `ks` that `iset` binds and `tset` does not, or nil.
xae_trait_capture_key(Ks, Tset, Iset) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> nil;
        false -> case (maps:is_key(al_car(Ks), Iset) andalso (not maps:is_key(al_car(Ks), Tset))) of
            true -> al_car(Ks);
            false -> xae_trait_capture_key(al_cdr(Ks), Tset, Iset)
        end
    end.

%% Builds the closure of one `(def m ((x T) ...) -> R body ...)` impl clause after checking it against the trait
%% signature, giving it the same runtime parameter and return guards an ordinary typed def gets. `btp` is the type
%% scope of a parameterized impl's type parameters (and a default body's trait parameter). Its declared effects must
%% equal the trait method's as a set (compiler parity; covariance applies to effect type arguments only). Its own
%% `requires`/`ensures`/`decreases` clauses are split off like a def's, and the trait's contracts (renamed onto the
%% impl's parameters) precede them, so `--check-contracts` checks an impl exactly as the compiler does.
% -spec xae_impl_build_method(any(), any(), string(), string(), any(), string(), any(), any()) -> any().
xae_impl_build_method(Dform, Rec, Tname, Ty, Tysym, Tp, Btp, Genv) ->
    N = xae_proper_list_len_loop(Dform, 0),
    case ((N < 4) orelse (not al_truthy(xae_impl_def_head_p(al_car(Dform))))) of
        true -> xae_raise(("Impl error: impl of trait " ++ Tname ++ " for " ++ Ty ++ " expects (def <method> ((x T) ...) -> R body ...)"));
        false ->
            Hdr = al_car(al_cdr(Dform)),
            Params = al_nth(2, Dform),
            After = al_cdr(al_cdr(al_cdr(Dform))),
            Mlow = al_at(Rec, 0),
            case ((not is_atom(Hdr)) orelse (Hdr =:= nil orelse Hdr =:= [])) of
                true -> xae_raise(("Impl error: impl method of trait " ++ Tname ++ " for " ++ Ty ++ " must have a plain name"));
                false -> case (not (xae_base_name(string:lowercase(al_str(Hdr))) =:= xae_base_name(Mlow))) of
                    true -> xae_raise(("Impl error: expected method " ++ Mlow ++ " of trait " ++ Tname));
                    false -> case al_truthy(xae_params_bind_result_p(Params)) of
                        true -> xae_raise(("Impl error: method " ++ Mlow ++ " of trait " ++ Tname ++ " for " ++ Ty ++ " may not name a parameter result (result names the return value in contracts)"));
                        false -> case (not ((is_list(After) andalso After =/= []) andalso
                            is_atom(al_car(After)) andalso
                            (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                            al_pairp(al_cdr(After)) andalso
                            al_pairp(al_cdr(al_cdr(After))))) of
                            true -> xae_raise(("Impl error: method " ++ Mlow ++ " of trait " ++ Tname ++ " for " ++ Ty ++ " requires a -> return type and a body"));
                            false -> Smap = xae_genv_structs(Genv),
                            Rawret = al_car(al_cdr(After)),
                            Rpair = xae_split_ret_refinement(Rawret, Smap, Btp),
                            Ret = al_car(Rpair),
                            Rpred = al_cdr(Rpair),
                            Rem = xae_split_defun_cap(al_cdr(al_cdr(After)), #{}),
                            Cinfo = xae_split_contracts_loop(Rem, nil, nil, nil),
                            Body = al_at(Cinfo, 3),
                            Binds = xae_trait_ctr_binds(al_at(Rec, 1), Params, nil),
                            Tctrs = case (al_len(Rec) >= 7) of
                                true -> al_at(Rec, 6);
                                false -> nil
                            end,
                            _Cc = xae_trait_chk_ctr_capture(Tctrs, al_at(Rec, 1), Params, Mlow, Tname, Ty, Smap),
                            Treqs = xae_trait_ctr_preds(Tctrs, "requires", Binds, nil),
                            Tens = xae_trait_ctr_preds(Tctrs, "ensures", Binds, nil),
                            _Ar = xae_impl_chk_arity(Params, Rec, Mlow, Tname, Ty),
                            _Pt = xae_impl_chk_param_types(Params, al_at(Rec, 1), Mlow, Tname, Ty, Tp, Tysym, Smap, Btp),
                            _Rt = xae_impl_chk_type(
                                Ret,
                                al_car(xae_split_ret_refinement(al_at(Rec, 2), Smap, Btp)),
                                ("method " ++ Mlow),
                                "must return",
                                Tname,
                                Ty,
                                Tp,
                                Tysym,
                                Smap,
                                true,
                                Btp
                            ),
                            _R2 = xae_impl_chk_ret_pred(Rawret, al_at(Rec, 2), Mlow, Tname, Ty, Tp, Tysym, Smap, Btp),
                            _Ec = case al_truthy(xae_eff_same_p(xae_defun_cap_spec(al_cdr(al_cdr(After))), al_at(Rec, 3))) of
                                true -> true;
                                false -> xae_raise(("Impl error: method " ++ Mlow ++ " of trait " ++ Tname ++ " for " ++ Ty ++ " declares effects that differ from the trait"))
                            end,
                            Pinfo = xae_parse_params_with_reqs(Params, "impl method", Smap, Btp, #{}),
                            _Rv = case (al_at(Pinfo, 2) >= 0) of
                                true -> xae_raise(("Impl error: method " ++ Mlow ++ " of trait " ++ Tname ++ " cannot take &rest parameters"));
                                false -> true
                            end,
                            Reqs = (al_at(Pinfo, 1) ++ (Treqs ++ al_at(Cinfo, 0))),
                            Ens = (Tens ++ (al_at(Cinfo, 1) ++ case (Rpred =:= nil orelse Rpred =:= []) of
    true -> nil;
    false -> [Rpred]
end)),
                            Decs = al_at(Cinfo, 2),
                            _Bv = xae_validate_exprs_types(Body, Smap, Btp, #{}),
                            _Qv = xae_validate_exprs_types(Reqs, Smap, Btp, #{}),
                            _Ev = xae_validate_exprs_types(Ens, Smap, Btp, #{}),
                            _Dv = xae_validate_exprs_types(Decs, Smap, Btp, #{}),
                            Sh0 = xae_xat_shadow_params(Params, #{}, Btp, Smap),
                            _Au = xae_xat_audit_def_parts(Body, Reqs, Ens, Decs, Sh0, xae_xat_decl_tyname(Ret, Btp, Smap), Smap, nil),
                            xae_make_clo_trc(
                                al_at(Pinfo, 0),
                                Body,
                                case (al_len(Btp) =:= 0) of
                                    true -> nil;
                                    false -> [['__xa_tscope' | al_cons(Btp, #{})]]
                                end,
                                Genv,
                                Mlow,
                                Reqs,
                                Ens,
                                Decs,
                                xae_opt_pts(xae_params_ptypes(Params, Btp, Smap)),
                                xae_ret_marker(Ret, Btp, Smap),
                                -1,
                                xae_caps_spec_mask(xae_defun_cap_spec(al_cdr(al_cdr(After))), #{}, true)
                            )
                        end
                    end
                end
            end
    end.

%% Builds the method-name set of an impl and defines each method closure in the global binding map, rejecting
%% unknown method names and duplicate definitions.
% -spec xae_impl_methods_loop(any(), any(), string(), string(), any(), string(), any(), any(), any()) -> any().
xae_impl_methods_loop(Dfs, Trec, Tname, Ty, Tysym, Tp, Btp, Genv, Acc) ->
    case (Dfs =:= nil orelse Dfs =:= []) of
        true -> {values, Acc, Genv};
        false -> case (not (is_list(Dfs) andalso Dfs =/= [])) of
            true -> xae_raise(("Impl error: malformed impl of trait " ++ Tname ++ " for " ++ Ty));
            false -> Dform = al_car(Dfs),
            Mraw = case ((is_list(Dform) andalso Dform =/= []) andalso
                al_pairp(al_cdr(Dform)) andalso
                is_atom(al_car(al_cdr(Dform))) andalso
                (not al_null(al_car(al_cdr(Dform))))) of
                true -> string:lowercase(al_str(al_car(al_cdr(Dform))));
                false -> ""
            end,
            Rec = case (Mraw =:= "") of
                true -> nil;
                false -> xae_trait_method_rec(al_at(Trec, 2), Mraw)
            end,
            Mnm = case (Rec =:= nil orelse Rec =:= []) of
                true -> Mraw;
                false -> al_at(Rec, 0)
            end,
            case (Mraw =:= "") of
                true -> xae_raise(("Impl error: malformed method clause in impl of trait " ++ Tname ++ " for " ++ Ty));
                false -> case (Rec =:= nil orelse Rec =:= []) of
                    true -> xae_raise(("Impl error: trait " ++ Tname ++ " has no method " ++ Mraw));
                    false -> case maps:is_key(al_sym(Mnm), Acc) of
                        true -> xae_raise(("Impl error: duplicate method " ++ Mnm ++ " in impl of trait " ++ Tname ++ " for " ++ Ty));
                        false -> Clo = xae_impl_build_method(Dform, Rec, Tname, Ty, Tysym, Tp, Btp, Genv),
                        xae_impl_methods_loop(
                            al_cdr(Dfs),
                            Trec,
                            Tname,
                            Ty,
                            Tysym,
                            Tp,
                            Btp,
                            xae_env_define_global(
                                al_sym(xae_xat_impl_name(Tname, Ty, Mnm)),
                                Clo,
                                xae_env_define_global(xae_impl_fn_sym(Tname, Ty, Mnm), Clo, Genv)
                            ),
                            al_put(Acc, al_sym(Mnm), true)
                        )
                    end
                end
            end
        end
    end.

%% Substitutes the trait's type parameter inside the type of every `(name type)` parameter (never inside a name).
% -spec xae_subst_param_types(any(), string(), any(), any()) -> any().
xae_subst_param_types(Ps, Tp, Tysym, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xae_subst_param_types(
                al_cdr(Ps),
                Tp,
                Tysym,
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P) | al_cons(xae_subst_tparam(al_car(al_cdr(P)), Tp, Tysym), al_cdr(al_cdr(P)))];
                    false -> P
                end, Acc)
            )
    end.

%% The impl clause a trait's default method stands for at one impl: `(def m <params> -> <ret> [eff] body ...)` with
%% the trait's type parameter bound to the impl target in its signature.
% -spec xae_trait_default_form(any(), string(), any()) -> any().
xae_trait_default_form(Rec, Tp, Tysym) ->
    Dflt = al_at(Rec, 7),
    ([
    def,
    al_sym(al_at(Rec, 0)),
    xae_subst_param_types(al_at(Rec, 1), Tp, Tysym, nil),
    '->',
    xae_subst_tparam(al_at(Rec, 2), Tp, Tysym)
] ++ (al_at(Dflt, 0) ++ al_at(Dflt, 1))).

%% Inherits every default method an impl omits: each is built as the impl's own clause (same checks, guards and
%% published names), and a method the impl defines overrides its default.
% -spec xae_impl_fill_defaults(any(), string(), string(), any(), string(), any(), any(), any()) -> any().
xae_impl_fill_defaults(Ms, Tname, Ty, Tysym, Tp, Btp, Genv, Tbl) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> {values, Tbl, Genv};
        false ->
            Rec = al_car(Ms),
            Mnm = al_at(Rec, 0),
            case (maps:is_key(al_sym(Mnm), Tbl) orelse (al_len(Rec) < 8) orelse (not al_vecp(al_at(Rec, 7)))) of
                true -> xae_impl_fill_defaults(al_cdr(Ms), Tname, Ty, Tysym, Tp, Btp, Genv, Tbl);
                false ->
                    Clo = xae_impl_build_method(
                        xae_t21n_default_form(Rec, Tp, Tysym, Tname, Ty, xae_genv_structs(Genv)),
                        Rec,
                        Tname,
                        Ty,
                        Tysym,
                        Tp,
                        al_put(Btp, Tp, true),
                        Genv
                    ),
                    xae_impl_fill_defaults(
                        al_cdr(Ms),
                        Tname,
                        Ty,
                        Tysym,
                        Tp,
                        Btp,
                        xae_env_define_global(
                            al_sym(xae_xat_impl_name(Tname, Ty, Mnm)),
                            Clo,
                            xae_env_define_global(xae_impl_fn_sym(Tname, Ty, Mnm), Clo, Genv)
                        ),
                        al_put(Tbl, al_sym(Mnm), true)
                    )
            end
    end.

%% True when every method of a trait carries a default body, so an impl block may define none of them.
% -spec xae_trait_all_default_p(any()) -> boolean().
xae_trait_all_default_p(Ms) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> true;
        false -> case ((al_len(al_car(Ms)) >= 8) andalso al_vecp(al_at(al_car(Ms), 7))) of
            true -> xae_trait_all_default_p(al_cdr(Ms));
            false -> nil
        end
    end.

%% Rejects an impl whose target lacks an impl of a direct supertrait (each supertrait impl is itself checked against
%% its own supertraits, so the whole chain holds).
% -spec xae_impl_chk_supers(any(), string(), string(), any()) -> boolean().
xae_impl_chk_supers(Sups, Tname, Ty, Smap) ->
    case (not (is_list(Sups) andalso Sups =/= [])) of
        true -> true;
        false -> case al_null(xae_trait_resolve_name(al_car(Sups), Ty, Smap)) of
            true -> xae_raise(("Impl error: impl of trait " ++ Tname ++ " for " ++ Ty ++ " requires an impl of supertrait " ++ al_car(Sups) ++ " for " ++ Ty));
            false -> xae_impl_chk_supers(al_cdr(Sups), Tname, Ty, Smap)
        end
    end.

%% Records an impl whose supertraits must have impls once every top-level impl is registered (impls are evaluated in
%% source order, so the check is deferred to xae-impl-chk-pending and declaration order never matters).
% -spec xae_impl_defer_supers(any(), string(), string(), any()) -> any().
xae_impl_defer_supers(Sups, Tname, Ty, Smap) ->
    case (not (is_list(Sups) andalso Sups =/= [])) of
        true -> Smap;
        false -> al_put(Smap, '__xat_pending_sup', al_cons(al_vec([Tname, Ty, Sups]), al_map_get_or(Smap, '__xat_pending_sup', nil)))
    end.

%% End-of-load supertrait audit over every deferred impl, in source order.
% -spec xae_impl_chk_pending(any(), any()) -> boolean().
xae_impl_chk_pending(Ps, Smap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false ->
            xae_impl_chk_supers(al_at(al_car(Ps), 2), al_at(al_car(Ps), 0), al_at(al_car(Ps), 1), Smap),
            xae_impl_chk_pending(al_cdr(Ps), Smap)
    end.

%% Picks elements from `xs` at 0-based indices `idxs` in order for index-mapped supertrait obligations.
% local
xae_t15_pick_idxs(Xs, Idxs, Acc) ->
    case (not (is_list(Idxs) andalso Idxs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t15_pick_idxs(Xs, al_cdr(Idxs), al_cons(xae_list_nth(Xs, al_car(Idxs)), Acc))
    end.

%% True when `want` is in `trs` or in the transitive supertraits of any trait in `trs`.
% local
% -spec xae_t15_traits_cover_p(any(), string(), any(), integer()) -> boolean().
xae_t15_traits_cover_p(Trs, Want, Smap, Depth) ->
    case ((not (is_list(Trs) andalso Trs =/= [])) orelse (Depth > 16)) of
        true -> nil;
        false -> case (al_car(Trs) =:= Want) of
            true -> true;
            false -> Trec = xae_lookup_trait(al_car(Trs), Smap),
            Sups = case ((not (Trec =:= nil orelse Trec =:= [])) andalso (al_len(Trec) >= 4)) of
                true -> al_at(Trec, 3);
                false -> nil
            end,
            case al_truthy(xae_t15_traits_cover_p(Sups, Want, Smap, al_wrap((Depth + 1)))) of
                true -> true;
                false -> xae_t15_traits_cover_p(al_cdr(Trs), Want, Smap, Depth)
            end
        end
    end.

%% Expands non-variable type aliases on a single target expression while leaving impl variables intact.
% local
xae_t15_expand_req_ty(Ty, Tpset, Smap) ->
    case (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        maps:is_key(string:lowercase(al_str(Ty)), Tpset)) of
        true -> Ty;
        false -> xae_expand_type(Ty, Smap, Tpset, #{}, #{})
    end.

%% Expands non-variable elements across a target tuple.
% local
xae_t15_expand_req_tuple(Xs, Tpset, Smap, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t15_expand_req_tuple(
                al_cdr(Xs),
                Tpset,
                Smap,
                al_cons(xae_t15_expand_req_ty(al_car(Xs), Tpset, Smap), Acc)
            )
    end.

%% True when every element of `xs` is a concrete symbol not in `tpset`.
% local
% -spec xae_t15_all_conc_syms_p(any(), any()) -> boolean().
xae_t15_all_conc_syms_p(Xs, Tpset) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false -> case (is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (not maps:is_key(string:lowercase(al_str(al_car(Xs))), Tpset))) of
            true -> xae_t15_all_conc_syms_p(al_cdr(Xs), Tpset);
            false -> nil
        end
    end.

%% Binds constructor pattern variables `vars` to argument types `args` in `sub`.
% local
xae_t15_bind_pat_vars(Vars, Args, Sub) ->
    case ((not (is_list(Vars) andalso Vars =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Sub;
        false -> xae_t15_bind_pat_vars(al_cdr(Vars), al_cdr(Args), al_put(Sub, al_car(Vars), al_car(Args)))
    end.

%% Matches a registered impl pattern tuple `epats` against `req`, returning `(values ok sub)`.
% local
xae_t15_match_epats(Epats, Req, Tpset, Smap, Sub) ->
    case ((Epats =:= nil orelse Epats =:= []) andalso (Req =:= nil orelse Req =:= [])) of
        true -> {values, true, Sub};
        false -> case ((Epats =:= nil orelse Epats =:= []) orelse (Req =:= nil orelse Req =:= [])) of
            true -> {values, nil, Sub};
            false -> Pat = al_car(Epats),
            K = al_at(Pat, 0),
            A = xae_t15_expand_req_ty(al_car(Req), Tpset, Smap),
            case (K =:= var) of
                true -> xae_t15_match_epats(al_cdr(Epats), al_cdr(Req), Tpset, Smap, al_put(Sub, al_at(Pat, 1), A));
                false -> case (K =:= conc) of
                    true -> case (is_atom(A) andalso
                        (not (A =:= nil orelse A =:= [])) andalso
                        (not maps:is_key(string:lowercase(al_str(A)), Tpset)) andalso
                        (string:lowercase(al_str(A)) =:= al_at(Pat, 1))) of
                        true -> xae_t15_match_epats(al_cdr(Epats), al_cdr(Req), Tpset, Smap, Sub);
                        false -> {values, nil, Sub}
                    end;
                    false -> case (K =:= ctor) of
                        true -> case ((is_list(A) andalso A =/= []) andalso
                            al_truthy(xae_proper_list_p(A)) andalso
                            is_atom(al_car(A)) andalso
                            (not al_null(al_car(A))) andalso
                            (string:lowercase(al_str(al_car(A))) =:= al_at(Pat, 1)) andalso
                            (xae_proper_list_len_loop(al_cdr(A), 0) =:= xae_proper_list_len_loop(al_at(Pat, 2), 0))) of
                            true ->
                                xae_t15_match_epats(
                                    al_cdr(Epats),
                                    al_cdr(Req),
                                    Tpset,
                                    Smap,
                                    xae_t15_bind_pat_vars(al_at(Pat, 2), al_cdr(A), Sub)
                                );
                            false -> {values, nil, Sub}
                        end;
                        false -> {values, nil, Sub}
                    end
                end
            end
        end
    end.

%% Checks every trait in `trs` is entailed for single type `ty` under `tpset`/`cns`.
% local
% -spec xae_t15_entail_ty_traits_p(any(), any(), any(), any(), any(), integer()) -> boolean().
xae_t15_entail_ty_traits_p(Trs, Ty, Tpset, Cns, Smap, Depth) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t15_entail_tuple_p(al_car(Trs), [Ty], Tpset, Cns, Smap, Depth)) of
            true -> xae_t15_entail_ty_traits_p(al_cdr(Trs), Ty, Tpset, Cns, Smap, Depth);
            false -> nil
        end
    end.

%% Checks every element constraint `(var tr ...)` of a matched parameterized impl against `sub`.
% local
% -spec xae_t15_entail_cns_p(any(), any(), any(), any(), any(), integer()) -> boolean().
xae_t15_entail_cns_p(Ecns, Sub, Tpset, Cns, Smap, Depth) ->
    case (not (is_list(Ecns) andalso Ecns =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t15_entail_ty_traits_p(
            al_cdr(al_car(Ecns)),
            maps:get(al_car(al_car(Ecns)), Sub, nil),
            Tpset,
            Cns,
            Smap,
            Depth
        )) of
            true -> xae_t15_entail_cns_p(al_cdr(Ecns), Sub, Tpset, Cns, Smap, Depth);
            false -> nil
        end
    end.

%% Checks Wave-T11 parameterized impl element trait lists against constructor argument types.
% local
% -spec xae_t15_entail_par_args_p(any(), any(), any(), any(), any(), integer()) -> boolean().
xae_t15_entail_par_args_p(Args, TraitsList, Tpset, Cns, Smap, Depth) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse
        (not (is_list(TraitsList) andalso TraitsList =/= []))) of
        true -> true;
        false -> case al_truthy(xae_t15_entail_ty_traits_p(al_car(TraitsList), al_car(Args), Tpset, Cns, Smap, Depth)) of
            true -> xae_t15_entail_par_args_p(al_cdr(Args), al_cdr(TraitsList), Tpset, Cns, Smap, Depth);
            false -> nil
        end
    end.

%% Searches T15 `__impl_pats` entries for a matching impl whose own element constraints hold under `tpset`/`cns`.
% local
% -spec xae_t15_entail_pats_loop(any(), any(), any(), any(), any(), integer()) -> boolean().
xae_t15_entail_pats_loop(Entries, Req, Tpset, Cns, Smap, Depth) ->
    case (not (is_list(Entries) andalso Entries =/= [])) of
        true -> nil;
        false ->
            E = al_car(Entries),
            {values, Ok, Sub} = xae_t15_match_epats(al_at(E, 1), Req, Tpset, Smap, #{}),
            case (al_truthy(Ok) andalso
                al_truthy(xae_t15_entail_cns_p(al_at(E, 2), Sub, Tpset, Cns, Smap, al_wrap((Depth + 1))))) of
                true -> true;
                false -> xae_t15_entail_pats_loop(al_cdr(Entries), Req, Tpset, Cns, Smap, Depth)
            end
    end.

%% Lowercases concrete symbol elements into a list of strings for tuple-key lookup.
% local
xae_t15_req_sym_strs(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t15_req_sym_strs(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc))
    end.

%% True when target tuple `req` implements trait `tr` under impl variables `tpset` and bounds `cns`.
% local
% -spec xae_t15_entail_tuple_p(string(), any(), any(), any(), any(), integer()) -> boolean().
xae_t15_entail_tuple_p(Tr, Req, Tpset, Cns, Smap, Depth) ->
    case ((Depth > 16) orelse (not (is_list(Req) andalso Req =/= []))) of
        true -> nil;
        false -> case al_null(al_cdr(Req)) of
            true -> Ty = xae_t15_expand_req_ty(al_car(Req), Tpset, Smap),
            case (is_atom(Ty) andalso
                (not (Ty =:= nil orelse Ty =:= [])) andalso
                maps:is_key(string:lowercase(al_str(Ty)), Tpset)) of
                true -> xae_t15_traits_cover_p(xae_tcon_traits_of(Cns, string:lowercase(al_str(Ty))), Tr, Smap, 0);
                false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
                    true -> case (not al_null(xae_trait_resolve_name(Tr, string:lowercase(al_str(Ty)), Smap))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xae_t15_entail_pats_loop(
                                al_map_get_or(Smap, al_sym(("__impl_pats:" ++ Tr)), nil),
                                [Ty],
                                Tpset,
                                Cns,
                                Smap,
                                Depth
                            )
                    end;
                    false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                        al_truthy(xae_proper_list_p(Ty)) andalso
                        is_atom(al_car(Ty)) andalso
                        (not al_null(al_car(Ty)))) of
                        true -> Ctor = string:lowercase(al_str(al_car(Ty))),
                        Par = maps:get(xae_impl_par_key(Tr, Ctor), Smap, nil),
                        case ((not (Par =:= nil orelse Par =:= [])) andalso
                            (xae_proper_list_len_loop(al_at(Par, 1), 0) =:= xae_proper_list_len_loop(al_cdr(Ty), 0)) andalso
                            al_truthy(xae_t15_entail_par_args_p(al_cdr(Ty), al_at(Par, 2), Tpset, Cns, Smap, al_wrap((Depth + 1))))) of
                            true -> true;
                            false ->
                                xae_t15_entail_pats_loop(
                                    al_map_get_or(Smap, al_sym(("__impl_pats:" ++ Tr)), nil),
                                    [Ty],
                                    Tpset,
                                    Cns,
                                    Smap,
                                    Depth
                                )
                        end;
                        false -> nil
                    end
                end
            end;
            false -> Ereq = xae_t15_expand_req_tuple(Req, Tpset, Smap, nil),
            case case al_truthy(xae_t15_all_conc_syms_p(Ereq, Tpset)) of
                true ->
                    (not al_null(xae_lookup_impl(Tr, xae_t15_tuple_key(xae_t15_req_sym_strs(Ereq, nil)), Smap)));
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xae_t15_entail_pats_loop(
                        al_map_get_or(Smap, al_sym(("__impl_pats:" ++ Tr)), nil),
                        Ereq,
                        Tpset,
                        Cns,
                        Smap,
                        Depth
                    )
            end
        end
    end.

%% Checks all index-mapped supertrait obligations of one Wave-T15 impl.
% local
% -spec xae_t15_chk_pending_supers(any(), string(), any(), any(), any(), any()) -> boolean().
xae_t15_chk_pending_supers(Smaps, Tname, Targets, Tpset, Cns, Smap) ->
    case (not (is_list(Smaps) andalso Smaps =/= [])) of
        true -> true;
        false ->
            Sm = al_car(Smaps),
            Slow = al_car(Sm),
            Req = xae_t15_pick_idxs(Targets, al_cdr(Sm), nil),
            case al_truthy(xae_t15_entail_tuple_p(Slow, Req, Tpset, Cns, Smap, 0)) of
                true -> xae_t15_chk_pending_supers(al_cdr(Smaps), Tname, Targets, Tpset, Cns, Smap);
                false ->
                    xae_raise(
                        ("Impl error: " ++ case al_null(al_cdr(Req)) of
                            true -> ("type " ++ xae_format_sexp(al_car(Req)));
                            false -> ("types " ++ xae_format_sexp(Req))
                        end ++ " must implement supertrait " ++ Slow ++ " required by " ++ Tname)
                    )
            end
    end.

%% Checks one associated type's declared trait bounds against the type an impl bound it to.
% local
% -spec xae_t15_chk_one_abound(any(), string(), string(), string(), any(), any(), any(), any()) -> boolean().
xae_t15_chk_one_abound(Bnds, Anm, Tname, Key, Bty, Tpset, Cns, Smap) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> true;
        false -> case al_truthy(xae_t15_entail_tuple_p(al_car(Bnds), [Bty], Tpset, Cns, Smap, 0)) of
            true -> xae_t15_chk_one_abound(al_cdr(Bnds), Anm, Tname, Key, Bty, Tpset, Cns, Smap);
            false -> xae_raise(("Impl error: associated type " ++ Anm ++ " of impl of trait " ++ Tname ++ " for " ++ Key ++ " is bound to " ++ xae_format_sexp(Bty) ++ ", which does not implement its bound " ++ al_car(Bnds)))
        end
    end.

%% Checks all declared associated-type bounds for one Wave-T15 impl.
% local
% -spec xae_t15_chk_pending_abounds(any(), string(), string(), any(), any(), any(), any()) -> boolean().
xae_t15_chk_pending_abounds(Assocs, Tname, Key, Abinds, Tpset, Cns, Smap) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> true;
        false ->
            A = al_car(Assocs),
            Anm = al_at(A, 0),
            Bnds = al_at(A, 1),
            Bty = case maps:is_key(Anm, Abinds) of
                true -> maps:get(Anm, Abinds, nil);
                false -> maps:get(xae_base_name(Anm), Abinds, nil)
            end,
            case ((is_list(Bnds) andalso Bnds =/= []) andalso (not (Bty =:= nil orelse Bty =:= []))) of
                true -> xae_t15_chk_one_abound(Bnds, Anm, Tname, Key, Bty, Tpset, Cns, Smap);
                false -> true
            end,
            xae_t15_chk_pending_abounds(al_cdr(Assocs), Tname, Key, Abinds, Tpset, Cns, Smap)
    end.

%% End-of-load audit verifying index-mapped supertraits and associated-type bounds for every Wave-T15 impl.
% -spec xae_t15_chk_pending(any(), any()) -> boolean().
xae_t15_chk_pending(Ps, Smap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false ->
            P = al_car(Ps),
            Tname = al_at(P, 0),
            Key = al_at(P, 1),
            Targets = al_at(P, 2),
            Tpset = al_at(P, 3),
            Cns = al_at(P, 4),
            Abinds = al_at(P, 5),
            Trec = al_at(P, 6),
            Smaps = case (al_len(Trec) >= 7) of
                true -> al_at(Trec, 6);
                false -> nil
            end,
            Assocs = xae_t15_trec_assocs(Trec),
            xae_t15_chk_pending_supers(Smaps, Tname, Targets, Tpset, Cns, Smap),
            xae_t15_chk_pending_abounds(Assocs, Tname, Key, Abinds, Tpset, Cns, Smap),
            xae_t15_chk_pending(al_cdr(Ps), Smap)
    end.

%% Shared tail of plain and parameterized impls: method clauses, inherited defaults, completeness, then registration
%% of the method table (and of a parameterized impl's element constraints `par`) plus the deferred supertrait audit.
% -spec xae_impl_finish(any(), any(), string(), string(), any(), any(), any(), any()) -> any().
xae_impl_finish(Dfs, Trec, Tname, Ty, Tysym, Btp, Par, Genv) ->
    Smap = xae_genv_structs(Genv),
    _Nm = case ((not (is_list(Dfs) andalso Dfs =/= [])) andalso
        (not al_truthy(xae_trait_all_default_p(al_at(Trec, 2))))) of
        true -> xae_raise(("Impl error: impl of trait " ++ Tname ++ " for " ++ Ty ++ " defines no methods"));
        false -> true
    end,
    {values, Tbl, G1} = xae_impl_methods_loop(Dfs, Trec, Tname, Ty, Tysym, al_at(Trec, 1), Btp, Genv, #{}),
    {values, Tbl2, G2} = xae_impl_fill_defaults(al_at(Trec, 2), Tname, Ty, Tysym, al_at(Trec, 1), Btp, G1, Tbl),
    _Cc = xae_impl_chk_complete(al_at(Trec, 2), Tbl2, Tname, Ty),
    S2 = xae_impl_defer_supers(
        case (al_len(Trec) >= 4) of
            true -> al_at(Trec, 3);
            false -> nil
        end,
        Tname,
        Ty,
        al_put(xae_genv_structs(G2), xae_impl_key(Tname, Ty), Tbl2)
    ),
    {values, al_sym((Tname ++ "/" ++ Ty)), xae_genv_with_structs(
    G2,
    case (Par =:= nil orelse Par =:= []) of
        true -> S2;
        false -> al_put(S2, xae_impl_par_key(Tname, Ty), Par)
    end
)}.

%% Rejects an impl that omits any method the trait declares.
% -spec xae_impl_chk_complete(any(), any(), string(), string()) -> any().
xae_impl_chk_complete(Ms, Tbl, Tname, Ty) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> true;
        false -> case (not maps:is_key(al_sym(al_at(al_car(Ms), 0)), Tbl)) of
            true -> xae_raise(("Impl error: impl of trait " ++ Tname ++ " for " ++ Ty ++ " is missing method " ++ al_at(al_car(Ms), 0)));
            false -> xae_impl_chk_complete(al_cdr(Ms), Tbl, Tname, Ty)
        end
    end.

%% Evaluates an `(impl (Trait Type) (def m ...) ...)` declaration: validates the target type, rejects duplicate or
%% unknown traits, checks every method against the trait signature, and registers the impl for dispatch. The
%% parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) ...)` shape is handled by xae-eval-impl-par. A structural
%% record target is rejected first, with the compiler's wording, whichever shape the impl has.
xae_eval_impl(Args, Genv) ->
    case al_truthy(begin
        xae_t15r_chk_rec_targets(Args, xae_genv_structs(Genv)),
        nil
    end) of
        true -> nil;
        false -> case al_truthy(xae_t18b_impl_needs_p(Args, xae_genv_structs(Genv))) of
            true -> xae_t18b_eval_impl(Args, Genv);
            false -> case al_truthy(xae_t15_impl_needs_mp_p(Args, xae_genv_structs(Genv))) of
                true -> xae_t15_eval_impl(Args, Genv);
                false -> case (al_truthy(xae_impl_par_form_p(Args)) andalso
                    (not al_truthy(xae_impl_plain_hdr_p(al_car(Args), xae_genv_structs(Genv))))) of
                    true -> xae_eval_impl_par(Args, Genv);
                    false -> case ((not (is_list(Args) andalso Args =/= [])) orelse
                        (not al_truthy(xae_proper_list_p(Args))) orelse
                        (not al_pairp(al_car(Args))) orelse
                        (not (xae_proper_list_len_loop(al_car(Args), 0) =:= 2)) orelse
                        (not is_atom(al_car(al_car(Args)))) orelse
                        al_null(al_car(al_car(Args)))) of
                        true -> xae_raise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)");
                        false -> Smap = xae_genv_structs(Genv),
                        Tname = string:lowercase(al_str(al_car(al_car(Args)))),
                        Tysym = al_car(al_cdr(al_car(Args))),
                        Tyok = (is_atom(Tysym) andalso (not (Tysym =:= nil orelse Tysym =:= []))),
                        Ty = case al_truthy(Tyok) of
                            true -> string:lowercase(al_str(Tysym));
                            false -> ""
                        end,
                        Trec = xae_lookup_trait(Tname, Smap),
                        case (Trec =:= nil orelse Trec =:= []) of
                            true -> xae_raise(("Impl error: unknown trait " ++ Tname));
                            false -> case (not al_truthy(Tyok)) of
                                true -> xae_raise(("Impl error: invalid target type " ++ xae_format_sexp(Tysym) ++ " for trait " ++ Tname));
                                false -> case (not al_truthy(xae_impl_target_ok_p(Ty, Smap))) of
                                    true -> xae_raise(("Impl error: invalid target type " ++ Ty ++ " for trait " ++ Tname));
                                    false -> case (not al_null(xae_lookup_impl(Tname, Ty, Smap))) of
                                        true -> xae_raise(("Impl error: duplicate impl of trait " ++ Tname ++ " for " ++ Ty));
                                        false -> xae_impl_finish(al_cdr(Args), Trec, Tname, Ty, Tysym, #{}, nil, Genv)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Recognizes a parameterized impl using the shared Section 2.2 rule: the second element is a proper list
%% whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
% -spec xae_impl_par_form_p(any()) -> boolean().
xae_impl_par_form_p(Args) ->
    xae_t15_impl_par_form_p(Args).

%% Recognizes a plain `(KnownTrait Type)` impl header, so a malformed plain impl whose first method clause happens to
%% look like a `(Trait (Ctor a))` header still reports the plain impl's own diagnostic.
% -spec xae_impl_plain_hdr_p(any(), any()) -> boolean().
xae_impl_plain_hdr_p(H, Smap) ->
    ((is_list(H) andalso H =/= []) andalso
        (xae_proper_list_len_loop(H, 0) =:= 2) andalso
        is_atom(al_car(H)) andalso
        (not al_null(al_car(H))) andalso
        is_atom(al_car(al_cdr(H))) andalso
        (not al_null(al_car(al_cdr(H)))) andalso
        (not al_null(xae_lookup_trait(string:lowercase(al_str(al_car(H))), Smap)))).

%% Kind and type-argument count of a parameterized impl's type constructor: list, vec, pvec, the option `?` and pair
%% are built in (the compiler's `xa-tr-ctor-arity`), any other name must be a declared generic struct or data type;
%% (values "" 0) when it is none of them.
% -spec xae_impl_par_ctor(string(), any()) -> any().
xae_impl_par_ctor(Ctor, Smap) ->
    case ((Ctor =:= "list") orelse (Ctor =:= "vec") orelse (Ctor =:= "pvec") orelse (Ctor =:= "?")) of
        true -> {values, Ctor, 1};
        false -> case (Ctor =:= "pair") of
            true -> {values, Ctor, 2};
            false -> case (((not al_null(maps:get(al_sym(("__stype:" ++ Ctor)), Smap, nil))) orelse
                    (not al_null(maps:get(al_sym(("__dtype:" ++ Ctor)), Smap, nil)))) andalso
                is_number(xae_lookup_tdecl_arity(Ctor, Smap)) andalso
                (xae_lookup_tdecl_arity(Ctor, Smap) > 0)) of
                true -> {values, "user", xae_lookup_tdecl_arity(Ctor, Smap)};
                false -> {values, "", 0}
            end
        end
    end.

%% Rejects a constraint naming an undeclared trait in a parameterized impl's type-parameter list.
% -spec xae_impl_par_chk_cons(any(), string(), string(), any()) -> boolean().
xae_impl_par_chk_cons(Cns, Tname, Key, Smap) ->
    case (not (is_list(Cns) andalso Cns =/= [])) of
        true -> true;
        false -> Bad = xae_impl_first_unknown_trait(al_cdr(al_car(Cns)), Smap),
        case (Bad =:= nil orelse Bad =:= []) of
            true -> xae_impl_par_chk_cons(al_cdr(Cns), Tname, Key, Smap);
            false -> xae_raise(("Impl error: unknown trait " ++ Bad ++ " in constraint on type parameter " ++ al_car(al_car(Cns)) ++ " of impl " ++ Tname ++ " for " ++ Key))
        end
    end.

%% First trait of a list that is not declared, or nil.
xae_impl_first_unknown_trait(Trs, Smap) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> nil;
        false -> case al_null(xae_lookup_trait(al_car(Trs), Smap)) of
            true -> al_car(Trs);
            false -> xae_impl_first_unknown_trait(al_cdr(Trs), Smap)
        end
    end.

%% Validates the type arguments of a parameterized impl target, each a distinct impl type parameter (an effect
%% argument such as `!e` is erased and binds nothing), returning the per-position parameter names ("" for effects).
% -spec xae_impl_par_targs(any(), any(), string(), string(), any(), any()) -> any().
xae_impl_par_targs(Targs, Tpset, Tname, Key, Seen, Acc) ->
    case (not (is_list(Targs) andalso Targs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Targs),
            case al_truthy(xae_eff_sym_shape_p(A)) of
                true -> xae_impl_par_targs(al_cdr(Targs), Tpset, Tname, Key, Seen, al_cons("", Acc));
                false -> case (is_atom(A) andalso
                    (not (A =:= nil orelse A =:= [])) andalso
                    maps:is_key(string:lowercase(al_str(A)), Tpset) andalso
                    (not maps:is_key(string:lowercase(al_str(A)), Seen))) of
                    true -> Nm = string:lowercase(al_str(A)),
                    xae_impl_par_targs(al_cdr(Targs), Tpset, Tname, Key, al_put(Seen, Nm, true), al_cons(Nm, Acc));
                    false -> xae_raise(("Impl error: type argument " ++ xae_format_sexp(A) ++ " of the target of impl " ++ Tname ++ " for " ++ Key ++ " must be a distinct type parameter of the impl"))
                end
            end
    end.

%% Rejects a parameterized impl type parameter that its target type never mentions (nothing could bind it).
% -spec xae_impl_par_chk_used(any(), any(), string(), string()) -> boolean().
xae_impl_par_chk_used(Tps, Names, Tname, Key) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> true;
        false -> case al_truthy(xae_eff_member_p(al_car(Tps), Names)) of
            true -> xae_impl_par_chk_used(al_cdr(Tps), Names, Tname, Key);
            false -> xae_raise(("Impl error: type parameter " ++ al_car(Tps) ++ " of impl " ++ Tname ++ " for " ++ Key ++ " does not appear in its target type"))
        end
    end.

%% Constraint traits of each target position (nil for an unconstrained parameter or an effect argument).
xae_impl_par_traits(Names, Cns, Acc) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_impl_par_traits(
                al_cdr(Names),
                Cns,
                al_cons(case (al_car(Names) =:= "") of
                    true -> nil;
                    false -> xae_tcon_traits_of(Cns, al_car(Names))
                end, Acc)
            )
    end.

%% Evaluates a Wave-T11 parameterized impl `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`. The impl is keyed by
%% its type constructor (list, vec, pair or a generic struct/ADT), so a second impl of the same trait for the same
%% constructor (parameterized or not) is the duplicate-impl coherence error. Each dispatch validates the elements
%% the constrained positions hold against their traits (xae-trait-par-chk); an empty container is vacuously valid.
xae_eval_impl_par(Args, Genv) ->
    Smap = xae_genv_structs(Genv),
    Hdr = al_car(al_cdr(Args)),
    Tname = string:lowercase(al_str(al_car(Hdr))),
    Tysym = al_car(al_cdr(Hdr)),
    Trec = xae_lookup_trait(Tname, Smap),
    case (Trec =:= nil orelse Trec =:= []) of
        true -> xae_raise(("Impl error: unknown trait " ++ Tname));
        false -> case ((not al_truthy(xae_proper_list_p(Tysym))) orelse
            (not is_atom(al_car(Tysym))) orelse
            al_null(al_car(Tysym))) of
            true -> xae_raise(("Impl error: invalid target type " ++ xae_format_sexp(Tysym) ++ " for trait " ++ Tname));
            false -> Key = string:lowercase(al_str(al_car(Tysym))),
            {values, Kind, Arity} = xae_impl_par_ctor(Key, Smap),
            {values, Tps, Eps, Cns, _Wc} = xae_parse_fn_tparams_loop(al_car(Args), ("impl " ++ Tname), #{}, nil, nil, nil),
            case (Kind =:= "") of
                true -> xae_raise(("Impl error: invalid target type " ++ xae_format_sexp(Tysym) ++ " for trait " ++ Tname));
                false -> case (is_list(Eps) andalso Eps =/= []) of
                    true -> xae_raise(("Impl error: effect parameters are not supported in the type parameters of impl " ++ Tname ++ " for " ++ Key));
                    false -> case (Tps =:= nil orelse Tps =:= []) of
                        true -> xae_raise(("Impl error: parameterized impl of trait " ++ Tname ++ " for " ++ Key ++ " declares no type parameters"));
                        false -> case (not (xae_proper_list_len_loop(al_cdr(Tysym), 0) =:= Arity)) of
                            true -> xae_raise(("Impl error: target type " ++ xae_format_sexp(Tysym) ++ " of impl " ++ Tname ++ " expects " ++ al_str(Arity) ++ " type arguments"));
                            false -> case (not al_null(xae_lookup_impl(Tname, Key, Smap))) of
                                true -> xae_raise(("Impl error: duplicate impl of trait " ++ Tname ++ " for " ++ Key));
                                false -> _Cv = xae_impl_par_chk_cons(Cns, Tname, Key, Smap),
                                Tpset = xae_tparam_set(Tps, #{}),
                                Names = xae_impl_par_targs(al_cdr(Tysym), Tpset, Tname, Key, #{}, nil),
                                _Us = xae_impl_par_chk_used(Tps, Names, Tname, Key),
                                Par = al_vec([Kind, Names, xae_impl_par_traits(Names, Cns, nil)]),
                                xae_impl_finish(al_cdr(al_cdr(Args)), Trec, Tname, Key, Tysym, Tpset, Par, Genv)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Collects the parameter names a constrained generic header declares with exactly one type parameter.
% -spec xae_tcon_params_of(any(), string(), any()) -> any().
xae_tcon_params_of(Ps, Tp, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xae_tcon_params_of(
                al_cdr(Ps),
                Tp,
                case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (not al_null(al_car(P))) andalso
                    al_pairp(al_cdr(P)) andalso
                    is_atom(al_car(al_cdr(P))) andalso
                    (not al_null(al_car(al_cdr(P)))) andalso
                    (string:lowercase(al_str(al_car(al_cdr(P)))) =:= Tp)) of
                    true -> al_cons(al_car(P), Acc);
                    false -> Acc
                end
            )
    end.

%% Builds the runtime spec `((tp (trait ...) (param ...)) ...)` a constrained generic checks on entry, skipping
%% constraints whose type parameter types no parameter (nothing observable to check).
xae_tcon_spec(Cs, Params, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cs),
            Names = xae_tcon_params_of(Params, al_car(C), nil),
            xae_tcon_spec(
                al_cdr(Cs),
                Params,
                case (Names =:= nil orelse Names =:= []) of
                    true -> Acc;
                    false -> al_cons([al_car(C), al_cdr(C), Names], Acc)
                end
            )
    end.

%% Rejects a constrained generic header naming a trait that is not declared.
% -spec xae_validate_constraint_traits(any(), string(), string(), any()) -> any().
xae_validate_constraint_traits(Traits, Tp, Fname, Smap) ->
    case (not (is_list(Traits) andalso Traits =/= [])) of
        true -> true;
        false -> case al_null(xae_lookup_trait(al_car(Traits), Smap)) of
            true -> xae_raise(("Type error: unknown trait " ++ al_car(Traits) ++ " in constraint on type parameter " ++ Tp ++ " of " ++ Fname));
            false -> xae_validate_constraint_traits(al_cdr(Traits), Tp, Fname, Smap)
        end
    end.

%% Validates every trait constraint of a def/defun header against the declared traits.
% -spec xae_validate_constraints(any(), string(), any()) -> any().
xae_validate_constraints(Cs, Fname, Smap) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> true;
        false ->
            xae_validate_constraint_traits(al_cdr(al_car(Cs)), al_car(al_car(Cs)), Fname, Smap),
            xae_validate_constraints(al_cdr(Cs), Fname, Smap)
    end.

%% Rejects a constrained generic call whose concrete type implements none of the required traits (an int or num
%% impl covers a narrower numeric type under the most-specific-impl rule).
% -spec xae_tcon_chk_traits(any(), string(), string(), any()) -> any().
xae_tcon_chk_traits(Traits, Tp, Ty, Smap) ->
    case (not (is_list(Traits) andalso Traits =/= [])) of
        true -> true;
        false -> case al_null(xae_trait_resolve_name(al_car(Traits), Ty, Smap)) of
            true -> xae_raise(("Type error: type " ++ Ty ++ " does not implement trait " ++ al_car(Traits) ++ " (required by type parameter " ++ Tp ++ ")"));
            false -> xae_tcon_chk_traits(al_cdr(Traits), Tp, Ty, Smap)
        end
    end.

%% Collects the values the calling frame binds to the parameters declared with one constrained type parameter.
xae_tcon_arg_vals(Names, Lenv, Acc) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Ent = xae_lenv_find(al_car(Names), Lenv),
            xae_tcon_arg_vals(
                al_cdr(Names),
                Lenv,
                case (Ent =:= nil orelse Ent =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cdr(Ent), Acc)
                end
            )
    end.

%% Type key one argument binds a constrained type parameter to: the impl its first trait selects, else its own
%% runtime type name.
% -spec xae_tcon_bind_key(any(), any(), any()) -> string().
xae_tcon_bind_key(V, Traits, Smap) ->
    K = case (is_list(Traits) andalso Traits =/= []) of
        true -> xae_trait_resolve_val(al_car(Traits), V, Smap);
        false -> nil
    end,
    case (K =:= nil orelse K =:= []) of
        true -> xae_trait_val_tyname(V, Smap);
        false -> K
    end.

%% Resolves the single type a constrained type parameter is bound to in this call, joining fixnum and BigInt
%% arguments to int and rejecting a call that binds the parameter to two types that do not join.
% -spec xae_tcon_bind_loop(any(), any(), string(), any(), string()) -> string().
xae_tcon_bind_loop(Vals, Traits, Tp, Smap, Found) ->
    case (not (is_list(Vals) andalso Vals =/= [])) of
        true -> Found;
        false ->
            K = xae_tcon_bind_key(al_car(Vals), Traits, Smap),
            J = case (Found =:= "") of
                true -> K;
                false -> xae_tyname_join(Found, K)
            end,
            case (J =:= "") of
                true -> xae_raise(("Type error: type parameter " ++ Tp ++ " is bound to both " ++ Found ++ " and " ++ K ++ " in the same call"));
                false -> xae_tcon_bind_loop(al_cdr(Vals), Traits, Tp, Smap, J)
            end
    end.

%% Checks every argument bound to one constrained type parameter against each required trait, including the
%% element constraints of a parameterized impl it selects.
% -spec xae_tcon_vals_chk(any(), any(), string(), any()) -> boolean().
xae_tcon_vals_chk(Vals, Traits, Tp, Smap) ->
    case (not (is_list(Vals) andalso Vals =/= [])) of
        true -> true;
        false ->
            xae_tcon_val_traits_chk(al_car(Vals), Traits, Tp, Smap),
            xae_tcon_vals_chk(al_cdr(Vals), Traits, Tp, Smap)
    end.

%% Checks one argument against each trait a constrained type parameter requires.
% -spec xae_tcon_val_traits_chk(any(), any(), string(), any()) -> boolean().
xae_tcon_val_traits_chk(V, Traits, Tp, Smap) ->
    case (not (is_list(Traits) andalso Traits =/= [])) of
        true -> true;
        false ->
            K = xae_trait_resolve_val(al_car(Traits), V, Smap),
            case (K =:= nil orelse K =:= []) of
                true -> xae_raise(("Type error: type " ++ xae_trait_val_tyname(V, Smap) ++ " does not implement trait " ++ al_car(Traits) ++ " (required by type parameter " ++ Tp ++ ")"));
                false ->
                    xae_trait_par_chk(al_car(Traits), K, V, Smap),
                    xae_tcon_val_traits_chk(V, al_cdr(Traits), Tp, Smap)
            end
    end.

%% Checks one constrained type parameter of the calling frame: a consistent binding first, then its traits.
xae_tcon_check_one(Ent, Lenv, Genv) ->
    Smap = xae_genv_structs(Genv),
    Vals = xae_tcon_arg_vals(al_nth(2, Ent), Lenv, nil),
    _B = xae_tcon_bind_loop(Vals, al_car(al_cdr(Ent)), al_car(Ent), Smap, ""),
    xae_tcon_vals_chk(Vals, al_car(al_cdr(Ent)), al_car(Ent), Smap).

%% Verifies every trait constraint of a constrained generic call before its body runs.
xae_tcon_check(Spec, Lenv, Genv) ->
    case (not (is_list(Spec) andalso Spec =/= [])) of
        true -> true;
        false ->
            xae_tcon_check_one(al_car(Spec), Lenv, Genv),
            xae_tcon_check(al_cdr(Spec), Lenv, Genv)
    end.

%% Reads the trait list of one type parameter from a parsed constraint list.
% -spec xae_tcon_traits_of(any(), string()) -> any().
xae_tcon_traits_of(Cs, Tp) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> nil;
        false -> case (al_car(al_car(Cs)) =:= Tp) of
            true -> al_cdr(al_car(Cs));
            false -> xae_tcon_traits_of(al_cdr(Cs), Tp)
        end
    end.

%% Tests whether a trait name appears in a constraint's trait list.
% -spec xae_tcon_has_trait_p(string(), any()) -> boolean().
xae_tcon_has_trait_p(Tr, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_car(Xs) =:= Tr) of
            true -> true;
            false -> xae_tcon_has_trait_p(Tr, al_cdr(Xs))
        end
    end.

%% Transitive supertrait closure of a trait list, deduplicated: a `(a Ord)` constraint grants every trait Ord inherits.
xae_trait_closure(Todo, Smap, Acc) ->
    case (not (is_list(Todo) andalso Todo =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xae_eff_member_p(al_car(Todo), Acc)) of
            true -> xae_trait_closure(al_cdr(Todo), Smap, Acc);
            false -> Trec = xae_lookup_trait(al_car(Todo), Smap),
            xae_trait_closure(
                (case ((is_tuple(Trec) andalso element(1, Trec) =:= al_vec) andalso (al_len(Trec) >= 4)) of
                    true -> al_at(Trec, 3);
                    false -> nil
                end ++ al_cdr(Todo)),
                Smap,
                al_cons(al_car(Todo), Acc)
            )
        end
    end.

%% Maps each parameter whose declared type is a generic type parameter to `(tparam . traits)` for the audit below,
%% the traits being the transitive supertrait closure of the declared constraints.
xae_tcall_pmap(Ps, Tpset, Cs, Smap, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            xae_tcall_pmap(
                al_cdr(Ps),
                Tpset,
                Cs,
                Smap,
                case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (not al_null(al_car(P))) andalso
                    al_pairp(al_cdr(P)) andalso
                    is_atom(al_car(al_cdr(P))) andalso
                    (not al_null(al_car(al_cdr(P)))) andalso
                    maps:is_key(string:lowercase(al_str(al_car(al_cdr(P)))), Tpset)) of
                    true ->
                        Tp = string:lowercase(al_str(al_car(al_cdr(P)))),
                        al_put(Acc, string:lowercase(al_str(al_car(P))), al_cons(Tp, xae_trait_closure(xae_tcon_traits_of(Cs, Tp), Smap, nil)));
                    false -> Acc
                end
            )
    end.

%% Removes let/let*/par-let binder names from the trait-call audit scope.
xae_tcall_drop_let(Bnds, Pmap) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Pmap;
        false ->
            B = al_car(Bnds),
            xae_tcall_drop_let(
                al_cdr(Bnds),
                case (not (is_list(B) andalso B =/= [])) of
                    true -> Pmap;
                    false -> case (is_atom(al_car(B)) andalso (not al_null(al_car(B)))) of
                        true -> maps:remove(string:lowercase(al_str(al_car(B))), Pmap);
                        false -> case (al_pairp(al_car(B)) andalso
                            is_atom(al_car(al_car(B))) andalso
                            (not al_null(al_car(al_car(B))))) of
                            true -> maps:remove(string:lowercase(al_str(al_car(al_car(B)))), Pmap);
                            false -> Pmap
                        end
                    end
                end
            )
    end.

%% Removes lambda/bind/mv-let binder names from the trait-call audit scope.
xae_tcall_drop_params(Ps, Pmap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Pmap;
        false ->
            P = al_car(Ps),
            xae_tcall_drop_params(
                al_cdr(Ps),
                case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                    true -> maps:remove(string:lowercase(al_str(P)), Pmap);
                    false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                        true -> maps:remove(string:lowercase(al_str(al_car(P))), Pmap);
                        false -> Pmap
                    end
                end
            )
    end.

%% Rejects a trait method applied to a value whose declared type is a type parameter the header does not constrain
%% with that trait: no instantiation could pick an impl, so the typechecker rejects it and so does the evaluator.
% -spec xae_tcall_chk_args(any(), string(), string(), any()) -> any().
xae_tcall_chk_args(Args, Hn, Tr, Pmap) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            A = al_car(Args),
            Ent = case (is_atom(A) andalso (not (A =:= nil orelse A =:= []))) of
                true -> maps:get(string:lowercase(al_str(A)), Pmap, nil);
                false -> nil
            end,
            case ((not (Ent =:= nil orelse Ent =:= [])) andalso al_null(xae_tcon_has_trait_p(Tr, al_cdr(Ent)))) of
                true -> xae_raise(("Type error: type parameter " ++ al_car(Ent) ++ " lacks required trait constraint " ++ Tr));
                false -> xae_tcall_chk_args(al_cdr(Args), Hn, Tr, Pmap)
            end
    end.

%% Audits one call head: only a registered trait method can make its arguments an unconstrained trait call.
% -spec xae_tcall_chk_call(string(), any(), any(), any()) -> any().
xae_tcall_chk_call(Hn, Args, Pmap, Smap) ->
    Tr = xae_trait_of_method(Hn, Smap),
    case (Tr =:= nil orelse Tr =:= []) of
        true -> true;
        false -> xae_tcall_chk_args(Args, Hn, Tr, Pmap)
    end.

%% Walks a list of body forms for unconstrained trait calls.
xae_tcall_walk(Forms, Pmap, Smap) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            xae_tcall_walk_one(al_car(Forms), Pmap, Smap),
            xae_tcall_walk(al_cdr(Forms), Pmap, Smap)
    end.

%% Walks `let` / `par-let` binding RHS forms under outer `pmap`, then returns `pmap` with bound names dropped.
xae_tcall_walk_let_bnds(Bnds, Pmap, Bmap, IsStar, Smap) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Bmap;
        false ->
            B = al_car(Bnds),
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cdr(B);
                false -> nil
            end,
            _R = case (Rhs =:= nil orelse Rhs =:= []) of
                true -> true;
                false ->
                    xae_tcall_walk(
                        Rhs,
                        case al_truthy(IsStar) of
                            true -> Bmap;
                            false -> Pmap
                        end,
                        Smap
                    )
            end,
            Nbmap = xae_tcall_drop_let([B], Bmap),
            xae_tcall_walk_let_bnds(al_cdr(Bnds), Pmap, Nbmap, IsStar, Smap)
    end.

%% Walks `cond` clauses as expression lists rather than calls.
xae_tcall_walk_cond(Cls, Pmap, Smap) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            case al_pairp(al_car(Cls)) of
                true -> xae_tcall_walk(al_car(Cls), Pmap, Smap);
                false -> true
            end,
            xae_tcall_walk_cond(al_cdr(Cls), Pmap, Smap)
    end.

%% Walks `case` clause bodies without mistaking datum keys for calls.
xae_tcall_walk_case(Cls, Pmap, Smap) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            case al_pairp(al_car(Cls)) of
                true -> xae_tcall_walk(al_cdr(al_car(Cls)), Pmap, Smap);
                false -> true
            end,
            xae_tcall_walk_case(al_cdr(Cls), Pmap, Smap)
    end.

%% Removes every pattern-bound variable (skipping quoted data, wildcards, and ADT constructors) from `pmap`.
xae_tcall_drop_pat_loop(Pat, Pmap, Smap) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> Pmap;
        false -> case is_atom(Pat) of
            true -> S = string:lowercase(al_str(Pat)),
            case ((S =:= "_") orelse
                (S =:= "nil") orelse
                (S =:= "t") orelse
                (not al_null(xae_dvar_lookup(Pat, Smap)))) of
                true -> Pmap;
                false -> maps:remove(S, Pmap)
            end;
            false -> case (is_list(Pat) andalso Pat =/= []) of
                true -> case (is_atom(al_car(Pat)) andalso
                    (not al_null(al_car(Pat))) andalso
                    al_truthy(begin
                        H = string:lowercase(al_str(al_car(Pat))),
                        ((H =:= "quote") orelse (H =:= "quasiquote") orelse (H =:= "__xa_vec_lit"))
                    end)) of
                    true -> Pmap;
                    false -> xae_tcall_drop_pat_loop(al_cdr(Pat), xae_tcall_drop_pat_loop(al_car(Pat), Pmap, Smap), Smap)
                end;
                false -> Pmap
            end
        end
    end.

%% Drops pattern-bound names of a match/recv-match arm (`else` catch-all binds nothing).
xae_tcall_drop_pat(Pat, Pmap, Smap) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> Pmap;
        false -> xae_tcall_drop_pat_loop(Pat, Pmap, Smap)
    end.

%% Audits `match` / `recv-match` arms, dropping each clause's pattern binders for its guard and body.
% -spec xae_tcall_walk_match_cls(any(), boolean(), any(), any()) -> any().
xae_tcall_walk_match_cls(Cls, IsRecv, Pmap, Smap) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            C = al_car(Cls),
            case (is_list(C) andalso C =/= []) of
                true ->
                    Pat = al_car(C),
                    Crem = al_cdr(C),
                    case (al_truthy(IsRecv) andalso
                        (is_list(Pat) andalso Pat =/= []) andalso
                        is_atom(al_car(Pat)) andalso
                        (not al_null(al_car(Pat))) andalso
                        (string:lowercase(al_str(al_car(Pat))) =:= ":after")) of
                        true ->
                            xae_tcall_walk(al_cdr(Pat), Pmap, Smap),
                            xae_tcall_walk(Crem, Pmap, Smap);
                        false ->
                            Pm2 = xae_tcall_drop_pat(Pat, Pmap, Smap),
                            case ((is_list(Crem) andalso Crem =/= []) andalso
                                is_atom(al_car(Crem)) andalso
                                (not al_null(al_car(Crem))) andalso
                                (string:lowercase(al_str(al_car(Crem))) =:= ":when") andalso
                                al_pairp(al_cdr(Crem))) of
                                true ->
                                    xae_tcall_walk_one(al_car(al_cdr(Crem)), Pm2, Smap),
                                    xae_tcall_walk(al_cdr(al_cdr(Crem)), Pm2, Smap);
                                false -> xae_tcall_walk(Crem, Pm2, Smap)
                            end
                    end;
                false -> true
            end,
            xae_tcall_walk_match_cls(al_cdr(Cls), IsRecv, Pmap, Smap)
    end.

%% Audits depth-0 unquote holes inside a quasiquote template for unconstrained trait-method calls.
% -spec xae_tcall_walk_qq(any(), integer(), any(), any()) -> any().
xae_tcall_walk_qq(Q, Depth, Pmap, Smap) ->
    case (not (is_list(Q) andalso Q =/= [])) of
        true -> true;
        false -> case (is_atom(al_car(Q)) andalso
            (not al_null(al_car(Q))) andalso
            al_pairp(al_cdr(Q)) andalso
            al_null(al_cdr(al_cdr(Q)))) of
            true -> Hn = string:lowercase(al_str(al_car(Q))),
            case ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) of
                true -> case (Depth =:= 0) of
                    true -> xae_tcall_walk_one(al_car(al_cdr(Q)), Pmap, Smap);
                    false -> xae_tcall_walk_qq(al_car(al_cdr(Q)), al_wrap((Depth - 1)), Pmap, Smap)
                end;
                false -> case (Hn =:= "quasiquote") of
                    true -> xae_tcall_walk_qq(al_car(al_cdr(Q)), al_wrap((Depth + 1)), Pmap, Smap);
                    false -> xae_tcall_walk_qq(al_car(Q), Depth, Pmap, Smap),
                    xae_tcall_walk_qq(al_cdr(Q), Depth, Pmap, Smap)
                end
            end;
            false -> xae_tcall_walk_qq(al_car(Q), Depth, Pmap, Smap),
            xae_tcall_walk_qq(al_cdr(Q), Depth, Pmap, Smap)
        end
    end.

%% Walks one body form, auditing initializers, RHSes, scrutinees, and unquoted quasiquote holes in their true
%% lexical scope and dropping names rebound by let/let*/par-let/lambda/bind/mv-let/match/recv-match.
xae_tcall_walk_one(F, Pmap, Smap) ->
    case (al_len(Pmap) =:= 0) of
        true -> true;
        false -> case (not (is_list(F) andalso F =/= [])) of
            true -> true;
            false -> case (not al_truthy(xae_proper_list_p(F))) of
                true -> true;
                false -> case (not (is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
                    true -> xae_tcall_walk(F, Pmap, Smap);
                    false -> Hn = string:lowercase(al_str(al_car(F))),
                    Rest = al_cdr(F),
                    case (Hn =:= "quote") of
                        true -> true;
                        false -> case (Hn =:= "pack-dyn") of
                            true -> case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
                                true -> xae_tcall_walk_one(al_car(al_cdr(Rest)), Pmap, Smap);
                                false -> true
                            end;
                            false -> case (Hn =:= "quasiquote") of
                                true -> case (is_list(Rest) andalso Rest =/= []) of
                                    true -> xae_tcall_walk_qq(al_car(Rest), 0, Pmap, Smap);
                                    false -> true
                                end;
                                false -> case (Hn =:= "match") of
                                    true -> case (is_list(Rest) andalso Rest =/= []) of
                                        true ->
                                            xae_tcall_walk_one(al_car(Rest), Pmap, Smap),
                                            xae_tcall_walk_match_cls(al_cdr(Rest), nil, Pmap, Smap);
                                        false -> true
                                    end;
                                    false -> case (Hn =:= "recv-match") of
                                        true -> xae_tcall_walk_match_cls(Rest, true, Pmap, Smap);
                                        false -> case (Hn =:= "case") of
                                            true -> case (is_list(Rest) andalso Rest =/= []) of
                                                true ->
                                                    xae_tcall_walk_one(al_car(Rest), Pmap, Smap),
                                                    xae_tcall_walk_case(al_cdr(Rest), Pmap, Smap);
                                                false -> true
                                            end;
                                            false -> case (Hn =:= "cond") of
                                                true -> xae_tcall_walk_cond(Rest, Pmap, Smap);
                                                false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                                    true -> case (is_list(Rest) andalso Rest =/= []) of
                                                        true ->
                                                            Bmap = xae_tcall_walk_let_bnds(al_car(Rest), Pmap, Pmap, (Hn =:= "let*"), Smap),
                                                            xae_tcall_walk(al_cdr(Rest), Bmap, Smap);
                                                        false -> true
                                                    end;
                                                    false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                                        true -> case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
                                                            true ->
                                                                xae_tcall_walk_one(al_car(al_cdr(Rest)), Pmap, Smap),
                                                                xae_tcall_walk(al_cdr(al_cdr(Rest)), xae_tcall_drop_params(al_car(Rest), Pmap), Smap);
                                                            false -> true
                                                        end;
                                                        false -> case (Hn =:= "lambda") of
                                                            true -> case (is_list(Rest) andalso Rest =/= []) of
                                                                true -> xae_tcall_walk(al_cdr(Rest), xae_tcall_drop_params(al_car(Rest), Pmap), Smap);
                                                                false -> true
                                                            end;
                                                            false -> xae_tcall_chk_call(Hn, Rest, Pmap, Smap),
                                                            xae_tcall_walk(Rest, Pmap, Smap)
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

%% Audits a generic def body for trait calls on unconstrained type parameters (a no-op without type parameters).
xae_tcall_chk_body(Body, Params, Tpset, Cs, Smap) ->
    Pmap = xae_tcall_pmap(Params, Tpset, Cs, Smap, #{}),
    case (al_len(Pmap) =:= 0) of
        true -> true;
        false -> xae_tcall_walk(Body, Pmap, Smap)
    end.

%% Rejects a top-level definition that would replace a trait method's dispatcher with an ordinary function, with
%% the compiler's diagnostic for the same collision.
% -spec xae_chk_not_trait_method(atom(), any()) -> boolean().
xae_chk_not_trait_method(Nm, Smap) ->
    Low = string:lowercase(al_str(Nm)),
    Tr = xae_trait_of_method(Low, Smap),
    case (Tr =:= nil orelse Tr =:= []) of
        true -> true;
        false -> xae_raise(("Trait error: method " ++ Low ++ " of trait " ++ Tr ++ " collides with the definition of " ++ Low ++ " in this unit"))
    end.

%% Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape.
% -spec xae_xat_hex(integer()) -> string().
xae_xat_hex(V) ->
    al_sub("0123456789abcdef", V, al_wrap((V + 1))).

%% Z-encodes one already lowercased name component in O(N) time using chunk accumulation and `bytes-concat`.
% local
% -spec xae_xat_sanitize_chunks(string(), integer(), integer(), integer(), any()) -> string().
xae_xat_sanitize_chunks(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Seg =:= 0)) of
                true -> S;
                false ->
                    bytes_concat(
                        lists:reverse(case (Seg < N) of
                            true -> al_cons(al_sub(S, Seg, N), Acc);
                            false -> Acc
                        end)
                    )
            end;
        false ->
            C = al_at(S, I),
            case ((not (C =:= 122)) andalso
                (((C >= 97) andalso (C =< 122)) orelse ((C >= 48) andalso (C =< 57)))) of
                true -> xae_xat_sanitize_chunks(S, al_wrap((I + 1)), N, Seg, Acc);
                false ->
                    Acc1 = case (I > Seg) of
                        true -> al_cons(al_sub(S, Seg, I), Acc);
                        false -> Acc
                    end,
                    Esc = case (C =:= 122) of
                        true -> "zz";
                        false -> ("z" ++ xae_xat_hex((C bsr 4)) ++ xae_xat_hex((C band 15)))
                    end,
                    xae_xat_sanitize_chunks(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(Esc, Acc1))
            end
    end.

%% Z-encodes one already lowercased name component, the compiler's shared mangling contract (`xa-tr-zenc`).
% -spec xae_xat_sanitize_loop(string(), integer(), integer(), string()) -> string().
xae_xat_sanitize_loop(S, I, N, Acc) ->
    Body = xae_xat_sanitize_chunks(S, I, N, I, nil),
    case (al_len(Acc) =:= 0) of
        true -> Body;
        false -> (Acc ++ Body)
    end.

%% Lowercases and z-encodes a trait, type or method component of a generated name.
% -spec xae_xat_sanitize(string()) -> string().
xae_xat_sanitize(S) ->
    Low = string:lowercase(S),
    xae_xat_sanitize_chunks(Low, 0, al_len(Low), 0, nil).

%% Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte.
% -spec xae_xat_hex_val(integer()) -> integer().
xae_xat_hex_val(C) ->
    case ((C >= 48) andalso (C =< 57)) of
        true -> al_wrap((C - 48));
        false -> case ((C >= 97) andalso (C =< 102)) of
            true -> al_wrap((C - 87));
            false -> -1
        end
    end.

%% Decodes one z-encoded component left to right in O(N) time using chunk accumulation; nil on malformed input.
% local
% -spec xae_xat_unsanitize_chunks(string(), integer(), integer(), integer(), any()) -> any().
xae_xat_unsanitize_chunks(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true -> case ((Acc =:= nil orelse Acc =:= []) andalso (Seg =:= 0)) of
            true -> S;
            false ->
                bytes_concat(
                    lists:reverse(case (Seg < N) of
                        true -> al_cons(al_sub(S, Seg, N), Acc);
                        false -> Acc
                    end)
                )
        end;
        false -> case (not (al_at(S, I) =:= 122)) of
            true -> xae_xat_unsanitize_chunks(S, al_wrap((I + 1)), N, Seg, Acc);
            false -> case ((al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 122)) of
                true -> Acc1 = case (I > Seg) of
                    true -> al_cons(al_sub(S, Seg, I), Acc);
                    false -> Acc
                end,
                xae_xat_unsanitize_chunks(S, al_wrap((I + 2)), N, al_wrap((I + 2)), al_cons("z", Acc1));
                false -> case (al_wrap((I + 2)) >= N) of
                    true -> nil;
                    false -> Hi = xae_xat_hex_val(al_at(S, al_wrap((I + 1)))),
                    Lo = xae_xat_hex_val(al_at(S, al_wrap((I + 2)))),
                    case ((Hi < 0) orelse (Lo < 0)) of
                        true -> nil;
                        false ->
                            Acc1_1 = case (I > Seg) of
                                true -> al_cons(al_sub(S, Seg, I), Acc);
                                false -> Acc
                            end,
                            xae_xat_unsanitize_chunks(
                                S,
                                al_wrap((I + 3)),
                                N,
                                al_wrap((I + 3)),
                                al_cons(bytes_byte(al_wrap((al_wrap((Hi * 16)) + Lo))), Acc1_1)
                            )
                    end
                end
            end
        end
    end.

%% Decodes one z-encoded component left to right, the inverse of `xae-xat-sanitize-loop` (the compiler's
%% `xa-tr-zdec-loop`); nil when the component is not a well-formed encoding.
% -spec xae_xat_unsanitize_loop(string(), integer(), integer(), string()) -> any().
xae_xat_unsanitize_loop(S, I, N, Acc) ->
    Body = xae_xat_unsanitize_chunks(S, I, N, I, nil),
    case (Body =:= nil orelse Body =:= []) of
        true -> nil;
        false -> case (al_len(Acc) =:= 0) of
            true -> Body;
            false -> (Acc ++ Body)
        end
    end.

%% Trait an impl helper `__xat_impl_<trait>_<type>_<method>` implements a method of (`mz2ford` -> `m/ord`), or nil for
%% any other name; module privacy checks a helper reference as this trait (the compiler's `xa-tr-helper-trait`).
% -spec xae_xat_helper_trait(string()) -> any().
xae_xat_helper_trait(Nm) ->
    case ((al_len(Nm) > 11) andalso
        (al_at(Nm, 0) =:= 95) andalso
        (al_at(Nm, 4) =:= 116) andalso
        (al_sub(Nm, 0, 11) =:= "__xat_impl_")) of
        true ->
            E = string_find(Nm, "_", 11),
            case (E < 12) of
                true -> nil;
                false -> xae_xat_unsanitize_loop(al_sub(Nm, 11, E), 0, al_wrap((E - 11)), "")
            end;
        false -> nil
    end.

%% Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` an impl method is also bound to. The method
%% component is the trait's base name: a trait declared inside `(module m ...)` names its methods `m/cmp` and an
%% impl written in another module defines them under its own prefix, while both describe the one method `cmp`
%% of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other trait's.
% -spec xae_xat_impl_name(string(), string(), string()) -> string().
xae_xat_impl_name(Tr, Ty, M) ->
    ("__xat_impl_" ++ xae_xat_sanitize(Tr) ++ "_" ++ xae_xat_sanitize(Ty) ++ "_" ++ xae_xat_sanitize(xae_base_name(M))).

%% Last start index of `pat` in `s`, or -1: the split point of a `<fn>__xat_<type>` specialization name.
% -spec xae_xat_rfind_loop(string(), string(), integer(), integer()) -> integer().
xae_xat_rfind_loop(S, Pat, I, Best) ->
    case (I < 0) of
        true -> Best;
        false -> xae_xat_rfind_loop(S, Pat, string_find(S, Pat, al_wrap((I + 1))), I)
    end.

%% Entry point of the reverse search, seeded with the first occurrence.
% -spec xae_xat_rfind(string(), string()) -> integer().
xae_xat_rfind(S, Pat) ->
    xae_xat_rfind_loop(S, Pat, string_find(S, Pat, 0), -1).

%% Splits a mangled type suffix on `_`, one component per constrained type parameter of the specialization.
% -spec xae_xat_split_us(string(), integer(), integer(), any()) -> any().
xae_xat_split_us(S, I, St, Acc) ->
    case (I >= al_len(S)) of
        true -> lists:reverse(al_cons(al_sub(S, St, I), Acc));
        false -> case (al_at(S, I) =:= 95) of
            true -> xae_xat_split_us(S, al_wrap((I + 1)), al_wrap((I + 1)), al_cons(al_sub(S, St, I), Acc));
            false -> xae_xat_split_us(S, al_wrap((I + 1)), St, Acc)
        end
    end.

%% Tests that a concrete type implements every trait one constrained type parameter requires.
% -spec xae_xat_impls_all_p(any(), string(), any()) -> boolean().
xae_xat_impls_all_p(Traits, Ty, Smap) ->
    case (not (is_list(Traits) andalso Traits =/= [])) of
        true -> true;
        false -> case al_null(xae_trait_resolve_name(al_car(Traits), Ty, Smap)) of
            true -> nil;
            false -> xae_xat_impls_all_p(al_cdr(Traits), Ty, Smap)
        end
    end.

%% Tests that the type components of a specialization name match the generic's constraints one for one.
% -spec xae_xat_spec_tys_ok_p(any(), any(), any()) -> boolean().
xae_xat_spec_tys_ok_p(Cns, Tys, Smap) ->
    case ((not (is_list(Cns) andalso Cns =/= [])) andalso (not (is_list(Tys) andalso Tys =/= []))) of
        true -> true;
        false -> case ((not (is_list(Cns) andalso Cns =/= [])) orelse (not (is_list(Tys) andalso Tys =/= []))) of
            true -> nil;
            false -> case (not al_truthy(xae_xat_impls_all_p(al_cdr(al_car(Cns)), al_car(Tys), Smap))) of
                true -> nil;
                false -> xae_xat_spec_tys_ok_p(al_cdr(Cns), al_cdr(Tys), Smap)
            end
        end
    end.

%% Concrete type one z-encoded component of a specialization name denotes: a primitive or a declared struct or data
%% type whose encoded name equals it (the encoding is injective, so at most one does), or nil.
% -spec xae_xat_comp_type(string(), any()) -> any().
xae_xat_comp_type(Comp, Smap) ->
    Prim = xae_xat_comp_prim(Comp, ["i64", "f64", "str", "sym", "bool", "int", "num"]),
    case (Prim =:= nil orelse Prim =:= []) of
        true -> xae_xat_comp_decl(Comp, maps:keys(Smap));
        false -> Prim
    end.

%% Primitive type whose encoded name equals a component, or nil.
% -spec xae_xat_comp_prim(string(), any()) -> any().
xae_xat_comp_prim(Comp, Cands) ->
    case (not (is_list(Cands) andalso Cands =/= [])) of
        true -> nil;
        false -> case (xae_xat_sanitize(al_car(Cands)) =:= Comp) of
            true -> al_car(Cands);
            false -> xae_xat_comp_prim(Comp, al_cdr(Cands))
        end
    end.

%% Declared struct or data type (an `__stype:` / `__dtype:` registry key) whose encoded name equals a component.
% -spec xae_xat_comp_decl(string(), any()) -> any().
xae_xat_comp_decl(Comp, Ks) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> nil;
        false ->
            K = al_str(al_car(Ks)),
            Ty = case ((al_len(K) > 8) andalso
                ((al_sub(K, 0, 8) =:= "__stype:") orelse (al_sub(K, 0, 8) =:= "__dtype:"))) of
                true -> al_sub(K, 8, al_len(K));
                false -> nil
            end,
            case ((not (Ty =:= nil orelse Ty =:= [])) andalso (xae_xat_sanitize(Ty) =:= Comp)) of
                true -> Ty;
                false -> xae_xat_comp_decl(Comp, al_cdr(Ks))
            end
    end.

%% Concrete types of every component of a specialization suffix, or nil when one denotes no type.
xae_xat_comp_types(Comps, Smap, Acc) ->
    case (not (is_list(Comps) andalso Comps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Ty = xae_xat_comp_type(al_car(Comps), Smap),
            case (Ty =:= nil orelse Ty =:= []) of
                true -> nil;
                false -> xae_xat_comp_types(al_cdr(Comps), Smap, al_cons(Ty, Acc))
            end
    end.

%% Resolves a `<fn>__xat_<type>...` specialization name to the constrained generic it instantiates, so source
%% written against the compiler's naming contract runs unchanged. The last `__xat_` splits the name (z-encoded
%% components never contain `_`, so a suffix never holds another marker), and only a name whose components all
%% denote types satisfying the generic's constraints resolves; anything else stays an unbound symbol.
% -spec xae_xat_spec_lookup(atom(), list()) -> any().
xae_xat_spec_lookup(S, Genv) ->
    Nm = string:lowercase(al_str(S)),
    I = xae_xat_rfind(Nm, "__xat_"),
    case (I =< 0) of
        true -> nil;
        false ->
            Fnm = al_sub(Nm, 0, I),
            Sfx = al_sub(Nm, al_wrap((I + 6)), al_len(Nm)),
            Smap = xae_genv_structs(Genv),
            Cns = maps:get(al_sym(("__xat_gcons:" ++ Fnm)), Smap, nil),
            Clo = al_map_get_or(xae_genv_bindings(Genv), al_sym(Fnm), 'xae-unbound-sentinel'),
            Tys = case (Cns =:= nil orelse Cns =:= []) of
                true -> nil;
                false -> xae_xat_comp_types(xae_xat_split_us(Sfx, 0, 0, nil), Smap, nil)
            end,
            case ((Cns =:= nil orelse Cns =:= []) orelse
                (Clo =:= 'xae-unbound-sentinel') orelse
                (not al_truthy(xae_xat_spec_tys_ok_p(Cns, Tys, Smap)))) of
                true -> nil;
                false -> Clo
            end
    end.

%% Collects the head name of every call form in one expression, leaving quoted data alone.
xae_xat_heads(F, Acc) ->
    case (not (is_list(F) andalso F =/= [])) of
        true -> Acc;
        false -> case (not al_truthy(xae_proper_list_p(F))) of
            true -> Acc;
            false -> case (not (is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
                true -> xae_xat_heads_l(F, Acc);
                false -> Hn = string:lowercase(al_str(al_car(F))),
                case ((Hn =:= "quote") orelse (Hn =:= "quasiquote")) of
                    true -> Acc;
                    false -> xae_xat_heads_l(al_cdr(F), al_cons(Hn, Acc))
                end
            end
        end
    end.

%% Walks a list of forms for call heads.
xae_xat_heads_l(Fs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Acc;
        false -> xae_xat_heads_l(al_cdr(Fs), xae_xat_heads(al_car(Fs), Acc))
    end.

%% All call heads of a def body, the raw edge list the specialization-depth audit filters later (a callee defined
%% after this def is still an edge, so the list is kept unfiltered).
xae_xat_heads_all(Body) ->
    xae_xat_heads_l(Body, nil).

%% Tests whether the compiler can see a static type for one argument expression. Only a call to a user def that
%% declares no return type is opaque; literals, variables, builtins and typed defs all carry a type.
% -spec xae_xat_ty_known_p(any(), any()) -> boolean().
xae_xat_ty_known_p(E, Smap) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> true;
        false -> case (not al_truthy(xae_proper_list_p(E))) of
            true -> true;
            false -> case (not (is_atom(al_car(E)) andalso (not al_null(al_car(E))))) of
                true -> true;
                false -> al_null(maps:get(al_sym(("__xat_noret:" ++ string:lowercase(al_str(al_car(E))))), Smap, nil))
            end
        end
    end.

%% Tests whether some argument sitting at a parameter declared with type parameter `tp` has a visible type.
% -spec xae_xat_tp_inferable_p(any(), any(), string(), any()) -> boolean().
xae_xat_tp_inferable_p(Ps, Args, Tp, Smap) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> nil;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            is_atom(al_car(al_cdr(al_car(Ps)))) andalso
            (not al_null(al_car(al_cdr(al_car(Ps))))) andalso
            (string:lowercase(al_str(al_car(al_cdr(al_car(Ps))))) =:= Tp) andalso
            al_truthy(xae_xat_ty_known_p(al_car(Args), Smap))) of
            true -> true;
            false -> xae_xat_tp_inferable_p(al_cdr(Ps), al_cdr(Args), Tp, Smap)
        end
    end.

%% Rejects a call that leaves a constrained type parameter undetermined: with no call-site type to unify against,
%% the monomorphizer has no instance to emit, so this is a compile-time error and never a run-time dispatch.
% -spec xae_xat_chk_cons(any(), any(), any(), string(), any()) -> any().
xae_xat_chk_cons(Cns, Ps, Args, Hn, Smap) ->
    case (not (is_list(Cns) andalso Cns =/= [])) of
        true -> true;
        false -> Tp = al_car(al_car(Cns)),
        Pos = xae_tcon_params_of(Ps, Tp, nil),
        case ((Pos =:= nil orelse Pos =:= []) orelse al_truthy(xae_xat_tp_inferable_p(Ps, Args, Tp, Smap))) of
            true -> xae_xat_chk_cons(al_cdr(Cns), Ps, Args, Hn, Smap);
            false -> xae_raise(("Type error: cannot infer type argument " ++ Tp ++ " of constrained generic " ++ Hn))
        end
    end.

%% Resolves a declared type expression to a concrete impl target type name (expanding aliases and ignoring active
%% type parameters), or "" when the type is generic, container-shaped, unknown, or not well formed. The prescan and
%% the audits read unvalidated annotations, so a malformed one (dotted, bad arity) is left to the def's own check.
% -spec xae_xat_decl_tyname(any(), any(), any()) -> string().
xae_xat_decl_tyname(Texpr, Tpset, Smap) ->
    case ((Texpr =:= nil orelse Texpr =:= []) orelse
        (not al_truthy(xae_type_expr_p(Texpr, Smap, Tpset)))) of
        true -> "";
        false ->
            Typ = xae_expand_type(Texpr, Smap, Tpset, #{}, #{}),
            case (is_atom(Typ) andalso (not (Typ =:= nil orelse Typ =:= []))) of
                true ->
                    Nm = string:lowercase(al_str(Typ)),
                    case maps:is_key(Nm, Tpset) of
                        true -> "";
                        false -> case (Nm =:= "fixnum") of
                            true -> "i64";
                            false -> case (Nm =:= "number") of
                                true -> "num";
                                false -> case (Nm =:= "float") of
                                    true -> "f64";
                                    false -> case (Nm =:= "string") of
                                        true -> "str";
                                        false -> case (Nm =:= "symbol") of
                                            true -> "sym";
                                            false -> case (Nm =:= "boolean") of
                                                true -> "bool";
                                                false -> case al_truthy(xae_impl_target_ok_p(Nm, Smap)) of
                                                    true -> Nm;
                                                    false -> case (al_null(xae_lookup_alias(Nm, Smap)) andalso
                                                        (maps:get(al_sym(("__typ_decl:" ++ Nm)), Smap, nil) =:= 0)) of
                                                        true -> Nm;
                                                        false -> ""
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> ""
            end
    end.

%% Returns the owning ADT type name of a registered variant symbol, or "" when `s` is not an ADT variant.
% -spec xae_xat_dvar_owner(atom(), any()) -> string().
xae_xat_dvar_owner(S, Smap) ->
    Hit = xae_dvar_lookup(S, Smap),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> "";
        false ->
            Tg = al_car(Hit),
            Base = case (is_number(Tg) andalso
                (not is_float(Tg)) andalso
                al_truthy(xae_fix61p(Tg)) andalso
                (Tg >= 1000)) of
                true -> (Tg - al_mod((Tg - 1000), 64));
                false -> -1
            end,
            Nm = case (Base >= 0) of
                true -> maps:get(al_sym(("__data_base:" ++ al_str(Base))), Smap, nil);
                false -> nil
            end,
            case is_list(Nm) of
                true -> Nm;
                false -> ""
            end
    end.

%% Concrete type of a quoted literal datum, matching xa-tr-quote-ty in src/xa_comp_traits.aln.
% -spec xae_xat_quote_ty(any()) -> string().
xae_xat_quote_ty(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> "";
        false ->
            Q = al_car(Args),
            case (Q =:= nil orelse Q =:= []) of
                true -> "";
                false -> case is_list(Q) of
                    true -> "str";
                    false -> case is_float(Q) of
                        true -> "f64";
                        false -> case is_number(Q) of
                            true -> case al_truthy(xae_fix61p(Q)) of
                                true -> "i64";
                                false -> ""
                            end;
                            false -> case is_atom(Q) of
                                true -> "sym";
                                false -> ""
                            end
                        end
                    end
                end
            end
    end.

%% Tests whether every inferred type in a non-empty list equals `want`.
% -spec xae_xat_all_ty_p(any(), string()) -> boolean().
xae_xat_all_ty_p(Tys, Want) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> true;
        false -> case (al_car(Tys) =:= Want) of
            true -> xae_xat_all_ty_p(al_cdr(Tys), Want);
            false -> nil
        end
    end.

%% Conservative static return type of an ordinary call: checks user-defined functions first (including
%% untyped/forward definitions that shadow builtins), then constructors, ADT variants, and core builtins.
% -spec xae_xat_call_ret_ty(string(), any(), any()) -> string().
xae_xat_call_ret_ty(Hn, Atys, Smap) ->
    Fk = al_sym(("__xat_fn:" ++ Hn)),
    case maps:is_key(Fk, Smap) of
        true -> Ret = maps:get(Fk, Smap, nil),
        case is_list(Ret) of
            true -> Ret;
            false -> ""
        end;
        false -> case ((al_len(Hn) > 5) andalso
            (al_sub(Hn, 0, 5) =:= "make-") andalso
            (not al_null(maps:get(al_sym(("__stype:" ++ al_sub(Hn, 5, al_len(Hn)))), Smap, nil)))) of
            true -> al_sub(Hn, 5, al_len(Hn));
            false -> Own = xae_xat_dvar_owner(al_sym(Hn), Smap),
            case (not (Own =:= "")) of
                true -> Own;
                false -> case ((Hn =:= "len") orelse
                    (Hn =:= "fx+") orelse
                    (Hn =:= "fx-") orelse
                    (Hn =:= "fx*") orelse
                    (Hn =:= "fx/") orelse
                    (Hn =:= "string-find") orelse
                    (Hn =:= "int") orelse
                    (Hn =:= "byte")) of
                    true -> "i64";
                    false -> case ((Hn =:= "cat") orelse
                        (Hn =:= "str") orelse
                        (Hn =:= "sub") orelse
                        (Hn =:= "string-downcase") orelse
                        (Hn =:= "string-upcase") orelse
                        (Hn =:= "format-sexp")) of
                        true -> "str";
                        false -> case (Hn =:= "sym") of
                            true -> "sym";
                            false -> case ((Hn =:= "f64+") orelse
                                (Hn =:= "f64-") orelse
                                (Hn =:= "f64*") orelse
                                (Hn =:= "f64/") orelse
                                (Hn =:= "float")) of
                                true -> "f64";
                                false -> case ((Hn =:= "null") orelse
                                    (Hn =:= "pairp") orelse
                                    (Hn =:= "vecp") orelse
                                    (Hn =:= "mapp") orelse
                                    (Hn =:= "numberp") orelse
                                    (Hn =:= "stringp") orelse
                                    (Hn =:= "symbolp") orelse
                                    (Hn =:= "f64p") orelse
                                    (Hn =:= "not") orelse
                                    (Hn =:= "equal") orelse
                                    (Hn =:= "eq") orelse
                                    (Hn =:= "<") orelse
                                    (Hn =:= ">") orelse
                                    (Hn =:= "<=") orelse
                                    (Hn =:= ">=") orelse
                                    (Hn =:= "=") orelse
                                    (Hn =:= "fx<") orelse
                                    (Hn =:= "fx>") orelse
                                    (Hn =:= "fx<=") orelse
                                    (Hn =:= "fx>=") orelse
                                    (Hn =:= "fx=") orelse
                                    (Hn =:= "f64<") orelse
                                    (Hn =:= "f64>") orelse
                                    (Hn =:= "f64=")) of
                                    true -> "bool";
                                    false -> case (((Hn =:= "+") orelse (Hn =:= "-") orelse (Hn =:= "*")) andalso
                                        (is_list(Atys) andalso Atys =/= [])) of
                                        true -> case al_truthy(xae_xat_all_ty_p(Atys, "i64")) of
                                            true -> "i64";
                                            false -> case al_truthy(xae_xat_all_ty_p(Atys, "f64")) of
                                                true -> "f64";
                                                false -> ""
                                            end
                                        end;
                                        false -> ""
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Adds the names a def/lambda/bind/mv-let parameter list introduces to the shadow/type map (skipping &rest).
xae_xat_shadow_params(Ps, Sh, Tpset, Smap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Sh;
        false ->
            P = al_car(Ps),
            xae_xat_shadow_params(
                al_cdr(Ps),
                case al_truthy(xae_rest_marker_p(P)) of
                    true -> Sh;
                    false -> case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                        true -> al_put(Sh, string:lowercase(al_str(P)), "");
                        false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                            true -> Ty = case al_pairp(al_cdr(P)) of
                                true -> xae_xat_decl_tyname(al_car(al_cdr(P)), Tpset, Smap);
                                false -> ""
                            end,
                            al_put(Sh, string:lowercase(al_str(al_car(P))), Ty);
                            false -> Sh
                        end
                    end
                end,
                Tpset,
                Smap
            )
    end.

%% Pushes every element (and dotted tail) of a sub-pattern list onto the pattern-binder extraction stack.
xae_xat_pat_push(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_xat_pat_push(al_cdr(Xs), al_cons(al_car(Xs), Stk));
            false -> al_cons(Xs, Stk)
        end
    end.

%% Extracts pattern-bound variable names into `sh` (mapped to unknown type "") so match/recv-match binders
%% shadow generics, trait methods, and outer typed bindings without treating constructors or literals as binders.
xae_xat_shadow_pat_loop(Stk, Sh, Smap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Sh;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((P =:= nil orelse P =:= []) orelse (P =:= true) orelse is_number(P) orelse is_list(P)) of
                true -> xae_xat_shadow_pat_loop(Rem, Sh, Smap);
                false -> case is_atom(P) of
                    true -> S = string:lowercase(al_str(P)),
                    case ((S =:= "_") orelse
                        (S =:= "nil") orelse
                        (S =:= "t") orelse
                        (not al_null(xae_dvar_lookup(P, Smap)))) of
                        true -> xae_xat_shadow_pat_loop(Rem, Sh, Smap);
                        false -> xae_xat_shadow_pat_loop(Rem, al_put(Sh, S, ""), Smap)
                    end;
                    false -> case (is_list(P) andalso P =/= []) of
                        true -> case (is_atom(al_car(P)) andalso
                            al_truthy(begin
                                Hn = string:lowercase(al_str(al_car(P))),
                                ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit"))
                            end)) of
                            true -> xae_xat_shadow_pat_loop(Rem, Sh, Smap);
                            false -> xae_xat_shadow_pat_loop(xae_xat_pat_push(al_cdr(P), Rem), Sh, Smap)
                        end;
                        false -> xae_xat_shadow_pat_loop(Rem, Sh, Smap)
                    end
                end
            end
    end.

%% Shadowing scope of one match/recv-match arm pattern: a bare top-level `else` catch-all binds nothing.
xae_xat_shadow_pat(Pat, Sh, Smap) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> Sh;
        false -> xae_xat_shadow_pat_loop([Pat], Sh, Smap)
    end.

%% Concrete type one trait parameter or return demands at a statically known dispatch type `dty`, or "".
% -spec xae_xat_trait_param_want(any(), string(), string(), any()) -> string().
xae_xat_trait_param_want(Pty, Tp, Dty, Smap) ->
    case (is_atom(Pty) andalso
        (not (Pty =:= nil orelse Pty =:= [])) andalso
        (string:lowercase(al_str(Pty)) =:= Tp)) of
        true -> Dty;
        false -> xae_xat_decl_tyname(Pty, #{}, Smap)
    end.

%% Rejects a trait-method call whose statically known arguments disagree with the trait signature at `dty`.
% -spec xae_xat_chk_trait_args(any(), any(), string(), string(), string(), integer(), any()) -> any().
xae_xat_chk_trait_args(Ps, Atys, Tp, Dty, Hn, I, Smap) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Atys) andalso Atys =/= []))) of
        true -> true;
        false ->
            P = al_car(Ps),
            Want = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> xae_xat_trait_param_want(al_car(al_cdr(P)), Tp, Dty, Smap);
                false -> ""
            end,
            Got = al_car(Atys),
            case ((not (Want =:= "")) andalso
                (not (Got =:= "")) andalso
                (not al_truthy(xae_tyname_sub_p(Got, Want)))) of
                true -> xae_raise(("Type error: argument " ++ al_str(I) ++ " of trait method " ++ Hn ++ " expects " ++ Want ++ " but got " ++ Got));
                false -> xae_xat_chk_trait_args(al_cdr(Ps), al_cdr(Atys), Tp, Dty, Hn, al_wrap((I + 1)), Smap)
            end
    end.

%% Resolves the unique type a constrained generic type parameter is bound to by statically typed args, each argument
%% standing for the impl key its type selects under the first constraint trait (as at run time), joined up the
%% i64 <: int <: num order; two keys that do not join (i64 and f64 impls both present) are the conflict error.
% -spec xae_xat_chk_gen_tp_ty(any(), any(), string(), any(), any(), string()) -> string().
xae_xat_chk_gen_tp_ty(Ps, Atys, Tp, Traits, Smap, Found) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Atys) andalso Atys =/= []))) of
        true -> Found;
        false ->
            P = al_car(Ps),
            Matches = ((is_list(P) andalso P =/= []) andalso
                al_pairp(al_cdr(P)) andalso
                is_atom(al_car(al_cdr(P))) andalso
                (not al_null(al_car(al_cdr(P)))) andalso
                (string:lowercase(al_str(al_car(al_cdr(P)))) =:= Tp)),
            Got = case (al_truthy(Matches) andalso (is_list(Traits) andalso Traits =/= [])) of
                true -> xae_xat_arg_key(al_car(Traits), al_car(Atys), Smap);
                false -> case al_truthy(Matches) of
                    true -> al_car(Atys);
                    false -> ""
                end
            end,
            case (Got =:= "") of
                true -> xae_xat_chk_gen_tp_ty(al_cdr(Ps), al_cdr(Atys), Tp, Traits, Smap, Found);
                false -> case (Found =:= "") of
                    true -> xae_xat_chk_gen_tp_ty(al_cdr(Ps), al_cdr(Atys), Tp, Traits, Smap, Got);
                    false -> case (not (xae_tyname_join(Found, Got) =:= "")) of
                        true -> xae_xat_chk_gen_tp_ty(al_cdr(Ps), al_cdr(Atys), Tp, Traits, Smap, xae_tyname_join(Found, Got));
                        false -> xae_raise(("Type error: type parameter " ++ Tp ++ " is bound to both " ++ Found ++ " and " ++ Got ++ " in the same call"))
                    end
                end
            end
    end.

%% Checks statically known type-parameter bindings of a constrained generic call for conflicts and missing impls.
% -spec xae_xat_chk_gen_impls(any(), any(), any(), any(), boolean()) -> any().
xae_xat_chk_gen_impls(Cns, Ps, Atys, Smap, ChkImpls) ->
    case (not (is_list(Cns) andalso Cns =/= [])) of
        true -> true;
        false ->
            Tp = al_car(al_car(Cns)),
            Ty = xae_xat_chk_gen_tp_ty(Ps, Atys, Tp, al_cdr(al_car(Cns)), Smap, ""),
            case (al_truthy(ChkImpls) andalso (not (Ty =:= ""))) of
                true -> xae_tcon_chk_traits(al_cdr(al_car(Cns)), Tp, Ty, Smap);
                false -> true
            end,
            xae_xat_chk_gen_impls(al_cdr(Cns), Ps, Atys, Smap, ChkImpls)
    end.

%% Static impl key of one statically typed argument: the impl its type selects, else the type itself ("" unknown).
% -spec xae_xat_arg_key(string(), string(), any()) -> string().
xae_xat_arg_key(Tr, Ty, Smap) ->
    case (Ty =:= "") of
        true -> "";
        false ->
            K = xae_trait_resolve_name(Tr, Ty, Smap),
            case (K =:= nil orelse K =:= []) of
                true -> Ty;
                false -> K
            end
    end.

%% Joins the static impl keys of the arguments declared with the trait's type variable (unknown ones skipped), or ""
%% on conflict; the static mirror of xae-trait-join-keys.
% -spec xae_xat_join_keys(any(), any(), string(), string(), any(), string()) -> string().
xae_xat_join_keys(Ps, Atys, Tp, Tr, Smap, Acc) ->
    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Atys) andalso Atys =/= []))) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            K = case ((is_list(P) andalso P =/= []) andalso
                al_pairp(al_cdr(P)) andalso
                is_atom(al_car(al_cdr(P))) andalso
                (not al_null(al_car(al_cdr(P)))) andalso
                (string:lowercase(al_str(al_car(al_cdr(P)))) =:= Tp)) of
                true -> xae_xat_arg_key(Tr, al_car(Atys), Smap);
                false -> ""
            end,
            case (K =:= "") of
                true -> xae_xat_join_keys(al_cdr(Ps), al_cdr(Atys), Tp, Tr, Smap, Acc);
                false -> case (Acc =:= "") of
                    true -> xae_xat_join_keys(al_cdr(Ps), al_cdr(Atys), Tp, Tr, Smap, K);
                    false -> case (xae_tyname_join(Acc, K) =:= "") of
                        true -> "";
                        false -> xae_xat_join_keys(al_cdr(Ps), al_cdr(Atys), Tp, Tr, Smap, xae_tyname_join(Acc, K))
                    end
                end
            end
    end.

%% Static dispatch type of a trait call, mirroring xae-trait-disp-key: the joined key of the type-variable arguments
%% when it joins, else the self argument's static type ("" when unknown).
% -spec xae_xat_disp_ty(any(), any(), string(), string(), integer(), integer(), any()) -> string().
xae_xat_disp_ty(Ps, Atys, Tp, Tr, Self, Got, Smap) ->
    J = xae_xat_join_keys(Ps, Atys, Tp, Tr, Smap, ""),
    case (not (J =:= "")) of
        true -> J;
        false -> case ((Self >= 0) andalso (Self < Got)) of
            true -> al_nth(Self, Atys);
            false -> ""
        end
    end.

%% Audits one call head: checks unshadowed trait methods (arity, missing impl when `chk-impls`, arg types) and
%% constrained generics (arity, inferability, conflicting/missing impls), returning the inferred concrete type.
% -spec xae_xat_audit_call(string(), any(), any(), any(), any(), boolean()) -> string().
xae_xat_audit_call(Hn, Args, Atys, Sh, Smap, ChkImpls) ->
    case maps:is_key(Hn, Sh) of
        true -> "";
        false ->
            Tr = xae_trait_of_method(Hn, Smap),
            case (not (Tr =:= nil orelse Tr =:= [])) of
                true ->
                    Trec = xae_lookup_trait(Tr, Smap),
                    Mrec = case (Trec =:= nil orelse Trec =:= []) of
                        true -> nil;
                        false -> xae_trait_method_rec(al_at(Trec, 2), Hn)
                    end,
                    case (Mrec =:= nil orelse Mrec =:= []) of
                        true -> "";
                        false ->
                            Ps = al_at(Mrec, 1),
                            Ret = al_at(Mrec, 2),
                            Self = al_at(Mrec, 4),
                            Ar = al_at(Mrec, 5),
                            Tp = al_at(Trec, 1),
                            Got = xae_proper_list_len_loop(Args, 0),
                            case (not (Got =:= Ar)) of
                                true -> xae_raise(("Type error: trait method " ++ Hn ++ " expects " ++ al_str(Ar) ++ " arguments"));
                                false -> case al_truthy(xae_t15_mp_trait_p(Trec)) of
                                    true -> "";
                                    false -> Dty = xae_xat_disp_ty(Ps, Atys, Tp, Tr, Self, Got, Smap),
                                    case (al_truthy(ChkImpls) andalso
                                        (not (Dty =:= "")) andalso
                                        al_null(xae_trait_resolve_name(Tr, Dty, Smap))) of
                                        true -> xae_raise(("Type error: type " ++ Dty ++ " does not implement trait " ++ Tr ++ " (calling trait method " ++ Hn ++ ")"));
                                        false -> true
                                    end,
                                    xae_xat_chk_trait_args(Ps, Atys, Tp, Dty, Hn, 1, Smap),
                                    xae_xat_trait_param_want(Ret, Tp, Dty, Smap)
                                end
                            end
                    end;
                false ->
                    Cns = maps:get(al_sym(("__xat_gcons:" ++ Hn)), Smap, nil),
                    case (Cns =:= nil orelse Cns =:= []) of
                        true -> xae_xat_call_ret_ty(Hn, Atys, Smap);
                        false ->
                            Ps_1 = maps:get(al_sym(("__xat_gparams:" ++ Hn)), Smap, nil),
                            Declared = xae_proper_list_len_loop(Ps_1, 0),
                            Got_1 = xae_proper_list_len_loop(Args, 0),
                            case (not (Declared =:= Got_1)) of
                                true -> xae_raise(("Type error: constrained generic " ++ Hn ++ " expects " ++ al_str(Declared) ++ " arguments"));
                                false ->
                                    xae_xat_chk_cons(Cns, Ps_1, Args, Hn, Smap),
                                    xae_xat_chk_gen_impls(Cns, Ps_1, Atys, Smap, ChkImpls),
                                    Ret_1 = maps:get(al_sym(("__xat_fn:" ++ Hn)), Smap, nil),
                                    case is_list(Ret_1) of
                                        true -> Ret_1;
                                        false -> ""
                                    end
                            end
                    end
            end
    end.

%% Audits a list of call arguments in order, returning their inferred static type names.
% -spec xae_xat_audit_args(any(), any(), any(), boolean(), any()) -> any().
xae_xat_audit_args(Fs, Sh, Smap, ChkImpls, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Ty = xae_xat_audit_form(al_car(Fs), Sh, Smap, ChkImpls),
            xae_xat_audit_args(al_cdr(Fs), Sh, Smap, ChkImpls, al_cons(Ty, Acc))
    end.

%% Audits the steps of a `->>` pipeline, including bare-symbol steps, threading the prior expression and type as
%% each step's trailing argument.
% -spec xae_xat_audit_thread(any(), any(), string(), any(), any(), boolean()) -> string().
xae_xat_audit_thread(Steps, CurExpr, CurTy, Sh, Smap, ChkImpls) ->
    case (not (is_list(Steps) andalso Steps =/= [])) of
        true -> CurTy;
        false ->
            S = al_car(Steps),
            case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
                true -> Hn = string:lowercase(al_str(S)),
                Nt = xae_xat_audit_call(Hn, [CurExpr], [CurTy], Sh, Smap, ChkImpls),
                xae_xat_audit_thread(al_cdr(Steps), [S, CurExpr], Nt, Sh, Smap, ChkImpls);
                false -> case ((is_list(S) andalso S =/= []) andalso
                    al_truthy(xae_proper_list_p(S)) andalso
                    is_atom(al_car(S)) andalso
                    (not al_null(al_car(S)))) of
                    true -> Hn_1 = string:lowercase(al_str(al_car(S))),
                    case ((Hn_1 =:= "quote") orelse (Hn_1 =:= "quasiquote")) of
                        true -> xae_xat_audit_thread(al_cdr(Steps), S, "", Sh, Smap, ChkImpls);
                        false ->
                            Atys0 = xae_xat_audit_args(al_cdr(S), Sh, Smap, ChkImpls, nil),
                            Args = (al_cdr(S) ++ [CurExpr]),
                            Atys = (Atys0 ++ [CurTy]),
                            Nt_1 = xae_xat_audit_call(Hn_1, Args, Atys, Sh, Smap, ChkImpls),
                            xae_xat_audit_thread(al_cdr(Steps), al_cons(al_car(S), Args), Nt_1, Sh, Smap, ChkImpls)
                    end;
                    false -> xae_xat_audit_form(S, Sh, Smap, ChkImpls),
                    xae_xat_audit_thread(al_cdr(Steps), S, "", Sh, Smap, ChkImpls)
                end
            end
    end.

%% Audits `case` clause bodies while leaving each clause's literal datum key list alone.
% -spec xae_xat_audit_case_cls(any(), any(), any(), boolean()) -> any().
xae_xat_audit_case_cls(Cls, Sh, Smap, ChkImpls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            case al_pairp(al_car(Cls)) of
                true -> xae_xat_audit_seq(al_cdr(al_car(Cls)), Sh, Smap, ChkImpls);
                false -> ""
            end,
            xae_xat_audit_case_cls(al_cdr(Cls), Sh, Smap, ChkImpls)
    end.

%% Audits `cond` clauses as expression lists rather than calls, returning the common type if all arms agree.
% -spec xae_xat_audit_cond_cls(any(), any(), any(), boolean(), string(), boolean()) -> string().
xae_xat_audit_cond_cls(Cls, Sh, Smap, ChkImpls, Cur, First) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true ->
            case al_truthy(First) of
                true -> "";
                false -> Cur
            end;
        false ->
            Cl = al_car(Cls),
            Ty = case (is_list(Cl) andalso Cl =/= []) of
                true -> xae_xat_audit_seq(Cl, Sh, Smap, ChkImpls);
                false -> ""
            end,
            Next = case al_truthy(First) of
                true -> Ty;
                false -> case ((not (Cur =:= "")) andalso (Cur =:= Ty)) of
                    true -> Cur;
                    false -> ""
                end
            end,
            xae_xat_audit_cond_cls(al_cdr(Cls), Sh, Smap, ChkImpls, Next, nil)
    end.

%% Audits `match` / `recv-match` arms (including `:when` guards and `recv-match` `(:after ms)` timeouts) with
%% per-arm pattern-bound variables shadowing outer generics, trait methods, and typed locals.
% -spec xae_xat_audit_match_cls(any(), boolean(), any(), any(), boolean()) -> any().
xae_xat_audit_match_cls(Cls, IsRecv, Sh, Smap, ChkImpls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    Pat = al_car(Cl),
                    Crem = al_cdr(Cl),
                    case (al_truthy(IsRecv) andalso
                        (is_list(Pat) andalso Pat =/= []) andalso
                        is_atom(al_car(Pat)) andalso
                        (string:lowercase(al_str(al_car(Pat))) =:= ":after") andalso
                        al_pairp(al_cdr(Pat))) of
                        true ->
                            xae_xat_audit_form(al_car(al_cdr(Pat)), Sh, Smap, ChkImpls),
                            xae_xat_audit_seq(Crem, Sh, Smap, ChkImpls);
                        false ->
                            Sh2 = xae_xat_shadow_pat(Pat, Sh, Smap),
                            case ((is_list(Crem) andalso Crem =/= []) andalso
                                is_atom(al_car(Crem)) andalso
                                (string:lowercase(al_str(al_car(Crem))) =:= ":when") andalso
                                al_pairp(al_cdr(Crem))) of
                                true ->
                                    xae_xat_audit_form(al_car(al_cdr(Crem)), Sh2, Smap, ChkImpls),
                                    xae_xat_audit_seq(al_cdr(al_cdr(Crem)), Sh2, Smap, ChkImpls);
                                false -> xae_xat_audit_seq(Crem, Sh2, Smap, ChkImpls)
                            end
                    end;
                false -> ""
            end,
            xae_xat_audit_match_cls(al_cdr(Cls), IsRecv, Sh, Smap, ChkImpls)
    end.

%% Audits `let` / `par-let` / `let*` bindings: `let` and `par-let` audit every RHS under `outer-sh` before adding
%% any new name, while `let*` adds each name sequentially after auditing its own RHS.
% -spec xae_xat_audit_let_bnds(any(), any(), any(), boolean(), any(), boolean()) -> any().
xae_xat_audit_let_bnds(Bnds, OuterSh, CurSh, IsStar, Smap, ChkImpls) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> CurSh;
        false ->
            B = al_car(Bnds),
            case (not (is_list(B) andalso B =/= [])) of
                true -> xae_xat_audit_let_bnds(al_cdr(Bnds), OuterSh, CurSh, IsStar, Smap, ChkImpls);
                false ->
                    Lhs = al_car(B),
                    Nm = case (is_atom(Lhs) andalso (not (Lhs =:= nil orelse Lhs =:= []))) of
                        true -> string:lowercase(al_str(Lhs));
                        false -> case ((is_list(Lhs) andalso Lhs =/= []) andalso
                            is_atom(al_car(Lhs)) andalso
                            (not al_null(al_car(Lhs)))) of
                            true -> string:lowercase(al_str(al_car(Lhs)));
                            false -> ""
                        end
                    end,
                    Dty = case ((is_list(Lhs) andalso Lhs =/= []) andalso al_pairp(al_cdr(Lhs))) of
                        true -> xae_xat_decl_tyname(al_car(al_cdr(Lhs)), #{}, Smap);
                        false -> ""
                    end,
                    RhsSh = case al_truthy(IsStar) of
                        true -> CurSh;
                        false -> OuterSh
                    end,
                    RhsTy = case al_pairp(al_cdr(B)) of
                        true -> xae_xat_audit_seq(al_cdr(B), RhsSh, Smap, ChkImpls);
                        false -> ""
                    end,
                    Vty = case (not (Dty =:= "")) of
                        true -> Dty;
                        false -> RhsTy
                    end,
                    NextSh = case (Nm =:= "") of
                        true -> CurSh;
                        false -> al_put(CurSh, Nm, Vty)
                    end,
                    xae_xat_audit_let_bnds(al_cdr(Bnds), OuterSh, NextSh, IsStar, Smap, ChkImpls)
            end
    end.

%% Walks depth-0 unquote holes inside a quasiquote template for static trait/generic checks.
% -spec xae_xat_audit_qq(any(), integer(), any(), any(), boolean()) -> any().
xae_xat_audit_qq(Q, Depth, Sh, Smap, ChkImpls) ->
    case (not (is_list(Q) andalso Q =/= [])) of
        true -> true;
        false -> case (is_atom(al_car(Q)) andalso al_pairp(al_cdr(Q)) andalso al_null(al_cdr(al_cdr(Q)))) of
            true -> Hn = string:lowercase(al_str(al_car(Q))),
            case ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) of
                true -> case (Depth =:= 0) of
                    true ->
                        xae_xat_audit_form(al_car(al_cdr(Q)), Sh, Smap, ChkImpls),
                        true;
                    false -> xae_xat_audit_qq(al_car(al_cdr(Q)), al_wrap((Depth - 1)), Sh, Smap, ChkImpls)
                end;
                false -> case (Hn =:= "quasiquote") of
                    true -> xae_xat_audit_qq(al_car(al_cdr(Q)), al_wrap((Depth + 1)), Sh, Smap, ChkImpls);
                    false -> xae_xat_audit_qq(al_car(Q), Depth, Sh, Smap, ChkImpls),
                    xae_xat_audit_qq(al_cdr(Q), Depth, Sh, Smap, ChkImpls)
                end
            end;
            false -> xae_xat_audit_qq(al_car(Q), Depth, Sh, Smap, ChkImpls),
            xae_xat_audit_qq(al_cdr(Q), Depth, Sh, Smap, ChkImpls)
        end
    end.

%% Walks one body form for static trait/generic checks (bare trait/generic values, wrong arity, arg-type
%% mismatches, uninferable generics, and missing impls) while respecting every lexical binding scope.
% -spec xae_xat_audit_form(any(), any(), any(), boolean()) -> string().
xae_xat_audit_form(F, Sh, Smap, ChkImpls) ->
    case (F =:= nil orelse F =:= []) of
        true -> "";
        false -> case (F =:= true) of
            true -> "bool";
            false -> case is_list(F) of
                true -> "str";
                false -> case is_float(F) of
                    true -> "f64";
                    false -> case is_number(F) of
                        true -> case al_truthy(xae_fix61p(F)) of
                            true -> "i64";
                            false -> ""
                        end;
                        false -> case is_atom(F) of
                            true -> S = string:lowercase(al_str(F)),
                            case maps:is_key(S, Sh) of
                                true -> al_map_get_or(Sh, S, "");
                                false -> case (not al_null(xae_trait_of_method(S, Smap))) of
                                    true -> xae_raise(("Unbound variable: " ++ al_str(F)));
                                    false -> case (not al_null(maps:get(al_sym(("__xat_gcons:" ++ S)), Smap, nil))) of
                                        true -> xae_raise(("Unbound variable: " ++ al_str(F)));
                                        false -> ""
                                    end
                                end
                            end;
                            false -> case (not (is_list(F) andalso F =/= [])) of
                                true -> "";
                                false -> case (not al_truthy(xae_proper_list_p(F))) of
                                    true -> "";
                                    false -> case (not (is_atom(al_car(F)) andalso (not al_null(al_car(F))))) of
                                        true -> xae_xat_audit_seq(F, Sh, Smap, ChkImpls),
                                        "";
                                        false -> Hn = string:lowercase(al_str(al_car(F))),
                                        Rest = al_cdr(F),
                                        case (Hn =:= "quote") of
                                            true -> xae_xat_quote_ty(Rest);
                                            false -> case (Hn =:= "pack-dyn") of
                                                true -> case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
                                                    true -> xae_xat_audit_form(al_car(al_cdr(Rest)), Sh, Smap, ChkImpls);
                                                    false -> ""
                                                end,
                                                "";
                                                false -> case ((Hn =:= "__xa_vec_lit") orelse (Hn =:= "ffi-callback")) of
                                                    true -> "";
                                                    false -> case (Hn =:= "quasiquote") of
                                                        true -> case (is_list(Rest) andalso Rest =/= []) of
                                                            true -> xae_xat_audit_qq(al_car(Rest), 0, Sh, Smap, ChkImpls);
                                                            false -> true
                                                        end,
                                                        "";
                                                        false -> case (Hn =:= "match") of
                                                            true -> case (is_list(Rest) andalso Rest =/= []) of
                                                                true ->
                                                                    xae_xat_audit_form(al_car(Rest), Sh, Smap, ChkImpls),
                                                                    xae_xat_audit_match_cls(al_cdr(Rest), nil, Sh, Smap, ChkImpls);
                                                                false -> true
                                                            end,
                                                            "";
                                                            false -> case (Hn =:= "recv-match") of
                                                                true -> xae_xat_audit_match_cls(Rest, true, Sh, Smap, ChkImpls),
                                                                "";
                                                                false -> case (Hn =:= "case") of
                                                                    true -> case (is_list(Rest) andalso Rest =/= []) of
                                                                        true ->
                                                                            xae_xat_audit_form(al_car(Rest), Sh, Smap, ChkImpls),
                                                                            xae_xat_audit_case_cls(al_cdr(Rest), Sh, Smap, ChkImpls);
                                                                        false -> true
                                                                    end,
                                                                    "";
                                                                    false -> case (Hn =:= "cond") of
                                                                        true -> xae_xat_audit_cond_cls(Rest, Sh, Smap, ChkImpls, "", true);
                                                                        false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                                                            true -> case (is_list(Rest) andalso Rest =/= []) of
                                                                                true ->
                                                                                    Sh2 = xae_xat_audit_let_bnds(al_car(Rest), Sh, Sh, (Hn =:= "let*"), Smap, ChkImpls),
                                                                                    xae_xat_audit_seq(al_cdr(Rest), Sh2, Smap, ChkImpls);
                                                                                false -> ""
                                                                            end;
                                                                            false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                                                                true -> case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
                                                                                    true ->
                                                                                        xae_xat_audit_form(al_car(al_cdr(Rest)), Sh, Smap, ChkImpls),
                                                                                        xae_xat_audit_seq(
                                                                                            al_cdr(al_cdr(Rest)),
                                                                                            xae_xat_shadow_params(al_car(Rest), Sh, #{}, Smap),
                                                                                            Smap,
                                                                                            ChkImpls
                                                                                        );
                                                                                    false -> ""
                                                                                end;
                                                                                false -> case (Hn =:= "lambda") of
                                                                                    true -> case (is_list(Rest) andalso Rest =/= []) of
                                                                                        true ->
                                                                                            After = al_cdr(Rest),
                                                                                            Body = case ((is_list(After) andalso After =/= []) andalso
                                                                                                is_atom(al_car(After)) andalso
                                                                                                (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                                                                                                al_pairp(al_cdr(After))) of
                                                                                                true -> al_cdr(al_cdr(After));
                                                                                                false -> After
                                                                                            end,
                                                                                            xae_xat_audit_seq(Body, xae_xat_shadow_params(al_car(Rest), Sh, #{}, Smap), Smap, ChkImpls);
                                                                                        false -> ""
                                                                                    end,
                                                                                    "";
                                                                                    false -> case (Hn =:= "->>") of
                                                                                        true -> case (is_list(Rest) andalso Rest =/= []) of
                                                                                            true ->
                                                                                                T0 = xae_xat_audit_form(al_car(Rest), Sh, Smap, ChkImpls),
                                                                                                xae_xat_audit_thread(al_cdr(Rest), al_car(Rest), T0, Sh, Smap, ChkImpls);
                                                                                            false -> ""
                                                                                        end;
                                                                                        false -> case (Hn =:= "if") of
                                                                                            true -> Atys = xae_xat_audit_args(Rest, Sh, Smap, ChkImpls, nil),
                                                                                            case ((xae_proper_list_len_loop(Atys, 0) =:= 3) andalso
                                                                                                (not (al_car(al_cdr(Atys)) =:= "")) andalso
                                                                                                (al_car(al_cdr(Atys)) =:= al_nth(2, Atys))) of
                                                                                                true -> al_car(al_cdr(Atys));
                                                                                                false -> ""
                                                                                            end;
                                                                                            false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena") orelse (Hn =:= "catch-return")) of
                                                                                                true -> xae_xat_audit_seq(Rest, Sh, Smap, ChkImpls);
                                                                                                false -> case ((Hn =:= "and") orelse (Hn =:= "or")) of
                                                                                                    true -> xae_xat_audit_seq(Rest, Sh, Smap, ChkImpls),
                                                                                                    "";
                                                                                                    false -> Atys_1 = xae_xat_audit_args(Rest, Sh, Smap, ChkImpls, nil),
                                                                                                    xae_xat_audit_call(Hn, Rest, Atys_1, Sh, Smap, ChkImpls)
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

%% Walks a sequence of expression forms, returning the inferred static type of the last expression (or "").
% -spec xae_xat_audit_seq(any(), any(), any(), boolean()) -> string().
xae_xat_audit_seq(Fs, Sh, Smap, ChkImpls) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> "";
        false ->
            Ty = xae_xat_audit_form(al_car(Fs), Sh, Smap, ChkImpls),
            case al_pairp(al_cdr(Fs)) of
                true -> xae_xat_audit_seq(al_cdr(Fs), Sh, Smap, ChkImpls);
                false -> Ty
            end
    end.

%% Audits the body and contract clauses of one def or impl method under its parameter shadow/type map.
% -spec xae_xat_audit_def_parts(any(), any(), any(), any(), any(), string(), any(), boolean()) -> any().
xae_xat_audit_def_parts(Body, Reqs, Ens, Decs, Sh, Rty, Smap, ChkImpls) ->
    xae_xat_audit_seq(Reqs, Sh, Smap, ChkImpls),
    xae_xat_audit_seq(Decs, Sh, Smap, ChkImpls),
    xae_xat_audit_seq(Body, Sh, Smap, ChkImpls),
    case (is_list(Ens) andalso Ens =/= []) of
        true -> xae_xat_audit_seq(Ens, al_put(Sh, "result", Rty), Smap, ChkImpls);
        false -> ""
    end,
    true.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

