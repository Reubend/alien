% [Alien pure view (erlang) | 164 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_l_special_c0_p/1, xa_air_l_wide_call_form/2, xa_air_l_eval_call/6, xa_air_l_eval_call_literal/10, xa_air_l_eval_call_control/10, xa_air_l_eval_call_region/9, xa_air_l_eval_call_planned/10, xa_air_l_send_move_kind/3, xa_air_l_fbip_var_p/4, xa_air_l_nth_or_nil/2, xa_air_l_st_set_fbip_at/3, xa_air_l_uniq_key/2, xa_air_l_uniq_pend/3, xa_air_l_uniq_bind/3, xa_air_l_refine_own_copy/4, xa_air_l_uniq_sym_base/3, xa_air_l_uniq_fresh_base/2, xa_air_l_ro_upd_idx/2, xa_air_l_ro_upd_base/1, xa_air_l_uniq_upd_idx/2, xa_air_l_uniq_expr_base/3, xa_air_l_apply_vec_p/4, xa_air_l_uniq_call_base/2, xa_air_l_st_inherit_uret/2, xa_air_l_fbip_upd_lbl/4, xa_air_l_fbip_bind_map/3, xa_air_l_cmod_fbip_pnames_loop/5, xa_air_l_ap_sym/2, xa_air_l_ap_names/4, xa_air_l_ap_binds/3, xa_air_l_ap_tail_expr/2, xa_air_l_ap_elems/4, xa_air_l_ap_pairs/4, xa_air_l_ap_clause/4, xa_air_l_ap_clauses/6, xa_air_l_apply_dispatch/3, xa_air_l_apply_spread_p/3, xa_air_l_apply_spread_args/2, xa_air_l_fnsigs_retmap_keys/3, xa_air_l_fnsigs_to_retmap/1, xa_air_l_builtin_sym_p/1, xa_air_l_eval/6, xa_air_l_cont_term_pass_p/1, xa_air_l_emit_plain_vec_p/5, xa_air_l_emit_raw_struct_p/8, xa_air_l_cont/3, xa_air_l_params_add_nil_facts/2, xa_air_l_reg_params_vt/5, xa_air_l_reg_dsts_vt/8, xa_air_l_reg_insts_vt/7, xa_air_l_build_blks_loop/9, xa_air_l_seed_param_env/3, xa_air_l_has_nonnil_p/1, xa_air_l_emit_param_guards_loop/4, xa_air_l_bind_body_params_loop/4, xa_air_l_params_have_facts_p/1, xa_air_l_copy_param_facts/3, xa_air_l_rcc_param_specs/3, xa_air_l_rcc_bp_specs/3, xa_air_l_rcc_box_names/4, xa_air_l_rcc_emit_boxes/4, xa_air_l_rcc_conv_args/4, xa_air_l_rcc_cur_rty/1, xa_air_l_lower_def/2, xa_air_l_def_fn_attrs/2, xa_air_l_lower_defs_loop/3, xa_air_l_s1_err_p/1, xa_air_l_s1_push_binds/2, xa_air_l_s1_pure_p/1, xa_air_l_s1_mentions_p/2, xa_air_l_s1_peel/2, xa_air_l_s1_wrap/2, xa_air_l_s1_mask/3, xa_air_l_s1_pick/3, xa_air_l_s1_names/2, xa_air_l_s1_col/3, xa_air_l_s1_plan/7, xa_air_l_s1_env_vals/3, xa_air_l_s1_specs/4, xa_air_l_s1_km_copy/3, xa_air_l_s1_own_copy/4, xa_air_l_s1_rebind/3, xa_air_l_s1_open/6, xa_air_l_s1_pick_set/3, xa_air_l_s1_verbatim_p/3, xa_air_l_s1_self_jump/4, xa_air_l_s1_mark_hdr/2, xa_air_l_s1_mark_loop/3, xa_air_l_op_local_eff/8, xa_air_l_scan_insts_eff/8, xa_air_l_scan_blks_eff/8, xa_air_l_term_succs/3, xa_air_l_catch_succs/5, xa_air_l_blk_succs/2, xa_air_l_has_back_edge_dfs/5, xa_air_l_has_back_edge_fast_p/2, xa_air_l_fn_local_info/3, xa_air_l_build_fn_map/2, xa_air_l_collect_local_infos/4, xa_air_l_build_leff_adj/3, xa_air_l_has_str_p/2, xa_air_l_tarjan_pop_scc/4, xa_air_l_scc_callees_eff/3, xa_air_l_scc_compute_eff/5, xa_air_l_scc_store_eff/3, xa_air_l_tarjan_dfs/9, xa_air_l_tarjan_outer/9, xa_air_l_apply_effs/3, xa_air_l_fix_effects_opts/2, xa_air_l_fix_effects/1, xa_air_l_ext_marshal_one/3, xa_air_l_lower_ffi_cb/5, xa_air_l_seed_cb_tbl/3, xa_air_l_cb_data_tbl/1, xa_air_l_ext_marshal_args/5, xa_air_l_ext_emit_call/4, xa_air_l_ext_emit_cleanups/2, xa_air_l_ext_unmarshal_ret/3, xa_air_l_has_extern_c_sigs_loop/2, xa_air_l_has_extern_c_sigs_p/1, xa_air_l_cmod_add_externs/2, xa_air_lower_mod_forms_ext/5, xa_air_l_lower_mod_forms_opts/4]).

%% True when leading byte `c0` can begin a special form dispatched by `xa-air-l-eval-call`.
xa_air_l_special_c0_p(C0) ->
    ((C0 =:= 45) orelse
        ((C0 >= 95) andalso
            (C0 =< 119) andalso
            (((26174493 bsr (al_wrap((C0 - 95)) band 63)) band 1) =:= 1))).

%% Rewrite a closure call with more than 1030 arguments (past the register + 1024-qword call ABI) into
%% `(apply f (list a...))`, spelled with the shadow-proof `__xa_b_` builtin aliases.
xa_air_l_wide_call_form(Fexpr, Args) ->
    [al_sym("__xa_b_apply"), Fexpr, al_cons(al_sym("__xa_b_list"), Args)].

%% Lower list expressions, sending special forms and ordinary calls through separate dispatchers.
xa_air_l_eval_call(Expr, Env, InTail, WantMv, Kstk, St) ->
    Hd = al_car(Expr),
    Args = al_cdr(Expr),
    Argc = xa_air_l_cw_plen(Args, 0),
    case (Argc < 0) of
        true -> xa_air_l_cont([err, "air-lower: improper list in call"], Kstk, St);
        false -> case (not is_atom(Hd)) of
            true -> case (Argc > 1030) of
                true -> xa_air_l_eval(xa_air_l_wide_call_form(Hd, Args), Env, InTail, WantMv, Kstk, St);
                false -> xa_air_l_eval_args(al_cons(Hd, Args), Env, 'call-clo', [InTail, WantMv], Kstk, St)
            end;
            false -> FnSigs = xa_air_l_st_fnsigs(St),
            xa_air_l_eval_call_control(Expr, Hd, Argc, Args, Env, FnSigs, InTail, WantMv, Kstk, St)
        end
    end.

%% Lower literals, lambdas and internal forms before falling through to region/planned calls.
%% Preserves the original `expr` cons identity for `__xa_vec_lit` data-label deduplication.
xa_air_l_eval_call_literal(Expr, Hd, Argc, Args, Env, FnSigs, InTail, WantMv, Kstk, St) ->
    case (Hd =:= quote) of
        true -> case (not (Argc =:= 1)) of
            true -> xa_air_l_cont([err, "air-lower: quote expects 1 arg"], Kstk, St);
            false ->
                Qr = xa_air_l_quote_eval(al_car(Args), St),
                xa_air_l_return([ok, al_car(Qr)], InTail, WantMv, Kstk, al_cdr(Qr))
        end;
        false -> case ((Hd =:= '__xa_vec_lit') andalso
            al_truthy(begin
                Hn = "__xa_vec_lit",
                (Hn =:= "__xa_vec_lit")
            end)) of
            true -> R = xa_air_l_emit_vec_data_src(Expr, xa_air_list_to_vec(Args), St),
            xa_air_l_return([ok, al_car(R)], InTail, WantMv, Kstk, al_cdr(R));
            false -> case (Hd =:= '__xa_ffi_cb') of
                true -> xa_air_l_lower_ffi_cb(Expr, InTail, WantMv, Kstk, St);
                false -> case (Hd =:= '__xa_uniq') of
                    true -> case (Argc < 2) of
                        true -> xa_air_l_cont([err, "air-lower: malformed __xa_uniq"], Kstk, St);
                        false -> case (al_truthy(InTail) orelse
                            (not (WantMv =:= 1)) orelse
                            (not is_list(al_car(Args))) orelse
                            al_truthy(xa_cc_borrow_read_p(al_nth(1, Args)))) of
                            true -> xa_air_l_eval(al_nth(1, Args), Env, InTail, WantMv, Kstk, St);
                            false -> xa_air_l_eval(al_nth(1, Args), Env, nil, 1, al_cons(['uniq-mark', al_car(Args)], Kstk), St)
                        end
                    end;
                    false -> case (Hd =:= lambda) of
                        true -> case (Argc < 2) of
                            true -> xa_air_l_cont([err, "air-lower: lambda requires params and body"], Kstk, St);
                            false ->
                                Lr = xa_air_l_lower_lambda(al_car(Args), al_cdr(Args), Env, St),
                                case al_truthy(xa_air_err_p(al_car(Lr))) of
                                    true -> xa_air_l_cont([err, al_cdr(al_car(Lr))], Kstk, al_cdr(Lr));
                                    false -> xa_air_l_return([ok, al_cdr(al_car(Lr))], InTail, WantMv, Kstk, al_cdr(Lr))
                                end
                        end;
                        false -> case (Hd =:= '__xa_while') of
                            true -> case (Argc < 1) of
                                true -> xa_air_l_cont([err, "air-lower: __xa_while requires condition"], Kstk, St);
                                false ->
                                    Brh = xa_air_l_fresh_blk("wh_", St),
                                    HdrB = al_car(Brh),
                                    Brb = xa_air_l_fresh_blk("wb_", al_cdr(Brh)),
                                    BodyB = al_car(Brb),
                                    Brx = xa_air_l_fresh_blk("wx_", al_cdr(Brb)),
                                    ExitB = al_car(Brx),
                                    St1 = al_cdr(Brx),
                                    _Th1 = St1,
                                    _Th2 = xa_air_l_close_blk(xa_air_l_jump_term(HdrB, nil, St1), _Th1),
                                    _Th3 = xa_air_l_open_blk_mut(HdrB, nil, ["loop-header"], _Th2),
                                    xa_air_l_eval_cond(
                                        al_car(Args),
                                        Env,
                                        BodyB,
                                        ExitB,
                                        true,
                                        true,
                                        al_cons(['while-after-cond', BodyB, ExitB, al_cdr(Args), Env, InTail, WantMv, HdrB], Kstk),
                                        _Th3
                                    )
                            end;
                            false -> case (Hd =:= '__xa_setq') of
                                true -> case (not ((Argc =:= 2) andalso is_atom(al_car(Args)))) of
                                    true -> xa_air_l_cont([err, "air-lower: __xa_setq requires var and expr"], Kstk, St);
                                    false ->
                                        Nm = al_str(al_car(Args)),
                                        Vh = xa_sb_get_val(Nm, Env),
                                        case (not ((is_list(Vh) andalso Vh =/= []) andalso (al_car(Vh) =:= mut))) of
                                            true -> xa_air_l_cont([err, ("air-lower: __xa_setq on non-mutable or unbound var " ++ Nm)], Kstk, St);
                                            false ->
                                                xa_air_l_eval(
                                                    al_nth(1, Args),
                                                    Env,
                                                    nil,
                                                    1,
                                                    al_cons(['setq-val', al_nth(1, Vh), InTail, WantMv], Kstk),
                                                    St
                                                )
                                        end
                                end;
                                false -> case (Hd =:= '__xa_raw_f64_struct') of
                                    true -> case (Argc < 1) of
                                        true -> xa_air_l_cont([err, "air-lower: __xa_raw_f64_struct expects tag"], Kstk, St);
                                        false -> xa_air_l_eval_args(al_cdr(Args), Env, 'raw-f64-struct', [al_car(Args), InTail, WantMv], Kstk, St)
                                    end;
                                    false -> case (Hd =:= '__xa_raw_i64_struct') of
                                        true -> case (Argc < 1) of
                                            true -> xa_air_l_cont([err, "air-lower: __xa_raw_i64_struct expects tag"], Kstk, St);
                                            false -> xa_air_l_eval_args(al_cdr(Args), Env, 'raw-i64-struct', [al_car(Args), InTail, WantMv], Kstk, St)
                                        end;
                                        false -> case (Hd =:= '__xa_raw_f64_ref') of
                                            true -> case (not (Argc =:= 2)) of
                                                true -> xa_air_l_cont([err, "air-lower: __xa_raw_f64_ref expects 2 args"], Kstk, St);
                                                false ->
                                                    IdxE = al_nth(1, Args),
                                                    Ci = case (is_number(IdxE) andalso (IdxE >= 1) andalso (IdxE =< 6)) of
                                                        true -> IdxE;
                                                        false -> nil
                                                    end,
                                                    Knf = case (Ci =:= nil orelse Ci =:= []) of
                                                        true -> nil;
                                                        false -> xa_air_l_known_raw_struct_nf(120, al_car(Args), Env, St)
                                                    end,
                                                    EvalList = case (Ci =:= nil orelse Ci =:= []) of
                                                        true -> Args;
                                                        false -> [al_car(Args)]
                                                    end,
                                                    xa_air_l_eval_args(
                                                        EvalList,
                                                        Env,
                                                        'raw-f64-ref',
                                                        [Ci, InTail, WantMv, (is_number(Knf) andalso (Ci =< Knf))],
                                                        Kstk,
                                                        St
                                                    )
                                            end;
                                            false -> case (Hd =:= '__xa_raw_i64_ref') of
                                                true -> case (not (Argc =:= 2)) of
                                                    true -> xa_air_l_cont([err, "air-lower: __xa_raw_i64_ref expects 2 args"], Kstk, St);
                                                    false ->
                                                        IdxE_1 = al_nth(1, Args),
                                                        Ci_1 = case (is_number(IdxE_1) andalso (IdxE_1 >= 1) andalso (IdxE_1 =< 6)) of
                                                            true -> IdxE_1;
                                                            false -> nil
                                                        end,
                                                        Knf_1 = case (Ci_1 =:= nil orelse Ci_1 =:= []) of
                                                            true -> nil;
                                                            false -> xa_air_l_known_raw_struct_nf(152, al_car(Args), Env, St)
                                                        end,
                                                        EvalList_1 = case (Ci_1 =:= nil orelse Ci_1 =:= []) of
                                                            true -> Args;
                                                            false -> [al_car(Args)]
                                                        end,
                                                        xa_air_l_eval_args(
                                                            EvalList_1,
                                                            Env,
                                                            'raw-i64-ref',
                                                            [Ci_1, InTail, WantMv, (is_number(Knf_1) andalso (Ci_1 =< Knf_1))],
                                                            Kstk,
                                                            St
                                                        )
                                                end;
                                                false -> case ((Hd =:= '__xa_self_hdr') andalso (Argc =:= 1)) of
                                                    true -> xa_air_l_s1_open(al_car(Args), Env, InTail, WantMv, Kstk, St);
                                                    false -> case (Hd =:= '__xa_lam_ret') of
                                                        true -> Nr = xa_air_l_emit_nil(St),
                                                        xa_air_l_return([ok, al_car(Nr)], InTail, WantMv, Kstk, al_cdr(Nr));
                                                        false -> case (Hd =:= '__xa_plain_vec_p') of
                                                            true -> case (not (Argc =:= 1)) of
                                                                true -> xa_air_l_cont([err, "air-lower: __xa_plain_vec_p expects 1 arg"], Kstk, St);
                                                                false -> xa_air_l_eval(al_nth(0, Args), Env, nil, 1, al_cons(['plain-vec-p', InTail, WantMv], Kstk), St)
                                                            end;
                                                            false -> case ((Hd =:= '__xa_raw_f64_struct_p') orelse (Hd =:= '__xa_raw_i64_struct_p')) of
                                                                true -> Sub = case (Hd =:= '__xa_raw_f64_struct_p') of
                                                                    true -> 120;
                                                                    false -> 152
                                                                end,
                                                                Hn_1 = al_str(Hd),
                                                                case (not (Argc =:= 3)) of
                                                                    true -> xa_air_l_cont([err, ("air-lower: " ++ (Hn_1 ++ " expects 3 args"))], Kstk, St);
                                                                    false ->
                                                                        Nf = al_nth(1, Args),
                                                                        TagSym = xa_air_l_unwrap_tag_sym(al_nth(2, Args)),
                                                                        case ((not is_number(Nf)) orelse
                                                                            is_float(Nf) orelse
                                                                            (Nf < 0) orelse
                                                                            (not al_truthy(xa_air_l_fixnum_fits((Nf + 1))))) of
                                                                            true -> xa_air_l_cont([err, ("air-lower: " ++ (Hn_1 ++ " expects valid field count"))], Kstk, St);
                                                                            false -> case (not is_atom(TagSym)) of
                                                                                true -> xa_air_l_cont([err, ("air-lower: " ++ (Hn_1 ++ " expects quoted symbol tag"))], Kstk, St);
                                                                                false -> xa_air_l_eval(
                                                                                    al_nth(0, Args),
                                                                                    Env,
                                                                                    nil,
                                                                                    1,
                                                                                    al_cons(['raw-struct-p', Sub, Nf, TagSym, InTail, WantMv], Kstk),
                                                                                    St
                                                                                )
                                                                            end
                                                                        end
                                                                end;
                                                                false -> xa_air_l_eval_call_region(Hd, Argc, Args, Env, FnSigs, InTail, WantMv, Kstk, St)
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

%% Lower lexical bindings, branches, sequencing and multiple-value forms via pointer-`eq` symbol dispatch.
xa_air_l_eval_call_control(Expr, Hd, Argc, Args, Env, FnSigs, InTail, WantMv, Kstk, St) ->
    case (Hd =:= 'if') of
        true -> case ((Argc < 2) orelse (Argc > 3)) of
            true -> xa_air_l_cont([err, "air-lower: if expects 2 or 3 arguments"], Kstk, St);
            false ->
                Tst = al_nth(0, Args),
                Thn = al_nth(1, Args),
                Els = case (Argc =:= 3) of
                    true -> al_nth(2, Args);
                    false -> nil
                end,
                Brt = xa_air_l_fresh_blk("thn_", St),
                ThnB = al_car(Brt),
                Bre = xa_air_l_fresh_blk("els_", al_cdr(Brt)),
                ElsB = al_car(Bre),
                St1 = xa_air_opt_kb_sp_guard(Tst, Env, ThnB, al_cdr(Bre)),
                Vg = xa_vlin_sv_if_guard(Tst, Env, FnSigs, St1),
                xa_air_l_eval_cond(
                    Tst,
                    Env,
                    ThnB,
                    ElsB,
                    true,
                    true,
                    al_cons(['if-after-test', ThnB, ElsB, Thn, Els, Env, InTail, WantMv, Vg], Kstk),
                    St1
                )
        end;
        false -> case (Hd =:= 'let') of
            true -> case (Argc < 1) of
                true -> xa_air_l_cont([err, "air-lower: let requires bindings"], Kstk, St);
                false -> case (not al_truthy(xa_air_proper_list_p(al_car(Args)))) of
                    true -> xa_air_l_cont([err, "air-lower: let bindings must be proper list"], Kstk, St);
                    false -> Cr = xa_air_l_check_let_binds(al_car(Args), #{}),
                    case al_truthy(xa_air_err_p(Cr)) of
                        true -> xa_air_l_cont([err, al_cdr(Cr)], Kstk, St);
                        false -> case al_null(al_car(Args)) of
                            true -> xa_air_l_eval_seq(al_cdr(Args), Env, InTail, WantMv, Kstk, St);
                            false -> B0 = xa_air_l_let_bind_name(al_car(al_car(Args))),
                            xa_air_l_eval(
                                al_nth(1, B0),
                                Env,
                                nil,
                                1,
                                al_cons(['let-rhs', al_car(B0), al_cdr(al_car(Args)), nil, al_cdr(Args), Env, InTail, WantMv], Kstk),
                                St
                            )
                        end
                    end
                end
            end;
            false -> case (Hd =:= 'let*') of
                true -> case (Argc < 1) of
                    true -> xa_air_l_cont([err, "air-lower: let* requires bindings"], Kstk, St);
                    false -> case (not al_truthy(xa_air_proper_list_p(al_car(Args)))) of
                        true -> xa_air_l_cont([err, "air-lower: let* bindings must be proper list"], Kstk, St);
                        false -> case al_null(al_car(Args)) of
                            true -> xa_air_l_eval_seq(al_cdr(Args), Env, InTail, WantMv, Kstk, St);
                            false -> B0_1 = xa_air_l_let_bind_name(al_car(al_car(Args))),
                            case (B0_1 =:= nil orelse B0_1 =:= []) of
                                true -> xa_air_l_cont([err, "air-lower: malformed let* binding"], Kstk, St);
                                false ->
                                    K1 = case al_null(xa_air_l_st_setqnames(St)) of
                                        true -> Kstk;
                                        false -> al_cons(['restore-mkeys', xa_air_l_st_mutkeys(St)], Kstk)
                                    end,
                                    xa_air_l_eval(
                                        al_nth(1, B0_1),
                                        Env,
                                        nil,
                                        1,
                                        al_cons(['letstar-rhs', al_car(B0_1), al_cdr(al_car(Args)), al_cdr(Args), Env, InTail, WantMv], K1),
                                        St
                                    )
                            end
                        end
                    end
                end;
                false -> case (Hd =:= 'cond') of
                    true -> case (Args =:= nil orelse Args =:= []) of
                        true ->
                            Nr = xa_air_l_emit_nil(St),
                            xa_air_l_return([ok, al_car(Nr)], InTail, WantMv, Kstk, al_cdr(Nr));
                        false ->
                            Brj = xa_air_l_fresh_blk("cdj_", St),
                            Jblk = al_car(Brj),
                            St1_1 = al_cdr(Brj),
                            xa_air_l_step_cond_clause(Args, Env, InTail, WantMv, Jblk, 0, Kstk, St1_1)
                    end;
                    false -> case (Hd =:= 'and') of
                        true -> case (Args =:= nil orelse Args =:= []) of
                            true -> Tr = xa_air_l_emit_t(St),
                            xa_air_l_return([ok, al_car(Tr)], InTail, WantMv, Kstk, al_cdr(Tr));
                            false -> case al_null(al_cdr(Args)) of
                                true -> xa_air_l_eval(al_car(Args), Env, InTail, WantMv, Kstk, St);
                                false -> Brj_1 = xa_air_l_fresh_blk("anj_", St),
                                Jblk_1 = al_car(Brj_1),
                                St1_2 = al_cdr(Brj_1),
                                xa_air_l_eval(
                                    al_car(Args),
                                    Env,
                                    nil,
                                    1,
                                    al_cons(['and-next', al_cdr(Args), Env, InTail, WantMv, Jblk_1, 0], Kstk),
                                    St1_2
                                )
                            end
                        end;
                        false -> case (Hd =:= 'or') of
                            true -> case (Args =:= nil orelse Args =:= []) of
                                true -> Nr_1 = xa_air_l_emit_nil(St),
                                xa_air_l_return([ok, al_car(Nr_1)], InTail, WantMv, Kstk, al_cdr(Nr_1));
                                false -> case al_null(al_cdr(Args)) of
                                    true -> xa_air_l_eval(al_car(Args), Env, InTail, WantMv, Kstk, St);
                                    false -> Brj_2 = xa_air_l_fresh_blk("orj_", St),
                                    Jblk_2 = al_car(Brj_2),
                                    St1_3 = al_cdr(Brj_2),
                                    xa_air_l_eval(
                                        al_car(Args),
                                        Env,
                                        nil,
                                        1,
                                        al_cons(['or-next', al_cdr(Args), Env, InTail, WantMv, Jblk_2, 0], Kstk),
                                        St1_3
                                    )
                                end
                            end;
                            false -> case (Hd =:= progn) of
                                true -> xa_air_l_eval_seq(Args, Env, InTail, WantMv, Kstk, St);
                                false -> case (Hd =:= 'case') of
                                    true -> case (Argc < 1) of
                                        true -> xa_air_l_cont([err, "air-lower: case expects subject"], Kstk, St);
                                        false ->
                                            xa_air_l_eval(
                                                al_car(Args),
                                                Env,
                                                nil,
                                                1,
                                                al_cons(['case-subj', al_cdr(Args), Env, InTail, WantMv], Kstk),
                                                St
                                            )
                                    end;
                                    false -> case (Hd =:= '->>') of
                                        true -> case (Argc < 1) of
                                            true -> xa_air_l_cont([err, "air-lower: ->> requires at least 1 argument"], Kstk, St);
                                            false ->
                                                Vr = xa_air_l_validate_thread_steps(al_cdr(Args)),
                                                case al_truthy(xa_air_err_p(Vr)) of
                                                    true -> xa_air_l_cont([err, al_cdr(Vr)], Kstk, St);
                                                    false -> case al_null(al_cdr(Args)) of
                                                        true -> xa_air_l_eval(al_car(Args), Env, InTail, WantMv, Kstk, St);
                                                        false -> xa_air_l_eval(
                                                            al_car(Args),
                                                            Env,
                                                            nil,
                                                            1,
                                                            al_cons(['thread-step', al_cdr(Args), Env, InTail, WantMv], Kstk),
                                                            St
                                                        )
                                                    end
                                                end
                                        end;
                                        false -> case (Hd =:= values) of
                                            true -> case (Argc > 8) of
                                                true -> xa_air_l_cont([err, "values: more than 8 return values not supported"], Kstk, St);
                                                false -> xa_air_l_eval_args(Args, Env, values, [InTail, WantMv], Kstk, St)
                                            end;
                                            false -> case ((Hd =:= 'mv-let') orelse (Hd =:= bind)) of
                                                true -> case ((Argc < 2) orelse (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                                    true -> xa_air_l_cont([err, "air-lower: mv-let requires var list and producer"], Kstk, St);
                                                    false ->
                                                        Vars = al_car(Args),
                                                        Vr_1 = xa_air_l_check_mv_vars(Vars, #{}),
                                                        case al_truthy(xa_air_err_p(Vr_1)) of
                                                            true -> xa_air_l_cont([err, al_cdr(Vr_1)], Kstk, St);
                                                            false ->
                                                                Nv = xa_list_len(Vars),
                                                                Prod = al_nth(1, Args),
                                                                Body = al_cdr(al_cdr(Args)),
                                                                xa_air_l_eval(
                                                                    Prod,
                                                                    Env,
                                                                    nil,
                                                                    case (Nv > 8) of
                                                                        true -> 8;
                                                                        false -> case (Nv > 0) of
                                                                            true -> Nv;
                                                                            false -> 1
                                                                        end
                                                                    end,
                                                                    al_cons(['mvlet-prod', Vars, Nv, Body, Env, InTail, WantMv], Kstk),
                                                                    St
                                                                )
                                                        end
                                                end;
                                                false -> xa_air_l_eval_call_literal(Expr, Hd, Argc, Args, Env, FnSigs, InTail, WantMv, Kstk, St)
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

%% Lower regions and nonlocal returns, preserving ordinary call precedence when no special form matches.
xa_air_l_eval_call_region(Hd, Argc, Args, Env, FnSigs, InTail, WantMv, Kstk, St) ->
    case (Hd =:= 'with-arena') of
        true -> case (Args =:= nil orelse Args =:= []) of
            true ->
                Nr = xa_air_l_emit_nil(St),
                xa_air_l_return([ok, al_car(Nr)], InTail, WantMv, Kstk, al_cdr(Nr));
            false ->
                OldAd = xa_air_l_st_adepth(St),
                St1 = xa_air_l_emit_0("h.arena.enter", nil, St),
                St2 = xa_air_l_st_set_adepth(St1, al_wrap((OldAd + 1))),
                Bmv = case al_truthy(InTail) of
                    true -> xa_air_l_retcnt_capacity(xa_air_l_st_retcnt(St2));
                    false -> WantMv
                end,
                xa_air_l_eval_seq(Args, Env, nil, Bmv, al_cons(['arena-end', OldAd, InTail, WantMv], Kstk), St2)
        end;
        false -> case (Hd =:= 'catch-return') of
            true -> case (Args =:= nil orelse Args =:= []) of
                true ->
                    Nr_1 = xa_air_l_emit_nil(St),
                    xa_air_l_return([ok, al_car(Nr_1)], InTail, WantMv, Kstk, al_cdr(Nr_1));
                false ->
                    Bmv_1 = case al_truthy(InTail) of
                        true -> xa_air_l_retcnt_capacity(xa_air_l_st_retcnt(St));
                        false -> WantMv
                    end,
                    case (Bmv_1 > 8) of
                        true -> xa_air_l_cont([err, "air-lower: catch-return exceeds max 8 values"], Kstk, St);
                        false ->
                            Brh = xa_air_l_fresh_blk("ch_", St),
                            Hblk = al_car(Brh),
                            Brj = xa_air_l_fresh_blk("cj_", al_cdr(Brh)),
                            Jblk = al_car(Brj),
                            St1_1 = al_cdr(Brj),
                            OldCs = xa_air_l_st_cstack(St1_1),
                            CurAd = xa_air_l_st_adepth(St1_1),
                            CatchMkeys = xa_air_l_st_mutkeys(St1_1),
                            PreMvals = xa_air_l_st_mutvals(St1_1),
                            St2_1 = xa_air_l_emit_0("h.catch.enter", [['blk-ref', Hblk, nil]], St1_1),
                            Handler = case (Bmv_1 > 1) of
                                true -> Hblk;
                                false -> nil
                            end,
                            St3 = xa_air_l_st_set_cstack(St2_1, al_cons([Jblk, CurAd, Bmv_1, CatchMkeys, Handler], OldCs)),
                            xa_air_l_eval_seq(
                                Args,
                                Env,
                                nil,
                                Bmv_1,
                                al_cons(['catch-end', Hblk, Jblk, Bmv_1, OldCs, InTail, WantMv, CatchMkeys, PreMvals], Kstk),
                                St3
                            )
                    end
            end;
            false -> case (Hd =:= 'return-val') of
                true -> Cs = xa_air_l_st_cstack(St),
                case (Argc > 1) of
                    true -> xa_air_l_cont([err, "air-lower: return-val expects at most 1 arg"], Kstk, St);
                    false -> case (Args =:= nil orelse Args =:= []) of
                        true -> Nr_2 = xa_air_l_emit_nil(St),
                        xa_air_l_cont([ok, al_car(Nr_2)], al_cons(['ret-val-done'], Kstk), al_cdr(Nr_2));
                        false -> case (not (Cs =:= nil orelse Cs =:= [])) of
                            true -> Cmv = al_nth(2, al_car(Cs)),
                            xa_air_l_eval(al_car(Args), Env, nil, Cmv, al_cons(['ret-val-done'], Kstk), St);
                            false -> Rmv = xa_air_l_retcnt_capacity(xa_air_l_infer_expr_retcnt(al_car(Args), Env, al_cons(FnSigs, true))),
                            case (Rmv > 8) of
                                true -> xa_air_l_cont([err, "air-lower: return-val exceeds max 8 return values"], Kstk, St);
                                false -> xa_air_l_eval(al_car(Args), Env, nil, Rmv, al_cons(['ret-val-done'], Kstk), St)
                            end
                        end
                    end
                end;
                false -> xa_air_l_eval_call_planned(Hd, al_str(Hd), Argc, Args, Env, FnSigs, InTail, WantMv, Kstk, St)
            end
        end
    end.

%% Plan and lower a non-special-form symbol-headed call (direct function, builtin, FBIP, or closure).
xa_air_l_eval_call_planned(Hd, Hn, Argc, Args, Env, FnSigs, InTail, WantMv, Kstk, St) ->
    case ((Argc > 1030) andalso
        (not al_truthy(xa_bi_alias_p(Hn))) andalso
        al_truthy(xa_sb_has_p(Hn, Env))) of
        true -> xa_air_l_eval(xa_air_l_wide_call_form(Hd, Args), Env, InTail, WantMv, Kstk, St);
        false -> case ((Argc > 1031) andalso
            ((Hn =:= "__xa_b_funcall") orelse
                ((Hn =:= "funcall") andalso
                    al_null(xa_sb_has_p(Hn, Env)) andalso
                    al_null(xa_sb_has_p(Hn, FnSigs))))) of
            true -> xa_air_l_eval(xa_air_l_wide_call_form(al_car(Args), al_cdr(Args)), Env, InTail, WantMv, Kstk, St);
            false -> Pr = xa_air_l_plan_call_opts(Hn, Argc, Args, Env, FnSigs, InTail, WantMv, xa_air_l_pure_clo_ok_p(St)),
            case al_truthy(xa_air_err_p(Pr)) of
                true -> xa_air_l_cont([err, al_cdr(Pr)], Kstk, St);
                false ->
                    Plan = al_cdr(Pr),
                    Tag = al_nth(0, Plan),
                    Data = al_nth(1, Plan),
                    case (Tag =:= 'call-clo-sym') of
                        true -> xa_air_l_eval_args(al_cons(Hd, Args), Env, 'call-clo', Data, Kstk, St);
                        false -> case ((Tag =:= 'prim-call-rt') andalso
                            (al_nth(0, Data) =:= "rt_b_funcall") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            is_atom(al_car(Args)) andalso
                            (not al_null(al_car(Args))) andalso
                            (not (al_car(Args) =:= true)) andalso
                            al_truthy(begin
                                Fnm = al_str(al_car(Args)),
                                Sig = case (al_truthy(xa_bi_alias_p(Fnm)) orelse al_truthy(xa_sb_has_p(Fnm, Env))) of
                                    true -> nil;
                                    false -> xa_sb_get_val(Fnm, FnSigs)
                                end,
                                ((not (Sig =:= nil orelse Sig =:= [])) andalso (xa_list_len(al_cdr(Args)) =:= al_nth(0, Sig)))
                            end)) of
                            true -> Fnm_1 = al_str(al_car(Args)),
                            Sig_1 = xa_sb_get_val(Fnm_1, FnSigs),
                            xa_air_l_eval_args(
                                al_cdr(Args),
                                Env,
                                'call-fn',
                                [Fnm_1, al_nth(1, Sig_1), al_nth(2, Sig_1), InTail, WantMv, al_nth(3, Sig_1), al_nth(4, Sig_1)],
                                Kstk,
                                St
                            );
                            false -> case ((Tag =:= 'prim-call-rt') andalso
                                (al_nth(0, Data) =:= "rt_b_apply") andalso
                                al_truthy(InTail) andalso
                                al_truthy(xa_air_l_apply_spread_p(Args, Env, FnSigs))) of
                                true -> xa_air_l_eval(
                                    al_cons(al_sym("__xa_b_funcall"), xa_air_l_apply_spread_args(Args, nil)),
                                    Env,
                                    InTail,
                                    WantMv,
                                    Kstk,
                                    St
                                );
                                false -> case ((Tag =:= 'prim-call-rt') andalso
                                    (al_nth(0, Data) =:= "rt_b_apply") andalso
                                    (Argc =:= 2) andalso
                                    al_truthy(xa_air_l_apply_vec_p("apply", Args, Env, St))) of
                                    true -> xa_air_l_eval_args(
                                        al_cdr(Args),
                                        Env,
                                        'prim-call-rt',
                                        ["rt_b_list_to_vec", nil, InTail, WantMv],
                                        Kstk,
                                        St
                                    );
                                    false -> case ((Tag =:= 'prim-call-rt') andalso
                                        (Hn =:= "apply") andalso
                                        al_truthy(InTail) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        al_truthy(xa_air_proper_list_p(Args)) andalso
                                        (xa_list_len(Args) =< 7) andalso
                                        (xa_air_l_st_adepth(St) =:= 0) andalso
                                        al_null(xa_air_l_st_cstack(St)) andalso
                                        (al_truthy(xa_air_l_pure_clo_ok_p(St)) orelse
                                            (not al_null(al_nth(1, Data))) orelse
                                            al_truthy(xa_air_l_direct_callee_sym_p(al_car(Args), Env, FnSigs))) andalso
                                        al_truthy(begin
                                            Tg = xa_air_l_tail_retguard_kind(St),
                                            ((Tg =:= nil orelse Tg =:= []) orelse is_list(Tg))
                                        end)) of
                                        true -> xa_air_l_eval(xa_air_l_apply_dispatch(Args, Env, FnSigs), Env, InTail, WantMv, Kstk, St);
                                        false -> case ((Tag =:= 'prim-call-rt') andalso
                                            (al_nth(0, Data) =:= "rt_b_f64") andalso
                                            (Argc =:= 1) andalso
                                            al_truthy(begin
                                                A0 = al_car(Args),
                                                case is_float(A0) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        case is_number(A0) of true -> xa_air_l_fixnum_fits(A0); false -> nil end
                                                end
                                            end)) of
                                            true -> A0_1 = al_car(Args),
                                            R = xa_air_l_emit_f64(
                                                case is_float(A0_1) of
                                                    true -> A0_1;
                                                    false -> al_f64(A0_1)
                                                end,
                                                St
                                            ),
                                            xa_air_l_return([ok, al_car(R)], InTail, WantMv, Kstk, al_cdr(R));
                                            false -> case ((Tag =:= 'prim-h') andalso
                                                ((al_nth(0, Data) =:= "h.fx.shl") orelse (al_nth(0, Data) =:= "h.fx.shr")) andalso
                                                (Argc =:= 2) andalso
                                                is_number(al_nth(1, Args)) andalso
                                                (not is_float(al_nth(1, Args))) andalso
                                                (not (al_nth(1, Args) =:= al_mod(al_nth(1, Args), 64)))) of
                                                true -> xa_air_l_eval_args([al_car(Args), al_mod(al_nth(1, Args), 64)], Env, Tag, Data, Kstk, St);
                                                false -> case ((Tag =:= 'prim-call-rt') andalso
                                                    (al_nth(0, Data) =:= "rt_b_reverse") andalso
                                                    (Argc =:= 1) andalso
                                                    al_truthy(xa_air_l_fbip_var_p(0, al_car(Args), Env, St))) of
                                                    true -> xa_air_l_eval_args(Args, Env, 'prim-call-rt', ["rt_fbip_reverse", nil, InTail, WantMv], Kstk, St);
                                                    false -> case ((Tag =:= 'prim-h') andalso
                                                        (al_nth(0, Data) =:= "h.map.put") andalso
                                                        (Argc =:= 3) andalso
                                                        al_truthy(xa_air_l_fbip_var_p(1, al_car(Args), Env, St))) of
                                                        true -> xa_air_l_eval_args(Args, Env, 'prim-call-rt', ["rt_fbip_map_put", nil, InTail, WantMv], Kstk, St);
                                                        false -> case ((Argc =:= 1) andalso
                                                            (((Tag =:= 'prim-h') andalso (al_nth(0, Data) =:= "h.vec.len")) orelse
                                                                ((Tag =:= 'prim-call-rt') andalso (al_nth(0, Data) =:= "rt_b_len"))) andalso
                                                            is_number(xa_air_l_known_raw_struct_nf(104, al_car(Args), Env, St))) of
                                                            true -> R_1 = xa_air_l_emit_int(xa_air_l_known_raw_struct_nf(104, al_car(Args), Env, St), St),
                                                            xa_air_l_return([ok, al_car(R_1)], InTail, WantMv, Kstk, al_cdr(R_1));
                                                            false -> case ((Argc =:= 2) andalso
                                                                (((Tag =:= 'prim-h') andalso (al_nth(0, Data) =:= "h.vec.ref")) orelse
                                                                    ((Tag =:= 'prim-call-rt') andalso (al_nth(0, Data) =:= "rt_b_at"))) andalso
                                                                is_number(al_nth(1, Args)) andalso
                                                                (not is_float(al_nth(1, Args))) andalso
                                                                al_truthy(begin
                                                                    Kn = xa_air_l_known_raw_struct_nf(104, al_car(Args), Env, St),
                                                                    Idx = al_nth(1, Args),
                                                                    IsAt = (Tag =:= 'prim-call-rt'),
                                                                    case is_number(Kn) of
                                                                        true ->
                                                                            case ((Idx >= 0) andalso (Idx < Kn)) of
                                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                _ ->
                                                                                    case al_truthy(IsAt) of true -> ((Idx < 0) andalso ((Kn + Idx) >= 0)); false -> nil end
                                                                            end;
                                                                        false -> nil
                                                                    end
                                                                end)) of
                                                                true -> Kn_1 = xa_air_l_known_raw_struct_nf(104, al_car(Args), Env, St),
                                                                Idx_1 = al_nth(1, Args),
                                                                Slot = case (Idx_1 < 0) of
                                                                    true -> al_wrap((Kn_1 + Idx_1));
                                                                    false -> Idx_1
                                                                end,
                                                                Vn = xa_sb_get_val(al_str(al_car(Args)), Env),
                                                                R_2 = xa_air_l_emit1(
                                                                    "tv",
                                                                    "val",
                                                                    "l.load",
                                                                    [['imm-type', "val"], [var, Vn], ['imm-i', al_wrap((11 + al_wrap((8 * Slot))))]],
                                                                    St
                                                                ),
                                                                xa_air_l_return([ok, al_car(R_2)], InTail, WantMv, Kstk, al_cdr(R_2));
                                                                false -> case (((Tag =:= 'prim-h') orelse (Tag =:= 'prim-call-rt')) andalso
                                                                    ((Argc =:= 3) orelse
                                                                        al_truthy(string_eq_at(xa_bi_name(Hn), 0, "strbuf-")) orelse
                                                                        (xa_air_l_ro_upd_idx(xa_bi_name(Hn), Argc) >= 0) orelse
                                                                        ((Argc =:= 4) andalso (xa_bi_name(Hn) =:= "u8-vec-fill")) orelse
                                                                        ((Argc =:= 5) andalso (xa_bi_name(Hn) =:= "u8-vec-copy-str-2d"))) andalso
                                                                    (not al_null(xa_air_l_fbip_upd_lbl(Hn, Args, Env, St)))) of
                                                                    true -> xa_air_l_eval_args(
                                                                        Args,
                                                                        Env,
                                                                        'prim-call-rt',
                                                                        [
                                                                            xa_air_l_fbip_upd_lbl(Hn, Args, Env, St),
                                                                            case (Tag =:= 'prim-call-rt') of
                                                                                true -> al_nth(1, Data);
                                                                                false -> nil
                                                                            end,
                                                                            InTail,
                                                                            WantMv
                                                                        ],
                                                                        Kstk,
                                                                        St
                                                                    );
                                                                    false -> case ((Tag =:= 'prim-call-rt') andalso
                                                                        (al_nth(0, Data) =:= "rt_b_send") andalso
                                                                        (Argc =:= 2) andalso
                                                                        (not al_null(xa_air_l_send_move_kind(al_nth(1, Args), Env, St)))) of
                                                                        true -> xa_air_l_eval_args(
                                                                            Args,
                                                                            Env,
                                                                            'prim-call-rt',
                                                                            [
                                                                                "rt_b_send",
                                                                                al_nth(1, Data),
                                                                                InTail,
                                                                                WantMv,
                                                                                [["send-move", xa_air_l_send_move_kind(al_nth(1, Args), Env, St)]]
                                                                            ],
                                                                            Kstk,
                                                                            St
                                                                        );
                                                                        false -> xa_air_l_eval_args(Args, Env, Tag, Data, Kstk, St)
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

%% Packed vector kind ("i64-vec" or "f64-vec") of a uniquely owned `send` message, else nil. Only stock-inert
%% metadata: the `send-move` attr it yields is read solely by the opt-in ACR pass (`rt_acr_send_move`).
xa_air_l_send_move_kind(E, Env, St) ->
    Ub = xa_air_l_uniq_expr_base(E, Env, St),
    case ((Ub =:= "i64-vec") orelse (Ub =:= "f64-vec")) of
        true -> Ub;
        false -> nil
    end.

%% Test whether symbol expression `arg-expr` resolves in `env` to an unshadowed FBIP linear-ownership parameter
%% in slot `kind-idx` (0=rlin, 1=mlin) of the current function's FBIP table.
xa_air_l_fbip_var_p(KindIdx, ArgExpr, Env, St) ->
    Fb = xa_air_l_st_fbip(St),
    case ((Fb =:= nil orelse Fb =:= []) orelse (not is_atom(ArgExpr))) of
        true -> nil;
        false ->
            Fm = al_nth(KindIdx, Fb),
            case (Fm =:= nil orelse Fm =:= []) of
                true -> nil;
                false ->
                    Vh = xa_sb_get_val(al_str(ArgExpr), Env),
                    case is_list(Vh) of true -> xa_sb_has_p(Vh, Fm); false -> nil end
            end
    end.

%% Element `i` of a list, or nil past its end.
xa_air_l_nth_or_nil(Xs, I) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (I =< 0) of
            true -> al_car(Xs);
            false -> xa_air_l_nth_or_nil(al_cdr(Xs), al_wrap((I - 1)))
        end
    end.

%% The function's FBIP slot `(rlin-map mlin-map known-struct-map uniq-map uniq-pending uret-tbl)` with element `i`
%% replaced.
xa_air_l_st_set_fbip_at(St, I, V) ->
    Fb = xa_air_l_st_fbip(St),
    xa_air_l_st_set_fbip(
        St,
        [
            case (I =:= 0) of
                true -> V;
                false -> xa_air_l_nth_or_nil(Fb, 0)
            end,
            case (I =:= 1) of
                true -> V;
                false -> xa_air_l_nth_or_nil(Fb, 1)
            end,
            case (I =:= 2) of
                true -> V;
                false -> xa_air_l_nth_or_nil(Fb, 2)
            end,
            case (I =:= 3) of
                true -> V;
                false -> xa_air_l_nth_or_nil(Fb, 3)
            end,
            case (I =:= 4) of
                true -> V;
                false -> xa_air_l_nth_or_nil(Fb, 4)
            end,
            case (I =:= 5) of
                true -> V;
                false -> xa_air_l_nth_or_nil(Fb, 5)
            end
        ]
    ).

%% Key of a uniquely owned binding: the variable name and the SSA value it is bound to (so an alias under another
%% name, or a rebinding, never inherits the ownership).
xa_air_l_uniq_key(Nm, V) ->
    (Nm ++ (" " ++ V)).

%% Record that the `__xa_uniq` (`!T` let initializer) result `v` owns a container of `base` at the current arena
%% depth; the binding that receives it (`xa-air-l-uniq-bind`) claims the ownership.
xa_air_l_uniq_pend(St, V, Base) ->
    Pm = xa_air_l_nth_or_nil(xa_air_l_st_fbip(St), 4),
    xa_air_l_st_set_fbip_at(
        St,
        4,
        xa_sb_put(
            V,
            al_cons(Base, xa_air_l_st_adepth(St)),
            case (Pm =:= nil orelse Pm =:= []) of
                true -> #{};
                false -> Pm
            end
        )
    ).

%% Track unique ownership through a lexical binding of `nm` to `v`, mirroring the `__u:` entries: binding a
%% pending `__xa_uniq` result makes `nm` its owner; any other binding of `nm` to `v` drops a stale ownership.
xa_air_l_uniq_bind(St, Nm, V) ->
    Fb = xa_air_l_st_fbip(St),
    Um = xa_air_l_nth_or_nil(Fb, 3),
    Pm = xa_air_l_nth_or_nil(Fb, 4),
    case (not is_list(V)) of
        true -> St;
        false -> case ((not (Pm =:= nil orelse Pm =:= [])) andalso al_truthy(xa_sb_has_p(V, Pm))) of
            true -> xa_air_l_st_set_fbip_at(
                xa_air_l_st_set_fbip_at(St, 4, maps:remove(V, Pm)),
                3,
                xa_sb_put(
                    xa_air_l_uniq_key(Nm, V),
                    xa_sb_get_val(V, Pm),
                    case (Um =:= nil orelse Um =:= []) of
                        true -> #{};
                        false -> Um
                    end
                )
            );
            false -> case ((not (Um =:= nil orelse Um =:= [])) andalso
                al_truthy(xa_sb_has_p(xa_air_l_uniq_key(Nm, V), Um))) of
                true -> xa_air_l_st_set_fbip_at(St, 3, maps:remove(xa_air_l_uniq_key(Nm, V), Um));
                false -> St
            end
        end
    end.

%% Carry the ownership facts of SSA value `v` bound to `sym` onto its flow refinement `nv` (the same object, which the
%% branch now binds to `sym` instead): `-O2` linear-ownership membership (slots 0 and 1) and a `!T` owner entry (slot 3),
%% so a guarded record parameter refined to kind `map` still updates in place.
xa_air_l_refine_own_copy(Sym, V, Nv, St) ->
    Fb = xa_air_l_st_fbip(St),
    Rm = xa_air_l_nth_or_nil(Fb, 0),
    Mm = xa_air_l_nth_or_nil(Fb, 1),
    Um = xa_air_l_nth_or_nil(Fb, 3),
    Uk = xa_air_l_uniq_key(Sym, V),
    St1 = case ((not (Rm =:= nil orelse Rm =:= [])) andalso al_truthy(xa_sb_has_p(V, Rm))) of
        true -> xa_air_l_st_set_fbip_at(St, 0, xa_sb_put(Nv, true, Rm));
        false -> St
    end,
    St2 = case ((not (Mm =:= nil orelse Mm =:= [])) andalso al_truthy(xa_sb_has_p(V, Mm))) of
        true -> xa_air_l_st_set_fbip_at(St1, 1, xa_sb_put(Nv, true, Mm));
        false -> St1
    end,
    case ((not (Um =:= nil orelse Um =:= [])) andalso al_truthy(xa_sb_has_p(Uk, Um))) of
        true -> xa_air_l_st_set_fbip_at(St2, 3, xa_sb_put(xa_air_l_uniq_key(Sym, Nv), xa_sb_get_val(Uk, Um), Um));
        false -> St2
    end.

%% Container kind owned by the immutable variable `e` names in `env`, when it was created at the current arena depth.
xa_air_l_uniq_sym_base(E, Env, St) ->
    Um = xa_air_l_nth_or_nil(xa_air_l_st_fbip(St), 3),
    case ((Um =:= nil orelse Um =:= []) orelse
        (not is_atom(E)) orelse
        (E =:= nil orelse E =:= []) orelse
        (E =:= true)) of
        true -> nil;
        false ->
            Nm = al_str(E),
            Vh = xa_sb_get_val(Nm, Env),
            Ent = case is_list(Vh) of
                true -> xa_sb_get_val(xa_air_l_uniq_key(Nm, Vh), Um);
                false -> nil
            end,
            case ((is_list(Ent) andalso Ent =/= []) andalso (al_cdr(Ent) =:= xa_air_l_st_adepth(St))) of
                true -> al_car(Ent);
                false -> nil
            end
    end.

%% Builtins always allocating a fresh container (any even-arity `map` literal, as xa-uq-fresh-prod-type), mapped to its
%% kind, else nil.
xa_air_l_uniq_fresh_base(Bn, Argc) ->
    case ((Argc =:= 1) andalso (Bn =:= "strbuf-new")) of
        true -> "strbuf";
        false -> case ((Bn =:= "vec") orelse ((Argc =:= 2) andalso (Bn =:= "vec-make"))) of
            true -> "vec";
            false -> case (((Bn =:= "make-map") andalso (Argc =:= 0)) orelse
                ((Bn =:= "map") andalso (al_mod(Argc, 2) =:= 0))) of
                true -> "map";
                false -> case (((Argc =:= 2) andalso ((Bn =:= "i64-vec-make") orelse (Bn =:= "ffi-read-i64-vec"))) orelse
                    ((Argc =:= 1) andalso (Bn =:= "i64-vec-from-list"))) of
                    true -> "i64-vec";
                    false -> case (((Argc =:= 1) andalso (Bn =:= "f64-vec-from-list")) orelse
                        ((Argc =:= 2) andalso
                            ((Bn =:= "f64-vec-make") orelse
                                (Bn =:= "f64-vec-add") orelse
                                (Bn =:= "f64-vec-mul") orelse
                                (Bn =:= "f64-vec-scale") orelse
                                (Bn =:= "ffi-read-f64-vec")))) of
                        true -> "f64-vec";
                        false -> case (((Argc =:= 1) andalso (Bn =:= "f32-vec-from-list")) orelse
                            ((Argc =:= 2) andalso
                                ((Bn =:= "f32-vec-make") orelse (Bn =:= "f32-vec-add") orelse (Bn =:= "f32-vec-scale")))) of
                            true -> "f32-vec";
                            false -> case (((Argc =:= 1) andalso (Bn =:= "i32-vec-from-list")) orelse
                                ((Argc =:= 2) andalso ((Bn =:= "i32-vec-make") orelse (Bn =:= "i32-vec-add")))) of
                                true -> "i32-vec";
                                false -> case (((Argc =:= 1) andalso (Bn =:= "u8-vec-from-list")) orelse
                                    ((Argc =:= 2) andalso
                                        ((Bn =:= "u8-vec-make") orelse (Bn =:= "ffi-read-bytes") orelse (Bn =:= "sys-fd-read-bytes")))) of
                                    true -> "u8-vec";
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Index of the packed vector an in-place SIMD builtin updates and returns (the trailing out f64-vec of the f32
%% gather-dot builtins, the leading f64-vec of the f64 beam builtins and beam step, the leading i32-vec of the
%% diversity selection, the destination u8-vec of `u8-vec-blit-2d`), else -1.
xa_air_l_ro_upd_idx(Bn, Argc) ->
    case ((Argc =:= 8) andalso (Bn =:= "f32-vec-dot-batch")) of
        true -> 7;
        false -> case ((Argc =:= 9) andalso (Bn =:= "ext-bytes-f32-dot-batch")) of
            true -> 8;
            false -> case ((Argc =:= 4) andalso (Bn =:= "ext-bytes-f32-beam-search")) of
                true -> 3;
                false -> case ((Argc =:= 9) andalso (Bn =:= "u8-vec-png-unfilter-row")) of
                    true -> 2;
                    false -> case (((Argc =:= 8) andalso (Bn =:= "u8-vec-byte-op")) orelse
                        ((Argc =:= 6) andalso ((Bn =:= "i32-vec-vp8l-xform") orelse (Bn =:= "u8-vec-vp8-lpf")))) of
                        true -> 1;
                        false -> case (((Argc =:= 8) andalso
                                ((Bn =:= "u8-vec-blit-2d") orelse
                                    (Bn =:= "u8-vec-macc-u8") orelse
                                    (Bn =:= "u8-vec-resample-h") orelse
                                    (Bn =:= "u8-vec-resample-v16"))) orelse
                            ((Argc =:= 7) andalso
                                ((Bn =:= "u8-vec-deinterleave") orelse
                                    (Bn =:= "u8-vec-interleave") orelse
                                    (Bn =:= "secret-slot-aead-seal-into") orelse
                                    (Bn =:= "secret-slot-aead-open-into") orelse
                                    (Bn =:= "i32-vec-argon2-fill-block") orelse
                                    (Bn =:= "i64-vec-jpeg-fdct8x8"))) orelse
                            ((Argc =:= 6) andalso ((Bn =:= "u8-vec-lut256") orelse (Bn =:= "u8-vec-swizzle4"))) orelse
                            ((Argc =:= 5) andalso ((Bn =:= "u8-vec-copy") orelse (Bn =:= "i32-vec-jpeg-idct8x8")))) of
                            true -> 0;
                            false -> case ((Argc =:= 7) andalso (Bn =:= "f32-vec-dot-rows")) of
                                true -> 6;
                                false -> case ((Argc =:= 6) andalso ((Bn =:= "u8-vec-hamming-rows") orelse (Bn =:= "u8-vec-adc-rows"))) of
                                    true -> 5;
                                    false -> case (((Argc =:= 4) andalso (Bn =:= "f64-beam-reset")) orelse
                                        ((Argc =:= 7) andalso (Bn =:= "f64-beam-merge")) orelse
                                        ((Argc =:= 2) andalso (Bn =:= "f64-beam-pop")) orelse
                                        ((Argc =:= 3) andalso (Bn =:= "f64-beam-sort")) orelse
                                        ((Argc =:= 10) andalso (Bn =:= "f32-vec-rng-select")) orelse
                                        ((Argc =:= 10) andalso (Bn =:= "f32-beam-step")) orelse
                                        ((Argc =:= 10) andalso (Bn =:= "f32-beam-search")) orelse
                                        ((Argc =:= 4) andalso
                                            ((Bn =:= "i64-vec-ntt") orelse (Bn =:= "i64-vec-pqmul") orelse (Bn =:= "i64-vec-ecc")))) of
                                        true -> 0;
                                        false -> -1
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Packed vector kind an xa-air-l-ro-upd-idx builtin updates: i32-vec for the diversity selection, i64-vec for
%% `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc`, u8-vec for `u8-vec-blit-2d` and `u8-vec-copy`, else f64-vec.
xa_air_l_ro_upd_base(Bn) ->
    case ((Bn =:= "f32-vec-rng-select") orelse
        (Bn =:= "u8-vec-resample-h") orelse
        (Bn =:= "i32-vec-argon2-fill-block") orelse
        (Bn =:= "i32-vec-vp8l-xform") orelse
        (Bn =:= "i32-vec-jpeg-idct8x8")) of
        true -> "i32-vec";
        false -> case ((Bn =:= "u8-vec-blit-2d") orelse
            (Bn =:= "u8-vec-copy") orelse
            (Bn =:= "u8-vec-byte-op") orelse
            (Bn =:= "u8-vec-lut256") orelse
            (Bn =:= "u8-vec-swizzle4") orelse
            (Bn =:= "u8-vec-deinterleave") orelse
            (Bn =:= "u8-vec-interleave") orelse
            (Bn =:= "u8-vec-macc-u8") orelse
            (Bn =:= "u8-vec-resample-v16") orelse
            (Bn =:= "u8-vec-png-unfilter-row") orelse
            (Bn =:= "u8-vec-vp8-lpf") orelse
            (Bn =:= "secret-slot-aead-seal-into") orelse
            (Bn =:= "secret-slot-aead-open-into")) of
            true -> "u8-vec";
            false -> case ((Bn =:= "i64-vec-ntt") orelse
                (Bn =:= "i64-vec-pqmul") orelse
                (Bn =:= "i64-vec-ecc") orelse
                (Bn =:= "i64-vec-jpeg-fdct8x8")) of
                true -> "i64-vec";
                false -> "f64-vec"
            end
        end
    end.

%% Argument index of the container an ownership-preserving update builtin returns, else -1.
xa_air_l_uniq_upd_idx(Bn, Argc) ->
    case (al_truthy(xa_strbuf_update_p(Bn, Argc)) orelse ((Argc =:= 1) andalso (Bn =:= "strbuf-clear!"))) of
        true -> 0;
        false -> case ((Argc =:= 3) andalso (Bn =:= "f64-vec-axpy")) of
            true -> 2;
            false -> case (xa_air_l_ro_upd_idx(Bn, Argc) >= 0) of
                true -> xa_air_l_ro_upd_idx(Bn, Argc);
                false -> case ((Argc =:= 3) andalso
                    ((Bn =:= "put") orelse
                        (Bn =:= "vec-set") orelse
                        (Bn =:= "i64-vec-set") orelse
                        (Bn =:= "f64-vec-set") orelse
                        (Bn =:= "f32-vec-set") orelse
                        (Bn =:= "i32-vec-set") orelse
                        (Bn =:= "u8-vec-set") orelse
                        (Bn =:= "u8-vec-set-u16") orelse
                        (Bn =:= "u8-vec-set-u32") orelse
                        (Bn =:= "u8-vec-set-u56") orelse
                        (Bn =:= "u8-vec-copy-str") orelse
                        (Bn =:= "map-put") orelse
                        (Bn =:= "ffi-read-f64-vec-into!"))) of
                    true -> 0;
                    false -> case ((Argc =:= 4) andalso (Bn =:= "u8-vec-fill")) of
                        true -> 0;
                        false -> case ((Argc =:= 5) andalso (Bn =:= "u8-vec-copy-str-2d")) of
                            true -> 0;
                            false -> -1
                        end
                    end
                end
            end
        end
    end.

%% Container kind of a uniquely owned value an expression yields: an owning variable, a `__xa_uniq` initializer, a
%% fresh-container builtin, a direct call of a `!T`-returning module function, an update chain on one, or an
%% `if`/`cond`/`case`/`progn`/`let`/`let*`/`mv-let` join (an ADT `match` expansion included) whose every value arm
%% yields that kind (the uniqueness checker's `ufresh` join, where each arm consumes its owner); else nil.
xa_air_l_uniq_expr_base(E, Env, St) ->
    xa_air_l_uniq_walk([[E]], nil, Env, St).

%% `(apply vec ...)` calling the builtin `vec` (its `__xa_b_vec` alias, or a bare `vec` no binding or module function
%% shadows): rt_b_apply then always returns a freshly allocated vector, matching xa-uq-apply-vec-p.
xa_air_l_apply_vec_p(Bn, Args, Env, St) ->
    case (Bn =:= "apply") of
        true ->
            case (is_list(Args) andalso Args =/= []) of
                true ->
                    case al_pairp(al_cdr(Args)) of
                        true ->
                            case is_atom(al_car(Args)) of
                                true ->
                                    case (not al_null(al_car(Args))) of
                                        true ->
                                            begin
                                                Fnm = al_str(al_car(Args)),
                                                ((Fnm =:= "__xa_b_vec") orelse
                                                    ((Fnm =:= "vec") andalso
                                                        (not al_truthy(xa_sb_has_p(Fnm, Env))) andalso
                                                        (not al_truthy(xa_sb_has_p(Fnm, xa_air_l_st_fnsigs(St))))))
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

%% Container kind a direct call of module function `hn` returns uniquely: its declared `!T` return base in the
%% uniqueness table (FBIP slot 5), whose checker proved every result of that body an unaliased unique value, else nil.
xa_air_l_uniq_call_base(Hn, St) ->
    Ut = xa_air_l_nth_or_nil(xa_air_l_st_fbip(St), 5),
    case (Ut =:= nil orelse Ut =:= []) of
        true -> nil;
        false ->
            Uhit = xa_uq_utbl_get(Hn, Ut),
            Ru = case ((is_list(Uhit) andalso Uhit =/= []) andalso al_pairp(al_cdr(Uhit))) of
                true -> al_cdr(al_cdr(Uhit));
                false -> nil
            end,
            case (is_list(Ru) andalso al_truthy(xa_type_fbip_base_p(Ru))) of
                true -> Ru;
                false -> nil
            end
    end.

%% Lambda lowering state `st-lam` given the enclosing function's uniqueness table, so a `!T`-returning call result
%% inside the closure body also updates in place (the closure's own ownership maps start empty).
xa_air_l_st_inherit_uret(St, StLam) ->
    Ut = xa_air_l_nth_or_nil(xa_air_l_st_fbip(St), 5),
    Km = case al_truthy(xa_vlin_sv_notc_p(St)) of
        true -> xa_sb_put(" ?notc", true, #{});
        false -> nil
    end,
    case ((Ut =:= nil orelse Ut =:= []) andalso (Km =:= nil orelse Km =:= [])) of
        true -> StLam;
        false -> xa_air_l_st_set_fbip(StLam, [nil, nil, Km, nil, nil, Ut])
    end.

%% In-place `rt_fbip_*` routine for an update on a uniquely owned container, else nil. A uniquely owned builder's
%% `strbuf-to-str` gets the consuming `rt_fbip_strbuf_to_str`, which xa-air-sbf-fn keeps only where the builder is
%% dead after the call.
xa_air_l_fbip_upd_lbl(Hn, Args, Env, St) ->
    Bn = xa_bi_name(Hn),
    case (al_truthy(string_eq_at(Bn, 0, "strbuf-")) andalso
        (al_truthy(xa_strbuf_update_p(Bn, xa_list_len(Args))) orelse
            (((Bn =:= "strbuf-clear!") orelse (Bn =:= "strbuf-to-str")) andalso (xa_list_len(Args) =:= 1)))) of
        true -> case (xa_air_l_uniq_expr_base(al_car(Args), Env, St) =:= "strbuf") of
            true -> ("rt_fbip" ++ al_sub(al_nth(1, xa_builtin_info(Bn)), 4, al_len(al_nth(1, xa_builtin_info(Bn)))));
            false -> nil
        end;
        false -> case (Bn =:= "put") of
            true -> Ub = xa_air_l_uniq_expr_base(al_car(Args), Env, St),
            case (Ub =:= "map") of
                true -> "rt_fbip_map_put";
                false -> case (Ub =:= "i64-vec") of
                    true -> "rt_fbip_i64_vec_set";
                    false -> case (Ub =:= "f64-vec") of
                        true -> "rt_fbip_f64_vec_set";
                        false -> case (Ub =:= "f32-vec") of
                            true -> "rt_fbip_f32_vec_set";
                            false -> case (Ub =:= "i32-vec") of
                                true -> "rt_fbip_i32_vec_set";
                                false -> case (Ub =:= "u8-vec") of
                                    true -> "rt_fbip_u8_vec_set";
                                    false -> case (Ub =:= "vec") of
                                        true -> "rt_fbip_vec_set";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> case (Bn =:= "f64-vec-axpy") of
                true -> case al_null(xa_air_l_uniq_expr_base(al_nth(2, Args), Env, St)) of
                    true -> nil;
                    false -> "rt_fbip_f64_vec_axpy"
                end;
                false -> case (xa_air_l_ro_upd_idx(Bn, xa_list_len(Args)) >= 0) of
                    true -> case (xa_air_l_uniq_expr_base(al_nth(xa_air_l_ro_upd_idx(Bn, xa_list_len(Args)), Args), Env, St) =:= xa_air_l_ro_upd_base(Bn)) of
                        true -> ("rt_fbip_" ++ al_sub(al_nth(1, xa_builtin_info(Bn)), 5, al_len(al_nth(1, xa_builtin_info(Bn)))));
                        false -> nil
                    end;
                    false -> case (Bn =:= "u8-vec-copy-str") of
                        true -> case (xa_air_l_uniq_expr_base(al_car(Args), Env, St) =:= "u8-vec") of
                            true -> "rt_fbip_u8_vec_copy_str";
                            false -> nil
                        end;
                        false -> case (Bn =:= "u8-vec-copy-str-2d") of
                            true -> case (xa_air_l_uniq_expr_base(al_car(Args), Env, St) =:= "u8-vec") of
                                true -> "rt_fbip_u8_vec_copy_str_2d";
                                false -> nil
                            end;
                            false -> case (Bn =:= "u8-vec-fill") of
                                true -> case (xa_air_l_uniq_expr_base(al_car(Args), Env, St) =:= "u8-vec") of
                                    true -> "rt_fbip_u8_vec_fill";
                                    false -> nil
                                end;
                                false -> case ((Bn =:= "u8-vec-set-u16") orelse (Bn =:= "u8-vec-set-u32") orelse (Bn =:= "u8-vec-set-u56")) of
                                    true -> case (xa_air_l_uniq_expr_base(al_car(Args), Env, St) =:= "u8-vec") of
                                        true -> ("rt_fbip_" ++ al_sub(al_nth(1, xa_builtin_info(Bn)), 5, al_len(al_nth(1, xa_builtin_info(Bn)))));
                                        false -> nil
                                    end;
                                    false -> case (Bn =:= "ffi-read-f64-vec-into!") of
                                        true -> case (xa_air_l_uniq_expr_base(al_car(Args), Env, St) =:= "f64-vec") of
                                            true -> "rt_fbip_ffi_read_f64_vec_into";
                                            false -> nil
                                        end;
                                        false -> case (not ((Bn =:= "vec-set") orelse
                                            (Bn =:= "i64-vec-set") orelse
                                            (Bn =:= "f64-vec-set") orelse
                                            (Bn =:= "f32-vec-set") orelse
                                            (Bn =:= "i32-vec-set") orelse
                                            (Bn =:= "u8-vec-set") orelse
                                            (Bn =:= "map-put"))) of
                                            true -> nil;
                                            false -> case al_null(xa_air_l_uniq_expr_base(al_car(Args), Env, St)) of
                                                true -> nil;
                                                false -> case (Bn =:= "vec-set") of
                                                    true -> "rt_fbip_vec_set";
                                                    false -> case (Bn =:= "map-put") of
                                                        true -> "rt_fbip_map_put";
                                                        false -> ("rt_fbip_" ++ (al_sub(Bn, 0, al_wrap((al_len(Bn) - 8))) ++ "_vec_set"))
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

%% Map a list of certified FBIP parameter names through the function's entry environment into SSA-name lookup maps.
xa_air_l_fbip_bind_map(Pnames, Env, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> Acc;
        false ->
            Vh = xa_sb_get_val(al_car(Pnames), Env),
            xa_air_l_fbip_bind_map(
                al_cdr(Pnames),
                Env,
                case is_list(Vh) of
                    true -> xa_sb_put(Vh, true, Acc);
                    false -> Acc
                end
            )
    end.

%% Collect certified FBIP linear-ownership parameter names `(rlin-names mlin-names)` for `fname` from `-O2` `lintbl`.
xa_air_l_cmod_fbip_pnames_loop(Fname, Pnames, Cmod, RAcc, MAcc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true ->
            case ((RAcc =:= nil orelse RAcc =:= []) andalso (MAcc =:= nil orelse MAcc =:= [])) of
                true -> nil;
                false -> [RAcc, MAcc]
            end;
        false ->
            Pn = al_car(Pnames),
            xa_air_l_cmod_fbip_pnames_loop(
                Fname,
                al_cdr(Pnames),
                Cmod,
                case al_truthy(xa_o2_param_rlin_p(Fname, Pn, Cmod)) of
                    true -> al_cons(Pn, RAcc);
                    false -> RAcc
                end,
                case al_truthy(xa_o2_param_mlin_p(Fname, Pn, Cmod)) of
                    true -> al_cons(Pn, MAcc);
                    false -> MAcc
                end
            )
    end.

%% Desugar of a tail (apply f p1..pk L) with runtime list L. f/p/L are evaluated once, in order.
%% Synthesize a numbered temporary symbol (`pfx + i`) used in tail `apply` desugaring.
xa_air_l_ap_sym(Pfx, I) ->
    al_sym((Pfx ++ al_str(I))).

%% Generate a list of `n` numbered temporary parameter symbols for tail `apply` prefix arguments.
xa_air_l_ap_names(Pfx, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_ap_names(Pfx, al_wrap((I + 1)), N, al_cons(xa_air_l_ap_sym(Pfx, I), Acc))
    end.

%% Pair temporary symbols with prefix argument expressions into `let*` binding forms.
xa_air_l_ap_binds(Names, Exprs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_ap_binds(al_cdr(Names), al_cdr(Exprs), al_cons([al_car(Names), al_car(Exprs)], Acc))
    end.

%% (cdr^i lv)
%% Build nested `__xa_b_cdr` calls indexing the i-th tail of a runtime `apply` argument list.
xa_air_l_ap_tail_expr(Lv, I) ->
    case (I =:= 0) of
        true -> Lv;
        false -> xa_air_l_ap_tail_expr([al_sym("__xa_b_cdr"), Lv], al_wrap((I - 1)))
    end.

%% Build `(__xa_b_car (cdr^i lv))` extraction forms for elements `0..n-1` of a runtime `apply` list.
xa_air_l_ap_elems(Lv, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_l_ap_elems(
                Lv,
                al_wrap((I + 1)),
                N,
                al_cons([al_sym("__xa_b_car"), xa_air_l_ap_tail_expr(Lv, I)], Acc)
            )
    end.

%% Build `(__xa_b_pairp (cdr^i lv))` guards verifying a runtime `apply` list has at least `n` cons cells.
xa_air_l_ap_pairs(Lv, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_l_ap_pairs(
                Lv,
                al_wrap((I + 1)),
                N,
                al_cons([al_sym("__xa_b_pairp"), xa_air_l_ap_tail_expr(Lv, I)], Acc)
            )
    end.

%% Construct one `cond` branch matching an exact `n`-element runtime list and tail-calling via `__xa_b_funcall`.
xa_air_l_ap_clause(Fv, Pnames, Lv, N) ->
    [
        al_cons(al_sym("and"), (xa_air_l_ap_pairs(Lv, 0, N, nil) ++ [[al_sym("__xa_b_null"), xa_air_l_ap_tail_expr(Lv, N)]])),
        [al_sym("__xa_b_funcall") | al_cons(Fv, (Pnames ++ xa_air_l_ap_elems(Lv, 0, N, nil)))]
    ].

%% Generate `cond` dispatch clauses for runtime `apply` list lengths from `n` up to `max`.
xa_air_l_ap_clauses(Fv, Pnames, Lv, N, Max, Acc) ->
    case (N > Max) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_l_ap_clauses(
                Fv,
                Pnames,
                Lv,
                al_wrap((N + 1)),
                Max,
                al_cons(xa_air_l_ap_clause(Fv, Pnames, Lv, N), Acc)
            )
    end.

%% Desugar a tail `(apply f p1..pk L)` into a `let*` + `cond` dispatching list lengths up to 6 total args
%% to guaranteed tail `__xa_b_funcall` calls.
xa_air_l_apply_dispatch(Args, Env, FnSigs) ->
    F = al_car(Args),
    K = al_wrap((xa_list_len(Args) - 2)),
    Ps = al_cdr(lists:reverse(al_cdr(lists:reverse(Args)))),
    Lexpr = al_car(lists:reverse(Args)),
    Direct = xa_air_l_direct_callee_sym_p(F, Env, FnSigs),
    Fsym = al_sym("__xa_ap_f"),
    Fv = case al_truthy(Direct) of
        true -> F;
        false -> Fsym
    end,
    Pnames = xa_air_l_ap_names("__xa_ap_a", 0, K, nil),
    Lv = al_sym("__xa_ap_l"),
    Binds = (case al_truthy(Direct) of
    true -> nil;
    false -> [[Fsym, F]]
end ++ (xa_air_l_ap_binds(Pnames, Ps, nil) ++ [[Lv, Lexpr]])),
    Clauses = xa_air_l_ap_clauses(Fv, Pnames, Lv, 0, al_wrap((6 - K)), nil),
    Fallback = [1, [al_sym("__xa_b_apply") | al_cons(Fv, (Pnames ++ [Lv]))]],
    [al_sym("let*"), Binds, al_cons(al_sym("cond"), (Clauses ++ [Fallback]))].

%% (apply f p... (list e...)) whose last argument is a literal (list ...) call of the builtin list
xa_air_l_apply_spread_p(Args, Env, FnSigs) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_pairp(al_cdr(Args)) of
                true ->
                    case al_truthy(xa_air_proper_list_p(Args)) of
                        true ->
                            begin
                                L = al_car(lists:reverse(Args)),
                                case (is_list(L) andalso L =/= []) of
                                    true ->
                                        case al_truthy(xa_air_proper_list_p(L)) of
                                            true ->
                                                (is_atom(al_car(L)) andalso
                                                    (al_str(al_car(L)) =:= "list") andalso
                                                    al_null(xa_sb_has_p("list", Env)) andalso
                                                    al_null(xa_sb_has_p("list", FnSigs)) andalso
                                                    (al_wrap((xa_list_len(Args) + xa_list_len(al_cdr(L)))) =< 1031));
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

%% Splice the trailing literal `(list ...)` elements directly into the preceding `apply` argument list.
xa_air_l_apply_spread_args(Args, Acc) ->
    case al_null(al_cdr(Args)) of
        true -> (lists:reverse(Acc) ++ al_cdr(al_car(Args)));
        false -> xa_air_l_apply_spread_args(al_cdr(Args), al_cons(al_car(Args), Acc))
    end.

%% Populate a `name -> retcnt` map by iterating over all keys of the module function signature table.
xa_air_l_fnsigs_retmap_keys(Ks, FnSigs, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            K = al_car(Ks),
            Sig = xa_sb_get_val(K, FnSigs),
            xa_air_l_fnsigs_retmap_keys(
                al_cdr(Ks),
                FnSigs,
                case (is_list(Sig) andalso Sig =/= []) of
                    true -> xa_sb_put(K, al_nth(1, Sig), M);
                    false -> M
                end
            )
    end.

%% Project the module `fn-sigs` table down to a `name -> retcnt` map for return-arity inference.
xa_air_l_fnsigs_to_retmap(FnSigs) ->
    xa_air_l_fnsigs_retmap_keys(maps:keys(FnSigs), FnSigs, #{}).

%% Check whether a symbol name denotes any recognized builtin or primitive (used for first-class builtin
%% closure references and purity checks).
xa_air_l_builtin_sym_p(Hn) ->
    ((not al_null(xa_air_l_pred_kind(Hn))) orelse
        (not al_null(xa_air_l_cmp_op(Hn))) orelse
        (not al_null(xa_air_l_unary_h_op(Hn))) orelse
        (not al_null(xa_air_l_compound_pair_ops(Hn))) orelse
        (not al_null(xa_air_l_binary_h_op(Hn))) orelse
        (not al_null(xa_air_l_ternary_h_op(Hn))) orelse
        (not al_null(xa_air_l_rt_builtin(Hn))) orelse
        (Hn =:= "+") orelse
        (Hn =:= "-") orelse
        (Hn =:= "*") orelse
        (Hn =:= "/") orelse
        (Hn =:= "fx-") orelse
        (Hn =:= "list") orelse
        (Hn =:= "vec") orelse
        (Hn =:= "map") orelse
        (Hn =:= "cat") orelse
        (Hn =:= "string-append") orelse
        (Hn =:= "not") orelse
        (Hn =:= "null") orelse
        (Hn =:= "error") orelse
        (Hn =:= "__xa_contract_fail")).

%% Main AST expression lowering entry: emit constants, resolve variables/functions/builtins as values, or
%% dispatch list forms to `xa-air-l-eval-call`.
xa_air_l_eval(Expr, Env, InTail, WantMv, Kstk, St) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> R = xa_air_l_emit_nil(St),
        xa_air_l_return([ok, al_car(R)], InTail, WantMv, Kstk, al_cdr(R));
        false -> case ((Expr =:= true) andalso al_null(xa_sb_has_p("t", Env))) of
            true -> R_1 = xa_air_l_emit_t(St),
            xa_air_l_return([ok, al_car(R_1)], InTail, WantMv, Kstk, al_cdr(R_1));
            false -> case is_number(Expr) of
                true -> R_2 = xa_air_l_emit_int(Expr, St),
                xa_air_l_return([ok, al_car(R_2)], InTail, WantMv, Kstk, al_cdr(R_2));
                false -> case is_float(Expr) of
                    true -> R_3 = xa_air_l_emit_f64(Expr, St),
                    xa_air_l_return([ok, al_car(R_3)], InTail, WantMv, Kstk, al_cdr(R_3));
                    false -> case is_list(Expr) of
                        true -> R_4 = xa_air_l_emit_str_const(Expr, St),
                        xa_air_l_return([ok, al_car(R_4)], InTail, WantMv, Kstk, al_cdr(R_4));
                        false -> case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                            true -> R_5 = xa_air_l_emit_vec_data(Expr, St),
                            xa_air_l_return([ok, al_car(R_5)], InTail, WantMv, Kstk, al_cdr(R_5));
                            false -> case is_atom(Expr) of
                                true -> Nm = al_str(Expr),
                                IsAlias = case (al_len(Nm) > 0) of
                                    true ->
                                        case (al_at(Nm, 0) =:= 95) of true -> xa_bi_alias_p(Nm); false -> nil end;
                                    false -> nil
                                end,
                                Vh = case al_truthy(IsAlias) of
                                    true -> nil;
                                    false -> xa_sb_get_val(Nm, Env)
                                end,
                                case (not (Vh =:= nil orelse Vh =:= [])) of
                                    true -> xa_air_l_return([ok, xa_air_l_lookup_var(Vh, St)], InTail, WantMv, Kstk, St);
                                    false ->
                                        Bnm = case al_truthy(IsAlias) of
                                            true -> xa_bi_name(Nm);
                                            false -> Nm
                                        end,
                                        Fh = case al_truthy(IsAlias) of
                                            true -> nil;
                                            false -> xa_sb_get_val(Nm, xa_air_l_st_fnsigs(St))
                                        end,
                                        case (not (Fh =:= nil orelse Fh =:= [])) of
                                            true -> Fcaps = case al_truthy(xa_air_v_dyn_thunk_p(Nm)) of
                                                true -> 0;
                                                false -> al_nth(2, Fh)
                                            end,
                                            Attrs = xa_air_l_caps_attrs(Fcaps),
                                            St0 = xa_air_l_st_add_cap(St, Fcaps),
                                            R_6 = xa_air_l_emit1_attrs("clo", "val", "h.clo.new", [['imm-sym', Nm]], Attrs, St0),
                                            xa_air_l_return([ok, al_car(R_6)], InTail, WantMv, Kstk, al_cdr(R_6));
                                            false -> case (al_truthy(xa_air_l_builtin_sym_p(Bnm)) andalso al_truthy(xa_air_l_inline_only_builtin_p(Bnm))) of
                                                true -> Lr = xa_air_l_lower_lambda(['__xa_fp_x'], [[al_sym(("__xa_b_" ++ Bnm)), '__xa_fp_x']], nil, St),
                                                case al_truthy(xa_air_err_p(al_car(Lr))) of
                                                    true -> xa_air_l_cont([err, al_cdr(al_car(Lr))], Kstk, al_cdr(Lr));
                                                    false -> xa_air_l_return([ok, al_cdr(al_car(Lr))], InTail, WantMv, Kstk, al_cdr(Lr))
                                                end;
                                                false -> case (al_truthy(xa_air_l_builtin_sym_p(Bnm)) andalso
                                                    (Bnm =:= "ffi-ext-bytes-wrap") andalso
                                                    al_truthy(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(St)))) of
                                                    true -> xa_air_l_cont([err, "ffi-ext-bytes-wrap is not supported on wasm32"], Kstk, St);
                                                    false -> case al_truthy(xa_air_l_builtin_sym_p(Bnm)) of
                                                        true -> Bi = xa_air_l_rt_builtin(Bnm),
                                                        Cap0 = case (Bi =:= nil orelse Bi =:= []) of
                                                            true -> xa_op_required_cap(Bnm);
                                                            false -> al_nth(3, Bi)
                                                        end,
                                                        Cap = case ((Cap0 =:= "dyn") andalso al_truthy(xa_air_l_pure_clo_ok_p(St))) of
                                                            true -> nil;
                                                            false -> Cap0
                                                        end,
                                                        Attrs_1 = case (Cap =:= nil orelse Cap =:= []) of
                                                            true -> nil;
                                                            false -> [["cap", Cap]]
                                                        end,
                                                        St0_1 = case (Cap =:= nil orelse Cap =:= []) of
                                                            true -> St;
                                                            false -> xa_air_l_st_add_cap(St, xa_air_cap_bit(Cap))
                                                        end,
                                                        R_7 = xa_air_l_emit1_attrs("clo", "val", "h.clo.new", [['imm-sym', Nm]], Attrs_1, St0_1),
                                                        xa_air_l_return([ok, al_car(R_7)], InTail, WantMv, Kstk, al_cdr(R_7));
                                                        false -> case (Nm =:= "t") of
                                                            true -> R_8 = xa_air_l_emit_t(St),
                                                            xa_air_l_return([ok, al_car(R_8)], InTail, WantMv, Kstk, al_cdr(R_8));
                                                            false -> case (Nm =:= "nil") of
                                                                true -> R_9 = xa_air_l_emit_nil(St),
                                                                xa_air_l_return([ok, al_car(R_9)], InTail, WantMv, Kstk, al_cdr(R_9));
                                                                false -> xa_air_l_cont([err, ("Unbound variable: " ++ Nm)], Kstk, St)
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                end;
                                false -> case (is_list(Expr) andalso Expr =/= []) of
                                    true -> case al_null(xa_air_l_st_dbg(St)) of
                                        true -> xa_air_l_eval_call(Expr, Env, InTail, WantMv, Kstk, St);
                                        false -> xa_dws_l_eval_call(Expr, Env, InTail, WantMv, Kstk, St)
                                    end;
                                    false -> xa_air_l_cont([err, "air-lower: unsupported expression form"], Kstk, St)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Identify continuation frame tags that simply propagate an already-terminated (`term`) control-flow
%% result upward without emitting dead code.
xa_air_l_cont_term_pass_p(Tag) ->
    ((Tag =:= seq) orelse
        (Tag =:= 'args-next') orelse
        (Tag =:= 'thread-step') orelse
        (Tag =:= 'let-rhs') orelse
        (Tag =:= 'letstar-rhs') orelse
        (Tag =:= 'mvlet-prod') orelse
        (Tag =:= 'setq-val') orelse
        (Tag =:= 'cond-val') orelse
        (Tag =:= 'cond-null') orelse
        (Tag =:= 'cond-cmp-l') orelse
        (Tag =:= 'cond-cmp-r') orelse
        (Tag =:= 'cond-is') orelse
        (Tag =:= 'cond-plain-vec-p') orelse
        (Tag =:= 'cond-raw-struct-p') orelse
        (Tag =:= 'cond-seq') orelse
        (Tag =:= 'cond-env-exit') orelse
        (Tag =:= 'cond-let-rhs') orelse
        (Tag =:= 'cond-letstar-rhs') orelse
        (Tag =:= 'case-subj') orelse
        (Tag =:= 'ret-val-done') orelse
        (Tag =:= 'val-null') orelse
        (Tag =:= 'val-is') orelse
        (Tag =:= 'val-cmp') orelse
        (Tag =:= 'bin-with-val') orelse
        (Tag =:= pair2) orelse
        (Tag =:= 'plain-vec-p') orelse
        (Tag =:= 'raw-struct-p')).

%% Lower `__xa_plain_vec_p`: return `t` iff `v` is a tag-5 boxed vector with subtag 104 (excluding raw structs
%% 120/152). The vec-family test uses `h.is` and the subtag read goes through an `h.refine (kind vec)` justified
%% by it, so the `-5` header offset stays inside a verified AIR-H kind window.
xa_air_l_emit_plain_vec_p(V, InTail, WantMv, Rem, St) ->
    Kr = xa_air_l_emit1("pvk", "b1", "h.is", [['imm-kind', "vec"], [var, V]], St),
    Bh = xa_air_l_fresh_blk("pvh_", al_cdr(Kr)),
    Bok = xa_air_l_fresh_blk("pvo_", al_cdr(Bh)),
    Bf = xa_air_l_fresh_blk("pvf_", al_cdr(Bok)),
    Bj = xa_air_l_fresh_blk("pvj_", al_cdr(Bf)),
    St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Kr), al_car(Bh), al_car(Bf), al_cdr(Bj)), al_cdr(Bj)),
    St2 = xa_air_l_open_blk_mut(al_car(Bh), nil, nil, St1),
    Vvr = xa_air_l_emit1("pvv", "val", "h.refine", [[var, V], ['imm-fact', ["kind", "vec"]]], St2),
    Hdr = xa_air_l_emit1(
        "pvhd",
        "i64",
        "l.load",
        [['imm-type', "i64"], [var, al_car(Vvr)], ['imm-i', -5]],
        al_cdr(Vvr)
    ),
    Subr = xa_air_l_emit1("pvsb", "i64", "l.and", [[var, al_car(Hdr)], ['imm-i', 248]], al_cdr(Hdr)),
    I104 = xa_air_l_emit1("pv104", "b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 104]], al_cdr(Subr)),
    St3 = xa_air_l_close_blk(
        xa_air_l_br_term(al_car(I104), al_car(Bok), al_car(Bf), al_cdr(I104)),
        al_cdr(I104)
    ),
    St4 = xa_air_l_open_blk_mut(al_car(Bok), nil, nil, St3),
    Tvr = xa_air_l_emit_t(St4),
    St5 = xa_air_l_close_blk(xa_air_l_jump_term(al_car(Bj), [al_car(Tvr)], al_cdr(Tvr)), al_cdr(Tvr)),
    St6 = xa_air_l_open_blk_mut(al_car(Bf), nil, nil, St5),
    Nvr = xa_air_l_emit_nil(St6),
    St7 = xa_air_l_close_blk(xa_air_l_jump_term(al_car(Bj), [al_car(Nvr)], al_cdr(Nvr)), al_cdr(Nvr)),
    Vr = xa_air_l_fresh_vals_loop("mr_", 1, St7, nil),
    Pnames = al_car(Vr),
    Jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(Pnames, nil), nil),
    St8 = xa_air_l_open_blk_mut(al_car(Bj), Jparams, nil, al_cdr(Vr)),
    xa_air_l_return([ok, al_car(Pnames)], InTail, WantMv, Rem, St8).

%% Lower `__xa_raw_{f64,i64}_struct_p`: emit short-circuiting kind (`h.is`, foldable by facts), exact header size
%% (`8 * (nf + 2)` bytes, i.e. `nf + 1` slots) and slot-0 tag checks, reading the object directly; returns `t` or `nil`.
%% The header and slot reads go through an `h.refine` justified by the kind test just branched on, so their negative
%% and positive offsets stay in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint static kind.
xa_air_l_emit_raw_struct_p(V, Sub, Nf, TagSym, InTail, WantMv, Rem, St) ->
    KindStr = case (Sub =:= 120) of
        true -> "raw-f64-struct";
        false -> "raw-i64-struct"
    end,
    Kr = xa_air_l_emit1("rk", "b1", "h.is", [['imm-kind', KindStr], [var, V]], St),
    Bl = xa_air_l_fresh_blk("rsl_", al_cdr(Kr)),
    Bt = xa_air_l_fresh_blk("rst_", al_cdr(Bl)),
    Bok = xa_air_l_fresh_blk("rso_", al_cdr(Bt)),
    Bf = xa_air_l_fresh_blk("rsf_", al_cdr(Bok)),
    Bj = xa_air_l_fresh_blk("rsj_", al_cdr(Bf)),
    St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Kr), al_car(Bl), al_car(Bf), al_cdr(Bj)), al_cdr(Bj)),
    St2 = xa_air_l_open_blk_mut(al_car(Bl), nil, nil, St1),
    Vvr = xa_air_l_emit1("rsv", "val", "h.refine", [[var, V], ['imm-fact', ["kind", KindStr]]], St2),
    Sv = al_car(Vvr),
    Hdr = xa_air_l_emit1("rhd", "i64", "l.load", [['imm-type', "i64"], [var, Sv], ['imm-i', -5]], al_cdr(Vvr)),
    Szr = xa_air_l_emit1("rsz", "i64", "l.shr", [[var, al_car(Hdr)], ['imm-i', 8]], al_cdr(Hdr)),
    Lck = xa_air_l_emit1(
        "rlk",
        "b1",
        "l.eq",
        [[var, al_car(Szr)], ['imm-i', al_wrap((8 * al_wrap((Nf + 2))))]],
        al_cdr(Szr)
    ),
    St3 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Lck), al_car(Bt), al_car(Bf), al_cdr(Lck)), al_cdr(Lck)),
    St4 = xa_air_l_open_blk_mut(al_car(Bt), nil, nil, St3),
    T0r = xa_air_l_emit1("rt0_", "val", "l.load", [['imm-type', "val"], [var, Sv], ['imm-i', 3]], St4),
    Tgr = xa_air_l_quote_eval(TagSym, al_cdr(T0r)),
    Tck = xa_air_l_emit1("rtk", "b1", "h.eq", [[var, al_car(T0r)], [var, al_car(Tgr)]], al_cdr(Tgr)),
    St5 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Tck), al_car(Bok), al_car(Bf), al_cdr(Tck)), al_cdr(Tck)),
    St6 = xa_air_l_open_blk_mut(al_car(Bok), nil, nil, St5),
    Tvr = xa_air_l_emit_t(St6),
    St7 = xa_air_l_close_blk(xa_air_l_jump_term(al_car(Bj), [al_car(Tvr)], al_cdr(Tvr)), al_cdr(Tvr)),
    St8 = xa_air_l_open_blk_mut(al_car(Bf), nil, nil, St7),
    Nvr = xa_air_l_emit_nil(St8),
    St9 = xa_air_l_close_blk(xa_air_l_jump_term(al_car(Bj), [al_car(Nvr)], al_cdr(Nvr)), al_cdr(Nvr)),
    Vr = xa_air_l_fresh_vals_loop("mr_", 1, St9, nil),
    Pnames = al_car(Vr),
    Jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(Pnames, nil), nil),
    St10 = xa_air_l_open_blk_mut(al_car(Bj), Jparams, nil, al_cdr(Vr)),
    xa_air_l_return([ok, al_car(Pnames)], InTail, WantMv, Rem, St10).

%% Resume left-to-right argument evaluation, or emit the planned call once all values are available.
% local
xa_air_l_cont_args_next(Vres, Fr, Rem, St) ->
    Todo = al_nth(1, Fr),
    Env = al_nth(2, Fr),
    Done = al_cons(al_nth(1, Vres), al_nth(3, Fr)),
    Ctag = al_nth(4, Fr),
    Cdata = al_nth(5, Fr),
    LastVs = al_nth(6, Fr),
    case (Todo =:= nil orelse Todo =:= []) of
        true -> xa_air_opt_kb_sp_call(Ctag, Cdata, xa_append_fast(lists:reverse(Done), LastVs), Env, Rem, St);
        false ->
            xa_air_l_eval(
                al_car(Todo),
                Env,
                nil,
                1,
                al_cons(['args-next', al_cdr(Todo), Env, Done, Ctag, Cdata, LastVs], Rem),
                St
            )
    end.

%% Pass the previous result to the next pipeline step, preserving tail context only for the final step.
% local
xa_air_l_cont_thread_step(Vres, Fr, Rem, St) ->
    Steps = al_nth(1, Fr),
    Env = al_nth(2, Fr),
    InTail = al_nth(3, Fr),
    WantMv = al_nth(4, Fr),
    Step = al_car(Steps),
    Rsteps = al_cdr(Steps),
    case (Rsteps =:= nil orelse Rsteps =:= []) of
        true -> xa_air_l_eval_thread_step(Step, al_nth(1, Vres), Env, InTail, WantMv, Rem, St);
        false ->
            xa_air_l_eval_thread_step(
                Step,
                al_nth(1, Vres),
                Env,
                nil,
                1,
                al_cons(['thread-step', Rsteps, Env, InTail, WantMv], Rem),
                St
            )
    end.

%% Collect parallel binding values before extending the environment and entering the body.
% local
xa_air_l_cont_let_rhs(Vres, Fr, Rem, St) ->
    Nm = al_nth(1, Fr),
    Todo = al_nth(2, Fr),
    Done = al_cons(al_cons(Nm, al_nth(1, Vres)), al_nth(3, Fr)),
    Body = al_nth(4, Fr),
    Env = al_nth(5, Fr),
    InTail = al_nth(6, Fr),
    WantMv = al_nth(7, Fr),
    case (Todo =:= nil orelse Todo =:= []) of
        true ->
            OldMkeys = xa_air_l_st_mutkeys(St),
            Br = xa_air_l_bind_parallel_env_st(lists:reverse(Done), Env, St),
            Nenv = al_car(Br),
            St1 = al_cdr(Br),
            Rem1 = case (xa_list_len(xa_air_l_st_mutkeys(St1)) =:= xa_list_len(OldMkeys)) of
                true -> Rem;
                false -> al_cons(['restore-mkeys', OldMkeys], Rem)
            end,
            xa_air_l_eval_seq(Body, Nenv, InTail, WantMv, Rem1, St1);
        false ->
            Bn = xa_air_l_let_bind_name(al_car(Todo)),
            xa_air_l_eval(
                al_nth(1, Bn),
                Env,
                nil,
                1,
                al_cons(['let-rhs', al_car(Bn), al_cdr(Todo), Done, Body, Env, InTail, WantMv], Rem),
                St
            )
    end.

%% Bind the latest value before evaluating the next sequential initializer or the body.
% local
xa_air_l_cont_letstar_rhs(Vres, Fr, Rem, St) ->
    Nm = al_nth(1, Fr),
    Todo = al_nth(2, Fr),
    Body = al_nth(3, Fr),
    Br = xa_air_l_bind_lex(Nm, al_nth(1, Vres), al_nth(4, Fr), St),
    Nenv = al_car(Br),
    St1 = al_cdr(Br),
    InTail = al_nth(5, Fr),
    WantMv = al_nth(6, Fr),
    case (Todo =:= nil orelse Todo =:= []) of
        true -> xa_air_l_eval_seq(Body, Nenv, InTail, WantMv, Rem, St1);
        false ->
            Bn = xa_air_l_let_bind_name(al_car(Todo)),
            case (Bn =:= nil orelse Bn =:= []) of
                true -> xa_air_l_cont([err, "air-lower: malformed let* binding"], Rem, St1);
                false ->
                    xa_air_l_eval(
                        al_nth(1, Bn),
                        Nenv,
                        nil,
                        1,
                        al_cons(['letstar-rhs', al_car(Bn), al_cdr(Todo), Body, Nenv, InTail, WantMv], Rem),
                        St1
                    )
            end
    end.

%% Bind the requested results of a multiple-value producer before lowering the body.
% local
xa_air_l_cont_mvlet_prod(Vres, Fr, Rem, St) ->
    Vars = al_nth(1, Fr),
    Nv = al_nth(2, Fr),
    Body = al_nth(3, Fr),
    Env = al_nth(4, Fr),
    InTail = al_nth(5, Fr),
    WantMv = al_nth(6, Fr),
    Pr = xa_air_l_res_to_vars(Vres, Nv, St),
    OldMkeys = xa_air_l_st_mutkeys(al_cdr(Pr)),
    Br = xa_air_l_bind_mv_env_st(Vars, al_car(Pr), Env, al_cdr(Pr)),
    Nenv = al_car(Br),
    St1 = al_cdr(Br),
    Rem1 = case (xa_list_len(xa_air_l_st_mutkeys(St1)) =:= xa_list_len(OldMkeys)) of
        true -> Rem;
        false -> al_cons(['restore-mkeys', OldMkeys], Rem)
    end,
    xa_air_l_eval_seq(Body, Nenv, InTail, WantMv, Rem1, St1).

%% Record the assigned SSA value in the mutable environment and return it.
% local
xa_air_l_cont_setq_val(Vres, Fr, Rem, St) ->
    Mkey = al_nth(1, Fr),
    InTail = al_nth(2, Fr),
    WantMv = al_nth(3, Fr),
    V = al_nth(1, Vres),
    St1 = xa_air_l_st_set_mut(
        St,
        xa_air_l_st_mutkeys(St),
        xa_sb_put(Mkey, V, xa_air_l_st_mutvals(St)),
        xa_air_l_st_mutid(St)
    ),
    xa_air_l_return([ok, V], InTail, WantMv, Rem, St1).

%% Lower the reachable loop body or exit after the condition has emitted its branches.
% local
xa_air_l_cont_while_after_cond(Vres, Fr, Rem, St) ->
    case (al_car(Vres) =:= term) of
        true -> xa_air_l_cont(Vres, Rem, St);
        false ->
            BodyB = al_nth(1, Fr),
            ExitB = al_nth(2, Fr),
            Body = al_nth(3, Fr),
            InTail = al_nth(5, Fr),
            WantMv = al_nth(6, Fr),
            HdrB = al_nth(7, Fr),
            Rinfo = al_nth(1, Vres),
            Ht = al_nth(2, Vres),
            Hf = al_nth(3, Vres),
            Tenv = al_nth(4, Vres),
            Fenv = al_nth(5, Vres),
            case al_truthy(Ht) of
                true -> St1 = xa_air_l_open_blk_mut(BodyB, nil, nil, St),
                Ar = xa_air_l_apply_refine(BodyB, Rinfo, Tenv, St1),
                xa_air_l_eval_seq(
                    Body,
                    al_car(Ar),
                    nil,
                    1,
                    al_cons(['while-after-body', HdrB, ExitB, Hf, InTail, WantMv, Fenv, Rinfo], Rem),
                    al_cdr(Ar)
                );
                false -> case al_truthy(Hf) of
                    true -> St1_1 = xa_air_l_open_blk_mut(ExitB, nil, nil, St),
                    Ar_1 = xa_air_l_apply_refine(ExitB, Rinfo, Fenv, St1_1),
                    Nr = xa_air_l_emit_nil(al_cdr(Ar_1)),
                    xa_air_l_return([ok, al_car(Nr)], InTail, WantMv, Rem, al_cdr(Nr));
                    false -> xa_air_l_cont([term], Rem, St)
                end
            end
    end.

%% Close the loop back edge unless the body terminated, then open any reachable exit.
% local
xa_air_l_cont_while_after_body(Vres, Fr, Rem, St) ->
    HdrB = al_nth(1, Fr),
    ExitB = al_nth(2, Fr),
    Hf = al_nth(3, Fr),
    InTail = al_nth(4, Fr),
    WantMv = al_nth(5, Fr),
    St1 = case (al_car(Vres) =:= term) of
        true -> St;
        false -> xa_air_l_close_blk(xa_air_l_jump_term(HdrB, nil, St), St)
    end,
    case (Hf =:= nil orelse Hf =:= []) of
        true -> xa_air_l_cont([term], Rem, St1);
        false ->
            St2 = xa_air_l_open_blk_mut(ExitB, nil, nil, St1),
            Nr = xa_air_l_emit_nil(St2),
            xa_air_l_return([ok, al_car(Nr)], InTail, WantMv, Rem, al_cdr(Nr))
    end.

%% Test a value for truthiness and refine its kind on the true edge when justified.
% local
xa_air_l_cont_cond_val(Vres, Fr, Rem, St) ->
    Tv = al_nth(1, Vres),
    Tb = al_nth(1, Fr),
    Fb = al_nth(2, Fr),
    Env = al_nth(3, Fr),
    Rsym = case (xa_list_len(Fr) > 4) of
        true -> al_nth(4, Fr);
        false -> nil
    end,
    Okind = case (xa_list_len(Fr) > 5) of
        true -> al_nth(5, Fr);
        false -> nil
    end,
    Rc = xa_air_l_emit1("c", "b1", "h.null?", [[var, Tv]], xa_air_opt_kb_sp_narrow(Tv, Tb, Fb, St)),
    St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Rc), Fb, Tb, al_cdr(Rc)), al_cdr(Rc)),
    Rinfo = case ((not (Rsym =:= nil orelse Rsym =:= [])) andalso (not (Okind =:= nil orelse Okind =:= []))) of
        true -> [Tb, Rsym, Tv, Okind];
        false -> nil
    end,
    xa_air_l_cont(['cond-done', Rinfo, true, true, Env, Env], Rem, St1).

%% Branch on nil and refine the non-nil value on the false edge when justified.
% local
xa_air_l_cont_cond_null(Vres, Fr, Rem, St) ->
    Tv = al_nth(1, Vres),
    Tb = al_nth(1, Fr),
    Fb = al_nth(2, Fr),
    Env = al_nth(3, Fr),
    Rsym = case (xa_list_len(Fr) > 4) of
        true -> al_nth(4, Fr);
        false -> nil
    end,
    Okind = case (xa_list_len(Fr) > 5) of
        true -> al_nth(5, Fr);
        false -> nil
    end,
    Rc = xa_air_l_emit1("c", "b1", "h.null?", [[var, Tv]], xa_air_opt_kb_sp_narrow(Tv, Fb, Tb, St)),
    St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Rc), Tb, Fb, al_cdr(Rc)), al_cdr(Rc)),
    Rinfo = case ((not (Rsym =:= nil orelse Rsym =:= [])) andalso (not (Okind =:= nil orelse Okind =:= []))) of
        true -> [Fb, Rsym, Tv, Okind];
        false -> nil
    end,
    xa_air_l_cont(['cond-done', Rinfo, true, true, Env, Env], Rem, St1).

%% Branch on a verified vector header subtag and propagate the kind on the true edge.
% local
xa_air_l_cont_cond_plain_vec_p(Vres, Fr, Rem, St) ->
    RefSym = al_nth(1, Fr),
    Tb = al_nth(2, Fr),
    Fb = al_nth(3, Fr),
    Env = al_nth(4, Fr),
    Va = al_nth(1, Vres),
    Kr = xa_air_l_emit1("pvk", "b1", "h.is", [['imm-kind', "vec"], [var, Va]], St),
    Bh = xa_air_l_fresh_blk("pvh_", al_cdr(Kr)),
    St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Kr), al_car(Bh), Fb, al_cdr(Bh)), al_cdr(Bh)),
    St2 = xa_air_l_open_blk_mut(al_car(Bh), nil, nil, St1),
    Vvr = xa_air_l_emit1("pvv", "val", "h.refine", [[var, Va], ['imm-fact', ["kind", "vec"]]], St2),
    Hdr = xa_air_l_emit1(
        "pvhd",
        "i64",
        "l.load",
        [['imm-type', "i64"], [var, al_car(Vvr)], ['imm-i', -5]],
        al_cdr(Vvr)
    ),
    Subr = xa_air_l_emit1("pvsb", "i64", "l.and", [[var, al_car(Hdr)], ['imm-i', 248]], al_cdr(Hdr)),
    I104 = xa_air_l_emit1("pv104", "b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 104]], al_cdr(Subr)),
    St3 = xa_air_l_close_blk(xa_air_l_br_term(al_car(I104), Tb, Fb, al_cdr(I104)), al_cdr(I104)),
    Rinfo = case (RefSym =:= nil orelse RefSym =:= []) of
        true -> nil;
        false -> [Tb, RefSym, Va, "vec"]
    end,
    xa_air_l_cont(['cond-done', Rinfo, true, true, Env, Env], Rem, St3).

%% Branch on the raw struct kind, size, and tag before publishing its true-edge refinement.
% local
xa_air_l_cont_cond_raw_struct_p(Vres, Fr, Rem, St) ->
    Sub = al_nth(1, Fr),
    Nf = al_nth(2, Fr),
    TagSym = al_nth(3, Fr),
    RefSym = al_nth(4, Fr),
    Tb = al_nth(5, Fr),
    Fb = al_nth(6, Fr),
    Env = al_nth(7, Fr),
    Va = al_nth(1, Vres),
    KindStr = case (Sub =:= 120) of
        true -> "raw-f64-struct";
        false -> "raw-i64-struct"
    end,
    Kr = xa_air_l_emit1("rk", "b1", "h.is", [['imm-kind', KindStr], [var, Va]], St),
    Bl = xa_air_l_fresh_blk("rsl_", al_cdr(Kr)),
    Bt = xa_air_l_fresh_blk("rst_", al_cdr(Bl)),
    St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Kr), al_car(Bl), Fb, al_cdr(Bt)), al_cdr(Bt)),
    St2 = xa_air_l_open_blk_mut(al_car(Bl), nil, nil, St1),
    Vvr = xa_air_l_emit1("rsv", "val", "h.refine", [[var, Va], ['imm-fact', ["kind", KindStr]]], St2),
    Sv = al_car(Vvr),
    Hdr = xa_air_l_emit1("rhd", "i64", "l.load", [['imm-type', "i64"], [var, Sv], ['imm-i', -5]], al_cdr(Vvr)),
    Szr = xa_air_l_emit1("rsz", "i64", "l.shr", [[var, al_car(Hdr)], ['imm-i', 8]], al_cdr(Hdr)),
    Lck = xa_air_l_emit1(
        "rlk",
        "b1",
        "l.eq",
        [[var, al_car(Szr)], ['imm-i', al_wrap((8 * al_wrap((Nf + 2))))]],
        al_cdr(Szr)
    ),
    St3 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Lck), al_car(Bt), Fb, al_cdr(Lck)), al_cdr(Lck)),
    St4 = xa_air_l_open_blk_mut(al_car(Bt), nil, nil, St3),
    T0r = xa_air_l_emit1("rt0_", "val", "l.load", [['imm-type', "val"], [var, Sv], ['imm-i', 3]], St4),
    Tgr = xa_air_l_quote_eval(TagSym, al_cdr(T0r)),
    Tck = xa_air_l_emit1("rtk", "b1", "h.eq", [[var, al_car(T0r)], [var, al_car(Tgr)]], al_cdr(Tgr)),
    St5 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Tck), Tb, Fb, al_cdr(Tck)), al_cdr(Tck)),
    Rinfo = case (RefSym =:= nil orelse RefSym =:= []) of
        true -> nil;
        false -> [Tb, RefSym, Va, KindStr]
    end,
    xa_air_l_cont(['cond-done', Rinfo, true, true, Env, Env], Rem, St5).

%% Evaluate the right operand of a condition comparison with the left result saved in its frame.
% local
xa_air_l_cont_cond_cmp_l(Vres, Fr, Rem, St) ->
    Cop = al_nth(1, Fr),
    E2 = al_nth(2, Fr),
    Env = al_nth(3, Fr),
    Tb = al_nth(4, Fr),
    Fb = al_nth(5, Fr),
    xa_air_l_eval(E2, Env, nil, 1, al_cons(['cond-cmp-r', Cop, al_nth(1, Vres), Tb, Fb, Env], Rem), St).

%% Emit the comparison and close its conditional branch once both operands are available.
% local
xa_air_l_cont_cond_cmp_r(Vres, Fr, Rem, St) ->
    Cop = al_nth(1, Fr),
    V1 = al_nth(2, Fr),
    V2 = al_nth(1, Vres),
    Tb = al_nth(3, Fr),
    Fb = al_nth(4, Fr),
    Env = al_nth(5, Fr),
    Rc = xa_air_l_emit1("c", "b1", Cop, [[var, V1], [var, V2]], St),
    St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Rc), Tb, Fb, al_cdr(Rc)), al_cdr(Rc)),
    xa_air_l_cont(['cond-done', nil, true, true, Env, Env], Rem, St1).

%% Emit a kind-test branch and propagate its true-edge refinement.
% local
xa_air_l_cont_cond_is(Vres, Fr, Rem, St) ->
    Pk = al_nth(1, Fr),
    RefSym = al_nth(2, Fr),
    Tb = al_nth(3, Fr),
    Fb = al_nth(4, Fr),
    Env = al_nth(5, Fr),
    Va = al_nth(1, Vres),
    Rc = xa_air_l_emit1("c", "b1", "h.is", [['imm-kind', Pk], [var, Va]], St),
    St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Rc), Tb, Fb, al_cdr(Rc)), al_cdr(Rc)),
    Rinfo = case (RefSym =:= nil orelse RefSym =:= []) of
        true -> nil;
        false -> [Tb, RefSym, Va, Pk]
    end,
    xa_air_l_cont(['cond-done', Rinfo, true, true, Env, Env], Rem, St1).

%% Lower the next test on the true edge while retaining previously reachable false edges.
% local
xa_air_l_cont_cond_and_next(Vres, Fr, Rem, St) ->
    case (al_car(Vres) =:= term) of
        true -> xa_air_l_cont(Vres, Rem, St);
        false -> case al_null(al_nth(2, Vres)) of
            true -> xa_air_l_cont(['cond-done', nil, nil, al_nth(3, Vres), al_nth(3, Fr), al_nth(3, Fr)], Rem, St);
            false -> Nxt = al_nth(1, Fr),
            Args = al_nth(2, Fr),
            Env = al_nth(3, Fr),
            Tb = al_nth(4, Fr),
            Fb = al_nth(5, Fr),
            At = al_nth(6, Fr),
            Af = al_nth(7, Fr),
            Rinfo = al_nth(1, Vres),
            HadF = al_nth(3, Vres),
            St1 = xa_air_l_open_blk_mut(Nxt, nil, nil, St),
            Ar = xa_air_l_apply_refine(Nxt, Rinfo, al_nth(4, Vres), St1),
            Env1 = al_car(Ar),
            St2 = al_cdr(Ar),
            case al_null(al_cdr(Args)) of
                true ->
                    xa_air_l_eval_cond(
                        al_car(Args),
                        Env1,
                        Tb,
                        Fb,
                        At,
                        nil,
                        al_cons(['cond-join-hf', HadF, Env], Rem),
                        St2
                    );
                false ->
                    Br = xa_air_l_fresh_blk("and_", St2),
                    Nxt2 = al_car(Br),
                    xa_air_l_eval_cond(
                        al_car(Args),
                        Env1,
                        Nxt2,
                        Fb,
                        true,
                        nil,
                        [['cond-and-next', Nxt2, al_cdr(Args), Env1, Tb, Fb, At, Af] | al_cons(['cond-join-hf', HadF, Env], Rem)],
                        al_cdr(Br)
                    )
            end
        end
    end.

%% Lower the next test on the false edge while retaining previously reachable true edges.
% local
xa_air_l_cont_cond_or_next(Vres, Fr, Rem, St) ->
    case (al_car(Vres) =:= term) of
        true -> xa_air_l_cont(Vres, Rem, St);
        false -> case al_null(al_nth(3, Vres)) of
            true -> xa_air_l_cont(['cond-done', nil, al_nth(2, Vres), nil, al_nth(3, Fr), al_nth(3, Fr)], Rem, St);
            false -> Nxt = al_nth(1, Fr),
            Args = al_nth(2, Fr),
            Env = al_nth(3, Fr),
            Tb = al_nth(4, Fr),
            Fb = al_nth(5, Fr),
            At = al_nth(6, Fr),
            Af = al_nth(7, Fr),
            Rinfo = al_nth(1, Vres),
            HadT = al_nth(2, Vres),
            St1 = xa_air_l_open_blk_mut(Nxt, nil, nil, St),
            Ar = xa_air_l_apply_refine(Nxt, Rinfo, al_nth(5, Vres), St1),
            Env1 = al_car(Ar),
            St2 = al_cdr(Ar),
            case al_null(al_cdr(Args)) of
                true ->
                    xa_air_l_eval_cond(
                        al_car(Args),
                        Env1,
                        Tb,
                        Fb,
                        nil,
                        Af,
                        al_cons(['cond-join-ht', HadT, Env], Rem),
                        St2
                    );
                false ->
                    Br = xa_air_l_fresh_blk("or_", St2),
                    Nxt2 = al_car(Br),
                    xa_air_l_eval_cond(
                        al_car(Args),
                        Env1,
                        Tb,
                        Nxt2,
                        nil,
                        true,
                        [['cond-or-next', Nxt2, al_cdr(Args), Env1, Tb, Fb, At, Af] | al_cons(['cond-join-ht', HadT, Env], Rem)],
                        al_cdr(Br)
                    )
            end
        end
    end.

%% Merge the false-edge reachability from the preceding test, discarding branch-local bindings.
% local
xa_air_l_cont_cond_join_hf(Vres, Fr, Rem, St) ->
    HadF = al_nth(1, Fr),
    OrigEnv = al_nth(2, Fr),
    case (al_car(Vres) =:= term) of
        true ->
            case al_truthy(HadF) of
                true -> xa_air_l_cont(['cond-done', nil, nil, true, OrigEnv, OrigEnv], Rem, St);
                false -> xa_air_l_cont(Vres, Rem, St)
            end;
        false ->
            xa_air_l_cont(
                [
                    'cond-done',
                    al_nth(1, Vres),
                    al_nth(2, Vres),
                    case HadF of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(3, Vres) end,
                    al_nth(4, Vres),
                    OrigEnv
                ],
                Rem,
                St
            )
    end.

%% Merge the true-edge reachability from the preceding test, discarding branch-local bindings.
% local
xa_air_l_cont_cond_join_ht(Vres, Fr, Rem, St) ->
    HadT = al_nth(1, Fr),
    OrigEnv = al_nth(2, Fr),
    case (al_car(Vres) =:= term) of
        true ->
            case al_truthy(HadT) of
                true -> xa_air_l_cont(['cond-done', nil, true, nil, OrigEnv, OrigEnv], Rem, St);
                false -> xa_air_l_cont(Vres, Rem, St)
            end;
        false ->
            xa_air_l_cont(
                [
                    'cond-done',
                    al_nth(1, Vres),
                    case HadT of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, Vres) end,
                    al_nth(3, Vres),
                    OrigEnv,
                    al_nth(5, Vres)
                ],
                Rem,
                St
            )
    end.

%% Collect parallel initializers before evaluating a binding body in condition position.
% local
xa_air_l_cont_cond_let_rhs(Vres, Fr, Rem, St) ->
    Todo = al_nth(2, Fr),
    Done = al_cons(al_cons(al_nth(1, Fr), al_nth(1, Vres)), al_nth(3, Fr)),
    Env = al_nth(5, Fr),
    case (Todo =:= nil orelse Todo =:= []) of
        true ->
            Br = xa_air_l_bind_parallel_env_st(lists:reverse(Done), Env, St),
            xa_air_l_eval_cond_body(
                al_nth(4, Fr),
                al_car(Br),
                al_nth(6, Fr),
                al_nth(7, Fr),
                al_nth(8, Fr),
                al_nth(9, Fr),
                Env,
                Rem,
                al_cdr(Br)
            );
        false ->
            Bn = xa_air_l_let_bind_name(al_car(Todo)),
            xa_air_l_eval(
                al_nth(1, Bn),
                Env,
                nil,
                1,
                al_cons([
                    'cond-let-rhs',
                    al_car(Bn),
                    al_cdr(Todo),
                    Done,
                    al_nth(4, Fr),
                    Env,
                    al_nth(6, Fr),
                    al_nth(7, Fr),
                    al_nth(8, Fr),
                    al_nth(9, Fr)
                ], Rem),
                St
            )
    end.

%% Extend the condition environment before the next sequential initializer or body test.
% local
xa_air_l_cont_cond_letstar_rhs(Vres, Fr, Rem, St) ->
    Todo = al_nth(2, Fr),
    Br = xa_air_l_bind_lex(al_nth(1, Fr), al_nth(1, Vres), al_nth(4, Fr), St),
    Nenv = al_car(Br),
    St1 = al_cdr(Br),
    case (Todo =:= nil orelse Todo =:= []) of
        true ->
            xa_air_l_eval_cond_body(
                al_nth(3, Fr),
                Nenv,
                al_nth(5, Fr),
                al_nth(6, Fr),
                al_nth(7, Fr),
                al_nth(8, Fr),
                al_nth(9, Fr),
                Rem,
                St1
            );
        false ->
            Bn = xa_air_l_let_bind_name(al_car(Todo)),
            xa_air_l_eval(
                al_nth(1, Bn),
                Nenv,
                nil,
                1,
                al_cons([
                    'cond-letstar-rhs',
                    al_car(Bn),
                    al_cdr(Todo),
                    al_nth(3, Fr),
                    Nenv,
                    al_nth(5, Fr),
                    al_nth(6, Fr),
                    al_nth(7, Fr),
                    al_nth(8, Fr),
                    al_nth(9, Fr)
                ], Rem),
                St1
            )
    end.

%% Enter the reachable if arms with their condition-edge refinements.
% local
xa_air_l_cont_if_after_test(Vres, Fr, Rem, St) ->
    case (al_car(Vres) =:= term) of
        true -> xa_air_l_cont(Vres, Rem, St);
        false ->
            ThnB = al_nth(1, Fr),
            ElsB = al_nth(2, Fr),
            Thn = al_nth(3, Fr),
            Els = al_nth(4, Fr),
            InTail = al_nth(6, Fr),
            WantMv = al_nth(7, Fr),
            Rinfo = al_nth(1, Vres),
            Ht = al_nth(2, Vres),
            Hf = al_nth(3, Vres),
            Tenv = al_nth(4, Vres),
            Fenv = al_nth(5, Vres),
            case (al_truthy(Ht) andalso al_truthy(Hf)) of
                true -> St1 = xa_air_l_open_blk_mut(ThnB, nil, nil, St),
                Ar0 = xa_air_l_apply_refine(ThnB, Rinfo, Tenv, St1),
                Ar = xa_vlin_sv_apply_if_guard(xa_air_l_nth_or_nil(Fr, 8), al_car(Ar0), al_cdr(Ar0)),
                xa_air_l_eval(
                    Thn,
                    al_car(Ar),
                    InTail,
                    WantMv,
                    al_cons(['if-after-then', ElsB, Els, Fenv, Rinfo, InTail, WantMv], Rem),
                    al_cdr(Ar)
                );
                false -> case al_truthy(Ht) of
                    true -> St1_1 = xa_air_l_open_blk_mut(ThnB, nil, nil, St),
                    Ar0_1 = xa_air_l_apply_refine(ThnB, Rinfo, Tenv, St1_1),
                    Ar_1 = xa_vlin_sv_apply_if_guard(xa_air_l_nth_or_nil(Fr, 8), al_car(Ar0_1), al_cdr(Ar0_1)),
                    xa_air_l_eval(Thn, al_car(Ar_1), InTail, WantMv, Rem, al_cdr(Ar_1));
                    false -> case al_truthy(Hf) of
                        true -> St1_2 = xa_air_l_open_blk_mut(ElsB, nil, nil, St),
                        Ar_2 = xa_air_l_apply_refine(ElsB, Rinfo, Fenv, St1_2),
                        xa_air_l_eval(Els, al_car(Ar_2), InTail, WantMv, Rem, al_cdr(Ar_2));
                        false -> xa_air_l_cont([term], Rem, St)
                    end
                end
            end
    end.

%% Save the then result if it needs a join, and lower the else arm.
% local
xa_air_l_cont_if_after_then(Vres, Fr, Rem, St) ->
    ElsB = al_nth(1, Fr),
    Els = al_nth(2, Fr),
    Env = al_nth(3, Fr),
    Rinfo = al_nth(4, Fr),
    InTail = al_nth(5, Fr),
    WantMv = al_nth(6, Fr),
    case (al_truthy(InTail) orelse (al_car(Vres) =:= term)) of
        true ->
            St1 = xa_air_l_open_blk_mut(ElsB, nil, nil, St),
            Ar = xa_air_l_apply_refine(ElsB, Rinfo, Env, St1),
            xa_air_l_eval(
                Els,
                al_car(Ar),
                InTail,
                WantMv,
                al_cons(['if-after-else', nil, nil, WantMv], Rem),
                al_cdr(Ar)
            );
        false ->
            Brj = xa_air_l_fresh_blk("ifj_", St),
            Jblk = al_car(Brj),
            Pr = xa_air_l_res_to_vars(Vres, WantMv, al_cdr(Brj)),
            Tvs = al_car(Pr),
            St1_1 = xa_air_l_close_blk(xa_air_l_jump_result(Jblk, Tvs, Vres, WantMv, al_cdr(Pr)), al_cdr(Pr)),
            St2 = xa_air_l_open_blk_mut(ElsB, nil, nil, St1_1),
            Ar_1 = xa_air_l_apply_refine(ElsB, Rinfo, Env, St2),
            xa_air_l_eval(
                Els,
                al_car(Ar_1),
                nil,
                WantMv,
                al_cons(['if-after-else', Jblk, true, WantMv], Rem),
                al_cdr(Ar_1)
            )
    end.

%% Return the standalone else result or open the join for the reachable if results.
% local
xa_air_l_cont_if_after_else(Vres, Fr, Rem, St) ->
    Jblk = al_nth(1, Fr),
    ThnJoined = al_nth(2, Fr),
    WantMv = al_nth(3, Fr),
    case (ThnJoined =:= nil orelse ThnJoined =:= []) of
        true -> xa_air_l_cont(Vres, Rem, St);
        false -> case (al_car(Vres) =:= term) of
            true -> xa_air_l_open_join_return(Jblk, WantMv, nil, Rem, St);
            false -> Pr = xa_air_l_res_to_vars(Vres, WantMv, St),
            Evs = al_car(Pr),
            St1 = xa_air_l_close_blk(xa_air_l_jump_result(Jblk, Evs, Vres, WantMv, al_cdr(Pr)), al_cdr(Pr)),
            xa_air_l_open_join_return(Jblk, WantMv, nil, Rem, St1)
        end
    end.

%% Lower a reachable cond body or proceed to the next clause using the false-edge refinement.
% local
xa_air_l_cont_cond_after_test(Vres, Fr, Rem, St) ->
    case (al_car(Vres) =:= term) of
        true ->
            InTail = al_nth(6, Fr),
            WantMv = al_nth(7, Fr),
            Jblk = al_nth(8, Fr),
            Jcnt = al_nth(9, Fr),
            case ((InTail =:= nil orelse InTail =:= []) andalso (Jcnt > 0)) of
                true -> xa_air_l_open_join_return(Jblk, WantMv, nil, Rem, St);
                false -> xa_air_l_cont(Vres, Rem, St)
            end;
        false ->
            ThnB = al_nth(1, Fr),
            ElsB = al_nth(2, Fr),
            Body = al_nth(3, Fr),
            Remcls = al_nth(4, Fr),
            InTail_1 = al_nth(6, Fr),
            WantMv_1 = al_nth(7, Fr),
            Jblk_1 = al_nth(8, Fr),
            Jcnt_1 = al_nth(9, Fr),
            Rinfo = al_nth(1, Vres),
            Ht = al_nth(2, Vres),
            Hf = al_nth(3, Vres),
            Tenv = al_nth(4, Vres),
            Fenv = al_nth(5, Vres),
            case (al_truthy(Ht) andalso al_truthy(Hf)) of
                true -> St1 = xa_air_l_open_blk_mut(ThnB, nil, nil, St),
                Ar = xa_air_l_apply_refine(ThnB, Rinfo, Tenv, St1),
                xa_air_l_eval_seq(
                    Body,
                    al_car(Ar),
                    InTail_1,
                    WantMv_1,
                    al_cons(['cond-after-body', ElsB, Remcls, Fenv, Rinfo, InTail_1, WantMv_1, Jblk_1, Jcnt_1], Rem),
                    al_cdr(Ar)
                );
                false -> case al_truthy(Ht) of
                    true -> St1_1 = xa_air_l_open_blk_mut(ThnB, nil, nil, St),
                    Ar_1 = xa_air_l_apply_refine(ThnB, Rinfo, Tenv, St1_1),
                    xa_air_l_eval_seq(
                        Body,
                        al_car(Ar_1),
                        InTail_1,
                        WantMv_1,
                        al_cons(['cond-def-end', InTail_1, WantMv_1, Jblk_1, Jcnt_1], Rem),
                        al_cdr(Ar_1)
                    );
                    false -> case al_truthy(Hf) of
                        true -> St1_2 = xa_air_l_open_blk_mut(ElsB, nil, nil, St),
                        Ar_2 = xa_air_l_apply_refine(ElsB, Rinfo, Fenv, St1_2),
                        xa_air_l_step_cond_clause(
                            Remcls,
                            al_car(Ar_2),
                            InTail_1,
                            WantMv_1,
                            Jblk_1,
                            Jcnt_1,
                            Rem,
                            al_cdr(Ar_2)
                        );
                        false -> xa_air_l_cont([term], Rem, St)
                    end
                end
            end
    end.

%% Send a non-tail clause result to the join, then lower the remaining cond clauses.
% local
xa_air_l_cont_cond_after_body(Vres, Fr, Rem, St) ->
    ElsB = al_nth(1, Fr),
    Remcls = al_nth(2, Fr),
    Env = al_nth(3, Fr),
    Rinfo = al_nth(4, Fr),
    InTail = al_nth(5, Fr),
    WantMv = al_nth(6, Fr),
    Jblk = al_nth(7, Fr),
    Jcnt = al_nth(8, Fr),
    case (al_truthy(InTail) orelse (al_car(Vres) =:= term)) of
        true ->
            St1 = xa_air_l_open_blk_mut(ElsB, nil, nil, St),
            Ar = xa_air_l_apply_refine(ElsB, Rinfo, Env, St1),
            xa_air_l_step_cond_clause(Remcls, al_car(Ar), InTail, WantMv, Jblk, Jcnt, Rem, al_cdr(Ar));
        false ->
            Pr = xa_air_l_res_to_vars(Vres, WantMv, St),
            St1_1 = xa_air_l_close_blk(xa_air_l_jump_result(Jblk, al_car(Pr), Vres, WantMv, al_cdr(Pr)), al_cdr(Pr)),
            St2 = xa_air_l_open_blk_mut(ElsB, nil, nil, St1_1),
            Ar_1 = xa_air_l_apply_refine(ElsB, Rinfo, Env, St2),
            xa_air_l_step_cond_clause(
                Remcls,
                al_car(Ar_1),
                nil,
                WantMv,
                Jblk,
                al_wrap((Jcnt + 1)),
                Rem,
                al_cdr(Ar_1)
            )
    end.

%% Return a successful single-test clause value or continue with the remaining clauses.
% local
xa_air_l_cont_cond_1test(Vres, Fr, Rem, St) ->
    Remcls = al_nth(1, Fr),
    Env = al_nth(2, Fr),
    InTail = al_nth(3, Fr),
    WantMv = al_nth(4, Fr),
    Jblk = al_nth(5, Fr),
    Jcnt = al_nth(6, Fr),
    case (al_car(Vres) =:= term) of
        true ->
            case ((InTail =:= nil orelse InTail =:= []) andalso (Jcnt > 0)) of
                true -> xa_air_l_open_join_return(Jblk, WantMv, nil, Rem, St);
                false -> xa_air_l_cont(Vres, Rem, St)
            end;
        false ->
            Tv = al_nth(1, Vres),
            Brh = xa_air_l_fresh_blk("ch1_", St),
            Hblk = al_car(Brh),
            Brn = xa_air_l_fresh_blk("cn1_", al_cdr(Brh)),
            Nblk = al_car(Brn),
            Rc = xa_air_l_emit1("c", "b1", "h.null?", [[var, Tv]], al_cdr(Brn)),
            St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Rc), Nblk, Hblk, al_cdr(Rc)), al_cdr(Rc)),
            St2 = xa_air_l_open_blk_mut(Hblk, nil, nil, St1),
            case al_truthy(InTail) of
                true ->
                    _Th1 = St2,
                    _Th2 = xa_air_l_finish_val([ok, Tv], true, WantMv, _Th1),
                    _Th3 = al_cdr(_Th2),
                    _Th4 = xa_air_l_open_blk_mut(Nblk, nil, nil, _Th3),
                    xa_air_l_step_cond_clause(Remcls, Env, true, WantMv, Jblk, Jcnt, Rem, _Th4);
                false ->
                    Pr = xa_air_l_res_to_vars([ok, Tv], WantMv, St2),
                    _Th1_1 = xa_air_l_close_blk(xa_air_l_jump_result(Jblk, al_car(Pr), [ok, Tv], WantMv, al_cdr(Pr)), al_cdr(Pr)),
                    _Th2_1 = xa_air_l_open_blk_mut(Nblk, nil, nil, _Th1_1),
                    xa_air_l_step_cond_clause(Remcls, Env, nil, WantMv, Jblk, al_wrap((Jcnt + 1)), Rem, _Th2_1)
            end
    end.

%% Finish the last cond or case arm, opening the result join only when earlier arms reach it.
% local
xa_air_l_cont_arm_end(Tag, Vres, Fr, Rem, St) ->
    InTail = case (Tag =:= 'cond-arm-end') of
        true -> al_nth(3, Fr);
        false -> al_nth(1, Fr)
    end,
    WantMv = case (Tag =:= 'cond-arm-end') of
        true -> al_nth(4, Fr);
        false -> al_nth(2, Fr)
    end,
    Jblk = case (Tag =:= 'cond-arm-end') of
        true -> al_nth(5, Fr);
        false -> al_nth(3, Fr)
    end,
    Jcnt = case (Tag =:= 'cond-arm-end') of
        true -> al_nth(6, Fr);
        false -> al_nth(4, Fr)
    end,
    Res = case (Tag =:= 'cond-arm-end') of
        true -> al_nth(1, Fr);
        false -> Vres
    end,
    case (al_car(Res) =:= term) of
        true -> case (Jcnt =:= 0) of
            true -> xa_air_l_cont(Res, Rem, St);
            false -> xa_air_l_open_join_return(Jblk, WantMv, InTail, Rem, St)
        end;
        false -> case (Jcnt =:= 0) of
            true -> xa_air_l_return(Res, InTail, WantMv, Rem, St);
            false -> Pr = xa_air_l_res_to_vars(Res, WantMv, St),
            St1 = xa_air_l_close_blk(xa_air_l_jump_result(Jblk, al_car(Pr), Res, WantMv, al_cdr(Pr)), al_cdr(Pr)),
            xa_air_l_open_join_return(Jblk, WantMv, InTail, Rem, St1)
        end
    end.

%% Choose a case dispatch plan after the scrutinee is available, falling back to the linear chain.
% local
xa_air_l_cont_case_subj(Vres, Fr, Rem, St) ->
    Cls = al_nth(1, Fr),
    Env = al_nth(2, Fr),
    InTail = al_nth(3, Fr),
    WantMv = al_nth(4, Fr),
    Subj = al_nth(1, Vres),
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            Nr = xa_air_l_emit_nil(St),
            xa_air_l_return([ok, al_car(Nr)], InTail, WantMv, Rem, al_cdr(Nr));
        false ->
            Plan = xa_air_l_case_plan(Cls),
            case (not (Plan =:= nil orelse Plan =:= [])) of
                true -> xa_air_l_emit_case_plan(Subj, Plan, Env, InTail, WantMv, Rem, St);
                false ->
                    Brj = xa_air_l_fresh_blk("csj_", St),
                    xa_air_l_step_case_clause(Cls, Subj, Env, InTail, WantMv, al_car(Brj), 0, Rem, al_cdr(Brj))
            end
    end.

%% Join a non-tail switch arm result and advance to the remaining arms.
% local
xa_air_l_cont_switch_after_arm(Vres, Fr, Rem, St) ->
    RemArms = al_nth(1, Fr),
    DefB = al_nth(2, Fr),
    DefBody = al_nth(3, Fr),
    Env = al_nth(4, Fr),
    InTail = al_nth(5, Fr),
    WantMv = al_nth(6, Fr),
    Jblk = al_nth(7, Fr),
    Jcnt = al_nth(8, Fr),
    case (al_truthy(InTail) orelse (al_car(Vres) =:= term)) of
        true -> xa_air_l_step_sw_arm(RemArms, DefB, DefBody, Env, InTail, WantMv, Jblk, Jcnt, Rem, St);
        false ->
            Pr = xa_air_l_res_to_vars(Vres, WantMv, St),
            St1 = xa_air_l_close_blk(xa_air_l_jump_result(Jblk, al_car(Pr), Vres, WantMv, al_cdr(Pr)), al_cdr(Pr)),
            xa_air_l_step_sw_arm(RemArms, DefB, DefBody, Env, nil, WantMv, Jblk, al_wrap((Jcnt + 1)), Rem, St1)
    end.

%% Open the matching case body, supplying nil for a clause with no body.
% local
xa_air_l_cont_case_after_keys(Fr, Rem, St) ->
    HitB = al_nth(1, Fr),
    NxtB = al_nth(2, Fr),
    Body = al_nth(3, Fr),
    Remcls = al_nth(4, Fr),
    Subj = al_nth(5, Fr),
    Env = al_nth(6, Fr),
    InTail = al_nth(7, Fr),
    WantMv = al_nth(8, Fr),
    Jblk = al_nth(9, Fr),
    Jcnt = al_nth(10, Fr),
    St1 = xa_air_l_open_blk_mut(HitB, nil, nil, St),
    case (Body =:= nil orelse Body =:= []) of
        true ->
            Nr = xa_air_l_emit_nil(St1),
            xa_air_l_return(
                [ok, al_car(Nr)],
                InTail,
                WantMv,
                al_cons(['case-after-body', NxtB, Remcls, Subj, Env, InTail, WantMv, Jblk, Jcnt], Rem),
                al_cdr(Nr)
            );
        false ->
            xa_air_l_eval_seq(
                Body,
                Env,
                InTail,
                WantMv,
                al_cons(['case-after-body', NxtB, Remcls, Subj, Env, InTail, WantMv, Jblk, Jcnt], Rem),
                St1
            )
    end.

%% Join the completed case result if needed and lower the next clause.
% local
xa_air_l_cont_case_after_body(Vres, Fr, Rem, St) ->
    NxtB = al_nth(1, Fr),
    Remcls = al_nth(2, Fr),
    Subj = al_nth(3, Fr),
    Env = al_nth(4, Fr),
    InTail = al_nth(5, Fr),
    WantMv = al_nth(6, Fr),
    Jblk = al_nth(7, Fr),
    Jcnt = al_nth(8, Fr),
    case (al_truthy(InTail) orelse (al_car(Vres) =:= term)) of
        true ->
            St1 = xa_air_l_open_blk_mut(NxtB, nil, nil, St),
            xa_air_l_step_case_clause(Remcls, Subj, Env, InTail, WantMv, Jblk, Jcnt, Rem, St1);
        false ->
            Pr = xa_air_l_res_to_vars(Vres, WantMv, St),
            _Th1 = xa_air_l_close_blk(xa_air_l_jump_result(Jblk, al_car(Pr), Vres, WantMv, al_cdr(Pr)), al_cdr(Pr)),
            _Th2 = xa_air_l_open_blk_mut(NxtB, nil, nil, _Th1),
            xa_air_l_step_case_clause(Remcls, Subj, Env, nil, WantMv, Jblk, al_wrap((Jcnt + 1)), Rem, _Th2)
    end.

%% Short-circuit on nil or continue lowering the remaining conjunction operands.
% local
xa_air_l_cont_and_next(Vres, Fr, Rem, St) ->
    Todo = al_nth(1, Fr),
    Env = al_nth(2, Fr),
    InTail = al_nth(3, Fr),
    WantMv = al_nth(4, Fr),
    Jblk = al_nth(5, Fr),
    Jcnt = al_nth(6, Fr),
    case (al_car(Vres) =:= term) of
        true ->
            case (al_truthy(InTail) orelse (Jcnt =:= 0)) of
                true -> xa_air_l_cont(Vres, Rem, St);
                false -> xa_air_l_open_join_return(Jblk, WantMv, nil, Rem, St)
            end;
        false ->
            V = al_nth(1, Vres),
            Rc = xa_air_l_emit1("c", "b1", "h.null?", [[var, V]], St),
            Brf = xa_air_l_fresh_blk("af_", al_cdr(Rc)),
            Fblk = al_car(Brf),
            Brn = xa_air_l_fresh_blk("an_", al_cdr(Brf)),
            Nblk = al_car(Brn),
            St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Rc), Fblk, Nblk, al_cdr(Brn)), al_cdr(Brn)),
            St2 = xa_air_l_open_blk_mut(Fblk, nil, nil, St1),
            case al_truthy(InTail) of
                true ->
                    Fr1 = xa_air_l_finish_val([ok, V], true, WantMv, St2),
                    St3 = xa_air_l_open_blk_mut(Nblk, nil, nil, al_cdr(Fr1)),
                    case al_null(al_cdr(Todo)) of
                        true -> xa_air_l_eval(al_car(Todo), Env, true, WantMv, Rem, St3);
                        false ->
                            xa_air_l_eval(
                                al_car(Todo),
                                Env,
                                nil,
                                1,
                                al_cons(['and-next', al_cdr(Todo), Env, true, WantMv, Jblk, Jcnt], Rem),
                                St3
                            )
                    end;
                false ->
                    Pr = xa_air_l_res_to_vars([ok, V], WantMv, St2),
                    St3_1 = xa_air_l_close_blk(xa_air_l_jump_result(Jblk, al_car(Pr), [ok, V], WantMv, al_cdr(Pr)), al_cdr(Pr)),
                    St4 = xa_air_l_open_blk_mut(Nblk, nil, nil, St3_1),
                    case al_null(al_cdr(Todo)) of
                        true ->
                            xa_air_l_eval(
                                al_car(Todo),
                                Env,
                                nil,
                                WantMv,
                                al_cons(['cond-def-end', nil, WantMv, Jblk, al_wrap((Jcnt + 1))], Rem),
                                St4
                            );
                        false ->
                            xa_air_l_eval(
                                al_car(Todo),
                                Env,
                                nil,
                                1,
                                al_cons(['and-next', al_cdr(Todo), Env, nil, WantMv, Jblk, al_wrap((Jcnt + 1))], Rem),
                                St4
                            )
                    end
            end
    end.

%% Short-circuit on a non-nil value or continue lowering the remaining disjunction operands.
% local
xa_air_l_cont_or_next(Vres, Fr, Rem, St) ->
    Todo = al_nth(1, Fr),
    Env = al_nth(2, Fr),
    InTail = al_nth(3, Fr),
    WantMv = al_nth(4, Fr),
    Jblk = al_nth(5, Fr),
    Jcnt = al_nth(6, Fr),
    case (al_car(Vres) =:= term) of
        true ->
            case (al_truthy(InTail) orelse (Jcnt =:= 0)) of
                true -> xa_air_l_cont(Vres, Rem, St);
                false -> xa_air_l_open_join_return(Jblk, WantMv, nil, Rem, St)
            end;
        false ->
            V = al_nth(1, Vres),
            Rc = xa_air_l_emit1("c", "b1", "h.null?", [[var, V]], St),
            Brh = xa_air_l_fresh_blk("oh_", al_cdr(Rc)),
            Hblk = al_car(Brh),
            Brn = xa_air_l_fresh_blk("on_", al_cdr(Brh)),
            Nblk = al_car(Brn),
            St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Rc), Nblk, Hblk, al_cdr(Brn)), al_cdr(Brn)),
            St2 = xa_air_l_open_blk_mut(Hblk, nil, nil, St1),
            case al_truthy(InTail) of
                true ->
                    Fr1 = xa_air_l_finish_val([ok, V], true, WantMv, St2),
                    St3 = xa_air_l_open_blk_mut(Nblk, nil, nil, al_cdr(Fr1)),
                    case al_null(al_cdr(Todo)) of
                        true -> xa_air_l_eval(al_car(Todo), Env, true, WantMv, Rem, St3);
                        false ->
                            xa_air_l_eval(
                                al_car(Todo),
                                Env,
                                nil,
                                1,
                                al_cons(['or-next', al_cdr(Todo), Env, true, WantMv, Jblk, Jcnt], Rem),
                                St3
                            )
                    end;
                false ->
                    Pr = xa_air_l_res_to_vars([ok, V], WantMv, St2),
                    St3_1 = xa_air_l_close_blk(xa_air_l_jump_result(Jblk, al_car(Pr), [ok, V], WantMv, al_cdr(Pr)), al_cdr(Pr)),
                    St4 = xa_air_l_open_blk_mut(Nblk, nil, nil, St3_1),
                    case al_null(al_cdr(Todo)) of
                        true ->
                            xa_air_l_eval(
                                al_car(Todo),
                                Env,
                                nil,
                                WantMv,
                                al_cons(['cond-def-end', nil, WantMv, Jblk, al_wrap((Jcnt + 1))], Rem),
                                St4
                            );
                        false ->
                            xa_air_l_eval(
                                al_car(Todo),
                                Env,
                                nil,
                                1,
                                al_cons(['or-next', al_cdr(Todo), Env, nil, WantMv, Jblk, al_wrap((Jcnt + 1))], Rem),
                                St4
                            )
                    end
            end
    end.

%% Restore the enclosing arena depth and preserve results across the arena exit.
% local
xa_air_l_cont_arena_end(Vres, Fr, Rem, St) ->
    OldAd = al_nth(1, Fr),
    InTail = al_nth(2, Fr),
    WantMv = al_nth(3, Fr),
    St1 = xa_air_l_st_set_adepth(St, OldAd),
    case (al_car(Vres) =:= term) of
        true -> xa_air_l_cont(Vres, Rem, St1);
        false ->
            Vs = case (al_car(Vres) =:= ok) of
                true -> [al_nth(1, Vres)];
                false -> al_nth(1, Vres)
            end,
            Nvs = xa_list_len(Vs),
            case (Nvs =:= 0) of
                true ->
                    Nr = xa_air_l_emit_nil(St1),
                    Er = xa_air_l_emit1("ev", "val", "h.arena.exit", [[var, al_car(Nr)]], al_cdr(Nr)),
                    xa_air_l_return([mv, nil], InTail, WantMv, Rem, al_cdr(Er));
                false ->
                    Attrs = case (Nvs > 1) of
                        true -> [["catch-result-count", xa_air_l_result_count(Vres)]];
                        false -> nil
                    end,
                    Er_1 = xa_air_l_emit_mv("ev", Nvs, "h.arena.exit", xa_air_l_map_vars(Vs, nil), Attrs, St1),
                    xa_air_l_return(
                        case (Nvs =:= 1) of
                            true -> [ok, al_car(al_car(Er_1))];
                            false -> [mv, al_car(Er_1), nil, "call"]
                        end,
                        InTail,
                        WantMv,
                        Rem,
                        al_cdr(Er_1)
                    )
            end
    end.

%% Restore the enclosing handler stack and join normal completion with the catch handler results.
% local
xa_air_l_cont_catch_end(Vres, Fr, Rem, St) ->
    Hblk = al_nth(1, Fr),
    Jblk = al_nth(2, Fr),
    Bmv = al_nth(3, Fr),
    OldCs = al_nth(4, Fr),
    InTail = al_nth(5, Fr),
    WantMv = al_nth(6, Fr),
    CatchMkeys = al_nth(7, Fr),
    PreMvals = al_nth(8, Fr),
    St1 = xa_air_l_st_set_cstack(St, OldCs),
    St2 = case (al_car(Vres) =:= term) of
        true -> St1;
        false ->
            Pr = xa_air_l_res_to_vars(Vres, Bmv, St1),
            Handler = case (Bmv > 1) of
                true -> Hblk;
                false -> nil
            end,
            StEx = xa_air_l_emit_catch_exit(Handler, Vres, al_cdr(Pr)),
            Vargs = xa_air_l_map_vars(al_car(Pr), nil),
            Margs = case (CatchMkeys =:= nil orelse CatchMkeys =:= []) of
                true -> nil;
                false -> xa_air_l_mut_blk_args_keys(CatchMkeys, xa_air_l_st_mutvals(StEx), nil)
            end,
            Jargs = case (Margs =:= nil orelse Margs =:= []) of
                true -> Vargs;
                false -> xa_append_fast(Vargs, Margs)
            end,
            xa_air_l_close_blk(xa_air_mk_term("jump", [['blk-ref', Jblk, Jargs]], nil, nil), StEx)
    end,
    Hvr = xa_air_l_fresh_vals_loop("ch_", Bmv, St2, nil),
    Hpnames = al_car(Hvr),
    Hparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(Hpnames, nil), nil),
    St3 = xa_air_l_open_blk(Hblk, Hparams, ["handler"], al_cdr(Hvr)),
    Hvargs = xa_air_l_map_vars(Hpnames, nil),
    Hmargs = case (CatchMkeys =:= nil orelse CatchMkeys =:= []) of
        true -> nil;
        false -> xa_air_l_mut_blk_args_keys(CatchMkeys, PreMvals, nil)
    end,
    Hjargs = case (Hmargs =:= nil orelse Hmargs =:= []) of
        true -> Hvargs;
        false -> xa_append_fast(Hvargs, Hmargs)
    end,
    St4 = xa_air_l_close_blk(xa_air_mk_term("jump", [['blk-ref', Jblk, Hjargs]], nil, nil), St3),
    St4m = xa_air_l_st_set_mut(St4, CatchMkeys, xa_air_l_st_mutvals(St4), xa_air_l_st_mutid(St4)),
    Vr = xa_air_l_fresh_vals_loop("cr_", Bmv, St4m, nil),
    Pnames = al_car(Vr),
    Jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(Pnames, nil), nil),
    St5 = xa_air_l_open_blk_mut(Jblk, Jparams, nil, al_cdr(Vr)),
    xa_air_l_return(
        case (Bmv =:= 1) of
            true -> [ok, al_car(Pnames)];
            false -> [mv, Pnames, [["catch-result-handler", Hblk]], ["handler", Hblk]]
        end,
        InTail,
        WantMv,
        Rem,
        St5
    ).

%% Unwind to a lexical catch join or emit a dynamic return to a caller's handler.
% local
xa_air_l_cont_ret_val_done(Vres, Rem, St) ->
    Cs = xa_air_l_st_cstack(St),
    case (Cs =:= nil orelse Cs =:= []) of
        true ->
            Vs = case (al_car(Vres) =:= ok) of
                true -> [al_nth(1, Vres)];
                false -> al_nth(1, Vres)
            end,
            case (xa_list_len(Vs) > 8) of
                true -> xa_air_l_cont([err, "air-lower: h.catch-ret exceeds max 8 return values"], Rem, St);
                false ->
                    St1 = xa_air_l_close_blk(
                        xa_air_mk_term(
                            "h.catch-ret",
                            xa_air_l_map_vars(Vs, nil),
                            nil,
                            case al_null(al_nth(3, Vres)) of
                                true -> nil;
                                false -> [["catch-result-count", al_nth(3, Vres)]]
                            end
                        ),
                        St
                    ),
                    xa_air_l_cont([term], Rem, St1)
            end;
        false ->
            Cf = al_car(Cs),
            Jblk = al_nth(0, Cf),
            CatchAd = al_nth(1, Cf),
            CatchMv = al_nth(2, Cf),
            CatchMkeys = al_nth(3, Cf),
            CurAd = xa_air_l_st_adepth(St),
            UnwindCnt = al_wrap((CurAd - CatchAd)),
            Pr = xa_air_l_res_to_vars(Vres, CatchMv, St),
            Ur = xa_air_l_unwind_arenas_loop(UnwindCnt, al_car(Pr), al_cdr(Pr)),
            St1_1 = xa_air_l_emit_catch_exit(al_nth(4, Cf), Vres, al_cdr(Ur)),
            Vargs = xa_air_l_map_vars(al_car(Ur), nil),
            Margs = case (CatchMkeys =:= nil orelse CatchMkeys =:= []) of
                true -> nil;
                false -> xa_air_l_mut_blk_args_keys(CatchMkeys, xa_air_l_st_mutvals(St1_1), nil)
            end,
            Jargs = case (Margs =:= nil orelse Margs =:= []) of
                true -> Vargs;
                false -> xa_append_fast(Vargs, Margs)
            end,
            St2 = xa_air_l_close_blk(xa_air_mk_term("jump", [['blk-ref', Jblk, Jargs]], nil, nil), St1_1),
            xa_air_l_cont([term], Rem, St2)
    end.

%% Resume the top continuation frame without growing the host stack.
xa_air_l_cont(Vres, Kstk, St) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Vres, St);
        false -> case (al_car(Vres) =:= err) of
            true -> al_cons(Vres, St);
            false -> Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Tag = al_car(Fr),
            case (Tag =:= 'dbg-src') of
                true -> xa_air_l_cont(Vres, Rem, xa_dws_l_restore(St, al_nth(1, Fr)));
                false -> case ((al_car(Vres) =:= term) andalso al_truthy(xa_air_l_cont_term_pass_p(Tag))) of
                    true -> xa_air_l_cont(Vres, Rem, St);
                    false -> case (Tag =:= 'restore-mkeys') of
                        true -> St1 = xa_air_l_st_set_mut(St, al_nth(1, Fr), xa_air_l_st_mutvals(St), xa_air_l_st_mutid(St)),
                        xa_air_l_cont(Vres, Rem, St1);
                        false -> case (Tag =:= 'uniq-mark') of
                            true -> xa_air_l_cont(
                                Vres,
                                Rem,
                                case ((al_car(Vres) =:= ok) andalso is_list(al_nth(1, Vres))) of
                                    true -> xa_air_l_uniq_pend(St, al_nth(1, Vres), al_nth(1, Fr));
                                    false -> St
                                end
                            );
                            false -> case (Tag =:= seq) of
                                true -> xa_air_l_eval_seq(al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), al_nth(4, Fr), Rem, St);
                                false -> case (Tag =:= 'args-next') of
                                    true -> xa_air_l_cont_args_next(Vres, Fr, Rem, St);
                                    false -> case (Tag =:= 'thread-step') of
                                        true -> xa_air_l_cont_thread_step(Vres, Fr, Rem, St);
                                        false -> case (Tag =:= 'let-rhs') of
                                            true -> xa_air_l_cont_let_rhs(Vres, Fr, Rem, St);
                                            false -> case (Tag =:= 'letstar-rhs') of
                                                true -> xa_air_l_cont_letstar_rhs(Vres, Fr, Rem, St);
                                                false -> case (Tag =:= 'mvlet-prod') of
                                                    true -> xa_air_l_cont_mvlet_prod(Vres, Fr, Rem, St);
                                                    false -> case (Tag =:= 'setq-val') of
                                                        true -> xa_air_l_cont_setq_val(Vres, Fr, Rem, St);
                                                        false -> case (Tag =:= 'while-after-cond') of
                                                            true -> xa_air_l_cont_while_after_cond(Vres, Fr, Rem, St);
                                                            false -> case (Tag =:= 'while-after-body') of
                                                                true -> xa_air_l_cont_while_after_body(Vres, Fr, Rem, St);
                                                                false -> case (Tag =:= 'cond-swap') of
                                                                    true -> case (al_car(Vres) =:= term) of
                                                                        true -> xa_air_l_cont(Vres, Rem, St);
                                                                        false ->
                                                                            xa_air_l_cont(
                                                                                ['cond-done', al_nth(1, Vres), al_nth(3, Vres), al_nth(2, Vres), al_nth(5, Vres), al_nth(4, Vres)],
                                                                                Rem,
                                                                                St
                                                                            )
                                                                    end;
                                                                    false -> case (Tag =:= 'cond-val') of
                                                                        true -> xa_air_l_cont_cond_val(Vres, Fr, Rem, St);
                                                                        false -> case (Tag =:= 'cond-null') of
                                                                            true -> xa_air_l_cont_cond_null(Vres, Fr, Rem, St);
                                                                            false -> case (Tag =:= 'cond-plain-vec-p') of
                                                                                true -> xa_air_l_cont_cond_plain_vec_p(Vres, Fr, Rem, St);
                                                                                false -> case (Tag =:= 'cond-raw-struct-p') of
                                                                                    true -> xa_air_l_cont_cond_raw_struct_p(Vres, Fr, Rem, St);
                                                                                    false -> case (Tag =:= 'cond-cmp-l') of
                                                                                        true -> xa_air_l_cont_cond_cmp_l(Vres, Fr, Rem, St);
                                                                                        false -> case (Tag =:= 'cond-cmp-r') of
                                                                                            true -> xa_air_l_cont_cond_cmp_r(Vres, Fr, Rem, St);
                                                                                            false -> case (Tag =:= 'cond-is') of
                                                                                                true -> xa_air_l_cont_cond_is(Vres, Fr, Rem, St);
                                                                                                false -> case (Tag =:= 'cond-and-next') of
                                                                                                    true -> xa_air_l_cont_cond_and_next(Vres, Fr, Rem, St);
                                                                                                    false -> case (Tag =:= 'cond-or-next') of
                                                                                                        true -> xa_air_l_cont_cond_or_next(Vres, Fr, Rem, St);
                                                                                                        false -> case (Tag =:= 'cond-join-hf') of
                                                                                                            true -> xa_air_l_cont_cond_join_hf(Vres, Fr, Rem, St);
                                                                                                            false -> case (Tag =:= 'cond-join-ht') of
                                                                                                                true -> xa_air_l_cont_cond_join_ht(Vres, Fr, Rem, St);
                                                                                                                false -> case (Tag =:= 'cond-seq') of
                                                                                                                    true -> xa_air_l_eval_cond_body(
                                                                                                                        al_nth(1, Fr),
                                                                                                                        al_nth(2, Fr),
                                                                                                                        al_nth(3, Fr),
                                                                                                                        al_nth(4, Fr),
                                                                                                                        al_nth(5, Fr),
                                                                                                                        al_nth(6, Fr),
                                                                                                                        al_nth(7, Fr),
                                                                                                                        Rem,
                                                                                                                        St
                                                                                                                    );
                                                                                                                    false -> case (Tag =:= 'cond-env-exit') of
                                                                                                                        true -> xa_air_l_cont(
                                                                                                                            ['cond-done', nil, al_nth(2, Vres), al_nth(3, Vres), al_nth(1, Fr), al_nth(1, Fr)],
                                                                                                                            Rem,
                                                                                                                            St
                                                                                                                        );
                                                                                                                        false -> case (Tag =:= 'cond-let-rhs') of
                                                                                                                            true -> xa_air_l_cont_cond_let_rhs(Vres, Fr, Rem, St);
                                                                                                                            false -> case (Tag =:= 'cond-letstar-rhs') of
                                                                                                                                true -> xa_air_l_cont_cond_letstar_rhs(Vres, Fr, Rem, St);
                                                                                                                                false -> case (Tag =:= 'if-after-test') of
                                                                                                                                    true -> xa_air_l_cont_if_after_test(Vres, Fr, Rem, St);
                                                                                                                                    false -> case (Tag =:= 'if-after-then') of
                                                                                                                                        true -> xa_air_l_cont_if_after_then(Vres, Fr, Rem, St);
                                                                                                                                        false -> case (Tag =:= 'if-after-else') of
                                                                                                                                            true -> xa_air_l_cont_if_after_else(Vres, Fr, Rem, St);
                                                                                                                                            false -> case (Tag =:= 'cond-after-test') of
                                                                                                                                                true -> xa_air_l_cont_cond_after_test(Vres, Fr, Rem, St);
                                                                                                                                                false -> case (Tag =:= 'cond-after-body') of
                                                                                                                                                    true -> xa_air_l_cont_cond_after_body(Vres, Fr, Rem, St);
                                                                                                                                                    false -> case (Tag =:= 'cond-1test') of
                                                                                                                                                        true -> xa_air_l_cont_cond_1test(Vres, Fr, Rem, St);
                                                                                                                                                        false -> case ((Tag =:= 'cond-arm-end') orelse (Tag =:= 'cond-def-end') orelse (Tag =:= 'case-arm-end')) of
                                                                                                                                                            true -> xa_air_l_cont_arm_end(Tag, Vres, Fr, Rem, St);
                                                                                                                                                            false -> case (Tag =:= 'case-subj') of
                                                                                                                                                                true -> xa_air_l_cont_case_subj(Vres, Fr, Rem, St);
                                                                                                                                                                false -> case (Tag =:= 'switch-after-arm') of
                                                                                                                                                                    true -> xa_air_l_cont_switch_after_arm(Vres, Fr, Rem, St);
                                                                                                                                                                    false -> case (Tag =:= 'case-after-keys') of
                                                                                                                                                                        true -> xa_air_l_cont_case_after_keys(Fr, Rem, St);
                                                                                                                                                                        false -> case (Tag =:= 'case-after-body') of
                                                                                                                                                                            true -> xa_air_l_cont_case_after_body(Vres, Fr, Rem, St);
                                                                                                                                                                            false -> case (Tag =:= 'and-next') of
                                                                                                                                                                                true -> xa_air_l_cont_and_next(Vres, Fr, Rem, St);
                                                                                                                                                                                false -> case (Tag =:= 'or-next') of
                                                                                                                                                                                    true -> xa_air_l_cont_or_next(Vres, Fr, Rem, St);
                                                                                                                                                                                    false -> case (Tag =:= 'arena-end') of
                                                                                                                                                                                        true -> xa_air_l_cont_arena_end(Vres, Fr, Rem, St);
                                                                                                                                                                                        false -> case (Tag =:= 'catch-end') of
                                                                                                                                                                                            true -> xa_air_l_cont_catch_end(Vres, Fr, Rem, St);
                                                                                                                                                                                            false -> case (Tag =:= 'ret-val-done') of
                                                                                                                                                                                                true -> xa_air_l_cont_ret_val_done(Vres, Rem, St);
                                                                                                                                                                                                false -> case (Tag =:= 'sp-call') of
                                                                                                                                                                                                    true -> xa_air_opt_kb_sp_call_done(Vres, Fr, Rem, St);
                                                                                                                                                                                                    false -> case (Tag =:= 'plain-vec-p') of
                                                                                                                                                                                                        true -> xa_air_l_emit_plain_vec_p(al_nth(1, Vres), al_nth(1, Fr), al_nth(2, Fr), Rem, St);
                                                                                                                                                                                                        false -> case (Tag =:= 'raw-struct-p') of
                                                                                                                                                                                                            true -> xa_air_l_emit_raw_struct_p(
                                                                                                                                                                                                                al_nth(1, Vres),
                                                                                                                                                                                                                al_nth(1, Fr),
                                                                                                                                                                                                                al_nth(2, Fr),
                                                                                                                                                                                                                al_nth(3, Fr),
                                                                                                                                                                                                                al_nth(4, Fr),
                                                                                                                                                                                                                al_nth(5, Fr),
                                                                                                                                                                                                                Rem,
                                                                                                                                                                                                                St
                                                                                                                                                                                                            );
                                                                                                                                                                                                            false -> xa_air_l_cont([err, "air-lower: unknown continuation frame"], Rem, St)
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
                end
            end
        end
    end.

%% Upgrade `(name type)` destination specs into `(name type nil)` block-parameter triples with empty fact lists.
xa_air_l_params_add_nil_facts(Dsts, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Dsts),
            xa_air_l_params_add_nil_facts(al_cdr(Dsts), al_cons([al_nth(0, D), al_nth(1, D), nil], Acc))
    end.

%% Register a basic block's SSA parameters into the function value table (`valtbl`) and definition-order
%% list (`valord`).
xa_air_l_reg_params_vt(Params, BlkId, Valtbl, ValordRev, Vid) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> [Valtbl, ValordRev, Vid];
        false ->
            P = al_car(Params),
            Pname = al_nth(0, P),
            Pty = al_nth(1, P),
            Pfacts = al_nth(2, P),
            xa_air_l_reg_params_vt(
                al_cdr(Params),
                BlkId,
                al_put(Valtbl, Pname, [Vid, Pty, Pfacts, BlkId, -1, "param"]),
                al_cons(Pname, ValordRev),
                al_wrap((Vid + 1))
            )
    end.

%% Register an instruction's SSA destinations into the function value table and definition-order list.
xa_air_l_reg_dsts_vt(Dsts, Op, Facts, BlkId, Idx, Valtbl, ValordRev, Vid) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> [Valtbl, ValordRev, Vid];
        false ->
            D = al_car(Dsts),
            Dname = al_nth(0, D),
            Dty = al_nth(1, D),
            xa_air_l_reg_dsts_vt(
                al_cdr(Dsts),
                Op,
                Facts,
                BlkId,
                Idx,
                al_put(Valtbl, Dname, [Vid, Dty, Facts, BlkId, Idx, Op]),
                al_cons(Dname, ValordRev),
                al_wrap((Vid + 1))
            )
    end.

%% Iterate over a block's instruction vector to populate `valtbl` and `valord`, inlining the common 0-dst and
%% 1-dst cases directly without tuple allocation and walking the air-inst spine once for dsts, op and facts.
xa_air_l_reg_insts_vt(Insts, I, N, BlkId, Valtbl, ValordRev, Vid) ->
    case (I >= N) of
        true -> [Valtbl, ValordRev, Vid];
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            case (Dsts =:= nil orelse Dsts =:= []) of
                true -> xa_air_l_reg_insts_vt(Insts, al_wrap((I + 1)), N, BlkId, Valtbl, ValordRev, Vid);
                false -> Op = xa_air_inst_op(Ins),
                Facts = xa_air_inst_facts(Ins),
                case al_null(al_cdr(Dsts)) of
                    true ->
                        D = al_car(Dsts),
                        Dname = al_car(D),
                        xa_air_l_reg_insts_vt(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            BlkId,
                            al_put(Valtbl, Dname, [Vid, al_car(al_cdr(D)), Facts, BlkId, I, Op]),
                            al_cons(Dname, ValordRev),
                            al_wrap((Vid + 1))
                        );
                    false ->
                        St = xa_air_l_reg_dsts_vt(Dsts, Op, Facts, BlkId, I, Valtbl, ValordRev, Vid),
                        xa_air_l_reg_insts_vt(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            BlkId,
                            al_nth(0, St),
                            al_nth(1, St),
                            al_nth(2, St)
                        )
                end
            end
    end.

%% Drain multi-destination instruction `dsts` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`.
% local
% !unique: Valtbl: !map, Blkidx: !map
% -spec xa_air_l_build_blks_md(any(), integer(), any(), any(), integer(), any(), integer(), integer(), any(), any(), any(), map(), any(), integer(), map()) -> any().
xa_air_l_build_blks_md(RawBlks, BlkId, LhTgt, BlkAcc, CurB, Insts, I, Ni, Dsts, Iop, Ifacts, Valtbl, ValordRev, Vid, Blkidx) ->
    case (is_list(Dsts) andalso Dsts =/= []) of
        true ->
            D = al_car(Dsts),
            xa_air_l_build_blks_md(
                RawBlks,
                BlkId,
                LhTgt,
                BlkAcc,
                CurB,
                Insts,
                I,
                Ni,
                al_cdr(Dsts),
                Iop,
                Ifacts,
                al_put(Valtbl, al_car(D), [Vid, al_car(al_cdr(D)), Ifacts, CurB, al_wrap((I - 1)), Iop]),
                al_cons(al_car(D), ValordRev),
                al_wrap((Vid + 1)),
                Blkidx
            );
        false ->
            xa_air_l_build_blks_u(
                RawBlks,
                BlkId,
                LhTgt,
                BlkAcc,
                CurB,
                Insts,
                I,
                Ni,
                Valtbl,
                ValordRev,
                Vid,
                Blkidx
            )
    end.

%% Drain block parameters `bparams` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`.
% local
% !unique: Valtbl: !map, Blkidx: !map
% -spec xa_air_l_build_blks_bp(any(), integer(), any(), any(), any(), integer(), any(), integer(), map(), any(), integer(), map()) -> any().
xa_air_l_build_blks_bp(RawBlks, BlkId, LhTgt, BlkAcc, Bparams, CurB, Insts, Ni, Valtbl, ValordRev, Vid, Blkidx) ->
    case (is_list(Bparams) andalso Bparams =/= []) of
        true ->
            P = al_car(Bparams),
            xa_air_l_build_blks_bp(
                RawBlks,
                BlkId,
                LhTgt,
                BlkAcc,
                al_cdr(Bparams),
                CurB,
                Insts,
                Ni,
                al_put(Valtbl, al_car(P), [Vid, al_car(al_cdr(P)), al_nth(2, P), CurB, -1, "param"]),
                al_cons(al_car(P), ValordRev),
                al_wrap((Vid + 1)),
                Blkidx
            );
        false ->
            xa_air_l_build_blks_u(
                RawBlks,
                BlkId,
                LhTgt,
                BlkAcc,
                CurB,
                Insts,
                0,
                Ni,
                Valtbl,
                ValordRev,
                Vid,
                Blkidx
            )
    end.

%% Unified in-place `!map` builder for `xa-air-l-build-blks-loop`: 12-arg hot per-instruction loop (`(fx< i ni)` first)
%% with `bparams` and rare multi-dst split to sibling tail-recursive helpers to cut stack spills and branches.
% local
% !unique: Valtbl: !map, Blkidx: !map
% -spec xa_air_l_build_blks_u(any(), integer(), any(), any(), integer(), any(), integer(), integer(), map(), any(), integer(), map()) -> any().
xa_air_l_build_blks_u(RawBlks, BlkId, LhTgt, BlkAcc, CurB, Insts, I, Ni, Valtbl, ValordRev, Vid, Blkidx) ->
    case (I < Ni) of
        true -> Ins = al_at(Insts, I),
        Isv = (is_tuple(Ins) andalso element(1, Ins) =:= al_vec),
        Ds = case al_truthy(Isv) of
            true -> al_at(Ins, 1);
            false -> xa_air_inst_dsts(Ins)
        end,
        case (Ds =:= nil orelse Ds =:= []) of
            true ->
                xa_air_l_build_blks_u(
                    RawBlks,
                    BlkId,
                    LhTgt,
                    BlkAcc,
                    CurB,
                    Insts,
                    al_wrap((I + 1)),
                    Ni,
                    Valtbl,
                    ValordRev,
                    Vid,
                    Blkidx
                );
            false ->
                Op = case al_truthy(Isv) of
                    true -> al_at(Ins, 2);
                    false -> xa_air_inst_op(Ins)
                end,
                Facts = case al_truthy(Isv) of
                    true -> al_at(Ins, 4);
                    false -> xa_air_inst_facts(Ins)
                end,
                D0 = al_car(Ds),
                case al_null(al_cdr(Ds)) of
                    true ->
                        xa_air_l_build_blks_u(
                            RawBlks,
                            BlkId,
                            LhTgt,
                            BlkAcc,
                            CurB,
                            Insts,
                            al_wrap((I + 1)),
                            Ni,
                            al_put(Valtbl, al_car(D0), [Vid, al_car(al_cdr(D0)), Facts, CurB, I, Op]),
                            al_cons(al_car(D0), ValordRev),
                            al_wrap((Vid + 1)),
                            Blkidx
                        );
                    false ->
                        xa_air_l_build_blks_md(
                            RawBlks,
                            BlkId,
                            LhTgt,
                            BlkAcc,
                            CurB,
                            Insts,
                            al_wrap((I + 1)),
                            Ni,
                            Ds,
                            Op,
                            Facts,
                            Valtbl,
                            ValordRev,
                            Vid,
                            Blkidx
                        )
                end
        end;
        false -> case (RawBlks =:= nil orelse RawBlks =:= []) of
            true -> [lists:reverse(BlkAcc), Valtbl, lists:reverse(ValordRev), Blkidx];
            false -> Rb = al_car(RawBlks),
            R1 = case (is_list(Rb) andalso Rb =/= []) of
                true -> al_cdr(Rb);
                false -> nil
            end,
            R2 = case (is_list(R1) andalso R1 =/= []) of
                true -> al_cdr(R1);
                false -> nil
            end,
            R3 = case (is_list(R2) andalso R2 =/= []) of
                true -> al_cdr(R2);
                false -> nil
            end,
            R4 = case (is_list(R3) andalso R3 =/= []) of
                true -> al_cdr(R3);
                false -> nil
            end,
            Bname = case (is_list(Rb) andalso Rb =/= []) of
                true -> al_car(Rb);
                false -> nil
            end,
            Bps = case (is_list(R1) andalso R1 =/= []) of
                true -> al_car(R1);
                false -> nil
            end,
            InstsVec = xa_air_list_to_vec(
                case (is_list(R2) andalso R2 =/= []) of
                    true -> al_car(R2);
                    false -> nil
                end
            ),
            Term = case (is_list(R3) andalso R3 =/= []) of
                true -> al_car(R3);
                false -> nil
            end,
            Battrs0 = al_car(R4),
            Battrs = case ((not (LhTgt =:= nil orelse LhTgt =:= [])) andalso (Bname =:= LhTgt)) of
                true -> al_cons("loop-header", Battrs0);
                false -> Battrs0
            end,
            Blk = xa_air_mk_blk(BlkId, Bname, Bps, InstsVec, Term, Battrs),
            Nv = al_len(InstsVec),
            Bidx1 = al_put(Blkidx, Bname, BlkId),
            case (is_list(Bps) andalso Bps =/= []) of
                true ->
                    xa_air_l_build_blks_bp(
                        al_cdr(RawBlks),
                        al_wrap((BlkId + 1)),
                        LhTgt,
                        al_cons(Blk, BlkAcc),
                        Bps,
                        BlkId,
                        InstsVec,
                        Nv,
                        Valtbl,
                        ValordRev,
                        Vid,
                        Bidx1
                    );
                false ->
                    xa_air_l_build_blks_u(
                        al_cdr(RawBlks),
                        al_wrap((BlkId + 1)),
                        LhTgt,
                        al_cons(Blk, BlkAcc),
                        BlkId,
                        InstsVec,
                        0,
                        Nv,
                        Valtbl,
                        ValordRev,
                        Vid,
                        Bidx1
                    )
            end
        end
    end.

%% Finalize raw lowered blocks into indexed AIR block records, attaching `loop-header` where needed and
%% building `valtbl`, `valord`, and `blkidx`.
xa_air_l_build_blks_loop(RawBlks, BlkId, Loophdr, SelfTgt, BlkAcc, Valtbl, ValordRev, Vid, Blkidx) ->
    xa_air_l_build_blks_u(
        RawBlks,
        BlkId,
        case al_truthy(Loophdr) of
            true -> SelfTgt;
            false -> nil
        end,
        BlkAcc,
        BlkId,
        nil,
        0,
        0,
        case (al_len(Valtbl) =:= 0) of
            true -> #{};
            false -> xa_air_copy_to_umap(maps:keys(Valtbl), Valtbl, #{})
        end,
        ValordRev,
        Vid,
        case (al_len(Blkidx) =:= 0) of
            true -> #{};
            false -> xa_air_copy_to_umap(maps:keys(Blkidx), Blkidx, #{})
        end
    ).

%% Populate an identity lexical environment and reserved-name set from a function's SSA parameter specs.
xa_air_l_seed_param_env(Params, Env, Used) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Env, Used);
        false ->
            Nm = al_nth(0, al_car(Params)),
            xa_air_l_seed_param_env(al_cdr(Params), al_put(Env, Nm, Nm), al_put(Used, Nm, true))
    end.

%% Check whether a guard-kind list contains at least one non-nil runtime check.
xa_air_l_has_nonnil_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (not al_null(al_car(Xs))) of
            true -> true;
            false -> xa_air_l_has_nonnil_p(al_cdr(Xs))
        end
    end.

%% Emit `h.check` instructions in the entry block for each typed parameter guard, passing checked SSA
%% values into `body_0`. A descriptor with no single AIR kind (the `int` union) lowers to the same
%% short-circuiting member chain a return guard uses, trapping `type` when no member accepts the value.
xa_air_l_emit_param_guards_loop(Params, Pguards, St, ArgAcc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(lists:reverse(ArgAcc), St);
        false ->
            Pnm = al_nth(0, al_car(Params)),
            Gk = xa_air_l_gk_expand(al_car(Pguards)),
            case (Gk =:= nil orelse Gk =:= []) of
                true -> xa_air_l_emit_param_guards_loop(al_cdr(Params), al_cdr(Pguards), St, al_cons(Pnm, ArgAcc));
                false -> case is_list(Gk) of
                    true -> R = xa_air_l_emit1((Pnm ++ "_g"), "val", "h.check", [['imm-kind', Gk], [var, Pnm]], St),
                    xa_air_l_emit_param_guards_loop(
                        al_cdr(Params),
                        al_cdr(Pguards),
                        al_cdr(R),
                        al_cons(al_car(R), ArgAcc)
                    );
                    false -> R_1 = xa_air_l_emit_one_retguard_nonopt(Pnm, Gk, St),
                    xa_air_l_emit_param_guards_loop(
                        al_cdr(Params),
                        al_cdr(Pguards),
                        al_cdr(R_1),
                        al_cons(al_car(R_1), ArgAcc)
                    )
                end
            end
    end.

%% Map original parameter names to post-guard `body_0` SSA parameter names and construct `body_0`'s
%% block-parameter specs.
xa_air_l_bind_body_params_loop(Params, Bnames, Env, BparamsAcc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Env, lists:reverse(BparamsAcc));
        false ->
            Pnm = al_nth(0, al_car(Params)),
            Bnm = al_car(Bnames),
            xa_air_l_bind_body_params_loop(
                al_cdr(Params),
                al_cdr(Bnames),
                xa_sb_put(Pnm, Bnm, Env),
                al_cons([Bnm, "val", nil], BparamsAcc)
            )
    end.

%% True when some parameter carries an imported `f64` fact (a closed-world elided guard); such a function keeps a
%% separate `body_0` self-tail-call header so the loop-carried f64 stays an unboxable block parameter.
xa_air_l_params_have_facts_p(Params) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_v_in_list_p(["kind", "f64"], al_nth(2, al_car(Params)))) of
            true -> true;
            false -> xa_air_l_params_have_facts_p(al_cdr(Params))
        end
    end.

%% Copy each function parameter's imported facts (closed-world elided guards) onto the matching `body_0` parameter.
xa_air_l_copy_param_facts(Bparams, Params, Acc) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bp = al_car(Bparams),
            Pf = case (is_list(Params) andalso Params =/= []) of
                true -> al_nth(2, al_car(Params));
                false -> nil
            end,
            xa_air_l_copy_param_facts(
                al_cdr(Bparams),
                case (is_list(Params) andalso Params =/= []) of
                    true -> al_cdr(Params);
                    false -> nil
                end,
                al_cons(case (Pf =:= nil orelse Pf =:= []) of
                    true -> Bp;
                    false -> [al_nth(0, Bp), al_nth(1, Bp), Pf]
                end, Acc)
            )
    end.

%% Parameter specs with each raw-`f64` position (per `ptys`) retyped `f64` (facts dropped: the value is raw).
xa_air_l_rcc_param_specs(Params, Ptys, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            xa_air_l_rcc_param_specs(
                al_cdr(Params),
                case (is_list(Ptys) andalso Ptys =/= []) of
                    true -> al_cdr(Ptys);
                    false -> nil
                end,
                al_cons(case ((is_list(Ptys) andalso Ptys =/= []) andalso (al_car(Ptys) =:= "f64")) of
                    true -> [al_nth(0, P), "f64", nil];
                    false -> P
                end, Acc)
            )
    end.

%% `body_0` parameter specs under the original `bp_*` names (the bound names differ for raw positions).
xa_air_l_rcc_bp_specs(Bpnames, Bspecs, Acc) ->
    case (Bpnames =:= nil orelse Bpnames =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_l_rcc_bp_specs(
                al_cdr(Bpnames),
                case (is_list(Bspecs) andalso Bspecs =/= []) of
                    true -> al_cdr(Bspecs);
                    false -> nil
                end,
                al_cons([
                    al_car(Bpnames),
                    "val",
                    case (is_list(Bspecs) andalso Bspecs =/= []) of
                        true -> al_nth(2, al_car(Bspecs));
                        false -> nil
                    end
                ], Acc)
            )
    end.

%% Names the body binds to `body_0` parameters: a fresh `pb_*` box name for each raw-`f64` position, else the
%% parameter itself. Returns `(names . st)`.
xa_air_l_rcc_box_names(Bpnames, Ptys, St, Acc) ->
    case (Bpnames =:= nil orelse Bpnames =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false -> case ((is_list(Ptys) andalso Ptys =/= []) andalso (al_car(Ptys) =:= "f64")) of
            true -> R = xa_air_l_fresh_val("pb_", St),
            xa_air_l_rcc_box_names(al_cdr(Bpnames), al_cdr(Ptys), al_cdr(R), al_cons(al_car(R), Acc));
            false -> xa_air_l_rcc_box_names(
                al_cdr(Bpnames),
                case (is_list(Ptys) andalso Ptys =/= []) of
                    true -> al_cdr(Ptys);
                    false -> nil
                end,
                St,
                al_cons(al_car(Bpnames), Acc)
            )
        end
    end.

%% Box each raw-`f64` `body_0` parameter into its bound name at the top of `body_0` (a known boxed f64).
xa_air_l_rcc_emit_boxes(Bpnames, Bxnames, Ptys, St) ->
    case (Bpnames =:= nil orelse Bpnames =:= []) of
        true -> St;
        false -> case ((is_list(Ptys) andalso Ptys =/= []) andalso (al_car(Ptys) =:= "f64")) of
            true -> xa_air_l_rcc_emit_boxes(
                al_cdr(Bpnames),
                al_cdr(Bxnames),
                al_cdr(Ptys),
                xa_air_l_emit_inst(
                    xa_air_mk_inst(
                        [[al_car(Bxnames), "val"]],
                        "h.f64.box",
                        [[var, al_car(Bpnames)]],
                        [["kind", "f64"]],
                        nil,
                        nil
                    ),
                    St
                )
            );
            false -> xa_air_l_rcc_emit_boxes(
                al_cdr(Bpnames),
                al_cdr(Bxnames),
                case (is_list(Ptys) andalso Ptys =/= []) of
                    true -> al_cdr(Ptys);
                    false -> nil
                end,
                St
            )
        end
    end.

%% Convert call arguments to a callee's representations: `h.f64.unbox` each raw-`f64` position. Returns
%% `(arg-operands . st)`.
xa_air_l_rcc_conv_args(Vnames, Ptys, St, Acc) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false -> case ((is_list(Ptys) andalso Ptys =/= []) andalso (al_car(Ptys) =:= "f64")) of
            true -> R = xa_air_l_emit1("ua", "f64", "h.f64.unbox", [[var, al_car(Vnames)]], St),
            xa_air_l_rcc_conv_args(al_cdr(Vnames), al_cdr(Ptys), al_cdr(R), al_cons([var, al_car(R)], Acc));
            false -> xa_air_l_rcc_conv_args(
                al_cdr(Vnames),
                case (is_list(Ptys) andalso Ptys =/= []) of
                    true -> al_cdr(Ptys);
                    false -> nil
                end,
                St,
                al_cons([var, al_car(Vnames)], Acc)
            )
        end
    end.

%% Return representation of the function being lowered ("f64" for a raw `f64` return, else "val").
xa_air_l_rcc_cur_rty(St) ->
    Rcc = xa_air_l_rcc_of(xa_air_l_st_fn(St), xa_air_l_st_fnsigs(St)),
    case (Rcc =:= nil orelse Rcc =:= []) of
        true -> "val";
        false -> al_cdr(Rcc)
    end.

%% Populate reserved SSA parameter-name set using in-place `!map` without allocating an unused identity env map.
% local
% !unique: Used: !map, -> !map
% -spec xa_air_l_seed_param_used(any(), map()) -> map().
xa_air_l_seed_param_used(Params, Used) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Used;
        false -> xa_air_l_seed_param_used(al_cdr(Params), al_put(Used, al_car(al_car(Params)), true))
    end.

%% Lower one top-level function definition into a complete AIR-H function record, including parameter
%% guards, body lowering, and block finalization.
xa_air_l_lower_def(DefItem, St) ->
    Fname = al_nth(0, DefItem),
    Params = al_nth(1, DefItem),
    Retcnt = al_nth(2, DefItem),
    Caps = al_nth(3, DefItem),
    Body = al_nth(4, DefItem),
    IsMain = al_nth(5, DefItem),
    Pguards = al_nth(6, DefItem),
    Rguards = al_nth(7, DefItem),
    RawPnames = al_nth(9, DefItem),
    Dlen = xa_list_len(DefItem),
    Plen = xa_list_len(Params),
    FbipPnames = case (Dlen > 10) of
        true -> al_nth(10, DefItem);
        false -> nil
    end,
    Kst = case (Dlen > 11) of
        true -> al_nth(11, DefItem);
        false -> nil
    end,
    case (Plen > 1030) of
        true -> al_cons(xa_air_err(("air-lower: Too many function parameters (max 1030) in " ++ Fname)), St);
        false -> case (Retcnt > 8) of
            true -> al_cons(xa_air_err("values: more than 8 return values not supported"), St);
            false -> Rcc = xa_air_l_rcc_of(Fname, xa_air_l_st_fnsigs(St)),
            Ptys = case (Rcc =:= nil orelse Rcc =:= []) of
                true -> nil;
                false -> al_car(Rcc)
            end,
            RawP = xa_air_l_rcc_any_f64_p(Ptys),
            Eparams = case al_truthy(RawP) of
                true -> xa_air_l_rcc_param_specs(Params, Ptys, nil);
                false -> Params
            end,
            HasPguards = xa_air_l_has_nonnil_p(Pguards),
            UseBody0 = case HasPguards of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case RawP of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_air_l_params_have_facts_p(Params)
                    end
            end,
            SelfTgt = case al_truthy(UseBody0) of
                true -> "body_0";
                false -> "entry"
            end,
            Sqm = maps:get(0, xa_air_l_st_fnsigs(St), nil),
            Sqh = case is_map(Sqm) of
                true -> xa_sb_get_val(Fname, Sqm);
                false -> nil
            end,
            Sq = case (Sqh =:= true) of
                true -> nil;
                false -> case (not (Sqh =:= nil orelse Sqh =:= [])) of
                    true -> Sqh;
                    false -> xa_air_l_scan_setq_names(Body)
                end
            end,
            Root = xa_air_l_dual_root(Fname, xa_air_l_st_fnsigs(St)),
            S1 = xa_air_l_s1_plan(Root, Body, Params, RawPnames, Ptys, Sq, IsMain),
            Used0 = xa_air_l_seed_param_used(Params, #{}),
            St0 = xa_air_l_st_reset_fn(
                St,
                Fname,
                Plen,
                Retcnt,
                Used0,
                Caps,
                Rguards,
                SelfTgt,
                case al_truthy(HasPguards) of
                    true -> Pguards;
                    false -> nil
                end
            ),
            St0b = xa_air_l_st_set_opts(St0, xa_air_l_st_pureclop(St0), IsMain, Sq, Root),
            St0a = case (Dlen > 13) of
                true -> xa_air_l_st_set_dbg(St0b, al_nth(13, DefItem));
                false -> St0b
            end,
            StEnt = xa_air_l_open_blk("entry", Eparams, nil, St0a),
            Prep = case (not al_truthy(UseBody0)) of
                true ->
                    Eu = xa_air_l_seed_param_env_mut(Params, RawPnames, #{}, Used0, StEnt),
                    al_cons(al_nth(0, Eu), al_nth(2, Eu));
                false ->
                    Gr = xa_air_l_emit_param_guards_loop(Params, Pguards, StEnt, nil),
                    Gvars = al_car(Gr),
                    St1 = xa_air_l_close_blk(
                        xa_air_mk_term("jump", [['blk-ref', "body_0", xa_air_l_map_vars(Gvars, nil)]], nil, nil),
                        al_cdr(Gr)
                    ),
                    Bvr = xa_air_l_fresh_vals_loop("bp_", Plen, St1, nil),
                    Bpnames = al_car(Bvr),
                    Bxr = case al_truthy(RawP) of
                        true -> xa_air_l_rcc_box_names(Bpnames, Ptys, al_cdr(Bvr), nil);
                        false -> al_cons(Bpnames, al_cdr(Bvr))
                    end,
                    St2 = al_cdr(Bxr),
                    Bb = xa_air_l_bind_body_params_mut(RawPnames, al_car(Bxr), #{}, nil, St2),
                    Bspecs = xa_air_l_copy_param_facts(al_nth(1, Bb), Params, nil),
                    St3 = xa_air_l_open_blk(
                        "body_0",
                        case al_truthy(RawP) of
                            true -> xa_air_l_rcc_param_specs(xa_air_l_rcc_bp_specs(Bpnames, Bspecs, nil), Ptys, nil);
                            false -> Bspecs
                        end,
                        nil,
                        al_nth(2, Bb)
                    ),
                    St4 = case al_truthy(RawP) of
                        true -> xa_air_l_rcc_emit_boxes(Bpnames, al_car(Bxr), Ptys, St3);
                        false -> St3
                    end,
                    al_cons(al_nth(0, Bb), St4)
            end,
            StBody = case ((FbipPnames =:= nil orelse FbipPnames =:= []) andalso (Kst =:= nil orelse Kst =:= [])) of
                true -> al_cdr(Prep);
                false ->
                    Env0 = al_car(Prep),
                    Rm = case al_null(al_nth(0, FbipPnames)) of
                        true -> nil;
                        false -> xa_air_l_fbip_bind_map(al_nth(0, FbipPnames), Env0, #{})
                    end,
                    Mm = case al_null(al_nth(1, FbipPnames)) of
                        true -> nil;
                        false -> xa_air_l_fbip_bind_map(al_nth(1, FbipPnames), Env0, #{})
                    end,
                    Km = case (Kst =:= nil orelse Kst =:= []) of
                        true -> nil;
                        false -> xa_air_l_known_struct_map(Kst, Env0, #{})
                    end,
                    Um = case (Kst =:= nil orelse Kst =:= []) of
                        true -> nil;
                        false -> xa_air_l_uniq_param_map(Kst, Env0, #{})
                    end,
                    xa_air_l_st_set_fbip(al_cdr(Prep), [Rm, Mm, Km, Um, nil, xa_air_l_nth_or_nil(FbipPnames, 2)])
            end,
            Res = xa_air_l_eval_seq(
                case (S1 =:= nil orelse S1 =:= []) of
                    true -> Body;
                    false -> al_car(S1)
                end,
                al_car(Prep),
                true,
                xa_air_l_retcnt_capacity(Retcnt),
                nil,
                case (S1 =:= nil orelse S1 =:= []) of
                    true -> StBody;
                    false -> xa_air_l_st_set_self1(StBody, al_cdr(S1))
                end
            ),
            Vres = al_car(Res),
            St2_1 = al_cdr(Res),
            case (al_car(Vres) =:= err) of
                true -> al_cons(xa_air_err(al_nth(1, Vres)), St2_1);
                false ->
                    RawBlks = xa_air_l_s1_mark_hdr(lists:reverse(xa_air_l_st_fblks(St2_1)), xa_air_l_st_self1(St2_1)),
                    Bi = xa_air_l_build_blks_loop(RawBlks, 0, xa_air_l_st_loophdr(St2_1), SelfTgt, nil, #{}, nil, 0, #{}),
                    Rets = case ((not (Rcc =:= nil orelse Rcc =:= [])) andalso (al_cdr(Rcc) =:= "f64")) of
                        true -> ["f64"];
                        false -> xa_air_l_n_vals(xa_air_l_retcnt_capacity(Retcnt), nil)
                    end,
                    FinalCaps = case al_truthy(IsMain) of
                        true -> xa_air_l_st_rcaps(St2_1);
                        false -> Caps
                    end,
                    Fn = xa_air_mk_fn(
                        Fname,
                        Eparams,
                        Rets,
                        0,
                        FinalCaps,
                        xa_air_list_to_vec(al_nth(0, Bi)),
                        al_nth(1, Bi),
                        al_nth(2, Bi),
                        al_nth(3, Bi),
                        xa_dws_l_attach_locals(
                            St2_1,
                            xa_air_w13b_def_attrs(Fname, xa_air_l_st_fnsigs(St), xa_air_l_def_fn_attrs(DefItem, Retcnt))
                        )
                    ),
                    al_cons(xa_air_ok(Fn), St2_1)
            end
        end
    end.

%% Function attributes of a lowered definition: `var-results` for a callee-forwarded return arity, and `loop-opt`
%% (plus `no-loop-vec` for a `'no-vec` mark, `acr-preempt` under preemptive ACR) when `-O2` marked field 14.
xa_air_l_def_fn_attrs(DefItem, Retcnt) ->
    Tag = case (xa_list_len(DefItem) > 14) of
        true -> al_nth(14, DefItem);
        false -> nil
    end,
    Fast = ((is_list(Tag) andalso Tag =/= []) andalso (al_car(Tag) =:= 'fp-contract-fast')),
    Lo1 = case al_truthy(Fast) of
        true -> al_cdr(Tag);
        false -> Tag
    end,
    Sz = ((is_list(Lo1) andalso Lo1 =/= []) andalso (al_car(Lo1) =:= size)),
    Lo = case al_truthy(Sz) of
        true -> al_cdr(Lo1);
        false -> Lo1
    end,
    A0 = case (Lo =:= 'no-vec') of
        true -> ["loop-opt", "no-loop-vec"];
        false -> case (Lo =:= 'acr-preempt') of
            true -> ["loop-opt", "acr-preempt"];
            false -> case (not (Lo =:= nil orelse Lo =:= [])) of
                true -> ["loop-opt"];
                false -> nil
            end
        end
    end,
    A1 = case al_truthy(Sz) of
        true -> al_cons("opt-size", A0);
        false -> A0
    end,
    A = case al_truthy(Fast) of
        true -> al_cons("fp-contract-fast", A1);
        false -> A1
    end,
    case (Retcnt < 0) of
        true -> al_cons("var-results", A);
        false -> A
    end.

%% Lower all top-level module definitions in order, appending any lifted lambda functions and finalized
%% module data entries.
xa_air_l_lower_defs_loop(Defs, St, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true ->
            Lifted = lists:reverse(xa_air_l_st_lifted(St)),
            AllFns = xa_append_fast(lists:reverse(Acc), Lifted),
            xa_air_ok(al_cons(AllFns, lists:reverse(xa_air_l_st_datarev(St))));
        false ->
            R = xa_air_l_lower_def(al_car(Defs), St),
            Fres = al_car(R),
            St1 = al_cdr(R),
            case al_truthy(xa_air_err_p(Fres)) of
                true -> Fres;
                false -> xa_air_l_lower_defs_loop(al_cdr(Defs), St1, al_cons(al_cdr(Fres), Acc))
            end
    end.

%% True for the failure arm every synthesized parameter guard ends in.
xa_air_l_s1_err_p(E) ->
    (E =:= ['__xa_b_error', "Runtime type error\n"]).

%% Push the initializer of each `(name init)` binding of a synthesized guard `let` onto worklist `stk`.
xa_air_l_s1_push_binds(Bs, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Bs)) andalso al_pairp(al_cdr(al_car(Bs)))) of
            true -> xa_air_l_s1_push_binds(al_cdr(Bs), al_cons(al_nth(1, al_car(Bs)), Stk));
            false -> xa_air_l_s1_push_binds(al_cdr(Bs), Stk)
        end
    end.

%% True when every call head in the guard expressions of worklist `stk` is a synthesized guard operator (a
%% `xa-air-l-cmod-guard-reserved-names` entry other than `__xa_b_error`, or a unit record predicate `__xa_recg_*`), so the
%% guards are pure tests of their operands that may be skipped for unchanged operands.
xa_air_l_s1_pure_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xa_air_l_s1_pure_p(al_cdr(Stk));
            false -> E = al_car(Stk),
            Hd = al_car(E),
            Hn = case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                true -> al_str(Hd);
                false -> ""
            end,
            case (not al_truthy(xa_air_proper_list_p(E))) of
                true -> nil;
                false -> case (Hn =:= "quote") of
                    true -> xa_air_l_s1_pure_p(al_cdr(Stk));
                    false -> case (Hn =:= "let") of
                        true -> case al_pairp(al_cdr(E)) of
                            true -> xa_air_l_s1_pure_p(xa_air_l_s1_push_binds(al_nth(1, E), xa_append_fast(al_cdr(al_cdr(E)), al_cdr(Stk))));
                            false -> nil
                        end;
                        false -> case ((Hn =:= "") orelse (Hn =:= "__xa_b_error")) of
                            true -> nil;
                            false -> case (al_truthy(xa_air_l_cmod_in_str_list_p(Hn, xa_air_l_cmod_guard_reserved_names())) orelse
                                ((al_len(Hn) > 10) andalso (al_sub(Hn, 0, 10) =:= "__xa_recg_"))) of
                                true -> xa_air_l_s1_pure_p(xa_append_fast(al_cdr(E), al_cdr(Stk)));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when symbol `sym` occurs anywhere in the trees of worklist `stk`.
xa_air_l_s1_mentions_p(Stk, Sym) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (al_car(Stk) =:= Sym) of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_air_l_s1_mentions_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Sym);
                false -> xa_air_l_s1_mentions_p(al_cdr(Stk), Sym)
            end
        end
    end.

%% Peel the synthesized guard chain off a body form: `(guards-outermost-first . core)`.
xa_air_l_s1_peel(E, Acc) ->
    case ((is_list(E) andalso E =/= []) andalso
        al_truthy(xa_air_proper_list_p(E)) andalso
        (xa_list_len(E) =:= 4) andalso
        (al_car(E) =:= 'if') andalso
        al_truthy(xa_air_l_s1_err_p(al_nth(3, E)))) of
        true -> xa_air_l_s1_peel(al_nth(2, E), al_cons(al_nth(1, E), Acc));
        false -> al_cons(lists:reverse(Acc), E)
    end.

%% Rewrap guards (innermost first) around `core` exactly as the parameter guard synthesis nests them.
xa_air_l_s1_wrap(Rgs, Core) ->
    case (Rgs =:= nil orelse Rgs =:= []) of
        true -> Core;
        false -> xa_air_l_s1_wrap(al_cdr(Rgs), ['if', al_car(Rgs), Core, ['__xa_b_error', "Runtime type error\n"]])
    end.

%% Per-parameter flags: the parameter's name occurs in some guard.
xa_air_l_s1_mask(Names, Gs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_s1_mask(al_cdr(Names), Gs, al_cons(xa_air_l_s1_mentions_p(Gs, al_sym(al_car(Names))), Acc))
    end.

%% Elements of `xs` at the positions `mask` leaves unset (`xs` may be shorter: missing elements read as nil).
xa_air_l_s1_pick(Xs, Mask, Acc) ->
    case (Mask =:= nil orelse Mask =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(al_car(Mask)) of
            true -> xa_air_l_s1_pick(
                case (is_list(Xs) andalso Xs =/= []) of
                    true -> al_cdr(Xs);
                    false -> nil
                end,
                al_cdr(Mask),
                Acc
            );
            false -> xa_air_l_s1_pick(
                case (is_list(Xs) andalso Xs =/= []) of
                    true -> al_cdr(Xs);
                    false -> nil
                end,
                al_cdr(Mask),
                al_cons(case (is_list(Xs) andalso Xs =/= []) of
                    true -> al_car(Xs);
                    false -> nil
                end, Acc)
            )
        end
    end.

%% Source names of a definition's parameters (the environment keys): the raw names when complete, else the SSA names.
xa_air_l_s1_names(Params, RawPnames) ->
    case ((is_list(RawPnames) andalso RawPnames =/= []) andalso
        (xa_list_len(RawPnames) =:= xa_list_len(Params))) of
        true -> RawPnames;
        false -> xa_air_l_s1_col(Params, 0, nil)
    end.

%% Column `i` of a list of parameter specs `(name type facts)` (nil where absent).
xa_air_l_s1_col(Ps, I, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_s1_col(al_cdr(Ps), I, al_cons(xa_air_l_nth_or_nil(al_car(Ps), I), Acc))
    end.

%% Self-tail guard-bypass plan of a definition, or nil: `(new-body . plan)`, where the new body is the guard chain around
%% `(__xa_self_hdr core)` and the plan is `(self1 gmask names ptys pfacts label gvals used)` with the header label, the
%% guarded SSA values and the use flag filled in during lowering. Needs a single-form guarded body that mentions the
%% definition's name, pure guards, and no `__xa_setq` (no threaded mutable variables).
xa_air_l_s1_plan(Fname, Body, Params, RawPnames, Ptys, Sq, IsMain) ->
    case (al_truthy(IsMain) orelse
        (not ((Sq =:= nil orelse Sq =:= []) orelse (al_len(Sq) =:= 0))) orelse
        (not (is_list(Body) andalso Body =/= [])) orelse
        (not al_null(al_cdr(Body)))) of
        true -> nil;
        false ->
            Pc = xa_air_l_s1_peel(al_car(Body), nil),
            Gs = al_car(Pc),
            Names = xa_air_l_s1_names(Params, RawPnames),
            Gmask = case (Gs =:= nil orelse Gs =:= []) of
                true -> nil;
                false -> xa_air_l_s1_mask(Names, Gs, nil)
            end,
            case ((Gs =:= nil orelse Gs =:= []) orelse
                (not al_truthy(xa_air_l_has_nonnil_p(Gmask))) orelse
                (not al_truthy(xa_air_l_s1_pure_p(Gs))) orelse
                (not al_truthy(xa_air_l_s1_mentions_p([al_cdr(Pc)], al_sym(Fname))))) of
                true -> nil;
                false -> [[xa_air_l_s1_wrap(lists:reverse(Gs), ['__xa_self_hdr', al_cdr(Pc)])] | [self1, Gmask, Names, Ptys, xa_air_l_s1_col(Params, 2, nil), nil, nil, nil]]
            end
    end.

%% SSA values the environment binds to `names`, or `'bad` when one is unbound or a mutable cell.
xa_air_l_s1_env_vals(Names, Env, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = xa_sb_get_val(al_car(Names), Env),
            case is_list(V) of
                true -> xa_air_l_s1_env_vals(al_cdr(Names), Env, al_cons(V, Acc));
                false -> bad
            end
    end.

%% `s1_*` block parameter specs: raw `f64` positions typed `f64`, the others `val` with the parameter's imported facts.
xa_air_l_s1_specs(Names, Ptys, Facts, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_l_s1_specs(
                al_cdr(Names),
                case (is_list(Ptys) andalso Ptys =/= []) of
                    true -> al_cdr(Ptys);
                    false -> nil
                end,
                case (is_list(Facts) andalso Facts =/= []) of
                    true -> al_cdr(Facts);
                    false -> nil
                end,
                al_cons(case ((is_list(Ptys) andalso Ptys =/= []) andalso (al_car(Ptys) =:= "f64")) of
                    true -> [al_car(Names), "f64", nil];
                    false ->
                        [
                            al_car(Names),
                            "val",
                            case (is_list(Facts) andalso Facts =/= []) of
                                true -> al_car(Facts);
                                false -> nil
                            end
                        ]
                end, Acc)
            )
    end.

%% Carry the known-struct entries of SSA value `v` (`xa-air-l-known-struct-map`) onto `nv`.
xa_air_l_s1_km_copy(V, Nv, St) ->
    Km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(St), 2),
    Hit = case (Km =:= nil orelse Km =:= []) of
        true -> nil;
        false -> xa_sb_get_val(V, Km)
    end,
    xa_vlin_sv_copy_vs(
        V,
        Nv,
        xa_air_l_sacc_copy(
            V,
            Nv,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> St;
                false -> xa_air_l_st_set_fbip_at(St, 2, xa_sb_put(Nv, Hit, Km))
            end
        )
    ).

%% Carry every ownership and known-struct fact of the unguarded parameters' incoming values onto the header's values:
%% the header receives exactly the values `body_0` receives (the same calls feed both), so the facts hold there too.
xa_air_l_s1_own_copy(Names, Olds, News, St) ->
    case ((Names =:= nil orelse Names =:= []) orelse
        (Olds =:= nil orelse Olds =:= []) orelse
        (News =:= nil orelse News =:= [])) of
        true -> St;
        false ->
            xa_air_l_s1_own_copy(
                al_cdr(Names),
                al_cdr(Olds),
                al_cdr(News),
                xa_air_l_s1_km_copy(
                    al_car(Olds),
                    al_car(News),
                    xa_air_l_refine_own_copy(al_car(Names), al_car(Olds), al_car(News), St)
                )
            )
    end.

%% Environment with each name rebound to its new SSA value.
xa_air_l_s1_rebind(Names, News, Env) ->
    case ((Names =:= nil orelse Names =:= []) orelse (News =:= nil orelse News =:= [])) of
        true -> Env;
        false -> xa_air_l_s1_rebind(al_cdr(Names), al_cdr(News), xa_sb_put(al_car(Names), al_car(News), Env))
    end.

%% Lower the `(__xa_self_hdr core)` marker: jump to a fresh `s1_*` header taking the unguarded parameters (raw `f64` ones
%% unboxed, as `body_0` takes them), rebind those, record the guarded parameters' SSA values in the plan, and lower `core`
%% in tail position there. Without an installed plan, outside a constant-stack tail position, or for a second marker,
%% `core` lowers in place.
xa_air_l_s1_open(X, Env, InTail, WantMv, Kstk, St) ->
    Plan = xa_air_l_st_self1(St),
    Vals = case (Plan =:= nil orelse Plan =:= []) of
        true -> bad;
        false -> xa_air_l_s1_env_vals(al_nth(2, Plan), Env, nil)
    end,
    case ((Vals =:= bad) orelse
        (not al_truthy(InTail)) orelse
        (xa_air_l_st_adepth(St) > 0) orelse
        (not al_null(xa_air_l_st_cstack(St))) orelse
        (not al_null(al_nth(5, Plan)))) of
        true -> xa_air_l_eval(X, Env, InTail, WantMv, Kstk, St);
        false ->
            Gm = al_nth(1, Plan),
            Ngv = xa_air_l_s1_pick(Vals, Gm, nil),
            Ngt = xa_air_l_s1_pick(al_nth(3, Plan), Gm, nil),
            Ngn = xa_air_l_s1_pick(al_nth(2, Plan), Gm, nil),
            Cr = xa_air_l_rcc_conv_args(Ngv, Ngt, St, nil),
            Br = xa_air_l_fresh_blk("s1_", al_cdr(Cr)),
            St1 = xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', al_car(Br), al_car(Cr)]], nil, nil),
                al_cdr(Br)
            ),
            Pr = xa_air_l_fresh_vals_loop("s1p_", xa_list_len(Ngv), St1, nil),
            Bxr = xa_air_l_rcc_box_names(al_car(Pr), Ngt, al_cdr(Pr), nil),
            St2 = xa_air_l_open_blk(
                al_car(Br),
                xa_air_l_s1_specs(al_car(Pr), Ngt, xa_air_l_s1_pick(al_nth(4, Plan), Gm, nil), nil),
                nil,
                al_cdr(Bxr)
            ),
            St3 = xa_air_l_s1_own_copy(
                Ngn,
                Ngv,
                al_car(Bxr),
                xa_air_l_rcc_emit_boxes(al_car(Pr), al_car(Bxr), Ngt, St2)
            ),
            Gvals = xa_air_l_s1_pick_set(Vals, Gm, nil),
            xa_air_l_eval(
                X,
                xa_air_l_s1_rebind(Ngn, al_car(Bxr), Env),
                InTail,
                WantMv,
                Kstk,
                xa_air_l_st_set_self1(
                    St3,
                    [self1, Gm, al_nth(2, Plan), al_nth(3, Plan), al_nth(4, Plan), al_car(Br), Gvals, nil]
                )
            )
    end.

%% Elements of `xs` at the positions `mask` sets, nil at the others.
xa_air_l_s1_pick_set(Xs, Mask, Acc) ->
    case (Mask =:= nil orelse Mask =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_l_s1_pick_set(
                case (is_list(Xs) andalso Xs =/= []) of
                    true -> al_cdr(Xs);
                    false -> nil
                end,
                al_cdr(Mask),
                al_cons(case (al_truthy(al_car(Mask)) andalso (is_list(Xs) andalso Xs =/= [])) of
                    true -> al_car(Xs);
                    false -> nil
                end, Acc)
            )
    end.

%% True when the argument SSA names `vnames` repeat the recorded guarded values at every guarded position.
xa_air_l_s1_verbatim_p(Vnames, Gvals, Mask) ->
    case (Mask =:= nil orelse Mask =:= []) of
        true -> true;
        false -> case (not (is_list(Vnames) andalso Vnames =/= [])) of
            true -> nil;
            false -> case (al_truthy(al_car(Mask)) andalso
                (not (is_list(al_car(Vnames)) andalso (al_car(Vnames) =:= al_car(Gvals))))) of
                true -> nil;
                false -> xa_air_l_s1_verbatim_p(
                    al_cdr(Vnames),
                    case (is_list(Gvals) andalso Gvals =/= []) of
                        true -> al_cdr(Gvals);
                        false -> nil
                    end,
                    al_cdr(Mask)
                )
            end
        end
    end.

%% Close a self tail call: a jump to the plan's `s1_*` header with only the unguarded (converted) arguments when every
%% guarded argument is the value that passed the guards, else the ordinary back edge to `self-tgt` with all arguments.
xa_air_l_s1_self_jump(Vnames, Cvargs, SelfTgt, St) ->
    Plan = xa_air_l_st_self1(St),
    case ((not (Plan =:= nil orelse Plan =:= [])) andalso
        is_list(al_nth(5, Plan)) andalso
        al_truthy(xa_air_l_s1_verbatim_p(Vnames, al_nth(6, Plan), al_nth(1, Plan)))) of
        true ->
            xa_air_l_close_blk(
                xa_air_mk_term(
                    "jump",
                    [['blk-ref', al_nth(5, Plan), xa_air_l_s1_pick(Cvargs, al_nth(1, Plan), nil)]],
                    nil,
                    nil
                ),
                xa_air_l_st_set_self1(St, xa_append_fast(xa_air_l_cw_first_n(Plan, 7, nil), [true]))
            );
        false ->
            xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', SelfTgt, Cvargs]], nil, nil),
                xa_air_l_st_set_loophdr(St)
            )
    end.

%% Raw blocks with `loop-header` added to the plan's `s1_*` header once some self tail call jumped to it.
xa_air_l_s1_mark_hdr(RawBlks, Plan) ->
    case ((Plan =:= nil orelse Plan =:= []) orelse (not al_truthy(al_nth(7, Plan)))) of
        true -> RawBlks;
        false -> xa_air_l_s1_mark_loop(RawBlks, al_nth(5, Plan), nil)
    end.

%% Worker of `xa-air-l-s1-mark-hdr` over raw `(name params insts term attrs)` blocks.
xa_air_l_s1_mark_loop(Bs, Nm, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bs),
            xa_air_l_s1_mark_loop(
                al_cdr(Bs),
                Nm,
                al_cons(case (al_nth(0, B) =:= Nm) of
                    true -> [al_nth(0, B), al_nth(1, B), al_nth(2, B), al_nth(3, B), al_cons("loop-header", al_nth(4, B))];
                    false -> B
                end, Acc)
            )
    end.

%% Accumulate the local effect bitmask of one AIR op/terminator (including non-tail call trap bit 32 and
%% self-recursion divergence bit 64) and record intra-module callees.
%% Read the effect attribute once: `call.rt`/`tailcall.rt` honor an explicit override only when
%% `priv-p` is true, matching `xa-air-v-check-op-caps-eff`.
xa_air_l_op_local_eff(Op, Args, Attrs, FnName, FnMap, PrivP, AccEff, Callees) ->
    Opstr = al_str(Op),
    Info = xa_air_op_info(Op),
    OpEff = xa_air_v_op_eff(Info),
    Ae = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> [nil | 0];
        false -> xa_air_v_attr_eff_mask(Attrs, 0, nil)
    end,
    AttrEff = al_cdr(Ae),
    RgAttr = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> xa_air_v_get_attr(Attrs, "ret-guard")
    end,
    RgTrap = case ((not (RgAttr =:= nil orelse RgAttr =:= [])) andalso (not (al_cdr(RgAttr) =:= "any"))) of
        true -> 32;
        false -> 0
    end,
    case al_truthy(xa_air_v_call_op_p(Opstr)) of
        true -> Cname = xa_air_v_callee_name(Args),
        IsNontail = ((Opstr =:= "call") orelse (Opstr =:= "call.u")),
        CallTrap = (case al_truthy(IsNontail) of
    true -> 32;
    false -> 0
end bor RgTrap),
        RecDiv = case (Cname =:= FnName) of
            true -> 64;
            false -> 0
        end,
        Ch = case (Cname =:= nil orelse Cname =:= []) of
            true -> nil;
            false -> xa_sb_has_p(Cname, FnMap)
        end,
        case (Ch =:= nil orelse Ch =:= []) of
            true -> al_cons((((AccEff bor OpEff) bor AttrEff) bor CallTrap), Callees);
            false -> [(((AccEff bor AttrEff) bor CallTrap) bor RecDiv) | al_cons(Cname, Callees)]
        end;
        false -> case ((Opstr =:= "call.rt") orelse (Opstr =:= "tailcall.rt")) of
            true -> CallTrap_1 = (case (Opstr =:= "call.rt") of
    true -> 32;
    false -> 0
end bor RgTrap),
            UseEff = case (al_truthy(PrivP) andalso al_truthy(al_car(Ae))) of
                true -> AttrEff;
                false -> (OpEff bor AttrEff)
            end,
            al_cons(((AccEff bor UseEff) bor CallTrap_1), Callees);
            false -> case ((Opstr =:= "call.clo") orelse (Opstr =:= "h.mv.call")) of
                true -> al_cons((((AccEff bor OpEff) bor AttrEff) bor 32), Callees);
                false -> al_cons((((AccEff bor OpEff) bor AttrEff) bor RgTrap), Callees)
            end
        end
    end.

%% Scan a block's instruction vector to aggregate local effects and intra-module call targets.
xa_air_l_scan_insts_eff(Insts, I, N, FnName, FnMap, PrivP, Eff, Callees) ->
    case (I >= N) of
        true -> al_cons(Eff, Callees);
        false ->
            Ins = al_at(Insts, I),
            R = xa_air_l_op_local_eff(
                xa_air_inst_op(Ins),
                xa_air_inst_args(Ins),
                xa_air_inst_attrs(Ins),
                FnName,
                FnMap,
                PrivP,
                Eff,
                Callees
            ),
            xa_air_l_scan_insts_eff(Insts, al_wrap((I + 1)), N, FnName, FnMap, PrivP, al_car(R), al_cdr(R))
    end.

%% Scan all blocks and terminators of a function to collect its local effect bitmask and intra-module callee list.
xa_air_l_scan_blks_eff(Blocks, B, Nb, FnName, FnMap, PrivP, Eff, Callees) ->
    case (B >= Nb) of
        true -> al_cons(Eff, Callees);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R1 = xa_air_l_scan_insts_eff(Insts, 0, al_len(Insts), FnName, FnMap, PrivP, Eff, Callees),
            Term = xa_air_blk_term(Blk),
            R2 = case (Term =:= nil orelse Term =:= []) of
                true -> R1;
                false ->
                    xa_air_l_op_local_eff(
                        xa_air_term_op(Term),
                        xa_air_term_args(Term),
                        xa_air_term_attrs(Term),
                        FnName,
                        FnMap,
                        PrivP,
                        al_car(R1),
                        al_cdr(R1)
                    )
            end,
            xa_air_l_scan_blks_eff(Blocks, al_wrap((B + 1)), Nb, FnName, FnMap, PrivP, al_car(R2), al_cdr(R2))
    end.

%% Extract successor block indices referenced by `blk-ref` and `sw-arm` operands of a block terminator.
xa_air_l_term_succs(Args, Blkidx, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            A = al_car(Args),
            Tag = xa_air_v_op_tag(A),
            case (Tag =:= 'blk-ref') of
                true -> B = xa_sb_get_val(xa_air_v_op_arg1(A), Blkidx),
                xa_air_l_term_succs(
                    al_cdr(Args),
                    Blkidx,
                    case (B =:= nil orelse B =:= []) of
                        true -> Acc;
                        false -> al_cons(B, Acc)
                    end
                );
                false -> case (Tag =:= 'sw-arm') of
                    true -> Bref = xa_air_v_op_arg2(A),
                    case (xa_air_v_op_tag(Bref) =:= 'blk-ref') of
                        true ->
                            B_1 = xa_sb_get_val(xa_air_v_op_arg1(Bref), Blkidx),
                            xa_air_l_term_succs(
                                al_cdr(Args),
                                Blkidx,
                                case (B_1 =:= nil orelse B_1 =:= []) of
                                    true -> Acc;
                                    false -> al_cons(B_1, Acc)
                                end
                            );
                        false -> xa_air_l_term_succs(al_cdr(Args), Blkidx, Acc)
                    end;
                    false -> xa_air_l_term_succs(al_cdr(Args), Blkidx, Acc)
                end
            end
    end.

%% Extract exceptional CFG successors from `h.catch.enter` instructions in a block.
%% It is the only instruction that carries the catch-entry flag used by the opcode table.
xa_air_l_catch_succs(Insts, I, N, Blkidx, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Inst = al_at(Insts, I),
            Op = xa_air_inst_op(Inst),
            case (case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end =:= "h.catch.enter") of
                true ->
                    Args = xa_air_inst_args(Inst),
                    A0 = case (is_list(Args) andalso Args =/= []) of
                        true -> al_car(Args);
                        false -> nil
                    end,
                    B = case ((not (A0 =:= nil orelse A0 =:= [])) andalso (xa_air_v_op_tag(A0) =:= 'blk-ref')) of
                        true -> xa_sb_get_val(xa_air_v_op_arg1(A0), Blkidx);
                        false -> nil
                    end,
                    xa_air_l_catch_succs(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Blkidx,
                        case (B =:= nil orelse B =:= []) of
                            true -> Acc;
                            false -> al_cons(B, Acc)
                        end
                    );
                false -> xa_air_l_catch_succs(Insts, al_wrap((I + 1)), N, Blkidx, Acc)
            end
    end.

%% Collect all CFG successor block indices of a block from both `h.catch.enter` handlers and its terminator.
xa_air_l_blk_succs(Blk, Blkidx) ->
    Insts = xa_air_blk_insts(Blk),
    Term = xa_air_blk_term(Blk),
    Acc0 = xa_air_l_catch_succs(Insts, 0, al_len(Insts), Blkidx, nil),
    case (Term =:= nil orelse Term =:= []) of
        true -> Acc0;
        false -> xa_air_l_term_succs(xa_air_term_args(Term), Blkidx, Acc0)
    end.

%% Iterative DFS over a function's CFG detecting any cycle/back-edge (which implies potential divergence).
xa_air_l_has_back_edge_dfs(Stk, Vis, OnStk, Blocks, Blkidx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Top = al_car(Stk),
            B = al_car(Top),
            Rem = al_cdr(Top),
            case (Rem =:= nil orelse Rem =:= []) of
                true -> xa_air_l_has_back_edge_dfs(al_cdr(Stk), Vis, maps:remove(B, OnStk), Blocks, Blkidx);
                false ->
                    S = al_car(Rem),
                    Nstk = al_cons(al_cons(B, al_cdr(Rem)), al_cdr(Stk)),
                    case al_truthy(xa_sb_has_p(S, OnStk)) of
                        true -> true;
                        false -> case al_null(xa_sb_has_p(S, Vis)) of
                            true -> xa_air_l_has_back_edge_dfs(
                                al_cons(al_cons(S, xa_air_l_blk_succs(al_at(Blocks, S), Blkidx)), Nstk),
                                xa_sb_put(S, true, Vis),
                                xa_sb_put(S, true, OnStk),
                                Blocks,
                                Blkidx
                            );
                            false -> xa_air_l_has_back_edge_dfs(Nstk, Vis, OnStk, Blocks, Blkidx)
                        end
                    end
            end
    end.

%% Test whether a function's CFG reachable from block 0 contains a loop back-edge.
xa_air_l_has_back_edge_fast_p(Blocks, Blkidx) ->
    S0 = xa_air_l_blk_succs(al_at(Blocks, 0), Blkidx),
    case (S0 =:= nil orelse S0 =:= []) of
        true -> nil;
        false ->
            xa_air_l_has_back_edge_dfs(
                [al_cons(0, S0)],
                xa_sb_put(0, true, #{}),
                xa_sb_put(0, true, #{}),
                Blocks,
                Blkidx
            )
    end.

%% Compute `(fn-name local-eff callees)` for one AIR function, adding divergence bit 64 when its CFG has
%% a back-edge.
xa_air_l_fn_local_info(Fn, FnMap, PrivP) ->
    Fname = xa_air_fn_name(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    R = xa_air_l_scan_blks_eff(Blocks, 0, Nb, Fname, FnMap, PrivP, 0, nil),
    Leff0 = al_car(R),
    LoopDiv = case ((Nb =< 0) orelse (not ((Leff0 band 64) =:= 0))) of
        true -> 0;
        false -> case al_truthy(xa_air_l_has_back_edge_fast_p(Blocks, Blkidx)) of
            true -> 64;
            false -> 0
        end
    end,
    [Fname, (Leff0 bor LoopDiv), al_cdr(R)].

%% Index all AIR functions in a module by name for intra-module call lookup during effect analysis.
xa_air_l_build_fn_map(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false ->
            Fn = al_car(Fns),
            xa_air_l_build_fn_map(al_cdr(Fns), xa_sb_put(xa_air_fn_name(Fn), Fn, M))
    end.

%% Compute local effect masks and callee lists for every function in the module.
xa_air_l_collect_local_infos(Fns, FnMap, PrivP, InfoAcc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(InfoAcc);
        false ->
            xa_air_l_collect_local_infos(
                al_cdr(Fns),
                FnMap,
                PrivP,
                al_cons(xa_air_l_fn_local_info(al_car(Fns), FnMap, PrivP), InfoAcc)
            )
    end.

%% Split per-function local info records into separate `name -> local-eff` and call-graph adjacency maps.
xa_air_l_build_leff_adj(Infos, LeffM, AdjM) ->
    case (Infos =:= nil orelse Infos =:= []) of
        true -> al_cons(LeffM, AdjM);
        false ->
            Info = al_car(Infos),
            xa_air_l_build_leff_adj(
                al_cdr(Infos),
                xa_sb_put(al_nth(0, Info), al_nth(1, Info), LeffM),
                xa_sb_put(al_nth(0, Info), al_nth(2, Info), AdjM)
            )
    end.

%% Linear membership test for a string in a callee list (used to detect direct self-recursion cycles).
% -spec xa_air_l_has_str_p(xa_air_l_str_list(), string()) -> boolean().
xa_air_l_has_str_p(Xs, Target) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= Target) of
            true -> true;
            false -> xa_air_l_has_str_p(al_cdr(Xs), Target)
        end
    end.

%% Pop nodes off Tarjan's SCC stack down to the component root and remove them from the on-stack set.
% -spec xa_air_l_tarjan_pop_scc(xa_air_l_str_list(), xa_air_l_str_set(), string(), xa_air_l_str_list()) -> list().
xa_air_l_tarjan_pop_scc(SccStk, OnScc, Root, SccAcc) ->
    case (SccStk =:= nil orelse SccStk =:= []) of
        true -> [SccAcc, nil, OnScc];
        false ->
            X = al_car(SccStk),
            RemStk = al_cdr(SccStk),
            On1 = maps:remove(X, OnScc),
            Acc1 = al_cons(X, SccAcc),
            case (X =:= Root) of
                true -> [Acc1, RemStk, On1];
                false -> xa_air_l_tarjan_pop_scc(RemStk, On1, Root, Acc1)
            end
    end.

%% Bitwise-OR the already-solved effect summaries of all outgoing callees from a node in an SCC.
% -spec xa_air_l_scc_callees_eff(xa_air_l_str_list(), xa_air_l_eff_map(), integer()) -> integer().
xa_air_l_scc_callees_eff(Callees, EffM, Acc) ->
    case (Callees =:= nil orelse Callees =:= []) of
        true -> Acc;
        false ->
            E = xa_sb_get_val(al_car(Callees), EffM),
            xa_air_l_scc_callees_eff(
                al_cdr(Callees),
                EffM,
                case (E =:= nil orelse E =:= []) of
                    true -> Acc;
                    false -> (Acc bor E)
                end
            )
    end.

%% Compute the combined effect bitmask for an entire strongly connected component from its local effects
%% and outgoing callee summaries.
xa_air_l_scc_compute_eff(Nodes, LeffM, AdjM, EffM, Acc) ->
    case (Nodes =:= nil orelse Nodes =:= []) of
        true -> Acc;
        false ->
            U = al_car(Nodes),
            Le = xa_sb_get_val(U, LeffM),
            Ah = xa_sb_get(U, AdjM),
            Acc1 = case (Le =:= nil orelse Le =:= []) of
                true -> Acc;
                false -> (Acc bor Le)
            end,
            Acc2 = case (Ah =:= nil orelse Ah =:= []) of
                true -> Acc1;
                false -> xa_air_l_scc_callees_eff(al_cdr(Ah), EffM, Acc1)
            end,
            xa_air_l_scc_compute_eff(al_cdr(Nodes), LeffM, AdjM, EffM, Acc2)
    end.

%% Record the solved SCC effect summary for every function belonging to the component.
xa_air_l_scc_store_eff(Nodes, SccEff, EffM) ->
    case (Nodes =:= nil orelse Nodes =:= []) of
        true -> EffM;
        false -> xa_air_l_scc_store_eff(al_cdr(Nodes), SccEff, xa_sb_put(al_car(Nodes), SccEff, EffM))
    end.

%% Iterative Tarjan's SCC traversal over the call graph, solving effect summaries bottom-up and marking
%% cyclic SCCs with divergence bit 64.
xa_air_l_tarjan_dfs(DfsStk, LeffM, AdjM, IdxM, LowM, NextIdx, SccStk, OnScc, EffM) ->
    case (DfsStk =:= nil orelse DfsStk =:= []) of
        true -> [IdxM, LowM, NextIdx, SccStk, OnScc, EffM];
        false ->
            Top = al_car(DfsStk),
            U = al_nth(0, Top),
            Rem = al_nth(1, Top),
            case (is_list(Rem) andalso Rem =/= []) of
                true ->
                    V = al_car(Rem),
                    Dfs1 = al_cons([U, al_cdr(Rem)], al_cdr(DfsStk)),
                    VIdx = xa_sb_get_val(V, IdxM),
                    case (VIdx =:= nil orelse VIdx =:= []) of
                        true -> Ah = xa_sb_get(V, AdjM),
                        Vc = case (Ah =:= nil orelse Ah =:= []) of
                            true -> nil;
                            false -> al_cdr(Ah)
                        end,
                        xa_air_l_tarjan_dfs(
                            al_cons([V, Vc], Dfs1),
                            LeffM,
                            AdjM,
                            xa_sb_put(V, NextIdx, IdxM),
                            xa_sb_put(V, NextIdx, LowM),
                            al_wrap((NextIdx + 1)),
                            al_cons(V, SccStk),
                            xa_sb_put(V, true, OnScc),
                            EffM
                        );
                        false -> case al_truthy(xa_sb_has_p(V, OnScc)) of
                            true -> ULow = xa_sb_get_val(U, LowM),
                            Low1 = case (VIdx < ULow) of
                                true -> xa_sb_put(U, VIdx, LowM);
                                false -> LowM
                            end,
                            xa_air_l_tarjan_dfs(Dfs1, LeffM, AdjM, IdxM, Low1, NextIdx, SccStk, OnScc, EffM);
                            false -> xa_air_l_tarjan_dfs(Dfs1, LeffM, AdjM, IdxM, LowM, NextIdx, SccStk, OnScc, EffM)
                        end
                    end;
                false ->
                    RemDfs = al_cdr(DfsStk),
                    UIdx = xa_sb_get_val(U, IdxM),
                    ULow_1 = xa_sb_get_val(U, LowM),
                    Low1_1 = case (is_list(RemDfs) andalso RemDfs =/= []) of
                        true ->
                            P = al_nth(0, al_car(RemDfs)),
                            PLow = xa_sb_get_val(P, LowM),
                            case (ULow_1 < PLow) of
                                true -> xa_sb_put(P, ULow_1, LowM);
                                false -> LowM
                            end;
                        false -> LowM
                    end,
                    case (not (ULow_1 =:= UIdx)) of
                        true -> xa_air_l_tarjan_dfs(RemDfs, LeffM, AdjM, IdxM, Low1_1, NextIdx, SccStk, OnScc, EffM);
                        false ->
                            Pr = xa_air_l_tarjan_pop_scc(SccStk, OnScc, U, nil),
                            Nodes = al_nth(0, Pr),
                            SccStk1 = al_nth(1, Pr),
                            OnScc1 = al_nth(2, Pr),
                            CycP = case al_pairp(al_cdr(Nodes)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    begin
                                        Ah_1 = xa_sb_get(U, AdjM),
                                        case (not (Ah_1 =:= nil orelse Ah_1 =:= [])) of
                                            true ->
                                                xa_air_l_has_str_p(al_cdr(Ah_1), U);
                                            false -> nil
                                        end
                                    end
                            end,
                            BaseEff = case al_truthy(CycP) of
                                true -> 64;
                                false -> 0
                            end,
                            SccEff = xa_air_l_scc_compute_eff(Nodes, LeffM, AdjM, EffM, BaseEff),
                            EffM1 = xa_air_l_scc_store_eff(Nodes, SccEff, EffM),
                            xa_air_l_tarjan_dfs(RemDfs, LeffM, AdjM, IdxM, Low1_1, NextIdx, SccStk1, OnScc1, EffM1)
                    end
            end
    end.

%% Drive Tarjan's SCC effect propagation across all unvisited functions in the module.
xa_air_l_tarjan_outer(Infos, LeffM, AdjM, IdxM, LowM, NextIdx, SccStk, OnScc, EffM) ->
    case (Infos =:= nil orelse Infos =:= []) of
        true -> EffM;
        false ->
            U = al_nth(0, al_car(Infos)),
            case al_truthy(xa_sb_has_p(U, IdxM)) of
                true -> xa_air_l_tarjan_outer(al_cdr(Infos), LeffM, AdjM, IdxM, LowM, NextIdx, SccStk, OnScc, EffM);
                false ->
                    Ah = xa_sb_get(U, AdjM),
                    Uc = case (Ah =:= nil orelse Ah =:= []) of
                        true -> nil;
                        false -> al_cdr(Ah)
                    end,
                    St = xa_air_l_tarjan_dfs(
                        [[U, Uc]],
                        LeffM,
                        AdjM,
                        xa_sb_put(U, NextIdx, IdxM),
                        xa_sb_put(U, NextIdx, LowM),
                        al_wrap((NextIdx + 1)),
                        al_cons(U, SccStk),
                        xa_sb_put(U, true, OnScc),
                        EffM
                    ),
                    xa_air_l_tarjan_outer(
                        al_cdr(Infos),
                        LeffM,
                        AdjM,
                        al_nth(0, St),
                        al_nth(1, St),
                        al_nth(2, St),
                        al_nth(3, St),
                        al_nth(4, St),
                        al_nth(5, St)
                    )
            end
    end.

%% Rebuild each AIR function record with its converged interprocedural effect summary bitmask.
xa_air_l_apply_effs(Fns, EffM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Fname = xa_air_fn_name(Fn),
            Eff = xa_sb_get_val(Fname, EffM),
            Nfn = xa_air_mk_fn(
                Fname,
                xa_air_fn_params(Fn),
                xa_air_fn_rets(Fn),
                Eff,
                xa_air_fn_caps(Fn),
                xa_air_fn_blocks(Fn),
                xa_air_fn_valtbl(Fn),
                xa_air_fn_valord(Fn),
                xa_air_fn_blkidx(Fn),
                xa_air_fn_attrs(Fn)
            ),
            xa_air_l_apply_effs(al_cdr(Fns), EffM, al_cons(Nfn, Acc))
    end.

%% Run the call-graph SCC effect summary fixpoint pass with explicit privilege flag (`priv-p`).
xa_air_l_fix_effects_opts(Fns, PrivP) ->
    Fns0 = case al_truthy(PrivP) of
        true -> Fns;
        false -> xa_air_rt_r5_split_fns(Fns)
    end,
    FnMap = xa_air_l_build_fn_map(Fns0, #{}),
    Infos = xa_air_l_collect_local_infos(Fns0, FnMap, PrivP, nil),
    Maps = xa_air_l_build_leff_adj(Infos, #{}, #{}),
    EffM = xa_air_l_tarjan_outer(Infos, al_car(Maps), al_cdr(Maps), #{}, #{}, 0, nil, #{}, #{}),
    xa_air_l_apply_effs(Fns0, EffM, nil).

%% Run the call-graph SCC effect summary fixpoint pass (unprivileged default) and attach effect masks to all functions.
xa_air_l_fix_effects(Fns) ->
    xa_air_l_fix_effects_opts(Fns, nil).

%% Marshal one evaluated Alien `val` argument into its raw C-ABI AIR scalar for `call.ext`.
xa_air_l_ext_marshal_one(V, Ty, St) ->
    case (Ty =:= "i64") of
        true -> xa_air_l_emit1("fa", "i64", "call.rt", [['imm-sym', "rt_ffi_val_to_i64"], [var, V]], St);
        false -> case ((Ty =:= "u64") orelse (Ty =:= "c-ptr")) of
            true -> xa_air_l_emit1("fa", "i64", "call.rt", [['imm-sym', "rt_ffi_val_to_u64"], [var, V]], St);
            false -> case (Ty =:= "i32") of
                true -> xa_air_l_emit1("fa", "i64", "call.rt", [['imm-sym', "rt_ffi_val_to_i32"], [var, V]], St);
                false -> case (Ty =:= "u32") of
                    true -> xa_air_l_emit1("fa", "i64", "call.rt", [['imm-sym', "rt_ffi_val_to_u32"], [var, V]], St);
                    false -> case (Ty =:= "f64") of
                        true -> xa_air_l_emit1("fa", "f64", "call.rt", [['imm-sym', "rt_ffi_val_to_f64"], [var, V]], St);
                        false -> case (Ty =:= "f32") of
                            true -> xa_air_l_emit1("fa", "f32", "call.rt", [['imm-sym', "rt_ffi_val_to_f32"], [var, V]], St);
                            false -> case (Ty =:= "bool") of
                                true -> xa_air_l_emit1("fa", "i64", "call.rt", [['imm-sym', "rt_ffi_val_to_bool"], [var, V]], St);
                                false -> case (Ty =:= "c-str") of
                                    true -> xa_air_l_emit1("fa", "i64", "call.rt", [['imm-sym', "rt_ffi_val_to_cstr_buf"], [var, V]], St);
                                    false -> case al_truthy(xa_ffi_c_fn_ty_p(Ty)) of
                                        true -> xa_air_l_emit1("fa", "i64", "call.rt", [['imm-sym', "rt_ffi_val_to_u64"], [var, V]], St);
                                        false -> xa_air_l_emit1("fa", "i64", "call.rt", [['imm-sym', "rt_ffi_val_to_i64"], [var, V]], St)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Lower a canonical `(__xa_ffi_cb "afn" "names" "sig")` form, behind the Tier-1 gate, to the address of its static C-ABI
%% trampoline label (`l.sym.addr`, privileged) boxed as a `c-ptr` value; the label comes from the module callback table.
xa_air_l_lower_ffi_cb(Expr, InTail, WantMv, Kstk, St) ->
    case (not al_truthy(xa_ffi_cb_canon_p(Expr))) of
        true -> xa_air_l_cont([err, "air-lower: malformed internal ffi-callback form"], Kstk, St);
        false ->
            Cb = xa_ffi_cb_decode(Expr),
            Lbl = maps:get(("CB:" ++ xa_ffi_cb_sig_key(al_nth(1, Cb), al_nth(2, Cb), al_nth(3, Cb))), xa_air_l_st_datatbl(St), nil),
            case (not is_list(Lbl)) of
                true ->
                    xa_air_l_cont(
                        [err, ("air-lower: ffi-callback trampoline label not registered for " ++ al_nth(1, Cb))],
                        Kstk,
                        St
                    );
                false ->
                    St0 = xa_air_l_emit_ffi_sb_gate(xa_air_l_st_add_cap(St, 512)),
                    Ra = xa_air_l_emit1_attrs("cba", "i64", "l.sym.addr", [['imm-sym', Lbl]], [["cap", "ffi"]], St0),
                    Rv = xa_air_l_emit1(
                        "cbv",
                        "val",
                        "call.rt",
                        [['imm-sym', "rt_ffi_u64_to_val"], [var, al_car(Ra)]],
                        al_cdr(Ra)
                    ),
                    xa_air_l_return([ok, al_car(Rv)], InTail, WantMv, Kstk, al_cdr(Rv))
            end
    end.

%% Seed a lowering data table with `"CB:<sig-key>" -> "__alien_cb_<N>_<fn>"` entries from a callback key map.
xa_air_l_seed_cb_tbl(Ks, CbMap, Tbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Tbl;
        false ->
            xa_air_l_seed_cb_tbl(
                al_cdr(Ks),
                CbMap,
                al_put(Tbl, ("CB:" ++ al_car(Ks)), maps:get(al_car(Ks), CbMap, nil))
            )
    end.

%% Build the initial lowering data table holding the module's callback labels (empty map when there are none).
xa_air_l_cb_data_tbl(CbMap) ->
    case ((CbMap =:= nil orelse CbMap =:= []) orelse (al_len(CbMap) =:= 0)) of
        true -> #{};
        false -> xa_air_l_seed_cb_tbl(maps:keys(CbMap), CbMap, #{})
    end.

%% Tail-recursively marshal all evaluated Alien arguments of an `extern-c` call into raw AIR operands, counting `c-str` args.
xa_air_l_ext_marshal_args(Vnames, Params, Acc, CstrCnt, St) ->
    case ((Vnames =:= nil orelse Vnames =:= []) orelse (Params =:= nil orelse Params =:= [])) of
        true -> [lists:reverse(Acc), CstrCnt, St];
        false ->
            Ty = al_cdr(al_car(Params)),
            R = xa_air_l_ext_marshal_one(al_car(Vnames), Ty, St),
            Nc = case (Ty =:= "c-str") of
                true -> al_wrap((CstrCnt + 1));
                false -> CstrCnt
            end,
            xa_air_l_ext_marshal_args(
                al_cdr(Vnames),
                al_cdr(Params),
                al_cons([var, al_car(R)], Acc),
                Nc,
                al_cdr(R)
            )
    end.

%% Emit the `call.ext` instruction with raw return type matching `rty` (or 0 dsts for `"void"`).
xa_air_l_ext_emit_call(Rty, Cargs, Attrs, St) ->
    case (Rty =:= "void") of
        true -> al_cons(nil, xa_air_l_emit_inst(xa_air_mk_inst(nil, "call.ext", Cargs, nil, nil, Attrs), St));
        false -> case (Rty =:= "f64") of
            true -> xa_air_l_emit1_attrs("er", "f64", "call.ext", Cargs, Attrs, St);
            false -> case (Rty =:= "f32") of
                true -> xa_air_l_emit1_attrs("er", "f32", "call.ext", Cargs, Attrs, St);
                false -> xa_air_l_emit1_attrs("er", "i64", "call.ext", Cargs, Attrs, St)
            end
        end
    end.

%% Emit `cnt` calls to `rt_ffi_cleanup_pop_one` to unwind temporary `c-str` argument buffers after `call.ext`.
xa_air_l_ext_emit_cleanups(Cnt, St) ->
    case (Cnt =< 0) of
        true -> St;
        false ->
            xa_air_l_ext_emit_cleanups(
                al_wrap((Cnt - 1)),
                xa_air_l_emit_0("call.rt", [['imm-sym', "rt_ffi_cleanup_pop_one"]], St)
            )
    end.

%% Unmarshal the raw C-ABI return value of `call.ext` back into a tagged Alien `val` (a C `bool` keeps only its
%% ABI-defined low byte, so garbage above bit 7 in x0/rax never reads as true).
xa_air_l_ext_unmarshal_ret(Rty, RawV, St) ->
    case (Rty =:= "void") of
        true -> xa_air_l_emit_nil(St);
        false -> case (Rty =:= "i64") of
            true -> xa_air_l_emit1("rv", "val", "call.rt", [['imm-sym', "rt_ffi_i64_to_val"], [var, RawV]], St);
            false -> case ((Rty =:= "u64") orelse (Rty =:= "c-ptr")) of
                true -> xa_air_l_emit1("rv", "val", "call.rt", [['imm-sym', "rt_ffi_u64_to_val"], [var, RawV]], St);
                false -> case (Rty =:= "i32") of
                    true -> R1 = xa_air_l_emit1("s1", "i64", "l.shl", [[var, RawV], ['imm-i', 32]], St),
                    R2 = xa_air_l_emit1("s2", "i64", "l.sar", [[var, al_car(R1)], ['imm-i', 32]], al_cdr(R1)),
                    xa_air_l_emit1(
                        "rv",
                        "val",
                        "call.rt",
                        [['imm-sym', "rt_ffi_i64_to_val"], [var, al_car(R2)]],
                        al_cdr(R2)
                    );
                    false -> case (Rty =:= "u32") of
                        true -> R1_1 = xa_air_l_emit1("u1", "i64", "l.and", [[var, RawV], ['imm-i', 4294967295]], St),
                        xa_air_l_emit1(
                            "rv",
                            "val",
                            "call.rt",
                            [['imm-sym', "rt_ffi_u64_to_val"], [var, al_car(R1_1)]],
                            al_cdr(R1_1)
                        );
                        false -> case (Rty =:= "f64") of
                            true -> xa_air_l_emit1("rv", "val", "call.rt", [['imm-sym', "rt_ffi_box_f64"], [var, RawV]], St);
                            false -> case (Rty =:= "f32") of
                                true -> R1_2 = xa_air_l_emit1("fd", "f64", "l.cvt.f64.f32", [[var, RawV]], St),
                                xa_air_l_emit1(
                                    "rv",
                                    "val",
                                    "call.rt",
                                    [['imm-sym', "rt_ffi_box_f64"], [var, al_car(R1_2)]],
                                    al_cdr(R1_2)
                                );
                                false -> case (Rty =:= "bool") of
                                    true -> R1_3 = xa_air_l_emit1("b8", "i64", "l.and", [[var, RawV], ['imm-i', 255]], St),
                                    xa_air_l_emit1(
                                        "rv",
                                        "val",
                                        "call.rt",
                                        [['imm-sym', "rt_ffi_bool_to_val"], [var, al_car(R1_3)]],
                                        al_cdr(R1_3)
                                    );
                                    false -> xa_air_l_emit_nil(St)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Test whether any signature entry in `fn-sigs` represents an `(extern-c ...)` declaration.
xa_air_l_has_extern_c_sigs_loop(Ks, FnSigs) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            Sig = xa_sb_get_val(al_car(Ks), FnSigs),
            case ((is_list(Sig) andalso Sig =/= []) andalso
                (xa_list_len(Sig) > 6) andalso
                (al_nth(6, Sig) =:= 'extern-c')) of
                true -> true;
                false -> xa_air_l_has_extern_c_sigs_loop(al_cdr(Ks), FnSigs)
            end
    end.

%% Return true when `fn-sigs` contains at least one `(extern-c ...)` declaration.
xa_air_l_has_extern_c_sigs_p(FnSigs) ->
    case (FnSigs =:= nil orelse FnSigs =:= []) of
        true -> nil;
        false -> xa_air_l_has_extern_c_sigs_loop(maps:keys(FnSigs), FnSigs)
    end.

%% Seed `fn-sigs` with `(extern-c ...)` declarations collected on `cmod`.
xa_air_l_cmod_add_externs(Exts, FnSigs) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> FnSigs;
        false ->
            D = al_car(Exts),
            Anm = xa_ffi_ext_alien_name(D),
            Csym = xa_ffi_ext_c_sym(D),
            Ps = xa_ffi_ext_params(D),
            Rty = xa_ffi_ext_ret(D),
            xa_air_l_cmod_add_externs(
                al_cdr(Exts),
                xa_sb_put(Anm, [xa_ffi_list_len(Ps), 1, 512, nil, nil, nil, 'extern-c', Csym, Ps, Rty], FnSigs)
            )
    end.

%% Lower a module's top-level S-expression forms into an AIR-H module, supporting custom entry name,
%% pure-closure flag, and external function signatures.
xa_air_lower_mod_forms_ext(ModName, Forms0, TopFnName, PureCloVerified, ExtSigs) ->
    Mn = begin
        S = xa_air_ident_str(ModName),
        case is_list(S) of
            true -> S;
            false -> "module"
        end
    end,
    Tfn = case (TopFnName =:= nil orelse TopFnName =:= []) of
        true -> "xa_main";
        false -> case (is_list(TopFnName) andalso (al_len(TopFnName) > 0)) of
            true -> TopFnName;
            false -> Ts = xa_air_ident_str(TopFnName),
            case is_list(Ts) of
                true -> Ts;
                false -> "xa_main"
            end
        end
    end,
    case (not al_truthy(xa_air_proper_list_p(Forms0))) of
        true -> xa_air_err("air-lower: forms must be a proper list");
        false ->
            Forms = al_car(xa_ffi_cb_rewrite_body(Forms0)),
            CbMap = al_cdr(xa_ffi_collect_callbacks_forms(Forms)),
            Sr = xa_air_l_scan_top_loop(
                Forms,
                case (ExtSigs =:= nil orelse ExtSigs =:= []) of
                    true -> #{};
                    false -> ExtSigs
                end,
                nil,
                nil,
                Tfn
            ),
            case al_truthy(xa_air_err_p(Sr)) of
                true -> Sr;
                false ->
                    FnSigs = al_nth(0, al_cdr(Sr)),
                    Defs = al_nth(1, al_cdr(Sr)),
                    HasExt = case xa_air_l_has_extern_c_sigs_p(FnSigs) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (al_len(CbMap) > 0)
                    end,
                    St0 = xa_air_l_mk_st(FnSigs, xa_air_l_cb_data_tbl(CbMap), nil, 0),
                    St0a = xa_air_l_st_set_opts(St0, PureCloVerified, nil, nil, Tfn),
                    Lr = xa_air_l_lower_defs_loop(Defs, St0a, nil),
                    case al_truthy(xa_air_err_p(Lr)) of
                        true -> Lr;
                        false ->
                            Fns0 = al_car(al_cdr(Lr)),
                            Data = al_cdr(al_cdr(Lr)),
                            Fns = xa_air_l_fix_effects_opts(Fns0, nil),
                            Mattrs = ["target-independent"],
                            xa_air_ok(xa_air_mk_mod(Mn, Data, Fns, Mattrs))
                    end
            end
    end.

%% Internal wrapper forwarding module-form lowering with no external signatures.
xa_air_l_lower_mod_forms_opts(ModName, Forms, TopFnName, PureCloVerified) ->
    xa_air_lower_mod_forms_ext(ModName, Forms, TopFnName, PureCloVerified, nil).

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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

