% [Alien pure view (erlang) | 220 fns, 0 structs | 39 effectful]
-module(alien_mod).
-export([xa_xao_add_mod_exps/3, xa_xao_scan_mod_exps/3, xa_xao_unit_mod_exports/2, xa_xao_collect_priv_rmap/3, xa_xao_arw_list/4, xa_xao_arw_qq_vec/5, xa_xao_arw_qq/5, xa_xao_arw_let_step/9, xa_xao_arw_case/4, xa_xao_arw_match_cl/7, xa_xao_arw_ev/4, xa_xao_arw_co/2, xa_xao_append_dotted/2, xa_xao_rev_dotted/2, xa_xao_arw_exprs/4, xa_xao_arw_params_loop/4, xa_xao_arw_ret/3, xa_xao_arw_def_form/2, xa_xao_arw_mac_form/2, xa_xao_mac_exported_p/2, xa_xao_collect_pub_rmap/3, xa_xao_merge_avl_keys/3, xa_xao_merge_avl/2, xa_xao_split_unit_macs/5, xa_xao_pick_mset_macs/3, xa_xao_run_base_waves/6, xa_xao_expand_priv_mod_macs_with/3, xa_xao_expand_priv_mod_macs/2, xa_xao_index_unit_helpers/7, xa_xao_collect_unit_macs/6, xa_xao_prescan_types/2, xa_xao_mod_metas_to_entries/2, xa_xao_merge_unit_mods/3, xa_xao_prescan_mods/3, xa_xao_other_mod_metas/3, xa_xao_other_mods_for_unit/3, xa_xao_unit_defines_mod_p/2, xa_xao_collect_unit_priv_macs/5, xa_xao_filter_other_uid/3, xa_xao_strip_alias_defs/2, xa_xao_dedup_tagged_helpers/3, xa_xao_sib_forms_for_unit/5, xa_xao_pass1a_units/6, xa_xao_index_pass1a/5, xa_xao_mark_uids/3, xa_xao_pass1b_needed_uids/5, xa_xao_arw_mac_list/4, xa_xao_has_pending_sib_p/3, xa_xao_pass1b_pending_init/3, xa_xao_pass1b_wave/10, xa_xao_pass1b_finish/3, xa_xao_pass1b_fixpt/7, xa_xao_pass1_units/6, xa_xao_collect_priv_ext_helpers/7, xa_xao_priv_mac_ext_refs/2, xa_xao_unit_has_unqual_import_stk/1, xa_xao_imp_has_as_p/1, xa_xao_pass2_units/8, xa_xao_index_mac_map/2, xa_xao_sym_in_list_p/2, xa_xao_filter_tagged_data_syms/3, xa_xao_seed_mac_syms/4, xa_xao_tagged_extra_syms/2, xa_xao_reach_all_ext/10, xa_xao_reach_all/8, xa_xao_macgen_set/2, xa_xao_pick_top_calls/3, xa_xao_strip_tags/2, xa_xao_pick_gen_macs/6, xa_xao_harvest_macgen_units/7, xa_xao_param_names_only/2, xa_xao_param_args_only/2, xa_xao_alias_call/3, xa_xao_collect_mg_pub_syms/5, xa_xao_collect_mg_pub/6, xa_xao_collect_mg_priv_syms/8, xa_xao_collect_mg_priv/8, xa_xao_collect_mg_aliases/4, xa_xao_wrap_pre_items/2, xa_xao_mac_names_set/2, xa_xao_mangled_orig_name/1, xa_xao_collect_pub_aliases/4, xa_xao_pre_type_entries/3, xa_xao_macro_prelude/1, xa_xao_macro_prelude_with_types/3, xa_xao_check_unit_srcs/2, xa_xao_parse_unit_worker/1, xa_xao_vec_to_list_rev/4, xa_xao_parse_unit_srcs/2, xa_xao_parse_unit_srcs_seq/2, xa_xao_macro_prelude_srcs/1, xa_xao_alias_names_set/2, xa_xao_after_sep/1, xa_xao_unit_fn_names/2, xa_xao_is_mangled_helper_p/1, xa_xao_extract_other_prelude/4, xa_xao_read_pre_types/2, xa_xao_read_pre_mods/2, xa_xao_expand_unit_core/3, xa_xao_put_type_ext_syms/4, xa_xao_alias_hit_p/1, xa_xao_collect_mac_type_ext_refs/4, xa_xao_add_data_type_tags/2, xa_xao_expand_unit/3, xa_air_drv_join_errs/2, xa_air_pick_top_fn/2, xa_air_pick_top_fn_pfx/4, xa_air_build_fn_lbl_map_loop/3, xa_air_build_fn_lbl_map/2, xa_air_add_scan_def_lbls/2, xa_air_add_def_lbls_loop/3, xa_air_build_data_map_loop/2, xa_air_extra_pub_std_p/1, xa_air_embedded_std_fn_p/2, xa_air_collect_user_roots/3, xa_air_hook_mask_sym/2, xa_air_hook_mask_walk/5, xa_air_needed_hook_mask/3, xa_air_has_apply_loop/1, xa_air_rest_apply_plp_p/1, xa_air_std_roots/3, xa_air_shake_all_loop/4, xa_air_shake_all_std/1, xa_air_shake_pub_roots/4, xa_air_shake_mod/4, xa_air_dropped_user_fns/5, xa_air_check_dropped_user_fns/2, xa_air_cli_tc_mode/0, xa_air_prep_cmod_opts/9, xa_air_prep_cmod_tc/11, xa_air_prep_cmod_core/13, xa_air_prep_cmod_canon_tail/3, xa_air_prep_cmod_head/13, xa_air_mt_std_roots/3, xa_air_prep_cmod_tail/5, xa_air_prep_cmod/8, xa_air_opt_hl_fns_loop/4, xa_air_opt_hl_par_chunk/1, xa_air_opt_hl_split_loop/7, xa_air_opt_hl_merge_loop/4, xa_air_ptw_forbid_attr_p/1, xa_air_ptw_mod_pass_safe/2, xa_air_opt_hl_fns_opts/5, xa_air_opt_hl_fns/3, xa_air_opt_compile_hmod_opts/3, xa_air_opt_compile_hmod/2, xa_air_opt_verify_hmod_opts/3, xa_air_opt_verify_hmod/2, xa_str_last_byte/3, xa_str_digits_from_p/3, xa_air_strip_sroa_env/1, xa_air_lam_owner/1, xa_air_lbl_user_fid/2, xa_air_fn_bt_owner/2, xa_air_reg_lifted_lams_pfx_loop/4, xa_air_reg_lifted_lams_loop/3, xa_air_emit_lam_clos_loop/5, xa_air_lam_pair_p/1, xa_air_emit_lam_clos/4, xa_air_attach_prof_fid_one/3, xa_air_attach_prof_fids_loop/4, xa_air_preintern_data_loop/2, xa_emit_air_text/4, xa_emit_air_l_text/4, xa_air_h2l_text/1, xa_air_lower_src_h_text/1, xa_air_lower_src_l_text/1, xa_dump_air_mir_extract_jtbls/5, xa_dump_air_mir_jtbl_strs/2, xa_dump_air_mir_jtbls_sexp_loop/2, xa_dump_air_mir_jtbls_sexp/1, xa_dump_air_mir_fns_loop/7, xa_dump_air_mir_sexp_chunks/3, xa_dump_air_mir_sexp_core/3, xa_dump_air_mir_to/2, xa_dump_air_mir_o2_to/2, xa_dump_air_m4b_mir_to/2, xa_dump_air_m4b_mir_o2_to/2, xa_dump_air_a64_inst/1, xa_dump_air_a64_insts_loop/2, xa_dump_air_a64_insts/1, xa_dump_air_a64_fns_loop/8, xa_dump_air_a64_fns_ev_loop/9, xa_dump_air_a64_mir_sexp_core/2, xa_dump_air_a64_write/2, xa_dump_air_a64_append/2, xa_dump_air_a64_mir_to/2, xa_dump_air_a64_mir_o2_to/2, xa_dump_air_a64_s_lbls/2, xa_dump_air_a64_s_mir_to/2, xa_w13_st_src/1, xa_w13_st_fn_attrs/1, xa_w13_st_ret_line/1, xa_w13_st_reject_checks/2, xa_w13_st_air_checks/1, xa_w13_st_ops_ok_p/1, xa_w13_st_all_p/2, xa_w13_st_has_p/2, xa_w13_st_raises_p/2, xa_w13_st_mir_forms_p/1, xa_w13_st_be_checks/1, xa_w13_st_layout_checks/1, xa_w13_st_hook_checks/1, xa_w13_st_cflags_checks/1, xa_w13_st_nils/2, xa_w13_scaffold_selftest/0]).

%% Record `<mod>/<sym>` entries from a module `(export ...)` clause into the unit's exported-symbol AVL set.
xa_xao_add_mod_exps(Mname, Syms, Acc) ->
    case al_null((is_list(Syms) andalso Syms =/= [])) of
        true -> Acc;
        false ->
            S = al_car(Syms),
            case is_atom(S) of
                true ->
                    xa_xao_add_mod_exps(
                        Mname,
                        al_cdr(Syms),
                        xa_avl_put((Mname ++ ("/" ++ string:lowercase(al_str(S)))), true, Acc)
                    );
                false -> xa_xao_add_mod_exps(Mname, al_cdr(Syms), Acc)
            end
    end.

%% Scan a `(module <name> ...)` body for `(export ...)` clauses to determine which macros are exported.
xa_xao_scan_mod_exps(Mname, Body, Acc) ->
    case al_null((is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "export")) of
                true -> xa_xao_scan_mod_exps(Mname, al_cdr(Body), xa_xao_add_mod_exps(Mname, al_cdr(F), Acc));
                false -> xa_xao_scan_mod_exps(Mname, al_cdr(Body), Acc)
            end
    end.

%% Collect all exported `<mod>/<sym>` names across every `(module ...)` block in a compilation unit.
xa_xao_unit_mod_exports(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F))) of
                true ->
                    xa_xao_unit_mod_exports(
                        al_cdr(Forms),
                        xa_xao_scan_mod_exps(string:lowercase(al_str(al_nth(1, F))), al_cdr(al_cdr(F)), Acc)
                    );
                false -> xa_xao_unit_mod_exports(al_cdr(Forms), Acc)
            end
    end.

%% Build the per-unit mangling map (`name -> __xam_p<uid>_<name>`) for pure private helpers (`def-`/`defun-local`).
xa_xao_collect_priv_rmap(Forms, Uid, Rmap) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Rmap;
        false ->
            F = al_car(Forms),
            Fn = case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xa_proper_list_p(F)) andalso
                is_atom(al_car(F)) andalso
                (xa_list_len(F) >= 4)) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            case (not (Fn =:= nil orelse Fn =:= [])) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "def-") orelse (Hn =:= "defun-local")) of
                        true ->
                            Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
                            Nm = string:lowercase(al_str(Fn)),
                            case al_truthy(al_nth(2, Sig)) of
                                true -> xa_xao_collect_priv_rmap(al_cdr(Forms), Uid, Rmap);
                                false ->
                                    Mangled = al_sym(("__xam_p" ++ (al_str(Uid) ++ ("_" ++ Nm)))),
                                    xa_xao_collect_priv_rmap(al_cdr(Forms), Uid, xa_avl_put(Nm, Mangled, Rmap))
                            end;
                        false -> xa_xao_collect_priv_rmap(al_cdr(Forms), Uid, Rmap)
                    end;
                false -> xa_xao_collect_priv_rmap(al_cdr(Forms), Uid, Rmap)
            end
    end.

%% CPS helper alpha-renaming elements of a proper or dotted list during cross-unit XAO macro prelude mangling.
xa_xao_arw_list(Xs, Rmap, Lex, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_xao_arw_co(nil, Kstk);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_xao_arw_ev(al_car(Xs), Rmap, Lex, al_cons([0, nil, al_cdr(Xs), Rmap, Lex], Kstk));
            false -> xa_xao_arw_ev(Xs, Rmap, Lex, Kstk)
        end
    end.

%% Element-by-element XAO alpha-renamer for `__xa_vec_lit` inside quasiquote templates.
xa_xao_arw_qq_vec(Xs, Depth, Rmap, Lex, Kstk) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> xa_xao_arw_co(Xs, Kstk);
        false -> xa_xao_arw_qq(al_car(Xs), Depth, Rmap, Lex, al_cons([14, al_cdr(Xs), Depth, Rmap, Lex], Kstk))
    end.

%% CPS helper alpha-renaming only unquoted expressions inside `quasiquote` templates for XAO macro preludes.
xa_xao_arw_qq(Form, Depth, Rmap, Lex, Kstk) ->
    case al_null((is_list(Form) andalso Form =/= [])) of
        true -> xa_xao_arw_co(Form, Kstk);
        false ->
            Hd = al_car(Form),
            Tl = al_cdr(Form),
            case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                true -> xa_xao_arw_qq_vec(Tl, Depth, Rmap, Lex, al_cons([4, Hd], Kstk));
                false -> case (is_atom(Hd) andalso
                    ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                        (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                    (is_list(Tl) andalso Tl =/= []) andalso
                    al_null(al_cdr(Tl))) of
                    true -> case (Depth =:= 0) of
                        true -> xa_xao_arw_ev(al_car(Tl), Rmap, Lex, al_cons([5, Hd], Kstk));
                        false -> xa_xao_arw_qq(al_car(Tl), (Depth - 1), Rmap, Lex, al_cons([5, Hd], Kstk))
                    end;
                    false -> case (is_atom(Hd) andalso
                        (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                        (is_list(Tl) andalso Tl =/= []) andalso
                        al_null(al_cdr(Tl))) of
                        true -> xa_xao_arw_qq(al_car(Tl), (Depth + 1), Rmap, Lex, al_cons([5, Hd], Kstk));
                        false -> xa_xao_arw_qq(Hd, Depth, Rmap, Lex, al_cons([3, Tl, Depth, Rmap, Lex], Kstk))
                    end
                end
            end
    end.

%% CPS helper alpha-renaming `let`/`let*`/`par-let` binding RHSs and bodies while respecting lexical shadowing.
xa_xao_arw_let_step(Hd, Nd, Td, Body, Blex, IsSt, Olex, Rmap, Kstk) ->
    case (Td =:= nil orelse Td =:= []) of
        true -> xa_xao_arw_list(Body, Rmap, Blex, al_cons([1, [Hd, lists:reverse(Nd)]], Kstk));
        false ->
            B0 = al_car(Td),
            Nlex = case al_truthy(IsSt) of
                true -> Blex;
                false -> Olex
            end,
            case ((is_list(B0) andalso B0 =/= []) andalso
                al_pairp(al_cdr(B0)) andalso
                al_null(al_cdr(al_cdr(B0)))) of
                true -> xa_xao_arw_ev(
                    al_nth(1, B0),
                    Rmap,
                    Nlex,
                    al_cons([2, Hd, Nd, al_cdr(Td), Body, al_car(B0), xa_umac_bind_one_avl(al_car(B0), Blex), IsSt, Olex, Rmap], Kstk)
                );
                false -> case ((is_list(B0) andalso B0 =/= []) andalso al_null(al_cdr(B0))) of
                    true -> xa_xao_arw_let_step(
                        Hd,
                        al_cons(B0, Nd),
                        al_cdr(Td),
                        Body,
                        xa_umac_bind_one_avl(al_car(B0), Blex),
                        IsSt,
                        Olex,
                        Rmap,
                        Kstk
                    );
                    false -> case is_atom(B0) of
                        true -> xa_xao_arw_let_step(
                            Hd,
                            al_cons(B0, Nd),
                            al_cdr(Td),
                            Body,
                            xa_umac_bind_one_avl(B0, Blex),
                            IsSt,
                            Olex,
                            Rmap,
                            Kstk
                        );
                        false -> xa_xao_arw_list(Body, Rmap, Blex, al_cons([1, [Hd, xa_append_fast(lists:reverse(Nd), Td)]], Kstk))
                    end
                end
            end
    end.

%% CPS helper alpha-renaming `case` clause bodies while leaving datum heads untouched.
xa_xao_arw_case(Cls, Rmap, Lex, Kstk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> xa_xao_arw_co(Cls, Kstk);
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_xao_arw_list(al_cdr(Cl), Rmap, Lex, al_cons([6, nil, al_cdr(Cls), al_car(Cl), Rmap, Lex], Kstk));
                false -> xa_xao_arw_co(Cls, Kstk)
            end
    end.

%% CPS helper alpha-renaming `match`/`recv-match` clauses while shadowing pattern-bound variables.
xa_xao_arw_match_cl(Cl, Done, Rest, Isrecv, Rmap, Lex, Kstk) ->
    case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
        true -> xa_xao_arw_co(Cl, al_cons([8, Done, Rest, Isrecv, Rmap, Lex], Kstk));
        false ->
            Pat = al_car(Cl),
            Crem = al_cdr(Cl),
            case (al_truthy(Isrecv) andalso
                (is_list(Pat) andalso Pat =/= []) andalso
                is_atom(al_car(Pat)) andalso
                (string:lowercase(al_str(al_car(Pat))) =:= ":after") andalso
                al_pairp(al_cdr(Pat))) of
                true ->
                    xa_xao_arw_ev(
                        al_nth(1, Pat),
                        Rmap,
                        Lex,
                        al_cons([9, Done, Rest, al_car(Pat), Crem, Isrecv, Rmap, Lex], Kstk)
                    );
                false ->
                    Nlex = xa_umac_clause_pat_lex_avl(Pat, Lex),
                    xa_xao_arw_list(Crem, Rmap, Nlex, al_cons([7, Done, Rest, Pat, Isrecv, Rmap, Lex], Kstk))
            end
    end.

%% CPS-style AST alpha-renamer substituting unit-mangled `__xam_p<uid>_<name>` helper names across macro/helper bodies.
xa_xao_arw_ev(Expr, Rmap, Lex, Kstk) ->
    case is_atom(Expr) of
        true -> Sn = string:lowercase(al_str(Expr)),
        case al_null(xa_avl_get(Sn, Lex)) of
            true ->
                Hit = xa_avl_get(Sn, Rmap),
                xa_xao_arw_co(
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Expr;
                        false -> al_cdr(Hit)
                    end,
                    Kstk
                );
            false -> xa_xao_arw_co(Expr, Kstk)
        end;
        false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
            true -> xa_xao_arw_co(Expr, Kstk);
            false -> case al_null(is_atom(al_car(Expr))) of
                true -> xa_xao_arw_list(Expr, Rmap, Lex, Kstk);
                false -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                Hn = string:lowercase(al_str(al_car(Expr))),
                case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                    true -> xa_xao_arw_co(Expr, Kstk);
                    false -> case ((Hn =:= "quasiquote") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_null(al_cdr(Args))) of
                        true -> xa_xao_arw_qq(al_car(Args), 0, Rmap, Lex, al_cons([5, Hd], Kstk));
                        false -> case (((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) andalso
                            (is_list(Args) andalso Args =/= [])) of
                            true -> case al_pairp(al_car(Args)) of
                                true -> xa_xao_arw_let_step(Hd, nil, al_car(Args), al_cdr(Args), Lex, (Hn =:= "let*"), Lex, Rmap, Kstk);
                                false -> xa_xao_arw_list(al_cdr(Args), Rmap, Lex, al_cons([1, [Hd, al_car(Args)]], Kstk))
                            end;
                            false -> case (((Hn =:= "bind") orelse (Hn =:= "mv-let")) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args))) of
                                true -> Nlex = xa_umac_bind_ps_avl(al_car(Args), Lex),
                                xa_xao_arw_ev(
                                    al_nth(1, Args),
                                    Rmap,
                                    Lex,
                                    al_cons([10, Hd, al_car(Args), al_cdr(al_cdr(Args)), Rmap, Nlex], Kstk)
                                );
                                false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> Nlex_1 = xa_umac_bind_ps_avl(al_car(Args), Lex),
                                    xa_xao_arw_list(al_cdr(Args), Rmap, Nlex_1, al_cons([1, [Hd, al_car(Args)]], Kstk));
                                    false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> xa_xao_arw_ev(al_car(Args), Rmap, Lex, al_cons([11, Hd, al_cdr(Args), Rmap, Lex], Kstk));
                                        false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> xa_xao_arw_ev(al_car(Args), Rmap, Lex, al_cons([12, Hd, al_cdr(Args), Rmap, Lex], Kstk));
                                            false -> case (Hn =:= "recv-match") of
                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                    true -> xa_xao_arw_match_cl(al_car(Args), nil, al_cdr(Args), true, Rmap, Lex, al_cons([1, [Hd]], Kstk));
                                                    false -> xa_xao_arw_co(Expr, Kstk)
                                                end;
                                                false -> Hit_1 = case al_null(xa_avl_get(Hn, Lex)) of
                                                    true -> xa_avl_get(Hn, Rmap);
                                                    false -> nil
                                                end,
                                                Nhd = case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                                                    true -> Hd;
                                                    false -> al_cdr(Hit_1)
                                                end,
                                                xa_xao_arw_list(Args, Rmap, Lex, al_cons([1, [Nhd]], Kstk))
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

%% Continuation dispatcher for the CPS XAO macro-prelude alpha-renamer.
xa_xao_arw_co(Val, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            K = al_car(Fr),
            case (K =:= 0) of
                true -> Nd = al_cons(Val, al_nth(1, Fr)),
                Td = al_nth(2, Fr),
                case (Td =:= nil orelse Td =:= []) of
                    true -> xa_xao_arw_co(lists:reverse(Nd), Rem);
                    false -> case (is_list(Td) andalso Td =/= []) of
                        true -> xa_xao_arw_ev(
                            al_car(Td),
                            al_nth(3, Fr),
                            al_nth(4, Fr),
                            al_cons([0, Nd, al_cdr(Td), al_nth(3, Fr), al_nth(4, Fr)], Rem)
                        );
                        false -> xa_xao_arw_ev(Td, al_nth(3, Fr), al_nth(4, Fr), al_cons([13, lists:reverse(Nd)], Rem))
                    end
                end;
                false -> case (K =:= 1) of
                    true -> xa_xao_arw_co(xa_append_fast(al_nth(1, Fr), Val), Rem);
                    false -> case (K =:= 2) of
                        true -> xa_xao_arw_let_step(
                            al_nth(1, Fr),
                            al_cons([al_nth(5, Fr), Val], al_nth(2, Fr)),
                            al_nth(3, Fr),
                            al_nth(4, Fr),
                            al_nth(6, Fr),
                            al_nth(7, Fr),
                            al_nth(8, Fr),
                            al_nth(9, Fr),
                            Rem
                        );
                        false -> case (K =:= 3) of
                            true -> xa_xao_arw_qq(al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), al_nth(4, Fr), al_cons([4, Val], Rem));
                            false -> case (K =:= 4) of
                                true -> xa_xao_arw_co(al_cons(al_nth(1, Fr), Val), Rem);
                                false -> case (K =:= 5) of
                                    true -> xa_xao_arw_co([al_nth(1, Fr), Val], Rem);
                                    false -> case (K =:= 6) of
                                        true -> Nd_1 = al_cons(al_cons(al_nth(3, Fr), Val), al_nth(1, Fr)),
                                        Td_1 = al_nth(2, Fr),
                                        case al_null((is_list(Td_1) andalso Td_1 =/= [])) of
                                            true -> xa_xao_arw_co(lists:reverse(Nd_1), Rem);
                                            false ->
                                                Cl = al_car(Td_1),
                                                case (is_list(Cl) andalso Cl =/= []) of
                                                    true ->
                                                        xa_xao_arw_list(
                                                            al_cdr(Cl),
                                                            al_nth(4, Fr),
                                                            al_nth(5, Fr),
                                                            al_cons([6, Nd_1, al_cdr(Td_1), al_car(Cl), al_nth(4, Fr), al_nth(5, Fr)], Rem)
                                                        );
                                                    false -> xa_xao_arw_co(xa_append_fast(lists:reverse(Nd_1), Td_1), Rem)
                                                end
                                        end;
                                        false -> case (K =:= 7) of
                                            true -> Nd_2 = al_cons(al_cons(al_nth(3, Fr), Val), al_nth(1, Fr)),
                                            Td_2 = al_nth(2, Fr),
                                            case al_null((is_list(Td_2) andalso Td_2 =/= [])) of
                                                true -> xa_xao_arw_co(lists:reverse(Nd_2), Rem);
                                                false ->
                                                    xa_xao_arw_match_cl(
                                                        al_car(Td_2),
                                                        Nd_2,
                                                        al_cdr(Td_2),
                                                        al_nth(4, Fr),
                                                        al_nth(5, Fr),
                                                        al_nth(6, Fr),
                                                        Rem
                                                    )
                                            end;
                                            false -> case (K =:= 8) of
                                                true -> Nd_3 = al_cons(Val, al_nth(1, Fr)),
                                                Td_3 = al_nth(2, Fr),
                                                case al_null((is_list(Td_3) andalso Td_3 =/= [])) of
                                                    true -> xa_xao_arw_co(lists:reverse(Nd_3), Rem);
                                                    false ->
                                                        xa_xao_arw_match_cl(
                                                            al_car(Td_3),
                                                            Nd_3,
                                                            al_cdr(Td_3),
                                                            al_nth(3, Fr),
                                                            al_nth(4, Fr),
                                                            al_nth(5, Fr),
                                                            Rem
                                                        )
                                                end;
                                                false -> case (K =:= 9) of
                                                    true -> xa_xao_arw_list(
                                                        al_nth(4, Fr),
                                                        al_nth(6, Fr),
                                                        al_nth(7, Fr),
                                                        al_cons([7, al_nth(1, Fr), al_nth(2, Fr), [al_nth(3, Fr), Val], al_nth(5, Fr), al_nth(6, Fr), al_nth(7, Fr)], Rem)
                                                    );
                                                    false -> case (K =:= 10) of
                                                        true -> xa_xao_arw_list(
                                                            al_nth(3, Fr),
                                                            al_nth(4, Fr),
                                                            al_nth(5, Fr),
                                                            al_cons([1, [al_nth(1, Fr), al_nth(2, Fr), Val]], Rem)
                                                        );
                                                        false -> case (K =:= 11) of
                                                            true -> xa_xao_arw_case(
                                                                al_nth(2, Fr),
                                                                al_nth(3, Fr),
                                                                al_nth(4, Fr),
                                                                al_cons([1, [al_nth(1, Fr), Val]], Rem)
                                                            );
                                                            false -> case (K =:= 12) of
                                                                true -> Cls = al_nth(2, Fr),
                                                                case (is_list(Cls) andalso Cls =/= []) of
                                                                    true ->
                                                                        xa_xao_arw_match_cl(
                                                                            al_car(Cls),
                                                                            nil,
                                                                            al_cdr(Cls),
                                                                            nil,
                                                                            al_nth(3, Fr),
                                                                            al_nth(4, Fr),
                                                                            al_cons([1, [al_nth(1, Fr), Val]], Rem)
                                                                        );
                                                                    false -> xa_xao_arw_co([al_nth(1, Fr), Val], Rem)
                                                                end;
                                                                false -> case (K =:= 14) of
                                                                    true -> xa_xao_arw_qq_vec(
                                                                        al_nth(1, Fr),
                                                                        al_nth(2, Fr),
                                                                        al_nth(3, Fr),
                                                                        al_nth(4, Fr),
                                                                        al_cons([4, Val], Rem)
                                                                    );
                                                                    false -> xa_xao_arw_co(xa_xao_append_dotted(al_nth(1, Fr), Val), Rem)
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

%% Prepend a proper list prefix onto an arbitrary (possibly dotted) tail.
xa_xao_append_dotted(Xs, Tl) ->
    xa_xao_rev_dotted(lists:reverse(Xs), Tl).

%% Tail-recursive helper reversing a prefix onto a possibly improper tail.
xa_xao_rev_dotted(Rxs, Acc) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Acc;
        false -> xa_xao_rev_dotted(al_cdr(Rxs), al_cons(al_car(Rxs), Acc))
    end.

%% Alpha-rename a sequence of expressions under a unit's mangling map and lexical scope.
xa_xao_arw_exprs(Exprs, Rmap, Lex, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_xao_arw_exprs(
                al_cdr(Exprs),
                Rmap,
                Lex,
                al_cons(xa_xao_arw_ev(al_car(Exprs), Rmap, Lex, nil), Acc)
            )
    end.

%% Alpha-rename refinement-predicate expressions inside a parameter list while preserving dotted tails.
xa_xao_arw_params_loop(Ps, Rmap, Lex, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true ->
            case (Ps =:= nil orelse Ps =:= []) of
                true -> lists:reverse(Acc);
                false -> xa_xao_append_dotted(lists:reverse(Acc), Ps)
            end;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                true ->
                    Np = [al_car(P), al_nth(1, P), xa_xao_arw_ev(al_nth(2, P), Rmap, Lex, nil)],
                    xa_xao_arw_params_loop(al_cdr(Ps), Rmap, Lex, al_cons(Np, Acc));
                false -> xa_xao_arw_params_loop(al_cdr(Ps), Rmap, Lex, al_cons(P, Acc))
            end
    end.

%% Alpha-rename a return-type refinement predicate (with `result` shadowed).
xa_xao_arw_ret(Rt, Rmap, Lex) ->
    case al_truthy(xa_umac_ret_ref_p(Rt)) of
        true -> [al_car(Rt), xa_xao_arw_ev(al_nth(1, Rt), Rmap, xa_avl_put("result", true, Lex), nil)];
        false -> Rt
    end.

%% Rewrite a unit helper function definition to its mangled `__xam_p<uid>_<name>` symbol and alpha-rename its body.
xa_xao_arw_def_form(F, Rmap) ->
    case (Rmap =:= nil orelse Rmap =:= []) of
        true -> F;
        false ->
            Hdr = al_nth(1, F),
            Fn = xa_def_hdr_name(Hdr),
            Nm = string:lowercase(al_str(Fn)),
            Hit = xa_avl_get(Nm, Rmap),
            OutHd = case (Hit =:= nil orelse Hit =:= []) of
                true -> al_car(F);
                false -> def
            end,
            OutHdr = case (Hit =:= nil orelse Hit =:= []) of
                true -> Hdr;
                false -> case (is_list(Hdr) andalso Hdr =/= []) of
                    true -> al_cons(al_cdr(Hit), al_cdr(Hdr));
                    false -> al_cdr(Hit)
                end
            end,
            Ps = al_nth(2, F),
            Lex = xa_umac_bind_ps_avl(Ps, nil),
            Nps = xa_xao_arw_params_loop(Ps, Rmap, Lex, nil),
            Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
            Nret = case al_truthy(al_car(Sig)) of
                true -> xa_xao_arw_ret(al_nth(1, Sig), Rmap, Lex);
                false -> nil
            end,
            Nbody = xa_xao_arw_exprs(al_nth(4, Sig), Rmap, Lex, nil),
            Withcap = case al_truthy(al_nth(2, Sig)) of
                true -> al_cons(al_nth(3, Sig), Nbody);
                false -> Nbody
            end,
            Nrest = case al_truthy(al_car(Sig)) of
                true -> ['->' | al_cons(Nret, Withcap)];
                false -> Withcap
            end,
            [OutHd | [OutHdr | al_cons(Nps, Nrest)]]
    end.

%% Alpha-rename a `defmacro` body so references to unit helpers target their mangled prelude copies.
xa_xao_arw_mac_form(Mf, Rmap) ->
    case (Rmap =:= nil orelse Rmap =:= []) of
        true -> Mf;
        false ->
            Ps = al_nth(2, Mf),
            Lex = xa_umac_bind_ps_avl(Ps, nil),
            Nbody = xa_xao_arw_exprs(al_cdr(al_cdr(al_cdr(Mf))), Rmap, Lex, nil),
            [defmacro | [al_nth(1, Mf) | al_cons(Ps, Nbody)]]
    end.

%% Check whether a `defmacro` is globally visible (top-level or explicitly exported from its `module`).
xa_xao_mac_exported_p(Mf, ModExps) ->
    Mnm = string:lowercase(al_str(al_nth(1, Mf))),
    Sl = string_find(Mnm, "/", 0),
    case (Sl < 0) of
        true -> true;
        false -> (not al_null(xa_avl_get(Mnm, ModExps)))
    end.

%% Build the mangling map (`name -> __xam_p<uid>_<name>`) for pure public functions across XAO units.
xa_xao_collect_pub_rmap(Forms, Uid, Rmap) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Rmap;
        false ->
            F = al_car(Forms),
            Fn = case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xa_proper_list_p(F)) andalso
                is_atom(al_car(F)) andalso
                (xa_list_len(F) >= 4)) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            case (not (Fn =:= nil orelse Fn =:= [])) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "def") orelse (Hn =:= "defun")) of
                        true ->
                            Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
                            Nm = string:lowercase(al_str(Fn)),
                            case al_truthy(al_nth(2, Sig)) of
                                true -> xa_xao_collect_pub_rmap(al_cdr(Forms), Uid, Rmap);
                                false ->
                                    Mangled = al_sym(("__xam_p" ++ (al_str(Uid) ++ ("_" ++ Nm)))),
                                    xa_xao_collect_pub_rmap(al_cdr(Forms), Uid, xa_avl_put(Nm, Mangled, Rmap))
                            end;
                        false -> xa_xao_collect_pub_rmap(al_cdr(Forms), Uid, Rmap)
                    end;
                false -> xa_xao_collect_pub_rmap(al_cdr(Forms), Uid, Rmap)
            end
    end.

%% Copy entries for `ks` from one AVL map into another.
xa_xao_merge_avl_keys(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            K = al_car(Ks),
            Hit = xa_avl_get(K, Src),
            xa_xao_merge_avl_keys(
                al_cdr(Ks),
                Src,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Dst;
                    false -> xa_avl_put(K, al_cdr(Hit), Dst)
                end
            )
    end.

%% Overlay a unit's private mangling map on top of the shared public mangling map.
xa_xao_merge_avl(Over, Base) ->
    case (Over =:= nil orelse Over =:= []) of
        true -> Base;
        false -> xa_xao_merge_avl_keys(xa_avl_keys_stk([Over], nil), Over, Base)
    end.

%% Partition a unit's forms into module-private macros, exported macros, and non-macro forms.
xa_xao_split_unit_macs(Forms, ModExps, PrivMacs, ExpMacs, OtherForms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [lists:reverse(PrivMacs), lists:reverse(ExpMacs), lists:reverse(OtherForms)];
        false ->
            F = al_car(Forms),
            case (al_truthy(xa_umac_form_is_defmacro_p(F)) andalso
                al_truthy(xa_proper_list_p(F)) andalso
                (xa_list_len(F) >= 4) andalso
                is_atom(al_nth(1, F))) of
                true ->
                    case al_truthy(xa_xao_mac_exported_p(F, ModExps)) of
                        true -> xa_xao_split_unit_macs(al_cdr(Forms), ModExps, PrivMacs, al_cons(F, ExpMacs), OtherForms);
                        false -> xa_xao_split_unit_macs(al_cdr(Forms), ModExps, al_cons(F, PrivMacs), ExpMacs, OtherForms)
                    end;
                false -> xa_xao_split_unit_macs(al_cdr(Forms), ModExps, PrivMacs, ExpMacs, al_cons(F, OtherForms))
            end
    end.

%% Filter a form list down to `defmacro` forms whose names appear in `mset`.
xa_xao_pick_mset_macs(Forms, Mset, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case (al_truthy(xa_umac_form_is_defmacro_p(F)) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F)) andalso
                (not al_null(xa_avl_get(string:lowercase(al_str(al_nth(1, F))), Mset)))) of
                true -> xa_xao_pick_mset_macs(al_cdr(Forms), Mset, al_cons(F, Acc));
                false -> xa_xao_pick_mset_macs(al_cdr(Forms), Mset, Acc)
            end
    end.

%% Iteratively expand a fixed subset (`base-mset`) of macros in sandbox waves until none of them remain active.
% !caps: !jit
xa_xao_run_base_waves(Forms, BaseMset, StartId, PassNum, AllowPre, Left) ->
    ActMacs = xa_xao_pick_mset_macs(Forms, BaseMset, nil),
    case (ActMacs =:= nil orelse ActMacs =:= []) of
        true -> al_cons(true, Forms);
        false -> case (PassNum >= 16) of
            true -> al_cons(nil, "Macro expansion meta-pass limit exceeded (max 16)");
            false -> Col = xa_umac_collect_macros(ActMacs, nil, nil),
            AllMset = al_car(Col),
            Macs = al_cdr(Col),
            Hm = xa_umac_index_helpers_in(Forms, nil, nil, AllowPre),
            Sp = xa_umac_split_ready(Macs, AllMset, al_car(Hm), al_cdr(Hm), nil, nil, [nil], nil),
            Ready = al_nth(0, Sp),
            Helpers = al_nth(2, Sp),
            case (Ready =:= nil orelse Ready =:= []) of
                true -> al_cons(nil, "Macro dependency cycle: no defmacro can compile without expanding another active defmacro");
                false ->
                    _Xchk1 = xa_umac_chk_no_xam_in(Ready, AllowPre),
                    _Xchk2 = xa_umac_chk_no_xam_in(Helpers, AllowPre),
                    PmInfo = xa_mod_find_privmeta(Forms, nil, nil, nil, nil),
                    Privmap = al_nth(1, PmInfo),
                    Hasauth = al_nth(2, PmInfo),
                    Authcounts = case al_truthy(Hasauth) of
                        true -> al_nth(3, PmInfo);
                        false -> nil
                    end,
                    PreMset = case al_truthy(AllowPre) of
                        true -> xa_xao_before_sep_macs(Forms, nil);
                        false -> nil
                    end,
                    CrMacs = xa_umac_compile_ready(
                        Ready,
                        0,
                        nil,
                        nil,
                        nil,
                        nil,
                        Privmap,
                        Hasauth,
                        Authcounts,
                        PreMset,
                        nil,
                        xa_umac_mres_table(Forms, Ready, PreMset)
                    ),
                    MacFns = al_car(CrMacs),
                    Forms2 = case al_truthy(Hasauth) of
                        true -> xa_mod_update_privmeta(Forms, al_cdr(CrMacs), nil);
                        false -> Forms
                    end,
                    Walker = xa_std_parse_lisp(xa_umac_walker_src()),
                    Bundle = xa_append_fast(Helpers, xa_append_fast(MacFns, Walker)),
                    Rset = xa_umac_ready_set(Ready, nil),
                    Part = xa_umac_partition(Forms2, Rset, 0, nil, nil),
                    Smgs = xa_umac_mg_uniq_loop([Forms], nil, nil),
                    Bres = xa_umac_exec_batches(Bundle, al_cdr(Part), StartId, 0, nil, true, 512, Left, Rset, Smgs),
                    case al_null(al_car(Bres)) of
                        true -> Bres;
                        false ->
                            Bo = al_cdr(Bres),
                            Nforms = xa_umac_splice_skel(al_car(Part), al_nth(0, Bo), nil),
                            Nid = al_nth(1, Bo),
                            xa_xao_run_base_waves(Nforms, BaseMset, Nid, (PassNum + 1), AllowPre, al_nth(3, Bo))
                    end
            end
        end
    end.

%% Expand module-private macros inside their defining XAO unit with optional sibling pure helpers (`sib-forms`) bound.
% !caps: !jit
xa_xao_expand_priv_mod_macs_with(Um, ModExps, SibForms) ->
    Sp = xa_xao_split_unit_macs(Um, ModExps, nil, nil, nil),
    Pmacs = al_nth(0, Sp),
    Emacs = al_nth(1, Sp),
    Others = al_nth(2, Sp),
    case (Pmacs =:= nil orelse Pmacs =:= []) of
        true -> Um;
        false ->
            Pmset = al_car(xa_umac_collect_macros(Pmacs, nil, nil)),
            case al_null(case xa_umac_mentions_any(Emacs, Pmset) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_umac_mentions_any(Others, Pmset)
            end) of
                true -> Um;
                false ->
                    StartId = (xa_umac_max_mg_loop([SibForms, Um], 0) + 1),
                    Pre = case (SibForms =:= nil orelse SibForms =:= []) of
                        true -> Pmacs;
                        false -> xa_append_fast(SibForms, Pmacs)
                    end,
                    Comb = xa_append_fast(Pre, al_cons(['__xa_xao_unit_sep__'], xa_append_fast(Others, Emacs))),
                    Res = xa_xao_run_base_waves(
                        Comb,
                        Pmset,
                        StartId,
                        0,
                        (not (SibForms =:= nil orelse SibForms =:= [])),
                        xa_umac_total_fuel()
                    ),
                    case al_null(al_car(Res)) of
                        true -> error(("Macro expansion error: " ++ al_cdr(Res)));
                        false ->
                            NewAfter = xa_xao_after_sep(al_cdr(Res)),
                            xa_append_fast(Pmacs, NewAfter)
                    end
            end
    end.

%% Expand module-private macros inside their defining XAO unit before exporting the unit's macros to sibling units.
% !caps: !jit
xa_xao_expand_priv_mod_macs(Um, ModExps) ->
    xa_xao_expand_priv_mod_macs_with(Um, ModExps, nil).

%% Index one XAO unit's mangled `def`/`struct`/`data` helpers and raw alias metadata for cross-unit macro prelude construction.
xa_xao_index_unit_helpers(Forms, Uid, Rmap, Hmap, Tmap, PrivRaw, PubRaw) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [Hmap, Tmap, al_cons(PrivRaw, PubRaw)];
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xa_proper_list_p(F)) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                        (xa_list_len(F) >= 4) andalso
                        (not al_null(xa_def_hdr_name(al_nth(1, F))))) of
                        true -> Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
                        case al_truthy(al_nth(2, Sig)) of
                            true -> xa_xao_index_unit_helpers(al_cdr(Forms), Uid, Rmap, Hmap, Tmap, PrivRaw, PubRaw);
                            false ->
                                OrigNm = string:lowercase(al_str(xa_def_hdr_name(al_nth(1, F)))),
                                IsPub = ((Hn =:= "def") orelse (Hn =:= "defun")),
                                IsModPriv = ((IsPub =:= nil orelse IsPub =:= []) andalso (string_find(OrigNm, "/", 0) >= 0)),
                                Nf = xa_xao_arw_def_form(F, Rmap),
                                Nfn = xa_def_hdr_name(al_nth(1, Nf)),
                                Nm = string:lowercase(al_str(Nfn)),
                                Entry = [Uid, OrigNm, al_nth(2, F), Nfn],
                                Pr1 = case (al_truthy(IsPub) orelse al_truthy(IsModPriv)) of
                                    true -> PrivRaw;
                                    false -> xa_avl_put((al_str(Uid) ++ (":" ++ OrigNm)), Entry, PrivRaw)
                                end,
                                Pu1 = case al_truthy(IsPub) of
                                    true -> xa_avl_put(OrigNm, Entry, PubRaw);
                                    false -> PubRaw
                                end,
                                xa_xao_index_unit_helpers(
                                    al_cdr(Forms),
                                    Uid,
                                    Rmap,
                                    xa_avl_put(Nm, al_cons(Uid, Nf), Hmap),
                                    Tmap,
                                    Pr1,
                                    Pu1
                                )
                        end;
                        false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct")) andalso
                            (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                            true -> Hinfo = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                            Sn = al_nth(0, Hinfo),
                            Tpset = xa_str_list_to_avl(al_nth(2, Hinfo), nil),
                            Fields = xa_mac_struct_fields_in_with(F, nil, Tpset),
                            Tagf = al_cons(Uid, F),
                            H1 = xa_avl_put(("make-" ++ Sn), Tagf, xa_avl_put((Sn ++ "-p"), Tagf, Hmap)),
                            H2 = xa_umac_add_struct_ops(Sn, Fields, Tagf, H1),
                            T1 = xa_avl_put(Sn, Tagf, Tmap),
                            xa_xao_index_unit_helpers(al_cdr(Forms), Uid, Rmap, H2, T1, PrivRaw, PubRaw);
                            false -> case ((Hn =:= "data") andalso
                                (xa_list_len(F) >= 3) andalso
                                (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                                true -> Hinfo_1 = xa_parse_type_hdr(al_nth(1, F), "Data error"),
                                Tn = al_nth(0, Hinfo_1),
                                Tagf_1 = al_cons(Uid, F),
                                H1_1 = xa_avl_put((Tn ++ "-p"), Tagf_1, Hmap),
                                H2_1 = xa_umac_add_data_ops(al_cdr(al_cdr(F)), Tagf_1, H1_1),
                                T1_1 = xa_avl_put(Tn, Tagf_1, Tmap),
                                xa_xao_index_unit_helpers(al_cdr(Forms), Uid, Rmap, H2_1, T1_1, PrivRaw, PubRaw);
                                false -> case ((Hn =:= "type") andalso
                                    (xa_list_len(F) =:= 3) andalso
                                    (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                                    true -> Hinfo_2 = xa_parse_type_hdr(al_nth(1, F), "Type error"),
                                    Tn_1 = al_nth(0, Hinfo_2),
                                    Tagf_2 = al_cons(Uid, F),
                                    T1_2 = xa_avl_put(Tn_1, Tagf_2, Tmap),
                                    xa_xao_index_unit_helpers(al_cdr(Forms), Uid, Rmap, Hmap, T1_2, PrivRaw, PubRaw);
                                    false -> xa_xao_index_unit_helpers(al_cdr(Forms), Uid, Rmap, Hmap, Tmap, PrivRaw, PubRaw)
                                end
                            end
                        end
                    end;
                false -> xa_xao_index_unit_helpers(al_cdr(Forms), Uid, Rmap, Hmap, Tmap, PrivRaw, PubRaw)
            end
    end.

%% Validate and collect exported `defmacro` definitions from one XAO unit with their bodies alpha-renamed.
xa_xao_collect_unit_macs(Forms, Uid, ModExps, Rmap, Mset, MacsAcc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Mset, MacsAcc);
        false ->
            F = al_car(Forms),
            case al_truthy(xa_umac_form_is_defmacro_p(F)) of
                true ->
                    case (al_null(xa_proper_list_p(F)) orelse (xa_list_len(F) < 4) orelse al_null(is_atom(al_nth(1, F)))) of
                        true -> error("Malformed defmacro: expected (defmacro name (params...) body...)");
                        false ->
                            Mnm = string:lowercase(al_str(al_nth(1, F))),
                            Body = al_cdr(al_cdr(al_cdr(F))),
                            case al_truthy(xa_umac_reserved_p(Mnm)) of
                                true -> error(("Cannot define defmacro with reserved name: " ++ Mnm));
                                false -> case (not al_null(xa_avl_get(Mnm, Mset))) of
                                    true -> error(("Duplicate defmacro: " ++ Mnm));
                                    false -> case (al_pairp(al_cdr(Body)) andalso al_truthy(xa_umac_cap_spec_p(al_car(Body)))) of
                                        true -> error(("defmacro must be pure; capability annotations are not allowed on " ++ Mnm));
                                        false -> _Pchk = xa_umac_parse_params_loop(al_nth(2, F), nil, nil, Mnm),
                                        case al_truthy(xa_xao_mac_exported_p(F, ModExps)) of
                                            true ->
                                                Nf = xa_xao_arw_mac_form(F, Rmap),
                                                xa_xao_collect_unit_macs(
                                                    al_cdr(Forms),
                                                    Uid,
                                                    ModExps,
                                                    Rmap,
                                                    xa_avl_put(Mnm, true, Mset),
                                                    al_cons(al_cons(Uid, Nf), MacsAcc)
                                                );
                                            false -> xa_xao_collect_unit_macs(al_cdr(Forms), Uid, ModExps, Rmap, Mset, MacsAcc)
                                        end
                                    end
                                end
                            end
                    end;
                false -> xa_xao_collect_unit_macs(al_cdr(Forms), Uid, ModExps, Rmap, Mset, MacsAcc)
            end
    end.

%% Collect global type headers before the macro pass flattens any unit's modules.
xa_xao_prescan_types(Units, Acc) ->
    case (Units =:= nil orelse Units =:= []) of
        true -> Acc;
        false -> xa_xao_prescan_types(al_cdr(Units), xa_mod_prescan_types(al_car(Units), Acc))
    end.

%% Convert a list of `(__xa_mod_meta mname exps typs nullaries macs)` records into prelude-safe tuples without internal symbols.
xa_xao_mod_metas_to_entries(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(Ms),
            xa_xao_mod_metas_to_entries(al_cdr(Ms), al_cons(al_cdr(M), Acc))
    end.

%% Merge one unit's extracted module interfaces into the manifest-wide `seed-mods` AVL map, rejecting duplicate module names.
xa_xao_merge_unit_mods(Ms, Seen, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            M = al_car(Ms),
            Mnm = string:lowercase(al_nth(1, M)),
            case (not al_null(xa_sb_has_p(Mnm, Seen))) of
                true -> error(("Module error: duplicate module " ++ Mnm));
                false -> xa_xao_merge_unit_mods(al_cdr(Ms), xa_avl_put(Mnm, true, Seen), al_cons(M, Acc))
            end
    end.

%% Prescan every unit in a macro-prelude manifest to collect all `(module ...)` interfaces for cross-unit `(import ...)`.
xa_xao_prescan_mods(Units, Seen, Acc) ->
    case (Units =:= nil orelse Units =:= []) of
        true -> lists:reverse(Acc);
        false ->
            U = al_car(Units),
            case al_truthy(xa_mod_has_forms_p(U)) of
                true ->
                    Uif = xa_mod_unit_iface(U, nil),
                    Mr = xa_xao_merge_unit_mods(al_car(Uif), Seen, Acc),
                    xa_xao_prescan_mods(al_cdr(Units), al_car(Mr), al_cdr(Mr));
                false -> xa_xao_prescan_mods(al_cdr(Units), Seen, Acc)
            end
    end.

%% Filter `all-mods` to sibling `__xa_mod_meta` records not declared directly in `forms`.
xa_xao_other_mod_metas(Forms, AllMods, Acc) ->
    case (AllMods =:= nil orelse AllMods =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(AllMods),
            Mnm = string:lowercase(al_nth(1, M)),
            case al_truthy(xa_xao_unit_defines_mod_p(Forms, Mnm)) of
                true -> xa_xao_other_mod_metas(Forms, al_cdr(AllMods), Acc);
                false -> xa_xao_other_mod_metas(Forms, al_cdr(AllMods), al_cons(M, Acc))
            end
    end.

%% Build a `seed-mods` AVL map containing every sibling module interface except those defined locally in `forms`.
xa_xao_other_mods_for_unit(Forms, AllMods, Acc) ->
    xa_mod_ifm_mods(xa_xao_other_mod_metas(Forms, AllMods, Acc), nil).

%% Check whether `forms` directly declares a top-level `(module <mnm> ...)`.
xa_xao_unit_defines_mod_p(Forms, Mnm) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F)) andalso
                (string:lowercase(al_str(al_nth(1, F))) =:= Mnm)) of
                true -> true;
                false -> xa_xao_unit_defines_mod_p(al_cdr(Forms), Mnm)
            end
    end.

%% Collect alpha-renamed module-private `defmacro` definitions from one XAO unit as `(uid . form)` pairs.
xa_xao_collect_unit_priv_macs(Forms, Uid, ModExps, Rmap, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case (al_truthy(xa_umac_form_is_defmacro_p(F)) andalso
                al_truthy(xa_proper_list_p(F)) andalso
                (xa_list_len(F) >= 4) andalso
                is_atom(al_nth(1, F)) andalso
                al_null(xa_xao_mac_exported_p(F, ModExps))) of
                true ->
                    xa_xao_collect_unit_priv_macs(
                        al_cdr(Forms),
                        Uid,
                        ModExps,
                        Rmap,
                        al_cons(al_cons(Uid, xa_xao_arw_mac_form(F, Rmap)), Acc)
                    );
                false -> xa_xao_collect_unit_priv_macs(al_cdr(Forms), Uid, ModExps, Rmap, Acc)
            end
    end.

%% Keep only tagged `(uid . form)` helpers owned by a unit other than `self-uid`.
xa_xao_filter_other_uid(Tforms, SelfUid, Acc) ->
    case (Tforms =:= nil orelse Tforms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Tforms),
            xa_xao_filter_other_uid(
                al_cdr(Tforms),
                SelfUid,
                case (al_car(It) =:= SelfUid) of
                    true -> Acc;
                    false -> al_cons(It, Acc)
                end
            )
    end.

%% Extract the raw `def` form from each `(xao-pre-alias uid name form)` record.
xa_xao_strip_alias_defs(Aliases, Acc) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_xao_strip_alias_defs(al_cdr(Aliases), al_cons(al_nth(3, al_car(Aliases)), Acc))
    end.

%% Deduplicate `(uid . form)` helper entries by `(kind:uid:name)` (separating type and value namespaces) in order.
xa_xao_dedup_tagged_helpers(Tforms, Seen, Acc) ->
    case (Tforms =:= nil orelse Tforms =:= []) of
        true -> al_cons(Seen, lists:reverse(Acc));
        false ->
            It = al_car(Tforms),
            Uid = al_car(It),
            Hf = al_cdr(It),
            Hhd = case ((is_list(Hf) andalso Hf =/= []) andalso is_atom(al_car(Hf))) of
                true -> string:lowercase(al_str(al_car(Hf)));
                false -> ""
            end,
            Kind = case ((Hhd =:= "struct") orelse
                (Hhd =:= "defstruct") orelse
                (Hhd =:= "data") orelse
                (Hhd =:= "type")) of
                true -> "T:";
                false -> "V:"
            end,
            Hnm0 = case ((is_list(Hf) andalso Hf =/= []) andalso al_pairp(al_cdr(Hf))) of
                true ->
                    H1 = al_nth(1, Hf),
                    string:lowercase(al_str(case (is_list(H1) andalso H1 =/= []) of
    true -> al_car(H1);
    false -> H1
end));
                false -> ""
            end,
            K = (Kind ++ (al_str(Uid) ++ (":" ++ Hnm0))),
            case (not al_null(xa_avl_get(K, Seen))) of
                true -> xa_xao_dedup_tagged_helpers(al_cdr(Tforms), Seen, Acc);
                false -> xa_xao_dedup_tagged_helpers(al_cdr(Tforms), xa_avl_put(K, true, Seen), al_cons(It, Acc))
            end
    end.

%% Compute raw sibling pure helper defs + forwarding aliases needed by unit `uid`'s private macros `pmacs`.
xa_xao_sib_forms_for_unit(Uid, Pmacs, Hmap, Tmap, PubRaw) ->
    case (Pmacs =:= nil orelse Pmacs =:= []) of
        true -> nil;
        false ->
            Mmap = xa_xao_index_mac_map(Pmacs, nil),
            Todo = xa_xao_seed_mac_syms(Pmacs, Hmap, Tmap, nil),
            H0 = xa_xao_reach_all(Todo, Hmap, Tmap, Mmap, [nil], [nil], nil, nil),
            SibH = xa_xao_filter_other_uid(H0, Uid, nil),
            case (SibH =:= nil orelse SibH =:= []) of
                true -> nil;
                false ->
                    Pal = al_cdr(xa_xao_collect_pub_aliases(SibH, PubRaw, nil, nil)),
                    xa_append_fast(xa_xao_strip_tags(SibH, nil), xa_xao_strip_alias_defs(Pal, nil))
            end
    end.

%% Pass 1a of XAO macro-prelude extraction: normalize, module-flatten, and collect initial mangling maps without
%% expanding private module macros yet (so sibling pure helpers from all units can be indexed first).
xa_xao_pass1a_units(Units, Uid, PubRmap, UinfoAcc, OuterTypes, OuterMods) ->
    case (Units =:= nil orelse Units =:= []) of
        true -> al_cons(PubRmap, lists:reverse(UinfoAcc));
        false ->
            U0 = xa_norm_vec_lits(al_car(Units)),
            _Chk1 = xa_check_no_internal_syms_only(U0),
            _Chk2 = xa_mod_chk_nested_modimp(U0),
            _Chk3 = xa_umac_chk_no_xam_pre_only(U0),
            Hasm = xa_mod_has_forms_p(U0),
            ModExps = case al_truthy(Hasm) of
                true -> xa_xao_unit_mod_exports(U0, nil);
                false -> nil
            end,
            SeedMods = case (al_truthy(Hasm) andalso (not (OuterMods =:= nil orelse OuterMods =:= []))) of
                true -> xa_xao_other_mods_for_unit(U0, OuterMods, nil);
                false -> nil
            end,
            Um0 = case al_truthy(Hasm) of
                true -> xa_mod_enforce_privs(xa_expand_modules_with_mods_opt(U0, OuterTypes, SeedMods, nil));
                false -> U0
            end,
            PrivRmap = xa_xao_collect_priv_rmap(Um0, Uid, nil),
            PubRmap1 = xa_xao_collect_pub_rmap(Um0, Uid, PubRmap),
            xa_xao_pass1a_units(
                al_cdr(Units),
                (Uid + 1),
                PubRmap1,
                al_cons([Uid, ModExps, Um0, PrivRmap, Hasm], UinfoAcc),
                OuterTypes,
                OuterMods
            )
    end.

%% Index pure helpers across all Pass-1a flattened units so private macros can call imported sibling pure helpers.
xa_xao_index_pass1a(Uinfos, PubRmap, Hmap, Tmap, PubRaw) ->
    case (Uinfos =:= nil orelse Uinfos =:= []) of
        true -> [Hmap, Tmap, PubRaw];
        false ->
            Ui = al_car(Uinfos),
            Uid = al_nth(0, Ui),
            Um0 = al_nth(2, Ui),
            Rmap = xa_xao_merge_avl(al_nth(3, Ui), PubRmap),
            Hr = xa_xao_index_unit_helpers(Um0, Uid, Rmap, Hmap, Tmap, nil, PubRaw),
            xa_xao_index_pass1a(al_cdr(Uinfos), PubRmap, al_nth(0, Hr), al_nth(1, Hr), al_cdr(al_nth(2, Hr)))
    end.

%% Collect unit ids whose pure helpers are reached by any other unit's macros (exported or private).
xa_xao_mark_uids(Tforms, SelfUid, Acc) ->
    case (Tforms =:= nil orelse Tforms =:= []) of
        true -> Acc;
        false ->
            U = al_car(al_car(Tforms)),
            xa_xao_mark_uids(
                al_cdr(Tforms),
                SelfUid,
                case (U =:= SelfUid) of
                    true -> Acc;
                    false -> xa_avl_put(al_str(U), true, Acc)
                end
            )
    end.

%% Collect every unit id that either exports a macro or supplies a pure helper reached by another unit's macro.
xa_xao_pass1b_needed_uids(Uinfos, PubRmap0, Hmap, Tmap, Acc) ->
    case (Uinfos =:= nil orelse Uinfos =:= []) of
        true -> Acc;
        false ->
            Ui = al_car(Uinfos),
            Uid = al_nth(0, Ui),
            ModExps = al_nth(1, Ui),
            Um0 = al_nth(2, Ui),
            Rmap = xa_xao_merge_avl(al_nth(3, Ui), PubRmap0),
            Sp = xa_xao_split_unit_macs(Um0, ModExps, nil, nil, nil),
            EmacsRaw = al_nth(1, Sp),
            Acc1 = case (EmacsRaw =:= nil orelse EmacsRaw =:= []) of
                true -> Acc;
                false -> xa_avl_put(al_str(Uid), true, Acc)
            end,
            Pmacs = xa_xao_collect_unit_priv_macs(Um0, Uid, ModExps, Rmap, nil),
            Emacs = xa_xao_arw_mac_list(EmacsRaw, Uid, Rmap, nil),
            Allm = xa_append_fast(Pmacs, Emacs),
            case (Allm =:= nil orelse Allm =:= []) of
                true -> xa_xao_pass1b_needed_uids(al_cdr(Uinfos), PubRmap0, Hmap, Tmap, Acc1);
                false ->
                    Mmap = xa_xao_index_mac_map(Allm, nil),
                    Todo = xa_xao_seed_mac_syms(Allm, Hmap, Tmap, nil),
                    H0 = xa_xao_reach_all(Todo, Hmap, Tmap, Mmap, [nil], [nil], nil, nil),
                    xa_xao_pass1b_needed_uids(al_cdr(Uinfos), PubRmap0, Hmap, Tmap, xa_xao_mark_uids(H0, Uid, Acc1))
            end
    end.

%% Alpha-rename a list of `defmacro` forms under `rmap` and tag each with `uid`.
xa_xao_arw_mac_list(Ms, Uid, Rmap, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_xao_arw_mac_list(
                al_cdr(Ms),
                Uid,
                Rmap,
                al_cons(al_cons(Uid, xa_xao_arw_mac_form(al_car(Ms), Rmap)), Acc)
            )
    end.

%% True if any tagged helper in `tforms` is owned by a unit still pending expansion in `pending` (other than `self-uid`).
xa_xao_has_pending_sib_p(Tforms, SelfUid, Pending) ->
    case (Tforms =:= nil orelse Tforms =:= []) of
        true -> nil;
        false -> case ((not (al_car(al_car(Tforms)) =:= SelfUid)) andalso
            (not al_null(xa_avl_get(al_str(al_car(al_car(Tforms))), Pending)))) of
            true -> true;
            false -> xa_xao_has_pending_sib_p(al_cdr(Tforms), SelfUid, Pending)
        end
    end.

%% Return the subset of `need-uids` whose units actually have module-private macros requiring Pass-1b expansion.
xa_xao_pass1b_pending_init(Uinfos, NeedUids, Acc) ->
    case (Uinfos =:= nil orelse Uinfos =:= []) of
        true -> Acc;
        false ->
            Ui = al_car(Uinfos),
            Uid = al_nth(0, Ui),
            ModExps = al_nth(1, Ui),
            Um0 = al_nth(2, Ui),
            Hasm = al_nth(4, Ui),
            HasPm = case al_truthy(Hasm) of
                true ->
                    ((not al_null(xa_avl_get(al_str(Uid), NeedUids))) andalso
                        (not al_null(al_nth(0, xa_xao_split_unit_macs(Um0, ModExps, nil, nil, nil)))));
                false -> nil
            end,
            xa_xao_pass1b_pending_init(
                al_cdr(Uinfos),
                NeedUids,
                case al_truthy(HasPm) of
                    true -> xa_avl_put(al_str(Uid), true, Acc);
                    false -> Acc
                end
            )
    end.

%% One wave of Pass 1b: expand every pending unit whose sibling helpers are already expanded (or all remaining if `force`).
%% Returns `(list uinfos2 new-pending changed-p)`.
% !caps: !jit
xa_xao_pass1b_wave(Uinfos, PubRmap0, Hmap, Tmap, PubRaw, Pending, Force, PendAcc, Chg, Acc) ->
    case (Uinfos =:= nil orelse Uinfos =:= []) of
        true -> [lists:reverse(Acc), PendAcc, Chg];
        false ->
            Ui = al_car(Uinfos),
            Uid = al_nth(0, Ui),
            ModExps = al_nth(1, Ui),
            Um0 = al_nth(2, Ui),
            PrivRmap0 = al_nth(3, Ui),
            Hasm = al_nth(4, Ui),
            case al_null(xa_avl_get(al_str(Uid), Pending)) of
                true ->
                    xa_xao_pass1b_wave(
                        al_cdr(Uinfos),
                        PubRmap0,
                        Hmap,
                        Tmap,
                        PubRaw,
                        Pending,
                        Force,
                        PendAcc,
                        Chg,
                        al_cons(Ui, Acc)
                    );
                false ->
                    Rmap = xa_xao_merge_avl(PrivRmap0, PubRmap0),
                    Pmacs = xa_xao_collect_unit_priv_macs(Um0, Uid, ModExps, Rmap, nil),
                    Mmap = xa_xao_index_mac_map(Pmacs, nil),
                    Todo = xa_xao_seed_mac_syms(Pmacs, Hmap, Tmap, nil),
                    H0 = al_car(xa_xao_reach_all_ext(Todo, Hmap, Tmap, Mmap, [nil], [nil], nil, nil, nil, Rmap)),
                    Blocked = case (Force =:= nil orelse Force =:= []) of
                        true ->
                            xa_xao_has_pending_sib_p(H0, Uid, Pending);
                        false -> nil
                    end,
                    case al_truthy(Blocked) of
                        true ->
                            xa_xao_pass1b_wave(
                                al_cdr(Uinfos),
                                PubRmap0,
                                Hmap,
                                Tmap,
                                PubRaw,
                                Pending,
                                Force,
                                xa_avl_put(al_str(Uid), true, PendAcc),
                                Chg,
                                al_cons(Ui, Acc)
                            );
                        false ->
                            SibH = xa_xao_filter_other_uid(H0, Uid, nil),
                            SibForms = case (SibH =:= nil orelse SibH =:= []) of
                                true -> nil;
                                false ->
                                    Pal = al_cdr(xa_xao_collect_pub_aliases(SibH, PubRaw, nil, nil)),
                                    xa_append_fast(xa_xao_strip_tags(SibH, nil), xa_xao_strip_alias_defs(Pal, nil))
                            end,
                            Um = xa_xao_expand_priv_mod_macs_with(Um0, ModExps, SibForms),
                            PrivRmap1 = case (Um =:= Um0) of
                                true -> PrivRmap0;
                                false -> xa_xao_collect_priv_rmap(Um, Uid, nil)
                            end,
                            xa_xao_pass1b_wave(
                                al_cdr(Uinfos),
                                PubRmap0,
                                Hmap,
                                Tmap,
                                PubRaw,
                                Pending,
                                Force,
                                PendAcc,
                                true,
                                al_cons([Uid, ModExps, Um, PrivRmap1, Hasm], Acc)
                            )
                    end
            end
    end.

%% Rebuild the shared public mangling map across all units after Pass 1b waves finish.
xa_xao_pass1b_finish(Uinfos, PubRmap, Acc) ->
    case (Uinfos =:= nil orelse Uinfos =:= []) of
        true -> al_cons(PubRmap, lists:reverse(Acc));
        false ->
            Ui = al_car(Uinfos),
            Uid = al_nth(0, Ui),
            Um = al_nth(2, Ui),
            xa_xao_pass1b_finish(
                al_cdr(Uinfos),
                xa_xao_collect_pub_rmap(Um, Uid, PubRmap),
                al_cons([Uid, al_nth(1, Ui), Um, al_nth(3, Ui)], Acc)
            )
    end.

%% Iterate Pass-1b waves in dependency order, re-indexing expanded supplier helpers between waves so a private macro
%% can call a sibling helper whose own body relies on that sibling's private macro.
% !caps: !jit
xa_xao_pass1b_fixpt(Uinfos, PubRmap0, Hmap, Tmap, PubRaw, Pending, Round) ->
    case ((Pending =:= nil orelse Pending =:= []) orelse (Round >= 16)) of
        true -> Uinfos;
        false ->
            W = xa_xao_pass1b_wave(Uinfos, PubRmap0, Hmap, Tmap, PubRaw, Pending, nil, nil, nil, nil),
            Uinfos1 = al_nth(0, W),
            Pend1 = al_nth(1, W),
            Chg = al_nth(2, W),
            case (Pend1 =:= nil orelse Pend1 =:= []) of
                true -> Uinfos1;
                false -> case (Chg =:= nil orelse Chg =:= []) of
                    true -> al_nth(0, xa_xao_pass1b_wave(Uinfos, PubRmap0, Hmap, Tmap, PubRaw, Pending, true, nil, nil, nil));
                    false -> Pub1 = al_car(xa_xao_pass1b_finish(Uinfos1, nil, nil)),
                    Idx1 = xa_xao_index_pass1a(Uinfos1, Pub1, nil, nil, nil),
                    xa_xao_pass1b_fixpt(
                        Uinfos1,
                        Pub1,
                        al_nth(0, Idx1),
                        al_nth(1, Idx1),
                        al_nth(2, Idx1),
                        Pend1,
                        (Round + 1)
                    )
                end
            end
    end.

%% Pass 1 of XAO macro-prelude extraction: normalize, expand modules and needed private macros in dependency order
%% (with cross-unit pure helpers visible), and collect per-unit/public mangling maps.
% !caps: !jit
xa_xao_pass1_units(Units, Uid, PubRmap, UinfoAcc, OuterTypes, OuterMods) ->
    P1a = xa_xao_pass1a_units(Units, Uid, PubRmap, nil, OuterTypes, OuterMods),
    Pub0 = al_car(P1a),
    Uinfos0 = al_cdr(P1a),
    Idx = xa_xao_index_pass1a(Uinfos0, Pub0, nil, nil, nil),
    NeedUids = xa_xao_pass1b_needed_uids(Uinfos0, Pub0, al_nth(0, Idx), al_nth(1, Idx), nil),
    Pending0 = xa_xao_pass1b_pending_init(Uinfos0, NeedUids, nil),
    Uinfos1 = xa_xao_pass1b_fixpt(Uinfos0, Pub0, al_nth(0, Idx), al_nth(1, Idx), al_nth(2, Idx), Pending0, 0),
    Fin = xa_xao_pass1b_finish(Uinfos1, PubRmap, nil),
    al_cons(al_car(Fin), xa_append_fast(lists:reverse(UinfoAcc), al_cdr(Fin))).

%% Collect deduplicated cross-unit helpers reachable from any unit's module-private `defmacro`s, expanding sibling
%% exported macros (`emmap`) a private macro's helpers call while being defined.
xa_xao_collect_priv_ext_helpers(Uinfos, Rmaps, Hmap, Tmap, Emmap, Seen, Acc) ->
    case (Uinfos =:= nil orelse Uinfos =:= []) of
        true -> Acc;
        false ->
            Ui = al_car(Uinfos),
            Uid = al_nth(0, Ui),
            ModExps = al_nth(1, Ui),
            Um = al_nth(2, Ui),
            Rhit = xa_avl_get(al_str(Uid), Rmaps),
            Rmap = case (Rhit =:= nil orelse Rhit =:= []) of
                true -> nil;
                false -> al_cdr(Rhit)
            end,
            Pmacs = xa_xao_collect_unit_priv_macs(Um, Uid, ModExps, Rmap, nil),
            case (Pmacs =:= nil orelse Pmacs =:= []) of
                true -> xa_xao_collect_priv_ext_helpers(al_cdr(Uinfos), Rmaps, Hmap, Tmap, Emmap, Seen, Acc);
                false ->
                    Mmap = xa_xao_merge_avl(xa_xao_index_mac_map(Pmacs, nil), Emmap),
                    Todo = xa_xao_seed_mac_syms(Pmacs, Hmap, Tmap, nil),
                    H0 = al_car(xa_xao_reach_all_ext(Todo, Hmap, Tmap, Mmap, [nil], [nil], nil, nil, nil, Rmap)),
                    SibH = xa_xao_filter_other_uid(H0, Uid, nil),
                    Dd = xa_xao_dedup_tagged_helpers(SibH, Seen, nil),
                    xa_xao_collect_priv_ext_helpers(
                        al_cdr(Uinfos),
                        Rmaps,
                        Hmap,
                        Tmap,
                        Emmap,
                        al_car(Dd),
                        xa_append_fast(Acc, al_cdr(Dd))
                    )
            end
    end.

%% Collect non-local evaluated references of module-private `defmacro`s (and their local pure helpers and reached
%% local macros) in one unit, plus whether full-prelude extraction is required; returns `(cons ext-refs need-full)`.
xa_xao_priv_mac_ext_refs(U0, TypesAvl) ->
    Um0 = xa_expand_modules_with_mods_opt(U0, TypesAvl, nil, true),
    ModExps = xa_xao_unit_mod_exports(U0, nil),
    Hr = xa_xao_index_unit_helpers(Um0, 0, nil, nil, nil, nil, nil),
    Hmap = al_nth(0, Hr),
    Tmap = al_nth(1, Hr),
    Pmacs = xa_xao_collect_unit_priv_macs(Um0, 0, ModExps, nil, nil),
    case (Pmacs =:= nil orelse Pmacs =:= []) of
        true -> [nil];
        false ->
            Mmap = xa_xao_index_mac_map(Pmacs, nil),
            Todo = xa_xao_seed_mac_syms(Pmacs, Hmap, Tmap, nil),
            Rr = xa_xao_reach_all_ext(Todo, Hmap, Tmap, Mmap, [nil], [nil], nil, nil, nil, nil),
            Helpers = al_car(Rr),
            Ext0 = xa_xao_collect_mac_type_ext_refs(Pmacs, Hmap, Tmap, al_cdr(Rr)),
            ExtRefs = xa_xao_collect_helpers_ext_refs(Helpers, Hmap, Tmap, Mmap, Ext0),
            NeedFull = case (not al_null(xa_xao_macgen_set(Pmacs, nil))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not (ExtRefs =:= nil orelse ExtRefs =:= [])) of
                        true ->
                            xa_xao_unit_has_unqual_import_stk([U0]);
                        false -> nil
                    end
            end,
            al_cons(ExtRefs, NeedFull)
    end.

%% Tail-recursively test whether a unit contains any unqualified `(import M)` (without `:as` alias).
xa_xao_unit_has_unqual_import_stk(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_xao_unit_has_unqual_import_stk(al_cdr(Stk));
            false -> F = al_car(al_car(Stk)),
            Rest = al_cdr(al_car(Stk)),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "import")) of
                true -> case al_truthy(xa_xao_imp_has_as_p(al_cdr(al_cdr(F)))) of
                    true -> xa_xao_unit_has_unqual_import_stk(al_cons(Rest, al_cdr(Stk)));
                    false -> true
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                    al_pairp(al_cdr(F))) of
                    true -> xa_xao_unit_has_unqual_import_stk([al_cdr(al_cdr(F)) | al_cons(Rest, al_cdr(Stk))]);
                    false -> xa_xao_unit_has_unqual_import_stk(al_cons(Rest, al_cdr(Stk)))
                end
            end
        end
    end.

%% True when an `(import M ...)` option list carries `:as`.
xa_xao_imp_has_as_p(Opts) ->
    case al_null((is_list(Opts) andalso Opts =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Opts)) andalso (string:lowercase(al_str(al_car(Opts))) =:= ":as")) of
            true -> true;
            false -> xa_xao_imp_has_as_p(al_cdr(Opts))
        end
    end.

%% Pass 2 of XAO macro-prelude extraction: index all unit helpers and collect all alpha-renamed exported macros.
xa_xao_pass2_units(Uinfos, PubRmap, Mset, MacsAcc, Hmap, Tmap, RawPair, RmapsAcc) ->
    case (Uinfos =:= nil orelse Uinfos =:= []) of
        true -> [lists:reverse(MacsAcc), Hmap, Tmap, RawPair, RmapsAcc];
        false ->
            Ui = al_car(Uinfos),
            Uid = al_nth(0, Ui),
            ModExps = al_nth(1, Ui),
            Um = al_nth(2, Ui),
            PrivRmap = al_nth(3, Ui),
            Rmap = xa_xao_merge_avl(PrivRmap, PubRmap),
            Hr = xa_xao_index_unit_helpers(Um, Uid, Rmap, Hmap, Tmap, al_car(RawPair), al_cdr(RawPair)),
            Mr = xa_xao_collect_unit_macs(Um, Uid, ModExps, Rmap, Mset, MacsAcc),
            xa_xao_pass2_units(
                al_cdr(Uinfos),
                PubRmap,
                al_car(Mr),
                al_cdr(Mr),
                al_nth(0, Hr),
                al_nth(1, Hr),
                al_nth(2, Hr),
                xa_avl_put(al_str(Uid), Rmap, RmapsAcc)
            )
    end.

%% Index tagged `(uid . defmacro)` entries by lowercase macro name into an AVL map.
xa_xao_index_mac_map(Tmacs, Acc) ->
    case (Tmacs =:= nil orelse Tmacs =:= []) of
        true -> Acc;
        false ->
            Mf = al_cdr(al_car(Tmacs)),
            Mnm = string:lowercase(al_str(al_nth(1, Mf))),
            xa_xao_index_mac_map(al_cdr(Tmacs), xa_avl_put(Mnm, Mf, Acc))
    end.

%% Linear membership test checking whether `target` occurs in a list of lowercase symbol strings.
% -spec xa_xao_sym_in_list_p(string(), xa_comp_str_list()) -> boolean().
xa_xao_sym_in_list_p(Target, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= Target) of
            true -> true;
            false -> xa_xao_sym_in_list_p(Target, al_cdr(Xs))
        end
    end.

%% Filter symbols down to ADT constructors registered in the unit-tagged helper map.
xa_xao_filter_tagged_data_syms(Syms, Hmap, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Syms),
            Hit = xa_avl_get(Nm, Hmap),
            case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                al_pairp(al_cdr(Hit)) andalso
                al_pairp(al_cdr(al_cdr(Hit))) andalso
                is_atom(al_car(al_cdr(al_cdr(Hit)))) andalso
                (string:lowercase(al_str(al_car(al_cdr(al_cdr(Hit))))) =:= "data")) of
                true -> xa_xao_filter_tagged_data_syms(al_cdr(Syms), Hmap, al_cons(al_cons(nil, Nm), Acc));
                false -> xa_xao_filter_tagged_data_syms(al_cdr(Syms), Hmap, Acc)
            end
    end.

%% Gather initial helper and type-alias dependency symbols from all exported macros (pulling all symbols if a macro generates `defmacro`).
xa_xao_seed_mac_syms(Tmacs, Hmap, Tmap, Acc) ->
    case (Tmacs =:= nil orelse Tmacs =:= []) of
        true -> Acc;
        false ->
            Mf = al_cdr(al_car(Tmacs)),
            Body = al_cdr(al_cdr(al_cdr(Mf))),
            Mlex = xa_umac_bind_ps_avl(al_nth(2, Mf), nil),
            Bsyms = xa_umac_scan_eval_syms(xa_umac_push_lex_list(Body, Mlex, nil), nil),
            AllS = xa_umac_all_syms_loop([Body], nil),
            Acc0 = xa_umac_tag_val_syms(Bsyms, Acc),
            Acc1 = xa_xao_filter_tagged_data_syms(AllS, Hmap, Acc0),
            Acc1b = xa_umac_filter_type_syms(AllS, Tmap, Acc1),
            Acc2 = case al_truthy(xa_xao_sym_in_list_p("defmacro", AllS)) of
                true -> xa_umac_tag_val_syms(AllS, Acc1b);
                false -> Acc1b
            end,
            xa_xao_seed_mac_syms(al_cdr(Tmacs), Hmap, Tmap, Acc2)
    end.

%% Collect type, refinement, and ADT-constructor dependencies for a unit-tagged helper form.
xa_xao_tagged_extra_syms(Hf, Hmap) ->
    Hhd = string:lowercase(al_str(al_car(Hf))),
    case ((Hhd =:= "struct") orelse (Hhd =:= "defstruct")) of
        true -> xa_umac_struct_field_type_syms(al_cdr(al_cdr(Hf)), nil);
        false -> case (Hhd =:= "data") of
            true -> xa_umac_data_var_type_syms(al_cdr(al_cdr(Hf)), nil);
            false -> case (Hhd =:= "type") of
                true -> xa_umac_tag_type_syms(xa_umac_all_syms_loop([al_nth(2, Hf)], nil), nil);
                false -> case ((Hhd =:= "def") orelse
                    (Hhd =:= "defun") orelse
                    (Hhd =:= "def-") orelse
                    (Hhd =:= "defun-local")) of
                    true -> Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(Hf)))),
                    Hlex = xa_umac_bind_ps_avl(al_nth(2, Hf), nil),
                    Ts1 = xa_umac_param_type_syms(al_nth(2, Hf), nil),
                    Ts2 = case al_truthy(al_car(Sig)) of
                        true -> xa_umac_ret_type_syms(al_nth(1, Sig), Ts1);
                        false -> Ts1
                    end,
                    Rstk0 = xa_umac_param_ref_evals(al_nth(2, Hf), Hlex, nil),
                    Rstk = case al_truthy(al_car(Sig)) of
                        true -> xa_umac_ret_ref_evals(al_nth(1, Sig), Hlex, Rstk0);
                        false -> Rstk0
                    end,
                    Rsyms = xa_umac_tag_val_syms(xa_umac_scan_eval_syms(Rstk, nil), Ts2),
                    Hbody = al_nth(4, Sig),
                    xa_xao_filter_tagged_data_syms(xa_umac_all_syms_loop([Hbody], nil), Hmap, Rsyms);
                    false -> nil
                end
            end
        end
    end.

%% Record an unresolved type reference into `ext` unless it is a builtin type name.
% local
xa_xao_ext_put_type(Nm, Ext) ->
    case al_truthy(xa_str_in(
        Nm,
        "i64",
        "f64",
        "bool",
        "str",
        "sym",
        "any",
        "vec",
        "list",
        "map",
        "pair",
        "pvec",
        "slice",
        "fn"
    )) of
        true -> Ext;
        false -> xa_avl_put(Nm, true, Ext)
    end.

%% Record an unresolved value reference into `ext` unless it is a non-overridable special form.
% local
xa_xao_ext_put_val(Nm, Ext) ->
    case al_truthy(xa_xao_special_form_p(Nm)) of
        true -> Ext;
        false -> xa_avl_put(Nm, true, Ext)
    end.

%% Tag macro body symbols as value requirements, resolving unmangled quoted names through `rmap` into `hmap` keys.
% local
xa_xao_tag_mac_syms(Syms, Mmap, Rmap, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Syms),
            Rhit = case (Rmap =:= nil orelse Rmap =:= []) of
                true -> nil;
                false -> xa_avl_get(Nm, Rmap)
            end,
            case (Rhit =:= nil orelse Rhit =:= []) of
                true -> xa_xao_tag_mac_syms(al_cdr(Syms), Mmap, Rmap, al_cons(al_cons(nil, Nm), Acc));
                false -> case al_null(xa_avl_get(Nm, Mmap)) of
                    true -> xa_xao_tag_mac_syms(
                        al_cdr(Syms),
                        Mmap,
                        Rmap,
                        al_cons(al_cons(nil, string:lowercase(al_str(al_cdr(Rhit)))), Acc)
                    );
                    false -> xa_xao_tag_mac_syms(
                        al_cdr(Syms),
                        Mmap,
                        Rmap,
                        [al_cons(nil, string:lowercase(al_str(al_cdr(Rhit)))) | al_cons(al_cons(nil, Nm), Acc)]
                    )
                end
            end
    end.

%% Transitive reachability closure collecting reached helpers/types and all unresolved external refs (including symbols
%% surfaced when expanding macros in `mmap`, resolved through `rmap`), returning `(cons helpers ext-avl)`.
xa_xao_reach_all_ext(Todo, Hmap, Tmap, Mmap, Vseen, Tseen, Mseen, Facc, Ext, Rmap) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> al_cons(lists:reverse(Facc), Ext);
        false ->
            It = al_car(Todo),
            IsTreq = al_car(It),
            Nm = al_cdr(It),
            Rem = al_cdr(Todo),
            case al_truthy(IsTreq) of
                true ->
                    Tvis = al_car(Tseen),
                    Temit = al_cdr(Tseen),
                    case (not al_null(xa_avl_get(Nm, Tvis))) of
                        true -> xa_xao_reach_all_ext(Rem, Hmap, Tmap, Mmap, Vseen, Tseen, Mseen, Facc, Ext, Rmap);
                        false ->
                            Hit = xa_avl_get(Nm, Tmap),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true ->
                                    xa_xao_reach_all_ext(
                                        Rem,
                                        Hmap,
                                        Tmap,
                                        Mmap,
                                        Vseen,
                                        al_cons(xa_avl_put(Nm, true, Tvis), Temit),
                                        Mseen,
                                        Facc,
                                        xa_xao_ext_put_type(Nm, Ext),
                                        Rmap
                                    );
                                false ->
                                    Tagf = al_cdr(Hit),
                                    Uid = al_car(Tagf),
                                    Hf = al_cdr(Tagf),
                                    Hnm0 = string:lowercase(al_str(case al_pairp(al_nth(1, Hf)) of
    true -> al_car(al_nth(1, Hf));
    false -> al_nth(1, Hf)
end)),
                                    Tkey = (al_str(Uid) ++ (":" ++ Hnm0)),
                                    Already = (not al_null(xa_avl_get(Tkey, Temit))),
                                    Tseen1 = al_cons(xa_avl_put(Nm, true, Tvis), xa_avl_put(Tkey, true, Temit)),
                                    Facc1 = case al_truthy(Already) of
                                        true -> Facc;
                                        false -> al_cons(Tagf, Facc)
                                    end,
                                    Hsyms = case al_truthy(Already) of
                                        true -> nil;
                                        false -> xa_xao_tagged_extra_syms(Hf, Hmap)
                                    end,
                                    xa_xao_reach_all_ext(
                                        xa_rev_prepend(Hsyms, Rem),
                                        Hmap,
                                        Tmap,
                                        Mmap,
                                        Vseen,
                                        Tseen1,
                                        Mseen,
                                        Facc1,
                                        Ext,
                                        Rmap
                                    )
                            end
                    end;
                false ->
                    Vvis = al_car(Vseen),
                    Vemit = al_cdr(Vseen),
                    case (not al_null(xa_avl_get(Nm, Vvis))) of
                        true -> xa_xao_reach_all_ext(Rem, Hmap, Tmap, Mmap, Vseen, Tseen, Mseen, Facc, Ext, Rmap);
                        false ->
                            Mhit = xa_avl_get(Nm, Mmap),
                            case ((not (Mhit =:= nil orelse Mhit =:= [])) andalso al_null(xa_avl_get(Nm, Mseen))) of
                                true ->
                                    Mf = al_cdr(Mhit),
                                    Msyms = xa_xao_tag_mac_syms(xa_umac_all_syms_loop([al_cdr(al_cdr(al_cdr(Mf)))], nil), Mmap, Rmap, nil),
                                    Dhit = xa_avl_get(Nm, Hmap),
                                    IsData = ((not (Dhit =:= nil orelse Dhit =:= [])) andalso
                                        al_pairp(al_cdr(Dhit)) andalso
                                        al_pairp(al_cdr(al_cdr(Dhit))) andalso
                                        is_atom(al_car(al_cdr(al_cdr(Dhit)))) andalso
                                        (string:lowercase(al_str(al_car(al_cdr(al_cdr(Dhit))))) =:= "data")),
                                    Todo1 = xa_rev_prepend(Msyms, Rem),
                                    xa_xao_reach_all_ext(
                                        case al_truthy(IsData) of
                                            true -> al_cons(It, Todo1);
                                            false -> Todo1
                                        end,
                                        Hmap,
                                        Tmap,
                                        Mmap,
                                        case al_truthy(IsData) of
                                            true -> Vseen;
                                            false -> al_cons(xa_avl_put(Nm, true, Vvis), Vemit)
                                        end,
                                        Tseen,
                                        xa_avl_put(Nm, true, Mseen),
                                        Facc,
                                        Ext,
                                        Rmap
                                    );
                                false ->
                                    Hit_1 = xa_avl_get(Nm, Hmap),
                                    case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                                        true ->
                                            xa_xao_reach_all_ext(
                                                Rem,
                                                Hmap,
                                                Tmap,
                                                Mmap,
                                                al_cons(xa_avl_put(Nm, true, Vvis), Vemit),
                                                Tseen,
                                                Mseen,
                                                Facc,
                                                xa_xao_ext_put_val(Nm, Ext),
                                                Rmap
                                            );
                                        false ->
                                            Tagf_1 = al_cdr(Hit_1),
                                            Uid_1 = al_car(Tagf_1),
                                            Hf_1 = al_cdr(Tagf_1),
                                            Hhd = string:lowercase(al_str(al_car(Hf_1))),
                                            IsType = ((Hhd =:= "struct") orelse
                                                (Hhd =:= "defstruct") orelse
                                                (Hhd =:= "data") orelse
                                                (Hhd =:= "type")),
                                            Hnm0_1 = string:lowercase(al_str(case al_pairp(al_nth(1, Hf_1)) of
    true -> al_car(al_nth(1, Hf_1));
    false -> al_nth(1, Hf_1)
end)),
                                            Fkey = (al_str(Uid_1) ++ (":" ++ Hnm0_1)),
                                            case al_truthy(IsType) of
                                                true ->
                                                    Tvis_1 = al_car(Tseen),
                                                    Temit_1 = al_cdr(Tseen),
                                                    Already_1 = (not al_null(xa_avl_get(Fkey, Temit_1))),
                                                    Vseen1 = al_cons(xa_avl_put(Nm, true, Vvis), Vemit),
                                                    Tseen1_1 = al_cons(Tvis_1, xa_avl_put(Fkey, true, Temit_1)),
                                                    Facc1_1 = case al_truthy(Already_1) of
                                                        true -> Facc;
                                                        false -> al_cons(Tagf_1, Facc)
                                                    end,
                                                    Hsyms_1 = case al_truthy(Already_1) of
                                                        true -> nil;
                                                        false -> xa_xao_tagged_extra_syms(Hf_1, Hmap)
                                                    end,
                                                    xa_xao_reach_all_ext(
                                                        xa_rev_prepend(Hsyms_1, Rem),
                                                        Hmap,
                                                        Tmap,
                                                        Mmap,
                                                        Vseen1,
                                                        Tseen1_1,
                                                        Mseen,
                                                        Facc1_1,
                                                        Ext,
                                                        Rmap
                                                    );
                                                false ->
                                                    Already_2 = (not al_null(xa_avl_get(Fkey, Vemit))),
                                                    Vseen1_1 = al_cons(xa_avl_put(Nm, true, Vvis), xa_avl_put(Fkey, true, Vemit)),
                                                    Facc1_2 = case al_truthy(Already_2) of
                                                        true -> Facc;
                                                        false -> al_cons(Tagf_1, Facc)
                                                    end,
                                                    IsDef = ((Hhd =:= "def") orelse
                                                        (Hhd =:= "defun") orelse
                                                        (Hhd =:= "def-") orelse
                                                        (Hhd =:= "defun-local")),
                                                    Hbody = case (al_truthy(IsDef) andalso (Already_2 =:= nil orelse Already_2 =:= [])) of
                                                        true -> al_nth(4, xa_split_defun_sig(al_cdr(al_cdr(al_cdr(Hf_1)))));
                                                        false -> nil
                                                    end,
                                                    Hlex = case (al_truthy(IsDef) andalso (Already_2 =:= nil orelse Already_2 =:= [])) of
                                                        true -> xa_umac_bind_ps_avl(al_nth(2, Hf_1), nil);
                                                        false -> nil
                                                    end,
                                                    Hsyms0 = case al_truthy(Already_2) of
                                                        true -> nil;
                                                        false -> xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(Hbody, Hlex, nil), nil), nil)
                                                    end,
                                                    Hsyms_2 = case al_truthy(Already_2) of
                                                        true -> nil;
                                                        false -> xa_rev_prepend(xa_xao_tagged_extra_syms(Hf_1, Hmap), Hsyms0)
                                                    end,
                                                    xa_xao_reach_all_ext(
                                                        xa_rev_prepend(Hsyms_2, Rem),
                                                        Hmap,
                                                        Tmap,
                                                        Mmap,
                                                        Vseen1_1,
                                                        Tseen,
                                                        Mseen,
                                                        Facc1_2,
                                                        Ext,
                                                        Rmap
                                                    )
                                            end
                                    end
                            end
                    end
            end
    end.

%% Transitive reachability closure across all XAO units collecting every helper and type needed by exported macros.
xa_xao_reach_all(Todo, Hmap, Tmap, Mmap, Vseen, Tseen, Mseen, Facc) ->
    al_car(xa_xao_reach_all_ext(Todo, Hmap, Tmap, Mmap, Vseen, Tseen, Mseen, Facc, nil, nil)).

%% Identify macro-generating macros (macros whose bodies mention `defmacro`) requiring pre-harvesting across units.
xa_xao_macgen_set(Tmacs, Acc) ->
    case (Tmacs =:= nil orelse Tmacs =:= []) of
        true -> Acc;
        false ->
            Mf = al_cdr(al_car(Tmacs)),
            Mnm = string:lowercase(al_str(al_nth(1, Mf))),
            AllS = xa_umac_all_syms_loop([al_cdr(al_cdr(al_cdr(Mf)))], nil),
            case al_truthy(xa_xao_sym_in_list_p("defmacro", AllS)) of
                true -> xa_xao_macgen_set(al_cdr(Tmacs), xa_avl_put(Mnm, true, Acc));
                false -> xa_xao_macgen_set(al_cdr(Tmacs), Acc)
            end
    end.

%% Find top-level calls to macro-generating macros in a unit so their generated `defmacro`s can be harvested.
xa_xao_pick_top_calls(Forms, Mgset, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(xa_avl_get(string:lowercase(al_str(al_car(F))), Mgset)))) of
                true -> xa_xao_pick_top_calls(al_cdr(Forms), Mgset, al_cons(F, Acc));
                false -> xa_xao_pick_top_calls(al_cdr(Forms), Mgset, Acc)
            end
    end.

%% Strip leading unit-id tags from `(uid . form)` pairs.
xa_xao_strip_tags(Tforms, Acc) ->
    case (Tforms =:= nil orelse Tforms =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_xao_strip_tags(al_cdr(Tforms), al_cons(al_cdr(al_car(Tforms)), Acc))
    end.

%% Validate and collect exported `defmacro` forms produced by expanding macro-generating calls in a unit.
xa_xao_pick_gen_macs(Forms, Uid, ModExps, Rmap, Mset, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Mset, Acc);
        false ->
            F = al_car(Forms),
            case al_truthy(xa_umac_form_is_defmacro_p(F)) of
                true ->
                    case (al_null(xa_proper_list_p(F)) orelse (xa_list_len(F) < 4) orelse al_null(is_atom(al_nth(1, F)))) of
                        true -> error("Malformed defmacro: expected (defmacro name (params...) body...)");
                        false ->
                            Mnm = string:lowercase(al_str(al_nth(1, F))),
                            Body = al_cdr(al_cdr(al_cdr(F))),
                            case al_truthy(xa_umac_reserved_p(Mnm)) of
                                true -> error(("Cannot define defmacro with reserved name: " ++ Mnm));
                                false -> case (not al_null(xa_avl_get(Mnm, Mset))) of
                                    true -> error(("Duplicate defmacro: " ++ Mnm));
                                    false -> case (al_pairp(al_cdr(Body)) andalso al_truthy(xa_umac_cap_spec_p(al_car(Body)))) of
                                        true -> error(("defmacro must be pure; capability annotations are not allowed on " ++ Mnm));
                                        false -> _Pchk = xa_umac_parse_params_loop(al_nth(2, F), nil, nil, Mnm),
                                        case al_truthy(xa_xao_mac_exported_p(F, ModExps)) of
                                            true ->
                                                Nf = xa_xao_arw_mac_form(F, Rmap),
                                                xa_xao_pick_gen_macs(
                                                    al_cdr(Forms),
                                                    Uid,
                                                    ModExps,
                                                    Rmap,
                                                    xa_avl_put(Mnm, true, Mset),
                                                    al_cons(al_cons(Uid, Nf), Acc)
                                                );
                                            false -> xa_xao_pick_gen_macs(al_cdr(Forms), Uid, ModExps, Rmap, Mset, Acc)
                                        end
                                    end
                                end
                            end
                    end;
                false -> xa_xao_pick_gen_macs(al_cdr(Forms), Uid, ModExps, Rmap, Mset, Acc)
            end
    end.

%% Expand top-level macro-generating calls across all XAO units to harvest dynamically generated cross-unit `defmacro`s.
% !caps: !jit
xa_xao_harvest_macgen_units(Uinfos, Mgset, BaseForms, BaseMset, Rmaps, Mset, Acc) ->
    case (Uinfos =:= nil orelse Uinfos =:= []) of
        true -> Acc;
        false ->
            Ui = al_car(Uinfos),
            Uid = al_nth(0, Ui),
            ModExps = al_nth(1, Ui),
            Uforms = al_nth(2, Ui),
            Calls = xa_xao_pick_top_calls(Uforms, Mgset, nil),
            case (Calls =:= nil orelse Calls =:= []) of
                true -> xa_xao_harvest_macgen_units(al_cdr(Uinfos), Mgset, BaseForms, BaseMset, Rmaps, Mset, Acc);
                false ->
                    StartId = (xa_umac_max_mg_loop([BaseForms, Calls], 0) + 1),
                    Combined = xa_append_fast(BaseForms, al_cons(['__xa_xao_unit_sep__'], Calls)),
                    Res = xa_xao_run_base_waves(Combined, BaseMset, StartId, 0, true, xa_umac_total_fuel()),
                    case al_null(al_car(Res)) of
                        true -> error(("Macro expansion error: " ++ al_cdr(Res)));
                        false ->
                            Out = xa_xao_after_sep(al_cdr(Res)),
                            Rhit = xa_avl_get(al_str(Uid), Rmaps),
                            Urmap = case (Rhit =:= nil orelse Rhit =:= []) of
                                true -> nil;
                                false -> al_cdr(Rhit)
                            end,
                            Pk = xa_xao_pick_gen_macs(Out, Uid, ModExps, Urmap, Mset, Acc),
                            xa_xao_harvest_macgen_units(
                                al_cdr(Uinfos),
                                Mgset,
                                BaseForms,
                                BaseMset,
                                Rmaps,
                                al_car(Pk),
                                al_cdr(Pk)
                            )
                    end
            end
    end.

%% Strip type/refinement wrappers from a parameter list to build forwarding alias definitions.
xa_xao_param_names_only(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xa_xao_param_names_only(
                al_cdr(Ps),
                al_cons(case (is_list(P) andalso P =/= []) of
                    true -> al_car(P);
                    false -> P
                end, Acc)
            )
    end.

%% Argument list a forwarding alias passes on: the bound parameter names only. The `&rest` marker names no
%% value, so it is dropped here while the alias keeps it in its own parameter list, and the rest parameter
%% (`&rest (xs (list T))` -> `xs`) forwards as the one positional slot that holds its list.
xa_xao_param_args_only(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_xif_rest_marker_p(al_car(Ps))) of
            true -> xa_xao_param_args_only(al_cdr(Ps), Acc);
            false -> P = al_car(Ps),
            xa_xao_param_args_only(
                al_cdr(Ps),
                al_cons(case (is_list(P) andalso P =/= []) of
                    true -> al_car(P);
                    false -> P
                end, Acc)
            )
        end
    end.

%% Body a forwarding alias calls its target with. A variadic alias forwards through `apply` so the rest
%% list it received is spread back into the target's rest slot; a plain call would hand that list on as
%% one more extra argument and the variadic lowering would pack it a second time.
xa_xao_alias_call(Msym, Ps, Pargs) ->
    case (xa_rest_marker_idx(Ps, 0) < 0) of
        true -> al_cons(Msym, Pargs);
        false -> [apply | al_cons(Msym, Pargs)]
    end.

%% Generate `xao-pre-alias` forwarding stubs for public helpers referenced by macro-generating macros.
xa_xao_collect_mg_pub_syms(Syms, PubRaw, Seen, ExtraTodo, Aliases) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> [Seen, ExtraTodo, Aliases];
        false ->
            Nm = al_car(Syms),
            case (not al_null(xa_avl_get(Nm, Seen))) of
                true -> xa_xao_collect_mg_pub_syms(al_cdr(Syms), PubRaw, Seen, ExtraTodo, Aliases);
                false ->
                    Hit = xa_avl_get(Nm, PubRaw),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xa_xao_collect_mg_pub_syms(al_cdr(Syms), PubRaw, Seen, ExtraTodo, Aliases);
                        false ->
                            Info = al_cdr(Hit),
                            Huid = al_nth(0, Info),
                            Onm = al_nth(1, Info),
                            Ps = xa_xao_param_names_only(al_nth(2, Info), nil),
                            Pargs = xa_xao_param_args_only(al_nth(2, Info), nil),
                            Msym = al_nth(3, Info),
                            Fdef = [def, al_sym(Onm), Ps, xa_xao_alias_call(Msym, Ps, Pargs)],
                            Aitem = ['xao-pre-alias', Huid, Onm, Fdef],
                            xa_xao_collect_mg_pub_syms(
                                al_cdr(Syms),
                                PubRaw,
                                xa_avl_put(Nm, true, Seen),
                                al_cons(al_cons(nil, string:lowercase(al_str(Msym))), ExtraTodo),
                                al_cons(Aitem, Aliases)
                            )
                    end
            end
    end.

%% Collect public helper forwarding aliases across all macro-generating macros.
xa_xao_collect_mg_pub(Tmacs, Mgset, PubRaw, Seen, ExtraTodo, Aliases) ->
    case (Tmacs =:= nil orelse Tmacs =:= []) of
        true -> [Seen, ExtraTodo, Aliases];
        false ->
            Tm = al_car(Tmacs),
            Mf = al_cdr(Tm),
            Mnm = string:lowercase(al_str(al_nth(1, Mf))),
            case al_null(xa_avl_get(Mnm, Mgset)) of
                true -> xa_xao_collect_mg_pub(al_cdr(Tmacs), Mgset, PubRaw, Seen, ExtraTodo, Aliases);
                false ->
                    AllS = xa_umac_all_syms_loop([al_cdr(al_cdr(al_cdr(Mf)))], nil),
                    R = xa_xao_collect_mg_pub_syms(AllS, PubRaw, Seen, ExtraTodo, Aliases),
                    xa_xao_collect_mg_pub(al_cdr(Tmacs), Mgset, PubRaw, al_nth(0, R), al_nth(1, R), al_nth(2, R))
            end
    end.

%% Generate `xao-pre-alias` forwarding stubs for unambiguous unit-private helpers referenced by macro-generating macros.
xa_xao_collect_mg_priv_syms(Syms, Muid, PrivRaw, PubRaw, Seen, PrivOwners, ExtraTodo, Aliases) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> [Seen, PrivOwners, ExtraTodo, Aliases];
        false ->
            Nm = al_car(Syms),
            Phit = xa_avl_get((al_str(Muid) ++ (":" ++ Nm)), PrivRaw),
            case ((Phit =:= nil orelse Phit =:= []) orelse (not al_null(xa_avl_get(Nm, PubRaw)))) of
                true ->
                    xa_xao_collect_mg_priv_syms(
                        al_cdr(Syms),
                        Muid,
                        PrivRaw,
                        PubRaw,
                        Seen,
                        PrivOwners,
                        ExtraTodo,
                        Aliases
                    );
                false ->
                    Info = al_cdr(Phit),
                    Huid = al_nth(0, Info),
                    Ohit = xa_avl_get(Nm, PrivOwners),
                    case ((not (Ohit =:= nil orelse Ohit =:= [])) andalso (not (al_cdr(Ohit) =:= Huid))) of
                        true -> error(("Ambiguous cross-unit private macro-generator helper: " ++ Nm));
                        false -> case (not al_null(xa_avl_get(Nm, Seen))) of
                            true -> xa_xao_collect_mg_priv_syms(
                                al_cdr(Syms),
                                Muid,
                                PrivRaw,
                                PubRaw,
                                Seen,
                                PrivOwners,
                                ExtraTodo,
                                Aliases
                            );
                            false -> Onm = al_nth(1, Info),
                            Ps = xa_xao_param_names_only(al_nth(2, Info), nil),
                            Pargs = xa_xao_param_args_only(al_nth(2, Info), nil),
                            Msym = al_nth(3, Info),
                            Fdef = [def, al_sym(Onm), Ps, xa_xao_alias_call(Msym, Ps, Pargs)],
                            Aitem = ['xao-pre-alias', Huid, Onm, Fdef],
                            xa_xao_collect_mg_priv_syms(
                                al_cdr(Syms),
                                Muid,
                                PrivRaw,
                                PubRaw,
                                xa_avl_put(Nm, true, Seen),
                                xa_avl_put(Nm, Huid, PrivOwners),
                                al_cons(al_cons(nil, string:lowercase(al_str(Msym))), ExtraTodo),
                                al_cons(Aitem, Aliases)
                            )
                        end
                    end
            end
    end.

%% Collect private helper forwarding aliases across all macro-generating macros.
xa_xao_collect_mg_priv(Tmacs, Mgset, PrivRaw, PubRaw, Seen, PrivOwners, ExtraTodo, Aliases) ->
    case (Tmacs =:= nil orelse Tmacs =:= []) of
        true -> al_cons(ExtraTodo, lists:reverse(Aliases));
        false ->
            Tm = al_car(Tmacs),
            Muid = al_car(Tm),
            Mf = al_cdr(Tm),
            Mnm = string:lowercase(al_str(al_nth(1, Mf))),
            case al_null(xa_avl_get(Mnm, Mgset)) of
                true -> xa_xao_collect_mg_priv(al_cdr(Tmacs), Mgset, PrivRaw, PubRaw, Seen, PrivOwners, ExtraTodo, Aliases);
                false ->
                    AllS = xa_umac_all_syms_loop([al_cdr(al_cdr(al_cdr(Mf)))], nil),
                    R = xa_xao_collect_mg_priv_syms(AllS, Muid, PrivRaw, PubRaw, Seen, PrivOwners, ExtraTodo, Aliases),
                    xa_xao_collect_mg_priv(
                        al_cdr(Tmacs),
                        Mgset,
                        PrivRaw,
                        PubRaw,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R)
                    )
            end
    end.

%% Collect both public and private forwarding aliases needed by macro-generating macros.
xa_xao_collect_mg_aliases(Tmacs, Mgset, PrivRaw, PubRaw) ->
    Pr = xa_xao_collect_mg_pub(Tmacs, Mgset, PubRaw, nil, nil, nil),
    xa_xao_collect_mg_priv(
        Tmacs,
        Mgset,
        PrivRaw,
        PubRaw,
        al_nth(0, Pr),
        nil,
        al_nth(1, Pr),
        al_nth(2, Pr)
    ).

%% Wrap unit-tagged prelude forms as `(xao-pre-item uid form)` records for per-unit filtering.
xa_xao_wrap_pre_items(Tforms, Acc) ->
    case (Tforms =:= nil orelse Tforms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Tforms),
            xa_xao_wrap_pre_items(al_cdr(Tforms), al_cons(['xao-pre-item', al_car(It), al_cdr(It)], Acc))
    end.

%% Build an AVL set of lowercase macro names from unit-tagged macro records.
xa_xao_mac_names_set(Tmacs, Acc) ->
    case (Tmacs =:= nil orelse Tmacs =:= []) of
        true -> Acc;
        false ->
            Mnm = string:lowercase(al_str(al_nth(1, al_cdr(al_car(Tmacs))))),
            xa_xao_mac_names_set(al_cdr(Tmacs), xa_avl_put(Mnm, true, Acc))
    end.

%% Recover the original unmangled function name from a `__xam_p<uid>_<name>` prelude helper symbol.
xa_xao_mangled_orig_name(S) ->
    Low = string:lowercase(S),
    N = al_len(Low),
    case al_truthy(xa_umac_xam_pre_p(Low)) of
        true ->
            Us = string_find(Low, "_", 7),
            case ((Us > 7) andalso ((Us + 1) < N)) of
                true -> al_sub(Low, (Us + 1), N);
                false -> nil
            end;
        false -> nil
    end.

%% Build `xao-pre-alias` stubs so unmangled public helper names remain callable in macro-expanded code across units.
xa_xao_collect_pub_aliases(Helpers, PubRaw, Seen, Acc) ->
    case (Helpers =:= nil orelse Helpers =:= []) of
        true -> al_cons(Seen, lists:reverse(Acc));
        false ->
            It = al_car(Helpers),
            Hf = al_cdr(It),
            case al_truthy(xa_xao_is_mangled_helper_p(Hf)) of
                true ->
                    Onm = xa_xao_mangled_orig_name(al_str(xa_def_hdr_name(al_nth(1, Hf)))),
                    case ((Onm =:= nil orelse Onm =:= []) orelse (not al_null(xa_avl_get(Onm, Seen)))) of
                        true -> xa_xao_collect_pub_aliases(al_cdr(Helpers), PubRaw, Seen, Acc);
                        false ->
                            Hit = xa_avl_get(Onm, PubRaw),
                            case ((Hit =:= nil orelse Hit =:= []) orelse (not (al_nth(0, al_cdr(Hit)) =:= al_car(It)))) of
                                true -> xa_xao_collect_pub_aliases(al_cdr(Helpers), PubRaw, Seen, Acc);
                                false ->
                                    Info = al_cdr(Hit),
                                    Huid = al_nth(0, Info),
                                    Ps = xa_xao_param_names_only(al_nth(2, Info), nil),
                                    Pargs = xa_xao_param_args_only(al_nth(2, Info), nil),
                                    Msym = al_nth(3, Info),
                                    Fdef = [def, al_sym(Onm), Ps, xa_xao_alias_call(Msym, Ps, Pargs)],
                                    Aitem = ['xao-pre-alias', Huid, Onm, Fdef],
                                    xa_xao_collect_pub_aliases(
                                        al_cdr(Helpers),
                                        PubRaw,
                                        xa_avl_put(Onm, true, Seen),
                                        al_cons(Aitem, Acc)
                                    )
                            end
                    end;
                false -> xa_xao_collect_pub_aliases(al_cdr(Helpers), PubRaw, Seen, Acc)
            end
    end.

%% Encode the outer namespace as plain reader data: module flattening needs names/arities, not an AVL object.
xa_xao_pre_type_entries(Keys, Types, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Key = al_car(Keys),
            xa_xao_pre_type_entries(al_cdr(Keys), Types, al_cons([Key, al_cdr(xa_avl_get(Key, Types))], Acc))
    end.

%% Include the outer type and module headers in the prelude so consumers use the same struct field syntax and cross-unit imports as prelude extraction.
% !caps: !jit
xa_xao_macro_prelude(Units) ->
    OuterTypes = xa_xao_prescan_types(Units, nil),
    OuterMods = xa_xao_prescan_mods(Units, nil, nil),
    Items0 = xa_xao_macro_prelude_with_types(Units, OuterTypes, OuterMods),
    Items1 = case (al_truthy(Items0) andalso al_truthy(OuterMods)) of
        true -> al_cons(['xao-pre-mods', xa_xao_mod_metas_to_entries(OuterMods, nil)], Items0);
        false -> Items0
    end,
    case (al_truthy(Items1) andalso al_truthy(OuterTypes)) of
        true -> al_cons(['xao-pre-types', xa_xao_pre_type_entries(xa_avl_keys_stk([OuterTypes], nil), OuterTypes, nil)], Items1);
        false -> Items1
    end.

%% Build the shared cross-unit macro prelude (`xao-pre-item`/`xao-pre-alias` records) for incremental multi-file XAO builds,
%% including cross-unit pure helpers called by module-private `defmacro`s.
% !caps: !jit
xa_xao_macro_prelude_with_types(Units, OuterTypes, OuterMods) ->
    P1 = xa_xao_pass1_units(Units, 0, nil, nil, OuterTypes, OuterMods),
    PubRmap = al_car(P1),
    Uinfos = al_cdr(P1),
    P2 = xa_xao_pass2_units(Uinfos, PubRmap, nil, nil, nil, nil, [nil], nil),
    Tmacs0 = al_nth(0, P2),
    Hmap = al_nth(1, P2),
    Tmap = al_nth(2, P2),
    RawPair = al_nth(3, P2),
    PrivRaw = al_car(RawPair),
    PubRaw = al_cdr(RawPair),
    Rmaps = al_nth(4, P2),
    Mmap0 = xa_xao_index_mac_map(Tmacs0, nil),
    PrivExtH = xa_xao_collect_priv_ext_helpers(Uinfos, Rmaps, Hmap, Tmap, Mmap0, nil, nil),
    case ((Tmacs0 =:= nil orelse Tmacs0 =:= []) andalso (PrivExtH =:= nil orelse PrivExtH =:= [])) of
        true -> nil;
        false ->
            Todo0 = xa_xao_seed_mac_syms(Tmacs0, Hmap, Tmap, nil),
            Helpers0a = al_car(xa_xao_reach_all_ext(Todo0, Hmap, Tmap, Mmap0, [nil], [nil], nil, nil, nil, PubRmap)),
            Helpers0 = case (PrivExtH =:= nil orelse PrivExtH =:= []) of
                true -> Helpers0a;
                false -> al_cdr(xa_xao_dedup_tagged_helpers(xa_append_fast(Helpers0a, PrivExtH), nil, nil))
            end,
            Mgset = xa_xao_macgen_set(Tmacs0, nil),
            case (Mgset =:= nil orelse Mgset =:= []) of
                true ->
                    Pal = xa_xao_collect_pub_aliases(Helpers0, PubRaw, nil, nil),
                    Items = xa_xao_wrap_pre_items(xa_append_fast(Helpers0, Tmacs0), nil),
                    xa_append_fast(Items, al_cdr(Pal));
                false ->
                    Alr = xa_xao_collect_mg_aliases(Tmacs0, Mgset, PrivRaw, PubRaw),
                    AlTodo = al_car(Alr),
                    MgAliases = al_cdr(Alr),
                    BaseForms = xa_append_fast(xa_xao_strip_tags(Helpers0, nil), xa_xao_strip_tags(Tmacs0, nil)),
                    Mset0 = xa_xao_mac_names_set(Tmacs0, nil),
                    ExtraTmacs = xa_xao_harvest_macgen_units(Uinfos, Mgset, BaseForms, Mset0, Rmaps, Mset0, nil),
                    Tmacs1 = case (ExtraTmacs =:= nil orelse ExtraTmacs =:= []) of
                        true -> Tmacs0;
                        false -> xa_append_fast(Tmacs0, lists:reverse(ExtraTmacs))
                    end,
                    Mmap1 = xa_xao_index_mac_map(Tmacs1, nil),
                    Todo1 = xa_rev_prepend(AlTodo, xa_xao_seed_mac_syms(Tmacs1, Hmap, Tmap, nil)),
                    Helpers1a = al_car(xa_xao_reach_all_ext(Todo1, Hmap, Tmap, Mmap1, [nil], [nil], nil, nil, nil, PubRmap)),
                    Helpers1 = case (PrivExtH =:= nil orelse PrivExtH =:= []) of
                        true -> Helpers1a;
                        false -> al_cdr(xa_xao_dedup_tagged_helpers(xa_append_fast(Helpers1a, PrivExtH), nil, nil))
                    end,
                    MgSeen = xa_xao_alias_names_set(MgAliases, nil),
                    Pal_1 = xa_xao_collect_pub_aliases(Helpers1, PubRaw, MgSeen, nil),
                    Items_1 = xa_xao_wrap_pre_items(xa_append_fast(Helpers1, Tmacs1), nil),
                    xa_append_fast(Items_1, xa_append_fast(MgAliases, al_cdr(Pal_1)))
            end
    end.

%% Validate that every entry in `srcs` is a string and count the list length before parallel parsing.
xa_xao_check_unit_srcs(Srcs, N) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> N;
        false -> case al_null((is_list(Srcs) andalso Srcs =/= [])) of
            true -> error("Malformed XAO unit source entry");
            false -> case al_null(is_list(al_car(Srcs))) of
                true -> error("Malformed XAO unit source entry");
                false -> xa_xao_check_unit_srcs(al_cdr(Srcs), al_wrap((N + 1)))
            end
        end
    end.

%% Worker parsing one XAO unit source string, returning sentinel `'__xa_deep_unit` when AST nesting exceeds safe IPC depth 200.
xa_xao_parse_unit_worker(S) ->
    Parsed = xa_std_parse_lisp(S),
    case al_truthy(xa_ast_exceeds_depth_p(Parsed, 200)) of
        true -> '__xa_deep_unit';
        false -> Parsed
    end.

%% Reconstruct parsed unit list from worker results, sequentially re-parsing any unit flagged `'__xa_deep_unit` on the main thread.
xa_xao_vec_to_list_rev(V, Srcv, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false ->
            It = al_at(V, I),
            Val = case (It =:= '__xa_deep_unit') of
                true -> xa_std_parse_lisp(al_at(Srcv, I));
                false -> It
            end,
            xa_xao_vec_to_list_rev(V, Srcv, al_wrap((I - 1)), al_cons(Val, Acc))
    end.

%% Parse a list of unit source strings into S-expression lists for `xa-xao-macro-prelude-srcs`, using `pmap-vec` for >=4 units.
xa_xao_parse_unit_srcs(Srcs, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso (is_list(Srcs) andalso Srcs =/= [])) of
        true ->
            N = xa_xao_check_unit_srcs(Srcs, 0),
            case (N >= 4) of
                true ->
                    Srcv = xa_air_list_to_vec(Srcs),
                    Pv = pmap_vec(fun xa_xao_parse_unit_worker/1, Srcv),
                    xa_xao_vec_to_list_rev(Pv, Srcv, al_wrap((al_len(Pv) - 1)), nil);
                false -> xa_xao_parse_unit_srcs_seq(Srcs, nil)
            end;
        false -> xa_xao_parse_unit_srcs_seq(Srcs, Acc)
    end.

%% Sequential fallback parsing unit source strings into S-expression lists.
xa_xao_parse_unit_srcs_seq(Srcs, Acc) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Srcs) andalso Srcs =/= [])) of
            true -> error("Malformed XAO unit source entry");
            false -> S = al_car(Srcs),
            case al_null(is_list(S)) of
                true -> error("Malformed XAO unit source entry");
                false -> xa_xao_parse_unit_srcs_seq(al_cdr(Srcs), al_cons(xa_std_parse_lisp(S), Acc))
            end
        end
    end.

%% Convenience entrypoint building the cross-unit XAO macro prelude directly from raw source strings.
% !caps: !jit
xa_xao_macro_prelude_srcs(UnitSrcs) ->
    xa_xao_macro_prelude(xa_xao_parse_unit_srcs(UnitSrcs, nil)).

%% Build an AVL set of original function names covered by a list of `xao-pre-alias` items.
xa_xao_alias_names_set(Aliases, Acc) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> Acc;
        false -> xa_xao_alias_names_set(al_cdr(Aliases), xa_avl_put(al_nth(2, al_car(Aliases)), true, Acc))
    end.

%% Slice a combined prelude+unit form list to return only the expanded forms following `__xa_xao_unit_sep__`.
xa_xao_after_sep(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> error("Internal error: XAO macro unit separator missing");
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "__xa_xao_unit_sep__")) of
                true -> al_cdr(Forms);
                false -> xa_xao_after_sep(al_cdr(Forms))
            end
    end.

%% Collect all function, struct-op, and data-op names locally defined in a unit to avoid colliding with prelude aliases.
xa_xao_unit_fn_names(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xa_proper_list_p(F)) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                        (not al_null(xa_def_hdr_name(al_nth(1, F))))) of
                        true -> xa_xao_unit_fn_names(
                            al_cdr(Forms),
                            xa_avl_put(string:lowercase(al_str(xa_def_hdr_name(al_nth(1, F)))), true, Acc)
                        );
                        false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct")) andalso
                            (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                            true -> Hinfo = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                            Sn = al_nth(0, Hinfo),
                            Tpset = xa_str_list_to_avl(al_nth(2, Hinfo), nil),
                            Fields = xa_mac_struct_fields_in_with(F, nil, Tpset),
                            _Th1 = xa_avl_put(("make-" ++ Sn), true, xa_avl_put((Sn ++ "-p"), true, Acc)),
                            _Th2 = xa_umac_add_struct_ops(Sn, Fields, true, _Th1),
                            xa_xao_unit_fn_names(al_cdr(Forms), _Th2);
                            false -> case ((Hn =:= "data") andalso
                                (xa_list_len(F) >= 3) andalso
                                (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                                true -> Hinfo_1 = xa_parse_type_hdr(al_nth(1, F), "Data error"),
                                Tn = al_nth(0, Hinfo_1),
                                _Th1_1 = Acc,
                                _Th2_1 = xa_avl_put((Tn ++ "-p"), true, _Th1_1),
                                _Th3 = xa_umac_add_data_ops(al_cdr(al_cdr(F)), true, _Th2_1),
                                xa_xao_unit_fn_names(al_cdr(Forms), _Th3);
                                false -> xa_xao_unit_fn_names(al_cdr(Forms), Acc)
                            end
                        end
                    end;
                false -> xa_xao_unit_fn_names(al_cdr(Forms), Acc)
            end
    end.

%% Check whether a form is a mangled `(def __xam_p<uid>_<name> ...)` prelude helper definition.
xa_xao_is_mangled_helper_p(F) ->
    Fn = case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        al_pairp(al_cdr(F)) andalso
        (string:lowercase(al_str(al_car(F))) =:= "def")) of
        true -> xa_def_hdr_name(al_nth(1, F));
        false -> nil
    end,
    case (not (Fn =:= nil orelse Fn =:= [])) of
        true ->
            xa_umac_xam_pre_p(al_str(Fn));
        false -> nil
    end.

%% Filter cross-unit prelude items for a specific unit, dropping its own non-mangled items and any shadowed aliases.
xa_xao_extract_other_prelude(Pitems, UidStr, UfnNames, Acc) ->
    case (Pitems =:= nil orelse Pitems =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Pitems),
            case ((is_list(It) andalso It =/= []) andalso
                al_truthy(xa_proper_list_p(It)) andalso
                is_atom(al_car(It))) of
                true ->
                    Tag = string:lowercase(al_str(al_car(It))),
                    case ((Tag =:= "xao-pre-item") andalso (xa_list_len(It) =:= 3)) of
                        true -> Form = al_nth(2, It),
                        case ((al_str(al_nth(1, It)) =:= UidStr) andalso al_null(xa_xao_is_mangled_helper_p(Form))) of
                            true -> xa_xao_extract_other_prelude(al_cdr(Pitems), UidStr, UfnNames, Acc);
                            false -> xa_xao_extract_other_prelude(al_cdr(Pitems), UidStr, UfnNames, al_cons(Form, Acc))
                        end;
                        false -> case ((Tag =:= "xao-pre-alias") andalso (xa_list_len(It) =:= 4)) of
                            true -> case ((al_str(al_nth(1, It)) =:= UidStr) orelse
                                (not al_null(xa_avl_get(string:lowercase(al_str(al_nth(2, It))), UfnNames)))) of
                                true -> xa_xao_extract_other_prelude(al_cdr(Pitems), UidStr, UfnNames, Acc);
                                false -> xa_xao_extract_other_prelude(al_cdr(Pitems), UidStr, UfnNames, al_cons(al_nth(3, It), Acc))
                            end;
                            false -> error("Malformed XAO macro prelude item")
                        end
                    end;
                false -> error("Malformed XAO macro prelude item")
            end
    end.

%% Decode only well-formed (name arity) headers before the macro pass uses them for field disambiguation.
xa_xao_read_pre_types(Entries, Acc) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> Acc;
        false -> case (not (is_list(Entries) andalso Entries =/= [])) of
            true -> error("Malformed XAO macro prelude type headers");
            false -> E = al_car(Entries),
            case ((is_list(E) andalso E =/= []) andalso
                is_list(al_car(E)) andalso
                al_pairp(al_cdr(E)) andalso
                al_null(al_cdr(al_cdr(E))) andalso
                is_number(al_nth(1, E)) andalso
                al_truthy(xa_fixnum_fits(al_nth(1, E))) andalso
                (al_nth(1, E) >= 0)) of
                true -> xa_xao_read_pre_types(al_cdr(Entries), xa_avl_put(string:lowercase(al_car(E)), al_nth(1, E), Acc));
                false -> error("Malformed XAO macro prelude type header")
            end
        end
    end.

%% Decode validated `(mname exps typs nullaries macs)` entries from `xao-pre-mods` back into `__xa_mod_meta` records.
xa_xao_read_pre_mods(Entries, Acc) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Entries) andalso Entries =/= [])) of
            true -> error("Malformed XAO macro prelude module headers");
            false -> M = al_cons('__xa_mod_meta', al_car(Entries)),
            case al_truthy(xa_mod_valid_meta_p(M)) of
                true -> xa_xao_read_pre_mods(al_cdr(Entries), al_cons(M, Acc));
                false -> error("Malformed XAO macro prelude module header")
            end
        end
    end.

%% Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude, checking per-wave and
%% post-wave trait collisions against all active macros and unqualified imports; returns `(forms mac-names imp-names)`.
% !caps: !jit
xa_xao_expand_unit_core(UnitForms, PreludeItems, UnitIdxStr) ->
    Uforms = xa_norm_vec_lits(UnitForms),
    Prelude = xa_norm_vec_lits(PreludeItems),
    _Chk1 = xa_check_no_internal_syms_only(Uforms),
    _Chk2 = xa_check_no_internal_syms_only(Prelude),
    HasTypes = ((is_list(Prelude) andalso Prelude =/= []) andalso
        al_pairp(al_car(Prelude)) andalso
        (al_car(al_car(Prelude)) =:= 'xao-pre-types')),
    _Thdr = case (al_truthy(HasTypes) andalso
        (not (al_pairp(al_cdr(al_car(Prelude))) andalso al_null(al_cdr(al_cdr(al_car(Prelude))))))) of
        true -> error("Malformed XAO macro prelude type headers");
        false -> true
    end,
    OuterTypes = case al_truthy(HasTypes) of
        true -> xa_xao_read_pre_types(al_nth(1, al_car(Prelude)), nil);
        false -> nil
    end,
    Pitems0 = case al_truthy(HasTypes) of
        true -> al_cdr(Prelude);
        false -> Prelude
    end,
    HasMods = ((is_list(Pitems0) andalso Pitems0 =/= []) andalso
        al_pairp(al_car(Pitems0)) andalso
        (al_car(al_car(Pitems0)) =:= 'xao-pre-mods')),
    _Mhdr = case (al_truthy(HasMods) andalso
        (not (al_pairp(al_cdr(al_car(Pitems0))) andalso al_null(al_cdr(al_cdr(al_car(Pitems0))))))) of
        true -> error("Malformed XAO macro prelude module headers");
        false -> true
    end,
    OuterMods = case al_truthy(HasMods) of
        true -> xa_xao_read_pre_mods(al_nth(1, al_car(Pitems0)), nil);
        false -> nil
    end,
    Pitems = case al_truthy(HasMods) of
        true -> al_cdr(Pitems0);
        false -> Pitems0
    end,
    _Chk3 = xa_umac_chk_no_xam_pre_only(Uforms),
    _Chk3b = xa_umac_chk_no_xam_defs(Uforms),
    _Chk3p = xa_umac_chk_no_xam_in(Pitems, true),
    _Nchk = xa_mod_chk_nested_modimp(Uforms),
    Hasm = xa_mod_has_forms_p(Uforms),
    OtherMods = case (al_truthy(Hasm) andalso (not (OuterMods =:= nil orelse OuterMods =:= []))) of
        true -> xa_xao_other_mod_metas(Uforms, OuterMods, nil);
        false -> nil
    end,
    SeedMods = case (OtherMods =:= nil orelse OtherMods =:= []) of
        true -> nil;
        false -> xa_mod_ifm_mods(OtherMods, nil)
    end,
    Mres = case al_truthy(Hasm) of
        true -> xa_expand_modules_with_mods_ext(Uforms, OuterTypes, SeedMods, nil, nil);
        false -> [Uforms]
    end,
    Umforms = al_car(Mres),
    TopUnqual = al_cdr(Mres),
    ImpNames = case (TopUnqual =:= nil orelse TopUnqual =:= []) of
        true -> nil;
        false -> xa_avl_keys_stk([TopUnqual], nil)
    end,
    Umchk = case al_truthy(Hasm) of
        true -> xa_mod_enforce_privs(Umforms);
        false -> Umforms
    end,
    UfnNames = xa_xao_unit_fn_names(Umchk, nil),
    OtherP = xa_xao_extract_other_prelude(Pitems, UnitIdxStr, UfnNames, nil),
    Pcol = xa_umac_collect_macros(OtherP, nil, nil),
    Pmset = al_car(Pcol),
    case (al_null(xa_umac_has_defmacro_p(Uforms)) andalso
        (Hasm =:= nil orelse Hasm =:= []) andalso
        al_null(xa_umac_mentions_any(Uforms, Pmset))) of
        true -> [Uforms, nil, nil, nil, nil];
        false ->
            _Clash0 = xa_umac_chk_fn_macro_clash(Umforms, xa_umac_top_macro_names(Umforms, nil)),
            StartId = (xa_umac_max_mg_loop([OtherP, Umforms], 0) + 1),
            Combined = xa_append_fast(OtherP, al_cons(['__xa_xao_unit_sep__'], Umforms)),
            Res = xa_umac_run_pass_core(Combined, StartId, 0, true, nil, xa_umac_total_fuel(), nil, nil, TopUnqual),
            case al_null(al_car(Res)) of
                true -> error(("Macro expansion error: " ++ al_cdr(Res)));
                false ->
                    Uout0 = xa_xao_after_sep(al_nth(0, al_cdr(Res))),
                    Hset = al_nth(1, al_cdr(Res)),
                    SeenUnit = al_nth(2, al_cdr(Res)),
                    MacNames = case (SeenUnit =:= nil orelse SeenUnit =:= []) of
                        true -> nil;
                        false -> xa_avl_keys_stk([SeenUnit], nil)
                    end,
                    Uout1 = case al_truthy(Hasm) of
                        true -> xa_mod_enforce_privs(xa_mh_strip(Uout0));
                        false -> Uout0
                    end,
                    _Chk4 = xa_check_no_internal_ops(Uout1),
                    [
                        xa_umac_prune_dead_helpers(Uout1, Hset),
                        MacNames,
                        ImpNames,
                        xa_umac_out_privmap(Hasm, Uout0),
                        case al_truthy(Hasm) of
                            true -> al_car(xa_mod_unit_iface(Uforms, OtherMods));
                            false -> nil
                        end
                    ]
            end
    end.

%% Add `"@t:<sym>"` tags for every symbol in `syms` that is not a unit-local helper or type, constructors named like a
%% special form, builtin type or local macro included, so slicing takes the full prelude whenever a sibling defines it.
%% A unit-local `type` alias declares no constructor, so its name still records `"@c:<sym>"` for a sibling constructor.
xa_xao_put_type_ext_syms(Syms, Hmap, Tmap, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Syms),
            Thit = xa_avl_get(Nm, Tmap),
            Tag = case (not al_null(xa_avl_get(Nm, Hmap))) of
                true -> nil;
                false -> case (Thit =:= nil orelse Thit =:= []) of
                    true -> ("@t:" ++ Nm);
                    false -> case al_truthy(xa_xao_alias_hit_p(Thit)) of
                        true -> ("@c:" ++ Nm);
                        false -> nil
                    end
                end
            end,
            xa_xao_put_type_ext_syms(
                al_cdr(Syms),
                Hmap,
                Tmap,
                case (Tag =:= nil orelse Tag =:= []) of
                    true -> Acc;
                    false -> xa_avl_put(Tag, true, Acc)
                end
            )
    end.

%% True when a unit-local `tmap` hit is a `type` alias (no generated constructor or predicate that could clash at link).
xa_xao_alias_hit_p(Hit) ->
    ((is_list(Hit) andalso Hit =/= []) andalso
        al_pairp(al_cdr(Hit)) andalso
        al_pairp(al_cdr(al_cdr(Hit))) andalso
        is_atom(al_car(al_cdr(al_cdr(Hit)))) andalso
        (string:lowercase(al_str(al_car(al_cdr(al_cdr(Hit))))) =:= "type")).

%% Collect `"@t:<sym>"` tags over every symbol in exported macro bodies for cross-unit ADT/type fallback matching.
xa_xao_collect_mac_type_ext_refs(Tmacs, Hmap, Tmap, Acc) ->
    case (Tmacs =:= nil orelse Tmacs =:= []) of
        true -> Acc;
        false ->
            AllS = xa_umac_all_syms_loop([al_cdr(al_cdr(al_cdr(al_cdr(al_car(Tmacs)))))], nil),
            xa_xao_collect_mac_type_ext_refs(
                al_cdr(Tmacs),
                Hmap,
                Tmap,
                xa_xao_put_type_ext_syms(AllS, Hmap, Tmap, Acc)
            )
    end.

%% Add `"@t:<ctor>"` and constructor-only `"@c:<ctor>"` tags for every ADT variant of a top-level `data` form.
xa_xao_add_data_type_tags(Vars, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            Vn = string:lowercase(al_str(case (is_list(V) andalso V =/= []) of
    true -> al_car(V);
    false -> V
end)),
            xa_xao_add_data_type_tags(
                al_cdr(Vars),
                xa_avl_put(("@c:" ++ Vn), true, xa_avl_put(("@t:" ++ Vn), true, Acc))
            )
    end.

%% Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude and prune dead helpers.
% !caps: !jit
xa_xao_expand_unit(UnitForms, PreludeItems, UnitIdxStr) ->
    al_nth(0, xa_xao_expand_unit_core(UnitForms, PreludeItems, UnitIdxStr)).

%% Concatenate a list or single AIR verification/lowering error into a semicolon-separated diagnostic string.
xa_air_drv_join_errs(Errs, Acc) ->
    case (Errs =:= nil orelse Errs =:= []) of
        true -> Acc;
        false -> case (is_list(Errs) andalso Errs =/= []) of
            true -> Hd = al_car(Errs),
            S = case is_list(Hd) of
                true -> Hd;
                false -> al_str(Hd)
            end,
            Nxt = case (Acc =:= "") of
                true -> S;
                false -> xa_cat3(Acc, "; ", S)
            end,
            xa_air_drv_join_errs(al_cdr(Errs), Nxt);
            false -> S_1 = case is_list(Errs) of
                true -> Errs;
                false -> al_str(Errs)
            end,
            case (Acc =:= "") of
                true -> S_1;
                false -> xa_cat3(Acc, "; ", S_1)
            end
        end
    end.

%% Pick a collision-free synthetic top-level init function name (`__air_top_init[_N]`) not present in `funs`.
xa_air_pick_top_fn(Funs, Idx) ->
    Cand = case (Idx =:= 0) of
        true -> "__air_top_init";
        false -> ("__air_top_init_" ++ al_str(Idx))
    end,
    case al_null(xa_sb_get(Cand, Funs)) of
        true -> Cand;
        false -> xa_air_pick_top_fn(Funs, al_wrap((Idx + 1)))
    end.

%% Pick a collision-free XAO top-level init name (`pfx`, then `pfx_N`) absent from both the module's own `funs`
%% and the external-label map, so a user def or import named like the synthetic `xa_top_<obj>` never aliases it.
xa_air_pick_top_fn_pfx(Funs, ExtMap, Pfx, Idx) ->
    Cand = case (Idx =:= 0) of
        true -> Pfx;
        false -> (Pfx ++ ("_" ++ al_str(Idx)))
    end,
    case (al_null(xa_sb_get(Cand, Funs)) andalso
        ((ExtMap =:= nil orelse ExtMap =:= []) orelse al_null(xa_sb_get(Cand, ExtMap)))) of
        true -> Cand;
        false -> xa_air_pick_top_fn_pfx(Funs, ExtMap, Pfx, al_wrap((Idx + 1)))
    end.

%% Build a map from function name to `(fn-label clo-label arity)` for AIR code generation.
xa_air_build_fn_lbl_map_loop(Names, Cmod, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Fhit = xa_sb_get(Fname, xa_cmod_xcmfuns(Cmod)),
            case (Fhit =:= nil orelse Fhit =:= []) of
                true -> xa_air_build_fn_lbl_map_loop(al_cdr(Names), Cmod, Acc);
                false ->
                    Frec = al_cdr(Fhit),
                    Fid = al_car(Frec),
                    Arity = al_nth(1, Frec),
                    Flbl = xa_fn_lbl_of(Fid, Fname, Cmod),
                    Clbl = xa_clo_lbl_of(Fid, Fname, Cmod),
                    xa_air_build_fn_lbl_map_loop(al_cdr(Names), Cmod, xa_sb_put(Fname, [Flbl, Clbl, Arity, Fid], Acc))
            end
    end.

%% Build the complete AIR function-label map, adding the synthetic top-level init function when top-level forms exist.
xa_air_build_fn_lbl_map(Cmod, TopFn) ->
    M0 = xa_air_build_fn_lbl_map_loop(xa_cmod_xcmfunord(Cmod), Cmod, #{}),
    case al_null(xa_cmod_xcmtops(Cmod)) of
        true -> M0;
        false -> xa_sb_put(TopFn, [("xfn_" ++ TopFn), ("xclo_" ++ TopFn), 0, nil], M0)
    end.

%% Gives every scanned definition missing from a function-label map (the Wave-T15 record guard predicates
%% `__xa_recg_*` the scan synthesizes, the dual-entry workers) a global label, so a parallel fused chunk never
%% mistakes one for a chunk-local lifted lambda that callers in other chunks cannot reach. An error scan is ignored.
xa_air_add_scan_def_lbls(Sr, LblMap) ->
    case al_truthy(xa_air_err_p(Sr)) of
        true -> LblMap;
        false -> xa_air_add_def_lbls_loop(al_nth(1, al_cdr(Sr)), al_nth(0, al_cdr(Sr)), LblMap)
    end.

%% Worker of `xa-air-add-scan-def-lbls` over scanned `(name params ...)` definitions (signatures `sigs`): `xfn_<name>` /
%% `xclo_<name>`, but a dual-entry worker of an owner with function id `f` gets the lambda pair `xfn_lam_<f>` /
%% `xclo_lam_f<f>_<f>`, whose closure record (xa-air-emit-lam-clos-loop) gives backtraces and `-g` symbols the owner's
%% name wherever the chunks place it.
xa_air_add_def_lbls_loop(Defs, Sigs, M) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> M;
        false -> case al_truthy(xa_sb_has_p(al_nth(0, al_car(Defs)), M)) of
            true -> xa_air_add_def_lbls_loop(al_cdr(Defs), Sigs, M);
            false -> N = al_nth(0, al_car(Defs)),
            O = case is_list(N) of
                true -> xa_air_lam_owner(N);
                false -> nil
            end,
            Oe = case (is_list(O) andalso (xa_air_l_dual_target(xa_sb_get_val(O, Sigs)) =:= N)) of
                true -> xa_sb_get_val(O, M);
                false -> nil
            end,
            F = case (is_list(Oe) andalso Oe =/= []) of
                true -> xa_air_l_nth_or_nil(Oe, 3);
                false -> nil
            end,
            K = case is_number(F) of
                true -> al_str(F);
                false -> nil
            end,
            xa_air_add_def_lbls_loop(
                al_cdr(Defs),
                Sigs,
                xa_sb_put(
                    N,
                    [
                        case (K =:= nil orelse K =:= []) of
                            true -> ("xfn_" ++ N);
                            false -> ("xfn_lam_" ++ K)
                        end,
                        case (K =:= nil orelse K =:= []) of
                            true -> ("xclo_" ++ N);
                            false -> xa_cat4("xclo_lam_f", K, "_", K)
                        end,
                        xa_list_len(al_nth(1, al_car(Defs))),
                        nil
                    ],
                    M
                )
            )
        end
    end.

%% Index AIR module data items by label into `(kind payload)` entries for backend data lowering.
xa_air_build_data_map_loop(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            Lbl = al_nth(0, It),
            Kind = al_nth(1, It),
            Payload = al_nth(2, It),
            xa_air_build_data_map_loop(al_cdr(Items), xa_sb_put(Lbl, [Kind, Payload], Acc))
    end.

%% Identify the six additional public stdlib result/lookup helpers retained when referenced in AIR builds.
xa_air_extra_pub_std_p(Nm) ->
    ((Nm =:= "map-get-or") orelse
        (Nm =:= "get-or") orelse
        (Nm =:= "vec-get-or") orelse
        (Nm =:= "pvec-get-or") orelse
        (Nm =:= "list-head-or") orelse
        (Nm =:= "try-parse-lisp")).

%% Identify embedded stdlib (`xa-std-*`, private `xa-pvec-*` locals or library entry points, or public stdlib)
%% functions vs user-defined roots.
xa_air_embedded_std_fn_p(Nm, Locals) ->
    N = al_len(Nm),
    case ((N >= 7) andalso (al_sub(Nm, 0, 7) =:= "xa-std-")) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (N >= 8) of
                true ->
                    case (al_sub(Nm, 0, 8) =:= "xa-pvec-") of true -> xa_sb_get_val(Nm, Locals); false -> nil end;
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_std_twin_name_p(Nm) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_pub_std_name_p(Nm) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_air_extra_pub_std_p(Nm)
                            end
                    end
            end
    end.

%% Collect non-stdlib user function names as reachability roots for AIR dead-function shaking.
xa_air_collect_user_roots(Names, Locals, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            xa_air_collect_user_roots(
                al_cdr(Names),
                Locals,
                case al_truthy(xa_air_embedded_std_fn_p(Nm, Locals)) of
                    true -> Acc;
                    false -> al_cons(Nm, Acc)
                end
            )
    end.

%% Set bit flags indicating which runtime-to-stdlib hooks (`parse-lisp`, `format-program`, `map-keys`, `eval`/`xa-jit-*`, `pvec`) a
%% symbol needs; 64 marks a direct reference to an embedded stdlib function (`xa-std-*`), which needs the stdlib embedded.
xa_air_hook_mask_sym(Sn0, Mask) ->
    Sn = xa_bi_name(Sn0),
    case (Sn =:= "parse-lisp") of
        true -> (Mask bor 1);
        false -> case (Sn =:= "format-program") of
            true -> (Mask bor 2);
            false -> case (Sn =:= "map-keys") of
                true -> (Mask bor 4);
                false -> case ((Sn =:= "eval") orelse ((al_len(Sn) >= 7) andalso (al_sub(Sn, 0, 7) =:= "xa-jit-"))) of
                    true -> (Mask bor 16);
                    false -> case ((Sn =:= "try-parse-lisp") orelse (Sn =:= "xa-std-parse-lisp-try")) of
                        true -> (Mask bor 33);
                        false -> case al_truthy(xa_std_twin_name_p(Sn)) of
                            true -> (Mask bor 32);
                            false -> case (al_truthy(xa_pub_std_name_p(Sn)) orelse
                                al_truthy(xa_air_extra_pub_std_p(Sn)) orelse
                                (Sn =:= "unquote-splicing")) of
                                true -> (Mask bor 32);
                                false -> case ((al_len(Sn) >= 7) andalso (al_sub(Sn, 0, 7) =:= "xa-std-")) of
                                    true -> (Mask bor 64);
                                    false -> Mask
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Walk expanded forms (including raw `#(...)` vector literals) until all requested hooks are found, caching each symbol's name-only bits in `memo`.
xa_air_hook_mask_walk(X, Stk, Mask, Want, Memo) ->
    case ((Mask band Want) =:= Want) of
        true -> Mask;
        false -> case (is_list(X) andalso X =/= []) of
            true -> xa_air_hook_mask_walk(al_car(X), al_cons(al_cdr(X), Stk), Mask, Want, Memo);
            false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                true -> xa_air_hook_mask_walk(xa_qq_vec_to_list(X, (al_len(X) - 1), nil), Stk, Mask, Want, Memo);
                false -> Hit = case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                    true -> maps:get(X, Memo, nil);
                    false -> 0
                end,
                Bits = case (Hit =:= nil orelse Hit =:= []) of
                    true -> xa_air_hook_mask_sym(al_str(X), 0);
                    false -> Hit
                end,
                case (Stk =:= nil orelse Stk =:= []) of
                    true -> (Mask bor Bits);
                    false ->
                        xa_air_hook_mask_walk(
                            al_car(Stk),
                            al_cdr(Stk),
                            (Mask bor Bits),
                            Want,
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> al_put(Memo, X, Bits);
                                false -> Memo
                            end
                        )
                end
            end
        end
    end.

%% Scan just the hooks this backend can use; explicit stdlib definitions make the scan unnecessary.
xa_air_needed_hook_mask(Forms, NoStdHooksP, HasUserStd) ->
    case al_truthy(HasUserStd) of
        true -> 0;
        false ->
            xa_air_hook_mask_walk(
                Forms,
                nil,
                0,
                case al_truthy(NoStdHooksP) of
                    true -> 96;
                    false -> 117
                end,
                #{}
            )
    end.

%% Walks forms (including raw `#(...)` vectors before normalization) for a reference to `apply`, the only head
%% whose variadic lowering can emit a runtime proper-list guard; quasiquoted vector templates evaluate unquoted
%% elements, so raw vectors are searched too.
xa_air_has_apply_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (E =:= apply) of
                true -> true;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xa_air_has_apply_loop([al_car(E) | al_cons(al_cdr(E), Rem)]);
                    false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                        true -> xa_air_has_apply_loop(al_cons(xa_qq_vec_to_list(E, (al_len(E) - 1), nil), Rem));
                        false -> xa_air_has_apply_loop(Rem)
                    end
                end
            end
    end.

%% True when a program can make the variadic lowering emit its runtime proper-list guard, which calls the
%% embedded `xa-std-proper-list-p`: that happens only for an `apply` whose callee is a `&rest` function or
%% lambda, so a program carrying both a `&rest` marker and an `apply` has to keep the prelude alive.
xa_air_rest_apply_plp_p(Forms) ->
    case al_truthy(xa_rstl_has_rest_loop([Forms])) of
        true ->
            xa_air_has_apply_loop([Forms]);
        false -> nil
    end.

%% Derive the minimal list of embedded stdlib root functions to keep alive during AIR tree-shaking.
xa_air_std_roots(NoStdHooksP, Mask, Tfn) ->
    R0 = case ((not (Tfn =:= nil orelse Tfn =:= [])) andalso (al_len(Tfn) > 0)) of
        true -> ["xa-std-json-str"];
        false -> nil
    end,
    R1 = case ((NoStdHooksP =:= nil orelse NoStdHooksP =:= []) andalso
        ((not ((Mask band 4) =:= 0)) orelse (not ((Mask band 16) =:= 0)))) of
        true -> al_cons("xa-std-sort-keys", R0);
        false -> R0
    end,
    R2 = case (NoStdHooksP =:= nil orelse NoStdHooksP =:= []) of
        true -> al_cons("xa-std-format-program", R1);
        false -> R1
    end,
    R3 = case ((NoStdHooksP =:= nil orelse NoStdHooksP =:= []) andalso
        ((not ((Mask band 1) =:= 0)) orelse (not ((Mask band 16) =:= 0)))) of
        true -> al_cons("xa-std-parse-lisp", R2);
        false -> R2
    end,
    R4 = case (NoStdHooksP =:= nil orelse NoStdHooksP =:= []) of
        true -> ["xa-std-f64-parse" | al_cons("xa-std-format-sexp", R3)];
        false -> R3
    end,
    case (not ((Mask band 32) =:= 0)) of
        true -> ["pvec-empty" | ["pvecp" | ["pvec-len" | ["pvec-ref" | ["pvec-set" | ["pvec-push" | ["map-get-or" | ["get-or" | ["vec-get-or" | ["pvec-get-or" | ["list-head-or" | al_cons("try-parse-lisp", R4)]]]]]]]]]]];
        false -> R4
    end.

%% Seed and visit public roots, stopping when every definition is already proven reachable.
xa_air_shake_all_loop(Work, Funs, Vis, Remaining) ->
    case (al_len(Vis) =:= Remaining) of
        true -> nil;
        false -> case (Work =:= nil orelse Work =:= []) of
            true -> Vis;
            false -> Frec = xa_sb_get_val(al_car(Work), Funs),
            Res = xa_ref_scan_loop(al_nth(3, Frec), Funs, Vis, al_cdr(Work)),
            xa_air_shake_all_loop(al_cdr(Res), Funs, al_car(Res), Remaining)
        end
    end.

%% Use a saturated reachable set to retain the original function order without walking every public body.
%% Delegates reachability scanning to the symbol-cached `!map` BFS helper `xa-air-shake-seed2-u`.
xa_air_shake_all_std(Mod) ->
    Funs = xa_cmod_xcmfuns(Mod),
    case (Funs =:= nil orelse Funs =:= []) of
        true -> Mod;
        false ->
            Names = xa_cmod_xcmfunord(Mod),
            Pubs = xa_append_fast(
                xa_shake_collect_pub(Names, xa_cmod_xcmlocals(Mod), nil),
                xa_trm_impl_roots(Names, nil)
            ),
            Stds = [
                "xa-std-parse-lisp",
                "xa-std-format-sexp",
                "xa-std-format-program",
                "xa-std-sort-keys",
                "xa-std-f64-parse"
            ],
            Tfn = xa_cmod_trace_fn(Mod),
            Roots = case ((not (Tfn =:= nil orelse Tfn =:= [])) andalso (al_len(Tfn) > 0)) of
                true -> al_cons("xa-std-json-str", Stds);
                false -> Stds
            end,
            Vis = xa_air_shake_seed2_u(Roots, Pubs, xa_cmod_xcmtops(Mod), Funs, #{}, nil, al_len(Funs)),
            case (Vis =:= nil orelse Vis =:= []) of
                true -> Mod;
                false ->
                    Kept = xa_shake_filter_ord(Names, Vis, nil),
                    V = al_cdr(al_cdr(al_cdr(Mod))),
                    xa_cmod_with_v(Mod, al_put(V, 1, Kept))
            end
    end.

%% Root user exports and implicit trait dispatch, but not compiler-injected stdlib helpers merely because
%% their definitions are public. A user override of a public stdlib name remains a normal export.
xa_air_shake_pub_roots(Names, Locals, St, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            LocalP = xa_sb_get_val(Nm, Locals),
            Keep = case xa_trm_impl_fn_p(Nm) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (LocalP =:= nil orelse LocalP =:= []) of
                        true ->
                            case (not al_truthy(xa_air_embedded_std_fn_p(Nm, Locals))) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_truthy(xa_pub_std_name_p(Nm)) of
                                        true ->
                                            xa_sb_get_val((" ?user_std:" ++ Nm), St);
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end
            end,
            xa_air_shake_pub_roots(
                al_cdr(Names),
                Locals,
                St,
                case al_truthy(Keep) of
                    true -> al_cons(Nm, Acc);
                    false -> Acc
                end
            )
    end.

%% Tree-shake a scanned module for AIR compilation, retaining user roots (or explicit exports) plus required
%% stdlib hook roots, and every lowered Wave-T9C impl method the unit defines.
xa_air_shake_mod(Mod, Force, StdRoots, KeepAllStdP) ->
    Mod1 = xa_trm_keep_impls(Mod),
    case al_truthy(KeepAllStdP) of
        true ->
            case (al_truthy(Force) andalso
                al_null(xa_cmod_xcmexports(Mod1)) andalso
                (not al_null(xa_cmod_xcmfuns(Mod1)))) of
                true -> xa_air_shake_all_std(Mod1);
                false -> xa_shake_mod_opts(Mod1, Force, true)
            end;
        false ->
            Exps = xa_cmod_xcmexports(Mod1),
            case ((Exps =:= nil orelse Exps =:= []) andalso (Force =:= nil orelse Force =:= [])) of
                true -> xa_air_shake_finish_u(
                    Mod1,
                    xa_air_collect_user_roots(xa_cmod_xcmfunord(Mod1), xa_cmod_xcmlocals(Mod1), nil),
                    StdRoots
                );
                false -> case (Exps =:= nil orelse Exps =:= []) of
                    true -> Tt = xa_cmod_typtbl(Mod1),
                    St = case (Tt =:= nil orelse Tt =:= []) of
                        true -> nil;
                        false -> al_car(al_cdr(Tt))
                    end,
                    Pubs = xa_air_shake_pub_roots(xa_cmod_xcmfunord(Mod1), xa_cmod_xcmlocals(Mod1), St, nil),
                    xa_air_shake_finish_u(Mod1, Pubs, StdRoots);
                    false -> xa_air_shake_finish_u(Mod1, Exps, StdRoots)
                end
            end
    end.

%% Collect, in source order, user functions missing from the retained subsequence. A user override of a
%% prelude name is still user code and must go through the same dead-definition checking.
xa_air_dropped_user_fns(Names, Kept, Locals, St, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((is_list(Kept) andalso Kept =/= []) andalso (al_car(Names) =:= al_car(Kept))) of
            true -> xa_air_dropped_user_fns(al_cdr(Names), al_cdr(Kept), Locals, St, Acc);
            false -> case (al_truthy(xa_air_embedded_std_fn_p(al_car(Names), Locals)) andalso
                (not al_truthy(xa_sb_get_val((" ?user_std:" ++ al_car(Names)), St)))) of
                true -> xa_air_dropped_user_fns(al_cdr(Names), Kept, Locals, St, Acc);
                false -> xa_air_dropped_user_fns(al_cdr(Names), Kept, Locals, St, al_cons(al_car(Names), Acc))
            end
        end
    end.

%% Check user defs the reachability shake dropped (`-O1` name/arity checks, static types, `--strict-types`) like
%% `--no-shake` and `--jit-aln`; an explicit `(export ...)` list drops unexported defs in every mode, so it is skipped.
%% The type pass also covers every function the dropped defs reach (in source order), so their callees' inferred
%% results and body-proven bottom slots (`" ?bot:<fn>"`) match the whole-module pass: without them `(Ok "x")` left
%% its error slot `any`, which no effect-annotated function type admits.
% !caps: !try
xa_air_check_dropped_user_fns(Mod1u, Mod1s) ->
    Names = xa_cmod_xcmfunord(Mod1u),
    Kept = xa_cmod_xcmfunord(Mod1s),
    case ((Names =:= Kept) orelse (not al_null(xa_cmod_xcmexports(Mod1u)))) of
        true -> true;
        false ->
            Tt = xa_cmod_typtbl(Mod1u),
            St = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            Dead = xa_air_dropped_user_fns(Names, Kept, xa_cmod_xcmlocals(Mod1u), St, nil),
            case (Dead =:= nil orelse Dead =:= []) of
                true -> true;
                false ->
                    Funs = xa_cmod_xcmfuns(Mod1u),
                    _Pre = xa_o2_pre_check_defuns_with(Dead, Funs, xa_cmod_xcmglobs(Mod1u), nil, #{}),
                    Seed = xa_shake_seed_names(Dead, Funs, nil, nil),
                    Reach = xa_shake_filter_ord(Names, xa_shake_bfs_loop(al_cdr(Seed), Funs, al_car(Seed)), nil),
                    V = al_cdr(al_cdr(al_cdr(Mod1u))),
                    Rmod = xa_cmod_with_v(Mod1u, al_put(al_put(V, 1, Reach), 4, nil)),
                    R = al_try(fun() -> xa_infer_types_mod_chk_subset(Rmod, Dead) end),
                    case ((al_at(R, 0) =:= ok) andalso (not al_null(al_at(R, 1)))) of
                        true -> true;
                        false ->
                            _Ty = xa_infer_types_mod_opts(Rmod, true, nil),
                            true
                    end
            end
    end.

%% Typecheck mode from process argv: `nil`, `t` (`--no-typecheck`) or `'strict` (`--strict-types`), rejecting both.
% !caps: (!io !try)
xa_air_cli_tc_mode() ->
    NoTc = xa_cli_no_typecheck_p(),
    StrictTc = xa_cli_strict_types_p(),
    case (al_truthy(NoTc) andalso al_truthy(StrictTc)) of
        true -> error("CLI error: --strict-types cannot be combined with --no-typecheck");
        false -> case al_truthy(NoTc) of
            true -> true;
            false -> case al_truthy(StrictTc) of
                true -> strict;
                false -> nil
            end
        end
    end.

%% Run the shared frontend (macro expand, conditional stdlib embed, scan, uniqueness/caps, shake, `-O2` precheck/transforms, types) for AIR.
% !caps: (!jit !io !try)
xa_air_prep_cmod_opts(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, NoStdHooksP) ->
    xa_xao_cmod_fp_contract(
        xa_air_prep_cmod_tc(
            Forms,
            CapsStr,
            Shk,
            Prof,
            Pure,
            O2,
            Contracts,
            TraceFn,
            NoStdHooksP,
            xa_air_cli_tc_mode(),
            nil
        )
    ).

%% `xa-air-prep-cmod-opts` with an explicit typecheck mode (`nil`, `t` for `--no-typecheck`, or `'strict` for `--strict-types`)
%% instead of reading process argv (so it needs no `!io`), and a non-nil `pre-p` for pre-macro-expanded forms: `t`, or
%% the module privacy map their expansion enforced (`xa-expand-user-macros-try`).
% !caps: (!jit !try)
xa_air_prep_cmod_tc(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, NoStdHooksP, TcMode, PreP) ->
    xa_air_prep_cmod_core(
        Forms,
        CapsStr,
        Shk,
        Prof,
        Pure,
        O2,
        Contracts,
        TraceFn,
        NoStdHooksP,
        TcMode,
        PreP,
        nil,
        nil
    ).

%% AIR frontend preparation shared by every x86-64 / AArch64 build; `allow-stash` admits the host actor stash ops
%% (`__xa_recv_stash_take` / `__xa_recv_stash_put`) for the trusted `tools/xa_eval_ext.aln` evaluator build only;
%% `mt-opts` (xa-mt-opts-mk, or nil for a stock static ELF64) selects a multi-target object build.
% !caps: (!jit !try)
xa_air_prep_cmod_core(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, NoStdHooksP, TcMode, PreP, AllowStash, MtOpts) ->
    Hd = xa_air_prep_cmod_head(
        Forms,
        CapsStr,
        Shk,
        Prof,
        Pure,
        O2,
        Contracts,
        TraceFn,
        NoStdHooksP,
        TcMode,
        PreP,
        AllowStash,
        MtOpts
    ),
    xa_air_prep_cmod_canon_tail(al_at(Hd, 0), al_at(Hd, 1), O2).

%% Canonical frontend after `xa-air-prep-cmod-head`: the `-O2` declared-type precheck, then `-O2` precheck/transforms and
%% the final type pass with every check inline, in sequential order. Besides `xa-air-prep-cmod-core`, it is the fallback
%% that gives `xa-compile-air-m4b-elf-full-prof` its canonical errors.
% !caps: (!jit !try)
xa_air_prep_cmod_canon_tail(Mod1c, Mres0, O2) ->
    Prety = case al_truthy(O2) of
        true -> xa_o2_precheck_types_with(Mod1c, Mres0);
        false -> nil
    end,
    al_car(xa_air_prep_cmod_tail(Mod1c, Mres0, O2, (not (Prety =:= nil orelse Prety =:= [])), nil)).

%% Frontend through the caps check (plus the `-O2` `mres` table), returning `#(mod1c mres0)` for `xa-air-prep-cmod-tail`;
%% the declared-type `-O2` precheck sits between the two halves so a caller may run it later. A non-nil `mt-opts` records
%% the object target (FFI validation, target capability denials) and roots export-c / ffi-callback functions like
%% `xa-air-prep-cmod-mt`.
% !caps: (!jit !try)
xa_air_prep_cmod_head(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, NoStdHooksP, TcMode, PreP, AllowStash, MtOpts) ->
    Cspec = xa_parse_caps_spec(CapsStr),
    Tfn = case (is_list(TraceFn) andalso (al_len(TraceFn) > 0)) of
        true -> TraceFn;
        false -> nil
    end,
    Cflags0 = case (al_truthy(Contracts) orelse
        (not (Cspec =:= nil orelse Cspec =:= [])) orelse
        (not (Tfn =:= nil orelse Tfn =:= []))) of
        true -> [Contracts, Cspec, nil, Tfn];
        false -> nil
    end,
    StrictTc = (TcMode =:= strict),
    NoTc = ((not al_truthy(StrictTc)) andalso (not (TcMode =:= nil orelse TcMode =:= []))),
    Cflags = xa_cflags_with_mt(xa_cflags_with_tc(Cflags0, NoTc, StrictTc), MtOpts),
    Upm = case al_truthy(PreP) of
        true ->
            al_cons(xa_nt_desugar_forms(Forms), case (PreP =:= true) of
    true -> nil;
    false -> PreP
end);
        false -> xa_expand_user_macros_pm(Forms, AllowStash, nil)
    end,
    Uforms = al_car(Upm),
    HasUserStd = (not al_null(xa_prep_user_std_defs(Uforms, nil))),
    Hmask = xa_air_needed_hook_mask(Uforms, NoStdHooksP, HasUserStd),
    NeedsPlp = xa_air_rest_apply_plp_p(Uforms),
    NeedEmbed = case (NoStdHooksP =:= nil orelse NoStdHooksP =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case HasUserStd of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case NeedsPlp of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            ((not (Tfn =:= nil orelse Tfn =:= [])) orelse (not ((Hmask band 96) =:= 0)))
                    end
            end
    end,
    Pforms = xa_mod_localize_gen_privs(xa_prep_forms_opts(Uforms, NeedEmbed, AllowStash), al_cdr(Upm)),
    StdRoots0 = xa_air_std_roots(
        NoStdHooksP,
        case (al_truthy(Shk) andalso al_truthy(NoStdHooksP)) of
            true -> 0;
            false -> Hmask
        end,
        Tfn
    ),
    StdRoots = case al_truthy(NeedsPlp) of
        true -> al_cons("xa-std-proper-list-p", StdRoots0);
        false -> StdRoots0
    end,
    Mod0a = xa_cmod_new(),
    Xcmo2 = case (al_truthy(O2) orelse (not (Cflags =:= nil orelse Cflags =:= []))) of
        true -> [O2, nil, nil, Cflags];
        false -> nil
    end,
    Mod0 = xa_cmod_upd(
        Mod0a,
        ':prof',
        Prof,
        ':pure',
        case al_truthy(Pure) of
            true -> true;
            false -> true
        end,
        ':o2',
        Xcmo2
    ),
    Mod1r = xa_scan_top_loop_pre(Pforms, Mod0),
    Mod1 = xa_rstl_lower_cmod(Mod1r),
    Mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(Mod1, (Shk =:= nil orelse Shk =:= []))),
    Mod1s = xa_air_shake_mod(Mod1u, Shk, xa_air_mt_std_roots(MtOpts, Mod1, StdRoots), HasUserStd),
    _Dead = xa_air_check_dropped_user_fns(Mod1u, Mod1s),
    Mod1c = xa_check_caps_mod(
        case ((Shk =:= nil orelse Shk =:= []) orelse al_null(xa_cmod_caps(Mod1s))) of
            true -> Mod1s;
            false -> xa_check_fn_caps_mod(Mod1s, true)
        end
    ),
    Mres0 = case al_truthy(O2) of
        true -> xa_o2_mres_build(xa_cmod_xcmfunord(Mod1c), xa_cmod_xcmfuns(Mod1c), nil);
        false -> nil
    end,
    al_vec([Mod1c, Mres0]).

%% Shake roots for a multi-target object frontend: export-c and ffi-callback functions (plus the CLI entry points for
%% non-library objects), as in `xa-air-prep-cmod-mt`; a stock build (nil mt-opts) keeps std-roots.
xa_air_mt_std_roots(MtOpts, Mod, StdRoots) ->
    case (MtOpts =:= nil orelse MtOpts =:= []) of
        true -> StdRoots;
        false ->
            Ffi = xa_cmod_ffi(Mod),
            Exps = case (is_list(Ffi) andalso Ffi =/= []) of
                true -> al_cdr(Ffi);
                false -> nil
            end,
            ExpRoots = xa_obj_export_fn_names(Exps, nil),
            CbRoots = xa_obj_cb_fn_names(xa_ffi_collect_callbacks(Mod), nil),
            EntRoots = case al_null(al_nth(2, MtOpts)) of
                true -> ["xa-cli-main", "main"];
                false -> nil
            end,
            xa_append_fast(EntRoots, xa_append_fast(CbRoots, xa_append_fast(ExpRoots, StdRoots)))
    end.

%% Frontend after the `-O2` declared-type precheck (`pre-done` tells whether it ran or is deferred): `-O2` precheck and
%% transforms, then the final type pass; returns `(module . deferred-check)`, where `defer-gtyp` hands back the
%% final pass's generic checker (see `xa-infer-types-mod-core`). A deferred check has not run yet when the annotation
%% strip and later steps here raise, so only a caller that falls back to the canonical order may defer.
% !caps: (!jit !try)
xa_air_prep_cmod_tail(Mod1c, Mres0, O2, PreDone, DeferGtyp) ->
    Tr = xa_nte_stage(Mod1c, Mres0, O2, PreDone, DeferGtyp),
    al_cons(xa_trace_cache_retcounts(al_car(Tr)), al_cdr(Tr)).

%% Standard AIR frontend preparation wrapper with stdlib hooks enabled.
% !caps: (!jit !io !try)
xa_air_prep_cmod(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn) ->
    xa_air_prep_cmod_opts(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, nil).

%% Fused per-function AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over a module's functions.
xa_air_opt_hl_fns_loop(Fns, DataKinds, KdCtx, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_hl_fns_loop(
                al_cdr(Fns),
                DataKinds,
                KdCtx,
                al_cons(xa_air_opt_l_fn_pre(
                    xa_air_opt_kd_apply_one(
                        xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(al_car(Fns), DataKinds), DataKinds),
                        KdCtx
                    )
                ), Acc)
            )
    end.

%% Worker inner loop running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L pre-opt on one LPT bucket.
% local
xa_air_opt_hl_par_loop(Items, Dk, KdCtx, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            It = al_car(Items),
            Nfn = xa_air_opt_l_fn_pre(xa_air_opt_kd_apply_one(xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(al_cdr(It), Dk), Dk), KdCtx)),
            xa_air_opt_hl_par_loop(al_cdr(Items), Dk, KdCtx, al_cons(al_cons(al_car(It), Nfn), Acc))
    end.

%% Parallel worker running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over one LPT bucket.
xa_air_opt_hl_par_chunk(Task) ->
    Sh = al_cdr(Task),
    xa_air_opt_hl_par_loop(al_car(Task), al_car(Sh), al_cdr(Sh), nil).

%% Build contiguous order-preserving chunks of functions paired with shared payload `shared` for `pmap-vec`.
xa_air_opt_hl_split_loop(Fns, K, Nworkers, Q, R, Shared, Acc) ->
    case (K >= Nworkers) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ck = al_wrap((Q + case (K < R) of
    true -> 1;
    false -> 0
end)),
            Pr = xa_take_drop(Fns, Ck, nil),
            xa_air_opt_hl_split_loop(
                al_cdr(Pr),
                al_wrap((K + 1)),
                Nworkers,
                Q,
                R,
                Shared,
                al_cons(al_cons(al_car(Pr), Shared), Acc)
            )
    end.

%% Flatten ordered chunk result lists back into module function order.
xa_air_opt_hl_merge_loop(ResVec, Idx, N, AccRev) ->
    case (Idx >= N) of
        true -> lists:reverse(AccRev);
        false -> xa_air_opt_hl_merge_loop(ResVec, al_wrap((Idx + 1)), N, xa_rev_prepend(al_at(ResVec, Idx), AccRev))
    end.

%% True when function `fn` carries an attribute or worker name incompatible with Proven-Writable Fast Twin wrapping
%% (`raw-f64-v2`/`raw-mv` non-legacy ABIs, W13-C `wproof-body` twins, `no-tc`/`isr`/`noguard`/`abi-entry`, or profiling).
xa_air_ptw_forbid_attr_p(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    Fname = xa_air_fn_name(Fn),
    case xa_air_v_has_attr_p(Attrs, "raw-f64-v2") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_v_has_attr_p(Attrs, "raw-mv") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_v_has_attr_p(Attrs, "wproof-body") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_air_v_has_attr_p(Attrs, "no-tc") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xa_air_v_has_attr_p(Attrs, "isr") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xa_air_v_has_attr_p(Attrs, "noguard") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xa_air_v_has_attr_p(Attrs, "abi-entry") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case xa_air_v_has_attr_p(Attrs, "prof") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case xa_air_v_has_attr_p(Attrs, "prof-id") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case xa_air_v_has_attr_p(Attrs, "prof-fid") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case xa_air_v_has_attr_p(Attrs, "trace") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            xa_air_wproof_worker_sym_p(Fname)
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

%% Mask PTW-incompatible functions with a temporary `ffi-export` attribute before `xa-air-ptw-mod-pass`, returning
%% `(masked-fns . orig-map)` so name collision tables and callee pruning stay exact.
% local
xa_air_ptw_mask_fns(Fns, Acc, Origs) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(lists:reverse(Acc), Origs);
        false ->
            Fn = al_car(Fns),
            Attrs = xa_air_fn_attrs(Fn),
            case (al_truthy(xa_air_ptw_forbid_attr_p(Fn)) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "ffi-export")))) of
                true ->
                    Mfn = xa_air_mk_fn(
                        xa_air_fn_name(Fn),
                        xa_air_fn_params(Fn),
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        xa_air_fn_blocks(Fn),
                        xa_air_fn_valtbl(Fn),
                        xa_air_fn_valord(Fn),
                        xa_air_fn_blkidx(Fn),
                        al_cons("ffi-export", Attrs)
                    ),
                    xa_air_ptw_mask_fns(al_cdr(Fns), al_cons(Mfn, Acc), al_put(Origs, xa_air_fn_name(Fn), Fn));
                false -> xa_air_ptw_mask_fns(al_cdr(Fns), al_cons(Fn, Acc), Origs)
            end
    end.

%% Restore the original untouched function records for every function masked by `xa-air-ptw-mask-fns`.
% local
xa_air_ptw_unmask_fns(Fns, Origs, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Orig = maps:get(xa_air_fn_name(Fn), Origs, nil),
            xa_air_ptw_unmask_fns(
                al_cdr(Fns),
                Origs,
                al_cons(case (Orig =:= nil orelse Orig =:= []) of
                    true -> Fn;
                    false -> Orig
                end, Acc)
            )
    end.

%% Guarded entry to `xa-air-ptw-mod-pass` that keeps non-legacy ABI (`raw-f64-v2`/`raw-mv`), W13-C `wproof-body`
%% twins, and TC-free/instrumented functions untouched so synthesized `ptw_go` tailcalls never violate ABI or wproof rules.
xa_air_ptw_mod_pass_safe(Fns, ModData) ->
    Mr = xa_air_ptw_mask_fns(Fns, nil, #{}),
    Origs = al_cdr(Mr),
    case (al_len(Origs) =:= 0) of
        true -> xa_air_ptw_mod_pass(Fns, ModData);
        false -> xa_air_ptw_unmask_fns(xa_air_ptw_mod_pass(al_car(Mr), ModData), Origs, nil)
    end.

%% Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions with configurable LPT parallel thresholds.
% -spec xa_air_opt_hl_fns_opts(any(), any(), any(), integer(), integer()) -> any().
xa_air_opt_hl_fns_opts(Fns0, DataKinds0, ModData, MinN, MinW) ->
    Wcr = xa_air_wproof_certify_fns_opt(Fns0, DataKinds0),
    Fns = al_car(Wcr),
    DataKinds = al_cdr(Wcr),
    KdCtx = xa_air_opt_kd_collect_seeds(Fns, ModData),
    Tg = xa_air_opt_par_tag_all(Fns, 0, nil, 0),
    N = al_nth(1, Tg),
    Tw = al_nth(2, Tg),
    Pre = case ((N < MinN) orelse (Tw < MinW)) of
        true -> xa_air_opt_hl_fns_loop(Fns, DataKinds, KdCtx, nil);
        false ->
            Buckets = xa_air_opt_par_lpt_buckets(al_nth(0, Tg), xa_air_choose_nchunks(N, nil)),
            Tasks = xa_air_opt_par_mk_tasks(Buckets, al_cons(DataKinds, KdCtx), nil),
            M = xa_air_opt_par_merge_res(pmap_vec(fun xa_air_opt_hl_par_chunk/1, Tasks)),
            xa_air_opt_par_strip_idx(al_cdr(M), nil)
    end,
    xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(Pre, ModData), ModData).

%% Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions, using LPT `pmap-vec` for >= 24 functions and >= 200 inst weight;
%% the module-wide W13-C certifier and closed-world `mod-local` seed scan run first, before any split.
xa_air_opt_hl_fns(Fns0, DataKinds0, ModData) ->
    xa_air_opt_hl_fns_opts(Fns0, DataKinds0, ModData, 24, 200).

%% Run AIR-H optimization, H-to-L lowering, and AIR-L optimization (skipping opt passes when `fast-p` is set).
%% The optimizing path fuses the per-function passes and runs the interprocedural effect fixpoint once on the
%% final AIR-L functions: the intermediate H/H2L fixpoints only rewrite function effect masks, which no pass
%% before the final fixpoint reads and which the fixpoint recomputes from instructions alone.
xa_air_opt_compile_hmod_opts(FastP, Hmod, NoInlineP) ->
    case al_truthy(FastP) of
        true -> Hlr = xa_air_h2l_mod(Hmod),
        case al_truthy(xa_air_err_p(Hlr)) of
            true -> error(al_cdr(Hlr));
            false -> al_cdr(Hlr)
        end;
        false -> case (not ((is_list(Hmod) andalso Hmod =/= []) andalso (al_car(Hmod) =:= 'air-mod'))) of
            true -> error("xa-air-opt-h-mod: expected air-mod record");
            false -> Hmod1 = case al_truthy(NoInlineP) of
                true -> Hmod;
                false -> xa_air_opt_h_inline_mod(Hmod)
            end,
            DataKinds = xa_air_h2l_build_data_kinds(xa_air_mod_data(Hmod1), #{}),
            PrivP = xa_air_v_has_attr_p(xa_air_mod_attrs(Hmod1), "privileged"),
            Lfns = xa_air_l_fix_effects_opts(
                xa_air_opt_hl_fns(xa_air_mod_funcs(Hmod1), DataKinds, xa_air_mod_data(Hmod1)),
                PrivP
            ),
            xa_air_mk_mod(xa_air_mod_name(Hmod1), xa_air_mod_data(Hmod1), Lfns, xa_air_mod_attrs(Hmod1))
        end
    end.

%% Optimize and lower an AIR-H module to AIR-L with inlining enabled.
xa_air_opt_compile_hmod(FastP, Hmod) ->
    xa_air_opt_compile_hmod_opts(FastP, Hmod, nil).

%% Optimize, verify AIR-H, lower H-to-L, optimize AIR-L, and verify AIR-L (enforcing verifier checks for sandbox/caps builds).
xa_air_opt_verify_hmod_opts(Sb, Hmod, NoInlineP) ->
    Hor = case al_truthy(Sb) of
        true -> xa_air_ok(Hmod);
        false -> xa_air_opt_h_mod_opts(Hmod, NoInlineP)
    end,
    case al_truthy(xa_air_err_p(Hor)) of
        true -> error(al_cdr(Hor));
        false ->
            Hmod1 = al_cdr(Hor),
            Vr1 = xa_air_verify_mod(Hmod1),
            case al_null(al_car(Vr1)) of
                true -> error(xa_air_drv_join_errs(al_nth(1, Vr1), ""));
                false ->
                    Hlr = xa_air_h2l_mod(Hmod1),
                    case al_truthy(xa_air_err_p(Hlr)) of
                        true -> error(al_cdr(Hlr));
                        false ->
                            Lor = case al_truthy(Sb) of
                                true -> Hlr;
                                false -> xa_air_opt_l_mod(al_cdr(Hlr))
                            end,
                            case al_truthy(xa_air_err_p(Lor)) of
                                true -> error(al_cdr(Lor));
                                false ->
                                    Lmod = al_cdr(Lor),
                                    Vr2 = xa_air_verify_mod(Lmod),
                                    case al_null(al_car(Vr2)) of
                                        true -> error(xa_air_drv_join_errs(al_nth(1, Vr2), ""));
                                        false -> Lmod
                                    end
                            end
                    end
            end
    end.

%% Optimize, lower, and verify an AIR-H module with inlining enabled.
xa_air_opt_verify_hmod(Sb, Hmod) ->
    xa_air_opt_verify_hmod_opts(Sb, Hmod, nil).

%% Find the last index `<= i` in `s` whose byte equals `ch`, returning `-1` if absent.
xa_str_last_byte(S, Ch, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= Ch) of
            true -> I;
            false -> xa_str_last_byte(S, Ch, (I - 1))
        end
    end.

%% True when every byte of `s` from `i` to `n - 1` is an ASCII decimal digit (`0`..`9`).
xa_str_digits_from_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            C = al_at(S, I),
            ((C >= 48) andalso (C =< 57))
        end) of
            true -> xa_str_digits_from_p(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Strip any trailing `__sroa_env<digits>` suffix(es) from `fname`, returning the base name.
xa_air_strip_sroa_env(Fname) ->
    N = al_len(Fname),
    Us = xa_str_last_byte(Fname, 95, al_wrap((N - 1))),
    P = al_wrap((Us - 6)),
    case ((P > 0) andalso
        (al_wrap((Us + 4)) < N) andalso
        al_truthy(string_eq_at(Fname, P, "__sroa_env")) andalso
        al_truthy(xa_str_digits_from_p(Fname, al_wrap((Us + 4)), N))) of
        true -> xa_air_strip_sroa_env(al_sub(Fname, 0, P));
        false -> Fname
    end.

%% Extract the enclosing owner function name from a lifted-lambda symbol `__air_lam_<owner>_<id>`, or `nil`.
xa_air_lam_owner(Fname) ->
    Base = xa_air_strip_sroa_env(Fname),
    N = al_len(Base),
    case ((N > 10) andalso (al_sub(Base, 0, 10) =:= "__air_lam_")) of
        true ->
            Us = xa_str_last_byte(Base, 95, al_wrap((N - 1))),
            case (Us > 10) of
                true -> al_sub(Base, 10, Us);
                false -> nil
            end;
        false -> nil
    end.

%% Return the integer function id for `name` in `fn-lbl-map` when it is a user function, else `nil`.
xa_air_lbl_user_fid(Name, FnLblMap) ->
    Hit = case ((Name =:= nil orelse Name =:= []) orelse (FnLblMap =:= nil orelse FnLblMap =:= [])) of
        true -> nil;
        false -> xa_sb_get(Name, FnLblMap)
    end,
    case ((not (Hit =:= nil orelse Hit =:= [])) andalso al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Hit)))))) of
        true -> al_nth(3, al_cdr(Hit));
        false -> nil
    end.

%% Extract the originating source function name from an AIR function's `(ipa-owner ...)` attribute or lifted-lambda
%% name, skipping `xa-air-lam-owner` stripping whenever the name is a user function in `funs`.
xa_air_fn_bt_owner(Afn, Funs) ->
    Fname = xa_air_fn_name(Afn),
    A = xa_air_v_get_attr(xa_air_fn_attrs(Afn), "ipa-owner"),
    Io = case ((is_list(A) andalso A =/= []) andalso is_list(al_cdr(A))) of
        true -> al_cdr(A);
        false -> nil
    end,
    case is_list(Io) of
        true -> case ((not (Funs =:= nil orelse Funs =:= [])) andalso (not al_null(xa_sb_get(Io, Funs)))) of
            true -> Io;
            false ->
                Lo = xa_air_lam_owner(Io),
                case is_list(Lo) of
                    true -> Lo;
                    false -> Io
                end
        end;
        false -> case ((not (Funs =:= nil orelse Funs =:= [])) andalso (not al_null(xa_sb_get(Fname, Funs)))) of
            true -> nil;
            false -> xa_air_lam_owner(Fname)
        end
    end.

%% Assign `(xfn_lam_*, xclo_lam_*, arity)` entries in `fn-lbl-map` for lambda functions lifted by AIR lowering.
xa_air_reg_lifted_lams_pfx_loop(Funcs, FnLblMap, Objpfx, Idx) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> FnLblMap;
        false ->
            Afn = al_car(Funcs),
            Fname = xa_air_fn_name(Afn),
            case al_null(xa_sb_get(Fname, FnLblMap)) of
                true ->
                    A = xa_air_v_get_attr(xa_air_fn_attrs(Afn), "ipa-owner"),
                    Io = case ((is_list(A) andalso A =/= []) andalso is_list(al_cdr(A))) of
                        true -> al_cdr(A);
                        false -> nil
                    end,
                    Ofid0 = case is_list(Io) of
                        true -> xa_air_lbl_user_fid(Io, FnLblMap);
                        false -> nil
                    end,
                    Owner = case (not (Ofid0 =:= nil orelse Ofid0 =:= [])) of
                        true -> Io;
                        false -> case is_list(Io) of
                            true -> xa_air_lam_owner(Io);
                            false -> xa_air_lam_owner(Fname)
                        end
                    end,
                    Ofid = case (not (Ofid0 =:= nil orelse Ofid0 =:= [])) of
                        true -> Ofid0;
                        false -> xa_air_lbl_user_fid(Owner, FnLblMap)
                    end,
                    Flbl = xa_cat3(Objpfx, "xfn_lam_", al_str(Idx)),
                    Clbl = case (Ofid =:= nil orelse Ofid =:= []) of
                        true -> xa_cat3(Objpfx, "xclo_lam_t_", al_str(Idx));
                        false -> xa_cat4(Objpfx, "xclo_lam_f", al_str(Ofid), ("_" ++ al_str(Idx)))
                    end,
                    Arity = xa_list_len(xa_air_fn_params(Afn)),
                    xa_air_reg_lifted_lams_pfx_loop(
                        al_cdr(Funcs),
                        xa_sb_put(Fname, [Flbl, Clbl, Arity], FnLblMap),
                        Objpfx,
                        (Idx + 1)
                    );
                false -> xa_air_reg_lifted_lams_pfx_loop(al_cdr(Funcs), FnLblMap, Objpfx, Idx)
            end
    end.

%% Register lifted AIR lambda labels with an empty object prefix.
xa_air_reg_lifted_lams_loop(Funcs, FnLblMap, Idx) ->
    xa_air_reg_lifted_lams_pfx_loop(Funcs, FnLblMap, "", Idx).

%% Emit static closure records (`xclo_lam_*`) in `.data` for lifted AIR lambda functions, and for the functions of
%% `funs` given a global lambda pair (the dual-entry workers of xa-air-add-def-lbls-loop).
xa_air_emit_lam_clos_loop(Funcs, FnLblMap, TopFn, Funs, Dacc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Dacc;
        false ->
            Afn = al_car(Funcs),
            Fname = xa_air_fn_name(Afn),
            case ((al_null(xa_sb_get(Fname, Funs)) orelse
                    al_truthy(xa_air_lam_pair_p(xa_sb_get_val(Fname, FnLblMap)))) andalso
                (not (Fname =:= TopFn))) of
                true ->
                    Hit = xa_sb_get(Fname, FnLblMap),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xa_air_emit_lam_clos_loop(al_cdr(Funcs), FnLblMap, TopFn, Funs, Dacc);
                        false ->
                            Spec = al_cdr(Hit),
                            Flbl = al_nth(0, Spec),
                            Clbl = al_nth(1, Spec),
                            Arity = al_nth(2, Spec),
                            xa_air_emit_lam_clos_loop(
                                al_cdr(Funcs),
                                FnLblMap,
                                TopFn,
                                Funs,
                                xa_rt_data_bclo(Clbl, Flbl, Arity, Dacc)
                            )
                    end;
                false -> xa_air_emit_lam_clos_loop(al_cdr(Funcs), FnLblMap, TopFn, Funs, Dacc)
            end
    end.

%% True when label entry `e` (`(fn-label clo-label arity ...)`) carries an unprefixed lambda closure label.
xa_air_lam_pair_p(E) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case al_pairp(al_cdr(E)) of
                true ->
                    case is_list(al_nth(1, E)) of
                        true ->
                            case (al_len(al_nth(1, E)) > 10) of
                                true ->
                                    string_eq_at(al_nth(1, E), 0, "xclo_lam_f");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Append static closure records for all lifted AIR lambdas onto `cmod`'s data section.
xa_air_emit_lam_clos(Funcs, FnLblMap, TopFn, Cmod) ->
    Dacc = xa_air_emit_lam_clos_loop(Funcs, FnLblMap, TopFn, xa_cmod_xcmfuns(Cmod), xa_cmod_xcmdata(Cmod)),
    xa_cmod_upd(Cmod, ':data', Dacc).

%% Attach a `("prof-fid" fid)` attribute to an AIR function so the x86-64 AIR backend emits `--profile` counters.
xa_air_attach_prof_fid_one(Afn, Funs, TopFn) ->
    Fname = xa_air_fn_name(Afn),
    Fhit = case (Fname =:= TopFn) of
        true -> nil;
        false -> xa_sb_get(Fname, Funs)
    end,
    case (Fhit =:= nil orelse Fhit =:= []) of
        true -> Afn;
        false ->
            xa_air_mk_fn(
                xa_air_fn_name(Afn),
                xa_air_fn_params(Afn),
                xa_air_fn_rets(Afn),
                xa_air_fn_effects(Afn),
                xa_air_fn_caps(Afn),
                xa_air_fn_blocks(Afn),
                xa_air_fn_valtbl(Afn),
                xa_air_fn_valord(Afn),
                xa_air_fn_blkidx(Afn),
                al_cons(["prof-fid", al_car(al_cdr(Fhit))], xa_air_fn_attrs(Afn))
            )
    end.

%% Attach profiling function IDs across a list of AIR functions.
xa_air_attach_prof_fids_loop(Funcs, Funs, TopFn, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_attach_prof_fids_loop(
                al_cdr(Funcs),
                Funs,
                TopFn,
                al_cons(xa_air_attach_prof_fid_one(al_car(Funcs), Funs, TopFn), Acc)
            )
    end.

%% Pre-intern AIR module strings, symbols, bignums and quoted vectors (one quote per `vec` label) before workers fork.
xa_air_preintern_data_loop(Items, Mod) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Mod;
        false ->
            It = al_car(Items),
            Kind = al_nth(1, It),
            Payload = al_nth(2, It),
            case ((Kind =:= "string") orelse ((Kind =:= "bytes") andalso is_list(Payload))) of
                true -> case (al_len(Payload) > 0) of
                    true -> xa_air_preintern_data_loop(al_cdr(Items), al_cdr(xa_cmod_intern_str(Payload, Mod)));
                    false -> xa_air_preintern_data_loop(al_cdr(Items), Mod)
                end;
                false -> case (Kind =:= "symbol") of
                    true -> Low = string:lowercase(al_str(Payload)),
                    case (Low =:= "t") of
                        true -> xa_air_preintern_data_loop(al_cdr(Items), Mod);
                        false -> xa_air_preintern_data_loop(al_cdr(Items), al_cdr(xa_cmod_intern_sym(Low, Mod)))
                    end;
                    false -> case (Kind =:= "bigint") of
                        true -> Dec = case is_list(Payload) of
                            true -> Payload;
                            false -> al_str(Payload)
                        end,
                        xa_air_preintern_data_loop(al_cdr(Items), al_cdr(xa_cmod_intern_big(Dec, Mod)));
                        false -> xa_air_preintern_data_loop(al_cdr(Items), xa_cmod_prereg_quote_item(It, Mod))
                    end
                end
            end
    end.

%% Compile forms through the AIR frontend, verify AIR-H, and print the textual AIR-H module (`--emit-air`).
% !caps: (!jit !io !try)
xa_emit_air_text(Forms, CapsStr, Shk, O2) ->
    Cmod = xa_air_prep_cmod_opts(Forms, CapsStr, Shk, nil, true, O2, nil, nil, true),
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod), 0),
    Lr = xa_air_l_lower_mod_cmod_opts(Cmod, TopFn, ["module", true, nil]),
    case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false ->
            Hmod = al_cdr(Lr),
            Vr = xa_air_verify_mod(Hmod),
            case al_null(al_car(Vr)) of
                true -> error(xa_air_drv_join_errs(al_nth(1, Vr), ""));
                false -> xa_air_print_mod(Hmod)
            end
    end.

%% Compile forms through AIR-H, H-to-L lowering, optimization, and verification, printing textual AIR-L (`--emit-air-l`).
% !caps: (!jit !io !try)
xa_emit_air_l_text(Forms, CapsStr, Shk, O2) ->
    Cmod = xa_air_prep_cmod_opts(Forms, CapsStr, Shk, nil, true, O2, nil, nil, true),
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod), 0),
    Lr = xa_air_l_lower_mod_cmod_opts(Cmod, TopFn, ["module", true, nil]),
    case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false ->
            Lmod = xa_air_opt_verify_hmod(xa_cmod_sandbox_p(Cmod), al_cdr(Lr)),
            xa_air_print_mod(Lmod)
    end.

%% Parse textual AIR-H, verify it, lower to AIR-L, verify AIR-L, and print the resulting AIR-L text.
xa_air_h2l_text(Src) ->
    Pr = xa_air_parse_str(Src),
    case al_null(al_car(Pr)) of
        true -> error(al_cdr(Pr));
        false ->
            Hmod = al_cdr(Pr),
            Vr1 = xa_air_verify_mod(Hmod),
            case al_null(al_car(Vr1)) of
                true -> error(xa_air_drv_join_errs(al_nth(1, Vr1), ""));
                false ->
                    Lr = xa_air_h2l_mod(Hmod),
                    case al_truthy(xa_air_err_p(Lr)) of
                        true -> error(al_cdr(Lr));
                        false ->
                            Lmod = al_cdr(Lr),
                            Vr2 = xa_air_verify_mod(Lmod),
                            case al_null(al_car(Vr2)) of
                                true -> error(xa_air_drv_join_errs(al_nth(1, Vr2), ""));
                                false -> xa_air_print_mod(Lmod)
                            end
                    end
            end
    end.

%% Convenience wrapper lowering raw Alien source text directly to textual AIR-H.
xa_air_lower_src_h_text(Src) ->
    R = xa_air_lower_to_text("src_mod", Src),
    case al_truthy(xa_air_err_p(R)) of
        true -> error(al_cdr(R));
        false -> al_cdr(R)
    end.

%% Convenience wrapper lowering raw Alien source text directly to textual AIR-L.
xa_air_lower_src_l_text(Src) ->
    R = xa_air_lower_to_l_text("src_mod", Src),
    case al_truthy(xa_air_err_p(R)) of
        true -> error(al_cdr(R));
        false -> al_cdr(R)
    end.

%% Walk newly prepended cmod .data entries (from cur down to stop-tail) and extract each emitted `xjtbl_*`
%% jump table as `(jtbl-lbl slot0 slot1 ...)` preserving every slot in `.data` emission order (including duplicates)
%% so `alien-ir-verify` derives exact table span from the slot manifest length.
xa_dump_air_mir_extract_jtbls(Cur, StopTail, Tgts, Tseen, Acc) ->
    case ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= StopTail)) of
        true -> Acc;
        false ->
            It = al_car(Cur),
            Op = case ((is_list(It) andalso It =/= []) andalso is_number(al_car(It))) of
                true -> al_car(It);
                false -> -1
            end,
            case ((Op =:= 47) andalso al_pairp(al_cdr(It)) andalso is_list(al_nth(1, It))) of
                true -> Tgt = al_nth(1, It),
                xa_dump_air_mir_extract_jtbls(al_cdr(Cur), StopTail, al_cons(Tgt, Tgts), Tseen, Acc);
                false -> case ((Op =:= 0) andalso
                    al_pairp(al_cdr(It)) andalso
                    is_list(al_nth(1, It)) andalso
                    al_truthy(begin
                        S = al_nth(1, It),
                        ((al_len(S) >= 6) andalso (al_sub(S, 0, 6) =:= "xjtbl_"))
                    end)) of
                    true -> xa_dump_air_mir_extract_jtbls(
                        al_cdr(Cur),
                        StopTail,
                        nil,
                        #{},
                        al_cons(al_cons(al_nth(1, It), Tgts), Acc)
                    );
                    false -> xa_dump_air_mir_extract_jtbls(al_cdr(Cur), StopTail, nil, #{}, Acc)
                end
            end
    end.

%% Serialize a list of escaped string labels as space-separated S-expression elements, closing with `)`.
xa_dump_air_mir_jtbl_strs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_join_rev(al_cons(")", Acc));
        false -> xa_dump_air_mir_jtbl_strs(al_cdr(Xs), [xa_ir_sexp_esc(al_car(Xs)) | al_cons(" ", Acc)])
    end.

%% Serialize extracted jump-table entries `((jtbl-lbl tgt ...) ...)` for one MIR function entry.
xa_dump_air_mir_jtbls_sexp_loop(Jtbls, Acc) ->
    case (Jtbls =:= nil orelse Jtbls =:= []) of
        true -> xa_join_rev(al_cons(")", Acc));
        false ->
            Jt = al_car(Jtbls),
            Item = xa_cat3("(", xa_ir_sexp_esc(al_car(Jt)), xa_dump_air_mir_jtbl_strs(al_cdr(Jt), nil)),
            xa_dump_air_mir_jtbls_sexp_loop(
                al_cdr(Jtbls),
                al_cons(Item, case al_null(al_cdr(Acc)) of
                    true -> Acc;
                    false -> al_cons(" ", Acc)
                end)
            )
    end.

%% Serialize a function's emitted jump-table target lists (`nil` when none) for `(xa-air-mir-dump ...)`.
xa_dump_air_mir_jtbls_sexp(Jtbls) ->
    case (Jtbls =:= nil orelse Jtbls =:= []) of
        true -> "nil";
        false -> xa_dump_air_mir_jtbls_sexp_loop(Jtbls, ["("])
    end.

%% Dump AIR-H, AIR-L, and AIR-lowered x86-64 MIR for external machine verification (alien-ir-verify --file).
%% Format:
%%   (xa-air-mir-dump <mode-str> <air-h-mod> <air-l-mod> ((<fn-lbl> <n-gc-slots> <tot-bytes> <noguard-p> <insts> <jtbls>) ...))
xa_dump_air_mir_fns_loop(Funcs, FnLblMap, DataMap, Cmod, Facts, Ipra, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> xa_join_rev(al_cons(")", Acc));
        false ->
            Afn = al_car(Funcs),
            OldData = xa_cmod_xcmdata(Cmod),
            Res = case (Facts =:= nil orelse Facts =:= []) of
                true -> xa_be_x64_compile_fn_opts(Afn, FnLblMap, DataMap, Cmod, nil, true);
                false ->
                    xa_be_x64_compile_fn_with_facts_ipra(
                        Afn,
                        FnLblMap,
                        DataMap,
                        Cmod,
                        nil,
                        true,
                        al_nth(0, Facts),
                        al_nth(1, Facts),
                        al_nth(2, Facts),
                        al_nth(3, Facts),
                        case (Ipra =:= nil orelse Ipra =:= []) of
                            true -> nil;
                            false -> al_at(Ipra, 1)
                        end
                    )
            end,
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList = al_nth(0, Payload),
                    NewCmod = al_nth(1, Payload),
                    Meta = al_nth(2, Payload),
                    NGcSlots = al_nth(1, Meta),
                    TotBytes = al_nth(2, Meta),
                    NoguardP = xa_air_v_has_attr_p(xa_air_fn_attrs(Afn), "noguard"),
                    Opt = xa_peephole_for_mod(xa_be_x64_ipra_align(Ipra, Afn, IrList), NewCmod),
                    Ninsts = xa_norm_insts(Opt),
                    Flbl = xa_be_x64_fn_lbl(xa_air_fn_name(Afn), FnLblMap),
                    Jtbls = xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(NewCmod), OldData, nil, #{}, nil),
                    Entry = xa_cat5(
                        xa_cat5("(", xa_ir_sexp_esc(Flbl), " ", al_str(NGcSlots), " "),
                        al_str(TotBytes),
                        case al_truthy(NoguardP) of
                            true -> " t\n";
                            false -> " nil\n"
                        end,
                        xa_ir_sexp_list(Ninsts),
                        xa_cat4(
                            " ",
                            xa_dump_air_mir_jtbls_sexp(Jtbls),
                            xa_be_x64_tier2_dump_ev_data(Afn, Ninsts, xa_cmod_xcmdata(NewCmod)),
                            ")\n"
                        )
                    ),
                    xa_dump_air_mir_fns_loop(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        NewCmod,
                        Facts,
                        xa_be_x64_ipra_record(Ipra, Afn, IrList),
                        al_cons(Entry, Acc)
                    )
            end
    end.

%% Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, returning chunk strings for streaming output.
% !caps: (!jit !io !try)
xa_dump_air_mir_sexp_chunks(Forms, M4bP, O2) ->
    Cmod0 = case al_truthy(M4bP) of
        true -> xa_air_prep_cmod_opts(Forms, "all", true, nil, true, O2, nil, nil, true);
        false -> xa_air_prep_cmod(Forms, "all", nil, nil, true, O2, nil, nil)
    end,
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["module", true, nil]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    ModData = xa_air_mod_data(Hmod),
    DataMap = xa_air_build_data_map_loop(ModData, #{}),
    Lmod0 = xa_air_opt_compile_hmod(nil, Hmod),
    Lfuncs0 = xa_air_mod_funcs(Lmod0),
    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs0, FnLblMap0, 0),
    Cmod0b = xa_air_emit_lam_clos(Lfuncs0, FnLblMap, TopFn, Cmod0),
    Lmod = case (al_truthy(M4bP) andalso
        al_null(xa_cmod_sandbox_p(Cmod0b)) andalso
        (not al_truthy(xa_air_m4b_mod_uses_jit_p(Lmod0, xa_air_rt_collect_bclo_refs(Lmod0, Cmod0b))))) of
        true -> xa_air_opt_no_sb2_mod(Lmod0);
        false -> Lmod0
    end,
    Lfuncs = xa_air_mod_funcs(Lmod),
    Sh = xa_air_print_mod(Hmod),
    Sl = xa_air_print_mod(Lmod),
    ProductionP = case al_truthy(M4bP) of true -> O2; false -> nil end,
    Target = xa_air_ra_target_x64(),
    Nhr = case al_truthy(ProductionP) of
        true -> xa_be_x64_mk_nhr_ctx(Lfuncs, Target);
        false -> nil
    end,
    Facts = case al_truthy(ProductionP) of
        true -> [Target, xa_be_x64_compute_sv_lbls(Lfuncs, FnLblMap), xa_be_x64_compute_nogc_fns(Lfuncs), Nhr];
        false -> nil
    end,
    Smir = xa_dump_air_mir_fns_loop(
        Lfuncs,
        FnLblMap,
        DataMap,
        Cmod0b,
        Facts,
        case al_truthy(ProductionP) of
            true -> xa_be_x64_ipra_init(Lfuncs, Nhr);
            false -> nil
        end,
        ["(\n"]
    ),
    ModeStr = case al_truthy(M4bP) of
        true -> case al_truthy(O2) of
            true -> "\"air-m4b-o2\"";
            false -> "\"air-m4b\""
        end;
        false -> case al_truthy(O2) of
            true -> "\"air-o2\"";
            false -> "\"air\""
        end
    end,
    [
        xa_cat5("(", xa_be_x64_mir_dump_root(), " ", ModeStr, "\n"),
        Sh,
        "\n",
        Sl,
        "\n",
        Smir,
        xa_be_x64_mir_dump_rt_air(Lmod),
        ")\n"
    ].

%% Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, serializing into one S-expression string.
% !caps: (!jit !io !try)
xa_dump_air_mir_sexp_core(Forms, M4bP, O2) ->
    Cs = xa_dump_air_mir_sexp_chunks(Forms, M4bP, O2),
    xa_cat5(
        xa_cat3(al_nth(0, Cs), al_nth(1, Cs), al_nth(2, Cs)),
        al_nth(3, Cs),
        al_nth(4, Cs),
        al_nth(5, Cs),
        (al_nth(6, Cs) ++ al_nth(7, Cs))
    ).

%% Dump default `-O1` AIR-H/AIR-L/MIR verification S-expressions to `out-path` (used by `alien-ir-verify`).
% !caps: (!fs-rw !jit !io !try)
xa_dump_air_mir_to(Forms, OutPath) ->
    xa_dump_air_a64_write(OutPath, xa_dump_air_mir_sexp_chunks(Forms, nil, nil)).

%% Dump `-O2` AIR-H/AIR-L/MIR verification S-expressions to `out-path` for independent `-O2` auditing.
% !caps: (!fs-rw !jit !io !try)
xa_dump_air_mir_o2_to(Forms, OutPath) ->
    xa_dump_air_a64_write(OutPath, xa_dump_air_mir_sexp_chunks(Forms, nil, true)).

%% Dump M4b-enabled AIR-H/AIR-L/MIR verification S-expressions to `out-path` for M4b backend checks.
% !caps: (!fs-rw !jit !io !try)
xa_dump_air_m4b_mir_to(Forms, OutPath) ->
    xa_dump_air_a64_write(OutPath, xa_dump_air_mir_sexp_chunks(Forms, true, nil)).

%% Dump the shaken M4b -O2 path for independent production AIR/MIR checks.
% !caps: (!fs-rw !jit !io !try)
xa_dump_air_m4b_mir_o2_to(Forms, OutPath) ->
    xa_dump_air_a64_write(OutPath, xa_dump_air_mir_sexp_chunks(Forms, true, true)).

%% Format one symbolic AArch64 MIR instruction tuple as a single-line S-expression.
xa_dump_air_a64_inst(Ins) ->
    Op = al_car(Ins),
    Args = al_cdr(Ins),
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_cat3("(", al_str(Op), ")\n");
        false -> xa_ir_sexp_args_loop(Args, [al_str(Op) | ["("]])
    end.

%% Serialize a list of symbolic AArch64 MIR instructions into an S-expression list body.
xa_dump_air_a64_insts_loop(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> xa_join_rev(al_cons(")", Acc));
        false -> xa_dump_air_a64_insts_loop(al_cdr(Insts), al_cons(xa_dump_air_a64_inst(al_car(Insts)), Acc))
    end.

%% Serialize a symbolic AArch64 MIR instruction sequence as a parenthesized S-expression list.
xa_dump_air_a64_insts(Insts) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> "()";
        false -> xa_dump_air_a64_insts_loop(Insts, ["(\n"])
    end.

%% Compile each AIR-L function to symbolic AArch64 MIR (with module no-heap-regs facts `nhr`, nil to disable) and
%% serialize `(fn-lbl n-gc tot-bytes noguard insts jtbls)`.
xa_dump_air_a64_fns_loop(Funcs, FnLblMap, DataMap, Cmod, Target, SvM, Nhr, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> xa_join_rev(al_cons(")", Acc));
        false ->
            Afn = al_car(Funcs),
            OldData = xa_cmod_xcmdata(Cmod),
            Res = xa_be_a64_compile_fn_with_tgt_sv_nhr(Afn, FnLblMap, DataMap, Cmod, nil, true, Target, SvM, Nhr),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList = al_nth(0, Payload),
                    NewCmod = al_nth(1, Payload),
                    Meta = al_nth(2, Payload),
                    NGcSlots = al_nth(1, Meta),
                    TotBytes = al_nth(2, Meta),
                    NoguardP = xa_air_v_has_attr_p(xa_air_fn_attrs(Afn), "noguard"),
                    Flbl = xa_be_a64_fn_lbl(xa_air_fn_name(Afn), FnLblMap),
                    Jtbls = xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(NewCmod), OldData, nil, #{}, nil),
                    Entry = xa_cat5(
                        xa_cat5("(", xa_ir_sexp_esc(Flbl), " ", al_str(NGcSlots), " "),
                        al_str(TotBytes),
                        case al_truthy(NoguardP) of
                            true -> " t\n";
                            false -> " nil\n"
                        end,
                        xa_dump_air_a64_insts(IrList),
                        xa_cat4(
                            " ",
                            xa_dump_air_mir_jtbls_sexp(Jtbls),
                            xa_be_a64_mir_dump_ev_data(Afn, IrList, xa_cmod_xcmdata(NewCmod)),
                            ")\n"
                        )
                    ),
                    xa_dump_air_a64_fns_loop(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        NewCmod,
                        Target,
                        SvM,
                        Nhr,
                        al_cons(Entry, Acc)
                    )
            end
    end.

%% Evidence-bound variant of xa-dump-air-a64-fns-loop for a `-v2` dump with AIR-L: each function is compiled with
%% xa-be-a64-compile-fn-ev, so its entry carries the `csp-v1` binding to the compiled AIR-L function; returns
%% `(entry-texts-reversed . compiled-fns)`, the compiled functions in order for the dump's AIR-L section.
xa_dump_air_a64_fns_ev_loop(Funcs, FnLblMap, DataMap, Cmod, Target, SvM, Nhr, Acc, Fns) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(Acc, lists:reverse(Fns));
        false ->
            Afn = al_car(Funcs),
            OldData = xa_cmod_xcmdata(Cmod),
            Res = xa_be_a64_compile_fn_ev(Afn, FnLblMap, DataMap, Cmod, Target, SvM, Nhr),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList = al_nth(0, Payload),
                    NewCmod = al_nth(1, Payload),
                    Flbl = xa_be_a64_fn_lbl(xa_air_fn_name(Afn), FnLblMap),
                    Jtbls = xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(NewCmod), OldData, nil, #{}, nil),
                    Entry = xa_cat5(
                        xa_cat5("(", xa_ir_sexp_esc(Flbl), " ", al_str(al_nth(1, al_nth(2, Payload))), " "),
                        al_str(al_nth(2, al_nth(2, Payload))),
                        case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Afn), "noguard")) of
                            true -> " t\n";
                            false -> " nil\n"
                        end,
                        xa_dump_air_a64_insts(IrList),
                        xa_cat4(" ", xa_dump_air_mir_jtbls_sexp(Jtbls), al_nth(3, Payload), ")\n")
                    ),
                    xa_dump_air_a64_fns_ev_loop(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        NewCmod,
                        Target,
                        SvM,
                        Nhr,
                        al_cons(Entry, Acc),
                        al_cons(al_nth(4, Payload), Fns)
                    )
            end
    end.

%% Lower and optimize a module through AIR-H, AIR-L, and AArch64 MIR, serializing all three stages into one
%% `(xa-air-a64-mir-dump-v2 <mode> <air-h> <air-l> <mir-fns>)` S-expression for `alien-ir-verify`, returned as its text
%% chunks in order (a large module's dump exceeds the single-string limit; xa-dump-air-a64-write writes the chunks).
% !caps: (!jit !io !try)
xa_dump_air_a64_mir_sexp_core(Forms, O2) ->
    Cmod0 = xa_air_prep_cmod_opts(Forms, "all", true, nil, true, O2, nil, nil, true),
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["module", true, nil]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    ModData = xa_air_mod_data(Hmod),
    DataMap = xa_air_build_data_map_loop(ModData, #{}),
    Lmod = xa_air_opt_compile_hmod(nil, Hmod),
    Lfuncs = xa_air_mod_funcs(Lmod),
    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs, FnLblMap0, 0),
    Cmod0b = xa_air_emit_lam_clos(Lfuncs, FnLblMap, TopFn, Cmod0),
    SvM = xa_be_a64_compute_sv_lbls(Lfuncs, FnLblMap),
    Sh = xa_air_print_mod(Hmod),
    Er = xa_dump_air_a64_fns_ev_loop(
        Lfuncs,
        FnLblMap,
        DataMap,
        Cmod0b,
        xa_air_ra_target_a64(),
        SvM,
        xa_be_a64_user_nhr_fns(Lfuncs, Cmod0b),
        nil,
        nil
    ),
    Sl = xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(Lmod), xa_air_mod_data(Lmod), al_cdr(Er), xa_air_mod_attrs(Lmod))),
    ModeStr = case al_truthy(O2) of
        true -> "\"a64-o2\"";
        false -> "\"a64\""
    end,
    [xa_cat5("(", xa_be_a64_mir_dump_root(), " ", ModeStr, "\n") | [Sh | ["\n" | [Sl | al_cons("\n(\n", lists:reverse(al_cons("))\n", al_car(Er))))]]]].

%% Write the dump text chunks `chunks` to `out-path` in order.
% !caps: (!fs-rw !io !try)
xa_dump_air_a64_write(OutPath, Chunks) ->
    _W = write_file(OutPath, ""),
    xa_dump_air_a64_append(OutPath, Chunks).

%% Append each chunk of `chunks` to `out-path`, returning "OK".
% !caps: (!fs-rw !io !try)
xa_dump_air_a64_append(OutPath, Chunks) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> "OK";
        false ->
            _A = append_file(OutPath, al_car(Chunks)),
            xa_dump_air_a64_append(OutPath, al_cdr(Chunks))
    end.

%% Dump default `-O1` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` (used by `alien-ir-verify --arch aarch64`).
% !caps: (!fs-rw !jit !io !try)
xa_dump_air_a64_mir_to(Forms, OutPath) ->
    xa_dump_air_a64_write(OutPath, xa_dump_air_a64_mir_sexp_core(Forms, nil)).

%% Dump `-O2` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` for independent AArch64 `-O2` auditing.
% !caps: (!fs-rw !jit !io !try)
xa_dump_air_a64_mir_o2_to(Forms, OutPath) ->
    xa_dump_air_a64_write(OutPath, xa_dump_air_a64_mir_sexp_core(Forms, true)).

%% Build a direct `(name -> (name nil arity))` label map for a Typed Alien-S routine list.
xa_dump_air_a64_s_lbls(Routines, M) ->
    case (Routines =:= nil orelse Routines =:= []) of
        true -> M;
        false ->
            Hdr = xa_air_rt_parse_routine_hdr(al_car(Routines)),
            Nm = al_nth(0, Hdr),
            Arity = xa_list_len(al_nth(1, Hdr)),
            xa_dump_air_a64_s_lbls(al_cdr(Routines), xa_sb_put(Nm, [Nm, nil, Arity], M))
    end.

%% Expand, lower, optimize, AIR-verify (Layer-0 privileged leaves), and dump a Typed Alien-S module's AArch64 MIR.
% !caps: (!fs-rw !jit !io !try)
xa_dump_air_a64_s_mir_to(SForms, OutPath) ->
    Routines = xa_air_rt_s_expand_mod(SForms),
    M0 = xa_air_rt_lower_mod("alien_s_a64", Routines, "aarch64"),
    Opt = xa_air_opt_l_mod(M0),
    Lmod = case al_truthy(xa_air_err_p(Opt)) of
        true -> error(al_cdr(Opt));
        false -> al_cdr(Opt)
    end,
    Vr = xa_air_verify_mod_opts(Lmod, true),
    _Chk = case al_null(al_car(Vr)) of
        true -> error(xa_air_drv_join_errs(al_nth(1, Vr), ""));
        false -> true
    end,
    Lfuncs = xa_air_mod_funcs(Lmod),
    FnLblMap = xa_dump_air_a64_s_lbls(Routines, #{}),
    Smir = xa_dump_air_a64_fns_loop(
        Lfuncs,
        FnLblMap,
        #{},
        xa_cmod_new(),
        xa_air_ra_target_a64(),
        nil,
        nil,
        ["(\n"]
    ),
    Src = xa_cat3(xa_be_a64_mir_dump_head("a64-alien-s", nil, Lmod), Smir, ")\n"),
    _ = write_file(OutPath, Src),
    "OK".

%% AIR-L fixture typing each reserved W13-D op once, plus a reserved trailing clause, attr key or function attribute
%% selected by `variant` (0: clean, 3: mistyped `v.sdot`, others: see `xa-w13-st-fn-attrs` / `xa-w13-st-ret-line`).
xa_w13_st_src(Variant) ->
    ("(air-module w13st (attrs privileged)\n" ++ "  (func w13_ops ((p ptr) (h i64) (x f32)) -> (i64)\n" ++ "    (attrs (effects read write) noguard" ++ xa_w13_st_fn_attrs(Variant) ++ ")\n" ++ "    (block b0 ((p ptr) (h i64) (x f32))\n" ++ "      (= (acc (vec i32 4)) (v.load (type (vec i32 4)) p (i 0)))\n" ++ "      (= (a (vec i16 8)) (v.load (type (vec i16 8)) p (i 16)))\n" ++ "      (= (b (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n" ++ case (Variant =:= 3) of
    true -> "      (= (d (vec i32 4)) (v.sdot acc a b))\n";
    false -> "      (= (d (vec i32 4)) (v.sdot acc a a))\n"
end ++ "      (= (w (vec f32 4)) (v.f16.widen a (i 1)))\n" ++ "      (= (n (vec i16 8)) (v.f16.narrow w w))\n" ++ "      (v.store (type (vec i32 4)) p (i 48) d)\n" ++ "      (v.store (type (vec i16 8)) p (i 64) n)\n" ++ "      (= (s f32) (l.f16.widen h))\n" ++ "      (= (r i64) (l.f16.narrow s)" ++ xa_w13_st_ret_line(Variant) ++ ")\n" ++ "      (ret r))))\n").

%% Reserved function attribute appended to the fixture's `(attrs ...)` (2: `h-final`, 6: `(h-final)`, 7: `fpre`,
%% 8: `wproof-body`), else none.
xa_w13_st_fn_attrs(Variant) ->
    case (Variant =:= 2) of
        true -> " h-final";
        false -> case (Variant =:= 6) of
            true -> " (h-final)";
            false -> case (Variant =:= 7) of
                true -> " fpre";
                false -> case (Variant =:= 8) of
                    true -> " wproof-body";
                    false -> ""
                end
            end
        end
    end.

%% Reserved trailing clause on the `l.f16.narrow` line (1: `(abi ...)`, 4: `(attr wproof (1))`, 5: `(attr fma3 t)`).
xa_w13_st_ret_line(Variant) ->
    case (Variant =:= 1) of
        true -> " (abi (raw-mv))";
        false -> case (Variant =:= 4) of
            true -> " (attr wproof (1))";
            false -> case (Variant =:= 5) of
                true -> " (attr fma3 t)";
                false -> ""
            end
        end
    end.

%% Failing labels of the reserved-input fixtures `cases` (`(variant needle label)`) that parse or miss `needle`.
xa_w13_st_reject_checks(Cases, Bad) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> Bad;
        false -> C = al_car(Cases),
        P = xa_air_parse_str(xa_w13_st_src(al_nth(0, C))),
        xa_w13_st_reject_checks(
            al_cdr(Cases),
            case (al_truthy(xa_air_err_p(P)) andalso al_truthy(xa_w13_st_has_p(al_str(al_cdr(P)), al_nth(1, C)))) of
                true -> Bad;
                false -> al_cons(al_nth(2, C), Bad)
            end
        )
    end.

%% Failing check labels of the W13-0 op table, fact schema, reserved parser clauses and verifier typing, onto `bad`.
xa_w13_st_air_checks(Bad) ->
    Ops = [
        al_cons("v.sdot", 3),
        al_cons("v.f16.widen", 2),
        al_cons("v.f16.narrow", 2),
        al_cons("l.f16.widen", 1),
        al_cons("l.f16.narrow", 1)
    ],
    B0 = case al_truthy(xa_w13_st_ops_ok_p(Ops)) of
        true -> Bad;
        false -> al_cons('op-table', Bad)
    end,
    Good = [["len-lin", 3], ["len-lin", -4, [2, "n"], [1, "m"]], ["shape", "pt"]],
    Badf = [
        ["len-lin", -1],
        ["len-lin", 1099511627776],
        ["len-lin", 0, [0, "n"]],
        ["len-lin", 0, [1, "a"], [1, "b"], [1, "c"], [1, "d"], [1, "e"]],
        ["shape", ""]
    ],
    B1 = case (al_truthy(xa_w13_st_all_p(Good, true)) andalso al_truthy(xa_w13_st_all_p(Badf, nil))) of
        true -> B0;
        false -> al_cons('fact-schema', B0)
    end,
    B2 = case (al_truthy(xa_air_fact_dyn_p(["shape", "pt"])) andalso
        (not al_truthy(xa_air_fact_dyn_p(["len-lin", 3]))) andalso
        al_truthy(xa_air_fact_peer_p(["len-lin", 0, [1, "n"]])) andalso
        (not al_truthy(xa_air_fact_peer_p(["len-lin", 3])))) of
        true -> B1;
        false -> al_cons('fact-dyn-peer', B1)
    end,
    P0 = xa_air_parse_str(xa_w13_st_src(0)),
    B3 = case (al_truthy(al_car(P0)) andalso al_truthy(al_car(xa_air_verify_mod_opts(al_cdr(P0), true)))) of
        true -> B2;
        false -> al_cons('clean-fixture', B2)
    end,
    B5 = xa_w13_st_reject_checks(
        [
            [1, "reserved (abi ...) clause", 'abi-clause'],
            [2, "reserved (h-final ...) clause", 'h-final'],
            [4, "reserved attr key wproof", 'attr-wproof'],
            [5, "reserved attr key fma3", 'attr-fma3'],
            [6, "reserved (h-final ...) clause", 'h-final-list'],
            [7, "reserved (fpre ...) clause", 'fpre-atom'],
            [8, "reserved (wproof-body ...) clause", 'wproof-body-atom']
        ],
        B3
    ),
    P3 = xa_air_parse_str(xa_w13_st_src(3)),
    case (al_truthy(al_car(P3)) andalso
        (not al_truthy(al_car(xa_air_verify_mod_opts(al_cdr(P3), true))))) of
        true -> B5;
        false -> al_cons('sdot-typing', B5)
    end.

%% True when every reserved op of `ops` has its op-table arity.
xa_w13_st_ops_ok_p(Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Oi = xa_air_op_info(al_car(al_car(Ops))),
            ((is_list(Oi) andalso Oi =/= []) andalso (al_nth(2, Oi) =:= al_cdr(al_car(Ops))))
        end) of
            true -> xa_w13_st_ops_ok_p(al_cdr(Ops));
            false -> nil
        end
    end.

%% True when every fact of `fs` has validity `want`.
xa_w13_st_all_p(Fs, Want) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case ((not al_null(xa_air_fact_valid_p(al_car(Fs)))) =:= Want) of
            true -> xa_w13_st_all_p(al_cdr(Fs), Want);
            false -> nil
        end
    end.

%% True when `s` contains `needle`.
% -spec xa_w13_st_has_p(string(), string()) -> boolean().
xa_w13_st_has_p(S, Needle) ->
    (string_find(S, Needle, 0) >= 0).

%% True when thunk `f` raises an error whose text contains `needle` (the fail-closed backend and encoder stubs).
% !caps: (!try)
% -spec xa_w13_st_raises_p(any(), string()) -> any().
xa_w13_st_raises_p(F, Needle) ->
    R = al_try(F),
    case (not (al_at(R, 0) =:= ok)) of
        true ->
            xa_w13_st_has_p(al_str(al_at(R, 1)), Needle);
        false -> nil
    end.

%% Checks that the W13-D instruction shapes reach the size table, encoder and GAS printer.
xa_w13_st_mir_forms_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> true;
        false ->
            Ins = al_car(Forms),
            case al_null(xa_be_x64_chk_one_inst(Ins, 0, nil)) of
                true ->
                    case (xa_inst_size(Ins, 0) > 0) of
                        true ->
                            case al_pairp(xa_enc_inst_raw(Ins, 0, #{}, nil)) of
                                true ->
                                    case (al_len(xa_gas_inst(Ins)) > 0) of
                                        true ->
                                            xa_w13_st_mir_forms_p(al_cdr(Forms));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Check MIR integration and ABI layouts; lowered FP16 and signed dot are covered by the end-to-end fixture.
% !caps: (!io !try)
xa_w13_st_be_checks(Bad) ->
    B2 = case ((xa_op_id("vfnmadd231sd-xxx") =:= 215) andalso
        (xa_op_id("pmaddwd-xx") =:= 217) andalso
        (xa_op_id("shufps-xxi") =:= 221) andalso
        (xa_op_id("cmpps-xxi") =:= 223) andalso
        (xa_op_id("vcvtps2ph-xxi") =:= 226)) of
        true -> Bad;
        false -> al_cons('mir-names', Bad)
    end,
    Forms = [
        [215, 15, 8, 2],
        [216, 2, 9, 12],
        [217, 10, 1],
        [218, 11, 3],
        [219, 2, 12],
        [220, 13, 8],
        [221, 0, 15, 221],
        [222, 15, 14],
        [223, 8, 9, 3],
        [224, 9, 15],
        [225, 10, 2],
        [226, 15, 8, 0]
    ],
    B3 = case (al_truthy(xa_w13_st_mir_forms_p(Forms)) andalso
        al_pairp(xa_be_x64_chk_one_inst([215, 0, 1], 0, nil)) andalso
        al_pairp(xa_be_x64_chk_one_inst([217, 0, 16], 0, nil)) andalso
        al_pairp(xa_be_x64_chk_one_inst([220, 0, 256], 0, nil)) andalso
        al_pairp(xa_be_x64_chk_one_inst([221, 0, 1, -1], 0, nil)) andalso
        al_pairp(xa_be_x64_chk_one_inst([223, 0, 1, 3, 4], 0, nil)) andalso
        al_pairp(xa_be_x64_chk_one_inst([225, 0 | 1], 0, nil)) andalso
        al_pairp(xa_be_x64_chk_one_inst([226, 0, 1, 1], 0, nil)) andalso
        al_pairp(xa_be_x64_chk_one_inst([999, 0, 1], 0, nil))) of
        true -> B2;
        false -> al_cons('mir-shapes', B2)
    end,
    B4 = case (al_truthy(xa_w13_st_raises_p(fun() -> xa_inst_size([999, 0, 1], 0) end, "Unknown x86-64 MIR opcode: 999")) andalso
        al_truthy(xa_w13_st_raises_p(
            fun() -> xa_enc_inst_raw([999, 0, 1, 0], 0, #{}, nil) end,
            "Unknown x86-64 MIR opcode"
        )) andalso
        al_truthy(xa_w13_st_raises_p(
            fun() -> xa_enc_inst_raw([146, 0, 1], 0, #{}, nil) end,
            "Unknown x86-64 MIR opcode"
        )) andalso
        al_truthy(xa_w13_st_raises_p(fun() -> xa_enc_inst_raw([-1, 0], 0, #{}, nil) end, "Unknown x86-64 MIR opcode")) andalso
        al_truthy(xa_w13_st_raises_p(fun() -> xa_gas_inst([999, 0, 1, 2]) end, "Unknown x86-64 MIR opcode")) andalso
        (xa_inst_size([66, 1], 0) =:= 3) andalso
        (xa_enc_chunks_len(xa_enc_inst_raw([66, 1], 0, #{}, nil), 0) =:= 3) andalso
        (xa_gas_inst([37, 1, 2]) =:= "  imul rcx, rdx\n")) of
        true -> B3;
        false -> al_cons('mir-unknown', B3)
    end,
    xa_w13_st_hook_checks(xa_w13_st_layout_checks(B4)).

%% Failing check labels of the legacy argument and result layouts (GPR, FP and SIMD overflow, mixed order) onto `bad`.
xa_w13_st_layout_checks(Bad) ->
    A64 = xa_air_ra_target_a64(),
    X64 = xa_air_ra_target_x64(),
    Reps = [
        "val",
        "f64",
        "i64",
        "simd",
        "f64",
        "f64",
        "f64",
        "f64",
        "f64",
        "f64",
        "simd",
        "f64",
        "val",
        "val",
        "val",
        "val",
        "val",
        "val",
        "val"
    ],
    La = xa_air_int_arg_layout(A64, legacy, Reps, ["val", "f64", "i64"]),
    Lx = xa_air_int_arg_layout(X64, 'raw-f64-v2', Reps, ["val", "val", "val", "val", "val", "f64"]),
    Ok = case (xa_air_int_arg_slot(La, 0) =:= [gpr, 0]) of
        true ->
            case (xa_air_int_arg_slot(La, 1) =:= [fp, "d0"]) of
                true ->
                    case (xa_air_int_arg_slot(La, 3) =:= [fp, "d1"]) of
                        true ->
                            case (xa_air_int_arg_slot(La, 9) =:= [fp, "d7"]) of
                                true ->
                                    case (xa_air_int_arg_slot(La, 10) =:= [extra, 0, simd]) of
                                        true ->
                                            case (xa_air_int_arg_slot(La, 11) =:= [extra, 2, fp]) of
                                                true ->
                                                    case (xa_air_int_arg_slot(La, 17) =:= [gpr, 7]) of
                                                        true ->
                                                            case (xa_air_int_arg_slot(La, 18) =:= [extra, 3, gpr]) of
                                                                true ->
                                                                    case (xa_air_int_arg_slot(Lx, 16) =:= [extra, 3, gpr]) of
                                                                        true ->
                                                                            case (xa_air_int_arg_slot(Lx, 18) =:= [extra, 5, gpr]) of
                                                                                true ->
                                                                                    case (xa_air_int_ret_slot(La, 1) =:= [fp, "d0"]) of
                                                                                        true ->
                                                                                            case (xa_air_int_ret_slot(La, 2) =:= [gpr, "x1"]) of
                                                                                                true ->
                                                                                                    case (xa_air_int_ret_slot(Lx, 4) =:= ['mv-root', 0]) of
                                                                                                        true ->
                                                                                                            case (xa_air_int_ret_slot(Lx, 5) =:= [fp, "xmm0"]) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xa_air_int_fp_arg_reg_p(nil, 7)) of
                                                                                                                        true ->
                                                                                                                            case (not al_truthy(xa_air_int_fp_arg_reg_p(nil, 8))) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_air_int_fp_arg_reg_p(La, 7)) of
                                                                                                                                        true ->
                                                                                                                                            ((not al_truthy(xa_air_int_fp_ret_reg_p(La, 8))) andalso
                                                                                                                                                al_null(xa_air_int_call_layout(nil, A64)));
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
    end,
    case al_truthy(Ok) of
        true -> Bad;
        false -> al_cons('legacy-layout', Bad)
    end.

%% Failing check labels of the R1 hook plumbing (function and terminator layouts, the Win64 FP bound, frame Tier-2
%% slots, the `--fp-contract` cmod record and the XAO descriptor / stale-record hooks) onto `bad`.
% !caps: (!io !try)
xa_w13_st_hook_checks(Bad) ->
    A64 = xa_air_ra_target_a64(),
    Fn = al_car(xa_air_mod_funcs(al_cdr(xa_air_parse_str(xa_w13_st_src(0))))),
    Fl = xa_air_int_fn_layout(Fn, A64),
    W7 = xa_air_int_arg_layout(
        xa_air_ra_target_win64(),
        legacy,
        ["f64", "f64", "f64", "f64", "f64", "f64", "f64"],
        nil
    ),
    Fr26 = xa_air_list_to_vec(al_cons('x64-frame', xa_w13_st_nils(25, nil))),
    Frs = xa_be_x64_fr_with_scratch(Fr26, xa_air_ra_target_x64()),
    Ok = ((xa_air_int_arg_slot(Fl, 0) =:= [gpr, 0]) andalso
        (xa_air_int_arg_slot(Fl, 2) =:= [fp, "d0"]) andalso
        (xa_air_int_ret_slot(Fl, 0) =:= [gpr, "x0"]) andalso
        al_null(xa_air_int_fn_layout(Fn, nil)) andalso
        (xa_air_int_term_layout(nil, "ret", Fl, A64) =:= Fl) andalso
        al_null(xa_air_int_term_layout(nil, "tailcall.rt", Fl, A64)) andalso
        (xa_air_int_arg_slot(W7, 5) =:= [fp, "xmm5"]) andalso
        (xa_air_int_arg_slot(W7, 6) =:= [extra, 0, fp]) andalso
        (xa_be_x64_fr_tier2_out_bytes(Fr26) =:= 0) andalso
        (al_len(Frs) =:= 29) andalso
        (al_at(Frs, 27) =:= 0) andalso
        (xa_be_a64_fr_tier2_out_bytes(Fr26) =:= 0) andalso
        (xa_cmod_fp_contract_key(xa_xao_cmod_fp_contract(xa_cmod_new())) =:= "") andalso
        (xa_nth_safe(11, xa_xao_cflags_put11([1, 2], 0, "fp-contract=fast", nil)) =:= "fp-contract=fast") andalso
        (xa_xao_abi_desc_emit(nil, nil, true, "obj") =:= "obj") andalso
        (xa_xao_abi_entry_stale_rebuild([1, 2]) =:= [1, 2])),
    xa_w13_st_cflags_checks(
        case al_truthy(Ok) of
            true -> Bad;
            false -> al_cons('hook-plumbing', Bad)
        end
    ).

%% Failing check label when a `cflags` rebuilder (declared return counts, pending contracts, type-check, multi-target,
%% strict-drop or ACR preemption slots) drops slot 10 (`acr-preempt`) or slot 11 (`fp-contract=fast`), or grows a default flag list, onto `bad`.
xa_w13_st_cflags_checks(Bad) ->
    Fk = "fp-contract=fast",
    Cf = xa_xao_cflags_put11(nil, 0, Fk, nil),
    Mf = xa_cmod_set_cflags(xa_cmod_new(), Cf),
    Ma = xa_cmod_with_acr_preempt(xa_cmod_new()),
    Ok = case (xa_cmod_fp_contract_key(xa_scan_record_declared_retcnt("f", true, f64, Mf)) =:= Fk) of
        true ->
            case (xa_cmod_fp_contract_key(xa_scan_record_pending_contract("f", [nil, nil], Mf)) =:= Fk) of
                true ->
                    case al_truthy(xa_cmod_acr_preempt_p(xa_scan_record_declared_retcnt("f", true, f64, Ma))) of
                        true ->
                            case al_truthy(xa_cmod_acr_preempt_p(xa_scan_record_pending_contract("f", [nil, nil], Ma))) of
                                true ->
                                    ((xa_cmod_fp_contract_key(xa_cmod_set_cflags(Mf, xa_cflags_with_tc(Cf, true, nil))) =:= Fk) andalso
                                        (xa_cmod_fp_contract_key(xa_cmod_set_cflags(Mf, xa_cflags_with_tc(Cf, nil, true))) =:= Fk) andalso
                                        (xa_cmod_fp_contract_key(xa_cmod_set_cflags(Mf, xa_cflags_with_mt(Cf, [nil]))) =:= Fk) andalso
                                        (xa_cmod_fp_contract_key(xa_cmod_set_cflags(Mf, xa_cflags_drop_strict(Cf))) =:= Fk) andalso
                                        (xa_cmod_fp_contract_key(xa_cmod_with_acr_preempt(Mf)) =:= Fk) andalso
                                        (xa_list_len(xa_cflags_with_tc(nil, true, nil)) =:= 7) andalso
                                        (xa_list_len(xa_cflags_drop_strict([1, 2])) =:= 8));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case al_truthy(Ok) of
        true -> Bad;
        false -> al_cons('cflags-slot11', Bad)
    end.

%% `acc` with `n` nil elements prepended.
xa_w13_st_nils(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_w13_st_nils(al_wrap((N - 1)), al_cons(nil, Acc))
    end.

%% W13 scaffolding selftest: check AIR typing, fail-closed parsing, x86-64 MIR
%% opcode integration, unknown-opcode rejection, and legacy ABI layout conventions.
%% Returns t or raises with the failing labels.
% !caps: (!io !try)
xa_w13_scaffold_selftest() ->
    Bad = xa_w13_st_be_checks(xa_w13_st_air_checks(nil)),
    case (Bad =:= nil orelse Bad =:= []) of
        true -> true;
        false -> error(("W13-0 scaffold selftest failed: " ++ format_sexp(lists:reverse(Bad))))
    end.

%% Push every element of `xs` onto `stk` without reversing (order-independent reachability walk).
% local
xa_air_shake_push_all(Xs, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_air_shake_push_all(al_cdr(Xs), al_cons(al_car(Xs), Stk));
        false -> Stk
    end.

%% Push `case` clause bodies onto `stk`, skipping datum keys.
% local
xa_air_shake_push_case(Cls, Stk) ->
    case (is_list(Cls) andalso Cls =/= []) of
        true ->
            Cl = al_car(Cls),
            xa_air_shake_push_case(
                al_cdr(Cls),
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_air_shake_push_all(al_cdr(Cl), Stk);
                    false -> Stk
                end
            );
        false -> Stk
    end.

%% Push `cond` clause forms onto `stk`.
% local
xa_air_shake_push_cond(Cls, Stk) ->
    case (is_list(Cls) andalso Cls =/= []) of
        true ->
            Cl = al_car(Cls),
            xa_air_shake_push_cond(
                al_cdr(Cls),
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_air_shake_push_all(Cl, Stk);
                    false -> Stk
                end
            );
        false -> Stk
    end.

%% Push `let`/`let*` binding RHSs onto `stk` matching `xa-push-mc-rhss`.
% local
xa_air_shake_push_let_rhss(Bnds, Stk) ->
    case (is_list(Bnds) andalso Bnds =/= []) of
        true ->
            B = al_car(Bnds),
            xa_air_shake_push_let_rhss(
                al_cdr(Bnds),
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true -> al_cons(al_nth(1, B), Stk);
                    false -> Stk
                end
            );
        false -> Stk
    end.

%% Fast `!map`-backed reachability scanner caching every checked symbol pointer in `seen` so each distinct symbol
%% undergoes `symbol-to-string` and `funs` lookup at most once across the entire module; tail-calls `xa-air-shake-bfs-u`.
% local
% !unique: Vis: !map, Seen: !map
% -spec xa_air_shake_scan_u(any(), any(), any(), map(), map(), integer()) -> any().
xa_air_shake_scan_u(Stk, Work, Funs, Vis, Seen, StopAt) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> xa_air_shake_bfs_u(Work, Funs, Vis, Seen, StopAt);
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(Expr) of
                true -> case ((Expr =:= nil orelse Expr =:= []) orelse maps:is_key(Expr, Seen)) of
                    true -> xa_air_shake_scan_u(Rem, Work, Funs, Vis, Seen, StopAt);
                    false ->
                        Nm = al_str(Expr),
                        Ns = al_put(Seen, Expr, true),
                        case (al_truthy(xa_sb_has_p(Nm, Funs)) andalso (not maps:is_key(Nm, Vis))) of
                            true -> xa_air_shake_scan_u(Rem, al_cons(Nm, Work), Funs, al_put(Vis, Nm, true), Ns, StopAt);
                            false -> xa_air_shake_scan_u(Rem, Work, Funs, Vis, Ns, StopAt)
                        end
                end;
                false -> case (not (is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_air_shake_scan_u(Rem, Work, Funs, Vis, Seen, StopAt);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case (not is_atom(Hd)) of
                        true -> xa_air_shake_scan_u(xa_air_shake_push_all(Expr, Rem), Work, Funs, Vis, Seen, StopAt);
                        false -> case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                            true -> xa_air_shake_scan_u(Rem, Work, Funs, Vis, Seen, StopAt);
                            false -> case ((Hd =:= '__xa_ffi_cb') andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                is_list(al_car(Args))) of
                                true -> Nm_1 = al_car(Args),
                                case (al_truthy(xa_sb_has_p(Nm_1, Funs)) andalso (not maps:is_key(Nm_1, Vis))) of
                                    true -> xa_air_shake_scan_u(Rem, al_cons(Nm_1, Work), Funs, al_put(Vis, Nm_1, true), Seen, StopAt);
                                    false -> xa_air_shake_scan_u(Rem, Work, Funs, Vis, Seen, StopAt)
                                end;
                                false -> case (Hd =:= '__xa_uniq') of
                                    true -> xa_air_shake_scan_u(
                                        case al_pairp(al_cdr(Args)) of
                                            true -> al_cons(al_nth(1, Args), Rem);
                                            false -> Rem
                                        end,
                                        Work,
                                        Funs,
                                        Vis,
                                        Seen,
                                        StopAt
                                    );
                                    false -> case (Hd =:= 'case') of
                                        true -> xa_air_shake_scan_u(
                                            al_cons(al_car(Args), xa_air_shake_push_case(al_cdr(Args), Rem)),
                                            Work,
                                            Funs,
                                            Vis,
                                            Seen,
                                            StopAt
                                        );
                                        false -> case ((Hd =:= 'let') orelse (Hd =:= 'let*')) of
                                            true -> xa_air_shake_scan_u(
                                                xa_air_shake_push_all(al_cdr(Args), xa_air_shake_push_let_rhss(al_car(Args), Rem)),
                                                Work,
                                                Funs,
                                                Vis,
                                                Seen,
                                                StopAt
                                            );
                                            false -> case (Hd =:= 'mv-let') of
                                                true -> xa_air_shake_scan_u(xa_air_shake_push_all(al_cdr(Args), Rem), Work, Funs, Vis, Seen, StopAt);
                                                false -> case (Hd =:= lambda) of
                                                    true -> xa_air_shake_scan_u(
                                                        xa_air_shake_push_all(al_nth(4, xa_parse_lambda_hdr(Args)), Rem),
                                                        Work,
                                                        Funs,
                                                        Vis,
                                                        Seen,
                                                        StopAt
                                                    );
                                                    false -> case (Hd =:= 'cond') of
                                                        true -> xa_air_shake_scan_u(xa_air_shake_push_cond(Args, Rem), Work, Funs, Vis, Seen, StopAt);
                                                        false -> S1 = xa_air_shake_push_all(Args, Rem),
                                                        case ((Hd =:= nil orelse Hd =:= []) orelse maps:is_key(Hd, Seen)) of
                                                            true -> xa_air_shake_scan_u(S1, Work, Funs, Vis, Seen, StopAt);
                                                            false ->
                                                                Nm_2 = al_str(Hd),
                                                                Ns_1 = al_put(Seen, Hd, true),
                                                                case (al_truthy(xa_sb_has_p(Nm_2, Funs)) andalso (not maps:is_key(Nm_2, Vis))) of
                                                                    true -> xa_air_shake_scan_u(S1, al_cons(Nm_2, Work), Funs, al_put(Vis, Nm_2, true), Ns_1, StopAt);
                                                                    false -> xa_air_shake_scan_u(S1, Work, Funs, Vis, Ns_1, StopAt)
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

%% Seed `names1` then `names2` present in `funs` into `(vis !map)` and `work`, then start scanning `tops`.
% local
% !unique: Vis: !map
% -spec xa_air_shake_seed2_u(any(), any(), any(), any(), map(), any(), integer()) -> any().
xa_air_shake_seed2_u(Names1, Names2, Tops, Funs, Vis, Work, StopAt) ->
    case (is_list(Names1) andalso Names1 =/= []) of
        true -> Nm = al_car(Names1),
        case (al_truthy(xa_sb_has_p(Nm, Funs)) andalso (not maps:is_key(Nm, Vis))) of
            true ->
                xa_air_shake_seed2_u(
                    al_cdr(Names1),
                    Names2,
                    Tops,
                    Funs,
                    al_put(Vis, Nm, true),
                    al_cons(Nm, Work),
                    StopAt
                );
            false -> xa_air_shake_seed2_u(al_cdr(Names1), Names2, Tops, Funs, Vis, Work, StopAt)
        end;
        false -> case (is_list(Names2) andalso Names2 =/= []) of
            true -> Nm_1 = al_car(Names2),
            case (al_truthy(xa_sb_has_p(Nm_1, Funs)) andalso (not maps:is_key(Nm_1, Vis))) of
                true ->
                    xa_air_shake_seed2_u(
                        nil,
                        al_cdr(Names2),
                        Tops,
                        Funs,
                        al_put(Vis, Nm_1, true),
                        al_cons(Nm_1, Work),
                        StopAt
                    );
                false -> xa_air_shake_seed2_u(nil, al_cdr(Names2), Tops, Funs, Vis, Work, StopAt)
            end;
            false -> xa_air_shake_scan_u(Tops, Work, Funs, Vis, #{}, StopAt)
        end
    end.

%% BFS reachability closure over `funs` with early stop when all `stop-at` functions are visited (`stop-at > 0`).
% local
% !unique: Vis: !map, Seen: !map
% -spec xa_air_shake_bfs_u(any(), any(), map(), map(), integer()) -> any().
xa_air_shake_bfs_u(Work, Funs, Vis, Seen, StopAt) ->
    case ((StopAt > 0) andalso (al_len(Vis) =:= StopAt)) of
        true -> nil;
        false -> case (Work =:= nil orelse Work =:= []) of
            true -> Vis;
            false -> Frec = xa_sb_get_val(al_car(Work), Funs),
            case (Frec =:= nil orelse Frec =:= []) of
                true -> xa_air_shake_bfs_u(al_cdr(Work), Funs, Vis, Seen, StopAt);
                false -> xa_air_shake_scan_u(al_nth(3, Frec), al_cdr(Work), Funs, Vis, Seen, StopAt)
            end
        end
    end.

%% Finish AIR tree-shaking from root lists `roots` and `std-roots` using the symbol-cached `!map` BFS scanner.
% local
xa_air_shake_finish_u(Mod, Roots, StdRoots) ->
    Funs = xa_cmod_xcmfuns(Mod),
    case (Funs =:= nil orelse Funs =:= []) of
        true -> Mod;
        false ->
            Names = xa_cmod_xcmfunord(Mod),
            Vis = xa_air_shake_seed2_u(StdRoots, Roots, xa_cmod_xcmtops(Mod), Funs, #{}, nil, al_len(Funs)),
            case (Vis =:= nil orelse Vis =:= []) of
                true -> Mod;
                false ->
                    Kept = xa_shake_filter_ord(Names, Vis, nil),
                    V = al_cdr(al_cdr(al_cdr(Mod))),
                    xa_cmod_with_v(Mod, al_put(V, 1, Kept))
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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

