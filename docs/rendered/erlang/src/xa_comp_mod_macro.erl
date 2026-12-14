% [Alien pure view (erlang) | 223 fns, 0 structs | 20 effectful]
% effects: xa-jit-call=2
-module(alien_mod).
-export([xa_umac_form_is_defmacro_p/1, xa_umac_has_defmacro_loop/1, xa_umac_has_defmacro_p/1, xa_umac_push_vec/4, xa_umac_xam_pfx_p/1, xa_umac_xam_pre_digits_p/3, xa_umac_xam_pre_p/1, xa_umac_xam_bad_p/2, xa_umac_chk_no_xam_in/2, xa_umac_chk_no_xam_pre_only/1, xa_umac_cap_atom_p/1, xa_umac_cap_spec_p/1, xa_umac_reserved_p/1, xa_umac_parse_params_loop/4, xa_umac_gs_prefix/1, xa_umac_rw_gs_vec/3, xa_umac_rw_gs_eval/4, xa_umac_rw_gs_cont/2, xa_umac_parse_mg_id_loop/4, xa_umac_max_mg_loop/2, xa_umac_mg_uniq_loop/3, xa_umac_list_to_avl/2, xa_umac_mg_ids_loop/2, xa_umac_add_struct_ops/4, xa_umac_add_data_ops/3, xa_umac_fev_add_tdecl/3, xa_umac_index_helpers_in/4, xa_umac_bind_one_avl/2, xa_umac_bind_ps_avl/2, xa_umac_pat_lex_avl/2, xa_umac_clause_pat_lex_avl/2, xa_umac_push_lex_list/3, xa_umac_push_qq_unq/3, xa_umac_scan_let_bnds/5, xa_umac_scan_case_cls/3, xa_umac_push_pat_ctors/3, xa_umac_scan_match_cls/4, xa_umac_scan_eval_syms/2, xa_umac_all_syms_loop/2, xa_umac_tag_type_syms/2, xa_umac_tag_val_syms/2, xa_umac_struct_field_type_syms/2, xa_umac_data_var_type_syms/2, xa_umac_param_type_syms/2, xa_umac_param_ref_evals/3, xa_umac_ret_ref_p/1, xa_umac_ret_type_syms/2, xa_umac_ret_ref_evals/3, xa_umac_filter_data_syms/3, xa_umac_helper_extra_syms/2, xa_umac_reach_loop/7, xa_umac_merge_helpers/3, xa_umac_collect_macros/3, xa_umac_filter_type_syms/3, xa_umac_split_ready/8, xa_umac_build_bnds/4, xa_umac_compile_one/2, xa_umac_priv_pairs/3, xa_umac_line_ok_p/1, xa_umac_pack_tab/3, xa_xao_before_sep_macs/2, xa_mod_update_privmeta/3, xa_umac_tbl_fns/3, xa_umac_compile_ready/12, xa_mres_split/1, xa_mres_member/1, xa_mres_field_names/3, xa_mres_vfield_names/3, xa_mres_variant_names/2, xa_mres_form_names/3, xa_mres_put_all/2, xa_mres_index/2, xa_mres_owners/3, xa_mres_pack_names/3, xa_mres_pack/3, xa_umac_mres_table/3, xa_umac_walker_src/0, xa_umac_digits_p/3, xa_umac_mac_fn_name_p/1, xa_umac_shd_head_p/2, xa_umac_shd_syms_p/1, xa_umac_shd_bind/2, xa_umac_shd_bind_bs/2, xa_umac_shd_bnds_ok_p/1, xa_umac_shd_cls_ok_p/1, xa_umac_shd_revon/2, xa_umac_shd_seq/3, xa_umac_shd_seq_rev/3, xa_umac_shd_bwk/5, xa_umac_shd_cls/4, xa_umac_shd_ex/4, xa_umac_shd_run/3, xa_umac_shd_exprs/3, xa_umac_shd_argbs_p/1, xa_umac_shd_argbs/4, xa_umac_shd_macfn/3, xa_umac_shd_top/2, xa_umac_shield_forms/2, xa_umac_shd_top_loop/3, xa_umac_ready_set/2, xa_umac_mentions_spine/3, xa_umac_mentions_any/2, xa_umac_partition/5, xa_umac_take_n/3, xa_umac_put_batch/2, xa_umac_splice_skel/3, xa_umac_is_oom_err_p/1, xa_umac_batch_fuel/0, xa_umac_total_fuel/0, xa_umac_site_fuel/0, xa_umac_fuel_cap/0, xa_umac_pair_fuel/0, xa_umac_fuel_err_p/1, xa_umac_unq_forms/2, xa_umac_count_sites/4, xa_umac_allow/2, xa_umac_stage0_host_p/0, xa_umac_scratch_caps/0, xa_umac_run_batch/5, xa_umac_res_used/1, xa_umac_depth_err_p/1, xa_umac_unflat_pop/3, xa_umac_unflat_loop/2, xa_umac_exec_batches/10, xa_umac_chk_no_xam_defs_loop/1, xa_umac_chk_no_xam_defs/1, xa_umac_tag_forms/3, xa_umac_chk_progn_defmacro_loop/1, xa_umac_prep_opts/3, xa_umac_prep/1, xa_umac_top_macro_names/2, xa_umac_chk_fn_macro_clash/2, xa_umac_priv_def_name/1, xa_umac_any_def_name/1, xa_umac_mh_orig_name/1, xa_umac_record_priv_helpers/2, xa_umac_params_have_ref_p/1, xa_umac_def_has_spec_p/1, xa_umac_index_prune_cands/4, xa_umac_is_prunable_cand_p/3, xa_umac_collect_noncand_syms/4, xa_umac_live_priv_loop/4, xa_umac_filter_live_privs/5, xa_umac_prune_dead_helpers/2, xa_umac_plan_pass_if/3, xa_umac_plan_pass/1, xa_umac_run_pass_core/9, xa_umac_run_pass_if/7, xa_umac_run_pass_h/6, xa_umac_run_pass_try_mpm/8, xa_umac_run_pass_try_core/7, xa_mh_copy_form_p/1, xa_mh_strip_loop/2, xa_mh_strip/1, xa_umac_out_privmap/2, xa_mod_localize_gen_privs/2, xa_expand_user_macros_safe_opts/3, xa_expand_user_macros_try/1, xa_expand_user_macros_try_core/1, xa_expand_user_macros_opts/2, xa_expand_user_macros_pm/3, xa_expand_user_macros_if/3, xa_expand_user_macros/1, xa_expand_program/1, xa_fmt_f64_has_dot_exp_p/3, xa_fmt_src_f64/1, xa_fmt_src_is_veclit_p/1, xa_fmt_src_is_qq_form_p/1, xa_fmt_src_vec_mode/1, xa_fmt_src_push_rev_modes/6, xa_fmt_src_push_rev_elems/3, xa_fmt_src_push_vec_elems/4, xa_fmt_src_pair_tail/3, xa_fmt_src_collect_list/4, xa_fmt_src_list_modes/2, xa_fmt_src_pair/6, xa_fmt_src_loop/4, xa_fmt_src_prog_loop/4]).

%% Check whether an S-expression form is a `(defmacro ...)` definition.
xa_umac_form_is_defmacro_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (string:lowercase(al_str(al_car(F))) =:= "defmacro")).

%% Iteratively scan top-level forms and nested `(module ...)` blocks to detect any `defmacro` definition.
xa_umac_has_defmacro_loop(Stk) ->
    case al_null((is_list(Stk) andalso Stk =/= [])) of
        true -> nil;
        false ->
            F = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_truthy(xa_umac_form_is_defmacro_p(F)) of
                true -> true;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                    al_pairp(al_cdr(F)) andalso
                    al_pairp(al_cdr(al_cdr(F)))) of
                    true -> xa_umac_has_defmacro_loop(xa_mod_push_any(al_cdr(al_cdr(F)), Rem));
                    false -> xa_umac_has_defmacro_loop(Rem)
                end
            end
    end.

%% Zero-alloc single-pass macro-free pre-scan combining `defmacro` detection, `(progn ...)` declaration rejection, and
%% forbidden `__xam_*` definition checks while preserving exact error precedence (returns `t` if any `defmacro` exists).
% local
xa_umac_scan_mf_loop(Stk, PgErr, XamErr) ->
    case al_null((is_list(Stk) andalso Stk =/= [])) of
        true ->
            case (not (PgErr =:= nil orelse PgErr =:= [])) of
                true -> error(PgErr);
                false -> case (not (XamErr =:= nil orelse XamErr =:= [])) of
                    true -> error(XamErr);
                    false -> nil
                end
            end;
        false ->
            It = al_car(Stk),
            InPg = al_car(It),
            F = al_cdr(It),
            Rem = al_cdr(Stk),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "defmacro") of
                        true -> case al_truthy(InPg) of
                            true ->
                                case al_pairp(al_cdr(F)) of
                                    true ->
                                        Pe = case (PgErr =:= nil orelse PgErr =:= []) of
                                            true -> ("defmacro must be a top-level form, not inside (progn ...): " ++ format_sexp(al_nth(1, F)));
                                            false -> PgErr
                                        end,
                                        xa_umac_scan_mf_loop(Rem, Pe, XamErr);
                                    false -> xa_umac_scan_mf_loop(Rem, PgErr, XamErr)
                                end;
                            false -> true
                        end;
                        false -> case (al_truthy(InPg) andalso al_pairp(al_cdr(F)) andalso ((Hn =:= "trait") orelse (Hn =:= "impl"))) of
                            true -> Pe_1 = case (PgErr =:= nil orelse PgErr =:= []) of
                                true -> ("Trait error: " ++ (Hn ++ " must be a top-level form, not inside (progn ...)"));
                                false -> PgErr
                            end,
                            xa_umac_scan_mf_loop(Rem, Pe_1, XamErr);
                            false -> case (al_pairp(al_cdr(F)) andalso
                                ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local"))) of
                                true -> Fn = xa_def_hdr_name(al_nth(1, F)),
                                Xe = case ((XamErr =:= nil orelse XamErr =:= []) andalso
                                    (not (Fn =:= nil orelse Fn =:= [])) andalso
                                    al_truthy(xa_umac_xam_pfx_p(al_str(Fn)))) of
                                    true -> ("Forbidden internal macro symbol in user code: " ++ al_str(Fn));
                                    false -> XamErr
                                end,
                                xa_umac_scan_mf_loop(Rem, PgErr, Xe);
                                false -> case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                    true -> xa_umac_scan_mf_loop(xa_umac_tag_forms(al_cdr(al_cdr(F)), InPg, Rem), PgErr, XamErr);
                                    false -> case ((Hn =:= "progn") andalso al_pairp(al_cdr(F))) of
                                        true -> xa_umac_scan_mf_loop(xa_umac_tag_forms(al_cdr(F), true, Rem), PgErr, XamErr);
                                        false -> xa_umac_scan_mf_loop(Rem, PgErr, XamErr)
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_umac_scan_mf_loop(Rem, PgErr, XamErr)
            end
    end.

%% Top-level zero-alloc spine walk avoiding `(nil . f)` tag consing on plain macro-free programs.
% local
xa_umac_scan_mf_top(Forms, PgErr, XamErr) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true ->
            case (not (PgErr =:= nil orelse PgErr =:= [])) of
                true -> error(PgErr);
                false -> case (not (XamErr =:= nil orelse XamErr =:= [])) of
                    true -> error(XamErr);
                    false -> nil
                end
            end;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "defmacro") of
                        true -> true;
                        false -> case (al_pairp(al_cdr(F)) andalso
                            ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local"))) of
                            true -> Fn = xa_def_hdr_name(al_nth(1, F)),
                            Xe = case ((XamErr =:= nil orelse XamErr =:= []) andalso
                                (not (Fn =:= nil orelse Fn =:= [])) andalso
                                al_truthy(xa_umac_xam_pfx_p(al_str(Fn)))) of
                                true -> ("Forbidden internal macro symbol in user code: " ++ al_str(Fn));
                                false -> XamErr
                            end,
                            xa_umac_scan_mf_top(Rem, PgErr, Xe);
                            false -> case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                true -> xa_umac_scan_mf_loop(
                                    xa_umac_tag_forms(al_cdr(al_cdr(F)), nil, xa_umac_tag_forms(Rem, nil, nil)),
                                    PgErr,
                                    XamErr
                                );
                                false -> case ((Hn =:= "progn") andalso al_pairp(al_cdr(F))) of
                                    true -> xa_umac_scan_mf_loop(
                                        xa_umac_tag_forms(al_cdr(F), true, xa_umac_tag_forms(Rem, nil, nil)),
                                        PgErr,
                                        XamErr
                                    );
                                    false -> xa_umac_scan_mf_top(Rem, PgErr, XamErr)
                                end
                            end
                        end
                    end;
                false -> xa_umac_scan_mf_top(Rem, PgErr, XamErr)
            end
    end.

%% Fast check determining whether a program contains any user `defmacro` requiring native sandbox expansion.
xa_umac_has_defmacro_p(Forms) ->
    xa_umac_has_defmacro_loop(Forms).

%% Push all elements of a vector literal onto a symbol-scanning worklist.
xa_umac_push_vec(V, I, N, Stk) ->
    case (I >= N) of
        true -> Stk;
        false -> xa_umac_push_vec(V, (I + 1), N, al_cons(al_at(V, I), Stk))
    end.

%% Check whether a symbol name begins with the expander's reserved `__xam_` prefix.
xa_umac_xam_pfx_p(S) ->
    ((al_len(S) >= 6) andalso
        (al_at(S, 0) =:= 95) andalso
        (al_at(S, 1) =:= 95) andalso
        (al_sub(string:lowercase(S), 0, 6) =:= "__xam_")).

%% Verify the digit-and-underscore suffix of a compiler-generated `__xam_p<digits>_<name>` hygienic macro parameter.
xa_umac_xam_pre_digits_p(Low, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(Low, I),
            case (C =:= 95) of
                true -> ((I > 7) andalso ((I + 1) < N));
                false -> case ((C >= 48) andalso (C =< 57)) of
                    true -> xa_umac_xam_pre_digits_p(Low, (I + 1), N);
                    false -> nil
                end
            end
    end.

%% Recognize a valid compiler-synthesized `__xam_p<N>_<name>` pre-pass hygienic symbol.
xa_umac_xam_pre_p(S) ->
    Low = string:lowercase(S),
    N = al_len(Low),
    case (N >= 10) of
        true ->
            case (al_sub(Low, 0, 7) =:= "__xam_p") of
                true ->
                    xa_umac_xam_pre_digits_p(Low, 7, N);
                false -> nil
            end;
        false -> nil
    end.

%% Check whether a symbol violates the reserved `__xam_` namespace (optionally allowing `__xam_p*` placeholders).
xa_umac_xam_bad_p(S, AllowPre) ->
    case al_truthy(xa_umac_xam_pfx_p(S)) of
        true ->
            ((AllowPre =:= nil orelse AllowPre =:= []) orelse al_null(xa_umac_xam_pre_p(S)));
        false -> nil
    end.

%% Walk user code (lists and vectors) rejecting any forbidden `__xam_*` symbol.
xa_umac_chk_no_xam_in(Stk, AllowPre) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> case al_truthy(xa_umac_xam_bad_p(al_str(E), AllowPre)) of
                    true -> error(("Forbidden internal macro symbol in user code: " ++ al_str(E)));
                    false -> xa_umac_chk_no_xam_in(Rem, AllowPre)
                end;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xa_umac_chk_no_xam_in([al_car(E) | al_cons(al_cdr(E), Rem)], AllowPre);
                    false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                        true -> xa_umac_chk_no_xam_in(xa_umac_push_vec(E, 0, al_len(E), Rem), AllowPre);
                        false -> xa_umac_chk_no_xam_in(Rem, AllowPre)
                    end
                end
            end
    end.

%% Walk user code rejecting any `__xam_p*` placeholder symbol before hygienic rewriting.
xa_umac_chk_no_xam_pre_only(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> case al_truthy(xa_umac_xam_pre_p(al_str(E))) of
                    true -> error(("Forbidden internal macro symbol in user code: " ++ al_str(E)));
                    false -> xa_umac_chk_no_xam_pre_only(Rem)
                end;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xa_umac_chk_no_xam_pre_only([al_car(E) | al_cons(al_cdr(E), Rem)]);
                    false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                        true -> xa_umac_chk_no_xam_pre_only(xa_umac_push_vec(E, 0, al_len(E), Rem));
                        false -> xa_umac_chk_no_xam_pre_only(Rem)
                    end
                end
            end
    end.

%% Recognize a capability annotation symbol starting with `!` (such as `!fs` or `!net`).
xa_umac_cap_atom_p(X) ->
    (is_atom(X) andalso (al_len(al_str(X)) > 1) andalso (al_at(al_str(X), 0) =:= 33)).

%% Recognize a single `!cap` symbol or parenthesized `(!cap ...)` capability list on a function header.
xa_umac_cap_spec_p(X) ->
    case xa_umac_cap_atom_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of true -> xa_umac_cap_atom_p(al_car(X)); false -> nil end
    end.

%% Predicate identifying core special forms, keywords, and internal prefixes that a user `defmacro` is forbidden to redefine.
xa_umac_reserved_p(Hn) ->
    ((Hn =:= "nil") orelse
        (Hn =:= "t") orelse
        (Hn =:= "quote") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "dyn") orelse
        (Hn =:= "pack-dyn") orelse
        (Hn =:= "unquote") orelse
        (Hn =:= "unquote-splicing") orelse
        (Hn =:= "if") orelse
        (Hn =:= "cond") orelse
        (Hn =:= "case") orelse
        (Hn =:= "match") orelse
        (Hn =:= "recv-match") orelse
        (Hn =:= "let") orelse
        (Hn =:= "let*") orelse
        (Hn =:= "par-let") orelse
        (Hn =:= "mv-let") orelse
        (Hn =:= "bind") orelse
        (Hn =:= "lambda") orelse
        (Hn =:= "progn") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "def") orelse
        (Hn =:= "defun") orelse
        (Hn =:= "def-") orelse
        (Hn =:= "defun-local") orelse
        (Hn =:= "defmacro") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "defstruct") orelse
        (Hn =:= "data") orelse
        (Hn =:= "type") orelse
        (Hn =:= "trait") orelse
        (Hn =:= "impl") orelse
        (Hn =:= "module") orelse
        (Hn =:= "import") orelse
        (Hn =:= "export") orelse
        (Hn =:= "law") orelse
        (Hn =:= "bidi-law") orelse
        (Hn =:= "verify-theorem") orelse
        (Hn =:= "requires") orelse
        (Hn =:= "ensures") orelse
        (Hn =:= "decreases") orelse
        (Hn =:= "setq") orelse
        (Hn =:= "defvar") orelse
        (Hn =:= "while") orelse
        (Hn =:= "with-arena") orelse
        (Hn =:= "catch-return") orelse
        (Hn =:= "return-val") orelse
        (Hn =:= "values") orelse
        (Hn =:= "future") orelse
        (Hn =:= "map") orelse
        (Hn =:= "->>") orelse
        (Hn =:= "if-some") orelse
        (Hn =:= "when-some") orelse
        (Hn =:= "if-match") orelse
        (Hn =:= "when-match") orelse
        (Hn =:= "newtype") orelse
        ((al_len(Hn) >= 5) andalso (al_sub(Hn, 0, 5) =:= "__xa_")) orelse
        ((al_len(Hn) >= 6) andalso (al_sub(Hn, 0, 6) =:= "__xam_")) orelse
        ((al_len(Hn) >= 7) andalso (al_sub(Hn, 0, 7) =:= "xa-std-")) orelse
        ((al_len(Hn) >= 8) andalso (al_sub(Hn, 0, 8) =:= "xa-pvec-"))).

%% Parse and validate a `defmacro` parameter list (fixed params plus optional dotted or `&rest` tail), rejecting duplicates/reserved names.
xa_umac_parse_params_loop(Ps, Seen, Fixed, Mname) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(Fixed)];
        false -> case is_atom(Ps) of
            true -> Pn = string:lowercase(al_str(Ps)),
            case ((Pn =:= "nil") orelse
                (Pn =:= "t") orelse
                (Pn =:= "&rest") orelse
                al_truthy(xa_umac_xam_pfx_p(Pn)) orelse
                al_truthy(xa_chk_bad_bind_p(Pn, nil))) of
                true -> error(("Invalid defmacro rest parameter in " ++ Mname));
                false -> case (not al_null(xa_avl_get(Pn, Seen))) of
                    true -> error(("Duplicate defmacro parameter " ++ (Pn ++ (" in " ++ Mname))));
                    false -> al_cons(lists:reverse(Fixed), Ps)
                end
            end;
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> P = al_car(Ps),
                Tl = al_cdr(Ps),
                case (al_null(is_atom(P)) orelse (P =:= nil orelse P =:= []) orelse (P =:= true)) of
                    true -> error(("Invalid defmacro parameter in " ++ Mname));
                    false ->
                        Pn_1 = string:lowercase(al_str(P)),
                        case (Pn_1 =:= "&rest") of
                            true -> case (al_null((is_list(Tl) andalso Tl =/= [])) orelse
                                (not al_null(al_cdr(Tl))) orelse
                                al_null(is_atom(al_car(Tl))) orelse
                                al_null(al_car(Tl)) orelse
                                (al_car(Tl) =:= true)) of
                                true -> error(("Malformed &rest parameter in defmacro " ++ Mname));
                                false ->
                                    Rn = string:lowercase(al_str(al_car(Tl))),
                                    case ((Rn =:= "&rest") orelse
                                        al_truthy(xa_umac_xam_pfx_p(Rn)) orelse
                                        al_truthy(xa_chk_bad_bind_p(Rn, nil))) of
                                        true -> error(("Invalid &rest parameter name in defmacro " ++ Mname));
                                        false -> case (not al_null(xa_avl_get(Rn, Seen))) of
                                            true -> error(("Duplicate defmacro parameter " ++ (Rn ++ (" in " ++ Mname))));
                                            false -> al_cons(lists:reverse(Fixed), al_car(Tl))
                                        end
                                    end
                            end;
                            false -> case (al_truthy(xa_umac_xam_pfx_p(Pn_1)) orelse al_truthy(xa_chk_bad_bind_p(Pn_1, nil))) of
                                true -> error(("Invalid defmacro parameter " ++ (Pn_1 ++ (" in " ++ Mname))));
                                false -> case (not al_null(xa_avl_get(Pn_1, Seen))) of
                                    true -> error(("Duplicate defmacro parameter " ++ (Pn_1 ++ (" in " ++ Mname))));
                                    false -> xa_umac_parse_params_loop(Tl, xa_avl_put(Pn_1, true, Seen), al_cons(P, Fixed), Mname)
                                end
                            end
                        end
                end;
                false -> error(("Malformed parameter list in defmacro " ++ Mname))
            end
        end
    end.

%% Detect an auto-gensym symbol ending with `#` (e.g., `tmp#`) inside a macro quasiquote and return its stem.
xa_umac_gs_prefix(S) ->
    case al_null(is_atom(S)) of
        true -> nil;
        false ->
            St = al_str(S),
            N = al_len(St),
            case ((N >= 2) andalso (al_at(St, (N - 1)) =:= 35)) of
                true -> al_sub(St, 0, (N - 1));
                false -> nil
            end
    end.

%% Element-by-element auto-gensym/unquote rewriter for `__xa_vec_lit` inside quasiquote templates.
xa_umac_rw_gs_vec(Xs, Depth, Kstk) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> xa_umac_rw_gs_cont(Xs, Kstk);
        false -> xa_umac_rw_gs_eval(al_car(Xs), true, Depth, al_cons([4, al_cdr(Xs), Depth], Kstk))
    end.

%% CPS-style rewriter lowering `foo#` auto-gensyms in quasiquotes to `,(__xam_mg __xam_mid 'foo')` and wrapping splices in `__xam_spl`.
xa_umac_rw_gs_eval(Expr, Qqmode, Depth, Kstk) ->
    case al_null((is_list(Expr) andalso Expr =/= [])) of
        true -> case (al_truthy(Qqmode) andalso (Depth =:= 0)) of
            true ->
                Pfx = xa_umac_gs_prefix(Expr),
                case (Pfx =:= nil orelse Pfx =:= []) of
                    true -> xa_umac_rw_gs_cont(Expr, Kstk);
                    false -> xa_umac_rw_gs_cont([unquote, ['__xam_mg', '__xam_mid', Pfx]], Kstk)
                end;
            false -> xa_umac_rw_gs_cont(Expr, Kstk)
        end;
        false -> case al_truthy(Qqmode) of
            true -> Hd = al_car(Expr),
            Tl = al_cdr(Expr),
            case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                true -> xa_umac_rw_gs_vec(Tl, Depth, al_cons([1, Hd], Kstk));
                false -> case (is_atom(Hd) andalso
                    ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                        (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                    (is_list(Tl) andalso Tl =/= []) andalso
                    al_null(al_cdr(Tl))) of
                    true -> case (Depth =:= 0) of
                        true ->
                            xa_umac_rw_gs_eval(
                                al_car(Tl),
                                nil,
                                0,
                                al_cons([
                                    case (string:lowercase(al_str(Hd)) =:= "unquote-splicing") of
                                        true -> 3;
                                        false -> 2
                                    end,
                                    Hd
                                ], Kstk)
                            );
                        false -> xa_umac_rw_gs_eval(al_car(Tl), true, (Depth - 1), al_cons([2, Hd], Kstk))
                    end;
                    false -> case (is_atom(Hd) andalso
                        (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                        (is_list(Tl) andalso Tl =/= []) andalso
                        al_null(al_cdr(Tl))) of
                        true -> xa_umac_rw_gs_eval(al_car(Tl), true, (Depth + 1), al_cons([2, Hd], Kstk));
                        false -> xa_umac_rw_gs_eval(Hd, true, Depth, al_cons([0, Tl, true, Depth], Kstk))
                    end
                end
            end;
            false -> Hd_1 = al_car(Expr),
            Tl_1 = al_cdr(Expr),
            case (is_atom(Hd_1) andalso
                ((string:lowercase(al_str(Hd_1)) =:= "quote") orelse
                    (string:lowercase(al_str(Hd_1)) =:= "__xa_vec_lit"))) of
                true -> xa_umac_rw_gs_cont(Expr, Kstk);
                false -> case (is_atom(Hd_1) andalso
                    (string:lowercase(al_str(Hd_1)) =:= "quasiquote") andalso
                    (is_list(Tl_1) andalso Tl_1 =/= []) andalso
                    al_null(al_cdr(Tl_1))) of
                    true -> xa_umac_rw_gs_eval(al_car(Tl_1), true, 0, al_cons([2, Hd_1], Kstk));
                    false -> xa_umac_rw_gs_eval(Hd_1, nil, 0, al_cons([0, Tl_1, nil, 0], Kstk))
                end
            end
        end
    end.

%% Continuation dispatcher for the CPS auto-gensym/unquote-splicing macro body rewriter.
xa_umac_rw_gs_cont(Val, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> xa_umac_rw_gs_eval(al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), al_cons([1, Val], Rem));
                false -> case (Kind =:= 1) of
                    true -> xa_umac_rw_gs_cont(al_cons(al_nth(1, Fr), Val), Rem);
                    false -> case (Kind =:= 3) of
                        true -> xa_umac_rw_gs_cont([al_nth(1, Fr), ['__xam_spl', Val]], Rem);
                        false -> case (Kind =:= 4) of
                            true -> xa_umac_rw_gs_vec(al_nth(1, Fr), al_nth(2, Fr), al_cons([1, Val], Rem));
                            false -> xa_umac_rw_gs_cont([al_nth(1, Fr), Val], Rem)
                        end
                    end
                end
            end
    end.

%% Parse the numeric expansion id out of a `__mg_<id>_<pfx>` gensym symbol name (returning `-1` on mismatch).
xa_umac_parse_mg_id_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> -1;
        false ->
            C = al_at(S, I),
            case (C =:= 95) of
                true -> case (I > 5) of
                    true -> Acc;
                    false -> -1
                end;
                false -> case ((C >= 48) andalso (C =< 57)) of
                    true -> xa_umac_parse_mg_id_loop(S, (I + 1), N, ((Acc * 10) + (C - 48)));
                    false -> -1
                end
            end
    end.

%% Check one symbol atom for a `__mg_<id>_*` id, updating `best` (generic `>` handles bignum ids safely).
% local
xa_umac_max_mg_sym(X, Best) ->
    Raw = al_str(X),
    N = al_len(Raw),
    case ((N > 6) andalso (al_at(Raw, 0) =:= 95) andalso (al_at(Raw, 1) =:= 95)) of
        true ->
            S = string:lowercase(Raw),
            case al_truthy(string_eq_at(S, 0, "__mg_")) of
                true ->
                    V = xa_umac_parse_mg_id_loop(S, 5, N, 0),
                    case (V > Best) of
                        true -> V;
                        false -> Best
                    end;
                false -> Best
            end;
        false -> Best
    end.

%% Zero-alloc cdr-spine walker finding the highest `__mg_<id>_*` gensym id without consing two stack frames per pair.
% local
xa_umac_max_mg_spine(X, Rem, Best) ->
    case (is_list(X) andalso X =/= []) of
        true -> A = al_car(X),
        case (is_list(A) andalso A =/= []) of
            true -> xa_umac_max_mg_spine(A, al_cons(al_cdr(X), Rem), Best);
            false -> case is_atom(A) of
                true -> xa_umac_max_mg_spine(al_cdr(X), Rem, xa_umac_max_mg_sym(A, Best));
                false -> case (is_tuple(A) andalso element(1, A) =:= al_vec) of
                    true -> xa_umac_max_mg_spine(al_cdr(X), xa_umac_push_vec(A, 0, al_len(A), Rem), Best);
                    false -> xa_umac_max_mg_spine(al_cdr(X), Rem, Best)
                end
            end
        end;
        false -> case is_atom(X) of
            true -> xa_umac_max_mg_loop(Rem, xa_umac_max_mg_sym(X, Best));
            false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                true -> xa_umac_max_mg_loop(xa_umac_push_vec(X, 0, al_len(X), Rem), Best);
                false -> xa_umac_max_mg_loop(Rem, Best)
            end
        end
    end.

%% Find the highest numeric `__mg_<id>_*` gensym id already present in user source so fresh gensyms never collide.
xa_umac_max_mg_loop(Stk, Best) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Best;
        false -> xa_umac_max_mg_spine(al_car(Stk), al_cdr(Stk), Best)
    end.

%% Collect unique `__mg_<id>_*` symbol names across an AST so cross-wave/batch hygiene checks detect derived collisions.
xa_umac_mg_uniq_loop(Stk, Seen, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> Raw = al_str(X),
                N = al_len(Raw),
                case ((N > 6) andalso (al_at(Raw, 0) =:= 95) andalso (al_at(Raw, 1) =:= 95)) of
                    true ->
                        S = string:lowercase(Raw),
                        V = case (al_sub(S, 0, 5) =:= "__mg_") of
                            true -> xa_umac_parse_mg_id_loop(S, 5, N, 0);
                            false -> -1
                        end,
                        case ((V >= 0) andalso al_null(xa_sb_has_p(S, Seen))) of
                            true -> xa_umac_mg_uniq_loop(Rem, xa_avl_put(S, true, Seen), al_cons(S, Acc));
                            false -> xa_umac_mg_uniq_loop(Rem, Seen, Acc)
                        end;
                    false -> xa_umac_mg_uniq_loop(Rem, Seen, Acc)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_umac_mg_uniq_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Seen, Acc);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xa_umac_mg_uniq_loop(xa_umac_push_vec(X, 0, al_len(X), Rem), Seen, Acc);
                        false -> xa_umac_mg_uniq_loop(Rem, Seen, Acc)
                    end
                end
            end
    end.

%% Insert a list of string keys into an AVL set for deduplicating gensym seed lists across batches.
xa_umac_list_to_avl(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_umac_list_to_avl(al_cdr(Xs), xa_avl_put(al_car(Xs), true, Acc))
    end.

%% Collect all literal `__mg_<id>_*` symbol names embedded inside a `defmacro` body so hygiene checks allow them.
xa_umac_mg_ids_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> Raw = al_str(X),
                N = al_len(Raw),
                case ((N > 6) andalso (al_at(Raw, 0) =:= 95) andalso (al_at(Raw, 1) =:= 95)) of
                    true ->
                        S = string:lowercase(Raw),
                        V = case (al_sub(S, 0, 5) =:= "__mg_") of
                            true -> xa_umac_parse_mg_id_loop(S, 5, N, 0);
                            false -> -1
                        end,
                        xa_umac_mg_ids_loop(
                            Rem,
                            case (V >= 0) of
                                true -> al_cons(S, Acc);
                                false -> Acc
                            end
                        );
                    false -> xa_umac_mg_ids_loop(Rem, Acc)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_umac_mg_ids_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Acc);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xa_umac_mg_ids_loop(xa_umac_push_vec(X, 0, al_len(X), Rem), Acc);
                        false -> xa_umac_mg_ids_loop(Rem, Acc)
                    end
                end
            end
    end.

%% Index generated `<struct>-<field>` and `<struct>-with-<field>` helper names back to their defining `struct` form (a
%% dotted field list stops the walk; `xa-mac-validate-fields` reports it after expansion).
xa_umac_add_struct_ops(Sname, Fields, F, Hmap) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Hmap;
        false ->
            Fl = al_car(Fields),
            Fn = string:lowercase(al_str(case (is_list(Fl) andalso Fl =/= []) of
    true -> al_car(Fl);
    false -> Fl
end)),
            _Th1 = Hmap,
            _Th2 = xa_avl_put((Sname ++ ("-" ++ Fn)), F, _Th1),
            _Th3 = xa_avl_put((Sname ++ ("-with-" ++ Fn)), F, _Th2),
            xa_umac_add_struct_ops(Sname, al_cdr(Fields), F, _Th3)
    end.

%% Index generated ADT constructor variant names back to their defining `data` form.
xa_umac_add_data_ops(Vars, F, Hmap) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Hmap;
        false ->
            V = al_car(Vars),
            Vn = string:lowercase(al_str(case (is_list(V) andalso V =/= []) of
    true -> al_car(V);
    false -> V
end)),
            H1 = xa_avl_put(Vn, F, Hmap),
            xa_umac_add_data_ops(al_cdr(Vars), F, H1)
    end.

%% Record a struct/data generated op name in `harity` as `-1` (idempotent on existing `-1`, nil on helper collision).
% local
xa_umac_fev_put_op(Harity, Nm) ->
    case (Harity =:= nil orelse Harity =:= []) of
        true -> nil;
        false -> case maps:is_key(Nm, Harity) of
            true -> case (maps:get(Nm, Harity, nil) =:= -1) of
                true -> Harity;
                false -> nil
            end;
            false -> al_put(Harity, Nm, -1)
        end
    end.

%% Collect lowercase symbol names of proper list `xs`, returning `(t . names)` or `nil` on non-symbol or dotted input.
% local
xa_umac_fev_sym_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> xa_umac_fev_sym_list(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc));
            false -> nil
        end
    end.

%% Record generated `<pfx>-<field>` (and `<pfx>-with-<field>` when `with-p`) op names from field list `fs` as `-1`.
% local
xa_umac_fev_add_fops(Pfx, Fs, WithP, Harity) ->
    case ((Harity =:= nil orelse Harity =:= []) orelse (Fs =:= nil orelse Fs =:= [])) of
        true -> Harity;
        false -> case (not (is_list(Fs) andalso Fs =/= [])) of
            true -> nil;
            false -> Fl = al_car(Fs),
            Fsym = case (is_list(Fl) andalso Fl =/= []) of
                true -> al_car(Fl);
                false -> Fl
            end,
            case ((not is_atom(Fsym)) orelse (Fsym =:= nil orelse Fsym =:= [])) of
                true -> nil;
                false ->
                    Fn = string:lowercase(al_str(Fsym)),
                    H1 = xa_umac_fev_put_op(Harity, (Pfx ++ ("-" ++ Fn))),
                    xa_umac_fev_add_fops(
                        Pfx,
                        al_cdr(Fs),
                        WithP,
                        case al_truthy(WithP) of
                            true -> xa_umac_fev_put_op(H1, (Pfx ++ ("-with-" ++ Fn)));
                            false -> H1
                        end
                    )
            end
        end
    end.

%% Record generated `<variant>`, `<variant>-p`, and `<variant>-<field>` op names for ADT variants `vs` as `-1`.
% local
xa_umac_fev_add_dvars(Vs, Harity) ->
    case ((Harity =:= nil orelse Harity =:= []) orelse (Vs =:= nil orelse Vs =:= [])) of
        true -> Harity;
        false -> case (not (is_list(Vs) andalso Vs =/= [])) of
            true -> nil;
            false -> V = al_car(Vs),
            Vsym = case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> V
            end,
            case ((not is_atom(Vsym)) orelse (Vsym =:= nil orelse Vsym =:= [])) of
                true -> nil;
                false ->
                    Vn = string:lowercase(al_str(Vsym)),
                    H1 = xa_umac_fev_put_op(xa_umac_fev_put_op(Harity, Vn), (Vn ++ "-p")),
                    xa_umac_fev_add_dvars(
                        al_cdr(Vs),
                        case (is_list(V) andalso V =/= []) of
                            true -> xa_umac_fev_add_fops(Vn, al_cdr(V), nil, H1);
                            false -> H1
                        end
                    )
            end
        end
    end.

%% Record generated op names of a `struct`/`defstruct`/`data`/`type` helper declaration into `harity` as `-1`,
%% ensuring direct host macro evaluation fails closed to the sandbox whenever a macro calls or shadows them.
xa_umac_fev_add_tdecl(Hhd, Hf, Harity) ->
    case (Hhd =:= "type") of
        true -> Harity;
        false -> case (not (al_pairp(al_cdr(Hf)) andalso al_truthy(xa_proper_list_p(Hf)))) of
            true -> nil;
            false -> Hdr = al_nth(1, Hf),
            Tsym = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> al_car(Hdr);
                false -> Hdr
            end,
            case ((not is_atom(Tsym)) orelse (Tsym =:= nil orelse Tsym =:= [])) of
                true -> nil;
                false ->
                    Tn = string:lowercase(al_str(Tsym)),
                    case (Hhd =:= "data") of
                        true ->
                            case al_pairp(al_cdr(al_cdr(Hf))) of
                                true -> xa_umac_fev_add_dvars(al_cdr(al_cdr(Hf)), xa_umac_fev_put_op(Harity, (Tn ++ "-p")));
                                false -> nil
                            end;
                        false ->
                            Tps = case (is_list(Hdr) andalso Hdr =/= []) of
                                true -> xa_umac_fev_sym_list(al_cdr(Hdr), nil);
                                false -> [true]
                            end,
                            case (Tps =:= nil orelse Tps =:= []) of
                                true -> nil;
                                false ->
                                    Fs = xa_mac_struct_fields_in_with(Hf, nil, xa_str_list_to_avl(al_cdr(Tps), nil)),
                                    Mp = xa_split_mod_prefix(Tn),
                                    Mknm = (al_car(Mp) ++ ("make-" ++ al_cdr(Mp))),
                                    H1 = xa_umac_fev_put_op(xa_umac_fev_put_op(Harity, Mknm), (Tn ++ "-p")),
                                    xa_umac_fev_add_fops(Tn, Fs, true, H1)
                            end
                    end
            end
        end
    end.

%% Index pure top-level `def`/`struct`/`data` definitions into value and type maps so macro waves pull only needed helpers.
xa_umac_index_helpers_in(Forms, Vmap, Tmap, AllowPre) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Vmap, Tmap);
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
                        Nm = string:lowercase(al_str(xa_def_hdr_name(al_nth(1, F)))),
                        case (al_truthy(al_nth(2, Sig)) orelse al_truthy(xa_umac_xam_bad_p(Nm, AllowPre))) of
                            true -> xa_umac_index_helpers_in(al_cdr(Forms), Vmap, Tmap, AllowPre);
                            false -> xa_umac_index_helpers_in(al_cdr(Forms), xa_avl_put(Nm, F, Vmap), Tmap, AllowPre)
                        end;
                        false -> case ((Hn =:= "type") andalso
                            (xa_list_len(F) =:= 3) andalso
                            (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                            true -> Hinfo = xa_parse_type_hdr(al_nth(1, F), "Type error"),
                            Tn = al_nth(0, Hinfo),
                            case al_truthy(xa_umac_xam_bad_p(Tn, AllowPre)) of
                                true -> xa_umac_index_helpers_in(al_cdr(Forms), Vmap, Tmap, AllowPre);
                                false -> xa_umac_index_helpers_in(al_cdr(Forms), Vmap, xa_avl_put(Tn, F, Tmap), AllowPre)
                            end;
                            false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct")) andalso
                                (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                                true -> Hinfo_1 = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                                Sn = al_nth(0, Hinfo_1),
                                case al_truthy(xa_umac_xam_bad_p(Sn, AllowPre)) of
                                    true -> xa_umac_index_helpers_in(al_cdr(Forms), Vmap, Tmap, AllowPre);
                                    false ->
                                        Tpset = xa_str_list_to_avl(al_nth(2, Hinfo_1), nil),
                                        Fields = xa_mac_struct_fields_in_with(F, nil, Tpset),
                                        Mp = xa_split_mod_prefix(Sn),
                                        Mknm = (al_car(Mp) ++ ("make-" ++ al_cdr(Mp))),
                                        V1 = xa_avl_put(Mknm, F, xa_avl_put((Sn ++ "-p"), F, Vmap)),
                                        V2 = xa_umac_add_struct_ops(Sn, Fields, F, V1),
                                        T1 = xa_avl_put(Sn, F, Tmap),
                                        xa_umac_index_helpers_in(al_cdr(Forms), V2, T1, AllowPre)
                                end;
                                false -> case ((Hn =:= "data") andalso
                                    (xa_list_len(F) >= 3) andalso
                                    (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                                    true -> Hinfo_2 = xa_parse_type_hdr(al_nth(1, F), "Data error"),
                                    Tn_1 = al_nth(0, Hinfo_2),
                                    case al_truthy(xa_umac_xam_bad_p(Tn_1, AllowPre)) of
                                        true -> xa_umac_index_helpers_in(al_cdr(Forms), Vmap, Tmap, AllowPre);
                                        false ->
                                            V1_1 = xa_avl_put((Tn_1 ++ "-p"), F, Vmap),
                                            V2_1 = xa_umac_add_data_ops(al_cdr(al_cdr(F)), F, V1_1),
                                            T1_1 = xa_avl_put(Tn_1, F, Tmap),
                                            xa_umac_index_helpers_in(al_cdr(Forms), V2_1, T1_1, AllowPre)
                                    end;
                                    false -> xa_umac_index_helpers_in(al_cdr(Forms), Vmap, Tmap, AllowPre)
                                end
                            end
                        end
                    end;
                false -> xa_umac_index_helpers_in(al_cdr(Forms), Vmap, Tmap, AllowPre)
            end
    end.

%% Add one parameter or binding symbol (ignoring `&rest`) into a lexical-shadowing AVL set for macro dependency analysis.
xa_umac_bind_one_avl(P, Lex) ->
    S = case (is_list(P) andalso P =/= []) of
        true -> al_car(P);
        false -> P
    end,
    case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
        true ->
            Sn = string:lowercase(al_str(S)),
            case (Sn =:= "&rest") of
                true -> Lex;
                false -> xa_avl_put(Sn, true, Lex)
            end;
        false -> Lex
    end.

%% Add all parameters from a proper or dotted parameter list into a lexical-shadowing AVL set.
xa_umac_bind_ps_avl(Ps, Lex) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Lex;
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> xa_umac_bind_ps_avl(al_cdr(Ps), xa_umac_bind_one_avl(al_car(Ps), Lex));
            false -> xa_umac_bind_one_avl(Ps, Lex)
        end
    end.

%% Extract pattern-bound variable names (excluding `_`/`nil`/`t`, handling `record` puns/defaults and `(: p T)`)
%% from `match`/`recv-match`/`if-match`/`when-match` patterns into a shadowing AVL set.
xa_umac_pat_lex_avl(Stk, Lex) ->
    xa_mod_pat_bind_loop(Stk, Lex).

%% Shadowing set of one clause pattern: a bare top-level `else` catch-all binds nothing (matching
%% `xa-mac-norm-top-else`); any other pattern contributes every variable it binds, nested `else` included.
xa_umac_clause_pat_lex_avl(Pat, Lex) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> Lex;
        false -> xa_umac_pat_lex_avl([Pat], Lex)
    end.

%% Push a proper or dotted list of expressions paired with a lexical-shadowing set onto the symbol-scanner worklist.
xa_umac_push_lex_list(Xs, Lex, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_umac_push_lex_list(al_cdr(Xs), Lex, al_cons(al_cons(al_car(Xs), Lex), Stk));
            false -> al_cons(al_cons(Xs, Lex), Stk)
        end
    end.

%% Walk a `quasiquote` template tracking nesting depth and queue only evaluated `unquote`/`unquote-splicing` expressions.
xa_umac_push_qq_unq(Stk, Lex, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Out;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_car(It),
            D = al_cdr(It),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_umac_push_qq_unq(Rem, Lex, Out);
                false ->
                    Hd = al_car(E),
                    Tl = al_cdr(E),
                    case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                        true -> xa_umac_push_qq_unq(xa_chk_push_qq_list(Tl, D, Rem), Lex, Out);
                        false -> case (is_atom(Hd) andalso
                            ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                                (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                            (is_list(Tl) andalso Tl =/= []) andalso
                            al_null(al_cdr(Tl))) of
                            true -> case (D =:= 0) of
                                true -> xa_umac_push_qq_unq(Rem, Lex, al_cons(al_cons(al_car(Tl), Lex), Out));
                                false -> xa_umac_push_qq_unq(al_cons(al_cons(al_car(Tl), (D - 1)), Rem), Lex, Out)
                            end;
                            false -> case (is_atom(Hd) andalso
                                (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                                (is_list(Tl) andalso Tl =/= []) andalso
                                al_null(al_cdr(Tl))) of
                                true -> xa_umac_push_qq_unq(al_cons(al_cons(al_car(Tl), (D + 1)), Rem), Lex, Out);
                                false -> xa_umac_push_qq_unq([al_cons(Hd, D) | al_cons(al_cons(Tl, D), Rem)], Lex, Out)
                            end
                        end
                    end
            end
    end.

%% Queue `let`/`let*`/`par-let` binding RHSs with appropriate shadowing and return the extended body lexical set.
xa_umac_scan_let_bnds(Bnds, Lex, Blex, IsSt, Stk) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(Stk, Blex);
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true ->
                    S1 = al_cons(al_cons(al_nth(1, B), case al_truthy(IsSt) of
    true -> Blex;
    false -> Lex
end), Stk),
                    Nb = xa_umac_bind_one_avl(al_car(B), Blex),
                    xa_umac_scan_let_bnds(al_cdr(Bnds), Lex, Nb, IsSt, S1);
                false ->
                    Nb_1 = case (is_list(B) andalso B =/= []) of
                        true -> xa_umac_bind_one_avl(al_car(B), Blex);
                        false -> xa_umac_bind_one_avl(B, Blex)
                    end,
                    xa_umac_scan_let_bnds(al_cdr(Bnds), Lex, Nb_1, IsSt, Stk)
            end
    end.

%% Queue all `case` clause bodies (skipping datum heads) for macro-helper reachability scanning.
xa_umac_scan_case_cls(Cls, Lex, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_umac_scan_case_cls(al_cdr(Cls), Lex, xa_umac_push_lex_list(al_cdr(Cl), Lex, Stk));
                false -> xa_umac_scan_case_cls(al_cdr(Cls), Lex, Stk)
            end
    end.

%% Queue non-builtin constructor heads appearing inside `match` patterns so their defining `data`/`struct` forms are pulled in.
xa_umac_push_pat_ctors(Pstk, Lex, Stk) ->
    case (Pstk =:= nil orelse Pstk =:= []) of
        true -> Stk;
        false ->
            P = al_car(Pstk),
            Rem = al_cdr(Pstk),
            case al_null((is_list(P) andalso P =/= [])) of
                true -> xa_umac_push_pat_ctors(Rem, Lex, Stk);
                false ->
                    Hd = al_car(P),
                    case al_null(is_atom(Hd)) of
                        true -> xa_umac_push_pat_ctors(Rem, Lex, Stk);
                        false ->
                            Hn = string:lowercase(al_str(Hd)),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_umac_push_pat_ctors(Rem, Lex, Stk);
                                false -> case ((Hn =:= "or") orelse
                                    (Hn =:= "cons") orelse
                                    (Hn =:= "list") orelse
                                    (Hn =:= "vec") orelse
                                    (Hn =:= "and") orelse
                                    (Hn =:= "as")) of
                                    true -> xa_umac_push_pat_ctors(xa_mod_push_any(al_cdr(P), Rem), Lex, Stk);
                                    false -> xa_umac_push_pat_ctors(xa_mod_push_any(al_cdr(P), Rem), Lex, al_cons(al_cons(Hd, Lex), Stk))
                                end
                            end
                    end
            end
    end.

%% Queue `match`/`recv-match` clause patterns, `:after` timeouts, and bodies with pattern-bound variables shadowed.
xa_umac_scan_match_cls(Cls, Isrecv, Lex, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_umac_scan_match_cls(al_cdr(Cls), Isrecv, Lex, Stk);
                false ->
                    Pat = al_car(Cl),
                    Crem = al_cdr(Cl),
                    case (al_truthy(Isrecv) andalso
                        (is_list(Pat) andalso Pat =/= []) andalso
                        is_atom(al_car(Pat)) andalso
                        (string:lowercase(al_str(al_car(Pat))) =:= ":after") andalso
                        al_pairp(al_cdr(Pat))) of
                        true ->
                            xa_umac_scan_match_cls(
                                al_cdr(Cls),
                                Isrecv,
                                Lex,
                                al_cons(al_cons(al_nth(1, Pat), Lex), xa_umac_push_lex_list(Crem, Lex, Stk))
                            );
                        false ->
                            Nlex = xa_umac_clause_pat_lex_avl(Pat, Lex),
                            _Th1 = xa_umac_push_lex_list(xa_mpat_dflt_exprs(Pat), Lex, xa_umac_push_lex_list(Crem, Nlex, Stk)),
                            _Th2 = xa_umac_push_pat_ctors([Pat], Lex, _Th1),
                            xa_umac_scan_match_cls(al_cdr(Cls), Isrecv, Lex, _Th2)
                    end
            end
    end.

%% Queue `if-some`/`when-some` sequential initializers, then/body forms under new binders, and optional else under `lex`.
% local
xa_umac_scan_some(Hn, Args, Lex, Rem) ->
    Spec = al_car(Args),
    Bs = case ((is_list(Spec) andalso Spec =/= []) andalso is_atom(al_car(Spec))) of
        true -> [Spec];
        false -> Spec
    end,
    Pr = xa_umac_scan_let_bnds(Bs, Lex, Lex, true, Rem),
    Rest = al_cdr(Args),
    case (Hn =:= "if-some") of
        true ->
            S1 = case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
                true -> al_cons(al_cons(al_nth(1, Rest), Lex), al_car(Pr));
                false -> al_car(Pr)
            end,
            case (is_list(Rest) andalso Rest =/= []) of
                true -> al_cons(al_cons(al_car(Rest), al_cdr(Pr)), S1);
                false -> S1
            end;
        false -> xa_umac_push_lex_list(Rest, al_cdr(Pr), al_car(Pr))
    end.

%% Queue `if-match`/`when-match` scrutinee, record defaults, pattern ctors, then/body under pattern binders, and optional else.
% local
xa_umac_scan_ifmatch(Hn, Args, Lex, Rem) ->
    Pat = al_car(Args),
    Scr = al_nth(1, Args),
    Rest = al_cdr(al_cdr(Args)),
    Nlex = xa_mod_pat_bind_loop([Pat], Lex),
    S0 = case (Hn =:= "if-match") of
        true ->
            S1 = case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
                true -> al_cons(al_cons(al_nth(1, Rest), Lex), Rem);
                false -> Rem
            end,
            case (is_list(Rest) andalso Rest =/= []) of
                true -> al_cons(al_cons(al_car(Rest), Nlex), S1);
                false -> S1
            end;
        false -> xa_umac_push_lex_list(Rest, Nlex, Rem)
    end,
    al_cons(al_cons(Scr, Lex), xa_umac_push_pat_ctors([Pat], Lex, xa_umac_push_lex_list(xa_mpat_dflt_exprs(Pat), Lex, S0))).

%% Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`) for helper reachability.
xa_umac_scan_eval_syms(Stk, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Out;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_car(It),
            Lex = al_cdr(It),
            case is_atom(E) of
                true -> Sn = string:lowercase(al_str(E)),
                case (not al_null(xa_avl_get(Sn, Lex))) of
                    true -> xa_umac_scan_eval_syms(Rem, Out);
                    false -> xa_umac_scan_eval_syms(Rem, al_cons(Sn, Out))
                end;
                false -> case al_null((is_list(E) andalso E =/= [])) of
                    true -> xa_umac_scan_eval_syms(Rem, Out);
                    false -> case al_null(is_atom(al_car(E))) of
                        true -> xa_umac_scan_eval_syms(xa_umac_push_lex_list(E, Lex, Rem), Out);
                        false -> Hd = al_car(E),
                        Args = al_cdr(E),
                        Hn = string:lowercase(al_str(al_car(E))),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> xa_umac_scan_eval_syms(Rem, Out);
                            false -> case ((Hn =:= "quasiquote") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_null(al_cdr(Args))) of
                                true -> xa_umac_scan_eval_syms(xa_umac_push_qq_unq([al_cons(al_car(Args), 0)], Lex, Rem), Out);
                                false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                    (is_list(Args) andalso Args =/= [])) of
                                    true -> Pr = xa_umac_scan_let_bnds(al_car(Args), Lex, Lex, (Hn =:= "let*"), Rem),
                                    xa_umac_scan_eval_syms(xa_umac_push_lex_list(al_cdr(Args), al_cdr(Pr), al_car(Pr)), Out);
                                    false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args))) of
                                        true -> Nlex = xa_umac_bind_ps_avl(al_car(Args), Lex),
                                        xa_umac_scan_eval_syms(
                                            al_cons(al_cons(al_nth(1, Args), Lex), xa_umac_push_lex_list(al_cdr(al_cdr(Args)), Nlex, Rem)),
                                            Out
                                        );
                                        false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> Nlex_1 = xa_umac_bind_ps_avl(al_car(Args), Lex),
                                            xa_umac_scan_eval_syms(xa_umac_push_lex_list(al_cdr(Args), Nlex_1, Rem), Out);
                                            false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> xa_umac_scan_eval_syms(
                                                    al_cons(al_cons(al_car(Args), Lex), xa_umac_scan_case_cls(al_cdr(Args), Lex, Rem)),
                                                    Out
                                                );
                                                false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                                    true -> xa_umac_scan_eval_syms(
                                                        al_cons(al_cons(al_car(Args), Lex), xa_umac_scan_match_cls(al_cdr(Args), nil, Lex, Rem)),
                                                        Out
                                                    );
                                                    false -> case (Hn =:= "recv-match") of
                                                        true -> xa_umac_scan_eval_syms(xa_umac_scan_match_cls(Args, true, Lex, Rem), Out);
                                                        false -> case (al_truthy(xa_str_in(Hn, "if-some", "when-some")) andalso (is_list(Args) andalso Args =/= [])) of
                                                            true -> xa_umac_scan_eval_syms(xa_umac_scan_some(Hn, Args, Lex, Rem), Out);
                                                            false -> case (al_truthy(xa_str_in(Hn, "if-match", "when-match")) andalso
                                                                (is_list(Args) andalso Args =/= []) andalso
                                                                al_pairp(al_cdr(Args))) of
                                                                true -> xa_umac_scan_eval_syms(xa_umac_scan_ifmatch(Hn, Args, Lex, Rem), Out);
                                                                false -> xa_umac_scan_eval_syms(al_cons(al_cons(Hd, Lex), xa_umac_push_lex_list(Args, Lex, Rem)), Out)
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

%% Collect all symbols appearing anywhere (including inside quotes/types/vectors) in an AST subtree.
xa_umac_all_syms_loop(Stk, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Out;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> xa_umac_all_syms_loop(Rem, al_cons(string:lowercase(al_str(E)), Out));
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xa_umac_all_syms_loop([al_car(E) | al_cons(al_cdr(E), Rem)], Out);
                    false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                        true -> xa_umac_all_syms_loop(xa_umac_push_vec(E, 0, al_len(E), Rem), Out);
                        false -> xa_umac_all_syms_loop(Rem, Out)
                    end
                end
            end
    end.

%% Tag symbol names with `t` (type-namespace lookup) for the macro helper reachability worklist.
xa_umac_tag_type_syms(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false -> xa_umac_tag_type_syms(al_cdr(Syms), al_cons(al_cons(true, al_car(Syms)), Acc))
    end.

%% Tag symbol names with `nil` (value-namespace lookup) for the macro helper reachability worklist.
xa_umac_tag_val_syms(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false -> xa_umac_tag_val_syms(al_cdr(Syms), al_cons(al_cons(nil, al_car(Syms)), Acc))
    end.

%% Collect type-namespace symbols referenced in a `struct` definition's field annotations.
xa_umac_struct_field_type_syms(Fields, Acc) ->
    case al_null((is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            Fl = al_car(Fields),
            case ((is_list(Fl) andalso Fl =/= []) andalso al_pairp(al_cdr(Fl))) of
                true ->
                    xa_umac_struct_field_type_syms(
                        al_cdr(Fields),
                        xa_umac_tag_type_syms(xa_umac_all_syms_loop([al_nth(1, Fl)], nil), Acc)
                    );
                false -> xa_umac_struct_field_type_syms(al_cdr(Fields), Acc)
            end
    end.

%% Collect type-namespace symbols referenced in a `data` ADT's variant field annotations.
xa_umac_data_var_type_syms(Vars, Acc) ->
    case al_null((is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            case ((is_list(V) andalso V =/= []) andalso al_pairp(al_cdr(V))) of
                true -> xa_umac_data_var_type_syms(al_cdr(Vars), xa_umac_struct_field_type_syms(al_cdr(V), Acc));
                false -> xa_umac_data_var_type_syms(al_cdr(Vars), Acc)
            end
    end.

%% Collect type-namespace symbols referenced in a function's parameter type annotations.
xa_umac_param_type_syms(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true ->
                    xa_umac_param_type_syms(
                        al_cdr(Ps),
                        xa_umac_tag_type_syms(xa_umac_all_syms_loop([al_nth(1, P)], nil), Acc)
                    );
                false -> xa_umac_param_type_syms(al_cdr(Ps), Acc)
            end
    end.

%% Queue parameter refinement-predicate expressions so helpers they invoke are pulled into the macro sandbox.
xa_umac_param_ref_evals(Ps, Lex, Stk) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                true -> xa_umac_param_ref_evals(al_cdr(Ps), Lex, al_cons(al_cons(al_nth(2, P), Lex), Stk));
                false -> xa_umac_param_ref_evals(al_cdr(Ps), Lex, Stk)
            end
    end.

%% Check whether a return type annotation carries a refinement predicate.
xa_umac_ret_ref_p(Rt) ->
    (not al_null(al_cdr(xa_split_ret_refinement_in(Rt, nil, nil)))).

%% Collect type-namespace symbols referenced inside a return-type annotation.
xa_umac_ret_type_syms(Rt, Acc) ->
    xa_umac_tag_type_syms(xa_umac_all_syms_loop([Rt], nil), Acc).

%% Queue a return-type refinement predicate (with `result` shadowed) for macro helper reachability.
xa_umac_ret_ref_evals(Rt, Lex, Stk) ->
    case al_truthy(xa_umac_ret_ref_p(Rt)) of
        true -> al_cons(al_cons(al_nth(1, Rt), xa_avl_put("result", true, Lex)), Stk);
        false -> Stk
    end.

%% Filter symbols down to ADT constructors so `data` definitions referenced in macro/helper bodies are pulled in.
xa_umac_filter_data_syms(Syms, Vmap, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Syms),
            Hit = xa_avl_get(Nm, Vmap),
            case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                al_pairp(al_cdr(Hit)) andalso
                is_atom(al_car(al_cdr(Hit))) andalso
                (string:lowercase(al_str(al_car(al_cdr(Hit)))) =:= "data")) of
                true -> xa_umac_filter_data_syms(al_cdr(Syms), Vmap, al_cons(al_cons(nil, Nm), Acc));
                false -> xa_umac_filter_data_syms(al_cdr(Syms), Vmap, Acc)
            end
    end.

%% Gather type-annotation, refinement-predicate, and ADT-constructor dependencies of a reachable macro helper form.
xa_umac_helper_extra_syms(Hf, Vmap) ->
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
                    xa_umac_filter_data_syms(xa_umac_all_syms_loop([Hbody], nil), Vmap, Rsyms);
                    false -> nil
                end
            end
        end
    end.

%% Transitive reachability closure finding all pure `def`/`struct`/`data` helpers needed by a macro (failing if it depends on an unexpanded macro).
xa_umac_reach_loop(Todo, Vmap, Tmap, AllMset, Vseen, Tseen, FormsAcc) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> al_cons(true, FormsAcc);
        false ->
            It = al_car(Todo),
            IsTreq = al_car(It),
            Nm = al_cdr(It),
            Rem = al_cdr(Todo),
            case al_truthy(IsTreq) of
                true -> case (not al_null(xa_avl_get(Nm, Tseen))) of
                    true -> xa_umac_reach_loop(Rem, Vmap, Tmap, AllMset, Vseen, Tseen, FormsAcc);
                    false ->
                        Hit = xa_avl_get(Nm, Tmap),
                        case (Hit =:= nil orelse Hit =:= []) of
                            true -> xa_umac_reach_loop(Rem, Vmap, Tmap, AllMset, Vseen, xa_avl_put(Nm, true, Tseen), FormsAcc);
                            false ->
                                Hf = al_cdr(Hit),
                                Hnm0 = string:lowercase(al_str(case al_pairp(al_nth(1, Hf)) of
    true -> al_car(al_nth(1, Hf));
    false -> al_nth(1, Hf)
end)),
                                Already = (not al_null(xa_avl_get(Hnm0, Tseen))),
                                Tseen1 = xa_avl_put(Nm, true, xa_avl_put(Hnm0, true, Tseen)),
                                Facc1 = case al_truthy(Already) of
                                    true -> FormsAcc;
                                    false -> al_cons(Hf, FormsAcc)
                                end,
                                Hsyms = case al_truthy(Already) of
                                    true -> nil;
                                    false -> xa_umac_helper_extra_syms(Hf, Vmap)
                                end,
                                xa_umac_reach_loop(xa_rev_prepend(Hsyms, Rem), Vmap, Tmap, AllMset, Vseen, Tseen1, Facc1)
                        end
                end;
                false -> case (not al_null(xa_avl_get(Nm, AllMset))) of
                    true -> [nil];
                    false -> case (not al_null(xa_avl_get(Nm, Vseen))) of
                        true -> xa_umac_reach_loop(Rem, Vmap, Tmap, AllMset, Vseen, Tseen, FormsAcc);
                        false -> Hit_1 = xa_avl_get(Nm, Vmap),
                        case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                            true -> xa_umac_reach_loop(Rem, Vmap, Tmap, AllMset, xa_avl_put(Nm, true, Vseen), Tseen, FormsAcc);
                            false ->
                                Hf_1 = al_cdr(Hit_1),
                                Hhd = string:lowercase(al_str(al_car(Hf_1))),
                                IsType = ((Hhd =:= "struct") orelse
                                    (Hhd =:= "defstruct") orelse
                                    (Hhd =:= "data") orelse
                                    (Hhd =:= "type")),
                                Hnm0_1 = string:lowercase(al_str(case al_pairp(al_nth(1, Hf_1)) of
    true -> al_car(al_nth(1, Hf_1));
    false -> al_nth(1, Hf_1)
end)),
                                Vseen1 = case al_truthy(IsType) of
                                    true -> xa_avl_put(Nm, true, Vseen);
                                    false -> xa_avl_put(Nm, true, xa_avl_put(Hnm0_1, true, Vseen))
                                end,
                                Tseen1_1 = case al_truthy(IsType) of
                                    true -> xa_avl_put(Hnm0_1, true, Tseen);
                                    false -> Tseen
                                end,
                                Already_1 = case al_truthy(IsType) of
                                    true -> (not al_null(xa_avl_get(Hnm0_1, Tseen)));
                                    false -> (not al_null(xa_avl_get(Hnm0_1, Vseen)))
                                end,
                                Facc1_1 = case al_truthy(Already_1) of
                                    true -> FormsAcc;
                                    false -> al_cons(Hf_1, FormsAcc)
                                end,
                                IsDef = ((Hhd =:= "def") orelse
                                    (Hhd =:= "defun") orelse
                                    (Hhd =:= "def-") orelse
                                    (Hhd =:= "defun-local")),
                                Hbody = case (al_truthy(IsDef) andalso (Already_1 =:= nil orelse Already_1 =:= [])) of
                                    true -> al_nth(4, xa_split_defun_sig(al_cdr(al_cdr(al_cdr(Hf_1)))));
                                    false -> nil
                                end,
                                Hlex = case (al_truthy(IsDef) andalso (Already_1 =:= nil orelse Already_1 =:= [])) of
                                    true -> xa_umac_bind_ps_avl(al_nth(2, Hf_1), nil);
                                    false -> nil
                                end,
                                Hsyms0 = case al_truthy(Already_1) of
                                    true -> nil;
                                    false -> xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(Hbody, Hlex, nil), nil), nil)
                                end,
                                Hsyms1 = case (al_truthy(IsDef) andalso (Already_1 =:= nil orelse Already_1 =:= [])) of
                                    true -> xa_umac_filter_type_syms(xa_umac_all_syms_loop([Hbody], nil), Tmap, Hsyms0);
                                    false -> Hsyms0
                                end,
                                Hsyms_1 = case al_truthy(Already_1) of
                                    true -> nil;
                                    false -> xa_rev_prepend(xa_umac_helper_extra_syms(Hf_1, Vmap), Hsyms1)
                                end,
                                xa_umac_reach_loop(xa_rev_prepend(Hsyms_1, Rem), Vmap, Tmap, AllMset, Vseen1, Tseen1_1, Facc1_1)
                        end
                    end
                end
            end
    end.

%% Deduplicate reachable helper forms across multiple ready macros in the same expansion wave.
xa_umac_merge_helpers(Hfs, Hseen, Acc) ->
    case (Hfs =:= nil orelse Hfs =:= []) of
        true -> al_cons(Hseen, Acc);
        false ->
            Hf = al_car(Hfs),
            Hhd = string:lowercase(al_str(al_car(Hf))),
            IsType = ((Hhd =:= "struct") orelse
                (Hhd =:= "defstruct") orelse
                (Hhd =:= "data") orelse
                (Hhd =:= "type")),
            Hnm0 = string:lowercase(al_str(case al_pairp(al_nth(1, Hf)) of
    true -> al_car(al_nth(1, Hf));
    false -> al_nth(1, Hf)
end)),
            Vs = al_car(Hseen),
            Ts = al_cdr(Hseen),
            case al_truthy(IsType) of
                true -> case (not al_null(xa_avl_get(Hnm0, Ts))) of
                    true -> xa_umac_merge_helpers(al_cdr(Hfs), Hseen, Acc);
                    false -> xa_umac_merge_helpers(al_cdr(Hfs), al_cons(Vs, xa_avl_put(Hnm0, true, Ts)), al_cons(Hf, Acc))
                end;
                false -> case (not al_null(xa_avl_get(Hnm0, Vs))) of
                    true -> xa_umac_merge_helpers(al_cdr(Hfs), Hseen, Acc);
                    false -> xa_umac_merge_helpers(al_cdr(Hfs), al_cons(xa_avl_put(Hnm0, true, Vs), Ts), al_cons(Hf, Acc))
                end
            end
    end.

%% Validate and collect all top-level `defmacro` definitions, rejecting reserved names, duplicates, capability annotations, and bad params.
xa_umac_collect_macros(Forms, Mset, Macs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Mset, lists:reverse(Macs));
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
                                        xa_umac_collect_macros(al_cdr(Forms), xa_avl_put(Mnm, true, Mset), al_cons(F, Macs))
                                    end
                                end
                            end
                    end;
                false -> xa_umac_collect_macros(al_cdr(Forms), Mset, Macs)
            end
    end.

%% Filter symbol names against `tmap` so type aliases and structs referenced in `defmacro`/helper `let` bindings are pulled into the sandbox.
xa_umac_filter_type_syms(Syms, Tmap, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Syms),
            case (not al_null(xa_avl_get(Nm, Tmap))) of
                true -> xa_umac_filter_type_syms(al_cdr(Syms), Tmap, al_cons(al_cons(true, Nm), Acc));
                false -> xa_umac_filter_type_syms(al_cdr(Syms), Tmap, Acc)
            end
    end.

%% Partition active macros into those ready to compile now (no dependencies on unexpanded macros) and those deferred to later waves.
xa_umac_split_ready(Macs, AllMset, Vmap, Tmap, Ready, Defer, Hseen, Hacc) ->
    case (Macs =:= nil orelse Macs =:= []) of
        true -> [lists:reverse(Ready), lists:reverse(Defer), lists:reverse(Hacc)];
        false ->
            Mf = al_car(Macs),
            Body = al_cdr(al_cdr(al_cdr(Mf))),
            Mlex = xa_umac_bind_ps_avl(al_nth(2, Mf), nil),
            AllS = xa_umac_all_syms_loop([Body], nil),
            Bsyms0 = xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(Body, Mlex, nil), nil), nil),
            Bsyms1 = xa_umac_filter_data_syms(AllS, Vmap, Bsyms0),
            Bsyms = xa_umac_filter_type_syms(AllS, Tmap, Bsyms1),
            Rr = xa_umac_reach_loop(Bsyms, Vmap, Tmap, AllMset, nil, nil, nil),
            case al_null(al_car(Rr)) of
                true -> xa_umac_split_ready(al_cdr(Macs), AllMset, Vmap, Tmap, Ready, al_cons(Mf, Defer), Hseen, Hacc);
                false ->
                    Mg = xa_umac_merge_helpers(al_cdr(Rr), Hseen, Hacc),
                    xa_umac_split_ready(
                        al_cdr(Macs),
                        AllMset,
                        Vmap,
                        Tmap,
                        al_cons(Mf, Ready),
                        Defer,
                        al_car(Mg),
                        al_cdr(Mg)
                    )
            end
    end.

%% Generate `let` bindings extracting fixed and `&rest` macro arguments from `__xam_args` inside a compiled macro function.
xa_umac_build_bnds(Fixed, RestSym, Idx, Acc) ->
    case (Fixed =:= nil orelse Fixed =:= []) of
        true ->
            lists:reverse(case (RestSym =:= nil orelse RestSym =:= []) of
    true -> Acc;
    false -> al_cons([RestSym, ['__xam_drop', Idx, '__xam_args']], Acc)
end);
        false ->
            xa_umac_build_bnds(
                al_cdr(Fixed),
                RestSym,
                (Idx + 1),
                al_cons([al_car(Fixed), [nth, Idx, '__xam_args']], Acc)
            )
    end.

%% Lower one `defmacro` form into a sandbox-runnable `(def __xam_m<idx> (__xam_args __xam_mid) ...)` with arity check and gensym rewrite.
xa_umac_compile_one(Idx, Mf) ->
    Mname = string:lowercase(al_str(al_nth(1, Mf))),
    Ps = xa_umac_parse_params_loop(al_nth(2, Mf), nil, nil, Mname),
    Fixed = al_car(Ps),
    RestSym = al_cdr(Ps),
    Nfix = xa_list_len(Fixed),
    RawBody = al_cdr(al_cdr(al_cdr(Mf))),
    Body0 = case al_null(al_cdr(RawBody)) of
        true -> al_car(RawBody);
        false -> al_cons(progn, RawBody)
    end,
    Body1 = xa_umac_rw_gs_eval(Body0, nil, 0, nil),
    Bnds = xa_umac_build_bnds(Fixed, RestSym, 0, nil),
    Inner = case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Body1;
        false -> ['let', Bnds, Body1]
    end,
    Chk = case (RestSym =:= nil orelse RestSym =:= []) of
        true ->
            [
                'if',
                ['not', ['fx=', ['__xam_len', '__xam_args', 0], Nfix]],
                [error, ("Macro " ++ (Mname ++ (" expects " ++ (al_str(Nfix) ++ " arg(s)"))))],
                Inner
            ];
        false ->
            [
                'if',
                ['fx<', ['__xam_len', '__xam_args', 0], Nfix],
                [error, ("Macro " ++ (Mname ++ (" expects at least " ++ (al_str(Nfix) ++ " arg(s)"))))],
                Inner
            ]
    end,
    FnSym = al_sym(("__xam_m" ++ al_str(Idx))),
    [def, FnSym, ['__xam_args', '__xam_mid'], Chk].

%% The `(<sym> . <mod>)` pairs of every private module symbol of `privmap`, in key order.
xa_umac_priv_pairs(Ks, Privmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vh = xa_avl_get(al_car(Ks), Privmap),
            xa_umac_priv_pairs(
                al_cdr(Ks),
                Privmap,
                case ((not (Vh =:= nil orelse Vh =:= [])) andalso is_list(al_cdr(Vh))) of
                    true -> al_cons(al_cons(al_car(Ks), al_cdr(Vh)), Acc);
                    false -> Acc
                end
            )
    end.

%% True when a table key or value fits one `"\n<key>\t<value>"` line (it holds neither a newline nor a tab).
xa_umac_line_ok_p(S) ->
    ((string_find(S, "\n", 0) < 0) andalso (string_find(S, "\t", 0) < 0)).

%% Pack lookup pairs into `(lines . fallback)`: one `"\n<key>\t<value>\n..."` string (O(1) sandbox AST size) of the pairs a
%% line can hold and, in order, the exact quoted pairs of the rest (a `|...|` name with a newline or tab), so the maps
%% `__xam_tables` builds are exact for every name and a name can never forge another entry.
xa_umac_pack_tab(Pairs, Lines, Fb) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_cons(case (Lines =:= nil orelse Lines =:= []) of
    true -> "";
    false -> xa_join_rev(al_cons("\n", Lines))
end, lists:reverse(Fb));
        false -> case (al_truthy(xa_umac_line_ok_p(al_car(al_car(Pairs)))) andalso
            al_truthy(xa_umac_line_ok_p(al_cdr(al_car(Pairs))))) of
            true -> xa_umac_pack_tab(
                al_cdr(Pairs),
                [al_cdr(al_car(Pairs)) | ["\t" | [al_car(al_car(Pairs)) | al_cons("\n", Lines)]]],
                Fb
            );
            false -> xa_umac_pack_tab(al_cdr(Pairs), Lines, al_cons(al_car(Pairs), Fb))
        end
    end.

%% Collect lowercase names of `defmacro` forms appearing before `__xa_xao_unit_sep__` in an XAO prelude-prefixed wave.
xa_xao_before_sep_macs(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_xao_unit_sep__')) of
                true -> Acc;
                false -> case (al_truthy(xa_umac_form_is_defmacro_p(F)) andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_nth(1, F))) of
                    true -> xa_xao_before_sep_macs(al_cdr(Forms), xa_avl_put(string:lowercase(al_str(al_nth(1, F))), true, Acc));
                    false -> xa_xao_before_sep_macs(al_cdr(Forms), Acc)
                end
            end
    end.

%% Replace the `authcounts` slot of the first `__xa_mod_priv_meta` record in `forms` after ready macros consume their slots.
xa_mod_update_privmeta(Forms, Authcounts, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "__xa_mod_priv_meta") andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_cdr(al_cdr(F)))) of
                true ->
                    xa_append_fast(
                        lists:reverse(al_cons(['__xa_mod_priv_meta', al_nth(1, F), Authcounts], Acc)),
                        al_cdr(Forms)
                    );
                false -> xa_mod_update_privmeta(al_cdr(Forms), Authcounts, al_cons(F, Acc))
            end
    end.

%% The walker's lookup dispatchers over the packed tables `ptab` (private symbol -> module) and `mtab` (module macro ->
%% module) of xa-umac-pack-tab and the resolution entries `ral` (xa-umac-mres-table): the table data, `__xam_tables`
%% (three maps each batch builds once into slot 0 of its gensym-owner map via `__xam_gm0`; the third maps each module
%% to its name -> symbol map, which `__xam_mm` pairs with the module) and the O(1) exact, allocation-free
%% `__xam_priv_mod`, `__xam_mac_mod` and `__xam_mres_sym` (first occurrence of a key wins).
xa_umac_tbl_fns(Ptab, Mtab, Ral) ->
    [
        [def, '__xam_gm0', [gm], ['map-put', gm, 0, ['__xam_tables']]],
        [def, '__xam_mm', [m, gm], [cons, m, ['__xam_map_lk', [nth, 2, ['map-get', gm, 0]], m]]],
        [def, '__xam_ptbl', nil, al_car(Ptab)],
        [def, '__xam_pfb', nil, [quote, al_cdr(Ptab)]],
        [def, '__xam_mtbl', nil, al_car(Mtab)],
        [def, '__xam_mfb', nil, [quote, al_cdr(Mtab)]],
        [def, '__xam_ral', nil, [quote, Ral]],
        [
            def,
            '__xam_tables',
            nil,
            [
                list,
                ['__xam_al_map', ['__xam_pfb'], ['__xam_tbl_map', ['__xam_ptbl'], 0, ['make-map']]],
                ['__xam_al_map', ['__xam_mfb'], ['__xam_tbl_map', ['__xam_mtbl'], 0, ['make-map']]],
                ['__xam_rmap', ['__xam_ral'], ['make-map']]
            ]
        ],
        [
            def,
            '__xam_priv_mod',
            [s, gm],
            case ((al_len(al_car(Ptab)) =:= 0) andalso al_null(al_cdr(Ptab))) of
                true -> nil;
                false -> ['__xam_map_lk', [nth, 0, ['map-get', gm, 0]], s]
            end
        ],
        [
            def,
            '__xam_mac_mod',
            [h, gm],
            case ((al_len(al_car(Mtab)) =:= 0) andalso al_null(al_cdr(Mtab))) of
                true -> nil;
                false -> ['__xam_map_lk', [nth, 1, ['map-get', gm, 0]], h]
            end
        ],
        [
            def,
            '__xam_mres_sym',
            [mm, s],
            case (Ral =:= nil orelse Ral =:= []) of
                true -> nil;
                false -> ['if', [null, [cdr, mm]], nil, ['__xam_map_lk', [cdr, mm], s]]
            end
        ]
    ].

%% Compile a wave of ready macros plus the generated `__xam_is`, `__xam_call`, `__xam_defids`, `__xam_priv_mod`,
%% `__xam_mac_mod` and `__xam_mres_sym` (over the resolution entries `ral`, see xa-umac-mres-table) dispatchers,
%% consuming `mac:` authcounts and returning `(compiled-fns . updated-authcounts)`. `mmod-acc` collects the reversed
%% `(<macro> . <module>)` pairs of module macros.
xa_umac_compile_ready(Ready, Idx, FnsAcc, DispAcc, IsAcc, IdsAcc, Privmap, Hasauth, Authcounts, PreMset, MmodAcc, Ral) ->
    case (Ready =:= nil orelse Ready =:= []) of
        true ->
            IsFn = [def, '__xam_is', [h], al_cons('or', lists:reverse(IsAcc))],
            DispFn = [
                def,
                '__xam_call',
                [h, a, m],
                al_cons('cond', lists:reverse(al_cons([true, [error, [cat, "Unknown macro: ", h]]], DispAcc)))
            ],
            IdsFn = [def, '__xam_defids', [h], al_cons('cond', lists:reverse(al_cons([true, nil], IdsAcc)))],
            Pks = case (Privmap =:= nil orelse Privmap =:= []) of
                true -> nil;
                false -> xa_avl_keys_stk([Privmap], nil)
            end,
            Ptab = xa_umac_pack_tab(
                case (Pks =:= nil orelse Pks =:= []) of
                    true -> nil;
                    false -> xa_umac_priv_pairs(Pks, Privmap, nil)
                end,
                nil,
                nil
            ),
            Mtab = xa_umac_pack_tab(lists:reverse(MmodAcc), nil, nil),
            TblFns = xa_umac_tbl_fns(Ptab, Mtab, Ral),
            al_cons(xa_append_fast(lists:reverse(FnsAcc), [IsFn | [DispFn | al_cons(IdsFn, TblFns)]]), Authcounts);
        false ->
            Mf = al_car(Ready),
            Mname = string:lowercase(al_str(al_nth(1, Mf))),
            FnSym = al_sym(("__xam_m" ++ al_str(Idx))),
            Fdef = xa_umac_compile_one(Idx, Mf),
            Dcl = [[equal, h, Mname], [FnSym, a, m]],
            Icl = [equal, h, Mname],
            Mids = xa_umac_mg_ids_loop([al_cdr(al_cdr(al_cdr(Mf)))], nil),
            Idcl = [[equal, h, Mname], [quote, Mids]],
            IsPre = ((not (PreMset =:= nil orelse PreMset =:= [])) andalso
                (not al_null(xa_avl_get(Mname, PreMset)))),
            IsXamp = xa_mod_xam_mangled_p(Mname),
            Ownm0 = case (al_truthy(IsPre) orelse al_truthy(IsXamp)) of
                true -> nil;
                false -> xa_mod_priv_of_fn(Mname)
            end,
            Mkey = case ((not (Ownm0 =:= nil orelse Ownm0 =:= [])) andalso al_truthy(Hasauth)) of
                true -> ("mac:" ++ Mname);
                false -> nil
            end,
            Mhit = case (Mkey =:= nil orelse Mkey =:= []) of
                true -> nil;
                false -> xa_avl_get(Mkey, Authcounts)
            end,
            _Redef = case ((not (Mhit =:= nil orelse Mhit =:= [])) andalso (al_cdr(Mhit) =< 0)) of
                true -> error(("Module error: identifier cannot contain '/': " ++ al_str(al_nth(1, Mf))));
                false -> true
            end,
            Ownm = case ((not (Mhit =:= nil orelse Mhit =:= [])) andalso (al_cdr(Mhit) > 0)) of
                true -> Ownm0;
                false -> nil
            end,
            Ac2 = case (Ownm =:= nil orelse Ownm =:= []) of
                true -> Authcounts;
                false -> xa_avl_put(Mkey, (al_cdr(Mhit) - 1), Authcounts)
            end,
            Nmmod = case (Ownm =:= nil orelse Ownm =:= []) of
                true -> MmodAcc;
                false -> al_cons(al_cons(Mname, Ownm), MmodAcc)
            end,
            xa_umac_compile_ready(
                al_cdr(Ready),
                (Idx + 1),
                al_cons(Fdef, FnsAcc),
                al_cons(Dcl, DispAcc),
                al_cons(Icl, IsAcc),
                al_cons(Idcl, IdsAcc),
                Privmap,
                Hasauth,
                Ac2,
                PreMset,
                Nmmod,
                Ral
            )
    end.

%% `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
%% part or an XAO prelude mangling (`__xam_p<n>_...`).
xa_mres_split(Nm) ->
    Sl = xa_mod_last_slash(Nm, 0, -1),
    case ((Sl < 1) orelse ((Sl + 1) =:= al_len(Nm)) orelse al_truthy(xa_mod_xam_mangled_p(Nm))) of
        true -> nil;
        false -> al_cons(al_sub(Nm, 0, Sl), al_sub(Nm, (Sl + 1), al_len(Nm)))
    end.

%% Member part of a lowercase, possibly `<mod>/`-qualified, name.
xa_mres_member(Nm) ->
    Sl = xa_mod_last_slash(Nm, 0, -1),
    case (Sl < 0) of
        true -> Nm;
        false -> al_sub(Nm, (Sl + 1), al_len(Nm))
    end.

%% The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`.
xa_mres_field_names(S, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            Fs = xa_mac_field_name(al_car(Fields)),
            xa_mres_field_names(
                S,
                al_cdr(Fields),
                case (is_atom(Fs) andalso (not (Fs =:= nil orelse Fs =:= []))) of
                    true ->
                        Fnm = string:lowercase(al_str(Fs)),
                        [(S ++ ("-" ++ Fnm)) | al_cons((S ++ ("-with-" ++ Fnm)), Acc)];
                    false -> Acc
                end
            )
    end.

%% The accessor names `<v>-<field>` of a data variant's fields, onto `acc`.
xa_mres_vfield_names(V, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            Fs = xa_mac_field_name(al_car(Fields)),
            xa_mres_vfield_names(
                V,
                al_cdr(Fields),
                case (is_atom(Fs) andalso (not (Fs =:= nil orelse Fs =:= []))) of
                    true -> al_cons((V ++ ("-" ++ string:lowercase(al_str(Fs)))), Acc);
                    false -> Acc
                end
            )
    end.

%% The constructor, predicate and accessor names of data variants, onto `acc`.
xa_mres_variant_names(Vars, Acc) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            Vs = case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> V
            end,
            Vn = case (is_atom(Vs) andalso (not (Vs =:= nil orelse Vs =:= []))) of
                true -> xa_mres_member(string:lowercase(al_str(Vs)));
                false -> nil
            end,
            xa_mres_variant_names(
                al_cdr(Vars),
                case (Vn =:= nil orelse Vn =:= []) of
                    true -> Acc;
                    false -> case (is_list(V) andalso V =/= []) of
                        true -> xa_mres_vfield_names(Vn, al_cdr(V), [Vn | al_cons((Vn ++ "-p"), Acc)]);
                        false -> [Vn | al_cons((Vn ++ "-p"), Acc)]
                    end
                end
            )
    end.

%% The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition, or
%% the helpers a struct/defstruct or data declaration generates.
xa_mres_form_names(Hn, F, Nm) ->
    case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
        true -> xa_mres_field_names(Nm, al_cdr(al_cdr(F)), [("make-" ++ Nm), (Nm ++ "-p")]);
        false -> case (Hn =:= "data") of
            true -> xa_mres_variant_names(al_cdr(al_cdr(F)), [(Nm ++ "-p")]);
            false -> [Nm]
        end
    end.

%% Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`).
xa_mres_put_all(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> case ((al_len(al_car(Names)) >= 8) andalso (al_sub(al_car(Names), 0, 8) =:= "__xa_mh_")) of
            true -> xa_mres_put_all(al_cdr(Names), Acc);
            false -> xa_mres_put_all(al_cdr(Names), xa_avl_put(al_car(Names), true, Acc))
        end
    end.

%% Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
%% definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
%% belongs to no module, so one module's generated definitions never shadow another module's functions.
xa_mres_index(Stk, Mods) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Mods;
        false ->
            F = al_car(Stk),
            Rem = al_cdr(Stk),
            Hn = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                al_pairp(al_cdr(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            Decl = ((Hn =:= "def") orelse
                (Hn =:= "defun") orelse
                (Hn =:= "def-") orelse
                (Hn =:= "defun-local") orelse
                (Hn =:= "struct") orelse
                (Hn =:= "defstruct") orelse
                (Hn =:= "data")),
            Hd = case al_truthy(Decl) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            Sp = case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                true -> xa_mres_split(string:lowercase(al_str(Hd)));
                false -> nil
            end,
            case ((Hn =:= "progn") andalso al_truthy(xa_proper_list_p(F))) of
                true -> xa_mres_index(xa_mod_push_any(al_cdr(F), Rem), Mods);
                false -> case (Sp =:= nil orelse Sp =:= []) of
                    true -> xa_mres_index(Rem, Mods);
                    false -> Hit = xa_avl_get(al_car(Sp), Mods),
                    xa_mres_index(
                        Rem,
                        xa_avl_put(
                            al_car(Sp),
                            xa_mres_put_all(
                                xa_mres_form_names(Hn, F, al_cdr(Sp)),
                                case (Hit =:= nil orelse Hit =:= []) of
                                    true -> nil;
                                    false -> al_cdr(Hit)
                                end
                            ),
                            Mods
                        )
                    )
                end
            end
    end.

%% The set of modules owning a macro of `ready` (by its `<mod>/` name prefix; prelude and XAO-mangled macros have none).
xa_mres_owners(Ready, PreMset, Acc) ->
    case (Ready =:= nil orelse Ready =:= []) of
        true -> Acc;
        false ->
            Mname = string:lowercase(al_str(al_nth(1, al_car(Ready)))),
            Own = case (((not (PreMset =:= nil orelse PreMset =:= [])) andalso
                    (not al_null(xa_avl_get(Mname, PreMset)))) orelse
                al_truthy(xa_mod_xam_mangled_p(Mname))) of
                true -> nil;
                false -> xa_mod_priv_of_fn(Mname)
            end,
            xa_mres_owners(
                al_cdr(Ready),
                PreMset,
                case ((Own =:= nil orelse Own =:= []) orelse
                    (al_len(Own) =:= 0) orelse
                    al_truthy(xa_sb_has_p(Own, Acc))) of
                    true -> Acc;
                    false -> xa_avl_put(Own, true, Acc)
                end
            )
    end.

%% Prepend the `("<name>" . <mod>/<name>)` entry of each name of `ks` of module `m` onto the entry list `acc`.
xa_mres_pack_names(M, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_mres_pack_names(
                M,
                al_cdr(Ks),
                al_cons(al_cons(al_car(Ks), al_sym((M ++ ("/" ++ al_car(Ks))))), Acc)
            )
    end.

%% The `(<mod> . entries)` lists of the function names of each module of `ms` (xa-umac-mres-table).
xa_mres_pack(Ms, Mods, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false ->
            Hit = xa_avl_get(al_car(Ms), Mods),
            xa_mres_pack(
                al_cdr(Ms),
                Mods,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(al_car(Ms), xa_mres_pack_names(al_car(Ms), xa_avl_keys_stk([al_cdr(Hit)], nil), nil)), Acc)
                end
            )
    end.

%% The resolution entries `__xam_mres_sym` reads: for each module owning a ready macro, `(<mod> . entries)` with a
%% `("<name>" . <mod>/<name>)` pair per function name (xa-mres-index; the qualified symbol is built here, so no symbol
%% constructor runs in the sandbox), or nil when there is none.
xa_umac_mres_table(Forms, Ready, PreMset) ->
    Owners = xa_mres_owners(Ready, PreMset, nil),
    case (Owners =:= nil orelse Owners =:= []) of
        true -> nil;
        false -> xa_mres_pack(xa_avl_keys_stk([Owners], nil), xa_mres_index(Forms, nil), nil)
    end.

%% Return the embedded Stage-0 source string of the sandboxed CPS macro-expansion walker (`__xam_ev`, `__xam_co`, hygiene
%% checks) and of the expansion-site resolver of module macro output (`__xam_mres_out`, the work-stack `__xam_mr`, which
%% runs only when the allocation-free `__xam_mrq` scan finds a name of the module in the output). The symbol walks
%% follow list spines in place and stack only nested lists, so they allocate one cell per nested list at most.
xa_umac_walker_src() ->
    xa_join_rev(
        begin
            _Th1 = nil,
            _Th2 = al_cons("(def __xam_mg (mid pfx) (sym (cat \"__mg_\" (str mid) \"_\" pfx)))\n", _Th1),
            _Th3 = al_cons("(def __xam_len (xs acc) (if (null xs) acc (if (pairp xs) (__xam_len (cdr xs) (fx+ acc 1)) -1)))\n", _Th2),
            _Th4 = al_cons("(def __xam_spl (x) (if (fx< (__xam_len x 0) 0) (error (cat \"unquote-splicing: expected proper list, got \" (format-sexp x))) x))\n", _Th3),
            _Th5 = al_cons("(def __xam_drop (n xs) (if (or (fx<= n 0) (null xs)) xs (__xam_drop (fx- n 1) (cdr xs))))\n", _Th4),
            _Th6 = al_cons("(def __xam_push_vec (v i n stk) (if (fx>= i n) stk (__xam_push_vec v (fx+ i 1) n (cons (at v i) stk))))\n", _Th5),
            _Th7 = al_cons("(def __xam_mgid_l (s i n acc) (if (fx>= i n) -1 (let ((c (at s i))) (cond ((fx= c 95) (if (fx> i 5) acc -1)) ((and (fx>= c 48) (fx<= c 57)) (__xam_mgid_l s (fx+ i 1) n (+ (* acc 10) (fx- c 48)))) (t -1)))))\n", _Th6),
            _Th8 = al_cons("(def __xam_mg_add (x am) (if (symbolp x) (let ((s (string-downcase (str x)))) (if (and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\") (>= (__xam_mgid_l s 5 (len s) 0) 0)) (map-put am s t) am)) am))\n", _Th7),
            _Th9 = al_cons("(def __xam_mgc (x rem am) (cond ((pairp x) (let ((a (car x))) (if (or (pairp a) (vecp a)) (__xam_mgc a (cons (cdr x) rem) am) (__xam_mgc (cdr x) rem (__xam_mg_add a am))))) ((vecp x) (let ((r2 (__xam_push_vec x 0 (len x) rem))) (if (null r2) am (__xam_mgc (car r2) (cdr r2) am)))) ((null rem) (__xam_mg_add x am)) (t (__xam_mgc (car rem) (cdr rem) (__xam_mg_add x am)))))\n", _Th8),
            _Th10 = al_cons("(def __xam_mg_collect (stk am) (if (null stk) am (__xam_mgc (car stk) (cdr stk) am)))\n", _Th9),
            _Th11 = al_cons("(def __xam_ids_put (ids am) (if (null ids) am (__xam_ids_put (cdr ids) (map-put am (car ids) t))))\n", _Th10),
            _Th12 = al_cons("(def __xam_derived (s am i n) (cond ((fx>= i n) nil) ((let ((c (at s i))) (not (or (and (fx>= c 48) (fx<= c 57)) (and (fx>= c 97) (fx<= c 122)) (and (fx>= c 65) (fx<= c 90))))) (if (map-has am (sub s 0 i)) t (__xam_derived s am (fx+ i 1) n))) (t (__xam_derived s am (fx+ i 1) n))))\n", _Th11),
            _Th13 = al_cons("(def __xam_ok_bi (sh) (and (fx> (len sh) 7) (string-eq-at sh 0 \"__xa_b_\") (let ((bn (sub sh 7 (len sh)))) (and (fx< (string-find bn \"|\" 0) 0) (fx>= (string-find \"|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|shm-ring-attach|shm-ring-call|shm-ring-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|\" (cat \"|\" (cat bn \"|\")) 0) 0)))))\n", _Th12),
            _Th14 = al_cons("(def __xam_tbl_map (tbl i mp) (let ((e (string-find tbl \"\\n\" (fx+ i 1)))) (if (fx< e 0) mp (let ((tb (string-find tbl \"\\t\" (fx+ i 1)))) (if (or (fx< tb 0) (fx> tb e)) (__xam_tbl_map tbl e mp) (let ((k (sub tbl (fx+ i 1) tb))) (__xam_tbl_map tbl e (if (map-has mp k) mp (map-put mp k (sub tbl (fx+ tb 1) e))))))))))\n", _Th13),
            _Th15 = al_cons("(def __xam_al_map (al mp) (if (null al) mp (__xam_al_map (cdr al) (if (map-has mp (car (car al))) mp (map-put mp (car (car al)) (cdr (car al)))))))\n", _Th14),
            _Th16 = al_cons("(def __xam_map_lk (mp k) (if (map-has mp k) (map-get mp k) nil))\n", _Th15),
            _Th17 = al_cons("(def __xam_rmap (rl mp) (if (null rl) mp (__xam_rmap (cdr rl) (if (map-has mp (car (car rl))) mp (map-put mp (car (car rl)) (__xam_al_map (cdr (car rl)) (make-map)))))))\n", _Th16),
            _Th18 = al_cons("(def __xam_sym_in_l (stk target) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) target) t (__xam_sym_in_l rem target))) ((pairp x) (__xam_sym_in_l (cons (car x) (cons (cdr x) rem)) target)) ((vecp x) (__xam_sym_in_l (__xam_push_vec x 0 (len x) rem) target)) (t (__xam_sym_in_l rem target))))))\n", _Th17),
            _Th19 = al_cons("(def __xam_chk_out_l (stk args mid am hn gm) (if (null stk) gm (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (let ((s (string-downcase (str x)))) (cond ((and (fx>= (len s) 5) (or (string-eq-at s 0 \"__xa_\") (and (fx>= (len s) 6) (string-eq-at s 0 \"__xam_\")))) (error (cat \"Macro output cannot emit internal symbol \" (str x)))) ((let ((pm (__xam_priv_mod s gm))) (and (not (null pm)) (not (equal pm (__xam_mac_mod hn gm))) (null (__xam_sym_in_l (list args) s)))) (let ((pm (__xam_priv_mod s gm))) (error (cat \"Module error: symbol \" (cat (sub s (fx+ (len pm) 1) (len s)) (cat \" is not exported by module \" pm)))))) ((and (fx>= (len s) 7) (string-eq-at s 0 \"__mg_\")) (let ((id (__xam_mgid_l s 5 (len s) 0))) (cond ((< id 0) (__xam_chk_out_l rem args mid am hn gm)) ((= id mid) (__xam_chk_out_l rem args mid am hn (map-put gm s mid))) (t (let ((am2 (if (numberp am) (__xam_ids_put (__xam_defids hn) (__xam_mg_collect (list args) (make-map))) am))) (cond ((map-has am2 s) (__xam_chk_out_l rem args mid am2 hn gm)) ((and (__xam_derived s am2 7 (len s)) (let ((ow (map-get gm s))) (or (null ow) (equal ow mid)))) (__xam_chk_out_l rem args mid am2 hn (map-put gm s mid))) (t (error (cat \"Macro output cannot emit reserved gensym symbol \" (str x)))))))))) (t (__xam_chk_out_l rem args mid am hn gm))))) ((pairp x) (if (and (symbolp (car x)) (let ((sh (string-downcase (str (car x))))) (or (equal sh \"__xa_vec_lit\") (__xam_ok_bi sh)))) (__xam_chk_out_l (cons (cdr x) rem) args mid am hn gm) (__xam_chk_out_l (cons (car x) (cons (cdr x) rem)) args mid am hn gm))) ((vecp x) (__xam_chk_out_l (__xam_push_vec x 0 (len x) rem) args mid am hn gm)) ((or (null x) (numberp x) (f64p x) (stringp x)) (__xam_chk_out_l rem args mid am hn gm)) (t (error (cat \"Macro output cannot contain a value with no source syntax: \" (format-sexp x))))))))\n", _Th18),
            _Th20 = al_cons("(def __xam_chk_out (ex args mid hn gm) (cons ex (__xam_chk_out_l (list ex) args mid 0 hn gm)))\n", _Th19),
            _Th21 = al_cons("(def __xam_has_loop (x rem) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_has_loop a (cons (cdr x) rem))) ((and (symbolp a) (__xam_is (string-downcase (str a)))) t) (t (__xam_has_loop (cdr x) rem))))) ((and (symbolp x) (__xam_is (string-downcase (str x)))) t) ((null rem) nil) (t (__xam_has_loop (car rem) (cdr rem)))))\n", _Th20),
            _Th22 = al_cons("(def __xam_has_mac (x) (__xam_has_loop x nil))\n", _Th21),
            _Th23 = al_cons("(def __xam_bind_one (p lex) (let ((s (if (pairp p) (car p) p))) (if (and (symbolp s) (not (null s))) (let ((sn (string-downcase (str s)))) (if (equal sn \"&rest\") lex (map-put lex sn t))) lex)))\n", _Th22),
            _Th24 = al_cons("(def __xam_bind_ps (ps lex) (if (null ps) lex (if (pairp ps) (__xam_bind_ps (cdr ps) (__xam_bind_one (car ps) lex)) (__xam_bind_one ps lex))))\n", _Th23),
            _Th25 = al_cons("(def __xam_push_all (xs stk) (cond ((null xs) stk) ((pairp xs) (__xam_push_all (cdr xs) (cons (car xs) stk))) (t (cons xs stk))))\n", _Th24),
            _Th26 = al_cons("(def __xam_pat_lex_l (stk lex) (if (null stk) lex (let ((p (car stk)) (rem (cdr stk))) (cond ((or (null p) (eq p t) (numberp p) (stringp p)) (__xam_pat_lex_l rem lex)) ((symbolp p) (let ((s (string-downcase (str p)))) (if (equal s \"_\") (__xam_pat_lex_l rem lex) (__xam_pat_lex_l rem (map-put lex s t))))) ((pairp p) (let ((hd (car p))) (cond ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_pat_lex_l rem lex)) ((and (symbolp hd) (equal (string-downcase (str hd)) \"record\")) (__xam_pat_lex_l (__xam_pat_rec (cdr p) rem) lex)) ((and (symbolp hd) (equal (str hd) \":\") (fx= (__xam_len p 0) 3)) (__xam_pat_lex_l (cons (nth 1 p) rem) lex)) (t (__xam_pat_lex_l (__xam_push_all (cdr p) rem) lex))))) (t (__xam_pat_lex_l rem lex))))))\n", _Th25),
            _Th27 = al_cons("(def __xam_pat_rec (its rem) (if (null (pairp its)) rem (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((and (fx= n 1) (symbolp (car it))) (__xam_pat_rec (cdr its) (cons (string-to-symbol (string-downcase (let ((ks (str (car it)))) (if (and (> (len ks) 0) (fx= (at ks 0) 58)) (sub ks 1 (len ks)) ks)))) rem))) ((fx= n 2) (__xam_pat_rec (cdr its) (cons (nth 1 it) rem))) ((or (fx= n 3) (fx= n 4)) (__xam_pat_rec (cdr its) (cons (nth 2 it) rem))) (t (__xam_pat_rec (cdr its) rem))))))\n", _Th26),
            _Th28 = al_cons("(def __xam_ev_bs (bs lex mid tot acc) (if (null (pairp bs)) (list (reverse acc) lex mid tot) (let ((b (car bs))) (if (and (pairp b) (pairp (cdr b))) (let* ((r (__xam_ev (nth 1 b) lex 0 mid tot nil)) (x (if (pairp (car b)) (car (car b)) (car b))) (nlex (if (and (symbolp x) (not (null x))) (map-put lex (string-downcase (str x)) t) lex))) (__xam_ev_bs (cdr bs) nlex (nth 1 r) (nth 2 r) (cons (list (car b) (car r)) acc))) (__xam_ev_bs (cdr bs) lex mid tot (cons b acc))))))\n", _Th27),
            _Th29 = al_cons("(def __xam_ev_bf (hn hd args lex mid tot) (cond ((null (pairp (car args))) (list (cons hd args) mid tot)) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (let* ((spec (car args)) (single (symbolp (car spec))) (r (__xam_ev_bs (if single (list spec) spec) lex mid tot nil)) (nspec (if single (car (car r)) (car r))) (nlex (nth 1 r)) (rest (cdr args))) (if (equal hn \"if-some\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 2 r) (nth 3 r) nil) (list nil (nth 2 r) (nth 3 r)))) (er (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons nspec (if (pairp rest) (cons (car tr) (car er)) rest))) (nth 1 er) (nth 2 er))) (let ((br (__xam_ev_list rest nlex (nth 2 r) (nth 3 r) nil))) (list (cons hd (cons nspec (car br))) (nth 1 br) (nth 2 br)))))) ((null (pairp (cdr args))) (list (cons hd args) mid tot)) (t (let* ((pdr (__xam_pd (car args) lex mid tot)) (pat (car pdr)) (nlex (__xam_pat_lex pat lex)) (er (__xam_ev (nth 1 args) lex 0 (nth 1 pdr) (nth 2 pdr) nil)) (rest (cdr (cdr args)))) (if (equal hn \"if-match\") (let* ((tr (if (pairp rest) (__xam_ev (car rest) nlex 0 (nth 1 er) (nth 2 er) nil) (list nil (nth 1 er) (nth 2 er)))) (el (if (pairp rest) (__xam_ev_list (cdr rest) lex (nth 1 tr) (nth 2 tr) nil) (list nil (nth 1 tr) (nth 2 tr))))) (list (cons hd (cons pat (cons (car er) (if (pairp rest) (cons (car tr) (car el)) rest)))) (nth 1 el) (nth 2 el))) (let ((br (__xam_ev_list rest nlex (nth 1 er) (nth 2 er) nil))) (list (cons hd (cons pat (cons (car er) (car br)))) (nth 1 br) (nth 2 br))))))))\n", _Th28),
            _Th30 = al_cons("(def __xam_pat_lex (pat lex) (if (and (symbolp pat) (equal (string-downcase (str pat)) \"else\")) lex (__xam_pat_lex_l (list pat) lex)))\n", _Th29),
            _Th31 = al_cons("(def __xam_pd (p lex mid tot) (cond ((null (pairp p)) (list p mid tot)) ((null (symbolp (car p))) (__xam_pd_l p lex mid tot nil)) ((or (equal (string-downcase (str (car p))) \"quote\") (equal (str (car p)) \"__xa_vec_lit\")) (list p mid tot)) ((equal (string-downcase (str (car p))) \"record\") (__xam_pd_it (cdr p) lex mid tot (list (car p)))) ((and (equal (str (car p)) \":\") (fx= (__xam_len p 0) 3)) (let ((r (__xam_pd (nth 1 p) lex mid tot))) (list (list (car p) (car r) (nth 2 p)) (nth 1 r) (nth 2 r)))) (t (__xam_pd_l p lex mid tot nil))))\n", _Th30),
            _Th32 = al_cons("(def __xam_pd_l (xs lex mid tot acc) (if (null (pairp xs)) (list (append (reverse acc) xs) mid tot) (let ((r (__xam_pd (car xs) lex mid tot))) (__xam_pd_l (cdr xs) lex (nth 1 r) (nth 2 r) (cons (car r) acc)))))\n", _Th31),
            _Th33 = al_cons("(def __xam_pd_it (its lex mid tot acc) (if (null (pairp its)) (list (append (reverse acc) its) mid tot) (let* ((it (car its)) (n (if (pairp it) (__xam_len it 0) 0))) (cond ((fx= n 4) (let ((r (__xam_ev (nth 3 it) lex 0 mid tot nil))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (nth 2 it) (car r)) acc)))) ((fx= n 3) (let ((r (__xam_pd (nth 2 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (nth 1 it) (car r)) acc)))) ((fx= n 2) (let ((r (__xam_pd (nth 1 it) lex mid tot))) (__xam_pd_it (cdr its) lex (nth 1 r) (nth 2 r) (cons (list (nth 0 it) (car r)) acc)))) (t (__xam_pd_it (cdr its) lex mid tot (cons it acc)))))))\n", _Th32),
            _Th34 = al_cons("(def __xam_cap_p (x) (or (and (symbolp x) (fx> (len (str x)) 1) (fx= (at (str x) 0) 33)) (and (pairp x) (symbolp (car x)) (fx> (len (str (car x))) 1) (fx= (at (str (car x)) 0) 33))))\n", _Th33),
            _Th35 = al_cons("(def __xam_qq_vec (xs depth lex mid tot kstk) (if (null (pairp xs)) (__xam_co xs mid tot kstk) (__xam_qq_ev (car xs) depth lex mid tot (cons (list 17 (cdr xs) depth lex) kstk))))\n", _Th34),
            _Th36 = al_cons("(def __xam_qq_ev (form depth lex mid tot kstk) (if (null (pairp form)) (__xam_co form mid tot kstk) (let ((hd (car form)) (tl (cdr form))) (cond ((and (symbolp hd) (equal (string-downcase (str hd)) \"__xa_vec_lit\")) (__xam_qq_vec tl depth lex mid tot (cons (list 14 hd) kstk))) ((and (symbolp hd) (or (equal (string-downcase (str hd)) \"unquote\") (equal (string-downcase (str hd)) \"unquote-splicing\")) (pairp tl) (null (cdr tl))) (if (fx= depth 0) (__xam_ev (car tl) lex 0 mid tot (cons (list 15 hd) kstk)) (__xam_qq_ev (car tl) (fx- depth 1) lex mid tot (cons (list 15 hd) kstk)))) ((and (symbolp hd) (equal (string-downcase (str hd)) \"quasiquote\") (pairp tl) (null (cdr tl))) (__xam_qq_ev (car tl) (fx+ depth 1) lex mid tot (cons (list 15 hd) kstk))) (t (__xam_qq_ev hd depth lex mid tot (cons (list 13 tl depth lex) kstk)))))))\n", _Th35),
            _Th37 = al_cons("(def __xam_ev_list (xs lex mid tot kstk) (if (null xs) (__xam_co nil mid tot kstk) (__xam_ev (car xs) lex 0 mid tot (cons (list 0 nil (cdr xs) lex) kstk))))\n", _Th36),
            _Th38 = al_cons("(def __xam_ev_let_step (hd nd td body blex is-st olex mid tot kstk) (if (null td) (__xam_ev_list body blex mid tot (cons (list 1 (list hd (reverse nd))) kstk)) (let ((b0 (car td)) (nlex (if is-st blex olex))) (cond ((and (pairp b0) (fx= (__xam_len b0 0) 2)) (__xam_ev (nth 1 b0) nlex 0 mid tot (cons (list 2 hd nd (cdr td) body (car b0) (__xam_bind_one (car b0) blex) is-st olex) kstk))) ((and (pairp b0) (fx= (__xam_len b0 0) 1)) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one (car b0) blex) is-st olex mid tot kstk)) ((symbolp b0) (__xam_ev_let_step hd (cons b0 nd) (cdr td) body (__xam_bind_one b0 blex) is-st olex mid tot kstk)) (t (__xam_ev_list body blex mid tot (cons (list 1 (list hd (append (reverse nd) td))) kstk)))))))\n", _Th37),
            _Th39 = al_cons("(def __xam_ev_let (hd bnds body lex is-star mid tot kstk) (if (or (null bnds) (null (pairp bnds))) (__xam_ev_list body lex mid tot (cons (list 1 (list hd bnds)) kstk)) (__xam_ev_let_step hd nil bnds body lex is-star lex mid tot kstk)))\n", _Th38),
            _Th40 = al_cons("(def __xam_ev_cond (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl lex mid tot (cons (list 5 nil (cdr cls) lex) kstk)) (__xam_co cls mid tot kstk)))))\n", _Th39),
            _Th41 = al_cons("(def __xam_ev_case (cls lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (let ((cl (car cls))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) lex mid tot (cons (list 6 nil (cdr cls) (car cl) lex) kstk)) (__xam_co cls mid tot kstk)))))\n", _Th40),
            _Th42 = al_cons("(def __xam_ev_match_cl (cl done rest isrecv lex mid tot kstk) (if (or (null (pairp cl)) (fx< (__xam_len cl 0) 2)) (__xam_co cl mid tot (cons (list 16 done rest isrecv lex) kstk)) (let ((pat (car cl)) (crem (cdr cl))) (cond ((and isrecv (pairp pat) (symbolp (car pat)) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))) (__xam_ev (nth 1 pat) lex 0 mid tot (cons (list 10 done rest (car pat) crem isrecv lex) kstk))) (t (let* ((pdr (__xam_pd pat lex mid tot)) (pat (car pdr)) (mid (nth 1 pdr)) (tot (nth 2 pdr)) (nlex (__xam_pat_lex pat lex))) (if (and (symbolp (car crem)) (equal (string-downcase (str (car crem))) \":when\") (pairp (cdr crem)) (pairp (cdr (cdr crem)))) (__xam_ev (nth 1 crem) nlex 0 mid tot (cons (list 8 done rest pat (car crem) (cdr (cdr crem)) isrecv lex nlex) kstk)) (__xam_ev_list crem nlex mid tot (cons (list 9 done rest pat nil isrecv lex) kstk)))))))))\n", _Th41),
            _Th43 = al_cons("(def __xam_ev_match (cls isrecv lex mid tot kstk) (if (null cls) (__xam_co nil mid tot kstk) (__xam_ev_match_cl (car cls) nil (cdr cls) isrecv lex mid tot kstk)))\n", _Th42),
            _Th44 = al_cons("(def __xam_ev_tstep (st done rest lex mid tot kstk) (if (and (pairp st) (fx>= (__xam_len st 0) 1)) (if (symbolp (car st)) (__xam_ev_list (cdr st) lex mid tot (cons (list 12 done rest (car st) t lex) kstk)) (__xam_ev_list st lex mid tot (cons (list 12 done rest nil nil lex) kstk))) (__xam_co st mid tot (cons (list 12 done rest nil nil lex) kstk))))\n", _Th43),
            _Th45 = al_cons("(def __xam_ev (expr lex step mid tot kstk) (cond ((null (pairp expr)) (__xam_co expr mid tot kstk)) ((and (fx= step 0) (null (__xam_has_mac expr))) (__xam_co expr mid tot kstk)) ((fx< (__xam_len expr 0) 0) (if (and (symbolp (car expr)) (__xam_is (string-downcase (str (car expr)))) (null (map-has lex (string-downcase (str (car expr)))))) (error (cat \"Malformed macro call: improper argument list in \" (str (car expr)))) (__xam_co expr mid tot kstk))) (t (let ((hd (car expr)) (args (cdr expr))) (if (null (symbolp hd)) (__xam_ev_list expr lex mid tot kstk) (let ((hn (string-downcase (str hd)))) (cond ((or (equal hn \"quote\") (equal hn \"__xa_vec_lit\")) (__xam_co expr mid tot kstk)) ((and (equal hn \"quasiquote\") (pairp args) (null (cdr args))) (__xam_qq_ev (car args) 0 lex mid tot (cons (list 15 hd) kstk))) ((and (__xam_is hn) (null (map-has lex hn))) (cond ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" hn))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let ((cr (__xam_chk_out (__xam_call hn args mid) args mid hn (cdr tot)))) (__xam_ev (__xam_mres_out (car cr) hn lex (cdr cr)) lex (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) kstk))))) ((or (equal hn \"let\") (equal hn \"par-let\")) (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex nil mid tot kstk) (__xam_co expr mid tot kstk))) ((equal hn \"let*\") (if (pairp args) (__xam_ev_let hd (car args) (cdr args) lex t mid tot kstk) (__xam_co expr mid tot kstk))) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (and (pairp args) (pairp (cdr args))) (__xam_ev (nth 1 args) lex 0 mid tot (cons (list 3 hd (car args) (cdr (cdr args)) (__xam_bind_ps (car args) lex)) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"lambda\") (if (pairp args) (let ((aft (cdr args)) (blex (__xam_bind_ps (car args) lex))) (if (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft))) (__xam_ev_list (cdr (cdr aft)) blex mid tot (cons (list 1 (list hd (car args) (car aft) (nth 1 aft))) kstk)) (__xam_ev_list aft blex mid tot (cons (list 1 (list hd (car args))) kstk)))) (__xam_co expr mid tot kstk))) ((equal hn \"cond\") (__xam_ev_cond args lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"case\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 4 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"match\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 7 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((equal hn \"recv-match\") (__xam_ev_match args t lex mid tot (cons (list 1 (list hd)) kstk))) ((equal hn \"->>\") (if (pairp args) (__xam_ev (car args) lex 0 mid tot (cons (list 11 hd (cdr args) lex) kstk)) (__xam_co expr mid tot kstk))) ((and (pairp args) (or (equal hn \"if-some\") (equal hn \"when-some\") (equal hn \"if-match\") (equal hn \"when-match\"))) (let ((r (__xam_ev_bf hn hd args lex mid tot))) (__xam_co (car r) (nth 1 r) (nth 2 r) kstk))) (t (__xam_ev_list args lex mid tot (cons (list 1 (list hd)) kstk))))))))))\n", _Th44),
            _Th46 = al_cons("(def __xam_co (val mid tot kstk) (if (null kstk) (list val mid tot) (let* ((fr (car kstk)) (rem (cdr kstk)) (k (car fr))) (cond ((fx= k 0) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev (car td) (nth 3 fr) 0 mid tot (cons (list 0 nd (cdr td) (nth 3 fr)) rem))))) ((fx= k 1) (__xam_co (append (nth 1 fr) val) mid tot rem)) ((fx= k 2) (__xam_ev_let_step (nth 1 fr) (cons (list (nth 5 fr) val) (nth 2 fr)) (nth 3 fr) (nth 4 fr) (nth 6 fr) (nth 7 fr) (nth 8 fr) mid tot rem)) ((fx= k 3) (__xam_ev_list (nth 3 fr) (nth 4 fr) mid tot (cons (list 1 (list (nth 1 fr) (nth 2 fr) val)) rem))) ((fx= k 4) (__xam_ev_case (nth 2 fr) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 5) (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list cl (nth 3 fr) mid tot (cons (list 5 nd (cdr td) (nth 3 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 6) (let ((nd (cons (cons (nth 3 fr) val) (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (let ((cl (car td))) (if (and (pairp cl) (fx>= (__xam_len cl 0) 1)) (__xam_ev_list (cdr cl) (nth 4 fr) mid tot (cons (list 6 nd (cdr td) (car cl) (nth 4 fr)) rem)) (__xam_co (append (reverse nd) td) mid tot rem)))))) ((fx= k 7) (__xam_ev_match (nth 2 fr) nil (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))) ((fx= k 8) (__xam_ev_list (nth 5 fr) (nth 8 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (nth 3 fr) (list (nth 4 fr) val) (nth 6 fr) (nth 7 fr)) rem))) ((fx= k 9) (let* ((cl (cons (nth 3 fr) (append (nth 4 fr) val))) (nd (cons cl (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 5 fr) (nth 6 fr) mid tot rem)))) ((fx= k 10) (__xam_ev_list (nth 4 fr) (nth 6 fr) mid tot (cons (list 9 (nth 1 fr) (nth 2 fr) (list (nth 3 fr) val) nil (nth 5 fr) (nth 6 fr)) rem))) ((fx= k 11) (let ((td (nth 2 fr))) (if (null td) (__xam_co (list (nth 1 fr) val) mid tot rem) (__xam_ev_tstep (car td) nil (cdr td) (nth 3 fr) mid tot (cons (list 1 (list (nth 1 fr) val)) rem))))) ((fx= k 12) (let* ((st (if (nth 4 fr) (cons (nth 3 fr) val) val)) (nd (cons st (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_tstep (car td) nd (cdr td) (nth 5 fr) mid tot rem)))) ((fx= k 13) (__xam_qq_ev (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) ((fx= k 14) (__xam_co (cons (nth 1 fr) val) mid tot rem)) ((fx= k 15) (__xam_co (list (nth 1 fr) val) mid tot rem)) ((fx= k 17) (__xam_qq_vec (nth 1 fr) (nth 2 fr) (nth 3 fr) mid tot (cons (list 14 val) rem))) (t (let ((nd (cons val (nth 1 fr))) (td (nth 2 fr))) (if (null td) (__xam_co (reverse nd) mid tot rem) (__xam_ev_match_cl (car td) nd (cdr td) (nth 3 fr) (nth 4 fr) mid tot rem))))))))\n", _Th45),
            _Th47 = al_cons("(def __xam_exp_top_mac (f step mid tot lex) (if (and (pairp f) (symbolp (car f)) (__xam_is (string-downcase (str (car f))))) (cond ((fx< (__xam_len f 0) 0) (error (cat \"Malformed macro call: improper argument list in \" (str (car f))))) ((fx>= step 256) (error (cat \"Macro expansion depth limit exceeded in \" (str (car f))))) ((fx>= (car tot) 200000) (error \"Macro expansion count limit exceeded\")) (t (let* ((hn (string-downcase (str (car f)))) (cr (__xam_chk_out (__xam_call hn (cdr f) mid) (cdr f) mid hn (cdr tot)))) (__xam_exp_top_mac (__xam_mres_out (car cr) hn lex (cdr cr)) (fx+ step 1) (+ mid 1) (cons (fx+ (car tot) 1) (cdr cr)) lex)))) (list f mid tot)))\n", _Th46),
            _Th48 = al_cons("(def __xam_wrap_mtop_onto (own xs acc) (if (null xs) acc (__xam_wrap_mtop_onto own (cdr xs) (cons (list '__xa_mod_top own (car xs)) acc))))\n", _Th47),
            _Th49 = al_cons("(def __xam_exp_ps (ps lex mid tot acc) (if (null ps) (list (reverse acc) mid tot) (let ((p (car ps))) (if (and (pairp p) (fx= (__xam_len p 0) 3)) (let ((r (__xam_ev (nth 2 p) lex 0 mid tot nil))) (__xam_exp_ps (cdr ps) lex (nth 1 r) (nth 2 r) (cons (list (car p) (nth 1 p) (car r)) acc))) (__xam_exp_ps (cdr ps) lex mid tot (cons p acc))))))\n", _Th48),
            _Th50 = al_cons("(def __xam_has_res_l (stk) (if (null stk) nil (let ((x (car stk)) (rem (cdr stk))) (cond ((symbolp x) (if (equal (string-downcase (str x)) \"result\") t (__xam_has_res_l rem))) ((pairp x) (let ((hd (car x))) (if (and (symbolp hd) (or (equal (string-downcase (str hd)) \"quote\") (equal (string-downcase (str hd)) \"__xa_vec_lit\"))) (__xam_has_res_l rem) (__xam_has_res_l (cons (car x) (cons (cdr x) rem)))))) (t (__xam_has_res_l rem))))))\n", _Th49),
            _Th51 = al_cons("(def __xam_pred_head_p (p0) (and (pairp p0) (symbolp (car p0)) (let ((s (string-downcase (str (car p0))))) (or (equal s \"=\") (equal s \"<\") (equal s \">\") (equal s \"<=\") (equal s \">=\") (equal s \"fx=\") (equal s \"fx<\") (equal s \"fx>\") (equal s \"fx<=\") (equal s \"fx>=\") (equal s \"f64=\") (equal s \"f64<\") (equal s \"f64>\") (equal s \"f64<=\") (equal s \"f64>=\") (equal s \"and\") (equal s \"or\") (equal s \"not\") (equal s \"eq\") (equal s \"equal\") (equal s \"null\") (equal s \"pairp\") (equal s \"vecp\") (equal s \"pvecp\") (equal s \"mapp\") (equal s \"numberp\") (equal s \"stringp\") (equal s \"symbolp\") (equal s \"futurep\")))))\n", _Th50),
            _Th52 = al_cons("(def __xam_ret_ref_p (rt) (if (and (pairp rt) (fx= (__xam_len rt 0) 2) (pairp (nth 1 rt))) (let ((t0 (car rt)) (p0 (nth 1 rt))) (if (and (symbolp t0) (not (null t0))) (let ((ts (string-downcase (str t0)))) (cond ((or (equal ts \"values\") (equal ts \"fn\") (equal ts \"function\") (equal ts \"struct\") (equal ts \"?\") (equal ts \"tuple\") (equal ts \"record\") (equal ts \"!record\")) nil) ((or (equal ts \"list\") (equal ts \"vec\") (equal ts \"pvec\") (equal ts \"!vec\") (equal ts \"map\") (equal ts \"!map\") (equal ts \"pair\") (equal ts \"future\")) (or (__xam_has_res_l (list p0)) (__xam_pred_head_p p0))) (t t))) t)) nil))\n", _Th51),
            _Th53 = al_cons("(def __xam_exp_rest (rest lex mid tot) (cond ((and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest)))) (let* ((rt (nth 1 rest)) (aft (cdr (cdr rest))) (rt2 (if (__xam_ret_ref_p rt) (let ((r0 (__xam_ev (nth 1 rt) (map-put lex \"result\" t) 0 mid tot nil))) (list (list (car rt) (car r0)) (nth 1 r0) (nth 2 r0))) (list rt mid tot))) (rtv (car rt2)) (m1 (nth 1 rt2)) (t1 (nth 2 rt2))) (if (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft))) (let ((r1 (__xam_ev_list (cdr aft) lex m1 t1 nil))) (list (cons (car rest) (cons rtv (cons (car aft) (car r1)))) (nth 1 r1) (nth 2 r1))) (let ((r1 (__xam_ev_list aft lex m1 t1 nil))) (list (cons (car rest) (cons rtv (car r1))) (nth 1 r1) (nth 2 r1)))))) ((and (pairp rest) (__xam_cap_p (car rest)) (pairp (cdr rest))) (let ((r1 (__xam_ev_list (cdr rest) lex mid tot nil))) (list (cons (car rest) (car r1)) (nth 1 r1) (nth 2 r1)))) (t (__xam_ev_list rest lex mid tot nil))))\n", _Th52),
            _Th54 = al_cons("(def __xam_tl (todo mid tot acc own) (if (null todo) (list (reverse acc) mid tot) (let ((f (car todo)) (rem (cdr todo))) (if (and (pairp f) (symbolp (car f))) (let ((hn (string-downcase (str (car f))))) (cond ((equal hn \"module\") (error \"Macro expansion cannot emit (module ...) declarations\")) ((equal hn \"import\") (error \"Macro expansion cannot emit (import ...) declarations\")) ((equal hn \"defmacro\") (if (and (pairp (cdr f)) (symbolp (nth 1 f)) (__xam_is (string-downcase (str (nth 1 f))))) (__xam_tl rem mid tot acc own) (if (and (__xam_has_mac f) (fx>= (__xam_len f 0) 4)) (let* ((lex (__xam_bind_ps (nth 2 f) (make-map))) (r (__xam_ev_list (cdr (cdr (cdr f))) lex mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (cons (nth 2 f) (car r)))) acc) own)) (__xam_tl rem mid tot (cons f acc) own)))) ((__xam_is hn) (let* ((r (__xam_exp_top_mac f 0 mid tot (__xam_ctx own))) (ef (car r)) (m1 (nth 1 r)) (t1 (nth 2 r))) (if (and (pairp ef) (symbolp (car ef)) (equal (string-downcase (str (car ef))) \"progn\") (fx>= (__xam_len ef 0) 1)) (__xam_tl (append (cdr ef) rem) m1 t1 acc own) (__xam_tl (cons ef rem) m1 t1 acc own)))) ((and (equal hn \"progn\") (fx>= (__xam_len f 0) 1)) (__xam_tl (append (cdr f) rem) mid tot acc own)) ((or (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"export\") (equal hn \"extern-c\") (equal hn \"export-c\") (equal hn \"__xa_struct_meta\") (equal hn \"__xa_data_meta\") (equal hn \"__xa_mod_priv_meta\")) (__xam_tl rem mid tot (cons f acc) own)) ((null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own)) ((and (equal hn \"impl\") (fx>= (__xam_len f 0) 2)) (let* ((r (__xam_tl (cdr (cdr f)) mid tot nil own))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (cons (car f) (cons (nth 1 f) (car r))) acc) own))) ((and (or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (fx>= (__xam_len f 0) 4)) (let* ((ps (nth 2 f)) (lex (__xam_bind_ps ps (__xam_ctx (__xam_def_ctx own (nth 1 f))))) (pr (__xam_exp_ps ps lex mid tot nil)) (rr (__xam_exp_rest (cdr (cdr (cdr f))) lex (nth 1 pr) (nth 2 pr)))) (__xam_tl rem (nth 1 rr) (nth 2 rr) (cons (cons (car f) (cons (nth 1 f) (cons (car pr) (car rr)))) acc) own))) ((and (or (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\")) (fx= (__xam_len f 0) 5)) (let* ((lex (__xam_bind_ps (nth 2 f) (__xam_ctx own))) (r1 (__xam_ev (nth 3 f) lex 0 mid tot nil)) (r2 (__xam_ev (nth 4 f) lex 0 (nth 1 r1) (nth 2 r1) nil))) (__xam_tl rem (nth 1 r2) (nth 2 r2) (cons (list (car f) (nth 1 f) (nth 2 f) (car r1) (car r2)) acc) own))) ((and (equal hn \"__xa_mod_top\") (fx= (__xam_len f 0) 3)) (let* ((own2 (nth 1 f)) (inn (nth 2 f)) (r (__xam_tl (list inn) mid tot nil own2))) (__xam_tl rem (nth 1 r) (nth 2 r) (__xam_wrap_mtop_onto own2 (car r) acc) own))) (t (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own))))) (if (null (__xam_has_mac f)) (__xam_tl rem mid tot (cons f acc) own) (let ((r (__xam_ev f (__xam_ctx own) 0 mid tot nil))) (__xam_tl rem (nth 1 r) (nth 2 r) (cons (car r) acc) own)))))))\n", _Th53),
            _Th55 = al_cons("(def __xam_top_loop (todo mid tot acc) (__xam_tl todo mid tot acc nil))\n", _Th54),
            _Th56 = al_cons("(def __xam_lsl (s i acc) (let ((j (string-find s \"/\" i))) (if (fx< j 0) acc (__xam_lsl s (fx+ j 1) j))))\n", _Th55),
            _Th57 = al_cons("(def __xam_def_ctx (own hdr) (if (not (null own)) own (let ((s (if (pairp hdr) (car hdr) hdr))) (if (or (null s) (null (symbolp s))) nil (let* ((nm (string-downcase (str s))) (i (__xam_lsl nm 0 -1))) (if (or (fx<= i 0) (fx= (string-find (cat nm \"/\") \"/\" (fx+ i 1)) (fx+ i 1)) (fx= (string-find nm \"__xam_\" 0) 0) (fx= (string-find nm \"__xa_mh_\" (fx+ i 1)) (fx+ i 1))) nil (sub nm 0 i)))))))\n", _Th56),
            _Th58 = al_cons("(def __xam_ctx (m) (if (null m) (make-map) (map-put (make-map) 0 m)))\n", _Th57),
            _Th59 = al_cons("(def __xam_mrq (x stk mm) (cond ((pairp x) (let ((a (car x))) (cond ((pairp a) (__xam_mrq a (cons (cdr x) stk) mm)) ((and (symbolp a) (not (null a)) (not (null (__xam_mres_sym mm (string-downcase (str a)))))) t) (t (__xam_mrq (cdr x) stk mm))))) ((and (symbolp x) (not (null x)) (not (null (__xam_mres_sym mm (string-downcase (str x)))))) t) ((null stk) nil) (t (__xam_mrq (car stk) (cdr stk) mm))))\n", _Th58),
            _Th60 = al_cons("(def __xam_mres_out (ex hn lex gm) (let ((m (if (map-has lex 0) (map-get lex 0) nil))) (if (and (not (null m)) (equal m (__xam_mac_mod hn gm))) (let ((mm (__xam_mm m gm))) (if (__xam_mrq ex nil mm) (__xam_mr ex lex mm) ex)) ex)))\n", _Th59),
            _Th61 = al_cons("(def __xam_mr_sym (s sc m) (if (null s) s (let ((nm (string-downcase (str s)))) (if (map-has sc nm) s (let ((q (__xam_mres_sym m nm))) (if (null q) s q))))))\n", _Th60),
            _Th62 = al_cons("(def __xam_mr_opq (hn) (or (equal hn \"quote\") (equal hn \"__xa_vec_lit\") (equal hn \"unquote\") (equal hn \"unquote-splicing\") (equal hn \"struct\") (equal hn \"defstruct\") (equal hn \"data\") (equal hn \"type\") (equal hn \"trait\") (equal hn \"impl\") (equal hn \"defmacro\") (equal hn \"module\") (equal hn \"import\") (equal hn \"export\") (equal hn \"export-c\") (equal hn \"extern-c\") (equal hn \"law\") (equal hn \"bidi-law\") (equal hn \"verify-theorem\") (and (fx= (string-find hn \"__xa_\" 0) 0) (fx>= (string-find hn \"meta\" 0) 0))))\n", _Th61),
            _Th63 = al_cons("(def __xam_mr_spf (hn) (or (equal hn \"if\") (equal hn \"and\") (equal hn \"or\") (equal hn \"progn\") (equal hn \"values\") (equal hn \"with-arena\") (equal hn \"catch-return\") (equal hn \"return-val\") (equal hn \"future\") (equal hn \"->>\") (equal hn \"__xa_while\") (equal hn \"__xa_setq\")))\n", _Th62),
            _Th64 = al_cons("(def __xam_mr_ctr (hn) (or (equal hn \"requires\") (equal hn \"ensures\") (equal hn \"decreases\")))\n", _Th63),
            _Th65 = al_cons("(def __xam_mr_revon (racc tl) (if (null racc) tl (__xam_mr_revon (cdr racc) (cons (car racc) tl))))\n", _Th64),
            _Th66 = al_cons("(def __xam_mr_xr (rxs sc wk) (if (null rxs) wk (__xam_mr_xr (cdr rxs) sc (cons (list 0 (car rxs) sc) wk))))\n", _Th65),
            _Th67 = al_cons("(def __xam_mr_xs (xs sc wk) (__xam_mr_xr (reverse xs) sc wk))\n", _Th66),
            _Th68 = al_cons("(def __xam_mr_pop (n vs acc) (if (fx<= n 0) (cons acc vs) (__xam_mr_pop (fx- n 1) (cdr vs) (cons (car vs) acc))))\n", _Th67),
            _Th69 = al_cons("(def __xam_mr_pr (rps psc wk) (if (null rps) wk (let ((p (car rps))) (__xam_mr_pr (cdr rps) psc (if (and (pairp p) (pairp (cdr p)) (pairp (cdr (cdr p)))) (cons (list 1 (car p)) (cons (list 1 (nth 1 p)) (cons (list 0 (nth 2 p) psc) (cons (list 1 (cdr (cdr (cdr p)))) (cons (list 4) (cons (list 4) (cons (list 4) wk))))))) (cons (list 1 p) wk))))))\n", _Th68),
            _Th70 = al_cons("(def __xam_mr_ps (ps psc wk) (if (fx< (__xam_len ps 0) 0) (cons (list 1 ps) wk) (__xam_mr_pr (reverse ps) psc (cons (list 2 (__xam_len ps 0) nil) wk))))\n", _Th69),
            _Th71 = al_cons("(def __xam_mr_rt (rt psc wk) (if (__xam_ret_ref_p rt) (cons (list 1 (car rt)) (cons (list 0 (nth 1 rt) (map-put psc \"result\" t)) (cons (list 2 2 nil) wk))) (cons (list 1 rt) wk)))\n", _Th70),
            _Th72 = al_cons("(def __xam_mr_cb (xs psc racc wk) (if (and (pairp xs) (pairp (cdr xs)) (pairp (car xs)) (symbolp (car (car xs))) (fx>= (__xam_len (car xs) 0) 1) (__xam_mr_ctr (string-downcase (str (car (car xs)))))) (__xam_mr_cb (cdr xs) psc (cons (list 6 (car xs) (if (equal (string-downcase (str (car (car xs)))) \"ensures\") (map-put psc \"result\" t) psc)) racc) wk) (__xam_mr_revon racc (__xam_mr_xs xs psc wk))))\n", _Th71),
            _Th73 = al_cons("(def __xam_mr_def (x sc wk) (if (fx< (__xam_len x 0) 3) (cons (list 1 x) wk) (let* ((ps (nth 2 x)) (psc (__xam_bind_ps ps sc)) (rest (cdr (cdr (cdr x)))) (hasr (and (pairp rest) (symbolp (car rest)) (equal (str (car rest)) \"->\") (pairp (cdr rest)) (pairp (cdr (cdr rest))))) (aft (if hasr (cdr (cdr rest)) rest)) (hasc (and (pairp aft) (__xam_cap_p (car aft)) (pairp (cdr aft)))) (tl (__xam_mr_cb (if hasc (cdr aft) aft) psc nil (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasc (cons (list 1 (car aft)) tl) tl)) (tl3 (if hasr (cons (list 1 (car rest)) (__xam_mr_rt (nth 1 rest) psc tl2)) tl2))) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (__xam_mr_ps ps psc tl3))))))\n", _Th72),
            _Th74 = al_cons("(def __xam_mr_lam (x sc wk) (if (fx< (__xam_len x 0) 2) (cons (list 1 x) wk) (let* ((ps (nth 1 x)) (psc (__xam_bind_ps ps sc)) (aft (cdr (cdr x))) (hasr (and (pairp aft) (symbolp (car aft)) (equal (str (car aft)) \"->\") (pairp (cdr aft)))) (tl (__xam_mr_xs (if hasr (cdr (cdr aft)) aft) psc (cons (list 2 (__xam_len x 0) nil) wk))) (tl2 (if hasr (cons (list 1 (car aft)) (cons (list 1 (nth 1 aft)) tl)) tl))) (cons (list 1 (car x)) (__xam_mr_ps ps psc tl2)))))\n", _Th73),
            _Th75 = al_cons("(def __xam_mr_bn (bs osc isstar nsc racc nb x wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (__xam_mr_xs (cdr (cdr x)) nsc (cons (list 2 (__xam_len x 0) nil) wk)))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) (if isstar nsc osc)) (cons (list 1 (car b)) racc))) (fx+ nb 1) x wk) (__xam_mr_bn (cdr bs) osc isstar (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) x wk)))))\n", _Th74),
            _Th76 = al_cons("(def __xam_mr_let (x isstar sc wk) (if (or (fx< (__xam_len x 0) 2) (fx< (__xam_len (nth 1 x) 0) 0)) (cons (list 1 x) wk) (__xam_mr_bn (nth 1 x) sc isstar sc (list (list 1 (car x))) 0 x wk)))\n", _Th75),
            _Th77 = al_cons("(def __xam_mr_aft_p (pat) (and (pairp pat) (symbolp (car pat)) (not (null (car pat))) (equal (string-downcase (str (car pat))) \":after\") (pairp (cdr pat))))\n", _Th76),
            _Th78 = al_cons("(def __xam_mr_cl (cl sc mode wk) (cond ((fx< (__xam_len cl 0) 1) (cons (list 1 cl) wk)) ((fx= mode 0) (cons (list 5 cl sc) wk)) ((fx= mode 1) (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))) ((and (fx= mode 3) (__xam_mr_aft_p (car cl))) (cons (list 1 (car (car cl))) (cons (list 0 (nth 1 (car cl)) sc) (cons (list 1 (cdr (cdr (car cl)))) (cons (list 4) (cons (list 4) (__xam_mr_xs (cdr cl) sc (cons (list 2 (__xam_len cl 0) nil) wk)))))))) (t (cons (list 1 (car cl)) (__xam_mr_xs (cdr cl) (__xam_pat_lex (car cl) sc) (cons (list 2 (__xam_len cl 0) nil) wk))))))\n", _Th77),
            _Th79 = al_cons("(def __xam_mr_clr (rcls sc mode wk) (if (null rcls) wk (__xam_mr_clr (cdr rcls) sc mode (__xam_mr_cl (car rcls) sc mode wk))))\n", _Th78),
            _Th80 = al_cons("(def __xam_mr_sbn (bs osc nsc racc nb rest isif lenx wk) (if (null bs) (__xam_mr_revon racc (cons (list 2 nb nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) nsc) (__xam_mr_xs (cdr rest) osc (cons (list 2 lenx nil) wk))) (__xam_mr_xs rest nsc (cons (list 2 lenx nil) wk))))) (let ((b (car bs))) (if (and (pairp b) (fx= (__xam_len b 0) 2)) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one (car b) nsc) (cons (list 2 2 nil) (cons (list 0 (nth 1 b) nsc) (cons (list 1 (car b)) racc))) (fx+ nb 1) rest isif lenx wk) (__xam_mr_sbn (cdr bs) osc (__xam_bind_one b nsc) (cons (list 1 b) racc) (fx+ nb 1) rest isif lenx wk)))))\n", _Th79),
            _Th81 = al_cons("(def __xam_mr_some (x isif sc wk) (let ((lx (__xam_len x 0))) (if (or (fx< lx 3) (null (pairp (nth 1 x)))) (cons (list 1 x) wk) (let ((sp (nth 1 x)) (rest (cdr (cdr x)))) (cond ((and (symbolp (car sp)) (fx= (__xam_len sp 0) 2)) (let ((bsc (__xam_bind_one (car sp) sc))) (cons (list 1 (car x)) (cons (list 1 (car sp)) (cons (list 0 (nth 1 sp) sc) (cons (list 2 2 nil) (if (and isif (pairp rest)) (cons (list 0 (car rest) bsc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest bsc (cons (list 2 lx nil) wk))))))))) ((fx>= (__xam_len sp 0) 0) (__xam_mr_sbn sp sc sc (list (list 1 (car x))) 0 rest isif lx wk)) (t (cons (list 1 x) wk)))))))\n", _Th80),
            _Th82 = al_cons("(def __xam_mr_ifm (x isif sc wk) (let ((lx (__xam_len x 0))) (if (fx< lx 4) (cons (list 1 x) wk) (let* ((pat (nth 1 x)) (psc (__xam_pat_lex pat sc)) (rest (cdr (cdr (cdr x))))) (cons (list 1 (car x)) (cons (list 1 pat) (cons (list 0 (nth 2 x) sc) (if (and isif (pairp rest)) (cons (list 0 (car rest) psc) (__xam_mr_xs (cdr rest) sc (cons (list 2 lx nil) wk))) (__xam_mr_xs rest psc (cons (list 2 lx nil) wk))))))))))\n", _Th81),
            _Th83 = al_cons("(def __xam_mr_form (x hn sc wk) (cond ((__xam_mr_opq hn) (cons (list 1 x) wk)) ((equal hn \"quasiquote\") (if (fx= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 3 (nth 1 x) 0 sc) (cons (list 2 2 nil) wk))) (cons (list 1 x) wk))) ((or (equal hn \"let\") (equal hn \"let*\") (equal hn \"par-let\")) (__xam_mr_let x (equal hn \"let*\") sc wk)) ((equal hn \"lambda\") (__xam_mr_lam x sc wk)) ((or (equal hn \"bind\") (equal hn \"mv-let\")) (if (fx>= (__xam_len x 0) 3) (cons (list 1 (car x)) (cons (list 1 (nth 1 x)) (cons (list 0 (nth 2 x) sc) (__xam_mr_xs (cdr (cdr (cdr x))) (__xam_bind_ps (nth 1 x) sc) (cons (list 2 (__xam_len x 0) nil) wk))))) (cons (list 1 x) wk))) ((or (equal hn \"if-some\") (equal hn \"when-some\")) (__xam_mr_some x (equal hn \"if-some\") sc wk)) ((or (equal hn \"if-match\") (equal hn \"when-match\")) (__xam_mr_ifm x (equal hn \"if-match\") sc wk)) ((or (equal hn \"def\") (equal hn \"defun\") (equal hn \"def-\") (equal hn \"defun-local\")) (__xam_mr_def x sc wk)) ((equal hn \"cond\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 0 (cons (list 2 (__xam_len x 0) nil) wk)))) ((or (equal hn \"case\") (equal hn \"match\")) (if (fx>= (__xam_len x 0) 2) (cons (list 1 (car x)) (cons (list 0 (nth 1 x) sc) (__xam_mr_clr (reverse (cdr (cdr x))) sc (if (equal hn \"case\") 1 2) (cons (list 2 (__xam_len x 0) nil) wk)))) (cons (list 1 x) wk))) ((equal hn \"recv-match\") (cons (list 1 (car x)) (__xam_mr_clr (reverse (cdr x)) sc 3 (cons (list 2 (__xam_len x 0) nil) wk)))) ((__xam_mr_spf hn) (cons (list 6 x sc) wk)) (t (cons (list 5 x sc) wk))))\n", _Th82),
            _Th84 = al_cons("(def __xam_mr_ex (x sc m wk) (cond ((symbolp x) (cons (list 1 (__xam_mr_sym x sc m)) wk)) ((or (null (pairp x)) (fx< (__xam_len x 0) 0)) (cons (list 1 x) wk)) ((or (null (car x)) (null (symbolp (car x)))) (cons (list 5 x sc) wk)) (t (__xam_mr_form x (string-downcase (str (car x))) sc wk))))\n", _Th83),
            _Th85 = al_cons("(def __xam_mr_qq (q d sc wk) (if (null (pairp q)) (cons (list 1 q) wk) (let* ((hd (car q)) (hn (if (and (symbolp hd) (not (null hd))) (string-downcase (str hd)) \"\")) (one (and (pairp (cdr q)) (null (cdr (cdr q)))))) (cond ((and one (or (equal hn \"unquote\") (equal hn \"unquote-splicing\"))) (cons (list 1 hd) (cons (if (fx= d 0) (list 0 (nth 1 q) sc) (list 3 (nth 1 q) (fx- d 1) sc)) (cons (list 2 2 nil) wk)))) ((and one (equal hn \"quasiquote\")) (cons (list 1 hd) (cons (list 3 (nth 1 q) (fx+ d 1) sc) (cons (list 2 2 nil) wk)))) (t (cons (list 3 hd d sc) (cons (list 3 (cdr q) d sc) (cons (list 4) wk))))))))\n", _Th84),
            _Th86 = al_cons("(def __xam_mr_run (wk vs m) (if (null wk) (car vs) (let* ((it (car wk)) (rem (cdr wk)) (k (car it))) (cond ((fx= k 0) (__xam_mr_run (__xam_mr_ex (nth 1 it) (nth 2 it) m rem) vs m)) ((fx= k 1) (__xam_mr_run rem (cons (nth 1 it) vs) m)) ((fx= k 2) (__xam_mr_run rem (__xam_mr_pop (nth 1 it) vs (nth 2 it)) m)) ((fx= k 3) (__xam_mr_run (__xam_mr_qq (nth 1 it) (nth 2 it) (nth 3 it) rem) vs m)) ((fx= k 4) (__xam_mr_run rem (cons (cons (car (cdr vs)) (car vs)) (cdr (cdr vs))) m)) ((fx= k 5) (__xam_mr_run (__xam_mr_xs (nth 1 it) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem)) vs m)) (t (__xam_mr_run (cons (list 1 (car (nth 1 it))) (__xam_mr_xs (cdr (nth 1 it)) (nth 2 it) (cons (list 2 (__xam_len (nth 1 it) 0) nil) rem))) vs m))))))\n", _Th85),
            _Th87 = al_cons("(def __xam_mr (x sc m) (__xam_mr_run (list (list 0 x sc)) nil m))\n", _Th86),
            _Th88 = al_cons("(def __xam_expand_batch_l (pairs mid tot acc) (if (null pairs) (list (reverse acc) mid (car tot)) (let* ((p (car pairs)) (r (__xam_top_loop (list (cdr p)) mid tot nil))) (__xam_expand_batch_l (cdr pairs) (nth 1 r) (nth 2 r) (cons (cons (car p) (car r)) acc)))))\n", _Th87),
            _Th89 = al_cons("(def __xam_expand_batch (pairs start-id start-tot seed-mgs) (__xam_expand_batch_l pairs start-id (cons start-tot (__xam_gm0 (__xam_ids_put seed-mgs (__xam_mg_collect (list pairs) (make-map))))) nil))\n", _Th88),
            _Th90 = al_cons("(def __xam_flat_l (stk out) (if (null stk) out (let ((x (car stk)) (rem (cdr stk))) (cond ((pairp x) (__xam_flat_l (cons (cdr x) (cons (car x) rem)) (cons 0 out))) ((vecp x) (__xam_flat_l (__xam_push_vec x 0 (len x) rem) (cons (fx+ (len x) 1) out))) (t (__xam_flat_l rem (cons (list x) out)))))))\n", _Th89),
            al_cons("(def __xam_expand_batch_flat (pairs start-id start-tot seed-mgs) (let ((r (__xam_expand_batch pairs start-id start-tot seed-mgs))) (list (__xam_flat_l (list (car r)) nil) (nth 1 r) (nth 2 r))))\n", _Th90)
        end
    ).

%% True when the bytes of `s` from `i` to `n` are all ASCII digits.
xa_umac_digits_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case ((al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
            true -> xa_umac_digits_p(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True for `__xam_m<digits>`, the name of a compiled user macro (xa-umac-compile-one).
xa_umac_mac_fn_name_p(Nm) ->
    case (al_len(Nm) > 7) of
        true ->
            case (al_sub(Nm, 0, 7) =:= "__xam_m") of
                true ->
                    xa_umac_digits_p(Nm, 7, al_len(Nm));
                false -> nil
            end;
        false -> nil
    end.

%% True when `x` is a proper list headed by the symbol named `name` (lowercase).
xa_umac_shd_head_p(X, Name) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case is_atom(al_car(X)) of
                true ->
                    case (not al_null(al_car(X))) of
                        true ->
                            case al_truthy(xa_proper_list_p(X)) of
                                true ->
                                    (string:lowercase(al_str(al_car(X))) =:= Name);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `ps` is a proper list of symbols (a parameter list).
xa_umac_shd_syms_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case ((is_list(Ps) andalso Ps =/= []) andalso is_atom(al_car(Ps))) of
            true -> xa_umac_shd_syms_p(al_cdr(Ps));
            false -> nil
        end
    end.

%% Add the lowercase names of the symbols of the list `ps` to the set `bnd`.
xa_umac_shd_bind(Ps, Bnd) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Bnd;
        false -> case (is_atom(al_car(Ps)) andalso (not al_null(al_car(Ps)))) of
            true -> xa_umac_shd_bind(al_cdr(Ps), xa_avl_put(string:lowercase(al_str(al_car(Ps))), true, Bnd));
            false -> xa_umac_shd_bind(al_cdr(Ps), Bnd)
        end
    end.

%% Add the lowercase binder names of the `(name init)` bindings `bs` to the set `bnd`.
xa_umac_shd_bind_bs(Bs, Bnd) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Bnd;
        false -> xa_umac_shd_bind_bs(al_cdr(Bs), xa_umac_shd_bind([al_car(al_car(Bs))], Bnd))
    end.

%% True when `bs` is a proper list of `(name init)` bindings.
xa_umac_shd_bnds_ok_p(Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case ((is_list(Bs) andalso Bs =/= []) andalso
            al_pairp(al_car(Bs)) andalso
            al_truthy(xa_proper_list_p(al_car(Bs))) andalso
            (xa_list_len(al_car(Bs)) =:= 2) andalso
            is_atom(al_car(al_car(Bs))) andalso
            (not al_null(al_car(al_car(Bs))))) of
            true -> xa_umac_shd_bnds_ok_p(al_cdr(Bs));
            false -> nil
        end
    end.

%% True when every clause of `cls` is a proper list of at least one form.
xa_umac_shd_cls_ok_p(Cls) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false -> case ((is_list(Cls) andalso Cls =/= []) andalso
            al_pairp(al_car(Cls)) andalso
            al_truthy(xa_proper_list_p(al_car(Cls)))) of
            true -> xa_umac_shd_cls_ok_p(al_cdr(Cls));
            false -> nil
        end
    end.

%% Reverse the list `racc` onto `tl`.
xa_umac_shd_revon(Racc, Tl) ->
    case (Racc =:= nil orelse Racc =:= []) of
        true -> Tl;
        false -> xa_umac_shd_revon(al_cdr(Racc), al_cons(al_car(Racc), Tl))
    end.

%% The `(0 x bnd)` work items of the expressions `xs`, in order, before `tail` (see xa-umac-shd-run).
xa_umac_shd_seq(Xs, Bnd, Tail) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Tail;
        false -> xa_umac_shd_revon(xa_umac_shd_seq_rev(Xs, Bnd, nil), Tail)
    end.

%% The `(0 x bnd)` work items of `xs` in reverse order.
xa_umac_shd_seq_rev(Xs, Bnd, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_umac_shd_seq_rev(al_cdr(Xs), Bnd, al_cons([0, al_car(Xs), Bnd], Acc))
    end.

%% Work items rebuilding the `(name init)` bindings `bs` before `tail`: each initializer sees `bnd` plus, when `star`
%% (`let*`), the earlier binders.
xa_umac_shd_bwk(Bs, Star, Bnd, Racc, Tail) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> xa_umac_shd_revon(Racc, Tail);
        false ->
            B = al_car(Bs),
            xa_umac_shd_bwk(
                al_cdr(Bs),
                Star,
                case al_truthy(Star) of
                    true -> xa_umac_shd_bind([al_car(B)], Bnd);
                    false -> Bnd
                end,
                [[2, 2] | [[0, al_nth(1, B), Bnd] | al_cons([1, al_car(B)], Racc)]],
                Tail
            )
    end.

%% Work items rebuilding the clauses `cls` (all proper lists) before `tail`; with `keyed` (`case`) a clause's first
%% element is data.
xa_umac_shd_cls(Rcls, Keyed, Bnd, Tail) ->
    case (Rcls =:= nil orelse Rcls =:= []) of
        true -> Tail;
        false ->
            Cl = al_car(Rcls),
            xa_umac_shd_cls(
                al_cdr(Rcls),
                Keyed,
                Bnd,
                case al_truthy(Keyed) of
                    true -> al_cons([1, al_car(Cl)], xa_umac_shd_seq(al_cdr(Cl), Bnd, al_cons([2, xa_list_len(Cl)], Tail)));
                    false -> xa_umac_shd_seq(Cl, Bnd, al_cons([2, xa_list_len(Cl)], Tail))
                end
            )
    end.

%% Queue the rewrite of expression `x` (local names `bnd` bound) onto `wk`. Calls of builtins, `__xam_` functions and
%% `__xa_b_` aliases and the forms `if`/`and`/`or`/`when`/`unless`/`progn`, `let`/`let*`/`par-let` with `(name init)`
%% bindings, `lambda` with a plain parameter list, `cond` and `case` are rewritten; a shadowed builtin head that no
%% local binds becomes its alias. Every other form is kept as written.
xa_umac_shd_ex(X, Bnd, Snames, Wk) ->
    case (al_null((is_list(X) andalso X =/= [])) orelse
        al_null(is_atom(al_car(X))) orelse
        al_null(al_car(X)) orelse
        al_null(xa_proper_list_p(X))) of
        true -> al_cons([1, X], Wk);
        false ->
            Hn = string:lowercase(al_str(al_car(X))),
            N = xa_list_len(X),
            case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                true -> case ((N >= 2) andalso al_truthy(xa_umac_shd_bnds_ok_p(al_nth(1, X)))) of
                    true ->
                        al_cons([1, al_car(X)], xa_umac_shd_bwk(
    al_nth(1, X),
    (Hn =:= "let*"),
    Bnd,
    nil,
    al_cons([2, xa_list_len(al_nth(1, X))], xa_umac_shd_seq(al_cdr(al_cdr(X)), xa_umac_shd_bind_bs(al_nth(1, X), Bnd), al_cons([2, N], Wk)))
));
                    false -> al_cons([1, X], Wk)
                end;
                false -> case (Hn =:= "lambda") of
                    true -> case ((N >= 2) andalso
                        al_truthy(xa_umac_shd_syms_p(al_nth(1, X))) andalso
                        (not ((N >= 3) andalso is_atom(al_nth(2, X)) andalso (al_str(al_nth(2, X)) =:= "->")))) of
                        true -> [[1, al_car(X)] | al_cons([1, al_nth(1, X)], xa_umac_shd_seq(al_cdr(al_cdr(X)), xa_umac_shd_bind(al_nth(1, X), Bnd), al_cons([2, N], Wk)))];
                        false -> al_cons([1, X], Wk)
                    end;
                    false -> case (Hn =:= "cond") of
                        true -> case al_truthy(xa_umac_shd_cls_ok_p(al_cdr(X))) of
                            true -> al_cons([1, al_car(X)], xa_umac_shd_cls(lists:reverse(al_cdr(X)), nil, Bnd, al_cons([2, N], Wk)));
                            false -> al_cons([1, X], Wk)
                        end;
                        false -> case (Hn =:= "case") of
                            true -> case ((N >= 2) andalso al_truthy(xa_umac_shd_cls_ok_p(al_cdr(al_cdr(X))))) of
                                true -> [[1, al_car(X)] | al_cons([0, al_nth(1, X), Bnd], xa_umac_shd_cls(lists:reverse(al_cdr(al_cdr(X))), true, Bnd, al_cons([2, N], Wk)))];
                                false -> al_cons([1, X], Wk)
                            end;
                            false -> case ((Hn =:= "if") orelse
                                (Hn =:= "and") orelse
                                (Hn =:= "or") orelse
                                (Hn =:= "when") orelse
                                (Hn =:= "unless") orelse
                                (Hn =:= "progn") orelse
                                al_truthy(xa_umac_xam_pfx_p(Hn)) orelse
                                al_truthy(xa_bi_alias_p(Hn)) orelse
                                (not al_null(xa_builtin_info(Hn)))) of
                                true -> al_cons([
    1,
    case (al_truthy(xa_str_in_list_p(Hn, Snames)) andalso al_null(xa_avl_get(Hn, Bnd))) of
        true -> al_sym(("__xa_b_" ++ Hn));
        false -> al_car(X)
    end
], xa_umac_shd_seq(al_cdr(X), Bnd, al_cons([2, N], Wk)));
                                false -> al_cons([1, X], Wk)
                            end
                        end
                    end
                end
            end
    end.

%% Explicit-stack engine of xa-umac-shield-forms: work item `(0 x bnd)` rewrites expression `x`, `(1 v)` pushes `v` and
%% `(2 n)` pops the last `n` values into one list; returns the final value.
xa_umac_shd_run(Wk, Vs, Snames) ->
    case (Wk =:= nil orelse Wk =:= []) of
        true -> al_car(Vs);
        false ->
            It = al_car(Wk),
            K = al_car(It),
            case (K =:= 0) of
                true -> xa_umac_shd_run(xa_umac_shd_ex(al_nth(1, It), al_nth(2, It), Snames, al_cdr(Wk)), Vs, Snames);
                false -> case (K =:= 1) of
                    true -> xa_umac_shd_run(al_cdr(Wk), al_cons(al_nth(1, It), Vs), Snames);
                    false -> Pk = xa_umac_unflat_pop(al_nth(1, It), Vs, nil),
                    xa_umac_shd_run(al_cdr(Wk), al_cons(al_car(Pk), al_cdr(Pk)), Snames)
                end
            end
    end.

%% The shielded expressions `xs` (local names `bnd` bound).
xa_umac_shd_exprs(Xs, Bnd, Snames) ->
    xa_umac_shd_run(xa_umac_shd_seq(Xs, Bnd, [[2, xa_list_len(Xs)]]), nil, Snames).

%% True when `bs` are the argument bindings of xa-umac-build-bnds: `(name (nth K __xam_args))` or
%% `(name (__xam_drop K __xam_args))`.
xa_umac_shd_argbs_p(Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case ((is_list(Bs) andalso Bs =/= []) andalso
            al_pairp(al_car(Bs)) andalso
            al_truthy(xa_proper_list_p(al_car(Bs))) andalso
            (xa_list_len(al_car(Bs)) =:= 2) andalso
            al_truthy(begin
                E = al_nth(1, al_car(Bs)),
                case (al_truthy(xa_umac_shd_head_p(E, "nth")) orelse al_truthy(xa_umac_shd_head_p(E, "__xam_drop"))) of
                    true ->
                        ((xa_list_len(E) =:= 3) andalso
                            is_number(al_nth(1, E)) andalso
                            is_atom(al_nth(2, E)) andalso
                            (string:lowercase(al_str(al_nth(2, E))) =:= "__xam_args"));
                    false -> nil
                end
            end)) of
            true -> xa_umac_shd_argbs_p(al_cdr(Bs));
            false -> nil
        end
    end.

%% Shield the argument bindings `bs` (see xa-umac-shd-argbs-p).
xa_umac_shd_argbs(Bs, Bnd, Snames, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_umac_shd_argbs(
                al_cdr(Bs),
                Bnd,
                Snames,
                al_cons([al_car(al_car(Bs)), al_car(xa_umac_shd_exprs(al_cdr(al_car(Bs)), Bnd, Snames))], Acc)
            )
    end.

%% A compiled macro `(defun __xam_m<N> (__xam_args __xam_mid) (if CHECK ERROR INNER))` (xa-umac-compile-one): shield the
%% argument CHECK, the ERROR call and, when INNER is the argument `let` of xa-umac-build-bnds, its initializers; the macro
%% body (INNER or the body of that `let`) stays as written. Any other shape is returned as is.
xa_umac_shd_macfn(F, Bnd, Snames) ->
    E = al_nth(3, F),
    case ((not (xa_list_len(F) =:= 4)) orelse
        al_null(xa_umac_shd_head_p(E, "if")) orelse
        (not (xa_list_len(E) =:= 4))) of
        true -> F;
        false ->
            In = al_nth(3, E),
            In2 = case (al_truthy(xa_umac_shd_head_p(In, "let")) andalso
                (xa_list_len(In) =:= 3) andalso
                al_pairp(al_nth(1, In)) andalso
                al_truthy(xa_umac_shd_argbs_p(al_nth(1, In)))) of
                true -> [al_car(In), xa_umac_shd_argbs(al_nth(1, In), Bnd, Snames, nil), al_nth(2, In)];
                false -> In
            end,
            Ce = xa_umac_shd_exprs([al_nth(1, E), al_nth(2, E)], Bnd, Snames),
            [al_car(F), al_nth(1, F), al_nth(2, F), [al_car(E), al_car(Ce), al_nth(1, Ce), In2]]
    end.

%% Shield one top-level form: a generated `__xam_` definition gets aliased builtin call heads (a compiled macro only
%% outside its body); every other form is returned as is.
xa_umac_shd_top(F, Snames) ->
    Hn = case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (not al_null(al_car(F))) andalso
        al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_truthy(xa_proper_list_p(F))) of
        true -> string:lowercase(al_str(al_car(F)));
        false -> ""
    end,
    Nm = case (((Hn =:= "defun") orelse (Hn =:= "def")) andalso
        is_atom(al_nth(1, F)) andalso
        (not al_null(al_nth(1, F)))) of
        true -> string:lowercase(al_str(al_nth(1, F)));
        false -> ""
    end,
    Ps = case (Nm =:= "") of
        true -> nil;
        false -> al_nth(2, F)
    end,
    case (al_null(xa_umac_xam_pfx_p(Nm)) orelse
        al_truthy(xa_mod_xam_mangled_p(Nm)) orelse
        al_null(xa_umac_shd_syms_p(Ps))) of
        true -> F;
        false -> case al_truthy(xa_umac_mac_fn_name_p(Nm)) of
            true -> xa_umac_shd_macfn(F, xa_umac_shd_bind(Ps, nil), Snames);
            false -> [al_car(F) | [al_nth(1, F) | al_cons(Ps, xa_umac_shd_exprs(al_cdr(al_cdr(al_cdr(F))), xa_umac_shd_bind(Ps, nil), Snames))]]
        end
    end.

%% Respell the call heads of the builtins `snames` the unit shadows in the generated `__xam_` definitions of the defmacro
%% expander's expanded scratch `forms` to their `__xa_b_` aliases (see the section comment).
xa_umac_shield_forms(Forms, Snames) ->
    xa_umac_shd_top_loop(Forms, Snames, nil).

%% Shield each top-level form of `forms` (xa-umac-shd-top).
xa_umac_shd_top_loop(Forms, Snames, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_umac_shd_top_loop(al_cdr(Forms), Snames, al_cons(xa_umac_shd_top(al_car(Forms), Snames), Acc))
    end.

%% Build an AVL set of lowercase macro names ready to expand in the current wave.
xa_umac_ready_set(Ready, Acc) ->
    case (Ready =:= nil orelse Ready =:= []) of
        true -> Acc;
        false ->
            Mn = string:lowercase(al_str(al_nth(1, al_car(Ready)))),
            xa_umac_ready_set(al_cdr(Ready), xa_avl_put(Mn, true, Acc))
    end.

%% Set ASCII first-byte bit `c` in 61-bit-fixnum-safe triple mask `#(m0 m1 m2 hi-p)`.
% local
xa_umac_mask_add_byte(C, M0, M1, M2, Hi) ->
    case (C < 60) of
        true -> al_vec([(M0 bor al_wrap((1 bsl (C band 63)))), M1, M2, Hi]);
        false -> case (C < 120) of
            true -> al_vec([M0, (M1 bor al_wrap((1 bsl (al_wrap((C - 60)) band 63)))), M2, Hi]);
            false -> case (C < 128) of
                true -> al_vec([M0, M1, (M2 bor al_wrap((1 bsl (al_wrap((C - 120)) band 63)))), Hi]);
                false -> al_vec([M0, M1, M2, true])
            end
        end
    end.

%% Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros.
% local
xa_umac_build_rmeta(Ready, Rset, M0, M1, M2, Hi) ->
    xa_umac_build_rmeta_ex(Ready, Rset, M0, M1, M2, Hi, 0, 0, 0, 0, nil).

%% Test whether symbol `s` could match `rmeta`, rejecting non-matching length, first byte, or last byte without hashing `rset`.
% local
xa_umac_sym_in_rmeta_p(S, Rmeta) ->
    Raw = al_str(S),
    N = al_len(Raw),
    case (N =:= 0) of
        true -> xa_sb_has_p("", al_at(Rmeta, 0));
        false -> case ((al_at(Rmeta, 5) band al_wrap((1 bsl (case (N < 60) of
            true -> N;
            false -> 60
        end band 63)))) =:= 0) of
            true -> nil;
            false -> C = al_at(Raw, 0),
            Cand1 = case (C < 60) of
                true -> (not ((al_at(Rmeta, 1) band al_wrap((1 bsl (C band 63)))) =:= 0));
                false -> case (C < 120) of
                    true -> (not ((al_at(Rmeta, 2) band al_wrap((1 bsl (al_wrap((C - 60)) band 63)))) =:= 0));
                    false -> case (C < 128) of
                        true -> (not ((al_at(Rmeta, 3) band al_wrap((1 bsl (al_wrap((C - 120)) band 63)))) =:= 0));
                        false -> al_at(Rmeta, 4)
                    end
                end
            end,
            case (not al_truthy(Cand1)) of
                true -> nil;
                false ->
                    Lc = al_at(Raw, al_wrap((N - 1))),
                    Cand2 = case (Lc < 60) of
                        true -> (not ((al_at(Rmeta, 6) band al_wrap((1 bsl (Lc band 63)))) =:= 0));
                        false -> case (Lc < 120) of
                            true -> (not ((al_at(Rmeta, 7) band al_wrap((1 bsl (al_wrap((Lc - 60)) band 63)))) =:= 0));
                            false -> case (Lc < 128) of
                                true -> (not ((al_at(Rmeta, 8) band al_wrap((1 bsl (al_wrap((Lc - 120)) band 63)))) =:= 0));
                                false -> al_at(Rmeta, 9)
                            end
                        end
                    end,
                    case al_truthy(Cand2) of
                        true ->
                            Rset = al_at(Rmeta, 0),
                            case xa_sb_has_p(Raw, Rset) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(xa_str_has_upper_p(Raw, 0, N)) of
                                        true ->
                                            xa_sb_has_p(string:lowercase(Raw), Rset);
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end
            end
        end
    end.

%% Fast first-byte-filtered cdr-spine scan checking whether `x` mentions any macro in `rmeta`.
% local
xa_umac_mentions_fast_spine(X, Rem, Rmeta) ->
    case (is_list(X) andalso X =/= []) of
        true -> Hd = al_car(X),
        Tl = al_cdr(X),
        case (is_list(Hd) andalso Hd =/= []) of
            true -> xa_umac_mentions_fast_spine(
                Hd,
                case (Tl =:= nil orelse Tl =:= []) of
                    true -> Rem;
                    false -> al_cons(Tl, Rem)
                end,
                Rmeta
            );
            false -> case (is_atom(Hd) andalso al_truthy(xa_umac_sym_in_rmeta_p(Hd, Rmeta))) of
                true -> true;
                false -> xa_umac_mentions_fast_spine(Tl, Rem, Rmeta)
            end
        end;
        false -> case (is_atom(X) andalso al_truthy(xa_umac_sym_in_rmeta_p(X, Rmeta))) of
            true -> true;
            false -> case (Rem =:= nil orelse Rem =:= []) of
                true -> nil;
                false -> xa_umac_mentions_fast_spine(al_car(Rem), al_cdr(Rem), Rmeta)
            end
        end
    end.

%% Scan one cdr spine for macro name mentions, queuing only nested pairs.
xa_umac_mentions_spine(X, Rem, Rset) ->
    case (is_list(X) andalso X =/= []) of
        true -> Hd = al_car(X),
        case (is_list(Hd) andalso Hd =/= []) of
            true -> xa_umac_mentions_spine(Hd, al_cons(al_cdr(X), Rem), Rset);
            false -> case (is_atom(Hd) andalso al_truthy(xa_sb_has_p(string:lowercase(al_str(Hd)), Rset))) of
                true -> true;
                false -> xa_umac_mentions_spine(al_cdr(X), Rem, Rset)
            end
        end;
        false -> case (is_atom(X) andalso al_truthy(xa_sb_has_p(string:lowercase(al_str(X)), Rset))) of
            true -> true;
            false -> xa_umac_mentions_any(Rem, Rset)
        end
    end.

%% Fast pre-filter checking whether a top-level form mentions any macro name in `rset` before shipping it to the sandbox.
xa_umac_mentions_any(Stk, Rset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> xa_umac_mentions_spine(al_car(Stk), al_cdr(Stk), Rset)
    end.

%% First-byte-filtered partition loop avoiding `string-downcase` on 95%+ of AST symbols.
% local
xa_umac_partition_fast(Forms, Rmeta, Idx, Skel, Work) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(lists:reverse(Skel), lists:reverse(Work));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                ((al_car(F) =:= defmacro) orelse (string:lowercase(al_str(al_car(F))) =:= "defmacro")) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F)) andalso
                al_truthy(xa_umac_sym_in_rmeta_p(al_nth(1, F), Rmeta))) of
                true -> xa_umac_partition_fast(al_cdr(Forms), Rmeta, Idx, Skel, Work);
                false -> case al_truthy(xa_umac_mentions_fast_spine(F, nil, Rmeta)) of
                    true -> xa_umac_partition_fast(
                        al_cdr(Forms),
                        Rmeta,
                        al_wrap((Idx + 1)),
                        al_cons(al_cons(slot, Idx), Skel),
                        al_cons(al_cons(Idx, F), Work)
                    );
                    false -> xa_umac_partition_fast(al_cdr(Forms), Rmeta, Idx, al_cons(al_cons(keep, F), Skel), Work)
                end
            end
    end.

%% Partition program forms into untouched `(keep . form)` entries, dropped ready `defmacro`s, and `(idx . form)` sandbox work items.
xa_umac_partition(Forms, Rset, Idx, Skel, Work) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(lists:reverse(Skel), lists:reverse(Work));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "defmacro") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F)) andalso
                (not al_null(xa_avl_get(string:lowercase(al_str(al_nth(1, F))), Rset)))) of
                true -> xa_umac_partition(al_cdr(Forms), Rset, Idx, Skel, Work);
                false -> case al_truthy(xa_umac_mentions_any([F], Rset)) of
                    true -> xa_umac_partition(
                        al_cdr(Forms),
                        Rset,
                        (Idx + 1),
                        al_cons(al_cons(slot, Idx), Skel),
                        al_cons(al_cons(Idx, F), Work)
                    );
                    false -> xa_umac_partition(al_cdr(Forms), Rset, Idx, al_cons(al_cons(keep, F), Skel), Work)
                end
            end
    end.

%% Take up to `n` work items from the front of the macro-expansion queue for one sandbox batch.
xa_umac_take_n(Xs, N, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N =< 0)) of
        true -> al_cons(lists:reverse(Acc), Xs);
        false -> xa_umac_take_n(al_cdr(Xs), (N - 1), al_cons(al_car(Xs), Acc))
    end.

%% Record expanded `(idx . forms)` results returned by one sandbox batch into the splice lookup AVL map.
xa_umac_put_batch(Pairs, Amap) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Amap;
        false ->
            P = al_car(Pairs),
            xa_umac_put_batch(al_cdr(Pairs), xa_avl_put(al_str(al_car(P)), al_cdr(P), Amap))
    end.

%% Reconstruct the full program form list by splicing expanded sandbox results back into the skeleton order.
xa_umac_splice_skel(Skel, Amap, Acc) ->
    case (Skel =:= nil orelse Skel =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Skel),
            case (al_car(It) =:= keep) of
                true -> xa_umac_splice_skel(al_cdr(Skel), Amap, al_cons(al_cdr(It), Acc));
                false ->
                    Hit = xa_avl_get(al_str(al_cdr(It)), Amap),
                    xa_umac_splice_skel(
                        al_cdr(Skel),
                        Amap,
                        xa_rev_prepend(
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> nil;
                                false -> al_cdr(Hit)
                            end,
                            Acc
                        )
                    )
            end
    end.

%% Detect sandbox OOM errors so `xa-umac-exec-batches` can halve the batch size and retry.
xa_umac_is_oom_err_p(Msg) ->
    (is_list(Msg) andalso (Msg =:= "Sandbox memory limit exceeded")).

%% Compile-time CPU budget for macro expansion. Every sandbox batch (at most 512 top-level forms) gets
%% xa-umac-batch-fuel (5e7, the runaway-expansion guard) plus xa-umac-site-fuel (1e6) per macro CALL (macro name in
%% head position outside quoted data) in the batch, at most xa-umac-pair-fuel (3e4) per code pair of the batch (so the
%% bonus is also bounded by the source size); each batch also credits that same allowance to the per-compilation pool, which starts at
%% xa-umac-total-fuel (2e8) and is capped at xa-umac-fuel-cap (1e9). So the total scales with the number of macro
%% call sites. Compiling src/xa_compiler_all.aln needs 2.4e6 steps in total (5.5e5 in the largest batch).
xa_umac_batch_fuel() ->
    50000000.

%% Return the initial per-compilation macro-expansion CPU step pool (2e8 steps).
xa_umac_total_fuel() ->
    200000000.

%% Return the per-macro-call-site fuel allowance (1e6 steps) added to each batch and the total pool.
xa_umac_site_fuel() ->
    1000000.

%% Return the hard upper cap (1e9 steps) on the per-compilation macro-expansion fuel pool.
xa_umac_fuel_cap() ->
    1000000000.

%% Return the per-code-pair fuel cap (3e4 steps) bounding the macro-site bonus by batch source size.
xa_umac_pair_fuel() ->
    30000.

%% Detect sandbox fuel exhaustion errors to report a clear macro step-budget message when the total pool runs dry.
xa_umac_fuel_err_p(Msg) ->
    (is_list(Msg) andalso (Msg =:= "Sandbox fuel limit exceeded")).

%% Strip lexical environments from `(expr . lex)` quasiquote-unquote pairs for macro call-site counting.
xa_umac_unq_forms(Ents, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> Acc;
        false -> xa_umac_unq_forms(al_cdr(Ents), al_cons(al_car(al_car(Ents)), Acc))
    end.

%% (calls . pairs) of a batch: macro-name occurrences in CALL position outside quote/quasiquote data (the unquote
%% operands of a quasiquote are code), and the number of code pairs (the source size the per-call bonus is bounded by)
xa_umac_count_sites(Stk, Rset, N, P) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(N, P);
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(X) andalso X =/= [])) of
                true -> xa_umac_count_sites(Rem, Rset, N, P);
                false ->
                    Hd = al_car(X),
                    case (is_atom(Hd) andalso
                        ((string:lowercase(al_str(Hd)) =:= "quote") orelse
                            (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit"))) of
                        true -> xa_umac_count_sites(Rem, Rset, N, (P + 1));
                        false -> case (is_atom(Hd) andalso
                            (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                            al_pairp(al_cdr(X)) andalso
                            al_null(al_cdr(al_cdr(X)))) of
                            true -> xa_umac_count_sites(
                                xa_umac_unq_forms(xa_umac_push_qq_unq([al_cons(al_nth(1, X), 0)], nil, nil), Rem),
                                Rset,
                                N,
                                (P + 1)
                            );
                            false -> xa_umac_count_sites(
                                xa_mod_push_any(X, Rem),
                                Rset,
                                case (is_atom(Hd) andalso (not al_null(xa_avl_get(string:lowercase(al_str(Hd)), Rset)))) of
                                    true -> (N + 1);
                                    false -> N
                                end,
                                (P + 1)
                            )
                        end
                    end
            end
    end.

%% Compute a batch's dynamic fuel bonus as `min(calls * site_fuel, pairs * pair_fuel)`.
xa_umac_allow(Stk, Rset) ->
    Cp = xa_umac_count_sites(Stk, Rset, 0, 0),
    A = (xa_umac_site_fuel() * al_car(Cp)),
    B = (xa_umac_pair_fuel() * al_cdr(Cp)),
    case (A < B) of
        true -> A;
        false -> B
    end.

%% Cold-bootstrap host probe: the Stage-0 VM's `xa-jit-sandbox-stats` is plain `xa-jit-sandbox` (2-slot `#(tag val)`),
%% while every native result carries stats, even the `#(err msg 0 0 ns)` a NUL in the name returns before any compile.
% !caps: !jit
xa_umac_stage0_host_p() ->
    (al_len(xa_jit_sandbox_stats(nil, ("__xam_probe" ++ bytes_byte(0)), nil, "none", 1, 1)) =:= 2).

%% Caps of the expander's scratch sandbox: the non-forgeable `xa-macro-scratch-caps` marker on native hosts, else "none"
%% on the Stage-0 VM, whose interpreted sandbox takes only caps strings and never type-checks (the marker is moot).
% !caps: !jit
xa_umac_scratch_caps() ->
    case al_truthy(xa_umac_stage0_host_p()) of
        true -> "none";
        false -> xa_macro_scratch_caps()
    end.

%% One expansion attempt of walker entry `fn` within `min(avail, blim)` steps (a step-budget error when none are left).
% !caps: !jit
xa_umac_run_batch(Bundle, Fn, Args, Avail, Blim) ->
    Cap = case (Avail < Blim) of
        true -> Avail;
        false -> Blim
    end,
    case (Cap =< 0) of
        true -> al_vec([err, "Macro expansion step budget exceeded", 0, 0]);
        false -> xa_jit_sandbox_stats(Bundle, Fn, Args, xa_umac_scratch_caps(), 67108864, Cap)
    end.

%% Steps a sandbox result reports in its stats slot 2 (0 for the Stage-0 VM's plain `#(tag val)` results).
xa_umac_res_used(Res) ->
    case ((is_tuple(Res) andalso element(1, Res) =:= al_vec) andalso
        (al_len(Res) > 2) andalso
        is_number(al_at(Res, 2))) of
        true -> al_at(Res, 2);
        false -> 0
    end.

%% The sandbox result copy refuses values nested deeper than 256 levels; the batch is then rerun flat.
xa_umac_depth_err_p(Msg) ->
    (is_list(Msg) andalso
        ((Msg =:= "Maximum recursion depth exceeded") orelse
            (Msg =:= "Maximum recursion depth exceeded\n"))).

%% Pop `n` decoder stack values: `(values-in-push-order . rest-of-stack)`.
xa_umac_unflat_pop(N, Vs, Acc) ->
    case (N =< 0) of
        true -> al_cons(Acc, Vs);
        false -> xa_umac_unflat_pop((N - 1), al_cdr(Vs), al_cons(al_car(Vs), Acc))
    end.

%% Decode the postfix tokens of `__xam_flat_l` (`(x)` pushes atom x, 0 conses the top two values, n >= 1 packs the
%% top n - 1 into a vector) on an explicit stack, so any nesting depth rebuilds without native recursion.
xa_umac_unflat_loop(Toks, Vs) ->
    case (Toks =:= nil orelse Toks =:= []) of
        true -> al_car(Vs);
        false -> case al_pairp(al_car(Toks)) of
            true -> xa_umac_unflat_loop(al_cdr(Toks), al_cons(al_car(al_car(Toks)), Vs));
            false -> case (al_car(Toks) =:= 0) of
                true -> xa_umac_unflat_loop(
                    al_cdr(Toks),
                    al_cons(al_cons(al_car(al_cdr(Vs)), al_car(Vs)), al_cdr(al_cdr(Vs)))
                );
                false -> Pk = xa_umac_unflat_pop((al_car(Toks) - 1), Vs, nil),
                xa_umac_unflat_loop(al_cdr(Toks), al_cons(al_apply(vec, al_car(Pk)), al_cdr(Pk)))
            end
        end
    end.

%% Run macro-expansion batches inside capability-free (`xa-umac-scratch-caps`) `xa-jit-sandbox-stats`, halving batch
%% size on OOM, rerunning too deeply nested results flat (`__xam_expand_batch_flat`), and accounting fuel.
% !caps: !jit
xa_umac_exec_batches(Bundle, Work, CurId, CurTot, Amap, FirstP, Bsize, Left, Rset, SeedMgs) ->
    case ((Work =:= nil orelse Work =:= []) andalso (FirstP =:= nil orelse FirstP =:= [])) of
        true -> [true | [Amap, CurId, CurTot, Left]];
        false ->
            Tk = xa_umac_take_n(Work, Bsize, nil),
            Chunk = al_car(Tk),
            Rem = al_cdr(Tk),
            Allow = xa_umac_allow([Chunk], Rset),
            Avail = begin
                A = (Left + Allow),
                case (A < xa_umac_fuel_cap()) of
                    true -> A;
                    false -> xa_umac_fuel_cap()
                end
            end,
            Blim = (xa_umac_batch_fuel() + Allow),
            Args = [Chunk, CurId, CurTot, SeedMgs],
            Res0 = xa_umac_run_batch(Bundle, "__xam_expand_batch", Args, Avail, Blim),
            Used0 = xa_umac_res_used(Res0),
            FlatP = case (not (al_at(Res0, 0) =:= ok)) of
                true ->
                    xa_umac_depth_err_p(al_at(Res0, 1));
                false -> nil
            end,
            Avail1 = case al_truthy(FlatP) of
                true -> (Avail - Used0);
                false -> Avail
            end,
            Res1 = case al_truthy(FlatP) of
                true -> xa_umac_run_batch(Bundle, "__xam_expand_batch_flat", Args, Avail1, Blim);
                false -> Res0
            end,
            Res = case (al_truthy(FlatP) andalso (al_at(Res1, 0) =:= ok)) of
                true -> al_vec([ok, al_cons(xa_umac_unflat_loop(al_car(al_at(Res1, 1)), nil), al_cdr(al_at(Res1, 1)))]);
                false -> Res1
            end,
            Used = case al_truthy(FlatP) of
                true -> (Used0 + xa_umac_res_used(Res1));
                false -> Used0
            end,
            Left2 = (Avail - Used),
            case (not (al_at(Res, 0) =:= ok)) of
                true ->
                    Emsg0 = case is_list(al_at(Res, 1)) of
                        true -> al_at(Res, 1);
                        false -> format_sexp(al_at(Res, 1))
                    end,
                    Emsg = case (al_truthy(xa_umac_fuel_err_p(Emsg0)) andalso (Avail1 < Blim)) of
                        true -> "Macro expansion step budget exceeded";
                        false -> Emsg0
                    end,
                    Clen = xa_list_len(Chunk),
                    case ((Clen > 1) andalso al_truthy(xa_umac_is_oom_err_p(Emsg))) of
                        true ->
                            xa_umac_exec_batches(
                                Bundle,
                                Work,
                                CurId,
                                CurTot,
                                Amap,
                                FirstP,
                                al_div(Clen, 2),
                                Left2,
                                Rset,
                                SeedMgs
                            );
                        false -> al_cons(nil, Emsg)
                    end;
                false ->
                    Out = al_at(Res, 1),
                    Pairs = al_nth(0, Out),
                    Nid = al_nth(1, Out),
                    Ntot = al_nth(2, Out),
                    Amap2 = xa_umac_put_batch(Pairs, Amap),
                    Seed2 = case (Rem =:= nil orelse Rem =:= []) of
                        true -> SeedMgs;
                        false -> xa_umac_mg_uniq_loop([Pairs], xa_umac_list_to_avl(SeedMgs, nil), SeedMgs)
                    end,
                    xa_umac_exec_batches(Bundle, Rem, Nid, Ntot, Amap2, nil, Bsize, Left2, Rset, Seed2)
            end
    end.

%% Tail-recursive worklist loop checking top-level, `module`, and `progn` forms for forbidden `__xam_*` definitions.
xa_umac_chk_no_xam_defs_loop(Stk) ->
    case al_null((is_list(Stk) andalso Stk =/= [])) of
        true -> true;
        false ->
            F = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
                        true -> Fn = xa_def_hdr_name(al_nth(1, F)),
                        case ((not (Fn =:= nil orelse Fn =:= [])) andalso al_truthy(xa_umac_xam_pfx_p(al_str(Fn)))) of
                            true -> error(("Forbidden internal macro symbol in user code: " ++ al_str(Fn)));
                            false -> xa_umac_chk_no_xam_defs_loop(Rem)
                        end;
                        false -> case ((Hn =:= "module") andalso al_pairp(al_cdr(al_cdr(F)))) of
                            true -> xa_umac_chk_no_xam_defs_loop(xa_mod_push_any(al_cdr(al_cdr(F)), Rem));
                            false -> case (Hn =:= "progn") of
                                true -> xa_umac_chk_no_xam_defs_loop(xa_mod_push_any(al_cdr(F), Rem));
                                false -> case ((Hn =:= "__xa_mod_top") andalso al_pairp(al_cdr(al_cdr(F)))) of
                                    true -> xa_umac_chk_no_xam_defs_loop(al_cons(al_nth(2, F), Rem));
                                    false -> xa_umac_chk_no_xam_defs_loop(Rem)
                                end
                            end
                        end
                    end;
                false -> xa_umac_chk_no_xam_defs_loop(Rem)
            end
    end.

%% A user program may not define names in the expander's reserved __xam_ namespace (they would shadow the sandbox
%% walker's helpers) nor hide a `defmacro` in a (progn ...); matches alien-eval's checks and messages.
xa_umac_chk_no_xam_defs(Forms) ->
    _Pg = xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(Forms, nil, nil)),
    xa_umac_chk_no_xam_defs_loop(Forms).

%% Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xa-umac-chk-progn-defmacro-loop`.
xa_umac_tag_forms(Xs, InPg, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_umac_tag_forms(al_cdr(Xs), InPg, al_cons(al_cons(InPg, al_car(Xs)), Stk));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Stk;
            false -> al_cons(al_cons(InPg, Xs), Stk)
        end
    end.

%% `defmacro`, `trait`, and `impl` are collected only at top level (or, for `defmacro`, directly in a module body), so
%% one inside a user-written `(progn ...)` would silently be dropped or diverge from `alien-eval`: reject it up front
%% (macro-emitted progns are spliced and collected later).
xa_umac_chk_progn_defmacro_loop(Stk) ->
    case al_null((is_list(Stk) andalso Stk =/= [])) of
        true -> true;
        false ->
            It = al_car(Stk),
            F = al_cdr(It),
            Rem = al_cdr(Stk),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (al_truthy(al_car(It)) andalso (Hn =:= "defmacro")) of
                        true -> error(("defmacro must be a top-level form, not inside (progn ...): " ++ format_sexp(al_nth(1, F))));
                        false -> case (al_truthy(al_car(It)) andalso ((Hn =:= "trait") orelse (Hn =:= "impl"))) of
                            true -> error(("Trait error: " ++ (Hn ++ " must be a top-level form, not inside (progn ...)")));
                            false -> case ((Hn =:= "module") andalso al_pairp(al_cdr(al_cdr(F)))) of
                                true -> xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(al_cdr(al_cdr(F)), al_car(It), Rem));
                                false -> case (Hn =:= "progn") of
                                    true -> xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(al_cdr(F), true, Rem));
                                    false -> xa_umac_chk_progn_defmacro_loop(Rem)
                                end
                            end
                        end
                    end;
                false -> xa_umac_chk_progn_defmacro_loop(Rem)
            end
    end.

%% Pre-validate user forms before macro expansion, reusing fused prescan flags `pf` (`>= 0`) to skip absent passes.
% local
% -spec xa_umac_prep_opts_pf(any(), any(), any(), integer()) -> any().
xa_umac_prep_opts_pf(Forms0, AllowStash, Ifm, Pf) ->
    Forms = case ((Pf >= 0) andalso ((Pf band 1) =:= 0)) of
        true -> Forms0;
        false -> xa_norm_vec_lits(Forms0)
    end,
    _Chk = case ((Pf >= 0) andalso ((Pf band 2) =:= 0)) of
        true -> true;
        false -> xa_check_no_internal_syms_only_opts(Forms, AllowStash)
    end,
    _Chkx = xa_umac_chk_no_xam_defs(Forms),
    _Nchk = case ((Pf >= 0) andalso ((Pf band 4) =:= 0)) of
        true -> true;
        false -> xa_mod_chk_nested_modimp(Forms)
    end,
    Hasm = case ((Pf >= 0) andalso ((Pf band 8) =:= 0)) of
        true -> nil;
        false -> xa_mod_has_forms_p(Forms)
    end,
    Mres = case al_truthy(Hasm) of
        true -> xa_expand_modules_if_ext(Forms, Ifm);
        false -> [Forms]
    end,
    Mforms = al_car(Mres),
    ImpUnqual = al_cdr(Mres),
    _Pchk = case al_truthy(Hasm) of
        true -> xa_mod_enforce_privs(Mforms);
        false -> nil
    end,
    _Clash = xa_umac_chk_fn_macro_clash(Mforms, xa_umac_top_macro_names(Mforms, nil)),
    _Tmc = xa_tr_chk_macro_collide(Mforms, Ifm),
    MaxMg = case ((not al_truthy(Hasm)) andalso (Pf >= 0) andalso ((Pf band 32) =:= 0)) of
        true -> -1;
        false -> xa_umac_max_mg_loop([Mforms], -1)
    end,
    StartId = case (MaxMg < 0) of
        true -> 1;
        false -> (MaxMg + 1)
    end,
    Scope = case al_truthy(Hasm) of
        true -> xa_mod_scope_bind_map(Forms, Ifm);
        false -> nil
    end,
    [Hasm, Mforms, StartId, ImpUnqual, Scope, (MaxMg < 0)].

%% Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules,
%% check fn/macro clashes and trait-method/macro clashes), optionally allowing host stash ops in trusted evaluator
%% builds; returns `(hasm mforms start-id imp-unqual)`.
xa_umac_prep_opts(Forms0, AllowStash, Ifm) ->
    xa_umac_prep_opts_pf(Forms0, AllowStash, Ifm, -1).

%% Pre-validate user forms before macro expansion (normalize vec lits, check reserved symbols, expand modules, check fn/macro clashes).
xa_umac_prep(Forms0) ->
    xa_umac_prep_opts(Forms0, nil, nil).

%% Collect all top-level `defmacro` names into an AVL set for function/macro name-clash checking.
xa_umac_top_macro_names(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case (al_truthy(xa_umac_form_is_defmacro_p(F)) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F))) of
                true ->
                    xa_umac_top_macro_names(
                        al_cdr(Forms),
                        xa_avl_put(string:lowercase(al_str(al_nth(1, F))), true, Acc)
                    );
                false -> xa_umac_top_macro_names(al_cdr(Forms), Acc)
            end
    end.

%% Reject programs that define the same name as both a function and a macro.
xa_umac_chk_fn_macro_clash(Forms, Mset) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> true;
        false ->
            F = al_car(Forms),
            Fn = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            case (not (Fn =:= nil orelse Fn =:= [])) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    Nm = string:lowercase(al_str(Fn)),
                    case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                        (not al_null(xa_avl_get(Nm, Mset)))) of
                        true -> error(("Name defined as both a function and a macro: " ++ Nm));
                        false -> xa_umac_chk_fn_macro_clash(al_cdr(Forms), Mset)
                    end;
                false -> xa_umac_chk_fn_macro_clash(al_cdr(Forms), Mset)
            end
    end.

%% Prune compile-time-only private macro helpers (`def-` / `defun-local`) that were
%% pulled into a macro expansion wave and are unreferenced by surviving runtime code.
xa_umac_priv_def_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(F))))) of
        true ->
            Hd = string:lowercase(al_str(al_car(F))),
            Fn = xa_def_hdr_name(al_nth(1, F)),
            case ((not (Fn =:= nil orelse Fn =:= [])) andalso ((Hd =:= "def-") orelse (Hd =:= "defun-local"))) of
                true -> string:lowercase(al_str(Fn));
                false -> nil
            end;
        false -> nil
    end.

%% Extract the lowercase defined name from any top-level `def`/`defun`/`def-`/`defun-local` form.
xa_umac_any_def_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
        true ->
            Hd = string:lowercase(al_str(al_car(F))),
            Fn = xa_def_hdr_name(al_nth(1, F)),
            case ((not (Fn =:= nil orelse Fn =:= [])) andalso
                ((Hd =:= "def") orelse (Hd =:= "defun") orelse (Hd =:= "def-") orelse (Hd =:= "defun-local"))) of
                true -> string:lowercase(al_str(Fn));
                false -> nil
            end;
        false -> nil
    end.

%% a macro-time helper copy `<mod>/__xa_mh_<name>` stands for the module helper `<mod>/<name>`: when the macro program only reaches
%% the copy, the original may be dead at run time too, so it is a pruning candidate (liveness is still decided by the run-time code)
xa_umac_mh_orig_name(Nm) ->
    I = string_find(Nm, "/__xa_mh_", 0),
    case (I < 0) of
        true -> nil;
        false -> (al_sub(Nm, 0, (I + 1)) ++ al_sub(Nm, (I + 9), al_len(Nm)))
    end.

%% Record private macro helpers (and their un-mangled `<mod>/<name>` originals) as dead-helper pruning candidates.
xa_umac_record_priv_helpers(Helpers, Hset) ->
    case (Helpers =:= nil orelse Helpers =:= []) of
        true -> Hset;
        false ->
            Nm = xa_umac_priv_def_name(al_car(Helpers)),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_umac_record_priv_helpers(al_cdr(Helpers), Hset);
                false ->
                    Orig = xa_umac_mh_orig_name(Nm),
                    xa_umac_record_priv_helpers(
                        al_cdr(Helpers),
                        xa_avl_put(
                            Nm,
                            true,
                            case (Orig =:= nil orelse Orig =:= []) of
                                true -> Hset;
                                false -> xa_avl_put(Orig, true, Hset)
                            end
                        )
                    )
            end
    end.

%% Check whether any parameter in a definition carries a refinement predicate.
xa_umac_params_have_ref_p(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                true -> true;
                false -> xa_umac_params_have_ref_p(al_cdr(Ps))
            end
    end.

%% Check whether a function carries refinement types or `requires`/`ensures`/`decreases` contracts (disqualifying silent pruning).
xa_umac_def_has_spec_p(F) ->
    case (al_null((is_list(F) andalso F =/= [])) orelse
        al_null(al_pairp(al_cdr(F))) orelse
        al_null(al_pairp(al_cdr(al_cdr(F)))) orelse
        al_null(al_pairp(al_cdr(al_cdr(al_cdr(F)))))) of
        true -> nil;
        false ->
            Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
            Cs = xa_split_defun_contracts(al_nth(4, Sig), nil, nil, nil),
            case xa_umac_params_have_ref_p(al_nth(2, F)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case al_truthy(al_car(Sig)) of true -> xa_umac_ret_ref_p(al_nth(1, Sig)); false -> nil end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((not al_null(al_nth(0, Cs))) orelse
                                (not al_null(al_nth(1, Cs))) orelse
                                (not al_null(al_nth(2, Cs))))
                    end
            end
    end.

%% Index uniquely defined, spec-free private macro helpers as pruning candidates while marking duplicates unprunable.
xa_umac_index_prune_cands(Forms, Hset, Cmap, Dups) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Cmap, Dups);
        false ->
            F = al_car(Forms),
            Anm = xa_umac_any_def_name(F),
            case ((Anm =:= nil orelse Anm =:= []) orelse al_null(xa_avl_get(Anm, Hset))) of
                true -> xa_umac_index_prune_cands(al_cdr(Forms), Hset, Cmap, Dups);
                false ->
                    Pnm = xa_umac_priv_def_name(F),
                    case ((Pnm =:= nil orelse Pnm =:= []) orelse
                        al_truthy(xa_umac_def_has_spec_p(F)) orelse
                        (not al_null(xa_avl_get(Anm, Cmap))) orelse
                        (not al_null(xa_avl_get(Anm, Dups)))) of
                        true -> xa_umac_index_prune_cands(al_cdr(Forms), Hset, Cmap, xa_avl_put(Anm, true, Dups));
                        false -> xa_umac_index_prune_cands(al_cdr(Forms), Hset, xa_avl_put(Pnm, F, Cmap), Dups)
                    end
            end
    end.

%% Check whether a top-level form is a non-duplicate prunable private macro helper.
xa_umac_is_prunable_cand_p(F, Cmap, Dups) ->
    Nm = xa_umac_priv_def_name(F),
    ((not (Nm =:= nil orelse Nm =:= [])) andalso
        (not al_null(xa_avl_get(Nm, Cmap))) andalso
        al_null(xa_avl_get(Nm, Dups))).

%% Seed liveness pruning with candidate symbols referenced anywhere outside prunable private macro helpers.
xa_umac_collect_noncand_syms(Forms, Cmap, Dups, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false -> xa_umac_syms_in_next(Forms, Cmap, Dups, xa_umac_cmap_syms(maps:keys(Cmap), #{}), Acc)
    end.

%% Compute the transitive set of private macro helpers still referenced by surviving runtime code.
xa_umac_live_priv_loop(Todo, Cmap, Dups, Live) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> Live;
        false ->
            Nm = al_car(Todo),
            Rem = al_cdr(Todo),
            Hit = xa_avl_get(Nm, Cmap),
            case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                al_null(xa_avl_get(Nm, Dups)) andalso
                al_null(xa_avl_get(Nm, Live))) of
                true ->
                    F = al_cdr(Hit),
                    xa_umac_live_priv_loop(
                        xa_umac_all_syms_loop([al_cdr(al_cdr(F))], Rem),
                        Cmap,
                        Dups,
                        xa_avl_put(Nm, true, Live)
                    );
                false -> xa_umac_live_priv_loop(Rem, Cmap, Dups, Live)
            end
    end.

%% Drop unreferenced compile-time-only private macro helpers from the post-expansion form list.
xa_umac_filter_live_privs(Forms, Cmap, Dups, Live, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case (al_truthy(xa_umac_is_prunable_cand_p(F, Cmap, Dups)) andalso
                al_null(xa_avl_get(xa_umac_priv_def_name(F), Live))) of
                true -> xa_umac_filter_live_privs(al_cdr(Forms), Cmap, Dups, Live, Acc);
                false -> xa_umac_filter_live_privs(al_cdr(Forms), Cmap, Dups, Live, al_cons(F, Acc))
            end
    end.

%% Prune compile-time-only private macro helpers that have no surviving runtime references after all macro waves complete.
xa_umac_prune_dead_helpers(Forms, Hset) ->
    case (Hset =:= nil orelse Hset =:= []) of
        true -> Forms;
        false ->
            Idx = xa_umac_index_prune_cands(Forms, Hset, nil, nil),
            Cmap = al_car(Idx),
            Dups = al_cdr(Idx),
            case (Cmap =:= nil orelse Cmap =:= []) of
                true -> Forms;
                false ->
                    Seeds = xa_umac_collect_noncand_syms(Forms, Cmap, Dups, nil),
                    Live = xa_umac_live_priv_loop(Seeds, Cmap, Dups, nil),
                    xa_umac_filter_live_privs(Forms, Cmap, Dups, Live, nil)
            end
    end.

%% Collect metadata `(mmod-al defids-map updated-authcounts)` for ready macros without building sandbox AST functions.
% local
xa_umac_ready_meta(Ready, Hasauth, Authcounts, PreMset, MmodAcc, DefidsMap) ->
    case (Ready =:= nil orelse Ready =:= []) of
        true -> [lists:reverse(MmodAcc), DefidsMap, Authcounts];
        false ->
            Mf = al_car(Ready),
            Mname = string:lowercase(al_str(al_nth(1, Mf))),
            Mids = xa_umac_mg_ids_loop([al_cdr(al_cdr(al_cdr(Mf)))], nil),
            IsPre = ((not (PreMset =:= nil orelse PreMset =:= [])) andalso
                (not al_null(xa_avl_get(Mname, PreMset)))),
            IsXamp = xa_mod_xam_mangled_p(Mname),
            Ownm0 = case (al_truthy(IsPre) orelse al_truthy(IsXamp)) of
                true -> nil;
                false -> xa_mod_priv_of_fn(Mname)
            end,
            Mkey = case ((not (Ownm0 =:= nil orelse Ownm0 =:= [])) andalso al_truthy(Hasauth)) of
                true -> ("mac:" ++ Mname);
                false -> nil
            end,
            Mhit = case (Mkey =:= nil orelse Mkey =:= []) of
                true -> nil;
                false -> xa_avl_get(Mkey, Authcounts)
            end,
            _Redef = case ((not (Mhit =:= nil orelse Mhit =:= [])) andalso (al_cdr(Mhit) =< 0)) of
                true -> error(("Module error: identifier cannot contain '/': " ++ al_str(al_nth(1, Mf))));
                false -> true
            end,
            Ownm = case ((not (Mhit =:= nil orelse Mhit =:= [])) andalso (al_cdr(Mhit) > 0)) of
                true -> Ownm0;
                false -> nil
            end,
            Ac2 = case (Ownm =:= nil orelse Ownm =:= []) of
                true -> Authcounts;
                false -> xa_avl_put(Mkey, (al_cdr(Mhit) - 1), Authcounts)
            end,
            Nmmod = case (Ownm =:= nil orelse Ownm =:= []) of
                true -> MmodAcc;
                false -> al_cons(al_cons(Mname, Ownm), MmodAcc)
            end,
            xa_umac_ready_meta(al_cdr(Ready), Hasauth, Ac2, PreMset, Nmmod, al_put(DefidsMap, Mname, Mids))
    end.

%% Convert an alist of `(k . v)` pairs into a map (first occurrence wins).
% local
xa_umac_fw_al_map(Al, Mp) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Mp;
        false ->
            xa_umac_fw_al_map(
                al_cdr(Al),
                case maps:is_key(al_car(al_car(Al)), Mp) of
                    true -> Mp;
                    false -> al_put(Mp, al_car(al_car(Al)), al_cdr(al_car(Al)))
                end
            )
    end.

%% Build `mod -> (bare-name -> qualified-sym)` resolution map from `ral`.
% local
xa_umac_fw_rmap(Rl, Mp) ->
    case (Rl =:= nil orelse Rl =:= []) of
        true -> Mp;
        false ->
            xa_umac_fw_rmap(
                al_cdr(Rl),
                case maps:is_key(al_car(al_car(Rl)), Mp) of
                    true -> Mp;
                    false -> al_put(Mp, al_car(al_car(Rl)), xa_umac_fw_al_map(al_cdr(al_car(Rl)), #{}))
                end
            )
    end.

%% Build `priv-sym -> owning-mod` map from AVL `privmap`.
% local
xa_umac_fw_priv_map(Privmap) ->
    case (Privmap =:= nil orelse Privmap =:= []) of
        true -> #{};
        false -> xa_umac_fw_al_map(xa_umac_priv_pairs(xa_avl_keys_stk([Privmap], nil), Privmap, nil), #{})
    end.

%% Expand one macro call `(hn . args)` via the direct host evaluator under strict input node/depth caps, per-call and
%% cumulative allocation byte caps, and bounded hygiene + module resolution; advances `st` (`#(mid tot gm fuel mem)`).
% local
xa_umac_fw_invoke(Hn, Args, Lex, Ctx, St) ->
    Mid = al_at(St, 0),
    Tot = al_at(St, 1),
    Gm = al_at(St, 2),
    Fuel = al_at(St, 3),
    Wmem = al_at(St, 4),
    case ((Tot >= 200000) orelse
        (Wmem =< 0) orelse
        (not al_truthy(xa_umac_fw_arg_ok_p([al_cons(Args, 0)], 16384, 256)))) of
        true -> nil;
        false ->
            Cmem = case (Wmem < 16777216) of
                true -> Wmem;
                false -> 16777216
            end,
            Ev = xa_fev_call_macro(Hn, Args, Mid, al_at(Ctx, 0), Fuel, Cmem),
            case (Ev =:= nil orelse Ev =:= []) of
                true -> nil;
                false ->
                    Ex = al_nth(1, Ev),
                    RemFuel = al_nth(2, Ev),
                    RemWmem = al_wrap((Wmem - al_wrap((Cmem - al_nth(3, Ev))))),
                    Bud0 = case (RemFuel < 65536) of
                        true -> RemFuel;
                        false -> 65536
                    end,
                    Cr = xa_umac_fchk_out_l([al_cons(Ex, 0)], Args, Mid, 0, Hn, Ctx, Gm, Bud0),
                    case (Cr =:= nil orelse Cr =:= []) of
                        true -> nil;
                        false ->
                            Mr = xa_umac_fmr_out(Ex, Hn, Lex, Ctx),
                            F2 = al_wrap((RemFuel - al_wrap((Bud0 - al_cdr(Cr))))),
                            case ((Mr =:= nil orelse Mr =:= []) orelse (F2 =< 0) orelse (RemWmem =< 0)) of
                                true -> nil;
                                false -> al_cons(al_cdr(Mr), al_vec([(Mid + 1), al_wrap((Tot + 1)), al_car(Cr), F2, RemWmem]))
                            end
                    end
            end
    end.

%% CPS expression-level macro walker helpers mirroring `__xam_qq_ev`, `__xam_ev_let`, `__xam_ev_cond`, `__xam_ev_case`,
%% `__xam_ev_match`, and `__xam_ev_tstep`; returns `(cons val st)` or `nil` on fallback.
% local
xa_umac_fw_qq_ev(Form, Depth, Lex, Ctx, St, Kstk) ->
    case al_null((is_list(Form) andalso Form =/= [])) of
        true -> xa_umac_fw_co(Form, Ctx, St, Kstk);
        false ->
            Hd = al_car(Form),
            Tl = al_cdr(Form),
            case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                true -> case al_null((is_list(Tl) andalso Tl =/= [])) of
                    true -> xa_umac_fw_co(Form, Ctx, St, Kstk);
                    false ->
                        xa_umac_fw_qq_ev(
                            al_car(Tl),
                            Depth,
                            Lex,
                            Ctx,
                            St,
                            [[17, al_cdr(Tl), Depth, Lex] | al_cons([14, Hd], Kstk)]
                        )
                end;
                false -> case (is_atom(Hd) andalso
                    ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                        (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                    (is_list(Tl) andalso Tl =/= []) andalso
                    al_null(al_cdr(Tl))) of
                    true -> case (Depth =:= 0) of
                        true -> xa_umac_fw_ev(al_car(Tl), Lex, 0, Ctx, St, al_cons([15, Hd], Kstk));
                        false -> xa_umac_fw_qq_ev(al_car(Tl), al_wrap((Depth - 1)), Lex, Ctx, St, al_cons([15, Hd], Kstk))
                    end;
                    false -> case (is_atom(Hd) andalso
                        (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                        (is_list(Tl) andalso Tl =/= []) andalso
                        al_null(al_cdr(Tl))) of
                        true -> xa_umac_fw_qq_ev(al_car(Tl), al_wrap((Depth + 1)), Lex, Ctx, St, al_cons([15, Hd], Kstk));
                        false -> xa_umac_fw_qq_ev(Hd, Depth, Lex, Ctx, St, al_cons([13, Tl, Depth, Lex], Kstk))
                    end
                end
            end
    end.

%% Queue expression list `xs` onto compiled host walker continuation `kstk`.
% local
xa_umac_fw_ev_list(Xs, Lex, Ctx, St, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_umac_fw_co(nil, Ctx, St, Kstk);
        false -> xa_umac_fw_ev(al_car(Xs), Lex, 0, Ctx, St, al_cons([0, nil, al_cdr(Xs), Lex], Kstk))
    end.

%% Step through `let`/`let*`/`par-let` binding initializers in the compiled host walker.
% local
xa_umac_fw_let_step(Hd, Nd, Td, Body, Blex, IsSt, Olex, Ctx, St, Kstk) ->
    case (Td =:= nil orelse Td =:= []) of
        true -> xa_umac_fw_ev_list(Body, Blex, Ctx, St, al_cons([1, [Hd, lists:reverse(Nd)]], Kstk));
        false ->
            B0 = al_car(Td),
            Nlex = case al_truthy(IsSt) of
                true -> Blex;
                false -> Olex
            end,
            case ((is_list(B0) andalso B0 =/= []) andalso (xa_umac_fw_len(B0, 0) =:= 2)) of
                true -> xa_umac_fw_ev(
                    al_nth(1, B0),
                    Nlex,
                    0,
                    Ctx,
                    St,
                    al_cons([2, Hd, Nd, al_cdr(Td), Body, al_car(B0), xa_umac_fw_bind_one(al_car(B0), Blex), IsSt, Olex], Kstk)
                );
                false -> case ((is_list(B0) andalso B0 =/= []) andalso (xa_umac_fw_len(B0, 0) =:= 1)) of
                    true -> xa_umac_fw_let_step(
                        Hd,
                        al_cons(B0, Nd),
                        al_cdr(Td),
                        Body,
                        xa_umac_fw_bind_one(al_car(B0), Blex),
                        IsSt,
                        Olex,
                        Ctx,
                        St,
                        Kstk
                    );
                    false -> case is_atom(B0) of
                        true -> xa_umac_fw_let_step(
                            Hd,
                            al_cons(B0, Nd),
                            al_cdr(Td),
                            Body,
                            xa_umac_fw_bind_one(B0, Blex),
                            IsSt,
                            Olex,
                            Ctx,
                            St,
                            Kstk
                        );
                        false -> xa_umac_fw_ev_list(
                            Body,
                            Blex,
                            Ctx,
                            St,
                            al_cons([1, [Hd, xa_append_fast(lists:reverse(Nd), Td)]], Kstk)
                        )
                    end
                end
            end
    end.

%% Expand one `match`/`recv-match` clause in the compiled host walker; returns `nil` on `record` pattern (fallback).
% local
xa_umac_fw_match_cl(Cl, Done, Rest, Isrecv, Lex, Ctx, St, Kstk) ->
    case (al_null((is_list(Cl) andalso Cl =/= [])) orelse (xa_umac_fw_len(Cl, 0) < 2)) of
        true -> xa_umac_fw_co(Cl, Ctx, St, al_cons([16, Done, Rest, Isrecv, Lex], Kstk));
        false ->
            Pat = al_car(Cl),
            Crem = al_cdr(Cl),
            case (al_truthy(Isrecv) andalso
                (is_list(Pat) andalso Pat =/= []) andalso
                is_atom(al_car(Pat)) andalso
                (string:lowercase(al_str(al_car(Pat))) =:= ":after") andalso
                al_pairp(al_cdr(Pat))) of
                true ->
                    xa_umac_fw_ev(
                        al_nth(1, Pat),
                        Lex,
                        0,
                        Ctx,
                        St,
                        al_cons([10, Done, Rest, al_car(Pat), Crem, Isrecv, Lex], Kstk)
                    );
                false ->
                    Nlex = xa_umac_fw_pat_lex(Pat, Lex),
                    case (Nlex =:= nil orelse Nlex =:= []) of
                        true -> nil;
                        false -> case (is_atom(al_car(Crem)) andalso
                            (string:lowercase(al_str(al_car(Crem))) =:= ":when") andalso
                            al_pairp(al_cdr(Crem)) andalso
                            al_pairp(al_cdr(al_cdr(Crem)))) of
                            true -> xa_umac_fw_ev(
                                al_nth(1, Crem),
                                Nlex,
                                0,
                                Ctx,
                                St,
                                al_cons([8, Done, Rest, Pat, al_car(Crem), al_cdr(al_cdr(Crem)), Isrecv, Lex, Nlex], Kstk)
                            );
                            false -> xa_umac_fw_ev_list(Crem, Nlex, Ctx, St, al_cons([9, Done, Rest, Pat, nil, Isrecv, Lex], Kstk))
                        end
                    end
            end
    end.

%% Expand one `->>` step in the compiled host walker.
% local
xa_umac_fw_tstep(Tstep, Done, Rest, Lex, Ctx, St, Kstk) ->
    case ((is_list(Tstep) andalso Tstep =/= []) andalso (xa_umac_fw_len(Tstep, 0) >= 1)) of
        true ->
            case is_atom(al_car(Tstep)) of
                true ->
                    xa_umac_fw_ev_list(
                        al_cdr(Tstep),
                        Lex,
                        Ctx,
                        St,
                        al_cons([12, Done, Rest, al_car(Tstep), true, Lex], Kstk)
                    );
                false -> xa_umac_fw_ev_list(Tstep, Lex, Ctx, St, al_cons([12, Done, Rest, nil, nil, Lex], Kstk))
            end;
        false -> xa_umac_fw_co(Tstep, Ctx, St, al_cons([12, Done, Rest, nil, nil, Lex], Kstk))
    end.

%% Compiled host mirror of `__xam_ev`: expands expressions under lexical scope `lex` and returns `(cons val st)` or `nil`.
% local
xa_umac_fw_ev(Expr, Lex, Step, Ctx, St, Kstk) ->
    case al_null((is_list(Expr) andalso Expr =/= [])) of
        true -> xa_umac_fw_co(Expr, Ctx, St, Kstk);
        false -> case ((Step =:= 0) andalso al_null(xa_umac_mentions_fast_spine(Expr, nil, al_at(Ctx, 6)))) of
            true -> xa_umac_fw_co(Expr, Ctx, St, Kstk);
            false -> case (xa_umac_fw_len(Expr, 0) < 0) of
                true -> case (is_atom(al_car(Expr)) andalso
                    al_truthy(xa_sb_has_p(string:lowercase(al_str(al_car(Expr))), al_at(Ctx, 1))) andalso
                    (not maps:is_key(string:lowercase(al_str(al_car(Expr))), Lex))) of
                    true -> nil;
                    false -> xa_umac_fw_co(Expr, Ctx, St, Kstk)
                end;
                false -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                case al_null(is_atom(Hd)) of
                    true -> xa_umac_fw_ev_list(Expr, Lex, Ctx, St, Kstk);
                    false ->
                        Hn = string:lowercase(al_str(Hd)),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> xa_umac_fw_co(Expr, Ctx, St, Kstk);
                            false -> case ((Hn =:= "quasiquote") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_null(al_cdr(Args))) of
                                true -> xa_umac_fw_qq_ev(al_car(Args), 0, Lex, Ctx, St, al_cons([15, Hd], Kstk));
                                false -> case (al_truthy(xa_sb_has_p(Hn, al_at(Ctx, 1))) andalso (not maps:is_key(Hn, Lex))) of
                                    true -> case (Step >= 256) of
                                        true -> nil;
                                        false ->
                                            R = xa_umac_fw_invoke(Hn, Args, Lex, Ctx, St),
                                            case (R =:= nil orelse R =:= []) of
                                                true -> nil;
                                                false -> xa_umac_fw_ev(al_car(R), Lex, al_wrap((Step + 1)), Ctx, al_cdr(R), Kstk)
                                            end
                                    end;
                                    false -> case ((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true ->
                                                case (al_null(al_car(Args)) orelse al_null(al_pairp(al_car(Args)))) of
                                                    true -> xa_umac_fw_ev_list(al_cdr(Args), Lex, Ctx, St, al_cons([1, [Hd, al_car(Args)]], Kstk));
                                                    false -> xa_umac_fw_let_step(Hd, nil, al_car(Args), al_cdr(Args), Lex, (Hn =:= "let*"), Lex, Ctx, St, Kstk)
                                                end;
                                            false -> xa_umac_fw_co(Expr, Ctx, St, Kstk)
                                        end;
                                        false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                true ->
                                                    xa_umac_fw_ev(
                                                        al_nth(1, Args),
                                                        Lex,
                                                        0,
                                                        Ctx,
                                                        St,
                                                        al_cons([3, Hd, al_car(Args), al_cdr(al_cdr(Args)), xa_umac_fw_bind_ps(al_car(Args), Lex)], Kstk)
                                                    );
                                                false -> xa_umac_fw_co(Expr, Ctx, St, Kstk)
                                            end;
                                            false -> case (Hn =:= "lambda") of
                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                    true ->
                                                        Aft = al_cdr(Args),
                                                        Blex = xa_umac_fw_bind_ps(al_car(Args), Lex),
                                                        case ((is_list(Aft) andalso Aft =/= []) andalso
                                                            is_atom(al_car(Aft)) andalso
                                                            (al_str(al_car(Aft)) =:= "->") andalso
                                                            al_pairp(al_cdr(Aft))) of
                                                            true ->
                                                                xa_umac_fw_ev_list(
                                                                    al_cdr(al_cdr(Aft)),
                                                                    Blex,
                                                                    Ctx,
                                                                    St,
                                                                    al_cons([1, [Hd, al_car(Args), al_car(Aft), al_nth(1, Aft)]], Kstk)
                                                                );
                                                            false -> xa_umac_fw_ev_list(Aft, Blex, Ctx, St, al_cons([1, [Hd, al_car(Args)]], Kstk))
                                                        end;
                                                    false -> xa_umac_fw_co(Expr, Ctx, St, Kstk)
                                                end;
                                                false -> case (Hn =:= "cond") of
                                                    true -> case (Args =:= nil orelse Args =:= []) of
                                                        true -> xa_umac_fw_co([Hd], Ctx, St, Kstk);
                                                        false ->
                                                            Cl = al_car(Args),
                                                            case ((is_list(Cl) andalso Cl =/= []) andalso (xa_umac_fw_len(Cl, 0) >= 1)) of
                                                                true -> xa_umac_fw_ev_list(Cl, Lex, Ctx, St, [[5, nil, al_cdr(Args), Lex] | al_cons([1, [Hd]], Kstk)]);
                                                                false -> xa_umac_fw_co(Expr, Ctx, St, Kstk)
                                                            end
                                                    end;
                                                    false -> case (Hn =:= "case") of
                                                        true -> case (is_list(Args) andalso Args =/= []) of
                                                            true -> xa_umac_fw_ev(al_car(Args), Lex, 0, Ctx, St, al_cons([4, Hd, al_cdr(Args), Lex], Kstk));
                                                            false -> xa_umac_fw_co(Expr, Ctx, St, Kstk)
                                                        end;
                                                        false -> case (Hn =:= "match") of
                                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                                true -> xa_umac_fw_ev(al_car(Args), Lex, 0, Ctx, St, al_cons([7, Hd, al_cdr(Args), Lex], Kstk));
                                                                false -> xa_umac_fw_co(Expr, Ctx, St, Kstk)
                                                            end;
                                                            false -> case (Hn =:= "recv-match") of
                                                                true -> case (Args =:= nil orelse Args =:= []) of
                                                                    true -> xa_umac_fw_co([Hd], Ctx, St, Kstk);
                                                                    false -> xa_umac_fw_match_cl(al_car(Args), nil, al_cdr(Args), true, Lex, Ctx, St, al_cons([1, [Hd]], Kstk))
                                                                end;
                                                                false -> case (Hn =:= "->>") of
                                                                    true -> case (is_list(Args) andalso Args =/= []) of
                                                                        true -> xa_umac_fw_ev(al_car(Args), Lex, 0, Ctx, St, al_cons([11, Hd, al_cdr(Args), Lex], Kstk));
                                                                        false -> xa_umac_fw_co(Expr, Ctx, St, Kstk)
                                                                    end;
                                                                    false -> case ((is_list(Args) andalso Args =/= []) andalso
                                                                        al_truthy(xa_str_in(Hn, "if-some", "when-some", "if-match", "when-match"))) of
                                                                        true -> nil;
                                                                        false -> xa_umac_fw_ev_list(Args, Lex, Ctx, St, al_cons([1, [Hd]], Kstk))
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

%% Continuation dispatcher mirroring `__xam_co`; returns `(cons val st)` or `nil` on fallback.
% local
xa_umac_fw_co(Val, Ctx, St, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Val, St);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            K = al_car(Fr),
            case (K =:= 0) of
                true -> Nd = al_cons(Val, al_nth(1, Fr)),
                Td = al_nth(2, Fr),
                case (Td =:= nil orelse Td =:= []) of
                    true -> xa_umac_fw_co(lists:reverse(Nd), Ctx, St, Rem);
                    false ->
                        xa_umac_fw_ev(
                            al_car(Td),
                            al_nth(3, Fr),
                            0,
                            Ctx,
                            St,
                            al_cons([0, Nd, al_cdr(Td), al_nth(3, Fr)], Rem)
                        )
                end;
                false -> case (K =:= 1) of
                    true -> xa_umac_fw_co(xa_append_fast(al_nth(1, Fr), Val), Ctx, St, Rem);
                    false -> case (K =:= 2) of
                        true -> xa_umac_fw_let_step(
                            al_nth(1, Fr),
                            al_cons([al_nth(5, Fr), Val], al_nth(2, Fr)),
                            al_nth(3, Fr),
                            al_nth(4, Fr),
                            al_nth(6, Fr),
                            al_nth(7, Fr),
                            al_nth(8, Fr),
                            Ctx,
                            St,
                            Rem
                        );
                        false -> case (K =:= 3) of
                            true -> xa_umac_fw_ev_list(
                                al_nth(3, Fr),
                                al_nth(4, Fr),
                                Ctx,
                                St,
                                al_cons([1, [al_nth(1, Fr), al_nth(2, Fr), Val]], Rem)
                            );
                            false -> case (K =:= 4) of
                                true -> Cls = al_nth(2, Fr),
                                case (Cls =:= nil orelse Cls =:= []) of
                                    true -> xa_umac_fw_co([al_nth(1, Fr), Val], Ctx, St, Rem);
                                    false ->
                                        Cl = al_car(Cls),
                                        case ((is_list(Cl) andalso Cl =/= []) andalso (xa_umac_fw_len(Cl, 0) >= 1)) of
                                            true ->
                                                xa_umac_fw_ev_list(
                                                    al_cdr(Cl),
                                                    al_nth(3, Fr),
                                                    Ctx,
                                                    St,
                                                    [[6, nil, al_cdr(Cls), al_car(Cl), al_nth(3, Fr)] | al_cons([1, [al_nth(1, Fr), Val]], Rem)]
                                                );
                                            false -> xa_umac_fw_co(xa_append_fast([al_nth(1, Fr), Val], Cls), Ctx, St, Rem)
                                        end
                                end;
                                false -> case (K =:= 5) of
                                    true -> Nd_1 = al_cons(Val, al_nth(1, Fr)),
                                    Td_1 = al_nth(2, Fr),
                                    case (Td_1 =:= nil orelse Td_1 =:= []) of
                                        true -> xa_umac_fw_co(lists:reverse(Nd_1), Ctx, St, Rem);
                                        false ->
                                            Cl_1 = al_car(Td_1),
                                            case ((is_list(Cl_1) andalso Cl_1 =/= []) andalso (xa_umac_fw_len(Cl_1, 0) >= 1)) of
                                                true ->
                                                    xa_umac_fw_ev_list(
                                                        Cl_1,
                                                        al_nth(3, Fr),
                                                        Ctx,
                                                        St,
                                                        al_cons([5, Nd_1, al_cdr(Td_1), al_nth(3, Fr)], Rem)
                                                    );
                                                false -> xa_umac_fw_co(xa_append_fast(lists:reverse(Nd_1), Td_1), Ctx, St, Rem)
                                            end
                                    end;
                                    false -> case (K =:= 6) of
                                        true -> Nd_2 = al_cons(al_cons(al_nth(3, Fr), Val), al_nth(1, Fr)),
                                        Td_2 = al_nth(2, Fr),
                                        case (Td_2 =:= nil orelse Td_2 =:= []) of
                                            true -> xa_umac_fw_co(lists:reverse(Nd_2), Ctx, St, Rem);
                                            false ->
                                                Cl_2 = al_car(Td_2),
                                                case ((is_list(Cl_2) andalso Cl_2 =/= []) andalso (xa_umac_fw_len(Cl_2, 0) >= 1)) of
                                                    true ->
                                                        xa_umac_fw_ev_list(
                                                            al_cdr(Cl_2),
                                                            al_nth(4, Fr),
                                                            Ctx,
                                                            St,
                                                            al_cons([6, Nd_2, al_cdr(Td_2), al_car(Cl_2), al_nth(4, Fr)], Rem)
                                                        );
                                                    false -> xa_umac_fw_co(xa_append_fast(lists:reverse(Nd_2), Td_2), Ctx, St, Rem)
                                                end
                                        end;
                                        false -> case (K =:= 7) of
                                            true -> Cls_1 = al_nth(2, Fr),
                                            case (Cls_1 =:= nil orelse Cls_1 =:= []) of
                                                true -> xa_umac_fw_co([al_nth(1, Fr), Val], Ctx, St, Rem);
                                                false ->
                                                    xa_umac_fw_match_cl(
                                                        al_car(Cls_1),
                                                        nil,
                                                        al_cdr(Cls_1),
                                                        nil,
                                                        al_nth(3, Fr),
                                                        Ctx,
                                                        St,
                                                        al_cons([1, [al_nth(1, Fr), Val]], Rem)
                                                    )
                                            end;
                                            false -> case (K =:= 8) of
                                                true -> xa_umac_fw_ev_list(
                                                    al_nth(5, Fr),
                                                    al_nth(8, Fr),
                                                    Ctx,
                                                    St,
                                                    al_cons([9, al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), [al_nth(4, Fr), Val], al_nth(6, Fr), al_nth(7, Fr)], Rem)
                                                );
                                                false -> case (K =:= 9) of
                                                    true -> Cl_3 = al_cons(al_nth(3, Fr), xa_append_fast(al_nth(4, Fr), Val)),
                                                    Nd_3 = al_cons(Cl_3, al_nth(1, Fr)),
                                                    Td_3 = al_nth(2, Fr),
                                                    case (Td_3 =:= nil orelse Td_3 =:= []) of
                                                        true -> xa_umac_fw_co(lists:reverse(Nd_3), Ctx, St, Rem);
                                                        false -> xa_umac_fw_match_cl(al_car(Td_3), Nd_3, al_cdr(Td_3), al_nth(5, Fr), al_nth(6, Fr), Ctx, St, Rem)
                                                    end;
                                                    false -> case (K =:= 10) of
                                                        true -> xa_umac_fw_ev_list(
                                                            al_nth(4, Fr),
                                                            al_nth(6, Fr),
                                                            Ctx,
                                                            St,
                                                            al_cons([9, al_nth(1, Fr), al_nth(2, Fr), [al_nth(3, Fr), Val], nil, al_nth(5, Fr), al_nth(6, Fr)], Rem)
                                                        );
                                                        false -> case (K =:= 11) of
                                                            true -> Td_4 = al_nth(2, Fr),
                                                            case (Td_4 =:= nil orelse Td_4 =:= []) of
                                                                true -> xa_umac_fw_co([al_nth(1, Fr), Val], Ctx, St, Rem);
                                                                false ->
                                                                    xa_umac_fw_tstep(
                                                                        al_car(Td_4),
                                                                        nil,
                                                                        al_cdr(Td_4),
                                                                        al_nth(3, Fr),
                                                                        Ctx,
                                                                        St,
                                                                        al_cons([1, [al_nth(1, Fr), Val]], Rem)
                                                                    )
                                                            end;
                                                            false -> case (K =:= 12) of
                                                                true -> St0 = case al_truthy(al_nth(4, Fr)) of
                                                                    true -> al_cons(al_nth(3, Fr), Val);
                                                                    false -> Val
                                                                end,
                                                                Nd_4 = al_cons(St0, al_nth(1, Fr)),
                                                                Td_5 = al_nth(2, Fr),
                                                                case (Td_5 =:= nil orelse Td_5 =:= []) of
                                                                    true -> xa_umac_fw_co(lists:reverse(Nd_4), Ctx, St, Rem);
                                                                    false -> xa_umac_fw_tstep(al_car(Td_5), Nd_4, al_cdr(Td_5), al_nth(5, Fr), Ctx, St, Rem)
                                                                end;
                                                                false -> case (K =:= 13) of
                                                                    true -> xa_umac_fw_qq_ev(al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), Ctx, St, al_cons([14, Val], Rem));
                                                                    false -> case (K =:= 14) of
                                                                        true -> xa_umac_fw_co(al_cons(al_nth(1, Fr), Val), Ctx, St, Rem);
                                                                        false -> case (K =:= 15) of
                                                                            true -> xa_umac_fw_co([al_nth(1, Fr), Val], Ctx, St, Rem);
                                                                            false -> case (K =:= 17) of
                                                                                true -> Xs = al_nth(1, Fr),
                                                                                case al_null((is_list(Xs) andalso Xs =/= [])) of
                                                                                    true -> xa_umac_fw_co(al_cons(Val, Xs), Ctx, St, Rem);
                                                                                    false ->
                                                                                        xa_umac_fw_qq_ev(
                                                                                            al_car(Xs),
                                                                                            al_nth(2, Fr),
                                                                                            al_nth(3, Fr),
                                                                                            Ctx,
                                                                                            St,
                                                                                            [[17, al_cdr(Xs), al_nth(2, Fr), al_nth(3, Fr)] | al_cons([14, Val], Rem)]
                                                                                        )
                                                                                end;
                                                                                false -> Nd_5 = al_cons(Val, al_nth(1, Fr)),
                                                                                Td_6 = al_nth(2, Fr),
                                                                                case (Td_6 =:= nil orelse Td_6 =:= []) of
                                                                                    true -> xa_umac_fw_co(lists:reverse(Nd_5), Ctx, St, Rem);
                                                                                    false -> xa_umac_fw_match_cl(al_car(Td_6), Nd_5, al_cdr(Td_6), al_nth(3, Fr), al_nth(4, Fr), Ctx, St, Rem)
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

%% Extract module context from a top-level `def` header (mirror of `__xam_def_ctx`).
% local
xa_umac_fw_def_ctx(Own, Hdr) ->
    case (not (Own =:= nil orelse Own =:= [])) of
        true -> Own;
        false ->
            S = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> al_car(Hdr);
                false -> Hdr
            end,
            case ((S =:= nil orelse S =:= []) orelse al_null(is_atom(S))) of
                true -> nil;
                false ->
                    Nm = string:lowercase(al_str(S)),
                    I = xa_mod_last_slash(Nm, 0, -1),
                    case ((I =< 0) orelse
                        (string_find((Nm ++ "/"), "/", al_wrap((I + 1))) =:= al_wrap((I + 1))) orelse
                        (string_find(Nm, "__xam_", 0) =:= 0) orelse
                        (string_find(Nm, "__xa_mh_", al_wrap((I + 1))) =:= al_wrap((I + 1)))) of
                        true -> nil;
                        false -> al_sub(Nm, 0, I)
                    end
            end
    end.

%% Build initial lexical map carrying optional module owner under integer key `0`.
% local
xa_umac_fw_ctx(M) ->
    case (M =:= nil orelse M =:= []) of
        true -> #{};
        false -> al_put(#{}, 0, M)
    end.

%% Expand parameter refinement predicates in `ps` under `lex`; returns `(cons ps2 st2)` or `nil`.
% local
xa_umac_fw_exp_ps(Ps, Lex, Ctx, St, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso (xa_umac_fw_len(P, 0) =:= 3)) of
                true ->
                    R = xa_umac_fw_ev(al_nth(2, P), Lex, 0, Ctx, St, nil),
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false ->
                            xa_umac_fw_exp_ps(
                                al_cdr(Ps),
                                Lex,
                                Ctx,
                                al_cdr(R),
                                al_cons([al_car(P), al_nth(1, P), al_car(R)], Acc)
                            )
                    end;
                false -> xa_umac_fw_exp_ps(al_cdr(Ps), Lex, Ctx, St, al_cons(P, Acc))
            end
    end.

%% Exact mirror of `__xam_has_res_l`: true when `result` appears unquoted inside return refinement candidate `stk`.
% local
xa_umac_fw_has_res_l(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case (string:lowercase(al_str(X)) =:= "result") of
                    true -> true;
                    false -> xa_umac_fw_has_res_l(Rem)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> Hd = al_car(X),
                    case (is_atom(Hd) andalso
                        ((string:lowercase(al_str(Hd)) =:= "quote") orelse
                            (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit"))) of
                        true -> xa_umac_fw_has_res_l(Rem);
                        false -> xa_umac_fw_has_res_l([al_car(X) | al_cons(al_cdr(X), Rem)])
                    end;
                    false -> xa_umac_fw_has_res_l(Rem)
                end
            end
    end.

%% Exact mirror of `__xam_ret_ref_p`: true when a 2-element return type `(T pred)` carries an expandable refinement.
% local
xa_umac_fw_ret_ref_p(Rt) ->
    case ((is_list(Rt) andalso Rt =/= []) andalso
        (xa_umac_fw_len(Rt, 0) =:= 2) andalso
        al_pairp(al_nth(1, Rt))) of
        true ->
            T0 = al_car(Rt),
            P0 = al_nth(1, Rt),
            case (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= []))) of
                true ->
                    Ts = string:lowercase(al_str(T0)),
                    case al_truthy(xa_str_in(Ts, "values", "fn", "function", "struct", "?", "tuple", "record", "!record")) of
                        true -> nil;
                        false -> case al_truthy(xa_str_in(Ts, "list", "vec", "pvec", "!vec", "map", "!map", "pair", "future")) of
                            true -> case xa_umac_fw_has_res_l([P0]) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (is_list(P0) andalso P0 =/= []) of
                                        true ->
                                            case is_atom(al_car(P0)) of
                                                true ->
                                                    xa_str_in(
                                                        string:lowercase(al_str(al_car(P0))),
                                                        "=",
                                                        "<",
                                                        ">",
                                                        "<=",
                                                        ">=",
                                                        "fx=",
                                                        "fx<",
                                                        "fx>",
                                                        "fx<=",
                                                        "fx>=",
                                                        "f64=",
                                                        "f64<",
                                                        "f64>",
                                                        "f64<=",
                                                        "f64>=",
                                                        "and",
                                                        "or",
                                                        "not",
                                                        "eq",
                                                        "equal",
                                                        "null",
                                                        "pairp",
                                                        "vecp",
                                                        "pvecp",
                                                        "mapp",
                                                        "numberp",
                                                        "stringp",
                                                        "symbolp",
                                                        "futurep"
                                                    );
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end;
                            false -> true
                        end
                    end;
                false -> true
            end;
        false -> nil
    end.

%% Expand return refinement + capability + body tail of a `def` form (mirror of `__xam_exp_rest`); returns `(cons rest2 st2)` or `nil`.
% local
xa_umac_fw_exp_rest(Rest, Lex, Ctx, St) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))) of
        true -> Rt = al_nth(1, Rest),
        Aft = al_cdr(al_cdr(Rest)),
        Rt2 = case al_truthy(xa_umac_fw_ret_ref_p(Rt)) of
            true ->
                R0 = xa_umac_fw_ev(al_nth(1, Rt), al_put(Lex, "result", true), 0, Ctx, St, nil),
                case (R0 =:= nil orelse R0 =:= []) of
                    true -> nil;
                    false -> al_cons([al_car(Rt), al_car(R0)], al_cdr(R0))
                end;
            false -> al_cons(Rt, St)
        end,
        case (Rt2 =:= nil orelse Rt2 =:= []) of
            true -> nil;
            false -> case ((is_list(Aft) andalso Aft =/= []) andalso
                al_truthy(xa_umac_cap_spec_p(al_car(Aft))) andalso
                al_pairp(al_cdr(Aft))) of
                true -> R1 = xa_umac_fw_ev_list(al_cdr(Aft), Lex, Ctx, al_cdr(Rt2), nil),
                case (R1 =:= nil orelse R1 =:= []) of
                    true -> nil;
                    false -> al_cons([al_car(Rest) | [al_car(Rt2) | al_cons(al_car(Aft), al_car(R1))]], al_cdr(R1))
                end;
                false -> R1_1 = xa_umac_fw_ev_list(Aft, Lex, Ctx, al_cdr(Rt2), nil),
                case (R1_1 =:= nil orelse R1_1 =:= []) of
                    true -> nil;
                    false -> al_cons([al_car(Rest) | al_cons(al_car(Rt2), al_car(R1_1))], al_cdr(R1_1))
                end
            end
        end;
        false -> case ((is_list(Rest) andalso Rest =/= []) andalso
            al_truthy(xa_umac_cap_spec_p(al_car(Rest))) andalso
            al_pairp(al_cdr(Rest))) of
            true -> R1_2 = xa_umac_fw_ev_list(al_cdr(Rest), Lex, Ctx, St, nil),
            case (R1_2 =:= nil orelse R1_2 =:= []) of
                true -> nil;
                false -> al_cons(al_cons(al_car(Rest), al_car(R1_2)), al_cdr(R1_2))
            end;
            false -> xa_umac_fw_ev_list(Rest, Lex, Ctx, St, nil)
        end
    end.

%% Expand a top-level macro call chain (mirror of `__xam_exp_top_mac`); returns `(cons ef st2)` or `nil`.
% local
xa_umac_fw_top_mac(F, Step, Lex, Ctx, St) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        al_truthy(xa_sb_has_p(string:lowercase(al_str(al_car(F))), al_at(Ctx, 1)))) of
        true ->
            case ((xa_umac_fw_len(F, 0) < 0) orelse (Step >= 256)) of
                true -> nil;
                false ->
                    R = xa_umac_fw_invoke(string:lowercase(al_str(al_car(F))), al_cdr(F), Lex, Ctx, St),
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false -> xa_umac_fw_top_mac(al_car(R), al_wrap((Step + 1)), Lex, Ctx, al_cdr(R))
                    end
            end;
        false -> al_cons(F, St)
    end.

%% Wrap expanded forms `xs` in `(__xa_mod_top own form)` onto `acc`.
% local
xa_umac_fw_wrap_mtop(Own, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_umac_fw_wrap_mtop(Own, al_cdr(Xs), al_cons(['__xa_mod_top', Own, al_car(Xs)], Acc))
    end.

%% Tail-recursive top-level walker mirroring `__xam_tl` with explicit `tk` stack for `impl` and `__xa_mod_top`;
%% returns `(cons forms st)` or `nil` on fallback.
% local
xa_umac_fw_tl(Todo, Acc, Own, Ctx, St, Tk) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true ->
            Done = lists:reverse(Acc),
            case (Tk =:= nil orelse Tk =:= []) of
                true -> al_cons(Done, St);
                false ->
                    Fr = al_car(Tk),
                    Rtk = al_cdr(Tk),
                    case (al_car(Fr) =:= 0) of
                        true ->
                            xa_umac_fw_tl(
                                al_nth(1, Fr),
                                al_cons([al_nth(2, Fr) | al_cons(al_nth(3, Fr), Done)], al_nth(4, Fr)),
                                al_nth(5, Fr),
                                Ctx,
                                St,
                                Rtk
                            );
                        false ->
                            xa_umac_fw_tl(
                                al_nth(1, Fr),
                                xa_umac_fw_wrap_mtop(al_nth(2, Fr), Done, al_nth(3, Fr)),
                                al_nth(4, Fr),
                                Ctx,
                                St,
                                Rtk
                            )
                    end
            end;
        false ->
            F = al_car(Todo),
            Rem = al_cdr(Todo),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true -> Hn = string:lowercase(al_str(al_car(F))),
                case ((Hn =:= "module") orelse
                    (Hn =:= "import") orelse
                    (Hn =:= "defmacro") orelse
                    (Hn =:= "law") orelse
                    (Hn =:= "bidi-law") orelse
                    (Hn =:= "verify-theorem")) of
                    true -> nil;
                    false -> case al_truthy(xa_sb_has_p(Hn, al_at(Ctx, 1))) of
                        true -> R = xa_umac_fw_top_mac(F, 0, xa_umac_fw_ctx(Own), Ctx, St),
                        case (R =:= nil orelse R =:= []) of
                            true -> nil;
                            false ->
                                Ef = al_car(R),
                                St1 = al_cdr(R),
                                case ((is_list(Ef) andalso Ef =/= []) andalso
                                    is_atom(al_car(Ef)) andalso
                                    (string:lowercase(al_str(al_car(Ef))) =:= "progn") andalso
                                    (xa_umac_fw_len(Ef, 0) >= 1)) of
                                    true -> xa_umac_fw_tl(xa_append_fast(al_cdr(Ef), Rem), Acc, Own, Ctx, St1, Tk);
                                    false -> xa_umac_fw_tl(al_cons(Ef, Rem), Acc, Own, Ctx, St1, Tk)
                                end
                        end;
                        false -> case ((Hn =:= "progn") andalso (xa_umac_fw_len(F, 0) >= 1)) of
                            true -> xa_umac_fw_tl(xa_append_fast(al_cdr(F), Rem), Acc, Own, Ctx, St, Tk);
                            false -> case al_truthy(xa_str_in(
                                Hn,
                                "struct",
                                "defstruct",
                                "data",
                                "type",
                                "trait",
                                "export",
                                "extern-c",
                                "export-c",
                                "__xa_struct_meta",
                                "__xa_data_meta",
                                "__xa_mod_priv_meta"
                            )) of
                                true -> xa_umac_fw_tl(Rem, al_cons(F, Acc), Own, Ctx, St, Tk);
                                false -> case al_null(xa_umac_mentions_fast_spine(F, nil, al_at(Ctx, 6))) of
                                    true -> xa_umac_fw_tl(Rem, al_cons(F, Acc), Own, Ctx, St, Tk);
                                    false -> case ((Hn =:= "impl") andalso (xa_umac_fw_len(F, 0) >= 2)) of
                                        true -> xa_umac_fw_tl(
                                            al_cdr(al_cdr(F)),
                                            nil,
                                            Own,
                                            Ctx,
                                            St,
                                            al_cons([0, Rem, al_car(F), al_nth(1, F), Acc, Own], Tk)
                                        );
                                        false -> case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                                            (xa_umac_fw_len(F, 0) >= 4)) of
                                            true -> Ps = al_nth(2, F),
                                            Lex = xa_umac_fw_bind_ps(Ps, xa_umac_fw_ctx(xa_umac_fw_def_ctx(Own, al_nth(1, F)))),
                                            Pr = xa_umac_fw_exp_ps(Ps, Lex, Ctx, St, nil),
                                            case (Pr =:= nil orelse Pr =:= []) of
                                                true -> nil;
                                                false ->
                                                    Rr = xa_umac_fw_exp_rest(al_cdr(al_cdr(al_cdr(F))), Lex, Ctx, al_cdr(Pr)),
                                                    case (Rr =:= nil orelse Rr =:= []) of
                                                        true -> nil;
                                                        false ->
                                                            xa_umac_fw_tl(
                                                                Rem,
                                                                al_cons([al_car(F) | [al_nth(1, F) | al_cons(al_car(Pr), al_car(Rr))]], Acc),
                                                                Own,
                                                                Ctx,
                                                                al_cdr(Rr),
                                                                Tk
                                                            )
                                                    end
                                            end;
                                            false -> case ((Hn =:= "__xa_mod_top") andalso (xa_umac_fw_len(F, 0) =:= 3)) of
                                                true -> xa_umac_fw_tl(
                                                    [al_nth(2, F)],
                                                    nil,
                                                    al_nth(1, F),
                                                    Ctx,
                                                    St,
                                                    al_cons([1, Rem, al_nth(1, F), Acc, Own], Tk)
                                                );
                                                false -> R_1 = xa_umac_fw_ev(F, xa_umac_fw_ctx(Own), 0, Ctx, St, nil),
                                                case (R_1 =:= nil orelse R_1 =:= []) of
                                                    true -> nil;
                                                    false -> xa_umac_fw_tl(Rem, al_cons(al_car(R_1), Acc), Own, Ctx, al_cdr(R_1), Tk)
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case al_null(xa_umac_mentions_fast_spine(F, nil, al_at(Ctx, 6))) of
                    true -> xa_umac_fw_tl(Rem, al_cons(F, Acc), Own, Ctx, St, Tk);
                    false -> R_2 = xa_umac_fw_ev(F, xa_umac_fw_ctx(Own), 0, Ctx, St, nil),
                    case (R_2 =:= nil orelse R_2 =:= []) of
                        true -> nil;
                        false -> xa_umac_fw_tl(Rem, al_cons(al_car(R_2), Acc), Own, Ctx, al_cdr(R_2), Tk)
                    end
                end
            end
    end.

%% Expand every `(idx . form)` item of `work` directly in host code; returns `(list amap mid tot gm rem-fuel)` or `nil`.
% local
xa_umac_fw_work_loop(Work, Amap, Ctx, St) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> [Amap, al_at(St, 0), al_at(St, 1), al_at(St, 2), al_at(St, 3)];
        false ->
            P = al_car(Work),
            R = xa_umac_fw_tl([al_cdr(P)], nil, nil, Ctx, St, nil),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_umac_fw_work_loop(al_cdr(Work), xa_avl_put(al_str(al_car(P)), al_car(R), Amap), Ctx, al_cdr(R))
            end
    end.

%% Attempt direct pure host macro expansion for one wave under global fuel budget `left`; returns
%% `(list amap nid ntot gm rem-left)` on success, or `nil` to fall back seamlessly to the sandbox JIT.
% local
xa_umac_fast_exec_wave(Ready, Helpers, Work, Forms, StartId, Privmap, MmodAl, Ral, Rset, Rmeta, DefidsMap, PrevGm, Left) ->
    case (Left =< 0) of
        true -> nil;
        false ->
            Fenv = xa_fev_build_env(Ready, Helpers, Forms),
            case (Fenv =:= nil orelse Fenv =:= []) of
                true -> nil;
                false ->
                    Wcap = case (Left < 20000000) of
                        true -> Left;
                        false -> 20000000
                    end,
                    Ctx = al_vec([
                        Fenv,
                        Rset,
                        xa_umac_fw_priv_map(Privmap),
                        xa_umac_fw_al_map(MmodAl, #{}),
                        DefidsMap,
                        xa_umac_fw_rmap(Ral, #{}),
                        Rmeta
                    ]),
                    Gm0 = case (not (PrevGm =:= nil orelse PrevGm =:= [])) of
                        true -> PrevGm;
                        false -> xa_umac_fw_ids_put(xa_umac_mg_uniq_loop([Forms], nil, nil), xa_umac_fw_mgc(Work, nil, #{}))
                    end,
                    St0 = al_vec([StartId, 0, Gm0, Wcap, 33554432]),
                    Res = xa_umac_fw_work_loop(Work, nil, Ctx, St0),
                    case (Res =:= nil orelse Res =:= []) of
                        true -> nil;
                        false ->
                            Used = (Wcap - al_nth(4, Res)),
                            RemLeft = case (Left > Used) of
                                true -> (Left - Used);
                                false -> 0
                            end,
                            [al_nth(0, Res), al_nth(1, Res), al_nth(2, Res), al_nth(3, Res), RemLeft]
                    end
            end
    end.

%% Materialize the sandbox bundle `(helpers + compiled macros + walker)` lazily only when the direct host fast path
%% cannot handle a wave (e.g., complex helpers, shadowed builtins, errors, or fuel/depth fallbacks).
% local
xa_umac_build_bundle(Ready, Helpers, Privmap, Hasauth, Authcounts, PreMset, Ral) ->
    CrMacs = xa_umac_compile_ready(Ready, 0, nil, nil, nil, nil, Privmap, Hasauth, Authcounts, PreMset, nil, Ral),
    MacFns = al_car(CrMacs),
    Walker = xa_std_parse_lisp(xa_umac_walker_src()),
    xa_append_fast(Helpers, xa_append_fast(MacFns, Walker)).

%% Plan one macro-expansion wave lazily (without compiling macro ASTs or parsing `xa-umac-walker-src` unless fallback
%% runs); returns `(t . (ready helpers skel work rset privmap hasauth authcounts pre-mset mmod-al ral defids-map forms2 rmeta))`
%% or `(nil . err-msg)`.
% local
xa_umac_plan_pass_lazy(Forms, AllowPre, Ifm) ->
    _Tmc = case al_truthy(AllowPre) of
        true -> true;
        false -> xa_tr_chk_macro_collide(Forms, Ifm)
    end,
    Col = xa_umac_collect_macros(Forms, nil, nil),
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
            Ral = xa_umac_mres_table(Forms, Ready, PreMset),
            Rmeta0 = xa_umac_ready_meta(Ready, Hasauth, Authcounts, PreMset, nil, #{}),
            MmodAl = al_nth(0, Rmeta0),
            DefidsMap = al_nth(1, Rmeta0),
            Ac2 = al_nth(2, Rmeta0),
            Forms2 = case al_truthy(Hasauth) of
                true -> xa_mod_update_privmeta(Forms, Ac2, nil);
                false -> Forms
            end,
            Rset = xa_umac_ready_set(Ready, nil),
            Rmeta = xa_umac_build_rmeta(Ready, Rset, 0, 0, 0, nil),
            Part = xa_umac_partition_fast(Forms2, Rmeta, 0, nil, nil),
            [true | [
    Ready,
    Helpers,
    al_car(Part),
    al_cdr(Part),
    Rset,
    Privmap,
    Hasauth,
    Authcounts,
    PreMset,
    MmodAl,
    Ral,
    DefidsMap,
    Forms2,
    Rmeta
]]
    end.

%% Plan one macro-expansion wave: reject any trait-method/macro collision (catching wave-generated macros), split ready
%% macros, compile dispatchers+walker bundle, and partition forms into work batches.
xa_umac_plan_pass_if(Forms, AllowPre, Ifm) ->
    Pl = xa_umac_plan_pass_lazy(Forms, AllowPre, Ifm),
    case al_null(al_car(Pl)) of
        true -> Pl;
        false ->
            Pi = al_cdr(Pl),
            Bundle = xa_umac_build_bundle(
                al_nth(0, Pi),
                al_nth(1, Pi),
                al_nth(5, Pi),
                al_nth(6, Pi),
                al_nth(7, Pi),
                al_nth(8, Pi),
                al_nth(10, Pi)
            ),
            [true | [Bundle, al_nth(2, Pi), al_nth(3, Pi), al_nth(4, Pi), al_nth(1, Pi)]]
    end.

%% Plan a standard macro-expansion wave with `__xam_p*` placeholder names disallowed.
xa_umac_plan_pass(Forms) ->
    xa_umac_plan_pass_if(Forms, nil, nil).

%% Internal wave loop threading optional cached gensym-owner map `prev-gm` across consecutive fast-path waves.
% local
% !caps: !jit
xa_umac_run_pass_core_gm(Forms, StartId, PassNum, AllowPre, Hset, Left, Ifm, SeenUnit, ImpUnqual, PrevGm) ->
    Uforms = case al_truthy(AllowPre) of
        true -> xa_xao_after_sep(Forms);
        false -> Forms
    end,
    SeenUnit2 = xa_tr_macro_names(Uforms, SeenUnit),
    _Tmc = xa_tr_chk_macro_set(Uforms, Ifm, SeenUnit2),
    _Tic = xa_tr_chk_unqual_imports(Uforms, Ifm, ImpUnqual),
    _Tnc = xa_umac_chk_trait_names(Uforms, ImpUnqual),
    case al_null(xa_umac_has_defmacro_p(Forms)) of
        true -> [true | [Forms, Hset, SeenUnit2]];
        false -> case (PassNum >= 16) of
            true -> al_cons(nil, "Macro expansion meta-pass limit exceeded (max 16)");
            false -> _Pchk = case (PassNum =:= 0) of
                true -> xa_mod_chk_privs_pre(Uforms);
                false -> true
            end,
            Plan = xa_umac_plan_pass_lazy(Forms, AllowPre, Ifm),
            case al_null(al_car(Plan)) of
                true -> Plan;
                false ->
                    Pi = al_cdr(Plan),
                    Ready = al_nth(0, Pi),
                    Helpers = al_nth(1, Pi),
                    Skel = al_nth(2, Pi),
                    Work = al_nth(3, Pi),
                    Rset = al_nth(4, Pi),
                    Hset2 = xa_umac_record_priv_helpers(Helpers, Hset),
                    Fast = xa_umac_fast_exec_wave(
                        Ready,
                        Helpers,
                        Work,
                        al_nth(12, Pi),
                        StartId,
                        al_nth(5, Pi),
                        al_nth(9, Pi),
                        al_nth(10, Pi),
                        Rset,
                        al_nth(13, Pi),
                        al_nth(11, Pi),
                        PrevGm,
                        Left
                    ),
                    case (not (Fast =:= nil orelse Fast =:= [])) of
                        true ->
                            Nforms = xa_umac_splice_skel(Skel, al_nth(0, Fast), nil),
                            xa_umac_run_pass_core_gm(
                                Nforms,
                                al_nth(1, Fast),
                                (PassNum + 1),
                                AllowPre,
                                Hset2,
                                al_nth(4, Fast),
                                Ifm,
                                SeenUnit2,
                                ImpUnqual,
                                al_nth(3, Fast)
                            );
                        false ->
                            Bundle = xa_umac_build_bundle(
                                Ready,
                                Helpers,
                                al_nth(5, Pi),
                                al_nth(6, Pi),
                                al_nth(7, Pi),
                                al_nth(8, Pi),
                                al_nth(10, Pi)
                            ),
                            Smgs = xa_umac_mg_uniq_loop([Forms], nil, nil),
                            Bres = xa_umac_exec_batches(Bundle, Work, StartId, 0, nil, true, 512, Left, Rset, Smgs),
                            case al_null(al_car(Bres)) of
                                true -> Bres;
                                false ->
                                    Bo = al_cdr(Bres),
                                    Nforms_1 = xa_umac_splice_skel(Skel, al_nth(0, Bo), nil),
                                    xa_umac_run_pass_core_gm(
                                        Nforms_1,
                                        al_nth(1, Bo),
                                        (PassNum + 1),
                                        AllowPre,
                                        Hset2,
                                        al_nth(3, Bo),
                                        Ifm,
                                        SeenUnit2,
                                        ImpUnqual,
                                        nil
                                    )
                            end
                    end
            end
        end
    end.

%% Execute iterative macro-expansion waves (up to 16 passes), preferring the direct pure host fast path when eligible
%% and falling back seamlessly to sandbox batches, tracking every macro name defined in the unit across all waves.
%% Returns `(t final-forms hset seen-unit)` or `(nil . err-msg)`.
% !caps: !jit
xa_umac_run_pass_core(Forms, StartId, PassNum, AllowPre, Hset, Left, Ifm, SeenUnit, ImpUnqual) ->
    xa_umac_run_pass_core_gm(
        Forms,
        StartId,
        PassNum,
        AllowPre,
        Hset,
        Left,
        Ifm,
        SeenUnit,
        ImpUnqual,
        nil
    ).

%% Execute iterative macro-expansion waves (up to 16 passes) in sandbox batches, checking trait/macro collisions
%% against both `forms` and sibling metadata `ifm` on every wave and accumulating private macro helper candidates.
% !caps: !jit
xa_umac_run_pass_if(Forms, StartId, PassNum, AllowPre, Hset, Left, Ifm) ->
    Res = xa_umac_run_pass_core(Forms, StartId, PassNum, AllowPre, Hset, Left, Ifm, nil, nil),
    case al_null(al_car(Res)) of
        true -> Res;
        false -> [true | al_cons(al_nth(0, al_cdr(Res)), al_nth(1, al_cdr(Res)))]
    end.

%% Execute iterative macro-expansion waves with no sibling interface metadata.
% !caps: !jit
xa_umac_run_pass_h(Forms, StartId, PassNum, AllowPre, Hset, Left) ->
    xa_umac_run_pass_if(Forms, StartId, PassNum, AllowPre, Hset, Left, nil).

%% Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
%% imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds. When
%% `mpm-allowed` is non-nil (Tier-1 private-module expansion), any Wave >= 1 macro input introducing a new
%% unqualified non-gensym symbol absent from the original source fails closed so dynamic multi-wave synthesis cannot
%% bypass caller ambient-shadow checks.
% !caps: (!try !jit)
xa_umac_run_pass_try_mpm(Forms, StartId, PassNum, Hset, Left, SeenAll, ImpUnqual, MpmAllowed) ->
    Htry = al_try(fun() -> Seen2 = xa_tr_macro_names(Forms, SeenAll),
    _Tmc = xa_tr_chk_macro_set(Forms, nil, Seen2),
    _Tic = xa_tr_chk_unqual_imports(Forms, nil, ImpUnqual),
    _Tnc = xa_umac_chk_trait_names(Forms, ImpUnqual),
    Hasm = xa_umac_has_defmacro_p(Forms),
    _Symc = case (al_truthy(Hasm) andalso
        (PassNum > 0) andalso
        (not (MpmAllowed =:= nil orelse MpmAllowed =:= []))) of
        true -> xa_mpm_chk_wave_syms_loop([Forms], MpmAllowed);
        false -> true
    end,
    al_cons(Hasm, Seen2) end),
    case (not (al_at(Htry, 0) =:= ok)) of
        true -> al_cons(nil, case is_list(al_at(Htry, 1)) of
    true -> al_at(Htry, 1);
    false -> format_sexp(al_at(Htry, 1))
end);
        false -> case al_null(al_car(al_at(Htry, 1))) of
            true -> [true | al_cons(Forms, Hset)];
            false -> case (PassNum >= 16) of
                true -> al_cons(nil, "Macro expansion meta-pass limit exceeded (max 16)");
                false -> Seen2_1 = al_cdr(al_at(Htry, 1)),
                Ptry = al_try(fun() -> _Pchk = case (PassNum =:= 0) of
        true -> xa_mod_chk_privs_pre(Forms);
        false -> true
    end,
    xa_umac_plan_pass_lazy(Forms, nil, nil) end),
                case (not (al_at(Ptry, 0) =:= ok)) of
                    true ->
                        al_cons(nil, case is_list(al_at(Ptry, 1)) of
    true -> al_at(Ptry, 1);
    false -> format_sexp(al_at(Ptry, 1))
end);
                    false ->
                        Plan = al_at(Ptry, 1),
                        case al_null(al_car(Plan)) of
                            true -> Plan;
                            false ->
                                Pi = al_cdr(Plan),
                                Ready = al_nth(0, Pi),
                                Helpers = al_nth(1, Pi),
                                Skel = al_nth(2, Pi),
                                Work = al_nth(3, Pi),
                                Rset = al_nth(4, Pi),
                                Hset2 = xa_umac_record_priv_helpers(Helpers, Hset),
                                Ftry = al_try(fun() -> xa_umac_fast_exec_wave(
        Ready,
        Helpers,
        Work,
        al_nth(12, Pi),
        StartId,
        al_nth(5, Pi),
        al_nth(9, Pi),
        al_nth(10, Pi),
        Rset,
        al_nth(13, Pi),
        al_nth(11, Pi),
        nil,
        Left
    ) end),
                                Fast = case (al_at(Ftry, 0) =:= ok) of
                                    true -> al_at(Ftry, 1);
                                    false -> nil
                                end,
                                case (not (Fast =:= nil orelse Fast =:= [])) of
                                    true ->
                                        Stry = al_try(fun() -> xa_umac_splice_skel(Skel, al_nth(0, Fast), nil) end),
                                        case (not (al_at(Stry, 0) =:= ok)) of
                                            true ->
                                                al_cons(nil, case is_list(al_at(Stry, 1)) of
    true -> al_at(Stry, 1);
    false -> format_sexp(al_at(Stry, 1))
end);
                                            false ->
                                                xa_umac_run_pass_try_mpm(
                                                    al_at(Stry, 1),
                                                    al_nth(1, Fast),
                                                    (PassNum + 1),
                                                    Hset2,
                                                    al_nth(4, Fast),
                                                    Seen2_1,
                                                    ImpUnqual,
                                                    MpmAllowed
                                                )
                                        end;
                                    false ->
                                        Btry = al_try(fun() -> xa_umac_build_bundle(
        Ready,
        Helpers,
        al_nth(5, Pi),
        al_nth(6, Pi),
        al_nth(7, Pi),
        al_nth(8, Pi),
        al_nth(10, Pi)
    ) end),
                                        case (not (al_at(Btry, 0) =:= ok)) of
                                            true ->
                                                al_cons(nil, case is_list(al_at(Btry, 1)) of
    true -> al_at(Btry, 1);
    false -> format_sexp(al_at(Btry, 1))
end);
                                            false ->
                                                Smgs = xa_umac_mg_uniq_loop([Forms], nil, nil),
                                                Bres = xa_umac_exec_batches(al_at(Btry, 1), Work, StartId, 0, nil, true, 512, Left, Rset, Smgs),
                                                case al_null(al_car(Bres)) of
                                                    true -> Bres;
                                                    false ->
                                                        Bo = al_cdr(Bres),
                                                        Stry_1 = al_try(fun() -> xa_umac_splice_skel(Skel, al_nth(0, Bo), nil) end),
                                                        case (not (al_at(Stry_1, 0) =:= ok)) of
                                                            true ->
                                                                al_cons(nil, case is_list(al_at(Stry_1, 1)) of
    true -> al_at(Stry_1, 1);
    false -> format_sexp(al_at(Stry_1, 1))
end);
                                                            false ->
                                                                xa_umac_run_pass_try_mpm(
                                                                    al_at(Stry_1, 1),
                                                                    al_nth(1, Bo),
                                                                    (PassNum + 1),
                                                                    Hset2,
                                                                    al_nth(3, Bo),
                                                                    Seen2_1,
                                                                    ImpUnqual,
                                                                    MpmAllowed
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

%% Exception-safe (`xa-try`) iterative wave loop tracking cumulative macros `seen-all` and top-level unqualified
%% imports `imp-unqual` across every wave and on the final post-expansion forms for daemon/JIT builds.
% !caps: (!try !jit)
xa_umac_run_pass_try_core(Forms, StartId, PassNum, Hset, Left, SeenAll, ImpUnqual) ->
    xa_umac_run_pass_try_mpm(Forms, StartId, PassNum, Hset, Left, SeenAll, ImpUnqual, nil).

%% macro-time helper copies (`<mod>/__xa_mh_<name>`, see xa-mod-rw-def-copy) only serve the macro program: drop them
%% from the expanded program so the run-time code is exactly the module's own definitions
xa_mh_copy_form_p(F) ->
    Fn = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
        true -> xa_def_hdr_name(al_nth(1, F));
        false -> nil
    end,
    case (not (Fn =:= nil orelse Fn =:= [])) of
        true ->
            case al_truthy(begin
                Hn = string:lowercase(al_str(al_car(F))),
                ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local"))
            end) of
                true ->
                    (string_find(string:lowercase(al_str(Fn)), "/__xa_mh_", 0) >= 0);
                false -> nil
            end;
        false -> nil
    end.

%% Filter out `<mod>/__xa_mh_*` macro-time helper copies from an expanded form list.
xa_mh_strip_loop(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_mh_copy_form_p(al_car(Forms))) of
            true -> xa_mh_strip_loop(al_cdr(Forms), Acc);
            false -> xa_mh_strip_loop(al_cdr(Forms), al_cons(al_car(Forms), Acc))
        end
    end.

%% Entry point removing module-internal macro-time helper copies after macro expansion finishes.
xa_mh_strip(Forms) ->
    xa_mh_strip_loop(Forms, nil).

%% Privacy map of the `__xa_mod_priv_meta` record that module flattening put in macro-expanded `forms` (nil without
%% modules): enforcement strips the record before struct/data/trait expansion runs, so callers keep the map.
xa_umac_out_privmap(Hasm, Forms) ->
    case al_truthy(Hasm) of
        true -> al_nth(1, xa_mod_find_privmeta(Forms, nil, nil, nil, nil));
        false -> nil
    end.

%% Give the helpers struct/data/trait expansion generated after a user-macro expansion stripped `__xa_mod_priv_meta`
%% (`make-*`, predicates, accessors, updaters, impl helpers, specializations of a private generic) the module privacy
%% the final enforcement of a macro-free build gives them, so `--no-macro-cache` matches a warm Tier-1 build byte for
%% byte.
xa_mod_localize_gen_privs(Forms, Pm) ->
    xa_mod_localize_priv_defs(Forms, Pm, nil).

%% Body of `xa-expand-user-macros-safe-opts` with fused prescan flags `pf` (`>= 0`) after `defmacro` detection.
% local
% !caps: !jit
% -spec xa_expand_user_macros_safe_body_pf(any(), any(), any(), integer()) -> any().
xa_expand_user_macros_safe_body_pf(Forms0, AllowStash, Ifm, Pf) ->
    Pr = xa_umac_prep_opts_pf(Forms0, AllowStash, Ifm, Pf),
    Hasm = al_nth(0, Pr),
    Mforms = al_nth(1, Pr),
    StartId = al_nth(2, Pr),
    ImpUnqual = al_nth(3, Pr),
    Scope = al_nth(4, Pr),
    ZeroMg = al_nth(5, Pr),
    Res = xa_umac_run_pass_core_gm(
        Mforms,
        StartId,
        0,
        nil,
        nil,
        xa_umac_total_fuel(),
        Ifm,
        nil,
        ImpUnqual,
        case al_truthy(ZeroMg) of
            true -> #{};
            false -> nil
        end
    ),
    case al_null(al_car(Res)) of
        true -> Res;
        false ->
            Out0 = al_nth(0, al_cdr(Res)),
            Hset = al_nth(1, al_cdr(Res)),
            Out1 = case al_truthy(Hasm) of
                true -> xa_mod_enforce_privs(xa_mh_strip(Out0));
                false -> Out0
            end,
            _Chk = xa_check_no_internal_ops_opts(Out1, AllowStash),
            _Msc = xa_umac_chk_scope_traits(Out1, Scope),
            Out = xa_umac_prune_dead_helpers(Out1, Hset),
            [true | al_cons(Out, xa_umac_out_privmap(Hasm, Out0))]
    end.

%% Body of `xa-expand-user-macros-safe-opts` after `xa-umac-scan-mf-top` already confirmed a `defmacro` is present.
% local
% !caps: !jit
xa_expand_user_macros_safe_body(Forms0, AllowStash, Ifm) ->
    xa_expand_user_macros_safe_body_pf(Forms0, AllowStash, Ifm, -1).

%% Expand all user `defmacro` definitions safely in `--caps none` sandboxes, enforce module privacy, and prune
%% dead private helpers (optionally allowing host stash ops in trusted evaluator builds); returns
%% `(t forms . privmap)` (see `xa-umac-out-privmap`) or `(nil . err-msg)`.
% !caps: !jit
xa_expand_user_macros_safe_opts(Forms0, AllowStash, Ifm) ->
    case al_null(xa_umac_scan_mf_top(Forms0, nil, nil)) of
        true -> [true | [Forms0]];
        false -> xa_expand_user_macros_safe_body(Forms0, AllowStash, Ifm)
    end.

%% Daemon-safe (`xa-try`) newtype desugar around `xa-expand-user-macros-try-core`, returning its `(t forms . privmap)`
%% or `(nil . err-msg)`, with macro-generated newtype declarations desugared too.
% !caps: (!try !jit)
xa_expand_user_macros_try(Forms0) ->
    Dtry = al_try(fun() -> xa_nt_desugar_forms(Forms0) end),
    case (not (al_at(Dtry, 0) =:= ok)) of
        true ->
            al_cons(nil, case is_list(al_at(Dtry, 1)) of
    true -> al_at(Dtry, 1);
    false -> format_sexp(al_at(Dtry, 1))
end);
        false ->
            R = xa_expand_user_macros_try_core(al_at(Dtry, 1)),
            case al_null(al_car(R)) of
                true -> R;
                false ->
                    Etry = al_try(fun() -> xa_nt_desugar_forms(al_car(al_cdr(R))) end),
                    case (al_at(Etry, 0) =:= ok) of
                        true -> [true | al_cons(al_at(Etry, 1), al_cdr(al_cdr(R)))];
                        false ->
                            al_cons(nil, case is_list(al_at(Etry, 1)) of
    true -> al_at(Etry, 1);
    false -> format_sexp(al_at(Etry, 1))
end)
                    end
            end
    end.

%% Daemon-safe (`xa-try`) entrypoint expanding user macros and returning `(t forms . privmap)` or `(nil . err-msg)`.
% !caps: (!try !jit)
xa_expand_user_macros_try_core(Forms0) ->
    Htry = al_try(fun() -> xa_umac_has_defmacro_p(Forms0) end),
    case (not (al_at(Htry, 0) =:= ok)) of
        true -> al_cons(nil, case is_list(al_at(Htry, 1)) of
    true -> al_at(Htry, 1);
    false -> format_sexp(al_at(Htry, 1))
end);
        false -> case al_null(al_at(Htry, 1)) of
            true -> Xtry = al_try(fun() -> xa_umac_chk_no_xam_defs(Forms0) end),
            case (al_at(Xtry, 0) =:= ok) of
                true -> [true | [Forms0]];
                false ->
                    al_cons(nil, case is_list(al_at(Xtry, 1)) of
    true -> al_at(Xtry, 1);
    false -> format_sexp(al_at(Xtry, 1))
end)
            end;
            false -> Ptry = al_try(fun() -> xa_umac_prep(Forms0) end),
            case (not (al_at(Ptry, 0) =:= ok)) of
                true ->
                    al_cons(nil, case is_list(al_at(Ptry, 1)) of
    true -> al_at(Ptry, 1);
    false -> format_sexp(al_at(Ptry, 1))
end);
                false ->
                    Pr = al_at(Ptry, 1),
                    Hasm = al_nth(0, Pr),
                    Mforms = al_nth(1, Pr),
                    StartId = al_nth(2, Pr),
                    ImpUnqual = al_nth(3, Pr),
                    Scope = al_nth(4, Pr),
                    Res = xa_umac_run_pass_try_core(Mforms, StartId, 0, nil, xa_umac_total_fuel(), nil, ImpUnqual),
                    case al_null(al_car(Res)) of
                        true -> Res;
                        false ->
                            Etry = al_try(fun() -> Out0 = al_car(al_cdr(Res)),
    Hset = al_cdr(al_cdr(Res)),
    Out1 = case al_truthy(Hasm) of
        true -> xa_mod_enforce_privs(xa_mh_strip(Out0));
        false -> Out0
    end,
    _Chk = xa_check_no_internal_ops(Out1),
    _Msc = xa_umac_chk_scope_traits(Out1, Scope),
    al_cons(xa_umac_prune_dead_helpers(Out1, Hset), xa_umac_out_privmap(Hasm, Out0)) end),
                            case (al_at(Etry, 0) =:= ok) of
                                true -> al_cons(true, al_at(Etry, 1));
                                false ->
                                    al_cons(nil, case is_list(al_at(Etry, 1)) of
    true -> al_at(Etry, 1);
    false -> format_sexp(al_at(Etry, 1))
end)
                            end
                    end
            end
        end
    end.

%% Top-level user macro expander raising a compile error on expansion failure (optionally allowing host stash ops).
% !caps: !jit
xa_expand_user_macros_opts(Forms0, AllowStash) ->
    xa_expand_user_macros_if(Forms0, AllowStash, nil).

%% Expand user macros (field type names of sibling XIF metadata `ifm` recognized), raising a compile error on failure;
%% returns `(forms . privmap)` for `xa-mod-localize-gen-privs`.
% !caps: !jit
xa_expand_user_macros_pm(Forms0, AllowStash, Ifm) ->
    Pf0 = xa_umac_prescan_top(Forms0, nil, 0),
    NtClean = ((Pf0 band 20) =:= 0),
    Forms1 = case al_truthy(NtClean) of
        true -> Forms0;
        false -> xa_nt_desugar_forms(Forms0)
    end,
    Pf = case (Forms1 =:= Forms0) of
        true -> Pf0;
        false -> -1
    end,
    Spm = nil,
    case al_null(xa_umac_scan_mf_top(Forms1, nil, nil)) of
        true -> al_cons(Forms1, Spm);
        false ->
            R = xa_expand_user_macros_safe_body_pf(Forms1, AllowStash, Ifm, Pf),
            case al_truthy(al_car(R)) of
                true ->
                    al_cons(xa_umac_nt_desugar_fast(al_car(al_cdr(R))), case al_null(al_cdr(al_cdr(R))) of
    true -> Spm;
    false -> al_cdr(al_cdr(R))
end);
                false -> error(("Macro expansion error: " ++ al_cdr(R)))
            end
    end.

%% Expand user macros after recognizing field type names supplied by sibling XIF metadata.
% !caps: !jit
xa_expand_user_macros_if(Forms0, AllowStash, Ifm) ->
    al_car(xa_expand_user_macros_pm(Forms0, AllowStash, Ifm)).

%% Top-level user macro expander raising a compile error on expansion failure (fast no-op when no `defmacro` exists).
% !caps: !jit
xa_expand_user_macros(Forms0) ->
    xa_expand_user_macros_opts(Forms0, nil).

%% Unified program frontend expansion: runs user macro expansion if `defmacro` is present, else normalizes vec literals and expands modules.
% !caps: !jit
xa_expand_program(Forms0) ->
    xa_expand_program_if(Forms0, nil).

%% Check whether a formatted `f64` string already contains `.`, `e`, or `E` so integer-valued floats get a `.0` suffix.
xa_fmt_f64_has_dot_exp_p(S, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 46) orelse (Cc =:= 101) orelse (Cc =:= 69)) of
                true -> true;
                false -> xa_fmt_f64_has_dot_exp_p(S, (I + 1), N)
            end
    end.

%% Format an `f64` value as valid readable Alien source (`1e999`, `-1e999`, or decimal with `.0`), failing closed on
%% `NaN` because Alien's reader has no `NaN` literal (emitting `(f64 "nan")` corrupts quoted data and invites capture).
xa_fmt_src_f64(X) ->
    case (not (X == X)) of
        true -> error("Cannot serialize f64 NaN as Alien source (no NaN reader literal)");
        false ->
            S = al_str(X),
            case (S =:= "inf") of
                true -> "1e999";
                false -> case (S =:= "-inf") of
                    true -> "-1e999";
                    false -> case al_truthy(xa_fmt_f64_has_dot_exp_p(S, 0, al_len(S))) of
                        true -> S;
                        false -> (S ++ ".0")
                    end
                end
            end
    end.

%% Recognize a proper `(__xa_vec_lit ...)` list form so the source printer renders it back as `#(...)`.
xa_fmt_src_is_veclit_p(V) ->
    case al_null((is_list(V) andalso V =/= [])) of
        true -> nil;
        false ->
            Hd = al_car(V),
            case is_atom(Hd) of
                true ->
                    case (al_str(Hd) =:= "__xa_vec_lit") of
                        true ->
                            xa_std_proper_list_p(al_cdr(V));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Recognize a proper 2-element `(unquote x)`, `(unquote-splicing x)`, or `(quasiquote x)` form for quasiquote depth tracking.
xa_fmt_src_is_qq_form_p(V) ->
    case ((is_list(V) andalso V =/= []) andalso
        is_atom(al_car(V)) andalso
        al_pairp(al_cdr(V)) andalso
        al_null(al_cdr(al_cdr(V)))) of
        true ->
            Hn = string:lowercase(al_str(al_car(V))),
            ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing") orelse (Hn =:= "quasiquote"));
        false -> nil
    end.

%% Return the element printer mode for vectors (`mode` inside `case` keys or quasiquote templates, else `4`).
xa_fmt_src_vec_mode(Mode) ->
    case ((Mode =:= 6) orelse (Mode >= 10)) of
        true -> Mode;
        false -> 4
    end.

%% Push reversed list elements onto the worklist using `(m0 m1 m2)` for indices `0`, `1`, and `>= 2`.
xa_fmt_src_push_rev_modes(Relems, Idx, M0, M1, M2, Stk) ->
    case (Relems =:= nil orelse Relems =:= []) of
        true -> Stk;
        false ->
            Itm = al_car(Relems),
            Nxt = al_cdr(Relems),
            Em = case (Idx =:= 0) of
                true -> M0;
                false -> case (Idx =:= 1) of
                    true -> M1;
                    false -> M2
                end
            end,
            S1 = al_cons([1 | al_cons(Em, Itm)], Stk),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> S1;
                false ->
                    S2 = al_cons(al_cons(0, " "), S1),
                    xa_fmt_src_push_rev_modes(Nxt, (Idx - 1), M0, M1, M2, S2)
            end
    end.

%% Push reversed list elements separated by spaces onto the iterative S-expression source-printer worklist.
xa_fmt_src_push_rev_elems(Relems, Mode, Stk) ->
    case (Relems =:= nil orelse Relems =:= []) of
        true -> Stk;
        false ->
            Itm = al_car(Relems),
            Nxt = al_cdr(Relems),
            S1 = al_cons([1 | al_cons(Mode, Itm)], Stk),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> S1;
                false ->
                    S2 = al_cons(al_cons(0, " "), S1),
                    xa_fmt_src_push_rev_elems(Nxt, Mode, S2)
            end
    end.

%% Push vector elements separated by spaces onto the iterative source-printer worklist using `vmode`.
xa_fmt_src_push_vec_elems(V, I, Vmode, Stk) ->
    case (I < 0) of
        true -> Stk;
        false ->
            S1 = al_cons([1 | al_cons(Vmode, al_at(V, I))], Stk),
            S2 = case (I > 0) of
                true -> al_cons(al_cons(0, " "), S1);
                false -> S1
            end,
            xa_fmt_src_push_vec_elems(V, (I - 1), Vmode, S2)
    end.

%% Push an improper dotted-pair tail (` . <tail>`) onto the iterative source-printer worklist.
xa_fmt_src_pair_tail(Tail, Mode, Stk) ->
    case (Tail =:= nil orelse Tail =:= []) of
        true -> Stk;
        false ->
            S1 = al_cons([1 | al_cons(Mode, Tail)], Stk),
            al_cons(al_cons(0, " . "), S1)
    end.

%% Collect a list spine in reverse order with element count and terminating tail, stopping before embedded
%% `__xa_vec_lit` forms (and before dotted `unquote`/`unquote-splicing`/`quasiquote` tails inside quasiquote).
xa_fmt_src_collect_list(Cur, Mode, Acc, Cnt) ->
    case al_null((is_list(Cur) andalso Cur =/= [])) of
        true -> [Acc, Cur, Cnt];
        false -> case al_truthy(xa_fmt_src_is_veclit_p(Cur)) of
            true -> [Acc, Cur, Cnt];
            false -> case ((Mode >= 10) andalso (Cnt > 0) andalso al_truthy(xa_fmt_src_is_qq_form_p(Cur))) of
                true -> [Acc, Cur, Cnt];
                false -> xa_fmt_src_collect_list(al_cdr(Cur), Mode, al_cons(al_car(Cur), Acc), (Cnt + 1))
            end
        end
    end.

%% Compute `(m0 m1 m2)` child modes for a list pair, mirroring `xa-nvl-modes` / `xa-nvl-visit-qq-pair` so
%% code-position `(quote <f64>)` unquotes only in true code mode (never inside quotes, quasiquotes, or `case` keys).
xa_fmt_src_list_modes(Mode, Item) ->
    Hd = al_car(Item),
    Tl = al_cdr(Item),
    Hn = case is_atom(Hd) of
        true -> string:lowercase(al_str(Hd));
        false -> ""
    end,
    case (Mode >= 10) of
        true -> case (((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) andalso
            (is_list(Tl) andalso Tl =/= []) andalso
            al_null(al_cdr(Tl))) of
            true -> Nk = case (Mode =:= 10) of
                true -> 1;
                false -> (Mode - 1)
            end,
            [1, Nk, Nk];
            false -> case ((Hn =:= "quasiquote") andalso (is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                true -> [1, (Mode + 1), (Mode + 1)];
                false -> [Mode, Mode, Mode]
            end
        end;
        false -> case (Mode =:= 4) of
            true -> [4, 4, 4];
            false -> case (Mode =:= 6) of
                true -> [6, 6, 6];
                false -> case (Mode =:= 5) of
                    true -> [6, 1, 1];
                    false -> case (Hn =:= "quote") of
                        true -> [1, 4, 4];
                        false -> case (Hn =:= "quasiquote") of
                            true -> [1, 10, 10];
                            false -> case (Hn =:= "case") of
                                true -> [1, 1, 5];
                                false -> [1, 1, 1]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Render a pair form as `#(...)`, `'datum` (unquoting f64 only in true code mode), or a proper/dotted list.
xa_fmt_src_pair(Item, Mode, Stk, Out, Lp, Rp) ->
    case al_truthy(xa_fmt_src_is_veclit_p(Item)) of
        true -> Elems = al_cdr(Item),
        case (Elems =:= nil orelse Elems =:= []) of
            true -> xa_fmt_src_loop(Stk, al_cons("#()", Out), Lp, Rp);
            false ->
                S1 = al_cons(al_cons(0, Rp), Stk),
                S2 = xa_fmt_src_push_rev_elems(lists:reverse(Elems), xa_fmt_src_vec_mode(Mode), S1),
                xa_fmt_src_loop(S2, al_cons(("#" ++ Lp), Out), Lp, Rp)
        end;
        false -> case al_truthy(xa_std_is_quote_form(Item)) of
            true -> Qval = al_nth(1, Item),
            case ((Mode =:= 1) andalso is_float(Qval)) of
                true -> xa_fmt_src_loop(Stk, al_cons(xa_fmt_src_f64(Qval), Out), Lp, Rp);
                false -> xa_fmt_src_loop(al_cons([1 | al_cons(4, Qval)], Stk), al_cons("'", Out), Lp, Rp)
            end;
            false -> Col = xa_fmt_src_collect_list(Item, Mode, nil, 0),
            Relems = al_nth(0, Col),
            Tail = al_nth(1, Col),
            Cnt = al_nth(2, Col),
            Ms = xa_fmt_src_list_modes(Mode, Item),
            M0 = al_nth(0, Ms),
            M1 = al_nth(1, Ms),
            M2 = al_nth(2, Ms),
            S1_1 = al_cons(al_cons(0, Rp), Stk),
            S2_1 = xa_fmt_src_pair_tail(Tail, M2, S1_1),
            S3 = xa_fmt_src_push_rev_modes(Relems, (Cnt - 1), M0, M1, M2, S2_1),
            xa_fmt_src_loop(S3, al_cons(Lp, Out), Lp, Rp)
        end
    end.

%% Iterative stack-based S-expression printer turning expanded AST values back into valid Alien source text.
xa_fmt_src_loop(Stk, Out, Lp, Rp) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> xa_std_join_rev(Out);
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_car(Top),
            case (Tag =:= 0) of
                true -> xa_fmt_src_loop(Rem, al_cons(al_cdr(Top), Out), Lp, Rp);
                false ->
                    Payload = al_cdr(Top),
                    Mode = al_car(Payload),
                    Item = al_cdr(Payload),
                    case (Item =:= nil orelse Item =:= []) of
                        true -> xa_fmt_src_loop(Rem, al_cons("nil", Out), Lp, Rp);
                        false -> case is_atom(Item) of
                            true -> xa_fmt_src_loop(Rem, al_cons(xa_std_sym_repr(al_str(Item)), Out), Lp, Rp);
                            false -> case is_float(Item) of
                                true -> xa_fmt_src_loop(Rem, al_cons(xa_fmt_src_f64(Item), Out), Lp, Rp);
                                false -> case is_number(Item) of
                                    true -> xa_fmt_src_loop(Rem, al_cons(al_str(Item), Out), Lp, Rp);
                                    false -> case is_list(Item) of
                                        true -> xa_fmt_src_loop(Rem, al_cons(xa_std_escape_str(Item), Out), Lp, Rp);
                                        false -> case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                                            true -> N = al_len(Item),
                                            case (N =:= 0) of
                                                true -> xa_fmt_src_loop(Rem, al_cons("#()", Out), Lp, Rp);
                                                false ->
                                                    S1 = al_cons(al_cons(0, Rp), Rem),
                                                    S2 = xa_fmt_src_push_vec_elems(Item, (N - 1), xa_fmt_src_vec_mode(Mode), S1),
                                                    xa_fmt_src_loop(S2, al_cons(("#" ++ Lp), Out), Lp, Rp)
                                            end;
                                            false -> case (is_list(Item) andalso Item =/= []) of
                                                true -> xa_fmt_src_pair(Item, Mode, Rem, Out, Lp, Rp);
                                                false -> xa_fmt_src_loop(Rem, al_cons(format_sexp(Item), Out), Lp, Rp)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Format a sequence of top-level expanded forms separated by blank lines into a source program string.
xa_fmt_src_prog_loop(Forms, Acc, Lp, Rp) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> xa_std_join_rev(al_cons("\n", Acc));
        false ->
            Job = [1 | al_cons(1, al_car(Forms))],
            Fstr = xa_fmt_src_loop([Job], nil, Lp, Rp),
            Nxt = al_cdr(Forms),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> xa_fmt_src_prog_loop(Nxt, al_cons(Fstr, Acc), Lp, Rp);
                false -> xa_fmt_src_prog_loop(Nxt, ["\n\n" | al_cons(Fstr, Acc)], Lp, Rp)
            end
    end.

%% Build `#(rset m0 m1 m2 hi lmask lm0 lm1 lm2 lhi)` pre-filter matching length, first byte, and last byte of `ready` macros.
% local
xa_umac_build_rmeta_ex(Ready, Rset, M0, M1, M2, Hi, Lmask, Lm0, Lm1, Lm2, Lhi) ->
    case (Ready =:= nil orelse Ready =:= []) of
        true -> al_vec([Rset, M0, M1, M2, Hi, Lmask, Lm0, Lm1, Lm2, Lhi]);
        false ->
            Mn = string:lowercase(al_str(al_nth(1, al_car(Ready)))),
            N = al_len(Mn),
            C = case (N > 0) of
                true -> al_at(Mn, 0);
                false -> 0
            end,
            Lc = case (N > 0) of
                true -> al_at(Mn, al_wrap((N - 1)));
                false -> 0
            end,
            Nlm = (Lmask bor al_wrap((1 bsl (case (N < 60) of
    true -> N;
    false -> 60
end band 63)))),
            V1 = xa_umac_mask_add_byte(C, M0, M1, M2, Hi),
            V2 = case ((C >= 97) andalso (C =< 122)) of
                true -> xa_umac_mask_add_byte(al_wrap((C - 32)), al_at(V1, 0), al_at(V1, 1), al_at(V1, 2), al_at(V1, 3));
                false -> V1
            end,
            Lv1 = xa_umac_mask_add_byte(Lc, Lm0, Lm1, Lm2, Lhi),
            Lv2 = case ((Lc >= 97) andalso (Lc =< 122)) of
                true ->
                    xa_umac_mask_add_byte(
                        al_wrap((Lc - 32)),
                        al_at(Lv1, 0),
                        al_at(Lv1, 1),
                        al_at(Lv1, 2),
                        al_at(Lv1, 3)
                    );
                false -> Lv1
            end,
            xa_umac_build_rmeta_ex(
                al_cdr(Ready),
                Rset,
                al_at(V2, 0),
                al_at(V2, 1),
                al_at(V2, 2),
                al_at(V2, 3),
                Nlm,
                al_at(Lv2, 0),
                al_at(Lv2, 1),
                al_at(Lv2, 2),
                al_at(Lv2, 3)
            )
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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

