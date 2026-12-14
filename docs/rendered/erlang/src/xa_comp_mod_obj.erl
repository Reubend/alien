% [Alien pure view (erlang) | 213 fns, 0 structs | 24 effectful]
-module(alien_mod).
-export([xa_obj_parse_ver_parts/5, xa_obj_parse_ver/1, xa_obj_export_fn_names/2, xa_obj_export_c_syms/2, xa_obj_cb_fn_names/2, xa_air_prep_cmod_mt/7, xa_air_prep_cmod_mt_stash/8, xa_obj_rt_extra_roots/3, xa_obj_rt_extra_roots_opts/4, xa_obj_rt_roots_for/4, xa_obj_allowed_exts/1, xa_obj_allowed_exts_td/2, xa_obj_str_set_loop/2, xa_obj_extern_c_syms/2, xa_obj_check_exts/2, xa_obj_check_extern_collisions/2, xa_obj_x64_check_dup_labels/3, xa_obj_a64_check_dup_labels/3, xa_obj_pair_key_set/2, xa_obj_a64_label_set/2, xa_obj_init_rt_roots_for/2, xa_obj_init_rt_roots/1, xa_obj_resolve_fn_lbl/2, xa_obj_pick_entry_lbl/1, xa_obj_x64_compile_fns_td/7, xa_obj_x64_compile_fns_td_ir/8, xa_obj_x64_compile_rt_td/6, xa_obj_x64_compile_fns/5, xa_obj_flatten_irs_rev/2, xa_obj_x64_emit_tramps_td/5, xa_obj_x64_emit_tramps/4, xa_obj_x64_pro_r15/2, xa_obj_x64_epi_r15/1, xa_obj_x64_init_program_ir_for/4, xa_obj_x64_init_program_ir_opts/3, xa_obj_x64_init_program_ir/2, xa_obj_x64_collect_defs/2, xa_obj_x64_collect_exts/4, xa_obj_a64_compile_fns/6, xa_obj_a64_compile_fns_nhr/8, xa_obj_a64_emit_tramps_indexed_loop/9, xa_obj_a64_emit_tramps_indexed/8, xa_obj_a64_emit_tramps_opts/6, xa_obj_a64_emit_tramps/5, xa_obj_a64_has_fn_p/2, xa_obj_a64_apple_pthread_swap/2, xa_obj_x64_android_pthread_swap/2, xa_obj_a64_darwin_main_roots/3, xa_obj_a64_strip_clone_loop/2, xa_obj_a64_rt_tramps_shaken/8, xa_obj_a64_rt_tramps_opts/5, xa_obj_a64_rt_tramps/2, xa_obj_norm_cb_params_loop/2, xa_obj_norm_cbs_for_x64_loop/2, xa_obj_sa_anchor_p/3, xa_obj_ir_insert_after/4, xa_obj_x64_standalone_cb_enter_ir/1, xa_obj_x64_sa_anchor_data/0, xa_obj_a64_sa_anchor_data/0, xa_obj_x64_sa_anchor_main/2, xa_obj_a64_sa_anchor_main/1, xa_obj_finish_x64/12, xa_obj_a64_jit_roots/2, xa_obj_a64_irs_label_set/2, xa_obj_a64_jit_syms/5, xa_obj_a64_build_ir/13, xa_obj_a64_build_bundle/7, xa_obj_finish_a64/14, xa_obj_last_slash_loop/3, xa_obj_path_basename/1, xa_obj_strip_trail_us/1, xa_obj_sanitize_modname_loop/4, xa_obj_path_comps_loop/4, xa_obj_drop_common/2, xa_obj_dotdot_loop/2, xa_obj_join_comps/2, xa_obj_abs_path_p/1, xa_obj_norm_dots_loop/2, xa_obj_abs_comps/2, xa_obj_modmap_hdr_ref/3, xa_obj_safe_cwd/0, xa_obj_modname_ok_p/1, xa_obj_modmap_name/2, xa_compile_air_obj_opts/15, xa_obj_prep_lmod/12, xa_obj_prep_lmod_fpc/13, xa_obj_wasm_no_simd_p/1, xa_obj_wasm_compact_p/1, xa_obj_add_fn_attr_mod/2, xa_obj_add_fn_attr_fns/3, xa_obj_no_loop_vec_mod/1, xa_obj_no_loop_vec_fns/2, xa_obj_wasm_nosimd_check_cli/0, xa_obj_finish_isa/9, xa_compile_air_obj_opts_stash/16, xa_compile_air_obj_opts_ir/17, xa_compile_air_obj_opts_ir_fpc/18, xa_compile_air_obj/13, xa_obj_cli_after_dd/1, xa_cli_verify_ir_p/0, xa_obj_split_lines_loop/5, xa_obj_read_forms_loop/2, xa_obj_cli_parse/2, xa_obj_cli_parse_get/2, xa_obj_cli_wasm_pages/2, xa_obj_cli_wasm_stack_kib/2, xa_obj_cli_wasm_opt/3, xa_obj_main_nursery_bytes/1, xa_obj_main_nursery_bytes_td/2, xa_compile_air_obj_cli/0, xa_tgt_with_tc_r15/1, xa_tgt_with_win64_leaf_tier2/1, xa_obj_cli_hosted_defaults/0, xa_compile_air_obj_cli_opts/1, xa_umac_std_def_names/2, xa_umac_scratch_roots/3, xa_umac_scratch_shake/3, xa_mpm_reject/1, xa_mpm_head/1, xa_mpm_split_body/3, xa_mpm_macro_names/2, xa_mpm_chk_export_syms/2, xa_mpm_chk_headers/2, xa_mpm_export_set/2, xa_mpm_put_syms/2, xa_mpm_def_names/2, xa_mpm_chk_exports_kept/3, xa_mpm_chk_no_decls/1, xa_mpm_body_prep/1, xa_mpm_body_post/2, xa_mpm_flat_prep/1, xa_mpm_flat_post/2, xa_mpm_sym_set_loop/2, xa_mpm_chk_wave_syms_loop/2, xa_mpm_run_waves/3, xa_mpm_flatten/1, xa_mpm_mg_span/1, xa_mpm_digits_end/3, xa_mpm_canon_loop/4, xa_mpm_tokens_eq/2, xa_mpm_alpha_eq/2, xa_mpm_unwrap/2, xa_mpm_chk_mod_shape/2, xa_mpm_chk_deps/1, xa_mpm_butlast/2, xa_mpm_last/1, xa_expand_module_private_macros_source/1]).

%% Parse a dotted major.minor[.patch] Apple version string into packed Mach-O LC_BUILD_VERSION u32 (0 if nil/empty).
xa_obj_parse_ver_parts(S, I, N, Cur, Parts) ->
    case (I >= N) of
        true -> lists:reverse(al_cons(Cur, Parts));
        false ->
            C = al_at(S, I),
            case (C =:= 46) of
                true -> xa_obj_parse_ver_parts(S, al_wrap((I + 1)), N, 0, al_cons(Cur, Parts));
                false ->
                    xa_obj_parse_ver_parts(
                        S,
                        al_wrap((I + 1)),
                        N,
                        al_wrap((al_wrap((Cur * 10)) + al_wrap((C - 48)))),
                        Parts
                    )
            end
    end.

%% Convert an optional version string ("14.0" / "17.2.1") or integer into Mach-O packed u32 version.
xa_obj_parse_ver(V) ->
    case (V =:= nil orelse V =:= []) of
        true -> 0;
        false -> case is_number(V) of
            true -> V;
            false -> case ((not is_list(V)) orelse (al_len(V) =:= 0)) of
                true -> 0;
                false -> Ps = xa_obj_parse_ver_parts(V, 0, al_len(V), 0, nil),
                Maj = case (is_list(Ps) andalso Ps =/= []) of
                    true -> al_car(Ps);
                    false -> 0
                end,
                Min = case ((is_list(Ps) andalso Ps =/= []) andalso al_pairp(al_cdr(Ps))) of
                    true -> al_car(al_cdr(Ps));
                    false -> 0
                end,
                Pat = case ((is_list(Ps) andalso Ps =/= []) andalso
                    al_pairp(al_cdr(Ps)) andalso
                    al_pairp(al_cdr(al_cdr(Ps)))) of
                    true -> al_car(al_cdr(al_cdr(Ps)));
                    false -> 0
                end,
                xa_macho_pack_ver(Maj, Min, Pat)
            end
        end
    end.

%% Extract lowercased alien-fn names from export-c declarations so tree-shaking retains all C-exported roots.
xa_obj_export_fn_names(Exps, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Afn = string:lowercase(al_str(xa_ffi_exp_alien_fn(al_car(Exps)))),
            xa_obj_export_fn_names(al_cdr(Exps), al_cons(Afn, Acc))
    end.

%% Extract C symbol names from export-c declarations for object-file global symbol table export.
xa_obj_export_c_syms(Exps, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_obj_export_c_syms(al_cdr(Exps), al_cons(xa_ffi_exp_c_sym(al_car(Exps)), Acc))
    end.

%% Extract lowercased Alien function names from static ffi-callback descriptors for tree-shaker rooting.
xa_obj_cb_fn_names(Cbs, Acc) ->
    case (Cbs =:= nil orelse Cbs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Afn = string:lowercase(al_str(al_nth(1, al_car(Cbs)))),
            xa_obj_cb_fn_names(al_cdr(Cbs), al_cons(Afn, Acc))
    end.

%% Prepare a cmod for multi-target --out-obj compilation with mt-opts attached and export-c, callback, and
%% standalone C-main entry (`xa-cli-main`/`main` outside --lib) roots preserved; `&rest` calls are normalized before the
%% `-O2` arity precheck and the `apply` proper-list guard prelude is kept, exactly as in `xa-air-prep-cmod-head`.
% !caps: (!jit !try)
xa_air_prep_cmod_mt(Forms, CapsStr, Shk, O2, Contracts, TcMode, MtOpts) ->
    xa_air_prep_cmod_mt_stash(Forms, CapsStr, Shk, O2, Contracts, TcMode, MtOpts, nil).

%% `xa-air-prep-cmod-mt` with `allow-stash` admitting the host actor stash ops (`__xa_recv_stash_take` /
%% `__xa_recv_stash_put`) like `xa-compile-air-m4b-elf-eval`, for the trusted `tools/xa_eval_ext.aln` evaluator object.
% !caps: (!jit !try)
xa_air_prep_cmod_mt_stash(Forms, CapsStr, Shk, O2, Contracts, TcMode, MtOpts, AllowStash) ->
    Cspec = xa_parse_caps_spec(CapsStr),
    Cflags0 = case (al_truthy(Contracts) orelse (not (Cspec =:= nil orelse Cspec =:= []))) of
        true -> [Contracts, Cspec, nil, nil];
        false -> nil
    end,
    StrictTc = (TcMode =:= strict),
    NoTc = ((not al_truthy(StrictTc)) andalso (not (TcMode =:= nil orelse TcMode =:= []))),
    Cflags1 = xa_cflags_with_tc(Cflags0, NoTc, StrictTc),
    Cflags = xa_cflags_with_mt(Cflags1, MtOpts),
    Upm = xa_expand_user_macros_pm(Forms, AllowStash, nil),
    Uforms = al_car(Upm),
    HasUserStd = (not al_null(xa_prep_user_std_defs(Uforms, nil))),
    Hmask = xa_air_needed_hook_mask(Uforms, true, HasUserStd),
    NeedsPlp = xa_air_rest_apply_plp_p(Uforms),
    NeedEmbed = case HasUserStd of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case NeedsPlp of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not ((Hmask band 96) =:= 0))
            end
    end,
    Pforms = xa_mod_localize_gen_privs(xa_prep_forms_opts(Uforms, NeedEmbed, AllowStash), al_cdr(Upm)),
    StdRoots0a = xa_air_std_roots(
        true,
        case al_truthy(Shk) of
            true -> 0;
            false -> Hmask
        end,
        nil
    ),
    StdRoots0 = case al_truthy(NeedsPlp) of
        true -> al_cons("xa-std-proper-list-p", StdRoots0a);
        false -> StdRoots0a
    end,
    Mod0a = xa_cmod_new(),
    Xcmo2 = [O2, nil, nil, Cflags],
    Mod0 = xa_cmod_upd(Mod0a, ':prof', nil, ':pure', true, ':o2', Xcmo2),
    Mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(Pforms, Mod0)),
    Ffi = xa_cmod_ffi(Mod1),
    Exps = case (is_list(Ffi) andalso Ffi =/= []) of
        true -> al_cdr(Ffi);
        false -> nil
    end,
    Cbs = xa_ffi_collect_callbacks(Mod1),
    ExpRoots = xa_obj_export_fn_names(Exps, nil),
    CbRoots = xa_obj_cb_fn_names(Cbs, nil),
    EntRoots = case ((is_list(MtOpts) andalso MtOpts =/= []) andalso al_null(al_nth(2, MtOpts))) of
        true -> ["xa-cli-main", "main"];
        false -> nil
    end,
    StdRoots = xa_append_fast(EntRoots, xa_append_fast(CbRoots, xa_append_fast(ExpRoots, StdRoots0))),
    Mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(Mod1, (Shk =:= nil orelse Shk =:= []))),
    Mod1s = xa_air_shake_mod(Mod1u, Shk, StdRoots, HasUserStd),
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
    Prety = case al_truthy(O2) of
        true -> xa_o2_precheck_types_with(Mod1c, Mres0);
        false -> nil
    end,
    xa_trace_cache_retcounts(al_car(xa_nte_stage(Mod1c, Mres0, O2, (not (Prety =:= nil orelse Prety =:= [])), nil))).

%% Build the extra runtime root list required by --out-obj (--lib lifecycle, FFI marshalers, PAL, and main init).
%% BigInt literals and quoted constants (xa_init_program decodes them with rt_cstr_to_num / rt_w2p_alloc_vec_nil)
%% add their roots in xa-obj-rt-roots-for. When `exact-ffi-p` is true (compact `--lib`), FFI marshalers are scanned
%% directly from `exp-ir`/`cb-ir`/`u-irs` instead of rooting all 18 marshalers unconditionally.
xa_obj_rt_extra_roots(LibP, HasFfiP, BcloFlbls) ->
    xa_obj_rt_extra_roots_opts(LibP, HasFfiP, nil, BcloFlbls).

%% Option-taking core of `xa-obj-rt-extra-roots`: when `exact-ffi-p` is true, omits dead GC/intern/arena/error roots
%% and the bulk 18-entry FFI marshaler list (the caller supplies exact `rt_*` symbols scanned from emitted IR).
xa_obj_rt_extra_roots_opts(LibP, HasFfiP, ExactFfiP, BcloFlbls) ->
    Base0 = case al_truthy(ExactFfiP) of
        true ->
            [
                "rt_err_arity",
                "rt_err_notfn",
                "rt_sb_stack_err",
                "rt_freeze_const_globals",
                "rt_pal_init_fsgsbase",
                "rt_pal_mmap_anon_raw",
                "rt_pal_munmap_raw",
                "rt_pal_stack_limit_raw",
                "rt_pal_futex_table_init",
                "rt_pal_futex_table_destroy",
                "rt_pal_exit"
            ];
        false ->
            [
                "rt_gc_run",
                "rt_alloc_slow",
                "rt_cons_slow",
                "rt_err_arity_clo",
                "rt_err_arity",
                "rt_err_notfn",
                "rt_err_not_vec",
                "rt_sb_stack_err",
                "rt_err_catch_depth",
                "rt_bad_ret",
                "rt_arena_unwind_to",
                "rt_arena_unwind_to_depth",
                "rt_freeze_const_globals",
                "rt_intern_buf",
                "rt_b_vec",
                "rt_rem_slot",
                "rt_pal_init_fsgsbase",
                "rt_pal_mmap_anon_raw",
                "rt_pal_munmap_raw",
                "rt_pal_stack_limit_raw",
                "rt_pal_futex_table_init",
                "rt_pal_futex_table_destroy",
                "rt_pal_exit"
            ]
    end,
    FfiRoots = case (al_truthy(HasFfiP) andalso (not al_truthy(ExactFfiP))) of
        true -> [
            "rt_ffi_i64_to_val",
            "rt_ffi_u64_to_val",
            "rt_ffi_val_to_i64",
            "rt_ffi_val_to_u64",
            "rt_ffi_val_to_i32",
            "rt_ffi_val_to_u32",
            "rt_ffi_box_f64",
            "rt_ffi_val_to_f64",
            "rt_ffi_val_to_f32",
            "rt_ffi_val_to_bool",
            "rt_ffi_bool_to_val",
            "rt_ffi_cstr_to_val",
            "rt_ffi_cbytes_to_val",
            "rt_ffi_cmutbytes_to_val",
            "rt_ffi_val_to_cstr_buf",
            "rt_ffi_cleanup_unwind",
            "rt_ffi_cleanup_pop_one",
            "rt_ffi_set_last_err",
            "rt_ffi_clear_last_err",
            "rt_ffi_set_last_err_val"
        ];
        false -> case al_truthy(HasFfiP) of
            true -> ["rt_ffi_cleanup_unwind"];
            false -> nil
        end
    end,
    ModeRoots = case al_truthy(LibP) of
        true ->
            [
                "rt_lib_init",
                "rt_lib_attach_tc",
                "rt_lib_thread_detach",
                "rt_lib_shutdown",
                "rt_lib_last_error",
                "rt_lib_init_globals_on_tc",
                "rt_lib_tc_destroy",
                "rt_ffi_cleanup_unwind",
                "rt_ffi_set_last_err_val"
            ];
        false -> ["rt_init_main_tc"]
    end,
    xa_append_fast(BcloFlbls, xa_append_fast(ModeRoots, xa_append_fast(FfiRoots, Base0))).

%% Extend the --out-obj runtime roots with the xa_init_program roots of xa-obj-init-rt-roots.
xa_obj_rt_roots_for(Cmod, LibP, HasFfiP, BcloFlbls) ->
    xa_append_fast(xa_obj_init_rt_roots(Cmod), xa_obj_rt_extra_roots(LibP, HasFfiP, BcloFlbls)).

%% Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs, `f64-p` (`t` on x86-64, `nil` on AArch64),
%% and `qs-p` (when static pair quotes unpack lazily in `.bss` instead of calling `rt_b_cons` at startup).
% local
xa_obj_rt_roots_for_opts_qs(Cmod, LibP, HasFfiP, ExactFfiP, F64P, QsP, IrRefs, BcloFlbls) ->
    xa_append_fast(
        xa_obj_init_rt_roots_qs(Cmod, F64P, QsP),
        xa_append_fast(IrRefs, xa_obj_rt_extra_roots_opts(LibP, HasFfiP, ExactFfiP, BcloFlbls))
    ).

%% Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs and `f64-p` (`t` on x86-64, `nil` on AArch64).
% local
xa_obj_rt_roots_for_opts(Cmod, LibP, HasFfiP, ExactFfiP, F64P, IrRefs, BcloFlbls) ->
    xa_obj_rt_roots_for_opts_qs(Cmod, LibP, HasFfiP, ExactFfiP, F64P, nil, IrRefs, BcloFlbls).

%% Build the set of legitimate external symbols of a relocatable object: every libc/libSystem symbol the runtime
%% imports (PAL call-ext targets) plus the user's extern-c C symbols.
xa_obj_allowed_exts(Exts) ->
    M0 = xa_obj_str_set_loop(xa_air_rt_pal_import_names(), #{}),
    xa_obj_str_set_loop(xa_obj_extern_c_syms(Exts, nil), M0).

%% Target-aware xa-obj-allowed-exts: Windows objects also import the Win32 PAL symbols (kernel32 and friends) and the
%% GetLastError/SetLastError pair the Win64 entry wrappers call to preserve the caller's last-error value.
xa_obj_allowed_exts_td(Exts, Td) ->
    M = xa_obj_allowed_exts(Exts),
    case ((not (Td =:= nil orelse Td =:= [])) andalso al_truthy(xa_air_rt_target_windows_p(Td))) of
        true -> xa_obj_str_set_loop(["GetLastError" | al_cons("SetLastError", xa_air_rt_pal_win_import_names())], M);
        false -> M
    end.

%% Insert every string of xs into map m as a key mapped to t.
xa_obj_str_set_loop(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xa_obj_str_set_loop(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Collect the C symbols of extern-c declarations.
xa_obj_extern_c_syms(Exts, Acc) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_obj_extern_c_syms(al_cdr(Exts), al_cons(xa_ffi_ext_c_sym(al_car(Exts)), Acc))
    end.

%% Fail closed at compile time when an undefined reference is not a runtime import or user extern-c symbol: a
%% missing internal rt_*/xa_* routine or label must never become an undefined import resolved by the host link.
xa_obj_check_exts(ExtSyms, Allowed) ->
    case (ExtSyms =:= nil orelse ExtSyms =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(ExtSyms), Allowed) of
            true -> xa_obj_check_exts(al_cdr(ExtSyms), Allowed);
            false -> error(("xa-compile-air-obj: unresolved internal symbol " ++ (al_str(al_car(ExtSyms)) ++ " (not a runtime libc import or extern-c symbol)")))
        end
    end.

%% Reject extern-c C symbols that name a label defined inside the object: the call would bind to the internal
%% routine with the C ABI instead of the foreign function.
xa_obj_check_extern_collisions(Exts, DefM) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> true;
        false -> case maps:is_key(xa_ffi_ext_c_sym(al_car(Exts)), DefM) of
            true -> error(("FFI error: extern-c symbol " ++ (xa_ffi_ext_c_sym(al_car(Exts)) ++ " collides with an internal symbol of the compiled object")));
            false -> xa_obj_check_extern_collisions(al_cdr(Exts), DefM)
        end
    end.

%% Fail closed when an exported global name (export-c or lifecycle/main symbol, the keys of watch) is defined twice
%% in a normalized x86-64 IR stream: an export colliding with an internal label would otherwise silently resolve to
%% whichever definition the assembler saw last. Returns the updated seen map.
xa_obj_x64_check_dup_labels(Insts, Watch, Seen) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Seen;
        false ->
            Ins = al_car(Insts),
            case ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= 0) andalso
                maps:is_key(al_nth(1, Ins), Watch)) of
                true ->
                    Lbl = al_nth(1, Ins),
                    case maps:is_key(Lbl, Seen) of
                        true -> error(("FFI error: exported symbol " ++ (al_str(Lbl) ++ " collides with an internal symbol")));
                        false -> xa_obj_x64_check_dup_labels(al_cdr(Insts), Watch, al_put(Seen, Lbl, true))
                    end;
                false -> xa_obj_x64_check_dup_labels(al_cdr(Insts), Watch, Seen)
            end
    end.

%% AArch64 twin of xa-obj-x64-check-dup-labels over `(lbl NAME)` code/data forms.
xa_obj_a64_check_dup_labels(Forms, Watch, Seen) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Seen;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= lbl) andalso
                maps:is_key(al_nth(1, F), Watch)) of
                true ->
                    Lbl = al_nth(1, F),
                    case maps:is_key(Lbl, Seen) of
                        true -> error(("FFI error: exported symbol " ++ (al_str(Lbl) ++ " collides with an internal symbol")));
                        false -> xa_obj_a64_check_dup_labels(al_cdr(Forms), Watch, al_put(Seen, Lbl, true))
                    end;
                false -> xa_obj_a64_check_dup_labels(al_cdr(Forms), Watch, Seen)
            end
    end.

%% Insert the car of every (label . offset) pair (relocated .bss buffers) into map m as a key mapped to t.
xa_obj_pair_key_set(Pairs, M) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> M;
        false -> xa_obj_pair_key_set(al_cdr(Pairs), al_put(M, al_car(al_car(Pairs)), true))
    end.

%% Index every `(lbl NAME)` of an AArch64 code/data form list into map m.
xa_obj_a64_label_set(Forms, M) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> M;
        false ->
            F = al_car(Forms),
            xa_obj_a64_label_set(
                al_cdr(Forms),
                case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= lbl)) of
                    true -> al_put(M, al_nth(1, F), true);
                    false -> M
                end
            )
    end.

%% Drop `"rt_b_cons"` from a quote root list: static-quote DAGs unpack cons cells in `.bss` via `xa_qs_fix` instead.
% local
xa_obj_drop_cons_root(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Rs) =:= "rt_b_cons") of
            true -> xa_obj_drop_cons_root(al_cdr(Rs), Acc);
            false -> xa_obj_drop_cons_root(al_cdr(Rs), al_cons(al_car(Rs), Acc))
        end
    end.

%% Partition `(qid . datum)` quotes into `(eager . static)` for lazy static-quote DAG root scanning.
% local
xa_obj_split_qs_quos(Quos, Eager, Static) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> al_cons(Eager, Static);
        false ->
            Ent = al_car(Quos),
            case al_truthy(xa_qs_static_p(al_cdr(Ent))) of
                true -> xa_obj_split_qs_quos(al_cdr(Quos), Eager, al_cons(Ent, Static));
                false -> xa_obj_split_qs_quos(al_cdr(Quos), al_cons(Ent, Eager), Static)
            end
    end.

%% Runtime roots `xa_init_program` needs beyond the user module when `qs-p` offloads static pair quotes to the `.bss`
%% DAG: eager quotes keep all roots while static quotes keep only atom initializers (f64, BigInt, symbol).
% local
xa_obj_init_rt_roots_qs(Cmod, F64P, QsP) ->
    case (not al_truthy(QsP)) of
        true -> xa_obj_init_rt_roots_for(Cmod, F64P);
        false ->
            R0 = case al_null(xa_cmod_xcmbigord(Cmod)) of
                true -> nil;
                false -> ["rt_cstr_to_num"]
            end,
            Sp = xa_obj_split_qs_quos(xa_cmod_xcmquos(Cmod), nil, nil),
            R1 = xa_air_rt_scan_quos_roots(al_car(Sp), F64P, R0),
            Sr = xa_obj_drop_cons_root(xa_air_rt_scan_quos_roots(al_cdr(Sp), F64P, nil), nil),
            xa_append_fast(Sr, R1)
    end.

%% Runtime roots `xa_init_program` needs beyond the user module: `rt_cstr_to_num` for BigInt literals plus only the
%% exact initializer helpers required by quoted constants (`xa-air-rt-scan-quos-roots`).
xa_obj_init_rt_roots_for(Cmod, F64P) ->
    R0 = case al_null(xa_cmod_xcmbigord(Cmod)) of
        true -> nil;
        false -> ["rt_cstr_to_num"]
    end,
    xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(Cmod), F64P, R0).

%% Default x86-64 wrapper for `xa-obj-init-rt-roots-for`.
xa_obj_init_rt_roots(Cmod) ->
    xa_obj_init_rt_roots_for(Cmod, true).

%% Resolve an export-c alien-fn symbol to its mangled AIR function label from fn-lbl-map.
xa_obj_resolve_fn_lbl(Fname, FnLblMap) ->
    K = string:lowercase(al_str(Fname)),
    Hit = xa_sb_get(K, FnLblMap),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> error(("xa-compile-air-obj: export-c function label not found: " ++ K));
        false -> al_car(al_cdr(Hit))
    end.

%% Pick standalone C main entry label ("xa-cli-main" or "main") from fn-lbl-map, or nil if none defined.
xa_obj_pick_entry_lbl(FnLblMap) ->
    H1 = xa_sb_get("xa-cli-main", FnLblMap),
    case (not (H1 =:= nil orelse H1 =:= [])) of
        true -> al_car(al_cdr(H1));
        false ->
            H2 = xa_sb_get("main", FnLblMap),
            case (not (H2 =:= nil orelse H2 =:= [])) of
                true -> al_car(al_cdr(H2));
                false -> nil
            end
    end.

%% Compile a list of AIR-L functions to x86-64 peepholed IR lists for target descriptor td, threading cmod; checked
%% builds re-check each peepholed function, since the post-emission check inside the backend precedes the peephole.
% local
xa_obj_x64_compile_fns_td_loop(Funcs, FnLblMap, DataMap, Cmod, RaTgt, Td, CheckP, Nogc, NhrCtx, Fpre, QsP, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(Cmod, lists:reverse(Acc));
        false ->
            Res = case al_truthy(Fpre) of
                true ->
                    xa_be_x64_compile_fn_legalized(
                        xa_be_x64_legalize_fpx(al_car(Funcs), Fpre, true),
                        FnLblMap,
                        DataMap,
                        Cmod,
                        nil,
                        CheckP,
                        RaTgt,
                        nil,
                        Td,
                        Nogc,
                        NhrCtx,
                        nil
                    );
                false ->
                    xa_be_x64_compile_fn_td_nhr(
                        al_car(Funcs),
                        FnLblMap,
                        DataMap,
                        Cmod,
                        nil,
                        CheckP,
                        RaTgt,
                        Td,
                        Nogc,
                        NhrCtx
                    )
            end,
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Pl = al_cdr(Res),
                    NewMod = al_nth(1, Pl),
                    Ir0 = xa_peephole_for_mod(al_nth(0, Pl), NewMod),
                    E = case al_truthy(CheckP) of
                        true -> xa_be_x64_final_ir_err(xa_air_fn_name(al_car(Funcs)), Ir0, al_nth(2, Pl));
                        false -> nil
                    end,
                    Qsl = case al_truthy(QsP) of
                        true -> xa_qs_new_lbls(xa_cmod_xcmquos(NewMod), xa_cmod_xcmquos(Cmod), NewMod, nil);
                        false -> nil
                    end,
                    Ir = case (Qsl =:= nil orelse Qsl =:= []) of
                        true -> Ir0;
                        false -> xa_qs_rewrite_ir(Ir0, Qsl, nil)
                    end,
                    case al_truthy(E) of
                        true -> error(E);
                        false ->
                            xa_obj_x64_compile_fns_td_loop(
                                al_cdr(Funcs),
                                FnLblMap,
                                DataMap,
                                xa_cmod_upd(NewMod, ':code', nil),
                                RaTgt,
                                Td,
                                CheckP,
                                Nogc,
                                NhrCtx,
                                Fpre,
                                QsP,
                                al_cons(Ir, Acc)
                            )
                    end
            end
    end.

%% Compile a list of AIR-L functions to x86-64 IR for td, threading module-wide nogc and no-heap-regs facts.
xa_obj_x64_compile_fns_td(Funcs, FnLblMap, DataMap, Cmod, RaTgt, Td, Acc) ->
    xa_obj_x64_compile_fns_td_ir(Funcs, FnLblMap, DataMap, Cmod, RaTgt, Td, nil, Acc).

%% Compile x86-64 user functions with optional backend IR checks.
xa_obj_x64_compile_fns_td_ir(Funcs, FnLblMap, DataMap, Cmod, RaTgt, Td, CheckP, Acc) ->
    QsP = case (not (Td =:= nil orelse Td =:= [])) of
        true ->
            case al_truthy(xa_tgt_coff_p(Td)) of
                true ->
                    (not al_truthy(xa_cmod_sandbox_p(Cmod)));
                false -> nil
            end;
        false -> nil
    end,
    xa_obj_x64_compile_fns_td_loop(
        Funcs,
        xa_be_x64_fpx_label_map(FnLblMap),
        DataMap,
        Cmod,
        RaTgt,
        Td,
        CheckP,
        xa_be_x64_compute_nogc_fns(Funcs),
        xa_be_x64_mk_nhr_ctx(Funcs, RaTgt),
        nil,
        QsP,
        Acc
    ).

%% Runtime object bodies inherit checked whole-runtime FP feature preconditions from the template shards.
xa_obj_x64_compile_rt_td(Funcs, FnLblMap, DataMap, Cmod, RaTgt, Td) ->
    xa_obj_x64_compile_fns_td_loop(
        Funcs,
        FnLblMap,
        DataMap,
        Cmod,
        RaTgt,
        Td,
        nil,
        xa_be_x64_compute_nogc_fns(Funcs),
        xa_be_x64_mk_nhr_ctx(Funcs, RaTgt),
        xa_be_x64_fpx_user_table(),
        nil,
        nil
    ).

%% Compile a list of AIR-L functions to x86-64 peepholed IR lists, threading cmod.
xa_obj_x64_compile_fns(Funcs, FnLblMap, DataMap, Cmod, Acc) ->
    xa_obj_x64_compile_fns_td(Funcs, FnLblMap, DataMap, Cmod, xa_air_ra_target_x64(), nil, Acc).

%% Flatten a list of IR instruction lists into one forward IR list tail-recursively.
xa_obj_flatten_irs_rev(Irs, Acc) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_obj_flatten_irs_rev(al_cdr(Irs), xa_rev_prepend(al_car(Irs), Acc))
    end.

%% Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map and target td.
xa_obj_x64_emit_tramps_td(Exps, LibPfx, Td, FnLblMap, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> xa_obj_flatten_irs_rev(lists:reverse(Acc), nil);
        false ->
            D = al_car(Exps),
            Flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(D), FnLblMap),
            Tir = xa_be_x64_emit_export_c_tramp_lbl_td(D, LibPfx, Flbl, Td),
            xa_obj_x64_emit_tramps_td(al_cdr(Exps), LibPfx, Td, FnLblMap, al_cons(Tir, Acc))
    end.

%% Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map.
xa_obj_x64_emit_tramps(Exps, LibPfx, FnLblMap, Acc) ->
    xa_obj_x64_emit_tramps_td(Exps, LibPfx, nil, FnLblMap, Acc).

%% Emit a GC-scannable 2-root prologue for tc-r15 mode (pushing tagged nil in slot -32 to preserve -40-slot*8 offsets).
%% A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
xa_obj_x64_pro_r15(Nslots, Acc) ->
    _N = xa_frame_slots_check(Nslots),
    Buf = xa_asm(Acc, push(5)),
    Buf_1 = xa_asm(Buf, mov_rr(5, 4)),
    Buf_2 = xa_asm(Buf_1, push_i(Nslots)),
    Buf_3 = xa_asm(Buf_2, push(3)),
    Buf_4 = xa_asm(Buf_3, push(14)),
    Buf_5 = xa_asm(Buf_4, push_i(7)),
    xa_rt_pro_slots((Nslots - 3), Buf_5).

%% Emit a 2-root epilogue for tc-r15 mode restoring r14/rbx/rsp/rbp without touching r15.
xa_obj_x64_epi_r15(Acc) ->
    xa_asm(Acc, mov_rm(14, 5, -24), mov_rm(3, 5, -16), mov_rr(4, 5), pop(5), ret()).

%% Emit x86-64 xa_init_program IR over explicit emission-ordered quotes `rquos` for relocatable object builds.
xa_obj_x64_init_program_ir_for(Qmod0, Rquos, TopFn, TcR15P) ->
    Initregs = case al_truthy(TcR15P) of
        true -> [3, 14];
        false -> [3, 14, 15]
    end,
    Ctx0 = make_xa_fnctx("", "", nil, nil, 0, 0, nil, nil, nil, nil, nil, Initregs, 0, nil),
    Rq = xa_init_quotes_loop(Rquos, Ctx0, Qmod0),
    Ctx2 = al_car(Rq),
    Qmod1 = al_cdr(Rq),
    Quocode = lists:reverse(xa_cmod_xcmcode(Qmod1)),
    Smod2 = xa_cmod_upd(Qmod1, ':code', nil),
    Objpfx = xa_cmod_xcmobjpfx(Smod2),
    Nslots0 = (3 + xa_fnctx_xfcmaxslot(Ctx2)),
    Nslots = case ((Nslots0 band 1) =:= 0) of
        true -> al_wrap((Nslots0 + 1));
        false -> Nslots0
    end,
    Buf = xa_asm(nil, label("xa_init_program")),
    Buf_1 = case al_truthy(TcR15P) of
        true -> xa_obj_x64_pro_r15(Nslots, Buf);
        false -> xa_rt_pro_with(Nslots, 0, Buf)
    end,
    Buf_2 = xa_init_syms_buf(lists:reverse(xa_cmod_xcmsymord(Smod2)), Objpfx, Buf_1),
    Buf_3 = xa_init_bigs_buf(lists:reverse(xa_cmod_xcmbigord(Smod2)), Objpfx, Buf_2),
    Buf_4 = xa_rev_prepend(Quocode, Buf_3),
    Buf_5 = xa_asm(Buf_4, call("rt_freeze_const_globals")),
    Topcode = case al_null(xa_cmod_xcmtops(Smod2)) of
        true -> nil;
        false -> xa_asm(nil, call(("xfn_" ++ TopFn)))
    end,
    Tpr = xa_emit_init_topcode(Topcode, true, Smod2, Buf_5),
    Smod2b = al_cdr(Tpr),
    Buf_6 = case al_truthy(TcR15P) of
        true -> xa_obj_x64_epi_r15(al_car(Tpr));
        false -> xa_rt_epi_onto(al_car(Tpr))
    end,
    Opt = xa_peephole_for_mod(lists:reverse(Buf_6), Smod2b),
    al_cons(xa_cmod_upd(Smod2b, ':code', nil), Opt).

%% Emit x86-64 xa_init_program IR list for relocatable object builds with optional tc-r15 2-root mode.
xa_obj_x64_init_program_ir_opts(Cmod, TopFn, TcR15P) ->
    Qmod0 = xa_cmod_upd(Cmod, ':code', nil, ':cold', nil),
    xa_obj_x64_init_program_ir_for(Qmod0, lists:reverse(xa_cmod_xcmquos(Qmod0)), TopFn, TcR15P).

%% Emit x86-64 xa_init_program IR list for relocatable object builds, returning (cmod . ir-list).
xa_obj_x64_init_program_ir(Cmod, TopFn) ->
    xa_obj_x64_init_program_ir_opts(Cmod, TopFn, nil).

%% Index all defined labels in normalized x86-64 IR into a map.
xa_obj_x64_collect_defs(Insts, M) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> M;
        false ->
            Ins = al_car(Insts),
            case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 0)) of
                true -> xa_obj_x64_collect_defs(al_cdr(Insts), al_put(M, al_nth(1, Ins), true));
                false -> xa_obj_x64_collect_defs(al_cdr(Insts), M)
            end
    end.

%% Scan normalized x86-64 code IR for external undefined symbol references not in def-m.
xa_obj_x64_collect_exts(Insts, DefM, Seen, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            Lbl = case ((Op =:= 7) orelse (Op =:= 9)) of
                true -> al_nth(1, Ins);
                false -> case ((Op =:= 15) orelse (Op =:= 16)) of
                    true -> al_nth(2, Ins);
                    false -> case (Op =:= 17) of
                        true -> al_nth(1, Ins);
                        false -> nil
                    end
                end
            end,
            case (is_list(Lbl) andalso
                al_null(maps:get(Lbl, DefM, nil)) andalso
                al_null(maps:get(Lbl, Seen, nil))) of
                true -> xa_obj_x64_collect_exts(al_cdr(Insts), DefM, al_put(Seen, Lbl, true), al_cons(Lbl, Acc));
                false -> xa_obj_x64_collect_exts(al_cdr(Insts), DefM, Seen, Acc)
            end
    end.

%% Compile a list of AIR-L functions to AArch64 IR lists for tgt-desc, threading cmod.
xa_obj_a64_compile_fns(Funcs, FnLblMap, DataMap, Cmod, RaTgt, Acc) ->
    xa_obj_a64_compile_fns_nhr(Funcs, FnLblMap, DataMap, Cmod, RaTgt, nil, nil, Acc).

%% `xa-obj-a64-compile-fns` with AArch64 no-heap-regs facts `nhr` (a module map from `xa-be-a64-user-nhr-fns`, or nil).
xa_obj_a64_compile_fns_nhr(Funcs, FnLblMap, DataMap, Cmod, RaTgt, Nhr, CheckP, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(Cmod, lists:reverse(Acc));
        false ->
            Res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
                al_car(Funcs),
                FnLblMap,
                DataMap,
                Cmod,
                nil,
                CheckP,
                RaTgt,
                nil,
                Nhr
            ),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Pl = al_cdr(Res),
                    Ir = al_nth(0, Pl),
                    Ncmod = xa_be_a64_cmod_reset_code(al_nth(1, Pl)),
                    xa_obj_a64_compile_fns_nhr(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        Ncmod,
                        RaTgt,
                        Nhr,
                        CheckP,
                        al_cons(Ir, Acc)
                    )
            end
    end.

%% Emit AArch64 export-c trampolines with shared TC save/restore helpers, optionally adding a verified leaf entry.
xa_obj_a64_emit_tramps_indexed_loop(Exps, LibPfx, TgtDesc, FnLblMap, LibP, Idx, LseP, OutP, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true ->
            Base = xa_obj_flatten_irs_rev(lists:reverse(Acc), nil),
            case al_truthy(OutP) of
                true -> xa_append_fast(Base, xa_be_a64_tramp_shared_helpers());
                false -> Base
            end;
        false ->
            D = al_car(Exps),
            Flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(D), FnLblMap),
            Tir = xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(D, LibPfx, TgtDesc, Flbl, LibP, LseP, OutP),
            xa_obj_a64_emit_tramps_indexed_loop(
                al_cdr(Exps),
                LibPfx,
                TgtDesc,
                FnLblMap,
                LibP,
                Idx,
                LseP,
                OutP,
                al_cons(xa_be_a64_leaf_tramp_td(D, Flbl, Idx, Tir, TgtDesc), Acc)
            )
    end.

%% Emit AArch64 export-c trampolines, optionally replacing the entry with a verified leaf and outlining shared TC helpers.
xa_obj_a64_emit_tramps_indexed(Exps, LibPfx, TgtDesc, FnLblMap, LibP, Idx, LseP, Acc) ->
    xa_obj_a64_emit_tramps_indexed_loop(
        Exps,
        LibPfx,
        TgtDesc,
        FnLblMap,
        LibP,
        Idx,
        LseP,
        (is_list(Exps) andalso Exps =/= []),
        Acc
    ).

%% Preserve the general entry at call sites without matched AIR and MIR bodies.
xa_obj_a64_emit_tramps_opts(Exps, LibPfx, TgtDesc, FnLblMap, LibP, Acc) ->
    xa_obj_a64_emit_tramps_indexed(
        Exps,
        LibPfx,
        TgtDesc,
        FnLblMap,
        LibP,
        nil,
        ((not (TgtDesc =:= nil orelse TgtDesc =:= [])) andalso
            ((xa_tgt_os(TgtDesc) =:= "darwin") orelse (xa_tgt_os(TgtDesc) =:= "ios-sim"))),
        Acc
    ).

%% Emit AArch64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map.
xa_obj_a64_emit_tramps(Exps, LibPfx, TgtDesc, FnLblMap, Acc) ->
    xa_obj_a64_emit_tramps_opts(Exps, LibPfx, TgtDesc, FnLblMap, true, Acc).

%% Report whether an AIR function list defines the routine named nm (used to detect the Apple pthread trampoline
%% placeholder that the runtime shaker kept because rt_pal_thread_spawn_tc is reachable).
xa_obj_a64_has_fn_p(Fns, Nm) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case (xa_air_fn_name(al_car(Fns)) =:= Nm) of
            true -> true;
            false -> xa_obj_a64_has_fn_p(al_cdr(Fns), Nm)
        end
    end.

%% Apple and Android objects (pthread-p): replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
%% machine-level trampoline (x28/x27/x26 setup, terminated frame chain, [tc+192] release store, zero TPIDR_EL0 writes).
%% Returns (rt-fns . extra-tramp-ir); objects that never start a thread keep their runtime list and get no extra IR.
xa_obj_a64_apple_pthread_swap(PthreadP, Fns) ->
    case (al_truthy(PthreadP) andalso al_truthy(xa_obj_a64_has_fn_p(Fns, "rt_pal_pthread_trampoline"))) of
        true -> al_cons(xa_air_rt_pal_drop_fallback_tramp(Fns, nil), xa_air_rt_pal_a64_pthread_tramp_ir());
        false -> [Fns]
    end.

%% x86-64 Android (tc-r15) objects: replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
%% machine-level tc-r15 trampoline (r15/r12/r13 setup, terminated frame, [tc+192] store, zero %gs/arch_prctl).
%% Returns (rt-fns . extra-tramp-ir); other x86-64 objects keep their runtime list unchanged and get no extra IR.
xa_obj_x64_android_pthread_swap(AndroidP, Fns) ->
    case (al_truthy(AndroidP) andalso al_truthy(xa_obj_a64_has_fn_p(Fns, "rt_pal_pthread_trampoline"))) of
        true -> al_cons(xa_air_rt_pal_drop_fallback_tramp(Fns, nil), xa_air_rt_pal_x64_pthread_tramp_ir());
        false -> [Fns]
    end.

%% Add the runtime routines the Darwin C main (xa-be-a64-emit-darwin-main) calls beyond the stock --out-obj roots
%% (rt_sigaction_ign_pipe) to roots for Apple executables; libraries and non-Apple objects keep roots unchanged.
xa_obj_a64_darwin_main_roots(AppleP, LibP, Roots) ->
    case (al_truthy(AppleP) andalso (not al_truthy(LibP))) of
        true -> al_cons("rt_sigaction_ign_pipe", Roots);
        false -> Roots
    end.

%% Strip Linux-only rt_clone_thread (containing svc 0 and msr-tpidr) from xa-be-a64-tramp-core-ir on Apple targets.
xa_obj_a64_strip_clone_loop(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ir) =:= [lbl, "rt_clone_thread"]) of
            true -> lists:reverse([[ret] | [[movn, 0, 0, 0] | al_cons([lbl, "rt_clone_thread"], Acc)]]);
            false -> xa_obj_a64_strip_clone_loop(al_cdr(Ir), al_cons(al_car(Ir), Acc))
        end
    end.

%% Return shaken AArch64 object trampolines omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, and sandbox paths.
xa_obj_a64_rt_tramps_shaken(StripCloneP, FfiP, UsesJitP, GcRtP, RefM, ShaniP, Crc32cP, CpuDetP) ->
    GcP = case UsesJitP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case GcRtP of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_sb_has_p("rt_gc_entry", RefM)
            end
    end,
    TguardP = case UsesJitP of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            case xa_sb_has_p("rt_tail_guard", RefM) of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    xa_sb_has_p("rt_tail_guard_chk", RefM)
            end
    end,
    CvecP = case UsesJitP of
        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
        _ ->
            xa_sb_has_p("rt_call_clo_vec", RefM)
    end,
    CloneP = case UsesJitP of
        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
        _ ->
            xa_sb_has_p("rt_clone_thread", RefM)
    end,
    TryP = case UsesJitP of
        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
        _ ->
            case xa_sb_has_p("rt_b_xa_try", RefM) of
                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                _ ->
                    xa_sb_has_p("rt_try_catch", RefM)
            end
    end,
    CatchP = case xa_sb_has_p("rt_catch_barrier", RefM) of
        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
        _ ->
            case xa_sb_has_p("rt_unwind_return", RefM) of
                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                _ ->
                    xa_sb_has_p("rt_bad_ret", RefM)
            end
    end,
    SbljP = case UsesJitP of
        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
        _ ->
            case TryP of
                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                _ ->
                    case FfiP of
                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                        _ ->
                            case xa_sb_has_p("rt_sb_longjmp", RefM) of
                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                _ ->
                                    xa_sb_has_p("rt_jit_invoke_tramp", RefM)
                            end
                    end
            end
    end,
    xa_append_fast(
        xa_be_a64_tramp_core_ir_shaken(GcP, TguardP, CvecP, CloneP, StripCloneP),
        xa_append_fast(
            case al_truthy(TryP) of
                true -> xa_be_a64_tramp_try_ir_opts(FfiP);
                false -> case al_truthy(CatchP) of
                    true -> xa_be_a64_tramp_catch_only_ir();
                    false -> nil
                end
            end,
            case al_truthy(UsesJitP) of
                true -> xa_be_a64_tramp_sb_ir_opts_cpu(ShaniP, Crc32cP, CpuDetP);
                false -> xa_be_a64_tramp_sb_raw_ir(SbljP, ShaniP, Crc32cP, CpuDetP)
            end
        )
    ).

%% Return AArch64 runtime trampolines without Linux `_start`, omitting unused SHA-256, CRC32C, and CPU-detect leaves.
xa_obj_a64_rt_tramps_opts(StripCloneP, FfiP, ShaniP, Crc32cP, CpuDetP) ->
    Core = case al_truthy(StripCloneP) of
        true -> xa_obj_a64_strip_clone_loop(xa_be_a64_tramp_core_ir(), nil);
        false -> xa_be_a64_tramp_core_ir()
    end,
    xa_append_fast(
        Core,
        xa_append_fast(
            xa_be_a64_tramp_try_ir_opts(FfiP),
            xa_be_a64_tramp_sb_ir_opts_cpu(ShaniP, Crc32cP, CpuDetP)
        )
    ).

%% Return AArch64 runtime trampolines without Linux _start; strip-clone-p (Apple, Android) replaces rt_clone_thread with
%% a -1 stub (zero svc on Apple, no TPIDR_EL0 write on Android). ffi-p selects the try trampoline that also unwinds
%% c-str FFI buffers when a try catches a trap.
xa_obj_a64_rt_tramps(StripCloneP, FfiP) ->
    xa_obj_a64_rt_tramps_opts(StripCloneP, FfiP, true, true, true).

%% Convert frozen callback param descriptors `(name ty)` to dotted `(name . ty)` pairs for x86-64 trampolines.
xa_obj_norm_cb_params_loop(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Pair = case (not (is_list(P) andalso P =/= [])) of
                true -> al_cons("a", P);
                false -> case (al_pairp(al_cdr(P)) andalso al_null(al_cdr(al_cdr(P)))) of
                    true -> al_cons(al_car(P), al_car(al_cdr(P)));
                    false -> P
                end
            end,
            xa_obj_norm_cb_params_loop(al_cdr(Ps), al_cons(Pair, Acc))
    end.

%% Normalize frozen `xa-ffi-collect-callbacks` descriptors so `xa-be-x64-emit-callback-tramps` receives `(name . ty)` params.
xa_obj_norm_cbs_for_x64_loop(Cbs, Acc) ->
    case (Cbs =:= nil orelse Cbs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cb = al_car(Cbs),
            xa_obj_norm_cbs_for_x64_loop(
                al_cdr(Cbs),
                al_cons([al_nth(0, Cb), al_nth(1, Cb), xa_obj_norm_cb_params_loop(al_nth(2, Cb), nil), al_nth(3, Cb)], Acc)
            )
    end.

%% Return t when a standalone (non --lib) object defines export-c or ffi-callback entries needing the main-TC anchor.
xa_obj_sa_anchor_p(LibP, Exps, Cbs) ->
    ((not al_truthy(LibP)) andalso
        ((is_list(Exps) andalso Exps =/= []) orelse (is_list(Cbs) andalso Cbs =/= []))).

%% Return ir with the instruction list ins spliced right after the first instruction equal to pat (error if absent).
xa_obj_ir_insert_after(Ir, Pat, Ins, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> error("xa-obj-ir-insert-after: anchor instruction not found");
        false -> case (al_car(Ir) =:= Pat) of
            true -> xa_rev_prepend(al_cons(al_car(Ir), Acc), xa_append_fast(Ins, al_cdr(Ir)));
            false -> xa_obj_ir_insert_after(al_cdr(Ir), Pat, Ins, al_cons(al_car(Ir), Acc))
        end
    end.

%% Emit minimal standalone `rt_lib_enter` stub for x86-64 non-`--lib` objects that define export-c or callback entries.
%% Delegates tc-r15/Win64 and SysV stubs to `xa_be_x64.aln` helpers.
xa_obj_x64_standalone_cb_enter_ir(TcR15P) ->
    case al_truthy(TcR15P) of
        true -> xa_be_x64_standalone_cb_enter_tcr15_ir();
        false -> xa_be_x64_standalone_cb_enter_sysv_ir()
    end.

%% Zero-initialized 8-byte-aligned standalone main-TC anchor and live-thread list slots (x86-64 IR data forms).
xa_obj_x64_sa_anchor_data() ->
    [
        [50],
        [0, "rt_sa_main_tc"],
        [46, 0],
        [0, "rt_sa_main_sp_hi"],
        [46, 0],
        [0, "rt_sa_thr_lock"],
        [46, 0],
        [0, "rt_sa_thr_head"],
        [46, 0]
    ].

%% Zero-initialized 8-byte-aligned standalone main-TC anchor slots (AArch64 data forms).
xa_obj_a64_sa_anchor_data() ->
    [[align8], [lbl, "rt_sa_main_tc"], [u64, 0], [lbl, "rt_sa_main_sp_hi"], [u64, 0]].

%% Register the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and the C main frame rsp right after rt_init_main_tc.
xa_obj_x64_sa_anchor_main(MainIr, TcR15P) ->
    xa_obj_ir_insert_after(MainIr, [9, "rt_init_main_tc"], xa_be_x64_sa_anchor_ins(TcR15P), nil).

%% Register the main TC (x28) and the C main frame sp as the standalone anchor right after rt_init_main_tc (AArch64).
xa_obj_a64_sa_anchor_main(MainIr) ->
    xa_obj_ir_insert_after(
        MainIr,
        [bl, "rt_init_main_tc"],
        [
            ['adr-str-x', 28, 16, "rt_sa_main_tc"],
            ['add-i', 17, 31, 0],
            ['adr-str-x', 17, 16, "rt_sa_main_sp_hi"]
        ],
        nil
    ).

%% Collect distinct `rt_*` symbol references from an x86-64 IR list (call/jmp/jcc/rip-rel operands).
% local
xa_obj_x64_ir_rt_refs(Insts, Seen, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            Lbl = case ((Op =:= 7) orelse (Op =:= 9) orelse (Op =:= 17)) of
                true -> al_nth(1, Ins);
                false -> case ((Op =:= 5) orelse (Op =:= 15) orelse (Op =:= 16)) of
                    true -> al_nth(2, Ins);
                    false -> nil
                end
            end,
            case (is_list(Lbl) andalso
                al_truthy(string_eq_at(Lbl, 0, "rt_")) andalso
                al_null(maps:get(Lbl, Seen, nil))) of
                true -> xa_obj_x64_ir_rt_refs(al_cdr(Insts), al_put(Seen, Lbl, true), al_cons(Lbl, Acc));
                false -> xa_obj_x64_ir_rt_refs(al_cdr(Insts), Seen, Acc)
            end
    end.

%% Collect distinct `rt_*` symbol references across a list of x86-64 IR lists.
% local
xa_obj_x64_irs_rt_refs(Irs, Seen, Acc) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> Acc;
        false ->
            R = xa_obj_x64_ir_rt_refs(al_car(Irs), Seen, Acc),
            xa_obj_x64_irs_rt_refs(al_cdr(Irs), al_car(R), al_cdr(R))
    end.

%% Collect distinct `rt_*` symbol references from an AArch64 IR instruction list (inspecting every string operand).
% local
xa_obj_a64_form_rt_refs(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            A = al_car(Xs),
            case (is_list(A) andalso
                al_truthy(string_eq_at(A, 0, "rt_")) andalso
                al_null(maps:get(A, Seen, nil))) of
                true -> xa_obj_a64_form_rt_refs(al_cdr(Xs), al_put(Seen, A, true), al_cons(A, Acc));
                false -> xa_obj_a64_form_rt_refs(al_cdr(Xs), Seen, Acc)
            end
    end.

%% Scan one AArch64 IR list for `rt_*` symbol references, skipping `(lbl ...)` definitions.
% local
xa_obj_a64_ir_rt_refs(Forms, Seen, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (not (al_car(F) =:= lbl))) of
                true ->
                    R = xa_obj_a64_form_rt_refs(al_cdr(F), Seen, Acc),
                    xa_obj_a64_ir_rt_refs(al_cdr(Forms), al_car(R), al_cdr(R));
                false -> xa_obj_a64_ir_rt_refs(al_cdr(Forms), Seen, Acc)
            end
    end.

%% Collect distinct `rt_*` symbol references across a list of AArch64 IR lists.
% local
xa_obj_a64_irs_rt_refs(Irs, Seen, Acc) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> Acc;
        false ->
            R = xa_obj_a64_ir_rt_refs(al_car(Irs), Seen, Acc),
            xa_obj_a64_irs_rt_refs(al_cdr(Irs), al_car(R), al_cdr(R))
    end.

%% Collect external runtime references from user and runtime modules for conditional x86-64 leaf emission.
% local
xa_obj_x64_rt_refs(Lmod, RtMod) ->
    xa_air_rt_shake_scan_mod_fns(
        xa_air_mod_funcs(RtMod),
        xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(Lmod), nil)
    ).

%% Accumulate `(all-val-p . ffi-flt-p)` flags from one FFI type descriptor `ty`.
% local
xa_obj_ffi_ty_step(Ty, St) ->
    S = case is_list(Ty) of
        true -> Ty;
        false -> al_str(Ty)
    end,
    case ((S =:= "val") orelse (S =:= "any")) of
        true -> al_cons(true, true);
        false -> case ((S =:= "f64") orelse (S =:= "f32")) of
            true -> al_cons(al_car(St), true);
            false -> St
        end
    end.

%% Scan an FFI param list `((name . ty) ...)` or `((name ty) ...)` for raw `val` or float types.
% local
xa_obj_ffi_params_flags(Ps, St) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> St;
        false ->
            P = al_car(Ps),
            Ty = case (not (is_list(P) andalso P =/= [])) of
                true -> P;
                false -> case (al_pairp(al_cdr(P)) andalso al_null(al_cdr(al_cdr(P)))) of
                    true -> al_car(al_cdr(P));
                    false -> al_cdr(P)
                end
            end,
            xa_obj_ffi_params_flags(al_cdr(Ps), xa_obj_ffi_ty_step(Ty, St))
    end.

%% Scan `export-c`, `extern-c`, and `ffi-callback` boundaries for raw `val` or float inputs entering Alien code.
% local
xa_obj_ffi_exps_flags(Exps, St) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> St;
        false -> xa_obj_ffi_exps_flags(al_cdr(Exps), xa_obj_ffi_params_flags(xa_ffi_exp_params(al_car(Exps)), St))
    end.

%% Scan `extern-c` return types for raw `val` or float values produced by foreign C functions.
% local
xa_obj_ffi_exts_flags(Exts, St) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> St;
        false -> xa_obj_ffi_exts_flags(al_cdr(Exts), xa_obj_ffi_ty_step(xa_ffi_ext_ret(al_car(Exts)), St))
    end.

%% Scan `ffi-callback` parameter lists for raw `val` or float values passed in by foreign C callers.
% local
xa_obj_ffi_cbs_flags(Cbs, St) ->
    case (Cbs =:= nil orelse Cbs =:= []) of
        true -> St;
        false -> xa_obj_ffi_cbs_flags(al_cdr(Cbs), xa_obj_ffi_params_flags(al_nth(2, al_car(Cbs)), St))
    end.

%% Return `(all-val-p . ffi-flt-p)` across all FFI entry boundaries (`exps`, `exts`, `cbs`).
% local
xa_obj_ffi_ty_flags(Exps, Exts, Cbs) ->
    xa_obj_ffi_cbs_flags(Cbs, xa_obj_ffi_exts_flags(Exts, xa_obj_ffi_exps_flags(Exps, [nil]))).

%% Insert every string operand of list `xs` into reference map `m`.
% local
xa_obj_add_str_ops(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            A = al_car(Xs),
            xa_obj_add_str_ops(
                al_cdr(Xs),
                case is_list(A) of
                    true -> xa_sb_put(A, true, M);
                    false -> M
                end
            )
    end.

%% Collect all string label references from normalized x86-64 IR `insts` (skipping label definitions and raw byte/data payloads).
% local
xa_obj_x64_collect_ref_lbls(Insts, M) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> M;
        false ->
            Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case ((Op =:= 0) orelse
                (Op =:= label) orelse
                (Op =:= 46) orelse
                (Op =:= 48) orelse
                (Op =:= 49) orelse
                (Op =:= 50) orelse
                (Op =:= 51)) of
                true -> xa_obj_x64_collect_ref_lbls(al_cdr(Insts), M);
                false -> case (is_list(Ins) andalso Ins =/= []) of
                    true -> xa_obj_x64_collect_ref_lbls(al_cdr(Insts), xa_obj_add_str_ops(al_cdr(Ins), M));
                    false -> xa_obj_x64_collect_ref_lbls(al_cdr(Insts), M)
                end
            end
    end.

%% Collect all string label references across a list of x86-64 IR lists.
% local
xa_obj_x64_irs_collect_ref_lbls(Irs, M) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> M;
        false -> xa_obj_x64_irs_collect_ref_lbls(al_cdr(Irs), xa_obj_x64_collect_ref_lbls(al_car(Irs), M))
    end.

%% Collect all string label references from AArch64 IR or data forms (skipping `lbl`/`bytes`/`u64`/`zeros`/`align*`).
% local
xa_obj_a64_collect_ref_lbls(Forms, M) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> M;
        false ->
            F = al_car(Forms),
            Op = case (is_list(F) andalso F =/= []) of
                true -> al_car(F);
                false -> nil
            end,
            case ((Op =:= lbl) orelse
                (Op =:= bytes) orelse
                (Op =:= u64) orelse
                (Op =:= zeros) orelse
                (Op =:= align8) orelse
                (Op =:= align16)) of
                true -> xa_obj_a64_collect_ref_lbls(al_cdr(Forms), M);
                false -> case (is_list(F) andalso F =/= []) of
                    true -> xa_obj_a64_collect_ref_lbls(al_cdr(Forms), xa_obj_add_str_ops(al_cdr(F), M));
                    false -> xa_obj_a64_collect_ref_lbls(al_cdr(Forms), M)
                end
            end
    end.

%% Collect all string label references across a list of AArch64 IR lists.
% local
xa_obj_a64_irs_collect_ref_lbls(Irs, M) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> M;
        false -> xa_obj_a64_irs_collect_ref_lbls(al_cdr(Irs), xa_obj_a64_collect_ref_lbls(al_car(Irs), M))
    end.

%% Shake normalized x86-64 PAL `.data` directives down to blocks whose label is referenced in `live-lbls`.
% local
xa_obj_x64_shake_pal_data(Xs, LiveLbls, Keep, PendAlign, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Xs),
            Op = case (is_list(It) andalso It =/= []) of
                true -> al_car(It);
                false -> -1
            end,
            case ((Op =:= 50) orelse (Op =:= 51)) of
                true -> xa_obj_x64_shake_pal_data(al_cdr(Xs), LiveLbls, Keep, It, Acc);
                false -> case ((Op =:= 0) orelse (Op =:= label)) of
                    true -> case al_truthy(xa_sb_has_p(al_nth(1, It), LiveLbls)) of
                        true ->
                            A1 = case (PendAlign =:= nil orelse PendAlign =:= []) of
                                true -> Acc;
                                false -> al_cons(PendAlign, Acc)
                            end,
                            xa_obj_x64_shake_pal_data(al_cdr(Xs), LiveLbls, true, nil, al_cons(It, A1));
                        false -> xa_obj_x64_shake_pal_data(al_cdr(Xs), LiveLbls, nil, nil, Acc)
                    end;
                    false -> case al_truthy(Keep) of
                        true -> xa_obj_x64_shake_pal_data(al_cdr(Xs), LiveLbls, true, PendAlign, al_cons(It, Acc));
                        false -> xa_obj_x64_shake_pal_data(al_cdr(Xs), LiveLbls, nil, PendAlign, Acc)
                    end
                end
            end
    end.

%% True when an AArch64 runtime `.data` label is pinned or referenced in `live-lbls`.
% local
xa_obj_a64_rt_data_keep_p(Nm, LiveLbls) ->
    case xa_sb_has_p(Nm, LiveLbls) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case string_eq_at(Nm, 0, "rt_clo_") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case string_eq_at(Nm, 0, "rt_jsym_") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            ((Nm =:= "rt_jit_symtab") orelse (Nm =:= "rt_jit_symtab_end"))
                    end
            end
    end.

%% Shake AArch64 runtime `.data` + PAL `.data` forms by `live-lbls`, preserving GC root and core scalar spans.
% local
xa_obj_a64_shake_rt_data_loop(Xs, LiveLbls, Pin, Keep, PendAlign, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Xs),
            Op = case (is_list(It) andalso It =/= []) of
                true -> al_car(It);
                false -> nil
            end,
            case ((Op =:= align8) orelse (Op =:= align16)) of
                true -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, Pin, Keep, It, Acc);
                false -> case (Op =:= lbl) of
                    true -> Nm = al_nth(1, It),
                    AccA = case (PendAlign =:= nil orelse PendAlign =:= []) of
                        true -> Acc;
                        false -> al_cons(PendAlign, Acc)
                    end,
                    case (Pin =:= roots) of
                        true -> case (Nm =:= "rt_static_roots_end") of
                            true -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, true, nil, al_cons(It, AccA));
                            false -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, roots, true, nil, al_cons(It, AccA))
                        end;
                        false -> case (Pin =:= semi) of
                            true -> case (Nm =:= "rt_semi_size") of
                                true -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, true, nil, al_cons(It, AccA));
                                false -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, semi, true, nil, al_cons(It, AccA))
                            end;
                            false -> case ((Nm =:= "a64_static_roots_start") orelse (Nm =:= "rt_static_roots_start")) of
                                true -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, roots, true, nil, al_cons(It, AccA));
                                false -> case (Nm =:= "rt_cli_argc") of
                                    true -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, semi, true, nil, al_cons(It, AccA));
                                    false -> case al_truthy(xa_obj_a64_rt_data_keep_p(Nm, LiveLbls)) of
                                        true -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, true, nil, al_cons(It, AccA));
                                        false -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, nil, nil, Acc)
                                    end
                                end
                            end
                        end
                    end;
                    false -> case al_truthy(Keep) of
                        true -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, Pin, true, PendAlign, al_cons(It, Acc));
                        false -> xa_obj_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, Pin, nil, PendAlign, Acc)
                    end
                end
            end
    end.

%% Emit 1-instruction x86-64 jump stubs only for referenced, deduplicated compact alternatives present in `rt-fns`.
% local
xa_obj_x64_compact_stubs_live(Alts, RtFns, RefM, Seen, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Edge = al_car(Alts),
            Orig = al_car(Edge),
            Alt = al_cdr(Edge),
            EmitP = case (not al_truthy(xa_sb_has_p(Orig, Seen))) of
                true ->
                    case al_truthy(xa_sb_has_p(Orig, RefM)) of
                        true ->
                            case al_truthy(xa_obj_a64_has_fn_p(RtFns, Alt)) of
                                true ->
                                    (not al_truthy(xa_obj_a64_has_fn_p(RtFns, Orig)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Next = case al_truthy(EmitP) of
                true -> xa_asm(Acc, label(Orig), jmp(Alt));
                false -> Acc
            end,
            Seen1 = case al_truthy(EmitP) of
                true -> xa_sb_put(Orig, true, Seen);
                false -> Seen
            end,
            xa_obj_x64_compact_stubs_live(al_cdr(Alts), RtFns, RefM, Seen1, Next)
    end.

%% Emit 1-instruction AArch64 branch stubs only for referenced, deduplicated compact alternatives present in `rt-fns`.
% local
xa_obj_a64_compact_stubs_live(Alts, RtFns, RefM, Seen, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Acc;
        false ->
            Edge = al_car(Alts),
            Orig = al_car(Edge),
            Alt = al_cdr(Edge),
            EmitP = case (not al_truthy(xa_sb_has_p(Orig, Seen))) of
                true ->
                    case al_truthy(xa_sb_has_p(Orig, RefM)) of
                        true ->
                            case al_truthy(xa_obj_a64_has_fn_p(RtFns, Alt)) of
                                true ->
                                    (not al_truthy(xa_obj_a64_has_fn_p(RtFns, Orig)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Next = case al_truthy(EmitP) of
                true -> [[lbl, Orig] | al_cons([b, Alt], Acc)];
                false -> Acc
            end,
            Seen1 = case al_truthy(EmitP) of
                true -> xa_sb_put(Orig, true, Seen);
                false -> Seen
            end,
            xa_obj_a64_compact_stubs_live(al_cdr(Alts), RtFns, RefM, Seen1, Next)
    end.

%% True when any `(impl ...)` arm in `arms` names `"static"` (differs between static ELF and Linux .o).
% local
xa_obj_x64_impl_static_arm_p(Arms) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Arms)) andalso
            is_atom(al_car(al_car(Arms))) andalso
            (string:lowercase(al_str(al_car(al_car(Arms)))) =:= "static")) of
            true -> true;
            false -> xa_obj_x64_impl_static_arm_p(al_cdr(Arms))
        end
    end.

%% True when raw routine S-expression stack `stk` contains any `(impl ... (static ...))` arm.
% local
xa_obj_x64_has_static_impl_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_obj_x64_has_static_impl_p(Rem);
                false -> case (is_atom(al_car(X)) andalso
                    (string:lowercase(al_str(al_car(X))) =:= "impl") andalso
                    al_truthy(xa_obj_x64_impl_static_arm_p(al_cdr(X)))) of
                    true -> true;
                    false -> xa_obj_x64_has_static_impl_p([al_car(X) | al_cons(al_cdr(X), Rem)])
                end
            end
    end.

%% Partition shaken raw routines into template-linkable start offsets (no `(static ...)` impl arm) and live forms.
% local
xa_obj_x64_split_tmpl_rforms(Rforms, Tmpl, Cmod, KeptM, TmplRev, LiveRev) ->
    case (Rforms =:= nil orelse Rforms =:= []) of
        true -> [KeptM, lists:reverse(TmplRev), lists:reverse(LiveRev)];
        false ->
            F = al_car(Rforms),
            Nm = xa_air_rt_routine_name(F),
            Km1 = xa_sb_put(Nm, true, KeptM),
            St = case al_truthy(xa_obj_x64_has_static_impl_p([F])) of
                true -> nil;
                false -> xa_air_m4b_tmpl_find(Tmpl, Nm, Cmod)
            end,
            case (not (St =:= nil orelse St =:= [])) of
                true -> xa_obj_x64_split_tmpl_rforms(al_cdr(Rforms), Tmpl, Cmod, Km1, al_cons(St, TmplRev), LiveRev);
                false -> xa_obj_x64_split_tmpl_rforms(al_cdr(Rforms), Tmpl, Cmod, Km1, TmplRev, al_cons(F, LiveRev))
            end
    end.

%% Collect all label strings referenced by deferred rel32 entries in a template code accumulator `cacc`.
% local
xa_obj_x64_cacc_ref_lbls(Cacc, M) ->
    case (Cacc =:= nil orelse Cacc =:= []) of
        true -> M;
        false ->
            El = al_car(Cacc),
            xa_obj_x64_cacc_ref_lbls(
                al_cdr(Cacc),
                case (is_list(El) andalso El =/= []) of
                    true -> al_put(M, al_car(El), true);
                    false -> M
                end
            )
    end.

%% Scan forward template code accumulator `cacc` for undefined external symbol references not in `def-m`.
% local
xa_obj_x64_cacc_collect_exts(Cacc, DefM, Seen, Acc) ->
    case (Cacc =:= nil orelse Cacc =:= []) of
        true -> lists:reverse(Acc);
        false ->
            El = al_car(Cacc),
            case ((is_list(El) andalso El =/= []) andalso
                is_list(al_car(El)) andalso
                al_null(maps:get(al_car(El), DefM, nil)) andalso
                al_null(maps:get(al_car(El), Seen, nil))) of
                true ->
                    xa_obj_x64_cacc_collect_exts(
                        al_cdr(Cacc),
                        DefM,
                        al_put(Seen, al_car(El), true),
                        al_cons(al_car(El), Acc)
                    );
                false -> xa_obj_x64_cacc_collect_exts(al_cdr(Cacc), DefM, Seen, Acc)
            end
    end.

%% Check template-defined labels `sdefs` (`(lbl . off)`) against exported symbol watch set `watch`.
% local
xa_obj_x64_sdefs_check_dup(Sdefs, Watch, Seen) ->
    case (Sdefs =:= nil orelse Sdefs =:= []) of
        true -> Seen;
        false ->
            Lbl = al_car(al_car(Sdefs)),
            case maps:is_key(Lbl, Watch) of
                true ->
                    case maps:is_key(Lbl, Seen) of
                        true -> error(("FFI error: exported symbol " ++ (al_str(Lbl) ++ " collides with an internal symbol")));
                        false -> xa_obj_x64_sdefs_check_dup(al_cdr(Sdefs), Watch, al_put(Seen, Lbl, true))
                    end;
                false -> xa_obj_x64_sdefs_check_dup(al_cdr(Sdefs), Watch, Seen)
            end
    end.

%% Insert all labels defined in template `sdefs` (`(lbl . off)`) into defined-label map `m`.
% local
xa_obj_x64_sdefs_add_defs(Sdefs, M) ->
    case (Sdefs =:= nil orelse Sdefs =:= []) of
        true -> M;
        false -> xa_obj_x64_sdefs_add_defs(al_cdr(Sdefs), al_put(M, al_car(al_car(Sdefs)), true))
    end.

%% Emit compact forwarding stubs using O(1) kept-name membership map `kept-m`.
% local
xa_obj_x64_compact_stubs_live_m(Alts, KeptM, RefM, Seen, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Edge = al_car(Alts),
            Orig = al_car(Edge),
            Alt = al_cdr(Edge),
            EmitP = case (not al_truthy(xa_sb_has_p(Orig, Seen))) of
                true ->
                    case al_truthy(xa_sb_has_p(Orig, RefM)) of
                        true ->
                            case al_truthy(xa_sb_has_p(Alt, KeptM)) of
                                true ->
                                    (not al_truthy(xa_sb_has_p(Orig, KeptM)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Next = case al_truthy(EmitP) of
                true -> [[7, Alt] | al_cons([0, Orig], Acc)];
                false -> Acc
            end,
            Seen1 = case al_truthy(EmitP) of
                true -> xa_sb_put(Orig, true, Seen);
                false -> Seen
            end,
            xa_obj_x64_compact_stubs_live_m(al_cdr(Alts), KeptM, RefM, Seen1, Next)
    end.

%% Shift forward-ordered template definitions `sdefs` by `base`, checking duplicates in `text-m`.
% local
xa_obj_x64_shift_sdefs(Sdefs, Base, TextM, OrdRev) ->
    case (Sdefs =:= nil orelse Sdefs =:= []) of
        true -> al_cons(TextM, lists:reverse(OrdRev));
        false ->
            P = al_car(Sdefs),
            Lbl = al_car(P),
            Off = al_wrap((Base + al_cdr(P))),
            case maps:is_key(Lbl, TextM) of
                true -> error(("xa-emit-x64-obj-bundle: duplicate label definition: " ++ al_str(Lbl)));
                false ->
                    xa_obj_x64_shift_sdefs(
                        al_cdr(Sdefs),
                        Base,
                        al_put(TextM, Lbl, Off),
                        al_cons(al_cons(Lbl, Off), OrdRev)
                    )
            end
    end.

%% Append forward-ordered template chunks `cacc` at `base`, patching intra-.text rel32s and recording cross-section relocs.
% local
xa_obj_x64_emit_tmpl_cacc(Cacc, Base, TextM, DataM, BssM, ExtM, BytesAcc, RelsRev) ->
    case (Cacc =:= nil orelse Cacc =:= []) of
        true -> al_cons(BytesAcc, lists:reverse(RelsRev));
        false ->
            El = al_car(Cacc),
            case (is_list(El) andalso El =/= []) of
                true ->
                    Lbl = al_car(El),
                    AbsNext = al_wrap((Base + al_cdr(El))),
                    PatchOff = al_wrap((AbsNext - 4)),
                    case maps:is_key(Lbl, TextM) of
                        true ->
                            xa_obj_x64_emit_tmpl_cacc(
                                al_cdr(Cacc),
                                Base,
                                TextM,
                                DataM,
                                BssM,
                                ExtM,
                                al_cons(xa_pk_u32(al_wrap((maps:get(Lbl, TextM, nil) - AbsNext))), BytesAcc),
                                RelsRev
                            );
                        false ->
                            Skind = xa_obj_x64_classify_lbl(Lbl, TextM, DataM, BssM, ExtM),
                            Rk = case (Skind =:= ext) of
                                true -> 'x64-plt32';
                                false -> 'x64-pc32'
                            end,
                            xa_obj_x64_emit_tmpl_cacc(
                                al_cdr(Cacc),
                                Base,
                                TextM,
                                DataM,
                                BssM,
                                ExtM,
                                al_cons(xa_pk_u32(0), BytesAcc),
                                al_cons([PatchOff, Rk, Skind, Lbl, 0, AbsNext], RelsRev)
                            )
                    end;
                false ->
                    xa_obj_x64_emit_tmpl_cacc(
                        al_cdr(Cacc),
                        Base,
                        TextM,
                        DataM,
                        BssM,
                        ExtM,
                        al_cons(El, BytesAcc),
                        RelsRev
                    )
            end
    end.

%% Assemble a Linux x86-64 ELF64 ObjBundle splicing preassembled runtime template chunks at the end of `.text`.
% local
xa_obj_x64_emit_bundle_with_tmpl(CodeInsts, DataInsts, BssSize, GlobalDefs, ExtSyms, Opts, RtPos, RtSdefs, RtCacc) ->
    Ncode = al_nth(2, xa_relax_code_chunk(xa_norm_insts(CodeInsts), 0, 0, nil)),
    Ndata = xa_norm_insts(DataInsts),
    Cp1 = xa_obj_x64_pass1(Ncode, 0, #{}, nil),
    TextSz0 = al_nth(0, Cp1),
    RtPad = xa_align32_pad(TextSz0),
    RtBase = al_wrap((TextSz0 + RtPad)),
    TextSz = al_wrap((RtBase + RtPos)),
    Shifted = xa_obj_x64_shift_sdefs(lists:reverse(RtSdefs), RtBase, al_nth(1, Cp1), nil),
    TextM = al_car(Shifted),
    TextOrd = xa_append_fast(al_nth(2, Cp1), al_cdr(Shifted)),
    Dp1 = xa_obj_x64_pass1(Ndata, 0, #{}, nil),
    DataSz = al_nth(0, Dp1),
    DataM = al_nth(1, Dp1),
    DataOrd = al_nth(2, Dp1),
    BssPairs0 = xa_obj_x64_opt_get(Opts, 'bss-labels', nil),
    BssPairs = case al_null(assoc("xa_bss_base", BssPairs0)) of
        true -> al_cons(al_cons("xa_bss_base", 0), BssPairs0);
        false -> BssPairs0
    end,
    BssR = xa_obj_x64_index_bss(BssPairs, #{}, nil),
    RtBssLabels = xa_obj_x64_opt_get(Opts, 'rt-bss-labels', nil),
    BssM = xa_rt_bss_bind_labels(RtBssLabels, 0, al_car(BssR)),
    BssSyms = xa_append_fast(al_cdr(BssR), xa_obj_x64_mk_sec_syms(RtBssLabels, bss, BssSize, obj, nil)),
    ExtM = xa_obj_x64_str_set(ExtSyms, #{}),
    TextSyms = xa_obj_x64_mk_sec_syms(TextOrd, text, TextSz, func, nil),
    DataSyms = xa_obj_x64_mk_sec_syms(DataOrd, data, DataSz, obj, nil),
    LocalDefs = (TextSyms ++ (DataSyms ++ BssSyms)),
    SymM = xa_obj_x64_sym_map(LocalDefs, #{}),
    GdefsResolved = xa_obj_x64_resolve_globals(GlobalDefs, SymM, nil),
    Cp2 = xa_obj_x64_pass2_code(Ncode, 0, TextM, DataM, BssM, ExtM, nil, nil),
    Tp2 = xa_obj_x64_emit_tmpl_cacc(
        lists:reverse(RtCacc),
        RtBase,
        TextM,
        DataM,
        BssM,
        ExtM,
        xa_push_nops(RtPad, al_car(Cp2)),
        nil
    ),
    TextBytes = xa_obj_chunks_str(al_car(Tp2)),
    _Tchk = case (al_len(TextBytes) =:= TextSz) of
        true -> true;
        false -> error(("xa-obj-x64-emit-bundle-with-tmpl: text size mismatch: " ++ (al_str(al_len(TextBytes)) ++ (" vs " ++ al_str(TextSz)))))
    end,
    Dp2 = xa_obj_x64_pass2_data(Ndata, 0, TextM, DataM, BssM, ExtM, nil, nil),
    DataBytes = xa_obj_chunks_str(al_car(Dp2)),
    _Dchk = case (al_len(DataBytes) =:= DataSz) of
        true -> true;
        false -> error(("xa-obj-x64-emit-bundle-with-tmpl: data size mismatch: " ++ (al_str(al_len(DataBytes)) ++ (" vs " ++ al_str(DataSz)))))
    end,
    Tmap = xa_obj_map_num_trelocs(xa_append_fast(al_cdr(Cp2), al_cdr(Tp2)), TextM, DataM, #{}, nil, nil),
    Dmap = xa_obj_map_num_drelocs(al_cdr(Dp2), TextM, DataM, al_nth(2, Tmap), al_nth(1, Tmap), nil),
    LocalDefsAll = xa_append_fast(LocalDefs, lists:reverse(al_nth(1, Dmap))),
    LibP = xa_obj_x64_opt_get(Opts, 'lib-p', nil),
    LibPfx = xa_obj_x64_opt_get(Opts, 'lib-pfx', ""),
    [
        "x86-64",
        "linux",
        "elf64",
        LibP,
        LibPfx,
        0,
        0,
        TextBytes,
        DataBytes,
        BssSize,
        al_nth(0, Tmap),
        al_nth(0, Dmap),
        LocalDefsAll,
        GdefsResolved,
        ExtSyms
    ].

%% Hybrid template + live runtime compiler for Linux x86-64 `.o` builds: links all non-`(static ...)` routines
%% directly from preassembled templates and lowers/compiles only the few target-divergent routines live.
% local
xa_obj_x64_compile_rt_hybrid(TgtDesc, URefs0, ExtraRoots, LinkMode, BcloRefs0, BcloTbl, Cmod0, Cmod2, RaTgt) ->
    Raw = xa_air_rt_shaken_raw_from_refs_opts(TgtDesc, URefs0, ExtraRoots, LinkMode, nil),
    RtModData = al_nth(0, Raw),
    KeptRforms = al_nth(1, Raw),
    Sigs = al_nth(2, Raw),
    RtLblMap = al_nth(3, Raw),
    Tmpl = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts()),
    Sp = xa_obj_x64_split_tmpl_rforms(KeptRforms, Tmpl, Cmod2, #{}, nil, nil),
    KeptM = al_nth(0, Sp),
    TmplStarts = al_nth(1, Sp),
    LiveRforms = al_nth(2, Sp),
    Tres = xa_comp_rt_tmpl_chunk_loop(TmplStarts, xa_cmod_xcmid(Cmod2), Cmod2, 0, nil, nil, true, nil, Tmpl),
    Cmod2b = al_nth(0, Tres),
    Tsst = al_nth(1, Tres),
    RtPos = al_nth(0, Tsst),
    RtCacc = al_nth(2, Tsst),
    RtSdefs = al_nth(2, Tres),
    RtBcloLists = al_nth(3, Tres),
    LiveFns = case (LiveRforms =:= nil orelse LiveRforms =:= []) of
        true -> nil;
        false -> xa_air_rt_lower_routines(LiveRforms, TgtDesc, Sigs)
    end,
    RtDm = case (LiveFns =:= nil orelse LiveFns =:= []) of
        true -> #{};
        false -> xa_air_build_data_map_loop(RtModData, #{})
    end,
    Rr = case (LiveFns =:= nil orelse LiveFns =:= []) of
        true -> [Cmod2b];
        false -> xa_obj_x64_compile_rt_td(LiveFns, RtLblMap, RtDm, Cmod2b, RaTgt, TgtDesc)
    end,
    LiveBclos = case (LiveFns =:= nil orelse LiveFns =:= []) of
        true -> nil;
        false -> xa_air_rt_collect_bclo_refs(xa_air_mk_mod("xa_rt_live", nil, LiveFns, nil), nil)
    end,
    TmplBclos = xa_air_rt_bclo_refs_from_fn_lists(RtBcloLists, RtModData, Cmod0, BcloTbl),
    BcloRefs1 = xa_air_m4b_merge_bclos(BcloRefs0, xa_air_m4b_merge_bclos(TmplBclos, LiveBclos)),
    [al_car(Rr), al_cdr(Rr), BcloRefs1, KeptM, RtPos, RtSdefs, RtCacc, LiveFns].

%% Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`.
% local
xa_obj_add_bclo_flbls(BcloRefs, BcloTbl, M) ->
    case (BcloRefs =:= nil orelse BcloRefs =:= []) of
        true -> M;
        false ->
            Ent = xa_sb_get_val(al_car(BcloRefs), BcloTbl),
            xa_obj_add_bclo_flbls(
                al_cdr(BcloRefs),
                BcloTbl,
                case (is_list(Ent) andalso Ent =/= []) of
                    true -> xa_sb_put(al_car(Ent), true, M);
                    false -> M
                end
            )
    end.

%% Build shaken x86-64 object trampolines (omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, sandbox, HW leaves).
% local
xa_obj_x64_tramps_shaken(TcR15P, AndroidP, Win64P, FfiP, UsesJitP, GcRtP, Bmi2P, RefM, PswapIr) ->
    GcP = case UsesJitP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case GcRtP of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_sb_has_p("rt_gc_entry", RefM)
            end
    end,
    TguardP = case UsesJitP of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            case xa_sb_has_p("rt_tail_guard", RefM) of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    xa_sb_has_p("rt_tail_guard_chk", RefM)
            end
    end,
    CvecP = case UsesJitP of
        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
        _ ->
            xa_sb_has_p("rt_call_clo_vec", RefM)
    end,
    TryP = case UsesJitP of
        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
        _ ->
            case xa_sb_has_p("rt_b_xa_try", RefM) of
                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                _ ->
                    xa_sb_has_p("rt_try_catch", RefM)
            end
    end,
    CatchP = case xa_sb_has_p("rt_catch_barrier", RefM) of
        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
        _ ->
            case xa_sb_has_p("rt_unwind_return", RefM) of
                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                _ ->
                    xa_sb_has_p("rt_bad_ret", RefM)
            end
    end,
    CloneP = case UsesJitP of
        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
        _ ->
            xa_sb_has_p("rt_clone_thread", RefM)
    end,
    SbljP = case UsesJitP of
        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
        _ ->
            case TryP of
                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                _ ->
                    case FfiP of
                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                        _ ->
                            case xa_sb_has_p("rt_sb_longjmp", RefM) of
                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                _ ->
                                    xa_sb_has_p("rt_jit_invoke_tramp", RefM)
                            end
                    end
            end
    end,
    WrP = case UsesJitP of
        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
        _ ->
            xa_sb_has_p("rt_x64_wr_slow", RefM)
    end,
    T0 = xa_air_m4b_tramp_clo_ir_shaken(nil, TcR15P, GcP, TguardP, CvecP, WrP),
    T1 = case al_truthy(TryP) of
        true -> xa_air_m4b_tramp_try_unwind_ir_td(T0, TcR15P, FfiP);
        false -> case al_truthy(CatchP) of
            true -> xa_air_m4b_tramp_catch_only_ir_td(T0, TcR15P);
            false -> T0
        end
    end,
    T2 = xa_air_m4b_tramp_par_sb_ir_shaken(T1, TcR15P, AndroidP, CloneP, SbljP, UsesJitP),
    T2b = case (al_truthy(UsesJitP) orelse al_truthy(xa_sb_has_p("rt_crc32c_hw", RefM))) of
        true -> xa_rt_crc32c_hw_onto(T2);
        false -> T2
    end,
    T2c0 = case (al_truthy(UsesJitP) orelse
        al_truthy(xa_sb_has_p("rt_x64_detect_avx2_fma", RefM)) orelse
        al_truthy(xa_sb_has_p("rt_x64_detect_avx512vl_dq", RefM))) of
        true -> xa_rt_x64_detect_avx2_onto(T2b);
        false -> T2b
    end,
    T2c = case (al_truthy(UsesJitP) orelse
        al_truthy(xa_sb_has_p("rt_x64_detect_sse41", RefM)) orelse
        al_truthy(xa_sb_has_p("rt_x64_detect_sha_ni", RefM))) of
        true -> xa_rt_x64_detect_sse41_onto(T2c0);
        false -> T2c0
    end,
    T3 = case (al_truthy(UsesJitP) orelse
        al_truthy(xa_sb_has_p("rt_sha256_blocks_shani", RefM)) orelse
        al_truthy(xa_sb_has_p("rt_sha1_blocks_shani", RefM))) of
        true -> xa_air_m4b_tramp_shani_only_ir(T2c);
        false -> T2c
    end,
    Tb0 = xa_append_fast(lists:reverse(T3), PswapIr),
    AeadP = case (not al_truthy(Win64P)) of
        true ->
            case UsesJitP of
                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                _ ->
                    case xa_sb_has_p("rt_aead_hw_probe", RefM) of
                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                        _ ->
                            case xa_sb_has_p("rt_sha512_hw_probe", RefM) of
                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                _ ->
                                    case xa_sb_has_p("rt_pqc_hw_probe", RefM) of
                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                        _ ->
                                            case xa_sb_has_p("rt_aead_aes128_ecb_hw", RefM) of
                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                _ ->
                                                    case xa_sb_has_p("rt_aead_aes_ecb_hw", RefM) of
                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                        _ ->
                                                            case xa_sb_has_p("rt_aead_aes128_cbcmac_hw", RefM) of
                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                _ ->
                                                                    case xa_sb_has_p("rt_aead_aes128_ctr_hw", RefM) of
                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                        _ ->
                                                                            case xa_sb_has_p("rt_aead_aes128_gcm_hw", RefM) of
                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                _ ->
                                                                                    case xa_sb_has_p("rt_aead_aes256_gcm_hw", RefM) of
                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                        _ ->
                                                                                            case xa_sb_has_p("rt_aead_chacha20_avx2", RefM) of
                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                _ ->
                                                                                                    case xa_sb_has_p("rt_aead_aes256_gcm_siv_hw", RefM) of
                                                                                                        AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                        _ ->
                                                                                                            xa_sb_has_p("rt_argon2_fill_block_avx2", RefM)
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
            end;
        false -> nil
    end,
    Tb1 = case al_truthy(AeadP) of
        true -> xa_append_fast(Tb0, xa_rt_aead_x64_ir());
        false -> Tb0
    end,
    Tb2 = case ((not al_truthy(Win64P)) andalso
        (al_truthy(UsesJitP) orelse al_truthy(xa_sb_has_p("rt_ecc_hw_probe", RefM)))) of
        true -> xa_append_fast(Tb1, xa_rt_ecc_x64_ir());
        false -> Tb1
    end,
    Tb3 = case ((not al_truthy(Win64P)) andalso
        (al_truthy(UsesJitP) orelse al_truthy(xa_sb_has_p("rt_modexp_hw_probe", RefM)))) of
        true -> xa_append_fast(Tb2, xa_rt_modexp_x64_ir());
        false -> Tb2
    end,
    case ((not al_truthy(Win64P)) andalso al_truthy(Bmi2P)) of
        true -> xa_append_fast(Tb3, xa_rt_ffi_bmi2_x64_ir());
        false -> Tb3
    end.

%% Emit ELF64 object bytes from `bundle`, enriching with DWARF 4 debug info (locals, params, statement lines,
%% inlined subroutines) when `td` carries a `-g` source description in slot 8.
% local
% !caps: (!fs-ro !try)
xa_obj_emit_elf_with_dbg(Bundle, Cmod, Td) ->
    Dbg = case ((is_list(Td) andalso Td =/= []) andalso (not al_truthy(xa_tgt_wasm_p(Td)))) of
        true -> al_nth(8, Td);
        false -> nil
    end,
    case (Dbg =:= nil orelse Dbg =:= []) of
        true -> xa_obj_elf_emit(Bundle);
        false ->
            Sp = xa_dwo_split_xdbg_bundle(Bundle),
            Obj = xa_obj_elf_emit(al_car(Sp)),
            Tt = xa_cmod_typtbl(Cmod),
            Extra = al_vec([
                al_cdr(Sp),
                xa_cmod_xcmdbg(Cmod),
                xa_cmod_xcmfuns(Cmod),
                case (is_list(Tt) andalso Tt =/= []) of
                    true -> al_car(Tt);
                    false -> nil
                end,
                xa_obj_b_leaf_unw(al_car(Sp))
            ]),
            xa_dwarf_obj_add_ext(Obj, Dbg, Extra)
    end.

%% True when any runtime symbol name in `refs` belongs to the `ext-bytes` subsystem.
% local
xa_obj_refs_use_eb_p(Refs) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> nil;
        false ->
            S = al_car(Refs),
            case (is_list(S) andalso
                (((al_len(S) >= 13) andalso (al_sub(S, 0, 13) =:= "rt_ext_bytes_")) orelse
                    ((al_len(S) >= 17) andalso (al_sub(S, 0, 17) =:= "rt_ffi_ext_bytes_")))) of
                true -> true;
                false -> xa_obj_refs_use_eb_p(al_cdr(Refs))
            end
    end.

%% True when `lmod` was compiled with `-Os` (`"opt-size"` stamped on its functions).
% local
xa_obj_lmod_opt_size_p(Lmod) ->
    Fns = xa_air_mod_funcs(Lmod),
    case (is_list(Fns) andalso Fns =/= []) of
        true ->
            xa_air_v_has_attr_p(xa_air_fn_attrs(al_car(Fns)), "opt-size");
        false -> nil
    end.

%% Return `--lib` lifecycle export names: all 18 (core + ext-bytes) when `eb-p`, else the 5 core lifecycle names.
% local
xa_obj_life_names_opt(LibPfx, EbP) ->
    case al_truthy(EbP) of
        true -> xa_ffi_lifecycle_names(LibPfx);
        false -> xa_ffi_lifecycle_names_core(LibPfx)
    end.

%% Finish a Linux x86-64 ELF64 `.o` using preassembled runtime templates for all non-divergent routines.
% local
% !caps: (!fs-ro !try)
xa_obj_finish_x64_tmpl(Cmod0, TopFn, LibP, LibPfx, Exps, Exts, TgtDesc, RaTgt, BcloTbl, BcloRefs0, HasFfi, Cmod2, UIrs, ExpIr, CbIr, SaP, CbEnterIr, EntryIr, ExtraRoots, URefs0, ObjAlts, LinkMode, KeptFns, KeptFlbls, EbP) ->
    _ChkChain = case (xa_air_rt_target_chain("x86-64") =:= al_cons("static", xa_air_rt_target_chain("x86-64-linux"))) of
        true -> nil;
        false -> error("xa-obj-finish-x64-tmpl: x86-64 impl chain diverged")
    end,
    Hyb = xa_obj_x64_compile_rt_hybrid(
        TgtDesc,
        URefs0,
        ExtraRoots,
        LinkMode,
        BcloRefs0,
        BcloTbl,
        Cmod0,
        Cmod2,
        RaTgt
    ),
    Cmod3 = al_nth(0, Hyb),
    RtIrs = al_nth(1, Hyb),
    BcloRefs1 = al_nth(2, Hyb),
    KeptM = al_nth(3, Hyb),
    RtPos = al_nth(4, Hyb),
    RtSdefs = al_nth(5, Hyb),
    RtCacc = al_nth(6, Hyb),
    Ipr = xa_obj_x64_init_program_ir_opts(Cmod3, TopFn, nil),
    Modf = al_car(Ipr),
    InitIr = al_cdr(Ipr),
    BcloRefs = xa_air_m4b_merge_bclos(BcloRefs1, xa_air_rt_collect_bclo_refs(nil, Modf)),
    TmplRefs = xa_obj_x64_cacc_ref_lbls(RtCacc, #{}),
    CodeRefs = begin
        _Th1 = xa_obj_x64_collect_ref_lbls(xa_filter_xcmdata_live(xa_cmod_xcmdata(Modf), KeptFlbls), TmplRefs),
        _Th2 = xa_obj_x64_collect_ref_lbls(EntryIr, _Th1),
        _Th3 = xa_obj_x64_collect_ref_lbls(CbEnterIr, _Th2),
        _Th4 = xa_obj_x64_collect_ref_lbls(ExpIr, _Th3),
        _Th5 = xa_obj_x64_collect_ref_lbls(CbIr, _Th4),
        _Th6 = xa_obj_x64_collect_ref_lbls(InitIr, _Th5),
        _Th7 = xa_obj_x64_irs_collect_ref_lbls(RtIrs, _Th6),
        _Th8 = xa_obj_x64_irs_collect_ref_lbls(UIrs, _Th7),
        xa_obj_add_bclo_flbls(BcloRefs, BcloTbl, _Th8)
    end,
    Udata0 = xa_build_user_data_shaken_fns(Modf, CodeRefs, KeptFns, KeptFlbls),
    Udata = case al_truthy(SaP) of
        true -> xa_append_fast(Udata0, xa_obj_x64_sa_anchor_data());
        false -> Udata0
    end,
    PreRefs = xa_obj_x64_collect_ref_lbls(Udata, CodeRefs),
    TrampBase = xa_obj_x64_tramps_shaken(
        nil,
        nil,
        nil,
        case LibP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> HasFfi end,
        nil,
        xa_sb_has_p("rt_gc_run", KeptM),
        xa_rt_ffi_bmi2_needed_p(KeptM),
        PreRefs,
        nil
    ),
    PthrIr = case (not al_truthy(xa_sb_has_p("rt_thr_pthread_start", PreRefs))) of
        true -> nil;
        false -> xa_be_x64_emit_pthread_start_tramp(SaP)
    end,
    StubRefs = xa_obj_x64_collect_ref_lbls(PthrIr, xa_obj_x64_collect_ref_lbls(TrampBase, PreRefs)),
    Cstubs = xa_obj_x64_compact_stubs_live_m(ObjAlts, KeptM, StubRefs, #{}, nil),
    CodeAll = xa_obj_flatten_irs_rev(
        [
            EntryIr,
            CbEnterIr,
            ExpIr,
            CbIr,
            xa_append_fast(TrampBase, Cstubs),
            PthrIr,
            xa_obj_flatten_irs_rev(RtIrs, nil),
            xa_obj_flatten_irs_rev(UIrs, nil),
            InitIr
        ],
        nil
    ),
    Ncode = xa_norm_insts(CodeAll),
    LiveLbls = xa_obj_x64_collect_ref_lbls(Ncode, xa_obj_x64_collect_ref_lbls(Udata, TmplRefs)),
    RtBase = xa_air_m4b_rt_data_shaken(BcloRefs, nil, LiveLbls),
    RtPal = xa_obj_x64_shake_pal_data(xa_air_m4b_rt_data_pal_for(TgtDesc), LiveLbls, nil, nil, nil),
    RtSplit = xa_rt_bss_split(xa_append_fast(RtBase, RtPal), 0, 49),
    RtBssLabels = al_cdr(al_cdr(RtSplit)),
    Ndata = xa_norm_insts(xa_append_fast(al_car(RtSplit), Udata)),
    Watch = xa_obj_str_set_loop(
        case al_truthy(LibP) of
            true -> xa_obj_life_names_opt(LibPfx, EbP);
            false -> ["main"]
        end,
        xa_obj_str_set_loop(xa_obj_export_c_syms(Exps, nil), #{})
    ),
    _Dup = xa_obj_x64_sdefs_check_dup(
        RtSdefs,
        Watch,
        xa_obj_x64_check_dup_labels(Ndata, Watch, xa_obj_x64_check_dup_labels(Ncode, Watch, #{}))
    ),
    DefM = begin
        _Th1_1 = al_put(#{}, "xa_bss_base", true),
        _Th2_1 = xa_rt_bss_bind_labels(RtBssLabels, 0, _Th1_1),
        _Th3_1 = xa_obj_x64_collect_defs(Ncode, _Th2_1),
        _Th4_1 = xa_obj_x64_collect_defs(Ndata, _Th3_1),
        xa_obj_x64_sdefs_add_defs(RtSdefs, _Th4_1)
    end,
    _Xcol = xa_obj_check_extern_collisions(Exts, DefM),
    ExtSyms0 = xa_obj_x64_collect_exts(Ncode, DefM, #{}, nil),
    ExtSyms = xa_append_fast(
        ExtSyms0,
        xa_obj_x64_cacc_collect_exts(lists:reverse(RtCacc), DefM, xa_obj_str_set_loop(ExtSyms0, #{}), nil)
    ),
    _Xchk = xa_obj_check_exts(ExtSyms, xa_obj_allowed_exts_td(Exts, TgtDesc)),
    ExpCsyms = xa_obj_export_c_syms(Exps, nil),
    Gdefs = case al_truthy(LibP) of
        true -> xa_append_fast(xa_obj_life_names_opt(LibPfx, EbP), ExpCsyms);
        false -> al_cons("main", ExpCsyms)
    end,
    Bopts = [
        al_cons('lib-p', LibP),
        al_cons('lib-pfx', case is_list(LibPfx) of
            true -> LibPfx;
            false -> ""
        end),
        al_cons('rt-bss-labels', RtBssLabels),
        al_cons(target, TgtDesc)
    ],
    Bundle = xa_obj_leaf_attach(
        xa_obj_x64_emit_bundle_with_tmpl(
            Ncode,
            Ndata,
            al_car(al_cdr(RtSplit)),
            Gdefs,
            ExtSyms,
            Bopts,
            RtPos,
            RtSdefs,
            RtCacc
        ),
        Ncode,
        "x86-64",
        case al_truthy(LibP) of
            true -> ExpCsyms;
            false -> nil
        end
    ),
    xa_obj_emit_elf_with_dbg(Bundle, Modf, TgtDesc).

%% Emit x86-64 `rt_thr_pthread_start` trampoline when needed (tc-r15 clean on Linux `--lib-tc=r15`, else gs:).
% local
xa_obj_x64_pthr_ir(Win64P, TcR15P, UsesJitP, PreRefs, SaP) ->
    case (al_truthy(Win64P) orelse
        ((not al_truthy(UsesJitP)) andalso
            (not al_truthy(xa_sb_has_p("rt_thr_pthread_start", PreRefs))))) of
        true -> nil;
        false -> case al_truthy(TcR15P) of
            true -> xa_be_x64_emit_pthread_start_tramp_r15(SaP);
            false -> xa_be_x64_emit_pthread_start_tramp(SaP)
        end
    end.

%% Emit x86-64 relocatable ELF64 or PE/COFF .obj bytes from prepared cmod, user lmod, and target options.
% !caps: (!fs-ro !try)
xa_obj_finish_x64(Cmod0, Lmod, TopFn, FnLblMap, DataMap, LibP, LibPfx, Exps, Exts, TgtDesc, NurseryBytes, CheckP) ->
    TcR15P = case (not (TgtDesc =:= nil orelse TgtDesc =:= [])) of
        true ->
            xa_tgt_tc_r15_p(TgtDesc);
        false -> nil
    end,
    Win64P = case (not (TgtDesc =:= nil orelse TgtDesc =:= [])) of
        true ->
            xa_tgt_win64_abi_p(TgtDesc);
        false -> nil
    end,
    AndroidP = case (not (TgtDesc =:= nil orelse TgtDesc =:= [])) of
        true ->
            xa_tgt_android_p(TgtDesc);
        false -> nil
    end,
    RaTgt = xa_air_ra_target_for_x64_td(TgtDesc),
    BcloTbl = xa_air_rt_bclo_table(),
    BcloPre = xa_air_rt_collect_bclo_refs(Lmod, Cmod0),
    Cbs = xa_ffi_collect_callbacks(Cmod0),
    HasFfi = ((not (Exps =:= nil orelse Exps =:= [])) orelse
        (not (Exts =:= nil orelse Exts =:= [])) orelse
        (not (Cbs =:= nil orelse Cbs =:= []))),
    UsesJitP = xa_air_m4b_mod_uses_jit_p(Lmod, BcloPre),
    _Jchk = case (al_truthy(TcR15P) andalso
        (not al_truthy(Win64P)) andalso
        (not al_truthy(AndroidP)) andalso
        al_truthy(UsesJitP)) of
        true -> error("Target error: --lib-tc=r15 cannot be combined with !jit");
        false -> true
    end,
    CoffP = case (not (TgtDesc =:= nil orelse TgtDesc =:= [])) of
        true ->
            xa_tgt_coff_p(TgtDesc);
        false -> nil
    end,
    ShakeP = case al_truthy(LibP) of
        true ->
            (((is_list(Exps) andalso Exps =/= []) orelse (is_list(Cbs) andalso Cbs =/= [])) andalso
                (not al_truthy(UsesJitP)) andalso
                (not al_truthy(CoffP)) andalso
                (not al_truthy(xa_cmod_sandbox_p(Cmod0))) andalso
                al_null(xa_cmod_xcmprof(Cmod0)));
        false -> nil
    end,
    ShkPr = case al_truthy(ShakeP) of
        true -> xa_obj_shake_user_lmod_pair(Lmod, Cmod0, TopFn, FnLblMap, LibP, Exps, Cbs);
        false -> [Lmod, nil, nil]
    end,
    Lmod1 = al_nth(0, ShkPr),
    KeptFns = al_nth(1, ShkPr),
    KeptFlbls = al_nth(2, ShkPr),
    BcloRefs0 = case al_truthy(ShakeP) of
        true -> xa_air_rt_collect_bclo_refs(Lmod1, Cmod0);
        false -> BcloPre
    end,
    BcloFlbls = xa_be_a64_collect_bclo_flbls(BcloRefs0, BcloTbl, nil),
    Ur = xa_obj_x64_compile_fns_td_ir(
        xa_air_mod_funcs(Lmod1),
        FnLblMap,
        DataMap,
        Cmod0,
        RaTgt,
        TgtDesc,
        CheckP,
        nil
    ),
    Cmod2 = al_car(Ur),
    UIrs = al_cdr(Ur),
    case (al_truthy(LibP) andalso al_truthy(xa_air_v_has_attr_p(xa_air_mod_attrs(Lmod), "freestanding"))) of
        true -> xa_obj_emit_x64_freestanding(Lmod1, Cmod0, TopFn, Exps, Exts, Cbs, LibPfx, TgtDesc, FnLblMap, UIrs);
        false ->
            SkipLeaf = xa_air_v_has_attr_p(xa_air_mod_attrs(Lmod), "opt-o0"),
            ExpIr = xa_be_x64_emit_export_c_tramps_td_data(
                Exps,
                LibPfx,
                TgtDesc,
                FnLblMap,
                LibP,
                case al_truthy(SkipLeaf) of
                    true -> nil;
                    false -> xa_air_mod_funcs(Lmod1)
                end,
                case al_truthy(SkipLeaf) of
                    true -> nil;
                    false -> UIrs
                end,
                case al_truthy(SkipLeaf) of
                    true -> nil;
                    false -> xa_air_mod_data(Lmod1)
                end
            ),
            CbIr = xa_be_x64_emit_callback_tramps(xa_obj_norm_cbs_for_x64_loop(Cbs, nil), TgtDesc, FnLblMap),
            SaP = xa_obj_sa_anchor_p(LibP, Exps, Cbs),
            CbEnterIr = case al_truthy(SaP) of
                true -> xa_obj_x64_standalone_cb_enter_ir(case TcR15P of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Win64P end);
                false -> nil
            end,
            MainIr0 = case al_truthy(LibP) of
                true -> nil;
                false -> xa_be_x64_emit_x64_c_main_td(xa_obj_pick_entry_lbl(FnLblMap), TgtDesc, NurseryBytes)
            end,
            URefs0 = case al_truthy(UsesJitP) of
                true -> nil;
                false -> xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(Lmod1), nil)
            end,
            EbP = case al_truthy(LibP) of
                true ->
                    case al_truthy(xa_ffi_tgt_has_eb_host_p(TgtDesc)) of
                        true ->
                            case (not al_truthy(xa_obj_lmod_opt_size_p(Lmod1))) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_obj_refs_use_eb_p(URefs0)
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            EntryIr = case al_truthy(LibP) of
                true -> xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(LibPfx, TgtDesc, EbP);
                false -> case al_truthy(SaP) of
                    true -> xa_obj_x64_sa_anchor_main(
                        MainIr0,
                        case TcR15P of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Win64P end
                    );
                    false -> MainIr0
                end
            end,
            ExactP = (not al_truthy(UsesJitP)),
            IrRefs = case al_truthy(UsesJitP) of
                true -> nil;
                false -> xa_obj_x64_irs_rt_refs([EntryIr | [CbEnterIr | [ExpIr | al_cons(CbIr, UIrs)]]], #{}, nil)
            end,
            EbRoots = case al_truthy(EbP) of
                true -> xa_ffi_eb_rt_roots();
                false -> nil
            end,
            QsP = case al_truthy(CoffP) of true -> (not al_truthy(xa_cmod_sandbox_p(Cmod2))); false -> nil end,
            ExtraRoots = xa_append_fast(
                EbRoots,
                xa_obj_rt_roots_for_opts_qs(Cmod2, LibP, HasFfi, ExactP, nil, QsP, IrRefs, BcloFlbls)
            ),
            FfiFl = case al_truthy(UsesJitP) of
                true -> al_cons(true, true);
                false -> xa_obj_ffi_ty_flags(Exps, Exts, Cbs)
            end,
            ObjAlts = case al_truthy(UsesJitP) of
                true -> nil;
                false ->
                    xa_air_rt_compact_obj_alts_ext(
                        URefs0,
                        ExtraRoots,
                        LibP,
                        HasFfi,
                        al_car(FfiFl),
                        al_cdr(FfiFl),
                        Cmod2
                    )
            end,
            LinkMode = case al_truthy(UsesJitP) of
                true -> nil;
                false ->
                    al_cons(case al_truthy(LibP) of
    true -> 'compact-lib';
    false -> compact
end, ObjAlts)
            end,
            case ((not al_truthy(TcR15P)) andalso
                (not al_truthy(Win64P)) andalso
                (not al_truthy(UsesJitP)) andalso
                ((TgtDesc =:= nil orelse TgtDesc =:= []) orelse (xa_tgt_name(TgtDesc) =:= "x86-64-linux")) andalso
                al_truthy(xa_air_m4b_tmpl_have_p())) of
                true ->
                    xa_obj_finish_x64_tmpl(
                        Cmod0,
                        TopFn,
                        LibP,
                        LibPfx,
                        Exps,
                        Exts,
                        TgtDesc,
                        RaTgt,
                        BcloTbl,
                        BcloRefs0,
                        HasFfi,
                        Cmod2,
                        UIrs,
                        ExpIr,
                        CbIr,
                        SaP,
                        CbEnterIr,
                        EntryIr,
                        ExtraRoots,
                        URefs0,
                        ObjAlts,
                        LinkMode,
                        KeptFns,
                        KeptFlbls,
                        EbP
                    );
                false ->
                    RtPr = xa_air_rt_shaken_mod_and_lbl_map_mode(TgtDesc, Lmod1, ExtraRoots, nil, LinkMode),
                    RtMod = al_car(RtPr),
                    RtLblMap = al_cdr(RtPr),
                    BcloRefs1 = xa_air_m4b_merge_bclos(BcloRefs0, xa_air_rt_collect_bclo_refs(RtMod, Cmod0)),
                    RtModData = xa_air_mod_data(RtMod),
                    RtDm = xa_air_build_data_map_loop(RtModData, #{}),
                    Pswap = xa_obj_x64_android_pthread_swap(
                        case al_truthy(TcR15P) of true -> (not al_truthy(Win64P)); false -> nil end,
                        xa_air_mod_funcs(RtMod)
                    ),
                    Rr = xa_obj_x64_compile_rt_td(al_car(Pswap), RtLblMap, RtDm, Cmod2, RaTgt, TgtDesc),
                    Cmod3 = al_car(Rr),
                    RtIrs = al_cdr(Rr),
                    Ipr = case ((not (TgtDesc =:= nil orelse TgtDesc =:= [])) andalso al_truthy(xa_tgt_coff_p(TgtDesc))) of
                        true -> xa_obj_coff_init_program_ir_qs(Cmod3, TopFn, TcR15P);
                        false ->
                            P = xa_obj_x64_init_program_ir_opts(Cmod3, TopFn, TcR15P),
                            [al_car(P), al_cdr(P), nil]
                    end,
                    Modf = al_nth(0, Ipr),
                    InitIr = al_nth(1, Ipr),
                    QsData = al_nth(2, Ipr),
                    BcloRefs = xa_air_m4b_merge_bclos(BcloRefs1, xa_air_rt_collect_bclo_refs(nil, Modf)),
                    CodeRefsNt = case ((QsData =:= nil orelse QsData =:= []) andalso (not (KeptFns =:= nil orelse KeptFns =:= []))) of
                        true ->
                            _Th1 = xa_obj_x64_collect_ref_lbls(xa_filter_xcmdata_live(xa_cmod_xcmdata(Modf), KeptFlbls), #{}),
                            _Th2 = xa_obj_x64_collect_ref_lbls(EntryIr, _Th1),
                            _Th3 = xa_obj_x64_collect_ref_lbls(CbEnterIr, _Th2),
                            _Th4 = xa_obj_x64_collect_ref_lbls(ExpIr, _Th3),
                            _Th5 = xa_obj_x64_collect_ref_lbls(CbIr, _Th4),
                            _Th6 = xa_obj_x64_collect_ref_lbls(InitIr, _Th5),
                            _Th7 = xa_obj_x64_irs_collect_ref_lbls(RtIrs, _Th6),
                            _Th8 = xa_obj_x64_irs_collect_ref_lbls(UIrs, _Th7),
                            xa_obj_add_bclo_flbls(BcloRefs, BcloTbl, _Th8);
                        false -> nil
                    end,
                    Udata0 = case (not (CodeRefsNt =:= nil orelse CodeRefsNt =:= [])) of
                        true -> xa_build_user_data_shaken_fns(Modf, CodeRefsNt, KeptFns, KeptFlbls);
                        false -> xa_air_m4b_user_data_qs(Modf, QsData)
                    end,
                    Udata = case al_truthy(SaP) of
                        true -> xa_append_fast(Udata0, xa_obj_x64_sa_anchor_data());
                        false -> Udata0
                    end,
                    PreRefs = begin
                        _Th1_1 = xa_obj_x64_collect_ref_lbls(Udata, #{}),
                        _Th2_1 = xa_obj_x64_collect_ref_lbls(EntryIr, _Th1_1),
                        _Th3_1 = xa_obj_x64_collect_ref_lbls(CbEnterIr, _Th2_1),
                        _Th4_1 = xa_obj_x64_collect_ref_lbls(ExpIr, _Th3_1),
                        _Th5_1 = xa_obj_x64_collect_ref_lbls(CbIr, _Th4_1),
                        _Th6_1 = xa_obj_x64_collect_ref_lbls(InitIr, _Th5_1),
                        _Th7_1 = xa_obj_x64_irs_collect_ref_lbls(RtIrs, _Th6_1),
                        _Th8_1 = xa_obj_x64_irs_collect_ref_lbls(UIrs, _Th7_1),
                        xa_obj_add_bclo_flbls(BcloRefs, BcloTbl, _Th8_1)
                    end,
                    RtFns = xa_air_mod_funcs(RtMod),
                    TrampBase = xa_obj_x64_tramps_shaken(
                        TcR15P,
                        AndroidP,
                        Win64P,
                        case LibP of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> HasFfi end,
                        UsesJitP,
                        xa_obj_a64_has_fn_p(RtFns, "rt_gc_run"),
                        xa_rt_ffi_bmi2_needed_p_fns(RtFns),
                        PreRefs,
                        al_cdr(Pswap)
                    ),
                    PthrIr = xa_obj_x64_pthr_ir(Win64P, TcR15P, UsesJitP, PreRefs, SaP),
                    StubRefs = case al_truthy(UsesJitP) of
                        true -> nil;
                        false -> xa_obj_x64_collect_ref_lbls(PthrIr, xa_obj_x64_collect_ref_lbls(TrampBase, PreRefs))
                    end,
                    Cstubs = case al_truthy(UsesJitP) of
                        true -> nil;
                        false -> xa_obj_x64_compact_stubs_live(ObjAlts, RtFns, StubRefs, #{}, nil)
                    end,
                    CodeAll = xa_obj_flatten_irs_rev(
                        [
                            EntryIr,
                            CbEnterIr,
                            ExpIr,
                            CbIr,
                            xa_append_fast(TrampBase, Cstubs),
                            PthrIr,
                            xa_obj_flatten_irs_rev(RtIrs, nil),
                            xa_obj_flatten_irs_rev(UIrs, nil),
                            InitIr
                        ],
                        nil
                    ),
                    Ncode = xa_norm_insts(CodeAll),
                    LiveLbls = case al_truthy(UsesJitP) of
                        true -> nil;
                        false -> xa_obj_x64_collect_ref_lbls(Ncode, xa_obj_x64_collect_ref_lbls(Udata, #{}))
                    end,
                    RtBase = case al_truthy(UsesJitP) of
                        true -> xa_air_m4b_rt_data_opts(BcloRefs, nil);
                        false -> xa_air_m4b_rt_data_shaken(BcloRefs, nil, LiveLbls)
                    end,
                    RtPal0 = xa_air_m4b_rt_data_pal_for(TgtDesc),
                    RtPal = case al_truthy(UsesJitP) of
                        true -> RtPal0;
                        false -> xa_obj_x64_shake_pal_data(RtPal0, LiveLbls, nil, nil, nil)
                    end,
                    RtSplit = xa_rt_bss_split(xa_append_fast(xa_append_fast(RtBase, RtPal), Udata), 0, 49),
                    RtBssLabels = al_cdr(al_cdr(RtSplit)),
                    Ndata = xa_norm_insts(al_car(RtSplit)),
                    Watch = xa_obj_str_set_loop(
                        case al_truthy(LibP) of
                            true -> xa_obj_life_names_opt(LibPfx, EbP);
                            false -> ["main"]
                        end,
                        xa_obj_str_set_loop(xa_obj_export_c_syms(Exps, nil), #{})
                    ),
                    _Dup = xa_obj_x64_check_dup_labels(Ndata, Watch, xa_obj_x64_check_dup_labels(Ncode, Watch, #{})),
                    DefM = begin
                        _Th1_2 = al_put(#{}, "xa_bss_base", true),
                        _Th2_2 = xa_rt_bss_bind_labels(RtBssLabels, 0, _Th1_2),
                        _Th3_2 = xa_obj_x64_collect_defs(Ncode, _Th2_2),
                        xa_obj_x64_collect_defs(Ndata, _Th3_2)
                    end,
                    _Xcol = xa_obj_check_extern_collisions(Exts, DefM),
                    ExtSyms = xa_obj_x64_collect_exts(Ncode, DefM, #{}, nil),
                    _Xchk = xa_obj_check_exts(ExtSyms, xa_obj_allowed_exts_td(Exts, TgtDesc)),
                    ExpCsyms = xa_obj_export_c_syms(Exps, nil),
                    Gdefs = case al_truthy(LibP) of
                        true -> xa_append_fast(xa_obj_life_names_opt(LibPfx, EbP), ExpCsyms);
                        false -> al_cons("main", ExpCsyms)
                    end,
                    Bopts = [
                        al_cons('lib-p', LibP),
                        al_cons('lib-pfx', case is_list(LibPfx) of
                            true -> LibPfx;
                            false -> ""
                        end),
                        al_cons('rt-bss-labels', RtBssLabels),
                        al_cons('tc-r15', TcR15P),
                        al_cons(win64, Win64P),
                        al_cons(target, TgtDesc)
                    ],
                    Bundle = xa_obj_leaf_attach(
                        xa_emit_x64_obj_bundle_opts(Ncode, Ndata, al_car(al_cdr(RtSplit)), Gdefs, ExtSyms, Bopts),
                        Ncode,
                        "x86-64",
                        case al_truthy(LibP) of
                            true -> ExpCsyms;
                            false -> nil
                        end
                    ),
                    case ((not (TgtDesc =:= nil orelse TgtDesc =:= [])) andalso al_truthy(xa_tgt_coff_p(TgtDesc))) of
                        true ->
                            Dbg = case (xa_list_len(TgtDesc) > 8) of
                                true -> al_nth(8, TgtDesc);
                                false -> nil
                            end,
                            case (Dbg =:= nil orelse Dbg =:= []) of
                                true -> xa_obj_coff_emit(Bundle);
                                false ->
                                    Sp = xa_dwo_split_xdbg_bundle(Bundle),
                                    Tt = xa_cmod_typtbl(Modf),
                                    Extra = al_vec([
                                        al_cdr(Sp),
                                        xa_cmod_xcmdbg(Modf),
                                        xa_cmod_xcmfuns(Modf),
                                        case (is_list(Tt) andalso Tt =/= []) of
                                            true -> al_car(Tt);
                                            false -> nil
                                        end
                                    ]),
                                    xa_obj_coff_emit_dbg(al_car(Sp), Dbg, Extra)
                            end;
                        false -> xa_obj_emit_elf_with_dbg(Bundle, Modf, TgtDesc)
                    end
            end
    end.

%% Shaker roots for a JIT host object: the JIT CLI entry points, every `rt_jit_symtab` candidate and the target of
%% every builtin closure (all `rt_clo_*` are emitted), so JIT-compiled units, which link against the host runtime by
%% name, find the full runtime, matching the `--out-elf` JIT build.
xa_obj_a64_jit_roots(UsesJitP, Roots) ->
    case al_truthy(UsesJitP) of
        true ->
            BcloTbl = xa_air_rt_bclo_table(),
            ["rt_sandbox_worker_main" | ["rt_w2s_jit_cli_exec" | al_cons("rt_w2s_jit_cli_cleanup", xa_be_a64_collect_bclo_flbls(
    maps:keys(BcloTbl),
    BcloTbl,
    xa_rev_prepend(xa_air_rt_jit_syms(), Roots)
))]];
        false -> Roots
    end.

%% Add the labels of every IR list in `irs` to a membership map.
xa_obj_a64_irs_label_set(Irs, M) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> M;
        false -> xa_obj_a64_irs_label_set(al_cdr(Irs), xa_obj_a64_label_set(al_car(Irs), M))
    end.

%% `rt_jit_symtab` entries for a JIT host object: every JIT candidate symbol defined by the runtime trampolines, runtime
%% code, runtime data or .bss (the `--out-elf` rule), or nil for non-JIT objects, which keep the empty `(0, 0)` table.
xa_obj_a64_jit_syms(UsesJitP, RtLblMap, TrampIr, RtIrs, RtData0) ->
    case al_truthy(UsesJitP) of
        true ->
            DefLbls = begin
                _Th1 = al_put(#{}, "xa_bss_base", true),
                _Th2 = xa_obj_a64_label_set(TrampIr, _Th1),
                _Th3 = xa_obj_a64_irs_label_set(RtIrs, _Th2),
                xa_obj_a64_label_set(RtData0, _Th3)
            end,
            xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(RtLblMap), DefLbls, nil);
        false -> nil
    end.

%% Drop the fallback `rt_pal_pthread_trampoline` raw routine form when Apple/Android substitutes the machine trampoline.
% local
xa_obj_a64_drop_rform(Rforms, Nm, Acc) ->
    case (Rforms =:= nil orelse Rforms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Rforms),
            xa_obj_a64_drop_rform(
                al_cdr(Rforms),
                Nm,
                case (xa_air_rt_routine_name(F) =:= Nm) of
                    true -> Acc;
                    false -> al_cons(F, Acc)
                end
            )
    end.

%% Raw-form twin of `xa-obj-a64-apple-pthread-swap`, returning `(rforms . extra-tramp-ir)`.
% local
xa_obj_a64_apple_pthread_swap_rforms(PthreadP, Rforms, NamesM) ->
    case (al_truthy(PthreadP) andalso al_truthy(xa_sb_has_p("rt_pal_pthread_trampoline", NamesM))) of
        true -> al_cons(xa_obj_a64_drop_rform(Rforms, "rt_pal_pthread_trampoline", nil), xa_air_rt_pal_a64_pthread_tramp_ir());
        false -> [Rforms]
    end.

%% Fused parallel worker: lower one raw runtime slice for `tgt-desc` and compile it to AArch64 IR lists.
% local
xa_obj_a64_par_rt_chunk(Task) ->
    BaseId = al_nth(0, Task),
    Rforms = al_nth(1, Task),
    TgtDesc = al_nth(2, Task),
    Sigs = al_nth(3, Task),
    RtLblMap = al_nth(4, Task),
    RtDm = al_nth(5, Task),
    Cmodw = xa_be_a64_cmod_chunk_init(al_nth(6, Task), BaseId),
    Fns = xa_air_rt_lower_routines(Rforms, TgtDesc, Sigs),
    Rr = xa_obj_a64_compile_fns(Fns, RtLblMap, RtDm, Cmodw, xa_air_ra_target_a64(), nil),
    [al_cdr(Rr), al_car(Rr)].

%% Build vector of fused AArch64 runtime worker tasks from round-robin buckets `bmap`.
% local
xa_obj_a64_build_rt_tasks(Bmap, K, Nworkers, Id0, IdStep, TgtDesc, Sigs, RtLblMap, RtDm, Cmodw, Acc) ->
    case (K >= Nworkers) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Task = [
                (Id0 + ((K + 1) * IdStep)),
                lists:reverse(xa_sb_get_val(K, Bmap)),
                TgtDesc,
                Sigs,
                RtLblMap,
                RtDm,
                Cmodw
            ],
            xa_obj_a64_build_rt_tasks(
                Bmap,
                al_wrap((K + 1)),
                Nworkers,
                Id0,
                IdStep,
                TgtDesc,
                Sigs,
                RtLblMap,
                RtDm,
                Cmodw,
                al_cons(Task, Acc)
            )
    end.

%% Merge parallel AArch64 runtime IR chunks and cmod intern pools in deterministic worker order.
% local
xa_obj_a64_merge_rt_res(ResVec, Idx, N, Cmod, NewId, IrsAcc, Syms, Symord, Strs, Strord, Bigs, Bigord, Quos, Data) ->
    case (Idx >= N) of
        true -> al_cons(xa_be_a64_cmod_merge_final(Cmod, NewId, Syms, Symord, Strs, Strord, Bigs, Bigord, Quos, Data), IrsAcc);
        false ->
            Pl = al_at(ResVec, Idx),
            Cm = al_nth(1, Pl),
            Csymord = xa_cmod_xcmsymord(Cm),
            Cstrord = xa_cmod_xcmstrord(Cm),
            Cbigord = xa_cmod_xcmbigord(Cm),
            xa_obj_a64_merge_rt_res(
                ResVec,
                al_wrap((Idx + 1)),
                N,
                Cmod,
                NewId,
                xa_append_fast(al_nth(0, Pl), IrsAcc),
                xa_be_a64_par_merge_intern(Csymord, Syms),
                xa_append_fast(Csymord, Symord),
                xa_be_a64_par_merge_intern(Cstrord, Strs),
                xa_append_fast(Cstrord, Strord),
                xa_be_a64_par_merge_intern(Cbigord, Bigs),
                xa_append_fast(Cbigord, Bigord),
                xa_append_fast(xa_cmod_xcmquos(Cm), Quos),
                xa_append_fast(xa_cmod_xcmdata(Cm), Data)
            )
    end.

%% Lower and compile shaken AArch64 runtime `rforms` in fused parallel waves (4 workers for <120, 8 for >=120).
% local
xa_obj_a64_compile_rt_rforms(Rforms, TgtDesc, Sigs, RtLblMap, RtDm, Cmod, RaTgt) ->
    N = xa_list_len(Rforms),
    case ((N >= 48) andalso al_null(xa_cmod_sandbox_p(Cmod))) of
        true ->
            Nworkers = case (N >= 120) of
                true -> 8;
                false -> 4
            end,
            Id0 = xa_cmod_xcmid(Cmod),
            IdStep = 10000000,
            Bmap = xa_air_rr_deal_loop(Rforms, 0, Nworkers, #{}),
            Tasks = xa_obj_a64_build_rt_tasks(Bmap, 0, Nworkers, Id0, IdStep, TgtDesc, Sigs, RtLblMap, RtDm, Cmod, nil),
            ResVec = pmap_vec(fun xa_obj_a64_par_rt_chunk/1, Tasks),
            NewId = (Id0 + ((Nworkers + 1) * IdStep)),
            xa_obj_a64_merge_rt_res(
                ResVec,
                0,
                Nworkers,
                Cmod,
                NewId,
                nil,
                xa_cmod_xcmsyms(Cmod),
                xa_cmod_xcmsymord(Cmod),
                xa_cmod_xcmstrs(Cmod),
                xa_cmod_xcmstrord(Cmod),
                xa_cmod_xcmbigs(Cmod),
                xa_cmod_xcmbigord(Cmod),
                xa_cmod_xcmquos(Cmod),
                xa_cmod_xcmdata(Cmod)
            );
        false ->
            xa_obj_a64_compile_fns(
                xa_air_rt_lower_routines(Rforms, TgtDesc, Sigs),
                RtLblMap,
                RtDm,
                Cmod,
                RaTgt,
                nil
            )
    end.

%% Emit AArch64 compact forwarding stubs using O(1) kept-routine map `names-m`.
% local
xa_obj_a64_compact_stubs_live_m(Alts, NamesM, RefM, Seen, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Acc;
        false ->
            Edge = al_car(Alts),
            Orig = al_car(Edge),
            Alt = al_cdr(Edge),
            EmitP = case (not al_truthy(xa_sb_has_p(Orig, Seen))) of
                true ->
                    case al_truthy(xa_sb_has_p(Orig, RefM)) of
                        true ->
                            case al_truthy(xa_sb_has_p(Alt, NamesM)) of
                                true ->
                                    (not al_truthy(xa_sb_has_p(Orig, NamesM)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Next = case al_truthy(EmitP) of
                true -> [[lbl, Orig] | al_cons([b, Alt], Acc)];
                false -> Acc
            end,
            Seen1 = case al_truthy(EmitP) of
                true -> xa_sb_put(Orig, true, Seen);
                false -> Seen
            end,
            xa_obj_a64_compact_stubs_live_m(al_cdr(Alts), NamesM, RefM, Seen1, Next)
    end.

%% Filter label list `ks` to those registered in `bclo-tbl`.
% local
xa_obj_a64_bclo_filter(Ks, BcloTbl, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_obj_a64_bclo_filter(
                al_cdr(Ks),
                BcloTbl,
                case al_truthy(xa_sb_has_p(al_car(Ks), BcloTbl)) of
                    true -> al_cons(al_car(Ks), Acc);
                    false -> Acc
                end
            )
    end.

%% Compile AArch64 user/runtime IR and validate label/extern invariants, returning (code data bss-sz gdefs bss-lbls)
%% so `lmod`, `cmod`, `u-irs`, and `rt-irs` become unreachable before object assembly and serialization.
xa_obj_a64_build_ir(Cmod0, Lmod, TopFn, FnLblMap, DataMap, LibP, LibPfx, Minos, Exps, Exts, TgtDesc, NurseryBytes, CheckP) ->
    AppleP = xa_tgt_apple_p(TgtDesc),
    BcloTbl = xa_air_rt_bclo_table(),
    BcloPre = xa_air_rt_collect_bclo_refs(Lmod, Cmod0),
    Cbs = xa_ffi_collect_callbacks(Cmod0),
    HasFfi = ((not (Exps =:= nil orelse Exps =:= [])) orelse
        (not (Exts =:= nil orelse Exts =:= [])) orelse
        (not (Cbs =:= nil orelse Cbs =:= []))),
    UsesJitP = xa_air_m4b_mod_uses_jit_p(Lmod, BcloPre),
    ShakeP = case al_truthy(LibP) of
        true ->
            (((is_list(Exps) andalso Exps =/= []) orelse (is_list(Cbs) andalso Cbs =/= [])) andalso
                (not al_truthy(UsesJitP)) andalso
                (not al_truthy(xa_cmod_sandbox_p(Cmod0))) andalso
                al_null(xa_cmod_xcmprof(Cmod0)));
        false -> nil
    end,
    ShkPr = case al_truthy(ShakeP) of
        true -> xa_obj_shake_user_lmod_pair(Lmod, Cmod0, TopFn, FnLblMap, LibP, Exps, Cbs);
        false -> [Lmod, nil, nil]
    end,
    Lmod1 = al_nth(0, ShkPr),
    KeptFns = al_nth(1, ShkPr),
    KeptFlbls = al_nth(2, ShkPr),
    BcloRefs0 = case al_truthy(ShakeP) of
        true -> xa_air_rt_collect_bclo_refs(Lmod1, Cmod0);
        false -> BcloPre
    end,
    BcloFlbls = xa_be_a64_collect_bclo_flbls(BcloRefs0, BcloTbl, nil),
    RaTgt = xa_air_ra_target_a64(),
    Ur = xa_obj_a64_compile_fns_nhr(
        xa_air_mod_funcs(Lmod1),
        FnLblMap,
        DataMap,
        Cmod0,
        RaTgt,
        xa_be_a64_user_nhr_fns(xa_air_mod_funcs(Lmod1), Cmod0),
        CheckP,
        nil
    ),
    Cmod2 = al_car(Ur),
    UIrs = al_cdr(Ur),
    case (al_truthy(LibP) andalso al_truthy(xa_air_v_has_attr_p(xa_air_mod_attrs(Lmod), "freestanding"))) of
        true -> xa_obj_build_a64_freestanding_ir(Lmod1, Cmod0, TopFn, Exps, Exts, Cbs, LibPfx, FnLblMap, UIrs);
        false ->
            SkipLeaf = xa_air_v_has_attr_p(xa_air_mod_attrs(Lmod), "opt-o0"),
            ExpIdx0 = case (al_truthy(LibP) andalso (is_list(Exps) andalso Exps =/= []) andalso (not al_truthy(SkipLeaf))) of
                true -> xa_be_a64_leaf_index(xa_air_mod_funcs(Lmod1), UIrs, #{});
                false -> nil
            end,
            ExpMd = case (al_truthy(ExpIdx0) andalso al_pairp(xa_air_mod_data(Lmod1))) of
                true -> xa_be_leaf_mod_data_pack(xa_air_mod_data(Lmod1));
                false -> nil
            end,
            ExpIdx = case (al_truthy(ExpIdx0) andalso al_truthy(ExpMd)) of
                true -> al_put(ExpIdx0, 'xa-leaf-mod-data', ExpMd);
                false -> ExpIdx0
            end,
            ExpIr = xa_obj_a64_emit_tramps_indexed(
                Exps,
                LibPfx,
                TgtDesc,
                FnLblMap,
                LibP,
                ExpIdx,
                xa_be_a64_use_lse_p(Cmod0),
                nil
            ),
            CbIr = xa_be_a64_emit_callback_tramps_lse(Cbs, LibP, TgtDesc, FnLblMap, xa_be_a64_use_lse_p(Cmod0)),
            SaP = xa_obj_sa_anchor_p(LibP, Exps, Cbs),
            MainIr0 = case al_truthy(LibP) of
                true -> nil;
                false -> case al_truthy(AppleP) of
                    true -> xa_be_a64_emit_darwin_main_sized(xa_obj_pick_entry_lbl(FnLblMap), TgtDesc, NurseryBytes);
                    false -> xa_be_a64_emit_linux_c_main(xa_obj_pick_entry_lbl(FnLblMap), NurseryBytes)
                end
            end,
            URefs0 = xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(Lmod1), nil),
            EbP = case al_truthy(LibP) of
                true ->
                    case al_truthy(xa_ffi_tgt_has_eb_host_p(TgtDesc)) of
                        true ->
                            case (not al_truthy(xa_obj_lmod_opt_size_p(Lmod1))) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_obj_refs_use_eb_p(URefs0)
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            EntryIr = case al_truthy(LibP) of
                true -> xa_be_a64_emit_lib_lifecycle_wrappers_opt(LibPfx, EbP);
                false -> case al_truthy(SaP) of
                    true -> xa_obj_a64_sa_anchor_main(MainIr0);
                    false -> MainIr0
                end
            end,
            ExactP = (not al_truthy(UsesJitP)),
            IrRefs = case al_truthy(UsesJitP) of
                true -> nil;
                false -> xa_obj_a64_irs_rt_refs([EntryIr | [ExpIr | al_cons(CbIr, UIrs)]], #{}, nil)
            end,
            EbRoots = case al_truthy(EbP) of
                true -> xa_ffi_eb_rt_roots();
                false -> nil
            end,
            ExtraRoots = xa_append_fast(
                EbRoots,
                xa_obj_a64_jit_roots(
                    UsesJitP,
                    xa_obj_a64_darwin_main_roots(
                        AppleP,
                        LibP,
                        xa_obj_rt_roots_for_opts(Cmod2, LibP, HasFfi, ExactP, nil, IrRefs, BcloFlbls)
                    )
                )
            ),
            FfiFl = case al_truthy(UsesJitP) of
                true -> al_cons(true, true);
                false -> xa_obj_ffi_ty_flags(Exps, Exts, Cbs)
            end,
            ObjAlts = case al_truthy(UsesJitP) of
                true -> nil;
                false ->
                    xa_air_rt_compact_obj_alts_ext(
                        URefs0,
                        ExtraRoots,
                        LibP,
                        HasFfi,
                        al_car(FfiFl),
                        al_cdr(FfiFl),
                        Cmod2
                    )
            end,
            LinkMode = case al_truthy(UsesJitP) of
                true -> nil;
                false ->
                    al_cons(case al_truthy(LibP) of
    true -> 'compact-lib';
    false -> compact
end, ObjAlts)
            end,
            Raw = xa_air_rt_shaken_raw_from_refs_opts(TgtDesc, URefs0, ExtraRoots, LinkMode, nil),
            RtModData = al_nth(0, Raw),
            RtRforms0 = al_nth(1, Raw),
            RtSigs = al_nth(2, Raw),
            RtLblMap = al_nth(3, Raw),
            RtNamesM = xa_air_rt_rform_names_map(RtRforms0, #{}),
            RtDm = xa_be_a64_build_data_map_loop(RtModData, #{}),
            Cmod2p = xa_air_preintern_data_loop(RtModData, Cmod2),
            Pswap = xa_obj_a64_apple_pthread_swap_rforms(
                case AppleP of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xa_tgt_android_p(TgtDesc)
                end,
                RtRforms0,
                RtNamesM
            ),
            Rr = xa_obj_a64_compile_rt_rforms(al_car(Pswap), TgtDesc, RtSigs, RtLblMap, RtDm, Cmod2p, RaTgt),
            Cmod3 = al_car(Rr),
            RtIrs = al_cdr(Rr),
            Ipr = xa_be_a64_init_program_ir(Cmod3, TopFn, FnLblMap),
            Modf = al_car(Ipr),
            InitIr = al_cdr(Ipr),
            TRefs = case al_truthy(UsesJitP) of
                true -> nil;
                false -> xa_obj_a64_irs_collect_ref_lbls(RtIrs, xa_obj_a64_irs_collect_ref_lbls(UIrs, #{}))
            end,
            BcloRefs = case al_truthy(UsesJitP) of
                true -> maps:keys(BcloTbl);
                false ->
                    xa_be_a64_merge_bclos(
                        BcloRefs0,
                        xa_be_a64_merge_bclos(
                            xa_obj_a64_bclo_filter(maps:keys(TRefs), BcloTbl, nil),
                            xa_air_rt_bclo_refs_from_fn_lists(nil, RtModData, Modf, BcloTbl)
                        )
                    )
            end,
            CodeRefs = case al_truthy(UsesJitP) of
                true -> nil;
                false ->
                    _Th1 = xa_obj_x64_collect_ref_lbls(xa_filter_xcmdata_live(xa_cmod_xcmdata(Modf), KeptFlbls), TRefs),
                    _Th2 = xa_obj_a64_collect_ref_lbls(EntryIr, _Th1),
                    _Th3 = xa_obj_a64_collect_ref_lbls(ExpIr, _Th2),
                    _Th4 = xa_obj_a64_collect_ref_lbls(CbIr, _Th3),
                    _Th5 = xa_obj_a64_collect_ref_lbls(InitIr, _Th4),
                    xa_obj_add_bclo_flbls(BcloRefs, BcloTbl, _Th5)
            end,
            Udata0 = xa_be_a64_x86data_to_a64_loop(
                xa_build_user_data_shaken_fns(Modf, CodeRefs, KeptFns, KeptFlbls),
                nil
            ),
            Udata = case al_truthy(SaP) of
                true -> xa_append_fast(Udata0, xa_obj_a64_sa_anchor_data());
                false -> Udata0
            end,
            PreRefs = case al_truthy(UsesJitP) of
                true -> nil;
                false -> xa_obj_a64_collect_ref_lbls(Udata, CodeRefs)
            end,
            ShaniP = case UsesJitP of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    xa_sb_has_p("rt_sha256_blocks_shani", PreRefs)
            end,
            Crc32cP = case UsesJitP of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    xa_sb_has_p("rt_crc32c_hw", PreRefs)
            end,
            CpuDetP = case UsesJitP of
                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                _ ->
                    case (not al_truthy(AppleP)) of
                        true ->
                            case (not al_truthy(LibP)) of
                                true ->
                                    xa_sb_has_p("a64_detect_cpu_features", PreRefs);
                                false -> nil
                            end;
                        false -> nil
                    end
            end,
            TrampBase = xa_append_fast(
                xa_obj_a64_rt_tramps_shaken(
                    case AppleP of
                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                        _ ->
                            xa_tgt_android_p(TgtDesc)
                    end,
                    case LibP of AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7; _ -> HasFfi end,
                    UsesJitP,
                    xa_sb_has_p("rt_gc_run", RtNamesM),
                    PreRefs,
                    ShaniP,
                    Crc32cP,
                    CpuDetP
                ),
                al_cdr(Pswap)
            ),
            PthrIr = case (al_truthy(AppleP) orelse
                ((not al_truthy(UsesJitP)) andalso
                    (not al_truthy(xa_sb_has_p("rt_thr_pthread_start", PreRefs))))) of
                true -> nil;
                false -> xa_be_a64_emit_pthread_start_tramp()
            end,
            StubRefs = case al_truthy(UsesJitP) of
                true -> nil;
                false -> xa_obj_a64_collect_ref_lbls(PthrIr, xa_obj_a64_collect_ref_lbls(TrampBase, PreRefs))
            end,
            Cstubs = case al_truthy(UsesJitP) of
                true -> nil;
                false -> xa_obj_a64_compact_stubs_live_m(ObjAlts, RtNamesM, StubRefs, #{}, nil)
            end,
            TrampIr = xa_append_fast(TrampBase, Cstubs),
            CodeAll = xa_obj_flatten_irs_rev(
                [
                    EntryIr,
                    ExpIr,
                    CbIr,
                    TrampIr,
                    PthrIr,
                    xa_obj_flatten_irs_rev(RtIrs, nil),
                    xa_obj_flatten_irs_rev(UIrs, nil),
                    InitIr
                ],
                nil
            ),
            RtDataPal = xa_be_a64_rt_data_pal(AppleP),
            JitSyms = xa_obj_a64_jit_syms(
                UsesJitP,
                RtLblMap,
                TrampIr,
                RtIrs,
                xa_append_fast(xa_be_a64_rt_data_for_opts_tgt(BcloRefs, nil, TgtDesc, Minos), RtDataPal)
            ),
            RtRaw0 = xa_append_fast(xa_be_a64_rt_data_for_opts_tgt(BcloRefs, JitSyms, TgtDesc, Minos), RtDataPal),
            RtRaw = case al_truthy(UsesJitP) of
                true -> RtRaw0;
                false -> xa_obj_a64_shake_rt_data_loop(RtRaw0, StubRefs, nil, nil, nil, nil)
            end,
            RtSplit = xa_rt_bss_split(RtRaw, lbl, zeros),
            DataAll = xa_append_fast(al_car(RtSplit), Udata),
            ExpCsyms = xa_obj_export_c_syms(Exps, nil),
            Gdefs = case al_truthy(LibP) of
                true -> xa_append_fast(xa_obj_life_names_opt(LibPfx, EbP), ExpCsyms);
                false -> al_cons("main", ExpCsyms)
            end,
            Watch = xa_obj_str_set_loop(Gdefs, #{}),
            _Dup = xa_obj_a64_check_dup_labels(DataAll, Watch, xa_obj_a64_check_dup_labels(CodeAll, Watch, #{})),
            _Xcol = xa_obj_check_extern_collisions(
                Exts,
                xa_obj_a64_label_set(
                    DataAll,
                    xa_obj_a64_label_set(CodeAll, xa_obj_pair_key_set(al_cdr(al_cdr(RtSplit)), #{}))
                )
            ),
            [CodeAll, DataAll, al_car(al_cdr(RtSplit)), Gdefs, al_cdr(al_cdr(RtSplit)), xa_cmod_xcmdbg(Modf)]
    end.

%% Assemble an AArch64 ObjBundle from lowered IR in its own frame so `code-all`/`data-all` die before serialization.
xa_obj_a64_build_bundle(Ir, LibP, LibPfx, Minos, Sdk, Exts, TgtDesc) ->
    Opts = [
        al_cons('lib-p', LibP),
        al_cons('lib-pfx', case is_list(LibPfx) of
            true -> LibPfx;
            false -> ""
        end),
        al_cons(minos, xa_obj_parse_ver(Minos)),
        al_cons(sdk, xa_obj_parse_ver(Sdk)),
        al_cons('bss-lbls', al_nth(4, Ir))
    ],
    Bundle = xa_obj_leaf_attach(
        xa_be_a64_emit_obj_bundle(
            al_nth(0, Ir),
            al_nth(1, Ir),
            al_nth(2, Ir),
            al_nth(3, Ir),
            nil,
            TgtDesc,
            Opts
        ),
        al_nth(0, Ir),
        "aarch64",
        xa_be_leaf_gm_exports(al_nth(3, Ir), LibP, LibPfx)
    ),
    _Xchk = xa_obj_check_exts(xa_obj_b_exts(Bundle), xa_obj_allowed_exts_td(Exts, TgtDesc)),
    Bundle.

%% Emit AArch64 relocatable ELF64 or Apple Mach-O .o bytes from prepared cmod, user lmod, and target options.
% !caps: (!fs-ro !try)
xa_obj_finish_a64(Cmod0, Lmod, TopFn, FnLblMap, DataMap, LibP, LibPfx, Minos, Sdk, Exps, Exts, TgtDesc, NurseryBytes, CheckP) ->
    Ir = xa_obj_a64_build_ir(
        Cmod0,
        Lmod,
        TopFn,
        FnLblMap,
        DataMap,
        LibP,
        LibPfx,
        Minos,
        Exps,
        Exts,
        TgtDesc,
        NurseryBytes,
        CheckP
    ),
    Dctx = al_nth(5, Ir),
    Bundle = xa_obj_a64_build_bundle(Ir, LibP, LibPfx, Minos, Sdk, Exts, TgtDesc),
    Dbg = case ((is_list(TgtDesc) andalso TgtDesc =/= []) andalso (not al_truthy(xa_tgt_wasm_p(TgtDesc)))) of
        true -> al_nth(8, TgtDesc);
        false -> nil
    end,
    case al_truthy(xa_tgt_apple_p(TgtDesc)) of
        true -> Sp = case (Dbg =:= nil orelse Dbg =:= []) of
            true -> [Bundle];
            false -> xa_dwo_split_xdbg_bundle(Bundle)
        end,
        Pb = xa_obj_prune_bss_bundle(al_car(Sp)),
        Obj = xa_obj_leaf_apple_emit(Pb, TgtDesc),
        case (Dbg =:= nil orelse Dbg =:= []) of
            true -> Obj;
            false ->
                Tt = xa_cmod_typtbl(Cmod0),
                Extra = al_vec([
                    al_cdr(Sp),
                    Dctx,
                    xa_cmod_xcmfuns(Cmod0),
                    case (is_list(Tt) andalso Tt =/= []) of
                        true -> al_car(Tt);
                        false -> nil
                    end,
                    xa_obj_b_leaf_unw(Pb)
                ]),
                xa_dwarf_obj_macho_add_ext(Obj, Dbg, al_cons(xa_obj_b_locals(Pb), xa_obj_b_globals(Pb)), Extra)
        end;
        false -> case (Dbg =:= nil orelse Dbg =:= []) of
            true -> xa_obj_elf_emit(Bundle);
            false -> Sp_1 = xa_dwo_split_xdbg_bundle(Bundle),
            Obj_1 = xa_obj_elf_emit(al_car(Sp_1)),
            Tt_1 = xa_cmod_typtbl(Cmod0),
            Extra_1 = al_vec([
                al_cdr(Sp_1),
                Dctx,
                xa_cmod_xcmfuns(Cmod0),
                case (is_list(Tt_1) andalso Tt_1 =/= []) of
                    true -> al_car(Tt_1);
                    false -> nil
                end,
                xa_obj_b_leaf_unw(al_car(Sp_1))
            ]),
            xa_dwarf_obj_add_ext(Obj_1, Dbg, Extra_1)
        end
    end.

%% Find the last '/' index in path string s, or -1 if none.
xa_obj_last_slash_loop(S, I, Last) ->
    case (I >= al_len(S)) of
        true -> Last;
        false ->
            xa_obj_last_slash_loop(
                S,
                al_wrap((I + 1)),
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Return the filename basename component of a POSIX path.
xa_obj_path_basename(P) ->
    Idx = xa_obj_last_slash_loop(P, 0, -1),
    case (Idx < 0) of
        true -> P;
        false -> al_sub(P, al_wrap((Idx + 1)), al_len(P))
    end.

%% Strip trailing underscores from an identifier string for Clang module naming.
xa_obj_strip_trail_us(S) ->
    N = al_len(S),
    case ((N > 0) andalso (al_at(S, al_wrap((N - 1))) =:= 95)) of
        true -> xa_obj_strip_trail_us(al_sub(S, 0, al_wrap((N - 1))));
        false -> S
    end.

%% Sanitize a filename stem into a valid Clang/Swift module identifier.
xa_obj_sanitize_modname_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case (C =:= 46) of
                true -> Acc;
                false -> case (((C >= 65) andalso (C =< 90)) orelse
                    ((C >= 97) andalso (C =< 122)) orelse
                    ((C >= 48) andalso (C =< 57)) orelse
                    (C =:= 95)) of
                    true -> xa_obj_sanitize_modname_loop(S, al_wrap((I + 1)), N, (Acc ++ al_sub(S, I, al_wrap((I + 1)))));
                    false -> xa_obj_sanitize_modname_loop(S, al_wrap((I + 1)), N, (Acc ++ "_"))
                end
            end
    end.

%% Split a POSIX path into its non-empty, non-"." components (acc is the reversed component list so far).
xa_obj_path_comps_loop(P, I, Seg, Acc) ->
    case (I >= al_len(P)) of
        true -> C = al_sub(P, Seg, I),
        lists:reverse(case ((al_len(C) =:= 0) orelse (C =:= ".")) of
    true -> Acc;
    false -> al_cons(C, Acc)
end);
        false -> case (al_at(P, I) =:= 47) of
            true -> C_1 = al_sub(P, Seg, I),
            xa_obj_path_comps_loop(
                P,
                al_wrap((I + 1)),
                al_wrap((I + 1)),
                case ((al_len(C_1) =:= 0) orelse (C_1 =:= ".")) of
                    true -> Acc;
                    false -> al_cons(C_1, Acc)
                end
            );
            false -> xa_obj_path_comps_loop(P, al_wrap((I + 1)), Seg, Acc)
        end
    end.

%% Drop the common leading components of two component lists, returning (rest-a . rest-b).
xa_obj_drop_common(A, B) ->
    case ((is_list(A) andalso A =/= []) andalso
        (is_list(B) andalso B =/= []) andalso
        (al_car(A) =:= al_car(B))) of
        true -> xa_obj_drop_common(al_cdr(A), al_cdr(B));
        false -> al_cons(A, B)
    end.

%% Prepend one "../" per remaining modulemap-directory component onto the header suffix.
xa_obj_dotdot_loop(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_obj_dotdot_loop(al_wrap((N - 1)), ("../" ++ Acc))
    end.

%% Join path components with "/".
xa_obj_join_comps(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false -> case (al_len(Acc) =:= 0) of
            true -> xa_obj_join_comps(al_cdr(Cs), al_car(Cs));
            false -> xa_obj_join_comps(al_cdr(Cs), (Acc ++ ("/" ++ al_car(Cs))))
        end
    end.

%% Return t when string s starts with "/".
xa_obj_abs_path_p(S) ->
    ((al_len(S) > 0) andalso (al_at(S, 0) =:= 47)).

%% Resolve "." and ".." components lexically (".." above the root stays at the root); returns the normalized list.
xa_obj_norm_dots_loop(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Cs) =:= "..") of
            true -> xa_obj_norm_dots_loop(
                al_cdr(Cs),
                case (is_list(Acc) andalso Acc =/= []) of
                    true -> al_cdr(Acc);
                    false -> Acc
                end
            );
            false -> xa_obj_norm_dots_loop(al_cdr(Cs), al_cons(al_car(Cs), Acc))
        end
    end.

%% Absolute normalized component list of path p, joining a relative p onto the absolute cwd first.
xa_obj_abs_comps(P, Cwd) ->
    xa_obj_norm_dots_loop(
        case al_truthy(xa_obj_abs_path_p(P)) of
            true -> xa_obj_path_comps_loop(P, 0, 0, nil);
            false -> xa_append_fast(xa_obj_path_comps_loop(Cwd, 0, 0, nil), xa_obj_path_comps_loop(P, 0, 0, nil))
        end,
        nil
    ).

%% Path of the header as written inside module.modulemap (clang resolves it against the modulemap's directory):
%% both paths are made absolute against cwd and normalized, then the header is referenced relative to the
%% modulemap directory, or by its absolute path when cwd is unknown for a relative input.
xa_obj_modmap_hdr_ref(ModmapPath, HdrPath, Cwd) ->
    CwdOk = case is_list(Cwd) of true -> xa_obj_abs_path_p(Cwd); false -> nil end,
    case ((not al_truthy(CwdOk)) andalso
        (not (al_truthy(xa_obj_abs_path_p(ModmapPath)) andalso al_truthy(xa_obj_abs_path_p(HdrPath))))) of
        true -> HdrPath;
        false ->
            Mm = xa_obj_abs_comps(ModmapPath, Cwd),
            MmDir = case (is_list(Mm) andalso Mm =/= []) of
                true -> lists:reverse(al_cdr(lists:reverse(Mm)));
                false -> nil
            end,
            Hc = xa_obj_abs_comps(HdrPath, Cwd),
            Pr = xa_obj_drop_common(MmDir, Hc),
            case al_pairp(al_cdr(Pr)) of
                true -> xa_obj_dotdot_loop(xa_list_len(al_car(Pr)), xa_obj_join_comps(al_cdr(Pr), ""));
                false -> ("/" ++ xa_obj_join_comps(Hc, ""))
            end
    end.

%% Current working directory for modulemap header references, or nil when getcwd fails (or under the Stage-0 VM).
% !caps: (!fs-ro !try)
xa_obj_safe_cwd() ->
    R = al_try(fun() -> sys_getcwd() end),
    case ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1))) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% Return t when s is a valid Clang/Swift modulemap module identifier (C identifier, non-keyword).
xa_obj_modname_ok_p(S) ->
    xa_ffi_modulemap_name_valid_p(S).

%% Derive the modulemap module name from the header file stem (Foo.h -> Foo), else lib-pfx, else AlienModule.
xa_obj_modmap_name(LibPfx, HdrPath) ->
    B = xa_obj_path_basename(HdrPath),
    S0 = xa_obj_sanitize_modname_loop(B, 0, al_len(B), ""),
    P0 = case is_list(LibPfx) of
        true -> xa_obj_strip_trail_us(LibPfx);
        false -> ""
    end,
    case al_truthy(xa_obj_modname_ok_p(S0)) of
        true -> S0;
        false -> case al_truthy(xa_obj_modname_ok_p(P0)) of
            true -> P0;
            false -> "AlienModule"
        end
    end.

%% End-to-end multi-target object compiler with optional C99 header and Clang/Swift modulemap emission.
% !caps: (!io !fs !exec !try !jit)
xa_compile_air_obj_opts(Forms, TgtDesc, OutObjPath, LibP, LibPfx, HdrPath, ModmapPath, Minos, Sdk, CapsStr, Shk, O2, Contracts, TcMode, NurseryBytes) ->
    xa_compile_air_obj_opts_stash(
        Forms,
        TgtDesc,
        OutObjPath,
        LibP,
        LibPfx,
        HdrPath,
        ModmapPath,
        Minos,
        Sdk,
        CapsStr,
        Shk,
        O2,
        Contracts,
        TcMode,
        NurseryBytes,
        nil
    ).

%% Frontend, AIR-H lowering, and AIR-L optimization stage for object builds; returns only the minimized payload
%% `(cmod0p lmod top-fn fn-lbl-map data-map exps exts)` so `forms` and `hmod` die before target codegen.
% !caps: (!io !fs-ro !try !jit)
xa_obj_prep_lmod(Forms, Td, LibP, Pfx, Minos, Sdk, CapsStr, Shk, O2, Contracts, TcMode, AllowStash) ->
    xa_obj_prep_lmod_fpc(
        Forms,
        Td,
        LibP,
        Pfx,
        Minos,
        Sdk,
        CapsStr,
        Shk,
        O2,
        Contracts,
        TcMode,
        AllowStash,
        nil
    ).

%% Collect `xa-air-par-lower-chunk` results into `(funcs . data)`, propagating the first worker error in LPT bucket order if any.
% local
% -spec xa_obj_collect_lower_res(any(), integer(), integer(), any(), any()) -> any().
xa_obj_collect_lower_res(ResVec, I, N, FaccRev, DaccRev) ->
    case (I >= N) of
        true -> xa_air_ok(al_cons(lists:reverse(FaccRev), lists:reverse(DaccRev)));
        false ->
            Cr = al_at(ResVec, I),
            case al_truthy(xa_air_err_p(Cr)) of
                true -> Cr;
                false ->
                    Pl = al_cdr(Cr),
                    xa_obj_collect_lower_res(
                        ResVec,
                        al_wrap((I + 1)),
                        N,
                        xa_rev_prepend(al_car(Pl), FaccRev),
                        xa_rev_prepend(al_cdr(Pl), DaccRev)
                    )
            end
    end.

%% Lower `cmod` to AIR-H using deterministic LPT `pmap-vec` when `>= 64` defs and no FFI callbacks.
% local
xa_obj_lower_cmod_par(Cmod, TopFn) ->
    case (xa_list_len(xa_cmod_xcmfunord(Cmod)) < 64) of
        true -> xa_air_l_lower_mod_cmod_opts(Cmod, TopFn, ["module", true, nil]);
        false ->
            CbMap = xa_ffi_collect_callback_map(Cmod),
            HasCb = ((not (CbMap =:= nil orelse CbMap =:= [])) andalso (al_len(CbMap) > 0)),
            case al_truthy(HasCb) of
                true -> xa_air_l_lower_mod_cmod_opts(Cmod, TopFn, ["module", true, nil]);
                false ->
                    Tfn = case (TopFn =:= nil orelse TopFn =:= []) of
                        true -> "xa_main";
                        false -> case (is_list(TopFn) andalso (al_len(TopFn) > 0)) of
                            true -> TopFn;
                            false -> Ts = xa_air_ident_str(TopFn),
                            case is_list(Ts) of
                                true -> Ts;
                                false -> "xa_main"
                            end
                        end
                    end,
                    Sr = xa_air_l_scan_cmod(Cmod, Tfn, nil),
                    case al_truthy(xa_air_err_p(Sr)) of
                        true -> Sr;
                        false ->
                            Sigs = al_nth(0, al_cdr(Sr)),
                            Defs = al_nth(1, al_cdr(Sr)),
                            N = xa_list_len(Defs),
                            PureClo = xa_air_l_cmod_pure_clo_p(Cmod, true),
                            HasExt = xa_air_l_has_extern_c_sigs_p(Sigs),
                            Mr = case (N < 64) of
                                true -> xa_air_par_lower_chunk([0, Defs, Sigs, Tfn, PureClo]);
                                false ->
                                    Chunks = xa_air_lpt_partition(xa_air_weight_defs_loop(Defs, nil), xa_air_choose_nchunks(N, nil)),
                                    Tasks = xa_air_mk_lower_tasks(Chunks, 0, Sigs, Tfn, PureClo, nil),
                                    xa_obj_collect_lower_res(pmap_vec('xa-air-par-lower-chunk', Tasks), 0, al_len(Tasks), nil, nil)
                            end,
                            case al_truthy(xa_air_err_p(Mr)) of
                                true -> Mr;
                                false ->
                                    Fns0 = al_car(al_cdr(Mr)),
                                    Fns = xa_air_l_tag_mod_locals(xa_air_l_fix_effects_opts(Fns0, nil), Cmod, Tfn, CbMap),
                                    Mattrs = ["target-independent"],
                                    xa_air_ok(xa_air_mk_mod("module", al_cdr(al_cdr(Mr)), Fns, Mattrs))
                            end
                    end
            end
    end.

%% `xa-obj-prep-lmod` with explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for `--` CLI fallback).
% !caps: (!io !fs-ro !try !jit)
xa_obj_prep_lmod_fpc(Forms, Td, LibP, Pfx, Minos, Sdk, CapsStr, Shk, O2, Contracts, TcMode, AllowStash, FpContract) ->
    FsP = ((is_list(O2) andalso O2 =/= []) andalso (al_car(O2) =:= fs)),
    O2Real = case al_truthy(FsP) of
        true -> al_cdr(O2);
        false -> O2
    end,
    O0P = (O2Real =:= o0),
    MtOpts = xa_mt_opts_mk_cli(Td, true, LibP, Pfx, Minos, Sdk, xa_be_a64_cli_lse_p()),
    Cmod0a = xa_xao_cmod_fp_contract_mode(
        xa_air_prep_cmod_mt_stash(
            Forms,
            CapsStr,
            Shk,
            case al_truthy(O0P) of
                true -> nil;
                false -> O2Real
            end,
            Contracts,
            TcMode,
            MtOpts,
            AllowStash
        ),
        FpContract
    ),
    Wdbg = case (al_truthy(xa_tgt_wasm_p(Td)) andalso (not al_null(al_nth(8, Td)))) of
        true -> maps:get("dbg", al_nth(8, Td), nil);
        false -> nil
    end,
    Odbg = case ((is_list(Td) andalso Td =/= []) andalso (not al_truthy(xa_tgt_wasm_p(Td)))) of
        true -> al_nth(8, Td);
        false -> nil
    end,
    Dctx = case (not (Wdbg =:= nil orelse Wdbg =:= [])) of
        true -> xa_dws_ctx(al_nth(1, Wdbg));
        false -> case ((is_list(Odbg) andalso Odbg =/= []) andalso (xa_list_len(Odbg) > 5)) of
            true -> al_nth(5, Odbg);
            false -> nil
        end
    end,
    Cmod0 = case (Dctx =:= nil orelse Dctx =:= []) of
        true -> Cmod0a;
        false -> xa_cmod_upd(Cmod0a, ':dbg', Dctx)
    end,
    Ffi = xa_cmod_ffi(Cmod0),
    Exts = case (is_list(Ffi) andalso Ffi =/= []) of
        true -> al_car(Ffi);
        false -> nil
    end,
    Exps = case (is_list(Ffi) andalso Ffi =/= []) of
        true -> al_cdr(Ffi);
        false -> nil
    end,
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Lr = xa_obj_lower_cmod_par(Cmod0, TopFn),
    Hmod0 = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    Hmod1 = case al_truthy(xa_obj_wasm_no_simd_p(Td)) of
        true -> xa_obj_no_loop_vec_mod(Hmod0);
        false -> Hmod0
    end,
    Hmod2 = case al_truthy(xa_obj_wasm_compact_p(Td)) of
        true -> xa_obj_add_fn_attr_mod(Hmod1, "wasm-compact");
        false -> Hmod1
    end,
    Hmod2b = case al_truthy(xa_tgt_wasm_p(Td)) of
        true -> xa_obj_add_fn_attr_mod(Hmod2, "tgt-wasm");
        false -> case al_truthy(xa_tgt_a64_p(Td)) of
            true -> xa_obj_add_fn_attr_mod(Hmod2, "tgt-a64");
            false -> Hmod2
        end
    end,
    Hmod3 = case (O2Real =:= size) of
        true -> xa_obj_add_fn_attr_mod(Hmod2b, "opt-size");
        false -> Hmod2b
    end,
    Hmod4 = case al_truthy(O0P) of
        true ->
            xa_air_mk_mod(
                xa_air_mod_name(Hmod3),
                xa_air_mod_data(Hmod3),
                xa_air_mod_funcs(Hmod3),
                al_cons("opt-o0", xa_air_mod_attrs(Hmod3))
            );
        false -> Hmod3
    end,
    Hmod = case al_truthy(FsP) of
        true ->
            xa_air_mk_mod(
                xa_air_mod_name(Hmod4),
                xa_air_mod_data(Hmod4),
                xa_air_mod_funcs(Hmod4),
                al_cons("freestanding", xa_air_mod_attrs(Hmod4))
            );
        false -> Hmod4
    end,
    ModData = xa_air_mod_data(Hmod),
    DataMap = xa_air_build_data_map_loop(ModData, #{}),
    Lmod0 = xa_air_opt_compile_hmod(O0P, Hmod),
    Lmod = case al_truthy(xa_tgt_wasm_p(Td)) of
        true -> xa_obj_wasm_unspec_print_mod(Lmod0);
        false -> Lmod0
    end,
    Lfuncs = xa_air_mod_funcs(Lmod),
    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs, FnLblMap0, 0),
    LamDacc = xa_air_emit_lam_clos_loop(Lfuncs, FnLblMap, TopFn, xa_cmod_xcmfuns(Cmod0), xa_cmod_xcmdata(Cmod0)),
    Cmod0b = xa_cmod_upd(Cmod0, ':data', LamDacc),
    Cmod0p = xa_air_preintern_data_loop(ModData, Cmod0b),
    [Cmod0p, Lmod, TopFn, FnLblMap, DataMap, Exps, Exts].

%% Rewrite `rt_b_print_str` / `rt_b_print_err_str` calls back to `rt_b_print` / `rt_b_print_err` for wasm32
%% so `xa-be-wasm-spec-print-mod` applies its inline Wasm string-print specialization.
% local
xa_obj_wasm_unspec_name(Nm) ->
    case (Nm =:= "rt_b_print_str") of
        true -> "rt_b_print";
        false -> case (Nm =:= "rt_b_print_err_str") of
            true -> "rt_b_print_err";
            false -> nil
        end
    end.

%% Rewrite `call.rt` instructions `i..n-1` in block instruction vector `insts` for `xa-obj-wasm-unspec-print-mod`.
% local
xa_obj_wasm_unspec_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Rep = case ((Op =:= "call.rt") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> xa_obj_wasm_unspec_name(al_str(xa_air_v_op_arg1(al_car(Args))));
                false -> nil
            end,
            xa_obj_wasm_unspec_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                al_cons(case (Rep =:= nil orelse Rep =:= []) of
                    true -> Ins;
                    false ->
                        xa_air_mk_inst(
                            xa_air_inst_dsts(Ins),
                            Op,
                            al_cons(['imm-sym', Rep], al_cdr(Args)),
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        )
                end, Acc)
            )
    end.

%% Rewrite `tailcall.rt` terminators and block instructions `bi..nb-1` in `blks` for `xa-obj-wasm-unspec-print-mod`.
% local
xa_obj_wasm_unspec_blks(Blks, Bi, Nb, Acc) ->
    case (Bi >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            T0 = xa_air_blk_term(B),
            Top = case (T0 =:= nil orelse T0 =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(T0))
            end,
            Targs = case (T0 =:= nil orelse T0 =:= []) of
                true -> nil;
                false -> xa_air_term_args(T0)
            end,
            Trep = case ((Top =:= "tailcall.rt") andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym')) of
                true -> xa_obj_wasm_unspec_name(al_str(xa_air_v_op_arg1(al_car(Targs))));
                false -> nil
            end,
            T1 = case (Trep =:= nil orelse Trep =:= []) of
                true -> T0;
                false ->
                    xa_air_mk_term(
                        Top,
                        al_cons(['imm-sym', Trep], al_cdr(Targs)),
                        xa_air_term_src(T0),
                        xa_air_term_attrs(T0)
                    )
            end,
            xa_obj_wasm_unspec_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(B),
                    xa_air_blk_name(B),
                    xa_air_blk_params(B),
                    xa_obj_wasm_unspec_insts(Insts, 0, xa_air_v_ninsts(Insts), nil),
                    T1,
                    xa_air_blk_attrs(B)
                ), Acc)
            )
    end.

%% Apply `xa-obj-wasm-unspec-blks` across all functions in `fns`.
% local
xa_obj_wasm_unspec_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fns),
            Blks = xa_air_fn_blocks(F),
            xa_obj_wasm_unspec_fns(
                al_cdr(Fns),
                al_cons(xa_air_mk_fn(
                    xa_air_fn_name(F),
                    xa_air_fn_params(F),
                    xa_air_fn_rets(F),
                    xa_air_fn_effects(F),
                    xa_air_fn_caps(F),
                    xa_obj_wasm_unspec_blks(Blks, 0, xa_air_v_nblks(Blks), nil),
                    xa_air_fn_valtbl(F),
                    xa_air_fn_valord(F),
                    xa_air_fn_blkidx(F),
                    xa_air_fn_attrs(F)
                ), Acc)
            )
    end.

%% Restore `rt_b_print`/`rt_b_print_err` names in lowered `lmod` for wasm32 so Wasm diet specializes them inline.
% local
xa_obj_wasm_unspec_print_mod(Lmod) ->
    xa_air_mk_mod(
        xa_air_mod_name(Lmod),
        xa_air_mod_data(Lmod),
        xa_obj_wasm_unspec_fns(xa_air_mod_funcs(Lmod), nil),
        xa_air_mod_attrs(Lmod)
    ).

%% True when a wasm32 descriptor carries --wasm-no-simd (or the --wasm-embedded preset) in its slot-8 option map.
xa_obj_wasm_no_simd_p(Td) ->
    Wo = al_nth(8, Td),
    case (not (Wo =:= nil orelse Wo =:= [])) of
        true ->
            case al_truthy(xa_tgt_wasm_p(Td)) of
                true ->
                    (not al_null(maps:get("no-simd", Wo, nil)));
                false -> nil
            end;
        false -> nil
    end.

%% True when a wasm32 descriptor carries --wasm-compact in its slot-8 option map.
xa_obj_wasm_compact_p(Td) ->
    Wo = al_nth(8, Td),
    case (not (Wo =:= nil orelse Wo =:= [])) of
        true ->
            case al_truthy(xa_tgt_wasm_p(Td)) of
                true ->
                    (not al_null(maps:get("compact", Wo, nil)));
                false -> nil
            end;
        false -> nil
    end.

%% Prepend function attribute `attr` onto every user function of `hmod` (preserving order).
xa_obj_add_fn_attr_mod(Hmod, Attr) ->
    xa_air_mk_mod(
        xa_air_mod_name(Hmod),
        xa_air_mod_data(Hmod),
        xa_obj_add_fn_attr_fns(xa_air_mod_funcs(Hmod), Attr, nil),
        xa_air_mod_attrs(Hmod)
    ).

%% `xa-obj-add-fn-attr-mod` over a function list, preserving order.
xa_obj_add_fn_attr_fns(Fns, Attr, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fns),
            xa_obj_add_fn_attr_fns(
                al_cdr(Fns),
                Attr,
                al_cons(xa_air_mk_fn(
                    xa_air_fn_name(F),
                    xa_air_fn_params(F),
                    xa_air_fn_rets(F),
                    xa_air_fn_effects(F),
                    xa_air_fn_caps(F),
                    xa_air_fn_blocks(F),
                    xa_air_fn_valtbl(F),
                    xa_air_fn_valord(F),
                    xa_air_fn_blkidx(F),
                    al_cons(Attr, xa_air_fn_attrs(F))
                ), Acc)
            )
    end.

%% Mark every user function `no-loop-vec` (the attribute of a `'no-vec` definition), so the AIR-L loop vectorizer
%% keeps --wasm-no-simd loops scalar instead of emitting v.* ops the backend would reject.
xa_obj_no_loop_vec_mod(Hmod) ->
    xa_air_mk_mod(
        xa_air_mod_name(Hmod),
        xa_air_mod_data(Hmod),
        xa_obj_no_loop_vec_fns(xa_air_mod_funcs(Hmod), nil),
        xa_air_mod_attrs(Hmod)
    ).

%% xa-obj-no-loop-vec-mod over a function list, preserving order.
xa_obj_no_loop_vec_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fns),
            xa_obj_no_loop_vec_fns(
                al_cdr(Fns),
                al_cons(xa_air_mk_fn(
                    xa_air_fn_name(F),
                    xa_air_fn_params(F),
                    xa_air_fn_rets(F),
                    xa_air_fn_effects(F),
                    xa_air_fn_caps(F),
                    xa_air_fn_blocks(F),
                    xa_air_fn_valtbl(F),
                    xa_air_fn_valord(F),
                    xa_air_fn_blkidx(F),
                    al_cons("no-loop-vec", xa_air_fn_attrs(F))
                ), Acc)
            )
    end.

%% Test hook (`--call xa-obj-wasm-nosimd-check-cli -- IN.air`): compile every function of the AIR-L module in IN.air
%% with the wasm32 backend under --wasm-no-simd, so an explicit SIMD op or a v128 value must fail closed.
% !caps: (!io !fs-ro)
xa_obj_wasm_nosimd_check_cli() ->
    Pr = xa_air_parse_mod(al_car(xa_std_parse_lisp(read_file(al_car(xa_obj_cli_after_dd(sys_argv())))))),
    M = case al_truthy(xa_air_err_p(Pr)) of
        true -> error(al_cdr(Pr));
        false -> al_cdr(Pr)
    end,
    Mc = al_put(al_put(al_put(#{}, "nogc", #{}), "fns", #{}), "wo", al_put(#{}, "no-simd", true)),
    xa_be_wasm_compile_fns(xa_air_mod_funcs(M), nil, nil, true, Mc, nil),
    print("wasm32 --wasm-no-simd: compiled without SIMD"),
    0.

%% Dispatch object backend emission by ISA in tail position so `prep` drops before serialization completes.
% !caps: (!fs-ro !exec !try)
xa_obj_finish_isa(Prep, Td, LibP, Pfx, Minos, Sdk, NurseryBytes, CheckP, Shk) ->
    Isa = xa_tgt_isa(Td),
    case (Isa =:= "x86-64") of
        true -> xa_obj_finish_x64(
            al_nth(0, Prep),
            al_nth(1, Prep),
            al_nth(2, Prep),
            al_nth(3, Prep),
            al_nth(4, Prep),
            LibP,
            Pfx,
            al_nth(5, Prep),
            al_nth(6, Prep),
            Td,
            NurseryBytes,
            CheckP
        );
        false -> case (Isa =:= "aarch64") of
            true -> xa_obj_finish_a64(
                al_nth(0, Prep),
                al_nth(1, Prep),
                al_nth(2, Prep),
                al_nth(3, Prep),
                al_nth(4, Prep),
                LibP,
                Pfx,
                Minos,
                Sdk,
                al_nth(5, Prep),
                al_nth(6, Prep),
                Td,
                NurseryBytes,
                CheckP
            );
            false -> case (Isa =:= "wasm32") of
                true -> xa_be_wasm_compile_mod_opts_v(
                    al_nth(0, Prep),
                    al_nth(1, Prep),
                    al_nth(2, Prep),
                    al_nth(3, Prep),
                    al_nth(4, Prep),
                    LibP,
                    Pfx,
                    al_nth(5, Prep),
                    al_nth(6, Prep),
                    Td,
                    NurseryBytes,
                    Shk,
                    CheckP
                );
                false -> error(("xa-compile-air-obj: unsupported target ISA: " ++ al_str(Isa)))
            end
        end
    end.

%% `xa-compile-air-obj-opts` with `allow-stash` (`--eval-host`): admits the host actor stash ops for the trusted
%% evaluator, the object-build twin of `xa-compile-air-m4b-elf-eval` (native macOS `build/alien-eval`).
% !caps: (!io !fs !exec !try !jit)
xa_compile_air_obj_opts_stash(Forms, TgtDesc, OutObjPath, LibP, LibPfx, HdrPath, ModmapPath, Minos, Sdk, CapsStr, Shk, O2, Contracts, TcMode, NurseryBytes, AllowStash) ->
    xa_compile_air_obj_opts_ir(
        Forms,
        TgtDesc,
        OutObjPath,
        LibP,
        LibPfx,
        HdrPath,
        ModmapPath,
        Minos,
        Sdk,
        CapsStr,
        Shk,
        O2,
        Contracts,
        TcMode,
        NurseryBytes,
        AllowStash,
        nil
    ).

%% Materialize and verify user AIR before dispatching to the checked native object backend.
% !caps: (!io !fs !exec !try !jit)
xa_compile_air_obj_opts_ir(Forms, TgtDesc, OutObjPath, LibP, LibPfx, HdrPath, ModmapPath, Minos, Sdk, CapsStr, Shk, O2, Contracts, TcMode, NurseryBytes, AllowStash, CheckP) ->
    xa_compile_air_obj_opts_ir_fpc(
        Forms,
        TgtDesc,
        OutObjPath,
        LibP,
        LibPfx,
        HdrPath,
        ModmapPath,
        Minos,
        Sdk,
        CapsStr,
        Shk,
        O2,
        Contracts,
        TcMode,
        NurseryBytes,
        AllowStash,
        CheckP,
        nil
    ).

%% Fail closed when an object, header, or modulemap output path already exists as a symlink, FIFO, directory, or device.
% local
% !caps: (!fs-ro !try)
xa_obj_check_out_path_safe(Path, Label) ->
    R = al_try(fun() -> sys_lstat(Path) end),
    case ((al_at(R, 0) =:= ok) andalso
        al_pairp(al_at(R, 1)) andalso
        (not ((al_nth(2, al_at(R, 1)) band 61440) =:= 32768))) of
        true -> error(("Security error: refusing symlink or non-regular " ++ (Label ++ (" path: " ++ Path))));
        false -> true
    end.

%% `xa-compile-air-obj-opts-ir` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil`).
% !caps: (!io !fs !exec !try !jit)
xa_compile_air_obj_opts_ir_fpc(Forms, TgtDesc, OutObjPath, LibP, LibPfx, HdrPath, ModmapPath, Minos, Sdk, CapsStr, Shk, O2, Contracts, TcMode, NurseryBytes, AllowStash, CheckP, FpContract) ->
    Td = case is_list(TgtDesc) of
        true -> xa_tgt_lookup(TgtDesc);
        false -> TgtDesc
    end,
    _Tchk = case (Td =:= nil orelse Td =:= []) of
        true -> error(("Target error: unknown target: " ++ al_str(TgtDesc)));
        false -> true
    end,
    _Ichk = case (al_truthy(xa_tgt_ios_p(Td)) andalso (not al_truthy(LibP))) of
        true -> error(("Target error: " ++ (xa_tgt_name(Td) ++ " requires --lib (iOS targets are library-only)")));
        false -> true
    end,
    HasHdr = (is_list(HdrPath) andalso (al_len(HdrPath) > 0)),
    HasMm = (is_list(ModmapPath) andalso (al_len(ModmapPath) > 0)),
    _Mchk = case (al_truthy(HasMm) andalso (not al_truthy(HasHdr))) of
        true -> error("Target error: --emit-modulemap requires --emit-header <path>");
        false -> true
    end,
    Pfx = case is_list(LibPfx) of
        true -> LibPfx;
        false -> ""
    end,
    Prep = xa_obj_prep_lmod_fpc(
        Forms,
        Td,
        LibP,
        Pfx,
        Minos,
        Sdk,
        CapsStr,
        Shk,
        O2,
        Contracts,
        TcMode,
        AllowStash,
        FpContract
    ),
    Ffi = case al_truthy(HasHdr) of
        true -> al_cons(al_nth(5, Prep), al_nth(6, Prep));
        false -> nil
    end,
    FsP = xa_air_v_has_attr_p(xa_air_mod_attrs(al_nth(1, Prep)), "freestanding"),
    HasEb = case al_truthy(xa_ffi_tgt_has_eb_host_p(Td)) of true -> (not al_truthy(FsP)); false -> nil end,
    _Verify = case al_truthy(CheckP) of
        true -> xa_air_m4b_verify_user(al_nth(1, Prep));
        false -> true
    end,
    ObjBytes = xa_obj_finish_isa(Prep, Td, LibP, Pfx, Minos, Sdk, NurseryBytes, CheckP, Shk),
    HdrText = case al_truthy(HasHdr) of
        true -> xa_ffi_emit_header_for_tgt_opts(al_car(Ffi), al_cdr(Ffi), Pfx, Td, HasEb);
        false -> nil
    end,
    MmText = case al_truthy(HasMm) of
        true ->
            xa_ffi_emit_modulemap(
                xa_obj_modmap_name(Pfx, HdrPath),
                xa_obj_modmap_hdr_ref(ModmapPath, HdrPath, xa_obj_safe_cwd())
            );
        false -> nil
    end,
    case al_truthy(HasHdr) of
        true -> xa_obj_check_out_path_safe(HdrPath, "--emit-header");
        false -> true
    end,
    case al_truthy(HasMm) of
        true -> xa_obj_check_out_path_safe(ModmapPath, "--emit-modulemap");
        false -> true
    end,
    xa_obj_check_out_path_safe(OutObjPath, "--out-obj"),
    case al_truthy(HasHdr) of
        true -> write_file(HdrPath, HdrText);
        false -> nil
    end,
    case al_truthy(HasMm) of
        true -> write_file(ModmapPath, MmText);
        false -> nil
    end,
    xa_obj_write_file(OutObjPath, ObjBytes),
    OutObjPath.

%% End-to-end multi-target object compiler: frontend -> FFI validation -> optional C99 header -> AIR-L -> live RT -> .o/.obj/.wasm.
% !caps: (!io !fs !exec !try !jit)
xa_compile_air_obj(Forms, TgtDesc, OutObjPath, LibP, LibPfx, HdrPath, Minos, Sdk, CapsStr, Shk, O2, Contracts, TcMode) ->
    xa_compile_air_obj_opts(
        Forms,
        TgtDesc,
        OutObjPath,
        LibP,
        LibPfx,
        HdrPath,
        nil,
        Minos,
        Sdk,
        CapsStr,
        Shk,
        O2,
        Contracts,
        TcMode,
        4194304
    ).

%% Skip argv tokens up to and including the first "--" delimiter.
xa_obj_cli_after_dd(Av) ->
    case (Av =:= nil orelse Av =:= []) of
        true -> nil;
        false -> case (al_car(Av) =:= "--") of
            true -> al_cdr(Av);
            false -> xa_obj_cli_after_dd(al_cdr(Av))
        end
    end.

%% Match the ELF/XAO verification flag only in the first slot after the real option delimiter.
% local
xa_cli_verify_ir_loop(Av) ->
    case (Av =:= nil orelse Av =:= []) of
        true -> nil;
        false ->
            A = al_car(Av),
            Rest = al_cdr(Av),
            case (A =:= "--") of
                true -> ((is_list(Rest) andalso Rest =/= []) andalso (al_car(Rest) =:= "--verify-ir"));
                false -> case al_truthy(xa_cli_val_flag_p(A)) of
                    true -> case (is_list(Rest) andalso Rest =/= []) of
                        true -> xa_cli_verify_ir_loop(al_cdr(Rest));
                        false -> nil
                    end;
                    false -> xa_cli_verify_ir_loop(Rest)
                end
            end
    end.

%% Read the opt-in driver flag, returning nil in Stage-0 where sys-argv is unavailable.
%% Also serves as the CLI capability probe, so older compilers cannot silently skip verification.
% !caps: (!io !try)
xa_cli_verify_ir_p() ->
    R = al_try(fun() -> sys_argv() end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> xa_cli_verify_ir_loop(al_cdr(al_at(R, 1)));
        false -> nil
    end.

%% Split a newline-delimited manifest string into trimmed non-empty file path lines.
xa_obj_split_lines_loop(S, I, N, Cur, Acc) ->
    case (I >= N) of
        true ->
            lists:reverse(case (al_len(Cur) > 0) of
    true -> al_cons(Cur, Acc);
    false -> Acc
end);
        false ->
            C = al_at(S, I),
            case ((C =:= 10) orelse (C =:= 13)) of
                true -> xa_obj_split_lines_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    "",
                    case (al_len(Cur) > 0) of
                        true -> al_cons(Cur, Acc);
                        false -> Acc
                    end
                );
                false -> xa_obj_split_lines_loop(S, al_wrap((I + 1)), N, (Cur ++ al_sub(S, I, al_wrap((I + 1)))), Acc)
            end
    end.

%% Parse all .aln source files listed in paths and concatenate their S-expression forms in order.
% !caps: !fs-ro
xa_obj_read_forms_loop(Paths, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Src = read_file(al_car(Paths)),
            Fs = xa_std_parse_lisp(Src),
            xa_obj_read_forms_loop(al_cdr(Paths), xa_rev_prepend(Fs, Acc))
    end.

%% Parse --call xa-compile-air-obj-cli -- ... argv into an options map (accepts nil opts as an empty map).
xa_obj_cli_parse(Av, Opts) ->
    Opts_1 = case (Opts =:= nil orelse Opts =:= []) of
        true -> #{};
        false -> Opts
    end,
    case (Av =:= nil orelse Av =:= []) of
        true -> Opts_1;
        false ->
            A = al_car(Av),
            Rest = al_cdr(Av),
            case (A =:= "--target") of
                true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "target", al_car(Rest)));
                false -> case (A =:= "--out-obj") of
                    true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "out-obj", al_car(Rest)));
                    false -> case (A =:= "--gc-size") of
                        true -> case (Rest =:= nil orelse Rest =:= []) of
                            true -> error("xa-compile-air-obj-cli: missing --gc-size value");
                            false -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "gc-size", al_car(Rest)))
                        end;
                        false -> case (A =:= "--lib") of
                            true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "lib", true));
                            false -> case (A =:= "--freestanding") of
                                true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "freestanding", true));
                                false -> case (A =:= "--lib-prefix") of
                                    true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "lib-prefix", al_car(Rest)));
                                    false -> case (A =:= "--lib-tc") of
                                        true -> V = case (Rest =:= nil orelse Rest =:= []) of
                                            true -> "";
                                            false -> al_car(Rest)
                                        end,
                                        case ((V =:= "gs") orelse (V =:= "r15")) of
                                            true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "lib-tc", V));
                                            false -> error(("xa-compile-air-obj-cli: invalid --lib-tc value: " ++ V ++ " (expected gs or r15)"))
                                        end;
                                        false -> case ((al_len(A) > 9) andalso (al_sub(A, 0, 9) =:= "--lib-tc=")) of
                                            true -> V_1 = al_sub(A, 9, al_len(A)),
                                            case ((V_1 =:= "gs") orelse (V_1 =:= "r15")) of
                                                true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "lib-tc", V_1));
                                                false -> error(("xa-compile-air-obj-cli: invalid --lib-tc value: " ++ V_1 ++ " (expected gs or r15)"))
                                            end;
                                            false -> case (A =:= "--emit-header") of
                                                true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "emit-header", al_car(Rest)));
                                                false -> case (A =:= "--emit-modulemap") of
                                                    true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "emit-modulemap", al_car(Rest)));
                                                    false -> case (A =:= "--minos") of
                                                        true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "minos", al_car(Rest)));
                                                        false -> case (A =:= "--sdk-version") of
                                                            true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "sdk-version", al_car(Rest)));
                                                            false -> case (A =:= "-O0") of
                                                                true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "o2", o0));
                                                                false -> case (A =:= "-O1") of
                                                                    true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "o2", nil));
                                                                    false -> case (A =:= "-O2") of
                                                                        true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "o2", true));
                                                                        false -> case (A =:= "-Os") of
                                                                            true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "o2", size));
                                                                            false -> case (A =:= "--caps") of
                                                                                true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "caps", al_car(Rest)));
                                                                                false -> case (A =:= "--no-typecheck") of
                                                                                    true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "tc", true));
                                                                                    false -> case (A =:= "--strict-types") of
                                                                                        true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "tc", strict));
                                                                                        false -> case (A =:= "--strict-c-abi") of
                                                                                            true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "strict-c-abi", true));
                                                                                            false -> case (A =:= "--win64-leaf-tier2") of
                                                                                                true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "win64-leaf-tier2", true));
                                                                                                false -> case (A =:= "--shake") of
                                                                                                    true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "shake", true));
                                                                                                    false -> case (A =:= "--no-shake") of
                                                                                                        true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "shake", nil));
                                                                                                        false -> case (A =:= "--check-contracts") of
                                                                                                            true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "contracts", true));
                                                                                                            false -> case (A =:= "--verify-ir") of
                                                                                                                true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "verify-ir", true));
                                                                                                                false -> case ((A =:= "--fp-contract=fast") orelse (A =:= "--fp-contract=off")) of
                                                                                                                    true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "fp-contract", al_sub(A, 14, al_len(A))));
                                                                                                                    false -> case (A =:= "--eval-host") of
                                                                                                                        true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "eval-host", true));
                                                                                                                        false -> case ((A =:= "--a64-lse") orelse (A =:= "--no-a64-lse")) of
                                                                                                                            true -> xa_obj_cli_parse(Rest, al_put(Opts_1, "a64-lse", (A =:= "--a64-lse")));
                                                                                                                            false -> case ((A =:= "--a64-dotprod") orelse (A =:= "--no-a64-dotprod")) of
                                                                                                                                true -> xa_obj_cli_parse(Rest, Opts_1);
                                                                                                                                false -> case (A =:= "--file") of
                                                                                                                                    true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "file", al_car(Rest)));
                                                                                                                                    false -> case (A =:= "--aln-manifest") of
                                                                                                                                        true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "manifest", al_car(Rest)));
                                                                                                                                        false -> case (A =:= "--mod-cache") of
                                                                                                                                            true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "mod-cache", al_car(Rest)));
                                                                                                                                            false -> case (A =:= "--mod-cache-comp-fp") of
                                                                                                                                                true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts_1, "mod-cache-comp-fp", al_car(Rest)));
                                                                                                                                                false -> case ((al_len(A) > 7) andalso (al_sub(A, 0, 7) =:= "--wasm-")) of
                                                                                                                                                    true -> xa_obj_cli_wasm_opt(A, Rest, Opts_1);
                                                                                                                                                    false -> xa_dwarf_obj_cli_opt(A, Rest, Opts_1)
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

%% Return the value of option `k` parsed by `xa-obj-cli-parse` over argv list `av`.
xa_obj_cli_parse_get(Av, K) ->
    maps:get(K, xa_obj_cli_parse(Av, nil), nil).

%% Parse a plain decimal wasm32 page count in 1..65536, failing closed on any non-digit or out-of-range value.
xa_obj_cli_wasm_pages(Raw, Flag) ->
    N = case ((al_len(Raw) =:= 0) orelse (al_len(Raw) > 5) orelse (not (string_find(Raw, ":", 0) =:= -1))) of
        true -> nil;
        false -> xa_parse_uint_until((Raw ++ ":"), 0, al_wrap((al_len(Raw) + 1)), 58, 0, nil)
    end,
    case ((N =:= nil orelse N =:= []) orelse (N < 1) orelse (N > 65536)) of
        true -> error((Flag ++ " expects a page count from 1 to 65536, got: " ++ Raw));
        false -> N
    end.

%% Parse a decimal KiB stack size in 128..16384 for `--wasm-stack-size`.
xa_obj_cli_wasm_stack_kib(Raw, Flag) ->
    N = case ((al_len(Raw) =:= 0) orelse (al_len(Raw) > 10) orelse (not (string_find(Raw, ":", 0) =:= -1))) of
        true -> nil;
        false -> xa_parse_uint_until((Raw ++ ":"), 0, al_wrap((al_len(Raw) + 1)), 58, 0, nil)
    end,
    case ((N =:= nil orelse N =:= []) orelse (N < 128) orelse (N > 16384)) of
        true -> error((Flag ++ " expects a KiB stack size from 128 to 16384, got: " ++ Raw));
        false -> N
    end.

%% Parse one opt-in wasm32 flag into the "wasm" option map: --wasm-no-eh, --wasm-no-simd, --wasm-no-tail-call,
%% --wasm-compact, --wasm-strip, --wasm-import-memory, --wasm-min-pages <1..65536>, --wasm-max-pages <1..65536>,
%% --wasm-stack-size <128..16384>, and the --wasm-embedded preset (all five embedded flags, minimal pages unless set).
xa_obj_cli_wasm_opt(A, Rest, Opts) ->
    Wo = begin
        M = maps:get("wasm", Opts, nil),
        case (M =:= nil orelse M =:= []) of
            true -> #{};
            false -> M
        end
    end,
    K = al_sub(A, 7, al_len(A)),
    case ((K =:= "min-pages") orelse (K =:= "max-pages")) of
        true -> Raw = case (Rest =:= nil orelse Rest =:= []) of
            true -> "";
            false -> al_car(Rest)
        end,
        N = xa_obj_cli_wasm_pages(Raw, A),
        xa_obj_cli_parse(al_cdr(Rest), al_put(Opts, "wasm", al_put(Wo, K, N)));
        false -> case (K =:= "stack-size") of
            true -> Raw_1 = case (Rest =:= nil orelse Rest =:= []) of
                true -> "";
                false -> al_car(Rest)
            end,
            N_1 = xa_obj_cli_wasm_stack_kib(Raw_1, A),
            xa_obj_cli_parse(al_cdr(Rest), al_put(Opts, "wasm", al_put(Wo, "stack-kib", N_1)));
            false -> case (K =:= "embedded") of
                true -> xa_obj_cli_parse(
                    Rest,
                    al_put(Opts, "wasm", al_put(al_put(al_put(al_put(al_put(al_put(Wo, "min-pages", begin
                        N_2 = maps:get("min-pages", Wo, nil),
                        case (N_2 =:= nil orelse N_2 =:= []) of
                            true -> 1;
                            false -> N_2
                        end
                    end), "no-eh", true), "no-simd", true), "no-tail-call", true), "compact", true), "strip", true))
                );
                false -> case ((K =:= "no-eh") orelse
                    (K =:= "no-simd") orelse
                    (K =:= "no-tail-call") orelse
                    (K =:= "compact") orelse
                    (K =:= "strip") orelse
                    (K =:= "import-memory")) of
                    true -> xa_obj_cli_parse(Rest, al_put(Opts, "wasm", al_put(Wo, K, true)));
                    false -> error(("xa-compile-air-obj-cli: unknown option: " ++ A))
                end
            end
        end
    end.

%% Validate the decimal size and apply the native startup minimum and page rounding.
xa_obj_main_nursery_bytes(Raw) ->
    case (Raw =:= nil orelse Raw =:= []) of
        true -> 4194304;
        false ->
            N = al_len(Raw),
            S = case (N =< 18) of
                true -> (Raw ++ ":");
                false -> ":"
            end,
            V = xa_parse_uint_until(S, 0, al_len(S), 58, 0, nil),
            case ((V =:= nil orelse V =:= []) orelse
                (V > 4294967296) orelse
                (not (string_find(Raw, ":", 0) =:= -1))) of
                true -> error("--gc-size expects a decimal integer from 0 to 4294967296");
                false ->
                    Bounded = case (V < 65536) of
                        true -> 65536;
                        false -> case (V > 1073741824) of
                            true -> 1073741824;
                            false -> V
                        end
                    end,
                    (al_wrap((Bounded + 4095)) band -4096)
            end
    end.

%% Target-aware --gc-size nursery for an object's process entry point: xa-obj-main-nursery-bytes, rounded up to the
%% 16 KiB page of Apple Silicon (Darwin / iOS arm64) so the nursery ends on a page boundary there (the 1 GiB cap and
%% the 4 MiB default are already 16 KiB multiples).
xa_obj_main_nursery_bytes_td(Raw, Td) ->
    Nb = xa_obj_main_nursery_bytes(Raw),
    case ((is_list(Td) andalso Td =/= []) andalso al_truthy(xa_tgt_apple_p(Td))) of
        true -> (al_wrap((Nb + 16383)) band -16384);
        false -> Nb
    end.

%% 0-arg CLI entrypoint invoked via `alien-compiler --call xa-compile-air-obj-cli -- ...`.
%% Routes freestanding `*-none` targets directly to `xa-fs-compile-cli` before hosted `--out-obj` checks.
% !caps: (!io !fs !exec !try !jit)
xa_compile_air_obj_cli() ->
    Av = xa_obj_cli_after_dd(sys_argv()),
    case al_truthy(xa_fs_argv_freestanding_p(Av)) of
        true -> xa_fs_compile_cli(Av);
        false -> xa_compile_air_obj_cli_hosted(Av)
    end.

%% Return target descriptor td with decoupled tc-r15 enabled (denies !jit via bitwise OR `fxor`; preserves OS name and trailing slots).
xa_tgt_with_tc_r15(Td) ->
    case ((Td =:= nil orelse Td =:= []) orelse al_truthy(xa_tgt_tc_r15_p(Td))) of
        true -> Td;
        false ->
            xa_append_fast(
                [
                    al_nth(0, Td),
                    al_nth(1, Td),
                    al_nth(2, Td),
                    al_nth(3, Td),
                    al_nth(4, Td),
                    al_nth(5, Td),
                    (al_nth(6, Td) bor xa_air_cap_bit("jit")),
                    al_cons("tc-r15", al_nth(7, Td))
                ],
                al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Td))))))))
            )
    end.

%% Return target descriptor td with the Win64 Tier-2 leaf opt-in tag on its implementation chain (slot 7), keeping
%% every other slot (Section 7.7 of docs/ALIEN-LEAF-CABI-DESIGN.md).
xa_tgt_with_win64_leaf_tier2(Td) ->
    case ((Td =:= nil orelse Td =:= []) orelse
        al_truthy(xa_tgt_impl_has_p(al_nth(7, Td), "win64-leaf-tier2"))) of
        true -> Td;
        false ->
            xa_append_fast(
                [
                    al_nth(0, Td),
                    al_nth(1, Td),
                    al_nth(2, Td),
                    al_nth(3, Td),
                    al_nth(4, Td),
                    al_nth(5, Td),
                    al_nth(6, Td),
                    al_cons("win64-leaf-tier2", al_nth(7, Td))
                ],
                al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Td))))))))
            )
    end.

%% Hosted `xa-compile-air-obj-cli` driver body for non-freestanding targets.
% local
% !caps: (!io !fs !exec !try !jit)
xa_compile_air_obj_cli_hosted(Av) ->
    xa_compile_air_obj_cli_opts(xa_obj_cli_parse(Av, xa_obj_cli_hosted_defaults())).

xa_obj_cli_hosted_defaults() ->
    al_put(al_put(al_put(al_put(#{}, "target", "x86-64-linux"), "caps", "all"), "shake", true), "lib-prefix", "").

%% Hosted object CLI over a parsed options map (also run by the harness-only Test #12 Apple negative control).
% !caps: (!io !fs !exec !try !jit)
xa_compile_air_obj_cli_opts(Opts) ->
    OutObj = maps:get("out-obj", Opts, nil),
    _Ochk = case (is_list(OutObj) andalso (al_len(OutObj) > 0)) of
        true -> true;
        false -> error("xa-compile-air-obj-cli: missing --out-obj <path.o>")
    end,
    Man = maps:get("manifest", Opts, nil),
    Fpath = maps:get("file", Opts, nil),
    Paths = case (is_list(Man) andalso (al_len(Man) > 0)) of
        true -> xa_obj_split_lines_loop(read_file(Man), 0, al_len(read_file(Man)), "", nil);
        false -> case (is_list(Fpath) andalso (al_len(Fpath) > 0)) of
            true -> [Fpath];
            false -> error("xa-compile-air-obj-cli: missing --file or --aln-manifest")
        end
    end,
    Td0 = xa_tgt_lookup(maps:get("target", Opts, nil)),
    Wo = maps:get("wasm", Opts, nil),
    _Wchk = case ((Wo =:= nil orelse Wo =:= []) orelse
        ((is_list(Td0) andalso Td0 =/= []) andalso al_truthy(xa_tgt_wasm_p(Td0)))) of
        true -> true;
        false -> error(("Target error: --wasm-* flags require a wasm32 target, got " ++ al_str(maps:get("target", Opts, nil))))
    end,
    _Ichk = case ((not (Wo =:= nil orelse Wo =:= [])) andalso
        al_truthy(maps:get("import-memory", Wo, nil)) andalso
        al_truthy(xa_tgt_wasi_p(Td0))) of
        true -> error("Target error: --wasm-import-memory requires wasm32-web (wasm32-unknown-unknown), not wasm32-wasi");
        false -> true
    end,
    _Mchk = case ((not (Wo =:= nil orelse Wo =:= [])) andalso is_number(maps:get("min-pages", Wo, nil))) of
        true ->
            Mn = maps:get("min-pages", Wo, nil),
            Mx = begin
                M = maps:get("max-pages", Wo, nil),
                case is_number(M) of
                    true -> M;
                    false -> xa_be_wasm_max_pages()
                end
            end,
            case (Mn > Mx) of
                true -> error(("--wasm-min-pages (" ++ al_str(Mn) ++ ") exceeds --wasm-max-pages (" ++ al_str(Mx) ++ ")"));
                false -> true
            end;
        false -> true
    end,
    Tname = xa_tgt_name(Td0),
    LibP = (not al_null(maps:get("lib", Opts, nil))),
    FsP = (not al_null(maps:get("freestanding", Opts, nil))),
    LibTc = maps:get("lib-tc", Opts, nil),
    _Ltchk = case (LibTc =:= nil orelse LibTc =:= []) of
        true -> true;
        false -> case (not al_truthy(LibP)) of
            true -> error("Target error: --lib-tc requires --lib");
            false -> case (not (Tname =:= "x86-64-linux")) of
                true -> error(("Target error: --lib-tc is only supported on x86-64-linux --lib, got " ++ al_str(Tname)));
                false -> case al_truthy(FsP) of
                    true -> error("Target error: --lib-tc cannot be combined with --freestanding");
                    false -> true
                end
            end
        end
    end,
    W64t2 = maps:get("win64-leaf-tier2", Opts, nil),
    _W64chk = case (al_truthy(W64t2) andalso (not (al_truthy(LibP) andalso (Tname =:= "x86-64-pc-windows-msvc")))) of
        true -> error("Target error: --win64-leaf-tier2 requires --lib on x86-64-pc-windows-msvc");
        false -> true
    end,
    Td0b = case (LibTc =:= "r15") of
        true -> xa_tgt_with_tc_r15(Td0);
        false -> case al_truthy(W64t2) of
            true -> xa_tgt_with_win64_leaf_tier2(Td0);
            false -> Td0
        end
    end,
    Adbg = case al_null(maps:get("debug-comp-dir", Opts, nil)) of
        true -> nil;
        false -> case (al_truthy(xa_tgt_apple_p(Td0b)) orelse
            al_truthy(xa_tgt_android_p(Td0b)) orelse
            al_truthy(xa_tgt_coff_p(Td0b)) orelse
            (Tname =:= "x86-64-linux") orelse
            (Tname =:= "aarch64-linux")) of
            true -> D0 = xa_dwarf_obj_cli_dbg(Opts),
            (D0 ++ [xa_dws_ctx(al_nth(1, D0))]);
            false -> nil
        end
    end,
    Wdbg = case (al_truthy(xa_tgt_wasm_p(Td0b)) andalso (not al_null(maps:get("debug-comp-dir", Opts, nil)))) of
        true -> xa_dwarf_obj_cli_dbg(Opts);
        false -> nil
    end,
    Wo1 = case (Wdbg =:= nil orelse Wdbg =:= []) of
        true -> Wo;
        false ->
            al_put(case (Wo =:= nil orelse Wo =:= []) of
    true -> #{};
    false -> Wo
end, "dbg", Wdbg)
    end,
    Td = case (not (Wo1 =:= nil orelse Wo1 =:= [])) of
        true -> xa_append_fast(Td0b, [Wo1]);
        false -> case (not (Adbg =:= nil orelse Adbg =:= [])) of
            true -> xa_obj_leaf_twin_td(xa_append_fast(Td0b, [Adbg]), Opts);
            false -> xa_obj_leaf_twin_td(Td0b, Opts)
        end
    end,
    _Fchk = case ((not al_truthy(FsP)) orelse
        (al_truthy(LibP) andalso
            (Wo =:= nil orelse Wo =:= []) andalso
            ((Tname =:= "x86-64-linux") orelse (Tname =:= "aarch64-linux")))) of
        true -> true;
        false -> error(("Target error: --freestanding requires --lib on x86-64-linux or aarch64-linux, got " ++ al_str(Tname)))
    end,
    LibPfx = maps:get("lib-prefix", Opts, nil),
    Hdr = maps:get("emit-header", Opts, nil),
    Modmap = maps:get("emit-modulemap", Opts, nil),
    Minos = maps:get("minos", Opts, nil),
    Sdk = maps:get("sdk-version", Opts, nil),
    Caps = maps:get("caps", Opts, nil),
    Shk = (not al_null(maps:get("shake", Opts, nil))),
    O2 = case al_truthy(FsP) of
        true -> al_cons(fs, maps:get("o2", Opts, nil));
        false -> maps:get("o2", Opts, nil)
    end,
    Contracts = (not al_null(maps:get("contracts", Opts, nil))),
    TcMode = maps:get("tc", Opts, nil),
    Gcsz = case (al_null(maps:get("gc-size", Opts, nil)) andalso
        (not (Wo =:= nil orelse Wo =:= [])) andalso
        al_truthy(maps:get("compact", Wo, nil))) of
        true -> "65536";
        false -> maps:get("gc-size", Opts, nil)
    end,
    NurseryBytes = xa_obj_main_nursery_bytes_td(Gcsz, Td),
    McDir = maps:get("mod-cache", Opts, nil),
    McFp = maps:get("mod-cache-comp-fp", Opts, nil),
    Forms = case (is_list(McDir) andalso
        (al_len(McDir) > 0) andalso
        al_truthy(xa_mc_valid_fp_p(McFp)) andalso
        al_truthy(xa_mc_dir_safe_p(McDir))) of
        true -> xa_modcache_read_forms_loop(McDir, McFp, Paths, nil);
        false -> xa_obj_read_forms_loop(Paths, nil)
    end,
    xa_compile_air_obj_opts_ir_fpc(
        Forms,
        Td,
        OutObj,
        LibP,
        LibPfx,
        Hdr,
        Modmap,
        Minos,
        Sdk,
        Caps,
        Shk,
        O2,
        Contracts,
        TcMode,
        NurseryBytes,
        maps:get("eval-host", Opts, nil),
        maps:get("verify-ir", Opts, nil),
        maps:get("fp-contract", Opts, nil)
    ),
    case (al_truthy(xa_tgt_coff_p(Td0)) orelse al_truthy(xa_tgt_wasm_p(Td0))) of
        true -> 0;
        false -> xa_dwarf_obj_cli_post(Opts, OutObj)
    end.

%% Lowercase names of the functions an embedded-stdlib form list defines (the `(__xa_std_begin)` region that
%% `xa-prep-std-forms` prepends), so the macro scratch shake can tell stdlib definitions from user roots.
xa_umac_std_def_names(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Nm = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                al_truthy(begin
                    Hn = string:lowercase(al_str(al_car(F))),
                    ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local"))
                end)) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            xa_umac_std_def_names(
                al_cdr(Forms),
                case ((not (Nm =:= nil orelse Nm =:= [])) andalso is_atom(Nm)) of
                    true -> xa_sb_put(al_str(Nm), true, Acc);
                    false -> Acc
                end
            )
    end.

%% Reachability roots of a macro scratch module: every function not defined by the embedded stdlib, in order.
xa_umac_scratch_roots(Names, Stdset, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_umac_scratch_roots(
                al_cdr(Names),
                Stdset,
                case al_truthy(xa_sb_has_p(al_car(Names), Stdset)) of
                    true -> Acc;
                    false -> al_cons(al_car(Names), Acc)
                end
            )
    end.

%% The defmacro expander's one-shot scratch sandbox (`xa-macro-scratch-caps`) compiles only what the walker and the
%% user macros reach: every non-stdlib function stays a root, plus the variadic `apply` guard and the AIR hook-mask
%% roots. The host runtime serves the runtime-to-stdlib hooks (`format-sexp`, `parse-lisp`, ...) from its own copies,
%% so unreferenced embedded-stdlib functions skip lowering, verification and codegen.
xa_umac_scratch_shake(Mod, Uforms, Stdforms) ->
    Stdset = xa_umac_std_def_names(Stdforms, nil),
    Hooks = al_cons("xa-std-proper-list-p", xa_air_std_roots(true, xa_air_needed_hook_mask(Uforms, nil, nil), xa_cmod_trace_fn(Mod))),
    R0 = xa_shake_seed_names(Hooks, xa_cmod_xcmfuns(Mod), nil, nil),
    xa_shake_mod_finish(Mod, xa_umac_scratch_roots(xa_cmod_xcmfunord(Mod), Stdset, nil), R0).

%% Fail-closed rejection for `xa-expand-module-private-macros-source`: callers treat any error (a non-zero exit) as
%% "fall back to whole-bundle expansion", so every unsupported or unprovable shape raises this one prefixed error.
xa_mpm_reject(Why) ->
    error(("NOT_PRIVATE_MODULE: " ++ Why)).

%% Lowercase head name of a list form, or "" for anything that is not a pair headed by a non-nil symbol.
xa_mpm_head(F) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
        true -> string:lowercase(al_str(al_car(F)));
        false -> ""
    end.

%% Split a module body into `(headers . rest)`: `(import ...)` / `(export ...)` clauses and every other form, both in
%% source order; a nested `(module ...)` is rejected.
xa_mpm_split_body(Body, Hdrs, Rest) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> al_cons(lists:reverse(Hdrs), lists:reverse(Rest));
        false -> case al_null((is_list(Body) andalso Body =/= [])) of
            true -> xa_mpm_reject("module body is not a proper list");
            false -> F = al_car(Body),
            Hn = xa_mpm_head(F),
            case (Hn =:= "module") of
                true -> xa_mpm_reject("nested (module ...) form");
                false -> case ((Hn =:= "import") orelse (Hn =:= "export")) of
                    true -> xa_mpm_split_body(al_cdr(Body), al_cons(F, Hdrs), Rest);
                    false -> xa_mpm_split_body(al_cdr(Body), Hdrs, al_cons(F, Rest))
                end
            end
        end
    end.

%% AVL set of the lowercase names of the top-level `(defmacro name ...)` forms of a module body.
xa_mpm_macro_names(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((xa_mpm_head(F) =:= "defmacro") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F)) andalso
                (not al_null(al_nth(1, F)))) of
                true -> xa_mpm_macro_names(al_cdr(Forms), xa_avl_put(string:lowercase(al_str(al_nth(1, F))), true, Acc));
                false -> xa_mpm_macro_names(al_cdr(Forms), Acc)
            end
    end.

%% Check the symbols of one `(export ...)` clause: `*` or a defined macro name would export a macro (rejected).
xa_mpm_chk_export_syms(Syms, Mset) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> true;
        false -> case al_null((is_list(Syms) andalso Syms =/= [])) of
            true -> xa_mpm_reject("malformed (export ...) clause");
            false -> S = al_car(Syms),
            case (is_atom(S) andalso (not (S =:= nil orelse S =:= [])) andalso (al_str(S) =:= "*")) of
                true -> xa_mpm_reject("(export *) may export a macro");
                false -> case (is_atom(S) andalso
                    (not (S =:= nil orelse S =:= [])) andalso
                    (not al_null(xa_avl_get(string:lowercase(al_str(S)), Mset)))) of
                    true -> xa_mpm_reject(("exported defmacro " ++ string:lowercase(al_str(S))));
                    false -> xa_mpm_chk_export_syms(al_cdr(Syms), Mset)
                end
            end
        end
    end.

%% Validate the header clauses: no export may name a macro and every clause is a proper list naming its target;
%% imports are resolved (non-partially) against the supplied macro-free dependency modules.
xa_mpm_chk_headers(Hdrs, Mset) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> true;
        false ->
            F = al_car(Hdrs),
            Hn = xa_mpm_head(F),
            case al_null(xa_proper_list_p(F)) of
                true -> xa_mpm_reject(("malformed (" ++ (Hn ++ " ...) clause")));
                false -> case (Hn =:= "export") of
                    true -> _C = xa_mpm_chk_export_syms(al_cdr(F), Mset),
                    xa_mpm_chk_headers(al_cdr(Hdrs), Mset);
                    false -> case al_null(al_pairp(al_cdr(F))) of
                        true -> xa_mpm_reject("malformed (import ...) clause");
                        false -> xa_mpm_chk_headers(al_cdr(Hdrs), Mset)
                    end
                end
            end
    end.

%% Exported names of the header `(export ...)` clauses, as an AVL set of lowercase strings.
xa_mpm_export_set(Hdrs, Acc) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Hdrs),
            case (xa_mpm_head(F) =:= "export") of
                true -> xa_mpm_export_set(al_cdr(Hdrs), xa_mpm_put_syms(al_cdr(F), Acc));
                false -> xa_mpm_export_set(al_cdr(Hdrs), Acc)
            end
    end.

%% Add every non-nil symbol of a proper list to an AVL set of lowercase names.
xa_mpm_put_syms(Syms, Acc) ->
    case al_null((is_list(Syms) andalso Syms =/= [])) of
        true -> Acc;
        false ->
            xa_mpm_put_syms(
                al_cdr(Syms),
                case (is_atom(al_car(Syms)) andalso (not al_null(al_car(Syms)))) of
                    true -> xa_avl_put(string:lowercase(al_str(al_car(Syms))), true, Acc);
                    false -> Acc
                end
            )
    end.

%% AVL set of the lowercase names every top-level def form of `forms` defines.
xa_mpm_def_names(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            Nm = xa_umac_any_def_name(al_car(Forms)),
            xa_mpm_def_names(
                al_cdr(Forms),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> xa_avl_put(Nm, true, Acc)
                end
            )
    end.

%% Exported names defined before expansion that are missing afterwards (an exported helper must never be pruned).
xa_mpm_chk_exports_kept(Names, Before, After) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false -> case ((not al_null(xa_avl_get(al_car(Names), Before))) andalso
            al_null(xa_avl_get(al_car(Names), After))) of
            true -> xa_mpm_reject(("expansion dropped exported definition " ++ al_car(Names)));
            false -> xa_mpm_chk_exports_kept(al_cdr(Names), Before, After)
        end
    end.

%% Reject any `(module ...)`, `(import ...)` or `(export ...)` form a macro expansion spliced into the module body.
xa_mpm_chk_no_decls(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> true;
        false ->
            Hn = xa_mpm_head(al_car(Forms)),
            case ((Hn =:= "module") orelse (Hn =:= "import") orelse (Hn =:= "export")) of
                true -> xa_mpm_reject(("macro expansion emitted (" ++ (Hn ++ " ...)")));
                false -> xa_mpm_chk_no_decls(al_cdr(Forms))
            end
    end.

%% Pre-expansion checks of an unflattened module body (the `xa-umac-prep-opts` checks minus flattening); returns
%% the first free gensym id.
xa_mpm_body_prep(Body) ->
    _Chk = xa_check_no_internal_syms_only_opts(Body, nil),
    _Chkx = xa_umac_chk_no_xam_defs(Body),
    _Clash = xa_umac_chk_fn_macro_clash(Body, xa_umac_top_macro_names(Body, nil)),
    _Tmc = xa_tr_chk_macro_collide(Body, nil),
    (xa_umac_max_mg_loop([Body], 0) + 1).

%% Post-expansion checks of the expanded module body (no spliced declarations, no internal ops), then dead private
%% macro-helper pruning.
xa_mpm_body_post(Out0, Hset) ->
    _Dchk = xa_mpm_chk_no_decls(Out0),
    _Ichk = xa_check_no_internal_ops_opts(Out0, nil),
    xa_umac_prune_dead_helpers(Out0, Hset).

%% Reference prep: the standard frontend's checks and full (non-partial) module flattening, so every import must
%% resolve to a supplied module; returns `(start-id . flattened-forms)`.
xa_mpm_flat_prep(Forms) ->
    _Chk = xa_check_no_internal_syms_only_opts(Forms, nil),
    _Chkx = xa_umac_chk_no_xam_defs(Forms),
    _Nchk = xa_mod_chk_nested_modimp(Forms),
    Mforms = xa_expand_modules_if_opt(Forms, nil, nil),
    _Pchk = xa_mod_enforce_privs(Mforms),
    _Clash = xa_umac_chk_fn_macro_clash(Mforms, xa_umac_top_macro_names(Mforms, nil)),
    _Tmc = xa_tr_chk_macro_collide(Mforms, nil),
    al_cons((xa_umac_max_mg_loop([Mforms], 0) + 1), Mforms).

%% Reference post: strip macro-time helper copies, enforce module privacy, check internal ops, prune dead helpers.
xa_mpm_flat_post(Out0, Hset) ->
    Out1 = xa_mod_enforce_privs(xa_mh_strip(Out0)),
    _Ichk = xa_check_no_internal_ops_opts(Out1, nil),
    xa_umac_prune_dead_helpers(Out1, Hset).

%% Collect every lowercased symbol name appearing anywhere in `stk` into an AVL set.
xa_mpm_sym_set_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> xa_mpm_sym_set_loop(Rem, xa_avl_put(string:lowercase(al_str(X)), true, Acc));
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_mpm_sym_set_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Acc);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xa_mpm_sym_set_loop(xa_umac_push_vec(X, 0, al_len(X), Rem), Acc);
                        false -> xa_mpm_sym_set_loop(Rem, Acc)
                    end
                end
            end
    end.

%% Verify every symbol in a Wave >= 1 form list already appeared in `allowed`, is a gensym, is module-qualified, or
%% names an unshadowable syntax keyword; reject dynamically synthesized unqualified symbols before Wave >= 1 runs.
xa_mpm_chk_wave_syms_loop(Stk, Allowed) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> Low = string:lowercase(al_str(X)),
                case ((not al_null(xa_avl_get(Low, Allowed))) orelse
                    (not al_null(xa_mpm_mg_span(Low))) orelse
                    (string_find(Low, "/", 0) >= 0) orelse
                    (Low =:= "__xa_vec_lit") orelse
                    (Low =:= "__xa_mod_top") orelse
                    (Low =:= "progn") orelse
                    (Low =:= "quote") orelse
                    (Low =:= "quasiquote") orelse
                    (Low =:= "unquote") orelse
                    (Low =:= "unquote-splicing")) of
                    true -> xa_mpm_chk_wave_syms_loop(Rem, Allowed);
                    false -> error(("multi-wave macro synthesized new symbol " ++ Low))
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_mpm_chk_wave_syms_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Allowed);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xa_mpm_chk_wave_syms_loop(xa_umac_push_vec(X, 0, al_len(X), Rem), Allowed);
                        false -> xa_mpm_chk_wave_syms_loop(Rem, Allowed)
                    end
                end
            end
    end.

%% Run the sandboxed macro waves over `forms` (sandbox batches cannot nest in `xa-try`, so the daemon-safe
%% `xa-umac-run-pass-try-mpm` guards only the host-side steps and rejects multi-wave dynamic symbol synthesis);
%% returns `(forms . hset)` or rejects.
% !caps: (!try !jit)
xa_mpm_run_waves(What, Forms, StartId) ->
    Allowed = xa_mpm_sym_set_loop([Forms], nil),
    Res = xa_umac_run_pass_try_mpm(Forms, StartId, 0, nil, xa_umac_total_fuel(), nil, nil, Allowed),
    case al_truthy(al_car(Res)) of
        true -> al_cdr(Res);
        false ->
            xa_mpm_reject(
                (What ++ (": " ++ case is_list(al_cdr(Res)) of
                    true -> al_cdr(Res);
                    false -> format_sexp(al_cdr(Res))
                end))
            )
    end.

%% Flatten an already macro-free program exactly as a downstream build would (full non-partial flattening).
xa_mpm_flatten(Forms) ->
    _Chk = xa_check_no_internal_ops(Forms),
    _Nchk = xa_mod_chk_nested_modimp(Forms),
    xa_mod_enforce_privs(xa_expand_modules_if_opt(Forms, nil, nil)).

%% Gensym id span of a (lowercased) symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits),
%% or nil when the name carries no gensym.
xa_mpm_mg_span(S) ->
    I = string_find(S, "__mg_", 0),
    case (I < 0) of
        true -> nil;
        false ->
            J = xa_mpm_digits_end(S, (I + 5), al_len(S)),
            case ((J > (I + 5)) andalso (J < al_len(S)) andalso (al_at(S, J) =:= 95)) of
                true -> al_cons(I, J);
                false -> nil
            end
    end.

%% Index of the first non-digit byte of `s` at or after `i`.
xa_mpm_digits_end(S, I, N) ->
    case ((I < N) andalso (al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
        true -> xa_mpm_digits_end(S, (I + 1), N);
        false -> I
    end.

%% Flatten an S-expression into canonical tokens (reversed), renumbering gensym ids by first occurrence so two
%% expansions that differ only in gensym numbering compare equal; `nid` counts the ids seen so far. Plain symbols
%% keep their exact case (tag "s") and renumbered gensyms use their own tag "g" so they never alias a literal name.
xa_mpm_canon_loop(Stk, Acc, Idmap, Nid) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xa_mpm_canon_loop(Rem, al_cons(["n"], Acc), Idmap, Nid);
                false -> case is_atom(X) of
                    true -> S = al_str(X),
                    Sp = xa_mpm_mg_span(string:lowercase(S)),
                    case (Sp =:= nil orelse Sp =:= []) of
                        true -> xa_mpm_canon_loop(Rem, al_cons(al_cons("s", S), Acc), Idmap, Nid);
                        false ->
                            Id = al_sub(S, (al_car(Sp) + 5), al_cdr(Sp)),
                            Hit = xa_avl_get(Id, Idmap),
                            K = case (Hit =:= nil orelse Hit =:= []) of
                                true -> Nid;
                                false -> al_cdr(Hit)
                            end,
                            Cs = (al_sub(S, 0, al_car(Sp)) ++ ("__mg_c" ++ (al_str(K) ++ al_sub(S, al_cdr(Sp), al_len(S))))),
                            xa_mpm_canon_loop(
                                Rem,
                                al_cons(al_cons("g", Cs), Acc),
                                case (Hit =:= nil orelse Hit =:= []) of
                                    true -> xa_avl_put(Id, K, Idmap);
                                    false -> Idmap
                                end,
                                case (Hit =:= nil orelse Hit =:= []) of
                                    true -> (Nid + 1);
                                    false -> Nid
                                end
                            )
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_mpm_canon_loop([al_car(X) | al_cons(al_cdr(X), Rem)], al_cons(["p"], Acc), Idmap, Nid);
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> xa_mpm_canon_loop(
                                xa_umac_push_vec(X, 0, al_len(X), Rem),
                                al_cons(al_cons("v", al_len(X)), Acc),
                                Idmap,
                                Nid
                            );
                            false -> xa_mpm_canon_loop(Rem, al_cons(al_cons("a", X), Acc), Idmap, Nid)
                        end
                    end
                end
            end
    end.

%% Compare two canonical token lists element by element (tag and payload `equal`).
xa_mpm_tokens_eq(As, Bs) ->
    case ((As =:= nil orelse As =:= []) andalso (Bs =:= nil orelse Bs =:= [])) of
        true -> true;
        false -> case ((As =:= nil orelse As =:= []) orelse (Bs =:= nil orelse Bs =:= [])) of
            true -> nil;
            false -> case ((al_car(al_car(As)) =:= al_car(al_car(Bs))) andalso
                (al_cdr(al_car(As)) =:= al_cdr(al_car(Bs)))) of
                true -> xa_mpm_tokens_eq(al_cdr(As), al_cdr(Bs));
                false -> nil
            end
        end
    end.

%% True when two form lists are identical up to a consistent renumbering of gensym ids.
xa_mpm_alpha_eq(A, B) ->
    xa_mpm_tokens_eq(xa_mpm_canon_loop([A], nil, nil, 0), xa_mpm_canon_loop([B], nil, nil, 0)).

%% Unwrap an `xa-try` result vector, turning any failure into a fail-closed `NOT_PRIVATE_MODULE:` rejection.
xa_mpm_unwrap(What, R) ->
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false ->
            xa_mpm_reject(
                (What ++ (": " ++ case is_list(al_at(R, 1)) of
                    true -> al_at(R, 1);
                    false -> format_sexp(al_at(R, 1))
                end))
            )
    end.

%% Validate one module form's shape (proper list, valid module name); `what` names it in the rejection.
xa_mpm_chk_mod_shape(F, What) ->
    case ((not (xa_mpm_head(F) =:= "module")) orelse al_null(xa_proper_list_p(F))) of
        true -> xa_mpm_reject((What ++ " must be a (module ...) form"));
        false -> case (al_null(al_pairp(al_cdr(F))) orelse
            al_null(is_atom(al_nth(1, F))) orelse
            al_null(al_nth(1, F)) orelse
            al_null(xa_mod_valid_name_p(string:lowercase(al_str(al_nth(1, F)))))) of
            true -> xa_mpm_reject(("invalid module name in " ++ What));
            false -> true
        end
    end.

%% Validate the dependency modules preceding the target: each is a well-formed `(module ...)` with no `defmacro`
%% and no nested module, so it expands identically in the reference and the module-preserving pipelines.
xa_mpm_chk_deps(Deps) ->
    case al_null(al_cdr(Deps)) of
        true -> true;
        false ->
            D = al_car(Deps),
            _S = xa_mpm_chk_mod_shape(D, "dependency"),
            _M = case al_truthy(xa_umac_has_defmacro_p([D])) of
                true -> xa_mpm_reject(("dependency module " ++ (string:lowercase(al_str(al_nth(1, D))) ++ " defines a defmacro")));
                false -> true
            end,
            _N = xa_mpm_split_body(al_cdr(al_cdr(D)), nil, nil),
            xa_mpm_chk_deps(al_cdr(Deps))
    end.

%% All but the last element of a non-empty proper list, in order.
xa_mpm_butlast(Xs, Acc) ->
    case al_null(al_cdr(Xs)) of
        true -> lists:reverse(Acc);
        false -> xa_mpm_butlast(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Last element of a non-empty proper list.
xa_mpm_last(Xs) ->
    case al_null(al_cdr(Xs)) of
        true -> al_car(Xs);
        false -> xa_mpm_last(al_cdr(Xs))
    end.

%% Expand only the private `defmacro`s of the last module of `(dep_1 ... dep_k target)` while keeping its
%% `(module M (import ...) (export ...) ...)` wrapper, so a library module can be pre-expanded and cached
%% independently of its importers. The `dep_i` are macro-free modules the target may import; every import must
%% resolve against them (full non-partial flattening). Fails closed with `NOT_PRIVATE_MODULE: <reason>` unless the
%% target exports no macro and the printed target, read back, prefixed with the deps and flattened, matches the
%% standard flatten-then-expand frontend over the whole program up to gensym numbering. Returns only the target text.
% !caps: (!try !jit)
xa_expand_module_private_macros_source(Forms0) ->
    case (al_null((is_list(Forms0) andalso Forms0 =/= [])) orelse al_null(xa_proper_list_p(Forms0))) of
        true -> xa_mpm_reject("input must be a non-empty list of (module ...) forms ending in exactly one target module");
        false -> _D = xa_mpm_chk_deps(Forms0),
        _T = xa_mpm_chk_mod_shape(xa_mpm_last(Forms0), "target"),
        Forms = xa_mpm_unwrap("reader", al_try(fun() -> xa_norm_vec_lits(Forms0) end)),
        Deps = xa_mpm_butlast(Forms, nil),
        Mf = xa_mpm_last(Forms),
        Mname = al_nth(1, Mf),
        Sp = xa_mpm_split_body(al_cdr(al_cdr(Mf)), nil, nil),
        Hdrs = al_car(Sp),
        Body = al_cdr(Sp),
        Mset = xa_mpm_macro_names(Body, nil),
        case (Mset =:= nil orelse Mset =:= []) of
            true -> xa_mpm_reject("module defines no defmacro");
            false ->
                _H = xa_mpm_chk_headers(Hdrs, Mset),
                Rprep = xa_mpm_unwrap("reference expansion", al_try(fun() -> xa_mpm_flat_prep(Forms) end)),
                Rres = xa_mpm_run_waves("reference expansion", al_cdr(Rprep), al_car(Rprep)),
                Ref = xa_mpm_unwrap(
                    "reference expansion",
                    al_try(fun() -> xa_mpm_flat_post(al_car(Rres), al_cdr(Rres)) end)
                ),
                Bstart = xa_mpm_unwrap("private expansion", al_try(fun() -> xa_mpm_body_prep(Body) end)),
                Bres = xa_mpm_run_waves("private expansion", Body, Bstart),
                Ebody = xa_mpm_unwrap(
                    "private expansion",
                    al_try(fun() -> xa_mpm_body_post(al_car(Bres), al_cdr(Bres)) end)
                ),
                Exps = xa_mpm_export_set(Hdrs, nil),
                _K = xa_mpm_chk_exports_kept(
                    xa_avl_keys_stk([Exps], nil),
                    xa_mpm_def_names(Body, nil),
                    xa_mpm_def_names(Ebody, nil)
                ),
                _Sv = case (al_truthy(xa_esq_loop(Ebody, #{})) orelse al_truthy(xa_esq_loop(Ref, #{}))) of
                    true -> xa_mpm_reject("macro expansion shares a vector literal");
                    false -> true
                end,
                Out = [module | al_cons(Mname, xa_append_fast(Hdrs, Ebody))],
                Txt = xa_mpm_unwrap(
                    "format",
                    al_try(fun() -> xa_fmt_src_prog_loop([Out], nil, xa_std_lparen(), xa_std_rparen()) end)
                ),
                Back = xa_mpm_unwrap("re-read", al_try(fun() -> xa_norm_vec_lits(xa_std_parse_lisp(Txt)) end)),
                _One = case ((is_list(Back) andalso Back =/= []) andalso al_null(al_cdr(Back))) of
                    true -> true;
                    false -> xa_mpm_reject("re-read yielded more than one form")
                end,
                Chk = xa_mpm_unwrap("re-flatten", al_try(fun() -> xa_mpm_flatten(xa_append_fast(Deps, Back)) end)),
                case al_truthy(xa_mpm_alpha_eq(xa_norm_vec_lits(Ref), xa_norm_vec_lits(Chk))) of
                    true -> Txt;
                    false -> xa_mpm_reject("module-preserving expansion differs from the flattened reference expansion")
                end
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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

