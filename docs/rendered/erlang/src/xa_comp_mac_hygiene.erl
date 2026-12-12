% [Alien pure view (erlang) | 175 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_mod_alpha_p/1, xa_mod_rest_p/1, xa_mod_valid_seg_loop/3, xa_mod_valid_seg_p/1, xa_mod_valid_name_loop/5, xa_mod_valid_name_p/1, xa_mod_last_slash/3, xa_mod_has_forms_p/1, xa_mod_check_no_slash_sym/2, xa_mod_trait_decl_name/2, xa_mod_trait_def_entry_p/1, xa_mod_trait_method_names/3, xa_mod_add_trait_defs/2, xa_mod_trait_exp_map/3, xa_mod_add_trait_exports/3, xa_mod_add_struct_defs/3, xa_mod_add_data_var_defs/3, xa_mod_add_data_vars/5, xa_mod_add_exports_loop/3, xa_mod_prescan_types/2, xa_mod_chk_type_name/2, xa_mod_sym_list_len/2, xa_mod_try_type_hdr/1, xa_mod_prescan_types_safe/2, xa_mod_prescan_exp_syms/2, xa_mod_prescan_mod_exports/2, xa_mod_filter_exp_types/4, xa_mod_prescan_mod_exptyps/2, xa_mod_scan_imp_opts/4, xa_mod_put_imp_tdecls/5, xa_mod_scan_imp_decls/3, xa_mod_scan_body/8, xa_mod_verify_exports/4, xa_mod_macro_names/2, xa_mod_collect_loop/7, xa_mod_parse_only_list/4, xa_mod_parse_imp_opts/6, xa_mod_bind_unqual_keys/7, xa_mod_avl_union/2, xa_mod_parse_deferred_imp_opts/4, xa_mod_process_import/7, xa_mod_is_exported_type_p/3, xa_mod_exported_type_arity/3, xa_mod_is_nullary_adt_p/2, xa_mod_is_adt_ctor_p/3, xa_mod_rw_sym/4, xa_mod_rw_type_list/4, xa_mod_rw_type_eval/4, xa_mod_rw_dyn_spec/3, xa_mod_rw_type_cont/4, xa_mod_rw_type/3, xa_mod_rw_type_lex/4, xa_mod_ctr_type_p/2, xa_mod_ctr_spec_p/3, xa_mod_spec_leaf_p/4, xa_mod_rw_rec_items/5, xa_mod_rspec_shape_p/1, xa_mod_rw_rtype/4, xa_mod_rspec_kind/3, xa_mod_merge_arities/3, xa_mod_field_lex/1, xa_mod_rw_field_tail/2, xa_mtp_rtype/5, xa_mtp_hole_items/6, xa_mtp_rec_items/6, xa_mod_wrap_type_p/1, xa_mod_rw_wrap_types/5, xa_mtp_wrap_types/6, xa_mtp_no_hole_tail_p/1, xa_mod_pat_eval/5, xa_mod_pat_rich/4, xa_mod_pat_rich_slots/5, xa_mod_rw_bform/5, xa_list_head_n/2, xa_list_head_n_acc/3, xa_mod_rw_some_spec/3, xa_mod_rw_some_ents/4, xa_mod_pat_list/4, xa_mod_pat_cont/4, xa_mod_rw_bnd_pair/4, xa_mod_rw_expr_list/4, xa_mod_lex_add_bnds/2, xa_mod_bnds_pair_list_p/1, xa_mod_proper_list_p/1, xa_mod_all_proper_pairs_p/1, xa_mfl_consume_p/1, xa_mfl_derive_p/1, xa_mfl_lookup_p/1, xa_mfl_memq/2, xa_mfl_name_in_p/2, xa_mfl_names_in_p/2, xa_mfl_quote_form_p/1, xa_mfl_definer_quote_p/1, xa_mfl_sub/4, xa_mfl_list/4, xa_mfl_call_form_p/1, xa_mfl_any_quote_p/1, xa_mfl_lookup_args_in/5, xa_mfl_lookup_args/4, xa_mfl_list_args/3, xa_mfl_qq_loop/4, xa_mfl_clauses/4, xa_mfl_body_clauses/4, xa_mfl_let_bnds/3, xa_mfl_call/7, xa_mfl_expr/4, xa_mfl_body_loop/3, xa_mfl_specs/2, xa_mfl_has_macro_p/1, xa_mfl_pass/3, xa_mfl_grow/2, xa_mfl_nodes/2, xa_mfl_fix/2, xa_mfl_module/1, xa_mtp_hole_p/1, xa_mtp_hole/3, xa_mtp_opaque/3, xa_mtp_sym/3, xa_mtp_bind/2, xa_mtp_rev_onto/2, xa_mtp_sub/5, xa_mtp_list_loop/6, xa_mtp_list/5, xa_mtp_params_ok/1, xa_mtp_type_sym/3, xa_mtp_type_eval/5, xa_mtp_type_cont/5, xa_mtp_type/4, xa_mtp_params_scope/2, xa_mtp_params_loop/6, xa_mtp_params/5, xa_mtp_lambda/5, xa_mtp_def_hdr_ok/1, xa_mtp_syms_p/1, xa_mtp_mentions_result_p/1, xa_mtp_ret_refined_p/3, xa_mtp_type_call_p/3, xa_mtp_ret/5, xa_mtp_contracts_body/6, xa_mtp_def/5, xa_mtp_tparam_names/2, xa_mtp_bnds_ok/1, xa_mtp_bnds_loop/8, xa_mtp_let/5, xa_mtp_bind_form/5, xa_mtp_cond_cls/6, xa_mtp_case_cls/6, xa_mtp_pat_has_hole/1, xa_mtp_pat_syms/2, xa_mtp_match_cls/7, xa_mtp_call_head/3, xa_mtp_some_form/6, xa_mtp_ifmatch_form/6, xa_mtp_expr_tp/5, xa_mtp_expr/4, xa_mtp_def_names/2, xa_mod_tpl_root/3, xa_mod_rw_qq_vec/5, xa_mod_rw_qq_eval/5, xa_mod_rw_qq_cont/4, xa_mod_rw_csym/4, xa_mod_rw_expr_eval/4, xa_mod_rw_expr_cond/4, xa_mod_rw_expr_casecls/4, xa_mod_rw_expr_matchcls/5, xa_mod_rw_expr_cont/4, xa_mod_rw_expr/3, xa_mod_rw_exprs/3, xa_mod_rw_exprs_loop/4, xa_mod_param_lex_loop/2, xa_mod_rw_params_loop/4, xa_mod_rw_param_spec/3, xa_mod_rw_params/3, xa_mod_rw_contracts_body/4, xa_mod_rw_exprs_rev/4]).

%% Tests whether an ASCII byte is a valid leading character for a module name segment (`A-Z`, `a-z`, `_`).
xa_mod_alpha_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse ((C >= 97) andalso (C =< 122)) orelse (C =:= 95)).

%% Tests whether an ASCII byte is valid after the first character of a module name segment (alphanumeric, `_`, `-`).
xa_mod_rest_p(C) ->
    case xa_mod_alpha_p(C) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((C >= 48) andalso (C =< 57)) orelse (C =:= 45))
    end.

%% Tail-recursive character check over positions `1..n-1` of a single module name or alias segment.
xa_mod_valid_seg_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_mod_rest_p(al_at(S, I))) of
            true -> xa_mod_valid_seg_loop(S, (I + 1), N);
            false -> nil
        end
    end.

%% Validates a single module alias segment (1–64 chars, leading alpha/underscore, rest alphanumeric/`_`/`-`).
xa_mod_valid_seg_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= 1) of
                true ->
                    case (al_len(S) =< 64) of
                        true ->
                            case al_truthy(xa_mod_alpha_p(al_at(S, 0))) of
                                true ->
                                    xa_mod_valid_seg_loop(S, 1, al_len(S));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tail-recursive validator for dotted module names ensuring 1–8 non-empty valid segments separated by `.`.
xa_mod_valid_name_loop(S, I, N, Dotstart, SegCnt) ->
    case (I >= N) of
        true -> ((I > Dotstart) andalso (SegCnt =< 8));
        false ->
            C = al_at(S, I),
            case (C =:= 46) of
                true -> case ((I =:= Dotstart) orelse (SegCnt >= 8)) of
                    true -> nil;
                    false -> xa_mod_valid_name_loop(S, (I + 1), N, (I + 1), (SegCnt + 1))
                end;
                false -> case (I =:= Dotstart) of
                    true -> case al_truthy(xa_mod_alpha_p(C)) of
                        true -> xa_mod_valid_name_loop(S, (I + 1), N, Dotstart, SegCnt);
                        false -> nil
                    end;
                    false -> case al_truthy(xa_mod_rest_p(C)) of
                        true -> xa_mod_valid_name_loop(S, (I + 1), N, Dotstart, SegCnt);
                        false -> nil
                    end
                end
            end
    end.

%% Validates a module name string (1–64 chars, 1–8 dot-separated identifier segments).
xa_mod_valid_name_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= 1) of
                true ->
                    case (al_len(S) =< 64) of
                        true ->
                            xa_mod_valid_name_loop(S, 0, al_len(S), 0, 1);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tail-recursively locates the last `/` byte index in a symbol name (or `-1` if unqualified).
xa_mod_last_slash(S, I, Last) ->
    case (I >= al_len(S)) of
        true -> Last;
        false ->
            xa_mod_last_slash(
                S,
                (I + 1),
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Fast-path scan checking whether top-level forms contain any `module` or `import` declarations.
xa_mod_has_forms_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "module") orelse (Hn =:= "import")) of
                        true -> true;
                        false -> xa_mod_has_forms_p(al_cdr(Forms))
                    end;
                false -> xa_mod_has_forms_p(al_cdr(Forms))
            end
    end.

%% Validates that a declared or exported identifier is a symbol without `/` and returns its lowercased name.
xa_mod_check_no_slash_sym(Sym, What) ->
    case al_null(is_atom(Sym)) of
        true -> error(("Module error: expected identifier for " ++ What));
        false ->
            S = al_str(Sym),
            case (string_find(S, "/", 0) >= 0) of
                true -> error(("Module error: identifier cannot contain '/': " ++ S));
                false -> string:lowercase(S)
            end
    end.

%% Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`.
xa_mod_trait_decl_name(F, Mname) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_nth(1, F);
        false -> nil
    end,
    case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
        true -> xa_mod_check_no_slash_sym(al_car(Hdr), ("trait in module " ++ Mname));
        false -> error(("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...) in module " ++ Mname))
    end.

%% Recognizes a Wave-T11 default method entry of a trait body, `(def le ((x a) (y a)) -> bool ...)` (also
%% spelled `defun`), whose member name is its second element and not its head. A trait method is always a
%% member of the trait, so the private `def-` and `defun-local` heads are not default method entries and
%% `xa-tr-chk-trait-entry` rejects a trait that uses one.
xa_mod_trait_def_entry_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case is_atom(al_car(M)) of
                true ->
                    case (not al_null(al_car(M))) of
                        true ->
                            case al_truthy(xa_tr_trait_def_head_p(string:lowercase(al_str(al_car(M))))) of
                                true ->
                                    (al_pairp(al_cdr(M)) andalso is_atom(al_nth(1, M)) andalso (not al_null(al_nth(1, M))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Lowercase method names a module trait declares, each a member of the module callable as `m/<method>`; a
%% default method contributes its own name (`le`), never the `def` head that introduces it, so a defaulted
%% method is exported, kept private and imported exactly as a declared one is. The `:super` clause and its
%% operand name no method and are skipped; a malformed method is left for the trait validator to report.
xa_mod_trait_method_names(Ms, Mname, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_tr_super_kw_p(al_car(Ms))) of
            true -> xa_mod_trait_method_names(
                case al_pairp(al_cdr(Ms)) of
                    true -> al_cdr(al_cdr(Ms));
                    false -> nil
                end,
                Mname,
                Acc
            );
            false -> M = al_car(Ms),
            _Pv = xa_tr_chk_trait_entry(M, ("in module " ++ Mname)),
            Mh = case al_truthy(xa_mod_trait_def_entry_p(M)) of
                true -> al_nth(1, M);
                false -> case al_truthy(xa_trmp_assoc_entry_p(M)) of
                    true -> xa_nth_safe(1, M);
                    false -> case (is_list(M) andalso M =/= []) of
                        true -> al_car(M);
                        false -> nil
                    end
                end
            end,
            xa_mod_trait_method_names(
                al_cdr(Ms),
                Mname,
                case (is_atom(Mh) andalso (not (Mh =:= nil orelse Mh =:= []))) of
                    true -> al_cons(xa_mod_check_no_slash_sym(Mh, ("trait method in module " ++ Mname)), Acc);
                    false -> Acc
                end
            )
        end
    end.

%% Registers a module trait and its methods in the module definition table, so they are qualified, exported,
%% kept private and imported exactly as the module's functions and types are.
xa_mod_add_trait_defs(Names, Defmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Defmap;
        false -> xa_mod_add_trait_defs(al_cdr(Names), xa_avl_put(al_car(Names), true, Defmap))
    end.

%% Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it.
xa_mod_trait_exp_map(Body, Mname, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "trait") andalso
                al_pairp(al_cdr(F))) of
                true ->
                    xa_mod_trait_exp_map(
                        al_cdr(Body),
                        Mname,
                        xa_avl_put(
                            xa_mod_trait_decl_name(F, Mname),
                            xa_mod_trait_method_names(al_cdr(al_cdr(F)), Mname, nil),
                            Acc
                        )
                    );
                false -> xa_mod_trait_exp_map(al_cdr(Body), Mname, Acc)
            end
    end.

%% Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
%% declares, while an unexported trait and its methods stay private to the module.
xa_mod_add_trait_exports(Exps, Tmap, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Exps),
            Hit = xa_avl_get(E, Tmap),
            Nacc = case (Hit =:= nil orelse Hit =:= []) of
                true -> al_cons(E, Acc);
                false -> xa_rev_prepend(al_cdr(Hit), al_cons(E, Acc))
            end,
            xa_mod_add_trait_exports(al_cdr(Exps), Tmap, Nacc)
    end.

%% Registers generated `<struct>-<field>` and `<struct>-with-<field>` names in a module's definition table, stopping
%% at an improper tail so the field validator (not a car of a non-pair) reports a malformed field list.
xa_mod_add_struct_defs(Nstr, Fields, Defmap) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Defmap;
        false ->
            Fnm = string:lowercase(al_str(xa_mac_field_name(al_car(Fields)))),
            _Th1 = Defmap,
            _Th2 = xa_avl_put((Nstr ++ ("-" ++ Fnm)), true, _Th1),
            _Th3 = xa_avl_put((Nstr ++ ("-with-" ++ Fnm)), true, _Th2),
            xa_mod_add_struct_defs(Nstr, al_cdr(Fields), _Th3)
    end.

%% Registers generated `<variant>-<field>` accessor names in a module's definition table, stopping at an improper
%% tail so the post-expansion variant validator reports the malformed spec.
xa_mod_add_data_var_defs(Vname, Fspecs, Defmap) ->
    case (not (is_list(Fspecs) andalso Fspecs =/= [])) of
        true -> Defmap;
        false ->
            Fnm = string:lowercase(al_str(xa_mac_field_name(al_car(Fspecs)))),
            xa_mod_add_data_var_defs(Vname, al_cdr(Fspecs), xa_avl_put((Vname ++ ("-" ++ Fnm)), true, Defmap))
    end.

%% Registers ADT variant constructors, `<variant>-p` predicates, field accessors, and nullary/ctor tags for a module,
%% rejecting a `/` in a variant or field name (an improper variant list is left to the post-expansion `data` validator).
xa_mod_add_data_vars(Tname, Vars, Defmap, Adtset, Mname) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> al_cons(Defmap, Adtset);
        false ->
            V = al_car(Vars),
            Vsym = case is_atom(V) of
                true -> V;
                false -> case (is_list(V) andalso V =/= []) of
                    true -> al_car(V);
                    false -> nil
                end
            end,
            Vn = xa_mod_check_no_slash_sym(Vsym, ("variant of " ++ Tname)),
            Fspecs = case is_atom(V) of
                true -> nil;
                false -> al_cdr(V)
            end,
            _Fchk = xa_mod_chk_no_slash_names(Fspecs),
            D1 = xa_avl_put(Vn, true, xa_avl_put((Vn ++ "-p"), true, Defmap)),
            D2 = xa_mod_add_data_var_defs(Vn, Fspecs, D1),
            A1 = xa_avl_put(
                Vn,
                case (Fspecs =:= nil orelse Fspecs =:= []) of
                    true -> nullary;
                    false -> ctor
                end,
                Adtset
            ),
            xa_mod_add_data_vars(Tname, al_cdr(Vars), D2, A1, Mname)
    end.

%% Collects and validates bare symbol names from an `(export ...)` declaration inside a module.
xa_mod_add_exports_loop(Syms, Mname, Exps) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Exps;
        false ->
            Nm = xa_mod_check_no_slash_sym(al_car(Syms), ("export in module " ++ Mname)),
            xa_mod_add_exports_loop(al_cdr(Syms), Mname, al_cons(Nm, Exps))
    end.

%% Prescans a module body to seed `typmap` with all declared struct, data, and type alias arities so single-field structs resolve forward type references.
xa_mod_prescan_types(Body, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) of
                        true -> Hinfo = xa_parse_type_hdr(al_nth(1, F), "Type error"),
                        Tn = al_nth(0, Hinfo),
                        xa_mod_prescan_types(al_cdr(Body), xa_avl_put(Tn, al_nth(1, Hinfo), Acc));
                        false -> xa_mod_prescan_types(al_cdr(Body), Acc)
                    end;
                false -> xa_mod_prescan_types(al_cdr(Body), Acc)
            end
    end.

%% Rejects a module-level `type`/`struct`/`data` name that is empty, starts with `!`, or is a builtin type name
%% (`i64`, `str`, `t`, `any`, ...): flattening would rebind it to `<mod>/<name>` in every importer's annotations.
xa_mod_chk_type_name(Tname, Mname) ->
    case ((al_len(Tname) =:= 0) orelse
        (al_at(Tname, 0) =:= 33) orelse
        al_truthy(xa_builtin_type_name_p(Tname))) of
        true -> error(("Module error: cannot define builtin type name " ++ (Tname ++ (" in module " ++ Mname))));
        false -> true
    end.

%% Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise.
xa_mod_sym_list_len(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (not (al_car(Xs) =:= true))) of
            true -> xa_mod_sym_list_len(al_cdr(Xs), (Acc + 1));
            false -> -1
        end
    end.

%% Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil.
xa_mod_try_type_hdr(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= [])) andalso (not (Hdr =:= true))) of
        true -> al_cons(string:lowercase(al_str(Hdr)), 0);
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr))) andalso
            (not (al_car(Hdr) =:= true))) of
            true -> N = xa_mod_sym_list_len(al_cdr(Hdr), 0),
            case (N >= 0) of
                true -> al_cons(string:lowercase(al_str(al_car(Hdr))), N);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints.
xa_mod_prescan_types_safe(Body, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) of
                        true ->
                            Hi = xa_mod_try_type_hdr(al_nth(1, F)),
                            case (Hi =:= nil orelse Hi =:= []) of
                                true -> xa_mod_prescan_types_safe(al_cdr(Body), Acc);
                                false -> xa_mod_prescan_types_safe(al_cdr(Body), xa_avl_put(al_car(Hi), al_cdr(Hi), Acc))
                            end;
                        false -> xa_mod_prescan_types_safe(al_cdr(Body), Acc)
                    end;
                false -> xa_mod_prescan_types_safe(al_cdr(Body), Acc)
            end
    end.

%% Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items.
xa_mod_prescan_exp_syms(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false -> case ((is_list(Syms) andalso Syms =/= []) andalso is_atom(al_car(Syms))) of
            true -> xa_mod_prescan_exp_syms(al_cdr(Syms), xa_avl_put(string:lowercase(al_str(al_car(Syms))), true, Acc));
            false -> case (is_list(Syms) andalso Syms =/= []) of
                true -> xa_mod_prescan_exp_syms(al_cdr(Syms), Acc);
                false -> Acc
            end
        end
    end.

%% Walks a module body collecting all declared export names into an AVL set.
xa_mod_prescan_mod_exports(Body, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "export")) of
                true -> xa_mod_prescan_mod_exports(al_cdr(Body), xa_mod_prescan_exp_syms(al_cdr(F), Acc));
                false -> xa_mod_prescan_mod_exports(al_cdr(Body), Acc)
            end
    end.

%% Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses.
xa_mod_filter_exp_types(Ks, Typmap, Expset, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case (not al_null(xa_sb_has_p(K, Expset))) of
                true ->
                    xa_mod_filter_exp_types(
                        al_cdr(Ks),
                        Typmap,
                        Expset,
                        xa_avl_put(K, al_cdr(xa_avl_get(K, Typmap)), Acc)
                    );
                false -> xa_mod_filter_exp_types(al_cdr(Ks), Typmap, Expset, Acc)
            end
    end.

%% Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs.
xa_mod_prescan_mod_exptyps(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F)) andalso
                al_truthy(xa_proper_list_p(F))) of
                true ->
                    Mname = string:lowercase(al_str(al_nth(1, F))),
                    case (al_truthy(xa_mod_valid_name_p(Mname)) andalso al_null(xa_avl_get(Mname, Acc))) of
                        true ->
                            Body = al_cdr(al_cdr(F)),
                            Typs = xa_mod_prescan_types_safe(Body, nil),
                            Exps = xa_mod_prescan_mod_exports(Body, nil),
                            Exptyps = xa_mod_filter_exp_types(xa_avl_keys_stk([Typs], nil), Typs, Exps, nil),
                            xa_mod_prescan_mod_exptyps(al_cdr(Forms), xa_avl_put(Mname, Exptyps, Acc));
                        false -> xa_mod_prescan_mod_exptyps(al_cdr(Forms), Acc)
                    end;
                false -> xa_mod_prescan_mod_exptyps(al_cdr(Forms), Acc)
            end
    end.

%% Non-throwing option scan for `(import mod ...)` returning `(has-as has-only onlyset)` for field-type hints.
xa_mod_scan_imp_opts(Opts, Hasas, Hasonly, Onlyset) ->
    case al_null((is_list(Opts) andalso Opts =/= [])) of
        true -> [Hasas, Hasonly, Onlyset];
        false ->
            Kw = al_car(Opts),
            case (not is_atom(Kw)) of
                true -> [true, nil, nil];
                false ->
                    Ks = string:lowercase(al_str(Kw)),
                    case (Ks =:= ":as") of
                        true -> case al_pairp(al_cdr(Opts)) of
                            true -> xa_mod_scan_imp_opts(al_cdr(al_cdr(Opts)), true, Hasonly, Onlyset);
                            false -> [true, nil, nil]
                        end;
                        false -> case (Ks =:= ":only") of
                            true -> case (al_pairp(al_cdr(Opts)) andalso al_truthy(xa_proper_list_p(al_nth(1, Opts)))) of
                                true ->
                                    xa_mod_scan_imp_opts(
                                        al_cdr(al_cdr(Opts)),
                                        Hasas,
                                        true,
                                        xa_mod_prescan_exp_syms(al_nth(1, Opts), Onlyset)
                                    );
                                false -> [true, nil, nil]
                            end;
                            false -> [true, nil, nil]
                        end
                    end
            end
    end.

%% Copies exported type declarations from an unqualified imported module (optionally filtered by `:only`) into `stbl`.
xa_mod_put_imp_tdecls(Ks, Typmap, Hasonly, Onlyset, Stbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Stbl;
        false ->
            K = al_car(Ks),
            case (al_truthy(Hasonly) andalso al_null(xa_sb_has_p(K, Onlyset))) of
                true -> xa_mod_put_imp_tdecls(al_cdr(Ks), Typmap, Hasonly, Onlyset, Stbl);
                false ->
                    Ar = al_cdr(xa_avl_get(K, Typmap)),
                    xa_mod_put_imp_tdecls(
                        al_cdr(Ks),
                        Typmap,
                        Hasonly,
                        Onlyset,
                        xa_avl_put(("__typ_decl:" ++ K), [true, Ar, nil], Stbl)
                    )
            end
    end.

%% Updates a module body's field-type declaration table when an unqualified `(import mod ...)` brings types in scope.
xa_mod_scan_imp_decls(Impform, ModExptyps, Decls) ->
    case (al_truthy(xa_proper_list_p(Impform)) andalso
        al_pairp(al_cdr(Impform)) andalso
        is_atom(al_nth(1, Impform))) of
        true ->
            Tname = string:lowercase(al_str(al_nth(1, Impform))),
            Mhit = xa_avl_get(Tname, ModExptyps),
            case (Mhit =:= nil orelse Mhit =:= []) of
                true -> Decls;
                false ->
                    Opts = xa_mod_scan_imp_opts(al_cdr(al_cdr(Impform)), nil, nil, nil),
                    Hasas = al_nth(0, Opts),
                    Hasonly = al_nth(1, Opts),
                    Onlyset = al_nth(2, Opts),
                    Exptyps = al_cdr(Mhit),
                    case al_truthy(Hasas) of
                        true -> Decls;
                        false -> xa_mod_put_imp_tdecls(xa_avl_keys_stk([Exptyps], nil), Exptyps, Hasonly, Onlyset, Decls)
                    end
            end;
        false -> Decls
    end.

%% Scans a `module` body to collect exports, local defs, type arities, and ADT constructors while forbidding
%% nested modules and a `/` in a definition, type, trait, variant or field name.
xa_mod_scan_body(Body, Mname, Exps, Defmap, Typmap, Adtset, FieldDecls, ModExptyps) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> [lists:reverse(Exps), Defmap, Typmap, Adtset];
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> error("Module error: nested modules are not allowed");
                        false -> case (Hn =:= "import") of
                            true -> xa_mod_scan_body(
                                al_cdr(Body),
                                Mname,
                                Exps,
                                Defmap,
                                Typmap,
                                Adtset,
                                xa_mod_scan_imp_decls(F, ModExptyps, FieldDecls),
                                ModExptyps
                            );
                            false -> case (Hn =:= "export") of
                                true -> case al_null(xa_proper_list_p(F)) of
                                    true -> error(("Module error: invalid export form in module " ++ Mname));
                                    false ->
                                        xa_mod_scan_body(
                                            al_cdr(Body),
                                            Mname,
                                            xa_mod_add_exports_loop(al_cdr(F), Mname, Exps),
                                            Defmap,
                                            Typmap,
                                            Adtset,
                                            FieldDecls,
                                            ModExptyps
                                        )
                                end;
                                false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                    true -> Hdr = al_nth(1, F),
                                    Nm = case (is_list(Hdr) andalso Hdr =/= []) of
                                        true ->
                                            Hi = xa_parse_fn_hdr(Hdr, "Function error"),
                                            xa_mod_check_no_slash_sym(al_car(Hdr), (Hn ++ " in module " ++ Mname));
                                        false -> xa_mod_check_no_slash_sym(Hdr, (Hn ++ " in module " ++ Mname))
                                    end,
                                    xa_mod_scan_body(
                                        al_cdr(Body),
                                        Mname,
                                        Exps,
                                        xa_avl_put(Nm, true, Defmap),
                                        Typmap,
                                        Adtset,
                                        FieldDecls,
                                        ModExptyps
                                    );
                                    false -> case (Hn =:= "defmacro") of
                                        true -> Nm_1 = xa_mod_check_no_slash_sym(al_nth(1, F), (Hn ++ " in module " ++ Mname)),
                                        xa_mod_scan_body(
                                            al_cdr(Body),
                                            Mname,
                                            Exps,
                                            xa_avl_put(Nm_1, true, Defmap),
                                            Typmap,
                                            Adtset,
                                            FieldDecls,
                                            ModExptyps
                                        );
                                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                            true -> case al_null(al_pairp(al_cdr(F))) of
                                                true -> error(("Module error: invalid struct in module " ++ Mname));
                                                false ->
                                                    Hinfo = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                                                    Sname = al_nth(0, Hinfo),
                                                    _Chk = case (string_find(Sname, "/", 0) >= 0) of
                                                        true -> error(("Module error: struct name cannot contain '/': " ++ Sname));
                                                        false -> true
                                                    end,
                                                    _Bchk = xa_mod_chk_type_name(Sname, Mname),
                                                    _Pchk = case al_truthy(xa_proper_list_p(F)) of
                                                        true -> true;
                                                        false -> error("Struct error: malformed struct form")
                                                    end,
                                                    Mp = xa_split_mod_prefix(Sname),
                                                    Tpset = xa_str_list_to_avl(al_nth(2, Hinfo), nil),
                                                    Stbl = xa_mod_put_tdecls(xa_avl_keys_stk([Typmap], nil), Typmap, FieldDecls),
                                                    Fields = xa_mac_struct_fields_in_with(F, Stbl, Tpset),
                                                    _Fchk = xa_mod_chk_no_slash_names(Fields),
                                                    D0 = xa_avl_put(
                                                        Sname,
                                                        true,
                                                        xa_avl_put(("make-" ++ Sname), true, xa_avl_put((Sname ++ "-p"), true, Defmap))
                                                    ),
                                                    D1 = xa_mod_add_struct_defs(Sname, Fields, D0),
                                                    xa_mod_scan_body(
                                                        al_cdr(Body),
                                                        Mname,
                                                        Exps,
                                                        D1,
                                                        xa_avl_put(Sname, al_nth(1, Hinfo), Typmap),
                                                        Adtset,
                                                        FieldDecls,
                                                        ModExptyps
                                                    )
                                            end;
                                            false -> case (Hn =:= "data") of
                                                true -> case al_null(al_pairp(al_cdr(F))) of
                                                    true -> error(("Module error: invalid data type in module " ++ Mname));
                                                    false ->
                                                        Hinfo_1 = xa_parse_type_hdr(al_nth(1, F), "Data error"),
                                                        Tname = al_nth(0, Hinfo_1),
                                                        _Chk_1 = case (string_find(Tname, "/", 0) >= 0) of
                                                            true -> error(("Module error: data name cannot contain '/': " ++ Tname));
                                                            false -> true
                                                        end,
                                                        _Bchk_1 = xa_mod_chk_type_name(Tname, Mname),
                                                        D0_1 = xa_avl_put(Tname, true, xa_avl_put((Tname ++ "-p"), true, Defmap)),
                                                        Res = xa_mod_add_data_vars(Tname, al_cdr(al_cdr(F)), D0_1, Adtset, Mname),
                                                        xa_mod_scan_body(
                                                            al_cdr(Body),
                                                            Mname,
                                                            Exps,
                                                            al_car(Res),
                                                            xa_avl_put(Tname, al_nth(1, Hinfo_1), Typmap),
                                                            al_cdr(Res),
                                                            FieldDecls,
                                                            ModExptyps
                                                        )
                                                end;
                                                false -> case (Hn =:= "type") of
                                                    true -> case (al_null(xa_proper_list_p(F)) orelse (not (xa_list_len(F) =:= 3))) of
                                                        true -> error("Type error: expected (type Name Target)");
                                                        false ->
                                                            Hinfo_2 = xa_parse_type_hdr(al_nth(1, F), "Type error"),
                                                            Tname_1 = al_nth(0, Hinfo_2),
                                                            _Chk_2 = case (string_find(Tname_1, "/", 0) >= 0) of
                                                                true -> error(("Module error: type alias name cannot contain '/': " ++ Tname_1));
                                                                false -> true
                                                            end,
                                                            _Bchk_2 = xa_mod_chk_type_name(Tname_1, Mname),
                                                            xa_mod_scan_body(
                                                                al_cdr(Body),
                                                                Mname,
                                                                Exps,
                                                                xa_avl_put(Tname_1, true, Defmap),
                                                                xa_avl_put(Tname_1, al_nth(1, Hinfo_2), Typmap),
                                                                Adtset,
                                                                FieldDecls,
                                                                ModExptyps
                                                            )
                                                    end;
                                                    false -> case (Hn =:= "trait") of
                                                        true -> xa_mod_scan_body(
                                                            al_cdr(Body),
                                                            Mname,
                                                            Exps,
                                                            xa_mod_add_trait_defs(
                                                                al_cons(xa_mod_trait_decl_name(F, Mname), xa_mod_trait_method_names(al_cdr(al_cdr(F)), Mname, nil)),
                                                                Defmap
                                                            ),
                                                            xa_trat_mod_assoc_types(F, Typmap),
                                                            Adtset,
                                                            FieldDecls,
                                                            ModExptyps
                                                        );
                                                        false -> xa_mod_scan_body(al_cdr(Body), Mname, Exps, Defmap, Typmap, Adtset, FieldDecls, ModExptyps)
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_mod_scan_body(al_cdr(Body), Mname, Exps, Defmap, Typmap, Adtset, FieldDecls, ModExptyps)
            end
    end.

%% Verifies every symbol listed in `(export ...)` is actually defined in the module and builds its export AVL set.
xa_mod_verify_exports(Exps, Defmap, Mname, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> Acc;
        false ->
            E = al_car(Exps),
            case al_null(xa_sb_has_p(E, Defmap)) of
                true -> error(("Module error: exported symbol " ++ (E ++ (" is not defined in module " ++ Mname))));
                false -> xa_mod_verify_exports(al_cdr(Exps), Defmap, Mname, xa_avl_put(E, true, Acc))
            end
    end.

%% Collects the set of `defmacro` names defined inside a module body for import-clash and hygiene checks.
xa_mod_macro_names(Body, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "defmacro") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F))) of
                true -> xa_mod_macro_names(al_cdr(Body), xa_avl_put(string:lowercase(al_str(al_nth(1, F))), true, Acc));
                false -> xa_mod_macro_names(al_cdr(Body), Acc)
            end
    end.

%% Pass 1 of module expansion: registers all module interfaces (exports/defs/types/ADTs/macros) and top-level symbols.
xa_mod_collect_loop(Forms, Modmap, Topdefs, Toptypes, Topadt, GlobalDecls, ModExptyps) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [Modmap, Topdefs, Toptypes, Topadt];
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> case (al_null(xa_proper_list_p(F)) orelse
                            al_null(al_pairp(al_cdr(F))) orelse
                            al_null(is_atom(al_nth(1, F)))) of
                            true -> error("Module error: expected (module name ...)");
                            false ->
                                Mname = string:lowercase(al_str(al_nth(1, F))),
                                case al_null(xa_mod_valid_name_p(Mname)) of
                                    true -> error(("Module error: invalid module name " ++ al_str(al_nth(1, F))));
                                    false -> case (not al_null(xa_sb_has_p(Mname, Modmap))) of
                                        true -> error(("Module error: duplicate module " ++ Mname));
                                        false -> Pretyps = xa_mod_prescan_types(al_cdr(al_cdr(F)), nil),
                                        Sc = xa_mod_scan_body(al_cdr(al_cdr(F)), Mname, nil, nil, Pretyps, nil, GlobalDecls, ModExptyps),
                                        Exps = xa_mod_add_trait_exports(al_nth(0, Sc), xa_mod_trait_exp_map(al_cdr(al_cdr(F)), Mname, nil), nil),
                                        Defmap = al_nth(1, Sc),
                                        Typmap = al_nth(2, Sc),
                                        Adtset = al_nth(3, Sc),
                                        Expmap = xa_mod_verify_exports(Exps, Defmap, Mname, nil),
                                        Mrec = [Expmap, Defmap, Typmap, Adtset, xa_mod_macro_names(al_cdr(al_cdr(F)), nil)],
                                        xa_mod_collect_loop(
                                            al_cdr(Forms),
                                            xa_avl_put(Mname, Mrec, Modmap),
                                            Topdefs,
                                            Toptypes,
                                            Topadt,
                                            GlobalDecls,
                                            ModExptyps
                                        )
                                    end
                                end
                        end;
                        false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                            true -> Hdr = al_nth(1, F),
                            Nm = case (is_list(Hdr) andalso Hdr =/= []) of
                                true ->
                                    Hi = xa_parse_fn_hdr(Hdr, "Function error"),
                                    xa_mod_check_no_slash_sym(al_car(Hdr), Hn);
                                false -> xa_mod_check_no_slash_sym(Hdr, Hn)
                            end,
                            xa_mod_collect_loop(
                                al_cdr(Forms),
                                Modmap,
                                xa_avl_put(Nm, true, Topdefs),
                                Toptypes,
                                Topadt,
                                GlobalDecls,
                                ModExptyps
                            );
                            false -> case (Hn =:= "defmacro") of
                                true -> Nm_1 = xa_mod_check_no_slash_sym(al_nth(1, F), Hn),
                                xa_mod_collect_loop(
                                    al_cdr(Forms),
                                    Modmap,
                                    xa_avl_put(Nm_1, true, Topdefs),
                                    Toptypes,
                                    Topadt,
                                    GlobalDecls,
                                    ModExptyps
                                );
                                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                    true -> Hinfo = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                                    Sname = al_nth(0, Hinfo),
                                    _Chk = case (string_find(Sname, "/", 0) >= 0) of
                                        true -> error(("Module error: identifier cannot contain '/': " ++ Sname));
                                        false -> true
                                    end,
                                    xa_mod_collect_loop(
                                        al_cdr(Forms),
                                        Modmap,
                                        Topdefs,
                                        xa_avl_put(Sname, al_nth(1, Hinfo), Toptypes),
                                        Topadt,
                                        GlobalDecls,
                                        ModExptyps
                                    );
                                    false -> case (Hn =:= "data") of
                                        true -> Hinfo_1 = xa_parse_type_hdr(al_nth(1, F), "Data error"),
                                        Tname = al_nth(0, Hinfo_1),
                                        _Chk_1 = case (string_find(Tname, "/", 0) >= 0) of
                                            true -> error(("Module error: identifier cannot contain '/': " ++ Tname));
                                            false -> true
                                        end,
                                        Res = xa_mod_add_data_vars(Tname, al_cdr(al_cdr(F)), Topdefs, Topadt, ""),
                                        xa_mod_collect_loop(
                                            al_cdr(Forms),
                                            Modmap,
                                            al_car(Res),
                                            xa_avl_put(Tname, al_nth(1, Hinfo_1), Toptypes),
                                            al_cdr(Res),
                                            GlobalDecls,
                                            ModExptyps
                                        );
                                        false -> case (Hn =:= "type") of
                                            true -> case (al_null(xa_proper_list_p(F)) orelse (not (xa_list_len(F) =:= 3))) of
                                                true -> error("Type error: expected (type Name Target)");
                                                false ->
                                                    Hinfo_2 = xa_parse_type_hdr(al_nth(1, F), "Type error"),
                                                    Tname_1 = al_nth(0, Hinfo_2),
                                                    _Chk_2 = case (string_find(Tname_1, "/", 0) >= 0) of
                                                        true -> error(("Module error: identifier cannot contain '/': " ++ Tname_1));
                                                        false -> true
                                                    end,
                                                    xa_mod_collect_loop(
                                                        al_cdr(Forms),
                                                        Modmap,
                                                        Topdefs,
                                                        xa_avl_put(Tname_1, al_nth(1, Hinfo_2), Toptypes),
                                                        Topadt,
                                                        GlobalDecls,
                                                        ModExptyps
                                                    )
                                            end;
                                            false -> xa_mod_collect_loop(al_cdr(Forms), Modmap, Topdefs, Toptypes, Topadt, GlobalDecls, ModExptyps)
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_mod_collect_loop(al_cdr(Forms), Modmap, Topdefs, Toptypes, Topadt, GlobalDecls, ModExptyps)
            end
    end.

%% Validates an `:only (...)` import list against the target module's export table.
xa_mod_parse_only_list(Syms, Tname, Expmap, Onlyset) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Onlyset;
        false ->
            S = xa_mod_check_no_slash_sym(al_car(Syms), (":only import of " ++ Tname)),
            case al_null(xa_sb_has_p(S, Expmap)) of
                true -> error(("Module error: symbol " ++ (S ++ (" is not exported by module " ++ Tname))));
                false -> xa_mod_parse_only_list(al_cdr(Syms), Tname, Expmap, xa_avl_put(S, true, Onlyset))
            end
    end.

%% Parses `:as <alias>` and `:only (...)` clauses on an `(import ...)` declaration, rejecting duplicates or
%% unknown options.
xa_mod_parse_imp_opts(Opts, Tname, Expmap, Alias, Onlyset, Hasonly) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> [Alias, Onlyset, Hasonly];
        false ->
            Kw = al_car(Opts),
            case al_null(is_atom(Kw)) of
                true -> error(("Module error: invalid import option in import of " ++ Tname));
                false ->
                    Ks = string:lowercase(al_str(Kw)),
                    case (Ks =:= ":as") of
                        true -> case (not (Alias =:= nil orelse Alias =:= [])) of
                            true -> error(("Module error: duplicate :as option in import of " ++ Tname));
                            false -> case (al_null(al_pairp(al_cdr(Opts))) orelse al_null(is_atom(al_nth(1, Opts)))) of
                                true -> error(("Module error: invalid :as option in import of " ++ Tname));
                                false -> Al = string:lowercase(al_str(al_nth(1, Opts))),
                                case al_null(xa_mod_valid_seg_p(Al)) of
                                    true -> error(("Module error: invalid import alias " ++ al_str(al_nth(1, Opts))));
                                    false -> xa_mod_parse_imp_opts(al_cdr(al_cdr(Opts)), Tname, Expmap, Al, Onlyset, Hasonly)
                                end
                            end
                        end;
                        false -> case (Ks =:= ":only") of
                            true -> case (al_truthy(Hasonly) orelse
                                al_null(al_pairp(al_cdr(Opts))) orelse
                                al_null(xa_proper_list_p(al_nth(1, Opts)))) of
                                true -> error(("Module error: invalid :only option in import of " ++ Tname));
                                false ->
                                    Os = xa_mod_parse_only_list(al_nth(1, Opts), Tname, Expmap, nil),
                                    xa_mod_parse_imp_opts(al_cdr(al_cdr(Opts)), Tname, Expmap, Alias, Os, true)
                            end;
                            false -> error(("Module error: unknown import option " ++ Ks))
                        end
                    end
            end
    end.

%% Binds unqualified imported names, rejecting conflicts with module-local or top-level definitions (deferred in
%% isolated Phase-1 XIF discovery where an unknown sibling type may still be provisional), imported macros, or
%% other imports.
xa_mod_bind_unqual_keys(Keys, Tname, Curmod, Localdefs, Unqual, Macset, Partial) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Unqual;
        false ->
            K = al_car(Keys),
            case ((Partial =:= nil orelse Partial =:= []) andalso
                (not (Curmod =:= nil orelse Curmod =:= [])) andalso
                (not al_null(xa_sb_has_p(K, Localdefs)))) of
                true -> error(("Module error: ambiguous import of " ++ (K ++ (" conflicts with local definition in " ++ Curmod))));
                false ->
                    _Mclash = case ((not (Partial =:= nil orelse Partial =:= [])) orelse
                        (not (Curmod =:= nil orelse Curmod =:= [])) orelse
                        al_null(xa_sb_has_p(K, Localdefs))) of
                        true -> true;
                        false -> case (not al_null(xa_sb_has_p(K, Macset))) of
                            true -> error(("Module error: local definition of " ++ (K ++ (" conflicts with imported macro " ++ (Tname ++ ("/" ++ K))))));
                            false -> error(("Module error: top-level definition of " ++ (K ++ (" conflicts with imported " ++ (Tname ++ ("/" ++ K))))))
                        end
                    end,
                    Prev = xa_avl_get(K, Unqual),
                    Nq = (Tname ++ ("/" ++ K)),
                    case ((not (Prev =:= nil orelse Prev =:= [])) andalso (not (al_cdr(al_cdr(Prev)) =:= Nq))) of
                        true -> error(("Module error: ambiguous unqualified import of " ++ (K ++ (" from " ++ (al_car(al_cdr(Prev)) ++ (" and " ++ Tname))))));
                        false ->
                            xa_mod_bind_unqual_keys(
                                al_cdr(Keys),
                                Tname,
                                Curmod,
                                Localdefs,
                                xa_avl_put(K, al_cons(Tname, Nq), Unqual),
                                Macset,
                                Partial
                            )
                    end
            end
    end.

%% Copies all keys from an AVL set `ks` into `dst` (used to union repeated `:as` `:only` import sets).
xa_mod_avl_union(Ks, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xa_mod_avl_union(al_cdr(Ks), xa_avl_put(al_car(Ks), true, Dst))
    end.

%% Parses `:as <alias>` and `:only (...)` options on a deferred Phase-1 sibling `(import ...)` without validating export membership yet.
xa_mod_parse_deferred_imp_opts(Opts, Tname, Alias, Hasonly) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> Alias;
        false ->
            Kw = al_car(Opts),
            case al_null(is_atom(Kw)) of
                true -> error(("Module error: invalid import option in import of " ++ Tname));
                false ->
                    Ks = string:lowercase(al_str(Kw)),
                    case (Ks =:= ":as") of
                        true -> case (not (Alias =:= nil orelse Alias =:= [])) of
                            true -> error(("Module error: duplicate :as option in import of " ++ Tname));
                            false -> case (al_null(al_pairp(al_cdr(Opts))) orelse al_null(is_atom(al_nth(1, Opts)))) of
                                true -> error(("Module error: invalid :as option in import of " ++ Tname));
                                false -> Al = string:lowercase(al_str(al_nth(1, Opts))),
                                case al_null(xa_mod_valid_seg_p(Al)) of
                                    true -> error(("Module error: invalid import alias " ++ al_str(al_nth(1, Opts))));
                                    false -> xa_mod_parse_deferred_imp_opts(al_cdr(al_cdr(Opts)), Tname, Al, Hasonly)
                                end
                            end
                        end;
                        false -> case (Ks =:= ":only") of
                            true -> case (al_truthy(Hasonly) orelse
                                al_null(al_pairp(al_cdr(Opts))) orelse
                                al_null(xa_proper_list_p(al_nth(1, Opts)))) of
                                true -> error(("Module error: invalid :only option in import of " ++ Tname));
                                false -> xa_mod_parse_deferred_imp_opts(al_cdr(al_cdr(Opts)), Tname, Alias, true)
                            end;
                            false -> error(("Module error: unknown import option " ++ Ks))
                        end
                    end
            end
    end.

%% Processes one `(import mod [:as alias] [:only ...])` form, validating module existence and updating
%% alias/unqualified maps.
xa_mod_process_import(Impform, Curmod, Localdefs, Unqual, Aliases, Modmap, Partial) ->
    case (al_null(xa_proper_list_p(Impform)) orelse
        al_null(al_pairp(al_cdr(Impform))) orelse
        al_null(is_atom(al_nth(1, Impform)))) of
        true -> error("Module error: invalid import declaration");
        false ->
            Tname = string:lowercase(al_str(al_nth(1, Impform))),
            case al_null(xa_mod_valid_name_p(Tname)) of
                true -> error(("Module error: invalid module name " ++ al_str(al_nth(1, Impform))));
                false -> case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso (Tname =:= Curmod)) of
                    true -> error(("Module error: module cannot import itself: " ++ Curmod));
                    false -> Mhit = xa_avl_get(Tname, Modmap),
                    case (Mhit =:= nil orelse Mhit =:= []) of
                        true ->
                            case (Partial =:= nil orelse Partial =:= []) of
                                true -> error(("Module error: unknown module " ++ Tname));
                                false ->
                                    Alias = xa_mod_parse_deferred_imp_opts(al_cdr(al_cdr(Impform)), Tname, nil, nil),
                                    Apfx = case (Alias =:= nil orelse Alias =:= []) of
                                        true -> Tname;
                                        false -> Alias
                                    end,
                                    Aprev = xa_avl_get(Apfx, Aliases),
                                    case ((not (Aprev =:= nil orelse Aprev =:= [])) andalso (not (al_car(al_cdr(Aprev)) =:= Tname))) of
                                        true -> error(("Module error: duplicate import alias " ++ Apfx));
                                        false -> al_cons(Unqual, xa_avl_put(Apfx, [Tname, nil, nil, true], Aliases))
                                    end
                            end;
                        false ->
                            Mrec = al_cdr(Mhit),
                            Expmap = al_nth(0, Mrec),
                            Opts = xa_mod_parse_imp_opts(al_cdr(al_cdr(Impform)), Tname, Expmap, nil, nil, nil),
                            Alias_1 = al_nth(0, Opts),
                            Onlyset = al_nth(1, Opts),
                            Hasonly = al_nth(2, Opts),
                            Allowed = case al_truthy(Hasonly) of
                                true -> Onlyset;
                                false -> Expmap
                            end,
                            Qallowed = case (Alias_1 =:= nil orelse Alias_1 =:= []) of
                                true -> Expmap;
                                false -> Allowed
                            end,
                            Apfx_1 = case (Alias_1 =:= nil orelse Alias_1 =:= []) of
                                true -> Tname;
                                false -> Alias_1
                            end,
                            Aprev_1 = xa_avl_get(Apfx_1, Aliases),
                            case ((not (Aprev_1 =:= nil orelse Aprev_1 =:= [])) andalso
                                (not (al_car(al_cdr(Aprev_1)) =:= Tname))) of
                                true -> error(("Module error: duplicate import alias " ++ Apfx_1));
                                false ->
                                    Mqallowed = case (Aprev_1 =:= nil orelse Aprev_1 =:= []) of
                                        true -> Qallowed;
                                        false -> xa_mod_avl_union(xa_avl_keys_stk([al_nth(1, al_cdr(Aprev_1))], nil), Qallowed)
                                    end,
                                    Naliases = xa_avl_put(Apfx_1, [Tname, Mqallowed, Expmap], Aliases),
                                    case (Alias_1 =:= nil orelse Alias_1 =:= []) of
                                        true ->
                                            Keys = xa_avl_keys_stk([Allowed], nil),
                                            Nunqual = xa_mod_bind_unqual_keys(Keys, Tname, Curmod, Localdefs, Unqual, al_nth(4, Mrec), Partial),
                                            al_cons(Nunqual, Naliases);
                                        false -> al_cons(Unqual, Naliases)
                                    end
                            end
                    end
                end
            end
    end.

%% Tests whether a module exports a declared `struct` or `data` type of the given name.
xa_mod_is_exported_type_p(Tmod, Nm, Modmap) ->
    Mhit = xa_avl_get(Tmod, Modmap),
    case (Mhit =:= nil orelse Mhit =:= []) of
        true -> nil;
        false ->
            Mrec = al_cdr(Mhit),
            ((not al_null(xa_sb_has_p(Nm, al_nth(0, Mrec)))) andalso
                (not al_null(xa_sb_has_p(Nm, al_nth(2, Mrec)))))
    end.

%% Looks up the generic type-parameter arity of an exported type in another module, or nil if not exported.
xa_mod_exported_type_arity(Tmod, Nm, Modmap) ->
    Mhit = xa_avl_get(Tmod, Modmap),
    case (Mhit =:= nil orelse Mhit =:= []) of
        true -> nil;
        false ->
            Mrec = al_cdr(Mhit),
            case al_null(xa_sb_has_p(Nm, al_nth(0, Mrec))) of
                true -> nil;
                false ->
                    Thit = xa_avl_get(Nm, al_nth(2, Mrec)),
                    case (Thit =:= nil orelse Thit =:= []) of
                        true -> nil;
                        false -> al_cdr(Thit)
                    end
            end
    end.

%% Tests whether a name is recorded as a nullary ADT variant constructor in an `adtset` table.
xa_mod_is_nullary_adt_p(Nm, Adtset) ->
    Hit = xa_avl_get(Nm, Adtset),
    ((not (Hit =:= nil orelse Hit =:= [])) andalso (al_cdr(Hit) =:= nullary)).

%% Checks whether an unqualified name resolves to a local or imported nullary ADT variant (rather than a
%% pattern variable).
xa_mod_is_adt_ctor_p(Nm, Unqual, Env) ->
    Curmod = al_nth(0, Env),
    Adtset = al_nth(3, Env),
    Modmap = al_nth(6, Env),
    case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso
        al_truthy(xa_mod_is_nullary_adt_p(Nm, Adtset))) of
        true -> true;
        false ->
            Uhit = xa_avl_get(Nm, Unqual),
            case (Uhit =:= nil orelse Uhit =:= []) of
                true -> nil;
                false ->
                    Tmod = al_car(al_cdr(Uhit)),
                    Mhit = xa_avl_get(Tmod, Modmap),
                    case (Mhit =:= nil orelse Mhit =:= []) of
                        true -> nil;
                        false ->
                            Mrec = al_cdr(Mhit),
                            case (not al_null(xa_sb_has_p(Nm, al_nth(0, Mrec)))) of
                                true ->
                                    xa_mod_is_nullary_adt_p(Nm, al_nth(3, Mrec));
                                false -> nil
                            end
                    end
            end
    end.

%% Resolves and qualifies a symbol reference (value or type) against lexical scope, aliases, local defs, and imports.
xa_mod_rw_sym(S, Lex, Istype, Env) ->
    case al_null(is_atom(S)) of
        true -> S;
        false ->
            Nm = string:lowercase(al_str(S)),
            case ((Nm =:= "/") orelse (Nm =:= "fx/") orelse (Nm =:= "f64/")) of
                true -> S;
                false -> case ((Istype =:= nil orelse Istype =:= []) andalso (not al_null(xa_sb_has_p(Nm, Lex)))) of
                    true -> S;
                    false -> case (al_truthy(Istype) andalso (not al_null(xa_sb_has_p(Nm, Lex)))) of
                        true -> S;
                        false -> Curmod = al_nth(0, Env),
                        Defmap = al_nth(1, Env),
                        Typmap = al_nth(2, Env),
                        Unqual = al_nth(4, Env),
                        Aliases = al_nth(5, Env),
                        Modmap = al_nth(6, Env),
                        Sl = xa_mod_last_slash(Nm, 0, -1),
                        case (Sl >= 0) of
                            true -> Pfx = al_sub(Nm, 0, Sl),
                            Mem = al_sub(Nm, (Sl + 1), al_len(Nm)),
                            case ((al_len(Pfx) =:= 0) orelse (al_len(Mem) =:= 0)) of
                                true -> error(("Module error: invalid qualified symbol " ++ Nm));
                                false ->
                                    Ahit = xa_avl_get(Pfx, Aliases),
                                    case (Ahit =:= nil orelse Ahit =:= []) of
                                        true ->
                                            Mhit = xa_avl_get(Pfx, Modmap),
                                            case (Mhit =:= nil orelse Mhit =:= []) of
                                                true -> error(("Module error: undefined alias " ++ (Pfx ++ (" in " ++ Nm))));
                                                false -> case al_null(xa_sb_has_p(Mem, al_nth(0, al_cdr(Mhit)))) of
                                                    true -> error(("Module error: symbol " ++ (Mem ++ (" is not exported by module " ++ Pfx))));
                                                    false -> error(("Module error: module " ++ (Pfx ++ (" is not imported for " ++ Nm))))
                                                end
                                            end;
                                        false ->
                                            Rec = al_cdr(Ahit),
                                            Tm = al_nth(0, Rec),
                                            case (al_pairp(al_cdr(al_cdr(al_cdr(Rec)))) andalso al_truthy(al_nth(3, Rec))) of
                                                true -> al_sym((Tm ++ ("/" ++ Mem)));
                                                false -> case al_null(xa_sb_has_p(Mem, al_nth(2, Rec))) of
                                                    true -> error(("Module error: symbol " ++ (Mem ++ (" is not exported by module " ++ Tm))));
                                                    false -> case al_null(xa_sb_has_p(Mem, al_nth(1, Rec))) of
                                                        true -> error(("Module error: symbol " ++ (Mem ++ (" is not imported from module " ++ Tm))));
                                                        false -> al_sym((Tm ++ ("/" ++ Mem)))
                                                    end
                                                end
                                            end
                                    end
                            end;
                            false -> case al_truthy(Istype) of
                                true -> case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso (not al_null(xa_sb_has_p(Nm, Typmap)))) of
                                    true -> al_sym((Curmod ++ ("/" ++ Nm)));
                                    false ->
                                        Uhit = xa_avl_get(Nm, Unqual),
                                        case ((not (Uhit =:= nil orelse Uhit =:= [])) andalso
                                            al_truthy(xa_mod_is_exported_type_p(al_car(al_cdr(Uhit)), Nm, Modmap))) of
                                            true -> al_sym(al_cdr(al_cdr(Uhit)));
                                            false -> S
                                        end
                                end;
                                false -> case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso (not al_null(xa_sb_has_p(Nm, Defmap)))) of
                                    true -> al_sym((Curmod ++ ("/" ++ Nm)));
                                    false -> Uhit_1 = xa_avl_get(Nm, Unqual),
                                    case (not (Uhit_1 =:= nil orelse Uhit_1 =:= [])) of
                                        true -> al_sym(al_cdr(al_cdr(Uhit_1)));
                                        false -> S
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Explicit-stack helper qualifying all sub-expressions inside a compound type annotation during module rewriting.
xa_mod_rw_type_list(Xs, Tpset, Env, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_mod_rw_type_cont(nil, Tpset, Env, Kstk);
        false -> xa_mod_rw_type_eval(al_car(Xs), Tpset, Env, al_cons([0, nil, al_cdr(Xs)], Kstk))
    end.

%% Qualifies user-defined type names inside a type expression while preserving `!T` unique annotations and
%% type parameters.
xa_mod_rw_type_eval(Texpr, Tpset, Env, Kstk) ->
    case is_atom(Texpr) of
        true -> S = al_str(Texpr),
        case ((al_len(S) > 1) andalso ((al_at(S, 0) =:= 33) orelse (al_at(S, 0) =:= 38))) of
            true -> xa_mod_rw_type_cont(xa_nt_mod_rw_prefixed(Texpr, Tpset, Env), Tpset, Env, Kstk);
            false -> xa_mod_rw_type_cont(xa_mod_rw_sym(Texpr, Tpset, true, Env), Tpset, Env, Kstk)
        end;
        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
            is_atom(al_car(Texpr)) andalso
            (string:lowercase(al_str(al_car(Texpr))) =:= "dyn") andalso
            al_pairp(al_cdr(Texpr)) andalso
            al_null(al_cdr(al_cdr(Texpr)))) of
            true -> xa_mod_rw_type_cont(
                [al_car(Texpr), xa_mod_rw_dyn_spec(al_nth(1, Texpr), Tpset, Env)],
                Tpset,
                Env,
                Kstk
            );
            false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso al_truthy(xa_proper_list_p(Texpr))) of
                true -> xa_mod_rw_type_list(Texpr, Tpset, Env, Kstk);
                false -> xa_mod_rw_type_cont(Texpr, Tpset, Env, Kstk)
            end
        end
    end.

%% Qualifies a `dyn` spec (Wave-T18): the trait name resolves like an impl header's trait, and the argument
%% types (effect arguments stay as written) through the type scope.
xa_mod_rw_dyn_spec(Spec, Tpset, Env) ->
    case is_atom(Spec) of
        true -> xa_mod_rw_sym(Spec, nil, nil, Env);
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            al_truthy(xa_proper_list_p(Spec)) andalso
            is_atom(al_car(Spec))) of
            true -> al_cons(xa_mod_rw_sym(al_car(Spec), nil, nil, Env), xa_mod_rw_type_all(al_cdr(Spec), Tpset, Env, nil));
            false -> Spec
        end
    end.

%% Continuation step of `xa-mod-rw-type-eval` rebuilding rewritten compound type lists.
xa_mod_rw_type_cont(Val, Tpset, Env, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Ndone = al_cons(Val, al_nth(1, Fr)),
            Todo = al_nth(2, Fr),
            case (Todo =:= nil orelse Todo =:= []) of
                true -> xa_mod_rw_type_cont(lists:reverse(Ndone), Tpset, Env, Rem);
                false -> xa_mod_rw_type_eval(al_car(Todo), Tpset, Env, al_cons([0, Ndone, al_cdr(Todo)], Rem))
            end
    end.

%% Entry point qualifying module-scoped type references in a surface type annotation written outside any lexical
%% scope (a top-level `type`, an `impl` header); a refinement spec's predicates see only its binder.
xa_mod_rw_type(Texpr, Tpset, Env) ->
    xa_mod_rw_type_lex(Texpr, Tpset, Env, nil).

%% `xa-mod-rw-type` for an annotation written inside lexical scope `lex`: a refinement spec's predicates are qualified
%% as expressions with `lex` and the spec binder in scope, so a predicate naming a parameter or enclosing local that
%% shares a module helper's name keeps reading that local instead of becoming the helper. A spec is read through the
%% nullable `(? T)` and multi-value `(values T ...)` wrappers, the field types of a `(record ...)` and the key and element
%% types of a container the desugaring reads it through (`xa-mod-rw-wrap-types`, `xa-mod-rw-rec-items`,
%% `xa-mod-ctr-type-p`): qualified there as a plain type, `(? (i64 p (pos-p p)))`, `(record (:port (i64 p (pos-p p))))`
%% or `(vec (i64 p (pos-p p)))` left the module helper `pos-p` bare, unbound, or silently the top-level `pos-p` of the
%% same name.
xa_mod_rw_type_lex(Texpr, Tpset, Env, Lex) ->
    case al_truthy(xa_mod_wrap_type_p(Texpr)) of
        true -> al_cons(al_car(Texpr), xa_mod_rw_wrap_types(al_cdr(Texpr), Tpset, Env, Lex, nil));
        false -> case al_truthy(xa_rec_type_p(Texpr)) of
            true -> al_cons(al_car(Texpr), xa_mod_rw_rec_items(al_cdr(Texpr), Tpset, Env, Lex, nil));
            false -> case al_truthy(xa_mod_ctr_type_p(Texpr, Env)) of
                true -> al_cons(xa_mod_rw_type_eval(al_car(Texpr), Tpset, Env, nil), xa_mod_rw_wrap_types(al_cdr(Texpr), Tpset, Env, Lex, nil));
                false -> case al_truthy(xa_mod_rspec_shape_p(Texpr)) of
                    true -> xa_mod_rw_rtype(Texpr, Tpset, Env, Lex);
                    false -> xa_mod_rw_type_eval(Texpr, Tpset, Env, nil)
                end
            end
        end
    end.

%% True for a container annotation whose key and element types may carry refinement specs (`xa-ref-ctr-parts`): a
%% `list`, `vec`, `pvec` or `map` form, unique or length-indexed, whose head names no type the module sees.
xa_mod_ctr_type_p(Texpr, Env) ->
    ((not al_null(xa_ref_ctr_parts(Texpr, nil))) andalso
        al_null(xa_mod_type_arity(al_car(Texpr), Env))).

%% True for a container annotation (`xa-mod-ctr-type-p`) whose key or element types reach an inline refinement spec
%% (`xa-mod-rspec-kind` 2) through `(? T)` wrappers, inline record fields and nested containers, the leaves the element
%% checks read (`xa-ref-spec-leaves`): `-> (vec (i64 p (> p (len result))))` is that container type, its spec reading
%% `result`, while `-> (vec (non-empty result))` stays a `(T pred)` return.
xa_mod_ctr_spec_p(Texpr, Tpset, Env) ->
    case al_truthy(xa_mod_ctr_type_p(Texpr, Env)) of
        true ->
            xa_mod_spec_leaf_p(al_cdr(Texpr), Tpset, Env, 0);
        false -> nil
    end.

%% Worklist worker of `xa-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (nil past it).
xa_mod_spec_leaf_p(Stk, Tpset, Env, N) ->
    case (al_null((is_list(Stk) andalso Stk =/= [])) orelse (N > 4096)) of
        true -> nil;
        false ->
            U = al_car(xa_ref_unwrap_opt(al_car(Stk), 0)),
            case (al_truthy(xa_mod_rspec_shape_p(U)) andalso (xa_mod_rspec_kind(U, Tpset, Env) =:= 2)) of
                true -> true;
                false -> case al_truthy(xa_rec_type_p(U)) of
                    true -> xa_mod_spec_leaf_p(xa_ref_rec_leaves([U], al_cdr(Stk)), Tpset, Env, (N + 1));
                    false -> case al_truthy(xa_mod_ctr_type_p(U, Env)) of
                        true -> xa_mod_spec_leaf_p(xa_append_fast(al_cdr(U), al_cdr(Stk)), Tpset, Env, (N + 1));
                        false -> xa_mod_spec_leaf_p(al_cdr(Stk), Tpset, Env, (N + 1))
                    end
                end
            end
    end.

%% Qualifies the items of a record type under lexical scope `lex`: the type of a `(:k T)` / `(:k :opt T)` field through
%% `xa-mod-rw-type-lex`, and every other part (a key, the `:opt` marker, `&open` and its row, a malformed item) as a
%% plain type, as before; an improper tail stays verbatim for the record validator.
xa_mod_rw_rec_items(Items, Tpset, Env, Lex, Acc) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> xa_rev_prepend(Acc, Items);
        false ->
            A = al_car(Items),
            N = case ((is_list(A) andalso A =/= []) andalso al_truthy(xa_proper_list_p(A))) of
                true -> xa_list_len(A);
                false -> 0
            end,
            xa_mod_rw_rec_items(
                al_cdr(Items),
                Tpset,
                Env,
                Lex,
                al_cons(case (N =:= 2) of
                    true -> [xa_mod_rw_type_eval(al_car(A), Tpset, Env, nil), xa_mod_rw_type_lex(al_nth(1, A), Tpset, Env, Lex)];
                    false -> case (N =:= 3) of
                        true -> [
                            xa_mod_rw_type_eval(al_car(A), Tpset, Env, nil),
                            xa_mod_rw_type_eval(al_nth(1, A), Tpset, Env, nil),
                            xa_mod_rw_type_lex(al_nth(2, A), Tpset, Env, Lex)
                        ];
                        false -> xa_mod_rw_type_eval(A, Tpset, Env, nil)
                    end
                end, Acc)
            )
    end.

%% Cheap shape gate for a Wave-T12 refinement spec `(Base binder pred ...)` (a symbol base, a symbol binder and only
%% call-shaped predicates), so ordinary type annotations never pay for the module type-arity map.
xa_mod_rspec_shape_p(Texpr) ->
    case (is_list(Texpr) andalso Texpr =/= []) of
        true ->
            case is_atom(al_car(Texpr)) of
                true ->
                    case al_pairp(al_cdr(Texpr)) of
                        true ->
                            case is_atom(al_nth(1, Texpr)) of
                                true ->
                                    case al_pairp(al_cdr(al_cdr(Texpr))) of
                                        true ->
                                            case al_truthy(xa_proper_list_p(Texpr)) of
                                                true ->
                                                    xa_ref_preds_shape_p(al_cdr(al_cdr(Texpr)));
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

%% Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
%% as an EXPRESSION with `lex` and the binder in scope, so a predicate that calls a module function names that
%% function's qualified symbol while a parameter or local of the same name stays the local (an empty scope rewrote
%% `(def f ((lim i64) (y (i64 p (< p lim))))) ...)` to read the helper `m/lim`). A spec-shaped annotation that is not
%% a refinement (a type application) is qualified as a plain type, exactly as before.
xa_mod_rw_rtype(Texpr, Tpset, Env, Lex) ->
    case (xa_mod_rspec_kind(Texpr, Tpset, Env) =:= 2) of
        true -> [xa_mod_rw_type_eval(al_car(Texpr), Tpset, Env, nil) | al_cons(al_nth(1, Texpr), xa_mod_rw_exprs(al_cdr(al_cdr(Texpr)), xa_avl_put(xa_ref_low(al_nth(1, Texpr)), true, Lex), Env))];
        false -> xa_mod_rw_type_eval(Texpr, Tpset, Env, nil)
    end.

%% `xa-ref-spec-kind` of a spec-shaped module annotation, classified against every type the module sees: its own
%% and unqualified imported types, the top-level types and an alias-qualified head, so `(Box2 Elem (vec Elem))` over
%% a top-level or `:as`-imported two-parameter `Box2` stays a type application rather than a refinement of `Box2`.
%% A qualified or `:as`-imported head of resolved arity 0 (`a/Even`, `ga/Even`) is put in the map as such: absent, it
%% read as a non-atomic base, so a binder sharing any type's name (`p` beside `(struct P ...)`, `str`) turned the spec
%% into a type application that qualified the binder or left the module helper unbound.
xa_mod_rspec_kind(Texpr, Tpset, Env) ->
    Ar = xa_mod_type_arity(al_car(Texpr), Env),
    Top = xa_nth_safe(12, Env),
    case (is_number(Ar) andalso (Ar > 0)) of
        true -> 0;
        false ->
            M = xa_mod_merge_arities(xa_avl_keys_stk([Top], nil), Top, xa_mod_all_types_env(Env)),
            xa_ref_spec_kind(
                Texpr,
                case (Ar =:= 0) of
                    true -> xa_avl_put(xa_ref_low(al_car(Texpr)), 0, M);
                    false -> M
                end,
                Tpset
            )
    end.

%% Adds each type arity of `src` that the module map `acc` does not already carry.
xa_mod_merge_arities(Ks, Src, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case (not al_null(xa_avl_get(al_car(Ks), Acc))) of
            true -> xa_mod_merge_arities(al_cdr(Ks), Src, Acc);
            false -> xa_mod_merge_arities(
                al_cdr(Ks),
                Src,
                xa_avl_put(al_car(Ks), al_cdr(xa_avl_get(al_car(Ks), Src)), Acc)
            )
        end
    end.

%% Lexical scope a field type's refinement predicates see: the field's own name, which the generated constructor,
%% accessor and updater contracts all bind.
xa_mod_field_lex(Sp) ->
    case (is_atom(al_car(Sp)) andalso (not al_null(al_car(Sp)))) of
        true -> xa_avl_put(xa_ref_low(al_car(Sp)), true, nil);
        false -> nil
    end.

%% Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope, the
%% binder the generated constructor, updater and accessor contracts read; every other spec tail stays verbatim.
xa_mod_rw_field_tail(Sp, Env) ->
    Tl = al_cdr(al_cdr(Sp)),
    case ((is_list(Tl) andalso Tl =/= []) andalso
        al_null(al_cdr(Tl)) andalso
        al_pairp(al_car(Tl)) andalso
        is_atom(al_car(Sp)) andalso
        (not al_null(al_car(Sp)))) of
        true -> [xa_mod_rw_expr(al_car(Tl), xa_mod_field_lex(Sp), Env)];
        false -> Tl
    end.

%% `xa-mtp-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder and
%% has every predicate rewritten as template code with `sc` and the binder in scope, so a predicate calling a module
%% helper is qualified like any other template call instead of staying a bare, unbound name. A spec is read through the
%% `(? T)` and `(values T ...)` wrappers, the field types of a `(record ...)` (`xa-mtp-rec-items`) and a container's
%% key and element types (`xa-mod-ctr-type-p`) too, unless a hole stands for part of the element list, and through each
%% item after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xa-mtp-hole-items`): read as
%% plain types, `(,ty (i64 p (pos-p p)) i64)` with `,ty` = `values`, a parameter, typed `let` or record field
%% `(,ty (i64 p (pos-p p)))` called a top-level `pos-p` at the use site.
xa_mtp_rtype(Texpr, Tpset, Mlex, Env, Sc) ->
    case ((is_list(Texpr) andalso Texpr =/= []) andalso
        al_truthy(xa_proper_list_p(Texpr)) andalso
        al_truthy(xa_mtp_hole_p(al_car(Texpr))) andalso
        al_truthy(xa_mtp_no_hole_tail_p(al_cdr(Texpr)))) of
        true -> al_cons(xa_mtp_hole(al_car(Texpr), Mlex, Env), xa_mtp_hole_items(al_cdr(Texpr), Tpset, Mlex, Env, Sc, nil));
        false -> case (al_truthy(xa_mod_wrap_type_p(Texpr)) andalso al_truthy(xa_mtp_no_hole_tail_p(al_cdr(Texpr)))) of
            true -> al_cons(al_car(Texpr), xa_mtp_wrap_types(al_cdr(Texpr), Tpset, Mlex, Env, Sc, nil));
            false -> case (al_truthy(xa_rec_type_p(Texpr)) andalso
                al_truthy(xa_proper_list_p(Texpr)) andalso
                al_truthy(xa_mtp_no_hole_tail_p(al_cdr(Texpr)))) of
                true -> al_cons(al_car(Texpr), xa_mtp_rec_items(al_cdr(Texpr), Tpset, Mlex, Env, Sc, nil));
                false -> case (al_truthy(xa_mod_ctr_type_p(Texpr, Env)) andalso
                    al_truthy(xa_mtp_no_hole_tail_p(al_cdr(Texpr)))) of
                    true -> al_cons(xa_mtp_type(al_car(Texpr), Tpset, Mlex, Env), xa_mtp_wrap_types(al_cdr(Texpr), Tpset, Mlex, Env, Sc, nil));
                    false -> case (al_truthy(xa_mod_rspec_shape_p(Texpr)) andalso (xa_mod_rspec_kind(Texpr, Tpset, Env) =:= 2)) of
                        true -> [xa_mtp_type(al_car(Texpr), Tpset, Mlex, Env) | al_cons(al_nth(1, Texpr), xa_mtp_list(al_cdr(al_cdr(Texpr)), xa_mtp_bind(al_nth(1, Texpr), Sc), Mlex, Env, Tpset))];
                        false -> xa_mtp_type(Texpr, Tpset, Mlex, Env)
                    end
                end
            end
        end
    end.

%% Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
%% `xa-mtp-rec-items` rewrites one (`,ty` may be `record`), any other item through `xa-mtp-rtype` under template scope
%% `sc`.
xa_mtp_hole_items(Items, Tpset, Mlex, Env, Sc, Acc) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Items),
            xa_mtp_hole_items(
                al_cdr(Items),
                Tpset,
                Mlex,
                Env,
                Sc,
                al_cons(case ((is_list(A) andalso A =/= []) andalso
                    al_truthy(xa_proper_list_p(A)) andalso
                    (not al_null(xa_rec_kw_name(al_car(A))))) of
                    true -> al_car(xa_mtp_rec_items([A], Tpset, Mlex, Env, Sc, nil));
                    false -> xa_mtp_rtype(A, Tpset, Mlex, Env, Sc)
                end, Acc)
            )
    end.

%% Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xa-mtp-rtype` under
%% template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
%% template type, as before.
xa_mtp_rec_items(Items, Tpset, Mlex, Env, Sc, Acc) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Items),
            N = case ((is_list(A) andalso A =/= []) andalso
                al_null(xa_mtp_hole_p(A)) andalso
                al_truthy(xa_proper_list_p(A))) of
                true -> xa_list_len(A);
                false -> 0
            end,
            xa_mtp_rec_items(
                al_cdr(Items),
                Tpset,
                Mlex,
                Env,
                Sc,
                al_cons(case (N =:= 2) of
                    true -> [xa_mtp_type(al_car(A), Tpset, Mlex, Env), xa_mtp_rtype(al_nth(1, A), Tpset, Mlex, Env, Sc)];
                    false -> case (N =:= 3) of
                        true -> [
                            xa_mtp_type(al_car(A), Tpset, Mlex, Env),
                            xa_mtp_type(al_nth(1, A), Tpset, Mlex, Env),
                            xa_mtp_rtype(al_nth(2, A), Tpset, Mlex, Env, Sc)
                        ];
                        false -> xa_mtp_type(A, Tpset, Mlex, Env)
                    end
                end, Acc)
            )
    end.

%% True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, through which the desugaring reads a
%% refinement spec (`xa-ref-unwrap-opt`, `xa-ref-rw-values-slots`), as proper lists.
xa_mod_wrap_type_p(Texpr) ->
    case (is_list(Texpr) andalso Texpr =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(Texpr)) of
                true ->
                    case al_pairp(al_cdr(Texpr)) of
                        true ->
                            begin
                                Hs = xa_ref_low2(al_car(Texpr)),
                                (((Hs =:= "?") andalso al_null(al_cdr(al_cdr(Texpr)))) orelse (Hs =:= "values"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% `xa-mod-rw-type-lex` over the elements of a type wrapper (`xa-mod-wrap-type-p`) under the same lexical scope.
xa_mod_rw_wrap_types(Ts, Tpset, Env, Lex, Acc) ->
    case al_null((is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_mod_rw_wrap_types(
                al_cdr(Ts),
                Tpset,
                Env,
                Lex,
                al_cons(xa_mod_rw_type_lex(al_car(Ts), Tpset, Env, Lex), Acc)
            )
    end.

%% `xa-mtp-rtype` over the elements of a template type wrapper under the same template scope.
xa_mtp_wrap_types(Ts, Tpset, Mlex, Env, Sc, Acc) ->
    case al_null((is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_mtp_wrap_types(
                al_cdr(Ts),
                Tpset,
                Mlex,
                Env,
                Sc,
                al_cons(xa_mtp_rtype(al_car(Ts), Tpset, Mlex, Env, Sc), Acc)
            )
    end.

%% True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape that
%% `xa-mtp-type` rewrites as one hole.
xa_mtp_no_hole_tail_p(Xs) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false -> case al_truthy(xa_mtp_hole_p(Xs)) of
            true -> nil;
            false -> xa_mtp_no_hole_tail_p(al_cdr(Xs))
        end
    end.

%% Explicit-stack pattern rewriter qualifying struct/ADT heads and nullary variants while collecting bound
%% pattern variables (a bare top-level `else` head binds nothing; a nested `else` is a variable).
xa_mod_pat_eval(Pat, Headp, Env, Pvars, Kstk) ->
    case ((Headp =:= nil orelse Headp =:= []) andalso
        (is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xa_mpat_rich_p(Pat))) of
        true -> xa_mod_pat_rich(Pat, Env, Pvars, Kstk);
        false -> case ((Pat =:= nil orelse Pat =:= []) orelse
            (Pat =:= true) orelse
            is_number(Pat) orelse
            is_list(Pat)) of
            true -> xa_mod_pat_cont(Pat, Pvars, Env, Kstk);
            false -> case is_atom(Pat) of
                true -> Sn = string:lowercase(al_str(Pat)),
                case ((Sn =:= "_") orelse
                    (Sn =:= "nil") orelse
                    (Sn =:= "t") orelse
                    ((Sn =:= "else") andalso (Kstk =:= nil orelse Kstk =:= []))) of
                    true -> xa_mod_pat_cont(Pat, Pvars, Env, Kstk);
                    false -> case al_truthy(Headp) of
                        true -> xa_mod_pat_cont(xa_mod_rw_sym(Pat, nil, nil, Env), Pvars, Env, Kstk);
                        false -> case ((xa_mod_last_slash(Sn, 0, -1) >= 0) orelse
                            al_truthy(xa_mod_is_adt_ctor_p(Sn, al_nth(4, Env), Env))) of
                            true -> xa_mod_pat_cont(xa_mod_rw_sym(Pat, nil, nil, Env), Pvars, Env, Kstk);
                            false -> case (al_null(xa_mod_is_nullary_adt_p(Sn, al_nth(3, Env))) andalso
                                al_null(xa_avl_get(Sn, al_nth(4, Env))) andalso
                                al_truthy(xa_mod_is_nullary_adt_p(Sn, xa_nth_safe(13, Env)))) of
                                true -> xa_mod_pat_cont(Pat, Pvars, Env, Kstk);
                                false -> xa_mod_pat_cont(Pat, xa_avl_put(Sn, true, Pvars), Env, Kstk)
                            end
                        end
                    end
                end;
                false -> case al_null((is_list(Pat) andalso Pat =/= [])) of
                    true -> xa_mod_pat_cont(Pat, Pvars, Env, Kstk);
                    false -> Hd = al_car(Pat),
                    case al_null(is_atom(Hd)) of
                        true -> xa_mod_pat_cont(Pat, Pvars, Env, Kstk);
                        false ->
                            Hn = string:lowercase(al_str(Hd)),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_mod_pat_cont(Pat, Pvars, Env, Kstk);
                                false -> case al_null(xa_proper_list_p(al_cdr(Pat))) of
                                    true -> error(case (Hn =:= "or") of
    true -> "match: invalid or pattern";
    false -> "match: invalid pattern list"
end);
                                    false -> Nhd = case ((Hn =:= "cons") orelse (Hn =:= "vec") orelse (Hn =:= "list") orelse (Hn =:= "or")) of
                                        true -> Hd;
                                        false -> xa_mod_rw_sym(Hd, nil, nil, Env)
                                    end,
                                    xa_mod_pat_list(al_cdr(Pat), Env, Pvars, al_cons([0, [Nhd]], Kstk))
                                end
                            end
                    end
                end
            end
        end
    end.

%% Rewrites a pattern holding record or type patterns: plain sub-patterns through `xa-mod-pat-eval`, types qualified
%% as types, defaults as expressions in the enclosing scope `pvars`; keys stay literal and puns bind their key name.
xa_mod_pat_rich(Pat, Env, Pvars, Kstk) ->
    R = xa_mod_pat_rich_slots(xa_mpat_pslots_full(Pat), Env, Pvars, Pvars, nil),
    xa_mod_pat_cont(xa_mpat_pfill_full(Pat, al_car(R)), al_cdr(R), Env, Kstk).

%% Rewrites the full slots of a rich pattern; returns `(values . pvars)`.
xa_mod_pat_rich_slots(Slots, Env, Lex, Pvars, Acc) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> al_cons(lists:reverse(Acc), Pvars);
        false ->
            S = al_car(Slots),
            K = al_car(S),
            V = al_nth(1, S),
            case (K =:= "P") of
                true -> R = xa_mod_pat_eval(V, nil, Env, Pvars, nil),
                xa_mod_pat_rich_slots(al_cdr(Slots), Env, Lex, al_cdr(R), al_cons(al_car(R), Acc));
                false -> case (K =:= "B") of
                    true -> xa_mod_pat_rich_slots(
                        al_cdr(Slots),
                        Env,
                        Lex,
                        xa_avl_put(string:lowercase(al_str(V)), true, Pvars),
                        al_cons(V, Acc)
                    );
                    false -> case (K =:= "T") of
                        true -> xa_mod_pat_rich_slots(
                            al_cdr(Slots),
                            Env,
                            Lex,
                            Pvars,
                            al_cons(xa_mod_rw_type(V, xa_nth_safe(11, Env), Env), Acc)
                        );
                        false -> xa_mod_pat_rich_slots(al_cdr(Slots), Env, Lex, Pvars, al_cons(xa_mod_rw_expr(V, Lex, Env), Acc))
                    end
                end
            end
    end.

%% Module rewrite of `if-some` / `when-some` / `if-match` / `when-match` with their scoping: each binding-list
%% initializer sees the earlier binders, the then-branch (body) sees every binder, the else-branch none.
xa_mod_rw_bform(Hd, Hn, Args, Lex, Env) ->
    case al_truthy(xa_str_in(Hn, "if-match", "when-match")) of
        true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
            true ->
                Pr = xa_mod_pat_eval(al_car(Args), nil, Env, Lex, nil),
                Ne = xa_mod_rw_expr(al_nth(1, Args), Lex, Env),
                Nthen = xa_mod_rw_exprs(
                    case (Hn =:= "if-match") of
                        true -> xa_list_head_n(al_cdr(al_cdr(Args)), 1);
                        false -> al_cdr(al_cdr(Args))
                    end,
                    al_cdr(Pr),
                    Env
                ),
                Nelse = case (Hn =:= "if-match") of
                    true -> xa_mod_rw_exprs(xa_list_tail_safe(Args, 3), Lex, Env);
                    false -> nil
                end,
                [Hd | [al_car(Pr) | al_cons(Ne, xa_append_fast(Nthen, Nelse))]];
            false -> al_cons(Hd, Args)
        end;
        false -> case (is_list(Args) andalso Args =/= []) of
            true -> Sr = xa_mod_rw_some_spec(al_car(Args), Lex, Env),
            Nthen_1 = xa_mod_rw_exprs(
                case (Hn =:= "if-some") of
                    true -> xa_list_head_n(al_cdr(Args), 1);
                    false -> al_cdr(Args)
                end,
                al_cdr(Sr),
                Env
            ),
            Nelse_1 = case (Hn =:= "if-some") of
                true -> xa_mod_rw_exprs(xa_list_tail_safe(Args, 2), Lex, Env);
                false -> nil
            end,
            [Hd | al_cons(al_car(Sr), xa_append_fast(Nthen_1, Nelse_1))];
            false -> al_cons(Hd, Args)
        end
    end.

%% First `n` elements of a list.
xa_list_head_n(Xs, N) ->
    xa_list_head_n_acc(Xs, N, nil).

%% Worker of `xa-list-head-n`.
xa_list_head_n_acc(Xs, N, Acc) ->
    case ((N =< 0) orelse al_null((is_list(Xs) andalso Xs =/= []))) of
        true -> lists:reverse(Acc);
        false -> xa_list_head_n_acc(al_cdr(Xs), (N - 1), al_cons(al_car(Xs), Acc))
    end.

%% Rewrites an `if-some` binding spec (single pair or binding list); returns `(spec . lex-with-binders)`.
xa_mod_rw_some_spec(Spec, Lex, Env) ->
    case ((is_list(Spec) andalso Spec =/= []) andalso
        is_atom(al_car(Spec)) andalso
        (not al_null(al_car(Spec)))) of
        true -> al_cons(al_cons(al_car(Spec), xa_mod_rw_exprs(al_cdr(Spec), Lex, Env)), xa_avl_put(string:lowercase(al_str(al_car(Spec))), true, Lex));
        false -> xa_mod_rw_some_ents(Spec, Lex, Env, nil)
    end.

%% Rewrites binding-list entries `(x e)` / `((x T) e)` in order, each initializer under the earlier binders.
xa_mod_rw_some_ents(Bs, Lex, Env, Acc) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> al_cons(lists:reverse(Acc), Lex);
        false ->
            B = al_car(Bs),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> nil
            end,
            X = case (is_list(Lhs) andalso Lhs =/= []) of
                true -> al_car(Lhs);
                false -> Lhs
            end,
            Nlhs = xa_mod_rw_bnd_pair(B, Lex, nil, Env),
            Nb = case (is_list(B) andalso B =/= []) of
                true -> al_cons(Nlhs, xa_mod_rw_exprs(al_cdr(B), Lex, Env));
                false -> B
            end,
            xa_mod_rw_some_ents(
                al_cdr(Bs),
                case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                    true -> xa_avl_put(string:lowercase(al_str(X)), true, Lex);
                    false -> Lex
                end,
                Env,
                al_cons(Nb, Acc)
            )
    end.

%% Explicit-stack helper rewriting subpattern lists inside compound `match` patterns during module expansion.
xa_mod_pat_list(Xs, Env, Pvars, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_mod_pat_cont(nil, Pvars, Env, Kstk);
        false -> xa_mod_pat_eval(al_car(Xs), nil, Env, Pvars, al_cons([1, nil, al_cdr(Xs)], Kstk))
    end.

%% Continuation step of `xa-mod-pat-eval` reconstructing rewritten patterns and threading collected pattern variables.
xa_mod_pat_cont(Val, Pvars, Env, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Val, Pvars);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            case (al_car(Fr) =:= 0) of
                true -> xa_mod_pat_cont(xa_append_fast(al_nth(1, Fr), Val), Pvars, Env, Rem);
                false ->
                    Ndone = al_cons(Val, al_nth(1, Fr)),
                    Todo = al_nth(2, Fr),
                    case (Todo =:= nil orelse Todo =:= []) of
                        true -> xa_mod_pat_cont(lists:reverse(Ndone), Pvars, Env, Rem);
                        false -> xa_mod_pat_eval(al_car(Todo), nil, Env, Pvars, al_cons([1, Ndone, al_cdr(Todo)], Rem))
                    end
            end
    end.

%% Qualifies the type annotation on a typed `let` binder `((x T) init)` while leaving the bound variable name bare; a
%% malformed binder (no type, extra elements, or a dotted tail) keeps its shape so `xa-mac-rw-bnd-type-in` rejects it.
%% The binder's own name is in scope for its spec, as in the check `xa-ref-rw-let-bnds` / `xa-ref-fold-letstar` emit:
%% left out, `(let (((lim (i64 p (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`.
xa_mod_rw_bnd_pair(B, Lex, Tpset, Env) ->
    case (is_list(B) andalso B =/= []) of
        true ->
            Lhs = al_car(B),
            case ((is_list(Lhs) andalso Lhs =/= []) andalso al_pairp(al_cdr(Lhs))) of
                true ->
                    Tps = case (Tpset =:= nil orelse Tpset =:= []) of
                        true -> xa_nth_safe(11, Env);
                        false -> Tpset
                    end,
                    Slex = case (is_atom(al_car(Lhs)) andalso (not al_null(al_car(Lhs)))) of
                        true -> xa_avl_put(string:lowercase(al_str(al_car(Lhs))), true, Lex);
                        false -> Lex
                    end,
                    [al_car(Lhs) | al_cons(xa_mod_rw_type_lex(al_nth(1, Lhs), Tps, Env, Slex), al_cdr(al_cdr(Lhs)))];
                false -> Lhs
            end;
        false -> B
    end.

%% Explicit-stack helper rewriting a list of module expressions under the same lexical scope.
xa_mod_rw_expr_list(Xs, Lex, Env, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_mod_rw_expr_cont(nil, Lex, Env, Kstk);
        false -> xa_mod_rw_expr_eval(al_car(Xs), Lex, Env, al_cons([0, nil, al_cdr(Xs), Lex], Kstk))
    end.

%% Extends a module-rewriting lexical scope AVL set with all variables bound by a `let`/`let*` binding list.
xa_mod_lex_add_bnds(Bnds, Set) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Set;
        false ->
            B = al_car(Bnds),
            Nm = case (is_list(B) andalso B =/= []) of
                true -> string:lowercase(al_str(xa_mac_bnd_var(B)));
                false -> string:lowercase(al_str(B))
            end,
            xa_mod_lex_add_bnds(al_cdr(Bnds), xa_avl_put(Nm, true, Set))
    end.

%% Tests whether a `let` binding list consists strictly of 2-element `(lhs rhs)` pairs before module rewriting.
xa_mod_bnds_pair_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> B = al_car(Xs),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true -> xa_mod_bnds_pair_list_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Tests whether `xs` is a proper (nil-terminated) list before module rewriting.
xa_mod_proper_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> xa_mod_proper_list_p(al_cdr(Xs))
        end
    end.

%% Tests whether `xs` is a proper list whose every element is a non-empty proper list (for cond/case/match clauses).
xa_mod_all_proper_pairs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xa_mod_proper_list_p(al_cdr(al_car(Xs))))) of
                true -> xa_mod_all_proper_pairs_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
%% whose result reaches a macro result) can become part of an expansion ----
%% fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
%% not positively know to be consumed as data). The only constructs that stop the flow are listed in
%% xa-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
%% the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
%% templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
%% set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
%% Builtins that consume arguments as data (predicates, comparisons, arithmetic, string builders), stopping
%% macro-template flow.
xa_mfl_consume_p(Hn) ->
    ((Hn =:= "equal") orelse
        (Hn =:= "eq") orelse
        (Hn =:= "null") orelse
        (Hn =:= "not") orelse
        (Hn =:= "pairp") orelse
        (Hn =:= "symbolp") orelse
        (Hn =:= "numberp") orelse
        (Hn =:= "stringp") orelse
        (Hn =:= "atom") orelse
        (Hn =:= "length") orelse
        (Hn =:= "len") orelse
        (Hn =:= "has") orelse
        (Hn =:= "map-has") orelse
        (Hn =:= "str") orelse
        (Hn =:= "cat") orelse
        (Hn =:= "format-sexp") orelse
        (Hn =:= "error") orelse
        (Hn =:= "=") orelse
        (Hn =:= "<") orelse
        (Hn =:= ">") orelse
        (Hn =:= "<=") orelse
        (Hn =:= ">=") orelse
        (Hn =:= "+") orelse
        (Hn =:= "-") orelse
        (Hn =:= "*") orelse
        (Hn =:= "/") orelse
        (Hn =:= "mod") orelse
        (Hn =:= "fx=") orelse
        (Hn =:= "fx<") orelse
        (Hn =:= "fx>") orelse
        (Hn =:= "fx<=") orelse
        (Hn =:= "fx>=") orelse
        (Hn =:= "fx+") orelse
        (Hn =:= "fx-")).

%% results are (parts of) their arguments: the arguments flow when the call's value does
xa_mfl_derive_p(Hn) ->
    ((Hn =:= "car") orelse
        (Hn =:= "cdr") orelse
        (Hn =:= "cadr") orelse
        (Hn =:= "cddr") orelse
        (Hn =:= "caar") orelse
        (Hn =:= "nth") orelse
        (Hn =:= "first") orelse
        (Hn =:= "second") orelse
        (Hn =:= "third") orelse
        (Hn =:= "rest") orelse
        (Hn =:= "last")).

%% Table-lookup primitives (`assoc`, `member`, `map-get`, `get`) whose quoted key probes do not flow into macro output.
xa_mfl_lookup_p(Hn) ->
    ((Hn =:= "assoc") orelse (Hn =:= "member") orelse (Hn =:= "map-get") orelse (Hn =:= "get")).

%% Pointer-identity (`eq`) list membership check matching AST cons nodes collected by macro-hygiene flow analysis.
xa_mfl_memq(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_mfl_memq(X, al_cdr(Xs))
        end
    end.

%% Checks whether a symbol appears in the current flowing-names AVL set `fv` during macro-hygiene fixpoint iteration.
xa_mfl_name_in_p(V, Fv) ->
    (is_atom(V) andalso
        (not (V =:= nil orelse V =:= [])) andalso
        (not al_null(xa_sb_has_p(string:lowercase(al_str(V)), Fv)))).

%% Tests whether any variable in a `bind`/`mv-let` binder list is in the flowing-names set `fv`.
xa_mfl_names_in_p(Vs, Fv) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_mfl_name_in_p(al_car(Vs), Fv)) of
            true -> true;
            false -> xa_mfl_names_in_p(al_cdr(Vs), Fv)
        end
    end.

%% Recognizes `(quote ...)` forms during macro-hygiene flow analysis.
xa_mfl_quote_form_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        is_atom(al_car(X)) andalso
        (string:lowercase(al_str(al_car(X))) =:= "quote") andalso
        al_pairp(al_cdr(X))).

%% Recognizes quoted definition heads (`'def`, `'defun`, `'def-`, `'defun-local`, `'defmacro`) in `(list ...)` builders.
xa_mfl_definer_quote_p(X) ->
    case al_truthy(xa_mfl_quote_form_p(X)) of
        true ->
            case is_atom(al_nth(1, X)) of
                true ->
                    begin
                        S = string:lowercase(al_str(al_nth(1, X))),
                        ((S =:= "def") orelse
                            (S =:= "defun") orelse
                            (S =:= "def-") orelse
                            (S =:= "defun-local") orelse
                            (S =:= "defmacro"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Thin recursive dispatch helper invoking `xa-mfl-expr` on a subexpression during macro-hygiene flow analysis.
xa_mfl_sub(E, Fl, Fv, Acc) ->
    xa_mfl_expr(E, Fl, Fv, Acc).

%% Folds `xa-mfl-sub` across an expression list under a uniform flow flag `fl`.
xa_mfl_list(Xs, Fl, Fv, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_mfl_list(al_cdr(Xs), Fl, Fv, xa_mfl_sub(al_car(Xs), Fl, Fv, Acc));
        false -> Acc
    end.

%% lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
%% a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
%% plain probe, so it is not a template and the helpers building it keep their run-time values
%% Recognizes non-quote call expressions so computed lookup tables probed by quoted keys stay unrewritten data.
xa_mfl_call_form_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        is_atom(al_car(X)) andalso
        (not al_truthy(xa_mfl_quote_form_p(X)))).

%% Checks whether any argument to a lookup call is a quoted probe literal.
xa_mfl_any_quote_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_mfl_quote_form_p(al_car(Xs))) of
            true -> true;
            false -> xa_mfl_any_quote_p(al_cdr(Xs))
        end
    end.

%% Propagates macro-hygiene flow to lookup table arguments while excluding quoted probes and computed tables
%% probed by quotes.
xa_mfl_lookup_args_in(Xs, Fl, Qp, Fv, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            xa_mfl_lookup_args_in(
                al_cdr(Xs),
                Fl,
                Qp,
                Fv,
                xa_mfl_sub(
                    al_car(Xs),
                    case al_truthy(Fl) of
                        true ->
                            ((not al_truthy(xa_mfl_quote_form_p(al_car(Xs)))) andalso
                                (not (al_truthy(Qp) andalso al_truthy(xa_mfl_call_form_p(al_car(Xs))))));
                        false -> nil
                    end,
                    Fv,
                    Acc
                )
            );
        false -> Acc
    end.

%% Entry point propagating macro-hygiene flow across `assoc`/`member`/`map-get`/`get` call arguments.
xa_mfl_lookup_args(Xs, Fl, Fv, Acc) ->
    xa_mfl_lookup_args_in(Xs, Fl, xa_mfl_any_quote_p(Xs), Fv, Acc).

%% (list 'def 'name ...) builds a definition: the quoted name belongs to the use site
xa_mfl_list_args(Xs, Fv, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_truthy(xa_mfl_definer_quote_p(al_car(Xs))) andalso
        al_pairp(al_cdr(Xs))) of
        true ->
            xa_mfl_list(
                al_cdr(al_cdr(Xs)),
                true,
                Fv,
                xa_mfl_sub(al_nth(1, Xs), (not al_truthy(xa_mfl_quote_form_p(al_nth(1, Xs)))), Fv, Acc)
            );
        false -> xa_mfl_list(Xs, true, Fv, Acc)
    end.

%% Explicit-stack walk over a `quasiquote` body propagating macro-hygiene flow to depth-0 unquotes (except
%% quoted `',x` data).
xa_mfl_qq_loop(Stk, Fl, Fv, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Top = al_car(Stk),
            Q = al_car(Top),
            Depth = al_cdr(Top),
            Rem = al_cdr(Stk),
            case al_null((is_list(Q) andalso Q =/= [])) of
                true -> xa_mfl_qq_loop(Rem, Fl, Fv, Acc);
                false ->
                    Hd = al_car(Q),
                    Tl = al_cdr(Q),
                    case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                        true -> xa_mfl_qq_loop(xa_chk_push_qq_list(Tl, Depth, Rem), Fl, Fv, Acc);
                        false -> case (is_atom(Hd) andalso
                            ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                                (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                            (is_list(Tl) andalso Tl =/= []) andalso
                            al_null(al_cdr(Tl))) of
                            true -> case (Depth =:= 0) of
                                true -> xa_mfl_qq_loop(Rem, Fl, Fv, xa_mfl_sub(al_car(Tl), Fl, Fv, Acc));
                                false -> xa_mfl_qq_loop(al_cons(al_cons(al_car(Tl), (Depth - 1)), Rem), Fl, Fv, Acc)
                            end;
                            false -> case (is_atom(Hd) andalso
                                (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                                (is_list(Tl) andalso Tl =/= []) andalso
                                al_null(al_cdr(Tl))) of
                                true -> xa_mfl_qq_loop(al_cons(al_cons(al_car(Tl), (Depth + 1)), Rem), Fl, Fv, Acc);
                                false -> case (is_atom(Hd) andalso
                                    (string:lowercase(al_str(Hd)) =:= "quote") andalso
                                    (Depth =:= 0) andalso
                                    (is_list(Tl) andalso Tl =/= []) andalso
                                    al_null(al_cdr(Tl)) andalso
                                    al_truthy(xa_mtp_hole_p(al_car(Tl)))) of
                                    true -> xa_mfl_qq_loop(Rem, Fl, Fv, xa_mfl_sub(al_nth(1, al_car(Tl)), nil, Fv, Acc));
                                    false -> xa_mfl_qq_loop([al_cons(Hd, Depth) | al_cons(al_cons(Tl, Depth), Rem)], Fl, Fv, Acc)
                                end
                            end
                        end
                    end
            end
    end.

%% Propagates macro-hygiene flow across `cond` clauses, treating tests as non-flowing data and bodies as flowing.
xa_mfl_clauses(Cls, Fl, Fv, Acc) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Acc;
        false ->
            Cl = al_car(Cls),
            xa_mfl_clauses(
                al_cdr(Cls),
                Fl,
                Fv,
                case al_null((is_list(Cl) andalso Cl =/= [])) of
                    true -> Acc;
                    false -> case al_null(al_pairp(al_cdr(Cl))) of
                        true -> xa_mfl_sub(al_car(Cl), Fl, Fv, Acc);
                        false -> xa_mfl_list(al_cdr(Cl), Fl, Fv, xa_mfl_sub(al_car(Cl), nil, Fv, Acc))
                    end
                end
            )
    end.

%% Propagates macro-hygiene flow across `case`/`match`/`recv-match` clause bodies while skipping keys/patterns.
xa_mfl_body_clauses(Cls, Fl, Fv, Acc) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Acc;
        false ->
            Cl = al_car(Cls),
            xa_mfl_body_clauses(
                al_cdr(Cls),
                Fl,
                Fv,
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_mfl_list(al_cdr(Cl), Fl, Fv, Acc);
                    false -> Acc
                end
            )
    end.

%% Propagates macro-hygiene flow into `let`/`let*` initializers only when their bound variable name is in `fv`.
xa_mfl_let_bnds(Bnds, Fv, Acc) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Bnds),
            xa_mfl_let_bnds(
                al_cdr(Bnds),
                Fv,
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true ->
                        xa_mfl_sub(
                            al_nth(1, B),
                            xa_mfl_name_in_p(
                                case al_pairp(al_car(B)) of
                                    true -> al_car(al_car(B));
                                    false -> al_car(B)
                                end,
                                Fv
                            ),
                            Fv,
                            Acc
                        );
                    false -> Acc
                end
            )
    end.

%% Records flowing call nodes/callees and dispatches argument flow rules for consumer, derive, lookup,
%% `list`, and general calls.
xa_mfl_call(E, Hd, Hn, Tl, Fl, Fv, Acc) ->
    Acc1 = case (al_truthy(Fl) andalso (not (Hd =:= nil orelse Hd =:= []))) of
        true -> [E | al_cons(Hn, Acc)];
        false -> Acc
    end,
    case al_truthy(xa_mfl_consume_p(Hn)) of
        true -> xa_mfl_list(Tl, nil, Fv, Acc1);
        false -> case al_truthy(xa_mfl_derive_p(Hn)) of
            true -> xa_mfl_list(Tl, Fl, Fv, Acc1);
            false -> case al_truthy(xa_mfl_lookup_p(Hn)) of
                true -> xa_mfl_lookup_args(Tl, Fl, Fv, Acc1);
                false -> case ((Hn =:= "map-get-or") orelse (Hn =:= "get-or")) of
                    true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_pairp(al_cdr(Tl))) of
                        true ->
                            Acc2 = xa_mfl_lookup_args([al_car(Tl), al_nth(1, Tl)], Fl, Fv, Acc1),
                            xa_mfl_list(al_cdr(al_cdr(Tl)), Fl, Fv, Acc2);
                        false -> xa_mfl_list(Tl, Fl, Fv, Acc1)
                    end;
                    false -> case (Hn =:= "list") of
                        true -> xa_mfl_list_args(Tl, Fv, Acc1);
                        false -> xa_mfl_list(Tl, true, Fv, Acc1)
                    end
                end
            end
        end
    end.

%% Core macro-hygiene flow walker collecting template quasiquotes, flowing quoted symbols, and flowing
%% variable/helper names.
xa_mfl_expr(E, Fl, Fv, Acc) ->
    case is_atom(E) of
        true -> case (al_truthy(Fl) andalso (not (E =:= nil orelse E =:= []))) of
            true -> al_cons(string:lowercase(al_str(E)), Acc);
            false -> Acc
        end;
        false -> case al_null((is_list(E) andalso E =/= [])) of
            true -> Acc;
            false -> Hd = al_car(E),
            Tl = al_cdr(E),
            case al_null(is_atom(Hd)) of
                true -> xa_mfl_list(E, true, Fv, Acc);
                false ->
                    Hn = string:lowercase(al_str(Hd)),
                    case (Hn =:= "__xa_vec_lit") of
                        true -> Acc;
                        false -> case (Hn =:= "quote") of
                            true -> case (al_truthy(Fl) andalso
                                (is_list(Tl) andalso Tl =/= []) andalso
                                is_atom(al_car(Tl)) andalso
                                (not al_null(al_car(Tl)))) of
                                true -> al_cons(E, Acc);
                                false -> Acc
                            end;
                            false -> case (Hn =:= "quasiquote") of
                                true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                                    true ->
                                        xa_mfl_qq_loop(
                                            [al_cons(al_car(Tl), 0)],
                                            Fl,
                                            Fv,
                                            case al_truthy(Fl) of
                                                true -> al_cons(E, Acc);
                                                false -> Acc
                                            end
                                        );
                                    false -> Acc
                                end;
                                false -> case (Hn =:= "if") of
                                    true -> case (is_list(Tl) andalso Tl =/= []) of
                                        true -> xa_mfl_list(al_cdr(Tl), Fl, Fv, xa_mfl_sub(al_car(Tl), nil, Fv, Acc));
                                        false -> Acc
                                    end;
                                    false -> case (Hn =:= "cond") of
                                        true -> xa_mfl_clauses(Tl, Fl, Fv, Acc);
                                        false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                            true -> case (is_list(Tl) andalso Tl =/= []) of
                                                true -> xa_mfl_list(al_cdr(Tl), Fl, Fv, xa_mfl_let_bnds(al_car(Tl), Fv, Acc));
                                                false -> Acc
                                            end;
                                            false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                                true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_pairp(al_cdr(Tl))) of
                                                    true ->
                                                        xa_mfl_list(
                                                            al_cdr(al_cdr(Tl)),
                                                            Fl,
                                                            Fv,
                                                            xa_mfl_sub(al_nth(1, Tl), xa_mfl_names_in_p(al_car(Tl), Fv), Fv, Acc)
                                                        );
                                                    false -> Acc
                                                end;
                                                false -> case (Hn =:= "lambda") of
                                                    true -> case (is_list(Tl) andalso Tl =/= []) of
                                                        true -> xa_mfl_list(al_cdr(Tl), Fl, Fv, Acc);
                                                        false -> Acc
                                                    end;
                                                    false -> case (Hn =:= "case") of
                                                        true -> case (is_list(Tl) andalso Tl =/= []) of
                                                            true -> xa_mfl_body_clauses(al_cdr(Tl), Fl, Fv, xa_mfl_sub(al_car(Tl), nil, Fv, Acc));
                                                            false -> Acc
                                                        end;
                                                        false -> case (Hn =:= "match") of
                                                            true -> case (is_list(Tl) andalso Tl =/= []) of
                                                                true -> xa_mfl_body_clauses(al_cdr(Tl), Fl, Fv, xa_mfl_sub(al_car(Tl), true, Fv, Acc));
                                                                false -> Acc
                                                            end;
                                                            false -> case (Hn =:= "recv-match") of
                                                                true -> xa_mfl_body_clauses(Tl, Fl, Fv, Acc);
                                                                false -> case ((Hn =:= "and") orelse
                                                                    (Hn =:= "or") orelse
                                                                    (Hn =:= "progn") orelse
                                                                    (Hn =:= "values") orelse
                                                                    (Hn =:= "catch-return") orelse
                                                                    (Hn =:= "return-val") orelse
                                                                    (Hn =:= "with-arena") orelse
                                                                    (Hn =:= "future") orelse
                                                                    (Hn =:= "->>")) of
                                                                    true -> xa_mfl_list(Tl, Fl, Fv, Acc);
                                                                    false -> xa_mfl_call(E, Hd, Hn, Tl, Fl, Fv, Acc)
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

%% Walks a function/macro body sequence so only the final tail expression inherits return flow `t`.
xa_mfl_body_loop(Xs, Fv, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case al_null(al_pairp(al_cdr(Xs))) of
            true -> xa_mfl_sub(al_car(Xs), true, Fv, Acc);
            false -> xa_mfl_body_loop(al_cdr(Xs), Fv, xa_mfl_sub(al_car(Xs), nil, Fv, Acc))
        end
    end.

%% the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
%% helper functions only when some flowing position names them (name in fv)
xa_mfl_specs(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            xa_mfl_specs(
                al_cdr(Forms),
                case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_pairp(al_cdr(al_cdr(F)))) of
                    true ->
                        Hn = string:lowercase(al_str(al_car(F))),
                        case ((Hn =:= "defmacro") andalso is_atom(al_nth(1, F))) of
                            true -> al_cons([true, "", al_cdr(al_cdr(al_cdr(F)))], Acc);
                            false -> case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                                (not al_null(xa_def_hdr_name(al_nth(1, F))))) of
                                true -> al_cons([
                    nil,
                    string:lowercase(al_str(xa_def_hdr_name(al_nth(1, F)))),
                    al_nth(4, xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))))
                ], Acc);
                                false -> Acc
                            end
                        end;
                    false -> Acc
                end
            )
    end.

%% Fast-path check reporting whether a module defines at least one `defmacro` needing hygiene flow analysis.
xa_mfl_has_macro_p(Specs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> nil;
        false -> case al_truthy(al_car(al_car(Specs))) of
            true -> true;
            false -> xa_mfl_has_macro_p(al_cdr(Specs))
        end
    end.

%% Runs one flow-analysis sweep over all module macros plus any helper functions currently in `fv`.
xa_mfl_pass(Specs, Fv, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Acc;
        false ->
            Sp = al_car(Specs),
            xa_mfl_pass(
                al_cdr(Specs),
                Fv,
                case (al_truthy(al_nth(0, Sp)) orelse (not al_null(xa_sb_has_p(al_nth(1, Sp), Fv)))) of
                    true -> xa_mfl_body_loop(al_nth(2, Sp), Fv, Acc);
                    false -> Acc
                end
            )
    end.

%% Adds newly discovered flowing variable and helper names from a pass accumulator into the `fv` AVL set.
xa_mfl_grow(Acc, Fv) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Fv;
        false -> case (is_list(al_car(Acc)) andalso al_null(xa_sb_has_p(al_car(Acc), Fv))) of
            true -> xa_mfl_grow(al_cdr(Acc), xa_avl_put(al_car(Acc), true, Fv));
            false -> xa_mfl_grow(al_cdr(Acc), Fv)
        end
    end.

%% Filters the pass accumulator down to AST pair nodes proven to flow into macro expansions.
xa_mfl_nodes(Acc, Out) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Out;
        false -> case al_pairp(al_car(Acc)) of
            true -> xa_mfl_nodes(al_cdr(Acc), al_cons(al_car(Acc), Out));
            false -> xa_mfl_nodes(al_cdr(Acc), Out)
        end
    end.

%% Iterates `xa-mfl-pass` to a fixpoint over `fv`, returning `(flowing-names . template-nodes)` for the module.
xa_mfl_fix(Specs, Fv) ->
    Acc = xa_mfl_pass(Specs, Fv, nil),
    Nf = xa_mfl_grow(Acc, Fv),
    case (Nf =:= Fv) of
        true -> al_cons(Fv, xa_mfl_nodes(Acc, nil));
        false -> xa_mfl_fix(Specs, Nf)
    end.

%% (flowing-names . template-nodes) of a module body (list of forms)
xa_mfl_module(Forms) ->
    Specs = xa_mfl_specs(Forms, nil),
    case al_truthy(xa_mfl_has_macro_p(Specs)) of
        true -> xa_mfl_fix(Specs, nil);
        false -> [nil]
    end.

%% ---- scope-aware template walker ----
%% Recognizes 1-argument `unquote` or `unquote-splicing` template holes inside a quasiquote.
xa_mtp_hole_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case is_atom(al_car(X)) of
                true ->
                    case al_pairp(al_cdr(X)) of
                        true ->
                            case al_null(al_cdr(al_cdr(X))) of
                                true ->
                                    begin
                                        Hn = string:lowercase(al_str(al_car(X))),
                                        ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing"))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Rewrites the expression inside a macro-template `,x` or `,@x` hole in the defining macro's lexical environment.
xa_mtp_hole(X, Mlex, Env) ->
    [al_car(X), xa_mod_rw_expr(al_nth(1, X), Mlex, Env)].

%% template data / unsupported shapes: nothing is renamed, only unquote holes are processed
xa_mtp_opaque(F, Mlex, Env) ->
    xa_mod_rw_qq_eval(F, 0, Mlex, Env, nil).

%% Qualifies a free symbol inside a macro template while leaving unrecognized pre-qualified `other/name`
%% symbols untouched.
xa_mtp_sym(S, Sc, Env) ->
    Nm = string:lowercase(al_str(S)),
    Sl = xa_mod_last_slash(Nm, 0, -1),
    case ((Sl >= 0) andalso ((Sl =< 0) orelse al_null(xa_sb_has_p(al_sub(Nm, 0, Sl), al_nth(5, Env))))) of
        true -> S;
        false -> xa_mod_rw_sym(S, Sc, nil, Env)
    end.

%% Adds a parameter or binder symbol (ignoring `&rest` and holes) to the template walker's local scope set.
xa_mtp_bind(X, Sc) ->
    S = case ((is_list(X) andalso X =/= []) andalso al_null(xa_mtp_hole_p(X))) of
        true -> al_car(X);
        false -> X
    end,
    case (is_atom(S) andalso
        (not (S =:= nil orelse S =:= [])) andalso
        (not (string:lowercase(al_str(S)) =:= "&rest"))) of
        true -> xa_avl_put(string:lowercase(al_str(S)), true, Sc);
        false -> Sc
    end.

%% Reverses accumulated prefix elements onto a dotted or unquoted tail during template list rewriting.
xa_mtp_rev_onto(Acc, Tail) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Tail;
        false -> xa_mtp_rev_onto(al_cdr(Acc), al_cons(al_car(Acc), Tail))
    end.

%% Thin dispatch helper invoking `xa-mtp-expr-tp` on a template subform with the active type-parameter set.
xa_mtp_sub(F, Sc, Mlex, Env, Tpset) ->
    xa_mtp_expr_tp(F, Sc, Mlex, Env, Tpset).

%% Rewrites a template list element-by-element while preserving improper tails and unquote-tail holes.
xa_mtp_list_loop(Xs, Sc, Mlex, Env, Tpset, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_mtp_rev_onto(Acc, Xs);
            false -> case al_truthy(xa_mtp_hole_p(Xs)) of
                true -> xa_mtp_rev_onto(Acc, xa_mtp_hole(Xs, Mlex, Env));
                false -> xa_mtp_list_loop(
                    al_cdr(Xs),
                    Sc,
                    Mlex,
                    Env,
                    Tpset,
                    al_cons(xa_mtp_sub(al_car(Xs), Sc, Mlex, Env, Tpset), Acc)
                )
            end
        end
    end.

%% Entry point rewriting all elements of a code list inside a macro quasiquote template.
xa_mtp_list(Xs, Sc, Mlex, Env, Tpset) ->
    xa_mtp_list_loop(Xs, Sc, Mlex, Env, Tpset, nil).

%% names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
%% typed pairs (name type [default]) and unquote holes
xa_mtp_params_ok(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_mtp_hole_p(Ps)) of
                true -> true;
                false -> P = al_car(Ps),
                case (is_atom(P) orelse
                    al_truthy(xa_mtp_hole_p(P)) orelse
                    ((is_list(P) andalso P =/= []) andalso
                        (is_atom(al_car(P)) orelse al_truthy(xa_mtp_hole_p(al_car(P)))) andalso
                        al_pairp(al_cdr(P)) andalso
                        al_truthy(xa_proper_list_p(P)) andalso
                        (xa_list_len(P) =< 3))) of
                    true -> xa_mtp_params_ok(al_cdr(Ps));
                    false -> nil
                end
            end
        end
    end.

%% Qualifies a non-hole type symbol inside a macro template while keeping `!T` unique annotations, `tpset` type
%% parameters, and unrecognized pre-qualified `other/T` symbols unprefixed.
xa_mtp_type_sym(S, Tpset, Env) ->
    Raw = al_str(S),
    case ((al_len(Raw) > 0) andalso (al_at(Raw, 0) =:= 33)) of
        true -> S;
        false ->
            Nm = string:lowercase(Raw),
            Sl = xa_mod_last_slash(Nm, 0, -1),
            case ((Sl >= 0) andalso ((Sl =< 0) orelse al_null(xa_sb_has_p(al_sub(Nm, 0, Sl), al_nth(5, Env))))) of
                true -> S;
                false -> xa_mod_rw_sym(S, Tpset, true, Env)
            end
    end.

%% Explicit-stack evaluator qualifying compound template type annotations while routing unquote holes at any depth
%% through `xa-mtp-hole` in the macro's lexical environment.
xa_mtp_type_eval(Texpr, Tpset, Mlex, Env, Kstk) ->
    case al_truthy(xa_mtp_hole_p(Texpr)) of
        true -> xa_mtp_type_cont(xa_mtp_hole(Texpr, Mlex, Env), Tpset, Mlex, Env, Kstk);
        false -> case (is_atom(Texpr) andalso (not (Texpr =:= nil orelse Texpr =:= []))) of
            true -> xa_mtp_type_cont(xa_mtp_type_sym(Texpr, Tpset, Env), Tpset, Mlex, Env, Kstk);
            false -> case (is_list(Texpr) andalso Texpr =/= []) of
                true -> xa_mtp_type_eval(al_car(Texpr), Tpset, Mlex, Env, al_cons([0, nil, al_cdr(Texpr)], Kstk));
                false -> xa_mtp_type_cont(Texpr, Tpset, Mlex, Env, Kstk)
            end
        end
    end.

%% Continuation step of `xa-mtp-type-eval` rebuilding rewritten compound template type lists and unquote tails.
xa_mtp_type_cont(Val, Tpset, Mlex, Env, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Ndone = al_cons(Val, al_nth(1, Fr)),
            Todo = al_nth(2, Fr),
            case (Todo =:= nil orelse Todo =:= []) of
                true -> xa_mtp_type_cont(lists:reverse(Ndone), Tpset, Mlex, Env, Rem);
                false -> case al_truthy(xa_mtp_hole_p(Todo)) of
                    true -> xa_mtp_type_cont(xa_mtp_rev_onto(Ndone, xa_mtp_hole(Todo, Mlex, Env)), Tpset, Mlex, Env, Rem);
                    false -> case al_null((is_list(Todo) andalso Todo =/= [])) of
                        true -> xa_mtp_type_cont(xa_mtp_rev_onto(Ndone, Todo), Tpset, Mlex, Env, Rem);
                        false -> xa_mtp_type_eval(al_car(Todo), Tpset, Mlex, Env, al_cons([0, Ndone, al_cdr(Todo)], Rem))
                    end
                end
            end
    end.

%% Rewrites a template type annotation recursively so unquote holes at any depth run in the macro's lexical
%% environment while non-hole type names are module-qualified with `tpset` left unprefixed.
xa_mtp_type(Texpr, Tpset, Mlex, Env) ->
    xa_mtp_type_eval(Texpr, Tpset, Mlex, Env, nil).

%% Collects literal parameter binders before any refinement is rewritten, leaving unquote holes opaque.
xa_mtp_params_scope(Ps, Sc) ->
    case (al_null((is_list(Ps) andalso Ps =/= [])) orelse al_truthy(xa_mtp_hole_p(Ps))) of
        true -> Sc;
        false -> xa_mtp_params_scope(al_cdr(Ps), xa_mtp_bind(al_car(Ps), Sc))
    end.

%% Rewrites parameter type annotations and refinements using the full parameter scope for predicates.
xa_mtp_params_loop(Ps, Sc, Mlex, Env, Tpset, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> xa_mtp_rev_onto(Acc, Ps);
            false -> case al_truthy(xa_mtp_hole_p(Ps)) of
                true -> xa_mtp_rev_onto(Acc, xa_mtp_hole(Ps, Mlex, Env));
                false -> P = al_car(Ps),
                xa_mtp_params_loop(
                    al_cdr(Ps),
                    Sc,
                    Mlex,
                    Env,
                    Tpset,
                    al_cons(case al_truthy(xa_mtp_hole_p(P)) of
                        true -> xa_mtp_hole(P, Mlex, Env);
                        false -> case (is_list(P) andalso P =/= []) of
                            true -> Pn = case al_truthy(xa_mtp_hole_p(al_car(P))) of
                                true -> xa_mtp_hole(al_car(P), Mlex, Env);
                                false -> al_car(P)
                            end,
                            case al_pairp(al_cdr(al_cdr(P))) of
                                true ->
                                    [
                                        Pn,
                                        xa_mtp_rtype(al_nth(1, P), Tpset, Mlex, Env, Sc),
                                        xa_mtp_sub(al_nth(2, P), Sc, Mlex, Env, Tpset)
                                    ];
                                false -> [Pn, xa_mtp_rtype(al_nth(1, P), Tpset, Mlex, Env, Sc)]
                            end;
                            false -> P
                        end
                    end, Acc)
                )
            end
        end
    end.

%% Returns the rewritten binder list and its full lexical scope for the template's body and contracts.
xa_mtp_params(Ps, Sc, Mlex, Env, Tpset) ->
    Psc = xa_mtp_params_scope(Ps, Sc),
    al_cons(xa_mtp_params_loop(Ps, Psc, Mlex, Env, Tpset, nil), Psc).

%% Rewrites a `(lambda params [-> ret] body...)` form inside a macro template with parameter scoping, falling back to
%% opaque on exotic shapes.
xa_mtp_lambda(F, Sc, Mlex, Env, Tpset) ->
    case (al_pairp(al_cdr(F)) andalso al_truthy(xa_mtp_params_ok(al_nth(1, F)))) of
        true ->
            Pr = xa_mtp_params(al_nth(1, F), Sc, Mlex, Env, Tpset),
            Rest = al_cdr(al_cdr(F)),
            case al_truthy(xa_defun_has_ret_p(Rest)) of
                true -> [al_car(F) | [al_car(Pr) | ['->' | al_cons(xa_mtp_ret(al_nth(1, Rest), al_cdr(Pr), Mlex, Env, Tpset), xa_mtp_list(al_cdr(al_cdr(Rest)), al_cdr(Pr), Mlex, Env, Tpset))]]];
                false -> [al_car(F) | al_cons(al_car(Pr), xa_mtp_list(Rest, al_cdr(Pr), Mlex, Env, Tpset))]
            end;
        false -> xa_mtp_opaque(F, Mlex, Env)
    end.

%% Validates a template def header: a symbol, a hole, or a generic `(name tp...)` whose head is a symbol or hole
%% and whose type parameters are plain symbols.
xa_mtp_def_hdr_ok(Hdr) ->
    case is_atom(Hdr) of
        true -> (not (Hdr =:= nil orelse Hdr =:= []));
        false -> case al_truthy(xa_mtp_hole_p(Hdr)) of
            true -> true;
            false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
                al_truthy(xa_proper_list_p(Hdr)) andalso
                al_pairp(al_cdr(Hdr)) andalso
                ((is_atom(al_car(Hdr)) andalso (not al_null(al_car(Hdr)))) orelse
                    al_truthy(xa_mtp_hole_p(al_car(Hdr))))) of
                true -> xa_mtp_syms_p(al_cdr(Hdr));
                false -> nil
            end
        end
    end.

%% Tests that every element of a proper list is a non-nil symbol (template generic type parameters).
xa_mtp_syms_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> xa_mtp_syms_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Explicit-stack predicate detecting whether a template return-annotation subform mentions `result` outside
%% quoted data and unquote holes.
xa_mtp_mentions_result_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_truthy(xa_mtp_hole_p(Expr)) of
                true -> xa_mtp_mentions_result_p(Rem);
                false -> case is_atom(Expr) of
                    true -> case (string:lowercase(al_str(Expr)) =:= "result") of
                        true -> true;
                        false -> xa_mtp_mentions_result_p(Rem)
                    end;
                    false -> case (is_list(Expr) andalso Expr =/= []) of
                        true -> Hd = al_car(Expr),
                        case (is_atom(Hd) andalso
                            ((string:lowercase(al_str(Hd)) =:= "quote") orelse (al_str(Hd) =:= "__xa_vec_lit"))) of
                            true -> xa_mtp_mentions_result_p(Rem);
                            false -> xa_mtp_mentions_result_p([al_car(Expr) | al_cons(al_cdr(Expr), Rem)])
                        end;
                        false -> xa_mtp_mentions_result_p(Rem)
                    end
                end
            end
    end.

%% Mirrors `xa-mod-rw-ret-sig`: decides whether a 2-element `(T P)` template return spec is a refinement
%% `(Type (pred result ...))` rather than a generic type application, handling unquote holes cleanly. A compound
%% non-hole `T` (an inline spec, `(? spec)`) heads no type application, so a predicate-shaped `P` (a call form, a hole
%% or `result` unless a 0-arity type of that name hides it, `xa-ref-ret-pred-form-p`) makes it a refinement; tested
%% after the hole arm, an unquoted `P` left the module helper in `-> ((i64 p (pos-p p)) ,pred)` bare. Behind a hole `T`,
%% a call-form `P` is a refinement unless it reads as a type argument (`xa-mtp-type-call-p`), as alien-eval reads it:
%% `-> (,ty (pos-p x))` qualifies `m/pos-p`, while `(Box Result)`, `(i64 result ...)` or a record field item stay types
%% even though they mention `result`. A one-field `(record (:k T))` is no `(T pred)`: its field rewritten as a predicate,
%% `(:a Foo)` lost the module type. A bare `result` there is the predicate unless a type of that name can stand for it
%% (`xa-mod-ret-result-p`). Nor is a container whose element types reach a spec (`xa-mod-ctr-spec-p`), even when the spec
%% reads `result`: as a predicate, `-> (vec (i64 p (> p (len result))))` had its binder `p` qualified like a helper.
xa_mtp_ret_refined_p(Rawret, Env, Tpset) ->
    T0 = al_car(Rawret),
    P0 = al_nth(1, Rawret),
    ResIsTp = ((not (Tpset =:= nil orelse Tpset =:= [])) andalso (not al_null(xa_sb_has_p("result", Tpset)))),
    MentRes = case (ResIsTp =:= nil orelse ResIsTp =:= []) of
        true ->
            xa_mtp_mentions_result_p([P0]);
        false -> nil
    end,
    case ((is_list(T0) andalso T0 =/= []) andalso al_null(xa_mtp_hole_p(T0))) of
        true -> xa_ref_ret_pred_form_p(P0, xa_mod_result_tn(Env), Tpset);
        false -> case al_truthy(xa_mod_ret_result_p(T0, P0, Env, Tpset)) of
            true -> true;
            false -> case al_truthy(xa_mtp_hole_p(P0)) of
                true -> nil;
                false -> case al_null((is_list(P0) andalso P0 =/= [])) of
                    true -> nil;
                    false -> case al_truthy(xa_mtp_hole_p(T0)) of
                        true -> case xa_ret_pred_head_ctx_p(P0, [env, Env]) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                al_null(xa_mtp_type_call_p(P0, Env, Tpset))
                        end;
                        false -> case is_atom(T0) of
                            true -> Ts = string:lowercase(al_str(T0)),
                            case al_truthy(xa_str_in(Ts, "values", "fn", "struct", "?", "tuple", "record", "!record")) of
                                true -> nil;
                                false -> case ((xa_mod_type_arity(T0, Env) =:= 1) andalso (MentRes =:= nil orelse MentRes =:= [])) of
                                    true -> nil;
                                    false -> case (((Ts =:= "list") orelse
                                            (Ts =:= "vec") orelse
                                            (Ts =:= "pvec") orelse
                                            (Ts =:= "!vec") orelse
                                            (Ts =:= "future") orelse
                                            (Ts =:= "pid")) andalso
                                        (MentRes =:= nil orelse MentRes =:= []) andalso
                                        al_null(xa_ret_pred_head_ctx_p(P0, [env, Env]))) of
                                        true -> nil;
                                        false -> case al_truthy(xa_mod_ctr_spec_p(Rawret, Tpset, Env)) of
                                            true -> nil;
                                            false -> true
                                        end
                                    end
                                end
                            end;
                            false -> true
                        end
                    end
                end
            end
        end
    end.

%% True when the call form `p0` behind a hole return head `(,ty p0)` reads as a type argument, so `(,ty p0)` is the
%% type application it spells: its head is no symbol (a hole included), an `(or ...)` the predicate test declined (a
%% union of types), a builtin or `!` unique type name, `record`, a keyword (a `(:k T)` field item of `,ty` = `record`),
%% a quoted singleton, a type parameter, or a type the module sees.
xa_mtp_type_call_p(P0, Env, Tpset) ->
    H = al_car(P0),
    case al_null(is_atom(H)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (H =:= nil orelse H =:= []) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_ret_pred_head_sym_p(H) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_sym_bang_p(H) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xa_prim_type_name_p(string:lowercase(al_str(H))) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xa_str_in(string:lowercase(al_str(H)), "quote", "opt", "record") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    ((not al_null(xa_rec_kw_name(H))) orelse
                                                        (not al_null(xa_sb_has_p(string:lowercase(al_str(H)), Tpset))) orelse
                                                        (not al_null(xa_mod_type_arity(H, Env))))
                                            end
                                    end
                            end
                    end
            end
    end.

%% Rewrites a template def's `->` return spec: a hole in the macro's lexical environment, a refinement as a
%% rewritten type plus a predicate scoped over params and `result`, otherwise a rewritten compound type. The type
%% heading a refinement goes through `xa-mtp-rtype` with that scope as well: rewritten as a plain type, the module
%% helper in `-> ((i64 p (pos-p p)) (< result 10))` stayed bare and called a top-level `pos-p` at the use site. So
%% does every type after a hole head, `(,ty T ...)` (`xa-mtp-rtype`), which `,ty` may make the `(? T)`, `(values T ...)`
%% or `(record ...)` wrapper a spec is read through: `-> (,ty (i64 p (pos-p p)))` left `pos-p` bare for `,ty` = `?`.
xa_mtp_ret(Rawret, Sc, Mlex, Env, Tpset) ->
    Two = case (is_list(Rawret) andalso Rawret =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(Rawret)) of
                true ->
                    (al_pairp(al_cdr(Rawret)) andalso al_null(al_cdr(al_cdr(Rawret))));
                false -> nil
            end;
        false -> nil
    end,
    Rsc = xa_avl_put("result", true, Sc),
    case al_truthy(xa_mtp_hole_p(Rawret)) of
        true -> xa_mtp_hole(Rawret, Mlex, Env);
        false -> case (al_truthy(Two) andalso al_truthy(xa_mtp_ret_refined_p(Rawret, Env, Tpset))) of
            true -> [
                xa_mtp_rtype(al_car(Rawret), Tpset, Mlex, Env, Rsc),
                xa_mtp_expr_tp(al_nth(1, Rawret), Rsc, Mlex, Env, Tpset)
            ];
            false -> xa_mtp_rtype(Rawret, Tpset, Mlex, Env, Rsc)
        end
    end.

%% Rewrites leading `requires`/`ensures`/`decreases` clauses of a template `def` body (putting `result` in scope
%% only inside `ensures`), then rewrites the remaining body forms without `result` in scope.
xa_mtp_contracts_body(Xs, Sc, Mlex, Env, Tpset, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xa_mtp_rev_onto(Acc, Xs);
            false -> case al_truthy(xa_mtp_hole_p(Xs)) of
                true -> xa_mtp_rev_onto(Acc, xa_mtp_hole(Xs, Mlex, Env));
                false -> F = al_car(Xs),
                case al_truthy(xa_mtp_hole_p(F)) of
                    true -> xa_mtp_contracts_body(al_cdr(Xs), Sc, Mlex, Env, Tpset, al_cons(xa_mtp_hole(F, Mlex, Env), Acc));
                    false -> case ((not al_null(al_cdr(Xs))) andalso (is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                        true -> Hn = string:lowercase(al_str(al_car(F))),
                        case (Hn =:= "ensures") of
                            true -> xa_mtp_contracts_body(
                                al_cdr(Xs),
                                Sc,
                                Mlex,
                                Env,
                                Tpset,
                                al_cons(al_cons(al_car(F), xa_mtp_list(al_cdr(F), xa_avl_put("result", true, Sc), Mlex, Env, Tpset)), Acc)
                            );
                            false -> case ((Hn =:= "requires") orelse (Hn =:= "decreases")) of
                                true -> xa_mtp_contracts_body(
                                    al_cdr(Xs),
                                    Sc,
                                    Mlex,
                                    Env,
                                    Tpset,
                                    al_cons(al_cons(al_car(F), xa_mtp_list(al_cdr(F), Sc, Mlex, Env, Tpset)), Acc)
                                );
                                false -> xa_mtp_list_loop(Xs, Sc, Mlex, Env, Tpset, Acc)
                            end
                        end;
                        false -> xa_mtp_list_loop(Xs, Sc, Mlex, Env, Tpset, Acc)
                    end
                end
            end
        end
    end.

%% (def name params [-> ret] [caps] body...) emitted by a template, with a plain, hole, or generic `(name tp...)`
%% header (a nested `defmacro` keeps its plain body): the name belongs to the use site, params scope contracts and
%% body (`result` only in return refinements and `ensures`), and parameter/return/body types thread `tpset`.
xa_mtp_def(F, Sc, Mlex, Env, Tpset) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_nth(1, F);
        false -> nil
    end,
    ShapeOk = case al_pairp(al_cdr(F)) of
        true ->
            case al_pairp(al_cdr(al_cdr(F))) of
                true ->
                    case al_truthy(xa_mtp_def_hdr_ok(Hdr)) of
                        true ->
                            case (is_atom(Hdr) orelse
                                al_truthy(xa_mtp_hole_p(Hdr)) orelse
                                al_null((string:lowercase(al_str(al_car(F))) =:= "defmacro"))) of
                                true ->
                                    xa_mtp_params_ok(al_nth(2, F));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Isdm = (string:lowercase(al_str(al_car(F))) =:= "defmacro"),
    Sig = case (ShapeOk =:= nil orelse ShapeOk =:= []) of
        true -> nil;
        false -> case al_truthy(Isdm) of
            true -> [nil, nil, nil, nil, al_cdr(al_cdr(al_cdr(F)))];
            false -> xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F))))
        end
    end,
    case al_truthy(ShapeOk) of
        true ->
            Genp = ((is_list(Hdr) andalso Hdr =/= []) andalso al_null(xa_mtp_hole_p(Hdr))),
            Tpset1 = case al_truthy(Genp) of
                true -> xa_str_list_to_avl(xa_mtp_tparam_names(al_cdr(Hdr), nil), Tpset);
                false -> Tpset
            end,
            Pr = xa_mtp_params(al_nth(2, F), Sc, Mlex, Env, Tpset1),
            Bsc = al_cdr(Pr),
            Nhdr = case al_truthy(xa_mtp_hole_p(Hdr)) of
                true -> xa_mtp_hole(Hdr, Mlex, Env);
                false -> case (al_truthy(Genp) andalso al_truthy(xa_mtp_hole_p(al_car(Hdr)))) of
                    true -> al_cons(xa_mtp_hole(al_car(Hdr), Mlex, Env), al_cdr(Hdr));
                    false -> Hdr
                end
            end,
            Nret = case al_truthy(al_nth(0, Sig)) of
                true -> xa_mtp_ret(al_nth(1, Sig), Bsc, Mlex, Env, Tpset1);
                false -> nil
            end,
            Nbody = case al_truthy(Isdm) of
                true -> xa_mtp_list(al_nth(4, Sig), Bsc, Mlex, Env, Tpset1);
                false -> xa_mtp_contracts_body(al_nth(4, Sig), Bsc, Mlex, Env, Tpset1, nil)
            end,
            Withcap = case al_truthy(al_nth(2, Sig)) of
                true -> al_cons(xa_mtp_opaque(al_nth(3, Sig), Mlex, Env), Nbody);
                false -> Nbody
            end,
            [al_car(F) | [Nhdr | al_cons(al_car(Pr), case al_truthy(al_nth(0, Sig)) of
    true -> ['->' | al_cons(Nret, Withcap)];
    false -> Withcap
end)]];
        false -> xa_mtp_opaque(F, Mlex, Env)
    end.

%% Lowercase names of a template def's generic type parameter symbols.
xa_mtp_tparam_names(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mtp_tparam_names(al_cdr(Tps), al_cons(string:lowercase(al_str(al_car(Tps))), Acc))
    end.

%% Validates that a template `let`/`let*`/`par-let` binding list has recognizable binder shapes before
%% scope-aware rewriting.
xa_mtp_bnds_ok(Bnds) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> nil;
            false -> B = al_car(Bnds),
            case ((is_atom(B) andalso (not (B =:= nil orelse B =:= []))) orelse
                al_truthy(xa_mtp_hole_p(B)) orelse
                ((is_list(B) andalso B =/= []) andalso
                    al_truthy(xa_proper_list_p(B)) andalso
                    al_pairp(al_cdr(B)) andalso
                    al_null(al_cdr(al_cdr(B))) andalso
                    (is_atom(al_car(B)) orelse
                        al_truthy(xa_mtp_hole_p(al_car(B))) orelse
                        (al_pairp(al_car(B)) andalso
                            (is_atom(al_car(al_car(B))) orelse al_truthy(xa_mtp_hole_p(al_car(al_car(B))))) andalso
                            al_pairp(al_cdr(al_car(B))) andalso
                            al_null(al_cdr(al_cdr(al_car(B)))))))) of
                true -> xa_mtp_bnds_ok(al_cdr(Bnds));
                false -> nil
            end
        end
    end.

%% rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
%% sees the binder itself as well (`xa-mod-rw-bnd-pair`).
xa_mtp_bnds_loop(Bnds, Sc, Isstar, Nsc, Mlex, Env, Tpset, Acc) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(lists:reverse(Acc), Nsc);
        false -> B = al_car(Bnds),
        case al_truthy(xa_mtp_hole_p(B)) of
            true -> xa_mtp_bnds_loop(
                al_cdr(Bnds),
                Sc,
                Isstar,
                Nsc,
                Mlex,
                Env,
                Tpset,
                al_cons(xa_mtp_hole(B, Mlex, Env), Acc)
            );
            false -> case (is_list(B) andalso B =/= []) of
                true -> Lhs = al_car(B),
                Init = xa_mtp_sub(
                    al_nth(1, B),
                    case al_truthy(Isstar) of
                        true -> Nsc;
                        false -> Sc
                    end,
                    Mlex,
                    Env,
                    Tpset
                ),
                Nlhs = case al_truthy(xa_mtp_hole_p(Lhs)) of
                    true -> xa_mtp_hole(Lhs, Mlex, Env);
                    false -> case (is_list(Lhs) andalso Lhs =/= []) of
                        true -> [
                            case al_truthy(xa_mtp_hole_p(al_car(Lhs))) of
                                true -> xa_mtp_hole(al_car(Lhs), Mlex, Env);
                                false -> al_car(Lhs)
                            end,
                            xa_mtp_rtype(
                                al_nth(1, Lhs),
                                Tpset,
                                Mlex,
                                Env,
                                xa_mtp_bind(
                                    Lhs,
                                    case al_truthy(Isstar) of
                                        true -> Nsc;
                                        false -> Sc
                                    end
                                )
                            )
                        ];
                        false -> Lhs
                    end
                end,
                xa_mtp_bnds_loop(
                    al_cdr(Bnds),
                    Sc,
                    Isstar,
                    xa_mtp_bind(Lhs, Nsc),
                    Mlex,
                    Env,
                    Tpset,
                    al_cons([Nlhs, Init], Acc)
                );
                false -> xa_mtp_bnds_loop(al_cdr(Bnds), Sc, Isstar, xa_mtp_bind(B, Nsc), Mlex, Env, Tpset, al_cons(B, Acc))
            end
        end
    end.

%% Rewrites a template `let`/`let*`/`par-let` with proper parallel/sequential scoping, falling back to
%% opaque on exotic shapes.
xa_mtp_let(F, Sc, Mlex, Env, Tpset) ->
    Bnds = al_nth(1, F),
    case al_null(al_pairp(al_cdr(F))) of
        true -> xa_mtp_opaque(F, Mlex, Env);
        false -> case al_truthy(xa_mtp_hole_p(Bnds)) of
            true -> [al_car(F) | al_cons(xa_mtp_hole(Bnds, Mlex, Env), xa_mtp_list(al_cdr(al_cdr(F)), Sc, Mlex, Env, Tpset))];
            false -> case al_truthy(xa_mtp_bnds_ok(Bnds)) of
                true -> Isstar = (string:lowercase(al_str(al_car(F))) =:= "let*"),
                Br = xa_mtp_bnds_loop(Bnds, Sc, Isstar, Sc, Mlex, Env, Tpset, nil),
                [al_car(F) | al_cons(al_car(Br), xa_mtp_list(al_cdr(al_cdr(F)), al_cdr(Br), Mlex, Env, Tpset))];
                false -> xa_mtp_opaque(F, Mlex, Env)
            end
        end
    end.

%% Rewrites a template `bind`/`mv-let` form, qualifying the producer in outer scope and body in extended binder scope.
xa_mtp_bind_form(F, Sc, Mlex, Env, Tpset) ->
    case (al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_truthy(xa_mtp_params_ok(al_nth(1, F)))) of
        true ->
            Pr = xa_mtp_params(al_nth(1, F), Sc, Mlex, Env, Tpset),
            [al_car(F) | [al_car(Pr) | al_cons(xa_mtp_sub(al_nth(2, F), Sc, Mlex, Env, Tpset), xa_mtp_list(al_cdr(al_cdr(al_cdr(F))), al_cdr(Pr), Mlex, Env, Tpset))]];
        false -> xa_mtp_opaque(F, Mlex, Env)
    end.

%% Rewrites all `cond` clauses inside a macro template while preserving unquote-hole clauses and dotted tails.
xa_mtp_cond_cls(Cls, Sc, Mlex, Env, Tpset, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> xa_mtp_rev_onto(Acc, Cls);
            false -> case al_truthy(xa_mtp_hole_p(Cls)) of
                true -> xa_mtp_rev_onto(Acc, xa_mtp_hole(Cls, Mlex, Env));
                false -> Cl = al_car(Cls),
                xa_mtp_cond_cls(
                    al_cdr(Cls),
                    Sc,
                    Mlex,
                    Env,
                    Tpset,
                    al_cons(case al_truthy(xa_mtp_hole_p(Cl)) of
                        true -> xa_mtp_hole(Cl, Mlex, Env);
                        false -> xa_mtp_list(Cl, Sc, Mlex, Env, Tpset)
                    end, Acc)
                )
            end
        end
    end.

%% Rewrites `case` clause bodies inside a macro template while keeping key datums opaque (only expanding unquote holes).
xa_mtp_case_cls(Cls, Sc, Mlex, Env, Tpset, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> xa_mtp_rev_onto(Acc, Cls);
            false -> case al_truthy(xa_mtp_hole_p(Cls)) of
                true -> xa_mtp_rev_onto(Acc, xa_mtp_hole(Cls, Mlex, Env));
                false -> Cl = al_car(Cls),
                xa_mtp_case_cls(
                    al_cdr(Cls),
                    Sc,
                    Mlex,
                    Env,
                    Tpset,
                    al_cons(case al_truthy(xa_mtp_hole_p(Cl)) of
                        true -> xa_mtp_hole(Cl, Mlex, Env);
                        false -> case (is_list(Cl) andalso Cl =/= []) of
                            true -> al_cons(xa_mtp_opaque(al_car(Cl), Mlex, Env), xa_mtp_list(al_cdr(Cl), Sc, Mlex, Env, Tpset));
                            false -> Cl
                        end
                    end, Acc)
                )
            end
        end
    end.

%% Explicit-stack check detecting whether a template match pattern contains any `,` or `,@` unquote holes.
xa_mtp_pat_has_hole(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_truthy(xa_mtp_hole_p(al_car(Stk))) of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_mtp_pat_has_hole([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))]);
                false -> xa_mtp_pat_has_hole(al_cdr(Stk))
            end
        end
    end.

%% Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
%% `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
xa_mtp_pat_syms(Stk, Sc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Sc;
        false -> case is_atom(al_car(Stk)) of
            true -> S = string:lowercase(al_str(al_car(Stk))),
            case (al_null(al_car(Stk)) orelse (S =:= "_") orelse (S =:= "t")) of
                true -> xa_mtp_pat_syms(al_cdr(Stk), Sc);
                false -> xa_mtp_pat_syms(al_cdr(Stk), xa_avl_put(S, true, Sc))
            end;
            false -> case al_pairp(al_car(Stk)) of
                true -> P = al_car(Stk),
                Rem = al_cdr(Stk),
                case (is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                    true ->
                        Hs = string:lowercase(al_str(al_car(P))),
                        case ((Hs =:= "quote") orelse (Hs =:= "__xa_vec_lit")) of
                            true -> xa_mtp_pat_syms(Rem, Sc);
                            false -> case ((Hs =:= ":") andalso al_pairp(al_cdr(P))) of
                                true -> xa_mtp_pat_syms(al_cons(al_car(al_cdr(P)), Rem), Sc);
                                false -> case ((al_len(Hs) > 1) andalso (al_at(Hs, 0) =:= 58)) of
                                    true -> case al_null(al_cdr(P)) of
                                        true -> Pun = al_sub(Hs, 1, al_len(Hs)),
                                        case ((Pun =:= "_") orelse (Pun =:= "t") orelse (Pun =:= "nil")) of
                                            true -> xa_mtp_pat_syms(Rem, Sc);
                                            false -> xa_mtp_pat_syms(Rem, xa_avl_put(Pun, true, Sc))
                                        end;
                                        false -> case (al_pairp(al_cdr(P)) andalso
                                            is_atom(al_car(al_cdr(P))) andalso
                                            (string:lowercase(al_str(al_car(al_cdr(P)))) =:= ":opt") andalso
                                            al_pairp(al_cdr(al_cdr(P)))) of
                                            true -> xa_mtp_pat_syms(al_cons(al_car(al_cdr(al_cdr(P))), Rem), Sc);
                                            false -> xa_mtp_pat_syms(al_cons(al_cdr(P), Rem), Sc)
                                        end
                                    end;
                                    false -> xa_mtp_pat_syms(al_cons(al_cdr(P), Rem), Sc)
                                end
                            end
                        end;
                    false -> xa_mtp_pat_syms([al_car(P) | al_cons(al_cdr(P), Rem)], Sc)
                end;
                false -> xa_mtp_pat_syms(al_cdr(Stk), Sc)
            end
        end
    end.

%% Rewrites `match`/`recv-match` clauses in a macro template with pattern-bound variables shadowing module bindings.
xa_mtp_match_cls(Cls, Isrecv, Sc, Mlex, Env, Tpset, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> xa_mtp_rev_onto(Acc, Cls);
            false -> case al_truthy(xa_mtp_hole_p(Cls)) of
                true -> xa_mtp_rev_onto(Acc, xa_mtp_hole(Cls, Mlex, Env));
                false -> Cl = al_car(Cls),
                xa_mtp_match_cls(
                    al_cdr(Cls),
                    Isrecv,
                    Sc,
                    Mlex,
                    Env,
                    Tpset,
                    al_cons(case al_truthy(xa_mtp_hole_p(Cl)) of
                        true -> xa_mtp_hole(Cl, Mlex, Env);
                        false -> case al_null((is_list(Cl) andalso Cl =/= [])) of
                            true -> Cl;
                            false -> case (al_truthy(Isrecv) andalso
                                al_pairp(al_car(Cl)) andalso
                                is_atom(al_car(al_car(Cl))) andalso
                                (string:lowercase(al_str(al_car(al_car(Cl)))) =:= ":after") andalso
                                al_pairp(al_cdr(al_car(Cl)))) of
                                true -> al_cons([al_car(al_car(Cl)), xa_mtp_sub(al_nth(1, al_car(Cl)), Sc, Mlex, Env, Tpset)], xa_mtp_list(al_cdr(Cl), Sc, Mlex, Env, Tpset));
                                false -> case al_truthy(xa_mtp_pat_has_hole([al_car(Cl)])) of
                                    true -> al_cons(xa_mtp_opaque(al_car(Cl), Mlex, Env), xa_mtp_list(al_cdr(Cl), xa_mtp_pat_syms([al_car(Cl)], Sc), Mlex, Env, Tpset));
                                    false -> Pr = xa_mod_pat_eval(al_car(Cl), nil, Env, Sc, nil),
                                    al_cons(al_car(Pr), xa_mtp_list(al_cdr(Cl), al_cdr(Pr), Mlex, Env, Tpset))
                                end
                            end
                        end
                    end, Acc)
                )
            end
        end
    end.

%% Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable `__xa_b_*` aliases.
xa_mtp_call_head(S, Sc, Env) ->
    R = xa_mtp_sym(S, Sc, Env),
    case (is_atom(R) andalso (R =:= S) andalso (not (S =:= nil orelse S =:= []))) of
        true ->
            Nm = string:lowercase(al_str(S)),
            case (al_null(xa_sb_has_p(Nm, Sc)) andalso al_truthy(xa_mtp_shielded_bi_p(Nm))) of
                true -> al_sym(("__xa_b_" ++ Nm));
                false -> R
            end;
        false -> R
    end.

%% Rewrites a template `if-some` or `when-some` form with sequential binder scoping over `then`/body only (not `else`).
xa_mtp_some_form(F, IsIf, Sc, Mlex, Env, Tpset) ->
    case al_null(al_pairp(al_cdr(F))) of
        true -> xa_mtp_opaque(F, Mlex, Env);
        false ->
            Spec = al_nth(1, F),
            Rest = al_cdr(al_cdr(F)),
            case al_truthy(xa_mtp_hole_p(Spec)) of
                true -> [al_car(F) | al_cons(xa_mtp_hole(Spec, Mlex, Env), xa_mtp_list(Rest, Sc, Mlex, Env, Tpset))];
                false -> case ((is_list(Spec) andalso Spec =/= []) andalso
                    (is_atom(al_car(Spec)) orelse al_truthy(xa_mtp_hole_p(al_car(Spec)))) andalso
                    al_truthy(xa_proper_list_p(Spec)) andalso
                    (xa_list_len(Spec) =:= 2)) of
                    true -> Br = xa_mtp_bnds_loop([Spec], Sc, true, Sc, Mlex, Env, Tpset, nil),
                    Nspec = al_car(al_car(Br)),
                    Bsc = al_cdr(Br),
                    case (al_truthy(IsIf) andalso (is_list(Rest) andalso Rest =/= [])) of
                        true -> [al_car(F) | [Nspec | al_cons(xa_mtp_sub(al_car(Rest), Bsc, Mlex, Env, Tpset), xa_mtp_list(al_cdr(Rest), Sc, Mlex, Env, Tpset))]];
                        false -> [al_car(F) | al_cons(Nspec, xa_mtp_list(Rest, Bsc, Mlex, Env, Tpset))]
                    end;
                    false -> case ((is_list(Spec) andalso Spec =/= []) andalso al_truthy(xa_mtp_bnds_ok(Spec))) of
                        true -> Br_1 = xa_mtp_bnds_loop(Spec, Sc, true, Sc, Mlex, Env, Tpset, nil),
                        Bsc_1 = al_cdr(Br_1),
                        case (al_truthy(IsIf) andalso (is_list(Rest) andalso Rest =/= [])) of
                            true -> [al_car(F) | [al_car(Br_1) | al_cons(xa_mtp_sub(al_car(Rest), Bsc_1, Mlex, Env, Tpset), xa_mtp_list(al_cdr(Rest), Sc, Mlex, Env, Tpset))]];
                            false -> [al_car(F) | al_cons(al_car(Br_1), xa_mtp_list(Rest, Bsc_1, Mlex, Env, Tpset))]
                        end;
                        false -> xa_mtp_opaque(F, Mlex, Env)
                    end
                end
            end
    end.

%% Rewrites a template `if-match` or `when-match` form, scoping pattern binders over `then`/body only (not `else`).
xa_mtp_ifmatch_form(F, IsIf, Sc, Mlex, Env, Tpset) ->
    case (al_null(al_pairp(al_cdr(F))) orelse al_null(al_pairp(al_cdr(al_cdr(F))))) of
        true -> xa_mtp_opaque(F, Mlex, Env);
        false ->
            Pat = al_nth(1, F),
            Nscrut = xa_mtp_sub(al_nth(2, F), Sc, Mlex, Env, Tpset),
            Rest = al_cdr(al_cdr(al_cdr(F))),
            Pr = case al_truthy(xa_mtp_pat_has_hole([Pat])) of
                true -> al_cons(xa_mtp_opaque(Pat, Mlex, Env), xa_mtp_pat_syms([Pat], Sc));
                false -> xa_mod_pat_eval(Pat, nil, Env, Sc, nil)
            end,
            Npat = al_car(Pr),
            Psc = al_cdr(Pr),
            case (al_truthy(IsIf) andalso (is_list(Rest) andalso Rest =/= [])) of
                true -> [al_car(F) | [Npat | [Nscrut | al_cons(xa_mtp_sub(al_car(Rest), Psc, Mlex, Env, Tpset), xa_mtp_list(al_cdr(Rest), Sc, Mlex, Env, Tpset))]]];
                false -> [al_car(F) | [Npat | al_cons(Nscrut, xa_mtp_list(Rest, Psc, Mlex, Env, Tpset))]]
            end
    end.

%% Core scope-aware macro-template walker qualifying free module symbols while threading `tpset` into nested
%% type annotations and leaving binders, quotes, and decls intact.
xa_mtp_expr_tp(F, Sc, Mlex, Env, Tpset) ->
    case al_null((is_list(F) andalso F =/= [])) of
        true -> case (is_atom(F) andalso (not (F =:= nil orelse F =:= []))) of
            true -> xa_mtp_sym(F, Sc, Env);
            false -> F
        end;
        false -> case al_truthy(xa_mtp_hole_p(F)) of
            true -> xa_mtp_hole(F, Mlex, Env);
            false -> case al_null(xa_proper_list_p(F)) of
                true -> xa_mtp_opaque(F, Mlex, Env);
                false -> case al_null(is_atom(al_car(F))) of
                    true -> xa_mtp_list(F, Sc, Mlex, Env, Tpset);
                    false -> Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "quote") orelse
                        (Hn =:= "__xa_vec_lit") orelse
                        (Hn =:= "quasiquote") orelse
                        (Hn =:= "unquote") orelse
                        (Hn =:= "unquote-splicing") orelse
                        (Hn =:= "struct") orelse
                        (Hn =:= "defstruct") orelse
                        (Hn =:= "data") orelse
                        (Hn =:= "type") orelse
                        (Hn =:= "module") orelse
                        (Hn =:= "import") orelse
                        (Hn =:= "export")) of
                        true -> xa_mtp_opaque(F, Mlex, Env);
                        false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                            true -> xa_mtp_let(F, Sc, Mlex, Env, Tpset);
                            false -> case (Hn =:= "lambda") of
                                true -> xa_mtp_lambda(F, Sc, Mlex, Env, Tpset);
                                false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                    true -> xa_mtp_bind_form(F, Sc, Mlex, Env, Tpset);
                                    false -> case ((Hn =:= "if-some") orelse (Hn =:= "when-some")) of
                                        true -> xa_mtp_some_form(F, (Hn =:= "if-some"), Sc, Mlex, Env, Tpset);
                                        false -> case ((Hn =:= "if-match") orelse (Hn =:= "when-match")) of
                                            true -> xa_mtp_ifmatch_form(F, (Hn =:= "if-match"), Sc, Mlex, Env, Tpset);
                                            false -> case ((Hn =:= "def") orelse
                                                (Hn =:= "defun") orelse
                                                (Hn =:= "def-") orelse
                                                (Hn =:= "defun-local") orelse
                                                (Hn =:= "defmacro")) of
                                                true -> xa_mtp_def(F, Sc, Mlex, Env, Tpset);
                                                false -> case (Hn =:= "cond") of
                                                    true -> al_cons(al_car(F), xa_mtp_cond_cls(al_cdr(F), Sc, Mlex, Env, Tpset, nil));
                                                    false -> case (Hn =:= "case") of
                                                        true -> case al_pairp(al_cdr(F)) of
                                                            true -> [al_car(F) | al_cons(xa_mtp_sub(al_nth(1, F), Sc, Mlex, Env, Tpset), xa_mtp_case_cls(al_cdr(al_cdr(F)), Sc, Mlex, Env, Tpset, nil))];
                                                            false -> F
                                                        end;
                                                        false -> case (Hn =:= "match") of
                                                            true -> case al_pairp(al_cdr(F)) of
                                                                true -> [al_car(F) | al_cons(xa_mtp_sub(al_nth(1, F), Sc, Mlex, Env, Tpset), xa_mtp_match_cls(al_cdr(al_cdr(F)), nil, Sc, Mlex, Env, Tpset, nil))];
                                                                false -> F
                                                            end;
                                                            false -> case (Hn =:= "recv-match") of
                                                                true -> al_cons(al_car(F), xa_mtp_match_cls(al_cdr(F), true, Sc, Mlex, Env, Tpset, nil));
                                                                false -> case ((Hn =:= "if") orelse
                                                                    (Hn =:= "and") orelse
                                                                    (Hn =:= "or") orelse
                                                                    (Hn =:= "progn") orelse
                                                                    (Hn =:= "__xa_while") orelse
                                                                    (Hn =:= "catch-return") orelse
                                                                    (Hn =:= "return-val") orelse
                                                                    (Hn =:= "values") orelse
                                                                    (Hn =:= "with-arena") orelse
                                                                    (Hn =:= "future") orelse
                                                                    (Hn =:= "->>")) of
                                                                    true -> al_cons(al_car(F), xa_mtp_list(al_cdr(F), Sc, Mlex, Env, Tpset));
                                                                    false -> al_cons(xa_mtp_call_head(al_car(F), Sc, Env), xa_mtp_list(al_cdr(F), Sc, Mlex, Env, Tpset))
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

%% Entry point for scope-aware macro-template expression walking with an initially empty type-parameter set.
xa_mtp_expr(F, Sc, Mlex, Env) ->
    xa_mtp_expr_tp(F, Sc, Mlex, Env, nil).

%% names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site
xa_mtp_def_names(Stk, Sc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Sc;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_mtp_def_names(al_cdr(Stk), Sc);
            false -> X = al_car(Stk),
            Hd = al_car(X),
            Hn = case is_atom(Hd) of
                true -> string:lowercase(al_str(Hd));
                false -> ""
            end,
            Sc2 = case (((Hn =:= "def") orelse
                    (Hn =:= "defun") orelse
                    (Hn =:= "def-") orelse
                    (Hn =:= "defun-local") orelse
                    (Hn =:= "defmacro")) andalso
                al_pairp(al_cdr(X)) andalso
                (not al_null(xa_def_hdr_name(al_nth(1, X))))) of
                true -> xa_avl_put(string:lowercase(al_str(xa_def_hdr_name(al_nth(1, X)))), true, Sc);
                false -> Sc
            end,
            xa_mtp_def_names([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))], Sc2)
        end
    end.

%% Entry point for template hygiene rewriting; pre-seeds scope with names defined by the template so they
%% stay use-site local.
xa_mod_tpl_root(Form, Mlex, Env) ->
    xa_mtp_expr(Form, xa_mtp_def_names([Form], nil), Mlex, Env).

%% Element-by-element quasiquote rewriter for `__xa_vec_lit` bodies so literal `unquote`/`quasiquote` symbols
%% inside vectors never hijack the tail spine.
xa_mod_rw_qq_vec(Xs, Depth, Lex, Env, Kstk) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> xa_mod_rw_qq_cont(Xs, Lex, Env, Kstk);
        false -> xa_mod_rw_qq_eval(al_car(Xs), Depth, Lex, Env, al_cons([3, al_cdr(Xs), Depth], Kstk))
    end.

%% Explicit-stack quasiquote rewriter for non-template data: leaves template structure untouched and
%% qualifies depth-0 unquotes.
xa_mod_rw_qq_eval(Form, Depth, Lex, Env, Kstk) ->
    case al_null((is_list(Form) andalso Form =/= [])) of
        true -> xa_mod_rw_qq_cont(Form, Lex, Env, Kstk);
        false ->
            Hd = al_car(Form),
            Tl = al_cdr(Form),
            case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                true -> xa_mod_rw_qq_vec(Tl, Depth, Lex, Env, al_cons([1, Hd], Kstk));
                false -> case (is_atom(Hd) andalso
                    ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                        (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                    (is_list(Tl) andalso Tl =/= []) andalso
                    al_null(al_cdr(Tl))) of
                    true -> case (Depth =:= 0) of
                        true -> xa_mod_rw_qq_cont([Hd, xa_mod_rw_expr(al_car(Tl), Lex, Env)], Lex, Env, Kstk);
                        false -> xa_mod_rw_qq_eval(al_car(Tl), (Depth - 1), Lex, Env, al_cons([2, Hd], Kstk))
                    end;
                    false -> case (is_atom(Hd) andalso
                        (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                        (is_list(Tl) andalso Tl =/= []) andalso
                        al_null(al_cdr(Tl))) of
                        true -> xa_mod_rw_qq_eval(al_car(Tl), (Depth + 1), Lex, Env, al_cons([2, Hd], Kstk));
                        false -> xa_mod_rw_qq_eval(Hd, Depth, Lex, Env, al_cons([0, Tl, Depth], Kstk))
                    end
                end
            end
    end.

%% Continuation step of `xa-mod-rw-qq-eval` rebuilding rewritten quasiquote cons trees and nested unquote wrappers.
xa_mod_rw_qq_cont(Val, Lex, Env, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> xa_mod_rw_qq_eval(al_nth(1, Fr), al_nth(2, Fr), Lex, Env, al_cons([1, Val], Rem));
                false -> case (Kind =:= 1) of
                    true -> xa_mod_rw_qq_cont(al_cons(al_nth(1, Fr), Val), Lex, Env, Rem);
                    false -> case (Kind =:= 3) of
                        true -> xa_mod_rw_qq_vec(al_nth(1, Fr), al_nth(2, Fr), Lex, Env, al_cons([1, Val], Rem));
                        false -> xa_mod_rw_qq_cont([al_nth(1, Fr), Val], Lex, Env, Rem)
                    end
                end
            end
    end.

%% macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
%% macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
xa_mod_rw_csym(S, Lex, Env, Callp) ->
    R = xa_mod_rw_sym(S, Lex, nil, Env),
    case (al_truthy(Callp) andalso
        (not al_null(al_nth(7, Env))) andalso
        (not al_null(al_nth(0, Env))) andalso
        is_atom(S) andalso
        (not (S =:= nil orelse S =:= [])) andalso
        (not al_null(al_nth(10, Env)))) of
        true ->
            Nm = string:lowercase(al_str(S)),
            case (al_null(xa_sb_has_p(Nm, Lex)) andalso
                (not al_null(xa_sb_has_p(Nm, al_nth(10, Env)))) andalso
                (string:lowercase(al_str(R)) =:= (al_nth(0, Env) ++ ("/" ++ Nm)))) of
                true -> al_sym((al_nth(0, Env) ++ ("/__xa_mh_" ++ Nm)));
                false -> R
            end;
        false -> R
    end.

%% Main explicit-stack module-expression rewriter resolving imports, aliases, local defs, and hygienic
%% macro-time templates.
xa_mod_rw_expr_eval(Expr, Lex, Env, Kstk) ->
    case al_null((is_list(Expr) andalso Expr =/= [])) of
        true -> case is_atom(Expr) of
            true -> xa_mod_rw_expr_cont(xa_mod_rw_csym(Expr, Lex, Env, true), Lex, Env, Kstk);
            false -> xa_mod_rw_expr_cont(Expr, Lex, Env, Kstk)
        end;
        false -> case al_null(xa_mod_proper_list_p(al_cdr(Expr))) of
            true -> xa_mod_rw_expr_cont(Expr, Lex, Env, Kstk);
            false -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_mod_rw_expr_list(Expr, Lex, Env, Kstk);
                false ->
                    Hn = string:lowercase(al_str(Hd)),
                    case al_truthy(xa_str_in(Hn, "if-some", "when-some", "if-match", "when-match")) of
                        true -> xa_mod_rw_expr_cont(xa_mod_rw_bform(Hd, Hn, Args, Lex, Env), Lex, Env, Kstk);
                        false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> xa_mod_rw_expr_cont(
                                case ((Hn =:= "quote") andalso
                                    (not al_null(al_nth(7, Env))) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_truthy(xa_mfl_memq(Expr, al_nth(8, Env)))) of
                                    true -> [Hd, xa_mtp_sym(al_car(Args), nil, Env)];
                                    false -> Expr
                                end,
                                Lex,
                                Env,
                                Kstk
                            );
                            false -> case (Hn =:= "quasiquote") of
                                true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                    true ->
                                        xa_mod_rw_expr_cont(
                                            [
                                                Hd,
                                                case ((not al_null(al_nth(7, Env))) andalso al_truthy(xa_mfl_memq(Expr, al_nth(8, Env)))) of
                                                    true -> xa_mod_tpl_root(al_car(Args), Lex, Env);
                                                    false -> xa_mod_rw_qq_eval(al_car(Args), 0, Lex, Env, nil)
                                                end
                                            ],
                                            Lex,
                                            Env,
                                            Kstk
                                        );
                                    false -> error("Malformed quasiquote: expects 1 argument")
                                end;
                                false -> case (Hn =:= "module") of
                                    true -> error("Module error: module must be at top level");
                                    false -> case (Hn =:= "import") of
                                        true -> error("Module error: (import ...) is only allowed at top level or inside (module ...)");
                                        false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            al_truthy(xa_mod_bnds_pair_list_p(al_car(Args)))) of
                                            true -> Bnds = al_car(Args),
                                            Body = al_cdr(Args),
                                            case (Bnds =:= nil orelse Bnds =:= []) of
                                                true -> xa_mod_rw_expr_list(Body, Lex, Env, al_cons([1, [Hd, nil]], Kstk));
                                                false ->
                                                    B0 = al_car(Bnds),
                                                    Nlhs = xa_mod_rw_bnd_pair(B0, Lex, nil, Env),
                                                    xa_mod_rw_expr_eval(
                                                        al_nth(1, B0),
                                                        Lex,
                                                        Env,
                                                        al_cons([2, Hd, nil, al_cdr(Bnds), Body, Nlhs, Lex, (Hn =:= "let*"), Lex], Kstk)
                                                    )
                                            end;
                                            false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                                (is_list(Args) andalso Args =/= []) andalso
                                                al_pairp(al_cdr(Args)) andalso
                                                al_truthy(xa_mod_proper_list_p(al_car(Args)))) of
                                                true -> Pr = xa_mod_rw_params(al_car(Args), Lex, Env),
                                                xa_mod_rw_expr_eval(
                                                    al_nth(1, Args),
                                                    Lex,
                                                    Env,
                                                    al_cons([3, Hd, al_nth(0, Pr), al_cdr(al_cdr(Args)), al_nth(1, Pr)], Kstk)
                                                );
                                                false -> case ((Hn =:= "lambda") andalso
                                                    (is_list(Args) andalso Args =/= []) andalso
                                                    al_truthy(xa_mod_proper_list_p(al_car(Args)))) of
                                                    true -> Lh = xa_parse_lambda_hdr(Args),
                                                    Pr_1 = xa_mod_rw_params(al_nth(0, Lh), Lex, Env),
                                                    Pfx = case al_truthy(al_nth(2, Lh)) of
                                                        true -> [Hd, al_nth(0, Pr_1), '->', xa_mod_rw_ret_sig(al_nth(3, Lh), al_nth(1, Pr_1), Env)];
                                                        false -> [Hd, al_nth(0, Pr_1)]
                                                    end,
                                                    xa_mod_rw_expr_list(al_nth(4, Lh), al_nth(1, Pr_1), Env, al_cons([1, Pfx], Kstk));
                                                    false -> case ((Hn =:= "case") andalso
                                                        (is_list(Args) andalso Args =/= []) andalso
                                                        al_truthy(xa_mod_all_proper_pairs_p(al_cdr(Args)))) of
                                                        true -> xa_mod_rw_expr_eval(al_car(Args), Lex, Env, al_cons([4, Hd, al_cdr(Args), Lex], Kstk));
                                                        false -> case ((Hn =:= "cond") andalso al_truthy(xa_mod_all_proper_pairs_p(Args))) of
                                                            true -> xa_mod_rw_expr_cond(Args, Lex, Env, Kstk);
                                                            false -> case ((Hn =:= "match") andalso
                                                                (is_list(Args) andalso Args =/= []) andalso
                                                                al_truthy(xa_mod_all_proper_pairs_p(al_cdr(Args)))) of
                                                                true -> xa_mod_rw_expr_eval(al_car(Args), Lex, Env, al_cons([6, Hd, al_cdr(Args), Lex], Kstk));
                                                                false -> case ((Hn =:= "recv-match") andalso al_truthy(xa_mod_all_proper_pairs_p(Args))) of
                                                                    true -> xa_mod_rw_expr_matchcls(Args, true, Lex, Env, al_cons([1, [Hd]], Kstk));
                                                                    false -> case ((Hn =:= "if") orelse
                                                                        (Hn =:= "and") orelse
                                                                        (Hn =:= "or") orelse
                                                                        (Hn =:= "progn") orelse
                                                                        (Hn =:= "__xa_while") orelse
                                                                        (Hn =:= "catch-return") orelse
                                                                        (Hn =:= "return-val") orelse
                                                                        (Hn =:= "values") orelse
                                                                        (Hn =:= "with-arena") orelse
                                                                        (Hn =:= "let") orelse
                                                                        (Hn =:= "let*") orelse
                                                                        (Hn =:= "par-let") orelse
                                                                        (Hn =:= "mv-let") orelse
                                                                        (Hn =:= "bind") orelse
                                                                        (Hn =:= "lambda") orelse
                                                                        (Hn =:= "case") orelse
                                                                        (Hn =:= "cond") orelse
                                                                        (Hn =:= "match") orelse
                                                                        (Hn =:= "recv-match") orelse
                                                                        (Hn =:= "future") orelse
                                                                        (Hn =:= "->>")) of
                                                                        true -> xa_mod_rw_expr_list(Args, Lex, Env, al_cons([1, [Hd]], Kstk));
                                                                        false -> case ((Hn =:= "pack-dyn") andalso (is_list(Args) andalso Args =/= [])) of
                                                                            true -> xa_mod_rw_expr_list(
                                                                                al_cdr(Args),
                                                                                Lex,
                                                                                Env,
                                                                                al_cons([1, [Hd, xa_mod_rw_dyn_spec(al_car(Args), xa_nth_safe(11, Env), Env)]], Kstk)
                                                                            );
                                                                            false -> case (Hn =:= "__xa_setq") of
                                                                                true -> V = xa_mod_rw_sym(al_car(Args), Lex, nil, Env),
                                                                                xa_mod_rw_expr_list(al_cdr(Args), Lex, Env, al_cons([1, [Hd, V]], Kstk));
                                                                                false -> Nhd = xa_mod_rw_csym(Hd, Lex, Env, xa_mfl_memq(Expr, al_nth(8, Env))),
                                                                                xa_mod_rw_expr_list(Args, Lex, Env, al_cons([1, [Nhd]], Kstk))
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

%% Explicit-stack helper rewriting every test and body expression of a `cond` form during module qualification.
xa_mod_rw_expr_cond(Cls, Lex, Env, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_mod_rw_expr_cont(['cond'], Lex, Env, Kstk);
        false ->
            xa_mod_rw_expr_list(
                al_car(Cls),
                Lex,
                Env,
                [[5, nil, al_cdr(Cls), Lex] | al_cons([1, ['cond']], Kstk)]
            )
    end.

%% Explicit-stack helper rewriting `case` clause bodies during module qualification while keeping key datums literal.
xa_mod_rw_expr_casecls(Cls, Lex, Env, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_mod_rw_expr_cont(nil, Lex, Env, Kstk);
        false ->
            Cl0 = al_car(Cls),
            xa_mod_rw_expr_list(al_cdr(Cl0), Lex, Env, al_cons([7, nil, al_cdr(Cls), al_car(Cl0), Lex], Kstk))
    end.

%% Explicit-stack helper qualifying `match`/`recv-match` patterns, `:after` timeouts, and arm bodies with pattern scope.
xa_mod_rw_expr_matchcls(Cls, Isrecv, Lex, Env, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_mod_rw_expr_cont(nil, Lex, Env, Kstk);
        false ->
            Cl0 = al_car(Cls),
            case (al_truthy(Isrecv) andalso
                al_pairp(al_car(Cl0)) andalso
                is_atom(al_car(al_car(Cl0))) andalso
                (string:lowercase(al_str(al_car(al_car(Cl0)))) =:= ":after")) of
                true ->
                    A0 = al_car(Cl0),
                    xa_mod_rw_expr_eval(
                        al_nth(1, A0),
                        Lex,
                        Env,
                        al_cons([9, nil, al_cdr(Cls), al_cdr(Cl0), Isrecv, Lex], Kstk)
                    );
                false ->
                    Pr = xa_mod_pat_eval(al_car(Cl0), nil, Env, Lex, nil),
                    Npat = al_car(Pr),
                    Clex = al_cdr(Pr),
                    xa_mod_rw_expr_list(al_cdr(Cl0), Clex, Env, al_cons([8, nil, al_cdr(Cls), Npat, Isrecv, Lex], Kstk))
            end
    end.

%% Continuation machine for `xa-mod-rw-expr-eval` reconstructing qualified `let*`, `mv-let`, `case`, `cond`,
%% and `match` forms.
xa_mod_rw_expr_cont(Val, Lex, Env, Kstk) ->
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
                    true -> xa_mod_rw_expr_cont(lists:reverse(Ndone), Lex, Env, Rem);
                    false ->
                        xa_mod_rw_expr_eval(
                            al_car(Todo),
                            al_nth(3, Fr),
                            Env,
                            al_cons([0, Ndone, al_cdr(Todo), al_nth(3, Fr)], Rem)
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> xa_mod_rw_expr_cont(xa_append_fast(al_nth(1, Fr), Val), Lex, Env, Rem);
                    false -> case (Kind =:= 2) of
                        true -> Hd = al_nth(1, Fr),
                        Ndone_1 = al_cons([al_nth(5, Fr), Val], al_nth(2, Fr)),
                        Btodo = al_nth(3, Fr),
                        Body = al_nth(4, Fr),
                        Curlex = al_nth(6, Fr),
                        Isstar = al_nth(7, Fr),
                        Baselex = al_nth(8, Fr),
                        Vn = string:lowercase(al_str(xa_mac_bnd_var([al_nth(5, Fr), nil]))),
                        Nextlex = case al_truthy(Isstar) of
                            true -> xa_avl_put(Vn, true, Curlex);
                            false -> Curlex
                        end,
                        case (Btodo =:= nil orelse Btodo =:= []) of
                            true ->
                                Rbnds = lists:reverse(Ndone_1),
                                FLex = case al_truthy(Isstar) of
                                    true -> Nextlex;
                                    false -> xa_mod_lex_add_bnds(Rbnds, Baselex)
                                end,
                                xa_mod_rw_expr_list(Body, FLex, Env, al_cons([1, [Hd, Rbnds]], Rem));
                            false ->
                                Bn = al_car(Btodo),
                                Nlhs = xa_mod_rw_bnd_pair(Bn, Nextlex, nil, Env),
                                xa_mod_rw_expr_eval(
                                    al_nth(1, Bn),
                                    Nextlex,
                                    Env,
                                    al_cons([2, Hd, Ndone_1, al_cdr(Btodo), Body, Nlhs, Nextlex, Isstar, Baselex], Rem)
                                )
                        end;
                        false -> case (Kind =:= 3) of
                            true -> xa_mod_rw_expr_list(
                                al_nth(3, Fr),
                                al_nth(4, Fr),
                                Env,
                                al_cons([1, [al_nth(1, Fr), al_nth(2, Fr), Val]], Rem)
                            );
                            false -> case (Kind =:= 4) of
                                true -> xa_mod_rw_expr_casecls(al_nth(2, Fr), al_nth(3, Fr), Env, al_cons([1, [al_nth(1, Fr), Val]], Rem));
                                false -> case (Kind =:= 5) of
                                    true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                                    Todo_1 = al_nth(2, Fr),
                                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                                        true -> xa_mod_rw_expr_cont(lists:reverse(Ndone_2), Lex, Env, Rem);
                                        false ->
                                            xa_mod_rw_expr_list(
                                                al_car(Todo_1),
                                                al_nth(3, Fr),
                                                Env,
                                                al_cons([5, Ndone_2, al_cdr(Todo_1), al_nth(3, Fr)], Rem)
                                            )
                                    end;
                                    false -> case (Kind =:= 6) of
                                        true -> xa_mod_rw_expr_matchcls(
                                            al_nth(2, Fr),
                                            nil,
                                            al_nth(3, Fr),
                                            Env,
                                            al_cons([1, [al_nth(1, Fr), Val]], Rem)
                                        );
                                        false -> case (Kind =:= 7) of
                                            true -> Ncl = al_cons(al_nth(3, Fr), Val),
                                            Ndone_3 = al_cons(Ncl, al_nth(1, Fr)),
                                            Todo_2 = al_nth(2, Fr),
                                            case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                                true -> xa_mod_rw_expr_cont(lists:reverse(Ndone_3), Lex, Env, Rem);
                                                false ->
                                                    Nxt = al_car(Todo_2),
                                                    xa_mod_rw_expr_list(
                                                        al_cdr(Nxt),
                                                        al_nth(4, Fr),
                                                        Env,
                                                        al_cons([7, Ndone_3, al_cdr(Todo_2), al_car(Nxt), al_nth(4, Fr)], Rem)
                                                    )
                                            end;
                                            false -> case (Kind =:= 8) of
                                                true -> Ncl_1 = al_cons(al_nth(3, Fr), Val),
                                                Ndone_4 = al_cons(Ncl_1, al_nth(1, Fr)),
                                                Todo_3 = al_nth(2, Fr),
                                                case (Todo_3 =:= nil orelse Todo_3 =:= []) of
                                                    true -> xa_mod_rw_expr_cont(lists:reverse(Ndone_4), Lex, Env, Rem);
                                                    false ->
                                                        Nxt_1 = al_car(Todo_3),
                                                        case (al_truthy(al_nth(4, Fr)) andalso
                                                            al_pairp(al_car(Nxt_1)) andalso
                                                            is_atom(al_car(al_car(Nxt_1))) andalso
                                                            (string:lowercase(al_str(al_car(al_car(Nxt_1)))) =:= ":after")) of
                                                            true ->
                                                                xa_mod_rw_expr_eval(
                                                                    al_nth(1, al_car(Nxt_1)),
                                                                    al_nth(5, Fr),
                                                                    Env,
                                                                    al_cons([9, Ndone_4, al_cdr(Todo_3), al_cdr(Nxt_1), true, al_nth(5, Fr)], Rem)
                                                                );
                                                            false ->
                                                                Pr = xa_mod_pat_eval(al_car(Nxt_1), nil, Env, al_nth(5, Fr), nil),
                                                                xa_mod_rw_expr_list(
                                                                    al_cdr(Nxt_1),
                                                                    al_cdr(Pr),
                                                                    Env,
                                                                    al_cons([8, Ndone_4, al_cdr(Todo_3), al_car(Pr), al_nth(4, Fr), al_nth(5, Fr)], Rem)
                                                                )
                                                        end
                                                end;
                                                false -> Abody = xa_mod_rw_exprs(al_nth(3, Fr), al_nth(5, Fr), Env),
                                                Ncl_2 = al_cons([':after', Val], Abody),
                                                Ndone_5 = al_cons(Ncl_2, al_nth(1, Fr)),
                                                Todo_4 = al_nth(2, Fr),
                                                case (Todo_4 =:= nil orelse Todo_4 =:= []) of
                                                    true -> xa_mod_rw_expr_cont(lists:reverse(Ndone_5), Lex, Env, Rem);
                                                    false ->
                                                        Nxt_2 = al_car(Todo_4),
                                                        Pr_1 = xa_mod_pat_eval(al_car(Nxt_2), nil, Env, al_nth(5, Fr), nil),
                                                        xa_mod_rw_expr_list(
                                                            al_cdr(Nxt_2),
                                                            al_cdr(Pr_1),
                                                            Env,
                                                            al_cons([8, Ndone_5, al_cdr(Todo_4), al_car(Pr_1), true, al_nth(5, Fr)], Rem)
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

%% Entry point qualifying all module-scoped references in an expression under a given lexical scope.
xa_mod_rw_expr(Expr, Lex, Env) ->
    xa_mod_rw_expr_eval(Expr, Lex, Env, nil).

%% Qualifies a list of expressions under a shared lexical scope during module expansion.
xa_mod_rw_exprs(Xs, Lex, Env) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> xa_mod_rw_exprs_loop(Xs, Lex, Env, nil)
    end.

%% Tail-recursive driver applying `xa-mod-rw-expr` across a list of expressions.
xa_mod_rw_exprs_loop(Xs, Lex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mod_rw_exprs_loop(al_cdr(Xs), Lex, Env, al_cons(xa_mod_rw_expr(al_car(Xs), Lex, Env), Acc))
    end.

%% Adds all parameter names of a `defun`/`lambda` to the lexical scope AVL set before rewriting predicates and bodies
%% (stopping at a bare-symbol or dotted parameter tail, which the post-expansion shape check rejects).
xa_mod_param_lex_loop(Ps, Lex) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Lex;
        false ->
            P = al_car(Ps),
            Nm = string:lowercase(case (is_list(P) andalso P =/= []) of
    true -> al_str(al_car(P));
    false -> al_str(P)
end),
            xa_mod_param_lex_loop(al_cdr(Ps), xa_avl_put(Nm, true, Lex))
    end.

%% Qualifies parameter type annotations and optional refinement predicates while building the rewritten parameter list;
%% a bare-symbol or dotted parameter tail is kept verbatim so the post-expansion shape check still reports it.
xa_mod_rw_params_loop(Ps, Lex, Env, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(Acc), Lex];
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> [xa_rev_prepend(Acc, Ps), Lex];
            false -> xa_mod_rw_params_loop(
                al_cdr(Ps),
                Lex,
                Env,
                al_cons(xa_mod_rw_param_spec(al_car(Ps), Lex, Env), Acc)
            )
        end
    end.

%% Qualifies one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
%% `(x . T)`, extra elements, a dotted tail) so the post-expansion checks reject it exactly as in a module-free program.
xa_mod_rw_param_spec(P, Lex, Env) ->
    case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
        true ->
            Nt = xa_mod_rw_type_lex(al_nth(1, P), xa_nth_safe(11, Env), Env, Lex),
            Tl = al_cdr(al_cdr(P)),
            case (is_list(Tl) andalso Tl =/= []) of
                true -> [al_car(P) | [Nt | al_cons(xa_mod_rw_expr(al_car(Tl), Lex, Env), al_cdr(Tl))]];
                false -> [al_car(P) | al_cons(Nt, Tl)]
            end;
        false -> P
    end.

%% Qualifies a parameter list and returns `(rewritten-params extended-lex-scope)` with parameters in scope
%% for predicates.
xa_mod_rw_params(Ps, Lex, Env) ->
    Nlex = xa_mod_param_lex_loop(Ps, Lex),
    xa_mod_rw_params_loop(Ps, Nlex, Env, nil).

%% Qualifies leading `requires`/`ensures`/`decreases` clauses (adding `result` to scope for `ensures`) and
%% the function body.
xa_mod_rw_contracts_body(Xs, Lex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Xs),
            case ((not al_null(al_cdr(Xs))) andalso (is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "ensures") of
                        true -> Elex = xa_avl_put("result", true, Lex),
                        xa_mod_rw_contracts_body(
                            al_cdr(Xs),
                            Lex,
                            Env,
                            al_cons(al_cons(al_car(F), xa_mod_rw_exprs(al_cdr(F), Elex, Env)), Acc)
                        );
                        false -> case ((Hn =:= "requires") orelse (Hn =:= "decreases")) of
                            true -> xa_mod_rw_contracts_body(
                                al_cdr(Xs),
                                Lex,
                                Env,
                                al_cons(al_cons(al_car(F), xa_mod_rw_exprs(al_cdr(F), Lex, Env)), Acc)
                            );
                            false -> xa_mod_rw_exprs_rev(Xs, Lex, Env, Acc)
                        end
                    end;
                false -> xa_mod_rw_exprs_rev(Xs, Lex, Env, Acc)
            end
    end.

%% Tail-recursively qualifies remaining body forms onto an existing reversed accumulator.
xa_mod_rw_exprs_rev(Xs, Lex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mod_rw_exprs_rev(al_cdr(Xs), Lex, Env, al_cons(xa_mod_rw_expr(al_car(Xs), Lex, Env), Acc))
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

