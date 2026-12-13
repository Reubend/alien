% [Alien pure view (erlang) | 160 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_l_return/5, xa_air_l_jump_result/5, xa_air_l_open_join_return/5, xa_air_l_res_to_vars/3, xa_air_l_pure_clo_ok_p/1, xa_air_l_clo_call_attrs/1, xa_air_l_is_case_default_p/1, xa_air_l_is_cond_default_p/3, xa_air_l_unwind_arenas_loop/3, xa_air_l_eval_seq/6, xa_air_l_cond_fixnum_and_sym/1, xa_air_l_cond_ref_sym/3, xa_air_l_known_opt_kind/3, xa_air_l_eval_cond/8, xa_air_l_eval_cond_at/8, xa_air_l_eval_cond_body/9, xa_air_l_cond_let_ok_p/3, xa_air_l_cond_let_binds_ok_p/2, xa_air_l_eval_cond_let/9, xa_air_l_eval_case_keys/7, xa_air_l_step_case_clause/9, xa_air_l_step_cond_clause/8, xa_air_l_ffi_inline_p/1, xa_air_l_emit_ffi_addr_ptr/1, xa_air_l_emit_ffi_addr_guard/5, xa_air_l_emit_ffi_val_guard/4, xa_air_l_emit_ffi_cold_join/5, xa_air_l_emit_ffi_scalar/3, xa_air_l_retguard_fact/1, xa_air_l_emit_call1_attrs/5, xa_air_l_emit_call1/4, xa_air_l_sacc_key/1, xa_air_l_sacc_note/3, xa_air_l_sacc_proven_p/4, xa_air_l_sacc_refine_field/3, xa_air_l_sacc_load/3, xa_air_l_emit_sacc_proven/4, xa_air_l_emit_sacc_checked/7, xa_air_l_emit_sacc_inline/4, xa_air_l_finish_args/6, xa_air_l_eval_args_last/7, xa_air_l_eval_args/6, xa_air_l_direct_callee_sym_p/3, xa_air_l_direct_callee_p/3, xa_air_l_arity_err/4, xa_air_l_plan_builtin_opts/8, xa_air_l_plan_builtin/7, xa_air_l_plan_call_opts/8, xa_air_l_plan_call/7, xa_air_l_eval_thread_step/7, xa_air_l_push_list_items/4, xa_air_l_push_cond_scan/2, xa_air_l_push_case_scan/2, xa_air_l_scan_setq_loop/2, xa_air_l_scan_setq_names/1, xa_air_l_push_bound_all/3, xa_air_l_push_let_bnd/4, xa_air_l_push_cond_bnd/3, xa_air_l_push_case_bnd/3, xa_air_l_collect_mkeys_loop/4, xa_air_l_union_mkeys_loop/3, xa_air_l_collect_setq_mkeys/3, xa_air_l_push_thread_bnd/3, xa_air_l_free_vars_loop/5, xa_air_l_seed_param_env_mut/5, xa_air_l_bind_body_params_mut/5, xa_air_l_emit_lam_caps_loop/5, xa_air_l_fresh_lam_name/3, xa_air_l_cap_vars_loop/2, xa_air_l_extract_lam_ret/1, xa_air_l_lower_lambda/4, xa_air_l_unbox_f64_loop/3, xa_air_l_store_raw_fields/5, xa_air_l_unwrap_tag_sym/1, xa_air_l_emit_raw_f64_struct/3, xa_air_l_unbox_i64_loop/3, xa_air_l_emit_raw_i64_struct/3, xa_air_l_emit_raw_known_f64_ref/3, xa_air_l_emit_raw_known_i64_ref/3, xa_air_l_known_raw_struct_nf/4, xa_air_l_known_struct_map/3, xa_air_l_uniq_param_map/3, xa_air_l_uniq_walk/4, xa_air_l_uniq_step/4, xa_air_l_uniq_sym_sh/4, xa_air_l_uniq_form_step/5, xa_air_l_uniq_bi_step/6, xa_air_l_uniq_cond_arms/5, xa_air_l_uniq_catch_all_p/4, xa_air_l_uniq_case_arms/3, xa_air_l_uniq_let_arm/3, xa_air_l_uniq_mvlet_arm/2, xa_air_l_uniq_plain_shadow/2, xa_air_l_uniq_let_shadow/3, xa_air_l_uniq_init_kind/1, xa_air_l_uniq_last/1, xa_air_l_emit_raw_checked_ref/4, xa_air_l_symcase_ascii_p/3, xa_air_l_symcase_byte_at/2, xa_air_l_symcase_key/3, xa_air_l_symcase_key3/4, xa_air_l_symcase_cands_loop/3, xa_air_l_symcase_clamp_cands_loop/3, xa_air_l_symcase_take/3, xa_air_l_symcase_pair_keys/5, xa_air_l_symcase_pair_keys3/6, xa_air_l_symcase_find_sels2/4, xa_air_l_symcase_find_sels1/3, xa_air_l_symcase_find_sels3/4, xa_air_l_symcase_find_sels/3, xa_air_l_symcase_next_pow2/2, xa_air_l_symcase_try_slots/5, xa_air_l_symcase_try_shifts/4, xa_air_l_symcase_try_mults/4, xa_air_l_symcase_try_ms/4, xa_air_l_symcase_solve/4, xa_air_l_symcase_prefix_slots/3, xa_air_l_symcase_prefix/2, xa_air_l_case_scan_keys/4, xa_air_l_case_scan_clauses/4, xa_air_l_case_filter_rem/4, xa_air_l_case_plan/1, xa_air_l_case_alloc_arms/4, xa_air_l_symcase_emit_byte/5, xa_air_l_symcase_emit_key/7, xa_air_l_symcase_build_slots/9, xa_air_l_symcase_emit_slot_blks/4, xa_air_l_symcase_emit_nonphf/5, xa_air_l_symcase_prefix_arms/8, xa_air_l_symcase_prefix_checks/5, xa_air_l_symcase_emit_prefix/7, xa_air_l_symcase_emit/6, xa_air_l_symcase_emit_phf/7, xa_air_l_case_fx_runs/2, xa_air_l_case_fx_merge/3, xa_air_l_case_fx_merge_pass/2, xa_air_l_case_fx_sort_loop/1, xa_air_l_case_fx_mk_arms/4, xa_air_l_case_fx_emit_bst/6, xa_air_l_case_fx_emit/7, xa_air_l_case_emit_rem_test/3, xa_air_l_case_emit_rem_chain/5, xa_air_l_step_sw_arm/10, xa_air_l_emit_case_plan/7, xa_air_l_emit_sb2_test/1, xa_air_l_emit_ffi_sb_gate/1, xa_air_l_emit_sb2_br/2]).

%% Finalize a lowered expression value for the current tail/multi-value context and invoke the
%% continuation machine.
xa_air_l_return(Vres, InTail, WantMv, Kstk, St) ->
    Fr = xa_air_l_finish_val(Vres, InTail, WantMv, St),
    xa_air_l_cont(al_car(Fr), Kstk, al_cdr(Fr)).

%% Emit a `jump` to a control-flow join block, attaching `catch-result-count` when joining multi-value results.
xa_air_l_jump_result(Jblk, Vals, Vres, WantMv, St) ->
    Jump = xa_air_l_jump_term(Jblk, Vals, St),
    case (WantMv =< 1) of
        true -> Jump;
        false ->
            xa_air_mk_term(
                "jump",
                xa_air_term_args(Jump),
                nil,
                [["catch-result-count", xa_air_l_result_count(Vres)]]
            )
    end.

%% Open a control-flow join block with fresh result parameters (plus mutable threads) and continue with
%% its merged value(s).
xa_air_l_open_join_return(Jblk, WantMv, InTail, Rem, St) ->
    Vr = xa_air_l_fresh_vals_loop("mr_", WantMv, St, nil),
    Pnames = al_car(Vr),
    Jparams = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(Pnames, nil), nil),
    St1 = xa_air_l_open_blk_mut(Jblk, Jparams, nil, al_cdr(Vr)),
    xa_air_l_return(
        case (WantMv =:= 1) of
            true -> [ok, al_car(Pnames)];
            false -> [mv, Pnames, nil, ["join", Jblk]]
        end,
        InTail,
        WantMv,
        Rem,
        St1
    ).

%% Normalize an `(ok v)` or `(mv vs ...)` result to an exact list of `want-n` SSA variables, padding with
%% `nil` or truncating.
xa_air_l_res_to_vars(Vres, WantN, St) ->
    Vs = case (al_car(Vres) =:= ok) of
        true -> [al_nth(1, Vres)];
        false -> al_nth(1, Vres)
    end,
    N = xa_list_len(Vs),
    case (N =:= WantN) of
        true -> al_cons(Vs, St);
        false -> case (N < WantN) of
            true -> xa_air_l_pad_vals_loop(Vs, WantN, St, nil);
            false -> al_cons(xa_air_l_take_n(Vs, WantN, nil), St)
        end
    end.

%% Check whether indirect closure calls may be marked `pure`: the per-function declared caps lack `!dyn`
%% (bit 256) AND either the module-wide pure-clo flag is set or the capability checker already verified
%% this module (pureclop = `'caps-verified`), so per-function declared caps are authoritative.
xa_air_l_pure_clo_ok_p(St) ->
    ((not al_null(xa_air_l_st_pureclop(St))) andalso ((xa_air_l_st_fncaps(St) band 256) =:= 0)).

%% Return `((pure t))` when closure calls are statically known pure, otherwise `nil`.
xa_air_l_clo_call_attrs(St) ->
    case al_truthy(xa_air_l_pure_clo_ok_p(St)) of
        true -> [["pure", true]];
        false -> nil
    end.

%% Recognize a `case` catch-all clause key (`t` or `else`).
xa_air_l_is_case_default_p(Hd) ->
    ((Hd =:= true) orelse (is_atom(Hd) andalso (al_str(Hd) =:= "else"))).

%% Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`).
xa_air_l_is_cond_default_p(Tst, Env, FnSigs) ->
    case case (Tst =:= true) of true -> xa_air_l_kw_free_p("t", Env, FnSigs); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case is_atom(Tst) of
                true ->
                    case (al_str(Tst) =:= "else") of
                        true ->
                            xa_air_l_kw_free_p("else", Env, FnSigs);
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case is_atom(Tst) of
                        true ->
                            case (al_str(Tst) =:= "otherwise") of
                                true ->
                                    xa_air_l_kw_free_p("otherwise", Env, FnSigs);
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Emit `n` nested `h.arena.exit` instructions along a local `return-val` exit, promoting surviving
%% result values out of each arena.
xa_air_l_unwind_arenas_loop(N, Vars, St) ->
    case (N =< 0) of
        true -> al_cons(Vars, St);
        false -> case (Vars =:= nil orelse Vars =:= []) of
            true -> Nr = xa_air_l_emit_nil(St),
            Er = xa_air_l_emit1("ev", "val", "h.arena.exit", [[var, al_car(Nr)]], al_cdr(Nr)),
            xa_air_l_unwind_arenas_loop(al_wrap((N - 1)), nil, al_cdr(Er));
            false -> Er_1 = xa_air_l_emit_mv("ev", xa_list_len(Vars), "h.arena.exit", xa_air_l_map_vars(Vars, nil), nil, St),
            xa_air_l_unwind_arenas_loop(al_wrap((N - 1)), al_car(Er_1), al_cdr(Er_1))
        end
    end.

%% Lower a sequential expression list (`progn`/body), discarding non-final results and forwarding tail/MV
%% context to the last form.
xa_air_l_eval_seq(Exprs, Env, InTail, WantMv, Kstk, St) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> Nr = xa_air_l_emit_nil(St),
        xa_air_l_return([ok, al_car(Nr)], InTail, WantMv, Kstk, al_cdr(Nr));
        false -> case al_null(al_cdr(Exprs)) of
            true -> xa_air_l_eval(al_car(Exprs), Env, InTail, WantMv, Kstk, St);
            false -> xa_air_l_eval(
                al_car(Exprs),
                Env,
                nil,
                1,
                al_cons([seq, al_cdr(Exprs), Env, InTail, WantMv], Kstk),
                St
            )
        end
    end.

%% Check whether `args` of an `and` condition is the exact shadow-proof 61-bit fixnum guard pattern
%% `((__xa_b_numberp x) (__xa_b_not (__xa_b_f64p x)) (__xa_b_>= x -2^60) (__xa_b_<= x 2^60-1))`, returning `x` or nil.
xa_air_l_cond_fixnum_and_sym(Args) ->
    case (not (xa_list_len(Args) =:= 4)) of
        true -> nil;
        false ->
            C0 = al_nth(0, Args),
            case (not ((is_list(C0) andalso C0 =/= []) andalso
                al_truthy(xa_air_proper_list_p(C0)) andalso
                (xa_list_len(C0) =:= 2) andalso
                al_truthy(xa_air_l_sym_eq(al_car(C0), "__xa_b_numberp")) andalso
                is_atom(al_nth(1, C0)) andalso
                (not al_null(al_nth(1, C0))) andalso
                (not (al_nth(1, C0) =:= true)))) of
                true -> nil;
                false ->
                    Vs = al_nth(1, C0),
                    CNf = al_nth(1, Args),
                    CLo = al_nth(2, Args),
                    CHi = al_nth(3, Args),
                    case ((is_list(CNf) andalso CNf =/= []) andalso
                        al_truthy(xa_air_proper_list_p(CNf)) andalso
                        (xa_list_len(CNf) =:= 2) andalso
                        al_truthy(xa_air_l_sym_eq(al_car(CNf), "__xa_b_not")) andalso
                        al_truthy(begin
                            Nf1 = al_nth(1, CNf),
                            case (is_list(Nf1) andalso Nf1 =/= []) of
                                true ->
                                    case al_truthy(xa_air_proper_list_p(Nf1)) of
                                        true ->
                                            case (xa_list_len(Nf1) =:= 2) of
                                                true ->
                                                    case al_truthy(xa_air_l_sym_eq(al_car(Nf1), "__xa_b_f64p")) of
                                                        true ->
                                                            (al_nth(1, Nf1) =:= Vs);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end) andalso
                        (is_list(CLo) andalso CLo =/= []) andalso
                        al_truthy(xa_air_proper_list_p(CLo)) andalso
                        (xa_list_len(CLo) =:= 3) andalso
                        al_truthy(xa_air_l_sym_eq(al_car(CLo), "__xa_b_>=")) andalso
                        (al_nth(1, CLo) =:= Vs) andalso
                        (al_nth(2, CLo) =:= -1152921504606846976) andalso
                        (is_list(CHi) andalso CHi =/= []) andalso
                        al_truthy(xa_air_proper_list_p(CHi)) andalso
                        (xa_list_len(CHi) =:= 3) andalso
                        al_truthy(xa_air_l_sym_eq(al_car(CHi), "__xa_b_<=")) andalso
                        (al_nth(1, CHi) =:= Vs) andalso
                        (al_nth(2, CHi) =:= 1152921504606846975)) of
                        true -> Vs;
                        false -> nil
                    end
            end
    end.

%% Return the immutable lexical variable name of symbol expression `e` when `allow` is true, else nil.
xa_air_l_cond_ref_sym(Allow, E, Env) ->
    case (al_truthy(Allow) andalso
        is_atom(E) andalso
        (not (E =:= nil orelse E =:= [])) andalso
        (not (E =:= true))) of
        true ->
            Sn = al_str(E),
            Vh = xa_sb_get_val(Sn, Env),
            case is_list(Vh) of
                true -> Sn;
                false -> nil
            end;
        false -> nil
    end.

%% Return the proven non-nil refinement kind of an elided `opt:<inner>` parameter named by symbol `e`, else nil.
xa_air_l_known_opt_kind(E, Env, St) ->
    Fb = xa_air_l_st_fbip(St),
    case ((not (is_list(Fb) andalso Fb =/= [])) orelse
        (not al_pairp(al_cdr(Fb))) orelse
        (not al_pairp(al_cdr(al_cdr(Fb)))) orelse
        (not is_atom(E)) orelse
        (E =:= nil orelse E =:= []) orelse
        (E =:= true)) of
        true -> nil;
        false ->
            Km = al_nth(2, Fb),
            Vh = xa_sb_get_val(al_str(E), Env),
            Hit = case (is_list(Vh) andalso (not (Km =:= nil orelse Km =:= []))) of
                true -> xa_sb_get_val(Vh, Km);
                false -> nil
            end,
            case ((is_list(Hit) andalso Hit =/= []) andalso (al_car(Hit) =:= opt)) of
                true -> al_cdr(Hit);
                false -> nil
            end
    end.

%% Lower a boolean condition directly into control-flow branches; under `-g` at the condition's own source line.
xa_air_l_eval_cond(Test, Env, TrueBlk, FalseBlk, AllowT, AllowF, Kstk, St) ->
    case al_null(xa_air_l_st_dbg(St)) of
        true -> xa_air_l_eval_cond_at(Test, Env, TrueBlk, FalseBlk, AllowT, AllowF, Kstk, St);
        false -> xa_dws_l_eval_cond(Test, Env, TrueBlk, FalseBlk, AllowT, AllowF, Kstk, St)
    end.

%% Lower a boolean condition directly into control-flow branches
%% (`and`/`or`/`not`/`null`/comparisons/`h.is`/plain-vec/raw-struct) with type-refinement propagation.
xa_air_l_eval_cond_at(Test, Env, TrueBlk, FalseBlk, AllowT, AllowF, Kstk, St) ->
    case (not ((is_list(Test) andalso Test =/= []) andalso
        al_truthy(xa_air_proper_list_p(Test)) andalso
        is_atom(al_car(Test)))) of
        true ->
            Okind = case al_truthy(AllowT) of
                true -> xa_air_l_known_opt_kind(Test, Env, St);
                false -> nil
            end,
            Rsym = case (Okind =:= nil orelse Okind =:= []) of
                true -> nil;
                false -> xa_air_l_cond_ref_sym(AllowT, Test, Env)
            end,
            xa_air_l_eval(
                Test,
                Env,
                nil,
                1,
                al_cons(['cond-val', TrueBlk, FalseBlk, Env, Rsym, Okind], Kstk),
                St
            );
        false ->
            Hn0 = al_str(al_car(Test)),
            IsAlias = xa_bi_alias_p(Hn0),
            Hn = case al_truthy(IsAlias) of
                true -> xa_bi_name(Hn0);
                false -> Hn0
            end,
            Args = al_cdr(Test),
            FnSigs = xa_air_l_st_fnsigs(St),
            case ((not al_truthy(IsAlias)) andalso (Hn =:= "and")) of
                true -> FxSym = xa_air_l_cond_fixnum_and_sym(Args),
                case (not (FxSym =:= nil orelse FxSym =:= [])) of
                    true -> RefSym = xa_air_l_cond_ref_sym(AllowT, FxSym, Env),
                    xa_air_l_eval(
                        FxSym,
                        Env,
                        nil,
                        1,
                        al_cons(['cond-is', "fix", RefSym, TrueBlk, FalseBlk, Env], Kstk),
                        St
                    );
                    false -> case (Args =:= nil orelse Args =:= []) of
                        true -> St1 = xa_air_l_close_blk(xa_air_l_jump_term(TrueBlk, nil, St), St),
                        xa_air_l_cont(['cond-done', nil, true, nil, Env, Env], Kstk, St1);
                        false -> case al_null(al_cdr(Args)) of
                            true -> xa_air_l_eval_cond(al_car(Args), Env, TrueBlk, FalseBlk, AllowT, AllowF, Kstk, St);
                            false -> Br = xa_air_l_fresh_blk("and_", St),
                            Nxt = al_car(Br),
                            St1_1 = al_cdr(Br),
                            xa_air_l_eval_cond(
                                al_car(Args),
                                Env,
                                Nxt,
                                FalseBlk,
                                true,
                                nil,
                                al_cons(['cond-and-next', Nxt, al_cdr(Args), Env, TrueBlk, FalseBlk, AllowT, AllowF], Kstk),
                                St1_1
                            )
                        end
                    end
                end;
                false -> case ((not al_truthy(IsAlias)) andalso (Hn =:= "or")) of
                    true -> case (Args =:= nil orelse Args =:= []) of
                        true -> St1_2 = xa_air_l_close_blk(xa_air_l_jump_term(FalseBlk, nil, St), St),
                        xa_air_l_cont(['cond-done', nil, nil, true, Env, Env], Kstk, St1_2);
                        false -> case al_null(al_cdr(Args)) of
                            true -> xa_air_l_eval_cond(al_car(Args), Env, TrueBlk, FalseBlk, AllowT, AllowF, Kstk, St);
                            false -> Br_1 = xa_air_l_fresh_blk("or_", St),
                            Nxt_1 = al_car(Br_1),
                            St1_3 = al_cdr(Br_1),
                            xa_air_l_eval_cond(
                                al_car(Args),
                                Env,
                                TrueBlk,
                                Nxt_1,
                                nil,
                                true,
                                al_cons(['cond-or-next', Nxt_1, al_cdr(Args), Env, TrueBlk, FalseBlk, AllowT, AllowF], Kstk),
                                St1_3
                            )
                        end
                    end;
                    false -> case ((not al_truthy(IsAlias)) andalso (Hn =:= "progn")) of
                        true -> xa_air_l_eval_cond_body(Args, Env, TrueBlk, FalseBlk, AllowT, AllowF, nil, Kstk, St);
                        false -> case ((not al_truthy(IsAlias)) andalso
                            ((Hn =:= "let") orelse (Hn =:= "let*")) andalso
                            al_truthy(xa_air_l_cond_let_ok_p((Hn =:= "let*"), Args, St))) of
                            true -> xa_air_l_eval_cond_let((Hn =:= "let*"), Args, Env, TrueBlk, FalseBlk, AllowT, AllowF, Kstk, St);
                            false -> case ((not al_truthy(IsAlias)) andalso (Hn =:= "__xa_plain_vec_p") andalso (xa_list_len(Args) =:= 1)) of
                                true -> A0 = al_car(Args),
                                RefSym_1 = xa_air_l_cond_ref_sym(AllowT, A0, Env),
                                xa_air_l_eval(
                                    A0,
                                    Env,
                                    nil,
                                    1,
                                    al_cons(['cond-plain-vec-p', RefSym_1, TrueBlk, FalseBlk, Env], Kstk),
                                    St
                                );
                                false -> case ((not al_truthy(IsAlias)) andalso
                                    ((Hn =:= "__xa_raw_f64_struct_p") orelse (Hn =:= "__xa_raw_i64_struct_p")) andalso
                                    (xa_list_len(Args) =:= 3) andalso
                                    al_truthy(begin
                                        Nf = al_nth(1, Args),
                                        TagSym = xa_air_l_unwrap_tag_sym(al_nth(2, Args)),
                                        case is_number(Nf) of
                                            true ->
                                                case (not is_float(Nf)) of
                                                    true ->
                                                        case (Nf >= 0) of
                                                            true ->
                                                                case al_truthy(xa_air_l_fixnum_fits((Nf + 1))) of true -> is_atom(TagSym); false -> nil end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end
                                    end)) of
                                    true -> Sub = case (Hn =:= "__xa_raw_f64_struct_p") of
                                        true -> 120;
                                        false -> 152
                                    end,
                                    A0_1 = al_car(Args),
                                    Nf_1 = al_nth(1, Args),
                                    TagSym_1 = xa_air_l_unwrap_tag_sym(al_nth(2, Args)),
                                    RefSym_2 = xa_air_l_cond_ref_sym(AllowT, A0_1, Env),
                                    xa_air_l_eval(
                                        A0_1,
                                        Env,
                                        nil,
                                        1,
                                        al_cons(['cond-raw-struct-p', Sub, Nf_1, TagSym_1, RefSym_2, TrueBlk, FalseBlk, Env], Kstk),
                                        St
                                    );
                                    false -> case ((not al_truthy(IsAlias)) andalso (not al_truthy(xa_air_l_kw_free_p(Hn, Env, FnSigs)))) of
                                        true -> xa_air_l_eval(Test, Env, nil, 1, al_cons(['cond-val', TrueBlk, FalseBlk, Env, nil, nil], Kstk), St);
                                        false -> case ((Hn =:= "not") andalso (xa_list_len(Args) =:= 1)) of
                                            true -> xa_air_l_eval_cond(
                                                al_car(Args),
                                                Env,
                                                FalseBlk,
                                                TrueBlk,
                                                AllowF,
                                                AllowT,
                                                al_cons(['cond-swap'], Kstk),
                                                St
                                            );
                                            false -> case ((Hn =:= "null") andalso (xa_list_len(Args) =:= 1)) of
                                                true -> A0_2 = al_car(Args),
                                                Okind_1 = case al_truthy(AllowF) of
                                                    true -> xa_air_l_known_opt_kind(A0_2, Env, St);
                                                    false -> nil
                                                end,
                                                Rsym_1 = case (Okind_1 =:= nil orelse Okind_1 =:= []) of
                                                    true -> nil;
                                                    false -> xa_air_l_cond_ref_sym(AllowF, A0_2, Env)
                                                end,
                                                xa_air_l_eval(
                                                    A0_2,
                                                    Env,
                                                    nil,
                                                    1,
                                                    al_cons(['cond-null', TrueBlk, FalseBlk, Env, Rsym_1, Okind_1], Kstk),
                                                    St
                                                );
                                                false -> case ((not al_null(xa_air_l_cmp_op(Hn))) andalso (xa_list_len(Args) =:= 2)) of
                                                    true -> Cop = xa_air_l_cmp_op(Hn),
                                                    xa_air_l_eval(
                                                        al_car(Args),
                                                        Env,
                                                        nil,
                                                        1,
                                                        al_cons(['cond-cmp-l', Cop, al_nth(1, Args), Env, TrueBlk, FalseBlk], Kstk),
                                                        St
                                                    );
                                                    false -> case ((not al_null(xa_air_l_pred_kind(Hn))) andalso (xa_list_len(Args) =:= 1)) of
                                                        true -> Pk = xa_air_l_pred_kind(Hn),
                                                        A0_3 = al_car(Args),
                                                        RefSym_3 = case (not (Pk =:= "number")) of
                                                            true -> xa_air_l_cond_ref_sym(AllowT, A0_3, Env);
                                                            false -> nil
                                                        end,
                                                        xa_air_l_eval(
                                                            A0_3,
                                                            Env,
                                                            nil,
                                                            1,
                                                            al_cons(['cond-is', Pk, RefSym_3, TrueBlk, FalseBlk, Env], Kstk),
                                                            St
                                                        );
                                                        false -> xa_air_l_eval(Test, Env, nil, 1, al_cons(['cond-val', TrueBlk, FalseBlk, Env, nil, nil], Kstk), St)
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

%% Lower a `progn`/`let` body in test position: earlier forms as discarded values, the final form as the condition.
%% `outer-env` is nil when the body binds nothing (its branch scopes then stand), else the scope of the `let` itself:
%% the condition's scopes and refinement mention the `let` names, so the `cond-env-exit` frame reports `outer-env`.
xa_air_l_eval_cond_body(Body, Env, TrueBlk, FalseBlk, AllowT, AllowF, OuterEnv, Kstk, St) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> St1 = xa_air_l_close_blk(xa_air_l_jump_term(FalseBlk, nil, St), St),
        Oe = case (OuterEnv =:= nil orelse OuterEnv =:= []) of
            true -> Env;
            false -> OuterEnv
        end,
        xa_air_l_cont(['cond-done', nil, nil, true, Oe, Oe], Kstk, St1);
        false -> case al_null(al_cdr(Body)) of
            true -> xa_air_l_eval_cond(
                al_car(Body),
                Env,
                TrueBlk,
                FalseBlk,
                AllowT,
                AllowF,
                case (OuterEnv =:= nil orelse OuterEnv =:= []) of
                    true -> Kstk;
                    false -> al_cons(['cond-env-exit', OuterEnv], Kstk)
                end,
                St
            );
            false -> xa_air_l_eval(
                al_car(Body),
                Env,
                nil,
                1,
                al_cons(['cond-seq', al_cdr(Body), Env, TrueBlk, FalseBlk, AllowT, AllowF, OuterEnv], Kstk),
                St
            )
        end
    end.

%% True for a well-formed `let`/`let*` (proper binding list, every binding parseable, no duplicate `let` names) that
%% binds no `__xa_setq`-assigned name (whose mutable slot would add block arguments to the condition's edges).
xa_air_l_cond_let_ok_p(SeqP, Args, St) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_truthy(xa_air_proper_list_p(al_car(Args))) of
                true ->
                    case al_truthy(xa_air_l_cond_let_binds_ok_p(al_car(Args), xa_air_l_st_setqnames(St))) of
                        true ->
                            case SeqP of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (not al_truthy(xa_air_err_p(xa_air_l_check_let_binds(al_car(Args), #{}))))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when every binding parses and none of the bound names is in the setq name set `sq`.
xa_air_l_cond_let_binds_ok_p(Bs, Sq) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false ->
            Bn = xa_air_l_let_bind_name(al_car(Bs)),
            case (not (Bn =:= nil orelse Bn =:= [])) of
                true ->
                    case ((Sq =:= nil orelse Sq =:= []) orelse al_null(xa_sb_has_p(al_car(Bn), Sq))) of
                        true ->
                            xa_air_l_cond_let_binds_ok_p(al_cdr(Bs), Sq);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Lower a well-formed `let`/`let*` in test position: bindings evaluate exactly as in value position, then the body
%% runs in test position (`xa-air-l-eval-cond-body`) and the branch scopes revert to `env`.
xa_air_l_eval_cond_let(SeqP, Args, Env, TrueBlk, FalseBlk, AllowT, AllowF, Kstk, St) ->
    Bs = al_car(Args),
    Body = al_cdr(Args),
    case (Bs =:= nil orelse Bs =:= []) of
        true -> xa_air_l_eval_cond_body(Body, Env, TrueBlk, FalseBlk, AllowT, AllowF, nil, Kstk, St);
        false ->
            B0 = xa_air_l_let_bind_name(al_car(Bs)),
            xa_air_l_eval(
                al_nth(1, B0),
                Env,
                nil,
                1,
                al_cons(case al_truthy(SeqP) of
                    true -> ['cond-letstar-rhs', al_car(B0), al_cdr(Bs), Body, Env, TrueBlk, FalseBlk, AllowT, AllowF, Env];
                    false -> ['cond-let-rhs', al_car(B0), al_cdr(Bs), nil, Body, Env, TrueBlk, FalseBlk, AllowT, AllowF]
                end, Kstk),
                St
            )
    end.

%% Emit a chain of `h.null?`/`h.eq`/`h.equal` branches testing a `case` subject against one clause's literal keys.
xa_air_l_eval_case_keys(Keys, Subj, HitBlk, NextBlk, Env, Kstk, St) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true ->
            St1 = xa_air_l_close_blk(xa_air_l_jump_term(NextBlk, nil, St), St),
            xa_air_l_cont(['case-keys-done'], Kstk, St1);
        false ->
            K = al_car(Keys),
            Rem = al_cdr(Keys),
            Kr = case (K =:= nil orelse K =:= []) of
                true -> xa_air_l_emit1("c", "b1", "h.null?", [[var, Subj]], St);
                false -> case (K =:= true) of
                    true -> R0 = xa_air_l_emit_t(St),
                    R1 = xa_air_l_emit1("c", "b1", "h.eq", [[var, Subj], [var, al_car(R0)]], al_cdr(R0)),
                    R1;
                    false -> case (is_number(K) andalso al_truthy(xa_air_l_fixnum_fits(K))) of
                        true -> R0_1 = xa_air_l_emit_int(K, St),
                        R1_1 = xa_air_l_emit1("c", "b1", "h.eq", [[var, Subj], [var, al_car(R0_1)]], al_cdr(R0_1)),
                        R1_1;
                        false -> case is_atom(K) of
                            true -> R0_2 = xa_air_l_emit_sym(al_str(K), St),
                            R1_2 = xa_air_l_emit1("c", "b1", "h.eq", [[var, Subj], [var, al_car(R0_2)]], al_cdr(R0_2)),
                            R1_2;
                            false -> R0_3 = xa_air_l_quote_eval(K, St),
                            R1_3 = xa_air_l_emit1("c", "b1", "h.equal", [[var, Subj], [var, al_car(R0_3)]], al_cdr(R0_3)),
                            R1_3
                        end
                    end
                end
            end,
            Cvar = al_car(Kr),
            St1_1 = al_cdr(Kr),
            case (Rem =:= nil orelse Rem =:= []) of
                true ->
                    St2 = xa_air_l_close_blk(xa_air_l_br_term(Cvar, HitBlk, NextBlk, St1_1), St1_1),
                    xa_air_l_cont(['case-keys-done'], Kstk, St2);
                false ->
                    Br = xa_air_l_fresh_blk("ck_", St1_1),
                    Nk = al_car(Br),
                    _Th1 = Br,
                    _Th2 = al_cdr(_Th1),
                    _Th3 = xa_air_l_close_blk(xa_air_l_br_term(Cvar, HitBlk, Nk, al_cdr(Br)), _Th2),
                    _Th4 = xa_air_l_open_blk_mut(Nk, nil, nil, _Th3),
                    xa_air_l_eval_case_keys(Rem, Subj, HitBlk, NextBlk, Env, Kstk, _Th4)
            end
    end.

%% Advance lowering through `case` clauses one by one, dispatching key tests or default/fallback `nil` arms.
xa_air_l_step_case_clause(Cls, Subj, Env, InTail, WantMv, Jblk, Jcnt, Kstk, St) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            Nr = xa_air_l_emit_nil(St),
            xa_air_l_return(
                [ok, al_car(Nr)],
                InTail,
                WantMv,
                al_cons(['cond-def-end', InTail, WantMv, Jblk, Jcnt], Kstk),
                al_cdr(Nr)
            );
        false ->
            Cl = al_car(Cls),
            Rem = al_cdr(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl)))) of
                true -> xa_air_l_cont([err, "air-lower: malformed case clause"], Kstk, St);
                false ->
                    Hd = al_car(Cl),
                    Body = al_cdr(Cl),
                    case al_truthy(xa_air_l_is_case_default_p(Hd)) of
                        true -> xa_air_l_eval_seq(
                            Body,
                            Env,
                            InTail,
                            WantMv,
                            al_cons(['cond-def-end', InTail, WantMv, Jblk, Jcnt], Kstk),
                            St
                        );
                        false -> case ((is_list(Hd) andalso Hd =/= []) andalso (not al_truthy(xa_air_proper_list_p(Hd)))) of
                            true -> xa_air_l_cont([err, "air-lower: malformed case key list"], Kstk, St);
                            false -> Keys = case (Hd =:= nil orelse Hd =:= []) of
                                true -> nil;
                                false -> case (is_list(Hd) andalso Hd =/= []) of
                                    true -> Hd;
                                    false -> [Hd]
                                end
                            end,
                            case (Keys =:= nil orelse Keys =:= []) of
                                true -> xa_air_l_step_case_clause(Rem, Subj, Env, InTail, WantMv, Jblk, Jcnt, Kstk, St);
                                false ->
                                    Brh = xa_air_l_fresh_blk("chit_", St),
                                    HitB = al_car(Brh),
                                    Brn = xa_air_l_fresh_blk("cnxt_", al_cdr(Brh)),
                                    NxtB = al_car(Brn),
                                    St1 = al_cdr(Brn),
                                    xa_air_l_eval_case_keys(
                                        Keys,
                                        Subj,
                                        HitB,
                                        NxtB,
                                        Env,
                                        al_cons(['case-after-keys', HitB, NxtB, Body, Rem, Subj, Env, InTail, WantMv, Jblk, Jcnt], Kstk),
                                        St1
                                    )
                            end
                        end
                    end
            end
    end.

%% Advance lowering through `cond` clauses, handling default clauses, 1-element value-returning tests,
%% and guarded test/body arms.
xa_air_l_step_cond_clause(Cls, Env, InTail, WantMv, Jblk, Jcnt, Kstk, St) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            Nr = xa_air_l_emit_nil(St),
            xa_air_l_return(
                [ok, al_car(Nr)],
                InTail,
                WantMv,
                al_cons(['cond-def-end', InTail, WantMv, Jblk, Jcnt], Kstk),
                al_cdr(Nr)
            );
        false ->
            Cl = al_car(Cls),
            Rem = al_cdr(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl)))) of
                true -> xa_air_l_cont([err, "air-lower: malformed cond clause"], Kstk, St);
                false ->
                    Tst = al_car(Cl),
                    Body = al_cdr(Cl),
                    case al_truthy(xa_air_l_is_cond_default_p(Tst, Env, xa_air_l_st_fnsigs(St))) of
                        true -> case (Body =:= nil orelse Body =:= []) of
                            true ->
                                Tr = xa_air_l_emit_t(St),
                                xa_air_l_return(
                                    [ok, al_car(Tr)],
                                    InTail,
                                    WantMv,
                                    al_cons(['cond-def-end', InTail, WantMv, Jblk, Jcnt], Kstk),
                                    al_cdr(Tr)
                                );
                            false ->
                                xa_air_l_eval_seq(
                                    Body,
                                    Env,
                                    InTail,
                                    WantMv,
                                    al_cons(['cond-def-end', InTail, WantMv, Jblk, Jcnt], Kstk),
                                    St
                                )
                        end;
                        false -> case ((not (Body =:= nil orelse Body =:= [])) andalso (is_number(Tst) orelse is_list(Tst))) of
                            true -> xa_air_l_eval_seq(
                                Body,
                                Env,
                                InTail,
                                WantMv,
                                al_cons(['cond-def-end', InTail, WantMv, Jblk, Jcnt], Kstk),
                                St
                            );
                            false -> case (Body =:= nil orelse Body =:= []) of
                                true -> xa_air_l_eval(
                                    Tst,
                                    Env,
                                    nil,
                                    1,
                                    al_cons(['cond-1test', Rem, Env, InTail, WantMv, Jblk, Jcnt], Kstk),
                                    St
                                );
                                false -> Brt = xa_air_l_fresh_blk("cth_", St),
                                ThnB = al_car(Brt),
                                Bre = xa_air_l_fresh_blk("cel_", al_cdr(Brt)),
                                ElsB = al_car(Bre),
                                St1 = al_cdr(Bre),
                                xa_air_l_eval_cond(
                                    Tst,
                                    Env,
                                    ThnB,
                                    ElsB,
                                    true,
                                    true,
                                    al_cons(['cond-after-test', ThnB, ElsB, Body, Rem, Env, InTail, WantMv, Jblk, Jcnt], Kstk),
                                    St1
                                )
                            end
                        end
                    end
            end
    end.

%% Return t when `rt-name` is one of the 13 scalar FFI builtins lowered inline to AIR-L.
xa_air_l_ffi_inline_p(RtName) ->
    ((RtName =:= "rt_ffi_ptr_add") orelse
        (RtName =:= "rt_ffi_read_i64") orelse
        (RtName =:= "rt_ffi_read_i64_fx") orelse
        (RtName =:= "rt_ffi_write_i64") orelse
        (RtName =:= "rt_ffi_read_i32") orelse
        (RtName =:= "rt_ffi_read_u32") orelse
        (RtName =:= "rt_ffi_write_i32") orelse
        (RtName =:= "rt_ffi_read_u8") orelse
        (RtName =:= "rt_ffi_write_u8") orelse
        (RtName =:= "rt_ffi_read_u32_be") orelse
        (RtName =:= "rt_ffi_write_u32_be") orelse
        (RtName =:= "rt_ffi_read_u64_be") orelse
        (RtName =:= "rt_ffi_write_u64_be")).

%% Shared helper: convert the fixnum-sum result `(sum . st)` from `xa-air-l-emit-ffi-addr-guard` into a
%% cap-ffi-tagged raw foreign pointer; returns `(ptr-var . st)` for the open fast block.
xa_air_l_emit_ffi_addr_ptr(Gr) ->
    Addr = xa_air_l_emit1("ffa", "i64", "l.shr", [[var, al_car(Gr)], ['imm-i', 3]], al_cdr(Gr)),
    xa_air_l_emit1_attrs(
        "ffp",
        "ptr",
        "l.i64.to.ptr",
        [[var, al_car(Addr)]],
        [["cap", "ffi"]],
        al_cdr(Addr)
    ).

%% Shared helper: from `(sum wp wo st)` produced by `xa-air-l-emit-ffi-addr-guard`, emit base `ptr`
%% (`(l.i64.to.ptr (l.shr wp 3))`) and signed byte offset `(l.sar wo 3)` returning `(list ptr off st)`.
% local
xa_air_l_emit_ffi_base_off(Wp, Wo, St) ->
    Base = xa_air_l_emit1("ffb", "i64", "l.shr", [[var, Wp], ['imm-i', 3]], St),
    Ptr = xa_air_l_emit1_attrs(
        "ffp",
        "ptr",
        "l.i64.to.ptr",
        [[var, al_car(Base)]],
        [["cap", "ffi"]],
        al_cdr(Base)
    ),
    Off = xa_air_l_emit1("ffo", "i64", "l.sar", [[var, Wo], ['imm-i', 3]], al_cdr(Ptr)),
    [al_car(Ptr), al_car(Off), al_cdr(Off)].

%% Guard inline scalar FFI base pointer and offset as fixnums with `wp > 0` and non-wrapping sum; branch to
%% `b-cold` on any edge case and leave the fast block open returning `(list sum wp wo st)`.
xa_air_l_emit_ffi_addr_guard(Pv, Offv, AllowZeroSumP, BCold, St) ->
    Wpr = xa_air_l_emit1("fpw", "i64", "l.val.bits", [[var, Pv]], St),
    Wp = al_car(Wpr),
    Ptg = xa_air_l_emit1("fpt", "i64", "l.and", [[var, Wp], ['imm-i', 7]], al_cdr(Wpr)),
    Pfix = xa_air_l_emit1("fpf", "b1", "l.eq", [[var, al_car(Ptg)], ['imm-i', 0]], al_cdr(Ptg)),
    Bp1 = xa_air_l_fresh_blk("ffp_", al_cdr(Pfix)),
    St1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[var, al_car(Pfix)], ['blk-ref', al_car(Bp1), nil], ['blk-ref', BCold, nil]],
            nil,
            nil
        ),
        al_cdr(Bp1)
    ),
    St1o = xa_air_l_open_blk(al_car(Bp1), nil, nil, St1),
    Ppos = xa_air_l_emit1("fpp", "b1", "l.gt", [[var, Wp], ['imm-i', 0]], St1o),
    Bp2 = xa_air_l_fresh_blk("ffo_", al_cdr(Ppos)),
    St2 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[var, al_car(Ppos)], ['blk-ref', al_car(Bp2), nil], ['blk-ref', BCold, nil]],
            nil,
            nil
        ),
        al_cdr(Bp2)
    ),
    St2o = xa_air_l_open_blk(al_car(Bp2), nil, nil, St2),
    Wor = xa_air_l_emit1("fow", "i64", "l.val.bits", [[var, Offv]], St2o),
    Wo = al_car(Wor),
    Otg = xa_air_l_emit1("fot", "i64", "l.and", [[var, Wo], ['imm-i', 7]], al_cdr(Wor)),
    Ofix = xa_air_l_emit1("fof", "b1", "l.eq", [[var, al_car(Otg)], ['imm-i', 0]], al_cdr(Otg)),
    Bp3 = xa_air_l_fresh_blk("ffs_", al_cdr(Ofix)),
    St3 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[var, al_car(Ofix)], ['blk-ref', al_car(Bp3), nil], ['blk-ref', BCold, nil]],
            nil,
            nil
        ),
        al_cdr(Bp3)
    ),
    St3o = xa_air_l_open_blk(al_car(Bp3), nil, nil, St3),
    Sumr = xa_air_l_emit1("fsu", "i64", "l.add", [[var, Wp], [var, Wo]], St3o),
    Sum = al_car(Sumr),
    Sok = xa_air_l_emit1(
        "fsk",
        "b1",
        case al_truthy(AllowZeroSumP) of
            true -> "l.ge";
            false -> "l.gt"
        end,
        [[var, Sum], ['imm-i', 0]],
        al_cdr(Sumr)
    ),
    Bfast = xa_air_l_fresh_blk("fff_", al_cdr(Sok)),
    St4 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[var, al_car(Sok)], ['blk-ref', al_car(Bfast), nil], ['blk-ref', BCold, nil]],
            nil,
            nil
        ),
        al_cdr(Bfast)
    ),
    [Sum, Wp, Wo, xa_air_l_open_blk(al_car(Bfast), nil, nil, St4)].

%% Guard an inline FFI write value as a fixnum (and in `[0..255]` when `u8-p` is true), branching to
%% `b-cold` on failure and returning `(wv . st)` in the open fast block.
xa_air_l_emit_ffi_val_guard(Vv, U8P, BCold, St) ->
    Wvr = xa_air_l_emit1("fvw", "i64", "l.val.bits", [[var, Vv]], St),
    Wv = al_car(Wvr),
    Vtg = xa_air_l_emit1("fvt", "i64", "l.and", [[var, Wv], ['imm-i', 7]], al_cdr(Wvr)),
    Vfix = xa_air_l_emit1("fvf", "b1", "l.eq", [[var, al_car(Vtg)], ['imm-i', 0]], al_cdr(Vtg)),
    Bv1 = xa_air_l_fresh_blk("ffv_", al_cdr(Vfix)),
    St1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[var, al_car(Vfix)], ['blk-ref', al_car(Bv1), nil], ['blk-ref', BCold, nil]],
            nil,
            nil
        ),
        al_cdr(Bv1)
    ),
    St1o = xa_air_l_open_blk(al_car(Bv1), nil, nil, St1),
    case (U8P =:= nil orelse U8P =:= []) of
        true -> al_cons(Wv, St1o);
        false ->
            Vok = xa_air_l_emit1("fvu", "b1", "l.ule", [[var, Wv], ['imm-i', 2040]], St1o),
            Bv2 = xa_air_l_fresh_blk("ffb_", al_cdr(Vok)),
            St2 = xa_air_l_close_blk(
                xa_air_mk_term(
                    "br",
                    [[var, al_car(Vok)], ['blk-ref', al_car(Bv2), nil], ['blk-ref', BCold, nil]],
                    nil,
                    nil
                ),
                al_cdr(Bv2)
            ),
            al_cons(Wv, xa_air_l_open_blk(al_car(Bv2), nil, nil, St2))
    end.

%% Emit the cold `call.rt` fallback block for an inline scalar FFI op and open `b-join` with its `val` result.
xa_air_l_emit_ffi_cold_join(RtName, Vnames, BCold, BJoin, St) ->
    Stc = xa_air_l_open_blk(BCold, nil, ["cold"], St),
    Cargs = al_cons(['imm-sym', RtName], xa_air_l_map_vars(Vnames, nil)),
    Cr = xa_air_l_emit1_attrs("ffc", "val", "call.rt", Cargs, [["cap", "ffi"]], Stc),
    St1 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [['blk-ref', BJoin, [[var, al_car(Cr)]]]], nil, nil),
        al_cdr(Cr)
    ),
    Resr = xa_air_l_fresh_val("ffr_", St1),
    al_cons(al_car(Resr), xa_air_l_open_blk(BJoin, [[al_car(Resr), "val", nil]], nil, al_cdr(Resr))).

%% Lower 32-bit scalar FFI ops (`rt_ffi_read_i32`, `rt_ffi_read_u32`, `rt_ffi_read_u32_be`, `rt_ffi_write_i32`, `rt_ffi_write_u32_be`) to inline AIR-L.
% local
xa_air_l_emit_ffi_i32(RtName, Pv, Offv, Vnames, BCold, BJoin, St0) ->
    case ((RtName =:= "rt_ffi_write_i32") orelse (RtName =:= "rt_ffi_write_u32_be")) of
        true ->
            BeP = (RtName =:= "rt_ffi_write_u32_be"),
            Gr = xa_air_l_emit_ffi_addr_guard(Pv, Offv, nil, BCold, St0),
            Vr = xa_air_l_emit_ffi_val_guard(al_nth(2, Vnames), nil, BCold, al_nth(3, Gr)),
            Iv = xa_air_l_emit1("ffi", "i64", "l.sar", [[var, al_car(Vr)], ['imm-i', 3]], al_cdr(Vr)),
            Ok = case al_truthy(BeP) of
                true -> xa_air_l_emit1("ffq", "b1", "l.ule", [[var, al_car(Iv)], ['imm-i', 4294967295]], al_cdr(Iv));
                false ->
                    Adj = xa_air_l_emit1("ffa", "i64", "l.add", [[var, al_car(Iv)], ['imm-i', 2147483648]], al_cdr(Iv)),
                    xa_air_l_emit1("ffq", "b1", "l.ule", [[var, al_car(Adj)], ['imm-i', 6442450943]], al_cdr(Adj))
            end,
            Bok = xa_air_l_fresh_blk("ffok_", al_cdr(Ok)),
            St1 = xa_air_l_close_blk(
                xa_air_mk_term(
                    "br",
                    [[var, al_car(Ok)], ['blk-ref', al_car(Bok), nil], ['blk-ref', BCold, nil]],
                    nil,
                    nil
                ),
                al_cdr(Bok)
            ),
            Bo = xa_air_l_emit_ffi_base_off(
                al_nth(1, Gr),
                al_nth(2, Gr),
                xa_air_l_open_blk(al_car(Bok), nil, nil, St1)
            ),
            Wv0 = xa_air_l_emit1("ffw", "i32", "l.trunc", [['imm-type', "i32"], [var, al_car(Iv)]], al_nth(2, Bo)),
            Wv = case al_truthy(BeP) of
                true -> xa_air_l_emit1("ffbs", "i32", "l.bswap", [[var, al_car(Wv0)]], al_cdr(Wv0));
                false -> Wv0
            end,
            Sts = xa_air_l_emit_0(
                "l.storex",
                [
                    ['imm-type', "i32"],
                    [var, al_nth(0, Bo)],
                    [var, al_nth(1, Bo)],
                    ['imm-i', 1],
                    ['imm-i', 0],
                    [var, al_car(Wv)]
                ],
                al_cdr(Wv)
            ),
            Nr = xa_air_l_emit_nil(Sts),
            Stf = xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', BJoin, [[var, al_car(Nr)]]]], nil, nil),
                al_cdr(Nr)
            ),
            xa_air_l_emit_ffi_cold_join(RtName, Vnames, BCold, BJoin, Stf);
        false ->
            BeP_1 = (RtName =:= "rt_ffi_read_u32_be"),
            Gr_1 = xa_air_l_emit_ffi_addr_guard(Pv, Offv, nil, BCold, St0),
            Bo_1 = xa_air_l_emit_ffi_base_off(al_nth(1, Gr_1), al_nth(2, Gr_1), al_nth(3, Gr_1)),
            Wr0 = xa_air_l_emit1(
                "ffw",
                "i32",
                "l.loadx",
                [['imm-type', "i32"], [var, al_nth(0, Bo_1)], [var, al_nth(1, Bo_1)], ['imm-i', 1], ['imm-i', 0]],
                al_nth(2, Bo_1)
            ),
            Wr = case al_truthy(BeP_1) of
                true -> xa_air_l_emit1("ffbs", "i32", "l.bswap", [[var, al_car(Wr0)]], al_cdr(Wr0));
                false -> Wr0
            end,
            Exop = case (RtName =:= "rt_ffi_read_i32") of
                true -> "l.sext";
                false -> "l.zext"
            end,
            Xr = xa_air_l_emit1("ffz", "i64", Exop, [['imm-type', "i64"], [var, al_car(Wr)]], al_cdr(Wr)),
            Sh = xa_air_l_emit1("ffh", "i64", "l.shl", [[var, al_car(Xr)], ['imm-i', 3]], al_cdr(Xr)),
            Fwr = xa_air_l_emit1_attrs("ffx", "val", "l.fix.word", [[var, al_car(Sh)]], [["tag0", true]], al_cdr(Sh)),
            Stf_1 = xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', BJoin, [[var, al_car(Fwr)]]]], nil, nil),
                al_cdr(Fwr)
            ),
            xa_air_l_emit_ffi_cold_join(RtName, Vnames, BCold, BJoin, Stf_1)
    end.

%% Lower big-endian 64-bit unsigned FFI ops (`rt_ffi_read_u64_be`, `rt_ffi_write_u64_be`) to inline AIR-L with `l.bswap`.
% local
xa_air_l_emit_ffi_u64_be(RtName, Pv, Offv, Vnames, BCold, BJoin, St0) ->
    case (RtName =:= "rt_ffi_write_u64_be") of
        true ->
            Gr = xa_air_l_emit_ffi_addr_guard(Pv, Offv, nil, BCold, St0),
            Vr = xa_air_l_emit_ffi_val_guard(al_nth(2, Vnames), nil, BCold, al_nth(3, Gr)),
            Ok = xa_air_l_emit1("ffq", "b1", "l.ge", [[var, al_car(Vr)], ['imm-i', 0]], al_cdr(Vr)),
            Bok = xa_air_l_fresh_blk("ffok_", al_cdr(Ok)),
            St1 = xa_air_l_close_blk(
                xa_air_mk_term(
                    "br",
                    [[var, al_car(Ok)], ['blk-ref', al_car(Bok), nil], ['blk-ref', BCold, nil]],
                    nil,
                    nil
                ),
                al_cdr(Bok)
            ),
            Bo = xa_air_l_emit_ffi_base_off(
                al_nth(1, Gr),
                al_nth(2, Gr),
                xa_air_l_open_blk(al_car(Bok), nil, nil, St1)
            ),
            Iv = xa_air_l_emit1("ffi", "i64", "l.shr", [[var, al_car(Vr)], ['imm-i', 3]], al_nth(2, Bo)),
            Sw = xa_air_l_emit1("ffbs", "i64", "l.bswap", [[var, al_car(Iv)]], al_cdr(Iv)),
            Sts = xa_air_l_emit_0(
                "l.storex",
                [
                    ['imm-type', "i64"],
                    [var, al_nth(0, Bo)],
                    [var, al_nth(1, Bo)],
                    ['imm-i', 1],
                    ['imm-i', 0],
                    [var, al_car(Sw)]
                ],
                al_cdr(Sw)
            ),
            Nr = xa_air_l_emit_nil(Sts),
            Stf = xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', BJoin, [[var, al_car(Nr)]]]], nil, nil),
                al_cdr(Nr)
            ),
            xa_air_l_emit_ffi_cold_join(RtName, Vnames, BCold, BJoin, Stf);
        false ->
            Gr_1 = xa_air_l_emit_ffi_addr_guard(Pv, Offv, nil, BCold, St0),
            Bo_1 = xa_air_l_emit_ffi_base_off(al_nth(1, Gr_1), al_nth(2, Gr_1), al_nth(3, Gr_1)),
            Raw0 = xa_air_l_emit1(
                "ffv",
                "i64",
                "l.loadx",
                [['imm-type', "i64"], [var, al_nth(0, Bo_1)], [var, al_nth(1, Bo_1)], ['imm-i', 1], ['imm-i', 0]],
                al_nth(2, Bo_1)
            ),
            Raw = xa_air_l_emit1("ffbs", "i64", "l.bswap", [[var, al_car(Raw0)]], al_cdr(Raw0)),
            Fits = xa_air_l_emit1(
                "ffq",
                "b1",
                "l.ult",
                [[var, al_car(Raw)], ['imm-i', 1152921504606846976]],
                al_cdr(Raw)
            ),
            Bok_1 = xa_air_l_fresh_blk("ffok_", al_cdr(Fits)),
            St1_1 = xa_air_l_close_blk(
                xa_air_mk_term(
                    "br",
                    [[var, al_car(Fits)], ['blk-ref', al_car(Bok_1), nil], ['blk-ref', BCold, nil]],
                    nil,
                    nil
                ),
                al_cdr(Bok_1)
            ),
            Sh = xa_air_l_emit1(
                "ffh",
                "i64",
                "l.shl",
                [[var, al_car(Raw)], ['imm-i', 3]],
                xa_air_l_open_blk(al_car(Bok_1), nil, nil, St1_1)
            ),
            Fwr = xa_air_l_emit1_attrs("ffx", "val", "l.fix.word", [[var, al_car(Sh)]], [["tag0", true]], al_cdr(Sh)),
            Stf_1 = xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', BJoin, [[var, al_car(Fwr)]]]], nil, nil),
                al_cdr(Fwr)
            ),
            xa_air_l_emit_ffi_cold_join(RtName, Vnames, BCold, BJoin, Stf_1)
    end.

%% Lower scalar integer FFI builtins (`ffi-ptr-add`, `ffi-read/write-i64`, `ffi-read-i64-fx`, `ffi-read/write-i32/u32`, `ffi-read/write-u32/u64-be`, `ffi-read/write-u8`) to inline AIR-L fast paths,
%% using `call.rt rt_ffi_*` on edge cases and, for memory accesses, in a Tier-1 sandbox (its entry gate refuses).
xa_air_l_emit_ffi_scalar(RtName, Vnames, St) ->
    Bc = xa_air_l_fresh_blk("ffcl_", St),
    Bj = xa_air_l_fresh_blk("ffjn_", al_cdr(Bc)),
    BCold = al_car(Bc),
    BJoin = al_car(Bj),
    St0 = case (RtName =:= "rt_ffi_ptr_add") of
        true -> al_cdr(Bj);
        false -> xa_air_l_emit_sb2_br(BCold, al_cdr(Bj))
    end,
    Pv = al_nth(0, Vnames),
    Offv = al_nth(1, Vnames),
    case ((RtName =:= "rt_ffi_read_i32") orelse
        (RtName =:= "rt_ffi_read_u32") orelse
        (RtName =:= "rt_ffi_write_i32") orelse
        (RtName =:= "rt_ffi_read_u32_be") orelse
        (RtName =:= "rt_ffi_write_u32_be")) of
        true -> xa_air_l_emit_ffi_i32(RtName, Pv, Offv, Vnames, BCold, BJoin, St0);
        false -> case ((RtName =:= "rt_ffi_read_u64_be") orelse (RtName =:= "rt_ffi_write_u64_be")) of
            true -> xa_air_l_emit_ffi_u64_be(RtName, Pv, Offv, Vnames, BCold, BJoin, St0);
            false -> case (RtName =:= "rt_ffi_ptr_add") of
                true -> Gr = xa_air_l_emit_ffi_addr_guard(Pv, Offv, true, BCold, St0),
                Fwr = xa_air_l_emit1_attrs(
                    "ffx",
                    "val",
                    "l.fix.word",
                    [[var, al_car(Gr)]],
                    [["tag0", true]],
                    al_nth(3, Gr)
                ),
                Stf = xa_air_l_close_blk(
                    xa_air_mk_term("jump", [['blk-ref', BJoin, [[var, al_car(Fwr)]]]], nil, nil),
                    al_cdr(Fwr)
                ),
                xa_air_l_emit_ffi_cold_join(RtName, Vnames, BCold, BJoin, Stf);
                false -> case ((RtName =:= "rt_ffi_read_i64") orelse (RtName =:= "rt_ffi_read_i64_fx")) of
                    true -> Gr_1 = xa_air_l_emit_ffi_addr_guard(Pv, Offv, nil, BCold, St0),
                    Bo = xa_air_l_emit_ffi_base_off(al_nth(1, Gr_1), al_nth(2, Gr_1), al_nth(3, Gr_1)),
                    Raw = xa_air_l_emit1(
                        "ffv",
                        "i64",
                        "l.loadx",
                        [['imm-type', "i64"], [var, al_nth(0, Bo)], [var, al_nth(1, Bo)], ['imm-i', 1], ['imm-i', 0]],
                        al_nth(2, Bo)
                    ),
                    Sh = xa_air_l_emit1("ffh", "i64", "l.shl", [[var, al_car(Raw)], ['imm-i', 3]], al_cdr(Raw)),
                    Chk = xa_air_l_emit1("ffk", "i64", "l.sar", [[var, al_car(Sh)], ['imm-i', 3]], al_cdr(Sh)),
                    Fits = xa_air_l_emit1("ffq", "b1", "l.eq", [[var, al_car(Chk)], [var, al_car(Raw)]], al_cdr(Chk)),
                    Bok = xa_air_l_fresh_blk("ffok_", al_cdr(Fits)),
                    St1 = xa_air_l_close_blk(
                        xa_air_mk_term(
                            "br",
                            [[var, al_car(Fits)], ['blk-ref', al_car(Bok), nil], ['blk-ref', BCold, nil]],
                            nil,
                            nil
                        ),
                        al_cdr(Bok)
                    ),
                    Fwr_1 = xa_air_l_emit1_attrs(
                        "ffx",
                        "val",
                        "l.fix.word",
                        [[var, al_car(Sh)]],
                        [["tag0", true]],
                        xa_air_l_open_blk(al_car(Bok), nil, nil, St1)
                    ),
                    Stf_1 = xa_air_l_close_blk(
                        xa_air_mk_term("jump", [['blk-ref', BJoin, [[var, al_car(Fwr_1)]]]], nil, nil),
                        al_cdr(Fwr_1)
                    ),
                    xa_air_l_emit_ffi_cold_join(RtName, Vnames, BCold, BJoin, Stf_1);
                    false -> case (RtName =:= "rt_ffi_write_i64") of
                        true -> Gr_2 = xa_air_l_emit_ffi_addr_guard(Pv, Offv, nil, BCold, St0),
                        Vr = xa_air_l_emit_ffi_val_guard(al_nth(2, Vnames), nil, BCold, al_nth(3, Gr_2)),
                        Bo_1 = xa_air_l_emit_ffi_base_off(al_nth(1, Gr_2), al_nth(2, Gr_2), al_cdr(Vr)),
                        Iv = xa_air_l_emit1("ffi", "i64", "l.sar", [[var, al_car(Vr)], ['imm-i', 3]], al_nth(2, Bo_1)),
                        Sts = xa_air_l_emit_0(
                            "l.storex",
                            [
                                ['imm-type', "i64"],
                                [var, al_nth(0, Bo_1)],
                                [var, al_nth(1, Bo_1)],
                                ['imm-i', 1],
                                ['imm-i', 0],
                                [var, al_car(Iv)]
                            ],
                            al_cdr(Iv)
                        ),
                        Nr = xa_air_l_emit_nil(Sts),
                        Stf_2 = xa_air_l_close_blk(
                            xa_air_mk_term("jump", [['blk-ref', BJoin, [[var, al_car(Nr)]]]], nil, nil),
                            al_cdr(Nr)
                        ),
                        xa_air_l_emit_ffi_cold_join(RtName, Vnames, BCold, BJoin, Stf_2);
                        false -> case (RtName =:= "rt_ffi_read_u8") of
                            true -> Gr_3 = xa_air_l_emit_ffi_addr_guard(Pv, Offv, nil, BCold, St0),
                            Bo_2 = xa_air_l_emit_ffi_base_off(al_nth(1, Gr_3), al_nth(2, Gr_3), al_nth(3, Gr_3)),
                            Br = xa_air_l_emit1(
                                "ffb",
                                "i8",
                                "l.loadx",
                                [['imm-type', "i8"], [var, al_nth(0, Bo_2)], [var, al_nth(1, Bo_2)], ['imm-i', 1], ['imm-i', 0]],
                                al_nth(2, Bo_2)
                            ),
                            Zr = xa_air_l_emit1("ffz", "i64", "l.zext", [['imm-type', "i64"], [var, al_car(Br)]], al_cdr(Br)),
                            Sh_1 = xa_air_l_emit1("ffh", "i64", "l.shl", [[var, al_car(Zr)], ['imm-i', 3]], al_cdr(Zr)),
                            Fwr_2 = xa_air_l_emit1_attrs(
                                "ffx",
                                "val",
                                "l.fix.word",
                                [[var, al_car(Sh_1)]],
                                [["tag0", true]],
                                al_cdr(Sh_1)
                            ),
                            Stf_3 = xa_air_l_close_blk(
                                xa_air_mk_term("jump", [['blk-ref', BJoin, [[var, al_car(Fwr_2)]]]], nil, nil),
                                al_cdr(Fwr_2)
                            ),
                            xa_air_l_emit_ffi_cold_join(RtName, Vnames, BCold, BJoin, Stf_3);
                            false -> Gr_4 = xa_air_l_emit_ffi_addr_guard(Pv, Offv, nil, BCold, St0),
                            Vr_1 = xa_air_l_emit_ffi_val_guard(al_nth(2, Vnames), true, BCold, al_nth(3, Gr_4)),
                            Bo_3 = xa_air_l_emit_ffi_base_off(al_nth(1, Gr_4), al_nth(2, Gr_4), al_cdr(Vr_1)),
                            Iv_1 = xa_air_l_emit1("ffi", "i64", "l.shr", [[var, al_car(Vr_1)], ['imm-i', 3]], al_nth(2, Bo_3)),
                            Bv = xa_air_l_emit1("ffb", "i8", "l.trunc", [['imm-type', "i8"], [var, al_car(Iv_1)]], al_cdr(Iv_1)),
                            Sts_1 = xa_air_l_emit_0(
                                "l.storex",
                                [
                                    ['imm-type', "i8"],
                                    [var, al_nth(0, Bo_3)],
                                    [var, al_nth(1, Bo_3)],
                                    ['imm-i', 1],
                                    ['imm-i', 0],
                                    [var, al_car(Bv)]
                                ],
                                al_cdr(Bv)
                            ),
                            Nr_1 = xa_air_l_emit_nil(Sts_1),
                            Stf_4 = xa_air_l_close_blk(
                                xa_air_mk_term("jump", [['blk-ref', BJoin, [[var, al_car(Nr_1)]]]], nil, nil),
                                al_cdr(Nr_1)
                            ),
                            xa_air_l_emit_ffi_cold_join(RtName, Vnames, BCold, BJoin, Stf_4)
                        end
                    end
                end
            end
        end
    end.

%% Finish basic primitives or pass all produced values to the continuation.
% local
xa_air_l_finish_args_simple(Tag, Data, Vnames, Kstk, St) ->
    case (Tag =:= values) of
        true -> InTail = al_nth(0, Data),
        WantMv = al_nth(1, Data),
        xa_air_l_return([mv, Vnames], InTail, WantMv, Kstk, St);
        false -> case (Tag =:= 'prim-h') of
            true -> Op = al_nth(0, Data),
            R = xa_air_l_emit1("v", "val", Op, xa_air_l_map_vars(Vnames, nil), St),
            St1 = case (Op =:= "h.vec.new") of
                true -> xa_vlin_sv_put_vs(al_car(R), 104, xa_list_len(Vnames), al_cdr(R));
                false -> al_cdr(R)
            end,
            xa_air_l_return([ok, al_car(R)], al_nth(1, Data), al_nth(2, Data), Kstk, St1);
            false -> case (Tag =:= 'prim-pair2') of
                true -> R1 = xa_air_l_emit1("v", "val", al_nth(0, Data), [[var, al_car(Vnames)]], St),
                R2 = xa_air_l_emit1("v", "val", al_nth(1, Data), [[var, al_car(R1)]], al_cdr(R1)),
                xa_air_l_return([ok, al_car(R2)], al_nth(2, Data), al_nth(3, Data), Kstk, al_cdr(R2));
                false -> case (Tag =:= 'prim-null') of
                    true -> Rc = xa_air_l_emit1("c", "b1", "h.null?", [[var, al_car(Vnames)]], St),
                    Rb = xa_air_l_b1_to_val(al_car(Rc), al_cdr(Rc)),
                    xa_air_l_return([ok, al_car(Rb)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(Rb));
                    false -> case (Tag =:= 'prim-is') of
                        true -> Rc_1 = xa_air_l_emit1("c", "b1", "h.is", [['imm-kind', al_nth(0, Data)], [var, al_car(Vnames)]], St),
                        Rb_1 = xa_air_l_b1_to_val(al_car(Rc_1), al_cdr(Rc_1)),
                        xa_air_l_return([ok, al_car(Rb_1)], al_nth(1, Data), al_nth(2, Data), Kstk, al_cdr(Rb_1));
                        false -> case (Tag =:= 'val-cmp') of
                            true -> Rc_2 = xa_air_l_emit1("c", "b1", al_nth(0, Data), xa_air_l_map_vars(Vnames, nil), St),
                            Rb_2 = xa_air_l_b1_to_val(al_car(Rc_2), al_cdr(Rc_2)),
                            xa_air_l_return([ok, al_car(Rb_2)], al_nth(1, Data), al_nth(2, Data), Kstk, al_cdr(Rb_2));
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Arithmetic primitive completion for finished call arguments, folding empty and singleton argument lists.
% local
xa_air_l_finish_args_arith(Tag, Data, Vnames, Kstk, St) ->
    case (Tag =:= 'prim-add') of
        true -> case (Vnames =:= nil orelse Vnames =:= []) of
            true -> R = xa_air_l_emit_int(0, St),
            xa_air_l_return([ok, al_car(R)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R));
            false -> case al_null(al_cdr(Vnames)) of
                true -> Rz = xa_air_l_emit_int(0, St),
                R_1 = xa_air_l_emit1("v", "val", "h.add", [[var, al_car(Vnames)], [var, al_car(Rz)]], al_cdr(Rz)),
                xa_air_l_return([ok, al_car(R_1)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_1));
                false -> R_2 = xa_air_l_fold_arith("h.add", Vnames, St),
                xa_air_l_return([ok, al_car(R_2)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_2))
            end
        end;
        false -> case (Tag =:= 'prim-sub') of
            true -> case al_null(al_cdr(Vnames)) of
                true ->
                    Rz_1 = xa_air_l_emit_int(0, St),
                    R_3 = xa_air_l_emit1("v", "val", "h.sub", [[var, al_car(Rz_1)], [var, al_car(Vnames)]], al_cdr(Rz_1)),
                    xa_air_l_return([ok, al_car(R_3)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_3));
                false ->
                    R_4 = xa_air_l_fold_arith("h.sub", Vnames, St),
                    xa_air_l_return([ok, al_car(R_4)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_4))
            end;
            false -> case (Tag =:= 'prim-mul') of
                true -> case (Vnames =:= nil orelse Vnames =:= []) of
                    true -> R_5 = xa_air_l_emit_int(1, St),
                    xa_air_l_return([ok, al_car(R_5)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_5));
                    false -> case al_null(al_cdr(Vnames)) of
                        true -> Ro = xa_air_l_emit_int(1, St),
                        R_6 = xa_air_l_emit1("v", "val", "h.mul", [[var, al_car(Vnames)], [var, al_car(Ro)]], al_cdr(Ro)),
                        xa_air_l_return([ok, al_car(R_6)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_6));
                        false -> R_7 = xa_air_l_fold_arith("h.mul", Vnames, St),
                        xa_air_l_return([ok, al_car(R_7)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_7))
                    end
                end;
                false -> case (Tag =:= 'prim-div') of
                    true -> R_8 = xa_air_l_fold_binop_loop("h.div", al_car(Vnames), al_cdr(Vnames), St),
                    xa_air_l_return([ok, al_car(R_8)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_8));
                    false -> case (Tag =:= 'prim-fxsub') of
                        true -> case al_null(al_cdr(Vnames)) of
                            true ->
                                Rz_2 = xa_air_l_emit_int(0, St),
                                R_9 = xa_air_l_emit1("v", "val", "h.fx.sub", [[var, al_car(Rz_2)], [var, al_car(Vnames)]], al_cdr(Rz_2)),
                                xa_air_l_return([ok, al_car(R_9)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_9));
                            false ->
                                R_10 = xa_air_l_emit1("v", "val", "h.fx.sub", xa_air_l_map_vars(Vnames, nil), St),
                                xa_air_l_return([ok, al_car(R_10)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_10))
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Collection primitive completion for finished call arguments, building lists, strings, and maps.
% local
xa_air_l_finish_args_coll(Tag, Data, Vnames, Kstk, St) ->
    case (Tag =:= 'prim-list') of
        true -> case (Vnames =:= nil orelse Vnames =:= []) of
            true ->
                Rn = xa_air_l_emit_nil(St),
                xa_air_l_return([ok, al_car(Rn)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(Rn));
            false ->
                Rn_1 = xa_air_l_emit_nil(St),
                Rl = xa_air_l_build_list_loop(lists:reverse(Vnames), al_car(Rn_1), al_cdr(Rn_1)),
                xa_air_l_return([ok, al_car(Rl)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(Rl))
        end;
        false -> case (Tag =:= 'prim-cat') of
            true -> case (Vnames =:= nil orelse Vnames =:= []) of
                true -> R = xa_air_l_emit_str_const("", St),
                xa_air_l_return([ok, al_car(R)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R));
                false -> case al_null(al_cdr(Vnames)) of
                    true -> Re = xa_air_l_emit_str_const("", St),
                    Rc = xa_air_l_emit1("s", "val", "h.str.cat", [[var, al_car(Vnames)], [var, al_car(Re)]], al_cdr(Re)),
                    xa_air_l_return([ok, al_car(Rc)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(Rc));
                    false -> R_1 = xa_air_l_emit1("v", "val", "h.str.cat", xa_air_l_map_vars(Vnames, nil), St),
                    xa_air_l_return([ok, al_car(R_1)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R_1))
                end
            end;
            false -> case (Tag =:= 'prim-map') of
                true -> Rm = xa_air_l_emit1("m", "val", "call.rt", [['imm-sym', "rt_b_make_map"]], St),
                Rp = xa_air_l_build_map_loop(Vnames, al_car(Rm), al_cdr(Rm)),
                xa_air_l_return([ok, al_car(Rp)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(Rp));
                false -> nil
            end
        end
    end.

%% Foreign and external call completion for finished call arguments, including error traps.
% local
xa_air_l_finish_args_ffi_ext(Tag, Data, Vnames, Kstk, St) ->
    case (Tag =:= 'prim-ffi-null-ptr') of
        true -> R = xa_air_l_emit_int(0, St),
        xa_air_l_return([ok, al_car(R)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(R));
        false -> case (Tag =:= 'prim-ffi-ptr-null-p') of
            true -> Rz = xa_air_l_emit_int(0, St),
            Rc = xa_air_l_emit1("c", "b1", "h.eq", [[var, al_car(Vnames)], [var, al_car(Rz)]], al_cdr(Rz)),
            Rb = xa_air_l_b1_to_val(al_car(Rc), al_cdr(Rc)),
            xa_air_l_return([ok, al_car(Rb)], al_nth(0, Data), al_nth(1, Data), Kstk, al_cdr(Rb));
            false -> case (Tag =:= 'call-ext') of
                true -> Csym = al_nth(0, Data),
                Params = al_nth(1, Data),
                Rty = al_nth(2, Data),
                InTail = al_nth(3, Data),
                WantMv = al_nth(4, Data),
                St0 = xa_air_l_emit_ffi_sb_gate(xa_air_l_st_add_cap(St, 512)),
                Mr = xa_air_l_ext_marshal_args(Vnames, Params, nil, 0, St0),
                RawOps = al_nth(0, Mr),
                CstrCnt = al_nth(1, Mr),
                St1 = al_nth(2, Mr),
                Cargs = [['imm-sym', Csym] | al_cons(['imm-i', 0], RawOps)],
                Attrs = [["cap", "ffi"]],
                Cr = xa_air_l_ext_emit_call(Rty, Cargs, Attrs, St1),
                RawRet = al_car(Cr),
                St2 = xa_air_l_ext_emit_cleanups(CstrCnt, al_cdr(Cr)),
                Ur = xa_air_l_ext_unmarshal_ret(Rty, RawRet, St2),
                xa_air_l_return([ok, al_car(Ur)], InTail, WantMv, Kstk, al_cdr(Ur));
                false -> case (Tag =:= 'prim-error') of
                    true -> case (Vnames =:= nil orelse Vnames =:= []) of
                        true ->
                            Rm = xa_air_l_emit_str_const("error", St),
                            St1_1 = xa_air_l_close_blk(
                                xa_air_mk_term("trap", [['imm-sym', "user"], [var, al_car(Rm)]], nil, nil),
                                al_cdr(Rm)
                            ),
                            xa_air_l_cont([term], Kstk, St1_1);
                        false ->
                            St1_2 = xa_air_l_close_blk(
                                xa_air_mk_term("trap", al_cons(['imm-sym', "user"], xa_air_l_map_vars(Vnames, nil)), nil, nil),
                                St
                            ),
                            xa_air_l_cont([term], Kstk, St1_2)
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Raw struct and element reference completion for finished call arguments, using checked or known offsets.
% local
xa_air_l_finish_args_raw(Tag, Data, Vnames, Kstk, St) ->
    case (Tag =:= 'raw-f64-struct') of
        true -> R = xa_air_l_emit_raw_f64_struct(al_nth(0, Data), Vnames, St),
        xa_air_l_return([ok, al_car(R)], al_nth(1, Data), al_nth(2, Data), Kstk, al_cdr(R));
        false -> case (Tag =:= 'raw-i64-struct') of
            true -> R_1 = xa_air_l_emit_raw_i64_struct(al_nth(0, Data), Vnames, St),
            xa_air_l_return([ok, al_car(R_1)], al_nth(1, Data), al_nth(2, Data), Kstk, al_cdr(R_1));
            false -> case (Tag =:= 'raw-f64-ref') of
                true -> Ci = al_nth(0, Data),
                case is_number(Ci) of
                    true ->
                        R_2 = case al_truthy(al_nth(3, Data)) of
                            true -> xa_air_l_emit_raw_known_f64_ref(al_nth(0, Vnames), Ci, St);
                            false -> xa_air_l_emit_raw_checked_ref(120, al_nth(0, Vnames), Ci, St)
                        end,
                        xa_air_l_return([ok, al_car(R_2)], al_nth(1, Data), al_nth(2, Data), Kstk, al_cdr(R_2));
                    false ->
                        R_3 = xa_air_l_emit1(
                            "rr",
                            "val",
                            "call.rt",
                            al_cons(['imm-sym', "rt_b_vec_ref"], xa_air_l_map_vars(Vnames, nil)),
                            St
                        ),
                        xa_air_l_return([ok, al_car(R_3)], al_nth(1, Data), al_nth(2, Data), Kstk, al_cdr(R_3))
                end;
                false -> case (Tag =:= 'raw-i64-ref') of
                    true -> Ci_1 = al_nth(0, Data),
                    case is_number(Ci_1) of
                        true ->
                            R_4 = case al_truthy(al_nth(3, Data)) of
                                true -> xa_air_l_emit_raw_known_i64_ref(al_nth(0, Vnames), Ci_1, St);
                                false -> xa_air_l_emit_raw_checked_ref(152, al_nth(0, Vnames), Ci_1, St)
                            end,
                            xa_air_l_return([ok, al_car(R_4)], al_nth(1, Data), al_nth(2, Data), Kstk, al_cdr(R_4));
                        false ->
                            R_5 = xa_air_l_emit1(
                                "rr",
                                "val",
                                "call.rt",
                                al_cons(['imm-sym', "rt_b_vec_ref"], xa_air_l_map_vars(Vnames, nil)),
                                St
                            ),
                            xa_air_l_return([ok, al_car(R_5)], al_nth(1, Data), al_nth(2, Data), Kstk, al_cdr(R_5))
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when `rt-name` is a provably non-allocating `ext-bytes` or `mut-bytes` runtime leaf eligible for `(attr nogc t)`.
% local
xa_air_l_ext_bytes_nogc_rt_p(RtName) ->
    ((RtName =:= "rt_ext_bytes_len") orelse
        (RtName =:= "rt_ext_bytes_u8_at") orelse
        (RtName =:= "rt_ext_bytes_u16_at") orelse
        (RtName =:= "rt_ext_bytes_u32_at") orelse
        (RtName =:= "rt_ext_bytes_eq") orelse
        (RtName =:= "rt_ext_bytes_eq_str_at") orelse
        (RtName =:= "rt_ext_bytes_cmp_str_range") orelse
        (RtName =:= "rt_ext_bytes_crc32c") orelse
        (RtName =:= "rt_mut_bytes_len") orelse
        (RtName =:= "rt_mut_bytes_u8_at") orelse
        (RtName =:= "rt_mut_bytes_u16_at") orelse
        (RtName =:= "rt_mut_bytes_u32_at") orelse
        (RtName =:= "rt_mut_bytes_set_u8") orelse
        (RtName =:= "rt_mut_bytes_set_u16") orelse
        (RtName =:= "rt_mut_bytes_set_u32") orelse
        (RtName =:= "rt_mut_bytes_set_i64") orelse
        (RtName =:= "rt_mut_bytes_fill") orelse
        (RtName =:= "rt_mut_bytes_copy_from") orelse
        (RtName =:= "rt_mut_bytes_swizzle4") orelse
        (RtName =:= "rt_mut_bytes_color_conv") orelse
        (RtName =:= "rt_mut_bytes_png_unfilter") orelse
        (RtName =:= "rt_mut_bytes_yuv420_to_rgba")).

%% Runtime call completion for finished call arguments, choosing tail, multi-value, FFI, and plain call emission.
% local
xa_air_l_finish_args_call_rt(Data, Vnames, Kstk, St) ->
    RtName = al_nth(0, Data),
    Cap = al_nth(1, Data),
    InTail = al_nth(2, Data),
    WantMv = al_nth(3, Data),
    Xattrs0 = xa_air_l_nth_or_nil(Data, 4),
    Xattrs = case al_truthy(xa_air_l_ext_bytes_nogc_rt_p(RtName)) of
        true -> al_cons(["nogc", true], Xattrs0);
        false -> Xattrs0
    end,
    Attrs = case (Cap =:= nil orelse Cap =:= []) of
        true -> Xattrs;
        false -> al_cons(["cap", Cap], Xattrs)
    end,
    St1 = case (Cap =:= nil orelse Cap =:= []) of
        true -> St;
        false -> xa_air_l_st_add_cap(St, xa_air_cap_bit(Cap))
    end,
    MvRtP = ((RtName =:= "rt_b_apply") orelse
        (RtName =:= "rt_b_funcall") orelse
        (RtName =:= "rt_ffi_f64_dot_norm_ptr")),
    Rcnt = xa_air_l_st_retcnt(St1),
    EffMv0 = case (al_truthy(InTail) andalso (xa_air_l_retcnt_capacity(Rcnt) > WantMv)) of
        true -> xa_air_l_retcnt_capacity(Rcnt);
        false -> WantMv
    end,
    EffMv = case ((RtName =:= "rt_ffi_f64_dot_norm_ptr") andalso (EffMv0 < 2)) of
        true -> 2;
        false -> EffMv0
    end,
    CallArgs = al_cons(['imm-sym', RtName], xa_air_l_map_vars(Vnames, nil)),
    Tg = xa_air_l_tail_retguard_kind(St1),
    TgOk = ((Tg =:= nil orelse Tg =:= []) orelse is_list(Tg)),
    case ((RtName =:= "rt_ffi_ext_bytes_wrap") andalso
        al_truthy(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(St1)))) of
        true -> xa_air_l_cont([err, "ffi-ext-bytes-wrap is not supported on wasm32"], Kstk, St1);
        false -> case ((RtName =:= "rt_b_funcall") andalso
            (is_list(Vnames) andalso Vnames =/= []) andalso
            (xa_list_len(al_cdr(Vnames)) > 1030)) of
            true -> xa_air_l_cont([err, "Too many call arguments (max 1030)"], Kstk, St1);
            false -> case ((RtName =:= "rt_b_funcall") andalso
                (is_list(Vnames) andalso Vnames =/= []) andalso
                al_truthy(InTail) andalso
                al_truthy(TgOk) andalso
                (xa_air_l_st_adepth(St1) =:= 0) andalso
                al_null(xa_air_l_st_cstack(St1))) of
                true -> A0 = case (Cap =:= nil orelse Cap =:= []) of
                    true -> [["pure", true]];
                    false -> nil
                end,
                A1 = case is_list(Tg) of
                    true -> al_cons(["ret-guard", Tg], A0);
                    false -> A0
                end,
                St2 = xa_air_l_close_blk(xa_air_mk_term("tailcall.clo", xa_air_l_map_vars(Vnames, nil), nil, A1), St1),
                xa_air_l_cont([term], Kstk, St2);
                false -> case (al_truthy(MvRtP) andalso
                    al_truthy(InTail) andalso
                    al_truthy(TgOk) andalso
                    (xa_air_l_st_adepth(St1) =:= 0) andalso
                    al_null(xa_air_l_st_cstack(St1))) of
                    true -> A1_1 = case is_list(Tg) of
                        true -> al_cons(["ret-guard", Tg], Attrs);
                        false -> Attrs
                    end,
                    St2_1 = xa_air_l_close_blk(xa_air_mk_term("tailcall.rt", CallArgs, nil, A1_1), St1),
                    xa_air_l_cont([term], Kstk, St2_1);
                    false -> case (al_truthy(MvRtP) andalso (EffMv > 8)) of
                        true -> xa_air_l_cont([err, "air-lower: call.rt exceeds max 8 return values"], Kstk, St1);
                        false -> case (al_truthy(MvRtP) andalso (EffMv > 1)) of
                            true -> R = xa_air_l_emit_mv("r", EffMv, "call.rt", CallArgs, Attrs, St1),
                            xa_air_l_return([mv, al_car(R), nil, "call"], InTail, WantMv, Kstk, al_cdr(R));
                            false -> case (al_truthy(xa_air_l_ffi_inline_p(RtName)) andalso
                                (not ((RtName =:= "rt_ffi_ptr_add") andalso
                                    al_truthy(xa_sb_has_p(" ?wasm", xa_air_l_st_fnsigs(St1)))))) of
                                true -> R_1 = xa_air_l_emit_ffi_scalar(RtName, Vnames, St1),
                                xa_air_l_return([ok, al_car(R_1)], InTail, WantMv, Kstk, al_cdr(R_1));
                                false -> Svr = xa_vlin_sv_try_call_rt(RtName, Vnames, St1),
                                case (not (Svr =:= nil orelse Svr =:= [])) of
                                    true -> xa_air_l_return([ok, al_car(Svr)], InTail, WantMv, Kstk, al_cdr(Svr));
                                    false ->
                                        R_2 = xa_air_l_emit1_attrs("r", "val", "call.rt", CallArgs, Attrs, St1),
                                        St2_2 = xa_vlin_sv_note_rt_res(RtName, Vnames, al_car(R_2), al_cdr(R_2)),
                                        xa_air_l_return([ok, al_car(R_2)], InTail, WantMv, Kstk, St2_2)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Direct function call completion for finished call arguments, covering self tail calls, guarded tail calls, and multi-value returns.
% local
xa_air_l_finish_args_call_fn(Data, Vnames, Kstk, St) ->
    Fname = al_nth(0, Data),
    Retcnt = al_nth(1, Data),
    Fcaps = al_nth(2, Data),
    InTail = al_nth(3, Data),
    WantMv = al_nth(4, Data),
    CalleeRg = al_nth(5, Data),
    Rcc = al_nth(7, Data),
    St00 = xa_air_l_st_add_cap(St, Fcaps),
    EffTail = case al_truthy(InTail) of
        true ->
            ((xa_air_l_st_adepth(St00) =:= 0) andalso al_null(xa_air_l_st_cstack(St00)));
        false -> nil
    end,
    HasRg = (not al_truthy(xa_air_l_ret_guards_covered_p(xa_air_l_st_retguards(St00), CalleeRg))),
    SelfTgt = xa_air_l_st_selftgt(St00),
    SelfP = case al_truthy(EffTail) of
        true ->
            ((Fname =:= xa_air_l_st_fn(St00)) andalso (xa_list_len(Vnames) =:= xa_air_l_st_arity(St00)));
        false -> nil
    end,
    Cvr = case ((Rcc =:= nil orelse Rcc =:= []) orelse al_truthy(SelfP)) of
        true -> al_cons(xa_air_l_map_vars(Vnames, nil), St00);
        false -> xa_air_l_rcc_conv_args(Vnames, al_car(Rcc), St00, nil)
    end,
    Vargs = al_car(Cvr),
    St0 = al_cdr(Cvr),
    CalleeRty = case (Rcc =:= nil orelse Rcc =:= []) of
        true -> "val";
        false -> al_cdr(Rcc)
    end,
    RtyOk = (CalleeRty =:= xa_air_l_rcc_cur_rty(St0)),
    Tg = xa_air_l_tail_retguard_kind(St0),
    Bm = xa_bor_utbl_bmask(
        xa_air_l_dual_root(Fname, xa_air_l_st_fnsigs(St0)),
        xa_air_l_nth_or_nil(xa_air_l_st_fbip(St0), 5)
    ),
    Battrs = case (Bm > 0) of
        true -> [["bmask", Bm]];
        false -> nil
    end,
    case (xa_list_len(Vnames) > 1030) of
        true -> xa_air_l_cont([err, "Too many call arguments (max 1030)"], Kstk, St0);
        false -> case (Retcnt > 8) of
            true -> xa_air_l_cont([err, ("air-lower: call exceeds max 8 return values calling " ++ Fname)], Kstk, St0);
            false -> case al_truthy(SelfP) of
                true -> Pguards = xa_air_l_st_pguards(St0),
                Pgr = case (Pguards =:= nil orelse Pguards =:= []) of
                    true -> al_cons(Vnames, St0);
                    false -> xa_air_l_apply_pguards_loop(Vnames, Pguards, St0, nil)
                end,
                Sr = case (Rcc =:= nil orelse Rcc =:= []) of
                    true -> al_cons(xa_air_l_map_vars(al_car(Pgr), nil), al_cdr(Pgr));
                    false -> xa_air_l_rcc_conv_args(al_car(Pgr), al_car(Rcc), al_cdr(Pgr), nil)
                end,
                Cvargs = al_car(Sr),
                xa_air_l_cont([term], Kstk, xa_air_l_s1_self_jump(Vnames, Cvargs, SelfTgt, al_cdr(Sr)));
                false -> case (al_pairp(xa_air_l_nth_or_nil(Data, 8)) andalso
                    (Retcnt =:= 1) andalso
                    (Rcc =:= nil orelse Rcc =:= []) andalso
                    (xa_list_len(Vnames) =:= 1)) of
                    true -> R = xa_air_l_emit_sacc_inline(Fname, xa_air_l_nth_or_nil(Data, 8), al_car(Vnames), St0),
                    xa_air_l_return([ok, al_car(R)], InTail, WantMv, Kstk, al_cdr(R));
                    false -> case ((Retcnt =:= 1) andalso
                        (Rcc =:= nil orelse Rcc =:= []) andalso
                        (xa_list_len(Vnames) =:= 3) andalso
                        al_truthy(xa_air_l_std_getor_call_p(Fname, xa_air_l_st_fnsigs(St0)))) of
                        true -> R_1 = xa_air_l_emit1_attrs(
                            "r",
                            "val",
                            "call",
                            al_cons(['imm-sym', Fname], Vargs),
                            [["std-getor", true]],
                            St0
                        ),
                        xa_air_l_return([ok, al_car(R_1)], InTail, WantMv, Kstk, al_cdr(R_1));
                        false -> case (al_truthy(EffTail) andalso
                            (not al_truthy(HasRg)) andalso
                            al_truthy(RtyOk) andalso
                            ((Retcnt =:= xa_air_l_st_retcnt(St0)) orelse
                                ((Retcnt >= 0) andalso
                                    ((xa_air_l_st_retcnt(St0) < 0) orelse (Retcnt =< xa_air_l_st_retcnt(St0)))))) of
                            true -> St1 = xa_air_l_close_blk(xa_air_mk_term("tailcall", al_cons(['imm-sym', Fname], Vargs), nil, nil), St0),
                            xa_air_l_cont([term], Kstk, St1);
                            false -> case (al_truthy(EffTail) andalso is_list(Tg) andalso al_truthy(RtyOk)) of
                                true -> St1_1 = xa_air_l_close_blk(
                                    xa_air_mk_term("tailcall", al_cons(['imm-sym', Fname], Vargs), nil, [["ret-guard", Tg]]),
                                    St0
                                ),
                                xa_air_l_cont([term], Kstk, St1_1);
                                false -> case (Retcnt =:= 0) of
                                    true -> St1_2 = case (Battrs =:= nil orelse Battrs =:= []) of
                                        true -> xa_air_l_emit_0("call", al_cons(['imm-sym', Fname], Vargs), St0);
                                        false ->
                                            xa_air_l_emit_inst(
                                                xa_air_mk_inst(nil, "call", al_cons(['imm-sym', Fname], Vargs), nil, nil, Battrs),
                                                St0
                                            )
                                    end,
                                    xa_air_l_return([mv, nil], InTail, WantMv, Kstk, St1_2);
                                    false -> case ((Retcnt =:= 1) andalso (CalleeRty =:= "f64")) of
                                        true -> R_2 = xa_air_l_emit1_attrs("rf", "f64", "call", al_cons(['imm-sym', Fname], Vargs), Battrs, St0),
                                        B = xa_air_l_emit1_facts("r", "val", "h.f64.box", [[var, al_car(R_2)]], [["kind", "f64"]], al_cdr(R_2)),
                                        xa_air_l_return([ok, al_car(B)], InTail, WantMv, Kstk, al_cdr(B));
                                        false -> case (Retcnt =:= 1) of
                                            true -> Rg0 = case ((is_list(CalleeRg) andalso CalleeRg =/= []) andalso al_null(al_cdr(CalleeRg))) of
                                                true -> al_car(CalleeRg);
                                                false -> nil
                                            end,
                                            R_3 = xa_air_l_emit_call1_attrs(Fname, Vargs, Rg0, Battrs, St0),
                                            xa_air_l_return(
                                                [ok, al_car(R_3)],
                                                InTail,
                                                WantMv,
                                                Kstk,
                                                xa_vlin_sv_note_retguard(al_car(R_3), Rg0, xa_air_l_sacc_note(al_car(R_3), Rg0, al_cdr(R_3)))
                                            );
                                            false -> R_4 = xa_air_l_emit_mv(
                                                "r",
                                                xa_air_l_retcnt_capacity(Retcnt),
                                                "call",
                                                al_cons(['imm-sym', Fname], Vargs),
                                                case (al_truthy(al_nth(6, Data)) andalso (Retcnt >= 2)) of
                                                    true -> al_cons(["mv-exact", true], Battrs);
                                                    false -> Battrs
                                                end,
                                                St0
                                            ),
                                            xa_air_l_return(
                                                [
                                                    mv,
                                                    al_car(R_4),
                                                    nil,
                                                    case (Retcnt < 0) of
                                                        true -> "call";
                                                        false -> nil
                                                    end
                                                ],
                                                InTail,
                                                WantMv,
                                                Kstk,
                                                al_cdr(R_4)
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
    end.

%% Verifier-valid fact a single-value return guard descriptor proves for every value its callee returns, or nil.
xa_air_l_retguard_fact(Rg0) ->
    case is_list(Rg0) of
        true -> case (Rg0 =:= "fix") of
            true -> "fix";
            false -> case al_truthy(xa_air_l_gk_int_p(Rg0)) of
                true -> nil;
                false -> case (not al_null(xa_air_kind_info(Rg0))) of
                    true -> ["kind", Rg0];
                    false -> nil
                end
            end
        end;
        false -> case (is_list(Rg0) andalso Rg0 =/= []) of
            true -> case ((al_car(Rg0) =:= tup) orelse
                (al_car(Rg0) =:= struct) orelse
                (al_car(Rg0) =:= adt) orelse
                (al_car(Rg0) =:= pvec)) of
                true -> ["kind", "vec"];
                false -> case (al_car(Rg0) =:= tvec) of
                    true -> ["kind", al_nth(1, Rg0)];
                    false -> case al_truthy(xa_air_l_gk_rec_p(Rg0)) of
                        true -> ["kind", "map"];
                        false -> case (al_car(Rg0) =:= 'raw-f64-struct') of
                            true -> ["kind", "raw-f64-struct"];
                            false -> case (al_car(Rg0) =:= 'raw-i64-struct') of
                                true -> ["kind", "raw-i64-struct"];
                                false -> case (al_truthy(xa_air_l_gk_symlit_p(Rg0)) orelse
                                    (al_truthy(xa_air_l_gk_or_p(Rg0)) andalso al_truthy(xa_air_l_cw_all_symlit_p(al_cdr(Rg0))))) of
                                    true -> ["kind", "symbol"];
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end;
            false -> nil
        end
    end.

%% Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves, plus `attrs`.
xa_air_l_emit_call1_attrs(Fname, Vargs, Rg0, Attrs, St) ->
    Rfact = xa_air_l_retguard_fact(Rg0),
    Cargs = al_cons(['imm-sym', Fname], Vargs),
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> case (Rfact =:= nil orelse Rfact =:= []) of
            true -> xa_air_l_emit1("r", "val", "call", Cargs, St);
            false -> xa_air_l_emit1_facts("r", "val", "call", Cargs, [Rfact], St)
        end;
        false -> case (Rfact =:= nil orelse Rfact =:= []) of
            true -> xa_air_l_emit1_attrs("r", "val", "call", Cargs, Attrs, St);
            false -> Vr = xa_air_l_fresh_val_loop("r", xa_air_l_st_vid(St), xa_air_l_st_used(St)),
            Vn = al_car(Vr),
            Ins = xa_air_mk_inst([[Vn, "val"]], "call", Cargs, [Rfact], nil, Attrs),
            al_cons(Vn, xa_air_l_st_set_vid_inst(St, al_cdr(Vr), Ins))
        end
    end.

%% Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves.
xa_air_l_emit_call1(Fname, Vargs, Rg0, St) ->
    xa_air_l_emit_call1_attrs(Fname, Vargs, Rg0, nil, St).

%% Key of the known-struct map entry proving that SSA value `v` is an exact boxed struct `(nf . tag)`.
xa_air_l_sacc_key(V) ->
    (V ++ " st").

%% Record that SSA value `v` passed the boxed struct guard `rg0` (a `(struct nf tag)` descriptor), so later -O2
%% accessor inlining on `v` skips its shape test; any other descriptor leaves the state unchanged.
xa_air_l_sacc_note(V, Rg0, St) ->
    case (is_list(V) andalso (is_list(Rg0) andalso Rg0 =/= []) andalso (al_car(Rg0) =:= struct)) of
        true ->
            Km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(St), 2),
            xa_air_l_st_set_fbip_at(
                St,
                2,
                xa_sb_put(
                    xa_air_l_sacc_key(V),
                    al_cons(al_nth(1, Rg0), al_nth(2, Rg0)),
                    case (Km =:= nil orelse Km =:= []) of
                        true -> #{};
                        false -> Km
                    end
                )
            );
        false -> St
    end.

%% True when SSA value `v` is proven to be a boxed struct with `nf` fields and tag `tag` in the current function.
xa_air_l_sacc_proven_p(V, Nf, Tag, St) ->
    Km = xa_air_l_nth_or_nil(xa_air_l_st_fbip(St), 2),
    Hit = case ((Km =:= nil orelse Km =:= []) orelse (not is_list(V))) of
        true -> nil;
        false -> xa_sb_get_val(xa_air_l_sacc_key(V), Km)
    end,
    ((is_list(Hit) andalso Hit =/= []) andalso (al_car(Hit) =:= Nf) andalso (al_cdr(Hit) =:= Tag)).

%% Refine field value `v` at the head of the block its return-guard test `rg0` passed into with the fact that guard
%% proves (pinned `h.refine`), so the accessor's join keeps it. Returns `(value . st)`.
xa_air_l_sacc_refine_field(V, Rg0, St) ->
    F = xa_air_l_retguard_fact(Rg0),
    case (F =:= nil orelse F =:= []) of
        true -> al_cons(V, St);
        false -> xa_air_l_emit1("sarf", "val", "h.refine", [[var, V], ['imm-fact', F]], St)
    end.

%% Load field slot `k` of `obj` (a value of `vec` kind) into a fresh block: the current block jumps to it and its
%% leading pinned `h.refine` gives the constant-offset load an in-bounds `vec` base. Returns `(field . st)`.
xa_air_l_sacc_load(Obj, K, St) ->
    Bf = xa_air_l_fresh_blk("safl_", St),
    St1 = begin
        _Th1 = al_cdr(Bf),
        _Th2 = xa_air_l_close_blk(xa_air_mk_term("jump", [['blk-ref', al_car(Bf), nil]], nil, nil), _Th1),
        xa_air_l_open_blk(al_car(Bf), nil, nil, _Th2)
    end,
    Rr = xa_air_l_emit1("sar", "val", "h.refine", [[var, Obj], ['imm-fact', ["kind", "vec"]]], St1),
    xa_air_l_emit1(
        "saf",
        "val",
        "l.load",
        [['imm-type', "val"], [var, al_car(Rr)], ['imm-i', al_wrap((11 + al_wrap((8 * K))))]],
        al_cdr(Rr)
    ).

%% Inline an accessor call on an `obj` proven to be its exact struct: a constant-offset load checked by the accessor's
%% own return guard, whose failure raises the same `Type error` in place. Returns `(result . st)`.
xa_air_l_emit_sacc_proven(K, Rg0, Obj, St) ->
    Fr = xa_air_l_sacc_load(Obj, K, St),
    Gr = case (Rg0 =:= nil orelse Rg0 =:= []) of
        true -> Fr;
        false -> xa_air_l_emit_one_retguard_nonopt(al_car(Fr), Rg0, al_cdr(Fr))
    end,
    al_cons(al_car(Gr), xa_air_l_sacc_note(al_car(Gr), Rg0, al_cdr(Gr))).

%% Inline an accessor call on an unproven `obj`: the accessor's struct shape test, a constant-offset load and its
%% return-guard test; any failing test calls the accessor itself on a cold path, which raises exactly its own error.
%% Returns `(result . st)`.
xa_air_l_emit_sacc_checked(Fname, K, Nf, Tag, Rg0, Obj, St) ->
    Bfld = xa_air_l_fresh_blk("sash_", St),
    Bok = xa_air_l_fresh_blk("saok_", al_cdr(Bfld)),
    Bslow = xa_air_l_fresh_blk("sasl_", al_cdr(Bok)),
    Bj = xa_air_l_fresh_blk("saj_", al_cdr(Bslow)),
    Sr = xa_air_l_emit_struct_retguard(Obj, [struct, Nf, Tag], al_car(Bfld), al_car(Bslow), al_cdr(Bj)),
    Fr = xa_air_l_sacc_load(al_car(Sr), K, xa_air_l_open_blk(al_car(Bfld), nil, nil, al_cdr(Sr))),
    Gr = case (Rg0 =:= nil orelse Rg0 =:= []) of
        true -> xa_air_l_emit_guard_jump(al_car(Fr), al_car(Bok), al_cdr(Fr));
        false -> xa_air_l_emit_guard_test_br(al_car(Fr), Rg0, al_car(Bok), al_car(Bslow), al_cdr(Fr))
    end,
    Vr = xa_air_l_sacc_refine_field(al_car(Fr), Rg0, xa_air_l_open_blk(al_car(Bok), nil, nil, al_cdr(Gr))),
    St1 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [['blk-ref', al_car(Bj), [[var, al_car(Vr)]]]], nil, nil),
        al_cdr(Vr)
    ),
    Cr = xa_air_l_emit_call1(Fname, [[var, Obj]], Rg0, xa_air_l_open_blk(al_car(Bslow), nil, ["cold"], St1)),
    St2 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [['blk-ref', al_car(Bj), [[var, al_car(Cr)]]]], nil, nil),
        al_cdr(Cr)
    ),
    Resr = xa_air_l_fresh_val("sav_", St2),
    St3 = xa_air_l_open_blk(al_car(Bj), [[al_car(Resr), "val", nil]], nil, al_cdr(Resr)),
    al_cons(al_car(Resr), xa_air_l_sacc_note(al_car(Resr), Rg0, St3)).

%% Inline an -O2 call to the boxed struct field accessor `fname` described by `sacc` `(k nf tag rguards)` on `obj`,
%% skipping the struct shape test when `obj` is proven to be that struct. Returns `(result . st)`.
xa_air_l_emit_sacc_inline(Fname, Sacc, Obj, St) ->
    K = al_nth(0, Sacc),
    Nf = al_nth(1, Sacc),
    Tag = al_nth(2, Sacc),
    Rgs = al_nth(3, Sacc),
    Rg0 = case (is_list(Rgs) andalso Rgs =/= []) of
        true -> al_car(Rgs);
        false -> nil
    end,
    case al_truthy(xa_air_l_sacc_proven_p(Obj, Nf, Tag, St)) of
        true -> xa_air_l_emit_sacc_proven(K, Rg0, Obj, St);
        false -> xa_air_l_emit_sacc_checked(Fname, K, Nf, Tag, Rg0, Obj, St)
    end.

%% Closure call completion for finished call arguments, choosing tail, multi-value, and plain closure call emission.
% local
xa_air_l_finish_args_call_clo(Data, Vnames, Kstk, St) ->
    InTail = al_nth(0, Data),
    WantMv = al_nth(1, Data),
    PureOk = xa_air_l_pure_clo_ok_p(St),
    St0 = case al_truthy(PureOk) of
        true -> St;
        false -> xa_air_l_st_add_cap(St, 256)
    end,
    EffTail = case al_truthy(InTail) of
        true ->
            ((xa_air_l_st_adepth(St0) =:= 0) andalso al_null(xa_air_l_st_cstack(St0)));
        false -> nil
    end,
    Tg = xa_air_l_tail_retguard_kind(St0),
    Vargs = xa_air_l_map_vars(Vnames, nil),
    Cattrs = xa_air_l_clo_call_attrs(St0),
    case ((is_list(Vnames) andalso Vnames =/= []) andalso (xa_list_len(al_cdr(Vnames)) > 1030)) of
        true -> xa_air_l_cont([err, "Too many call arguments (max 1030)"], Kstk, St0);
        false -> case (WantMv > 8) of
            true -> xa_air_l_cont([err, "air-lower: h.mv.call exceeds max 8 return values"], Kstk, St0);
            false -> case (al_truthy(EffTail) andalso ((Tg =:= nil orelse Tg =:= []) orelse is_list(Tg))) of
                true -> Tattrs = case is_list(Tg) of
                    true -> al_cons(["ret-guard", Tg], Cattrs);
                    false -> Cattrs
                end,
                St1 = xa_air_l_close_blk(xa_air_mk_term("tailcall.clo", Vargs, nil, Tattrs), St0),
                xa_air_l_cont([term], Kstk, St1);
                false -> case (WantMv > 1) of
                    true -> R = xa_air_l_emit_mv("r", WantMv, "h.mv.call", Vargs, Cattrs, St0),
                    xa_air_l_return([mv, al_car(R), nil, "call"], InTail, WantMv, Kstk, al_cdr(R));
                    false -> R_1 = xa_air_l_emit1_attrs("r", "val", "call.clo", Vargs, Cattrs, St0),
                    xa_air_l_return([ok, al_car(R_1)], InTail, WantMv, Kstk, al_cdr(R_1))
                end
            end
        end
    end.

%% Emit the AIR-H instruction or terminator for a planned primitive, raw-struct op, direct call, runtime
%% call, or closure call after all arguments are evaluated.
xa_air_l_finish_args(Tag, Data, Vnames, Env, Kstk, St) ->
    case ((Tag =:= values) orelse
        (Tag =:= 'prim-h') orelse
        (Tag =:= 'prim-pair2') orelse
        (Tag =:= 'prim-null') orelse
        (Tag =:= 'prim-is') orelse
        (Tag =:= 'val-cmp')) of
        true -> xa_air_l_finish_args_simple(Tag, Data, Vnames, Kstk, St);
        false -> case ((Tag =:= 'prim-add') orelse
            (Tag =:= 'prim-sub') orelse
            (Tag =:= 'prim-mul') orelse
            (Tag =:= 'prim-div') orelse
            (Tag =:= 'prim-fxsub')) of
            true -> xa_air_l_finish_args_arith(Tag, Data, Vnames, Kstk, St);
            false -> case ((Tag =:= 'prim-list') orelse (Tag =:= 'prim-cat') orelse (Tag =:= 'prim-map')) of
                true -> xa_air_l_finish_args_coll(Tag, Data, Vnames, Kstk, St);
                false -> case (Tag =:= 'prim-call-rt') of
                    true -> xa_air_l_finish_args_call_rt(Data, Vnames, Kstk, St);
                    false -> case ((Tag =:= 'prim-ffi-null-ptr') orelse
                        (Tag =:= 'prim-ffi-ptr-null-p') orelse
                        (Tag =:= 'call-ext') orelse
                        (Tag =:= 'prim-error')) of
                        true -> xa_air_l_finish_args_ffi_ext(Tag, Data, Vnames, Kstk, St);
                        false -> case ((Tag =:= 'raw-f64-struct') orelse
                            (Tag =:= 'raw-i64-struct') orelse
                            (Tag =:= 'raw-f64-ref') orelse
                            (Tag =:= 'raw-i64-ref')) of
                            true -> xa_air_l_finish_args_raw(Tag, Data, Vnames, Kstk, St);
                            false -> case (Tag =:= 'call-fn') of
                                true -> xa_air_l_finish_args_call_fn(Data, Vnames, Kstk, St);
                                false -> xa_air_l_finish_args_call_clo(Data, Vnames, Kstk, St)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Evaluate call argument expressions left-to-right via the continuation stack and append pre-evaluated
%% trailing values (used by `->>`).
xa_air_l_eval_args_last(Exprs, LastVs, Env, Tag, Data, Kstk, St) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> xa_air_l_finish_args(Tag, Data, LastVs, Env, Kstk, St);
        false ->
            xa_air_l_eval(
                al_car(Exprs),
                Env,
                nil,
                1,
                al_cons(['args-next', al_cdr(Exprs), Env, nil, Tag, Data, LastVs], Kstk),
                St
            )
    end.

%% Evaluate call argument expressions left-to-right before dispatching to `xa-air-l-finish-args`.
xa_air_l_eval_args(Exprs, Env, Tag, Data, Kstk, St) ->
    xa_air_l_eval_args_last(Exprs, nil, Env, Tag, Data, Kstk, St).

%% Check whether a symbol passed as the callee to `apply`/`funcall` resolves to a statically known user
%% function or non-higher-order builtin whose exact capabilities are verified directly on `h.clo.new`.
xa_air_l_direct_callee_sym_p(S, Env, FnSigs) ->
    case ((not is_atom(S)) orelse (S =:= true)) of
        true -> nil;
        false ->
            Raw = al_str(S),
            IsAlias = xa_bi_alias_p(Raw),
            Nm = case al_truthy(IsAlias) of
                true -> xa_bi_name(Raw);
                false -> Raw
            end,
            case al_truthy(IsAlias) of
                true -> case al_truthy(xa_air_l_builtin_sym_p(Nm)) of
                    true ->
                        al_null(xa_fncap_ho_kind(Nm));
                    false -> nil
                end;
                false -> case al_truthy(xa_sb_has_p(Nm, Env)) of
                    true -> nil;
                    false -> case al_truthy(xa_sb_has_p(Nm, FnSigs)) of
                        true -> true;
                        false -> case al_truthy(xa_air_l_builtin_sym_p(Nm)) of
                            true -> al_null(xa_fncap_ho_kind(Nm));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Check whether a `funcall`/`apply` callee expression is a statically known non-HO symbol or unshadowed inline
%% `lambda` whose capabilities are checked directly on its `h.clo.new`.
xa_air_l_direct_callee_p(S, Env, FnSigs) ->
    case xa_air_l_direct_callee_sym_p(S, Env, FnSigs) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(S) andalso S =/= []) of
                true ->
                    case al_truthy(xa_air_proper_list_p(S)) of
                        true ->
                            case al_truthy(xa_air_l_sym_eq(al_car(S), "lambda")) of
                                true ->
                                    case al_pairp(al_cdr(S)) of true -> xa_air_l_kw_free_p("lambda", Env, FnSigs); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Format a compile-time call arity mismatch error.
xa_air_l_arity_err(Name, Lo, Hi, Argc) ->
    xa_air_err(
        ("Arity mismatch: " ++ (Name ++ (" expects " ++ (case (Lo =:= Hi) of
            true -> (al_str(Lo) ++ case (Lo =:= 1) of
            true -> " argument";
            false -> " arguments"
        end);
            false -> case (Hi < 0) of
                true -> ("at least " ++ (al_str(Lo) ++ case (Lo =:= 1) of
            true -> " argument";
            false -> " arguments"
        end));
                false -> (al_str(Lo) ++ (" to " ++ (al_str(Hi) ++ " arguments")))
            end
        end ++ (", got " ++ al_str(Argc))))))
    ).

%% Validate arity and select the AIR-H lowering plan (tag + metadata) for a builtin or runtime primitive call.
xa_air_l_plan_builtin_opts(FnName, Argc, Args, Env, FnSigs, InTail, WantMv, PureCloOk) ->
    case ((FnName =:= "not") orelse (FnName =:= "null")) of
        true -> case (not (Argc =:= 1)) of
            true -> xa_air_l_arity_err(FnName, 1, 1, Argc);
            false -> xa_air_ok(['prim-null', [InTail, WantMv]])
        end;
        false -> case (not al_null(xa_air_l_pred_kind(FnName))) of
            true -> case (not (Argc =:= 1)) of
                true -> xa_air_l_arity_err(FnName, 1, 1, Argc);
                false -> xa_air_ok(['prim-is', [xa_air_l_pred_kind(FnName), InTail, WantMv]])
            end;
            false -> case (not al_null(xa_air_l_cmp_op(FnName))) of
                true -> case (not (Argc =:= 2)) of
                    true -> xa_air_l_arity_err(FnName, 2, 2, Argc);
                    false -> xa_air_ok(['val-cmp', [xa_air_l_cmp_op(FnName), InTail, WantMv]])
                end;
                false -> case (FnName =:= "+") of
                    true -> xa_air_ok(['prim-add', [InTail, WantMv]]);
                    false -> case (FnName =:= "-") of
                        true -> case (Argc =:= 0) of
                            true -> xa_air_l_arity_err(FnName, 1, -1, Argc);
                            false -> xa_air_ok(['prim-sub', [InTail, WantMv]])
                        end;
                        false -> case (FnName =:= "*") of
                            true -> xa_air_ok(['prim-mul', [InTail, WantMv]]);
                            false -> case (FnName =:= "/") of
                                true -> case (not (Argc =:= 2)) of
                                    true -> xa_air_l_arity_err(FnName, 2, 2, Argc);
                                    false -> xa_air_ok(['prim-div', [InTail, WantMv]])
                                end;
                                false -> case (FnName =:= "fx-") of
                                    true -> case ((Argc < 1) orelse (Argc > 2)) of
                                        true -> xa_air_l_arity_err(FnName, 1, 2, Argc);
                                        false -> xa_air_ok(['prim-fxsub', [InTail, WantMv]])
                                    end;
                                    false -> case (not al_null(xa_air_l_unary_h_op(FnName))) of
                                        true -> case (not (Argc =:= 1)) of
                                            true -> xa_air_l_arity_err(FnName, 1, 1, Argc);
                                            false -> xa_air_ok(['prim-h', [xa_air_l_unary_h_op(FnName), InTail, WantMv]])
                                        end;
                                        false -> case (not al_null(xa_air_l_compound_pair_ops(FnName))) of
                                            true -> case (not (Argc =:= 1)) of
                                                true -> xa_air_l_arity_err(FnName, 1, 1, Argc);
                                                false ->
                                                    Ops = xa_air_l_compound_pair_ops(FnName),
                                                    xa_air_ok(['prim-pair2', [al_car(Ops), al_cdr(Ops), InTail, WantMv]])
                                            end;
                                            false -> case (not al_null(xa_air_l_binary_h_op(FnName))) of
                                                true -> case (not (Argc =:= 2)) of
                                                    true -> xa_air_l_arity_err(FnName, 2, 2, Argc);
                                                    false -> xa_air_ok(['prim-h', [xa_air_l_binary_h_op(FnName), InTail, WantMv]])
                                                end;
                                                false -> case (not al_null(xa_air_l_ternary_h_op(FnName))) of
                                                    true -> case (not (Argc =:= 3)) of
                                                        true -> xa_air_l_arity_err(FnName, 3, 3, Argc);
                                                        false -> xa_air_ok(['prim-h', [xa_air_l_ternary_h_op(FnName), InTail, WantMv]])
                                                    end;
                                                    false -> case (FnName =:= "list") of
                                                        true -> xa_air_ok(['prim-list', [InTail, WantMv]]);
                                                        false -> case (FnName =:= "vec") of
                                                            true -> xa_air_ok(['prim-h', ["h.vec.new", InTail, WantMv]]);
                                                            false -> case ((FnName =:= "cat") orelse (FnName =:= "string-append")) of
                                                                true -> xa_air_ok(['prim-cat', [InTail, WantMv]]);
                                                                false -> case (FnName =:= "map") of
                                                                    true -> case (not (al_mod(Argc, 2) =:= 0)) of
                                                                        true -> xa_air_err("air-lower: map literal requires even number of args");
                                                                        false -> xa_air_ok(['prim-map', [InTail, WantMv]])
                                                                    end;
                                                                    false -> case (FnName =:= "ffi-null-ptr") of
                                                                        true -> case (not (Argc =:= 0)) of
                                                                            true -> xa_air_l_arity_err(FnName, 0, 0, Argc);
                                                                            false -> xa_air_ok(['prim-ffi-null-ptr', [InTail, WantMv]])
                                                                        end;
                                                                        false -> case (FnName =:= "ffi-ptr-null?") of
                                                                            true -> case (not (Argc =:= 1)) of
                                                                                true -> xa_air_l_arity_err(FnName, 1, 1, Argc);
                                                                                false -> xa_air_ok(['prim-ffi-ptr-null-p', [InTail, WantMv]])
                                                                            end;
                                                                            false -> case ((FnName =:= "error") orelse (FnName =:= "__xa_contract_fail")) of
                                                                                true -> xa_air_ok(['prim-error', nil]);
                                                                                false -> case (not al_null(xa_air_l_rt_builtin(FnName))) of
                                                                                    true -> Bi = xa_air_l_rt_builtin(FnName),
                                                                                    Mn = al_nth(0, Bi),
                                                                                    Mx = al_nth(1, Bi),
                                                                                    Rtn = al_nth(2, Bi),
                                                                                    Cap0 = case al_truthy(xa_op_stdio_fd_call_p(FnName, Args)) of
                                                                                        true -> "io";
                                                                                        false -> al_nth(3, Bi)
                                                                                    end,
                                                                                    Cap = case ((Cap0 =:= "dyn") andalso
                                                                                        (al_truthy(PureCloOk) orelse
                                                                                            ((is_list(Args) andalso Args =/= []) andalso
                                                                                                al_truthy(xa_air_l_direct_callee_p(al_car(Args), Env, FnSigs))))) of
                                                                                        true -> nil;
                                                                                        false -> Cap0
                                                                                    end,
                                                                                    case ((Argc < Mn) orelse ((Mx >= 0) andalso (Argc > Mx))) of
                                                                                        true -> xa_air_l_arity_err(FnName, Mn, Mx, Argc);
                                                                                        false -> case ((Rtn =:= "rt_b_funcall") andalso (al_wrap((Argc - 1)) > 1030)) of
                                                                                            true -> xa_air_err("Too many call arguments (max 1030)");
                                                                                            false -> xa_air_ok(['prim-call-rt', [Rtn, Cap, InTail, WantMv]])
                                                                                        end
                                                                                    end;
                                                                                    false -> case al_null(xa_builtin_info(FnName)) of
                                                                                        true -> xa_air_err(("Unbound variable: " ++ FnName));
                                                                                        false -> xa_air_err(("air-lower: unknown function " ++ FnName))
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

%% Plan a builtin call with `pure-clo-ok` disabled.
xa_air_l_plan_builtin(FnName, Argc, Args, Env, FnSigs, InTail, WantMv) ->
    xa_air_l_plan_builtin_opts(FnName, Argc, Args, Env, FnSigs, InTail, WantMv, nil).

%% Resolve a symbol call following Lisp-1 precedence: `__xa_b_` aliases, lexical bindings (closure call),
%% user functions, then builtins.
xa_air_l_plan_call_opts(FnName, Argc, Args, Env, FnSigs, InTail, WantMv, PureCloOk) ->
    case ((al_len(FnName) > 0) andalso
        (al_at(FnName, 0) =:= 95) andalso
        al_truthy(xa_bi_alias_p(FnName))) of
        true -> xa_air_l_plan_builtin_opts(xa_bi_name(FnName), Argc, Args, Env, FnSigs, InTail, WantMv, PureCloOk);
        false -> case al_truthy(xa_sb_has_p(FnName, Env)) of
            true -> case (Argc > 1030) of
                true -> xa_air_err("Too many call arguments (max 1030)");
                false -> xa_air_ok(['call-clo-sym', [InTail, WantMv]])
            end;
            false -> Sig = xa_sb_get_val(FnName, FnSigs),
            case (is_list(Sig) andalso Sig =/= []) of
                true -> Arity = al_car(Sig),
                T1 = al_cdr(Sig),
                Retcnt = al_car(T1),
                T2 = al_cdr(T1),
                Fcaps = al_car(T2),
                T3 = al_cdr(T2),
                T4 = case (is_list(T3) andalso T3 =/= []) of
                    true -> al_cdr(T3);
                    false -> nil
                end,
                T5 = case (is_list(T4) andalso T4 =/= []) of
                    true -> al_cdr(T4);
                    false -> nil
                end,
                T6 = case (is_list(T5) andalso T5 =/= []) of
                    true -> al_cdr(T5);
                    false -> nil
                end,
                case (not (Argc =:= Arity)) of
                    true -> xa_air_l_arity_err(FnName, Arity, Arity, Argc);
                    false -> case ((is_list(T6) andalso T6 =/= []) andalso (al_car(T6) =:= 'extern-c')) of
                        true -> T7 = al_cdr(T6),
                        T8 = al_cdr(T7),
                        xa_air_ok(['call-ext', [al_car(T7), al_car(T8), al_car(al_cdr(T8)), InTail, WantMv]]);
                        false -> case (Argc > 1030) of
                            true -> xa_air_err("Too many call arguments (max 1030)");
                            false -> Wn = case ((is_list(T6) andalso T6 =/= []) andalso (al_car(T6) =:= dual) andalso al_pairp(al_cdr(T6))) of
                                true -> al_car(al_cdr(T6));
                                false -> nil
                            end,
                            S3 = case (Wn =:= nil orelse Wn =:= []) of
                                true -> T3;
                                false -> al_cdr(al_cdr(al_cdr(xa_sb_get_val(Wn, FnSigs))))
                            end,
                            S4 = al_cdr(S3),
                            S5 = al_cdr(S4),
                            S6 = case (is_list(S5) andalso S5 =/= []) of
                                true -> al_cdr(S5);
                                false -> nil
                            end,
                            xa_air_ok(
                                [
                                    'call-fn',
                                    [
                                        case (Wn =:= nil orelse Wn =:= []) of
                                            true -> FnName;
                                            false -> Wn
                                        end,
                                        Retcnt,
                                        Fcaps,
                                        InTail,
                                        WantMv,
                                        al_car(S3),
                                        al_car(S4),
                                        case (is_list(S5) andalso S5 =/= []) of
                                            true -> al_car(S5);
                                            false -> nil
                                        end,
                                        case ((is_list(S6) andalso S6 =/= []) andalso (al_car(S6) =:= sacc) andalso al_pairp(al_cdr(S6))) of
                                            true -> al_car(al_cdr(S6));
                                            false -> nil
                                        end
                                    ]
                                ]
                            )
                        end
                    end
                end;
                false -> case ((FnName =:= "t") orelse (FnName =:= "nil")) of
                    true -> case (Argc > 1030) of
                        true -> xa_air_err("Too many call arguments (max 1030)");
                        false -> xa_air_ok(['call-clo-sym', [InTail, WantMv]])
                    end;
                    false -> xa_air_l_plan_builtin_opts(FnName, Argc, Args, Env, FnSigs, InTail, WantMv, PureCloOk)
                end
            end
        end
    end.

%% Plan a symbol call with `pure-clo-ok` disabled.
xa_air_l_plan_call(FnName, Argc, Args, Env, FnSigs, InTail, WantMv) ->
    xa_air_l_plan_call_opts(FnName, Argc, Args, Env, FnSigs, InTail, WantMv, nil).

%% Lower one `->>` pipeline step by planning the step callee with the threaded value appended as its
%% final argument.
xa_air_l_eval_thread_step(Step, LastV, Env, InTail, WantMv, Kstk, St) ->
    Hd = case is_atom(Step) of
        true -> Step;
        false -> al_car(Step)
    end,
    ExplicitArgs = case is_atom(Step) of
        true -> nil;
        false -> al_cdr(Step)
    end,
    Argc = al_wrap((xa_list_len(ExplicitArgs) + 1)),
    case (not is_atom(Hd)) of
        true ->
            xa_air_l_eval_args_last(
                al_cons(Hd, ExplicitArgs),
                [LastV],
                Env,
                'call-clo',
                [InTail, WantMv],
                Kstk,
                St
            );
        false ->
            FnName = al_str(Hd),
            Pr = xa_air_l_plan_call_opts(
                FnName,
                Argc,
                ExplicitArgs,
                Env,
                xa_air_l_st_fnsigs(St),
                InTail,
                WantMv,
                xa_air_l_pure_clo_ok_p(St)
            ),
            case al_truthy(xa_air_err_p(Pr)) of
                true -> xa_air_l_cont([err, al_cdr(Pr)], Kstk, St);
                false ->
                    Plan = al_cdr(Pr),
                    Tag = al_nth(0, Plan),
                    Data = al_nth(1, Plan),
                    case (Tag =:= 'call-clo-sym') of
                        true -> xa_air_l_eval_args_last(al_cons(Hd, ExplicitArgs), [LastV], Env, 'call-clo', Data, Kstk, St);
                        false -> xa_air_l_eval_args_last(ExplicitArgs, [LastV], Env, Tag, Data, Kstk, St)
                    end
            end
    end.

%% Push all elements of a list onto an iterative AST scan worklist, optionally pairing each with an extra
%% tag/context.
xa_air_l_push_list_items(Xs, ItemTag, Extra, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            xa_air_l_push_list_items(
                al_cdr(Xs),
                ItemTag,
                Extra,
                al_cons(case (ItemTag =:= nil orelse ItemTag =:= []) of
                    true -> al_car(Xs);
                    false -> [al_car(Xs), Extra]
                end, Acc)
            )
    end.

%% Queue pair children of `xs` while validating proper-list termination in one pass, returning `orig` if improper.
% local
xa_air_l_push_setq_proper(Xs, Orig, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> Orig;
            false -> E = al_car(Xs),
            xa_air_l_push_setq_proper(
                al_cdr(Xs),
                Orig,
                case (is_list(E) andalso E =/= []) of
                    true -> al_cons(E, Acc);
                    false -> Acc
                end
            )
        end
    end.

%% Queue all `cond` clause test and body forms onto the `__xa_setq` scanner worklist.
xa_air_l_push_cond_scan(Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            Cl = al_car(Cls),
            xa_air_l_push_cond_scan(
                al_cdr(Cls),
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_air_l_push_setq_proper(Cl, Acc, Acc);
                    false -> Acc
                end
            )
    end.

%% Queue all `case` clause body forms onto the `__xa_setq` scanner worklist.
xa_air_l_push_case_scan(Cls, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            Cl = al_car(Cls),
            xa_air_l_push_case_scan(
                al_cdr(Cls),
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_air_l_push_setq_proper(al_cdr(Cl), Acc, Acc);
                    false -> Acc
                end
            )
    end.

%% Find `__xa_setq` targets without descending into quoted data or nested lambdas.
xa_air_l_scan_setq_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xa_air_l_scan_setq_loop(Rem, Acc);
                false -> case (not is_atom(al_car(E))) of
                    true -> xa_air_l_scan_setq_loop(xa_air_l_push_setq_proper(E, Rem, Rem), Acc);
                    false -> Hn = al_car(E),
                    Args = al_cdr(E),
                    case ((Hn =:= quote) orelse (Hn =:= lambda) orelse (Hn =:= '__xa_vec_lit')) of
                        true -> xa_air_l_scan_setq_loop(Rem, Acc);
                        false -> case (Hn =:= '__xa_setq') of
                            true -> case (not al_truthy(xa_air_proper_list_p(Args))) of
                                true -> xa_air_l_scan_setq_loop(Rem, Acc);
                                false ->
                                    Nm = case ((is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
                                        true -> al_str(al_car(Args));
                                        false -> nil
                                    end,
                                    Nacc = case (Nm =:= nil orelse Nm =:= []) of
                                        true -> Acc;
                                        false -> xa_sb_put(Nm, true, Acc)
                                    end,
                                    Rhs = al_nth(1, Args),
                                    xa_air_l_scan_setq_loop(
                                        case (is_list(Rhs) andalso Rhs =/= []) of
                                            true -> al_cons(Rhs, Rem);
                                            false -> Rem
                                        end,
                                        Nacc
                                    )
                            end;
                            false -> case (Hn =:= 'case') of
                                true -> case (not al_truthy(xa_air_proper_list_p(Args))) of
                                    true -> xa_air_l_scan_setq_loop(Rem, Acc);
                                    false ->
                                        Tail = xa_air_l_push_case_scan(al_cdr(Args), Rem),
                                        xa_air_l_scan_setq_loop(
                                            case al_pairp(al_car(Args)) of
                                                true -> al_cons(al_car(Args), Tail);
                                                false -> Tail
                                            end,
                                            Acc
                                        )
                                end;
                                false -> case (Hn =:= 'cond') of
                                    true -> case (not al_truthy(xa_air_proper_list_p(Args))) of
                                        true -> xa_air_l_scan_setq_loop(Rem, Acc);
                                        false -> xa_air_l_scan_setq_loop(xa_air_l_push_cond_scan(Args, Rem), Acc)
                                    end;
                                    false -> xa_air_l_scan_setq_loop(xa_air_l_push_setq_proper(Args, Rem, Rem), Acc)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Pre-scan a function or lambda body (which may be entirely immutable) for `__xa_setq` targets.
xa_air_l_scan_setq_names(Body) ->
    xa_air_l_scan_setq_loop(Body, nil).

%% Push every expression in a list onto a scope-aware AST worklist paired with the current bound-names set.
xa_air_l_push_bound_all(Xs, Bnd, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_l_push_bound_all(al_cdr(Xs), Bnd, al_cons([al_car(Xs), Bnd], Acc))
    end.

%% Queue `let`/`let*` RHS expressions with their active bound-name set and return the extended sequential
%% binding set.
xa_air_l_push_let_bnd(Bs, SeqP, Bnd, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(Bnd, Acc);
        false ->
            Bn = xa_air_l_let_bind_name(al_car(Bs)),
            case (Bn =:= nil orelse Bn =:= []) of
                true -> xa_air_l_push_let_bnd(al_cdr(Bs), SeqP, Bnd, Acc);
                false ->
                    S1 = al_cons([al_nth(1, Bn), Bnd], Acc),
                    Nb = case al_truthy(SeqP) of
                        true -> xa_sb_put(al_car(Bn), true, Bnd);
                        false -> Bnd
                    end,
                    xa_air_l_push_let_bnd(al_cdr(Bs), SeqP, Nb, S1)
            end
    end.

%% Queue `cond` clause test and body forms paired with the current lexical bound-name set.
xa_air_l_push_cond_bnd(Cls, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl)))) of
                true -> xa_air_l_push_cond_bnd(al_cdr(Cls), Bnd, Acc);
                false ->
                    xa_air_l_push_cond_bnd(
                        al_cdr(Cls),
                        Bnd,
                        xa_air_l_push_bound_all(al_cdr(Cl), Bnd, al_cons([al_car(Cl), Bnd], Acc))
                    )
            end
    end.

%% Queue `case` clause body forms paired with the current lexical bound-name set.
xa_air_l_push_case_bnd(Cls, Bnd, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Acc;
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl)))) of
                true -> xa_air_l_push_case_bnd(al_cdr(Cls), Bnd, Acc);
                false -> xa_air_l_push_case_bnd(al_cdr(Cls), Bnd, xa_air_l_push_bound_all(al_cdr(Cl), Bnd, Acc))
            end
    end.

%% Walk expressions tracking lexical shadowing to find outer mutable-variable keys written by `__xa_setq`.
xa_air_l_collect_mkeys_loop(Stk, Env, Seen, AccRev) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(AccRev);
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_nth(0, It),
            Bnd = al_nth(1, It),
            case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xa_air_proper_list_p(E)))) of
                true -> xa_air_l_collect_mkeys_loop(Rem, Env, Seen, AccRev);
                false -> case (not is_atom(al_car(E))) of
                    true -> xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(E, Bnd, Rem), Env, Seen, AccRev);
                    false -> Hn = al_str(al_car(E)),
                    Args = al_cdr(E),
                    case ((Hn =:= "quote") orelse (Hn =:= "lambda") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_air_l_collect_mkeys_loop(Rem, Env, Seen, AccRev);
                        false -> case (Hn =:= "__xa_setq") of
                            true -> Nm = case ((is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
                                true -> al_str(al_car(Args));
                                false -> nil
                            end,
                            Vh = case ((not (Nm =:= nil orelse Nm =:= [])) andalso al_null(xa_sb_has_p(Nm, Bnd))) of
                                true -> xa_sb_get_val(Nm, Env);
                                false -> nil
                            end,
                            Mkey = case ((is_list(Vh) andalso Vh =/= []) andalso (al_car(Vh) =:= mut)) of
                                true -> al_nth(1, Vh);
                                false -> nil
                            end,
                            AddP = ((not (Mkey =:= nil orelse Mkey =:= [])) andalso al_null(xa_sb_has_p(Mkey, Seen))),
                            Nseen = case al_truthy(AddP) of
                                true -> xa_sb_put(Mkey, true, Seen);
                                false -> Seen
                            end,
                            Nacc = case al_truthy(AddP) of
                                true -> al_cons(Mkey, AccRev);
                                false -> AccRev
                            end,
                            Nstk = case al_pairp(al_cdr(Args)) of
                                true -> al_cons([al_nth(1, Args), Bnd], Rem);
                                false -> Rem
                            end,
                            xa_air_l_collect_mkeys_loop(Nstk, Env, Nseen, Nacc);
                            false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                true -> case ((Args =:= nil orelse Args =:= []) orelse (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                    true -> xa_air_l_collect_mkeys_loop(Rem, Env, Seen, AccRev);
                                    false ->
                                        SeqP = (Hn =:= "let*"),
                                        Pr = xa_air_l_push_let_bnd(al_car(Args), SeqP, Bnd, Rem),
                                        Nbnd = case al_truthy(SeqP) of
                                            true -> al_car(Pr);
                                            false -> xa_air_l_bind_let_names(al_car(Args), Bnd)
                                        end,
                                        xa_air_l_collect_mkeys_loop(
                                            xa_air_l_push_bound_all(al_cdr(Args), Nbnd, al_cdr(Pr)),
                                            Env,
                                            Seen,
                                            AccRev
                                        )
                                end;
                                false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                    true -> case ((Args =:= nil orelse Args =:= []) orelse
                                        al_null(al_cdr(Args)) orelse
                                        (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                        true -> xa_air_l_collect_mkeys_loop(Rem, Env, Seen, AccRev);
                                        false ->
                                            Nbnd_1 = xa_air_l_bind_sym_names(al_car(Args), Bnd),
                                            S1 = al_cons([al_nth(1, Args), Bnd], Rem),
                                            xa_air_l_collect_mkeys_loop(
                                                xa_air_l_push_bound_all(al_cdr(al_cdr(Args)), Nbnd_1, S1),
                                                Env,
                                                Seen,
                                                AccRev
                                            )
                                    end;
                                    false -> case (Hn =:= "case") of
                                        true -> Nstk_1 = case (is_list(Args) andalso Args =/= []) of
                                            true -> al_cons([al_car(Args), Bnd], xa_air_l_push_case_bnd(al_cdr(Args), Bnd, Rem));
                                            false -> Rem
                                        end,
                                        xa_air_l_collect_mkeys_loop(Nstk_1, Env, Seen, AccRev);
                                        false -> case (Hn =:= "cond") of
                                            true -> xa_air_l_collect_mkeys_loop(xa_air_l_push_cond_bnd(Args, Bnd, Rem), Env, Seen, AccRev);
                                            false -> xa_air_l_collect_mkeys_loop(xa_air_l_push_bound_all(Args, Bnd, Rem), Env, Seen, AccRev)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Deduplicate and append mutable-variable keys while preserving first-seen order.
xa_air_l_union_mkeys_loop(Xs, Seen, AccRev) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(AccRev);
        false ->
            K = al_car(Xs),
            case al_truthy(xa_sb_has_p(K, Seen)) of
                true -> xa_air_l_union_mkeys_loop(al_cdr(Xs), Seen, AccRev);
                false -> xa_air_l_union_mkeys_loop(al_cdr(Xs), xa_sb_put(K, true, Seen), al_cons(K, AccRev))
            end
    end.

%% Collect the ordered union of outer mutable-variable keys and any keys mutated within a list of expressions.
xa_air_l_collect_setq_mkeys(Exprs, Env, OuterMkeys) ->
    InitStk = xa_air_l_push_bound_all(Exprs, #{}, nil),
    Found = xa_air_l_collect_mkeys_loop(InitStk, Env, #{}, nil),
    xa_air_l_union_mkeys_loop(
        Found,
        #{},
        lists:reverse(xa_air_l_union_mkeys_loop(OuterMkeys, #{}, nil))
    ).

%% Queue `->>` step symbols and subexpressions paired with the current lexical bound-name set for
%% free-variable analysis.
xa_air_l_push_thread_bnd(Steps, Bnd, Acc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> Acc;
        false ->
            S = al_car(Steps),
            S1 = case is_atom(S) of
                true -> al_cons([S, Bnd], Acc);
                false -> case ((is_list(S) andalso S =/= []) andalso al_truthy(xa_air_proper_list_p(S))) of
                    true -> xa_air_l_push_bound_all(S, Bnd, Acc);
                    false -> Acc
                end
            end,
            xa_air_l_push_thread_bnd(al_cdr(Steps), Bnd, S1)
    end.

%% Compute the ordered list of captured `(name . outer-ssa)` free variables referenced inside a `lambda` body.
xa_air_l_free_vars_loop(Stk, Env, St, Seen, AccRev) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(AccRev);
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_nth(0, It),
            Bnd = al_nth(1, It),
            case is_atom(E) of
                true -> Nm = al_str(E),
                case ((not al_truthy(xa_bi_alias_p(Nm))) andalso
                    al_null(xa_sb_has_p(Nm, Bnd)) andalso
                    al_null(xa_sb_has_p(Nm, Seen))) of
                    true ->
                        Ev = xa_sb_get_val(Nm, Env),
                        case (not (Ev =:= nil orelse Ev =:= [])) of
                            true ->
                                Ssa = xa_air_l_lookup_var(Ev, St),
                                xa_air_l_free_vars_loop(Rem, Env, St, xa_sb_put(Nm, true, Seen), al_cons(al_cons(Nm, Ssa), AccRev));
                            false -> xa_air_l_free_vars_loop(Rem, Env, St, Seen, AccRev)
                        end;
                    false -> xa_air_l_free_vars_loop(Rem, Env, St, Seen, AccRev)
                end;
                false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xa_air_proper_list_p(E)))) of
                    true -> xa_air_l_free_vars_loop(Rem, Env, St, Seen, AccRev);
                    false -> case (not is_atom(al_car(E))) of
                        true -> xa_air_l_free_vars_loop(xa_air_l_push_bound_all(E, Bnd, Rem), Env, St, Seen, AccRev);
                        false -> Hn = al_str(al_car(E)),
                        Args = al_cdr(E),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> xa_air_l_free_vars_loop(Rem, Env, St, Seen, AccRev);
                            false -> case (Hn =:= "lambda") of
                                true -> case ((Args =:= nil orelse Args =:= []) orelse (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                    true -> xa_air_l_free_vars_loop(Rem, Env, St, Seen, AccRev);
                                    false ->
                                        Pr = xa_air_l_parse_params_full(al_car(Args)),
                                        case al_truthy(xa_air_err_p(Pr)) of
                                            true -> xa_air_l_free_vars_loop(Rem, Env, St, Seen, AccRev);
                                            false ->
                                                Rns = al_nth(2, al_cdr(Pr)),
                                                Nbnd = xa_air_l_seed_param_names_set(Rns, Bnd),
                                                xa_air_l_free_vars_loop(xa_air_l_push_bound_all(al_cdr(Args), Nbnd, Rem), Env, St, Seen, AccRev)
                                        end
                                end;
                                false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                    true -> case ((Args =:= nil orelse Args =:= []) orelse (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                        true -> xa_air_l_free_vars_loop(Rem, Env, St, Seen, AccRev);
                                        false ->
                                            SeqP = (Hn =:= "let*"),
                                            Pr_1 = xa_air_l_push_let_bnd(al_car(Args), SeqP, Bnd, Rem),
                                            Nbnd_1 = case al_truthy(SeqP) of
                                                true -> al_car(Pr_1);
                                                false -> xa_air_l_bind_let_names(al_car(Args), Bnd)
                                            end,
                                            xa_air_l_free_vars_loop(
                                                xa_air_l_push_bound_all(al_cdr(Args), Nbnd_1, al_cdr(Pr_1)),
                                                Env,
                                                St,
                                                Seen,
                                                AccRev
                                            )
                                    end;
                                    false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                        true -> case ((Args =:= nil orelse Args =:= []) orelse
                                            al_null(al_cdr(Args)) orelse
                                            (not al_truthy(xa_air_proper_list_p(al_car(Args))))) of
                                            true -> xa_air_l_free_vars_loop(Rem, Env, St, Seen, AccRev);
                                            false ->
                                                Nbnd_2 = xa_air_l_bind_sym_names(al_car(Args), Bnd),
                                                S1 = al_cons([al_nth(1, Args), Bnd], Rem),
                                                xa_air_l_free_vars_loop(
                                                    xa_air_l_push_bound_all(al_cdr(al_cdr(Args)), Nbnd_2, S1),
                                                    Env,
                                                    St,
                                                    Seen,
                                                    AccRev
                                                )
                                        end;
                                        false -> case (Hn =:= "case") of
                                            true -> Nstk = case (is_list(Args) andalso Args =/= []) of
                                                true -> al_cons([al_car(Args), Bnd], xa_air_l_push_case_bnd(al_cdr(Args), Bnd, Rem));
                                                false -> Rem
                                            end,
                                            xa_air_l_free_vars_loop(Nstk, Env, St, Seen, AccRev);
                                            false -> case (Hn =:= "cond") of
                                                true -> xa_air_l_free_vars_loop(xa_air_l_push_cond_bnd(Args, Bnd, Rem), Env, St, Seen, AccRev);
                                                false -> case (Hn =:= "->>") of
                                                    true -> case (Args =:= nil orelse Args =:= []) of
                                                        true -> xa_air_l_free_vars_loop(Rem, Env, St, Seen, AccRev);
                                                        false ->
                                                            xa_air_l_free_vars_loop(
                                                                al_cons([al_car(Args), Bnd], xa_air_l_push_thread_bnd(al_cdr(Args), Bnd, Rem)),
                                                                Env,
                                                                St,
                                                                Seen,
                                                                AccRev
                                                            )
                                                    end;
                                                    false -> case (al_truthy(xa_air_l_special_form_p(Hn)) orelse al_truthy(xa_bi_alias_p(Hn))) of
                                                        true -> xa_air_l_free_vars_loop(xa_air_l_push_bound_all(Args, Bnd, Rem), Env, St, Seen, AccRev);
                                                        false -> xa_air_l_free_vars_loop(xa_air_l_push_bound_all(E, Bnd, Rem), Env, St, Seen, AccRev)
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

%% Seed a function or lambda entry environment from parameters, allocating mutable slots for any
%% parameter mutated by `__xa_setq`.
xa_air_l_seed_param_env_mut(Params, RawPnames, Env, Used, St) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> [Env, Used, St];
        false ->
            SsaNm = al_nth(0, al_car(Params)),
            RawNm = case (is_list(RawPnames) andalso RawPnames =/= []) of
                true -> al_car(RawPnames);
                false -> SsaNm
            end,
            Br = xa_air_l_bind_lex(RawNm, SsaNm, Env, St),
            xa_air_l_seed_param_env_mut(
                al_cdr(Params),
                case (is_list(RawPnames) andalso RawPnames =/= []) of
                    true -> al_cdr(RawPnames);
                    false -> nil
                end,
                al_car(Br),
                xa_sb_put(SsaNm, true, Used),
                al_cdr(Br)
            )
    end.

%% Bind post-guard `body_0` SSA block parameters back to source parameter names, creating mutable slots
%% where needed.
xa_air_l_bind_body_params_mut(RawPnames, Bnames, Env, BparamsAcc, St) ->
    case (RawPnames =:= nil orelse RawPnames =:= []) of
        true -> [Env, lists:reverse(BparamsAcc), St];
        false ->
            RawNm = al_car(RawPnames),
            Bnm = al_car(Bnames),
            Br = xa_air_l_bind_lex(RawNm, Bnm, Env, St),
            xa_air_l_bind_body_params_mut(
                al_cdr(RawPnames),
                al_cdr(Bnames),
                al_car(Br),
                al_cons([Bnm, "val", nil], BparamsAcc),
                al_cdr(Br)
            )
    end.

%% Emit `l.load` instructions at offsets `36 + 8*i` from `l.clo.self` to unpack captured closure
%% variables into the lambda entry environment.
xa_air_l_emit_lam_caps_loop(Caps, SelfClo, Idx, Env, St) ->
    case (Caps =:= nil orelse Caps =:= []) of
        true -> al_cons(Env, St);
        false ->
            OrigNm = al_car(al_car(Caps)),
            Off = al_wrap((36 + al_wrap((8 * Idx)))),
            Lr = xa_air_l_emit1("cap", "val", "l.load", [['imm-type', "val"], [var, SelfClo], ['imm-i', Off]], St),
            Br = xa_air_l_bind_lex(OrigNm, al_car(Lr), Env, al_cdr(Lr)),
            xa_air_l_emit_lam_caps_loop(al_cdr(Caps), SelfClo, al_wrap((Idx + 1)), al_car(Br), al_cdr(Br))
    end.

%% Mint a unique lifted lambda function name `__air_lam_<root>_<id>` avoiding collisions with existing signatures.
xa_air_l_fresh_lam_name(RootFn, LamId, FnSigs) ->
    Cand = xa_cat4("__air_lam_", RootFn, "_", al_str(LamId)),
    case al_null(xa_sb_has_p(Cand, FnSigs)) of
        true -> al_cons(Cand, al_wrap((LamId + 1)));
        false -> xa_air_l_fresh_lam_name(RootFn, al_wrap((LamId + 1)), FnSigs)
    end.

%% Extract `(var <ssa>)` operands for captured outer values to pass into `h.clo.new`.
xa_air_l_cap_vars_loop(Caps, Acc) ->
    case (Caps =:= nil orelse Caps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_cap_vars_loop(al_cdr(Caps), al_cons([var, al_cdr(al_car(Caps))], Acc))
    end.

%% Extract a compiler-injected leading `(__xa_lam_ret "<kind>")` return-guard directive from a lambda body,
%% returning `(cons kind-str remaining-body)` or `(cons nil body0)` when absent.
xa_air_l_extract_lam_ret(Body0) ->
    case ((is_list(Body0) andalso Body0 =/= []) andalso al_pairp(al_cdr(Body0))) of
        true ->
            Hd = al_car(Body0),
            case ((is_list(Hd) andalso Hd =/= []) andalso
                al_truthy(xa_air_proper_list_p(Hd)) andalso
                (xa_list_len(Hd) =:= 2) andalso
                al_truthy(xa_air_l_sym_eq(al_car(Hd), "__xa_lam_ret")) andalso
                is_list(al_nth(1, Hd))) of
                true -> al_cons(al_nth(1, Hd), al_cdr(Body0));
                false -> al_cons(nil, Body0)
            end;
        false -> al_cons(nil, Body0)
    end.

%% Lambda-lift an anonymous `(lambda params body...)` into a top-level AIR function, record it in module
%% state, and emit `h.clo.new` with its captures.
xa_air_l_lower_lambda(Pforms, Body0, Env, St) ->
    case (not al_truthy(xa_air_proper_list_p(Pforms))) of
        true -> al_cons(xa_air_err("air-lower: lambda params must be proper list"), St);
        false ->
            Pr = xa_air_l_parse_params_full(Pforms),
            case al_truthy(xa_air_err_p(Pr)) of
                true -> al_cons(Pr, St);
                false ->
                    Pinfo = al_cdr(Pr),
                    Params = al_nth(0, Pinfo),
                    Pguards = al_nth(1, Pinfo),
                    RawPnames = al_nth(2, Pinfo),
                    Lret = xa_air_l_extract_lam_ret(Body0),
                    LamRetGk = al_car(Lret),
                    Body = xa_air_l_strip_contracts(al_cdr(Lret)),
                    case (xa_list_len(Params) > 1030) of
                        true -> al_cons(xa_air_err("air-lower: Too many function parameters (max 1030)"), St);
                        false -> case (Body =:= nil orelse Body =:= []) of
                            true -> al_cons(xa_air_err("air-lower: empty lambda body"), St);
                            false -> Bnd0 = xa_air_l_seed_param_names_set(RawPnames, #{}),
                            Caps = xa_air_l_free_vars_loop(xa_air_l_push_bound_all(Body, Bnd0, nil), Env, St, #{}, nil),
                            FnSigs0 = xa_air_l_st_fnsigs(St),
                            Root0 = begin
                                Rf = xa_air_l_st_rootfn(St),
                                case (is_list(Rf) andalso (al_len(Rf) > 0)) of
                                    true -> Rf;
                                    false ->
                                        Cf = xa_air_l_st_fn(St),
                                        case is_list(Cf) of
                                            true -> Cf;
                                            false -> "fn"
                                        end
                                end
                            end,
                            Lnr = xa_air_l_fresh_lam_name(Root0, xa_air_l_st_lamid(St), FnSigs0),
                            LamName = al_car(Lnr),
                            NlamId = al_cdr(Lnr),
                            Retcnt = case (not (LamRetGk =:= nil orelse LamRetGk =:= [])) of
                                true -> 1;
                                false -> xa_air_l_infer_fn_retcnt(Body, xa_append_fast(RawPnames, Caps), al_cons(FnSigs0, true))
                            end,
                            Rguards = case ((LamRetGk =:= nil orelse LamRetGk =:= []) orelse (LamRetGk =:= "any")) of
                                true -> nil;
                                false ->
                                    Gk = xa_air_l_guard_kind_sym(LamRetGk),
                                    case (Gk =:= nil orelse Gk =:= []) of
                                        true -> nil;
                                        false -> [Gk]
                                    end
                            end,
                            case (Retcnt > 8) of
                                true -> al_cons(xa_air_err("values: more than 8 return values not supported"), St);
                                false ->
                                    HasPguards = xa_air_l_has_nonnil_p(Pguards),
                                    SelfTgt = case al_truthy(HasPguards) of
                                        true -> "body_0";
                                        false -> "entry"
                                    end,
                                    Sq = xa_air_l_scan_setq_names(Body),
                                    Eu = xa_air_l_seed_param_env(Params, #{}, #{}),
                                    Used0 = al_cdr(Eu),
                                    StLam1 = xa_air_l_st_inherit_uret(
                                        St,
                                        xa_air_l_st_mk_lam(
                                            St,
                                            LamName,
                                            xa_list_len(Params),
                                            Retcnt,
                                            FnSigs0,
                                            Rguards,
                                            SelfTgt,
                                            case al_truthy(HasPguards) of
                                                true -> Pguards;
                                                false -> nil
                                            end,
                                            NlamId,
                                            Sq,
                                            Root0,
                                            Used0
                                        )
                                    ),
                                    StEnt0 = xa_air_l_open_blk("entry", Params, nil, StLam1),
                                    CapRes = case (Caps =:= nil orelse Caps =:= []) of
                                        true -> al_cons(#{}, StEnt0);
                                        false ->
                                            Scr = xa_air_l_emit1("sclo", "val", "l.clo.self", nil, StEnt0),
                                            xa_air_l_emit_lam_caps_loop(Caps, al_car(Scr), 0, #{}, al_cdr(Scr))
                                    end,
                                    Env1 = al_car(CapRes),
                                    StEnt1 = al_cdr(CapRes),
                                    Prep = case (not al_truthy(HasPguards)) of
                                        true ->
                                            Se = xa_air_l_seed_param_env_mut(Params, RawPnames, Env1, Used0, StEnt1),
                                            al_cons(al_nth(0, Se), al_nth(2, Se));
                                        false ->
                                            Gr = xa_air_l_emit_param_guards_loop(Params, Pguards, StEnt1, nil),
                                            Gvars = al_car(Gr),
                                            St1 = xa_air_l_close_blk(xa_air_l_jump_term("body_0", Gvars, al_cdr(Gr)), al_cdr(Gr)),
                                            Bvr = xa_air_l_fresh_vals_loop("bp_", xa_list_len(Params), St1, nil),
                                            Bpnames = al_car(Bvr),
                                            BpSpecs = xa_air_l_params_add_nil_facts(xa_air_l_mk_dst_specs(Bpnames, nil), nil),
                                            St2 = xa_air_l_open_blk_mut("body_0", BpSpecs, nil, al_cdr(Bvr)),
                                            Bb = xa_air_l_bind_body_params_mut(RawPnames, Bpnames, Env1, nil, St2),
                                            al_cons(al_nth(0, Bb), al_nth(2, Bb))
                                    end,
                                    Res = xa_air_l_eval_seq(Body, al_car(Prep), true, xa_air_l_retcnt_capacity(Retcnt), nil, al_cdr(Prep)),
                                    Vres = al_car(Res),
                                    StEnd = al_cdr(Res),
                                    case (al_car(Vres) =:= err) of
                                        true -> al_cons(xa_air_err(al_nth(1, Vres)), St);
                                        false ->
                                            RawBlks = lists:reverse(xa_air_l_st_fblks(StEnd)),
                                            Bi = xa_air_l_build_blks_loop(RawBlks, 0, xa_air_l_st_loophdr(StEnd), SelfTgt, nil, #{}, nil, 0, #{}),
                                            Rets = xa_air_l_n_vals(xa_air_l_retcnt_capacity(Retcnt), nil),
                                            LamCaps = xa_air_l_st_rcaps(StEnd),
                                            LamFn = xa_air_mk_fn(
                                                LamName,
                                                Params,
                                                Rets,
                                                0,
                                                LamCaps,
                                                xa_air_list_to_vec(al_nth(0, Bi)),
                                                al_nth(1, Bi),
                                                al_nth(2, Bi),
                                                al_nth(3, Bi),
                                                case (Retcnt < 0) of
                                                    true -> ["var-results"];
                                                    false -> nil
                                                end
                                            ),
                                            FnSigs1 = xa_sb_put(LamName, [xa_list_len(Params), Retcnt, LamCaps, Rguards], xa_air_l_st_fnsigs(StEnd)),
                                            Nlifted = al_cons(LamFn, xa_air_l_st_lifted(StEnd)),
                                            StBack = xa_air_l_st_restore_lam(St, StEnd, FnSigs1, Nlifted),
                                            Cattrs = xa_air_l_caps_attrs(LamCaps),
                                            StCap = xa_air_l_st_add_cap(StBack, LamCaps),
                                            CloArgs = al_cons(['imm-sym', LamName], xa_air_l_cap_vars_loop(Caps, nil)),
                                            Cr = xa_air_l_emit1_attrs("clo", "val", "h.clo.new", CloArgs, Cattrs, StCap),
                                            al_cons(xa_air_ok(al_car(Cr)), al_cdr(Cr))
                                    end
                            end
                        end
                    end
            end
    end.

%% Unbox raw-f64-struct constructor fields: an `h.check` of kind `f64` (trapping with `type` like a field type guard;
%% dropped when the field is proven f64) then `h.f64.unbox`, which reuses the raw register of a same-block f64 result
%% whose box H->L lowering then elides.
xa_air_l_unbox_f64_loop(Vnames, St, Acc) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            V = al_car(Vnames),
            Cr = xa_air_l_emit1("fc", "val", "h.check", [['imm-kind', "f64"], [var, V]], St),
            Ur = xa_air_l_emit1("fu", "f64", "h.f64.unbox", [[var, al_car(Cr)]], al_cdr(Cr)),
            xa_air_l_unbox_f64_loop(al_cdr(Vnames), al_cdr(Ur), al_cons(al_car(Ur), Acc))
    end.

%% Store unboxed `f64` or `i64` field values sequentially at byte offsets `16 + 8*i` of a freshly
%% allocated raw struct.
xa_air_l_store_raw_fields(Mty, P, Uvars, Idx, St) ->
    case (Uvars =:= nil orelse Uvars =:= []) of
        true -> St;
        false ->
            St1 = xa_air_l_emit_0(
                "l.store",
                [['imm-type', Mty], [var, P], ['imm-i', al_wrap((16 + al_wrap((Idx * 8))))], [var, al_car(Uvars)]],
                St
            ),
            xa_air_l_store_raw_fields(Mty, P, al_cdr(Uvars), al_wrap((Idx + 1)), St1)
    end.

%% Strip an outer `(quote sym)` wrapper from a raw-struct tag argument if present.
xa_air_l_unwrap_tag_sym(TagQ) ->
    case ((is_list(TagQ) andalso TagQ =/= []) andalso
        al_truthy(xa_air_proper_list_p(TagQ)) andalso
        al_truthy(xa_air_l_sym_eq(al_car(TagQ), "quote")) andalso
        al_pairp(al_cdr(TagQ))) of
        true -> al_nth(1, TagQ);
        false -> TagQ
    end.

%% Lower `__xa_raw_f64_struct`: unbox f64 fields, allocate a subtag-120 object, store its tag and unboxed
%% fields, and tag as pointer 5.
xa_air_l_emit_raw_f64_struct(TagQ, Vnames, St) ->
    Ur = xa_air_l_unbox_f64_loop(Vnames, St, nil),
    Uvars = al_car(Ur),
    St1 = al_cdr(Ur),
    Tr = xa_air_l_quote_eval(xa_air_l_unwrap_tag_sym(TagQ), St1),
    TagV = al_car(Tr),
    St2 = al_cdr(Tr),
    K = xa_list_len(Uvars),
    Totb = al_wrap((16 + al_wrap((K * 8)))),
    Hdr = al_wrap((al_wrap((Totb * 256)) + 120)),
    Pr = xa_air_l_emit1("rs", "ptr", "l.alloc", [['imm-i', Totb], ['imm-i', Hdr]], St2),
    P = al_car(Pr),
    _Th1 = xa_air_l_emit_0("l.store", [['imm-type', "val"], [var, P], ['imm-i', 8], [var, TagV]], al_cdr(Pr)),
    _Th2 = xa_air_l_store_raw_fields("f64", P, Uvars, 0, _Th1),
    xa_air_l_emit1("rfs", "val", "l.tag", [[var, P], ['imm-i', 5]], _Th2).

%% Emit inline fixnum-shift fast paths plus bignum `rt_val_to_raw_i64` / `trap i64` slow paths to unbox
%% raw-i64-struct fields.
xa_air_l_unbox_i64_loop(Vnames, St, Acc) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            V = al_car(Vnames),
            Wr = xa_air_l_emit1("iw", "i64", "l.val.bits", [[var, V]], St),
            W = al_car(Wr),
            Tgr = xa_air_l_emit1("itg", "i64", "l.and", [[var, W], ['imm-i', 7]], al_cdr(Wr)),
            Isf = xa_air_l_emit1("ifx", "b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 0]], al_cdr(Tgr)),
            Bf = xa_air_l_fresh_blk("rif_", al_cdr(Isf)),
            Bs = xa_air_l_fresh_blk("ris_", al_cdr(Bf)),
            Bd = xa_air_l_fresh_blk("rid_", al_cdr(Bs)),
            Bt = xa_air_l_fresh_blk("rit_", al_cdr(Bd)),
            Bb = xa_air_l_fresh_blk("rib_", al_cdr(Bt)),
            St1 = xa_air_l_close_blk(
                xa_air_mk_term(
                    "br",
                    [[var, al_car(Isf)], ['blk-ref', al_car(Bf), nil], ['blk-ref', al_car(Bs), nil]],
                    nil,
                    nil
                ),
                al_cdr(Bb)
            ),
            St2 = xa_air_l_open_blk(al_car(Bf), nil, nil, St1),
            Rfr = xa_air_l_emit1("irf", "i64", "l.sar", [[var, W], ['imm-i', 3]], St2),
            St3 = xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', al_car(Bd), [[var, al_car(Rfr)]]]], nil, nil),
                al_cdr(Rfr)
            ),
            St4 = xa_air_l_open_blk(al_car(Bs), nil, ["cold"], St3),
            Is6 = xa_air_l_emit1("ib6", "b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 6]], St4),
            St4a = xa_air_l_close_blk(
                xa_air_mk_term(
                    "br",
                    [[var, al_car(Is6)], ['blk-ref', al_car(Bb), nil], ['blk-ref', al_car(Bt), nil]],
                    nil,
                    nil
                ),
                al_cdr(Is6)
            ),
            St4b = xa_air_l_open_blk(al_car(Bt), nil, ["cold"], St4a),
            St4c = xa_air_l_close_blk(xa_air_mk_term("trap", [['imm-sym', "i64"], [var, V]], nil, nil), St4b),
            St4d = xa_air_l_open_blk(al_car(Bb), nil, ["cold"], St4c),
            Rsr = xa_air_l_emit1("irs", "i64", "call.rt", [['imm-sym', "rt_val_to_raw_i64"], [var, V]], St4d),
            St5 = xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', al_car(Bd), [[var, al_car(Rsr)]]]], nil, nil),
                al_cdr(Rsr)
            ),
            Rvr = xa_air_l_fresh_val("iru_", St5),
            St6 = xa_air_l_open_blk(al_car(Bd), [[al_car(Rvr), "i64", nil]], nil, al_cdr(Rvr)),
            xa_air_l_unbox_i64_loop(al_cdr(Vnames), St6, al_cons(al_car(Rvr), Acc))
    end.

%% Lower `__xa_raw_i64_struct`: unbox i64 fields, allocate a subtag-152 object, store its tag and unboxed
%% fields, and tag as pointer 5.
xa_air_l_emit_raw_i64_struct(TagQ, Vnames, St) ->
    Ur = xa_air_l_unbox_i64_loop(Vnames, St, nil),
    Rvars = al_car(Ur),
    St1 = al_cdr(Ur),
    Tr = xa_air_l_quote_eval(xa_air_l_unwrap_tag_sym(TagQ), St1),
    TagV = al_car(Tr),
    St2 = al_cdr(Tr),
    K = xa_list_len(Rvars),
    Totb = al_wrap((16 + al_wrap((K * 8)))),
    Hdr = al_wrap((al_wrap((Totb * 256)) + 152)),
    Pr = xa_air_l_emit1("rs", "ptr", "l.alloc", [['imm-i', Totb], ['imm-i', Hdr]], St2),
    P = al_car(Pr),
    _Th1 = xa_air_l_emit_0("l.store", [['imm-type', "val"], [var, P], ['imm-i', 8], [var, TagV]], al_cdr(Pr)),
    _Th2 = xa_air_l_store_raw_fields("i64", P, Rvars, 0, _Th1),
    xa_air_l_emit1("ris", "val", "l.tag", [[var, P], ['imm-i', 5]], _Th2).

%% Lower constant-index `__xa_raw_f64_ref` on a raw f64 struct known to hold field `ci`: load the field and box it with
%% `h.f64.box` (elided by H->L lowering when only same-block f64 consumers use it).
xa_air_l_emit_raw_known_f64_ref(ObjV, Ci, St) ->
    Fvr = xa_air_l_emit1(
        "rfv",
        "f64",
        "l.load",
        [['imm-type', "f64"], [var, ObjV], ['imm-i', al_wrap((11 + al_wrap((al_wrap((Ci - 1)) * 8))))]],
        St
    ),
    xa_air_l_emit1("rfb", "val", "h.f64.box", [[var, al_car(Fvr)]], al_cdr(Fvr)).

%% Lower constant-index `__xa_raw_i64_ref` on a raw i64 struct known to hold field `ci`: load the field and box it as a
%% fixnum, or as a bignum through cold `rt_i64_to_val` when it does not fit.
xa_air_l_emit_raw_known_i64_ref(ObjV, Ci, St) ->
    Rvr = xa_air_l_emit1(
        "rrv",
        "i64",
        "l.load",
        [['imm-type', "i64"], [var, ObjV], ['imm-i', al_wrap((11 + al_wrap((al_wrap((Ci - 1)) * 8))))]],
        St
    ),
    Rv = al_car(Rvr),
    Shr = xa_air_l_fresh_val("rsh_", al_cdr(Rvr)),
    Ovfr = xa_air_l_fresh_val("rov_", al_cdr(Shr)),
    St1 = xa_air_l_emit_inst(
        xa_air_mk_inst(
            [[al_car(Shr), "i64"], [al_car(Ovfr), "b1"]],
            "l.mul.ovf",
            [[var, Rv], ['imm-i', 8]],
            nil,
            nil,
            nil
        ),
        al_cdr(Ovfr)
    ),
    Bo = xa_air_l_fresh_blk("rso_", St1),
    Bv = xa_air_l_fresh_blk("rsv_", al_cdr(Bo)),
    Bj = xa_air_l_fresh_blk("rsj_", al_cdr(Bv)),
    St2 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[var, al_car(Ovfr)], ['blk-ref', al_car(Bv), nil], ['blk-ref', al_car(Bo), nil]],
            nil,
            nil
        ),
        al_cdr(Bj)
    ),
    Fwr = xa_air_l_emit1(
        "rfx",
        "val",
        "l.fix.word",
        [[var, al_car(Shr)]],
        xa_air_l_open_blk(al_car(Bo), nil, nil, St2)
    ),
    St3 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [['blk-ref', al_car(Bj), [[var, al_car(Fwr)]]]], nil, nil),
        al_cdr(Fwr)
    ),
    Bvr = xa_air_l_emit1(
        "rbg",
        "val",
        "call.rt",
        [['imm-sym', "rt_i64_to_val"], [var, Rv]],
        xa_air_l_open_blk(al_car(Bv), nil, ["cold"], St3)
    ),
    St4 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [['blk-ref', al_car(Bj), [[var, al_car(Bvr)]]]], nil, nil),
        al_cdr(Bvr)
    ),
    Resr = xa_air_l_fresh_val("rr_", St4),
    al_cons(al_car(Resr), xa_air_l_open_blk(al_car(Bj), [[al_car(Resr), "val", nil]], nil, al_cdr(Resr))).

%% Field count of the raw struct (subtag `sub`) that symbol `e` names in `env` when it is a struct parameter whose
%% guard dominates the whole body (or was elided as proven): the third table of the function's FBIP slot. Else nil.
xa_air_l_known_raw_struct_nf(Sub, E, Env, St) ->
    Fb = xa_air_l_st_fbip(St),
    case ((not (is_list(Fb) andalso Fb =/= [])) orelse
        (not al_pairp(al_cdr(Fb))) orelse
        (not al_pairp(al_cdr(al_cdr(Fb)))) orelse
        (not is_atom(E))) of
        true -> nil;
        false ->
            Km = al_nth(2, Fb),
            Vh = xa_sb_get_val(al_str(E), Env),
            Hit = case (is_list(Vh) andalso (not (Km =:= nil orelse Km =:= []))) of
                true -> xa_sb_get_val(Vh, Km);
                false -> nil
            end,
            case ((is_list(Hit) andalso Hit =/= []) andalso (al_car(Hit) =:= Sub)) of
                true -> al_cdr(Hit);
                false -> nil
            end
    end.

%% Map `(pname sub nf)` struct/tuple, `(pname 'opt kind)` optional and `(pname 'st (nf . tag))` exact boxed struct
%% parameter entries through the entry environment to SSA name -> `(sub . nf)` or `('opt . kind)`, and
%% `xa-air-l-sacc-key` of the SSA name -> `(nf . tag)`.
xa_air_l_known_struct_map(Kst, Env, Acc) ->
    case (Kst =:= nil orelse Kst =:= []) of
        true -> Acc;
        false ->
            It = al_car(Kst),
            Vh = xa_sb_get_val(al_nth(0, It), Env),
            Tag = al_nth(1, It),
            xa_air_l_known_struct_map(
                al_cdr(Kst),
                Env,
                case (Tag =:= notc) of
                    true -> xa_sb_put(" ?notc", true, Acc);
                    false -> case (not is_list(Vh)) of
                        true -> Acc;
                        false -> case (Tag =:= st) of
                            true -> xa_sb_put(xa_air_l_sacc_key(Vh), al_nth(2, It), Acc);
                            false -> case (Tag =:= vs) of
                                true -> xa_sb_put(xa_vlin_sv_vs_key(Vh), al_nth(2, It), Acc);
                                false -> case (is_number(Tag) orelse (Tag =:= opt)) of
                                    true -> xa_sb_put(Vh, al_cons(Tag, al_nth(2, It)), Acc);
                                    false -> Acc
                                end
                            end
                        end
                    end
                end
            )
    end.

%% Map `(pname uniq base)` unique (`!T`) parameter entries through the entry environment to ownership entries at arena
%% depth 0 (the `__u:<param>` seeds).
xa_air_l_uniq_param_map(Kst, Env, Acc) ->
    case (Kst =:= nil orelse Kst =:= []) of
        true -> Acc;
        false ->
            Vh = xa_sb_get_val(al_nth(0, al_car(Kst)), Env),
            xa_air_l_uniq_param_map(
                al_cdr(Kst),
                Env,
                case (is_list(Vh) andalso (al_nth(1, al_car(Kst)) =:= uniq)) of
                    true -> xa_sb_put(xa_air_l_uniq_key(al_nth(0, al_car(Kst)), Vh), al_cons(al_nth(2, al_car(Kst)), 0), Acc);
                    false -> Acc
                end
            )
    end.

%% Explicit-stack walk behind xa-air-l-uniq-expr-base over `(expr . shadow)` items; `shadow` maps each name a walked
%% `let`/`let*`/`mv-let` binds to its `!T` kind ("" for a plain binder). Every value leaf must yield the one kind `acc`: a leaf
%% with no unique kind, or a second kind, fails the walk with nil, and a diverging leaf (`error`) adds no kind.
xa_air_l_uniq_walk(Stk, Acc, Env, St) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Step = xa_air_l_uniq_step(al_car(al_car(Stk)), al_cdr(al_car(Stk)), Env, St),
            case (Step =:= nil orelse Step =:= []) of
                true -> nil;
                false -> case (Step =:= 'div') of
                    true -> xa_air_l_uniq_walk(al_cdr(Stk), Acc, Env, St);
                    false -> case is_list(Step) of
                        true -> case ((Acc =:= nil orelse Acc =:= []) orelse (Acc =:= Step)) of
                            true -> xa_air_l_uniq_walk(al_cdr(Stk), Step, Env, St);
                            false -> nil
                        end;
                        false -> xa_air_l_uniq_walk(xa_append_fast(Step, al_cdr(Stk)), Acc, Env, St)
                    end
                end
            end
    end.

%% One xa-air-l-uniq-walk step: the unique container kind leaf `e` yields, `'div` for a form that never returns, the
%% `(expr . shadow)` items (join arms, an update target, a `__xa_uniq` initializer) that decide its kind, or nil.
xa_air_l_uniq_step(E, Sh, Env, St) ->
    case is_atom(E) of
        true -> xa_air_l_uniq_sym_sh(E, Sh, Env, St);
        false -> case (not ((is_list(E) andalso E =/= []) andalso
            is_atom(al_car(E)) andalso
            (not al_null(al_car(E))) andalso
            al_truthy(xa_air_proper_list_p(E)))) of
            true -> nil;
            false -> xa_air_l_uniq_form_step(al_str(al_car(E)), al_cdr(E), Sh, Env, St)
        end
    end.

%% Kind a symbol leaf owns: a walked `let` binder shadows the function scope (a `!T` binder owns its kind, a plain
%% binder none); any other name owns what xa-air-l-uniq-sym-base finds for it in the function scope.
xa_air_l_uniq_sym_sh(E, Sh, Env, St) ->
    Nm = case ((E =:= nil orelse E =:= []) orelse (E =:= true)) of
        true -> "";
        false -> al_str(E)
    end,
    case ((not (Nm =:= "")) andalso al_truthy(xa_sb_has_p(Nm, Sh))) of
        true ->
            K = xa_sb_get_val(Nm, Sh),
            case (K =:= "") of
                true -> nil;
                false -> K
            end;
        false -> xa_air_l_uniq_sym_base(E, Env, St)
    end.

%% Step for a call form `(hn . args)`: a join yields its value arms (a two-armed `if`, which falls through to a shared
%% nil, yields none), `__xa_uniq` its initializer (a contract `cc-borrow` read, or the nil-based marker of a typed match,
%% whose third slot is not `cc-borrow`, is entered or refused accordingly), `return-val` diverges, a local head yields no
%% kind and a module function head its `!T` return kind, else the builtin step.
xa_air_l_uniq_form_step(Hn, Args, Sh, Env, St) ->
    Argc = xa_list_len(Args),
    case (Hn =:= "if") of
        true -> case (Argc =:= 3) of
            true -> [al_cons(al_nth(1, Args), Sh), al_cons(al_nth(2, Args), Sh)];
            false -> nil
        end;
        false -> case (Hn =:= "cond") of
            true -> xa_air_l_uniq_cond_arms(Args, Sh, Env, St, nil);
            false -> case (Hn =:= "case") of
                true -> case (Argc >= 2) of
                    true -> xa_air_l_uniq_case_arms(al_cdr(Args), Sh, nil);
                    false -> nil
                end;
                false -> case (Hn =:= "progn") of
                    true -> case (Argc >= 1) of
                        true -> [al_cons(xa_air_l_uniq_last(Args), Sh)];
                        false -> nil
                    end;
                    false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                        true -> xa_air_l_uniq_let_arm(Args, Sh, St);
                        false -> case (Hn =:= "mv-let") of
                            true -> xa_air_l_uniq_mvlet_arm(Args, Sh);
                            false -> case (Hn =:= "__xa_uniq") of
                                true -> case ((Argc >= 2) andalso (not ((Argc >= 3) andalso (al_nth(2, Args) =:= 'cc-borrow')))) of
                                    true -> [al_cons(al_nth(1, Args), Sh)];
                                    false -> nil
                                end;
                                false -> case (Hn =:= "return-val") of
                                    true -> 'div';
                                    false -> case ((not al_truthy(xa_bi_alias_p(Hn))) andalso
                                        (al_truthy(xa_sb_has_p(Hn, Sh)) orelse al_truthy(xa_sb_has_p(Hn, Env)))) of
                                        true -> nil;
                                        false -> case ((not al_truthy(xa_bi_alias_p(Hn))) andalso al_truthy(xa_sb_has_p(Hn, xa_air_l_st_fnsigs(St)))) of
                                            true -> xa_air_l_uniq_call_base(Hn, St);
                                            false -> xa_air_l_uniq_bi_step(xa_bi_name(Hn), Args, Argc, Sh, Env, St)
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

%% Builtin step: a fresh container's kind, an ownership-preserving update's target arm, `'div` for `error` (also its
%% `__xa_b_error` alias, the `match` fallthrough), or nil.
xa_air_l_uniq_bi_step(Bn, Args, Argc, Sh, Env, St) ->
    Fp = xa_air_l_uniq_fresh_base(Bn, Argc),
    Ui = case (Fp =:= nil orelse Fp =:= []) of
        true -> xa_air_l_uniq_upd_idx(Bn, Argc);
        false -> -1
    end,
    case (not (Fp =:= nil orelse Fp =:= [])) of
        true -> Fp;
        false -> case (Ui >= 0) of
            true -> [al_cons(al_nth(Ui, Args), Sh)];
            false -> case ((Bn =:= "error") orelse (Bn =:= "__xa_contract_fail")) of
                true -> 'div';
                false -> case (al_truthy(xa_air_l_apply_vec_p(Bn, Args, Env, St)) andalso
                    (not al_truthy(xa_sb_has_p(al_str(al_car(Args)), Sh)))) of
                    true -> "vec";
                    false -> nil
                end
            end
        end
    end.

%% Value arms of a `cond` whose every clause has a body and whose last test is an unshadowed `t`, `else` or
%% `otherwise` (a catch-all for codegen and the uniqueness checker alike, so no fallthrough yields nil), else nil.
xa_air_l_uniq_cond_arms(Cls, Sh, Env, St, Acc) ->
    case (not ((is_list(Cls) andalso Cls =/= []) andalso
        al_pairp(al_car(Cls)) andalso
        al_truthy(xa_air_proper_list_p(al_car(Cls))) andalso
        al_pairp(al_cdr(al_car(Cls))))) of
        true -> nil;
        false -> case al_pairp(al_cdr(Cls)) of
            true -> xa_air_l_uniq_cond_arms(
                al_cdr(Cls),
                Sh,
                Env,
                St,
                al_cons(al_cons(xa_air_l_uniq_last(al_cdr(al_car(Cls))), Sh), Acc)
            );
            false -> case al_truthy(xa_air_l_uniq_catch_all_p(al_car(al_car(Cls)), Sh, Env, St)) of
                true -> al_cons(al_cons(xa_air_l_uniq_last(al_cdr(al_car(Cls))), Sh), Acc);
                false -> nil
            end
        end
    end.

%% True for a `cond` test codegen (xa-air-l-is-cond-default-p) and the uniqueness checker both take as unconditional,
%% with no walked `let` binder shadowing the keyword.
xa_air_l_uniq_catch_all_p(Tst, Sh, Env, St) ->
    case is_atom(Tst) of
        true ->
            case (not (Tst =:= nil orelse Tst =:= [])) of
                true ->
                    case al_truthy(xa_air_l_is_cond_default_p(Tst, Env, xa_air_l_st_fnsigs(St))) of
                        true ->
                            (not al_truthy(xa_sb_has_p(al_str(Tst), Sh)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Value arms of `case` clauses that all have a body, the last one a `t`/`else` default, else nil.
xa_air_l_uniq_case_arms(Cls, Sh, Acc) ->
    case (not ((is_list(Cls) andalso Cls =/= []) andalso
        al_pairp(al_car(Cls)) andalso
        al_truthy(xa_air_proper_list_p(al_car(Cls))) andalso
        al_pairp(al_cdr(al_car(Cls))))) of
        true -> nil;
        false -> case al_pairp(al_cdr(Cls)) of
            true -> xa_air_l_uniq_case_arms(
                al_cdr(Cls),
                Sh,
                al_cons(al_cons(xa_air_l_uniq_last(al_cdr(al_car(Cls))), Sh), Acc)
            );
            false -> case al_truthy(xa_air_l_is_case_default_p(al_car(al_car(Cls)))) of
                true -> al_cons(al_cons(xa_air_l_uniq_last(al_cdr(al_car(Cls))), Sh), Acc);
                false -> nil
            end
        end
    end.

%% Body value of a walked `let`/`let*` as one arm whose shadow adds the binders, else nil for a malformed form.
xa_air_l_uniq_let_arm(Args, Sh, St) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_truthy(xa_air_proper_list_p(al_car(Args)))) of
        true ->
            Sh2 = xa_air_l_uniq_let_shadow(al_car(Args), Sh, xa_air_l_st_setqnames(St)),
            case (Sh2 =:= bad) of
                true -> nil;
                false -> [al_cons(xa_air_l_uniq_last(al_cdr(Args)), Sh2)]
            end;
        false -> nil
    end.

%% Last body form of a walked `mv-let` as one arm whose shadow adds its binders as plain names (the uniqueness checker
%% binds them shared), else nil for a malformed form or an empty body.
xa_air_l_uniq_mvlet_arm(Args, Sh) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        al_truthy(xa_air_proper_list_p(al_car(Args)))) of
        true ->
            Sh2 = xa_air_l_uniq_plain_shadow(al_car(Args), Sh),
            case (Sh2 =:= bad) of
                true -> nil;
                false -> [al_cons(xa_air_l_uniq_last(al_cdr(al_cdr(Args))), Sh2)]
            end;
        false -> nil
    end.

%% Shadow map extended with symbol binders that own nothing (""), or `'bad` for a non-symbol binder.
xa_air_l_uniq_plain_shadow(Vars, Sh) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Sh;
        false -> case ((not is_atom(al_car(Vars))) orelse al_null(al_car(Vars))) of
            true -> bad;
            false -> xa_air_l_uniq_plain_shadow(al_cdr(Vars), xa_sb_put(al_str(al_car(Vars)), "", Sh))
        end
    end.

%% Shadow map extended with a binding list in order: a binder whose initializer is a `(__xa_uniq "kind" ...)` cast (a
%% `!T` binding the uniqueness checker verified) owns that kind; any other binder, or a name `__xa_setq` mutates, owns
%% none (""); `'bad` for a malformed binding.
xa_air_l_uniq_let_shadow(Bnds, Sh, Sq) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Sh;
        false ->
            B0 = xa_air_l_let_bind_name(al_car(Bnds)),
            case (B0 =:= nil orelse B0 =:= []) of
                true -> bad;
                false ->
                    xa_air_l_uniq_let_shadow(
                        al_cdr(Bnds),
                        xa_sb_put(
                            al_car(B0),
                            case al_truthy(xa_sb_has_p(al_car(B0), Sq)) of
                                true -> "";
                                false -> xa_air_l_uniq_init_kind(al_nth(1, B0))
                            end,
                            Sh
                        ),
                        Sq
                    )
            end
    end.

%% Kind a `!T` binder's `(__xa_uniq "kind" init ...)` initializer casts to, else "" (a contract's non-copying rebind of
%% a `cc-borrow` read owns nothing, see xa-cc-borrow-read-p).
xa_air_l_uniq_init_kind(Rhs) ->
    case ((is_list(Rhs) andalso Rhs =/= []) andalso
        is_atom(al_car(Rhs)) andalso
        (not al_null(al_car(Rhs))) andalso
        (al_str(al_car(Rhs)) =:= "__xa_uniq") andalso
        al_pairp(al_cdr(Rhs)) andalso
        al_pairp(al_cdr(al_cdr(Rhs))) andalso
        is_list(al_nth(1, Rhs)) andalso
        (not al_truthy(xa_cc_borrow_read_p(al_nth(2, Rhs))))) of
        true -> al_nth(1, Rhs);
        false -> ""
    end.

%% Last element of a non-empty proper list.
xa_air_l_uniq_last(Xs) ->
    case al_pairp(al_cdr(Xs)) of
        true -> xa_air_l_uniq_last(al_cdr(Xs));
        false -> al_car(Xs)
    end.

%% Lower constant-index `__xa_raw_{f64,i64}_ref`: check tag/subtag via `h.is`, refine to the exact raw-struct kind
%% after the subtag check, verify header size, load and box the raw field (with overflow-to-bignum for i64), or
%% fall back to `rt_b_vec_ref`.
xa_air_l_emit_raw_checked_ref(Sub, ObjV, Ci, St) ->
    Reqb = al_wrap((16 + al_wrap((Ci * 8)))),
    Off = al_wrap((11 + al_wrap((al_wrap((Ci - 1)) * 8)))),
    Kstr = case (Sub =:= 120) of
        true -> "raw-f64-struct";
        false -> "raw-i64-struct"
    end,
    Kr = xa_air_l_emit1("rsk", "b1", "h.is", [['imm-kind', Kstr], [var, ObjV]], St),
    Bl = xa_air_l_fresh_blk("rsl_", al_cdr(Kr)),
    Bf = xa_air_l_fresh_blk("rsf_", al_cdr(Bl)),
    Bs = xa_air_l_fresh_blk("rss_", al_cdr(Bf)),
    Bj = xa_air_l_fresh_blk("rsj_", al_cdr(Bs)),
    St1 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[var, al_car(Kr)], ['blk-ref', al_car(Bl), nil], ['blk-ref', al_car(Bs), nil]],
            nil,
            nil
        ),
        al_cdr(Bj)
    ),
    St2 = xa_air_l_open_blk(al_car(Bl), nil, nil, St1),
    Vrv = xa_air_l_emit1("rsr", "val", "h.refine", [[var, ObjV], ['imm-fact', ["kind", Kstr]]], St2),
    Rv = al_car(Vrv),
    Hdrr = xa_air_l_emit1(
        "rhdr",
        "i64",
        "l.load",
        [['imm-type', "i64"], [var, Rv], ['imm-i', -5]],
        al_cdr(Vrv)
    ),
    Szr = xa_air_l_emit1("rsz", "i64", "l.shr", [[var, al_car(Hdrr)], ['imm-i', 8]], al_cdr(Hdrr)),
    Szok = xa_air_l_emit1("rlen", "b1", "l.uge", [[var, al_car(Szr)], ['imm-i', Reqb]], al_cdr(Szr)),
    St3 = xa_air_l_close_blk(
        xa_air_mk_term(
            "br",
            [[var, al_car(Szok)], ['blk-ref', al_car(Bf), nil], ['blk-ref', al_car(Bs), nil]],
            nil,
            nil
        ),
        al_cdr(Szok)
    ),
    St4 = xa_air_l_open_blk(al_car(Bf), nil, nil, St3),
    St5 = case (Sub =:= 120) of
        true ->
            Fvr = xa_air_l_emit1("rfv", "f64", "l.load", [['imm-type', "f64"], [var, Rv], ['imm-i', Off]], St4),
            Bpr = xa_air_l_emit1("fbp", "ptr", "l.alloc", [['imm-i', 16], ['imm-i', 4312]], al_cdr(Fvr)),
            St4a = xa_air_l_emit_0(
                "l.store",
                [['imm-type', "f64"], [var, al_car(Bpr)], ['imm-i', 8], [var, al_car(Fvr)]],
                al_cdr(Bpr)
            ),
            Bxr = xa_air_l_emit1("fbx", "val", "l.tag", [[var, al_car(Bpr)], ['imm-i', 5]], St4a),
            xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', al_car(Bj), [[var, al_car(Bxr)]]]], nil, nil),
                al_cdr(Bxr)
            );
        false ->
            Rvr = xa_air_l_emit1("rrv", "i64", "l.load", [['imm-type', "i64"], [var, Rv], ['imm-i', Off]], St4),
            Iv = al_car(Rvr),
            Shr = xa_air_l_fresh_val("rsh_", al_cdr(Rvr)),
            Ovfr = xa_air_l_fresh_val("rov_", al_cdr(Shr)),
            St4a_1 = xa_air_l_emit_inst(
                xa_air_mk_inst(
                    [[al_car(Shr), "i64"], [al_car(Ovfr), "b1"]],
                    "l.mul.ovf",
                    [[var, Iv], ['imm-i', 8]],
                    nil,
                    nil,
                    nil
                ),
                al_cdr(Ovfr)
            ),
            Bo = xa_air_l_fresh_blk("rso_", St4a_1),
            Bv = xa_air_l_fresh_blk("rsv_", al_cdr(Bo)),
            St4b = xa_air_l_close_blk(
                xa_air_mk_term(
                    "br",
                    [[var, al_car(Ovfr)], ['blk-ref', al_car(Bv), nil], ['blk-ref', al_car(Bo), nil]],
                    nil,
                    nil
                ),
                al_cdr(Bv)
            ),
            St4c = xa_air_l_open_blk(al_car(Bo), nil, nil, St4b),
            Fwr = xa_air_l_emit1("rfx", "val", "l.fix.word", [[var, al_car(Shr)]], St4c),
            St4d = xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', al_car(Bj), [[var, al_car(Fwr)]]]], nil, nil),
                al_cdr(Fwr)
            ),
            St4e = xa_air_l_open_blk(al_car(Bv), nil, ["cold"], St4d),
            Bvr = xa_air_l_emit1("rbg", "val", "call.rt", [['imm-sym', "rt_i64_to_val"], [var, Iv]], St4e),
            xa_air_l_close_blk(
                xa_air_mk_term("jump", [['blk-ref', al_car(Bj), [[var, al_car(Bvr)]]]], nil, nil),
                al_cdr(Bvr)
            )
    end,
    St6 = xa_air_l_open_blk(al_car(Bs), nil, ["cold"], St5),
    Cir = xa_air_l_emit_int(Ci, St6),
    Svr = xa_air_l_emit1(
        "rsv",
        "val",
        "call.rt",
        [['imm-sym', "rt_b_vec_ref"], [var, ObjV], [var, al_car(Cir)]],
        al_cdr(Cir)
    ),
    St7 = xa_air_l_close_blk(
        xa_air_mk_term("jump", [['blk-ref', al_car(Bj), [[var, al_car(Svr)]]]], nil, nil),
        al_cdr(Svr)
    ),
    Resr = xa_air_l_fresh_val("rr_", St7),
    St8 = xa_air_l_open_blk(al_car(Bj), [[al_car(Resr), "val", nil]], nil, al_cdr(Resr)),
    al_cons(al_car(Resr), St8).

%% Return true when every byte of `s` from index `i` through `n - 1` is 7-bit ASCII (< 128).
xa_air_l_symcase_ascii_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case (al_at(S, I) >= 128) of
            true -> nil;
            false -> xa_air_l_symcase_ascii_p(S, al_wrap((I + 1)), N)
        end
    end.

%% Sample one discriminating byte from a symbol name (`>= 0` fixed offset, `-1` last, `-2` mid, `<= -100` clamped).
xa_air_l_symcase_byte_at(S, Sel) ->
    case (Sel >= 0) of
        true -> al_at(S, Sel);
        false -> case (Sel =:= -1) of
            true -> al_at(S, al_wrap((al_len(S) - 1)));
            false -> case (Sel =< -100) of
                true -> K = al_wrap((-100 - Sel)),
                Lst = al_wrap((al_len(S) - 1)),
                al_at(S, case (K < Lst) of
    true -> K;
    false -> Lst
end);
                false -> al_at(S, (al_len(S) bsr 1))
            end
        end
    end.

%% Pack symbol length and up to two sampled bytes into a compact hash pre-key.
xa_air_l_symcase_key(S, Sel1, Sel2) ->
    N = al_len(S),
    B1 = case (Sel1 =:= nil orelse Sel1 =:= []) of
        true -> 0;
        false -> xa_air_l_symcase_byte_at(S, Sel1)
    end,
    B2 = case (Sel2 =:= nil orelse Sel2 =:= []) of
        true -> 0;
        false -> xa_air_l_symcase_byte_at(S, Sel2)
    end,
    al_wrap((al_wrap((N bsl 16)) + al_wrap((al_wrap((B1 bsl 8)) + B2)))).

%% Combine symbol length and three sampled bytes via shifts and XOR when two bytes cannot disambiguate all keys.
xa_air_l_symcase_key3(S, Sel1, Sel2, Sel3) ->
    N = al_len(S),
    B1 = xa_air_l_symcase_byte_at(S, Sel1),
    B2 = xa_air_l_symcase_byte_at(S, Sel2),
    B3 = xa_air_l_symcase_byte_at(S, Sel3),
    (((al_wrap((N bsl 18)) bxor al_wrap((B1 bsl 11))) bxor al_wrap((B2 bsl 5))) bxor B3).

%% Build candidate byte-offset selectors `0..lim-1` plus `-1` (last byte) and `-2` (midpoint).
xa_air_l_symcase_cands_loop(Cur, Lim, Acc) ->
    case (Cur >= Lim) of
        true -> lists:reverse([-2 | al_cons(-1, Acc)]);
        false -> xa_air_l_symcase_cands_loop(al_wrap((Cur + 1)), Lim, al_cons(Cur, Acc))
    end.

%% Build clamped byte-offset selectors `-100 - k` for offsets `k` in `cur..lim-1` to distinguish mixed-length names.
xa_air_l_symcase_clamp_cands_loop(Cur, Lim, Acc) ->
    case (Cur >= Lim) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_symcase_clamp_cands_loop(al_wrap((Cur + 1)), Lim, al_cons(al_wrap((-100 - Cur)), Acc))
    end.

%% Take at most `n` leading elements of `xs` to bound the 3-byte selector triple search.
xa_air_l_symcase_take(Xs, N, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N =< 0)) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_symcase_take(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Test whether a 0-, 1-, or 2-byte selector tuple assigns a unique pre-key to every symbol entry.
xa_air_l_symcase_pair_keys(Syms, Sel1, Sel2, Seen, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Syms),
            K = xa_air_l_symcase_key(al_car(It), Sel1, Sel2),
            case al_truthy(xa_sb_has_p(K, Seen)) of
                true -> nil;
                false ->
                    xa_air_l_symcase_pair_keys(
                        al_cdr(Syms),
                        Sel1,
                        Sel2,
                        xa_sb_put(K, true, Seen),
                        al_cons(al_cons(K, It), Acc)
                    )
            end
    end.

%% Test whether a 3-byte selector triple assigns a unique pre-key to every symbol entry.
xa_air_l_symcase_pair_keys3(Syms, Sel1, Sel2, Sel3, Seen, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Syms),
            K = xa_air_l_symcase_key3(al_car(It), Sel1, Sel2, Sel3),
            case al_truthy(xa_sb_has_p(K, Seen)) of
                true -> nil;
                false ->
                    xa_air_l_symcase_pair_keys3(
                        al_cdr(Syms),
                        Sel1,
                        Sel2,
                        Sel3,
                        xa_sb_put(K, true, Seen),
                        al_cons(al_cons(K, It), Acc)
                    )
            end
    end.

%% Search pairs of byte-offset selectors for a collision-free symbol pre-key.
xa_air_l_symcase_find_sels2(Syms, C1, Rem2, Allc) ->
    case (C1 =:= nil orelse C1 =:= []) of
        true -> nil;
        false -> case (Rem2 =:= nil orelse Rem2 =:= []) of
            true -> Nx = al_cdr(C1),
            case ((Nx =:= nil orelse Nx =:= []) orelse al_null(al_cdr(Nx))) of
                true -> nil;
                false -> xa_air_l_symcase_find_sels2(Syms, Nx, al_cdr(Nx), Allc)
            end;
            false -> Res = xa_air_l_symcase_pair_keys(Syms, al_car(C1), al_car(Rem2), nil, nil),
            case (not (Res =:= nil orelse Res =:= [])) of
                true -> [al_car(C1), al_car(Rem2), Res];
                false -> xa_air_l_symcase_find_sels2(Syms, C1, al_cdr(Rem2), Allc)
            end
        end
    end.

%% Try single byte-offset selectors first before falling back to 2-byte selector pairs.
xa_air_l_symcase_find_sels1(Syms, Cands, Allc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true ->
            xa_air_l_symcase_find_sels2(
                Syms,
                Allc,
                case (is_list(Allc) andalso Allc =/= []) of
                    true -> al_cdr(Allc);
                    false -> nil
                end,
                Allc
            );
        false ->
            Res = xa_air_l_symcase_pair_keys(Syms, al_car(Cands), nil, nil, nil),
            case (not (Res =:= nil orelse Res =:= [])) of
                true -> [al_car(Cands), nil, Res];
                false -> xa_air_l_symcase_find_sels1(Syms, al_cdr(Cands), Allc)
            end
    end.

%% Search ordered selector triples from the candidate list for a collision-free 3-byte pre-key.
xa_air_l_symcase_find_sels3(Syms, C1, C2, C3) ->
    case (C1 =:= nil orelse C1 =:= []) of
        true -> nil;
        false -> case ((C2 =:= nil orelse C2 =:= []) orelse al_null(al_cdr(C2))) of
            true -> case al_null(al_cdr(C1)) of
                true -> nil;
                false ->
                    N2 = al_cdr(al_cdr(C1)),
                    xa_air_l_symcase_find_sels3(
                        Syms,
                        al_cdr(C1),
                        N2,
                        case (is_list(N2) andalso N2 =/= []) of
                            true -> al_cdr(N2);
                            false -> nil
                        end
                    )
            end;
            false -> case (C3 =:= nil orelse C3 =:= []) of
                true -> xa_air_l_symcase_find_sels3(Syms, C1, al_cdr(C2), al_cdr(al_cdr(C2)));
                false -> R = xa_air_l_symcase_pair_keys3(Syms, al_car(C1), al_car(C2), al_car(C3), nil, nil),
                case (not (R =:= nil orelse R =:= [])) of
                    true -> [al_car(C1), al_car(C2), al_car(C3), R];
                    false -> xa_air_l_symcase_find_sels3(Syms, C1, C2, al_cdr(C3))
                end
            end
        end
    end.

%% Find the simplest collision-free byte-selector tuple (0, 1, 2, or 3 bytes) distinguishing all case symbols.
xa_air_l_symcase_find_sels(Syms, Minlen, Maxlen) ->
    Res0 = xa_air_l_symcase_pair_keys(Syms, nil, nil, nil, nil),
    case (not (Res0 =:= nil orelse Res0 =:= [])) of
        true -> [nil, nil, nil, Res0];
        false ->
            Lim = case (Minlen < 16) of
                true -> Minlen;
                false -> 16
            end,
            Clim = case (Maxlen < 16) of
                true -> Maxlen;
                false -> 16
            end,
            Cands = xa_append_fast(
                xa_air_l_symcase_cands_loop(0, Lim, nil),
                xa_air_l_symcase_clamp_cands_loop(Lim, Clim, nil)
            ),
            R12 = xa_air_l_symcase_find_sels1(Syms, Cands, Cands),
            case (not (R12 =:= nil orelse R12 =:= [])) of
                true -> [al_car(R12), al_nth(1, R12), nil, al_nth(2, R12)];
                false ->
                    R3 = xa_air_l_symcase_pair_keys3(Syms, 0, -2, -1, nil, nil),
                    case (not (R3 =:= nil orelse R3 =:= [])) of
                        true -> [0, -2, -1, R3];
                        false ->
                            Tc = xa_air_l_symcase_take(Cands, 12, nil),
                            xa_air_l_symcase_find_sels3(
                                Syms,
                                Tc,
                                case (is_list(Tc) andalso Tc =/= []) of
                                    true -> al_cdr(Tc);
                                    false -> nil
                                end,
                                case ((is_list(Tc) andalso Tc =/= []) andalso al_pairp(al_cdr(Tc))) of
                                    true -> al_cdr(al_cdr(Tc));
                                    false -> nil
                                end
                            )
                    end
            end
    end.

%% Round a symbol count up to the next power of two (minimum `p`) for perfect-hash table sizing.
xa_air_l_symcase_next_pow2(N, P) ->
    case (P >= N) of
        true -> P;
        false -> xa_air_l_symcase_next_pow2(N, al_wrap((P * 2)))
    end.

%% Test whether `((key * mult) >> sh) & mask` maps every symbol pre-key to a distinct table slot.
xa_air_l_symcase_try_slots(Klist, Mask, Mult, Sh, Smap) ->
    case (Klist =:= nil orelse Klist =:= []) of
        true -> Smap;
        false ->
            It = al_car(Klist),
            Key = al_car(It),
            Slot = ((al_wrap((Key * Mult)) bsr (Sh band 63)) band Mask),
            case al_truthy(xa_sb_has_p(Slot, Smap)) of
                true -> nil;
                false -> xa_air_l_symcase_try_slots(al_cdr(Klist), Mask, Mult, Sh, xa_sb_put(Slot, al_cdr(It), Smap))
            end
    end.

%% Search candidate right-shift amounts for a collision-free multiplicative perfect hash.
xa_air_l_symcase_try_shifts(Klist, Mask, Mult, Shifts) ->
    case (Shifts =:= nil orelse Shifts =:= []) of
        true -> nil;
        false ->
            Sh = al_car(Shifts),
            Hit = xa_air_l_symcase_try_slots(Klist, Mask, Mult, Sh, nil),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> al_cons(Sh, Hit);
                false -> xa_air_l_symcase_try_shifts(Klist, Mask, Mult, al_cdr(Shifts))
            end
    end.

%% Search candidate hash multipliers for a collision-free slot mapping.
xa_air_l_symcase_try_mults(Klist, Mask, Mults, Shifts) ->
    case (Mults =:= nil orelse Mults =:= []) of
        true -> nil;
        false ->
            Mult = al_car(Mults),
            Hit = xa_air_l_symcase_try_shifts(Klist, Mask, Mult, Shifts),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> al_cons(Mult, Hit);
                false -> xa_air_l_symcase_try_mults(Klist, Mask, al_cdr(Mults), Shifts)
            end
    end.

%% Search candidate power-of-two table sizes (up to 256) for a minimal collision-free perfect hash.
xa_air_l_symcase_try_ms(Klist, Ms, Mults, Shifts) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false ->
            M = al_car(Ms),
            Hit = xa_air_l_symcase_try_mults(Klist, al_wrap((M - 1)), Mults, Shifts),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> [M, al_car(Hit), al_car(al_cdr(Hit)), al_cdr(al_cdr(Hit))];
                false -> xa_air_l_symcase_try_ms(Klist, al_cdr(Ms), Mults, Shifts)
            end
    end.

%% Solve an O(1) multiplicative perfect hash `(sel1 sel2 msz mult sh smap sel3)` for a symbol `case`, or nil.
xa_air_l_symcase_solve(Syms, Cnt, Minlen, Maxlen) ->
    Sels = xa_air_l_symcase_find_sels(Syms, Minlen, Maxlen),
    case (Sels =:= nil orelse Sels =:= []) of
        true -> nil;
        false ->
            Sel1 = al_car(Sels),
            Sel2 = al_nth(1, Sels),
            Sel3 = al_nth(2, Sels),
            Klist = al_nth(3, Sels),
            M0 = xa_air_l_symcase_next_pow2(Cnt, 4),
            M1 = case (al_wrap((M0 * 2)) < 256) of
                true -> al_wrap((M0 * 2));
                false -> 256
            end,
            M2 = case (al_wrap((M0 * 4)) < 256) of
                true -> al_wrap((M0 * 4));
                false -> 256
            end,
            Ms = case (M0 > 256) of
                true -> nil;
                false -> case (M0 =:= 256) of
                    true -> [256];
                    false -> case (M1 =:= M2) of
                        true -> [M0, M1];
                        false -> [M0, M1, M2]
                    end
                end
            end,
            S1 = [16, 8, 0, 12, 4, 20, 24, 28, 22, 18, 14, 10, 6, 2, 26, 30, 32, 34, 36],
            H1 = xa_air_l_symcase_try_ms(Klist, Ms, [1], [0, 8, 16, 1, 2, 4, 12, 20]),
            Sol = case (not (H1 =:= nil orelse H1 =:= [])) of
                true -> H1;
                false ->
                    xa_air_l_symcase_try_ms(
                        Klist,
                        Ms,
                        [
                            1103515245,
                            1664525,
                            2147483629,
                            1597334677,
                            2050157723,
                            1839767929,
                            134775813,
                            2000000033,
                            1013904223,
                            48271
                        ],
                        S1
                    )
            end,
            case (Sol =:= nil orelse Sol =:= []) of
                true -> nil;
                false -> [Sel1, Sel2, al_car(Sol), al_nth(1, Sol), al_nth(2, Sol), al_nth(3, Sol), Sel3]
            end
    end.

%% Bucket canonical symbol names by first byte and length. Reject skewed tables rather than growing a linear search.
xa_air_l_symcase_prefix_slots(Syms, Mask, Slots) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Slots;
        false ->
            It = al_car(Syms),
            S = al_car(It),
            K = (al_wrap((al_at(S, 0) + al_wrap((al_len(S) bsl 2)))) band Mask),
            Bucket = xa_sb_get_val(K, Slots),
            case ((is_list(Bucket) andalso Bucket =/= []) andalso
                al_pairp(al_cdr(Bucket)) andalso
                al_pairp(al_cdr(al_cdr(Bucket)))) of
                true -> nil;
                false -> xa_air_l_symcase_prefix_slots(al_cdr(Syms), Mask, xa_sb_put(K, al_cons(al_cdr(It), Bucket), Slots))
            end
    end.

%% Prefer a cheap bounded prefix dispatch on medium-sized, well-distributed cases; keep the PHF for skewed names.
xa_air_l_symcase_prefix(Syms, Cnt) ->
    case ((Cnt >= 12) andalso (Cnt =< 64)) of
        true ->
            N = xa_air_l_symcase_next_pow2(al_wrap((Cnt * 2)), 32),
            Slots = xa_air_l_symcase_prefix_slots(Syms, al_wrap((N - 1)), #{}),
            case (Slots =:= nil orelse Slots =:= []) of
                true -> nil;
                false -> [prefix, N, Slots]
            end;
        false -> nil
    end.

%% Classify and deduplicate one `case` clause's keys (nil, t, PHF/non-PHF symbol, fixnum, other), keeping first match.
xa_air_l_case_scan_keys(Keys, ArmIdx, Pst, KeptP) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> al_cons(KeptP, Pst);
        false ->
            K = al_car(Keys),
            Rem = al_cdr(Keys),
            SeenSym = al_nth(0, Pst),
            SeenFx = al_nth(1, Pst),
            SeenNil = al_nth(2, Pst),
            TArm = al_nth(3, Pst),
            Pi = al_nth(4, Pst),
            Nonphf = al_nth(5, Pst),
            Fi = al_nth(6, Pst),
            AllRev = al_nth(7, Pst),
            case (K =:= nil orelse K =:= []) of
                true -> case al_truthy(SeenNil) of
                    true -> xa_air_l_case_scan_keys(Rem, ArmIdx, Pst, KeptP);
                    false ->
                        xa_air_l_case_scan_keys(
                            Rem,
                            ArmIdx,
                            [SeenSym, SeenFx, true, TArm, Pi, Nonphf, Fi, al_cons([nil, nil, ArmIdx], AllRev)],
                            true
                        )
                end;
                false -> case ((K =:= true) orelse (is_atom(K) andalso (string:lowercase(al_str(K)) =:= "t"))) of
                    true -> case (not (TArm =:= nil orelse TArm =:= [])) of
                        true -> xa_air_l_case_scan_keys(Rem, ArmIdx, Pst, KeptP);
                        false ->
                            xa_air_l_case_scan_keys(
                                Rem,
                                ArmIdx,
                                [SeenSym, SeenFx, SeenNil, ArmIdx, Pi, Nonphf, Fi, al_cons([true, true, ArmIdx], AllRev)],
                                true
                            )
                    end;
                    false -> case is_atom(K) of
                        true -> Orig = al_str(K),
                        Low = string:lowercase(Orig),
                        case al_truthy(xa_sb_has_p(Low, SeenSym)) of
                            true -> xa_air_l_case_scan_keys(Rem, ArmIdx, Pst, KeptP);
                            false ->
                                Nsym = xa_sb_put(Low, true, SeenSym),
                                Slen = al_len(Low),
                                case ((Slen >= 1) andalso (Slen < 256) andalso al_truthy(xa_air_l_symcase_ascii_p(Low, 0, Slen))) of
                                    true ->
                                        Pc = al_nth(1, Pi),
                                        Nmin = case (Pc =:= 0) of
                                            true -> Slen;
                                            false -> case (Slen < al_nth(2, Pi)) of
                                                true -> Slen;
                                                false -> al_nth(2, Pi)
                                            end
                                        end,
                                        Nmax = case (Pc =:= 0) of
                                            true -> Slen;
                                            false -> case (Slen > al_nth(3, Pi)) of
                                                true -> Slen;
                                                false -> al_nth(3, Pi)
                                            end
                                        end,
                                        Npi = [al_cons([Low, Orig, ArmIdx], al_nth(0, Pi)), al_wrap((Pc + 1)), Nmin, Nmax],
                                        xa_air_l_case_scan_keys(
                                            Rem,
                                            ArmIdx,
                                            [Nsym, SeenFx, SeenNil, TArm, Npi, Nonphf, Fi, al_cons(['phf-sym', Orig, ArmIdx], AllRev)],
                                            true
                                        );
                                    false ->
                                        xa_air_l_case_scan_keys(
                                            Rem,
                                            ArmIdx,
                                            [
                                                Nsym,
                                                SeenFx,
                                                SeenNil,
                                                TArm,
                                                Pi,
                                                al_cons([Orig, ArmIdx], Nonphf),
                                                Fi,
                                                al_cons(['nonphf-sym', Orig, ArmIdx], AllRev)
                                            ],
                                            true
                                        )
                                end
                        end;
                        false -> case (is_number(K) andalso (not is_float(K)) andalso al_truthy(xa_air_l_fixnum_fits(K))) of
                            true -> case al_truthy(xa_sb_has_p(K, SeenFx)) of
                                true -> xa_air_l_case_scan_keys(Rem, ArmIdx, Pst, KeptP);
                                false ->
                                    Nfx = xa_sb_put(K, true, SeenFx),
                                    Fc = al_nth(1, Fi),
                                    Nmin_1 = case (Fc =:= 0) of
                                        true -> K;
                                        false -> case (K < al_nth(2, Fi)) of
                                            true -> K;
                                            false -> al_nth(2, Fi)
                                        end
                                    end,
                                    Nmax_1 = case (Fc =:= 0) of
                                        true -> K;
                                        false -> case (K > al_nth(3, Fi)) of
                                            true -> K;
                                            false -> al_nth(3, Fi)
                                        end
                                    end,
                                    Nfi = [al_cons(al_cons(K, ArmIdx), al_nth(0, Fi)), al_wrap((Fc + 1)), Nmin_1, Nmax_1],
                                    xa_air_l_case_scan_keys(
                                        Rem,
                                        ArmIdx,
                                        [SeenSym, Nfx, SeenNil, TArm, Pi, Nonphf, Nfi, al_cons([fix, K, ArmIdx], AllRev)],
                                        true
                                    )
                            end;
                            false -> xa_air_l_case_scan_keys(
                                Rem,
                                ArmIdx,
                                [SeenSym, SeenFx, SeenNil, TArm, Pi, Nonphf, Fi, al_cons([other, K, ArmIdx], AllRev)],
                                true
                            )
                        end
                    end
                end
            end
    end.

%% Scan `case` clauses up to the first default clause; return `(pst arms def-body)` or nil on malformed syntax.
xa_air_l_case_scan_clauses(Cls, Pst, ArmsRev, NextArm) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [Pst, lists:reverse(ArmsRev), nil];
        false ->
            Cl = al_car(Cls),
            Rem = al_cdr(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_air_proper_list_p(Cl)))) of
                true -> nil;
                false ->
                    Hd = al_car(Cl),
                    Body = al_cdr(Cl),
                    case al_truthy(xa_air_l_is_case_default_p(Hd)) of
                        true -> [Pst, lists:reverse(ArmsRev), Body];
                        false -> case ((is_list(Hd) andalso Hd =/= []) andalso (not al_truthy(xa_air_proper_list_p(Hd)))) of
                            true -> nil;
                            false -> Keys = case (Hd =:= nil orelse Hd =:= []) of
                                true -> nil;
                                false -> case (is_list(Hd) andalso Hd =/= []) of
                                    true -> Hd;
                                    false -> [Hd]
                                end
                            end,
                            case (Keys =:= nil orelse Keys =:= []) of
                                true -> xa_air_l_case_scan_clauses(Rem, Pst, ArmsRev, NextArm);
                                false ->
                                    Kr = xa_air_l_case_scan_keys(Keys, NextArm, Pst, nil),
                                    case al_truthy(al_car(Kr)) of
                                        true ->
                                            xa_air_l_case_scan_clauses(
                                                Rem,
                                                al_cdr(Kr),
                                                al_cons(al_cons(NextArm, Body), ArmsRev),
                                                al_wrap((NextArm + 1))
                                            );
                                        false -> xa_air_l_case_scan_clauses(Rem, al_cdr(Kr), ArmsRev, NextArm)
                                    end
                            end
                        end
                    end
            end
    end.

%% Keep only keys that can still match in the fallback chain after tag-partitioned symbol PHF and/or fixnum dispatch.
xa_air_l_case_filter_rem(Items, UseSym, UseFx, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            Kd = al_nth(0, It),
            Rem = al_cdr(Items),
            case ((Kd =:= 'phf-sym') orelse (Kd =:= 'nonphf-sym')) of
                true -> case al_truthy(UseSym) of
                    true -> xa_air_l_case_filter_rem(Rem, UseSym, UseFx, Acc);
                    false -> xa_air_l_case_filter_rem(Rem, UseSym, UseFx, al_cons([sym, al_nth(1, It), al_nth(2, It)], Acc))
                end;
                false -> case (Kd =:= true) of
                    true -> case al_truthy(UseSym) of
                        true -> xa_air_l_case_filter_rem(Rem, UseSym, UseFx, Acc);
                        false -> xa_air_l_case_filter_rem(Rem, UseSym, UseFx, al_cons(It, Acc))
                    end;
                    false -> case (Kd =:= fix) of
                        true -> case al_truthy(UseFx) of
                            true -> xa_air_l_case_filter_rem(Rem, UseSym, UseFx, Acc);
                            false -> xa_air_l_case_filter_rem(Rem, UseSym, UseFx, al_cons(It, Acc))
                        end;
                        false -> xa_air_l_case_filter_rem(Rem, UseSym, UseFx, al_cons(It, Acc))
                    end
                end
            end
    end.

%% Plan fast-path `case` lowering (symbol PHF and/or fixnum switch/BST plus remaining chain), or nil to use the linear chain.
xa_air_l_case_plan(Cls) ->
    InitPst = [#{}, #{}, nil, nil, [nil, 0, 0, 0], nil, [nil, 0, 0, 0], nil],
    Sc = xa_air_l_case_scan_clauses(Cls, InitPst, nil, 0),
    case (Sc =:= nil orelse Sc =:= []) of
        true -> nil;
        false ->
            Pst = al_nth(0, Sc),
            Arms = al_nth(1, Sc),
            DefBody = al_nth(2, Sc),
            TArm = al_nth(3, Pst),
            Pi = al_nth(4, Pst),
            PhfSyms = lists:reverse(al_nth(0, Pi)),
            PhfCnt = al_nth(1, Pi),
            PhfMin = al_nth(2, Pi),
            PhfMax = al_nth(3, Pi),
            Nonphf = lists:reverse(al_nth(5, Pst)),
            Fi = al_nth(6, Pst),
            FxItems = lists:reverse(al_nth(0, Fi)),
            FxCnt = al_nth(1, Fi),
            FxMin = al_nth(2, Fi),
            FxMax = al_nth(3, Fi),
            AllItems = lists:reverse(al_nth(7, Pst)),
            Prefix = xa_air_l_symcase_prefix(PhfSyms, PhfCnt),
            Sol = case al_truthy(Prefix) of
                true -> Prefix;
                false -> case ((PhfCnt >= 4) andalso (PhfCnt =< 256)) of
                    true -> xa_air_l_symcase_solve(PhfSyms, PhfCnt, PhfMin, PhfMax);
                    false -> nil
                end
            end,
            UseSym = (not (Sol =:= nil orelse Sol =:= [])),
            UseFx = (FxCnt >= 4),
            case ((not al_truthy(UseSym)) andalso (not al_truthy(UseFx))) of
                true -> nil;
                false ->
                    SymSpec = case al_truthy(UseSym) of
                        true -> [Sol, PhfMin, PhfMax, TArm, Nonphf];
                        false -> nil
                    end,
                    FxSpec = case al_truthy(UseFx) of
                        true -> [FxItems, FxCnt, FxMin, FxMax];
                        false -> nil
                    end,
                    RemItems = xa_air_l_case_filter_rem(AllItems, UseSym, UseFx, nil),
                    [Arms, DefBody, SymSpec, FxSpec, RemItems]
            end
    end.

%% Allocate one shared arm block per reachable `case` clause and return `(arm-blk-map arm-blks st)`.
xa_air_l_case_alloc_arms(Arms, AbMap, AbAcc, St) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> [AbMap, lists:reverse(AbAcc), St];
        false ->
            A = al_car(Arms),
            Br = xa_air_l_fresh_blk("csa_", St),
            Ab = al_car(Br),
            xa_air_l_case_alloc_arms(
                al_cdr(Arms),
                xa_sb_put(al_car(A), Ab, AbMap),
                al_cons(al_cons(Ab, al_cdr(A)), AbAcc),
                al_cdr(Br)
            )
    end.

%% Emit AIR-L instructions loading and zero-extending one discriminating byte from symbol name `nm` (length `ln`).
xa_air_l_symcase_emit_byte(Nm, Ln, Lm1Opt, Sel, St) ->
    case (Sel >= 0) of
        true -> Rb = xa_air_l_emit1(
            "csb",
            "i8",
            "l.load",
            [['imm-type', "i8"], [var, Nm], ['imm-i', al_wrap((14 + Sel))]],
            St
        ),
        xa_air_l_emit1("csbz", "i64", "l.zext", [['imm-type', "i64"], [var, al_car(Rb)]], al_cdr(Rb));
        false -> case (Sel =:= -1) of
            true -> Ri = case (Lm1Opt =:= nil orelse Lm1Opt =:= []) of
                true -> xa_air_l_emit1("csi", "i64", "l.sub", [[var, Ln], ['imm-i', 1]], St);
                false -> al_cons(Lm1Opt, St)
            end,
            Rb_1 = xa_air_l_emit1(
                "csb",
                "i8",
                "l.loadx",
                [['imm-type', "i8"], [var, Nm], [var, al_car(Ri)], ['imm-i', 1], ['imm-i', 14]],
                al_cdr(Ri)
            ),
            xa_air_l_emit1("csbz", "i64", "l.zext", [['imm-type', "i64"], [var, al_car(Rb_1)]], al_cdr(Rb_1));
            false -> case (Sel =< -100) of
                true -> K = al_wrap((-100 - Sel)),
                Rl = case (Lm1Opt =:= nil orelse Lm1Opt =:= []) of
                    true -> xa_air_l_emit1("csl", "i64", "l.sub", [[var, Ln], ['imm-i', 1]], St);
                    false -> al_cons(Lm1Opt, St)
                end,
                Rc = xa_air_l_emit1("csc", "b1", "l.ult", [[var, al_car(Rl)], ['imm-i', K]], al_cdr(Rl)),
                Ri_1 = xa_air_l_emit1(
                    "csi",
                    "i64",
                    "l.select",
                    [[var, al_car(Rc)], [var, al_car(Rl)], ['imm-i', K]],
                    al_cdr(Rc)
                ),
                Rb_2 = xa_air_l_emit1(
                    "csb",
                    "i8",
                    "l.loadx",
                    [['imm-type', "i8"], [var, Nm], [var, al_car(Ri_1)], ['imm-i', 1], ['imm-i', 14]],
                    al_cdr(Ri_1)
                ),
                xa_air_l_emit1("csbz", "i64", "l.zext", [['imm-type', "i64"], [var, al_car(Rb_2)]], al_cdr(Rb_2));
                false -> Ri_2 = xa_air_l_emit1("csi", "i64", "l.shr", [[var, Ln], ['imm-i', 1]], St),
                Rb_3 = xa_air_l_emit1(
                    "csb",
                    "i8",
                    "l.loadx",
                    [['imm-type', "i8"], [var, Nm], [var, al_car(Ri_2)], ['imm-i', 1], ['imm-i', 14]],
                    al_cdr(Ri_2)
                ),
                xa_air_l_emit1("csbz", "i64", "l.zext", [['imm-type', "i64"], [var, al_car(Rb_3)]], al_cdr(Rb_3))
            end
        end
    end.

%% Emit AIR-L instructions computing the packed length+bytes hash pre-key matching `xa-air-l-symcase-key`/`key3`.
xa_air_l_symcase_emit_key(Nm, Ln, Lm1Opt, Sel1, Sel2, Sel3, St) ->
    case (not (Sel3 =:= nil orelse Sel3 =:= [])) of
        true ->
            K0 = xa_air_l_emit1("csk", "i64", "l.shl", [[var, Ln], ['imm-i', 18]], St),
            B1 = xa_air_l_symcase_emit_byte(Nm, Ln, Lm1Opt, Sel1, al_cdr(K0)),
            S1 = xa_air_l_emit1("css", "i64", "l.shl", [[var, al_car(B1)], ['imm-i', 11]], al_cdr(B1)),
            K1 = xa_air_l_emit1("csk", "i64", "l.xor", [[var, al_car(K0)], [var, al_car(S1)]], al_cdr(S1)),
            B2 = xa_air_l_symcase_emit_byte(Nm, Ln, Lm1Opt, Sel2, al_cdr(K1)),
            S2 = xa_air_l_emit1("css", "i64", "l.shl", [[var, al_car(B2)], ['imm-i', 5]], al_cdr(B2)),
            K2 = xa_air_l_emit1("csk", "i64", "l.xor", [[var, al_car(K1)], [var, al_car(S2)]], al_cdr(S2)),
            B3 = xa_air_l_symcase_emit_byte(Nm, Ln, Lm1Opt, Sel3, al_cdr(K2)),
            xa_air_l_emit1("csk", "i64", "l.xor", [[var, al_car(K2)], [var, al_car(B3)]], al_cdr(B3));
        false ->
            K0_1 = xa_air_l_emit1("csk", "i64", "l.shl", [[var, Ln], ['imm-i', 16]], St),
            K1_1 = case (Sel1 =:= nil orelse Sel1 =:= []) of
                true -> K0_1;
                false ->
                    B1_1 = xa_air_l_symcase_emit_byte(Nm, Ln, Lm1Opt, Sel1, al_cdr(K0_1)),
                    S1_1 = xa_air_l_emit1("css", "i64", "l.shl", [[var, al_car(B1_1)], ['imm-i', 8]], al_cdr(B1_1)),
                    xa_air_l_emit1("csk", "i64", "l.or", [[var, al_car(K0_1)], [var, al_car(S1_1)]], al_cdr(S1_1))
            end,
            case (Sel2 =:= nil orelse Sel2 =:= []) of
                true -> K1_1;
                false ->
                    B2_1 = xa_air_l_symcase_emit_byte(Nm, Ln, Lm1Opt, Sel2, al_cdr(K1_1)),
                    xa_air_l_emit1("csk", "i64", "l.or", [[var, al_car(K1_1)], [var, al_car(B2_1)]], al_cdr(B2_1))
            end
    end.

%% Build dense `sw-arm` entries for all `0..lim-1` PHF slots, allocating a verification block for each occupied slot.
xa_air_l_symcase_build_slots(Idx, Lim, Smap, AbMap, MissB, Margs, SwAcc, SbAcc, St) ->
    case (Idx >= Lim) of
        true -> [lists:reverse(SwAcc), lists:reverse(SbAcc), St];
        false ->
            Hit = xa_sb_get_val(Idx, Smap),
            case (Hit =:= nil orelse Hit =:= []) of
                true ->
                    xa_air_l_symcase_build_slots(
                        al_wrap((Idx + 1)),
                        Lim,
                        Smap,
                        AbMap,
                        MissB,
                        Margs,
                        al_cons(['sw-arm', Idx, ['blk-ref', MissB, Margs]], SwAcc),
                        SbAcc,
                        St
                    );
                false ->
                    Br = xa_air_l_fresh_blk("css_", St),
                    Sb = al_car(Br),
                    Ab = xa_sb_get_val(al_nth(2, Hit), AbMap),
                    xa_air_l_symcase_build_slots(
                        al_wrap((Idx + 1)),
                        Lim,
                        Smap,
                        AbMap,
                        MissB,
                        Margs,
                        al_cons(['sw-arm', Idx, ['blk-ref', Sb, Margs]], SwAcc),
                        al_cons([Sb, al_nth(1, Hit), Ab], SbAcc),
                        al_cdr(Br)
                    )
            end
    end.

%% Emit exact `h.eq` symbol verification blocks for every occupied PHF slot.
xa_air_l_symcase_emit_slot_blks(Sblks, Subj, MissB, St) ->
    case (Sblks =:= nil orelse Sblks =:= []) of
        true -> St;
        false ->
            It = al_car(Sblks),
            Sb = al_nth(0, It),
            Orig = al_nth(1, It),
            Ab = al_nth(2, It),
            St1 = xa_air_l_open_blk_mut(Sb, nil, nil, St),
            Sr = xa_air_l_emit_sym(Orig, St1),
            Er = xa_air_l_emit1("cse", "b1", "h.eq", [[var, Subj], [var, al_car(Sr)]], al_cdr(Sr)),
            St2 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Er), Ab, MissB, al_cdr(Er)), al_cdr(Er)),
            xa_air_l_symcase_emit_slot_blks(al_cdr(Sblks), Subj, MissB, St2)
    end.

%% Emit the linear `h.eq` tail chain for excluded non-PHF symbol keys (empty, >= 256 bytes, or non-ASCII).
xa_air_l_symcase_emit_nonphf(Items, Subj, AbMap, DefB, St) ->
    It = al_car(Items),
    Rem = al_cdr(Items),
    Ab = xa_sb_get_val(al_nth(1, It), AbMap),
    Sr = xa_air_l_emit_sym(al_nth(0, It), St),
    Er = xa_air_l_emit1("csne", "b1", "h.eq", [[var, Subj], [var, al_car(Sr)]], al_cdr(Sr)),
    case (Rem =:= nil orelse Rem =:= []) of
        true -> xa_air_l_close_blk(xa_air_l_br_term(al_car(Er), Ab, DefB, al_cdr(Er)), al_cdr(Er));
        false ->
            Br = xa_air_l_fresh_blk("csnt_", al_cdr(Er)),
            Nb = al_car(Br),
            _Th1 = Br,
            _Th2 = al_cdr(_Th1),
            _Th3 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Er), Ab, Nb, al_cdr(Br)), _Th2),
            _Th4 = xa_air_l_open_blk_mut(Nb, nil, nil, _Th3),
            xa_air_l_symcase_emit_nonphf(Rem, Subj, AbMap, DefB, _Th4)
    end.

%% Build a dense switch with one exact-match chain per nonempty bucket; misses keep the non-PHF fallback.
xa_air_l_symcase_prefix_arms(Idx, N, Slots, MissB, Margs, Arms, Checks, St) ->
    case (Idx >= N) of
        true -> [lists:reverse(Arms), Checks, St];
        false ->
            Bucket = xa_sb_get_val(Idx, Slots),
            B = case (Bucket =:= nil orelse Bucket =:= []) of
                true -> al_cons(MissB, St);
                false -> xa_air_l_fresh_blk("csp_", St)
            end,
            xa_air_l_symcase_prefix_arms(
                al_wrap((Idx + 1)),
                N,
                Slots,
                MissB,
                Margs,
                al_cons(['sw-arm', Idx, ['blk-ref', al_car(B), Margs]], Arms),
                case (Bucket =:= nil orelse Bucket =:= []) of
                    true -> Checks;
                    false -> al_cons(al_cons(al_car(B), Bucket), Checks)
                end,
                al_cdr(B)
            )
    end.

%% Compare the interned symbol, not just the hash, so an unlisted name can never select a case body.
xa_air_l_symcase_prefix_checks(Checks, Subj, AbMap, MissB, St) ->
    case (Checks =:= nil orelse Checks =:= []) of
        true -> St;
        false ->
            Entry = al_car(Checks),
            _Th1 = St,
            _Th2 = xa_air_l_open_blk_mut(al_car(Entry), nil, nil, _Th1),
            _Th3 = xa_air_l_symcase_emit_nonphf(lists:reverse(al_cdr(Entry)), Subj, AbMap, MissB, _Th2),
            xa_air_l_symcase_prefix_checks(al_cdr(Checks), Subj, AbMap, MissB, _Th3)
    end.

%% Dispatch on a canonical name's first byte and length. Even an empty name has a NUL byte at offset zero.
xa_air_l_symcase_emit_prefix(Nm, Ln, Subj, Sol, AbMap, MissB, St) ->
    N = al_nth(1, Sol),
    Br = xa_air_l_symcase_emit_byte(Nm, Ln, nil, 0, St),
    Lr = xa_air_l_emit1("cspl", "i64", "l.shl", [[var, Ln], ['imm-i', 2]], al_cdr(Br)),
    Kr = xa_air_l_emit1("cspk", "i64", "l.add", [[var, al_car(Br)], [var, al_car(Lr)]], al_cdr(Lr)),
    Sr = xa_air_l_emit1("csps", "i64", "l.and", [[var, al_car(Kr)], ['imm-i', al_wrap((N - 1))]], al_cdr(Kr)),
    Margs = xa_air_l_mut_blk_args(al_cdr(Sr)),
    Ar = xa_air_l_symcase_prefix_arms(0, N, al_nth(2, Sol), MissB, Margs, nil, nil, al_cdr(Sr)),
    Sw = xa_air_mk_term(
        "switch",
        al_cons([var, al_car(Sr)], xa_append_fast(al_nth(0, Ar), [['blk-ref', MissB, Margs]])),
        nil,
        nil
    ),
    St1 = xa_air_l_close_blk(Sw, al_nth(2, Ar)),
    xa_air_l_symcase_prefix_checks(al_nth(1, Ar), Subj, AbMap, MissB, St1).

%% Emit the O(1) symbol dispatch subgraph and check its candidate names by identity.
xa_air_l_symcase_emit(SymB, Subj, SymSpec, AbMap, DefB, St) ->
    Sol = al_nth(0, SymSpec),
    TArm = al_nth(3, SymSpec),
    Nonphf = al_nth(4, SymSpec),
    Mr = case (Nonphf =:= nil orelse Nonphf =:= []) of
        true -> al_cons(DefB, St);
        false -> xa_air_l_fresh_blk("csnp_", St)
    end,
    MissB = al_car(Mr),
    St0 = xa_air_l_open_blk_mut(SymB, nil, nil, al_cdr(Mr)),
    St1 = case (TArm =:= nil orelse TArm =:= []) of
        true -> St0;
        false ->
            Tab = xa_sb_get_val(TArm, AbMap),
            Tv = xa_air_l_emit_t(St0),
            Te = xa_air_l_emit1("cst", "b1", "h.eq", [[var, Subj], [var, al_car(Tv)]], al_cdr(Tv)),
            Bp = xa_air_l_fresh_blk("csph_", al_cdr(Te)),
            _Th1 = Bp,
            _Th2 = al_cdr(_Th1),
            _Th3 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Te), Tab, al_car(Bp), al_cdr(Bp)), _Th2),
            xa_air_l_open_blk_mut(al_car(Bp), nil, nil, _Th3)
    end,
    Subjr = xa_air_l_emit1("cssr", "val", "h.refine", [[var, Subj], ['imm-fact', ["kind", "symbol"]]], St1),
    Nmr = xa_air_l_emit1(
        "csnm",
        "val",
        "l.load",
        [['imm-type', "val"], [var, al_car(Subjr)], ['imm-i', 5]],
        al_cdr(Subjr)
    ),
    Nm = al_car(Nmr),
    Lnr = xa_air_l_emit1("csln", "i64", "l.load", [['imm-type', "i64"], [var, Nm], ['imm-i', 6]], al_cdr(Nmr)),
    Ln = al_car(Lnr),
    St2 = case (al_car(Sol) =:= prefix) of
        true -> xa_air_l_symcase_emit_prefix(Nm, Ln, Subj, Sol, AbMap, MissB, al_cdr(Lnr));
        false -> xa_air_l_symcase_emit_phf(Nm, Ln, Subj, SymSpec, AbMap, MissB, al_cdr(Lnr))
    end,
    case (Nonphf =:= nil orelse Nonphf =:= []) of
        true -> St2;
        false -> xa_air_l_symcase_emit_nonphf(Nonphf, Subj, AbMap, DefB, xa_air_l_open_blk_mut(MissB, nil, nil, St2))
    end.

%% Emit the multiplicative PHF when the bounded prefix buckets are unsuitable.
xa_air_l_symcase_emit_phf(Nm, Ln, Subj, SymSpec, AbMap, MissB, St) ->
    Sol = al_nth(0, SymSpec),
    Minlen = al_nth(1, SymSpec),
    Maxlen = al_nth(2, SymSpec),
    Sel1 = al_nth(0, Sol),
    Sel2 = al_nth(1, Sol),
    Msz = al_nth(2, Sol),
    Mult = al_nth(3, Sol),
    Sh = al_nth(4, Sol),
    Smap = al_nth(5, Sol),
    Sel3 = al_nth(6, Sol),
    Lres = case (Minlen =:= Maxlen) of
        true ->
            R = xa_air_l_emit1("cslk", "b1", "l.eq", [[var, Ln], ['imm-i', Minlen]], St),
            [nil, al_car(R), al_cdr(R)];
        false ->
            Dr = xa_air_l_emit1("csld", "i64", "l.sub", [[var, Ln], ['imm-i', Minlen]], St),
            R_1 = xa_air_l_emit1(
                "cslk",
                "b1",
                "l.ule",
                [[var, al_car(Dr)], ['imm-i', al_wrap((Maxlen - Minlen))]],
                al_cdr(Dr)
            ),
            [
                case (Minlen =:= 1) of
                    true -> al_car(Dr);
                    false -> nil
                end,
                al_car(R_1),
                al_cdr(R_1)
            ]
    end,
    Lm1Opt = al_nth(0, Lres),
    LokV = al_nth(1, Lres),
    Bh = xa_air_l_fresh_blk("csh_", al_nth(2, Lres)),
    St2 = begin
        _Th1 = Bh,
        _Th2 = al_cdr(_Th1),
        _Th3 = xa_air_l_close_blk(xa_air_l_br_term(LokV, al_car(Bh), MissB, al_cdr(Bh)), _Th2),
        xa_air_l_open_blk_mut(al_car(Bh), nil, nil, _Th3)
    end,
    Sr = case ((Sel1 =:= nil orelse Sel1 =:= []) andalso
        (Sel2 =:= nil orelse Sel2 =:= []) andalso
        (Sel3 =:= nil orelse Sel3 =:= []) andalso
        (Mult =:= 1) andalso
        (Sh =:= 16)) of
        true -> al_cons(Ln, St2);
        false ->
            Kr = xa_air_l_symcase_emit_key(Nm, Ln, Lm1Opt, Sel1, Sel2, Sel3, St2),
            Pr = case (Mult =:= 1) of
                true -> Kr;
                false -> xa_air_l_emit1("csm", "i64", "l.mul", [[var, al_car(Kr)], ['imm-i', Mult]], al_cdr(Kr))
            end,
            case (Sh =:= 0) of
                true -> Pr;
                false -> xa_air_l_emit1("csh", "i64", "l.shr", [[var, al_car(Pr)], ['imm-i', Sh]], al_cdr(Pr))
            end
    end,
    Slr = xa_air_l_emit1(
        "cssl",
        "i64",
        "l.and",
        [[var, al_car(Sr)], ['imm-i', al_wrap((Msz - 1))]],
        al_cdr(Sr)
    ),
    Margs = xa_air_l_mut_blk_args(al_cdr(Slr)),
    Slb = xa_air_l_symcase_build_slots(0, Msz, Smap, AbMap, MissB, Margs, nil, nil, al_cdr(Slr)),
    SwArms = al_nth(0, Slb),
    Sblks = al_nth(1, Slb),
    SwTerm = xa_air_mk_term(
        "switch",
        al_cons([var, al_car(Slr)], xa_append_fast(SwArms, [['blk-ref', MissB, Margs]])),
        nil,
        nil
    ),
    St3 = xa_air_l_close_blk(SwTerm, al_nth(2, Slb)),
    xa_air_l_symcase_emit_slot_blks(Sblks, Subj, MissB, St3).

%% Wrap each `(key . arm-idx)` pair into a singleton sorted run for bottom-up tail-recursive merge sort.
xa_air_l_case_fx_runs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_l_case_fx_runs(al_cdr(Xs), al_cons([al_car(Xs)], Acc))
    end.

%% Merge two sorted lists of `(key . arm-idx)` pairs by ascending fixnum key.
xa_air_l_case_fx_merge(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> case (al_car(al_car(A)) < al_car(al_car(B))) of
                true -> xa_air_l_case_fx_merge(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xa_air_l_case_fx_merge(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Perform one pairwise merge pass over a list of sorted fixnum-key runs.
xa_air_l_case_fx_merge_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_air_l_case_fx_merge_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_air_l_case_fx_merge(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Sort `(key . arm-idx)` runs to a single ascending list using bottom-up merge sort.
xa_air_l_case_fx_sort_loop(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_air_l_case_fx_sort_loop(xa_air_l_case_fx_merge_pass(Runs, nil))
        end
    end.

%% Build `sw-arm` operands mapping each fixnum `(key . arm-idx)` entry to its shared arm block.
xa_air_l_case_fx_mk_arms(Items, AbMap, Margs, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            Ab = xa_sb_get_val(al_cdr(It), AbMap),
            xa_air_l_case_fx_mk_arms(
                al_cdr(Items),
                AbMap,
                Margs,
                al_cons(['sw-arm', al_car(It), ['blk-ref', Ab, Margs]], Acc)
            )
    end.

%% Emit a balanced binary search tree of `l.lt`/`l.eq` compares over sorted vector `arr` using an explicit worklist.
xa_air_l_case_fx_emit_bst(Work, Arr, Kv, AbMap, DefB, St) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> St;
        false ->
            Item = al_car(Work),
            Rem = al_cdr(Work),
            Blk = al_nth(0, Item),
            Lo = al_nth(1, Item),
            Hi = al_nth(2, Item),
            OpenP = al_nth(3, Item),
            N = al_wrap((Hi - Lo)),
            St0 = case al_truthy(OpenP) of
                true -> St;
                false -> xa_air_l_open_blk_mut(Blk, nil, nil, St)
            end,
            case (N =:= 1) of
                true -> E0 = al_at(Arr, Lo),
                Ab0 = xa_sb_get_val(al_cdr(E0), AbMap),
                Cr = xa_air_l_emit1("csbe", "b1", "l.eq", [[var, Kv], ['imm-i', al_car(E0)]], St0),
                St1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Cr), Ab0, DefB, al_cdr(Cr)), al_cdr(Cr)),
                xa_air_l_case_fx_emit_bst(Rem, Arr, Kv, AbMap, DefB, St1);
                false -> case (N =:= 2) of
                    true -> E0_1 = al_at(Arr, Lo),
                    Ab0_1 = xa_sb_get_val(al_cdr(E0_1), AbMap),
                    Br1 = xa_air_l_fresh_blk("csb_", St0),
                    Cr_1 = xa_air_l_emit1("csbe", "b1", "l.eq", [[var, Kv], ['imm-i', al_car(E0_1)]], al_cdr(Br1)),
                    St1_1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Cr_1), Ab0_1, al_car(Br1), al_cdr(Cr_1)), al_cdr(Cr_1)),
                    xa_air_l_case_fx_emit_bst(
                        al_cons([al_car(Br1), al_wrap((Lo + 1)), Hi, nil], Rem),
                        Arr,
                        Kv,
                        AbMap,
                        DefB,
                        St1_1
                    );
                    false -> Mid = al_wrap((Lo + (N bsr 1))),
                    Piv = al_car(al_at(Arr, Mid)),
                    Brl = xa_air_l_fresh_blk("csbl_", St0),
                    Brr = xa_air_l_fresh_blk("csbr_", al_cdr(Brl)),
                    Cr_2 = xa_air_l_emit1("csbl", "b1", "l.lt", [[var, Kv], ['imm-i', Piv]], al_cdr(Brr)),
                    St1_2 = xa_air_l_close_blk(
                        xa_air_l_br_term(al_car(Cr_2), al_car(Brl), al_car(Brr), al_cdr(Cr_2)),
                        al_cdr(Cr_2)
                    ),
                    xa_air_l_case_fx_emit_bst(
                        [[al_car(Brl), Lo, Mid, nil] | al_cons([al_car(Brr), Mid, Hi, nil], Rem)],
                        Arr,
                        Kv,
                        AbMap,
                        DefB,
                        St1_2
                    )
                end
            end
    end.

%% Emit fixnum `case` dispatch inside `int-b`: unbox `k`, then emit a dense/small `switch` or O(log n) balanced BST.
xa_air_l_case_fx_emit(IntB, Subj, BitsOpt, FxSpec, AbMap, DefB, St) ->
    FxItems = al_nth(0, FxSpec),
    FxCnt = al_nth(1, FxSpec),
    FxMin = al_nth(2, FxSpec),
    FxMax = al_nth(3, FxSpec),
    Span = ((FxMax - FxMin) + 1),
    DenseP = ((Span > 0) andalso (Span =< 256) andalso (Span =< (al_wrap((2 * FxCnt)) + 8))),
    St0 = xa_air_l_open_blk_mut(IntB, nil, nil, St),
    Wr = case (BitsOpt =:= nil orelse BitsOpt =:= []) of
        true -> xa_air_l_emit1("sww", "i64", "l.val.bits", [[var, Subj]], St0);
        false -> al_cons(BitsOpt, St0)
    end,
    Kr = xa_air_l_emit1("swk", "i64", "l.sar", [[var, al_car(Wr)], ['imm-i', 3]], al_cdr(Wr)),
    case (al_truthy(DenseP) orelse (FxCnt < 8)) of
        true ->
            Margs = xa_air_l_mut_blk_args(al_cdr(Kr)),
            SwArms = xa_air_l_case_fx_mk_arms(FxItems, AbMap, Margs, nil),
            SwTerm = xa_air_mk_term(
                "switch",
                al_cons([var, al_car(Kr)], xa_append_fast(SwArms, [['blk-ref', DefB, Margs]])),
                nil,
                nil
            ),
            xa_air_l_close_blk(SwTerm, al_cdr(Kr));
        false ->
            Sorted = xa_air_l_case_fx_sort_loop(xa_air_l_case_fx_runs(FxItems, nil)),
            Arr = xa_air_list_to_vec(Sorted),
            xa_air_l_case_fx_emit_bst([[IntB, 0, FxCnt, true]], Arr, al_car(Kr), AbMap, DefB, al_cdr(Kr))
    end.

%% Emit one condition check (`h.null?`, `h.eq`, or `h.equal`) for a fallback-chain `case` key item.
xa_air_l_case_emit_rem_test(It, Subj, St) ->
    Kd = al_nth(0, It),
    K = al_nth(1, It),
    case (Kd =:= nil) of
        true -> xa_air_l_emit1("c", "b1", "h.null?", [[var, Subj]], St);
        false -> case (Kd =:= true) of
            true -> R0 = xa_air_l_emit_t(St),
            xa_air_l_emit1("c", "b1", "h.eq", [[var, Subj], [var, al_car(R0)]], al_cdr(R0));
            false -> case (Kd =:= sym) of
                true -> R0_1 = xa_air_l_emit_sym(K, St),
                xa_air_l_emit1("c", "b1", "h.eq", [[var, Subj], [var, al_car(R0_1)]], al_cdr(R0_1));
                false -> case (Kd =:= fix) of
                    true -> R0_2 = xa_air_l_emit_int(K, St),
                    xa_air_l_emit1("c", "b1", "h.eq", [[var, Subj], [var, al_car(R0_2)]], al_cdr(R0_2));
                    false -> R0_3 = xa_air_l_quote_eval(K, St),
                    xa_air_l_emit1("c", "b1", "h.equal", [[var, Subj], [var, al_car(R0_3)]], al_cdr(R0_3))
                end
            end
        end
    end.

%% Emit the remaining linear chain over keys not handled by symbol PHF or fixnum dispatch, falling through to `def-b`.
xa_air_l_case_emit_rem_chain(Items, Subj, AbMap, DefB, St) ->
    It = al_car(Items),
    Rem = al_cdr(Items),
    Ab = xa_sb_get_val(al_nth(2, It), AbMap),
    Cr = xa_air_l_case_emit_rem_test(It, Subj, St),
    case (Rem =:= nil orelse Rem =:= []) of
        true -> xa_air_l_close_blk(xa_air_l_br_term(al_car(Cr), Ab, DefB, al_cdr(Cr)), al_cdr(Cr));
        false ->
            Br = xa_air_l_fresh_blk("csr_", al_cdr(Cr)),
            Nb = al_car(Br),
            _Th1 = Br,
            _Th2 = al_cdr(_Th1),
            _Th3 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Cr), Ab, Nb, al_cdr(Br)), _Th2),
            _Th4 = xa_air_l_open_blk_mut(Nb, nil, nil, _Th3),
            xa_air_l_case_emit_rem_chain(Rem, Subj, AbMap, DefB, _Th4)
    end.

%% Lower each fast-path `case` arm block sequentially, finishing with the default block once all arms are emitted.
xa_air_l_step_sw_arm(ArmBlks, DefB, DefBody, Env, InTail, WantMv, Jblk, Jcnt, Kstk, St) ->
    case (ArmBlks =:= nil orelse ArmBlks =:= []) of
        true ->
            St1 = xa_air_l_open_blk_mut(DefB, nil, nil, St),
            case (DefBody =:= nil orelse DefBody =:= []) of
                true ->
                    Nr = xa_air_l_emit_nil(St1),
                    xa_air_l_return(
                        [ok, al_car(Nr)],
                        InTail,
                        WantMv,
                        al_cons(['cond-def-end', InTail, WantMv, Jblk, Jcnt], Kstk),
                        al_cdr(Nr)
                    );
                false ->
                    xa_air_l_eval_seq(
                        DefBody,
                        Env,
                        InTail,
                        WantMv,
                        al_cons(['cond-def-end', InTail, WantMv, Jblk, Jcnt], Kstk),
                        St1
                    )
            end;
        false ->
            Arm = al_car(ArmBlks),
            Ab = al_car(Arm),
            Body = al_cdr(Arm),
            Rem = al_cdr(ArmBlks),
            St1_1 = xa_air_l_open_blk_mut(Ab, nil, nil, St),
            case (Body =:= nil orelse Body =:= []) of
                true ->
                    Nr_1 = xa_air_l_emit_nil(St1_1),
                    xa_air_l_return(
                        [ok, al_car(Nr_1)],
                        InTail,
                        WantMv,
                        al_cons(['switch-after-arm', Rem, DefB, DefBody, Env, InTail, WantMv, Jblk, Jcnt], Kstk),
                        al_cdr(Nr_1)
                    );
                false ->
                    xa_air_l_eval_seq(
                        Body,
                        Env,
                        InTail,
                        WantMv,
                        al_cons(['switch-after-arm', Rem, DefB, DefBody, Env, InTail, WantMv, Jblk, Jcnt], Kstk),
                        St1_1
                    )
            end
    end.

%% Lower a planned fast-path `case`: partition by scrutinee tag into symbol PHF, fixnum switch/BST, and remaining chain.
%% The symbol branch tests `h.is (kind symbol)`, so a constant scrutinee such as an inlined `nil` folds it away instead
%% of leaving the symbol name loads in a dead block that the AIR verifier rejects.
xa_air_l_emit_case_plan(Subj, Plan, Env, InTail, WantMv, Kstk, St) ->
    Arms = al_nth(0, Plan),
    DefBody = al_nth(1, Plan),
    SymSpec = al_nth(2, Plan),
    FxSpec = al_nth(3, Plan),
    RemItems = al_nth(4, Plan),
    HasSym = (not (SymSpec =:= nil orelse SymSpec =:= [])),
    HasFx = (not (FxSpec =:= nil orelse FxSpec =:= [])),
    HasRem = (not (RemItems =:= nil orelse RemItems =:= [])),
    Ar = xa_air_l_case_alloc_arms(Arms, #{}, nil, St),
    AbMap = al_nth(0, Ar),
    ArmBlks = al_nth(1, Ar),
    Brd = xa_air_l_fresh_blk("csd_", al_nth(2, Ar)),
    DefB = al_car(Brd),
    Brj = xa_air_l_fresh_blk("csj_", al_cdr(Brd)),
    Jblk = al_car(Brj),
    Brn = case al_truthy(HasRem) of
        true -> xa_air_l_fresh_blk("csn_", al_cdr(Brj));
        false -> al_cons(DefB, al_cdr(Brj))
    end,
    NextB = al_car(Brn),
    Brs = case al_truthy(HasSym) of
        true -> xa_air_l_fresh_blk("cssy_", al_cdr(Brn));
        false -> al_cons(nil, al_cdr(Brn))
    end,
    SymB = al_car(Brs),
    Bri = case al_truthy(HasFx) of
        true -> xa_air_l_fresh_blk("csi_", al_cdr(Brs));
        false -> al_cons(nil, al_cdr(Brs))
    end,
    IntB = al_car(Bri),
    St1 = al_cdr(Bri),
    St2 = case (al_truthy(HasSym) andalso al_truthy(HasFx)) of
        true -> Brc = xa_air_l_fresh_blk("csci_", St1),
        ChkB = al_car(Brc),
        Wr = xa_air_l_emit1("csw", "i64", "l.val.bits", [[var, Subj]], al_cdr(Brc)),
        Tgr = xa_air_l_emit1("cstg", "i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
        Iss = xa_air_l_emit1("cssm", "b1", "h.is", [['imm-kind', "symbol"], [var, Subj]], al_cdr(Tgr)),
        Sa = xa_air_l_close_blk(xa_air_l_br_term(al_car(Iss), SymB, ChkB, al_cdr(Iss)), al_cdr(Iss)),
        Sb = xa_air_l_symcase_emit(SymB, Subj, SymSpec, AbMap, DefB, Sa),
        Sc = xa_air_l_open_blk_mut(ChkB, nil, nil, Sb),
        Isf = xa_air_l_emit1("csfx", "b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 0]], Sc),
        Sd = xa_air_l_close_blk(xa_air_l_br_term(al_car(Isf), IntB, NextB, al_cdr(Isf)), al_cdr(Isf)),
        xa_air_l_case_fx_emit(IntB, Subj, al_car(Wr), FxSpec, AbMap, DefB, Sd);
        false -> case al_truthy(HasSym) of
            true -> Iss_1 = xa_air_l_emit1("cssm", "b1", "h.is", [['imm-kind', "symbol"], [var, Subj]], St1),
            Sa_1 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Iss_1), SymB, NextB, al_cdr(Iss_1)), al_cdr(Iss_1)),
            xa_air_l_symcase_emit(SymB, Subj, SymSpec, AbMap, DefB, Sa_1);
            false -> Isf_1 = xa_air_l_emit1("csfx", "b1", "h.is", [['imm-kind', "fix"], [var, Subj]], St1),
            Sa_2 = xa_air_l_close_blk(xa_air_l_br_term(al_car(Isf_1), IntB, NextB, al_cdr(Isf_1)), al_cdr(Isf_1)),
            xa_air_l_case_fx_emit(IntB, Subj, nil, FxSpec, AbMap, DefB, Sa_2)
        end
    end,
    St3 = case al_truthy(HasRem) of
        true ->
            xa_air_l_case_emit_rem_chain(
                RemItems,
                Subj,
                AbMap,
                DefB,
                xa_air_l_open_blk_mut(NextB, nil, nil, St2)
            );
        false -> St2
    end,
    xa_air_l_step_sw_arm(ArmBlks, DefB, DefBody, Env, InTail, WantMv, Jblk, 0, Kstk, St3).

%% Test TC `sandbox` == 2, the Tier-1 mode in which AOT code runs for a host closure handed to `xa-jit-sandbox`;
%% no sandbox holds `ffi`, so foreign code must not run there. Returns `(b1-var . st)`.
xa_air_l_emit_sb2_test(St) ->
    Sr = xa_air_l_emit1("sbm", "i64", "l.tc.load", [['imm-type', "i64"], ['imm-sym', "sandbox"]], St),
    xa_air_l_emit1("sbc", "b1", "l.eq", [[var, al_car(Sr)], ['imm-i', 2]], al_cdr(Sr)).

%% Emit the Tier-1 gate ahead of an `extern-c` call or an `ffi-callback` address: under a Tier-1 sandbox a cold block
%% traps "Capability violation" (trap kind `cap`). The normal path is one TC load, a compare and a not-taken branch;
%% returns the state positioned in the passing block.
xa_air_l_emit_ffi_sb_gate(St) ->
    Cr = xa_air_l_emit_sb2_test(St),
    Bt = xa_air_l_fresh_blk("sbt_", al_cdr(Cr)),
    Bo = xa_air_l_fresh_blk("sbo_", al_cdr(Bt)),
    _Th1 = al_cdr(Bo),
    _Th2 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Cr), al_car(Bt), al_car(Bo)), _Th1),
    _Th3 = xa_air_l_open_blk(al_car(Bt), nil, ["cold"], _Th2),
    _Th4 = xa_air_l_close_blk(xa_air_mk_term("trap", [['imm-sym', "cap"]], nil, nil), _Th3),
    xa_air_l_open_blk(al_car(Bo), nil, nil, _Th4).

%% Under a Tier-1 sandbox, branch to block `b-tier1` (an inline FFI op's cold `call.rt` path, whose runtime entry gate
%% raises "Capability violation"); returns the state positioned in a fresh fall-through block.
xa_air_l_emit_sb2_br(BTier1, St) ->
    Cr = xa_air_l_emit_sb2_test(St),
    Bo = xa_air_l_fresh_blk("sbo_", al_cdr(Cr)),
    _Th1 = al_cdr(Bo),
    _Th2 = xa_air_l_close_blk(xa_air_l_emit_br_plain(al_car(Cr), BTier1, al_car(Bo)), _Th1),
    xa_air_l_open_blk(al_car(Bo), nil, nil, _Th2).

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

