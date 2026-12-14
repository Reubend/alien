% [Alien pure view (erlang) | 181 fns, 0 structs | 24 effectful]
% effects: sys-exec=9
-module(alien_mod).
-export([xac_proper_list_len_loop/2, xac_bang_sym_p/1, xac_unbang_str/1, xac_arrow_sym_p/1, xac_valid_cap_name_p/1, xac_valid_cap_sym_p/1, xac_valid_cap_list_p/1, xac_cap_form_p/1, xac_skip_cap_spec/1, xac_known_prim_type_p/1, xac_tparam_cnt/1, xac_type_hdr_name/1, xac_last_slash_idx/3, xac_parse_imp_alias_only/4, xac_bind_imported_tkeys/5, xac_sym_names_loop/2, xac_apply_imp_types/5, xac_resolve_imp_tmap_loop/5, xac_type_expr_list_p/2, xac_union_member_list_p/2, xac_or_type_expr_p/2, xac_fn_eff_sym_p/2, xac_fn_eff_list_p/1, xac_fn_eff_syntax_p/1, xac_vec_len_max/0, xac_vec_len_ok_p/1, xac_typed_vec_head_p/1, xac_targ_list_p/2, xac_type_expr_p/2, xac_ret_mentions_result_loop/1, xac_ret_pred_head_p/1, xac_ret_has_refinement_p/3, xac_hdr_result_tparam_p/1, xac_sym_list_has_result_p/1, xac_def_header_p/1, xac_split_contracts_has_ens_p/2, xac_defun_has_ensures_with/2, xac_is_impl_form_p/1, xac_impl_constrained_p/1, xac_impl_clauses/1, xac_def_clause_p/1, xac_super_kw_p/1, xac_is_trait_form_p/1, xac_trait_defs_loop/2, xac_trait_clauses/1, xac_count_contracts_loop/8, xac_collect_mod_tdecls_state/4, xac_count_contracts_file/1, xac_params_have_refinement_p/1, xac_split_contracts_has_any_p/2, xac_defun_has_any_contract_with/2, xac_is_law_form_p/1, xac_law_binders_valid_p/2, xac_law_form_valid_p/1, xac_verify_project_forms/4, xac_sym_base_name/1, xac_push_vec_elems/3, xac_prune_scan_syms/2, xac_prune_def_name/1, xac_prune_maybe_contract_p/1, xac_prune_candidate_p/1, xac_prune_all_defs/2, xac_prune_tdecl_p/1, xac_prune_put_name/2, xac_prune_variant_names/2, xac_prune_tdecl_add/3, xac_prune_tdecls/2, xac_prune_head_arity/1, xac_prune_plain_type_p/2, xac_prune_plain_types_p/2, xac_prune_pa_pass/5, xac_prune_pa_fix/3, xac_prune_obl_tnames/3, xac_prune_params_plain_p/2, xac_prune_sig_plain_p/2, xac_prune_strip_suffix/2, xac_prune_tname_ends/5, xac_prune_tname_starts/4, xac_prune_any_tname_p/2, xac_prune_any_in_p/2, xac_prune_binds_plain_p/2, xac_prune_lambda_obl_p/2, xac_prune_def_obl_p/2, xac_prune_node_obl_p/3, xac_prune_has_quoted_sym_p/1, xac_prune_walk_obl_p/3, xac_prune_def_infos/4, xac_prune_obl_pass/3, xac_prune_obl_fix/2, xac_prune_obligated_names/1, xac_refined_alias_body_p/2, xac_ra_pass/5, xac_ra_fix/3, xac_refined_alias_names/1, xac_params_alias_p/2, xac_def_alias_refined_p/3, xac_prune_lib_mod_p/2, xac_prune_cand_in_p/4, xac_prune_split_loop/6, xac_prune_split_body/6, xac_prune_pass/5, xac_prune_fix/3, xac_prune_cand_names/2, xac_prune_export_syms/3, xac_prune_body/7, xac_prune_forms_loop/7, xac_prune_dropped/3, xac_prune_verify_forms/2, xac_prune_lib_filter/4, xac_prune_str_set/2, xac_prune_entry_part/1, xac_prune_lib_mods_text/2, xac_prune_lib_mods/2, xac_verify_lib_mods/2, xac_prune_verify_file/4, xac_verify_runtime_source/2, xac_count_native_loop/9, xac_count_native_specs_and_laws_file/1, xac_scan_digits_end/3, xac_extract_stat_uint_loop/4, xac_extract_stat_uint/2, xac_extract_stat_uint_last_loop/5, xac_extract_stat_uint_last/2, xac_probe_regular/1, xac_resolve_opt_rules_lean/1, xac_str_list_contains_p/2, xac_str_ends_with_p/2, xac_str_starts_with_p/2, xac_list_count_p/3, xac_count_opt_sound_thms/2, xac_run_opt_for_verify/3, xac_lean_scan_loop/9, xac_spec_suffix_p/1, xac_prelude_thm_p/1, xac_spec_thm_p/1, xac_count_spec_thms/2, xac_count_user_thms/2, xac_count_law_thms/2, xac_count_spec_or_law_thms/2, xac_lean_scan_tokens/1, xac_build_print_axioms_loop/3, xac_allowed_axiom_p/1, xac_split_check_axioms_loop/4, xac_extract_quoted_thm/2, xac_scan_axiom_lines/4, xac_check_all_thms_reported/3, xac_verify_axioms_output/3, xac_verify_opt_cert/4, xac_emit_verify_ok/8, xac_verify_lean_kernel/11, xac_verify_file/12, xac_verify_snapshot/10, xac_run_opt_for_verify_native/4, xac_emit_verify_native_ok/11, xac_verify_native_file/13, xac_verify_native_snapshot/9, xac_verify_native_allowed_key_p/1, xac_verify_native_bad_key/2, xac_verify_native_conflict_err/1, xac_do_verify_native/3, xac_do_verify/3, xac_input_cap/0, xac_all_digits_p/1, xac_all_digits_loop/3, xac_has_prefix_p/2, xac_read_stream/2, xac_mat_keys/3, xac_mat_keys_seen/5, xac_seen_key/2, xac_mat_note/3, xac_orig_label/2]).

%% Return the length of a proper list, or -1 if the list is dotted/improper.
% -spec xac_proper_list_len_loop(any(), integer()) -> integer().
xac_proper_list_len_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xac_proper_list_len_loop(al_cdr(Xs), al_wrap((Acc + 1)));
            false -> -1
        end
    end.

%% Test whether an AST node is a symbol beginning with '!' (capability annotation).
% -spec xac_bang_sym_p(any()) -> boolean().
xac_bang_sym_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33))
            end;
        false -> nil
    end.

%% Lowercase a symbol name and strip a leading '!' if present.
% -spec xac_unbang_str(atom()) -> string().
xac_unbang_str(Sym) ->
    S = string:lowercase(al_str(Sym)),
    case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
        true -> al_sub(S, 1, al_len(S));
        false -> S
    end.

%% Test whether an AST node is the return-type arrow symbol '->'.
% -spec xac_arrow_sym_p(any()) -> boolean().
xac_arrow_sym_p(X) ->
    (is_atom(X) andalso (string:lowercase(al_str(X)) =:= "->")).

%% Check whether a lowercased capability name (including 'dyn') is recognized in function signatures.
% -spec xac_valid_cap_name_p(string()) -> boolean().
xac_valid_cap_name_p(Low) ->
    ((Low =:= "io") orelse
        (Low =:= "fs-ro") orelse
        (Low =:= "fs-rw") orelse
        (Low =:= "fs") orelse
        (Low =:= "net") orelse
        (Low =:= "exec") orelse
        (Low =:= "actors") orelse
        (Low =:= "jit") orelse
        (Low =:= "try") orelse
        (Low =:= "dyn")).

%% Check whether an AST node is a valid '!cap' capability symbol.
% -spec xac_valid_cap_sym_p(any()) -> boolean().
xac_valid_cap_sym_p(X) ->
    case al_truthy(xac_bang_sym_p(X)) of
        true ->
            xac_valid_cap_name_p(xac_unbang_str(X));
        false -> nil
    end.

%% Check whether an AST node is a non-empty proper list of valid '!cap' capability symbols.
% -spec xac_valid_cap_list_p(any()) -> boolean().
xac_valid_cap_list_p(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> xac_valid_cap_sym_p(al_car(Xs));
            false -> case al_truthy(xac_valid_cap_sym_p(al_car(Xs))) of
                true ->
                    xac_valid_cap_list_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Test whether an AST node is a valid capability annotation (single '!cap' or list of them).
% -spec xac_cap_form_p(any()) -> boolean().
xac_cap_form_p(X) ->
    case xac_valid_cap_sym_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xac_valid_cap_list_p(X)
    end.

%% Skip an optional leading capability annotation before a function's contract/body forms.
% -spec xac_skip_cap_spec(any()) -> any().
xac_skip_cap_spec(Forms) ->
    case ((is_list(Forms) andalso Forms =/= []) andalso
        al_truthy(xac_cap_form_p(al_car(Forms))) andalso
        al_pairp(al_cdr(Forms))) of
        true -> al_cdr(Forms);
        false -> Forms
    end.

%% Check whether a symbol names a built-in primitive or container type in contract/refinement scanning.
% -spec xac_known_prim_type_p(any()) -> boolean().
xac_known_prim_type_p(Sym) ->
    case (not is_atom(Sym)) of
        true -> nil;
        false ->
            S = xac_unbang_str(Sym),
            ((S =:= "i64") orelse
                (S =:= "int") orelse
                (S =:= "integer") orelse
                (S =:= "fixnum") orelse
                (S =:= "num") orelse
                (S =:= "number") orelse
                (S =:= "f64") orelse
                (S =:= "float") orelse
                (S =:= "bool") orelse
                (S =:= "boolean") orelse
                (S =:= "str") orelse
                (S =:= "string") orelse
                (S =:= "sym") orelse
                (S =:= "symbol") orelse
                (S =:= "slice") orelse
                (S =:= "f64-vec") orelse
                (S =:= "i64-vec") orelse
                (S =:= "f32-vec") orelse
                (S =:= "i32-vec") orelse
                (S =:= "u8-vec") orelse
                (S =:= "vec") orelse
                (S =:= "vector") orelse
                (S =:= "pvec") orelse
                (S =:= "map") orelse
                (S =:= "pid") orelse
                (S =:= "any") orelse
                (S =:= "val") orelse
                (S =:= "list") orelse
                (S =:= "pair") orelse
                (S =:= "fn") orelse
                (S =:= "function") orelse
                (S =:= "values") orelse
                (S =:= "struct") orelse
                (S =:= "future"))
    end.

%% Count the number of type parameters declared on a struct or ADT header form.
% -spec xac_tparam_cnt(any()) -> integer().
xac_tparam_cnt(Hdr) ->
    case is_atom(Hdr) of
        true -> 0;
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr)) andalso al_pairp(al_cdr(Hdr))) of
            true -> N = xac_proper_list_len_loop(al_cdr(Hdr), 0),
            case (N > 0) of
                true -> N;
                false -> 0
            end;
            false -> 0
        end
    end.

%% Extract the lowercased type name from a struct/data header symbol or parameterized list.
% -spec xac_type_hdr_name(any()) -> any().
xac_type_hdr_name(Hdr) ->
    case is_atom(Hdr) of
        true -> string:lowercase(al_str(Hdr));
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
            true -> string:lowercase(al_str(al_car(Hdr)));
            false -> nil
        end
    end.

%% Find the index of the final '/' byte in a string, scanning forward.
% -spec xac_last_slash_idx(string(), integer(), integer()) -> integer().
xac_last_slash_idx(S, I, Last) ->
    case (I >= al_len(S)) of
        true -> Last;
        false ->
            xac_last_slash_idx(
                S,
                al_wrap((I + 1)),
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Parse optional :as alias and :only symbol-list clauses from an (import ...) form.
% -spec xac_parse_imp_alias_only(any(), any(), list(any()), boolean()) -> list(any()).
xac_parse_imp_alias_only(Opts, Alias, Onlys, HasOnly) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> al_vec([Alias, Onlys, HasOnly]);
        false -> case (not (is_list(Opts) andalso Opts =/= [])) of
            true -> al_vec([Alias, Onlys, HasOnly]);
            false -> Kw = al_car(Opts),
            case (is_atom(Kw) andalso al_pairp(al_cdr(Opts))) of
                true ->
                    Ks = string:lowercase(al_str(Kw)),
                    case (Ks =:= ":as") of
                        true -> Al = case is_atom(al_car(al_cdr(Opts))) of
                            true -> string:lowercase(al_str(al_car(al_cdr(Opts))));
                            false -> Alias
                        end,
                        xac_parse_imp_alias_only(al_cdr(al_cdr(Opts)), Al, Onlys, HasOnly);
                        false -> case (Ks =:= ":only") of
                            true -> Ol = case (xac_proper_list_len_loop(al_car(al_cdr(Opts)), 0) >= 0) of
                                true -> al_car(al_cdr(Opts));
                                false -> Onlys
                            end,
                            xac_parse_imp_alias_only(al_cdr(al_cdr(Opts)), Alias, Ol, true);
                            false -> al_vec([Alias, Onlys, HasOnly])
                        end
                    end;
                false -> al_vec([Alias, Onlys, HasOnly])
            end
        end
    end.

%% Bind imported module type arities into the active type map under qualified and/or unqualified names.
% -spec xac_bind_imported_tkeys(xac_strlist(), string(), any(), boolean(), xac_strintmap()) -> xac_strintmap().
xac_bind_imported_tkeys(Keys, Tm, Pfx, Unqual, Tmap) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Tmap;
        false ->
            K = al_car(Keys),
            Ar = maps:get((Tm ++ "/" ++ K), Tmap, nil),
            case (Ar =:= nil orelse Ar =:= []) of
                true -> xac_bind_imported_tkeys(al_cdr(Keys), Tm, Pfx, Unqual, Tmap);
                false ->
                    T1 = case (not (Pfx =:= nil orelse Pfx =:= [])) of
                        true -> al_put(Tmap, (Pfx ++ "/" ++ K), Ar);
                        false -> Tmap
                    end,
                    T2 = case al_truthy(Unqual) of
                        true -> al_put(T1, K, Ar);
                        false -> T1
                    end,
                    xac_bind_imported_tkeys(al_cdr(Keys), Tm, Pfx, Unqual, T2)
            end
    end.

%% Collect lowercased string names from a list of symbol AST nodes.
% -spec xac_sym_names_loop(list(any()), xac_strlist()) -> xac_strlist().
xac_sym_names_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case is_atom(al_car(Xs)) of
            true -> xac_sym_names_loop(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc));
            false -> xac_sym_names_loop(al_cdr(Xs), Acc)
        end
    end.

%% Apply an (import ...) form's exported type declarations into the current scope's type map.
% -spec xac_apply_imp_types({any(), any()}, any(), xac_strintmap(), xac_opts(), xac_modtypemap()) -> xac_strintmap().
xac_apply_imp_types(F, CurMod, Tmap, Mexps, Mtyps) ->
    case (not (al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F))))) of
        true -> Tmap;
        false ->
            Tm = string:lowercase(al_str(al_car(al_cdr(F)))),
            Parsed = xac_parse_imp_alias_only(al_cdr(al_cdr(F)), nil, nil, nil),
            Al = al_at(Parsed, 0),
            Onlys = al_at(Parsed, 1),
            Hason = al_at(Parsed, 2),
            Allkeys = begin
                Mt = maps:get(Tm, Mtyps, nil),
                case (Mt =:= nil orelse Mt =:= []) of
                    true -> nil;
                    false -> maps:keys(Mt)
                end
            end,
            Keys = case al_truthy(Hason) of
                true -> xac_sym_names_loop(Onlys, nil);
                false -> Allkeys
            end,
            Pfx = case (Al =:= nil orelse Al =:= []) of
                true -> Tm;
                false -> Al
            end,
            T1 = xac_bind_imported_tkeys(Allkeys, Tm, Pfx, nil, Tmap),
            case (Al =:= nil orelse Al =:= []) of
                true -> xac_bind_imported_tkeys(Keys, Tm, nil, true, T1);
                false -> T1
            end
    end.

%% Apply top-level (import ...) type bindings to build the effective type map for a scope.
% -spec xac_resolve_imp_tmap_loop(list(any()), any(), xac_strintmap(), xac_opts(), xac_modtypemap()) -> xac_strintmap().
xac_resolve_imp_tmap_loop(Forms, CurMod, Tmap, Mexps, Mtyps) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Tmap;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xac_resolve_imp_tmap_loop(Rem, CurMod, Tmap, Mexps, Mtyps);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                        Mt = maps:get(Mname, Mtyps, nil),
                        ModT = case (Mt =:= nil orelse Mt =:= []) of
                            true -> Tmap;
                            false -> xac_bind_imported_tkeys(maps:keys(Mt), Mname, nil, true, Tmap)
                        end,
                        _Sub = xac_resolve_imp_tmap_loop(al_cdr(al_cdr(F)), Mname, ModT, Mexps, Mtyps),
                        xac_resolve_imp_tmap_loop(Rem, CurMod, Tmap, Mexps, Mtyps);
                        false -> case (Hn =:= "import") of
                            true -> xac_resolve_imp_tmap_loop(
                                Rem,
                                CurMod,
                                xac_apply_imp_types(F, CurMod, Tmap, Mexps, Mtyps),
                                Mexps,
                                Mtyps
                            );
                            false -> xac_resolve_imp_tmap_loop(Rem, CurMod, Tmap, Mexps, Mtyps)
                        end
                    end
            end
    end.

%% Check whether every element of a list is a well-formed Alien type expression under tmap.
% -spec xac_type_expr_list_p(any(), xac_strintmap()) -> boolean().
xac_type_expr_list_p(Xs, Tmap) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xac_type_expr_p(al_car(Xs), Tmap))) of
            true -> xac_type_expr_list_p(al_cdr(Xs), Tmap);
            false -> nil
        end
    end.

%% Check closed-union members, where the nullable `nil` member is legal beside ordinary type expressions.
% -spec xac_union_member_list_p(any(), xac_strintmap()) -> boolean().
xac_union_member_list_p(Xs, Tmap) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (al_null(al_car(Xs)) orelse al_truthy(xac_type_expr_p(al_car(Xs), Tmap)))) of
            true -> xac_union_member_list_p(al_cdr(Xs), Tmap);
            false -> nil
        end
    end.

%% Recognize a well-formed closed union so `(list (or i64 str))` is read as a type, never as a refinement predicate.
% -spec xac_or_type_expr_p(any(), xac_strintmap()) -> boolean().
xac_or_type_expr_p(P0, Tmap) ->
    case (is_list(P0) andalso P0 =/= []) of
        true ->
            case is_atom(al_car(P0)) of
                true ->
                    case (not al_null(al_car(P0))) of
                        true ->
                            case (string:lowercase(al_str(al_car(P0))) =:= "or") of
                                true ->
                                    xac_type_expr_p(P0, Tmap);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Check whether an AST node is a syntactically valid `!cap` or `!e` effect symbol inside a 3-arg `fn` type.
% -spec xac_fn_eff_sym_p(any(), boolean()) -> boolean().
xac_fn_eff_sym_p(X, AllowPure) ->
    case (not is_atom(X)) of
        true -> nil;
        false ->
            Raw = al_str(X),
            case (al_len(Raw) > 1) of
                true ->
                    case (al_at(Raw, 0) =:= 33) of
                        true ->
                            case (bytes_find_byte(Raw, 0, 47) < 0) of
                                true ->
                                    begin
                                        Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                                        case (al_truthy(AllowPure) orelse (not (Low =:= "pure"))) of
                                            true ->
                                                case (Low =:= "pure") of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        case xac_valid_cap_name_p(Low) of
                                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                            _ ->
                                                                (not ((Low =:= "vec") orelse
    (Low =:= "map") orelse
    (Low =:= "i64-vec") orelse
    (Low =:= "f64-vec") orelse
    (Low =:= "f32-vec") orelse
    (Low =:= "i32-vec") orelse
    (Low =:= "u8-vec")))
                                                        end
                                                end;
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Check whether a non-empty proper list contains only valid `!cap`/`!e` effect symbols (excluding `!pure`).
% -spec xac_fn_eff_list_p(any()) -> boolean().
xac_fn_eff_list_p(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> xac_fn_eff_sym_p(al_car(Xs), nil);
            false -> case al_truthy(xac_fn_eff_sym_p(al_car(Xs), nil)) of
                true ->
                    xac_fn_eff_list_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Check whether the 3rd argument of `(fn (A ...) R eff)` is a valid effect annotation (`()`, `!pure`, `!cap`/`!e`, or list).
% -spec xac_fn_eff_syntax_p(any()) -> boolean().
xac_fn_eff_syntax_p(Eff) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> true;
        false -> case is_atom(Eff) of
            true -> xac_fn_eff_sym_p(Eff, true);
            false -> case (is_list(Eff) andalso Eff =/= []) of
                true -> xac_fn_eff_list_p(Eff);
                false -> nil
            end
        end
    end.

%% Largest element count a length-indexed vector type may declare, matching the compiler's static bound.
% -spec xac_vec_len_max() -> integer().
xac_vec_len_max() ->
    1048576.

%% Check whether an AST node is a usable length index of `(vec T N)` / `(f64-vec N)`: an integer in `0..1048576`.
% -spec xac_vec_len_ok_p(any()) -> boolean().
xac_vec_len_ok_p(X) ->
    (is_number(X) andalso (not is_float(X)) andalso (X >= 0) andalso (X =< xac_vec_len_max())).

%% Recognize the five unboxed typed-array heads that accept a length index, e.g. `(f64-vec 4)`.
% -spec xac_typed_vec_head_p(string()) -> boolean().
xac_typed_vec_head_p(S) ->
    ((S =:= "f64-vec") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec")).

%% Check whether every argument of a user-declared parameterized type parses, allowing effect arguments
%% (`(Router !io)`, `(Router !pure)`, `(Router !e)`, `(Handler ())`, `(Handler (!io !fs))`) where bound.
% -spec xac_targ_list_p(any(), xac_strintmap()) -> boolean().
xac_targ_list_p(Xs, Tmap) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (al_truthy(xac_fn_eff_syntax_p(al_car(Xs))) orelse al_truthy(xac_type_expr_p(al_car(Xs), Tmap)))) of
            true -> xac_targ_list_p(al_cdr(Xs), Tmap);
            false -> nil
        end
    end.

%% Validate whether an AST form is a recognized primitive, compound, or declared user type expression.
% -spec xac_type_expr_p(any(), xac_strintmap()) -> boolean().
xac_type_expr_p(Expr, Tmap) ->
    case is_atom(Expr) of
        true -> Ls = string:lowercase(al_str(Expr)),
        case xac_known_prim_type_p(Expr) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                (al_map_get_or(Tmap, Ls, -1) =:= 0)
        end;
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso
            (xac_proper_list_len_loop(Expr, 0) >= 0) andalso
            is_atom(al_car(Expr)) andalso
            (not al_null(al_car(Expr))) andalso
            (not (al_car(Expr) =:= true))) of
            true -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            Hs = string:lowercase(al_str(Hd)),
            S = xac_unbang_str(Hd),
            N = xac_proper_list_len_loop(Args, 0),
            case (S =:= "vec") of
                true -> case ((N =:= 1) orelse ((N =:= 2) andalso al_truthy(xac_vec_len_ok_p(al_car(al_cdr(Args)))))) of
                    true ->
                        xac_type_expr_p(al_car(Args), Tmap);
                    false -> nil
                end;
                false -> case al_truthy(xac_typed_vec_head_p(S)) of
                    true -> case (N =:= 1) of true -> xac_vec_len_ok_p(al_car(Args)); false -> nil end;
                    false -> case ((Hs =:= "list") orelse (Hs =:= "pvec") orelse (Hs =:= "?") orelse (Hs =:= "future")) of
                        true -> case (N =:= 1) of true -> xac_type_expr_p(al_car(Args), Tmap); false -> nil end;
                        false -> case ((Hs =:= "pair") orelse (S =:= "map")) of
                            true -> case (N =:= 2) of true -> xac_type_expr_list_p(Args, Tmap); false -> nil end;
                            false -> case (Hs =:= "pid") of
                                true -> case (N =:= 1) of true -> xac_type_expr_p(al_car(Args), Tmap); false -> nil end;
                                false -> case (Hs =:= "or") of
                                    true -> case (N >= 2) of true -> xac_union_member_list_p(Args, Tmap); false -> nil end;
                                    false -> case (Hs =:= "values") of
                                        true -> xac_type_expr_list_p(Args, Tmap);
                                        false -> case (Hs =:= "tuple") of
                                            true -> case (N >= 1) of true -> xac_type_expr_list_p(Args, Tmap); false -> nil end;
                                            false -> case (Hs =:= "struct") of
                                                true -> case (N =:= 1) of true -> xac_type_expr_p(al_car(Args), Tmap); false -> nil end;
                                                false -> case ((Hs =:= "fn") orelse (Hs =:= "function")) of
                                                    true -> case ((N =:= 2) orelse ((N =:= 3) andalso al_truthy(xac_fn_eff_syntax_p(al_nth(2, Args))))) of
                                                        true ->
                                                            case (xac_proper_list_len_loop(al_car(Args), 0) >= 0) of
                                                                true ->
                                                                    case al_truthy(xac_type_expr_list_p(al_car(Args), Tmap)) of
                                                                        true ->
                                                                            xac_type_expr_p(al_car(al_cdr(Args)), Tmap);
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                    false -> Nt = al_map_get_or(Tmap, Hs, 0),
                                                    case (Nt > 0) of
                                                        true ->
                                                            case (N =:= Nt) of true -> xac_targ_list_p(Args, Tmap); false -> nil end;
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
            end;
            false -> nil
        end
    end.

%% Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: true when an unquoted `result`
%% symbol occurs anywhere in a form, call heads included (skips quote and __xa_vec_lit subforms).
% -spec xac_ret_mentions_result_loop(list(any())) -> boolean().
xac_ret_mentions_result_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> case (string:lowercase(al_str(E)) =:= "result") of
                    true -> true;
                    false -> xac_ret_mentions_result_loop(Rem)
                end;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> Hd = al_car(E),
                    case (is_atom(Hd) andalso
                        ((string:lowercase(al_str(Hd)) =:= "quote") orelse (al_str(Hd) =:= "__xa_vec_lit"))) of
                        true -> xac_ret_mentions_result_loop(Rem);
                        false -> xac_ret_mentions_result_loop([al_car(E) | al_cons(al_cdr(E), Rem)])
                    end;
                    false -> xac_ret_mentions_result_loop(Rem)
                end
            end
    end.

%% Mirror of the compiler's xa-ret-pred-head-p: does a return spec's second item start with a refinement predicate?
% -spec xac_ret_pred_head_p(any()) -> boolean().
xac_ret_pred_head_p(P0) ->
    case (is_list(P0) andalso P0 =/= []) of
        true ->
            case is_atom(al_car(P0)) of
                true ->
                    begin
                        S = string:lowercase(al_str(al_car(P0))),
                        ((S =:= "=") orelse
                            (S =:= "<") orelse
                            (S =:= ">") orelse
                            (S =:= "<=") orelse
                            (S =:= ">=") orelse
                            (S =:= "fx=") orelse
                            (S =:= "fx<") orelse
                            (S =:= "fx>") orelse
                            (S =:= "fx<=") orelse
                            (S =:= "fx>=") orelse
                            (S =:= "f64=") orelse
                            (S =:= "f64<") orelse
                            (S =:= "f64>") orelse
                            (S =:= "and") orelse
                            (S =:= "or") orelse
                            (S =:= "not") orelse
                            (S =:= "eq") orelse
                            (S =:= "equal") orelse
                            (S =:= "null") orelse
                            (S =:= "pairp") orelse
                            (S =:= "vecp") orelse
                            (S =:= "pvecp") orelse
                            (S =:= "mapp") orelse
                            (S =:= "numberp") orelse
                            (S =:= "stringp") orelse
                            (S =:= "symbolp") orelse
                            (S =:= "futurep"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Mirror the compiler's return splitter (xa-split-ret-refinement-tp): is a 2-element return spec `(T0 P0)` a
%% refinement (runtime ensures P0)? Keeps the anti-skip contract count >= the contracts the compiler emits.
% -spec xac_ret_has_refinement_p(any(), xac_strintmap(), boolean()) -> boolean().
xac_ret_has_refinement_p(Rawret, Tmap, ResIsTp) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso (xac_proper_list_len_loop(Rawret, 0) =:= 2)) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_car(al_cdr(Rawret)),
            Ment = case (not al_truthy(ResIsTp)) of true -> xac_ret_mentions_result_loop([P0]); false -> nil end,
            case (not (is_list(P0) andalso P0 =/= [])) of
                true -> nil;
                false -> case (not is_atom(T0)) of
                    true -> true;
                    false -> Ts = string:lowercase(al_str(T0)),
                    Ar = al_map_get_or(Tmap, Ts, -1),
                    case ((Ts =:= "values") orelse
                        (Ts =:= "fn") orelse
                        (Ts =:= "struct") orelse
                        (Ts =:= "?") orelse
                        (Ts =:= "tuple")) of
                        true -> nil;
                        false -> case ((Ts =:= "or") orelse (Ts =:= "pid")) of
                            true -> (not al_truthy(xac_type_expr_p(Rawret, Tmap)));
                            false -> case (Ar > 0) of
                                true -> Ment;
                                false -> case ((Ts =:= "list") orelse
                                    (Ts =:= "vec") orelse
                                    (Ts =:= "pvec") orelse
                                    (Ts =:= "!vec") orelse
                                    (Ts =:= "future")) of
                                    true -> case Ment of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case al_truthy(xac_ret_pred_head_p(P0)) of
                                                true ->
                                                    (not al_truthy(xac_or_type_expr_p(P0, Tmap)));
                                                false -> nil
                                            end
                                    end;
                                    false -> true
                                end
                            end
                        end
                    end
                end
            end;
        false -> nil
    end.

%% Return true when a function header's type-parameter list declares a parameter named `result` (case-insensitive).
% -spec xac_hdr_result_tparam_p(any()) -> boolean().
xac_hdr_result_tparam_p(Hdr) ->
    case (is_list(Hdr) andalso Hdr =/= []) of
        true ->
            xac_sym_list_has_result_p(al_cdr(Hdr));
        false -> nil
    end.

%% Scan a (possibly improper) list for a symbol spelled `result` in any letter case, looking inside Wave-T9C
%% `(a Trait ...)` constraint entries so a constrained type parameter named `result` is still seen.
% -spec xac_sym_list_has_result_p(any()) -> boolean().
xac_sym_list_has_result_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Xs)) andalso (string:lowercase(al_str(al_car(Xs))) =:= "result")) of
            true -> true;
            false -> case (al_pairp(al_car(Xs)) andalso
                is_atom(al_car(al_car(Xs))) andalso
                (string:lowercase(al_str(al_car(al_car(Xs)))) =:= "result")) of
                true -> true;
                false -> xac_sym_list_has_result_p(al_cdr(Xs))
            end
        end
    end.

%% Accept a plain `name` or polymorphic `(name tp ...)` function header (the compiler emits contracts for both).
% -spec xac_def_header_p(any()) -> boolean().
xac_def_header_p(Hdr) ->
    (is_atom(Hdr) orelse ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr)))).

%% Scan leading requires/ensures/decreases contract clauses to check if any non-empty ensures clause is present.
% -spec xac_split_contracts_has_ens_p(any(), boolean()) -> boolean().
xac_split_contracts_has_ens_p(Forms, HasEns) ->
    case ((is_list(Forms) andalso Forms =/= []) andalso
        al_pairp(al_cdr(Forms)) andalso
        al_pairp(al_car(Forms)) andalso
        is_atom(al_car(al_car(Forms)))) of
        true ->
            Hd = string:lowercase(al_str(al_car(al_car(Forms)))),
            case (Hd =:= "ensures") of
                true -> xac_split_contracts_has_ens_p(
                    al_cdr(Forms),
                    case HasEns of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_pairp(al_cdr(al_car(Forms)))
                    end
                );
                false -> case ((Hd =:= "requires") orelse (Hd =:= "decreases")) of
                    true -> xac_split_contracts_has_ens_p(al_cdr(Forms), HasEns);
                    false -> HasEns
                end
            end;
        false -> HasEns
    end.

%% Determine whether a top-level function definition (plain or polymorphic header) declares a return refinement or ensures postcondition.
% -spec xac_defun_has_ensures_with(any(), xac_strintmap()) -> boolean().
xac_defun_has_ensures_with(F, Tmap) ->
    case ((is_list(F) andalso F =/= []) andalso
        ((al_car(F) =:= defun) orelse
            (al_car(F) =:= 'defun-local') orelse
            (al_car(F) =:= def) orelse
            (al_car(F) =:= 'def-')) andalso
        (xac_proper_list_len_loop(F, 0) >= 4) andalso
        al_truthy(xac_def_header_p(al_car(al_cdr(F))))) of
        true ->
            After = al_cdr(al_cdr(al_cdr(F))),
            ResTp = xac_hdr_result_tparam_p(al_car(al_cdr(F))),
            case ((is_list(After) andalso After =/= []) andalso al_truthy(xac_arrow_sym_p(al_car(After)))) of
                true ->
                    case (xac_proper_list_len_loop(After, 0) >= 3) of
                        true ->
                            Rawret = al_car(al_cdr(After)),
                            case al_truthy(xac_ret_has_refinement_p(Rawret, Tmap, ResTp)) of
                                true -> true;
                                false -> xac_split_contracts_has_ens_p(xac_skip_cap_spec(al_cdr(al_cdr(After))), nil)
                            end;
                        false -> nil
                    end;
                false -> xac_split_contracts_has_ens_p(xac_skip_cap_spec(After), nil)
            end;
        false -> nil
    end.

%% Test whether a top-level form is a Wave-T9C `(impl (Trait Type) (def m ...) ...)` declaration whose method
%% clauses hold ordinary def bodies the contract and spec scanners must still see.
% -spec xac_is_impl_form_p(any()) -> boolean().
xac_is_impl_form_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (string:lowercase(al_str(al_car(F))) =:= "impl") andalso
        al_pairp(al_cdr(F)) andalso
        al_pairp(al_car(al_cdr(F)))).

%% Ignore symbol and grouped effect arguments when counting value type targets in an impl application.
% local
% -spec xac_impl_has_type_target_p(any()) -> boolean().
xac_impl_has_type_target_p(Args) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case (al_null(al_car(Args)) orelse
                al_truthy(xac_fn_eff_sym_p(al_car(Args), true)) orelse
                (al_pairp(al_car(Args)) andalso al_truthy(xac_fn_eff_list_p(al_car(Args))))) of
                true -> xac_impl_has_type_target_p(al_cdr(Args));
                false -> true
            end;
        false -> nil
    end.

%% Require a value target in a proper trait application, ignoring its trailing effects.
% -spec xac_impl_constrained_p(any()) -> boolean().
xac_impl_constrained_p(F) ->
    case al_truthy(xac_is_impl_form_p(F)) of
        true ->
            case al_pairp(al_cdr(F)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(F))) of
                        true ->
                            begin
                                Y = al_car(al_cdr(al_cdr(F))),
                                case (is_list(Y) andalso Y =/= []) of
                                    true ->
                                        case is_atom(al_car(Y)) of
                                            true ->
                                                case (not al_null(al_car(Y))) of
                                                    true ->
                                                        case (xac_proper_list_len_loop(Y, 0) >= 2) of
                                                            true ->
                                                                case al_truthy(xac_impl_has_type_target_p(al_cdr(Y))) of
                                                                    true ->
                                                                        begin
                                                                            H = string:lowercase(al_str(al_car(Y))),
                                                                            (not ((H =:= "def") orelse
    (H =:= "defun") orelse
    (H =:= "def-") orelse
    (H =:= "defun-local") orelse
    ((al_len(H) > 0) andalso (al_at(H, 0) =:= 58))))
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
    end.

%% Method clauses of an impl declaration (its def forms), skipping a Wave-T11 leading constraint list, or nil
%% for any other form.
% -spec xac_impl_clauses(any()) -> any().
xac_impl_clauses(F) ->
    case (not al_truthy(xac_is_impl_form_p(F))) of
        true -> nil;
        false -> case al_truthy(xac_impl_constrained_p(F)) of
            true -> case al_pairp(al_cdr(al_cdr(F))) of
                true -> al_cdr(al_cdr(al_cdr(F)));
                false -> nil
            end;
            false -> al_cdr(al_cdr(F))
        end
    end.

%% Test whether a form introduces a trait default method: the `def` and `defun` heads a `(trait ...)` body may
%% use. The private `def-` and `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in
%% `src/xa_comp_traits.aln` is the compiler's own answer), so a trait entry written with one is never scanned
%% here as a default method the compiler then rejects.
% -spec xac_def_clause_p(any()) -> boolean().
xac_def_clause_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case is_atom(al_car(M)) of
                true ->
                    begin
                        H = string:lowercase(al_str(al_car(M))),
                        ((H =:= "def") orelse (H =:= "defun"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
% -spec xac_super_kw_p(any()) -> boolean().
xac_super_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= ":super")).

%% Test whether a top-level form is a `(trait (Ord a) ...)` declaration, whose Wave-T11 body may carry default
%% `(def ...)` methods the contract and spec scanners must still see.
% -spec xac_is_trait_form_p(any()) -> boolean().
xac_is_trait_form_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (string:lowercase(al_str(al_car(F))) =:= "trait") andalso
        al_pairp(al_cdr(F))).

%% Collect the default `(def ...)` methods of a trait body, skipping bare method signatures and every
%% `:super <spec>` pair.
% -spec xac_trait_defs_loop(any(), any()) -> any().
xac_trait_defs_loop(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xac_super_kw_p(al_car(Ms))) of
            true -> xac_trait_defs_loop(
                case al_pairp(al_cdr(Ms)) of
                    true -> al_cdr(al_cdr(Ms));
                    false -> nil
                end,
                Acc
            );
            false -> case al_truthy(xac_def_clause_p(al_car(Ms))) of
                true -> xac_trait_defs_loop(al_cdr(Ms), al_cons(al_car(Ms), Acc));
                false -> xac_trait_defs_loop(al_cdr(Ms), Acc)
            end
        end
    end.

%% Default method clauses of a trait declaration, or nil for any other form.
% -spec xac_trait_clauses(any()) -> any().
xac_trait_clauses(F) ->
    case al_truthy(xac_is_trait_form_p(F)) of
        true -> xac_trait_defs_loop(al_cdr(al_cdr(F)), nil);
        false -> nil
    end.

%% Count functions with ensures/refinement contracts across top-level and module forms to guard against silent proof skipping.
% -spec xac_count_contracts_loop(list(any()), integer(), any(), xac_strintmap(), xac_strintmap(), xac_opts(), xac_modtypemap(), xac_strset()) -> integer().
xac_count_contracts_loop(Forms, Acc, CurMod, BaseTmap, Tmap, Mexps, Mtyps, Ra) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= module) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                al_pairp(al_cdr(al_cdr(F)))) of
                true -> Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                Mt = maps:get(Mname, Mtyps, nil),
                ModT = case (Mt =:= nil orelse Mt =:= []) of
                    true -> BaseTmap;
                    false -> xac_bind_imported_tkeys(maps:keys(Mt), Mname, nil, true, BaseTmap)
                end,
                SubCnt = xac_count_contracts_loop(al_cdr(al_cdr(F)), 0, Mname, ModT, ModT, Mexps, Mtyps, Ra),
                xac_count_contracts_loop(Rem, (Acc + SubCnt), CurMod, BaseTmap, Tmap, Mexps, Mtyps, Ra);
                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= import)) of
                    true -> Nt = xac_apply_imp_types(F, CurMod, Tmap, Mexps, Mtyps),
                    xac_count_contracts_loop(Rem, Acc, CurMod, BaseTmap, Nt, Mexps, Mtyps, Ra);
                    false -> case al_truthy(xac_is_impl_form_p(F)) of
                        true -> SubCnt_1 = xac_count_contracts_loop(xac_impl_clauses(F), 0, CurMod, BaseTmap, Tmap, Mexps, Mtyps, Ra),
                        xac_count_contracts_loop(Rem, (Acc + SubCnt_1), CurMod, BaseTmap, Tmap, Mexps, Mtyps, Ra);
                        false -> case al_truthy(xac_is_trait_form_p(F)) of
                            true -> SubCnt_2 = xac_count_contracts_loop(xac_trait_clauses(F), 0, CurMod, BaseTmap, Tmap, Mexps, Mtyps, Ra),
                            xac_count_contracts_loop(Rem, (Acc + SubCnt_2), CurMod, BaseTmap, Tmap, Mexps, Mtyps, Ra);
                            false -> xac_count_contracts_loop(
                                Rem,
                                case (al_truthy(xac_defun_has_ensures_with(F, Tmap)) orelse
                                    al_truthy(xac_def_alias_refined_p(F, Ra, nil))) of
                                    true -> (Acc + 1);
                                    false -> Acc
                                end,
                                CurMod,
                                BaseTmap,
                                Tmap,
                                Mexps,
                                Mtyps,
                                Ra
                            )
                        end
                    end
                end
            end
    end.

%% Collect all declared struct/data/type-alias arities and per-module type sets across a parsed program.
% -spec xac_collect_mod_tdecls_state(list(any()), any(), xac_strintmap(), xac_modtypemap()) -> {xac_strintmap(), xac_modtypemap()}.
xac_collect_mod_tdecls_state(Forms, CurMod, Tmap, Mtyps) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Tmap, Mtyps);
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xac_collect_mod_tdecls_state(Rem, CurMod, Tmap, Mtyps);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                        Sub = xac_collect_mod_tdecls_state(al_cdr(al_cdr(F)), Mname, Tmap, Mtyps),
                        xac_collect_mod_tdecls_state(Rem, CurMod, al_car(Sub), al_cdr(Sub));
                        false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) andalso
                            al_pairp(al_cdr(F))) of
                            true -> Nm = xac_type_hdr_name(al_car(al_cdr(F))),
                            case (Nm =:= nil orelse Nm =:= []) of
                                true -> xac_collect_mod_tdecls_state(Rem, CurMod, Tmap, Mtyps);
                                false ->
                                    Ar = xac_tparam_cnt(al_car(al_cdr(F))),
                                    T1 = case (CurMod =:= nil orelse CurMod =:= []) of
                                        true -> al_put(Tmap, Nm, Ar);
                                        false -> al_put(Tmap, (CurMod ++ "/" ++ Nm), Ar)
                                    end,
                                    Mt1 = case (CurMod =:= nil orelse CurMod =:= []) of
                                        true -> Mtyps;
                                        false -> al_put(Mtyps, CurMod, al_put(al_map_get_or(Mtyps, CurMod, #{}), Nm, true))
                                    end,
                                    xac_collect_mod_tdecls_state(Rem, CurMod, T1, Mt1)
                            end;
                            false -> xac_collect_mod_tdecls_state(Rem, CurMod, Tmap, Mtyps)
                        end
                    end
            end
    end.

%% Parse a source file and count its declared postcondition contracts for --verify completeness checking.
% !caps: !fs-ro
% -spec xac_count_contracts_file(string()) -> xac_result(any()).
xac_count_contracts_file(Path) ->
    xac_let_ok_with(
        e(al_cons(nil, ("parse error in " ++ Path ++ ": " ++ e))),
        (forms(xac_parse_lisp(read_file(Path))))(),
        begin
            St = xac_collect_mod_tdecls_state(forms, nil, #{}, #{}),
            BaseT = al_car(St),
            Mtyps = al_cdr(St),
            al_cons(true, xac_count_contracts_loop(forms, 0, nil, BaseT, BaseT, #{}, Mtyps, xac_refined_alias_names(forms)))
        end
    ).

%% Check whether any parameter binding in a function signature carries a refinement predicate.
% -spec xac_params_have_refinement_p(any()) -> boolean().
xac_params_have_refinement_p(Params) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> nil;
        false ->
            P = al_car(Params),
            case ((is_list(P) andalso P =/= []) andalso (xac_proper_list_len_loop(P, 0) >= 3)) of
                true -> true;
                false -> xac_params_have_refinement_p(al_cdr(Params))
            end
    end.

%% Scan leading contract clauses to check if any requires, ensures, or decreases specification is present.
% -spec xac_split_contracts_has_any_p(any(), boolean()) -> boolean().
xac_split_contracts_has_any_p(Forms, HasC) ->
    case ((is_list(Forms) andalso Forms =/= []) andalso
        al_pairp(al_cdr(Forms)) andalso
        al_pairp(al_car(Forms)) andalso
        is_atom(al_car(al_car(Forms)))) of
        true ->
            Hd = string:lowercase(al_str(al_car(al_car(Forms)))),
            case ((Hd =:= "ensures") orelse (Hd =:= "requires") orelse (Hd =:= "decreases")) of
                true ->
                    xac_split_contracts_has_any_p(
                        al_cdr(Forms),
                        case HasC of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                al_pairp(al_cdr(al_car(Forms)))
                        end
                    );
                false -> HasC
            end;
        false -> HasC
    end.

%% Determine whether a function definition (plain or polymorphic header) carries any parameter/return refinement or contract clause.
% -spec xac_defun_has_any_contract_with(any(), xac_strintmap()) -> boolean().
xac_defun_has_any_contract_with(F, Tmap) ->
    case ((is_list(F) andalso F =/= []) andalso
        ((al_car(F) =:= defun) orelse
            (al_car(F) =:= 'defun-local') orelse
            (al_car(F) =:= def) orelse
            (al_car(F) =:= 'def-')) andalso
        (xac_proper_list_len_loop(F, 0) >= 4) andalso
        al_truthy(xac_def_header_p(al_car(al_cdr(F))))) of
        true ->
            Params = al_nth(2, F),
            After = al_cdr(al_cdr(al_cdr(F))),
            ResTp = xac_hdr_result_tparam_p(al_car(al_cdr(F))),
            case al_truthy(xac_params_have_refinement_p(Params)) of
                true -> true;
                false -> case ((is_list(After) andalso After =/= []) andalso al_truthy(xac_arrow_sym_p(al_car(After)))) of
                    true -> case (xac_proper_list_len_loop(After, 0) >= 3) of
                        true ->
                            Rawret = al_car(al_cdr(After)),
                            case al_truthy(xac_ret_has_refinement_p(Rawret, Tmap, ResTp)) of
                                true -> true;
                                false -> xac_split_contracts_has_any_p(xac_skip_cap_spec(al_cdr(al_cdr(After))), nil)
                            end;
                        false -> nil
                    end;
                    false -> xac_split_contracts_has_any_p(xac_skip_cap_spec(After), nil)
                end
            end;
        false -> nil
    end.

%% Test whether an AST form is a proof law declaration (law, bidi-law, or verify-theorem).
% -spec xac_is_law_form_p(any()) -> boolean().
xac_is_law_form_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        ((al_car(F) =:= law) orelse (al_car(F) =:= 'bidi-law') orelse (al_car(F) =:= 'verify-theorem'))).

%% Validate that a law declaration's bound variable list consists of distinct non-boolean symbols.
% -spec xac_law_binders_valid_p(any(), xac_symset()) -> boolean().
xac_law_binders_valid_p(Vars, Seen) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> true;
        false ->
            case (is_list(Vars) andalso Vars =/= []) of
                true ->
                    begin
                        V = al_car(Vars),
                        case is_atom(V) of
                            true ->
                                case (not (V =:= nil orelse V =:= [])) of
                                    true ->
                                        case (not (V =:= true)) of
                                            true ->
                                                case (not maps:is_key(V, Seen)) of
                                                    true ->
                                                        xac_law_binders_valid_p(al_cdr(Vars), al_put(Seen, V, true));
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
            end
    end.

%% Validate the 5-element shape, name, and distinct binder list of a law/bidi-law/verify-theorem form.
% -spec xac_law_form_valid_p(any()) -> boolean().
xac_law_form_valid_p(F) ->
    case (xac_proper_list_len_loop(F, 0) =:= 5) of
        true ->
            case is_atom(al_car(al_cdr(F))) of
                true ->
                    case (not al_null(al_car(al_cdr(F)))) of
                        true ->
                            case (not (al_car(al_cdr(F)) =:= true)) of
                                true ->
                                    xac_law_binders_valid_p(al_nth(2, F), #{});
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Only verification treats top-level laws as proof declarations. Keep the
%% original source for the extractor, optimizer and source fingerprint.
% -spec xac_verify_project_forms(list(any()), list(any()), integer(), xac_symset()) -> xac_result(any()).
xac_verify_project_forms(Forms, Acc, Laws, Seen) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), Laws)];
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case al_truthy(xac_is_law_form_p(F)) of
                true -> case (not al_truthy(xac_law_form_valid_p(F))) of
                    true -> al_cons(nil, ("Malformed " ++ al_str(al_car(F)) ++ ": expected (name (vars...) lhs rhs) with valid, distinct variables"));
                    false -> case maps:is_key(al_car(al_cdr(F)), Seen) of
                        true -> al_cons(nil, ("Duplicate law name '" ++ al_str(al_car(al_cdr(F))) ++ "'"));
                        false -> xac_verify_project_forms(Rem, Acc, al_wrap((Laws + 1)), al_put(Seen, al_car(al_cdr(F)), true))
                    end
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    (al_car(F) =:= module) andalso
                    (xac_proper_list_len_loop(F, 0) >= 2) andalso
                    is_atom(al_car(al_cdr(F)))) of
                    true -> xac_let_ok(
                        (projected(xac_verify_project_forms(al_cdr(al_cdr(F)), nil, 0, #{})))(),
                        xac_verify_project_forms(
                            Rem,
                            al_cons([al_car(F) | al_cons(al_car(al_cdr(F)), al_car(projected))], Acc),
                            al_wrap((Laws + al_cdr(projected))),
                            Seen
                        )
                    );
                    false -> xac_verify_project_forms(Rem, al_cons(F, Acc), Laws, Seen)
                end
            end
    end.

%% Lowercased base name of a symbol after its last '/' module qualifier.
% -spec xac_sym_base_name(any()) -> string().
xac_sym_base_name(S) ->
    Low = string:lowercase(al_str(S)),
    I = xac_last_slash_idx(Low, 0, -1),
    case (I < 0) of
        true -> Low;
        false -> al_sub(Low, al_wrap((I + 1)), al_len(Low))
    end.

%% Push every element of a vector literal onto an explicit scan stack.
% -spec xac_push_vec_elems(any(), integer(), list(any())) -> list(any()).
xac_push_vec_elems(V, I, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xac_push_vec_elems(V, al_wrap((I - 1)), al_cons(al_at(V, I), Stk))
    end.

%% Add the base name of every symbol occurring in a form (quoted data included, conservatively) to a set.
% -spec xac_prune_scan_syms(list(any()), xac_strset()) -> xac_strset().
xac_prune_scan_syms(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> xac_prune_scan_syms(Rem, al_put(Acc, xac_sym_base_name(E), true));
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xac_prune_scan_syms([al_car(E) | al_cons(al_cdr(E), Rem)], Acc);
                    false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                        true -> xac_prune_scan_syms(xac_push_vec_elems(E, al_wrap((al_len(E) - 1)), Rem), Acc);
                        false -> xac_prune_scan_syms(Rem, Acc)
                    end
                end
            end
    end.

%% Base name of a def/def-/defun/defun-local form's (plain or polymorphic) header, or nil for other forms.
% -spec xac_prune_def_name(any()) -> any().
xac_prune_def_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        ((al_car(F) =:= def) orelse
            (al_car(F) =:= 'def-') orelse
            (al_car(F) =:= defun) orelse
            (al_car(F) =:= 'defun-local')) andalso
        (xac_proper_list_len_loop(F, 0) >= 4)) of
        true ->
            Hdr = al_car(al_cdr(F)),
            case is_atom(Hdr) of
                true -> xac_sym_base_name(Hdr);
                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
                    true -> xac_sym_base_name(al_car(Hdr));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Conservative test: could a def carry any contract (parameter refinement, return refinement, or a
%% requires/ensures/decreases clause)? Such defs are never pruned. The return check deliberately consults no user
%% type map: the compiler's splitter treats a `(type ...)` alias head, or a type its scope cannot see, as a
%% refinement head, so only builtin heads like `(? (list i64))` or `(tuple ...)` are ever judged contract-free.
% -spec xac_prune_maybe_contract_p(any()) -> boolean().
xac_prune_maybe_contract_p(F) ->
    After = al_cdr(al_cdr(al_cdr(F))),
    ResTp = xac_hdr_result_tparam_p(al_car(al_cdr(F))),
    case xac_params_have_refinement_p(al_nth(2, F)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (is_list(After) andalso After =/= []) of
                true ->
                    case al_truthy(xac_arrow_sym_p(al_car(After))) of
                        true ->
                            case al_pairp(al_cdr(After)) of
                                true ->
                                    xac_ret_has_refinement_p(al_car(al_cdr(After)), #{}, ResTp);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xac_split_contracts_has_any_p(
                        xac_skip_cap_spec(
                            case ((is_list(After) andalso After =/= []) andalso
                                al_truthy(xac_arrow_sym_p(al_car(After))) andalso
                                al_pairp(al_cdr(After))) of
                                true -> al_cdr(al_cdr(After));
                                false -> After
                            end
                        ),
                        nil
                    )
            end
    end.

%% Is a module-body form a prunable candidate (a contract-free def)?
% -spec xac_prune_candidate_p(any()) -> boolean().
xac_prune_candidate_p(F) ->
    ((not al_null(xac_prune_def_name(F))) andalso (not al_truthy(xac_prune_maybe_contract_p(F)))).

%% Gather every def form of a program: top level, module bodies, and impl and trait method clauses.
% -spec xac_prune_all_defs(any(), list(any())) -> list(any()).
xac_prune_all_defs(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not al_null(xac_prune_def_name(F))) of
                true -> xac_prune_all_defs(Rem, al_cons(F, Acc));
                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= module) andalso al_pairp(al_cdr(F))) of
                    true -> xac_prune_all_defs(Rem, xac_prune_all_defs(al_cdr(al_cdr(F)), Acc));
                    false -> case al_truthy(xac_is_impl_form_p(F)) of
                        true -> xac_prune_all_defs(Rem, xac_prune_all_defs(xac_impl_clauses(F), Acc));
                        false -> case al_truthy(xac_is_trait_form_p(F)) of
                            true -> xac_prune_all_defs(Rem, xac_prune_all_defs(xac_trait_clauses(F), Acc));
                            false -> xac_prune_all_defs(Rem, Acc)
                        end
                    end
                end
            end
    end.

%% Is `f` a type declaration (struct, defstruct, data, type, enum or newtype) with a header?
% -spec xac_prune_tdecl_p(any()) -> boolean().
xac_prune_tdecl_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    case al_pairp(al_cdr(F)) of
                        true ->
                            begin
                                H = string:lowercase(al_str(al_car(F))),
                                ((H =:= "struct") orelse
                                    (H =:= "defstruct") orelse
                                    (H =:= "data") orelse
                                    (H =:= "type") orelse
                                    (H =:= "enum") orelse
                                    (H =:= "newtype"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Add a declared name to `acc` both as written and with trailing '?'/'!' stripped, the two spellings
%% xac-prune-any-tname-p compares mentioned symbols against.
% -spec xac_prune_put_name(xac_strset(), string()) -> xac_strset().
xac_prune_put_name(Acc, Nm) ->
    al_put(al_put(Acc, Nm, true), xac_prune_strip_suffix(Nm, al_len(Nm)), true).

%% Add the variant names of an ADT or enum body (bare symbols and clause heads) to `acc`.
% -spec xac_prune_variant_names(any(), xac_strset()) -> xac_strset().
xac_prune_variant_names(Vs, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false -> case is_atom(al_car(Vs)) of
            true -> xac_prune_variant_names(al_cdr(Vs), xac_prune_put_name(Acc, xac_sym_base_name(al_car(Vs))));
            false -> case (al_pairp(al_car(Vs)) andalso is_atom(al_car(al_car(Vs)))) of
                true -> xac_prune_variant_names(al_cdr(Vs), xac_prune_put_name(Acc, xac_sym_base_name(al_car(al_car(Vs)))));
                false -> xac_prune_variant_names(al_cdr(Vs), Acc)
            end
        end
    end.

%% Record one type declaration: an unparameterized `(type NAME body)` alias seen once goes to the alias map;
%% every other declared name (structs, ADTs, enums, newtypes, their variants, parameterized or repeated
%% aliases) goes to `others`. Returns (aliases . others).
% -spec xac_prune_tdecl_add(any(), #{string() => any()}, xac_strset()) -> {#{string() => any()}, xac_strset()}.
xac_prune_tdecl_add(F, Al, Others) ->
    H = string:lowercase(al_str(al_car(F))),
    Raw = xac_type_hdr_name(al_car(al_cdr(F))),
    Nm = case (Raw =:= nil orelse Raw =:= []) of
        true -> nil;
        false -> xac_sym_base_name(Raw)
    end,
    O1 = case ((H =:= "data") orelse (H =:= "enum")) of
        true -> xac_prune_variant_names(al_cdr(al_cdr(F)), Others);
        false -> Others
    end,
    case (Nm =:= nil orelse Nm =:= []) of
        true -> al_cons(Al, O1);
        false -> case ((H =:= "type") andalso
            is_atom(al_car(al_cdr(F))) andalso
            (xac_proper_list_len_loop(F, 0) =:= 3) andalso
            (not maps:is_key(Nm, Al))) of
            true -> al_cons(al_put(Al, Nm, al_nth(2, F)), O1);
            false -> al_cons(Al, xac_prune_put_name(O1, Nm))
        end
    end.

%% Collect the type declarations of a program at any nesting as (aliases . others) (xac-prune-tdecl-add).
% -spec xac_prune_tdecls(any(), {#{string() => any()}, xac_strset()}) -> {#{string() => any()}, xac_strset()}.
xac_prune_tdecls(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= module) andalso al_pairp(al_cdr(F))) of
                true -> xac_prune_tdecls(Rem, xac_prune_tdecls(al_cdr(al_cdr(F)), Acc));
                false -> case al_truthy(xac_prune_tdecl_p(F)) of
                    true -> xac_prune_tdecls(Rem, xac_prune_tdecl_add(F, al_car(Acc), al_cdr(Acc)));
                    false -> xac_prune_tdecls(Rem, Acc)
                end
            end
    end.

%% Arity a compound plain type head takes: 1 for list/pvec/?/future/vec (a second `vec` argument is a
%% length index), 2 for pair/map, -1 (one or more) for tuple, -2 (two or more) for or, and 0 for every other
%% head (scalars, typed vectors, fn, values, user types), which is never plain.
% -spec xac_prune_head_arity(any()) -> integer().
xac_prune_head_arity(H) ->
    case (not is_atom(H)) of
        true -> 0;
        false ->
            S = xac_unbang_str(H),
            case ((S =:= "list") orelse
                (S =:= "pvec") orelse
                (S =:= "?") orelse
                (S =:= "future") orelse
                (S =:= "vec") orelse
                (S =:= "vector")) of
                true -> 1;
                false -> case ((S =:= "pair") orelse (S =:= "map")) of
                    true -> 2;
                    false -> case (S =:= "tuple") of
                        true -> -1;
                        false -> case (S =:= "or") of
                            true -> -2;
                            false -> 0
                        end
                    end
                end
            end
    end.

%% Is a type expression built purely from builtin type names, well-formed unions, lists, pairs, maps, tuples
%% and options of them, and the plain aliases `pa` (no refinement, struct, ADT, singleton symbol, literal,
%% function type or length index)?
% -spec xac_prune_plain_type_p(any(), xac_strset()) -> boolean().
xac_prune_plain_type_p(Ty, Pa) ->
    case is_atom(Ty) of
        true -> case xac_known_prim_type_p(Ty) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                maps:is_key(xac_sym_base_name(Ty), Pa)
        end;
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> Ar = xac_prune_head_arity(al_car(Ty)),
            N = xac_proper_list_len_loop(al_cdr(Ty), 0),
            case (not (Ar =:= 0)) of
                true ->
                    case al_truthy(case (Ar > 0) of
                        true -> (N =:= Ar);
                        false -> (N >= al_wrap((0 - Ar)))
                    end) of
                        true ->
                            xac_prune_plain_types_p(al_cdr(Ty), Pa);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Is every element of a proper list a plain type (xac-prune-plain-type-p)?
% -spec xac_prune_plain_types_p(any(), xac_strset()) -> boolean().
xac_prune_plain_types_p(Ts, Pa) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (is_list(Ts) andalso Ts =/= []) of
            true -> case al_truthy(xac_prune_plain_type_p(al_car(Ts), Pa)) of
                true ->
                    xac_prune_plain_types_p(al_cdr(Ts), Pa);
                false -> nil
            end;
            false -> nil
        end
    end.

%% One pass of the plain-alias fixpoint: add each alias outside `others` whose body is plain under `pa`.
%% Returns (changed . pa).
% -spec xac_prune_pa_pass(list(string()), #{string() => any()}, xac_strset(), xac_strset(), boolean()) -> {boolean(), xac_strset()}.
xac_prune_pa_pass(Names, Al, Others, Pa, Changed) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Changed, Pa);
        false -> case ((not maps:is_key(al_car(Names), Pa)) andalso
            (not maps:is_key(al_car(Names), Others)) andalso
            al_truthy(xac_prune_plain_type_p(maps:get(al_car(Names), Al, nil), Pa))) of
            true -> xac_prune_pa_pass(al_cdr(Names), Al, Others, al_put(Pa, al_car(Names), true), true);
            false -> xac_prune_pa_pass(al_cdr(Names), Al, Others, Pa, Changed)
        end
    end.

%% Iterate xac-prune-pa-pass to its fixpoint: the aliases that only rename plain types.
% -spec xac_prune_pa_fix(#{string() => any()}, xac_strset(), xac_strset()) -> xac_strset().
xac_prune_pa_fix(Al, Others, Pa) ->
    R = xac_prune_pa_pass(maps:keys(Al), Al, Others, Pa, nil),
    case al_truthy(al_car(R)) of
        true -> xac_prune_pa_fix(Al, Others, al_cdr(R));
        false -> al_cdr(R)
    end.

%% Declared type names that may carry an obligation: every name in `others` plus each alias not in `pa`.
% -spec xac_prune_obl_tnames(list(string()), xac_strset(), xac_strset()) -> xac_strset().
xac_prune_obl_tnames(Names, Pa, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Names), Pa) of
            true -> xac_prune_obl_tnames(al_cdr(Names), Pa, Acc);
            false -> xac_prune_obl_tnames(al_cdr(Names), Pa, xac_prune_put_name(Acc, al_car(Names)))
        end
    end.

%% Is every parameter of a def either bare or a two-element `(name type)` with a plain type?
% -spec xac_prune_params_plain_p(any(), xac_strset()) -> boolean().
xac_prune_params_plain_p(Ps, Pa) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case is_atom(al_car(Ps)) of
                true -> xac_prune_params_plain_p(al_cdr(Ps), Pa);
                false -> case (al_pairp(al_car(Ps)) andalso
                    al_pairp(al_cdr(al_car(Ps))) andalso
                    al_null(al_cdr(al_cdr(al_car(Ps))))) of
                    true -> case al_truthy(xac_prune_plain_type_p(al_car(al_cdr(al_car(Ps))), Pa)) of
                        true ->
                            xac_prune_params_plain_p(al_cdr(Ps), Pa);
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Are the parameter annotations and the declared return type (if any) of def `f` all plain?
% -spec xac_prune_sig_plain_p(any(), xac_strset()) -> boolean().
xac_prune_sig_plain_p(F, Pa) ->
    After = al_cdr(al_cdr(al_cdr(F))),
    case al_truthy(xac_prune_params_plain_p(al_nth(2, F), Pa)) of
        true ->
            case (not ((is_list(After) andalso After =/= []) andalso
    al_truthy(xac_arrow_sym_p(al_car(After))) andalso
    al_pairp(al_cdr(After)))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xac_prune_plain_type_p(al_car(al_cdr(After)), Pa)
            end;
        false -> nil
    end.

%% Drop trailing '?' and '!' bytes from the first `n` bytes of `s`.
% -spec xac_prune_strip_suffix(string(), integer()) -> string().
xac_prune_strip_suffix(S, N) ->
    case ((N > 0) andalso
        ((al_at(S, al_wrap((N - 1))) =:= 63) orelse (al_at(S, al_wrap((N - 1))) =:= 33))) of
        true -> xac_prune_strip_suffix(S, al_wrap((N - 1)));
        false -> al_sub(S, 0, N)
    end.

%% Is some run of '-'-separated components of `s` starting at byte `i` (ending at or after `j`) in `tn`?
% -spec xac_prune_tname_ends(string(), integer(), integer(), integer(), xac_strset()) -> boolean().
xac_prune_tname_ends(S, I, J, N, Tn) ->
    D = string_find(S, "-", J),
    case (D < 0) of
        true -> maps:is_key(al_sub(S, I, N), Tn);
        false ->
            case maps:is_key(al_sub(S, I, D), Tn) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xac_prune_tname_ends(S, I, al_wrap((D + 1)), N, Tn)
            end
    end.

%% Try every component start of `s` at or after byte `i` for xac-prune-tname-ends.
% -spec xac_prune_tname_starts(string(), integer(), integer(), xac_strset()) -> boolean().
xac_prune_tname_starts(S, I, N, Tn) ->
    case (I > N) of
        true -> nil;
        false -> case al_truthy(xac_prune_tname_ends(S, I, I, N, Tn)) of
            true -> true;
            false -> D = string_find(S, "-", I),
            case (D < 0) of
                true -> nil;
                false -> xac_prune_tname_starts(S, al_wrap((D + 1)), N, Tn)
            end
        end
    end.

%% Does any mentioned symbol name a declared type or contain one as a run of '-'-separated components (after
%% trailing '?'/'!'), the way struct/ADT constructors, accessors and predicates (make-s, s-a, s?) do?
% -spec xac_prune_any_tname_p(list(string()), xac_strset()) -> boolean().
xac_prune_any_tname_p(Syms, Tn) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> nil;
        false -> case al_truthy(xac_prune_tname_starts(al_car(Syms), 0, al_len(al_car(Syms)), Tn)) of
            true -> true;
            false -> case al_truthy(begin
                Core = xac_prune_strip_suffix(al_car(Syms), al_len(al_car(Syms))),
                xac_prune_tname_starts(Core, 0, al_len(Core), Tn)
            end) of
                true -> true;
                false -> xac_prune_any_tname_p(al_cdr(Syms), Tn)
            end
        end
    end.

%% Is any string of `xs` in the set `s`?
% -spec xac_prune_any_in_p(list(string()), xac_strset()) -> boolean().
xac_prune_any_in_p(Xs, S) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Xs), S) of
            true -> true;
            false -> xac_prune_any_in_p(al_cdr(Xs), S)
        end
    end.

%% Is a `let`-family binding list free of non-plain `((name type) value)` annotations?
% -spec xac_prune_binds_plain_p(any(), xac_strset()) -> boolean().
xac_prune_binds_plain_p(Bs, Pa) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Bs)) andalso al_pairp(al_car(al_car(Bs)))) of
            true -> case al_truthy(xac_prune_params_plain_p([al_car(al_car(Bs))], Pa)) of
                true ->
                    xac_prune_binds_plain_p(al_cdr(Bs), Pa);
                false -> nil
            end;
            false -> xac_prune_binds_plain_p(al_cdr(Bs), Pa)
        end
    end.

%% Does a lambda/fn form carry a non-plain parameter or `-> type` annotation?
% -spec xac_prune_lambda_obl_p(any(), xac_strset()) -> boolean().
xac_prune_lambda_obl_p(E, Pa) ->
    case (not al_pairp(al_cdr(E))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_truthy(xac_prune_params_plain_p(al_car(al_cdr(E)), Pa))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_pairp(al_cdr(al_cdr(E))) of
                        true ->
                            case al_truthy(xac_arrow_sym_p(al_car(al_cdr(al_cdr(E))))) of
                                true ->
                                    ((not al_pairp(al_cdr(al_cdr(al_cdr(E))))) orelse
                                        (not al_truthy(xac_prune_plain_type_p(al_car(al_cdr(al_cdr(al_cdr(E)))), Pa))));
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Does a def/def-/defun/defun-local form carry an own obligation: a possible contract, a generic header (type
%% or length parameters), or a non-plain signature?
% -spec xac_prune_def_obl_p(any(), xac_strset()) -> boolean().
xac_prune_def_obl_p(E, Pa) ->
    case xac_prune_maybe_contract_p(E) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (al_pairp(al_car(al_cdr(E))) orelse (not al_truthy(xac_prune_sig_plain_p(E, Pa))))
    end.

%% Does one subform of a def carry a Wave-T12 annotation: a non-plain lambda/let/bind/nested-def annotation,
%% a typed-vector head `(i64-vec ...)`, a `(vec T N)` whose element is a type name, or an `or` with a quoted
%% singleton symbol? Over-approximates on ordinary code (only keeps more defs).
% -spec xac_prune_node_obl_p(any(), xac_strset(), xac_strset()) -> boolean().
xac_prune_node_obl_p(E, Pa, Tn) ->
    H = case is_atom(al_car(E)) of
        true -> xac_unbang_str(al_car(E));
        false -> ""
    end,
    case (not al_null(xac_prune_def_name(E))) of
        true -> xac_prune_def_obl_p(E, Pa);
        false -> case ((H =:= "lambda") orelse (H =:= "fn")) of
            true -> xac_prune_lambda_obl_p(E, Pa);
            false -> case ((H =:= "let") orelse (H =:= "let*") orelse (H =:= "letrec") orelse (H =:= "letrec*")) of
                true -> (al_pairp(al_cdr(E)) andalso (not al_truthy(xac_prune_binds_plain_p(al_car(al_cdr(E)), Pa))));
                false -> case (H =:= "bind") of
                    true -> (al_pairp(al_cdr(E)) andalso (not al_truthy(xac_prune_params_plain_p(al_car(al_cdr(E)), Pa))));
                    false -> case ((H =:= "i64-vec") orelse
                        (H =:= "f64-vec") orelse
                        (H =:= "f32-vec") orelse
                        (H =:= "i32-vec") orelse
                        (H =:= "u8-vec")) of
                        true -> true;
                        false -> case ((H =:= "vec") orelse (H =:= "vector")) of
                            true -> case al_pairp(al_cdr(E)) of
                                true ->
                                    case al_pairp(al_cdr(al_cdr(E))) of
                                        true ->
                                            case is_atom(al_car(al_cdr(E))) of
                                                true ->
                                                    case xac_known_prim_type_p(al_car(al_cdr(E))) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            (maps:is_key(xac_sym_base_name(al_car(al_cdr(E))), Pa) orelse
                                                                maps:is_key(xac_sym_base_name(al_car(al_cdr(E))), Tn))
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case (H =:= "or") of
                                true -> xac_prune_has_quoted_sym_p(al_cdr(E));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Does a list contain a quoted symbol element `'s`?
% -spec xac_prune_has_quoted_sym_p(any()) -> boolean().
xac_prune_has_quoted_sym_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso
            (al_car(al_car(Xs)) =:= quote) andalso
            al_pairp(al_cdr(al_car(Xs))) andalso
            is_atom(al_car(al_cdr(al_car(Xs))))) of
            true -> true;
            false -> xac_prune_has_quoted_sym_p(al_cdr(Xs))
        end
    end.

%% Walk every subform (lists, improper tails and vector literals) on an explicit stack, reporting whether any
%% carries a Wave-T12 annotation (xac-prune-node-obl-p).
% -spec xac_prune_walk_obl_p(list(any()), xac_strset(), xac_strset()) -> boolean().
xac_prune_walk_obl_p(Stk, Pa, Tn) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(E) andalso E =/= []) of
                true -> case al_truthy(xac_prune_node_obl_p(E, Pa, Tn)) of
                    true -> true;
                    false -> xac_prune_walk_obl_p([al_car(E) | al_cons(al_cdr(E), Rem)], Pa, Tn)
                end;
                false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                    true -> xac_prune_walk_obl_p(xac_push_vec_elems(E, al_wrap((al_len(E) - 1)), Rem), Pa, Tn);
                    false -> xac_prune_walk_obl_p(Rem, Pa, Tn)
                end
            end
    end.

%% Per-def facts for the obligation fixpoint: (vec base-name mentioned-symbols self-obligated), where a def is
%% self-obligated when it or any subform carries an own obligation or annotation (xac-prune-walk-obl-p) or it
%% mentions an obligation-bearing declared type name `tn`.
% -spec xac_prune_def_infos(list(any()), xac_strset(), xac_strset(), list(any())) -> list(any()).
xac_prune_def_infos(Defs, Pa, Tn, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Defs),
            Syms = maps:keys(xac_prune_scan_syms([F], #{})),
            Self = case xac_prune_walk_obl_p([F], Pa, Tn) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xac_prune_any_tname_p(Syms, Tn)
            end,
            xac_prune_def_infos(al_cdr(Defs), Pa, Tn, al_cons(al_vec([xac_prune_def_name(F), Syms, Self]), Acc))
    end.

%% One propagation pass: add each def that is self-obligated or mentions an obligated name. Returns (changed . set).
% -spec xac_prune_obl_pass(list(any()), xac_strset(), boolean()) -> {boolean(), xac_strset()}.
xac_prune_obl_pass(Infos, Obl, Changed) ->
    case (Infos =:= nil orelse Infos =:= []) of
        true -> al_cons(Changed, Obl);
        false ->
            Inf = al_car(Infos),
            Nm = al_at(Inf, 0),
            case ((not maps:is_key(Nm, Obl)) andalso
                (al_truthy(al_at(Inf, 2)) orelse al_truthy(xac_prune_any_in_p(al_at(Inf, 1), Obl)))) of
                true -> xac_prune_obl_pass(al_cdr(Infos), al_put(Obl, Nm, true), true);
                false -> xac_prune_obl_pass(al_cdr(Infos), Obl, Changed)
            end
    end.

%% Iterate xac-prune-obl-pass to its fixpoint.
% -spec xac_prune_obl_fix(list(any()), xac_strset()) -> xac_strset().
xac_prune_obl_fix(Infos, Obl) ->
    R = xac_prune_obl_pass(Infos, Obl, nil),
    case al_truthy(al_car(R)) of
        true -> xac_prune_obl_fix(Infos, al_cdr(R));
        false -> al_cdr(R)
    end.

%% Base names of every def that carries, or reaches by mention, a contract or a derived Wave-T12 obligation.
% -spec xac_prune_obligated_names(list(any())) -> xac_strset().
xac_prune_obligated_names(Forms) ->
    Td = xac_prune_tdecls(Forms, al_cons(#{}, #{})),
    Pa = xac_prune_pa_fix(al_car(Td), al_cdr(Td), #{}),
    Tn = xac_prune_obl_tnames(maps:keys(al_car(Td)), Pa, al_cdr(Td)),
    xac_prune_obl_fix(xac_prune_def_infos(xac_prune_all_defs(Forms, nil), Pa, Tn, nil), #{}).

%% Is an alias body a refinement `(base binder pred)` over a scalar base or a refined alias in `ra` (with a
%% comparison/logical predicate head), or a plain rename of a refined alias?
% -spec xac_refined_alias_body_p(any(), xac_strset()) -> boolean().
xac_refined_alias_body_p(B, Ra) ->
    case is_atom(B) of
        true -> maps:is_key(xac_sym_base_name(B), Ra);
        false -> case ((is_list(B) andalso B =/= []) andalso
            (xac_proper_list_len_loop(B, 0) =:= 3) andalso
            is_atom(al_car(B)) andalso
            is_atom(al_car(al_cdr(B)))) of
            true -> H = xac_unbang_str(al_car(B)),
            case ((H =:= "i64") orelse
                (H =:= "int") orelse
                (H =:= "integer") orelse
                (H =:= "fixnum") orelse
                (H =:= "num") orelse
                (H =:= "number") orelse
                (H =:= "f64") orelse
                (H =:= "float") orelse
                maps:is_key(xac_sym_base_name(al_car(B)), Ra)) of
                true ->
                    xac_ret_pred_head_p(al_nth(2, B));
                false -> nil
            end;
            false -> nil
        end
    end.

%% One pass of the refined-alias fixpoint over the unique aliases outside `others`. Returns (changed . ra).
% -spec xac_ra_pass(list(string()), #{string() => any()}, xac_strset(), xac_strset(), boolean()) -> {boolean(), xac_strset()}.
xac_ra_pass(Names, Al, Others, Ra, Changed) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Changed, Ra);
        false -> case ((not maps:is_key(al_car(Names), Ra)) andalso
            (not maps:is_key(al_car(Names), Others)) andalso
            al_truthy(xac_refined_alias_body_p(maps:get(al_car(Names), Al, nil), Ra))) of
            true -> xac_ra_pass(al_cdr(Names), Al, Others, al_put(Ra, al_car(Names), true), true);
            false -> xac_ra_pass(al_cdr(Names), Al, Others, Ra, Changed)
        end
    end.

%% Iterate xac-ra-pass to its fixpoint.
% -spec xac_ra_fix(#{string() => any()}, xac_strset(), xac_strset()) -> xac_strset().
xac_ra_fix(Al, Others, Ra) ->
    R = xac_ra_pass(maps:keys(Al), Al, Others, Ra, nil),
    case al_truthy(al_car(R)) of
        true -> xac_ra_fix(Al, Others, al_cdr(R));
        false -> al_cdr(R)
    end.

%% Base names of the uniquely declared refined type aliases of a program (`(type Port (i64 p (>= p 1)))`,
%% chains of them, and renames of them), whose uses synthesize contracts the verifiers report as specs.
% -spec xac_refined_alias_names(any()) -> xac_strset().
xac_refined_alias_names(Forms) ->
    Td = xac_prune_tdecls(Forms, al_cons(#{}, #{})),
    xac_ra_fix(al_car(Td), al_cdr(Td), #{}).

%% Does some `(name type)` parameter of a def use a refined alias in `ra` as its type?
% -spec xac_params_alias_p(any(), xac_strset()) -> boolean().
xac_params_alias_p(Ps, Ra) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            is_atom(al_car(al_cdr(al_car(Ps)))) andalso
            maps:is_key(xac_sym_base_name(al_car(al_cdr(al_car(Ps)))), Ra)) of
            true -> true;
            false -> xac_params_alias_p(al_cdr(Ps), Ra)
        end
    end.

%% Does def `f` declare a refined alias (`ra`) as its return type or, when `params` is set, as a parameter
%% type? The counters add such defs so a verifier that silently drops their synthesized contract is caught.
% -spec xac_def_alias_refined_p(any(), xac_strset(), boolean()) -> boolean().
xac_def_alias_refined_p(F, Ra, Params) ->
    case (not al_null(xac_prune_def_name(F))) of
        true ->
            begin
                After = al_cdr(al_cdr(al_cdr(F))),
                case case (is_list(After) andalso After =/= []) of
                    true ->
                        case al_truthy(xac_arrow_sym_p(al_car(After))) of
                            true ->
                                (al_pairp(al_cdr(After)) andalso
                                    is_atom(al_car(al_cdr(After))) andalso
                                    maps:is_key(xac_sym_base_name(al_car(al_cdr(After))), Ra));
                            false -> nil
                        end;
                    false -> nil
                end of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_truthy(Params) of true -> xac_params_alias_p(al_nth(2, F), Ra); false -> nil end
                end
            end;
        false -> nil
    end.

%% Is a top-level form a `(module NAME ...)` bundled from an imported library (a member of `libs`)?
% -spec xac_prune_lib_mod_p(any(), xac_strset()) -> boolean().
xac_prune_lib_mod_p(F, Libs) ->
    ((is_list(F) andalso F =/= []) andalso
        (al_car(F) =:= module) andalso
        al_pairp(al_cdr(F)) andalso
        is_atom(al_car(al_cdr(F))) andalso
        maps:is_key(al_str(al_car(al_cdr(F))), Libs)).

%% Is `f` prunable in its module: a contract-free def that, outside library modules, also carries no derived
%% obligation (its base name is not in the obligated-name set `obl`)?
%% Under both rules a def using a refined alias in its signature stays, like an inline refinement, so the
%% anti-skip counters (which count such defs) never exceed what the verifiers see.
% -spec xac_prune_cand_in_p(any(), boolean(), xac_strset(), xac_strset()) -> boolean().
xac_prune_cand_in_p(F, Lib, Obl, Ra) ->
    case al_truthy(xac_prune_candidate_p(F)) of
        true ->
            case (not al_truthy(xac_def_alias_refined_p(F, Ra, true))) of
                true ->
                    case Lib of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (not maps:is_key(xac_prune_def_name(F), Obl))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Split top-level forms into (candidates . roots): candidates are the prunable defs directly inside
%% (module ...) forms (xac-prune-cand-in-p); roots are every other form (module export lists excluded).
% -spec xac_prune_split_loop(list(any()), xac_strset(), xac_strset(), xac_strset(), list(any()), list(any())) -> {list(any()), list(any())}.
xac_prune_split_loop(Forms, Libs, Obl, Ra, Cands, Roots) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Cands, Roots);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= module) andalso al_pairp(al_cdr(F))) of
                true ->
                    Sub = xac_prune_split_body(al_cdr(al_cdr(F)), xac_prune_lib_mod_p(F, Libs), Obl, Ra, Cands, Roots),
                    xac_prune_split_loop(al_cdr(Forms), Libs, Obl, Ra, al_car(Sub), al_cdr(Sub));
                false -> xac_prune_split_loop(al_cdr(Forms), Libs, Obl, Ra, Cands, al_cons(F, Roots))
            end
    end.

%% Classify the forms of one module body for xac-prune-split-loop.
% -spec xac_prune_split_body(any(), boolean(), xac_strset(), xac_strset(), list(any()), list(any())) -> {list(any()), list(any())}.
xac_prune_split_body(Body, Lib, Obl, Ra, Cands, Roots) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> al_cons(Cands, Roots);
        false -> case al_truthy(xac_prune_cand_in_p(al_car(Body), Lib, Obl, Ra)) of
            true -> xac_prune_split_body(al_cdr(Body), Lib, Obl, Ra, al_cons(al_car(Body), Cands), Roots);
            false -> case (al_pairp(al_car(Body)) andalso (al_car(al_car(Body)) =:= export)) of
                true -> xac_prune_split_body(al_cdr(Body), Lib, Obl, Ra, Cands, Roots);
                false -> xac_prune_split_body(al_cdr(Body), Lib, Obl, Ra, Cands, al_cons(al_car(Body), Roots))
            end
        end
    end.

%% One pass of the reachability fixpoint over indexed candidates: keep (and scan) every candidate whose base
%% name is referenced. Returns (changed kept-ids names).
% -spec xac_prune_pass(list(any()), integer(), #{integer() => boolean()}, xac_strset(), boolean()) -> list(any()).
xac_prune_pass(Cands, Idx, KeptIds, Names, Changed) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> al_vec([Changed, KeptIds, Names]);
        false ->
            F = al_car(Cands),
            Nm = xac_prune_def_name(F),
            case (maps:is_key(Idx, KeptIds) orelse (not maps:is_key(Nm, Names))) of
                true -> xac_prune_pass(al_cdr(Cands), al_wrap((Idx + 1)), KeptIds, Names, Changed);
                false ->
                    xac_prune_pass(
                        al_cdr(Cands),
                        al_wrap((Idx + 1)),
                        al_put(KeptIds, Idx, true),
                        xac_prune_scan_syms([F], Names),
                        true
                    )
            end
    end.

%% Iterate xac-prune-pass to a fixpoint; returns the final referenced-name set (kept candidates are exactly
%% those whose base name it contains).
% -spec xac_prune_fix(list(any()), #{integer() => boolean()}, xac_strset()) -> xac_strset().
xac_prune_fix(Cands, KeptIds, Names) ->
    R = xac_prune_pass(Cands, 0, KeptIds, Names, nil),
    case al_truthy(al_at(R, 0)) of
        true -> xac_prune_fix(Cands, al_at(R, 1), al_at(R, 2));
        false -> al_at(R, 2)
    end.

%% Base names of all candidates (kept or not) for export-list filtering.
% -spec xac_prune_cand_names(list(any()), xac_strset()) -> xac_strset().
xac_prune_cand_names(Cands, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Acc;
        false -> xac_prune_cand_names(al_cdr(Cands), al_put(Acc, xac_prune_def_name(al_car(Cands)), true))
    end.

%% Drop exported names that only refer to pruned defs.
% -spec xac_prune_export_syms(any(), xac_strset(), list(any())) -> list(any()).
xac_prune_export_syms(Xs, Dropped, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Xs)) andalso maps:is_key(xac_sym_base_name(al_car(Xs)), Dropped)) of
            true -> xac_prune_export_syms(al_cdr(Xs), Dropped, Acc);
            false -> xac_prune_export_syms(al_cdr(Xs), Dropped, al_cons(al_car(Xs), Acc))
        end
    end.

%% Rewrite one module body, dropping pruned candidate defs and their export entries.
% -spec xac_prune_body(any(), boolean(), xac_strset(), xac_strset(), xac_strset(), xac_strset(), list(any())) -> list(any()).
xac_prune_body(Body, Lib, Obl, Ra, Kept, Dropped, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xac_prune_cand_in_p(al_car(Body), Lib, Obl, Ra)) andalso
            (not maps:is_key(xac_prune_def_name(al_car(Body)), Kept))) of
            true -> xac_prune_body(al_cdr(Body), Lib, Obl, Ra, Kept, Dropped, Acc);
            false -> case (al_pairp(al_car(Body)) andalso (al_car(al_car(Body)) =:= export)) of
                true -> xac_prune_body(
                    al_cdr(Body),
                    Lib,
                    Obl,
                    Ra,
                    Kept,
                    Dropped,
                    al_cons(al_cons(export, xac_prune_export_syms(al_cdr(al_car(Body)), Dropped, nil)), Acc)
                );
                false -> xac_prune_body(al_cdr(Body), Lib, Obl, Ra, Kept, Dropped, al_cons(al_car(Body), Acc))
            end
        end
    end.

%% Rewrite top-level forms with every module body pruned.
% -spec xac_prune_forms_loop(list(any()), xac_strset(), xac_strset(), xac_strset(), xac_strset(), xac_strset(), list(any())) -> list(any()).
xac_prune_forms_loop(Forms, Libs, Obl, Ra, Kept, Dropped, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            xac_prune_forms_loop(
                al_cdr(Forms),
                Libs,
                Obl,
                Ra,
                Kept,
                Dropped,
                al_cons(case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= module) andalso al_pairp(al_cdr(F))) of
                    true -> [module | al_cons(al_car(al_cdr(F)), xac_prune_body(al_cdr(al_cdr(F)), xac_prune_lib_mod_p(F, Libs), Obl, Ra, Kept, Dropped, nil))];
                    false -> F
                end, Acc)
            )
    end.

%% Names of pruned (unreachable) candidates that no kept candidate shares a base name with.
% -spec xac_prune_dropped(list(string()), xac_strset(), xac_strset()) -> xac_strset().
xac_prune_dropped(Names, Kept, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Names), Kept) of
            true -> xac_prune_dropped(al_cdr(Names), Kept, Acc);
            false -> xac_prune_dropped(al_cdr(Names), Kept, al_put(Acc, al_car(Names), true))
        end
    end.

%% Prune a parsed program whose library modules are `libs`: returns (cons pruned-forms dropped-count).
% -spec xac_prune_verify_forms(list(any()), xac_strset()) -> {list(any()), integer()}.
xac_prune_verify_forms(Forms, Libs) ->
    Obl = xac_prune_obligated_names(Forms),
    Ra = xac_refined_alias_names(Forms),
    Sp = xac_prune_split_loop(Forms, Libs, Obl, Ra, nil, nil),
    Cands = al_car(Sp),
    Names0 = xac_prune_scan_syms(al_cdr(Sp), #{}),
    Kept = xac_prune_fix(Cands, #{}, Names0),
    Dropped = xac_prune_dropped(maps:keys(xac_prune_cand_names(Cands, #{})), Kept, #{}),
    case al_null(maps:keys(Dropped)) of
        true -> al_cons(Forms, 0);
        false -> al_cons(xac_prune_forms_loop(Forms, Libs, Obl, Ra, Kept, Dropped, nil), al_len(maps:keys(Dropped)))
    end.

%% Library module names: declared in the bundle, imported by some bundled form, and not declared in the entry.
% -spec xac_prune_lib_filter(list(string()), xac_strset(), xac_strset(), xac_strset()) -> xac_strset().
xac_prune_lib_filter(Mods, EntryMods, Imported, Acc) ->
    case (Mods =:= nil orelse Mods =:= []) of
        true -> Acc;
        false -> case (maps:is_key(al_car(Mods), Imported) andalso (not maps:is_key(al_car(Mods), EntryMods))) of
            true -> xac_prune_lib_filter(al_cdr(Mods), EntryMods, Imported, al_put(Acc, al_car(Mods), true));
            false -> xac_prune_lib_filter(al_cdr(Mods), EntryMods, Imported, Acc)
        end
    end.

%% Set of the strings in a list.
% -spec xac_prune_str_set(list(string()), xac_strset()) -> xac_strset().
xac_prune_str_set(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xac_prune_str_set(al_cdr(Xs), al_put(Acc, al_car(Xs), true))
    end.

%% The exact text the bundler appends for an entry file `raw`: a shebang line blanked to a newline and a
%% final newline added when missing (mirrors xac-concat-pair-contents-loop).
% -spec xac_prune_entry_part(string()) -> string().
xac_prune_entry_part(Raw) ->
    N = al_len(Raw),
    Sb = xac_skip_shebang(Raw, N),
    Txt = case (Sb > 0) of
        true -> ("\n" ++ al_sub(Raw, Sb, N));
        false -> Raw
    end,
    Tn = al_len(Txt),
    case ((Tn > 0) andalso (al_at(Txt, al_wrap((Tn - 1))) =:= 10)) of
        true -> Txt;
        false -> (Txt ++ "\n")
    end.

%% Library module names from the bundle text and the entry part it ends with: declared in the bundle,
%% imported by some bundled form, and not declared by the entry part. Empty when either side fails to parse.
% -spec xac_prune_lib_mods_text(string(), string()) -> xac_strset().
xac_prune_lib_mods_text(Btxt, Part) ->
    Er = xac_parse_lisp(Part),
    Br = xac_parse_lisp(Btxt),
    Es = case al_truthy(al_car(Er)) of
        true -> xac_scan_ast_mods_imports(al_cdr(Er));
        false -> [nil]
    end,
    Bs = case al_truthy(al_car(Br)) of
        true -> xac_scan_ast_mods_imports(al_cdr(Br));
        false -> [nil]
    end,
    case (al_truthy(al_car(Es)) andalso al_truthy(al_car(Bs))) of
        true ->
            xac_prune_lib_filter(
                maps:keys(al_at(al_cdr(Bs), 0)),
                al_at(al_cdr(Es), 0),
                xac_prune_str_set(al_at(al_cdr(Bs), 1), #{}),
                #{}
            );
        false -> #{}
    end.

%% Names of the modules a bundled verification input took from imported library files. `bundle` is the
%% private staged bundle and `entry-raw` the entry source the bundler held in memory when it wrote that
%% bundle (slot 3 of its record), so no re-read of the entry file is involved. A bundle that does not end
%% with the entry part, an unreadable bundle, or a parse failure yields the empty set (no module is treated
%% as a library; every module gets the obligation-aware rule).
% !caps: (!fs-ro !try)
% -spec xac_prune_lib_mods(string(), any()) -> xac_strset().
xac_prune_lib_mods(Bundle, EntryRaw) ->
    Rb = al_try(fun() -> read_file(Bundle) end),
    case ((al_at(Rb, 0) =:= ok) andalso is_list(al_at(Rb, 1)) andalso is_list(EntryRaw)) of
        true ->
            Btxt = al_at(Rb, 1),
            Part = xac_prune_entry_part(EntryRaw),
            Lb = al_len(Btxt),
            Lp = al_len(Part),
            case ((Lb >= Lp) andalso (al_sub(Btxt, al_wrap((Lb - Lp)), Lb) =:= Part)) of
                true -> xac_prune_lib_mods_text(Btxt, Part);
                false -> #{}
            end;
        false -> #{}
    end.

%% Library module names for a verify run: empty for a self-contained entry (no bundle record), otherwise
%% xac-prune-lib-mods over the staged bundle and the bundler's in-memory entry text.
% !caps: (!fs-ro !try)
% -spec xac_verify_lib_mods(string(), any()) -> xac_strset().
xac_verify_lib_mods(Bundle, Bpair) ->
    case ((is_list(Bpair) andalso Bpair =/= []) andalso
        al_vecp(al_car(Bpair)) andalso
        (al_len(al_car(Bpair)) >= 4)) of
        true -> xac_prune_lib_mods(Bundle, al_at(al_car(Bpair), 3));
        false -> #{}
    end.

%% Write the pruned extractor input next to `src` (or return `src` unchanged when nothing is pruned), with
%% `libs` the library module names (xac-prune-lib-mods), failing closed unless the pruned program
%% round-trips through the reader.
% !caps: !fs
% -spec xac_prune_verify_file(string(), xac_strset(), string(), string()) -> xac_result(any()).
xac_prune_verify_file(Src, Libs, Dir, Tag) ->
    xac_let_ok_with(
        e(al_cons(nil, ("parse error in " ++ Src ++ ": " ++ e))),
        (forms(xac_parse_lisp(read_file(Src))))(),
        begin
            Pr = xac_prune_verify_forms(forms, Libs),
            case (al_cdr(Pr) =:= 0) of
                true -> al_cons(true, Src);
                false ->
                    Text = format_program(al_car(Pr)),
                    Dest = xac_path_join(Dir, (Tag ++ "_pruned.aln")),
                    xac_let_ok(
                        (roundtrip(xac_parse_lisp(Text)))(),
                        case (roundtrip =:= al_car(Pr)) of
                            true ->
                                write_file(Dest, Text),
                                al_cons(true, Dest);
                            false -> al_cons(nil, "pruned verification source changed a kept form")
                        end
                    )
            end
        end
    ).

%% Strip top-level proof law declarations into a verified round-trippable runtime source file for pure compilation.
% !caps: !fs
% -spec xac_verify_runtime_source(string(), string()) -> xac_result(any()).
xac_verify_runtime_source(Source, Dir) ->
    xac_let_ok_with(
        e(al_cons(nil, ("parse error in " ++ Source ++ ": " ++ e))),
        (forms(xac_parse_lisp(read_file(Source))))(),
        xac_let_ok(
            (projected(xac_verify_project_forms(forms, nil, 0, #{})))(),
            begin
                Laws = al_cdr(projected),
                case (Laws =:= 0) of
                    true -> [true | al_cons(Source, Laws)];
                    false ->
                        RuntimeSrc = xac_path_join(Dir, "runtime.aln"),
                        RuntimeForms = al_car(projected),
                        RuntimeText = format_program(RuntimeForms),
                        xac_let_ok(
                            (roundtrip(xac_parse_lisp(RuntimeText)))(),
                            case (roundtrip =:= RuntimeForms) of
                                true ->
                                    write_file(RuntimeSrc, RuntimeText),
                                    [true | al_cons(RuntimeSrc, Laws)];
                                false -> al_cons(nil, "runtime source projection changed an executable form")
                            end
                        )
                end
            end
        )
    ).

%% Count functions with any contract/refinement and top-level law declarations across a parsed program.
% -spec xac_count_native_loop(list(any()), integer(), integer(), any(), xac_strintmap(), xac_strintmap(), xac_opts(), xac_modtypemap(), xac_strset()) -> {integer(), integer()}.
xac_count_native_loop(Forms, SAcc, LAcc, CurMod, BaseTmap, Tmap, Mexps, Mtyps, Ra) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(SAcc, LAcc);
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= module) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                al_pairp(al_cdr(al_cdr(F)))) of
                true -> Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                Mt = maps:get(Mname, Mtyps, nil),
                ModT0 = case (Mt =:= nil orelse Mt =:= []) of
                    true -> BaseTmap;
                    false -> xac_bind_imported_tkeys(maps:keys(Mt), Mname, nil, true, BaseTmap)
                end,
                ModT = xac_resolve_imp_tmap_loop(al_cdr(al_cdr(F)), Mname, ModT0, Mexps, Mtyps),
                Sub = xac_count_native_loop(al_cdr(al_cdr(F)), 0, 0, Mname, ModT, ModT, Mexps, Mtyps, Ra),
                xac_count_native_loop(
                    Rem,
                    (SAcc + al_car(Sub)),
                    (LAcc + al_cdr(Sub)),
                    CurMod,
                    BaseTmap,
                    Tmap,
                    Mexps,
                    Mtyps,
                    Ra
                );
                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= import)) of
                    true -> Nt = xac_apply_imp_types(F, CurMod, Tmap, Mexps, Mtyps),
                    xac_count_native_loop(Rem, SAcc, LAcc, CurMod, BaseTmap, Nt, Mexps, Mtyps, Ra);
                    false -> case al_truthy(xac_is_law_form_p(F)) of
                        true -> xac_count_native_loop(Rem, SAcc, (LAcc + 1), CurMod, BaseTmap, Tmap, Mexps, Mtyps, Ra);
                        false -> case al_truthy(xac_is_impl_form_p(F)) of
                            true -> Sub_1 = xac_count_native_loop(xac_impl_clauses(F), 0, 0, CurMod, BaseTmap, Tmap, Mexps, Mtyps, Ra),
                            xac_count_native_loop(
                                Rem,
                                (SAcc + al_car(Sub_1)),
                                (LAcc + al_cdr(Sub_1)),
                                CurMod,
                                BaseTmap,
                                Tmap,
                                Mexps,
                                Mtyps,
                                Ra
                            );
                            false -> case al_truthy(xac_is_trait_form_p(F)) of
                                true -> Sub_2 = xac_count_native_loop(xac_trait_clauses(F), 0, 0, CurMod, BaseTmap, Tmap, Mexps, Mtyps, Ra),
                                xac_count_native_loop(
                                    Rem,
                                    (SAcc + al_car(Sub_2)),
                                    (LAcc + al_cdr(Sub_2)),
                                    CurMod,
                                    BaseTmap,
                                    Tmap,
                                    Mexps,
                                    Mtyps,
                                    Ra
                                );
                                false -> xac_count_native_loop(
                                    Rem,
                                    case (al_truthy(xac_defun_has_any_contract_with(F, Tmap)) orelse
                                        al_truthy(xac_def_alias_refined_p(F, Ra, true))) of
                                        true -> (SAcc + 1);
                                        false -> SAcc
                                    end,
                                    LAcc,
                                    CurMod,
                                    BaseTmap,
                                    Tmap,
                                    Mexps,
                                    Mtyps,
                                    Ra
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Parse a source file and count declared specs and laws for --verify-native completeness checks.
% !caps: !fs-ro
% -spec xac_count_native_specs_and_laws_file(string()) -> xac_result(any()).
xac_count_native_specs_and_laws_file(Path) ->
    xac_let_ok_with(
        e(al_cons(nil, ("parse error in " ++ Path ++ ": " ++ e))),
        (forms(xac_parse_lisp(read_file(Path))))(),
        begin
            St = xac_collect_mod_tdecls_state(forms, nil, #{}, #{}),
            BaseT = al_car(St),
            Mtyps = al_cdr(St),
            TopT = xac_resolve_imp_tmap_loop(forms, nil, BaseT, #{}, Mtyps),
            al_cons(true, xac_count_native_loop(forms, 0, 0, nil, BaseT, TopT, #{}, Mtyps, xac_refined_alias_names(forms)))
        end
    ).

%% Advance past consecutive ASCII decimal digits starting at index i.
% -spec xac_scan_digits_end(string(), integer(), integer()) -> integer().
xac_scan_digits_end(S, I, N) ->
    case ((I < N) andalso (al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
        true -> xac_scan_digits_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Find the first whitespace-delimited key=<uint> metric in tool output.
% -spec xac_extract_stat_uint_loop(string(), string(), integer(), integer()) -> any().
xac_extract_stat_uint_loop(Text, Key, Klen, Start) ->
    Hit = xac_str_find_from(Text, Key, Start),
    case (Hit < 0) of
        true -> nil;
        false ->
            OkBnd = case (Hit =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xac_ws_byte_p(al_at(Text, al_wrap((Hit - 1))))
            end,
            Dstart = al_wrap((Hit + Klen)),
            case al_truthy(OkBnd) of
                true ->
                    Dend = xac_scan_digits_end(Text, Dstart, al_len(Text)),
                    NumS = al_sub(Text, Dstart, Dend),
                    case ((Dend > Dstart) andalso
                        ((Dend =:= al_len(Text)) orelse al_truthy(xac_ws_byte_p(al_at(Text, Dend))))) of
                        true -> xac_parse_uint(NumS);
                        false -> xac_extract_stat_uint_loop(Text, Key, Klen, Dstart)
                    end;
                false -> xac_extract_stat_uint_loop(Text, Key, Klen, Dstart)
            end
    end.

%% Extract the first unsigned integer metric matching key from verifier or optimizer stats output.
% -spec xac_extract_stat_uint(string(), string()) -> any().
xac_extract_stat_uint(Text, Key) ->
    xac_extract_stat_uint_loop(Text, Key, al_len(Key), 0).

%% Scan tool output for the last whitespace-delimited key=<uint> metric to resist forged earlier lines.
% -spec xac_extract_stat_uint_last_loop(string(), string(), integer(), integer(), any()) -> any().
xac_extract_stat_uint_last_loop(Text, Key, Klen, Start, LastV) ->
    Hit = xac_str_find_from(Text, Key, Start),
    case (Hit < 0) of
        true -> LastV;
        false ->
            OkBnd = case (Hit =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xac_ws_byte_p(al_at(Text, al_wrap((Hit - 1))))
            end,
            Dstart = al_wrap((Hit + Klen)),
            case al_truthy(OkBnd) of
                true ->
                    Dend = xac_scan_digits_end(Text, Dstart, al_len(Text)),
                    NumS = al_sub(Text, Dstart, Dend),
                    V = case ((Dend > Dstart) andalso
                        ((Dend =:= al_len(Text)) orelse al_truthy(xac_ws_byte_p(al_at(Text, Dend))))) of
                        true -> xac_parse_uint(NumS);
                        false -> nil
                    end,
                    xac_extract_stat_uint_last_loop(
                        Text,
                        Key,
                        Klen,
                        case (V =:= nil orelse V =:= []) of
                            true -> Dstart;
                            false -> Dend
                        end,
                        case (V =:= nil orelse V =:= []) of
                            true -> LastV;
                            false -> V
                        end
                    );
                false -> xac_extract_stat_uint_last_loop(Text, Key, Klen, Dstart, LastV)
            end
    end.

%% Extract the final unsigned integer metric matching key from verifier or optimizer stats output.
% -spec xac_extract_stat_uint_last(string(), string()) -> any().
xac_extract_stat_uint_last(Text, Key) ->
    xac_extract_stat_uint_last_loop(Text, Key, al_len(Key), 0, nil).

%% Return the first existing regular file path from a candidate list.
% !caps: (!fs-ro !try)
% -spec xac_probe_regular(xac_strlist()) -> any().
xac_probe_regular(Paths) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false -> case al_truthy(xac_regular_file_p(al_car(Paths))) of
            true -> al_car(Paths);
            false -> xac_probe_regular(al_cdr(Paths))
        end
    end.

%% Locate bench/verify/alien_opt_rules.lean relative to the running binary for --verify --opt certification.
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_opt_rules_lean(string()) -> any().
xac_resolve_opt_rules_lean(SelfDir) ->
    D = xac_real_self_dir(SelfDir),
    case al_truthy(xac_abs_path_p(D)) of
        true ->
            xac_probe_regular(
                [
                    xac_path_join(D, "../bench/verify/alien_opt_rules.lean"),
                    xac_path_join(D, "bench/verify/alien_opt_rules.lean")
                ]
            );
        false -> nil
    end.

%% Check whether a list of strings contains an exact match for needle.
% -spec xac_str_list_contains_p(xac_strlist(), string()) -> boolean().
xac_str_list_contains_p(Xs, Needle) ->
    xac_list_contains_p(Xs, Needle).

%% Check whether string s ends with suffix suf.
% -spec xac_str_ends_with_p(string(), string()) -> boolean().
xac_str_ends_with_p(S, Suf) ->
    Slen = al_len(S),
    Suflen = al_len(Suf),
    ((Slen >= Suflen) andalso (al_sub(S, al_wrap((Slen - Suflen)), Slen) =:= Suf)).

%% Check whether string s starts with prefix pfx.
% -spec xac_str_starts_with_p(string(), string()) -> boolean().
xac_str_starts_with_p(S, Pfx) ->
    Slen = al_len(S),
    Plen = al_len(Pfx),
    ((Slen >= Plen) andalso (al_sub(S, 0, Plen) =:= Pfx)).

%% Tail-recursively count elements of a list matching a pure predicate.
% -spec xac_list_count_p(list(A), fun((A) -> boolean()), integer()) -> integer().
xac_list_count_p(Xs, Pred, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            xac_list_count_p(
                al_cdr(Xs),
                Pred,
                case al_truthy(Pred(al_car(Xs))) of
                    true -> (Acc + 1);
                    false -> Acc
                end
            )
    end.

%% Count optimizer soundness theorems matching the opt_*_sound naming convention.
% -spec xac_count_opt_sound_thms(xac_strlist(), integer()) -> integer().
xac_count_opt_sound_thms(ThmNames, Acc) ->
    xac_list_count_p(
        ThmNames,
        fun(Nm) -> case al_truthy(xac_str_starts_with_p(Nm, "opt_")) of
                true ->
                    xac_str_ends_with_p(Nm, "_sound");
                false -> nil
            end end,
        Acc
    ).

%% Run alien-opt with --emit-lean-proof for --verify --opt, asserting rewritten == verified and disallowing --opt-laws.
% !caps: (!io !fs !exec !try)
% -spec xac_run_opt_for_verify(xac_opts(), string(), string()) -> xac_result(any()).
xac_run_opt_for_verify(Opts, SelfDir, SrcPath) ->
    case (not al_null(maps:get("opt-laws", Opts, nil))) of
        true -> al_cons(nil, "--verify --opt does not allow --opt-laws (custom uncertified rewrite laws cannot be kernel-certified)");
        false ->
            xac_let_ok(
                (opt_bin(xac_resolve_opt_bin(Opts, SelfDir)))(tmp_dir(xac_mktemp_dir("xa_cli_opt"))),
                begin
                    TmpOpt = xac_path_join('tmp-dir', "opt.aln"),
                    TmpCert = xac_path_join('tmp-dir', "opt_cert.lean"),
                    WantStats = maps:get("opt-stats", Opts, nil),
                    Cmd = ['opt-bin', "--file", SrcPath, "--out", TmpOpt, "--emit-lean-proof", TmpCert, "--stats"],
                    Ex = sys_exec(Cmd, ""),
                    Rc = al_nth(0, Ex),
                    Out = al_nth(1, Ex),
                    Err = al_nth(2, Ex),
                    case ((not (Rc =:= 0)) orelse
                        (not al_truthy(xac_regular_file_p(TmpOpt))) orelse
                        (not al_truthy(xac_regular_file_p(TmpCert)))) of
                        true ->
                            xac_rm_temp_dir('tmp-dir'),
                            case al_null(maps:get("json", Opts, nil)) of
                                true -> xac_forward_io(Out, Err);
                                false -> nil
                            end,
                            al_cons(nil, case al_truthy(maps:get("json", Opts, nil)) of
                    true -> xac_pick_err_msg(Out, Err, "alien-opt proof-carrying optimization failed");
                    false -> "alien-opt proof-carrying optimization failed"
                end);
                        false ->
                            Combined = (Out ++ "\n" ++ Err),
                            Rw = xac_extract_stat_uint(Combined, "rewritten="),
                            Vf = xac_extract_stat_uint(Combined, "verified="),
                            case ((Rw =:= nil orelse Rw =:= []) orelse (Vf =:= nil orelse Vf =:= []) orelse (not (Rw == Vf))) of
                                true ->
                                    xac_safe_unlink(TmpOpt),
                                    xac_safe_unlink(TmpCert),
                                    xac_rm_temp_dir('tmp-dir'),
                                    al_cons(nil, ("alien-opt rewrite verification failed (rewritten=" ++ case (Rw =:= nil orelse Rw =:= []) of
                    true -> "missing";
                    false -> al_str(Rw)
                end ++ ", verified=" ++ case (Vf =:= nil orelse Vf =:= []) of
                    true -> "missing";
                    false -> al_str(Vf)
                end ++ ")"));
                                false ->
                                    case (al_truthy(WantStats) andalso al_null(maps:get("json", Opts, nil))) of
                                        true ->
                                            xac_write_stdout(Out),
                                            xac_write_stderr(Err);
                                        false -> nil
                                    end,
                                    al_cons(true, al_vec([al_cons('tmp-dir', TmpOpt), Rw]))
                            end
                    end
                end
            )
    end.

%% Lex Lean 4 source (handling comments, raw/interpolated strings, and guillemets) to collect public theorems, namespace, and forbidden tokens.
% -spec xac_lean_scan_loop(string(), integer(), integer(), integer(), xac_strlist(), xac_strlist(), string(), integer(), list(integer())) -> list(any()).
xac_lean_scan_loop(S, I, N, Thm, ThmNames, Forb, ModName, Expect, Istk) ->
    case (I >= N) of
        true ->
            al_vec([
                Thm,
                lists:reverse(ThmNames),
                lists:reverse(Forb),
                case (al_len(ModName) =:= 0) of
                    true -> "AlienExtracted";
                    false -> ModName
                end
            ]);
        false ->
            C = al_at(S, I),
            case ((C =:= 45) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 45)) of
                true -> xac_lean_scan_loop(
                    S,
                    xac_lean_skip_line_comment(S, al_wrap((I + 2)), N),
                    N,
                    Thm,
                    ThmNames,
                    Forb,
                    ModName,
                    Expect,
                    Istk
                );
                false -> case ((C =:= 47) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 45)) of
                    true -> xac_lean_scan_loop(
                        S,
                        xac_lean_skip_block_comment(S, al_wrap((I + 2)), N, 1),
                        N,
                        Thm,
                        ThmNames,
                        Forb,
                        ModName,
                        Expect,
                        Istk
                    );
                    false -> case ((C =:= 194) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 171)) of
                        true -> xac_lean_scan_loop(S, al_wrap((I + 2)), N, Thm, ThmNames, Forb, ModName, Expect, Istk);
                        false -> case ((C =:= 194) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 187)) of
                            true -> xac_lean_scan_loop(S, al_wrap((I + 2)), N, Thm, ThmNames, Forb, ModName, 0, Istk);
                            false -> case ((C =:= 123) andalso (not (Istk =:= nil orelse Istk =:= []))) of
                                true -> xac_lean_scan_loop(
                                    S,
                                    al_wrap((I + 1)),
                                    N,
                                    Thm,
                                    ThmNames,
                                    Forb,
                                    ModName,
                                    0,
                                    al_cons(al_wrap((al_car(Istk) + 1)), al_cdr(Istk))
                                );
                                false -> case ((C =:= 125) andalso (not (Istk =:= nil orelse Istk =:= []))) of
                                    true -> case (al_car(Istk) =:= 0) of
                                        true ->
                                            Ir = xac_lean_skip_interp_str(S, al_wrap((I + 1)), N),
                                            case al_truthy(al_car(Ir)) of
                                                true -> xac_lean_scan_loop(S, al_cdr(Ir), N, Thm, ThmNames, Forb, ModName, 0, Istk);
                                                false -> xac_lean_scan_loop(S, al_cdr(Ir), N, Thm, ThmNames, Forb, ModName, 0, al_cdr(Istk))
                                            end;
                                        false ->
                                            xac_lean_scan_loop(
                                                S,
                                                al_wrap((I + 1)),
                                                N,
                                                Thm,
                                                ThmNames,
                                                Forb,
                                                ModName,
                                                0,
                                                al_cons(al_wrap((al_car(Istk) - 1)), al_cdr(Istk))
                                            )
                                    end;
                                    false -> case ((C =:= 33) andalso
                                        (al_wrap((I + 1)) < N) andalso
                                        (al_at(S, al_wrap((I + 1))) =:= 34) andalso
                                        (I > 0) andalso
                                        al_truthy(xac_lean_ident_char_p(al_at(S, al_wrap((I - 1)))))) of
                                        true -> Ir_1 = xac_lean_skip_interp_str(S, al_wrap((I + 2)), N),
                                        case al_truthy(al_car(Ir_1)) of
                                            true -> xac_lean_scan_loop(S, al_cdr(Ir_1), N, Thm, ThmNames, Forb, ModName, 0, al_cons(0, Istk));
                                            false -> xac_lean_scan_loop(S, al_cdr(Ir_1), N, Thm, ThmNames, Forb, ModName, 0, Istk)
                                        end;
                                        false -> case ((C =:= 114) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 35)) of
                                            true -> Hr = xac_lean_count_hashes(S, al_wrap((I + 1)), N, 0),
                                            Hashes = al_car(Hr),
                                            Qpos = al_cdr(Hr),
                                            case ((Hashes > 0) andalso (Qpos < N) andalso (al_at(S, Qpos) =:= 34)) of
                                                true ->
                                                    xac_lean_scan_loop(
                                                        S,
                                                        xac_lean_skip_raw_str(S, al_wrap((Qpos + 1)), N, Hashes),
                                                        N,
                                                        Thm,
                                                        ThmNames,
                                                        Forb,
                                                        ModName,
                                                        0,
                                                        Istk
                                                    );
                                                false ->
                                                    End = xac_lean_scan_ident_end(S, al_wrap((I + 1)), N),
                                                    Tok = al_sub(S, I, End),
                                                    Nforb = case al_truthy(xac_lean_forbidden_tok_p(Tok)) of
                                                        true -> al_cons(Tok, Forb);
                                                        false -> Forb
                                                    end,
                                                    case (Expect =:= 1) of
                                                        true -> xac_lean_scan_loop(S, End, N, (Thm + 1), al_cons(Tok, ThmNames), Nforb, ModName, 0, Istk);
                                                        false -> case (Expect =:= 2) of
                                                            true -> Mn = case (al_len(ModName) =:= 0) of
                                                                true -> Tok;
                                                                false -> ModName
                                                            end,
                                                            xac_lean_scan_loop(S, End, N, Thm, ThmNames, Nforb, Mn, 0, Istk);
                                                            false -> xac_lean_scan_loop(S, End, N, Thm, ThmNames, Nforb, ModName, 0, Istk)
                                                        end
                                                    end
                                            end;
                                            false -> case (C =:= 34) of
                                                true -> xac_lean_scan_loop(
                                                    S,
                                                    xac_lean_skip_str(S, al_wrap((I + 1)), N),
                                                    N,
                                                    Thm,
                                                    ThmNames,
                                                    Forb,
                                                    ModName,
                                                    0,
                                                    Istk
                                                );
                                                false -> case (C =:= 39) of
                                                    true -> xac_lean_scan_loop(
                                                        S,
                                                        xac_lean_skip_char(S, al_wrap((I + 1)), N),
                                                        N,
                                                        Thm,
                                                        ThmNames,
                                                        Forb,
                                                        ModName,
                                                        0,
                                                        Istk
                                                    );
                                                    false -> case al_truthy(xac_lean_ident_start_p(C)) of
                                                        true -> End_1 = xac_lean_scan_ident_end(S, al_wrap((I + 1)), N),
                                                        Tok_1 = al_sub(S, I, End_1),
                                                        Nforb_1 = case al_truthy(xac_lean_forbidden_tok_p(Tok_1)) of
                                                            true -> al_cons(Tok_1, Forb);
                                                            false -> Forb
                                                        end,
                                                        case (Expect =:= 1) of
                                                            true -> xac_lean_scan_loop(S, End_1, N, (Thm + 1), al_cons(Tok_1, ThmNames), Nforb_1, ModName, 0, Istk);
                                                            false -> case (Expect =:= 2) of
                                                                true -> Mn_1 = case (al_len(ModName) =:= 0) of
                                                                    true -> Tok_1;
                                                                    false -> ModName
                                                                end,
                                                                xac_lean_scan_loop(S, End_1, N, Thm, ThmNames, Nforb_1, Mn_1, 0, Istk);
                                                                false -> case (Tok_1 =:= "private") of
                                                                    true -> xac_lean_scan_loop(S, End_1, N, Thm, ThmNames, Nforb_1, ModName, 3, Istk);
                                                                    false -> case (Tok_1 =:= "theorem") of
                                                                        true -> xac_lean_scan_loop(
                                                                            S,
                                                                            End_1,
                                                                            N,
                                                                            Thm,
                                                                            ThmNames,
                                                                            Nforb_1,
                                                                            ModName,
                                                                            case (Expect =:= 3) of
                                                                                true -> 0;
                                                                                false -> 1
                                                                            end,
                                                                            Istk
                                                                        );
                                                                        false -> case (Tok_1 =:= "namespace") of
                                                                            true -> xac_lean_scan_loop(S, End_1, N, Thm, ThmNames, Nforb_1, ModName, 2, Istk);
                                                                            false -> xac_lean_scan_loop(S, End_1, N, Thm, ThmNames, Nforb_1, ModName, 0, Istk)
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end;
                                                        false -> case al_truthy(xac_ws_byte_p(C)) of
                                                            true -> xac_lean_scan_loop(S, al_wrap((I + 1)), N, Thm, ThmNames, Forb, ModName, Expect, Istk);
                                                            false -> xac_lean_scan_loop(S, al_wrap((I + 1)), N, Thm, ThmNames, Forb, ModName, 0, Istk)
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

%% A `<fn>_spec` theorem name: the extracted proof of a declared user contract. Such a theorem is never a
%% synthetic helper, whatever namespace its function lives in.
% -spec xac_spec_suffix_p(string()) -> boolean().
xac_spec_suffix_p(Tname) ->
    case (al_len(Tname) >= 6) of true -> xac_str_ends_with_p(Tname, "_spec"); false -> nil end.

%% Identify built-in extracted Lean 4 prelude helper theorems, and the synthetic Wave-T9C `__xat_*`
%% monomorphized trait helpers, excluded from user theorem counts. A `*_spec` theorem is excluded from that
%% exclusion: `__xat_impl_<trait>_<ty>_<method>_spec` proves a contract the user declared on a trait impl
%% method, so dropping it would let the proof-count gate pass a program whose contract was never proved.
% -spec xac_prelude_thm_p(string()) -> boolean().
xac_prelude_thm_p(Tname) ->
    case (Tname =:= "aTruth_aBool") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Tname =:= "aTruth_if_true_nil") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xac_str_starts_with_p(Tname, "__xal_vlen_") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case case al_truthy(xac_str_starts_with_p(Tname, "__xat_")) of
                                true ->
                                    (not al_truthy(xac_spec_suffix_p(Tname)));
                                false -> nil
                            end of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Tname =:= "aMapGetList_remove_ne") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Tname =:= "aMapGetOrList_remove_ne") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Tname =:= "aMapAnyDataTagCmp_sym") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Tname =:= "aMapAnyDataTagCmp_str") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Tname =:= "aMapAnyDataTagCmp_nil") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Tname =:= "aMapHasList_put_eq") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Tname =:= "aMapHasList_put_ne") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Tname =:= "aMapHasList_remove_eq") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Tname =:= "aMapHasList_remove_ne") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Tname =:= "aI64VecLenTyped_set") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Tname =:= "aI32VecLenTyped_set") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Tname =:= "aU8VecLenTyped_set") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Tname =:= "aF32VecLenTyped_set") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Tname =:= "aF32VecLenTyped_scale") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case xac_str_starts_with_p(Tname, "__xal_inv_") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case xac_prelude_t18_a_p(Tname) of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case xac_prelude_t18_b_p(Tname) of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            xac_prelude_t21c_p(Tname)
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

%% Identify the Wave-T21C Lean 4 prelude length lemmas of the vector append/push/sub/take/drop/tail builtins,
%% emitted into every extraction and so excluded from user theorem counts.
% local
% -spec xac_prelude_t21c_p(string()) -> boolean().
xac_prelude_t21c_p(Tname) ->
    ((Tname =:= "aVecAppend_vec_len") orelse
        (Tname =:= "aVecAppend_i64_len") orelse
        (Tname =:= "aVecAppend_i32_len") orelse
        (Tname =:= "aVecAppend_u8_len") orelse
        (Tname =:= "aVecPush_vec_len") orelse
        (Tname =:= "aVecPush_i64_len") orelse
        (Tname =:= "aVecPush_i32_len") orelse
        (Tname =:= "aVecPush_u8_len") orelse
        (Tname =:= "aVecSub_vec_len") orelse
        (Tname =:= "aVecSub_i64_len") orelse
        (Tname =:= "aVecAppendChecked_length") orelse
        (Tname =:= "aVecPushChecked_length") orelse
        (Tname =:= "aVecPushIntChecked_length") orelse
        (Tname =:= "aVecSubChecked_length") orelse
        (Tname =:= "aVecTakeChecked_length") orelse
        (Tname =:= "aVecDropChecked_length") orelse
        (Tname =:= "aVecTailChecked_length")).

%% Identify Wave-T18D Lean 4 prelude helper theorems (first half) excluded from user theorem counts.
% local
% -spec xac_prelude_t18_a_p(string()) -> boolean().
xac_prelude_t18_a_p(Tname) ->
    ((Tname =:= "aAllElems_getElemOpt") orelse
        (Tname =:= "aAllElems_mono") orelse
        (Tname =:= "aAllElems_set") orelse
        (Tname =:= "aAllList_append") orelse
        (Tname =:= "aAllList_car") orelse
        (Tname =:= "aAllList_cdr") orelse
        (Tname =:= "aAllList_cons") orelse
        (Tname =:= "aAllList_headOr") orelse
        (Tname =:= "aAllList_mono") orelse
        (Tname =:= "aAllList_nth") orelse
        (Tname =:= "aAllList_nthNat") orelse
        (Tname =:= "aAllList_revAcc") orelse
        (Tname =:= "aAllList_reverse") orelse
        (Tname =:= "aAllMapPairs_getList") orelse
        (Tname =:= "aAllMapPairs_getOrList") orelse
        (Tname =:= "aAllMapPairs_mono") orelse
        (Tname =:= "aAllMapPairs_remove") orelse
        (Tname =:= "aAllMapVals_del_isSym") orelse
        (Tname =:= "aAllMapVals_del_str") orelse
        (Tname =:= "aAllMapVals_del_sym") orelse
        (Tname =:= "aAllMapVals_getOr_isSym") orelse
        (Tname =:= "aAllMapVals_getOr_str") orelse
        (Tname =:= "aAllMapVals_getOr_sym") orelse
        (Tname =:= "aAllMapVals_get_isSym") orelse
        (Tname =:= "aAllMapVals_get_str") orelse
        (Tname =:= "aAllMapVals_get_sym") orelse
        (Tname =:= "aAllMapVals_mono") orelse
        (Tname =:= "aAllMapVals_put_isSym") orelse
        (Tname =:= "aAllMapVals_put_str") orelse
        (Tname =:= "aAllMapVals_put_sym") orelse
        (Tname =:= "aAllVec_getOr") orelse
        (Tname =:= "aAllVec_mono") orelse
        (Tname =:= "aAllVec_ref") orelse
        (Tname =:= "aAllVec_set") orelse
        (Tname =:= "aFix61Pred_in61")).

%% Identify Wave-T18D Lean 4 prelude helper theorems (second half) excluded from user theorem counts.
% local
% -spec xac_prelude_t18_b_p(string()) -> boolean().
xac_prelude_t18_b_p(Tname) ->
    ((Tname =:= "aFix61Pred_noErr") orelse
        (Tname =:= "aFix61Pred_unbox") orelse
        (Tname =:= "aIntPred_noErr") orelse
        (Tname =:= "aIntPred_unbox") orelse
        (Tname =:= "aIsMap_del_sym") orelse
        (Tname =:= "aIsMap_put_sym") orelse
        (Tname =:= "aKeyEq_sym_disjoint") orelse
        (Tname =:= "aKeyEq_sym_iff") orelse
        (Tname =:= "aLenAcc_shift") orelse
        (Tname =:= "aMapGetOrList_of_has") orelse
        (Tname =:= "aMapGetOrList_of_not_has") orelse
        (Tname =:= "aMapGetOr_sym_of_has") orelse
        (Tname =:= "aMapGetOr_sym_of_not_has") orelse
        (Tname =:= "aMapGet_del_sym_ne") orelse
        (Tname =:= "aMapGet_put_sym_ne") orelse
        (Tname =:= "aMapGet_put_sym_same") orelse
        (Tname =:= "aMapHasB_del_sym_ne") orelse
        (Tname =:= "aMapHasB_del_sym_same") orelse
        (Tname =:= "aMapHasB_put_sym_ne") orelse
        (Tname =:= "aMapHasB_put_sym_same") orelse
        (Tname =:= "aMapHasList_remove_imp") orelse
        (Tname =:= "aMapHasList_remove_sym_self") orelse
        (Tname =:= "aMapLenN_del_sym") orelse
        (Tname =:= "aMapLenN_put_sym") orelse
        (Tname =:= "aMapNoDupList_remove") orelse
        (Tname =:= "aMapNoDup_del_sym") orelse
        (Tname =:= "aMapNoDup_put_sym") orelse
        (Tname =:= "aMapPutChecked_eq") orelse
        (Tname =:= "aMapRemoveList_len_not_has") orelse
        (Tname =:= "aMapRemoveList_len_sym_has") orelse
        (Tname =:= "aStrPred_noErr") orelse
        (Tname =:= "aStrPred_unbox") orelse
        (Tname =:= "aSymPred_noErr") orelse
        (Tname =:= "aSymPred_val") orelse
        (Tname =:= "aVecLen_set_vec") orelse
        (Tname =:= "aVecSetChecked_eq")).

%% Identify non-prelude extracted Lean 4 contract specification theorems ending in '_spec'.
% -spec xac_spec_thm_p(string()) -> boolean().
xac_spec_thm_p(Tname) ->
    case al_truthy(xac_spec_suffix_p(Tname)) of
        true ->
            (not al_truthy(xac_prelude_thm_p(Tname)));
        false -> nil
    end.

%% Count extracted user *_spec contract theorems in a scanned Lean 4 file.
% -spec xac_count_spec_thms(xac_strlist(), integer()) -> integer().
xac_count_spec_thms(ThmNames, Acc) ->
    xac_list_count_p(ThmNames, fun xac_spec_thm_p/1, Acc).

%% Count non-prelude theorems in a scanned Lean 4 file.
% -spec xac_count_user_thms(xac_strlist(), integer()) -> integer().
xac_count_user_thms(ThmNames, Acc) ->
    xac_list_count_p(ThmNames, fun(Nm) -> (not al_truthy(xac_prelude_thm_p(Nm))) end, Acc).

%% Count extracted law_* theorems in a scanned Lean 4 file.
% -spec xac_count_law_thms(xac_strlist(), integer()) -> integer().
xac_count_law_thms(ThmNames, Acc) ->
    xac_list_count_p(ThmNames, fun(Nm) -> xac_str_starts_with_p(Nm, "law_") end, Acc).

%% Count theorems that are contract specs or laws, each ONCE (F4): a law named `foo-spec` (theorem `law_foo_spec`)
%% must not satisfy both counts and so mask a contract whose spec theorem the extractor dropped.
% -spec xac_count_spec_or_law_thms(xac_strlist(), integer()) -> integer().
xac_count_spec_or_law_thms(ThmNames, Acc) ->
    xac_list_count_p(
        ThmNames,
        fun(Nm) -> case xac_spec_thm_p(Nm) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xac_str_starts_with_p(Nm, "law_")
            end end,
        Acc
    ).

%% Scan a Lean 4 source buffer inside a fresh arena and return theorem list, forbidden tokens, and namespace.
% -spec xac_lean_scan_tokens(any()) -> list(any()).
xac_lean_scan_tokens(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> al_vec([0, nil, nil, "AlienExtracted"]);
        false ->
            % with-arena
            xac_lean_scan_loop(S, 0, al_len(S), 0, nil, nil, "", 0, nil)
    end.

%% Generate '#print axioms <mod>.<thm>' lines for every theorem to be checked by the Lean 4 kernel.
% -spec xac_build_print_axioms_loop(string(), xac_strlist(), xac_strlist()) -> string().
xac_build_print_axioms_loop(ModName, ThmNames, Acc) ->
    case (ThmNames =:= nil orelse ThmNames =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xac_build_print_axioms_loop(
                ModName,
                al_cdr(ThmNames),
                al_cons(("#print axioms " ++ ModName ++ "." ++ al_car(ThmNames) ++ "\n"), Acc)
            )
    end.

%% Whitelist the three standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound).
% -spec xac_allowed_axiom_p(string()) -> boolean().
xac_allowed_axiom_p(Ax) ->
    ((Ax =:= "propext") orelse (Ax =:= "Classical.choice") orelse (Ax =:= "Quot.sound")).

%% Advance past LF, CR, or CRLF at nl to the start index of the following line.
% local
% -spec xac_next_line_pos(string(), integer(), integer()) -> integer().
xac_next_line_pos(S, Nl, N) ->
    case (Nl >= N) of
        true -> N;
        false -> case ((al_at(S, Nl) =:= 13) andalso
            (al_wrap((Nl + 1)) < N) andalso
            (al_at(S, al_wrap((Nl + 1))) =:= 10)) of
            true -> al_wrap((Nl + 2));
            false -> al_wrap((Nl + 1))
        end
    end.

%% Verify every byte in a reported Lean theorem name is printable non-whitespace without brackets or double quotes.
% local
% -spec xac_axiom_thm_name_ok_loop(string(), integer(), integer()) -> boolean().
xac_axiom_thm_name_ok_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            case ((C =< 32) orelse (C =:= 127) orelse (C =:= 91) orelse (C =:= 93) orelse (C =:= 34)) of
                true -> nil;
                false -> xac_axiom_thm_name_ok_loop(S, al_wrap((I + 1)), N)
            end
    end.

%% Check whether a continuation line starts with horizontal whitespace and holds non-whitespace content.
% local
% -spec xac_axiom_cont_line_p(string()) -> boolean().
xac_axiom_cont_line_p(Line) ->
    ((al_len(Line) > 0) andalso
        ((al_at(Line, 0) =:= 32) orelse (al_at(Line, 0) =:= 9)) andalso
        (al_len(xac_trim(Line)) > 0)).

%% Join bounded indented continuation lines from the opening '[' tail through the closing ']', failing closed on malformed wraps.
% local
% -spec xac_collect_axiom_body(string(), string(), integer(), integer(), integer(), string(), xac_strlist()) -> xac_result(any()).
xac_collect_axiom_body(Text, Seg, Pos, N, ContRem, Tname, Acc) ->
    NestedLb = xac_str_find_from(Seg, "[", 0),
    Rb = xac_str_find_from(Seg, "]", 0),
    case (NestedLb >= 0) of
        true -> al_cons(nil, ("malformed Lean axiom report: nested '[' in " ++ Tname));
        false -> case (Rb >= 0) of
            true -> case (not (al_wrap((Rb + 1)) =:= al_len(Seg))) of
                true -> al_cons(nil, ("malformed Lean axiom report: trailing text after ']' in " ++ Tname));
                false ->
                    Body = bytes_concat(lists:reverse(al_cons(al_sub(Seg, 0, Rb), Acc))),
                    [true | al_cons(Body, Pos)]
            end;
            false -> case (ContRem =< 0) of
                true -> al_cons(nil, ("malformed Lean axiom report: too many continuation lines in " ++ Tname));
                false -> case (Pos >= N) of
                    true -> al_cons(nil, ("malformed Lean axiom report: unclosed '[' in " ++ Tname));
                    false -> Nl2 = xac_find_nl(Text, Pos, N),
                    Cln = al_sub(Text, Pos, Nl2),
                    Nxt2 = xac_next_line_pos(Text, Nl2, N),
                    case (not al_truthy(xac_axiom_cont_line_p(Cln))) of
                        true -> al_cons(nil, ("malformed Lean axiom report: unclosed '[' in " ++ Tname));
                        false ->
                            xac_collect_axiom_body(
                                Text,
                                Cln,
                                Nxt2,
                                N,
                                al_wrap((ContRem - 1)),
                                Tname,
                                ["\n" | al_cons(Seg, Acc)]
                            )
                    end
                end
            end
        end
    end.

%% Check whether a trimmed axiom token contains embedded ASCII whitespace (e.g. a missing comma).
% local
% -spec xac_has_ws_loop(string(), integer(), integer()) -> boolean().
xac_has_ws_loop(S, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xac_ws_byte_p(al_at(S, I))) of
            true -> true;
            false -> xac_has_ws_loop(S, al_wrap((I + 1)), N)
        end
    end.

%% Parse and validate a non-empty comma-separated Lean 4 axiom list against the allowed axiom whitelist.
% -spec xac_split_check_axioms_loop(string(), integer(), integer(), boolean()) -> any().
xac_split_check_axioms_loop(S, I, N, AccOk) ->
    case (I > N) of
        true -> AccOk;
        false ->
            Comma = xac_str_find_from(S, ",", I),
            End = case (Comma < 0) of
                true -> N;
                false -> Comma
            end,
            Item = xac_trim(al_sub(S, I, End)),
            Nxt = case (Comma < 0) of
                true -> al_wrap((N + 1));
                false -> al_wrap((Comma + 1))
            end,
            case (al_len(Item) =:= 0) of
                true -> al_cons(nil, "");
                false -> case al_truthy(xac_has_ws_loop(Item, 0, al_len(Item))) of
                    true -> al_cons(nil, " ");
                    false -> case al_truthy(xac_allowed_axiom_p(Item)) of
                        true -> xac_split_check_axioms_loop(S, Nxt, N, true);
                        false -> al_cons(nil, Item)
                    end
                end
            end
    end.

%% Extract the column-0 single-quoted theorem name ending at pos from a Lean 4 '#print axioms' output line.
% -spec xac_extract_quoted_thm(string(), integer()) -> any().
xac_extract_quoted_thm(Line, Pos) ->
    case ((Pos =< 1) orelse
        (Pos >= al_len(Line)) orelse
        (not (al_at(Line, 0) =:= 39)) orelse
        (not (al_at(Line, Pos) =:= 39))) of
        true -> nil;
        false ->
            Tname = al_sub(Line, 1, Pos),
            case al_truthy(xac_axiom_thm_name_ok_loop(Tname, 0, al_len(Tname))) of
                true -> Tname;
                false -> nil
            end
    end.

%% Parse all '#print axioms' lines (including bounded multi-line wrapped lists) from Lean 4 output, rejecting malformed reports or forbidden axioms.
% -spec xac_scan_axiom_lines(string(), integer(), integer(), xac_strset()) -> xac_result(any()).
xac_scan_axiom_lines(Text, I, N, Reported) ->
    case (I >= N) of
        true -> al_cons(true, Reported);
        false ->
            Nl = xac_find_nl(Text, I, N),
            Line = al_sub(Text, I, Nl),
            Nxt = xac_next_line_pos(Text, Nl, N),
            DepPos = xac_str_find_from(Line, "' depends on axioms: [", 0),
            NoaxPos = xac_str_find_from(Line, "' does not depend on any axioms", 0),
            case (al_len(xac_trim(Line)) =:= 0) of
                true -> xac_scan_axiom_lines(Text, Nxt, N, Reported);
                false -> case (DepPos >= 0) of
                    true -> Tname = xac_extract_quoted_thm(Line, DepPos),
                    case (Tname =:= nil orelse Tname =:= []) of
                        true -> al_cons(nil, ("malformed Lean axiom report: " ++ Line));
                        false ->
                            xac_let_ok(
                                (collected(
                                    xac_collect_axiom_body(
                                        Text,
                                        al_sub(Line, al_wrap((DepPos + 22)), al_len(Line)),
                                        Nxt,
                                        N,
                                        8,
                                        Tname,
                                        nil
                                    )
                                ))(),
                                begin
                                    AxBody = al_car(collected),
                                    NextI = al_cdr(collected),
                                    Chk = xac_split_check_axioms_loop(AxBody, 0, al_len(AxBody), nil),
                                    case (not (Chk =:= true)) of
                                        true ->
                                            case ((is_list(Chk) andalso Chk =/= []) andalso (al_len(al_cdr(Chk)) =:= 0)) of
                                                true -> al_cons(nil, ("malformed Lean axiom report: empty axiom entry in " ++ Tname));
                                                false -> case ((is_list(Chk) andalso Chk =/= []) andalso (al_cdr(Chk) =:= " ")) of
                                                    true -> al_cons(nil, ("malformed Lean axiom report: missing comma in " ++ Tname));
                                                    false -> al_cons(nil, ("forbidden Lean axiom in " ++ Tname ++ ": " ++ case (is_list(Chk) andalso Chk =/= []) of
                                    true -> al_cdr(Chk);
                                    false -> AxBody
                                end))
                                                end
                                            end;
                                        false -> xac_scan_axiom_lines(Text, NextI, N, al_put(Reported, Tname, true))
                                    end
                                end
                            )
                    end;
                    false -> case (NoaxPos >= 0) of
                        true -> Tname_1 = xac_extract_quoted_thm(Line, NoaxPos),
                        case ((Tname_1 =:= nil orelse Tname_1 =:= []) orelse
                            (not (al_wrap((NoaxPos + 31)) =:= al_len(Line)))) of
                            true -> al_cons(nil, ("malformed Lean axiom report: " ++ Line));
                            false -> xac_scan_axiom_lines(Text, Nxt, N, al_put(Reported, Tname_1, true))
                        end;
                        false -> al_cons(nil, ("malformed Lean axiom report: " ++ Line))
                    end
                end
            end
    end.

%% Verify that every expected theorem in mod-name appeared in Lean 4's '#print axioms' output.
% -spec xac_check_all_thms_reported(string(), xac_strlist(), xac_strset()) -> xac_result(any()).
xac_check_all_thms_reported(ModName, ThmNames, Reported) ->
    case (ThmNames =:= nil orelse ThmNames =:= []) of
        true -> [true];
        false ->
            Full = (ModName ++ "." ++ al_car(ThmNames)),
            case maps:is_key(Full, Reported) of
                true -> xac_check_all_thms_reported(ModName, al_cdr(ThmNames), Reported);
                false -> al_cons(nil, ("missing Lean #print axioms verification for " ++ Full))
            end
    end.

%% Confirm Lean 4 reported axioms for every theorem and depended only on whitelisted kernel axioms.
% -spec xac_verify_axioms_output(string(), string(), xac_strlist()) -> xac_result(any()).
xac_verify_axioms_output(FullK, ModName, ThmNames) ->
    xac_let_ok(
        (reported(xac_scan_axiom_lines(FullK, 0, al_len(FullK), #{})))(),
        xac_check_all_thms_reported(ModName, ThmNames, reported)
    ).

%% Kernel-check alien_opt_rules.lean and the emitted AlienOptCert Lean certificate with zero sorry/warnings/forbidden axioms.
% !caps: (!fs-ro !exec !try)
% -spec xac_verify_opt_cert(string(), string(), string(), integer()) -> xac_result(any()).
xac_verify_opt_cert(LeanExe, OptDir, SelfDir, ExpectedRw) ->
    CertPath = xac_path_join(OptDir, "opt_cert.lean"),
    case (not al_truthy(xac_regular_file_p(CertPath))) of
        true -> al_cons(nil, "alien-opt did not emit Lean proof certificate");
        false ->
            CertTxt = read_file(CertPath),
            Toks = xac_lean_scan_tokens(CertTxt),
            ThmNames = al_at(Toks, 1),
            ThmCnt = xac_proper_list_len_loop(ThmNames, 0),
            SoundCnt = xac_count_opt_sound_thms(ThmNames, 0),
            Forb = al_at(Toks, 2),
            ModName = al_at(Toks, 3),
            case (not (Forb =:= nil orelse Forb =:= [])) of
                true -> al_cons(nil, ("alien-opt Lean certificate contains forbidden token (" ++ al_car(Forb) ++ ")"));
                false -> case (not (ModName =:= "AlienOptCert")) of
                    true -> al_cons(nil, ("alien-opt Lean certificate has unexpected namespace: " ++ ModName));
                    false -> case ((not al_truthy(xac_str_list_contains_p(ThmNames, "opt_cert_laws_certified"))) orelse
                        (not al_truthy(xac_str_list_contains_p(ThmNames, "opt_cert_steps_certified")))) of
                        true -> al_cons(nil, "alien-opt Lean certificate missing opt_cert_laws_certified / opt_cert_steps_certified");
                        false -> case ((ThmCnt < (2 + ExpectedRw)) orelse (SoundCnt < ExpectedRw)) of
                            true -> al_cons(nil, ("alien-opt Lean certificate incomplete: opt_theorems=" ++ al_str(ThmCnt) ++ " (opt_*_sound=" ++ al_str(SoundCnt) ++ "), required >= " ++ al_str((2 + ExpectedRw)) ++ " for rewritten=" ++ al_str(ExpectedRw)));
                            false -> RulesPath = xac_resolve_opt_rules_lean(SelfDir),
                            case (RulesPath =:= nil orelse RulesPath =:= []) of
                                true -> al_cons(nil, "bench/verify/alien_opt_rules.lean not found (required for --verify --opt)");
                                false ->
                                    RulesToks = xac_lean_scan_tokens(read_file(RulesPath)),
                                    RulesThms = al_at(RulesToks, 1),
                                    RulesForb = al_at(RulesToks, 2),
                                    RulesMod = al_at(RulesToks, 3),
                                    case (not (RulesForb =:= nil orelse RulesForb =:= [])) of
                                        true -> al_cons(nil, ("alien_opt_rules.lean contains forbidden token (" ++ al_car(RulesForb) ++ ")"));
                                        false -> case ((not (RulesMod =:= "AlienOptRules")) orelse (RulesThms =:= nil orelse RulesThms =:= [])) of
                                            true -> al_cons(nil, ("alien_opt_rules.lean missing AlienOptRules theorems (mod=" ++ RulesMod ++ ")"));
                                            false -> RulesDir = xac_dirname(RulesPath),
                                            OleanPath = xac_path_join(OptDir, "alien_opt_rules.olean"),
                                            ExR = sys_exec([LeanExe, "-R", RulesDir, "-o", OleanPath, RulesPath], ""),
                                            RcR = al_nth(0, ExR),
                                            OutR = al_nth(1, ExR),
                                            ErrR = al_nth(2, ExR),
                                            FullR = (OutR ++ "\n" ++ ErrR),
                                            BtSorry = ("uses " ++ bytes_byte(96) ++ "sorry" ++ bytes_byte(96)),
                                            case ((not (RcR =:= 0)) orelse (not al_truthy(xac_regular_file_p(OleanPath)))) of
                                                true -> al_cons(nil, xac_pick_lean_err_msg(OutR, ErrR, "Lean 4 compilation of alien_opt_rules.lean failed"));
                                                false -> case (al_truthy(xac_str_contains_p(FullR, "sorryAx")) orelse
                                                    al_truthy(xac_str_contains_p(FullR, "uses 'sorry'")) orelse
                                                    al_truthy(xac_str_contains_p(FullR, BtSorry))) of
                                                    true -> al_cons(nil, "alien_opt_rules.lean output references sorryAx/sorry");
                                                    false -> case al_truthy(xac_has_lean_warning_p(FullR)) of
                                                        true -> al_cons(nil, xac_pick_lean_err_msg(OutR, ErrR, "alien_opt_rules.lean emitted a Lean 4 warning"));
                                                        false -> xac_let_ok_with(
                                                            e(al_cons(nil, ("alien_opt_rules.lean axiom check failed: " ++ e))),
                                                            (a__rules(xac_verify_axioms_output(FullR, RulesMod, RulesThms)))(),
                                                            begin
                                                                ExC = sys_exec(["/usr/bin/env", ("LEAN_PATH=" ++ OptDir), LeanExe, CertPath], ""),
                                                                RcC = al_nth(0, ExC),
                                                                OutC = al_nth(1, ExC),
                                                                ErrC = al_nth(2, ExC),
                                                                FullC = (OutC ++ "\n" ++ ErrC),
                                                                case (not (RcC =:= 0)) of
                                                                    true -> al_cons(nil, xac_pick_lean_err_msg(OutC, ErrC, "Lean 4 kernel verification of alien-opt certificate failed"));
                                                                    false -> case (al_truthy(xac_str_contains_p(FullC, "sorryAx")) orelse
                                                                        al_truthy(xac_str_contains_p(FullC, "uses 'sorry'")) orelse
                                                                        al_truthy(xac_str_contains_p(FullC, BtSorry))) of
                                                                        true -> al_cons(nil, "alien-opt Lean certificate output references sorryAx/sorry");
                                                                        false -> case al_truthy(xac_has_lean_warning_p(FullC)) of
                                                                            true -> al_cons(nil, xac_pick_lean_err_msg(OutC, ErrC, "alien-opt Lean certificate emitted a Lean 4 warning"));
                                                                            false -> xac_let_ok_with(
                                                                                e(al_cons(nil, ("alien-opt certificate axiom check failed: " ++ e))),
                                                                                (a__ax(xac_verify_axioms_output(FullC, ModName, ThmNames)))(),
                                                                                al_cons(true, ThmCnt)
                                                                            )
                                                                        end
                                                                    end
                                                                end
                                                            end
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
    end.

%% Fingerprint the verified source with SHA-256 and print the --verify success report in JSON or text format.
% !caps: (!io !fs !exec)
% -spec xac_emit_verify_ok(xac_opts(), string(), string(), integer(), integer(), integer(), integer(), integer()) -> integer().
xac_emit_verify_ok(Opts, Path, Source, Contracts, Theorems, OptThms, LeanLines, T0) ->
    HashLine = xac_macro_digest(read_file(Source)),
    Ms = xac_format_ms((sys_time_ns() - T0)),
    case (al_len(HashLine) < 64) of
        true -> xac_err_opts(Opts, "verify", "could not fingerprint checked source", 1, T0);
        false ->
            Digest = al_sub(HashLine, 0, 64),
            case al_truthy(maps:get("json", Opts, nil)) of
                true ->
                    print(
                        bytes_concat(
                            [
                                "{\"ok\":true,\"stage\":\"verify\",\"file\":",
                                xac_json_str(Path),
                                ",\"source_sha256\":",
                                xac_json_str(Digest),
                                ",\"optimized_contracts_checked\":",
                                case al_truthy(maps:get("opt", Opts, nil)) of
                                    true -> "true";
                                    false -> "false"
                                end,
                                ",\"pure\":true,\"caps\":\"none\",\"lean_exit\":0,\"contracts\":",
                                al_str(Contracts),
                                ",\"theorems\":",
                                al_str(Theorems),
                                case (OptThms > 0) of
                                    true -> (",\"opt_theorems\":" ++ al_str(OptThms));
                                    false -> ""
                                end,
                                ",\"sorry\":0,\"lean_lines\":",
                                al_str(LeanLines),
                                ",\"ms\":",
                                Ms,
                                "}"
                            ]
                        )
                    );
                false ->
                    print(
                        ("[VERIFIED] " ++ Path ++ " (SHA-256 " ++ Digest ++ ")" ++ ": pure --caps none OK, Lean 4 kernel exit=0" ++ ", contracts=" ++ al_str(Contracts) ++ ", theorems=" ++ al_str(Theorems) ++ case (OptThms > 0) of
                            true -> (", opt_theorems=" ++ al_str(OptThms));
                            false -> ""
                        end ++ ", sorry=0 (" ++ al_str(LeanLines) ++ " lines) in " ++ Ms ++ " ms")
                    )
            end,
            0
    end.

%% Extract the (module-helper-pruned) source via alien-lean, check forbidden tokens and theorem counts, append #print axioms, and run the Lean 4 kernel.
% !caps: (!io !fs !exec !try)
% -spec xac_verify_lean_kernel(xac_opts(), string(), string(), string(), string(), xac_strset(), integer(), integer(), integer(), integer(), boolean()) -> integer().
xac_verify_lean_kernel(Opts, FileP, LeanBin, LeanExe, WorkSrc, Libs, ContractsCnt, LawsCnt, OptThms, T0, EmitOk) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "verify", e, 1, T0)),
        (lean_dir(xac_mktemp_dir("xa_ver_lean")))(),
        begin
            TmpLean = xac_path_join('lean-dir', "verify.lean"),
            Pr = xac_prune_verify_file(WorkSrc, Libs, 'lean-dir', "lean_input"),
            ExGen = case al_truthy(al_car(Pr)) of
                true -> sys_exec([LeanBin, "--file", al_cdr(Pr), "--out", TmpLean, "--stats"], "");
                false -> [1, "", al_cdr(Pr)]
            end,
            RcGen = al_nth(0, ExGen),
            OutGen = al_nth(1, ExGen),
            ErrGen = al_nth(2, ExGen),
            case ((not (RcGen =:= 0)) orelse (not al_truthy(xac_regular_file_p(TmpLean)))) of
                true ->
                    xac_rm_temp_dir('lean-dir'),
                    xac_err_opts(
                        Opts,
                        "verify",
                        xac_pick_err_msg(OutGen, ErrGen, "alien-lean failed"),
                        case (RcGen =:= 0) of
                            true -> 1;
                            false -> xac_norm_rc(RcGen)
                        end,
                        T0
                    );
                false ->
                    LeanTxt = read_file(TmpLean),
                    Toks = xac_lean_scan_tokens(LeanTxt),
                    ThmNames = al_at(Toks, 1),
                    Theorems = xac_count_user_thms(ThmNames, 0),
                    SpecTheorems = xac_count_spec_thms(ThmNames, 0),
                    LawTheorems = xac_count_law_thms(ThmNames, 0),
                    SpecLawTheorems = xac_count_spec_or_law_thms(ThmNames, 0),
                    Forb = al_at(Toks, 2),
                    ModName = al_at(Toks, 3),
                    LeanLines = xac_count_lines(LeanTxt),
                    case (not (Forb =:= nil orelse Forb =:= [])) of
                        true -> xac_rm_temp_dir('lean-dir'),
                        xac_err_opts(
                            Opts,
                            "verify",
                            ("Lean proof contains forbidden construct (" ++ al_car(Forb) ++ "): sorry/admit/sorryAx/axiom/opaque/unsafe/implemented_by/extern/partial/native_decide are disallowed"),
                            1,
                            T0
                        );
                        false -> case (SpecTheorems < ContractsCnt) of
                            true -> xac_rm_temp_dir('lean-dir'),
                            xac_err_opts(
                                Opts,
                                "verify",
                                ("Lean proof count (" ++ al_str(SpecTheorems) ++ ") < declared contracts (" ++ al_str(ContractsCnt) ++ ")"),
                                1,
                                T0
                            );
                            false -> case (LawTheorems < LawsCnt) of
                                true -> xac_rm_temp_dir('lean-dir'),
                                xac_err_opts(
                                    Opts,
                                    "verify",
                                    ("Lean law proof count (" ++ al_str(LawTheorems) ++ ") < declared laws (" ++ al_str(LawsCnt) ++ ")"),
                                    1,
                                    T0
                                );
                                false -> case (SpecLawTheorems < (ContractsCnt + LawsCnt)) of
                                    true -> xac_rm_temp_dir('lean-dir'),
                                    xac_err_opts(
                                        Opts,
                                        "verify",
                                        ("Lean spec+law proof count (" ++ al_str(SpecLawTheorems) ++ ") < declared contracts + laws (" ++ al_str((ContractsCnt + LawsCnt)) ++ ")"),
                                        1,
                                        T0
                                    );
                                    false -> case (not (ThmNames =:= nil orelse ThmNames =:= [])) of
                                        true ->
                                            AxCmds = xac_build_print_axioms_loop(ModName, ThmNames, nil),
                                            write_file(TmpLean, (LeanTxt ++ "\n" ++ AxCmds));
                                        false -> nil
                                    end,
                                    ExK = sys_exec([LeanExe, TmpLean], ""),
                                    RcK = al_nth(0, ExK),
                                    OutK = al_nth(1, ExK),
                                    ErrK = al_nth(2, ExK),
                                    xac_rm_temp_dir('lean-dir'),
                                    case (not (RcK =:= 0)) of
                                        true ->
                                            xac_err_opts(
                                                Opts,
                                                "verify",
                                                xac_pick_lean_err_msg(OutK, ErrK, "Lean 4 kernel verification failed"),
                                                xac_norm_rc(RcK),
                                                T0
                                            );
                                        false ->
                                            BtSorry = ("uses " ++ bytes_byte(96) ++ "sorry" ++ bytes_byte(96)),
                                            FullK = (OutK ++ "\n" ++ ErrK),
                                            case (al_truthy(xac_str_contains_p(FullK, "sorryAx")) orelse
                                                al_truthy(xac_str_contains_p(FullK, "uses 'sorry'")) orelse
                                                al_truthy(xac_str_contains_p(FullK, BtSorry))) of
                                                true -> xac_err_opts(Opts, "verify", "Lean 4 verification output references sorryAx/sorry", 1, T0);
                                                false -> case al_truthy(xac_has_lean_warning_p(FullK)) of
                                                    true -> xac_err_opts(
                                                        Opts,
                                                        "verify",
                                                        xac_pick_lean_err_msg(OutK, ErrK, "Lean 4 verification emitted a warning"),
                                                        1,
                                                        T0
                                                    );
                                                    false -> xac_let_ok_with(
                                                        e(xac_err_opts(Opts, "verify", e, 1, T0)),
                                                        (a__ax(xac_verify_axioms_output(FullK, ModName, ThmNames)))(),
                                                        case al_truthy(EmitOk) of
                                                            true -> xac_emit_verify_ok(Opts, FileP, WorkSrc, ContractsCnt, Theorems, OptThms, LeanLines, T0);
                                                            false -> 0
                                                        end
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
    ).

%% Project out proof laws, pure-compile with --caps none, and run Lean 4 kernel verification on a snapshot.
% !caps: (!io !fs !exec !try)
% -spec xac_verify_file(xac_opts(), string(), string(), string(), string(), xac_strset(), string(), string(), integer(), integer(), integer(), boolean()) -> integer().
xac_verify_file(Opts, Compiler, LeanBin, LeanExe, Source, Libs, Label, Dir, ContractsCnt, OptThms, T0, EmitOk) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "verify", e, 1, T0)),
        (runtime_source(xac_verify_runtime_source(Source, Dir)))(),
        begin
            TmpBin = xac_path_join(Dir, "verify_bin"),
            OptsPure = maps:remove("manifest", al_put(al_put(Opts, "caps", "none"), "file", al_car('runtime-source'))),
            _ = xac_safe_unlink(TmpBin),
            Ex = xac_run_elf_compile(OptsPure, Compiler, TmpBin),
            Rc = al_car(Ex),
            case ((not (Rc =:= 0)) orelse (not al_truthy(xac_regular_file_p(TmpBin)))) of
                true ->
                    xac_err_opts(
                        Opts,
                        "verify",
                        xac_pick_err_msg(al_car(al_cdr(Ex)), al_nth(2, Ex), "pure compilation failed"),
                        case (Rc =:= 0) of
                            true -> 1;
                            false -> xac_norm_rc(Rc)
                        end,
                        T0
                    );
                false ->
                    xac_verify_lean_kernel(
                        Opts,
                        Label,
                        LeanBin,
                        LeanExe,
                        Source,
                        Libs,
                        ContractsCnt,
                        al_cdr('runtime-source'),
                        OptThms,
                        T0,
                        EmitOk
                    )
            end
        end
    ).

%% Snapshot input source, count contracts, and run --verify (certifying alien-opt + both optimized and original snapshots if --opt).
% !caps: (!io !fs !exec !try)
% -spec xac_verify_snapshot(xac_opts(), string(), string(), string(), string(), string(), xac_strset(), string(), string(), integer()) -> integer().
xac_verify_snapshot(Opts, SelfDir, Compiler, LeanBin, LeanExe, SrcFile, Libs, OrigLabel, Dir, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "verify", e, 1, T0)),
        (src_bytes(xac_try_read_file(SrcFile)))(),
        begin
            Source = xac_path_join(Dir, "source.aln"),
            _ = write_file(Source, 'src-bytes'),
            xac_let_ok_with(
                e(xac_err_opts(Opts, "verify", e, 1, T0)),
                (contracts_cnt(xac_count_contracts_file(Source)))(),
                case al_null(maps:get("opt", Opts, nil)) of
                    true ->
                        xac_verify_file(
                            Opts,
                            Compiler,
                            LeanBin,
                            LeanExe,
                            Source,
                            Libs,
                            OrigLabel,
                            Dir,
                            'contracts-cnt',
                            0,
                            T0,
                            true
                        );
                    false ->
                        xac_let_ok_with(
                            e(xac_err_opts(Opts, "verify", e, 1, T0)),
                            (opt_info(xac_run_opt_for_verify(Opts, SelfDir, Source)))(),
                            begin
                                OptPair = al_at('opt-info', 0),
                                OptRw = al_at('opt-info', 1),
                                xac_let_ok_with(
                                    e(
                                        begin
                                            xac_cleanup_opt_pair(OptPair),
                                            xac_err_opts(Opts, "verify", e, 1, T0)
                                        end
                                    ),
                                    (opt_thms(xac_verify_opt_cert(LeanExe, al_car(OptPair), SelfDir, OptRw)))(),
                                    begin
                                        Rc = xac_verify_file(
                                            Opts,
                                            Compiler,
                                            LeanBin,
                                            LeanExe,
                                            al_cdr(OptPair),
                                            Libs,
                                            OrigLabel,
                                            Dir,
                                            'contracts-cnt',
                                            'opt-thms',
                                            T0,
                                            nil
                                        ),
                                        xac_cleanup_opt_pair(OptPair),
                                        case (Rc =:= 0) of
                                            true ->
                                                xac_verify_file(
                                                    Opts,
                                                    Compiler,
                                                    LeanBin,
                                                    LeanExe,
                                                    Source,
                                                    Libs,
                                                    OrigLabel,
                                                    Dir,
                                                    'contracts-cnt',
                                                    'opt-thms',
                                                    T0,
                                                    true
                                                );
                                            false -> Rc
                                        end
                                    end
                                )
                            end
                        )
                end
            )
        end
    ).

%% Run alien-opt for --verify-native --opt and independently prove equivalence via alien-verify --equiv-orig.
% !caps: (!io !fs !exec !try)
% -spec xac_run_opt_for_verify_native(xac_opts(), string(), string(), string()) -> xac_result(any()).
xac_run_opt_for_verify_native(Opts, SelfDir, VerifyBin, SrcPath) ->
    case (not al_null(maps:get("opt-laws", Opts, nil))) of
        true -> al_cons(nil, "--verify-native --opt does not allow --opt-laws (custom uncertified rewrite laws are disallowed)");
        false ->
            xac_let_ok(
                (opt_bin(xac_resolve_opt_bin(Opts, SelfDir)))(tmp_dir(xac_mktemp_dir("xa_cli_optn"))),
                begin
                    TmpOpt = xac_path_join('tmp-dir', "opt.aln"),
                    SnapOpt = xac_path_join('tmp-dir', "opt_snap.aln"),
                    WantStats = maps:get("opt-stats", Opts, nil),
                    Cmd = ['opt-bin', "--file", SrcPath, "--out", TmpOpt, "--stats", "--equiv-orig"],
                    Ex = sys_exec(Cmd, ""),
                    Rc = al_nth(0, Ex),
                    Out = al_nth(1, Ex),
                    Err = al_nth(2, Ex),
                    case ((not (Rc =:= 0)) orelse
                        (not al_truthy(xac_regular_file_p(TmpOpt))) orelse
                        al_truthy(xac_symlink_p(TmpOpt))) of
                        true ->
                            xac_rm_temp_dir('tmp-dir'),
                            case al_null(maps:get("json", Opts, nil)) of
                                true -> xac_forward_io(Out, Err);
                                false -> nil
                            end,
                            al_cons(nil, case al_truthy(maps:get("json", Opts, nil)) of
                    true -> xac_pick_err_msg(Out, Err, "alien-opt proof-carrying optimization failed");
                    false -> "alien-opt proof-carrying optimization failed"
                end);
                        false ->
                            _Snap = write_file(SnapOpt, read_file(TmpOpt)),
                            _Unlk = xac_safe_unlink(TmpOpt),
                            Combined = (Out ++ "\n" ++ Err),
                            Rw = xac_extract_stat_uint_last(Combined, "rewritten="),
                            Vf = xac_extract_stat_uint_last(Combined, "verified="),
                            case ((Rw =:= nil orelse Rw =:= []) orelse (Vf =:= nil orelse Vf =:= []) orelse (not (Rw == Vf))) of
                                true ->
                                    xac_rm_temp_dir('tmp-dir'),
                                    al_cons(nil, ("alien-opt rewrite verification failed (rewritten=" ++ case (Rw =:= nil orelse Rw =:= []) of
                    true -> "missing";
                    false -> al_str(Rw)
                end ++ ", verified=" ++ case (Vf =:= nil orelse Vf =:= []) of
                    true -> "missing";
                    false -> al_str(Vf)
                end ++ ")"));
                                false ->
                                    ExEq = sys_exec([VerifyBin, "--equiv-orig", SrcPath, "--file", SnapOpt, "--stats"], ""),
                                    RcEq = al_nth(0, ExEq),
                                    OutEq = al_nth(1, ExEq),
                                    ErrEq = al_nth(2, ExEq),
                                    CombEq = (OutEq ++ "\n" ++ ErrEq),
                                    EqRw = xac_extract_stat_uint_last(CombEq, "rewritten="),
                                    EqCerts = xac_extract_stat_uint_last(CombEq, "kernel_certs="),
                                    case ((not (RcEq =:= 0)) orelse
                                        (EqRw =:= nil orelse EqRw =:= []) orelse
                                        (EqCerts =:= nil orelse EqCerts =:= [])) of
                                        true -> xac_rm_temp_dir('tmp-dir'),
                                        al_cons(nil, xac_pick_err_msg(OutEq, ErrEq, "alien-verify optimizer equivalence proof failed"));
                                        false -> case (not (Rw == EqRw)) of
                                            true -> xac_rm_temp_dir('tmp-dir'),
                                            al_cons(nil, ("alien-opt rewrite count mismatch (opt reported rewritten=" ++ al_str(Rw) ++ ", verifier observed rewritten=" ++ al_str(EqRw) ++ ")"));
                                            false -> case ((EqRw > 0) andalso (EqCerts =:= 0)) of
                                                true -> xac_rm_temp_dir('tmp-dir'),
                                                al_cons(nil, "alien-verify optimizer equivalence produced 0 kernel certificates for rewritten defuns");
                                                false -> case (al_truthy(WantStats) andalso al_null(maps:get("json", Opts, nil))) of
                                                    true ->
                                                        xac_write_stdout(Out),
                                                        xac_write_stderr(Err);
                                                    false -> nil
                                                end,
                                                al_cons(true, al_vec([al_cons('tmp-dir', SnapOpt), EqRw, EqCerts]))
                                            end
                                        end
                                    end
                            end
                    end
                end
            )
    end.

%% Fingerprint the verified source with SHA-256 and print the --verify-native success report in JSON or text format.
% !caps: (!io !fs !exec)
% -spec xac_emit_verify_native_ok(xac_opts(), string(), string(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> integer().
xac_emit_verify_native_ok(Opts, Path, Source, Contracts, Specs, Laws, Vcs, Certs, OptRw, OptCerts, T0) ->
    HashLine = xac_macro_digest(read_file(Source)),
    Ms = xac_format_ms((sys_time_ns() - T0)),
    case (al_len(HashLine) < 64) of
        true -> xac_err_opts(Opts, "verify-native", "could not fingerprint checked source", 1, T0);
        false ->
            Digest = al_sub(HashLine, 0, 64),
            case al_truthy(maps:get("json", Opts, nil)) of
                true ->
                    print(
                        bytes_concat(
                            [
                                "{\"ok\":true,\"stage\":\"verify-native\",\"backend\":\"native\",\"file\":",
                                xac_json_str(Path),
                                ",\"source_sha256\":",
                                xac_json_str(Digest),
                                ",\"optimized_contracts_checked\":",
                                case al_truthy(maps:get("opt", Opts, nil)) of
                                    true -> "true";
                                    false -> "false"
                                end,
                                ",\"pure\":true,\"caps\":\"none\",\"contracts\":",
                                al_str(Contracts),
                                ",\"specs\":",
                                al_str(Specs),
                                ",\"laws\":",
                                al_str(Laws),
                                ",\"vcs\":",
                                al_str(Vcs),
                                ",\"kernel_certs\":",
                                al_str(Certs),
                                case (OptRw > 0) of
                                    true -> (",\"opt_rewrites_verified\":" ++ al_str(OptRw));
                                    false -> ""
                                end,
                                case al_truthy(maps:get("opt", Opts, nil)) of
                                    true -> (",\"opt_equiv_verified\":true,\"opt_equiv_certs\":" ++ al_str(OptCerts));
                                    false -> ""
                                end,
                                ",\"ms\":",
                                Ms,
                                "}"
                            ]
                        )
                    );
                false ->
                    print(
                        ("[VERIFIED-NATIVE] " ++ Path ++ " (SHA-256 " ++ Digest ++ ")" ++ ": pure --caps none OK, native kernel exit=0" ++ ", contracts=" ++ al_str(Contracts) ++ ", specs=" ++ al_str(Specs) ++ ", laws=" ++ al_str(Laws) ++ ", vcs=" ++ al_str(Vcs) ++ ", kernel_certs=" ++ al_str(Certs) ++ case (OptRw > 0) of
                            true -> (", opt_verified=" ++ al_str(OptRw));
                            false -> ""
                        end ++ case al_truthy(maps:get("opt", Opts, nil)) of
                            true -> (", opt_equiv_certs=" ++ al_str(OptCerts));
                            false -> ""
                        end ++ " in " ++ Ms ++ " ms")
                    )
            end,
            0
    end.

%% Pure-compile projected runtime source with --caps none and invoke alien-verify on the module-helper-pruned source, checking spec/law/VC/cert counts.
% !caps: (!io !fs !exec !try)
% -spec xac_verify_native_file(xac_opts(), string(), string(), string(), xac_strset(), string(), string(), integer(), integer(), integer(), integer(), integer(), boolean()) -> integer().
xac_verify_native_file(Opts, Compiler, VerifyBin, Source, Libs, Label, Dir, ContractsCnt, LawsCnt, OptRw, OptCerts, T0, EmitOk) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "verify-native", e, 1, T0)),
        (runtime_source(xac_verify_runtime_source(Source, Dir)))(),
        begin
            TmpBin = xac_path_join(Dir, "verify_native_bin"),
            OptsPure = maps:remove("manifest", al_put(al_put(Opts, "caps", "none"), "file", al_car('runtime-source'))),
            _ = xac_safe_unlink(TmpBin),
            Ex = xac_run_elf_compile(OptsPure, Compiler, TmpBin),
            Rc = al_car(Ex),
            case ((not (Rc =:= 0)) orelse (not al_truthy(xac_regular_file_p(TmpBin)))) of
                true ->
                    xac_err_opts(
                        Opts,
                        "verify-native",
                        xac_pick_err_msg(al_car(al_cdr(Ex)), al_nth(2, Ex), "pure compilation failed"),
                        case (Rc =:= 0) of
                            true -> 1;
                            false -> xac_norm_rc(Rc)
                        end,
                        T0
                    );
                false ->
                    Pr = xac_prune_verify_file(Source, Libs, Dir, "native_input"),
                    ExV = case al_truthy(al_car(Pr)) of
                        true -> sys_exec([VerifyBin, "--file", al_cdr(Pr), "--stats"], "");
                        false -> [1, "", al_cdr(Pr)]
                    end,
                    RcV = al_nth(0, ExV),
                    OutV = al_nth(1, ExV),
                    ErrV = al_nth(2, ExV),
                    case (not (RcV =:= 0)) of
                        true ->
                            xac_err_opts(
                                Opts,
                                "verify-native",
                                xac_pick_err_msg(OutV, ErrV, "alien-verify failed"),
                                xac_norm_rc(RcV),
                                T0
                            );
                        false ->
                            Combined = (OutV ++ "\n" ++ ErrV),
                            Specs = xac_extract_stat_uint(Combined, "specs="),
                            Laws = xac_extract_stat_uint(Combined, "laws="),
                            Vcs = xac_extract_stat_uint(Combined, "vcs="),
                            Certs = xac_extract_stat_uint(Combined, "kernel_certs="),
                            case ((Specs =:= nil orelse Specs =:= []) orelse
                                (Laws =:= nil orelse Laws =:= []) orelse
                                (Vcs =:= nil orelse Vcs =:= []) orelse
                                (Certs =:= nil orelse Certs =:= [])) of
                                true -> xac_err_opts(Opts, "verify-native", "alien-verify did not emit verifiable stats", 1, T0);
                                false -> case (Specs < ContractsCnt) of
                                    true -> xac_err_opts(
                                        Opts,
                                        "verify-native",
                                        ("native verifier spec count (" ++ al_str(Specs) ++ ") < declared contracts (" ++ al_str(ContractsCnt) ++ ")"),
                                        1,
                                        T0
                                    );
                                    false -> case (Laws < LawsCnt) of
                                        true -> xac_err_opts(
                                            Opts,
                                            "verify-native",
                                            ("native verifier law count (" ++ al_str(Laws) ++ ") < declared laws (" ++ al_str(LawsCnt) ++ ")"),
                                            1,
                                            T0
                                        );
                                        false -> case al_truthy(EmitOk) of
                                            true -> xac_emit_verify_native_ok(
                                                Opts,
                                                Label,
                                                Source,
                                                ContractsCnt,
                                                Specs,
                                                Laws,
                                                Vcs,
                                                Certs,
                                                OptRw,
                                                OptCerts,
                                                T0
                                            );
                                            false -> 0
                                        end
                                    end
                                end
                            end
                    end
            end
        end
    ).

%% Snapshot input source, count specs/laws, and run native certification (verifying both optimized and original when --opt is set).
% !caps: (!io !fs !exec !try)
% -spec xac_verify_native_snapshot(xac_opts(), string(), string(), string(), string(), xac_strset(), string(), string(), integer()) -> integer().
xac_verify_native_snapshot(Opts, SelfDir, Compiler, VerifyBin, SrcFile, Libs, OrigLabel, Dir, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "verify-native", e, 1, T0)),
        (src_bytes(xac_try_read_file(SrcFile)))(),
        begin
            Source = xac_path_join(Dir, "source.aln"),
            _ = write_file(Source, 'src-bytes'),
            xac_let_ok_with(
                e(xac_err_opts(Opts, "verify-native", e, 1, T0)),
                (counts(xac_count_native_specs_and_laws_file(Source)))(),
                begin
                    ContractsCnt = al_car(counts),
                    LawsCnt = al_cdr(counts),
                    case al_null(maps:get("opt", Opts, nil)) of
                        true ->
                            xac_verify_native_file(
                                Opts,
                                Compiler,
                                VerifyBin,
                                Source,
                                Libs,
                                OrigLabel,
                                Dir,
                                ContractsCnt,
                                LawsCnt,
                                0,
                                0,
                                T0,
                                true
                            );
                        false ->
                            xac_let_ok_with(
                                e(xac_err_opts(Opts, "verify-native", e, 1, T0)),
                                (opt_info(xac_run_opt_for_verify_native(Opts, SelfDir, VerifyBin, Source)))(),
                                begin
                                    OptPair = al_at('opt-info', 0),
                                    OptRw = al_at('opt-info', 1),
                                    OptCerts = al_at('opt-info', 2),
                                    Rc = xac_verify_native_file(
                                        Opts,
                                        Compiler,
                                        VerifyBin,
                                        al_cdr(OptPair),
                                        Libs,
                                        OrigLabel,
                                        Dir,
                                        ContractsCnt,
                                        LawsCnt,
                                        OptRw,
                                        OptCerts,
                                        T0,
                                        nil
                                    ),
                                    xac_cleanup_opt_pair(OptPair),
                                    case (Rc =:= 0) of
                                        true ->
                                            xac_verify_native_file(
                                                Opts,
                                                Compiler,
                                                VerifyBin,
                                                Source,
                                                Libs,
                                                OrigLabel,
                                                Dir,
                                                ContractsCnt,
                                                LawsCnt,
                                                OptRw,
                                                OptCerts,
                                                T0,
                                                true
                                            );
                                        false -> Rc
                                    end
                                end
                            )
                    end
                end
            )
        end
    ).

%% Whitelist option keys permitted alongside --verify-native.
% -spec xac_verify_native_allowed_key_p(string()) -> boolean().
xac_verify_native_allowed_key_p(K) ->
    ((K =:= "lean-out-flag") orelse
        (K =:= "verify-native") orelse
        (K =:= "verify") orelse
        (K =:= "native") orelse
        (K =:= "file") orelse
        (K =:= "orig-file") orelse
        (K =:= "caps") orelse
        (K =:= "opt") orelse
        (K =:= "opt-bin") orelse
        (K =:= "opt-stats") orelse
        (K =:= "verify-bin") orelse
        (K =:= "compiler") orelse
        (K =:= "lib-dir") orelse
        (K =:= "no-macro-cache") orelse
        (K =:= "json") orelse
        (K =:= "o2") orelse
        (K =:= "o1-set") orelse
        (K =:= "strict-types")).

%% Find the first active CLI option key incompatible with --verify-native.
% -spec xac_verify_native_bad_key(xac_strlist(), xac_opts()) -> any().
xac_verify_native_bad_key(Ks, Opts) ->
    xac_find_bad_opt_key(Ks, Opts, fun xac_verify_native_allowed_key_p/1).

%% Validate that --verify-native is not combined with disallowed laws, manifests, capabilities, or flags.
% -spec xac_verify_native_conflict_err(xac_opts()) -> any().
xac_verify_native_conflict_err(Opts) ->
    case al_truthy(maps:get("no-typecheck", Opts, nil)) of
        true -> "--verify-native cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program";
        false -> case al_truthy(maps:get("opt-laws", Opts, nil)) of
            true -> "--verify-native requires built-in optimizer laws";
            false -> case (not al_null(maps:get("manifest", Opts, nil))) of
                true -> "--verify-native does not support --aln-manifest (use --file <path>)";
                false -> case ((not al_null(maps:get("caps", Opts, nil))) andalso
                    (not (maps:get("caps", Opts, nil) =:= "none"))) of
                    true -> "--verify-native requires --caps none (or omit --caps)";
                    false -> case (al_null(maps:get("opt", Opts, nil)) andalso
                        ((not al_null(maps:get("opt-bin", Opts, nil))) orelse
                            al_truthy(maps:get("opt-stats", Opts, nil)))) of
                        true -> "--verify-native: --opt-bin and --opt-stats require --opt";
                        false -> Badk = xac_verify_native_bad_key(maps:keys(Opts), Opts),
                        case (Badk =:= nil orelse Badk =:= []) of
                            true -> nil;
                            false -> ("--verify-native cannot be combined with " ++ xac_flag_for_key(Opts, Badk))
                        end
                    end
                end
            end
        end
    end.

%% Handle --verify-native / --verify --native: bundle imports, expand macros, resolve tools, and verify in a temp dir.
% !caps: (!io !fs !exec !try)
% -spec xac_do_verify_native(xac_opts(), string(), integer()) -> integer().
xac_do_verify_native(Opts, SelfDir, T0) ->
    FileP = maps:get("file", Opts, nil),
    ConfErr = xac_verify_native_conflict_err(Opts),
    case (not (ConfErr =:= nil orelse ConfErr =:= [])) of
        true -> xac_err_opts(Opts, "verify-native", ConfErr, 1, T0);
        false -> case (FileP =:= nil orelse FileP =:= []) of
            true -> xac_err_opts(Opts, "verify-native", "--verify-native requires --file <path>", 1, T0);
            false -> case (not al_truthy(xac_regular_file_p(FileP))) of
                true -> xac_err_opts(Opts, "verify-native", ("input file not found: " ++ FileP), 1, T0);
                false -> xac_let_tagged(
                    e(xac_err_opts(Opts, "verify-native", e, 1, T0)),
                    bundled,
                    'work-src0',
                    bpair,
                    xac_prepare_bundled_file(Opts, FileP, SelfDir),
                    xac_let_tagged(
                        e(
                            begin
                                xac_cleanup_bundle(bpair),
                                xac_err_opts(Opts, "verify-native", e, 1, T0)
                            end
                        ),
                        expanded,
                        'work-src',
                        mpair,
                        xac_maybe_expand_macros(Opts, SelfDir, 'work-src0', bpair),
                        xac_let_ok_with(
                            e(
                                begin
                                    xac_cleanup_mac(mpair),
                                    xac_cleanup_bundle(bpair),
                                    xac_err_opts(Opts, "verify-native", e, 1, T0)
                                end
                            ),
                            (compiler(xac_resolve_compiler(Opts, SelfDir)))(verify_bin(xac_resolve_verify_bin(Opts, SelfDir)), td(xac_mktemp_dir("xa_verify_nat"))),
                            begin
                                Rc = xac_verify_native_snapshot(
                                    Opts,
                                    SelfDir,
                                    compiler,
                                    'verify-bin',
                                    'work-src',
                                    xac_verify_lib_mods('work-src0', bpair),
                                    xac_orig_label(Opts, "file"),
                                    td,
                                    T0
                                ),
                                xac_rm_temp_dir(td),
                                xac_cleanup_mac(mpair),
                                xac_cleanup_bundle(bpair),
                                Rc
                            end
                        )
                    )
                )
            end
        end
    end.

%% Handle --verify: route --native to alien-verify, otherwise validate flags, locate Lean 4, and run full Lean kernel verification.
% !caps: (!io !fs !exec !try)
% -spec xac_do_verify(xac_opts(), string(), integer()) -> integer().
xac_do_verify(Opts, SelfDir, T0) ->
    case al_truthy(maps:get("native", Opts, nil)) of
        true -> xac_do_verify_native(Opts, SelfDir, T0);
        false ->
            FileP = maps:get("file", Opts, nil),
            case al_truthy(maps:get("no-typecheck", Opts, nil)) of
                true -> xac_err_opts(
                    Opts,
                    "verify",
                    "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program",
                    1,
                    T0
                );
                false -> case (not al_null(maps:get("manifest", Opts, nil))) of
                    true -> xac_err_opts(Opts, "verify", "--verify does not support --aln-manifest (use --file <path>)", 1, T0);
                    false -> case (FileP =:= nil orelse FileP =:= []) of
                        true -> xac_err_opts(Opts, "verify", "--verify requires --file <path>", 1, T0);
                        false -> case (not al_truthy(xac_regular_file_p(FileP))) of
                            true -> xac_err_opts(Opts, "verify", ("input file not found: " ++ FileP), 1, T0);
                            false -> case al_truthy(xac_non_x64_target_p(Opts)) of
                                true -> xac_err_opts(
                                    Opts,
                                    "verify",
                                    ("--verify does not support --target " ++ maps:get("target", Opts, nil)),
                                    1,
                                    T0
                                );
                                false -> case (not al_null(maps:get("xao-cache", Opts, nil))) of
                                    true -> xac_err_opts(Opts, "verify", "--verify does not support --xao-cache", 1, T0);
                                    false -> case ((not al_null(maps:get("caps", Opts, nil))) andalso
                                        (not (maps:get("caps", Opts, nil) =:= "none"))) of
                                        true -> xac_err_opts(Opts, "verify", "--verify requires --caps none (or omit --caps)", 1, T0);
                                        false -> case al_truthy(maps:get("opt-laws", Opts, nil)) of
                                            true -> xac_err_opts(Opts, "verify", "--verify requires built-in optimizer laws", 1, T0);
                                            false -> xac_let_tagged(
                                                e(xac_err_opts(Opts, "verify", e, 1, T0)),
                                                bundled,
                                                'work-src0',
                                                bpair,
                                                xac_prepare_bundled_file(Opts, FileP, SelfDir),
                                                xac_let_tagged(
                                                    e(
                                                        begin
                                                            xac_cleanup_bundle(bpair),
                                                            xac_err_opts(Opts, "verify", e, 1, T0)
                                                        end
                                                    ),
                                                    expanded,
                                                    'work-src',
                                                    mpair,
                                                    xac_maybe_expand_macros(Opts, SelfDir, 'work-src0', bpair),
                                                    xac_let_ok_with(
                                                        e(
                                                            begin
                                                                xac_cleanup_mac(mpair),
                                                                xac_cleanup_bundle(bpair),
                                                                xac_err_opts(Opts, "verify", e, 1, T0)
                                                            end
                                                        ),
                                                        (compiler(xac_resolve_compiler(Opts, SelfDir)))(lean_bin(xac_resolve_lean_bin(Opts, SelfDir))),
                                                        begin
                                                            LeanExe = xac_probe_lean_exe(),
                                                            case (LeanExe =:= nil orelse LeanExe =:= []) of
                                                                true ->
                                                                    xac_cleanup_mac(mpair),
                                                                    xac_cleanup_bundle(bpair),
                                                                    xac_err_opts(
                                                                        Opts,
                                                                        "verify",
                                                                        "Lean 4 binary not found on PATH or $HOME/.local/lean4/bin/lean",
                                                                        1,
                                                                        T0
                                                                    );
                                                                false ->
                                                                    xac_let_ok_with(
                                                                        e(
                                                                            begin
                                                                                xac_cleanup_mac(mpair),
                                                                                xac_cleanup_bundle(bpair),
                                                                                xac_err_opts(Opts, "verify", e, 1, T0)
                                                                            end
                                                                        ),
                                                                        (td(xac_mktemp_dir("xa_verify")))(),
                                                                        begin
                                                                            Rc = xac_verify_snapshot(
                                                                                Opts,
                                                                                SelfDir,
                                                                                compiler,
                                                                                'lean-bin',
                                                                                LeanExe,
                                                                                'work-src',
                                                                                xac_verify_lib_mods('work-src0', bpair),
                                                                                xac_orig_label(Opts, "file"),
                                                                                td,
                                                                                T0
                                                                            ),
                                                                            xac_rm_temp_dir(td),
                                                                            xac_cleanup_mac(mpair),
                                                                            xac_cleanup_bundle(bpair),
                                                                            Rc
                                                                        end
                                                                    )
                                                            end
                                                        end
                                                    )
                                                )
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

%% Return the 16 MiB cap enforced when snapshotting non-regular stream inputs (pipes, FIFOs, /dev/fd).
% -spec xac_input_cap() -> integer().
xac_input_cap() ->
    16777216.

%% Check whether a string is a 1..9-digit ASCII decimal file descriptor number.
% -spec xac_all_digits_p(string()) -> boolean().
xac_all_digits_p(S) ->
    case (al_len(S) > 0) of
        true ->
            case (al_len(S) =< 9) of true -> xac_all_digits_loop(S, 0, al_len(S)); false -> nil end;
        false -> nil
    end.

%% Tail-recursively verify every byte in a string is an ASCII digit ('0'..'9').
% -spec xac_all_digits_loop(string(), integer(), integer()) -> boolean().
xac_all_digits_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case ((al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
            true -> xac_all_digits_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Test whether string s starts with literal prefix pfx.
% -spec xac_has_prefix_p(string(), string()) -> boolean().
xac_has_prefix_p(S, Pfx) ->
    ((al_len(S) >= al_len(Pfx)) andalso (al_sub(S, 0, al_len(Pfx)) =:= Pfx)).

%% Return (fd-or-nil . stat-or-nil) for p so callers can reuse the sys-stat tuple on ordinary regular files.
% local
% !caps: (!fs-ro !try)
% -spec xac_stream_fd_with_stat(string()) -> {any(), any()}.
xac_stream_fd_with_stat(P) ->
    case (P =:= "/dev/stdin") of
        true -> ["0"];
        false -> case (al_truthy(xac_has_prefix_p(P, "/dev/fd/")) andalso
            al_truthy(xac_all_digits_p(al_sub(P, 8, al_len(P))))) of
            true -> [al_sub(P, 8, al_len(P))];
            false -> case (al_truthy(xac_has_prefix_p(P, "/proc/self/fd/")) andalso
                al_truthy(xac_all_digits_p(al_sub(P, 14, al_len(P))))) of
                true -> [al_sub(P, 14, al_len(P))];
                false -> St = xac_try_stat(P),
                case ((not (St =:= nil orelse St =:= [])) andalso
                    (not al_truthy(al_nth(3, St))) andalso
                    al_truthy(begin
                        Ty = (al_nth(2, St) band 61440),
                        ((Ty =:= 4096) orelse (Ty =:= 8192) orelse (Ty =:= 49152))
                    end)) of
                    true -> al_cons("", St);
                    false -> al_cons(nil, St)
                end
            end
        end
    end.

%% fd paths are read through /proc/<our pid>/fd/N (the child sees its own fds
%% on /dev/fd), everything is capped with head -c.
% !caps: !exec
% -spec xac_read_stream(string(), string()) -> xac_result(string()).
xac_read_stream(P, Fdn) ->
    Cap = xac_input_cap(),
    Script = case (al_len(Fdn) > 0) of
        true -> "exec /usr/bin/head -c \"$1\" \"/proc/$PPID/fd/$2\"";
        false -> "exec /usr/bin/head -c \"$1\" -- \"$2\""
    end,
    Ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            Script,
            "_",
            al_str(al_wrap((Cap + 1))),
            case (al_len(Fdn) > 0) of
                true -> Fdn;
                false -> P
            end
        ],
        ""
    ),
    Out = al_nth(1, Ex),
    case (not (al_nth(0, Ex) =:= 0)) of
        true -> al_cons(nil, ("cannot read input " ++ P ++ ": " ++ xac_trim(al_nth(2, Ex))));
        false -> case (al_len(Out) > Cap) of
            true -> al_cons(nil, ("input " ++ P ++ " exceeds " ++ al_str(Cap) ++ " byte limit"));
            false -> al_cons(true, Out)
        end
    end.

%% -> (ok . #(opts tmpdir file-st)) | (nil . (msg . tmpdir))
%% Snapshot any non-regular stream inputs referenced by the listed CLI option keys into private temp files,
%% returning any cached stat tuple for ordinary --file paths separately so opts stays pure CLI flags.
% !caps: (!fs !exec !try)
% -spec xac_mat_keys(xac_strlist(), xac_opts(), any()) -> xac_result(any()).
xac_mat_keys(Keys, Opts, Td) ->
    xac_mat_keys_seen(Keys, Opts, Td, #{}, nil).

%% seen: map from normalized stream key to snapshot path so each distinct stream is read once
%% and shared by every option that names it (a pipe cannot be read twice).
% !caps: (!fs !exec !try)
% -spec xac_mat_keys_seen(xac_strlist(), xac_opts(), any(), xac_strmap(), any()) -> xac_result(any()).
xac_mat_keys_seen(Keys, Opts, Td, Seen, FileSt) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> al_cons(true, al_vec([Opts, Td, FileSt]));
        false ->
            K = al_car(Keys),
            P = maps:get(K, Opts, nil),
            Sres = case ((not (P =:= nil orelse P =:= [])) andalso is_list(P) andalso (al_len(P) > 0)) of
                true -> xac_stream_fd_with_stat(P);
                false -> [nil]
            end,
            Fdn = al_car(Sres),
            St = al_cdr(Sres),
            case (Fdn =:= nil orelse Fdn =:= []) of
                true -> Fst1 = case ((K =:= "file") andalso (not (St =:= nil orelse St =:= []))) of
                    true -> St;
                    false -> FileSt
                end,
                xac_mat_keys_seen(al_cdr(Keys), Opts, Td, Seen, Fst1);
                false -> case maps:is_key(xac_seen_key(P, Fdn), Seen) of
                    true -> xac_mat_keys_seen(
                        al_cdr(Keys),
                        xac_mat_note(K, P, al_put(Opts, K, maps:get(xac_seen_key(P, Fdn), Seen, nil))),
                        Td,
                        Seen,
                        FileSt
                    );
                    false -> xac_let_ok_with(
                        e([nil | al_cons(e, Td)]),
                        (bytes(xac_read_stream(P, Fdn)))(dir(
                            case (Td =:= nil orelse Td =:= []) of
                                true -> xac_mktemp_dir("xa_cli_in");
                                false -> al_cons(true, Td)
                            end
                        )),
                        begin
                            Dest = xac_path_join(dir, (K ++ ".in")),
                            W = al_try(fun() -> bytes_write_file(bytes, Dest, 384) end),
                            case (al_at(W, 0) =:= ok) of
                                true ->
                                    xac_mat_keys_seen(
                                        al_cdr(Keys),
                                        xac_mat_note(K, P, al_put(Opts, K, Dest)),
                                        dir,
                                        al_put(Seen, xac_seen_key(P, Fdn), Dest),
                                        FileSt
                                    );
                                false -> [nil | al_cons(("cannot snapshot input " ++ P), dir)]
                            end
                        end
                    )
                end
            end
    end.

%% Remember the path the user typed (snapshot paths are temp files).
%% Normalize a stream path or numeric fd into a deduplication key so pipes are never read twice.
% -spec xac_seen_key(string(), string()) -> string().
xac_seen_key(P, Fdn) ->
    case (al_len(Fdn) > 0) of
        true -> ("fd:" ++ Fdn);
        false -> P
    end.

%% Record the original user-supplied path under 'orig-<key>' before replacing it with a temp snapshot path.
% -spec xac_mat_note(string(), string(), xac_opts()) -> xac_opts().
xac_mat_note(K, P, Opts) ->
    al_put(Opts, ("orig-" ++ K), P).

%% Return the user's original path label for an option key, falling back to its current value.
% -spec xac_orig_label(xac_opts(), string()) -> any().
xac_orig_label(Opts, K) ->
    al_map_get_or(Opts, ("orig-" ++ K), maps:get(K, Opts, nil)).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

