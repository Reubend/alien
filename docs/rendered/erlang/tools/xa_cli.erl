% [Alien pure view (erlang) | 37 fns, 0 structs | 12 effectful]
-module(alien_mod).
-export([xac_compiler_modules/0, xac_fmt_allowed_key_p/1, xac_flag_for_key/2, xac_fmt_bad_key/2, xac_fmt_only_opt_err/1, xac_fmt_conflict_err/1, xac_non_compile_mode_p/1, xac_has_action_after_assemble/1, xac_source_output_conflict_err/1, xac_rc_snippets/0, xac_rc_must_parse_p/0, xac_rc_must_parse_loop/1, xac_rc_form_count_ok_p/0, xac_rc_same/2, xac_rc_check/1, xac_rc_check_all/2, xac_rc_corpus_path/0, xac_reader_self_test/0, xac_strict_types_conflict_err/1, xac_acr_rt_qos_entry/1, xac_acr_conflict_err/1, xac_daemon_like_mode/1, xac_daemon_dropped_flag/2, xac_daemon_flags_conflict_err/1, xac_no_typecheck_conflict_err/1, xac_output_mode_count/1, xac_first_mt_flag/1, xac_active_non_compile_flag/1, xac_mt_conflict_err/1, xa_cli_main/0]).

%% Return the compiler module names in Makefile COMPILER_MODULES order for --assemble.
% -spec xac_compiler_modules() -> xac_strlist().
xac_compiler_modules() ->
    [
        "xa_ir_asm.aln",
        "xa_ir_asm_enc.aln",
        "xa_obj_elf.aln",
        "xa_obj_macho.aln",
        "xa_obj_coff.aln",
        "xa_obj_wasm.aln",
        "xa_stdlib.aln",
        "xa_stdlib_embed.aln",
        "xa_air.aln",
        "xa_air_fmt.aln",
        "xa_air_verify.aln",
        "xa_air_verify_term.aln",
        "xa_air_verify_b.aln",
        "xa_air_lower.aln",
        "xa_air_lower_plan.aln",
        "xa_air_lower_expr.aln",
        "xa_air_lower_mod.aln",
        "xa_air_lower_dual.aln",
        "xa_air_lower_h2l.aln",
        "xa_air_lower_h2l_ops.aln",
        "xa_air_lower_h2l_flow.aln",
        "xa_air_lower_tvec.aln",
        "xa_ffi_abi.aln",
        "xa_air_rt.aln",
        "xa_air_rt_expand.aln",
        "xa_air_rt_core.aln",
        "xa_air_rt_core_str.aln",
        "xa_air_rt_link.aln",
        "xa_air_rt_link_b.aln",
        "xa_air_rt_pal.aln",
        "xa_air_rt_pal_ffi.aln",
        "xa_air_rt_pal_lib.aln",
        "xa_air_rt_pal_win.aln",
        "xa_air_rt_w1_num.aln",
        "xa_air_rt_w1_num_big.aln",
        "xa_air_rt_w1_data.aln",
        "xa_air_rt_w1_data_hamt_a.aln",
        "xa_air_rt_w1_data_hamt_b.aln",
        "xa_air_rt_w1_data_str.aln",
        "xa_air_rt_w1_data_pvec.aln",
        "xa_air_rt_w1_data_bytes.aln",
        "xa_air_rt_w1_data_poly.aln",
        "xa_air_rt_w1_data_aead.aln",
        "xa_air_rt_w1_data_blake2b.aln",
        "xa_air_rt_w1_data_sha1.aln",
        "xa_air_rt_w1_data_hmac.aln",
        "xa_air_rt_w1_data_modexp.aln",
        "xa_air_rt_w1_data_siv.aln",
        "xa_air_rt_w1_sys.aln",
        "xa_air_rt_w1_sys_gc.aln",
        "xa_air_rt_w1_sys_gc_b.aln",
        "xa_air_rt_w1_sys_io.aln",
        "xa_air_rt_w1_fd.aln",
        "xa_air_rt_w1_r5.aln",
        "xa_air_rt_w1_uring.aln",
        "xa_air_rt_w2_sb.aln",
        "xa_air_rt_w2_sb_iso.aln",
        "xa_air_rt_w2_par.aln",
        "xa_air_rt_w2_par_lock.aln",
        "xa_air_rt_w2_par_pool.aln",
        "xa_air_rt_w2_par_tcp.aln",
        "xa_air_rt_x64_tmpl.aln",
        "xa_air_rt_x64_tmpl_core.aln",
        "xa_air_rt_x64_tmpl_num.aln",
        "xa_air_rt_x64_tmpl_data.aln",
        "xa_air_rt_x64_tmpl_sys.aln",
        "xa_air_rt_x64_tmpl_sb.aln",
        "xa_air_rt_x64_tmpl_par.aln",
        "xa_air_rt_x64_tmpl_pal.aln",
        "xa_air_opt.aln",
        "xa_air_opt_b.aln",
        "xa_air_opt_airh.aln",
        "xa_air_opt_sroa.aln",
        "xa_air_opt_ipa.aln",
        "xa_air_opt_ipa_ret.aln",
        "xa_air_opt_airl_a.aln",
        "xa_air_opt_airl_a2.aln",
        "xa_air_opt_licm.aln",
        "xa_air_opt_loop.aln",
        "xa_air_opt_loop_vec.aln",
        "xa_air_opt_loop_vec_u8.aln",
        "xa_air_opt_loop_slp.aln",
        "xa_air_opt_loop_bw.aln",
        "xa_air_opt_kb.aln",
        "xa_air_opt_airl_c.aln",
        "xa_air_opt_airl_b.aln",
        "xa_air_opt_pwf.aln",
        "xa_air_ra.aln",
        "xa_air_ra_live.aln",
        "xa_air_ra_alloc.aln",
        "xa_air_ra_emit.aln",
        "xa_be_x64.aln",
        "xa_be_x64_isel_a.aln",
        "xa_be_x64_isel_a2.aln",
        "xa_be_x64_isel_b.aln",
        "xa_be_x64_isel_c.aln",
        "xa_be_x64_term.aln",
        "xa_be_x64_peep.aln",
        "xa_be_x64_peep_b.aln",
        "xa_be_x64_opts_a.aln",
        "xa_be_x64_opts_a2.aln",
        "xa_be_x64_opts_b.aln",
        "xa_be_x64_api.aln",
        "xa_be_x64_api_b.aln",
        "xa_be_x64_tramp.aln",
        "xa_be_x64_leaf.aln",
        "xa_be_leaf_iv.aln",
        "xa_be_leaf_rw.aln",
        "xa_be_leaf_rw2.aln",
        "xa_be_leaf_rw3.aln",
        "xa_be_leaf_unify.aln",
        "xa_be_leaf_splice.aln",
        "xa_be_leaf_frame.aln",
        "xa_be_leaf_mir.aln",
        "xa_be_leaf_a64.aln",
        "xa_be_leaf_unwind.aln",
        "xa_be_leaf_meta.aln",
        "xa_be_x64_media_leaf.aln",
        "xa_be_x64_r5_leaf.aln",
        "xa_be_a64.aln",
        "xa_be_a64_asm_a.aln",
        "xa_be_a64_asm_b.aln",
        "xa_be_a64_elf.aln",
        "xa_be_a64_abi.aln",
        "xa_be_a64_isel_a.aln",
        "xa_be_a64_isel_b.aln",
        "xa_be_a64_term.aln",
        "xa_be_a64_api_a.aln",
        "xa_be_a64_api_b.aln",
        "xa_be_a64_peep.aln",
        "xa_be_a64_prog_a.aln",
        "xa_be_a64_prog_b.aln",
        "xa_be_a64_media_leaf.aln",
        "xa_be_a64_r5_leaf.aln",
        "xa_be_a64_r5_leaf_b.aln",
        "xa_be_a64_tramp.aln",
        "xa_be_wasm.aln",
        "xa_be_wasm_isel.aln",
        "xa_be_wasm_isel_b.aln",
        "xa_be_wasm_vec.aln",
        "xa_be_wasm_vec_b.aln",
        "xa_be_wasm_diet.aln",
        "xa_be_wasm_cfg.aln",
        "xa_be_wasm_media_leaf.aln",
        "xa_be_wasm_r5_leaf.aln",
        "xa_comp_mac.aln",
        "xa_comp_mac_struct.aln",
        "xa_comp_newtype.aln",
        "xa_comp_mac_match.aln",
        "xa_comp_mpat.aln",
        "xa_comp_mac_expand.aln",
        "xa_comp_mac_expand_b.aln",
        "xa_comp_mac_hygiene.aln",
        "xa_comp_mac_module.aln",
        "xa_comp_traits.aln",
        "xa_comp_traits_mono.aln",
        "xa_comp_traits_prepass.aln",
        "xa_comp_traits_mp.aln",
        "xa_comp_traits_at.aln",
        "xa_comp_traits_xu.aln",
        "xa_comp_tref.aln",
        "xa_comp_trdyn.aln",
        "xa_comp_types.aln",
        "xa_comp_types_unify.aln",
        "xa_comp_types_join.aln",
        "xa_comp_types_bipoly.aln",
        "xa_comp_types_apply.aln",
        "xa_comp_types_chk.aln",
        "xa_comp_types_strict.aln",
        "xa_comp_nt_erase.aln",
        "xa_comp_o2.aln",
        "xa_comp_o2_rewrite.aln",
        "xa_comp_o2_fbip.aln",
        "xa_air_opt_r2.aln",
        "xa_air_opt_r3.aln",
        "xa_air_opt_r4.aln",
        "xa_air_opt_lsr.aln",
        "xa_air_opt_r5.aln",
        "xa_air_opt_r6.aln",
        "xa_air_opt_r7.aln",
        "xa_air_opt_r8.aln",
        "xa_comp_o2_noalloc.aln",
        "xa_comp_caps.aln",
        "xa_comp_caps_check.aln",
        "xa_comp_borrow.aln",
        "xa_comp_effclaim.aln",
        "xa_comp_sym.aln",
        "xa_comp_vecn.aln",
        "xa_comp_vecn_lin.aln",
        "xa_comp_vecn_unify.aln",
        "xa_comp_refine.aln",
        "xa_comp_refine_ctr.aln",
        "xa_comp_rec.aln",
        "xa_comp_rec_ty.aln",
        "xa_comp_mty.aln",
        "xa_comp_mod.aln",
        "xa_comp_mod_b.aln",
        "xa_comp_mod_xao.aln",
        "xa_comp_mod_iface.aln",
        "xa_comp_mod_macro.aln",
        "xa_comp_mod_mprelude.aln",
        "xa_comp_mod_mir.aln",
        "xa_comp_mod_tramp.aln",
        "xa_comp_mod_m4b.aln",
        "xa_comp_mod_m4b_b.aln",
        "xa_comp_mod_obj.aln",
        "xa_comp_mod_freestanding.aln",
        "xa_comp_modscope.aln",
        "xa_comp_word.aln",
        "xa_comp_aead_x64.aln",
        "xa_comp_aead_simd_x64.aln",
        "xa_comp_aead_a64.aln",
        "xa_dwarf_cfi.aln",
        "xa_dwarf.aln",
        "xa_dwarf_obj.aln",
        "xa_dwarf_stmt.aln",
        "xa_dwarf_a64.aln",
        "xa_dwarf_loc.aln",
        "xa_acr_driver.aln",
        "xa_acr_x64_switch.aln",
        "xa_acr_a64_switch.aln",
        "xa_acr_links.aln",
        "xa_acr_runtime.aln",
        "xa_acr_runtime_core.aln",
        "xa_acr_runtime_sched.aln",
        "xa_acr_dirty_io.aln",
        "xa_acr_dirty_io_pool.aln",
        "xa_acr_reactor.aln",
        "xa_acr_reactor_uring.aln",
        "xa_acr_reactor_core.aln",
        "xa_acr_reactor_net.aln",
        "xa_acr_reactor_node.aln",
        "xa_acr_reactor_tcp.aln",
        "xa_acr_uring_pbuf.aln",
        "xa_acr_par.aln",
        "xa_acr_pass.aln",
        "xa_acr_compile.aln",
        "xa_acr_compile_a64.aln"
    ].

%% Whitelist option keys permitted alongside --fmt / --fmt-in-place / --fmt-check.
% -spec xac_fmt_allowed_key_p(string()) -> boolean().
xac_fmt_allowed_key_p(K) ->
    ((K =:= "lean-out-flag") orelse
        (K =:= "fmt") orelse
        (K =:= "fmt-in-place") orelse
        (K =:= "fmt-check") orelse
        (K =:= "fmt-bin") orelse
        (K =:= "no-letstar") orelse
        (K =:= "no-thread") orelse
        (K =:= "no-cond") orelse
        (K =:= "no-and") orelse
        (K =:= "file") orelse
        (K =:= "orig-file") orelse
        (K =:= "json")).

%% Convert an internal options map key back into its user-facing '--flag' spelling for error messages.
% -spec xac_flag_for_key(xac_opts(), string()) -> string().
xac_flag_for_key(Opts, K) ->
    case (K =:= "lean-out") of
        true -> al_map_get_or(Opts, "lean-out-flag", "--lean-out");
        false -> case (K =:= "aln-manifest") of
            true -> "--aln-manifest";
            false -> case (K =:= "link-libs-rev") of
                true -> "--link-lib";
                false -> case (K =:= "link-dirs-rev") of
                    true -> "--link-dir";
                    false -> case (K =:= "quoted-defs-rev") of
                        true -> "--quoted-def";
                        false -> case (K =:= "sources-rev") of
                            true -> "--source";
                            false -> case (K =:= "a64-lse") of
                                true -> case (maps:get("a64-lse", Opts, nil) =:= "off") of
                                    true -> "--no-a64-lse";
                                    false -> "--a64-lse"
                                end;
                                false -> case (K =:= "a64-dotprod") of
                                    true -> case (maps:get("a64-dotprod", Opts, nil) =:= "off") of
                                        true -> "--no-a64-dotprod";
                                        false -> "--a64-dotprod"
                                    end;
                                    false -> ("--" ++ K)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Find the first active CLI option key incompatible with --fmt mode.
% -spec xac_fmt_bad_key(xac_strlist(), xac_opts()) -> any().
xac_fmt_bad_key(Ks, Opts) ->
    xac_find_bad_opt_key(Ks, Opts, fun xac_fmt_allowed_key_p/1).

%% Reject formatter-only flags (--fmt-bin, --no-letstar/thread/cond/and) when --fmt is not enabled.
% -spec xac_fmt_only_opt_err(xac_opts()) -> any().
xac_fmt_only_opt_err(Opts) ->
    case al_truthy(maps:get("fmt", Opts, nil)) of
        true -> nil;
        false -> case (not al_null(maps:get("fmt-bin", Opts, nil))) of
            true -> "--fmt-bin is only valid with --fmt/--fmt-in-place/--fmt-check";
            false -> case al_truthy(maps:get("no-letstar", Opts, nil)) of
                true -> "--no-letstar is only valid with --fmt/--fmt-in-place/--fmt-check";
                false -> case al_truthy(maps:get("no-thread", Opts, nil)) of
                    true -> "--no-thread is only valid with --fmt/--fmt-in-place/--fmt-check";
                    false -> case al_truthy(maps:get("no-cond", Opts, nil)) of
                        true -> "--no-cond is only valid with --fmt/--fmt-in-place/--fmt-check";
                        false -> case al_truthy(maps:get("no-and", Opts, nil)) of
                            true -> "--no-and is only valid with --fmt/--fmt-in-place/--fmt-check";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Reject mode-specific flags (--out/--lean-out/--render-out, --dry-run, --annotate, --module/--lean-module)
%% when their owning mode is not selected so options are never silently ignored.
% local
% -spec xac_mode_only_opt_err(xac_opts()) -> any().
xac_mode_only_opt_err(Opts) ->
    case ((not al_null(maps:get("lean-out", Opts, nil))) andalso
        (not al_truthy(maps:get("fmt", Opts, nil))) andalso
        (not al_truthy(maps:get("lean", Opts, nil))) andalso
        al_null(maps:get("render", Opts, nil)) andalso
        (not al_truthy(maps:get("expand-macros", Opts, nil))) andalso
        (not al_truthy(maps:get("emit-air", Opts, nil))) andalso
        (not al_truthy(maps:get("emit-air-l", Opts, nil)))) of
        true -> (xac_flag_for_key(Opts, "lean-out") ++ " is only valid with --lean, --render, --expand-macros, or --emit-air/--emit-air-l (use --bin/--out-elf for executables)");
        false -> case (al_truthy(maps:get("dry-run", Opts, nil)) andalso
            al_null(maps:get("setup-git-diff", Opts, nil))) of
            true -> "--dry-run is only valid with --setup-git-diff";
            false -> case (al_truthy(maps:get("annotate", Opts, nil)) andalso al_null(maps:get("render", Opts, nil))) of
                true -> "--annotate is only valid with --render";
                false -> case ((not al_null(maps:get("lean-module", Opts, nil))) andalso
                    (not al_truthy(maps:get("lean", Opts, nil)))) of
                    true -> "--module/--lean-module is only valid with --lean";
                    false -> nil
                end
            end
        end
    end.

%% Reject mutually exclusive or incompatible flag combinations with --fmt mode.
% -spec xac_fmt_conflict_err(xac_opts()) -> any().
xac_fmt_conflict_err(Opts) ->
    case (al_truthy(maps:get("fmt-in-place", Opts, nil)) andalso
        al_truthy(maps:get("fmt-check", Opts, nil))) of
        true -> "--fmt-in-place and --fmt-check are mutually exclusive";
        false -> case al_truthy(maps:get("o1-set", Opts, nil)) of
            true -> "--fmt cannot be combined with -O1";
            false -> case (not al_null(maps:get("manifest", Opts, nil))) of
                true -> "--fmt cannot be combined with --aln-manifest (use --file <path>)";
                false -> Badk = xac_fmt_bad_key(maps:keys(Opts), Opts),
                case (Badk =:= nil orelse Badk =:= []) of
                    true -> nil;
                    false -> ("--fmt cannot be combined with " ++ xac_flag_for_key(Opts, Badk))
                end
            end
        end
    end.

%% Check for tool modes that bypass AOT compilation, even if a source input is present.
% -spec xac_non_compile_mode_p(xac_opts()) -> boolean().
xac_non_compile_mode_p(Opts) ->
    case maps:get("reader-self-test", Opts, nil) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case maps:get("verify", Opts, nil) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case maps:get("verify-native", Opts, nil) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case maps:get("compile-daemon", Opts, nil) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case maps:get("daemon-start", Opts, nil) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case maps:get("daemon-stop", Opts, nil) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case maps:get("daemon-status", Opts, nil) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case maps:get("eval-fast", Opts, nil) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case maps:get("setup-git-diff", Opts, nil) of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case maps:get("jit-aln", Opts, nil) of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case maps:get("lean", Opts, nil) of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case maps:get("expand-macros", Opts, nil) of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case maps:get("emit-air", Opts, nil) of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case maps:get("emit-air-l", Opts, nil) of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case maps:get("render", Opts, nil) of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            maps:get("fmt", Opts, nil)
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

%% Check whether assembly can chain into another mode or an AOT compile.
% -spec xac_has_action_after_assemble(xac_opts()) -> boolean().
xac_has_action_after_assemble(Opts) ->
    case xac_non_compile_mode_p(Opts) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case maps:get("file", Opts, nil) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    maps:get("manifest", Opts, nil)
            end
    end.

%% Reject incompatible source inputs before dispatch, stream reads, or other side effects.
% -spec xac_source_output_conflict_err(xac_opts()) -> any().
xac_source_output_conflict_err(Opts) ->
    FileP = maps:get("file", Opts, nil),
    ManP = maps:get("manifest", Opts, nil),
    AutoXao = maps:get("auto-xao", Opts, nil),
    case (al_truthy(FileP) andalso al_truthy(ManP)) of
        true -> "--file and --aln-manifest are mutually exclusive";
        false -> case (al_truthy(maps:get("jit-aln", Opts, nil)) andalso (al_truthy(FileP) orelse al_truthy(ManP))) of
            true -> "--jit-aln is mutually exclusive with --file and --aln-manifest";
            false -> case (al_truthy(AutoXao) andalso al_truthy(ManP)) of
                true -> "--auto-xao cannot be combined with --aln-manifest (use --file <path>)";
                false -> nil
            end
        end
    end.

%% Reject --check-only without a source or with any artifact, run, ACR or non-compile mode (it never publishes or runs).
% local
% -spec xac_check_only_conflict_err(xac_opts()) -> any().
xac_check_only_conflict_err(Opts) ->
    Nc = xac_active_non_compile_flag(Opts),
    case (not al_truthy(maps:get("check-only", Opts, nil))) of
        true -> nil;
        false -> case (al_null(maps:get("file", Opts, nil)) andalso al_null(maps:get("manifest", Opts, nil))) of
            true -> "--check-only requires --file <path> or --aln-manifest <path>";
            false -> case (not (Nc =:= nil orelse Nc =:= [])) of
                true -> ("--check-only cannot be combined with " ++ Nc);
                false -> case (xac_output_mode_count(Opts) > 0) of
                    true -> "--check-only cannot be combined with --bin/--out-elf, --out-obj, --link-exe, --link-shared, or --link-staticlib";
                    false -> case (not al_null(maps:get("run", Opts, nil))) of
                        true -> "--check-only cannot be combined with --run";
                        false -> case al_truthy(maps:get("acr", Opts, nil)) of
                            true -> "--check-only cannot be combined with --acr";
                            false -> case al_truthy(maps:get("lib", Opts, nil)) of
                                true -> "--check-only cannot be combined with --lib";
                                false -> case (not al_null(maps:get("lib-tc", Opts, nil))) of
                                    true -> "--check-only cannot be combined with --lib-tc";
                                    false -> case al_truthy(maps:get("win64-leaf-tier2", Opts, nil)) of
                                        true -> "--check-only cannot be combined with --win64-leaf-tier2";
                                        false -> case al_truthy(maps:get("strict-c-abi", Opts, nil)) of
                                            true -> "--check-only cannot be combined with --strict-c-abi";
                                            false -> case (not al_null(maps:get("a64-lse", Opts, nil))) of
                                                true -> ("--check-only cannot be combined with " ++ case (maps:get("a64-lse", Opts, nil) =:= "off") of
    true -> "--no-a64-lse";
    false -> "--a64-lse"
end);
                                                false -> case (not al_null(maps:get("a64-dotprod", Opts, nil))) of
                                                    true -> ("--check-only cannot be combined with " ++ case (maps:get("a64-dotprod", Opts, nil) =:= "off") of
    true -> "--no-a64-dotprod";
    false -> "--a64-dotprod"
end);
                                                    false -> case (not al_null(maps:get("assemble", Opts, nil))) of
                                                        true -> "--check-only cannot be combined with --assemble";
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
    end.

%% Top-level mode dispatcher with optional cached sys-stat tuple for --file.
% local
% !caps: (!io !fs !net !exec !try)
% -spec xac_dispatch_st(xac_opts(), string(), integer(), any()) -> integer().
xac_dispatch_st(Opts, SelfDir, T0, FileSt) ->
    case al_truthy(maps:get("help", Opts, nil)) of
        true -> xac_print_help();
        false -> case (al_truthy(xac_freestanding_target_p(Opts)) andalso
            (not al_truthy(maps:get("lean", Opts, nil)))) of
            true -> xac_dispatch_freestanding(Opts, SelfDir, T0);
            false -> case (al_truthy(maps:get("native", Opts, nil)) andalso
                al_null(maps:get("verify", Opts, nil)) andalso
                al_null(maps:get("verify-native", Opts, nil))) of
                true -> xac_err_opts(
                    Opts,
                    "cli",
                    "--native is only valid with --verify (use --verify --native or --verify-native)",
                    1,
                    T0
                );
                false -> case (al_truthy(maps:get("verify-native", Opts, nil)) orelse
                    (al_truthy(maps:get("verify", Opts, nil)) andalso al_truthy(maps:get("native", Opts, nil)))) of
                    true -> xac_do_verify_native(Opts, SelfDir, T0);
                    false -> AsmDir = maps:get("assemble", Opts, nil),
                    case (not (AsmDir =:= nil orelse AsmDir =:= [])) of
                        true ->
                            HasNext = xac_has_action_after_assemble(Opts),
                            EmitAsm = (al_null(maps:get("json", Opts, nil)) orelse (not al_truthy(HasNext))),
                            Arc = xac_do_assemble(AsmDir, Opts, EmitAsm, T0),
                            case ((not (Arc =:= 0)) orelse (not al_truthy(HasNext))) of
                                true -> Arc;
                                false -> xac_dispatch_build_st(Opts, SelfDir, T0, nil)
                            end;
                        false -> xac_dispatch_build_st(Opts, SelfDir, T0, FileSt)
                    end
                end
            end
        end
    end.

%% Dispatch parsed CLI options with optional cached sys-stat tuple for --file.
% local
% !caps: (!io !fs !net !exec !try)
% -spec xac_dispatch_build_st(xac_opts(), string(), integer(), any()) -> integer().
xac_dispatch_build_st(Opts, SelfDir, T0, FileSt) ->
    case (al_truthy(xac_freestanding_target_p(Opts)) andalso
        (not al_truthy(maps:get("lean", Opts, nil)))) of
        true -> xac_dispatch_freestanding(Opts, SelfDir, T0);
        false -> case al_truthy(maps:get("reader-self-test", Opts, nil)) of
            true -> xac_reader_self_test();
            false -> case (al_truthy(maps:get("native", Opts, nil)) andalso
                al_null(maps:get("verify", Opts, nil)) andalso
                al_null(maps:get("verify-native", Opts, nil))) of
                true -> xac_err_opts(
                    Opts,
                    "cli",
                    "--native is only valid with --verify (use --verify --native or --verify-native)",
                    1,
                    T0
                );
                false -> case al_truthy(maps:get("verify-native", Opts, nil)) of
                    true -> xac_do_verify_native(Opts, SelfDir, T0);
                    false -> case al_truthy(maps:get("verify", Opts, nil)) of
                        true -> xac_do_verify(Opts, SelfDir, T0);
                        false -> case al_truthy(maps:get("compile-daemon", Opts, nil)) of
                            true -> xac_do_daemon(Opts, SelfDir, T0);
                            false -> case al_truthy(maps:get("daemon-start", Opts, nil)) of
                                true -> xac_do_daemon_start(Opts, SelfDir, T0);
                                false -> case al_truthy(maps:get("daemon-stop", Opts, nil)) of
                                    true -> xac_do_daemon_stop(Opts, T0);
                                    false -> case al_truthy(maps:get("daemon-status", Opts, nil)) of
                                        true -> xac_do_daemon_status(Opts, T0);
                                        false -> case (not al_null(maps:get("eval-fast", Opts, nil))) of
                                            true -> xac_do_eval_fast(Opts, SelfDir, T0);
                                            false -> case (not al_null(maps:get("setup-git-diff", Opts, nil))) of
                                                true -> xac_do_setup_git_diff(Opts, SelfDir, T0);
                                                false -> case (not al_null(maps:get("jit-aln", Opts, nil))) of
                                                    true -> xac_do_jit(Opts, SelfDir, T0);
                                                    false -> case al_truthy(maps:get("lean", Opts, nil)) of
                                                        true -> xac_do_lean(Opts, SelfDir, T0);
                                                        false -> case al_truthy(maps:get("expand-macros", Opts, nil)) of
                                                            true -> xac_do_expand_macros(Opts, SelfDir, T0);
                                                            false -> case (al_truthy(maps:get("emit-air", Opts, nil)) orelse al_truthy(maps:get("emit-air-l", Opts, nil))) of
                                                                true -> xac_do_emit_air(Opts, SelfDir, T0);
                                                                false -> case (not al_null(maps:get("render", Opts, nil))) of
                                                                    true -> xac_do_render(Opts, SelfDir, T0);
                                                                    false -> case al_truthy(maps:get("fmt", Opts, nil)) of
                                                                        true -> xac_do_fmt(Opts, SelfDir, T0);
                                                                        false -> xac_do_compile_st(Opts, SelfDir, T0, FileSt)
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

%% Return embedded reader edge-case snippets (|...| escapes, quasiquote, BOM/NBSP/CR comments, shebang, malformed forms) for --reader-self-test.
% -spec xac_rc_snippets() -> xac_strlist().
xac_rc_snippets() ->
    [
        "(def f (x) (+ x 1) '|;| (+ x 1000))",
        "(def zz () '|nil)|) (def y () 1)",
        "(a |b c| d) |;| |\"| |)| |(| 1.5 -0.0 1e5 a.b 1. .5",
        "(a . b) (a |.| b) '|x| #(|y| 1.5) ''q",
        "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
        "; only a comment |\n",
        "`(a ,x ,@xs) `(a `(b ,(c ,d)))",
        "'(a,b a`b a,@b ,,c `,d ,@e x# y#z)",
        "#!/usr/bin/env alien-run\n(+ 1 2)",
        "#!/bin/sh",
        "#!/bin/sh\n; comment\n(list 1 2)",
        "#!/bin/sh (unclosed \"quote\n(+ 3 4)",
        " #!/bin/sh\n(a)",
        "(a)\n#!/bin/sh",
        (bytes_byte(239) ++ bytes_byte(187) ++ bytes_byte(191) ++ "#!/bin/sh\n(a)"),
        " #!/bin/sh (\n1",
        "(a)\n#!/bin/sh (\n",
        ("(a" ++ bytes_byte(12) ++ "b" ++ bytes_byte(11) ++ "c " ++ bytes_byte(194) ++ bytes_byte(160) ++ "d " ++ bytes_byte(239) ++ bytes_byte(187) ++ bytes_byte(191) ++ "e)"),
        (bytes_byte(239) ++ bytes_byte(187) ++ bytes_byte(191) ++ "(a) (b)"),
        ("(a) ; c" ++ bytes_byte(13) ++ "(b)" ++ bytes_byte(10) ++ "(d)"),
        ("(a) ; c" ++ bytes_byte(12) ++ "(b)" ++ bytes_byte(11) ++ "(c)" ++ bytes_byte(10) ++ "(d)"),
        "(a",
        "\"abc",
        "(a |b)",
        ")",
        "#(a . b)",
        "'",
        "(a '(",
        "|"
    ].

%% Agreed behaviour (readers review): these must be ACCEPTED by the native reader (agreement alone would also
%% pass if every reader rejected them).  \f, \v, NBSP and the BOM are ordinary symbol bytes; `;` comments end only at \n;
%% `#!` at byte offset 0 skips to `\n` or EOF.
% !caps: !try
% -spec xac_rc_must_parse_p() -> boolean().
xac_rc_must_parse_p() ->
    xac_rc_must_parse_loop(
        [
            "`(a ,x ,@xs) `(a `(b ,(c ,d)))",
            "'(a,b a`b a,@b ,,c `,d ,@e x# y#z)",
            "#!/usr/bin/env alien-run\n(+ 1 2)",
            "#!/bin/sh",
            "#!/bin/sh\n; comment\n(list 1 2)",
            "#!/bin/sh (unclosed \"quote\n(+ 3 4)",
            ("(a" ++ bytes_byte(12) ++ "b" ++ bytes_byte(11) ++ "c)"),
            ("(" ++ bytes_byte(194) ++ bytes_byte(160) ++ "d)"),
            (bytes_byte(239) ++ bytes_byte(187) ++ bytes_byte(191) ++ "(a) (b)"),
            ("(a) ; c" ++ bytes_byte(13) ++ "(b)" ++ bytes_byte(10) ++ "(d)")
        ]
    ).

%% Verify every snippet in the required-acceptance list parses cleanly under builtin parse-lisp.
% !caps: !try
% -spec xac_rc_must_parse_loop(xac_strlist()) -> boolean().
xac_rc_must_parse_loop(Items) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> true;
        false -> case (al_at(al_try(fun() -> parse_lisp(al_car(Items)) end), 0) =:= ok) of
            true -> xac_rc_must_parse_loop(al_cdr(Items));
            false -> nil
        end
    end.

%% Assert exact parsed form counts for form-feed, CR-in-comment, comma-in-quoted-list, and line-0-only shebang edge cases.
% !caps: !try
% -spec xac_rc_form_count_ok_p() -> boolean().
xac_rc_form_count_ok_p() ->
    A = al_try(fun() -> parse_lisp(("(a" ++ bytes_byte(12) ++ "b)")) end),
    C = al_try(fun() -> parse_lisp(("(a) ; c" ++ bytes_byte(13) ++ "(b)" ++ bytes_byte(10) ++ "(d)")) end),
    Q = al_try(fun() -> parse_lisp("'(a,b)") end),
    Sb1 = al_try(fun() -> parse_lisp("#!/usr/bin/env alien-run\n(+ 1 2)") end),
    Sb0 = al_try(fun() -> parse_lisp("#!/bin/sh") end),
    Sbs = al_try(fun() -> parse_lisp(" #!/bin/sh\n(a)") end),
    Sb2 = al_try(fun() -> parse_lisp("(a)\n#!/bin/sh") end),
    Sbb = al_try(fun() -> parse_lisp((bytes_byte(239) ++ bytes_byte(187) ++ bytes_byte(191) ++ "#!/bin/sh\n(a)")) end),
    Sbe1 = al_try(fun() -> parse_lisp(" #!/bin/sh (\n1") end),
    Sbe2 = al_try(fun() -> parse_lisp("(a)\n#!/bin/sh (\n") end),
    ((al_at(A, 0) =:= ok) andalso
        (al_at(C, 0) =:= ok) andalso
        (al_at(Q, 0) =:= ok) andalso
        (al_at(Sb1, 0) =:= ok) andalso
        (al_at(Sb0, 0) =:= ok) andalso
        (al_at(Sbs, 0) =:= ok) andalso
        (al_at(Sb2, 0) =:= ok) andalso
        (al_at(Sbb, 0) =:= ok) andalso
        (not (al_at(Sbe1, 0) =:= ok)) andalso
        (not (al_at(Sbe2, 0) =:= ok)) andalso
        (al_len(al_car(al_at(A, 1))) =:= 1) andalso
        (al_len(al_at(C, 1)) =:= 2) andalso
        (al_len(al_car(al_cdr(al_car(al_at(Q, 1))))) =:= 2) andalso
        (al_len(al_at(Sb1, 1)) =:= 1) andalso
        (al_car(al_at(Sb1, 1)) =:= ['+', 1, 2]) andalso
        al_null(al_at(Sb0, 1)) andalso
        (al_len(al_at(Sbs, 1)) =:= 2) andalso
        (al_len(al_at(Sb2, 1)) =:= 2) andalso
        (al_len(al_at(Sbb, 1)) =:= 2)).

%% Check that two parsed ASTs are structurally equal and format identically via format-program.
% -spec xac_rc_same(any(), any()) -> boolean().
xac_rc_same(A, B) ->
    ((A =:= B) andalso (format_program(A) =:= format_program(B))).

%% Compare xac-parse-lisp against builtin parse-lisp on one input, requiring matching accept/reject and AST.
% !caps: !try
% -spec xac_rc_check(string()) -> any().
xac_rc_check(Txt) ->
    B = al_try(fun() -> parse_lisp(Txt) end),
    M = xac_parse_lisp(Txt),
    case (al_at(B, 0) =:= ok) of
        true -> case al_null(al_car(M)) of
            true -> "tool rejects input the compiler accepts";
            false -> case al_truthy(xac_rc_same(al_at(B, 1), al_cdr(M))) of
                true -> nil;
                false -> "AST differs from the compiler's reader"
            end
        end;
        false -> case al_truthy(al_car(M)) of
            true -> "tool accepts input the compiler rejects";
            false -> nil
        end
    end.

%% Run reader-parity checks over every embedded snippet, returning the first failure message or nil.
% !caps: !try
% -spec xac_rc_check_all(xac_strlist(), integer()) -> any().
xac_rc_check_all(Items, I) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false ->
            E = xac_rc_check(al_car(Items)),
            case (E =:= nil orelse E =:= []) of
                true -> xac_rc_check_all(al_cdr(Items), al_wrap((I + 1)));
                false -> ("snippet " ++ al_str(I) ++ ": " ++ E)
            end
    end.

%% Locate tests/reader_corpus.aln from the repo root or one directory below.
% !caps: (!fs-ro !try)
% -spec xac_rc_corpus_path() -> any().
xac_rc_corpus_path() ->
    case (not al_null(sys_stat("tests/reader_corpus.aln"))) of
        true -> "tests/reader_corpus.aln";
        false -> case (not al_null(sys_stat("../tests/reader_corpus.aln"))) of
            true -> "../tests/reader_corpus.aln";
            false -> nil
        end
    end.

%% Handle --reader-self-test: verify CLI reader parity and import prescan against the compiler's builtin reader.
% !caps: (!io !fs-ro !try)
% -spec xac_reader_self_test() -> integer().
xac_reader_self_test() ->
    E1 = xac_rc_check_all(xac_rc_snippets(), 0),
    ImpOk = case al_truthy(xac_may_have_import_p("(def a () '|\"|) (import m)")) of
        true ->
            case al_truthy(xac_may_have_import_p("(def a () '|;|) (IMPORT m)")) of
                true ->
                    case al_truthy(xac_may_have_import_p("(ImPoRt m)")) of
                        true ->
                            case al_truthy(xac_may_have_import_p("(|i\\mport| m)")) of
                                true ->
                                    case al_truthy(xac_may_have_import_p("\\")) of
                                        true ->
                                            (not al_truthy(xac_may_have_import_p("(def a () 1)")));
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
    ArgsOk = case al_truthy(al_car(xac_validate_args(""))) of
        true ->
            case al_truthy(al_car(xac_validate_args("  "))) of
                true ->
                    case al_truthy(al_car(xac_validate_args("; comment"))) of
                        true ->
                            case al_truthy(al_car(xac_validate_args("()"))) of
                                true ->
                                    case al_truthy(al_car(xac_validate_args("(|a b| 2.5) ; comment"))) of
                                        true ->
                                            (al_null(al_car(xac_validate_args("(42) (43)"))) andalso
                                                al_null(al_car(xac_validate_args("(42) tail"))) andalso
                                                al_null(al_car(xac_validate_args("(42 . 43)"))));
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
    Cp = xac_rc_corpus_path(),
    E2 = case (Cp =:= nil orelse Cp =:= []) of
        true -> nil;
        false -> xac_rc_check(read_file(Cp))
    end,
    E3 = case (al_truthy(xac_rc_must_parse_p()) andalso al_truthy(xac_rc_form_count_ok_p())) of
        true -> nil;
        false -> "agreed reader syntax or whitespace bytes not accepted"
    end,
    BOk = begin
        B1 = xac_concat_pair_contents_loop(
            [
                al_cons("a.aln", "(module a (export f) (def f () 1))"),
                al_cons("b.aln", "#!/usr/bin/env alien\n(import a)\n(def main () (a/f))")
            ],
            nil
        ),
        P1 = al_try(fun() -> parse_lisp(B1) end),
        B2 = xac_concat_pair_contents_loop([al_cons("a.aln", "#!/bin/sh\n#!/not-a-shebang\n(a)")], nil),
        P2 = al_try(fun() -> parse_lisp(B2) end),
        ((al_at(P1, 0) =:= ok) andalso
            (al_len(al_at(P1, 1)) =:= 3) andalso
            (al_at(P2, 0) =:= ok) andalso
            (al_len(al_at(P2, 1)) =:= 2))
    end,
    DupOk = begin
        F1 = al_cdr(xac_parse_lisp("(def (gid a) ((x a)) -> a x)")),
        F2 = al_cdr(xac_parse_lisp("(def (gid a) ((x a)) -> a x)")),
        S1 = xac_dup_scan_forms(F1, "a.aln", #{}, nil),
        R2 = case is_map(S1) of
            true -> xac_dup_scan_forms(F2, "b.aln", S1, nil);
            false -> ""
        end,
        (is_list(R2) andalso (string_find(R2, "Duplicate definition of gid", 0) >= 0))
    end,
    ModeOptOk = begin
        P = fun(Xs) -> R = xac_parse_args_loop(Xs, xac_default_opts()),
            case al_truthy(al_car(R)) of
                true -> xac_mode_only_opt_err(al_cdr(R));
                false -> "parse-err"
            end end,
        (is_list(P(["--file", "a.aln", "--out", "b"])) andalso
            is_list(P(["--file", "a.aln", "--lean-out", "b"])) andalso
            is_list(P(["--file", "a.aln", "--render-out", "b"])) andalso
            is_list(P(["--file", "a.aln", "--dry-run"])) andalso
            is_list(P(["--file", "a.aln", "--annotate"])) andalso
            is_list(P(["--file", "a.aln", "--module", "M"])) andalso
            al_null(P(["--file", "a.aln", "--lean", "--out", "b", "--module", "M"])) andalso
            al_null(P(["--file", "a.aln", "--render", "py", "--out", "b", "--annotate"])) andalso
            al_null(P(["--file", "a.aln", "--expand-macros", "--out", "b"])) andalso
            al_null(P(["--file", "a.aln", "--emit-air", "--out", "b"])) andalso
            al_null(P(["--setup-git-diff", "py", "--dry-run"])))
    end,
    case (Cp =:= nil orelse Cp =:= []) of
        true -> print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)");
        false ->
            print(
                (case (E2 =:= nil orelse E2 =:= []) of
                    true -> "[PASS] ";
                    false -> "[FAIL] "
                end ++ "reader-corpus " ++ Cp ++ case (E2 =:= nil orelse E2 =:= []) of
                    true -> "";
                    false -> (": " ++ E2)
                end)
            )
    end,
    print(
        (case (E1 =:= nil orelse E1 =:= []) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "reader-snippets" ++ case (E1 =:= nil orelse E1 =:= []) of
            true -> "";
            false -> (": " ++ E1)
        end)
    ),
    print(
        (case (E3 =:= nil orelse E3 =:= []) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "reader-agreed-syntax" ++ case (E3 =:= nil orelse E3 =:= []) of
            true -> "";
            false -> (": " ++ E3)
        end)
    ),
    print(
        (case al_truthy(ImpOk) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "import-prescan sees import after |...| tokens")
    ),
    print(
        (case al_truthy(BOk) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "bundle-concat strips per-file byte-0 shebangs safely")
    ),
    print(
        (case al_truthy(ArgsOk) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "--args accepts one proper list")
    ),
    print(
        (case al_truthy(DupOk) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "dup-scan detects cross-file generic (def (f a) ...) duplicates")
    ),
    print(
        (case al_truthy(ModeOptOk) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "mode-only flags fail closed outside their owning modes")
    ),
    case ((E1 =:= nil orelse E1 =:= []) andalso
        (E2 =:= nil orelse E2 =:= []) andalso
        (E3 =:= nil orelse E3 =:= []) andalso
        al_truthy(ImpOk) andalso
        al_truthy(BOk) andalso
        al_truthy(ArgsOk) andalso
        al_truthy(DupOk) andalso
        al_truthy(ModeOptOk)) of
        true -> 0;
        false -> 1
    end.

%% Reject --strict-types when combined with --no-typecheck or with non-compiling modes.
% -spec xac_strict_types_conflict_err(xac_opts()) -> any().
xac_strict_types_conflict_err(Opts) ->
    case al_null(maps:get("strict-types", Opts, nil)) of
        true -> nil;
        false -> case al_truthy(maps:get("no-typecheck", Opts, nil)) of
            true -> al_cons("cli", "--strict-types cannot be combined with --no-typecheck");
            false -> case al_truthy(maps:get("lean", Opts, nil)) of
                true -> al_cons("lean", "--lean cannot be combined with --strict-types");
                false -> case (not al_null(maps:get("render", Opts, nil))) of
                    true -> al_cons("render", "--render cannot be combined with --strict-types");
                    false -> case al_truthy(maps:get("daemon-start", Opts, nil)) of
                        true -> al_cons("daemon-start", "--daemon-start cannot be combined with --strict-types (pass --strict-types per request on --fast or --eval-fast)");
                        false -> case al_truthy(maps:get("daemon-stop", Opts, nil)) of
                            true -> al_cons("daemon-stop", "--daemon-stop cannot be combined with --strict-types");
                            false -> case al_truthy(maps:get("daemon-status", Opts, nil)) of
                                true -> al_cons("daemon-status", "--daemon-status cannot be combined with --strict-types");
                                false -> case (not al_null(maps:get("setup-git-diff", Opts, nil))) of
                                    true -> al_cons("setup-git-diff", "--setup-git-diff cannot be combined with --strict-types");
                                    false -> case al_truthy(maps:get("reader-self-test", Opts, nil)) of
                                        true -> al_cons("cli", "--reader-self-test cannot be combined with --strict-types");
                                        false -> case ((not al_null(maps:get("assemble", Opts, nil))) andalso
                                            (not al_truthy(xac_has_action_after_assemble(Opts)))) of
                                            true -> al_cons("assemble", "--assemble cannot be combined with --strict-types");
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
    end.

%% Map a stock ACR compile entry onto its `--acr-rt-qos` variant (mirrors xa-acr-rt-qos-entry in
%% src/xa_acr_driver.aln), so the flag swaps exactly the compiler `--call` target and nothing else.
% -spec xac_acr_rt_qos_entry(string()) -> string().
xac_acr_rt_qos_entry(Base) ->
    case (Base =:= "xa-acr-compile-elf-packed") of
        true -> "xa-acr-compile-elf-rt-qos-packed";
        false -> case (Base =:= "xa-acr-compile-elf-o2-packed") of
            true -> "xa-acr-compile-elf-o2-rt-qos-packed";
            false -> case (Base =:= "xa-acr-compile-elf-coop-packed") of
                true -> "xa-acr-compile-elf-coop-rt-qos-packed";
                false -> case (Base =:= "xa-acr-compile-a64-elf-packed") of
                    true -> "xa-acr-compile-a64-elf-rt-qos-packed";
                    false -> case (Base =:= "xa-acr-compile-a64-elf-o2-packed") of
                        true -> "xa-acr-compile-a64-elf-o2-rt-qos-packed";
                        false -> case (Base =:= "xa-acr-compile-a64-elf-coop-packed") of
                            true -> "xa-acr-compile-a64-elf-coop-rt-qos-packed";
                            false -> error(("--acr-rt-qos: no rt-qos variant of " ++ Base))
                        end
                    end
                end
            end
        end
    end.

%% Reject invalid --acr option combinations and ACR-only flags used without --acr.
% -spec xac_acr_conflict_err(xac_opts()) -> any().
xac_acr_conflict_err(Opts) ->
    case al_null(maps:get("acr", Opts, nil)) of
        true -> case al_truthy(maps:get("acr-coop", Opts, nil)) of
            true -> al_cons("cli", "--acr-coop requires --acr (or --runtime acr)");
            false -> case al_truthy(maps:get("acr-rt-qos", Opts, nil)) of
                true -> al_cons("cli", "--acr-rt-qos requires --acr (or --runtime acr)");
                false -> case (not al_null(maps:get("acr-workers", Opts, nil))) of
                    true -> al_cons("cli", "--acr-workers requires --acr (or --runtime acr)");
                    false -> case al_truthy(maps:get("no-actor-fastpath", Opts, nil)) of
                        true -> al_cons("cli", "--no-actor-fastpath requires --acr (or --runtime acr)");
                        false -> nil
                    end
                end
            end
        end;
        false -> case (not al_null(maps:get("lib-tc", Opts, nil))) of
            true -> al_cons("compile", ("--acr cannot be combined with --lib-tc=" ++ maps:get("lib-tc", Opts, nil)));
            false -> case al_truthy(maps:get("win64-leaf-tier2", Opts, nil)) of
                true -> al_cons("compile", "--acr cannot be combined with --win64-leaf-tier2");
                false -> case (al_truthy(xac_acr_obj_target_p(Opts)) andalso (not al_truthy(xac_obj_mode_p(Opts)))) of
                    true -> al_cons("compile", ("--acr on " ++ maps:get("target", Opts, nil) ++ " builds " ++ xac_acr_obj_kind(Opts) ++ " object: use --out-obj (or --link-*)"));
                    false -> case (al_truthy(xac_acr_obj_target_p(Opts)) andalso
                        (al_truthy(maps:get("acr-coop", Opts, nil)) orelse al_truthy(maps:get("acr-rt-qos", Opts, nil)))) of
                        true -> al_cons("compile", ("--acr-coop and --acr-rt-qos are not supported for " ++ maps:get("target", Opts, nil) ++ " ACR objects"));
                        false -> case (al_truthy(xac_acr_obj_target_p(Opts)) andalso
                            ((not al_null(maps:get("acr-workers", Opts, nil))) orelse
                                al_truthy(maps:get("no-actor-fastpath", Opts, nil)))) of
                            true -> al_cons("cli", "--acr-workers / --no-actor-fastpath apply to --acr runs; set ALIEN_ACR_WORKERS in the host process");
                            false -> case (al_truthy(xac_acr_obj_target_p(Opts)) andalso
                                ((not al_null(maps:get("manifest", Opts, nil))) orelse
                                    (not al_null(maps:get("minos", Opts, nil))) orelse
                                    (not al_null(maps:get("sdk-version", Opts, nil))))) of
                                true -> al_cons("compile", ("--acr on " ++ maps:get("target", Opts, nil) ++ " supports --file, --lib, --lib-prefix, --emit-header, --emit-modulemap, --gc-size," ++ " --strict-types, --strict-c-abi and -O2"));
                                false -> case (al_truthy(xac_acr_obj_target_p(Opts)) andalso al_truthy(maps:get("no-typecheck", Opts, nil))) of
                                    true -> al_cons("compile", ("--acr on " ++ maps:get("target", Opts, nil) ++ " does not support --no-typecheck"));
                                    false -> case (al_truthy(xac_acr_obj_target_p(Opts)) andalso
                                        (al_truthy(maps:get("check-contracts", Opts, nil)) orelse
                                            al_truthy(maps:get("debug-info", Opts, nil)) orelse
                                            ((not al_null(maps:get("caps", Opts, nil))) andalso
                                                (not (maps:get("caps", Opts, nil) =:= "all"))))) of
                                        true -> al_cons("compile", ("--acr on " ++ case maps:get("target", Opts, nil) of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        "x86-64-linux"
end ++ " does not support --caps (other than all), --check-contracts or -g"));
                                        false -> case ((not al_truthy(xac_acr_obj_target_p(Opts))) andalso
                                            (not al_truthy(xac_elf_exe_target_p(Opts)))) of
                                            true -> al_cons("compile", ("--acr is not supported on " ++ maps:get("target", Opts, nil) ++ " (ACR targets: x86-64-linux, aarch64-linux, and Apple / Android --out-obj objects)"));
                                            false -> case ((not al_truthy(xac_acr_obj_target_p(Opts))) andalso
                                                (al_truthy(xac_obj_mode_p(Opts)) orelse al_truthy(maps:get("lib", Opts, nil)))) of
                                                true -> al_cons("compile", "--acr can only be used with ELF compilation (--file or --aln-manifest)");
                                                false -> case (al_truthy(maps:get("acr-coop", Opts, nil)) andalso al_truthy(maps:get("o2", Opts, nil))) of
                                                    true -> al_cons("compile", "--acr-coop cannot be combined with -O2");
                                                    false -> case (not al_null(maps:get("jit-aln", Opts, nil))) of
                                                        true -> al_cons("cli", "--acr cannot be combined with --jit-aln");
                                                        false -> case (al_truthy(maps:get("sandbox", Opts, nil)) orelse al_truthy(maps:get("safe-jit", Opts, nil))) of
                                                            true -> al_cons("cli", "--acr cannot be combined with --sandbox or --safe-jit");
                                                            false -> case al_truthy(maps:get("fast", Opts, nil)) of
                                                                true -> al_cons("compile", "--acr cannot be combined with --fast");
                                                                false -> case ((al_truthy(maps:get("xao-cache", Opts, nil)) orelse al_truthy(maps:get("auto-xao", Opts, nil))) andalso
                                                                    (not (xac_xao_link_target(Opts) =:= "x86_64-linux"))) of
                                                                    true -> al_cons("compile", "--acr with --xao-cache or --auto-xao is currently supported for x86-64-linux only");
                                                                    false -> case ((al_truthy(maps:get("xao-cache", Opts, nil)) orelse al_truthy(maps:get("auto-xao", Opts, nil))) andalso
                                                                        al_truthy(maps:get("acr-rt-qos", Opts, nil))) of
                                                                        true -> al_cons("compile", "--acr-rt-qos cannot be combined with --xao-cache or --auto-xao");
                                                                        false -> case (not al_null(maps:get("eval-fast", Opts, nil))) of
                                                                            true -> al_cons("cli", "--acr cannot be combined with --eval-fast");
                                                                            false -> case (al_truthy(maps:get("compile-daemon", Opts, nil)) orelse
                                                                                al_truthy(maps:get("daemon-start", Opts, nil)) orelse
                                                                                al_truthy(maps:get("daemon-stop", Opts, nil)) orelse
                                                                                al_truthy(maps:get("daemon-status", Opts, nil))) of
                                                                                true -> al_cons("cli", "--acr cannot be combined with daemon modes");
                                                                                false -> case (al_truthy(maps:get("verify", Opts, nil)) orelse
                                                                                    al_truthy(maps:get("verify-native", Opts, nil)) orelse
                                                                                    al_truthy(maps:get("lean", Opts, nil)) orelse
                                                                                    (not al_null(maps:get("render", Opts, nil))) orelse
                                                                                    al_truthy(maps:get("fmt", Opts, nil)) orelse
                                                                                    al_truthy(maps:get("expand-macros", Opts, nil)) orelse
                                                                                    al_truthy(maps:get("emit-air", Opts, nil)) orelse
                                                                                    al_truthy(maps:get("emit-air-l", Opts, nil)) orelse
                                                                                    (not al_null(maps:get("setup-git-diff", Opts, nil))) orelse
                                                                                    al_truthy(maps:get("reader-self-test", Opts, nil))) of
                                                                                    true -> al_cons("cli", "--acr can only be used with ELF compilation (--file or --aln-manifest)");
                                                                                    false -> case (not al_null(maps:get("trace", Opts, nil))) of
                                                                                        true -> al_cons("compile", "--acr does not support --trace");
                                                                                        false -> case al_truthy(maps:get("profile", Opts, nil)) of
                                                                                            true -> al_cons("compile", case al_truthy(maps:get("profile-json", Opts, nil)) of
    true -> "--acr does not support --profile-json";
    false -> "--acr does not support --profile"
end);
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
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Name the batch-compile, daemon-control or warm-eval mode selected in opts (the CLI stage label), or nil.
% -spec xac_daemon_like_mode(xac_opts()) -> any().
xac_daemon_like_mode(Opts) ->
    case al_truthy(maps:get("compile-daemon", Opts, nil)) of
        true -> "compile-daemon";
        false -> case al_truthy(maps:get("daemon-start", Opts, nil)) of
            true -> "daemon-start";
            false -> case al_truthy(maps:get("daemon-stop", Opts, nil)) of
                true -> "daemon-stop";
                false -> case al_truthy(maps:get("daemon-status", Opts, nil)) of
                    true -> "daemon-status";
                    false -> case (not al_null(maps:get("eval-fast", Opts, nil))) of
                        true -> "eval-fast";
                        false -> nil
                    end
                end
            end
        end
    end.

%% First per-build flag in opts that mode cannot honor, as it would be spelled on the command line, or nil:
%% `--compile-daemon` serves every batch request with the default packed x86-64 `-O1` shaken build and all capabilities,
%% the daemon controls build nothing, and `--eval-fast` runs in the daemon's sandboxed eval worker (which validates
%% `--caps` itself).
% -spec xac_daemon_dropped_flag(xac_opts(), string()) -> any().
xac_daemon_dropped_flag(Opts, Mode) ->
    Caps = maps:get("caps", Opts, nil),
    case ((not (Caps =:= nil orelse Caps =:= [])) andalso
        (not (Mode =:= "eval-fast")) andalso
        (not (Caps =:= "all"))) of
        true -> ("--caps " ++ Caps);
        false -> case al_truthy(maps:get("check-contracts", Opts, nil)) of
            true -> "--check-contracts";
            false -> case (not al_null(maps:get("trace", Opts, nil))) of
                true -> "--trace";
                false -> case al_truthy(maps:get("profile", Opts, nil)) of
                    true -> case al_truthy(maps:get("profile-json", Opts, nil)) of
                        true -> "--profile-json";
                        false -> "--profile"
                    end;
                    false -> case al_truthy(maps:get("opt-size", Opts, nil)) of
                        true -> "-Os";
                        false -> case al_truthy(maps:get("o2", Opts, nil)) of
                            true -> "-O2";
                            false -> case al_truthy(xac_non_x64_target_p(Opts)) of
                                true -> ("--target " ++ maps:get("target", Opts, nil));
                                false -> case al_truthy(maps:get("no-shake", Opts, nil)) of
                                    true -> "--no-shake";
                                    false -> case (al_truthy(maps:get("shake", Opts, nil)) andalso (not (Mode =:= "compile-daemon"))) of
                                        true -> "--shake";
                                        false -> case al_truthy(maps:get("debug-info", Opts, nil)) of
                                            true -> "-g";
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
    end.

%% Fail closed instead of silently dropping a capability restriction, contract checks, tracing, profiling, -O2, an
%% AArch64 target or a shake setting that the batch compile daemon, the daemon controls or `--eval-fast` cannot apply.
% -spec xac_daemon_flags_conflict_err(xac_opts()) -> any().
xac_daemon_flags_conflict_err(Opts) ->
    Mode = xac_daemon_like_mode(Opts),
    Bad = case (Mode =:= nil orelse Mode =:= []) of
        true -> nil;
        false -> xac_daemon_dropped_flag(Opts, Mode)
    end,
    case (Bad =:= nil orelse Bad =:= []) of
        true -> nil;
        false -> case (Mode =:= "compile-daemon") of
            true -> al_cons(Mode, ("--compile-daemon does not support " ++ Bad ++ " (batch requests always build the default x86-64 -O1 binary with all capabilities)"));
            false -> case (Mode =:= "eval-fast") of
                true -> al_cons(Mode, ("--eval-fast does not support " ++ Bad));
                false -> al_cons(Mode, ("--" ++ Mode ++ " does not support " ++ Bad ++ " (pass build flags per request on --fast)"))
            end
        end
    end.

%% Reject --no-typecheck in verification, extraction, rendering, daemon-control, and non-compiling modes.
% -spec xac_no_typecheck_conflict_err(xac_opts()) -> any().
xac_no_typecheck_conflict_err(Opts) ->
    case al_null(maps:get("no-typecheck", Opts, nil)) of
        true -> nil;
        false -> case al_truthy(maps:get("verify", Opts, nil)) of
            true -> al_cons("verify", "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program");
            false -> case al_truthy(maps:get("lean", Opts, nil)) of
                true -> al_cons("lean", "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)");
                false -> case (not al_null(maps:get("render", Opts, nil))) of
                    true -> al_cons("render", "--render cannot be combined with --no-typecheck");
                    false -> case al_truthy(maps:get("daemon-start", Opts, nil)) of
                        true -> al_cons("daemon-start", "--daemon-start cannot be combined with --no-typecheck (pass --no-typecheck per request on --fast or --eval-fast)");
                        false -> case al_truthy(maps:get("daemon-stop", Opts, nil)) of
                            true -> al_cons("daemon-stop", "--daemon-stop cannot be combined with --no-typecheck");
                            false -> case al_truthy(maps:get("daemon-status", Opts, nil)) of
                                true -> al_cons("daemon-status", "--daemon-status cannot be combined with --no-typecheck");
                                false -> case (not al_null(maps:get("setup-git-diff", Opts, nil))) of
                                    true -> al_cons("setup-git-diff", "--setup-git-diff cannot be combined with --no-typecheck");
                                    false -> case al_truthy(maps:get("reader-self-test", Opts, nil)) of
                                        true -> al_cons("cli", "--reader-self-test cannot be combined with --no-typecheck");
                                        false -> case ((not al_null(maps:get("assemble", Opts, nil))) andalso
                                            (not al_truthy(xac_has_action_after_assemble(Opts)))) of
                                            true -> al_cons("assemble", "--assemble cannot be combined with --no-typecheck");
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
    end.

%% Count how many mutually exclusive primary build output flags are set in opts.
% -spec xac_output_mode_count(xac_opts()) -> integer().
xac_output_mode_count(Opts) ->
    al_wrap((case (not al_null(maps:get("bin", Opts, nil))) of
    true -> 1;
    false -> 0
end + al_wrap((case (not al_null(maps:get("out-obj", Opts, nil))) of
    true -> 1;
    false -> 0
end + al_wrap((case (not al_null(maps:get("link-exe", Opts, nil))) of
    true -> 1;
    false -> 0
end + al_wrap((case (not al_null(maps:get("link-shared", Opts, nil))) of
    true -> 1;
    false -> 0
end + case (not al_null(maps:get("link-staticlib", Opts, nil))) of
    true -> 1;
    false -> 0
end)))))))).

%% Return the first active `--wasm-*` flag name in opts, or nil if none is set.
% local
% -spec xac_first_wasm_flag(xac_opts()) -> any().
xac_first_wasm_flag(Opts) ->
    case al_truthy(maps:get("wasm-no-eh", Opts, nil)) of
        true -> "--wasm-no-eh";
        false -> case al_truthy(maps:get("wasm-no-simd", Opts, nil)) of
            true -> "--wasm-no-simd";
            false -> case al_truthy(maps:get("wasm-no-tail-call", Opts, nil)) of
                true -> "--wasm-no-tail-call";
                false -> case al_truthy(maps:get("wasm-compact", Opts, nil)) of
                    true -> "--wasm-compact";
                    false -> case al_truthy(maps:get("wasm-strip", Opts, nil)) of
                        true -> "--wasm-strip";
                        false -> case al_truthy(maps:get("wasm-embedded", Opts, nil)) of
                            true -> "--wasm-embedded";
                            false -> case al_truthy(maps:get("wasm-import-memory", Opts, nil)) of
                                true -> "--wasm-import-memory";
                                false -> case (not al_null(maps:get("wasm-min-pages", Opts, nil))) of
                                    true -> "--wasm-min-pages";
                                    false -> case (not al_null(maps:get("wasm-max-pages", Opts, nil))) of
                                        true -> "--wasm-max-pages";
                                        false -> case (not al_null(maps:get("wasm-stack-size", Opts, nil))) of
                                            true -> "--wasm-stack-size";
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
    end.

%% Return the first active multi-target/object/link flag name in opts, or nil if none is set.
% -spec xac_first_mt_flag(xac_opts()) -> any().
xac_first_mt_flag(Opts) ->
    case (not al_null(maps:get("out-obj", Opts, nil))) of
        true -> "--out-obj";
        false -> case (not al_null(maps:get("link-exe", Opts, nil))) of
            true -> "--link-exe";
            false -> case (not al_null(maps:get("link-shared", Opts, nil))) of
                true -> "--link-shared";
                false -> case (not al_null(maps:get("link-staticlib", Opts, nil))) of
                    true -> "--link-staticlib";
                    false -> case al_truthy(maps:get("lib", Opts, nil)) of
                        true -> "--lib";
                        false -> case al_truthy(maps:get("strict-c-abi", Opts, nil)) of
                            true -> "--strict-c-abi";
                            false -> case (not al_null(maps:get("lib-prefix", Opts, nil))) of
                                true -> "--lib-prefix";
                                false -> case (not al_null(maps:get("lib-tc", Opts, nil))) of
                                    true -> "--lib-tc";
                                    false -> case al_truthy(maps:get("win64-leaf-tier2", Opts, nil)) of
                                        true -> "--win64-leaf-tier2";
                                        false -> case (not al_null(maps:get("emit-header", Opts, nil))) of
                                            true -> "--emit-header";
                                            false -> case (not al_null(maps:get("emit-modulemap", Opts, nil))) of
                                                true -> "--emit-modulemap";
                                                false -> case (not al_null(maps:get("android-api", Opts, nil))) of
                                                    true -> "--android-api";
                                                    false -> case (not al_null(maps:get("minos", Opts, nil))) of
                                                        true -> "--minos";
                                                        false -> case (not al_null(maps:get("sdk-version", Opts, nil))) of
                                                            true -> "--sdk-version";
                                                            false -> case (not al_null(maps:get("link-libs-rev", Opts, nil))) of
                                                                true -> "--link-lib";
                                                                false -> case (not al_null(maps:get("link-dirs-rev", Opts, nil))) of
                                                                    true -> "--link-dir";
                                                                    false -> case al_truthy(xac_wasm_flags_p(Opts)) of
                                                                        true -> xac_first_wasm_flag(Opts);
                                                                        false -> case (not al_null(maps:get("a64-lse", Opts, nil))) of
                                                                            true -> case (maps:get("a64-lse", Opts, nil) =:= "off") of
                                                                                true -> "--no-a64-lse";
                                                                                false -> "--a64-lse"
                                                                            end;
                                                                            false -> case (not al_null(maps:get("a64-dotprod", Opts, nil))) of
                                                                                true -> case (maps:get("a64-dotprod", Opts, nil) =:= "off") of
                                                                                    true -> "--no-a64-dotprod";
                                                                                    false -> "--a64-dotprod"
                                                                                end;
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
                    end
                end
            end
        end
    end.

%% Return the active non-compile mode flag name for conflict diagnostics, or nil.
% -spec xac_active_non_compile_flag(xac_opts()) -> any().
xac_active_non_compile_flag(Opts) ->
    case al_truthy(maps:get("emit-air", Opts, nil)) of
        true -> "--emit-air";
        false -> case al_truthy(maps:get("emit-air-l", Opts, nil)) of
            true -> "--emit-air-l";
            false -> case al_truthy(maps:get("lean", Opts, nil)) of
                true -> "--lean";
                false -> case (not al_null(maps:get("render", Opts, nil))) of
                    true -> "--render";
                    false -> case al_truthy(maps:get("fmt", Opts, nil)) of
                        true -> "--fmt";
                        false -> case al_truthy(maps:get("verify", Opts, nil)) of
                            true -> "--verify";
                            false -> case al_truthy(maps:get("verify-native", Opts, nil)) of
                                true -> "--verify-native";
                                false -> case al_truthy(maps:get("expand-macros", Opts, nil)) of
                                    true -> "--expand-macros";
                                    false -> case (not al_null(maps:get("jit-aln", Opts, nil))) of
                                        true -> "--jit-aln";
                                        false -> case al_truthy(maps:get("compile-daemon", Opts, nil)) of
                                            true -> "--compile-daemon";
                                            false -> case al_truthy(maps:get("daemon-start", Opts, nil)) of
                                                true -> "--daemon-start";
                                                false -> case al_truthy(maps:get("daemon-stop", Opts, nil)) of
                                                    true -> "--daemon-stop";
                                                    false -> case al_truthy(maps:get("daemon-status", Opts, nil)) of
                                                        true -> "--daemon-status";
                                                        false -> case (not al_null(maps:get("eval-fast", Opts, nil))) of
                                                            true -> "--eval-fast";
                                                            false -> case (not al_null(maps:get("setup-git-diff", Opts, nil))) of
                                                                true -> "--setup-git-diff";
                                                                false -> case al_truthy(maps:get("reader-self-test", Opts, nil)) of
                                                                    true -> "--reader-self-test";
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
        end
    end.

%% Reject modes that do not compile user code through a verified backend.
% local
% -spec xac_verify_ir_conflict_err(xac_opts()) -> any().
xac_verify_ir_conflict_err(Opts) ->
    case al_truthy(maps:get("verify-ir", Opts, nil)) of
        true ->
            Other = case xac_active_non_compile_flag(Opts) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case al_truthy(maps:get("check-only", Opts, nil)) of
                        true -> "--check-only";
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case case al_truthy(maps:get("assemble", Opts, nil)) of
                                true -> "--assemble";
                                false -> nil
                            end of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case al_truthy(maps:get("acr", Opts, nil)) of
                                        true -> "--acr";
                                        false -> nil
                                    end
                            end
                    end
            end,
            case al_truthy(Other) of
                true -> al_cons("cli", ("--verify-ir cannot be combined with " ++ Other));
                false -> nil
            end;
        false -> nil
    end.

%% Validate multi-target, --out-obj, --lib, Apple version, and --link-* flag combinations fail-closed.
% !caps: !exec
% -spec xac_mt_conflict_err(xac_opts()) -> any().
xac_mt_conflict_err(Opts) ->
    Apple = xac_apple_target_p(Opts),
    Ios = xac_ios_target_p(Opts),
    Tgt = xac_target_name(Opts),
    NcFlag = xac_active_non_compile_flag(Opts),
    MtFlag = xac_first_mt_flag(Opts),
    Wasm = xac_wasm_target_p(Opts),
    Xtgt = case xac_android_target_p(Opts) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xac_windows_target_p(Opts) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    Wasm
            end
    end,
    case (al_truthy(Apple) andalso al_truthy(maps:get("safe-jit", Opts, nil))) of
        true -> al_cons("jit", ("--safe-jit is not supported on " ++ Tgt));
        false -> case (al_truthy(Apple) andalso al_truthy(maps:get("sandbox", Opts, nil))) of
            true -> al_cons("jit", ("--sandbox is not supported on " ++ Tgt));
            false -> case (al_truthy(Apple) andalso (not al_null(maps:get("jit-aln", Opts, nil)))) of
                true -> al_cons("jit", ("--jit-aln is not supported on " ++ Tgt));
                false -> case (al_truthy(Xtgt) andalso al_truthy(maps:get("safe-jit", Opts, nil))) of
                    true -> al_cons("jit", ("--safe-jit is not supported on " ++ Tgt));
                    false -> case (al_truthy(Xtgt) andalso al_truthy(maps:get("sandbox", Opts, nil))) of
                        true -> al_cons("jit", ("--sandbox is not supported on " ++ Tgt));
                        false -> case (al_truthy(Xtgt) andalso (not al_null(maps:get("jit-aln", Opts, nil)))) of
                            true -> al_cons("jit", ("--jit-aln is not supported on " ++ Tgt));
                            false -> case ((not (NcFlag =:= nil orelse NcFlag =:= [])) andalso
                                (not (MtFlag =:= nil orelse MtFlag =:= []))) of
                                true -> al_cons("cli", (MtFlag ++ " cannot be combined with " ++ NcFlag));
                                false -> case ((not al_null(maps:get("assemble", Opts, nil))) andalso
                                    (not al_truthy(xac_has_action_after_assemble(Opts))) andalso
                                    (not (MtFlag =:= nil orelse MtFlag =:= []))) of
                                    true -> al_cons("cli", (MtFlag ++ " cannot be combined with --assemble"));
                                    false -> case ((not al_truthy(xac_elf_exe_target_p(Opts))) andalso
                                        (not al_null(maps:get("bin", Opts, nil))) andalso
                                        (not (((not al_null(maps:get("xao-cache", Opts, nil))) orelse
                                                al_truthy(maps:get("auto-xao", Opts, nil))) andalso
                                            al_truthy(xac_xao_target_p(Opts))))) of
                                        true -> al_cons("compile", ("--out-elf is not supported on " ++ Tgt ++ " (" ++ xac_obj_only_hint(Opts) ++ ")"));
                                        false -> case (al_truthy(Wasm) andalso (not al_null(xac_link_mode(Opts)))) of
                                            true -> al_cons("compile", ("--" ++ xac_link_mode(Opts) ++ " is not supported on " ++ Tgt ++ " (wasm32 has no native link step; the --out-obj <path.wasm> module is the final artifact)"));
                                            false -> case (al_truthy(Xtgt) andalso (not al_truthy(Ios)) andalso (not al_null(maps:get("run", Opts, nil)))) of
                                                true -> al_cons("run", ("--run is not supported on " ++ Tgt ++ " (cross-compiled artifact; run it on the target host)"));
                                                false -> case ((not al_null(maps:get("android-api", Opts, nil))) andalso
                                                    (not al_truthy(xac_android_target_p(Opts)))) of
                                                    true -> al_cons("cli", ("--android-api is only supported on Android targets (aarch64-linux-android, x86-64-linux-android); got " ++ Tgt));
                                                    false -> case ((not al_null(maps:get("a64-lse", Opts, nil))) andalso
                                                        (not al_truthy(xac_any_a64_target_p(Opts)))) of
                                                        true -> al_cons("cli", (case (maps:get("a64-lse", Opts, nil) =:= "off") of
    true -> "--no-a64-lse";
    false -> "--a64-lse"
end ++ " is only supported on AArch64 targets; got " ++ Tgt));
                                                        false -> case ((not al_null(maps:get("a64-dotprod", Opts, nil))) andalso
                                                            (not al_truthy(xac_any_a64_target_p(Opts)))) of
                                                            true -> al_cons("cli", (case (maps:get("a64-dotprod", Opts, nil) =:= "off") of
    true -> "--no-a64-dotprod";
    false -> "--a64-dotprod"
end ++ " is only supported on AArch64 targets; got " ++ Tgt));
                                                            false -> case ((not al_null(maps:get("emit-modulemap", Opts, nil))) andalso
                                                                al_null(maps:get("emit-header", Opts, nil))) of
                                                                true -> al_cons("cli", "--emit-modulemap requires --emit-header <path>");
                                                                false -> case (al_truthy(Ios) andalso (not al_null(maps:get("link-exe", Opts, nil)))) of
                                                                    true -> al_cons("compile", ("--link-exe is not supported on " ++ Tgt ++ " (iOS targets are library-only; use --out-obj or --link-staticlib)"));
                                                                    false -> case (al_truthy(Ios) andalso (not al_null(maps:get("run", Opts, nil)))) of
                                                                        true -> al_cons("run", ("--run is not supported on " ++ Tgt ++ " (iOS targets are library-only)"));
                                                                        false -> case (al_truthy(xac_darwin_target_p(Opts)) andalso
                                                                            (not al_null(maps:get("run", Opts, nil))) andalso
                                                                            (not al_truthy(xac_host_darwin_p()))) of
                                                                            true -> al_cons("run", "--run on aarch64-apple-darwin is not supported on a non-Darwin host");
                                                                            false -> case ((not al_null(maps:get("minos", Opts, nil))) andalso (not al_truthy(Apple))) of
                                                                                true -> al_cons("cli", ("--minos is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got " ++ Tgt));
                                                                                false -> case ((not al_null(maps:get("sdk-version", Opts, nil))) andalso (not al_truthy(Apple))) of
                                                                                    true -> al_cons("cli", ("--sdk-version is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got " ++ Tgt));
                                                                                    false -> case ((not al_null(maps:get("out-obj", Opts, nil))) andalso
                                                                                        (not al_null(maps:get("bin", Opts, nil)))) of
                                                                                        true -> al_cons("cli", "--out-obj cannot be combined with --out-elf/--bin");
                                                                                        false -> case (xac_output_mode_count(Opts) > 1) of
                                                                                            true -> al_cons("cli", "--out-elf/--bin, --out-obj, --link-exe, --link-shared, and --link-staticlib are mutually exclusive");
                                                                                            false -> case (al_truthy(maps:get("lib", Opts, nil)) andalso (not al_null(maps:get("bin", Opts, nil)))) of
                                                                                                true -> al_cons("cli", "--lib cannot be combined with --out-elf (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)");
                                                                                                false -> case (al_truthy(maps:get("lib", Opts, nil)) andalso (not al_null(maps:get("link-exe", Opts, nil)))) of
                                                                                                    true -> al_cons("cli", "--lib cannot be combined with --link-exe (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)");
                                                                                                    false -> case (al_truthy(maps:get("lib", Opts, nil)) andalso (not al_truthy(xac_obj_mode_p(Opts)))) of
                                                                                                        true -> al_cons("cli", "--lib requires --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>");
                                                                                                        false -> case ((not al_null(maps:get("lib-prefix", Opts, nil))) andalso
                                                                                                            (not al_truthy(xac_effective_lib_p(Opts)))) of
                                                                                                            true -> al_cons("cli", "--lib-prefix requires --lib (or --link-shared/--link-staticlib, or an iOS target)");
                                                                                                            false -> case ((not al_null(maps:get("lib-tc", Opts, nil))) andalso
                                                                                                                (not al_truthy(xac_effective_lib_p(Opts)))) of
                                                                                                                true -> al_cons("cli", "--lib-tc requires --lib (or --link-shared/--link-staticlib)");
                                                                                                                false -> case ((not al_null(maps:get("lib-tc", Opts, nil))) andalso (not (Tgt =:= "x86-64-linux"))) of
                                                                                                                    true -> al_cons("cli", ("--lib-tc is only supported on x86-64-linux --lib; got " ++ Tgt));
                                                                                                                    false -> case ((not al_null(maps:get("lib-tc", Opts, nil))) andalso
                                                                                                                        al_truthy(maps:get("freestanding", Opts, nil))) of
                                                                                                                        true -> al_cons("cli", "--lib-tc cannot be combined with --freestanding");
                                                                                                                        false -> case ((maps:get("lib-tc", Opts, nil) =:= "r15") andalso
                                                                                                                            (al_truthy(maps:get("safe-jit", Opts, nil)) orelse al_truthy(maps:get("sandbox", Opts, nil)))) of
                                                                                                                            true -> al_cons("jit", "--lib-tc=r15 cannot be combined with --safe-jit or --sandbox");
                                                                                                                            false -> case (al_truthy(maps:get("win64-leaf-tier2", Opts, nil)) andalso
                                                                                                                                (not (al_truthy(xac_obj_mode_p(Opts)) andalso al_truthy(xac_effective_lib_p(Opts))))) of
                                                                                                                                true -> al_cons("cli", "--win64-leaf-tier2 requires --lib with --out-obj (or --link-shared/--link-staticlib)");
                                                                                                                                false -> case (al_truthy(maps:get("win64-leaf-tier2", Opts, nil)) andalso
                                                                                                                                    (not (Tgt =:= "x86-64-pc-windows-msvc"))) of
                                                                                                                                    true -> al_cons("cli", ("--win64-leaf-tier2 is only supported on x86-64-pc-windows-msvc --lib; got " ++ Tgt));
                                                                                                                                    false -> case (al_truthy(maps:get("win64-leaf-tier2", Opts, nil)) andalso
                                                                                                                                        al_truthy(maps:get("freestanding", Opts, nil))) of
                                                                                                                                        true -> al_cons("cli", "--win64-leaf-tier2 cannot be combined with --freestanding");
                                                                                                                                        false -> case ((not al_null(maps:get("emit-header", Opts, nil))) andalso
                                                                                                                                            (not al_truthy(xac_obj_mode_p(Opts)))) of
                                                                                                                                            true -> al_cons("cli", "--emit-header requires --out-obj, --link-exe, --link-shared, or --link-staticlib");
                                                                                                                                            false -> case (al_truthy(maps:get("strict-c-abi", Opts, nil)) andalso (not al_truthy(xac_obj_mode_p(Opts)))) of
                                                                                                                                                true -> al_cons("cli", "--strict-c-abi requires --out-obj, --link-exe, --link-shared, or --link-staticlib");
                                                                                                                                                false -> case (((not al_null(maps:get("link-libs-rev", Opts, nil))) orelse
                                                                                                                                                        (not al_null(maps:get("link-dirs-rev", Opts, nil)))) andalso
                                                                                                                                                    al_null(maps:get("link-exe", Opts, nil)) andalso
                                                                                                                                                    al_null(maps:get("link-shared", Opts, nil))) of
                                                                                                                                                    true -> al_cons("cli", "--link-lib and --link-dir require --link-exe or --link-shared");
                                                                                                                                                    false -> case ((not al_null(maps:get("run", Opts, nil))) andalso
                                                                                                                                                        ((not al_null(maps:get("out-obj", Opts, nil))) orelse
                                                                                                                                                            (not al_null(maps:get("link-shared", Opts, nil))) orelse
                                                                                                                                                            (not al_null(maps:get("link-staticlib", Opts, nil))) orelse
                                                                                                                                                            al_truthy(maps:get("lib", Opts, nil)))) of
                                                                                                                                                        true -> al_cons("cli", "--run cannot be combined with --out-obj, --lib, --link-shared, or --link-staticlib");
                                                                                                                                                        false -> case (((not al_null(maps:get("xao-cache", Opts, nil))) orelse
                                                                                                                                                                al_truthy(maps:get("auto-xao", Opts, nil))) andalso
                                                                                                                                                            (al_truthy(xac_obj_mode_p(Opts)) orelse (not al_truthy(xac_xao_target_p(Opts))))) of
                                                                                                                                                            true -> al_cons("compile", "--xao-cache/--auto-xao supports Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets (without --out-obj/--link-*/--lib)");
                                                                                                                                                            false -> case (((not al_null(maps:get("xao-cache", Opts, nil))) orelse
                                                                                                                                                                    al_truthy(maps:get("auto-xao", Opts, nil))) andalso
                                                                                                                                                                (not al_truthy(xac_elf_exe_target_p(Opts))) andalso
                                                                                                                                                                (not al_null(maps:get("gc-size", Opts, nil)))) of
                                                                                                                                                                true -> al_cons("compile", "--gc-size cannot be combined with --xao-cache/--auto-xao on Apple Silicon or Windows targets");
                                                                                                                                                                false -> case ((not al_truthy(xac_elf_exe_target_p(Opts))) andalso
                                                                                                                                                                    (NcFlag =:= nil orelse NcFlag =:= []) andalso
                                                                                                                                                                    (not al_truthy(xac_obj_mode_p(Opts))) andalso
                                                                                                                                                                    (not (((not al_null(maps:get("xao-cache", Opts, nil))) orelse
                                                                                                                                                                            al_truthy(maps:get("auto-xao", Opts, nil))) andalso
                                                                                                                                                                        al_truthy(xac_xao_target_p(Opts)))) andalso
                                                                                                                                                                    ((not al_null(maps:get("file", Opts, nil))) orelse
                                                                                                                                                                        (not al_null(maps:get("manifest", Opts, nil))))) of
                                                                                                                                                                    true -> al_cons("compile", ("--out-elf is not supported on " ++ Tgt ++ " (" ++ xac_obj_only_hint(Opts) ++ ")"));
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

%% Apply ALIEN_A64_LSE=1|0 only for AArch64 compile invocations after non-compile mode conflict checks pass.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_apply_lse_env(xac_opts()) -> xac_opts().
xac_apply_lse_env(Opts) ->
    case (al_null(maps:get("a64-lse", Opts, nil)) andalso
        al_null(xac_active_non_compile_flag(Opts)) andalso
        (not al_truthy(maps:get("check-only", Opts, nil))) andalso
        (not al_truthy(maps:get("assemble", Opts, nil))) andalso
        (not al_truthy(maps:get("help", Opts, nil))) andalso
        (not al_truthy(xac_freestanding_target_p(Opts))) andalso
        al_truthy(xac_any_a64_target_p(Opts))) of
        true ->
            LseEnv = xac_getenv("ALIEN_A64_LSE"),
            case (LseEnv =:= "1") of
                true -> al_put(Opts, "a64-lse", "on");
                false -> case (LseEnv =:= "0") of
                    true -> al_put(Opts, "a64-lse", "off");
                    false -> Opts
                end
            end;
        false -> Opts
    end.

%% Exported standalone xa_cli entrypoint: handle internal daemon RPC worker, parse/validate args, snapshot streams, and dispatch.
% !caps: (!io !fs !net !exec !try)
% -spec xa_cli_main() -> integer().
xa_cli_main() ->
    T0 = sys_time_ns(),
    Argv = sys_argv(),
    Argv0 = al_list_head_or(Argv, ""),
    Args = case (Argv =:= nil orelse Argv =:= []) of
        true -> nil;
        false -> al_cdr(Argv)
    end,
    SelfDir = Argv0,
    case (al_car(Args) =:= "--internal-daemon-rpc") of
        true -> Ms = xac_parse_uint(al_nth(2, Args)),
        case ((not al_null(al_car(al_cdr(Args)))) andalso
            al_truthy(Ms) andalso
            (Ms >= 1) andalso
            (Ms =< 60000)) of
            true ->
                xac_ux_rpc_worker(
                    al_car(al_cdr(Args)),
                    Ms,
                    (al_list_head_or(al_cdr(al_cdr(al_cdr(Args))), nil) =:= "pipe")
                );
            false -> 1
        end;
        false -> case (Args =:= nil orelse Args =:= []) of
            true -> xac_err("no arguments given (use --help for usage)");
            false -> xac_let_ok_with(e(
                case al_truthy(xac_list_contains_p(Args, "--json")) of
                    true -> xac_emit_json_err("cli", e, 1, T0);
                    false -> xac_err(e)
                end
            ), (opts0(xac_host_darwin_result(xac_parse_args_loop(Args, xac_default_opts()))))(a__args(xac_validate_args(maps:get("args", opts0, nil)))), begin
                SourceOutputErr = xac_source_output_conflict_err(opts0),
                IrErr = xac_verify_ir_conflict_err(opts0),
                PreErr = case al_truthy(maps:get("help", opts0, nil)) of
                    true -> nil;
                    false -> case (al_truthy(maps:get("lean", opts0, nil)) andalso al_truthy(maps:get("alien-s", opts0, nil))) of
                        true -> xac_lean_alien_s_pre_err(opts0);
                        false -> case (al_truthy(xac_freestanding_target_p(opts0)) andalso al_truthy(maps:get("lean", opts0, nil))) of
                            true -> al_cons("lean", ("--lean on freestanding target " ++ maps:get("target", opts0, nil) ++ " requires --alien-s"));
                            false -> case al_truthy(xac_freestanding_target_p(opts0)) of
                                true -> xac_fs_pre_err(opts0);
                                false -> case (not al_null(xac_hosted_fs_flag_err(opts0))) of
                                    true -> xac_hosted_fs_flag_err(opts0);
                                    false -> case (al_truthy(maps:get("strict-types", opts0, nil)) andalso
                                        al_truthy(maps:get("no-typecheck", opts0, nil))) of
                                        true -> al_cons("cli", "--strict-types cannot be combined with --no-typecheck");
                                        false -> case al_truthy(SourceOutputErr) of
                                            true -> al_cons("cli", SourceOutputErr);
                                            false -> case al_truthy(IrErr) of
                                                true -> IrErr;
                                                false -> case (not al_null(xac_check_only_conflict_err(opts0))) of
                                                    true -> al_cons("cli", xac_check_only_conflict_err(opts0));
                                                    false -> case (al_truthy(maps:get("native", opts0, nil)) andalso
                                                        al_null(maps:get("verify", opts0, nil)) andalso
                                                        al_null(maps:get("verify-native", opts0, nil))) of
                                                        true -> al_cons("cli", "--native is only valid with --verify (use --verify --native or --verify-native)");
                                                        false -> case (al_truthy(maps:get("verify-native", opts0, nil)) orelse
                                                            (al_truthy(maps:get("verify", opts0, nil)) andalso al_truthy(maps:get("native", opts0, nil)))) of
                                                            true -> Ce = xac_verify_native_conflict_err(opts0),
                                                            case (Ce =:= nil orelse Ce =:= []) of
                                                                true -> nil;
                                                                false -> al_cons("verify-native", Ce)
                                                            end;
                                                            false -> case (not al_null(xac_strict_types_conflict_err(opts0))) of
                                                                true -> xac_strict_types_conflict_err(opts0);
                                                                false -> case (not al_null(xac_acr_conflict_err(opts0))) of
                                                                    true -> xac_acr_conflict_err(opts0);
                                                                    false -> case (not al_null(xac_debug_info_mode_err(opts0))) of
                                                                        true -> xac_debug_info_mode_err(opts0);
                                                                        false -> case (not al_null(xac_o0_mode_err(opts0))) of
                                                                            true -> xac_o0_mode_err(opts0);
                                                                            false -> case (not al_null(xac_daemon_flags_conflict_err(opts0))) of
                                                                                true -> xac_daemon_flags_conflict_err(opts0);
                                                                                false -> case (not al_null(xac_no_typecheck_conflict_err(opts0))) of
                                                                                    true -> xac_no_typecheck_conflict_err(opts0);
                                                                                    false -> case (not al_null(xac_fmt_only_opt_err(opts0))) of
                                                                                        true -> al_cons("cli", xac_fmt_only_opt_err(opts0));
                                                                                        false -> case (not al_null(xac_mode_only_opt_err(opts0))) of
                                                                                            true -> al_cons("cli", xac_mode_only_opt_err(opts0));
                                                                                            false -> case al_truthy(maps:get("fmt", opts0, nil)) of
                                                                                                true -> Ce_1 = xac_fmt_conflict_err(opts0),
                                                                                                case (Ce_1 =:= nil orelse Ce_1 =:= []) of
                                                                                                    true -> nil;
                                                                                                    false -> al_cons("fmt", Ce_1)
                                                                                                end;
                                                                                                false -> case al_truthy(maps:get("expand-macros", opts0, nil)) of
                                                                                                    true -> Ce_2 = xac_expand_macros_conflict_err(opts0),
                                                                                                    case (Ce_2 =:= nil orelse Ce_2 =:= []) of
                                                                                                        true -> nil;
                                                                                                        false -> al_cons("expand-macros", Ce_2)
                                                                                                    end;
                                                                                                    false -> case (al_truthy(maps:get("emit-air", opts0, nil)) orelse
                                                                                                        al_truthy(maps:get("emit-air-l", opts0, nil))) of
                                                                                                        true -> Ce_3 = xac_emit_air_conflict_err(opts0),
                                                                                                        case (Ce_3 =:= nil orelse Ce_3 =:= []) of
                                                                                                            true -> nil;
                                                                                                            false ->
                                                                                                                al_cons(case al_truthy(maps:get("emit-air-l", opts0, nil)) of
                true -> "emit-air-l";
                false -> "emit-air"
            end, Ce_3)
                                                                                                        end;
                                                                                                        false -> case (not al_null(xac_mt_conflict_err(opts0))) of
                                                                                                            true -> xac_mt_conflict_err(opts0);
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
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end,
                case (not (PreErr =:= nil orelse PreErr =:= [])) of
                    true -> xac_err_opts(opts0, al_car(PreErr), al_cdr(PreErr), 1, T0);
                    false ->
                        Opts1 = xac_apply_lse_env(opts0),
                        Mres = xac_mat_keys(
                            case al_truthy(maps:get("fmt-in-place", Opts1, nil)) of
                                true -> ["file-arg", "aln-file-arg", "jit-aln"];
                                false -> ["file", "file-arg", "aln-file-arg", "jit-aln"]
                            end,
                            Opts1,
                            nil
                        ),
                        case al_null(al_car(Mres)) of
                            true ->
                                Rc = xac_err_opts(Opts1, "cli", al_car(al_cdr(Mres)), 1, T0),
                                xac_rm_temp_dir(al_cdr(al_cdr(Mres))),
                                Rc;
                            false ->
                                Mp = al_cdr(Mres),
                                Rc_1 = xac_dispatch_st(al_at(Mp, 0), SelfDir, T0, al_at(Mp, 2)),
                                xac_rm_temp_dir(al_at(Mp, 1)),
                                Rc_1
                        end
                end
            end)
        end
    end.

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

