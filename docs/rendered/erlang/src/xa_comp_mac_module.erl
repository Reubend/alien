% [Alien pure view (erlang) | 208 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_mod_all_types_env/1, xa_mod_collect_typs_unqual/4, xa_mod_type_arity/2, xa_mod_rw_ret_sig/3, xa_mod_ret_result_p/4, xa_mod_result_tn/1, xa_mod_rw_struct_fields/4, xa_mod_rw_data_vars/6, xa_mod_rw_top_hdr/2, xa_mod_env_with_tpset/2, xa_mod_rw_hdr_tnames/3, xa_mod_rw_hdr_tcon/2, xa_mod_rw_hdr_tcons/3, xa_mod_rw_where_cons/4, xa_mod_rw_type_all/4, xa_mod_rw_def_hdr_cons/2, xa_mod_rw_def_form/2, xa_mod_put_tdecls/3, xa_mod_mac_param_lex/2, xa_mod_env_mt/1, xa_mfl_copyset/3, xa_mod_rw_def_copy/2, xa_mod_rw_defmacro_form/2, xa_mod_rw_trait_name/2, xa_mod_rw_method_name/3, xa_mod_tp_set/2, xa_mod_rw_trait_ctrs/4, xa_mod_rw_trait_msig/3, xa_mod_rw_trait_method/5, xa_mod_rw_trait_methods/6, xa_mod_rw_super_spec/2, xa_mod_rw_super_list/3, xa_mod_rw_super_entry/2, xa_mod_rw_trait_form/2, xa_mod_rw_impl_method/4, xa_mod_rw_impl_methods/5, xa_mod_rw_assoc_decl/4, xa_mod_rw_assoc_bind/2, xa_mod_rw_impl_form/2, xa_mod_rw_cimpl_form/2, xa_mod_rw_pimpl_form/2, xa_mod_pimpl_tp_set/2, xa_mod_rw_pimpl_tps/3, xa_mod_rw_top_list_u/6, xa_mod_priv_keys_loop/4, xa_mod_build_privmap_loop/3, xa_mod_ac_inc/2, xa_mod_ac_inc_list/2, xa_mod_ac_consume/2, xa_mod_struct_field_keys/3, xa_mod_struct_gen_keys/2, xa_mod_data_field_keys/3, xa_mod_data_var_keys/2, xa_mod_data_gen_keys/2, xa_mod_put_exp_keys/3, xa_mod_build_authcounts/3, xa_mod_imp_only_set/2, xa_mod_imp_unqual_opts/3, xa_mod_imp_add_types/6, xa_mod_imp_types_step/3, xa_mod_top_decl_defs/4, xa_mod_valid_str_list_p/1, xa_mod_valid_typ_list_p/1, xa_mod_valid_meta_p/1, xa_mod_avl_from_strs/3, xa_mod_avl_from_typs/2, xa_mod_ifm_mods/2, xa_mod_seed_exptyps/3, xa_mod_exported_typ_pairs/4, xa_mod_exported_nullaries/4, xa_mod_exported_macs/3, xa_mod_mrec_to_meta/2, xa_mod_extract_metas_loop/4, xa_mod_unit_iface/2, xa_mod_localize_priv_defs/3, xa_mod_filter_pub_defs/4, xa_mod_any_key_prefix_p/3, xa_mod_any_vmeta_pub_p/3, xa_mod_filter_pub_metas/6, xa_mod_ifm_types/2, xa_expand_modules_if_ext/2, xa_expand_modules_if_opt/3, xa_expand_modules_if/2, xa_expand_modules_with_mods_ext/5, xa_expand_modules_with_mods_opt/4, xa_expand_modules/1, xa_mod_push_param_preds/2, xa_mod_push_clause_bodies/2, xa_mod_push_any/2, xa_mod_push_pairs/2, xa_mod_chk_expr_slow/3, xa_mod_chk_expr_loop/1, xa_mod_chk_modbody/2, xa_mod_chk_top_push/2, xa_mod_chk_nested_modimp/1, xa_mod_priv_of_fn/1, xa_mod_chk_priv_quote/3, xa_mod_push_param_types/2, xa_mod_push_let_lhs_types/2, xa_mod_chk_priv_loop_ex/4, xa_mod_chk_export_priv/2, xa_mod_chk_defun_priv_in_ex/4, xa_mod_find_privmeta/5, xa_mod_chk_mtop_inner_def/1, xa_mod_decl_names/2, xa_mod_trait_members/2, xa_mod_impl_members/2, xa_mod_chk_names_own/2, xa_mod_chk_mtop_members/2, xa_mod_xam_mangled_p/1, xa_mod_own_of_def/3, xa_tr_impl_helper_p/1, xa_mod_enforce_loop/6, xa_mod_enforce_privs_opts/2, xa_mod_chk_gen_collisions/2, xa_mod_gen_own_all/3, xa_mod_gen_own_rev/3, xa_mod_gen_head/1, xa_mod_gen_units/2, xa_mod_gen_hdr_str/1, xa_mod_gen_scan/5, xa_mod_gen_note_all/7, xa_mod_gen_note/7, xa_mod_gen_scope/1, xa_mod_gen_decl_names/3, xa_mod_gen_sfields/3, xa_mod_gen_sure_type_p/3, xa_mod_gen_builtin_type_p/1, xa_mod_gen_decls/2, xa_mod_chk_decl_members/3, xa_mod_chk_variant_members/2, xa_mod_chk_no_slash_names/1, xa_mod_gen_sure_fields/1, xa_mod_gen_sym_in_p/2, xa_mod_gen_variant_names/2, xa_mod_gen_same_p/3, xa_mod_gen_canon/5, xa_mod_gen_pins/3, xa_mod_gen_pin_strs/2, xa_mod_gen_pin_walk/2, xa_mod_gen_pin_rec/3, xa_mod_gen_pin_vec/4, xa_mod_gen_pin_clauses/3, xa_mod_chk_privs_pre/1, xa_mod_enforce_privs/1, xa_def_hdr_name/1, xa_ta_has_alias_p/2, xa_ta_collect_sd_loop/2, xa_ta_sd_mark_nt/3, xa_ta_valid_tparams_p/2, xa_ta_valid_meta_p/1, xa_ta_seed_metas/3, xa_ta_collect_aliases/4, xa_ta_tpset_submap/2, xa_ta_bind_submap/3, xa_ta_exp_eval/7, xa_ta_exp_eval_at/7, xa_ta_exp_cont/5, xa_ta_type_lim/1, xa_ta_total_lim/1, xa_ta_chk_size/2, xa_ta_rw_type/5, xa_ta_unwrap_nt/3, xa_ta_unwrap_nt_list/4, xa_ta_check_target/3, xa_ta_validate_all/8, xa_ta_rw_expr_list/6, xa_ta_rw_expr_clauses/7, xa_ta_rw_some_spec/5, xa_ta_rw_some_inits/6, xa_ta_rw_some_ents/6, xa_ta_rw_pat/5, xa_ta_rw_pslots/6, xa_ta_rw_bnd_lhs/5, xa_ta_rw_bnds_plain_p/1, xa_ta_rw_need_expr/4, xa_ta_rw_need_let/4, xa_ta_rw_expr_eval/6, xa_ta_rw_expr_cont/6, xa_ta_rw_params/6, xa_ta_rw_ret/5, xa_ta_rw_struct_fields/6, xa_ta_rw_data_vars/8, xa_ta_put_decls/4, xa_ta_rw_top_loop/6, xa_expand_type_aliases_if/2, xa_expand_type_aliases_lim/3, xa_ta_expand_lim_d/3, xa_ta_chk_foreign_refined/2, xa_ta_mark_refined_metas/3, xa_ta_own_metas/2, xa_ta_own_metas_d/2, xa_ta_xif_expand_if/2, xa_ta_xif_expand_d/2, xa_expand_macros_body/2, xa_expand_macros_pre_b/2, xa_expand_macros_post_b/2, xa_expand_macros_lim/2, xa_expand_macros/1, xa_cmod_xcmqlbls/1, xa_cmod_xcmdbg/1, xa_cmod_qlbl_find/2, xa_cmod_quote_lbl_get/3, xa_cmod_add_quote_lbl/4, xa_cmod_prereg_quote/4, xa_cmod_prereg_quote_item/2, xa_cmod_prereg_quote_keys/3, xa_cmod_prereg_quote_dm/2]).

%% Merges local module type arities with unqualified imported exported types into one lookup map.
xa_mod_all_types_env(Env) ->
    Typmap = al_nth(2, Env),
    Unqual = al_nth(4, Env),
    Modmap = al_nth(6, Env),
    xa_mod_collect_typs_unqual(xa_avl_keys_stk([Unqual], nil), Unqual, Modmap, Typmap).

%% Populates an AVL map with generic arities of all unqualified imported exported types.
xa_mod_collect_typs_unqual(Ks, Unqual, Modmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Tmod = al_car(al_cdr(xa_avl_get(K, Unqual))),
            Ar = xa_mod_exported_type_arity(Tmod, K, Modmap),
            case (not (Ar =:= nil orelse Ar =:= [])) of
                true -> xa_mod_collect_typs_unqual(al_cdr(Ks), Unqual, Modmap, xa_avl_put(K, Ar, Acc));
                false -> xa_mod_collect_typs_unqual(al_cdr(Ks), Unqual, Modmap, Acc)
            end
    end.

%% Resolves the declared generic type-parameter arity of a bare or alias-qualified type symbol in the
%% current module env.
xa_mod_type_arity(T0, Env) ->
    case al_null(is_atom(T0)) of
        true -> nil;
        false ->
            Nm = string:lowercase(al_str(T0)),
            Sl = xa_mod_last_slash(Nm, 0, -1),
            case (Sl < 0) of
                true ->
                    Typmap = xa_mod_all_types_env(Env),
                    Thit = xa_avl_get(Nm, Typmap),
                    case (not (Thit =:= nil orelse Thit =:= [])) of
                        true -> al_cdr(Thit);
                        false ->
                            Tophit = xa_avl_get(Nm, xa_nth_safe(12, Env)),
                            case (Tophit =:= nil orelse Tophit =:= []) of
                                true -> nil;
                                false -> al_cdr(Tophit)
                            end
                    end;
                false ->
                    Pfx = al_sub(Nm, 0, Sl),
                    Mem = al_sub(Nm, (Sl + 1), al_len(Nm)),
                    Ahit = xa_avl_get(Pfx, al_nth(5, Env)),
                    case (Ahit =:= nil orelse Ahit =:= []) of
                        true -> nil;
                        false ->
                            Rec = al_cdr(Ahit),
                            Tm = al_nth(0, Rec),
                            case (al_null(xa_sb_has_p(Mem, al_nth(2, Rec))) orelse al_null(xa_sb_has_p(Mem, al_nth(1, Rec)))) of
                                true -> nil;
                                false -> xa_mod_exported_type_arity(Tm, Mem, al_nth(6, Env))
                            end
                    end
            end
    end.

%% Qualifies a `->` return annotation, distinguishing generic type args from `(Type (pred result ...))` refinements.
%% A compound head (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped
%% `pred` (`xa-ref-ret-pred-form-p`) is a refinement whose head keeps the parameters and `result` in scope too
%% (`xa-mod-rw-type-lex`): qualified with an empty scope, a parameter `lim` read by
%% `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`. A one-field `(record (:a Foo))` is no
%% `(T pred)` either: its field rewritten as a predicate expression, a parameter `Foo` hid the module type `m/Foo`. A type
%% application keeps that scope as well, so a container's element spec still reads a parameter `lim` in `-> (vec (i64 p
%% (funcall lim p)))`, and a container whose element types reach a spec (`xa-mod-ctr-spec-p`) is that type even when the
%% spec reads `result`: as a predicate, `(i64 p (> p (len result)))` had its binder `p` qualified like a module helper.
xa_mod_rw_ret_sig(Rawret, Lex, Env) ->
    Typmap = xa_mod_all_types_env(Env),
    Fntps = xa_nth_safe(11, Env),
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xa_proper_list_p(Rawret)) andalso
        al_pairp(al_cdr(Rawret)) andalso
        al_null(al_cdr(al_cdr(Rawret)))) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_nth(1, Rawret),
            Rlex = xa_avl_put("result", true, Lex),
            ResIsTp = ((not (Fntps =:= nil orelse Fntps =:= [])) andalso (not al_null(xa_sb_has_p("result", Fntps)))),
            MentRes = case (ResIsTp =:= nil orelse ResIsTp =:= []) of
                true ->
                    xa_ret_mentions_result_p(P0);
                false -> nil
            end,
            case ((is_list(T0) andalso T0 =/= []) andalso
                al_truthy(xa_ref_ret_pred_form_p(P0, xa_mod_result_tn(Env), Fntps))) of
                true -> [xa_mod_rw_type_lex(T0, Fntps, Env, Rlex), xa_mod_rw_expr(P0, Rlex, Env)];
                false -> case al_truthy(xa_mod_ret_result_p(T0, P0, Env, Fntps)) of
                    true -> [xa_mod_rw_type(T0, Fntps, Env), xa_mod_rw_expr(P0, Rlex, Env)];
                    false -> case al_null((is_list(P0) andalso P0 =/= [])) of
                        true -> xa_mod_rw_type(Rawret, Fntps, Env);
                        false -> case is_atom(T0) of
                            true -> Ts = string:lowercase(al_str(T0)),
                            case (al_truthy(xa_xif_lenvec_ret_p(Rawret)) orelse
                                al_truthy(xa_str_in(Ts, "values", "fn", "struct", "?", "tuple", "record", "!record"))) of
                                true ->
                                    xa_mod_rw_type_lex(
                                        Rawret,
                                        Fntps,
                                        Env,
                                        case al_truthy(xa_str_in(Ts, "values", "?", "record", "!record")) of
                                            true -> Rlex;
                                            false -> nil
                                        end
                                    );
                                false ->
                                    Ar = xa_mod_type_arity(T0, Env),
                                    case (((not (Ar =:= nil orelse Ar =:= [])) andalso
                                            (Ar =:= 1) andalso
                                            (MentRes =:= nil orelse MentRes =:= [])) orelse
                                        (al_truthy(xa_str_in(Ts, "list", "vec", "pvec", "!vec", "future", "pid")) andalso
                                            (MentRes =:= nil orelse MentRes =:= []) andalso
                                            al_null(xa_ret_pred_head_ctx_p(P0, [env, Env]))) orelse
                                        al_truthy(xa_mod_ctr_spec_p(Rawret, Fntps, Env))) of
                                        true -> xa_mod_rw_type_lex(Rawret, Fntps, Env, Rlex);
                                        false -> [xa_mod_rw_type(T0, Fntps, Env), xa_mod_rw_expr(P0, Rlex, Env)]
                                    end
                            end;
                            false -> [xa_mod_rw_type(T0, Fntps, Env), xa_mod_rw_expr(P0, Rlex, Env)]
                        end
                    end
                end
            end;
        false -> xa_mod_rw_type_lex(Rawret, Fntps, Env, xa_avl_put("result", true, Lex))
    end.

%% True when the `result` of a two-element `(T result)` return is its predicate rather than a type argument, as
%% alien-eval's `xae-mod-rw-ret-sig` reads it: `T` is a template hole or a symbol heading no wrapper or compound type,
%% and neither a type parameter nor a 0-arity type the module sees is named `result`, the one type a bare `result` can
%% stand for. Qualified as a type, `-> (Port result)` beside an imported `(Result a e)` became `(Port r/result)`.
xa_mod_ret_result_p(T0, P0, Env, Tpset) ->
    case is_atom(P0) of
        true ->
            case (xa_ref_low2(P0) =:= "result") of
                true ->
                    case (al_truthy(xa_mtp_hole_p(T0)) orelse
                        (is_atom(T0) andalso
                            (not (T0 =:= nil orelse T0 =:= [])) andalso
                            al_null(xa_str_in(xa_ref_low(T0), "values", "fn", "function", "struct", "?", "tuple", "record", "!record")))) of
                        true ->
                            (al_null(xa_sb_has_p("result", Tpset)) andalso (not (xa_mod_type_arity(P0, Env) =:= 0)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% The type arities `xa-ref-ret-pred-form-p` reads for a module or template return: `result` at arity 0 when a 0-arity
%% type of that name is in scope (`xa-mod-type-arity`), else none. Read with none, a compound-head `((? Port) result)` or
%% `((record ...) result)` beside a 0-arity `Result` compiled as a refinement inside a module, while the same return at
%% top level is the invalid type it spells.
xa_mod_result_tn(Env) ->
    case (xa_mod_type_arity(result, Env) =:= 0) of
        true -> xa_avl_put("result", 0, nil);
        false -> nil
    end.

%% Qualifies field type annotations on a `struct`/`defstruct` or ADT variant while preserving generic type parameters.
%% Extra spec elements and an improper tail are kept verbatim, so the field validator still rejects them after expansion.
xa_mod_rw_struct_fields(Fields, Tpset, Env, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Fields) andalso Fields =/= [])) of
            true -> xa_rev_prepend(Acc, Fields);
            false -> Sp = al_car(Fields),
            case ((is_list(Sp) andalso Sp =/= []) andalso al_pairp(al_cdr(Sp))) of
                true ->
                    xa_mod_rw_struct_fields(
                        al_cdr(Fields),
                        Tpset,
                        Env,
                        al_cons([al_car(Sp) | al_cons(xa_mod_rw_type_lex(al_nth(1, Sp), Tpset, Env, xa_mod_field_lex(Sp)), xa_mod_rw_field_tail(Sp, Env))], Acc)
                    );
                false -> xa_mod_rw_struct_fields(al_cdr(Fields), Tpset, Env, al_cons(Sp, Acc))
            end
        end
    end.

%% Qualifies ADT variant constructor names with the current module prefix, auto-promotes bare 0-arity type
%% fields in the module's scope before qualifying each variant's field types, and keeps malformed variants
%% and an improper variant tail verbatim for the post-expansion `data` validator.
xa_mod_rw_data_vars(Vars, Curmod, Alltyps, Tpset, Env, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Vars) andalso Vars =/= [])) of
            true -> xa_rev_prepend(Acc, Vars);
            false -> V = al_car(Vars),
            case is_atom(V) of
                true -> Vn = string:lowercase(al_str(V)),
                Nv = case (Curmod =:= nil orelse Curmod =:= []) of
                    true -> V;
                    false -> al_sym((Curmod ++ ("/" ++ Vn)))
                end,
                xa_mod_rw_data_vars(al_cdr(Vars), Curmod, Alltyps, Tpset, Env, al_cons(Nv, Acc));
                false -> case (is_list(V) andalso V =/= []) of
                    true -> Vn_1 = string:lowercase(al_str(al_car(V))),
                    Nv_1 = case (Curmod =:= nil orelse Curmod =:= []) of
                        true -> al_car(V);
                        false -> al_sym((Curmod ++ ("/" ++ Vn_1)))
                    end,
                    Fspecs = xa_mac_rewrite_fields_type_promote(al_cdr(V), Alltyps, Tpset, nil),
                    Rfs = xa_mod_rw_struct_fields(Fspecs, Tpset, Env, nil),
                    xa_mod_rw_data_vars(al_cdr(Vars), Curmod, Alltyps, Tpset, Env, al_cons(al_cons(Nv_1, Rfs), Acc));
                    false -> xa_mod_rw_data_vars(al_cdr(Vars), Curmod, Alltyps, Tpset, Env, al_cons(V, Acc))
                end
            end
        end
    end.

%% Qualifies a top-level `struct`/`data` header symbol (or generic `(Name T...)` head) with the current module prefix.
xa_mod_rw_top_hdr(Hdr, Curmod) ->
    case (Curmod =:= nil orelse Curmod =:= []) of
        true -> Hdr;
        false -> case is_atom(Hdr) of
            true -> al_sym((Curmod ++ ("/" ++ string:lowercase(al_str(Hdr)))));
            false -> al_cons(al_sym((Curmod ++ ("/" ++ string:lowercase(al_str(al_car(Hdr)))))), al_cdr(Hdr))
        end
    end.

%% Attaches a function-scoped type-parameter set to slot 11 of a module rewrite environment so `tparams` stay unprefixed.
xa_mod_env_with_tpset(Env, Tpset) ->
    [
        xa_nth_safe(0, Env),
        xa_nth_safe(1, Env),
        xa_nth_safe(2, Env),
        xa_nth_safe(3, Env),
        xa_nth_safe(4, Env),
        xa_nth_safe(5, Env),
        xa_nth_safe(6, Env),
        xa_nth_safe(7, Env),
        xa_nth_safe(8, Env),
        xa_nth_safe(9, Env),
        xa_nth_safe(10, Env),
        Tpset,
        xa_nth_safe(12, Env),
        xa_nth_safe(13, Env)
    ].

%% Resolves the trait names of one `(a Ord ...)` constrained type parameter of a `def` header in the module's
%% scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
xa_mod_rw_hdr_tnames(Ts, Env, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Ts) andalso Ts =/= [])) of
            true -> xa_rev_prepend(Acc, Ts);
            false -> xa_mod_rw_hdr_tnames(
                al_cdr(Ts),
                Env,
                al_cons(case is_atom(al_car(Ts)) of
                    true -> xa_mod_rw_sym(al_car(Ts), nil, nil, Env);
                    false -> al_car(Ts)
                end, Acc)
            )
        end
    end.

%% Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched.
xa_mod_rw_hdr_tcon(P, Env) ->
    case ((is_list(P) andalso P =/= []) andalso
        al_truthy(xa_proper_list_p(P)) andalso
        is_atom(al_car(P)) andalso
        al_pairp(al_cdr(P))) of
        true -> al_cons(al_car(P), xa_mod_rw_hdr_tnames(al_cdr(P), Env, nil));
        false -> P
    end.

%% Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none.
xa_mod_rw_hdr_tcons(Ps, Env, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> xa_rev_prepend(Acc, Ps);
            false -> case al_truthy(xa_trmp_kw_p(al_car(Ps))) of
                true -> xa_rev_prepend(
                    Acc,
                    al_cons(al_car(Ps), xa_mod_rw_where_cons(
                        al_cdr(Ps),
                        xa_mod_pimpl_tp_set(lists:reverse(Acc), xa_nth_safe(11, Env)),
                        Env,
                        nil
                    ))
                );
                false -> xa_mod_rw_hdr_tcons(al_cdr(Ps), Env, al_cons(xa_mod_rw_hdr_tcon(al_car(Ps), Env), Acc))
            end
        end
    end.

%% Resolves the Wave-T15 `:where` constraints of a generic header in the module's scope: each trait name, and
%% the associated type names and types of their arguments, with the header's own type parameters `tpset` kept.
xa_mod_rw_where_cons(Cs, Tpset, Env, Acc) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cs),
            xa_mod_rw_where_cons(
                al_cdr(Cs),
                Tpset,
                Env,
                al_cons(case al_truthy(xa_trmp_eq_con_p(C)) of
                    true -> al_cons(al_car(C), xa_mod_rw_type_all(al_cdr(C), Tpset, Env, nil));
                    false -> case ((is_list(C) andalso C =/= []) andalso
                        al_truthy(xa_proper_list_p(C)) andalso
                        is_atom(al_car(C)) andalso
                        (not al_null(al_car(C)))) of
                        true -> al_cons(xa_mod_rw_sym(al_car(C), nil, nil, Env), xa_mod_rw_type_all(al_cdr(C), Tpset, Env, nil));
                        false -> C
                    end
                end, Acc)
            )
    end.

%% Qualifies every type of a list in the module's scope.
xa_mod_rw_type_all(Ts, Tpset, Env, Acc) ->
    case al_null((is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_mod_rw_type_all(al_cdr(Ts), Tpset, Env, al_cons(xa_mod_rw_type(al_car(Ts), Tpset, Env), Acc))
    end.

%% Resolves the trait constraints of a definition header before it is qualified.
xa_mod_rw_def_hdr_cons(Hdr, Env) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xa_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr))) of
        true -> al_cons(al_car(Hdr), xa_mod_rw_hdr_tcons(al_cdr(Hdr), Env, nil));
        false -> Hdr
    end.

%% Rewrites a `def`/`defun` form: qualifies its name, marks non-exported module defs `defun-local`, and
%% qualifies signature/body.
xa_mod_rw_def_form(F, Env) ->
    Curmod = al_nth(0, Env),
    Hn = string:lowercase(al_str(al_car(F))),
    Hdr = al_nth(1, F),
    Isgen = (is_list(Hdr) andalso Hdr =/= []),
    Hinfo = case al_truthy(Isgen) of
        true -> xa_parse_fn_hdr(Hdr, "Function error");
        false -> nil
    end,
    Lowfn = case al_truthy(Isgen) of
        true -> al_nth(0, Hinfo);
        false -> string:lowercase(al_str(Hdr))
    end,
    Nhdr = xa_mod_rw_top_hdr(xa_mod_rw_def_hdr_cons(Hdr, Env), Curmod),
    Env1 = case al_truthy(Isgen) of
        true -> xa_mod_env_with_tpset(Env, xa_str_list_to_avl(al_nth(2, Hinfo), nil));
        false -> Env
    end,
    Expmap = case (Curmod =:= nil orelse Curmod =:= []) of
        true -> nil;
        false -> al_nth(0, al_cdr(xa_avl_get(Curmod, al_nth(6, Env))))
    end,
    Isloc = ((Hn =:= "def-") orelse
        (Hn =:= "defun-local") orelse
        ((not (Curmod =:= nil orelse Curmod =:= [])) andalso al_null(xa_sb_has_p(Lowfn, Expmap)))),
    Outhd = case al_truthy(Isloc) of
        true -> 'defun-local';
        false -> defun
    end,
    Pr = xa_mod_rw_params(al_nth(2, F), nil, Env1),
    Nparams = al_nth(0, Pr),
    Lex0 = al_nth(1, Pr),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
    Hasret = al_nth(0, Sig),
    Nret = case al_truthy(Hasret) of
        true -> xa_mod_rw_ret_sig(al_nth(1, Sig), Lex0, Env1);
        false -> nil
    end,
    Hascap = al_nth(2, Sig),
    Rawcap = al_nth(3, Sig),
    Nbody = xa_mod_rw_contracts_body(al_nth(4, Sig), Lex0, Env1, nil),
    Withcap = case al_truthy(Hascap) of
        true -> al_cons(Rawcap, Nbody);
        false -> Nbody
    end,
    Nrest = case al_truthy(Hasret) of
        true -> ['->' | al_cons(Nret, Withcap)];
        false -> Withcap
    end,
    [Outhd | [Nhdr | al_cons(Nparams, Nrest)]].

%% Copies module type-arity entries into a temporary `__typ_decl:` AVL table for `xa-mac-struct-fields-in-with`.
xa_mod_put_tdecls(Ks, Typmap, Stbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Stbl;
        false ->
            K = al_car(Ks),
            Thit = xa_avl_get(K, Typmap),
            Ar = case (Thit =:= nil orelse Thit =:= []) of
                true -> 0;
                false -> al_cdr(Thit)
            end,
            xa_mod_put_tdecls(al_cdr(Ks), Typmap, xa_avl_put(("__typ_decl:" ++ K), [true, Ar, nil], Stbl))
    end.

%% Collects `defmacro` parameter names (including dotted rest args, ignoring `&rest`) into the macro's lexical scope.
xa_mod_mac_param_lex(Ps, Lex) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Lex;
        false -> case is_atom(Ps) of
            true -> xa_avl_put(string:lowercase(al_str(Ps)), true, Lex);
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> P = al_car(Ps),
                case (is_atom(P) andalso al_null((string:lowercase(al_str(P)) =:= "&rest"))) of
                    true -> xa_mod_mac_param_lex(al_cdr(Ps), xa_avl_put(string:lowercase(al_str(P)), true, Lex));
                    false -> xa_mod_mac_param_lex(al_cdr(Ps), Lex)
                end;
                false -> Lex
            end
        end
    end.

%% the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies
xa_mod_env_mt(Env) ->
    [
        al_nth(0, Env),
        al_nth(1, Env),
        al_nth(2, Env),
        al_nth(3, Env),
        al_nth(4, Env),
        al_nth(5, Env),
        al_nth(6, Env),
        true,
        al_nth(8, Env),
        al_nth(9, Env),
        al_nth(10, Env),
        xa_nth_safe(11, Env),
        xa_nth_safe(12, Env),
        xa_nth_safe(13, Env)
    ].

%% names of the module's function definitions that some flowing position names (they get a macro-time copy)
xa_mfl_copyset(Forms, Fv, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Fn0 = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F))) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            xa_mfl_copyset(
                al_cdr(Forms),
                Fv,
                case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (not (Fn0 =:= nil orelse Fn0 =:= [])) andalso
                    al_pairp(al_cdr(al_cdr(F))) andalso
                    al_truthy(begin
                        Hn = string:lowercase(al_str(al_car(F))),
                        ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local"))
                    end) andalso
                    (not al_null(xa_sb_has_p(string:lowercase(al_str(Fn0)), Fv)))) of
                    true -> xa_avl_put(string:lowercase(al_str(Fn0)), true, Acc);
                    false -> Acc
                end
            )
    end.

%% the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name
xa_mod_rw_def_copy(F, Env) ->
    Curmod = al_nth(0, Env),
    Hdr = al_nth(1, F),
    Fn0 = xa_def_hdr_name(Hdr),
    Lowfn = case (Fn0 =:= nil orelse Fn0 =:= []) of
        true -> "";
        false -> string:lowercase(al_str(Fn0))
    end,
    case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso
        (not (Fn0 =:= nil orelse Fn0 =:= [])) andalso
        (not al_null(xa_sb_has_p(Lowfn, al_nth(10, Env))))) of
        true ->
            Mhsym = al_sym(("__xa_mh_" ++ Lowfn)),
            Mhhdr = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> al_cons(Mhsym, al_cdr(Hdr));
                false -> Mhsym
            end,
            Cf = xa_mod_rw_def_form([al_car(F) | al_cons(Mhhdr, al_cdr(al_cdr(F)))], xa_mod_env_mt(Env)),
            al_cons('defun-local', al_cdr(Cf));
        false -> nil
    end.

%% Qualifies a `defmacro` name and rewrites its body in macro-time hygiene mode (`xa-mod-env-mt`).
xa_mod_rw_defmacro_form(F, Env) ->
    case (al_null(xa_proper_list_p(F)) orelse (xa_list_len(F) < 4) orelse al_null(is_atom(al_nth(1, F)))) of
        true -> error("Malformed defmacro: expected (defmacro name (params...) body...)");
        false ->
            Curmod = al_nth(0, Env),
            Fnm = al_nth(1, F),
            Lowfn = string:lowercase(al_str(Fnm)),
            Nfnm = case (Curmod =:= nil orelse Curmod =:= []) of
                true -> Fnm;
                false -> al_sym((Curmod ++ ("/" ++ Lowfn)))
            end,
            Ps = al_nth(2, F),
            Lex0 = xa_mod_mac_param_lex(Ps, nil),
            Env2 = case ((Curmod =:= nil orelse Curmod =:= []) andalso
                al_null(al_nth(4, Env)) andalso
                al_null(al_nth(5, Env))) of
                true -> Env;
                false -> xa_mod_env_mt(Env)
            end,
            Nbody = xa_mod_rw_exprs_rev(al_cdr(al_cdr(al_cdr(F))), Lex0, Env2, nil),
            [defmacro | [Nfnm | al_cons(Ps, Nbody)]]
    end.

%% Qualifies the name a `trait` declaration binds inside a module (`Ord` -> `m/Ord`). A declared name is a
%% binder, never a reference, so a `/` written by hand is rejected with the trait pass's own diagnostic: a
%% qualified binder would otherwise claim a name another module owns.
xa_mod_rw_trait_name(S, Curmod) ->
    Nm = string:lowercase(al_str(S)),
    case (string_find(Nm, "/", 0) >= 0) of
        true -> error(("Trait error: invalid trait name " ++ Nm));
        false -> case (Curmod =:= nil orelse Curmod =:= []) of
            true -> al_sym(Nm);
            false -> al_sym((Curmod ++ ("/" ++ Nm)))
        end
    end.

%% Qualifies a method name a `trait` or `impl` block declares inside a module (`cmp` -> `m/cmp`). An impl of
%% another module's trait defines its methods under the module writing it, which is what keeps each impl body
%% with the privacy of its own module; a `/` written by hand is rejected as in a trait declaration.
xa_mod_rw_method_name(S, Curmod, Tdisp) ->
    Nm = string:lowercase(al_str(S)),
    case (string_find(Nm, "/", 0) >= 0) of
        true -> error(("Trait error: invalid method name " ++ (Nm ++ (" in trait " ++ Tdisp))));
        false -> case (Curmod =:= nil orelse Curmod =:= []) of
            true -> al_sym(Nm);
            false -> al_sym((Curmod ++ ("/" ++ Nm)))
        end
    end.

%% Collects the type-parameter names of a `(Name a)` trait header into a lexical set, so the trait's own type
%% parameter stays unqualified in every method signature.
xa_mod_tp_set(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            xa_mod_tp_set(
                al_cdr(Ps),
                case is_atom(al_car(Ps)) of
                    true -> xa_avl_put(string:lowercase(al_str(al_car(Ps))), true, Acc);
                    false -> Acc
                end
            )
    end.

%% Qualifies the `requires` / `ensures` / `decreases` clauses that may follow a trait method's signature (no body
%% follows them, so unlike a function's contracts every remaining clause is one).
xa_mod_rw_trait_ctrs(Cs, Lex, Env, Acc) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cs),
            case ((is_list(C) andalso C =/= []) andalso
                is_atom(al_car(C)) andalso
                al_truthy(xa_proper_list_p(C))) of
                true ->
                    Elex = case (string:lowercase(al_str(al_car(C))) =:= "ensures") of
                        true -> xa_avl_put("result", true, Lex);
                        false -> Lex
                    end,
                    xa_mod_rw_trait_ctrs(
                        al_cdr(Cs),
                        Lex,
                        Env,
                        al_cons(al_cons(al_car(C), xa_mod_rw_exprs(al_cdr(C), Elex, Env)), Acc)
                    );
                false -> xa_mod_rw_trait_ctrs(al_cdr(Cs), Lex, Env, al_cons(C, Acc))
            end
    end.

%% Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
%% the trait validator to report. The return goes through `xa-mod-rw-ret-sig`, as an impl method's does: read as a
%% plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became `m/pos-p`, and every
%% impl was rejected for returning a different type.
xa_mod_rw_trait_msig(Rest, Lex, Env) ->
    case al_null(((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest)))) of
        true -> Rest;
        false ->
            Nret = xa_mod_rw_ret_sig(al_nth(1, Rest), Lex, Env),
            Tail = al_cdr(al_cdr(Rest)),
            Has = case (is_list(Tail) andalso Tail =/= []) of
                true ->
                    xa_tr_cap_spec_p(al_car(Tail));
                false -> nil
            end,
            Ctrs = xa_mod_rw_trait_ctrs(
                case al_truthy(Has) of
                    true -> al_cdr(Tail);
                    false -> Tail
                end,
                Lex,
                Env,
                nil
            ),
            Wcap = case al_truthy(Has) of
                true -> al_cons(al_car(Tail), Ctrs);
                false -> Ctrs
            end,
            [al_car(Rest) | al_cons(Nret, Wcap)]
    end.

%% Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
%% module and every type and contract expression is resolved in the module's scope. A Wave-T11 default method
%% `(def le ((x a) (y a)) -> bool ...)` is qualified like an impl method, so the module prefix lands on the
%% method name (`m/le`, a real exported member) and never on the `def` keyword that heads the entry.
xa_mod_rw_trait_method(M, Curmod, Tpset, Env, Tdisp) ->
    case al_null(xa_tr_chk_trait_entry(M, Tdisp)) of
        true -> M;
        false -> case al_truthy(xa_mod_trait_def_entry_p(M)) of
            true -> xa_mod_rw_impl_method(M, Curmod, xa_mod_env_with_tpset(Env, Tpset), Tdisp);
            false -> case al_null(case (is_list(M) andalso M =/= []) of
                true ->
                    case is_atom(al_car(M)) of
                        true ->
                            case (not al_null(al_car(M))) of
                                true ->
                                    case al_truthy(xa_proper_list_p(M)) of true -> al_pairp(al_cdr(M)); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end) of
                true -> M;
                false -> Nm = xa_mod_rw_method_name(al_car(M), Curmod, Tdisp),
                Env1 = xa_mod_env_with_tpset(Env, Tpset),
                Pr = xa_mod_rw_params(al_nth(1, M), nil, Env1),
                Nsig = xa_mod_rw_trait_msig(al_cdr(al_cdr(M)), al_nth(1, Pr), Env1),
                [Nm | al_cons(al_nth(0, Pr), Nsig)]
            end
        end
    end.

%% Qualifies every method declaration of one trait, parsing an optional `:super <spec>` clause rather than
%% mistaking the keyword's spec for a method declaration. The spec's trait names resolve in the module's own
%% scope, so `:super (Eq a)` written inside `(module m ...)` becomes `:super (m/Eq a)` and `:super (m1/Eq a)`
%% keeps the one canonical identity of the imported trait; `((Eq a) (Show a))` resolves each entry. Neither the
%% `:super` keyword nor any entry of its spec is ever qualified as a trait method.
xa_mod_rw_trait_methods(Ms, Curmod, Tpset, Env, Tdisp, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_tr_super_kw_p(al_car(Ms))) andalso al_pairp(al_cdr(Ms))) of
            true -> xa_mod_rw_trait_methods(
                al_cdr(al_cdr(Ms)),
                Curmod,
                Tpset,
                Env,
                Tdisp,
                [xa_mod_rw_super_spec(al_nth(1, Ms), Env) | al_cons(al_car(Ms), Acc)]
            );
            false -> case al_truthy(xa_trmp_assoc_entry_p(al_car(Ms))) of
                true -> xa_mod_rw_trait_methods(
                    al_cdr(Ms),
                    Curmod,
                    Tpset,
                    Env,
                    Tdisp,
                    al_cons(xa_mod_rw_assoc_decl(al_car(Ms), Curmod, Env, Tdisp), Acc)
                );
                false -> xa_mod_rw_trait_methods(
                    al_cdr(Ms),
                    Curmod,
                    Tpset,
                    Env,
                    Tdisp,
                    al_cons(xa_mod_rw_trait_method(al_car(Ms), Curmod, Tpset, Env, Tdisp), Acc)
                )
            end
        end
    end.

%% Resolves the trait names of a `:super` clause spec in the module's scope. A single `(Eq a)` entry and the
%% `((Eq a) (Show a))` list of several are told apart exactly as `xa-tr-split-super` tells them apart, by
%% whether the spec's first element is the trait name or a nested entry; a malformed spec is left for the
%% trait validator to report.
xa_mod_rw_super_spec(Spec, Env) ->
    case al_null(case (is_list(Spec) andalso Spec =/= []) of true -> xa_proper_list_p(Spec); false -> nil end) of
        true -> Spec;
        false -> case is_atom(al_car(Spec)) of
            true -> xa_mod_rw_super_entry(Spec, Env);
            false -> xa_mod_rw_super_list(Spec, Env, nil)
        end
    end.

%% Resolves each entry of a multi-supertrait `:super` spec.
xa_mod_rw_super_list(Es, Env, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Es) andalso Es =/= [])) of
            true -> xa_rev_prepend(Acc, Es);
            false -> xa_mod_rw_super_list(al_cdr(Es), Env, al_cons(xa_mod_rw_super_entry(al_car(Es), Env), Acc))
        end
    end.

%% Resolves one `(Super a)` entry of a `:super` clause: only the trait name is qualified, the declaring trait's
%% own type parameter stays exactly as written.
xa_mod_rw_super_entry(E, Env) ->
    case ((is_list(E) andalso E =/= []) andalso
        al_truthy(xa_proper_list_p(E)) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E)))) of
        true -> al_cons(xa_mod_rw_sym(al_car(E), nil, nil, Env), al_cdr(E));
        false -> E
    end.

%% Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name` and
%% each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept private
%% and aliased exactly as a struct or a function of the same module is.
xa_mod_rw_trait_form(F, Env) ->
    Curmod = al_nth(0, Env),
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_nth(1, F);
        false -> nil
    end,
    _Sh = case (al_truthy(xa_proper_list_p(F)) andalso
        (is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xa_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr))) of
        true -> true;
        false -> error("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
    end,
    Tdisp = string:lowercase(al_str(al_car(Hdr))),
    Nname = xa_mod_rw_trait_name(al_car(Hdr), Curmod),
    Tpset = xa_mod_tp_set(al_cdr(Hdr), nil),
    Nms = xa_mod_rw_trait_methods(al_cdr(al_cdr(F)), Curmod, Tpset, Env, Tdisp, nil),
    [al_car(F) | al_cons(al_cons(Nname, al_cdr(Hdr)), Nms)].

%% Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
%% module writing the impl, and its signature, contracts and body are resolved in that module's scope.
xa_mod_rw_impl_method(D, Curmod, Env, Tdisp) ->
    case al_null(case (is_list(D) andalso D =/= []) of
        true ->
            case is_atom(al_car(D)) of
                true ->
                    case al_truthy(xa_proper_list_p(D)) of
                        true ->
                            case al_truthy(xa_str_in(string:lowercase(al_str(al_car(D))), "def", "defun", "def-", "defun-local")) of
                                true ->
                                    (al_pairp(al_cdr(D)) andalso
                                        is_atom(al_nth(1, D)) andalso
                                        (not al_null(al_nth(1, D))) andalso
                                        al_pairp(al_cdr(al_cdr(D))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end) of
        true -> D;
        false ->
            Nm = xa_mod_rw_method_name(al_nth(1, D), Curmod, Tdisp),
            Pr = xa_mod_rw_params(al_nth(2, D), nil, Env),
            Lex = al_nth(1, Pr),
            Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(D)))),
            Hasret = al_nth(0, Sig),
            Nret = case al_truthy(Hasret) of
                true -> xa_mod_rw_ret_sig(al_nth(1, Sig), Lex, Env);
                false -> nil
            end,
            Hascap = al_nth(2, Sig),
            Nbody = xa_mod_rw_contracts_body(al_nth(4, Sig), Lex, Env, nil),
            Withcap = case al_truthy(Hascap) of
                true -> al_cons(al_nth(3, Sig), Nbody);
                false -> Nbody
            end,
            Nrest = case al_truthy(Hasret) of
                true -> ['->' | al_cons(Nret, Withcap)];
                false -> Withcap
            end,
            [al_car(D) | [Nm | al_cons(al_nth(0, Pr), Nrest)]]
    end.

%% Qualifies every method of one impl block.
xa_mod_rw_impl_methods(Ds, Curmod, Env, Tdisp, Acc) ->
    case al_null((is_list(Ds) andalso Ds =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_mod_rw_impl_methods(
                al_cdr(Ds),
                Curmod,
                Env,
                Tdisp,
                al_cons(case al_truthy(xa_trmp_assoc_entry_p(al_car(Ds))) of
                    true -> xa_mod_rw_assoc_bind(al_car(Ds), Env);
                    false -> xa_mod_rw_impl_method(al_car(Ds), Curmod, Env, Tdisp)
                end, Acc)
            )
    end.

%% Qualifies a trait's `(:type Name Bound ...)` entry inside a module: the name becomes the member `m/Name` (the
%% spelling the module's type scope resolves `Name` to) and each bound resolves as a trait.
xa_mod_rw_assoc_decl(E, Curmod, Env, Tdisp) ->
    case (al_truthy(xa_proper_list_p(E)) andalso
        al_pairp(al_cdr(E)) andalso
        is_atom(al_nth(1, E)) andalso
        (not al_null(al_nth(1, E)))) of
        true -> [al_car(E) | al_cons(xa_mod_rw_method_name(al_nth(1, E), Curmod, Tdisp), xa_mod_rw_hdr_tnames(al_cdr(al_cdr(E)), Env, nil))];
        false -> E
    end.

%% Qualifies an impl's `(:type Name T)` binding: the name resolves as a type-scope member, `T` as a type (the
%% impl's own type parameters are already in the environment's type-parameter scope).
xa_mod_rw_assoc_bind(E, Env) ->
    case (al_truthy(xa_proper_list_p(E)) andalso
        (xa_list_len(E) =:= 3) andalso
        is_atom(al_nth(1, E)) andalso
        (not al_null(al_nth(1, E)))) of
        true ->
            [
                al_car(E),
                xa_mod_rw_sym(al_nth(1, E), xa_nth_safe(11, Env), true, Env),
                xa_mod_rw_type(al_nth(2, E), xa_nth_safe(11, Env), Env)
            ];
        false -> E
    end.

%% Qualifies an `(impl ...)` declaration, concrete or parameterized. The two spellings are told apart by the
%% one shared predicate Pass A uses (`xa-tr-pimpl-form-p`), so module flattening and trait lowering can never
%% disagree about which shape a form has.
xa_mod_rw_impl_form(F, Env) ->
    case al_truthy(xa_tr_pimpl_form_p(F)) of
        true -> xa_mod_rw_pimpl_form(F, Env);
        false -> xa_mod_rw_cimpl_form(F, Env)
    end.

%% Qualifies a concrete `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
%% declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps private),
%% and the target type through the same type scope every signature uses, so one `(trait, type)` pair names one
%% impl across the whole program wherever either side was declared.
xa_mod_rw_cimpl_form(F, Env) ->
    Curmod = al_nth(0, Env),
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_nth(1, F);
        false -> nil
    end,
    _Sh = case (al_truthy(xa_proper_list_p(F)) andalso
        (is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xa_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        al_pairp(al_cdr(Hdr))) of
        true -> true;
        false -> error("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
    end,
    Tdisp = string:lowercase(al_str(al_car(Hdr))),
    Ntr = xa_mod_rw_sym(al_car(Hdr), nil, nil, Env),
    Ntys = xa_mod_rw_type_all(al_cdr(Hdr), nil, Env, nil),
    Nds = xa_mod_rw_impl_methods(al_cdr(al_cdr(F)), Curmod, Env, Tdisp, nil),
    [al_car(F) | al_cons(al_cons(Ntr, Ntys), Nds)].

%% Qualifies a parameterized `(impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)` declaration, the
%% bare `(impl (a) ...)` spelling of an unconstrained parameter included. The impl's own type parameters are
%% put in scope first, so they stay unqualified in the target type and in every method signature, while each
%% constraint trait, the header trait and the target constructor resolve exactly as in a concrete impl. Before
%% Wave-T11 this form fell into the concrete shape check and failed any program that declared a module.
xa_mod_rw_pimpl_form(F, Env) ->
    Curmod = al_nth(0, Env),
    Tpsraw = al_nth(1, F),
    Hdr = al_nth(2, F),
    _Sh = case (al_truthy(xa_proper_list_p(F)) andalso
        al_truthy(xa_proper_list_p(Tpsraw)) andalso
        al_truthy(xa_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        al_pairp(al_cdr(Hdr))) of
        true -> true;
        false -> error("Impl error: expected (impl ((a Trait) ...) (Trait (C a ...)) (def method ...) ...)")
    end,
    Tpset = xa_mod_pimpl_tp_set(Tpsraw, xa_nth_safe(11, Env)),
    Env1 = xa_mod_env_with_tpset(Env, Tpset),
    Tdisp = string:lowercase(al_str(al_car(Hdr))),
    Ntps = xa_mod_rw_pimpl_tps(Tpsraw, Env, nil),
    Ntr = xa_mod_rw_sym(al_car(Hdr), nil, nil, Env),
    Ntys = xa_mod_rw_type_all(al_cdr(Hdr), Tpset, Env1, nil),
    Nds = xa_mod_rw_impl_methods(al_cdr(al_cdr(al_cdr(F))), Curmod, Env1, Tdisp, nil),
    [al_car(F) | [Ntps | al_cons(al_cons(Ntr, Ntys), Nds)]].

%% Collects the type-parameter names a parameterized impl declares, the bare `a` and the constrained
%% `(a Trait ...)` spellings alike, onto the enclosing type-parameter scope.
xa_mod_pimpl_tp_set(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            xa_mod_pimpl_tp_set(
                al_cdr(Ps),
                begin
                    P = al_car(Ps),
                    case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                        true -> xa_avl_put(string:lowercase(al_str(P)), true, Acc);
                        false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                            true -> xa_avl_put(string:lowercase(al_str(al_car(P))), true, Acc);
                            false -> Acc
                        end
                    end
                end
            )
    end.

%% Resolves the trait names constraining each type parameter of a parameterized impl through the module's
%% scope (and the `:where` constraints after a keyword, as in a generic header), leaving a bare or malformed
%% parameter for the trait validator to report.
xa_mod_rw_pimpl_tps(Ps, Env, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> xa_rev_prepend(Acc, Ps);
            false -> case al_truthy(xa_trmp_kw_p(al_car(Ps))) of
                true -> xa_rev_prepend(
                    Acc,
                    al_cons(al_car(Ps), xa_mod_rw_where_cons(
                        al_cdr(Ps),
                        xa_mod_pimpl_tp_set(lists:reverse(Acc), xa_nth_safe(11, Env)),
                        Env,
                        nil
                    ))
                );
                false -> xa_mod_rw_pimpl_tps(al_cdr(Ps), Env, al_cons(xa_mod_rw_hdr_tcon(al_car(Ps), Env), Acc))
            end
        end
    end.

%% Explicit-stack Pass 2 of module expansion returning `(rewritten-forms . top-unqual)`: flattens `module` bodies,
%% processes `import`s, emits helper copies, and qualifies forms while preserving top-level unqualified imports.
xa_mod_rw_top_list_u(GlobalDecls, Partial, Forms, Env, Stk, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case (Stk =:= nil orelse Stk =:= []) of
                true -> al_cons(lists:reverse(Acc), al_nth(4, Env));
                false ->
                    Top = al_car(Stk),
                    xa_mod_rw_top_list_u(GlobalDecls, Partial, al_cdr(Top), al_car(Top), al_cdr(Stk), Acc)
            end;
        false ->
            F = al_car(Forms),
            Curmod = al_nth(0, Env),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> Mname = string:lowercase(al_str(al_nth(1, F))),
                        Mrec = al_cdr(xa_avl_get(Mname, al_nth(6, Env))),
                        Mfl = xa_mfl_module(al_cdr(al_cdr(F))),
                        Menv = [
                            Mname,
                            al_nth(1, Mrec),
                            al_nth(2, Mrec),
                            al_nth(3, Mrec),
                            nil,
                            nil,
                            al_nth(6, Env),
                            nil,
                            al_cdr(Mfl),
                            al_car(Mfl),
                            case al_null(al_car(Mfl)) of
                                true -> nil;
                                false -> xa_mfl_copyset(al_cdr(al_cdr(F)), al_car(Mfl), nil)
                            end,
                            nil,
                            xa_nth_safe(12, Env),
                            xa_nth_safe(13, Env)
                        ],
                        xa_mod_rw_top_list_u(
                            GlobalDecls,
                            Partial,
                            al_cdr(al_cdr(F)),
                            Menv,
                            al_cons(al_cons(Env, al_cdr(Forms)), Stk),
                            Acc
                        );
                        false -> case (Hn =:= "import") of
                            true -> Res = xa_mod_process_import(
                                F,
                                Curmod,
                                al_nth(1, Env),
                                al_nth(4, Env),
                                al_nth(5, Env),
                                al_nth(6, Env),
                                Partial
                            ),
                            Nenv = [
                                Curmod,
                                al_nth(1, Env),
                                al_nth(2, Env),
                                al_nth(3, Env),
                                al_car(Res),
                                al_cdr(Res),
                                al_nth(6, Env),
                                nil,
                                al_nth(8, Env),
                                al_nth(9, Env),
                                al_nth(10, Env),
                                xa_nth_safe(11, Env),
                                xa_nth_safe(12, Env),
                                xa_nth_safe(13, Env)
                            ],
                            xa_mod_rw_top_list_u(GlobalDecls, Partial, al_cdr(Forms), Nenv, Stk, Acc);
                            false -> case (Hn =:= "export") of
                                true -> case (Curmod =:= nil orelse Curmod =:= []) of
                                    true -> xa_mod_rw_top_list_u(GlobalDecls, Partial, al_cdr(Forms), Env, Stk, al_cons(F, Acc));
                                    false -> xa_mod_rw_top_list_u(GlobalDecls, Partial, al_cdr(Forms), Env, Stk, Acc)
                                end;
                                false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                    true -> Cp = xa_mod_rw_def_copy(F, Env),
                                    xa_mod_rw_top_list_u(
                                        GlobalDecls,
                                        Partial,
                                        al_cdr(Forms),
                                        Env,
                                        Stk,
                                        case (Cp =:= nil orelse Cp =:= []) of
                                            true -> al_cons(xa_mod_rw_def_form(F, Env), Acc);
                                            false -> [Cp | al_cons(xa_mod_rw_def_form(F, Env), Acc)]
                                        end
                                    );
                                    false -> case (Hn =:= "trait") of
                                        true -> xa_mod_rw_top_list_u(
                                            GlobalDecls,
                                            Partial,
                                            al_cdr(Forms),
                                            Env,
                                            Stk,
                                            al_cons(xa_mod_rw_trait_form(F, Env), Acc)
                                        );
                                        false -> case (Hn =:= "impl") of
                                            true -> xa_mod_rw_top_list_u(
                                                GlobalDecls,
                                                Partial,
                                                al_cdr(Forms),
                                                Env,
                                                Stk,
                                                al_cons(xa_mod_rw_impl_form(F, Env), Acc)
                                            );
                                            false -> case (Hn =:= "defmacro") of
                                                true -> xa_mod_rw_top_list_u(
                                                    GlobalDecls,
                                                    Partial,
                                                    al_cdr(Forms),
                                                    Env,
                                                    Stk,
                                                    al_cons(xa_mod_rw_defmacro_form(F, Env), Acc)
                                                );
                                                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                                    true -> Hinfo = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                                                    _Pchk = case al_truthy(xa_proper_list_p(F)) of
                                                        true -> true;
                                                        false -> error("Struct error: malformed struct form")
                                                    end,
                                                    Tpset = xa_str_list_to_avl(al_nth(2, Hinfo), nil),
                                                    Alltypmap = xa_mod_all_types_env(Env),
                                                    Alltyps = xa_mod_put_tdecls(
                                                        xa_avl_keys_stk([Alltypmap], nil),
                                                        Alltypmap,
                                                        xa_avl_put("__all_tparams", Tpset, GlobalDecls)
                                                    ),
                                                    Fields0 = xa_mac_struct_fields_in_with(F, Alltyps, Tpset),
                                                    Fields = xa_mac_rewrite_fields_type_promote(Fields0, Alltyps, Tpset, nil),
                                                    Qname = case (Curmod =:= nil orelse Curmod =:= []) of
                                                        true -> al_nth(0, Hinfo);
                                                        false -> (Curmod ++ ("/" ++ al_nth(0, Hinfo)))
                                                    end,
                                                    _Fchk = xa_mac_validate_fields(Fields, "Struct error", Qname, nil),
                                                    Nhdr = xa_mod_rw_top_hdr(al_nth(1, F), Curmod),
                                                    Nfs = xa_mod_rw_struct_fields(Fields, Tpset, Env, nil),
                                                    xa_mod_rw_top_list_u(
                                                        GlobalDecls,
                                                        Partial,
                                                        al_cdr(Forms),
                                                        Env,
                                                        Stk,
                                                        al_cons([al_car(F) | al_cons(Nhdr, Nfs)], Acc)
                                                    );
                                                    false -> case (Hn =:= "data") of
                                                        true -> Hinfo_1 = xa_parse_type_hdr(al_nth(1, F), "Data error"),
                                                        Tpset_1 = xa_str_list_to_avl(al_nth(2, Hinfo_1), nil),
                                                        Alltypmap_1 = xa_mod_all_types_env(Env),
                                                        Alltyps_1 = xa_mod_put_tdecls(
                                                            xa_avl_keys_stk([Alltypmap_1], nil),
                                                            Alltypmap_1,
                                                            xa_avl_put("__all_tparams", Tpset_1, GlobalDecls)
                                                        ),
                                                        Nhdr_1 = xa_mod_rw_top_hdr(al_nth(1, F), Curmod),
                                                        Nvs = xa_mod_rw_data_vars(al_cdr(al_cdr(F)), Curmod, Alltyps_1, Tpset_1, Env, nil),
                                                        xa_mod_rw_top_list_u(
                                                            GlobalDecls,
                                                            Partial,
                                                            al_cdr(Forms),
                                                            Env,
                                                            Stk,
                                                            al_cons([data | al_cons(Nhdr_1, Nvs)], Acc)
                                                        );
                                                        false -> case (Hn =:= "type") of
                                                            true -> case (al_null(xa_proper_list_p(F)) orelse (not (xa_list_len(F) =:= 3))) of
                                                                true -> error("Type error: expected (type Name Target)");
                                                                false ->
                                                                    Hinfo_2 = xa_parse_type_hdr(al_nth(1, F), "Type error"),
                                                                    Tpset_2 = xa_str_list_to_avl(al_nth(2, Hinfo_2), nil),
                                                                    Nhdr_2 = xa_mod_rw_top_hdr(al_nth(1, F), Curmod),
                                                                    Ntgt = xa_mod_rw_type(al_nth(2, F), Tpset_2, Env),
                                                                    xa_mod_rw_top_list_u(
                                                                        GlobalDecls,
                                                                        Partial,
                                                                        al_cdr(Forms),
                                                                        Env,
                                                                        Stk,
                                                                        al_cons([type, Nhdr_2, Ntgt], Acc)
                                                                    )
                                                            end;
                                                            false -> Nf = xa_mod_rw_expr(F, nil, Env),
                                                            Outf = case (Curmod =:= nil orelse Curmod =:= []) of
                                                                true -> Nf;
                                                                false -> ['__xa_mod_top', Curmod, Nf]
                                                            end,
                                                            xa_mod_rw_top_list_u(GlobalDecls, Partial, al_cdr(Forms), Env, Stk, al_cons(Outf, Acc))
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false ->
                    Nf_1 = xa_mod_rw_expr(F, nil, Env),
                    Outf_1 = case (Curmod =:= nil orelse Curmod =:= []) of
                        true -> Nf_1;
                        false -> ['__xa_mod_top', Curmod, Nf_1]
                    end,
                    xa_mod_rw_top_list_u(GlobalDecls, Partial, al_cdr(Forms), Env, Stk, al_cons(Outf_1, Acc))
            end
    end.

%% Records every non-exported `mod/name` symbol of one module into the module-privacy map.
xa_mod_priv_keys_loop(Ks, Mname, Expmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            D = al_car(Ks),
            Nacc = case al_null(xa_sb_has_p(D, Expmap)) of
                true -> xa_avl_put((Mname ++ ("/" ++ D)), Mname, Acc);
                false -> Acc
            end,
            xa_mod_priv_keys_loop(al_cdr(Ks), Mname, Expmap, Nacc)
    end.

%% Builds the whole-program privacy map (`mod/name -> owning-mod`) across all declared modules.
xa_mod_build_privmap_loop(Mnames, Modmap, Acc) ->
    case (Mnames =:= nil orelse Mnames =:= []) of
        true -> Acc;
        false ->
            Mname = al_car(Mnames),
            Mrec = al_cdr(xa_avl_get(Mname, Modmap)),
            Expmap = al_nth(0, Mrec),
            Defmap = al_nth(1, Mrec),
            Nacc = xa_mod_priv_keys_loop(xa_avl_keys_stk([Defmap], nil), Mname, Expmap, Acc),
            xa_mod_build_privmap_loop(al_cdr(Mnames), Modmap, Nacc)
    end.

%% Increments the authorized definition count for a module-qualified `fn:`/`mac:`/`typ:` key.
xa_mod_ac_inc(Key, Acc) ->
    Hit = xa_avl_get(Key, Acc),
    xa_avl_put(
        Key,
        case (Hit =:= nil orelse Hit =:= []) of
            true -> 1;
            false -> (al_cdr(Hit) + 1)
        end,
        Acc
    ).

%% Increments authorized definition counts for a list of generated symbol keys.
xa_mod_ac_inc_list(Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false -> xa_mod_ac_inc_list(al_cdr(Keys), xa_mod_ac_inc(al_car(Keys), Acc))
    end.

%% Consumes one authorized slot for a module-qualified definition, failing if user/macro code forged an
%% unauthorized `mod/name` def.
xa_mod_ac_consume(Key, Acc) ->
    Hit = xa_avl_get(Key, Acc),
    case ((Hit =:= nil orelse Hit =:= []) orelse (al_cdr(Hit) =< 0)) of
        true -> al_cons(nil, Acc);
        false -> al_cons(true, xa_avl_put(Key, (al_cdr(Hit) - 1), Acc))
    end.

%% Generates authorized `fn:` keys for a module-qualified struct's `<name>-<field>` and `<name>-with-<field>` functions
%% (an improper tail is skipped: the expanded declaration is rejected later by the field validator).
xa_mod_struct_field_keys(Sname, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            Fnm = string:lowercase(al_str(xa_mac_field_name(al_car(Fields)))),
            xa_mod_struct_field_keys(
                Sname,
                al_cdr(Fields),
                [("fn:" ++ (Sname ++ ("-" ++ Fnm))) | al_cons(("fn:" ++ (Sname ++ ("-with-" ++ Fnm))), Acc)]
            )
    end.

%% Generates the complete list of authorized `fn:` keys (`make-*`, `*-p`, accessors/updaters) for a module struct.
xa_mod_struct_gen_keys(Sname, Fields) ->
    Mp = xa_split_mod_prefix(Sname),
    Mk = ("fn:" ++ (al_car(Mp) ++ ("make-" ++ al_cdr(Mp)))),
    Pr = ("fn:" ++ (Sname ++ "-p")),
    xa_mod_struct_field_keys(Sname, Fields, [Mk, Pr]).

%% Generates authorized `fn:` keys for an ADT variant's `<variant>-<field>` accessors, skipping an improper tail that the
%% expanded `data` validator rejects.
xa_mod_data_field_keys(Vname, Fspecs, Acc) ->
    case (not (is_list(Fspecs) andalso Fspecs =/= [])) of
        true -> Acc;
        false ->
            Fnm = string:lowercase(al_str(xa_mac_field_name(al_car(Fspecs)))),
            xa_mod_data_field_keys(Vname, al_cdr(Fspecs), al_cons(("fn:" ++ (Vname ++ ("-" ++ Fnm))), Acc))
    end.

%% Generates authorized `fn:` keys for every ADT variant's constructor, `-p` predicate, and field accessors, tolerating
%% malformed variants (rejected later by the expanded `data` validator).
xa_mod_data_var_keys(Vars, Acc) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            Vname = string:lowercase(al_str(case (is_list(V) andalso V =/= []) of
    true -> al_car(V);
    false -> V
end)),
            Fspecs = case is_atom(V) of
                true -> nil;
                false -> al_cdr(V)
            end,
            A1 = [("fn:" ++ Vname) | al_cons(("fn:" ++ (Vname ++ "-p")), Acc)],
            xa_mod_data_var_keys(al_cdr(Vars), xa_mod_data_field_keys(Vname, Fspecs, A1))
    end.

%% Generates the complete list of authorized `fn:` keys for a module-qualified `data` declaration.
xa_mod_data_gen_keys(Tname, Vars) ->
    xa_mod_data_var_keys(Vars, [("fn:" ++ (Tname ++ "-p"))]).

%% Associates a module-qualified struct/data type with its expansion-authorized `fn:` keys under `"exp:<tname>"`.
xa_mod_put_exp_keys(Tname, Gkeys, Acc) ->
    Ehit = xa_avl_get(("exp:" ++ Tname), Acc),
    Prev = case (Ehit =:= nil orelse Ehit =:= []) of
        true -> nil;
        false -> al_cdr(Ehit)
    end,
    xa_avl_put(("exp:" ++ Tname), xa_append_fast(Gkeys, Prev), Acc).

%% Tallies every legitimate module-qualified function, macro, struct, ADT, trait (`trt:<name>`) and impl (`imp:<module>`,
%% one per impl block a module writes) emitted by `xa-expand-modules` to block forged `/` declarations.
xa_mod_build_authcounts(Stbl, Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) andalso
                        (not al_null(xa_def_hdr_name(al_nth(1, F))))) of
                        true -> Low = string:lowercase(al_str(xa_def_hdr_name(al_nth(1, F)))),
                        case (string_find(Low, "/", 0) >= 0) of
                            true -> xa_mod_build_authcounts(Stbl, al_cdr(Forms), xa_mod_ac_inc(("fn:" ++ Low), Acc));
                            false -> xa_mod_build_authcounts(Stbl, al_cdr(Forms), Acc)
                        end;
                        false -> case ((Hn =:= "trait") orelse (Hn =:= "impl")) of
                            true -> Names = xa_mod_decl_names(Hn, F),
                            Own = case (Names =:= nil orelse Names =:= []) of
                                true -> nil;
                                false -> xa_tr_name_mod(al_car(Names))
                            end,
                            xa_mod_build_authcounts(
                                Stbl,
                                al_cdr(Forms),
                                case (Own =:= nil orelse Own =:= []) of
                                    true -> Acc;
                                    false -> case (Hn =:= "trait") of
                                        true -> xa_mod_ac_inc(("trt:" ++ al_car(Names)), Acc);
                                        false -> xa_mod_ac_inc(("imp:" ++ Own), Acc)
                                    end
                                end
                            );
                            false -> case ((Hn =:= "defmacro") andalso is_atom(al_nth(1, F))) of
                                true -> Low_1 = string:lowercase(al_str(al_nth(1, F))),
                                case (string_find(Low_1, "/", 0) >= 0) of
                                    true -> xa_mod_build_authcounts(Stbl, al_cdr(Forms), xa_mod_ac_inc(("mac:" ++ Low_1), Acc));
                                    false -> xa_mod_build_authcounts(Stbl, al_cdr(Forms), Acc)
                                end;
                                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                    true -> Hinfo = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                                    Sname = al_nth(0, Hinfo),
                                    case (string_find(Sname, "/", 0) >= 0) of
                                        true ->
                                            Tpset = xa_str_list_to_avl(al_nth(2, Hinfo), nil),
                                            Fields = xa_mac_struct_fields_in_with(F, Stbl, Tpset),
                                            Gkeys = xa_mod_struct_gen_keys(Sname, Fields),
                                            _Th1 = Acc,
                                            _Th2 = xa_mod_ac_inc(("typ:" ++ Sname), _Th1),
                                            _Th3 = xa_mod_put_exp_keys(Sname, Gkeys, _Th2),
                                            xa_mod_build_authcounts(Stbl, al_cdr(Forms), _Th3);
                                        false -> xa_mod_build_authcounts(Stbl, al_cdr(Forms), Acc)
                                    end;
                                    false -> case (Hn =:= "data") of
                                        true -> Hinfo_1 = xa_parse_type_hdr(al_nth(1, F), "Data error"),
                                        Tname = al_nth(0, Hinfo_1),
                                        case (string_find(Tname, "/", 0) >= 0) of
                                            true ->
                                                Gkeys_1 = xa_mod_data_gen_keys(Tname, al_cdr(al_cdr(F))),
                                                _Th1_1 = Acc,
                                                _Th2_1 = xa_mod_ac_inc(("typ:" ++ Tname), _Th1_1),
                                                _Th3_1 = xa_mod_put_exp_keys(Tname, Gkeys_1, _Th2_1),
                                                xa_mod_build_authcounts(Stbl, al_cdr(Forms), _Th3_1);
                                            false -> xa_mod_build_authcounts(Stbl, al_cdr(Forms), Acc)
                                        end;
                                        false -> case (Hn =:= "type") of
                                            true -> Hinfo_2 = xa_parse_type_hdr(al_nth(1, F), "Type error"),
                                            Tname_1 = al_nth(0, Hinfo_2),
                                            case (string_find(Tname_1, "/", 0) >= 0) of
                                                true -> xa_mod_build_authcounts(Stbl, al_cdr(Forms), xa_mod_ac_inc(("typ:" ++ Tname_1), Acc));
                                                false -> xa_mod_build_authcounts(Stbl, al_cdr(Forms), Acc)
                                            end;
                                            false -> xa_mod_build_authcounts(Stbl, al_cdr(Forms), Acc)
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_mod_build_authcounts(Stbl, al_cdr(Forms), Acc)
            end
    end.

%% Collects lowercase symbol names from a top-level import's `:only` list without throwing on malformed input.
xa_mod_imp_only_set(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> al_cons(true, Acc);
        false -> case ((is_list(Syms) andalso Syms =/= []) andalso
            is_atom(al_car(Syms)) andalso
            (not al_null(al_car(Syms)))) of
            true -> xa_mod_imp_only_set(al_cdr(Syms), xa_avl_put(string:lowercase(al_str(al_car(Syms))), true, Acc));
            false -> nil
        end
    end.

%% Parses top-level import options to detect unqualified imports (`:as` absent) and any `:only` filter without throwing.
xa_mod_imp_unqual_opts(Opts, Hasonly, Onlyset) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> [true, Hasonly, Onlyset];
        false -> case al_null(is_atom(al_car(Opts))) of
            true -> nil;
            false -> Ks = string:lowercase(al_str(al_car(Opts))),
            case (Ks =:= ":as") of
                true -> nil;
                false -> case (Ks =:= ":only") of
                    true -> case (al_truthy(Hasonly) orelse
                        al_null(al_pairp(al_cdr(Opts))) orelse
                        al_null(xa_proper_list_p(al_nth(1, Opts)))) of
                        true -> nil;
                        false ->
                            Os = xa_mod_imp_only_set(al_nth(1, Opts), nil),
                            case (Os =:= nil orelse Os =:= []) of
                                true -> nil;
                                false -> xa_mod_imp_unqual_opts(al_cdr(al_cdr(Opts)), true, al_cdr(Os))
                            end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Adds unqualified-imported exported type declarations from one module into `stbl` for top-level struct parsing.
xa_mod_imp_add_types(Ks, Expmap, Typmap, Hasonly, Onlyset, Stbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Stbl;
        false ->
            K = al_car(Ks),
            case ((not al_null(xa_sb_has_p(K, Expmap))) andalso
                ((Hasonly =:= nil orelse Hasonly =:= []) orelse (not al_null(xa_sb_has_p(K, Onlyset))))) of
                true ->
                    Thit = xa_avl_get(K, Typmap),
                    Ar = case (Thit =:= nil orelse Thit =:= []) of
                        true -> 0;
                        false -> al_cdr(Thit)
                    end,
                    xa_mod_imp_add_types(
                        al_cdr(Ks),
                        Expmap,
                        Typmap,
                        Hasonly,
                        Onlyset,
                        xa_avl_put(("__typ_decl:" ++ K), [true, Ar, nil], Stbl)
                    );
                false -> xa_mod_imp_add_types(al_cdr(Ks), Expmap, Typmap, Hasonly, Onlyset, Stbl)
            end
    end.

%% Extends `stbl` with exported type declarations brought into scope by an unqualified top-level `(import ...)`.
xa_mod_imp_types_step(Impform, Modmap, Stbl) ->
    case (al_null(xa_proper_list_p(Impform)) orelse
        al_null(al_pairp(al_cdr(Impform))) orelse
        al_null(is_atom(al_nth(1, Impform)))) of
        true -> Stbl;
        false ->
            Mhit = xa_avl_get(string:lowercase(al_str(al_nth(1, Impform))), Modmap),
            case (Mhit =:= nil orelse Mhit =:= []) of
                true -> Stbl;
                false ->
                    Opts = xa_mod_imp_unqual_opts(al_cdr(al_cdr(Impform)), nil, nil),
                    case (Opts =:= nil orelse Opts =:= []) of
                        true -> Stbl;
                        false ->
                            Mrec = al_cdr(Mhit),
                            Typmap = al_nth(2, Mrec),
                            xa_mod_imp_add_types(
                                xa_avl_keys_stk([Typmap], nil),
                                al_nth(0, Mrec),
                                Typmap,
                                al_nth(1, Opts),
                                al_nth(2, Opts),
                                Stbl
                            )
                    end
            end
    end.

%% Adds the names a top-level `struct`/`data`/`type`/`trait` declaration defines (type or trait name, constructor,
%% predicate, field accessors and updaters) to the top-level definition set, tracking unqualified imported types in
%% source order so single-field structs referencing imported types parse accurately before collision checks.
xa_mod_top_decl_defs(Forms, Modmap, Stbl, Defs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Defs;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "import") of
                        true -> xa_mod_top_decl_defs(al_cdr(Forms), Modmap, xa_mod_imp_types_step(F, Modmap, Stbl), Defs);
                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                            true -> Hinfo = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                            Sname = al_nth(0, Hinfo),
                            D0 = xa_avl_put(
                                Sname,
                                true,
                                xa_avl_put(("make-" ++ Sname), true, xa_avl_put((Sname ++ "-p"), true, Defs))
                            ),
                            D1 = case al_truthy(xa_proper_list_p(F)) of
                                true ->
                                    Fields = xa_mac_struct_fields_in_with(F, Stbl, xa_str_list_to_avl(al_nth(2, Hinfo), nil)),
                                    case al_truthy(xa_proper_list_p(Fields)) of
                                        true -> xa_mod_add_struct_defs(Sname, Fields, D0);
                                        false -> D0
                                    end;
                                false -> D0
                            end,
                            xa_mod_top_decl_defs(al_cdr(Forms), Modmap, Stbl, D1);
                            false -> case (Hn =:= "data") of
                                true -> Tname = al_nth(0, xa_parse_type_hdr(al_nth(1, F), "Data error")),
                                xa_mod_top_decl_defs(
                                    al_cdr(Forms),
                                    Modmap,
                                    Stbl,
                                    xa_avl_put(Tname, true, xa_avl_put((Tname ++ "-p"), true, Defs))
                                );
                                false -> case (Hn =:= "type") of
                                    true -> Tname_1 = al_nth(0, xa_parse_type_hdr(al_nth(1, F), "Type error")),
                                    xa_mod_top_decl_defs(al_cdr(Forms), Modmap, Stbl, xa_avl_put(Tname_1, true, Defs));
                                    false -> case ((Hn =:= "trait") andalso
                                        al_pairp(al_nth(1, F)) andalso
                                        is_atom(al_car(al_nth(1, F))) andalso
                                        (not al_null(al_car(al_nth(1, F))))) of
                                        true -> xa_mod_top_decl_defs(
                                            al_cdr(Forms),
                                            Modmap,
                                            Stbl,
                                            xa_avl_put(string:lowercase(al_str(al_car(al_nth(1, F)))), true, Defs)
                                        );
                                        false -> xa_mod_top_decl_defs(al_cdr(Forms), Modmap, Stbl, Defs)
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_mod_top_decl_defs(al_cdr(Forms), Modmap, Stbl, Defs)
            end
    end.

%% Checks whether `xs` is a proper list of non-empty strings (for validating `__xa_mod_meta` lists).
xa_mod_valid_str_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (is_list(al_car(Xs)) andalso (al_len(al_car(Xs)) > 0)) of
                true -> xa_mod_valid_str_list_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Checks whether `xs` is a proper list of `(name . arity)` pairs with non-empty string names and non-negative fixnum arities.
xa_mod_valid_typ_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> E = al_car(Xs),
            case ((is_list(E) andalso E =/= []) andalso
                is_list(al_car(E)) andalso
                (al_len(al_car(E)) > 0) andalso
                is_number(al_cdr(E)) andalso
                al_truthy(xa_fixnum_fits(al_cdr(E))) andalso
                (al_cdr(E) >= 0)) of
                true -> xa_mod_valid_typ_list_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Validates the shape and invariants of an `(__xa_mod_meta name exps typs nullaries macs)` XIF record.
xa_mod_valid_meta_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(M)) of
                true ->
                    case (xa_list_len(M) =:= 6) of
                        true ->
                            case is_atom(al_car(M)) of
                                true ->
                                    case (string:lowercase(al_str(al_car(M))) =:= "__xa_mod_meta") of
                                        true ->
                                            case is_list(al_nth(1, M)) of
                                                true ->
                                                    case al_truthy(xa_mod_valid_name_p(string:lowercase(al_nth(1, M)))) of
                                                        true ->
                                                            case al_truthy(xa_mod_valid_str_list_p(al_nth(2, M))) of
                                                                true ->
                                                                    case al_truthy(xa_mod_valid_typ_list_p(al_nth(3, M))) of
                                                                        true ->
                                                                            case al_truthy(xa_mod_valid_str_list_p(al_nth(4, M))) of
                                                                                true ->
                                                                                    xa_mod_valid_str_list_p(al_nth(5, M));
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

%% Inserts every lowercased string in `xs` into an AVL map bound to `val`.
xa_mod_avl_from_strs(Xs, Val, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_mod_avl_from_strs(al_cdr(Xs), Val, xa_avl_put(string:lowercase(al_car(Xs)), Val, Acc))
    end.

%% Inserts every `(name . arity)` entry in `xs` into a type-arity AVL map.
xa_mod_avl_from_typs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            E = al_car(Xs),
            xa_mod_avl_from_typs(al_cdr(Xs), xa_avl_put(string:lowercase(al_car(E)), al_cdr(E), Acc))
    end.

%% Extracts sibling `(__xa_mod_meta ...)` records from XIF metadata into an initial `modmap` for cross-unit imports.
xa_mod_ifm_mods(Ifm, Acc) ->
    case (Ifm =:= nil orelse Ifm =:= []) of
        true -> Acc;
        false ->
            M = al_car(Ifm),
            case ((is_list(M) andalso M =/= []) andalso
                is_atom(al_car(M)) andalso
                (string:lowercase(al_str(al_car(M))) =:= "__xa_mod_meta")) of
                true ->
                    case al_null(xa_mod_valid_meta_p(M)) of
                        true -> error("Module error: malformed __xa_mod_meta record");
                        false ->
                            Mnm = string:lowercase(al_nth(1, M)),
                            Expmap = xa_mod_avl_from_strs(al_nth(2, M), true, nil),
                            Typmap = xa_mod_avl_from_typs(al_nth(3, M), nil),
                            Adtset = xa_mod_avl_from_strs(al_nth(4, M), nullary, nil),
                            Macset = xa_mod_avl_from_strs(al_nth(5, M), true, nil),
                            Mrec = [Expmap, Expmap, Typmap, Adtset, Macset],
                            xa_mod_ifm_mods(al_cdr(Ifm), xa_avl_put(Mnm, Mrec, Acc))
                    end;
                false -> xa_mod_ifm_mods(al_cdr(Ifm), Acc)
            end
    end.

%% Seeds `mod-exptyps` (module -> exported type-arity AVL map) from pre-seeded sibling module interfaces.
xa_mod_seed_exptyps(Ks, Modmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Mrec = al_cdr(xa_avl_get(K, Modmap)),
            Expmap = al_nth(0, Mrec),
            Typmap = al_nth(2, Mrec),
            Exptyps = xa_mod_filter_exp_types(xa_avl_keys_stk([Typmap], nil), Typmap, Expmap, nil),
            xa_mod_seed_exptyps(al_cdr(Ks), Modmap, xa_avl_put(K, Exptyps, Acc))
    end.

%% Collects exported `(name . arity)` pairs from a module's `typmap` and `expmap`.
xa_mod_exported_typ_pairs(Ks, Typmap, Expmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            case (not al_null(xa_sb_has_p(K, Expmap))) of
                true ->
                    xa_mod_exported_typ_pairs(
                        al_cdr(Ks),
                        Typmap,
                        Expmap,
                        al_cons(al_cons(K, al_cdr(xa_avl_get(K, Typmap))), Acc)
                    );
                false -> xa_mod_exported_typ_pairs(al_cdr(Ks), Typmap, Expmap, Acc)
            end
    end.

%% Collects exported nullary ADT variant names from a module's `adtset` and `expmap`.
xa_mod_exported_nullaries(Ks, Adtset, Expmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            case ((not al_null(xa_sb_has_p(K, Expmap))) andalso al_truthy(xa_mod_is_nullary_adt_p(K, Adtset))) of
                true -> xa_mod_exported_nullaries(al_cdr(Ks), Adtset, Expmap, al_cons(K, Acc));
                false -> xa_mod_exported_nullaries(al_cdr(Ks), Adtset, Expmap, Acc)
            end
    end.

%% Collects exported `defmacro` names from a module's `macset` and `expmap`.
xa_mod_exported_macs(Ks, Expmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            case (not al_null(xa_sb_has_p(K, Expmap))) of
                true -> xa_mod_exported_macs(al_cdr(Ks), Expmap, al_cons(K, Acc));
                false -> xa_mod_exported_macs(al_cdr(Ks), Expmap, Acc)
            end
    end.

%% Serializes one module's collected interface `mrec` into an XIF `(__xa_mod_meta ...)` form.
xa_mod_mrec_to_meta(Mname, Mrec) ->
    Expmap = al_nth(0, Mrec),
    Typmap = al_nth(2, Mrec),
    Adtset = al_nth(3, Mrec),
    Macset = al_nth(4, Mrec),
    Exps = xa_avl_keys_stk([Expmap], nil),
    Typs = xa_mod_exported_typ_pairs(xa_avl_keys_stk([Typmap], nil), Typmap, Expmap, nil),
    Nullaries = xa_mod_exported_nullaries(xa_avl_keys_stk([Adtset], nil), Adtset, Expmap, nil),
    Macs = xa_mod_exported_macs(xa_avl_keys_stk([Macset], nil), Expmap, nil),
    ['__xa_mod_meta', Mname, Exps, Typs, Nullaries, Macs].

%% Extracts `(__xa_mod_meta ...)` forms and local module names for all `(module ...)` blocks declared in `forms`.
xa_mod_extract_metas_loop(Forms, Modmap, Macc, Nacc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(lists:reverse(Macc), lists:reverse(Nacc));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F))) of
                true ->
                    Mname = string:lowercase(al_str(al_nth(1, F))),
                    Mhit = xa_avl_get(Mname, Modmap),
                    case (Mhit =:= nil orelse Mhit =:= []) of
                        true -> xa_mod_extract_metas_loop(al_cdr(Forms), Modmap, Macc, Nacc);
                        false ->
                            xa_mod_extract_metas_loop(
                                al_cdr(Forms),
                                Modmap,
                                al_cons(xa_mod_mrec_to_meta(Mname, al_cdr(Mhit)), Macc),
                                al_cons(Mname, Nacc)
                            )
                    end;
                false -> xa_mod_extract_metas_loop(al_cdr(Forms), Modmap, Macc, Nacc)
            end
    end.

%% Computes `(mod-metas . privmap)` for all `(module ...)` blocks declared in a compilation unit, seeded by sibling `ifm`.
xa_mod_unit_iface(Forms, Ifm) ->
    OuterTypes = xa_mod_ifm_types(Ifm, nil),
    SeedMods = xa_mod_ifm_mods(Ifm, nil),
    GlobalTypes = xa_mod_prescan_types(Forms, OuterTypes),
    GlobalDecls = xa_mod_put_tdecls(xa_avl_keys_stk([GlobalTypes], nil), GlobalTypes, nil),
    ModExptyps = xa_mod_prescan_mod_exptyps(
        Forms,
        xa_mod_seed_exptyps(xa_avl_keys_stk([SeedMods], nil), SeedMods, nil)
    ),
    Col = xa_mod_collect_loop(Forms, SeedMods, nil, nil, nil, GlobalDecls, ModExptyps),
    Modmap = al_nth(0, Col),
    Ex = xa_mod_extract_metas_loop(Forms, Modmap, nil, nil),
    Privmap = xa_mod_build_privmap_loop(al_cdr(Ex), Modmap, nil),
    al_cons(al_car(Ex), Privmap).

%% Rewrites generated `defun`/`def` forms that `xa-mod-priv-hit` finds private in `privmap` to `defun-local` so private
%% module struct/data helpers, impl helpers of private traits and specializations of private generics stay unexported.
xa_mod_localize_priv_defs(Forms, Privmap, Acc) ->
    case (Privmap =:= nil orelse Privmap =:= []) of
        true -> Forms;
        false -> case (Forms =:= nil orelse Forms =:= []) of
            true -> lists:reverse(Acc);
            false -> F = al_car(Forms),
            Nf = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                al_truthy(begin
                    Hn = string:lowercase(al_str(al_car(F))),
                    ((Hn =:= "defun") orelse (Hn =:= "def"))
                end)) of
                true ->
                    Fn0 = xa_def_hdr_name(al_nth(1, F)),
                    case ((not (Fn0 =:= nil orelse Fn0 =:= [])) andalso
                        (not al_null(xa_mod_priv_hit(string:lowercase(al_str(Fn0)), Privmap)))) of
                        true -> al_cons('defun-local', al_cdr(F));
                        false -> F
                    end;
                false -> F
            end,
            xa_mod_localize_priv_defs(al_cdr(Forms), Privmap, al_cons(Nf, Acc))
        end
    end.

%% Filters a list of generated `defun` forms to only those `xa-mod-priv-hit` does not find module-private in
%% `privmap` (impl helpers of private traits and specializations of private generics included), returning
%% `(pub-defs . pub-name-set)`.
xa_mod_filter_pub_defs(Defs, Privmap, Dacc, Nset) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(lists:reverse(Dacc), Nset);
        false ->
            F = al_car(Defs),
            Fn0 = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F))) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            Low = case (Fn0 =:= nil orelse Fn0 =:= []) of
                true -> "";
                false -> string:lowercase(al_str(Fn0))
            end,
            case ((not (Privmap =:= nil orelse Privmap =:= [])) andalso
                (not (Fn0 =:= nil orelse Fn0 =:= [])) andalso
                (not al_null(xa_mod_priv_hit(Low, Privmap)))) of
                true -> xa_mod_filter_pub_defs(al_cdr(Defs), Privmap, Dacc, Nset);
                false ->
                    xa_mod_filter_pub_defs(
                        al_cdr(Defs),
                        Privmap,
                        al_cons(F, Dacc),
                        case (Fn0 =:= nil orelse Fn0 =:= []) of
                            true -> Nset;
                            false -> xa_avl_put(Low, true, Nset)
                        end
                    )
            end
    end.

%% Checks whether any public generated function name in `ks` has prefix `pfx` (`"<struct>-"`).
xa_mod_any_key_prefix_p(Ks, Pfx, Plen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case ((al_len(al_car(Ks)) >= Plen) andalso (al_sub(al_car(Ks), 0, Plen) =:= Pfx)) of
            true -> true;
            false -> xa_mod_any_key_prefix_p(al_cdr(Ks), Pfx, Plen)
        end
    end.

%% Checks whether any variant constructor, predicate, or field accessor of a `data` meta is publicly exported in `pub-set`.
xa_mod_any_vmeta_pub_p(Vmeta, PubSet, PubKeys) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> nil;
        false ->
            Vname = string:lowercase(al_car(al_car(Vmeta))),
            Vpfx = (Vname ++ "-"),
            case ((not al_null(xa_sb_has_p(Vname, PubSet))) orelse
                (not al_null(xa_sb_has_p((Vname ++ "-p"), PubSet))) orelse
                al_truthy(xa_mod_any_key_prefix_p(PubKeys, Vpfx, al_len(Vpfx)))) of
                true -> true;
                false -> xa_mod_any_vmeta_pub_p(al_cdr(Vmeta), PubSet, PubKeys)
            end
    end.

%% Filters XIF1 metas to omit completely private module types unless referenced in an exported function's signature (`sig-types`),
%% keeping `(__xa_data_base name base)` reservations for private `data` ADTs so whole-program tag-base allocation never collides.
xa_mod_filter_pub_metas(Metas, Privmap, PubSet, PubKeys, SigTypes, Acc) ->
    case (Privmap =:= nil orelse Privmap =:= []) of
        true -> Metas;
        false -> case (Metas =:= nil orelse Metas =:= []) of
            true -> lists:reverse(Acc);
            false -> M = al_car(Metas),
            Mh = case ((is_list(M) andalso M =/= []) andalso is_atom(al_car(M))) of
                true -> string:lowercase(al_str(al_car(M)));
                false -> ""
            end,
            Nm = case ((is_list(M) andalso M =/= []) andalso al_pairp(al_cdr(M)) andalso is_list(al_nth(1, M))) of
                true -> string:lowercase(al_nth(1, M));
                false -> ""
            end,
            InSig = ((not (SigTypes =:= nil orelse SigTypes =:= [])) andalso
                (not al_null(xa_sb_has_p(Nm, SigTypes)))),
            Keep = case (Mh =:= "__xa_type_meta") of
                true -> case al_null(xa_sb_has_p(Nm, Privmap)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        InSig
                end;
                false -> case al_truthy(xa_str_in(Mh, "__xa_struct_meta", "__xa_newtype_meta")) of
                    true -> case (al_null(xa_sb_has_p(Nm, Privmap)) orelse al_truthy(InSig)) of
                        true -> true;
                        false ->
                            Mp = xa_split_mod_prefix(Nm),
                            Mk = (al_car(Mp) ++ ("make-" ++ al_cdr(Mp))),
                            Spfx = (Nm ++ "-"),
                            case (not al_null(xa_sb_has_p(Mk, PubSet))) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (not al_null(xa_sb_has_p((Nm ++ "-p"), PubSet))) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            xa_mod_any_key_prefix_p(PubKeys, Spfx, al_len(Spfx))
                                    end
                            end
                    end;
                    false -> case (Mh =:= "__xa_data_meta") of
                        true -> case (al_null(xa_sb_has_p(Nm, Privmap)) orelse al_truthy(InSig)) of
                            true -> true;
                            false ->
                                case (not al_null(xa_sb_has_p((Nm ++ "-p"), PubSet))) of
                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                    _ ->
                                        case al_pairp(al_cdr(al_cdr(al_cdr(M)))) of
                                            true ->
                                                xa_mod_any_vmeta_pub_p(al_nth(3, M), PubSet, PubKeys);
                                            false -> nil
                                        end
                                end
                        end;
                        false -> true
                    end
                end
            end,
            Acc1 = case al_truthy(Keep) of
                true -> al_cons(M, Acc);
                false -> case ((Mh =:= "__xa_data_meta") andalso al_pairp(al_cdr(al_cdr(M)))) of
                    true -> al_cons(['__xa_data_base', Nm, al_nth(2, M)], Acc);
                    false -> Acc
                end
            end,
            xa_mod_filter_pub_metas(al_cdr(Metas), Privmap, PubSet, PubKeys, SigTypes, Acc1)
        end
    end.

%% Collects XIF type names for field parsing without treating them as local module members.
xa_mod_ifm_types(Ifm, Acc) ->
    case (Ifm =:= nil orelse Ifm =:= []) of
        true -> Acc;
        false ->
            M = al_car(Ifm),
            Hn = case ((is_list(M) andalso M =/= []) andalso is_atom(al_car(M))) of
                true -> al_car(M);
                false -> nil
            end,
            case ((Hn =:= nil orelse Hn =:= []) orelse (Hn =:= '__xa_mod_meta') orelse (Hn =:= '__xa_data_base')) of
                true -> xa_mod_ifm_types(al_cdr(Ifm), Acc);
                false ->
                    Nm = string:lowercase(al_nth(1, M)),
                    Arity = case ((Hn =:= '__xa_type_meta') orelse (Hn =:= '__xa_newtype_meta')) of
                        true -> al_nth(2, M);
                        false -> case (al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(M))))) andalso is_number(al_nth(4, M))) of
                            true -> al_nth(4, M);
                            false -> 0
                        end
                    end,
                    xa_mod_ifm_types(al_cdr(Ifm), xa_avl_put(Nm, Arity, Acc))
            end
    end.

%% Module-system expander returning `(expanded-forms . top-unqual)` with optional sibling metadata and trait checks.
xa_expand_modules_if_ext(Forms, Ifm) ->
    xa_expand_modules_with_mods_ext(
        Forms,
        xa_mod_ifm_types(Ifm, nil),
        xa_mod_ifm_mods(Ifm, nil),
        Ifm,
        nil
    ).

%% Module-system expander with optional sibling type and module metadata and Phase-1 XIF partial-discovery flag.
xa_expand_modules_if_opt(Forms, Ifm, Partial) ->
    al_car(xa_expand_modules_with_mods_ext(
    Forms,
    xa_mod_ifm_types(Ifm, nil),
    xa_mod_ifm_mods(Ifm, nil),
    Ifm,
    Partial
)).

%% Module-system expander with optional sibling type and module metadata for XAO builds.
xa_expand_modules_if(Forms, Ifm) ->
    xa_expand_modules_if_opt(Forms, Ifm, nil).

%% Flatten modules with outer types and pre-seeded sibling interfaces, rejecting unqualified imports (and module-body
%% bindings, `xa-mod-chk-scope-traits`) that collide with trait methods in `forms` or `tr-ifm`; returns
%% `(expanded-forms . top-unqual)` for macro-wave and XAO checks.
xa_expand_modules_with_mods_ext(Forms, OuterTypes, SeedMods, TrIfm, Partial) ->
    GlobalTypes = xa_mod_prescan_types(Forms, OuterTypes),
    GlobalDecls = xa_mod_put_tdecls(xa_avl_keys_stk([GlobalTypes], nil), GlobalTypes, nil),
    SeedExptyps = case (SeedMods =:= nil orelse SeedMods =:= []) of
        true -> nil;
        false -> xa_mod_seed_exptyps(xa_avl_keys_stk([SeedMods], nil), SeedMods, nil)
    end,
    ModExptyps = xa_mod_prescan_mod_exptyps(Forms, SeedExptyps),
    Col = xa_mod_collect_loop(Forms, SeedMods, nil, nil, nil, GlobalDecls, ModExptyps),
    Modmap = al_nth(0, Col),
    Toptypes = al_nth(2, Col),
    Topadt = al_nth(3, Col),
    Topdefs = xa_mod_top_decl_defs(Forms, Modmap, GlobalDecls, al_nth(1, Col)),
    Topmfl = case (Modmap =:= nil orelse Modmap =:= []) of
        true -> [nil];
        false -> xa_mfl_module(Forms)
    end,
    Env0 = [
        nil,
        Topdefs,
        Toptypes,
        Topadt,
        nil,
        nil,
        Modmap,
        nil,
        al_cdr(Topmfl),
        al_car(Topmfl),
        nil,
        nil,
        Toptypes,
        Topadt
    ],
    Rwp = xa_mod_rw_top_list_u(GlobalDecls, Partial, Forms, Env0, nil, nil),
    Rws = al_car(Rwp),
    TopUnqual = al_cdr(Rwp),
    _Tic = xa_tr_chk_unqual_imports(Forms, TrIfm, TopUnqual),
    _Msc = xa_mod_chk_scope_traits(Forms, TrIfm, Modmap),
    Out = case (Modmap =:= nil orelse Modmap =:= []) of
        true -> Rws;
        false ->
            Privmap = xa_mod_build_privmap_loop(xa_avl_keys_stk([Modmap], nil), Modmap, nil),
            Authcounts = xa_mod_build_authcounts(GlobalDecls, Rws, nil),
            al_cons(['__xa_mod_priv_meta', Privmap, Authcounts], Rws)
    end,
    al_cons(Out, TopUnqual).

%% Flatten modules with outer types and pre-seeded sibling module interfaces available; `partial` defers unknown
%% sibling imports and local/import collisions only during isolated Phase-1 XIF discovery before sibling metas arrive.
xa_expand_modules_with_mods_opt(Forms, OuterTypes, SeedMods, Partial) ->
    al_car(xa_expand_modules_with_mods_ext(Forms, OuterTypes, SeedMods, nil, Partial)).

%% Standalone module expansion has no sibling XIF metadata.
xa_expand_modules(Forms) ->
    xa_expand_modules_if(Forms, nil).

%% Pushes parameter refinement predicates onto a worklist for nested-module or privacy validation (a non-list or dotted
%% parameter list stops the walk, leaving its diagnostic to the frontend shape check).
xa_mod_push_param_preds(Ps, Stk) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false ->
            P = al_car(Ps),
            Ns = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                true -> al_cons(al_nth(2, P), Stk);
                false -> Stk
            end,
            xa_mod_push_param_preds(al_cdr(Ps), Ns)
    end.

%% Pushes `case`/`match`/`recv-match` clause bodies onto a validation stack while skipping keys/patterns.
xa_mod_push_clause_bodies(Cls, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            Ns = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_rev_prepend(al_cdr(Cl), xa_rev_prepend(xa_mpat_dflt_exprs(al_car(Cl)), Stk));
                false -> Stk
            end,
            xa_mod_push_clause_bodies(al_cdr(Cls), Ns)
    end.

%% Pushes all elements (including improper tails) of a list onto a module-validation stack.
xa_mod_push_any(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_mod_push_any(al_cdr(Xs), al_cons(al_car(Xs), Stk));
            false -> al_cons(Xs, Stk)
        end
    end.

%% Pushes only compound `pairp` elements of a list onto a module-validation stack, skipping atoms inline.
xa_mod_push_pairs(Xs, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            El = al_car(Xs),
            xa_mod_push_pairs(
                al_cdr(Xs),
                case (is_list(El) andalso El =/= []) of
                    true -> al_cons(El, Stk);
                    false -> Stk
                end
            );
        false -> Stk
    end.

%% Case-folded fallback step of `xa-mod-chk-expr-loop` for heads containing uppercase letters or internal `__xa_` prefixes.
xa_mod_chk_expr_slow(Hn, Args, Rem) ->
    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
        true -> xa_mod_chk_expr_loop(Rem);
        false -> case (Hn =:= "quasiquote") of
            true -> xa_mod_chk_expr_loop(
                xa_chk_push_qq_unq_raw(
                    case (is_list(Args) andalso Args =/= []) of
                        true -> [al_cons(al_car(Args), 0)];
                        false -> nil
                    end,
                    Rem
                )
            );
            false -> case (Hn =:= "defmacro") of
                true -> Mbody = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                    true -> al_cdr(al_cdr(Args));
                    false -> nil
                end,
                xa_mod_chk_expr_loop(xa_mod_push_pairs(Mbody, Rem));
                false -> case (Hn =:= "module") of
                    true -> error("Module error: module must be at top level");
                    false -> case (Hn =:= "import") of
                        true -> error("Module error: (import ...) is only allowed at top level or inside (module ...)");
                        false -> case ((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true -> xa_mod_chk_expr_loop(xa_mod_push_param_preds(al_nth(1, Args), xa_mod_push_pairs(al_cdr(al_cdr(Args)), Rem)));
                                false -> xa_mod_chk_expr_loop(xa_mod_push_pairs(Args, Rem))
                            end;
                            false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) of
                                true -> xa_mod_chk_expr_loop(Rem);
                                false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                    true -> case (is_list(Args) andalso Args =/= []) of
                                        true -> xa_mod_chk_expr_loop(xa_mod_push_pairs(al_cdr(Args), xa_push_mc_rhss_safe(al_car(Args), Rem)));
                                        false -> xa_mod_chk_expr_loop(Rem)
                                    end;
                                    false -> case (Hn =:= "lambda") of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true -> xa_mod_chk_expr_loop(xa_mod_push_pairs(al_nth(4, xa_parse_lambda_hdr(Args)), Rem));
                                            false -> xa_mod_chk_expr_loop(Rem)
                                        end;
                                        false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                true -> xa_mod_chk_expr_loop(al_cons(al_nth(1, Args), xa_mod_push_pairs(al_cdr(al_cdr(Args)), Rem)));
                                                false -> xa_mod_chk_expr_loop(xa_mod_push_pairs(Args, Rem))
                                            end;
                                            false -> case (Hn =:= "__xa_setq") of
                                                true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                    true -> xa_mod_chk_expr_loop(al_cons(al_nth(1, Args), Rem));
                                                    false -> xa_mod_chk_expr_loop(Rem)
                                                end;
                                                false -> case ((Hn =:= "match") orelse (Hn =:= "case")) of
                                                    true -> case (is_list(Args) andalso Args =/= []) of
                                                        true -> xa_mod_chk_expr_loop(al_cons(al_car(Args), xa_mod_push_clause_bodies(al_cdr(Args), Rem)));
                                                        false -> xa_mod_chk_expr_loop(Rem)
                                                    end;
                                                    false -> case (Hn =:= "recv-match") of
                                                        true -> xa_mod_chk_expr_loop(xa_mod_push_clause_bodies(Args, Rem));
                                                        false -> xa_mod_chk_expr_loop(xa_mod_push_pairs(Args, Rem))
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

%% Explicit-stack check ensuring `(module ...)` and `(import ...)` never appear nested inside expressions or
%% definitions.
xa_mod_chk_expr_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_mod_chk_expr_loop(Rem);
                false ->
                    Hd = al_car(E),
                    Args = al_cdr(E),
                    case al_null(is_atom(Hd)) of
                        true -> xa_mod_chk_expr_loop(xa_mod_push_pairs(E, Rem));
                        false ->
                            case Hd of
                                quote -> xa_mod_chk_expr_loop(Rem);
                                quasiquote -> xa_mod_chk_expr_loop(
                                    xa_chk_push_qq_unq_raw(
                                        case (is_list(Args) andalso Args =/= []) of
                                            true -> [al_cons(al_car(Args), 0)];
                                            false -> nil
                                        end,
                                        Rem
                                    )
                                );
                                defmacro -> Mbody = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                    true -> al_cdr(al_cdr(Args));
                                    false -> nil
                                end,
                                xa_mod_chk_expr_loop(xa_mod_push_pairs(Mbody, Rem));
                                module -> error("Module error: module must be at top level");
                                import -> error("Module error: (import ...) is only allowed at top level or inside (module ...)");
                                AlCase_1 when AlCase_1 =:= defun; AlCase_1 =:= 'defun-local'; AlCase_1 =:= def; AlCase_1 =:= 'def-' -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                    true -> xa_mod_chk_expr_loop(xa_mod_push_param_preds(al_nth(1, Args), xa_mod_push_pairs(al_cdr(al_cdr(Args)), Rem)));
                                    false -> xa_mod_chk_expr_loop(xa_mod_push_pairs(Args, Rem))
                                end;
                                AlCase_2 when AlCase_2 =:= struct; AlCase_2 =:= defstruct; AlCase_2 =:= data; AlCase_2 =:= type -> xa_mod_chk_expr_loop(Rem);
                                AlCase_3 when AlCase_3 =:= 'let'; AlCase_3 =:= 'let*'; AlCase_3 =:= 'par-let' -> case (is_list(Args) andalso Args =/= []) of
                                    true -> xa_mod_chk_expr_loop(xa_mod_push_pairs(al_cdr(Args), xa_push_mc_rhss_safe(al_car(Args), Rem)));
                                    false -> xa_mod_chk_expr_loop(Rem)
                                end;
                                lambda -> case (is_list(Args) andalso Args =/= []) of
                                    true -> xa_mod_chk_expr_loop(xa_mod_push_pairs(al_nth(4, xa_parse_lambda_hdr(Args)), Rem));
                                    false -> xa_mod_chk_expr_loop(Rem)
                                end;
                                AlCase_4 when AlCase_4 =:= 'mv-let'; AlCase_4 =:= bind -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                    true -> xa_mod_chk_expr_loop(al_cons(al_nth(1, Args), xa_mod_push_pairs(al_cdr(al_cdr(Args)), Rem)));
                                    false -> xa_mod_chk_expr_loop(xa_mod_push_pairs(Args, Rem))
                                end;
                                AlCase_5 when AlCase_5 =:= match; AlCase_5 =:= 'case' -> case (is_list(Args) andalso Args =/= []) of
                                    true -> xa_mod_chk_expr_loop(al_cons(al_car(Args), xa_mod_push_clause_bodies(al_cdr(Args), Rem)));
                                    false -> xa_mod_chk_expr_loop(Rem)
                                end;
                                'recv-match' -> xa_mod_chk_expr_loop(xa_mod_push_clause_bodies(Args, Rem));
                                _ -> Raw = al_str(Hd),
                                N = al_len(Raw),
                                case ((N > 0) andalso (not (al_at(Raw, 0) =:= 95)) andalso al_null(xa_str_has_upper_p(Raw, 0, N))) of
                                    true -> xa_mod_chk_expr_loop(xa_mod_push_pairs(Args, Rem));
                                    false -> xa_mod_chk_expr_slow(string:lowercase(Raw), Args, Rem)
                                end
                            end
                    end
            end
    end.

%% Pushes non-`import` forms of a top-level `module` body onto the nested-module/import check stack.
xa_mod_chk_modbody(Body, Stk) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Stk;
        false ->
            F = al_car(Body),
            Ns = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "import")) of
                true -> Stk;
                false -> al_cons(F, Stk)
            end,
            xa_mod_chk_modbody(al_cdr(Body), Ns)
    end.

%% Pushes top-level forms (unwrapping top-level `module` bodies and allowing top-level `import`) for nesting validation.
xa_mod_chk_top_push(Forms, Stk) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Stk;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> xa_mod_chk_top_push(al_cdr(Forms), xa_mod_chk_modbody(al_cdr(al_cdr(F)), Stk));
                        false -> case (Hn =:= "import") of
                            true -> xa_mod_chk_top_push(al_cdr(Forms), Stk);
                            false -> xa_mod_chk_top_push(al_cdr(Forms), al_cons(F, Stk))
                        end
                    end;
                false -> xa_mod_chk_top_push(al_cdr(Forms), al_cons(F, Stk))
            end
    end.

%% Preflight gate rejecting misplaced `(module ...)` or `(import ...)` forms anywhere outside top level.
xa_mod_chk_nested_modimp(Forms) ->
    xa_mod_chk_expr_loop(xa_mod_chk_top_push(Forms, nil)).

%% Extracts the owning module name before the final `/` of a qualified function name (or nil if top-level).
xa_mod_priv_of_fn(Fnm) ->
    Low = string:lowercase(Fnm),
    Sl = xa_mod_last_slash(Low, 0, -1),
    case (Sl < 0) of
        true -> nil;
        false -> al_sub(Low, 0, Sl)
    end.

%% Walks quoted/quasiquoted data to ensure macro expansions cannot smuggle private `mod/sym` references across modules.
xa_mod_chk_priv_quote(Stk, Privmap, Ownmod) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Stk0 = case (is_list(Stk) andalso Stk =/= []) of
                true -> Stk;
                false -> [Stk]
            end,
            Q = al_car(Stk0),
            Rem = al_cdr(Stk0),
            case is_atom(Q) of
                true -> _Ok = xa_mod_priv_fail(string:lowercase(al_str(Q)), Privmap, Ownmod),
                xa_mod_chk_priv_quote(Rem, Privmap, Ownmod);
                false -> case (is_list(Q) andalso Q =/= []) of
                    true -> xa_mod_chk_priv_quote([al_car(Q) | al_cons(al_cdr(Q), Rem)], Privmap, Ownmod);
                    false -> xa_mod_chk_priv_quote(Rem, Privmap, Ownmod)
                end
            end
    end.

%% Collects type expressions from typed `(var Type ...)` parameter or `bind`/`mv-let` binder entries.
xa_mod_push_param_types(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            xa_mod_push_param_types(
                al_cdr(Ps),
                case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> al_cons(al_nth(1, P), Acc);
                    false -> Acc
                end
            )
    end.

%% Collects type expressions from typed `((var Type) init)` bindings in `let`/`let*`/`par-let`.
xa_mod_push_let_lhs_types(Bnds, Acc) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Bnds),
            xa_mod_push_let_lhs_types(
                al_cdr(Bnds),
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B)) andalso al_pairp(al_cdr(al_car(B)))) of
                    true -> al_cons(al_nth(1, al_car(B)), Acc);
                    false -> Acc
                end
            )
    end.

%% Explicit-stack post-expansion privacy enforcer ensuring no code outside a module references its non-exported symbols
%% (checking inline `let`/`lambda`/`bind` type annotations too when `chk-types-p` is non-nil; a dotted tail such as an
%% improper field spec is walked as one more element, leaving its diagnostic to the validators).
xa_mod_chk_priv_loop_ex(Stk, Privmap, Ownmod, ChkTypesP) ->
    case ((Privmap =:= nil orelse Privmap =:= []) orelse (Stk =:= nil orelse Stk =:= [])) of
        true -> true;
        false ->
            Stk0 = case (is_list(Stk) andalso Stk =/= []) of
                true -> Stk;
                false -> [Stk]
            end,
            E = al_car(Stk0),
            Rem = al_cdr(Stk0),
            case is_atom(E) of
                true -> _Ok = xa_mod_priv_fail(string:lowercase(al_str(E)), Privmap, Ownmod),
                xa_mod_chk_priv_loop_ex(Rem, Privmap, Ownmod, ChkTypesP);
                false -> case al_null((is_list(E) andalso E =/= [])) of
                    true -> xa_mod_chk_priv_loop_ex(Rem, Privmap, Ownmod, ChkTypesP);
                    false -> Hd = al_car(E),
                    Args = al_cdr(E),
                    case is_atom(Hd) of
                        true ->
                            Hn = string:lowercase(al_str(Hd)),
                            case ((Hn =:= "__xa_vec_lit") orelse (Hn =:= "quote") orelse (Hn =:= "quasiquote")) of
                                true -> _Qok = xa_mod_chk_priv_quote(Args, Privmap, Ownmod),
                                xa_mod_chk_priv_loop_ex(Rem, Privmap, Ownmod, ChkTypesP);
                                false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                    true -> _Tok = case (al_truthy(ChkTypesP) andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> xa_mod_chk_priv_quote(xa_mod_push_let_lhs_types(al_car(Args), nil), Privmap, Ownmod);
                                        false -> true
                                    end,
                                    xa_mod_chk_priv_loop_ex(
                                        xa_rev_prepend_safe(al_cdr(Args), xa_push_mc_rhss_safe(al_car(Args), Rem)),
                                        Privmap,
                                        Ownmod,
                                        ChkTypesP
                                    );
                                    false -> case (Hn =:= "lambda") of
                                        true -> Lh = xa_parse_lambda_hdr(Args),
                                        _Tok_1 = case al_truthy(ChkTypesP) of
                                            true ->
                                                Ts0 = xa_mod_push_param_types(al_nth(0, Lh), nil),
                                                Ts1 = case al_truthy(al_nth(2, Lh)) of
                                                    true -> al_cons(al_nth(3, Lh), Ts0);
                                                    false -> Ts0
                                                end,
                                                xa_mod_chk_priv_quote(Ts1, Privmap, Ownmod);
                                            false -> true
                                        end,
                                        xa_mod_chk_priv_loop_ex(xa_rev_prepend_safe(al_nth(4, Lh), Rem), Privmap, Ownmod, ChkTypesP);
                                        false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                            true -> _Tok_2 = case (al_truthy(ChkTypesP) andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> xa_mod_chk_priv_quote(xa_mod_push_param_types(al_car(Args), nil), Privmap, Ownmod);
                                                false -> true
                                            end,
                                            xa_mod_chk_priv_loop_ex(
                                                al_cons(al_nth(1, Args), xa_rev_prepend_safe(al_cdr(al_cdr(Args)), Rem)),
                                                Privmap,
                                                Ownmod,
                                                ChkTypesP
                                            );
                                            false -> case (Hn =:= "case") of
                                                true -> xa_mod_chk_priv_loop_ex(
                                                    al_cons(al_car(Args), xa_mod_push_clause_bodies(al_cdr(Args), Rem)),
                                                    Privmap,
                                                    Ownmod,
                                                    ChkTypesP
                                                );
                                                false -> case (Hn =:= "__xa_setq") of
                                                    true -> xa_mod_chk_priv_loop_ex([al_car(Args) | al_cons(al_nth(1, Args), Rem)], Privmap, Ownmod, ChkTypesP);
                                                    false -> case (Hn =:= "__xa_uniq") of
                                                        true -> xa_mod_chk_priv_uniq(Args, Rem, Privmap, Ownmod, ChkTypesP);
                                                        false -> xa_mod_chk_priv_loop_ex(al_cons(Hd, xa_rev_prepend_safe(Args, Rem)), Privmap, Ownmod, ChkTypesP)
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end;
                        false -> xa_mod_chk_priv_loop_ex(al_cons(Hd, xa_rev_prepend_safe(Args, Rem)), Privmap, Ownmod, ChkTypesP)
                    end
                end
            end
    end.

%% Rejects top-level `(export ...)` declarations that try to re-export a private module-qualified symbol (impl helpers
%% and specializations included, through `xa-mod-priv-hit`).
xa_mod_chk_export_priv(Syms, Privmap) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> true;
        false ->
            S = al_car(Syms),
            _Ok = case is_atom(S) of
                true ->
                    Low = string:lowercase(al_str(S)),
                    case (not al_null(xa_mod_priv_hit(Low, Privmap))) of
                        true -> error(("Module error: cannot export private module symbol " ++ al_str(S)));
                        false -> true
                    end;
                false -> true
            end,
            xa_mod_chk_export_priv(al_cdr(Syms), Privmap)
    end.

%% Enforces module privacy across a `defun`'s parameter types/predicates, return type/refinement, and body under `ownmod`.
xa_mod_chk_defun_priv_in_ex(F, Privmap, Ownmod, ChkTypesP) ->
    Fntps = case al_pairp(al_nth(1, F)) of
        true -> xa_str_list_to_avl(al_nth(2, xa_parse_fn_hdr(al_nth(1, F), "Function error")), nil);
        false -> nil
    end,
    S0 = xa_mod_push_param_preds(al_nth(2, F), nil),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
    Sp = case al_truthy(al_car(Sig)) of
        true -> xa_split_ret_refinement_tp(al_nth(1, Sig), nil, nil, Fntps);
        false -> [nil]
    end,
    _Tok = case al_truthy(ChkTypesP) of
        true ->
            Ts0 = xa_mod_push_param_types(al_nth(2, F), nil),
            Ts1 = case (al_truthy(al_car(Sig)) andalso (not al_null(al_car(Sp)))) of
                true -> al_cons(al_car(Sp), Ts0);
                false -> Ts0
            end,
            xa_mod_chk_priv_quote(Ts1, Privmap, Ownmod);
        false -> true
    end,
    S1 = case (not al_null(al_cdr(Sp))) of
        true -> al_cons(al_cdr(Sp), S0);
        false -> S0
    end,
    S2 = xa_rev_prepend_safe(al_nth(4, Sig), S1),
    xa_mod_chk_priv_loop_ex(S2, Privmap, Ownmod, ChkTypesP).

%% Scans expanded forms for `__xa_mod_priv_meta` and `__xa_mod_top` markers to recover `privmap` and `authcounts`.
xa_mod_find_privmeta(Forms, Hasmeta, Privmap, Hasauth, Authcounts) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [Hasmeta, Privmap, Hasauth, Authcounts];
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "__xa_mod_priv_meta") of
                        true -> Npm = case (Privmap =:= nil orelse Privmap =:= []) of
                            true -> al_nth(1, F);
                            false -> Privmap
                        end,
                        Nha = case Hasauth of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                al_pairp(al_cdr(al_cdr(F)))
                        end,
                        Nac = case ((Authcounts =:= nil orelse Authcounts =:= []) andalso al_pairp(al_cdr(al_cdr(F)))) of
                            true -> al_nth(2, F);
                            false -> Authcounts
                        end,
                        xa_mod_find_privmeta(al_cdr(Forms), true, Npm, Nha, Nac);
                        false -> case (Hn =:= "__xa_mod_top") of
                            true -> xa_mod_find_privmeta(al_cdr(Forms), true, Privmap, Hasauth, Authcounts);
                            false -> xa_mod_find_privmeta(al_cdr(Forms), Hasmeta, Privmap, Hasauth, Authcounts)
                        end
                    end;
                false -> xa_mod_find_privmeta(al_cdr(Forms), Hasmeta, Privmap, Hasauth, Authcounts)
            end
    end.

%% Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
%% definition or type name, the variant and field names a declaration derives definitions from
%% (`xa-mod-chk-mtop-members`), and every name a trait, impl or `extern-c` binds (module flattening leaves its own
%% trait and impl declarations unwrapped, so a wrapped one is macro output).
xa_mod_chk_mtop_inner_def(Inner) ->
    case ((is_list(Inner) andalso Inner =/= []) andalso
        is_atom(al_car(Inner)) andalso
        al_pairp(al_cdr(Inner))) of
        true ->
            Hn = string:lowercase(al_str(al_car(Inner))),
            case ((Hn =:= "defun") orelse
                (Hn =:= "defun-local") orelse
                (Hn =:= "def") orelse
                (Hn =:= "def-") orelse
                (Hn =:= "defmacro")) of
                true -> Fn0 = xa_def_hdr_name(al_nth(1, Inner)),
                case (not (Fn0 =:= nil orelse Fn0 =:= [])) of
                    true -> xa_mod_check_no_slash_sym(Fn0, Hn);
                    false -> true
                end;
                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) of
                    true -> Hinfo = xa_parse_type_hdr(
                        al_nth(1, Inner),
                        case (Hn =:= "data") of
                            true -> "Data error";
                            false -> case (Hn =:= "type") of
                                true -> "Type error";
                                false -> "Struct error"
                            end
                        end
                    ),
                    Tname = al_nth(0, Hinfo),
                    case (string_find(Tname, "/", 0) >= 0) of
                        true -> error(("Module error: identifier cannot contain '/': " ++ Tname));
                        false -> xa_mod_chk_mtop_members(Hn, Inner)
                    end;
                    false -> case al_truthy(xa_str_in(Hn, "trait", "impl", "extern-c")) of
                        true -> xa_mod_chk_names_own(xa_mod_decl_names(Hn, Inner), nil);
                        false -> true
                    end
                end
            end;
        false -> true
    end.

%% The lowercase names declaration `f` (head `hn`) binds globally, in order: a trait's name (`""` when its header is
%% malformed) and then its members (`xa-mod-trait-members`), an impl's methods, or an `extern-c` binding.
xa_mod_decl_names(Hn, F) ->
    A1 = case al_pairp(al_cdr(F)) of
        true -> al_nth(1, F);
        false -> nil
    end,
    case (Hn =:= "trait") of
        true -> al_cons(case ((is_list(A1) andalso A1 =/= []) andalso is_atom(al_car(A1)) andalso (not al_null(al_car(A1)))) of
    true -> string:lowercase(al_str(al_car(A1)));
    false -> ""
end, lists:reverse(xa_mod_trait_members(
    case al_pairp(al_cdr(F)) of
        true -> al_cdr(al_cdr(F));
        false -> nil
    end,
    nil
)));
        false -> case (Hn =:= "impl") of
            true -> lists:reverse(xa_mod_impl_members(al_cdr(F), nil));
            false -> case (is_atom(A1) andalso (not (A1 =:= nil orelse A1 =:= []))) of
                true -> [string:lowercase(al_str(A1))];
                false -> nil
            end
        end
    end.

%% The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
%% method `(def m ...)` and associated type `(:type Name ...)`; the `:super` clause names other traits and is skipped.
xa_mod_trait_members(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false -> case (al_truthy(xa_tr_super_kw_p(al_car(Ms))) andalso al_pairp(al_cdr(Ms))) of
            true -> xa_mod_trait_members(al_cdr(al_cdr(Ms)), Acc);
            false -> M = al_car(Ms),
            S = case (not (is_list(M) andalso M =/= [])) of
                true -> nil;
                false -> case (al_truthy(xa_trmp_assoc_entry_p(M)) orelse al_truthy(xa_mod_trait_def_entry_p(M))) of
                    true -> xa_nth_safe(1, M);
                    false -> al_car(M)
                end
            end,
            xa_mod_trait_members(
                al_cdr(Ms),
                case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
                    true -> al_cons(string:lowercase(al_str(S)), Acc);
                    false -> Acc
                end
            )
        end
    end.

%% The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed), each read as
%% `xa-tr-impl-owner-loop` reads the first (whose module owns the impl).
xa_mod_impl_members(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            xa_mod_impl_members(
                al_cdr(Xs),
                case ((is_list(X) andalso X =/= []) andalso
                    is_atom(al_car(X)) andalso
                    (not al_null(al_car(X))) andalso
                    al_truthy(xa_str_in(string:lowercase(al_str(al_car(X))), "def", "defun", "def-", "defun-local")) andalso
                    al_pairp(al_cdr(X)) andalso
                    is_atom(al_nth(1, X)) andalso
                    (not al_null(al_nth(1, X)))) of
                    true -> al_cons(string:lowercase(al_str(al_nth(1, X))), Acc);
                    false -> Acc
                end
            )
    end.

%% Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
%% `own/<member>`, so a top-level declaration (nil `own`) or one that macro output wraps binds `/`-free names only.
xa_mod_chk_names_own(Names, Own) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false -> case ((string_find(al_car(Names), "/", 0) >= 0) andalso
            ((Own =:= nil orelse Own =:= []) orelse (not (xa_tr_name_mod(al_car(Names)) =:= Own)))) of
            true -> error(("Module error: identifier cannot contain '/': " ++ al_car(Names)));
            false -> xa_mod_chk_names_own(al_cdr(Names), Own)
        end
    end.

%% The `xa-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
%% member names that are names under every struct reading (`xa-mod-gen-sure-fields`); the guard checks the rest.
xa_mod_chk_mtop_members(Hn, F) ->
    case (Hn =:= "data") of
        true -> xa_mod_chk_variant_members(al_cdr(al_cdr(F)), "");
        false -> case (Hn =:= "type") of
            true -> true;
            false -> xa_mod_chk_no_slash_names(xa_mod_gen_sure_fields(al_cdr(al_cdr(F))))
        end
    end.

%% Reports whether `nm` is a generated XAO prelude-mangled name `__xam_p<digits>_...`, whose embedded `/` is
%% internal mangling rather than a module qualifier.
xa_mod_xam_mangled_p(Nm) ->
    case (al_len(Nm) >= 8) of
        true ->
            case (al_sub(Nm, 0, 7) =:= "__xam_p") of
                true ->
                    begin
                        C = al_at(Nm, 7),
                        ((C >= 48) andalso (C =< 57))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Owning module of a definition the enforcement pass walks: the module prefix of a `mod/name` definition, or,
%% for an impl helper the trait lowering generated under the shared global naming contract, the module whose
%% `(impl ...)` wrote it, recorded by Pass B under `__xat_own:<helper>`.
xa_mod_own_of_def(Lowfn, Hassl, Privmap) ->
    case al_truthy(Hassl) of
        true -> xa_mod_priv_of_fn(Lowfn);
        false ->
            Hit = case (al_truthy(xa_tr_impl_helper_p(Lowfn)) orelse al_truthy(xa_tr_bimpl_name_p(Lowfn))) of
                true -> xa_avl_get(("__xat_own:" ++ Lowfn), Privmap);
                false -> nil
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false -> al_cdr(Hit)
            end
    end.

%% Tests whether a name is one of the `__xat_impl_` helpers the trait lowering owns.
xa_tr_impl_helper_p(Nm) ->
    (is_list(Nm) andalso (al_len(Nm) >= 11) andalso (al_sub(Nm, 0, 11) =:= "__xat_impl_")).

%% Post-expansion module security pass stripping `__xa_mod_*` wrappers, enforcing privacy, and verifying
%% authorized `/` defs (`chk-types-p` enables type-annotation privacy checks before type-alias expansion).
xa_mod_enforce_loop(Forms, Privmap, Hasauth, Authcounts, ChkTypesP, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "__xa_mod_priv_meta") of
                        true -> xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, Acc);
                        false -> case (Hn =:= "__xa_type_meta") of
                            true -> xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, al_cons(F, Acc));
                            false -> case (Hn =:= "__xa_mod_top") of
                                true -> Ownmod = al_nth(1, F),
                                Inner = al_nth(2, F),
                                _Ns = xa_mod_chk_mtop_inner_def(Inner),
                                _Ok = xa_mod_chk_priv_loop_ex([Inner], Privmap, Ownmod, ChkTypesP),
                                xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, al_cons(Inner, Acc));
                                false -> case ((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) of
                                    true -> Fn0 = case al_pairp(al_cdr(F)) of
                                        true -> xa_def_hdr_name(al_nth(1, F));
                                        false -> nil
                                    end,
                                    case ((not (Fn0 =:= nil orelse Fn0 =:= [])) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                        true ->
                                            Lowfn = string:lowercase(al_str(Fn0)),
                                            IsXamp = xa_mod_xam_mangled_p(Lowfn),
                                            Hassl = ((not al_truthy(IsXamp)) andalso (string_find(Lowfn, "/", 0) >= 0)),
                                            Cr = case (al_truthy(Hassl) andalso al_truthy(Hasauth)) of
                                                true -> xa_mod_ac_consume(("fn:" ++ Lowfn), Authcounts);
                                                false -> al_cons(true, Authcounts)
                                            end,
                                            _Auth = case al_null(al_car(Cr)) of
                                                true -> error(("Module error: identifier cannot contain '/': " ++ al_str(Fn0)));
                                                false -> true
                                            end,
                                            Ownmod_1 = xa_mod_own_of_def(Lowfn, Hassl, Privmap),
                                            _Ok_1 = xa_mod_chk_defun_priv_in_ex(F, Privmap, Ownmod_1, ChkTypesP),
                                            Nf = case (((Hn =:= "defun") orelse (Hn =:= "def")) andalso
                                                (not al_null(xa_mod_priv_hit(Lowfn, Privmap)))) of
                                                true -> al_cons('defun-local', al_cdr(F));
                                                false -> F
                                            end,
                                            xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, al_cdr(Cr), ChkTypesP, al_cons(Nf, Acc));
                                        false ->
                                            _Ok_2 = xa_mod_chk_priv_loop_ex([F], Privmap, nil, ChkTypesP),
                                            xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, al_cons(F, Acc))
                                    end;
                                    false -> case (Hn =:= "defmacro") of
                                        true -> case (al_pairp(al_cdr(F)) andalso is_atom(al_nth(1, F))) of
                                            true ->
                                                Lowfn_1 = string:lowercase(al_str(al_nth(1, F))),
                                                IsXamp_1 = xa_mod_xam_mangled_p(Lowfn_1),
                                                Hassl_1 = ((not al_truthy(IsXamp_1)) andalso (string_find(Lowfn_1, "/", 0) >= 0)),
                                                Cr_1 = case (al_truthy(Hassl_1) andalso al_truthy(Hasauth)) of
                                                    true -> xa_mod_ac_consume(("mac:" ++ Lowfn_1), Authcounts);
                                                    false -> al_cons(true, Authcounts)
                                                end,
                                                _Auth_1 = case al_null(al_car(Cr_1)) of
                                                    true -> error(("Module error: identifier cannot contain '/': " ++ al_str(al_nth(1, F))));
                                                    false -> true
                                                end,
                                                Ownmod_2 = case al_truthy(Hassl_1) of
                                                    true -> xa_mod_priv_of_fn(Lowfn_1);
                                                    false -> nil
                                                end,
                                                _Ok_3 = xa_mod_chk_priv_loop_ex(al_cdr(al_cdr(al_cdr(F))), Privmap, Ownmod_2, ChkTypesP),
                                                xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, al_cdr(Cr_1), ChkTypesP, al_cons(F, Acc));
                                            false ->
                                                _Ok_4 = xa_mod_chk_priv_loop_ex([F], Privmap, nil, ChkTypesP),
                                                xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, al_cons(F, Acc))
                                        end;
                                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) of
                                            true -> case al_pairp(al_cdr(F)) of
                                                true ->
                                                    Hinfo = xa_parse_type_hdr(
                                                        al_nth(1, F),
                                                        case (Hn =:= "data") of
                                                            true -> "Data error";
                                                            false -> case (Hn =:= "type") of
                                                                true -> "Type error";
                                                                false -> "Struct error"
                                                            end
                                                        end
                                                    ),
                                                    Tname = al_nth(0, Hinfo),
                                                    Hassl_2 = (string_find(Tname, "/", 0) >= 0),
                                                    Cr_2 = case (al_truthy(Hassl_2) andalso al_truthy(Hasauth)) of
                                                        true -> xa_mod_ac_consume(("typ:" ++ Tname), Authcounts);
                                                        false -> al_cons(true, Authcounts)
                                                    end,
                                                    _Auth_2 = case al_null(al_car(Cr_2)) of
                                                        true -> error(("Module error: identifier cannot contain '/': " ++ Tname));
                                                        false -> true
                                                    end,
                                                    Ownmod_3 = case al_truthy(Hassl_2) of
                                                        true -> xa_mod_priv_of_fn(Tname);
                                                        false -> nil
                                                    end,
                                                    _Ok_5 = xa_mod_chk_priv_loop_ex(al_cdr(al_cdr(F)), Privmap, Ownmod_3, ChkTypesP),
                                                    xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, al_cdr(Cr_2), ChkTypesP, al_cons(F, Acc));
                                                false ->
                                                    _Ok_6 = xa_mod_chk_priv_loop_ex([F], Privmap, nil, ChkTypesP),
                                                    xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, al_cons(F, Acc))
                                            end;
                                            false -> case (Hn =:= "export") of
                                                true -> _Ok_7 = xa_mod_chk_export_priv(al_cdr(F), Privmap),
                                                xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, al_cons(F, Acc));
                                                false -> case al_truthy(xa_str_in(Hn, "trait", "impl", "extern-c")) of
                                                    true -> Names = xa_mod_decl_names(Hn, F),
                                                    Own = case ((Names =:= nil orelse Names =:= []) orelse (Hn =:= "extern-c")) of
                                                        true -> nil;
                                                        false -> xa_tr_name_mod(al_car(Names))
                                                    end,
                                                    _M = xa_mod_chk_names_own(Names, Own),
                                                    Cr_3 = case (al_truthy(Own) andalso al_truthy(Hasauth)) of
                                                        true ->
                                                            xa_mod_ac_consume(
                                                                case (Hn =:= "trait") of
                                                                    true -> ("trt:" ++ al_car(Names));
                                                                    false -> ("imp:" ++ Own)
                                                                end,
                                                                Authcounts
                                                            );
                                                        false -> al_cons(true, Authcounts)
                                                    end,
                                                    _Auth_3 = case al_truthy(al_car(Cr_3)) of
                                                        true -> true;
                                                        false -> error(("Module error: identifier cannot contain '/': " ++ al_car(Names)))
                                                    end,
                                                    _Ok_8 = xa_mod_chk_priv_loop_ex([F], Privmap, Own, ChkTypesP),
                                                    xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, al_cdr(Cr_3), ChkTypesP, al_cons(F, Acc));
                                                    false -> case al_truthy(xa_str_in(Hn, "__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta")) of
                                                        true -> case (al_truthy(Hasauth) andalso
                                                            al_pairp(al_cdr(F)) andalso
                                                            is_list(al_nth(1, F)) andalso
                                                            al_null(xa_trdyn_name_p(al_nth(1, F)))) of
                                                            true ->
                                                                Tname_1 = al_nth(1, F),
                                                                case (string_find(Tname_1, "/", 0) >= 0) of
                                                                    true ->
                                                                        Cr_4 = xa_mod_ac_consume(("typ:" ++ Tname_1), Authcounts),
                                                                        _Auth_4 = case al_null(al_car(Cr_4)) of
                                                                            true -> error(("Module error: identifier cannot contain '/': " ++ Tname_1));
                                                                            false -> true
                                                                        end,
                                                                        Ehit = xa_avl_get(("exp:" ++ Tname_1), al_cdr(Cr_4)),
                                                                        Ac2 = case (Ehit =:= nil orelse Ehit =:= []) of
                                                                            true -> al_cdr(Cr_4);
                                                                            false -> xa_mod_ac_inc_list(al_cdr(Ehit), al_cdr(Cr_4))
                                                                        end,
                                                                        xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Ac2, ChkTypesP, al_cons(F, Acc));
                                                                    false -> xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, al_cons(F, Acc))
                                                                end;
                                                            false -> xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, al_cons(F, Acc))
                                                        end;
                                                        false -> _Ok_9 = xa_mod_chk_priv_loop_ex([F], Privmap, nil, ChkTypesP),
                                                        xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, al_cons(F, Acc))
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false ->
                    _Ok_10 = xa_mod_chk_priv_loop_ex([F], Privmap, nil, ChkTypesP),
                    xa_mod_enforce_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, ChkTypesP, al_cons(F, Acc))
            end
    end.

%% Entry point running post-expansion module privacy and authorization enforcement with explicit `chk-types-p`.
xa_mod_enforce_privs_opts(Forms, ChkTypesP) ->
    Mr = xa_mod_find_privmeta(Forms, nil, nil, nil, nil),
    case al_null(al_nth(0, Mr)) of
        true -> Forms;
        false ->
            _Gc = xa_mod_chk_gen_collisions(Forms, nil),
            xa_mod_enforce_loop(Forms, al_nth(1, Mr), al_nth(2, Mr), al_nth(3, Mr), ChkTypesP, nil)
    end.

%% Generated-name collision guard. Macro output in a `__xa_mod_top` wrapper defines global names (by design), so a
%% same-named definition with a different form from another scope (a module, or top-level code) would silently rebind
%% the first scope's calls; such a pair is rejected. Tracked: every `/`-free `def`/`def-`/`defun`/`defun-local` name
%% and every helper a `/`-free `struct`/`defstruct`/`data` declaration generates. One scope may repeat a name (last
%% wins) until a second scope binds it; from then on every definition of it, from any scope, must be equivalent. Every
%% declaration's member names are checked for a forged `/` too (`xa-mod-chk-decl-members`).
xa_mod_chk_gen_collisions(Forms, Seen) ->
    Units = xa_mod_gen_units(xa_mod_gen_own_all(nil, Forms, nil), nil),
    xa_mod_gen_scan(Units, Units, Seen, nil, xa_mod_gen_decls(Forms, nil)).

%% Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`.
xa_mod_gen_own_all(Own, Xs, Rest) ->
    xa_append_fast(xa_mod_gen_own_rev(Own, Xs, nil), Rest).

%% `(own . x)` for each form x of `xs`, preserving order.
xa_mod_gen_own_rev(Own, Xs, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_mod_gen_own_rev(Own, al_cdr(Xs), al_cons(al_cons(Own, al_car(Xs)), Acc));
        false -> lists:reverse(Acc)
    end.

%% Lowercase head of a top-level form with at least one argument, or "".
xa_mod_gen_head(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (not al_null(al_car(F))) andalso
        al_pairp(al_cdr(F))) of
        true -> string:lowercase(al_str(al_car(F)));
        false -> ""
    end.

%% The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
%% a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
xa_mod_gen_units(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false ->
            U = al_car(Stk),
            F = al_cdr(U),
            Hn = xa_mod_gen_head(F),
            case ((Hn =:= "__xa_mod_top") andalso al_pairp(al_cdr(al_cdr(F)))) of
                true -> xa_mod_gen_units(al_cons(al_cons(al_nth(1, F), al_nth(2, F)), al_cdr(Stk)), Acc);
                false -> case ((Hn =:= "progn") andalso al_truthy(xa_proper_list_p(F))) of
                    true -> xa_mod_gen_units(xa_mod_gen_own_all(al_car(U), al_cdr(F), al_cdr(Stk)), Acc);
                    false -> xa_mod_gen_units(al_cdr(Stk), al_cons(U, Acc))
                end
            end
    end.

%% Lowercase header name of a definition or type declaration `f`, or "" when it has none.
xa_mod_gen_hdr_str(F) ->
    Nm0 = xa_def_hdr_name(al_nth(1, F)),
    case (is_atom(Nm0) andalso (not (Nm0 =:= nil orelse Nm0 =:= []))) of
        true -> string:lowercase(al_str(Nm0));
        false -> ""
    end.

%% Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xa-mod-gen-note`, `decls` the declared
%% types of `xa-mod-gen-decls`.
xa_mod_gen_scan(Rest, Units, Seen, Pins, Decls) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> true;
        false ->
            Own = al_car(al_car(Rest)),
            F = al_cdr(al_car(Rest)),
            Hn = xa_mod_gen_head(F),
            R = case al_truthy(xa_str_in(Hn, "def", "def-", "defun", "defun-local")) of
                true -> Nm = xa_mod_gen_hdr_str(F),
                case ((Nm =:= "") orelse (string_find(Nm, "/", 0) >= 0)) of
                    true -> al_cons(Seen, Pins);
                    false ->
                        xa_mod_gen_note(
                            Nm,
                            Own,
                            al_cons(case al_truthy(xa_str_in(Hn, "def", "defun")) of
                                true -> def;
                                false -> 'def-'
                            end, al_cdr(F)),
                            Units,
                            Seen,
                            Pins,
                            Decls
                        )
                end;
                false -> case al_truthy(xa_str_in(Hn, "struct", "defstruct", "data")) of
                    true -> _M = xa_mod_chk_decl_members(Hn, F, Decls),
                    xa_mod_gen_note_all(
                        xa_mod_gen_decl_names(Hn, F, Decls),
                        Own,
                        [
                            '__xa_gen_decl',
                            al_cons(case (Hn =:= "data") of
                                true -> data;
                                false -> struct
                            end, al_cdr(F))
                        ],
                        Units,
                        Seen,
                        Pins,
                        Decls
                    );
                    false -> al_cons(Seen, Pins)
                end
            end,
            xa_mod_gen_scan(al_cdr(Rest), Units, al_car(R), al_cdr(R), Decls)
    end.

%% `xa-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`.
xa_mod_gen_note_all(Names, Own, Form, Units, Seen, Pins, Decls) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Seen, Pins);
        false ->
            R = xa_mod_gen_note(al_car(Names), Own, Form, Units, Seen, Pins, Decls),
            xa_mod_gen_note_all(al_cdr(Names), Own, Form, Units, al_car(R), al_cdr(R), Decls)
    end.

%% Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
%% `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
%% redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
%% definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
%% until a comparison first needs `(list (xa-mod-gen-pins units nil decls))`.
xa_mod_gen_note(Nm, Own, Form, Units, Seen, Pins, Decls) ->
    Hit = xa_avl_get(Nm, Seen),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> al_cons(xa_avl_put(Nm, [Own, nil, nil, Form], Seen), Pins);
        false -> case (al_null(al_nth(1, al_cdr(Hit))) andalso (Own =:= al_nth(0, al_cdr(Hit)))) of
            true -> al_cons(xa_avl_put(Nm, [Own, nil, nil, Form], Seen), Pins);
            false -> E = al_cdr(Hit),
            Pins1 = case ((not (Pins =:= nil orelse Pins =:= [])) orelse (al_nth(3, E) =:= Form)) of
                true -> Pins;
                false -> [xa_mod_gen_pins(Units, nil, Decls)]
            end,
            case al_truthy(xa_mod_gen_same_p(al_nth(3, E), Form, al_car(Pins1))) of
                true ->
                    al_cons(case al_truthy(al_nth(1, E)) of
    true -> Seen;
    false -> xa_avl_put(Nm, [al_nth(0, E), true, Own, al_nth(3, E)], Seen)
end, Pins1);
                false ->
                    error(("Module error: generated definition `" ++ Nm ++ "` in " ++ xa_mod_gen_scope(Own) ++ " conflicts with the one in " ++ xa_mod_gen_scope(
    case (al_truthy(al_nth(1, E)) andalso (Own =:= al_nth(0, E))) of
        true -> al_nth(2, E);
        false -> al_nth(0, E)
    end
) ++ " (macro-generated definition names are global; give each expansion a distinct name)"))
            end
        end
    end.

%% Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil.
xa_mod_gen_scope(Own) ->
    case (Own =:= nil orelse Own =:= []) of
        true -> "top-level code";
        false -> ("module " ++ al_str(Own))
    end.

%% The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
%% qualified or unnamed one. `decls` as in `xa-mod-gen-sfields`.
xa_mod_gen_decl_names(Hn, F, Decls) ->
    Nm = xa_mod_gen_hdr_str(F),
    case ((Nm =:= "") orelse (string_find(Nm, "/", 0) >= 0)) of
        true -> nil;
        false -> case (Hn =:= "data") of
            true -> xa_mod_gen_variant_names(al_cdr(al_cdr(F)), [(Nm ++ "-p")]);
            false -> xa_mres_field_names(
                Nm,
                xa_mod_gen_sfields(al_nth(1, F), al_cdr(al_cdr(F)), Decls),
                [("make-" ++ Nm), (Nm ++ "-p")]
            )
        end
    end.

%% Field specs of struct specs `r2` (header `hdr`), read as `xa-mac-struct-fields-in-with` does: a lone list spec
%% `(a X)`, or `(a X (pred ...))` with an inline refinement, is the typed field `a` when X is surely a type
%% (`xa-mod-gen-sure-type-p`, with the declared types `decls`); otherwise it may be the old-syntax field list `a X ...`,
%% decided later against the type table, whose names include the typed reading's, so its elements are returned.
xa_mod_gen_sfields(Hdr, R2, Decls) ->
    F0 = case ((is_list(R2) andalso R2 =/= []) andalso al_null(al_cdr(R2))) of
        true -> al_car(R2);
        false -> nil
    end,
    case (not (is_list(F0) andalso F0 =/= [])) of
        true -> R2;
        false -> case (is_atom(al_car(F0)) andalso
            al_pairp(al_cdr(F0)) andalso
            al_truthy(xa_ref_field_tail_ok_p(al_cdr(al_cdr(F0)))) andalso
            al_truthy(xa_mod_gen_sure_type_p(al_nth(1, F0), Hdr, Decls))) of
            true -> R2;
            false -> F0
        end
    end.

%% Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
%% `(C ...)`, a `/`-qualified name, a `!` name (a unique container or an effect), a builtin type the reader takes bare
%% (`xa-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters.
xa_mod_gen_sure_type_p(X, Hdr, Decls) ->
    case (is_list(X) andalso X =/= []) of
        true -> case is_atom(al_car(X)) of
            true ->
                case (not al_null(al_car(X))) of true -> xa_proper_list_p(X); false -> nil end;
            false -> nil
        end;
        false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
            true -> S = string:lowercase(al_str(X)),
            case (string_find(S, "/", 0) >= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xa_mod_gen_builtin_type_p(S) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (not al_null(xa_avl_get(S, Decls))) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (is_list(Hdr) andalso Hdr =/= []) of
                                                true ->
                                                    xa_mod_gen_sym_in_p(S, al_cdr(Hdr));
                                                false -> nil
                                            end
                                    end
                            end
                    end
            end;
            false -> nil
        end
    end.

%% Builtin type names the struct reader takes as a bare field type: every primitive name (`xa-prim-type-name-p`, with
%% `num` and `number`, types even when a declaration shadows them) but the keywords `xa-is-type-expr-loop` refuses.
xa_mod_gen_builtin_type_p(S) ->
    case al_truthy(xa_prim_type_name_p(S)) of
        true ->
            (not al_truthy(xa_str_in(
    S,
    "values",
    "struct",
    "data",
    "type",
    "module",
    "import",
    "t",
    "nil",
    "_",
    "?",
    "or",
    "tuple"
)));
        false -> nil
    end.

%% The lowercase names (a set) of the struct, defstruct, data and type declarations the struct reader knows as declared
%% types: each written directly at top level or as the form of a `(__xa_mod_top mod form)` wrapper, whose headers
%% `xa-mac-collect-hdrs` registers (a `progn` body is not registered, so its types stay unknown to the reader).
xa_mod_gen_decls(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F0 = al_car(Forms),
            F = case ((xa_mod_gen_head(F0) =:= "__xa_mod_top") andalso al_pairp(al_cdr(al_cdr(F0)))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            DeclP = case (is_list(F) andalso F =/= []) of
                true ->
                    case is_atom(al_car(F)) of
                        true ->
                            case al_pairp(al_cdr(F)) of
                                true ->
                                    xa_str_in(string:lowercase(al_str(al_car(F))), "struct", "defstruct", "data", "type");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Nm = case al_truthy(DeclP) of
                true -> xa_mod_gen_hdr_str(F);
                false -> ""
            end,
            xa_mod_gen_decls(
                al_cdr(Forms),
                case (Nm =:= "") of
                    true -> Acc;
                    false -> xa_avl_put(Nm, true, Acc)
                end
            )
    end.

%% Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`), whose generated
%% constructor, predicate or accessor would define another module's qualified function: every struct field (read with
%% `decls`, `xa-mod-gen-sfields`) and variant field must be `/`-free under any type name, and every variant too under an
%% unqualified type; a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/`.
xa_mod_chk_decl_members(Hn, F, Decls) ->
    Nm = xa_mod_gen_hdr_str(F),
    Sl = xa_mod_last_slash(Nm, 0, -1),
    case (Hn =:= "data") of
        true ->
            xa_mod_chk_variant_members(
                al_cdr(al_cdr(F)),
                case (Sl < 0) of
                    true -> "";
                    false -> al_sub(Nm, 0, (Sl + 1))
                end
            );
        false -> xa_mod_chk_no_slash_names(xa_mod_gen_sfields(al_nth(1, F), al_cdr(al_cdr(F)), Decls))
    end.

%% Checks data variants `vars` for `xa-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
%% of its qualified type (empty for an unqualified type), and a variant field never.
xa_mod_chk_variant_members(Vars, Pfx) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> true;
        false ->
            V = al_car(Vars),
            Vs = case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> V
            end,
            Vn = case (is_atom(Vs) andalso (not (Vs =:= nil orelse Vs =:= []))) of
                true -> string:lowercase(al_str(Vs));
                false -> ""
            end,
            OwnP = ((al_len(Pfx) > 0) andalso
                (al_len(Vn) >= al_len(Pfx)) andalso
                (al_sub(Vn, 0, al_len(Pfx)) =:= Pfx)),
            _Vn = case (string_find(
                Vn,
                "/",
                case al_truthy(OwnP) of
                    true -> al_len(Pfx);
                    false -> 0
                end
            ) >= 0) of
                true -> error(("Module error: identifier cannot contain '/': " ++ al_str(Vs)));
                false -> true
            end,
            _Vf = case (is_list(V) andalso V =/= []) of
                true -> xa_mod_chk_no_slash_names(al_cdr(V));
                false -> true
            end,
            xa_mod_chk_variant_members(al_cdr(Vars), Pfx)
    end.

%% Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`).
xa_mod_chk_no_slash_names(Specs) ->
    case (not (is_list(Specs) andalso Specs =/= [])) of
        true -> true;
        false ->
            Fs = xa_mac_field_name(al_car(Specs)),
            _Ok = case (is_atom(Fs) andalso
                (not (Fs =:= nil orelse Fs =:= [])) andalso
                (string_find(al_str(Fs), "/", 0) >= 0)) of
                true -> error(("Module error: identifier cannot contain '/': " ++ al_str(Fs)));
                false -> true
            end,
            xa_mod_chk_no_slash_names(al_cdr(Specs))
    end.

%% The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)` or
%% `(a X (pred ...))` gives only `a` (X is a field only when it is no type, so then it carries no `/`, and only the
%% declared-type-aware guard can tell a refinement from a field); every other spec list is all fields.
xa_mod_gen_sure_fields(R2) ->
    F0 = case ((is_list(R2) andalso R2 =/= []) andalso al_null(al_cdr(R2))) of
        true -> al_car(R2);
        false -> nil
    end,
    case (not (is_list(F0) andalso F0 =/= [])) of
        true -> R2;
        false -> case (is_atom(al_car(F0)) andalso
            al_pairp(al_cdr(F0)) andalso
            al_truthy(xa_ref_field_tail_ok_p(al_cdr(al_cdr(F0))))) of
            true -> [al_car(F0)];
            false -> F0
        end
    end.

%% Whether some symbol of list `xs` has the lowercase name `s`.
xa_mod_gen_sym_in_p(S, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (string:lowercase(al_str(al_car(Xs))) =:= S)) of
            true -> true;
            false -> xa_mod_gen_sym_in_p(S, al_cdr(Xs))
        end
    end.

%% The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`.
xa_mod_gen_variant_names(Vars, Acc) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            Vs = case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> V
            end,
            Vn = case (is_atom(Vs) andalso (not (Vs =:= nil orelse Vs =:= []))) of
                true -> string:lowercase(al_str(Vs));
                false -> ""
            end,
            xa_mod_gen_variant_names(
                al_cdr(Vars),
                case ((Vn =:= "") orelse (string_find(Vn, "/", 0) >= 0)) of
                    true -> Acc;
                    false -> case (is_list(V) andalso V =/= []) of
                        true -> xa_mres_vfield_names(Vn, al_cdr(V), [Vn | al_cons((Vn ++ "-p"), Acc)]);
                        false -> [Vn | al_cons((Vn ++ "-p"), Acc)]
                    end
                end
            )
    end.

%% True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
%% their local names, so two expansions of one hygienic macro match. A gensym in `pins` (it names a global or is used as
%% data somewhere) must match exactly: copies that call their own expansion's hidden helper, or compare against their
%% own expansion's quoted tag, never compare equal.
xa_mod_gen_same_p(A, B, Pins) ->
    case (A =:= B) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_mpm_tokens_eq(xa_mod_gen_canon([A], nil, nil, 0, Pins), xa_mod_gen_canon([B], nil, nil, 0, Pins))
    end.

%% `xa-mpm-canon-loop` keeping every symbol of `pins` (lowercase names) as a plain symbol.
xa_mod_gen_canon(Stk, Acc, Idmap, Nid, Pins) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xa_mod_gen_canon(Rem, al_cons(["n"], Acc), Idmap, Nid, Pins);
                false -> case is_atom(X) of
                    true -> S = al_str(X),
                    Ls = string:lowercase(S),
                    Sp = case al_null(xa_avl_get(Ls, Pins)) of
                        true -> xa_mpm_mg_span(Ls);
                        false -> nil
                    end,
                    case (Sp =:= nil orelse Sp =:= []) of
                        true -> xa_mod_gen_canon(Rem, al_cons(al_cons("s", S), Acc), Idmap, Nid, Pins);
                        false ->
                            Id = al_sub(S, (al_car(Sp) + 5), al_cdr(Sp)),
                            Hit = xa_avl_get(Id, Idmap),
                            K = case (Hit =:= nil orelse Hit =:= []) of
                                true -> Nid;
                                false -> al_cdr(Hit)
                            end,
                            xa_mod_gen_canon(
                                Rem,
                                al_cons(al_cons("g", (al_sub(S, 0, al_car(Sp)) ++ "__mg_c" ++ al_str(K) ++ al_sub(S, al_cdr(Sp), al_len(S)))), Acc),
                                case (Hit =:= nil orelse Hit =:= []) of
                                    true -> xa_avl_put(Id, K, Idmap);
                                    false -> Idmap
                                end,
                                case (Hit =:= nil orelse Hit =:= []) of
                                    true -> (Nid + 1);
                                    false -> Nid
                                end,
                                Pins
                            )
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_mod_gen_canon([al_car(X) | al_cons(al_cdr(X), Rem)], al_cons(["p"], Acc), Idmap, Nid, Pins);
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> xa_mod_gen_canon(
                                xa_umac_push_vec(X, 0, al_len(X), Rem),
                                al_cons(al_cons("v", al_len(X)), Acc),
                                Idmap,
                                Nid,
                                Pins
                            );
                            false -> xa_mod_gen_canon(Rem, al_cons(al_cons("a", X), Acc), Idmap, Nid, Pins)
                        end
                    end
                end
            end
    end.

%% The gensym-bearing (`__mg_`) names (lowercase set) that `xa-mod-gen-same-p` must compare exactly, over the top-level
%% `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
%% and every gensym used as data (`xa-mod-gen-pin-walk`); in any other top-level form, every gensym. What is left is a
%% gensym used only as a local name inside one definition, whose consistent renaming keeps the definition's meaning.
xa_mod_gen_pins(Units, Acc, Decls) ->
    case (Units =:= nil orelse Units =:= []) of
        true -> Acc;
        false ->
            F = al_cdr(al_car(Units)),
            Hn = xa_mod_gen_head(F),
            xa_mod_gen_pins(
                al_cdr(Units),
                case al_truthy(xa_str_in(Hn, "def", "def-", "defun", "defun-local")) of
                    true -> xa_mod_gen_pin_walk([[F]], xa_mod_gen_pin_strs([xa_mod_gen_hdr_str(F)], Acc));
                    false -> case al_truthy(xa_str_in(Hn, "struct", "defstruct", "data")) of
                        true -> xa_mod_gen_pin_walk(
                            [[F]],
                            xa_mod_gen_pin_strs(al_cons(xa_mod_gen_hdr_str(F), xa_mod_gen_decl_names(Hn, F, Decls)), Acc)
                        );
                        false -> xa_mod_gen_pin_walk([al_cons(F, true)], Acc)
                    end
                end,
                Decls
            )
    end.

%% Adds each gensym-bearing name of `strs` to the set `acc`.
xa_mod_gen_pin_strs(Strs, Acc) ->
    case (Strs =:= nil orelse Strs =:= []) of
        true -> Acc;
        false -> case (string_find(al_car(Strs), "__mg_", 0) >= 0) of
            true -> xa_mod_gen_pin_strs(al_cdr(Strs), xa_avl_put(al_car(Strs), true, Acc));
            false -> xa_mod_gen_pin_strs(al_cdr(Strs), Acc)
        end
    end.

%% Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
%% that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
%% form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a
%% `quasiquote` template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code.
xa_mod_gen_pin_walk(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(al_car(Stk)),
            D = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            Hn = case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
                true -> string:lowercase(al_str(al_car(X)));
                false -> ""
            end,
            case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                true -> xa_mod_gen_pin_walk(
                    Rem,
                    case al_truthy(D) of
                        true -> xa_mod_gen_pin_strs([string:lowercase(al_str(X))], Acc);
                        false -> Acc
                    end
                );
                false -> case al_truthy(xa_str_in(Hn, "quote", "__xa_vec_lit")) of
                    true -> xa_mod_gen_pin_walk(al_cons(al_cons(al_cdr(X), true), Rem), Acc);
                    false -> case (Hn =:= "quasiquote") of
                        true -> xa_mod_gen_pin_walk(
                            al_cons(al_cons(al_cdr(X), case (D =:= nil orelse D =:= []) of
                                true -> 1;
                                false -> case (D =:= true) of
                                    true -> true;
                                    false -> (D + 1)
                                end
                            end), Rem),
                            Acc
                        );
                        false -> case (al_truthy(xa_str_in(Hn, "unquote", "unquote-splicing")) andalso is_number(D)) of
                            true -> xa_mod_gen_pin_walk(
                                al_cons(al_cons(al_cdr(X), case (D > 1) of
                                    true -> (D - 1);
                                    false -> nil
                                end), Rem),
                                Acc
                            );
                            false -> case ((Hn =:= "case") andalso al_pairp(al_cdr(X))) of
                                true -> xa_mod_gen_pin_walk(
                                    al_cons(al_cons(al_nth(1, X), D), xa_mod_gen_pin_clauses(al_cdr(al_cdr(X)), D, Rem)),
                                    Acc
                                );
                                false -> case al_truthy(xa_str_in(Hn, "record", "!record")) of
                                    true -> xa_mod_gen_pin_walk(xa_mod_gen_pin_rec(al_cdr(X), D, Rem), Acc);
                                    false -> case (is_list(X) andalso X =/= []) of
                                        true -> xa_mod_gen_pin_walk([al_cons(al_car(X), D) | al_cons(al_cons(al_cdr(X), D), Rem)], Acc);
                                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                                            true -> xa_mod_gen_pin_walk(xa_mod_gen_pin_vec(X, 0, al_len(X), Rem), Acc);
                                            false -> xa_mod_gen_pin_walk(Rem, Acc)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Pushes the items `its` of a record type onto `rem` for `xa-mod-gen-pin-walk`: each field's key as data, the rest of
%% the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d`.
xa_mod_gen_pin_rec(Its, D, Rem) ->
    case (not (is_list(Its) andalso Its =/= [])) of
        true -> al_cons(al_cons(Its, D), Rem);
        false -> case al_pairp(al_car(Its)) of
            true -> xa_mod_gen_pin_rec(
                al_cdr(Its),
                D,
                [al_cons(al_car(al_car(Its)), true) | al_cons(al_cons(al_cdr(al_car(Its)), D), Rem)]
            );
            false -> xa_mod_gen_pin_rec(al_cdr(Its), D, al_cons(al_cons(al_car(Its), D), Rem))
        end
    end.

%% Pushes the elements of vector `v` from index `i` onto `rem` as data items.
xa_mod_gen_pin_vec(V, I, N, Rem) ->
    case (I >= N) of
        true -> Rem;
        false -> xa_mod_gen_pin_vec(V, (I + 1), N, al_cons(al_cons(al_at(V, I), true), Rem))
    end.

%% Pushes the `case` clauses `cls` onto `rem` for `xa-mod-gen-pin-walk`: each clause's keys as data, its body as `d`.
xa_mod_gen_pin_clauses(Cls, D, Rem) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_cons(al_cons(Cls, D), Rem);
        false -> case al_pairp(al_car(Cls)) of
            true -> xa_mod_gen_pin_clauses(
                al_cdr(Cls),
                D,
                [al_cons(al_car(al_car(Cls)), true) | al_cons(al_cons(al_cdr(al_car(Cls)), D), Rem)]
            );
            false -> xa_mod_gen_pin_clauses(al_cdr(Cls), D, al_cons(al_cons(al_car(Cls), D), Rem))
        end
    end.

%% Non-stripping pre-pass checking module privacy and `authcounts` before alias expansion or between macro waves.
xa_mod_chk_privs_pre(Forms) ->
    Mr = xa_mod_find_privmeta(Forms, nil, nil, nil, nil),
    case al_null(al_nth(0, Mr)) of
        true -> true;
        false ->
            _Ok = xa_mod_enforce_loop(Forms, al_nth(1, Mr), al_nth(2, Mr), al_nth(3, Mr), true, nil),
            true
    end.

%% Entry point running post-expansion module privacy and authorization enforcement whenever module metadata is present.
xa_mod_enforce_privs(Forms) ->
    xa_mod_enforce_privs_opts(Forms, true).

%% Extracts the function name symbol from either a plain symbol or a generic `(name tp1 ...)` header.
xa_def_hdr_name(Hdr) ->
    case is_atom(Hdr) of
        true -> Hdr;
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
            true -> al_car(Hdr);
            false -> nil
        end
    end.

%% Fast-path scan checking whether top-level forms or XIF metas contain any `(type ...)` alias definitions.
xa_ta_has_alias_p(Forms, Ifm) ->
    case (is_list(Forms) andalso Forms =/= []) of
        true -> F = al_car(Forms),
        case ((is_list(F) andalso F =/= []) andalso
            is_atom(al_car(F)) andalso
            (string:lowercase(al_str(al_car(F))) =:= "type")) of
            true -> true;
            false -> xa_ta_has_alias_p(al_cdr(Forms), Ifm)
        end;
        false -> case (is_list(Ifm) andalso Ifm =/= []) of
            true -> M = al_car(Ifm),
            case ((is_list(M) andalso M =/= []) andalso
                is_atom(al_car(M)) andalso
                (string:lowercase(al_str(al_car(M))) =:= "__xa_type_meta")) of
                true -> true;
                false -> xa_ta_has_alias_p(nil, al_cdr(Ifm))
            end;
            false -> nil
        end
    end.

%% Collects lowercased `struct`/`defstruct`/`data` and XIF meta type names with arities to detect alias collisions.
xa_ta_collect_sd_loop(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data")) of
                        true -> Hinfo = xa_parse_type_hdr(
                            al_nth(1, F),
                            case (Hn =:= "data") of
                                true -> "Data error";
                                false -> "Struct error"
                            end
                        ),
                        xa_ta_collect_sd_loop(
                            al_cdr(Forms),
                            xa_ta_sd_mark_nt(
                                al_nth(0, Hinfo),
                                xa_nt_carrier_p(F),
                                xa_avl_put(al_nth(0, Hinfo), al_nth(1, Hinfo), Acc)
                            )
                        );
                        false -> case al_truthy(xa_nt_meta_form_p(F)) of
                            true -> xa_ta_collect_sd_loop(
                                al_cdr(Forms),
                                xa_ta_sd_mark_nt(al_nth(1, F), true, xa_avl_put(al_nth(1, F), al_nth(2, F), Acc))
                            );
                            false -> case ((Hn =:= "__xa_struct_meta") orelse (Hn =:= "__xa_data_meta")) of
                                true -> Nt = case (al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(F))))) andalso is_number(al_nth(4, F))) of
                                    true -> al_nth(4, F);
                                    false -> 0
                                end,
                                xa_ta_collect_sd_loop(al_cdr(Forms), xa_avl_put(al_nth(1, F), Nt, Acc));
                                false -> xa_ta_collect_sd_loop(al_cdr(Forms), Acc)
                            end
                        end
                    end;
                false -> xa_ta_collect_sd_loop(al_cdr(Forms), Acc)
            end
    end.

%% Adds newtype name `nm` (when `nt-p`, for a carrier struct or a newtype record) to the reserved ` ?nts` name set of
%% `sdmap`, which tells `xa-ta-rw-type` a newtype from a declared struct; `xa-ta-put-decls` skips the key.
xa_ta_sd_mark_nt(Nm, NtP, Sdmap) ->
    case al_truthy(NtP) of
        true -> xa_avl_put(" ?nts", xa_avl_put(Nm, true, xa_sb_get_val(" ?nts", Sdmap)), Sdmap);
        false -> Sdmap
    end.

%% Validates that a `__xa_type_meta` type-parameter list is a proper list of distinct non-reserved strings.
%% An `!e` entry is an EFFECT parameter and is accepted under the same rules a `(type (Handler !e) ...)`
%% header parses, so a cross-unit effect-parameterized alias survives XIF/XAO interface validation.
xa_ta_valid_tparams_p(Tps, Seen) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> true;
        false -> case al_null((is_list(Tps) andalso Tps =/= [])) of
            true -> nil;
            false -> P = al_car(Tps),
            case al_null(is_list(P)) of
                true -> nil;
                false ->
                    Low = string:lowercase(P),
                    case ((al_len(P) =:= 0) orelse (string_find(P, "/", 0) >= 0)) of
                        true -> nil;
                        false -> case (al_at(P, 0) =:= 33) of
                            true -> En = case (al_len(Low) > 1) of
                                true -> al_sub(Low, 1, al_len(Low));
                                false -> ""
                            end,
                            case ((al_len(En) =:= 0) orelse
                                (En =:= "pure") orelse
                                al_truthy(xa_cap_name_valid_p(En)) orelse
                                al_truthy(xa_type_fbip_base_p(En)) orelse
                                (not al_null(xa_sb_has_p(Low, Seen)))) of
                                true -> nil;
                                false -> xa_ta_valid_tparams_p(al_cdr(Tps), xa_avl_put(Low, true, Seen))
                            end;
                            false -> case al_truthy(xa_prim_type_name_p(Low)) of
                                true -> nil;
                                false -> case (not al_null(xa_sb_has_p(Low, Seen))) of
                                    true -> nil;
                                    false -> xa_ta_valid_tparams_p(al_cdr(Tps), xa_avl_put(Low, true, Seen))
                                end
                            end
                        end
                    end
            end
        end
    end.

%% Validates the shape and invariants of an `(__xa_type_meta name arity tparams target [refined])` XIF record.
%% The optional 6th slot is the Wave-T12 refined-alias marker and may only be `t`: XIF1 carries an alias
%% TARGET but not its refinement predicate, so the marker is what lets an importing unit fail closed.
xa_ta_valid_meta_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(M)) of
                true ->
                    case ((xa_list_len(M) =:= 5) orelse
                        ((xa_list_len(M) =:= 6) andalso
                            ((al_nth(5, M) =:= true) orelse al_truthy(xa_ref_mark_shape_p(al_nth(5, M)))))) of
                        true ->
                            case is_atom(al_car(M)) of
                                true ->
                                    case (string:lowercase(al_str(al_car(M))) =:= "__xa_type_meta") of
                                        true ->
                                            begin
                                                Nm = al_nth(1, M),
                                                Ar = al_nth(2, M),
                                                Tps = al_nth(3, M),
                                                case is_list(Nm) of
                                                    true ->
                                                        case (al_len(Nm) > 0) of
                                                            true ->
                                                                case (not (al_at(Nm, 0) =:= 33)) of
                                                                    true ->
                                                                        case al_null(xa_builtin_type_name_p(string:lowercase(Nm))) of
                                                                            true ->
                                                                                case is_number(Ar) of
                                                                                    true ->
                                                                                        case al_truthy(xa_fixnum_fits(Ar)) of
                                                                                            true ->
                                                                                                case (Ar >= 0) of
                                                                                                    true ->
                                                                                                        case al_truthy(xa_ta_valid_tparams_p(Tps, nil)) of
                                                                                                            true ->
                                                                                                                (xa_list_len(Tps) =:= Ar);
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
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Seeds the type-alias table from sibling-module `(__xa_type_meta name arity tparams target)` XIF records,
%% rejecting malformed records, builtin hijacks, and struct/data collisions.
xa_ta_seed_metas(Ifm, Sdmap, Tamap) ->
    case (Ifm =:= nil orelse Ifm =:= []) of
        true -> Tamap;
        false ->
            M = al_car(Ifm),
            case ((is_list(M) andalso M =/= []) andalso
                is_atom(al_car(M)) andalso
                (string:lowercase(al_str(al_car(M))) =:= "__xa_type_meta")) of
                true ->
                    case al_null(xa_ta_valid_meta_p(M)) of
                        true -> error("Type error: malformed __xa_type_meta record");
                        false ->
                            Nm = string:lowercase(al_nth(1, M)),
                            Ent = case (xa_list_len(M) =:= 6) of
                                true -> [al_nth(2, M), al_nth(3, M), al_nth(4, M), al_nth(5, M)];
                                false -> [al_nth(2, M), al_nth(3, M), al_nth(4, M)]
                            end,
                            Prev = xa_avl_get(Nm, Tamap),
                            case (not al_null(xa_sb_has_p(Nm, Sdmap))) of
                                true -> error(("Type error: type alias " ++ (Nm ++ " conflicts with struct/data definition")));
                                false -> case ((not (Prev =:= nil orelse Prev =:= [])) andalso (not (al_cdr(Prev) =:= Ent))) of
                                    true -> error(("Type error: duplicate type alias " ++ Nm));
                                    false -> xa_ta_seed_metas(al_cdr(Ifm), Sdmap, xa_avl_put(Nm, Ent, Tamap))
                                end
                            end
                    end;
                false -> xa_ta_seed_metas(al_cdr(Ifm), Sdmap, Tamap)
            end
    end.

%% Collects and validates top-level `(type hdr target)` definitions, rejecting builtins, duplicates, and struct/data collisions.
xa_ta_collect_aliases(Forms, Sdmap, Tamap, Order) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Tamap, lists:reverse(Order));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "type")) of
                true ->
                    case (al_null(xa_proper_list_p(F)) orelse (not (xa_list_len(F) =:= 3))) of
                        true -> error("Type error: expected (type Name Target)");
                        false ->
                            Hinfo = xa_parse_type_hdr(al_nth(1, F), "Type error"),
                            Tname = al_nth(0, Hinfo),
                            Ar = al_nth(1, Hinfo),
                            Tps = al_nth(2, Hinfo),
                            Tgt = al_nth(2, F),
                            _Effok = xa_validate_tdecl_effs([Tgt], xa_hdr_effparams_only(Tps, nil)),
                            case ((al_len(Tname) =:= 0) orelse (al_at(Tname, 0) =:= 33)) of
                                true -> error(("Type error: invalid type alias name " ++ Tname));
                                false -> case (al_at(Tname, 0) =:= 32) of
                                    true -> xa_rec_chk_decl_name(Tname);
                                    false -> case al_truthy(xa_builtin_type_name_p(Tname)) of
                                        true -> error(("Type error: cannot redefine builtin type " ++ Tname));
                                        false -> case (not al_null(xa_sb_has_p(Tname, Tamap))) of
                                            true -> error(("Type error: duplicate type alias " ++ Tname));
                                            false -> case (not al_null(xa_sb_has_p(Tname, Sdmap))) of
                                                true -> error(("Type error: type alias " ++ (Tname ++ " conflicts with struct/data definition")));
                                                false -> xa_ta_collect_aliases(
                                                    al_cdr(Forms),
                                                    Sdmap,
                                                    xa_avl_put(Tname, [Ar, Tps, Tgt], Tamap),
                                                    al_cons(Tname, Order)
                                                )
                                            end
                                        end
                                    end
                                end
                            end
                    end;
                false -> xa_ta_collect_aliases(al_cdr(Forms), Sdmap, Tamap, Order)
            end
    end.

%% Builds an identity substitution map for enclosing generic type parameters so they shadow top-level type aliases.
xa_ta_tpset_submap(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false -> xa_ta_tpset_submap(al_cdr(Tps), xa_avl_put(al_car(Tps), al_sym(al_car(Tps)), Acc))
    end.

%% Zips formal type-alias parameters with already-expanded argument types into a fresh capture-avoiding substitution map.
xa_ta_bind_submap(Tps, Vals, Acc) ->
    case ((Tps =:= nil orelse Tps =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
        true -> Acc;
        false -> xa_ta_bind_submap(al_cdr(Tps), al_cdr(Vals), xa_avl_put(al_car(Tps), al_car(Vals), Acc))
    end.

%% Explicit-stack type-alias expander enforcing arity, capture-avoiding substitution (wrapping bare 0-arity
%% struct/data names inside alias bodies as `(struct Name)`), cycle detection, and a work bound: `steps0` starts at
%% minus the budget and every visited node (plus every alias application) counts one step until it passes 0.
xa_ta_exp_eval(Texpr, Submap, Vis, Sdmap, Tamap, Kstk, Steps0) ->
    Steps = (Steps0 + 1),
    xa_ta_exp_eval_at(Texpr, Submap, Vis, Sdmap, Tamap, Kstk, Steps).

%% Dispatch body of `xa-ta-exp-eval` for one node once its visit has been charged to `steps`.
xa_ta_exp_eval_at(Texpr, Submap, Vis, Sdmap, Tamap, Kstk, Steps) ->
    case (Steps > 0) of
        true -> error("Type error: type alias expansion limit exceeded");
        false -> case is_atom(Texpr) of
            true -> Low = string:lowercase(al_str(Texpr)),
            Shit = xa_avl_get(Low, Submap),
            case (not (Shit =:= nil orelse Shit =:= [])) of
                true -> xa_ta_exp_cont(al_cdr(Shit), Sdmap, Tamap, Kstk, Steps);
                false ->
                    Ent = xa_sb_get_val(Low, Tamap),
                    case (Ent =:= nil orelse Ent =:= []) of
                        true ->
                            Arity = case al_truthy(Vis) of
                                true -> xa_sb_get_val(Low, Sdmap);
                                false -> nil
                            end,
                            case (Arity =:= 0) of
                                true -> xa_ta_exp_cont([struct, Texpr], Sdmap, Tamap, Kstk, Steps);
                                false -> xa_ta_exp_cont(Texpr, Sdmap, Tamap, Kstk, Steps)
                            end;
                        false ->
                            _Fr = xa_ta_chk_foreign_refined(Low, Ent),
                            Ar = al_car(Ent),
                            Tgt = al_nth(2, Ent),
                            case (Ar > 0) of
                                true -> error(("Type error: Type alias " ++ (Low ++ (" expects " ++ (al_str(Ar) ++ case (Ar =:= 1) of
    true -> " type argument, got 0";
    false -> " type arguments, got 0"
end)))));
                                false -> case (not al_null(xa_sb_has_p(Low, Vis))) of
                                    true -> error(("Type error: cyclic type alias " ++ Low));
                                    false -> xa_ta_exp_eval(Tgt, nil, xa_avl_put(Low, true, Vis), Sdmap, Tamap, Kstk, (Steps + 1))
                                end
                            end
                    end
            end;
            false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
                al_truthy(xa_proper_list_p(Texpr)) andalso
                is_atom(al_car(Texpr))) of
                true -> Hd = al_car(Texpr),
                Hs = string:lowercase(al_str(Hd)),
                Args = al_cdr(Texpr),
                case ((Hs =:= "struct") orelse (Hs =:= "quote")) of
                    true -> xa_ta_exp_cont(Texpr, Sdmap, Tamap, Kstk, Steps);
                    false -> case (Hs =:= "fn") of
                        true -> Alen = xa_list_len(Args),
                        case (((Alen =:= 2) orelse (Alen =:= 3)) andalso al_truthy(xa_proper_list_p(al_car(Args)))) of
                            true ->
                                Fps = al_car(Args),
                                Fret = al_nth(1, Args),
                                Haseff = (Alen =:= 3),
                                Feff = case (Alen =:= 3) of
                                    true -> xa_ta_sub_eff(al_nth(2, Args), Submap);
                                    false -> nil
                                end,
                                case (Fps =:= nil orelse Fps =:= []) of
                                    true -> xa_ta_exp_eval(Fret, Submap, Vis, Sdmap, Tamap, al_cons([2, Hd, nil, Haseff, Feff], Kstk), Steps);
                                    false ->
                                        xa_ta_exp_eval(
                                            al_car(Fps),
                                            Submap,
                                            Vis,
                                            Sdmap,
                                            Tamap,
                                            al_cons([1, Hd, nil, al_cdr(Fps), Fret, Submap, Vis, Haseff, Feff], Kstk),
                                            Steps
                                        )
                                end;
                            false -> xa_ta_exp_cont(Texpr, Sdmap, Tamap, Kstk, Steps)
                        end;
                        false -> Ent_1 = xa_sb_get_val(Hs, Tamap),
                        case al_truthy(Ent_1) of
                            true -> _Fr_1 = xa_ta_chk_foreign_refined(Hs, Ent_1),
                            Ar_1 = al_car(Ent_1),
                            Tps = al_nth(1, Ent_1),
                            Tgt_1 = al_nth(2, Ent_1),
                            Got = xa_list_len(Args),
                            case (not (Ar_1 =:= Got)) of
                                true -> error(("Type error: Type alias " ++ (Hs ++ (" expects " ++ (al_str(Ar_1) ++ (case (Ar_1 =:= 1) of
    true -> " type argument, got ";
    false -> " type arguments, got "
end ++ al_str(Got)))))));
                                false -> case (not al_null(xa_sb_has_p(Hs, Vis))) of
                                    true -> error(("Type error: cyclic type alias " ++ Hs));
                                    false -> case (Args =:= nil orelse Args =:= []) of
                                        true -> xa_ta_exp_eval(Tgt_1, nil, xa_avl_put(Hs, true, Vis), Sdmap, Tamap, Kstk, (Steps + 1));
                                        false -> xa_ta_exp_eval(
                                            al_car(Args),
                                            Submap,
                                            Vis,
                                            Sdmap,
                                            Tamap,
                                            al_cons([3, Hs, Tps, Tgt_1, nil, al_cdr(Args), Submap, Vis], Kstk),
                                            (Steps + 1)
                                        )
                                    end
                                end
                            end;
                            false -> case (Args =:= nil orelse Args =:= []) of
                                true -> xa_ta_exp_cont(Texpr, Sdmap, Tamap, Kstk, Steps);
                                false -> xa_ta_exp_eval(
                                    al_car(Args),
                                    Submap,
                                    Vis,
                                    Sdmap,
                                    Tamap,
                                    al_cons([0, Hd, nil, al_cdr(Args), Submap, Vis], Kstk),
                                    Steps
                                )
                            end
                        end
                    end
                end;
                false -> xa_ta_exp_cont(Texpr, Sdmap, Tamap, Kstk, Steps)
            end
        end
    end.

%% Continuation machine for `xa-ta-exp-eval` rebuilding expanded type constructors, `fn` signatures, and alias instantiations
%% (a bottom `(4)` frame returns `(value . steps)` so callers can charge the work to a shared budget).
xa_ta_exp_cont(Val, Sdmap, Tamap, Kstk, Steps) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(2, Fr)),
                Todo = al_nth(3, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_ta_exp_cont(al_cons(al_nth(1, Fr), lists:reverse(Ndone)), Sdmap, Tamap, Rem, Steps);
                    false ->
                        xa_ta_exp_eval(
                            al_car(Todo),
                            al_nth(4, Fr),
                            al_nth(5, Fr),
                            Sdmap,
                            Tamap,
                            al_cons([0, al_nth(1, Fr), Ndone, al_cdr(Todo), al_nth(4, Fr), al_nth(5, Fr)], Rem),
                            Steps
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> Ndone_1 = al_cons(Val, al_nth(2, Fr)),
                    Todo_1 = al_nth(3, Fr),
                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                        true ->
                            xa_ta_exp_eval(
                                al_nth(4, Fr),
                                al_nth(5, Fr),
                                al_nth(6, Fr),
                                Sdmap,
                                Tamap,
                                al_cons([2, al_nth(1, Fr), lists:reverse(Ndone_1), al_nth(7, Fr), al_nth(8, Fr)], Rem),
                                Steps
                            );
                        false ->
                            xa_ta_exp_eval(
                                al_car(Todo_1),
                                al_nth(5, Fr),
                                al_nth(6, Fr),
                                Sdmap,
                                Tamap,
                                al_cons([
                                    1,
                                    al_nth(1, Fr),
                                    Ndone_1,
                                    al_cdr(Todo_1),
                                    al_nth(4, Fr),
                                    al_nth(5, Fr),
                                    al_nth(6, Fr),
                                    al_nth(7, Fr),
                                    al_nth(8, Fr)
                                ], Rem),
                                Steps
                            )
                    end;
                    false -> case (Kind =:= 2) of
                        true -> case al_truthy(al_nth(3, Fr)) of
                            true -> xa_ta_exp_cont([al_nth(1, Fr), al_nth(2, Fr), Val, al_nth(4, Fr)], Sdmap, Tamap, Rem, Steps);
                            false -> xa_ta_exp_cont([al_nth(1, Fr), al_nth(2, Fr), Val], Sdmap, Tamap, Rem, Steps)
                        end;
                        false -> case (Kind =:= 4) of
                            true -> al_cons(Val, Steps);
                            false -> Ndone_2 = al_cons(Val, al_nth(4, Fr)),
                            Todo_2 = al_nth(5, Fr),
                            case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                true ->
                                    Sub1 = xa_ta_bind_submap(al_nth(2, Fr), lists:reverse(Ndone_2), nil),
                                    xa_ta_exp_eval(
                                        al_nth(3, Fr),
                                        Sub1,
                                        xa_avl_put(al_nth(1, Fr), true, al_nth(7, Fr)),
                                        Sdmap,
                                        Tamap,
                                        Rem,
                                        (Steps + 1)
                                    );
                                false ->
                                    xa_ta_exp_eval(
                                        al_car(Todo_2),
                                        al_nth(6, Fr),
                                        al_nth(7, Fr),
                                        Sdmap,
                                        Tamap,
                                        al_cons([
                                            3,
                                            al_nth(1, Fr),
                                            al_nth(2, Fr),
                                            al_nth(3, Fr),
                                            Ndone_2,
                                            al_cdr(Todo_2),
                                            al_nth(6, Fr),
                                            al_nth(7, Fr)
                                        ], Rem),
                                        Steps
                                    )
                            end
                        end
                    end
                end
            end
    end.

%% Per-expansion type size/work cap (`tlim`): 2048 nodes in the Tier-1 sandbox (`nodelim` > 0), 100000 otherwise.
xa_ta_type_lim(Nodelim) ->
    case (Nodelim > 0) of
        true -> 2048;
        false -> 100000
    end.

%% Total budget for eagerly expanding every declared alias (used or not): the sandbox node limit, else 1000000.
xa_ta_total_lim(Nodelim) ->
    case (Nodelim > 0) of
        true -> Nodelim;
        false -> 1000000
    end.

%% Rejects an expanded type whose tree size (shared alias arguments counted once per occurrence) exceeds `lim`
%% nodes, so every later tree walk over it stays bounded; returns the node count otherwise.
xa_ta_chk_size(Etgt, Lim) ->
    N = case (is_list(Etgt) andalso Etgt =/= []) of
        true -> xa_mac_count_nodes_lim([Etgt], 0, Lim);
        false -> 1
    end,
    case (N > Lim) of
        true -> error("Type error: type alias expansion exceeds the type size budget");
        false -> N
    end.

%% Expands all type aliases inside a single surface type expression under active type-parameter shadowing `submap`,
%% bounding both the expansion work and the expanded tree size by `tlim`.
xa_ta_rw_type(Texpr, Submap, Sdmap, Tamap, Tlim) ->
    Et = xa_ta_exp_eval(Texpr, Submap, nil, Sdmap, Tamap, nil, (0 - Tlim)),
    _N = xa_ta_chk_size(Et, Tlim),
    Nts = xa_sb_get_val(" ?nts", Sdmap),
    case (Nts =:= nil orelse Nts =:= []) of
        true -> Et;
        false -> xa_ta_unwrap_nt(Et, Submap, Nts)
    end.

%% Gives back the nominal `N` for every `(struct N)` reference the expansion wrote for a newtype `N` of the name set
%% `nts`, unless a type variable of `submap` shadows `N` (there the reference keeps the newtype apart from the variable):
%% an alias naming a newtype stands for the newtype, as the bare name does, and not for its carrier struct.
xa_ta_unwrap_nt(Ty, Submap, Nts) ->
    case al_null((is_list(Ty) andalso Ty =/= [])) of
        true -> Ty;
        false -> case (is_atom(al_car(Ty)) andalso (al_str(al_car(Ty)) =:= "quote")) of
            true -> Ty;
            false -> case (is_atom(al_car(Ty)) andalso
                (string:lowercase(al_str(al_car(Ty))) =:= "struct") andalso
                al_pairp(al_cdr(Ty)) andalso
                al_null(al_cdr(al_cdr(Ty))) andalso
                is_atom(al_nth(1, Ty)) andalso
                (not al_null(al_nth(1, Ty)))) of
                true -> Low = string:lowercase(al_str(al_nth(1, Ty))),
                case (al_truthy(xa_sb_has_p(Low, Nts)) andalso al_null(xa_avl_get(Low, Submap))) of
                    true -> al_nth(1, Ty);
                    false -> Ty
                end;
                false -> xa_ta_unwrap_nt_list(Ty, Submap, Nts, nil)
            end
        end
    end.

%% Spine walk of `xa-ta-unwrap-nt`, preserving a dotted tail.
xa_ta_unwrap_nt_list(Xs, Submap, Nts, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_rev_prepend(Acc, Xs);
            false -> xa_ta_unwrap_nt_list(
                al_cdr(Xs),
                Submap,
                Nts,
                al_cons(xa_ta_unwrap_nt(al_car(Xs), Submap, Nts), Acc)
            )
        end
    end.

%% Validates a fully expanded type-alias target expression against declared types and the alias's own `tpset`.
xa_ta_check_target(Etgt, Declstbl, Tpset) ->
    _V = xa_norm_type_validate_loop([[Etgt]], Declstbl, nil, Tpset, nil),
    case is_atom(Etgt) of
        true -> S = string:lowercase(al_str(Etgt)),
        case ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33)) of
            true -> true;
            false -> case al_truthy(xa_prim_type_name_in_p(S, Declstbl, nil)) of
                true -> case ((S =:= "values") orelse
                    (S =:= "struct") orelse
                    (S =:= "data") orelse
                    (S =:= "type") orelse
                    (S =:= "module") orelse
                    (S =:= "import") orelse
                    (S =:= "t") orelse
                    (S =:= "nil") orelse
                    (S =:= "_") orelse
                    (S =:= "?") orelse
                    (S =:= "tuple")) of
                    true -> error(("Type error: invalid type alias target " ++ S));
                    false -> true
                end;
                false -> case ((not (Tpset =:= nil orelse Tpset =:= [])) andalso (not al_null(xa_sb_has_p(S, Tpset)))) of
                    true -> true;
                    false -> case (not al_null(xa_lookup_tdecl_info(S, Declstbl, nil))) of
                        true -> true;
                        false -> error(("Type error: unknown type " ++ S))
                    end
                end
            end
        end;
        false -> case (is_list(Etgt) andalso Etgt =/= []) of
            true -> true;
            false -> error(("Type error: invalid type alias target " ++ al_str(Etgt)))
        end
    end.

%% Eagerly expands every declared alias body to catch unused cycles/arity/unknown-type errors and builds `__xa_type_meta`
%% records. Expansion work plus expanded size of all aliases share one `budget` (each also capped by `tlim`), so even
%% unused declarations (`(type (D1 a) (D0 (D0 a)))` chains) fail fast before any tree walk over their targets.
xa_ta_validate_all(Order, Sdmap, Declstbl, Tamap, Strict, Tlim, Budget, Acc) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Order),
            Ent = xa_sb_get_val(Nm, Tamap),
            Ar = al_nth(0, Ent),
            Tps = al_nth(1, Ent),
            Tgt = al_nth(2, Ent),
            Tpset = xa_str_list_to_avl(Tps, nil),
            Sub0 = xa_ta_tpset_submap(Tps, nil),
            Vis0 = xa_avl_put(Nm, true, nil),
            Cap = case (Budget < Tlim) of
                true -> Budget;
                false -> Tlim
            end,
            R = xa_ta_exp_eval(Tgt, Sub0, Vis0, Sdmap, Tamap, [[4]], (0 - Cap)),
            Etgt = al_car(R),
            Used = (Cap + al_cdr(R)),
            Rest = (Budget - Used),
            N = xa_ta_chk_size(
                Etgt,
                case (Rest < Tlim) of
                    true -> Rest;
                    false -> Tlim
                end
            ),
            _Chk = case al_truthy(Strict) of
                true -> xa_ta_check_target(Etgt, Declstbl, Tpset);
                false -> true
            end,
            xa_ta_validate_all(
                al_cdr(Order),
                Sdmap,
                Declstbl,
                Tamap,
                Strict,
                Tlim,
                (Rest - N),
                al_cons(['__xa_type_meta', Nm, Ar, Tps, Etgt], Acc)
            )
    end.

%% Explicit-stack helper expanding alias types inside a list of expressions.
xa_ta_rw_expr_list(Xs, Submap, Sdmap, Tamap, Tlim, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_ta_rw_expr_cont(nil, Submap, Sdmap, Tamap, Tlim, Kstk);
        false -> xa_ta_rw_expr_eval(al_car(Xs), Submap, Sdmap, Tamap, Tlim, al_cons([0, nil, al_cdr(Xs)], Kstk))
    end.

%% Explicit-stack helper expanding alias types inside `case`/`match`/`recv-match` clause bodies while keeping keys/patterns intact.
xa_ta_rw_expr_clauses(Cls, Isrecv, Submap, Sdmap, Tamap, Tlim, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_ta_rw_expr_cont(nil, Submap, Sdmap, Tamap, Tlim, Kstk);
        false ->
            Cl0 = al_car(Cls),
            case al_null((is_list(Cl0) andalso Cl0 =/= [])) of
                true -> xa_ta_rw_expr_clauses(al_cdr(Cls), Isrecv, Submap, Sdmap, Tamap, Tlim, Kstk);
                false -> case (al_truthy(Isrecv) andalso
                    al_pairp(al_car(Cl0)) andalso
                    is_atom(al_car(al_car(Cl0))) andalso
                    (string:lowercase(al_str(al_car(al_car(Cl0)))) =:= ":after") andalso
                    al_pairp(al_cdr(al_car(Cl0)))) of
                    true -> xa_ta_rw_expr_eval(
                        al_nth(1, al_car(Cl0)),
                        Submap,
                        Sdmap,
                        Tamap,
                        Tlim,
                        al_cons([5, nil, al_cdr(Cls), al_cdr(Cl0), Isrecv], Kstk)
                    );
                    false -> xa_ta_rw_expr_list(
                        al_cdr(Cl0),
                        Submap,
                        Sdmap,
                        Tamap,
                        Tlim,
                        al_cons([4, nil, al_cdr(Cls), xa_ta_rw_pat(al_car(Cl0), Submap, Sdmap, Tamap, Tlim), Isrecv], Kstk)
                    )
                end
            end
    end.

%% Expands aliases in the typed binders and initializers of an `if-some` / `when-some` binding spec.
xa_ta_rw_some_spec(Spec, Submap, Sdmap, Tamap, Tlim) ->
    case ((is_list(Spec) andalso Spec =/= []) andalso is_atom(al_car(Spec))) of
        true -> al_cons(al_car(Spec), xa_ta_rw_some_inits(al_cdr(Spec), Submap, Sdmap, Tamap, Tlim, nil));
        false -> xa_ta_rw_some_ents(Spec, Submap, Sdmap, Tamap, Tlim, nil)
    end.

%% Rewrites initializer expressions of one binding entry.
xa_ta_rw_some_inits(Es, Submap, Sdmap, Tamap, Tlim, Acc) ->
    case al_null((is_list(Es) andalso Es =/= [])) of
        true -> xa_rev_prepend(Acc, Es);
        false ->
            xa_ta_rw_some_inits(
                al_cdr(Es),
                Submap,
                Sdmap,
                Tamap,
                Tlim,
                al_cons(xa_ta_rw_expr_eval(al_car(Es), Submap, Sdmap, Tamap, Tlim, nil), Acc)
            )
    end.

%% Rewrites binding-list entries: typed binder types as types, initializers as expressions.
xa_ta_rw_some_ents(Bs, Submap, Sdmap, Tamap, Tlim, Acc) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> xa_rev_prepend(Acc, Bs);
        false ->
            B = al_car(Bs),
            Nb = case (is_list(B) andalso B =/= []) of
                true -> al_cons(xa_ta_rw_bnd_lhs(B, Submap, Sdmap, Tamap, Tlim), xa_ta_rw_some_inits(al_cdr(B), Submap, Sdmap, Tamap, Tlim, nil));
                false -> B
            end,
            xa_ta_rw_some_ents(al_cdr(Bs), Submap, Sdmap, Tamap, Tlim, al_cons(Nb, Acc))
    end.

%% Expands aliases in the types of a clause pattern's type patterns and walks its record defaults as expressions.
xa_ta_rw_pat(Pat, Submap, Sdmap, Tamap, Tlim) ->
    case al_null(xa_mpat_pslots_p(Pat)) of
        true -> Pat;
        false -> xa_mpat_pfill(Pat, xa_ta_rw_pslots(xa_mpat_pslots(Pat), Submap, Sdmap, Tamap, Tlim, nil))
    end.

%% Rewrites pattern slots: types through `xa-ta-rw-type`, defaults through `xa-ta-rw-expr-eval`.
xa_ta_rw_pslots(Slots, Submap, Sdmap, Tamap, Tlim, Acc) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Slots),
            xa_ta_rw_pslots(
                al_cdr(Slots),
                Submap,
                Sdmap,
                Tamap,
                Tlim,
                al_cons(case (al_car(S) =:= "T") of
                    true -> xa_ta_rw_type(al_nth(1, S), Submap, Sdmap, Tamap, Tlim);
                    false -> xa_ta_rw_expr_eval(al_nth(1, S), Submap, Sdmap, Tamap, Tlim, nil)
                end, Acc)
            )
    end.

%% Rewrites a single `let`/`let*`/`par-let` binding LHS to expand any type alias in `((x T) init)`; a malformed typed
%% binder keeps its extra elements or dotted tail so `xa-mac-rw-bnd-type-in` still rejects it.
xa_ta_rw_bnd_lhs(B, Submap, Sdmap, Tamap, Tlim) ->
    case ((is_list(B) andalso B =/= []) andalso al_pairp(al_car(B)) andalso al_pairp(al_cdr(al_car(B)))) of
        true -> [al_car(al_car(B)) | al_cons(xa_ta_rw_type(al_nth(1, al_car(B)), Submap, Sdmap, Tamap, Tlim), al_cdr(al_cdr(al_car(B))))];
        false -> case (is_list(B) andalso B =/= []) of
            true -> al_car(B);
            false -> B
        end
    end.

%% Tests whether a binding list holds only proper untyped `(name init)` pairs, which `xa-ta-rw-expr-eval` rebuilds
%% unchanged (a typed `((x T) init)` binder or any other shape may be rewritten or rejected).
xa_ta_rw_bnds_plain_p(Bnds) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> nil;
            false -> B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso
                al_pairp(al_cdr(B)) andalso
                al_null(al_cdr(al_cdr(B))) andalso
                (not (al_pairp(al_car(B)) andalso al_pairp(al_cdr(al_car(B)))))) of
                true -> xa_ta_rw_bnds_plain_p(al_cdr(Bnds));
                false -> nil
            end
        end
    end.

%% Compound-expression step of `xa-rw-need-loop` mode 1, dispatching on the head exactly as `xa-ta-rw-expr-eval` does
%% (symbols are interned case-folded); every form that can carry a type (typed binders, `lambda`, `mv-let`, `bind`,
%% `recv-match`) counts as needing the rewrite.
xa_ta_rw_need_expr(X, Kind, Rest, Stk) ->
    Hd = al_car(X),
    Args = al_cdr(X),
    case al_null(is_atom(Hd)) of
        true -> xa_rw_need_loop(0, X, xa_rw_need_push(Kind, Rest, Stk), 1);
        false ->
            case Hd of
                AlCase_1 when AlCase_1 =:= quote; AlCase_1 =:= quasiquote -> xa_rw_need_loop(Kind, Rest, Stk, 1);
                AlCase_2 when AlCase_2 =:= 'let'; AlCase_2 =:= 'let*' -> xa_ta_rw_need_let(Args, Kind, Rest, Stk);
                'par-let' -> case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xa_mod_bnds_pair_list_p(al_car(Args)))) of
                    true -> xa_ta_rw_need_let(Args, Kind, Rest, Stk);
                    false -> xa_rw_need_loop(0, Args, xa_rw_need_push(Kind, Rest, Stk), 1)
                end;
                AlCase_3 when AlCase_3 =:= lambda; AlCase_3 =:= 'mv-let'; AlCase_3 =:= bind -> case (is_list(Args) andalso Args =/= []) of
                    true -> true;
                    false -> xa_rw_need_loop(Kind, Rest, Stk, 1)
                end;
                'cond' -> case (Args =:= nil orelse Args =:= []) of
                    true -> xa_rw_need_loop(Kind, Rest, Stk, 1);
                    false -> xa_rw_need_loop(2, Args, xa_rw_need_push(Kind, Rest, Stk), 1)
                end;
                AlCase_4 when AlCase_4 =:= 'case'; AlCase_4 =:= match -> case (is_list(Args) andalso Args =/= []) of
                    true -> xa_rw_need_loop(4, Args, xa_rw_need_push(Kind, Rest, Stk), 1);
                    false -> xa_rw_need_loop(Kind, Rest, Stk, 1)
                end;
                'recv-match' -> true;
                _ -> Hn = al_str(Hd),
                case al_truthy(xa_str_in(Hn, "if-some", "when-some", "if-match", "when-match")) of
                    true -> true;
                    false -> case (Hn =:= "__xa_vec_lit") of
                        true -> xa_rw_need_loop(Kind, Rest, Stk, 1);
                        false -> case (Hn =:= "__xa_setq") of
                            true -> case (is_list(Args) andalso Args =/= []) of
                                true -> xa_rw_need_loop(0, al_cdr(Args), xa_rw_need_push(Kind, Rest, Stk), 1);
                                false -> xa_rw_need_loop(Kind, Rest, Stk, 1)
                            end;
                            false -> xa_rw_need_loop(0, Args, xa_rw_need_push(Kind, Rest, Stk), 1)
                        end
                    end
                end
            end
    end.

%% `let`/`let*`/`par-let` step of `xa-ta-rw-need-expr`: plain bindings are scanned (initializers, then the body),
%% anything else needs the rewrite.
xa_ta_rw_need_let(Args, Kind, Rest, Stk) ->
    case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xa_ta_rw_bnds_plain_p(al_car(Args)))) of
        true ->
            xa_rw_need_loop(
                1,
                al_car(Args),
                xa_rw_need_push(0, al_cdr(Args), xa_rw_need_push(Kind, Rest, Stk)),
                1
            );
        false -> true
    end.

%% Explicit-stack expression walker expanding type aliases in typed `let`/`let*`/`par-let` bindings across function bodies.
xa_ta_rw_expr_eval(Expr, Submap, Sdmap, Tamap, Tlim, Kstk) ->
    case al_null((is_list(Expr) andalso Expr =/= [])) of
        true -> xa_ta_rw_expr_cont(Expr, Submap, Sdmap, Tamap, Tlim, Kstk);
        false ->
            Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_ta_rw_expr_list(Expr, Submap, Sdmap, Tamap, Tlim, Kstk);
                false ->
                    Hn = string:lowercase(al_str(Hd)),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit") orelse (Hn =:= "quasiquote")) of
                        true -> xa_ta_rw_expr_cont(Expr, Submap, Sdmap, Tamap, Tlim, Kstk);
                        false -> case ((Hn =:= "let") orelse
                            (Hn =:= "let*") orelse
                            ((Hn =:= "par-let") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_truthy(xa_mod_bnds_pair_list_p(al_car(Args))))) of
                            true -> Bnds = al_car(Args),
                            Body = al_cdr(Args),
                            case (Bnds =:= nil orelse Bnds =:= []) of
                                true -> xa_ta_rw_expr_list(Body, Submap, Sdmap, Tamap, Tlim, al_cons([1, [Hd, nil]], Kstk));
                                false ->
                                    B0 = al_car(Bnds),
                                    Nlhs = xa_ta_rw_bnd_lhs(B0, Submap, Sdmap, Tamap, Tlim),
                                    xa_ta_rw_expr_eval(
                                        al_nth(1, B0),
                                        Submap,
                                        Sdmap,
                                        Tamap,
                                        Tlim,
                                        al_cons([2, Hd, nil, al_cdr(Bnds), Body, Nlhs], Kstk)
                                    )
                            end;
                            false -> case (Hn =:= "lambda") of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        Lh = xa_parse_lambda_hdr(Args),
                                        Nps = xa_ta_rw_params(al_nth(0, Lh), Submap, Sdmap, Tamap, Tlim, nil),
                                        Pfx = case al_truthy(al_nth(2, Lh)) of
                                            true -> [Hd, Nps, '->', xa_ta_rw_type(al_nth(3, Lh), Submap, Sdmap, Tamap, Tlim)];
                                            false -> [Hd, Nps]
                                        end,
                                        xa_ta_rw_expr_list(al_nth(4, Lh), Submap, Sdmap, Tamap, Tlim, al_cons([1, Pfx], Kstk));
                                    false -> xa_ta_rw_expr_cont(Expr, Submap, Sdmap, Tamap, Tlim, Kstk)
                                end;
                                false -> case (al_truthy(xa_str_in(Hn, "if-some", "when-some")) andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> xa_ta_rw_expr_list(
                                        al_cdr(Args),
                                        Submap,
                                        Sdmap,
                                        Tamap,
                                        Tlim,
                                        al_cons([1, [Hd, xa_ta_rw_some_spec(al_car(Args), Submap, Sdmap, Tamap, Tlim)]], Kstk)
                                    );
                                    false -> case (al_truthy(xa_str_in(Hn, "if-match", "when-match")) andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> xa_ta_rw_expr_list(
                                            al_cdr(Args),
                                            Submap,
                                            Sdmap,
                                            Tamap,
                                            Tlim,
                                            al_cons([1, [Hd, xa_ta_rw_pat(al_car(Args), Submap, Sdmap, Tamap, Tlim)]], Kstk)
                                        );
                                        false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                true ->
                                                    Nps_1 = xa_ta_rw_params(al_car(Args), Submap, Sdmap, Tamap, Tlim, nil),
                                                    xa_ta_rw_expr_list(al_cdr(Args), Submap, Sdmap, Tamap, Tlim, al_cons([1, [Hd, Nps_1]], Kstk));
                                                false -> xa_ta_rw_expr_cont(Expr, Submap, Sdmap, Tamap, Tlim, Kstk)
                                            end;
                                            false -> case (Hn =:= "__xa_setq") of
                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                    true -> xa_ta_rw_expr_list(al_cdr(Args), Submap, Sdmap, Tamap, Tlim, al_cons([1, [Hd, al_car(Args)]], Kstk));
                                                    false -> xa_ta_rw_expr_cont(Expr, Submap, Sdmap, Tamap, Tlim, Kstk)
                                                end;
                                                false -> case (Hn =:= "cond") of
                                                    true -> case (Args =:= nil orelse Args =:= []) of
                                                        true -> xa_ta_rw_expr_cont(Expr, Submap, Sdmap, Tamap, Tlim, Kstk);
                                                        false ->
                                                            xa_ta_rw_expr_list(
                                                                al_car(Args),
                                                                Submap,
                                                                Sdmap,
                                                                Tamap,
                                                                Tlim,
                                                                [[3, nil, al_cdr(Args)] | al_cons([1, [Hd]], Kstk)]
                                                            )
                                                    end;
                                                    false -> case ((Hn =:= "case") orelse (Hn =:= "match")) of
                                                        true -> case (is_list(Args) andalso Args =/= []) of
                                                            true -> xa_ta_rw_expr_eval(al_car(Args), Submap, Sdmap, Tamap, Tlim, al_cons([6, Hd, al_cdr(Args)], Kstk));
                                                            false -> xa_ta_rw_expr_cont(Expr, Submap, Sdmap, Tamap, Tlim, Kstk)
                                                        end;
                                                        false -> case (Hn =:= "recv-match") of
                                                            true -> xa_ta_rw_expr_clauses(Args, true, Submap, Sdmap, Tamap, Tlim, al_cons([1, [Hd]], Kstk));
                                                            false -> xa_ta_rw_expr_list(Args, Submap, Sdmap, Tamap, Tlim, al_cons([1, [Hd]], Kstk))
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

%% Continuation machine for `xa-ta-rw-expr-eval` reconstructing rewritten expression trees.
xa_ta_rw_expr_cont(Val, Submap, Sdmap, Tamap, Tlim, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(1, Fr)),
                Todo = al_nth(2, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_ta_rw_expr_cont(lists:reverse(Ndone), Submap, Sdmap, Tamap, Tlim, Rem);
                    false -> xa_ta_rw_expr_eval(al_car(Todo), Submap, Sdmap, Tamap, Tlim, al_cons([0, Ndone, al_cdr(Todo)], Rem))
                end;
                false -> case (Kind =:= 1) of
                    true -> xa_ta_rw_expr_cont(xa_append_fast(al_nth(1, Fr), Val), Submap, Sdmap, Tamap, Tlim, Rem);
                    false -> case (Kind =:= 2) of
                        true -> Hd = al_nth(1, Fr),
                        Ndone_1 = al_cons([al_nth(5, Fr), Val], al_nth(2, Fr)),
                        Btodo = al_nth(3, Fr),
                        Body = al_nth(4, Fr),
                        case (Btodo =:= nil orelse Btodo =:= []) of
                            true ->
                                xa_ta_rw_expr_list(
                                    Body,
                                    Submap,
                                    Sdmap,
                                    Tamap,
                                    Tlim,
                                    al_cons([1, [Hd, lists:reverse(Ndone_1)]], Rem)
                                );
                            false ->
                                Bn = al_car(Btodo),
                                Nlhs = xa_ta_rw_bnd_lhs(Bn, Submap, Sdmap, Tamap, Tlim),
                                xa_ta_rw_expr_eval(
                                    al_nth(1, Bn),
                                    Submap,
                                    Sdmap,
                                    Tamap,
                                    Tlim,
                                    al_cons([2, Hd, Ndone_1, al_cdr(Btodo), Body, Nlhs], Rem)
                                )
                        end;
                        false -> case (Kind =:= 3) of
                            true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                            Todo_1 = al_nth(2, Fr),
                            case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                                true -> xa_ta_rw_expr_cont(lists:reverse(Ndone_2), Submap, Sdmap, Tamap, Tlim, Rem);
                                false ->
                                    xa_ta_rw_expr_list(
                                        al_car(Todo_1),
                                        Submap,
                                        Sdmap,
                                        Tamap,
                                        Tlim,
                                        al_cons([3, Ndone_2, al_cdr(Todo_1)], Rem)
                                    )
                            end;
                            false -> case (Kind =:= 4) of
                                true -> Ndone_3 = al_cons(al_cons(al_nth(3, Fr), Val), al_nth(1, Fr)),
                                Todo_2 = al_nth(2, Fr),
                                Isrecv = al_nth(4, Fr),
                                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                    true -> xa_ta_rw_expr_cont(lists:reverse(Ndone_3), Submap, Sdmap, Tamap, Tlim, Rem);
                                    false ->
                                        Nxt = al_car(Todo_2),
                                        case (al_truthy(Isrecv) andalso
                                            al_pairp(al_car(Nxt)) andalso
                                            is_atom(al_car(al_car(Nxt))) andalso
                                            (string:lowercase(al_str(al_car(al_car(Nxt)))) =:= ":after") andalso
                                            al_pairp(al_cdr(al_car(Nxt)))) of
                                            true ->
                                                xa_ta_rw_expr_eval(
                                                    al_nth(1, al_car(Nxt)),
                                                    Submap,
                                                    Sdmap,
                                                    Tamap,
                                                    Tlim,
                                                    al_cons([5, Ndone_3, al_cdr(Todo_2), al_cdr(Nxt), Isrecv], Rem)
                                                );
                                            false ->
                                                xa_ta_rw_expr_list(
                                                    al_cdr(Nxt),
                                                    Submap,
                                                    Sdmap,
                                                    Tamap,
                                                    Tlim,
                                                    al_cons([4, Ndone_3, al_cdr(Todo_2), xa_ta_rw_pat(al_car(Nxt), Submap, Sdmap, Tamap, Tlim), Isrecv], Rem)
                                                )
                                        end
                                end;
                                false -> case (Kind =:= 5) of
                                    true -> xa_ta_rw_expr_list(
                                        al_nth(3, Fr),
                                        Submap,
                                        Sdmap,
                                        Tamap,
                                        Tlim,
                                        al_cons([4, al_nth(1, Fr), al_nth(2, Fr), [':after', Val], al_nth(4, Fr)], Rem)
                                    );
                                    false -> xa_ta_rw_expr_clauses(
                                        al_nth(2, Fr),
                                        nil,
                                        Submap,
                                        Sdmap,
                                        Tamap,
                                        Tlim,
                                        al_cons([1, [al_nth(1, Fr), Val]], Rem)
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Expands type aliases across a function's formal parameter types and any inline refinement predicates; any other
%% shape (extra elements, a dotted entry, a bare-symbol or dotted list tail) is kept verbatim for the later checks.
xa_ta_rw_params(Ps, Submap, Sdmap, Tamap, Tlim, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> xa_rev_prepend(Acc, Ps);
            false -> P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true ->
                    Nt = xa_ta_rw_type(al_nth(1, P), Submap, Sdmap, Tamap, Tlim),
                    Tl = al_cdr(al_cdr(P)),
                    xa_ta_rw_params(
                        al_cdr(Ps),
                        Submap,
                        Sdmap,
                        Tamap,
                        Tlim,
                        al_cons(case (is_list(Tl) andalso Tl =/= []) of
                            true -> [al_car(P) | [Nt | al_cons(xa_ta_rw_expr_eval(al_car(Tl), Submap, Sdmap, Tamap, Tlim, nil), al_cdr(Tl))]];
                            false -> [al_car(P) | al_cons(Nt, Tl)]
                        end, Acc)
                    );
                false -> xa_ta_rw_params(al_cdr(Ps), Submap, Sdmap, Tamap, Tlim, al_cons(P, Acc))
            end
        end
    end.

%% Expands type aliases in a `->` return annotation, separating `(Type (pred result ...))` refinements from parameterized types.
%% A quoted datum is a singleton type, never a predicate (`xa-split-ret-refinement-tp`), so `(Port 'foo)` stays the type
%% application the alias arity check rejects instead of expanding to `(i64 'foo)`.
xa_ta_rw_ret(Rawret, Submap, Sdmap, Tamap, Tlim) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xa_proper_list_p(Rawret)) andalso
        al_pairp(al_cdr(Rawret)) andalso
        al_null(al_cdr(al_cdr(Rawret))) andalso
        al_pairp(al_nth(1, Rawret)) andalso
        al_null(xa_sym_type_quote_p(al_nth(1, Rawret)))) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_nth(1, Rawret),
            ResIsTp = ((not (Submap =:= nil orelse Submap =:= [])) andalso
                (not al_null(xa_sb_has_p("result", Submap)))),
            MentRes = case (ResIsTp =:= nil orelse ResIsTp =:= []) of
                true ->
                    xa_ret_mentions_result_p(P0);
                false -> nil
            end,
            case is_atom(T0) of
                true ->
                    Ts = string:lowercase(al_str(T0)),
                    case (al_truthy(xa_xif_lenvec_ret_p(Rawret)) orelse
                        (Ts =:= "values") orelse
                        (Ts =:= "fn") orelse
                        (Ts =:= "struct") orelse
                        (Ts =:= "?") orelse
                        (Ts =:= "tuple")) of
                        true -> xa_ta_rw_type(Rawret, Submap, Sdmap, Tamap, Tlim);
                        false -> case (not al_null(xa_avl_get(Ts, Tamap))) of
                            true -> Ar = al_nth(0, al_cdr(xa_avl_get(Ts, Tamap))),
                            case ((Ar =:= 1) andalso (MentRes =:= nil orelse MentRes =:= [])) of
                                true -> xa_ta_rw_type(Rawret, Submap, Sdmap, Tamap, Tlim);
                                false ->
                                    [
                                        xa_ta_rw_type(T0, Submap, Sdmap, Tamap, Tlim),
                                        xa_ta_rw_expr_eval(P0, Submap, Sdmap, Tamap, Tlim, nil)
                                    ]
                            end;
                            false -> case (not al_null(xa_avl_get(Ts, Sdmap))) of
                                true -> Ar_1 = al_cdr(xa_avl_get(Ts, Sdmap)),
                                case ((Ar_1 =:= 1) andalso (MentRes =:= nil orelse MentRes =:= [])) of
                                    true -> xa_ta_rw_type(Rawret, Submap, Sdmap, Tamap, Tlim);
                                    false ->
                                        [
                                            xa_ta_rw_type(T0, Submap, Sdmap, Tamap, Tlim),
                                            xa_ta_rw_expr_eval(P0, Submap, Sdmap, Tamap, Tlim, nil)
                                        ]
                                end;
                                false -> case ((Ts =:= "list") orelse
                                    (Ts =:= "vec") orelse
                                    (Ts =:= "pvec") orelse
                                    (Ts =:= "!vec") orelse
                                    (Ts =:= "future") orelse
                                    (Ts =:= "pid")) of
                                    true -> case (al_truthy(MentRes) orelse al_truthy(xa_ret_pred_head_ctx_p(P0, [ta, Sdmap, Tamap]))) of
                                        true ->
                                            [
                                                xa_ta_rw_type(T0, Submap, Sdmap, Tamap, Tlim),
                                                xa_ta_rw_expr_eval(P0, Submap, Sdmap, Tamap, Tlim, nil)
                                            ];
                                        false -> xa_ta_rw_type(Rawret, Submap, Sdmap, Tamap, Tlim)
                                    end;
                                    false -> [
                                        xa_ta_rw_type(T0, Submap, Sdmap, Tamap, Tlim),
                                        xa_ta_rw_expr_eval(P0, Submap, Sdmap, Tamap, Tlim, nil)
                                    ]
                                end
                            end
                        end
                    end;
                false ->
                    [
                        xa_ta_rw_type(T0, Submap, Sdmap, Tamap, Tlim),
                        xa_ta_rw_expr_eval(P0, Submap, Sdmap, Tamap, Tlim, nil)
                    ]
            end;
        false -> xa_ta_rw_type(Rawret, Submap, Sdmap, Tamap, Tlim)
    end.

%% Expands type aliases across `struct`/`defstruct` or ADT variant field type annotations and, as `xa-ta-rw-params` does
%% for a parameter, inside a `(field T pred)` invariant, whose nested `(lambda ((a Pos)) ...)` otherwise reached the
%% generated constructor and accessor contracts with `Pos` unexpanded ("got struct:pos" under `--check-contracts`).
%% Extra spec elements and an improper tail stay verbatim so `xa-mac-validate-fields` still rejects them after this pass.
xa_ta_rw_struct_fields(Fields, Submap, Sdmap, Tamap, Tlim, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Fields) andalso Fields =/= [])) of
            true -> xa_rev_prepend(Acc, Fields);
            false -> Sp = al_car(Fields),
            case ((is_list(Sp) andalso Sp =/= []) andalso al_pairp(al_cdr(Sp))) of
                true ->
                    Nt = xa_ta_rw_type(al_nth(1, Sp), Submap, Sdmap, Tamap, Tlim),
                    Tl = al_cdr(al_cdr(Sp)),
                    xa_ta_rw_struct_fields(
                        al_cdr(Fields),
                        Submap,
                        Sdmap,
                        Tamap,
                        Tlim,
                        al_cons(case (is_list(Tl) andalso Tl =/= []) of
                            true -> [al_car(Sp) | [Nt | al_cons(xa_ta_rw_expr_eval(al_car(Tl), Submap, Sdmap, Tamap, Tlim, nil), al_cdr(Tl))]];
                            false -> [al_car(Sp) | al_cons(Nt, Tl)]
                        end, Acc)
                    );
                false -> xa_ta_rw_struct_fields(al_cdr(Fields), Submap, Sdmap, Tamap, Tlim, al_cons(Sp, Acc))
            end
        end
    end.

%% Expands type aliases across all variant field lists of a `data` declaration, auto-promoting bare 0-arity
%% declared/alias/builtin/type-param fields first (an improper variant or field tail is kept verbatim).
xa_ta_rw_data_vars(Vars, Declstbl, Tpset, Submap, Sdmap, Tamap, Tlim, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Vars) andalso Vars =/= [])) of
            true -> xa_rev_prepend(Acc, Vars);
            false -> V = al_car(Vars),
            case (is_list(V) andalso V =/= []) of
                true ->
                    Fspecs = xa_mac_rewrite_fields_type_promote(al_cdr(V), Declstbl, Tpset, nil),
                    xa_ta_rw_data_vars(
                        al_cdr(Vars),
                        Declstbl,
                        Tpset,
                        Submap,
                        Sdmap,
                        Tamap,
                        Tlim,
                        al_cons(al_cons(al_car(V), xa_ta_rw_struct_fields(Fspecs, Submap, Sdmap, Tamap, Tlim, nil)), Acc)
                    );
                false -> xa_ta_rw_data_vars(al_cdr(Vars), Declstbl, Tpset, Submap, Sdmap, Tamap, Tlim, al_cons(V, Acc))
            end
        end
    end.

%% Populates a temporary `__typ_decl:` lookup table from struct/data/alias maps for single-field struct parsing.
xa_ta_put_decls(Ks, Src, Ista, Stbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Stbl;
        false -> case (al_car(Ks) =:= " ?nts") of
            true -> xa_ta_put_decls(al_cdr(Ks), Src, Ista, Stbl);
            false -> K = al_car(Ks),
            V = al_cdr(xa_avl_get(K, Src)),
            Ar = case al_truthy(Ista) of
                true -> al_nth(0, V);
                false -> V
            end,
            xa_ta_put_decls(al_cdr(Ks), Src, Ista, xa_avl_put(("__typ_decl:" ++ K), [true, Ar, nil], Stbl))
        end
    end.

%% Top-level type-alias expansion driver: strips `(type ...)` forms and expands aliases in all type positions.
xa_ta_rw_top_loop(Forms, Sdmap, Declstbl, Tamap, Tlim, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "type") of
                        true -> xa_ta_rw_top_loop(al_cdr(Forms), Sdmap, Declstbl, Tamap, Tlim, Acc);
                        false -> case ((Hn =:= "export") orelse
                            (Hn =:= "extern-c") orelse
                            (Hn =:= "export-c") orelse
                            (Hn =:= "__xa_mod_priv_meta") orelse
                            (Hn =:= "__xa_struct_meta") orelse
                            (Hn =:= "__xa_data_meta") orelse
                            (Hn =:= "__xa_type_meta") orelse
                            (Hn =:= "__xa_newtype_meta")) of
                            true -> xa_ta_rw_top_loop(al_cdr(Forms), Sdmap, Declstbl, Tamap, Tlim, al_cons(F, Acc));
                            false -> case (Hn =:= "__xa_mod_top") of
                                true -> Ni = xa_ta_rw_expr_eval(al_nth(2, F), nil, Sdmap, Tamap, Tlim, nil),
                                xa_ta_rw_top_loop(
                                    al_cdr(Forms),
                                    Sdmap,
                                    Declstbl,
                                    Tamap,
                                    Tlim,
                                    al_cons(['__xa_mod_top', al_nth(1, F), Ni], Acc)
                                );
                                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                    true -> Hdr = al_nth(1, F),
                                    Hinfo = xa_parse_type_hdr(Hdr, "Struct error"),
                                    Tps = al_nth(2, Hinfo),
                                    Tpset = xa_str_list_to_avl(Tps, nil),
                                    Sub0 = xa_ta_tpset_submap(Tps, nil),
                                    Fields0 = xa_mac_struct_fields_in_with(F, Declstbl, Tpset),
                                    Fields = xa_mac_rewrite_fields_type_promote(Fields0, Declstbl, Tpset, nil),
                                    Nfields = xa_ta_rw_struct_fields(Fields, Sub0, Sdmap, Tamap, Tlim, nil),
                                    xa_ta_rw_top_loop(
                                        al_cdr(Forms),
                                        Sdmap,
                                        Declstbl,
                                        Tamap,
                                        Tlim,
                                        al_cons([al_car(F) | al_cons(Hdr, Nfields)], Acc)
                                    );
                                    false -> case (Hn =:= "data") of
                                        true -> Hdr_1 = al_nth(1, F),
                                        Hinfo_1 = xa_parse_type_hdr(Hdr_1, "Data error"),
                                        Tps_1 = al_nth(2, Hinfo_1),
                                        Tpset_1 = xa_str_list_to_avl(Tps_1, nil),
                                        Sub0_1 = xa_ta_tpset_submap(Tps_1, nil),
                                        Nvs = xa_ta_rw_data_vars(al_cdr(al_cdr(F)), Declstbl, Tpset_1, Sub0_1, Sdmap, Tamap, Tlim, nil),
                                        xa_ta_rw_top_loop(
                                            al_cdr(Forms),
                                            Sdmap,
                                            Declstbl,
                                            Tamap,
                                            Tlim,
                                            al_cons([al_car(F) | al_cons(Hdr_1, Nvs)], Acc)
                                        );
                                        false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                            true -> Hdr_2 = al_nth(1, F),
                                            Tps_2 = case (is_list(Hdr_2) andalso Hdr_2 =/= []) of
                                                true -> al_nth(2, xa_parse_fn_hdr(Hdr_2, "Function error"));
                                                false -> nil
                                            end,
                                            Sub0_2 = xa_ta_tpset_submap(Tps_2, nil),
                                            Nps = xa_ta_rw_params(al_nth(2, F), Sub0_2, Sdmap, Tamap, Tlim, nil),
                                            Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
                                            Hasret = al_nth(0, Sig),
                                            Nret = case al_truthy(Hasret) of
                                                true -> xa_ta_rw_ret(al_nth(1, Sig), Sub0_2, Sdmap, Tamap, Tlim);
                                                false -> nil
                                            end,
                                            Hascap = al_nth(2, Sig),
                                            Rawcap = al_nth(3, Sig),
                                            Body = al_nth(4, Sig),
                                            Nbody = case al_truthy(xa_rw_need_loop(0, Body, nil, 1)) of
                                                true -> xa_ta_rw_expr_list(Body, Sub0_2, Sdmap, Tamap, Tlim, nil);
                                                false -> Body
                                            end,
                                            Withcap = case al_truthy(Hascap) of
                                                true -> al_cons(Rawcap, Nbody);
                                                false -> Nbody
                                            end,
                                            Nrest = case al_truthy(Hasret) of
                                                true -> ['->' | al_cons(Nret, Withcap)];
                                                false -> Withcap
                                            end,
                                            xa_ta_rw_top_loop(
                                                al_cdr(Forms),
                                                Sdmap,
                                                Declstbl,
                                                Tamap,
                                                Tlim,
                                                al_cons([al_car(F) | [Hdr_2 | al_cons(Nps, Nrest)]], Acc)
                                            );
                                            false -> xa_ta_rw_top_loop(
                                                al_cdr(Forms),
                                                Sdmap,
                                                Declstbl,
                                                Tamap,
                                                Tlim,
                                                al_cons(xa_ta_rw_expr_eval(F, nil, Sdmap, Tamap, Tlim, nil), Acc)
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_ta_rw_top_loop(al_cdr(Forms), Sdmap, Declstbl, Tamap, Tlim, al_cons(F, Acc))
            end
    end.

%% Expands all local and XIF-seeded type aliases across `forms` before struct/data collection and macro expansion.
xa_expand_type_aliases_if(Forms, Ifm) ->
    xa_expand_type_aliases_lim(Forms, Ifm, 0).

%% Alias expansion under the size/work budgets selected by `nodelim` (> 0 in the Tier-1 sandbox, 0 for trusted builds),
%% after refinement desugaring has turned every refined alias into a plain alias plus inline refinements.
xa_expand_type_aliases_lim(Forms, Ifm, Nodelim) ->
    xa_ta_expand_lim_d(xa_ref_desugar_if(Forms, Ifm), Ifm, Nodelim).

%% Desugared worker of `xa-expand-type-aliases-lim`: collects, validates and expands the unit's plain aliases.
xa_ta_expand_lim_d(Forms, Ifm, Nodelim) ->
    case al_null(xa_ta_has_alias_p(Forms, Ifm)) of
        true -> Forms;
        false ->
            Sdmap = xa_ta_collect_sd_loop(Ifm, xa_ta_collect_sd_loop(Forms, nil)),
            Ta0 = xa_ta_seed_metas(Ifm, Sdmap, nil),
            Col = xa_ta_collect_aliases(Forms, Sdmap, Ta0, nil),
            Tamap = al_car(Col),
            Order = al_cdr(Col),
            Tlim = xa_ta_type_lim(Nodelim),
            Dst0 = xa_ta_put_decls(xa_avl_keys_stk([Sdmap], nil), Sdmap, nil, nil),
            Dst1 = xa_ta_put_decls(xa_avl_keys_stk([Tamap], nil), Tamap, true, Dst0),
            Tmetas = xa_ta_validate_all(Order, Sdmap, Dst0, Tamap, true, Tlim, xa_ta_total_lim(Nodelim), nil),
            xa_append_fast(Tmetas, xa_ta_rw_top_loop(Forms, Sdmap, Dst1, Tamap, Tlim, nil))
    end.

%% Fails closed when a type alias seeded from ANOTHER compilation unit carries the legacy bare `t` refinement
%% marker in slot 5 of its `__xa_type_meta` record (an interface that names a refined alias without serializing
%% its predicate). A `(refine ...)` / `(ctr ...)` mark carries the predicate itself; the refinement pass seeded with
%% the same metas (`xa-ref-desugar-if`) has validated it and lowered every use, so expansion proceeds.
xa_ta_chk_foreign_refined(Low, Ent) ->
    case ((is_list(Ent) andalso Ent =/= []) andalso
        (xa_list_len(Ent) =:= 4) andalso
        (not al_null(al_nth(3, Ent))) andalso
        al_null(xa_ref_mark_shape_p(al_nth(3, Ent)))) of
        true -> error(("Type error: refined type alias " ++ (Low ++ " is declared in another compilation unit; its refinement predicate does not cross a unit boundary")));
        false -> true
    end.

%% Appends to each `__xa_type_meta` whose alias name has a refinement mark in `names` (`xa-ref-export-marks`) that
%% mark as slot 5, so a sibling unit importing the alias keeps its predicate instead of reading the bare base type.
xa_ta_mark_refined_metas(Metas, Names, Acc) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(Metas),
            xa_ta_mark_refined_metas(
                al_cdr(Metas),
                Names,
                al_cons(case ((is_list(M) andalso M =/= []) andalso
                    al_truthy(xa_proper_list_p(M)) andalso
                    (xa_list_len(M) =:= 5) andalso
                    is_list(al_nth(1, M)) andalso
                    (not al_null(xa_sb_get_val(string:lowercase(al_nth(1, M)), Names)))) of
                    true -> xa_append_fast(M, [xa_sb_get_val(string:lowercase(al_nth(1, M)), Names)]);
                    false -> M
                end, Acc)
            )
    end.

%% The unit's own `(type ...)` aliases as validated `__xa_type_meta` records (expanded through sibling metas `ifm`),
%% or nil, without rewriting the forms: sibling signature stubs that name a caller-defined alias expand with them.
xa_ta_own_metas(Forms0, Ifm) ->
    case al_null(xa_ta_has_alias_p(Forms0, nil)) of
        true -> nil;
        false ->
            xa_ta_mark_refined_metas(
                xa_ta_own_metas_d(xa_ref_desugar_if(Forms0, Ifm), Ifm),
                xa_ref_export_marks(Forms0, Ifm),
                nil
            )
    end.

%% Desugared worker of `xa-ta-own-metas`.
xa_ta_own_metas_d(Forms, Ifm) ->
    case al_null(xa_ta_has_alias_p(Forms, nil)) of
        true -> nil;
        false ->
            Sdmap = xa_ta_collect_sd_loop(Ifm, xa_ta_collect_sd_loop(Forms, nil)),
            Col = xa_ta_collect_aliases(Forms, Sdmap, xa_ta_seed_metas(Ifm, Sdmap, nil), nil),
            Tamap = al_car(Col),
            Dst0 = xa_ta_put_decls(xa_avl_keys_stk([Sdmap], nil), Sdmap, nil, nil),
            xa_ta_validate_all(al_cdr(Col), Sdmap, Dst0, Tamap, nil, xa_ta_type_lim(0), xa_ta_total_lim(0), nil)
    end.

%% `xa-ta-xif-expand-if` seeded with sibling XIF metas `ifm` (interface phase 2): foreign aliases and struct/data names
%% take part in expansion and single-field struct parsing, while only the unit's own aliases are returned as metas,
%% each refined one carrying its serialized refinement mark.
xa_ta_xif_expand_if(Forms0, Ifm) ->
    R = xa_ta_xif_expand_d(xa_ref_desugar_if(Forms0, Ifm), Ifm),
    al_cons(al_car(R), xa_ta_mark_refined_metas(al_cdr(R), xa_ref_export_marks(Forms0, Ifm), nil)).

%% Desugared worker of `xa-ta-xif-expand-if`.
xa_ta_xif_expand_d(Forms, Ifm) ->
    case al_null(xa_ta_has_alias_p(Forms, Ifm)) of
        true -> [Forms];
        false ->
            Sdmap = xa_ta_collect_sd_loop(Ifm, xa_ta_collect_sd_loop(Forms, nil)),
            Col = xa_ta_collect_aliases(Forms, Sdmap, xa_ta_seed_metas(Ifm, Sdmap, nil), nil),
            Tamap = al_car(Col),
            Order = al_cdr(Col),
            Tlim = xa_ta_type_lim(0),
            Dst0 = xa_ta_put_decls(xa_avl_keys_stk([Sdmap], nil), Sdmap, nil, nil),
            Dst1 = xa_ta_put_decls(xa_avl_keys_stk([Tamap], nil), Tamap, true, Dst0),
            Tmetas = xa_ta_validate_all(Order, Sdmap, Dst0, Tamap, nil, Tlim, xa_ta_total_lim(0), nil),
            al_cons(xa_ta_rw_top_loop(Forms, Sdmap, Dst1, Tamap, Tlim, nil), Tmetas)
    end.

%% Collects structs/ADTs, expands all top-level sugar/match/struct forms under an optional node budget, and
%% enforces privacy.
xa_expand_macros_body(Forms00, Nodelim) ->
    xa_expand_macros_post_b(xa_expand_macros_pre_b(Forms00, Nodelim), Nodelim).

%% Whole-program expansion up to (not including) trait Pass B: `(res0 pa stbl)`, with `pa` the Pass A result
%% `(forms . ctx)` or nil when the program uses no trait syntax. The Wave-T14 template planner reads `res0`, the one
%% point where every constrained generic is still a template written in fully expanded, module-qualified code.
xa_expand_macros_pre_b(Forms00, Nodelim) ->
    Forms0 = xa_ref_desugar(Forms00),
    _Pre = xa_mod_chk_privs_pre(Forms0),
    Need = xa_tr_needs_p(Forms0),
    Pa = case al_truthy(Need) of
        true -> xa_tr_pass_a(Forms0, xa_trat_refined_seed(Forms00));
        false -> nil
    end,
    Forms = xa_expand_type_aliases_lim(
        case al_truthy(Need) of
            true -> al_car(Pa);
            false -> Forms0
        end,
        nil,
        Nodelim
    ),
    Stbl0 = xa_trat_mac_assoc_map(Pa, xa_mac_collect_structs(Forms, nil)),
    Stbl = case (Nodelim > 0) of
        true -> xa_avl_put("__sbx_nodelim", Nodelim, Stbl0);
        false -> Stbl0
    end,
    Res0 = begin
        Rf = xa_nt_rw_forms(Forms, Stbl0),
        xa_mac_expand_top_loop(Rf, Stbl, [1 | al_cons(lazy, Rf)], nil)
    end,
    [Res0, Pa, Stbl].

%% Finishes a `xa-expand-macros-pre-b` result: Pass B, the sandbox node-budget check and privacy enforcement.
xa_expand_macros_post_b(Pre, Nodelim) ->
    Res0 = al_nth(0, Pre),
    Pa = al_nth(1, Pre),
    Res = case (Pa =:= nil orelse Pa =:= []) of
        true -> Res0;
        false -> xa_tr_pass_b(Res0, al_cdr(Pa))
    end,
    _Chk = case (Nodelim > 0) of
        true -> xa_mac_sbx_chk(Res, al_nth(2, Pre));
        false -> true
    end,
    xa_mod_enforce_privs_opts(Res, nil).

%% Bounded macro-expansion entry point that skips the pass only when `xa-mac-top-needs-p` finds no expandable forms
%% and `xa-tr-needs-p` finds neither trait syntax nor a binder taking the reserved `__xat_` namespace: a unit of
%% plain `defun` / `defun-local` / `extern-c` forms still reaches Pass A's reserved-name check, so it can never
%% define an impl helper or specialization name another unit links against.
xa_expand_macros_lim(Forms, Nodelim) ->
    case (al_null(xa_mac_top_needs_p(Forms)) andalso al_null(xa_tr_needs_p(Forms))) of
        true -> Forms;
        false -> xa_expand_macros_body(Forms, Nodelim)
    end.

%% Unbounded macro-expansion entry point used by whole-program AOT and JIT compilation.
xa_expand_macros(Forms) ->
    xa_expand_macros_lim(Forms, 0).

%% Returns the module's AIR quote-label table (metadata slot 22): `vec` data label -> list of `(payload . quote-id)`.
xa_cmod_xcmqlbls(Item) ->
    al_at(al_cdr(al_cdr(al_cdr(Item))), 22).

%% Returns the `-g` debug-info request (nil, or t when the ELF finisher must hand back its layout for DWARF).
xa_cmod_xcmdbg(Item) ->
    al_at(al_cdr(al_cdr(al_cdr(Item))), 23).

%% Finds the quote id recorded for the data entry whose payload object is `payload` (identity, not contents).
xa_cmod_qlbl_find(Ents, Payload) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Ents)) =:= Payload) of
            true -> al_cdr(al_car(Ents));
            false -> xa_cmod_qlbl_find(al_cdr(Ents), Payload)
        end
    end.

%% Quote id already registered for `vec` data label `lbl` with this payload, or nil; matching the payload object too
%% keeps two data namespaces that reuse one label name inside a module apart.
xa_cmod_quote_lbl_get(Lbl, Payload, Mod) ->
    Tbl = xa_cmod_xcmqlbls(Mod),
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> nil;
        false -> xa_cmod_qlbl_find(xa_sb_get_val(al_str(Lbl), Tbl), Payload)
    end.

%% Registers normalized datum `qval` of `vec` data label `lbl` once per module, returning `(quote-id . mod)`: inlined
%% copies, the out-of-line copy and other functions' references to the label share one `xq_` object, so `eq` holds.
xa_cmod_add_quote_lbl(Lbl, Payload, Qval, Mod) ->
    Hit = xa_cmod_quote_lbl_get(Lbl, Payload, Mod),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, Mod);
        false ->
            Key = al_str(Lbl),
            Pr = xa_cmod_add_quote(Qval, Mod),
            Mod2 = al_cdr(Pr),
            V = al_cdr(al_cdr(al_cdr(Mod2))),
            Tbl = al_at(V, 22),
            al_cons(al_car(Pr), xa_cmod_with_v(
    Mod2,
    al_put(V, 22, xa_sb_put(Key, al_cons(al_cons(Payload, al_car(Pr)), xa_sb_get_val(Key, Tbl)), Tbl))
))
    end.

%% Pre-registers the quote of one `vec` or finite `f64` data entry so inlined and parallel references share one object.
xa_cmod_prereg_quote(Lbl, Kind, Payload, Mod) ->
    case (((Kind =:= "vec") orelse
            ((Kind =:= "f64") andalso
                is_float(Payload) andalso
                al_null(xa_be_x64_float_special_bits(al_str(Payload))))) andalso
        al_null(xa_cmod_quote_lbl_get(Lbl, Payload, Mod))) of
        true -> al_cdr(xa_cmod_add_quote_lbl(Lbl, Payload, xa_be_x64_norm_qval(Payload), Mod));
        false -> Mod
    end.

%% `xa-cmod-prereg-quote` for one AIR module data item `(label kind payload)`, run on the parent module before
%% parallel codegen workers fork so every worker resolves the label to the parent's single quote.
xa_cmod_prereg_quote_item(It, Mod) ->
    xa_cmod_prereg_quote(al_nth(0, It), al_str(al_nth(1, It)), al_nth(2, It), Mod).

%% Pre-registers the `vec` entries among labels `ks` of `data-map` (label -> `(kind payload)`) in list order.
xa_cmod_prereg_quote_keys(Ks, DataMap, Mod) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Mod;
        false ->
            E = maps:get(al_car(Ks), DataMap, nil),
            xa_cmod_prereg_quote_keys(
                al_cdr(Ks),
                DataMap,
                case (is_list(E) andalso E =/= []) of
                    true -> xa_cmod_prereg_quote(al_car(Ks), al_str(al_nth(0, E)), al_nth(1, E), Mod);
                    false -> Mod
                end
            )
    end.

%% Data-map form of `xa-cmod-prereg-quote-item` (canonical `map-keys` order) for parallel codegen paths whose caller
%% holds no module data list.
xa_cmod_prereg_quote_dm(DataMap, Mod) ->
    case (DataMap =:= nil orelse DataMap =:= []) of
        true -> Mod;
        false -> xa_cmod_prereg_quote_keys(maps:keys(DataMap), DataMap, Mod)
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

