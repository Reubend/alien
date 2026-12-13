% [Alien pure view (erlang) | 254 fns, 0 structs | 32 effectful]
% effects: sys-exec=2, xa-jit-call=1, io=5
-module(alien_mod).
-export([xa_xao_opt_hooks_air_x64/2, xa_cli_o2_loop/1, xa_cli_o2_p/0, xa_cli_acr_loop/2, xa_cli_acr_mode/0, xa_xao_acr_stub_params/5, xa_xao_acr_stub_rets/3, xa_xao_acr_stub_fn/2, xa_xao_acr_ext_stubs/3, xa_xao_take_n/3, xa_xao_acr_rewrite_lmod/4, xa_xao_acr_frame_bytes/2, xa_xao_acr_loc_lbl/2, xa_xao_acr_loc_ir/3, xa_air_xao_x64_flatten_irs_acr/8, xa_xao_acr_bump_mf_ir/3, xa_air_xao_x64_flatten_irs/3, xa_air_xao_x64_quotes_buf/3, xa_air_xao_x64_init_ir_acr/6, xa_air_xao_x64_init_ir_as/5, xa_air_xao_x64_par_chunk/1, xa_air_xao_x64_par_merge/14, xa_air_xao_x64_compile_par/6, xa_compile_xao_air_x64_core_fmt/7, xa_compile_xao_air_x64_core/5, xa_compile_xao7_air_x64_core/5, xa_compile_rt_xao_air_x64_fmt/1, xa_compile_rt_xao_air_x64/0, xa_compile_rt_xao7_air_x64/0, xa_xao_acr_rt_manifest/0, xa_xao_acr_gc_gate/3, xa_xao_acr_patch_max_frame/3, xa_xao_acr_lower_rt/0, xa_compile_rt_acr_xao_air_x64_fmt/1, xa_compile_rt_acr_xao_air_x64/0, xa_compile_rt_acr_xao7_air_x64/0, xa_compile_stdlib_xao_air_x64/0, xa_compile_stdlib_xao7_air_x64/0, xa_compile_xao_air_x64/3, xa_compile_xao7_air_x64/3, xa_trm_hdr_tp/1, xa_trm_hdr_bare_tail/2, xa_trm_hdr_bare/1, xa_trm_def_head_p/1, xa_trm_trait_form_p/1, xa_trm_impl_form_p/1, xa_trm_impl_constrained_p/1, xa_trm_impl_hdr_form/1, xa_trm_impl_method_forms/1, xa_trm_super_kw_p/1, xa_trm_trait_members/2, xa_trm_trait_super_names/2, xa_trm_trait_member_name/1, xa_trm_impl_fn_name/3, xa_trm_impl_fn_p/1, xa_trm_impl_head/1, xa_trm_lower_method/3, xa_trm_lower_impl_methods/4, xa_trm_lower_impls/2, xa_trm_trait_method_names/2, xa_trm_trait_method_names_loop/2, xa_trm_form_triggers/2, xa_trm_impl_roots/2, xa_trm_keep_impls/1, xa_trm_pub_impl_roots/1, xa_xif_head_in_p/2, xa_xif_name_in_p/2, xa_xif_pick/3, xa_xif_strip_params/2, xa_xif_rest_marker_p/1, xa_xif_param_count/2, xa_xif_params_typed_p/1, xa_xif_lenvec_head_p/1, xa_xif_len_index_p/1, xa_xif_lenvec_ret_p/1, xa_xif_strip_ret_ref/2, xa_xif_union_type_arg_p/2, xa_xif_hdr_tpset/2, xa_xif_hdr_has_effvar_p/1, xa_xif_raw_has_fn_eff_p/1, xa_xif_esc_line_rep/1, xa_xif_esc_line_loop/5, xa_xif_esc_line/1, xa_xif_last_form/1, xa_xif_mk_anys/2, xa_xif_body_mv_count_stk/1, xa_xif_body_mv_count/1, xa_xif_canon_vlin_slot/1, xa_xif_canon_vlin_list/2, xa_xif_canon_vlin_rec/2, xa_xif_canon_vlin_dyn/2, xa_xif_canon_vlin_raw/1, xa_xif_canon_vlin_raw1/1, xa_xif_canon_vlin_params/2, xa_xif_canon_vlin_rawvars/2, xa_xif_canon_vlin_metas/2, xa_xif_metas_need_t21_p/1, xa_xif_sig_line_pair/3, xa_xif_null_body/3, xa_xif_null_lit_p/1, xa_xif_sig_line/3, xa_xif_sig_lines_t21/6, xa_xif_sig_lines/5, xa_xif_def_shape_ok_p/1, xa_xif_variant_names/2, xa_xif_meta_triggers/2, xa_xif_def_triggers/2, xa_xif_mod_triggers/3, xa_xif_slash_mod_triggers/3, xa_xif_meta_lines/2, xa_xif_join_names/2, xa_xif_strip_forms/2, xa_xif_strip_def/1, xa_xao_iface/1, xa_xao_iface_with/2, xa_xif_expand_mod_forms/3, xa_xif_collect_type_syms/2, xa_xif_udefs_sig_types/2, xa_xif_expand_mac_forms/3, xa_xao_iface_core/5, xa_xif_item_kind_p/2, xa_xif_pick_item_metas/2, xa_xif_dbase_pin_item_p/1, xa_xif_pick_dbase_pins/2, xa_xif_record_xu/3, xa_xif_raw_has_param_p/2, xa_xif_record_gfn/7, xa_xif_type_known_p/3, xa_xif_chk_known_type/4, xa_xif_sanitize_params/5, xa_xif_apply_sig_if/4, xa_xif_record_xnull/5, xa_xif_record_rest/3, xa_xif_put_extft/5, xa_xif_apply_sigs_loop/3, xa_xif_stub_raw_types/1, xa_xif_param_raw_types/2, xa_xif_sigs_need_gen_p/3, xa_xif_pre_mark_gen/3, xa_xif_scan_unit/6, xa_uxd_ws_p/1, xa_uxd_skip_ws_l/3, xa_uxd_trim_ws_r/3, xa_uxd_join_path/2, xa_uxd_regfile_p/1, xa_uxd_man_loop/5, xa_uxd_read_manifest/2, xa_uxd_one_line_loop/4, xa_uxd_one_line/1, xa_uxd_reply_close/2, xa_uxd_eval_cap_safe_p/1, xa_uxd_eval_caps_list_ok_p/1, xa_uxd_eval_caps_ok_p/1, xa_uxd_absolute_path_p/1, xa_uxd_read_compile_req/2, xa_uxd_handle_compile_air/2, xa_uxd_err_text/1, xa_uxd_err_line/1, xa_uxd_compile_air_reply/2, xa_uxd_eval_parse/1, xa_uxd_run_eval/1, xa_uxd_eval_worker/0, xa_uxd_eval_tc_mode/1, xa_uxd_handle_eval/2, xa_uxd_prep_compile/2, xa_uxd_dispatch_control/3, xa_uxd_dispatch_air/3, xa_uxd_shutdown/2, xa_uxd_loop_air/3, xa_uxd_self_fingerprint/0, xa_unix_daemon_serve_air/1, xa_lean_nat/1, xa_lean_int/1, xa_lean_push_invalid/2, xa_lean_push_br/5, xa_lean_push_br8/5, xa_lean_push_regreg/4, xa_lean_push_regmem/5, xa_lean_push_memimm/5, xa_lean_push_sib/7, xa_lean_push_vex/5, xa_lean_push_veximm/5, xa_lean_push_aluimm/4, xa_lean_push_shiftimm/4, xa_lean_push_movimm/3, xa_lean_inst_checks/4, xa_lean_collect_ir_raw/5, xa_lean_collect_rt_vex_loop/5, xa_lean_fmt_items_loop/3, xa_lean_fmt_checks/1, xa_lean_format_live_ir/1, xa_ir_sexp_esc_loop/5, xa_ir_sexp_esc/1, xa_ir_sexp_arg/1, xa_ir_sexp_args_loop/2, xa_ir_sexp_inst/1, xa_ir_sexp_list_loop/2, xa_ir_sexp_list/1, xa_assemble_raw_ir_elf/1, xa_emit_raw_ir_gas_to/2, xa_enc_chunk_len/1, xa_enc_chunks_len/2, xa_check_enc_sizes_loop/5, xa_check_enc_sizes/1, xa_ir_enc_tile_hex/2, xa_ir_enc_tile_loop/4, xa_xif_sha_k/0, xa_xif_rotr/2, xa_xif_sha_bytes/4, xa_xif_sha_zeros/2, xa_xif_sha_len/3, xa_xif_sha_pad/1, xa_xif_sha_w/4, xa_xif_sha_sched/4, xa_xif_sha_rounds/4, xa_xif_sha_add/3, xa_xif_sha_blocks/4, xa_xif_sha_hex8/3, xa_xif_sha256_hex/1, xa_xif_sha_hex_loop/2, xa_xif_abi_field_p/2, xa_xif_abi_field/2, xa_xif_abi_entry_p/1, xa_xif_abi_no_obj/2, xa_xif_abi_entry_h16/1, xa_xif_abi_entry_wsym/1, xa_xif_abi_entry_mk/9, xa_xif_abi_entry_line/1, xa_xif_abi_reps_p/1, xa_xif_abi_guards_p/1, xa_xif_abi_cnt_reps/3, xa_xif_abi_worker_kind_ok_p/4, xa_xif_abi_entry_valid_p/1, xa_xif_abi_item_p/1, xa_xif_abi_entry_stale_loop/2, xa_xif_abi_entry_stale_items/1, xa_xif_abi_any_p/1, xa_xif_abi_entry_selftest/0, xa_xif_abi_st_set/3, xa_xif_abi_st_set_loop/4, xa_xif_abi_st_fails/2, xa_xao_parse_uid_loop/4, xa_xao_parse_uid/1, xa_xao_unit_has_import_stk/1, xa_xao_unit_has_import_p/1, xa_xao_mod_export_set/2, xa_xao_mod_export_syms/2, xa_xao_mod_body_exp_mac_p/2, xa_xao_unit_has_exp_mac_p/1, xa_xao_special_form_p/1, xa_xao_collect_pub_defs/2, xa_xao_collect_todo_ext_refs/5, xa_xao_collect_helpers_ext_refs/5, xa_xao_unit_prelude_slice/2]).

%% Emit the stdlib runtime-bridge hook trampolines (`xfn___xa_*` -> `xfn:xa-std-*`) for an x86-64 AIR XAO unit
%% when forced (the `std_` module) or when the unit itself defines `xa-std-parse-lisp`.
xa_xao_opt_hooks_air_x64(LocalSet, Force) ->
    case (not (al_truthy(Force) orelse (not al_null(xa_sb_get("xa-std-parse-lisp", LocalSet))))) of
        true -> nil;
        false ->
            lists:reverse(xa_asm(
    nil,
    label("xfn___xa_parse_lisp"),
    jmp("xfn:xa-std-parse-lisp"),
    label("xfn___xa_format_sexp"),
    jmp("xfn:xa-std-format-sexp"),
    label("xfn___xa_format_program"),
    jmp("xfn:xa-std-format-program"),
    label("xfn___xa_sort_keys"),
    jmp("xfn:xa-std-sort-keys"),
    label("xfn___xa_f64_parse"),
    jmp("xfn:xa-std-f64-parse")
))
    end.

%% Read `-O2` or `--O2` after the compiler's `--` delimiter (nil in Stage-0 where sys-argv is unavailable).
xa_cli_o2_loop(Av) ->
    case (Av =:= nil orelse Av =:= []) of
        true -> nil;
        false -> case ((al_car(Av) =:= "-O2") orelse (al_car(Av) =:= "--O2")) of
            true -> true;
            false -> xa_cli_o2_loop(al_cdr(Av))
        end
    end.

%% True when `-O2` or `--O2` was passed after `--` to the native compiler process.
% !caps: (!io !try)
xa_cli_o2_p() ->
    R = al_try(fun() -> sys_argv() end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> xa_cli_o2_loop(xa_obj_cli_after_dd(al_cdr(al_at(R, 1))));
        false -> nil
    end.

%% Scan post-`--` driver flags for `--acr` (preemptive) or `--acr-coop` (cooperative), returning `'acr`, `'acr-coop`, or `nil`.
xa_cli_acr_loop(Av, Mode) ->
    case (Av =:= nil orelse Av =:= []) of
        true -> Mode;
        false -> case (al_car(Av) =:= "--acr-coop") of
            true -> xa_cli_acr_loop(al_cdr(Av), 'acr-coop');
            false -> case (al_car(Av) =:= "--acr") of
                true -> xa_cli_acr_loop(
                    al_cdr(Av),
                    case (Mode =:= 'acr-coop') of
                        true -> Mode;
                        false -> acr
                    end
                );
                false -> xa_cli_acr_loop(al_cdr(Av), Mode)
            end
        end
    end.

%% Read the opt-in ACR mode (`'acr`, `'acr-coop`, or `nil`) after `--` (nil in Stage-0 where sys-argv is unavailable).
% !caps: (!io !try)
xa_cli_acr_mode() ->
    R = al_try(fun() -> sys_argv() end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> xa_cli_acr_loop(xa_obj_cli_after_dd(al_cdr(al_at(R, 1))), nil);
        false -> nil
    end.

%% Build `n` synthetic `val` parameter specs `((p0 val) ...)` and populate `valtbl`/`valord` for an external AIR stub.
xa_xao_acr_stub_params(I, N, Ps, Vt, Vo) ->
    case (I >= N) of
        true -> [lists:reverse(Ps), Vt, lists:reverse(Vo)];
        false ->
            Pnm = ("xp" ++ al_str(I)),
            xa_xao_acr_stub_params(
                al_wrap((I + 1)),
                N,
                al_cons([Pnm, "val"], Ps),
                al_put(Vt, Pnm, ["val", "param"]),
                al_cons(Pnm, Vo)
            )
    end.

%% Build `n` `"val"` return type names and matching `(imm-nil)` return operands for an external AIR stub.
xa_xao_acr_stub_rets(N, Tys, Ops) ->
    case (N =< 0) of
        true -> al_cons(Tys, Ops);
        false -> xa_xao_acr_stub_rets(al_wrap((N - 1)), al_cons("val", Tys), al_cons(['imm-nil'], Ops))
    end.

%% Construct one synthetic 1-block `air-fn` stub matching an `ext-sigs` entry `(arity retcnt capmask)` so
%% `xa-acr-audit-and-rewrite-mod` can verify sibling calls/closures and validate cross-unit ACR hook stubs.
xa_xao_acr_stub_fn(Nm, Sig) ->
    Ar = al_nth(0, Sig),
    Rc = al_nth(1, Sig),
    Cmask = al_nth(2, Sig),
    Pr = xa_xao_acr_stub_params(0, Ar, nil, #{}, nil),
    Nret = case (Rc < 0) of
        true -> 8;
        false -> case (Rc > 1) of
            true -> Rc;
            false -> 1
        end
    end,
    Rr = xa_xao_acr_stub_rets(Nret, nil, nil),
    Attrs = case (Rc < 0) of
        true -> ["var-results"];
        false -> nil
    end,
    Blk = xa_air_mk_blk(
        0,
        "entry",
        al_nth(0, Pr),
        al_vec([]),
        xa_air_mk_term("ret", al_cdr(Rr), nil, nil),
        nil
    ),
    xa_air_mk_fn(
        Nm,
        al_nth(0, Pr),
        al_car(Rr),
        0,
        Cmask,
        al_vec([Blk]),
        al_nth(1, Pr),
        al_nth(2, Pr),
        al_put(#{}, "entry", 0),
        Attrs
    ).

%% Convert every entry of `ext-sigs` into a temporary trailing stub `air-fn` for ACR auditing/verification.
xa_xao_acr_ext_stubs(Ks, ExtSigs, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            xa_xao_acr_ext_stubs(
                al_cdr(Ks),
                ExtSigs,
                al_cons(xa_xao_acr_stub_fn(K, maps:get(K, ExtSigs, nil)), Acc)
            )
    end.

%% Keep the first `n` elements of `xs` in order.
xa_xao_take_n(Xs, N, Acc) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> lists:reverse(Acc);
        false -> xa_xao_take_n(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Run ACR auditing, actor/hook rewriting, FFI pointer rematerialization, and preemption-poll insertion on an XAO AIR-L
%% module, using temporary stubs for `ext-sigs` during `xa-acr-audit-and-rewrite-mod` and restoring conservative external
%% call effects afterwards.
xa_xao_acr_rewrite_lmod(Lmod, Cmod0b, ExtSigs, PreemptP) ->
    case al_truthy(xa_air_rt_mod_uses_jit_p(Lmod)) of
        true -> error("acr-compile: JIT-host compilation is not supported by the ACR runtime");
        false ->
            RealFns = xa_air_mod_funcs(Lmod),
            NReal = xa_list_len(RealFns),
            Stubs = case (ExtSigs =:= nil orelse ExtSigs =:= []) of
                true -> nil;
                false -> xa_xao_acr_ext_stubs(maps:keys(ExtSigs), ExtSigs, nil)
            end,
            LmodExt = case (Stubs =:= nil orelse Stubs =:= []) of
                true -> Lmod;
                false ->
                    xa_air_mk_mod(
                        xa_air_mod_name(Lmod),
                        xa_air_mod_data(Lmod),
                        xa_append_fast(RealFns, Stubs),
                        xa_air_mod_attrs(Lmod)
                    )
            end,
            Bclo0 = xa_air_rt_collect_bclo_refs(Lmod, Cmod0b),
            Pr = xa_acr_audit_and_rewrite_mod(LmodExt, Cmod0b, Bclo0, PreemptP),
            Lmod1 = al_nth(0, Pr),
            case (Stubs =:= nil orelse Stubs =:= []) of
                true -> Lmod1;
                false ->
                    Kept = xa_xao_take_n(xa_air_mod_funcs(Lmod1), NReal, nil),
                    Fixed = xa_air_l_fix_effects_opts(Kept, nil),
                    xa_air_mk_mod(xa_air_mod_name(Lmod1), xa_air_mod_data(Lmod1), Fixed, xa_air_mod_attrs(Lmod1))
            end
    end.

%% Conservative stack-frame byte bound for one normalized x86-64 function IR list (matching `xa-acr-c-frame-bytes`).
xa_xao_acr_frame_bytes(IrList, Acc) ->
    case (IrList =:= nil orelse IrList =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(IrList),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            Add = case ((Op =:= 18) orelse (Op =:= 20)) of
                true -> 8;
                false -> case (Op =:= 12) of
                    true -> K = al_nth(2, Ins),
                    case ((al_nth(1, Ins) =:= 4) andalso is_number(K) andalso (K > 0)) of
                        true -> K;
                        false -> 0
                    end;
                    false -> case (Op =:= 11) of
                        true -> K_1 = al_nth(2, Ins),
                        case ((al_nth(1, Ins) =:= 4) andalso is_number(K_1) andalso (K_1 < 0)) of
                            true -> (0 - K_1);
                            false -> 0
                        end;
                        false -> case (Op =:= 14) of
                            true -> K_2 = al_nth(3, Ins),
                            case ((al_nth(1, Ins) =:= 4) andalso (al_nth(2, Ins) =:= 4) andalso is_number(K_2) andalso (K_2 < 0)) of
                                true -> (0 - K_2);
                                false -> 0
                            end;
                            false -> case (Op =:= 31) of
                                true -> case (al_nth(1, Ins) =:= 4) of
                                    true -> 16;
                                    false -> 0
                                end;
                                false -> 0
                            end
                        end
                    end
                end
            end,
            xa_xao_acr_frame_bytes(al_cdr(IrList), (Acc + Add))
    end.

%% Prefix `.Lacr_p_` / `.Lacr_pr_` inline poll labels with `objid` so they stay unit-local and never collide on COMDAT.
xa_xao_acr_loc_lbl(S, Objid) ->
    case (not is_list(S)) of
        true -> S;
        false -> case ((al_len(S) >= 8) andalso (al_sub(S, 0, 8) =:= ".Lacr_p_")) of
            true -> (Objid ++ ("xap_" ++ al_sub(S, 8, al_len(S))));
            false -> case ((al_len(S) >= 9) andalso (al_sub(S, 0, 9) =:= ".Lacr_pr_")) of
                true -> (Objid ++ ("xapr_" ++ al_sub(S, 9, al_len(S))));
                false -> S
            end
        end
    end.

%% Rewrite `.Lacr_p_*` / `.Lacr_pr_*` labels inside one compiled x86-64 function IR list to unit-local `objid`-prefixed names.
xa_xao_acr_loc_ir(Xs, Objid, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            Nins = case ((Op =:= 0) orelse (Op =:= 7) orelse (Op =:= 8)) of
                true -> [Op, xa_xao_acr_loc_lbl(al_nth(1, Ins), Objid)];
                false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                    true -> [Op, al_nth(1, Ins), xa_xao_acr_loc_lbl(al_nth(2, Ins), Objid)];
                    false -> Ins
                end
            end,
            xa_xao_acr_loc_ir(al_cdr(Xs), Objid, al_cons(Nins, Acc))
    end.

%% Peephole, optionally inline ACR preemption polls + verify post-RA CFG + localize poll labels, and track max frame bytes.
%% Returns `(cons flat-rev-acc max-frame)`.
xa_air_xao_x64_flatten_irs_acr(Irs, Fns, Mod, Objid, PreemptP, JtblMap, Acc, Mf) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> al_cons(Acc, Mf);
        false ->
            Opt0 = xa_peephole_for_mod(al_car(Irs), Mod),
            Fname = case (is_list(Fns) andalso Fns =/= []) of
                true -> xa_air_fn_name(al_car(Fns));
                false -> "xao_fn"
            end,
            Opt1 = case al_truthy(PreemptP) of
                true -> xa_acr_inline_poll_x64(Opt0, Fname, nil);
                false -> Opt0
            end,
            _Ver = case al_truthy(PreemptP) of
                true ->
                    Vr = xa_acr_verify_post_ra_cfg_norm_pfx(Fname, Opt1, JtblMap, nil, Objid),
                    case ((is_list(Vr) andalso Vr =/= []) andalso al_truthy(al_car(Vr))) of
                        true -> true;
                        false -> error(("acr-compile: post-RA CFG verification failed in " ++ Fname))
                    end;
                false -> true
            end,
            Opt = case al_truthy(PreemptP) of
                true -> xa_xao_acr_loc_ir(Opt1, Objid, nil);
                false -> Opt1
            end,
            Fb = xa_xao_acr_frame_bytes(Opt, 8),
            Mf2 = case (Fb > Mf) of
                true -> Fb;
                false -> Mf
            end,
            xa_air_xao_x64_flatten_irs_acr(
                al_cdr(Irs),
                case (is_list(Fns) andalso Fns =/= []) of
                    true -> al_cdr(Fns);
                    false -> nil
                end,
                Mod,
                Objid,
                PreemptP,
                JtblMap,
                xa_rev_prepend(Opt, Acc),
                Mf2
            )
    end.

%% Emit a startup `acr_max_frame = max(acr_max_frame, unit-mf)` guard when an ACR unit claims more than 4096 bytes.
xa_xao_acr_bump_mf_ir(Objid, UnitMf, Buf) ->
    case (UnitMf =< 4096) of
        true -> Buf;
        false ->
            OkLbl = (Objid ++ "xmf_ok"),
            xa_asm(
                Buf,
                mov_rrip(0, "acr_max_frame"),
                mov_ri(1, UnitMf),
                cmp_rr(0, 1),
                jcc("ge", OkLbl),
                mov_ripr("acr_max_frame", 1),
                label(OkLbl)
            )
    end.

%% Peephole each per-function x86-64 IR list and prepend it (reversed) onto one flat XAO text accumulator.
xa_air_xao_x64_flatten_irs(Irs, Mod, Acc) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> Acc;
        false ->
            Opt = xa_peephole_for_mod(al_car(Irs), Mod),
            xa_air_xao_x64_flatten_irs(al_cdr(Irs), Mod, xa_rev_prepend(Opt, Acc))
    end.

%% Emit pre-interned `(weight qid . datum)` quotes in order as straight-line `xq_*` slot stores onto a reverse IR
%% accumulator, using M4b's buffer-based quote emitter for AIR XAO7 init.
xa_air_xao_x64_quotes_buf(Wquos, Qenv, Acc) ->
    case (Wquos =:= nil orelse Wquos =:= []) of
        true -> Acc;
        false ->
            Ent = al_cdr(al_car(Wquos)),
            Qlbl = xa_init_qenv_lbl("xq_", al_car(Ent), al_at(Qenv, 3)),
            A1 = xa_init_emit_qval_buf(al_cdr(Ent), 0, Qenv, Acc),
            xa_air_xao_x64_quotes_buf(al_cdr(Wquos), Qenv, xa_asm(A1, mov_ripr(Qlbl, 0)))
    end.

%% Build an XAO unit's `initlbl` routine (symbol/bignum interning, optional ACR `acr_max_frame` bump, and quoted data)
%% and, when top-level forms exist, a separate `xa_top_<objpfx>` routine calling the synthetic top-level function.
xa_air_xao_x64_init_ir_acr(Initlbl, Allowskip, Cmod, TopFn, FnLblMap, AcrMf) ->
    Qmod0 = xa_cmod_upd(Cmod, ':code', nil, ':cold', nil),
    Pi = xa_init_preintern_quotes(lists:reverse(xa_cmod_xcmquos(Qmod0)), 0, 0, 0, nil, Qmod0),
    Smod2 = al_nth(3, Pi),
    Objpfx = xa_cmod_xcmobjpfx(Smod2),
    Qenv = al_vec([xa_cmod_xcmsyms(Smod2), xa_cmod_xcmstrs(Smod2), xa_cmod_xcmbigs(Smod2), Objpfx]),
    Nslots0 = (3 + al_nth(0, Pi)),
    Nslots = case ((Nslots0 band 1) =:= 0) of
        true -> al_wrap((Nslots0 + 1));
        false -> Nslots0
    end,
    Buf = xa_asm(nil, label(Initlbl)),
    Buf_1 = xa_rt_pro_with(Nslots, 0, Buf),
    Buf_2 = case (AcrMf > 4096) of
        true -> xa_xao_acr_bump_mf_ir(Objpfx, AcrMf, Buf_1);
        false -> Buf_1
    end,
    Buf_3 = xa_init_syms_buf(lists:reverse(xa_cmod_xcmsymord(Smod2)), Objpfx, Buf_2),
    Buf_4 = xa_init_bigs_buf(lists:reverse(xa_cmod_xcmbigord(Smod2)), Objpfx, Buf_3),
    Buf_5 = xa_air_xao_x64_quotes_buf(al_nth(2, Pi), Qenv, Buf_4),
    HasTop = case (not al_null(xa_cmod_xcmtops(Smod2))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_sb_has_p(TopFn, FnLblMap)
    end,
    Topcode = case al_truthy(HasTop) of
        true -> xa_asm(nil, call(xa_be_x64_fn_lbl(TopFn, FnLblMap)));
        false -> nil
    end,
    SplitP = case al_truthy(Allowskip) of true -> al_null(xa_cmod_sandbox_p(Smod2)); false -> nil end,
    Tpr = case (not al_truthy(SplitP)) of
        true -> xa_emit_init_topcode(Topcode, Allowskip, Smod2, Buf_5);
        false -> case (Topcode =:= nil orelse Topcode =:= []) of
            true -> al_cons(Buf_5, Smod2);
            false -> xa_emit_init_topcode(
                Topcode,
                true,
                Smod2,
                xa_rt_pro_with(Nslots, 0, xa_asm(xa_rt_epi_onto(Buf_5), label(("xa_top_" ++ Objpfx))))
            )
        end
    end,
    Smod2b = al_cdr(Tpr),
    Buf_6 = xa_rt_epi_onto(al_car(Tpr)),
    Opt = xa_peephole_for_mod(lists:reverse(Buf_6), Smod2b),
    Smod3 = xa_cmod_upd(Smod2b, ':code', nil),
    al_cons(Smod3, Opt).

%% Standard non-ACR wrapper for `xa-air-xao-x64-init-ir-acr`.
xa_air_xao_x64_init_ir_as(Initlbl, Allowskip, Cmod, TopFn, FnLblMap) ->
    xa_air_xao_x64_init_ir_acr(Initlbl, Allowskip, Cmod, TopFn, FnLblMap, 0).

%% Parallel XAO codegen worker: compile one slice of AIR-L functions to x86-64 IR lists on a code-reset copy of
%% the pre-interned module with a disjoint label-id base; returns the `xa-be-x64-compile-mod-loop-opts` result.
xa_air_xao_x64_par_chunk(Task) ->
    BaseId = al_nth(0, Task),
    ChunkFuncs = al_nth(1, Task),
    Cmod = al_nth(2, Task),
    FnLblMap = al_nth(3, Task),
    DataMap = al_nth(4, Task),
    M0 = xa_cmod_upd(
        Cmod,
        ':code',
        nil,
        ':cold',
        nil,
        ':id',
        BaseId,
        ':lams',
        nil,
        ':symord',
        nil,
        ':strord',
        nil,
        ':bigord',
        nil,
        ':quos',
        nil,
        ':data',
        nil
    ),
    xa_be_x64_compile_mod_loop_opts(ChunkFuncs, FnLblMap, DataMap, M0, nil, nil, nil).

%% Merge parallel XAO worker results in chunk order: concatenate IR lists and fold each worker's new
%% symbol/string/bignum/quote/data interns back into the master module; propagates the first worker error.
xa_air_xao_x64_par_merge(ResVec, Idx, Nchunks, Cmod, NewId, IrsRev, Syms, Symord, Strs, Strord, Bigs, Bigord, Quos, Data) ->
    case (Idx >= Nchunks) of
        true ->
            xa_air_ok(
                [
                    lists:reverse(IrsRev),
                    xa_cmod_upd(
                        Cmod,
                        ':code',
                        nil,
                        ':cold',
                        nil,
                        ':id',
                        NewId,
                        ':syms',
                        Syms,
                        ':symord',
                        Symord,
                        ':strs',
                        Strs,
                        ':strord',
                        Strord,
                        ':bigs',
                        Bigs,
                        ':bigord',
                        Bigord,
                        ':quos',
                        Quos,
                        ':data',
                        Data
                    )
                ]
            );
        false ->
            Cr = al_at(ResVec, Idx),
            case al_truthy(xa_air_err_p(Cr)) of
                true -> Cr;
                false ->
                    Pl = al_cdr(Cr),
                    Cirs = al_nth(0, Pl),
                    Cm = al_nth(1, Pl),
                    Csymord = xa_cmod_xcmsymord(Cm),
                    Cstrord = xa_cmod_xcmstrord(Cm),
                    Cbigord = xa_cmod_xcmbigord(Cm),
                    xa_air_xao_x64_par_merge(
                        ResVec,
                        al_wrap((Idx + 1)),
                        Nchunks,
                        Cmod,
                        NewId,
                        xa_rev_prepend(Cirs, IrsRev),
                        xa_par_merge_intern_map(Csymord, Syms),
                        xa_append_fast(Csymord, Symord),
                        xa_par_merge_intern_map(Cstrord, Strs),
                        xa_append_fast(Cstrord, Strord),
                        xa_par_merge_intern_map(Cbigord, Bigs),
                        xa_append_fast(Cbigord, Bigord),
                        xa_append_fast(xa_cmod_xcmquos(Cm), Quos),
                        xa_append_fast(xa_cmod_xcmdata(Cm), Data)
                    )
            end
    end.

%% Compile XAO functions sequentially for checked builds or below 32 functions, otherwise use pre-interned workers.
xa_air_xao_x64_compile_par(Funcs, ModData, FnLblMap, DataMap, Cmod, CheckP) ->
    Nfuncs = xa_list_len(Funcs),
    case (al_truthy(CheckP) orelse (Nfuncs < 32)) of
        true -> xa_be_x64_compile_mod_loop_opts(Funcs, FnLblMap, DataMap, Cmod, nil, CheckP, nil);
        false ->
            Cmodp = case (ModData =:= nil orelse ModData =:= []) of
                true -> Cmod;
                false -> xa_air_preintern_data_loop(ModData, Cmod)
            end,
            Nworkers = 8,
            Q = al_div(Nfuncs, Nworkers),
            R = al_mod(Nfuncs, Nworkers),
            Id0 = xa_cmod_xcmid(Cmodp),
            Tasks = xa_air_split_chunks_loop(
                Funcs,
                0,
                Nworkers,
                Q,
                R,
                Id0,
                10000000,
                Cmodp,
                FnLblMap,
                DataMap,
                nil,
                nil,
                nil
            ),
            ResVec = pmap_vec(fun xa_air_xao_x64_par_chunk/1, Tasks),
            NewId = (Id0 + ((Nworkers + 1) * 10000000)),
            xa_air_xao_x64_par_merge(
                ResVec,
                0,
                Nworkers,
                Cmodp,
                NewId,
                nil,
                xa_cmod_xcmsyms(Cmodp),
                xa_cmod_xcmsymord(Cmodp),
                xa_cmod_xcmstrs(Cmodp),
                xa_cmod_xcmstrord(Cmodp),
                xa_cmod_xcmbigs(Cmodp),
                xa_cmod_xcmbigord(Cmodp),
                xa_cmod_xcmquos(Cmodp),
                xa_cmod_xcmdata(Cmodp)
            )
    end.

%% Compile one x86-64 incremental module through the AIR pipeline (shared XAO frontend, optional -O2 / ACR passes,
%% AIR lowering/opt, AIR x86-64 codegen for the portable or ACR runtime) into `XAO1` text or `XAO7` binary.
% !caps: (!jit !io !try)
xa_compile_xao_air_x64_core_fmt(Forms0, Objid, Extalist, Forcehooks, Ifitems, Xao7P, XmeP) ->
    Ifm = xa_xif_pick_item_metas(Ifitems, nil),
    Unit = xa_nt_unit(Forms0, XmeP),
    Mforms = xa_expand_program_if(al_car(Unit), Ifm),
    Privmap = xa_mod_unit_privmap(al_car(Unit), Ifm, al_cdr(Unit)),
    _Pchk = xa_check_pure_syntax(Mforms),
    NoTc = xa_cli_no_typecheck_p(),
    StrictTc = case (Objid =:= "std_") of
        true -> nil;
        false -> xa_cli_strict_types_p()
    end,
    O2 = xa_cli_o2_p(),
    AcrMode = xa_cli_acr_mode(),
    PreemptP = (AcrMode =:= acr),
    Mod0a = xa_cmod_new(),
    Cflags = case (al_truthy(NoTc) orelse al_truthy(StrictTc)) of
        true -> xa_cflags_with_tc(nil, NoTc, StrictTc);
        false -> nil
    end,
    Mod0b = case (al_truthy(O2) orelse al_truthy(NoTc) orelse al_truthy(StrictTc)) of
        true -> xa_cmod_upd(Mod0a, ':o2', [O2, nil, nil, Cflags]);
        false -> Mod0a
    end,
    Mod0c = case al_truthy(PreemptP) of
        true -> xa_cmod_with_acr_preempt(Mod0b);
        false -> Mod0b
    end,
    Mod0 = xa_xao_cmod_fp_contract(xa_cmod_upd(Mod0c, ':objpfx', Objid)),
    Mod0e = xa_xao_seed_externs(Extalist, Mod0),
    Mod1a = xa_xif_scan_unit(Mforms, Objid, xa_tgx_ext_items(Ifitems), Ifm, Privmap, Mod0e),
    _Ffi = xa_ffi_validate_mod(Mod1a),
    GenRefs = xa_xao_gen_std_refs(xa_cmod_xcmfuns(Mod1a)),
    Mod1 = xa_rstl_lower_cmod(xa_xao_seed_gen_refs(GenRefs, Mod1a)),
    Mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(Mod1, nil)),
    Mod1s0 = xa_shake_mod(xa_trm_keep_impls(Mod1u), nil),
    Mod1s = case (xa_cmod_xcmfunord(Mod1s0) =:= xa_cmod_xcmfunord(Mod1u)) of
        true -> Mod1s0;
        false -> xa_check_fn_caps_mod(Mod1s0, nil)
    end,
    Mod1f = xa_infer_fixparams(Mod1s),
    Mres0 = case al_truthy(O2) of
        true -> xa_o2_mres_build(xa_cmod_xcmfunord(Mod1f), xa_cmod_xcmfuns(Mod1f), nil);
        false -> nil
    end,
    Mod1ty0 = case al_truthy(O2) of
        true -> xa_air_prep_cmod_canon_tail(Mod1f, Mres0, true);
        false -> xa_infer_types_mod(Mod1f)
    end,
    Mod1ty = xa_xao_eta_wrap_effpoly_mod(Mod1ty0),
    LocalSet = xa_build_name_set(xa_cmod_xcmfunord(Mod1ty), nil),
    Extalist1 = xa_xao_gen_ref_externs(GenRefs, LocalSet, Extalist),
    AliasMetas = xa_append_fast(Ifm, xa_ta_own_metas(Mforms, Ifm)),
    MvRetMap = xa_xao_a64_mv_ret_map(xa_tgx_ext_items(Ifitems), AliasMetas, #{}),
    ExtSigs = xa_xao_a64_ext_sigs_loop(Extalist1, LocalSet, MvRetMap, #{}),
    FnLblMapExt = xa_xao_a64_ext_lbls_loop(Extalist1, LocalSet, #{}),
    TopFn = xa_air_pick_top_fn_pfx(xa_cmod_xcmfuns(Mod1ty), FnLblMapExt, ("xa_top_" ++ Objid), 0),
    Lr = xa_air_l_lower_mod_cmod_opts(Mod1ty, TopFn, [("xao_" ++ Objid), true, ExtSigs]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    ModData = xa_air_mod_data(Hmod),
    FnLblMapLoc = xa_air_build_fn_lbl_map(Mod1ty, TopFn),
    FnLblMap0 = xa_xao_a64_overlay_map(maps:keys(FnLblMapLoc), FnLblMapLoc, FnLblMapExt),
    DataMap = xa_air_build_data_map_loop(ModData, #{}),
    Lmod0 = xa_air_opt_compile_hmod(nil, Hmod),
    Lmod = case al_truthy(AcrMode) of
        true -> xa_xao_acr_rewrite_lmod(Lmod0, Mod1ty, ExtSigs, PreemptP);
        false -> Lmod0
    end,
    VerifyIr = xa_cli_verify_ir_p(),
    _Verify = case al_truthy(VerifyIr) of
        true -> xa_air_m4b_require_verified(xa_air_verify_mod_ext_opts(Lmod, nil, ExtSigs));
        false -> true
    end,
    Lfuncs = xa_air_mod_funcs(Lmod),
    FnLblMap1 = xa_air_reg_lifted_lams_pfx_loop(Lfuncs, FnLblMap0, Objid, 0),
    FnLblMap = case al_truthy(AcrMode) of
        true -> xa_acr_all_bclo_fn_lbls(FnLblMap1);
        false -> FnLblMap1
    end,
    Cmod0b = xa_air_emit_lam_clos(Lfuncs, FnLblMap, TopFn, Mod1ty),
    FSp = xa_air_split_top_fn(Lfuncs, TopFn, xa_cmod_xcmfuns(Cmod0b), nil, nil),
    URes = xa_air_xao_x64_compile_par(al_car(FSp), ModData, FnLblMap, DataMap, Cmod0b, VerifyIr),
    UPl = case al_truthy(xa_air_err_p(URes)) of
        true -> error(al_cdr(URes));
        false -> al_cdr(URes)
    end,
    UIrs = al_nth(0, UPl),
    Cmod0c1 = xa_cmod_upd(al_nth(1, UPl), ':code', nil),
    TRes = case al_null(al_cdr(FSp)) of
        true -> xa_air_ok([nil, Cmod0c1]);
        false -> xa_air_xao_x64_compile_par(al_cdr(FSp), ModData, FnLblMap, DataMap, Cmod0c1, VerifyIr)
    end,
    TPl = case al_truthy(xa_air_err_p(TRes)) of
        true -> error(al_cdr(TRes));
        false -> al_cdr(TRes)
    end,
    TIrs = al_nth(0, TPl),
    Cmod0c = xa_cmod_upd(al_nth(1, TPl), ':code', nil),
    JtblMap = case al_truthy(PreemptP) of
        true -> xa_acr_extract_jtbls_pfx(xa_cmod_xcmdata(Cmod0c), nil, nil, #{}, (Objid ++ "xjtbl_"));
        false -> nil
    end,
    UFlat = case al_truthy(AcrMode) of
        true -> xa_air_xao_x64_flatten_irs_acr(UIrs, al_car(FSp), Cmod0c, Objid, PreemptP, JtblMap, nil, 0);
        false -> al_cons(xa_air_xao_x64_flatten_irs(UIrs, Cmod0c, nil), 0)
    end,
    BtEndLbl = (Objid ++ "xbt_end"),
    TFlat = case al_truthy(AcrMode) of
        true ->
            xa_air_xao_x64_flatten_irs_acr(
                TIrs,
                al_cdr(FSp),
                Cmod0c,
                Objid,
                PreemptP,
                JtblMap,
                xa_asm(al_car(UFlat), label(BtEndLbl)),
                al_cdr(UFlat)
            );
        false -> al_cons(xa_air_xao_x64_flatten_irs(TIrs, Cmod0c, xa_asm(al_car(UFlat), label(BtEndLbl))), 0)
    end,
    HookIr = xa_xao_opt_hooks_air_x64(LocalSet, Forcehooks),
    Initlbl = ("xa_init_" ++ Objid),
    Ipr = xa_air_xao_x64_init_ir_acr(
        Initlbl,
        true,
        Cmod0c,
        TopFn,
        FnLblMap,
        case al_truthy(AcrMode) of
            true -> al_cdr(TFlat);
            false -> 0
        end
    ),
    Mod5 = al_car(Ipr),
    InitIr = al_cdr(Ipr),
    CodeForms = lists:reverse(xa_rev_prepend(InitIr, xa_rev_prepend(HookIr, al_car(TFlat)))),
    Tres0 = case al_truthy(Xao7P) of
        true -> xa_xao_enc_text_bin(CodeForms);
        false -> xa_xao_enc_text(CodeForms)
    end,
    UtePr = xa_xao_extract_user_text_end(al_nth(2, Tres0), BtEndLbl, nil),
    UserTextEnd = al_car(UtePr),
    Tres = [al_nth(0, Tres0), al_nth(1, Tres0), al_cdr(UtePr), al_nth(3, Tres0)],
    G2 = xa_emit_data_bigslots(lists:reverse(xa_cmod_xcmbigord(Mod5)), Mod5, nil),
    G3 = xa_emit_data_quoslots(lists:reverse(xa_cmod_xcmquos(Mod5)), Mod5, G2),
    G4 = xa_emit_data_symslots(lists:reverse(xa_cmod_xcmsymord(Mod5)), Mod5, G3),
    Gres = case al_truthy(Xao7P) of
        true -> xa_xao_enc_data_bin(lists:reverse(G4));
        false -> xa_xao_enc_data(lists:reverse(G4))
    end,
    M1 = xa_emit_data_globs(lists:reverse(xa_cmod_xcmglobord(Mod5)), Mod5, nil),
    Mres = case al_truthy(Xao7P) of
        true -> xa_xao_enc_data_bin(lists:reverse(M1));
        false -> xa_xao_enc_data(lists:reverse(M1))
    end,
    C1 = xa_emit_data_symstrs(lists:reverse(xa_cmod_xcmsymord(Mod5)), Mod5, nil),
    C2 = xa_emit_data_bigstrs(lists:reverse(xa_cmod_xcmbigord(Mod5)), Mod5, C1),
    C3 = xa_emit_data_strs(lists:reverse(xa_cmod_xcmstrord(Mod5)), Mod5, C2),
    C4 = xa_rev_prepend(lists:reverse(xa_cmod_xcmdata(Mod5)), C3),
    C5 = xa_emit_data_fnclos(xa_cmod_xcmfunord(Mod5), Mod5, C4),
    Cres = case al_truthy(Xao7P) of
        true -> xa_xao_enc_data_bin(lists:reverse(C5));
        false -> xa_xao_enc_data(lists:reverse(C5))
    end,
    Expnames = xa_export_names_for(Mod5),
    xa_xao_abi_desc_emit(
        Mod5,
        Lmod,
        Xao7P,
        case al_truthy(Xao7P) of
            true -> xa_xao7_format(Objid, Initlbl, nil, Tres, Gres, Mres, Cres, Expnames, Mod5, nil, UserTextEnd);
            false -> xa_xao_format(Objid, Initlbl, Tres, Gres, Mres, Cres, Expnames, Mod5, UserTextEnd)
        end
    ).

%% Compile one x86-64 AIR module into text-format `XAO1`.
% !caps: (!jit !io !try)
xa_compile_xao_air_x64_core(Forms0, Objid, Extalist, Forcehooks, Ifitems) ->
    xa_compile_xao_air_x64_core_fmt(Forms0, Objid, Extalist, Forcehooks, Ifitems, nil, nil).

%% Compile one x86-64 AIR module into binary `XAO7`.
% !caps: (!jit !io !try)
xa_compile_xao7_air_x64_core(Forms0, Objid, Extalist, Forcehooks, Ifitems) ->
    xa_compile_xao_air_x64_core_fmt(Forms0, Objid, Extalist, Forcehooks, Ifitems, true, nil).

%% Compile the full (unshaken) portable runtime with the M4b trampolines, JIT compat bridges, and JIT symtab into
%% a linkable x86-64 `_runtime` `XAO1`/`XAO7` object (plus an `xa_init__rt_` routine if it interns literals).
xa_compile_rt_xao_air_x64_fmt(Xao7P) ->
    RtPr = xa_air_rt_full_mod_and_lbl_map("x86-64"),
    RtMod = al_car(RtPr),
    RtFnLblMap = al_cdr(RtPr),
    Fpre = xa_be_x64_fpx_preconds(RtMod),
    ProofLabels = al_put(RtFnLblMap, 'xa-fpx-runtime-preconditions', Fpre),
    Cmod0 = xa_cmod_upd(xa_cmod_new(), ':objpfx', "_rt_"),
    RtDm = xa_be_x64_build_data_map_loop(xa_air_mod_data(RtMod), #{}),
    RtRes = xa_air_xao_x64_compile_par(
        xa_air_mod_funcs(RtMod),
        xa_air_mod_data(RtMod),
        ProofLabels,
        RtDm,
        Cmod0,
        nil
    ),
    RtPl = case al_truthy(xa_air_err_p(RtRes)) of
        true -> error(al_cdr(RtRes));
        false -> al_cdr(RtRes)
    end,
    RtIrs = al_nth(0, RtPl),
    Cmod1 = xa_cmod_upd(al_nth(1, RtPl), ':code', nil),
    NeedInit = ((not al_null(xa_cmod_xcmquos(Cmod1))) orelse
        (not al_null(xa_cmod_xcmsymord(Cmod1))) orelse
        (not al_null(xa_cmod_xcmbigord(Cmod1)))),
    Ipr = case al_truthy(NeedInit) of
        true -> xa_air_xao_x64_init_ir_as("xa_init__rt_", nil, Cmod1, "", #{});
        false -> [Cmod1]
    end,
    Cmod2 = al_car(Ipr),
    InitIr = al_cdr(Ipr),
    TrampCode = xa_append_fast(xa_air_m4b_trampoline_ir(), xa_air_m4b_jit_compat_ir()),
    RtCode0 = xa_air_xao_x64_flatten_irs(RtIrs, Cmod2, xa_rev_prepend(TrampCode, nil)),
    RtCode = lists:reverse(case al_truthy(NeedInit) of
    true -> xa_rev_prepend(InitIr, RtCode0);
    false -> RtCode0
end),
    BcloRefs = maps:keys(xa_air_rt_bclo_table()),
    G2 = xa_emit_data_bigslots(lists:reverse(xa_cmod_xcmbigord(Cmod2)), Cmod2, nil),
    G3 = xa_emit_data_quoslots(lists:reverse(xa_cmod_xcmquos(Cmod2)), Cmod2, G2),
    G4 = xa_emit_data_symslots(lists:reverse(xa_cmod_xcmsymord(Cmod2)), Cmod2, G3),
    Ec1 = xa_emit_data_symstrs(lists:reverse(xa_cmod_xcmsymord(Cmod2)), Cmod2, nil),
    Ec2 = xa_emit_data_bigstrs(lists:reverse(xa_cmod_xcmbigord(Cmod2)), Cmod2, Ec1),
    Ec3 = xa_emit_data_strs(lists:reverse(xa_cmod_xcmstrord(Cmod2)), Cmod2, Ec2),
    ExtraC = lists:reverse(xa_rev_prepend(lists:reverse(xa_cmod_xcmdata(Cmod2)), Ec3)),
    RtData0 = xa_append_fast(xa_air_m4b_rt_data_opts(BcloRefs, nil), ExtraC),
    DefLbls = xa_air_m4b_collect_data_lbls(
        RtCode,
        xa_air_m4b_collect_data_lbls(RtData0, xa_lbl_put("xa_bss_base", true, nil))
    ),
    JitSyms = xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_x64(RtFnLblMap, Fpre), DefLbls, nil),
    RtData = xa_append_fast(xa_air_m4b_rt_data_opts(BcloRefs, JitSyms), ExtraC),
    Tres = case al_truthy(Xao7P) of
        true -> xa_xao_enc_text_bin(RtCode);
        false -> xa_xao_enc_text(RtCode)
    end,
    Gres = case (G4 =:= nil orelse G4 =:= []) of
        true -> [0, "", nil, nil];
        false -> case al_truthy(Xao7P) of
            true -> xa_xao_enc_data_bin(lists:reverse(G4));
            false -> xa_xao_enc_data(lists:reverse(G4))
        end
    end,
    Mres = [0, "", nil, nil],
    Cres = case al_truthy(Xao7P) of
        true -> xa_xao_enc_data_bin(RtData);
        false -> xa_xao_enc_data(RtData)
    end,
    case al_truthy(Xao7P) of
        true ->
            xa_xao7_format(
                "_runtime",
                case al_truthy(NeedInit) of
                    true -> "xa_init__rt_";
                    false -> nil
                end,
                true,
                Tres,
                Gres,
                Mres,
                Cres,
                nil,
                xa_cmod_new(),
                nil,
                0
            );
        false ->
            xa_xao_format(
                "_runtime",
                case al_truthy(NeedInit) of
                    true -> "xa_init__rt_";
                    false -> "NONE"
                end,
                Tres,
                Gres,
                Mres,
                Cres,
                nil,
                xa_cmod_new(),
                0
            )
    end.

%% Compile the x86-64 portable runtime into a `_runtime` `XAO1` text object.
xa_compile_rt_xao_air_x64() ->
    xa_compile_rt_xao_air_x64_fmt(nil).

%% Compile the x86-64 portable runtime into a `_runtime` `XAO7` binary object.
xa_compile_rt_xao7_air_x64() ->
    xa_compile_rt_xao_air_x64_fmt(true).

%% Build the bundled Linux x86-64 ACR optional runtime manifest (core scheduler, dirty I/O, epoll/uring reactor, par).
xa_xao_acr_rt_manifest() ->
    AllForms = xa_append_fast(
        xa_acr_rt_forms(),
        xa_append_fast(xa_acr_dio_forms(), xa_append_fast(xa_acr_reactor_forms(), xa_acr_par_forms()))
    ),
    AllSigs = xa_append_fast(
        xa_acr_rt_expected_sigs(),
        xa_append_fast(
            xa_acr_dio_expected_sigs(),
            xa_append_fast(xa_acr_reactor_expected_sigs(), xa_acr_par_expected_sigs())
        )
    ),
    AllAsm = xa_append_fast(xa_acr_rt_asm_ir(), xa_acr_reactor_x64_asm_ir()),
    AllRoots = xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(true)),
    AllData = xa_append_fast(
        xa_acr_rt_data_ir(),
        xa_append_fast(
            xa_acr_dio_data_ir(),
            xa_append_fast(
                xa_acr_reactor_data_ir(),
                xa_append_fast(xa_acr_par_data_ir(), xa_acr_uring_data_ir())
            )
        )
    ),
    AllDlbls = xa_append_fast(
        xa_acr_rt_data_labels(),
        xa_append_fast(
            xa_acr_dio_data_labels(),
            xa_append_fast(
                xa_acr_reactor_data_labels(),
                xa_append_fast(xa_acr_par_data_labels(), xa_acr_uring_data_labels())
            )
        )
    ),
    AllRelocs = xa_append_fast(
        xa_acr_rt_reloc_targets(),
        xa_append_fast(
            xa_acr_dio_reloc_targets(),
            xa_append_fast(xa_acr_reactor_reloc_targets(), xa_acr_par_reloc_targets())
        )
    ),
    xa_acr_mk_manifest(
        "xa_acr_xao_runtime",
        AllForms,
        AllSigs,
        nil,
        AllAsm,
        AllRoots,
        AllData,
        AllDlbls,
        AllRelocs
    ).

%% Route `rt_gc_entry`'s call from stock `rt_gc_run` to ACR's pooled `rt_acr_gc_run` (fails closed if missing).
xa_xao_acr_gc_gate(Ir, Seen, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> case al_truthy(Seen) of
            true -> lists:reverse(Acc);
            false -> error("acr-xao: rt_gc_entry call to rt_gc_run missing")
        end;
        false -> case ((al_car(Ir) =:= [9, "rt_gc_run"]) orelse (al_car(Ir) =:= ["call", "rt_gc_run"])) of
            true -> xa_xao_acr_gc_gate(al_cdr(Ir), true, al_cons([al_car(al_car(Ir)), "rt_acr_gc_run"], Acc));
            false -> xa_xao_acr_gc_gate(al_cdr(Ir), Seen, al_cons(al_car(Ir), Acc))
        end
    end.

%% Patch the quad after `(label "acr_max_frame")` in normalized ACR `.data` to `mf` (fails closed if absent).
xa_xao_acr_patch_max_frame(Xs, Mf, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> error("acr-xao: acr_max_frame missing from ACR runtime .data");
        false -> case (al_pairp(al_car(Xs)) andalso
            (al_car(al_car(Xs)) =:= 0) andalso
            (al_nth(1, al_car(Xs)) =:= "acr_max_frame")) of
            true -> case (al_pairp(al_cdr(Xs)) andalso
                al_pairp(al_car(al_cdr(Xs))) andalso
                (al_car(al_car(al_cdr(Xs))) =:= 46)) of
                true -> xa_append_fast(lists:reverse(Acc), [al_car(Xs) | al_cons([46, Mf], al_cdr(al_cdr(Xs)))]);
                false -> error("acr-xao: acr_max_frame is not followed by a quad")
            end;
            false -> xa_xao_acr_patch_max_frame(al_cdr(Xs), Mf, al_cons(al_car(Xs), Acc))
        end
    end.

%% Validate, lower, and verify the unshaken optional ACR runtime routines for `_runtime_acr` XAO compilation.
xa_xao_acr_lower_rt() ->
    Man = xa_xao_acr_rt_manifest(),
    Manifest = xa_acr_prepare_manifest(Man),
    StockRaw = al_cdr(Manifest),
    Vr = al_car(Manifest),
    case (not al_truthy(xa_acr_ok_p(Vr))) of
        true -> error(al_cdr(Vr));
        false ->
            Vv = al_cdr(Vr),
            OptData = al_nth(0, Vv),
            OptRforms = al_nth(1, Vv),
            OptSigs = al_nth(2, Vv),
            OptLbls = al_nth(3, Vv),
            AsmNorm = al_nth(4, Vv),
            DataNorm = xa_xao_acr_patch_max_frame(al_nth(5, Vv), 4096, nil),
            MergedSigs = xa_acr_merge_map(OptSigs, al_nth(2, StockRaw)),
            MergedLbls = xa_acr_merge_map(OptLbls, al_nth(3, StockRaw)),
            OptFns0 = xa_air_rt_lower_routines(OptRforms, "x86-64", MergedSigs),
            OptFns = xa_air_l_fix_effects_opts(OptFns0, true),
            _AsmOk = xa_acr_check_asm_calls(OptFns, xa_acr_man_asm_roots(Man)),
            OptLmod = xa_air_mk_mod(xa_acr_man_name(Man), OptData, OptFns, ["privileged"]),
            Ver = xa_acr_verify_mod_par(OptLmod, true),
            case al_null(al_nth(0, Ver)) of
                true -> error(("acr-xao: optional AIR verification failed: " ++ xa_be_x64_join_errs(al_nth(1, Ver))));
                false -> [OptFns, OptData, MergedLbls, AsmNorm, DataNorm]
            end
    end.

%% Compile the full portable runtime plus the full ACR green-actor runtime (scheduler, dirty I/O, reactor, par,
%% handwritten switch/poll ASM, `rt_acr_gc_run` gate, and ACR `.data`) into a linkable x86-64 `_runtime` `XAO1`/`XAO7`.
xa_compile_rt_acr_xao_air_x64_fmt(Xao7P) ->
    RtPr = xa_air_rt_full_mod_and_lbl_map("x86-64"),
    RtMod = al_car(RtPr),
    RtFnLblMap = al_cdr(RtPr),
    Fpre = xa_be_x64_fpx_preconds(RtMod),
    ProofLabels = al_put(RtFnLblMap, 'xa-fpx-runtime-preconditions', Fpre),
    AcrRt = xa_xao_acr_lower_rt(),
    OptFns = al_nth(0, AcrRt),
    OptData = al_nth(1, AcrRt),
    MergedLbls = al_nth(2, AcrRt),
    AsmNorm = al_nth(3, AcrRt),
    AcrData = al_cons([xa_op_id("align8")], al_nth(4, AcrRt)),
    Cmod0 = xa_cmod_upd(xa_cmod_new(), ':objpfx', "_rt_"),
    RtDm = xa_be_x64_build_data_map_loop(xa_air_mod_data(RtMod), #{}),
    RtRes = xa_air_xao_x64_compile_par(
        xa_air_mod_funcs(RtMod),
        xa_air_mod_data(RtMod),
        ProofLabels,
        RtDm,
        Cmod0,
        nil
    ),
    RtPl = case al_truthy(xa_air_err_p(RtRes)) of
        true -> error(al_cdr(RtRes));
        false -> al_cdr(RtRes)
    end,
    RtIrs = al_nth(0, RtPl),
    Cmod1a = xa_cmod_upd(al_nth(1, RtPl), ':code', nil),
    OptDm = xa_be_x64_build_data_map_loop(OptData, #{}),
    OptRes = xa_air_xao_x64_compile_par(OptFns, OptData, MergedLbls, OptDm, Cmod1a, nil),
    OptPl = case al_truthy(xa_air_err_p(OptRes)) of
        true -> error(al_cdr(OptRes));
        false -> al_cdr(OptRes)
    end,
    OptIrs = al_nth(0, OptPl),
    Cmod1 = xa_cmod_upd(al_nth(1, OptPl), ':code', nil),
    NeedInit = ((not al_null(xa_cmod_xcmquos(Cmod1))) orelse
        (not al_null(xa_cmod_xcmsymord(Cmod1))) orelse
        (not al_null(xa_cmod_xcmbigord(Cmod1)))),
    Ipr = case al_truthy(NeedInit) of
        true -> xa_air_xao_x64_init_ir_as("xa_init__rt_", nil, Cmod1, "", #{});
        false -> [Cmod1]
    end,
    Cmod2 = al_car(Ipr),
    InitIr = al_cdr(Ipr),
    TrampCode = xa_append_fast(xa_xao_acr_gc_gate(xa_air_m4b_trampoline_ir(), nil, nil), xa_air_m4b_jit_compat_ir()),
    RtCode0 = xa_air_xao_x64_flatten_irs(
        OptIrs,
        Cmod2,
        xa_air_xao_x64_flatten_irs(RtIrs, Cmod2, xa_rev_prepend(AsmNorm, xa_rev_prepend(TrampCode, nil)))
    ),
    RtCode = lists:reverse(case al_truthy(NeedInit) of
    true -> xa_rev_prepend(InitIr, RtCode0);
    false -> RtCode0
end),
    BcloRefs = maps:keys(xa_air_rt_bclo_table()),
    G2 = xa_emit_data_bigslots(lists:reverse(xa_cmod_xcmbigord(Cmod2)), Cmod2, nil),
    G3 = xa_emit_data_quoslots(lists:reverse(xa_cmod_xcmquos(Cmod2)), Cmod2, G2),
    G4 = xa_emit_data_symslots(lists:reverse(xa_cmod_xcmsymord(Cmod2)), Cmod2, G3),
    Ec1 = xa_emit_data_symstrs(lists:reverse(xa_cmod_xcmsymord(Cmod2)), Cmod2, nil),
    Ec2 = xa_emit_data_bigstrs(lists:reverse(xa_cmod_xcmbigord(Cmod2)), Cmod2, Ec1),
    Ec3 = xa_emit_data_strs(lists:reverse(xa_cmod_xcmstrord(Cmod2)), Cmod2, Ec2),
    ExtraC = xa_append_fast(lists:reverse(xa_rev_prepend(lists:reverse(xa_cmod_xcmdata(Cmod2)), Ec3)), AcrData),
    RtData0 = xa_append_fast(xa_air_m4b_rt_data_opts(BcloRefs, nil), ExtraC),
    DefLbls = xa_air_m4b_collect_data_lbls(
        RtCode,
        xa_air_m4b_collect_data_lbls(RtData0, xa_lbl_put("xa_bss_base", true, nil))
    ),
    JitSyms = xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_x64(RtFnLblMap, Fpre), DefLbls, nil),
    RtData = xa_append_fast(xa_air_m4b_rt_data_opts(BcloRefs, JitSyms), ExtraC),
    Tres = case al_truthy(Xao7P) of
        true -> xa_xao_enc_text_bin(RtCode);
        false -> xa_xao_enc_text(RtCode)
    end,
    Gres = case (G4 =:= nil orelse G4 =:= []) of
        true -> [0, "", nil, nil];
        false -> case al_truthy(Xao7P) of
            true -> xa_xao_enc_data_bin(lists:reverse(G4));
            false -> xa_xao_enc_data(lists:reverse(G4))
        end
    end,
    Mres = [0, "", nil, nil],
    Cres = case al_truthy(Xao7P) of
        true -> xa_xao_enc_data_bin(RtData);
        false -> xa_xao_enc_data(RtData)
    end,
    case al_truthy(Xao7P) of
        true ->
            xa_xao7_format(
                "_runtime",
                case al_truthy(NeedInit) of
                    true -> "xa_init__rt_";
                    false -> nil
                end,
                true,
                Tres,
                Gres,
                Mres,
                Cres,
                nil,
                xa_cmod_new(),
                nil,
                0
            );
        false ->
            xa_xao_format(
                "_runtime",
                case al_truthy(NeedInit) of
                    true -> "xa_init__rt_";
                    false -> "NONE"
                end,
                Tres,
                Gres,
                Mres,
                Cres,
                nil,
                xa_cmod_new(),
                0
            )
    end.

%% Compile the x86-64 ACR runtime into a `_runtime` `XAO1` text object.
xa_compile_rt_acr_xao_air_x64() ->
    xa_compile_rt_acr_xao_air_x64_fmt(nil).

%% Compile the x86-64 ACR runtime into a `_runtime` `XAO7` binary object.
xa_compile_rt_acr_xao7_air_x64() ->
    xa_compile_rt_acr_xao_air_x64_fmt(true).

%% Compile the embedded standard library into an x86-64 AIR `std_` `XAO1` object with stdlib hooks enabled.
% !caps: (!jit !io !try)
xa_compile_stdlib_xao_air_x64() ->
    xa_compile_xao_air_x64_core(xa_std_embedded_forms(), "std_", nil, true, nil).

%% Compile the embedded standard library into an x86-64 AIR `std_` `XAO7` object with stdlib hooks enabled.
% !caps: (!jit !io !try)
xa_compile_stdlib_xao7_air_x64() ->
    xa_compile_xao7_air_x64_core(xa_std_embedded_forms(), "std_", nil, true, nil).

%% Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO1`.
% !caps: (!jit !io !try)
xa_compile_xao_air_x64(Forms, Objid, Extforms) ->
    U = xa_xao_unpack_extforms(Extforms),
    xa_compile_xao_air_x64_core(Forms, Objid, al_car(U), nil, al_cdr(U)).

%% Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO7`.
% !caps: (!jit !io !try)
xa_compile_xao7_air_x64(Forms, Objid, Extforms) ->
    U = xa_xao_unpack_extforms(Extforms),
    xa_compile_xao7_air_x64_core(Forms, Objid, al_car(U), nil, al_cdr(U)).

%% Extract the bare type-parameter symbol of a generic header entry: the entry itself for a plain parameter or an
%% `!e` effect variable, and `a` for a constrained pair `(a Ord ...)` whose tail names the traits it implements.
xa_trm_hdr_tp(P) ->
    case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
        true -> al_car(P);
        false -> P
    end.

%% Drop the trait constraints from a generic header tail, keeping the bare type and effect parameters in order.
xa_trm_hdr_bare_tail(Ps, Acc) ->
    case (al_null((is_list(Ps) andalso Ps =/= [])) orelse al_truthy(xa_trmp_kw_p(al_car(Ps)))) of
        true -> lists:reverse(Acc);
        false -> xa_trm_hdr_bare_tail(al_cdr(Ps), al_cons(xa_trm_hdr_tp(al_car(Ps)), Acc))
    end.

%% Rebuild a `def` header without its trait constraints, so a walker that only needs `(name a b !e)` reads the
%% same shape whether or not the source constrained the parameters.
xa_trm_hdr_bare(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso
        is_atom(al_car(Hdr)) andalso
        al_truthy(xa_proper_list_p(Hdr))) of
        true -> al_cons(al_car(Hdr), xa_trm_hdr_bare_tail(al_cdr(Hdr), nil));
        false -> Hdr
    end.

%% Test whether a top-level form head names a function definition that can appear as an impl method.
xa_trm_def_head_p(Hn) ->
    ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")).

%% Test whether a top-level form is a `(trait ...)` declaration.
xa_trm_trait_form_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (string:lowercase(al_str(al_car(F))) =:= "trait")).

%% Test whether a top-level form is an `(impl ...)` block.
xa_trm_impl_form_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (string:lowercase(al_str(al_car(F))) =:= "impl")).

%% Test whether an `(impl ...)` block is the Wave-T11 parameterized spelling `(impl ((a Ord)) (Ord (list a)) ...)`,
%% whose first form is a constraint list rather than the `(Trait Type)` header: a constraint list's first entry is
%% itself a pair `(a Ord)`, while an unparameterized header `(Ord i64)` starts with the bare trait symbol.
xa_trm_impl_constrained_p(F) ->
    case (is_list(F) andalso F =/= []) of true -> xa_trmp_pimpl_form_p(F); false -> nil end.

%% The `(Trait Type)` header form of an `(impl ...)` block, skipping a Wave-T11 leading constraint list, or nil
%% when the block carries none.
xa_trm_impl_hdr_form(F) ->
    case al_truthy(xa_trm_impl_constrained_p(F)) of
        true -> case al_pairp(al_cdr(al_cdr(F))) of
            true -> al_nth(2, F);
            false -> nil
        end;
        false -> case al_pairp(al_cdr(F)) of
            true -> al_nth(1, F);
            false -> nil
        end
    end.

%% The method forms of an `(impl ...)` block, skipping its header and any Wave-T11 leading constraint list, so a
%% parameterized impl lowers exactly the same methods an unparameterized one does.
xa_trm_impl_method_forms(F) ->
    case al_truthy(xa_trm_impl_constrained_p(F)) of
        true -> case al_pairp(al_cdr(al_cdr(F))) of
            true -> al_cdr(al_cdr(al_cdr(F)));
            false -> nil
        end;
        false -> case al_pairp(al_cdr(F)) of
            true -> al_cdr(al_cdr(F));
            false -> nil
        end
    end.

%% Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
xa_trm_super_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= ":super")).

%% Trait body entries with every `:super <spec>` pair removed, so method collection never reads a supertrait
%% specification as a method signature.
xa_trm_trait_members(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_trm_super_kw_p(al_car(Ms))) of
            true -> xa_trm_trait_members(
                case al_pairp(al_cdr(Ms)) of
                    true -> al_cdr(al_cdr(Ms));
                    false -> nil
                end,
                Acc
            );
            false -> xa_trm_trait_members(al_cdr(Ms), al_cons(al_car(Ms), Acc))
        end
    end.

%% Supertrait names declared by the `:super <spec>` entries of a trait body (`(Eq a)` contributes `eq`), which a
%% sibling unit using the trait needs the interface of just as much as the trait's own name.
xa_trm_trait_super_names(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false -> case al_truthy(xa_trm_super_kw_p(al_car(Ms))) of
            true -> Sp = case al_pairp(al_cdr(Ms)) of
                true -> al_nth(1, Ms);
                false -> nil
            end,
            xa_trm_trait_super_names(
                case al_pairp(al_cdr(Ms)) of
                    true -> al_cdr(al_cdr(Ms));
                    false -> nil
                end,
                xa_trmp_super_spec_names(Sp, Acc)
            );
            false -> xa_trm_trait_super_names(al_cdr(Ms), Acc)
        end
    end.

%% The method name one trait body entry introduces: a bare signature `(cmp ((x a)) -> i64)` or generic
%% `((cmp b) ...)` names it directly, and a Wave-T11 default method `(def lt ((x a)) -> bool ...)` names it
%% through its definition header, never through the `def` keyword itself. A trait body may not use the private
%% `def-` or `defun-local` heads (`xa-tr-trait-def-head-p`), so such an entry is not read as a default method
%% here either: the trait validator rejects the whole declaration.
xa_trm_trait_member_name(M) ->
    case al_null((is_list(M) andalso M =/= [])) of
        true -> nil;
        false -> case al_null(is_atom(al_car(M))) of
            true -> case (al_pairp(al_car(M)) andalso
                is_atom(al_car(al_car(M))) andalso
                (not al_null(al_car(al_car(M))))) of
                true -> al_car(al_car(M));
                false -> nil
            end;
            false -> case al_null(al_car(M)) of
                true -> nil;
                false -> case al_truthy(xa_trmp_assoc_entry_p(M)) of
                    true -> case (al_pairp(al_cdr(M)) andalso is_atom(al_nth(1, M))) of
                        true -> al_nth(1, M);
                        false -> nil
                    end;
                    false -> case (al_truthy(xa_tr_trait_def_head_p(string:lowercase(al_str(al_car(M))))) andalso
                        al_pairp(al_cdr(M))) of
                        true -> H = al_nth(1, M),
                        case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
                            true -> H;
                            false -> case ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H)) andalso (not al_null(al_car(H)))) of
                                true -> al_car(H);
                                false -> nil
                            end
                        end;
                        false -> al_car(M)
                    end
                end
            end
        end
    end.

%% Build the lowered global name `__xat_impl_<trait>_<type>_<method>` of one impl method: exactly the name Pass A
%% gives the helper (`xa-tr-impl-name`, z-encoded components), so the interface stub a sibling unit links against
%% is the very symbol the unit defines and the `__xa_impl_meta` record names.
xa_trm_impl_fn_name(Trait, Type, Method) ->
    xa_tr_impl_name(Trait, Type, Method).

%% Test whether a name is a lowered impl method, the form tree shaking has to keep reachable from constrained
%% generics and trait calls even when only a dispatch site names it.
xa_trm_impl_fn_p(Nm) ->
    (is_list(Nm) andalso (al_len(Nm) >= 11) andalso (al_sub(Nm, 0, 11) =:= "__xat_impl_")).

%% Lowercased `(trait . type)` names of an `(impl (Ord i64) ...)` header, or nil when the header is malformed;
%% a parameterized impl type `(list a)` contributes its head name, exactly as the lowering contract spells it,
%% and a Wave-T11 leading constraint list `((a Ord))` is skipped before the header is read.
xa_trm_impl_head(F) ->
    H = xa_trm_impl_hdr_form(F),
    case ((is_list(H) andalso H =/= []) andalso al_pairp(al_cdr(H))) of
        true ->
            Tr = al_car(H),
            Ty0 = al_nth(1, H),
            Ty = case (is_list(Ty0) andalso Ty0 =/= []) of
                true -> al_car(Ty0);
                false -> Ty0
            end,
            case (is_atom(Tr) andalso
                (not (Tr =:= nil orelse Tr =:= [])) andalso
                is_atom(Ty) andalso
                (not (Ty =:= nil orelse Ty =:= []))) of
                true -> al_cons(string:lowercase(al_str(Tr)), string:lowercase(al_str(Ty)));
                false -> nil
            end;
        false -> nil
    end.

%% Rewrite one impl method into a top-level definition of its lowered name, keeping the original definition head
%% (so a `def-` method stays module-private), the generic header tail, parameter list, return type, effects and
%% body; a malformed method yields nil so the unit's own compile diagnoses it.
xa_trm_lower_method(M, Trait, Type) ->
    case ((is_list(M) andalso M =/= []) andalso
        is_atom(al_car(M)) andalso
        al_truthy(xa_proper_list_p(M)) andalso
        al_pairp(al_cdr(M)) andalso
        al_pairp(al_cdr(al_cdr(M))) andalso
        al_truthy(xa_trm_def_head_p(string:lowercase(al_str(al_car(M)))))) of
        true ->
            Hdr = al_nth(1, M),
            Nm = xa_def_hdr_name(Hdr),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false ->
                    Lname = al_sym(xa_trm_impl_fn_name(Trait, Type, string:lowercase(al_str(Nm)))),
                    Nhdr = case (is_list(Hdr) andalso Hdr =/= []) of
                        true -> al_cons(Lname, al_cdr(Hdr));
                        false -> Lname
                    end,
                    [al_car(M) | al_cons(Nhdr, al_cdr(al_cdr(M)))]
            end;
        false -> nil
    end.

%% Lower every method of one `(impl ...)` block.
xa_trm_lower_impl_methods(Ms, Trait, Type, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Lw = xa_trm_lower_method(al_car(Ms), Trait, Type),
            xa_trm_lower_impl_methods(
                al_cdr(Ms),
                Trait,
                Type,
                case (Lw =:= nil orelse Lw =:= []) of
                    true -> Acc;
                    false -> al_cons(Lw, Acc)
                end
            )
    end.

%% Lower every `(impl ...)` block of a top-level form list to its `def` methods, in source order.
xa_trm_lower_impls(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            xa_trm_lower_impls(
                al_cdr(Forms),
                case al_null(xa_trm_impl_form_p(F)) of
                    true -> Acc;
                    false -> case al_truthy(xa_trmp_iface_mp_impl_p(F)) of
                        true -> xa_rev_prepend(xa_trmp_iface_lower_impl(F), Acc);
                        false -> Hd = xa_trm_impl_head(F),
                        case (Hd =:= nil orelse Hd =:= []) of
                            true -> Acc;
                            false ->
                                xa_rev_prepend(
                                    xa_trm_lower_impl_methods(xa_trm_impl_method_forms(F), al_car(Hd), al_cdr(Hd), nil),
                                    Acc
                                )
                        end
                    end
                end
            )
    end.

%% Collect the method names a `(trait ...)` declaration introduces, so they become interface triggers. Wave-T11
%% `:super <spec>` entries contribute no method, and a default `(def lt ...)` method contributes `lt`.
xa_trm_trait_method_names(Ms, Acc) ->
    Mems = xa_trm_trait_members(Ms, nil),
    xa_trm_trait_method_names_loop(Mems, Acc).

%% Fold the method names of already `:super`-filtered trait body entries onto `acc`.
xa_trm_trait_method_names_loop(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            Nm = xa_trm_trait_member_name(al_car(Ms)),
            xa_trm_trait_method_names_loop(
                al_cdr(Ms),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_cons(string:lowercase(al_str(Nm)), Acc)
                end
            )
    end.

%% Collect XIF1 trigger names from every `(trait ...)` and `(impl ...)` form of a unit: the trait name, each
%% Wave-T11 `:super` supertrait name, each trait method name (default methods included) and each impl's trait
%% and type name, so a sibling unit that mentions any of them pulls this module's interface and its lowered
%% impl signatures.
xa_trm_form_triggers(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case al_truthy(xa_trm_trait_form_p(F)) of
                true -> Hdr = case al_pairp(al_cdr(F)) of
                    true -> al_nth(1, F);
                    false -> nil
                end,
                Tn = case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
                    true -> Hdr;
                    false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
                        is_atom(al_car(Hdr)) andalso
                        (not al_null(al_car(Hdr)))) of
                        true -> al_car(Hdr);
                        false -> nil
                    end
                end,
                Acc1 = case (Tn =:= nil orelse Tn =:= []) of
                    true -> Acc;
                    false -> al_cons(string:lowercase(al_str(Tn)), Acc)
                end,
                Acc2 = xa_trm_trait_super_names(al_cdr(al_cdr(F)), Acc1),
                xa_trm_form_triggers(al_cdr(Forms), xa_trm_trait_method_names(al_cdr(al_cdr(F)), Acc2));
                false -> case al_truthy(xa_trm_impl_form_p(F)) of
                    true -> Hd = xa_trm_impl_head(F),
                    xa_trm_form_triggers(
                        al_cdr(Forms),
                        xa_trmp_iface_impl_trigs(
                            F,
                            case (Hd =:= nil orelse Hd =:= []) of
                                true -> Acc;
                                false -> [al_car(Hd) | al_cons(al_cdr(Hd), Acc)]
                            end
                        )
                    );
                    false -> xa_trm_form_triggers(al_cdr(Forms), Acc)
                end
            end
    end.

%% Keep only the lowered impl methods of a name list, the tree-shaking roots a trait call or constrained generic
%% can reach through a dispatch site no reachability scan can name.
xa_trm_impl_roots(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_trm_impl_roots(
                al_cdr(Names),
                case al_truthy(xa_trm_impl_fn_p(al_car(Names))) of
                    true -> al_cons(al_car(Names), Acc);
                    false -> Acc
                end
            )
    end.

%% Extend a module's explicit `(export ...)` roots with its lowered impl methods, so `--shake` with an export list
%% never drops an impl a constrained generic or trait call still selects. A module without an explicit export list
%% is left alone: its roots are computed from the public (or user) functions, which already cover the impls.
xa_trm_keep_impls(Mod) ->
    Exps = xa_cmod_xcmexports(Mod),
    case (Exps =:= nil orelse Exps =:= []) of
        true -> Mod;
        false ->
            Impls = xa_trm_impl_roots(xa_cmod_xcmfunord(Mod), nil),
            case (Impls =:= nil orelse Impls =:= []) of
                true -> Mod;
                false -> xa_cmod_with_v(Mod, al_put(al_cdr(al_cdr(al_cdr(Mod))), 16, xa_append_fast(Exps, Impls)))
            end
    end.

%% Public shake roots of a module plus every lowered impl method it defines, private (`def-`) impls included.
xa_trm_pub_impl_roots(Mod) ->
    xa_append_fast(
        xa_shake_collect_pub(xa_cmod_xcmfunord(Mod), xa_cmod_xcmlocals(Mod), nil),
        xa_trm_impl_roots(xa_cmod_xcmfunord(Mod), nil)
    ).

%% Check whether a form's head symbol (case-insensitively) matches one of the names in `names`.
xa_xif_head_in_p(F, Names) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
        true ->
            Hn = string:lowercase(al_str(al_car(F))),
            xa_xif_name_in_p(Hn, Names);
        false -> nil
    end.

%% Linear membership test for a lowercased string in a list of head names.
xa_xif_name_in_p(Hn, Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case (Hn =:= al_car(Names)) of
            true -> true;
            false -> xa_xif_name_in_p(Hn, al_cdr(Names))
        end
    end.

%% Filter a list of top-level forms down to those whose head symbol appears in `names`.
xa_xif_pick(Forms, Names, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_xif_pick(
                al_cdr(Forms),
                Names,
                case al_truthy(xa_xif_head_in_p(al_car(Forms), Names)) of
                    true -> al_cons(al_car(Forms), Acc);
                    false -> Acc
                end
            )
    end.

%% Strip refinement predicates from typed parameter specs, keeping only `(param type)` or bare param names for XIF stubs.
xa_xif_strip_params(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xa_xif_strip_params(
                al_cdr(Ps),
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P), al_nth(1, P)];
                    false -> P
                end, Acc)
            )
    end.

%% Test whether a parameter-list entry is the `&rest` marker, which names no parameter of its own: the spec after
%% it (bare `xs` or typed `(xs (list T))`) is the one bound parameter the tail contributes.
xa_xif_rest_marker_p(P) ->
    (is_atom(P) andalso
        (not (P =:= nil orelse P =:= [])) andalso
        (string:lowercase(al_str(P)) =:= "&rest")).

%% Count the parameters an XIF1 `S` line declares, skipping `&rest` markers so a typed `&rest (xs (list T))` tail
%% is counted once, as the definition itself binds it.
xa_xif_param_count(Ps, N) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> N;
        false -> case al_truthy(xa_xif_rest_marker_p(al_car(Ps))) of
            true -> xa_xif_param_count(al_cdr(Ps), N);
            false -> xa_xif_param_count(al_cdr(Ps), (N + 1))
        end
    end.

%% Test syntactically whether any parameter in `ps` carries a type annotation `(param type ...)`.
xa_xif_params_typed_p(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_pairp(al_car(Ps)) of
            true -> true;
            false -> xa_xif_params_typed_p(al_cdr(Ps))
        end
    end.

%% True for the head of a Wave-T9B/T21 length-indexed packed vector type (`(f64-vec N)` .. `(u8-vec N)`), including
%% its `!`-unique and `&`-borrowed spellings. The plain `(vec T N)` form is headed by `vec`.
xa_xif_lenvec_head_p(Hs) ->
    ((Hs =:= "f64-vec") orelse
        (Hs =:= "i64-vec") orelse
        (Hs =:= "f32-vec") orelse
        (Hs =:= "i32-vec") orelse
        (Hs =:= "u8-vec") orelse
        (Hs =:= "!f64-vec") orelse
        (Hs =:= "!i64-vec") orelse
        (Hs =:= "!f32-vec") orelse
        (Hs =:= "!i32-vec") orelse
        (Hs =:= "!u8-vec") orelse
        (Hs =:= "&f64-vec") orelse
        (Hs =:= "&i64-vec") orelse
        (Hs =:= "&f32-vec") orelse
        (Hs =:= "&i32-vec") orelse
        (Hs =:= "&u8-vec")).

%% True for a fixed literal or compound linear length index inside a type application, never a refinement predicate,
%% so `-> (f64-vec 16)` and `-> (f64-vec (+ N 1))` survive an XIF1 round trip with their length intact.
xa_xif_len_index_p(X) ->
    case (is_number(X) andalso al_null(is_float(X)) andalso (X >= 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of
                true ->
                    case al_truthy(xa_proper_list_p(X)) of
                        true ->
                            case is_atom(al_car(X)) of
                                true ->
                                    case (not al_null(al_car(X))) of
                                        true ->
                                            begin
                                                Op = al_str(al_car(X)),
                                                (((Op =:= "+") orelse (Op =:= "-") orelse (Op =:= "*")) andalso
                                                    al_pairp(al_cdr(X)) andalso
                                                    al_pairp(al_cdr(al_cdr(X))))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when a 2-element return annotation is a packed length-indexed vector `(f64-vec len)` rather than a refinement.
xa_xif_lenvec_ret_p(Rawret) ->
    case (is_list(Rawret) andalso Rawret =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(Rawret)) of
                true ->
                    case al_pairp(al_cdr(Rawret)) of
                        true ->
                            case al_null(al_cdr(al_cdr(Rawret))) of
                                true ->
                                    case is_atom(al_car(Rawret)) of
                                        true ->
                                            case (not al_null(al_car(Rawret))) of
                                                true ->
                                                    case al_truthy(xa_xif_lenvec_head_p(string:lowercase(al_str(al_car(Rawret))))) of
                                                        true ->
                                                            case (not al_pairp(al_nth(1, Rawret))) of
                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                _ ->
                                                                    xa_xif_len_index_p(al_nth(1, Rawret))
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
    end.

%% Syntactically strip a `(Type (pred ...))` return refinement without validating unknown sibling type names.
%% `(or ...)` joins the compound type heads that are never a refinement, so a union return type survives the
%% round trip; `(pid M)` needs no entry because its module argument is a bare symbol, and adding one would stop
%% a genuine `(pid (not (null result)))` refinement from being stripped. A nested union argument
%% (`(list (or i64 str))`, `(pid (or i64 str))`) is a type too: `or` heads both a union and a refinement
%% predicate, and only the predicate mentions `result`. A length-indexed `(f64-vec 16)` or `(f64-vec (+ N 1))` is a
%% type as well: its argument is a length index, so it is never read as a refinement, while a genuine refinement on
%% such a return (`((f64-vec (+ N 1)) (pred result))`) still strips to `(f64-vec (+ N 1))`.
xa_xif_strip_ret_ref(Rawret, Fntpset) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xa_proper_list_p(Rawret)) andalso
        al_pairp(al_cdr(Rawret)) andalso
        al_null(al_cdr(al_cdr(Rawret))) andalso
        al_pairp(al_nth(1, Rawret)) andalso
        al_null(xa_xif_lenvec_ret_p(Rawret))) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_nth(1, Rawret),
            ResIsTp = ((not (Fntpset =:= nil orelse Fntpset =:= [])) andalso
                (not al_null(xa_sb_has_p("result", Fntpset)))),
            MentRes = case (ResIsTp =:= nil orelse ResIsTp =:= []) of
                true ->
                    xa_ret_mentions_result_p(P0);
                false -> nil
            end,
            case (is_atom(T0) andalso
                ((string:lowercase(al_str(T0)) =:= "values") orelse
                    (string:lowercase(al_str(T0)) =:= "fn") orelse
                    (string:lowercase(al_str(T0)) =:= "struct") orelse
                    (string:lowercase(al_str(T0)) =:= "?") orelse
                    (string:lowercase(al_str(T0)) =:= "or") orelse
                    (string:lowercase(al_str(T0)) =:= "tuple") orelse
                    (string:lowercase(al_str(T0)) =:= "future") orelse
                    (string:lowercase(al_str(T0)) =:= "record") orelse
                    (string:lowercase(al_str(T0)) =:= "!record"))) of
                true -> Rawret;
                false -> case al_truthy(xa_xif_union_type_arg_p(P0, MentRes)) of
                    true -> Rawret;
                    false -> case (al_truthy(MentRes) orelse al_truthy(xa_ret_pred_head_p(P0))) of
                        true -> T0;
                        false -> Rawret
                    end
                end
            end;
        false -> Rawret
    end.

%% True when the second item of a 2-element return spec is a closed union type argument rather than a
%% refinement predicate, so `-> (list (or i64 str))` keeps its element type through an XIF1 stub.
xa_xif_union_type_arg_p(P0, MentRes) ->
    ((MentRes =:= nil orelse MentRes =:= []) andalso
        (is_list(P0) andalso P0 =/= []) andalso
        is_atom(al_car(P0)) andalso
        (string:lowercase(al_str(al_car(P0))) =:= "or")).

%% Build an AVL set of lowercase type-parameter names from a generic function header tail, skipping `!e` effect
%% vars and reading the bare parameter out of a Wave-T9C constrained pair `(a Ord ...)`.
xa_xif_hdr_tpset(Ps, Acc) ->
    case (al_null((is_list(Ps) andalso Ps =/= [])) orelse al_truthy(xa_trmp_kw_p(al_car(Ps)))) of
        true -> Acc;
        false ->
            P = xa_trm_hdr_tp(al_car(Ps)),
            case (is_atom(P) andalso al_null(xa_sym_bang_p(P))) of
                true -> xa_xif_hdr_tpset(al_cdr(Ps), xa_avl_put(string:lowercase(al_str(P)), true, Acc));
                false -> xa_xif_hdr_tpset(al_cdr(Ps), Acc)
            end
    end.

%% Test whether a generic function header tail declares any `!e` effect variable (a constrained `(a Ord)` pair
%% never is one: effect parameters carry no trait constraints).
xa_xif_hdr_has_effvar_p(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_sym_bang_p(xa_trm_hdr_tp(al_car(Ps)))) of
            true -> true;
            false -> xa_xif_hdr_has_effvar_p(al_cdr(Ps))
        end
    end.

%% Test whether a raw type worklist contains any effect-annotated `(fn (arg...) ret !caps)` form.
xa_xif_raw_has_fn_eff_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(X) andalso X =/= []) andalso
                is_atom(al_car(X)) andalso
                (string:lowercase(al_str(al_car(X))) =:= "fn") andalso
                al_pairp(al_cdr(X)) andalso
                al_pairp(al_cdr(al_cdr(X))) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(X)))) andalso
                al_truthy(begin
                    Ef = al_nth(3, X),
                    case xa_sym_bang_p(Ef) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (is_list(Ef) andalso Ef =/= []) of true -> xa_sym_bang_p(al_car(Ef)); false -> nil end
                    end
                end)) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_xif_raw_has_fn_eff_p([al_car(X) | al_cons(al_cdr(X), Rem)]);
                    false -> xa_xif_raw_has_fn_eff_p(Rem)
                end
            end
    end.

%% Map backslash, LF, and CR to single-line XIF1 escapes so S-expression payloads never break line framing.
xa_xif_esc_line_rep(C) ->
    case (C =:= 92) of
        true -> "\\\\";
        false -> case (C =:= 10) of
            true -> "\\n";
            false -> case (C =:= 13) of
                true -> "\\r";
                false -> nil
            end
        end
    end.

%% Iteratively escape backslash, LF, and CR bytes in a formatted XIF1 line payload.
xa_xif_esc_line_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true -> xa_join_rev(al_cons(al_sub(S, Start, N), Acc));
        false ->
            R = xa_xif_esc_line_rep(al_at(S, I)),
            case (R =:= nil orelse R =:= []) of
                true -> xa_xif_esc_line_loop(S, (I + 1), N, Start, Acc);
                false -> xa_xif_esc_line_loop(S, (I + 1), N, (I + 1), [R | al_cons(al_sub(S, Start, I), Acc)])
            end
    end.

%% Escape backslash, LF, and CR in an XIF1 `M` or `S` S-expression payload to preserve single-line framing.
xa_xif_esc_line(S) ->
    xa_xif_esc_line_loop(S, 0, al_len(S), 0, nil).

%% Return the last element of a non-empty list, or `nil` if empty.
xa_xif_last_form(Xs) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> xa_xif_last_form(al_cdr(Xs))
        end
    end.

%% Build a list of `n` `'any` type symbols for synthesizing an untyped `(values any ...)` XIF1 return stub.
xa_xif_mk_anys(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_xif_mk_anys((N - 1), al_cons(any, Acc))
    end.

%% Explicit-stack tail-recursive walker inferring a static multi-value return count (> 1) from tail expressions, or 1.
xa_xif_body_mv_count_stk(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> 1;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(E))),
                    Args = al_cdr(E),
                    case (Hn =:= "values") of
                        true -> N = xa_list_len(Args),
                        case (N > 1) of
                            true -> N;
                            false -> xa_xif_body_mv_count_stk(Rem)
                        end;
                        false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena")) of
                            true -> Laste = xa_xif_last_form(Args),
                            xa_xif_body_mv_count_stk(
                                case (Laste =:= nil orelse Laste =:= []) of
                                    true -> Rem;
                                    false -> al_cons(Laste, Rem)
                                end
                            );
                            false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                true -> Laste_1 = case al_pairp(al_cdr(Args)) of
                                    true -> xa_xif_last_form(al_cdr(Args));
                                    false -> nil
                                end,
                                xa_xif_body_mv_count_stk(
                                    case (Laste_1 =:= nil orelse Laste_1 =:= []) of
                                        true -> Rem;
                                        false -> al_cons(Laste_1, Rem)
                                    end
                                );
                                false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                    true -> Laste_2 = case (al_pairp(al_cdr(Args)) andalso al_pairp(al_cdr(al_cdr(Args)))) of
                                        true -> xa_xif_last_form(al_cdr(al_cdr(Args)));
                                        false -> nil
                                    end,
                                    xa_xif_body_mv_count_stk(
                                        case (Laste_2 =:= nil orelse Laste_2 =:= []) of
                                            true -> Rem;
                                            false -> al_cons(Laste_2, Rem)
                                        end
                                    );
                                    false -> case (Hn =:= "if") of
                                        true -> S1 = case al_pairp(al_cdr(al_cdr(Args))) of
                                            true -> al_cons(al_nth(2, Args), Rem);
                                            false -> Rem
                                        end,
                                        S2 = case al_pairp(al_cdr(Args)) of
                                            true -> al_cons(al_nth(1, Args), S1);
                                            false -> S1
                                        end,
                                        xa_xif_body_mv_count_stk(S2);
                                        false -> xa_xif_body_mv_count_stk(Rem)
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_xif_body_mv_count_stk(Rem)
            end
    end.

%% Infer a static multi-value return count (> 1) from an untyped function body's tail expression, or 1 if scalar/unknown.
xa_xif_body_mv_count(Body) ->
    E = xa_xif_last_form(Body),
    case (E =:= nil orelse E =:= []) of
        true -> 1;
        false -> xa_xif_body_mv_count_stk([E])
    end.

%% Canonicalizes one compound linear length AST via `xa-vlin-parse` and `xa-vlin-fmt-user` into grammar-valid user AST.
xa_xif_canon_vlin_slot(Expr) ->
    Slot = xa_vlin_parse(Expr),
    Txt = xa_vlin_fmt_user(Slot),
    Fs = xa_std_parse_lisp(Txt),
    case (is_list(Fs) andalso Fs =/= []) of
        true -> al_car(Fs);
        false -> Expr
    end.

%% Canonicalizes compound linear lengths across a list of raw type expressions, keeping non-tail recursion mutual.
xa_xif_canon_vlin_list(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_xif_canon_vlin_list(al_cdr(Xs), al_cons(xa_xif_canon_vlin_raw1(al_car(Xs)), Acc))
    end.

%% Canonicalizes compound linear lengths in structural record items, rejecting direct compound field lengths with C9.
xa_xif_canon_vlin_rec(Items, Acc) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Items)) andalso
            (not al_null(al_car(Items))) andalso
            (string:lowercase(al_str(al_car(Items))) =:= "&open")) of
            true -> xa_append_fast(lists:reverse(Acc), Items);
            false -> It = al_car(Items),
            case al_null(case (is_list(It) andalso It =/= []) of
                true ->
                    case al_truthy(xa_proper_list_p(It)) of true -> al_pairp(al_cdr(It)); false -> nil end;
                false -> nil
            end) of
                true -> xa_xif_canon_vlin_rec(al_cdr(Items), al_cons(It, Acc));
                false -> case al_pairp(al_cdr(al_cdr(It))) of
                    true -> Fty = al_nth(2, It),
                    Bad = xa_xao_t21_direct_vlin_len(Fty),
                    case (not (Bad =:= nil orelse Bad =:= [])) of
                        true -> error(("Type error: record field length " ++ (xa_std_format_sexp(Bad) ++ " must be a length variable or a literal")));
                        false ->
                            xa_xif_canon_vlin_rec(
                                al_cdr(Items),
                                al_cons([al_nth(0, It), al_nth(1, It), xa_xif_canon_vlin_raw1(Fty)], Acc)
                            )
                    end;
                    false -> Fty_1 = al_nth(1, It),
                    Bad_1 = xa_xao_t21_direct_vlin_len(Fty_1),
                    case (not (Bad_1 =:= nil orelse Bad_1 =:= [])) of
                        true -> error(("Type error: record field length " ++ (xa_std_format_sexp(Bad_1) ++ " must be a length variable or a literal")));
                        false -> xa_xif_canon_vlin_rec(al_cdr(Items), al_cons([al_nth(0, It), xa_xif_canon_vlin_raw1(Fty_1)], Acc))
                    end
                end
            end
        end
    end.

%% Canonicalizes compound linear lengths inside associated-type RHS items of a `(dyn (Trait ...))` spec.
xa_xif_canon_vlin_dyn(Items, Acc) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Items)) andalso
            al_truthy(xa_proper_list_p(al_car(Items))) andalso
            (xa_list_len(al_car(Items)) =:= 3) andalso
            is_atom(al_car(al_car(Items))) andalso
            (al_str(al_car(al_car(Items))) =:= "=")) of
            true -> xa_xif_canon_vlin_dyn(
                al_cdr(Items),
                al_cons([
                    al_nth(0, al_car(Items)),
                    al_nth(1, al_car(Items)),
                    xa_xif_canon_vlin_raw1(al_nth(2, al_car(Items)))
                ], Acc)
            );
            false -> xa_xif_canon_vlin_dyn(al_cdr(Items), al_cons(al_car(Items), Acc))
        end
    end.

%% Canonicalizes compound linear lengths inside a raw type expression into user-facing grammar-valid AST.
xa_xif_canon_vlin_raw(Ty) ->
    case al_null(case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case al_truthy(xa_proper_list_p(Ty)) of
                true ->
                    (is_atom(al_car(Ty)) andalso (not al_null(al_car(Ty))));
                false -> nil
            end;
        false -> nil
    end) of
        true -> Ty;
        false ->
            Hs = string:lowercase(al_str(al_car(Ty))),
            case (Hs =:= "quote") of
                true -> Ty;
                false -> case (al_truthy(xa_xao_t21_vec_head_p(Hs)) andalso (xa_list_len(Ty) =:= 3)) of
                    true -> Et = xa_xif_canon_vlin_raw1(al_nth(1, Ty)),
                    L0 = al_nth(2, Ty),
                    [
                        al_car(Ty),
                        Et,
                        case (is_list(L0) andalso L0 =/= []) of
                            true -> xa_xif_canon_vlin_slot(L0);
                            false -> L0
                        end
                    ];
                    false -> case (al_truthy(xa_xao_t21_lenvec_head_p(Hs)) andalso (xa_list_len(Ty) =:= 2)) of
                        true -> L0_1 = al_nth(1, Ty),
                        [
                            al_car(Ty),
                            case (is_list(L0_1) andalso L0_1 =/= []) of
                                true -> xa_xif_canon_vlin_slot(L0_1);
                                false -> L0_1
                            end
                        ];
                        false -> case al_truthy(xa_xao_t21_rec_head_p(Hs)) of
                            true -> al_cons(al_car(Ty), xa_xif_canon_vlin_rec(al_cdr(Ty), nil));
                            false -> case ((Hs =:= "fn") andalso al_pairp(al_cdr(Ty)) andalso al_pairp(al_cdr(al_cdr(Ty)))) of
                                true -> Ps = case al_truthy(xa_proper_list_p(al_nth(1, Ty))) of
                                    true -> xa_xif_canon_vlin_list(al_nth(1, Ty), nil);
                                    false -> al_nth(1, Ty)
                                end,
                                Rt = xa_xif_canon_vlin_raw1(al_nth(2, Ty)),
                                [al_car(Ty) | [Ps | al_cons(Rt, al_cdr(al_cdr(al_cdr(Ty))))]];
                                false -> case ((Hs =:= "dyn") andalso al_pairp(al_cdr(Ty)) andalso al_pairp(al_nth(1, Ty))) of
                                    true -> [al_car(Ty), al_cons(al_car(al_nth(1, Ty)), xa_xif_canon_vlin_dyn(al_cdr(al_nth(1, Ty)), nil))];
                                    false -> al_cons(al_car(Ty), xa_xif_canon_vlin_list(al_cdr(Ty), nil))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Mutual-recursion indirection for `xa-xif-canon-vlin-raw` to preserve Stage-0 zero direct non-tail recursion.
xa_xif_canon_vlin_raw1(Ty) ->
    xa_xif_canon_vlin_raw(Ty).

%% Canonicalizes compound linear lengths in the type annotations of a stub parameter list.
xa_xif_canon_vlin_params(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            (not is_list(al_nth(1, al_car(Ps))))) of
            true -> xa_xif_canon_vlin_params(
                al_cdr(Ps),
                al_cons([al_car(al_car(Ps)) | al_cons(xa_xif_canon_vlin_raw(al_nth(1, al_car(Ps))), al_cdr(al_cdr(al_car(Ps))))], Acc)
            );
            false -> xa_xif_canon_vlin_params(al_cdr(Ps), al_cons(al_car(Ps), Acc))
        end
    end.

%% Canonicalizes raw variant field types `(vname ft1 ...)` of a `__xa_data_meta` `rawvars` list.
xa_xif_canon_vlin_rawvars(Rvs, Acc) ->
    case al_null((is_list(Rvs) andalso Rvs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Rvs),
            xa_xif_canon_vlin_rawvars(
                al_cdr(Rvs),
                al_cons(case ((is_list(V) andalso V =/= []) andalso al_pairp(al_cdr(V))) of
                    true -> al_cons(al_car(V), xa_xif_canon_vlin_list(al_cdr(V), nil));
                    false -> V
                end, Acc)
            )
    end.

%% Canonicalizes compound linear lengths in published `__xa_type_meta`, `__xa_struct_meta`, `__xa_data_meta` and `__xa_newtype_meta` records.
xa_xif_canon_vlin_metas(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(Ms),
            Mh = case ((is_list(M) andalso M =/= []) andalso is_atom(al_car(M))) of
                true -> string:lowercase(al_str(al_car(M)));
                false -> ""
            end,
            Ml = case (is_list(M) andalso M =/= []) of
                true -> xa_list_len(M);
                false -> 0
            end,
            Nm = case ((Mh =:= "__xa_type_meta") andalso (Ml >= 5)) of
                true -> B1 = xa_xif_canon_vlin_raw(al_nth(4, M)),
                case (Ml =:= 6) of
                    true ->
                        Mk = al_nth(5, M),
                        Mk1 = case ((is_list(Mk) andalso Mk =/= []) andalso
                            is_atom(al_car(Mk)) andalso
                            (string:lowercase(al_str(al_car(Mk))) =:= "ctr") andalso
                            al_pairp(al_cdr(Mk))) of
                            true -> [al_car(Mk), xa_xif_canon_vlin_raw(al_nth(1, Mk))];
                            false -> Mk
                        end,
                        [al_nth(0, M), al_nth(1, M), al_nth(2, M), al_nth(3, M), B1, Mk1];
                    false -> [al_nth(0, M), al_nth(1, M), al_nth(2, M), al_nth(3, M), B1]
                end;
                false -> case ((Mh =:= "__xa_struct_meta") andalso (Ml =:= 7)) of
                    true -> [
                        al_nth(0, M),
                        al_nth(1, M),
                        al_nth(2, M),
                        al_nth(3, M),
                        al_nth(4, M),
                        xa_xif_canon_vlin_list(al_nth(5, M), nil),
                        al_nth(6, M)
                    ];
                    false -> case ((Mh =:= "__xa_data_meta") andalso (Ml =:= 7)) of
                        true -> [
                            al_nth(0, M),
                            al_nth(1, M),
                            al_nth(2, M),
                            al_nth(3, M),
                            al_nth(4, M),
                            al_nth(5, M),
                            xa_xif_canon_vlin_rawvars(al_nth(6, M), nil)
                        ];
                        false -> case ((Mh =:= "__xa_newtype_meta") andalso (Ml =:= 7)) of
                            true -> [
                                al_nth(0, M),
                                al_nth(1, M),
                                al_nth(2, M),
                                al_nth(3, M),
                                xa_xif_canon_vlin_raw(al_nth(4, M)),
                                al_nth(5, M),
                                al_nth(6, M)
                            ];
                            false -> M
                        end
                    end
                end
            end,
            xa_xif_canon_vlin_metas(al_cdr(Ms), al_cons(Nm, Acc))
    end.

%% Checks whether any published metadata record in `ms` carries a Pillar C compound length or `#L:` descriptor.
xa_xif_metas_need_t21_p(Ms) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_xao_t21_meta_needs_p(al_car(Ms))) of
            true -> true;
            false -> xa_xif_metas_need_t21_p(al_cdr(Ms))
        end
    end.

%% Format a typed, generic, unique-annotated, effect-polymorphic, untyped-MV, variadic, or generated function definition as `(cons S-line stub-ast)`
%% without validating types against incomplete single-file `stypes`, canonicalizing compound linear lengths into user-facing text.
xa_xif_sig_line_pair(F0, Stypes, Isgen) ->
    F = xa_nte_user_spell(F0),
    Hdr = al_nth(1, F),
    Isgenfn = (is_list(Hdr) andalso Hdr =/= []),
    Hdn = xa_def_hdr_name(Hdr),
    Sthdr = xa_trm_hdr_bare(Hdr),
    Fname = case is_atom(Hdn) of
        true -> string:lowercase(al_str(Hdn));
        false -> string:lowercase(al_str(Hdr))
    end,
    Fntpset = case al_truthy(Isgenfn) of
        true -> xa_xif_hdr_tpset(al_cdr(Hdr), nil);
        false -> nil
    end,
    Params = al_nth(2, F),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
    Hasret = al_car(Sig),
    Rawret = case al_truthy(Hasret) of
        true -> xa_xif_canon_vlin_raw(xa_rec_sort_raw(xa_xif_strip_ret_ref(al_nth(1, Sig), Fntpset)));
        false -> nil
    end,
    Hascap = al_nth(2, Sig),
    Rawcap = al_nth(3, Sig),
    MvCnt = case al_truthy(Hasret) of
        true -> 1;
        false -> xa_xif_body_mv_count(al_nth(4, Sig))
    end,
    case (al_truthy(Isgen) orelse
        al_truthy(Isgenfn) orelse
        al_truthy(Hasret) orelse
        al_truthy(xa_xif_params_typed_p(Params)) orelse
        (xa_rest_marker_idx(Params, 0) >= 0)) of
        true -> Sp = xa_xif_canon_vlin_params(xa_rec_sort_raw_params(xa_xif_strip_params(Params, nil), nil), nil),
        Pts = xa_xif_param_raw_types(Sp, nil),
        Rawtypes = case al_truthy(Hasret) of
            true -> al_cons(Rawret, Pts);
            false -> Pts
        end,
        KeepCap = case al_truthy(Hascap) of
            true ->
                case case al_truthy(Isgenfn) of true -> xa_xif_hdr_has_effvar_p(al_cdr(Hdr)); false -> nil end of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xa_xif_raw_has_fn_eff_p(Rawtypes) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xa_trm_impl_fn_p(Fname)
                        end
                end;
            false -> nil
        end,
        Stub = case (al_truthy(Hasret) andalso al_truthy(KeepCap)) of
            true -> [def, Sthdr, Sp, '->', Rawret, Rawcap, nil];
            false -> case al_truthy(Hasret) of
                true -> [def, Sthdr, Sp, '->', Rawret, xa_xif_null_body(Isgen, Params, al_nth(4, Sig))];
                false -> case ((MvCnt > 1) andalso al_truthy(KeepCap)) of
                    true -> [def, Sthdr, Sp, '->', al_cons(values, xa_xif_mk_anys(MvCnt, nil)), Rawcap, nil];
                    false -> case (MvCnt > 1) of
                        true -> [def, Sthdr, Sp, '->', al_cons(values, xa_xif_mk_anys(MvCnt, nil)), nil];
                        false -> case al_truthy(KeepCap) of
                            true -> [def, Sthdr, Sp, Rawcap, nil];
                            false -> [def, Sthdr, Sp, nil]
                        end
                    end
                end
            end
        end,
        al_cons(xa_cat5(
    "S ",
    xa_xao_esc(Fname),
    " ",
    al_str(xa_xif_param_count(Params, 0)),
    (" " ++ xa_xif_esc_line(xa_std_format_sexp(Stub)) ++ "\n")
), Stub);
        false -> case (MvCnt > 1) of
            true -> Sp_1 = xa_xif_strip_params(Params, nil),
            Stub_1 = [def, Sthdr, Sp_1, '->', al_cons(values, xa_xif_mk_anys(MvCnt, nil)), nil],
            al_cons(xa_cat5(
    "S ",
    xa_xao_esc(Fname),
    " ",
    al_str(xa_xif_param_count(Params, 0)),
    (" " ++ xa_xif_esc_line(xa_std_format_sexp(Stub_1)) ++ "\n")
), Stub_1);
            false -> nil
        end
    end.

%% Stub body of a generated definition: a nullary ADT constructor (no parameters, the single generated tag-only body
%% `(__xa_vec_lit k)`) keeps that body, the proof a sibling's checker needs before it types `(C)` at an expected
%% instance (`xa-xif-record-xnull`). A user definition never reaches here with `isgen`, so its stub body stays nil.
xa_xif_null_body(Isgen, Params, Body) ->
    case (al_truthy(Isgen) andalso
        (Params =:= nil orelse Params =:= []) andalso
        (is_list(Body) andalso Body =/= []) andalso
        al_null(al_cdr(Body)) andalso
        al_truthy(xa_xif_null_lit_p(al_car(Body)))) of
        true -> al_car(Body);
        false -> nil
    end.

%% True for a tag-only vector literal `(__xa_vec_lit k)` with an integer tag `k`.
xa_xif_null_lit_p(B) ->
    ((is_list(B) andalso B =/= []) andalso
        is_atom(al_car(B)) andalso
        (al_str(al_car(B)) =:= "__xa_vec_lit") andalso
        al_pairp(al_cdr(B)) andalso
        al_null(al_cdr(al_cdr(B))) andalso
        is_number(al_nth(1, B)) andalso
        (not is_float(al_nth(1, B)))).

%% Format one function definition as an `S <name> <arity> <stub>` XIF1 line, or nil if untyped scalar.
xa_xif_sig_line(F, Stypes, Isgen) ->
    Pr = xa_xif_sig_line_pair(F, Stypes, Isgen),
    case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> al_car(Pr)
    end.

%% Emit deduplicated `S` signature lines while tracking whether any emitted stub uses a Pillar C compound length.
xa_xif_sig_lines_t21(Defs, Stypes, Isgen, Seen, Acc, T21p) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> [Acc, Seen, T21p];
        false -> case al_null(xa_xif_def_shape_ok_p(al_car(Defs))) of
            true -> xa_xif_sig_lines_t21(al_cdr(Defs), Stypes, Isgen, Seen, Acc, T21p);
            false -> F = al_car(Defs),
            Nm = string:lowercase(al_str(xa_def_hdr_name(al_nth(1, F)))),
            case al_truthy(xa_sb_get(Nm, Seen)) of
                true -> xa_xif_sig_lines_t21(al_cdr(Defs), Stypes, Isgen, Seen, Acc, T21p);
                false ->
                    Pr = xa_xif_sig_line_pair(F, Stypes, Isgen),
                    Seen1 = xa_sb_put(Nm, true, Seen),
                    case (Pr =:= nil orelse Pr =:= []) of
                        true -> xa_xif_sig_lines_t21(al_cdr(Defs), Stypes, Isgen, Seen1, Acc, T21p);
                        false ->
                            xa_xif_sig_lines_t21(
                                al_cdr(Defs),
                                Stypes,
                                Isgen,
                                Seen1,
                                al_cons(al_car(Pr), Acc),
                                case T21p of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_xao_t21_stub_needs_p(al_cdr(Pr))
                                end
                            )
                    end
            end
        end
    end.

%% Emit deduplicated `S` signature lines for a list of function definitions into an XIF1 accumulator.
xa_xif_sig_lines(Defs, Stypes, Isgen, Seen, Acc) ->
    R = xa_xif_sig_lines_t21(Defs, Stypes, Isgen, Seen, Acc, nil),
    al_cons(al_nth(0, R), al_nth(1, R)).

%% Tests that a `def`/`defun` form is a proper list with a header, a proper parameter list (`()` included), and a body
%% tail, the only shape `xa-xif-sig-line` can stub without walking a dotted list or a bare-symbol parameter list.
xa_xif_def_shape_ok_p(F) ->
    case al_truthy(xa_proper_list_p(F)) of
        true ->
            case al_pairp(al_cdr(F)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(F))) of true -> xa_proper_list_p(al_nth(2, F)); false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% Collect all lowercase constructor names from an expanded `__xa_data_meta` variant descriptor list.
xa_xif_variant_names(Vmeta, Acc) ->
    case (Vmeta =:= nil orelse Vmeta =:= []) of
        true -> Acc;
        false -> xa_xif_variant_names(al_cdr(Vmeta), al_cons(string:lowercase(al_str(al_car(al_car(Vmeta)))), Acc))
    end.

%% Collect type and variant trigger names from `__xa_struct_meta`/`__xa_data_meta` forms for XIF1 `T` lines.
xa_xif_meta_triggers(Metas, Acc) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> Acc;
        false ->
            M = al_car(Metas),
            case ((al_car(M) =:= '__xa_mod_meta') orelse (al_car(M) =:= '__xa_data_base')) of
                true -> xa_xif_meta_triggers(al_cdr(Metas), Acc);
                false -> case (al_car(M) =:= '__xa_data_meta') of
                    true -> xa_xif_meta_triggers(
                        al_cdr(Metas),
                        xa_xif_variant_names(al_nth(3, M), al_cons(string:lowercase(al_str(al_nth(1, M))), Acc))
                    );
                    false -> xa_xif_meta_triggers(al_cdr(Metas), al_cons(string:lowercase(al_str(al_nth(1, M))), Acc))
                end
            end
    end.

%% Collect generated function names (constructors, accessors, predicates) as XIF1 `T` trigger names.
xa_xif_def_triggers(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            xa_xif_def_triggers(
                al_cdr(Defs),
                al_cons(string:lowercase(al_str(xa_def_hdr_name(al_nth(1, al_car(Defs))))), Acc)
            )
    end.

%% Collect `mod:<name>` triggers for top-level `(module <name> ...)` blocks and preserved `__xa_mod_meta` records.
xa_xif_mod_triggers(Forms, Seen, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_truthy(begin
                    Hn = string:lowercase(al_str(al_car(F))),
                    ((Hn =:= "module") orelse (Hn =:= "__xa_mod_meta"))
                end) andalso
                al_pairp(al_cdr(F))) of
                true ->
                    Mp = string:lowercase(al_str(al_nth(1, F))),
                    case al_null(xa_avl_get(Mp, Seen)) of
                        true -> xa_xif_mod_triggers(al_cdr(Forms), xa_avl_put(Mp, true, Seen), al_cons(("mod:" ++ Mp), Acc));
                        false -> xa_xif_mod_triggers(al_cdr(Forms), Seen, Acc)
                    end;
                false -> xa_xif_mod_triggers(al_cdr(Forms), Seen, Acc)
            end
    end.

%% Derive `mod:<prefix>` triggers from slash-qualified symbol names when definitions were pre-flattened.
xa_xif_slash_mod_triggers(Names, Seen, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Names),
            Sl = string_find(Nm, "/", 0),
            case ((Sl > 0) andalso al_null(xa_avl_get(al_sub(Nm, 0, Sl), Seen))) of
                true ->
                    Mp = al_sub(Nm, 0, Sl),
                    xa_xif_slash_mod_triggers(al_cdr(Names), xa_avl_put(Mp, true, Seen), al_cons(("mod:" ++ Mp), Acc));
                false -> xa_xif_slash_mod_triggers(al_cdr(Names), Seen, Acc)
            end
    end.

%% Format expanded struct/data metadata forms as `M <meta>` XIF1 lines.
xa_xif_meta_lines(Metas, Acc) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> Acc;
        false ->
            xa_xif_meta_lines(
                al_cdr(Metas),
                al_cons(("M " ++ xa_xif_esc_line(xa_std_format_sexp(al_car(Metas))) ++ "\n"), Acc)
            )
    end.

%% Prepend space-separated escaped trigger names onto an accumulator for building the XIF1 `T` line.
% -spec xa_xif_join_names(xa_comp_str_list(), xa_comp_str_list()) -> xa_comp_str_list().
xa_xif_join_names(Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false -> xa_xif_join_names(al_cdr(Ns), al_cons((" " ++ xa_xao_esc(al_car(Ns))), Acc))
    end.

%% Strip function bodies across top-level forms and nested `module` blocks to accelerate module expansion during XIF extraction;
%% a dotted form list keeps its tail so the module expander reports the malformed `module` form itself.
xa_xif_strip_forms(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Forms) andalso Forms =/= [])) of
            true -> xa_rev_prepend(Acc, Forms);
            false -> xa_xif_strip_forms(al_cdr(Forms), al_cons(xa_xif_strip_def(al_car(Forms)), Acc))
        end
    end.

%% Replace a `def`/`defun` body with `nil` while preserving its parameter list, return-type arrow, and capability clause for fast XIF extraction.
xa_xif_strip_def(F) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
        true ->
            Hn = string:lowercase(al_str(al_car(F))),
            case ((Hn =:= "def") orelse (Hn =:= "defun")) of
                true -> case (al_pairp(al_cdr(F)) andalso
                    al_pairp(al_cdr(al_cdr(F))) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(F))))) of
                    true ->
                        Tail = al_cdr(al_cdr(al_cdr(F))),
                        Sig = xa_split_defun_sig(Tail),
                        case (al_truthy(al_car(Sig)) andalso al_truthy(al_nth(2, Sig))) of
                            true -> [al_car(F), al_nth(1, F), al_nth(2, F), '->', al_nth(1, Sig), al_nth(3, Sig), nil];
                            false -> case al_truthy(al_car(Sig)) of
                                true -> [al_car(F), al_nth(1, F), al_nth(2, F), '->', al_nth(1, Sig), nil];
                                false -> case al_truthy(al_nth(2, Sig)) of
                                    true -> [al_car(F), al_nth(1, F), al_nth(2, F), al_nth(3, Sig), nil];
                                    false -> [al_car(F), al_nth(1, F), al_nth(2, F), nil]
                                end
                            end
                        end;
                    false -> F
                end;
                false -> case ((Hn =:= "module") andalso al_pairp(al_cdr(F))) of
                    true -> [al_car(F) | al_cons(al_nth(1, F), xa_xif_strip_forms(al_cdr(al_cdr(F)), nil))];
                    false -> case ((Hn =:= "impl") andalso al_pairp(al_cdr(F))) of
                        true -> [al_car(F) | al_cons(al_nth(1, F), xa_xif_strip_forms(al_cdr(al_cdr(F)), nil))];
                        false -> F
                    end
                end
            end;
        false -> F
    end.

%% Derive a module's `XIF1` cross-module interface (triggers, struct/data/type metas, and typed/unique signature stubs) for incremental XAO linking.
% !caps: (!jit !try)
xa_xao_iface(Forms0) ->
    xa_xao_iface_core(Forms0, nil, nil, true, nil).

%% Interface phase 2: re-derive the interface with the sibling `(xif-meta ...)` items (`extforms` = `(items)`) the
%% unit's own compile will see, so its struct/data metas use cross-unit aliases, type names and the linker's ADT
%% tag-base pins exactly as compiled. Pins alone (no sibling metas) repeat the isolated, provisional derivation.
% !caps: (!jit !try)
xa_xao_iface_with(Forms0, Extforms) ->
    _Shape = case ((Extforms =:= nil orelse Extforms =:= []) orelse
        ((is_list(Extforms) andalso Extforms =/= []) andalso al_null(al_cdr(Extforms)))) of
        true -> true;
        false -> error("Malformed XAO extforms")
    end,
    RawItems = case (is_list(Extforms) andalso Extforms =/= []) of
        true -> al_car(Extforms);
        false -> nil
    end,
    _Ok = xa_xao_chk_ifitems(RawItems),
    Items = xa_nte_items(RawItems),
    _T18 = xa_tref_chk_items_t18(Items, nil, nil),
    Ifm = xa_xif_pick_item_metas(Items, nil),
    xa_xao_iface_core(
        Forms0,
        Ifm,
        xa_xif_pick_dbase_pins(Items, nil),
        (Ifm =:= nil orelse Ifm =:= []),
        nil
    ).

%% Module-expands a module-using unit's body-stripped forms for its interface, after the whole-program frontend scan
%% (`xa-fe-scan-forms-opts`) so a malformed form such as `(def f x -> i64 1)` inside a module gets the whole-program
%% diagnostic instead of reaching (and crashing) the module rewriter, which trusts the shapes that scan enforces.
xa_xif_expand_mod_forms(Forms0, Ifm, Partial) ->
    _Fe = xa_fe_scan_forms_opts(Forms0, nil),
    xa_expand_modules_if_opt(xa_xif_strip_forms(Forms0, nil), Ifm, Partial).

%% Collects all lowercased symbol names appearing inside a raw type expression tree into an AVL set.
xa_xif_collect_type_syms(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> xa_xif_collect_type_syms(
                    Rem,
                    case (X =:= nil orelse X =:= []) of
                        true -> Acc;
                        false -> xa_avl_put(string:lowercase(al_str(X)), true, Acc)
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_xif_collect_type_syms([al_car(X) | al_cons(al_cdr(X), Rem)], Acc);
                    false -> xa_xif_collect_type_syms(Rem, Acc)
                end
            end
    end.

%% Collects all type symbol names referenced in parameter or return annotations of exported `udefs` so opaque private structs/ADTs stay typecheckable.
xa_xif_udefs_sig_types(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Defs),
            case al_truthy(xa_xif_def_shape_ok_p(F)) of
                true -> xa_xif_udefs_sig_types(al_cdr(Defs), xa_xif_collect_type_syms(xa_xif_stub_raw_types(F), Acc));
                false -> xa_xif_udefs_sig_types(al_cdr(Defs), Acc)
            end
    end.

%% Expand a macro-containing unit for interface derivation, deferring unknown sibling imports during Phase-1 (`partial`)
%% so module-private `defmacro`s expand cleanly before sibling module metadata arrives.
% !caps: !jit
xa_xif_expand_mac_forms(Forms0, Ifm, Partial) ->
    case (Partial =:= nil orelse Partial =:= []) of
        true -> xa_expand_program_if(Forms0, Ifm);
        false ->
            Forms1 = xa_nt_desugar_forms(Forms0),
            Forms = xa_norm_vec_lits(Forms1),
            _Chk = xa_check_no_internal_syms_only_opts(Forms, nil),
            _Chkx = xa_umac_chk_no_xam_defs(Forms),
            _Nchk = xa_mod_chk_nested_modimp(Forms),
            Hasm = xa_mod_has_forms_p(Forms),
            Mres = case al_truthy(Hasm) of
                true ->
                    xa_expand_modules_with_mods_ext(
                        Forms,
                        xa_mod_ifm_types(Ifm, nil),
                        xa_mod_ifm_mods(Ifm, nil),
                        Ifm,
                        true
                    );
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
            StartId = (xa_umac_max_mg_loop([Mforms], 0) + 1),
            Res = xa_umac_run_pass_core(Mforms, StartId, 0, nil, nil, xa_umac_total_fuel(), Ifm, nil, ImpUnqual),
            case al_truthy(al_car(Res)) of
                true ->
                    Out0 = al_nth(0, al_cdr(Res)),
                    Hset = al_nth(1, al_cdr(Res)),
                    Out1 = case al_truthy(Hasm) of
                        true -> xa_mod_enforce_privs(xa_mh_strip(Out0));
                        false -> Out0
                    end,
                    _Chk2 = xa_check_no_internal_ops_opts(Out1, nil),
                    xa_nt_desugar_forms(xa_umac_prune_dead_helpers(Out1, Hset));
                false -> error(("Macro expansion error: " ++ al_cdr(Res)))
            end
    end.

%% Shared interface derivation; `ifm` (sibling metas, or nil in isolation) seeds alias expansion and the struct table,
%% and `pins` (linker `__xa_data_base` forms) fix the tag bases of the unit's own `data` declarations.
% !caps: (!jit !try)
xa_xao_iface_core(Forms0, Ifm, Pins, Partial, XmeP) ->
    Tp0 = case al_truthy(XmeP) of
        true -> xa_mod_xao_xme_meta(Forms0);
        false -> [Forms0, nil, nil]
    end,
    Forms0b = xa_nt_desugar_forms(al_nth(0, Tp0)),
    _Pgchk = xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(Forms0b, nil, nil)),
    HasMac = xa_umac_has_defmacro_p(Forms0b),
    HasMod = case al_truthy(HasMac) of
        true -> nil;
        false -> xa_mod_has_forms_p(Forms0b)
    end,
    Mforms0 = case al_truthy(HasMac) of
        true -> xa_xif_expand_mac_forms(Forms0b, Ifm, Partial);
        false -> case al_truthy(HasMod) of
            true -> xa_xif_expand_mod_forms(Forms0b, Ifm, Partial);
            false -> Forms0b
        end
    end,
    Uif = case al_truthy(xa_mod_has_forms_p(Forms0b)) of
        true -> xa_mod_unit_iface(Forms0b, Ifm);
        false -> [nil]
    end,
    XmeMods = al_nth(2, Tp0),
    ModMetas = case (XmeMods =:= nil orelse XmeMods =:= []) of
        true -> al_car(Uif);
        false -> xa_append_fast(al_car(Uif), XmeMods)
    end,
    XmePriv = al_nth(1, Tp0),
    Privmap = case (XmePriv =:= nil orelse XmePriv =:= []) of
        true -> al_cdr(Uif);
        false -> xa_mod_priv_union(xa_avl_keys_stk([XmePriv], nil), XmePriv, al_cdr(Uif))
    end,
    Tares = xa_ta_xif_expand_if(Mforms0, Ifm),
    Mforms = al_car(Tares),
    Tmetas = al_cdr(Tares),
    Sd0 = xa_xif_pick(Mforms, ["struct", "defstruct", "data"], nil),
    Sd = case al_truthy(HasMac) of
        true -> Sd0;
        false -> xa_norm_vec_lits(Sd0)
    end,
    Init = case al_truthy(Partial) of
        true -> xa_avl_put("__xif_partial_fields", true, nil);
        false -> nil
    end,
    Seed = xa_mac_seed_metas(xa_append_fast(Ifm, Pins), Init, nil),
    Alltp = al_cdr(xa_avl_get("__all_tparams", Seed)),
    Stbl = xa_nt_collect_all(Sd, Seed, Alltp),
    Exp = xa_mac_expand_top_loop(Sd, Stbl, [1], nil),
    Sdmetas = xa_xif_pick(Exp, ["__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta"], nil),
    Mod1 = xa_scan_pre_metas(Sdmetas, xa_cmod_new()),
    Tt = xa_cmod_typtbl(Mod1),
    Stypes = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    Gdefs0 = xa_xif_pick(Exp, ["defun"], nil),
    _Rsv = xa_xao_chk_reserved_defs(xa_append_fast(Mforms, Gdefs0)),
    Gpub = xa_mod_filter_pub_defs(Gdefs0, Privmap, nil, nil),
    Gdefs = al_car(Gpub),
    GpubSet = al_cdr(Gpub),
    GpubKeys = case (Privmap =:= nil orelse Privmap =:= []) of
        true -> nil;
        false -> xa_avl_keys_stk([GpubSet], nil)
    end,
    Udefs0 = xa_xif_pick(Mforms, ["def", "defun"], nil),
    ImplDefs0 = xa_xif_pick(
        xa_trxu_iface_inh(Mforms, Ifm, xa_trmp_iface_add_inherited(Mforms, xa_trm_lower_impls(Mforms, nil))),
        ["def", "defun"],
        nil
    ),
    ImplDefs = case (Privmap =:= nil orelse Privmap =:= []) of
        true -> ImplDefs0;
        false -> al_car(xa_mod_filter_pub_defs(ImplDefs0, Privmap, nil, nil))
    end,
    Udefs = case (ImplDefs =:= nil orelse ImplDefs =:= []) of
        true -> Udefs0;
        false -> xa_append_fast(Udefs0, ImplDefs)
    end,
    Tgen0 = xa_tgx_iface_records(Forms0b, Ifm, Pins, Privmap, Partial),
    Tgen = xa_trxu_pub_recs(Tgen0, Privmap, xa_xif_udefs_sig_types(Udefs, nil), nil),
    SigTypes = case (Privmap =:= nil orelse Privmap =:= []) of
        true -> nil;
        false -> xa_xif_collect_type_syms([Tgen], xa_xif_udefs_sig_types(Udefs, nil))
    end,
    PubMetas = xa_xif_canon_vlin_metas(
        xa_mod_filter_pub_metas(xa_append_fast(Tmetas, Sdmetas), Privmap, GpubSet, GpubKeys, SigTypes, nil),
        nil
    ),
    Trmetas = xa_xif_pub_trait_metas(
        xa_trxu_metas_inh(xa_tr_metas(Mforms), Mforms, Ifm, nil),
        Privmap,
        SigTypes,
        nil
    ),
    Metas0 = xa_append_fast(ModMetas, xa_append_fast(PubMetas, xa_append_fast(Trmetas, Tgen))),
    Atset = xa_trat_iface_names(xa_append_fast(Mforms, Ifm), nil),
    R1 = xa_xif_sig_lines_t21(
        lists:reverse(xa_trdyn_canon(xa_trat_iface_strip(Udefs, Atset, nil))),
        Stypes,
        nil,
        nil,
        nil,
        nil
    ),
    R2 = xa_xif_sig_lines_t21(
        lists:reverse(xa_trdyn_canon(xa_trat_iface_strip(Gdefs, Atset, nil))),
        Stypes,
        true,
        al_nth(1, R1),
        al_nth(0, R1),
        al_nth(2, R1)
    ),
    Dynp = xa_trdyn_forms_use_p([Udefs, Gdefs]),
    Feat0 = case (al_truthy(xa_trmp_has_meta2_p(Trmetas)) orelse
        al_truthy(xa_rec_forms_use_p([Udefs, Gdefs, Metas0])) orelse
        al_truthy(Dynp)) of
        true ->
            case (al_truthy(Dynp) orelse al_truthy(xa_tref_xif_t18_p(Trmetas))) of
                true -> [['__xa_xif_feat', "t15"], ['__xa_xif_feat', "t18"]];
                false -> [['__xa_xif_feat', "t15"]]
            end;
        false -> nil
    end,
    T21p = case al_nth(2, R2) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_xif_metas_need_t21_p(Metas0) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_nte_iface_t21_p(PubMetas, [Udefs, Gdefs], xa_nte_meta_names(xa_append_fast(Sdmetas, Ifm), nil))
            end
    end,
    Feat = case al_truthy(T21p) of
        true -> xa_append_fast(Feat0, [['__xa_xif_feat', "t21"]]);
        false -> Feat0
    end,
    Metas = xa_append_fast(
        ModMetas,
        xa_append_fast(PubMetas, xa_append_fast(xa_append_fast(Feat, Trmetas), Tgen))
    ),
    Trigs0 = xa_tgx_trigger_names(
        Tgen,
        xa_trm_form_triggers(Mforms, xa_xif_def_triggers(Gdefs, xa_xif_meta_triggers(PubMetas, nil)))
    ),
    Mtrig = xa_xif_mod_triggers(
        case (XmeMods =:= nil orelse XmeMods =:= []) of
            true -> Forms0b;
            false -> xa_append_fast(Forms0b, XmeMods)
        end,
        nil,
        Trigs0
    ),
    Trigs = xa_xif_slash_mod_triggers(Trigs0, al_car(Mtrig), al_cdr(Mtrig)),
    Tline = xa_join_rev(al_cons("\n", xa_xif_join_names(Trigs, ["T"]))),
    Mlines = xa_xif_meta_lines(Metas, nil),
    xa_join_rev(
        xa_rev_prepend(
            lists:reverse(al_nth(0, R2)),
            xa_rev_prepend(lists:reverse(Mlines), [Tline, "XIF1\n"])
        )
    ).

%% Interface items handed to xa-compile-xao: (xif-meta <meta>) / (xif-sig "<name>" <arity> <stub>)
%% Check whether a parsed XIF interface item tuple has head tag `kind` (`xif-meta` or `xif-sig`).
xa_xif_item_kind_p(It, Kind) ->
    ((is_list(It) andalso It =/= []) andalso
        is_atom(al_car(It)) andalso
        (string:lowercase(al_str(al_car(It))) =:= Kind)).

%% Extract the list of raw `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` forms from XIF interface items (the
%% linker's `__xa_data_base` tag pins are left to `xa-xif-pick-dbase-pins`, Wave-T14 templates to `xa-tgx-pick-items`,
%% and W13-C `abi-entry` records, which are no meta forms, to `xa-xif-abi-entry-stale-items`).
xa_xif_pick_item_metas(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            xa_xif_pick_item_metas(
                al_cdr(Items),
                case (al_truthy(xa_xif_item_kind_p(It, "xif-meta")) andalso
                    (not al_truthy(xa_xif_dbase_pin_item_p(It))) andalso
                    (not al_truthy(xa_tgx_meta_p(al_nth(1, It)))) andalso
                    (not al_truthy(xa_xif_abi_item_p(It)))) of
                    true -> al_cons(al_nth(1, It), Acc);
                    false -> Acc
                end
            )
    end.

%% Check whether an interface item is a linker `(xif-meta (__xa_data_base ...))` ADT tag-base pin.
xa_xif_dbase_pin_item_p(It) ->
    M = al_nth(1, It),
    ((is_list(M) andalso M =/= []) andalso
        is_atom(al_car(M)) andalso
        (string:lowercase(al_str(al_car(M))) =:= "__xa_data_base")).

%% Extract the `(__xa_data_base "name" base)` pins the linker computed so this unit's own `data` declarations take the
%% same tag bases as in a whole-program build of the manifest.
xa_xif_pick_dbase_pins(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            xa_xif_pick_dbase_pins(
                al_cdr(Items),
                case (al_truthy(xa_xif_item_kind_p(It, "xif-meta")) andalso al_truthy(xa_xif_dbase_pin_item_p(It))) of
                    true -> al_cons(al_nth(1, It), Acc);
                    false -> Acc
                end
            )
    end.

%% Record an external function's unique-parameter bitmask under `?xu <name>` in the module's globals map.
xa_xif_record_xu(Name, Pu, Mod) ->
    Umask = xa_xao_pu_mask(Pu, 0, 0),
    case (Umask > 0) of
        true ->
            K = (" ?xu " ++ string:lowercase(Name)),
            Nglobs = xa_sb_put(K, Umask, xa_cmod_xcmglobs(Mod)),
            xa_cmod_upd(Mod, ':globs', Nglobs);
        false -> Mod
    end.

%% Check whether any raw type expression in worklist `stk` uses a parameterized container or generic type.
%% A Wave-T9B length-indexed vector (`(f64-vec 16)` .. `(u8-vec 16)`, and their `!`-unique spellings) counts:
%% its fixed length is part of the signature a sibling unit must see, so the raw form has to be recorded.
%% `(vec T N)` needs no entry of its own, as `vec` is already a parameterized head. A Wave-T18 `&` borrow type counts
%% too, so an importer learns the borrow slot from the raw signature.
xa_xif_raw_has_param_p(Stk, Stypes) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_truthy(xa_bor_type_p(X)) of
                true -> true;
                false -> case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X)) andalso al_pairp(al_cdr(X))) of
                    true -> Hs = string:lowercase(al_str(al_car(X))),
                    case ((Hs =:= "vec") orelse
                        (Hs =:= "!vec") orelse
                        (Hs =:= "list") orelse
                        (Hs =:= "pvec") orelse
                        (Hs =:= "map") orelse
                        (Hs =:= "!map") orelse
                        (Hs =:= "pair") orelse
                        (Hs =:= "slice") orelse
                        (Hs =:= "fn") orelse
                        (Hs =:= "?") orelse
                        (Hs =:= "tuple") orelse
                        (Hs =:= "future") orelse
                        (Hs =:= "values")) of
                        true -> true;
                        false -> case al_truthy(xa_xif_lenvec_head_p(Hs)) of
                            true -> true;
                            false -> case (Hs =:= "struct") of
                                true -> xa_xif_raw_has_param_p(Rem, Stypes);
                                false -> Tm = case (Stypes =:= nil orelse Stypes =:= []) of
                                    true -> nil;
                                    false -> xa_sb_get_val((" ?typmeta:" ++ Hs), Stypes)
                                end,
                                case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_nth(0, Tm) > 0)) of
                                    true -> true;
                                    false -> xa_xif_raw_has_param_p(xa_rev_prepend(al_cdr(X), Rem), Stypes)
                                end
                            end
                        end
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_xif_raw_has_param_p([al_car(X) | al_cons(al_cdr(X), Rem)], Stypes);
                        false -> xa_xif_raw_has_param_p(Rem, Stypes)
                    end
                end
            end
    end.

%% Record a cross-module function's raw parameterized signature under ` ?gfn:<fname>` and optional ` ?gfntp:<fname>` (enabling ` ?has_gen` when needed).
xa_xif_record_gfn(Fname, Rawptypes, Rawret, Hasret, Fntps, NeedGen, Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St0 = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    St1 = case ((al_truthy(NeedGen) orelse (not (Fntps =:= nil orelse Fntps =:= []))) andalso
        ((St0 =:= nil orelse St0 =:= []) orelse al_null(xa_sb_get(" ?has_gen", St0)))) of
        true -> xa_sb_put(" ?has_gen", true, St0);
        false -> St0
    end,
    case ((St1 =:= nil orelse St1 =:= []) orelse al_null(xa_sb_get(" ?has_gen", St1))) of
        true -> Mod;
        false ->
            St2 = xa_sb_put(
                (" ?gfn:" ++ Fname),
                al_cons(Rawptypes, case al_truthy(Hasret) of
                    true -> Rawret;
                    false -> nil
                end),
                St1
            ),
            St3 = case (Fntps =:= nil orelse Fntps =:= []) of
                true -> St2;
                false -> xa_sb_put((" ?gfntp:" ++ Fname), Fntps, St2)
            end,
            xa_cmod_set_typtbl(Mod, [Ft, St3])
    end.

%% Check whether a raw type expression in a sibling XIF stub references only types known to `stypes` or `fntpset`
%% (strictly: an unknown bare name is not assumed to be a struct).
xa_xif_type_known_p(Rawt, Stypes, Fntpset) ->
    xa_is_type_expr_loop([[Rawt]], Stypes, true, Fntpset, true, true).

%% Fails closed when a sibling XIF stub type is unknown to this unit (its own and every pulled sibling's
%% struct/data/alias metas are in `stypes` by now), instead of silently erasing it to `any` or misreading
%% an alias name as a struct.
xa_xif_chk_known_type(Rawt, Stypes, Fntpset, Name) ->
    case al_truthy(xa_xif_type_known_p(Rawt, Stypes, Fntpset)) of
        true -> true;
        false -> error(("Link error: interface of " ++ (Name ++ (" references unknown type " ++ xa_std_format_sexp(Rawt)))))
    end.

%% Checks every typed parameter of a sibling XIF stub with `xa-xif-chk-known-type`; a string-spelled type
%% (`(v "!vec")`) is kept only for the uniqueness mask and drops to an untyped parameter, as before.
xa_xif_sanitize_params(Ps, Stypes, Fntpset, Name, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            case al_null(((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)))) of
                true -> xa_xif_sanitize_params(al_cdr(Ps), Stypes, Fntpset, Name, al_cons(P, Acc));
                false -> case is_list(al_nth(1, P)) of
                    true -> xa_xif_sanitize_params(al_cdr(Ps), Stypes, Fntpset, Name, al_cons(al_car(P), Acc));
                    false -> _Ok = xa_xif_chk_known_type(al_nth(1, P), Stypes, Fntpset, Name),
                    xa_xif_sanitize_params(al_cdr(Ps), Stypes, Fntpset, Name, al_cons(P, Acc))
                end
            end
    end.

%% Register a sibling module's `xif-sig` stub (expanding any seeded `__xa_type_meta` aliases first) into the current module.
xa_xif_apply_sig_if(Name, Stub0, Ifm, Mod) ->
    Stub = case (Ifm =:= nil orelse Ifm =:= []) of
        true -> Stub0;
        false ->
            Ex = xa_expand_type_aliases_if([Stub0], Ifm),
            case (is_list(Ex) andalso Ex =/= []) of
                true -> al_car(Ex);
                false -> Stub0
            end
    end,
    Tt0 = xa_cmod_typtbl(Mod),
    Stypes = case (Tt0 =:= nil orelse Tt0 =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt0))
    end,
    Hdr = case al_pairp(al_cdr(Stub)) of
        true -> al_nth(1, Stub);
        false -> nil
    end,
    Isgenfn = (is_list(Hdr) andalso Hdr =/= []),
    Hinfo = case al_truthy(Isgenfn) of
        true -> xa_parse_fn_hdr(Hdr, "Function error");
        false -> nil
    end,
    Fntps = case al_truthy(Isgenfn) of
        true -> al_nth(2, Hinfo);
        false -> nil
    end,
    Fneff = case al_truthy(Isgenfn) of
        true -> al_nth(3, Hinfo);
        false -> nil
    end,
    Fntpset = case (Fntps =:= nil orelse Fntps =:= []) of
        true -> nil;
        false -> xa_str_list_to_avl(Fntps, nil)
    end,
    Effset = case (Fneff =:= nil orelse Fneff =:= []) of
        true -> nil;
        false -> xa_str_list_to_avl(Fneff, nil)
    end,
    Rawparams = al_nth(2, Stub),
    Pu0 = xa_parse_param_uniques(Rawparams, nil, nil),
    Pu = al_cons(xa_bor_cap60(al_car(Pu0), 0, nil), al_cdr(Pu0)),
    Params = xa_xif_sanitize_params(Rawparams, Stypes, Fntpset, Name, nil),
    Pr = xa_parse_typed_params_tp(Params, Stypes, Fntpset, nil, nil, nil, nil, nil),
    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(Stub)))),
    Rawret0 = case al_truthy(al_car(Sig)) of
        true ->
            case al_truthy(xa_xif_lenvec_ret_p(al_nth(1, Sig))) of
                true -> al_nth(1, Sig);
                false -> al_car(xa_split_ret_refinement_tp(al_nth(1, Sig), Stypes, true, Fntpset))
            end;
        false -> nil
    end,
    RetOk = case al_truthy(al_car(Sig)) of
        true ->
            case (not is_list(Rawret0)) of
                true ->
                    xa_xif_chk_known_type(Rawret0, Stypes, Fntpset, Name);
                false -> nil
            end;
        false -> nil
    end,
    Rawret = case al_truthy(RetOk) of
        true -> Rawret0;
        false -> nil
    end,
    Rtype = case al_truthy(RetOk) of
        true -> xa_norm_type_val_in(Rawret, Stypes, true, Fntpset, true);
        false -> 0
    end,
    Runiq = case (al_truthy(al_car(Sig)) andalso al_truthy(xa_type_is_unique_p(Rawret0))) of
        true -> xa_type_unique_base(Rawret0);
        false -> nil
    end,
    Sname = case al_truthy(Isgenfn) of
        true -> al_str(al_car(Hdr));
        false -> case is_atom(Hdr) of
            true -> al_str(Hdr);
            false -> Name
        end
    end,
    Rawptypes = al_nth(4, Pr),
    _Effok = xa_validate_fn_type_effs(
        case al_truthy(RetOk) of
            true -> al_cons(Rawret, Rawptypes);
            false -> Rawptypes
        end,
        Effset
    ),
    Cres = case al_truthy(al_nth(2, Sig)) of
        true -> xa_parse_fn_cap_spec_in(al_nth(3, Sig), Effset);
        false -> nil
    end,
    Fneffdecl = case (Cres =:= nil orelse Cres =:= []) of
        true -> nil;
        false -> al_nth(1, Cres)
    end,
    NeedGen = case Isgenfn of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not (Fneff =:= nil orelse Fneff =:= [])) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not (Fneffdecl =:= nil orelse Fneffdecl =:= [])) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_xif_raw_has_param_p(
                                case al_truthy(RetOk) of
                                    true -> al_cons(Rawret, Rawptypes);
                                    false -> Rawptypes
                                end,
                                Stypes
                            )
                    end
            end
    end,
    Mod1 = xa_bor_record_xb(
        Name,
        al_car(Pu),
        xa_xif_record_xu(
            Name,
            al_car(Pu),
            xa_scan_record_fnmeta(Sname, al_cons(al_cdr(Pu), al_car(Pu)), Runiq, nil, Mod)
        )
    ),
    Mod2 = xa_xif_put_extft(Name, al_nth(1, Pr), Rtype, al_nth(2, Pr), Mod1),
    Mod3 = case (Sname =:= Name) of
        true -> Mod2;
        false -> xa_xif_put_extft(Sname, al_nth(1, Pr), Rtype, al_nth(2, Pr), Mod2)
    end,
    Mod4 = xa_xif_record_gfn(Name, Rawptypes, Rawret, RetOk, Fntps, NeedGen, Mod3),
    Mod5 = case (Sname =:= Name) of
        true -> Mod4;
        false -> xa_xif_record_gfn(Sname, Rawptypes, Rawret, RetOk, Fntps, NeedGen, Mod4)
    end,
    Mod6 = xa_scan_record_fneff(Name, Fneff, Fneffdecl, Mod5),
    Ridx = xa_rest_marker_idx(Rawparams, 0),
    Mod6b = xa_xif_record_xnull(Name, Sname, Rawparams, al_nth(4, Sig), Mod6),
    Mod7 = case (Ridx < 0) of
        true -> Mod6b;
        false -> xa_xif_record_rest(Name, Ridx, Mod6b)
    end,
    case (Sname =:= Name) of
        true -> Mod7;
        false ->
            Mod8 = xa_scan_record_fneff(Sname, Fneff, Fneffdecl, Mod7),
            case (Ridx < 0) of
                true -> Mod8;
                false -> xa_xif_record_rest(Sname, Ridx, Mod8)
            end
    end.

%% Records a sibling's generated nullary constructor, proven by its stub's tag-only body (`xa-xif-null-body`), under
%% `" ?xnull:<name>"` = tag, which `xa-trdyn-null-ok-p` reads for a `(C)` call no local definition answers.
xa_xif_record_xnull(Name, Sname, Rawparams, Body, Mod) ->
    case ((Rawparams =:= nil orelse Rawparams =:= []) andalso
        (is_list(Body) andalso Body =/= []) andalso
        al_null(al_cdr(Body)) andalso
        al_truthy(xa_xif_null_lit_p(al_car(Body)))) of
        true ->
            Tt = xa_cmod_typtbl(Mod),
            Ft = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(Tt)
            end,
            St = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            K = al_nth(1, al_car(Body)),
            St1 = xa_sb_put((" ?xnull:" ++ string:lowercase(Name)), K, St),
            xa_cmod_set_typtbl(Mod, [Ft, xa_sb_put((" ?xnull:" ++ string:lowercase(Sname)), K, St1)]);
        false -> Mod
    end.

%% Record an imported sibling's `&rest` arity under `" ?rest:<name>"` and queue the name in `" ?rest_ext"`,
%% the list `xa-rstl-lower-cmod` reads so a cross-unit variadic call packs exactly like a same-file one.
xa_xif_record_rest(Name, Ridx, Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    St1 = xa_sb_put((" ?rest:" ++ Name), Ridx, St),
    xa_cmod_set_typtbl(
        Mod,
        [Ft, xa_sb_put(" ?rest_ext", al_cons(Name, xa_sb_get_val(" ?rest_ext", St1)), St1)]
    ).

%% Append an external function's `(ptypes . rtype)` signature to the `?extft` entry of the module's type table.
xa_xif_put_extft(Name, Ptypes, Rtype, Hastyp, Mod) ->
    case (al_truthy(Hastyp) orelse (not (Rtype =:= 0))) of
        true ->
            Tt = xa_cmod_typtbl(Mod),
            Ft = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(Tt)
            end,
            St = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            Old = begin
                H = xa_sb_get(" ?extft", St),
                case (H =:= nil orelse H =:= []) of
                    true -> nil;
                    false -> al_cdr(H)
                end
            end,
            xa_cmod_set_typtbl(
                Mod,
                [Ft, xa_sb_put(" ?extft", al_cons([Name | al_cons(Ptypes, Rtype)], Old), St)]
            );
        false -> Mod
    end.

%% Tail-recursive worker applying all `xif-sig` items with seeded sibling `ifm` type-alias metadata, and marking every
%% `xif-ustd` name (a sibling's user definition of a stdlib function) ` ?user_std:` like a same-unit override (U4).
xa_xif_apply_sigs_loop(Items, Ifm, Mod) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Mod;
        false ->
            It = al_car(Items),
            case al_truthy(xa_xif_item_kind_p(It, "xif-sig")) of
                true -> Fx = xa_trdyn_stub_fix(al_nth(3, It), Ifm, Mod),
                xa_xif_apply_sigs_loop(
                    al_cdr(Items),
                    Ifm,
                    xa_xif_apply_sig_if(al_nth(1, It), al_car(Fx), Ifm, al_cdr(Fx))
                );
                false -> case al_truthy(xa_xif_item_kind_p(It, "xif-ustd")) of
                    true -> xa_xif_apply_sigs_loop(al_cdr(Items), Ifm, xa_scan_pre_mark_user_std(al_nth(1, It), Mod));
                    false -> xa_xif_apply_sigs_loop(al_cdr(Items), Ifm, Mod)
                end
            end
    end.

%% Raw parameter and return type expressions of an (alias-expanded) `xif-sig` stub, skipping string-spelled types.
xa_xif_stub_raw_types(Stub) ->
    Ps = case al_pairp(al_cdr(al_cdr(Stub))) of
        true -> al_nth(2, Stub);
        false -> nil
    end,
    Sig = xa_split_defun_sig(
        case al_pairp(al_cdr(al_cdr(Stub))) of
            true -> al_cdr(al_cdr(al_cdr(Stub)));
            false -> nil
        end
    ),
    Pts = xa_xif_param_raw_types(Ps, nil),
    case (al_truthy(al_car(Sig)) andalso (not is_list(al_nth(1, Sig)))) of
        true -> al_cons(al_nth(1, Sig), Pts);
        false -> Pts
    end.

%% Collects the declared raw types of a stub parameter list (non-string annotations only).
xa_xif_param_raw_types(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            (not is_list(al_nth(1, al_car(Ps))))) of
            true -> xa_xif_param_raw_types(al_cdr(Ps), al_cons(al_nth(1, al_car(Ps)), Acc));
            false -> xa_xif_param_raw_types(al_cdr(Ps), Acc)
        end
    end.

%% Tests whether any sibling `xif-sig` stub is generic or uses a parameterized type known from the sibling metas, i.e.
%% whether applying the stubs will turn on Wave-2 (`" ?has_gen"`).
xa_xif_sigs_need_gen_p(Items, Ifm, Stypes) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false ->
            It = al_car(Items),
            case al_truthy(xa_xif_item_kind_p(It, "xif-sig")) of
                true ->
                    Stub0 = al_nth(3, It),
                    Stub = case (Ifm =:= nil orelse Ifm =:= []) of
                        true -> Stub0;
                        false ->
                            Ex = xa_expand_type_aliases_if([Stub0], Ifm),
                            case (is_list(Ex) andalso Ex =/= []) of
                                true -> al_car(Ex);
                                false -> Stub0
                            end
                    end,
                    Hdr = case al_pairp(al_cdr(Stub)) of
                        true -> al_nth(1, Stub);
                        false -> nil
                    end,
                    case ((is_list(Hdr) andalso Hdr =/= []) orelse
                        al_truthy(xa_xif_raw_has_param_p(xa_xif_stub_raw_types(Stub), Stypes))) of
                        true -> true;
                        false -> xa_xif_sigs_need_gen_p(al_cdr(Items), Ifm, Stypes)
                    end;
                false -> xa_xif_sigs_need_gen_p(al_cdr(Items), Ifm, Stypes)
            end
    end.

%% Stubs are applied after the unit's own scan, but a generic/parameterized sibling stub must turn on `" ?has_gen"`
%% BEFORE it, so own functions record their raw `" ?gfn:"` signatures (and explicit `-> any` stays `any`).
xa_xif_pre_mark_gen(Items, Ifm, Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case ((not (St =:= nil orelse St =:= [])) andalso al_truthy(xa_sb_has_p(" ?has_gen", St))) of
        true -> Mod;
        false -> case al_truthy(xa_xif_sigs_need_gen_p(Items, Ifm, St)) of
            true -> xa_scan_pre_mark_gen(Mod);
            false -> Mod
        end
    end.

%% Expand built-in macros (`struct`/`data`/type aliases) against sibling metas and the linker's ADT tag-base pins,
%% localize module-private generated struct/data helpers, enforce reserved stdlib names on expanded defs (unless
%% compiling `std_`), resolve caller and sibling aliases for Wave-2 pre-marking, and scan.
xa_xif_scan_unit(Forms, Objid, Items, Ifm, Privmap, Mod) ->
    _Pchk = xa_check_pure_syntax(Forms),
    _Nchk = xa_mod_chk_nested_modimp(Forms),
    Mforms = case al_truthy(xa_mod_has_forms_p(Forms)) of
        true -> xa_expand_modules_if(Forms, Ifm);
        false -> Forms
    end,
    Xr = xa_expand_macros_seeded_x(
        Mforms,
        xa_append_fast(Ifm, xa_xif_pick_dbase_pins(Items, nil)),
        xa_tgx_pick_items(Items, nil),
        Privmap,
        true,
        Items
    ),
    Linked = al_cdr(Xr),
    Xforms = xa_tgx_globalize(
        xa_mod_localize_priv_defs(al_car(Xr), Privmap, nil),
        xa_tgx_union(al_nth(1, Linked), nil),
        nil
    ),
    _Rsv = case (Objid =:= "std_") of
        true -> true;
        false -> xa_xao_chk_reserved_defs(Xforms)
    end,
    AliasMetas = xa_append_fast(Ifm, xa_ta_own_metas(Mforms, Ifm)),
    Items_1 = xa_nte_rw_items(Items, Ifm),
    _Th1 = Mod,
    _Th2 = xa_scan_pre_metas(Ifm, _Th1),
    _Th3 = xa_xif_pre_mark_gen(Items_1, AliasMetas, _Th2),
    _Th4 = xa_scan_pre_metas(Xforms, _Th3),
    _Th5 = xa_scan_top_raw(Xforms, _Th4),
    _Th6 = xa_xif_apply_sigs_loop(Items_1, AliasMetas, _Th5),
    xa_tgx_mark_mod(Linked, _Th6).

%% Check whether an ASCII byte is horizontal whitespace (space, tab, or CR) for manifest parsing.
% -spec xa_uxd_ws_p(integer()) -> boolean().
xa_uxd_ws_p(Ch) ->
    ((Ch =:= 32) orelse (Ch =:= 9) orelse (Ch =:= 13)).

%% Advance an index past leading horizontal whitespace in a daemon manifest line.
% -spec xa_uxd_skip_ws_l(string(), integer(), integer()) -> integer().
xa_uxd_skip_ws_l(S, I, End) ->
    case (I >= End) of
        true -> I;
        false -> case al_truthy(xa_uxd_ws_p(al_at(S, I))) of
            true -> xa_uxd_skip_ws_l(S, (I + 1), End);
            false -> I
        end
    end.

%% Trim trailing horizontal whitespace from a daemon manifest line.
% -spec xa_uxd_trim_ws_r(string(), integer(), integer()) -> integer().
xa_uxd_trim_ws_r(S, L0, I) ->
    case (I =< L0) of
        true -> I;
        false -> case al_truthy(xa_uxd_ws_p(al_at(S, (I - 1)))) of
            true -> xa_uxd_trim_ws_r(S, L0, (I - 1));
            false -> I
        end
    end.

%% Join a base directory and relative file path for daemon manifest resolution.
% -spec xa_uxd_join_path(string(), string()) -> string().
xa_uxd_join_path(Dir, Rel) ->
    case (Dir =:= ".") of
        true -> Rel;
        false -> case (Dir =:= "/") of
            true -> ("/" ++ Rel);
            false -> (Dir ++ ("/" ++ Rel))
        end
    end.

%% Check via `sys-stat` whether a path exists and is a regular file (rejects directories, FIFOs, sockets, and devices).
% !caps: !fs-ro
xa_uxd_regfile_p(P) ->
    St = sys_stat(P),
    ((is_list(St) andalso St =/= []) andalso ((al_nth(2, St) band 61440) =:= 32768)).

%% Parse a newline-delimited manifest file (ignoring comments/blanks) and parse all referenced `.aln` source files.
% !caps: !fs-ro
xa_uxd_man_loop(Text, Pos, N, Mdir, Acc) ->
    case (Pos >= N) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Nl = string_find(Text, "\n", Pos),
            RawEnd = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Nxt = case (Nl < 0) of
                true -> N;
                false -> (Nl + 1)
            end,
            L0 = xa_uxd_skip_ws_l(Text, Pos, RawEnd),
            L1 = xa_uxd_trim_ws_r(Text, L0, RawEnd),
            case ((L0 >= L1) orelse (al_at(Text, L0) =:= 35)) of
                true -> xa_uxd_man_loop(Text, Nxt, N, Mdir, Acc);
                false ->
                    Entry = al_sub(Text, L0, L1),
                    Fpath = case (al_at(Entry, 0) =:= 47) of
                        true -> Entry;
                        false -> xa_uxd_join_path(Mdir, Entry)
                    end,
                    case al_null(xa_uxd_regfile_p(Fpath)) of
                        true -> al_cons(nil, ("manifest entry not found: " ++ Entry));
                        false ->
                            Pforms = xa_std_parse_lisp(read_file(Fpath)),
                            xa_uxd_man_loop(Text, Nxt, N, Mdir, xa_rev_prepend(Pforms, Acc))
                    end
            end
    end.

%% Load and parse all source files listed in a compiler-daemon manifest file.
% !caps: !fs-ro
xa_uxd_read_manifest(Mpath, Cwd) ->
    case al_null(xa_uxd_regfile_p(Mpath)) of
        true -> al_cons(nil, ("manifest file not found: " ++ Mpath));
        false ->
            Text = read_file(Mpath),
            xa_uxd_man_loop(Text, 0, al_len(Text), Cwd, nil)
    end.

%% Replace CR/LF bytes with spaces so daemon protocol replies remain single-line framed.
% -spec xa_uxd_one_line_loop(string(), integer(), integer(), xa_comp_str_list()) -> string().
xa_uxd_one_line_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> xa_join_rev(Acc);
        false ->
            C = al_at(S, I),
            P = case ((C =:= 10) orelse (C =:= 13)) of
                true -> " ";
                false -> al_sub(S, I, (I + 1))
            end,
            xa_uxd_one_line_loop(S, (I + 1), N, al_cons(P, Acc))
    end.

%% Sanitize an arbitrary message string into a single-line daemon response.
% -spec xa_uxd_one_line(string()) -> string().
xa_uxd_one_line(S) ->
    xa_uxd_one_line_loop(S, 0, al_len(S), nil).

%% Write a bounded-timeout reply to a client Unix socket fd and close it.
% !caps: !net
xa_uxd_reply_close(Cfd, Msg) ->
    _ = unix_write_bounded(Cfd, Msg, 2000),
    unix_close(Cfd).

%% Verify a single capability token requested for daemon eval is empty or `none`.
% -spec xa_uxd_eval_cap_safe_p(string()) -> boolean().
xa_uxd_eval_cap_safe_p(C) ->
    ((C =:= "") orelse (C =:= "none")).

%% Verify every comma-separated capability token in a daemon eval request is safe (`none`).
% -spec xa_uxd_eval_caps_list_ok_p(xa_comp_str_list()) -> boolean().
xa_uxd_eval_caps_list_ok_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_uxd_eval_cap_safe_p(al_car(Xs))) of
            true -> xa_uxd_eval_caps_list_ok_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Reject any daemon `(eval ...)` request asking for capabilities beyond `none`.
xa_uxd_eval_caps_ok_p(Caps) ->
    case (Caps =:= nil orelse Caps =:= []) of
        true -> true;
        false -> case is_list(Caps) of
            true -> case ((Caps =:= "") orelse (Caps =:= "none")) of
                true -> true;
                false -> xa_uxd_eval_caps_list_ok_p(xa_split_comma(Caps))
            end;
            false -> nil
        end
    end.

%% Check that a daemon compile request path is a non-empty absolute path starting with `/`.
xa_uxd_absolute_path_p(Path) ->
    (is_list(Path) andalso (al_len(Path) > 0) andalso (al_at(Path, 0) =:= 47)).

%% Validate a 13- or 14-element `compile-v2` daemon request (compiler binary fingerprint and absolute paths) and
%% read/parse its source or manifest.
% !caps: !fs
xa_uxd_read_compile_req(Req, Fingerprint) ->
    Rlen = xa_list_len(Req),
    case (((not (Rlen =:= 13)) andalso (not (Rlen =:= 14))) orelse
        (not (al_nth(11, Req) =:= Fingerprint))) of
        true -> al_cons(nil, "bad compile request or compiler identity mismatch");
        false -> SrcPath = al_nth(1, Req),
        OutPath = al_nth(2, Req),
        IsMan = al_nth(9, Req),
        case (al_null(xa_uxd_absolute_path_p(SrcPath)) orelse
            al_null(xa_uxd_absolute_path_p(OutPath)) orelse
            al_null(xa_uxd_absolute_path_p(al_nth(12, Req)))) of
            true -> al_cons(nil, "bad compile paths");
            false -> case al_truthy(begin
                St = sys_lstat(OutPath),
                ((is_list(St) andalso St =/= []) andalso (not ((al_nth(2, St) band 61440) =:= 32768)))
            end) of
                true -> al_cons(nil, "refusing symlink or non-regular output path");
                false -> case al_truthy(IsMan) of
                    true -> xa_uxd_read_manifest(SrcPath, al_nth(12, Req));
                    false -> case al_null(xa_uxd_regfile_p(SrcPath)) of
                        true -> al_cons(nil, "file not found");
                        false -> al_cons(true, xa_std_parse_lisp(read_file(SrcPath)))
                    end
                end
            end
        end
    end.

%% Compile the `(forms . privmap)` of `xa-expand-user-macros-try` for a daemon `compile-v2` request through the AIR
%% x86-64 pipeline (request caps, shake, -O2, contracts, trace, and `--no-typecheck`/`--strict-types`, as the cold
%% `alien` build) and write the ELF.
% !caps: (!jit !try !fs)
xa_uxd_handle_compile_air(Fpm, Req) ->
    Caps = al_nth(3, Req),
    TraceFn = al_nth(8, Req),
    Tfn = case (is_list(TraceFn) andalso (al_len(TraceFn) > 0)) of
        true -> TraceFn;
        false -> nil
    end,
    TcRaw = xa_nth_safe(13, Req),
    TcMode = case (TcRaw =:= strict) of
        true -> strict;
        false -> case (not (TcRaw =:= nil orelse TcRaw =:= [])) of
            true -> true;
            false -> nil
        end
    end,
    Cmod = xa_air_prep_cmod_tc(
        al_car(Fpm),
        case (Caps =:= nil orelse Caps =:= []) of
            true -> "all";
            false -> Caps
        end,
        al_nth(4, Req),
        al_nth(10, Req),
        al_nth(5, Req),
        al_nth(6, Req),
        al_nth(7, Req),
        Tfn,
        true,
        TcMode,
        case al_null(al_cdr(Fpm)) of
            true -> true;
            false -> al_cdr(Fpm)
        end
    ),
    Packed = xa_compile_air_m4b_cmod_elf(Cmod, al_nth(10, Req)),
    _ = xa_write_elf_raw(al_nth(2, Req), Packed),
    ("OK " ++ (al_str(al_car(Packed)) ++ "\n")).

%% Error payload of a failed `xa-try` (or an error message) as text.
xa_uxd_err_text(V) ->
    case is_list(V) of
        true -> V;
        false -> format_sexp(V)
    end.

%% Single-line `ERR <msg>` daemon reply for an error payload.
xa_uxd_err_line(V) ->
    ("ERR " ++ (xa_uxd_one_line(xa_uxd_err_text(V)) ++ "\n")).

%% Compile a prepared request inside `xa-try` and return its `OK <bytes>` / `ERR <msg>` reply line.
% !caps: (!jit !try !fs)
xa_uxd_compile_air_reply(Req, Fpm) ->
    Res = al_try(fun() -> xa_uxd_handle_compile_air(Fpm, Req) end),
    case (al_at(Res, 0) =:= ok) of
        true -> al_at(Res, 1);
        false -> xa_uxd_err_line(al_at(Res, 1))
    end.

%% Parse and clamp a 7- or 8-element daemon `(eval ...)` request (checking capability safety, mem/step caps, and optional typecheck mode `nil`/`t`/`strict`).
xa_uxd_eval_parse(Req) ->
    Rlen = xa_list_len(Req),
    case ((not (Rlen =:= 7)) andalso (not (Rlen =:= 8))) of
        true -> al_cons(nil, "bad eval request");
        false ->
            FormsRaw = al_nth(1, Req),
            FnName = al_nth(2, Req),
            ArgsRaw = al_nth(3, Req),
            Caps = al_nth(4, Req),
            MbRaw = al_nth(5, Req),
            MsRaw = al_nth(6, Req),
            TcRaw = xa_nth_safe(7, Req),
            TcMode = case (TcRaw =:= strict) of
                true -> strict;
                false -> case (not (TcRaw =:= nil orelse TcRaw =:= [])) of
                    true -> true;
                    false -> nil
                end
            end,
            case al_null(is_list(FnName)) of
                true -> al_cons(nil, "bad eval fn name");
                false -> case al_null(xa_uxd_eval_caps_ok_p(Caps)) of
                    true -> al_cons(nil, "eval daemon forbids requested capability");
                    false -> MaxBytes = case (is_number(MbRaw) andalso (MbRaw > 0)) of
                        true ->
                            case (MbRaw > 67108864) of
                                true -> 67108864;
                                false -> MbRaw
                            end;
                        false -> 1048576
                    end,
                    MaxSteps = case (is_number(MsRaw) andalso (MsRaw > 0)) of
                        true ->
                            case (MsRaw > 10000000) of
                                true -> 10000000;
                                false -> MsRaw
                            end;
                        false -> 1000000
                    end,
                    Forms = case is_list(FormsRaw) of
                        true -> xa_std_parse_lisp(FormsRaw);
                        false -> FormsRaw
                    end,
                    Args = case is_list(ArgsRaw) of
                        true ->
                            case ((ArgsRaw =:= "") orelse (ArgsRaw =:= "()")) of
                                true -> nil;
                                false ->
                                    Ap = xa_std_parse_lisp(ArgsRaw),
                                    case (Ap =:= nil orelse Ap =:= []) of
                                        true -> nil;
                                        false -> al_car(Ap)
                                    end
                            end;
                        false -> ArgsRaw
                    end,
                    [true | [
    Forms,
    FnName,
    Args,
    case (Caps =:= nil orelse Caps =:= []) of
        true -> "none";
        false -> Caps
    end,
    MaxBytes,
    MaxSteps,
    TcMode
]]
                end
            end
    end.

%% Worker-side evaluator running a single parsed `(eval ...)` request inside `xa-jit-sandbox` and formatting `OK`/`ERR`.
% !caps: !jit
xa_uxd_run_eval(Line) ->
    Parsed = xa_std_parse_lisp(Line),
    case (al_null(al_pairp(al_car(Parsed))) orelse
        al_truthy(al_cdr(Parsed)) orelse
        (not (al_car(al_car(Parsed)) =:= eval))) of
        true -> "ERR bad eval request";
        false ->
            P = xa_uxd_eval_parse(al_car(Parsed)),
            case al_null(al_car(P)) of
                true -> ("ERR " ++ al_cdr(P));
                false ->
                    Spec = al_cdr(P),
                    Res = xa_jit_sandbox(
                        al_nth(0, Spec),
                        al_nth(1, Spec),
                        al_nth(2, Spec),
                        al_nth(3, Spec),
                        al_nth(4, Spec),
                        al_nth(5, Spec)
                    ),
                    case (al_at(Res, 0) =:= ok) of
                        true -> ("OK " ++ xa_uxd_one_line(format_sexp(al_at(Res, 1))));
                        false ->
                            Value = al_at(Res, 1),
                            ("ERR " ++ xa_uxd_one_line(
    case is_list(Value) of
        true -> Value;
        false -> format_sexp(Value)
    end
))
                    end
            end
    end.

%% Entry point invoked in an isolated `prlimit`/`timeout` subprocess (`--call xa-uxd-eval-worker`) to run one eval line from stdin.
% !caps: (!io !jit)
xa_uxd_eval_worker() ->
    xa_uxd_run_eval(read_line()).

%% Inspect a raw daemon `(eval ...)` wire line via pure `xa-std-parse-lisp-try` to decode its optional 8th element (`nil`, `t`, or `strict`).
% -spec xa_uxd_eval_tc_mode(string()) -> any().
xa_uxd_eval_tc_mode(Line) ->
    Pres = xa_std_parse_lisp_try(Line),
    case (not (al_at(Pres, 0) =:= ok)) of
        true -> nil;
        false ->
            Parsed = al_at(Pres, 1),
            case (al_pairp(al_car(Parsed)) andalso
                al_null(al_cdr(Parsed)) andalso
                (al_car(al_car(Parsed)) =:= eval)) of
                true ->
                    V = xa_nth_safe(7, al_car(Parsed)),
                    case (V =:= strict) of
                        true -> strict;
                        false -> case (not (V =:= nil orelse V =:= [])) of
                            true -> true;
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% Spawn a CPU/AS/time-bounded child compiler subprocess to execute a daemon `(eval ...)` request safely.
% !caps: (!exec !net)
% -spec xa_uxd_handle_eval(any(), string()) -> any().
xa_uxd_handle_eval(Cfd, Line) ->
    Tcm = xa_uxd_eval_tc_mode(Line),
    Cmd = case (Tcm =:= strict) of
        true -> "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --strict-types --call xa-uxd-eval-worker";
        false -> case (not (Tcm =:= nil orelse Tcm =:= [])) of
            true -> "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --no-typecheck --call xa-uxd-eval-worker";
            false -> "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --call xa-uxd-eval-worker"
        end
    end,
    Res = sys_exec(["/bin/sh", "-c", Cmd], (Line ++ "\n")),
    Out = al_car(al_cdr(Res)),
    case ((al_car(Res) =:= 0) andalso (al_len(Out) > 0) andalso (al_len(Out) =< 262144)) of
        true -> xa_uxd_reply_close(Cfd, (xa_uxd_one_line(Out) ++ "\n"));
        false -> xa_uxd_reply_close(Cfd, "ERR eval worker failed or exceeded a resource limit\n")
    end.

%% Parse one `(compile-v2 ...)` wire line (pure `xa-std-parse-lisp-try`), validate it under `xa-try`, read its sources
%% and expand user macros: `(t req forms . privmap)` or `(nil . err-msg)`.
% !caps: (!try !fs !jit)
% -spec xa_uxd_prep_compile(string(), any()) -> any().
xa_uxd_prep_compile(Line, Fingerprint) ->
    Pres = xa_std_parse_lisp_try(Line),
    case (not (al_at(Pres, 0) =:= ok)) of
        true -> al_cons(nil, "parse error");
        false ->
            Parsed = al_at(Pres, 1),
            case (not (al_pairp(al_car(Parsed)) andalso
                al_null(al_cdr(Parsed)) andalso
                (al_car(al_car(Parsed)) =:= 'compile-v2'))) of
                true -> al_cons(nil, "bad compile request");
                false ->
                    Req = al_car(Parsed),
                    Rres = al_try(fun() -> xa_uxd_read_compile_req(Req, Fingerprint) end),
                    case (not (al_at(Rres, 0) =:= ok)) of
                        true -> al_cons(nil, xa_uxd_err_text(al_at(Rres, 1)));
                        false -> case al_null(al_car(al_at(Rres, 1))) of
                            true -> al_cons(nil, al_cdr(al_at(Rres, 1)));
                            false -> Ures = xa_expand_user_macros_try(al_cdr(al_at(Rres, 1))),
                            case al_null(al_car(Ures)) of
                                true -> Ures;
                                false -> [true | al_cons(Req, al_cdr(Ures))]
                            end
                        end
                    end
            end
    end.

%% Handle the control commands of one request line (`(ping)`, `(identity)`, `(eval ...)`, oversized and unknown
%% requests reply and return t; `(quit)` replies and returns nil); a `(compile-v2 ...)` line returns 'compile.
% !caps: (!exec !net)
xa_uxd_dispatch_control(Cfd, Line, Fingerprint) ->
    case (Line =:= "(ping)") of
        true -> _ = xa_uxd_reply_close(Cfd, "PONG\n"),
        true;
        false -> case (Line =:= "(identity)") of
            true -> _ = xa_uxd_reply_close(Cfd, ("PONG " ++ (Fingerprint ++ "\n"))),
            true;
            false -> case (Line =:= "(quit)") of
                true -> _ = xa_uxd_reply_close(Cfd, "BYE\n"),
                nil;
                false -> case (al_len(Line) > 65535) of
                    true -> _ = xa_uxd_reply_close(Cfd, "ERR daemon request too large\n"),
                    true;
                    false -> case al_truthy(string_eq_at(Line, 0, "(eval ")) of
                        true -> _ = xa_uxd_handle_eval(Cfd, Line),
                        true;
                        false -> case al_truthy(string_eq_at(Line, 0, "(compile-v2 ")) of
                            true -> compile;
                            false -> _ = xa_uxd_reply_close(Cfd, "ERR unknown command\n"),
                            true
                        end
                    end
                end
            end
        end
    end.

%% Route one daemon request: control and eval commands plus compiles; returns nil after `(quit)`.
% !caps: (!exec !net !try !fs !jit)
xa_uxd_dispatch_air(Cfd, Line, Fingerprint) ->
    Ctl = xa_uxd_dispatch_control(Cfd, Line, Fingerprint),
    case (not (Ctl =:= compile)) of
        true -> Ctl;
        false ->
            Pr = xa_uxd_prep_compile(Line, Fingerprint),
            _ = xa_uxd_reply_close(
                Cfd,
                case al_truthy(al_car(Pr)) of
                    true -> xa_uxd_compile_air_reply(al_car(al_cdr(Pr)), al_cdr(al_cdr(Pr)));
                    false -> xa_uxd_err_line(al_cdr(Pr))
                end
            ),
            true
    end.

%% Close the daemon's listening socket and unlink its path (after `(quit)` or an accept failure), returning 0.
% !caps: (!net !fs)
xa_uxd_shutdown(Lfd, SockPath) ->
    _ = unix_close(Lfd),
    _2 = sys_unlink(SockPath),
    0.

%% Accept loop of the warm compile daemon: serve one bounded request line per connection until `(quit)`.
% !caps: (!exec !net !try !fs !jit)
xa_uxd_loop_air(Lfd, SockPath, Fingerprint) ->
    Cfd = unix_accept(Lfd),
    case (Cfd =:= nil orelse Cfd =:= []) of
        true -> xa_uxd_shutdown(Lfd, SockPath);
        false ->
            Line = unix_read_line_bounded(Cfd, 65535, 2000),
            case ((Line =:= nil orelse Line =:= []) orelse (al_len(Line) =:= 0)) of
                true -> _ = unix_close(Cfd),
                xa_uxd_loop_air(Lfd, SockPath, Fingerprint);
                false -> case al_truthy(xa_uxd_dispatch_air(Cfd, Line, Fingerprint)) of
                    true -> xa_uxd_loop_air(Lfd, SockPath, Fingerprint);
                    false -> xa_uxd_shutdown(Lfd, SockPath)
                end
            end
    end.

%% Fingerprint this daemon's own executable (`stat` of `/proc/$PPID/exe` from a child shell) as `dev:ino:size:mtime`.
% !caps: !exec
xa_uxd_self_fingerprint() ->
    Identity = sys_exec(["/bin/sh", "-c", "exec /usr/bin/stat -Lc '%d:%i:%s:%Y' -- \"/proc/$PPID/exe\""], ""),
    case (not (al_car(Identity) =:= 0)) of
        true -> error("could not fingerprint running compiler");
        false ->
            Fp = al_car(al_cdr(Identity)),
            al_sub(Fp, 0, (al_len(Fp) - 1))
    end.

%% Warm compiler daemon (`alien --daemon-start`): listens on `sock-path` and serves AIR x86-64 compiles, evals and
%% control requests.
% !caps: (!exec !net !try !fs !jit)
xa_unix_daemon_serve_air(SockPath) ->
    Fingerprint = xa_uxd_self_fingerprint(),
    Lfd = unix_listen(SockPath),
    case (Lfd =:= nil orelse Lfd =:= []) of
        true -> error(("unix-listen failed: " ++ SockPath));
        false -> xa_uxd_loop_air(Lfd, SockPath, Fingerprint)
    end.

%% Format a non-negative integer as a Lean 4 `Nat` literal (defaulting invalid values to `999` to fail closed).
xa_lean_nat(N) ->
    case (is_number(N) andalso (N >= 0)) of
        true -> al_str(N);
        false -> "999"
    end.

%% Format a signed integer as a Lean 4 `Int` literal (parenthesizing negatives; invalid values emit out-of-range sentinel).
xa_lean_int(N) ->
    case al_null(is_number(N)) of
        true -> "18446744073709551616";
        false -> case (N < 0) of
            true -> xa_cat3("(", al_str(N), ")");
            false -> al_str(N)
        end
    end.

%% Emit a `.invalidOp` Lean 4 `RawEncCheck` record so unrecognized/unresolved IR opcodes fail verification closed.
xa_lean_push_invalid(Op, Acc) ->
    al_cons((".invalidOp " ++ xa_lean_nat(Op)), Acc).

%% Emit a `.branchRel` Lean 4 `RawEncCheck` with the resolved 32-bit PC-relative displacement.
xa_lean_push_br(Op, Lbl, Nextva, Tbl, Acc) ->
    Dst = xa_sb_get_val(Lbl, Tbl),
    case (Dst =:= nil orelse Dst =:= []) of
        true -> xa_lean_push_invalid(Op, Acc);
        false ->
            Rel = (Dst - Nextva),
            al_cons(xa_cat4(".branchRel ", xa_lean_nat(Op), " ", xa_lean_int(Rel)), Acc)
    end.

%% Emit a `.branchRel8` Lean 4 `RawEncCheck` with the resolved 8-bit short-branch displacement.
xa_lean_push_br8(Op, Lbl, Nextva, Tbl, Acc) ->
    Dst = xa_sb_get_val(Lbl, Tbl),
    case (Dst =:= nil orelse Dst =:= []) of
        true -> xa_lean_push_invalid(Op, Acc);
        false ->
            Rel = (Dst - Nextva),
            al_cons(xa_cat4(".branchRel8 ", xa_lean_nat(Op), " ", xa_lean_int(Rel)), Acc)
    end.

%% Emit a `.regReg` Lean 4 `RawEncCheck` recording opcode and register operand indices.
xa_lean_push_regreg(Op, Dst, Src, Acc) ->
    al_cons(xa_cat5(".regReg ", xa_lean_nat(Op), " ", xa_lean_nat(Dst), (" " ++ xa_lean_nat(Src))), Acc).

%% Emit a `.regMem` Lean 4 `RawEncCheck` recording opcode, register, base register, and displacement.
xa_lean_push_regmem(Op, Reg, Base, Disp, Acc) ->
    P1 = xa_cat5(".regMem ", xa_lean_nat(Op), " ", xa_lean_nat(Reg), " "),
    al_cons(xa_cat4(P1, xa_lean_nat(Base), " ", xa_lean_int(Disp)), Acc).

%% Emit a `.memImm32` Lean 4 `RawEncCheck` for a `mov qword [base+disp], imm32` store (opcode 142 `mov-mi64`, e.g. the
%% `-O2` GC slot-count stores and nil fills of `xa-gcd-rewrite`), recording base register, displacement, and immediate.
xa_lean_push_memimm(Op, Base, Disp, Imm, Acc) ->
    P1 = xa_cat5(".memImm32 ", xa_lean_nat(Op), " ", xa_lean_nat(Base), " "),
    al_cons(xa_cat4(P1, xa_lean_int(Disp), " ", xa_lean_int(Imm)), Acc).

%% Emit a `.sibOp` Lean 4 `RawEncCheck` recording opcode, register, base, index, scale, and displacement.
xa_lean_push_sib(Op, Reg, Base, Idx, Scale, Disp, Acc) ->
    P1 = xa_cat5(".sibOp ", xa_lean_nat(Op), " ", xa_lean_nat(Reg), " "),
    P2 = xa_cat5(xa_lean_nat(Base), " ", xa_lean_nat(Idx), " ", xa_lean_nat(Scale)),
    al_cons(xa_cat4(P1, P2, " ", xa_lean_int(Disp)), Acc).

%% Emit a `.vexOp` Lean 4 `RawEncCheck` recording a 3-register AVX/VEX opcode and operand register indices.
xa_lean_push_vex(Op, Dst, Src1, Src2, Acc) ->
    P1 = xa_cat5(".vexOp ", xa_lean_nat(Op), " ", xa_lean_nat(Dst), " "),
    al_cons(xa_cat4(P1, xa_lean_nat(Src1), " ", xa_lean_nat(Src2)), Acc).

%% Emit a `.vexImm` Lean 4 `RawEncCheck` recording a VEX opcode with an 8-bit immediate.
xa_lean_push_veximm(Op, Dst, Src, Imm8, Acc) ->
    P1 = xa_cat5(".vexImm ", xa_lean_nat(Op), " ", xa_lean_nat(Dst), " "),
    al_cons(xa_cat4(P1, xa_lean_nat(Src), " ", xa_lean_nat(Imm8)), Acc).

%% Emit a `.aluImm32` Lean 4 `RawEncCheck` recording an ALU/TLS immediate instruction.
xa_lean_push_aluimm(Op, Dst, Imm, Acc) ->
    P1 = xa_cat5(".aluImm32 ", xa_lean_nat(Op), " ", xa_lean_nat(Dst), " "),
    al_cons((P1 ++ xa_lean_int(Imm)), Acc).

%% Emit a `.shiftImm` Lean 4 `RawEncCheck` recording a shift-by-immediate instruction.
xa_lean_push_shiftimm(Op, Dst, Imm, Acc) ->
    P1 = xa_cat5(".shiftImm ", xa_lean_nat(Op), " ", xa_lean_nat(Dst), " "),
    al_cons((P1 ++ xa_lean_int(Imm)), Acc).

%% Emit a `.movImm64` Lean 4 `RawEncCheck` recording a 64-bit immediate move.
xa_lean_push_movimm(Dst, Imm, Acc) ->
    al_cons(xa_cat4(".movImm64 ", xa_lean_nat(Dst), " ", xa_lean_int(Imm)), Acc).

%% Translate one x86-64 IR instruction at virtual address `va` into Lean 4 `RawEncCheck` encoding-bounds obligations
%% (`setcc r8` / `movzx r32, r8` / `bswap r32` as one-register `.regReg`; `lea` with base+index*2^scale+disp32 as `.sibOp`;
%% `vmovapd ymm, ymm` as a two-register `.vexOp`; `mov qword gs:[disp32], imm32` as a base-0 `.memImm32`).
xa_lean_inst_checks(Ins, Va, Tbl, Acc) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 21; AlCase_1 =:= 46; AlCase_1 =:= 48; AlCase_1 =:= 49; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 52; AlCase_1 =:= 53; AlCase_1 =:= 54; AlCase_1 =:= 55; AlCase_1 =:= 68; AlCase_1 =:= 75; AlCase_1 =:= 103; AlCase_1 =:= 104; AlCase_1 =:= 105; AlCase_1 =:= 243; AlCase_1 =:= 244 -> Acc;
        191 -> case (al_null(al_cdr(Ins)) orelse
            (al_null(al_cdr(al_cdr(Ins))) andalso
                is_number(al_nth(1, Ins)) andalso
                (not is_float(al_nth(1, Ins))) andalso
                (al_nth(1, Ins) >= 0) andalso
                (al_nth(1, Ins) =< 31))) of
            true -> Acc;
            false -> xa_lean_push_invalid(191, Acc)
        end;
        47 -> case (not al_truthy(xa_sb_has_p(al_nth(1, Ins), Tbl))) of
            true -> xa_lean_push_invalid(47, Acc);
            false -> Acc
        end;
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 22; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 28; AlCase_2 =:= 29; AlCase_2 =:= 30; AlCase_2 =:= 37; AlCase_2 =:= 56; AlCase_2 =:= 69; AlCase_2 =:= 78; AlCase_2 =:= 189; AlCase_2 =:= 139; AlCase_2 =:= 79; AlCase_2 =:= 80; AlCase_2 =:= 82; AlCase_2 =:= 83; AlCase_2 =:= 84; AlCase_2 =:= 85; AlCase_2 =:= 86; AlCase_2 =:= 87; AlCase_2 =:= 88; AlCase_2 =:= 89; AlCase_2 =:= 90; AlCase_2 =:= 91; AlCase_2 =:= 92; AlCase_2 =:= 93; AlCase_2 =:= 94; AlCase_2 =:= 99; AlCase_2 =:= 100; AlCase_2 =:= 101; AlCase_2 =:= 102; AlCase_2 =:= 116; AlCase_2 =:= 117; AlCase_2 =:= 118; AlCase_2 =:= 119; AlCase_2 =:= 132; AlCase_2 =:= 133; AlCase_2 =:= 152; AlCase_2 =:= 153; AlCase_2 =:= 154; AlCase_2 =:= 156; AlCase_2 =:= 158; AlCase_2 =:= 159; AlCase_2 =:= 160; AlCase_2 =:= 163; AlCase_2 =:= 168; AlCase_2 =:= 184; AlCase_2 =:= 185 -> xa_lean_push_regreg(Op, al_nth(1, Ins), al_nth(2, Ins), Acc);
        AlCase_3 when AlCase_3 =:= 2; AlCase_3 =:= 14; AlCase_3 =:= 38; AlCase_3 =:= 81; AlCase_3 =:= 95; AlCase_3 =:= 97; AlCase_3 =:= 106; AlCase_3 =:= 111; AlCase_3 =:= 114; AlCase_3 =:= 121; AlCase_3 =:= 126; AlCase_3 =:= 127; AlCase_3 =:= 134; AlCase_3 =:= 135; AlCase_3 =:= 143 -> xa_lean_push_regmem(Op, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        AlCase_4 when AlCase_4 =:= 3; AlCase_4 =:= 39; AlCase_4 =:= 72; AlCase_4 =:= 73; AlCase_4 =:= 74; AlCase_4 =:= 96; AlCase_4 =:= 98; AlCase_4 =:= 107; AlCase_4 =:= 115; AlCase_4 =:= 122; AlCase_4 =:= 128; AlCase_4 =:= 136; AlCase_4 =:= 144; AlCase_4 =:= 151 -> xa_lean_push_regmem(Op, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        4 -> xa_lean_push_movimm(al_nth(1, Ins), al_nth(2, Ins), Acc);
        142 -> xa_lean_push_memimm(142, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        5 -> xa_lean_push_br(5, al_nth(2, Ins), (Va + 6), Tbl, Acc);
        6 -> xa_lean_push_br8(6, al_nth(2, Ins), (Va + 2), Tbl, Acc);
        7 -> xa_lean_push_br(7, al_nth(1, Ins), (Va + 5), Tbl, Acc);
        8 -> xa_lean_push_br8(8, al_nth(1, Ins), (Va + 2), Tbl, Acc);
        9 -> xa_lean_push_br(9, al_nth(1, Ins), (Va + 5), Tbl, Acc);
        AlCase_5 when AlCase_5 =:= 10; AlCase_5 =:= 11; AlCase_5 =:= 12; AlCase_5 =:= 13; AlCase_5 =:= 31; AlCase_5 =:= 32; AlCase_5 =:= 33; AlCase_5 =:= 70 -> xa_lean_push_aluimm(Op, al_nth(1, Ins), al_nth(2, Ins), Acc);
        AlCase_6 when AlCase_6 =:= 15; AlCase_6 =:= 16 -> A1 = xa_lean_push_regreg(Op, al_nth(1, Ins), al_nth(1, Ins), Acc),
        xa_lean_push_br(Op, al_nth(2, Ins), (Va + 7), Tbl, A1);
        17 -> A1_1 = xa_lean_push_regreg(17, al_nth(2, Ins), al_nth(2, Ins), Acc),
        xa_lean_push_br(17, al_nth(1, Ins), (Va + 7), Tbl, A1_1);
        AlCase_7 when AlCase_7 =:= 18; AlCase_7 =:= 19; AlCase_7 =:= 57; AlCase_7 =:= 58; AlCase_7 =:= 59; AlCase_7 =:= 60; AlCase_7 =:= 61; AlCase_7 =:= 62; AlCase_7 =:= 63; AlCase_7 =:= 64; AlCase_7 =:= 65; AlCase_7 =:= 66; AlCase_7 =:= 238; AlCase_7 =:= 67; AlCase_7 =:= 138; AlCase_7 =:= 207 -> xa_lean_push_regreg(Op, al_nth(1, Ins), al_nth(1, Ins), Acc);
        20 -> xa_lean_push_aluimm(20, 0, al_nth(1, Ins), Acc);
        AlCase_8 when AlCase_8 =:= 34; AlCase_8 =:= 35; AlCase_8 =:= 36; AlCase_8 =:= 137; AlCase_8 =:= 183 -> xa_lean_push_shiftimm(Op, al_nth(1, Ins), al_nth(2, Ins), Acc);
        40 -> xa_lean_push_sib(40, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 0, xa_idx_disp(Ins), Acc);
        41 -> xa_lean_push_sib(41, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), 0, xa_idx_disp(Ins), Acc);
        42 -> xa_lean_push_sib(42, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 2, xa_idx_disp(Ins), Acc);
        120 -> xa_lean_push_sib(120, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 2, xa_idx_disp(Ins), Acc);
        43 -> xa_lean_push_sib(43, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), 2, xa_idx_disp(Ins), Acc);
        44 -> xa_lean_push_sib(44, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 3, xa_idx_disp(Ins), Acc);
        45 -> xa_lean_push_sib(45, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), 3, xa_idx_disp(Ins), Acc);
        187 -> xa_lean_push_sib(187, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), 0, xa_idx_disp(Ins), Acc);
        188 -> xa_lean_push_sib(188, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), 0, xa_idx_disp(Ins), Acc);
        AlCase_9 when AlCase_9 =:= 196; AlCase_9 =:= 197 -> xa_lean_push_sib(
            Op,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            al_nth(5, Ins),
            al_nth(4, Ins),
            Acc
        );
        AlCase_10 when AlCase_10 =:= 210; AlCase_10 =:= 211 -> case (not (is_number(al_nth(6, Ins)) andalso
            (not is_float(al_nth(6, Ins))) andalso
            (al_nth(6, Ins) >= 0) andalso
            (al_nth(6, Ins) =< 3))) of
            true -> xa_lean_push_invalid(Op, Acc);
            false -> case (Op =:= 210) of
                true -> xa_lean_push_sib(
                    210,
                    al_nth(1, Ins),
                    al_nth(2, Ins),
                    al_nth(3, Ins),
                    al_nth(5, Ins),
                    al_nth(4, Ins),
                    Acc
                );
                false -> xa_lean_push_sib(
                    211,
                    al_nth(3, Ins),
                    al_nth(1, Ins),
                    al_nth(2, Ins),
                    al_nth(5, Ins),
                    al_nth(4, Ins),
                    Acc
                )
            end
        end;
        190 -> case al_truthy(xa_be_x64_rmw_alu_p(al_nth(5, Ins))) of
            true -> xa_lean_push_sib(190, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), 0, al_nth(4, Ins), Acc);
            false -> xa_lean_push_invalid(190, Acc)
        end;
        71 -> xa_lean_push_aluimm(71, al_nth(2, Ins), al_nth(1, Ins), Acc);
        AlCase_11 when AlCase_11 =:= 76; AlCase_11 =:= 145 -> xa_lean_push_regreg(Op, al_nth(2, Ins), al_nth(3, Ins), Acc);
        148 -> xa_lean_push_sib(
            148,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            al_nth(4, Ins),
            al_nth(5, Ins),
            Acc
        );
        77 -> A1_2 = xa_lean_push_regreg(77, al_nth(1, Ins), al_nth(2, Ins), Acc),
        xa_lean_push_aluimm(77, al_nth(1, Ins), al_nth(3, Ins), A1_2);
        AlCase_12 when AlCase_12 =:= 108; AlCase_12 =:= 109; AlCase_12 =:= 110; AlCase_12 =:= 113; AlCase_12 =:= 123; AlCase_12 =:= 124; AlCase_12 =:= 125; AlCase_12 =:= 129; AlCase_12 =:= 130; AlCase_12 =:= 131; AlCase_12 =:= 161; AlCase_12 =:= 162; AlCase_12 =:= 212; AlCase_12 =:= 213 -> xa_lean_push_vex(Op, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        AlCase_13 when AlCase_13 =:= 112; AlCase_13 =:= 155; AlCase_13 =:= 157; AlCase_13 =:= 262 -> xa_lean_push_veximm(Op, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        AlCase_14 when AlCase_14 =:= 164; AlCase_14 =:= 214 -> xa_lean_push_vex(Op, al_nth(1, Ins), al_nth(2, Ins), al_nth(2, Ins), Acc);
        140 -> xa_lean_push_regreg(140, al_nth(2, Ins), al_nth(2, Ins), Acc);
        141 -> xa_lean_push_regreg(141, al_nth(1, Ins), al_nth(1, Ins), Acc);
        150 -> xa_lean_push_memimm(150, 0, al_nth(1, Ins), al_nth(2, Ins), Acc);
        _ -> xa_lean_push_invalid(Op, Acc)
    end.

%% Walk relaxed IR instructions tracking byte offsets to accumulate Lean 4 `RawEncCheck` items.
xa_lean_collect_ir_raw(Insts, Pos, Vbase, Tbl, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            Sz = xa_inst_size(Ins, Pos),
            Va = al_wrap((Vbase + Pos)),
            Nacc = xa_lean_inst_checks(Ins, Va, Tbl, Acc),
            xa_lean_collect_ir_raw(al_cdr(Insts), al_wrap((Pos + Sz)), Vbase, Tbl, Nacc)
    end.

%% Collect Lean 4 `RawEncCheck` items for VEX/SIMD, SHA-NI, SIB, and extended runtime instructions emitted by the shared runtime.
xa_lean_collect_rt_vex_loop(Insts, Pos, Vbase, Tbl, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            Sz = xa_inst_size(Ins, Pos),
            Op = al_car(Ins),
            case (((Op >= 106) andalso (Op =< 135)) orelse
                (Op =:= 142) orelse
                ((Op >= 151) andalso (Op =< 163)) orelse
                ((Op >= 40) andalso (Op =< 45)) orelse
                (Op =:= 187) orelse
                (Op =:= 188) orelse
                (Op =:= 190) orelse
                (Op =:= 196) orelse
                (Op =:= 197) orelse
                (Op =:= 210) orelse
                (Op =:= 211)) of
                true ->
                    Va = al_wrap((Vbase + Pos)),
                    Nacc = xa_lean_inst_checks(Ins, Va, Tbl, Acc),
                    xa_lean_collect_rt_vex_loop(al_cdr(Insts), al_wrap((Pos + Sz)), Vbase, Tbl, Nacc);
                false -> xa_lean_collect_rt_vex_loop(al_cdr(Insts), al_wrap((Pos + Sz)), Vbase, Tbl, Acc)
            end
    end.

%% Format a non-empty list of Lean 4 check terms as an indented `[ ... ]` list literal.
xa_lean_fmt_items_loop(Items, First, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> xa_join_rev(al_cons("  ]\n", Acc));
        false ->
            Pfx = case al_truthy(First) of
                true -> "  [ ";
                false -> "  , "
            end,
            xa_lean_fmt_items_loop(al_cdr(Items), nil, al_cons(xa_cat3(Pfx, al_car(Items), "\n"), Acc))
    end.

%% Format a list of Lean 4 `RawEncCheck` terms (or `[]` when empty).
xa_lean_fmt_checks(Items) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> "  []\n";
        false -> xa_lean_fmt_items_loop(Items, true, nil)
    end.

%% Wrap collected `RawEncCheck` items into a complete Lean 4 file proving `verifyRawIRStream` and `allRawEncBoundsOK`.
xa_lean_format_live_ir(Items) ->
    Hdr = "import alien_compiler_proofs\nopen AlienCompilerProofs\n\nnamespace AlienLiveIR\n\nset_option maxRecDepth 65536\nset_option maxHeartbeats 4000000\n\ndef liveIRChecks : List RawEncCheck :=\n",
    Body = xa_lean_fmt_checks(Items),
    Ftr = "\ntheorem live_ir_encoding_valid :\n    verifyRawIRStream liveIRChecks = true /\\\n    allRawEncBoundsOK liveIRChecks := by\n  have h : verifyRawIRStream liveIRChecks = true := by decide\n  exact And.intro h (verifyRawIRStream_sound liveIRChecks h)\n\n#print axioms live_ir_encoding_valid\n\nend AlienLiveIR\n",
    xa_cat3(Hdr, Body, Ftr).

%% Escape backslashes, quotes, and control characters when serializing IR string operands to S-expressions.
xa_ir_sexp_esc_loop(S, I, Start, N, Acc) ->
    case (I >= N) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> xa_cat3("\"", S, "\"");
                false ->
                    Tail = case (Start < N) of
                        true -> al_cons(al_sub(S, Start, N), Acc);
                        false -> Acc
                    end,
                    xa_join_rev(al_cons("\"", Tail))
            end;
        false ->
            C = al_at(S, I),
            Esc = case C of
                92 -> "\\\\";
                34 -> "\\\"";
                10 -> "\\n";
                13 -> "\\r";
                9 -> "\\t";
                _ -> nil
            end,
            case (Esc =:= nil orelse Esc =:= []) of
                true -> xa_ir_sexp_esc_loop(S, al_wrap((I + 1)), Start, N, Acc);
                false ->
                    A1 = case (Acc =:= nil orelse Acc =:= []) of
                        true -> al_cons("\"", Acc);
                        false -> Acc
                    end,
                    A2 = case (Start < I) of
                        true -> al_cons(al_sub(S, Start, I), A1);
                        false -> A1
                    end,
                    xa_ir_sexp_esc_loop(S, al_wrap((I + 1)), al_wrap((I + 1)), N, al_cons(Esc, A2))
            end
    end.

%% Serialize a string as a double-quoted escaped S-expression literal.
xa_ir_sexp_esc(S) ->
    xa_ir_sexp_esc_loop(S, 0, 0, al_len(S), nil).

%% Format a single IR instruction argument (number, string, bool, or symbol) as S-expression text.
xa_ir_sexp_arg(V) ->
    case is_number(V) of
        true -> al_str(V);
        false -> case is_list(V) of
            true -> xa_ir_sexp_esc(V);
            false -> case (V =:= nil orelse V =:= []) of
                true -> "nil";
                false -> case (V =:= true) of
                    true -> "t";
                    false -> case is_atom(V) of
                        true -> al_str(V);
                        false -> xa_ir_sexp_esc(al_str(V))
                    end
                end
            end
        end
    end.

%% Format remaining operands of an instruction with 4+ arguments into an S-expression line.
xa_ir_sexp_args_loop(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_join_rev(al_cons(")\n", Acc));
        false -> xa_ir_sexp_args_loop(al_cdr(Args), [xa_ir_sexp_arg(al_car(Args)) | al_cons(" ", Acc)])
    end.

%% Format one IR instruction tuple as a single-line S-expression (summarizing opcode 48 ASCII blobs by byte length).
xa_ir_sexp_inst(Ins) ->
    Op = al_car(Ins),
    case (Op =:= 48) of
        true ->
            Arg = al_nth(1, Ins),
            N = case is_list(Arg) of
                true -> al_len(Arg);
                false -> case is_number(Arg) of
                    true -> Arg;
                    false -> 0
                end
            end,
            xa_cat3("(48 ", al_str(N), ")\n");
        false ->
            Args = al_cdr(Ins),
            case (Args =:= nil orelse Args =:= []) of
                true -> xa_cat3("(", al_str(Op), ")\n");
                false ->
                    A0 = xa_ir_sexp_arg(al_car(Args)),
                    R1 = al_cdr(Args),
                    case (R1 =:= nil orelse R1 =:= []) of
                        true -> xa_cat5("(", al_str(Op), " ", A0, ")\n");
                        false ->
                            A1 = xa_ir_sexp_arg(al_car(R1)),
                            R2 = al_cdr(R1),
                            case (R2 =:= nil orelse R2 =:= []) of
                                true -> xa_cat4(xa_cat4("(", al_str(Op), " ", A0), " ", A1, ")\n");
                                false ->
                                    A2 = xa_ir_sexp_arg(al_car(R2)),
                                    R3 = al_cdr(R2),
                                    case (R3 =:= nil orelse R3 =:= []) of
                                        true -> xa_cat4(xa_cat4("(", al_str(Op), " ", A0), xa_cat3(" ", A1, " "), A2, ")\n");
                                        false -> xa_ir_sexp_args_loop(Args, [al_str(Op) | ["("]])
                                    end
                            end
                    end
            end
    end.

%% Serialize a list of IR instructions into an S-expression list body.
xa_ir_sexp_list_loop(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> xa_join_rev(al_cons(")", Acc));
        false -> xa_ir_sexp_list_loop(al_cdr(Insts), al_cons(xa_ir_sexp_inst(al_car(Insts)), Acc))
    end.

%% Serialize an IR instruction sequence as a parenthesized S-expression list.
xa_ir_sexp_list(Insts) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> "()";
        false -> xa_ir_sexp_list_loop(Insts, ["(\n"])
    end.

%% Assemble a raw code-IR instruction list directly into a minimal packed ELF64 binary (used by encoder/oracle tests).
xa_assemble_raw_ir_elf(Codeinsts) ->
    xa_emit_elf_packed(Codeinsts, nil, 0).

%% Emit GNU assembler (`.s`) text for a raw code-IR instruction list to `out-path`.
% !caps: !fs-rw
xa_emit_raw_ir_gas_to(Codeinsts, OutPath) ->
    Txt = xa_emit_gas(Codeinsts, nil, 0),
    _ = write_file(OutPath, Txt),
    "OK".

%% Return the byte length represented by one encoded assembler chunk (string, negative zero-fill, or packed word).
xa_enc_chunk_len(Ch) ->
    case is_list(Ch) of
        true -> al_len(Ch);
        false -> case (Ch < 0) of
            true -> (0 - Ch);
            false -> (Ch bsr 56)
        end
    end.

%% Sum the encoded byte lengths of all chunks produced for a single IR instruction.
xa_enc_chunks_len(Chs, Acc) ->
    case (Chs =:= nil orelse Chs =:= []) of
        true -> Acc;
        false -> xa_enc_chunks_len(al_cdr(Chs), (Acc + xa_enc_chunk_len(al_car(Chs))))
    end.

%% Verify every instruction's `xa-inst-size` prediction matches its actual `xa-enc-inst-raw` byte length and final `codeend`.
xa_check_enc_sizes_loop(Insts, Pos, Codeend, Tbl, Idx) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true ->
            case (not (Pos =:= Codeend)) of
                true -> error(xa_cat4("enc-size total mismatch: pos=", al_str(Pos), " codeend=", al_str(Codeend)));
                false -> ("OK:" ++ al_str(Idx))
            end;
        false ->
            Ins = al_car(Insts),
            Sz = xa_inst_size(Ins, Pos),
            Va = (4194304 + Pos),
            Chs = xa_enc_inst_raw(Ins, Va, Tbl, nil),
            Actual = xa_enc_chunks_len(Chs, 0),
            case (not (Actual =:= Sz)) of
                true ->
                    error(xa_cat5(
    xa_cat4("enc-size mismatch at idx=", al_str(Idx), " op=", al_str(al_car(Ins))),
    " expected=",
    al_str(Sz),
    " actual=",
    al_str(Actual)
));
                false -> xa_check_enc_sizes_loop(al_cdr(Insts), (Pos + Sz), Codeend, Tbl, (Idx + 1))
            end
    end.

%% Self-check that relaxation size predictions match exact emitted machine-code sizes for an IR sequence.
xa_check_enc_sizes(Codeinsts) ->
    Ninsts = xa_norm_insts(Codeinsts),
    Codeoff = xa_elf_code_off(),
    Rel = xa_relax_code_chunk(Ninsts, Codeoff, 4194304, nil),
    Codeend = al_car(Rel),
    Tbl1 = al_nth(1, Rel),
    Rcode = al_nth(2, Rel),
    xa_check_enc_sizes_loop(Rcode, Codeoff, Codeend, Tbl1, 0).

%% Hex texts of the x86-64 encodings of code-IR instructions `insts` laid out from address 0 (label alist `lbls`), one
%% per instruction: the encoder side of the linker length-decoder tiling self-test (tests/compiler/w13c_abi_entry_test).
xa_ir_enc_tile_hex(Insts, Lbls) ->
    xa_ir_enc_tile_loop(Insts, 0, Lbls, nil).

%% Encoding loop of xa-ir-enc-tile-hex at address `pos`.
xa_ir_enc_tile_loop(Insts, Pos, Lbls, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Chs = lists:reverse(xa_enc_inst_raw(al_car(Insts), Pos, Lbls, nil)),
            xa_ir_enc_tile_loop(
                al_cdr(Insts),
                al_wrap((Pos + xa_enc_chunks_len(Chs, 0))),
                Lbls,
                al_cons(xa_chunks_to_hex_safe(Chs), Acc)
            )
    end.

%% SHA-256 round constants.
xa_xif_sha_k() ->
    al_vec([
        1116352408,
        1899447441,
        3049323471,
        3921009573,
        961987163,
        1508970993,
        2453635748,
        2870763221,
        3624381080,
        310598401,
        607225278,
        1426881987,
        1925078388,
        2162078206,
        2614888103,
        3248222580,
        3835390401,
        4022224774,
        264347078,
        604807628,
        770255983,
        1249150122,
        1555081692,
        1996064986,
        2554220882,
        2821834349,
        2952996808,
        3210313671,
        3336571891,
        3584528711,
        113926993,
        338241895,
        666307205,
        773529912,
        1294757372,
        1396182291,
        1695183700,
        1986661051,
        2177026350,
        2456956037,
        2730485921,
        2820302411,
        3259730800,
        3345764771,
        3516065817,
        3600352804,
        4094571909,
        275423344,
        430227734,
        506948616,
        659060556,
        883997877,
        958139571,
        1322822218,
        1537002063,
        1747873779,
        1955562222,
        2024104815,
        2227730452,
        2361852424,
        2428436474,
        2756734187,
        3204031479,
        3329325298
    ]).

%% 32-bit right rotation of `x` by `n`.
xa_xif_rotr(X, N) ->
    ((X bsr (N band 63)) bor al_wrap(((X band al_wrap((al_wrap((1 bsl (N band 63))) - 1))) bsl (al_wrap((32 - N)) band 63)))).

%% Message bytes of string `s` (positions `i..`) consed in reverse onto `acc`.
xa_xif_sha_bytes(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_xif_sha_bytes(S, al_wrap((I + 1)), N, al_cons(al_at(S, I), Acc))
    end.

%% `k` zero bytes consed onto `acc`.
xa_xif_sha_zeros(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_xif_sha_zeros(al_wrap((K - 1)), al_cons(0, Acc))
    end.

%% Big-endian bytes of the 64-bit bit length `bits`, the last `k` of them consed onto `acc` (low byte first).
xa_xif_sha_len(Bits, K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_xif_sha_len((Bits bsr 8), al_wrap((K - 1)), al_cons((Bits band 255), Acc))
    end.

%% Padded message of `s` as a byte vector (a multiple of 64 bytes).
xa_xif_sha_pad(S) ->
    N = al_len(S),
    R0 = al_cons(128, xa_xif_sha_bytes(S, 0, N, nil)),
    Z = (al_wrap((56 - al_mod(al_wrap((N + 1)), 64))) band 63),
    R1 = xa_xif_sha_zeros(Z, R0),
    xa_air_list_to_vec(xa_rev_prepend(R1, xa_xif_sha_len(al_wrap((N * 8)), 8, nil))).

%% Message schedule word `t` of the block at byte offset `off`, from the reversed list `ws` of words `0..t-1`.
xa_xif_sha_w(M, Off, T, Ws) ->
    case (T < 16) of
        true -> (al_wrap((al_at(M, al_wrap((Off + al_wrap((4 * T))))) bsl 24)) bor (al_wrap((al_at(M, al_wrap((Off + al_wrap((al_wrap((4 * T)) + 1))))) bsl 16)) bor (al_wrap((al_at(M, al_wrap((Off + al_wrap((al_wrap((4 * T)) + 2))))) bsl 8)) bor al_at(M, al_wrap((Off + al_wrap((al_wrap((4 * T)) + 3))))))));
        false ->
            W2 = al_nth(1, Ws),
            W7 = al_nth(6, Ws),
            W15 = al_nth(14, Ws),
            W16 = al_nth(15, Ws),
            S0 = (xa_xif_rotr(W15, 7) bxor (xa_xif_rotr(W15, 18) bxor (W15 bsr 3))),
            S1 = (xa_xif_rotr(W2, 17) bxor (xa_xif_rotr(W2, 19) bxor (W2 bsr 10))),
            (al_wrap((al_wrap((W16 + S0)) + al_wrap((W7 + S1)))) band 4294967295)
    end.

%% The 64 schedule words of the block at `off`, in reverse order.
xa_xif_sha_sched(M, Off, T, Ws) ->
    case (T >= 64) of
        true -> Ws;
        false -> xa_xif_sha_sched(M, Off, al_wrap((T + 1)), al_cons(xa_xif_sha_w(M, Off, T, Ws), Ws))
    end.

%% Compression rounds `t..63` over the working state `st` (`(a b c d e f g h)`) with schedule vector `w`.
xa_xif_sha_rounds(St, W, T, K) ->
    case (T >= 64) of
        true -> St;
        false ->
            A = al_nth(0, St),
            B = al_nth(1, St),
            C = al_nth(2, St),
            D = al_nth(3, St),
            E = al_nth(4, St),
            F = al_nth(5, St),
            G = al_nth(6, St),
            H = al_nth(7, St),
            S1 = (xa_xif_rotr(E, 6) bxor (xa_xif_rotr(E, 11) bxor xa_xif_rotr(E, 25))),
            Ch = ((E band F) bxor ((E bxor 4294967295) band G)),
            T1 = (al_wrap((al_wrap((H + S1)) + al_wrap((Ch + al_wrap((al_at(K, T) + al_at(W, T))))))) band 4294967295),
            S0 = (xa_xif_rotr(A, 2) bxor (xa_xif_rotr(A, 13) bxor xa_xif_rotr(A, 22))),
            Mj = ((A band B) bxor ((A band C) bxor (B band C))),
            T2 = (al_wrap((S0 + Mj)) band 4294967295),
            xa_xif_sha_rounds(
                [(al_wrap((T1 + T2)) band 4294967295), A, B, C, (al_wrap((D + T1)) band 4294967295), E, F, G],
                W,
                al_wrap((T + 1)),
                K
            )
    end.

%% Pairwise 32-bit sums of state lists `xs` and `ys`.
xa_xif_sha_add(Xs, Ys, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_xif_sha_add(
                al_cdr(Xs),
                al_cdr(Ys),
                al_cons((al_wrap((al_car(Xs) + al_car(Ys))) band 4294967295), Acc)
            )
    end.

%% Hash state after the blocks of padded message `m` from byte offset `off`.
xa_xif_sha_blocks(M, Off, Hs, K) ->
    case (Off >= al_len(M)) of
        true -> Hs;
        false ->
            W = xa_air_list_to_vec(lists:reverse(xa_xif_sha_sched(M, Off, 0, nil))),
            xa_xif_sha_blocks(
                M,
                al_wrap((Off + 64)),
                xa_xif_sha_add(Hs, xa_xif_sha_rounds(Hs, W, 0, K), nil),
                K
            )
    end.

%% Eight lowercase hex digits of the 32-bit word `x`, consed onto `acc` for xa-join-rev.
xa_xif_sha_hex8(X, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false ->
            xa_xif_sha_hex8(
                X,
                al_wrap((I - 1)),
                al_cons(al_sub("0123456789abcdef", ((X bsr (al_wrap((4 * I)) band 63)) band 15), al_wrap((((X bsr (al_wrap((4 * I)) band 63)) band 15) + 1))), Acc)
            )
    end.

%% Lowercase hex SHA-256 digest of the byte string `s`.
xa_xif_sha256_hex(S) ->
    Hs = xa_xif_sha_blocks(
        xa_xif_sha_pad(S),
        0,
        [1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225],
        xa_xif_sha_k()
    ),
    xa_join_rev(xa_xif_sha_hex_loop(Hs, nil)).

%% Hex digits of every state word of `hs`, consed in order for xa-join-rev.
xa_xif_sha_hex_loop(Hs, Acc) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> Acc;
        false -> xa_xif_sha_hex_loop(al_cdr(Hs), xa_xif_sha_hex8(al_car(Hs), 7, Acc))
    end.

%% True for one record field `(key ...)` whose key is `k`.
xa_xif_abi_field_p(F, K) ->
    ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (string:lowercase(al_str(al_car(F))) =:= K)).

%% Field `(k ...)` of `abi-entry` record `m`, else nil.
xa_xif_abi_field(M, K) ->
    case (not (is_list(M) andalso M =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_xif_abi_field_p(al_car(M), K)) of
            true -> al_car(M);
            false -> xa_xif_abi_field(al_cdr(M), K)
        end
    end.

%% True for an `(abi-entry ...)` record form.
xa_xif_abi_entry_p(M) ->
    ((is_list(M) andalso M =/= []) andalso
        is_atom(al_car(M)) andalso
        (string:lowercase(al_str(al_car(M))) =:= "abi-entry")).

%% Record fields of `m` (after the head and the two names) without the `obj` field.
xa_xif_abi_no_obj(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_xif_abi_field_p(al_car(Fs), "obj")) of
            true -> xa_xif_abi_no_obj(al_cdr(Fs), Acc);
            false -> xa_xif_abi_no_obj(al_cdr(Fs), al_cons(al_car(Fs), Acc))
        end
    end.

%% `<h16>` of `abi-entry` record `m`: the first 16 hex digits of the SHA-256 of its canonical text without the
%% worker symbol and the `obj` field.
xa_xif_abi_entry_h16(M) ->
    al_sub(xa_xif_sha256_hex(xa_std_format_sexp(['abi-entry' | al_cons(al_nth(1, M), xa_xif_abi_no_obj(al_cdr(al_cdr(al_cdr(M))), nil))])), 0, 16).

%% Hidden global alias `__air_w_<h16>_<name>` of `abi-entry` record `m`.
xa_xif_abi_entry_wsym(M) ->
    ("__air_w_" ++ (xa_xif_abi_entry_h16(M) ++ ("_" ++ al_nth(1, M)))).

%% Record of a finalized worker of `name` in provider module `prov`: its kind, ordered parameter and result reps,
%% dropped guards `(I FACT)`, the importer-visible target triple and semantic options, and the provider object hash.
xa_xif_abi_entry_mk(Name, Prov, Kind, Params, Rets, Dropped, Target, Opts, Obj) ->
    M0 = [
        'abi-entry',
        Name,
        "",
        [abi, 1],
        [provider, Prov],
        [target, Target],
        [opts, Opts],
        [obj, Obj],
        ['worker-kind', al_sym(Kind)],
        al_cons(params, Params),
        al_cons(rets, Rets),
        al_cons('dropped-guards', Dropped)
    ],
    ['abi-entry' | [Name | al_cons(xa_xif_abi_entry_wsym(M0), al_cdr(al_cdr(al_cdr(M0))))]].

%% XIF1 metadata line of record `m`.
xa_xif_abi_entry_line(M) ->
    ("M " ++ (xa_xif_esc_line(xa_std_format_sexp(M)) ++ "\n")).

%% True when every element of `xs` is a rep symbol (`val`, `i64`, `f64`).
xa_xif_abi_reps_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (is_atom(al_car(Xs)) andalso
                al_truthy(begin
                    R = al_str(al_car(Xs)),
                    ((R =:= "val") orelse (R =:= "i64") orelse (R =:= "f64"))
                end)) of
                true -> xa_xif_abi_reps_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% True when every element of `xs` is a dropped guard `(I FACT)` with a non-negative index.
xa_xif_abi_guards_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Xs)) andalso
                is_number(al_car(al_car(Xs))) andalso
                (al_car(al_car(Xs)) >= 0) andalso
                al_pairp(al_cdr(al_car(Xs)))) of
                true -> xa_xif_abi_guards_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Count `(ngpr . nfp)` representations in rep list `rs`.
xa_xif_abi_cnt_reps(Rs, Ng, Nf) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> al_cons(Ng, Nf);
        false -> case (al_str(al_car(Rs)) =:= "f64") of
            true -> xa_xif_abi_cnt_reps(al_cdr(Rs), Ng, al_wrap((Nf + 1)));
            false -> xa_xif_abi_cnt_reps(al_cdr(Rs), al_wrap((Ng + 1)), Nf)
        end
    end.

%% True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency.
xa_xif_abi_worker_kind_ok_p(K, Tgt, Ps, Rs) ->
    Nrs = xa_list_len(Rs),
    Nps = xa_list_len(Ps),
    Rc = xa_xif_abi_cnt_reps(Rs, 0, 0),
    Ng = al_car(Rc),
    Nf = al_cdr(Rc),
    Win64 = ((string_find(Tgt, "windows", 0) >= 0) orelse (Tgt =:= "win64")),
    X64 = case Win64 of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((string_find(Tgt, "x86_64", 0) >= 0) orelse (string_find(Tgt, "x86-64", 0) >= 0))
    end,
    MvOk = ((Nrs >= 2) andalso
        (Nrs =< 8) andalso
        ((not al_truthy(X64)) orelse (Ng =< 4)) andalso
        ((not al_truthy(Win64)) orelse (Nf =< 6))),
    V2Ok = ((not al_truthy(Win64)) andalso (Nps =< 32) andalso (al_cdr(xa_xif_abi_cnt_reps(Ps, 0, 0)) > 0)),
    case ((K =:= "raw-f64") orelse (K =:= "raw-f64+unchecked")) of
        true -> ((Nrs =:= 1) andalso ((al_cdr(xa_xif_abi_cnt_reps(Ps, 0, 0)) > 0) orelse (Nf > 0)));
        false -> case (K =:= "unchecked") of
            true -> (Nrs =:= 1);
            false -> case ((K =:= "raw-f64-v2") orelse (K =:= "raw-f64-v2+unchecked")) of
                true -> case (Nrs =:= 1) of true -> V2Ok; false -> nil end;
                false -> case ((K =:= "raw-mv") orelse (K =:= "raw-mv+unchecked")) of
                    true -> MvOk;
                    false -> case ((K =:= "raw-f64-v2+raw-mv") orelse (K =:= "raw-f64-v2+raw-mv+unchecked")) of
                        true -> case al_truthy(MvOk) of true -> V2Ok; false -> nil end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% True for a well-formed, current `abi-entry` record: ABI version 1, string names, a provider module, a 64-digit
%% `obj`, a known worker kind with target-consistent reps, dropped guards, and a worker symbol equal to the recomputed alias.
xa_xif_abi_entry_valid_p(M) ->
    Ab = xa_xif_abi_field(M, "abi"),
    Pv = xa_xif_abi_field(M, "provider"),
    Tg = xa_xif_abi_field(M, "target"),
    Op = xa_xif_abi_field(M, "opts"),
    Ob = xa_xif_abi_field(M, "obj"),
    Wk = xa_xif_abi_field(M, "worker-kind"),
    Ps = xa_xif_abi_field(M, "params"),
    Rs = xa_xif_abi_field(M, "rets"),
    Dg = xa_xif_abi_field(M, "dropped-guards"),
    case al_truthy(xa_xif_abi_entry_p(M)) of
        true ->
            case al_truthy(xa_proper_list_p(M)) of
                true ->
                    case is_list(al_nth(1, M)) of
                        true ->
                            case is_list(al_nth(2, M)) of
                                true ->
                                    case (is_list(Ab) andalso Ab =/= []) of
                                        true ->
                                            case (al_nth(1, Ab) =:= 1) of
                                                true ->
                                                    case (is_list(Pv) andalso Pv =/= []) of
                                                        true ->
                                                            case is_list(al_nth(1, Pv)) of
                                                                true ->
                                                                    case (al_len(al_nth(1, Pv)) > 0) of
                                                                        true ->
                                                                            case (is_list(Tg) andalso Tg =/= []) of
                                                                                true ->
                                                                                    case is_list(al_nth(1, Tg)) of
                                                                                        true ->
                                                                                            case (is_list(Op) andalso Op =/= []) of
                                                                                                true ->
                                                                                                    case is_list(al_nth(1, Op)) of
                                                                                                        true ->
                                                                                                            case (is_list(Ob) andalso Ob =/= []) of
                                                                                                                true ->
                                                                                                                    case is_list(al_nth(1, Ob)) of
                                                                                                                        true ->
                                                                                                                            case (al_len(al_nth(1, Ob)) =:= 64) of
                                                                                                                                true ->
                                                                                                                                    case (is_list(Ps) andalso Ps =/= []) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xa_xif_abi_reps_p(al_cdr(Ps))) of
                                                                                                                                                true ->
                                                                                                                                                    case (is_list(Rs) andalso Rs =/= []) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xa_xif_abi_reps_p(al_cdr(Rs))) of
                                                                                                                                                                true ->
                                                                                                                                                                    case (is_list(Dg) andalso Dg =/= []) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xa_xif_abi_guards_p(al_cdr(Dg))) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case (is_list(Wk) andalso Wk =/= []) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_pairp(al_cdr(Wk)) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case al_null(al_cdr(al_cdr(Wk))) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case is_atom(al_nth(1, Wk)) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case al_truthy(xa_xif_abi_worker_kind_ok_p(al_str(al_nth(1, Wk)), al_nth(1, Tg), al_cdr(Ps), al_cdr(Rs))) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            (al_nth(2, M) =:= xa_xif_abi_entry_wsym(M));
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
    end.

%% True for an interface item `(xif-meta (abi-entry ...))`.
xa_xif_abi_item_p(It) ->
    case al_truthy(xa_xif_item_kind_p(It, "xif-meta")) of
        true ->
            case al_pairp(al_cdr(It)) of true -> xa_xif_abi_entry_p(al_nth(1, It)); false -> nil end;
        false -> nil
    end.

%% Items `items` without every stale `abi-entry` record (malformed, another ABI version, or a worker symbol that no
%% longer matches the record), consed in order onto `acc`.
xa_xif_abi_entry_stale_loop(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_xif_abi_item_p(al_car(Items))) andalso
            (not al_truthy(xa_xif_abi_entry_valid_p(al_nth(1, al_car(Items)))))) of
            true -> xa_xif_abi_entry_stale_loop(al_cdr(Items), Acc);
            false -> xa_xif_abi_entry_stale_loop(al_cdr(Items), al_cons(al_car(Items), Acc))
        end
    end.

%% Interface items of an XAO unit without its stale XIF1 `abi-entry` records, so a rebuilt importer never depends on a
%% stale record and calls the checked entry; items without any record come back unchanged (`eq`).
xa_xif_abi_entry_stale_items(Items) ->
    case al_truthy(xa_xif_abi_any_p(Items)) of
        true -> xa_xif_abi_entry_stale_loop(Items, nil);
        false -> Items
    end.

%% True when some item of `items` is an `abi-entry` record.
xa_xif_abi_any_p(Items) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false -> case al_truthy(xa_xif_abi_item_p(al_car(Items))) of
            true -> true;
            false -> xa_xif_abi_any_p(al_cdr(Items))
        end
    end.

%% XIF1 `abi-entry` self-test: SHA-256 known answers (empty, `abc`, the 56-byte two-block vector, 64 `a`s), a built
%% record validates and its alias carries the recomputed `<h16>` (independent of `obj`, dependent on the provider), tampered or foreign-version records are invalid,
%% and the stale filter drops exactly the invalid records. Returns the failing labels (nil when all pass).
xa_xif_abi_entry_selftest() ->
    Obj = "0000000000000000000000000000000000000000000000000000000000000000",
    R = xa_xif_abi_entry_mk(
        "rows",
        "m1",
        "unchecked",
        [val, val, val],
        [val],
        [[0, ['len-lin', 1, [1, 1]]]],
        "x86_64-linux",
        "o2",
        Obj
    ),
    R2 = xa_xif_abi_entry_mk(
        "rows",
        "m2",
        "unchecked",
        [val, val, val],
        [val],
        [[0, ['len-lin', 1, [1, 1]]]],
        "x86_64-linux",
        "o2",
        Obj
    ),
    BadName = ['abi-entry' | al_cons("other", al_cdr(al_cdr(R)))],
    BadAbi = xa_xif_abi_st_set(R, "abi", [abi, 2]),
    BadW64V2 = xa_xif_abi_entry_mk(
        "k",
        "m1",
        "raw-f64-v2",
        [f64, f64],
        [f64],
        nil,
        "x86_64-pc-windows-msvc",
        "o2",
        Obj
    ),
    BadX64Mv = xa_xif_abi_entry_mk(
        "k",
        "m1",
        "raw-mv",
        [i64],
        [i64, i64, i64, i64, i64],
        nil,
        "x86_64-linux",
        "o2",
        Obj
    ),
    BadW64Mvf = xa_xif_abi_entry_mk(
        "k",
        "m1",
        "raw-mv",
        [f64],
        [f64, f64, f64, f64, f64, f64, f64],
        nil,
        "x86_64-pc-windows-msvc",
        "o2",
        Obj
    ),
    WkStr0 = xa_xif_abi_st_set(R, "worker-kind", ['worker-kind', "unchecked"]),
    WkStr = ['abi-entry' | ["rows" | al_cons(xa_xif_abi_entry_wsym(WkStr0), al_cdr(al_cdr(al_cdr(WkStr0))))]],
    WkExt0 = xa_xif_abi_st_set(R, "worker-kind", ['worker-kind', unchecked, extra]),
    WkExt = ['abi-entry' | ["rows" | al_cons(xa_xif_abi_entry_wsym(WkExt0), al_cdr(al_cdr(al_cdr(WkExt0))))]],
    Items = [['xif-meta', R], ['xif-sig', "f", 1, nil], ['xif-meta', BadName], ['xif-meta', BadAbi]],
    Cs = [
        al_cons("sha-empty", (xa_xif_sha256_hex("") =:= "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")),
        al_cons("sha-abc", (xa_xif_sha256_hex("abc") =:= "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")),
        al_cons("sha-2blk", (xa_xif_sha256_hex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq") =:= "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1")),
        al_cons("sha-64a", (xa_xif_sha256_hex("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa") =:= "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb")),
        al_cons("valid", xa_xif_abi_entry_valid_p(R)),
        al_cons("alias", (al_nth(2, R) =:= ("__air_w_" ++ (xa_xif_abi_entry_h16(R) ++ "_rows")))),
        al_cons("obj-free-h16", (xa_xif_abi_entry_h16(R) =:= xa_xif_abi_entry_h16(
            xa_xif_abi_st_set(
                R,
                "obj",
                [obj, "1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f"]
            )
        ))),
        al_cons("provider-h16", case al_truthy(xa_xif_abi_entry_valid_p(R2)) of
            true ->
                (not (al_nth(2, R) =:= al_nth(2, R2)));
            false -> nil
        end),
        al_cons("no-provider", (not al_truthy(xa_xif_abi_entry_valid_p(xa_xif_abi_st_set(R, "provider", [provider, ""]))))),
        al_cons("tampered", (not al_truthy(xa_xif_abi_entry_valid_p(BadName)))),
        al_cons("version", (not al_truthy(xa_xif_abi_entry_valid_p(BadAbi)))),
        al_cons("win64-v2", (not al_truthy(xa_xif_abi_entry_valid_p(BadW64V2)))),
        al_cons("x64-mv5g", (not al_truthy(xa_xif_abi_entry_valid_p(BadX64Mv)))),
        al_cons("win64-mv7f", (not al_truthy(xa_xif_abi_entry_valid_p(BadW64Mvf)))),
        al_cons("wk-str", (not al_truthy(xa_xif_abi_entry_valid_p(WkStr)))),
        al_cons("wk-extra", (not al_truthy(xa_xif_abi_entry_valid_p(WkExt)))),
        al_cons("stale", (xa_xif_abi_entry_stale_items(Items) =:= [al_car(Items), al_nth(1, Items)])),
        al_cons("no-records-eq", begin
            Xs = [['xif-sig', "f", 1, nil]],
            (xa_xif_abi_entry_stale_items(Xs) =:= Xs)
        end)
    ],
    xa_xif_abi_st_fails(Cs, nil).

%% Record `m` with its field `k` replaced by `f`.
xa_xif_abi_st_set(M, K, F) ->
    [al_car(M) | [al_nth(1, M) | al_cons(al_nth(2, M), xa_xif_abi_st_set_loop(al_cdr(al_cdr(al_cdr(M))), K, F, nil))]].

%% Field replacement loop of xa-xif-abi-st-set.
xa_xif_abi_st_set_loop(Fs, K, F, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_xif_abi_field_p(al_car(Fs), K)) of
            true -> xa_xif_abi_st_set_loop(al_cdr(Fs), K, F, al_cons(F, Acc));
            false -> xa_xif_abi_st_set_loop(al_cdr(Fs), K, F, al_cons(al_car(Fs), Acc))
        end
    end.

%% Labels of the failing `(label . ok)` cases of `cs`.
xa_xif_abi_st_fails(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(al_cdr(al_car(Cs))) of
            true -> xa_xif_abi_st_fails(al_cdr(Cs), Acc);
            false -> xa_xif_abi_st_fails(al_cdr(Cs), al_cons(al_car(al_car(Cs)), Acc))
        end
    end.

%% Parse a non-negative decimal integer string into a fixnum (defaults to 0 on empty/non-digit input).
xa_xao_parse_uid_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xa_xao_parse_uid_loop(S, al_wrap((I + 1)), N, ((Acc * 10) + (C - 48)));
                false -> 0
            end
    end.

%% Convert a unit-index string argument into its non-negative integer unit id.
xa_xao_parse_uid(S) ->
    case (is_list(S) andalso (al_len(S) > 0)) of
        true -> xa_xao_parse_uid_loop(S, 0, al_len(S), 0);
        false -> 0
    end.

%% Tail-recursively walk a worklist of form lists to test whether any `(import ...)` declaration appears.
xa_xao_unit_has_import_stk(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xa_xao_unit_has_import_stk(al_cdr(Stk));
            false -> F = al_car(al_car(Stk)),
            Rest = al_cdr(al_car(Stk)),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "import")) of
                true -> true;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                    al_pairp(al_cdr(F))) of
                    true -> xa_xao_unit_has_import_stk([al_cdr(al_cdr(F)) | al_cons(Rest, al_cdr(Stk))]);
                    false -> xa_xao_unit_has_import_stk(al_cons(Rest, al_cdr(Stk)))
                end
            end
        end
    end.

%% Check whether a unit's top-level or module-body forms contain any `(import ...)` declaration.
xa_xao_unit_has_import_p(Forms) ->
    xa_xao_unit_has_import_stk([Forms]).

%% Collect lowercase export names from `(export ...)` forms inside a module body into an AVL set.
xa_xao_mod_export_set(Body, Acc) ->
    case al_null((is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "export")) of
                true -> xa_xao_mod_export_set(al_cdr(Body), xa_xao_mod_export_syms(al_cdr(F), Acc));
                false -> xa_xao_mod_export_set(al_cdr(Body), Acc)
            end
    end.

%% Insert each symbol in an `(export ...)` tail into `acc`.
xa_xao_mod_export_syms(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            xa_xao_mod_export_syms(
                al_cdr(Xs),
                case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                    true -> xa_avl_put(string:lowercase(al_str(X)), true, Acc);
                    false -> Acc
                end
            )
    end.

%% Return true if any `defmacro` inside a module body is exported, malformed, reserved, nested, or macro-generating.
xa_xao_mod_body_exp_mac_p(Body, Exps) ->
    case al_null((is_list(Body) andalso Body =/= [])) of
        true -> nil;
        false ->
            F = al_car(Body),
            case al_truthy(xa_umac_form_is_defmacro_p(F)) of
                true -> case (al_null(xa_proper_list_p(F)) orelse (xa_list_len(F) < 4) orelse al_null(is_atom(al_nth(1, F)))) of
                    true -> true;
                    false ->
                        Mnm = string:lowercase(al_str(al_nth(1, F))),
                        AllS = xa_umac_all_syms_loop([al_cdr(al_cdr(al_cdr(F)))], nil),
                        case (al_truthy(xa_umac_reserved_p(Mnm)) orelse
                            (not al_null(xa_avl_get(Mnm, Exps))) orelse
                            al_truthy(xa_xao_sym_in_list_p("defmacro", AllS))) of
                            true -> true;
                            false -> xa_xao_mod_body_exp_mac_p(al_cdr(Body), Exps)
                        end
                end;
                false -> case al_truthy(xa_umac_has_defmacro_p([F])) of
                    true -> true;
                    false -> xa_xao_mod_body_exp_mac_p(al_cdr(Body), Exps)
                end
            end
    end.

%% Return true if `forms` contains any top-level, exported-module, nested, malformed, or macro-generating `defmacro`.
xa_xao_unit_has_exp_mac_p(Forms) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case al_truthy(xa_umac_form_is_defmacro_p(F)) of
                true -> true;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_nth(1, F))) of
                    true -> Body = al_cdr(al_cdr(F)),
                    case al_truthy(xa_xao_mod_body_exp_mac_p(Body, xa_xao_mod_export_set(Body, nil))) of
                        true -> true;
                        false -> xa_xao_unit_has_exp_mac_p(al_cdr(Forms))
                    end;
                    false -> case al_truthy(xa_umac_has_defmacro_p([F])) of
                        true -> true;
                        false -> xa_xao_unit_has_exp_mac_p(al_cdr(Forms))
                    end
                end
            end
    end.

%% True only for non-overridable syntax/special forms that cannot be shadowed by top-level user definitions.
xa_xao_special_form_p(Nm) ->
    case xa_str_in(
        Nm,
        "t",
        "nil",
        "quote",
        "quasiquote",
        "unquote",
        "unquote-splicing",
        "if",
        "cond",
        "let",
        "let*",
        "progn"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_str_in(Nm, "begin", "and", "or", "not", "lambda", "case", "match", "bind", "values")
    end.

%% Collect top-level (non-module) public def/struct/data/type/defmacro names defined in a unit into a list of lowercase
%% strings; macro names let a sibling's macro-time use of this unit's macro force the full prelude.
xa_xao_collect_pub_defs(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> xa_avl_keys_stk([Acc], nil)
            end;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xa_proper_list_p(F)) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (((Hn =:= "def") orelse (Hn =:= "defun")) andalso (not al_null(xa_def_hdr_name(al_nth(1, F))))) of
                        true -> xa_xao_collect_pub_defs(
                            al_cdr(Forms),
                            xa_avl_put(string:lowercase(al_str(xa_def_hdr_name(al_nth(1, F)))), true, Acc)
                        );
                        false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct")) andalso
                            (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                            true -> Hinfo = xa_parse_type_hdr(al_nth(1, F), "Struct error"),
                            Sn = al_nth(0, Hinfo),
                            Fields = xa_mac_struct_fields_in_with(F, nil, xa_str_list_to_avl(al_nth(2, Hinfo), nil)),
                            _Th1 = xa_avl_put(
                                ("@t:" ++ Sn),
                                true,
                                xa_avl_put(Sn, true, xa_avl_put(("make-" ++ Sn), true, xa_avl_put((Sn ++ "-p"), true, Acc)))
                            ),
                            _Th2 = xa_umac_add_struct_ops(Sn, Fields, true, _Th1),
                            xa_xao_collect_pub_defs(al_cdr(Forms), _Th2);
                            false -> case ((Hn =:= "data") andalso
                                (xa_list_len(F) >= 3) andalso
                                (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                                true -> Tn = al_nth(0, xa_parse_type_hdr(al_nth(1, F), "Data error")),
                                _Th1_1 = xa_avl_put(("@t:" ++ Tn), true, xa_avl_put(Tn, true, xa_avl_put((Tn ++ "-p"), true, Acc))),
                                _Th2_1 = xa_umac_add_data_ops(al_cdr(al_cdr(F)), true, _Th1_1),
                                _Th3 = xa_xao_add_data_type_tags(al_cdr(al_cdr(F)), _Th2_1),
                                xa_xao_collect_pub_defs(al_cdr(Forms), _Th3);
                                false -> case ((Hn =:= "type") andalso
                                    (xa_list_len(F) =:= 3) andalso
                                    (is_atom(al_nth(1, F)) orelse (al_pairp(al_nth(1, F)) andalso is_atom(al_car(al_nth(1, F)))))) of
                                    true -> Tn_1 = al_nth(0, xa_parse_type_hdr(al_nth(1, F), "Type error")),
                                    xa_xao_collect_pub_defs(
                                        al_cdr(Forms),
                                        xa_avl_put(("@t:" ++ Tn_1), true, xa_avl_put(Tn_1, true, Acc))
                                    );
                                    false -> case ((Hn =:= "defmacro") andalso is_atom(al_nth(1, F))) of
                                        true -> xa_xao_collect_pub_defs(
                                            al_cdr(Forms),
                                            xa_avl_put(string:lowercase(al_str(al_nth(1, F))), true, Acc)
                                        );
                                        false -> xa_xao_collect_pub_defs(al_cdr(Forms), Acc)
                                    end
                                end
                            end
                        end
                    end;
                false -> xa_xao_collect_pub_defs(al_cdr(Forms), Acc)
            end
    end.

%% Record every non-local, non-special-form evaluated value/type reference from `todo` into AVL set `acc`.
xa_xao_collect_todo_ext_refs(Todo, Hmap, Tmap, Mmap, Acc) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> Acc;
        false ->
            It = al_car(Todo),
            Nm = al_cdr(It),
            Skip = case al_truthy(al_car(It)) of
                true ->
                    case (not al_null(xa_avl_get(Nm, Tmap))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_str_in(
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
                            )
                    end;
                false ->
                    case (not al_null(xa_avl_get(Nm, Hmap))) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (not al_null(xa_avl_get(Nm, Mmap))) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xa_xao_special_form_p(Nm)
                            end
                    end
            end,
            xa_xao_collect_todo_ext_refs(
                al_cdr(Todo),
                Hmap,
                Tmap,
                Mmap,
                case al_truthy(Skip) of
                    true -> Acc;
                    false -> xa_avl_put(Nm, true, Acc)
                end
            )
    end.

%% Record all non-local evaluated and ADT/type-pattern references across a macro unit's reachable local helpers.
xa_xao_collect_helpers_ext_refs(Helpers, Hmap, Tmap, Mmap, Acc) ->
    case (Helpers =:= nil orelse Helpers =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> xa_avl_keys_stk([Acc], nil)
            end;
        false ->
            Hf = al_cdr(al_car(Helpers)),
            Hhd = case ((is_list(Hf) andalso Hf =/= []) andalso is_atom(al_car(Hf))) of
                true -> string:lowercase(al_str(al_car(Hf)));
                false -> ""
            end,
            IsDef = ((Hhd =:= "def") orelse
                (Hhd =:= "defun") orelse
                (Hhd =:= "def-") orelse
                (Hhd =:= "defun-local")),
            Hbody = case al_truthy(IsDef) of
                true -> al_nth(4, xa_split_defun_sig(al_cdr(al_cdr(al_cdr(Hf)))));
                false -> nil
            end,
            Hlex = case al_truthy(IsDef) of
                true -> xa_umac_bind_ps_avl(al_nth(2, Hf), nil);
                false -> nil
            end,
            Hsyms0 = case al_truthy(IsDef) of
                true -> xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(Hbody, Hlex, nil), nil), nil);
                false -> nil
            end,
            Hsyms = xa_rev_prepend(xa_xao_tagged_extra_syms(Hf, Hmap), Hsyms0),
            Acc1 = xa_xao_collect_todo_ext_refs(Hsyms, Hmap, Tmap, Mmap, Acc),
            Acc2 = case al_truthy(IsDef) of
                true -> xa_xao_put_type_ext_syms(xa_umac_all_syms_loop([Hbody], nil), Hmap, Tmap, Acc1);
                false -> Acc1
            end,
            xa_xao_collect_helpers_ext_refs(al_cdr(Helpers), Hmap, Tmap, Mmap, Acc2)
    end.

%% Extract one unit's cached prelude slice `(xao-unit-pre types mods has-exp-mac self-items need-full-pre pub-defs ext-refs)`
%% for incremental per-unit prelude assembly in `alien-link`.
% !caps: !jit
xa_xao_unit_prelude_slice(Uforms, UidStr) ->
    U0 = xa_norm_vec_lits(Uforms),
    _Chk1 = xa_check_no_internal_syms_only(U0),
    _Chk2 = xa_mod_chk_nested_modimp(U0),
    _Chk3 = xa_umac_chk_no_xam_pre_only(U0),
    TypesAvl = xa_mod_prescan_types(U0, nil),
    Types = case (TypesAvl =:= nil orelse TypesAvl =:= []) of
        true -> nil;
        false -> xa_xao_pre_type_entries(xa_avl_keys_stk([TypesAvl], nil), TypesAvl, nil)
    end,
    Hasm = xa_mod_has_forms_p(U0),
    Mods = case al_truthy(Hasm) of
        true -> xa_xao_mod_metas_to_entries(al_car(xa_mod_unit_iface(U0, nil)), nil);
        false -> nil
    end,
    PubDefs = xa_xao_collect_pub_defs(U0, nil),
    case al_null(xa_umac_has_defmacro_p(U0)) of
        true -> [['xao-unit-pre', Types, Mods, nil, nil, nil, PubDefs, nil]];
        false -> case al_null(xa_xao_unit_has_exp_mac_p(U0)) of
            true -> Pr = xa_xao_priv_mac_ext_refs(U0, TypesAvl),
            [['xao-unit-pre', Types, Mods, nil, nil, al_cdr(Pr), PubDefs, al_car(Pr)]];
            false -> case al_truthy(xa_xao_unit_has_import_p(U0)) of
                true -> [['xao-unit-pre', Types, Mods, true, nil, true, PubDefs, nil]];
                false -> Uid = xa_xao_parse_uid(UidStr),
                P1 = xa_xao_pass1_units([U0], Uid, nil, nil, TypesAvl, nil),
                P2 = xa_xao_pass2_units(al_cdr(P1), al_car(P1), nil, nil, nil, nil, [nil], nil),
                Tmacs0 = al_nth(0, P2),
                Hmap = al_nth(1, P2),
                Tmap = al_nth(2, P2),
                PubRaw = al_cdr(al_nth(3, P2)),
                case (Tmacs0 =:= nil orelse Tmacs0 =:= []) of
                    true -> Pmr = case al_truthy(Hasm) of
                        true -> xa_xao_priv_mac_ext_refs(U0, TypesAvl);
                        false -> [nil]
                    end,
                    [['xao-unit-pre', Types, Mods, nil, nil, al_cdr(Pmr), PubDefs, al_car(Pmr)]];
                    false -> case (not al_null(xa_xao_macgen_set(Tmacs0, nil))) of
                        true -> [['xao-unit-pre', Types, Mods, true, nil, true, PubDefs, nil]];
                        false -> Pmr_1 = case al_truthy(Hasm) of
                            true -> xa_xao_priv_mac_ext_refs(U0, TypesAvl);
                            false -> [nil]
                        end,
                        Mmap0 = xa_xao_index_mac_map(Tmacs0, nil),
                        Todo0 = xa_xao_seed_mac_syms(Tmacs0, Hmap, Tmap, nil),
                        Rr0 = xa_xao_reach_all_ext(Todo0, Hmap, Tmap, Mmap0, [nil], [nil], nil, nil, nil, al_car(P1)),
                        Helpers0 = al_car(Rr0),
                        Ext0 = xa_xao_collect_mac_type_ext_refs(Tmacs0, Hmap, Tmap, al_cdr(Rr0)),
                        ExtRefs = xa_append_fast(xa_xao_collect_helpers_ext_refs(Helpers0, Hmap, Tmap, Mmap0, Ext0), al_car(Pmr_1)),
                        Pal = xa_xao_collect_pub_aliases(Helpers0, PubRaw, nil, nil),
                        Items = xa_xao_wrap_pre_items(xa_append_fast(Helpers0, Tmacs0), nil),
                        case al_truthy(al_cdr(Pmr_1)) of
                            true -> [['xao-unit-pre', Types, Mods, true, nil, true, PubDefs, nil]];
                            false -> [['xao-unit-pre', Types, Mods, true, xa_append_fast(Items, al_cdr(Pal)), nil, PubDefs, ExtRefs]]
                        end
                    end
                end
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

