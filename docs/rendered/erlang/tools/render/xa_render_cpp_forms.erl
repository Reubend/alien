% [Alien pure view (erlang) | 113 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_cpp_pat_vec/7, xar_cpp_scrut_is_variant_p/4, xar_cpp_field_access/4, xar_cpp_pat_field_boxed_p/4, xar_cpp_pat_struct_fields_direct/7, xar_cpp_pat_struct/6, xar_cpp_pat_quote_eq/2, xar_cpp_pat_cond/4, xar_cpp_pat_collect_vec_binds/6, xar_cpp_pat_collect_struct_binds_direct/8, xar_cpp_pat_collect_binds/5, xar_cpp_under_prefixed_p/1, xar_cpp_emit_pat_binds/6, xar_cpp_match_struct_pat_info/4, xar_cpp_flatten_ws_loop/8, xar_cpp_flatten_ws/1, xar_cpp_render_guard_with_binds/4, xar_cpp_emit_nil_fallback/5, xar_cpp_render_match_or_guarded/15, xar_cpp_match_has_guard_p/1, xar_cpp_render_match_clauses_loop/10, xar_cpp_render_match_clauses/8, xar_cpp_collect_muts/2, xar_cpp_sym_mut_in_p/2, xar_cpp_emit_ret_str/4, xar_cpp_emit_let_line/7, xar_cpp_expr_is_opt_call_p/3, xar_cpp_let_prep_loop/6, xar_cpp_emit_let_bnds/3, xar_cpp_letstar_emit_loop/6, xar_cpp_mvlet_bind_loop/7, xar_cpp_any_true_p/1, xar_cpp_emit_void_lines/3, xar_cpp_emit_mvlet_direct/7, xar_cpp_scalar_lit_p/1, xar_cpp_emit_mvlet/5, xar_cpp_wrapped_parens_loop/6, xar_cpp_strip_outer_parens/1, xar_cpp_render_if_chain/10, xar_cpp_render_cond_chain/8, xar_cpp_case_keys_int_p/2, xar_cpp_case_all_int_p/3, xar_cpp_switch_case_labels/3, xar_cpp_split_case_default/2, xar_cpp_render_switch_clauses_opt/10, xar_cpp_case_if_cond/3, xar_cpp_render_case_if_clauses/9, xar_cpp_static_int_key_p/4, xar_cpp_render_case_stmt/7, xar_cpp_render_match_stmt/7, xar_cpp_render_recv_match_stmt/6, xar_cpp_render_stmts/7, xar_cpp_raw_param_names_loop/3, xar_ty_list_mentions_tpset_p/2, xar_ty_mentions_tpset_p/2, xar_cpp_render_param_type/4, xar_cpp_record_param_types/3, xar_cpp_record_param_lists/5, xar_cpp_fmt_params/4, xar_cpp_fmt_params_def_loop/6, xar_cpp_fmt_params_def/6, xar_cpp_clauses_values_arity/2, xar_cpp_expr_values_arity/1, xar_cpp_render_defun_proto/4, xar_cpp_collect_qq_refs_in/4, xar_cpp_collect_form_refs_in/3, xar_cpp_collect_form_refs/2, xar_cpp_collect_muts_and_used/4, xar_cpp_is_fn_or_macro_p/1, xar_cpp_fn_form_info/1, xar_cpp_collect_struct_fwds_loop/6, xar_cpp_collect_fwd_decls_loop/9, xar_cpp_render_defun_env/4, xar_cpp_prep_struct_fields/10, xar_cpp_struct_field_lines/3, xar_cpp_ctor_inits/2, xar_cpp_render_defstruct_env/5, xar_cpp_data_decl_names/7, xar_cpp_ty_refs_set_p/2, xar_cpp_ty_list_refs_set_p/2, xar_cpp_collect_ty_refs/3, xar_cpp_collect_ty_list_refs/3, xar_cpp_collect_fields_ty_refs/3, xar_cpp_collect_variants_ty_refs/3, xar_cpp_fields_ref_self_p/2, xar_cpp_data_is_self_rec_p/2, xar_cpp_data_variant_types/8, xar_cpp_render_data_fwd_decls/8, xar_cpp_render_data_variants/11, xar_cpp_render_data_env/5, xar_cpp_render_type_alias_env/3, xar_cpp_render_import/2, xar_cpp_scope_last_defs/8, xar_cpp_mod_local_vals/2, xar_cpp_expr_refs_outer_p/3, xar_cpp_mod_refs_outer_p/2, xar_cpp_type_decl_form_p/1, xar_cpp_impl_ty_refs_loop/3, xar_cpp_find_fwd_types/8, xar_cpp_mark_undef_refs/4, xar_cpp_emit_fwd_types_loop/7, xar_cpp_partition_scope/6, xar_cpp_diff_sets/3, xar_cpp_render_module_p1/6, xar_cpp_render_pass1/13, xar_cpp_add_member_refs/2, xar_cpp_collect_mod_needed_protos/7, xar_cpp_emit_split_mod_fwds/7, xar_cpp_render_module_p2/4, xar_cpp_render_pass2/9, xar_cpp_render_scope/6, xar_cpp_render_module_env/6]).

%% Compile a `(vec ...)` match pattern into a C++20 `al_is_vec` + length check conjoined with element predicates.
xar_cpp_pat_vec(Pats, Idx, N, Scrut, Env, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true ->
            Hdr = ("al_is_vec(" ++ Scrut ++ ") && (al_len(" ++ Scrut ++ ") == " ++ xar_cpp_int_lit(N) ++ ")"),
            ("(" ++ string_join(al_cons(Hdr, lists:reverse(Acc)), " && ") ++ ")");
        false ->
            xar_cpp_pat_vec(
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                N,
                Scrut,
                Env,
                Stbl,
                al_cons(xar_cpp_pat_cond(al_car(Pats), ("al_at_c<" ++ al_str(Idx) ++ ">(" ++ Scrut ++ ")"), Env, Stbl), Acc)
            )
    end.

%% Check whether a C++20 scrutinee variable has a known static `std::variant` ADT type owning variant `hn`.
xar_cpp_scrut_is_variant_p(Scrut, Hn, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            {values, Ak, _Bk, _M, _Tm} = xar_resolve_adt_var(Hn, Env, Stbl),
            AdtTname = case (Ak =:= nil orelse Ak =:= []) of
                true -> nil;
                false -> maps:get(("__cpp_vowner_" ++ Ak), Stbl, nil)
            end,
            Lt = maps:get(("__cpp_ltype_" ++ Scrut), Stbl, nil),
            case is_list(AdtTname) of
                true ->
                    case is_list(Lt) of
                        true ->
                            case (not maps:is_key(("__cpp_single_" ++ Ak), Stbl)) of
                                true ->
                                    xar_cpp_type_matches_p(Lt, AdtTname);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Format a C++20 field access over a pointer `v->field` or value `v.field`.
xar_cpp_field_access(Base, IsPtr, RawField, Kw) ->
    (Base ++ case al_truthy(IsPtr) of
    true -> "->";
    false -> "."
end ++ xar_cpp_sanitize_ident(RawField, Kw)).

%% Test whether field `raw-field` on struct/variant `hn` was boxed in `AlBox<T>` during prescan.
xar_cpp_pat_field_boxed_p(Hn, RawField, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (Hn =:= nil orelse Hn =:= [])) of
        true -> nil;
        false ->
            Bx = maps:get("__cpp_acc_boxed", Stbl, nil),
            case (Bx =:= nil orelse Bx =:= []) of
                true -> nil;
                false ->
                    Flow = string:lowercase(RawField),
                    Cm = xar_env_curmod(Env),
                    {values, Tmod, Mem} = xar_resolve_mod_sym(Hn, true, Env, Stbl),
                    Base = case (not (Tmod =:= nil orelse Tmod =:= [])) of
                        true -> (Tmod ++ "/" ++ string:lowercase(Mem) ++ "-" ++ Flow);
                        false -> (string:lowercase(Hn) ++ "-" ++ Flow)
                    end,
                    CmKey = case ((not (Tmod =:= nil orelse Tmod =:= [])) orelse (Cm =:= nil orelse Cm =:= [])) of
                        true -> nil;
                        false -> (Cm ++ "/" ++ Base)
                    end,
                    (maps:is_key(Base, Bx) orelse
                        ((not (CmKey =:= nil orelse CmKey =:= [])) andalso maps:is_key(CmKey, Bx)))
            end
    end.

%% Compile struct/ADT pattern sub-patterns into C++20 field predicates over a bound pointer or direct struct.
xar_cpp_pat_struct_fields_direct(Fields, Args, Base, IsPtr, Env, Stbl, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            Facc = xar_cpp_field_access(Base, IsPtr, al_str(al_car(Fields)), xar_cpp_stbl_kw(Stbl)),
            Sub = xar_cpp_pat_cond(al_car(Args), Facc, Env, Stbl),
            xar_cpp_pat_struct_fields_direct(
                al_cdr(Fields),
                al_cdr(Args),
                Base,
                IsPtr,
                Env,
                Stbl,
                case (Sub =:= "true") of
                    true -> Acc;
                    false -> al_cons(Sub, Acc)
                end
            )
    end.

%% Compile a nested struct/ADT variant pattern into a C++20 `al_get_if<T>` predicate conjoined with field predicates.
xar_cpp_pat_struct(Hn, Fields, Args, Scrut, Env, Stbl) ->
    Kw = xar_cpp_stbl_kw(Stbl),
    Sname = xar_cpp_pat_struct_name(Hn, Scrut, Env, Stbl, Kw),
    IsSingle = xar_cpp_single_adt_p(Hn, Env, Stbl),
    Direct = case al_truthy(IsSingle) of
        true ->
            xar_cpp_scrut_is_struct_p(Scrut, Sname, Stbl);
        false -> nil
    end,
    UseStd = xar_cpp_scrut_is_variant_p(Scrut, Hn, Env, Stbl),
    GetExpr = case al_truthy(UseStd) of
        true -> ("std::get_if<" ++ Sname ++ ">(&" ++ Scrut ++ ")");
        false -> ("al_get_if<" ++ Sname ++ ">(" ++ Scrut ++ ")")
    end,
    Hdr = case al_truthy(Direct) of
        true -> "true";
        false -> ("(" ++ GetExpr ++ " != nullptr)")
    end,
    Base = case al_truthy(Direct) of
        true -> Scrut;
        false -> ("(*" ++ GetExpr ++ ")")
    end,
    Subs = xar_cpp_pat_struct_fields_direct(Fields, Args, Base, nil, Env, Stbl, nil),
    case (Subs =:= nil orelse Subs =:= []) of
        true -> Hdr;
        false -> case al_truthy(Direct) of
            true -> case al_null(al_cdr(Subs)) of
                true -> al_car(Subs);
                false -> ("(" ++ string_join(Subs, " && ") ++ ")")
            end;
            false -> ("(" ++ string_join(al_cons(Hdr, Subs), " && ") ++ ")")
        end
    end.

%% Compile a quoted literal pattern into a C++20 equality test.
xar_cpp_pat_quote_eq(Q, Scrut) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> ("al_is_null(" ++ Scrut ++ ")");
        false -> case (Q =:= true) of
            true -> ("al_eq(" ++ Scrut ++ ", true)");
            false -> case (is_number(Q) orelse al_truthy(xar_finite_f64_p(Q)) orelse is_list(Q) orelse is_atom(Q)) of
                true -> ("al_eq(" ++ Scrut ++ ", " ++ xar_cpp_render_quote(Q) ++ ")");
                false -> ("al_equal(" ++ Scrut ++ ", " ++ xar_cpp_render_quote(Q) ++ ")")
            end
        end
    end.

%% Compile a single Alien `match` pattern into a C++20 boolean predicate expression over `scrut`, using `al_eq` for literal arms.
xar_cpp_pat_cond(Pat, Scrut, Env, Stbl) ->
    NullFn = case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
        al_truthy(maps:get(("__cpp_is_list_" ++ Scrut), Stbl, nil))) of
        true -> "al_list_empty(";
        false -> "al_is_null("
    end,
    case (Pat =:= nil orelse Pat =:= []) of
        true -> (NullFn ++ Scrut ++ ")");
        false -> case (Pat =:= true) of
            true -> ("al_eq(" ++ Scrut ++ ", true)");
            false -> case is_number(Pat) of
                true -> ("al_eq(" ++ Scrut ++ ", " ++ xar_cpp_int_lit(Pat) ++ ")");
                false -> case is_float(Pat) of
                    true -> case al_truthy(xar_finite_f64_p(Pat)) of
                        true -> ("al_eq(" ++ Scrut ++ ", " ++ xar_cpp_f64_lit(Pat) ++ ")");
                        false -> ("al_equal(" ++ Scrut ++ ", " ++ xar_cpp_f64_lit(Pat) ++ ")")
                    end;
                    false -> case is_list(Pat) of
                        true -> ("al_equal(" ++ Scrut ++ ", " ++ xar_cpp_escape_str(Pat) ++ ")");
                        false -> case is_atom(Pat) of
                            true -> Nm = al_str(Pat),
                            case (Nm =:= "nil") of
                                true -> (NullFn ++ Scrut ++ ")");
                                false -> case (Nm =:= "t") of
                                    true -> ("al_eq(" ++ Scrut ++ ", true)");
                                    false -> case al_truthy(xar_cpp_keyword_sym_p(Nm)) of
                                        true -> ("al_eq(" ++ Scrut ++ ", al_sym(" ++ xar_cpp_escape_str(Nm) ++ "))");
                                        false -> case al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl)) of
                                            true -> xar_cpp_pat_struct(Nm, nil, nil, Scrut, Env, Stbl);
                                            false -> "true"
                                        end
                                    end
                                end
                            end;
                            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                                true -> "true";
                                false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                                    true -> case al_null(al_car(al_cdr(Pat))) of
                                        true -> (NullFn ++ Scrut ++ ")");
                                        false -> xar_cpp_pat_quote_eq(al_car(al_cdr(Pat)), Scrut)
                                    end;
                                    false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= '__xa_vec_lit')) of
                                        true -> ("al_equal(" ++ Scrut ++ ", " ++ xar_cpp_render_quote(Pat) ++ ")");
                                        false -> case is_atom(al_car(Pat)) of
                                            true -> Hn = al_str(al_car(Pat)),
                                            Args = al_cdr(Pat),
                                            case (Hn =:= "or") of
                                                true -> xar_cpp_pat_or(Args, Scrut, Env, Stbl, nil);
                                                false -> case (Hn =:= "cons") of
                                                    true -> case (xar_proper_list_len(Args) =:= 2) of
                                                        true -> ("(al_is_pair(" ++ Scrut ++ ") && " ++ xar_cpp_pat_cond(al_car(Args), ("al_head(" ++ Scrut ++ ")"), Env, Stbl) ++ " && " ++ xar_cpp_pat_cond(al_car(al_cdr(Args)), ("al_tail(" ++ Scrut ++ ")"), Env, Stbl) ++ ")");
                                                        false -> "false"
                                                    end;
                                                    false -> case (Hn =:= "list") of
                                                        true -> xar_cpp_pat_list(Args, Scrut, Env, Stbl);
                                                        false -> case (Hn =:= "vec") of
                                                            true -> xar_cpp_pat_vec(Args, 0, xar_proper_list_len(Args), Scrut, Env, Stbl, nil);
                                                            false -> case al_truthy(xar_stbl_has_in_p(Hn, Env, Stbl)) of
                                                                true -> xar_cpp_pat_struct(Hn, xar_stbl_get_fields_in(Hn, Env, Stbl), Args, Scrut, Env, Stbl);
                                                                false -> "false"
                                                            end
                                                        end
                                                    end
                                                end
                                            end;
                                            false -> "false"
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

%% Collect pattern variable bindings from a `(vec ...)` pattern using indexed `al_at_c<idx>(scrut)` accessors.
xar_cpp_pat_collect_vec_binds(Pats, Idx, Access, Env, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> Acc;
        false ->
            xar_cpp_pat_collect_vec_binds(
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                Access,
                Env,
                Stbl,
                xar_cpp_pat_collect_binds(
                    al_car(Pats),
                    ("al_at_c<" ++ al_str(Idx) ++ ">(" ++ Access ++ ")"),
                    Env,
                    Stbl,
                    Acc
                )
            )
    end.

%% Collect pattern variable bindings from struct/ADT fields over a bound pointer (`v->f`) or value (`v.f`), marking boxed fields.
xar_cpp_pat_collect_struct_binds_direct(Hn, Fields, Args, Base, IsPtr, Env, Stbl, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Acc;
        false ->
            Fraw = al_str(al_car(Fields)),
            Facc = xar_cpp_field_access(Base, IsPtr, Fraw, xar_cpp_stbl_kw(Stbl)),
            P = al_car(Args),
            Acc2 = case (is_atom(P) andalso
                (not (al_str(P) =:= "_")) andalso
                (not (al_str(P) =:= "nil")) andalso
                (not (al_str(P) =:= "t")) andalso
                (not al_truthy(xar_cpp_keyword_sym_p(al_str(P)))) andalso
                (not al_truthy(xar_adt_zero_field_in_p(P, Env, Stbl)))) of
                true -> al_cons(al_vec([P, Facc, xar_cpp_pat_field_boxed_p(Hn, Fraw, Env, Stbl)]), Acc);
                false -> xar_cpp_pat_collect_binds(P, Facc, Env, Stbl, Acc)
            end,
            xar_cpp_pat_collect_struct_binds_direct(
                Hn,
                al_cdr(Fields),
                al_cdr(Args),
                Base,
                IsPtr,
                Env,
                Stbl,
                Acc2
            )
    end.

%% Walk a `match` pattern and accumulate `#(var access-expr is-boxed)` triples for every non-wildcard pattern variable.
xar_cpp_pat_collect_binds(Pat, Access, Env, Stbl, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_float(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> Nm = al_str(Pat),
            case ((Nm =:= "_") orelse
                (Nm =:= "nil") orelse
                (Nm =:= "t") orelse
                al_truthy(xar_cpp_keyword_sym_p(Nm)) orelse
                al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl))) of
                true -> Acc;
                false -> al_cons(al_vec([Pat, Access, nil]), Acc)
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> Acc;
                false -> case (is_atom(al_car(Pat)) andalso
                    ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit') orelse (al_car(Pat) =:= 'or'))) of
                    true -> Acc;
                    false -> case is_atom(al_car(Pat)) of
                        true -> Hn = al_str(al_car(Pat)),
                        Args = al_cdr(Pat),
                        case ((Hn =:= "cons") andalso (xar_proper_list_len(Args) =:= 2)) of
                            true -> xar_cpp_pat_collect_binds(
                                al_car(al_cdr(Args)),
                                ("al_tail(" ++ Access ++ ")"),
                                Env,
                                Stbl,
                                xar_cpp_pat_collect_binds(al_car(Args), ("al_head(" ++ Access ++ ")"), Env, Stbl, Acc)
                            );
                            false -> case (Hn =:= "list") of
                                true -> xar_cpp_pat_collect_list_binds(Args, Access, Env, Stbl, Acc);
                                false -> case (Hn =:= "vec") of
                                    true -> xar_cpp_pat_collect_vec_binds(Args, 0, Access, Env, Stbl, Acc);
                                    false -> case al_truthy(xar_stbl_has_in_p(Hn, Env, Stbl)) of
                                        true -> Sname = xar_cpp_pat_struct_name(Hn, Access, Env, Stbl, xar_cpp_stbl_kw(Stbl)),
                                        IsSingle = xar_cpp_single_adt_p(Hn, Env, Stbl),
                                        Direct = case al_truthy(IsSingle) of
                                            true ->
                                                xar_cpp_scrut_is_struct_p(Access, Sname, Stbl);
                                            false -> nil
                                        end,
                                        UseStd = xar_cpp_scrut_is_variant_p(Access, Hn, Env, Stbl),
                                        Base = case al_truthy(Direct) of
                                            true -> Access;
                                            false -> case al_truthy(UseStd) of
                                                true -> ("(*std::get_if<" ++ Sname ++ ">(&" ++ Access ++ "))");
                                                false -> ("(*al_get_if<" ++ Sname ++ ">(" ++ Access ++ "))")
                                            end
                                        end,
                                        xar_cpp_pat_collect_struct_binds_direct(
                                            Hn,
                                            xar_stbl_get_fields_in(Hn, Env, Stbl),
                                            Args,
                                            Base,
                                            nil,
                                            Env,
                                            Stbl,
                                            Acc
                                        );
                                        false -> Acc
                                    end
                                end
                            end
                        end;
                        false -> Acc
                    end
                end
            end
        end
    end.

%% Test whether raw symbol name starts with `_` (intentional unused binder convention) so C++20 emits `[[maybe_unused]]`.
xar_cpp_under_prefixed_p(Sym) ->
    case is_atom(Sym) of
        true ->
            begin
                S = al_str(Sym),
                ((al_len(S) > 1) andalso (al_at(S, 0) =:= 95))
            end;
        false -> nil
    end.

%% Emit pattern variable bindings for a C++20 `match` arm, unwrapping `AlBox<std::variant<...>>` via `al_unbox` and respecting `setq` mutability and `[[maybe_unused]]`.
xar_cpp_emit_pat_binds(Bnds, Lvl, Env, Stbl, BodyRefs, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Env, Stbl, bytes_concat(lists:reverse(Acc))};
        false ->
            B = al_car(Bnds),
            Sym = al_at(B, 0),
            Rhs0 = al_at(B, 1),
            IsBox = al_at(B, 2),
            Rhs = case al_truthy(IsBox) of
                true -> ("al_unbox(" ++ Rhs0 ++ ")");
                false -> Rhs0
            end,
            Pad = xar_cpp_indent(Lvl),
            IsMut = xar_cpp_sym_mut_in_p(Sym, Stbl),
            IsUnused = case xar_cpp_under_prefixed_p(Sym) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((not (BodyRefs =:= nil orelse BodyRefs =:= [])) andalso
                        is_atom(Sym) andalso
                        (not maps:is_key(al_str(Sym), BodyRefs)))
            end,
            MuPfx = case al_truthy(IsUnused) of
                true -> "[[maybe_unused]] ";
                false -> ""
            end,
            CPfx = case al_truthy(IsMut) of
                true -> "";
                false -> "const "
            end,
            {values, Nm, Env2} = xar_cpp_env_alloc(Sym, Env),
            Stbl2 = case (al_truthy(IsBox) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
                true -> al_put(Stbl, ("__cpp_ltype_" ++ Nm), "AlBox<>");
                false -> Stbl
            end,
            xar_cpp_emit_pat_binds(
                al_cdr(Bnds),
                Lvl,
                Env2,
                Stbl2,
                BodyRefs,
                al_cons((Pad ++ MuPfx ++ CPfx ++ "auto " ++ Nm ++ " = " ++ Rhs ++ ";\n"), Acc)
            )
    end.

%% Inspect whether a top-level `match` pattern is a direct struct or ADT variant pattern for `std::get_if`/`al_get_if`.
xar_cpp_match_struct_pat_info(Pat, Scrut, Env, Stbl) ->
    Kw = xar_cpp_stbl_kw(Stbl),
    case (is_atom(Pat) andalso al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl))) of
        true -> Hn = al_str(Pat),
        Sname = xar_cpp_pat_struct_name(Hn, Scrut, Env, Stbl, Kw),
        IsSingle = xar_cpp_single_adt_p(Hn, Env, Stbl),
        Direct = case al_truthy(IsSingle) of
            true ->
                xar_cpp_scrut_is_struct_p(Scrut, Sname, Stbl);
            false -> nil
        end,
        UseStd = xar_cpp_scrut_is_variant_p(Scrut, Hn, Env, Stbl),
        {values, true, Hn, Sname, nil, nil, Direct, UseStd};
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            is_atom(al_car(Pat)) andalso
            al_truthy(xar_stbl_has_in_p(al_str(al_car(Pat)), Env, Stbl))) of
            true -> Hn_1 = al_str(al_car(Pat)),
            Sname_1 = xar_cpp_pat_struct_name(Hn_1, Scrut, Env, Stbl, Kw),
            Fields = xar_stbl_get_fields_in(Hn_1, Env, Stbl),
            IsSingle_1 = xar_cpp_single_adt_p(Hn_1, Env, Stbl),
            Direct_1 = case al_truthy(IsSingle_1) of
                true ->
                    xar_cpp_scrut_is_struct_p(Scrut, Sname_1, Stbl);
                false -> nil
            end,
            UseStd_1 = xar_cpp_scrut_is_variant_p(Scrut, Hn_1, Env, Stbl),
            {values, true, Hn_1, Sname_1, Fields, al_cdr(Pat), Direct_1, UseStd_1};
            false -> {values, nil, nil, nil, nil, nil, nil, nil}
        end
    end.

%% Non-truncating whitespace flattener for inline C++20 guard lambdas that preserves spaces inside string literals.
xar_cpp_flatten_ws_loop(S, I, N, Seg, InStr, Esc, InWs, Acc) ->
    case (I >= N) of
        true ->
            Acc2 = case ((not al_truthy(InWs)) andalso (I > Seg)) of
                true -> al_cons(al_sub(S, Seg, I), Acc);
                false -> Acc
            end,
            Acc3 = case ((is_list(Acc2) andalso Acc2 =/= []) andalso (al_car(Acc2) =:= " ")) of
                true -> al_cdr(Acc2);
                false -> Acc2
            end,
            bytes_concat(lists:reverse(Acc3));
        false ->
            Cc = al_at(S, I),
            case al_truthy(InStr) of
                true -> case al_truthy(Esc) of
                    true -> xar_cpp_flatten_ws_loop(S, al_wrap((I + 1)), N, Seg, true, nil, nil, Acc);
                    false -> case (Cc =:= 92) of
                        true -> xar_cpp_flatten_ws_loop(S, al_wrap((I + 1)), N, Seg, true, true, nil, Acc);
                        false -> case (Cc =:= 34) of
                            true -> xar_cpp_flatten_ws_loop(S, al_wrap((I + 1)), N, Seg, nil, nil, nil, Acc);
                            false -> xar_cpp_flatten_ws_loop(S, al_wrap((I + 1)), N, Seg, true, nil, nil, Acc)
                        end
                    end
                end;
                false -> case (Cc =:= 34) of
                    true -> xar_cpp_flatten_ws_loop(S, al_wrap((I + 1)), N, Seg, true, nil, nil, Acc);
                    false -> case ((Cc =:= 10) orelse (Cc =:= 13)) of
                        true -> Acc2_1 = case ((not al_truthy(InWs)) andalso (I > Seg)) of
                            true -> al_cons(al_sub(S, Seg, I), Acc);
                            false -> Acc
                        end,
                        Acc3_1 = case (al_truthy(InWs) orelse (Acc2_1 =:= nil orelse Acc2_1 =:= [])) of
                            true -> Acc2_1;
                            false -> al_cons(" ", Acc2_1)
                        end,
                        xar_cpp_flatten_ws_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), nil, nil, true, Acc3_1);
                        false -> case (al_truthy(InWs) andalso ((Cc =:= 32) orelse (Cc =:= 9))) of
                            true -> xar_cpp_flatten_ws_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), nil, nil, true, Acc);
                            false -> xar_cpp_flatten_ws_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                case al_truthy(InWs) of
                                    true -> I;
                                    false -> Seg
                                end,
                                nil,
                                nil,
                                nil,
                                Acc
                            )
                        end
                    end
                end
            end
    end.

%% Flatten multi-line C++20 statements onto a single line without any length truncation.
xar_cpp_flatten_ws(S) ->
    xar_cpp_flatten_ws_loop(S, 0, al_len(S), 0, nil, nil, true, nil).

%% Render a `:when` guard expression with pattern bindings available inside a non-truncating C++20 IIFE predicate.
xar_cpp_render_guard_with_binds(Guard, Bnds, Env, Stbl) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xar_cpp_render_cond(Guard, Env, Stbl);
        false ->
            Grefs = xar_cpp_collect_form_refs(Guard, #{}),
            Cap = xar_cpp_cap_ref(Stbl),
            StblIn = xar_cpp_stbl_in_fn(Stbl),
            {values, Env2, Stbl2, BndS} = xar_cpp_emit_pat_binds(Bnds, 0, Env, StblIn, Grefs, nil),
            Gstr = xar_cpp_render_cond(Guard, Env2, Stbl2),
            (Cap ++ "() -> bool { " ++ xar_cpp_flatten_ws(BndS) ++ " return " ++ Gstr ++ "; }()")
    end.

%% Emit a C++20 fallback statement when a `match`, `cond`, or `if` block ends without matching in return mode.
xar_cpp_emit_nil_fallback(Mode, Lvl, Env, Stbl, _MultiRet) ->
    Pad = xar_cpp_indent(Lvl),
    Rty0 = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__cpp_cur_ret_ty", Stbl, nil)
    end,
    Rty = xar_cpp_resolve_alias(Rty0, Env, Stbl),
    case (Mode =:= "void") of
        true -> "";
        false -> case (is_list(Rty) andalso al_truthy(string_eq_at(Rty, 0, "std::optional<"))) of
            true -> (Pad ++ "return std::nullopt;\n");
            false -> case (is_list(Rty) andalso (Rty =:= "bool")) of
                true -> (Pad ++ "return false;\n");
                false -> case (Mode =:= "ret-typed") of
                    true -> (Pad ++ "return {};\n");
                    false -> (Pad ++ "return nullptr;\n")
                end
            end
        end
    end.

%% Emit C++20 `if` arms for expanded alternatives of a guarded `(or ...)` pattern.
xar_cpp_render_match_or_guarded(Scrut, Alts, Guard, Body, Rem, Mode, Lvl, Env, Stbl, First, IsAdt, MultiRet, DoneVar, PrevConds, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true ->
            Acc2 = case al_truthy(First) of
                true -> Acc;
                false -> al_cons((xar_cpp_indent(Lvl) ++ "}\n"), Acc)
            end,
            xar_cpp_render_match_clauses_loop(Scrut, Rem, Mode, Lvl, Env, Stbl, IsAdt, MultiRet, DoneVar, Acc2);
        false ->
            Pat = al_car(Alts),
            IsWild = case (Pat =:= '_') of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
            end,
            CondBase = case al_truthy(IsWild) of
                true -> "true";
                false -> xar_cpp_pat_cond(Pat, Scrut, Env, Stbl)
            end,
            BaseTrue = (CondBase =:= "true"),
            Pad = xar_cpp_indent(Lvl),
            Bnds = case al_truthy(IsWild) of
                true -> nil;
                false -> lists:reverse(xar_cpp_pat_collect_binds(Pat, Scrut, Env, Stbl, nil))
            end,
            Brefs = xar_cpp_collect_form_refs(Body, #{}),
            {values, Env2, Stbl2, BndS} = xar_cpp_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, Stbl, Brefs, nil),
            Gstr = xar_cpp_render_guard_with_binds(Guard, Bnds, Env, Stbl),
            C1 = case al_truthy(BaseTrue) of
                true -> Gstr;
                false -> (CondBase ++ " && " ++ Gstr)
            end,
            C2 = xar_prepend_prev_negs(PrevConds, C1, "go"),
            C3 = case (DoneVar =:= nil orelse DoneVar =:= []) of
                true -> C2;
                false -> ("!" ++ DoneVar ++ " && (" ++ C2 ++ ")")
            end,
            CondS = xar_indent_cont(C3, Pad),
            Mark = case (DoneVar =:= nil orelse DoneVar =:= []) of
                true -> "";
                false -> (xar_cpp_indent(al_wrap((Lvl + 1))) ++ DoneVar ++ " = true;\n")
            end,
            Bstr = xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2, Stbl2, MultiRet, nil),
            Hdr = (Pad ++ case al_truthy(First) of
    true -> "if (";
    false -> "} else if ("
end ++ CondS ++ ") {\n"),
            xar_cpp_render_match_or_guarded(
                Scrut,
                al_cdr(Alts),
                Guard,
                Body,
                Rem,
                Mode,
                Lvl,
                Env,
                Stbl,
                nil,
                IsAdt,
                MultiRet,
                DoneVar,
                al_cons(CondBase, PrevConds),
                [Bstr | [Mark | [BndS | al_cons(Hdr, Acc)]]]
            )
    end.

%% Check whether any clause in a `match` clause list carries a `:when` guard (used to add `done` flag in void mode).
xar_cpp_match_has_guard_p(Clauses) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> nil;
        false -> case (not al_pairp(al_car(Clauses))) of
            true -> xar_cpp_match_has_guard_p(al_cdr(Clauses));
            false -> {values, _P, HasG, _G, _B} = xar_split_match_clause(al_car(Clauses)),
            case al_truthy(HasG) of
                true -> true;
                false -> xar_cpp_match_has_guard_p(al_cdr(Clauses))
            end
        end
    end.

%% Emit sequential C++20 `if` blocks for `match` clauses using `std::get_if<...>(&scrut)` / `al_get_if<...>(scrut)`.
xar_cpp_render_match_clauses_loop(Scrut, Clauses, Mode, Lvl, Env, Stbl, IsAdt, MultiRet, DoneVar, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> bytes_concat(lists:reverse(al_cons(xar_cpp_emit_nil_fallback(Mode, Lvl, Env, Stbl, MultiRet), Acc)));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_cpp_render_match_clauses_loop(Scrut, Rem, Mode, Lvl, Env, Stbl, IsAdt, MultiRet, DoneVar, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    case al_truthy(xar_pat_has_or_binds_in_p(Pat, Env, Stbl)) of
                        true ->
                            Alts = xar_pat_expand_ors_in(Pat, Env, Stbl),
                            case al_truthy(HasG) of
                                true ->
                                    xar_cpp_render_match_or_guarded(
                                        Scrut,
                                        Alts,
                                        Guard,
                                        Body,
                                        Rem,
                                        Mode,
                                        Lvl,
                                        Env,
                                        Stbl,
                                        true,
                                        IsAdt,
                                        MultiRet,
                                        DoneVar,
                                        nil,
                                        Acc
                                    );
                                false ->
                                    xar_cpp_render_match_clauses_loop(
                                        Scrut,
                                        xar_or_plain_clauses(Alts, Body, Rem),
                                        Mode,
                                        Lvl,
                                        Env,
                                        Stbl,
                                        IsAdt,
                                        MultiRet,
                                        DoneVar,
                                        Acc
                                    )
                            end;
                        false ->
                            IsWild = case (Pat =:= '_') of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
                            end,
                            Pad = xar_cpp_indent(Lvl),
                            Pad1 = xar_cpp_indent(al_wrap((Lvl + 1))),
                            Pad2 = xar_cpp_indent(al_wrap((Lvl + 2))),
                            Mark1 = case (DoneVar =:= nil orelse DoneVar =:= []) of
                                true -> "";
                                false -> (Pad1 ++ DoneVar ++ " = true;\n")
                            end,
                            Mark2 = case (DoneVar =:= nil orelse DoneVar =:= []) of
                                true -> "";
                                false -> (Pad2 ++ DoneVar ++ " = true;\n")
                            end,
                            DonePfx = case (DoneVar =:= nil orelse DoneVar =:= []) of
                                true -> "";
                                false -> ("!" ++ DoneVar ++ " && ")
                            end,
                            Brefs = case al_truthy(IsWild) of
                                true -> #{};
                                false -> case al_truthy(HasG) of
                                    true -> xar_cpp_collect_form_refs(Guard, xar_cpp_collect_form_refs(Body, #{}));
                                    false -> xar_cpp_collect_form_refs(Body, #{})
                                end
                            end,
                            {values, IsSp, SpHn, Sname, Fields, Pargs, Direct, UseStd} = case al_truthy(IsWild) of
                                true -> {values, nil, nil, nil, nil, nil, nil, nil};
                                false -> xar_cpp_match_struct_pat_info(Pat, Scrut, Env, Stbl)
                            end,
                            case al_truthy(IsSp) of
                                true -> case al_truthy(Direct) of
                                    true ->
                                        SubConds = xar_cpp_pat_struct_fields_direct(Fields, Pargs, Scrut, nil, Env, Stbl, nil),
                                        Bnds = lists:reverse(xar_cpp_pat_collect_struct_binds_direct(SpHn, Fields, Pargs, Scrut, nil, Env, Stbl, nil)),
                                        case ((SubConds =:= nil orelse SubConds =:= []) andalso
                                            (not al_truthy(HasG)) andalso
                                            (DoneVar =:= nil orelse DoneVar =:= [])) of
                                            true -> {values, Env2, Stbl2, Bs0} = xar_cpp_emit_pat_binds(Bnds, Lvl, Env, Stbl, Brefs, nil),
                                            B0 = xar_cpp_render_stmts(Body, Mode, Lvl, Env2, Stbl2, MultiRet, nil),
                                            bytes_concat(lists:reverse([B0 | al_cons(Bs0, Acc)]));
                                            false -> SubC = case (SubConds =:= nil orelse SubConds =:= []) of
                                                true -> "true";
                                                false -> string_join(SubConds, " && ")
                                            end,
                                            FullC = case (DoneVar =:= nil orelse DoneVar =:= []) of
                                                true -> SubC;
                                                false -> case (SubC =:= "true") of
                                                    true -> ("!" ++ DoneVar);
                                                    false -> ("!" ++ DoneVar ++ " && (" ++ SubC ++ ")")
                                                end
                                            end,
                                            {values, Env2_1, Stbl2_1, BndS} = xar_cpp_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, Stbl, Brefs, nil),
                                            Inner = case al_truthy(HasG) of
                                                true ->
                                                    Gstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(Guard, Env2_1, Stbl2_1)), Pad1),
                                                    Bstr = xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 2)), Env2_1, Stbl2_1, MultiRet, nil),
                                                    (BndS ++ Pad1 ++ "if (" ++ Gstr ++ ") {\n" ++ Mark2 ++ Bstr ++ Pad1 ++ "}\n");
                                                false -> (BndS ++ Mark1 ++ xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2_1, Stbl2_1, MultiRet, nil))
                                            end,
                                            Blk = (Pad ++ "if (" ++ xar_indent_cont(FullC, Pad) ++ ") {\n" ++ Inner ++ Pad ++ "}\n"),
                                            xar_cpp_render_match_clauses_loop(
                                                Scrut,
                                                Rem,
                                                Mode,
                                                Lvl,
                                                Env,
                                                Stbl,
                                                IsAdt,
                                                MultiRet,
                                                DoneVar,
                                                al_cons(Blk, Acc)
                                            )
                                        end;
                                    false ->
                                        {values, Sv, EnvS} = xar_cpp_env_alloc(xar_v, Env),
                                        GetCall = case al_truthy(UseStd) of
                                            true -> ("std::get_if<" ++ Sname ++ ">(&" ++ Scrut ++ ")");
                                            false -> ("al_get_if<" ++ Sname ++ ">(" ++ Scrut ++ ")")
                                        end,
                                        SubConds_1 = xar_cpp_pat_struct_fields_direct(Fields, Pargs, Sv, true, Env, Stbl, nil),
                                        Bnds_1 = lists:reverse(xar_cpp_pat_collect_struct_binds_direct(SpHn, Fields, Pargs, Sv, true, Env, Stbl, nil)),
                                        NeedVoid = ((SubConds_1 =:= nil orelse SubConds_1 =:= []) andalso (Bnds_1 =:= nil orelse Bnds_1 =:= [])),
                                        CondTail = case ((DoneVar =:= nil orelse DoneVar =:= []) andalso (SubConds_1 =:= nil orelse SubConds_1 =:= [])) of
                                            true -> "";
                                            false -> case (SubConds_1 =:= nil orelse SubConds_1 =:= []) of
                                                true -> ("; !" ++ DoneVar ++ " && " ++ Sv ++ " != nullptr");
                                                false -> ("; " ++ DonePfx ++ Sv ++ " != nullptr && " ++ case al_null(al_cdr(SubConds_1)) of
    true -> al_car(SubConds_1);
    false -> ("(" ++ string_join(SubConds_1, " && ") ++ ")")
end)
                                            end
                                        end,
                                        Hdr = (Pad ++ "if (const auto* " ++ Sv ++ " = " ++ GetCall ++ CondTail ++ ") {\n"),
                                        {values, Env2_2, Stbl2_2, BndS_1} = xar_cpp_emit_pat_binds(Bnds_1, al_wrap((Lvl + 1)), EnvS, Stbl, Brefs, nil),
                                        Vvoid = case al_truthy(NeedVoid) of
                                            true -> (Pad1 ++ "(void)" ++ Sv ++ ";\n");
                                            false -> ""
                                        end,
                                        Inner_1 = case al_truthy(HasG) of
                                            true ->
                                                Gstr_1 = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(Guard, Env2_2, Stbl2_2)), Pad1),
                                                Bstr_1 = xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 2)), Env2_2, Stbl2_2, MultiRet, nil),
                                                (Vvoid ++ BndS_1 ++ Pad1 ++ "if (" ++ Gstr_1 ++ ") {\n" ++ Mark2 ++ Bstr_1 ++ Pad1 ++ "}\n");
                                            false -> (Vvoid ++ BndS_1 ++ Mark1 ++ xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2_2, Stbl2_2, MultiRet, nil))
                                        end,
                                        Blk_1 = (Hdr ++ Inner_1 ++ Pad ++ "}\n"),
                                        xar_cpp_render_match_clauses_loop(
                                            Scrut,
                                            Rem,
                                            Mode,
                                            Lvl,
                                            Env,
                                            Stbl,
                                            IsAdt,
                                            MultiRet,
                                            DoneVar,
                                            al_cons(Blk_1, Acc)
                                        )
                                end;
                                false -> CondBase = case al_truthy(IsWild) of
                                    true -> "true";
                                    false -> xar_cpp_pat_cond(Pat, Scrut, Env, Stbl)
                                end,
                                BaseTrue = (CondBase =:= "true"),
                                Bnds_2 = case al_truthy(IsWild) of
                                    true -> nil;
                                    false -> lists:reverse(xar_cpp_pat_collect_binds(Pat, Scrut, Env, Stbl, nil))
                                end,
                                case (al_truthy(BaseTrue) andalso
                                    (not al_truthy(HasG)) andalso
                                    (DoneVar =:= nil orelse DoneVar =:= [])) of
                                    true -> {values, Env2_3, Stbl2_3, Bs0_1} = xar_cpp_emit_pat_binds(Bnds_2, Lvl, Env, Stbl, Brefs, nil),
                                    B0_1 = xar_cpp_render_stmts(Body, Mode, Lvl, Env2_3, Stbl2_3, MultiRet, nil),
                                    bytes_concat(lists:reverse([B0_1 | al_cons(Bs0_1, Acc)]));
                                    false -> case (al_truthy(BaseTrue) andalso (not al_truthy(HasG))) of
                                        true -> {values, Env2_4, Stbl2_4, BndS_2} = xar_cpp_emit_pat_binds(Bnds_2, al_wrap((Lvl + 1)), Env, Stbl, Brefs, nil),
                                        Bstr_2 = xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2_4, Stbl2_4, MultiRet, nil),
                                        Blk_2 = (Pad ++ "if (!" ++ DoneVar ++ ") {\n" ++ BndS_2 ++ Mark1 ++ Bstr_2 ++ Pad ++ "}\n"),
                                        bytes_concat(lists:reverse(al_cons(Blk_2, Acc)));
                                        false -> case al_truthy(BaseTrue) of
                                            true -> {values, Env2_5, Stbl2_5, BndS_3} = xar_cpp_emit_pat_binds(Bnds_2, al_wrap((Lvl + 1)), Env, Stbl, Brefs, nil),
                                            Gstr_2 = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(Guard, Env2_5, Stbl2_5)), Pad1),
                                            Bstr_3 = xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 2)), Env2_5, Stbl2_5, MultiRet, nil),
                                            Blk_3 = case (DoneVar =:= nil orelse DoneVar =:= []) of
                                                true -> (Pad ++ "{\n" ++ BndS_3 ++ Pad1 ++ "if (" ++ Gstr_2 ++ ") {\n" ++ Bstr_3 ++ Pad1 ++ "}\n" ++ Pad ++ "}\n");
                                                false -> (Pad ++ "if (!" ++ DoneVar ++ ") {\n" ++ BndS_3 ++ Pad1 ++ "if (" ++ Gstr_2 ++ ") {\n" ++ Mark2 ++ Bstr_3 ++ Pad1 ++ "}\n" ++ Pad ++ "}\n")
                                            end,
                                            xar_cpp_render_match_clauses_loop(
                                                Scrut,
                                                Rem,
                                                Mode,
                                                Lvl,
                                                Env,
                                                Stbl,
                                                IsAdt,
                                                MultiRet,
                                                DoneVar,
                                                al_cons(Blk_3, Acc)
                                            );
                                            false -> FullC_1 = case (DoneVar =:= nil orelse DoneVar =:= []) of
                                                true -> CondBase;
                                                false -> ("!" ++ DoneVar ++ " && (" ++ CondBase ++ ")")
                                            end,
                                            {values, Env2_6, Stbl2_6, BndS_4} = xar_cpp_emit_pat_binds(Bnds_2, al_wrap((Lvl + 1)), Env, Stbl, Brefs, nil),
                                            Inner_2 = case al_truthy(HasG) of
                                                true ->
                                                    Gstr_3 = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(Guard, Env2_6, Stbl2_6)), Pad1),
                                                    Bstr_4 = xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 2)), Env2_6, Stbl2_6, MultiRet, nil),
                                                    (BndS_4 ++ Pad1 ++ "if (" ++ Gstr_3 ++ ") {\n" ++ Mark2 ++ Bstr_4 ++ Pad1 ++ "}\n");
                                                false -> (BndS_4 ++ Mark1 ++ xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2_6, Stbl2_6, MultiRet, nil))
                                            end,
                                            Blk_4 = (Pad ++ "if (" ++ xar_indent_cont(xar_cpp_strip_outer_parens(FullC_1), Pad) ++ ") {\n" ++ Inner_2 ++ Pad ++ "}\n"),
                                            xar_cpp_render_match_clauses_loop(
                                                Scrut,
                                                Rem,
                                                Mode,
                                                Lvl,
                                                Env,
                                                Stbl,
                                                IsAdt,
                                                MultiRet,
                                                DoneVar,
                                                al_cons(Blk_4, Acc)
                                            )
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Emit all clauses for a C++20 `match` statement, introducing a `done` flag when in void mode.
xar_cpp_render_match_clauses(Scrut, Clauses, Mode, Lvl, Env, Stbl, IsAdt, MultiRet) ->
    case ((Mode =:= "void") andalso
        (al_pairp(al_cdr(Clauses)) orelse al_truthy(xar_cpp_match_has_guard_p(Clauses)))) of
        true ->
            {values, Dv, Env2} = xar_cpp_env_alloc(xar_mdone, Env),
            (xar_cpp_indent(Lvl) ++ "bool " ++ Dv ++ " = false;\n" ++ xar_cpp_render_match_clauses_loop(Scrut, Clauses, Mode, Lvl, Env2, Stbl, IsAdt, MultiRet, Dv, nil));
        false -> xar_cpp_render_match_clauses_loop(Scrut, Clauses, Mode, Lvl, Env, Stbl, IsAdt, MultiRet, nil, nil)
    end.

%% Pre-scan an AST body once to collect every `(setq sym ...)` target symbol string into a HAMT map for O(1) mutability checks.
xar_cpp_collect_muts(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            A = al_car(Forms),
            case is_atom(A) of
                true -> case ((A =:= quote) orelse (A =:= quasiquote)) of
                    true -> Acc;
                    false -> case ((A =:= setq) andalso al_pairp(al_cdr(Forms)) andalso is_atom(al_car(al_cdr(Forms)))) of
                        true -> S = al_str(al_car(al_cdr(Forms))),
                        Acc1 = case maps:is_key(S, Acc) of
                            true -> Acc;
                            false -> al_put(Acc, S, true)
                        end,
                        xar_cpp_collect_muts(al_cdr(al_cdr(Forms)), Acc1);
                        false -> xar_cpp_collect_muts(al_cdr(Forms), Acc)
                    end
                end;
                false -> case (is_list(A) andalso A =/= []) of
                    true -> xar_cpp_collect_muts(al_cdr(Forms), xar_cpp_collect_muts(A, Acc));
                    false -> xar_cpp_collect_muts(al_cdr(Forms), Acc)
                end
            end
    end.

%% O(1) mutability lookup against the function body's pre-scanned `setq` target map stored in `stbl`.
xar_cpp_sym_mut_in_p(Sym, Stbl) ->
    case is_atom(Sym) of
        true ->
            case (not (Stbl =:= nil orelse Stbl =:= [])) of
                true ->
                    begin
                        M = maps:get("__cpp_muts", Stbl, nil),
                        ((not (M =:= nil orelse M =:= [])) andalso maps:is_key(al_str(Sym), M))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Emit a rendered C++20 expression as a `return expr;` statement or a void statement.
xar_cpp_emit_ret_str(S, Mode, Lvl, _MultiRet) ->
    Pad = xar_cpp_indent(Lvl),
    S2 = xar_indent_cont(S, Pad),
    case (Mode =:= "void") of
        true -> (Pad ++ "(void)(" ++ S2 ++ ");\n");
        false -> (Pad ++ "return " ++ S2 ++ ";\n")
    end.

%% Format a single C++20 local binding, widening mutable `nullptr` to `AlVal` and marking `_`-prefixed bindings `[[maybe_unused]]`.
xar_cpp_emit_let_line(Nm, Rstr, TyS, IsMut, IsU, IsUnused, Pad) ->
    R2 = xar_indent_cont(Rstr, Pad),
    MuPfx = case al_truthy(IsUnused) of
        true -> "[[maybe_unused]] ";
        false -> ""
    end,
    CPfx = case al_truthy(IsMut) of
        true -> "";
        false -> "const "
    end,
    Ucmt = case al_truthy(IsU) of
        true -> " // !unique";
        false -> ""
    end,
    case (Nm =:= "_") of
        true -> (Pad ++ "(void)(" ++ R2 ++ ");" ++ Ucmt ++ "\n");
        false -> case (not (TyS =:= nil orelse TyS =:= [])) of
            true -> (Pad ++ MuPfx ++ CPfx ++ TyS ++ " " ++ Nm ++ " = " ++ R2 ++ ";" ++ Ucmt ++ "\n");
            false -> case (al_truthy(IsMut) andalso (Rstr =:= "nullptr")) of
                true -> (Pad ++ MuPfx ++ "AlVal " ++ Nm ++ " = nullptr;" ++ Ucmt ++ "\n");
                false -> (Pad ++ MuPfx ++ CPfx ++ "auto " ++ Nm ++ " = " ++ R2 ++ ";" ++ Ucmt ++ "\n")
            end
        end
    end.

%% Check whether an expression is a call to a prescanned `-> (? T)` function or a `__xar_t15_call` returning `(? T)` so unannotated `let` bindings track `std::optional<>` for narrowing.
xar_cpp_expr_is_opt_call_p(E, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse
        (not ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E))))) of
        true -> nil;
        false -> case ((al_str(al_car(E)) =:= "__xar_t15_call") andalso
            al_pairp(al_cdr(E)) andalso
            al_pairp(al_car(al_cdr(E)))) of
            true -> xar_ty_opt_p(al_nth(5, al_car(al_cdr(E))));
            false -> Ofns = maps:get("__cpp_fn_opt", Stbl, nil),
            case (Ofns =:= nil orelse Ofns =:= []) of
                true -> nil;
                false ->
                    Hn = al_str(al_car(E)),
                    Cm = xar_env_curmod(Env),
                    Low = string:lowercase(Hn),
                    (((not (Cm =:= nil orelse Cm =:= [])) andalso maps:is_key((Cm ++ "/" ++ Low), Ofns)) orelse
                        maps:is_key(Low, Ofns))
            end
        end
    end.

%% Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh C++20 names.
xar_cpp_let_prep_loop(Bnds, _Body, OuterEnv, Env, Stbl, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, lists:reverse(Acc), Env, Stbl};
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            TyS = case al_truthy(HasTy) of
                true -> xar_cpp_render_type(Ty, xar_env_kw(Env), OuterEnv, Stbl);
                false -> nil
            end,
            Rstr = case (not (TyS =:= nil orelse TyS =:= [])) of
                true -> xar_cpp_render_typed_expr(Rhs, TyS, OuterEnv, Stbl);
                false -> xar_cpp_render_expr(Rhs, OuterEnv, Stbl)
            end,
            IsMut = xar_cpp_sym_mut_in_p(Sym, Stbl),
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            IsUnused = xar_cpp_under_prefixed_p(Sym),
            IsBx = case (TyS =:= nil orelse TyS =:= []) of
                true ->
                    xar_cpp_expr_is_boxed_p(Rhs, OuterEnv, Stbl);
                false -> nil
            end,
            IsOpt = case (TyS =:= nil orelse TyS =:= []) of
                true ->
                    case (not al_truthy(IsBx)) of
                        true ->
                            xar_cpp_expr_is_opt_call_p(Rhs, OuterEnv, Stbl);
                        false -> nil
                    end;
                false -> nil
            end,
            IsLst = case al_truthy(HasTy) of
                true -> xar_cpp_alien_ty_is_list_p(Ty, OuterEnv, Stbl);
                false -> xar_cpp_expr_is_list_p(Rhs, OuterEnv, Stbl)
            end,
            {values, Nm, Env2} = xar_cpp_env_alloc_wild(Sym, Env),
            Stbl1 = case ((not (Nm =:= "_")) andalso is_list(TyS) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
                true -> al_put(Stbl, ("__cpp_ltype_" ++ Nm), TyS);
                false -> case ((not (Nm =:= "_")) andalso al_truthy(IsBx) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
                    true -> al_put(Stbl, ("__cpp_ltype_" ++ Nm), "AlBox<>");
                    false -> case ((not (Nm =:= "_")) andalso al_truthy(IsOpt) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
                        true -> al_put(Stbl, ("__cpp_ltype_" ++ Nm), "std::optional<>");
                        false -> Stbl
                    end
                end
            end,
            Stbl2 = case ((not (Nm =:= "_")) andalso al_truthy(IsLst) andalso (not (Stbl1 =:= nil orelse Stbl1 =:= []))) of
                true -> al_put(Stbl1, ("__cpp_is_list_" ++ Nm), true);
                false -> Stbl1
            end,
            xar_cpp_let_prep_loop(
                al_cdr(Bnds),
                _Body,
                OuterEnv,
                Env2,
                Stbl2,
                al_cons(al_vec([Nm, Rstr, TyS, IsMut, IsU, IsUnused]), Acc)
            )
    end.

%% Emit prepared `let`/`par-let` variable declarations at the requested C++20 indentation level.
xar_cpp_emit_let_bnds(Pbnds, Lvl, Acc) ->
    case (Pbnds =:= nil orelse Pbnds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            B = al_car(Pbnds),
            Line = xar_cpp_emit_let_line(
                al_at(B, 0),
                al_at(B, 1),
                al_at(B, 2),
                al_at(B, 3),
                al_at(B, 4),
                al_at(B, 5),
                xar_cpp_indent(Lvl)
            ),
            xar_cpp_emit_let_bnds(al_cdr(Pbnds), Lvl, al_cons(Line, Acc))
    end.

%% Emit sequential `let*` bindings in C++20, extending the lexical scope and local type table after each binding.
xar_cpp_letstar_emit_loop(Bnds, _Body, Lvl, Env, Stbl, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Env, Stbl, bytes_concat(lists:reverse(Acc))};
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            TyS = case al_truthy(HasTy) of
                true -> xar_cpp_render_type(Ty, xar_env_kw(Env), Env, Stbl);
                false -> nil
            end,
            Rstr = case (not (TyS =:= nil orelse TyS =:= [])) of
                true -> xar_cpp_render_typed_expr(Rhs, TyS, Env, Stbl);
                false -> xar_cpp_render_expr(Rhs, Env, Stbl)
            end,
            IsMut = xar_cpp_sym_mut_in_p(Sym, Stbl),
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            IsUnused = xar_cpp_under_prefixed_p(Sym),
            IsBx = case (TyS =:= nil orelse TyS =:= []) of
                true ->
                    xar_cpp_expr_is_boxed_p(Rhs, Env, Stbl);
                false -> nil
            end,
            IsOpt = case (TyS =:= nil orelse TyS =:= []) of
                true ->
                    case (not al_truthy(IsBx)) of
                        true ->
                            xar_cpp_expr_is_opt_call_p(Rhs, Env, Stbl);
                        false -> nil
                    end;
                false -> nil
            end,
            IsLst = case al_truthy(HasTy) of
                true -> xar_cpp_alien_ty_is_list_p(Ty, Env, Stbl);
                false -> xar_cpp_expr_is_list_p(Rhs, Env, Stbl)
            end,
            {values, Nm, Env2} = xar_cpp_env_alloc_wild(Sym, Env),
            Stbl1 = case ((not (Nm =:= "_")) andalso is_list(TyS) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
                true -> al_put(Stbl, ("__cpp_ltype_" ++ Nm), TyS);
                false -> case ((not (Nm =:= "_")) andalso al_truthy(IsBx) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
                    true -> al_put(Stbl, ("__cpp_ltype_" ++ Nm), "AlBox<>");
                    false -> case ((not (Nm =:= "_")) andalso al_truthy(IsOpt) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
                        true -> al_put(Stbl, ("__cpp_ltype_" ++ Nm), "std::optional<>");
                        false -> Stbl
                    end
                end
            end,
            Stbl2 = case ((not (Nm =:= "_")) andalso al_truthy(IsLst) andalso (not (Stbl1 =:= nil orelse Stbl1 =:= []))) of
                true -> al_put(Stbl1, ("__cpp_is_list_" ++ Nm), true);
                false -> Stbl1
            end,
            Line = xar_cpp_emit_let_line(Nm, Rstr, TyS, IsMut, IsU, IsUnused, xar_cpp_indent(Lvl)),
            xar_cpp_letstar_emit_loop(al_cdr(Bnds), _Body, Lvl, Env2, Stbl2, al_cons(Line, Acc))
    end.

%% Allocate unique C++20 target variable names for `mv-let`/`bind` structured bindings, tracking mutability and discarded `_` slots.
xar_cpp_mvlet_bind_loop(Vars, Env, Stbl, AccN, AccM, AccU, AccDisc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> {values, lists:reverse(AccN), lists:reverse(AccM), lists:reverse(AccU), lists:reverse(AccDisc), Env};
        false ->
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(al_car(Vars)),
            IsWild = (is_atom(Sym) andalso (al_str(Sym) =:= "_")),
            AllocSym = case al_truthy(IsWild) of
                true -> xar_unused;
                false -> Sym
            end,
            IsMut = case (not al_truthy(IsWild)) of true -> xar_cpp_sym_mut_in_p(Sym, Stbl); false -> nil end,
            IsUn = case IsWild of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_cpp_under_prefixed_p(Sym)
            end,
            {values, Nm, Env2} = xar_cpp_env_alloc(AllocSym, Env),
            xar_cpp_mvlet_bind_loop(
                al_cdr(Vars),
                Env2,
                Stbl,
                al_cons(Nm, AccN),
                al_cons(IsMut, AccM),
                al_cons(IsUn, AccU),
                case al_truthy(IsWild) of
                    true -> al_cons(Nm, AccDisc);
                    false -> AccDisc
                end
            )
    end.

%% Check whether any boolean in a list is truthy.
xar_cpp_any_true_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(al_car(Xs)) of
            true -> true;
            false -> xar_cpp_any_true_p(al_cdr(Xs))
        end
    end.

%% Emit `(void)nm;` suppression lines for discarded `_` structured-binding slots so `-Werror=unused-variable` never triggers.
xar_cpp_emit_void_lines(Nms, Pad, Acc) ->
    case (Nms =:= nil orelse Nms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xar_cpp_emit_void_lines(al_cdr(Nms), Pad, al_cons((Pad ++ "(void)" ++ al_car(Nms) ++ ";\n"), Acc))
    end.

%% Emit individual `const auto v = e;` (or `auto v = e;`) bindings when `mv-let`/`bind` unpacks a direct `(values ...)` producer, evaluating any surplus values for side effects.
xar_cpp_emit_mvlet_direct(Nms, Muts, Unuses, Vars, Exprs, Pad, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> case (Nms =:= nil orelse Nms =:= []) of
            true -> xar_cpp_emit_mvlet_direct(
                nil,
                nil,
                nil,
                nil,
                al_cdr(Exprs),
                Pad,
                al_cons((Pad ++ "(void)(" ++ xar_indent_cont(al_car(Exprs), Pad) ++ ");\n"), Acc)
            );
            false -> {values, Sym, _Ht, _Ty} = xar_split_let_lhs(al_car(Vars)),
            IsWild = (is_atom(Sym) andalso (al_str(Sym) =:= "_")),
            E2 = xar_indent_cont(al_car(Exprs), Pad),
            Line = case al_truthy(IsWild) of
                true -> (Pad ++ "(void)(" ++ E2 ++ ");\n");
                false ->
                    Mu = case al_truthy(al_car(Unuses)) of
                        true -> "[[maybe_unused]] ";
                        false -> ""
                    end,
                    Cp = case al_truthy(al_car(Muts)) of
                        true -> "";
                        false -> "const "
                    end,
                    case (al_truthy(al_car(Muts)) andalso (al_car(Exprs) =:= "nullptr")) of
                        true -> (Pad ++ Mu ++ "AlVal " ++ al_car(Nms) ++ " = nullptr;\n");
                        false -> (Pad ++ Mu ++ Cp ++ "auto " ++ al_car(Nms) ++ " = " ++ E2 ++ ";\n")
                    end
            end,
            xar_cpp_emit_mvlet_direct(
                al_cdr(Nms),
                al_cdr(Muts),
                al_cdr(Unuses),
                al_cdr(Vars),
                al_cdr(Exprs),
                Pad,
                al_cons(Line, Acc)
            )
        end
    end.

%% Test whether `prod` is a scalar literal that can never evaluate to a multi-value `std::tuple`.
xar_cpp_scalar_lit_p(Prod) ->
    ((Prod =:= nil orelse Prod =:= []) orelse
        (Prod =:= true) orelse
        is_number(Prod) orelse
        is_float(Prod) orelse
        is_list(Prod)).

%% Emit a C++20 `bind`/`mv-let` binding: 1-var `bind` unwraps `std::tuple` via `al_first_val` while passing scalars through, direct bindings for `(values ...)`, or structured binding with `setq` mutability.
xar_cpp_emit_mvlet(Vars, Prod, Lvl, Env, Stbl) ->
    Pad = xar_cpp_indent(Lvl),
    case ((Vars =:= nil orelse Vars =:= []) orelse (not al_truthy(xar_proper_list_p(Vars)))) of
        true -> {values, Env, Stbl, xar_cpp_emit_ret_str(xar_cpp_render_expr(Prod, Env, Stbl), "void", Lvl, nil)};
        false -> case al_null(al_cdr(Vars)) of
            true -> {values, Sym, HasTy, Ty} = xar_split_let_lhs(al_car(Vars)),
            TyS = case al_truthy(HasTy) of
                true -> xar_cpp_render_type(Ty, xar_env_kw(Env), Env, Stbl);
                false -> nil
            end,
            IsMut = xar_cpp_sym_mut_in_p(Sym, Stbl),
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            IsUn = xar_cpp_under_prefixed_p(Sym),
            {values, Nm, Env2} = xar_cpp_env_alloc_wild(Sym, Env),
            Stbl2 = case ((not (Nm =:= "_")) andalso is_list(TyS) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
                true -> al_put(Stbl, ("__cpp_ltype_" ++ Nm), TyS);
                false -> Stbl
            end,
            case ((is_list(Prod) andalso Prod =/= []) andalso
                is_atom(al_car(Prod)) andalso
                (al_car(Prod) =:= values)) of
                true ->
                    Vargs = al_cdr(Prod),
                    E0 = case (is_list(Vargs) andalso Vargs =/= []) of
                        true -> case (not (TyS =:= nil orelse TyS =:= [])) of
                            true -> xar_cpp_render_typed_expr(al_car(Vargs), TyS, Env, Stbl);
                            false -> xar_cpp_render_expr(al_car(Vargs), Env, Stbl)
                        end;
                        false -> case (not (TyS =:= nil orelse TyS =:= [])) of
                            true -> xar_cpp_render_typed_expr(nil, TyS, Env, Stbl);
                            false -> "nullptr"
                        end
                    end,
                    Extras = case ((is_list(Vargs) andalso Vargs =/= []) andalso al_pairp(al_cdr(Vargs))) of
                        true ->
                            xar_cpp_emit_mvlet_direct(
                                nil,
                                nil,
                                nil,
                                nil,
                                xar_cpp_render_expr_list(al_cdr(Vargs), Env, Stbl, nil),
                                Pad,
                                nil
                            );
                        false -> ""
                    end,
                    {values, Env2, Stbl2, (xar_cpp_emit_let_line(Nm, E0, TyS, IsMut, IsU, IsUn, Pad) ++ Extras)};
                false ->
                    Rstr0 = case (not (TyS =:= nil orelse TyS =:= [])) of
                        true -> xar_cpp_render_typed_expr(Prod, TyS, Env, Stbl);
                        false -> xar_cpp_render_expr(Prod, Env, Stbl)
                    end,
                    NoWrap = case xar_cpp_scalar_lit_p(Prod) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((Rstr0 =:= "{}") orelse (Rstr0 =:= "std::nullopt"))
                    end,
                    Rstr = case al_truthy(NoWrap) of
                        true -> Rstr0;
                        false -> ("al_first_val(" ++ Rstr0 ++ ")")
                    end,
                    {values, Env2, Stbl2, xar_cpp_emit_let_line(Nm, Rstr, TyS, IsMut, IsU, IsUn, Pad)}
            end;
            false -> {values, Nms, Muts, Unuses, Discs, Env2_1} = xar_cpp_mvlet_bind_loop(Vars, Env, Stbl, nil, nil, nil, nil),
            case ((is_list(Prod) andalso Prod =/= []) andalso
                is_atom(al_car(Prod)) andalso
                (al_car(Prod) =:= values) andalso
                (xar_proper_list_len(al_cdr(Prod)) >= xar_proper_list_len(Nms))) of
                true ->
                    {values, Env2_1, Stbl, xar_cpp_emit_mvlet_direct(
    Nms,
    Muts,
    Unuses,
    Vars,
    xar_cpp_render_expr_list(al_cdr(Prod), Env, Stbl, nil),
    Pad,
    nil
)};
                false ->
                    RawRhs = case al_truthy(xar_cpp_compound_form_p(Prod)) of
                        true ->
                            xar_cpp_render_iife_ret(
                                Prod,
                                xar_cpp_tuple_alval_loop(xar_proper_list_len(Nms), nil),
                                true,
                                Env,
                                Stbl
                            );
                        false -> xar_cpp_render_expr(Prod, Env, Stbl)
                    end,
                    Rhs = xar_indent_cont(RawRhs, Pad),
                    AnyMut = xar_cpp_any_true_p(Muts),
                    CPfx = case al_truthy(AnyMut) of
                        true -> "";
                        false -> "const "
                    end,
                    Voids = xar_cpp_emit_void_lines(Discs, Pad, nil),
                    {values, Env2_1, Stbl, (Pad ++ CPfx ++ "auto [" ++ string_join(Nms, ", ") ++ "] = " ++ Rhs ++ ";\n" ++ Voids)}
            end
        end
    end.

%% Check whether an outer `(...)` pair spans the entire string `s` (matching depth stays > 0 until the final byte).
xar_cpp_wrapped_parens_loop(S, I, Last, Depth, InStr, Esc) ->
    case (I >= Last) of
        true -> (Depth =:= 1);
        false ->
            C = al_at(S, I),
            case al_truthy(InStr) of
                true -> case al_truthy(Esc) of
                    true -> xar_cpp_wrapped_parens_loop(S, al_wrap((I + 1)), Last, Depth, true, nil);
                    false -> case (C =:= 92) of
                        true -> xar_cpp_wrapped_parens_loop(S, al_wrap((I + 1)), Last, Depth, true, true);
                        false -> case (C =:= 34) of
                            true -> xar_cpp_wrapped_parens_loop(S, al_wrap((I + 1)), Last, Depth, nil, nil);
                            false -> xar_cpp_wrapped_parens_loop(S, al_wrap((I + 1)), Last, Depth, true, nil)
                        end
                    end
                end;
                false -> case (C =:= 34) of
                    true -> xar_cpp_wrapped_parens_loop(S, al_wrap((I + 1)), Last, Depth, true, nil);
                    false -> case (C =:= 40) of
                        true -> xar_cpp_wrapped_parens_loop(S, al_wrap((I + 1)), Last, al_wrap((Depth + 1)), nil, nil);
                        false -> case (C =:= 41) of
                            true -> Nd = al_wrap((Depth - 1)),
                            case (Nd =< 0) of
                                true -> nil;
                                false -> xar_cpp_wrapped_parens_loop(S, al_wrap((I + 1)), Last, Nd, nil, nil)
                            end;
                            false -> xar_cpp_wrapped_parens_loop(S, al_wrap((I + 1)), Last, Depth, nil, nil)
                        end
                    end
                end
            end
    end.

%% Strip redundant outermost `(...)` around an `if`/`while` condition so Clang `-Werror=parentheses-equality` never triggers.
xar_cpp_strip_outer_parens(S) ->
    N = al_len(S),
    case ((N >= 2) andalso
        (al_at(S, 0) =:= 40) andalso
        (al_at(S, al_wrap((N - 1))) =:= 41) andalso
        al_truthy(xar_cpp_wrapped_parens_loop(S, 1, al_wrap((N - 1)), 1, nil, nil))) of
        true -> xar_cpp_strip_outer_parens(al_sub(S, 1, al_wrap((N - 1))));
        false -> S
    end.

%% Tail-recursively render arbitrarily deep nested C++20 `if`/`cond` statements in O(1) stack and O(N) time.
% local
% -spec xar_cpp_ifcond_loop(any(), any(), any(), any(), any()) -> string().
xar_cpp_ifcond_loop(Work, Mode, Stbl, MultiRet, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Fr = al_car(Work),
            Rem = al_cdr(Work),
            Tag = al_at(Fr, 0),
            case (Tag =:= raw) of
                true -> xar_cpp_ifcond_loop(Rem, Mode, Stbl, MultiRet, al_cons(al_at(Fr, 1), Acc));
                false -> case (Tag =:= stmts) of
                    true -> xar_cpp_ifcond_loop(
                        Rem,
                        Mode,
                        Stbl,
                        MultiRet,
                        al_cons(xar_cpp_render_stmts(al_at(Fr, 1), Mode, al_at(Fr, 2), al_at(Fr, 3), Stbl, MultiRet, nil), Acc)
                    );
                    false -> case (Tag =:= stmt) of
                        true -> E = al_at(Fr, 1),
                        Lvl = al_at(Fr, 2),
                        Env = al_at(Fr, 3),
                        Ip = xar_if_parts(E),
                        case (not (Ip =:= nil orelse Ip =:= [])) of
                            true -> xar_cpp_ifcond_loop(
                                al_cons(al_vec(['if-chain', al_at(Ip, 0), al_at(Ip, 1), al_at(Ip, 2), Lvl, true, Env]), Rem),
                                Mode,
                                Stbl,
                                MultiRet,
                                Acc
                            );
                            false -> case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (al_car(E) =:= 'cond')) of
                                true -> xar_cpp_ifcond_loop(
                                    al_cons(al_vec(['cond-chain', al_cdr(E), Lvl, true, Env]), Rem),
                                    Mode,
                                    Stbl,
                                    MultiRet,
                                    Acc
                                );
                                false -> xar_cpp_ifcond_loop(
                                    Rem,
                                    Mode,
                                    Stbl,
                                    MultiRet,
                                    al_cons(xar_cpp_render_stmts([E], Mode, Lvl, Env, Stbl, MultiRet, nil), Acc)
                                )
                            end
                        end;
                        false -> case (Tag =:= 'if-chain') of
                            true -> Tst = al_at(Fr, 1),
                            Thn = al_at(Fr, 2),
                            Els = al_at(Fr, 3),
                            Lvl_1 = al_at(Fr, 4),
                            IsFirst = al_at(Fr, 5),
                            Env_1 = al_at(Fr, 6),
                            Pad = xar_cpp_indent(Lvl_1),
                            Cstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(Tst, Env_1, Stbl)), Pad),
                            Hdr = (Pad ++ case al_truthy(IsFirst) of
    true -> "if (";
    false -> "} else if ("
end ++ Cstr ++ ") {\n"),
                            Eip = xar_if_parts(Els),
                            After = case (not (Eip =:= nil orelse Eip =:= [])) of
                                true -> al_cons(al_vec(['if-chain', al_at(Eip, 0), al_at(Eip, 1), al_at(Eip, 2), Lvl_1, nil, Env_1]), Rem);
                                false -> case ((Els =:= nil orelse Els =:= []) andalso (Mode =:= "void")) of
                                    true -> al_cons(al_vec([raw, (Pad ++ "}\n")]), Rem);
                                    false -> case ((Els =:= nil orelse Els =:= []) andalso (Mode =:= "ret-typed")) of
                                        true -> al_cons(al_vec([
    raw,
    (Pad ++ "} else {\n" ++ xar_cpp_emit_nil_fallback(Mode, al_wrap((Lvl_1 + 1)), Env_1, Stbl, MultiRet) ++ Pad ++ "}\n")
]), Rem);
                                        false -> [al_vec([raw, (Pad ++ "} else {\n")]) | [al_vec([stmt, Els, al_wrap((Lvl_1 + 1)), Env_1]) | al_cons(al_vec([raw, (Pad ++ "}\n")]), Rem)]]
                                    end
                                end
                            end,
                            xar_cpp_ifcond_loop(
                                al_cons(al_vec([stmt, Thn, al_wrap((Lvl_1 + 1)), Env_1]), After),
                                Mode,
                                Stbl,
                                MultiRet,
                                al_cons(Hdr, Acc)
                            );
                            false -> Clauses = al_at(Fr, 1),
                            Lvl_2 = al_at(Fr, 2),
                            IsFirst_1 = al_at(Fr, 3),
                            Env_2 = al_at(Fr, 4),
                            case (not (is_list(Clauses) andalso Clauses =/= [])) of
                                true ->
                                    Tail = case (not (Mode =:= "void")) of
                                        true -> Pad_1 = xar_cpp_indent(Lvl_2),
                                        case al_truthy(IsFirst_1) of
                                            true -> xar_cpp_emit_nil_fallback(Mode, Lvl_2, Env_2, Stbl, MultiRet);
                                            false -> (Pad_1 ++ "} else {\n" ++ xar_cpp_emit_nil_fallback(Mode, al_wrap((Lvl_2 + 1)), Env_2, Stbl, MultiRet) ++ Pad_1 ++ "}\n")
                                        end;
                                        false -> case al_truthy(IsFirst_1) of
                                            true -> "";
                                            false -> (xar_cpp_indent(Lvl_2) ++ "}\n")
                                        end
                                    end,
                                    xar_cpp_ifcond_loop(
                                        Rem,
                                        Mode,
                                        Stbl,
                                        MultiRet,
                                        case (al_len(Tail) =:= 0) of
                                            true -> Acc;
                                            false -> al_cons(Tail, Acc)
                                        end
                                    );
                                false ->
                                    Cl = al_car(Clauses),
                                    Crem = al_cdr(Clauses),
                                    case (not (is_list(Cl) andalso Cl =/= [])) of
                                        true ->
                                            xar_cpp_ifcond_loop(
                                                al_cons(al_vec(['cond-chain', Crem, Lvl_2, IsFirst_1, Env_2]), Rem),
                                                Mode,
                                                Stbl,
                                                MultiRet,
                                                Acc
                                            );
                                        false ->
                                            Tst_1 = al_car(Cl),
                                            NoBody = al_null(al_cdr(Cl)),
                                            Body = case al_truthy(NoBody) of
                                                true -> [Tst_1];
                                                false -> al_cdr(Cl)
                                            end,
                                            IsElse = (((Tst_1 =:= true) andalso al_null(maps:get("t", xar_env_rmap(Env_2), nil))) orelse
                                                ((is_list(Tst_1) andalso Tst_1 =/= []) andalso
                                                    (al_car(Tst_1) =:= quote) andalso
                                                    (al_car(al_cdr(Tst_1)) =:= true))),
                                            Pad_2 = xar_cpp_indent(Lvl_2),
                                            Bfr = case ((is_list(Body) andalso Body =/= []) andalso al_null(al_cdr(Body))) of
                                                true ->
                                                    al_vec([
                                                        stmt,
                                                        al_car(Body),
                                                        case (al_truthy(IsElse) andalso al_truthy(IsFirst_1)) of
                                                            true -> Lvl_2;
                                                            false -> al_wrap((Lvl_2 + 1))
                                                        end,
                                                        Env_2
                                                    ]);
                                                false ->
                                                    al_vec([
                                                        stmts,
                                                        Body,
                                                        case (al_truthy(IsElse) andalso al_truthy(IsFirst_1)) of
                                                            true -> Lvl_2;
                                                            false -> al_wrap((Lvl_2 + 1))
                                                        end,
                                                        Env_2
                                                    ])
                                            end,
                                            case al_truthy(IsElse) of
                                                true -> case al_truthy(IsFirst_1) of
                                                    true -> xar_cpp_ifcond_loop(al_cons(Bfr, Rem), Mode, Stbl, MultiRet, Acc);
                                                    false ->
                                                        xar_cpp_ifcond_loop(
                                                            [Bfr | al_cons(al_vec([raw, (Pad_2 ++ "}\n")]), Rem)],
                                                            Mode,
                                                            Stbl,
                                                            MultiRet,
                                                            al_cons((Pad_2 ++ "} else {\n"), Acc)
                                                        )
                                                end;
                                                false -> case al_truthy(NoBody) of
                                                    true -> {values, Cv, Env2} = xar_cpp_env_alloc(xar_cond, Env_2),
                                                    Tstr = xar_indent_cont(xar_cpp_render_expr(Tst_1, Env_2, Stbl), Pad_2),
                                                    Tchk = case al_truthy(xar_cpp_expr_is_list_p(Tst_1, Env_2, Stbl)) of
                                                        true -> ("!al_list_empty(" ++ Cv ++ ")");
                                                        false -> ("al_truthy(" ++ Cv ++ ")")
                                                    end,
                                                    Hdr_1 = (Pad_2 ++ case al_truthy(IsFirst_1) of
    true -> "if (";
    false -> "} else if ("
end ++ "const auto " ++ Cv ++ " = " ++ Tstr ++ "; " ++ Tchk ++ ") {\n"),
                                                    Bstr = xar_cpp_emit_ret_str(Cv, Mode, al_wrap((Lvl_2 + 1)), MultiRet),
                                                    xar_cpp_ifcond_loop(
                                                        al_cons(al_vec(['cond-chain', Crem, Lvl_2, nil, Env2]), Rem),
                                                        Mode,
                                                        Stbl,
                                                        MultiRet,
                                                        [Bstr | al_cons(Hdr_1, Acc)]
                                                    );
                                                    false -> Cstr_1 = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(Tst_1, Env_2, Stbl)), Pad_2),
                                                    Hdr_2 = (Pad_2 ++ case al_truthy(IsFirst_1) of
    true -> "if (";
    false -> "} else if ("
end ++ Cstr_1 ++ ") {\n"),
                                                    xar_cpp_ifcond_loop(
                                                        [Bfr | al_cons(al_vec(['cond-chain', Crem, Lvl_2, nil, Env_2]), Rem)],
                                                        Mode,
                                                        Stbl,
                                                        MultiRet,
                                                        al_cons(Hdr_2, Acc)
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

%% Render nested `(if ...)` trees as flat C++20 `if (...) { ... } else if (...) { ... } else { ... }` chains.
xar_cpp_render_if_chain(Tst, Thn, Els, Mode, Lvl, Env, Stbl, IsFirst, MultiRet, Acc) ->
    xar_cpp_ifcond_loop(
        [al_vec(['if-chain', Tst, Thn, Els, Lvl, IsFirst, Env])],
        Mode,
        Stbl,
        MultiRet,
        Acc
    ).

%% Render `(cond ...)` clauses as C++20 `if / else if / else` statements, preserving single-eval test-only clauses.
xar_cpp_render_cond_chain(Clauses, Mode, Lvl, Env, Stbl, IsFirst, MultiRet, Acc) ->
    xar_cpp_ifcond_loop([al_vec(['cond-chain', Clauses, Lvl, IsFirst, Env])], Mode, Stbl, MultiRet, Acc).

%% Check whether every non-default key in a `(case ...)` clause list is a unique 64-bit integer safe for C++ `switch`.
xar_cpp_case_keys_int_p(Ks, Seen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> {values, true, Seen};
        false -> case (not (is_list(Ks) andalso Ks =/= [])) of
            true -> {values, nil, Seen};
            false -> case (is_number(al_car(Ks)) andalso
                (al_car(Ks) =< 9223372036854775807) andalso
                (al_car(Ks) >= -9223372036854775808) andalso
                (not maps:is_key(al_str(al_car(Ks)), Seen))) of
                true -> xar_cpp_case_keys_int_p(al_cdr(Ks), al_put(Seen, al_str(al_car(Ks)), true));
                false -> {values, nil, Seen}
            end
        end
    end.

%% Check whether all clauses in a `(case ...)` expression can be lowered to a native C++ `switch`.
xar_cpp_case_all_int_p(Clauses, Seen, HasKey) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> HasKey;
        false ->
            Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_cpp_case_all_int_p(al_cdr(Clauses), Seen, HasKey);
                false ->
                    Kpat = al_car(Cl),
                    case al_truthy(xar_case_default_p(Kpat)) of
                        true -> HasKey;
                        false ->
                            Keys = xar_case_keys(Kpat),
                            {values, Ok, Seen2} = xar_cpp_case_keys_int_p(Keys, Seen),
                            case al_truthy(Ok) of
                                true ->
                                    xar_cpp_case_all_int_p(
                                        al_cdr(Clauses),
                                        Seen2,
                                        case HasKey of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                (not (Keys =:= nil orelse Keys =:= []))
                                        end
                                    );
                                false -> nil
                            end
                    end
            end
    end.

%% Emit `case K:` labels for a list of integer keys inside a C++20 `switch` statement.
xar_cpp_switch_case_labels(Ks, Pad, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_cpp_switch_case_labels(
                al_cdr(Ks),
                Pad,
                al_cons((Pad ++ "case " ++ xar_cpp_int_lit(al_car(Ks)) ++ ":\n"), Acc)
            )
    end.

%% Split `(case ...)` clauses into non-default integer clauses and an optional default clause body.
xar_cpp_split_case_default(Clauses, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> {values, lists:reverse(Acc), nil, nil};
        false ->
            Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_cpp_split_case_default(al_cdr(Clauses), Acc);
                false -> case al_truthy(xar_case_default_p(al_car(Cl))) of
                    true -> {values, lists:reverse(Acc), true, case al_null(al_cdr(Cl)) of
    true -> [nil];
    false -> al_cdr(Cl)
end};
                    false -> xar_cpp_split_case_default(al_cdr(Clauses), al_cons(Cl, Acc))
                end
            end
    end.

%% Emit C++20 `switch` `case`/`default` arms with `{ ... break; }` scoping and optional `hit-var` tracking.
xar_cpp_render_switch_clauses_opt(Clauses, Mode, Lvl, Env, Stbl, HasDef, MultiRet, HitVar, EmitBreakDef, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Acc2 = case al_truthy(EmitBreakDef) of
                true -> al_cons((xar_cpp_indent(Lvl) ++ "default: break;\n"), Acc);
                false -> case ((not al_truthy(HasDef)) andalso (not (Mode =:= "void"))) of
                    true -> al_cons((xar_cpp_indent(Lvl) ++ "default: {\n" ++ xar_cpp_emit_nil_fallback(Mode, al_wrap((Lvl + 1)), Env, Stbl, MultiRet) ++ xar_cpp_indent(Lvl) ++ "}\n"), Acc);
                    false -> Acc
                end
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true ->
                    xar_cpp_render_switch_clauses_opt(
                        Rem,
                        Mode,
                        Lvl,
                        Env,
                        Stbl,
                        HasDef,
                        MultiRet,
                        HitVar,
                        EmitBreakDef,
                        Acc
                    );
                false ->
                    Kpat = al_car(Cl),
                    Body = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    IsElse = xar_case_default_p(Kpat),
                    Pad = xar_cpp_indent(Lvl),
                    Pad1 = xar_cpp_indent(al_wrap((Lvl + 1))),
                    Keys = case al_truthy(IsElse) of
                        true -> nil;
                        false -> xar_case_keys(Kpat)
                    end,
                    case ((not al_truthy(IsElse)) andalso (Keys =:= nil orelse Keys =:= [])) of
                        true -> xar_cpp_render_switch_clauses_opt(
                            Rem,
                            Mode,
                            Lvl,
                            Env,
                            Stbl,
                            HasDef,
                            MultiRet,
                            HitVar,
                            EmitBreakDef,
                            Acc
                        );
                        false -> case (al_truthy(IsElse) andalso al_truthy(HasDef)) of
                            true -> xar_cpp_render_switch_clauses_opt(
                                nil,
                                Mode,
                                Lvl,
                                Env,
                                Stbl,
                                HasDef,
                                MultiRet,
                                HitVar,
                                EmitBreakDef,
                                Acc
                            );
                            false -> Lbl = case al_truthy(IsElse) of
                                true -> (Pad ++ "default: {\n");
                                false -> (xar_cpp_switch_case_labels(Keys, Pad, nil) ++ Pad ++ "{\n")
                            end,
                            Mark = case (HitVar =:= nil orelse HitVar =:= []) of
                                true -> "";
                                false -> (Pad1 ++ HitVar ++ " = true;\n")
                            end,
                            Bstr = xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, MultiRet, nil),
                            Brk = case (Mode =:= "void") of
                                true -> (Pad1 ++ "break;\n");
                                false -> ""
                            end,
                            Arm = (Lbl ++ Mark ++ Bstr ++ Brk ++ Pad ++ "}\n"),
                            xar_cpp_render_switch_clauses_opt(
                                case al_truthy(IsElse) of
                                    true -> nil;
                                    false -> Rem
                                end,
                                Mode,
                                Lvl,
                                Env,
                                Stbl,
                                case HasDef of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsElse end,
                                MultiRet,
                                HitVar,
                                EmitBreakDef,
                                al_cons(Arm, Acc)
                            )
                        end
                    end
            end
    end.

%% Build an `||`-joined C++20 equality test comparing `kv` against each non-integer `case` key.
xar_cpp_case_if_cond(Kv, Keys, Acc) ->
    case (not (is_list(Keys) andalso Keys =/= [])) of
        true -> string_join(lists:reverse(Acc), " || ");
        false ->
            xar_cpp_case_if_cond(
                Kv,
                al_cdr(Keys),
                al_cons(("al_equal(" ++ Kv ++ ", " ++ xar_cpp_render_quote(al_car(Keys)) ++ ")"), Acc)
            )
    end.

%% Emit C++20 `if / else if / else` arms for `(case ...)` forms with symbol, string, or mixed keys.
xar_cpp_render_case_if_clauses(Kv, Clauses, Mode, Lvl, Env, Stbl, IsFirst, MultiRet, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            case (not (Mode =:= "void")) of
                true -> Pad = xar_cpp_indent(Lvl),
                Tail = case al_truthy(IsFirst) of
                    true -> xar_cpp_emit_nil_fallback(Mode, Lvl, Env, Stbl, MultiRet);
                    false -> (Pad ++ "} else {\n" ++ xar_cpp_emit_nil_fallback(Mode, al_wrap((Lvl + 1)), Env, Stbl, MultiRet) ++ Pad ++ "}\n")
                end,
                bytes_concat(lists:reverse(al_cons(Tail, Acc)));
                false -> case al_truthy(IsFirst) of
                    true -> bytes_concat(lists:reverse(Acc));
                    false -> bytes_concat(lists:reverse(al_cons((xar_cpp_indent(Lvl) ++ "}\n"), Acc)))
                end
            end;
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_cpp_render_case_if_clauses(Kv, Rem, Mode, Lvl, Env, Stbl, IsFirst, MultiRet, Acc);
                false ->
                    Kpat = al_car(Cl),
                    Body = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    IsElse = xar_case_default_p(Kpat),
                    Pad_1 = xar_cpp_indent(Lvl),
                    Keys = case al_truthy(IsElse) of
                        true -> nil;
                        false -> xar_case_keys(Kpat)
                    end,
                    case ((not al_truthy(IsElse)) andalso (Keys =:= nil orelse Keys =:= [])) of
                        true -> xar_cpp_render_case_if_clauses(Kv, Rem, Mode, Lvl, Env, Stbl, IsFirst, MultiRet, Acc);
                        false -> case al_truthy(IsElse) of
                            true -> case al_truthy(IsFirst) of
                                true -> bytes_concat(lists:reverse(al_cons(xar_cpp_render_stmts(Body, Mode, Lvl, Env, Stbl, MultiRet, nil), Acc)));
                                false ->
                                    Hdr = (Pad_1 ++ "} else {\n"),
                                    Bstr = xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, MultiRet, nil),
                                    bytes_concat(lists:reverse([(Pad_1 ++ "}\n") | [Bstr | al_cons(Hdr, Acc)]]))
                            end;
                            false -> Cstr = xar_cpp_case_if_cond(Kv, Keys, nil),
                            Hdr_1 = (Pad_1 ++ case al_truthy(IsFirst) of
    true -> "if (";
    false -> "} else if ("
end ++ Cstr ++ ") {\n"),
                            Bstr_1 = xar_cpp_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, MultiRet, nil),
                            xar_cpp_render_case_if_clauses(
                                Kv,
                                Rem,
                                Mode,
                                Lvl,
                                Env,
                                Stbl,
                                nil,
                                MultiRet,
                                [Bstr_1 | al_cons(Hdr_1, Acc)]
                            )
                        end
                    end
            end
    end.

%% Check whether a `case` key expression is statically known to have a C++20 integral type (no `al_is_int` runtime guard needed).
xar_cpp_static_int_key_p(Key, Kstr, Env, Stbl) ->
    case is_number(Key) of
        true -> true;
        false -> case (is_atom(Key) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
            true -> Lt = xar_cpp_resolve_alias(maps:get(("__cpp_ltype_" ++ Kstr), Stbl, nil), Env, Stbl),
            ((Lt =:= "int64_t") orelse
                (Lt =:= "int32_t") orelse
                (Lt =:= "uint32_t") orelse
                (Lt =:= "uint64_t") orelse
                (Lt =:= "uint8_t"));
            false -> nil
        end
    end.

%% Render `(case ...)` as a native C++20 `switch` for integer keys (guarded by `al_is_int` on dynamic `AlVal` keys) or `if`/`else if`.
xar_cpp_render_case_stmt(Key, Clauses, Mode, Lvl, Env, Stbl, MultiRet) ->
    Pad = xar_cpp_indent(Lvl),
    Pad1 = xar_cpp_indent(al_wrap((Lvl + 1))),
    Kstr = xar_indent_cont(xar_cpp_render_expr(Key, Env, Stbl), Pad),
    {values, Kv, Env2} = xar_cpp_env_alloc(xar_case_k, Env),
    case al_truthy(xar_cpp_case_all_int_p(Clauses, #{}, nil)) of
        true ->
            case al_truthy(xar_cpp_static_int_key_p(Key, Kstr, Env, Stbl)) of
                true ->
                    (Pad ++ "const auto " ++ Kv ++ " = " ++ Kstr ++ ";\n" ++ Pad ++ "switch (al_int(" ++ Kv ++ ")) {\n" ++ xar_cpp_render_switch_clauses_opt(
    Clauses,
    Mode,
    al_wrap((Lvl + 1)),
    Env2,
    Stbl,
    nil,
    MultiRet,
    nil,
    nil,
    nil
) ++ Pad ++ "}\n");
                false ->
                    {values, IntCls, HasDef, DefBody} = xar_cpp_split_case_default(Clauses, nil),
                    case (Mode =:= "void") of
                        true ->
                            case al_truthy(HasDef) of
                                true ->
                                    {values, Hv, Env3} = xar_cpp_env_alloc(xar_case_hit, Env2),
                                    (Pad ++ "const auto " ++ Kv ++ " = " ++ Kstr ++ ";\n" ++ Pad ++ "bool " ++ Hv ++ " = false;\n" ++ Pad ++ "if (al_is_int(" ++ Kv ++ ")) {\n" ++ Pad1 ++ "switch (al_int(" ++ Kv ++ ")) {\n" ++ xar_cpp_render_switch_clauses_opt(
    IntCls,
    Mode,
    al_wrap((Lvl + 2)),
    Env3,
    Stbl,
    true,
    MultiRet,
    Hv,
    true,
    nil
) ++ Pad1 ++ "}\n" ++ Pad ++ "}\n" ++ Pad ++ "if (!" ++ Hv ++ ") {\n" ++ xar_cpp_render_stmts(DefBody, Mode, al_wrap((Lvl + 1)), Env3, Stbl, MultiRet, nil) ++ Pad ++ "}\n");
                                false ->
                                    (Pad ++ "const auto " ++ Kv ++ " = " ++ Kstr ++ ";\n" ++ Pad ++ "if (al_is_int(" ++ Kv ++ ")) {\n" ++ Pad1 ++ "switch (al_int(" ++ Kv ++ ")) {\n" ++ xar_cpp_render_switch_clauses_opt(
    IntCls,
    Mode,
    al_wrap((Lvl + 2)),
    Env2,
    Stbl,
    true,
    MultiRet,
    nil,
    true,
    nil
) ++ Pad1 ++ "}\n" ++ Pad ++ "}\n")
                            end;
                        false ->
                            (Pad ++ "const auto " ++ Kv ++ " = " ++ Kstr ++ ";\n" ++ Pad ++ "if (al_is_int(" ++ Kv ++ ")) {\n" ++ Pad1 ++ "switch (al_int(" ++ Kv ++ ")) {\n" ++ xar_cpp_render_switch_clauses_opt(
    IntCls,
    Mode,
    al_wrap((Lvl + 2)),
    Env2,
    Stbl,
    true,
    MultiRet,
    nil,
    true,
    nil
) ++ Pad1 ++ "}\n" ++ Pad ++ "}\n" ++ case al_truthy(HasDef) of
    true -> xar_cpp_render_stmts(DefBody, Mode, Lvl, Env2, Stbl, MultiRet, nil);
    false -> xar_cpp_emit_nil_fallback(Mode, Lvl, Env2, Stbl, MultiRet)
end)
                    end
            end;
        false -> (Pad ++ "const auto " ++ Kv ++ " = " ++ Kstr ++ ";\n" ++ xar_cpp_render_case_if_clauses(Kv, Clauses, Mode, Lvl, Env2, Stbl, true, MultiRet, nil))
    end.

%% Render `(match ...)` in C++20 by binding the scrutinee once by value (`const auto`) and emitting `std::get_if`/`al_get_if` chains.
xar_cpp_render_match_stmt(Scrut, Clauses, Mode, Lvl, Env, Stbl, MultiRet) ->
    Pad = xar_cpp_indent(Lvl),
    Sstr = xar_indent_cont(xar_cpp_render_expr(Scrut, Env, Stbl), Pad),
    IsAdt = xar_match_adt_in_p(Clauses, Env, Stbl),
    {values, Mv, Env2} = xar_cpp_env_alloc(xar_m, Env),
    Slt = case (is_atom(Scrut) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> maps:get(("__cpp_ltype_" ++ Sstr), Stbl, nil);
        false -> nil
    end,
    Stbl1 = case is_list(Slt) of
        true -> al_put(Stbl, ("__cpp_ltype_" ++ Mv), Slt);
        false -> Stbl
    end,
    Stbl2 = case ((not (Stbl1 =:= nil orelse Stbl1 =:= [])) andalso
        al_truthy(xar_cpp_expr_is_list_p(Scrut, Env, Stbl))) of
        true -> al_put(Stbl1, ("__cpp_is_list_" ++ Mv), true);
        false -> Stbl1
    end,
    Mstr = xar_cpp_render_match_clauses(Mv, Clauses, Mode, Lvl, Env2, Stbl2, IsAdt, MultiRet),
    BindS = case (not al_truthy(xar_str_contains_p(Mstr, Mv))) of
        true -> (Pad ++ "(void)(" ++ Sstr ++ ");\n");
        false -> (Pad ++ "const auto " ++ Mv ++ " = " ++ Sstr ++ ";\n")
    end,
    (BindS ++ Mstr).

%% Render `(recv-match ...)` in C++20 using `al_recv()` or `al_recv_timeout(...)`.
xar_cpp_render_recv_match_stmt(Clauses, Mode, Lvl, Env, Stbl, MultiRet) ->
    {values, Pcls, HasAfter, ToE, Abody} = xar_split_recv_clauses(Clauses, nil),
    Pad = xar_cpp_indent(Lvl),
    IsAdt = xar_match_adt_in_p(Pcls, Env, Stbl),
    case (not al_truthy(HasAfter)) of
        true ->
            {values, Mv, Env2} = xar_cpp_env_alloc(xar_msg, Env),
            (Pad ++ "const auto " ++ Mv ++ " = al_recv(); // recv-match\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> xar_cpp_emit_nil_fallback(Mode, Lvl, Env, Stbl, MultiRet);
    false -> xar_cpp_render_match_clauses(Mv, Pcls, Mode, Lvl, Env2, Stbl, IsAdt, MultiRet)
end);
        false ->
            {values, Msgv, Env1} = xar_cpp_env_alloc(xar_msg, Env),
            {values, Mv_1, Env2_1} = xar_cpp_env_alloc(xar_m, Env1),
            Tstr = xar_cpp_render_expr(ToE, Env, Stbl),
            Pad1 = xar_cpp_indent(al_wrap((Lvl + 1))),
            Astr = xar_cpp_render_stmts(Abody, Mode, al_wrap((Lvl + 1)), Env1, Stbl, MultiRet, nil),
            Mstr = case (Pcls =:= nil orelse Pcls =:= []) of
                true -> xar_cpp_emit_nil_fallback(Mode, al_wrap((Lvl + 1)), Env, Stbl, MultiRet);
                false -> xar_cpp_render_match_clauses(Mv_1, Pcls, Mode, al_wrap((Lvl + 1)), Env2_1, Stbl, IsAdt, MultiRet)
            end,
            (Pad ++ "const auto " ++ Msgv ++ " = al_recv_timeout(" ++ Tstr ++ "); // recv-match\n" ++ Pad ++ "if (al_is_null(" ++ Msgv ++ ")) {\n" ++ Astr ++ Pad ++ "} else {\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> "";
    false -> (Pad1 ++ "const auto " ++ Mv_1 ++ " = al_at_c<1>(" ++ Msgv ++ ");\n")
end ++ Mstr ++ Pad ++ "}\n")
    end.

%% Render a sequence of Alien body forms into C++20 statements in `ret`, `ret-typed`, or `void` mode.
xar_cpp_render_stmts(Stmts, Mode, Lvl, Env, Stbl, MultiRet, Acc) ->
    case (not (is_list(Stmts) andalso Stmts =/= [])) of
        true -> bytes_concat(lists:reverse(al_cons(xar_cpp_emit_nil_fallback(Mode, Lvl, Env, Stbl, MultiRet), Acc)));
        false ->
            Cur = al_car(Stmts),
            Rem = al_cdr(Stmts),
            case (is_list(Rem) andalso Rem =/= []) of
                true -> S1 = case al_truthy(xar_stmt_needs_block_p(Cur, true)) of
                    true ->
                        Pad = xar_cpp_indent(Lvl),
                        (Pad ++ "{\n" ++ xar_cpp_render_stmts([Cur], "void", al_wrap((Lvl + 1)), Env, Stbl, nil, nil) ++ Pad ++ "}\n");
                    false -> xar_cpp_render_stmts([Cur], "void", Lvl, Env, Stbl, nil, nil)
                end,
                xar_cpp_render_stmts(Rem, Mode, Lvl, Env, Stbl, MultiRet, al_cons(S1, Acc));
                false -> case ((is_list(Cur) andalso Cur =/= []) andalso is_atom(al_car(Cur))) of
                    true -> Hn = al_str(al_car(Cur)),
                    Args = al_cdr(Cur),
                    case (Hn =:= "progn") of
                        true -> case (Args =:= nil orelse Args =:= []) of
                            true -> bytes_concat(lists:reverse(al_cons(xar_cpp_emit_nil_fallback(Mode, Lvl, Env, Stbl, MultiRet), Acc)));
                            false -> xar_cpp_render_stmts(Args, Mode, Lvl, Env, Stbl, MultiRet, Acc)
                        end;
                        false -> case (Hn =:= "with-arena") of
                            true -> Pad_1 = xar_cpp_indent(Lvl),
                            Cbody = case (Args =:= nil orelse Args =:= []) of
                                true -> [nil];
                                false -> Args
                            end,
                            bytes_concat(lists:reverse(al_cons((Pad_1 ++ "// with-arena\n" ++ xar_cpp_render_stmts(Cbody, Mode, Lvl, Env, Stbl, MultiRet, nil)), Acc)));
                            false -> case (al_truthy(xar_str_eq2(Hn, "let", "par-let")) andalso (is_list(Args) andalso Args =/= [])) of
                                true -> Bnds = al_car(Args),
                                Body = case al_null(al_cdr(Args)) of
                                    true -> [nil];
                                    false -> al_cdr(Args)
                                end,
                                IsPar = (Hn =:= "par-let"),
                                Pad_2 = xar_cpp_indent(Lvl),
                                case (not al_truthy(xar_proper_list_p(Bnds))) of
                                    true -> xar_cpp_render_stmts(Body, Mode, Lvl, Env, Stbl, MultiRet, Acc);
                                    false ->
                                        {values, Pbnds, Env2, Stbl2} = xar_cpp_let_prep_loop(Bnds, Body, Env, Env, Stbl, nil),
                                        Cmt = case al_truthy(IsPar) of
                                            true -> (Pad_2 ++ "// par-let\n");
                                            false -> ""
                                        end,
                                        Bstr = (Cmt ++ xar_cpp_emit_let_bnds(Pbnds, Lvl, nil)),
                                        xar_cpp_render_stmts(Body, Mode, Lvl, Env2, Stbl2, MultiRet, al_cons(Bstr, Acc))
                                end;
                                false -> case ((Hn =:= "let*") andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> Bnds_1 = al_car(Args),
                                    Body_1 = case al_null(al_cdr(Args)) of
                                        true -> [nil];
                                        false -> al_cdr(Args)
                                    end,
                                    case (not al_truthy(xar_proper_list_p(Bnds_1))) of
                                        true -> xar_cpp_render_stmts(Body_1, Mode, Lvl, Env, Stbl, MultiRet, Acc);
                                        false ->
                                            {values, Env2_1, Stbl2_1, Bstr_1} = xar_cpp_letstar_emit_loop(Bnds_1, Body_1, Lvl, Env, Stbl, nil),
                                            xar_cpp_render_stmts(Body_1, Mode, Lvl, Env2_1, Stbl2_1, MultiRet, al_cons(Bstr_1, Acc))
                                    end;
                                    false -> case (al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args))) of
                                        true -> Vars = al_car(Args),
                                        Prod = al_car(al_cdr(Args)),
                                        Body_2 = case al_null(al_cdr(al_cdr(Args))) of
                                            true -> [nil];
                                            false -> al_cdr(al_cdr(Args))
                                        end,
                                        {values, Env2_2, Stbl2_2, Bstr_2} = xar_cpp_emit_mvlet(Vars, Prod, Lvl, Env, Stbl),
                                        xar_cpp_render_stmts(Body_2, Mode, Lvl, Env2_2, Stbl2_2, MultiRet, al_cons(Bstr_2, Acc));
                                        false -> case (Hn =:= "if") of
                                            true -> N = xar_proper_list_len(Args),
                                            case (N < 2) of
                                                true -> bytes_concat(lists:reverse(al_cons(xar_cpp_emit_nil_fallback(Mode, Lvl, Env, Stbl, MultiRet), Acc)));
                                                false ->
                                                    Tst = al_car(Args),
                                                    Thn = al_car(al_cdr(Args)),
                                                    Els = case (N >= 3) of
                                                        true -> al_car(al_cdr(al_cdr(Args)));
                                                        false -> nil
                                                    end,
                                                    S = xar_cpp_render_if_chain(Tst, Thn, Els, Mode, Lvl, Env, Stbl, true, MultiRet, nil),
                                                    bytes_concat(lists:reverse(al_cons(S, Acc)))
                                            end;
                                            false -> case (Hn =:= "cond") of
                                                true -> bytes_concat(lists:reverse(al_cons(xar_cpp_render_cond_chain(Args, Mode, Lvl, Env, Stbl, true, MultiRet, nil), Acc)));
                                                false -> case (Hn =:= "->>") of
                                                    true -> xar_cpp_render_stmts([xar_desugar_thread(Args, Env)], Mode, Lvl, Env, Stbl, MultiRet, Acc);
                                                    false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> bytes_concat(lists:reverse(al_cons(xar_cpp_render_case_stmt(al_car(Args), al_cdr(Args), Mode, Lvl, Env, Stbl, MultiRet), Acc)));
                                                        false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                                            true -> bytes_concat(lists:reverse(al_cons(xar_cpp_render_match_stmt(al_car(Args), al_cdr(Args), Mode, Lvl, Env, Stbl, MultiRet), Acc)));
                                                            false -> case ((Hn =:= "recv-match") andalso (is_list(Args) andalso Args =/= [])) of
                                                                true -> bytes_concat(lists:reverse(al_cons(xar_cpp_render_recv_match_stmt(Args, Mode, Lvl, Env, Stbl, MultiRet), Acc)));
                                                                false -> case (Hn =:= "error") of
                                                                    true -> Pad_3 = xar_cpp_indent(Lvl),
                                                                    Vals = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                                                                    ArgS = al_list_head_or(Vals, "\"error\""),
                                                                    bytes_concat(lists:reverse(al_cons((Pad_3 ++ "throw std::runtime_error(al_str(" ++ ArgS ++ "));\n"), Acc)));
                                                                    false -> case ((Hn =:= "setq") andalso (xar_proper_list_len(Args) =:= 2) andalso is_atom(al_car(Args))) of
                                                                        true -> Pad_4 = xar_cpp_indent(Lvl),
                                                                        Vnm = xar_cpp_env_lookup(al_str(al_car(Args)), Env, Stbl),
                                                                        Val = xar_indent_cont(xar_cpp_render_expr(al_car(al_cdr(Args)), Env, Stbl), Pad_4),
                                                                        Asgn = (Pad_4 ++ Vnm ++ " = " ++ Val ++ ";\n"),
                                                                        Tail = case (Mode =:= "void") of
                                                                            true -> "";
                                                                            false -> (Pad_4 ++ "return " ++ Vnm ++ ";\n")
                                                                        end,
                                                                        bytes_concat(lists:reverse(al_cons((Asgn ++ Tail), Acc)));
                                                                        false -> case ((Hn =:= "while") andalso (is_list(Args) andalso Args =/= [])) of
                                                                            true -> Pad_5 = xar_cpp_indent(Lvl),
                                                                            Cstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(al_car(Args), Env, Stbl)), Pad_5),
                                                                            Bstr_3 = xar_cpp_render_stmts(al_cdr(Args), "void", al_wrap((Lvl + 1)), Env, Stbl, nil, nil),
                                                                            LoopS = (Pad_5 ++ "while (" ++ Cstr ++ ") {\n" ++ Bstr_3 ++ Pad_5 ++ "}\n"),
                                                                            Tail_1 = case (Mode =:= "void") of
                                                                                true -> "";
                                                                                false -> xar_cpp_emit_nil_fallback(Mode, Lvl, Env, Stbl, MultiRet)
                                                                            end,
                                                                            bytes_concat(lists:reverse(al_cons((LoopS ++ Tail_1), Acc)));
                                                                            false -> case (Hn =:= "catch-return") of
                                                                                true -> Pad_6 = xar_cpp_indent(Lvl),
                                                                                Cap = xar_cpp_cap_ref(Stbl),
                                                                                Cbody_1 = case (Args =:= nil orelse Args =:= []) of
                                                                                    true -> [nil];
                                                                                    false -> Args
                                                                                end,
                                                                                StblAny = al_put(xar_cpp_stbl_in_fn(Stbl), "__cpp_cur_ret_ty", nil),
                                                                                Bstr_4 = xar_cpp_render_stmts(Cbody_1, "ret", al_wrap((Lvl + 1)), Env, StblAny, nil, nil),
                                                                                Call = ("al_catch_return(" ++ Cap ++ "() -> AlVal {\n" ++ Bstr_4 ++ Pad_6 ++ "})"),
                                                                                bytes_concat(lists:reverse(al_cons(xar_cpp_emit_ret_str(Call, Mode, Lvl, MultiRet), Acc)));
                                                                                false -> case (Hn =:= "return-val") of
                                                                                    true -> Pad_7 = xar_cpp_indent(Lvl),
                                                                                    Vstr = case (Args =:= nil orelse Args =:= []) of
                                                                                        true -> "nullptr";
                                                                                        false -> xar_indent_cont(xar_cpp_render_expr(al_car(Args), Env, Stbl), Pad_7)
                                                                                    end,
                                                                                    bytes_concat(lists:reverse(al_cons((Pad_7 ++ "al_return_val(" ++ Vstr ++ ");\n"), Acc)));
                                                                                    false -> case (Hn =:= "values") of
                                                                                        true -> RtyCur = case ((not al_truthy(MultiRet)) orelse (Stbl =:= nil orelse Stbl =:= [])) of
                                                                                            true -> nil;
                                                                                            false -> xar_cpp_resolve_alias(maps:get("__cpp_cur_ret_ty", Stbl, nil), Env, Stbl)
                                                                                        end,
                                                                                        TupEts = xar_cpp_tuple_elem_tys(RtyCur),
                                                                                        Vals_1 = case (al_truthy(MultiRet) andalso (not (TupEts =:= nil orelse TupEts =:= []))) of
                                                                                            true -> xar_cpp_render_tuple_args(Args, TupEts, Env, Stbl, nil);
                                                                                            false -> xar_cpp_render_expr_list(Args, Env, Stbl, nil)
                                                                                        end,
                                                                                        N_1 = xar_proper_list_len(Vals_1),
                                                                                        Pad_8 = xar_cpp_indent(Lvl),
                                                                                        case (Mode =:= "void") of
                                                                                            true -> bytes_concat(lists:reverse(al_cons((Pad_8 ++ "(void)al_values(" ++ xar_indent_cont(string_join(Vals_1, ", "), Pad_8) ++ ");\n"), Acc)));
                                                                                            false -> case (N_1 =:= 0) of
                                                                                                true -> bytes_concat(lists:reverse(al_cons(xar_cpp_emit_nil_fallback(Mode, Lvl, Env, Stbl, MultiRet), Acc)));
                                                                                                false -> case (N_1 =:= 1) of
                                                                                                    true -> bytes_concat(lists:reverse(al_cons((Pad_8 ++ "return " ++ xar_indent_cont(al_car(Vals_1), Pad_8) ++ ";\n"), Acc)));
                                                                                                    false -> case al_truthy(MultiRet) of
                                                                                                        true -> bytes_concat(lists:reverse(al_cons((Pad_8 ++ "return std::make_tuple(" ++ xar_indent_cont(string_join(Vals_1, ", "), Pad_8) ++ ");\n"), Acc)));
                                                                                                        false -> bytes_concat(lists:reverse(al_cons((Pad_8 ++ "return al_values(" ++ xar_indent_cont(string_join(Vals_1, ", "), Pad_8) ++ ");\n"), Acc)))
                                                                                                    end
                                                                                                end
                                                                                            end
                                                                                        end;
                                                                                        false -> Estr = case (Mode =:= "void") of
                                                                                            true -> xar_cpp_render_expr(Cur, Env, Stbl);
                                                                                            false -> xar_cpp_render_ret_expr(Cur, Env, Stbl)
                                                                                        end,
                                                                                        bytes_concat(lists:reverse(al_cons(xar_cpp_emit_ret_str(Estr, Mode, Lvl, MultiRet), Acc)))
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
                    end;
                    false -> Estr_1 = case (Mode =:= "void") of
                        true -> xar_cpp_render_expr(Cur, Env, Stbl);
                        false -> xar_cpp_render_ret_expr(Cur, Env, Stbl)
                    end,
                    bytes_concat(lists:reverse(al_cons(xar_cpp_emit_ret_str(Estr_1, Mode, Lvl, MultiRet), Acc)))
                end
            end
    end.

%% Extract raw parameter name strings matching `xar-cpp-bind-params-loop` order (its `&rest` tail binds one name, macro or not) for unused-parameter detection.
xar_cpp_raw_param_names_loop(Ps, IsMacro, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((is_list(Ps) andalso Ps =/= []) andalso
            is_atom(al_car(Ps)) andalso
            (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
            true -> case al_pairp(al_cdr(Ps)) of
                true ->
                    {values, Sym, _Ht, _Ty, _Hp, _Pr} = xar_split_typed_param(al_car(al_cdr(Ps))),
                    lists:reverse(al_cons(case is_atom(Sym) of
    true -> al_str(Sym);
    false -> "_"
end, Acc));
                false -> lists:reverse(Acc)
            end;
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> {values, Sym_1, _Ht_1, _Ty_1, _Hp_1, _Pr_1} = xar_split_typed_param(al_car(Ps)),
                xar_cpp_raw_param_names_loop(
                    al_cdr(Ps),
                    IsMacro,
                    al_cons(case is_atom(Sym_1) of
                        true -> al_str(Sym_1);
                        false -> "_"
                    end, Acc)
                );
                false -> case is_atom(Ps) of
                    true -> lists:reverse(al_cons(al_str(Ps), Acc));
                    false -> lists:reverse(Acc)
                end
            end
        end
    end.

%% Check whether any type expression in a list mentions a template parameter in `tpset`.
% -spec xar_ty_list_mentions_tpset_p(any(), any()) -> boolean().
xar_ty_list_mentions_tpset_p(Xs, Tpset) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_ty_mentions_tpset_p(al_car(Xs), Tpset)) of
            true -> true;
            false -> xar_ty_list_mentions_tpset_p(al_cdr(Xs), Tpset)
        end
    end.

%% Check whether a raw type expression mentions any template type parameter in `tpset`, used by
%% C++20 to wrap generic `std::function<...>` parameters in `std::type_identity_t<...>` so lambdas
%% do not block template argument deduction.
% -spec xar_ty_mentions_tpset_p(any(), any()) -> boolean().
xar_ty_mentions_tpset_p(Ty, Tpset) ->
    case (Tpset =:= nil orelse Tpset =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> {values, _Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
            maps:is_key(Nm, Tpset);
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                true -> {values, _Isb_1, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                    true ->
                        Args = al_cdr(Ty),
                        case case (is_list(Args) andalso Args =/= []) of
                            true ->
                                xar_ty_list_mentions_tpset_p(al_car(Args), Tpset);
                            false -> nil
                        end of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        case al_pairp(al_cdr(Args)) of
                                            true ->
                                                xar_ty_mentions_tpset_p(al_car(al_cdr(Args)), Tpset);
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                        end;
                    false -> xar_ty_list_mentions_tpset_p(al_cdr(Ty), Tpset)
                end;
                false -> case (is_list(Ty) andalso Ty =/= []) of
                    true -> xar_ty_list_mentions_tpset_p(Ty, Tpset);
                    false -> nil
                end
            end
        end
    end.

%% Render a C++20 parameter type, wrapping `std::function<...>` in `std::type_identity_t<...>` when
%% it references an enclosing template parameter so callers can pass lambdas directly.
% -spec xar_cpp_render_param_type(any(), any(), any(), any()) -> string().
xar_cpp_render_param_type(Ty, Kw, Env, Stbl) ->
    case al_truthy(xar_t21_bor_type_p(Ty)) of
        true -> xar_t21_bor_view_cpp(Ty, Kw, Env, Stbl);
        false ->
            Base = xar_cpp_render_type(Ty, Kw, Env, Stbl),
            Tpset = xar_eff_tpset(nil, Stbl),
            case (al_truthy(xar_ty_is_fn_p(Ty)) andalso
                (not (Tpset =:= nil orelse Tpset =:= [])) andalso
                al_truthy(xar_ty_mentions_tpset_p(Ty, Tpset))) of
                true -> ("std::type_identity_t<" ++ Base ++ ">");
                false -> Base
            end
    end.

%% Record rendered C++20 parameter types in `stbl` so `match` knows static `std::variant` and struct scrutinees.
xar_cpp_record_param_types(Pnames, Ptypes, Stbl) ->
    case ((Pnames =:= nil orelse Pnames =:= []) orelse (Ptypes =:= nil orelse Ptypes =:= [])) of
        true -> Stbl;
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            xar_cpp_record_param_types(
                al_cdr(Pnames),
                al_cdr(Ptypes),
                case (is_list(Ty) andalso (not (Nm =:= "_"))) of
                    true ->
                        case ((Ty =:= "AlVal") orelse (Ty =:= "auto")) of
                            true -> al_put(Stbl, ("__cpp_vty_" ++ Nm), Ty);
                            false -> al_put(al_put(Stbl, ("__cpp_ltype_" ++ Nm), Ty), ("__cpp_vty_" ++ Nm), Ty)
                        end;
                    false -> Stbl
                end
            )
    end.

%% Record which bound parameters have static Alien `list` types (including `&rest` tails) so `(null xs)` distinguishes empty lists from empty vectors.
xar_cpp_record_param_lists(Pnames, RawParams, IsMacro, Env, Stbl) ->
    case ((Pnames =:= nil orelse Pnames =:= []) orelse (RawParams =:= nil orelse RawParams =:= [])) of
        true -> Stbl;
        false -> case ((is_list(RawParams) andalso RawParams =/= []) andalso
            is_atom(al_car(RawParams)) andalso
            (string:lowercase(al_str(al_car(RawParams))) =:= "&rest")) of
            true -> Nm = al_car(Pnames),
            case (Nm =:= "_") of
                true -> Stbl;
                false -> al_put(Stbl, ("__cpp_is_list_" ++ Nm), true)
            end;
            false -> case (is_list(RawParams) andalso RawParams =/= []) of
                true -> {values, _Sym, HasTy, Ty, _Hp, _Pr} = xar_split_typed_param(al_car(RawParams)),
                Nm_1 = al_car(Pnames),
                St2 = case ((not (Nm_1 =:= "_")) andalso
                    al_truthy(HasTy) andalso
                    al_truthy(xar_cpp_alien_ty_is_list_p(Ty, Env, Stbl))) of
                    true -> al_put(Stbl, ("__cpp_is_list_" ++ Nm_1), true);
                    false -> Stbl
                end,
                xar_cpp_record_param_lists(al_cdr(Pnames), al_cdr(RawParams), IsMacro, Env, St2);
                false -> case (is_atom(RawParams) andalso al_truthy(IsMacro)) of
                    true -> Nm_2 = al_car(Pnames),
                    case (Nm_2 =:= "_") of
                        true -> Stbl;
                        false -> al_put(Stbl, ("__cpp_is_list_" ++ Nm_2), true)
                    end;
                    false -> Stbl
                end
            end
        end
    end.

%% Format bound parameter names and C++20 types for forward prototypes, collecting a variadic `&rest`
%% tail into one `const std::vector<T>& nm` parameter (`T` is `AlVal` when the tail is untyped) and
%% emitting unnamed types for `_`.
xar_cpp_fmt_params(Pnames, Ptypes, HasRest, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            IsLast = al_null(al_cdr(Pnames)),
            RestTy = case ((Ty =:= nil orelse Ty =:= []) orelse (Ty =:= "auto")) of
                true -> "AlVal";
                false -> Ty
            end,
            Entry = case (al_truthy(HasRest) andalso al_truthy(IsLast)) of
                true -> ("const std::vector<" ++ RestTy ++ ">&" ++ case (Nm =:= "_") of
    true -> "";
    false -> (" " ++ Nm)
end);
                false -> case (Nm =:= "_") of
                    true -> Ty;
                    false -> (Ty ++ " " ++ Nm)
                end
            end,
            xar_cpp_fmt_params(al_cdr(Pnames), al_cdr(Ptypes), HasRest, al_cons(Entry, Acc))
    end.

%% Format parameter declarations for function/lambda definitions, marking unused parameters `[[maybe_unused]]` for `-Werror=unused-parameter` and keeping the typed `&rest` element type the prototype declares.
xar_cpp_fmt_params_def_loop(Pnames, Ptypes, Raws, HasRest, UsedSyms, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            Raw = case (is_list(Raws) andalso Raws =/= []) of
                true -> al_car(Raws);
                false -> "_"
            end,
            RemR = case (is_list(Raws) andalso Raws =/= []) of
                true -> al_cdr(Raws);
                false -> nil
            end,
            IsLast = al_null(al_cdr(Pnames)),
            RestTy = case ((Ty =:= nil orelse Ty =:= []) orelse (Ty =:= "auto")) of
                true -> "AlVal";
                false -> Ty
            end,
            IsUnused = ((not (Nm =:= "_")) andalso
                (not (UsedSyms =:= nil orelse UsedSyms =:= [])) andalso
                (not maps:is_key(Raw, UsedSyms))),
            Mu = case al_truthy(IsUnused) of
                true -> "[[maybe_unused]] ";
                false -> ""
            end,
            ElideWild = ((Nm =:= "_") andalso
                ((UsedSyms =:= nil orelse UsedSyms =:= []) orelse (not maps:is_key(Raw, UsedSyms)))),
            Entry = case (al_truthy(HasRest) andalso al_truthy(IsLast)) of
                true -> (case al_truthy(ElideWild) of
    true -> "";
    false -> Mu
end ++ "const std::vector<" ++ RestTy ++ ">&" ++ case al_truthy(ElideWild) of
    true -> "";
    false -> (" " ++ Nm)
end);
                false -> case al_truthy(ElideWild) of
                    true -> Ty;
                    false -> (Mu ++ Ty ++ " " ++ Nm)
                end
            end,
            xar_cpp_fmt_params_def_loop(
                al_cdr(Pnames),
                al_cdr(Ptypes),
                RemR,
                HasRest,
                UsedSyms,
                al_cons(Entry, Acc)
            )
    end.

%% Format function or lambda definition parameters with `[[maybe_unused]]` on parameters absent from `used-syms`.
xar_cpp_fmt_params_def(Pnames, Ptypes, RawParams, HasRest, UsedSyms, IsMacro) ->
    Raws = xar_cpp_raw_param_names_loop(RawParams, IsMacro, nil),
    xar_cpp_fmt_params_def_loop(Pnames, Ptypes, Raws, HasRest, UsedSyms, nil).

%% Inspect a list of `cond`/`case`/`match` clauses for a multi-value `(values ...)` tail arity >= 2.
xar_cpp_clauses_values_arity(Clauses, IsMatch) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> 0;
        false ->
            Cl = al_car(Clauses),
            A = case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> 0;
                false -> case al_truthy(IsMatch) of
                    true -> {values, _P, _Hg, _G, B} = xar_split_match_clause(Cl),
                    xar_cpp_body_values_arity(B);
                    false -> case al_pairp(al_cdr(Cl)) of
                        true -> xar_cpp_body_values_arity(al_cdr(Cl));
                        false -> 0
                    end
                end
            end,
            case (A >= 2) of
                true -> A;
                false -> xar_cpp_clauses_values_arity(al_cdr(Clauses), IsMatch)
            end
    end.

%% Inspect a single expression in tail position to infer multi-return `(values ...)` arity (including `cond`/`case`/`match`).
xar_cpp_expr_values_arity(E) ->
    case (not ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)))) of
        true -> 0;
        false ->
            Hn = al_str(al_car(E)),
            Args = al_cdr(E),
            case (Hn =:= "values") of
                true -> xar_proper_list_len(Args);
                false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                    true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> xar_cpp_body_values_arity(al_cdr(Args));
                        false -> 0
                    end;
                    false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                        true -> case ((is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args)) andalso
                            al_pairp(al_cdr(al_cdr(Args)))) of
                            true -> xar_cpp_body_values_arity(al_cdr(al_cdr(Args)));
                            false -> 0
                        end;
                        false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena")) of
                            true -> xar_cpp_body_values_arity(Args);
                            false -> case ((Hn =:= "if") andalso (xar_proper_list_len(Args) >= 2)) of
                                true -> A1 = xar_cpp_expr_values_arity(al_car(al_cdr(Args))),
                                case (A1 >= 2) of
                                    true -> A1;
                                    false -> case al_pairp(al_cdr(al_cdr(Args))) of
                                        true -> xar_cpp_expr_values_arity(al_car(al_cdr(al_cdr(Args))));
                                        false -> 0
                                    end
                                end;
                                false -> case (Hn =:= "cond") of
                                    true -> xar_cpp_clauses_values_arity(Args, nil);
                                    false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> xar_cpp_clauses_values_arity(al_cdr(Args), nil);
                                        false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> xar_cpp_clauses_values_arity(al_cdr(Args), true);
                                            false -> 0
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Render the prototype line for a C++20 function or macro, using concrete `std::tuple<AlVal, ...>` (never deduced `auto`) for inferred multi-return.
xar_cpp_render_defun_proto(Form, KindTag, Env0, Stbl) ->
    {values, _FnSym, FnRaw, Tparams0} = xar_split_fn_hdr(al_car(al_cdr(Form))),
    {values, TparamsAll, Evars} = xar_partition_tparams(Tparams0),
    Lenvs = xar_t12_len_tparams(Form, TparamsAll),
    Tparams = xar_t12_strip_len_tps(TparamsAll, Lenvs, nil),
    Params = al_car(al_cdr(al_cdr(Form))),
    Rest = al_cdr(al_cdr(al_cdr(Form))),
    Kw = xar_env_kw(Env0),
    Cm = xar_env_curmod(Env0),
    FnName = xar_cpp_fn_name_for(FnRaw, Cm, Kw),
    ModCtx = xar_env_to_mod_ctx(Env0),
    case (not ((Params =:= nil orelse Params =:= []) orelse
        (is_list(Params) andalso Params =/= []) orelse
        is_atom(Params))) of
        true -> "";
        false ->
            {values, Tvars, Tpset0} = xar_cpp_disambig_tparams(Tparams, Kw, Env0, Stbl, nil),
            Tpset = xar_t12_tpset_with_lens(Tpset0, Lenvs),
            Bounds = xar_tparam_bounds(Tparams, xar_hdr_constraints(al_car(al_cdr(Form))), nil),
            Evset = case (Evars =:= nil orelse Evars =:= []) of
                true -> nil;
                false -> xar_tparam_strs_to_set(Evars, #{})
            end,
            StblTp = xar_stbl_with_evset(xar_stbl_with_tpset(Stbl, Tpset), Evset),
            Tdecl = case (not al_null(xar_t15_where(al_car(al_cdr(Form))))) of
                true -> xar_t15_cpp_tparams_decl(al_car(al_cdr(Form)), Tvars, Bounds, Env0, StblTp, Kw, Tpset);
                false -> case al_truthy(xar_any_bounds_p(Bounds)) of
                    true -> xar_cpp_tparams_decl_b(Tvars, Bounds, Env0, Stbl, Kw, nil, nil);
                    false -> xar_cpp_fmt_tparams_decl_opts(Tvars, true, nil)
                end
            end,
            {values, HasRet, RawRet, _Hc, _Cs, _Rq, _En, _Dc, Body} = xar_split_defun_parts_ev(Rest, Evset),
            {values, RetTyExpr, _Hrp, _Rpred} = case al_truthy(HasRet) of
                true -> xar_split_ret_refinement_tp(RawRet, StblTp, Tpset, ModCtx);
                false -> {values, nil, nil, nil}
            end,
            {values, Pnames, Ptypes, HasRest, _Pr, _Up, Env1} = xar_cpp_bind_params(Params, (KindTag =:= "macro"), Env0, StblTp),
            InferredMv = case al_truthy(HasRet) of
                true -> 0;
                false -> xar_cpp_body_values_arity(Body)
            end,
            RetAnn = case al_truthy(HasRet) of
                true -> xar_cpp_render_ret_type_tp(RetTyExpr, Kw, Env1, StblTp, Tpset);
                false -> case (InferredMv >= 2) of
                    true -> xar_cpp_tuple_alval_loop(InferredMv, nil);
                    false -> "AlVal"
                end
            end,
            Pstr = xar_cpp_fmt_params(Pnames, Ptypes, HasRest, nil),
            (Tdecl ++ "[[nodiscard]] " ++ RetAnn ++ " " ++ FnName ++ "(" ++ Pstr ++ ");\n")
    end.

%% Collect non-quoted symbols inside a quasiquote template matching `want` (or all when `want` is `nil`), skipping leaf atoms inline.
xar_cpp_collect_qq_refs_in(Expr, Depth, Want, Acc) ->
    case (not (is_list(Expr) andalso Expr =/= [])) of
        true -> Acc;
        false ->
            A = al_car(Expr),
            case (is_atom(A) andalso
                ((A =:= unquote) orelse (A =:= 'unquote-splicing')) andalso
                al_pairp(al_cdr(Expr))) of
                true -> case (Depth =:= 1) of
                    true -> xar_cpp_collect_form_refs_in(al_car(al_cdr(Expr)), Want, Acc);
                    false -> xar_cpp_collect_qq_refs_in(al_car(al_cdr(Expr)), al_wrap((Depth - 1)), Want, Acc)
                end;
                false -> case (is_atom(A) andalso (A =:= quasiquote) andalso al_pairp(al_cdr(Expr))) of
                    true -> xar_cpp_collect_qq_refs_in(al_car(al_cdr(Expr)), al_wrap((Depth + 1)), Want, Acc);
                    false -> case (is_list(A) andalso A =/= []) of
                        true -> xar_cpp_collect_qq_refs_in(
                            al_cdr(Expr),
                            Depth,
                            Want,
                            xar_cpp_collect_qq_refs_in(A, Depth, Want, Acc)
                        );
                        false -> xar_cpp_collect_qq_refs_in(al_cdr(Expr), Depth, Want, Acc)
                    end
                end
            end
    end.

%% Single-pass filtered symbol collector inserting referenced symbols matching `want` (or all when `nil`) into `acc`, handling leaf atoms inline.
xar_cpp_collect_form_refs_in(Expr, Want, Acc) ->
    case (is_list(Expr) andalso Expr =/= []) of
        true -> A = al_car(Expr),
        case is_atom(A) of
            true -> case (A =:= quote) of
                true -> Acc;
                false -> case (A =:= quasiquote) of
                    true -> case al_pairp(al_cdr(Expr)) of
                        true -> xar_cpp_collect_qq_refs_in(al_car(al_cdr(Expr)), 1, Want, Acc);
                        false -> Acc
                    end;
                    false -> S = al_str(A),
                    Acc1 = case (((Want =:= nil orelse Want =:= []) orelse maps:is_key(S, Want)) andalso
                        (not maps:is_key(S, Acc))) of
                        true -> al_put(Acc, S, true);
                        false -> Acc
                    end,
                    xar_cpp_collect_form_refs_in(al_cdr(Expr), Want, Acc1)
                end
            end;
            false -> case (is_list(A) andalso A =/= []) of
                true -> xar_cpp_collect_form_refs_in(al_cdr(Expr), Want, xar_cpp_collect_form_refs_in(A, Want, Acc));
                false -> xar_cpp_collect_form_refs_in(al_cdr(Expr), Want, Acc)
            end
        end;
        false -> case is_atom(Expr) of
            true -> S_1 = al_str(Expr),
            case (((Want =:= nil orelse Want =:= []) orelse maps:is_key(S_1, Want)) andalso
                (not maps:is_key(S_1, Acc))) of
                true -> al_put(Acc, S_1, true);
                false -> Acc
            end;
            false -> Acc
        end
    end.

%% Single-pass symbol collector inserting every referenced symbol name in `expr` into HAMT set `acc` (O(|expr|)).
xar_cpp_collect_form_refs(Expr, Acc) ->
    xar_cpp_collect_form_refs_in(Expr, nil, Acc).

%% Fused single-pass AST walk collecting both `(setq sym ...)` targets and referenced symbols in `want` (when non-nil).
xar_cpp_collect_muts_and_used(Expr, Want, Muts, Used) ->
    case (is_list(Expr) andalso Expr =/= []) of
        true -> A = al_car(Expr),
        case is_atom(A) of
            true -> case (A =:= quote) of
                true -> {values, Muts, Used};
                false -> case (A =:= quasiquote) of
                    true -> case ((not (Want =:= nil orelse Want =:= [])) andalso al_pairp(al_cdr(Expr))) of
                        true -> {values, Muts, xar_cpp_collect_qq_refs_in(al_car(al_cdr(Expr)), 1, Want, Used)};
                        false -> {values, Muts, Used}
                    end;
                    false -> case ((A =:= setq) andalso al_pairp(al_cdr(Expr)) andalso is_atom(al_car(al_cdr(Expr)))) of
                        true -> Sv = al_str(al_car(al_cdr(Expr))),
                        M1 = case maps:is_key(Sv, Muts) of
                            true -> Muts;
                            false -> al_put(Muts, Sv, true)
                        end,
                        U1 = case ((not (Want =:= nil orelse Want =:= [])) andalso
                            maps:is_key(Sv, Want) andalso
                            (not maps:is_key(Sv, Used))) of
                            true -> al_put(Used, Sv, true);
                            false -> Used
                        end,
                        U2 = case ((not (Want =:= nil orelse Want =:= [])) andalso
                            maps:is_key("setq", Want) andalso
                            (not maps:is_key("setq", U1))) of
                            true -> al_put(U1, "setq", true);
                            false -> U1
                        end,
                        xar_cpp_collect_muts_and_used(al_cdr(al_cdr(Expr)), Want, M1, U2);
                        false -> U1_1 = case (not (Want =:= nil orelse Want =:= [])) of
                            true ->
                                S = al_str(A),
                                case (maps:is_key(S, Want) andalso (not maps:is_key(S, Used))) of
                                    true -> al_put(Used, S, true);
                                    false -> Used
                                end;
                            false -> Used
                        end,
                        xar_cpp_collect_muts_and_used(al_cdr(Expr), Want, Muts, U1_1)
                    end
                end
            end;
            false -> case (is_list(A) andalso A =/= []) of
                true -> {values, M1_1, U1_2} = xar_cpp_collect_muts_and_used(A, Want, Muts, Used),
                xar_cpp_collect_muts_and_used(al_cdr(Expr), Want, M1_1, U1_2);
                false -> xar_cpp_collect_muts_and_used(al_cdr(Expr), Want, Muts, Used)
            end
        end;
        false -> case ((not (Want =:= nil orelse Want =:= [])) andalso is_atom(Expr)) of
            true -> S_1 = al_str(Expr),
            case (maps:is_key(S_1, Want) andalso (not maps:is_key(S_1, Used))) of
                true -> {values, Muts, al_put(Used, S_1, true)};
                false -> {values, Muts, Used}
            end;
            false -> {values, Muts, Used}
        end
    end.

%% Check whether a form is a `def`/`defun`/`def-`/`defun-local`/`defmacro` callable declaration.
xar_cpp_is_fn_or_macro_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    case (xar_proper_list_len(F) >= 3) of
                        true ->
                            case case ((al_car(F) =:= def) orelse
                                (al_car(F) =:= defun) orelse
                                (al_car(F) =:= 'def-') orelse
                                (al_car(F) =:= 'defun-local')) of
                                true ->
                                    xar_fn_hdr_p(al_car(al_cdr(F)));
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    ((al_car(F) =:= defmacro) andalso is_atom(al_car(al_cdr(F))))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Extract the raw name and kind tag of a `def`/`defmacro` form, or `nil`.
xar_cpp_fn_form_info(F) ->
    case (not al_truthy(xar_cpp_is_fn_or_macro_p(F))) of
        true -> {values, nil, nil};
        false ->
            Hn = al_car(F),
            case (Hn =:= defmacro) of
                true -> {values, al_str(al_car(al_cdr(F))), "macro"};
                false ->
                    {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                    {values, Fraw, case ((Hn =:= 'def-') orelse (Hn =:= 'defun-local')) of
    true -> "local";
    false -> "pub"
end}
            end
    end.

%% Emit `struct Name;` forward declarations for surviving structs in `forms` right before function prototypes.
xar_cpp_collect_struct_fwds_loop(Forms, Idx, LastTy, Env, Stbl, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                ((al_car(F) =:= struct) orelse (al_car(F) =:= defstruct)) andalso
                al_pairp(al_cdr(F)) andalso
                (is_atom(al_car(al_cdr(F))) orelse
                    (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                true ->
                    {values, _Ssym, SnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(F))),
                    Kw = xar_env_kw(Env),
                    Cm = xar_env_curmod(Env),
                    Cname = xar_cpp_decl_pascal(SnameRaw, Cm, Stbl, Kw),
                    case (not (maps:get(Cname, LastTy, nil) =:= Idx)) of
                        true -> xar_cpp_collect_struct_fwds_loop(Rem, al_wrap((Idx + 1)), LastTy, Env, Stbl, Acc);
                        false ->
                            {values, Tvars, _Tpset} = xar_cpp_disambig_tparams(Tparams, Kw, Env, Stbl, [Cname]),
                            Tdecl = xar_cpp_fmt_tparams_decl(Tvars, nil),
                            xar_cpp_collect_struct_fwds_loop(
                                Rem,
                                al_wrap((Idx + 1)),
                                LastTy,
                                Env,
                                Stbl,
                                al_cons((Tdecl ++ "struct " ++ Cname ++ ";\n"), Acc)
                            )
                    end;
                false -> xar_cpp_collect_struct_fwds_loop(Rem, al_wrap((Idx + 1)), LastTy, Env, Stbl, Acc)
            end
    end.

%% Collect forward declarations and the set of forward-declared C++ function names in O(N).
xar_cpp_collect_fwd_decls_loop(Forms, Idx, LastVal, WantFns, SeenRefs, Env, Stbl, Acc, FwdSet) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            {values, case (Acc =:= nil orelse Acc =:= []) of
    true -> "";
    false -> (bytes_concat(lists:reverse(Acc)) ++ "\n")
end, FwdSet};
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            SkipSeen = ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                ((al_car(F) =:= export) orelse (al_car(F) =:= import))),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            {values, Fraw, Ktag} = xar_cpp_fn_form_info(F),
            Cn = case (Fraw =:= nil orelse Fraw =:= []) of
                true -> nil;
                false -> xar_cpp_fn_name_for(Fraw, Cm, Kw)
            end,
            IsSurv = case (Fraw =:= nil orelse Fraw =:= []) of
                true -> true;
                false -> (maps:get(Cn, LastVal, nil) =:= Idx)
            end,
            NeedsFwd = case (not (Fraw =:= nil orelse Fraw =:= [])) of
                true ->
                    case al_truthy(IsSurv) of true -> maps:is_key(Fraw, SeenRefs); false -> nil end;
                false -> nil
            end,
            Proto = case al_truthy(NeedsFwd) of
                true -> xar_cpp_render_defun_proto(F, Ktag, Env, Stbl);
                false -> ""
            end,
            HasP = (al_len(Proto) > 0),
            Acc2 = case al_truthy(HasP) of
                true -> al_cons(Proto, Acc);
                false -> Acc
            end,
            Fwd2 = case al_truthy(HasP) of
                true -> al_put(FwdSet, Cn, true);
                false -> FwdSet
            end,
            Seen2 = case (al_truthy(SkipSeen) orelse (not al_truthy(IsSurv))) of
                true -> SeenRefs;
                false -> xar_cpp_collect_form_refs_in(F, WantFns, SeenRefs)
            end,
            xar_cpp_collect_fwd_decls_loop(
                Rem,
                al_wrap((Idx + 1)),
                LastVal,
                WantFns,
                Seen2,
                Env,
                Stbl,
                Acc2,
                Fwd2
            )
    end.

%% Render a top-level or namespace `def`/`defun`/`def-`/`defmacro` as a clean C++20 function or `inline const auto`.
xar_cpp_render_defun_env(Form, KindTag, Env0, Stbl) ->
    {values, _FnSym, FnRaw, Tparams0} = xar_split_fn_hdr(al_car(al_cdr(Form))),
    {values, TparamsAll, Evars} = xar_partition_tparams(Tparams0),
    Lenvs = xar_t12_len_tparams(Form, TparamsAll),
    Tparams = xar_t12_strip_len_tps(TparamsAll, Lenvs, nil),
    Params = al_car(al_cdr(al_cdr(Form))),
    Rest = al_cdr(al_cdr(al_cdr(Form))),
    Kw = xar_env_kw(Env0),
    Cm = xar_env_curmod(Env0),
    FnName = xar_cpp_fn_name_for(FnRaw, Cm, Kw),
    ModCtx = xar_env_to_mod_ctx(Env0),
    FwdFns = maps:get("__cpp_fwd_fns", Stbl, nil),
    WasFwd = ((not (FwdFns =:= nil orelse FwdFns =:= [])) andalso maps:is_key(FnName, FwdFns)),
    {values, Tvars, Tpset0} = xar_cpp_disambig_tparams(Tparams, Kw, Env0, Stbl, nil),
    Tpset = xar_t12_tpset_with_lens(Tpset0, Lenvs),
    Bounds = xar_tparam_bounds(Tparams, xar_hdr_constraints(al_car(al_cdr(Form))), nil),
    Evset = case (Evars =:= nil orelse Evars =:= []) of
        true -> nil;
        false -> xar_tparam_strs_to_set(Evars, #{})
    end,
    StblTp = xar_stbl_with_evset(xar_stbl_with_tpset(Stbl, Tpset), Evset),
    Tdecl = case (not al_null(xar_t15_where(al_car(al_cdr(Form))))) of
        true -> xar_t15_cpp_tparams_decl(al_car(al_cdr(Form)), Tvars, Bounds, Env0, StblTp, Kw, Tpset);
        false -> case al_truthy(xar_any_bounds_p(Bounds)) of
            true -> xar_cpp_tparams_decl_b(Tvars, Bounds, Env0, Stbl, Kw, nil, nil);
            false -> xar_cpp_fmt_tparams_decl_opts(Tvars, (not al_truthy(WasFwd)), nil)
        end
    end,
    case (not ((Params =:= nil orelse Params =:= []) orelse
        (is_list(Params) andalso Params =/= []) orelse
        is_atom(Params))) of
        true -> ("inline const auto " ++ FnName ++ " = " ++ xar_cpp_render_expr(Params, Env0, Stbl) ++ ";\n\n");
        false ->
            {values, HasRet, RawRet, HasCap, CapSpec, Reqs0, Ens0, Decs, Body} = xar_split_defun_parts_ev(Rest, Evset),
            {values, RetTyExpr, HasRpred, Rpred} = case al_truthy(HasRet) of
                true -> xar_split_ret_refinement_tp(RawRet, StblTp, Tpset, ModCtx);
                false -> {values, nil, nil, nil}
            end,
            {values, Pnames, Ptypes, HasRest, ParamReqs, UniqPs, Env1} = xar_cpp_bind_params(Params, (KindTag =:= "macro"), Env0, StblTp),
            IsMac = (KindTag =:= "macro"),
            Reqs = xar_append_fast(ParamReqs, Reqs0),
            Ens = case al_truthy(HasRpred) of
                true -> al_cons(Rpred, Ens0);
                false -> Ens0
            end,
            WantPs = case (Params =:= nil orelse Params =:= []) of
                true -> nil;
                false -> xar_cpp_param_raw_set(Params, IsMac, #{})
            end,
            {values, Muts0, Used0} = xar_cpp_collect_muts_and_used(Body, WantPs, #{}, #{}),
            Muts = case (al_len(maps:keys(Muts0)) =:= 0) of
                true -> nil;
                false -> Muts0
            end,
            StblIn = al_put(al_put(xar_cpp_stbl_in_fn(StblTp), "__cpp_muts", Muts), "__cpp_cur_ret_ty", nil),
            StblFn0 = xar_cpp_record_param_types(Pnames, Ptypes, StblIn),
            StblFn = xar_cpp_record_param_lists(Pnames, Params, IsMac, Env1, StblFn0),
            InferredMv = case al_truthy(HasRet) of
                true -> 0;
                false -> xar_cpp_body_values_arity(Body)
            end,
            MultiRet = case case al_truthy(HasRet) of true -> xar_cpp_multi_ret_ty_p(RetTyExpr); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (InferredMv >= 2)
            end,
            RetAnn = case al_truthy(HasRet) of
                true -> xar_cpp_render_ret_type_tp(RetTyExpr, Kw, Env1, StblFn, Tpset);
                false -> case (InferredMv >= 2) of
                    true -> xar_cpp_tuple_alval_loop(InferredMv, nil);
                    false -> "AlVal"
                end
            end,
            RetMode = case ((RetAnn =:= "AlVal") orelse (al_len(RetAnn) =:= 0)) of
                true -> "ret";
                false -> "ret-typed"
            end,
            StblBody = case (RetMode =:= "ret-typed") of
                true -> al_put(StblFn, "__cpp_cur_ret_ty", RetAnn);
                false -> al_put(StblFn, "__cpp_cur_ret_ty", nil)
            end,
            UniqAll = case (al_truthy(HasRet) andalso al_truthy(xar_ty_is_unique_p(RetTyExpr))) of
                true -> xar_append_fast(UniqPs, [("-> " ++ al_str(RetTyExpr))]);
                false -> UniqPs
            end,
            CapS = case al_truthy(HasCap) of
                true -> xar_fmt_cap_spec(CapSpec);
                false -> case (not (Evars =:= nil orelse Evars =:= [])) of
                    true -> string_join(Evars, " ");
                    false -> nil
                end
            end,
            KindCmt = case (KindTag =:= "local") of
                true -> "// local\n";
                false -> case al_truthy(IsMac) of
                    true -> "// macro\n";
                    false -> ""
                end
            end,
            CapCmt = case (CapS =:= nil orelse CapS =:= []) of
                true -> "";
                false -> ("// effects: " ++ xar_cpp_sanitize_comment(CapS, nil) ++ "\n")
            end,
            UniqCmt = case (UniqAll =:= nil orelse UniqAll =:= []) of
                true -> "";
                false -> ("// !unique: " ++ xar_cpp_sanitize_comment(string_join(UniqAll, ", "), nil) ++ "\n")
            end,
            Used1 = case ((WantPs =:= nil orelse WantPs =:= []) orelse (Reqs =:= nil orelse Reqs =:= [])) of
                true -> Used0;
                false -> xar_cpp_collect_form_refs_in(Reqs, WantPs, Used0)
            end,
            Used2 = case ((WantPs =:= nil orelse WantPs =:= []) orelse (Ens =:= nil orelse Ens =:= [])) of
                true -> Used1;
                false -> xar_cpp_collect_form_refs_in(Ens, WantPs, Used1)
            end,
            UsedSyms = case ((WantPs =:= nil orelse WantPs =:= []) orelse (Decs =:= nil orelse Decs =:= [])) of
                true -> Used2;
                false -> xar_cpp_collect_form_refs_in(Decs, WantPs, Used2)
            end,
            DecS = xar_cpp_render_contract_comments(Decs, "decreases", Env1, StblFn, nil),
            ReqS = xar_cpp_render_contract_asserts(Reqs, "requires", Env1, StblFn, nil),
            Pstr = xar_cpp_fmt_params_def(Pnames, Ptypes, Params, HasRest, UsedSyms, IsMac),
            Bstr = case (Ens =:= nil orelse Ens =:= []) of
                true -> xar_cpp_render_stmts(Body, RetMode, 1, Env1, StblBody, MultiRet, nil);
                false -> case al_truthy(MultiRet) of
                    true -> (xar_cpp_render_contract_comments(Ens, "ensures", Env1, StblFn, nil) ++ xar_cpp_render_stmts(Body, RetMode, 1, Env1, StblBody, MultiRet, nil));
                    false -> {values, ResNm, EnvEns} = xar_cpp_env_alloc(result, Env1),
                    StblEns = case (is_list(RetAnn) andalso (not (RetAnn =:= "AlVal"))) of
                        true -> al_put(StblFn, ("__cpp_ltype_" ++ ResNm), RetAnn);
                        false -> StblFn
                    end,
                    ResBind = case ((is_list(Body) andalso Body =/= []) andalso
                        al_null(al_cdr(Body)) andalso
                        (not al_truthy(xar_cpp_compound_form_p(al_car(Body))))) of
                        true -> ("  const " ++ RetAnn ++ " " ++ ResNm ++ " = " ++ xar_cpp_render_ret_expr(al_car(Body), Env1, StblBody) ++ ";\n");
                        false -> ("  const " ++ RetAnn ++ " " ++ ResNm ++ " = [&]() -> " ++ RetAnn ++ " {\n" ++ xar_cpp_render_stmts(Body, RetMode, 2, Env1, StblBody, nil, nil) ++ "  }();\n")
                    end,
                    (ResBind ++ xar_cpp_render_contract_asserts(Ens, "ensures", EnvEns, StblEns, nil) ++ "  return " ++ ResNm ++ ";\n")
                end
            end,
            (KindCmt ++ CapCmt ++ UniqCmt ++ Tdecl ++ "[[nodiscard]] " ++ RetAnn ++ " " ++ FnName ++ "(" ++ Pstr ++ ") {\n" ++ DecS ++ ReqS ++ Bstr ++ "}\n\n")
    end.

%% Prepare deduplicated C++20 struct field names, constructor param names, and field types (boxing recursive/incomplete types in `AlBox<T>`).
xar_cpp_prep_struct_fields(Fields, Env, Stbl, Kw, Tpset, BoxSet, AccFn, AccPn, AccT, SeenF) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> {values, lists:reverse(AccFn), lists:reverse(AccPn), lists:reverse(AccT)};
        false ->
            {values, Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            Fbase = xar_cpp_sanitize_ident(al_str(Fsym), Kw),
            Fnm = case maps:is_key(Fbase, SeenF) of
                true -> xar_mangle_fresh(Fbase, 2, SeenF, SeenF);
                false -> Fbase
            end,
            Pnm = Fnm,
            StblB = case ((BoxSet =:= nil orelse BoxSet =:= []) orelse (Stbl =:= nil orelse Stbl =:= [])) of
                true -> Stbl;
                false -> al_put(Stbl, "__cpp_box_types", BoxSet)
            end,
            Fty = case al_truthy(HasTy) of
                true -> xar_cpp_render_type_tp(Ty, Kw, Env, StblB, Tpset);
                false -> "AlVal"
            end,
            xar_cpp_prep_struct_fields(
                al_cdr(Fields),
                Env,
                Stbl,
                Kw,
                Tpset,
                BoxSet,
                al_cons(Fnm, AccFn),
                al_cons(Pnm, AccPn),
                al_cons(Fty, AccT),
                al_put(SeenF, Fnm, true)
            )
    end.

%% Format C++20 struct member declarations as 2-space indented `Type field;` lines.
xar_cpp_struct_field_lines(Fnames, Ftypes, Acc) ->
    case (Fnames =:= nil orelse Fnames =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_cpp_struct_field_lines(
                al_cdr(Fnames),
                al_cdr(Ftypes),
                al_cons(("  " ++ al_car(Ftypes) ++ " " ++ al_car(Fnames) ++ ";\n"), Acc)
            )
    end.

%% Format brace-initializer arguments as comma-separated `std::move(param)` items for C++20 constructors.
xar_cpp_ctor_inits(Pnames, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false -> xar_cpp_ctor_inits(al_cdr(Pnames), al_cons(("std::move(" ++ al_car(Pnames) ++ ")"), Acc))
    end.

%% Render `(struct ...)` / `(defstruct ...)` as a C++20 `struct Name { ... };` plus an inline `make_name` constructor unless user-defined.
xar_cpp_render_defstruct_env(Form, Env, Stbl, FwdTypes, BoxSet) ->
    {values, _Ssym, SnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Cm = xar_env_curmod(Env),
    Slow = string:lowercase(SnameRaw),
    Cname = xar_cpp_decl_pascal(SnameRaw, Cm, Stbl, Kw),
    WasFwd = ((not (FwdTypes =:= nil orelse FwdTypes =:= [])) andalso maps:is_key(Slow, FwdTypes)),
    {values, Tvars, Tpset} = xar_cpp_disambig_tparams(Tparams, Kw, Env, Stbl, [Cname]),
    Tdecl = xar_cpp_fmt_tparams_decl_opts(Tvars, (not al_truthy(WasFwd)), nil),
    TdeclCtor = xar_cpp_fmt_tparams_decl(Tvars, nil),
    Tuse = xar_cpp_fmt_tparams_use(Tvars),
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams),
    Fields = xar_struct_fields_ctx(
        Form,
        StblTp,
        case (Tpset =:= nil orelse Tpset =:= []) of
            true -> #{};
            false -> Tpset
        end,
        xar_env_to_mod_ctx(Env)
    ),
    Bset = al_put(case (BoxSet =:= nil orelse BoxSet =:= []) of
    true -> #{};
    false -> BoxSet
end, Slow, true),
    {values, Fnames, Pnames, Ftypes} = xar_cpp_prep_struct_fields(Fields, Env, StblTp, Kw, Tpset, Bset, nil, nil, nil, #{}),
    Sdef = case (Fnames =:= nil orelse Fnames =:= []) of
        true -> (Tdecl ++ "struct " ++ Cname ++ " {};\n\n");
        false -> (Tdecl ++ "struct " ++ Cname ++ " {\n" ++ xar_cpp_struct_field_lines(Fnames, Ftypes, nil) ++ "};\n\n")
    end,
    MakeRaw = ("make-" ++ SnameRaw),
    UserHasMake = (not al_null(maps:get(MakeRaw, xar_env_rmap(Env), nil))),
    MakeFn = xar_cpp_sanitize_ident(MakeRaw, Kw),
    Ctor = case al_truthy(UserHasMake) of
        true -> "";
        false -> (TdeclCtor ++ "[[nodiscard]] inline " ++ Cname ++ Tuse ++ " " ++ MakeFn ++ "(" ++ xar_cpp_ctor_params(Pnames, Ftypes, nil) ++ ") {\n" ++ "  return " ++ Cname ++ Tuse ++ "{" ++ xar_cpp_ctor_inits(Pnames, nil) ++ "};\n" ++ "}\n\n")
    end,
    (Sdef ++ Ctor).

%% Collect PascalCase names of a `data`/`deftype` ADT and all its variants for seeding template-parameter disambiguation.
xar_cpp_data_decl_names(Variants, Tname, Cm, Stbl, Kw, SingleSame, Acc) ->
    case (Variants =:= nil orelse Variants =:= []) of
        true -> al_cons(Tname, Acc);
        false ->
            V = al_car(Variants),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Vname0 = xar_cpp_decl_pascal(Vraw, Cm, Stbl, Kw),
            Vname = case ((not al_truthy(SingleSame)) andalso (Vname0 =:= Tname)) of
                true -> (Vname0 ++ "Variant");
                false -> Vname0
            end,
            xar_cpp_data_decl_names(
                al_cdr(Variants),
                Tname,
                Cm,
                Stbl,
                Kw,
                SingleSame,
                [Vname | al_cons(Vname0, Acc)]
            )
    end.

%% Check whether a type AST expression references any type name in `tset` (for recursive or forward-referenced types).
xar_cpp_ty_refs_set_p(Ty, Tset) ->
    case (Tset =:= nil orelse Tset =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> {values, _Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
            maps:is_key(Nm, Tset);
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                true -> {values, _Isb_1, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                case maps:is_key(Hn, Tset) of
                    true -> true;
                    false -> case ((Hn =:= "?") orelse (Hn =:= "tuple") orelse (Hn =:= "pair") orelse (Hn =:= "struct")) of
                        true -> xar_cpp_ty_list_refs_set_p(al_cdr(Ty), Tset);
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Check whether any type expression in a list references a type in `tset`.
xar_cpp_ty_list_refs_set_p(Tys, Tset) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_cpp_ty_refs_set_p(al_car(Tys), Tset)) of
            true -> true;
            false -> xar_cpp_ty_list_refs_set_p(al_cdr(Tys), Tset)
        end
    end.

%% Collect into `acc` every type name from `cand-set` referenced directly (or inside `?`/`pair`/`tuple`) by `ty`.
xar_cpp_collect_ty_refs(Ty, CandSet, Acc) ->
    case (CandSet =:= nil orelse CandSet =:= []) of
        true -> Acc;
        false -> case is_atom(Ty) of
            true -> {values, _Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
            case maps:is_key(Nm, CandSet) of
                true -> al_put(Acc, Nm, true);
                false -> Acc
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                true -> {values, _Isb_1, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                A1 = case maps:is_key(Hn, CandSet) of
                    true -> al_put(Acc, Hn, true);
                    false -> Acc
                end,
                xar_cpp_collect_ty_list_refs(al_cdr(Ty), CandSet, A1);
                false -> Acc
            end
        end
    end.

%% Collect type references across a list of type expressions.
xar_cpp_collect_ty_list_refs(Tys, CandSet, Acc) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> Acc;
        false ->
            xar_cpp_collect_ty_list_refs(
                al_cdr(Tys),
                CandSet,
                xar_cpp_collect_ty_refs(al_car(Tys), CandSet, Acc)
            )
    end.

%% Collect type references from a list of struct/variant field descriptors.
xar_cpp_collect_fields_ty_refs(Fields, CandSet, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            {values, _Fs, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            xar_cpp_collect_fields_ty_refs(
                al_cdr(Fields),
                CandSet,
                case al_truthy(HasTy) of
                    true -> xar_cpp_collect_ty_refs(Ty, CandSet, Acc);
                    false -> Acc
                end
            )
    end.

%% Collect type references across all variants of a `(data ...)` / `(deftype ...)` form.
xar_cpp_collect_variants_ty_refs(Vs, CandSet, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vs),
            xar_cpp_collect_variants_ty_refs(
                al_cdr(Vs),
                CandSet,
                case (is_list(V) andalso V =/= []) of
                    true -> xar_cpp_collect_fields_ty_refs(al_cdr(V), CandSet, Acc);
                    false -> Acc
                end
            )
    end.

%% Test whether any variant field in a `(data ...)` / `(deftype ...)` form references `tlow` (self-recursive ADT).
xar_cpp_fields_ref_self_p(Fields, Tlow) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> nil;
        false ->
            {values, _Fs, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            case (al_truthy(HasTy) andalso al_truthy(xar_cpp_ty_refs_set_p(Ty, al_put(#{}, Tlow, true)))) of
                true -> true;
                false -> xar_cpp_fields_ref_self_p(al_cdr(Fields), Tlow)
            end
    end.

%% Test whether any variant of an ADT is self-recursive.
xar_cpp_data_is_self_rec_p(Variants, Tlow) ->
    case (not (is_list(Variants) andalso Variants =/= [])) of
        true -> nil;
        false ->
            V = al_car(Variants),
            case ((is_list(V) andalso V =/= []) andalso al_truthy(xar_cpp_fields_ref_self_p(al_cdr(V), Tlow))) of
                true -> true;
                false -> xar_cpp_data_is_self_rec_p(al_cdr(Variants), Tlow)
            end
    end.

%% Collect variant type expressions (`Variant` or `Variant<A>`) for `using Name = std::variant<...>;`.
xar_cpp_data_variant_types(Variants, Tname, Tvars, Cm, Stbl, Kw, SingleSame, Acc) ->
    case (Variants =:= nil orelse Variants =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Variants),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Vname0 = xar_cpp_decl_pascal(Vraw, Cm, Stbl, Kw),
            Vname = case ((not al_truthy(SingleSame)) andalso (Vname0 =:= Tname)) of
                true -> (Vname0 ++ "Variant");
                false -> Vname0
            end,
            Tuse = xar_cpp_fmt_tparams_use(Tvars),
            xar_cpp_data_variant_types(
                al_cdr(Variants),
                Tname,
                Tvars,
                Cm,
                Stbl,
                Kw,
                SingleSame,
                al_cons((Vname ++ Tuse), Acc)
            )
    end.

%% Emit forward `struct Variant;` declarations (with `= AlVal` defaults on first decl) for recursive or forward-referenced C++20 ADTs.
xar_cpp_render_data_fwd_decls(Variants, Tname, Tvars, Cm, Stbl, Kw, SingleSame, Acc) ->
    case (Variants =:= nil orelse Variants =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            V = al_car(Variants),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Vname0 = xar_cpp_decl_pascal(Vraw, Cm, Stbl, Kw),
            Vname = case ((not al_truthy(SingleSame)) andalso (Vname0 =:= Tname)) of
                true -> (Vname0 ++ "Variant");
                false -> Vname0
            end,
            Tdecl = xar_cpp_fmt_tparams_decl_opts(Tvars, true, nil),
            xar_cpp_render_data_fwd_decls(
                al_cdr(Variants),
                Tname,
                Tvars,
                Cm,
                Stbl,
                Kw,
                SingleSame,
                al_cons((Tdecl ++ "struct " ++ Vname ++ ";\n"), Acc)
            )
    end.

%% Render each `(data ...)` / `(deftype ...)` ADT variant as a C++20 `struct` definition.
xar_cpp_render_data_variants(Variants, Env, Tname, Tvars, Tpset, Stbl, Kw, SingleSame, WithDefs, BoxSet, Acc) ->
    case (Variants =:= nil orelse Variants =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            V = al_car(Variants),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Vname0 = xar_cpp_decl_pascal(Vraw, xar_env_curmod(Env), Stbl, Kw),
            Vname = case ((not al_truthy(SingleSame)) andalso (Vname0 =:= Tname)) of
                true -> (Vname0 ++ "Variant");
                false -> Vname0
            end,
            Fields = case (is_list(V) andalso V =/= []) of
                true -> al_cdr(V);
                false -> nil
            end,
            Tdecl = xar_cpp_fmt_tparams_decl_opts(Tvars, WithDefs, nil),
            {values, Fnames, _Pnames, Ftypes} = xar_cpp_prep_struct_fields(Fields, Env, Stbl, Kw, Tpset, BoxSet, nil, nil, nil, #{}),
            Vdef = case (Fnames =:= nil orelse Fnames =:= []) of
                true -> (Tdecl ++ "struct " ++ Vname ++ " {};\n\n");
                false -> (Tdecl ++ "struct " ++ Vname ++ " {\n" ++ xar_cpp_struct_field_lines(Fnames, Ftypes, nil) ++ "};\n\n")
            end,
            xar_cpp_render_data_variants(
                al_cdr(Variants),
                Env,
                Tname,
                Tvars,
                Tpset,
                Stbl,
                Kw,
                SingleSame,
                WithDefs,
                BoxSet,
                al_cons(Vdef, Acc)
            )
    end.

%% Render an algebraic `(data ...)` / `(deftype ...)` type as variant structs + `using Name = std::variant<...>;` (or `std::monostate` when empty).
xar_cpp_render_data_env(Form, Env, Stbl, FwdTypes, BoxSet) ->
    {values, _Tsym, TnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Cm = xar_env_curmod(Env),
    Tlow = string:lowercase(TnameRaw),
    Tname = xar_cpp_decl_pascal(TnameRaw, Cm, Stbl, Kw),
    Vs = al_cdr(al_cdr(Form)),
    SingleSame = case (is_list(Vs) andalso Vs =/= []) of
        true ->
            case al_null(al_cdr(Vs)) of
                true ->
                    begin
                        V0 = al_car(Vs),
                        Vraw = case (is_list(V0) andalso V0 =/= []) of
                            true -> al_str(al_car(V0));
                            false -> al_str(V0)
                        end,
                        (xar_cpp_decl_pascal(Vraw, Cm, Stbl, Kw) =:= Tname)
                    end;
                false -> nil
            end;
        false -> nil
    end,
    DeclNames = xar_cpp_data_decl_names(Vs, Tname, Cm, Stbl, Kw, SingleSame, nil),
    WasFwd = ((not (FwdTypes =:= nil orelse FwdTypes =:= [])) andalso maps:is_key(Tlow, FwdTypes)),
    {values, Tvars, Tpset} = xar_cpp_disambig_tparams(Tparams, Kw, Env, Stbl, DeclNames),
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams),
    TdeclDef = xar_cpp_fmt_tparams_decl_opts(Tvars, true, nil),
    IsRec = case (not al_truthy(SingleSame)) of
        true ->
            case (not (Vs =:= nil orelse Vs =:= [])) of
                true ->
                    xar_cpp_data_is_self_rec_p(Vs, Tlow);
                false -> nil
            end;
        false -> nil
    end,
    Vtypes = xar_cpp_data_variant_types(Vs, Tname, Tvars, Cm, Stbl, Kw, SingleSame, nil),
    Bset = al_put(case (BoxSet =:= nil orelse BoxSet =:= []) of
    true -> #{};
    false -> BoxSet
end, Tlow, true),
    AliasDef = case al_truthy(SingleSame) of
        true -> "";
        false -> case (Vtypes =:= nil orelse Vtypes =:= []) of
            true -> (TdeclDef ++ "using " ++ Tname ++ " = std::monostate;\n\n");
            false -> (TdeclDef ++ "using " ++ Tname ++ " = std::variant<" ++ string_join(Vtypes, ", ") ++ ">;\n\n")
        end
    end,
    case al_truthy(WasFwd) of
        true -> xar_cpp_render_data_variants(Vs, Env, Tname, Tvars, Tpset, StblTp, Kw, SingleSame, nil, Bset, nil);
        false -> case al_truthy(IsRec) of
            true -> (xar_cpp_render_data_fwd_decls(Vs, Tname, Tvars, Cm, Stbl, Kw, SingleSame, nil) ++ AliasDef ++ xar_cpp_render_data_variants(Vs, Env, Tname, Tvars, Tpset, StblTp, Kw, SingleSame, nil, Bset, nil));
            false -> (xar_cpp_render_data_variants(Vs, Env, Tname, Tvars, Tpset, StblTp, Kw, SingleSame, true, Bset, nil) ++ AliasDef)
        end
    end.

%% Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a C++20 `using` alias.
xar_cpp_render_type_alias_env(Form, Env, Stbl) ->
    {values, _Tsym, TnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Cname = xar_cpp_decl_pascal(TnameRaw, xar_env_curmod(Env), Stbl, Kw),
    {values, Tvars, Tpset} = xar_cpp_disambig_tparams(Tparams, Kw, Env, Stbl, [Cname]),
    Tdecl = xar_cpp_fmt_tparams_decl_opts(Tvars, true, nil),
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams),
    Rhs = xar_cpp_render_type_tp(al_car(al_cdr(al_cdr(Form))), Kw, Env, StblTp, Tpset),
    (Tdecl ++ "using " ++ Cname ++ " = " ++ Rhs ++ ";\n\n").

%% Render `(import ...)` forms as clean C++20 `// using ...` / `// namespace ...` comments.
xar_cpp_render_import(Args, Kw) ->
    case ((Args =:= nil orelse Args =:= []) orelse (not is_atom(al_car(Args)))) of
        true -> "";
        false ->
            Mraw = al_str(al_car(Args)),
            Ns = xar_cpp_fmt_mod_path(Mraw, Kw),
            {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(Args), nil, nil, nil, nil),
            case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                true -> ("// using " ++ xar_cpp_sanitize_comment(
    (Ns ++ "::{" ++ string_join(xar_export_names(Onlys, nil), ", ") ++ "}"),
    nil
) ++ "\n");
                false -> case al_truthy(HasAl) of
                    true -> ("// namespace " ++ xar_cpp_sanitize_comment((xar_cpp_sanitize_ident(al_str(Alias), Kw) ++ " = " ++ Ns), nil) ++ "  (import " ++ xar_cpp_sanitize_comment(Mraw, nil) ++ ")\n");
                    false -> ("// using namespace " ++ xar_cpp_sanitize_comment(Ns, nil) ++ "  (import " ++ xar_cpp_sanitize_comment(Mraw, nil) ++ ")\n")
                end
            end
    end.

%% Compute last-definition indices for value/type deduplication plus the set of raw value names defined in this scope.
xar_cpp_scope_last_defs(Forms, Idx, Env, Stbl, LastVal, LastTy, AllTys, RawVals) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, LastVal, LastTy, AllTys, RawVals};
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_cpp_scope_last_defs(Rem, al_wrap((Idx + 1)), Env, Stbl, LastVal, LastTy, AllTys, RawVals);
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    case al_truthy(xar_cpp_is_fn_or_macro_p(F)) of
                        true -> {values, Fraw, _Kt} = xar_cpp_fn_form_info(F),
                        Cn = xar_cpp_fn_name_for(Fraw, Cm, Kw),
                        xar_cpp_scope_last_defs(
                            Rem,
                            al_wrap((Idx + 1)),
                            Env,
                            Stbl,
                            al_put(LastVal, Cn, Idx),
                            LastTy,
                            AllTys,
                            al_put(RawVals, Fraw, true)
                        );
                        false -> case ((Hn =:= "defvar") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                            true -> Raw = al_str(al_car(al_cdr(F))),
                            Vn = xar_cpp_sanitize_ident(Raw, Kw),
                            xar_cpp_scope_last_defs(
                                Rem,
                                al_wrap((Idx + 1)),
                                Env,
                                Stbl,
                                al_put(LastVal, Vn, Idx),
                                LastTy,
                                AllTys,
                                al_put(RawVals, Raw, true)
                            );
                            false -> case ((al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) orelse
                                    al_truthy(xar_str_eq2(Hn, "data", "deftype")) orelse
                                    (Hn =:= "type") orelse
                                    (Hn =:= "newtype")) andalso
                                (Flen >= 2) andalso
                                (is_atom(al_car(al_cdr(F))) orelse
                                    (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                true -> {values, _Ts, Traw, _Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                                Cn_1 = xar_cpp_decl_pascal(Traw, Cm, Stbl, Kw),
                                Tlow = string:lowercase(Traw),
                                xar_cpp_scope_last_defs(
                                    Rem,
                                    al_wrap((Idx + 1)),
                                    Env,
                                    Stbl,
                                    LastVal,
                                    al_put(LastTy, Cn_1, Idx),
                                    case (Hn =:= "type") of
                                        true -> AllTys;
                                        false -> al_put(AllTys, Tlow, true)
                                    end,
                                    RawVals
                                );
                                false -> xar_cpp_scope_last_defs(Rem, al_wrap((Idx + 1)), Env, Stbl, LastVal, LastTy, AllTys, RawVals)
                            end
                        end
                    end
            end
    end.

%% Collect raw names of functions, macros, and `defvar`s directly defined inside a module body.
xar_cpp_mod_local_vals(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case al_truthy(xar_cpp_is_fn_or_macro_p(F)) of
                true -> {values, Fraw, _Kt} = xar_cpp_fn_form_info(F),
                xar_cpp_mod_local_vals(Rem, al_put(Acc, Fraw, true));
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (al_car(F) =:= defvar) andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_car(al_cdr(F)))) of
                    true -> xar_cpp_mod_local_vals(Rem, al_put(Acc, al_str(al_car(al_cdr(F))), true));
                    false -> xar_cpp_mod_local_vals(Rem, Acc)
                end
            end
    end.

%% Check whether an expression references any symbol in `outer-vals` that is not shadowed by `local-vals`.
xar_cpp_expr_refs_outer_p(Expr, OuterVals, LocalVals) ->
    case is_atom(Expr) of
        true -> S = al_str(Expr),
        (maps:is_key(S, OuterVals) andalso (not maps:is_key(S, LocalVals)));
        false -> case (not (is_list(Expr) andalso Expr =/= [])) of
            true -> nil;
            false -> case (is_atom(al_car(Expr)) andalso ((al_car(Expr) =:= quote) orelse (al_car(Expr) =:= quasiquote))) of
                true -> nil;
                false -> case xar_cpp_expr_refs_outer_p(al_car(Expr), OuterVals, LocalVals) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xar_cpp_expr_refs_outer_p(al_cdr(Expr), OuterVals, LocalVals)
                end
            end
        end
    end.

%% Check whether an inline `(module ...)` body references any enclosing-scope `def`/`defmacro`/`defvar`.
xar_cpp_mod_refs_outer_p(ModBody, RawVals) ->
    case (al_len(maps:keys(RawVals)) =:= 0) of
        true -> nil;
        false ->
            Lvals = xar_cpp_mod_local_vals(ModBody, #{}),
            xar_cpp_expr_refs_outer_p(ModBody, RawVals, Lvals)
    end.

%% Test whether a top-level/module form is a type declaration (`struct`/`defstruct`/`data`/`deftype`/`type`).
xar_cpp_type_decl_form_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    begin
                        Hn = al_str(al_car(F)),
                        Flen = xar_proper_list_len(F),
                        case case (al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) orelse
                            al_truthy(xar_str_eq2(Hn, "data", "deftype"))) of
                            true ->
                                ((Flen >= 2) andalso
                                    (is_atom(al_car(al_cdr(F))) orelse
                                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F)))))));
                            false -> nil
                        end of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (((Hn =:= "type") orelse (Hn =:= "newtype")) andalso
                                    (Flen >= 3) andalso
                                    (is_atom(al_car(al_cdr(F))) orelse
                                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F)))))))
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Collect type references from an impl's member parameter and return annotations for C++20 forward decls.
xar_cpp_impl_ty_refs_loop(Ds, AllTys, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false ->
            {values, Params, HasRet, Ret} = xar_def_sig_parts(al_car(Ds)),
            A1 = xar_cpp_collect_fields_ty_refs(Params, AllTys, Acc),
            A2 = case al_truthy(HasRet) of
                true -> xar_cpp_collect_ty_refs(Ret, AllTys, A1);
                false -> A1
            end,
            xar_cpp_impl_ty_refs_loop(al_cdr(Ds), AllTys, A2)
    end.

%% Identify sibling `struct`/`data` types referenced before their definition (including top-level types
%% used in caller-side impl prototypes hoisted into an earlier module namespace) so they get forward decls.
xar_cpp_find_fwd_types(Forms, Idx, LastTy, AllTys, Defined, Env, Stbl, NeedFwd) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> NeedFwd;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_str(al_car(F)) =:= "import")) of
                true -> xar_cpp_find_fwd_types(
                    Rem,
                    al_wrap((Idx + 1)),
                    LastTy,
                    AllTys,
                    Defined,
                    xar_cpp_env_apply_import(Env, F, Stbl),
                    Stbl,
                    NeedFwd
                );
                false -> case al_truthy(xar_impl_form_p(F)) of
                    true -> {values, Traw, Ty} = xar_impl_hdr(F),
                    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
                    Tmod = xar_trait_key_mod(Tkey, Stbl),
                    Hoisted = (((Cm =:= nil orelse Cm =:= []) andalso (not (Tmod =:= nil orelse Tmod =:= []))) orelse
                        ((Cm =:= Tmod) andalso (not al_null(xar_trait_form_of(Tkey, Stbl))))),
                    Nf2 = case al_truthy(Hoisted) of
                        true ->
                            Refs = xar_cpp_impl_ty_refs_loop(xar_impl_members(F), AllTys, xar_cpp_collect_ty_refs(Ty, AllTys, #{})),
                            xar_cpp_mark_undef_refs(maps:keys(Refs), #{}, "", NeedFwd);
                        false -> NeedFwd
                    end,
                    xar_cpp_find_fwd_types(Rem, al_wrap((Idx + 1)), LastTy, AllTys, Defined, Env, Stbl, Nf2);
                    false -> case (not al_truthy(xar_cpp_type_decl_form_p(F))) of
                        true -> xar_cpp_find_fwd_types(Rem, al_wrap((Idx + 1)), LastTy, AllTys, Defined, Env, Stbl, NeedFwd);
                        false -> Hn = al_str(al_car(F)),
                        {values, _Ts, Traw_1, _Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                        Cn = xar_cpp_decl_pascal(Traw_1, Cm, Stbl, Kw),
                        Tlow = string:lowercase(Traw_1),
                        case (not (maps:get(Cn, LastTy, nil) =:= Idx)) of
                            true -> xar_cpp_find_fwd_types(Rem, al_wrap((Idx + 1)), LastTy, AllTys, Defined, Env, Stbl, NeedFwd);
                            false ->
                                Refs_1 = case al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) of
                                    true -> Fields = xar_struct_fields_ctx(F, Stbl, #{}, xar_env_to_mod_ctx(Env)),
                                    xar_cpp_collect_fields_ty_refs(Fields, AllTys, #{});
                                    false -> case al_truthy(xar_str_eq2(Hn, "data", "deftype")) of
                                        true -> xar_cpp_collect_variants_ty_refs(al_cdr(al_cdr(F)), AllTys, #{});
                                        false -> case ((Hn =:= "type") orelse (Hn =:= "newtype")) of
                                            true -> xar_cpp_collect_ty_refs(al_car(al_cdr(al_cdr(F))), AllTys, #{});
                                            false -> #{}
                                        end
                                    end
                                end,
                                Nf2_1 = xar_cpp_mark_undef_refs(maps:keys(Refs_1), Defined, Tlow, NeedFwd),
                                xar_cpp_find_fwd_types(
                                    Rem,
                                    al_wrap((Idx + 1)),
                                    LastTy,
                                    AllTys,
                                    al_put(Defined, Tlow, true),
                                    Env,
                                    Stbl,
                                    Nf2_1
                                )
                        end
                    end
                end
            end
    end.

%% Add any referenced type in `ks` that is neither already defined nor equal to `self-low` into `need-fwd`.
xar_cpp_mark_undef_refs(Ks, Defined, SelfLow, NeedFwd) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> NeedFwd;
        false ->
            K = al_car(Ks),
            xar_cpp_mark_undef_refs(
                al_cdr(Ks),
                Defined,
                SelfLow,
                case ((K =:= SelfLow) orelse maps:is_key(K, Defined)) of
                    true -> NeedFwd;
                    false -> al_put(NeedFwd, K, true)
                end
            )
    end.

%% Emit forward declarations (`struct B;` or variant structs + `using B = std::variant<...>;`) for sibling types referenced before definition.
xar_cpp_emit_fwd_types_loop(Forms, Idx, LastTy, NeedFwd, Env, Stbl, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> (bytes_concat(lists:reverse(Acc)) ++ "\n")
            end;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            case (not al_truthy(xar_cpp_type_decl_form_p(F))) of
                true -> xar_cpp_emit_fwd_types_loop(Rem, al_wrap((Idx + 1)), LastTy, NeedFwd, Env, Stbl, Acc);
                false ->
                    Hn = al_str(al_car(F)),
                    {values, _Ts, Traw, Tparams} = xar_split_type_hdr(al_car(al_cdr(F))),
                    Cn = xar_cpp_decl_pascal(Traw, Cm, Stbl, Kw),
                    Tlow = string:lowercase(Traw),
                    case ((not (maps:get(Cn, LastTy, nil) =:= Idx)) orelse (not maps:is_key(Tlow, NeedFwd))) of
                        true -> xar_cpp_emit_fwd_types_loop(Rem, al_wrap((Idx + 1)), LastTy, NeedFwd, Env, Stbl, Acc);
                        false -> case al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) of
                            true -> {values, Tvars, _Tpset} = xar_cpp_disambig_tparams(Tparams, Kw, Env, Stbl, [Cn]),
                            Tdecl = xar_cpp_fmt_tparams_decl_opts(Tvars, true, nil),
                            xar_cpp_emit_fwd_types_loop(
                                Rem,
                                al_wrap((Idx + 1)),
                                LastTy,
                                NeedFwd,
                                Env,
                                Stbl,
                                al_cons((Tdecl ++ "struct " ++ Cn ++ ";\n"), Acc)
                            );
                            false -> case al_truthy(xar_str_eq2(Hn, "data", "deftype")) of
                                true -> Vs = al_cdr(al_cdr(F)),
                                SingleSame = case (is_list(Vs) andalso Vs =/= []) of
                                    true ->
                                        case al_null(al_cdr(Vs)) of
                                            true ->
                                                begin
                                                    V0 = al_car(Vs),
                                                    Vraw = case (is_list(V0) andalso V0 =/= []) of
                                                        true -> al_str(al_car(V0));
                                                        false -> al_str(V0)
                                                    end,
                                                    (xar_cpp_decl_pascal(Vraw, Cm, Stbl, Kw) =:= Cn)
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end,
                                DeclNames = xar_cpp_data_decl_names(Vs, Cn, Cm, Stbl, Kw, SingleSame, nil),
                                {values, Tvars_1, _Tpset_1} = xar_cpp_disambig_tparams(Tparams, Kw, Env, Stbl, DeclNames),
                                Tdecl_1 = xar_cpp_fmt_tparams_decl_opts(Tvars_1, true, nil),
                                Vtypes = xar_cpp_data_variant_types(Vs, Cn, Tvars_1, Cm, Stbl, Kw, SingleSame, nil),
                                Vfwds = xar_cpp_render_data_fwd_decls(Vs, Cn, Tvars_1, Cm, Stbl, Kw, SingleSame, nil),
                                Alias = case al_truthy(SingleSame) of
                                    true -> "";
                                    false -> case (Vtypes =:= nil orelse Vtypes =:= []) of
                                        true -> (Tdecl_1 ++ "using " ++ Cn ++ " = std::monostate;\n");
                                        false -> (Tdecl_1 ++ "using " ++ Cn ++ " = std::variant<" ++ string_join(Vtypes, ", ") ++ ">;\n")
                                    end
                                end,
                                xar_cpp_emit_fwd_types_loop(
                                    Rem,
                                    al_wrap((Idx + 1)),
                                    LastTy,
                                    NeedFwd,
                                    Env,
                                    Stbl,
                                    al_cons((Vfwds ++ Alias), Acc)
                                );
                                false -> xar_cpp_emit_fwd_types_loop(Rem, al_wrap((Idx + 1)), LastTy, NeedFwd, Env, Stbl, Acc)
                            end
                        end
                    end
            end
    end.

%% Partition `forms` into Pass 1 (exports, imports, types, and modules in source order) and Pass 2 (`def`/`defmacro`/`defvar`/split module values/exprs).
xar_cpp_partition_scope(Forms, Idx, RawVals, P1, P2, SplitMods) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, lists:reverse(P1), lists:reverse(P2), SplitMods};
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            IsPair = ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))),
            Hn = case al_truthy(IsPair) of
                true -> al_str(al_car(F));
                false -> ""
            end,
            Flen = case al_truthy(IsPair) of
                true -> xar_proper_list_len(F);
                false -> 0
            end,
            IsMod = case al_truthy(IsPair) of
                true ->
                    ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F))));
                false -> nil
            end,
            case al_truthy(IsMod) of
                true -> case al_truthy(xar_cpp_mod_refs_outer_p(al_cdr(al_cdr(F)), RawVals)) of
                    true ->
                        xar_cpp_partition_scope(
                            Rem,
                            al_wrap((Idx + 1)),
                            RawVals,
                            al_cons(al_cons(Idx, F), P1),
                            al_cons(al_cons(Idx, F), P2),
                            al_put(SplitMods, Idx, true)
                        );
                    false ->
                        xar_cpp_partition_scope(
                            Rem,
                            al_wrap((Idx + 1)),
                            RawVals,
                            al_cons(al_cons(Idx, F), P1),
                            P2,
                            SplitMods
                        )
                end;
                false -> case (al_truthy(xar_cpp_type_decl_form_p(F)) orelse
                    al_truthy(xar_trait_form_p(F)) orelse
                    (al_truthy(IsPair) andalso
                        ((Hn =:= "import") orelse
                            (Hn =:= "export") orelse
                            (Hn =:= "extern-c") orelse
                            (Hn =:= "export-c")))) of
                    true -> xar_cpp_partition_scope(
                        Rem,
                        al_wrap((Idx + 1)),
                        RawVals,
                        al_cons(al_cons(Idx, F), P1),
                        P2,
                        SplitMods
                    );
                    false -> xar_cpp_partition_scope(
                        Rem,
                        al_wrap((Idx + 1)),
                        RawVals,
                        P1,
                        al_cons(al_cons(Idx, F), P2),
                        SplitMods
                    )
                end
            end
    end.

%% Build the set of `all-tys` minus `defined` (i.e. types in this scope not yet defined at the current Pass-1 point).
xar_cpp_diff_sets(Ks, Defined, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xar_cpp_diff_sets(
                al_cdr(Ks),
                Defined,
                case maps:is_key(K, Defined) of
                    true -> Acc;
                    false -> al_put(Acc, K, true)
                end
            )
    end.

%% Render the Pass 1 (type/import/export) half of a split `(module ...)` and return saved state for its Pass 2 half.
xar_cpp_render_module_p1(Form, Env, Stbl, Annotate, Docmap, DocPfx) ->
    Mname = al_str(al_car(al_cdr(Form))),
    Mlow = string:lowercase(Mname),
    Kw = xar_env_kw(Env),
    Ns = xar_cpp_fmt_mod_path(Mname, Kw),
    Body = al_cdr(al_cdr(Form)),
    Menv0 = xar_env_with_mod(xar_env_with_used(xar_cpp_env_empty(Stbl), xar_env_used(Env)), Mlow, #{}, #{}),
    Menv = xar_cpp_env_seed_top_defs(Body, Menv0),
    {values, LastVal, LastTy, AllTys, RawVals} = xar_cpp_scope_last_defs(Body, 0, Menv, Stbl, #{}, #{}, #{}, #{}),
    {values, Mp1, Mp2, Msplit} = xar_cpp_partition_scope(Body, 0, RawVals, nil, nil, #{}),
    NeedFwd = xar_cpp_find_fwd_types(Body, 0, LastTy, AllTys, #{}, Menv, Stbl, #{}),
    TypeFwds = xar_cpp_emit_fwd_types_loop(Body, 0, LastTy, NeedFwd, Menv, Stbl, nil),
    {values, Menv1, Mp1Str, MsplitSt} = xar_cpp_render_pass1(
        Mp1,
        LastTy,
        AllTys,
        NeedFwd,
        #{},
        Msplit,
        #{},
        Stbl,
        Annotate,
        Menv,
        Docmap,
        DocPfx,
        nil
    ),
    P1Inner = (TypeFwds ++ Mp1Str),
    P1Code = case (al_len(P1Inner) =:= 0) of
        true -> "";
        false -> ("namespace " ++ Ns ++ " {\n\n" ++ P1Inner ++ "}  // namespace " ++ Ns ++ "\n\n")
    end,
    State = al_vec([Ns, Body, Menv1, LastVal, Mp2, Msplit, MsplitSt, DocPfx, (al_len(P1Code) > 0)]),
    {values, P1Code, State}.

%% Render Pass 1 forms (exports, imports, types, and modules in source order) before function forward decls.
xar_cpp_render_pass1(Items, LastTy, AllTys, FwdTypes, Defined, SplitMods, SplitStates, Stbl, Annotate, Env, Docmap, DocPfx, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, Env, bytes_concat(lists:reverse(Acc)), SplitStates};
        false ->
            Item = al_car(Items),
            Idx = al_car(Item),
            F = al_cdr(Item),
            Rem = al_cdr(Items),
            Hn = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true -> al_str(al_car(F));
                false -> ""
            end,
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            case (Hn =:= "import") of
                true -> Env2 = xar_cpp_env_apply_import(Env, F, Stbl),
                Code = xar_cpp_render_import(al_cdr(F), Kw),
                NextIsImp = ((is_list(Rem) andalso Rem =/= []) andalso
                    al_pairp(al_cdr(al_car(Rem))) andalso
                    is_atom(al_car(al_cdr(al_car(Rem)))) andalso
                    (al_str(al_car(al_cdr(al_car(Rem)))) =:= "import")),
                Code2 = case ((not al_truthy(NextIsImp)) andalso (al_len(Code) > 0)) of
                    true -> (Code ++ "\n");
                    false -> Code
                end,
                Ann = case al_truthy(Annotate) of
                    true -> xar_cpp_annotate_line(F);
                    false -> ""
                end,
                xar_cpp_render_pass1(
                    Rem,
                    LastTy,
                    AllTys,
                    FwdTypes,
                    Defined,
                    SplitMods,
                    SplitStates,
                    Stbl,
                    Annotate,
                    Env2,
                    Docmap,
                    DocPfx,
                    [Code2 | al_cons(Ann, Acc)]
                );
                false -> case (Hn =:= "export") of
                    true -> Code_1 = ("// export: " ++ xar_cpp_sanitize_comment(string_join(xar_export_names(al_cdr(F), nil), ", "), nil) ++ "\n\n"),
                    Ann_1 = case al_truthy(Annotate) of
                        true -> xar_cpp_annotate_line(F);
                        false -> ""
                    end,
                    xar_cpp_render_pass1(
                        Rem,
                        LastTy,
                        AllTys,
                        FwdTypes,
                        Defined,
                        SplitMods,
                        SplitStates,
                        Stbl,
                        Annotate,
                        Env,
                        Docmap,
                        DocPfx,
                        [Code_1 | al_cons(Ann_1, Acc)]
                    );
                    false -> case (Hn =:= "extern-c") of
                        true -> Code_2 = xar_render_extern_c(F, Env, "cpp"),
                        Ann_2 = case al_truthy(Annotate) of
                            true -> xar_cpp_annotate_line(F);
                            false -> ""
                        end,
                        xar_cpp_render_pass1(
                            Rem,
                            LastTy,
                            AllTys,
                            FwdTypes,
                            Defined,
                            SplitMods,
                            SplitStates,
                            Stbl,
                            Annotate,
                            Env,
                            Docmap,
                            DocPfx,
                            [Code_2 | al_cons(Ann_2, Acc)]
                        );
                        false -> case (Hn =:= "export-c") of
                            true -> Code_3 = xar_render_export_c(F, Env, "cpp"),
                            Ann_3 = case al_truthy(Annotate) of
                                true -> xar_cpp_annotate_line(F);
                                false -> ""
                            end,
                            xar_cpp_render_pass1(
                                Rem,
                                LastTy,
                                AllTys,
                                FwdTypes,
                                Defined,
                                SplitMods,
                                SplitStates,
                                Stbl,
                                Annotate,
                                Env,
                                Docmap,
                                DocPfx,
                                [Code_3 | al_cons(Ann_3, Acc)]
                            );
                            false -> case al_truthy(xar_trait_form_p(F)) of
                                true -> Code_4 = xar_cpp_render_trait_env(F, Env, Stbl),
                                Ann_4 = case al_truthy(Annotate) of
                                    true -> xar_cpp_annotate_line(F);
                                    false -> ""
                                end,
                                Doc = xar_cpp_render_docblock_for(F, Docmap, DocPfx, Idx),
                                xar_cpp_render_pass1(
                                    Rem,
                                    LastTy,
                                    AllTys,
                                    FwdTypes,
                                    Defined,
                                    SplitMods,
                                    SplitStates,
                                    Stbl,
                                    Annotate,
                                    Env,
                                    Docmap,
                                    DocPfx,
                                    [Code_4 | [Doc | al_cons(Ann_4, Acc)]]
                                );
                                false -> case (Hn =:= "module") of
                                    true -> Cpfx = case (DocPfx =:= "t:") of
                                        true -> ("m:" ++ al_str(Idx) ++ ":");
                                        false -> ""
                                    end,
                                    case maps:is_key(Idx, SplitMods) of
                                        true ->
                                            {values, P1Code, Mstate} = xar_cpp_render_module_p1(F, Env, Stbl, Annotate, Docmap, Cpfx),
                                            Ann_5 = case (al_truthy(Annotate) andalso (al_len(P1Code) > 0)) of
                                                true -> xar_cpp_annotate_line(F);
                                                false -> ""
                                            end,
                                            Doc_1 = case (al_len(P1Code) > 0) of
                                                true -> xar_cpp_render_docblock_for(F, Docmap, DocPfx, Idx);
                                                false -> ""
                                            end,
                                            Acc2 = case (al_len(P1Code) > 0) of
                                                true -> [P1Code | [Doc_1 | al_cons(Ann_5, Acc)]];
                                                false -> Acc
                                            end,
                                            xar_cpp_render_pass1(
                                                Rem,
                                                LastTy,
                                                AllTys,
                                                FwdTypes,
                                                Defined,
                                                SplitMods,
                                                al_put(SplitStates, Idx, Mstate),
                                                Stbl,
                                                Annotate,
                                                Env,
                                                Docmap,
                                                DocPfx,
                                                Acc2
                                            );
                                        false ->
                                            Code_5 = xar_cpp_render_module_env(F, Env, Stbl, Annotate, Docmap, Cpfx),
                                            Ann_6 = case al_truthy(Annotate) of
                                                true -> xar_cpp_annotate_line(F);
                                                false -> ""
                                            end,
                                            Doc_2 = xar_cpp_render_docblock_for(F, Docmap, DocPfx, Idx),
                                            xar_cpp_render_pass1(
                                                Rem,
                                                LastTy,
                                                AllTys,
                                                FwdTypes,
                                                Defined,
                                                SplitMods,
                                                SplitStates,
                                                Stbl,
                                                Annotate,
                                                Env,
                                                Docmap,
                                                DocPfx,
                                                [Code_5 | [Doc_2 | al_cons(Ann_6, Acc)]]
                                            )
                                    end;
                                    false -> {values, _Ts, Traw, _Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                                    Cn = xar_cpp_decl_pascal(Traw, Cm, Stbl, Kw),
                                    Tlow = string:lowercase(Traw),
                                    case (not (maps:get(Cn, LastTy, nil) =:= Idx)) of
                                        true ->
                                            xar_cpp_render_pass1(
                                                Rem,
                                                LastTy,
                                                AllTys,
                                                FwdTypes,
                                                Defined,
                                                SplitMods,
                                                SplitStates,
                                                Stbl,
                                                Annotate,
                                                Env,
                                                Docmap,
                                                DocPfx,
                                                Acc
                                            );
                                        false ->
                                            UndefSet = xar_cpp_diff_sets(maps:keys(AllTys), Defined, #{}),
                                            Code_6 = case al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) of
                                                true -> xar_cpp_render_defstruct_env(F, Env, Stbl, FwdTypes, UndefSet);
                                                false -> case al_truthy(xar_str_eq2(Hn, "data", "deftype")) of
                                                    true -> xar_cpp_render_data_env(F, Env, Stbl, FwdTypes, UndefSet);
                                                    false -> case (Hn =:= "newtype") of
                                                        true -> xar_t21a_render_cpp_decl(F, Env, Stbl);
                                                        false -> xar_cpp_render_type_alias_env(F, Env, Stbl)
                                                    end
                                                end
                                            end,
                                            Ann_7 = case al_truthy(Annotate) of
                                                true -> xar_cpp_annotate_line(F);
                                                false -> ""
                                            end,
                                            Doc_3 = xar_cpp_render_docblock_for(F, Docmap, DocPfx, Idx),
                                            xar_cpp_render_pass1(
                                                Rem,
                                                LastTy,
                                                AllTys,
                                                FwdTypes,
                                                al_put(Defined, Tlow, true),
                                                SplitMods,
                                                SplitStates,
                                                Stbl,
                                                Annotate,
                                                Env,
                                                Docmap,
                                                DocPfx,
                                                [Code_6 | [Doc_3 | al_cons(Ann_7, Acc)]]
                                            )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Add both bare symbol and trailing `/member` suffix into `acc` so cross-module references match split-module forward decls.
xar_cpp_add_member_refs(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            S = al_car(Ks),
            Sl = xar_last_slash_loop(S, 0, al_len(S), -1),
            A1 = al_put(Acc, S, true),
            A2 = case ((Sl > 0) andalso (al_wrap((Sl + 1)) < al_len(S))) of
                true -> al_put(A1, al_sub(S, al_wrap((Sl + 1)), al_len(S)), true);
                false -> A1
            end,
            xar_cpp_add_member_refs(al_cdr(Ks), A2)
    end.

%% Collect prototypes for functions inside a split module referenced by any earlier form in the enclosing scope.
xar_cpp_collect_mod_needed_protos(Body, Idx, LastVal, WantRefs, Menv, Stbl, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            F = al_car(Body),
            Kw = xar_env_kw(Menv),
            Cm = xar_env_curmod(Menv),
            {values, Fraw, Ktag} = xar_cpp_fn_form_info(F),
            IsSurv = ((not (Fraw =:= nil orelse Fraw =:= [])) andalso
                (maps:get(xar_cpp_fn_name_for(Fraw, Cm, Kw), LastVal, nil) =:= Idx)),
            Proto = case (al_truthy(IsSurv) andalso maps:is_key(Fraw, WantRefs)) of
                true -> xar_cpp_render_defun_proto(F, Ktag, Menv, Stbl);
                false -> ""
            end,
            Acc2 = case (al_len(Proto) > 0) of
                true -> al_cons(Proto, Acc);
                false -> Acc
            end,
            xar_cpp_collect_mod_needed_protos(
                al_cdr(Body),
                al_wrap((Idx + 1)),
                LastVal,
                WantRefs,
                Menv,
                Stbl,
                Acc2
            )
    end.

%% Emit `namespace M { protos... }` forward decls for split modules whose functions are referenced by earlier enclosing forms.
xar_cpp_emit_split_mod_fwds(Forms, Idx, SplitMods, SplitStates, SeenRefs, Stbl, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case maps:is_key(Idx, SplitMods) of
                true ->
                    St = maps:get(Idx, SplitStates, nil),
                    Ns = al_at(St, 0),
                    Body = al_at(St, 1),
                    Menv1 = al_at(St, 2),
                    MlastVal = al_at(St, 3),
                    Want = xar_cpp_add_member_refs(maps:keys(SeenRefs), #{}),
                    Protos = xar_cpp_collect_mod_needed_protos(Body, 0, MlastVal, Want, Menv1, Stbl, nil),
                    Blk = case (al_len(Protos) =:= 0) of
                        true -> "";
                        false -> ("namespace " ++ Ns ++ " {\n" ++ Protos ++ "}  // namespace " ++ Ns ++ "\n\n")
                    end,
                    Seen2 = xar_cpp_collect_form_refs(F, SeenRefs),
                    xar_cpp_emit_split_mod_fwds(
                        Rem,
                        al_wrap((Idx + 1)),
                        SplitMods,
                        SplitStates,
                        Seen2,
                        Stbl,
                        case (al_len(Blk) > 0) of
                            true -> al_cons(Blk, Acc);
                            false -> Acc
                        end
                    );
                false ->
                    Skip = ((is_list(F) andalso F =/= []) andalso
                        is_atom(al_car(F)) andalso
                        ((al_car(F) =:= export) orelse (al_car(F) =:= import))),
                    Seen2_1 = case al_truthy(Skip) of
                        true -> SeenRefs;
                        false -> xar_cpp_collect_form_refs(F, SeenRefs)
                    end,
                    xar_cpp_emit_split_mod_fwds(Rem, al_wrap((Idx + 1)), SplitMods, SplitStates, Seen2_1, Stbl, Acc)
            end
    end.

%% Render the Pass 2 (value definitions, internal forward decls, and init blocks) half of a split `(module ...)`.
xar_cpp_render_module_p2(Mstate, Stbl, Annotate, Docmap) ->
    Ns = al_at(Mstate, 0),
    Body = al_at(Mstate, 1),
    Menv1 = al_at(Mstate, 2),
    MlastVal = al_at(Mstate, 3),
    Mp2 = al_at(Mstate, 4),
    Msplit = al_at(Mstate, 5),
    MsplitSt = al_at(Mstate, 6),
    Cpfx = al_at(Mstate, 7),
    {values, MfnFwds, MfwdSet} = xar_cpp_collect_fwd_decls_loop(Body, 0, MlastVal, nil, #{}, Menv1, Stbl, nil, #{}),
    MsplitFwds = case (al_len(maps:keys(Msplit)) =:= 0) of
        true -> "";
        false -> xar_cpp_emit_split_mod_fwds(Body, 0, Msplit, MsplitSt, #{}, Stbl, nil)
    end,
    Mp2Str = xar_cpp_render_pass2(
        Mp2,
        MlastVal,
        MsplitSt,
        al_put(Stbl, "__cpp_fwd_fns", MfwdSet),
        Annotate,
        Menv1,
        Docmap,
        Cpfx,
        nil
    ),
    Inner = (MfnFwds ++ MsplitFwds ++ Mp2Str),
    case (al_len(Inner) =:= 0) of
        true -> "";
        false -> ("namespace " ++ Ns ++ " {\n\n" ++ Inner ++ "}  // namespace " ++ Ns ++ "\n\n")
    end.

%% Render Pass 2 forms (`def`/`defmacro`/`defvar`/split module values/top-level exprs) skipping shadowed redefinitions.
xar_cpp_render_pass2(Items, LastVal, SplitStates, Stbl, Annotate, Env, Docmap, DocPfx, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Item = al_car(Items),
            Idx = al_car(Item),
            F = al_cdr(Item),
            Rem = al_cdr(Items),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            case al_truthy(xar_impl_form_p(F)) of
                true -> Code = xar_cpp_render_impl_env(F, Env, Stbl),
                Ann = case al_truthy(Annotate) of
                    true -> xar_cpp_annotate_line(F);
                    false -> ""
                end,
                Doc = xar_cpp_render_docblock_for(F, Docmap, DocPfx, Idx),
                xar_cpp_render_pass2(
                    Rem,
                    LastVal,
                    SplitStates,
                    Stbl,
                    Annotate,
                    Env,
                    Docmap,
                    DocPfx,
                    [Code | [Doc | al_cons(Ann, Acc)]]
                );
                false -> case al_truthy(xar_cpp_is_fn_or_macro_p(F)) of
                    true -> {values, Fraw, Ktag} = xar_cpp_fn_form_info(F),
                    Cn = xar_cpp_fn_name_for(Fraw, Cm, Kw),
                    case (not (maps:get(Cn, LastVal, nil) =:= Idx)) of
                        true -> xar_cpp_render_pass2(Rem, LastVal, SplitStates, Stbl, Annotate, Env, Docmap, DocPfx, Acc);
                        false ->
                            Code_1 = xar_cpp_render_defun_env(F, Ktag, Env, Stbl),
                            Ann_1 = case al_truthy(Annotate) of
                                true -> xar_cpp_annotate_line(F);
                                false -> ""
                            end,
                            Doc_1 = xar_cpp_render_docblock_for(F, Docmap, DocPfx, Idx),
                            xar_cpp_render_pass2(
                                Rem,
                                LastVal,
                                SplitStates,
                                Stbl,
                                Annotate,
                                Env,
                                Docmap,
                                DocPfx,
                                [Code_1 | [Doc_1 | al_cons(Ann_1, Acc)]]
                            )
                    end;
                    false -> case ((is_list(F) andalso F =/= []) andalso
                        is_atom(al_car(F)) andalso
                        (al_str(al_car(F)) =:= "defvar") andalso
                        (xar_proper_list_len(F) >= 2) andalso
                        is_atom(al_car(al_cdr(F)))) of
                        true -> Vn = xar_cpp_sanitize_ident(al_str(al_car(al_cdr(F))), Kw),
                        case (not (maps:get(Vn, LastVal, nil) =:= Idx)) of
                            true -> xar_cpp_render_pass2(Rem, LastVal, SplitStates, Stbl, Annotate, Env, Docmap, DocPfx, Acc);
                            false ->
                                Vval = case (xar_proper_list_len(F) >= 3) of
                                    true -> xar_cpp_render_expr(al_car(al_cdr(al_cdr(F))), Env, Stbl);
                                    false -> "nullptr"
                                end,
                                Ann_2 = case al_truthy(Annotate) of
                                    true -> xar_cpp_annotate_line(F);
                                    false -> ""
                                end,
                                Doc_2 = xar_cpp_render_docblock_for(F, Docmap, DocPfx, Idx),
                                xar_cpp_render_pass2(
                                    Rem,
                                    LastVal,
                                    SplitStates,
                                    Stbl,
                                    Annotate,
                                    Env,
                                    Docmap,
                                    DocPfx,
                                    [("inline auto " ++ Vn ++ " = " ++ Vval ++ ";\n\n") | [Doc_2 | al_cons(Ann_2, Acc)]]
                                )
                        end;
                        false -> case ((is_list(F) andalso F =/= []) andalso
                            is_atom(al_car(F)) andalso
                            (al_str(al_car(F)) =:= "module") andalso
                            (xar_proper_list_len(F) >= 2) andalso
                            is_atom(al_car(al_cdr(F)))) of
                            true -> Mstate = case (SplitStates =:= nil orelse SplitStates =:= []) of
                                true -> nil;
                                false -> maps:get(Idx, SplitStates, nil)
                            end,
                            case (not (Mstate =:= nil orelse Mstate =:= [])) of
                                true ->
                                    Code_2 = xar_cpp_render_module_p2(Mstate, Stbl, Annotate, Docmap),
                                    HadP1 = al_at(Mstate, 8),
                                    Ann_3 = case (al_truthy(Annotate) andalso (not al_truthy(HadP1)) andalso (al_len(Code_2) > 0)) of
                                        true -> xar_cpp_annotate_line(F);
                                        false -> ""
                                    end,
                                    Doc_3 = case ((not al_truthy(HadP1)) andalso (al_len(Code_2) > 0)) of
                                        true -> xar_cpp_render_docblock_for(F, Docmap, DocPfx, Idx);
                                        false -> ""
                                    end,
                                    Acc2 = case (al_len(Code_2) > 0) of
                                        true -> [Code_2 | [Doc_3 | al_cons(Ann_3, Acc)]];
                                        false -> Acc
                                    end,
                                    xar_cpp_render_pass2(Rem, LastVal, SplitStates, Stbl, Annotate, Env, Docmap, DocPfx, Acc2);
                                false ->
                                    Cpfx = case (DocPfx =:= "t:") of
                                        true -> ("m:" ++ al_str(Idx) ++ ":");
                                        false -> ""
                                    end,
                                    Code_3 = xar_cpp_render_module_env(F, Env, Stbl, Annotate, Docmap, Cpfx),
                                    Ann_4 = case al_truthy(Annotate) of
                                        true -> xar_cpp_annotate_line(F);
                                        false -> ""
                                    end,
                                    Doc_4 = xar_cpp_render_docblock_for(F, Docmap, DocPfx, Idx),
                                    xar_cpp_render_pass2(
                                        Rem,
                                        LastVal,
                                        SplitStates,
                                        Stbl,
                                        Annotate,
                                        Env,
                                        Docmap,
                                        DocPfx,
                                        [Code_3 | [Doc_4 | al_cons(Ann_4, Acc)]]
                                    )
                            end;
                            false -> Muts0 = xar_cpp_collect_muts(F, #{}),
                            Muts = case (al_len(maps:keys(Muts0)) =:= 0) of
                                true -> nil;
                                false -> Muts0
                            end,
                            StblIn = al_put(xar_cpp_stbl_in_fn(Stbl), "__cpp_muts", Muts),
                            Code_4 = ("[[maybe_unused]] static const int xar_init_" ++ al_str(Idx) ++ " = []() -> int {\n" ++ xar_cpp_render_stmts([F], "void", 1, Env, StblIn, nil, nil) ++ "  return 0;\n}();\n\n"),
                            Ann_5 = case al_truthy(Annotate) of
                                true -> xar_cpp_annotate_line(F);
                                false -> ""
                            end,
                            xar_cpp_render_pass2(
                                Rem,
                                LastVal,
                                SplitStates,
                                Stbl,
                                Annotate,
                                Env,
                                Docmap,
                                DocPfx,
                                [Code_4 | al_cons(Ann_5, Acc)]
                            )
                        end
                    end
                end
            end
    end.

%% Render a full C++20 scope (top-level or namespace): type forward decls -> Pass 1 types/imports/modules -> O(N) struct/fn/macro/split-mod forward decls -> Pass 2 defs/inits.
xar_cpp_render_scope(Forms, Env, Stbl, Annotate, Docmap, DocPfx) ->
    {values, LastVal, LastTy, AllTys, RawVals} = xar_cpp_scope_last_defs(Forms, 0, Env, Stbl, #{}, #{}, #{}, #{}),
    {values, P1, P2, SplitMods} = xar_cpp_partition_scope(Forms, 0, RawVals, nil, nil, #{}),
    NeedFwd = xar_cpp_find_fwd_types(Forms, 0, LastTy, AllTys, #{}, Env, Stbl, #{}),
    TypeFwds = xar_cpp_emit_fwd_types_loop(Forms, 0, LastTy, NeedFwd, Env, Stbl, nil),
    {values, Env1, P1Str, SplitStates} = xar_cpp_render_pass1(
        P1,
        LastTy,
        AllTys,
        NeedFwd,
        #{},
        SplitMods,
        #{},
        Stbl,
        Annotate,
        Env,
        Docmap,
        DocPfx,
        nil
    ),
    T15Specs = xar_t15_cpp_collect_impl_decls(Forms, Env1, Stbl, nil),
    {values, FnFwds0, FwdSet} = xar_cpp_collect_fwd_decls_loop(Forms, 0, LastVal, RawVals, #{}, Env1, Stbl, nil, #{}),
    FnFwds = case (al_len(FnFwds0) =:= 0) of
        true -> "";
        false -> (xar_cpp_collect_struct_fwds_loop(Forms, 0, LastTy, Env1, Stbl, nil) ++ FnFwds0)
    end,
    SplitFwds = case (al_len(maps:keys(SplitMods)) =:= 0) of
        true -> "";
        false -> xar_cpp_emit_split_mod_fwds(Forms, 0, SplitMods, SplitStates, #{}, Stbl, nil)
    end,
    P2Str = xar_cpp_render_pass2(
        P2,
        LastVal,
        SplitStates,
        al_put(Stbl, "__cpp_fwd_fns", FwdSet),
        Annotate,
        Env1,
        Docmap,
        DocPfx,
        nil
    ),
    (TypeFwds ++ P1Str ++ T15Specs ++ FnFwds ++ SplitFwds ++ P2Str).

%% Render a `(module ...)` block as a C++20 `namespace mod::path { ... }  // namespace mod::path` block.
xar_cpp_render_module_env(Form, Env, Stbl, Annotate, Docmap, DocPfx) ->
    Mname = al_str(al_car(al_cdr(Form))),
    Mlow = string:lowercase(Mname),
    Kw = xar_env_kw(Env),
    Ns = xar_cpp_fmt_mod_path(Mname, Kw),
    Body = al_cdr(al_cdr(Form)),
    Menv0 = xar_env_with_mod(xar_env_with_used(xar_cpp_env_empty(Stbl), xar_env_used(Env)), Mlow, #{}, #{}),
    Menv = xar_cpp_env_seed_top_defs(Body, Menv0),
    Bstr = xar_cpp_render_scope(Body, Menv, Stbl, Annotate, Docmap, DocPfx),
    ("namespace " ++ Ns ++ " {\n\n" ++ Bstr ++ "}  // namespace " ++ Ns ++ "\n\n").

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_equal(A, B) -> A =:= B.

al_eq(A, B) -> A =:= B.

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

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

