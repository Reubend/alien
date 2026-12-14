% [Alien pure view (erlang) | 163 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_o2_has_raw_struct_defuns/2, xa_o2_mod_has_raw_struct_p/1, xa_o2_noalloc_builtin1_p/1, xa_o2_noalloc_builtin2_p/3, xa_o2_noalloc_builtin_p/3, xa_o2_noalloc_push_cond/3, xa_o2_noalloc_push_case/3, xa_o2_noalloc_letstar_step/4, xa_o2_noalloc_body_loop/4, xa_o2_noalloc_body_ok_p/5, xa_o2_mres_build/3, xa_o2_noalloc_seed_with/6, xa_o2_noalloc_fixpt_step/7, xa_o2_noalloc_fixpt/4, xa_o2_compute_noalloc_with/3, xa_o2_total_seed_cands_with/9, xa_o2_total_candset_loop/2, xa_o2_total_cand_ok_p/6, xa_o2_total_prefilter/7, xa_o2_total_round_step/9, xa_o2_total_rounds/7, xa_o2_compute_totaltbl_with/2, xa_o2_ptypes_guard_free_p/1, xa_o2_total_guard_free/4, xa_o2_bce_ctr_typ_p/1, xa_o2_bce_len_op_typ/1, xa_o2_bce_ge0_len_op_p/1, xa_o2_bce_unshad_bi_p/3, xa_o2_bce_avl_true/2, xa_o2_bce_del_key/2, xa_o2_bce_env_shad/1, xa_o2_bce_env_tenv/1, xa_o2_bce_env_ge0/1, xa_o2_bce_env_lelen/1, xa_o2_bce_env_ltbnd/1, xa_o2_bce_env_maxk/1, xa_o2_bce_env_mk/6, xa_o2_bce_pred_typ/1, xa_o2_bce_add_ltbnd/3, xa_o2_bce_add_lelen/3, xa_o2_bce_add_maxk/3, xa_o2_bce_cmp_op/2, xa_o2_bce_fx_cmp_op_p/1, xa_o2_bce_known_fix_p/2, xa_o2_bce_len_call_var/4, xa_o2_bce_narrow_cmp_lt/7, xa_o2_bce_narrow_cmp_eq/6, xa_o2_bce_narrow_loop/4, xa_o2_bce_narrow/5, xa_o2_bce_var_bounded_p/2, xa_o2_bce_ltbnd_bounded_p/2, xa_o2_bce_expr_bounded_p/4, xa_o2_bce_add_ge0_pair_p/5, xa_o2_bce_arg_ge0_p/4, xa_o2_bce_expr_lelen_pairs/4, xa_o2_bce_wrap_any_vars/2, xa_o2_bce_lelen_match_vk_p/4, xa_o2_bce_names_to_set/2, xa_o2_bce_filter_lelen_vals/3, xa_o2_bce_filter_ltbnd_vals/3, xa_o2_bce_purge_keys/5, xa_o2_bce_purge_targets_benv/2, xa_o2_bce_clear_names_benv/2, xa_o2_bce_shadow_names_benv/3, xa_o2_bce_bind_one_fact/7, xa_o2_bce_add_lelen_list/3, xa_o2_bce_count_bnd/3, xa_o2_bce_bind_let_facts/7, xa_o2_bce_self_pair_ok_p/5, xa_o2_bce_self_filter_lelen/5, xa_o2_bce_filter_ext_lelen/7, xa_o2_bce_self_lelen_ub_p/5, xa_o2_bce_has_pj_in_pairs_p/3, xa_o2_bce_self_step_ge0_p/7, xa_o2_bce_merge_self_ge0/9, xa_o2_bce_merge_ext_ge0/6, xa_o2_bce_mark_esc/2, xa_o2_bce_flags_all_zero_p/1, xa_o2_bce_record_call/11, xa_o2_bce_push_andor/7, xa_o2_bce_push_cond/7, xa_o2_bce_push_case/4, xa_o2_bce_push_letstar/8, xa_o2_bce_push_list_tbl/5, xa_o2_bce_scan_loop/9, xa_o2_bce_seed_lelen/8, xa_o2_bce_seed_lelen_k/7, xa_o2_bce_seed_ge0/5, xa_o2_bce_vec_typ_p/1, xa_o2_bce_seed_eql/3, xa_o2_bce_seed_eql_j/7, xa_o2_bce_seed_eql_k/7, xa_o2_bce_rel_param_ok_p/4, xa_o2_bce_name_count/3, xa_o2_bce_seed_lenk/6, xa_o2_bce_caller_info/3, xa_o2_bce_arg_ptype/4, xa_o2_bce_ptype_of/3, xa_o2_bce_same_var_p/3, xa_o2_bce_ext_eql_p/5, xa_o2_bce_self_pass_p/4, xa_o2_bce_eql_filter/8, xa_o2_bce_lenk_filter/8, xa_o2_bce_rel_merge/9, xa_o2_bce_collect_eql/3, xa_o2_bce_collect_lenk/3, xa_o2_bce_init_cands_with/10, xa_o2_bce_seed_fn_lelen/3, xa_o2_bce_seed_fn_ge0/3, xa_o2_bce_fn_benv0/5, xa_o2_bce_scan_defuns_with/9, xa_o2_bce_run_pass_with/10, xa_o2_bce_changed_names/4, xa_o2_bce_fixpt_dirty_with/11, xa_o2_bce_fixpt_with/11, xa_o2_bce_collect_ge0/3, xa_o2_bce_collect_lelen/3, xa_o2_bce_finalize/4, xa_o2_compute_bcetbl_with/4, xa_o2_fbip_seed_all/13, xa_o2_fbip_union_cands/6, xa_o2_fbip_filter_callers/4, xa_o2_lintbl_fbip/8, xa_o2_lintbl_task/1, xa_o2_compute_lintbl_mres/7, xa_ast_depth_push_vec/4, xa_ast_depth_scan_list/4, xa_ast_depth_loop/2, xa_ast_exceeds_depth_p/2, xa_ast_equal_step/3, xa_ast_equal_p/2, xa_o2_rw_keep_frec_p/1, xa_o2_rw_build_stubs/3, xa_o2_precompute_noalloc_retcnts/5, xa_o2_rw_collect_items/5, xa_o2_rw_chunk_loop/13, xa_o2_rw_chunk_worker/1, xa_o2_split_names_loop/5, xa_o2_mk_rw_tasks_loop/13, xa_o2_apply_rw_updates_mres/5, xa_o2_merge_rw_vec_mres/7, xa_o2_rw_defuns_par_mres/14, xa_o2_transform_mod_mres_opts/3, xa_o2_param_mlin_p/3, xa_o2_param_rlin_p/3, xa_o2_borrow_rawt_p/1, xa_o2_nth_or_nil/2, xa_o2_param_index/3, xa_o2_param_borrow_p/3, xa_o2_borrow_mset/4, xa_o2_pre_cap_guard/2, xa_o2_pre_call_cap_guard/3, xa_o2_pre_let_bnds_ok_p/1, xa_o2_pre_push_letstar/4, xa_o2_pre_push_cond/5, xa_o2_pre_push_case/3, xa_o2_pre_special_call_p/2, xa_o2_pre_check_call/9, xa_o2_pre_loop/5, xa_o2_pre_check_defuns_with/5, xa_o2_pre_seed_ffi_externs/2, xa_o2_precheck_mod_with/2, xa_o2_f64abi_count_f64/4]).

%% Scans all module functions to detect whether any raw unboxed struct is constructed.
xa_o2_has_raw_struct_defuns(Names, Funs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            Frec = al_cdr(xa_sb_get(al_car(Names), Funs)),
            case al_truthy(xa_o2_has_raw_struct_loop(al_nth(3, Frec))) of
                true -> true;
                false -> xa_o2_has_raw_struct_defuns(al_cdr(Names), Funs)
            end
    end.

%% Reports whether the module (or separate `.xao` build) may hold raw unboxed structs, guarding generic
%% `vec-ref` assumptions.
xa_o2_mod_has_raw_struct_p(Mod) ->
    case (al_len(xa_cmod_xcmobjpfx(Mod)) > 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_o2_has_raw_struct_defuns(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_o2_has_raw_struct_loop(xa_cmod_xcmtops(Mod))
            end
    end.

%% Unary builtins guaranteed never to allocate heap memory or trigger GC.
xa_o2_noalloc_builtin1_p(Hn) ->
    xa_str_in(
        Hn,
        "car",
        "cdr",
        "cadr",
        "cddr",
        "caar",
        "cdar",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "vecp",
        "__xa_plain_vec_p",
        "mapp",
        "slicep",
        "pidp",
        "f64p",
        "i64-vecp",
        "f64-vecp",
        "f32-vecp",
        "i32-vecp",
        "u8-vecp",
        "functionp",
        "futurep",
        "fx-",
        "string-length",
        "vec-len",
        "map-len",
        "slice-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "u8-vec-sum",
        "len",
        "length",
        "char-code"
    ).

%% Binary builtins guaranteed never to allocate heap memory (limiting `vec-ref` to slot 0 tag reads where
%% boxing cannot occur).
xa_o2_noalloc_builtin2_p(Hn, Args, Hasraw) ->
    case (Hn =:= "vec-ref") of
        true -> (al_nth(1, Args) =:= 0);
        false ->
            case xa_word_pure2_p(Hn) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_str_in(
                        Hn,
                        "eq",
                        "fx+",
                        "fx-",
                        "fx*",
                        "fx/",
                        "fxmod",
                        "fx<",
                        "fx>",
                        "fx<=",
                        "fx>=",
                        "fx=",
                        "fxand",
                        "fxor",
                        "fxxor",
                        "fxshl",
                        "fxshr",
                        "char-code-at",
                        "byte",
                        "bytes-skip-ws",
                        "bytes-scan-atom",
                        "bytes-find-html-special",
                        "i32-vec-ref",
                        "u8-vec-ref"
                    )
            end
    end.

%% Dispatches non-allocating builtin checks by arity (1-arg, 2-arg, and 3-arg byte/u8-vec find).
xa_o2_noalloc_builtin_p(Hn, Args, Hasraw) ->
    Argc = xa_list_len(Args),
    case (Argc =:= 1) of
        true -> xa_o2_noalloc_builtin1_p(Hn);
        false -> case (Argc =:= 2) of
            true -> xa_o2_noalloc_builtin2_p(Hn, Args, Hasraw);
            false -> case ((Argc =:= 5) andalso (Hn =:= "u8-vec-eq-range")) of
                true -> true;
                false -> case (Argc =:= 3) of
                    true ->
                        xa_str_in(Hn, "bytes-find-byte", "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p");
                    false -> nil
                end
            end
        end
    end.

%% Validates and pushes all `cond` test and body expressions onto the `-O2` non-allocating checker stack.
xa_o2_noalloc_push_cond(Cls, Shad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false -> xa_o2_noalloc_push_cond(al_cdr(Cls), Shad, xa_push_exprs_with(Shad, Stk, Cl))
            end
    end.

%% Validates and pushes all `case` clause bodies onto the `-O2` non-allocating checker stack.
xa_o2_noalloc_push_case(Cls, Shad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false -> xa_o2_noalloc_push_case(al_cdr(Cls), Shad, xa_push_exprs_with(Shad, Stk, al_cdr(Cl)))
            end
    end.

%% Sequentially pushes `let*` RHSs and extends `shad` for `-O2` non-allocating body analysis.
xa_o2_noalloc_letstar_step(Bnds, Lbody, Shad, Rem) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(true, xa_push_exprs_with(Shad, Rem, Lbody));
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse
                al_null(is_atom(al_car(B0))) orelse
                al_null(al_pairp(al_cdr(B0)))) of
                true -> nil;
                false ->
                    Nshad = xa_avl_put(al_str(al_car(B0)), true, Shad),
                    xa_o2_noalloc_letstar_step(al_cdr(Bnds), Lbody, Nshad, al_cons(al_cons(al_nth(1, B0), Shad), Rem))
            end
    end.

%% Explicit-stack verifier checking that every call in a function body is a non-allocating builtin or in `curset`.
xa_o2_noalloc_body_loop(Stk, Funs, Curset, Hasraw) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Top),
            Shad = al_cdr(Top),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_o2_noalloc_body_loop(Rem, Funs, Curset, Hasraw);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> nil;
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_o2_noalloc_body_loop(Rem, Funs, Curset, Hasraw);
                                false -> case ((Hn =:= "if") orelse
                                    (Hn =:= "progn") orelse
                                    (Hn =:= "and") orelse
                                    (Hn =:= "or") orelse
                                    (Hn =:= "values") orelse
                                    (Hn =:= "__xa_while")) of
                                    true -> xa_o2_noalloc_body_loop(xa_push_exprs_with(Shad, Rem, Args), Funs, Curset, Hasraw);
                                    false -> case (Hn =:= "cond") of
                                        true -> Cr = xa_o2_noalloc_push_cond(Args, Shad, Rem),
                                        case (Cr =:= nil orelse Cr =:= []) of
                                            true -> nil;
                                            false -> xa_o2_noalloc_body_loop(al_cdr(Cr), Funs, Curset, Hasraw)
                                        end;
                                        false -> case (Hn =:= "case") of
                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                true -> nil;
                                                false ->
                                                    Cr_1 = xa_o2_noalloc_push_case(al_cdr(Args), Shad, al_cons(al_cons(al_car(Args), Shad), Rem)),
                                                    case (Cr_1 =:= nil orelse Cr_1 =:= []) of
                                                        true -> nil;
                                                        false -> xa_o2_noalloc_body_loop(al_cdr(Cr_1), Funs, Curset, Hasraw)
                                                    end
                                            end;
                                            false -> case (Hn =:= "let") of
                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                    al_null(al_pairp(al_cdr(Args))) orelse
                                                    al_null(xa_o2_vlin_let_bnds_ok_p(al_car(Args)))) of
                                                    true -> nil;
                                                    false ->
                                                        Bnds = al_car(Args),
                                                        S1 = xa_push_let_rhss(Bnds, Shad, Rem),
                                                        Nshad = xa_sym_set_add_list(xa_cap_let_names(Bnds, nil), Shad),
                                                        xa_o2_noalloc_body_loop(xa_push_exprs_with(Nshad, S1, al_cdr(Args)), Funs, Curset, Hasraw)
                                                end;
                                                false -> case (Hn =:= "let*") of
                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                        true -> nil;
                                                        false ->
                                                            Lr = xa_o2_noalloc_letstar_step(al_car(Args), al_cdr(Args), Shad, Rem),
                                                            case (Lr =:= nil orelse Lr =:= []) of
                                                                true -> nil;
                                                                false -> xa_o2_noalloc_body_loop(al_cdr(Lr), Funs, Curset, Hasraw)
                                                            end
                                                    end;
                                                    false -> case (Hn =:= "mv-let") of
                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                            al_null(al_pairp(al_cdr(Args))) orelse
                                                            al_null(al_pairp(al_cdr(al_cdr(Args)))) orelse
                                                            al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                                            true -> nil;
                                                            false ->
                                                                Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                                                                S1_1 = xa_push_exprs_with(Nshad_1, al_cons(al_cons(al_nth(1, Args), Shad), Rem), al_cdr(al_cdr(Args))),
                                                                xa_o2_noalloc_body_loop(S1_1, Funs, Curset, Hasraw)
                                                        end;
                                                        false -> case (Hn =:= "__xa_setq") of
                                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                al_null(is_atom(al_car(Args))) orelse
                                                                al_null(al_pairp(al_cdr(Args))) orelse
                                                                (not al_null(al_cdr(al_cdr(Args))))) of
                                                                true -> nil;
                                                                false -> xa_o2_noalloc_body_loop(al_cons(al_cons(al_nth(1, Args), Shad), Rem), Funs, Curset, Hasraw)
                                                            end;
                                                            false -> case ((Hn =:= "lambda") orelse
                                                                (Hn =:= "catch-return") orelse
                                                                (Hn =:= "return-val") orelse
                                                                (Hn =:= "funcall") orelse
                                                                (Hn =:= "apply")) of
                                                                true -> nil;
                                                                false -> case (not al_null(xa_sb_has_p(Hn, Shad))) of
                                                                    true -> nil;
                                                                    false -> Frec = xa_sb_get_val(Hn, Funs),
                                                                    case (not (Frec =:= nil orelse Frec =:= [])) of
                                                                        true -> case (not (xa_list_len(Args) =:= al_nth(1, Frec))) of
                                                                            true -> nil;
                                                                            false -> case (Curset =:= nil orelse Curset =:= []) of
                                                                                true -> case ((not (al_car(Frec) =:= 0)) andalso (not al_null(al_nth(3, Frec)))) of
                                                                                    true -> xa_o2_noalloc_body_loop(xa_push_exprs_with(Shad, Rem, Args), Funs, Curset, Hasraw);
                                                                                    false -> nil
                                                                                end;
                                                                                false -> case al_truthy(xa_sb_has_p(Hn, Curset)) of
                                                                                    true -> xa_o2_noalloc_body_loop(xa_push_exprs_with(Shad, Rem, Args), Funs, Curset, Hasraw);
                                                                                    false -> nil
                                                                                end
                                                                            end
                                                                        end;
                                                                        false -> case al_truthy(xa_o2_noalloc_builtin_p(Hn, Args, Hasraw)) of
                                                                            true -> xa_o2_noalloc_body_loop(xa_push_exprs_with(Shad, Rem, Args), Funs, Curset, Hasraw);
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
                            end
                    end
            end
    end.

%% Checks whether a function body performs zero heap allocations under the current candidate `noalloc` set.
xa_o2_noalloc_body_ok_p(Params, Body, Funs, Curset, Hasraw) ->
    Shad0 = xa_sym_set_add_list(Params, nil),
    xa_o2_noalloc_body_loop(xa_push_exprs_with(Shad0, nil, Body), Funs, Curset, Hasraw).

%% Builds a per-function `(boxed cset mset)` cache table once for all non-empty function bodies in the module.
xa_o2_mres_build(Names, Funs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            Body = case (Frec =:= nil orelse Frec =:= []) of
                true -> nil;
                false -> al_nth(3, Frec)
            end,
            case (Body =:= nil orelse Body =:= []) of
                true -> xa_o2_mres_build(al_cdr(Names), Funs, Acc);
                false ->
                    xa_o2_mres_build(
                        al_cdr(Names),
                        Funs,
                        xa_sb_put(Fn, xa_analyze_fn_body_with(al_nth(2, Frec), Body), Acc)
                    )
            end
    end.

%% Optimistically seeds unmutated, uncaptured functions whose bodies use only non-allocating builtins and
%% direct user calls, reusing precomputed `mres-tbl` entries when available.
xa_o2_noalloc_seed_with(Names, Funs, Hasraw, MresTbl, Cands, Candlist) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Cands, Candlist);
        false ->
            Fn = al_car(Names),
            case (al_len(Fn) =:= 0) of
                true -> xa_o2_noalloc_seed_with(al_cdr(Names), Funs, Hasraw, MresTbl, Cands, Candlist);
                false ->
                    Frec = xa_sb_get_val(Fn, Funs),
                    case ((al_car(Frec) =:= 0) orelse al_null(al_nth(3, Frec))) of
                        true -> xa_o2_noalloc_seed_with(al_cdr(Names), Funs, Hasraw, MresTbl, Cands, Candlist);
                        false ->
                            Params = al_nth(2, Frec),
                            Body = al_nth(3, Frec),
                            Mhit = xa_sb_get_val(Fn, MresTbl),
                            Mres = case (not (Mhit =:= nil orelse Mhit =:= [])) of
                                true -> Mhit;
                                false -> xa_analyze_fn_body_with(Params, Body)
                            end,
                            case (al_null(al_car(Mres)) andalso
                                al_null(al_nth(1, Mres)) andalso
                                al_truthy(xa_o2_noalloc_body_ok_p(Params, Body, Funs, nil, Hasraw))) of
                                true ->
                                    xa_o2_noalloc_seed_with(
                                        al_cdr(Names),
                                        Funs,
                                        Hasraw,
                                        MresTbl,
                                        xa_sb_put(Fn, true, Cands),
                                        al_cons(Fn, Candlist)
                                    );
                                false -> xa_o2_noalloc_seed_with(al_cdr(Names), Funs, Hasraw, MresTbl, Cands, Candlist)
                            end
                    end
            end
    end.

%% Prunes any candidate function that calls a callee no longer in the `noalloc` set, tracking whether the set shrank.
xa_o2_noalloc_fixpt_step(Todo, Funs, Curset, Hasraw, Nextset, Nextlist, Changed) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true ->
            case al_truthy(Changed) of
                true -> xa_o2_noalloc_fixpt(Nextlist, Funs, Nextset, Hasraw);
                false -> Curset
            end;
        false ->
            Fn = al_car(Todo),
            Frec = xa_sb_get_val(Fn, Funs),
            case al_truthy(xa_o2_noalloc_body_ok_p(al_nth(2, Frec), al_nth(3, Frec), Funs, Curset, Hasraw)) of
                true ->
                    xa_o2_noalloc_fixpt_step(
                        al_cdr(Todo),
                        Funs,
                        Curset,
                        Hasraw,
                        xa_sb_put(Fn, true, Nextset),
                        al_cons(Fn, Nextlist),
                        Changed
                    );
                false -> xa_o2_noalloc_fixpt_step(al_cdr(Todo), Funs, Curset, Hasraw, Nextset, Nextlist, true)
            end
    end.

%% Greatest-fixpoint loop converging on the exact set of inter-procedurally non-allocating functions.
xa_o2_noalloc_fixpt(Candlist, Funs, Curset, Hasraw) ->
    case (Candlist =:= nil orelse Candlist =:= []) of
        true -> nil;
        false -> xa_o2_noalloc_fixpt_step(Candlist, Funs, Curset, Hasraw, nil, nil, nil)
    end.

%% Top-level `-O2` non-allocating function analysis (`noalloc`) reusing precomputed `mres-tbl` entries.
xa_o2_compute_noalloc_with(Mod, Hasraw, MresTbl) ->
    Sr = xa_o2_noalloc_seed_with(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod), Hasraw, MresTbl, nil, nil),
    xa_o2_noalloc_fixpt(al_cdr(Sr), xa_cmod_xcmfuns(Mod), al_car(Sr), Hasraw).

%% Seeds pure, unmutated, uncaptured functions whose return types match their bodies into the totality worklist,
%% reusing precomputed `mres-tbl` entries when available.
xa_o2_total_seed_cands_with(Names, Funs, Fncaps, Globs, Tfn, Ftypes, Stypes, MresTbl, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Names),
            case al_null(xa_o2_funs_pure_raw_p(Fn, Funs, Fncaps, Globs, Tfn)) of
                true -> xa_o2_total_seed_cands_with(al_cdr(Names), Funs, Fncaps, Globs, Tfn, Ftypes, Stypes, MresTbl, Acc);
                false ->
                    Frec = xa_sb_get_val(Fn, Funs),
                    Params = al_nth(2, Frec),
                    Body = al_nth(3, Frec),
                    case al_null(xa_asm_proper_list_p(Body)) of
                        true -> xa_o2_total_seed_cands_with(al_cdr(Names), Funs, Fncaps, Globs, Tfn, Ftypes, Stypes, MresTbl, Acc);
                        false ->
                            Mhit = xa_sb_get_val(Fn, MresTbl),
                            Mres = case (not (Mhit =:= nil orelse Mhit =:= [])) of
                                true -> Mhit;
                                false -> xa_analyze_fn_body_with(Params, Body)
                            end,
                            case ((not al_null(al_car(Mres))) orelse
                                (not al_null(al_nth(1, Mres))) orelse
                                (not al_null(al_nth(2, Mres)))) of
                                true -> xa_o2_total_seed_cands_with(al_cdr(Names), Funs, Fncaps, Globs, Tfn, Ftypes, Stypes, MresTbl, Acc);
                                false ->
                                    Fhit = xa_sb_get_val(Fn, Ftypes),
                                    Ptypes = case (Fhit =:= nil orelse Fhit =:= []) of
                                        true -> nil;
                                        false -> al_car(Fhit)
                                    end,
                                    Rtype = case (Fhit =:= nil orelse Fhit =:= []) of
                                        true -> 0;
                                        false -> al_cdr(Fhit)
                                    end,
                                    Tenv0 = xa_typ_env_bind_params(Params, Ptypes, nil),
                                    Retok = case ((Rtype =:= nil orelse Rtype =:= []) orelse (Rtype =:= 0) orelse (Rtype =:= "bool")) of
                                        true -> true;
                                        false -> (xa_typ_infer_val(xa_typ_last_expr(Body), Tenv0, [Fn, Ftypes, Stypes, al_nth(2, Mres), sound, Funs]) =:= Rtype)
                                    end,
                                    case (Retok =:= nil orelse Retok =:= []) of
                                        true -> xa_o2_total_seed_cands_with(al_cdr(Names), Funs, Fncaps, Globs, Tfn, Ftypes, Stypes, MresTbl, Acc);
                                        false ->
                                            Lex0 = xa_sym_set_add_list(Params, nil),
                                            Allowbig = xa_o2_raw_i64_ctor_body_p(Fn, Body, [Ftypes, Stypes]),
                                            Sfenv0 = xa_o2_sfenv_init_params(Params, Ptypes, Allowbig, nil, nil),
                                            xa_o2_total_seed_cands_with(
                                                al_cdr(Names),
                                                Funs,
                                                Fncaps,
                                                Globs,
                                                Tfn,
                                                Ftypes,
                                                Stypes,
                                                MresTbl,
                                                al_cons([Fn, Body, Lex0, Tenv0, Sfenv0, Rtype], Acc)
                                            )
                                    end
                            end
                    end
            end
    end.

%% Build a lookup set of all candidate function names for monotonic upper-bound filtering before least-fixpoint iteration.
xa_o2_total_candset_loop(Cands, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> Acc;
        false -> xa_o2_total_candset_loop(al_cdr(Cands), xa_sb_put(al_nth(0, al_car(Cands)), true, Acc))
    end.

%% Test whether one totality candidate is trap-free (and strict-fixnum if returning `i64`) under `tset`.
xa_o2_total_cand_ok_p(It, Tset, Funs, Ftypes, Stypes, Globs) ->
    Fn = al_nth(0, It),
    Body = al_nth(1, It),
    Lex0 = al_nth(2, It),
    Tenv0 = al_nth(3, It),
    Sfenv0 = al_nth(4, It),
    Rtype = al_nth(5, It),
    Tstate = [Fn, Ftypes, Stypes, nil, sound, Funs],
    case al_truthy(xa_o2_tf_loop(
        xa_o2_tf_push_xs(Body, Lex0, Tenv0, Sfenv0, nil),
        Tset,
        Tstate,
        Funs,
        Ftypes,
        Stypes,
        Globs,
        nil
    )) of
        true ->
            case (not (Rtype =:= 1)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_o2_strict_fixnum_p(xa_typ_last_expr(Body), Sfenv0, Lex0, Tenv0, Tstate, Tset, Globs)
            end;
        false -> nil
    end.

%% Single-pass monotonic upper-bound pre-filter: excludes self-calls (via `tstate` `curfn`) and drops every
%% permanently-trapping or self-recursive candidate in one walk instead of up to 8 fixpoint rounds.
xa_o2_total_prefilter(Cands, Candset, Funs, Ftypes, Stypes, Globs, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Cands),
            case al_truthy(xa_o2_total_cand_ok_p(It, Candset, Funs, Ftypes, Stypes, Globs)) of
                true -> xa_o2_total_prefilter(al_cdr(Cands), Candset, Funs, Ftypes, Stypes, Globs, al_cons(It, Acc));
                false -> xa_o2_total_prefilter(al_cdr(Cands), Candset, Funs, Ftypes, Stypes, Globs, Acc)
            end
    end.

%% Promotes candidate functions whose bodies are provably trap-free (and strict-fixnum if returning `i64`)
%% into `totaltbl`.
xa_o2_total_round_step(Todo, Curset, Funs, Ftypes, Stypes, Globs, Nextset, Remcands, Changed) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> [Changed, Nextset, lists:reverse(Remcands)];
        false ->
            It = al_car(Todo),
            Fn = al_nth(0, It),
            case al_truthy(xa_o2_total_cand_ok_p(It, Curset, Funs, Ftypes, Stypes, Globs)) of
                true ->
                    xa_o2_total_round_step(
                        al_cdr(Todo),
                        Curset,
                        Funs,
                        Ftypes,
                        Stypes,
                        Globs,
                        xa_sb_put(Fn, true, Nextset),
                        Remcands,
                        true
                    );
                false ->
                    xa_o2_total_round_step(
                        al_cdr(Todo),
                        Curset,
                        Funs,
                        Ftypes,
                        Stypes,
                        Globs,
                        Nextset,
                        al_cons(It, Remcands),
                        Changed
                    )
            end
    end.

%% Least-fixpoint loop (up to 8 rounds) growing the set of inter-procedurally total, trap-free pure functions.
xa_o2_total_rounds(Todo, Curset, Round, Funs, Ftypes, Stypes, Globs) ->
    case ((Todo =:= nil orelse Todo =:= []) orelse (Round >= 8)) of
        true -> Curset;
        false ->
            Sr = xa_o2_total_round_step(Todo, Curset, Funs, Ftypes, Stypes, Globs, Curset, nil, nil),
            case al_null(al_nth(0, Sr)) of
                true -> al_nth(1, Sr);
                false -> xa_o2_total_rounds(al_nth(2, Sr), al_nth(1, Sr), (Round + 1), Funs, Ftypes, Stypes, Globs)
            end
    end.

%% Top-level `-O2` totality analysis (`totaltbl`) using two-pass self-excluding monotonic upper-bound pre-filtering
%% before least-fixpoint rounds.
xa_o2_compute_totaltbl_with(Mod, MresTbl) ->
    Names = xa_cmod_xcmfunord(Mod),
    Funs = xa_cmod_xcmfuns(Mod),
    Globs = xa_cmod_xcmglobs(Mod),
    Tt = xa_cmod_typtbl(Mod),
    Ftypes = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    Stypes = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    Cands = xa_o2_total_seed_cands_with(
        Names,
        Funs,
        xa_cmod_fncaps(Mod),
        Globs,
        xa_cmod_trace_fn(Mod),
        Ftypes,
        Stypes,
        MresTbl,
        nil
    ),
    case (Cands =:= nil orelse Cands =:= []) of
        true -> nil;
        false ->
            Candset = xa_o2_total_candset_loop(Cands, nil),
            Viable1 = xa_o2_total_prefilter(Cands, Candset, Funs, Ftypes, Stypes, Globs, nil),
            case (Viable1 =:= nil orelse Viable1 =:= []) of
                true -> nil;
                false ->
                    Candset2 = xa_o2_total_candset_loop(Viable1, nil),
                    Viable2 = xa_o2_total_prefilter(Viable1, Candset2, Funs, Ftypes, Stypes, Globs, nil),
                    case (Viable2 =:= nil orelse Viable2 =:= []) of
                        true -> nil;
                        false -> xa_o2_total_rounds(Viable2, nil, 0, Funs, Ftypes, Stypes, Globs)
                    end
            end
    end.

%% True iff no declared parameter type in `ptypes` carries a runtime guard: absent or `0` is `any`, and `bool`
%% accepts every value, so the compiled entry checks nothing.
xa_o2_ptypes_guard_free_p(Ptypes) ->
    case (Ptypes =:= nil orelse Ptypes =:= []) of
        true -> true;
        false -> case (al_null(al_car(Ptypes)) orelse (al_car(Ptypes) =:= 0) orelse (al_car(Ptypes) =:= "bool")) of
            true -> xa_o2_ptypes_guard_free_p(al_cdr(Ptypes));
            false -> nil
        end
    end.

%% Restricts `totaltbl` to callees whose declared parameters carry no runtime guard. A `--no-typecheck` rewriter
%% runs without a type table, so it cannot match call arguments against parameter guards that every compiled
%% build still emits; a call to a guarded total function stays (its guard may trap) instead of being dropped.
xa_o2_total_guard_free(Names, Totaltbl, Ftypes, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Names),
            Fhit = xa_sb_get_val(Fn, Ftypes),
            Keep = case al_truthy(xa_sb_has_p(Fn, Totaltbl)) of
                true ->
                    xa_o2_ptypes_guard_free_p(
                        case (Fhit =:= nil orelse Fhit =:= []) of
                            true -> nil;
                            false -> al_car(Fhit)
                        end
                    );
                false -> nil
            end,
            xa_o2_total_guard_free(
                al_cdr(Names),
                Totaltbl,
                Ftypes,
                case al_truthy(Keep) of
                    true -> xa_sb_put(Fn, true, Acc);
                    false -> Acc
                end
            )
    end.

%% Recognizes indexed container types (`str`, `vec`, typed numeric vecs, `slice`) tracked by `-O2`
%% bounds-check elimination.
xa_o2_bce_ctr_typ_p(Tp) ->
    ((Tp =:= "str") orelse
        (Tp =:= "vec") orelse
        (Tp =:= "i64-vec") orelse
        (Tp =:= "f64-vec") orelse
        (Tp =:= "f32-vec") orelse
        (Tp =:= "i32-vec") orelse
        (Tp =:= "u8-vec") orelse
        (Tp =:= "slice")).

%% Maps each length builtin to the container type whose length it returns (`"any"` for polymorphic `len`).
xa_o2_bce_len_op_typ(Hn) ->
    case (Hn =:= "len") of
        true -> "any";
        false -> case (Hn =:= "string-length") of
            true -> "str";
            false -> case (Hn =:= "vec-len") of
                true -> "vec";
                false -> case (Hn =:= "i64-vec-len") of
                    true -> "i64-vec";
                    false -> case (Hn =:= "f64-vec-len") of
                        true -> "f64-vec";
                        false -> case (Hn =:= "f32-vec-len") of
                            true -> "f32-vec";
                            false -> case (Hn =:= "i32-vec-len") of
                                true -> "i32-vec";
                                false -> case (Hn =:= "u8-vec-len") of
                                    true -> "u8-vec";
                                    false -> case (Hn =:= "slice-len") of
                                        true -> "slice";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Identifies length builtins (`*-len`, `string-length`, `map-len`) whose result is guaranteed `>= 0`.
xa_o2_bce_ge0_len_op_p(Hn) ->
    ((not al_null(xa_o2_bce_len_op_typ(Hn))) orelse (Hn =:= "map-len")).

%% Verifies a builtin name is shadowed by neither local binders nor user function definitions during BCE.
xa_o2_bce_unshad_bi_p(Hn, Shad, Funs) ->
    (al_null(xa_sb_has_p(Hn, Shad)) andalso al_null(xa_sb_has_p(Hn, Funs))).

%% Tests whether an AVL map entry exists and stores a non-nil boolean fact.
xa_o2_bce_avl_true(Nm, Set) ->
    (not al_null(xa_sb_get_val(Nm, Set))).

%% Removes a key from a BCE fact map if present and collapses an empty result back to `nil` to keep empty tables canonical.
xa_o2_bce_del_key(M, Nm) ->
    case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> case maps:is_key(Nm, M) of
            true -> M2 = maps:remove(Nm, M),
            case (al_len(M2) =:= 0) of
                true -> nil;
                false -> M2
            end;
            false -> M
        end
    end.

%% Extracts the shadowed-names AVL set from slot 0 of a BCE refinement environment (`benv`).
xa_o2_bce_env_shad(Benv) ->
    al_nth(0, Benv).

%% Extracts the local gradual type environment from slot 1 of a BCE environment (`benv`).
xa_o2_bce_env_tenv(Benv) ->
    al_nth(1, Benv).

%% Extracts the proven non-negative (`>= 0`) variable set from slot 2 of a BCE environment (`benv`).
xa_o2_bce_env_ge0(Benv) ->
    al_nth(2, Benv).

%% Extracts the `var <= (len ctr)` relation map from slot 3 of a BCE environment (`benv`).
xa_o2_bce_env_lelen(Benv) ->
    al_nth(3, Benv).

%% Extracts the strict upper-bound (`var < bnd`) map from slot 4 of a BCE environment (`benv`).
xa_o2_bce_env_ltbnd(Benv) ->
    al_nth(4, Benv).

%% Extracts the proven constant upper-bound (`var <= k`) map from slot 5 of a BCE environment (`benv`).
xa_o2_bce_env_maxk(Benv) ->
    al_nth(5, Benv).

%% Constructs a 6-slot BCE path-refinement environment `(shad tenv ge0 lelen ltbnd maxk)`.
xa_o2_bce_env_mk(Shad, Tenv, Ge0, Lelen, Ltbnd, Maxk) ->
    [Shad, Tenv, Ge0, Lelen, Ltbnd, Maxk].

%% Maps container type predicates (`stringp`, `vecp`, `*-vecp`, `slicep`) to the container type they refine
%% on true paths.
xa_o2_bce_pred_typ(Hn) ->
    case (Hn =:= "stringp") of
        true -> "str";
        false -> case (Hn =:= "vecp") of
            true -> "vec";
            false -> case (Hn =:= "i64-vecp") of
                true -> "i64-vec";
                false -> case (Hn =:= "f64p") of
                    true -> "f64";
                    false -> case (Hn =:= "f64-vecp") of
                        true -> "f64-vec";
                        false -> case (Hn =:= "f32-vecp") of
                            true -> "f32-vec";
                            false -> case (Hn =:= "i32-vecp") of
                                true -> "i32-vec";
                                false -> case (Hn =:= "u8-vecp") of
                                    true -> "u8-vec";
                                    false -> case (Hn =:= "slicep") of
                                        true -> "slice";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Records a strict upper-bound relation `nm < bnd` (`('var . v)` or `('len . ctr)`) in `ltbnd`.
xa_o2_bce_add_ltbnd(Nm, Bnd, Ltbnd) ->
    Cur = xa_sb_get_val(Nm, Ltbnd),
    xa_avl_put(Nm, al_cons(Bnd, Cur), Ltbnd).

%% Records that integer variable `nm <= (len vk)` in `lelen`, deduplicating container names.
xa_o2_bce_add_lelen(Nm, Vk, Lelen) ->
    Cur = xa_sb_get_val(Nm, Lelen),
    case al_truthy(xa_str_in_list_p(Vk, Cur)) of
        true -> Lelen;
        false -> xa_avl_put(Nm, al_cons(Vk, Cur), Lelen)
    end.

%% Tightens a variable's proven constant upper bound `nm <= k` in `maxk` when `k` is within safe fixnum limits.
xa_o2_bce_add_maxk(Nm, K, Maxk) ->
    case (al_null(is_number(K)) orelse (K < -1048576) orelse (K > 1000000000)) of
        true -> Maxk;
        false ->
            V = xa_sb_get_val(Nm, Maxk),
            case ((not (V =:= nil orelse V =:= [])) andalso is_number(V) andalso (V =< K)) of
                true -> Maxk;
                false -> xa_avl_put(Nm, K, Maxk)
            end
    end.

%% Normalizes comparison ops (`<`, `<=`, `>`, `>=`, `=`, and `fx*` variants) under branch truth polarity `wt`.
xa_o2_bce_cmp_op(Hn, Wt) ->
    case ((Hn =:= "fx<") orelse (Hn =:= "<")) of
        true -> case al_truthy(Wt) of
            true -> lt;
            false -> ge
        end;
        false -> case ((Hn =:= "fx<=") orelse (Hn =:= "<=")) of
            true -> case al_truthy(Wt) of
                true -> le;
                false -> gt
            end;
            false -> case ((Hn =:= "fx>") orelse (Hn =:= ">")) of
                true -> case al_truthy(Wt) of
                    true -> gt;
                    false -> le
                end;
                false -> case ((Hn =:= "fx>=") orelse (Hn =:= ">=")) of
                    true -> case al_truthy(Wt) of
                        true -> ge;
                        false -> lt
                    end;
                    false -> case (al_truthy(Wt) andalso ((Hn =:= "fx=") orelse (Hn =:= "="))) of
                        true -> eq;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Tests whether a comparison builtin is a fixnum-only `fx*` comparison (which also refines operands to `i64`).
xa_o2_bce_fx_cmp_op_p(Hn) ->
    ((Hn =:= "fx<") orelse
        (Hn =:= "fx<=") orelse
        (Hn =:= "fx>") orelse
        (Hn =:= "fx>=") orelse
        (Hn =:= "fx=")).

%% Checks whether a variable is already proven to be a fixnum (via `tenv=1` or membership in `ge0`).
xa_o2_bce_known_fix_p(Nm, Benv) ->
    case (xa_typ_env_get(Nm, xa_o2_bce_env_tenv(Benv)) =:= 1) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_o2_bce_avl_true(Nm, xa_o2_bce_env_ge0(Benv))
    end.

%% Recognizes an unshadowed `(<len-op> ctr)` call on an unmutated variable and returns `(ctr-type . var-name)`.
xa_o2_bce_len_call_var(Expr, Shad, Funs, Mset) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        al_pairp(al_cdr(Expr)) andalso
        al_null(al_cdr(al_cdr(Expr)))) of
        true ->
            Hn = al_str(al_car(Expr)),
            A0 = al_nth(1, Expr),
            Ltp = xa_o2_bce_len_op_typ(Hn),
            case ((not (Ltp =:= nil orelse Ltp =:= [])) andalso
                al_truthy(xa_o2_bce_unshad_bi_p(Hn, Shad, Funs)) andalso
                is_atom(A0) andalso
                (not (al_str(A0) =:= "t")) andalso
                (not (al_str(A0) =:= "nil")) andalso
                al_null(xa_sb_has_p(al_str(A0), Mset))) of
                true -> al_cons(Ltp, al_str(A0));
                false -> nil
            end;
        false -> nil
    end.

%% Path-refines `benv` from an `e1 < e2` or `e1 <= e2` fact (deriving `ge0`, `maxk`, `lelen`, and `ltbnd`
%% including `len - k`).
xa_o2_bce_narrow_cmp_lt(Cop, Isfx, E1, E2, Benv, Funs, Mset) ->
    Shad = xa_o2_bce_env_shad(Benv),
    Tenv = xa_o2_bce_env_tenv(Benv),
    Ge0 = xa_o2_bce_env_ge0(Benv),
    Lelen = xa_o2_bce_env_lelen(Benv),
    Ltbnd = xa_o2_bce_env_ltbnd(Benv),
    Maxk = xa_o2_bce_env_maxk(Benv),
    case (is_number(E1) andalso al_truthy(xa_fixnum_fits(E1))) of
        true -> case (is_atom(E2) andalso al_null(xa_sb_has_p(al_str(E2), Mset))) of
            true ->
                Nm2 = al_str(E2),
                Ntenv2 = case al_truthy(Isfx) of
                    true -> xa_avl_put(Nm2, 1, Tenv);
                    false -> Tenv
                end,
                Nge2 = case ((al_truthy(Isfx) orelse al_truthy(xa_o2_bce_known_fix_p(Nm2, Benv))) andalso
                    (((Cop =:= lt) andalso (E1 >= -1)) orelse ((Cop =:= le) andalso (E1 >= 0)))) of
                    true -> xa_avl_put(Nm2, true, Ge0);
                    false -> Ge0
                end,
                xa_o2_bce_env_mk(Shad, Ntenv2, Nge2, Lelen, Ltbnd, Maxk);
            false -> Benv
        end;
        false -> case (al_null(is_atom(E1)) orelse (not al_null(xa_sb_has_p(al_str(E1), Mset)))) of
            true -> Benv;
            false -> Nm = al_str(E1),
            Ntenv = case al_truthy(Isfx) of
                true -> xa_avl_put(Nm, 1, Tenv);
                false -> Tenv
            end,
            Isfix = case Isfx of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_o2_bce_known_fix_p(Nm, Benv)
            end,
            case (is_number(E2) andalso al_truthy(xa_fixnum_fits(E2))) of
                true -> Ub = case (Cop =:= lt) of
                    true -> (E2 - 1);
                    false -> E2
                end,
                xa_o2_bce_env_mk(
                    Shad,
                    Ntenv,
                    Ge0,
                    Lelen,
                    Ltbnd,
                    case al_truthy(Isfix) of
                        true -> xa_o2_bce_add_maxk(Nm, Ub, Maxk);
                        false -> Maxk
                    end
                );
                false -> case is_atom(E2) of
                    true -> Nltb = case al_null(xa_sb_has_p(al_str(E2), Mset)) of
                        true -> xa_o2_bce_add_ltbnd(Nm, al_cons(var, al_str(E2)), Ltbnd);
                        false -> Ltbnd
                    end,
                    xa_o2_bce_env_mk(Shad, Ntenv, Ge0, Lelen, Nltb, Maxk);
                    false -> Lc = xa_o2_bce_len_call_var(E2, Shad, Funs, Mset),
                    case (not (Lc =:= nil orelse Lc =:= [])) of
                        true -> Nlel = case al_truthy(Isfix) of
                            true -> xa_o2_bce_add_lelen(Nm, al_cdr(Lc), Lelen);
                            false -> Lelen
                        end,
                        xa_o2_bce_env_mk(
                            Shad,
                            Ntenv,
                            Ge0,
                            Nlel,
                            xa_o2_bce_add_ltbnd(Nm, al_cons(len, al_cdr(Lc)), Ltbnd),
                            Maxk
                        );
                        false -> case ((is_list(E2) andalso E2 =/= []) andalso
                            is_atom(al_car(E2)) andalso
                            (xa_list_len(al_cdr(E2)) =:= 2)) of
                            true -> Rhn = al_str(al_car(E2)),
                            case (((Rhn =:= "fx-") orelse (Rhn =:= "-")) andalso
                                al_truthy(xa_o2_bce_unshad_bi_p(Rhn, Shad, Funs))) of
                                true ->
                                    Ra0 = al_nth(1, E2),
                                    Rk = al_nth(2, E2),
                                    case (is_number(Rk) andalso (Rk >= 0) andalso al_truthy(xa_fixnum_fits(Rk))) of
                                        true ->
                                            Rlc = xa_o2_bce_len_call_var(Ra0, Shad, Funs, Mset),
                                            case (not (Rlc =:= nil orelse Rlc =:= [])) of
                                                true -> Nlel_1 = case al_truthy(Isfix) of
                                                    true -> xa_o2_bce_add_lelen(Nm, al_cdr(Rlc), Lelen);
                                                    false -> Lelen
                                                end,
                                                xa_o2_bce_env_mk(
                                                    Shad,
                                                    Ntenv,
                                                    Ge0,
                                                    Nlel_1,
                                                    xa_o2_bce_add_ltbnd(Nm, al_cons(len, al_cdr(Rlc)), Ltbnd),
                                                    Maxk
                                                );
                                                false -> case (is_atom(Ra0) andalso
                                                    al_null(xa_sb_has_p(al_str(Ra0), Mset)) andalso
                                                    al_truthy(xa_o2_bce_avl_true(al_str(Ra0), Ge0))) of
                                                    true -> xa_o2_bce_env_mk(
                                                        Shad,
                                                        Ntenv,
                                                        Ge0,
                                                        Lelen,
                                                        xa_o2_bce_add_ltbnd(Nm, al_cons(var, al_str(Ra0)), Ltbnd),
                                                        Maxk
                                                    );
                                                    false -> xa_o2_bce_env_mk(Shad, Ntenv, Ge0, Lelen, Ltbnd, Maxk)
                                                end
                                            end;
                                        false -> xa_o2_bce_env_mk(Shad, Ntenv, Ge0, Lelen, Ltbnd, Maxk)
                                    end;
                                false -> xa_o2_bce_env_mk(Shad, Ntenv, Ge0, Lelen, Ltbnd, Maxk)
                            end;
                            false -> xa_o2_bce_env_mk(Shad, Ntenv, Ge0, Lelen, Ltbnd, Maxk)
                        end
                    end
                end
            end
        end
    end.

%% Path-refines `benv` from an `e1 = e2` equality against a non-negative constant or container `(len ctr)`.
xa_o2_bce_narrow_cmp_eq(Isfx, E1, E2, Benv, Funs, Mset) ->
    Shad = xa_o2_bce_env_shad(Benv),
    Tenv = xa_o2_bce_env_tenv(Benv),
    Ge0 = xa_o2_bce_env_ge0(Benv),
    Lelen = xa_o2_bce_env_lelen(Benv),
    Maxk = xa_o2_bce_env_maxk(Benv),
    case (is_atom(E1) andalso
        al_null(xa_sb_has_p(al_str(E1), Mset)) andalso
        is_number(E2) andalso
        (E2 >= 0) andalso
        al_truthy(xa_fixnum_fits(E2))) of
        true -> Nm = al_str(E1),
        Ntenv = case al_truthy(Isfx) of
            true -> xa_avl_put(Nm, 1, Tenv);
            false -> Tenv
        end,
        case (al_truthy(Isfx) orelse al_truthy(xa_o2_bce_known_fix_p(Nm, Benv))) of
            true ->
                xa_o2_bce_env_mk(
                    Shad,
                    Ntenv,
                    xa_avl_put(Nm, true, Ge0),
                    Lelen,
                    xa_o2_bce_env_ltbnd(Benv),
                    xa_o2_bce_add_maxk(Nm, E2, Maxk)
                );
            false -> Benv
        end;
        false -> case (is_atom(E2) andalso
            al_null(xa_sb_has_p(al_str(E2), Mset)) andalso
            is_number(E1) andalso
            (E1 >= 0) andalso
            al_truthy(xa_fixnum_fits(E1))) of
            true -> Nm_1 = al_str(E2),
            Ntenv_1 = case al_truthy(Isfx) of
                true -> xa_avl_put(Nm_1, 1, Tenv);
                false -> Tenv
            end,
            case (al_truthy(Isfx) orelse al_truthy(xa_o2_bce_known_fix_p(Nm_1, Benv))) of
                true ->
                    xa_o2_bce_env_mk(
                        Shad,
                        Ntenv_1,
                        xa_avl_put(Nm_1, true, Ge0),
                        Lelen,
                        xa_o2_bce_env_ltbnd(Benv),
                        xa_o2_bce_add_maxk(Nm_1, E1, Maxk)
                    );
                false -> Benv
            end;
            false -> Lc2 = case (is_atom(E1) andalso al_null(xa_sb_has_p(al_str(E1), Mset))) of
                true -> xa_o2_bce_len_call_var(E2, Shad, Funs, Mset);
                false -> nil
            end,
            case (not (Lc2 =:= nil orelse Lc2 =:= [])) of
                true ->
                    Nm_2 = al_str(E1),
                    Ntenv_2 = case al_truthy(Isfx) of
                        true -> xa_avl_put(Nm_2, 1, Tenv);
                        false -> Tenv
                    end,
                    case (al_truthy(Isfx) orelse al_truthy(xa_o2_bce_known_fix_p(Nm_2, Benv))) of
                        true ->
                            xa_o2_bce_env_mk(
                                Shad,
                                Ntenv_2,
                                xa_avl_put(Nm_2, true, Ge0),
                                xa_o2_bce_add_lelen(Nm_2, al_cdr(Lc2), Lelen),
                                xa_o2_bce_env_ltbnd(Benv),
                                Maxk
                            );
                        false -> Benv
                    end;
                false ->
                    Lc1 = case (is_atom(E2) andalso al_null(xa_sb_has_p(al_str(E2), Mset))) of
                        true -> xa_o2_bce_len_call_var(E1, Shad, Funs, Mset);
                        false -> nil
                    end,
                    case (not (Lc1 =:= nil orelse Lc1 =:= [])) of
                        true ->
                            Nm_3 = al_str(E2),
                            Ntenv_3 = case al_truthy(Isfx) of
                                true -> xa_avl_put(Nm_3, 1, Tenv);
                                false -> Tenv
                            end,
                            case (al_truthy(Isfx) orelse al_truthy(xa_o2_bce_known_fix_p(Nm_3, Benv))) of
                                true ->
                                    xa_o2_bce_env_mk(
                                        Shad,
                                        Ntenv_3,
                                        xa_avl_put(Nm_3, true, Ge0),
                                        xa_o2_bce_add_lelen(Nm_3, al_cdr(Lc1), Lelen),
                                        xa_o2_bce_env_ltbnd(Benv),
                                        Maxk
                                    );
                                false -> Benv
                            end;
                        false -> Benv
                    end
            end
        end
    end.

%% Explicit-stack path-refiner propagating `and`/`or`/`not`, container predicates, and integer comparisons into `benv`.
xa_o2_bce_narrow_loop(Wl, Benv, Funs, Mset) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Benv;
        false ->
            It = al_car(Wl),
            Rem = al_cdr(Wl),
            E = al_car(It),
            Wt = al_cdr(It),
            case (al_null((is_list(E) andalso E =/= [])) orelse al_null(is_atom(al_car(E)))) of
                true -> xa_o2_bce_narrow_loop(Rem, Benv, Funs, Mset);
                false ->
                    Hn = al_str(al_car(E)),
                    Args = al_cdr(E),
                    Shad = xa_o2_bce_env_shad(Benv),
                    case (al_truthy(Wt) andalso (Hn =:= "and")) of
                        true -> xa_o2_bce_narrow_loop(
                            xa_air_opt_kd_add_ref_aliases(lists:reverse(Args), true, Rem),
                            Benv,
                            Funs,
                            Mset
                        );
                        false -> case ((Wt =:= nil orelse Wt =:= []) andalso (Hn =:= "or")) of
                            true -> xa_o2_bce_narrow_loop(
                                xa_air_opt_kd_add_ref_aliases(lists:reverse(Args), nil, Rem),
                                Benv,
                                Funs,
                                Mset
                            );
                            false -> case (((Hn =:= "not") orelse (Hn =:= "null")) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_null(al_cdr(Args)) andalso
                                al_truthy(xa_o2_bce_unshad_bi_p(Hn, Shad, Funs))) of
                                true -> xa_o2_bce_narrow_loop(
                                    al_cons(al_cons(al_car(Args), (Wt =:= nil orelse Wt =:= [])), Rem),
                                    Benv,
                                    Funs,
                                    Mset
                                );
                                false -> case al_null(xa_o2_bce_unshad_bi_p(Hn, Shad, Funs)) of
                                    true -> xa_o2_bce_narrow_loop(Rem, Benv, Funs, Mset);
                                    false -> Pt = case (al_truthy(Wt) andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                        true -> xa_o2_bce_pred_typ(Hn);
                                        false -> nil
                                    end,
                                    case ((not (Pt =:= nil orelse Pt =:= [])) andalso
                                        is_atom(al_car(Args)) andalso
                                        al_null(xa_sb_has_p(al_str(al_car(Args)), Mset))) of
                                        true -> Nbenv = xa_o2_bce_env_mk(
                                            Shad,
                                            xa_avl_put(al_str(al_car(Args)), Pt, xa_o2_bce_env_tenv(Benv)),
                                            xa_o2_bce_env_ge0(Benv),
                                            xa_o2_bce_env_lelen(Benv),
                                            xa_o2_bce_env_ltbnd(Benv),
                                            xa_o2_bce_env_maxk(Benv)
                                        ),
                                        xa_o2_bce_narrow_loop(Rem, Nbenv, Funs, Mset);
                                        false -> case (xa_list_len(Args) =:= 2) of
                                            true -> Cop = xa_o2_bce_cmp_op(Hn, Wt),
                                            case (Cop =:= nil orelse Cop =:= []) of
                                                true -> xa_o2_bce_narrow_loop(Rem, Benv, Funs, Mset);
                                                false ->
                                                    Isfx = xa_o2_bce_fx_cmp_op_p(Hn),
                                                    Nbenv_1 = case ((Cop =:= lt) orelse (Cop =:= le)) of
                                                        true -> xa_o2_bce_narrow_cmp_lt(Cop, Isfx, al_car(Args), al_nth(1, Args), Benv, Funs, Mset);
                                                        false -> case (Cop =:= gt) of
                                                            true -> xa_o2_bce_narrow_cmp_lt(lt, Isfx, al_nth(1, Args), al_car(Args), Benv, Funs, Mset);
                                                            false -> case (Cop =:= ge) of
                                                                true -> xa_o2_bce_narrow_cmp_lt(le, Isfx, al_nth(1, Args), al_car(Args), Benv, Funs, Mset);
                                                                false -> xa_o2_bce_narrow_cmp_eq(Isfx, al_car(Args), al_nth(1, Args), Benv, Funs, Mset)
                                                            end
                                                        end
                                                    end,
                                                    xa_o2_bce_narrow_loop(Rem, Nbenv_1, Funs, Mset)
                                            end;
                                            false -> xa_o2_bce_narrow_loop(Rem, Benv, Funs, Mset)
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Refines `benv` along the true (`wt=t`) or false (`wt=nil`) branch of a condition expression `tst`.
xa_o2_bce_narrow(Tst, Wt, Benv, Funs, Mset) ->
    xa_o2_bce_narrow_loop([al_cons(Tst, Wt)], Benv, Funs, Mset).

%% Checks whether a variable has an upper bound (`lelen`, `maxk`, or `ltbnd`) preventing `i + k` fixnum overflow.
xa_o2_bce_var_bounded_p(Nm, Benv) ->
    case (al_truthy(xa_o2_bce_avl_true(Nm, xa_o2_bce_env_lelen(Benv))) orelse
        al_truthy(xa_o2_bce_avl_true(Nm, xa_o2_bce_env_maxk(Benv)))) of
        true -> true;
        false ->
            Hit = xa_avl_get(Nm, xa_o2_bce_env_ltbnd(Benv)),
            case ((Hit =:= nil orelse Hit =:= []) orelse al_null(al_cdr(Hit))) of
                true -> nil;
                false -> xa_o2_bce_ltbnd_bounded_p(al_cdr(Hit), Benv)
            end
    end.

%% Checks whether any `ltbnd` target of a variable is a container length or itself upper-bounded in `lelen`/`maxk`.
xa_o2_bce_ltbnd_bounded_p(Bnds, Benv) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> nil;
        false ->
            B = al_car(Bnds),
            case (al_car(B) =:= len) of
                true -> true;
                false ->
                    Bnm = al_cdr(B),
                    case (al_truthy(xa_o2_bce_avl_true(Bnm, xa_o2_bce_env_lelen(Benv))) orelse
                        al_truthy(xa_o2_bce_avl_true(Bnm, xa_o2_bce_env_maxk(Benv)))) of
                        true -> true;
                        false -> xa_o2_bce_ltbnd_bounded_p(al_cdr(Bnds), Benv)
                    end
            end
    end.

%% Checks whether an operand is bounded above (safe fixnum constant, bounded variable, or length call) so `+
%% k` cannot overflow.
xa_o2_bce_expr_bounded_p(Expr, Benv, Funs, Mset) ->
    case is_number(Expr) of
        true -> case al_truthy(xa_fixnum_fits(Expr)) of true -> (Expr =< 1000000000000); false -> nil end;
        false -> case is_atom(Expr) of
            true -> xa_o2_bce_var_bounded_p(al_str(Expr), Benv);
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                is_atom(al_car(Expr)) andalso
                al_pairp(al_cdr(Expr)) andalso
                al_null(al_cdr(al_cdr(Expr)))) of
                true -> Hn = al_str(al_car(Expr)),
                case al_truthy(xa_o2_bce_ge0_len_op_p(Hn)) of
                    true ->
                        xa_o2_bce_unshad_bi_p(Hn, xa_o2_bce_env_shad(Benv), Funs);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Proves `(+ a k) >= 0` without fixnum overflow when `a` is non-negative/bounded and `0 <= k <= 1024`.
xa_o2_bce_add_ge0_pair_p(A, K, Benv, Funs, Mset) ->
    case (al_null(is_number(K)) orelse (K < 0) orelse al_null(xa_fixnum_fits(K))) of
        true -> nil;
        false -> case is_number(A) of
            true -> case (A >= 0) of
                true ->
                    case al_truthy(xa_fixnum_fits(A)) of
                        true ->
                            begin
                                S = (A + K),
                                case (S >= 0) of true -> xa_fixnum_fits(S); false -> nil end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (K =< 1024) of
                true ->
                    case al_truthy(xa_o2_bce_expr_bounded_p(A, Benv, Funs, Mset)) of
                        true ->
                            case is_atom(A) of
                                true -> xa_o2_bce_avl_true(al_str(A), xa_o2_bce_env_ge0(Benv));
                                false -> (is_list(A) andalso A =/= [])
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Proves an argument expression is statically `>= 0` (non-negative constant, `ge0` var, length call, or
%% bounded `a + k`).
xa_o2_bce_arg_ge0_p(Expr, Benv, Funs, Mset) ->
    case is_number(Expr) of
        true -> case (Expr >= 0) of true -> xa_fixnum_fits(Expr); false -> nil end;
        false -> case is_atom(Expr) of
            true -> xa_o2_bce_avl_true(al_str(Expr), xa_o2_bce_env_ge0(Benv));
            false -> case (al_null((is_list(Expr) andalso Expr =/= [])) orelse al_null(is_atom(al_car(Expr)))) of
                true -> nil;
                false -> Hn = al_str(al_car(Expr)),
                Args = al_cdr(Expr),
                Argc = xa_list_len(Args),
                case al_null(xa_o2_bce_unshad_bi_p(Hn, xa_o2_bce_env_shad(Benv), Funs)) of
                    true -> nil;
                    false -> case (Argc =:= 1) of
                        true -> xa_o2_bce_ge0_len_op_p(Hn);
                        false -> case ((Argc =:= 2) andalso ((Hn =:= "fx+") orelse (Hn =:= "+"))) of
                            true -> case xa_o2_bce_add_ge0_pair_p(al_car(Args), al_nth(1, Args), Benv, Funs, Mset) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_o2_bce_add_ge0_pair_p(al_nth(1, Args), al_car(Args), Benv, Funs, Mset)
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Collects `(ctr-type . ctr-var)` pairs proving `expr <= (len ctr)` (handling `(len v)`, `lelen` vars, and `x - c`).
xa_o2_bce_expr_lelen_pairs(Expr, Benv, Funs, Mset) ->
    Lc = xa_o2_bce_len_call_var(Expr, xa_o2_bce_env_shad(Benv), Funs, Mset),
    case (not (Lc =:= nil orelse Lc =:= [])) of
        true -> [Lc];
        false -> case is_atom(Expr) of
            true -> Hit = xa_avl_get(al_str(Expr), xa_o2_bce_env_lelen(Benv)),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false -> xa_o2_bce_wrap_any_vars(al_cdr(Hit), nil)
            end;
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                is_atom(al_car(Expr)) andalso
                (xa_list_len(al_cdr(Expr)) =:= 2)) of
                true -> Hn = al_str(al_car(Expr)),
                case (((Hn =:= "fx-") orelse (Hn =:= "-")) andalso
                    al_truthy(xa_o2_bce_unshad_bi_p(Hn, xa_o2_bce_env_shad(Benv), Funs))) of
                    true ->
                        C = al_nth(2, Expr),
                        case (is_number(C) andalso (C >= 0) andalso (C =< 1024)) of
                            true ->
                                A0 = al_nth(1, Expr),
                                Lc0 = xa_o2_bce_len_call_var(A0, xa_o2_bce_env_shad(Benv), Funs, Mset),
                                case (not (Lc0 =:= nil orelse Lc0 =:= [])) of
                                    true -> [Lc0];
                                    false -> case is_atom(A0) of
                                        true -> Hit_1 = xa_avl_get(al_str(A0), xa_o2_bce_env_lelen(Benv)),
                                        case ((not (Hit_1 =:= nil orelse Hit_1 =:= [])) andalso
                                            al_truthy(xa_o2_bce_avl_true(al_str(A0), xa_o2_bce_env_ge0(Benv)))) of
                                            true -> xa_o2_bce_wrap_any_vars(al_cdr(Hit_1), nil);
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
            end
        end
    end.

%% Wraps bare container variable names as `("any" . var)` pairs for uniform `lelen` matching.
xa_o2_bce_wrap_any_vars(Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false -> xa_o2_bce_wrap_any_vars(al_cdr(Vs), al_cons(al_cons("any", al_car(Vs)), Acc))
    end.

%% Verifies an argument's `lelen` proof matches container argument `vnm` and confirms `vnm` has a valid
%% indexed container type.
xa_o2_bce_lelen_match_vk_p(Pairs, Vnm, PtK, Tenv) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> nil;
        false ->
            P = al_car(Pairs),
            Ltp = al_car(P),
            Lvn = al_cdr(P),
            case (Lvn =:= Vnm) of
                true ->
                    case al_truthy(xa_o2_bce_ctr_typ_p(PtK)) of
                        true -> true;
                        false -> case ((not (Ltp =:= "any")) andalso al_truthy(xa_o2_bce_ctr_typ_p(Ltp))) of
                            true -> true;
                            false -> Thit = xa_avl_get(Vnm, Tenv),
                            case (not (Thit =:= nil orelse Thit =:= [])) of
                                true ->
                                    xa_o2_bce_ctr_typ_p(al_cdr(Thit));
                                false -> nil
                            end
                        end
                    end;
                false -> xa_o2_bce_lelen_match_vk_p(al_cdr(Pairs), Vnm, PtK, Tenv)
            end
    end.

%% Builds an AVL set of shadowed variable names to purge stale relational BCE facts.
xa_o2_bce_names_to_set(Names, Acc) ->
    case ((Names =:= nil orelse Names =:= []) orelse al_null((is_list(Names) andalso Names =/= []))) of
        true -> Acc;
        false ->
            X = al_car(Names),
            Nacc = case is_atom(X) of
                true -> xa_avl_put(al_str(X), true, Acc);
                false -> case is_list(X) of
                    true -> xa_avl_put(X, true, Acc);
                    false -> Acc
                end
            end,
            xa_o2_bce_names_to_set(al_cdr(Names), Nacc)
    end.

%% Removes shadowed container variable names from one variable's `lelen` target list.
xa_o2_bce_filter_lelen_vals(Vs, Badset, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vs),
            xa_o2_bce_filter_lelen_vals(
                al_cdr(Vs),
                Badset,
                case al_null(xa_sb_has_p(V, Badset)) of
                    true -> al_cons(V, Acc);
                    false -> Acc
                end
            )
    end.

%% Removes bounds referencing shadowed variables from one variable's `ltbnd` target list.
xa_o2_bce_filter_ltbnd_vals(Bs, Badset, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bs),
            xa_o2_bce_filter_ltbnd_vals(
                al_cdr(Bs),
                Badset,
                case al_null(xa_sb_has_p(al_cdr(B), Badset)) of
                    true -> al_cons(B, Acc);
                    false -> Acc
                end
            )
    end.

%% Prunes invalidated variables from each key's `ltbnd` or `lelen` fact list in a BCE map, dropping keys whose entries empty out.
xa_o2_bce_purge_keys(Ks, Tr, Islt, Badset, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Val = maps:get(K, Tr, nil),
            case (Val =:= nil orelse Val =:= []) of
                true -> xa_o2_bce_purge_keys(al_cdr(Ks), Tr, Islt, Badset, Acc);
                false ->
                    Fval = case al_truthy(Islt) of
                        true -> xa_o2_bce_filter_ltbnd_vals(Val, Badset, nil);
                        false -> xa_o2_bce_filter_lelen_vals(Val, Badset, nil)
                    end,
                    Nacc = case (Fval =:= Val) of
                        true -> Acc;
                        false -> case (Fval =:= nil orelse Fval =:= []) of
                            true -> xa_o2_bce_del_key(Acc, K);
                            false -> xa_avl_put(K, Fval, Acc)
                        end
                    end,
                    xa_o2_bce_purge_keys(al_cdr(Ks), Tr, Islt, Badset, Nacc)
            end
    end.

%% Purges all relational `lelen`/`ltbnd` facts targeting any variable in `names` when those names are rebound.
xa_o2_bce_purge_targets_benv(Names, Benv) ->
    Olel = xa_o2_bce_env_lelen(Benv),
    Oltb = xa_o2_bce_env_ltbnd(Benv),
    case ((Olel =:= nil orelse Olel =:= []) andalso (Oltb =:= nil orelse Oltb =:= [])) of
        true -> Benv;
        false ->
            Badset = xa_o2_bce_names_to_set(Names, nil),
            case (Badset =:= nil orelse Badset =:= []) of
                true -> Benv;
                false ->
                    Nlel = case (Olel =:= nil orelse Olel =:= []) of
                        true -> nil;
                        false -> xa_o2_bce_purge_keys(maps:keys(Olel), Olel, nil, Badset, Olel)
                    end,
                    Nltb = case (Oltb =:= nil orelse Oltb =:= []) of
                        true -> nil;
                        false -> xa_o2_bce_purge_keys(maps:keys(Oltb), Oltb, true, Badset, Oltb)
                    end,
                    case ((Nlel =:= Olel) andalso (Nltb =:= Oltb)) of
                        true -> Benv;
                        false ->
                            xa_o2_bce_env_mk(
                                xa_o2_bce_env_shad(Benv),
                                xa_o2_bce_env_tenv(Benv),
                                xa_o2_bce_env_ge0(Benv),
                                Nlel,
                                Nltb,
                                xa_o2_bce_env_maxk(Benv)
                            )
                    end
            end
    end.

%% Clears all direct `tenv`/`ge0`/`lelen`/`ltbnd`/`maxk` facts for newly bound/shadowed variable names in `benv`.
xa_o2_bce_clear_names_benv(Names, Benv) ->
    case ((Names =:= nil orelse Names =:= []) orelse al_null((is_list(Names) andalso Names =/= []))) of
        true -> Benv;
        false ->
            X = al_car(Names),
            Nm = case is_atom(X) of
                true -> al_str(X);
                false -> case is_list(X) of
                    true -> X;
                    false -> nil
                end
            end,
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xa_o2_bce_clear_names_benv(al_cdr(Names), Benv);
                false ->
                    Nshad = xa_avl_put(Nm, true, xa_o2_bce_env_shad(Benv)),
                    Ntenv = xa_avl_put(Nm, 0, xa_o2_bce_env_tenv(Benv)),
                    Nge0 = xa_o2_bce_del_key(xa_o2_bce_env_ge0(Benv), Nm),
                    Nlel = xa_o2_bce_del_key(xa_o2_bce_env_lelen(Benv), Nm),
                    Nltb = xa_o2_bce_del_key(xa_o2_bce_env_ltbnd(Benv), Nm),
                    Nmx = xa_o2_bce_del_key(xa_o2_bce_env_maxk(Benv), Nm),
                    xa_o2_bce_clear_names_benv(al_cdr(Names), xa_o2_bce_env_mk(Nshad, Ntenv, Nge0, Nlel, Nltb, Nmx))
            end
    end.

%% Soundly updates `benv` on lexical rebinding by clearing direct facts and purging relational bounds on shadowed names.
xa_o2_bce_shadow_names_benv(Names, Mset, Benv) ->
    xa_o2_bce_purge_targets_benv(Names, xa_o2_bce_clear_names_benv(Names, Benv)).

%% Propagates gradual type, `ge0`, `lelen`, `ltbnd`, and `maxk` facts from an unmutated `let`/`let*` RHS
%% into `cur-benv`.
xa_o2_bce_bind_one_fact(Vn, Rhs, OuterBenv, CurBenv, Tstate, Funs, Mset) ->
    case (not al_null(xa_sb_has_p(Vn, Mset))) of
        true -> CurBenv;
        false ->
            Rt = xa_typ_infer_val(Rhs, xa_o2_bce_env_tenv(OuterBenv), Tstate),
            Ntenv = xa_avl_put(Vn, Rt, xa_o2_bce_env_tenv(CurBenv)),
            Nge0 = case al_truthy(xa_o2_bce_arg_ge0_p(Rhs, OuterBenv, Funs, Mset)) of
                true -> xa_avl_put(Vn, true, xa_o2_bce_env_ge0(CurBenv));
                false -> xa_o2_bce_env_ge0(CurBenv)
            end,
            Ps = xa_o2_bce_expr_lelen_pairs(Rhs, OuterBenv, Funs, Mset),
            Nlel = xa_o2_bce_add_lelen_list(Vn, Ps, xa_o2_bce_env_lelen(CurBenv)),
            Nltb = case (is_atom(Rhs) andalso al_null(xa_sb_has_p(al_str(Rhs), Mset))) of
                true ->
                    Rhit = xa_avl_get(al_str(Rhs), xa_o2_bce_env_ltbnd(OuterBenv)),
                    case ((Rhit =:= nil orelse Rhit =:= []) orelse al_null(al_cdr(Rhit))) of
                        true -> xa_o2_bce_env_ltbnd(CurBenv);
                        false -> xa_avl_put(Vn, al_cdr(Rhit), xa_o2_bce_env_ltbnd(CurBenv))
                    end;
                false -> xa_o2_bce_env_ltbnd(CurBenv)
            end,
            Nmx = case (is_number(Rhs) andalso al_truthy(xa_fixnum_fits(Rhs))) of
                true -> xa_o2_bce_add_maxk(Vn, Rhs, xa_o2_bce_env_maxk(CurBenv));
                false -> case (is_atom(Rhs) andalso al_null(xa_sb_has_p(al_str(Rhs), Mset))) of
                    true -> Mhit = xa_avl_get(al_str(Rhs), xa_o2_bce_env_maxk(OuterBenv)),
                    case ((not (Mhit =:= nil orelse Mhit =:= [])) andalso is_number(al_cdr(Mhit))) of
                        true -> xa_o2_bce_add_maxk(Vn, al_cdr(Mhit), xa_o2_bce_env_maxk(CurBenv));
                        false -> xa_o2_bce_env_maxk(CurBenv)
                    end;
                    false -> xa_o2_bce_env_maxk(CurBenv)
                end
            end,
            xa_o2_bce_env_mk(xa_o2_bce_env_shad(CurBenv), Ntenv, Nge0, Nlel, Nltb, Nmx)
    end.

%% Inserts every container variable from a list of `lelen` pairs into `vn`'s `lelen` entry.
xa_o2_bce_add_lelen_list(Vn, Ps, Lelen) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Lelen;
        false -> xa_o2_bce_add_lelen_list(Vn, al_cdr(Ps), xa_o2_bce_add_lelen(Vn, al_cdr(al_car(Ps)), Lelen))
    end.

%% Counts occurrences of variable `nm` in a `let` binding list to guard against duplicate-binder unsoundness.
xa_o2_bce_count_bnd(Bnds, Nm, Cnt) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Cnt;
        false -> case (al_str(xa_mac_bnd_var(al_car(Bnds))) =:= Nm) of
            true -> xa_o2_bce_count_bnd(al_cdr(Bnds), Nm, (Cnt + 1));
            false -> xa_o2_bce_count_bnd(al_cdr(Bnds), Nm, Cnt)
        end
    end.

%% Propagates BCE facts across all non-duplicate parallel `let` bindings.
xa_o2_bce_bind_let_facts(Bnds, Allb, OuterBenv, CurBenv, Tstate, Funs, Mset) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> CurBenv;
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse al_null(al_pairp(al_cdr(B0)))) of
                true -> xa_o2_bce_bind_let_facts(al_cdr(Bnds), Allb, OuterBenv, CurBenv, Tstate, Funs, Mset);
                false ->
                    Vn = al_str(xa_mac_bnd_var(B0)),
                    Nb = case (xa_o2_bce_count_bnd(Allb, Vn, 0) > 1) of
                        true -> CurBenv;
                        false -> xa_o2_bce_bind_one_fact(Vn, al_nth(1, B0), OuterBenv, CurBenv, Tstate, Funs, Mset)
                    end,
                    xa_o2_bce_bind_let_facts(al_cdr(Bnds), Allb, OuterBenv, Nb, Tstate, Funs, Mset)
            end
    end.

%% Checks that a self-recursive call passes both bound parameter `j` and container parameter `k` unchanged
%% and unshadowed.
xa_o2_bce_self_pair_ok_p(Args, Pnames, J, K, Pshad) ->
    Pnj = al_nth(J, Pnames),
    Pnk = al_nth(K, Pnames),
    Aj = al_nth(J, Args),
    Ak = al_nth(K, Args),
    (is_atom(Aj) andalso
        (al_str(Aj) =:= Pnj) andalso
        al_null(xa_sb_has_p(Pnj, Pshad)) andalso
        is_atom(Ak) andalso
        (al_str(Ak) =:= Pnk) andalso
        al_null(xa_sb_has_p(Pnk, Pshad))).

%% Retains only `(j . k)` `lelen` candidate pairs that a self-recursive call preserves unchanged.
xa_o2_bce_self_filter_lelen(Pairs, Args, Pnames, Pshad, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pr = al_car(Pairs),
            case al_truthy(xa_o2_bce_self_pair_ok_p(Args, Pnames, al_car(Pr), al_cdr(Pr), Pshad)) of
                true -> xa_o2_bce_self_filter_lelen(al_cdr(Pairs), Args, Pnames, Pshad, al_cons(Pr, Acc));
                false -> xa_o2_bce_self_filter_lelen(al_cdr(Pairs), Args, Pnames, Pshad, Acc)
            end
    end.

%% Filters `(j . k)` `lelen` candidate pairs against an external call site's proven `arg_j <= (len arg_k)` facts.
xa_o2_bce_filter_ext_lelen(Pairs, Args, Ptypes, Benv, Funs, Mset, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pr = al_car(Pairs),
            J = al_car(Pr),
            K = al_cdr(Pr),
            Ak = al_nth(K, Args),
            Ok = case is_atom(Ak) of
                true ->
                    begin
                        Vnm = al_str(Ak),
                        case (not (Vnm =:= "t")) of
                            true ->
                                case (not (Vnm =:= "nil")) of
                                    true ->
                                        case al_null(xa_sb_has_p(Vnm, Mset)) of
                                            true ->
                                                begin
                                                    Ps = xa_o2_bce_expr_lelen_pairs(al_nth(J, Args), Benv, Funs, Mset),
                                                    PtK = case (Ptypes =:= nil orelse Ptypes =:= []) of
                                                        true -> 0;
                                                        false -> al_nth(K, Ptypes)
                                                    end,
                                                    xa_o2_bce_lelen_match_vk_p(Ps, Vnm, PtK, xa_o2_bce_env_tenv(Benv))
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end,
            case al_truthy(Ok) of
                true -> xa_o2_bce_filter_ext_lelen(al_cdr(Pairs), Args, Ptypes, Benv, Funs, Mset, al_cons(Pr, Acc));
                false -> xa_o2_bce_filter_ext_lelen(al_cdr(Pairs), Args, Ptypes, Benv, Funs, Mset, Acc)
            end
    end.

%% Verifies an incremented loop index `i + k` is guarded by `i < (len ctr)` or `i < bound_j` for a proven `lelen` pair.
xa_o2_bce_self_lelen_ub_p(Ltb, Pshad, Ge0, Lepairs, Pnames) ->
    case (Ltb =:= nil orelse Ltb =:= []) of
        true -> nil;
        false ->
            B = al_car(Ltb),
            case (al_car(B) =:= len) of
                true ->
                    case (al_truthy(xa_str_in_list_p(al_cdr(B), Pnames)) andalso al_null(xa_sb_has_p(al_cdr(B), Pshad))) of
                        true -> true;
                        false -> xa_o2_bce_self_lelen_ub_p(al_cdr(Ltb), Pshad, Ge0, Lepairs, Pnames)
                    end;
                false ->
                    Bj = al_cdr(B),
                    case (al_null(xa_sb_has_p(Bj, Pshad)) andalso
                        al_truthy(xa_o2_bce_avl_true(Bj, Ge0)) andalso
                        al_truthy(xa_o2_bce_has_pj_in_pairs_p(Bj, Pnames, Lepairs))) of
                        true -> true;
                        false -> xa_o2_bce_self_lelen_ub_p(al_cdr(Ltb), Pshad, Ge0, Lepairs, Pnames)
                    end
            end
    end.

%% Checks whether parameter name `pj` is the upper-bound variable of any active `(j . k)` `lelen` pair.
xa_o2_bce_has_pj_in_pairs_p(Pj, Pnames, Lepairs) ->
    case (Lepairs =:= nil orelse Lepairs =:= []) of
        true -> nil;
        false ->
            Pr = al_car(Lepairs),
            case (al_nth(al_car(Pr), Pnames) =:= Pj) of
                true -> true;
                false -> xa_o2_bce_has_pj_in_pairs_p(Pj, Pnames, al_cdr(Lepairs))
            end
    end.

%% Proves a self-recursive step `(fx+ i k)` (`1 <= k <= 1024`) stays `>= 0` without overflow because `i` is
%% `ge0` and upper-bounded (by a parameter's length, a bounded parameter, or a constant `maxk`).
xa_o2_bce_self_step_ge0_p(Arg, Pn, Pshad, Benv, Lepairs, Funs, Pnames) ->
    case (al_null((is_list(Arg) andalso Arg =/= [])) orelse al_null(is_atom(al_car(Arg)))) of
        true -> nil;
        false ->
            Hn = al_str(al_car(Arg)),
            Args = al_cdr(Arg),
            case ((not (xa_list_len(Args) =:= 2)) orelse
                al_null(xa_o2_bce_unshad_bi_p(Hn, xa_o2_bce_env_shad(Benv), Funs))) of
                true -> nil;
                false -> case ((Hn =:= "fx+") orelse (Hn =:= "+")) of
                    true -> A0 = al_car(Args),
                    A1 = al_nth(1, Args),
                    K = case (is_atom(A0) andalso (al_str(A0) =:= Pn) andalso al_null(xa_sb_has_p(Pn, Pshad))) of
                        true -> A1;
                        false -> case (is_atom(A1) andalso (al_str(A1) =:= Pn) andalso al_null(xa_sb_has_p(Pn, Pshad))) of
                            true -> A0;
                            false -> nil
                        end
                    end,
                    case (is_number(K) andalso (K >= 1) andalso (K =< 1024)) of
                        true ->
                            Lhit = xa_avl_get(Pn, xa_o2_bce_env_ltbnd(Benv)),
                            Ge0 = xa_o2_bce_env_ge0(Benv),
                            case al_truthy(xa_o2_bce_avl_true(Pn, Ge0)) of
                                true ->
                                    case xa_o2_bce_avl_true(Pn, xa_o2_bce_env_maxk(Benv)) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case (not (Lhit =:= nil orelse Lhit =:= [])) of
                                                true ->
                                                    xa_o2_bce_self_lelen_ub_p(al_cdr(Lhit), Pshad, Ge0, Lepairs, Pnames);
                                                false -> nil
                                            end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Intersects `ge0` parameter flags on a self-recursive call, allowing unchanged pass-through, `>= 0` const,
%% or guarded `i + k` steps. `ps` walks the parameter names in step with `flags` and `args`; `pnames` stays the
%% whole list, which the step bound check searches.
xa_o2_bce_merge_self_ge0(Flags, Args, Ps, Pnames, Pshad, Benv, Lepairs, Funs, Acc) ->
    case (Flags =:= nil orelse Flags =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Flg = al_car(Flags),
            case (Flg =:= 0) of
                true ->
                    xa_o2_bce_merge_self_ge0(
                        al_cdr(Flags),
                        al_cdr(Args),
                        al_cdr(Ps),
                        Pnames,
                        Pshad,
                        Benv,
                        Lepairs,
                        Funs,
                        al_cons(0, Acc)
                    );
                false ->
                    A0 = al_car(Args),
                    Pn = al_car(Ps),
                    Ok = case (is_atom(A0) andalso (al_str(A0) =:= Pn) andalso al_null(xa_sb_has_p(Pn, Pshad))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case case is_number(A0) of
                                true ->
                                    case (A0 >= 0) of true -> xa_fixnum_fits(A0); false -> nil end;
                                false -> nil
                            end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_o2_bce_self_step_ge0_p(A0, Pn, Pshad, Benv, Lepairs, Funs, Pnames)
                            end
                    end,
                    xa_o2_bce_merge_self_ge0(
                        al_cdr(Flags),
                        al_cdr(Args),
                        al_cdr(Ps),
                        Pnames,
                        Pshad,
                        Benv,
                        Lepairs,
                        Funs,
                        al_cons(case al_truthy(Ok) of
                            true -> 1;
                            false -> 0
                        end, Acc)
                    )
            end
    end.

%% Intersects `ge0` parameter flags on an external call site using `xa-o2-bce-arg-ge0-p`.
xa_o2_bce_merge_ext_ge0(Flags, Args, Benv, Funs, Mset, Acc) ->
    case (Flags =:= nil orelse Flags =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Flg = al_car(Flags),
            case (Flg =:= 0) of
                true -> xa_o2_bce_merge_ext_ge0(al_cdr(Flags), al_cdr(Args), Benv, Funs, Mset, al_cons(0, Acc));
                false ->
                    Ok = xa_o2_bce_arg_ge0_p(al_car(Args), Benv, Funs, Mset),
                    xa_o2_bce_merge_ext_ge0(
                        al_cdr(Flags),
                        al_cdr(Args),
                        Benv,
                        Funs,
                        Mset,
                        al_cons(case al_truthy(Ok) of
                            true -> 1;
                            false -> 0
                        end, Acc)
                    )
            end
    end.

%% Marks a function as escaped (first-class value or arity mismatch) in the BCE table, clearing all its
%% range invariants.
xa_o2_bce_mark_esc(Nm, Tbl) ->
    Ent = xa_sb_get_val(Nm, Tbl),
    case (Ent =:= nil orelse Ent =:= []) of
        true -> Tbl;
        false -> case al_truthy(al_nth(0, Ent)) of
            true -> Tbl;
            false -> xa_sb_put(Nm, [true, al_nth(1, Ent), nil, nil, nil, nil], Tbl)
        end
    end.

%% Return true if every flag in a BCE `ge0` flag list is already `0`.
xa_o2_bce_flags_all_zero_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case (al_car(Fs) =:= 1) of
            true -> nil;
            false -> xa_o2_bce_flags_all_zero_p(al_cdr(Fs))
        end
    end.

%% Records a direct call site against the BCE table in `lelen`, `ge0`, or `both` mode for fixpoint convergence.
xa_o2_bce_record_call(Hn, Args, Curfn, Mode, Benv, Pshad, Mset, Funs, Finfo, Tstate, Tbl) ->
    Ent = xa_sb_get_val(Hn, Tbl),
    case (Ent =:= nil orelse Ent =:= []) of
        true -> Tbl;
        false -> case al_truthy(al_nth(0, Ent)) of
            true -> Tbl;
            false -> Frec = xa_sb_get_val(Hn, Funs),
            case (not (xa_list_len(Args) =:= al_nth(1, Frec))) of
                true -> xa_o2_bce_mark_esc(Hn, Tbl);
                false ->
                    Olel = al_nth(2, Ent),
                    Oge0 = al_nth(3, Ent),
                    Oseen = al_nth(1, Ent),
                    case (al_truthy(Oseen) andalso
                        (Olel =:= nil orelse Olel =:= []) andalso
                        al_truthy(xa_o2_bce_flags_all_zero_p(Oge0)) andalso
                        al_null(al_nth(4, Ent)) andalso
                        al_null(al_nth(5, Ent))) of
                        true -> Tbl;
                        false ->
                            Fi = xa_sb_get_val(Hn, Finfo),
                            Pnames = al_nth(0, Fi),
                            Ptypes = al_nth(1, Fi),
                            Rel = xa_o2_bce_rel_merge(Hn, Args, Curfn, Ent, Pshad, Mset, Funs, Finfo, Tstate),
                            case (Mode =:= both) of
                                true -> Nlel = case (Olel =:= nil orelse Olel =:= []) of
                                    true -> nil;
                                    false -> case (Hn =:= Curfn) of
                                        true -> xa_o2_bce_self_filter_lelen(Olel, Args, Pnames, Pshad, nil);
                                        false -> xa_o2_bce_filter_ext_lelen(Olel, Args, Ptypes, Benv, Funs, Mset, nil)
                                    end
                                end,
                                Nge0 = case (Hn =:= Curfn) of
                                    true -> xa_o2_bce_merge_self_ge0(Oge0, Args, Pnames, Pnames, Pshad, Benv, Nlel, Funs, nil);
                                    false -> xa_o2_bce_merge_ext_ge0(Oge0, Args, Benv, Funs, Mset, nil)
                                end,
                                Nseen = case Oseen of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        (not (Hn =:= Curfn))
                                end,
                                xa_sb_put(Hn, xa_append_fast([nil, Nseen, Nlel, Nge0], Rel), Tbl);
                                false -> case (Mode =:= lelen) of
                                    true -> Nlel_1 = case (Olel =:= nil orelse Olel =:= []) of
                                        true -> nil;
                                        false -> case (Hn =:= Curfn) of
                                            true -> xa_o2_bce_self_filter_lelen(Olel, Args, Pnames, Pshad, nil);
                                            false -> xa_o2_bce_filter_ext_lelen(Olel, Args, Ptypes, Benv, Funs, Mset, nil)
                                        end
                                    end,
                                    Nseen_1 = case Oseen of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            (not (Hn =:= Curfn))
                                    end,
                                    xa_sb_put(Hn, xa_append_fast([nil, Nseen_1, Nlel_1, Oge0], Rel), Tbl);
                                    false -> Nge0_1 = case (Hn =:= Curfn) of
                                        true -> xa_o2_bce_merge_self_ge0(Oge0, Args, Pnames, Pnames, Pshad, Benv, Olel, Funs, nil);
                                        false -> xa_o2_bce_merge_ext_ge0(Oge0, Args, Benv, Funs, Mset, nil)
                                    end,
                                    Nseen_2 = case Oseen of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            (not (Hn =:= Curfn))
                                    end,
                                    xa_sb_put(Hn, xa_append_fast([nil, Nseen_2, Olel, Nge0_1], Rel), Tbl)
                                end
                            end
                    end
            end
        end
    end.

%% Pushes `and`/`or` operands onto the BCE stack, refining `benv` across short-circuiting left-to-right conditions.
xa_o2_bce_push_andor(Args, Isand, Benv, Pshad, Funs, Mset, Stk) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Stk;
        false -> case al_null(al_cdr(Args)) of
            true -> al_cons([al_car(Args), Benv, Pshad], Stk);
            false -> A0 = al_car(Args),
            Nb = xa_o2_bce_narrow(A0, Isand, Benv, Funs, Mset),
            xa_o2_bce_push_andor(al_cdr(Args), Isand, Nb, Pshad, Funs, Mset, al_cons([A0, Benv, Pshad], Stk))
        end
    end.

%% Pushes `cond` clauses onto the BCE stack, refining each body with its test true and later clauses with
%% earlier tests false.
xa_o2_bce_push_cond(Cls, Benv, Pshad, Funs, Globs, Mset, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_o2_bce_push_cond(al_cdr(Cls), Benv, Pshad, Funs, Globs, Mset, Stk);
                false ->
                    Tst = al_car(Cl),
                    Cbody = al_cdr(Cl),
                    Isdef = xa_o2_tf_cond_kw_p(Tst, xa_o2_bce_env_shad(Benv), Funs, Globs),
                    Tbenv = case al_truthy(Isdef) of
                        true -> Benv;
                        false -> xa_o2_bce_narrow(Tst, true, Benv, Funs, Mset)
                    end,
                    Nbenv = case (al_truthy(Isdef) orelse
                        al_truthy(xa_cond_is_default_p(Tst, xa_avl_get("t", xa_o2_bce_env_shad(Benv))))) of
                        true -> Benv;
                        false -> xa_o2_bce_narrow(Tst, nil, Benv, Funs, Mset)
                    end,
                    S1 = xa_pure_push_items(Cbody, Tbenv, Pshad, Stk),
                    S2 = case al_truthy(Isdef) of
                        true -> S1;
                        false -> al_cons([Tst, Benv, Pshad], S1)
                    end,
                    xa_o2_bce_push_cond(al_cdr(Cls), Nbenv, Pshad, Funs, Globs, Mset, S2)
            end
    end.

%% Pushes `case` clause bodies onto the BCE call-site scanner stack.
xa_o2_bce_push_case(Cls, Benv, Pshad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            S1 = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_pure_push_items(al_cdr(Cl), Benv, Pshad, Stk);
                false -> Stk
            end,
            xa_o2_bce_push_case(al_cdr(Cls), Benv, Pshad, S1)
    end.

%% Sequentially pushes `let*` RHSs, shadowing and propagating BCE facts into each subsequent binding and body.
xa_o2_bce_push_letstar(Bnds, Lbody, Benv, Pshad, Tstate, Funs, Mset, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_pure_push_items(Lbody, Benv, Pshad, Stk);
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse
                al_null(al_pairp(al_cdr(B0))) orelse
                al_null(is_atom(xa_mac_bnd_var(B0)))) of
                true -> xa_o2_bce_push_letstar(al_cdr(Bnds), Lbody, Benv, Pshad, Tstate, Funs, Mset, Stk);
                false ->
                    Vsym = xa_mac_bnd_var(B0),
                    Vn = al_str(Vsym),
                    Rhs = al_nth(1, B0),
                    S1 = al_cons([Rhs, Benv, Pshad], Stk),
                    B1 = xa_o2_bce_shadow_names_benv([Vsym], Mset, Benv),
                    Nb0 = xa_o2_bce_bind_one_fact(Vn, Rhs, Benv, B1, Tstate, Funs, Mset),
                    Nb = xa_o2_bce_purge_targets_benv([Vn], Nb0),
                    xa_o2_bce_push_letstar(al_cdr(Bnds), Lbody, Nb, xa_avl_put(Vn, true, Pshad), Tstate, Funs, Mset, S1)
            end
    end.

%% Pushes only compound expressions and symbols present in `tbl` onto the BCE call-site scanner stack.
xa_o2_bce_push_list_tbl(Xs, Benv, Pshad, Tbl, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false ->
            X = al_car(Xs),
            xa_o2_bce_push_list_tbl(
                al_cdr(Xs),
                Benv,
                Pshad,
                Tbl,
                case ((is_list(X) andalso X =/= []) orelse
                    (is_atom(X) andalso al_truthy(xa_sb_has_p(al_str(X), Tbl)))) of
                    true -> al_cons([X, Benv, Pshad], Stk);
                    false -> Stk
                end
            )
    end.

%% Explicit-stack BCE call-site scanner tracking flow-sensitive `>= 0` and `< (len c)` facts across `if`, `cond`,
%% `and`/`or`, `let`/`let*`, and `while`.
xa_o2_bce_scan_loop(Stk, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Tbl;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, Top),
            Benv = al_nth(1, Top),
            Pshad = al_nth(2, Top),
            Shad = xa_o2_bce_env_shad(Benv),
            case is_atom(Expr) of
                true -> Nm = al_str(Expr),
                case (al_truthy(xa_sb_has_p(Nm, Tbl)) andalso al_null(xa_sb_has_p(Nm, Shad))) of
                    true -> xa_o2_bce_scan_loop(Rem, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, xa_o2_bce_mark_esc(Nm, Tbl));
                    false -> xa_o2_bce_scan_loop(Rem, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_o2_bce_scan_loop(Rem, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true ->
                            xa_o2_bce_scan_loop(
                                xa_o2_bce_push_list_tbl(Expr, Benv, Pshad, Tbl, Rem),
                                Curfn,
                                Mode,
                                Tstate,
                                Funs,
                                Globs,
                                Mset,
                                Finfo,
                                Tbl
                            );
                        false ->
                            case Hd of
                                quote -> xa_o2_bce_scan_loop(Rem, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl);
                                'if' -> Argc = xa_list_len(Args),
                                case ((Argc < 2) orelse (Argc > 3)) of
                                    true ->
                                        xa_o2_bce_scan_loop(
                                            xa_o2_bce_push_list_tbl(Args, Benv, Pshad, Tbl, Rem),
                                            Curfn,
                                            Mode,
                                            Tstate,
                                            Funs,
                                            Globs,
                                            Mset,
                                            Finfo,
                                            Tbl
                                        );
                                    false ->
                                        Tst = al_car(Args),
                                        S1 = case (Argc =:= 3) of
                                            true ->
                                                E2 = al_nth(2, Args),
                                                case ((is_list(E2) andalso E2 =/= []) orelse
                                                    (is_atom(E2) andalso al_truthy(xa_sb_has_p(al_str(E2), Tbl)))) of
                                                    true -> al_cons([E2, xa_o2_bce_narrow(Tst, nil, Benv, Funs, Mset), Pshad], Rem);
                                                    false -> Rem
                                                end;
                                            false -> Rem
                                        end,
                                        E1 = al_nth(1, Args),
                                        S2 = case ((is_list(E1) andalso E1 =/= []) orelse
                                            (is_atom(E1) andalso al_truthy(xa_sb_has_p(al_str(E1), Tbl)))) of
                                            true -> al_cons([E1, xa_o2_bce_narrow(Tst, true, Benv, Funs, Mset), Pshad], S1);
                                            false -> S1
                                        end,
                                        xa_o2_bce_scan_loop(
                                            case ((is_list(Tst) andalso Tst =/= []) orelse
                                                (is_atom(Tst) andalso al_truthy(xa_sb_has_p(al_str(Tst), Tbl)))) of
                                                true -> al_cons([Tst, Benv, Pshad], S2);
                                                false -> S2
                                            end,
                                            Curfn,
                                            Mode,
                                            Tstate,
                                            Funs,
                                            Globs,
                                            Mset,
                                            Finfo,
                                            Tbl
                                        )
                                end;
                                'and' -> xa_o2_bce_scan_loop(
                                    xa_o2_bce_push_andor(Args, true, Benv, Pshad, Funs, Mset, Rem),
                                    Curfn,
                                    Mode,
                                    Tstate,
                                    Funs,
                                    Globs,
                                    Mset,
                                    Finfo,
                                    Tbl
                                );
                                'or' -> xa_o2_bce_scan_loop(
                                    xa_o2_bce_push_andor(Args, nil, Benv, Pshad, Funs, Mset, Rem),
                                    Curfn,
                                    Mode,
                                    Tstate,
                                    Funs,
                                    Globs,
                                    Mset,
                                    Finfo,
                                    Tbl
                                );
                                'cond' -> xa_o2_bce_scan_loop(
                                    xa_o2_bce_push_cond(Args, Benv, Pshad, Funs, Globs, Mset, Rem),
                                    Curfn,
                                    Mode,
                                    Tstate,
                                    Funs,
                                    Globs,
                                    Mset,
                                    Finfo,
                                    Tbl
                                );
                                'case' -> S1_1 = case (is_list(Args) andalso Args =/= []) of
                                    true -> al_cons([al_car(Args), Benv, Pshad], xa_o2_bce_push_case(al_cdr(Args), Benv, Pshad, Rem));
                                    false -> Rem
                                end,
                                xa_o2_bce_scan_loop(S1_1, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl);
                                'let' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                    al_null(al_pairp(al_cdr(Args))) orelse
                                    al_null(xa_o2_sc_let_bnds_ok_p(al_car(Args)))) of
                                    true -> xa_o2_bce_scan_loop(Rem, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl);
                                    false ->
                                        Bnds = al_car(Args),
                                        Bnames = xa_cap_let_names(Bnds, nil),
                                        B1 = xa_o2_bce_shadow_names_benv(Bnames, Mset, Benv),
                                        Nb0 = xa_o2_bce_bind_let_facts(Bnds, Bnds, Benv, B1, Tstate, Funs, Mset),
                                        Nb = xa_o2_bce_purge_targets_benv(Bnames, Nb0),
                                        S1_2 = xa_o2_bce_push_list_tbl(al_cdr(Args), Nb, xa_sym_set_add_list(Bnames, Pshad), Tbl, Rem),
                                        xa_o2_bce_scan_loop(
                                            xa_o2_bce_push_list_tbl(xa_o2_collect_rhss(Bnds, nil), Benv, Pshad, Tbl, S1_2),
                                            Curfn,
                                            Mode,
                                            Tstate,
                                            Funs,
                                            Globs,
                                            Mset,
                                            Finfo,
                                            Tbl
                                        )
                                end;
                                'let*' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                    true -> xa_o2_bce_scan_loop(Rem, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl);
                                    false ->
                                        xa_o2_bce_scan_loop(
                                            xa_o2_bce_push_letstar(al_car(Args), al_cdr(Args), Benv, Pshad, Tstate, Funs, Mset, Rem),
                                            Curfn,
                                            Mode,
                                            Tstate,
                                            Funs,
                                            Globs,
                                            Mset,
                                            Finfo,
                                            Tbl
                                        )
                                end;
                                'mv-let' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                    al_null(al_pairp(al_cdr(Args))) orelse
                                    al_null(xa_asm_proper_list_p(al_car(Args))) orelse
                                    al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                    true -> xa_o2_bce_scan_loop(Rem, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl);
                                    false ->
                                        Vars = al_car(Args),
                                        Nb_1 = xa_o2_bce_shadow_names_benv(Vars, Mset, Benv),
                                        S1_3 = al_cons([al_nth(1, Args), Benv, Pshad], xa_o2_bce_push_list_tbl(al_cdr(al_cdr(Args)), Nb_1, xa_sym_set_add_list(Vars, Pshad), Tbl, Rem)),
                                        xa_o2_bce_scan_loop(S1_3, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl)
                                end;
                                lambda -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                    al_null(xa_asm_proper_list_p(al_car(Args))) orelse
                                    al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                    true -> xa_o2_bce_scan_loop(Rem, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl);
                                    false ->
                                        Ps = al_car(Args),
                                        Nb_2 = xa_o2_bce_shadow_names_benv(Ps, Mset, Benv),
                                        xa_o2_bce_scan_loop(
                                            xa_o2_bce_push_list_tbl(al_cdr(Args), Nb_2, xa_sym_set_add_list(Ps, Pshad), Tbl, Rem),
                                            Curfn,
                                            Mode,
                                            Tstate,
                                            Funs,
                                            Globs,
                                            Mset,
                                            Finfo,
                                            Tbl
                                        )
                                end;
                                _ -> Hn = al_str(Hd),
                                case ((al_len(Hn) > 0) andalso (al_at(Hn, 0) =:= 95)) of
                                    true ->
                                        case (Hn =:= "__xa_vec_lit") of
                                            true -> xa_o2_bce_scan_loop(Rem, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl);
                                            false -> case (Hn =:= "__xa_while") of
                                                true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                    true -> xa_o2_bce_scan_loop(Rem, Curfn, Mode, Tstate, Funs, Globs, Mset, Finfo, Tbl);
                                                    false ->
                                                        S1_4 = xa_o2_bce_push_list_tbl(
                                                            al_cdr(Args),
                                                            xa_o2_bce_narrow(al_car(Args), true, Benv, Funs, Mset),
                                                            Pshad,
                                                            Tbl,
                                                            Rem
                                                        ),
                                                        xa_o2_bce_scan_loop(
                                                            al_cons([al_car(Args), Benv, Pshad], S1_4),
                                                            Curfn,
                                                            Mode,
                                                            Tstate,
                                                            Funs,
                                                            Globs,
                                                            Mset,
                                                            Finfo,
                                                            Tbl
                                                        )
                                                end;
                                                false -> case ((Hn =:= "__xa_setq") orelse (Hn =:= "__xa_uniq")) of
                                                    true -> xa_o2_bce_scan_loop(
                                                        case al_pairp(al_cdr(Args)) of
                                                            true -> al_cons([al_nth(1, Args), Benv, Pshad], Rem);
                                                            false -> Rem
                                                        end,
                                                        Curfn,
                                                        Mode,
                                                        Tstate,
                                                        Funs,
                                                        Globs,
                                                        Mset,
                                                        Finfo,
                                                        Tbl
                                                    );
                                                    false -> Tbl2 = case (al_truthy(xa_sb_has_p(Hn, Tbl)) andalso al_null(xa_sb_has_p(Hn, Shad))) of
                                                        true -> xa_o2_bce_record_call(Hn, Args, Curfn, Mode, Benv, Pshad, Mset, Funs, Finfo, Tstate, Tbl);
                                                        false -> Tbl
                                                    end,
                                                    xa_o2_bce_scan_loop(
                                                        xa_o2_bce_push_list_tbl(Args, Benv, Pshad, Tbl2, Rem),
                                                        Curfn,
                                                        Mode,
                                                        Tstate,
                                                        Funs,
                                                        Globs,
                                                        Mset,
                                                        Finfo,
                                                        Tbl2
                                                    )
                                                end
                                            end
                                        end;
                                    false ->
                                        Tbl2_1 = case (al_truthy(xa_sb_has_p(Hn, Tbl)) andalso al_null(xa_sb_has_p(Hn, Shad))) of
                                            true -> xa_o2_bce_record_call(Hn, Args, Curfn, Mode, Benv, Pshad, Mset, Funs, Finfo, Tstate, Tbl);
                                            false -> Tbl
                                        end,
                                        xa_o2_bce_scan_loop(
                                            xa_o2_bce_push_list_tbl(Args, Benv, Pshad, Tbl2_1, Rem),
                                            Curfn,
                                            Mode,
                                            Tstate,
                                            Funs,
                                            Globs,
                                            Mset,
                                            Finfo,
                                            Tbl2_1
                                        )
                                end
                            end
                    end
                end
            end
    end.

%% Generates all candidate `(bound-param-idx . ctr-param-idx)` `lelen` pairs for unmutated parameters of a
%% `def-` function.
xa_o2_bce_seed_lelen(Pnames, Ptypes, Idx, Allnames, Alltypes, Mset, Seen, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pn = al_car(Pnames),
            Pt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> 0;
                false -> al_car(Ptypes)
            end,
            Rpt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> nil;
                false -> al_cdr(Ptypes)
            end,
            Okj = ((not (Pn =:= "nil")) andalso
                (not (Pn =:= "t")) andalso
                al_null(xa_sb_has_p(Pn, Seen)) andalso
                al_null(xa_sb_has_p(Pn, Mset)) andalso
                ((Pt =:= 0) orelse (Pt =:= 1))),
            Nacc = case al_truthy(Okj) of
                true -> xa_o2_bce_seed_lelen_k(Idx, Pn, Allnames, Alltypes, 0, Mset, Acc);
                false -> Acc
            end,
            xa_o2_bce_seed_lelen(
                al_cdr(Pnames),
                Rpt,
                (Idx + 1),
                Allnames,
                Alltypes,
                Mset,
                xa_avl_put(Pn, true, Seen),
                Nacc
            )
    end.

%% Pairs candidate bound parameter `j` with every distinct unmutated container-compatible parameter `k`.
xa_o2_bce_seed_lelen_k(J, Pnj, Klist, Ktypes, K, Mset, Acc) ->
    case (Klist =:= nil orelse Klist =:= []) of
        true -> Acc;
        false ->
            Pnk = al_car(Klist),
            Ptk = case (Ktypes =:= nil orelse Ktypes =:= []) of
                true -> 0;
                false -> al_car(Ktypes)
            end,
            Rptk = case (Ktypes =:= nil orelse Ktypes =:= []) of
                true -> nil;
                false -> al_cdr(Ktypes)
            end,
            Okk = case (not (J =:= K)) of
                true ->
                    case (not (Pnk =:= "nil")) of
                        true ->
                            case (not (Pnk =:= "t")) of
                                true ->
                                    case al_null(xa_sb_has_p(Pnk, Mset)) of
                                        true ->
                                            case (Ptk =:= 0) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    xa_o2_bce_ctr_typ_p(Ptk)
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_o2_bce_seed_lelen_k(
                J,
                Pnj,
                al_cdr(Klist),
                Rptk,
                (K + 1),
                Mset,
                case al_truthy(Okk) of
                    true -> al_cons(al_cons(J, K), Acc);
                    false -> Acc
                end
            )
    end.

%% Initializes per-parameter `ge0` candidate flags (`1` for unique unmutated `any`/`i64` params, `0` otherwise).
xa_o2_bce_seed_ge0(Pnames, Ptypes, Mset, Seen, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pn = al_car(Pnames),
            Pt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> 0;
                false -> al_car(Ptypes)
            end,
            Rpt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> nil;
                false -> al_cdr(Ptypes)
            end,
            Ok = ((not (Pn =:= "nil")) andalso
                (not (Pn =:= "t")) andalso
                al_null(xa_sb_has_p(Pn, Seen)) andalso
                al_null(xa_sb_has_p(Pn, Mset)) andalso
                ((Pt =:= 0) orelse (Pt =:= 1))),
            xa_o2_bce_seed_ge0(
                al_cdr(Pnames),
                Rpt,
                Mset,
                xa_avl_put(Pn, true, Seen),
                al_cons(case al_truthy(Ok) of
                    true -> 1;
                    false -> 0
                end, Acc)
            )
    end.

%% True for a parameter type that may hold a vector (untyped, an indexed container, or a length-indexed vector).
xa_o2_bce_vec_typ_p(Pt) ->
    case (Pt =:= 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_o2_bce_ctr_typ_p(Pt) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case is_list(Pt) of true -> xa_typ_is_vecn_p(Pt); false -> nil end
            end
    end.

%% Candidate `eql` pairs over the unique, unmutated vector-typed parameters (none past 8 parameters).
xa_o2_bce_seed_eql(Pnames, Ptypes, Mset) ->
    case (xa_list_len(Pnames) > 8) of
        true -> nil;
        false -> xa_o2_bce_seed_eql_j(Pnames, Ptypes, 0, Pnames, Ptypes, Mset, nil)
    end.

%% Pairs parameter `j` (and each later one) with every later vector-typed parameter.
xa_o2_bce_seed_eql_j(Ps, Pts, J, Allnames, Alltypes, Mset, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_o2_bce_seed_eql_j(
                al_cdr(Ps),
                case (is_list(Pts) andalso Pts =/= []) of
                    true -> al_cdr(Pts);
                    false -> nil
                end,
                al_wrap((J + 1)),
                Allnames,
                Alltypes,
                Mset,
                case al_truthy(xa_o2_bce_rel_param_ok_p(
                    al_car(Ps),
                    case (is_list(Pts) andalso Pts =/= []) of
                        true -> al_car(Pts);
                        false -> 0
                    end,
                    Allnames,
                    Mset
                )) of
                    true ->
                        xa_o2_bce_seed_eql_k(
                            al_cdr(Ps),
                            case (is_list(Pts) andalso Pts =/= []) of
                                true -> al_cdr(Pts);
                                false -> nil
                            end,
                            J,
                            al_wrap((J + 1)),
                            Allnames,
                            Mset,
                            Acc
                        );
                    false -> Acc
                end
            )
    end.

%% Adds the pairs `(j . k)` for every eligible parameter `k` of `ps`.
xa_o2_bce_seed_eql_k(Ps, Pts, J, K, Allnames, Mset, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            xa_o2_bce_seed_eql_k(
                al_cdr(Ps),
                case (is_list(Pts) andalso Pts =/= []) of
                    true -> al_cdr(Pts);
                    false -> nil
                end,
                J,
                al_wrap((K + 1)),
                Allnames,
                Mset,
                case al_truthy(xa_o2_bce_rel_param_ok_p(
                    al_car(Ps),
                    case (is_list(Pts) andalso Pts =/= []) of
                        true -> al_car(Pts);
                        false -> 0
                    end,
                    Allnames,
                    Mset
                )) of
                    true -> al_cons(al_cons(J, K), Acc);
                    false -> Acc
                end
            )
    end.

%% A parameter may carry a length relation: a vector-typed name occurring once and never mutated.
xa_o2_bce_rel_param_ok_p(Pn, Pt, Allnames, Mset) ->
    case (not (Pn =:= "nil")) of
        true ->
            case (not (Pn =:= "t")) of
                true ->
                    case al_null(xa_sb_has_p(Pn, Mset)) of
                        true ->
                            case (xa_o2_bce_name_count(Pn, Allnames, 0) =:= 1) of
                                true ->
                                    xa_o2_bce_vec_typ_p(Pt);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Occurrences of name `nm` in a parameter name list.
xa_o2_bce_name_count(Nm, Names, N) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> N;
        false -> case (al_car(Names) =:= Nm) of
            true -> xa_o2_bce_name_count(Nm, al_cdr(Names), al_wrap((N + 1)));
            false -> xa_o2_bce_name_count(Nm, al_cdr(Names), N)
        end
    end.

%% Candidate `lenk` entries `(j . nil)` over the eligible vector-typed parameters.
xa_o2_bce_seed_lenk(Ps, Pts, J, Allnames, Mset, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_o2_bce_seed_lenk(
                al_cdr(Ps),
                case (is_list(Pts) andalso Pts =/= []) of
                    true -> al_cdr(Pts);
                    false -> nil
                end,
                al_wrap((J + 1)),
                Allnames,
                Mset,
                case al_truthy(xa_o2_bce_rel_param_ok_p(
                    al_car(Ps),
                    case (is_list(Pts) andalso Pts =/= []) of
                        true -> al_car(Pts);
                        false -> 0
                    end,
                    Allnames,
                    Mset
                )) of
                    true -> al_cons([J], Acc);
                    false -> Acc
                end
            )
    end.

%% `(pnames . ptypes)` of the calling definition `curfn` (nil at top level or without a type table).
xa_o2_bce_caller_info(Curfn, Tstate, Funs) ->
    Frec = case (Curfn =:= "") of
        true -> nil;
        false -> xa_sb_get_val(Curfn, Funs)
    end,
    Fth = case (Frec =:= nil orelse Frec =:= []) of
        true -> nil;
        false -> xa_sb_get_val(Curfn, al_nth(1, Tstate))
    end,
    case ((Frec =:= nil orelse Frec =:= []) orelse (Fth =:= nil orelse Fth =:= [])) of
        true -> nil;
        false -> al_cons(xa_be_leaf_sp_ty_list(al_nth(2, Frec), nil), al_car(Fth))
    end.

%% Declared type of the caller parameter that argument `arg` names, when the name is a unique caller parameter that
%% no inner binder (`pshad`) or assignment (`mset`) rebinds; else nil.
xa_o2_bce_arg_ptype(Arg, Pshad, Mset, Cinfo) ->
    case ((Cinfo =:= nil orelse Cinfo =:= []) orelse al_null(is_atom(Arg))) of
        true -> nil;
        false ->
            Nm = al_str(Arg),
            case (al_truthy(xa_sb_has_p(Nm, Pshad)) orelse
                al_truthy(xa_sb_has_p(Nm, Mset)) orelse
                (not (xa_o2_bce_name_count(Nm, al_car(Cinfo), 0) =:= 1))) of
                true -> nil;
                false -> xa_o2_bce_ptype_of(Nm, al_car(Cinfo), al_cdr(Cinfo))
            end
    end.

%% Type paired with name `nm` in parallel name/type lists.
xa_o2_bce_ptype_of(Nm, Pnames, Ptypes) ->
    case ((Pnames =:= nil orelse Pnames =:= []) orelse (not (is_list(Ptypes) andalso Ptypes =/= []))) of
        true -> nil;
        false -> case (al_car(Pnames) =:= Nm) of
            true -> al_car(Ptypes);
            false -> xa_o2_bce_ptype_of(Nm, al_cdr(Pnames), al_cdr(Ptypes))
        end
    end.

%% True when two call arguments are the same unmutated variable.
xa_o2_bce_same_var_p(A1, A2, Mset) ->
    (is_atom(A1) andalso
        is_atom(A2) andalso
        (al_str(A1) =:= al_str(A2)) andalso
        (not (al_str(A1) =:= "nil")) andalso
        (not (al_str(A1) =:= "t")) andalso
        al_null(xa_sb_has_p(al_str(A1), Mset))).

%% True when an outside call's arguments `a1`, `a2` are provably equally long (see the section comment).
xa_o2_bce_ext_eql_p(A1, A2, Pshad, Mset, Cinfo) ->
    case xa_o2_bce_same_var_p(A1, A2, Mset) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                T1 = xa_o2_bce_arg_ptype(A1, Pshad, Mset, Cinfo),
                T2 = xa_o2_bce_arg_ptype(A2, Pshad, Mset, Cinfo),
                case is_list(T1) of
                    true ->
                        case is_list(T2) of
                            true ->
                                begin
                                    S1 = xa_vecn_desc_sym_name(T1),
                                    S2 = xa_vecn_desc_sym_name(T2),
                                    L1 = xa_typ_vecn_len(T1),
                                    L2 = xa_typ_vecn_len(T2),
                                    ((is_list(S1) andalso (S1 =:= S2)) orelse
                                        (is_number(L1) andalso is_number(L2) andalso (L1 =:= L2)))
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end
    end.

%% True when a self call passes parameter `j` through unchanged (its own unrebound name).
xa_o2_bce_self_pass_p(Args, Pnames, J, Pshad) ->
    A = al_nth(J, Args),
    Pn = al_nth(J, Pnames),
    (is_atom(A) andalso (al_str(A) =:= Pn) andalso al_null(xa_sb_has_p(Pn, Pshad))).

%% `eql` pairs one call keeps.
xa_o2_bce_eql_filter(Prs, Args, Pnames, Self, Pshad, Mset, Cinfo, Acc) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            J = al_car(al_car(Prs)),
            K = al_cdr(al_car(Prs)),
            Ok = case al_truthy(Self) of
                true ->
                    case case al_truthy(xa_o2_bce_self_pass_p(Args, Pnames, J, Pshad)) of
                        true ->
                            xa_o2_bce_self_pass_p(Args, Pnames, K, Pshad);
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_o2_bce_same_var_p(al_nth(J, Args), al_nth(K, Args), Mset)
                    end;
                false -> xa_o2_bce_ext_eql_p(al_nth(J, Args), al_nth(K, Args), Pshad, Mset, Cinfo)
            end,
            xa_o2_bce_eql_filter(
                al_cdr(Prs),
                Args,
                Pnames,
                Self,
                Pshad,
                Mset,
                Cinfo,
                case al_truthy(Ok) of
                    true -> al_cons(al_car(Prs), Acc);
                    false -> Acc
                end
            )
    end.

%% `lenk` entries one call keeps: a self call must pass the parameter through, and an outside call must pass a caller
%% parameter of literal length `L`, which fixes an unset `K` and must equal a set one.
xa_o2_bce_lenk_filter(Ens, Args, Pnames, Self, Pshad, Mset, Cinfo, Acc) ->
    case (Ens =:= nil orelse Ens =:= []) of
        true -> lists:reverse(Acc);
        false ->
            J = al_car(al_car(Ens)),
            K = al_cdr(al_car(Ens)),
            L = case al_truthy(Self) of
                true -> nil;
                false ->
                    Pt = xa_o2_bce_arg_ptype(al_nth(J, Args), Pshad, Mset, Cinfo),
                    case is_list(Pt) of
                        true -> xa_typ_vecn_len(Pt);
                        false -> nil
                    end
            end,
            Nk = case al_truthy(Self) of
                true -> case al_truthy(xa_o2_bce_self_pass_p(Args, Pnames, J, Pshad)) of
                    true -> al_cons(keep, K);
                    false -> nil
                end;
                false -> case (not is_number(L)) of
                    true -> nil;
                    false -> case (K =:= nil orelse K =:= []) of
                        true -> al_cons(keep, L);
                        false -> case (K =:= L) of
                            true -> al_cons(keep, K);
                            false -> nil
                        end
                    end
                end
            end,
            xa_o2_bce_lenk_filter(
                al_cdr(Ens),
                Args,
                Pnames,
                Self,
                Pshad,
                Mset,
                Cinfo,
                case (Nk =:= nil orelse Nk =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(J, al_cdr(Nk)), Acc)
                end
            )
    end.

%% New `(eql lenk)` slots of callee entry `ent` after one direct call `(hn args...)` from `curfn`.
xa_o2_bce_rel_merge(Hn, Args, Curfn, Ent, Pshad, Mset, Funs, Finfo, Tstate) ->
    Oeq = al_nth(4, Ent),
    Olk = al_nth(5, Ent),
    case ((Oeq =:= nil orelse Oeq =:= []) andalso (Olk =:= nil orelse Olk =:= [])) of
        true -> [nil, nil];
        false ->
            Pnames = al_nth(0, xa_sb_get_val(Hn, Finfo)),
            Self = (Hn =:= Curfn),
            Cinfo = case al_truthy(Self) of
                true -> nil;
                false -> xa_o2_bce_caller_info(Curfn, Tstate, Funs)
            end,
            [
                xa_o2_bce_eql_filter(Oeq, Args, Pnames, Self, Pshad, Mset, Cinfo, nil),
                xa_o2_bce_lenk_filter(Olk, Args, Pnames, Self, Pshad, Mset, Cinfo, nil)
            ]
    end.

%% Maps finalized `eql` index pairs to parameter-name pairs.
xa_o2_bce_collect_eql(Pnames, Prs, Acc) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_o2_bce_collect_eql(
                Pnames,
                al_cdr(Prs),
                al_cons(al_cons(al_nth(al_car(al_car(Prs)), Pnames), al_nth(al_cdr(al_car(Prs)), Pnames)), Acc)
            )
    end.

%% Maps finalized `lenk` entries with a fixed length to `(param-name . K)`.
xa_o2_bce_collect_lenk(Pnames, Ens, Acc) ->
    case (Ens =:= nil orelse Ens =:= []) of
        true -> lists:reverse(Acc);
        false -> case is_number(al_cdr(al_car(Ens))) of
            true -> xa_o2_bce_collect_lenk(
                Pnames,
                al_cdr(Ens),
                al_cons(al_cons(al_nth(al_car(al_car(Ens)), Pnames), al_cdr(al_car(Ens))), Acc)
            );
            false -> xa_o2_bce_collect_lenk(Pnames, al_cdr(Ens), Acc)
        end
    end.

%% Seeds untraced, non-exported `defun-local` functions with initial `lelen` and `ge0` candidate invariants for BCE,
%% skipping functions with no candidate facts and reusing precomputed `mres-tbl` entries when available.
xa_o2_bce_init_cands_with(Names, Mod, Hasexps, Expset, Tfn, Funs, Ftypes, MresTbl, Finfo, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Finfo, Tbl);
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            case (Frec =:= nil orelse Frec =:= []) of
                true ->
                    xa_o2_bce_init_cands_with(
                        al_cdr(Names),
                        Mod,
                        Hasexps,
                        Expset,
                        Tfn,
                        Funs,
                        Ftypes,
                        MresTbl,
                        Finfo,
                        Tbl
                    );
                false ->
                    Fid = al_car(Frec),
                    Arity = al_nth(1, Frec),
                    Params = al_nth(2, Frec),
                    Body = al_nth(3, Frec),
                    Lhit = xa_sb_get(Fn, xa_cmod_xcmlocals(Mod)),
                    Isloc = case (not (Lhit =:= nil orelse Lhit =:= [])) of true -> al_cdr(Lhit); false -> nil end,
                    Isexp = (not al_null(xa_sb_has_p(Fn, Expset))),
                    case ((Isloc =:= nil orelse Isloc =:= []) orelse
                        al_truthy(Isexp) orelse
                        (Fid =< 0) orelse
                        (Arity =< 0) orelse
                        (Body =:= nil orelse Body =:= []) orelse
                        al_truthy(xa_trace_matches_p(Tfn, Fn)) orelse
                        (Fn =:= "xa-std-lparen") orelse
                        (Fn =:= "xa-std-rparen") orelse
                        al_truthy(xa_air_l_cw_hook_name_p(Fn))) of
                        true ->
                            xa_o2_bce_init_cands_with(
                                al_cdr(Names),
                                Mod,
                                Hasexps,
                                Expset,
                                Tfn,
                                Funs,
                                Ftypes,
                                MresTbl,
                                Finfo,
                                Tbl
                            );
                        false ->
                            Mhit = xa_sb_get_val(Fn, MresTbl),
                            Mres = case (not (Mhit =:= nil orelse Mhit =:= [])) of
                                true -> Mhit;
                                false -> xa_analyze_fn_body_with(Params, Body)
                            end,
                            Mset = al_nth(2, Mres),
                            Pnames = xa_be_leaf_sp_ty_list(Params, nil),
                            Fthit = xa_sb_get_val(Fn, Ftypes),
                            Ptypes = case (Fthit =:= nil orelse Fthit =:= []) of
                                true -> nil;
                                false -> al_car(Fthit)
                            end,
                            Le0 = xa_o2_bce_seed_lelen(Pnames, Ptypes, 0, Pnames, Ptypes, Mset, nil, nil),
                            Ge0 = xa_o2_bce_seed_ge0(Pnames, Ptypes, Mset, nil, nil),
                            Eq0 = xa_o2_bce_seed_eql(Pnames, Ptypes, Mset),
                            Lk0 = xa_o2_bce_seed_lenk(Pnames, Ptypes, 0, Pnames, Mset, nil),
                            case ((Le0 =:= nil orelse Le0 =:= []) andalso
                                al_null(xa_typ_has_one_p(Ge0)) andalso
                                (Eq0 =:= nil orelse Eq0 =:= []) andalso
                                (Lk0 =:= nil orelse Lk0 =:= [])) of
                                true ->
                                    xa_o2_bce_init_cands_with(
                                        al_cdr(Names),
                                        Mod,
                                        Hasexps,
                                        Expset,
                                        Tfn,
                                        Funs,
                                        Ftypes,
                                        MresTbl,
                                        Finfo,
                                        Tbl
                                    );
                                false ->
                                    Shad0 = xa_sym_set_add_list(Params, nil),
                                    Tenv0 = xa_typ_env_bind_params(Params, Ptypes, nil),
                                    Nfinfo = xa_sb_put(Fn, [Pnames, Ptypes, Mset, Shad0, Tenv0], Finfo),
                                    Ntbl = xa_sb_put(Fn, [nil, nil, Le0, Ge0, Eq0, Lk0], Tbl),
                                    xa_o2_bce_init_cands_with(
                                        al_cdr(Names),
                                        Mod,
                                        Hasexps,
                                        Expset,
                                        Tfn,
                                        Funs,
                                        Ftypes,
                                        MresTbl,
                                        Nfinfo,
                                        Ntbl
                                    )
                            end
                    end
            end
    end.

%% Populates a function's entry `benv` `lelen` map from its currently proven `(j . k)` parameter pairs.
xa_o2_bce_seed_fn_lelen(Pairs, Pnames, Lelen) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Lelen;
        false ->
            Pr = al_car(Pairs),
            xa_o2_bce_seed_fn_lelen(
                al_cdr(Pairs),
                Pnames,
                xa_o2_bce_add_lelen(al_nth(al_car(Pr), Pnames), al_nth(al_cdr(Pr), Pnames), Lelen)
            )
    end.

%% Populates a function's entry `benv` `ge0` set from its currently proven `ge0` parameter flags.
xa_o2_bce_seed_fn_ge0(Pnames, Flags, Ge0) ->
    case ((Pnames =:= nil orelse Pnames =:= []) orelse (Flags =:= nil orelse Flags =:= [])) of
        true -> Ge0;
        false -> case (al_car(Flags) =:= 1) of
            true -> xa_o2_bce_seed_fn_ge0(al_cdr(Pnames), al_cdr(Flags), xa_avl_put(al_car(Pnames), true, Ge0));
            false -> xa_o2_bce_seed_fn_ge0(al_cdr(Pnames), al_cdr(Flags), Ge0)
        end
    end.

%% Constructs a function's entry BCE environment (`benv`) combining parameter types with current
%% inter-procedural `ge0`/`lelen` proofs.
xa_o2_bce_fn_benv0(Fn, Funs, Ftypes, Tbl, Finfo) ->
    Fi = xa_sb_get_val(Fn, Finfo),
    case (not (Fi =:= nil orelse Fi =:= [])) of
        true ->
            Pnames = al_nth(0, Fi),
            Shad0 = al_nth(3, Fi),
            Tenv0 = al_nth(4, Fi),
            Ent = xa_sb_get_val(Fn, Tbl),
            case ((Ent =:= nil orelse Ent =:= []) orelse al_truthy(al_nth(0, Ent))) of
                true -> xa_o2_bce_env_mk(Shad0, Tenv0, nil, nil, nil, nil);
                false ->
                    Ge0 = xa_o2_bce_seed_fn_ge0(Pnames, al_nth(3, Ent), nil),
                    Lelen = xa_o2_bce_seed_fn_lelen(al_nth(2, Ent), Pnames, nil),
                    xa_o2_bce_env_mk(Shad0, Tenv0, Ge0, Lelen, nil, nil)
            end;
        false ->
            Frec = xa_sb_get_val(Fn, Funs),
            Params = al_nth(2, Frec),
            Fthit = xa_sb_get_val(Fn, Ftypes),
            Ptypes = case (Fthit =:= nil orelse Fthit =:= []) of
                true -> nil;
                false -> al_car(Fthit)
            end,
            Shad0_1 = xa_sym_set_add_list(Params, nil),
            Tenv0_1 = xa_typ_env_bind_params(Params, Ptypes, nil),
            xa_o2_bce_env_mk(Shad0_1, Tenv0_1, nil, nil, nil, nil)
    end.

%% Runs one BCE call-site/escape scan sweep across function bodies mentioning any BCE candidate, reusing `mres-tbl`.
xa_o2_bce_scan_defuns_with(Names, Mode, Funs, Globs, Ftypes, Stypes, Finfo, MresTbl, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            Body = al_nth(3, Frec),
            case ((Body =:= nil orelse Body =:= []) orelse al_null(xa_o2_body_mentions_tbl_loop(Body, Tbl))) of
                true -> xa_o2_bce_scan_defuns_with(al_cdr(Names), Mode, Funs, Globs, Ftypes, Stypes, Finfo, MresTbl, Tbl);
                false ->
                    Params = al_nth(2, Frec),
                    Fi = xa_sb_get_val(Fn, Finfo),
                    Mset = case (not (Fi =:= nil orelse Fi =:= [])) of
                        true -> al_nth(2, Fi);
                        false -> case (not al_null(xa_sb_get_val(Fn, MresTbl))) of
                            true -> al_nth(2, xa_sb_get_val(Fn, MresTbl));
                            false -> al_nth(2, xa_analyze_fn_body_with(Params, Body))
                        end
                    end,
                    Benv0 = xa_o2_bce_fn_benv0(Fn, Funs, Ftypes, Tbl, Finfo),
                    Tstate = [Fn, Ftypes, Stypes, Mset, sound, Funs],
                    Ntbl = xa_o2_bce_scan_loop(
                        xa_pure_push_items(Body, Benv0, nil, nil),
                        Fn,
                        Mode,
                        Tstate,
                        Funs,
                        Globs,
                        Mset,
                        Finfo,
                        Tbl
                    ),
                    xa_o2_bce_scan_defuns_with(al_cdr(Names), Mode, Funs, Globs, Ftypes, Stypes, Finfo, MresTbl, Ntbl)
            end
    end.

%% Executes one full BCE analysis sweep across all module functions and top-level forms with optional `mres-tbl`.
xa_o2_bce_run_pass_with(Names, Tops, Mode, Funs, Globs, Ftypes, Stypes, Finfo, MresTbl, Tbl) ->
    T1 = xa_o2_bce_scan_defuns_with(Names, Mode, Funs, Globs, Ftypes, Stypes, Finfo, MresTbl, Tbl),
    case ((Tops =:= nil orelse Tops =:= []) orelse al_null(xa_o2_body_mentions_tbl_loop(Tops, T1))) of
        true -> T1;
        false ->
            Tmset = xa_typ_scan_mset_loop(Tops, nil),
            Benv0 = xa_o2_bce_env_mk(nil, nil, nil, nil, nil, nil),
            Tstate = ["", Ftypes, Stypes, Tmset, sound, Funs],
            xa_o2_bce_scan_loop(
                xa_pure_push_items(Tops, Benv0, nil, nil),
                "",
                Mode,
                Tstate,
                Funs,
                Globs,
                Tmset,
                Finfo,
                T1
            )
    end.

%% Diffs two BCE summary tables over the function list and returns names whose entry-env facts (`esc`, `lelen`, `ge0`)
%% actually changed (ignoring the `called` bit, which does not affect `xa-o2-bce-fn-benv0`).
xa_o2_bce_changed_names(Names, T1, T2, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Names),
            H1 = xa_sb_get_val(Fn, T1),
            H2 = xa_sb_get_val(Fn, T2),
            case ((H1 =:= H2) orelse
                ((not (H1 =:= nil orelse H1 =:= [])) andalso
                    (not (H2 =:= nil orelse H2 =:= [])) andalso
                    (al_nth(0, H1) =:= al_nth(0, H2)) andalso
                    (al_nth(2, H1) =:= al_nth(2, H2)) andalso
                    (al_nth(3, H1) =:= al_nth(3, H2)) andalso
                    (al_nth(4, H1) =:= al_nth(4, H2)) andalso
                    (al_nth(5, H1) =:= al_nth(5, H2)))) of
                true -> xa_o2_bce_changed_names(al_cdr(Names), T1, T2, Acc);
                false -> xa_o2_bce_changed_names(al_cdr(Names), T1, T2, al_cons(Fn, Acc))
            end
    end.

%% Iterates BCE inter-procedural analysis over only the dirty function subset (up to 64 rounds), reusing `mres-tbl`.
xa_o2_bce_fixpt_dirty_with(Allnames, Dirty, Mode, Round, Funs, Globs, Ftypes, Stypes, Finfo, MresTbl, Tbl) ->
    case (Round >= 64) of
        true -> nil;
        false ->
            Ntbl = xa_o2_bce_scan_defuns_with(Dirty, Mode, Funs, Globs, Ftypes, Stypes, Finfo, MresTbl, Tbl),
            Ndirty = xa_o2_bce_changed_names(Allnames, Tbl, Ntbl, nil),
            case (Ndirty =:= nil orelse Ndirty =:= []) of
                true -> Ntbl;
                false ->
                    xa_o2_bce_fixpt_dirty_with(
                        Allnames,
                        Ndirty,
                        Mode,
                        (Round + 1),
                        Funs,
                        Globs,
                        Ftypes,
                        Stypes,
                        Finfo,
                        MresTbl,
                        Ntbl
                    )
            end
    end.

%% Iterates `xa-o2-bce-run-pass-with` up to 64 rounds until inter-procedural `ge0`/`lelen` invariants stabilize.
xa_o2_bce_fixpt_with(Names, Tops, Mode, Round, Funs, Globs, Ftypes, Stypes, Finfo, MresTbl, Tbl) ->
    case (Round >= 64) of
        true -> nil;
        false ->
            Ntbl = xa_o2_bce_run_pass_with(Names, Tops, Mode, Funs, Globs, Ftypes, Stypes, Finfo, MresTbl, Tbl),
            Dirty = xa_o2_bce_changed_names(Names, Tbl, Ntbl, nil),
            case (Dirty =:= nil orelse Dirty =:= []) of
                true -> Ntbl;
                false ->
                    xa_o2_bce_fixpt_dirty_with(
                        Names,
                        Dirty,
                        Mode,
                        (Round + 1),
                        Funs,
                        Globs,
                        Ftypes,
                        Stypes,
                        Finfo,
                        MresTbl,
                        Ntbl
                    )
            end
    end.

%% Extracts parameter names whose finalized BCE `ge0` flag remained `1`.
xa_o2_bce_collect_ge0(Pnames, Flags, Acc) ->
    case ((Pnames =:= nil orelse Pnames =:= []) orelse (Flags =:= nil orelse Flags =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_o2_bce_collect_ge0(
                al_cdr(Pnames),
                al_cdr(Flags),
                case (al_car(Flags) =:= 1) of
                    true -> al_cons(al_car(Pnames), Acc);
                    false -> Acc
                end
            )
    end.

%% Maps finalized `(bound-idx . ctr-idx)` BCE `lelen` pairs into `(bound-name . ctr-name)` pairs.
xa_o2_bce_collect_lelen(Pnames, Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pr = al_car(Pairs),
            xa_o2_bce_collect_lelen(
                Pnames,
                al_cdr(Pairs),
                al_cons(al_cons(al_nth(al_car(Pr), Pnames), al_nth(al_cdr(Pr), Pnames)), Acc)
            )
    end.

%% Builds the final `bcetbl` mapping called, non-escaped local functions to `(ge0-params lelen-pairs eql-pairs lenk-pairs)`.
xa_o2_bce_finalize(Names, Tbl, Finfo, Out) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Out;
        false ->
            Fn = al_car(Names),
            Ent = xa_sb_get_val(Fn, Tbl),
            case (Ent =:= nil orelse Ent =:= []) of
                true -> xa_o2_bce_finalize(al_cdr(Names), Tbl, Finfo, Out);
                false -> case (al_truthy(al_nth(0, Ent)) orelse al_null(al_nth(1, Ent))) of
                    true -> xa_o2_bce_finalize(al_cdr(Names), Tbl, Finfo, Out);
                    false -> Pnames = al_nth(0, xa_sb_get_val(Fn, Finfo)),
                    Ge0s = xa_o2_bce_collect_ge0(Pnames, al_nth(3, Ent), nil),
                    Lelens = xa_o2_bce_collect_lelen(Pnames, al_nth(2, Ent), nil),
                    Eqls = xa_o2_bce_collect_eql(Pnames, al_nth(4, Ent), nil),
                    Lenks = xa_o2_bce_collect_lenk(Pnames, al_nth(5, Ent), nil),
                    case ((Ge0s =:= nil orelse Ge0s =:= []) andalso
                        (Lelens =:= nil orelse Lelens =:= []) andalso
                        (Eqls =:= nil orelse Eqls =:= []) andalso
                        (Lenks =:= nil orelse Lenks =:= [])) of
                        true -> xa_o2_bce_finalize(al_cdr(Names), Tbl, Finfo, Out);
                        false -> xa_o2_bce_finalize(al_cdr(Names), Tbl, Finfo, xa_sb_put(Fn, [Ge0s, Lelens, Eqls, Lenks], Out))
                    end
                end
            end
    end.

%% Top-level `-O2` inter-procedural BCE analysis reusing precomputed `expset` and `mres-tbl`.
xa_o2_compute_bcetbl_with(Mod, Hasexps, Expset, MresTbl) ->
    Names = xa_cmod_xcmfunord(Mod),
    Funs = xa_cmod_xcmfuns(Mod),
    Globs = xa_cmod_xcmglobs(Mod),
    Tt = xa_cmod_typtbl(Mod),
    Ftypes = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    Stypes = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    Sr = xa_o2_bce_init_cands_with(
        Names,
        Mod,
        Hasexps,
        Expset,
        xa_cmod_trace_fn(Mod),
        Funs,
        Ftypes,
        MresTbl,
        nil,
        nil
    ),
    Finfo = al_car(Sr),
    Tbl0 = al_cdr(Sr),
    case (Tbl0 =:= nil orelse Tbl0 =:= []) of
        true -> nil;
        false ->
            Tops = xa_cmod_xcmtops(Mod),
            Tbl1 = xa_o2_bce_fixpt_with(Names, Tops, both, 0, Funs, Globs, Ftypes, Stypes, Finfo, MresTbl, Tbl0),
            case (Tbl1 =:= nil orelse Tbl1 =:= []) of
                true -> nil;
                false -> xa_o2_bce_finalize(Names, Tbl1, Finfo, nil)
            end
    end.

%% Single-pass bitmask-filtered FBIP candidate seeder populating `cons`, `vec`, `map`, and `rev` candidate tables
%% simultaneously while reusing `fseed` and cached `mres-tbl`.
xa_o2_fbip_seed_all(Names, Mod, Funs, Hasexps, Expset, Fseed, DoC, DoR, MresTbl, C0, V0, M0, R0) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> [C0, V0, M0, R0];
        false ->
            Fn = al_car(Names),
            case al_null(xa_fp_can_seed_p(Fn, Mod, Hasexps, Expset)) of
                true ->
                    xa_o2_fbip_seed_all(
                        al_cdr(Names),
                        Mod,
                        Funs,
                        Hasexps,
                        Expset,
                        Fseed,
                        DoC,
                        DoR,
                        MresTbl,
                        C0,
                        V0,
                        M0,
                        R0
                    );
                false ->
                    Frec = xa_sb_get_val(Fn, Funs),
                    Arity = al_nth(1, Frec),
                    case (Arity =:= 0) of
                        true ->
                            xa_o2_fbip_seed_all(
                                al_cdr(Names),
                                Mod,
                                Funs,
                                Hasexps,
                                Expset,
                                Fseed,
                                DoC,
                                DoR,
                                MresTbl,
                                C0,
                                V0,
                                M0,
                                R0
                            );
                        false ->
                            Params = al_nth(2, Frec),
                            Body = al_nth(3, Frec),
                            Mask = xa_o2_fbip_body_mask_loop(Body, Fn, 0),
                            NeedC = case al_truthy(DoC) of true -> ((Mask band 3) =:= 3); false -> nil end,
                            NeedV = ((Mask band 5) =:= 5),
                            NeedM = ((Mask band 9) =:= 9),
                            NeedR = case al_truthy(DoR) of true -> (not ((Mask band 16) =:= 0)); false -> nil end,
                            case al_null(case NeedC of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case NeedV of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case NeedM of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> NeedR end
                                    end
                            end) of
                                true ->
                                    xa_o2_fbip_seed_all(
                                        al_cdr(Names),
                                        Mod,
                                        Funs,
                                        Hasexps,
                                        Expset,
                                        Fseed,
                                        DoC,
                                        DoR,
                                        MresTbl,
                                        C0,
                                        V0,
                                        M0,
                                        R0
                                    );
                                false ->
                                    Mhit = xa_sb_get_val(Fn, MresTbl),
                                    Mres = case (not (Mhit =:= nil orelse Mhit =:= [])) of
                                        true -> Mhit;
                                        false -> xa_analyze_fn_body_with(Params, Body)
                                    end,
                                    Cset = al_nth(1, Mres),
                                    Mset = al_nth(2, Mres),
                                    Nc = case al_truthy(NeedC) of
                                        true ->
                                            Bs = xa_o2_bshad_loop(Body, xa_o2_bshad_names(Params, Fseed)),
                                            Fres = xa_o2_lin_init_flags(Fn, Arity, Params, 0, Params, Body, Mset, Cset, nil, nil, Bs),
                                            case (Fres =:= nil orelse Fres =:= []) of
                                                true -> C0;
                                                false -> xa_sb_put(Fn, [0, 0, al_cdr(Fres)], C0)
                                            end;
                                        false -> C0
                                    end,
                                    Nv = case al_truthy(NeedV) of
                                        true ->
                                            Fres_1 = xa_o2_vlin_init_flags(Fn, Arity, Params, 0, Params, Body, Mset, Cset, nil, Funs, nil),
                                            case (Fres_1 =:= nil orelse Fres_1 =:= []) of
                                                true -> V0;
                                                false -> xa_sb_put(Fn, [0, 0, al_cdr(Fres_1)], V0)
                                            end;
                                        false -> V0
                                    end,
                                    Bmset = case (al_truthy(NeedM) orelse al_truthy(NeedR)) of
                                        true -> xa_o2_borrow_mset(Fn, Params, Mod, Mset);
                                        false -> Mset
                                    end,
                                    Nm = case al_truthy(NeedM) of
                                        true ->
                                            Fres_2 = xa_o2_mlin_init_flags(Fn, Arity, Params, 0, Params, Body, Bmset, Cset, nil, Funs, nil),
                                            case (Fres_2 =:= nil orelse Fres_2 =:= []) of
                                                true -> M0;
                                                false -> xa_sb_put(Fn, [0, 0, al_cdr(Fres_2)], M0)
                                            end;
                                        false -> M0
                                    end,
                                    Nr = case al_truthy(NeedR) of
                                        true ->
                                            Fres_3 = xa_o2_rlin_init_flags(Fn, Arity, Params, 0, Params, Body, Bmset, Cset, nil, nil),
                                            case (Fres_3 =:= nil orelse Fres_3 =:= []) of
                                                true -> R0;
                                                false -> xa_sb_put(Fn, [0, 0, al_cdr(Fres_3)], R0)
                                            end;
                                        false -> R0
                                    end,
                                    xa_o2_fbip_seed_all(
                                        al_cdr(Names),
                                        Mod,
                                        Funs,
                                        Hasexps,
                                        Expset,
                                        Fseed,
                                        DoC,
                                        DoR,
                                        MresTbl,
                                        Nc,
                                        Nv,
                                        Nm,
                                        Nr
                                    )
                            end
                    end
            end
    end.

%% Build union lookup table of all seeded FBIP candidates (`ccand`, `vcand`, `mcand`, `rcand`) for single-pass caller filtering.
xa_o2_fbip_union_cands(Names, Ccand, Vcand, Mcand, Rcand, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Names),
            case ((al_truthy(Ccand) andalso al_truthy(xa_sb_has_p(Fn, Ccand))) orelse
                (al_truthy(Vcand) andalso al_truthy(xa_sb_has_p(Fn, Vcand))) orelse
                (al_truthy(Mcand) andalso al_truthy(xa_sb_has_p(Fn, Mcand))) orelse
                (al_truthy(Rcand) andalso al_truthy(xa_sb_has_p(Fn, Rcand)))) of
                true -> xa_o2_fbip_union_cands(al_cdr(Names), Ccand, Vcand, Mcand, Rcand, xa_sb_put(Fn, true, Acc));
                false -> xa_o2_fbip_union_cands(al_cdr(Names), Ccand, Vcand, Mcand, Rcand, Acc)
            end
    end.

%% Pre-filter module functions once to those whose body mentions any FBIP candidate, avoiding up to 4 full-module AST scans.
xa_o2_fbip_filter_callers(Names, Funs, UnionTbl, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            Body = case (Frec =:= nil orelse Frec =:= []) of
                true -> nil;
                false -> al_nth(3, Frec)
            end,
            case ((not (Body =:= nil orelse Body =:= [])) andalso
                al_truthy(xa_o2_body_mentions_tbl_loop(Body, UnionTbl))) of
                true -> xa_o2_fbip_filter_callers(al_cdr(Names), Funs, UnionTbl, al_cons(Fn, Acc));
                false -> xa_o2_fbip_filter_callers(al_cdr(Names), Funs, UnionTbl, Acc)
            end
    end.

%% FBIP linearity tables `(ctbl vtbl mtbl rtbl)` from unified single-pass seeding and caller pre-filtering, reusing the
%% precomputed `fseed`/`mres-tbl`.
xa_o2_lintbl_fbip(Mod, Names, Funs, Tops, Hasexps, Expset, Fseed, MresTbl) ->
    DoC = al_null(xa_o2_lin_ops_shadowed_p(Funs)),
    DoR = al_null(xa_o2_rlin_ops_shadowed_p(Funs)),
    Seeds = xa_o2_fbip_seed_all(Names, Mod, Funs, Hasexps, Expset, Fseed, DoC, DoR, MresTbl, nil, nil, nil, nil),
    Ccand = al_nth(0, Seeds),
    Vcand = al_nth(1, Seeds),
    Mcand = al_nth(2, Seeds),
    Rcand = al_nth(3, Seeds),
    NActive = al_wrap((case (Ccand =:= nil orelse Ccand =:= []) of
    true -> 0;
    false -> 1
end + al_wrap((case (Vcand =:= nil orelse Vcand =:= []) of
    true -> 0;
    false -> 1
end + al_wrap((case (Mcand =:= nil orelse Mcand =:= []) of
    true -> 0;
    false -> 1
end + case (Rcand =:= nil orelse Rcand =:= []) of
    true -> 0;
    false -> 1
end)))))),
    ScanNames = case (NActive >= 2) of
        true ->
            xa_o2_fbip_filter_callers(
                Names,
                Funs,
                xa_o2_fbip_union_cands(Names, Ccand, Vcand, Mcand, Rcand, nil),
                nil
            );
        false -> Names
    end,
    Ctbl = case (Ccand =:= nil orelse Ccand =:= []) of
        true -> nil;
        false ->
            T1 = xa_o2_lin_scan_defuns(ScanNames, Mod, Ccand),
            T2 = case ((Tops =:= nil orelse Tops =:= []) orelse al_null(xa_o2_body_mentions_tbl_loop(Tops, T1))) of
                true -> T1;
                false -> xa_o2_lin_scan_loop(xa_push_exprs_with(nil, nil, Tops), "", Mod, T1)
            end,
            xa_o2_lin_finalize(Names, Funs, T2, nil)
    end,
    Vtbl = case (Vcand =:= nil orelse Vcand =:= []) of
        true -> nil;
        false ->
            T1_1 = xa_o2_vlin_scan_defuns(ScanNames, Mod, Vcand),
            T2_1 = case ((Tops =:= nil orelse Tops =:= []) orelse al_null(xa_o2_body_mentions_tbl_loop(Tops, T1_1))) of
                true -> T1_1;
                false -> xa_o2_vlin_scan_loop(xa_pure_push_items(Tops, nil, nil, nil), "", Mod, T1_1)
            end,
            xa_o2_lin_finalize(Names, Funs, T2_1, nil)
    end,
    Mtbl = case (Mcand =:= nil orelse Mcand =:= []) of
        true -> nil;
        false ->
            T1_2 = xa_o2_mlin_scan_defuns(ScanNames, Mod, Mcand),
            T2_2 = case ((Tops =:= nil orelse Tops =:= []) orelse al_null(xa_o2_body_mentions_tbl_loop(Tops, T1_2))) of
                true -> T1_2;
                false -> xa_o2_mlin_scan_loop(xa_pure_push_items(Tops, nil, nil, nil), "", Mod, T1_2)
            end,
            xa_o2_lin_finalize(Names, Funs, T2_2, nil)
    end,
    Rtbl = case (Rcand =:= nil orelse Rcand =:= []) of
        true -> nil;
        false ->
            T1_3 = xa_o2_rlin_scan_defuns(ScanNames, Mod, Rcand),
            T2_3 = case ((Tops =:= nil orelse Tops =:= []) orelse al_null(xa_o2_body_mentions_tbl_loop(Tops, T1_3))) of
                true -> T1_3;
                false -> xa_o2_rlin_scan_loop(xa_pure_push_items(Tops, nil, nil, nil), "", Mod, T1_3)
            end,
            xa_o2_lin_finalize(Names, Funs, T2_3, nil)
    end,
    [Ctbl, Vtbl, Mtbl, Rtbl].

%% `pmap-vec` worker running one independent `-O2` lintbl analysis: the FBIP tables, `noalloc`, `totaltbl`, the
%% bounds-check table, or a no-op filler (`nil`) that keeps the wave at the pool's 4-task minimum.
xa_o2_lintbl_task(Task) ->
    Tag = al_car(Task),
    A = al_cdr(Task),
    case (Tag =:= fbip) of
        true -> xa_o2_lintbl_fbip(
            al_nth(0, A),
            al_nth(1, A),
            al_nth(2, A),
            al_nth(3, A),
            al_nth(4, A),
            al_nth(5, A),
            al_nth(6, A),
            al_nth(7, A)
        );
        false -> case (Tag =:= na) of
            true -> xa_o2_compute_noalloc_with(al_nth(0, A), al_nth(1, A), al_nth(2, A));
            false -> case (Tag =:= tt) of
                true -> xa_o2_compute_totaltbl_with(al_nth(0, A), al_nth(1, A));
                false -> case (Tag =:= bce) of
                    true -> xa_o2_compute_bcetbl_with(al_nth(0, A), al_nth(1, A), al_nth(2, A), al_nth(3, A));
                    false -> nil
                end
            end
        end
    end.

%% Builds the 7-table `-O2` inter-procedural analysis bundle (FBIP linearity, `noalloc`, `totaltbl`, `bcetbl`),
%% using unified single-pass FBIP seeding and caller pre-filtering, precomputed `fseed`/`hasraw`/`mres-tbl`, and reusing
%% `noalloc`/`totaltbl` when AST rewriting made no changes. The analyses are mutually independent, so non-sandbox
%% modules with >=32 defs run them as one 4-task `pmap-vec` wave (in sequential order, so traps keep their precedence).
xa_o2_compute_lintbl_mres(Mod, Reuse, Noalloc0, Totaltbl0, Fseed, Hasraw, MresTbl) ->
    Names = xa_cmod_xcmfunord(Mod),
    Funs = xa_cmod_xcmfuns(Mod),
    Tops = xa_cmod_xcmtops(Mod),
    Exps = xa_cmod_xcmexports(Mod),
    Hasexps = al_null((Exps =:= nil orelse Exps =:= [])),
    Expset = xa_str_list_to_avl(Exps, nil),
    ParP = (al_null(xa_cmod_sandbox_p(Mod)) andalso (xa_list_len(Names) >= 32)),
    Rv = case al_truthy(ParP) of
        true ->
            pmap_vec(
                fun xa_o2_lintbl_task/1,
                al_vec([
                    [fbip, Mod, Names, Funs, Tops, Hasexps, Expset, Fseed, MresTbl],
                    case al_truthy(Reuse) of
                        true -> [nop];
                        false -> [na, Mod, Hasraw, MresTbl]
                    end,
                    case al_truthy(Reuse) of
                        true -> [nop];
                        false -> [tt, Mod, MresTbl]
                    end,
                    [bce, Mod, Hasexps, Expset, MresTbl]
                ])
            );
        false -> nil
    end,
    Fb = case al_truthy(ParP) of
        true -> al_at(Rv, 0);
        false -> xa_o2_lintbl_fbip(Mod, Names, Funs, Tops, Hasexps, Expset, Fseed, MresTbl)
    end,
    Ctbl = al_nth(0, Fb),
    Vtbl = al_nth(1, Fb),
    Mtbl = al_nth(2, Fb),
    Rtbl = al_nth(3, Fb),
    Noalloc = case al_truthy(Reuse) of
        true -> Noalloc0;
        false -> case al_truthy(ParP) of
            true -> al_at(Rv, 1);
            false -> xa_o2_compute_noalloc_with(Mod, Hasraw, MresTbl)
        end
    end,
    Totaltbl = case al_truthy(Reuse) of
        true -> Totaltbl0;
        false -> case al_truthy(ParP) of
            true -> al_at(Rv, 2);
            false -> xa_o2_compute_totaltbl_with(Mod, MresTbl)
        end
    end,
    Bcetbl = case al_truthy(ParP) of
        true -> al_at(Rv, 3);
        false -> xa_o2_compute_bcetbl_with(Mod, Hasexps, Expset, MresTbl)
    end,
    case ((Ctbl =:= nil orelse Ctbl =:= []) andalso
        (Vtbl =:= nil orelse Vtbl =:= []) andalso
        (Mtbl =:= nil orelse Mtbl =:= []) andalso
        (Rtbl =:= nil orelse Rtbl =:= []) andalso
        (Noalloc =:= nil orelse Noalloc =:= []) andalso
        (Totaltbl =:= nil orelse Totaltbl =:= []) andalso
        (Bcetbl =:= nil orelse Bcetbl =:= [])) of
        true -> nil;
        false -> [Ctbl, Vtbl, Mtbl, Rtbl, Noalloc, Totaltbl, Bcetbl]
    end.

%% Push all elements of a vector onto the depth-check worklist at depth `d`.
xa_ast_depth_push_vec(V, I, D, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xa_ast_depth_push_vec(V, al_wrap((I - 1)), D, al_cons(al_cons(al_at(V, I), D), Stk))
    end.

%% Walk a list spine iteratively at depth `d` (matching `rt_msg_encode`/`rt_w2p_enc_val` spine encoding),
%% pushing nested pair/vector elements at depth `d + 1` onto `stk`.
xa_ast_depth_scan_list(Xs, D, Lim, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> Hd = al_car(Xs),
        case ((is_list(Hd) andalso Hd =/= []) orelse (is_tuple(Hd) andalso element(1, Hd) =:= al_vec)) of
            true ->
                case (D >= Lim) of
                    true -> true;
                    false -> xa_ast_depth_scan_list(al_cdr(Xs), D, Lim, al_cons(al_cons(Hd, al_wrap((D + 1))), Stk))
                end;
            false -> xa_ast_depth_scan_list(al_cdr(Xs), D, Lim, Stk)
        end;
        false -> case (is_tuple(Xs) andalso element(1, Xs) =:= al_vec) of
            true -> case (D >= Lim) of
                true -> true;
                false -> xa_ast_depth_loop(al_cons(al_cons(Xs, al_wrap((D + 1))), Stk), Lim)
            end;
            false -> xa_ast_depth_loop(Stk, Lim)
        end
    end.

%% Explicit-stack traversal checking whether an S-expression / vector tree exceeds `lim` IPC nesting depth.
xa_ast_depth_loop(Stk, Lim) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            X = al_car(It),
            D = al_cdr(It),
            case (D > Lim) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_ast_depth_scan_list(X, D, Lim, Rem);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> case (D >= Lim) of
                            true -> true;
                            false -> xa_ast_depth_loop(xa_ast_depth_push_vec(X, al_wrap((al_len(X) - 1)), al_wrap((D + 1)), Rem), Lim)
                        end;
                        false -> xa_ast_depth_loop(Rem, Lim)
                    end
                end
            end
    end.

%% Return true if `x` exceeds `lim` nesting depth (matching `pmap-vec` IPC's spine-iterative encoding).
xa_ast_exceeds_depth_p(X, Lim) ->
    case ((is_list(X) andalso X =/= []) orelse (is_tuple(X) andalso element(1, X) =:= al_vec)) of
        true -> xa_ast_depth_loop([al_cons(X, 0)], Lim);
        false -> nil
    end.

%% Explicit-stack structural equality step for arbitrarily deep ASTs, avoiding runtime `equal`'s 512-level cap.
xa_ast_equal_step(A, B, Stk) ->
    case (A =:= B) of
        true -> case is_float(A) of
            true -> case (A =:= B) of
                true ->
                    case (Stk =:= nil orelse Stk =:= []) of
                        true -> true;
                        false -> xa_ast_equal_step(al_car(al_car(Stk)), al_cdr(al_car(Stk)), al_cdr(Stk))
                    end;
                false -> nil
            end;
            false -> case (Stk =:= nil orelse Stk =:= []) of
                true -> true;
                false -> xa_ast_equal_step(al_car(al_car(Stk)), al_cdr(al_car(Stk)), al_cdr(Stk))
            end
        end;
        false -> case ((is_list(A) andalso A =/= []) andalso (is_list(B) andalso B =/= [])) of
            true -> Ha = al_car(A),
            Hb = al_car(B),
            Ta = al_cdr(A),
            Tb = al_cdr(B),
            case (Ha =:= Hb) of
                true -> case is_float(Ha) of
                    true ->
                        case (Ha =:= Hb) of
                            true -> xa_ast_equal_step(Ta, Tb, Stk);
                            false -> nil
                        end;
                    false -> xa_ast_equal_step(Ta, Tb, Stk)
                end;
                false -> case (((is_list(Ha) andalso Ha =/= []) andalso (is_list(Hb) andalso Hb =/= [])) orelse
                    ((is_tuple(Ha) andalso element(1, Ha) =:= al_vec) andalso
                        (is_tuple(Hb) andalso element(1, Hb) =:= al_vec))) of
                    true -> case ((Ta =:= nil orelse Ta =:= []) andalso (Tb =:= nil orelse Tb =:= [])) of
                        true -> xa_ast_equal_step(Ha, Hb, Stk);
                        false -> xa_ast_equal_step(Ha, Hb, al_cons(al_cons(Ta, Tb), Stk))
                    end;
                    false -> case ((is_list(Ha) andalso Ha =/= []) orelse
                        (is_list(Hb) andalso Hb =/= []) orelse
                        (is_tuple(Ha) andalso element(1, Ha) =:= al_vec) orelse
                        (is_tuple(Hb) andalso element(1, Hb) =:= al_vec)) of
                        true -> nil;
                        false -> case (Ha =:= Hb) of
                            true -> xa_ast_equal_step(Ta, Tb, Stk);
                            false -> nil
                        end
                    end
                end
            end;
            false -> case ((is_tuple(A) andalso element(1, A) =:= al_vec) andalso
                (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                true -> Na = al_len(A),
                case (not (Na =:= al_len(B))) of
                    true -> nil;
                    false ->
                        Nstk = xa_std_push_elems(A, B, al_wrap((Na - 1)), Stk),
                        case (Nstk =:= nil orelse Nstk =:= []) of
                            true -> true;
                            false -> xa_ast_equal_step(al_car(al_car(Nstk)), al_cdr(al_car(Nstk)), al_cdr(Nstk))
                        end
                end;
                false -> case ((is_list(A) andalso A =/= []) orelse
                    (is_list(B) andalso B =/= []) orelse
                    (is_tuple(A) andalso element(1, A) =:= al_vec) orelse
                    (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                    true -> nil;
                    false -> case (A =:= B) of
                        true -> case (Stk =:= nil orelse Stk =:= []) of
                            true -> true;
                            false -> xa_ast_equal_step(al_car(al_car(Stk)), al_cdr(al_car(Stk)), al_cdr(Stk))
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Structural equality for AST expressions and bodies of arbitrary depth without hitting `equal`'s 512-level cap.
xa_ast_equal_p(A, B) ->
    xa_ast_equal_step(A, B, nil).

%% Decide whether a function's 1-expression body may be inlined by `xa-o2-try-inline-ctor-acc` or `xa-typ-fn-returns-raw-i64-p`
%% so `stub-funs` retains it verbatim for parallel `-O2` workers while stripping all other function bodies.
xa_o2_rw_keep_frec_p(Frec) ->
    Body = al_nth(3, Frec),
    case ((Body =:= nil orelse Body =:= []) orelse (not al_null(al_cdr(Body)))) of
        true -> nil;
        false ->
            B0 = al_car(Body),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse al_null(is_atom(al_car(B0)))) of
                true -> nil;
                false ->
                    Bh = al_str(al_car(B0)),
                    Arity = al_nth(1, Frec),
                    Params = al_nth(2, Frec),
                    case ((Bh =:= "vec") orelse
                        (Bh =:= "__xa_raw_f64_struct") orelse
                        (Bh =:= "__xa_raw_i64_struct") orelse
                        (Bh =:= "vec-ref") orelse
                        (Bh =:= "__xa_raw_f64_ref") orelse
                        (Bh =:= "__xa_raw_i64_ref")) of
                        true -> al_null(xa_ast_exceeds_depth_p(Body, 200));
                        false -> case ((Arity =:= 1) andalso
                            (is_list(Params) andalso Params =/= []) andalso
                            is_atom(al_car(Params)) andalso
                            (al_truthy(xa_o2_adt_acc_body_p(B0, al_str(al_car(Params)), nil)) orelse
                                al_truthy(xa_o2_pred_body_p(B0, al_str(al_car(Params)), nil)))) of
                            true -> al_null(xa_ast_exceeds_depth_p(Body, 200));
                            false -> nil
                        end
                    end
            end
    end.

%% Build a compact stub function table for parallel `-O2` rewrite workers (keeping inlineable ctor/acc/pred bodies,
%% stripping all other AST bodies to `(list 0)` so IPC never ships the full module AST to every worker).
xa_o2_rw_build_stubs(Names, Funs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            case (Frec =:= nil orelse Frec =:= []) of
                true -> xa_o2_rw_build_stubs(al_cdr(Names), Funs, Acc);
                false ->
                    Stub = case al_truthy(xa_o2_rw_keep_frec_p(Frec)) of
                        true -> Frec;
                        false ->
                            [
                                al_car(Frec),
                                al_nth(1, Frec),
                                nil,
                                case al_null(al_nth(3, Frec)) of
                                    true -> nil;
                                    false -> [0]
                                end
                            ]
                    end,
                    xa_o2_rw_build_stubs(al_cdr(Names), Funs, xa_sb_put(Fn, Stub, Acc))
            end
    end.

%% Precompute single-return status (`1` vs `2`) for every `noalloc0` function so parallel CSE never needs callee AST bodies.
xa_o2_precompute_noalloc_retcnts(Names, Noalloc0, Funs, Globs, Retcnts) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Retcnts;
        false ->
            Fn = al_car(Names),
            case (al_truthy(xa_sb_has_p(Fn, Noalloc0)) andalso al_null(xa_sb_get_val(Fn, Retcnts))) of
                true ->
                    V = case al_truthy(xa_o2_function_single_ret_p(Fn, Funs, Globs, Retcnts)) of
                        true -> 1;
                        false -> 2
                    end,
                    xa_o2_precompute_noalloc_retcnts(al_cdr(Names), Noalloc0, Funs, Globs, xa_sb_put(Fn, V, Retcnts));
                false -> xa_o2_precompute_noalloc_retcnts(al_cdr(Names), Noalloc0, Funs, Globs, Retcnts)
            end
    end.

%% Partition functions into depth-safe `(fn frec mres)` items (<=200) for parallel `-O2` rewriting and `deep` names for sequential fallback.
xa_o2_rw_collect_items(Names, Funs, MresTbl, Safe, Deep) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(lists:reverse(Safe), lists:reverse(Deep));
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            Body = case (Frec =:= nil orelse Frec =:= []) of
                true -> nil;
                false -> al_nth(3, Frec)
            end,
            case ((Frec =:= nil orelse Frec =:= []) orelse (Body =:= nil orelse Body =:= [])) of
                true -> xa_o2_rw_collect_items(al_cdr(Names), Funs, MresTbl, Safe, Deep);
                false -> case al_truthy(xa_ast_exceeds_depth_p(Body, 200)) of
                    true -> xa_o2_rw_collect_items(al_cdr(Names), Funs, MresTbl, Safe, al_cons(Fn, Deep));
                    false -> xa_o2_rw_collect_items(
                        al_cdr(Names),
                        Funs,
                        MresTbl,
                        al_cons([Fn, Frec, xa_sb_get_val(Fn, MresTbl)], Safe),
                        Deep
                    )
                end
            end
    end.

%% Worker running `-O2` AST rewrites over one chunk of `(fn frec mres)` items using compact `stub-funs` and computing
%% updated `mres` in parallel; returns `(fn nfrec nmres)` or `(deep . fn)` for >200-deep rewritten bodies.
xa_o2_rw_chunk_loop(Items, Stubs, Globs, Fseed, Tfn, Typtbl, Totaltbl0, Noalloc0, Fncaps, Hasraw, Retcnts, Utbl, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            Fn = al_nth(0, It),
            Frec = al_nth(1, It),
            Mhit = al_nth(2, It),
            Params = al_nth(2, Frec),
            Body = al_nth(3, Frec),
            Ft0 = case (Typtbl =:= nil orelse Typtbl =:= []) of
                true -> nil;
                false -> al_car(Typtbl)
            end,
            Fhit = xa_sb_get_val(Fn, Ft0),
            Ptypes = case (Fhit =:= nil orelse Fhit =:= []) of
                true -> nil;
                false -> al_car(Fhit)
            end,
            Mset = al_nth(2, case (not (Mhit =:= nil orelse Mhit =:= [])) of
    true -> Mhit;
    false -> xa_analyze_fn_body_with(Params, Body)
end),
            Allowbig = xa_o2_raw_i64_ctor_body_p(Fn, Body, Typtbl),
            Tenv0 = xa_typ_env_bind_params(Params, Ptypes, nil),
            Sfenv0 = xa_o2_sfenv_init_params(Params, Ptypes, Allowbig, Mset, nil),
            Ctxinfo = [
                Fn,
                Stubs,
                Tfn,
                Typtbl,
                Totaltbl0,
                Noalloc0,
                Fncaps,
                Globs,
                Hasraw,
                Retcnts,
                xa_o2_fn_uniq_names(Fn, Params, Body, Utbl)
            ],
            Pseed = xa_o2_bshad_names(Params, xa_sym_set_add_list(Params, Fseed)),
            Rw = xa_o2_rw_fixpt_pseed(Body, Pseed, Stubs, Mset, Globs, Ctxinfo, Tenv0, Sfenv0, 0, nil),
            Nbody = al_car(Rw),
            Fchg = al_cdr(Rw),
            Nacc = case al_truthy(Fchg) of
                true ->
                    case al_truthy(xa_ast_exceeds_depth_p(Nbody, 200)) of
                        true -> al_cons(al_cons(deep, Fn), Acc);
                        false ->
                            Nfrec = [al_nth(0, Frec), al_nth(1, Frec), Params, Nbody],
                            Nmres = xa_analyze_fn_body_with(Params, Nbody),
                            al_cons([Fn, Nfrec, Nmres], Acc)
                    end;
                false -> Acc
            end,
            xa_o2_rw_chunk_loop(
                al_cdr(Items),
                Stubs,
                Globs,
                Fseed,
                Tfn,
                Typtbl,
                Totaltbl0,
                Noalloc0,
                Fncaps,
                Hasraw,
                Retcnts,
                Utbl,
                Nacc
            )
    end.

%% `pmap-vec` worker entry rewriting one slice of functions under `-O2`.
xa_o2_rw_chunk_worker(Task) ->
    xa_o2_rw_chunk_loop(
        al_nth(0, Task),
        al_nth(1, Task),
        al_nth(2, Task),
        al_nth(3, Task),
        al_nth(4, Task),
        al_nth(5, Task),
        al_nth(6, Task),
        al_nth(7, Task),
        al_nth(8, Task),
        al_nth(9, Task),
        al_nth(10, Task),
        al_nth(11, Task),
        nil
    ).

%% Split a name list into `k` contiguous slices for parallel `-O2` AST rewriting.
xa_o2_split_names_loop(Names, Remk, Q, R, Acc) ->
    case (Remk =< 0) of
        true -> lists:reverse(Acc);
        false ->
            Sz = al_wrap((Q + case (R > 0) of
    true -> 1;
    false -> 0
end)),
            Sp = xa_be_a64_par_take_drop(Names, Sz, nil),
            xa_o2_split_names_loop(
                al_cdr(Sp),
                al_wrap((Remk - 1)),
                Q,
                case (R > 0) of
                    true -> al_wrap((R - 1));
                    false -> 0
                end,
                al_cons(al_car(Sp), Acc)
            )
    end.

%% Build a vector of parallel worker tasks from split `(fn frec mres)` chunks and compact `stub-funs`.
xa_o2_mk_rw_tasks_loop(Chunks, Stubs, Globs, Fseed, Tfn, Typtbl, Totaltbl0, Noalloc0, Fncaps, Hasraw, Retcnts, Utbl, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_o2_mk_rw_tasks_loop(
                al_cdr(Chunks),
                Stubs,
                Globs,
                Fseed,
                Tfn,
                Typtbl,
                Totaltbl0,
                Noalloc0,
                Fncaps,
                Hasraw,
                Retcnts,
                Utbl,
                al_cons([
                    al_car(Chunks),
                    Stubs,
                    Globs,
                    Fseed,
                    Tfn,
                    Typtbl,
                    Totaltbl0,
                    Noalloc0,
                    Fncaps,
                    Hasraw,
                    Retcnts,
                    Utbl
                ], Acc)
            )
    end.

%% Apply one worker's `(fn nfrec nmres)` updates onto `funs` and `mres`, collecting `(deep . fn)` names for sequential fallback.
xa_o2_apply_rw_updates_mres(Upds, Funs, Mres, Chg, Deep) ->
    case (Upds =:= nil orelse Upds =:= []) of
        true -> [Funs, Chg, Deep, Mres];
        false ->
            U = al_car(Upds),
            case (al_car(U) =:= deep) of
                true -> xa_o2_apply_rw_updates_mres(al_cdr(Upds), Funs, Mres, true, al_cons(al_cdr(U), Deep));
                false ->
                    Fn = al_nth(0, U),
                    Nfrec = al_nth(1, U),
                    Wmr = al_nth(2, U),
                    Nmres = case (Mres =:= nil orelse Mres =:= []) of
                        true -> nil;
                        false -> xa_sb_put(Fn, Wmr, Mres)
                    end,
                    xa_o2_apply_rw_updates_mres(al_cdr(Upds), xa_sb_put(Fn, Nfrec, Funs), Nmres, true, Deep)
            end
    end.

%% Merge all parallel `-O2` worker update lists into `funs` and `mres` in deterministic chunk order.
xa_o2_merge_rw_vec_mres(ResVec, Idx, N, Funs, Mres, Chg, Deep) ->
    case (Idx >= N) of
        true -> [Funs, Chg, lists:reverse(Deep), Mres];
        false ->
            Pr = xa_o2_apply_rw_updates_mres(al_at(ResVec, Idx), Funs, Mres, Chg, Deep),
            xa_o2_merge_rw_vec_mres(
                ResVec,
                al_wrap((Idx + 1)),
                N,
                al_nth(0, Pr),
                al_nth(3, Pr),
                al_nth(1, Pr),
                al_nth(2, Pr)
            )
    end.

%% Run `-O2` AST rewrites across all functions (parallelizing via `pmap-vec` with compact `stub-funs` and 4/8/16 workers
%% for non-sandbox modules with >=160 defs), reusing and updating `mres-tbl` and returning `(list funs chg mres1)`.
%% The two paths are not interchangeable: the sequential loop lets later functions see earlier rewritten bodies (e.g.
%% generated constructors/accessors), while workers see the original stubs, so moving this threshold changes `-O2` code.
xa_o2_rw_defuns_par_mres(Names, Funs, Globs, Fseed, Tfn, Typtbl, Totaltbl0, Noalloc0, Fncaps, Hasraw, Retcnts, MresTbl, Sb, Utbl) ->
    N = xa_list_len(Names),
    case ((Sb =:= nil orelse Sb =:= []) andalso (N >= 160)) of
        true ->
            Pr = xa_o2_rw_collect_items(Names, Funs, MresTbl, nil, nil),
            Safe = al_car(Pr),
            Deep0 = al_cdr(Pr),
            Ns = xa_list_len(Safe),
            case (Ns < 80) of
                true ->
                    xa_o2_rw_defuns_loop_mres(
                        Names,
                        Funs,
                        Globs,
                        Fseed,
                        Tfn,
                        Typtbl,
                        Totaltbl0,
                        Noalloc0,
                        Fncaps,
                        Hasraw,
                        Retcnts,
                        MresTbl,
                        nil,
                        Utbl
                    );
                false ->
                    Stubs = xa_o2_rw_build_stubs(Names, Funs, nil),
                    Retcnts1 = case (Noalloc0 =:= nil orelse Noalloc0 =:= []) of
                        true -> Retcnts;
                        false -> xa_o2_precompute_noalloc_retcnts(Names, Noalloc0, Funs, Globs, Retcnts)
                    end,
                    Nw = case (Ns >= 640) of
                        true -> 16;
                        false -> case (Ns >= 320) of
                            true -> 8;
                            false -> 4
                        end
                    end,
                    Chunks = xa_o2_split_names_loop(Safe, Nw, al_wrap(al_div(Ns, Nw)), al_mod(Ns, Nw), nil),
                    Tasks = xa_o2_mk_rw_tasks_loop(
                        Chunks,
                        Stubs,
                        Globs,
                        Fseed,
                        Tfn,
                        Typtbl,
                        Totaltbl0,
                        Noalloc0,
                        Fncaps,
                        Hasraw,
                        Retcnts1,
                        Utbl,
                        nil
                    ),
                    ResVec = pmap_vec(fun xa_o2_rw_chunk_worker/1, Tasks),
                    Mr = xa_o2_merge_rw_vec_mres(ResVec, 0, al_len(ResVec), Funs, MresTbl, nil, nil),
                    Funs1 = al_nth(0, Mr),
                    Chg1 = al_nth(1, Mr),
                    Deep = xa_append_fast(Deep0, al_nth(2, Mr)),
                    Mres1 = al_nth(3, Mr),
                    case (Deep =:= nil orelse Deep =:= []) of
                        true -> [Funs1, Chg1, Mres1];
                        false ->
                            xa_o2_rw_defuns_loop_mres(
                                Deep,
                                Funs1,
                                Globs,
                                Fseed,
                                Tfn,
                                Typtbl,
                                Totaltbl0,
                                Noalloc0,
                                Fncaps,
                                Hasraw,
                                Retcnts1,
                                Mres1,
                                Chg1,
                                Utbl
                            )
                    end
            end;
        false ->
            xa_o2_rw_defuns_loop_mres(
                Names,
                Funs,
                Globs,
                Fseed,
                Tfn,
                Typtbl,
                Totaltbl0,
                Noalloc0,
                Fncaps,
                Hasraw,
                Retcnts,
                MresTbl,
                nil,
                Utbl
            )
    end.

%% Top-level `-O2` AST optimization driver reusing precomputed `mres0` (also after a stripping pass that left the function
%% table and order untouched), optionally skipping redundant generic pre-check when callers already ran
%% `xa-o2-precheck-types-with`, and returning `(list mod2 rwchg mres1)`.
xa_o2_transform_mod_mres_opts(Mod0, Mres0, SkipGchk) ->
    Tt0 = xa_cmod_typtbl(Mod0),
    St0 = case (Tt0 =:= nil orelse Tt0 =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt0))
    end,
    Notc = (not al_null(xa_nth_safe(6, xa_cmod_cflags(Mod0)))),
    Hasgen0 = case xa_cmod_strict_types_p(Mod0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not (St0 =:= nil orelse St0 =:= [])) of
                true ->
                    case xa_sb_has_p(" ?has_gen", St0) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case case al_truthy(xa_sb_has_p(" ?has_ho_strong", St0)) of
                                true ->
                                    ((not al_truthy(xa_typ_table_empty_p(Tt0))) orelse al_null(xa_cmod_sandbox_p(Mod0)));
                                false -> nil
                            end of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case al_truthy(xa_sb_has_p(" ?has_ho", St0)) of
                                        true ->
                                            (not al_truthy(xa_typ_table_empty_p(Tt0)));
                                        false -> nil
                                    end
                            end
                    end;
                false -> nil
            end
    end,
    _Gchk = case ((SkipGchk =:= nil orelse SkipGchk =:= []) andalso
        (Notc =:= nil orelse Notc =:= []) andalso
        al_truthy(Hasgen0) andalso
        al_null(xa_sb_has_p(" ?o2_transformed", St0))) of
        true -> xa_infer_types_mod_opts(xa_infer_fixparams_with(Mod0, Mres0), true, nil);
        false -> nil
    end,
    Mod = xa_strip_let_ann_mod(Mod0),
    Names = xa_cmod_xcmfunord(Mod),
    Funs0 = xa_cmod_xcmfuns(Mod),
    Sb = xa_cmod_sandbox_p(Mod),
    Mr0 = case ((not (Mres0 =:= nil orelse Mres0 =:= [])) andalso
        ((Mod =:= Mod0) orelse
            ((Funs0 =:= xa_cmod_xcmfuns(Mod0)) andalso (Names =:= xa_cmod_xcmfunord(Mod0))))) of
        true -> Mres0;
        false -> xa_o2_mres_build(Names, Funs0, nil)
    end,
    Fseed = xa_o2_bshad_fns(Names, nil),
    Totaltbl0 = xa_o2_compute_totaltbl_with(Mod, Mr0),
    RwTotal = case al_truthy(Notc) of
        true ->
            Tt = xa_cmod_typtbl(Mod),
            xa_o2_total_guard_free(
                Names,
                Totaltbl0,
                case (Tt =:= nil orelse Tt =:= []) of
                    true -> nil;
                    false -> al_car(Tt)
                end,
                nil
            );
        false -> Totaltbl0
    end,
    Hasraw = xa_o2_mod_has_raw_struct_p(Mod),
    Sr0 = xa_o2_noalloc_seed_with(Names, Funs0, Hasraw, Mr0, nil, nil),
    Noalloc0 = xa_o2_noalloc_fixpt(al_cdr(Sr0), Funs0, al_car(Sr0), Hasraw),
    Rwr = xa_o2_rw_defuns_par_mres(
        Names,
        Funs0,
        xa_cmod_xcmglobs(Mod),
        Fseed,
        xa_cmod_trace_fn(Mod),
        case al_truthy(Notc) of
            true -> nil;
            false -> xa_cmod_typtbl(Mod)
        end,
        RwTotal,
        Noalloc0,
        xa_cmod_fncaps(Mod),
        Hasraw,
        xa_nth_safe(5, xa_cmod_cflags(Mod)),
        Mr0,
        Sb,
        xa_cmod_utbl(Mod)
    ),
    Nfuns = al_nth(0, Rwr),
    Rwchg = al_nth(1, Rwr),
    Mres1 = al_nth(2, Rwr),
    V = al_cdr(al_cdr(al_cdr(Mod))),
    Mod1a = case al_truthy(Rwchg) of
        true -> xa_cmod_with_v(Mod, al_put(V, 0, Nfuns));
        false -> Mod
    end,
    Tt1 = xa_cmod_typtbl(Mod1a),
    St1 = case (Tt1 =:= nil orelse Tt1 =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt1))
    end,
    Mod1 = case ((not (St1 =:= nil orelse St1 =:= [])) andalso al_truthy(Hasgen0)) of
        true -> xa_cmod_set_typtbl(Mod1a, [al_car(Tt1), xa_sb_put(" ?o2_transformed", true, St1)]);
        false -> Mod1a
    end,
    Lintbl = xa_o2_compute_lintbl_mres(
        Mod1,
        (Rwchg =:= nil orelse Rwchg =:= []),
        Noalloc0,
        Totaltbl0,
        Fseed,
        Hasraw,
        Mres1
    ),
    Mod2 = xa_cmod_set_lintbl(
        xa_cmod_set_o2(
            Mod1,
            [true, nil, xa_cmod_typtbl(Mod1), xa_cmod_cflags(Mod1), xa_cmod_retguard(Mod1), xa_cmod_extra(Mod1)]
        ),
        Lintbl
    ),
    [Mod2, Rwchg, Mres1].

%% Queries whether a function parameter is certified for FBIP in-place HAMT map updates in `lintbl` (never a `&`
%% borrow parameter, whose caller still owns the map).
xa_o2_param_mlin_p(Fname, Pname, Mod) ->
    Mtbl = xa_lintbl_map(xa_cmod_lintbl(Mod)),
    case (Mtbl =:= nil orelse Mtbl =:= []) of
        true -> nil;
        false ->
            Hit = xa_sb_get_val(Fname, Mtbl),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    case al_truthy(xa_str_in_list_p(Pname, Hit)) of
                        true ->
                            al_null(xa_o2_param_borrow_p(Fname, Pname, Mod));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Queries whether a function parameter is certified for FBIP in-place destructive `reverse` in `lintbl` (never a `&`
%% borrow parameter).
xa_o2_param_rlin_p(Fname, Pname, Mod) ->
    Rtbl = xa_lintbl_rev(xa_cmod_lintbl(Mod)),
    case (Rtbl =:= nil orelse Rtbl =:= []) of
        true -> nil;
        false ->
            Hit = xa_sb_get_val(Fname, Rtbl),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    case al_truthy(xa_str_in_list_p(Pname, Hit)) of
                        true ->
                            al_null(xa_o2_param_borrow_p(Fname, Pname, Mod));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when a declared raw parameter type is a `&` borrow (Wave-T18): a symbol named exactly one of the borrow
%% container types, or a list headed by one. Whole names only, so `&rest`, `&open` and other markers never match.
xa_o2_borrow_rawt_p(Rawt) ->
    H = case (is_list(Rawt) andalso Rawt =/= []) of
        true -> al_car(Rawt);
        false -> Rawt
    end,
    case is_atom(H) of
        true ->
            case (not (H =:= nil orelse H =:= [])) of
                true ->
                    xa_str_in(
                        string:lowercase(al_str(H)),
                        "&vec",
                        "&map",
                        "&record",
                        "&strbuf",
                        "&i64-vec",
                        "&f64-vec",
                        "&f32-vec",
                        "&i32-vec",
                        "&u8-vec"
                    );
                false -> nil
            end;
        false -> nil
    end.

%% Element `i` of a list, or nil past its end (or for a non-list).
xa_o2_nth_or_nil(Xs, I) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (I =< 0) of
            true -> al_car(Xs);
            false -> xa_o2_nth_or_nil(al_cdr(Xs), (I - 1))
        end
    end.

%% Index of the parameter named `pname` in `params` from `i`, or -1.
xa_o2_param_index(Params, Pname, I) ->
    case al_null((is_list(Params) andalso Params =/= [])) of
        true -> -1;
        false -> case (al_str(al_car(Params)) =:= Pname) of
            true -> I;
            false -> xa_o2_param_index(al_cdr(Params), Pname, (I + 1))
        end
    end.

%% True when parameter `pname` of module function `fname` is a `&` borrow: its uniqueness slot is `(bor . base)`, or
%% its raw type (kept under `" ?gfn:<name>"` in generic modules) is a borrow type (xa-o2-borrow-rawt-p).
xa_o2_param_borrow_p(Fname, Pname, Mod) ->
    Frec = xa_sb_get_val(Fname, xa_cmod_xcmfuns(Mod)),
    Idx = case (is_list(Frec) andalso Frec =/= []) of
        true -> xa_o2_param_index(al_nth(2, Frec), Pname, 0);
        false -> -1
    end,
    Uh = xa_uq_utbl_get(Fname, xa_cmod_utbl(Mod)),
    Slot = case ((is_list(Uh) andalso Uh =/= []) andalso al_pairp(al_cdr(Uh))) of
        true -> xa_o2_nth_or_nil(al_car(al_cdr(Uh)), Idx);
        false -> nil
    end,
    Tt = xa_cmod_typtbl(Mod),
    St = case (is_list(Tt) andalso Tt =/= []) of
        true -> al_car(al_cdr(Tt));
        false -> nil
    end,
    Gf = case (St =:= nil orelse St =:= []) of
        true -> nil;
        false -> xa_sb_get_val((" ?gfn:" ++ Fname), St)
    end,
    case (Idx >= 0) of
        true ->
            case ((is_list(Slot) andalso Slot =/= []) andalso (al_car(Slot) =:= 'bor')) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (is_list(Gf) andalso Gf =/= []) of
                        true ->
                            xa_o2_borrow_rawt_p(xa_o2_nth_or_nil(al_car(Gf), Idx));
                        false -> nil
                    end
            end;
        false -> nil
    end.

%% `mset` extended with every `&` borrow parameter of `fname` (xa-o2-param-borrow-p), so the HAMT map and `reverse`
%% linear-ownership seeds (xa-o2-mlin-init-flags, xa-o2-rlin-init-flags) never take a borrowed parameter as a candidate.
xa_o2_borrow_mset(Fname, Params, Mod, Mset) ->
    case al_null((is_list(Params) andalso Params =/= [])) of
        true -> Mset;
        false -> case al_truthy(xa_o2_param_borrow_p(Fname, al_str(al_car(Params)), Mod)) of
            true -> xa_o2_borrow_mset(Fname, al_cdr(Params), Mod, xa_avl_put(al_str(al_car(Params)), true, Mset));
            false -> xa_o2_borrow_mset(Fname, al_cdr(Params), Mod, Mset)
        end
    end.

%% Enforces static `--caps` permission for a builtin during `-O2` precheck to match `-O1` codegen rejections.
xa_o2_pre_cap_guard(Hname, Cspec) ->
    case (Cspec =:= nil orelse Cspec =:= []) of
        true -> true;
        false ->
            Rc = xa_op_required_cap(Hname),
            case ((not (Rc =:= nil orelse Rc =:= [])) andalso al_null(xa_cap_allowed_p(Rc, al_cdr(Cspec)))) of
                true -> error(("Capability error in codegen: " ++ (Hname ++ (" requires capability " ++ Rc))));
                false -> true
            end
    end.

%% `xa-o2-pre-cap-guard` for a direct builtin call, using its call-site capability (`xa-op-call-required-cap`).
xa_o2_pre_call_cap_guard(Hname, Args, Cspec) ->
    case (Cspec =:= nil orelse Cspec =:= []) of
        true -> true;
        false ->
            Rc = xa_op_call_required_cap(Hname, Args),
            case ((not (Rc =:= nil orelse Rc =:= [])) andalso al_null(xa_cap_allowed_p(Rc, al_cdr(Cspec)))) of
                true -> error(("Capability error in codegen: " ++ (Hname ++ (" requires capability " ++ Rc))));
                false -> true
            end
    end.

%% Validates `let`/`let*` binding lists are proper lists of 2-element `(sym expr)` pairs during `-O2` precheck.
xa_o2_pre_let_bnds_ok_p(Bnds) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> nil;
            false -> B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso
                al_truthy(xa_asm_proper_list_p(B)) andalso
                is_atom(al_car(B)) andalso
                al_pairp(al_cdr(B)) andalso
                al_null(al_cdr(al_cdr(B)))) of
                true -> xa_o2_pre_let_bnds_ok_p(al_cdr(Bnds));
                false -> nil
            end
        end
    end.

%% Queues `let*` RHSs and body with sequentially extended lexical scope for `-O2` precheck.
xa_o2_pre_push_letstar(Bnds, Body, Lex, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_push_exprs_with(Lex, Stk, Body);
        false ->
            B = al_car(Bnds),
            S1 = al_cons(al_cons(al_nth(1, B), Lex), Stk),
            xa_o2_pre_push_letstar(al_cdr(Bnds), Body, xa_avl_put(al_str(al_car(B)), true, Lex), S1)
    end.

%% Validates `cond` clauses and queues expressions up to the first unconditional catch-all (`t`/`else`/`otherwise`).
xa_o2_pre_push_cond(Cls, Lex, Funs, Globs, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(xa_asm_proper_list_p(Cl))) of
                true -> error("Malformed cond clause");
                false ->
                    Tst = al_car(Cl),
                    Iscatch = case ((Tst =:= true) andalso al_null(xa_sb_has_p("t", Lex))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case ((Tst =:= 'else') orelse (Tst =:= otherwise)) of
                                true ->
                                    xa_o2_tf_cond_kw_p(Tst, Lex, Funs, Globs);
                                false -> nil
                            end
                    end,
                    case al_truthy(Iscatch) of
                        true -> xa_push_exprs_with(Lex, Stk, al_cdr(Cl));
                        false -> xa_o2_pre_push_cond(al_cdr(Cls), Lex, Funs, Globs, xa_push_exprs_with(Lex, Stk, Cl))
                    end
            end
    end.

%% Validates `case` clauses and queues bodies up to the first default arm (`else`/`t`) during `-O2` precheck.
xa_o2_pre_push_case(Cls, Lex, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(xa_asm_proper_list_p(Cl))) of
                true -> error("Malformed case clause");
                false ->
                    S1 = xa_push_exprs_with(Lex, Stk, al_cdr(Cl)),
                    case al_truthy(xa_case_is_def_head_p(al_car(Cl))) of
                        true -> S1;
                        false -> xa_o2_pre_push_case(al_cdr(Cls), Lex, S1)
                    end
            end
    end.

%% Whitelist of compiler-synthesized internal range/paren/subtag helpers accepted by `-O2` precheck at fixed arities.
xa_o2_pre_special_call_p(Hn, Argc) ->
    (((Hn =:= "xa-std-lparen") andalso (Argc =:= 0)) orelse
        ((Hn =:= "xa-std-rparen") andalso (Argc =:= 0)) orelse
        ((Hn =:= "__xa_plain_vec_p") andalso (Argc =:= 1)) orelse
        ((Hn =:= "__xa_raw_f64_struct_p") andalso (Argc =:= 3)) orelse
        ((Hn =:= "__xa_raw_i64_struct_p") andalso (Argc =:= 3)) orelse
        ((Hn =:= "__xa_str_range_to_sym") andalso (Argc =:= 3)) orelse
        ((Hn =:= "__xa_str_range_to_str") andalso (Argc =:= 3)) orelse
        ((Hn =:= "__xa_slice_chk") andalso (Argc =:= 3)) orelse
        ((Hn =:= "__xa_map_get_str_range") andalso (Argc =:= 4)) orelse
        ((Hn =:= "__xa_str_range_eq") andalso (Argc =:= 4))).

%% Validates call arity (<=1030 args), capability permission, and binding existence for `-O2` == `-O1` error parity.
xa_o2_pre_check_call(Hn, Args, Argc, Lex, Rem, Funs, Globs, Cspec, Intop) ->
    case ((Hn =:= "__xa_par_vec") orelse
        (Hn =:= "__xa_par_ref") orelse
        (Hn =:= "__xa_par_run") orelse
        (Hn =:= "__xa_future") orelse
        (Hn =:= "__xa_ffi_cb")) of
        true -> _Ac = case (Hn =:= "__xa_par_vec") of
            true -> true;
            false -> case (Hn =:= "__xa_par_ref") of
                true -> xa_arity_check(Hn, al_cons(2, 2), Argc);
                false -> case (Hn =:= "__xa_ffi_cb") of
                    true -> xa_o2_pre_cap_guard(Hn, Cspec),
                    xa_arity_check(Hn, al_cons(3, 3), Argc);
                    false -> xa_arity_check(Hn, al_cons(1, 1), Argc)
                end
            end
        end,
        xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop);
        false -> case (not al_null(xa_sb_has_p(Hn, Lex))) of
            true -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop);
            false -> case (al_truthy(xa_nt_cast_head_p(Hn)) andalso (Argc =:= 2)) of
                true -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, al_cdr(Args)), Funs, Globs, Cspec, Intop);
                false -> case al_truthy(xa_o2_pre_special_call_p(Hn, Argc)) of
                    true -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop);
                    false -> Fhit = xa_sb_get(Hn, Funs),
                    case al_null((Fhit =:= nil orelse Fhit =:= [])) of
                        true ->
                            Frec = al_cdr(Fhit),
                            Ar = al_nth(1, Frec),
                            _Ac_1 = case (Ar < 0) of
                                true -> true;
                                false -> xa_arity_check(Hn, al_cons(Ar, Ar), Argc)
                            end,
                            case (Argc > 1030) of
                                true -> error("Too many call arguments (max 1030)");
                                false -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop)
                            end;
                        false ->
                            Bn = xa_bi_name(Hn),
                            Binfo = xa_builtin_info(Bn),
                            case al_null((Binfo =:= nil orelse Binfo =:= [])) of
                                true -> _Cg = xa_o2_pre_call_cap_guard(Bn, Args, Cspec),
                                _Ac_2 = xa_arity_check(Bn, xa_builtin_arity_range(Bn, al_car(Binfo)), Argc),
                                xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop);
                                false -> case ((Hn =:= "t") orelse (Hn =:= "nil")) of
                                    true -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop);
                                    false -> error(("Unbound variable: " ++ Hn))
                                end
                            end
                    end
                end
            end
        end
    end.

%% Single-pass explicit-stack validator matching every `-O1` compile-time rejection before `-O2` DCE/folding
%% can erase dead errors.
xa_o2_pre_loop(Stk, Funs, Globs, Cspec, Intop) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Top),
            Lex = al_cdr(Top),
            case ((Expr =:= nil orelse Expr =:= []) orelse
                is_number(Expr) orelse
                is_list(Expr) orelse
                (Expr =:= true)) of
                true -> xa_o2_pre_loop(Rem, Funs, Globs, Cspec, Intop);
                false -> case is_atom(Expr) of
                    true -> Nm = al_str(Expr),
                    case (al_truthy(xa_sb_has_p(Nm, Lex)) orelse
                        (Nm =:= "t") orelse
                        (Nm =:= "nil") orelse
                        al_truthy(xa_sb_has_p(Nm, Funs))) of
                        true -> xa_o2_pre_loop(Rem, Funs, Globs, Cspec, Intop);
                        false ->
                            Bn = xa_bi_name(Nm),
                            case (not al_null(xa_builtin_info(Bn))) of
                                true ->
                                    _Cg = xa_o2_pre_cap_guard(Bn, Cspec),
                                    xa_o2_pre_loop(Rem, Funs, Globs, Cspec, Intop);
                                false -> error(("Unbound variable: " ++ Nm))
                            end
                    end;
                    false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                        true -> xa_o2_pre_loop(Rem, Funs, Globs, Cspec, Intop);
                        false -> Hd = al_car(Expr),
                        Args = al_cdr(Expr),
                        Argc = xa_chk_plen(Args, 0),
                        case (Argc < 0) of
                            true -> error("Malformed form: improper list");
                            false -> case al_null(is_atom(Hd)) of
                                true -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Expr), Funs, Globs, Cspec, Intop);
                                false -> case Hd of
                                    quote -> case (not (Argc =:= 1)) of
                                        true -> error("Malformed quote form");
                                        false -> xa_o2_pre_loop(Rem, Funs, Globs, Cspec, Intop)
                                    end;
                                    'if' -> case ((Argc < 2) orelse (Argc > 3)) of
                                        true -> error("Malformed if form");
                                        false -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop)
                                    end;
                                    'let' -> case ((Argc < 1) orelse al_null(xa_o2_pre_let_bnds_ok_p(al_car(Args)))) of
                                        true -> error("Malformed let form");
                                        false ->
                                            Bnds = al_car(Args),
                                            S1 = xa_push_let_rhss(Bnds, Lex, Rem),
                                            Nlex = xa_sym_set_add_list(xa_cap_let_names(Bnds, nil), Lex),
                                            xa_o2_pre_loop(xa_push_exprs_with(Nlex, S1, al_cdr(Args)), Funs, Globs, Cspec, Intop)
                                    end;
                                    'let*' -> case ((Argc < 1) orelse al_null(xa_o2_pre_let_bnds_ok_p(al_car(Args)))) of
                                        true -> error("Malformed let* form");
                                        false ->
                                            xa_o2_pre_loop(
                                                xa_o2_pre_push_letstar(al_car(Args), al_cdr(Args), Lex, Rem),
                                                Funs,
                                                Globs,
                                                Cspec,
                                                Intop
                                            )
                                    end;
                                    'mv-let' -> case ((Argc < 2) orelse al_null(xa_asm_proper_list_p(al_car(Args)))) of
                                        true -> error("Malformed mv-let form");
                                        false ->
                                            _Idok = xa_pure_id_chk(al_car(Args)),
                                            Pns = xa_pure_param_names(al_car(Args), nil),
                                            Nlex_1 = xa_sym_set_add_list(Pns, Lex),
                                            xa_o2_pre_loop(
                                                al_cons(al_cons(al_nth(1, Args), Lex), xa_push_exprs_with(Nlex_1, Rem, al_cdr(al_cdr(Args)))),
                                                Funs,
                                                Globs,
                                                Cspec,
                                                Intop
                                            )
                                    end;
                                    lambda -> case ((Argc < 1) orelse al_null(xa_asm_proper_list_p(al_car(Args)))) of
                                        true -> error("Malformed lambda form");
                                        false -> case (xa_list_len(al_car(Args)) > 1030) of
                                            true -> error("Too many function parameters (max 1030)");
                                            false -> _Idok_1 = xa_pure_id_chk(al_car(Args)),
                                            Lh = xa_parse_lambda_hdr(Args),
                                            Pns_1 = al_nth(1, Lh),
                                            Lbody = al_nth(4, Lh),
                                            _Lmc = case al_truthy(Intop) of
                                                true -> xa_analyze_fn_body_with(xa_append_fast(Pns_1, xa_avl_keys_stk([Lex], nil)), Lbody);
                                                false -> nil
                                            end,
                                            case (al_truthy(Intop) andalso al_null(al_null(al_car(_Lmc)))) of
                                                true -> error("Pure error: TAG_CELL mutable closure box is not supported");
                                                false ->
                                                    Nlex_2 = xa_sym_set_add_list(Pns_1, Lex),
                                                    xa_o2_pre_loop(xa_push_exprs_with(Nlex_2, Rem, Lbody), Funs, Globs, Cspec, Intop)
                                            end
                                        end
                                    end;
                                    'case' -> case (Argc < 1) of
                                        true -> error("Malformed case form");
                                        false ->
                                            xa_o2_pre_loop(
                                                xa_o2_pre_push_case(al_cdr(Args), Lex, al_cons(al_cons(al_car(Args), Lex), Rem)),
                                                Funs,
                                                Globs,
                                                Cspec,
                                                Intop
                                            )
                                    end;
                                    'cond' -> xa_o2_pre_loop(xa_o2_pre_push_cond(Args, Lex, Funs, Globs, Rem), Funs, Globs, Cspec, Intop);
                                    setq -> error("Pure error: Alien is strictly pure; setq is not supported");
                                    while -> error("Pure error: Alien is strictly pure; while is not supported");
                                    defvar -> error("Pure error: Alien is strictly pure; defvar is not supported");
                                    'return-val' -> xa_o2_pre_loop(
                                        case (is_list(Args) andalso Args =/= []) of
                                            true -> al_cons(al_cons(al_car(Args), Lex), Rem);
                                            false -> Rem
                                        end,
                                        Funs,
                                        Globs,
                                        Cspec,
                                        Intop
                                    );
                                    AlCase_1 when AlCase_1 =:= progn; AlCase_1 =:= 'and'; AlCase_1 =:= 'or'; AlCase_1 =:= values; AlCase_1 =:= 'with-arena'; AlCase_1 =:= 'catch-return' -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop);
                                    _ -> Hn = al_str(Hd),
                                    case ((al_len(Hn) > 0) andalso (al_at(Hn, 0) =:= 95)) of
                                        true ->
                                            case (Hn =:= "__xa_vec_lit") of
                                                true -> xa_o2_pre_loop(Rem, Funs, Globs, Cspec, Intop);
                                                false -> case (Hn =:= "__xa_contract_fail") of
                                                    true -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop);
                                                    false -> case (Hn =:= "__xa_contract_nonnegative") of
                                                        true -> _Ac = xa_arity_check(">=", al_cons(2, 2), Argc),
                                                        xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop);
                                                        false -> case ((Hn =:= "__xa_raw_f64_struct") orelse (Hn =:= "__xa_raw_i64_struct")) of
                                                            true -> case (Argc < 1) of
                                                                true -> error(("Malformed " ++ Hn));
                                                                false -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, al_cdr(Args)), Funs, Globs, Cspec, Intop)
                                                            end;
                                                            false -> case ((Hn =:= "__xa_raw_f64_ref") orelse (Hn =:= "__xa_raw_i64_ref")) of
                                                                true -> case (not (Argc =:= 2)) of
                                                                    true -> error(("Malformed " ++ Hn));
                                                                    false -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop)
                                                                end;
                                                                false -> case (Hn =:= "__xa_plain_vec_p") of
                                                                    true -> case (not (Argc =:= 1)) of
                                                                        true -> error("Malformed __xa_plain_vec_p");
                                                                        false -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop)
                                                                    end;
                                                                    false -> case ((Hn =:= "__xa_raw_f64_struct_p") orelse (Hn =:= "__xa_raw_i64_struct_p")) of
                                                                        true -> case (not (Argc =:= 3)) of
                                                                            true -> error(("Malformed " ++ Hn));
                                                                            false -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop)
                                                                        end;
                                                                        false -> case (Hn =:= "__xa_lam_ret") of
                                                                            true -> case ((not (Argc =:= 1)) orelse al_null(is_list(al_car(Args)))) of
                                                                                true -> error("Malformed __xa_lam_ret");
                                                                                false -> xa_o2_pre_loop(Rem, Funs, Globs, Cspec, Intop)
                                                                            end;
                                                                            false -> case (Hn =:= "__xa_setq") of
                                                                                true -> case ((not (Argc =:= 2)) orelse al_null(is_atom(al_car(Args)))) of
                                                                                    true -> error("Malformed __xa_setq form");
                                                                                    false ->
                                                                                        Vnm = al_str(al_car(Args)),
                                                                                        case al_null(xa_sb_has_p(Vnm, Lex)) of
                                                                                            true -> error(("Pure error: __xa_setq requires unboxed local slot: " ++ Vnm));
                                                                                            false -> xa_o2_pre_loop(al_cons(al_cons(al_nth(1, Args), Lex), Rem), Funs, Globs, Cspec, Intop)
                                                                                        end
                                                                                end;
                                                                                false -> case (Hn =:= "__xa_uniq") of
                                                                                    true -> case ((Argc < 2) orelse (Argc > 4)) of
                                                                                        true -> error("Malformed __xa_uniq form");
                                                                                        false -> xa_o2_pre_loop(al_cons(al_cons(al_nth(1, Args), Lex), Rem), Funs, Globs, Cspec, Intop)
                                                                                    end;
                                                                                    false -> case (Hn =:= "__xa_while") of
                                                                                        true -> case (Argc < 1) of
                                                                                            true -> error("Malformed __xa_while form");
                                                                                            false -> xa_o2_pre_loop(xa_push_exprs_with(Lex, Rem, Args), Funs, Globs, Cspec, Intop)
                                                                                        end;
                                                                                        false -> xa_o2_pre_check_call(Hn, Args, Argc, Lex, Rem, Funs, Globs, Cspec, Intop)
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
                                        false -> xa_o2_pre_check_call(Hn, Args, Argc, Lex, Rem, Funs, Globs, Cspec, Intop)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Validates parameter counts (<=1030), form shapes, `TAG_CELL` bans, and bodies for all module functions in
%% `-O2` precheck, reusing precomputed `mres-tbl` entries when available.
xa_o2_pre_check_defuns_with(Names, Funs, Globs, Cspec, MresTbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            case (Frec =:= nil orelse Frec =:= []) of
                true -> xa_o2_pre_check_defuns_with(al_cdr(Names), Funs, Globs, Cspec, MresTbl);
                false ->
                    Params = al_nth(2, Frec),
                    Body = al_nth(3, Frec),
                    case (Body =:= nil orelse Body =:= []) of
                        true -> xa_o2_pre_check_defuns_with(al_cdr(Names), Funs, Globs, Cspec, MresTbl);
                        false -> case (xa_list_len(Params) > 1030) of
                            true -> error("Too many function parameters (max 1030)");
                            false -> case (al_null(xa_asm_proper_list_p(Params)) orelse
                                al_null(xa_o2_sc_all_syms_p(Params)) orelse
                                al_null(xa_asm_proper_list_p(Body))) of
                                true -> error(("Malformed defun form: " ++ Fn));
                                false -> Mhit = xa_sb_get_val(Fn, MresTbl),
                                Mc = case (not (Mhit =:= nil orelse Mhit =:= [])) of
                                    true -> Mhit;
                                    false -> xa_analyze_fn_body_with(Params, Body)
                                end,
                                case al_null(al_null(al_car(Mc))) of
                                    true -> error("Pure error: TAG_CELL mutable closure box is not supported");
                                    false ->
                                        Lex0 = xa_sym_set_add_list(Params, nil),
                                        _Ok = xa_o2_pre_loop(xa_push_exprs_with(Lex0, nil, Body), Funs, Globs, Cspec, nil),
                                        xa_o2_pre_check_defuns_with(al_cdr(Names), Funs, Globs, Cspec, MresTbl)
                                end
                            end
                        end
                    end
            end
    end.

%% Seed -O2 pre-check function table with (extern-c ...) declarations so FFI calls validate arity cleanly.
xa_o2_pre_seed_ffi_externs(Exts, Funs) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> Funs;
        false ->
            D = al_car(Exts),
            Anm = xa_ffi_ext_alien_name(D),
            Ar = xa_ffi_list_len(xa_ffi_ext_params(D)),
            xa_o2_pre_seed_ffi_externs(al_cdr(Exts), xa_sb_put(Anm, [nil, Ar], Funs))
    end.

%% Entry point running `-O1`-equivalent compile-time validation reusing precomputed `mres-tbl`.
xa_o2_precheck_mod_with(Mod, MresTbl) ->
    Gord = xa_cmod_xcmglobord(Mod),
    case (not (Gord =:= nil orelse Gord =:= [])) of
        true -> error(("Pure error: mutable globals are not supported: " ++ al_cdr(al_car(Gord))));
        false ->
            Ffi = xa_cmod_ffi(Mod),
            Exts = case (is_list(Ffi) andalso Ffi =/= []) of
                true -> al_car(Ffi);
                false -> nil
            end,
            Funs = xa_o2_pre_seed_ffi_externs(Exts, xa_cmod_xcmfuns(Mod)),
            Globs = xa_cmod_xcmglobs(Mod),
            Cspec = xa_cmod_caps(Mod),
            _Ok1 = xa_o2_pre_check_defuns_with(xa_cmod_xcmfunord(Mod), Funs, Globs, Cspec, MresTbl),
            _Ok2 = xa_o2_pre_loop(xa_push_exprs_with(nil, nil, xa_cmod_xcmtops(Mod)), Funs, Globs, Cspec, true),
            Mod
    end.

%% Verifies a function has unique non-reserved parameter names and 1–4 `f64`-typed parameters for `$f64` ABI
%% eligibility.
xa_o2_f64abi_count_f64(Params, Ptypes, Seen, Nf64) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> ((Nf64 >= 1) andalso (Nf64 =< 4));
        false ->
            P = al_str(al_car(Params)),
            case ((P =:= "nil") orelse (P =:= "t") orelse (not al_null(xa_sb_has_p(P, Seen)))) of
                true -> nil;
                false ->
                    Pt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                        true -> 0;
                        false -> al_car(Ptypes)
                    end,
                    Rpt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                        true -> nil;
                        false -> al_cdr(Ptypes)
                    end,
                    case (Pt =:= "f64") of
                        true ->
                            case (Nf64 >= 4) of
                                true -> nil;
                                false -> xa_o2_f64abi_count_f64(al_cdr(Params), Rpt, xa_avl_put(P, true, Seen), (Nf64 + 1))
                            end;
                        false -> xa_o2_f64abi_count_f64(al_cdr(Params), Rpt, xa_avl_put(P, true, Seen), Nf64)
                    end
            end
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

