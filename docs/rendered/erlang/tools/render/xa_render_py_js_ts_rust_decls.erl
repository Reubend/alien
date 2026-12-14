% [Alien pure view (erlang) | 145 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_trait_dflt_ty/1, xar_trait_method_sig/5, xar_ty_list_mentions_sym_p/2, xar_ty_mentions_sym_nested_p/3, xar_params_mention_sym_nested_p/2, xar_trait_method_needs_sized_p/2, xar_trait_note/1, xar_bounds_join/7, xar_py_tgen/6, xar_br_tgen/7, xar_bounds_note_in/7, xar_bounds_note/5, xar_multi_bound_p/1, xar_ts_ext_fwd_decls/5, xar_render_trait_env/4, xar_impl_ty_label_in/3, xar_trait_dflt_of/2, xar_trait_default_method_code/9, xar_rust_default_body/4, xar_trait_defaults_companion/6, xar_impl_ty_label/1, xar_impl_label_in/7, xar_ts_super_getters/7, xar_render_impl_bodies/5, xar_render_impl_rust_items/4, xar_impl_fn_name_for/5, xar_render_impl_rust_items_of/3, xar_ts_impl_entries/7, xar_impl_tpset_of/2, xar_impl_tparams/4, xar_impl_fn_name/5, xar_impl_member_names_in/5, xar_impl_member_table/5, xar_impl_py_binds/2, xar_impl_obj_entries/2, xar_impl_is_last_p/2, xar_ident_like_p/1, xar_rust_clone_bound_args/2, xar_ty_head_label/1, xar_ty_elem_head/1, xar_py_elem_guard/3, xar_impl_len_guard/4, xar_impl_resolve_tkey/3, xar_js_prim_tyname_p/1, xar_tkey_mod/2, xar_py_adt_variant_names/6, xar_js_adt_tag_checks/9, xar_str_lt_loop/3, xar_str_insert_sorted/2, xar_ts_sort_field_names/3, xar_ts_entry_struct_sig/3, xar_ts_collect_struct_sigs/4, xar_ts_split_ambig_structs/7, xar_ts_ambig_clauses/6, xar_ts_struct_in_checks/4, xar_impl_type_test_ex/8, xar_split_testable/7, xar_order_entries/5, xar_impl_has_member_p/2, xar_impl_entries_for/9, xar_trait_dispatch_idx_loop/3, xar_trait_dispatch_idx/2, xar_forwarder_params/7, xar_forwarder_clauses/8, xar_render_forwarder_ex/8, xar_ts_any_params/2, xar_trait_method_lows/2, xar_trait_fwd_ident/4, xar_render_trait_forwarders_loop/12, xar_render_trait_forwarders/4, xar_rust_trait_fwd_loop/8, xar_rust_generic_forwarder/7, xar_rust_concrete_forwarder/6, xar_rust_trait_forwarders/3, xar_trim_trailing_blank/1, xar_render_impl_env/4, xar_js_struct_assigns/2, xar_render_export/2, xar_export_names/2, xar_prep_data_fields_in/9, xar_js_data_jsdoc/5, xar_py_data_has_self_p/3, xar_render_data_py_in/9, xar_render_data_rust_in/8, xar_render_data_ts_in/10, xar_render_data_js_in/10, xar_render_data_env/4, xar_render_type_alias_env/4, xar_indent_lines_loop/6, xar_indent_block/2, xar_parse_import_opts/5, xar_san_sym_list/4, xar_ts_fmt_only_specs_seen/5, xar_ts_fmt_only_specs/4, xar_ts_render_ext_import_seen/3, xar_rust_only_syms/5, xar_render_import_in/3, xar_wrap_rust_mods/3, xar_collect_mod_flat_defs/5, xar_collect_top_defs_loop/5, xar_seed_def_names_loop/5, xar_env_seed_top_defs_in/4, xar_env_seed_top_defs/3, xar_docblock_form_p/1, xar_render_doc_prefix_loop/4, xar_render_doc_jsdoc_body/2, xar_render_docblock_lines/2, xar_render_docblock_for/5, xar_ts_ext_import_p/2, xar_ts_hoist_mod_imports/5, xar_render_module_env/7, xar_ts_fresh_imp_id/3, xar_ts_seed_id_list/2, xar_ts_seed_data_variants/4, xar_ts_seed_top_taken/4, xar_ts_prescan_only_ids/4, xar_ts_prescan_imports_loop/4, xar_ts_prescan_imports/2, xar_render_module/4, xar_ffi_rust_ty/2, xar_ffi_fmt_params_loop/4, xar_ffi_cfn_ty_p/1, xar_ffi_cfn_member_tys/4, xar_ffi_cfn_text/3, xar_ffi_cb_sig_text/2, xar_ffi_cb_norm_expr/1, xar_ffi_cb_norm_list/2, xar_ffi_cb_rev_onto/2, xar_ffi_cb_any_p/1, xar_ffi_cb_norm_forms/1, xar_ffi_arg_names_loop/4, xar_ffi_ret_name/1, xar_render_extern_c/3, xar_render_export_c/3, xar_top_decl_form_p/1, xar_render_top_form_env/8, xar_render_top_loop_env_full/11, xar_render_top_loop_env_seen/10, xar_render_top_loop_env/9]).

%% Parameter type each target falls back to when a trait method header leaves a parameter untyped.
% -spec xar_trait_dflt_ty(string()) -> string().
xar_trait_dflt_ty(Lang) ->
    case (Lang =:= "py") of
        true -> "object";
        false -> case (Lang =:= "rust") of
            true -> "Val";
            false -> case (Lang =:= "ts") of
                true -> "unknown";
                false -> "any"
            end
        end
    end.

%% Render one trait method header into `(values name params-str ret-str)` under the trait's scoped
%% type variable, so every target formats the same resolved signature.
xar_trait_method_sig(D, Env, StblTp, Lang, Kw) ->
    {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(D),
    {values, Pn, Pt} = xar_prep_struct_fields_in(Params, Env, StblTp, Lang, Kw, nil, nil),
    {values, xar_sanitize_ident(Mraw, Lang, Kw), xar_pjtr_m_fmt_fields(Pn, Pt, xar_trait_dflt_ty(Lang), "", "", ", ", nil), case al_truthy(HasRet) of
    true -> xar_render_type_in(Ret, Lang, Kw, Env, StblTp);
    false -> nil
end}.

%% Check whether any expression in a proper list mentions `tyvar` inside a compound type.
% -spec xar_ty_list_mentions_sym_p(any(), string()) -> boolean().
xar_ty_list_mentions_sym_p(Xs, Tyvar) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_ty_mentions_sym_nested_p(al_car(Xs), Tyvar, nil)) of
            true -> true;
            false -> xar_ty_list_mentions_sym_p(al_cdr(Xs), Tyvar)
        end
    end.

%% Check whether a raw type expression mentions `tyvar` inside a compound type (not bare at top
%% level), the case where Rust requires `where Self: Sized` on a trait method item.
% -spec xar_ty_mentions_sym_nested_p(any(), string(), boolean()) -> boolean().
xar_ty_mentions_sym_nested_p(Ty, Tyvar, Top) ->
    case (Tyvar =:= "") of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> case al_truthy(Top) of
                true -> nil;
                false ->
                    {values, _Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
                    (Nm =:= Tyvar)
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                true -> {values, _Isb_1, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                    true ->
                        Args = al_cdr(Ty),
                        case case (is_list(Args) andalso Args =/= []) of
                            true ->
                                xar_ty_list_mentions_sym_p(al_car(Args), Tyvar);
                            false -> nil
                        end of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        case al_pairp(al_cdr(Args)) of
                                            true ->
                                                xar_ty_mentions_sym_nested_p(al_car(al_cdr(Args)), Tyvar, nil);
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                        end;
                    false -> xar_ty_list_mentions_sym_p(al_cdr(Ty), Tyvar)
                end;
                false -> case (is_list(Ty) andalso Ty =/= []) of
                    true -> xar_ty_list_mentions_sym_p(Ty, Tyvar);
                    false -> nil
                end
            end
        end
    end.

%% Check whether any parameter of a trait method header mentions `tyvar` inside a compound type.
% -spec xar_params_mention_sym_nested_p(any(), string()) -> boolean().
xar_params_mention_sym_nested_p(Params, Tyvar) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> nil;
        false ->
            {values, _Ps, HasTy, Ty} = xar_split_typed_item(al_car(Params)),
            case (al_truthy(HasTy) andalso al_truthy(xar_ty_mentions_sym_nested_p(Ty, Tyvar, true))) of
                true -> true;
                false -> xar_params_mention_sym_nested_p(al_cdr(Params), Tyvar)
            end
    end.

%% True when a Rust trait method needs `where Self: Sized` because `Self` appears inside a compound
%% type such as `[Self; N]` or `impl Fn(Self, ...) -> R`.
% -spec xar_trait_method_needs_sized_p(any(), string()) -> boolean().
xar_trait_method_needs_sized_p(D, Tyvar) ->
    case (Tyvar =:= "") of
        true -> nil;
        false ->
            {values, _M, Params, HasRet, Ret} = xar_trait_method_parts(D),
            case xar_params_mention_sym_nested_p(Params, Tyvar) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(HasRet) of
                        true ->
                            xar_ty_mentions_sym_nested_p(Ret, Tyvar, true);
                        false -> nil
                    end
            end
    end.

%% One-line note repeated on every rendered trait so a reviewer sees that dispatch is resolved at
%% compile time and costs nothing at run time.
% -spec xar_trait_note(string()) -> string().
xar_trait_note(Tname) ->
    ("Alien trait " ++ Tname ++ ": statically monomorphized, zero runtime dispatch.").

%% Join one parameter's Wave-T9C constraints with a target separator, rendering each trait name in `env`
%% the way that target spells the trait itself.
% -spec xar_bounds_join(any(), any(), any(), any(), string(), string(), xar_strlist()) -> string().
xar_bounds_join(Cs, Env, Stbl, Kw, Lang, Sep, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> string_join(lists:reverse(Acc), Sep);
        false ->
            xar_bounds_join(
                al_cdr(Cs),
                Env,
                Stbl,
                Kw,
                Lang,
                Sep,
                al_cons(xar_trait_pascal_in(al_car(Cs), Env, Stbl, Kw, Lang), Acc)
            )
    end.

%% Render a Python PEP 695 type-parameter list, carrying a single constraint as the parameter's bound
%% (Python has no intersection bound, so several constraints stay in the `requires` comment).
% -spec xar_py_tgen(any(), any(), any(), any(), any(), xar_strlist()) -> string().
xar_py_tgen(Tvars, Bounds, Env, Stbl, Kw, Acc) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> ("[" ++ string_join(lists:reverse(Acc), ", ") ++ "]")
            end;
        false ->
            Cs = case (Bounds =:= nil orelse Bounds =:= []) of
                true -> nil;
                false -> al_car(Bounds)
            end,
            xar_py_tgen(
                al_cdr(Tvars),
                case (Bounds =:= nil orelse Bounds =:= []) of
                    true -> nil;
                    false -> al_cdr(Bounds)
                end,
                Env,
                Stbl,
                Kw,
                al_cons(case ((not (Cs =:= nil orelse Cs =:= [])) andalso al_null(al_cdr(Cs))) of
                    true -> (al_car(Tvars) ++ ": " ++ xar_trait_pascal_in(al_car(Cs), Env, Stbl, Kw, "py"));
                    false -> al_car(Tvars)
                end, Acc)
            )
    end.

%% Render a TypeScript (`A extends Ord & Eq`) or Rust (`A: Ord + Eq`) angle-bracket type-parameter
%% list from the declaration's constraints.
% -spec xar_br_tgen(any(), any(), any(), any(), any(), string(), xar_strlist()) -> string().
xar_br_tgen(Tvars, Bounds, Env, Stbl, Kw, Lang, Acc) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> ("<" ++ string_join(lists:reverse(Acc), ", ") ++ ">")
            end;
        false ->
            Cs = case (Bounds =:= nil orelse Bounds =:= []) of
                true -> nil;
                false -> al_car(Bounds)
            end,
            IsTs = (Lang =:= "ts"),
            Txt = case (Cs =:= nil orelse Cs =:= []) of
                true -> al_car(Tvars);
                false ->
                    (al_car(Tvars) ++ case al_truthy(IsTs) of
    true -> " extends ";
    false -> ": "
end ++ xar_bounds_join(
    Cs,
    Env,
    Stbl,
    Kw,
    Lang,
    case al_truthy(IsTs) of
        true -> " & ";
        false -> " + "
    end,
    nil
) ++ case al_truthy(IsTs) of
    true -> "";
    false -> " + Clone"
end)
            end,
            xar_br_tgen(
                al_cdr(Tvars),
                case (Bounds =:= nil orelse Bounds =:= []) of
                    true -> nil;
                    false -> al_cdr(Bounds)
                end,
                Env,
                Stbl,
                Kw,
                Lang,
                al_cons(Txt, Acc)
            )
    end.

%% Spell a declaration's constraints as `A: Ord, B: Show` in `env` for comment and JSDoc tags.
% -spec xar_bounds_note_in(any(), any(), any(), any(), any(), string(), xar_strlist()) -> string().
xar_bounds_note_in(Tvars, Bounds, Env, Stbl, Kw, Lang, Acc) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Cs = case (Bounds =:= nil orelse Bounds =:= []) of
                true -> nil;
                false -> al_car(Bounds)
            end,
            xar_bounds_note_in(
                al_cdr(Tvars),
                case (Bounds =:= nil orelse Bounds =:= []) of
                    true -> nil;
                    false -> al_cdr(Bounds)
                end,
                Env,
                Stbl,
                Kw,
                Lang,
                case (Cs =:= nil orelse Cs =:= []) of
                    true -> Acc;
                    false -> al_cons((al_car(Tvars) ++ ": " ++ xar_bounds_join(Cs, Env, Stbl, Kw, Lang, " + ", nil)), Acc)
                end
            )
    end.

%% Spell a declaration's constraints as `A: Ord, B: Show` without module scope.
% -spec xar_bounds_note(any(), any(), any(), any(), xar_strlist()) -> string().
xar_bounds_note(Tvars, Bounds, Stbl, Kw, Acc) ->
    xar_bounds_note_in(Tvars, Bounds, nil, Stbl, Kw, "py", Acc).

%% True when some parameter carries more than one constraint, the case Python and TypeScript explain
%% in a comment instead of a single bound.
% -spec xar_multi_bound_p(any()) -> boolean().
xar_multi_bound_p(Bounds) ->
    case (Bounds =:= nil orelse Bounds =:= []) of
        true -> nil;
        false -> case ((not al_null(al_car(Bounds))) andalso (not al_null(al_cdr(al_car(Bounds))))) of
            true -> true;
            false -> xar_multi_bound_p(al_cdr(Bounds))
        end
    end.

%% Emit `export let <m>: any;` stubs inside a TS trait's namespace when its forwarder will be
%% assigned from another module's namespace (`(a as any).show = ...`), ensuring the namespace is
%% instantiated at runtime and `<m>` is a declared member.
% -spec xar_ts_ext_fwd_decls(any(), string(), any(), any(), xar_strlist()) -> string().
xar_ts_ext_fwd_decls(Mlows, Tkey, Stbl, Kw, Acc) ->
    case (Mlows =:= nil orelse Mlows =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Mlow = al_car(Mlows),
            xar_ts_ext_fwd_decls(
                al_cdr(Mlows),
                Tkey,
                Stbl,
                Kw,
                case al_truthy(xar_trait_owns_method_p(Tkey, Mlow, Stbl)) of
                    true -> al_cons(("export let " ++ xar_sanitize_ident(Mlow, "ts", Kw) ++ ": any;\n"), Acc);
                    false -> Acc
                end
            )
    end.

%% Render a Wave-T9C `(trait (Ord a) ...)` declaration as a Python `Protocol`, a JSDoc typedef, a
%% TypeScript interface or a Rust trait, carrying Wave-T11 `:super` supertraits and default methods.
xar_render_trait_env(F, Env, Stbl, Lang) ->
    case ((Lang =:= "rust") andalso al_truthy(xar_t18b_trait_is_dyn_p(F))) of
        true -> xar_t18b_rust_dyn_trait(F, Env, Stbl);
        false -> case al_truthy(xar_t15_trait_p(F)) of
            true -> (xar_t18b_trait_eff_comment(
    F,
    case (Lang =:= "py") of
        true -> "# ";
        false -> "// "
    end
) ++ xar_t15_pjtr_trait(F, Env, Stbl, Lang) ++ case (Lang =:= "ts") of
    true -> xar_t18b_ts_dyn_iface(F, Env, Stbl);
    false -> ""
end);
            false -> {values, Traw, Tyvar} = xar_trait_hdr(F),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, Lang),
            Ms = xar_trait_methods(F),
            Note = xar_sanitize_comment(xar_trait_note(Tname), true),
            Sups = xar_map_list(xar_trait_super_raws(F), fun(R) -> xar_trait_pascal_in(R, Env, Stbl, Kw, Lang) end),
            {values, StblTp0, Tv} = xar_trait_tp_stbl(Tyvar, Lang, Kw, Stbl),
            StblTp = al_put(case (StblTp0 =:= nil orelse StblTp0 =:= []) of
    true -> #{};
    false -> StblTp0
end, "__cur_trait_form", F),
            Body = xar_pjtr_m_trait_methods(Ms, Tyvar, Env, StblTp, Lang, Kw, nil),
            SupApp = fun(S) -> case (Tv =:= "") of
                    true -> S;
                    false ->
                        (S ++ case (Lang =:= "py") of
    true -> "[";
    false -> "<"
end ++ Tv ++ case (Lang =:= "py") of
    true -> "]";
    false -> ">"
end)
                end end,
            Dcomp = xar_trait_defaults_companion(F, Tname, Env, Stbl, Lang, Kw),
            case (Lang =:= "py") of
                true -> ("# " ++ Note ++ "\n" ++ xar_t18b_trait_eff_comment(F, "# ") ++ "class " ++ Tname ++ case (Tv =:= "") of
    true -> "";
    false -> ("[" ++ Tv ++ "]")
end ++ "(" ++ case (Sups =:= nil orelse Sups =:= []) of
    true -> "";
    false -> (string_join(xar_map_list(Sups, SupApp), ", ") ++ ", ")
end ++ "Protocol):\n" ++ case (al_len(Body) =:= 0) of
    true -> "    pass\n";
    false -> Body
end ++ "\n");
                false -> case (Lang =:= "js") of
                    true -> ("/**\n * " ++ Note ++ "\n" ++ xar_t18b_trait_eff_comment(F, " * ") ++ case (Tv =:= "") of
    true -> "";
    false -> (" * @template " ++ Tv ++ "\n")
end ++ " * @typedef {Object} " ++ Tname ++ "\n" ++ bytes_concat(
    xar_map_list(
        Sups,
        fun(S_1) -> (" * @see " ++ S_1 ++ " supertrait: every " ++ Tname ++ " impl also implements " ++ SupApp(S_1) ++ "\n") end
    )
) ++ Body ++ " */\n\n" ++ Dcomp);
                    false -> case (Lang =:= "ts") of
                        true -> Recs = xar_trait_impl_recs(Tkey, Stbl),
                        Lmod = case (Recs =:= nil orelse Recs =:= []) of
                            true -> nil;
                            false -> xar_impl_rec_mod(xar_list_last(Recs))
                        end,
                        ExtDecls = case ((not (Cm =:= nil orelse Cm =:= [])) andalso
                            (not (Lmod =:= nil orelse Lmod =:= [])) andalso
                            (not (Lmod =:= Cm))) of
                            true -> xar_ts_ext_fwd_decls(xar_trait_method_lows(F, xar_trait_impls(Tkey, Stbl)), Tkey, Stbl, Kw, nil);
                            false -> ""
                        end,
                        ("/** " ++ Note ++ " */\n" ++ xar_t18b_trait_eff_comment(F, "// ") ++ "export interface " ++ Tname ++ case (Tv =:= "") of
    true -> "";
    false -> ("<" ++ Tv ++ " = unknown>")
end ++ case (Sups =:= nil orelse Sups =:= []) of
    true -> "";
    false -> (" extends " ++ string_join(xar_map_list(Sups, SupApp), ", "))
end ++ " {\n" ++ Body ++ "}\n\n" ++ xar_t18b_ts_dyn_iface(F, Env, Stbl) ++ Dcomp ++ case (al_len(ExtDecls) =:= 0) of
    true -> "";
    false -> (ExtDecls ++ "\n")
end);
                        false -> Recs_1 = xar_trait_impl_recs(Tkey, Stbl),
                        Fwd = case ((not (Recs_1 =:= nil orelse Recs_1 =:= [])) andalso
                            (not al_truthy(xar_trait_has_impl_in_mod_p(Cm, Recs_1)))) of
                            true -> xar_rust_trait_forwarders(Tkey, Env, Stbl);
                            false -> ""
                        end,
                        ("// " ++ Note ++ "\n" ++ xar_t18b_trait_eff_comment(F, "// ") ++ "pub trait " ++ Tname ++ case (Sups =:= nil orelse Sups =:= []) of
    true -> "";
    false -> (": " ++ string_join(Sups, " + "))
end ++ " {\n" ++ Body ++ "}\n\n" ++ Fwd)
                    end
                end
            end
        end
    end.

%% Identifier-safe label of an impl's concrete type resolved in `env`/`stbl` (`i64`, `m_pt`, `n_pt`),
%% keeping impl-record labels distinct across modules that implement one trait for same-named types.
% -spec xar_impl_ty_label_in(any(), any(), any()) -> string().
xar_impl_ty_label_in(Ty, Env, Stbl) ->
    xar_label_ident(xar_ty_expr_label_in(Ty, Env, Stbl)).

%% Default method definition of trait method header `d` in the trait being rendered, or `nil`.
xar_trait_dflt_of(D, Stbl) ->
    Tf = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__cur_trait_form", Stbl, nil)
    end,
    case (Tf =:= nil orelse Tf =:= []) of
        true -> nil;
        false ->
            Mlow = string:lowercase(al_str(al_car(D))),
            al_car(xar_filter(
    xar_trait_defaults(Tf),
    fun(X) -> (string:lowercase(al_str(al_car(al_cdr(X)))) =:= Mlow) end
))
    end.

%% Render a default method inside its trait: a Rust default trait method carrying the real body, or a
%% concrete Python `Protocol` method delegating to the shared default function.
% -spec xar_trait_default_method_code(any(), any(), string(), string(), any(), any(), any(), string(), any()) -> string().
xar_trait_default_method_code(D, Dd, Nm, Ps, Rt, Env, Stbl, Lang, Kw) ->
    Tf = maps:get("__cur_trait_form", Stbl, nil),
    Params = al_car(al_cdr(D)),
    Args = string_join(
        xar_map_list(
            xar_param_syms(xar_strip_rest_marker(Params, nil), nil),
            fun(P) -> xar_sanitize_ident(al_str(P), Lang, Kw) end
        ),
        ", "
    ),
    {values, Traw, _Tv} = xar_trait_hdr(Tf),
    case (Lang =:= "py") of
        true ->
            ("    def " ++ Nm ++ "(self" ++ case (al_len(Ps) =:= 0) of
    true -> "";
    false -> (", " ++ Ps)
end ++ ")" ++ case (Rt =:= nil orelse Rt =:= []) of
    true -> "";
    false -> (" -> " ++ Rt)
end ++ ":\n" ++ "        return " ++ xar_render_expr(
    xar_trait_default_ref(Tf, string:lowercase(al_str(al_car(al_cdr(Dd))))),
    Env,
    Stbl,
    Lang
) ++ "(" ++ Args ++ ")\n");
        false ->
            ("    fn " ++ Nm ++ "(" ++ Ps ++ ") -> " ++ case (Rt =:= nil orelse Rt =:= []) of
    true -> "Val";
    false -> Rt
end ++ " where Self: Sized + Clone {\n" ++ xar_rust_default_body(Tf, Dd, Env, Stbl) ++ "    }\n")
    end.

%% Real body of a Rust default trait method: render the default itself with the trait's type
%% variable scoped as `Self`, bounded by the trait and its transitive supertraits, so every trait call
%% resolves through `Self::`; only the generated header line is dropped, the body is kept verbatim.
% -spec xar_rust_default_body(any(), any(), any(), any()) -> string().
xar_rust_default_body(Tf, Dd, Env, Stbl) ->
    {values, _Traw, Tyvar} = xar_trait_hdr(Tf),
    Lookup = fun(Tl) -> xar_trait_form_of(Tl, Stbl) end,
    St0 = maps:remove("__cur_tpset", maps:remove("__cur_trait_form", Stbl)),
    St1 = case (Tyvar =:= "") of
        true -> al_put(St0, "__in_trait_impl", true);
        false -> al_put(al_put(al_put(St0, "__outer_tparams", [xar_trait_self_bound(Tf, al_car(al_cdr(al_car(al_cdr(Tf)))), Lookup)]), "__outer_tp_names", al_put(#{}, Tyvar, "Self")), "__in_trait_impl", true)
    end,
    Code = xar_render_defun_env(al_cons(def, al_cdr(Dd)), nil, Env, St1, "rust"),
    Open = string_find(Code, " {\n", 0),
    Inner = case (Open < 0) of
        true -> "";
        false -> xar_trim_trailing_blank(al_sub(Code, al_wrap((Open + 3)), al_len(Code)))
    end,
    N = al_len(Inner),
    Inner2 = case ((N >= 2) andalso (al_sub(Inner, al_wrap((N - 2)), N) =:= "}\n")) of
        true -> al_sub(Inner, 0, al_wrap((N - 2)));
        false -> Inner
    end,
    xar_indent_block(Inner2, "    ").

%% Companion object listing a trait's default methods in JavaScript and TypeScript, the base an impl
%% that omits a method reaches through its stub (TypeScript lists only defaults homed in the trait's own
%% namespace, since a module-private function in another namespace is not visible there).
% -spec xar_trait_defaults_companion(any(), string(), any(), any(), string(), any()) -> string().
xar_trait_defaults_companion(F, Tname, Env, Stbl, Lang, Kw) ->
    Ds = xar_filter(
        xar_trait_defaults(F),
        fun(D) -> (not ((Lang =:= "ts") andalso
            (string_find(al_str(xar_trait_default_ref(F, string:lowercase(al_str(al_car(al_cdr(D)))))), "/", 0) >= 0))) end
    ),
    case (Ds =:= nil orelse Ds =:= []) of
        true -> "";
        false ->
            {values, Traw, _Tv} = xar_trait_hdr(F),
            Tlow = string:lowercase(Traw),
            Ents = string_join(
                xar_map_list(
                    Ds,
                    fun(D_1) -> Ml = string:lowercase(al_str(al_car(al_cdr(D_1)))),
                        (xar_sanitize_ident(Ml, Lang, Kw) ++ ": " ++ xar_render_expr(xar_trait_default_ref(F, Ml), Env, Stbl, Lang)) end
                ),
                ", "
            ),
            case (Lang =:= "ts") of
                true -> ("/** Default methods of " ++ Tname ++ ": an impl omitting one forwards here. */\n" ++ "export const " ++ xar_t11_fresh((Tname ++ "Defaults"), Stbl) ++ " = { " ++ Ents ++ " } as const;\n\n");
                false -> ("/** Default methods of " ++ Tname ++ ": an impl omitting one forwards here. */\n" ++ "const " ++ xar_t11_fresh((Tname ++ "Defaults"), Stbl) ++ " = Object.freeze({ " ++ Ents ++ " });\n\n")
            end
    end.

%% Identifier-safe label of an impl's concrete type (`i64`, `point`, `list_i64`), the stem that keeps
%% several impls of one trait distinct in every target namespace.
% -spec xar_impl_ty_label(any()) -> string().
xar_impl_ty_label(Ty) ->
    xar_label_ident(xar_ty_expr_label(Ty)).

%% Name of the object, class or dictionary one impl renders to (`Ord_i64`, `M__Ord_i64`, `A__Show_m_pt`).
% -spec xar_impl_label_in(string(), string(), any(), any(), any(), any(), string()) -> string().
xar_impl_label_in(Tkey, Tname, Ty, Env, Stbl, Kw, Lang) ->
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    Tbase = xar_trait_key_base(Tkey, Stbl),
    Stem = case ((Lang =:= "ts") andalso
        (not (Tmod =:= nil orelse Tmod =:= [])) andalso
        (not (xar_env_curmod(Env) =:= Tmod))) of
        true ->
            Hit = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false -> maps:get(("__trait_pascal_" ++ Tkey), Stbl, nil)
            end,
            Pbase = xar_fix_ident_head(
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> xar_pascal_loop(Tbase, 0, al_len(Tbase), true, nil);
                    false -> Hit
                end,
                Kw
            ),
            xar_fix_ident_head((xar_mod_pascal_pfx(Tmod, Kw) ++ "__" ++ Pbase), Kw);
        false -> Tname
    end,
    xar_t11_fresh((Stem ++ "_" ++ xar_impl_ty_label_in(Ty, Env, Stbl)), Stbl).

%% TypeScript getters exposing the supertrait methods an impl object owes its declared `extends`
%% interface: each reads the same type's supertrait impl object (or factory call) lazily, so the object
%% type-checks against `Sub<T>` regardless of declaration order.
% -spec xar_ts_super_getters(any(), any(), any(), any(), any(), any(), any()) -> xar_strlist().
xar_ts_super_getters(F, Tf, Ty, Tpset, Env, Stbl, Kw) ->
    Lab = xar_ty_expr_label(Ty),
    Lookup = fun(Tl) -> xar_trait_form_of(Tl, Stbl) end,
    xar_ts_super_getters_loop(xar_trait_super_closure(Tf, Lookup), Lab, Tpset, Env, Stbl, Kw, nil).

%% Accumulate getters per supertrait of `xar-ts-super-getters`, resolving each supertrait and its
%% impl through `env` so a module-scoped supertrait is found under its canonical key.
% local
% -spec xar_ts_super_getters_loop(any(), string(), any(), any(), any(), any(), any()) -> any().
xar_ts_super_getters_loop(Raws, Lab, Tpset, Env, Stbl, Kw, Acc) ->
    case (Raws =:= nil orelse Raws =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Raws),
            Skey = xar_resolve_trait_key_env(R, Env, Stbl),
            Sf = xar_trait_form_of(Skey, Stbl),
            Hit = al_car(xar_filter(
    xar_trait_impls(Skey, Stbl),
    fun(I) -> {values, _T, Ity} = xar_impl_hdr(I),
        (xar_ty_expr_label(Ity) =:= Lab) end
)),
            case ((Sf =:= nil orelse Sf =:= []) orelse (Hit =:= nil orelse Hit =:= [])) of
                true -> xar_ts_super_getters_loop(al_cdr(Raws), Lab, Tpset, Env, Stbl, Kw, Acc);
                false ->
                    {values, _T_1, Ity_1} = xar_impl_hdr(Hit),
                    Cs = xar_impl_cons(Hit),
                    Obj0 = xar_impl_label_in(Skey, xar_trait_pascal_in(R, Env, Stbl, Kw, "ts"), Ity_1, Env, Stbl, Kw, "ts"),
                    Obj = case (Cs =:= nil orelse Cs =:= []) of
                        true -> Obj0;
                        false ->
                            (Obj0 ++ "<" ++ string_join(
    xar_map_list(
        Cs,
        fun(C) -> V = string:lowercase(al_str(al_car(C))),
            al_map_get_or(Tpset, V, xar_pascal_ident(V, Kw)) end
    ),
    ", "
) ++ ">()")
                    end,
                    Gets = xar_map_list(
                        xar_trait_methods(Sf),
                        fun(D) -> M = xar_sanitize_ident(string:lowercase(al_str(al_car(D))), "ts", Kw),
                            ("get " ++ M ++ "() { return " ++ Obj ++ "." ++ M ++ "; }") end
                    ),
                    xar_ts_super_getters_loop(al_cdr(Raws), Lab, Tpset, Env, Stbl, Kw, xar_rev_append(Gets, Acc))
            end
    end.

%% Render the member definitions of an impl as ordinary top-level functions under their per-impl
%% names, which every target without overloading calls through.
% -spec xar_render_impl_bodies(any(), any(), any(), any(), xar_strlist()) -> string().
xar_render_impl_bodies(Ds, Env, Stbl, Lang, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_render_impl_bodies(
                al_cdr(Ds),
                Env,
                Stbl,
                Lang,
                al_cons(xar_render_defun_env(al_car(Ds), nil, Env, Stbl, Lang), Acc)
            )
    end.

%% Render the Rust `impl Trait for Type` items by emitting each member inside the block with its
%% source name, so calls through the trait bound resolve to these associated functions.
% -spec xar_render_impl_rust_items(any(), any(), any(), xar_strlist()) -> string().
xar_render_impl_rust_items(Ds, Env, Stbl, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Code = xar_render_defun_env(al_car(Ds), nil, Env, al_put(Stbl, "__in_trait_impl", true), "rust"),
            xar_render_impl_rust_items(al_cdr(Ds), Env, Stbl, al_cons(xar_indent_block(Code, "    "), Acc))
    end.

%% Rendered name of one per-impl function defined in `imod`, as referenced from `emit-mod`.
% -spec xar_impl_fn_name_for(string(), any(), any(), string(), any()) -> string().
xar_impl_fn_name_for(Raw, Imod, EmitMod, Lang, Kw) ->
    Base = xar_sanitize_ident(Raw, Lang, Kw),
    case (al_truthy(xar_str_eq2(Lang, "py", "js")) andalso (not (Imod =:= nil orelse Imod =:= []))) of
        true -> xar_fix_ident_head((xar_mod_flat_pfx(Imod, Lang, Kw) ++ "__" ++ Base), Kw);
        false -> case ((Lang =:= "ts") andalso
            (not (Imod =:= nil orelse Imod =:= [])) andalso
            (not (Imod =:= EmitMod))) of
            true -> (xar_fmt_mod_path(Imod, "ts", Kw) ++ "." ++ Base);
            false -> Base
        end
    end.

%% Rust items of one impl: user members only (an inherited default is reached through the trait's
%% own default method); a parameterized impl's type parameters are scoped and bounded around each
%% member without being redeclared on it, since the `impl<...>` line declares them.
% -spec xar_render_impl_rust_items_of(any(), any(), any()) -> string().
xar_render_impl_rust_items_of(F, Env, Stbl) ->
    Cs = xar_impl_cons(F),
    Ds = xar_filter(xar_impl_members(F), fun(D) -> (not al_truthy(xar_impl_member_stub_p(F, D))) end),
    St = case (Cs =:= nil orelse Cs =:= []) of
        true -> Stbl;
        false ->
            al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__outer_tparams", Cs)
    end,
    xar_render_impl_rust_items(Ds, Env, St, nil).

%% Entries of a TypeScript impl object: lazy supertrait getters, then the impl's own members.
% -spec xar_ts_impl_entries(any(), any(), any(), any(), any(), any(), any()) -> string().
xar_ts_impl_entries(F, Ty, Tbl, Tpset, Env, Stbl, Kw) ->
    {values, Traw, _Ty} = xar_impl_hdr(F),
    Tf = xar_trait_form_of(xar_resolve_trait_key_env(Traw, Env, Stbl), Stbl),
    Gets = case (Tf =:= nil orelse Tf =:= []) of
        true -> nil;
        false -> xar_ts_super_getters(F, Tf, Ty, Tpset, Env, Stbl, Kw)
    end,
    Own = case (Tbl =:= nil orelse Tbl =:= []) of
        true -> nil;
        false -> [xar_impl_obj_entries(Tbl, nil)]
    end,
    string_join(xar_append_fast(Gets, Own), ", ").

%% Lowercased type-parameter names of a parameterized impl mapped to their rendered names.
xar_impl_tpset_of(Tvars, F) ->
    xar_impl_tpset_loop(xar_impl_cons(F), Tvars, #{}).

%% Rendered type-parameter names and constraint lists of a parameterized impl, plus the symbol table
%% that resolves those parameters while its type and members render.
% -spec xar_impl_tparams(any(), any(), string(), any()) -> any().
xar_impl_tparams(F, Stbl, Lang, Kw) ->
    Cs = xar_impl_cons(F),
    Tvars = xar_map_list(Cs, fun(C) -> xar_pascal_ident(string:lowercase(al_str(al_car(C))), Kw) end),
    Bounds = xar_map_list(
        Cs,
        fun(C_1) -> xar_map_list(al_cdr(C_1), fun(B) -> string:lowercase(al_str(B)) end) end
    ),
    Tpset = xar_impl_tpset_loop(Cs, Tvars, #{}),
    {values, Tvars, Bounds, case (Cs =:= nil orelse Cs =:= []) of
    true -> Stbl;
    false -> xar_stbl_with_tpset(Stbl, Tpset)
end}.

%% Map each lowercased impl type parameter to its rendered name.
% local
xar_impl_tpset_loop(Cs, Tvars, M) ->
    case ((Cs =:= nil orelse Cs =:= []) orelse (Tvars =:= nil orelse Tvars =:= [])) of
        true -> M;
        false ->
            xar_impl_tpset_loop(
                al_cdr(Cs),
                al_cdr(Tvars),
                al_put(M, string:lowercase(al_str(al_car(al_car(Cs)))), al_car(Tvars))
            )
    end.

%% Rendered name of one per-impl function in a target, resolved through the active scope so a trait
%% inside an inline module gets the same flattened module prefix its definitions carry.
% -spec xar_impl_fn_name(string(), any(), any(), any(), any()) -> string().
xar_impl_fn_name(Raw, Env, Stbl, Lang, Kw) ->
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    xar_impl_fn_name_for(Raw, Cm, Cm, Lang, Kw).

%% Pair every impl member with its canonical per-impl function name in `env` for the impl dictionary.
% -spec xar_impl_member_names_in(any(), string(), any(), any(), any()) -> xar_strlist().
xar_impl_member_names_in(F, Tkey, Env, Lang, Kw) ->
    {values, _Traw, Ty} = xar_impl_hdr(F),
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    Base = xar_impl_base_raw_in(Tkey, Cm, Ty),
    xar_map_list(
        xar_impl_members(F),
        fun(D) -> xar_impl_fn_name_for((Base ++ "-" ++ string:lowercase(xar_impl_member_name(D))), Cm, Cm, Lang, Kw) end
    ).

%% Format the `cmp: ord_i64_cmp` style member table one impl exposes, the shared body of the Python
%% class, the frozen JavaScript object and the TypeScript dictionary.
xar_impl_member_table(Ds, Nms, Lang, Kw, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Mn = xar_sanitize_ident(string:lowercase(xar_impl_member_name(al_car(Ds))), Lang, Kw),
            xar_impl_member_table(al_cdr(Ds), al_cdr(Nms), Lang, Kw, al_cons(al_cons(Mn, al_car(Nms)), Acc))
    end.

%% Emit Python `name = staticmethod(fn)` bindings for one impl.
% -spec xar_impl_py_binds(any(), xar_strlist()) -> string().
xar_impl_py_binds(Tbl, Acc) ->
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_impl_py_binds(
                al_cdr(Tbl),
                al_cons(("    " ++ al_car(al_car(Tbl)) ++ " = staticmethod(" ++ al_cdr(al_car(Tbl)) ++ ")\n"), Acc)
            )
    end.

%% Emit `name: fn` object entries for one impl (JavaScript and TypeScript).
% -spec xar_impl_obj_entries(any(), xar_strlist()) -> string().
xar_impl_obj_entries(Tbl, Acc) ->
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            xar_impl_obj_entries(
                al_cdr(Tbl),
                al_cons((al_car(al_car(Tbl)) ++ ": " ++ al_cdr(al_car(Tbl))), Acc)
            )
    end.

%% True when `f` is the last registered impl of its trait, the point at which the monomorphic
%% forwarders covering every impl can be emitted.
% -spec xar_impl_is_last_p(any(), any()) -> boolean().
xar_impl_is_last_p(F, Impls) ->
    case (Impls =:= nil orelse Impls =:= []) of
        true -> true;
        false -> case al_null(al_cdr(Impls)) of
            true -> (F =:= al_car(Impls));
            false -> xar_impl_is_last_p(F, al_cdr(Impls))
        end
    end.

%% True when every byte of a rendered type name is identifier-safe, the condition for using it in a
%% generated `isinstance` or `instanceof` test.
% -spec xar_ident_like_p(string()) -> boolean().
xar_ident_like_p(S) ->
    ((al_len(S) > 0) andalso
        (S =:= xar_label_ident(S)) andalso
        (not ((al_at(S, 0) >= 48) andalso (al_at(S, 0) =< 57)))).

%% Clone the identifier arguments of a Rust call that goes through a trait bound: an Alien value
%% stays usable after it is passed, while Rust would move it out of the caller.
% -spec xar_rust_clone_bound_args(any(), xar_strlist()) -> xar_strlist().
xar_rust_clone_bound_args(Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xar_rust_clone_bound_args(
                al_cdr(Vals),
                al_cons(case al_truthy(xar_ident_like_p(al_car(Vals))) of
                    true -> (al_car(Vals) ++ ".clone()");
                    false -> al_car(Vals)
                end, Acc)
            )
    end.

%% Head label of a concrete impl type (`i64`, `list`, `point`), the part a runtime test keys on.
% -spec xar_ty_head_label(any()) -> string().
xar_ty_head_label(Ty) ->
    case is_atom(Ty) of
        true -> string:lowercase(al_str(Ty));
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
            true -> string:lowercase(al_str(al_car(Ty)));
            false -> ""
        end
    end.

%% Extract the lowercased element type head of a parameterized container (`(vec i64 3)` -> `"i64"`),
%% or `""` when untyped or not a sequence container.
% -spec xar_ty_elem_head(any()) -> string().
xar_ty_elem_head(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso al_pairp(al_cdr(Ty))) of
        true ->
            {values, _Isb, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
            case ((Hn =:= "vec") orelse (Hn =:= "pvec") orelse (Hn =:= "list")) of
                true -> xar_ty_head_label(al_car(al_cdr(Ty)));
                false -> ""
            end;
        false -> ""
    end.

%% Append a Python first-element type check for typed sequence containers so `(vec i64 4)` and
%% `(f64-vec 4)` stay disjoint regardless of impl declaration order.
% -spec xar_py_elem_guard(string(), string(), string()) -> string().
xar_py_elem_guard(Base, Vn, Elem) ->
    case (Elem =:= "f64") of
        true -> (Base ++ " and (len(" ++ Vn ++ ") == 0 or isinstance(" ++ Vn ++ "[0], float))");
        false -> case (Elem =:= "i64") of
            true -> (Base ++ " and (len(" ++ Vn ++ ") == 0 or (isinstance(" ++ Vn ++ "[0], int) and not isinstance(" ++ Vn ++ "[0], bool)))");
            false -> case (Elem =:= "str") of
                true -> (Base ++ " and (len(" ++ Vn ++ ") == 0 or isinstance(" ++ Vn ++ "[0], str))");
                false -> case (Elem =:= "bool") of
                    true -> (Base ++ " and (len(" ++ Vn ++ ") == 0 or " ++ Vn ++ "[0] is None or isinstance(" ++ Vn ++ "[0], bool))");
                    false -> case (Elem =:= "sym") of
                        true -> (Base ++ " and (len(" ++ Vn ++ ") == 0 or isinstance(" ++ Vn ++ "[0], _AlSym))");
                        false -> Base
                    end
                end
            end
        end
    end.

%% Append an optional length guard for sized vector types in Python, JS, and TS dispatchers.
% -spec xar_impl_len_guard(string(), string(), integer(), string()) -> string().
xar_impl_len_guard(Base, Vn, Vlen, Lang) ->
    case (Vlen < 0) of
        true -> Base;
        false -> case (Lang =:= "py") of
            true -> (Base ++ " and len(" ++ Vn ++ ") == " ++ al_str(Vlen));
            false -> (Base ++ " && " ++ Vn ++ ".length === " ++ al_str(Vlen))
        end
    end.

%% Resolve a concrete impl type head label (`point`, `color`, `m/color`) to its canonical struct or
%% ADT key in `stbl` (handling current module, import aliases, and unqualified imports), or `nil`.
% -spec xar_impl_resolve_tkey(string(), any(), any()) -> any().
xar_impl_resolve_tkey(Tlab, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (al_len(Tlab) =:= 0)) of
        true -> nil;
        false ->
            N = al_len(Tlab),
            Sl = xar_last_slash_loop(Tlab, 0, N, -1),
            case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
                true ->
                    Pfx = string:lowercase(al_sub(Tlab, 0, Sl)),
                    Meml = string:lowercase(al_sub(Tlab, al_wrap((Sl + 1)), N)),
                    Al = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_aliases(Env)
                    end,
                    Tm = case (Al =:= nil orelse Al =:= []) of
                        true -> Pfx;
                        false -> al_map_get_or(Al, Pfx, Pfx)
                    end,
                    Qk = (Tm ++ "/" ++ Meml),
                    case (maps:is_key(("__is_struct_" ++ Qk), Stbl) orelse maps:is_key(("__adt_vraws_" ++ Qk), Stbl)) of
                        true -> Qk;
                        false -> nil
                    end;
                false ->
                    Cm = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_curmod(Env)
                    end,
                    Uq = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_unqual(Env)
                    end,
                    Tm_1 = case (Uq =:= nil orelse Uq =:= []) of
                        true -> nil;
                        false -> maps:get(Tlab, Uq, nil)
                    end,
                    Ck = case (Cm =:= nil orelse Cm =:= []) of
                        true -> nil;
                        false -> (Cm ++ "/" ++ Tlab)
                    end,
                    Uk = case (Tm_1 =:= nil orelse Tm_1 =:= []) of
                        true -> nil;
                        false -> (Tm_1 ++ "/" ++ Tlab)
                    end,
                    case ((not (Ck =:= nil orelse Ck =:= [])) andalso
                        (maps:is_key(("__is_struct_" ++ Ck), Stbl) orelse maps:is_key(("__adt_vraws_" ++ Ck), Stbl))) of
                        true -> Ck;
                        false -> case ((not (Uk =:= nil orelse Uk =:= [])) andalso
                            (maps:is_key(("__is_struct_" ++ Uk), Stbl) orelse maps:is_key(("__adt_vraws_" ++ Uk), Stbl))) of
                            true -> Uk;
                            false -> case (maps:is_key(("__is_struct_" ++ Tlab), Stbl) orelse maps:is_key(("__adt_vraws_" ++ Tlab), Stbl)) of
                                true -> Tlab;
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Recognize primitive JS/TS type keywords that are never valid right-hand operands of `instanceof`.
% -spec xar_js_prim_tyname_p(string()) -> boolean().
xar_js_prim_tyname_p(S) ->
    ((S =:= "string") orelse
        (S =:= "number") orelse
        (S =:= "boolean") orelse
        (S =:= "bigint") orelse
        (S =:= "symbol") orelse
        (S =:= "object") orelse
        (S =:= "unknown") orelse
        (S =:= "any") orelse
        (S =:= "void") orelse
        (S =:= "never") orelse
        (S =:= "null") orelse
        (S =:= "undefined")).

%% Extract the declaring module prefix of a resolved struct/ADT key (`geo/color` -> `"geo"`),
%% returning `nil` for top-level types (including bar-escaped slash names like `|V/a|`).
% -spec xar_tkey_mod(string(), any()) -> any().
xar_tkey_mod(Tkey, Stbl) ->
    Sl = xar_last_slash_loop(Tkey, 0, al_len(Tkey), -1),
    case ((Sl > 0) andalso
        (al_wrap((Sl + 1)) < al_len(Tkey)) andalso
        al_truthy(xar_mod_has_type_p(al_sub(Tkey, 0, Sl), al_sub(Tkey, al_wrap((Sl + 1)), al_len(Tkey)), Stbl))) of
        true -> al_sub(Tkey, 0, Sl);
        false -> nil
    end.

%% Render the Python class names of one ADT's variants for an `isinstance(x, (...))` guard.
xar_py_adt_variant_names(Vraws, Tmod, Env, Stbl, Kw, Acc) ->
    case (not (is_list(Vraws) andalso Vraws =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Vraw = al_car(Vraws),
            Qname = case (Tmod =:= nil orelse Tmod =:= []) of
                true -> Vraw;
                false -> (Tmod ++ "/" ++ Vraw)
            end,
            Nm = xar_lookup_pascal_in(Qname, Env, Stbl, Kw, "py"),
            xar_py_adt_variant_names(al_cdr(Vraws), Tmod, Env, Stbl, Kw, al_cons(Nm, Acc))
    end.

%% Build a JS/TS tag-discriminant test checking `vn.<dtag> === "<Variant>"` across every variant
%% of a declared ADT, honoring flattened module tags in JS and namespace-local tags in TS.
% -spec xar_js_adt_tag_checks(any(), any(), string(), string(), string(), any(), any(), any(), any()) -> any().
xar_js_adt_tag_checks(Vraws, Tmod, Vn, Dtag, Lang, Env, Stbl, Kw, Acc) ->
    case (not (is_list(Vraws) andalso Vraws =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Vraw = al_car(Vraws),
            Cname = case (Lang =:= "ts") of
                true ->
                    Qlow = case (Tmod =:= nil orelse Tmod =:= []) of
                        true -> string:lowercase(Vraw);
                        false -> (Tmod ++ "/" ++ string:lowercase(Vraw))
                    end,
                    Hit = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__pascal_" ++ Qlow), Stbl, nil)
                    end,
                    Base = case (Hit =:= nil orelse Hit =:= []) of
                        true -> xar_pascal_loop(Vraw, 0, al_len(Vraw), true, nil);
                        false -> Hit
                    end,
                    xar_fix_ident_head(Base, Kw);
                false ->
                    xar_lookup_pascal_in(
                        case (Tmod =:= nil orelse Tmod =:= []) of
                            true -> Vraw;
                            false -> (Tmod ++ "/" ++ Vraw)
                        end,
                        Env,
                        Stbl,
                        Kw,
                        Lang
                    )
            end,
            xar_js_adt_tag_checks(
                al_cdr(Vraws),
                Tmod,
                Vn,
                Dtag,
                Lang,
                Env,
                Stbl,
                Kw,
                al_cons((Vn ++ "." ++ Dtag ++ " === \"" ++ Cname ++ "\""), Acc)
            )
    end.

%% Lexicographical byte-order less-than comparison on strings, used to canonicalize TS struct field sets.
% -spec xar_str_lt_loop(string(), string(), integer()) -> boolean().
xar_str_lt_loop(A, B, I) ->
    case (I >= al_len(B)) of
        true -> nil;
        false -> case (I >= al_len(A)) of
            true -> true;
            false -> case (al_at(A, I) < al_at(B, I)) of
                true -> true;
                false -> case (al_at(A, I) > al_at(B, I)) of
                    true -> nil;
                    false -> xar_str_lt_loop(A, B, al_wrap((I + 1)))
                end
            end
        end
    end.

%% Insert a string into an ascending-sorted list without duplicates.
% -spec xar_str_insert_sorted(string(), any()) -> any().
xar_str_insert_sorted(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [S];
        false -> case (S =:= al_car(Xs)) of
            true -> Xs;
            false -> case al_truthy(xar_str_lt_loop(S, al_car(Xs), 0)) of
                true -> al_cons(S, Xs);
                false -> al_cons(al_car(Xs), xar_str_insert_sorted(S, al_cdr(Xs)))
            end
        end
    end.

%% Sort and deduplicate the sanitized TypeScript field names of a declared struct.
xar_ts_sort_field_names(Fnames, Kw, Acc) ->
    case (not (is_list(Fnames) andalso Fnames =/= [])) of
        true -> Acc;
        false ->
            Raw = case is_atom(al_car(Fnames)) of
                true -> al_str(al_car(Fnames));
                false -> al_car(Fnames)
            end,
            Fnm = xar_sanitize_ident(Raw, "ts", Kw),
            xar_ts_sort_field_names(al_cdr(Fnames), Kw, xar_str_insert_sorted(Fnm, Acc))
    end.

%% Canonical sorted field-name set signature for a TypeScript struct entry (or `nil` for non-structs),
%% used to detect indistinguishable structural interfaces across multi-impl trait dispatchers.
xar_ts_entry_struct_sig(E, Env, Stbl) ->
    Eenv = al_vec_get_or(E, 5, Env),
    Tlab = al_at(E, 1),
    Tkey = xar_impl_resolve_tkey(Tlab, Eenv, Stbl),
    case ((not (Tkey =:= nil orelse Tkey =:= [])) andalso maps:is_key(("__is_struct_" ++ Tkey), Stbl)) of
        true ->
            Kw = case (Eenv =:= nil orelse Eenv =:= []) of
                true -> nil;
                false -> xar_env_kw(Eenv)
            end,
            Fnames = maps:get(Tkey, Stbl, nil),
            Sorted = xar_ts_sort_field_names(Fnames, Kw, nil),
            ("S:" ++ string_join(Sorted, ","));
        false -> nil
    end.

%% Map each TypeScript struct field-set signature across `entries` to the list of struct type names
%% sharing that exact structural shape.
xar_ts_collect_struct_sigs(Entries, Env, Stbl, Acc) ->
    case (not (is_list(Entries) andalso Entries =/= [])) of
        true -> Acc;
        false ->
            E = al_car(Entries),
            Sig = xar_ts_entry_struct_sig(E, Env, Stbl),
            xar_ts_collect_struct_sigs(
                al_cdr(Entries),
                Env,
                Stbl,
                case (Sig =:= nil orelse Sig =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Sig, al_cons(al_at(E, 2), al_map_get_or(Acc, Sig, nil)))
                end
            )
    end.

%% Partition TypeScript forwarder entries into unambiguous entries and deduplicated ambiguous struct
%% field-set groups `(vec representative-entry type-names)` so colliding structs never dispatch silently.
xar_ts_split_ambig_structs(Entries, Sigmap, Env, Stbl, Seen, AccOk, AccAmb) ->
    case (not (is_list(Entries) andalso Entries =/= [])) of
        true -> {values, lists:reverse(AccOk), lists:reverse(AccAmb)};
        false ->
            E = al_car(Entries),
            Sig = xar_ts_entry_struct_sig(E, Env, Stbl),
            Hit = case (Sig =:= nil orelse Sig =:= []) of
                true -> nil;
                false -> maps:get(Sig, Sigmap, nil)
            end,
            IsAmb = ((is_list(Hit) andalso Hit =/= []) andalso al_pairp(al_cdr(Hit))),
            case (not al_truthy(IsAmb)) of
                true -> xar_ts_split_ambig_structs(al_cdr(Entries), Sigmap, Env, Stbl, Seen, al_cons(E, AccOk), AccAmb);
                false -> case maps:is_key(Sig, Seen) of
                    true -> xar_ts_split_ambig_structs(al_cdr(Entries), Sigmap, Env, Stbl, Seen, AccOk, AccAmb);
                    false -> xar_ts_split_ambig_structs(
                        al_cdr(Entries),
                        Sigmap,
                        Env,
                        Stbl,
                        al_put(Seen, Sig, true),
                        AccOk,
                        al_cons(al_vec([E, lists:reverse(Hit)]), AccAmb)
                    )
                end
            end
    end.

%% Emit fail-closed TypeScript guards for struct impls sharing identical erased field-name sets.
% -spec xar_ts_ambig_clauses(string(), any(), string(), any(), any(), xar_strlist()) -> string().
xar_ts_ambig_clauses(Nm, Ambigs, Vn, Env, Stbl, Acc) ->
    case (not (is_list(Ambigs) andalso Ambigs =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            G = al_car(Ambigs),
            E = al_at(G, 0),
            Eenv = al_vec_get_or(E, 5, Env),
            Names = string_join(al_at(G, 1), ", "),
            Test = xar_impl_type_test_ex(al_at(E, 1), al_at(E, 3), al_at(E, 4), Vn, "ts", al_at(E, 2), Eenv, Stbl),
            Msg = xar_escape_str(("ambiguous TypeScript struct dispatch for " ++ Nm ++ ": " ++ Names ++ " share identical fields (Alien resolves this statically)")),
            xar_ts_ambig_clauses(
                Nm,
                al_cdr(Ambigs),
                Vn,
                Env,
                Stbl,
                al_cons(("  if (" ++ Test ++ ") {\n    throw new Error(" ++ Msg ++ ");\n  }\n"), Acc)
            )
    end.

%% Build TypeScript `"field" in x` property checks for every field of a declared struct interface.
% -spec xar_ts_struct_in_checks(any(), string(), any(), any()) -> any().
xar_ts_struct_in_checks(Fnames, Vn, Kw, Acc) ->
    case (not (is_list(Fnames) andalso Fnames =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Raw = case is_atom(al_car(Fnames)) of
                true -> al_str(al_car(Fnames));
                false -> al_car(Fnames)
            end,
            Fnm = xar_sanitize_ident(Raw, "ts", Kw),
            xar_ts_struct_in_checks(al_cdr(Fnames), Vn, Kw, al_cons(("\"" ++ Fnm ++ "\" in " ++ Vn), Acc))
    end.

%% Runtime test a dispatching forwarder uses for one impl's concrete type (including primitives,
%% symbols, nil-inclusive booleans, structs, ADTs, primitive vectors, maps, and length-indexed
%% vectors), or `""` when the type has no cheap test and becomes the fallback clause.
% -spec xar_impl_type_test_ex(string(), integer(), string(), string(), string(), string(), any(), any()) -> string().
xar_impl_type_test_ex(Tlab, Vlen, Elem, Vn, Lang, Tystr, Env, Stbl) ->
    Kw = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_kw(Env)
    end,
    Tkey = xar_impl_resolve_tkey(Tlab, Env, Stbl),
    Vraws = case (Tkey =:= nil orelse Tkey =:= []) of
        true -> nil;
        false -> maps:get(("__adt_vraws_" ++ Tkey), Stbl, nil)
    end,
    IsStruct = ((not (Tkey =:= nil orelse Tkey =:= [])) andalso maps:is_key(("__is_struct_" ++ Tkey), Stbl)),
    case (Lang =:= "py") of
        true -> case al_truthy(xar_pjtr_m_str_in(Tlab, "int", "num", "number")) of
            true -> case al_truthy(xar_str_eq2(Tlab, "num", "number")) of
                true -> ("isinstance(" ++ Vn ++ ", (int, float)) and not isinstance(" ++ Vn ++ ", bool)");
                false -> ("isinstance(" ++ Vn ++ ", int) and not isinstance(" ++ Vn ++ ", bool)")
            end;
            false -> case al_truthy(xar_pjtr_m_str_in(Tlab, "bool", "i64", "f64", "str", "sym", "map")) of
                true -> xar_pjtr_m_str_case(
                    Tlab,
                    ("bool")(("(" ++ Vn ++ " is None or isinstance(" ++ Vn ++ ", bool))")),
                    ("i64")(("isinstance(" ++ Vn ++ ", int) and not isinstance(" ++ Vn ++ ", bool)")),
                    ("f64")(("isinstance(" ++ Vn ++ ", float)")),
                    ("str")(("isinstance(" ++ Vn ++ ", str)")),
                    ("sym")(("isinstance(" ++ Vn ++ ", _AlSym)")),
                    else_(("isinstance(" ++ Vn ++ ", dict)"))
                );
                false -> case al_truthy(xar_pjtr_m_str_in(Tlab, "f64-vec", "f32-vec")) of
                    true -> xar_py_elem_guard(xar_impl_len_guard(("isinstance(" ++ Vn ++ ", list)"), Vn, Vlen, "py"), Vn, "f64");
                    false -> case al_truthy(xar_pjtr_m_str_in(Tlab, "i64-vec", "i32-vec", "u8-vec")) of
                        true -> xar_py_elem_guard(xar_impl_len_guard(("isinstance(" ++ Vn ++ ", list)"), Vn, Vlen, "py"), Vn, "i64");
                        false -> case al_truthy(xar_pjtr_m_str_in(Tlab, "list", "vec", "pvec")) of
                            true -> xar_py_elem_guard(xar_impl_len_guard(("isinstance(" ++ Vn ++ ", list)"), Vn, Vlen, "py"), Vn, Elem);
                            false -> case (not (Vraws =:= nil orelse Vraws =:= [])) of
                                true -> Tmod = xar_tkey_mod(Tkey, Stbl),
                                Cls = xar_py_adt_variant_names(Vraws, Tmod, Env, Stbl, Kw, nil),
                                case (Cls =:= nil orelse Cls =:= []) of
                                    true -> "";
                                    false -> case al_null(al_cdr(Cls)) of
                                        true -> ("isinstance(" ++ Vn ++ ", " ++ al_car(Cls) ++ ")");
                                        false -> ("isinstance(" ++ Vn ++ ", (" ++ string_join(Cls, ", ") ++ "))")
                                    end
                                end;
                                false -> case al_truthy(xar_ident_like_p(Tystr)) of
                                    true -> ("isinstance(" ++ Vn ++ ", " ++ Tystr ++ ")");
                                    false -> ""
                                end
                            end
                        end
                    end
                end
            end
        end;
        false -> case al_truthy(xar_pjtr_m_str_in(Tlab, "int", "num", "number")) of
            true -> case al_truthy(xar_str_eq2(Tlab, "num", "number")) of
                true -> ("(typeof " ++ Vn ++ " === \"bigint\" || typeof " ++ Vn ++ " === \"number\")");
                false -> ("typeof " ++ Vn ++ " === \"bigint\"")
            end;
            false -> case al_truthy(xar_pjtr_m_str_in(Tlab, "bool", "i64", "f64", "str", "sym", "map")) of
                true -> xar_pjtr_m_str_case(
                    Tlab,
                    ("bool")(("(" ++ Vn ++ " === null || typeof " ++ Vn ++ " === \"boolean\")")),
                    ("i64")(("typeof " ++ Vn ++ " === \"bigint\"")),
                    ("f64")(("typeof " ++ Vn ++ " === \"number\"")),
                    ("str")(("typeof " ++ Vn ++ " === \"string\"")),
                    ("sym")(("typeof " ++ Vn ++ " === \"symbol\"")),
                    else_((Vn ++ " instanceof Map"))
                );
                false -> case al_truthy(xar_pjtr_m_str_in(Tlab, "f64-vec", "f32-vec", "i32-vec", "u8-vec")) of
                    true -> Ct = xar_pjtr_m_str_case(
                        Tlab,
                        ("f64-vec")("Float64Array"),
                        ("f32-vec")("Float32Array"),
                        ("i32-vec")("Int32Array"),
                        else_("Uint8Array")
                    ),
                    xar_impl_len_guard((Vn ++ " instanceof " ++ Ct), Vn, Vlen, Lang);
                    false -> case al_truthy(xar_pjtr_m_str_in(Tlab, "i64-vec", "list", "vec", "pvec")) of
                        true -> xar_impl_len_guard(("Array.isArray(" ++ Vn ++ ")"), Vn, Vlen, Lang);
                        false -> case (not (Vraws =:= nil orelse Vraws =:= [])) of
                            true -> Tmod_1 = xar_tkey_mod(Tkey, Stbl),
                            Dtag = al_map_get_or(Stbl, ("__adt_dtag_" ++ Tkey), "tag"),
                            Chks = xar_js_adt_tag_checks(Vraws, Tmod_1, Vn, Dtag, Lang, Env, Stbl, Kw, nil),
                            case (Chks =:= nil orelse Chks =:= []) of
                                true -> "";
                                false -> case al_null(al_cdr(Chks)) of
                                    true -> ("(" ++ Vn ++ " !== null && typeof " ++ Vn ++ " === \"object\" && " ++ al_car(Chks) ++ ")");
                                    false -> ("(" ++ Vn ++ " !== null && typeof " ++ Vn ++ " === \"object\" && (" ++ string_join(Chks, " || ") ++ "))")
                                end
                            end;
                            false -> case ((Lang =:= "ts") andalso al_truthy(IsStruct)) of
                                true -> Fnames = maps:get(Tkey, Stbl, nil),
                                Inchks = xar_ts_struct_in_checks(Fnames, Vn, Kw, nil),
                                Nf = xar_proper_list_len(Fnames),
                                case (Inchks =:= nil orelse Inchks =:= []) of
                                    true -> ("(" ++ Vn ++ " !== null && typeof " ++ Vn ++ " === \"object\" && !Array.isArray(" ++ Vn ++ ") && !(" ++ Vn ++ " instanceof Map) && Object.keys(" ++ Vn ++ ").length === 0)");
                                    false -> ("(" ++ Vn ++ " !== null && typeof " ++ Vn ++ " === \"object\" && !Array.isArray(" ++ Vn ++ ") && " ++ string_join(Inchks, " && ") ++ " && Object.keys(" ++ Vn ++ ").length === " ++ al_str(Nf) ++ ")")
                                end;
                                false -> case ((Lang =:= "js") andalso
                                    al_truthy(xar_ident_like_p(Tystr)) andalso
                                    (not al_truthy(xar_js_prim_tyname_p(Tystr)))) of
                                    true -> (Vn ++ " instanceof " ++ Tystr);
                                    false -> ""
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Split dispatcher entries into those carrying a cheap runtime test and those without one.
% -spec xar_split_testable(any(), string(), string(), any(), any(), any(), any()) -> any().
xar_split_testable(Entries, Lang, Vn, Env, Stbl, AccT, AccU) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> {values, lists:reverse(AccT), lists:reverse(AccU)};
        false ->
            E = al_car(Entries),
            Eenv = al_vec_get_or(E, 5, Env),
            Tst = xar_impl_type_test_ex(al_at(E, 1), al_at(E, 3), al_at(E, 4), Vn, Lang, al_at(E, 2), Eenv, Stbl),
            case (al_len(Tst) =:= 0) of
                true -> xar_split_testable(al_cdr(Entries), Lang, Vn, Env, Stbl, AccT, al_cons(E, AccU));
                false -> xar_split_testable(al_cdr(Entries), Lang, Vn, Env, Stbl, al_cons(E, AccT), AccU)
            end
    end.

%% Order dispatcher entries so every testable impl is checked before the single untestable impl that
%% becomes the catch-all clause (a catch-all must never shadow a guarded one), with a `num` impl tested
%% after the `int`/`i64`/`f64` impls whose values it also accepts.
% -spec xar_order_entries(any(), string(), string(), any(), any()) -> any().
xar_order_entries(Entries, Lang, Vn, Env, Stbl) ->
    {values, Tst0, Unt} = xar_split_testable(Entries, Lang, Vn, Env, Stbl, nil, nil),
    Tst = xar_num_impls_last(Tst0, fun(E) -> al_at(E, 1) end),
    case (Unt =:= nil orelse Unt =:= []) of
        true -> Tst;
        false -> xar_append_fast(Tst, [al_car(Unt)])
    end.

%% Check whether an impl defines a given trait method.
% -spec xar_impl_has_member_p(any(), string()) -> boolean().
xar_impl_has_member_p(F, Mlow) ->
    (not al_null(xar_filter(xar_impl_members(F), fun(D) -> (string:lowercase(xar_impl_member_name(D)) =:= Mlow) end))).

%% Collect `(function-name head-label rendered-type sized-len elem-head impl-env)` for every impl record
%% defining one trait method, using each impl's own module scope for function names and type guards.
% -spec xar_impl_entries_for(string(), string(), any(), any(), any(), any(), any(), any(), any()) -> any().
xar_impl_entries_for(Mlow, Tkey, Recs, Lang, Kw, Env, EmitMod, Stbl, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Rec = al_car(Recs),
            F = xar_impl_rec_form(Rec),
            Imod = xar_impl_rec_mod(Rec),
            Ienv = xar_impl_rec_env(Rec, Env),
            {values, _Traw, Ty} = xar_impl_hdr(F),
            xar_impl_entries_for(
                Mlow,
                Tkey,
                al_cdr(Recs),
                Lang,
                Kw,
                Env,
                EmitMod,
                Stbl,
                case al_truthy(xar_impl_has_member_p(F, Mlow)) of
                    true ->
                        al_cons(al_vec([
                    xar_impl_fn_name_for((xar_impl_base_raw_in(Tkey, Imod, Ty) ++ "-" ++ Mlow), Imod, EmitMod, Lang, Kw),
                    xar_ty_head_label(Ty),
                    xar_render_type_in(Ty, Lang, Kw, Ienv, xar_stbl_rust_dyn(Stbl, Lang)),
                    xar_ty_sized_len(Ty),
                    xar_ty_elem_head(Ty),
                    Ienv
                ]), Acc);
                    false -> Acc
                end
            )
    end.

%% Index of the parameter a trait method dispatches on: the first one declared with the trait's own
%% type variable, or -1 when the header names none (such a method cannot be dispatched on).
% -spec xar_trait_dispatch_idx_loop(any(), string(), integer()) -> integer().
xar_trait_dispatch_idx_loop(Params, Tyvar, I) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> -1;
        false ->
            {values, _Ps, HasTy, Ty} = xar_split_typed_item(al_car(Params)),
            case (al_truthy(HasTy) andalso is_atom(Ty) andalso (string:lowercase(al_str(Ty)) =:= Tyvar)) of
                true -> I;
                false -> xar_trait_dispatch_idx_loop(al_cdr(Params), Tyvar, al_wrap((I + 1)))
            end
    end.

%% Dispatch parameter index of one trait method, read from the trait declaration when it is in scope.
% -spec xar_trait_dispatch_idx(string(), any()) -> integer().
xar_trait_dispatch_idx(Mlow, Tf) ->
    case (Tf =:= nil orelse Tf =:= []) of
        true -> 0;
        false ->
            {values, _Tr, Tyvar} = xar_trait_hdr(Tf),
            Decls = xar_filter(xar_trait_methods(Tf), fun(D) -> (string:lowercase(al_str(al_car(D))) =:= Mlow) end),
            case ((Decls =:= nil orelse Decls =:= []) orelse (Tyvar =:= "")) of
                true -> -1;
                false -> xar_trait_dispatch_idx_loop(al_car(al_cdr(al_car(Decls))), Tyvar, 0)
            end
    end.

%% Parameter names a forwarder declares, read from the trait method header when it is in scope and
%% from the defining impl member otherwise.
% -spec xar_forwarder_params(string(), any(), any(), any(), any(), any(), any()) -> any().
xar_forwarder_params(Mlow, Tf, Impls, Env, Stbl, Lang, Kw) ->
    Decls = case (Tf =:= nil orelse Tf =:= []) of
        true -> nil;
        false -> xar_filter(xar_trait_methods(Tf), fun(D) -> (string:lowercase(al_str(al_car(D))) =:= Mlow) end)
    end,
    Params = case (not (Decls =:= nil orelse Decls =:= [])) of
        true -> al_car(al_cdr(al_car(Decls)));
        false ->
            Ds = case (Impls =:= nil orelse Impls =:= []) of
                true -> nil;
                false ->
                    xar_filter(
                        xar_impl_members(al_car(Impls)),
                        fun(D_1) -> (string:lowercase(xar_impl_member_name(D_1)) =:= Mlow) end
                    )
            end,
            case (Ds =:= nil orelse Ds =:= []) of
                true -> nil;
                false -> al_car(al_cdr(al_cdr(al_car(Ds))))
            end
    end,
    {values, Pn, _Pt} = xar_prep_struct_fields_in(Params, Env, Stbl, Lang, Kw, nil, nil),
    Pn.

%% Emit the dispatch clauses of a multi-impl forwarder; unless `force-guard` is set, the last entry
%% stays unguarded so the forwarder always resolves to some impl.
% -spec xar_forwarder_clauses(any(), string(), string(), string(), boolean(), any(), any(), xar_strlist()) -> string().
xar_forwarder_clauses(Entries, Pstr, Vn, Lang, ForceGuard, Env, Stbl, Acc) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            E = al_car(Entries),
            Eenv = al_vec_get_or(E, 5, Env),
            Last = ((not al_truthy(ForceGuard)) andalso al_null(al_cdr(Entries))),
            Test = case al_truthy(Last) of
                true -> "";
                false -> xar_impl_type_test_ex(al_at(E, 1), al_at(E, 3), al_at(E, 4), Vn, Lang, al_at(E, 2), Eenv, Stbl)
            end,
            Call = (al_at(E, 0) ++ "(" ++ Pstr ++ ")"),
            xar_forwarder_clauses(
                al_cdr(Entries),
                Pstr,
                Vn,
                Lang,
                ForceGuard,
                Env,
                Stbl,
                al_cons(case (Lang =:= "py") of
                    true -> case (al_len(Test) =:= 0) of
                        true -> ("    return " ++ Call ++ "\n");
                        false -> ("    if " ++ Test ++ ":\n        return " ++ Call ++ "\n")
                    end;
                    false -> case (al_len(Test) =:= 0) of
                        true -> ("  return " ++ Call ++ ";\n");
                        false -> ("  if (" ++ Test ++ ") {\n    return " ++ Call ++ ";\n  }\n")
                    end
                end, Acc)
            )
    end.

%% Render the monomorphic forwarder for one trait method: a direct alias when a single impl provides
%% it, a first-argument type dispatch when several do, and fail-closed errors in TypeScript whenever
%% multiple struct impls share identical erased field-name sets; `ts-lhs` when non-empty emits an
%% assignment `(mod as any).nm = ...` for cross-namespace TypeScript impls.
% -spec xar_render_forwarder_ex(string(), any(), xar_strlist(), string(), integer(), string(), any(), any()) -> string().
xar_render_forwarder_ex(Nm, Entries0, Pns, Lang, Didx, TsLhs, Env, Stbl) ->
    Note = "Alien resolves this trait method statically; this view forwards to the impls.",
    Vn = case ((Didx < 0) orelse (Didx >= xar_proper_list_len(Pns))) of
        true -> "";
        false -> al_nth(Didx, Pns)
    end,
    UseAssign = ((Lang =:= "ts") andalso (al_len(TsLhs) > 0)),
    case ((Lang =:= "ts") andalso (not (Vn =:= "")) andalso al_pairp(al_cdr(Entries0))) of
        true ->
            Sigmap = xar_ts_collect_struct_sigs(Entries0, Env, Stbl, #{}),
            {values, OkEntries, Ambigs} = xar_ts_split_ambig_structs(Entries0, Sigmap, Env, Stbl, #{}, nil, nil),
            case (not (Ambigs =:= nil orelse Ambigs =:= [])) of
                true ->
                    {values, Tst, Unt} = xar_split_testable(OkEntries, "ts", Vn, Env, Stbl, nil, nil),
                    Pstr = string_join(Pns, ", "),
                    OkCode = xar_forwarder_clauses(Tst, Pstr, Vn, "ts", true, Env, Stbl, nil),
                    AmbCode = xar_ts_ambig_clauses(Nm, Ambigs, Vn, Env, Stbl, nil),
                    TailCode = case (Unt =:= nil orelse Unt =:= []) of
                        true -> ("  throw new Error(" ++ xar_escape_str(("no matching impl for " ++ Nm)) ++ ");\n");
                        false -> ("  return " ++ al_at(al_car(Unt), 0) ++ "(" ++ Pstr ++ ");\n")
                    end,
                    case al_truthy(UseAssign) of
                        true -> ("// " ++ Note ++ "\n" ++ TsLhs ++ " = function(" ++ xar_ts_any_params(Pns, nil) ++ "): any {\n" ++ OkCode ++ AmbCode ++ TailCode ++ "};\n\n");
                        false -> ("// " ++ Note ++ "\nexport function " ++ Nm ++ "(" ++ xar_ts_any_params(Pns, nil) ++ "): any {\n" ++ OkCode ++ AmbCode ++ TailCode ++ "}\n\n")
                    end;
                false ->
                    Entries = xar_order_entries(Entries0, Lang, Vn, Env, Stbl),
                    case al_null(al_cdr(Entries)) of
                        true ->
                            case al_truthy(UseAssign) of
                                true -> ("// " ++ Note ++ "\n" ++ TsLhs ++ " = " ++ al_at(al_car(Entries), 0) ++ ";\n\n");
                                false -> ("// " ++ Note ++ "\nexport const " ++ Nm ++ " = " ++ al_at(al_car(Entries), 0) ++ ";\n\n")
                            end;
                        false ->
                            Pstr_1 = string_join(Pns, ", "),
                            Body = xar_forwarder_clauses(Entries, Pstr_1, Vn, Lang, nil, Env, Stbl, nil),
                            case al_truthy(UseAssign) of
                                true -> ("// " ++ Note ++ "\n" ++ TsLhs ++ " = function(" ++ xar_ts_any_params(Pns, nil) ++ "): any {\n" ++ Body ++ "};\n\n");
                                false -> ("// " ++ Note ++ "\nexport function " ++ Nm ++ "(" ++ xar_ts_any_params(Pns, nil) ++ "): any {\n" ++ Body ++ "}\n\n")
                            end
                    end
            end;
        false ->
            Entries_1 = case (Vn =:= "") of
                true -> [al_car(Entries0)];
                false -> xar_order_entries(Entries0, Lang, Vn, Env, Stbl)
            end,
            case al_null(al_cdr(Entries_1)) of
                true ->
                    case (Lang =:= "py") of
                        true -> ("# " ++ Note ++ "\n" ++ Nm ++ " = " ++ al_at(al_car(Entries_1), 0) ++ "\n\n");
                        false -> case al_truthy(UseAssign) of
                            true -> ("// " ++ Note ++ "\n" ++ TsLhs ++ " = " ++ al_at(al_car(Entries_1), 0) ++ ";\n\n");
                            false -> case (Lang =:= "ts") of
                                true -> ("// " ++ Note ++ "\nexport const " ++ Nm ++ " = " ++ al_at(al_car(Entries_1), 0) ++ ";\n\n");
                                false -> ("// " ++ Note ++ "\nconst " ++ Nm ++ " = " ++ al_at(al_car(Entries_1), 0) ++ ";\n\n")
                            end
                        end
                    end;
                false ->
                    Pstr_2 = string_join(Pns, ", "),
                    Body_1 = xar_forwarder_clauses(Entries_1, Pstr_2, Vn, Lang, nil, Env, Stbl, nil),
                    case (Lang =:= "py") of
                        true -> ("# " ++ Note ++ "\ndef " ++ Nm ++ "(" ++ Pstr_2 ++ "):\n" ++ Body_1 ++ "\n");
                        false -> case al_truthy(UseAssign) of
                            true -> ("// " ++ Note ++ "\n" ++ TsLhs ++ " = function(" ++ xar_ts_any_params(Pns, nil) ++ "): any {\n" ++ Body_1 ++ "};\n\n");
                            false -> case (Lang =:= "ts") of
                                true -> ("// " ++ Note ++ "\nexport function " ++ Nm ++ "(" ++ xar_ts_any_params(Pns, nil) ++ "): any {\n" ++ Body_1 ++ "}\n\n");
                                false -> ("// " ++ Note ++ "\nfunction " ++ Nm ++ "(" ++ Pstr_2 ++ ") {\n" ++ Body_1 ++ "}\n\n")
                            end
                        end
                    end
            end
    end.

%% Type every forwarder parameter `any` in TypeScript, since one forwarder spans several impls.
% -spec xar_ts_any_params(xar_strlist(), xar_strlist()) -> string().
xar_ts_any_params(Pns, Acc) ->
    case (Pns =:= nil orelse Pns =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false -> xar_ts_any_params(al_cdr(Pns), al_cons((al_car(Pns) ++ ": any"), Acc))
    end.

%% Method names a trait exposes, read from the declaration when it is in scope and from the first
%% impl otherwise.
xar_trait_method_lows(Tf, Impls) ->
    case (Tf =:= nil orelse Tf =:= []) of
        true ->
            case (Impls =:= nil orelse Impls =:= []) of
                true -> nil;
                false ->
                    xar_map_list(
                        xar_impl_members(al_car(Impls)),
                        fun(D) -> string:lowercase(xar_impl_member_name(D)) end
                    )
            end;
        false -> xar_map_list(xar_trait_methods(Tf), fun(D_1) -> string:lowercase(al_str(al_car(D_1))) end)
    end.

%% Qualified forwarder identifier for a trait method in Py/JS (`m__cmp` when declared in module `m`),
%% or bare identifier in TS/Rust where the enclosing namespace qualifies it.
% -spec xar_trait_fwd_ident(string(), any(), string(), any()) -> string().
xar_trait_fwd_ident(Mlow, Tmod, Lang, Kw) ->
    Base = xar_sanitize_ident(Mlow, Lang, Kw),
    case ((not (Tmod =:= nil orelse Tmod =:= [])) andalso al_truthy(xar_str_eq2(Lang, "py", "js"))) of
        true -> xar_fix_ident_head((xar_mod_flat_pfx(Tmod, Lang, Kw) ++ "__" ++ Base), Kw);
        false -> Base
    end.

%% Emit every monomorphic forwarder of a trait once all its impls are known, skipping any method
%% name the trait's module already defines as an ordinary function.
% -spec xar_render_trait_forwarders_loop(any(), string(), any(), any(), any(), any(), any(), boolean(), any(), any(), any(), xar_strlist()) -> string().
xar_render_trait_forwarders_loop(Mlows, Tkey, Tf, Recs, Impls, Env, EmitMod, TsAssign, Stbl, Lang, Kw, Acc) ->
    case (Mlows =:= nil orelse Mlows =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Mlow = al_car(Mlows),
            Tmod = xar_trait_key_mod(Tkey, Stbl),
            Entries = xar_impl_entries_for(Mlow, Tkey, Recs, Lang, Kw, Env, EmitMod, Stbl, nil),
            Skip = ((Entries =:= nil orelse Entries =:= []) orelse
                (not al_truthy(xar_trait_owns_method_p(Tkey, Mlow, Stbl)))),
            Nm = xar_trait_fwd_ident(Mlow, Tmod, Lang, Kw),
            TsLhs = case (al_truthy(TsAssign) andalso (not (Tmod =:= nil orelse Tmod =:= []))) of
                true -> ("(" ++ xar_fmt_mod_path(Tmod, "ts", Kw) ++ " as any)." ++ Nm);
                false -> ""
            end,
            Code = case al_truthy(Skip) of
                true -> "";
                false ->
                    xar_render_forwarder_ex(
                        Nm,
                        Entries,
                        xar_forwarder_params(Mlow, Tf, Impls, Env, Stbl, Lang, Kw),
                        Lang,
                        xar_trait_dispatch_idx(Mlow, Tf),
                        TsLhs,
                        Env,
                        Stbl
                    )
            end,
            xar_render_trait_forwarders_loop(
                al_cdr(Mlows),
                Tkey,
                Tf,
                Recs,
                Impls,
                Env,
                EmitMod,
                TsAssign,
                Stbl,
                Lang,
                Kw,
                case (al_len(Code) =:= 0) of
                    true -> Acc;
                    false -> al_cons(Code, Acc)
                end
            )
    end.

%% Monomorphic forwarders for one trait, emitted beside its last impl so bare and qualified
%% trait-method calls resolve in Py/JS/TS across both same-module and cross-module impls.
% -spec xar_render_trait_forwarders(string(), any(), any(), any()) -> string().
xar_render_trait_forwarders(Tkey, Env, Stbl, Lang) ->
    Tf = xar_trait_form_of(Tkey, Stbl),
    Recs = xar_trait_impl_recs(Tkey, Stbl),
    Impls = xar_trait_impls(Tkey, Stbl),
    Kw = xar_env_kw(Env),
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    Cm = xar_env_curmod(Env),
    TsWrapNs = ((Lang =:= "ts") andalso
        (Cm =:= nil orelse Cm =:= []) andalso
        (not (Tmod =:= nil orelse Tmod =:= []))),
    TsAssign = ((Lang =:= "ts") andalso
        (not (Cm =:= nil orelse Cm =:= [])) andalso
        (not (Tmod =:= nil orelse Tmod =:= [])) andalso
        (not (Cm =:= Tmod))),
    EmitMod = Cm,
    Body = xar_render_trait_forwarders_loop(
        xar_trait_method_lows(Tf, Impls),
        Tkey,
        Tf,
        Recs,
        Impls,
        Env,
        EmitMod,
        TsAssign,
        Stbl,
        Lang,
        Kw,
        nil
    ),
    case (al_truthy(TsWrapNs) andalso (al_len(Body) > 0)) of
        true -> ("export namespace " ++ xar_fmt_mod_path(Tmod, "ts", Kw) ++ " {\n" ++ xar_indent_block(Body, "  ") ++ "}\n\n");
        false -> Body
    end.

%% Render the Rust forwarders of a trait: a generic free function per declared method, bounded by the
%% trait so a bare trait-method call resolves for every impl, and a concrete forwarder when only an
%% impl is in scope or a single impl provides a method no argument dispatches on (nothing could infer
%% the generic's type parameter at a call).
% -spec xar_rust_trait_fwd_loop(any(), string(), any(), any(), any(), any(), any(), xar_strlist()) -> string().
xar_rust_trait_fwd_loop(Mlows, Tkey, Tf, Recs, Env, Stbl, Kw, Acc) ->
    case (Mlows =:= nil orelse Mlows =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Mlow = al_car(Mlows),
            Defs = xar_filter(Recs, fun(R) -> xar_impl_has_member_p(xar_impl_rec_form(R), Mlow) end),
            Decls = case (Tf =:= nil orelse Tf =:= []) of
                true -> nil;
                false -> xar_filter(xar_trait_methods(Tf), fun(D) -> (string:lowercase(al_str(al_car(D))) =:= Mlow) end)
            end,
            xar_rust_trait_fwd_loop(
                al_cdr(Mlows),
                Tkey,
                Tf,
                Recs,
                Env,
                Stbl,
                Kw,
                case ((Defs =:= nil orelse Defs =:= []) orelse
                    (not al_truthy(xar_trait_owns_method_p(Tkey, Mlow, Stbl)))) of
                    true -> Acc;
                    false -> case ((not (Decls =:= nil orelse Decls =:= [])) andalso
                        al_null(al_cdr(Defs)) andalso
                        al_null(xar_trait_dispatch_idxs(Mlow, Tf))) of
                        true -> al_cons(xar_rust_concrete_forwarder(Mlow, Tkey, al_car(Defs), Env, Stbl, Kw), Acc);
                        false -> case (not (Decls =:= nil orelse Decls =:= [])) of
                            true -> al_cons(xar_rust_generic_forwarder(Mlow, al_car(Decls), Tf, Tkey, Env, Stbl, Kw), Acc);
                            false -> case (not al_null(al_cdr(Defs))) of
                                true -> Acc;
                                false -> al_cons(xar_rust_concrete_forwarder(Mlow, Tkey, al_car(Defs), Env, Stbl, Kw), Acc)
                            end
                        end
                    end
                end
            )
    end.

%% Emit the generic Rust forwarder of one declared trait method, taking its implementing arguments as
%% a bounded type parameter and calling the method through that bound.
% -spec xar_rust_generic_forwarder(string(), any(), any(), string(), any(), any(), any()) -> string().
xar_rust_generic_forwarder(Mlow, Decl, Tf, Tkey, Env, Stbl, Kw) ->
    {values, _Tr, Tyvar} = xar_trait_hdr(Tf),
    Tv = case (Tyvar =:= "") of
        true -> "A";
        false -> xar_pascal_ident(Tyvar, Kw)
    end,
    Tvlow = case (Tyvar =:= "") of
        true -> "a";
        false -> Tyvar
    end,
    StblTp = xar_stbl_with_tpset(Stbl, al_put(#{}, Tvlow, Tv)),
    Tname = xar_trait_pascal_in(Tkey, Env, Stbl, Kw, "rust"),
    Nm = xar_sanitize_ident(Mlow, "rust", Kw),
    {values, _M, Params, HasRet, Ret} = xar_trait_method_parts(Decl),
    {values, Pn, Pt} = xar_prep_struct_fields_in(Params, Env, StblTp, "rust", Kw, nil, nil),
    ("// " ++ xar_sanitize_comment(
    ("Alien resolves trait method " ++ Mlow ++ " statically; this view forwards through the trait bound."),
    true
) ++ "\n" ++ "pub fn " ++ Nm ++ "<" ++ Tv ++ ": " ++ Tname ++ case al_truthy(xar_str_in_list_p(Mlow, xar_trait_default_lows(Tf))) of
    true -> " + Clone";
    false -> ""
end ++ ">(" ++ xar_pjtr_m_fmt_fields(Pn, Pt, "Val", "", "", ", ", nil) ++ ") -> " ++ case al_truthy(HasRet) of
    true -> xar_render_type_in(Ret, "rust", Kw, Env, StblTp);
    false -> "Val"
end ++ " {\n    " ++ xar_t18b_rust_fwd_call(Tf, Tv, Nm, Pn) ++ "\n}\n\n").

%% Emit a concrete Rust forwarder for a method whose trait declaration is not in scope: call the
%% per-impl free function when the trait was never declared, or `<T as Trait>::m` when it was.
% -spec xar_rust_concrete_forwarder(string(), string(), any(), any(), any(), any()) -> string().
xar_rust_concrete_forwarder(Mlow, Tkey, Rec, Env, Stbl, Kw) ->
    Impl = xar_impl_rec_form(Rec),
    Imod = xar_impl_rec_mod(Rec),
    {values, _Traw, Ty} = xar_impl_hdr(Impl),
    HasTrait = (not al_null(xar_trait_form_of(Tkey, Stbl))),
    D = al_car(xar_filter(
    xar_impl_members(Impl),
    fun(M) -> (string:lowercase(xar_impl_member_name(M)) =:= Mlow) end
)),
    Tystr = xar_render_type_in(Ty, "rust", Kw, Env, xar_stbl_rust_dyn(Stbl, "rust")),
    Tname = xar_trait_pascal_in(Tkey, Env, Stbl, Kw, "rust"),
    Nm = xar_sanitize_ident(Mlow, "rust", Kw),
    Target = case al_truthy(HasTrait) of
        true -> ("<" ++ Tystr ++ " as " ++ Tname ++ ">::" ++ Nm);
        false -> xar_impl_fn_name_for((xar_impl_base_raw_in(Tkey, Imod, Ty) ++ "-" ++ Mlow), Imod, Imod, "rust", Kw)
    end,
    {values, Params, HasRet, Ret} = xar_def_sig_parts(D),
    {values, Pn, Pt} = xar_prep_struct_fields_in(Params, Env, Stbl, "rust", Kw, nil, nil),
    ("// " ++ xar_sanitize_comment(
    ("Alien resolves trait method " ++ Mlow ++ " statically; this view forwards to the single impl."),
    true
) ++ "\n" ++ "pub fn " ++ Nm ++ "(" ++ xar_pjtr_m_fmt_fields(Pn, Pt, "Val", "", "", ", ", nil) ++ ") -> " ++ case al_truthy(HasRet) of
    true -> xar_render_type_in(Ret, "rust", Kw, Env, Stbl);
    false -> "Val"
end ++ " {\n    " ++ Target ++ "(" ++ string_join(Pn, ", ") ++ ")\n}\n\n").

%% Monomorphic Rust forwarders for one trait, emitted in the trait's declaring module.
% -spec xar_rust_trait_forwarders(string(), any(), any()) -> string().
xar_rust_trait_forwarders(Tkey, Env, Stbl) ->
    Tf = xar_trait_form_of(Tkey, Stbl),
    Recs = xar_trait_impl_recs(Tkey, Stbl),
    Impls = xar_trait_impls(Tkey, Stbl),
    xar_rust_trait_fwd_loop(
        xar_trait_method_lows(Tf, Impls),
        Tkey,
        Tf,
        Recs,
        Env,
        Stbl,
        xar_env_kw(Env),
        nil
    ).

%% Drop the trailing blank lines a nested rendered block carries, so an enclosing `impl` or class
%% closes right after its last item.
% -spec xar_trim_trailing_blank(string()) -> string().
xar_trim_trailing_blank(S) ->
    N = al_len(S),
    case ((N >= 2) andalso
        (al_at(S, al_wrap((N - 1))) =:= 10) andalso
        (al_at(S, al_wrap((N - 2))) =:= 10)) of
        true -> xar_trim_trailing_blank(al_sub(S, 0, al_wrap((N - 1))));
        false -> S
    end.

%% Render a Wave-T9C `(impl (Ord i64) ...)` declaration: the member bodies plus the idiomatic impl
%% bundle each target uses (Python class, frozen JS object, typed TS dictionary, Rust impl block).
%% When a trait was never declared in this unit, Rust emits plain functions instead of inventing an
%% `impl` block and TypeScript omits the undeclared interface annotation. Parameterized impls become
%% constrained generic classes, factories or `impl<...>` blocks.
xar_render_impl_env(F, Env, Stbl, Lang) ->
    case ((Lang =:= "rust") andalso
        al_truthy(xar_t18b_tkey_is_dyn_p(xar_resolve_trait_key_env(al_str(xar_t15_impl_trait(F)), Env, Stbl), Stbl))) of
        true -> xar_t18b_rust_dyn_impl(F, Env, Stbl);
        false -> case al_truthy(xar_t15_impl_p(F, Env, Stbl)) of
            true -> xar_t15_pjtr_impl(F, Env, Stbl, Lang);
            false -> {values, Traw, Ty} = xar_impl_hdr(F),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Tmod = xar_trait_key_mod(Tkey, Stbl),
            HasTrait = (not al_null(xar_trait_form_of(Tkey, Stbl))),
            Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, Lang),
            Label = xar_impl_label_in(Tkey, Tname, Ty, Env, Stbl, Kw, Lang),
            Ds = xar_impl_members(F),
            Renamed = xar_impl_renamed_members_in(F, Tkey, Cm),
            Nms = xar_impl_member_names_in(F, Tkey, Env, Lang, Kw),
            Tbl = xar_impl_member_table(Ds, Nms, Lang, Kw, nil),
            Note = xar_sanitize_comment(("Alien impl (" ++ Tname ++ " " ++ xar_ty_expr_label(Ty) ++ ")"), true),
            Recs = xar_trait_impl_recs(Tkey, Stbl),
            IsLast = xar_impl_is_last_rec_p(F, Cm, Recs),
            RsEmitFwd = case al_truthy(HasTrait) of
                true -> case (Cm =:= Tmod) of true -> xar_impl_is_last_in_mod_p(F, Cm, Tmod, Recs); false -> nil end;
                false -> IsLast
            end,
            Fwd = case (Lang =:= "rust") of
                true -> case al_truthy(RsEmitFwd) of
                    true -> xar_rust_trait_forwarders(Tkey, Env, Stbl);
                    false -> ""
                end;
                false -> case (not al_truthy(IsLast)) of
                    true -> "";
                    false -> xar_render_trait_forwarders(Tkey, Env, Stbl, Lang)
                end
            end,
            {values, Tvars, Bounds, StblIp} = xar_impl_tparams(F, Stbl, Lang, Kw),
            Tystr = xar_render_type_in(Ty, Lang, Kw, Env, xar_stbl_rust_dyn(StblIp, Lang)),
            Cnote = case (Tvars =:= nil orelse Tvars =:= []) of
                true -> "";
                false -> (" requires " ++ xar_bounds_note_in(Tvars, Bounds, Env, Stbl, Kw, Lang, nil))
            end,
            case (Lang =:= "py") of
                true -> Bodies = xar_render_impl_bodies(Renamed, Env, Stbl, Lang, nil),
                (Bodies ++ "# " ++ Note ++ Cnote ++ "\nclass " ++ Label ++ xar_py_tgen(Tvars, Bounds, Env, Stbl, Kw, nil) ++ ":\n" ++ case (Tbl =:= nil orelse Tbl =:= []) of
    true -> "    pass\n";
    false -> xar_impl_py_binds(Tbl, nil)
end ++ "\n" ++ Fwd);
                false -> case (Lang =:= "js") of
                    true -> Bodies_1 = xar_render_impl_bodies(Renamed, Env, Stbl, Lang, nil),
                    (Bodies_1 ++ "/** " ++ Note ++ xar_sanitize_comment(Cnote, true) ++ case (Tvars =:= nil orelse Tvars =:= []) of
    true -> "";
    false -> (" @template " ++ string_join(Tvars, ", "))
end ++ " @type {" ++ Tname ++ "<" ++ xar_sanitize_comment(Tystr, true) ++ ">} */\n" ++ "const " ++ Label ++ " = Object.freeze({" ++ case (Tbl =:= nil orelse Tbl =:= []) of
    true -> "";
    false -> (" " ++ xar_impl_obj_entries(Tbl, nil) ++ " ")
end ++ "});\n\n" ++ Fwd);
                    false -> case ((Lang =:= "ts") andalso (not (Tvars =:= nil orelse Tvars =:= []))) of
                        true -> Bodies_2 = xar_render_impl_bodies(Renamed, Env, Stbl, Lang, nil),
                        Ents = xar_ts_impl_entries(F, Ty, Tbl, xar_impl_tpset_of(Tvars, F), Env, Stbl, Kw),
                        (Bodies_2 ++ "/** " ++ Note ++ " */\n" ++ "const " ++ Label ++ " = " ++ xar_br_tgen(Tvars, Bounds, Env, Stbl, Kw, "ts", nil) ++ "()" ++ case al_truthy(HasTrait) of
    true -> (": " ++ Tname ++ "<" ++ Tystr ++ ">");
    false -> ""
end ++ " => ({" ++ case (al_len(Ents) =:= 0) of
    true -> "";
    false -> (" " ++ Ents ++ " ")
end ++ "});\n\n" ++ Fwd);
                        false -> case (Lang =:= "ts") of
                            true -> Bodies_3 = xar_render_impl_bodies(Renamed, Env, Stbl, Lang, nil),
                            Tann = case al_truthy(HasTrait) of
                                true -> (": " ++ Tname ++ "<" ++ Tystr ++ ">");
                                false -> ""
                            end,
                            Ents_1 = xar_ts_impl_entries(F, Ty, Tbl, #{}, Env, Stbl, Kw),
                            (Bodies_3 ++ "/** " ++ Note ++ " */\n" ++ "const " ++ Label ++ Tann ++ " = {" ++ case (al_len(Ents_1) =:= 0) of
    true -> "";
    false -> (" " ++ Ents_1 ++ " ")
end ++ "};\n\n" ++ Fwd);
                            false -> case al_truthy(HasTrait) of
                                true -> ("// " ++ Note ++ "\nimpl" ++ xar_br_tgen(Tvars, Bounds, Env, Stbl, Kw, "rust", nil) ++ " " ++ Tname ++ " for " ++ Tystr ++ " {\n" ++ xar_trim_trailing_blank(xar_render_impl_rust_items_of(F, Env, Stbl)) ++ "}\n\n" ++ Fwd);
                                false -> ("// " ++ Note ++ " (trait " ++ Tname ++ " not declared in this unit)\n" ++ xar_render_impl_bodies(Renamed, Env, Stbl, "rust", nil) ++ Fwd)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit `this.field = field;` constructor assignments for a frozen JS struct class.
xar_js_struct_assigns(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_js_struct_assigns(
                al_cdr(Fs),
                al_cons(("    this." ++ al_car(Fs) ++ " = " ++ al_car(Fs) ++ ";\n"), Acc)
            )
    end.

%% Render an `(export ...)` form as a sanitized target-language comment listing exported symbols.
xar_render_export(Args, Lang) ->
    Cmt = case (Lang =:= "py") of
        true -> "# export: ";
        false -> "// export: "
    end,
    Names = xar_export_names(Args, nil),
    (Cmt ++ xar_sanitize_comment(string_join(Names, ", "), nil) ++ "\n\n").

%% Stringify the symbol list of an `(export ...)` declaration for comment rendering, tolerating malformed dotted tails.
% -spec xar_export_names(any(), xar_strlist()) -> xar_strlist().
xar_export_names(Args, Acc) ->
    case (is_list(Args) andalso Args =/= []) of
        true -> A = al_car(Args),
        S = case is_atom(A) of
            true -> al_str(A);
            false -> format_sexp(A)
        end,
        xar_export_names(al_cdr(Args), al_cons(S, Acc));
        false -> case (Args =:= nil orelse Args =:= []) of
            true -> lists:reverse(Acc);
            false -> S_1 = case is_atom(Args) of
                true -> al_str(Args);
                false -> format_sexp(Args)
            end,
            lists:reverse(al_cons(S_1, Acc))
        end
    end.

%% Prepare ADT variant fields for target emission, wrapping self-referential Rust field types in
%% `Box<...>`.
xar_prep_data_fields_in(Fields, Env, Stbl, Lang, Kw, Tlow, AccN, AccT, AccRt) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> {values, lists:reverse(AccN), lists:reverse(AccT), lists:reverse(AccRt)};
        false ->
            {values, Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            Fnm = xar_sanitize_ident(al_str(Fsym), Lang, Kw),
            Fty = case al_truthy(HasTy) of
                true -> xar_render_type_in(Ty, Lang, Kw, Env, Stbl);
                false -> nil
            end,
            IsSelf = case al_truthy(HasTy) of
                true ->
                    ((is_atom(Ty) andalso (string:lowercase(al_str(Ty)) =:= Tlow)) orelse
                        ((is_list(Ty) andalso Ty =/= []) andalso
                            is_atom(al_car(Ty)) andalso
                            (string:lowercase(al_str(al_car(Ty))) =:= Tlow)));
                false -> nil
            end,
            BaseR = case (Fty =:= nil orelse Fty =:= []) of
                true -> "Val";
                false -> Fty
            end,
            Rty = case al_truthy(IsSelf) of
                true -> ("Box<" ++ BaseR ++ ">");
                false -> BaseR
            end,
            xar_prep_data_fields_in(
                al_cdr(Fields),
                Env,
                Stbl,
                Lang,
                Kw,
                Tlow,
                al_cons(Fnm, AccN),
                al_cons(Fty, AccT),
                al_cons(Rty, AccRt)
            )
    end.

%% Emit a JSDoc `/** ... */` signature comment for a JS ADT variant constructor function.
xar_js_data_jsdoc(Fs, Ts, RetTy, Tvars, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true ->
            Acc1 = case (Tvars =:= nil orelse Tvars =:= []) of
                true -> Acc;
                false -> al_cons(("@template " ++ string_join(Tvars, ", ")), Acc)
            end,
            Acc2 = al_cons(("@returns {" ++ RetTy ++ "}"), Acc1),
            ("/** " ++ xar_sanitize_comment(string_join(lists:reverse(Acc2), " "), true) ++ " */\n");
        false ->
            Ty = case al_null(al_car(Ts)) of
                true -> "*";
                false -> al_car(Ts)
            end,
            xar_js_data_jsdoc(
                al_cdr(Fs),
                al_cdr(Ts),
                RetTy,
                Tvars,
                al_cons(("@param {" ++ Ty ++ "} " ++ al_car(Fs)), Acc)
            )
    end.

%% Check whether any variant alias entry in a Python ADT shares the ADT's own class name `tname`.
xar_py_data_has_self_p(Nms, Tname, AliasGen) ->
    case (Nms =:= nil orelse Nms =:= []) of
        true -> nil;
        false -> case ((al_car(Nms) =:= Tname) orelse (al_car(Nms) =:= (Tname ++ AliasGen))) of
            true -> true;
            false -> xar_py_data_has_self_p(al_cdr(Nms), Tname, AliasGen)
        end
    end.

%% Render an ADT as frozen Python dataclasses for each variant followed by a union type alias,
%% avoiding runtime clobbering of `class T` whenever any variant shares the ADT's exact class name.
xar_render_data_py_in(Variants, Env, Tname, Tlow, Tvars, Stbl, Kw, AccCls, AccNm) ->
    ClsGen = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("(Generic[" ++ string_join(Tvars, ", ") ++ "])")
    end,
    AliasGen = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("[" ++ string_join(Tvars, ", ") ++ "]")
    end,
    case (Variants =:= nil orelse Variants =:= []) of
        true ->
            HasSelf = xar_py_data_has_self_p(AccNm, Tname, AliasGen),
            Alias = case (AccNm =:= nil orelse AccNm =:= []) of
                true -> (Tname ++ " = object\n\n");
                false -> case (al_null(al_cdr(AccNm)) andalso al_truthy(HasSelf)) of
                    true -> "";
                    false -> case al_truthy(HasSelf) of
                        true -> ("# union " ++ Tname ++ " = " ++ string_join(lists:reverse(AccNm), " | ") ++ "\n\n");
                        false -> (Tname ++ " = " ++ string_join(lists:reverse(AccNm), " | ") ++ "\n\n")
                    end
                end
            end,
            (bytes_concat(lists:reverse(AccCls)) ++ Alias);
        false ->
            V = al_car(Variants),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Cname = xar_lookup_pascal_in(Vraw, Env, Stbl, Kw, "py"),
            Fields = case (is_list(V) andalso V =/= []) of
                true -> al_cdr(V);
                false -> nil
            end,
            {values, Fnames, Ftypes, _Rtypes} = xar_prep_data_fields_in(Fields, Env, Stbl, "py", Kw, Tlow, nil, nil, nil),
            Flines = case (Fnames =:= nil orelse Fnames =:= []) of
                true -> "    pass\n";
                false -> xar_pjtr_m_fmt_fields(Fnames, Ftypes, "object", "    ", "\n", "", nil)
            end,
            Cls = ("@dataclass(frozen=True)\nclass " ++ Cname ++ ClsGen ++ ":\n" ++ Flines ++ "\n"),
            xar_render_data_py_in(
                al_cdr(Variants),
                Env,
                Tname,
                Tlow,
                Tvars,
                Stbl,
                Kw,
                al_cons(Cls, AccCls),
                al_cons((Cname ++ AliasGen), AccNm)
            )
    end.

%% Render an ADT as a `#[derive(Debug, Clone, PartialEq)] pub enum` with `Box<T>` on recursive fields.
xar_render_data_rust_in(Variants, Env, Tname, Tlow, Tvars, Stbl, Kw, Acc) ->
    Tgen = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    case (Variants =:= nil orelse Variants =:= []) of
        true -> ("#[derive(Debug, Clone, PartialEq)]\npub enum " ++ Tname ++ Tgen ++ " {\n" ++ bytes_concat(lists:reverse(Acc)) ++ "}\n\n");
        false ->
            V = al_car(Variants),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Cname = xar_lookup_pascal_in(Vraw, Env, Stbl, Kw, "rust"),
            Fields = case (is_list(V) andalso V =/= []) of
                true -> al_cdr(V);
                false -> nil
            end,
            {values, _Fn, _Ft, Rtypes} = xar_prep_data_fields_in(Fields, Env, Stbl, "rust", Kw, Tlow, nil, nil, nil),
            Line = case (Rtypes =:= nil orelse Rtypes =:= []) of
                true -> ("    " ++ Cname ++ ",\n");
                false -> ("    " ++ Cname ++ "(" ++ string_join(Rtypes, ", ") ++ "),\n")
            end,
            xar_render_data_rust_in(al_cdr(Variants), Env, Tname, Tlow, Tvars, Stbl, Kw, al_cons(Line, Acc))
    end.

%% Render an ADT as a discriminated TypeScript union type plus exported constructor functions using
%% the collision-free tag.
xar_render_data_ts_in(Variants, Env, Tname, Tlow, Tvars, Stbl, Kw, Dtag, AccTy, AccFn) ->
    Tgen = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    case (Variants =:= nil orelse Variants =:= []) of
        true ->
            Tline = ("export type " ++ Tname ++ Tgen ++ " = " ++ case (AccTy =:= nil orelse AccTy =:= []) of
    true -> "never";
    false -> string_join(lists:reverse(AccTy), " | ")
end ++ ";\n"),
            (Tline ++ bytes_concat(lists:reverse(AccFn)) ++ "\n");
        false ->
            V = al_car(Variants),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Cname = xar_lookup_pascal_in(Vraw, Env, Stbl, Kw, "ts"),
            Fields = case (is_list(V) andalso V =/= []) of
                true -> al_cdr(V);
                false -> nil
            end,
            {values, Fnames, Ftypes, _Rt} = xar_prep_data_fields_in(Fields, Env, Stbl, "ts", Kw, Tlow, nil, nil, nil),
            Vty = case (Fnames =:= nil orelse Fnames =:= []) of
                true -> ("{ " ++ Dtag ++ ": \"" ++ Cname ++ "\" }");
                false -> ("{ " ++ Dtag ++ ": \"" ++ Cname ++ "\"; " ++ xar_pjtr_m_fmt_fields(Fnames, Ftypes, "unknown", "", "", "; ", nil) ++ " }")
            end,
            Fparams = xar_fmt_ts_params(Fnames, Ftypes, nil),
            RetObj = case (Fnames =:= nil orelse Fnames =:= []) of
                true -> ("{ " ++ Dtag ++ ": \"" ++ Cname ++ "\" }");
                false -> ("{ " ++ Dtag ++ ": \"" ++ Cname ++ "\", " ++ string_join(Fnames, ", ") ++ " }")
            end,
            Fn = ("export function " ++ Cname ++ Tgen ++ "(" ++ Fparams ++ "): " ++ Tname ++ Tgen ++ " { return " ++ RetObj ++ "; }\n"),
            xar_render_data_ts_in(
                al_cdr(Variants),
                Env,
                Tname,
                Tlow,
                Tvars,
                Stbl,
                Kw,
                Dtag,
                al_cons(Vty, AccTy),
                al_cons(Fn, AccFn)
            )
    end.

%% Render an ADT as a JSDoc `@typedef` tagged union plus constructor functions using the
%% collision-free discriminant tag.
xar_render_data_js_in(Variants, Env, Tname, Tlow, Tvars, Stbl, Kw, Dtag, AccTy, AccFn) ->
    Tmpl = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("@template " ++ string_join(Tvars, ", ") ++ " ")
    end,
    RetT = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> Tname;
        false -> (Tname ++ "<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    case (Variants =:= nil orelse Variants =:= []) of
        true ->
            Tdef = ("/** " ++ Tmpl ++ "@typedef {" ++ xar_sanitize_comment(
    case (AccTy =:= nil orelse AccTy =:= []) of
        true -> "Object";
        false -> string_join(lists:reverse(AccTy), " | ")
    end,
    true
) ++ "} " ++ xar_sanitize_comment(Tname, true) ++ " */\n"),
            (Tdef ++ bytes_concat(lists:reverse(AccFn)) ++ "\n");
        false ->
            V = al_car(Variants),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Cname = xar_lookup_pascal_in(Vraw, Env, Stbl, Kw, "js"),
            Fields = case (is_list(V) andalso V =/= []) of
                true -> al_cdr(V);
                false -> nil
            end,
            {values, Fnames, Ftypes, _Rt} = xar_prep_data_fields_in(Fields, Env, Stbl, "js", Kw, Tlow, nil, nil, nil),
            Vty = case (Fnames =:= nil orelse Fnames =:= []) of
                true -> ("{ " ++ Dtag ++ ": \"" ++ Cname ++ "\" }");
                false -> ("{ " ++ Dtag ++ ": \"" ++ Cname ++ "\", " ++ xar_pjtr_m_fmt_fields(Fnames, Ftypes, "*", "", "", ", ", nil) ++ " }")
            end,
            Jsdoc = xar_js_data_jsdoc(Fnames, Ftypes, RetT, Tvars, nil),
            Fparams = string_join(Fnames, ", "),
            RetObj = case (Fnames =:= nil orelse Fnames =:= []) of
                true -> ("{ " ++ Dtag ++ ": \"" ++ Cname ++ "\" }");
                false -> ("{ " ++ Dtag ++ ": \"" ++ Cname ++ "\", " ++ string_join(Fnames, ", ") ++ " }")
            end,
            Fn = (Jsdoc ++ "function " ++ Cname ++ "(" ++ Fparams ++ ") { return " ++ RetObj ++ "; }\n"),
            xar_render_data_js_in(
                al_cdr(Variants),
                Env,
                Tname,
                Tlow,
                Tvars,
                Stbl,
                Kw,
                Dtag,
                al_cons(Vty, AccTy),
                al_cons(Fn, AccFn)
            )
    end.

%% Dispatch a `(data ...)` ADT declaration to Python, JS, TS, or Rust using its precomputed
%% discriminant tag and type params.
xar_render_data_env(Form, Env, Stbl, Lang) ->
    {values, _Tsym, TnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Tlow = string:lowercase(TnameRaw),
    Kw = xar_env_kw(Env),
    Tname = xar_lookup_pascal_in(TnameRaw, Env, Stbl, Kw, Lang),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, nil),
    StblTp = xar_stbl_rust_dyn(xar_stbl_with_hdr_params(Stbl, Tpset, Tparams), Lang),
    Variants = al_cdr(al_cdr(Form)),
    Cm = xar_env_curmod(Env),
    Dkey = case (Cm =:= nil orelse Cm =:= []) of
        true -> Tlow;
        false -> (Cm ++ "/" ++ Tlow)
    end,
    Dt = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get(("__adt_dtag_" ++ Dkey), Stbl, nil)
    end,
    Dtag = case (Dt =:= nil orelse Dt =:= []) of
        true -> "tag";
        false -> Dt
    end,
    case (Lang =:= "py") of
        true -> xar_render_data_py_in(Variants, Env, Tname, Tlow, Tvars, StblTp, Kw, nil, nil);
        false -> case (Lang =:= "js") of
            true -> xar_render_data_js_in(Variants, Env, Tname, Tlow, Tvars, StblTp, Kw, Dtag, nil, nil);
            false -> case (Lang =:= "ts") of
                true -> xar_render_data_ts_in(Variants, Env, Tname, Tlow, Tvars, StblTp, Kw, Dtag, nil, nil);
                false -> xar_render_data_rust_in(Variants, Env, Tname, Tlow, Tvars, StblTp, Kw, nil)
            end
        end
    end.

%% Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` alias declaration across
%% Python (PEP 695), JS (JSDoc `@typedef`), TypeScript (`export type`), and Rust (`pub type`).
xar_render_type_alias_env(Form, Env, Stbl, Lang) ->
    {values, _Tsym, TnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    TargetTy = al_car(al_cdr(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Cname = xar_lookup_pascal_in(TnameRaw, Env, Stbl, Kw, Lang),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, nil),
    StblTp = xar_stbl_rust_dyn(xar_stbl_with_hdr_params(Stbl, Tpset, Tparams), Lang),
    Rhs = xar_render_type_in(TargetTy, Lang, Kw, Env, StblTp),
    case (Lang =:= "py") of
        true -> Tgen = case (Tvars =:= nil orelse Tvars =:= []) of
            true -> "";
            false -> ("[" ++ string_join(Tvars, ", ") ++ "]")
        end,
        ("type " ++ Cname ++ Tgen ++ " = " ++ Rhs ++ "\n\n");
        false -> case (Lang =:= "js") of
            true -> Tmpl = case (Tvars =:= nil orelse Tvars =:= []) of
                true -> "";
                false -> ("@template " ++ string_join(Tvars, ", ") ++ " ")
            end,
            ("/** " ++ Tmpl ++ "@typedef {" ++ xar_sanitize_comment(Rhs, true) ++ "} " ++ xar_sanitize_comment(Cname, true) ++ " */\n\n");
            false -> case (Lang =:= "ts") of
                true -> Tgen_1 = case (Tvars =:= nil orelse Tvars =:= []) of
                    true -> "";
                    false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
                end,
                ("export type " ++ Cname ++ Tgen_1 ++ " = " ++ Rhs ++ ";\n\n");
                false -> Tgen_2 = case (Tvars =:= nil orelse Tvars =:= []) of
                    true -> "";
                    false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
                end,
                ("pub type " ++ Cname ++ Tgen_2 ++ " = " ++ Rhs ++ ";\n\n")
            end
        end
    end.

%% Tail-recursively prepend an indentation prefix to every non-empty line in a rendered multi-line
%% block.
xar_indent_lines_loop(S, I, N, Pad, Start, Acc) ->
    case (I >= N) of
        true -> case (Start < N) of
            true -> bytes_concat(lists:reverse([al_sub(S, Start, N) | al_cons(Pad, Acc)]));
            false -> bytes_concat(lists:reverse(Acc))
        end;
        false -> case (al_at(S, I) =:= 10) of
            true -> Line = al_sub(S, Start, al_wrap((I + 1))),
            case (I =:= Start) of
                true -> xar_indent_lines_loop(S, al_wrap((I + 1)), N, Pad, al_wrap((I + 1)), al_cons("\n", Acc));
                false -> xar_indent_lines_loop(S, al_wrap((I + 1)), N, Pad, al_wrap((I + 1)), [Line | al_cons(Pad, Acc)])
            end;
            false -> xar_indent_lines_loop(S, al_wrap((I + 1)), N, Pad, Start, Acc)
        end
    end.

%% Indent every non-blank line of a rendered code block (used when nesting TS namespaces and Rust `pub
%% mod` blocks).
xar_indent_block(S, Pad) ->
    xar_indent_lines_loop(S, 0, al_len(S), Pad, 0, nil).

%% Parse optional `:as <alias>` and `:only (<syms>)` modifiers from an `(import ...)` form.
xar_parse_import_opts(Opts, HasAl, Alias, HasOn, Onlys) ->
    case (not (is_list(Opts) andalso Opts =/= [])) of
        true -> {values, HasAl, Alias, HasOn, Onlys};
        false ->
            Kw = al_car(Opts),
            case (is_atom(Kw) andalso al_pairp(al_cdr(Opts))) of
                true ->
                    Ks = string:lowercase(al_str(Kw)),
                    case (Ks =:= ":as") of
                        true -> xar_parse_import_opts(al_cdr(al_cdr(Opts)), true, al_car(al_cdr(Opts)), HasOn, Onlys);
                        false -> case (Ks =:= ":only") of
                            true -> xar_parse_import_opts(al_cdr(al_cdr(Opts)), HasAl, Alias, true, al_car(al_cdr(Opts)));
                            false -> {values, HasAl, Alias, HasOn, Onlys}
                        end
                    end;
                false -> {values, HasAl, Alias, HasOn, Onlys}
            end
    end.

%% Sanitize a list of imported symbol names into target-language identifiers.
xar_san_sym_list(Xs, Lang, Kw, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_san_sym_list(
                al_cdr(Xs),
                Lang,
                Kw,
                al_cons(xar_sanitize_ident(al_str(al_car(Xs)), Lang, Kw), Acc)
            );
            false -> lists:reverse(Acc)
        end
    end.

%% Format TypeScript `:only` ES import specifiers while filtering out `(module, chosen-id)` pairs
%% already emitted in `seen`, adding `as <alias>` when prescan disambiguated a colliding name.
xar_ts_fmt_only_specs_seen(OnlyL, Mlow, Stbl, Seen, Acc) ->
    case (OnlyL =:= nil orelse OnlyL =:= []) of
        true -> {values, lists:reverse(Acc), Seen};
        false ->
            SymId = al_car(OnlyL),
            Chosen = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> SymId;
                false -> al_map_get_or(Stbl, ("__ts_ext_only_" ++ Mlow ++ ":" ++ SymId), SymId)
            end,
            Skey = ("only:" ++ Mlow ++ ":" ++ Chosen),
            case maps:is_key(Skey, Seen) of
                true -> xar_ts_fmt_only_specs_seen(al_cdr(OnlyL), Mlow, Stbl, Seen, Acc);
                false ->
                    Spec = case (Chosen =:= SymId) of
                        true -> SymId;
                        false -> (SymId ++ " as " ++ Chosen)
                    end,
                    xar_ts_fmt_only_specs_seen(al_cdr(OnlyL), Mlow, Stbl, al_put(Seen, Skey, true), al_cons(Spec, Acc))
            end
    end.

%% Format TypeScript `:only` ES import specifiers without prior-emission filtering.
xar_ts_fmt_only_specs(OnlyL, Mlow, Stbl, Acc) ->
    {values, Specs, _Seen} = xar_ts_fmt_only_specs_seen(OnlyL, Mlow, Stbl, #{}, Acc),
    string_join(Specs, ", ").

%% Render an external TypeScript ES `import` while deduplicating individual `:only` bindings and
%% namespace aliases against `seen` so overlapping hoisted/top-level imports never redeclare bindings.
xar_ts_render_ext_import_seen(Args, Stbl, Seen) ->
    case ((Args =:= nil orelse Args =:= []) orelse (not is_atom(al_car(Args)))) of
        true -> {values, "", Seen};
        false ->
            Mraw = al_str(al_car(Args)),
            Mlow = string:lowercase(Mraw),
            Kw = xar_stbl_kw(Stbl, "ts"),
            Mpath = ("./" ++ string_join(xar_split_dot_loop(Mraw, 0, al_len(Mraw), 0, nil), "/")),
            Msan = xar_sanitize_ident(Mraw, "ts", Kw),
            {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(Args), nil, nil, nil, nil),
            OnlyL = case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                true -> xar_san_sym_list(Onlys, "ts", Kw, nil);
                false -> nil
            end,
            case (not (OnlyL =:= nil orelse OnlyL =:= [])) of
                true ->
                    {values, Specs, Seen2} = xar_ts_fmt_only_specs_seen(OnlyL, Mlow, Stbl, Seen, nil),
                    case (Specs =:= nil orelse Specs =:= []) of
                        true -> {values, "", Seen2};
                        false ->
                            Acmt = case al_truthy(HasAl) of
                                true -> (" // as " ++ xar_sanitize_comment(al_str(Alias), nil));
                                false -> ""
                            end,
                            {values, ("import { " ++ string_join(Specs, ", ") ++ " } from " ++ xar_escape_str(Mpath) ++ ";" ++ Acmt ++ "\n\n"), Seen2}
                    end;
                false ->
                    WantId = case al_truthy(HasAl) of
                        true -> xar_sanitize_ident(al_str(Alias), "ts", Kw);
                        false -> Msan
                    end,
                    Chosen = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> WantId;
                        false -> al_map_get_or(Stbl, ("__ts_ext_id_" ++ Mlow ++ ":" ++ WantId), WantId)
                    end,
                    Skey = ("mod:" ++ Mlow ++ ":" ++ Chosen),
                    case maps:is_key(Skey, Seen) of
                        true -> {values, "", Seen};
                        false -> {values, ("import * as " ++ Chosen ++ " from " ++ xar_escape_str(Mpath) ++ ";\n\n"), al_put(Seen, Skey, true)}
                    end
            end
    end.

%% Format `:only` import symbols for Rust, preserving PascalCase for traits declared in inline module `mlow`.
% -spec xar_rust_only_syms(any(), string(), any(), any(), any()) -> any().
xar_rust_only_syms(Xs, Mlow, Stbl, Kw, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Raw = al_str(al_car(Xs)),
            Low = string:lowercase(Raw),
            Tkey = (Mlow ++ "/" ++ Low),
            Nm = case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso maps:is_key(("__trait_" ++ Tkey), Stbl)) of
                true ->
                    Hit = maps:get(("__trait_pascal_" ++ Tkey), Stbl, nil),
                    xar_fix_ident_head(
                        case (Hit =:= nil orelse Hit =:= []) of
                            true -> xar_pascal_loop(Raw, 0, al_len(Raw), true, nil);
                            false -> Hit
                        end,
                        Kw
                    );
                false -> xar_sanitize_ident(Raw, "rust", Kw)
            end,
            xar_rust_only_syms(al_cdr(Xs), Mlow, Stbl, Kw, al_cons(Nm, Acc))
    end.

%% Render an `(import ...)` form per target (eliding flattened inline-module imports in Py/JS,
%% emitting `use crate::...` in Rust, and honoring disambiguated TS external import aliases).
xar_render_import_in(Args, Lang, Stbl) ->
    case ((Args =:= nil orelse Args =:= []) orelse (not is_atom(al_car(Args)))) of
        true -> "";
        false ->
            Mraw = al_str(al_car(Args)),
            Mlow = string:lowercase(Mraw),
            case (al_truthy(xar_str_eq2(Lang, "py", "js")) andalso al_truthy(xar_inline_mod_p(Mlow, Stbl))) of
                true -> "";
                false ->
                    Kw = xar_stbl_kw(Stbl, Lang),
                    {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(Args), nil, nil, nil, nil),
                    OnlyL = case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                        true -> xar_san_sym_list(Onlys, Lang, Kw, nil);
                        false -> nil
                    end,
                    case (Lang =:= "py") of
                        true -> Mp = xar_fmt_mod_path(Mraw, "py", Kw),
                        case (not (OnlyL =:= nil orelse OnlyL =:= [])) of
                            true -> Acmt = case al_truthy(HasAl) of
                                true -> ("  # as " ++ xar_sanitize_comment(al_str(Alias), nil));
                                false -> ""
                            end,
                            ("from " ++ Mp ++ " import " ++ string_join(OnlyL, ", ") ++ Acmt ++ "\n\n");
                            false -> case al_truthy(HasAl) of
                                true -> ("import " ++ Mp ++ " as " ++ xar_sanitize_ident(al_str(Alias), "py", Kw) ++ "\n\n");
                                false -> ("import " ++ Mp ++ "\n\n")
                            end
                        end;
                        false -> case (Lang =:= "js") of
                            true -> Ap = case al_truthy(HasAl) of
                                true -> (" as " ++ al_str(Alias));
                                false -> ""
                            end,
                            Op = case (not (OnlyL =:= nil orelse OnlyL =:= [])) of
                                true -> (" (" ++ string_join(OnlyL, ", ") ++ ")");
                                false -> ""
                            end,
                            ("// import " ++ xar_sanitize_comment((Mraw ++ Ap ++ Op), nil) ++ "\n\n");
                            false -> case (Lang =:= "ts") of
                                true -> case al_truthy(xar_inline_mod_p(Mlow, Stbl)) of
                                    true ->
                                        Mp_1 = xar_fmt_mod_path(Mraw, "ts", Kw),
                                        case (not (OnlyL =:= nil orelse OnlyL =:= [])) of
                                            true -> Acmt_1 = case al_truthy(HasAl) of
                                                true -> (" // as " ++ xar_sanitize_comment(al_str(Alias), nil));
                                                false -> ""
                                            end,
                                            ("const { " ++ string_join(OnlyL, ", ") ++ " } = " ++ Mp_1 ++ ";" ++ Acmt_1 ++ "\n\n");
                                            false -> case al_truthy(HasAl) of
                                                true -> AlLow = string:lowercase(al_str(Alias)),
                                                AlId = xar_sanitize_ident(al_str(Alias), "ts", Kw),
                                                case al_truthy(xar_inline_mod_root_p(AlLow, Stbl)) of
                                                    true -> ("// local namespace alias " ++ xar_sanitize_comment(al_str(Alias), nil) ++ " -> " ++ Mp_1 ++ "\n\n");
                                                    false -> ("import " ++ AlId ++ " = " ++ Mp_1 ++ ";\n\n")
                                                end;
                                                false -> ("// local namespace " ++ Mp_1 ++ "\n\n")
                                            end
                                        end;
                                    false ->
                                        Mpath = ("./" ++ string_join(xar_split_dot_loop(Mraw, 0, al_len(Mraw), 0, nil), "/")),
                                        Msan = xar_sanitize_ident(Mraw, "ts", Kw),
                                        case (not (OnlyL =:= nil orelse OnlyL =:= [])) of
                                            true -> Acmt_2 = case al_truthy(HasAl) of
                                                true -> (" // as " ++ xar_sanitize_comment(al_str(Alias), nil));
                                                false -> ""
                                            end,
                                            ("import { " ++ xar_ts_fmt_only_specs(OnlyL, Mlow, Stbl, nil) ++ " } from " ++ xar_escape_str(Mpath) ++ ";" ++ Acmt_2 ++ "\n\n");
                                            false -> case al_truthy(HasAl) of
                                                true -> WantId = xar_sanitize_ident(al_str(Alias), "ts", Kw),
                                                Chosen = case (Stbl =:= nil orelse Stbl =:= []) of
                                                    true -> WantId;
                                                    false -> al_map_get_or(Stbl, ("__ts_ext_id_" ++ Mlow ++ ":" ++ WantId), WantId)
                                                end,
                                                ("import * as " ++ Chosen ++ " from " ++ xar_escape_str(Mpath) ++ ";\n\n");
                                                false -> Chosen_1 = case (Stbl =:= nil orelse Stbl =:= []) of
                                                    true -> Msan;
                                                    false -> al_map_get_or(Stbl, ("__ts_ext_id_" ++ Mlow ++ ":" ++ Msan), Msan)
                                                end,
                                                ("import * as " ++ Chosen_1 ++ " from " ++ xar_escape_str(Mpath) ++ ";\n\n")
                                            end
                                        end
                                end;
                                false -> Mp0 = xar_fmt_mod_path(Mraw, "rust", Kw),
                                Mp_2 = case al_truthy(xar_inline_mod_p(Mlow, Stbl)) of
                                    true -> ("crate::" ++ Mp0);
                                    false -> Mp0
                                end,
                                case (not (OnlyL =:= nil orelse OnlyL =:= [])) of
                                    true -> Acmt_3 = case al_truthy(HasAl) of
                                        true -> (" // as " ++ xar_sanitize_comment(al_str(Alias), nil));
                                        false -> ""
                                    end,
                                    RsOnly = case (al_truthy(xar_inline_mod_p(Mlow, Stbl)) andalso
                                        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                                        maps:is_key("__has_traits", Stbl)) of
                                        true -> xar_rust_only_syms(Onlys, Mlow, Stbl, Kw, nil);
                                        false -> OnlyL
                                    end,
                                    ("use " ++ Mp_2 ++ "::{" ++ string_join(RsOnly, ", ") ++ "};" ++ Acmt_3 ++ "\n\n");
                                    false -> case al_truthy(HasAl) of
                                        true -> ("use " ++ Mp_2 ++ " as " ++ xar_sanitize_ident(al_str(Alias), "rust", Kw) ++ ";\n\n");
                                        false -> ("use " ++ Mp_2 ++ "::*;\n\n")
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Wrap a rendered module body in nested `pub mod seg { ... }` blocks for dotted module paths in Rust.
xar_wrap_rust_mods(Segs, Body, Kw) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> Body;
        false ->
            Inner = xar_wrap_rust_mods(al_cdr(Segs), Body, Kw),
            Nm = xar_sanitize_ident(al_car(Segs), "rust", Kw),
            ("pub mod " ++ Nm ++ " {\n" ++ xar_indent_block(Inner, "    ") ++ "}\n")
    end.

%% Pre-register flattened `mod__fn` names of an inline module's definitions in the `used` set for
%% Py/JS.
xar_collect_mod_flat_defs(Forms, Lang, Kw, Mlow, Used) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Used;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (xar_proper_list_len(F) >= 3) andalso
                ((((al_str(al_car(F)) =:= "defun") orelse
                            (al_str(al_car(F)) =:= "defun-local") orelse
                            (al_str(al_car(F)) =:= "def") orelse
                            (al_str(al_car(F)) =:= "def-")) andalso
                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) orelse
                    ((al_str(al_car(F)) =:= "defmacro") andalso is_atom(al_car(al_cdr(F)))))) of
                true ->
                    {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                    BaseFn = xar_sanitize_ident(Fraw, Lang, Kw),
                    FlatFn = xar_fix_ident_head((xar_mod_flat_pfx(Mlow, Lang, Kw) ++ "__" ++ BaseFn), Kw),
                    xar_collect_mod_flat_defs(Rem, Lang, Kw, Mlow, al_put(Used, FlatFn, true));
                false -> xar_collect_mod_flat_defs(Rem, Lang, Kw, Mlow, Used)
            end
    end.

%% Seed the `used` set with all top-level and flattened inline-module function names to prevent local
%% binder shadowing.
xar_collect_top_defs_loop(Forms, Lang, Kw, Curmod, Used) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Used;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_collect_top_defs_loop(Rem, Lang, Kw, Curmod, Used);
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    case ((Flen >= 3) andalso
                        ((((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) andalso
                                al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) orelse
                            ((Hn =:= "defmacro") andalso is_atom(al_car(al_cdr(F)))))) of
                        true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                        BaseFn = xar_sanitize_ident(Fraw, Lang, Kw),
                        U1 = al_put(Used, BaseFn, true),
                        U2 = case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso al_truthy(xar_str_eq2(Lang, "py", "js"))) of
                            true -> al_put(U1, xar_fix_ident_head((xar_mod_flat_pfx(Curmod, Lang, Kw) ++ "__" ++ BaseFn), Kw), true);
                            false -> U1
                        end,
                        xar_collect_top_defs_loop(Rem, Lang, Kw, Curmod, U2);
                        false -> case ((Hn =:= "module") andalso
                            (Flen >= 2) andalso
                            is_atom(al_car(al_cdr(F))) andalso
                            al_truthy(xar_str_eq2(Lang, "py", "js"))) of
                            true -> Mlow = string:lowercase(al_str(al_car(al_cdr(F)))),
                            U1_1 = xar_collect_mod_flat_defs(al_cdr(al_cdr(F)), Lang, Kw, Mlow, Used),
                            xar_collect_top_defs_loop(Rem, Lang, Kw, Curmod, U1_1);
                            false -> xar_collect_top_defs_loop(Rem, Lang, Kw, Curmod, Used)
                        end
                    end
            end
    end.

%% Top-level (and module-level) defs shadow same-named builtins, as in the compiler: record every def's raw name in the
%% environment's rename map so heads/values with that name render as ordinary user calls, never as builtin helpers.
xar_seed_def_names_loop(Forms, Rmap, Lang, Kw, Curmod) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Rmap;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (xar_proper_list_len(F) >= 3) andalso
                ((((al_car(F) =:= def) orelse
                            (al_car(F) =:= defun) orelse
                            (al_car(F) =:= 'def-') orelse
                            (al_car(F) =:= 'defun-local')) andalso
                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) orelse
                    ((al_car(F) =:= defmacro) andalso is_atom(al_car(al_cdr(F)))))) of
                true ->
                    {values, _Fsym, Raw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                    Base = xar_sanitize_ident(Raw, Lang, Kw),
                    Nm = case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso ((Lang =:= "py") orelse (Lang =:= "js"))) of
                        true -> xar_fix_ident_head((xar_mod_flat_pfx(Curmod, Lang, Kw) ++ "__" ++ Base), Kw);
                        false -> Base
                    end,
                    xar_seed_def_names_loop(al_cdr(Forms), al_put(Rmap, Raw, Nm), Lang, Kw, Curmod);
                false -> xar_seed_def_names_loop(al_cdr(Forms), Rmap, Lang, Kw, Curmod)
            end
    end.

%% Populate a scope environment's `used` set and builtin-shadowing `rmap` from all definitions in a
%% form list, using canonical module-aware impl member names when `stbl` is supplied.
xar_env_seed_top_defs_in(Forms0, Env, Stbl, Lang) ->
    Forms = xar_expand_impl_forms_in(Forms0, Env, Stbl, nil),
    Kw = xar_env_kw(Env),
    U1 = xar_collect_top_defs_loop(Forms, Lang, Kw, xar_env_curmod(Env), xar_env_used(Env)),
    Rm = xar_seed_def_names_loop(Forms, xar_env_rmap(Env), Lang, Kw, xar_env_curmod(Env)),
    al_vec([Rm, U1, Kw, xar_env_curmod(Env), xar_env_aliases(Env), xar_env_unqual(Env)]).

%% Populate a scope environment's `used` set and builtin-shadowing `rmap` without a symbol table.
xar_env_seed_top_defs(Forms0, Env, Lang) ->
    xar_env_seed_top_defs_in(Forms0, Env, nil, Lang).

%% Decide whether a parsed declaration form accepts an attached docblock (`def*`, `struct`, `defstruct`, `data`, `type`, `module`, `defmacro`).
xar_docblock_form_p(F) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
        true ->
            Hn = al_str(al_car(F)),
            ((Hn =:= "def") orelse
                (Hn =:= "def-") orelse
                (Hn =:= "defun") orelse
                (Hn =:= "defun-local") orelse
                (Hn =:= "struct") orelse
                (Hn =:= "defstruct") orelse
                (Hn =:= "data") orelse
                (Hn =:= "type") orelse
                (Hn =:= "module") orelse
                (Hn =:= "defmacro") orelse
                (Hn =:= "extern-c") orelse
                (Hn =:= "export-c") orelse
                (Hn =:= "trait") orelse
                (Hn =:= "impl"));
        false -> nil
    end.

%% Format sanitized docblock lines with a line-comment prefix (`# ` or `/// `), emitting bare prefixes on blank interior lines.
xar_render_doc_prefix_loop(Lines, Pfx, EmptyLine, Acc) ->
    case (Lines =:= nil orelse Lines =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Clean = xar_sanitize_comment(al_car(Lines), nil),
            Ln = case al_truthy(xar_doc_blank_line_p(Clean)) of
                true -> EmptyLine;
                false -> (Pfx ++ Clean ++ "\n")
            end,
            xar_render_doc_prefix_loop(al_cdr(Lines), Pfx, EmptyLine, al_cons(Ln, Acc))
    end.

%% Format interior lines of a multi-line JSDoc comment with ` * ` prefixes while escaping embedded `*/` sequences.
xar_render_doc_jsdoc_body(Lines, Acc) ->
    case (Lines =:= nil orelse Lines =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Clean = xar_sanitize_comment(al_car(Lines), true),
            Ln = case al_truthy(xar_doc_blank_line_p(Clean)) of
                true -> " *\n";
                false -> (" * " ++ Clean ++ "\n")
            end,
            xar_render_doc_jsdoc_body(al_cdr(Lines), al_cons(Ln, Acc))
    end.

%% Render extracted docblock lines into native comment syntax for Python (`#`), JS/TS (`/** ... */`), Rust/C++20 (`///`), Go (`//`), or Erlang (`%%`).
xar_render_docblock_lines(Lines, Lang) ->
    case (Lines =:= nil orelse Lines =:= []) of
        true -> "";
        false -> case (Lang =:= "py") of
            true -> xar_render_doc_prefix_loop(Lines, "# ", "#\n", nil);
            false -> case ((Lang =:= "js") orelse (Lang =:= "ts")) of
                true -> case al_null(al_cdr(Lines)) of
                    true -> ("/** " ++ xar_sanitize_comment(al_car(Lines), true) ++ " */\n");
                    false -> ("/**\n" ++ xar_render_doc_jsdoc_body(Lines, nil) ++ " */\n")
                end;
                false -> case ((Lang =:= "rust") orelse (Lang =:= "cpp") orelse (Lang =:= "swift")) of
                    true -> xar_render_doc_prefix_loop(Lines, "/// ", "///\n", nil);
                    false -> case al_truthy(xar_str_eq2(Lang, "go", "kotlin")) of
                        true -> xar_render_doc_prefix_loop(Lines, "// ", "//\n", nil);
                        false -> case (Lang =:= "erl") of
                            true -> xar_render_doc_prefix_loop(Lines, "%% ", "%%\n", nil);
                            false -> ""
                        end
                    end
                end
            end
        end
    end.

%% Look up and render the scanned docblock for an indexed top-level or module-level declaration when present.
xar_render_docblock_for(F, Docmap, DocPfx, Idx, Lang) ->
    case ((Docmap =:= nil orelse Docmap =:= []) orelse
        (al_len(DocPfx) =:= 0) orelse
        (not al_truthy(xar_docblock_form_p(F)))) of
        true -> "";
        false ->
            Lines = maps:get((DocPfx ++ al_str(Idx)), Docmap, nil),
            case (Lines =:= nil orelse Lines =:= []) of
                true -> "";
                false -> xar_render_docblock_lines(Lines, Lang)
            end
    end.

%% Return true when a form is an external TypeScript `(import ...)` targeting a module not defined
%% inline in the current file (and therefore emitted as a top-level ES `import ... from "..."`).
xar_ts_ext_import_p(F, Stbl) ->
    ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (al_str(al_car(F)) =:= "import") andalso
        al_pairp(al_cdr(F)) andalso
        is_atom(al_car(al_cdr(F))) andalso
        (not al_truthy(xar_inline_mod_p(string:lowercase(al_str(al_car(al_cdr(F)))), Stbl)))).

%% Recursively hoist external ES `import` declarations out of a TypeScript `(module ...)` (including
%% nested modules), deduplicating individual `:only` bindings and aliases against `seen`.
xar_ts_hoist_mod_imports(Forms, Stbl, Annotate, Seen, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, bytes_concat(lists:reverse(Acc)), Seen};
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case al_truthy(xar_ts_ext_import_p(F, Stbl)) of
                true -> {values, Code, Seen2} = xar_ts_render_ext_import_seen(al_cdr(F), Stbl, Seen),
                case (al_len(Code) =:= 0) of
                    true -> xar_ts_hoist_mod_imports(Rem, Stbl, Annotate, Seen2, Acc);
                    false ->
                        Ann = case al_truthy(Annotate) of
                            true -> xar_annotate_line(F, "ts");
                            false -> ""
                        end,
                        xar_ts_hoist_mod_imports(Rem, Stbl, Annotate, Seen2, [Code | al_cons(Ann, Acc)])
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (al_str(al_car(F)) =:= "module") andalso
                    (xar_proper_list_len(F) >= 2) andalso
                    is_atom(al_car(al_cdr(F)))) of
                    true -> {values, Nested, Seen2_1} = xar_ts_hoist_mod_imports(al_cdr(al_cdr(F)), Stbl, Annotate, Seen, nil),
                    xar_ts_hoist_mod_imports(
                        Rem,
                        Stbl,
                        Annotate,
                        Seen2_1,
                        case (al_len(Nested) =:= 0) of
                            true -> Acc;
                            false -> al_cons(Nested, Acc)
                        end
                    );
                    false -> xar_ts_hoist_mod_imports(Rem, Stbl, Annotate, Seen, Acc)
                end
            end
    end.

%% Render a `(module ...)` block: comment-delimited flattened defs in Py/JS, `export namespace` in TS,
%% nested `pub mod` in Rust.
xar_render_module_env(Form, Env, Stbl, Lang, Annotate, Docmap, DocPfx) ->
    Mname = al_str(al_car(al_cdr(Form))),
    Mlow = string:lowercase(Mname),
    Body = al_cdr(al_cdr(Form)),
    Menv0 = xar_env_with_mod(xar_env_with_used(xar_env_empty_s(Lang, Stbl), xar_env_used(Env)), Mlow, #{}, #{}),
    Menv = xar_env_seed_top_defs_in(Body, Menv0, Stbl, Lang),
    Bstr = xar_render_top_loop_env(Body, Stbl, Lang, Annotate, Menv, Docmap, DocPfx, 0, nil),
    case (Lang =:= "py") of
        true -> ("# module " ++ xar_sanitize_comment(Mname, nil) ++ "\n\n" ++ Bstr);
        false -> case (Lang =:= "js") of
            true -> ("// module " ++ xar_sanitize_comment(Mname, nil) ++ "\n\n" ++ Bstr);
            false -> case (Lang =:= "ts") of
                true -> ("export namespace " ++ xar_fmt_mod_path(Mname, "ts", xar_stbl_kw(Stbl, "ts")) ++ " {\n" ++ xar_indent_block(Bstr, "  ") ++ "}\n\n");
                false -> (xar_wrap_rust_mods(
    xar_split_dot_loop(Mname, 0, al_len(Mname), 0, nil),
    Bstr,
    xar_stbl_kw(Stbl, "rust")
) ++ "\n")
            end
        end
    end.

%% Pick the lowest unused `<base>_<k>` identifier for a disambiguated TypeScript external ES import.
xar_ts_fresh_imp_id(Base, K, Taken) ->
    Cand = (Base ++ "_" ++ al_str(K)),
    case maps:is_key(Cand, Taken) of
        true -> xar_ts_fresh_imp_id(Base, al_wrap((K + 1)), Taken);
        false -> Cand
    end.

%% Seed a list of already-sanitized identifier strings into the TypeScript `taken` set.
xar_ts_seed_id_list(Ids, Taken) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> Taken;
        false -> xar_ts_seed_id_list(al_cdr(Ids), al_put(Taken, al_car(Ids), true))
    end.

%% Seed all variant constructor names of a top-level `(data ...)` declaration into TypeScript `taken`.
xar_ts_seed_data_variants(Vs, Kw, Stbl, Taken) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Taken;
        false ->
            V = al_car(Vs),
            Vraw = case (is_atom(V) andalso (not (V =:= nil orelse V =:= []))) of
                true -> al_str(V);
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V)) andalso (not al_null(al_car(V)))) of
                    true -> al_str(al_car(V));
                    false -> nil
                end
            end,
            T2 = case (Vraw =:= nil orelse Vraw =:= []) of
                true -> Taken;
                false -> al_put(Taken, xar_lookup_pascal(Vraw, Stbl, Kw), true)
            end,
            xar_ts_seed_data_variants(al_cdr(Vs), Kw, Stbl, T2)
    end.

%% Seed file-level TypeScript names already claimed by inline module roots, top-level declarations,
%% `data` variant constructors, and inline `(import ...)` aliases/bindings so external ES imports
%% never redeclare an existing file-scope binding.
xar_ts_seed_top_taken(Forms, Kw, Stbl, Taken) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Taken;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_ts_seed_top_taken(Rem, Kw, Stbl, Taken);
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> Mraw = al_str(al_car(al_cdr(F))),
                        R0 = al_car(xar_split_dot_loop(Mraw, 0, al_len(Mraw), 0, nil)),
                        Rid = xar_sanitize_ident(R0, "ts", Kw),
                        xar_ts_seed_top_taken(Rem, Kw, Stbl, al_put(Taken, Rid, true));
                        false -> case ((Hn =:= "import") andalso
                            (Flen >= 2) andalso
                            is_atom(al_car(al_cdr(F))) andalso
                            al_truthy(xar_inline_mod_p(string:lowercase(al_str(al_car(al_cdr(F)))), Stbl))) of
                            true -> {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(al_cdr(F)), nil, nil, nil, nil),
                            T2 = case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                                true -> xar_ts_seed_id_list(xar_san_sym_list(Onlys, "ts", Kw, nil), Taken);
                                false -> case al_truthy(HasAl) of
                                    true -> al_put(Taken, xar_sanitize_ident(al_str(Alias), "ts", Kw), true);
                                    false -> Taken
                                end
                            end,
                            xar_ts_seed_top_taken(Rem, Kw, Stbl, T2);
                            false -> case ((Flen >= 3) andalso
                                ((((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) andalso
                                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) orelse
                                    ((Hn =:= "defmacro") andalso is_atom(al_car(al_cdr(F)))))) of
                                true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                                xar_ts_seed_top_taken(Rem, Kw, Stbl, al_put(Taken, xar_sanitize_ident(Fraw, "ts", Kw), true));
                                false -> case (al_truthy(xar_str_eq2(Hn, "defstruct", "struct")) andalso
                                    (Flen >= 2) andalso
                                    (is_atom(al_car(al_cdr(F))) orelse
                                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                    true -> {values, _Ssym, Sraw, _Tps_1} = xar_split_type_hdr(al_car(al_cdr(F))),
                                    xar_ts_seed_top_taken(Rem, Kw, Stbl, al_put(Taken, xar_lookup_pascal(Sraw, Stbl, Kw), true));
                                    false -> case ((Hn =:= "data") andalso
                                        (Flen >= 2) andalso
                                        (is_atom(al_car(al_cdr(F))) orelse
                                            (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                        true -> {values, _Dsym, Draw, _Tps_2} = xar_split_type_hdr(al_car(al_cdr(F))),
                                        T1 = al_put(Taken, xar_lookup_pascal(Draw, Stbl, Kw), true),
                                        xar_ts_seed_top_taken(Rem, Kw, Stbl, xar_ts_seed_data_variants(al_cdr(al_cdr(F)), Kw, Stbl, T1));
                                        false -> case ((Hn =:= "type") andalso
                                            (Flen >= 3) andalso
                                            (is_atom(al_car(al_cdr(F))) orelse
                                                (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                            true -> {values, _Tsym, Traw, _Tps_3} = xar_split_type_hdr(al_car(al_cdr(F))),
                                            xar_ts_seed_top_taken(Rem, Kw, Stbl, al_put(Taken, xar_lookup_pascal(Traw, Stbl, Kw), true));
                                            false -> xar_ts_seed_top_taken(Rem, Kw, Stbl, Taken)
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Assign unique file-level TypeScript names for each `:only` symbol of an external import, reusing
%% the same name for identical `(module, symbol)` pairs.
xar_ts_prescan_only_ids(OnlyL, Mlow, Stbl, Taken) ->
    case (OnlyL =:= nil orelse OnlyL =:= []) of
        true -> {values, Stbl, Taken};
        false ->
            SymId = al_car(OnlyL),
            Okey = ("__ts_ext_only_" ++ Mlow ++ ":" ++ SymId),
            case maps:is_key(Okey, Stbl) of
                true -> xar_ts_prescan_only_ids(al_cdr(OnlyL), Mlow, Stbl, Taken);
                false ->
                    Chosen = case maps:is_key(SymId, Taken) of
                        true -> xar_ts_fresh_imp_id(SymId, 2, Taken);
                        false -> SymId
                    end,
                    xar_ts_prescan_only_ids(
                        al_cdr(OnlyL),
                        Mlow,
                        al_put(Stbl, Okey, Chosen),
                        al_put(Taken, Chosen, true)
                    )
            end
    end.

%% Walk all top-level and nested module forms to pre-assign collision-free file-scope identifiers for
%% external TypeScript ES imports, preserving deduplication for identical imports.
xar_ts_prescan_imports_loop(Forms, Kw, Stbl, Taken) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, Stbl, Taken};
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case al_truthy(xar_ts_ext_import_p(F, Stbl)) of
                true -> Mraw = al_str(al_car(al_cdr(F))),
                Mlow = string:lowercase(Mraw),
                {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(al_cdr(F)), nil, nil, nil, nil),
                OnlyL = case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                    true -> xar_san_sym_list(Onlys, "ts", Kw, nil);
                    false -> nil
                end,
                case (not (OnlyL =:= nil orelse OnlyL =:= [])) of
                    true ->
                        {values, S1, T1} = xar_ts_prescan_only_ids(OnlyL, Mlow, Stbl, Taken),
                        xar_ts_prescan_imports_loop(Rem, Kw, S1, T1);
                    false ->
                        WantId = case al_truthy(HasAl) of
                            true -> xar_sanitize_ident(al_str(Alias), "ts", Kw);
                            false -> xar_sanitize_ident(Mraw, "ts", Kw)
                        end,
                        Ikey = ("__ts_ext_id_" ++ Mlow ++ ":" ++ WantId),
                        case maps:is_key(Ikey, Stbl) of
                            true -> xar_ts_prescan_imports_loop(Rem, Kw, Stbl, Taken);
                            false ->
                                Chosen = case maps:is_key(WantId, Taken) of
                                    true -> xar_ts_fresh_imp_id(WantId, 2, Taken);
                                    false -> WantId
                                end,
                                xar_ts_prescan_imports_loop(Rem, Kw, al_put(Stbl, Ikey, Chosen), al_put(Taken, Chosen, true))
                        end
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (al_str(al_car(F)) =:= "module") andalso
                    (xar_proper_list_len(F) >= 2) andalso
                    is_atom(al_car(al_cdr(F)))) of
                    true -> {values, S1_1, T1_1} = xar_ts_prescan_imports_loop(al_cdr(al_cdr(F)), Kw, Stbl, Taken),
                    xar_ts_prescan_imports_loop(Rem, Kw, S1_1, T1_1);
                    false -> xar_ts_prescan_imports_loop(Rem, Kw, Stbl, Taken)
                end
            end
    end.

%% Precompute file-level disambiguated identifiers for all external TypeScript ES imports into `stbl`.
xar_ts_prescan_imports(Forms, Stbl) ->
    Kw = xar_stbl_kw(Stbl, "ts"),
    Taken0 = xar_ts_seed_top_taken(Forms, Kw, Stbl, #{}),
    {values, Stbl2, _T} = xar_ts_prescan_imports_loop(Forms, Kw, Stbl, Taken0),
    Stbl2.

%% Top-level wrapper rendering a `(module ...)` form with an empty scope environment (hoisting
%% external TypeScript ES imports above `export namespace`).
xar_render_module(Form, Stbl, Lang, Annotate) ->
    Stbl1 = case (Lang =:= "ts") of
        true -> xar_ts_prescan_imports([Form], Stbl);
        false -> Stbl
    end,
    Body = xar_render_module_env(Form, xar_env_empty_s(Lang, Stbl1), Stbl1, Lang, Annotate, #{}, ""),
    case (Lang =:= "ts") of
        true ->
            {values, Hoisted, _Seen} = xar_ts_hoist_mod_imports(al_cdr(al_cdr(Form)), Stbl1, Annotate, #{}, nil),
            (Hoisted ++ Body);
        false -> Body
    end.

%% Map an Alien FFI boundary type name to its sanitized Rust C-ABI type string.
% -spec xar_ffi_rust_ty(string(), any()) -> string().
xar_ffi_rust_ty(Tname, Kw) ->
    case ((Tname =:= "i64") orelse (Tname =:= "int")) of
        true -> "i64";
        false -> case (Tname =:= "u64") of
            true -> "u64";
            false -> case (Tname =:= "i32") of
                true -> "i32";
                false -> case (Tname =:= "u32") of
                    true -> "u32";
                    false -> case (Tname =:= "i16") of
                        true -> "i16";
                        false -> case (Tname =:= "u16") of
                            true -> "u16";
                            false -> case (Tname =:= "i8") of
                                true -> "i8";
                                false -> case (Tname =:= "u8") of
                                    true -> "u8";
                                    false -> case (Tname =:= "isize") of
                                        true -> "isize";
                                        false -> case (Tname =:= "usize") of
                                            true -> "usize";
                                            false -> case (Tname =:= "f64") of
                                                true -> "f64";
                                                false -> case (Tname =:= "f32") of
                                                    true -> "f32";
                                                    false -> case (Tname =:= "bool") of
                                                        true -> "bool";
                                                        false -> case (Tname =:= "c-ptr") of
                                                            true -> "*mut core::ffi::c_void";
                                                            false -> case (Tname =:= "c-str") of
                                                                true -> "*const core::ffi::c_char";
                                                                false -> case (Tname =:= "void") of
                                                                    true -> "()";
                                                                    false -> xar_pascal_ident(Tname, Kw)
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

%% Format typed FFI parameter list `((p1 t1) ...)` for Rust signatures or comment declarations.
xar_ffi_fmt_params_loop(Ps, Lang, Kw, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            P = al_car(Ps),
            Pn = case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                true -> xar_sanitize_ident(al_str(al_car(P)), Lang, Kw);
                false -> xar_sanitize_ident(al_str(P), Lang, Kw)
            end,
            Pty = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> al_car(al_cdr(P));
                false -> nil
            end,
            Ts = case al_truthy(xar_ffi_cfn_ty_p(Pty)) of
                true -> xar_ffi_cfn_text(Pty, Lang, Kw);
                false -> case (Pty =:= nil orelse Pty =:= []) of
                    true -> "i64";
                    false -> case (Lang =:= "rust") of
                        true -> xar_ffi_rust_ty(string:lowercase(al_str(Pty)), Kw);
                        false -> string:lowercase(al_str(Pty))
                    end
                end
            end,
            xar_ffi_fmt_params_loop(al_cdr(Ps), Lang, Kw, al_cons((Pn ++ ": " ++ Ts), Acc))
    end.

%% Recognize a structured FFI v2 callback type `(c-fn ((p t) ...) -> ret)` in an extern-c parameter position.
% -spec xar_ffi_cfn_ty_p(any()) -> boolean().
xar_ffi_cfn_ty_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= "c-fn") andalso
        al_pairp(al_cdr(Ty)) andalso
        al_pairp(al_cdr(al_cdr(Ty))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Ty))))).

%% Collect the member type spellings of a `c-fn` parameter list (Rust C-ABI types for `rust`, Alien names otherwise).
xar_ffi_cfn_member_tys(Ps, Lang, Kw, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            T0 = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> string:lowercase(al_str(al_car(al_cdr(P))));
                false -> "i64"
            end,
            xar_ffi_cfn_member_tys(
                al_cdr(Ps),
                Lang,
                Kw,
                al_cons(case (Lang =:= "rust") of
                    true -> xar_ffi_rust_ty(T0, Kw);
                    false -> T0
                end, Acc)
            )
    end.

%% Render a `c-fn` callback type: a Rust `extern "C" fn(..) -> R` pointer type, or `c-fn(..) -> R` text in comments.
% -spec xar_ffi_cfn_text(any(), string(), any()) -> string().
xar_ffi_cfn_text(Ty, Lang, Kw) ->
    Ps = al_car(al_cdr(Ty)),
    Rty = string:lowercase(al_str(al_nth(3, Ty))),
    Mts = string_join(xar_ffi_cfn_member_tys(Ps, Lang, Kw, nil), ", "),
    case (Lang =:= "rust") of
        true ->
            ("extern \"C\" fn(" ++ Mts ++ ")" ++ case (Rty =:= "void") of
    true -> "";
    false -> (" -> " ++ xar_ffi_rust_ty(Rty, Kw))
end);
        false -> ("c-fn(" ++ Mts ++ ") -> " ++ Rty)
    end.

%% Render-side canonical callback signature text `t1,t2->ret` for an `ffi-callback` parameter list and return type.
% -spec xar_ffi_cb_sig_text(any(), any()) -> string().
xar_ffi_cb_sig_text(Ps, Rty) ->
    (string_join(xar_ffi_cfn_member_tys(Ps, "alien", #{}, nil), ",") ++ "->" ++ string:lowercase(al_str(Rty))).

%% Rewrite executable callbacks for target-language emitters, keeping syntax and data positions intact.
xar_ffi_cb_norm_expr(E) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> E;
        false ->
            Hd = al_car(E),
            Args = al_cdr(E),
            Hn = case is_atom(Hd) of
                true -> string:lowercase(al_str(Hd));
                false -> ""
            end,
            case ((Hn =:= "quote") orelse
                (Hn =:= "__xa_vec_lit") orelse
                (Hn =:= "extern-c") orelse
                (Hn =:= "export-c")) of
                true -> E;
                false -> case ((Hn =:= "quasiquote") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_null(al_cdr(Args))) of
                    true -> [Hd, xar_ffi_cb_norm_qq(al_car(Args), 1)];
                    false -> case ((Hn =:= "ffi-callback") andalso
                        (xar_proper_list_len(E) =:= 5) andalso
                        is_atom(al_car(al_cdr(E))) andalso
                        is_atom(al_nth(3, E)) andalso
                        (al_str(al_nth(3, E)) =:= "->")) of
                        true -> [Hd, al_car(al_cdr(E)), xar_ffi_cb_sig_text(al_nth(2, E), al_nth(4, E))];
                        false -> case (((Hn =:= "case") orelse (Hn =:= "match")) andalso (is_list(Args) andalso Args =/= [])) of
                            true -> [Hd | al_cons(xar_ffi_cb_norm_expr(al_car(Args)), xar_ffi_cb_norm_items(al_cdr(Args), nil))];
                            false -> case (Hn =:= "recv-match") of
                                true -> al_cons(Hd, xar_ffi_cb_norm_items(Args, nil));
                                false -> case (Hn =:= "cond") of
                                    true -> al_cons(Hd, xar_ffi_cb_norm_clauses(Args, nil));
                                    false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                        (is_list(Args) andalso Args =/= [])) of
                                        true -> [Hd | al_cons(xar_ffi_cb_norm_items(al_car(Args), nil), xar_ffi_cb_norm_list(al_cdr(Args), nil))];
                                        false -> case (((Hn =:= "lambda") orelse (Hn =:= "bind") orelse (Hn =:= "mv-let")) andalso
                                            (is_list(Args) andalso Args =/= [])) of
                                            true -> [Hd | al_cons(al_car(Args), xar_ffi_cb_norm_list(al_cdr(Args), nil))];
                                            false -> case (((Hn =:= "def") orelse
                                                    (Hn =:= "def-") orelse
                                                    (Hn =:= "defun") orelse
                                                    (Hn =:= "defun-local") orelse
                                                    (Hn =:= "defmacro")) andalso
                                                (is_list(Args) andalso Args =/= []) andalso
                                                al_pairp(al_cdr(Args))) of
                                                true -> [Hd | [al_car(Args) | al_cons(al_car(al_cdr(Args)), xar_ffi_cb_norm_list(al_cdr(al_cdr(Args)), nil))]];
                                                false -> xar_ffi_cb_norm_list(E, nil)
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

%% Walk quasiquoted data without rewriting it; only depth-one unquotes return to executable code.
% local
% -spec xar_ffi_cb_norm_qq(any(), integer()) -> any().
xar_ffi_cb_norm_qq(E, Depth) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> E;
        false ->
            Hd = al_car(E),
            Args = al_cdr(E),
            Hn = case (is_atom(Hd) andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                true -> string:lowercase(al_str(Hd));
                false -> ""
            end,
            case (Hn =:= "quasiquote") of
                true -> [Hd, xar_ffi_cb_norm_qq(al_car(Args), al_wrap((Depth + 1)))];
                false -> case ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) of
                    true -> [
                        Hd,
                        case (Depth =:= 1) of
                            true -> xar_ffi_cb_norm_expr(al_car(Args));
                            false -> xar_ffi_cb_norm_qq(al_car(Args), al_wrap((Depth - 1)))
                        end
                    ];
                    false -> al_cons(xar_ffi_cb_norm_qq(Hd, Depth), xar_ffi_cb_norm_qq(Args, Depth))
                end
            end
    end.

%% Keep case keys, match patterns, and let binders opaque while normalizing each executable tail.
% local
xar_ffi_cb_norm_items(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> xar_ffi_cb_rev_onto(Acc, Xs);
        false ->
            It = al_car(Xs),
            Item = case (is_list(It) andalso It =/= []) of
                true -> al_cons(al_car(It), xar_ffi_cb_norm_list(al_cdr(It), nil));
                false -> It
            end,
            xar_ffi_cb_norm_items(al_cdr(Xs), al_cons(Item, Acc))
    end.

%% Normalize each executable test and body in a cond clause, not the clause spine itself.
% local
xar_ffi_cb_norm_clauses(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> xar_ffi_cb_rev_onto(Acc, Xs);
        false -> xar_ffi_cb_norm_clauses(al_cdr(Xs), al_cons(xar_ffi_cb_norm_list(al_car(Xs), nil), Acc))
    end.

%% Rewrite each element of (possibly improper) list `xs` with `xar-ffi-cb-norm-expr`, preserving any dotted tail.
xar_ffi_cb_norm_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_ffi_cb_norm_list(al_cdr(Xs), al_cons(xar_ffi_cb_norm_expr(al_car(Xs)), Acc));
            false -> xar_ffi_cb_rev_onto(Acc, xar_ffi_cb_norm_expr(Xs))
        end
    end.

%% Cons reversed accumulator `racc` back onto tail `tl`, rebuilding a dotted list in original order.
xar_ffi_cb_rev_onto(Racc, Tl) ->
    case (Racc =:= nil orelse Racc =:= []) of
        true -> Tl;
        false -> xar_ffi_cb_rev_onto(al_cdr(Racc), al_cons(al_car(Racc), Tl))
    end.

%% Test whether any `ffi-callback` head occurs in `stk` (iterative), so callback-free programs skip normalization.
% -spec xar_ffi_cb_any_p(any()) -> boolean().
xar_ffi_cb_any_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xar_ffi_cb_any_p(al_cdr(Stk));
                false -> case (is_atom(al_car(E)) andalso (string:lowercase(al_str(al_car(E))) =:= "ffi-callback")) of
                    true -> true;
                    false -> xar_ffi_cb_any_p([al_car(E) | al_cons(al_cdr(E), al_cdr(Stk))])
                end
            end
    end.

%% Normalize `ffi-callback` forms in a whole program before rendering (identity when the program has none).
xar_ffi_cb_norm_forms(Forms) ->
    case al_truthy(xar_ffi_cb_any_p([Forms])) of
        true -> xar_ffi_cb_norm_list(Forms, nil);
        false -> Forms
    end.

%% Extract sanitized argument names from an FFI parameter list for Rust `export-c` forwarding calls.
xar_ffi_arg_names_loop(Ps, Lang, Kw, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            P = al_car(Ps),
            Pn = case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                true -> xar_sanitize_ident(al_str(al_car(P)), Lang, Kw);
                false -> xar_sanitize_ident(al_str(P), Lang, Kw)
            end,
            xar_ffi_arg_names_loop(al_cdr(Ps), Lang, Kw, al_cons(Pn, Acc))
    end.

%% Extract the lowercased return type name following optional `->` in an FFI declaration tail.
% -spec xar_ffi_ret_name(any()) -> string().
xar_ffi_ret_name(Tail) ->
    case ((is_list(Tail) andalso Tail =/= []) andalso
        is_atom(al_car(Tail)) andalso
        (al_str(al_car(Tail)) =:= "->") andalso
        al_pairp(al_cdr(Tail))) of
        true -> string:lowercase(al_str(al_car(al_cdr(Tail))));
        false -> case (is_list(Tail) andalso Tail =/= []) of
            true -> string:lowercase(al_str(al_car(Tail)));
            false -> "void"
        end
    end.

%% Sanitize one single-line FFI comment payload using C++20 rules (trailing `\` splice + trigraphs + bidi) when `lang` is `"cpp"`.
% local
% -spec xar_ffi_san_line(string(), string()) -> string().
xar_ffi_san_line(S, Lang) ->
    case (Lang =:= "cpp") of
        true -> xar_cpp_sanitize_comment(S, nil);
        false -> xar_sanitize_comment(S, nil)
    end.

%% Render `(extern-c alien-name "c_sym" ((p t) ...) -> ret)` across Py, JS, TS, Rust, Go, C++20, Swift, Kotlin, and Erlang.
% -spec xar_render_extern_c(any(), any(), any()) -> string().
xar_render_extern_c(F, Env, Lang) ->
    Kw = xar_env_kw(Env),
    Aname = case al_pairp(al_cdr(F)) of
        true -> al_str(al_car(al_cdr(F)));
        false -> "extern_fn"
    end,
    Csym = case (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
        true -> al_str(al_nth(2, F));
        false -> Aname
    end,
    Ps = case (xar_proper_list_len(F) >= 4) of
        true -> al_nth(3, F);
        false -> nil
    end,
    Rtail = case (xar_proper_list_len(F) >= 5) of
        true -> al_cdr(al_cdr(al_cdr(al_cdr(F))));
        false -> nil
    end,
    Rname = xar_ffi_ret_name(Rtail),
    San = xar_sanitize_ident(Aname, Lang, Kw),
    Pstr = xar_ffi_fmt_params_loop(Ps, Lang, Kw, nil),
    case (Lang =:= "rust") of
        true ->
            RetS = case (Rname =:= "void") of
                true -> "";
                false -> (" -> " ++ xar_ffi_rust_ty(Rname, Kw))
            end,
            Lnk = case (San =:= Csym) of
                true -> "";
                false -> ("    #[link_name = " ++ xar_escape_str(Csym) ++ "]\n")
            end,
            ("// !caps: !ffi\nextern \"C\" {\n" ++ Lnk ++ "    pub fn " ++ San ++ "(" ++ Pstr ++ ")" ++ RetS ++ ";\n}\n\n");
        false ->
            Body = xar_ffi_san_line((Aname ++ " -> \"" ++ Csym ++ "\"(" ++ Pstr ++ ") -> " ++ Rname), Lang),
            case (Lang =:= "py") of
                true -> ("# !caps: !ffi\n# extern-c: " ++ Body ++ "\n\n");
                false -> case (Lang =:= "erl") of
                    true -> ("% !caps: !ffi\n% extern-c: " ++ Body ++ "\n\n");
                    false -> ("// !caps: !ffi\n// extern-c: " ++ Body ++ "\n\n")
                end
            end
    end.

%% Render `(export-c "c_sym" alien-fn ((p t) ...) -> ret)` across Py, JS, TS, Rust, Go, C++20, Swift, Kotlin, and Erlang.
% -spec xar_render_export_c(any(), any(), any()) -> string().
xar_render_export_c(F, Env, Lang) ->
    Kw = xar_env_kw(Env),
    Csym = case al_pairp(al_cdr(F)) of
        true -> al_str(al_car(al_cdr(F)));
        false -> "export_fn"
    end,
    Afn = case (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
        true -> al_str(al_nth(2, F));
        false -> Csym
    end,
    Ps = case (xar_proper_list_len(F) >= 4) of
        true -> al_nth(3, F);
        false -> nil
    end,
    Rtail = case (xar_proper_list_len(F) >= 5) of
        true -> al_cdr(al_cdr(al_cdr(al_cdr(F))));
        false -> nil
    end,
    Rname = xar_ffi_ret_name(Rtail),
    Pstr = xar_ffi_fmt_params_loop(Ps, Lang, Kw, nil),
    case (Lang =:= "rust") of
        true ->
            CSan = xar_sanitize_ident(Csym, "rust", Kw),
            Attr = case (CSan =:= Csym) of
                true -> "#[no_mangle]\n";
                false -> ("#[export_name = " ++ xar_escape_str(Csym) ++ "]\n")
            end,
            FnSan = xar_sanitize_ident(Afn, "rust", Kw),
            ArgsS = xar_ffi_arg_names_loop(Ps, "rust", Kw, nil),
            IsVoid = (Rname =:= "void"),
            RetS = case al_truthy(IsVoid) of
                true -> "";
                false -> (" -> " ++ xar_ffi_rust_ty(Rname, Kw))
            end,
            CallS = (FnSan ++ "(" ++ ArgsS ++ ")" ++ case al_truthy(IsVoid) of
    true -> ";";
    false -> ""
end),
            (Attr ++ "pub extern \"C\" fn " ++ CSan ++ "(" ++ Pstr ++ ")" ++ RetS ++ " {\n    " ++ CallS ++ "\n}\n\n");
        false ->
            Body = xar_ffi_san_line(("\"" ++ Csym ++ "\" -> " ++ Afn ++ "(" ++ Pstr ++ ") -> " ++ Rname), Lang),
            case (Lang =:= "py") of
                true -> ("# export-c: " ++ Body ++ "\n\n");
                false -> case (Lang =:= "erl") of
                    true -> ("% export-c: " ++ Body ++ "\n\n");
                    false -> ("// export-c: " ++ Body ++ "\n\n")
                end
            end
    end.

%% Return true when a top-level or module form renders as a declaration item rather than a bare statement.
xar_top_decl_form_p(F) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
        true ->
            Hn = al_str(al_car(F)),
            Flen = xar_proper_list_len(F),
            case case ((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) of
                true ->
                    case (Flen >= 3) of true -> xar_fn_hdr_p(al_car(al_cdr(F))); false -> nil end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case ((Hn =:= "defmacro") andalso (Flen >= 3) andalso is_atom(al_car(al_cdr(F)))) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case case al_truthy(xar_str_eq2(Hn, "defstruct", "struct")) of
                                true ->
                                    ((Flen >= 2) andalso
                                        (is_atom(al_car(al_cdr(F))) orelse
                                            (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F)))))));
                                false -> nil
                            end of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case ((Hn =:= "data") andalso
                                        (Flen >= 2) andalso
                                        (is_atom(al_car(al_cdr(F))) orelse
                                            (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case ((Hn =:= "type") andalso
                                                (Flen >= 3) andalso
                                                (is_atom(al_car(al_cdr(F))) orelse
                                                    (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case xar_t21a_newtype_form_p(F) of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case (Hn =:= "export") of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case (Hn =:= "import") of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case (Hn =:= "extern-c") of
                                                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                _ ->
                                                                                    case (Hn =:= "export-c") of
                                                                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                        _ ->
                                                                                            case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                                                                                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                                _ ->
                                                                                                    case xar_trait_form_p(F) of
                                                                                                        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                        _ ->
                                                                                                            xar_impl_form_p(F)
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
            end;
        false -> nil
    end.

%% Dispatch a single top-level or module-level form
%% (`def`/`defmacro`/`struct`/`data`/`export`/`import`/`module`/statement) to its renderer.
xar_render_top_form_env(F, Env, Stbl, Lang, Annotate, Docmap, DocPfx, Idx) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
        true -> Hn = al_str(al_car(F)),
        Flen = xar_proper_list_len(F),
        case (((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) andalso
            (Flen >= 3) andalso
            al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
            true -> xar_render_defun_env(F, xar_str_eq2(Hn, "defun-local", "def-"), Env, Stbl, Lang);
            false -> case ((Hn =:= "defmacro") andalso (Flen >= 3) andalso is_atom(al_car(al_cdr(F)))) of
                true -> xar_render_defun_env_ex(F, nil, true, Env, Stbl, Lang);
                false -> case (al_truthy(xar_str_eq2(Hn, "defstruct", "struct")) andalso
                    (Flen >= 2) andalso
                    (is_atom(al_car(al_cdr(F))) orelse
                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                    true -> xar_render_defstruct_env(F, Env, Stbl, Lang);
                    false -> case ((Hn =:= "data") andalso
                        (Flen >= 2) andalso
                        (is_atom(al_car(al_cdr(F))) orelse
                            (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                        true -> xar_render_data_env(F, Env, Stbl, Lang);
                        false -> case ((Hn =:= "type") andalso
                            (Flen >= 3) andalso
                            (is_atom(al_car(al_cdr(F))) orelse
                                (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                            true -> xar_render_type_alias_env(F, Env, Stbl, Lang);
                            false -> case al_truthy(xar_t21a_newtype_form_p(F)) of
                                true -> xar_t21a_render_pjtr_decl(F, Env, Stbl, Lang);
                                false -> case (Hn =:= "export") of
                                    true -> xar_render_export(al_cdr(F), Lang);
                                    false -> case (Hn =:= "extern-c") of
                                        true -> xar_render_extern_c(F, Env, Lang);
                                        false -> case (Hn =:= "export-c") of
                                            true -> xar_render_export_c(F, Env, Lang);
                                            false -> case (Hn =:= "import") of
                                                true -> case ((Lang =:= "ts") andalso
                                                    (not al_null(xar_env_curmod(Env))) andalso
                                                    al_truthy(xar_ts_ext_import_p(F, Stbl))) of
                                                    true -> "";
                                                    false -> xar_render_import_in(al_cdr(F), Lang, Stbl)
                                                end;
                                                false -> case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                                    true -> Cpfx = case (DocPfx =:= "t:") of
                                                        true -> ("m:" ++ al_str(Idx) ++ ":");
                                                        false -> ""
                                                    end,
                                                    xar_render_module_env(F, Env, Stbl, Lang, Annotate, Docmap, Cpfx);
                                                    false -> case al_truthy(xar_trait_form_p(F)) of
                                                        true -> xar_render_trait_env(F, Env, Stbl, Lang);
                                                        false -> case al_truthy(xar_impl_form_p(F)) of
                                                            true -> xar_render_impl_env(F, Env, Stbl, Lang);
                                                            false -> case (Lang =:= "rust") of
                                                                true -> ("pub fn al_toplevel() {\n" ++ xar_render_stmts([F], "void", 1, Env, Stbl, "rust", nil) ++ "}\n\n");
                                                                false -> case (al_truthy(xar_str_eq2(Lang, "js", "ts")) andalso al_truthy(xar_stmt_needs_block_p(F, nil))) of
                                                                    true -> ("{\n" ++ xar_render_stmts([F], "void", 1, Env, Stbl, Lang, nil) ++ "}\n\n");
                                                                    false -> (xar_render_stmts([F], "void", 0, Env, Stbl, Lang, nil) ++ "\n")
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
        end;
        false -> case (Lang =:= "rust") of
            true -> ("pub fn al_toplevel() {\n" ++ xar_render_stmts([F], "void", 1, Env, Stbl, "rust", nil) ++ "}\n\n");
            false -> (xar_render_stmts([F], "void", 0, Env, Stbl, Lang, nil) ++ "\n")
        end
    end.

%% Render a sequence of top-level or module forms while threading `(import ...)` scope updates,
%% TypeScript ES import hoisting/deduplication, Rust top-level statement wrapping, and `--annotate`.
xar_render_top_loop_env_full(Forms, Stbl, Lang, Annotate, Env, Docmap, DocPfx, Idx, Seen, RustTops, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case (RustTops =:= nil orelse RustTops =:= []) of
                true -> bytes_concat(lists:reverse(Acc));
                false ->
                    {values, TlNm, _E} = xar_env_alloc(al_toplevel, Env, "rust", true),
                    TlFn = ("pub fn " ++ TlNm ++ "() {\n" ++ bytes_concat(lists:reverse(RustTops)) ++ "}\n\n"),
                    bytes_concat(lists:reverse(al_cons(TlFn, Acc)))
            end;
        false ->
            F = al_car(Forms),
            IsImp = ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_str(al_car(F)) =:= "import")),
            IsTopTs = ((Lang =:= "ts") andalso al_null(xar_env_curmod(Env))),
            IsTopTsMod = case al_truthy(IsTopTs) of
                true ->
                    ((is_list(F) andalso F =/= []) andalso
                        is_atom(al_car(F)) andalso
                        (al_str(al_car(F)) =:= "module") andalso
                        (xar_proper_list_len(F) >= 2) andalso
                        is_atom(al_car(al_cdr(F))));
                false -> nil
            end,
            Env2 = case al_truthy(IsImp) of
                true -> xar_env_apply_import(Env, F, Stbl, Lang);
                false -> Env
            end,
            case ((Lang =:= "rust") andalso (not al_truthy(xar_top_decl_form_p(F)))) of
                true -> Ann = case al_truthy(Annotate) of
                    true -> ("    " ++ xar_annotate_line(F, "rust"));
                    false -> ""
                end,
                St0 = case al_truthy(xar_stmt_needs_block_p(F, nil)) of
                    true -> ("    {\n" ++ xar_render_stmts([F], "void", 2, Env, Stbl, "rust", nil) ++ "    }\n");
                    false -> xar_render_stmts([F], "void", 1, Env, Stbl, "rust", nil)
                end,
                xar_render_top_loop_env_full(
                    al_cdr(Forms),
                    Stbl,
                    Lang,
                    Annotate,
                    Env2,
                    Docmap,
                    DocPfx,
                    al_wrap((Idx + 1)),
                    Seen,
                    al_cons((Ann ++ St0), RustTops),
                    Acc
                );
                false -> case (al_truthy(IsTopTs) andalso al_truthy(IsImp) andalso al_truthy(xar_ts_ext_import_p(F, Stbl))) of
                    true -> {values, Code, Seen2} = xar_ts_render_ext_import_seen(al_cdr(F), Stbl, Seen),
                    case (al_len(Code) =:= 0) of
                        true ->
                            xar_render_top_loop_env_full(
                                al_cdr(Forms),
                                Stbl,
                                Lang,
                                Annotate,
                                Env2,
                                Docmap,
                                DocPfx,
                                al_wrap((Idx + 1)),
                                Seen2,
                                RustTops,
                                Acc
                            );
                        false ->
                            Ann_1 = case al_truthy(Annotate) of
                                true -> xar_annotate_line(F, Lang);
                                false -> ""
                            end,
                            Doc = xar_render_docblock_for(F, Docmap, DocPfx, Idx, Lang),
                            xar_render_top_loop_env_full(
                                al_cdr(Forms),
                                Stbl,
                                Lang,
                                Annotate,
                                Env2,
                                Docmap,
                                DocPfx,
                                al_wrap((Idx + 1)),
                                Seen2,
                                RustTops,
                                [Code | [Doc | al_cons(Ann_1, Acc)]]
                            )
                    end;
                    false -> Code_1 = xar_render_top_form_env(F, Env, Stbl, Lang, Annotate, Docmap, DocPfx, Idx),
                    case (al_truthy(IsImp) andalso (al_len(Code_1) =:= 0)) of
                        true -> xar_render_top_loop_env_full(
                            al_cdr(Forms),
                            Stbl,
                            Lang,
                            Annotate,
                            Env2,
                            Docmap,
                            DocPfx,
                            al_wrap((Idx + 1)),
                            Seen,
                            RustTops,
                            Acc
                        );
                        false -> case al_truthy(IsTopTsMod) of
                            true -> {values, Hoisted, Seen2_1} = xar_ts_hoist_mod_imports(al_cdr(al_cdr(F)), Stbl, Annotate, Seen, nil),
                            Ann_2 = case al_truthy(Annotate) of
                                true -> xar_annotate_line(F, Lang);
                                false -> ""
                            end,
                            Doc_1 = xar_render_docblock_for(F, Docmap, DocPfx, Idx, Lang),
                            xar_render_top_loop_env_full(
                                al_cdr(Forms),
                                Stbl,
                                Lang,
                                Annotate,
                                Env2,
                                Docmap,
                                DocPfx,
                                al_wrap((Idx + 1)),
                                Seen2_1,
                                RustTops,
                                [Code_1 | [Doc_1 | al_cons(Ann_2, case (al_len(Hoisted) =:= 0) of
                                    true -> Acc;
                                    false -> al_cons(Hoisted, Acc)
                                end)]]
                            );
                            false -> Ann_3 = case al_truthy(Annotate) of
                                true -> xar_annotate_line(F, Lang);
                                false -> ""
                            end,
                            Doc_2 = xar_render_docblock_for(F, Docmap, DocPfx, Idx, Lang),
                            xar_render_top_loop_env_full(
                                al_cdr(Forms),
                                Stbl,
                                Lang,
                                Annotate,
                                Env2,
                                Docmap,
                                DocPfx,
                                al_wrap((Idx + 1)),
                                Seen,
                                RustTops,
                                [Code_1 | [Doc_2 | al_cons(Ann_3, Acc)]]
                            )
                        end
                    end
                end
            end
    end.

%% Render a sequence of top-level or module forms while threading `(import ...)` scope updates,
%% TypeScript ES import hoisting/deduplication, and optional `--annotate` comments.
xar_render_top_loop_env_seen(Forms, Stbl, Lang, Annotate, Env, Docmap, DocPfx, Idx, Seen, Acc) ->
    xar_render_top_loop_env_full(Forms, Stbl, Lang, Annotate, Env, Docmap, DocPfx, Idx, Seen, nil, Acc).

%% Render a sequence of top-level forms while threading `(import ...)` scope updates and optional
%% `--annotate` comments.
xar_render_top_loop_env(Forms, Stbl, Lang, Annotate, Env, Docmap, DocPfx, Idx, Acc) ->
    case ((Lang =:= "ts") andalso al_null(xar_env_curmod(Env))) of
        true -> Stbl2 = xar_t15_pjtr_seed_ts_stbl(Forms, Stbl),
        Body = xar_render_top_loop_env_seen(Forms, Stbl2, Lang, Annotate, Env, Docmap, DocPfx, Idx, #{}, Acc),
        Accs = xar_t15_pjtr_ts_accessors(Forms, Env, Stbl2),
        (Body ++ Accs);
        false -> case ((Lang =:= "rust") andalso al_null(xar_env_curmod(Env))) of
            true -> xar_render_top_loop_env_seen(
                Forms,
                xar_t15_pjtr_seed_rust_stbl(Forms, Stbl),
                Lang,
                Annotate,
                Env,
                Docmap,
                DocPfx,
                Idx,
                #{},
                Acc
            );
            false -> xar_render_top_loop_env_seen(Forms, Stbl, Lang, Annotate, Env, Docmap, DocPfx, Idx, #{}, Acc)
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

