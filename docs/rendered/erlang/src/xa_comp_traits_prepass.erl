% [Alien pure view (erlang) | 163 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_vecn_packed_head_p/1, xa_raw_type_has_param_loop/1, xa_raw_type_has_param_p/1, xa_raw_data_vars_has_param_p/1, xa_scan_pre_params_has_param_p/1, xa_scan_pre_defun_has_param_p/2, xa_scan_pre_mark_gen/1, xa_scan_pre_struct_meta/2, xa_data_vars_raw_types/2, xa_scan_pre_data_meta/2, xa_scan_pre_mark_user_std/2, xa_scan_pre_has_typed_p/1, xa_scan_pre_ho_sc/4, xa_scan_pre_ho_loop/3, xa_scan_pre_add_syms/2, xa_scan_pre_push_case/3, xa_scan_pre_push_cond/3, xa_scan_pre_ho_let/8, xa_scan_pre_push_param_preds/3, xa_scan_pre_push_ret_pred/5, xa_scan_pre_defun_ho_in/3, xa_scan_pre_defun_ho/1, xa_scan_pre_mark_ho/1, xa_scan_pre_mark_ho_strong/1, xa_scan_pre_mark_let_ann/1, xa_scan_pre_st_put/3, xa_scan_pre_st_cons/3, xa_data_genfn_count/2, xa_scan_pre_metas_loop/5, xa_scan_pre_metas/2, xa_cflags_drop_strict/1, xa_scan_top_loop_if/3, xa_scan_top_loop/2, xa_scan_top_loop_pre/2, xa_scan_top_raw/2, xa_scan_ffi_cb_spine/2, xa_scan_has_ffi_cb_p/1, xa_scan_cb_rewrite_top/1, xa_scan_cb_note/2, xa_scan_ffi_param_norms/2, xa_scan_extern_c/3, xa_scan_export_c/3, xa_scan_data_put_tags/3, xa_scan_export/3, xa_parse_typed_params_tp/8, xa_scan_record_fntype/5, xa_scan_record_rest/3, xa_rest_any_p/1, xa_scan_record_raw_fntype/5, xa_scan_record_fntparams/3, xa_parse_param_uniques/3, xa_scan_record_fnmeta/5, xa_cmod_declared_retcnt/2, xa_validate_fn_type_effs/2, xa_validate_tdecl_effs/2, xa_scan_record_fneff/4, xa_scan_record_ffi_raw_fntype/5, xa_scan_record_declared_retcnt/4, xa_scan_record_pending_contract/3, xa_contract_retcnt_defs/4, xa_wrap_pending_contracts_loop/6, xa_scan_finish_pending_contracts/1, xa_scan_record_raw_i64_fn/4, xa_scan_defun/4, xa_scan_defun_locflag/3, xa_scan_defun_update/7, xa_scan_defvar/3, xa_sym_set_add_list/2, xa_let_bind_names/2, xa_push_exprs_with/3, xa_push_let_rhss/3, xa_push_letstar/3, xa_push_cond_clauses/3, xa_free_vars_loop/4, xa_free_var_sym/6, xa_push_case_clauses/3, xa_free_var_form/7, xa_free_var_mvlet/6, xa_free_var_case/6, xa_free_var_let/6, xa_free_var_letstar/6, xa_free_var_lambda/6, xa_free_var_setq/6, xa_scan_mutcap_loop/3, xa_scan_mc_case/5, xa_scan_mc_case_cls/5, xa_scan_mc_setq/5, xa_scan_mc_lam/5, xa_scan_mc_let/5, xa_scan_mc_letstar/5, xa_push_mc_rhss/2, xa_push_mc_rhss_safe/2, xa_scan_mc_cond/5, xa_intersect_sets/3, xa_avl_keys_stk/2, xa_analyze_fn_body_with/2, xa_str_in_list_p/2, xa_op_required_cap/1, xa_op_stdio_fd_lit_p/1, xa_op_stdio_fd_call_p/2, xa_op_call_required_cap/2, xa_caps_drop_jit/2, xa_cap_allowed_p/2, xa_split_comma_loop/5, xa_split_comma/1, xa_caps_to_strs/2, xa_parse_caps_spec/1, xa_sandbox_caps_spec/1, xa_macro_scratch_caps/0, xa_macro_scratch_caps_p/1, xa_cap_let_names/2, xa_cap_push_letstar/3, xa_cap_check_let/7, xa_cap_check_letstar/7, xa_cap_check_mvlet/7, xa_cap_check_lambda/7, xa_cap_check_form/9, xa_cap_check_loop/5, xa_cap_check_funs/4, xa_caps_from_deny_mask/1, xa_caps_eff_deny_mask/1, xa_check_caps_mod/1, xa_leaf_cond_push/2, xa_inline_compound_quote_p/1, xa_ref_scan_push_case/2, xa_ref_scan_loop/4, xa_ref_scan_let/5, xa_ref_scan_sym/5, xa_shake_bfs_loop/3, xa_shake_seed_names/4, xa_shake_collect_pub/3, xa_shake_filter_ord/3, xa_shake_mod_opts/3, xa_shake_mod/2, xa_shake_mod_pub/2, xa_shake_mod_finish/3, xa_static_fix_expr_p/3, xa_fp_std_hook_p/1, xa_fp_can_seed_p/4, xa_fp_seed_locals/5, xa_fp_init_flags/3, xa_fp_pfix_has_p/2, xa_fp_arg_fix_p/3, xa_fp_merge_args/7, xa_fp_mark_escape/2, xa_fp_record_call/6, xa_fp_seed_pfix/3, xa_fp_let_body_pfix/5, xa_fp_push_letstar/5, xa_fp_push_exprs_tbl/4, xa_fp_scan_loop/5, xa_fp_scan_let/7, xa_fp_scan_letstar/7, xa_fp_scan_mvlet/7, xa_fp_scan_lam/7, xa_fp_prepare_defuns_with/5, xa_fp_scan_defuns/4, xa_fp_finalize/3, xa_fp_run_pass/6, xa_infer_fixparams_with/2, xa_infer_fixparams/1]).

%% Recognizes an applied packed vector head (`(f64-vec N)`, `(!u8-vec N)`), the only shape in which a packed
%% vector carries a compile-time length index and therefore needs its raw signature kept.
xa_vecn_packed_head_p(Hs) ->
    case ((al_len(Hs) > 1) andalso (al_at(Hs, 0) =:= 33)) of
        true -> xa_vecn_packed_kind_p(al_sub(Hs, 1, al_len(Hs)));
        false -> xa_vecn_packed_kind_p(Hs)
    end.

%% Explicit-stack scan testing whether a raw type expression tree contains any parameterized container
%% constructor (`vec`, `list`, `pvec`, `map`, `pair`, `!vec`, `!map`) that requires `xa-gtyp-check-mod-lim`.
xa_raw_type_has_param_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X))) of
                true -> Hs = string:lowercase(al_str(al_car(X))),
                case ((Hs =:= "vec") orelse
                    (Hs =:= "list") orelse
                    (Hs =:= "pvec") orelse
                    (Hs =:= "map") orelse
                    (Hs =:= "pair") orelse
                    (Hs =:= "!vec") orelse
                    (Hs =:= "!map") orelse
                    (Hs =:= "fn") orelse
                    (Hs =:= "values") orelse
                    (Hs =:= "?") orelse
                    (Hs =:= "tuple") orelse
                    (Hs =:= "pid") orelse
                    (Hs =:= "or") orelse
                    (Hs =:= "record") orelse
                    (Hs =:= "!record") orelse
                    al_truthy(xa_vecn_packed_head_p(Hs)) orelse
                    (Hs =:= "future")) of
                    true -> true;
                    false -> xa_raw_type_has_param_loop(xa_ffi_push_any(al_cdr(X), Rem))
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_raw_type_has_param_loop([al_car(X) | al_cons(al_cdr(X), Rem)]);
                    false -> xa_raw_type_has_param_loop(Rem)
                end
            end
    end.

%% Predicate checking whether a single raw type expression mentions a parameterized container type.
xa_raw_type_has_param_p(Rawt) ->
    xa_raw_type_has_param_loop([Rawt]).

%% Checks whether any ADT variant's raw field type list uses a parameterized container type.
xa_raw_data_vars_has_param_p(Rawvars) ->
    case (Rawvars =:= nil orelse Rawvars =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Rawvars)) andalso
            al_truthy(xa_raw_type_has_param_loop(al_cdr(al_car(Rawvars))))) of
            true -> true;
            false -> xa_raw_data_vars_has_param_p(al_cdr(Rawvars))
        end
    end.

%% Checks whether any parameter in a `defun` parameter list carries a parameterized container annotation.
xa_scan_pre_params_has_param_p(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_pairp(al_cdr(P)) andalso
                al_truthy(xa_raw_type_has_param_p(al_nth(1, P)))) of
                true -> true;
                false -> xa_scan_pre_params_has_param_p(al_cdr(Ps))
            end
    end.

%% Checks whether a `defun`/`defun-local` signature uses function-level type parameters or any parameterized
%% container/function type so `" ?has_gen"` can be set before `xa-scan-top-raw` scans any function.
xa_scan_pre_defun_has_param_p(F, Stypes) ->
    case (not (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F))))) of
        true -> nil;
        false -> case al_pairp(al_nth(1, F)) of
            true -> true;
            false -> case al_truthy(xa_scan_pre_params_has_param_p(al_nth(2, F))) of
                true -> true;
                false -> Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
                case (al_truthy(al_car(Sig)) andalso al_pairp(al_nth(1, Sig))) of
                    true ->
                        Retsp = xa_split_ret_refinement_in(al_nth(1, Sig), Stypes, true),
                        xa_raw_type_has_param_p(al_car(Retsp));
                    false -> nil
                end
            end
        end
    end.

%% Idempotently sets the `" ?has_gen"` flag in `mod`'s `stypes` table to enable `xa-gtyp-check-mod-lim`.
xa_scan_pre_mark_gen(Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case ((not (St =:= nil orelse St =:= [])) andalso al_truthy(xa_sb_has_p(" ?has_gen", St))) of
        true -> Mod;
        false -> xa_cmod_set_typtbl(Mod, [Ft, xa_sb_put(" ?has_gen", true, St)])
    end.

%% Registers a `__xa_struct_meta` form into `xa-cmod`'s `stypes` table, interning its tag symbol and generic metadata.
xa_scan_pre_struct_meta(F, Mod) ->
    Nstr = al_nth(1, F),
    Nf = al_nth(2, F),
    Ftypes = al_nth(3, F),
    Ntparams = case (al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(F))))) andalso is_number(al_nth(4, F))) of
        true -> al_nth(4, F);
        false -> 0
    end,
    Rawftypes = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F)))))) of
        true -> al_nth(5, F);
        false -> nil
    end,
    Tparams = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F))))))) of
        true -> al_nth(6, F);
        false -> nil
    end,
    Sname = ("struct:" ++ Nstr),
    Sp = xa_cmod_intern_sym(("__struct_" ++ Nstr), Mod),
    Mod1 = al_cdr(Sp),
    Tt = xa_cmod_typtbl(Mod1),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    St1 = xa_sb_put(Sname, al_cons(Nf, Ftypes), St),
    _Effok = xa_validate_tdecl_effs(Rawftypes, xa_hdr_effparams_only(Tparams, nil)),
    Hasgen = case (Ntparams > 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_raw_type_has_param_loop(Rawftypes)
    end,
    St2a = xa_sb_put((" ?typmeta:" ++ Nstr), [Ntparams, Tparams, Rawftypes, nil], St1),
    St2 = case al_truthy(Hasgen) of
        true -> xa_sb_put(" ?has_gen", true, St2a);
        false -> St2a
    end,
    Oldall = begin
        Ah = xa_sb_get(" ?all_tparams", St2),
        case (Ah =:= nil orelse Ah =:= []) of
            true -> nil;
            false -> al_cdr(Ah)
        end
    end,
    Newall = xa_str_list_to_avl(Tparams, Oldall),
    St3 = xa_sb_put(" ?all_tparams", Newall, St2),
    xa_cmod_set_typtbl(Mod1, [Ft, St3]).

%% Flattens an ADT's `(VariantName FieldType ...)` list into one list of raw field type expressions.
xa_data_vars_raw_types(Rawvars, Acc) ->
    case (Rawvars =:= nil orelse Rawvars =:= []) of
        true -> Acc;
        false ->
            xa_data_vars_raw_types(
                al_cdr(Rawvars),
                case al_pairp(al_car(Rawvars)) of
                    true -> xa_rev_prepend(al_cdr(al_car(Rawvars)), Acc);
                    false -> Acc
                end
            )
    end.

%% Registers a `__xa_data_meta` ADT into `stypes` (data record, negative-arity struct entry, variant tags,
%% and generic metadata).
xa_scan_pre_data_meta(F, Mod) ->
    Tname = al_nth(1, F),
    Base = al_nth(2, F),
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
    Dkey = ("data:" ++ Tname),
    Skey = ("struct:" ++ Tname),
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    Rec = [Base, Vmeta],
    St1 = xa_sb_put(Dkey, Rec, St),
    St2 = xa_sb_put(Skey, al_cons(-1, Rec), St1),
    St3 = xa_scan_data_put_tags(Vmeta, Skey, St2),
    _Effok = xa_validate_tdecl_effs(xa_data_vars_raw_types(Rawvars, nil), xa_hdr_effparams_only(Tparams, nil)),
    Hasgen = case (Ntparams > 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_raw_data_vars_has_param_p(Rawvars)
    end,
    St4a = xa_sb_put((" ?typmeta:" ++ Tname), [Ntparams, Tparams, Rawvars, true], St3),
    St4 = case al_truthy(Hasgen) of
        true -> xa_sb_put(" ?has_gen", true, St4a);
        false -> St4a
    end,
    Oldall = begin
        Ah = xa_sb_get(" ?all_tparams", St4),
        case (Ah =:= nil orelse Ah =:= []) of
            true -> nil;
            false -> al_cdr(Ah)
        end
    end,
    Newall = xa_str_list_to_avl(Tparams, Oldall),
    St5 = xa_sb_put(" ?all_tparams", Newall, St4),
    xa_cmod_set_typtbl(Mod, [Ft, St5]).

%% Records that user code defined a function shadowing a public stdlib name so polymorphic stdlib typing
%% does not override the user's definition.
xa_scan_pre_mark_user_std(Fname, Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    xa_cmod_set_typtbl(Mod, [Ft, xa_sb_put((" ?user_std:" ++ Fname), true, St)]).

%% Explicit-stack scan testing whether any nested expression (e.g. inside `xa-try`) contains a typed
%% `lambda` or typed `mv-let` binder without triggering `has_ho` / `has_ho_strong` on untyped `xa-try` thunks.
xa_scan_pre_has_typed_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_scan_pre_has_typed_p(Rem);
                false ->
                    Hd = al_car(E),
                    Args = al_cdr(E),
                    case al_null(is_atom(Hd)) of
                        true -> xa_scan_pre_has_typed_p(xa_rev_prepend(E, Rem));
                        false ->
                            Hn = xa_bi_name(al_str(Hd)),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_scan_pre_has_typed_p(Rem);
                                false -> case al_truthy(xa_rec_kw_put_p(Hn, Args)) of
                                    true -> true;
                                    false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> Lh = xa_parse_lambda_hdr(Args),
                                        case (al_truthy(xa_pure_typed_binder_p(al_nth(0, Lh))) orelse al_truthy(al_nth(2, Lh))) of
                                            true -> true;
                                            false -> xa_scan_pre_has_typed_p(xa_rev_prepend(al_nth(4, Lh), Rem))
                                        end;
                                        false -> case ((Hn =:= "mv-let") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                            true -> case al_truthy(xa_pure_typed_binder_p(al_car(Args))) of
                                                true -> true;
                                                false -> xa_scan_pre_has_typed_p(al_cons(al_nth(1, Args), xa_rev_prepend(al_cdr(al_cdr(Args)), Rem)))
                                            end;
                                            false -> xa_scan_pre_has_typed_p(xa_rev_prepend(Args, Rem))
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Pushes reachable short-circuit operands of `and` (`stop-t` = `nil`) or `or` (`stop-t` = `t`) inside a refinement
%% predicate onto `rem`, returning `(t . nil)` if any pruned dead tail holds a typed binder or `(nil . new-stk)` else.
xa_scan_pre_ho_sc(Args, Lex, StopT, Rem) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> al_cons(nil, Rem);
        false ->
            A = al_car(Args),
            Tl = al_cdr(Args),
            case al_truthy(case al_truthy(StopT) of
                true -> ((A =:= true) andalso al_null(xa_sb_has_p("t", Lex)));
                false -> (A =:= nil orelse A =:= [])
            end) of
                true ->
                    case ((is_list(Tl) andalso Tl =/= []) andalso
                        al_truthy(xa_asm_proper_list_p(Tl)) andalso
                        al_truthy(xa_scan_pre_has_typed_p(Tl))) of
                        true -> [true];
                        false -> al_cons(nil, Rem)
                    end;
                false -> xa_scan_pre_ho_sc(Tl, Lex, StopT, al_cons(al_cons(A, Lex), Rem))
            end
    end.

%% Explicit-stack scan classifying user higher-order constructs: `3` for typed lambda/mv-let, `2` for strong HO,
%% `1` for soft HO, `0` for none; keeps scanning past `2` so nested typed binders still trigger `" ?has_gen"`.
%% When `refp` is true (scanning refinement predicates), dead constant branches of `and`/`or`/`if` do not promote HO
%% while still scanning for nested typed binders that require annotation stripping.
xa_scan_pre_ho_loop(Stk, Best, Refp) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Best;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_car(It),
            Lex = al_cdr(It),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_scan_pre_ho_loop(Rem, Best, Refp);
                false ->
                    Hd = al_car(E),
                    Args = al_cdr(E),
                    case al_null(is_atom(Hd)) of
                        true ->
                            Nb = case ((is_list(Hd) andalso Hd =/= []) andalso
                                is_atom(al_car(Hd)) andalso
                                (al_str(al_car(Hd)) =:= "lambda")) of
                                true -> case (Best < 2) of
                                    true -> 2;
                                    false -> Best
                                end;
                                false -> case (Best < 1) of
                                    true -> 1;
                                    false -> Best
                                end
                            end,
                            xa_scan_pre_ho_loop(al_cons(al_cons(Hd, Lex), xa_nt_gref_push_pol(Args, Lex, Rem)), Nb, Refp);
                        false ->
                            Hn = xa_bi_name(al_str(Hd)),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_scan_pre_ho_loop(Rem, Best, Refp);
                                false -> case al_truthy(xa_rec_kw_put_p(Hn, Args)) of
                                    true -> 3;
                                    false -> case (Hn =:= "xa-try") of
                                        true -> case al_truthy(xa_scan_pre_has_typed_p(Args)) of
                                            true -> 3;
                                            false -> xa_scan_pre_ho_loop(Rem, Best, Refp)
                                        end;
                                        false -> case ((Hn =:= "funcall") orelse
                                            (Hn =:= "pfold") orelse
                                            (Hn =:= "pmap") orelse
                                            (Hn =:= "pmap-vec") orelse
                                            (Hn =:= "map-fold")) of
                                            true -> xa_scan_pre_ho_loop(
                                                xa_nt_gref_push_pol(Args, Lex, Rem),
                                                case (Best < 2) of
                                                    true -> 2;
                                                    false -> Best
                                                end,
                                                Refp
                                            );
                                            false -> case (not al_null(xa_sb_has_p(al_str(Hd), Lex))) of
                                                true -> xa_scan_pre_ho_loop(
                                                    xa_nt_gref_push_pol(Args, Lex, Rem),
                                                    case (Best < 2) of
                                                        true -> 2;
                                                        false -> Best
                                                    end,
                                                    Refp
                                                );
                                                false -> case (al_truthy(Refp) andalso ((Hn =:= "and") orelse (Hn =:= "or"))) of
                                                    true -> Sr = xa_scan_pre_ho_sc(Args, Lex, (Hn =:= "or"), Rem),
                                                    case al_truthy(al_car(Sr)) of
                                                        true -> 3;
                                                        false -> xa_scan_pre_ho_loop(al_cdr(Sr), Best, Refp)
                                                    end;
                                                    false -> case (al_truthy(Refp) andalso
                                                        (Hn =:= "if") andalso
                                                        (is_list(Args) andalso Args =/= []) andalso
                                                        al_pairp(al_cdr(Args)) andalso
                                                        (al_null(al_car(Args)) orelse ((al_car(Args) =:= true) andalso al_null(xa_sb_has_p("t", Lex))))) of
                                                        true -> HasEls = al_pairp(al_cdr(al_cdr(Args))),
                                                        Live = case al_null(al_car(Args)) of
                                                            true ->
                                                                case al_truthy(HasEls) of
                                                                    true -> al_nth(2, Args);
                                                                    false -> nil
                                                                end;
                                                            false -> al_nth(1, Args)
                                                        end,
                                                        Dead = case al_null(al_car(Args)) of
                                                            true -> al_nth(1, Args);
                                                            false -> case al_truthy(HasEls) of
                                                                true -> al_nth(2, Args);
                                                                false -> nil
                                                            end
                                                        end,
                                                        HasDead = case al_null(al_car(Args)) of
                                                            true -> true;
                                                            false -> HasEls
                                                        end,
                                                        Nb_1 = case ((HasEls =:= nil orelse HasEls =:= []) andalso (Best < 1)) of
                                                            true -> 1;
                                                            false -> Best
                                                        end,
                                                        case (al_truthy(HasDead) andalso al_truthy(xa_scan_pre_has_typed_p([Dead]))) of
                                                            true -> 3;
                                                            false ->
                                                                xa_scan_pre_ho_loop(
                                                                    case ((not al_null(al_car(Args))) orelse al_truthy(HasEls)) of
                                                                        true -> al_cons(al_cons(Live, Lex), Rem);
                                                                        false -> Rem
                                                                    end,
                                                                    Nb_1,
                                                                    Refp
                                                                )
                                                        end;
                                                        false -> case (Hn =:= "lambda") of
                                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                                true ->
                                                                    Lh = xa_parse_lambda_hdr(Args),
                                                                    case (al_truthy(xa_pure_typed_binder_p(al_nth(0, Lh))) orelse al_truthy(al_nth(2, Lh))) of
                                                                        true -> 3;
                                                                        false ->
                                                                            Nlex = xa_scan_pre_add_syms(al_nth(1, Lh), Lex),
                                                                            xa_scan_pre_ho_loop(
                                                                                xa_nt_gref_push_pol(al_nth(4, Lh), Nlex, Rem),
                                                                                case (Best < 1) of
                                                                                    true -> 1;
                                                                                    false -> Best
                                                                                end,
                                                                                Refp
                                                                            )
                                                                    end;
                                                                false ->
                                                                    xa_scan_pre_ho_loop(
                                                                        Rem,
                                                                        case (Best < 1) of
                                                                            true -> 1;
                                                                            false -> Best
                                                                        end,
                                                                        Refp
                                                                    )
                                                            end;
                                                            false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                                                true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                    true -> xa_scan_pre_ho_loop(Rem, Best, Refp);
                                                                    false -> xa_scan_pre_ho_let(al_car(Args), (Hn =:= "let*"), Lex, Lex, al_cdr(Args), Rem, Best, Refp)
                                                                end;
                                                                false -> case (Hn =:= "mv-let") of
                                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                        true -> xa_scan_pre_ho_loop(Rem, Best, Refp);
                                                                        false -> case al_truthy(xa_pure_typed_binder_p(al_car(Args))) of
                                                                            true -> 3;
                                                                            false -> Nlex_1 = xa_scan_pre_add_syms(al_car(Args), Lex),
                                                                            xa_scan_pre_ho_loop(
                                                                                al_cons(al_cons(al_nth(1, Args), Lex), xa_nt_gref_push_pol(al_cdr(al_cdr(Args)), Nlex_1, Rem)),
                                                                                Best,
                                                                                Refp
                                                                            )
                                                                        end
                                                                    end;
                                                                    false -> case (Hn =:= "case") of
                                                                        true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                            true -> xa_scan_pre_ho_loop(Rem, Best, Refp);
                                                                            false ->
                                                                                xa_scan_pre_ho_loop(
                                                                                    al_cons(al_cons(al_car(Args), Lex), xa_scan_pre_push_case(al_cdr(Args), Lex, Rem)),
                                                                                    Best,
                                                                                    Refp
                                                                                )
                                                                        end;
                                                                        false -> case (Hn =:= "cond") of
                                                                            true -> xa_scan_pre_ho_loop(xa_scan_pre_push_cond(Args, Lex, Rem), Best, Refp);
                                                                            false -> case ((Hn =:= "if") andalso
                                                                                (is_list(Args) andalso Args =/= []) andalso
                                                                                al_pairp(al_cdr(Args)) andalso
                                                                                al_null(al_cdr(al_cdr(Args)))) of
                                                                                true -> xa_scan_pre_ho_loop(
                                                                                    xa_nt_gref_push_pol(Args, Lex, Rem),
                                                                                    case (Best < 1) of
                                                                                        true -> 1;
                                                                                        false -> Best
                                                                                    end,
                                                                                    Refp
                                                                                );
                                                                                false -> case (Hn =:= "__xa_uniq") of
                                                                                    true -> case al_pairp(al_cdr(Args)) of
                                                                                        true -> xa_scan_pre_ho_loop(al_cons(al_cons(al_nth(1, Args), Lex), Rem), Best, Refp);
                                                                                        false -> xa_scan_pre_ho_loop(Rem, Best, Refp)
                                                                                    end;
                                                                                    false -> case (Hn =:= "__xa_setq") of
                                                                                        true -> case al_pairp(al_cdr(Args)) of
                                                                                            true -> xa_scan_pre_ho_loop(al_cons(al_cons(al_nth(1, Args), Lex), Rem), Best, Refp);
                                                                                            false -> xa_scan_pre_ho_loop(Rem, Best, Refp)
                                                                                        end;
                                                                                        false -> xa_scan_pre_ho_loop(xa_nt_gref_push_pol(Args, Lex, Rem), Best, Refp)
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

%% Adds bare or typed parameter names into an AVL lexical set for `xa-scan-pre-ho-loop`.
xa_scan_pre_add_syms(Ps, Lex) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Lex;
        false ->
            P = al_car(Ps),
            S = case (is_list(P) andalso P =/= []) of
                true -> al_car(P);
                false -> P
            end,
            xa_scan_pre_add_syms(
                al_cdr(Ps),
                case is_atom(S) of
                    true -> xa_avl_put(al_str(S), true, Lex);
                    false -> Lex
                end
            )
    end.

%% Pushes `case` clause bodies (skipping key datums) onto the higher-order pre-scan stack.
xa_scan_pre_push_case(Cls, Lex, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            xa_scan_pre_push_case(
                al_cdr(Cls),
                Lex,
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_nt_gref_push_pol(al_cdr(Cl), Lex, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes `cond` clause tests and bodies onto the higher-order pre-scan stack.
xa_scan_pre_push_cond(Cls, Lex, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            xa_scan_pre_push_cond(
                al_cdr(Cls),
                Lex,
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_nt_gref_push_pol(Cl, Lex, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes `let`/`let*` initializers and body onto the higher-order pre-scan stack with accurate local scoping.
xa_scan_pre_ho_let(Bnds, Isstar, Olex, Clex, Body, Stk, Best, Refp) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> xa_scan_pre_ho_loop(xa_nt_gref_push_pol(Body, Clex, Stk), Best, Refp);
        false ->
            B = al_car(Bnds),
            Vn = case (is_list(B) andalso B =/= []) of
                true -> xa_mac_bnd_var(B);
                false -> nil
            end,
            Nlex = case is_atom(Vn) of
                true -> xa_avl_put(al_str(Vn), true, Clex);
                false -> Clex
            end,
            Evallex = case al_truthy(Isstar) of
                true -> Clex;
                false -> Olex
            end,
            Nstk = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons(al_cons(al_nth(1, B), Evallex), Stk);
                false -> Stk
            end,
            xa_scan_pre_ho_let(al_cdr(Bnds), Isstar, Olex, Nlex, Body, Nstk, Best, Refp)
    end.

%% Pushes 3-element inline parameter refinement predicates `(name T pred)` under `lex` onto `stk`.
xa_scan_pre_push_param_preds(Ps, Lex, Stk) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false ->
            P = al_car(Ps),
            xa_scan_pre_push_param_preds(
                al_cdr(Ps),
                Lex,
                case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                    true -> al_cons(al_cons(al_nth(2, P), Lex), Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes an inline return refinement predicate `(T pred)` under `lex` + `result` onto `stk`.
xa_scan_pre_push_ret_pred(Hdr, Sig, St, Lex, Stk) ->
    case al_null(al_car(Sig)) of
        true -> Stk;
        false ->
            Tps = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> al_nth(2, xa_parse_fn_hdr(Hdr, "Function error"));
                false -> nil
            end,
            Tpset = case (Tps =:= nil orelse Tps =:= []) of
                true -> nil;
                false -> xa_str_list_to_avl(Tps, nil)
            end,
            Sp = xa_split_ret_refinement_tp(al_nth(1, Sig), St, true, Tpset),
            case al_null(al_cdr(Sp)) of
                true -> Stk;
                false -> al_cons(al_cons(al_cdr(Sp), xa_avl_put("result", true, Lex)), Stk)
            end
    end.

%% Classifies higher-order constructs inside a `defun`/`defun-local` body and (when `ccp` holds) its inline refinements.
xa_scan_pre_defun_ho_in(F, St, Ccp) ->
    case (not (al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(F)))))) of
        true -> 0;
        false ->
            Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
            Lex0 = xa_scan_pre_add_syms(al_nth(2, F), nil),
            B0 = xa_scan_pre_ho_loop(xa_nt_gref_push_pol(al_nth(4, Sig), Lex0, nil), 0, nil),
            case ((Ccp =:= nil orelse Ccp =:= []) orelse (B0 =:= 3)) of
                true -> B0;
                false ->
                    Rstk = xa_scan_pre_push_ret_pred(
                        al_nth(1, F),
                        Sig,
                        St,
                        Lex0,
                        xa_scan_pre_push_param_preds(al_nth(2, F), Lex0, nil)
                    ),
                    case (Rstk =:= nil orelse Rstk =:= []) of
                        true -> B0;
                        false -> xa_scan_pre_ho_loop(Rstk, B0, true)
                    end
            end
    end.

%% Classifies higher-order constructs inside a `defun`/`defun-local` body (`2` strong, `1` soft, `0` none).
xa_scan_pre_defun_ho(F) ->
    xa_scan_pre_defun_ho_in(F, nil, nil).

%% Records `" ?has_ho"` in the module's struct table so typed modules with lambdas/non-sym calls run `xa-gtyp-check-mod-lim`.
xa_scan_pre_mark_ho(Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case ((not (St =:= nil orelse St =:= [])) andalso
        (al_truthy(xa_sb_has_p(" ?has_gen", St)) orelse al_truthy(xa_sb_has_p(" ?has_ho", St)))) of
        true -> Mod;
        false -> xa_cmod_set_typtbl(Mod, [Ft, xa_sb_put(" ?has_ho", true, St)])
    end.

%% Records `" ?has_ho_strong"` (without setting `" ?has_gen"`) for modules using `funcall`, `pmap`, `pfold`, or local-var calls.
xa_scan_pre_mark_ho_strong(Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case ((not (St =:= nil orelse St =:= [])) andalso
        (al_truthy(xa_sb_has_p(" ?has_gen", St)) orelse al_truthy(xa_sb_has_p(" ?has_ho_strong", St)))) of
        true -> Mod;
        false -> xa_cmod_set_typtbl(Mod, [Ft, xa_sb_put(" ?has_ho_strong", true, St)])
    end.

%% Records `" ?has_gen"` and `" ?has_let_ann"` in `stypes` so typed `lambda`/`bind`/`mv-let` always run generic checking and stripping.
xa_scan_pre_mark_let_ann(Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    xa_cmod_set_typtbl(Mod, [Ft, xa_sb_put(" ?has_let_ann", true, xa_sb_put(" ?has_gen", true, St))]).

%% Records one key->val metadata flag in `mod`'s `stypes` table during pre-scanning.
xa_scan_pre_st_put(K, V, Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    xa_cmod_set_typtbl(Mod, [Ft, xa_sb_put(K, V, St)]).

%% Appends one entry onto a list-valued metadata key in `mod`'s `stypes` table.
xa_scan_pre_st_cons(K, Item, Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    Old = case (St =:= nil orelse St =:= []) of
        true -> nil;
        false -> xa_sb_get_val(K, St)
    end,
    xa_cmod_set_typtbl(Mod, [Ft, xa_sb_put(K, al_cons(Item, Old), St)]).

%% Counts the total compiler-generated `defun`s emitted after a `__xa_data_meta` (type predicate plus per-variant ctors/preds/accessors).
xa_data_genfn_count(Vmeta, Acc) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> Acc;
        false -> xa_data_genfn_count(al_cdr(Vmeta), (Acc + (2 + xa_list_len(al_nth(2, al_car(Vmeta))))))
    end.

%% Tail-recursive pre-pass registering `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta`, tracking stdlib/generated defs
%% under `--strict-types`, and setting `" ?has_gen"` / `" ?has_let_ann"` / `" ?has_ho"` / `" ?has_ho_strong"`.
xa_scan_pre_metas_loop(Forms, Mod, Instd, Genleft, StrictP) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Mod;
        false ->
            F0 = al_car(Forms),
            F = case ((is_list(F0) andalso F0 =/= []) andalso
                (al_car(F0) =:= '__xa_mod_top') andalso
                al_pairp(al_cdr(al_cdr(F0)))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_std_begin')) of
                true -> xa_scan_pre_metas_loop(al_cdr(Forms), Mod, true, 0, StrictP);
                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_std_end')) of
                    true -> xa_scan_pre_metas_loop(al_cdr(Forms), Mod, nil, 0, StrictP);
                    false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_type_meta')) of
                        true -> M1 = case (al_truthy(StrictP) andalso
                            (Instd =:= nil orelse Instd =:= []) andalso
                            al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(F)))))) of
                            true -> xa_scan_pre_st_cons(" ?user_taliases", al_cons(al_nth(1, F), al_nth(4, F)), Mod);
                            false -> Mod
                        end,
                        xa_scan_pre_metas_loop(al_cdr(Forms), M1, Instd, 0, StrictP);
                        false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_struct_meta')) of
                            true -> M1_1 = xa_scan_pre_struct_meta(F, Mod),
                            M2 = case (al_truthy(StrictP) andalso (Instd =:= nil orelse Instd =:= [])) of
                                true -> xa_scan_pre_st_cons(" ?user_types", al_nth(1, F), M1_1);
                                false -> M1_1
                            end,
                            Nf = case (al_pairp(al_cdr(al_cdr(F))) andalso is_number(al_nth(2, F))) of
                                true -> al_nth(2, F);
                                false -> 0
                            end,
                            xa_scan_pre_metas_loop(
                                al_cdr(Forms),
                                M2,
                                Instd,
                                case al_truthy(StrictP) of
                                    true -> (2 + (2 * Nf));
                                    false -> 0
                                end,
                                StrictP
                            );
                            false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_newtype_meta')) of
                                true -> M2_1 = case (al_truthy(StrictP) andalso (Instd =:= nil orelse Instd =:= [])) of
                                    true -> xa_scan_pre_st_cons(" ?user_types", al_nth(1, F), Mod);
                                    false -> Mod
                                end,
                                xa_scan_pre_metas_loop(
                                    al_cdr(Forms),
                                    M2_1,
                                    Instd,
                                    case al_truthy(StrictP) of
                                        true -> xa_nt_genfn_count(F, Mod);
                                        false -> 0
                                    end,
                                    StrictP
                                );
                                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_data_meta')) of
                                    true -> M1_2 = xa_scan_pre_data_meta(F, Mod),
                                    M2_2 = case (al_truthy(StrictP) andalso (Instd =:= nil orelse Instd =:= [])) of
                                        true -> xa_scan_pre_st_cons(" ?user_types", al_nth(1, F), M1_2);
                                        false -> M1_2
                                    end,
                                    Vm = case al_pairp(al_cdr(al_cdr(al_cdr(F)))) of
                                        true -> al_nth(3, F);
                                        false -> nil
                                    end,
                                    xa_scan_pre_metas_loop(
                                        al_cdr(Forms),
                                        M2_2,
                                        Instd,
                                        case al_truthy(StrictP) of
                                            true -> (1 + xa_data_genfn_count(Vm, 0));
                                            false -> 0
                                        end,
                                        StrictP
                                    );
                                    false -> case ((is_list(F) andalso F =/= []) andalso
                                        ((al_car(F) =:= defun) orelse (al_car(F) =:= 'defun-local'))) of
                                        true -> Fn0 = case al_pairp(al_cdr(F)) of
                                            true -> xa_def_hdr_name(al_nth(1, F));
                                            false -> nil
                                        end,
                                        Mod0a = case (al_truthy(StrictP) andalso al_truthy(Instd) andalso (not (Fn0 =:= nil orelse Fn0 =:= []))) of
                                            true -> xa_scan_pre_st_put((" ?std_fn:" ++ al_str(Fn0)), true, Mod);
                                            false -> case (al_truthy(StrictP) andalso
                                                (Instd =:= nil orelse Instd =:= []) andalso
                                                (Genleft =:= 0) andalso
                                                (not (Fn0 =:= nil orelse Fn0 =:= []))) of
                                                true -> xa_scan_pre_st_put((" ?std_fn:" ++ al_str(Fn0)), nil, Mod);
                                                false -> Mod
                                            end
                                        end,
                                        Mod0b = case (al_truthy(StrictP) andalso (Genleft > 0) andalso (not (Fn0 =:= nil orelse Fn0 =:= []))) of
                                            true -> xa_scan_pre_st_put((" ?genfn:" ++ al_str(Fn0)), true, Mod0a);
                                            false -> case (al_truthy(StrictP) andalso
                                                (Instd =:= nil orelse Instd =:= []) andalso
                                                (Genleft =:= 0) andalso
                                                (not (Fn0 =:= nil orelse Fn0 =:= []))) of
                                                true -> xa_scan_pre_st_put((" ?genfn:" ++ al_str(Fn0)), nil, Mod0a);
                                                false -> Mod0a
                                            end
                                        end,
                                        Ngl = case (Genleft > 0) of
                                            true -> (Genleft - 1);
                                            false -> 0
                                        end,
                                        Mod1 = case ((Instd =:= nil orelse Instd =:= []) andalso
                                            (not (Fn0 =:= nil orelse Fn0 =:= [])) andalso
                                            al_truthy(xa_pub_std_name_p(al_str(Fn0)))) of
                                            true -> xa_scan_pre_mark_user_std(al_str(Fn0), Mod0b);
                                            false -> Mod0b
                                        end,
                                        Tt = xa_cmod_typtbl(Mod1),
                                        St = case (Tt =:= nil orelse Tt =:= []) of
                                            true -> nil;
                                            false -> al_car(al_cdr(Tt))
                                        end,
                                        Hasg = case (not (St =:= nil orelse St =:= [])) of
                                            true ->
                                                xa_sb_has_p(" ?has_gen", St);
                                            false -> nil
                                        end,
                                        Hasla = case (not (St =:= nil orelse St =:= [])) of
                                            true ->
                                                xa_sb_has_p(" ?has_let_ann", St);
                                            false -> nil
                                        end,
                                        case (al_truthy(Hasg) andalso al_truthy(Hasla)) of
                                            true -> xa_scan_pre_metas_loop(al_cdr(Forms), Mod1, Instd, Ngl, StrictP);
                                            false -> case ((Hasg =:= nil orelse Hasg =:= []) andalso al_truthy(xa_scan_pre_defun_has_param_p(F, St))) of
                                                true -> Mod2 = xa_scan_pre_mark_gen(Mod1),
                                                Mod3 = case ((Instd =:= nil orelse Instd =:= []) andalso
                                                    (Hasla =:= nil orelse Hasla =:= []) andalso
                                                    (xa_scan_pre_defun_ho_in(F, St, xa_cmod_contracts_p(Mod1)) =:= 3)) of
                                                    true -> xa_scan_pre_mark_let_ann(Mod2);
                                                    false -> Mod2
                                                end,
                                                xa_scan_pre_metas_loop(al_cdr(Forms), Mod3, Instd, Ngl, StrictP);
                                                false -> case (Instd =:= nil orelse Instd =:= []) of
                                                    true -> Hk = xa_scan_pre_defun_ho_in(F, St, xa_cmod_contracts_p(Mod1)),
                                                    case (Hk =:= 3) of
                                                        true -> xa_scan_pre_metas_loop(al_cdr(Forms), xa_scan_pre_mark_let_ann(Mod1), Instd, Ngl, StrictP);
                                                        false -> case al_truthy(Hasg) of
                                                            true -> xa_scan_pre_metas_loop(al_cdr(Forms), Mod1, Instd, Ngl, StrictP);
                                                            false -> case (Hk =:= 2) of
                                                                true -> xa_scan_pre_metas_loop(al_cdr(Forms), xa_scan_pre_mark_ho_strong(Mod1), Instd, Ngl, StrictP);
                                                                false -> case (Hk =:= 1) of
                                                                    true -> xa_scan_pre_metas_loop(al_cdr(Forms), xa_scan_pre_mark_ho(Mod1), Instd, Ngl, StrictP);
                                                                    false -> xa_scan_pre_metas_loop(al_cdr(Forms), Mod1, Instd, Ngl, StrictP)
                                                                end
                                                            end
                                                        end
                                                    end;
                                                    false -> xa_scan_pre_metas_loop(al_cdr(Forms), Mod1, Instd, Ngl, StrictP)
                                                end
                                            end
                                        end;
                                        false -> Tt_1 = xa_cmod_typtbl(Mod),
                                        St_1 = case (Tt_1 =:= nil orelse Tt_1 =:= []) of
                                            true -> nil;
                                            false -> al_car(al_cdr(Tt_1))
                                        end,
                                        Hasg_1 = case (not (St_1 =:= nil orelse St_1 =:= [])) of
                                            true ->
                                                xa_sb_has_p(" ?has_gen", St_1);
                                            false -> nil
                                        end,
                                        Hasla_1 = case (not (St_1 =:= nil orelse St_1 =:= [])) of
                                            true ->
                                                xa_sb_has_p(" ?has_let_ann", St_1);
                                            false -> nil
                                        end,
                                        case ((Instd =:= nil orelse Instd =:= []) andalso
                                            ((Hasg_1 =:= nil orelse Hasg_1 =:= []) orelse (Hasla_1 =:= nil orelse Hasla_1 =:= []))) of
                                            true ->
                                                Hk_1 = xa_scan_pre_ho_loop([[F]], 0, nil),
                                                case (Hk_1 =:= 3) of
                                                    true -> xa_scan_pre_metas_loop(al_cdr(Forms), xa_scan_pre_mark_let_ann(Mod), Instd, 0, StrictP);
                                                    false -> case al_truthy(Hasg_1) of
                                                        true -> xa_scan_pre_metas_loop(al_cdr(Forms), Mod, Instd, 0, StrictP);
                                                        false -> case (Hk_1 =:= 2) of
                                                            true -> xa_scan_pre_metas_loop(al_cdr(Forms), xa_scan_pre_mark_ho_strong(Mod), Instd, 0, StrictP);
                                                            false -> case (Hk_1 =:= 1) of
                                                                true -> xa_scan_pre_metas_loop(al_cdr(Forms), xa_scan_pre_mark_ho(Mod), Instd, 0, StrictP);
                                                                false -> xa_scan_pre_metas_loop(al_cdr(Forms), Mod, Instd, 0, StrictP)
                                                            end
                                                        end
                                                    end
                                                end;
                                            false -> xa_scan_pre_metas_loop(al_cdr(Forms), Mod, Instd, 0, StrictP)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Pre-pass populating struct/data metas, user-shadowed stdlib names, and `" ?has_gen"` before scanning signatures; the
%% defmacro expander's scratch sandbox compile (`xa-macro-scratch-caps`) drops the host's `--strict-types`.
xa_scan_pre_metas(Forms, Mod00) ->
    _Chk = xa_check_strict_notc_conflict(Mod00),
    Cspec = xa_cmod_caps(Mod00),
    Mod = case (al_truthy(xa_cmod_strict_types_p(Mod00)) andalso
        al_truthy(xa_cmod_sandbox_p(Mod00)) andalso
        (is_list(Cspec) andalso Cspec =/= []) andalso
        (al_car(Cspec) =:= 'xa-macro-scratch')) of
        true -> xa_cmod_set_cflags(Mod00, xa_cflags_drop_strict(xa_cmod_cflags(Mod00)));
        false -> Mod00
    end,
    StrictP = xa_cmod_strict_types_p(Mod),
    Mod0 = case al_truthy(StrictP) of
        true -> xa_scan_pre_mark_gen(Mod);
        false -> Mod
    end,
    xa_scan_pre_metas_loop(Forms, xa_nt_scan_seed(Forms, Mod0), nil, 0, StrictP).

%% Returns `cflags` with slot 8 (`strict-tc`) cleared, preserving slots 0..7 and slots 9..11 (`mt-opts`, `acr-preempt`, fp-contract key).
xa_cflags_drop_strict(Cf) ->
    Mt = xa_nth_safe(9, Cf),
    Acr = xa_nth_safe(10, Cf),
    xa_cflags_keep11(
        case (not (Acr =:= nil orelse Acr =:= [])) of
            true -> [
                xa_nth_safe(0, Cf),
                xa_nth_safe(1, Cf),
                xa_nth_safe(2, Cf),
                xa_nth_safe(3, Cf),
                xa_nth_safe(4, Cf),
                xa_nth_safe(5, Cf),
                xa_nth_safe(6, Cf),
                xa_nth_safe(7, Cf),
                nil,
                Mt,
                Acr
            ];
            false -> case (not (Mt =:= nil orelse Mt =:= [])) of
                true -> [
                    xa_nth_safe(0, Cf),
                    xa_nth_safe(1, Cf),
                    xa_nth_safe(2, Cf),
                    xa_nth_safe(3, Cf),
                    xa_nth_safe(4, Cf),
                    xa_nth_safe(5, Cf),
                    xa_nth_safe(6, Cf),
                    xa_nth_safe(7, Cf),
                    nil,
                    Mt
                ];
                false -> [
                    xa_nth_safe(0, Cf),
                    xa_nth_safe(1, Cf),
                    xa_nth_safe(2, Cf),
                    xa_nth_safe(3, Cf),
                    xa_nth_safe(4, Cf),
                    xa_nth_safe(5, Cf),
                    xa_nth_safe(6, Cf),
                    xa_nth_safe(7, Cf)
                ]
            end
        end,
        Cf
    ).

%% Full compiler scan entry point running pure/module/seeded-macro expansion before collecting functions and metadata.
xa_scan_top_loop_if(Forms, Mod, Ifm) ->
    _Pchk = xa_check_pure_syntax(Forms),
    _Nchk = xa_mod_chk_nested_modimp(Forms),
    Mforms = case al_truthy(xa_mod_has_forms_p(Forms)) of
        true -> xa_expand_modules_if(Forms, Ifm);
        false -> Forms
    end,
    Xforms = xa_expand_macros_seeded(Mforms, Ifm),
    xa_scan_top_raw(Xforms, xa_scan_pre_metas(Xforms, Mod)).

%% Whole-program compiler scan entry point expanding modules/macros and building the `xa-cmod` symbol/function tables.
xa_scan_top_loop(Forms, Mod) ->
    xa_scan_top_loop_if(Forms, Mod, nil).

%% Fast entry when FORMS is already the exact output of xa-prep-forms-opts /
%% xa-prep-forms-with (pure-syntax, nested-modimp,
%% module expansion, and macro expansion have already run).
xa_scan_top_loop_pre(Forms, Mod) ->
    xa_scan_top_raw(Forms, xa_scan_pre_metas(Forms, Mod)).

%% Walks already-expanded top-level forms to register functions, exports, FFI declarations, and top-level expressions in `xa-cmod`.
xa_scan_top_raw(Forms, Mod) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            V = al_cdr(al_cdr(al_cdr(Mod))),
            Ffi0 = xa_cmod_ffi(Mod),
            Mod0 = xa_cmod_with_v(
                Mod,
                al_put(al_put(al_put(V, 1, lists:reverse(al_at(V, 1))), 4, lists:reverse(al_at(V, 4))), 16, lists:reverse(al_at(V, 16)))
            ),
            Mod1 = case (is_list(Ffi0) andalso Ffi0 =/= []) of
                true -> xa_cmod_set_ffi(Mod0, al_cons(lists:reverse(al_car(Ffi0)), lists:reverse(al_cdr(Ffi0))));
                false -> Mod0
            end,
            xa_scan_finish_pending_contracts(Mod1);
        false ->
            Rw = xa_scan_cb_rewrite_top(al_car(Forms)),
            case (not al_null(al_cdr(Rw))) of
                true -> xa_scan_top_raw(al_cons(al_car(Rw), al_cdr(Forms)), xa_scan_cb_note(al_cdr(Rw), Mod));
                false ->
                    F = al_car(Forms),
                    Rem = al_cdr(Forms),
                    case ((is_list(F) andalso F =/= []) andalso
                        ((al_car(F) =:= '__xa_struct_meta') orelse
                            (al_car(F) =:= '__xa_type_meta') orelse
                            (al_car(F) =:= '__xa_mod_priv_meta') orelse
                            (al_car(F) =:= '__xa_std_begin') orelse
                            (al_car(F) =:= '__xa_std_end') orelse
                            (al_car(F) =:= '__xa_newtype_meta'))) of
                        true -> xa_scan_top_raw(Rem, Mod);
                        false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_data_meta')) of
                            true -> xa_scan_top_raw(Rem, Mod);
                            false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= '__xa_mod_top')) of
                                true -> xa_scan_top_raw(al_cons(al_nth(2, F), Rem), Mod);
                                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= defun)) of
                                    true -> xa_scan_defun(F, nil, Rem, Mod);
                                    false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= 'defun-local')) of
                                        true -> xa_scan_defun(F, true, Rem, Mod);
                                        false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= export)) of
                                            true -> xa_scan_export(al_cdr(F), Rem, Mod);
                                            false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= 'extern-c')) of
                                                true -> xa_scan_extern_c(F, Rem, Mod);
                                                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= 'export-c')) of
                                                    true -> xa_scan_export_c(F, Rem, Mod);
                                                    false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= defvar)) of
                                                        true -> xa_scan_defvar(F, Rem, Mod);
                                                        false -> F1 = xa_ref_lower_asserts(F, xa_cmod_contracts_p(Mod)),
                                                        V_1 = al_cdr(al_cdr(al_cdr(Mod))),
                                                        Mod2 = xa_cmod_with_v(Mod, al_put(V_1, 4, al_cons(F1, al_at(V_1, 4)))),
                                                        xa_scan_top_raw(Rem, Mod2)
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

%% Zero-allocation spine-walking step for `xa-scan-has-ffi-cb-p`, pushing only nested compound subforms.
xa_scan_ffi_cb_spine(E, Stk) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            A = al_car(E),
            xa_scan_ffi_cb_spine(
                al_cdr(E),
                case (is_list(A) andalso A =/= []) of
                    true -> al_cons(A, Stk);
                    false -> Stk
                end
            );
        false -> xa_scan_has_ffi_cb_p(Stk)
    end.

%% Fast explicit-stack predicate testing whether any raw `(ffi-callback ...)` form occurs outside quoted data.
xa_scan_has_ffi_cb_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_scan_has_ffi_cb_p(Rem);
                false ->
                    Hd = al_car(E),
                    case is_atom(Hd) of
                        true -> case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                            true -> xa_scan_has_ffi_cb_p(Rem);
                            false -> case (Hd =:= 'ffi-callback') of
                                true -> true;
                                false -> S = al_str(Hd),
                                N = al_len(S),
                                case ((N > 0) andalso al_truthy(xa_str_has_upper_p(S, 0, N))) of
                                    true ->
                                        Low = string:lowercase(S),
                                        case ((Low =:= "quote") orelse (Low =:= "__xa_vec_lit")) of
                                            true -> xa_scan_has_ffi_cb_p(Rem);
                                            false -> case (Low =:= "ffi-callback") of
                                                true -> true;
                                                false -> xa_scan_ffi_cb_spine(al_cdr(E), Rem)
                                            end
                                        end;
                                    false -> xa_scan_ffi_cb_spine(al_cdr(E), Rem)
                                end
                            end
                        end;
                        false -> case (is_list(Hd) andalso Hd =/= []) of
                            true -> xa_scan_ffi_cb_spine(al_cdr(E), al_cons(Hd, Rem));
                            false -> xa_scan_ffi_cb_spine(al_cdr(E), Rem)
                        end
                    end
            end
    end.

%% Rewrites raw `(ffi-callback ...)` forms in the code of top-level form `f` into opaque `__xa_ffi_cb` forms,
%% returning `(new-form . callback-target-names)` (names nil when nothing was rewritten).
xa_scan_cb_rewrite_top(F) ->
    case al_null((is_list(F) andalso F =/= [])) of
        true -> [F];
        false -> case (((al_car(F) =:= defun) orelse (al_car(F) =:= 'defun-local')) andalso
            al_pairp(al_cdr(F)) andalso
            al_pairp(al_cdr(al_cdr(F)))) of
            true -> Bd = al_cdr(al_cdr(al_cdr(F))),
            case al_null(xa_scan_has_ffi_cb_p(Bd)) of
                true -> [F];
                false ->
                    R = xa_ffi_cb_rewrite_body(Bd),
                    case al_null(al_cdr(R)) of
                        true -> [F];
                        false -> al_cons([al_car(F) | [al_nth(1, F) | al_cons(al_nth(2, F), al_car(R))]], al_cdr(R))
                    end
            end;
            false -> case ((al_car(F) =:= 'extern-c') orelse
                (al_car(F) =:= 'export-c') orelse
                (al_car(F) =:= export) orelse
                (al_car(F) =:= '__xa_struct_meta') orelse
                (al_car(F) =:= '__xa_type_meta') orelse
                (al_car(F) =:= '__xa_data_meta') orelse
                (al_car(F) =:= '__xa_newtype_meta') orelse
                (al_car(F) =:= '__xa_mod_priv_meta') orelse
                (al_car(F) =:= '__xa_std_begin') orelse
                (al_car(F) =:= '__xa_std_end')) of
                true -> [F];
                false -> case (al_car(F) =:= '__xa_mod_top') of
                    true -> [F];
                    false -> case al_null(xa_scan_has_ffi_cb_p([F])) of
                        true -> [F];
                        false ->
                            R_1 = xa_ffi_cb_rewrite_body([F]),
                            case al_null(al_cdr(R_1)) of
                                true -> [F];
                                false -> al_cons(al_car(al_car(R_1)), al_cdr(R_1))
                            end
                    end
                end
            end
        end
    end.

%% Records callback target functions as export roots (kept by tree shaking, excluded from closed-world rewrites)
%% and sets the `" ?ffi_cb_used"` marker in `stypes` so callback collection can skip callback-free modules.
xa_scan_cb_note(Afns, Mod) ->
    V = al_cdr(al_cdr(al_cdr(Mod))),
    Mod1 = xa_cmod_with_v(Mod, al_put(V, 16, xa_rev_prepend(Afns, al_at(V, 16)))),
    Tt = xa_cmod_typtbl(Mod1),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    xa_cmod_set_typtbl(Mod1, [Ft, xa_sb_put(" ?ffi_cb_used", true, St)]).

%% Maps FFI parameter descriptors `((name . ffi-ty) ...)` into normalized gradual parameter types for `ftypes`.
xa_scan_ffi_param_norms(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_scan_ffi_param_norms(al_cdr(Ps), al_cons(xa_ffi_type_to_alien_norm(al_cdr(al_car(Ps))), Acc))
    end.

%% Parses and registers a top-level `(extern-c ...)` declaration in `xa-cmod`'s FFI list, `ftypes`, and `stypes`.
xa_scan_extern_c(F, Rem, Mod) ->
    Decl = xa_ffi_parse_extern(F),
    Anm = xa_ffi_ext_alien_name(Decl),
    Ps = xa_ffi_ext_params(Decl),
    Rty = xa_ffi_ext_ret(Decl),
    Ffi0 = xa_cmod_ffi(Mod),
    Exts0 = case (is_list(Ffi0) andalso Ffi0 =/= []) of
        true -> al_car(Ffi0);
        false -> nil
    end,
    Exps0 = case (is_list(Ffi0) andalso Ffi0 =/= []) of
        true -> al_cdr(Ffi0);
        false -> nil
    end,
    Mod1 = xa_cmod_set_ffi(Mod, al_cons(al_cons(Decl, Exts0), Exps0)),
    Pnorms = xa_scan_ffi_param_norms(Ps, nil),
    Rnorm = xa_ffi_type_to_alien_norm(Rty),
    Mod2 = xa_scan_record_fntype(Anm, Pnorms, Rnorm, true, Mod1),
    Tt = xa_cmod_typtbl(Mod2),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    _Th1 = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    _Th2 = xa_sb_put(" ?has_extern_c", true, _Th1),
    _Th3 = xa_sb_put((" ?extern_c:" ++ Anm), true, _Th2),
    _Th4 = [Ft, _Th3],
    _Th5 = xa_cmod_set_typtbl(Mod2, _Th4),
    xa_scan_top_raw(Rem, _Th5).

%% Parses and registers a top-level `(export-c ...)` declaration in `xa-cmod`'s FFI list and export roots.
xa_scan_export_c(F, Rem, Mod) ->
    Decl = xa_ffi_parse_export(F),
    Afn = xa_ffi_exp_alien_fn(Decl),
    Ffi0 = xa_cmod_ffi(Mod),
    Exts0 = case (is_list(Ffi0) andalso Ffi0 =/= []) of
        true -> al_car(Ffi0);
        false -> nil
    end,
    Exps0 = case (is_list(Ffi0) andalso Ffi0 =/= []) of
        true -> al_cdr(Ffi0);
        false -> nil
    end,
    Mod1 = xa_cmod_set_ffi(Mod, [Exts0 | al_cons(Decl, Exps0)]),
    V = al_cdr(al_cdr(al_cdr(Mod1))),
    Mod2 = xa_cmod_with_v(Mod1, al_put(V, 16, al_cons(Afn, al_at(V, 16)))),
    xa_scan_top_raw(Rem, Mod2).

%% Maps each ADT variant's integer discriminant tag under `"datatag:<tag>"` in `stypes` for type inference.
xa_scan_data_put_tags(Vmeta, Tkey, St) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> St;
        false ->
            Tagk = al_nth(1, al_car(Vmeta)),
            xa_scan_data_put_tags(al_cdr(Vmeta), Tkey, xa_sb_put(("datatag:" ++ al_str(Tagk)), Tkey, St))
    end.

%% Appends symbols from an `(export ...)` form into `xa-cmod`'s export list (slot 16).
xa_scan_export(Syms, Rem, Mod) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> xa_scan_top_raw(Rem, Mod);
        false ->
            Sname = al_str(al_car(Syms)),
            V = al_cdr(al_cdr(al_cdr(Mod))),
            Mod2 = xa_cmod_with_v(Mod, al_put(V, 16, al_cons(Sname, al_at(V, 16)))),
            xa_scan_export(al_cdr(Syms), Rem, Mod2)
    end.

%% Parses bare, typed `(x T)`, and refined `(x T pred)` `defun` parameters under an optional function `tpset`
%% into names, normalized types, preds, and raw types.
xa_parse_typed_params_tp(Ps, Stypes, Tpset, Nacc, Tacc, Reqacc, Rawacc, Hastyp) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [lists:reverse(Nacc), lists:reverse(Tacc), Hastyp, lists:reverse(Reqacc), lists:reverse(Rawacc)];
        false ->
            P = al_car(Ps),
            case (is_list(P) andalso P =/= []) of
                true -> case (al_null(xa_asm_proper_list_p(P)) orelse
                    al_null(is_atom(al_car(P))) orelse
                    al_null(al_pairp(al_cdr(P)))) of
                    true -> error("Invalid parameter specification");
                    false ->
                        Nm = al_car(P),
                        Rawt = al_nth(1, P),
                        _Vchk = xa_chk_not_values_type(Rawt),
                        Tp = xa_norm_type_val_in(Rawt, Stypes, true, Tpset, true),
                        Tl2 = al_cdr(al_cdr(P)),
                        case (Tl2 =:= nil orelse Tl2 =:= []) of
                            true -> xa_parse_typed_params_tp(
                                al_cdr(Ps),
                                Stypes,
                                Tpset,
                                al_cons(Nm, Nacc),
                                al_cons(Tp, Tacc),
                                Reqacc,
                                al_cons(Rawt, Rawacc),
                                case Hastyp of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Tp =:= 0)) end
                            );
                            false -> case ((is_list(Tl2) andalso Tl2 =/= []) andalso al_null(al_cdr(Tl2))) of
                                true -> xa_parse_typed_params_tp(
                                    al_cdr(Ps),
                                    Stypes,
                                    Tpset,
                                    al_cons(Nm, Nacc),
                                    al_cons(Tp, Tacc),
                                    al_cons(al_car(Tl2), Reqacc),
                                    al_cons(Rawt, Rawacc),
                                    case Hastyp of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> (not (Tp =:= 0)) end
                                );
                                false -> error("Invalid parameter specification")
                            end
                        end
                end;
                false -> case al_truthy(xa_rest_marker_p(P)) of
                    true -> _Rok = xa_chk_rest_tail_type(al_cdr(Ps)),
                    xa_parse_typed_params_tp(al_cdr(Ps), Stypes, Tpset, Nacc, Tacc, Reqacc, Rawacc, Hastyp);
                    false -> xa_parse_typed_params_tp(
                        al_cdr(Ps),
                        Stypes,
                        Tpset,
                        al_cons(P, Nacc),
                        al_cons(0, Tacc),
                        Reqacc,
                        al_cons(nil, Rawacc),
                        Hastyp
                    )
                end
            end
    end.

%% Stores or clears a function's normalized `(param-types . ret-type)` signature in `xa-cmod`'s gradual type table.
xa_scan_record_fntype(Fname, Ptypes, Rtype, Hastyp, Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case (al_truthy(Hastyp) orelse (not (Rtype =:= 0))) of
        true -> xa_cmod_set_typtbl(Mod, [xa_sb_put(Fname, al_cons(Ptypes, Rtype), Ft), St]);
        false -> case ((not (Ft =:= nil orelse Ft =:= [])) andalso (not al_null(xa_sb_get(Fname, Ft)))) of
            true -> xa_cmod_set_typtbl(Mod, [xa_sb_put(Fname, al_cons(Ptypes, 0), Ft), St]);
            false -> Mod
        end
    end.

%% Records the 0-based `&rest` marker position of a variadic function under `" ?rest:<name>"` and marks
%% `" ?has_gen"` so its raw signature is kept and the precise checker drives its call sites, plus
%% `" ?has_rest"` so `xa-rest-any-p` lets every later `&rest` lookup run. A later non-variadic
%% redefinition of the same name clears the entry instead of leaving the stale one behind, so the
%% redefinition's call sites stop packing a rest list the new parameter list has no slot for.
xa_scan_record_rest(Fname, Rawps, Mod) ->
    Ridx = xa_rest_marker_idx(Rawps, 0),
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case (Ridx >= 0) of
        true -> _Th1 = St,
        _Th2 = xa_sb_put((" ?rest:" ++ Fname), Ridx, _Th1),
        _Th3 = xa_sb_put(" ?has_gen", true, _Th2),
        _Th4 = xa_sb_put(" ?has_rest", true, _Th3),
        _Th5 = [Ft, _Th4],
        xa_cmod_set_typtbl(Mod, _Th5);
        false -> case (al_truthy(xa_rest_any_p(St)) andalso al_truthy(xa_sb_has_p((" ?rest:" ++ Fname), St))) of
            true -> xa_cmod_set_typtbl(Mod, [Ft, maps:remove((" ?rest:" ++ Fname), St)]);
            false -> Mod
        end
    end.

%% True when a module's struct table may hold a `" ?rest:<name>"` entry: the scanner recorded a variadic
%% definition (`" ?has_rest"`) or an imported variadic sibling was registered (`" ?rest_ext"`). Without either,
%% the `&rest` lookups are skipped, so a module without `&rest` builds no `" ?rest:"` key strings at all.
xa_rest_any_p(St) ->
    case xa_sb_has_p(" ?has_rest", St) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_sb_has_p(" ?rest_ext", St)
    end.

%% Records un-erased raw parameter/return types under `" ?gfn:<name>"` when the module defines generic structs, ADTs, or functions.
xa_scan_record_raw_fntype(Fname, Rawptypes, Rawrtype, Hasret, Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case ((St =:= nil orelse St =:= []) orelse al_null(xa_sb_get(" ?has_gen", St))) of
        true -> Mod;
        false ->
            Nst = xa_sb_put(
                (" ?gfn:" ++ Fname),
                al_cons(Rawptypes, case al_truthy(Hasret) of
                    true -> Rawrtype;
                    false -> nil
                end),
                St
            ),
            xa_cmod_set_typtbl(Mod, [Ft, Nst])
    end.

%% Records explicit function-level type parameters under `" ?gfntp:<name>"` and marks `" ?has_gen"` in `stypes`.
xa_scan_record_fntparams(Fname, Fntparams, Mod) ->
    case (Fntparams =:= nil orelse Fntparams =:= []) of
        true -> Mod;
        false ->
            Tt = xa_cmod_typtbl(Mod),
            Ft = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(Tt)
            end,
            _Th1 = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            _Th2 = xa_sb_put((" ?gfntp:" ++ Fname), Fntparams, _Th1),
            _Th3 = xa_sb_put(" ?has_gen", true, _Th2),
            _Th4 = [Ft, _Th3],
            xa_cmod_set_typtbl(Mod, _Th4)
    end.

%% Extracts per-parameter uniqueness slots from a `defun` parameter list for affine ownership checking: a base string
%% for `!T`, `(bor . base)` for a `&T` borrow (Wave-T18), else nil.
xa_parse_param_uniques(Ps, Uacc, Hasu) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Uacc), Hasu);
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true ->
                    Rawt = al_nth(1, P),
                    Slot = xa_bor_param_slot(Rawt),
                    xa_parse_param_uniques(
                        al_cdr(Ps),
                        al_cons(Slot, Uacc),
                        case Hasu of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (not (Slot =:= nil orelse Slot =:= []))
                        end
                    );
                false -> xa_parse_param_uniques(al_cdr(Ps), al_cons(nil, Uacc), Hasu)
            end
    end.

%% Records a function's uniqueness signature in `utbl` (marking `?has_uniq` when used) and its capability
%% spec in `fncaps`.
xa_scan_record_fnmeta(Fname, Paramu, Runiq, Cspec, Mod) ->
    Haspu = al_car(Paramu),
    Hasu = case Haspu of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not (Runiq =:= nil orelse Runiq =:= []))
    end,
    Uval = case al_truthy(Hasu) of
        true -> al_cons(al_cdr(Paramu), Runiq);
        false -> nil
    end,
    Ut0 = xa_sb_put(Fname, Uval, xa_cmod_utbl(Mod)),
    Low = string:lowercase(Fname),
    Ut1 = case (Low =:= Fname) of
        true -> Ut0;
        false -> xa_sb_put(Low, Uval, Ut0)
    end,
    Ut2 = case al_truthy(xa_sb_has_p(" ?saw_fnmeta", Ut1)) of
        true -> Ut1;
        false -> xa_sb_put(" ?saw_fnmeta", true, Ut1)
    end,
    Ut3 = case (al_truthy(Hasu) andalso al_null(xa_sb_has_p(" ?has_uniq", Ut2))) of
        true -> xa_sb_put(" ?has_uniq", true, Ut2);
        false -> Ut2
    end,
    Ut4 = case al_truthy(Haspu) of
        true -> xa_sb_put(" ?uq_pfns", al_cons(Fname, xa_sb_get_val(" ?uq_pfns", Ut3)), Ut3);
        false -> Ut3
    end,
    Mod1 = xa_cmod_set_utbl(Mod, Ut4),
    xa_cmod_set_fncaps(Mod1, xa_sb_put(Fname, Cspec, xa_cmod_fncaps(Mod1))).

%% The inferred type describes the primary value independently of its arity.
%% Returns the declared multi-value return count for a function from `cflags` slot 5, or nil if single/undeclared.
xa_cmod_declared_retcnt(Fname, Mod) ->
    xa_sb_get_val(Fname, xa_nth_safe(5, xa_cmod_cflags(Mod))).

%% Explicit-stack validator checking that every `(fn (A ...) R eff)` and effect-list type argument inside `stk`
%% only references effect variables declared in `effset`.
xa_validate_fn_type_effs(Stk, Effset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(X) andalso X =/= []) andalso
                al_truthy(xa_asm_proper_list_p(X)) andalso
                is_atom(al_car(X))) of
                true ->
                    Hs = string:lowercase(al_str(al_car(X))),
                    Args = al_cdr(X),
                    case ((Hs =:= "fn") andalso
                        (xa_list_len(Args) =:= 3) andalso
                        al_truthy(xa_asm_proper_list_p(al_car(Args)))) of
                        true -> _Eok = xa_parse_fn_type_eff(al_nth(2, Args), Effset, true),
                        xa_validate_fn_type_effs(xa_rev_prepend(al_car(Args), al_cons(al_nth(1, Args), Rem)), Effset);
                        false -> case ((Hs =:= "fn") andalso
                            (xa_list_len(Args) =:= 2) andalso
                            al_truthy(xa_asm_proper_list_p(al_car(Args)))) of
                            true -> xa_validate_fn_type_effs(xa_rev_prepend(al_car(Args), al_cons(al_nth(1, Args), Rem)), Effset);
                            false -> case al_truthy(xa_eff_list_targ_p(X)) of
                                true -> _Eok_1 = xa_parse_fn_type_eff(X, Effset, true),
                                xa_validate_fn_type_effs(Rem, Effset);
                                false -> xa_validate_fn_type_effs(xa_rev_prepend(Args, Rem), Effset)
                            end
                        end
                    end;
                false ->
                    Ev = xa_eff_token_name(X),
                    case (is_list(Ev) andalso
                        ((Effset =:= nil orelse Effset =:= []) orelse al_null(xa_sb_has_p(Ev, Effset)))) of
                        true -> error(("Capability error: undeclared effect variable !" ++ Ev));
                        false -> xa_validate_fn_type_effs(Rem, Effset)
                    end
            end
    end.

%% Validates that a `struct`/`data`/`type` body only mentions effect variables its header declares,
%% rejecting a stray `!e` in a field, variant, or alias type with the same error a `def` signature raises.
xa_validate_tdecl_effs(Rawts, Effparams) ->
    xa_validate_fn_type_effs(
        Rawts,
        case (Effparams =:= nil orelse Effparams =:= []) of
            true -> nil;
            false -> xa_str_list_to_avl(Effparams, nil)
        end
    ).

%% Records function-level effect parameters (` ?gfneff:`) and declared effect-var caps (` ?fneffdecl:`) in `stypes`.
xa_scan_record_fneff(Fname, Fneffparams, Fneffdecl, Mod) ->
    case ((Fneffparams =:= nil orelse Fneffparams =:= []) andalso
        (Fneffdecl =:= nil orelse Fneffdecl =:= [])) of
        true -> Mod;
        false ->
            Tt = xa_cmod_typtbl(Mod),
            Ft = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(Tt)
            end,
            St0 = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            St1 = case (Fneffparams =:= nil orelse Fneffparams =:= []) of
                true -> St0;
                false -> xa_sb_put(" ?has_gen", true, xa_sb_put((" ?gfneff:" ++ Fname), Fneffparams, St0))
            end,
            St2 = case (Fneffdecl =:= nil orelse Fneffdecl =:= []) of
                true -> St1;
                false -> xa_sb_put(" ?has_fneffdecl", true, xa_sb_put((" ?fneffdecl:" ++ Fname), Fneffdecl, St1))
            end,
            xa_cmod_set_typtbl(Mod, [Ft, St2])
    end.

%% Records raw parameter and return type annotations under `" ?ffi_raw:<name>"` in `stypes` for exact `export-c` checking.
xa_scan_record_ffi_raw_fntype(Fname, Rawptypes, Rawrtype, Hasret, Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    _Th1 = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    _Th2 = xa_sb_put(
        (" ?ffi_raw:" ++ Fname),
        al_cons(Rawptypes, case al_truthy(Hasret) of
            true -> Rawrtype;
            false -> nil
        end),
        _Th1
    ),
    _Th3 = [Ft, _Th2],
    xa_cmod_set_typtbl(Mod, _Th3).

%% Records a function's declared `values` return arity in `cflags` slot 5 while preserving slots 6..9 (`no-tc`, `pend`, `strict-tc`, `mt-opts`) and slot 11.
xa_scan_record_declared_retcnt(Fname, Hasret, Rawret, Mod) ->
    Cf = xa_cmod_cflags(Mod),
    Declared = xa_nth_safe(5, Cf),
    Pend = xa_nth_safe(7, Cf),
    Strict = xa_nth_safe(8, Cf),
    Mt = xa_nth_safe(9, Cf),
    case ((Hasret =:= nil orelse Hasret =:= []) andalso (not al_truthy(xa_sb_has_p(Fname, Declared)))) of
        true -> Mod;
        false ->
            Arity = case al_truthy(Hasret) of
                true -> xa_air_l_ret_count_from_type(Rawret);
                false -> nil
            end,
            Updated = xa_sb_put(Fname, Arity, Declared),
            Ncf = case (not (Mt =:= nil orelse Mt =:= [])) of
                true -> [
                    xa_nth_safe(0, Cf),
                    xa_nth_safe(1, Cf),
                    xa_nth_safe(2, Cf),
                    xa_nth_safe(3, Cf),
                    nil,
                    Updated,
                    xa_nth_safe(6, Cf),
                    Pend,
                    Strict,
                    Mt
                ];
                false -> case (not (Strict =:= nil orelse Strict =:= [])) of
                    true -> [
                        xa_nth_safe(0, Cf),
                        xa_nth_safe(1, Cf),
                        xa_nth_safe(2, Cf),
                        xa_nth_safe(3, Cf),
                        nil,
                        Updated,
                        xa_nth_safe(6, Cf),
                        Pend,
                        Strict
                    ];
                    false -> case (not (Pend =:= nil orelse Pend =:= [])) of
                        true -> [
                            xa_nth_safe(0, Cf),
                            xa_nth_safe(1, Cf),
                            xa_nth_safe(2, Cf),
                            xa_nth_safe(3, Cf),
                            nil,
                            Updated,
                            xa_nth_safe(6, Cf),
                            Pend
                        ];
                        false -> [
                            xa_nth_safe(0, Cf),
                            xa_nth_safe(1, Cf),
                            xa_nth_safe(2, Cf),
                            xa_nth_safe(3, Cf),
                            nil,
                            Updated,
                            xa_nth_safe(6, Cf)
                        ]
                    end
                end
            end,
            xa_cmod_set_cflags(Mod, xa_cflags_keep11(Ncf, Cf))
    end.

%% Records or clears a deferred multi-value `ensures` contract spec in `cflags` slot 7 while preserving slots 8..9 (`strict-tc`, `mt-opts`) and slot 11.
xa_scan_record_pending_contract(Fname, Spec, Mod) ->
    Cf = xa_cmod_cflags(Mod),
    Pend = xa_nth_safe(7, Cf),
    Strict = xa_nth_safe(8, Cf),
    Mt = xa_nth_safe(9, Cf),
    case ((Spec =:= nil orelse Spec =:= []) andalso
        ((Pend =:= nil orelse Pend =:= []) orelse (not al_truthy(xa_sb_has_p(Fname, Pend))))) of
        true -> Mod;
        false ->
            Updated = xa_sb_put(Fname, Spec, Pend),
            xa_cmod_set_cflags(
                Mod,
                xa_cflags_keep11(
                    case (not (Mt =:= nil orelse Mt =:= [])) of
                        true -> [
                            xa_nth_safe(0, Cf),
                            xa_nth_safe(1, Cf),
                            xa_nth_safe(2, Cf),
                            xa_nth_safe(3, Cf),
                            xa_nth_safe(4, Cf),
                            xa_nth_safe(5, Cf),
                            xa_nth_safe(6, Cf),
                            Updated,
                            Strict,
                            Mt
                        ];
                        false -> case (not (Strict =:= nil orelse Strict =:= [])) of
                            true -> [
                                xa_nth_safe(0, Cf),
                                xa_nth_safe(1, Cf),
                                xa_nth_safe(2, Cf),
                                xa_nth_safe(3, Cf),
                                xa_nth_safe(4, Cf),
                                xa_nth_safe(5, Cf),
                                xa_nth_safe(6, Cf),
                                Updated,
                                Strict
                            ];
                            false -> [
                                xa_nth_safe(0, Cf),
                                xa_nth_safe(1, Cf),
                                xa_nth_safe(2, Cf),
                                xa_nth_safe(3, Cf),
                                xa_nth_safe(4, Cf),
                                xa_nth_safe(5, Cf),
                                xa_nth_safe(6, Cf),
                                Updated
                            ]
                        end
                    end,
                    Cf
                )
            )
    end.

%% Builds AIR return-arity definition records from scanned module functions for deferred multi-value contract wrapping.
xa_contract_retcnt_defs(Names, Funs, Declarations, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Name = al_car(Names),
            Fn = xa_sb_get_val(Name, Funs),
            Body = al_nth(3, Fn),
            ExternP = (Body =:= nil orelse Body =:= []),
            Params = xa_be_leaf_sp_ty_list(al_nth(2, Fn), nil),
            ScalarP = (xa_sb_get_val(Name, Declarations) =:= 1),
            Arity = case (al_truthy(ExternP) andalso (not al_truthy(ScalarP))) of
                true -> -1;
                false -> 1
            end,
            Item = [
                Name,
                nil,
                Arity,
                0,
                Body,
                nil,
                nil,
                nil,
                case ExternP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> ScalarP end,
                Params
            ],
            xa_contract_retcnt_defs(al_cdr(Names), Funs, Declarations, al_cons(Item, Acc))
    end.

%% Wrap deferred `ensures` after all ownership signatures and return counts are known.
xa_wrap_pending_contracts_loop(Names, Pend, Counts, Declarations, State, Funs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Funs;
        false ->
            Fname = al_car(Names),
            Spec = xa_sb_get_val(Fname, Pend),
            case (Spec =:= nil orelse Spec =:= []) of
                true -> xa_wrap_pending_contracts_loop(al_cdr(Names), Pend, Counts, Declarations, State, Funs);
                false ->
                    Frec = xa_sb_get_val(Fname, Funs),
                    Params = al_nth(2, Frec),
                    RealBody = al_nth(3, Frec),
                    Decl = xa_sb_get_val(Fname, Declarations),
                    InfRc = xa_air_l_retcnt_capacity(xa_air_l_infer_fn_retcnt(RealBody, xa_be_leaf_sp_ty_list(Params, nil), Counts)),
                    Retcnt = case (Decl =:= 1) of
                        true -> 1;
                        false -> case ((not (Decl =:= nil orelse Decl =:= [])) andalso (Decl > InfRc)) of
                            true -> Decl;
                            false -> InfRc
                        end
                    end,
                    Enss = al_nth(1, Spec),
                    Results = xa_contract_result_names(
                        case (Retcnt > 8) of
                            true -> 8;
                            false -> Retcnt
                        end,
                        0,
                        nil
                    ),
                    Copies = xa_cc_copy_binds(Fname, Params, al_nth(3, Spec), Enss, RealBody, Results, State),
                    Wbody = xa_wrap_contracts_mv_uq(
                        Fname,
                        al_nth(0, Spec),
                        Enss,
                        al_nth(2, Spec),
                        RealBody,
                        Retcnt,
                        Copies,
                        al_nth(4, Spec)
                    ),
                    Nfrec = [al_nth(0, Frec), al_nth(1, Frec), Params, Wbody],
                    xa_wrap_pending_contracts_loop(
                        al_cdr(Names),
                        Pend,
                        Counts,
                        Declarations,
                        State,
                        xa_sb_put(Fname, Nfrec, Funs)
                    )
            end
    end.

%% Wraps deferred `ensures` contracts once all module functions and return declarations are scanned, clearing slot 7 and preserving slot 8 (`strict-tc`) and slot 11.
xa_scan_finish_pending_contracts(Mod) ->
    Cf = xa_cmod_cflags(Mod),
    Pend = xa_nth_safe(7, Cf),
    Strict = xa_nth_safe(8, Cf),
    case (Pend =:= nil orelse Pend =:= []) of
        true -> Mod;
        false ->
            Funs = xa_cmod_xcmfuns(Mod),
            Names = xa_cmod_xcmfunord(Mod),
            Declarations = xa_nth_safe(5, Cf),
            Defs = xa_contract_retcnt_defs(Names, Funs, Declarations, nil),
            Seed = xa_air_l_fnsigs_to_retmap_defs(Defs, #{}),
            Counts = xa_air_l_retcnt_fp_loop(Defs, Seed, al_wrap((xa_list_len(Defs) + 2))),
            Globs = xa_cmod_xcmglobs(Mod),
            Utbl = xa_uq_build_tbl(Funs, xa_cmod_utbl(Mod), Globs),
            Stypes = al_nth(1, xa_cmod_typtbl(Mod)),
            Nfuns = xa_wrap_pending_contracts_loop(Names, Pend, Counts, Declarations, [Funs, Utbl, Globs, Stypes], Funs),
            V = al_cdr(al_cdr(al_cdr(Mod))),
            Mod1 = xa_cmod_with_v(Mod, al_put(V, 0, Nfuns)),
            xa_cmod_set_cflags(
                Mod1,
                xa_cflags_keep11(
                    case (not (Strict =:= nil orelse Strict =:= [])) of
                        true ->
                            [
                                xa_nth_safe(0, Cf),
                                xa_nth_safe(1, Cf),
                                xa_nth_safe(2, Cf),
                                xa_nth_safe(3, Cf),
                                xa_nth_safe(4, Cf),
                                Declarations,
                                xa_nth_safe(6, Cf),
                                nil,
                                Strict
                            ];
                        false ->
                            [
                                xa_nth_safe(0, Cf),
                                xa_nth_safe(1, Cf),
                                xa_nth_safe(2, Cf),
                                xa_nth_safe(3, Cf),
                                xa_nth_safe(4, Cf),
                                Declarations,
                                xa_nth_safe(6, Cf)
                            ]
                    end,
                    Cf
                )
            )
    end.

%% Records pre-`-O2` compiler-generated raw-i64 struct accessors and constructors/updaters in `stypes` so
%% downstream `-O2` body rewrites on user wrapper functions never drop 61-bit `i64` runtime guards.
xa_scan_record_raw_i64_fn(Fname, Body, Rtype, Mod) ->
    Isref = xa_typ_body_is_raw_i64_ref_p(Body),
    Isctor = case (not al_truthy(Isref)) of
        true ->
            case al_truthy(xa_typ_struct_all_i64_p(Rtype, Mod)) of
                true ->
                    xa_typ_body_is_raw_i64_ctor_p(Body);
                false -> nil
            end;
        false -> nil
    end,
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St0 = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    Rk = (" ?ri64ref:" ++ Fname),
    Ck = (" ?ri64ctor:" ++ Fname),
    case (al_truthy(Isref) orelse al_truthy(Isctor)) of
        true -> _Th1 = St0,
        _Th2 = xa_sb_put(" ?ri64_tracked", true, _Th1),
        _Th3 = xa_sb_put(
            Rk,
            case al_truthy(Isref) of
                true -> true;
                false -> nil
            end,
            _Th2
        ),
        _Th4 = xa_sb_put(
            Ck,
            case al_truthy(Isctor) of
                true -> true;
                false -> nil
            end,
            _Th3
        ),
        _Th5 = [Ft, _Th4],
        xa_cmod_set_typtbl(Mod, _Th5);
        false -> case ((not (St0 =:= nil orelse St0 =:= [])) andalso
            (al_truthy(xa_sb_has_p(Rk, St0)) orelse al_truthy(xa_sb_has_p(Ck, St0)))) of
            true -> St1 = case al_truthy(xa_sb_has_p(Rk, St0)) of
                true -> xa_sb_put(Rk, nil, St0);
                false -> St0
            end,
            St2 = case al_truthy(xa_sb_has_p(Ck, St1)) of
                true -> xa_sb_put(Ck, nil, St1);
                false -> St1
            end,
            xa_cmod_set_typtbl(Mod, [Ft, St2]);
            false -> Mod
        end
    end.

%% Register a function after validating its name, parameters, contracts, and capabilities.
xa_scan_defun(F, Isloc, Rem, Mod) ->
    Hdr = al_nth(1, F),
    Isgenfn = (is_list(Hdr) andalso Hdr =/= []),
    Hinfo = case al_truthy(Isgenfn) of
        true -> xa_parse_fn_hdr(Hdr, "Function error");
        false -> nil
    end,
    Fname = case al_truthy(Isgenfn) of
        true -> al_str(al_car(Hdr));
        false -> al_str(Hdr)
    end,
    _Fok = case ((al_len(Fname) =:= 12) andalso (string:lowercase(Fname) =:= "ffi-callback")) of
        true -> error("Cannot define ffi-callback: it is a reserved form");
        false -> true
    end,
    Fntparams = case al_truthy(Isgenfn) of
        true -> al_nth(2, Hinfo);
        false -> nil
    end,
    Fneffparams = case al_truthy(Isgenfn) of
        true -> al_nth(3, Hinfo);
        false -> nil
    end,
    Fntpset = case (Fntparams =:= nil orelse Fntparams =:= []) of
        true -> nil;
        false -> xa_str_list_to_avl(Fntparams, nil)
    end,
    Fneffset = case (Fneffparams =:= nil orelse Fneffparams =:= []) of
        true -> nil;
        false -> xa_str_list_to_avl(Fneffparams, nil)
    end,
    _Sbok = case al_truthy(xa_cmod_sandbox_p(Mod)) of
        true ->
            Low = string:lowercase(Fname),
            case ((al_len(Low) >= 5) andalso (al_sub(Low, 0, 5) =:= "__xa_")) of
                true -> error("Sandbox forbids redefining stdlib/internal functions");
                false -> case ((al_len(Low) >= 7) andalso
                    ((al_sub(Low, 0, 7) =:= "xa-std-") orelse
                        ((al_len(Low) >= 8) andalso (al_sub(Low, 0, 8) =:= "xa-pvec-"))) andalso
                    (not al_null(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))))) of
                    true -> error("Sandbox forbids redefining stdlib/internal functions");
                    false -> true
                end
            end;
        false -> true
    end,
    Tt0 = xa_cmod_typtbl(Mod),
    Stypes = case (Tt0 =:= nil orelse Tt0 =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt0))
    end,
    Pr = xa_parse_typed_params_tp(al_nth(2, F), Stypes, Fntpset, nil, nil, nil, nil, nil),
    Pu = xa_parse_param_uniques(al_nth(2, F), nil, nil),
    Params = al_car(Pr),
    Ptypes = al_nth(1, Pr),
    Hastyp = al_nth(2, Pr),
    Preqs = al_nth(3, Pr),
    Rawptypes = al_nth(4, Pr),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
    Retsp = case al_truthy(al_car(Sig)) of
        true -> xa_split_ret_refinement_tp(al_nth(1, Sig), Stypes, true, Fntpset);
        false -> [nil]
    end,
    Rawret = al_car(Retsp),
    Retpred = al_cdr(Retsp),
    Rtype = case al_truthy(al_car(Sig)) of
        true -> xa_norm_type_val_in(Rawret, Stypes, true, Fntpset, true);
        false -> 0
    end,
    _Lin = xa_vlin_check_signature(Params, Ptypes, Rtype, Rawptypes, Rawret),
    _Effok = case (al_truthy(Hastyp) orelse
        al_truthy(al_car(Sig)) orelse
        al_truthy(xa_air_l_has_nonnil_p(Rawptypes))) of
        true ->
            xa_validate_fn_type_effs(
                case al_truthy(al_car(Sig)) of
                    true -> al_cons(Rawret, Rawptypes);
                    false -> Rawptypes
                end,
                Fneffset
            );
        false -> true
    end,
    Runiq = case (al_truthy(al_car(Sig)) andalso al_truthy(xa_type_is_unique_p(Rawret))) of
        true -> xa_type_unique_base(Rawret);
        false -> nil
    end,
    _Bret = case al_truthy(al_car(Sig)) of
        true -> xa_bor_chk_not_here(Rawret);
        false -> true
    end,
    Cres = case al_truthy(al_nth(2, Sig)) of
        true -> xa_parse_fn_cap_spec_in(al_nth(3, Sig), Fneffset);
        false -> nil
    end,
    Cspec = case (Cres =:= nil orelse Cres =:= []) of
        true -> nil;
        false -> al_nth(0, Cres)
    end,
    Fneffdecl = case (Cres =:= nil orelse Cres =:= []) of
        true -> nil;
        false -> al_nth(1, Cres)
    end,
    Cr = xa_split_defun_contracts(al_nth(4, Sig), nil, nil, nil),
    Ccp = xa_cmod_contracts_p(Mod),
    Reqs = xa_ref_lower_assert_list(xa_append_fast(Preqs, al_car(Cr)), Ccp, nil),
    Enss = xa_ref_lower_assert_list(
        case (Retpred =:= nil orelse Retpred =:= []) of
            true -> al_nth(1, Cr);
            false -> al_cons(Retpred, al_nth(1, Cr))
        end,
        Ccp,
        nil
    ),
    Decs = xa_ref_lower_assert_list(al_nth(2, Cr), Ccp, nil),
    RealBody = xa_ref_lower_asserts(al_nth(3, Cr), Ccp),
    Hascon = ((not (Reqs =:= nil orelse Reqs =:= [])) orelse
        (not (Enss =:= nil orelse Enss =:= [])) orelse
        (not (Decs =:= nil orelse Decs =:= []))),
    DeclRc = case al_truthy(al_car(Sig)) of
        true -> xa_air_l_ret_count_from_type(Rawret);
        false -> nil
    end,
    Puniq = case al_truthy(al_cdr(Pu)) of
        true -> al_car(Pu);
        false -> nil
    end,
    DeferEns = case al_truthy(xa_cmod_contracts_p(Mod)) of
        true ->
            case (not (Enss =:= nil orelse Enss =:= [])) of
                true ->
                    case Puniq of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (not (DeclRc =:= 1))
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Body = case (al_truthy(xa_cmod_contracts_p(Mod)) andalso
        al_truthy(Hascon) andalso
        (DeferEns =:= nil orelse DeferEns =:= [])) of
        true -> xa_wrap_contracts_mv_uq(Fname, Reqs, Enss, Decs, RealBody, 1, nil, Runiq);
        false -> RealBody
    end,
    Arity = case (xa_rest_marker_idx(Params, 0) < 0) of
        true -> xa_list_len(Params);
        false -> -1
    end,
    V0 = al_cdr(al_cdr(al_cdr(Mod))),
    Isnew = al_null(xa_sb_get(Fname, al_at(V0, 0))),
    Nlocs = xa_scan_defun_locflag(Fname, Isloc, al_at(V0, 15)),
    Mod0a0 = xa_cmod_with_v(Mod, al_put(V0, 15, Nlocs)),
    Mod0a = case ((Isnew =:= nil orelse Isnew =:= []) orelse al_truthy(Hastyp) orelse (not (Rtype =:= 0))) of
        true -> xa_scan_record_fntype(Fname, Ptypes, Rtype, Hastyp, Mod0a0);
        false -> Mod0a0
    end,
    Mod0r = case (al_truthy(Isnew) andalso (Rtype =:= 0)) of
        true -> Mod0a;
        false -> xa_scan_record_raw_i64_fn(Fname, RealBody, Rtype, Mod0a)
    end,
    Mod0gt = case (al_truthy(Isnew) andalso (Fntparams =:= nil orelse Fntparams =:= [])) of
        true -> Mod0r;
        false -> xa_scan_record_fntparams(Fname, Fntparams, Mod0r)
    end,
    Mod0g = case (al_truthy(Isnew) andalso
        (Fneffparams =:= nil orelse Fneffparams =:= []) andalso
        (Fneffdecl =:= nil orelse Fneffdecl =:= [])) of
        true -> Mod0gt;
        false -> xa_scan_record_fneff(Fname, Fneffparams, Fneffdecl, Mod0gt)
    end,
    Mod0gr = xa_scan_record_rest(Fname, al_nth(2, F), Mod0g),
    Mod0b = xa_scan_record_raw_fntype(Fname, Rawptypes, Rawret, al_car(Sig), Mod0gr),
    Mod0f = case (al_truthy(Hastyp) orelse al_truthy(al_car(Sig))) of
        true -> xa_scan_record_ffi_raw_fntype(Fname, Rawptypes, Rawret, al_car(Sig), Mod0b);
        false -> Mod0b
    end,
    Mod0t = case (al_truthy(Isnew) andalso al_null(al_car(Sig))) of
        true -> Mod0f;
        false -> xa_scan_record_declared_retcnt(Fname, al_car(Sig), Rawret, Mod0f)
    end,
    Mod0p = case (al_truthy(Isnew) andalso (DeferEns =:= nil orelse DeferEns =:= [])) of
        true -> Mod0t;
        false ->
            xa_scan_record_pending_contract(
                Fname,
                case al_truthy(DeferEns) of
                    true -> [Reqs, Enss, Decs, Puniq, Runiq];
                    false -> nil
                end,
                Mod0t
            )
    end,
    Mod0 = xa_scan_record_fnmeta(Fname, al_cons(al_cdr(Pu), al_car(Pu)), Runiq, Cspec, Mod0p),
    Hit = xa_sb_get(Fname, xa_cmod_xcmfuns(Mod0)),
    case al_null((Hit =:= nil orelse Hit =:= [])) of
        true -> xa_scan_defun_update(Fname, al_cdr(Hit), Arity, Params, Body, Rem, Mod0);
        false ->
            Pair = xa_cmod_next_id(Mod0),
            Fid = al_car(Pair),
            Mod2 = al_cdr(Pair),
            Rec = [Fid, Arity, Params, Body],
            V2 = al_cdr(al_cdr(al_cdr(Mod2))),
            Nfuns = xa_sb_put(Fname, Rec, al_at(V2, 0)),
            _Th1 = 1,
            _Th2 = al_at(V2, _Th1),
            _Th3 = al_cons(Fname, _Th2),
            _Th4 = al_put(al_put(V2, 0, Nfuns), 1, _Th3),
            _Th5 = xa_cmod_with_v(Mod2, _Th4),
            xa_scan_top_raw(Rem, _Th5)
    end.

%% Updates the module's local-function visibility table (`xcmlocals`) for `defun` vs `defun-local`.
xa_scan_defun_locflag(Fname, Isloc, Locs) ->
    case al_truthy(Isloc) of
        true -> xa_sb_put(Fname, true, Locs);
        false -> xa_sb_put(Fname, nil, Locs)
    end.

%% Updates an already-registered function's arity, params, and body in place while preserving its assigned function id.
xa_scan_defun_update(Fname, Oldrec, Arity, Params, Body, Rem, Mod) ->
    Fid = al_car(Oldrec),
    Rec = [Fid, Arity, Params, Body],
    V = al_cdr(al_cdr(al_cdr(Mod))),
    _Th1 = 0,
    _Th2 = al_at(V, _Th1),
    _Th3 = xa_sb_put(Fname, Rec, _Th2),
    _Th4 = al_put(V, 0, _Th3),
    _Th5 = xa_cmod_with_v(Mod, _Th4),
    xa_scan_top_raw(Rem, _Th5).

%% Rejects `defvar` during top-level scanning because Alien enforces strict purity.
xa_scan_defvar(F, Rem, Mod) ->
    error("Pure error: Alien is strictly pure; defvar is not supported").

%% Inserts a list of symbols (by string name) into a lexical-binding AVL set.
xa_sym_set_add_list(Syms, Set) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Set;
        false ->
            Nm = al_str(al_car(Syms)),
            xa_sym_set_add_list(al_cdr(Syms), xa_avl_put(Nm, true, Set))
    end.

%% Extracts the ordered list of variable symbols from a `let`/`let*` binding list.
xa_let_bind_names(Bnds, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bnds),
            xa_let_bind_names(al_cdr(Bnds), al_cons(al_car(B), Acc))
    end.

%% Pushes expressions paired with their active lexical bound-var set onto an explicit analysis stack.
xa_push_exprs_with(Bnd, Stk, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false ->
            Item = al_cons(al_car(Xs), Bnd),
            xa_push_exprs_with(Bnd, al_cons(Item, Stk), al_cdr(Xs))
    end.

%% Pushes `let` initializer RHS expressions paired with the outer lexical scope onto an analysis stack.
xa_push_let_rhss(Bnds, Bnd, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Stk;
        false ->
            B = al_car(Bnds),
            Item = al_cons(al_nth(1, B), Bnd),
            xa_push_let_rhss(al_cdr(Bnds), Bnd, al_cons(Item, Stk))
    end.

%% Pushes `let*` initializer RHSs with incrementally extended lexical scope and returns `(final-bnd . stack)`.
xa_push_letstar(Bnds, Bnd, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(Bnd, Stk);
        false ->
            B = al_car(Bnds),
            Item = al_cons(al_nth(1, B), Bnd),
            Nbnd = xa_avl_put(al_str(al_car(B)), true, Bnd),
            xa_push_letstar(al_cdr(Bnds), Nbnd, al_cons(Item, Stk))
    end.

%% Pushes all test and body expressions of `cond` clauses onto an analysis stack under `bnd`.
xa_push_cond_clauses(Cls, Bnd, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            _Th1 = Cls,
            _Th2 = al_car(_Th1),
            _Th3 = xa_push_exprs_with(Bnd, Stk, _Th2),
            xa_push_cond_clauses(al_cdr(Cls), Bnd, _Th3)
    end.

%% Explicit-stack free-variable collector returning `(free-set . ordered-free-names)` for closure capture analysis.
xa_free_vars_loop(Stk, Outer, Fset, Forder) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Fset, lists:reverse(Forder));
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Top),
            Bnd = al_cdr(Top),
            case is_atom(Expr) of
                true -> xa_free_var_sym(al_str(Expr), Bnd, Rem, Outer, Fset, Forder);
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_free_vars_loop(Rem, Outer, Fset, Forder);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case is_atom(Hd) of
                        true -> xa_free_var_form(al_str(Hd), Args, Bnd, Rem, Outer, Fset, Forder);
                        false ->
                            S1 = xa_push_exprs_with(Bnd, Rem, Expr),
                            xa_free_vars_loop(S1, Outer, Fset, Forder)
                    end
                end
            end
    end.

%% Records a symbol as free if unbound locally (ignoring unshadowed `t`/`nil` constants) and not yet collected.
xa_free_var_sym(Nm, Bnd, Rem, Outer, Fset, Forder) ->
    case al_null(al_null(xa_sb_has_p(Nm, Bnd))) of
        true -> xa_free_vars_loop(Rem, Outer, Fset, Forder);
        false -> case (((Nm =:= "t") orelse (Nm =:= "nil")) andalso al_null(xa_sb_has_p(Nm, Outer))) of
            true -> xa_free_vars_loop(Rem, Outer, Fset, Forder);
            false -> case al_null(al_null(xa_sb_has_p(Nm, Fset))) of
                true -> xa_free_vars_loop(Rem, Outer, Fset, Forder);
                false -> Nfset = xa_avl_put(Nm, true, Fset),
                xa_free_vars_loop(Rem, Outer, Nfset, al_cons(Nm, Forder))
            end
        end
    end.

%% Pushes `case` clause bodies onto the free-variable analysis stack while skipping literal keys.
xa_push_case_clauses(Cls, Bnd, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            _Th1 = Cls,
            _Th2 = al_car(_Th1),
            _Th3 = al_cdr(_Th2),
            _Th4 = xa_push_exprs_with(Bnd, Stk, _Th3),
            xa_push_case_clauses(al_cdr(Cls), Bnd, _Th4)
    end.

%% Special-form dispatcher for explicit-stack free-variable analysis across `let*`, `mv-let`, `lambda`,
%% `case`, and calls.
xa_free_var_form(Hname, Args, Bnd, Rem, Outer, Fset, Forder) ->
    case ((Hname =:= "quote") orelse (Hname =:= "__xa_vec_lit")) of
        true -> xa_free_vars_loop(Rem, Outer, Fset, Forder);
        false -> case (Hname =:= "let") of
            true -> xa_free_var_let(Args, Bnd, Rem, Outer, Fset, Forder);
            false -> case (Hname =:= "let*") of
                true -> xa_free_var_letstar(Args, Bnd, Rem, Outer, Fset, Forder);
                false -> case (Hname =:= "mv-let") of
                    true -> xa_free_var_mvlet(Args, Bnd, Rem, Outer, Fset, Forder);
                    false -> case (Hname =:= "lambda") of
                        true -> xa_free_var_lambda(Args, Bnd, Rem, Outer, Fset, Forder);
                        false -> case (Hname =:= "cond") of
                            true -> xa_free_vars_loop(xa_push_cond_clauses(Args, Bnd, Rem), Outer, Fset, Forder);
                            false -> case (Hname =:= "case") of
                                true -> xa_free_var_case(Args, Bnd, Rem, Outer, Fset, Forder);
                                false -> case (Hname =:= "__xa_setq") of
                                    true -> xa_free_var_setq(Args, Bnd, Rem, Outer, Fset, Forder);
                                    false -> case (Hname =:= "__xa_uniq") of
                                        true -> xa_free_vars_loop(
                                            xa_push_exprs_with(
                                                Bnd,
                                                Rem,
                                                case al_pairp(al_cdr(Args)) of
                                                    true -> [al_nth(1, Args)];
                                                    false -> nil
                                                end
                                            ),
                                            Outer,
                                            Fset,
                                            Forder
                                        );
                                        false -> case ((Hname =:= "if") orelse
                                            (Hname =:= "and") orelse
                                            (Hname =:= "or") orelse
                                            (Hname =:= "progn") orelse
                                            (Hname =:= "__xa_while") orelse
                                            (Hname =:= "catch-return") orelse
                                            (Hname =:= "return-val") orelse
                                            (Hname =:= "values") orelse
                                            (Hname =:= "with-arena")) of
                                            true -> xa_free_vars_loop(xa_push_exprs_with(Bnd, Rem, Args), Outer, Fset, Forder);
                                            false -> S1 = xa_push_exprs_with(Bnd, Rem, Args),
                                            Hsym = al_sym(Hname),
                                            Hpair = al_cons(Hsym, Bnd),
                                            S2 = al_cons(Hpair, S1),
                                            xa_free_vars_loop(S2, Outer, Fset, Forder)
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

%% Free-variable step for `mv-let`: analyzes producer in outer scope and body with bound multi-value vars added.
xa_free_var_mvlet(Args, Bnd, Rem, Outer, Fset, Forder) ->
    Vars = xa_pure_param_names(al_car(Args), nil),
    Prod = al_nth(1, Args),
    Body = al_cdr(al_cdr(Args)),
    S1 = al_cons(al_cons(Prod, Bnd), Rem),
    Nbnd = xa_sym_set_add_list(Vars, Bnd),
    S2 = xa_push_exprs_with(Nbnd, S1, Body),
    xa_free_vars_loop(S2, Outer, Fset, Forder).

%% Free-variable step for `case`: queues scrutinee and all clause bodies under `bnd`.
xa_free_var_case(Args, Bnd, Rem, Outer, Fset, Forder) ->
    Keye = al_car(Args),
    Cls = al_cdr(Args),
    S1 = al_cons(al_cons(Keye, Bnd), Rem),
    S2 = xa_push_case_clauses(Cls, Bnd, S1),
    xa_free_vars_loop(S2, Outer, Fset, Forder).

%% Free-variable step for `let`: analyzes initializers in outer scope and body with all bound names added.
xa_free_var_let(Args, Bnd, Rem, Outer, Fset, Forder) ->
    Bnds = al_car(Args),
    Body = al_cdr(Args),
    S1 = xa_push_let_rhss(Bnds, Bnd, Rem),
    Bnames = xa_let_bind_names(Bnds, nil),
    Nbnd = xa_sym_set_add_list(Bnames, Bnd),
    S2 = xa_push_exprs_with(Nbnd, S1, Body),
    xa_free_vars_loop(S2, Outer, Fset, Forder).

%% Free-variable step for `let*`: analyzes initializers sequentially and body in the final extended scope.
xa_free_var_letstar(Args, Bnd, Rem, Outer, Fset, Forder) ->
    Bnds = al_car(Args),
    Body = al_cdr(Args),
    Res = xa_push_letstar(Bnds, Bnd, Rem),
    Nbnd = al_car(Res),
    S1 = al_cdr(Res),
    S2 = xa_push_exprs_with(Nbnd, S1, Body),
    xa_free_vars_loop(S2, Outer, Fset, Forder).

%% Free-variable step for nested `lambda`: extends `bnd` with its parameters before queueing its body.
xa_free_var_lambda(Args, Bnd, Rem, Outer, Fset, Forder) ->
    Lh = xa_parse_lambda_hdr(Args),
    Ps = al_nth(1, Lh),
    Body = al_nth(4, Lh),
    Nbnd = xa_sym_set_add_list(Ps, Bnd),
    S1 = xa_push_exprs_with(Nbnd, Rem, Body),
    xa_free_vars_loop(S1, Outer, Fset, Forder).

%% Free-variable step for `__xa_setq`: treats both target variable and RHS expression as variable references.
xa_free_var_setq(Args, Bnd, Rem, Outer, Fset, Forder) ->
    V = al_car(Args),
    Rhs = al_nth(1, Args),
    S1 = al_cons(al_cons(Rhs, Bnd), Rem),
    S2 = al_cons(al_cons(V, Bnd), S1),
    xa_free_vars_loop(S2, Outer, Fset, Forder).

%% Explicit-stack scan collecting mutated (`__xa_setq`) and closure-captured variable sets within a function body.
xa_scan_mutcap_loop(Stk, Mset, Cset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Mset, Cset);
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Top),
            Outer = al_cdr(Top),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_scan_mutcap_loop(Rem, Mset, Cset);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_scan_mutcap_loop(xa_push_exprs_with(Outer, Rem, Expr), Mset, Cset);
                        false ->
                            case Hd of
                                quote -> xa_scan_mutcap_loop(Rem, Mset, Cset);
                                lambda -> xa_scan_mc_lam(Args, Outer, Rem, Mset, Cset);
                                'let' -> xa_scan_mc_let(Args, Outer, Rem, Mset, Cset);
                                'let*' -> xa_scan_mc_letstar(Args, Outer, Rem, Mset, Cset);
                                'mv-let' -> Nouter = xa_sym_set_add_list(xa_pure_param_names(al_car(Args), nil), Outer),
                                S1 = xa_push_exprs_with(Nouter, Rem, al_cdr(al_cdr(Args))),
                                xa_scan_mutcap_loop(al_cons(al_cons(al_nth(1, Args), Outer), S1), Mset, Cset);
                                'cond' -> xa_scan_mc_cond(Args, Outer, Rem, Mset, Cset);
                                'case' -> xa_scan_mc_case(Args, Outer, Rem, Mset, Cset);
                                _ -> Hname = al_str(Hd),
                                case ((al_len(Hname) > 0) andalso (al_at(Hname, 0) =:= 95)) of
                                    true ->
                                        case (Hname =:= "__xa_vec_lit") of
                                            true -> xa_scan_mutcap_loop(Rem, Mset, Cset);
                                            false -> case (Hname =:= "__xa_setq") of
                                                true -> xa_scan_mc_setq(Args, Outer, Rem, Mset, Cset);
                                                false -> xa_scan_mutcap_loop(xa_push_exprs_with(Outer, Rem, Args), Mset, Cset)
                                            end
                                        end;
                                    false -> xa_scan_mutcap_loop(xa_push_exprs_with(Outer, Rem, Args), Mset, Cset)
                                end
                            end
                    end
            end
    end.

%% Mutated/captured scan step for `case`, queueing scrutinee and clause bodies.
xa_scan_mc_case(Args, Outer, Rem, Mset, Cset) ->
    S1 = al_cons(al_cons(al_car(Args), Outer), Rem),
    xa_scan_mc_case_cls(al_cdr(Args), Outer, S1, Mset, Cset).

%% Queues every `case` clause body onto the mutated/captured scan worklist.
xa_scan_mc_case_cls(Cls, Outer, Rem, Mset, Cset) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_scan_mutcap_loop(Rem, Mset, Cset);
        false ->
            Cl = al_car(Cls),
            S1 = xa_push_exprs_with(Outer, Rem, al_cdr(Cl)),
            xa_scan_mc_case_cls(al_cdr(Cls), Outer, S1, Mset, Cset)
    end.

%% Records an `__xa_setq` target variable in the mutated-variables set and queues its RHS.
xa_scan_mc_setq(Args, Outer, Rem, Mset, Cset) ->
    Vname = al_str(al_car(Args)),
    Nmset = xa_avl_put(Vname, true, Mset),
    xa_scan_mutcap_loop(al_cons(al_cons(al_nth(1, Args), Outer), Rem), Nmset, Cset).

%% Records a nested `lambda`'s outer free variables in the captured set and continues scanning its body.
xa_scan_mc_lam(Args, Outer, Rem, Mset, Cset) ->
    Lh = xa_parse_lambda_hdr(Args),
    Ps = al_nth(1, Lh),
    Body = al_nth(4, Lh),
    Bnd = xa_sym_set_add_list(Ps, nil),
    Fstk = xa_push_exprs_with(Bnd, nil, Body),
    Fres = xa_free_vars_loop(Fstk, Outer, nil, nil),
    Ncset = xa_str_list_to_avl(al_cdr(Fres), Cset),
    Nouter = xa_sym_set_add_list(Ps, Outer),
    xa_scan_mutcap_loop(xa_push_exprs_with(Nouter, Rem, Body), Mset, Ncset).

%% Mutated/captured scan step for `let` tracking outer lexical scope across RHSs and body.
xa_scan_mc_let(Args, Outer, Rem, Mset, Cset) ->
    Bnds = al_car(Args),
    Body = al_cdr(Args),
    S1 = xa_push_let_rhss(Bnds, Outer, Rem),
    Nouter = xa_sym_set_add_list(xa_let_bind_names(Bnds, nil), Outer),
    xa_scan_mutcap_loop(xa_push_exprs_with(Nouter, S1, Body), Mset, Cset).

%% Mutated/captured scan step for `let*` extending outer scope sequentially across bindings.
xa_scan_mc_letstar(Args, Outer, Rem, Mset, Cset) ->
    Bnds = al_car(Args),
    Body = al_cdr(Args),
    Res = xa_push_letstar(Bnds, Outer, Rem),
    xa_scan_mutcap_loop(xa_push_exprs_with(al_car(Res), al_cdr(Res), Body), Mset, Cset).

%% Pushes all binding RHS expressions of a well-formed `let` onto a flat analysis stack.
xa_push_mc_rhss(Bnds, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Stk;
        false ->
            B = al_car(Bnds),
            xa_push_mc_rhss(al_cdr(Bnds), al_cons(al_nth(1, B), Stk))
    end.

%% Malformed-tolerant helper pushing binding RHSs of `(var init)` pairs onto a flat analysis stack.
xa_push_mc_rhss_safe(Bnds, Stk) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> Stk;
        false ->
            B = al_car(Bnds),
            Ns = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons(al_nth(1, B), Stk);
                false -> Stk
            end,
            xa_push_mc_rhss_safe(al_cdr(Bnds), Ns)
    end.

%% Queues all expressions in `cond` clauses onto the mutated/captured scan stack.
xa_scan_mc_cond(Cls, Outer, Rem, Mset, Cset) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_scan_mutcap_loop(Rem, Mset, Cset);
        false ->
            Cl = al_car(Cls),
            S1 = xa_push_exprs_with(Outer, Rem, Cl),
            xa_scan_mc_cond(al_cdr(Cls), Outer, S1, Mset, Cset)
    end.

%% Computes the AVL intersection of a key list against a second AVL set (used to detect mutated captures).
xa_intersect_sets(Names, S2, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Names),
            case al_null(al_null(xa_sb_has_p(Nm, S2))) of
                true -> xa_intersect_sets(al_cdr(Names), S2, xa_avl_put(Nm, true, Acc));
                false -> xa_intersect_sets(al_cdr(Names), S2, Acc)
            end
    end.

%% Explicit-stack traversal collecting all keys from an AVL tree without recursion depth risk.
xa_avl_keys_stk(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Tr = al_car(Stk),
            Rem = al_cdr(Stk),
            case (Tr =:= nil orelse Tr =:= []) of
                true -> xa_avl_keys_stk(Rem, Acc);
                false -> xa_avl_keys_stk(Rem, xa_rev_prepend(maps:keys(Tr), Acc))
            end
    end.

%% Analyzes a function body for mutations and captures, rejecting any mutated-and-captured variable
%% (`TAG_CELL` forbidden).
xa_analyze_fn_body_with(Params, Body) ->
    Outer0 = xa_sym_set_add_list(Params, nil),
    Res = xa_scan_mutcap_loop(xa_push_exprs_with(Outer0, nil, Body), nil, nil),
    Mset = al_car(Res),
    Cset = al_cdr(Res),
    case ((Mset =:= nil orelse Mset =:= []) orelse (Cset =:= nil orelse Cset =:= [])) of
        true -> [nil, Cset, Mset];
        false ->
            Ckeys = maps:keys(Cset),
            Boxed = xa_intersect_sets(Ckeys, Mset, nil),
            case (Boxed =:= nil orelse Boxed =:= []) of
                true -> [nil, Cset, Mset];
                false -> error("Pure error: TAG_CELL mutable closure box is not supported")
            end
    end.

%% Linear string membership test used by capability allowlists and stdlib shadow detection.
% -spec xa_str_in_list_p(string(), xa_comp_ana_str_list()) -> boolean().
xa_str_in_list_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xa_str_in_list_p(S, al_cdr(Xs))
        end
    end.

%% Maps a builtin (or `__xa_b_` alias) to its required static capability (`io`, `fs-ro`, `fs-rw`, `net`,
%% `exec`, `actors`, `jit`, `try`).
xa_op_required_cap(Hname0) ->
    Nm = xa_bi_name(Hname0),
    N = al_len(Nm),
    case (N < 4) of
        true -> nil;
        false ->
            case al_at(Nm, 0) of
                95 -> case ((Nm =:= "__xa_recv_stash_take") orelse
                    (Nm =:= "__xa_recv_stash_put") orelse
                    (Nm =:= "__xa_recv_deadline") orelse
                    (Nm =:= "__xa_recv_mbox_raw")) of
                    true -> "actors";
                    false -> case (Nm =:= "__xa_ffi_cb") of
                        true -> "ffi";
                        false -> nil
                    end
                end;
                97 -> case (Nm =:= "append-file") of
                    true -> "fs-rw";
                    false -> nil
                end;
                98 -> case (Nm =:= "bytes-write-file") of
                    true -> "fs-rw";
                    false -> nil
                end;
                99 -> case (Nm =:= "cli-args") of
                    true -> "io";
                    false -> nil
                end;
                102 -> case ((Nm =:= "ffi-ptr-add") orelse
                    (Nm =:= "ffi-read-bytes") orelse
                    (Nm =:= "ffi-write-bytes") orelse
                    (Nm =:= "ffi-read-str") orelse
                    (Nm =:= "ffi-read-cstr") orelse
                    (Nm =:= "ffi-read-i64") orelse
                    (Nm =:= "ffi-read-i64-fx") orelse
                    (Nm =:= "ffi-write-i64") orelse
                    (Nm =:= "ffi-read-i32") orelse
                    (Nm =:= "ffi-read-u32") orelse
                    (Nm =:= "ffi-write-i32") orelse
                    (Nm =:= "ffi-read-f64") orelse
                    (Nm =:= "ffi-write-f64") orelse
                    (Nm =:= "ffi-read-f32") orelse
                    (Nm =:= "ffi-write-f32") orelse
                    (Nm =:= "ffi-read-u32-be") orelse
                    (Nm =:= "ffi-write-u32-be") orelse
                    (Nm =:= "ffi-read-u64-be") orelse
                    (Nm =:= "ffi-write-u64-be") orelse
                    (Nm =:= "ffi-alloc-buf") orelse
                    (Nm =:= "ffi-free-buf") orelse
                    (Nm =:= "ffi-read-u8") orelse
                    (Nm =:= "ffi-state-get") orelse
                    (Nm =:= "ffi-state-set") orelse
                    (Nm =:= "ffi-handle-new") orelse
                    (Nm =:= "ffi-handle-get") orelse
                    (Nm =:= "ffi-handle-set") orelse
                    (Nm =:= "ffi-handle-take") orelse
                    (Nm =:= "ffi-handle-put") orelse
                    (Nm =:= "ffi-handle-poison") orelse
                    (Nm =:= "ffi-handle-free") orelse
                    (Nm =:= "ffi-handle-valid-p") orelse
                    (Nm =:= "ffi-ext-bytes-wrap") orelse
                    (Nm =:= "ffi-secret-alloc") orelse
                    (Nm =:= "ffi-zeroize!") orelse
                    (Nm =:= "ffi-write-u8") orelse
                    (Nm =:= "ffi-memcpy") orelse
                    (Nm =:= "ffi-copy-at") orelse
                    (Nm =:= "ffi-memset") orelse
                    (Nm =:= "ffi-find-json-special") orelse
                    (Nm =:= "ffi-skip-json-ws") orelse
                    (Nm =:= "ffi-span-eq") orelse
                    (Nm =:= "ffi-memeq") orelse
                    (Nm =:= "ffi-scan-copy-json-str") orelse
                    (Nm =:= "ffi-parse-i64-to") orelse
                    (Nm =:= "ffi-parse-f64-to") orelse
                    (Nm =:= "ffi-read-leb128-to") orelse
                    (Nm =:= "ffi-read-zigzag-to") orelse
                    (Nm =:= "ffi-read-zigzag-array") orelse
                    (Nm =:= "ffi-write-leb128") orelse
                    (Nm =:= "ffi-write-zigzag") orelse
                    (Nm =:= "ffi-write-zigzag-from") orelse
                    (Nm =:= "ffi-write-zigzag-array") orelse
                    (Nm =:= "ffi-write-i64-dec") orelse
                    (Nm =:= "ffi-read-f64-vec") orelse
                    (Nm =:= "ffi-read-f64-vec-into!") orelse
                    (Nm =:= "ffi-write-f64-vec") orelse
                    (Nm =:= "ffi-read-i64-vec") orelse
                    (Nm =:= "ffi-write-i64-vec") orelse
                    (Nm =:= "ffi-f64-dot-ptr") orelse
                    (Nm =:= "ffi-f64-dot-norm-ptr")) of
                    true -> "ffi";
                    false -> case ((Nm =:= "fd-pread") orelse
                        (Nm =:= "fd-pread-u8") orelse
                        (Nm =:= "fd-size") orelse
                        (Nm =:= "fd-mmap-ro") orelse
                        (Nm =:= "fd-munmap") orelse
                        (Nm =:= "fd-mmap-len") orelse
                        (Nm =:= "fd-mmap-read-u8") orelse
                        (Nm =:= "fd-mmap-read-i64") orelse
                        (Nm =:= "fd-mmap-read-i64-vec") orelse
                        (Nm =:= "fd-mmap-read-f64-vec") orelse
                        (Nm =:= "fd-mmap-read-i32-vec") orelse
                        (Nm =:= "fd-mmap-read-f32-vec")) of
                        true -> "fs-ro";
                        false -> case ((Nm =:= "fd-open") orelse
                            (Nm =:= "fd-close") orelse
                            (Nm =:= "fd-pwrite") orelse
                            (Nm =:= "fd-write-append") orelse
                            (Nm =:= "fd-pwrite-u8") orelse
                            (Nm =:= "fd-pwrite-u8-slice") orelse
                            (Nm =:= "fd-fdatasync") orelse
                            (Nm =:= "fd-ftruncate") orelse
                            (Nm =:= "fd-fallocate") orelse
                            (Nm =:= "fd-fallocate-keep-size") orelse
                            (Nm =:= "fd-fsync-dir") orelse
                            (Nm =:= "fd-flock")) of
                            true -> "fs-rw";
                            false -> nil
                        end
                    end
                end;
                109 -> case (Nm =:= "mmap-file") of
                    true -> "fs-ro";
                    false -> case (Nm =:= "make-pid") of
                        true -> "net";
                        false -> case (Nm =:= "monitor") of
                            true -> "actors";
                            false -> nil
                        end
                    end
                end;
                110 -> case ((Nm =:= "node-listen") orelse (Nm =:= "node-connect")) of
                    true -> "net";
                    false -> nil
                end;
                112 -> case ((Nm =:= "print") orelse (Nm =:= "print-err")) of
                    true -> "io";
                    false -> case (Nm =:= "pmap") of
                        true -> "actors";
                        false -> case ((Nm =:= "proc-spawn") orelse
                            (Nm =:= "proc-write") orelse
                            (Nm =:= "proc-read-line") orelse
                            (Nm =:= "proc-wait")) of
                            true -> "exec";
                            false -> nil
                        end
                    end
                end;
                114 -> case (Nm =:= "read-line") of
                    true -> "io";
                    false -> case (Nm =:= "read-file") of
                        true -> "fs-ro";
                        false -> case ((Nm =:= "recv") orelse (Nm =:= "recv-timeout")) of
                            true -> "actors";
                            false -> nil
                        end
                    end
                end;
                115 -> case ((Nm =:= "sys-argv") orelse (Nm =:= "sys-time-ns") orelse (Nm =:= "sys-wall-seconds")) of
                    true -> "io";
                    false -> case (Nm =:= "sys-fd-read-bytes") of
                        true -> "io+fs-ro";
                        false -> case (Nm =:= "sys-fd-write-bytes") of
                            true -> "io+fs-rw";
                            false -> case ((Nm =:= "sys-fd-read-ptr") orelse
                                (Nm =:= "sys-fd-read-exact-ptr") orelse
                                (Nm =:= "sys-fd-write-ptr")) of
                                true -> "io+ffi";
                                false -> case ((Nm =:= "sys-stat") orelse
                                    (Nm =:= "sys-readdir") orelse
                                    (Nm =:= "sys-lstat") orelse
                                    (Nm =:= "sys-readlink") orelse
                                    (Nm =:= "sys-getcwd") orelse
                                    (Nm =:= "sys-random-bytes") orelse
                                    (Nm =:= "secret-slot-random")) of
                                    true -> "fs-ro";
                                    false -> case (Nm =:= "secret-slot-from-ffi") of
                                        true -> "ffi";
                                        false -> case ((Nm =:= "sys-mkdir") orelse (Nm =:= "sys-rename") orelse (Nm =:= "sys-unlink")) of
                                            true -> "fs-rw";
                                            false -> case (Nm =:= "sys-exec") of
                                                true -> "exec";
                                                false -> case ((Nm =:= "spawn") orelse (Nm =:= "self") orelse (Nm =:= "send")) of
                                                    true -> "actors";
                                                    false -> case ((Nm =:= "shm-ring-attach") orelse (Nm =:= "shm-ring-call") orelse (Nm =:= "shm-ring-close")) of
                                                        true -> "net";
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
                end;
                117 -> case ((Nm =:= "unix-listen") orelse
                    (Nm =:= "unix-accept") orelse
                    (Nm =:= "unix-connect") orelse
                    (Nm =:= "unix-read-line") orelse
                    (Nm =:= "unix-read-line-bounded") orelse
                    (Nm =:= "unix-write") orelse
                    (Nm =:= "unix-write-bounded") orelse
                    (Nm =:= "unix-close")) of
                    true -> "net";
                    false -> case ((Nm =:= "uring-probe") orelse
                        (Nm =:= "uring-batch-pread-u8") orelse
                        (Nm =:= "uring-open") orelse
                        (Nm =:= "uring-close") orelse
                        (Nm =:= "uring-ring-pread-u8")) of
                        true -> "fs-ro";
                        false -> case ((Nm =:= "uring-batch-pwrite-sync") orelse (Nm =:= "uring-ring-pwrite-sync")) of
                            true -> "fs-rw";
                            false -> nil
                        end
                    end
                end;
                119 -> case (Nm =:= "write-file") of
                    true -> "fs-rw";
                    false -> case (Nm =:= "write-stdout") of
                        true -> "io";
                        false -> nil
                    end
                end;
                120 -> case (Nm =:= "xa-try") of
                    true -> "try";
                    false -> case (Nm =:= "xa-write-elf-raw") of
                        true -> "fs-rw";
                        false -> case ((Nm =:= "xa-jit-call") orelse
                            (Nm =:= "xa-jit-sandbox") orelse
                            (Nm =:= "xa-jit-sandbox-stats") orelse
                            (Nm =:= "xa-jit-sandbox-isolated")) of
                            true -> "jit";
                            false -> nil
                        end
                    end
                end;
                _ -> nil
            end
    end.

%% Literal stdio fd test for a raw-fd byte builtin call: the first argument is the fixnum 0, 1 or 2.
xa_op_stdio_fd_lit_p(Args) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            begin
                A = al_car(Args),
                (is_number(A) andalso (not is_float(A)) andalso ((A =:= 0) orelse (A =:= 1) orelse (A =:= 2)))
            end;
        false -> nil
    end.

%% Whether `(nm . args)` is a `sys-fd-read-bytes` / `sys-fd-write-bytes` call on a literal stdin, stdout or stderr fd.
xa_op_stdio_fd_call_p(Nm, Args) ->
    case ((Nm =:= "sys-fd-read-bytes") orelse (Nm =:= "sys-fd-write-bytes")) of
        true ->
            xa_op_stdio_fd_lit_p(Args);
        false -> nil
    end.

%% Call-site capability of builtin `hname0` on `args`: a raw-fd byte call on a literal stdio fd needs only `io`; any other
%% call or first-class reference keeps `xa-op-required-cap` (`io+fs-ro` / `io+fs-rw` contain `io`, so -O2 only weakens it).
xa_op_call_required_cap(Hname0, Args) ->
    case al_truthy(xa_op_stdio_fd_call_p(xa_bi_name(Hname0), Args)) of
        true -> "io";
        false -> xa_op_required_cap(Hname0)
    end.

%% A sandbox can never be granted "jit" or "ffi" (both escape sandbox containment), nor an unknown or internal composite
%% token (`io+ffi`): only the single capability names the Tier-1 runtime parser (rt_sb_parse_cap_tok) grants survive.
% -spec xa_caps_drop_jit(xa_comp_ana_str_list(), xa_comp_ana_str_list()) -> xa_comp_ana_str_list().
xa_caps_drop_jit(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Xs) =:= "jit") orelse
            (al_car(Xs) =:= "ffi") orelse
            (not al_truthy(xa_cap_name_valid_p(al_car(Xs))))) of
            true -> xa_caps_drop_jit(al_cdr(Xs), Acc);
            false -> xa_caps_drop_jit(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Checks whether a required capability is granted by an allowlist, including hierarchy rules (`fs` implies
%% `fs-ro`/`fs-rw`). A composite requirement (`io+ffi`, `io+fs-ro`, `io+fs-rw`) is always split into its parts first, so a
%% literal composite token in a caller-supplied allowlist (an `xa-jit-sandbox` caps string) never grants it.
% -spec xa_cap_allowed_p(string(), xa_comp_ana_str_list()) -> boolean().
xa_cap_allowed_p(Reqcap, AllowedList) ->
    case (Reqcap =:= "io+ffi") of
        true -> case al_truthy(xa_str_in_list_p("io", AllowedList)) of
            true ->
                xa_str_in_list_p("ffi", AllowedList);
            false -> nil
        end;
        false -> case (Reqcap =:= "io+fs-ro") of
            true -> case al_truthy(xa_str_in_list_p("io", AllowedList)) of
                true ->
                    case xa_str_in_list_p("fs-ro", AllowedList) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xa_str_in_list_p("fs", AllowedList) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_str_in_list_p("fs-rw", AllowedList)
                            end
                    end;
                false -> nil
            end;
            false -> case (Reqcap =:= "io+fs-rw") of
                true -> case al_truthy(xa_str_in_list_p("io", AllowedList)) of
                    true ->
                        case xa_str_in_list_p("fs-rw", AllowedList) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xa_str_in_list_p("fs", AllowedList)
                        end;
                    false -> nil
                end;
                false -> case al_truthy(xa_str_in_list_p(Reqcap, AllowedList)) of
                    true -> true;
                    false -> case (Reqcap =:= "fs-ro") of
                        true -> case xa_str_in_list_p("fs", AllowedList) of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                xa_str_in_list_p("fs-rw", AllowedList)
                        end;
                        false -> case (Reqcap =:= "fs-rw") of
                            true -> xa_str_in_list_p("fs", AllowedList);
                            false -> case (Reqcap =:= "fs") of
                                true ->
                                    case al_truthy(xa_str_in_list_p("fs-ro", AllowedList)) of
                                        true ->
                                            xa_str_in_list_p("fs-rw", AllowedList);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tail-recursive splitter breaking a comma-delimited `--caps` string into non-empty capability tokens.
% -spec xa_split_comma_loop(string(), integer(), integer(), integer(), xa_comp_ana_str_list()) -> xa_comp_ana_str_list().
xa_split_comma_loop(S, N, Start, I, Acc) ->
    case (I >= N) of
        true -> Part = al_sub(S, Start, N),
        case (al_len(Part) > 0) of
            true -> lists:reverse(al_cons(Part, Acc));
            false -> lists:reverse(Acc)
        end;
        false -> case (al_at(S, I) =:= 44) of
            true -> Part_1 = al_sub(S, Start, I),
            Nacc = case (al_len(Part_1) > 0) of
                true -> al_cons(Part_1, Acc);
                false -> Acc
            end,
            xa_split_comma_loop(S, N, (I + 1), (I + 1), Nacc);
            false -> xa_split_comma_loop(S, N, Start, (I + 1), Acc)
        end
    end.

%% Splits a comma-separated capability specification string into a list of capability names.
% -spec xa_split_comma(string()) -> xa_comp_ana_str_list().
xa_split_comma(S) ->
    xa_split_comma_loop(S, al_len(S), 0, 0, nil).

%% Converts a list of capability symbols or strings into plain strings.
% -spec xa_caps_to_strs(any(), xa_comp_ana_str_list()) -> xa_comp_ana_str_list().
xa_caps_to_strs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            S = case is_list(X) of
                true -> X;
                false -> al_str(X)
            end,
            xa_caps_to_strs(al_cdr(Xs), al_cons(S, Acc))
    end.

%% Parses a `--caps` flag (`all`/`*` -> nil unchecked, `none`/`""` -> `(t)`, or allowlist `(t . caps)`).
xa_parse_caps_spec(Caps) ->
    case (Caps =:= nil orelse Caps =:= []) of
        true -> [true];
        false -> case (is_list(Caps) orelse is_atom(Caps)) of
            true -> S = case is_list(Caps) of
                true -> Caps;
                false -> al_str(Caps)
            end,
            case ((S =:= "all") orelse (S =:= "*")) of
                true -> nil;
                false -> case ((S =:= "") orelse (S =:= "none")) of
                    true -> [true];
                    false -> al_cons(true, xa_split_comma(S))
                end
            end;
            false -> case (is_list(Caps) andalso Caps =/= []) of
                true -> Lst = xa_caps_to_strs(Caps, nil),
                case ((is_list(Lst) andalso Lst =/= []) andalso al_null(al_cdr(Lst))) of
                    true ->
                        S0 = al_car(Lst),
                        case ((S0 =:= "all") orelse (S0 =:= "*")) of
                            true -> nil;
                            false -> case ((S0 =:= "") orelse (S0 =:= "none")) of
                                true -> [true];
                                false -> al_cons(true, Lst)
                            end
                        end;
                    false -> al_cons(true, Lst)
                end;
                false -> [true]
            end
        end
    end.

%% "all" / "*" parse to nil (= no static checks); for a sandbox they become an explicit allow-list that
%% still omits "jit", so the static check rejects xa-jit-call / xa-jit-sandbox(-stats) under every caps value.
%% The defmacro expander's `xa-macro-scratch-caps` also grants nothing but tags the spec (car `'xa-macro-scratch`).
xa_sandbox_caps_spec(Caps) ->
    case al_truthy(xa_macro_scratch_caps_p(Caps)) of
        true -> ['xa-macro-scratch'];
        false ->
            Cspec = xa_parse_caps_spec(Caps),
            case (Cspec =:= nil orelse Cspec =:= []) of
                true -> [true | ["io", "fs-ro", "fs", "net", "exec", "actors", "try"]];
                false -> al_cons(true, xa_caps_drop_jit(al_cdr(Cspec), nil))
            end
    end.

%% Unforgeable compiler-private sentinel closure for defmacro scratch sandbox compiles (never exported).
% local
xa_macro_scratch_sentinel() ->
    nil.

%% Returns the unforgeable compiler-private sentinel closure for defmacro scratch sandboxes: the runtime treats
%% non-string/non-list caps as "none" (zero capabilities), and untrusted callers cannot forge `eq` identity with it.
xa_macro_scratch_caps() ->
    fun xa_macro_scratch_sentinel/0.

%% Recognizes `xa-macro-scratch-caps` by exact static closure pointer identity (`eq`).
xa_macro_scratch_caps_p(Caps) ->
    (Caps =:= fun xa_macro_scratch_sentinel/0).

%% Extracts bound variable symbols from `let` bindings for lexical shadowing during static capability checking.
xa_cap_let_names(Bnds, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_cap_let_names(al_cdr(Bnds), al_cons(xa_mac_bnd_var(al_car(Bnds)), Acc))
    end.

%% Queues `let*` initializer RHSs with incrementally shadowed lexical scope for static capability checking.
xa_cap_push_letstar(Bnds, Bnd, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(Bnd, Stk);
        false ->
            B = al_car(Bnds),
            Item = al_cons(al_nth(1, B), Bnd),
            Nbnd = xa_avl_put(al_str(xa_mac_bnd_var(B)), true, Bnd),
            xa_cap_push_letstar(al_cdr(Bnds), Nbnd, al_cons(Item, Stk))
    end.

%% True when symbol `nm` is shadowed by a lexical binding, module function, or `extern-c` declaration.
%% Internal builtin aliases (`__xa_b_*`) are never shadowed and always check their underlying builtin capability.
% local
xa_cap_shadowed_p(Nm, Bnd, Exts, Funs) ->
    ((not al_truthy(xa_bi_alias_p(Nm))) andalso
        ((not al_null(xa_sb_has_p(Nm, Bnd))) orelse
            (not al_null(xa_sb_has_p(Nm, Funs))) orelse
            (not al_null(xa_extern_c_p(Nm, Exts))))).

%% Static `--caps` checker step for `let`: checks RHSs in outer scope and body with bound names shadowing builtins.
xa_cap_check_let(Args, Bnd, Rem, Allowed, Exts, Funs, Fnname) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> xa_cap_check_loop(Rem, Allowed, Exts, Funs, Fnname);
        false ->
            Bnds = al_car(Args),
            Body = al_cdr(Args),
            S1 = xa_push_let_rhss(Bnds, Bnd, Rem),
            Bnames = xa_cap_let_names(Bnds, nil),
            Nbnd = xa_sym_set_add_list(Bnames, Bnd),
            S2 = xa_push_exprs_with(Nbnd, S1, Body),
            xa_cap_check_loop(S2, Allowed, Exts, Funs, Fnname)
    end.

%% Static `--caps` checker step for `let*` propagating lexical shadowing across sequential bindings.
xa_cap_check_letstar(Args, Bnd, Rem, Allowed, Exts, Funs, Fnname) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> xa_cap_check_loop(Rem, Allowed, Exts, Funs, Fnname);
        false ->
            Bnds = al_car(Args),
            Body = al_cdr(Args),
            Res = xa_cap_push_letstar(Bnds, Bnd, Rem),
            Nbnd = al_car(Res),
            S1 = al_cdr(Res),
            S2 = xa_push_exprs_with(Nbnd, S1, Body),
            xa_cap_check_loop(S2, Allowed, Exts, Funs, Fnname)
    end.

%% Static `--caps` checker step for `mv-let`, shadowing bound variables inside the body.
xa_cap_check_mvlet(Args, Bnd, Rem, Allowed, Exts, Funs, Fnname) ->
    case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
        true -> xa_cap_check_loop(Rem, Allowed, Exts, Funs, Fnname);
        false ->
            Vars = xa_pure_param_names(al_car(Args), nil),
            Prod = al_nth(1, Args),
            Body = al_cdr(al_cdr(Args)),
            S1 = al_cons(al_cons(Prod, Bnd), Rem),
            Nbnd = xa_sym_set_add_list(Vars, Bnd),
            S2 = xa_push_exprs_with(Nbnd, S1, Body),
            xa_cap_check_loop(S2, Allowed, Exts, Funs, Fnname)
    end.

%% Static `--caps` checker step for `lambda`, shadowing parameter names inside the body.
xa_cap_check_lambda(Args, Bnd, Rem, Allowed, Exts, Funs, Fnname) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> xa_cap_check_loop(Rem, Allowed, Exts, Funs, Fnname);
        false ->
            Lh = xa_parse_lambda_hdr(Args),
            Ps = al_nth(1, Lh),
            Body = al_nth(4, Lh),
            Nbnd = xa_sym_set_add_list(Ps, Bnd),
            S1 = xa_push_exprs_with(Nbnd, Rem, Body),
            xa_cap_check_loop(S1, Allowed, Exts, Funs, Fnname)
    end.

%% Per-special-form dispatcher for static `--caps` verification; checks call heads as value/op references.
xa_cap_check_form(Hd, Hname, Args, Bnd, Rem, Allowed, Exts, Funs, Fnname) ->
    case ((Hname =:= "quote") orelse (Hname =:= "__xa_vec_lit")) of
        true -> xa_cap_check_loop(Rem, Allowed, Exts, Funs, Fnname);
        false -> case (Hname =:= "let") of
            true -> xa_cap_check_let(Args, Bnd, Rem, Allowed, Exts, Funs, Fnname);
            false -> case (Hname =:= "let*") of
                true -> xa_cap_check_letstar(Args, Bnd, Rem, Allowed, Exts, Funs, Fnname);
                false -> case (Hname =:= "mv-let") of
                    true -> xa_cap_check_mvlet(Args, Bnd, Rem, Allowed, Exts, Funs, Fnname);
                    false -> case (Hname =:= "lambda") of
                        true -> xa_cap_check_lambda(Args, Bnd, Rem, Allowed, Exts, Funs, Fnname);
                        false -> case (Hname =:= "cond") of
                            true -> xa_cap_check_loop(xa_push_cond_clauses(Args, Bnd, Rem), Allowed, Exts, Funs, Fnname);
                            false -> case (Hname =:= "case") of
                                true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_cap_check_loop(Rem, Allowed, Exts, Funs, Fnname);
                                    false ->
                                        S1 = al_cons(al_cons(al_car(Args), Bnd), Rem),
                                        xa_cap_check_loop(xa_push_case_clauses(al_cdr(Args), Bnd, S1), Allowed, Exts, Funs, Fnname)
                                end;
                                false -> case (Hname =:= "__xa_setq") of
                                    true -> case al_pairp(al_cdr(Args)) of
                                        true -> xa_cap_check_loop(al_cons(al_cons(al_nth(1, Args), Bnd), Rem), Allowed, Exts, Funs, Fnname);
                                        false -> xa_cap_check_loop(Rem, Allowed, Exts, Funs, Fnname)
                                    end;
                                    false -> case (Hname =:= "__xa_uniq") of
                                        true -> xa_cap_check_loop(
                                            xa_push_exprs_with(
                                                Bnd,
                                                Rem,
                                                case al_pairp(al_cdr(Args)) of
                                                    true -> [al_nth(1, Args)];
                                                    false -> nil
                                                end
                                            ),
                                            Allowed,
                                            Exts,
                                            Funs,
                                            Fnname
                                        );
                                        false -> case ((Hname =:= "if") orelse
                                            (Hname =:= "and") orelse
                                            (Hname =:= "or") orelse
                                            (Hname =:= "progn") orelse
                                            (Hname =:= "__xa_while") orelse
                                            (Hname =:= "catch-return") orelse
                                            (Hname =:= "return-val") orelse
                                            (Hname =:= "values") orelse
                                            (Hname =:= "with-arena")) of
                                            true -> xa_cap_check_loop(xa_push_exprs_with(Bnd, Rem, Args), Allowed, Exts, Funs, Fnname);
                                            false -> case (al_truthy(xa_op_stdio_fd_call_p(xa_bi_name(Hname), Args)) andalso
                                                (not al_truthy(xa_cap_shadowed_p(Hname, Bnd, Exts, Funs)))) of
                                                true -> case al_truthy(xa_cap_allowed_p("io", Allowed)) of
                                                    true -> xa_cap_check_loop(xa_push_exprs_with(Bnd, Rem, Args), Allowed, Exts, Funs, Fnname);
                                                    false -> error(("Capability error in " ++ (Fnname ++ (": " ++ (Hname ++ " requires capability io")))))
                                                end;
                                                false -> S1_1 = xa_push_exprs_with(Bnd, Rem, Args),
                                                xa_cap_check_loop(al_cons(al_cons(Hd, Bnd), S1_1), Allowed, Exts, Funs, Fnname)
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

%% Explicit-stack static `--caps` verifier rejecting any unshadowed reference to a builtin lacking its capability.
%% A name bound by a lexical binding (`bnd`), a module function (`funs`), or an `(extern-c ...)` of this module (`exts`)
%% shadows the builtin of the same name (except `__xa_b_*` aliases): `xa-check-caps-mod` already gates `extern-c` on `ffi`.
xa_cap_check_loop(Stk, Allowed, Exts, Funs, Fnname) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Top),
            Bnd = al_cdr(Top),
            case is_atom(Expr) of
                true -> Nm = al_str(Expr),
                case (not al_truthy(xa_cap_shadowed_p(Nm, Bnd, Exts, Funs))) of
                    true ->
                        Rc = xa_op_required_cap(Nm),
                        case ((not (Rc =:= nil orelse Rc =:= [])) andalso al_null(xa_cap_allowed_p(Rc, Allowed))) of
                            true -> error(("Capability error in " ++ (Fnname ++ (": " ++ (Nm ++ (" requires capability " ++ Rc))))));
                            false -> xa_cap_check_loop(Rem, Allowed, Exts, Funs, Fnname)
                        end;
                    false -> xa_cap_check_loop(Rem, Allowed, Exts, Funs, Fnname)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_cap_check_loop(Rem, Allowed, Exts, Funs, Fnname);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case is_atom(Hd) of
                        true -> xa_cap_check_form(Hd, al_str(Hd), Args, Bnd, Rem, Allowed, Exts, Funs, Fnname);
                        false -> xa_cap_check_loop(xa_push_exprs_with(Bnd, Rem, Expr), Allowed, Exts, Funs, Fnname)
                    end
                end
            end
    end.

%% Runs static `--caps` verification across every compiled function body in the module.
xa_cap_check_funs(Names, Funs, Allowed, Exts) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false ->
            Fname = al_car(Names),
            Hit = xa_sb_get(Fname, Funs),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_cap_check_funs(al_cdr(Names), Funs, Allowed, Exts);
                false ->
                    Frec = al_cdr(Hit),
                    Params = al_nth(2, Frec),
                    Body = al_nth(3, Frec),
                    Bnd0 = xa_sym_set_add_list(Params, nil),
                    Stk0 = xa_push_exprs_with(Bnd0, nil, Body),
                    Ok = xa_cap_check_loop(Stk0, Allowed, Exts, Funs, Fname),
                    case al_truthy(Ok) of
                        true -> xa_cap_check_funs(al_cdr(Names), Funs, Allowed, Exts);
                        false -> nil
                    end
            end
    end.

%% Compute an allowlist of all non-denied capabilities from a target `deny-mask` (10-bit mask 0..1023).
xa_caps_from_deny_mask(DenyMask) ->
    xa_mask_to_caps((1023 band (1023 bxor DenyMask))).

%% Return the target-level capability deny mask enforced on mod. Static zero-libc ELF builds allow PAL-backed
%% `!ffi` raw-buffer/FD builtins (while `extern-c` / `export-c` remain strictly gated on `--out-obj` / `--lib`).
xa_caps_eff_deny_mask(Mod) ->
    xa_tgt_caps_deny(xa_cmod_target_desc(Mod)).

%% Module-level static `--caps`, target-denied capability, and FFI validation gate. Target denial walks every function
%% body and the top-level forms for builtin references the target denies: declared capabilities alone are not enough,
%% since a denied builtin passed as a value to a callee that never invokes it (an effect-polymorphic `!e` or typed
%% `!ffi` callback parameter) adds no capability to the caller yet still links its runtime closure.
xa_check_caps_mod(Mod) ->
    _Fok = xa_ffi_validate_mod(Mod),
    EffDeny = xa_caps_eff_deny_mask(Mod),
    Tt0 = xa_cmod_typtbl(Mod),
    Exts = case (Tt0 =:= nil orelse Tt0 =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt0))
    end,
    _Tok = case (EffDeny =:= 0) of
        true -> true;
        false ->
            Tallow = xa_caps_from_deny_mask(EffDeny),
            _T1 = xa_cap_check_funs(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod), Tallow, Exts),
            _T2 = xa_cap_check_loop(
                xa_push_exprs_with(nil, nil, xa_cmod_xcmtops(Mod)),
                Tallow,
                Exts,
                xa_cmod_xcmfuns(Mod),
                "<top-level>"
            ),
            true
    end,
    Cspec = xa_cmod_caps(Mod),
    case (Cspec =:= nil orelse Cspec =:= []) of
        true -> Mod;
        false ->
            Allowed = al_cdr(Cspec),
            Tfn = xa_cmod_trace_fn(Mod),
            Ffi = xa_cmod_ffi(Mod),
            HasExts = ((is_list(Ffi) andalso Ffi =/= []) andalso (not al_null(al_car(Ffi)))),
            case ((not (Tfn =:= nil orelse Tfn =:= [])) andalso al_null(xa_cap_allowed_p("io", Allowed))) of
                true -> error("Capability error: --trace requires capability io");
                false -> case (al_truthy(HasExts) andalso al_null(xa_cap_allowed_p("ffi", Allowed))) of
                    true -> error("Capability error: extern-c requires capability ffi");
                    false -> Ok1 = xa_cap_check_funs(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod), Allowed, Exts),
                    Ok2 = xa_cap_check_loop(
                        xa_push_exprs_with(nil, nil, xa_cmod_xcmtops(Mod)),
                        Allowed,
                        Exts,
                        xa_cmod_xcmfuns(Mod),
                        "<top-level>"
                    ),
                    case (al_truthy(Ok1) andalso al_truthy(Ok2)) of
                        true -> Mod;
                        false -> Mod
                    end
                end
            end
    end.

%% Pushes all test and body forms of `cond` clauses onto a flat analysis stack.
xa_leaf_cond_push(Cls, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            xa_leaf_cond_push(al_cdr(Cls), xa_rev_prepend(Cl, Stk))
    end.

%% Detects quoted pairs/vectors/maps whose static construction disqualifies a function from simple AST inlining.
xa_inline_compound_quote_p(Args) ->
    ((is_list(Args) andalso Args =/= []) andalso
        (al_pairp(al_car(Args)) orelse al_vecp(al_car(Args)) orelse is_map(al_car(Args)))).

%% Pushes `case` clause bodies onto the reachability/reference scan stack while skipping datum keys.
xa_ref_scan_push_case(Cls, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            xa_ref_scan_push_case(al_cdr(Cls), xa_rev_prepend(al_cdr(Cl), Stk))
    end.

%% Explicit-stack reachability scanner finding all defined functions referenced by an expression or function body.
xa_ref_scan_loop(Stk, Funs, Vis, Work) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Vis, Work);
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(Expr) of
                true -> xa_ref_scan_sym(al_str(Expr), Rem, Funs, Vis, Work);
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_ref_scan_loop(Rem, Funs, Vis, Work);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_ref_scan_loop(xa_rev_prepend(Expr, Rem), Funs, Vis, Work);
                        false ->
                            Hname = al_str(Hd),
                            case ((Hname =:= "quote") orelse (Hname =:= "__xa_vec_lit")) of
                                true -> xa_ref_scan_loop(Rem, Funs, Vis, Work);
                                false -> case ((Hname =:= "__xa_ffi_cb") andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    is_list(al_car(Args))) of
                                    true -> xa_ref_scan_sym(al_car(Args), Rem, Funs, Vis, Work);
                                    false -> case (Hname =:= "__xa_uniq") of
                                        true -> xa_ref_scan_loop(
                                            case al_pairp(al_cdr(Args)) of
                                                true -> al_cons(al_nth(1, Args), Rem);
                                                false -> Rem
                                            end,
                                            Funs,
                                            Vis,
                                            Work
                                        );
                                        false -> case (Hname =:= "case") of
                                            true -> xa_ref_scan_loop(al_cons(al_car(Args), xa_ref_scan_push_case(al_cdr(Args), Rem)), Funs, Vis, Work);
                                            false -> case ((Hname =:= "let") orelse (Hname =:= "let*")) of
                                                true -> xa_ref_scan_let(Args, Rem, Funs, Vis, Work);
                                                false -> case (Hname =:= "mv-let") of
                                                    true -> xa_ref_scan_loop(xa_rev_prepend(al_cdr(Args), Rem), Funs, Vis, Work);
                                                    false -> case (Hname =:= "lambda") of
                                                        true -> xa_ref_scan_loop(xa_rev_prepend(al_nth(4, xa_parse_lambda_hdr(Args)), Rem), Funs, Vis, Work);
                                                        false -> case (Hname =:= "cond") of
                                                            true -> xa_ref_scan_loop(xa_leaf_cond_push(Args, Rem), Funs, Vis, Work);
                                                            false -> S1 = xa_rev_prepend(Args, Rem),
                                                            xa_ref_scan_sym(Hname, S1, Funs, Vis, Work)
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

%% Queues `let`/`let*` RHSs and body forms during tree-shaking reference scanning.
xa_ref_scan_let(Args, Rem, Funs, Vis, Work) ->
    Bnds = al_car(Args),
    Body = al_cdr(Args),
    S1 = xa_push_mc_rhss(Bnds, Rem),
    xa_ref_scan_loop(xa_rev_prepend(Body, S1), Funs, Vis, Work).

%% Marks a referenced defined function visited and enqueues it onto the tree-shaking BFS worklist.
xa_ref_scan_sym(Nm, Rem, Funs, Vis, Work) ->
    case al_null(xa_sb_has_p(Nm, Funs)) of
        true -> xa_ref_scan_loop(Rem, Funs, Vis, Work);
        false -> case al_truthy(xa_sb_has_p(Nm, Vis)) of
            true -> xa_ref_scan_loop(Rem, Funs, Vis, Work);
            false -> Nvis = xa_sb_put(Nm, true, Vis),
            xa_ref_scan_loop(Rem, Funs, Nvis, al_cons(Nm, Work))
        end
    end.

%% BFS reachability closure over the module call graph for dead-function elimination (tree shaking).
xa_shake_bfs_loop(Work, Funs, Vis) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Vis;
        false ->
            Fname = al_car(Work),
            Rem = al_cdr(Work),
            Frec = xa_sb_get_val(Fname, Funs),
            case (Frec =:= nil orelse Frec =:= []) of
                true -> xa_shake_bfs_loop(Rem, Funs, Vis);
                false ->
                    Body = al_nth(3, Frec),
                    Res = xa_ref_scan_loop(Body, Funs, Vis, Rem),
                    xa_shake_bfs_loop(al_cdr(Res), Funs, al_car(Res))
            end
    end.

%% Seeds the tree-shaking visited set and BFS queue with root function names present in `funs`.
xa_shake_seed_names(Names, Funs, Vis, Work) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Vis, Work);
        false ->
            Nm = al_car(Names),
            case al_null(xa_sb_has_p(Nm, Funs)) of
                true -> xa_shake_seed_names(al_cdr(Names), Funs, Vis, Work);
                false -> case al_truthy(xa_sb_has_p(Nm, Vis)) of
                    true -> xa_shake_seed_names(al_cdr(Names), Funs, Vis, Work);
                    false -> Nvis = xa_sb_put(Nm, true, Vis),
                    xa_shake_seed_names(al_cdr(Names), Funs, Nvis, al_cons(Nm, Work))
                end
            end
    end.

%% Collects all non-`defun-local` functions as default roots when no explicit `(export ...)` list is given.
xa_shake_collect_pub(Names, Locs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            Hit = xa_sb_get(Nm, Locs),
            case (al_null((Hit =:= nil orelse Hit =:= [])) andalso al_truthy(al_cdr(Hit))) of
                true -> xa_shake_collect_pub(al_cdr(Names), Locs, Acc);
                false -> xa_shake_collect_pub(al_cdr(Names), Locs, al_cons(Nm, Acc))
            end
    end.

%% Filters `xcmfunord` down to reachable functions while preserving original deterministic emission order.
xa_shake_filter_ord(Names, Vis, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            case al_truthy(xa_sb_has_p(Nm, Vis)) of
                true -> xa_shake_filter_ord(al_cdr(Names), Vis, al_cons(Nm, Acc));
                false -> xa_shake_filter_ord(al_cdr(Names), Vis, Acc)
            end
    end.

%% Tree-shaking pass pruning unreachable functions from `xcmfunord` while keeping exports, top-levels, and
%% runtime/trace stdlib hooks.
xa_shake_mod_opts(Mod, Force, IncludeStdRoots) ->
    Exps = xa_cmod_xcmexports(Mod),
    case ((Exps =:= nil orelse Exps =:= []) andalso (Force =:= nil orelse Force =:= [])) of
        true -> Mod;
        false ->
            Funs = xa_cmod_xcmfuns(Mod),
            Stds0 = case al_truthy(IncludeStdRoots) of
                true ->
                    [
                        "xa-std-parse-lisp",
                        "xa-std-format-sexp",
                        "xa-std-format-program",
                        "xa-std-sort-keys",
                        "xa-std-f64-parse"
                    ];
                false -> nil
            end,
            Tfn = xa_cmod_trace_fn(Mod),
            Stds1 = case ((not (Tfn =:= nil orelse Tfn =:= [])) andalso (al_len(Tfn) > 0)) of
                true -> al_cons("xa-std-json-str", Stds0);
                false -> Stds0
            end,
            Stds = xa_append_fast(xa_tgx_keep(Mod), Stds1),
            R0 = xa_shake_seed_names(Stds, Funs, nil, nil),
            Roots = Exps,
            case (Roots =:= nil orelse Roots =:= []) of
                true -> xa_shake_mod_pub(Mod, R0);
                false -> xa_shake_mod_finish(Mod, Roots, R0)
            end
    end.

%% Default tree-shaking entry point including mandatory stdlib runtime hooks (`parse-lisp`, `format-*`,
%% `sort-keys`, `f64-parse`).
xa_shake_mod(Mod, Force) ->
    xa_shake_mod_opts(Mod, Force, true).

%% Finishes tree shaking using all public (non-local) functions as roots when no explicit exports exist.
xa_shake_mod_pub(Mod, R0) ->
    Pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(Mod), xa_cmod_xcmlocals(Mod), nil),
    xa_shake_mod_finish(Mod, Pubs, R0).

%% Runs BFS reachability from root names plus top-level forms and installs the pruned `xcmfunord` in `xa-cmod`.
xa_shake_mod_finish(Mod, Roots, R0) ->
    Funs = xa_cmod_xcmfuns(Mod),
    R1 = xa_shake_seed_names(Roots, Funs, al_car(R0), al_cdr(R0)),
    R2 = xa_ref_scan_loop(xa_cmod_xcmtops(Mod), Funs, al_car(R1), al_cdr(R1)),
    Vis = xa_shake_bfs_loop(al_cdr(R2), Funs, al_car(R2)),
    Kept = xa_shake_filter_ord(xa_cmod_xcmfunord(Mod), Vis, nil),
    V = al_cdr(al_cdr(al_cdr(Mod))),
    xa_cmod_with_v(Mod, al_put(V, 1, Kept)).

%% Identifies expressions statically guaranteed to evaluate to a 61-bit tagged fixnum (literals and
%% unshadowed fixnum builtins).
xa_static_fix_expr_p(Expr, Pfix, Funs) ->
    case is_number(Expr) of
        true -> xa_fixnum_fits(Expr);
        false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
            true -> nil;
            false -> Hd = al_car(Expr),
            case al_null(is_atom(Hd)) of
                true -> nil;
                false ->
                    Hn = al_str(Hd),
                    case ((not al_null(xa_sb_has_p(Hn, Pfix))) orelse al_truthy(xa_sb_has_p(Hn, Funs))) of
                        true -> nil;
                        false ->
                            case xa_word_pure2_p(Hn) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_str_in(
                                        Hn,
                                        "fx+",
                                        "fx-",
                                        "fx*",
                                        "fx/",
                                        "fxmod",
                                        "fxand",
                                        "fxor",
                                        "fxxor",
                                        "fxshl",
                                        "fxshr",
                                        "string-length",
                                        "char-code",
                                        "char-code-at",
                                        "byte",
                                        "length",
                                        "len",
                                        "vec-len",
                                        "map-len",
                                        "string-find",
                                        "bytes-skip-ws",
                                        "bytes-scan-atom",
                                        "bytes-find-byte",
                                        "bytes-crc32c",
                                        "bytes-find-html-special",
                                        "crc32c-str",
                                        "crc32c-u8-vec",
                                        "crc32-ieee-str",
                                        "crc32-ieee-u8-vec",
                                        "adler32-update",
                                        "adler32-combine",
                                        "slice-len",
                                        "slice-ref",
                                        "f64-vec-len",
                                        "i64-vec-len",
                                        "f32-vec-len",
                                        "i64-popcnt",
                                        "i64-ctz",
                                        "i64-clz",
                                        "i32-vec-len",
                                        "i32-vec-ref",
                                        "u8-vec-len",
                                        "u8-vec-ref",
                                        "u8-vec-sum"
                                    )
                            end
                    end
            end
        end
    end.

%% Identifies runtime-invoked stdlib hook functions excluded from internal fixnum-parameter specialization.
xa_fp_std_hook_p(Fn) ->
    ((Fn =:= "xa-std-parse-lisp") orelse
        (Fn =:= "xa-std-format-sexp") orelse
        (Fn =:= "xa-std-sort-keys") orelse
        (Fn =:= "xa-std-format-program") orelse
        (Fn =:= "xa-std-f64-parse")).

%% Decides whether a function has closed call sites (local or unexported in whole-program build) eligible
%% for fixparam inference.
xa_fp_can_seed_p(Fn, Mod, Hasexps, Expset) ->
    case (al_truthy(Hasexps) andalso al_null(al_null(xa_sb_has_p(Fn, Expset)))) of
        true -> nil;
        false ->
            Lhit = xa_sb_get(Fn, xa_cmod_xcmlocals(Mod)),
            case (al_null((Lhit =:= nil orelse Lhit =:= [])) andalso al_truthy(al_cdr(Lhit))) of
                true -> true;
                false -> case (al_truthy(Hasexps) andalso (al_len(xa_cmod_xcmobjpfx(Mod)) =:= 0)) of
                    true -> case al_truthy(xa_fp_std_hook_p(Fn)) of
                        true -> nil;
                        false -> true
                    end;
                    false -> nil
                end
            end
    end.

%% Seeds candidate internal functions into the fixparam table with initial per-parameter flags (1 if
%% unmutated, 0 if mutated).
xa_fp_seed_locals(Names, Mod, Hasexps, Expset, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false ->
            Fn = al_car(Names),
            case al_null(xa_fp_can_seed_p(Fn, Mod, Hasexps, Expset)) of
                true -> xa_fp_seed_locals(al_cdr(Names), Mod, Hasexps, Expset, Tbl);
                false ->
                    Frec = xa_sb_get_val(Fn, xa_cmod_xcmfuns(Mod)),
                    Arity = al_nth(1, Frec),
                    case (Arity =:= 0) of
                        true -> xa_fp_seed_locals(al_cdr(Names), Mod, Hasexps, Expset, Tbl);
                        false ->
                            Body = al_nth(3, Frec),
                            Mres = xa_analyze_fn_body_with(al_nth(2, Frec), Body),
                            Mset = al_nth(2, Mres),
                            Flags = xa_fp_init_flags(al_nth(2, Frec), Mset, nil),
                            Ent = [0, 0, Flags],
                            xa_fp_seed_locals(al_cdr(Names), Mod, Hasexps, Expset, xa_sb_put(Fn, Ent, Tbl))
                    end
            end
    end.

%% Initializes per-parameter fixnum candidate flags to `1` for unmutated parameters and `0` for mutated ones.
xa_fp_init_flags(Params, Mset, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pn = al_str(al_car(Params)),
            case al_null(xa_sb_has_p(Pn, Mset)) of
                true -> xa_fp_init_flags(al_cdr(Params), Mset, al_cons(1, Acc));
                false -> xa_fp_init_flags(al_cdr(Params), Mset, al_cons(0, Acc))
            end
    end.

%% Checks whether a variable name is currently proven fixnum in the local `pfix` AVL map.
xa_fp_pfix_has_p(Nm, Pfix) ->
    Hit = xa_avl_get(Nm, Pfix),
    case al_null((Hit =:= nil orelse Hit =:= [])) of true -> al_cdr(Hit); false -> nil end.

%% Tests whether a call argument is statically a fixnum expression or a known fixnum local variable.
xa_fp_arg_fix_p(Expr, Pfix, Funs) ->
    case al_truthy(xa_static_fix_expr_p(Expr, Pfix, Funs)) of
        true -> true;
        false -> case is_atom(Expr) of
            true -> xa_fp_pfix_has_p(al_str(Expr), Pfix);
            false -> nil
        end
    end.

%% Intersects a call site's argument fixnum-ness with the callee's parameter flags (preserving self-passing
%% params in self-recursion).
xa_fp_merge_args(Args, Pnames, Flags, Isself, Pfix, Funs, Acc) ->
    case (Flags =:= nil orelse Flags =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Flg = al_car(Flags),
            case (Flg =:= 0) of
                true -> xa_fp_merge_args(al_cdr(Args), al_cdr(Pnames), al_cdr(Flags), Isself, Pfix, Funs, al_cons(0, Acc));
                false ->
                    A0 = al_car(Args),
                    Pn = al_car(Pnames),
                    case (al_truthy(Isself) andalso is_atom(A0) andalso (al_str(A0) =:= Pn)) of
                        true -> xa_fp_merge_args(al_cdr(Args), al_cdr(Pnames), al_cdr(Flags), Isself, Pfix, Funs, al_cons(1, Acc));
                        false -> case al_truthy(xa_fp_arg_fix_p(A0, Pfix, Funs)) of
                            true -> xa_fp_merge_args(al_cdr(Args), al_cdr(Pnames), al_cdr(Flags), Isself, Pfix, Funs, al_cons(1, Acc));
                            false -> xa_fp_merge_args(al_cdr(Args), al_cdr(Pnames), al_cdr(Flags), Isself, Pfix, Funs, al_cons(0, Acc))
                        end
                    end
            end
    end.

%% Marks a function as escaped (first-class value or arity mismatch) so none of its parameters are assumed fixnum.
xa_fp_mark_escape(Nm, Tbl) ->
    Ent = xa_sb_get_val(Nm, Tbl),
    case (Ent =:= nil orelse Ent =:= []) of
        true -> Tbl;
        false ->
            Nent = [al_car(Ent), 1, al_nth(2, Ent)],
            xa_sb_put(Nm, Nent, Tbl)
    end.

%% Records a direct call site against the fixparam table, intersecting argument fixnum proofs or marking
%% escape on arity mismatch.
xa_fp_record_call(Hname, Args, Curfn, Pfix, Mod, Tbl) ->
    Ent = xa_sb_get_val(Hname, Tbl),
    case (Ent =:= nil orelse Ent =:= []) of
        true -> Tbl;
        false -> case (al_nth(1, Ent) =:= 1) of
            true -> Tbl;
            false -> Funs = xa_cmod_xcmfuns(Mod),
            Frec = xa_sb_get_val(Hname, Funs),
            case (not (xa_list_len(Args) =:= al_nth(1, Frec))) of
                true -> xa_fp_mark_escape(Hname, Tbl);
                false ->
                    Pnames = xa_be_leaf_sp_ty_list(al_nth(2, Frec), nil),
                    Isself = (Hname =:= Curfn),
                    Nflags = xa_fp_merge_args(Args, Pnames, al_nth(2, Ent), Isself, Pfix, Funs, nil),
                    case ((al_car(Ent) =:= 1) andalso (Nflags =:= al_nth(2, Ent))) of
                        true -> Tbl;
                        false -> xa_sb_put(Hname, [1, 0, Nflags], Tbl)
                    end
            end
        end
    end.

%% Seeds a function's local `pfix` map from the previous pass's proven fixnum-parameter flags.
xa_fp_seed_pfix(Params, Flags, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Pn = al_str(al_car(Params)),
            Is1 = ((is_list(Flags) andalso Flags =/= []) andalso (al_car(Flags) =:= 1)),
            Rflags = case (is_list(Flags) andalso Flags =/= []) of
                true -> al_cdr(Flags);
                false -> nil
            end,
            xa_fp_seed_pfix(al_cdr(Params), Rflags, xa_avl_put(Pn, Is1, Acc))
    end.

%% Extends `pfix` for a `let` body with unmutated bindings whose RHS expressions are proven fixnums.
xa_fp_let_body_pfix(Bnds, Outerpfix, Mset, Funs, Npfix) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Npfix;
        false ->
            B = al_car(Bnds),
            Vn = al_str(al_car(B)),
            Rhs = al_nth(1, B),
            case (al_null(xa_sb_has_p(Vn, Mset)) andalso al_truthy(xa_fp_arg_fix_p(Rhs, Outerpfix, Funs))) of
                true -> xa_fp_let_body_pfix(al_cdr(Bnds), Outerpfix, Mset, Funs, xa_avl_put(Vn, true, Npfix));
                false -> xa_fp_let_body_pfix(al_cdr(Bnds), Outerpfix, Mset, Funs, xa_avl_put(Vn, nil, Npfix))
            end
    end.

%% Queues `let*` RHSs and incrementally propagates proven fixnum bindings into `pfix`.
xa_fp_push_letstar(Bnds, Curpfix, Mset, Funs, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(Curpfix, Stk);
        false ->
            B = al_car(Bnds),
            Vn = al_str(al_car(B)),
            Rhs = al_nth(1, B),
            S1 = al_cons(al_cons(Rhs, Curpfix), Stk),
            Npfix = case (al_null(xa_sb_has_p(Vn, Mset)) andalso al_truthy(xa_fp_arg_fix_p(Rhs, Curpfix, Funs))) of
                true -> xa_avl_put(Vn, true, Curpfix);
                false -> xa_avl_put(Vn, nil, Curpfix)
            end,
            xa_fp_push_letstar(al_cdr(Bnds), Npfix, Mset, Funs, S1)
    end.

%% Pushes only compound forms and symbols present in `tbl` paired with `pfix` onto the fixparam scan stack.
xa_fp_push_exprs_tbl(Pfix, Tbl, Acc, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            xa_fp_push_exprs_tbl(
                Pfix,
                Tbl,
                case ((is_list(X) andalso X =/= []) orelse
                    (is_atom(X) andalso al_truthy(xa_sb_has_p(al_str(X), Tbl)))) of
                    true -> al_cons(al_cons(X, Pfix), Acc);
                    false -> Acc
                end,
                al_cdr(Xs)
            )
    end.

%% Explicit-stack call-site and escape scanner driving inter-procedural fixnum-parameter inference.
xa_fp_scan_loop(Stk, Curfn, Mset, Mod, Tbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Tbl;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Top),
            Pfix = al_cdr(Top),
            case is_atom(Expr) of
                true -> Nm = al_str(Expr),
                xa_fp_scan_loop(
                    Rem,
                    Curfn,
                    Mset,
                    Mod,
                    case al_truthy(xa_sb_has_p(Nm, Tbl)) of
                        true -> xa_fp_mark_escape(Nm, Tbl);
                        false -> Tbl
                    end
                );
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_fp_scan_loop(Rem, Curfn, Mset, Mod, Tbl);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_fp_scan_loop(xa_fp_push_exprs_tbl(Pfix, Tbl, Rem, Expr), Curfn, Mset, Mod, Tbl);
                        false ->
                            case Hd of
                                quote -> xa_fp_scan_loop(Rem, Curfn, Mset, Mod, Tbl);
                                'case' -> xa_fp_scan_loop(
                                    al_cons(al_cons(al_car(Args), Pfix), xa_push_case_clauses(al_cdr(Args), Pfix, Rem)),
                                    Curfn,
                                    Mset,
                                    Mod,
                                    Tbl
                                );
                                'let' -> xa_fp_scan_let(Args, Pfix, Rem, Curfn, Mset, Mod, Tbl);
                                'let*' -> xa_fp_scan_letstar(Args, Pfix, Rem, Curfn, Mset, Mod, Tbl);
                                'mv-let' -> xa_fp_scan_mvlet(Args, Pfix, Rem, Curfn, Mset, Mod, Tbl);
                                lambda -> xa_fp_scan_lam(Args, Pfix, Rem, Curfn, Mset, Mod, Tbl);
                                'cond' -> xa_fp_scan_loop(xa_push_cond_clauses(Args, Pfix, Rem), Curfn, Mset, Mod, Tbl);
                                _ -> Hname = al_str(Hd),
                                case ((al_len(Hname) > 0) andalso (al_at(Hname, 0) =:= 95)) of
                                    true ->
                                        case (Hname =:= "__xa_vec_lit") of
                                            true -> xa_fp_scan_loop(Rem, Curfn, Mset, Mod, Tbl);
                                            false -> case (Hname =:= "__xa_uniq") of
                                                true -> xa_fp_scan_loop(
                                                    case al_pairp(al_cdr(Args)) of
                                                        true -> al_cons(al_cons(al_nth(1, Args), Pfix), Rem);
                                                        false -> Rem
                                                    end,
                                                    Curfn,
                                                    Mset,
                                                    Mod,
                                                    Tbl
                                                );
                                                false -> Tbl2 = case (al_truthy(xa_sb_has_p(Hname, Tbl)) andalso al_null(xa_sb_has_p(Hname, Pfix))) of
                                                    true -> xa_fp_record_call(Hname, Args, Curfn, Pfix, Mod, Tbl);
                                                    false -> Tbl
                                                end,
                                                xa_fp_scan_loop(xa_fp_push_exprs_tbl(Pfix, Tbl2, Rem, Args), Curfn, Mset, Mod, Tbl2)
                                            end
                                        end;
                                    false ->
                                        Tbl2_1 = case (al_truthy(xa_sb_has_p(Hname, Tbl)) andalso al_null(xa_sb_has_p(Hname, Pfix))) of
                                            true -> xa_fp_record_call(Hname, Args, Curfn, Pfix, Mod, Tbl);
                                            false -> Tbl
                                        end,
                                        xa_fp_scan_loop(xa_fp_push_exprs_tbl(Pfix, Tbl2_1, Rem, Args), Curfn, Mset, Mod, Tbl2_1)
                                end
                            end
                    end
                end
            end
    end.

%% Fixparam scan step for `let`: scans RHSs in outer `pfix` and body with inferred fixnum bindings.
xa_fp_scan_let(Args, Pfix, Rem, Curfn, Mset, Mod, Tbl) ->
    Bnds = al_car(Args),
    Body = al_cdr(Args),
    S1 = xa_push_let_rhss(Bnds, Pfix, Rem),
    Bpfix = xa_fp_let_body_pfix(Bnds, Pfix, Mset, xa_cmod_xcmfuns(Mod), Pfix),
    xa_fp_scan_loop(xa_push_exprs_with(Bpfix, S1, Body), Curfn, Mset, Mod, Tbl).

%% Fixparam scan step for `let*` threading sequential fixnum binding facts through RHSs and body.
xa_fp_scan_letstar(Args, Pfix, Rem, Curfn, Mset, Mod, Tbl) ->
    Bnds = al_car(Args),
    Body = al_cdr(Args),
    Res = xa_fp_push_letstar(Bnds, Pfix, Mset, xa_cmod_xcmfuns(Mod), Rem),
    xa_fp_scan_loop(xa_push_exprs_with(al_car(Res), al_cdr(Res), Body), Curfn, Mset, Mod, Tbl).

%% Fixparam scan step for `mv-let`, shadowing multi-value bound names to unknown in the body.
xa_fp_scan_mvlet(Args, Pfix, Rem, Curfn, Mset, Mod, Tbl) ->
    Vars = xa_pure_param_names(al_car(Args), nil),
    Prod = al_nth(1, Args),
    Body = al_cdr(al_cdr(Args)),
    S1 = al_cons(al_cons(Prod, Pfix), Rem),
    Npfix = xa_cc_mut_shadow_syms(Vars, Pfix),
    xa_fp_scan_loop(xa_push_exprs_with(Npfix, S1, Body), Curfn, Mset, Mod, Tbl).

%% Fixparam scan step for `lambda`, shadowing parameter names to unknown in the body.
xa_fp_scan_lam(Args, Pfix, Rem, Curfn, Mset, Mod, Tbl) ->
    Lh = xa_parse_lambda_hdr(Args),
    Ps = al_nth(1, Lh),
    Body = al_nth(4, Lh),
    Npfix = xa_cc_mut_shadow_syms(Ps, Pfix),
    xa_fp_scan_loop(xa_push_exprs_with(Npfix, Rem, Body), Curfn, Mset, Mod, Tbl).

%% Precomputes `(fn params body mset)` records for functions mentioning any candidate in `raw0`, reusing `mres-tbl`.
xa_fp_prepare_defuns_with(Names, Funs, Raw0, MresTbl, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            Body = al_nth(3, Frec),
            case ((Body =:= nil orelse Body =:= []) orelse al_null(xa_o2_body_mentions_tbl_loop(Body, Raw0))) of
                true -> xa_fp_prepare_defuns_with(al_cdr(Names), Funs, Raw0, MresTbl, Acc);
                false ->
                    Params = al_nth(2, Frec),
                    Mhit = xa_sb_get_val(Fn, MresTbl),
                    Mset = case (not (Mhit =:= nil orelse Mhit =:= [])) of
                        true -> al_nth(2, Mhit);
                        false -> al_nth(2, xa_analyze_fn_body_with(Params, Body))
                    end,
                    xa_fp_prepare_defuns_with(
                        al_cdr(Names),
                        Funs,
                        Raw0,
                        MresTbl,
                        al_cons([Fn, Params, Body, Mset], Acc)
                    )
            end
    end.

%% Scans all prepared function bodies using the current known fixparam table to refine callee parameter flags.
xa_fp_scan_defuns(Defs, Known, Mod, Tbl) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Tbl;
        false ->
            Rec = al_car(Defs),
            Fn = al_car(Rec),
            Params = al_nth(1, Rec),
            Body = al_nth(2, Rec),
            Mset = al_nth(3, Rec),
            Pfix0 = xa_fp_seed_pfix(Params, xa_sb_get_val(Fn, Known), nil),
            Stk0 = xa_push_exprs_with(Pfix0, nil, Body),
            xa_fp_scan_defuns(al_cdr(Defs), Known, Mod, xa_fp_scan_loop(Stk0, Fn, Mset, Mod, Tbl))
    end.

%% Extracts proven fixparam flag lists for non-escaped functions that were called at least once.
xa_fp_finalize(Names, Rawtbl, Out) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Out;
        false ->
            Fn = al_car(Names),
            Ent = xa_sb_get_val(Fn, Rawtbl),
            case (Ent =:= nil orelse Ent =:= []) of
                true -> xa_fp_finalize(al_cdr(Names), Rawtbl, Out);
                false -> case ((al_car(Ent) =:= 1) andalso (al_nth(1, Ent) =:= 0)) of
                    true -> xa_fp_finalize(al_cdr(Names), Rawtbl, xa_sb_put(Fn, al_nth(2, Ent), Out));
                    false -> xa_fp_finalize(al_cdr(Names), Rawtbl, Out)
                end
            end
    end.

%% Executes one full fixparam analysis sweep over all functions and top-level forms and finalizes proven flags.
xa_fp_run_pass(Names, Defs, Tops, Known, Mod, Raw0) ->
    R1 = xa_fp_scan_defuns(Defs, Known, Mod, Raw0),
    R2 = case ((Tops =:= nil orelse Tops =:= []) orelse al_null(xa_o2_body_mentions_tbl_loop(Tops, R1))) of
        true -> R1;
        false -> xa_fp_scan_loop(xa_push_exprs_with(nil, nil, Tops), "", nil, Mod, R1)
    end,
    xa_fp_finalize(Names, R2, nil).

%% Up-to-3-pass inter-procedural fixnum-parameter inference reusing precomputed `mres-tbl` entries.
xa_infer_fixparams_with(Mod, MresTbl) ->
    Exps = xa_cmod_xcmexports(Mod),
    Hasexps = al_null((Exps =:= nil orelse Exps =:= [])),
    Expset = xa_str_list_to_avl(Exps, nil),
    Names = xa_cmod_xcmfunord(Mod),
    Raw0 = xa_fp_seed_locals(Names, Mod, Hasexps, Expset, nil),
    case (Raw0 =:= nil orelse Raw0 =:= []) of
        true -> Mod;
        false ->
            Tops = xa_cmod_xcmtops(Mod),
            Defs = xa_fp_prepare_defuns_with(Names, xa_cmod_xcmfuns(Mod), Raw0, MresTbl, nil),
            Fix1 = xa_fp_run_pass(Names, Defs, Tops, nil, Mod, Raw0),
            Fix2 = case (Fix1 =:= nil orelse Fix1 =:= []) of
                true -> nil;
                false -> xa_fp_run_pass(Names, Defs, Tops, Fix1, Mod, Raw0)
            end,
            Fix3 = case (Fix1 =:= Fix2) of
                true -> Fix2;
                false -> xa_fp_run_pass(Names, Defs, Tops, Fix2, Mod, Raw0)
            end,
            V = al_cdr(al_cdr(al_cdr(Mod))),
            xa_cmod_with_v(Mod, al_put(V, 17, Fix3))
    end.

%% Up-to-3-pass inter-procedural fixnum-parameter inference populating `xcmfixparams` (slot 17) to skip
%% fixnum tag checks.
xa_infer_fixparams(Mod) ->
    xa_infer_fixparams_with(Mod, nil).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

