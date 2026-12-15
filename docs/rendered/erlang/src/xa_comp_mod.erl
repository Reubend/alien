% [Alien pure view (erlang) | 160 fns, 0 structs | 5 effectful]
-module(alien_mod).
-export([xa_json_esc_str/1, xa_trace_fresh_params/3, xa_trace_retcounts/1, xa_cli_val_flag_p/1, xa_cli_no_typecheck_loop/1, xa_cli_no_typecheck_direct_p/0, xa_cli_no_typecheck_p/0, xa_cli_strict_types_loop/1, xa_cli_strict_types_direct_p/0, xa_cli_strict_types_p/0, xa_cflags_with_tc/3, xa_cflags_tc_core/6, xa_cflags_keep11/2, xa_cmod_no_typecheck_p/1, xa_cmod_strict_types_p/1, xa_mt_opts_mk/6, xa_cmod_mt_opts/1, xa_cmod_target_desc/1, xa_cmod_out_obj_p/1, xa_cmod_lib_mode_p/1, xa_cmod_lib_prefix/1, xa_mt_opts_with_strict_c_abi/2, xa_mt_opts_mk_cli/7, xa_cmod_strict_c_abi_p/1, xa_cflags_with_mt/2, xa_cmod_acr_preempt_p/1, xa_cmod_with_acr_preempt/1, xa_trace_cache_retcounts/1, xa_trace_retcnt/4, xa_trace_result_names/3, xa_wrap_trace_body/5, xa_maybe_trace_fn/4, xa_obj_sym/3, xa_is_local_fn_p/2, xa_fn_lbl_of/3, xa_clo_lbl_of/3, xa_ctx_alloc_slot/1, xa_ctx_alloc_slots/2, xa_ctx_restore_slot/2, xa_cg_int_into/3, xa_cg_int_fix_into/3, xa_cg_int/2, xa_cg_str_into/3, xa_cg_str/2, xa_cg_sym_lit_into/3, xa_cg_sym_lit/2, xa_init_syms_buf/3, xa_init_bigs_buf/3, xa_init_qenv_lbl/3, xa_init_preintern_push_rev/3, xa_init_preintern_loop/4, xa_init_preintern_qval/5, xa_init_preintern_quotes/6, xa_init_emit_str_buf/4, xa_init_qval_atom_p/1, xa_init_emit_qatom_dst/4, xa_init_emit_qlist_step/6, xa_init_emit_qval_cont/3, xa_init_emit_qval_eval/6, xa_init_emit_qval_dst/5, xa_init_emit_qval_buf/4, xa_init_par_quotes_loop/5, xa_init_par_quote_chunk/1, xa_init_split_wquos/6, xa_init_merge_qchunks/7, xa_init_stream_seq_quotes/5, xa_init_mk_qtasks/5, xa_init_stream_par_quotes/8, xa_init_build_qval_cont/3, xa_init_build_qval_eval/4, xa_init_build_qval/3, xa_init_quotes_loop/3, xa_emit_init_topcode/4, xa_emit_data_globs/3, xa_emit_data_bigslots/3, xa_emit_data_quoslots/3, xa_emit_data_symslots/3, xa_emit_data_symstrs/3, xa_emit_data_bigstrs/3, xa_emit_data_strs/3, xa_emit_data_fnclos/3, xa_filter_export_names/3, xa_export_names_for/1, xa_host_export_filter/3, xa_host_export_names_for/1, xa_jit_export_uniq_loop/2, xa_check_jit_export_uniq/1, xa_emit_data_exports_body/3, xa_emit_exports_term_onto/1, xa_emit_exports_btbl_term_onto/1, xa_parse_uint_until/6, xa_skip_digits/3, xa_skip_chunk_pfx/3, xa_parse_lam_btbl_fid/2, xa_emit_data_lam_btbl_loop/3, xa_emit_data_prof_loop/3, xa_emit_data_prof_table/2, xa_air_pool_qwords/2, xa_air_pool_qwords_find/2, xa_air_pool_raw_data_loop/4, xa_air_pool_raw_data_aliases/3, xa_air_pool_raw_data/1, xa_build_user_data_opts_live/4, xa_build_user_data_opts/3, xa_emit_data_btbl/2, xa_build_user_data/1, xa_build_user_data_pooled/1, xa_filter_xcmdata_live/2, xa_build_user_data_shaken_fns/4, xa_build_user_data_shaken/2, xa_peephole_for_mod/2, xa_par_reset_code/1, xa_par_collect_str_defs/3, xa_par_stream_fn/3, xa_par_add_event_defs/3, xa_air_m4b_build_mv_excl_map/2]).
-export_type([xa_comp_str_list/0, xa_comp_str_pair/0, xa_comp_u64_map/0, xa_comp_alist/2, xa_comp_str_alist/1, xa_comp_fx_alist/1, xa_comp_pred/1]).

%% List of strings used across compiler-driver symbol, export, and path tables.
-type xa_comp_str_list() :: list(string()).

%% Pair of strings used for compiler-driver name/label mappings.
-type xa_comp_str_pair() :: {string(), string()}.

%% Map from string labels or symbols to 64-bit offsets or indices.
-type xa_comp_u64_map() :: #{string() => integer()}.

%% Generic association list mapping keys of type `k` to values of type `v`.
-type xa_comp_alist(K, V) :: list({K, V}).

%% String-keyed association list alias for compiler-driver tables.
-type xa_comp_str_alist(V) :: list({string(), V}).

%% Fixnum-keyed association list alias for compiler-driver tables.
-type xa_comp_fx_alist(V) :: list({integer(), V}).

%% Checked unary predicate function type used by compiler-driver filters.
-type xa_comp_pred(A) :: fun((A) -> boolean()).

%% Escape a string for embedding in a JSON literal (delegating to `xa-std-jx-loop`).
xa_json_esc_str(S) ->
    xa_std_jx_loop(S, 0, al_len(S), nil).

%% Generate synthetic `__xa_tr_pN` parameter names so `--trace` instrumentation never collides with user parameter names.
xa_trace_fresh_params(Params, Idx, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_trace_fresh_params(al_cdr(Params), (Idx + 1), al_cons(al_sym(("__xa_tr_p" ++ al_str(Idx))), Acc))
    end.

%% Run AIR's return-arity fixed-point analysis across the module so `--trace` wrappers preserve multi-value returns.
xa_trace_retcounts(Mod) ->
    Funs = xa_cmod_xcmfuns(Mod),
    Declarations = xa_nth_safe(5, xa_cmod_cflags(Mod)),
    Defs = xa_contract_retcnt_defs(
        case (Funs =:= nil orelse Funs =:= []) of
            true -> nil;
            false -> maps:keys(Funs)
        end,
        Funs,
        Declarations,
        nil
    ),
    Seed = xa_air_l_fnsigs_to_retmap_defs(Defs, #{}),
    xa_air_l_retcnt_fp_loop(Defs, Seed, al_wrap((xa_list_len(Defs) + 2))).

%% Test whether a compiler runtime flag consumes the following argv element as its value.
xa_cli_val_flag_p(A) ->
    xa_str_in(
        A,
        "--call",
        "--args",
        "--arg",
        "--int-arg",
        "--file-arg",
        "--file-arg2",
        "--aln-file-arg",
        "--aln-manifest",
        "--out",
        "--out-elf",
        "--out-elf-hex",
        "--out-elf-raw",
        "--jit-aln",
        "--gc-size",
        "--gc-thresh",
        "-s",
        "--bench",
        "--repl-init",
        "--repl-step",
        "--repl-reply",
        "--turn-sep",
        "--script-file"
    ).

%% Scan an argv tail (excluding `argv[0]`) before `--` for `--no-typecheck`, skipping values of value-taking flags.
xa_cli_no_typecheck_loop(Argv) ->
    case al_null((is_list(Argv) andalso Argv =/= [])) of
        true -> nil;
        false ->
            A = al_car(Argv),
            case (A =:= "--") of
                true -> nil;
                false -> case (A =:= "--no-typecheck") of
                    true -> true;
                    false -> case al_truthy(xa_cli_val_flag_p(A)) of
                        true -> Rest = al_cdr(Argv),
                        case (is_list(Rest) andalso Rest =/= []) of
                            true -> xa_cli_no_typecheck_loop(al_cdr(Rest));
                            false -> nil
                        end;
                        false -> xa_cli_no_typecheck_loop(al_cdr(Argv))
                    end
                end
            end
    end.

%% Check the live compiler process argv (skipping `argv[0]`) for `--no-typecheck` directly (safe inside sandbox compile mode 1).
% !caps: !io
xa_cli_no_typecheck_direct_p() ->
    Av = sys_argv(),
    case (is_list(Av) andalso Av =/= []) of
        true -> xa_cli_no_typecheck_loop(al_cdr(Av));
        false -> nil
    end.

%% Check the compiler process argv (skipping `argv[0]`) for `--no-typecheck`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent.
% !caps: (!io !try)
xa_cli_no_typecheck_p() ->
    R = al_try(fun() -> sys_argv() end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> xa_cli_no_typecheck_loop(al_cdr(al_at(R, 1)));
        false -> nil
    end.

%% Scan an argv tail (excluding `argv[0]`) before `--` for `--strict-types`, skipping values of value-taking flags.
xa_cli_strict_types_loop(Argv) ->
    case al_null((is_list(Argv) andalso Argv =/= [])) of
        true -> nil;
        false ->
            A = al_car(Argv),
            case (A =:= "--") of
                true -> nil;
                false -> case (A =:= "--strict-types") of
                    true -> true;
                    false -> case al_truthy(xa_cli_val_flag_p(A)) of
                        true -> Rest = al_cdr(Argv),
                        case (is_list(Rest) andalso Rest =/= []) of
                            true -> xa_cli_strict_types_loop(al_cdr(Rest));
                            false -> nil
                        end;
                        false -> xa_cli_strict_types_loop(al_cdr(Argv))
                    end
                end
            end
    end.

%% Check the live compiler process argv (skipping `argv[0]`) for `--strict-types` directly (safe inside sandbox compile mode 1).
% !caps: !io
xa_cli_strict_types_direct_p() ->
    Av = sys_argv(),
    case (is_list(Av) andalso Av =/= []) of
        true -> xa_cli_strict_types_loop(al_cdr(Av));
        false -> nil
    end.

%% Check the compiler process argv (skipping `argv[0]`) for `--strict-types`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent.
% !caps: (!io !try)
xa_cli_strict_types_p() ->
    R = al_try(fun() -> sys_argv() end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> xa_cli_strict_types_loop(al_cdr(al_at(R, 1)));
        false -> nil
    end.

%% Return `cflags` with slot 6 (`no-tc`) and slot 8 (`strict-tc`) set, preserving slots 0..5, slot 7 (`pend`), slot 9 (`mt-opts`), slot 10 (`acr-preempt`), and slot 11.
xa_cflags_with_tc(Cflags, NoTc, StrictTc) ->
    Pend = xa_nth_safe(7, Cflags),
    Mt = xa_nth_safe(9, Cflags),
    Acr = xa_nth_safe(10, Cflags),
    case ((NoTc =:= nil orelse NoTc =:= []) andalso (StrictTc =:= nil orelse StrictTc =:= [])) of
        true -> Cflags;
        false -> xa_cflags_keep11(xa_cflags_tc_core(Cflags, NoTc, StrictTc, Pend, Mt, Acr), Cflags)
    end.

%% Slots 0..10 of `cflags` with `no-tc`/`strict-tc` applied (xa-cflags-with-tc re-attaches slot 11 afterwards).
xa_cflags_tc_core(Cflags, NoTc, StrictTc, Pend, Mt, Acr) ->
    case (not (Acr =:= nil orelse Acr =:= [])) of
        true -> [
            xa_nth_safe(0, Cflags),
            xa_nth_safe(1, Cflags),
            xa_nth_safe(2, Cflags),
            xa_nth_safe(3, Cflags),
            xa_nth_safe(4, Cflags),
            xa_nth_safe(5, Cflags),
            (not (NoTc =:= nil orelse NoTc =:= [])),
            Pend,
            (not (StrictTc =:= nil orelse StrictTc =:= [])),
            Mt,
            Acr
        ];
        false -> case (not (Mt =:= nil orelse Mt =:= [])) of
            true -> [
                xa_nth_safe(0, Cflags),
                xa_nth_safe(1, Cflags),
                xa_nth_safe(2, Cflags),
                xa_nth_safe(3, Cflags),
                xa_nth_safe(4, Cflags),
                xa_nth_safe(5, Cflags),
                (not (NoTc =:= nil orelse NoTc =:= [])),
                Pend,
                (not (StrictTc =:= nil orelse StrictTc =:= [])),
                Mt
            ];
            false -> case (StrictTc =:= nil orelse StrictTc =:= []) of
                true -> case (Pend =:= nil orelse Pend =:= []) of
                    true ->
                        [
                            xa_nth_safe(0, Cflags),
                            xa_nth_safe(1, Cflags),
                            xa_nth_safe(2, Cflags),
                            xa_nth_safe(3, Cflags),
                            xa_nth_safe(4, Cflags),
                            xa_nth_safe(5, Cflags),
                            true
                        ];
                    false ->
                        [
                            xa_nth_safe(0, Cflags),
                            xa_nth_safe(1, Cflags),
                            xa_nth_safe(2, Cflags),
                            xa_nth_safe(3, Cflags),
                            xa_nth_safe(4, Cflags),
                            xa_nth_safe(5, Cflags),
                            true,
                            Pend
                        ]
                end;
                false -> [
                    xa_nth_safe(0, Cflags),
                    xa_nth_safe(1, Cflags),
                    xa_nth_safe(2, Cflags),
                    xa_nth_safe(3, Cflags),
                    xa_nth_safe(4, Cflags),
                    xa_nth_safe(5, Cflags),
                    (not (NoTc =:= nil orelse NoTc =:= [])),
                    Pend,
                    true
                ]
            end
        end
    end.

%% Re-attach slot 10 (`acr-preempt`) and slot 11 (`fp-contract=fast`) from `cf` onto `ncf`, keeping defaults byte-identical.
xa_cflags_keep11(Ncf, Cf) ->
    A10 = xa_nth_safe(10, Cf),
    Ncf1 = case ((not (A10 =:= nil orelse A10 =:= [])) andalso al_null(xa_nth_safe(10, Ncf))) of
        true ->
            [
                xa_nth_safe(0, Ncf),
                xa_nth_safe(1, Ncf),
                xa_nth_safe(2, Ncf),
                xa_nth_safe(3, Ncf),
                xa_nth_safe(4, Ncf),
                xa_nth_safe(5, Ncf),
                xa_nth_safe(6, Ncf),
                xa_nth_safe(7, Ncf),
                xa_nth_safe(8, Ncf),
                xa_nth_safe(9, Ncf),
                A10
            ];
        false -> Ncf
    end,
    K = xa_nth_safe(11, Cf),
    case (K =:= nil orelse K =:= []) of
        true -> Ncf1;
        false -> xa_xao_cflags_put11(Ncf1, 0, K, nil)
    end.

%% Report whether static type checking is disabled on `mod` (`cflags` slot 6 = `no-tc`).
xa_cmod_no_typecheck_p(Mod) ->
    (not al_null(xa_nth_safe(6, xa_cmod_cflags(Mod)))).

%% Report whether strict static type checking is enabled on `mod` (`cflags` slot 8 = `strict-tc`, unless `no-tc` is set).
xa_cmod_strict_types_p(Mod) ->
    Cf = xa_cmod_cflags(Mod),
    (al_null(xa_nth_safe(6, Cf)) andalso (not al_null(xa_nth_safe(8, Cf)))).

%% Construct a frozen multi-target/object-mode options record stored in `cflags` slot 9.
xa_mt_opts_mk(TgtDesc, OutObjP, LibModeP, LibPrefix, Minos, SdkVer) ->
    [TgtDesc, OutObjP, LibModeP, LibPrefix, Minos, SdkVer].

%% Return the optional multi-target options record from `mod` (`cflags` slot 9), or nil for stock static ELF64.
xa_cmod_mt_opts(Mod) ->
    xa_nth_safe(9, xa_cmod_cflags(Mod)).

%% Return the active target descriptor for `mod` (defaulting to x86-64-linux when unset).
xa_cmod_target_desc(Mod) ->
    Mo = xa_cmod_mt_opts(Mod),
    case ((is_list(Mo) andalso Mo =/= []) andalso (not al_null(al_nth(0, Mo)))) of
        true -> al_nth(0, Mo);
        false -> xa_tgt_lookup("x86-64-linux")
    end.

%% Return non-nil when `mod` is compiling to a relocatable object file (--out-obj).
xa_cmod_out_obj_p(Mod) ->
    Mo = xa_cmod_mt_opts(Mod),
    ((is_list(Mo) andalso Mo =/= []) andalso (not al_null(al_nth(1, Mo)))).

%% Return non-nil when `mod` is compiling in C-callable library mode (--lib).
xa_cmod_lib_mode_p(Mod) ->
    Mo = xa_cmod_mt_opts(Mod),
    ((is_list(Mo) andalso Mo =/= []) andalso (not al_null(al_nth(2, Mo)))).

%% Return the --lib-prefix identifier string for `mod` (default "").
xa_cmod_lib_prefix(Mod) ->
    Mo = xa_cmod_mt_opts(Mod),
    case ((is_list(Mo) andalso Mo =/= []) andalso is_list(al_nth(3, Mo))) of
        true -> al_nth(3, Mo);
        false -> ""
    end.

%% Return `mt-opts` with slot 7 (`strict-c-abi`) set when `strict-p` is non-nil, preserving slots 0..6; else `mo` unchanged.
xa_mt_opts_with_strict_c_abi(Mo, StrictP) ->
    case (StrictP =:= nil orelse StrictP =:= []) of
        true -> Mo;
        false ->
            [
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(0, Mo);
                    false -> nil
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(1, Mo);
                    false -> nil
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(2, Mo);
                    false -> nil
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(3, Mo);
                    false -> ""
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(4, Mo);
                    false -> 0
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(5, Mo);
                    false -> 0
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(6, Mo);
                    false -> nil
                end,
                true
            ]
    end.

%% Construct `mt-opts` with optional AArch64 LSE/dotprod overrides and CLI `--strict-c-abi` flag attached.
% !caps: (!io !try)
xa_mt_opts_mk_cli(TgtDesc, OutObjP, LibModeP, LibPrefix, Minos, SdkVer, LseMode) ->
    xa_be_a64_mt_opts_with_dotprod(
        xa_mt_opts_with_strict_c_abi(
            xa_be_a64_mt_opts_with_lse(
                xa_mt_opts_mk(TgtDesc, OutObjP, LibModeP, LibPrefix, Minos, SdkVer),
                LseMode
            ),
            xa_ffi_cli_strict_c_abi_p()
        ),
        xa_be_a64_cli_dotprod_p()
    ).

%% Return non-nil when `--strict-c-abi` is active on `mod` (`mt-opts` slot 7).
xa_cmod_strict_c_abi_p(Mod) ->
    Mo = xa_cmod_mt_opts(Mod),
    ((is_list(Mo) andalso Mo =/= []) andalso (not al_null(xa_nth_safe(7, Mo)))).

%% Return `cflags` with slot 9 (`mt-opts`) attached while preserving slots 0..8, slot 10 (`acr-preempt`) and slot 11.
xa_cflags_with_mt(Cflags, MtOpts) ->
    case (MtOpts =:= nil orelse MtOpts =:= []) of
        true -> Cflags;
        false ->
            Acr = xa_nth_safe(10, Cflags),
            xa_cflags_keep11(
                case (not (Acr =:= nil orelse Acr =:= [])) of
                    true ->
                        [
                            xa_nth_safe(0, Cflags),
                            xa_nth_safe(1, Cflags),
                            xa_nth_safe(2, Cflags),
                            xa_nth_safe(3, Cflags),
                            xa_nth_safe(4, Cflags),
                            xa_nth_safe(5, Cflags),
                            xa_nth_safe(6, Cflags),
                            xa_nth_safe(7, Cflags),
                            xa_nth_safe(8, Cflags),
                            MtOpts,
                            Acr
                        ];
                    false ->
                        [
                            xa_nth_safe(0, Cflags),
                            xa_nth_safe(1, Cflags),
                            xa_nth_safe(2, Cflags),
                            xa_nth_safe(3, Cflags),
                            xa_nth_safe(4, Cflags),
                            xa_nth_safe(5, Cflags),
                            xa_nth_safe(6, Cflags),
                            xa_nth_safe(7, Cflags),
                            xa_nth_safe(8, Cflags),
                            MtOpts
                        ]
                end,
                Cflags
            )
    end.

%% Report whether ACR preemption is active on `mod` (`cflags` slot 10).
xa_cmod_acr_preempt_p(Mod) ->
    (not al_null(xa_nth_safe(10, xa_cmod_cflags(Mod)))).

%% Return `mod` with `cflags` slot 10 (`acr-preempt`) set while preserving slots 0..9 and slot 11.
xa_cmod_with_acr_preempt(Mod) ->
    Cf = xa_cmod_cflags(Mod),
    xa_cmod_set_cflags(
        Mod,
        xa_cflags_keep11(
            [
                xa_nth_safe(0, Cf),
                xa_nth_safe(1, Cf),
                xa_nth_safe(2, Cf),
                xa_nth_safe(3, Cf),
                xa_nth_safe(4, Cf),
                xa_nth_safe(5, Cf),
                xa_nth_safe(6, Cf),
                xa_nth_safe(7, Cf),
                xa_nth_safe(8, Cf),
                xa_nth_safe(9, Cf),
                true
            ],
            Cf
        )
    ).

%% Compute and cache per-function return-value counts in `cflags` once when `--trace` is active.
xa_trace_cache_retcounts(Mod) ->
    case al_null(xa_cmod_trace_fn(Mod)) of
        true -> Mod;
        false ->
            Cf = xa_cmod_cflags(Mod),
            xa_cmod_set_cflags(
                Mod,
                xa_cflags_keep11(
                    xa_cflags_with_tc(
                        [
                            al_nth(0, Cf),
                            al_nth(1, Cf),
                            al_nth(2, Cf),
                            al_nth(3, Cf),
                            xa_trace_retcounts(Mod),
                            xa_nth_safe(5, Cf),
                            nil,
                            xa_nth_safe(7, Cf)
                        ],
                        xa_nth_safe(6, Cf),
                        xa_nth_safe(8, Cf)
                    ),
                    Cf
                )
            )
    end.

%% Query the number of return value lanes a traced function can produce (1 for scalar, or inferred MV capacity).
xa_trace_retcnt(Name, Params, Body, Mod) ->
    case (xa_cmod_declared_retcnt(Name, Mod) =:= 1) of
        true -> 1;
        false ->
            Cached = xa_nth_safe(4, xa_cmod_cflags(Mod)),
            Counts = case (Cached =:= nil orelse Cached =:= []) of
                true -> xa_trace_retcounts(Mod);
                false -> Cached
            end,
            xa_air_l_retcnt_capacity(xa_air_l_infer_fn_retcnt(Body, xa_be_leaf_sp_ty_list(Params, nil), Counts))
    end.

%% Generate synthetic `__xa_tr_rN` local variable names to capture all return lanes of a traced function.
xa_trace_result_names(N, Idx, Acc) ->
    case (Idx >= N) of
        true -> lists:reverse(Acc);
        false -> xa_trace_result_names(N, al_wrap((Idx + 1)), al_cons(al_sym(("__xa_tr_r" ++ al_str(Idx))), Acc))
    end.

%% Rewrite a function body into a `--trace` wrapper that times execution and logs JSON `TRACE {...}` to stderr while preserving MV returns.
xa_wrap_trace_body(Fname, Params, Tparams, Body, Retcnt) ->
    Pbnds = xa_air_l_ap_binds(Params, Tparams, nil),
    BodyExpr = case (Pbnds =:= nil orelse Pbnds =:= []) of
        true -> case (Body =:= nil orelse Body =:= []) of
            true -> nil;
            false -> case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> ['let' | al_cons(nil, Body)]
            end
        end;
        false -> case (Body =:= nil orelse Body =:= []) of
            true -> ['let', Pbnds, nil];
            false -> ['let' | al_cons(Pbnds, Body)]
        end
    end,
    Efn = xa_json_esc_str(Fname),
    Results = xa_trace_result_names(Retcnt, 0, nil),
    Primary = al_car(Results),
    Emit = [
        'print-err',
        [
            cat,
            ("TRACE {\"fn\":\"" ++ (Efn ++ "\",\"args\":")),
            [
                cat,
                '__xa_tr_args',
                [
                    cat,
                    ",\"ret\":",
                    [
                        cat,
                        ['xa-std-json-str', ['format-sexp', Primary]],
                        [cat, ",\"ns\":", [cat, [str, ['-', ['sys-time-ns'], '__xa_tr_t0']], "}"]]
                    ]
                ]
            ]
        ]
    ],
    ResultExpr = case (Retcnt =:= 1) of
        true -> ['let', [[Primary, BodyExpr]], Emit, Primary];
        false -> ['mv-let', Results, BodyExpr, Emit, al_cons(values, Results)]
    end,
    [
        [
            'let',
            [['__xa_tr_args', ['xa-std-json-str', ['format-sexp', al_cons(list, Tparams)]]]],
            ['let', [['__xa_tr_t0', ['sys-time-ns']]], ResultExpr]
        ]
    ].

%% Wrap a function's parameters and body with `--trace` logging if its name matches the active trace filter.
xa_maybe_trace_fn(Fname, Params, Body, Mod) ->
    case al_truthy(xa_trace_matches_p(xa_cmod_trace_fn(Mod), Fname)) of
        true ->
            Tparams = xa_trace_fresh_params(Params, 0, nil),
            Retcnt = xa_trace_retcnt(Fname, Params, Body, Mod),
            al_cons(Tparams, xa_wrap_trace_body(Fname, Params, Tparams, Body, Retcnt));
        false -> al_cons(Params, Body)
    end.

%% Build a module-scoped or XAO-prefixed internal symbol label for literals, strings, symbols, or quotes.
xa_obj_sym(Pfx, Id, Mod) ->
    Op = xa_cmod_xcmobjpfx(Mod),
    case (al_len(Op) =:= 0) of
        true -> (Pfx ++ al_str(Id));
        false -> xa_cat3(Op, Pfx, al_str(Id))
    end.

%% Check whether a function name is module-private (`defun-local`/`def-`) in the current compilation unit.
xa_is_local_fn_p(Fname, Mod) ->
    Hit = xa_sb_get(Fname, xa_cmod_xcmlocals(Mod)),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false -> al_cdr(Hit)
    end.

%% Resolve the assembly/link label for a function entry point in standalone or XAO object-module mode.
xa_fn_lbl_of(Fid, Fname, Mod) ->
    Op = xa_cmod_xcmobjpfx(Mod),
    case (al_len(Op) =:= 0) of
        true -> ("xfn_" ++ al_str(Fid));
        false -> case al_truthy(xa_is_local_fn_p(Fname, Mod)) of
            true -> xa_cat3(Op, "xfn:", Fname);
            false -> ("xfn:" ++ Fname)
        end
    end.

%% Resolve the static closure-object label for a top-level function in standalone or XAO object-module mode.
xa_clo_lbl_of(Fid, Fname, Mod) ->
    Op = xa_cmod_xcmobjpfx(Mod),
    case (al_len(Op) =:= 0) of
        true -> ("xclo_" ++ al_str(Fid));
        false -> case al_truthy(xa_is_local_fn_p(Fname, Mod)) of
            true -> xa_cat3(Op, "xclo:", Fname);
            false -> ("xclo:" ++ Fname)
        end
    end.

%% Reserve one stack spill slot in the function context and advance the high-water max-slot watermark.
xa_ctx_alloc_slot(Ctx) ->
    S = xa_fnctx_xfcslot(Ctx),
    Ns = (S + 1),
    Mx = xa_max2(xa_fnctx_xfcmaxslot(Ctx), Ns),
    Nctx = xa_fnctx_upd(Ctx, ':slot', Ns, ':maxslot', Mx),
    al_cons(S, Nctx).

%% Reserve a contiguous run of stack spill slots in the function context and update the max-slot watermark.
xa_ctx_alloc_slots(Cnt, Ctx) ->
    S = xa_fnctx_xfcslot(Ctx),
    Ns = (S + Cnt),
    Mx = xa_max2(xa_fnctx_xfcmaxslot(Ctx), Ns),
    Nctx = xa_fnctx_upd(Ctx, ':slot', Ns, ':maxslot', Mx),
    al_cons(S, Nctx).

%% Rewind the active stack-slot cursor after a scoped subexpression while preserving the max-slot watermark.
xa_ctx_restore_slot(Saved, Ctx) ->
    xa_fnctx_upd(Ctx, ':slot', Saved).

%% Materialize an integer literal into a target register, using a tagged fixnum immediate or an interned bignum load.
xa_cg_int_into(N, Reg, Mod) ->
    case al_truthy(xa_fixnum_fits(N)) of
        true -> xa_cg_int_fix_into(N, Reg, Mod);
        false ->
            Pair = xa_cmod_intern_big(al_str(N), Mod),
            Bid = al_car(Pair),
            Mod2 = al_cdr(Pair),
            Lbl = xa_obj_sym("xbig_", Bid, Mod2),
            xa_emit(Mod2, mov_rrip(Reg, Lbl))
    end.

%% Load a small integer literal as a shifted tagged fixnum (n * 8) directly into a register.
xa_cg_int_fix_into(N, Reg, Mod) ->
    N8 = (N * 8),
    xa_emit(Mod, mov_ri(Reg, N8)).

%% Materialize an integer literal into the primary result register rax.
xa_cg_int(N, Mod) ->
    xa_cg_int_into(N, 0, Mod).

%% Materialize a string literal into a register, loading the static empty-string singleton or an interned tagged string pointer.
xa_cg_str_into(S, Reg, Mod) ->
    case (al_len(S) =:= 0) of
        true -> xa_emit(Mod, mov_rrip(Reg, "rt_val_empty_str"));
        false ->
            Pair = xa_cmod_intern_str(S, Mod),
            Sid = al_car(Pair),
            Mod2 = al_cdr(Pair),
            Lbl = xa_obj_sym("xstr_", Sid, Mod2),
            Mod3 = xa_emit(Mod2, lea_rip(Reg, Lbl)),
            xa_emit(Mod3, add_ri(Reg, 2))
    end.

%% Materialize a string literal into rax.
xa_cg_str(S, Mod) ->
    xa_cg_str_into(S, 0, Mod).

%% Materialize a case-folded symbol literal into a register from the interned symbol table or rt_val_t.
xa_cg_sym_lit_into(Sname, Reg, Mod) ->
    Low = string:lowercase(Sname),
    case (Low =:= "t") of
        true -> xa_emit(Mod, mov_rrip(Reg, "rt_val_t"));
        false ->
            Pair = xa_cmod_intern_sym(Low, Mod),
            Sid = al_car(Pair),
            Mod2 = al_cdr(Pair),
            Lbl = xa_obj_sym("xsym_", Sid, Mod2),
            xa_emit(Mod2, mov_rrip(Reg, Lbl))
    end.

%% Materialize a symbol literal into rax.
xa_cg_sym_lit(Sname, Mod) ->
    xa_cg_sym_lit_into(Sname, 0, Mod).

%% True when every symbol name in `symord` fits a 1-byte length prefix (`<= 255` bytes) for O(1)-length startup interning.
% local
% -spec xa_init_syms_len_ok_p(any()) -> boolean().
xa_init_syms_len_ok_p(Symord) ->
    case (Symord =:= nil orelse Symord =:= []) of
        true -> true;
        false -> case (al_len(al_cdr(al_car(Symord))) =< 255) of
            true -> xa_init_syms_len_ok_p(al_cdr(Symord));
            false -> nil
        end
    end.

%% True when `symord` uses the compact length-prefixed startup intern loop (`>= 4` symbols, all `<= 255` bytes).
% local
% -spec xa_init_syms_loop_p(any()) -> boolean().
xa_init_syms_loop_p(Symord) ->
    N = xa_list_len(Symord),
    case (N >= 4) of
        true ->
            case (al_wrap((N * 8)) =< 2147483640) of true -> xa_init_syms_len_ok_p(Symord); false -> nil end;
        false -> nil
    end.

%% Emit unrolled startup code interning every module symbol literal directly onto a reverse IR accumulator.
% local
xa_init_syms_unrolled(Symord, Objpfx, Buf) ->
    case (Symord =:= nil orelse Symord =:= []) of
        true -> Buf;
        false ->
            Ent = al_car(Symord),
            Sid = al_car(Ent),
            Nm = al_cdr(Ent),
            Idstr = al_str(Sid),
            Slbl = case (al_len(Objpfx) =:= 0) of
                true -> ("xsym_" ++ Idstr);
                false -> xa_cat3(Objpfx, "xsym_", Idstr)
            end,
            Nlbl = case (al_len(Objpfx) =:= 0) of
                true -> ("xsymn_" ++ Idstr);
                false -> xa_cat3(Objpfx, "xsymn_", Idstr)
            end,
            B1 = xa_asm(Buf, lea_rip(7, Nlbl), mov_ri(6, al_len(Nm)), call("rt_intern_buf"), mov_ripr(Slbl, 0)),
            xa_init_syms_unrolled(al_cdr(Symord), Objpfx, B1)
    end.

%% Emit startup code interning every module symbol literal onto `buf`: uses one compact GC-safe O(1)-length loop
%% over contiguous `xsym_*` slots and 1-byte length-prefixed packed `xsymn_*` C-strings when `xa-init-syms-loop-p`
%% holds (zero strlen loop; `rbx` = slot offset and `r14` = byte offset << 3 stay valid fixnums across `rt_intern_buf`).
xa_init_syms_buf(Symord, Objpfx, Buf) ->
    case al_truthy(xa_init_syms_loop_p(Symord)) of
        true ->
            N = xa_list_len(Symord),
            Id0 = al_str(al_car(al_car(Symord))),
            Slbl0 = case (al_len(Objpfx) =:= 0) of
                true -> ("xsym_" ++ Id0);
                false -> xa_cat3(Objpfx, "xsym_", Id0)
            end,
            Nlbl0 = case (al_len(Objpfx) =:= 0) of
                true -> ("xsymn_" ++ Id0);
                false -> xa_cat3(Objpfx, "xsymn_", Id0)
            end,
            LLp = (".Lsi_lp_" ++ Objpfx),
            LDn = (".Lsi_dn_" ++ Objpfx),
            xa_asm(
                Buf,
                mov_ri(3, 0),
                mov_ri(14, 0),
                label(LLp),
                cmp_ri(3, al_wrap((N * 8))),
                jcc("ae", LDn),
                lea_rip(7, Nlbl0),
                mov_rr(10, 14),
                shr_ri(10, 3),
                add_rr(7, 10),
                movzx_rm8(6, 7, -1),
                lea_rm(11, 6, 2),
                shl_ri(11, 3),
                add_rr(14, 11),
                call("rt_intern_buf"),
                lea_rip(11, Slbl0),
                add_rr(11, 3),
                mov_mr(11, 0, 0),
                add_ri(3, 8),
                jmp(LLp),
                label(LDn),
                mov_ri(3, 7),
                mov_ri(14, 7)
            );
        false -> xa_init_syms_unrolled(Symord, Objpfx, Buf)
    end.

%% Emit startup code parsing every module bignum literal directly onto a reverse IR accumulator without copying `mod`.
xa_init_bigs_buf(Bigord, Objpfx, Buf) ->
    case (Bigord =:= nil orelse Bigord =:= []) of
        true -> Buf;
        false ->
            Ent = al_car(Bigord),
            Bid = al_car(Ent),
            Dec = al_cdr(Ent),
            Idstr = al_str(Bid),
            Blbl = case (al_len(Objpfx) =:= 0) of
                true -> ("xbig_" ++ Idstr);
                false -> xa_cat3(Objpfx, "xbig_", Idstr)
            end,
            Nlbl = case (al_len(Objpfx) =:= 0) of
                true -> ("xbign_" ++ Idstr);
                false -> xa_cat3(Objpfx, "xbign_", Idstr)
            end,
            B1 = xa_asm(Buf, lea_rip(7, Nlbl), mov_ri(6, al_len(Dec)), call("rt_cstr_to_num"), mov_ripr(Blbl, 0)),
            xa_init_bigs_buf(al_cdr(Bigord), Objpfx, B1)
    end.

%% Format a quote/literal data label from prefix, numeric id, and optional XAO object prefix.
xa_init_qenv_lbl(Pfx, Id, Objpfx) ->
    case (al_len(Objpfx) =:= 0) of
        true -> (Pfx ++ al_str(Id));
        false -> xa_cat3(Objpfx, Pfx, al_str(Id))
    end.

%% Prepends reversed list `rxs` onto worklist `stk` as `(elem . slot)` entries so elements visit in forward order.
xa_init_preintern_push_rev(Rxs, Slot, Stk) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Stk;
        false -> xa_init_preintern_push_rev(al_cdr(Rxs), Slot, al_cons(al_cons(al_car(Rxs), Slot), Stk))
    end.

%% Explicit-stack pre-interner walking quoted datums in exact emission order without recursing on the compiler stack.
xa_init_preintern_loop(Stk, Maxs, W, Mod) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [Maxs, W, Mod];
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Qv = al_car(It),
            Slot = al_cdr(It),
            case (Qv =:= nil orelse Qv =:= []) of
                true -> xa_init_preintern_loop(Rem, Maxs, al_wrap((W + 1)), Mod);
                false -> case is_number(Qv) of
                    true -> xa_init_preintern_loop(
                        Rem,
                        Maxs,
                        al_wrap((W + 1)),
                        case al_truthy(xa_fixnum_fits(Qv)) of
                            true -> Mod;
                            false -> al_cdr(xa_cmod_intern_big(al_str(Qv), Mod))
                        end
                    );
                    false -> case is_list(Qv) of
                        true -> xa_init_preintern_loop(
                            Rem,
                            Maxs,
                            al_wrap((W + 1)),
                            case (al_len(Qv) =:= 0) of
                                true -> Mod;
                                false -> al_cdr(xa_cmod_intern_str(Qv, Mod))
                            end
                        );
                        false -> case is_atom(Qv) of
                            true -> Low = string:lowercase(al_str(Qv)),
                            xa_init_preintern_loop(
                                Rem,
                                Maxs,
                                al_wrap((W + 1)),
                                case (Low =:= "t") of
                                    true -> Mod;
                                    false -> al_cdr(xa_cmod_intern_sym(Low, Mod))
                                end
                            );
                            false -> case is_float(Qv) of
                                true -> xa_init_preintern_loop(Rem, Maxs, al_wrap((W + 2)), Mod);
                                false -> case al_null((is_list(Qv) andalso Qv =/= [])) of
                                    true -> error(("Unsupported quoted literal value: " ++ format_sexp(Qv)));
                                    false -> case (is_atom(al_car(Qv)) andalso (al_str(al_car(Qv)) =:= "__xa_vec_lit")) of
                                        true -> Elems = al_cdr(Qv),
                                        case (xa_chk_plen(Elems, 0) < 0) of
                                            true -> error("Malformed vector literal: improper argument list");
                                            false ->
                                                N = xa_list_len(Elems),
                                                case (N =:= 0) of
                                                    true -> xa_init_preintern_loop(Rem, Maxs, al_wrap((W + 3)), Mod);
                                                    false ->
                                                        Slot1 = case al_truthy(xa_init_qvec_staged_p(Slot, N)) of
                                                            true -> al_wrap((Slot + N));
                                                            false -> al_wrap((Slot + 1))
                                                        end,
                                                        Max1 = case (Slot1 > Maxs) of
                                                            true -> Slot1;
                                                            false -> Maxs
                                                        end,
                                                        xa_init_preintern_loop(
                                                            xa_init_preintern_push_rev(lists:reverse(Elems), Slot1, Rem),
                                                            Max1,
                                                            al_wrap((W + 3)),
                                                            Mod
                                                        )
                                                end
                                        end;
                                        false -> case (is_atom(al_car(Qv)) andalso (al_str(al_car(Qv)) =:= "__xa_map_lit")) of
                                            true -> xa_init_preintern_loop(al_cons(al_cons(al_cdr(Qv), Slot), Rem), Maxs, al_wrap((W + 2)), Mod);
                                            false -> Sp = xa_be_a64_q_list_split(Qv, nil),
                                            Revs = al_car(Sp),
                                            Tail = al_cdr(Sp),
                                            Slot1_1 = al_wrap((Slot + 1)),
                                            Max1_1 = case (Slot1_1 > Maxs) of
                                                true -> Slot1_1;
                                                false -> Maxs
                                            end,
                                            Stk1 = al_cons(al_cons(Tail, Slot1_1), xa_init_preintern_push_rev(lists:reverse(Revs), Slot1_1, Rem)),
                                            xa_init_preintern_loop(Stk1, Max1_1, al_wrap((W + 1)), Mod)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Pre-intern every symbol, string, and bignum inside a quoted datum and return `(maxs weight mod)` without emitting IR.
xa_init_preintern_qval(Qv, Slot, Maxs, W, Mod) ->
    xa_init_preintern_loop([al_cons(Qv, Slot)], Maxs, W, Mod).

%% Pre-intern all module quotes in emission order, returning `(maxs total-weight weighted-quos mod)`.
xa_init_preintern_quotes(Quos, Slot, Maxs, Totw, Wacc, Mod) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> [Maxs, Totw, lists:reverse(Wacc), Mod];
        false ->
            Ent = al_car(Quos),
            R = xa_init_preintern_qval(al_cdr(Ent), Slot, Maxs, 0, Mod),
            Nmax = al_nth(0, R),
            Qw = al_nth(1, R),
            Nmod = al_nth(2, R),
            xa_init_preintern_quotes(
                al_cdr(Quos),
                Slot,
                Nmax,
                al_wrap((Totw + Qw)),
                al_cons(al_cons(Qw, Ent), Wacc),
                Nmod
            )
    end.

%% Emit a pre-interned string literal load into register `reg` as pre-normalized numeric IR onto a reverse accumulator.
xa_init_emit_str_buf(S, Reg, Qenv, Acc) ->
    case (al_len(S) =:= 0) of
        true -> al_cons([16, Reg, "rt_val_empty_str"], Acc);
        false ->
            Lbl = xa_init_qenv_lbl("xstr_", maps:get(S, al_at(Qenv, 1), nil), al_at(Qenv, 3)),
            [[11, Reg, 2] | al_cons([15, Reg, Lbl], Acc)]
    end.

%% Test whether a quoted datum can load directly into any GPR without runtime calls, GC, or clobbering rax/rsi.
xa_init_qval_atom_p(Qv) ->
    ((Qv =:= nil orelse Qv =:= []) orelse
        (is_number(Qv) andalso (not is_float(Qv))) orelse
        is_list(Qv) orelse
        is_atom(Qv)).

%% Emit a pre-interned atom (nil, int, str, sym) directly into GPR `dst` onto a reverse IR accumulator.
xa_init_emit_qatom_dst(Qv, Dst, Qenv, Acc) ->
    case (Qv =:= nil orelse Qv =:= []) of
        true -> al_cons([4, Dst, 7], Acc);
        false -> case (is_number(Qv) andalso (not is_float(Qv))) of
            true -> case al_truthy(xa_fixnum_fits(Qv)) of
                true -> al_cons([4, Dst, (Qv * 8)], Acc);
                false ->
                    Lbl = xa_init_qenv_lbl("xbig_", maps:get(al_str(Qv), al_at(Qenv, 2), nil), al_at(Qenv, 3)),
                    al_cons([16, Dst, Lbl], Acc)
            end;
            false -> case is_list(Qv) of
                true -> xa_init_emit_str_buf(Qv, Dst, Qenv, Acc);
                false -> Low = string:lowercase(al_str(Qv)),
                case (Low =:= "t") of
                    true -> al_cons([16, Dst, "rt_val_t"], Acc);
                    false ->
                        Lbl_1 = xa_init_qenv_lbl("xsym_", maps:get(Low, al_at(Qenv, 0), nil), al_at(Qenv, 3)),
                        al_cons([16, Dst, Lbl_1], Acc)
                end
            end
        end
    end.

%% Tail-recursively emit remaining reversed list elements onto the running tail in `rax`, spilling only before compound cars.
xa_init_emit_qlist_step(Revs, Toff, Slot1, Qenv, Acc, Kstk) ->
    case (Revs =:= nil orelse Revs =:= []) of
        true -> xa_init_emit_qval_cont(Kstk, Qenv, Acc);
        false ->
            El = al_car(Revs),
            case al_truthy(xa_init_qval_atom_p(El)) of
                true ->
                    A1 = al_cons([1, 6, 0], Acc),
                    A2 = xa_init_emit_qatom_dst(El, 7, Qenv, A1),
                    A3 = al_cons([9, "rt_b_cons"], A2),
                    xa_init_emit_qlist_step(al_cdr(Revs), Toff, Slot1, Qenv, A3, Kstk);
                false ->
                    xa_init_emit_qval_eval(
                        El,
                        7,
                        Slot1,
                        Qenv,
                        al_cons([3, 5, Toff, 0], Acc),
                        al_cons(['list-r', al_cdr(Revs), Toff, Slot1], Kstk)
                    )
            end
    end.

%% Continuation dispatcher for `xa-init-emit-qval-eval` keeping deep nested quoted datums in O(1) compiler stack.
xa_init_emit_qval_cont(Kstk, Qenv, Acc) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Acc;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Tag = al_car(Fr),
            case (Tag =:= dst) of
                true -> xa_init_emit_qval_cont(Rem, Qenv, al_cons([1, al_nth(1, Fr), 0], Acc));
                false -> case (Tag =:= map) of
                    true -> xa_init_emit_qval_cont(Rem, Qenv, al_cons([9, "rt_b_map_from_pairs"], Acc));
                    false -> case (Tag =:= 'vec-s') of
                        true -> Rest = al_nth(1, Fr),
                        Sl = al_nth(2, Fr),
                        Slot1 = al_nth(3, Fr),
                        N = al_nth(4, Fr),
                        Topsl = al_nth(5, Fr),
                        A1 = al_cons([3, 5, xa_slot_off(al_nth(2, Fr)), 0], Acc),
                        case (Rest =:= nil orelse Rest =:= []) of
                            true ->
                                xa_init_emit_qval_cont(
                                    Rem,
                                    Qenv,
                                    [[9, "rt_b_vec"] | [[14, 6, 5, xa_slot_off(Topsl)] | al_cons([4, 7, N], A1)]]
                                );
                            false ->
                                xa_init_emit_qval_eval(
                                    al_car(Rest),
                                    0,
                                    Slot1,
                                    Qenv,
                                    A1,
                                    al_cons(['vec-s', al_cdr(Rest), al_wrap((Sl - 1)), Slot1, N, Topsl], Rem)
                                )
                        end;
                        false -> case (Tag =:= 'vec-h') of
                            true -> Rest_1 = al_nth(1, Fr),
                            I = al_nth(2, Fr),
                            Voff = al_nth(3, Fr),
                            Slot1_1 = al_nth(4, Fr),
                            A1_1 = [[9, "rt_rem_slot"] | [[11, 7, al_wrap((11 + al_wrap((8 * I))))] | al_cons([2, 7, 5, Voff], Acc)]],
                            case (Rest_1 =:= nil orelse Rest_1 =:= []) of
                                true -> xa_init_emit_qval_cont(Rem, Qenv, al_cons([2, 0, 5, Voff], A1_1));
                                false ->
                                    xa_init_emit_qval_eval(
                                        al_car(Rest_1),
                                        6,
                                        Slot1_1,
                                        Qenv,
                                        A1_1,
                                        al_cons(['vec-h', al_cdr(Rest_1), al_wrap((I + 1)), Voff, Slot1_1], Rem)
                                    )
                            end;
                            false -> case (Tag =:= 'list-a') of
                                true -> A1_2 = al_cons([9, "rt_b_cons"], xa_init_emit_qatom_dst(al_nth(1, Fr), 7, Qenv, Acc)),
                                xa_init_emit_qlist_step(al_nth(2, Fr), al_nth(3, Fr), al_nth(4, Fr), Qenv, A1_2, Rem);
                                false -> case (Tag =:= 'list-c') of
                                    true -> xa_init_emit_qval_eval(
                                        al_nth(1, Fr),
                                        7,
                                        al_nth(4, Fr),
                                        Qenv,
                                        al_cons([3, 5, al_nth(3, Fr), 0], Acc),
                                        al_cons(['list-r', al_nth(2, Fr), al_nth(3, Fr), al_nth(4, Fr)], Rem)
                                    );
                                    false -> A1_3 = [[9, "rt_b_cons"] | al_cons([2, 6, 5, al_nth(2, Fr)], Acc)],
                                    xa_init_emit_qlist_step(al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), Qenv, A1_3, Rem)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Explicit-stack evaluator emitting pre-normalized numeric IR for any quoted datum into GPR `dst`.
xa_init_emit_qval_eval(Qv, Dst, Slot, Qenv, Acc, Kstk) ->
    case al_truthy(xa_init_qval_atom_p(Qv)) of
        true -> xa_init_emit_qval_cont(Kstk, Qenv, xa_init_emit_qatom_dst(Qv, Dst, Qenv, Acc));
        false -> case is_float(Qv) of
            true -> A1 = [[9, "rt_f64_box"] | [[79, 0, 0] | al_cons([4, 0, xa_be_a64_f64_to_bits(Qv)], Acc)]],
            A2 = case (Dst =:= 0) of
                true -> A1;
                false -> al_cons([1, Dst, 0], A1)
            end,
            xa_init_emit_qval_cont(Kstk, Qenv, A2);
            false -> case al_null((is_list(Qv) andalso Qv =/= [])) of
                true -> error(("Unsupported quoted literal value: " ++ format_sexp(Qv)));
                false -> case (is_atom(al_car(Qv)) andalso (al_str(al_car(Qv)) =:= "__xa_vec_lit")) of
                    true -> Elems = al_cdr(Qv),
                    N = xa_list_len(Elems),
                    K0 = case (Dst =:= 0) of
                        true -> Kstk;
                        false -> al_cons([dst, Dst], Kstk)
                    end,
                    case (N =:= 0) of
                        true -> xa_init_emit_qval_cont(K0, Qenv, [[9, "rt_b_vec"] | [[4, 6, 0] | al_cons([4, 7, 0], Acc)]]);
                        false -> case al_truthy(xa_init_qvec_staged_p(Slot, N)) of
                            true -> Slot1 = al_wrap((Slot + N)),
                            Topsl = al_wrap((Slot1 - 1)),
                            xa_init_emit_qval_eval(
                                al_car(Elems),
                                0,
                                Slot1,
                                Qenv,
                                Acc,
                                al_cons(['vec-s', al_cdr(Elems), Topsl, Slot1, N, Topsl], K0)
                            );
                            false -> Voff = xa_slot_off(Slot),
                            A1_1 = [[3, 5, Voff, 0] | [[9, "rt_w2p_alloc_vec_nil"] | al_cons([4, 7, N], Acc)]],
                            xa_init_emit_qval_eval(
                                al_car(Elems),
                                6,
                                al_wrap((Slot + 1)),
                                Qenv,
                                A1_1,
                                al_cons(['vec-h', al_cdr(Elems), 0, Voff, al_wrap((Slot + 1))], K0)
                            )
                        end
                    end;
                    false -> case (is_atom(al_car(Qv)) andalso (al_str(al_car(Qv)) =:= "__xa_map_lit")) of
                        true -> K0_1 = case (Dst =:= 0) of
                            true -> Kstk;
                            false -> al_cons([dst, Dst], Kstk)
                        end,
                        xa_init_emit_qval_eval(al_cdr(Qv), 7, Slot, Qenv, Acc, al_cons([map], K0_1));
                        false -> K0_2 = case (Dst =:= 0) of
                            true -> Kstk;
                            false -> al_cons([dst, Dst], Kstk)
                        end,
                        Sp = xa_be_a64_q_list_split(Qv, nil),
                        Revs = al_car(Sp),
                        Tail = al_cdr(Sp),
                        Toff = xa_slot_off(Slot),
                        Slot1_1 = al_wrap((Slot + 1)),
                        El0 = al_car(Revs),
                        case al_truthy(xa_init_qval_atom_p(El0)) of
                            true ->
                                xa_init_emit_qval_eval(
                                    Tail,
                                    6,
                                    Slot1_1,
                                    Qenv,
                                    Acc,
                                    al_cons(['list-a', El0, al_cdr(Revs), Toff, Slot1_1], K0_2)
                                );
                            false ->
                                xa_init_emit_qval_eval(
                                    Tail,
                                    0,
                                    Slot1_1,
                                    Qenv,
                                    Acc,
                                    al_cons(['list-c', El0, al_cdr(Revs), Toff, Slot1_1], K0_2)
                                )
                        end
                    end
                end
            end
        end
    end.

%% Emit pre-normalized numeric IR materializing a pre-interned quoted datum into GPR `dst` (0=rax, 6=rsi, 7=rdi).
xa_init_emit_qval_dst(Qv, Dst, Slot, Qenv, Acc) ->
    xa_init_emit_qval_eval(Qv, Dst, Slot, Qenv, Acc, nil).

%% Emit IR materializing a pre-interned quoted datum into `rax` directly onto a reverse IR accumulator.
xa_init_emit_qval_buf(Qv, Slot, Qenv, Acc) ->
    xa_init_emit_qval_dst(Qv, 0, Slot, Qenv, Acc).

%% Stream-compile a slice of quotes one quote at a time directly from pre-normalized label-free IR into `csst`.
xa_init_par_quotes_loop(Quos, Slot, O2p, Qenv, Csst) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> Csst;
        false ->
            Ent = al_car(Quos),
            Qid = al_car(Ent),
            Qv = al_cdr(Ent),
            Qlbl = xa_init_qenv_lbl("xq_", Qid, al_at(Qenv, 3)),
            A1 = xa_init_emit_qval_dst(Qv, 0, Slot, Qenv, nil),
            A2 = al_cons([17, Qlbl, 0], A1),
            Ir = lists:reverse(A2),
            Nsst = xa_stream_add_fn_ir_norm(Ir, al_car(Csst), 0, al_nth(1, Csst), al_nth(2, Csst)),
            xa_init_par_quotes_loop(al_cdr(Quos), Slot, O2p, Qenv, Nsst)
    end.

%% `pmap-vec` worker compiling one contiguous weight-balanced quote chunk into packed `(cpos plen pvec rels)` bytes.
xa_init_par_quote_chunk(Task) ->
    Quos = al_nth(0, Task),
    Slot = al_nth(1, Task),
    O2p = al_nth(2, Task),
    Qenv = al_nth(3, Task),
    Csst = xa_init_par_quotes_loop(Quos, Slot, O2p, Qenv, xa_stream_new(0, nil)),
    Cpos = al_car(Csst),
    Packed = xa_par_pack_cacc(al_nth(2, Csst), 0, nil, nil),
    [Cpos, al_nth(0, Packed), al_nth(1, Packed), al_nth(2, Packed)].

%% Partition weighted quotes into up to `remk` contiguous order-preserving chunks balanced by node weight.
xa_init_split_wquos(Wquos, Remk, Target, Cur, Curw, Acc) ->
    case (Wquos =:= nil orelse Wquos =:= []) of
        true -> lists:reverse(case (Cur =:= nil orelse Cur =:= []) of
    true -> Acc;
    false -> al_cons(lists:reverse(Cur), Acc)
end);
        false -> case (Remk =< 1) of
            true -> xa_init_split_wquos(al_cdr(Wquos), 1, Target, al_cons(al_cdr(al_car(Wquos)), Cur), Curw, Acc);
            false -> It = al_car(Wquos),
            W = al_car(It),
            Ent = al_cdr(It),
            Nw = al_wrap((Curw + W)),
            case ((not (Cur =:= nil orelse Cur =:= [])) andalso (Nw >= Target)) of
                true ->
                    xa_init_split_wquos(
                        al_cdr(Wquos),
                        al_wrap((Remk - 1)),
                        Target,
                        [Ent],
                        W,
                        al_cons(lists:reverse(Cur), Acc)
                    );
                false -> xa_init_split_wquos(al_cdr(Wquos), Remk, Target, al_cons(Ent, Cur), Nw, Acc)
            end
        end
    end.

%% Append packed quote chunks onto streaming assembler state `sst` in exact order without unpacking into cons cells.
xa_init_merge_qchunks(ResVec, Idx, N, Vbase, Pos, Gtbl, Acc) ->
    case (Idx >= N) of
        true -> [Pos, Gtbl, Acc];
        false ->
            Ch = al_at(ResVec, Idx),
            Cpos = al_nth(0, Ch),
            Plen = al_nth(1, Ch),
            Pvec = al_nth(2, Ch),
            Rels = al_nth(3, Ch),
            Cvbase = al_wrap((Vbase + Pos)),
            Nacc = case (Plen =:= 0) of
                true -> Acc;
                false -> al_cons(al_vec([Pvec, Plen, Rels, Cvbase]), Acc)
            end,
            xa_init_merge_qchunks(ResVec, al_wrap((Idx + 1)), N, Vbase, al_wrap((Pos + Cpos)), Gtbl, Nacc)
    end.

%% Stream pre-interned quotes sequentially on the main thread when total quote weight is small (avoids a pmap-vec barrier).
xa_init_stream_seq_quotes(Quos, Slot, Qenv, Vbase, Sst) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> Sst;
        false ->
            Ent = al_car(Quos),
            Qlbl = xa_init_qenv_lbl("xq_", al_car(Ent), al_at(Qenv, 3)),
            A1 = xa_init_emit_qval_dst(al_cdr(Ent), 0, Slot, Qenv, nil),
            Ir = lists:reverse(al_cons([17, Qlbl, 0], A1)),
            Nsst = xa_stream_add_fn_ir_norm(Ir, al_car(Sst), Vbase, al_nth(1, Sst), al_nth(2, Sst)),
            xa_init_stream_seq_quotes(al_cdr(Quos), Slot, Qenv, Vbase, Nsst)
    end.

%% Build a vector of parallel worker tasks from partitioned chunks and three shared context args.
xa_init_mk_qtasks(Chunks, Slot, O2p, Qenv, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_init_mk_qtasks(al_cdr(Chunks), Slot, O2p, Qenv, al_cons([al_car(Chunks), Slot, O2p, Qenv], Acc))
    end.

%% Compile pre-interned weighted quotes in parallel chunks when total weight justifies thread-pool dispatch, else sequentially.
xa_init_stream_par_quotes(Wquos, Rquos, Totw, Slot, O2p, Mod, Vbase, Sst) ->
    Qenv = al_vec([xa_cmod_xcmsyms(Mod), xa_cmod_xcmstrs(Mod), xa_cmod_xcmbigs(Mod), xa_cmod_xcmobjpfx(Mod)]),
    case (Totw < 800) of
        true -> xa_init_stream_seq_quotes(Rquos, Slot, Qenv, Vbase, Sst);
        false ->
            Nw = case (Totw >= 4000) of
                true -> 8;
                false -> 4
            end,
            Target = begin
                T0 = al_wrap(al_div(al_wrap((Totw + al_wrap((Nw - 1)))), Nw)),
                case (T0 < 1) of
                    true -> 1;
                    false -> T0
                end
            end,
            Chunks = xa_init_split_wquos(Wquos, Nw, Target, nil, 0, nil),
            Tasks = xa_init_mk_qtasks(Chunks, Slot, O2p, Qenv, nil),
            ResVec = pmap_vec(fun xa_init_par_quote_chunk/1, Tasks),
            xa_init_merge_qchunks(ResVec, 0, al_len(ResVec), Vbase, al_car(Sst), al_nth(1, Sst), al_nth(2, Sst))
    end.

%% Continuation dispatcher for `xa-init-build-qval-eval` keeping nested quoted datums in O(1) compiler stack.
xa_init_build_qval_cont(Ctx, Mod, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Ctx, Mod);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Tag = al_car(Fr),
            case (Tag =:= qmap) of
                true -> Ctx1 = xa_ctx_restore_slot(al_nth(1, Fr), Ctx),
                M1 = xa_emit(Mod, mov_rr(7, 0), call("rt_b_map_from_pairs")),
                xa_init_build_qval_cont(Ctx1, M1, Rem);
                false -> case (Tag =:= 'qvec-s') of
                    true -> SavedOut = al_nth(1, Fr),
                    SavedEl = al_nth(2, Fr),
                    Rest = al_nth(3, Fr),
                    Sl = al_nth(4, Fr),
                    N = al_nth(5, Fr),
                    Topsl = al_nth(6, Fr),
                    Ctx1_1 = xa_ctx_restore_slot(SavedEl, Ctx),
                    M1_1 = xa_emit(Mod, mov_mr(5, xa_slot_off(Sl), 0)),
                    case (Rest =:= nil orelse Rest =:= []) of
                        true ->
                            xa_init_build_qval_cont(
                                xa_ctx_restore_slot(SavedOut, Ctx1_1),
                                xa_emit(xa_emit(M1_1, mov_ri(7, N)), lea_rm(6, 5, xa_slot_off(Topsl)), call("rt_b_vec")),
                                Rem
                            );
                        false ->
                            xa_init_build_qval_eval(
                                al_car(Rest),
                                Ctx1_1,
                                M1_1,
                                al_cons(['qvec-s', SavedOut, SavedEl, al_cdr(Rest), (Sl - 1), N, Topsl], Rem)
                            )
                    end;
                    false -> case (Tag =:= 'qvec-h') of
                        true -> SavedOut_1 = al_nth(1, Fr),
                        SavedEl_1 = al_nth(2, Fr),
                        Rest_1 = al_nth(3, Fr),
                        I = al_nth(4, Fr),
                        Voff = al_nth(5, Fr),
                        Ctx1_2 = xa_ctx_restore_slot(SavedEl_1, Ctx),
                        M1_2 = xa_emit(
                            Mod,
                            mov_rr(6, 0),
                            mov_rm(7, 5, Voff),
                            add_ri(7, al_wrap((11 + al_wrap((8 * I))))),
                            call("rt_rem_slot")
                        ),
                        case (Rest_1 =:= nil orelse Rest_1 =:= []) of
                            true ->
                                xa_init_build_qval_cont(
                                    xa_ctx_restore_slot(SavedOut_1, Ctx1_2),
                                    xa_emit(M1_2, mov_rm(0, 5, Voff)),
                                    Rem
                                );
                            false ->
                                xa_init_build_qval_eval(
                                    al_car(Rest_1),
                                    Ctx1_2,
                                    M1_2,
                                    al_cons(['qvec-h', SavedOut_1, SavedEl_1, al_cdr(Rest_1), al_wrap((I + 1)), Voff], Rem)
                                )
                        end;
                        false -> case (Tag =:= 'qlist-t') of
                            true -> SavedOut_2 = al_nth(1, Fr),
                            SavedEl_2 = al_nth(2, Fr),
                            Stail = al_nth(3, Fr),
                            Revs = al_nth(4, Fr),
                            Ctx1_3 = xa_ctx_restore_slot(SavedEl_2, Ctx),
                            M1_3 = xa_emit(Mod, mov_mr(5, xa_slot_off(Stail), 0)),
                            case (Revs =:= nil orelse Revs =:= []) of
                                true -> xa_init_build_qval_cont(xa_ctx_restore_slot(SavedOut_2, Ctx1_3), M1_3, Rem);
                                false ->
                                    xa_init_build_qval_eval(
                                        al_car(Revs),
                                        Ctx1_3,
                                        M1_3,
                                        al_cons(['qlist-c', SavedOut_2, SavedEl_2, Stail, al_cdr(Revs)], Rem)
                                    )
                            end;
                            false -> SavedOut_3 = al_nth(1, Fr),
                            SavedEl_3 = al_nth(2, Fr),
                            Stail_1 = al_nth(3, Fr),
                            Rest_2 = al_nth(4, Fr),
                            Ctx1_4 = xa_ctx_restore_slot(SavedEl_3, Ctx),
                            M1_4 = xa_emit(Mod, mov_rr(7, 0), mov_rm(6, 5, xa_slot_off(Stail_1)), call("rt_b_cons")),
                            case (Rest_2 =:= nil orelse Rest_2 =:= []) of
                                true -> xa_init_build_qval_cont(xa_ctx_restore_slot(SavedOut_3, Ctx1_4), M1_4, Rem);
                                false ->
                                    M2 = xa_emit(M1_4, mov_mr(5, xa_slot_off(Stail_1), 0)),
                                    xa_init_build_qval_eval(
                                        al_car(Rest_2),
                                        Ctx1_4,
                                        M2,
                                        al_cons(['qlist-c', SavedOut_3, SavedEl_3, Stail_1, al_cdr(Rest_2)], Rem)
                                    )
                            end
                        end
                    end
                end
            end
    end.

%% Explicit-stack startup code emitter materializing any quoted datum (atoms, f64, vectors, maps, and lists) into rax.
xa_init_build_qval_eval(Qv, Ctx, Mod, Kstk) ->
    case (Qv =:= nil orelse Qv =:= []) of
        true -> xa_init_build_qval_cont(Ctx, xa_emit(Mod, mov_ri(0, 7)), Kstk);
        false -> case is_number(Qv) of
            true -> xa_init_build_qval_cont(Ctx, xa_cg_int(Qv, Mod), Kstk);
            false -> case is_list(Qv) of
                true -> xa_init_build_qval_cont(Ctx, xa_cg_str(Qv, Mod), Kstk);
                false -> case is_atom(Qv) of
                    true -> xa_init_build_qval_cont(Ctx, xa_cg_sym_lit(al_str(Qv), Mod), Kstk);
                    false -> case is_float(Qv) of
                        true -> xa_init_build_qval_cont(
                            Ctx,
                            xa_emit(Mod, mov_ri(0, xa_be_a64_f64_to_bits(Qv)), movq_xr(0, 0), call("rt_f64_box")),
                            Kstk
                        );
                        false -> case al_null((is_list(Qv) andalso Qv =/= [])) of
                            true -> error(("Unsupported quoted literal value: " ++ format_sexp(Qv)));
                            false -> case (is_atom(al_car(Qv)) andalso (al_str(al_car(Qv)) =:= "__xa_vec_lit")) of
                                true -> Elems = al_cdr(Qv),
                                case (xa_chk_plen(Elems, 0) < 0) of
                                    true -> error("Malformed vector literal: improper argument list");
                                    false ->
                                        N = xa_list_len(Elems),
                                        case (N =:= 0) of
                                            true -> xa_init_build_qval_cont(Ctx, xa_emit(Mod, mov_ri(7, 0), mov_ri(6, 0), call("rt_b_vec")), Kstk);
                                            false -> case (not al_truthy(xa_init_qvec_staged_p(xa_fnctx_xfcslot(Ctx), N))) of
                                                true -> SavedOut = xa_fnctx_xfcslot(Ctx),
                                                Sp = xa_ctx_alloc_slot(Ctx),
                                                Voff = xa_slot_off(al_car(Sp)),
                                                Ctx1 = al_cdr(Sp),
                                                SavedEl = xa_fnctx_xfcslot(Ctx1),
                                                M1 = xa_emit(Mod, mov_ri(7, N), call("rt_w2p_alloc_vec_nil"), mov_mr(5, Voff, 0)),
                                                xa_init_build_qval_eval(
                                                    al_car(Elems),
                                                    Ctx1,
                                                    M1,
                                                    al_cons(['qvec-h', SavedOut, SavedEl, al_cdr(Elems), 0, Voff], Kstk)
                                                );
                                                false -> SavedOut_1 = xa_fnctx_xfcslot(Ctx),
                                                Sp_1 = xa_ctx_alloc_slots(N, Ctx),
                                                Base = al_car(Sp_1),
                                                Ctx1_1 = al_cdr(Sp_1),
                                                SavedEl_1 = xa_fnctx_xfcslot(Ctx1_1),
                                                Topsl = ((Base + N) - 1),
                                                xa_init_build_qval_eval(
                                                    al_car(Elems),
                                                    Ctx1_1,
                                                    Mod,
                                                    al_cons(['qvec-s', SavedOut_1, SavedEl_1, al_cdr(Elems), Topsl, N, Topsl], Kstk)
                                                )
                                            end
                                        end
                                end;
                                false -> case (is_atom(al_car(Qv)) andalso (al_str(al_car(Qv)) =:= "__xa_map_lit")) of
                                    true -> xa_init_build_qval_eval(al_cdr(Qv), Ctx, Mod, al_cons([qmap, xa_fnctx_xfcslot(Ctx)], Kstk));
                                    false -> Sp_2 = xa_be_a64_q_list_split(Qv, nil),
                                    Revs = al_car(Sp_2),
                                    Tail = al_cdr(Sp_2),
                                    SavedOut_2 = xa_fnctx_xfcslot(Ctx),
                                    Slp = xa_ctx_alloc_slot(Ctx),
                                    Stail = al_car(Slp),
                                    Ctx1_2 = al_cdr(Slp),
                                    SavedEl_2 = xa_fnctx_xfcslot(Ctx1_2),
                                    xa_init_build_qval_eval(
                                        Tail,
                                        Ctx1_2,
                                        Mod,
                                        al_cons(['qlist-t', SavedOut_2, SavedEl_2, Stail, Revs], Kstk)
                                    )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit startup initialization code materializing an arbitrary quoted datum (atoms, f64, vectors, maps, and lists) into rax.
%% An f64 is boxed directly from its exact IEEE-754 bits via `rt_f64_box` (avoids pulling the decimal parser/BigInt stack).
xa_init_build_qval(Qv, Ctx, Mod) ->
    xa_init_build_qval_eval(Qv, Ctx, Mod, nil).

%% Emit startup code populating every `xq_*` quoted-aggregate global slot in the module.
xa_init_quotes_loop(Quos, Ctx, Mod) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> al_cons(Ctx, Mod);
        false ->
            Ent = al_car(Quos),
            Qid = al_car(Ent),
            Qv = al_cdr(Ent),
            Saved = xa_fnctx_xfcslot(Ctx),
            Rr = xa_init_build_qval(Qv, Ctx, Mod),
            Ctx1 = xa_ctx_restore_slot(Saved, al_car(Rr)),
            Qlbl = xa_obj_sym("xq_", Qid, al_cdr(Rr)),
            M1 = xa_emit(al_cdr(Rr), mov_ripr(Qlbl, 0)),
            xa_init_quotes_loop(al_cdr(Quos), Ctx1, M1)
    end.

%% Append top-level expression code to the init function, skipping it in sandbox-worker child processes when `rt_opt_sbworker != 0`.
xa_emit_init_topcode(Topcode, Allowskip, Mod, Buf) ->
    case (Topcode =:= nil orelse Topcode =:= []) of
        true -> al_cons(Buf, Mod);
        false -> case (Allowskip =:= nil orelse Allowskip =:= []) of
            true -> al_cons(xa_rev_prepend(Topcode, Buf), Mod);
            false -> Lp = xa_cmod_label(".Lst", Mod),
            Skiplbl = al_car(Lp),
            Mod2 = al_cdr(Lp),
            B1 = al_cons([16, 0, "rt_opt_sbworker"], Buf),
            B2 = al_cons([10, 0, 0], B1),
            B3 = al_cons([5, "ne", Skiplbl], B2),
            B4 = xa_rev_prepend(Topcode, B3),
            al_cons(al_cons([0, Skiplbl], B4), Mod2)
        end
    end.

%% Reject any mutable top-level globals at data-emission time under Alien's strict purity guarantee.
xa_emit_data_globs(Globord, Mod, Acc) ->
    case (Globord =:= nil orelse Globord =:= []) of
        true -> Acc;
        false -> error(("Pure error: mutable globals are not supported: " ++ al_cdr(al_car(Globord))))
    end.

%% Emit zero-initialized 8-byte data slots (`xbig_*`) for interned bignum literals.
xa_emit_data_bigslots(Bigord, Mod, Acc) ->
    case (Bigord =:= nil orelse Bigord =:= []) of
        true -> Acc;
        false ->
            Bid = al_car(al_car(Bigord)),
            Lbl = xa_obj_sym("xbig_", Bid, Mod),
            xa_asm(Acc, label(Lbl), quad_data(0), xa_emit_data_bigslots(al_cdr(Bigord), Mod))
    end.

%% Emit nil-initialized (7) 8-byte data slots (`xq_*`) for startup-built quoted aggregates.
xa_emit_data_quoslots(Quos, Mod, Acc) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> Acc;
        false ->
            Qid = al_car(al_car(Quos)),
            Lbl = xa_obj_sym("xq_", Qid, Mod),
            xa_asm(Acc, label(Lbl), quad_data(7), xa_emit_data_quoslots(al_cdr(Quos), Mod))
    end.

%% Emit nil-initialized (7) 8-byte data slots (`xsym_*`) for interned module symbols.
xa_emit_data_symslots(Symord, Mod, Acc) ->
    case (Symord =:= nil orelse Symord =:= []) of
        true -> Acc;
        false ->
            Ent = al_car(Symord),
            Sid = al_car(Ent),
            Slbl = xa_obj_sym("xsym_", Sid, Mod),
            xa_asm(Acc, label(Slbl), quad_data(7), xa_emit_data_symslots(al_cdr(Symord), Mod))
    end.

%% Emit packed NUL-terminated C-string name buffers (`xsymn_*`) with optional 1-byte length prefix before each label.
% local
xa_emit_data_symstrs_loop(Symord, Mod, PfxP, Acc) ->
    case (Symord =:= nil orelse Symord =:= []) of
        true -> xa_asm(Acc, align8());
        false ->
            Ent = al_car(Symord),
            Sid = al_car(Ent),
            Nm = al_cdr(Ent),
            Nlbl = xa_obj_sym("xsymn_", Sid, Mod),
            _Th1 = case al_truthy(PfxP) of
                true -> xa_asm(Acc, ascii(bytes_byte(al_len(Nm))));
                false -> Acc
            end,
            _Th2 = xa_rt_data_packed_cstr(Nlbl, Nm, _Th1),
            xa_emit_data_symstrs_loop(al_cdr(Symord), Mod, PfxP, _Th2)
    end.

%% Emit packed NUL-terminated C-string name buffers (`xsymn_*`) passed to `rt_intern_buf` at startup, ending 8B-aligned.
%% When `xa-init-syms-loop-p` holds, prefixes each `xsymn_*` label with its 1-byte length for zero-strlen O(1) interning.
xa_emit_data_symstrs(Symord, Mod, Acc) ->
    case (Symord =:= nil orelse Symord =:= []) of
        true -> Acc;
        false -> xa_emit_data_symstrs_loop(Symord, Mod, xa_init_syms_loop_p(Symord), Acc)
    end.

%% Emit NUL-terminated decimal C-string buffers (`xbign_*`) passed to `rt_cstr_to_num` at startup.
xa_emit_data_bigstrs(Bigord, Mod, Acc) ->
    case (Bigord =:= nil orelse Bigord =:= []) of
        true -> Acc;
        false ->
            Ent = al_car(Bigord),
            Bid = al_car(Ent),
            Dec = al_cdr(Ent),
            Nlbl = xa_obj_sym("xbign_", Bid, Mod),
            Buf = xa_rt_data_cstr(Nlbl, Dec, Acc),
            xa_emit_data_bigstrs(al_cdr(Bigord), Mod, Buf)
    end.

%% Emit 8-byte-aligned tagged static heap string objects (`xstr_*`, header tag 16) directly in `.data`.
xa_emit_data_strs(Strord, Mod, Acc) ->
    case (Strord =:= nil orelse Strord =:= []) of
        true -> Acc;
        false ->
            Ent = al_car(Strord),
            Sid = al_car(Ent),
            Sval = al_cdr(Ent),
            Slen = al_len(Sval),
            Rawlen = (17 + Slen),
            Pad8 = xa_align8_pad(Rawlen),
            Aligned = (Rawlen + Pad8),
            Hshift = (Aligned * 256),
            Hdr = (Hshift + 16),
            Zpad = (1 + Pad8),
            Lbl = xa_obj_sym("xstr_", Sid, Mod),
            xa_asm(
                Acc,
                label(Lbl),
                quad_data(Hdr),
                quad_data(Slen),
                ascii(Sval),
                zero_bytes(Zpad),
                xa_emit_data_strs(al_cdr(Strord), Mod)
            )
    end.

%% Emit packed NUL-terminated function name C-strings (`xen_*`) for `names` without per-string 8B padding.
% local
xa_emit_data_fnnames_packed(Names, Mod, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> xa_asm(Acc, align8());
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Elbl = xa_obj_sym("xen_", al_car(Frec), Mod),
            xa_emit_data_fnnames_packed(al_cdr(Names), Mod, xa_rt_data_packed_cstr(Elbl, Fname, Acc))
    end.

%% Emit 8-byte-aligned static closure objects (`xclo_*`) for `names` when exported in `exp-m` or referenced in `live-m`.
% local
xa_emit_data_fnbclos_sel(Names, Mod, ExpM, LiveM, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Fid = al_car(Frec),
            Arity = al_nth(1, Frec),
            Flbl = xa_fn_lbl_of(Fid, Fname, Mod),
            Clbl = xa_clo_lbl_of(Fid, Fname, Mod),
            Keep = case (LiveM =:= nil orelse LiveM =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_sb_has_p(Fname, ExpM) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_sb_has_p(Clbl, LiveM)
                    end
            end,
            xa_emit_data_fnbclos_sel(
                al_cdr(Names),
                Mod,
                ExpM,
                LiveM,
                case al_truthy(Keep) of
                    true -> xa_rt_data_bclo(Clbl, Flbl, Arity, Acc);
                    false -> Acc
                end
            )
    end.

%% Emit static top-level function name C-strings (`xen_*`, tightly packed) and selected static closure objects (`xclo_*`).
% local
xa_emit_data_fnclos_sel(Names, Mod, ExpM, LiveM, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_emit_data_fnbclos_sel(Names, Mod, ExpM, LiveM, xa_emit_data_fnnames_packed(Names, Mod, Acc))
    end.

%% Emit static top-level function name C-strings (`xen_*`, tightly packed) and static closure objects (`xclo_*`).
xa_emit_data_fnclos(Names, Mod, Acc) ->
    xa_emit_data_fnclos_sel(Names, Mod, nil, nil, Acc).

%% Filter the module's function order down to names present in the explicit `(export ...)` set.
xa_filter_export_names(Names, Eset, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            case al_null(al_null(xa_sb_get(Nm, Eset))) of
                true -> xa_filter_export_names(al_cdr(Names), Eset, al_cons(Nm, Acc));
                false -> xa_filter_export_names(al_cdr(Names), Eset, Acc)
            end
    end.

%% Determine the list of externally visible exported function names (explicit exports, or all non-private functions),
%% leaving out the Wave-T14 linked private functions (`xa-tgx-marked`): they are linkable symbols for a sibling's
%% template instances, never names a host or sandbox may resolve.
xa_export_names_for(Mod) ->
    Exps = xa_cmod_xcmexports(Mod),
    Names = case al_null((Exps =:= nil orelse Exps =:= [])) of
        true -> xa_filter_export_names(xa_cmod_xcmfunord(Mod), xa_air_l_rcc_name_set(Exps, nil), nil);
        false -> xa_shake_collect_pub(xa_cmod_xcmfunord(Mod), xa_cmod_xcmlocals(Mod), nil)
    end,
    Tgx = xa_tgx_marked(Mod),
    case (Tgx =:= nil orelse Tgx =:= []) of
        true -> Names;
        false -> xa_tgx_drop_names(Names, xa_str_list_to_avl(Tgx, nil), nil)
    end.

%% Drop imported-module functions (qualified `mod/name`) that take unique parameters: they are library kit
%% internals (for example `crypto_mlkem_ntt/ntt-at`) that other modules call, never host entry points, so the
%% host-resolvable export table leaves them out instead of rejecting the whole program.
xa_host_export_filter(Names, Utbl, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            case ((xa_mod_last_slash(Nm, 0, -1) >= 0) andalso al_truthy(xa_uq_fn_has_uparam_p(Nm, Utbl))) of
                true -> xa_host_export_filter(al_cdr(Names), Utbl, Acc);
                false -> xa_host_export_filter(al_cdr(Names), Utbl, al_cons(Nm, Acc))
            end
    end.

%% Names a host (`xa_exports_table`, JIT and sandbox calls by name) may resolve: xa-export-names-for without the
%% unique-parameter functions of imported modules.
xa_host_export_names_for(Mod) ->
    xa_host_export_filter(xa_export_names_for(Mod), xa_cmod_utbl(Mod), nil).

%% Reject any JIT/sandbox host-callable exported function that declares a unique (`!`) parameter.
xa_jit_export_uniq_loop(Names, Utbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false ->
            Uhit = xa_uq_utbl_get(al_car(Names), Utbl),
            case ((not (Uhit =:= nil orelse Uhit =:= [])) andalso
                (not al_null(al_cdr(Uhit))) andalso
                al_truthy(xa_uq_any_nonnull_p(al_car(al_cdr(Uhit))))) of
                true -> error(("Uniqueness error: function callable by name from the host cannot declare unique (!) parameters: " ++ (al_car(Names) ++ " (host-provided arguments are shared; use def- for helpers that take unique parameters)")));
                false -> xa_jit_export_uniq_loop(al_cdr(Names), Utbl)
            end
    end.

%% JIT / sandbox units are entered by NAME (xa-jit-call, xa-jit-sandbox*), which bypasses the first-class-use
%% check of the uniqueness checker. Entry functions receive host-owned (shared) arguments, so FBIP in-place
%% updates on a "!" entry parameter would write into host objects. The resolvable names are exactly
%% xa-host-export-names-for (the (export ...) set, else every non-def- function, minus imported-module functions with
%% unique params, which the host cannot resolve), so reject unique params on the remaining names.
xa_check_jit_export_uniq(Mod) ->
    _Ok = xa_jit_export_uniq_loop(xa_host_export_names_for(Mod), xa_cmod_utbl(Mod)),
    Mod.

%% Emit `(name-ptr, closure-ptr, arity)` triples for `xa_exports_table` without a trailing terminator.
xa_emit_data_exports_body(Names, Mod, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Fid = al_car(Frec),
            Arity = al_nth(1, Frec),
            Clbl = xa_clo_lbl_of(Fid, Fname, Mod),
            Elbl = xa_obj_sym("xen_", Fid, Mod),
            xa_asm(
                Acc,
                quad_label(Elbl),
                quad_label(Clbl),
                quad_data(Arity),
                xa_emit_data_exports_body(al_cdr(Names), Mod)
            )
    end.

%% Emit the three-qword zero terminator closing an exports or profiling table.
xa_emit_exports_term_onto(Acc) ->
    xa_asm(Acc, quad_data(0), quad_data(0), quad_data(0)).

%% Emit the 24-byte exports terminator carrying the compact 16B `BTBL2` sentinel (`1112817987`) in its second qword.
% local
xa_emit_exports_btbl2_term_onto(Acc) ->
    xa_asm(Acc, quad_data(0), quad_data(1112817987), quad_data(0)).

%% Emit compact 16-byte `(name-ptr, fn-start)` `BTBL2` entries for every function in `names` (no `xclo_*` needed).
% local
xa_emit_data_btbl2_body(Names, Mod, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Fid = al_car(Frec),
            Flbl = xa_fn_lbl_of(Fid, Fname, Mod),
            Elbl = xa_obj_sym("xen_", Fid, Mod),
            xa_asm(Acc, quad_label(Elbl), quad_label(Flbl), xa_emit_data_btbl2_body(al_cdr(Names), Mod))
    end.

%% Emit compact 16-byte `BTBL2` entries for lifted lambdas in forward `xcmdata` (reading `flbl` directly from each
%% `(label clbl) (quad-data 10272) (quad-label flbl)` record), optionally filtered by `xen-set`.
% local
xa_emit_data_lam_btbl2_fwd(Xs, Mod, XenSet, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            It = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((is_list(It) andalso It =/= []) andalso
                (al_car(It) =:= 0) andalso
                al_pairp(al_cdr(It)) andalso
                is_list(al_nth(1, It))) of
                true ->
                    Clbl = al_nth(1, It),
                    case (Clbl =:= "xa_bt_top_bar_mark") of
                        true -> xa_asm(Acc, quad_data(1), quad_label("xa_bt_top_bar"), xa_emit_data_lam_btbl2_fwd(R1, Mod, XenSet));
                        false ->
                            Fid = xa_parse_lam_btbl_fid(Clbl, xa_cmod_xcmobjpfx(Mod)),
                            case ((not (Fid =:= nil orelse Fid =:= [])) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                al_pairp(al_cdr(R1)) andalso
                                al_pairp(al_car(R1)) andalso
                                (al_car(al_car(R1)) =:= 46) andalso
                                (al_nth(1, al_car(R1)) =:= 10272) andalso
                                al_pairp(al_car(al_cdr(R1))) andalso
                                (al_car(al_car(al_cdr(R1))) =:= 47) andalso
                                is_list(al_nth(1, al_car(al_cdr(R1))))) of
                                true ->
                                    Elbl = xa_obj_sym("xen_", Fid, Mod),
                                    Flbl = al_nth(1, al_car(al_cdr(R1))),
                                    case ((not (XenSet =:= nil orelse XenSet =:= [])) andalso (not al_truthy(xa_sb_has_p(Elbl, XenSet)))) of
                                        true -> xa_emit_data_lam_btbl2_fwd(R1, Mod, XenSet, Acc);
                                        false -> xa_asm(Acc, quad_label(Elbl), quad_label(Flbl), xa_emit_data_lam_btbl2_fwd(R1, Mod, XenSet))
                                    end;
                                false -> xa_emit_data_lam_btbl2_fwd(R1, Mod, XenSet, Acc)
                            end
                    end;
                false -> xa_emit_data_lam_btbl2_fwd(R1, Mod, XenSet, Acc)
            end
    end.

%% Emit the 16-byte zero terminator closing a compact `BTBL2` table.
% local
xa_emit_btbl2_end_onto(Acc) ->
    xa_asm(Acc, quad_data(0), quad_data(0)).

%% Build string-set map from list of names `xs`.
% local
xa_str_list_to_sb(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xa_str_list_to_sb(al_cdr(Xs), xa_sb_put(al_car(Xs), true, M))
    end.

%% Emit the 24-byte exports terminator carrying the in-bounds `BTBL` sentinel (`1112817986`) in its second qword.
xa_emit_exports_btbl_term_onto(Acc) ->
    xa_asm(Acc, quad_data(0), quad_data(1112817986), quad_data(0)).

%% Parse an unsigned decimal integer from `s` starting at `i` until delimiter byte `end-ch`, returning `nil` on mismatch.
xa_parse_uint_until(S, I, N, EndCh, Acc, GotP) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case (C =:= EndCh) of
                true -> case al_truthy(GotP) of
                    true -> Acc;
                    false -> nil
                end;
                false -> case ((C >= 48) andalso (C =< 57)) of
                    true -> xa_parse_uint_until(
                        S,
                        al_wrap((I + 1)),
                        N,
                        EndCh,
                        al_wrap((al_wrap((Acc * 10)) + al_wrap((C - 48)))),
                        true
                    );
                    false -> nil
                end
            end
    end.

%% Advance `i` past contiguous ASCII decimal digits in `s` up to `n`.
xa_skip_digits(S, I, N) ->
    case ((I < N) andalso
        al_truthy(begin
            C = al_at(S, I),
            ((C >= 48) andalso (C =< 57))
        end)) of
        true -> xa_skip_digits(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Skip an optional parallel-chunk prefix `_c<digits>_` starting at `pos` in `lbl`, returning the index after it.
xa_skip_chunk_pfx(Lbl, Pos, N) ->
    case ((al_wrap((N - Pos)) >= 4) andalso al_truthy(string_eq_at(Lbl, Pos, "_c"))) of
        true ->
            P = xa_skip_digits(Lbl, al_wrap((Pos + 2)), N),
            case ((P > al_wrap((Pos + 2))) andalso (P < N) andalso (al_at(Lbl, P) =:= 95)) of
                true -> al_wrap((P + 1));
                false -> Pos
            end;
        false -> Pos
    end.

%% Extract the owning function id encoded in a lifted-lambda closure label (`<objpfx>[_c<k>_]xclo_lam_f<fid>_*`), or `nil`.
xa_parse_lam_btbl_fid(Lbl, Objpfx) ->
    Pl = al_len(Objpfx),
    N = al_len(Lbl),
    case ((N >= al_wrap((Pl + 12))) andalso ((Pl =:= 0) orelse al_truthy(string_eq_at(Lbl, 0, Objpfx)))) of
        true ->
            P = xa_skip_chunk_pfx(Lbl, Pl, N),
            case ((al_wrap((N - P)) >= 12) andalso al_truthy(string_eq_at(Lbl, P, "xclo_lam_f"))) of
                true -> xa_parse_uint_until(Lbl, al_wrap((P + 10)), N, 95, 0, nil);
                false -> nil
            end;
        false -> nil
    end.

%% Emit `BTBL` entries mapping lifted-lambda closure labels to their owning function's name symbol,
%% plus a `name = 0` barrier entry before trailing top-level lambdas in non-XAO builds.
xa_emit_data_lam_btbl_loop(Items, Mod, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso
                (al_car(It) =:= 0) andalso
                al_pairp(al_cdr(It)) andalso
                is_list(al_nth(1, It))) of
                true ->
                    Clbl = al_nth(1, It),
                    case (Clbl =:= "xa_bt_top_bar_mark") of
                        true ->
                            xa_asm(
                                Acc,
                                quad_data(1),
                                quad_data(0),
                                quad_label("xa_bt_top_bar"),
                                xa_emit_data_lam_btbl_loop(al_cdr(Items), Mod)
                            );
                        false ->
                            Fid = xa_parse_lam_btbl_fid(Clbl, xa_cmod_xcmobjpfx(Mod)),
                            case (Fid =:= nil orelse Fid =:= []) of
                                true -> xa_emit_data_lam_btbl_loop(al_cdr(Items), Mod, Acc);
                                false ->
                                    Elbl = xa_obj_sym("xen_", Fid, Mod),
                                    xa_asm(
                                        Acc,
                                        quad_label(Elbl),
                                        quad_label(Clbl),
                                        quad_data(0),
                                        xa_emit_data_lam_btbl_loop(al_cdr(Items), Mod)
                                    )
                            end
                    end;
                false -> xa_emit_data_lam_btbl_loop(al_cdr(Items), Mod, Acc)
            end
    end.

%% Emit `(name-ptr, call-count, cycle-total)` profiling table entries (`xpc_*_c`/`xpc_*_t`) for every module function.
xa_emit_data_prof_loop(Names, Mod, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> xa_emit_exports_term_onto(Acc);
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Fid = al_car(Frec),
            Elbl = xa_obj_sym("xen_", Fid, Mod),
            Clbl = xa_cat3("xpc_", al_str(Fid), "_c"),
            Tlbl = xa_cat3("xpc_", al_str(Fid), "_t"),
            xa_asm(
                Acc,
                quad_label(Elbl),
                label(Clbl),
                quad_data(0),
                label(Tlbl),
                quad_data(0),
                xa_emit_data_prof_loop(al_cdr(Names), Mod)
            )
    end.

%% Emit the aligned `xa_prof_table` symbol (empty single-zero word when `--profile` is disabled).
xa_emit_data_prof_table(Mod, Acc) ->
    B0 = xa_asm(Acc, align8()),
    B1 = xa_asm(B0, label("xa_prof_table")),
    case al_null(xa_cmod_xcmprof(Mod)) of
        true -> xa_asm(B1, quad_data(0));
        false -> xa_emit_data_prof_loop(xa_cmod_xcmfunord(Mod), Mod, B1)
    end.

%% Read whole literal qword records; a relocation or any other directive ends the run.
xa_air_pool_qwords(Xs, Words) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        (caar(Xs) =:= 46) andalso
        is_number(al_car(al_cdr(al_car(Xs))))) of
        true -> xa_air_pool_qwords(al_cdr(Xs), al_cons(al_car(al_cdr(al_car(Xs))), Words));
        false -> al_cons(Words, Xs)
    end.

%% Compare full payloads after the first-word lookup: distinct tables can share the same first word.
xa_air_pool_qwords_find(Words, Bucket) ->
    case (Bucket =:= nil orelse Bucket =:= []) of
        true -> nil;
        false -> case (Words =:= caar(Bucket)) of
            true -> cdar(Bucket);
            false -> xa_air_pool_qwords_find(Words, al_cdr(Bucket))
        end
    end.

%% Pool large backend-generated numeric constants, leaving addresses, strings, boxed data and mutable globals alone.
%% Both native backends emit an align8/xb*_dr_ label/qword run for an address of an immutable raw data literal.
xa_air_pool_raw_data_loop(Xs, Table, Aliases, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Aliases, Acc);
        false ->
            F = al_car(Xs),
            Lab = al_car(al_cdr(Xs)),
            Nm = case (al_car(Lab) =:= 0) of
                true -> al_car(al_cdr(Lab));
                false -> nil
            end,
            Body = al_cdr(al_cdr(Xs)),
            case ((al_car(F) =:= 50) andalso
                is_list(Nm) andalso
                (al_truthy(string_eq_at(Nm, 0, "xbx_dr_")) orelse al_truthy(string_eq_at(Nm, 0, "xba_dr_"))) andalso
                (caar(Body) =:= 46)) of
                true ->
                    Run = xa_air_pool_qwords(Body, nil),
                    Words = al_car(Run),
                    Rest = al_cdr(Run),
                    Acc1 = [Lab | al_cons(F, Acc)],
                    case ((xa_list_len(Words) >= 16) andalso
                        ((Rest =:= nil orelse Rest =:= []) orelse (caar(Rest) =:= 50) orelse (caar(Rest) =:= 0))) of
                        true ->
                            Key = al_car(al_cdr(al_car(Body))),
                            Bucket = maps:get(Key, Table, nil),
                            Canon = xa_air_pool_qwords_find(Words, Bucket),
                            case (Canon =:= nil orelse Canon =:= []) of
                                true ->
                                    xa_air_pool_raw_data_loop(
                                        Rest,
                                        al_put(Table, Key, al_cons(al_cons(Words, Nm), Bucket)),
                                        Aliases,
                                        xa_x64_compact_tc_prefix(Body, Rest, Acc1)
                                    );
                                false ->
                                    xa_air_pool_raw_data_loop(
                                        Rest,
                                        Table,
                                        al_put(Aliases, Canon, al_cons(Lab, maps:get(Canon, Aliases, nil))),
                                        al_cons(F, Acc)
                                    )
                            end;
                        false -> xa_air_pool_raw_data_loop(Rest, Table, Aliases, xa_x64_compact_tc_prefix(Body, Rest, Acc1))
                    end;
                false -> xa_air_pool_raw_data_loop(al_cdr(Xs), Table, Aliases, al_cons(F, Acc))
            end
    end.

%% Bind every original relocation target at its canonical payload. Put aliases before the canonical label so the
%% canonical symbol still spans the full record in object symbol tables.
xa_air_pool_raw_data_aliases(Xs, Aliases, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Xs),
            More = case (al_car(F) =:= 0) of
                true -> maps:get(al_car(al_cdr(F)), Aliases, nil);
                false -> nil
            end,
            xa_air_pool_raw_data_aliases(al_cdr(Xs), Aliases, xa_rev_prepend(More, al_cons(F, Acc)))
    end.

%% Convert reversed data IR to forward order, sharing raw runtime constants without changing code or relocations.
xa_air_pool_raw_data(Xs) ->
    Fwd = lists:reverse(Xs),
    R = xa_air_pool_raw_data_loop(Fwd, #{}, #{}, nil),
    Aliases = al_car(R),
    case (al_len(Aliases) =:= 0) of
        true -> Fwd;
        false -> xa_air_pool_raw_data_aliases(al_cdr(R), Aliases, nil)
    end.

%% Assemble user data, optionally pooling native constants and appending the native backtrace extension.
%% Build user `.data` with optional constant pooling, compact `BTBL2`, and `live-m` filtering of unreferenced `def-` closures.
xa_build_user_data_opts_live(Mod, PoolP, BtblP, LiveM) ->
    Rbigs = lists:reverse(xa_cmod_xcmbigord(Mod)),
    Rsyms = lists:reverse(xa_cmod_xcmsymord(Mod)),
    Exps = xa_host_export_names_for(Mod),
    ExpM = case (LiveM =:= nil orelse LiveM =:= []) of
        true -> nil;
        false -> xa_str_list_to_sb(Exps, #{})
    end,
    D0 = xa_asm(nil, label("xa_user_globals_start")),
    D1 = xa_asm(D0, label("xa_const_globals_start")),
    D2 = xa_emit_data_bigslots(Rbigs, Mod, D1),
    D3 = xa_emit_data_quoslots(lists:reverse(xa_cmod_xcmquos(Mod)), Mod, D2),
    D4 = xa_emit_data_symslots(Rsyms, Mod, D3),
    D4b = xa_asm(D4, label("xa_const_globals_end")),
    D4c = xa_asm(D4b, label("xa_mut_globals_start")),
    D4d = xa_emit_data_globs(lists:reverse(xa_cmod_xcmglobord(Mod)), Mod, D4c),
    D4e = xa_asm(D4d, label("xa_mut_globals_end")),
    D5 = xa_asm(D4e, label("xa_user_globals_end")),
    D6 = xa_emit_data_symstrs(Rsyms, Mod, D5),
    D7 = xa_emit_data_bigstrs(Rbigs, Mod, D6),
    D8 = xa_emit_data_strs(lists:reverse(xa_cmod_xcmstrord(Mod)), Mod, D7),
    D8b = xa_rev_prepend(
        case al_truthy(PoolP) of
            true -> xa_air_pool_raw_data(xa_cmod_xcmdata(Mod));
            false -> lists:reverse(xa_cmod_xcmdata(Mod))
        end,
        D8
    ),
    D9 = xa_emit_data_fnclos_sel(xa_cmod_xcmfunord(Mod), Mod, ExpM, LiveM, D8b),
    D10 = xa_asm(D9, label("xa_exports_table")),
    D11 = xa_emit_data_exports_body(Exps, Mod, D10),
    D12 = case al_truthy(BtblP) of
        true -> xa_emit_data_btbl(Mod, D11);
        false -> xa_emit_exports_term_onto(D11)
    end,
    _Th1 = D12,
    _Th2 = xa_emit_data_prof_table(Mod, _Th1),
    lists:reverse(_Th2).

%% Build user `.data` with optional constant pooling and `BTBL2` backtrace table (retains all closures for JIT/legacy).
xa_build_user_data_opts(Mod, PoolP, BtblP) ->
    xa_build_user_data_opts_live(Mod, PoolP, BtblP, nil).

%% Append compact 16-byte `BTBL2` metadata (`1112817987`) symbolizing native return addresses without requiring `xclo_*`.
xa_emit_data_btbl(Mod, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_emit_exports_btbl2_term_onto(_Th1),
    _Th3 = xa_emit_data_btbl2_body(xa_cmod_xcmfunord(Mod), Mod, _Th2),
    _Th4 = xa_emit_data_lam_btbl2_fwd(lists:reverse(xa_cmod_xcmdata(Mod)), Mod, nil, _Th3),
    xa_emit_btbl2_end_onto(_Th4).

%% Preserve the original data layout for JIT and other emitters not using the portable AOT constant pool.
xa_build_user_data(Mod) ->
    xa_build_user_data_opts(Mod, nil, true).

%% Emit live packed `xen_*` C-strings for labels present in `live-m`.
% local
xa_emit_data_fnnames_live(Names, Mod, LiveM, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> xa_asm(Acc, align8());
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Elbl = xa_obj_sym("xen_", al_car(Frec), Mod),
            xa_emit_data_fnnames_live(
                al_cdr(Names),
                Mod,
                LiveM,
                case al_truthy(xa_sb_has_p(Elbl, LiveM)) of
                    true -> xa_rt_data_packed_cstr(Elbl, Fname, Acc);
                    false -> Acc
                end
            )
    end.

%% Emit live `xclo_*` closure objects for labels present in `live-m`.
% local
xa_emit_data_fnbclos_live(Names, Mod, LiveM, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Fid = al_car(Frec),
            Arity = al_nth(1, Frec),
            Flbl = xa_fn_lbl_of(Fid, Fname, Mod),
            Clbl = xa_clo_lbl_of(Fid, Fname, Mod),
            xa_emit_data_fnbclos_live(
                al_cdr(Names),
                Mod,
                LiveM,
                case al_truthy(xa_sb_has_p(Clbl, LiveM)) of
                    true -> xa_rt_data_bclo(Clbl, Flbl, Arity, Acc);
                    false -> Acc
                end
            )
    end.

%% Emit static function name C-strings (`xen_*`, packed) and closures (`xclo_*`) only for labels present in `live-m`.
% local
xa_emit_data_fnclos_live(Names, Mod, LiveM, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_emit_data_fnbclos_live(Names, Mod, LiveM, xa_emit_data_fnnames_live(Names, Mod, LiveM, Acc))
    end.

%% Select pooling only for native AOT finalization; code and labels have all been collected at this point.
xa_build_user_data_pooled(Mod) ->
    xa_build_user_data_opts(Mod, true, true).

%% Filter a list of function names to those present in `kept-fns`, preserving order.
% local
xa_filter_kept_fnames(Names, KeptFns, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            xa_filter_kept_fnames(
                al_cdr(Names),
                KeptFns,
                case al_null(maps:get(Nm, KeptFns, nil)) of
                    true -> Acc;
                    false -> al_cons(Nm, Acc)
                end
            )
    end.

%% Build a map of emitted `xen_<fid>` labels for all function names in `names`.
% local
xa_build_xen_set(Names, Mod, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false ->
            Frec = al_cdr(xa_sb_get(al_car(Names), xa_cmod_xcmfuns(Mod))),
            Elbl = xa_obj_sym("xen_", al_car(Frec), Mod),
            xa_build_xen_set(al_cdr(Names), Mod, xa_sb_put(Elbl, true, M))
    end.

%% Emit lifted-lambda `BTBL` entries strictly when their owning `xen_<fid>` symbol exists in `xen-set`.
% local
xa_emit_data_lam_btbl_live(Items, Mod, XenSet, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso
                (al_car(It) =:= 0) andalso
                al_pairp(al_cdr(It)) andalso
                is_list(al_nth(1, It))) of
                true ->
                    Clbl = al_nth(1, It),
                    case (Clbl =:= "xa_bt_top_bar_mark") of
                        true ->
                            xa_asm(
                                Acc,
                                quad_data(1),
                                quad_data(0),
                                quad_label("xa_bt_top_bar"),
                                xa_emit_data_lam_btbl_live(al_cdr(Items), Mod, XenSet)
                            );
                        false ->
                            Fid = xa_parse_lam_btbl_fid(Clbl, xa_cmod_xcmobjpfx(Mod)),
                            case (Fid =:= nil orelse Fid =:= []) of
                                true -> xa_emit_data_lam_btbl_live(al_cdr(Items), Mod, XenSet, Acc);
                                false ->
                                    Elbl = xa_obj_sym("xen_", Fid, Mod),
                                    case (not al_truthy(xa_sb_has_p(Elbl, XenSet))) of
                                        true -> xa_emit_data_lam_btbl_live(al_cdr(Items), Mod, XenSet, Acc);
                                        false ->
                                            xa_asm(
                                                Acc,
                                                quad_label(Elbl),
                                                quad_label(Clbl),
                                                quad_data(0),
                                                xa_emit_data_lam_btbl_live(al_cdr(Items), Mod, XenSet)
                                            )
                                    end
                            end
                    end;
                false -> xa_emit_data_lam_btbl_live(al_cdr(Items), Mod, XenSet, Acc)
            end
    end.

%% Drop dead 7-item `xa-rt-data-bclo` static closure records (`align8, label, qdata 10272, qlabel flbl, ...`)
%% from forward `xcmdata` whose `flbl` was shaken out of `kept-flbls`.
% local
xa_filter_xcmdata_bclo_fwd(Xs, KeptFlbls, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            E0 = al_car(Xs),
            R1 = al_cdr(Xs),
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
            R5 = case (is_list(R4) andalso R4 =/= []) of
                true -> al_cdr(R4);
                false -> nil
            end,
            R6 = case (is_list(R5) andalso R5 =/= []) of
                true -> al_cdr(R5);
                false -> nil
            end,
            DropP = ((is_list(R6) andalso R6 =/= []) andalso
                (is_list(E0) andalso E0 =/= []) andalso
                (al_car(E0) =:= 50) andalso
                al_pairp(al_car(R1)) andalso
                (al_car(al_car(R1)) =:= 0) andalso
                al_pairp(al_car(R2)) andalso
                (al_car(al_car(R2)) =:= 46) andalso
                (al_nth(1, al_car(R2)) =:= 10272) andalso
                al_pairp(al_car(R3)) andalso
                (al_car(al_car(R3)) =:= 47) andalso
                is_list(al_nth(1, al_car(R3))) andalso
                (not al_truthy(xa_sb_has_p(al_nth(1, al_car(R3)), KeptFlbls)))),
            case al_truthy(DropP) of
                true -> xa_filter_xcmdata_bclo_fwd(al_cdr(R6), KeptFlbls, Acc);
                false -> xa_filter_xcmdata_bclo_fwd(R1, KeptFlbls, al_cons(E0, Acc))
            end
    end.

%% Filter reversed `xcmdata` to drop dead lambda closure records whose target `flbl` is absent from `kept-flbls`.
xa_filter_xcmdata_live(Xcmdata, KeptFlbls) ->
    case (KeptFlbls =:= nil orelse KeptFlbls =:= []) of
        true -> Xcmdata;
        false -> xa_filter_xcmdata_bclo_fwd(lists:reverse(Xcmdata), KeptFlbls, nil)
    end.

%% Pooled user data shaking dead functions (`kept-fns`) out of `xen_*`, `xclo_*`, `xa_exports_table`, and `BTBL`,
%% while keeping complete backtrace symbolization for every live function when `xa_exports_table` is referenced.
xa_build_user_data_shaken_fns(Mod, LiveM, KeptFns, KeptFlbls) ->
    Xdat = xa_filter_xcmdata_live(xa_cmod_xcmdata(Mod), KeptFlbls),
    Mod2 = case (KeptFlbls =:= nil orelse KeptFlbls =:= []) of
        true -> Mod;
        false -> xa_cmod_upd(Mod, ':data', Xdat)
    end,
    case ((LiveM =:= nil orelse LiveM =:= []) orelse
        (not al_truthy(xa_sb_has_p("xa_exports_table", LiveM)))) of
        true -> xa_build_user_data_shaken(Mod2, LiveM);
        false -> case (KeptFns =:= nil orelse KeptFns =:= []) of
            true -> xa_build_user_data_opts(Mod2, true, true);
            false -> KeptOrd = xa_filter_kept_fnames(xa_cmod_xcmfunord(Mod2), KeptFns, nil),
            KeptExps = xa_filter_kept_fnames(xa_host_export_names_for(Mod2), KeptFns, nil),
            XenSet = xa_build_xen_set(KeptOrd, Mod2, #{}),
            Rbigs = lists:reverse(xa_cmod_xcmbigord(Mod2)),
            Rsyms = lists:reverse(xa_cmod_xcmsymord(Mod2)),
            D0 = xa_asm(nil, label("xa_user_globals_start")),
            D1 = xa_asm(D0, label("xa_const_globals_start")),
            D2 = xa_emit_data_bigslots(Rbigs, Mod2, D1),
            D3 = xa_emit_data_quoslots(lists:reverse(xa_cmod_xcmquos(Mod2)), Mod2, D2),
            D4 = xa_emit_data_symslots(Rsyms, Mod2, D3),
            D4b = xa_asm(D4, label("xa_const_globals_end")),
            D4c = xa_asm(D4b, label("xa_mut_globals_start")),
            D4d = xa_emit_data_globs(lists:reverse(xa_cmod_xcmglobord(Mod2)), Mod2, D4c),
            D4e = xa_asm(D4d, label("xa_mut_globals_end")),
            D5 = xa_asm(D4e, label("xa_user_globals_end")),
            D6 = xa_emit_data_symstrs(Rsyms, Mod2, D5),
            D7 = xa_emit_data_bigstrs(Rbigs, Mod2, D6),
            D8 = xa_emit_data_strs(lists:reverse(xa_cmod_xcmstrord(Mod2)), Mod2, D7),
            D8b = xa_rev_prepend(xa_air_pool_raw_data(Xdat), D8),
            ExpM = xa_str_list_to_sb(KeptExps, #{}),
            D9 = xa_emit_data_fnclos_sel(KeptOrd, Mod2, ExpM, LiveM, D8b),
            D10 = xa_asm(D9, label("xa_exports_table")),
            D11 = xa_emit_data_exports_body(KeptExps, Mod2, D10),
            D12 = begin
                _Th1 = D11,
                _Th2 = xa_emit_exports_btbl2_term_onto(_Th1),
                _Th3 = xa_emit_data_btbl2_body(KeptOrd, Mod2, _Th2),
                _Th4 = xa_emit_data_lam_btbl2_fwd(lists:reverse(Xdat), Mod2, XenSet, _Th3),
                xa_emit_btbl2_end_onto(_Th4)
            end,
            D13 = case al_truthy(xa_sb_has_p("xa_prof_table", LiveM)) of
                true -> xa_emit_data_prof_table(Mod2, D12);
                false -> D12
            end,
            lists:reverse(D13)
        end
    end.

%% Pooled user data shaking dead `xa_exports_table`, `btbl`, `xen_*`, `xclo_*`, and `xa_prof_table` when unreferenced.
xa_build_user_data_shaken(Mod, LiveM) ->
    case ((LiveM =:= nil orelse LiveM =:= []) orelse al_truthy(xa_sb_has_p("xa_exports_table", LiveM))) of
        true -> xa_build_user_data_opts(Mod, true, true);
        false ->
            Rbigs = lists:reverse(xa_cmod_xcmbigord(Mod)),
            Rsyms = lists:reverse(xa_cmod_xcmsymord(Mod)),
            D0 = xa_asm(nil, label("xa_user_globals_start")),
            D1 = xa_asm(D0, label("xa_const_globals_start")),
            D2 = xa_emit_data_bigslots(Rbigs, Mod, D1),
            D3 = xa_emit_data_quoslots(lists:reverse(xa_cmod_xcmquos(Mod)), Mod, D2),
            D4 = xa_emit_data_symslots(Rsyms, Mod, D3),
            D4b = xa_asm(D4, label("xa_const_globals_end")),
            D4c = xa_asm(D4b, label("xa_mut_globals_start")),
            D4d = xa_emit_data_globs(lists:reverse(xa_cmod_xcmglobord(Mod)), Mod, D4c),
            D4e = xa_asm(D4d, label("xa_mut_globals_end")),
            D5 = xa_asm(D4e, label("xa_user_globals_end")),
            D6 = xa_emit_data_symstrs(Rsyms, Mod, D5),
            D7 = xa_emit_data_bigstrs(Rbigs, Mod, D6),
            D8 = xa_emit_data_strs(lists:reverse(xa_cmod_xcmstrord(Mod)), Mod, D7),
            D8b = xa_rev_prepend(xa_air_pool_raw_data(xa_cmod_xcmdata(Mod)), D8),
            D9 = xa_emit_data_fnclos_live(xa_cmod_xcmfunord(Mod), Mod, LiveM, D8b),
            D10 = case al_truthy(xa_sb_has_p("xa_prof_table", LiveM)) of
                true -> xa_emit_data_prof_table(Mod, D9);
                false -> D9
            end,
            lists:reverse(D10)
    end.

%% Run either `-O2` or standard `-O1` IR peephole optimization on a function's instruction list.
xa_peephole_for_mod(Insts, Mod) ->
    case al_truthy(xa_cmod_o2_p(Mod)) of
        true -> xa_peephole_o2(Insts);
        false -> xa_peephole(Insts)
    end.

%% Fast-clear the module's code buffer (`car`) without rebuilding the outer `cmod` tuple during parallel chunk compilation.
xa_par_reset_code(Mod) ->
    al_cons(nil, al_cdr(Mod)).

%% Extract string-named label definitions and chunk-relative offsets from a compiled instruction sequence.
xa_par_collect_str_defs(Insts, Tbl, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            case (al_car(Ins) =:= 0) of
                true ->
                    Lbl = al_nth(1, Ins),
                    case is_list(Lbl) of
                        true ->
                            Addr = xa_sb_get_val(Lbl, Tbl),
                            case (Addr =:= nil orelse Addr =:= []) of
                                true -> xa_par_collect_str_defs(al_cdr(Insts), Tbl, Acc);
                                false -> xa_par_collect_str_defs(al_cdr(Insts), Tbl, al_cons(al_cons(Lbl, Addr), Acc))
                            end;
                        false -> xa_par_collect_str_defs(al_cdr(Insts), Tbl, Acc)
                    end;
                false -> xa_par_collect_str_defs(al_cdr(Insts), Tbl, Acc)
            end
    end.

%% Stream one numeric worker function and collect named definitions from its layout events, not a third IR walk.
xa_par_stream_fn(Insts0, Sst, Sdefs) ->
    Insts = xa_x64_compact_tc_stores(Insts0),
    Pos = al_car(Sst),
    Gtbl = al_nth(1, Sst),
    Acc = al_nth(2, Sst),
    P1 = xa_stream_pass1_align_fn(Insts, Pos, 0, nil, 0),
    case (P1 =:= nil orelse P1 =:= []) of
        true ->
            Out = xa_stream_add_fn_ir(Insts, 0, Sst),
            al_cons(Out, xa_par_collect_str_defs(Insts, al_nth(1, Out), Sdefs));
        false ->
            Nlbls = al_nth(3, P1),
            case (Nlbls =:= 0) of
                true -> al_cons([al_car(P1), Gtbl, xa_stream_fn_pass2_loop(Insts, Pos, Gtbl, nil, nil, Acc)], Sdefs);
                false ->
                    Evts = lists:reverse(al_nth(2, P1)),
                    Usemap = (Nlbls > 8),
                    Ltbl = case al_truthy(Usemap) of
                        true -> #{};
                        false -> nil
                    end,
                    Lay = case al_truthy(al_nth(4, P1)) of
                        true ->
                            Tbla = case al_truthy(Usemap) of
                                true -> xa_build_tbla_map(Evts, #{});
                                false -> xa_build_tbla_alist(Evts, nil)
                            end,
                            Rel = xa_relax_fn_events(Evts, Pos, 0, Tbla, Usemap, Gtbl, Ltbl, nil),
                            al_cons(al_wrap((al_car(Rel) + al_nth(1, P1))), al_cdr(Rel));
                        false ->
                            Tp = xa_apply_evts_nobr(Evts, 0, Usemap, Gtbl, Ltbl),
                            [al_car(P1), al_car(Tp), al_cdr(Tp), nil]
                    end,
                    G1 = al_nth(1, Lay),
                    A1 = xa_stream_fn_pass2_loop(Insts, Pos, G1, al_nth(2, Lay), al_nth(3, Lay), Acc),
                    al_cons([al_car(Lay), G1, A1], xa_par_add_event_defs(Evts, G1, Sdefs))
            end
    end.

%% Export only named labels, in reverse definition order matching the worker's original IR walk.
xa_par_add_event_defs(Evts, Tbl, Acc) ->
    case (Evts =:= nil orelse Evts =:= []) of
        true -> Acc;
        false ->
            Ev = al_car(Evts),
            case ((is_list(Ev) andalso Ev =/= []) andalso ((al_car(Ev) band 63) =:= 0)) of
                true ->
                    Lbl = al_cdr(al_cdr(Ev)),
                    case is_list(Lbl) of
                        true -> xa_par_add_event_defs(al_cdr(Evts), Tbl, al_cons(al_cons(Lbl, maps:get(Lbl, Tbl, nil)), Acc));
                        false -> xa_par_add_event_defs(al_cdr(Evts), Tbl, Acc)
                    end;
                false -> xa_par_add_event_defs(al_cdr(Evts), Tbl, Acc)
            end
    end.

%% Pack bytes `[lo, hi)` (`1 <= hi - lo <= 6`) of `s` little-endian into a fixnum code chunk (`len` in bits 56..63).
% local
xa_par_pack_str_word(S, Lo, Hi, Shift, Acc) ->
    case (Lo >= Hi) of
        true -> Acc;
        false ->
            xa_par_pack_str_word(
                S,
                al_wrap((Lo + 1)),
                Hi,
                al_wrap((Shift + 8)),
                (Acc bor al_wrap((al_at(S, Lo) bsl (Shift band 63))))
            )
    end.

%% Count total packed `i64-vec` words in reversed code accumulator `cacc` with zero allocations.
% local
% -spec xa_par_count_cacc(any(), integer()) -> integer().
xa_par_count_cacc(Cacc, Acc) ->
    case (Cacc =:= nil orelse Cacc =:= []) of
        true -> Acc;
        false ->
            El = al_car(Cacc),
            xa_par_count_cacc(
                al_cdr(Cacc),
                al_wrap((Acc + case is_list(El) of
                    true -> al_wrap(al_div(al_wrap((al_len(El) + 5)), 6));
                    false -> 1
                end))
            )
    end.

%% Fill `!i64-vec` `out` in reverse from `dst` downward for string bytes `[0, pos)` of `s`, then resume `xa-par-fill-cacc`.
% local
% !unique: Out: !i64-vec
% -spec xa_par_fill_str(any(), integer(), any(), integer(), integer(), list(integer()), any()) -> any().
xa_par_fill_str(S, Pos, Cacc, RevIdx, Dst, Out, RelsFwd) ->
    case (Pos =< 0) of
        true -> xa_par_fill_cacc(Cacc, RevIdx, Dst, Out, RelsFwd);
        false ->
            K = case (Pos >= 6) of
                true -> 6;
                false -> Pos
            end,
            Lo = al_wrap((Pos - K)),
            W = xa_par_pack_str_word(S, Lo, Pos, 0, al_wrap((K bsl 56))),
            xa_par_fill_str(
                S,
                Lo,
                Cacc,
                al_wrap((RevIdx + 1)),
                al_wrap((Dst - 1)),
                i64_vec_set(Out, Dst, W),
                RelsFwd
            )
    end.

%% Fill `!i64-vec` `out` in place from `dst` downward while collecting indexed relocations in `rels-fwd`.
% local
% !unique: Out: !i64-vec
% -spec xa_par_fill_cacc(any(), integer(), integer(), list(integer()), any()) -> any().
xa_par_fill_cacc(Cacc, RevIdx, Dst, Out, RelsFwd) ->
    case (Cacc =:= nil orelse Cacc =:= []) of
        true -> [RevIdx, Out, RelsFwd];
        false ->
            El = al_car(Cacc),
            case (is_list(El) andalso El =/= []) of
                true -> xa_par_fill_cacc(
                    al_cdr(Cacc),
                    al_wrap((RevIdx + 1)),
                    al_wrap((Dst - 1)),
                    Out,
                    al_cons(al_cons(RevIdx, El), RelsFwd)
                );
                false -> case is_list(El) of
                    true -> xa_par_fill_str(El, al_len(El), al_cdr(Cacc), RevIdx, Dst, Out, RelsFwd);
                    false -> xa_par_fill_cacc(
                        al_cdr(Cacc),
                        al_wrap((RevIdx + 1)),
                        al_wrap((Dst - 1)),
                        i64_vec_set(Out, Dst, El),
                        RelsFwd
                    )
                end
            end
    end.

%% Push every element of proper/improper list `xs` individually onto work stack `stk` (never pushing list spines as calls).
% local
xa_air_m4b_push_all(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_air_m4b_push_all(al_cdr(Xs), al_cons(al_car(Xs), Stk));
            false -> al_cons(Xs, Stk)
        end
    end.

%% Push clause body expressions of a `case` form onto `stk`, skipping constant datum key lists `(car c)`.
% local
xa_air_m4b_push_case_bodies(Cls, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            C = al_car(Cls),
            xa_air_m4b_push_case_bodies(
                al_cdr(Cls),
                case ((is_list(C) andalso C =/= []) andalso al_pairp(al_cdr(C))) of
                    true -> xa_air_m4b_push_all(al_cdr(C), Stk);
                    false -> Stk
                end
            )
    end.

%% True when S-expression stack `stk` contains a non-quoted call `(values ...)` or `(ffi-f64-dot-norm-ptr ...)`.
%% Skips `(quote ...)` data and `(case expr ((keys...) body...) ...)` constant datum key lists.
% local
% -spec xa_air_m4b_sexp_has_mv_prod_p(any()) -> boolean().
xa_air_m4b_sexp_has_mv_prod_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true ->
                    Hd = al_car(X),
                    Tl = al_cdr(X),
                    case (Hd =:= quote) of
                        true -> xa_air_m4b_sexp_has_mv_prod_p(Rem);
                        false -> case (Hd =:= 'case') of
                            true -> xa_air_m4b_sexp_has_mv_prod_p(
                                case (is_list(Tl) andalso Tl =/= []) of
                                    true -> al_cons(al_car(Tl), xa_air_m4b_push_case_bodies(al_cdr(Tl), Rem));
                                    false -> Rem
                                end
                            );
                            false -> case ((Hd =:= values) orelse (Hd =:= 'ffi-f64-dot-norm-ptr')) of
                                true -> true;
                                false -> xa_air_m4b_sexp_has_mv_prod_p(al_cons(Hd, xa_air_m4b_push_all(Tl, Rem)))
                            end
                        end
                    end;
                false -> xa_air_m4b_sexp_has_mv_prod_p(Rem)
            end
    end.

%% Collect every scanned def `(fname params retcnt caps body ...)` whose `retcnt > 1` or `body` contains `values`/`ffi-f64-dot-norm-ptr`.
% local
xa_air_m4b_collect_mv_defs(Defs, M) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> M;
        false ->
            D = al_car(Defs),
            Nm = al_str(al_nth(0, D)),
            Rc = al_nth(2, D),
            Body = al_nth(4, D),
            xa_air_m4b_collect_mv_defs(
                al_cdr(Defs),
                case ((is_number(Rc) andalso (Rc > 1)) orelse
                    al_truthy(xa_air_m4b_sexp_has_mv_prod_p(xa_air_m4b_push_all(Body, nil)))) of
                    true -> al_put(M, Nm, true);
                    false -> M
                end
            )
    end.

%% True when S-expression stack `stk` calls any symbol whose string name is in `mv-m`.
% local
% -spec xa_air_m4b_sexp_calls_mvm_p(any(), any()) -> boolean().
xa_air_m4b_sexp_calls_mvm_p(Stk, MvM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true ->
                    Hd = al_car(X),
                    Tl = al_cdr(X),
                    case (Hd =:= quote) of
                        true -> xa_air_m4b_sexp_calls_mvm_p(Rem, MvM);
                        false -> case (Hd =:= 'case') of
                            true -> xa_air_m4b_sexp_calls_mvm_p(
                                case (is_list(Tl) andalso Tl =/= []) of
                                    true -> al_cons(al_car(Tl), xa_air_m4b_push_case_bodies(al_cdr(Tl), Rem));
                                    false -> Rem
                                end,
                                MvM
                            );
                            false -> case (is_atom(Hd) andalso maps:is_key(al_str(Hd), MvM)) of
                                true -> true;
                                false -> xa_air_m4b_sexp_calls_mvm_p(al_cons(Hd, xa_air_m4b_push_all(Tl, Rem)), MvM)
                            end
                        end
                    end;
                false -> xa_air_m4b_sexp_calls_mvm_p(Rem, MvM)
            end
    end.

%% Push every initializer expression from a `let`/`let*`/`letrec` binding list `bs` individually onto `stk`.
% local
xa_air_m4b_push_let_inits(Bs, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            B = al_car(Bs),
            xa_air_m4b_push_let_inits(
                al_cdr(Bs),
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true -> xa_air_m4b_push_all(al_cdr(B), Stk);
                    false -> Stk
                end
            )
    end.

%% Push every clause test and body expression of a `cond` form individually onto `stk` (so `(cond (mv-prod) ...)`
%% never misreads a bare symbol clause test as a call head).
% local
xa_air_m4b_push_cond_exprs(Cls, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            C = al_car(Cls),
            xa_air_m4b_push_cond_exprs(
                al_cdr(Cls),
                case (is_list(C) andalso C =/= []) of
                    true -> xa_air_m4b_push_all(C, Stk);
                    false -> al_cons(C, Stk)
                end
            )
    end.

%% True when any symbol in `m0` escapes in non-call-head position OR any `(lambda ...)` contains an MV producer.
%% Failing closed when an MV producer can escape as a closure guarantees no `funcall`/`apply` can invoke an MV producer.
% local
% -spec xa_air_m4b_sexp_mv_esc_p(any(), any()) -> boolean().
xa_air_m4b_sexp_mv_esc_p(Stk, M0) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case maps:is_key(al_str(X), M0) of
                    true -> true;
                    false -> xa_air_m4b_sexp_mv_esc_p(Rem, M0)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> Hd = al_car(X),
                    Tl = al_cdr(X),
                    case (Hd =:= quote) of
                        true -> xa_air_m4b_sexp_mv_esc_p(Rem, M0);
                        false -> case (Hd =:= 'cond') of
                            true -> xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_cond_exprs(Tl, Rem), M0);
                            false -> case ((Hd =:= 'case') orelse (Hd =:= match)) of
                                true -> xa_air_m4b_sexp_mv_esc_p(
                                    case (is_list(Tl) andalso Tl =/= []) of
                                        true -> al_cons(al_car(Tl), xa_air_m4b_push_case_bodies(al_cdr(Tl), Rem));
                                        false -> Rem
                                    end,
                                    M0
                                );
                                false -> case (Hd =:= lambda) of
                                    true -> Lb = case (is_list(Tl) andalso Tl =/= []) of
                                        true -> al_cdr(Tl);
                                        false -> nil
                                    end,
                                    case al_truthy(xa_air_m4b_sexp_has_mv_prod_p(xa_air_m4b_push_all(Lb, nil))) of
                                        true -> true;
                                        false -> xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_all(Lb, Rem), M0)
                                    end;
                                    false -> case ((Hd =:= 'let') orelse (Hd =:= 'let*') orelse (Hd =:= letrec)) of
                                        true -> S1 = case (is_list(Tl) andalso Tl =/= []) of
                                            true -> xa_air_m4b_push_all(al_cdr(Tl), Rem);
                                            false -> Rem
                                        end,
                                        Bs = case (is_list(Tl) andalso Tl =/= []) of
                                            true -> al_car(Tl);
                                            false -> nil
                                        end,
                                        xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_let_inits(Bs, S1), M0);
                                        false -> case ((Hd =:= bind) orelse
                                            (Hd =:= 'mv-let') orelse
                                            (Hd =:= 'mv-bind') orelse
                                            (Hd =:= 'multiple-value-bind')) of
                                            true -> xa_air_m4b_sexp_mv_esc_p(
                                                case ((is_list(Tl) andalso Tl =/= []) andalso al_pairp(al_cdr(Tl))) of
                                                    true -> xa_air_m4b_push_all(al_cdr(Tl), Rem);
                                                    false -> Rem
                                                end,
                                                M0
                                            );
                                            false -> case is_atom(Hd) of
                                                true -> xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_all(Tl, Rem), M0);
                                                false -> xa_air_m4b_sexp_mv_esc_p(al_cons(Hd, xa_air_m4b_push_all(Tl, Rem)), M0)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> xa_air_m4b_sexp_mv_esc_p(Rem, M0)
                end
            end
    end.

%% True when any def in `defs` escapes an MV producer from `m0` as a value or contains a multi-value `lambda`.
% local
% -spec xa_air_m4b_defs_mv_esc_p(any(), any()) -> boolean().
xa_air_m4b_defs_mv_esc_p(Defs, M0) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_all(al_nth(4, al_car(Defs)), nil), M0)) of
            true -> true;
            false -> xa_air_m4b_defs_mv_esc_p(al_cdr(Defs), M0)
        end
    end.

%% Return the last element of a non-empty list `xs`.
% local
xa_air_m4b_last_expr(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> al_car(Xs);
        false -> xa_air_m4b_last_expr(al_cdr(Xs))
    end.

%% Push tail expressions of `cond`/`case`/`match` clause list `cls` onto `stk` (`cond-p`: 1-elem `(test)` is tail).
% local
xa_air_m4b_push_clause_tails(Cls, CondP, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            C = al_car(Cls),
            xa_air_m4b_push_clause_tails(
                al_cdr(Cls),
                CondP,
                case (not (is_list(C) andalso C =/= [])) of
                    true -> Stk;
                    false -> case al_pairp(al_cdr(C)) of
                        true -> al_cons(xa_air_m4b_last_expr(al_cdr(C)), Stk);
                        false -> case al_truthy(CondP) of
                            true -> al_cons(al_car(C), Stk);
                            false -> Stk
                        end
                    end
                end
            )
    end.

%% Collect every direct callee symbol reachable in tail position of expressions on `stk` into `m`.
%% Any indirect/closure tailcall (`funcall`/`apply`/`lambda`/non-symbol) sets `'__indirect__` so BFS fails closed.
% local
xa_air_m4b_tail_callees(Stk, M) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> M;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_air_m4b_tail_callees(Rem, M);
                false ->
                    Hd = al_car(X),
                    Tl = al_cdr(X),
                    case (Hd =:= quote) of
                        true -> xa_air_m4b_tail_callees(Rem, M);
                        false -> case (Hd =:= 'if') of
                            true -> S1 = case ((is_list(Tl) andalso Tl =/= []) andalso al_pairp(al_cdr(Tl))) of
                                true -> al_cons(al_nth(1, Tl), Rem);
                                false -> Rem
                            end,
                            S2 = case ((is_list(Tl) andalso Tl =/= []) andalso
                                al_pairp(al_cdr(Tl)) andalso
                                al_pairp(al_cdr(al_cdr(Tl)))) of
                                true -> al_cons(al_nth(2, Tl), S1);
                                false -> S1
                            end,
                            xa_air_m4b_tail_callees(S2, M);
                            false -> case ((Hd =:= progn) orelse
                                (Hd =:= 'begin') orelse
                                (Hd =:= 'with-arena') orelse
                                (Hd =:= 'catch-return') orelse
                                (Hd =:= 'and') orelse
                                (Hd =:= 'or')) of
                                true -> xa_air_m4b_tail_callees(
                                    case (is_list(Tl) andalso Tl =/= []) of
                                        true -> al_cons(xa_air_m4b_last_expr(Tl), Rem);
                                        false -> Rem
                                    end,
                                    M
                                );
                                false -> case ((Hd =:= 'let') orelse
                                    (Hd =:= 'let*') orelse
                                    (Hd =:= letrec) orelse
                                    (Hd =:= 'when') orelse
                                    (Hd =:= unless) orelse
                                    (Hd =:= 'with-caps')) of
                                    true -> xa_air_m4b_tail_callees(
                                        case ((is_list(Tl) andalso Tl =/= []) andalso al_pairp(al_cdr(Tl))) of
                                            true -> al_cons(xa_air_m4b_last_expr(al_cdr(Tl)), Rem);
                                            false -> Rem
                                        end,
                                        M
                                    );
                                    false -> case ((Hd =:= bind) orelse
                                        (Hd =:= 'mv-let') orelse
                                        (Hd =:= 'mv-bind') orelse
                                        (Hd =:= 'multiple-value-bind')) of
                                        true -> xa_air_m4b_tail_callees(
                                            case ((is_list(Tl) andalso Tl =/= []) andalso
                                                al_pairp(al_cdr(Tl)) andalso
                                                al_pairp(al_cdr(al_cdr(Tl)))) of
                                                true -> al_cons(xa_air_m4b_last_expr(al_cdr(al_cdr(Tl))), Rem);
                                                false -> Rem
                                            end,
                                            M
                                        );
                                        false -> case (Hd =:= 'cond') of
                                            true -> xa_air_m4b_tail_callees(xa_air_m4b_push_clause_tails(Tl, true, Rem), M);
                                            false -> case ((Hd =:= 'case') orelse (Hd =:= match)) of
                                                true -> xa_air_m4b_tail_callees(
                                                    case (is_list(Tl) andalso Tl =/= []) of
                                                        true -> xa_air_m4b_push_clause_tails(al_cdr(Tl), nil, Rem);
                                                        false -> Rem
                                                    end,
                                                    M
                                                );
                                                false -> case (Hd =:= values) of
                                                    true -> xa_air_m4b_tail_callees(Rem, M);
                                                    false -> case ((Hd =:= funcall) orelse (Hd =:= apply) orelse (Hd =:= lambda)) of
                                                        true -> xa_air_m4b_tail_callees(Rem, al_put(M, '__indirect__', true));
                                                        false -> case is_atom(Hd) of
                                                            true -> xa_air_m4b_tail_callees(Rem, al_put(M, al_str(Hd), true));
                                                            false -> xa_air_m4b_tail_callees(Rem, al_put(M, '__indirect__', true))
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

%% True when `nm` is a verified non-closure builtin/inline primitive safe in tail position (never an indirect jump).
% local
% -spec xa_air_m4b_safe_tail_bi_p(string(), any()) -> boolean().
xa_air_m4b_safe_tail_bi_p(Nm, RtM) ->
    Bi = xa_air_l_rt_builtin(Nm),
    case case (is_list(Bi) andalso Bi =/= []) of
        true ->
            begin
                Rtn = al_nth(2, Bi),
                case xa_be_x64_peep_rt_sv_p(Rtn) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        maps:is_key(Rtn, RtM)
                end
            end;
        false -> nil
    end of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            ((Nm =:= "cons") orelse
                (Nm =:= "car") orelse
                (Nm =:= "cdr") orelse
                (Nm =:= "list") orelse
                (Nm =:= "vec") orelse
                (Nm =:= "null") orelse
                (Nm =:= "not") orelse
                (Nm =:= "eq") orelse
                (Nm =:= "equal") orelse
                (Nm =:= "error") orelse
                (Nm =:= "+") orelse
                (Nm =:= "-") orelse
                (Nm =:= "*") orelse
                (Nm =:= "/") orelse
                (Nm =:= "mod") orelse
                (Nm =:= "=") orelse
                (Nm =:= "<") orelse
                (Nm =:= ">") orelse
                (Nm =:= "<=") orelse
                (Nm =:= ">=") orelse
                (Nm =:= "fx+") orelse
                (Nm =:= "fx-") orelse
                (Nm =:= "fx*") orelse
                (Nm =:= "fx/") orelse
                (Nm =:= "fxmod") orelse
                (Nm =:= "fx=") orelse
                (Nm =:= "fx<") orelse
                (Nm =:= "fx>") orelse
                (Nm =:= "fx<=") orelse
                (Nm =:= "fx>=") orelse
                (Nm =:= "f64") orelse
                (Nm =:= "f64+") orelse
                (Nm =:= "f64-") orelse
                (Nm =:= "f64*") orelse
                (Nm =:= "f64/") orelse
                (Nm =:= "f64=") orelse
                (Nm =:= "f64<") orelse
                (Nm =:= "f64>") orelse
                (Nm =:= "f64<=") orelse
                (Nm =:= "f64>=") orelse
                (Nm =:= "f64p") orelse
                (Nm =:= "pairp") orelse
                (Nm =:= "symbolp") orelse
                (Nm =:= "stringp") orelse
                (Nm =:= "numberp") orelse
                (Nm =:= "vecp") orelse
                (Nm =:= "int") orelse
                (Nm =:= "str") orelse
                (Nm =:= "sym") orelse
                (Nm =:= "sub") orelse
                (Nm =:= "cat") orelse
                (Nm =:= "len") orelse
                (Nm =:= "at") orelse
                (Nm =:= "put") orelse
                (Nm =:= "get") orelse
                (Nm =:= "has") orelse
                (Nm =:= "nth") orelse
                (Nm =:= "reverse") orelse
                (Nm =:= "string-join") orelse
                (Nm =:= "string-append") orelse
                (Nm =:= "string-ref") orelse
                (Nm =:= "char-code-at") orelse
                (Nm =:= "vec-ref") orelse
                (Nm =:= "vec-len") orelse
                (Nm =:= "vec-set") orelse
                (Nm =:= "i64-vec-ref") orelse
                (Nm =:= "i32-vec-ref") orelse
                (Nm =:= "u8-vec-ref") orelse
                (Nm =:= "f64-vec-ref") orelse
                (Nm =:= "f32-vec-ref"))
    end.

%% Extract a bound variable name string from a parameter/binding entry (`sym` or `(sym type ...)`), else `nil`.
% local
xa_air_m4b_bvar_name(B) ->
    case is_list(B) of
        true -> B;
        false -> case is_atom(B) of
            true -> al_str(B);
            false -> case ((is_list(B) andalso B =/= []) andalso is_list(al_car(B))) of
                true -> al_car(B);
                false -> case ((is_list(B) andalso B =/= []) andalso is_atom(al_car(B))) of
                    true -> al_str(al_car(B));
                    false -> nil
                end
            end
        end
    end.

%% Add every variable name in parameter/binding list `xs` into `m`.
% local
xa_air_m4b_add_bvars(Xs, M) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> M;
        false ->
            Vn = xa_air_m4b_bvar_name(al_car(Xs)),
            xa_air_m4b_add_bvars(
                al_cdr(Xs),
                case (Vn =:= nil orelse Vn =:= []) of
                    true -> M;
                    false -> al_put(M, Vn, true)
                end
            )
    end.

%% Conservatively collect every lexically bound variable name across `stk` into `m` so shadowed tail calls fail closed.
% local
xa_air_m4b_collect_bvars(Stk, M) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> M;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_air_m4b_collect_bvars(Rem, M);
                false ->
                    Hd = al_car(X),
                    Tl = al_cdr(X),
                    case (Hd =:= quote) of
                        true -> xa_air_m4b_collect_bvars(Rem, M);
                        false -> case ((Hd =:= 'let') orelse
                            (Hd =:= 'let*') orelse
                            (Hd =:= letrec) orelse
                            (Hd =:= bind) orelse
                            (Hd =:= 'mv-let') orelse
                            (Hd =:= 'mv-bind') orelse
                            (Hd =:= 'multiple-value-bind') orelse
                            (Hd =:= lambda)) of
                            true -> M1 = case (is_list(Tl) andalso Tl =/= []) of
                                true -> xa_air_m4b_add_bvars(al_car(Tl), M);
                                false -> M
                            end,
                            xa_air_m4b_collect_bvars(xa_air_m4b_push_all(Tl, Rem), M1);
                            false -> xa_air_m4b_collect_bvars(al_cons(Hd, xa_air_m4b_push_all(Tl, Rem)), M)
                        end
                    end
            end
    end.

%% True when every symbol in `ks` is unshadowed by `bvars` and is a known module def in `bmap` or verified builtin.
% local
% -spec xa_air_m4b_tcs_known_p(any(), any(), any(), any()) -> boolean().
xa_air_m4b_tcs_known_p(Ks, Bmap, RtM, Bvars) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ks), Bvars) of
            true -> nil;
            false -> case (maps:is_key(al_car(Ks), Bmap) orelse al_truthy(xa_air_m4b_safe_tail_bi_p(al_car(Ks), RtM))) of
                true -> xa_air_m4b_tcs_known_p(al_cdr(Ks), Bmap, RtM, Bvars);
                false -> nil
            end
        end
    end.

%% Build `(name -> (params . body))` lookup map for scanned def list `defs`.
% local
xa_air_m4b_def_body_map(Defs, M) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> M;
        false ->
            D = al_car(Defs),
            xa_air_m4b_def_body_map(
                al_cdr(Defs),
                al_put(M, al_str(al_nth(0, D)), al_cons(al_nth(1, D), al_nth(4, D)))
            )
    end.

%% Add every def in `defs` that calls any function in `mv-prod` into `acc` (seed for forward tailcall closure).
% local
xa_air_m4b_seed_mv_callers(Defs, MvProd, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            Nm = al_str(al_nth(0, D)),
            Body = al_nth(4, D),
            xa_air_m4b_seed_mv_callers(
                al_cdr(Defs),
                MvProd,
                case (maps:is_key(Nm, MvProd) orelse
                    al_truthy(xa_air_m4b_sexp_calls_mvm_p(xa_air_m4b_push_all(Body, nil), MvProd))) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% Forward-only BFS tailcall closure from worklist `wl` over `bmap`: fails closed (`nil`) on indirect/shadowed/unknown calls.
% local
xa_air_m4b_tail_bfs(Wl, Bmap, RtM, Excl) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Excl;
        false ->
            Nm = al_car(Wl),
            Rem = al_cdr(Wl),
            Ent = maps:get(Nm, Bmap, nil),
            case (Ent =:= nil orelse Ent =:= []) of
                true -> xa_air_m4b_tail_bfs(Rem, Bmap, RtM, Excl);
                false ->
                    Body = al_cdr(Ent),
                    Bvars = xa_air_m4b_collect_bvars(xa_air_m4b_push_all(Body, nil), xa_air_m4b_add_bvars(al_car(Ent), #{})),
                    Tcs = xa_air_m4b_tail_callees(
                        case (is_list(Body) andalso Body =/= []) of
                            true -> [xa_air_m4b_last_expr(Body)];
                            false -> nil
                        end,
                        #{}
                    ),
                    Ks = maps:keys(Tcs),
                    case (maps:is_key('__indirect__', Tcs) orelse
                        (not al_truthy(xa_air_m4b_tcs_known_p(Ks, Bmap, RtM, Bvars)))) of
                        true -> nil;
                        false ->
                            R = xa_air_m4b_tail_bfs_add(Ks, Bmap, Excl, Rem),
                            xa_air_m4b_tail_bfs(al_cdr(R), Bmap, RtM, al_car(R))
                    end
            end
    end.

%% Insert unseen module-def tail-callee names `ks` into `(excl . wl)`.
% local
xa_air_m4b_tail_bfs_add(Ks, Bmap, Excl, Wl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Excl, Wl);
        false ->
            K = al_car(Ks),
            case (maps:is_key(K, Excl) orelse (not maps:is_key(K, Bmap))) of
                true -> xa_air_m4b_tail_bfs_add(al_cdr(Ks), Bmap, Excl, Wl);
                false -> xa_air_m4b_tail_bfs_add(al_cdr(Ks), Bmap, al_put(Excl, K, true), al_cons(K, Wl))
            end
    end.

%% Build `(excl-m . rt-m)` context for closed-world standalone ELF `"sv-clean-x64"` tagging, failing closed (`nil`)
%% whenever any MV producer escapes as a closure, any `lambda` produces MV, or any MV caller reaches an indirect,
%% lexically shadowed, or unknown tailcall.
xa_air_m4b_build_mv_excl_map(Defs, TopDefs) ->
    M0 = xa_air_m4b_collect_mv_defs(TopDefs, xa_air_m4b_collect_mv_defs(Defs, #{})),
    RtM = xa_air_ipa_svnm_x64_rt_map(),
    case (al_len(M0) =:= 0) of
        true -> al_cons(M0, RtM);
        false -> case (al_truthy(xa_air_m4b_defs_mv_esc_p(Defs, M0)) orelse
            al_truthy(xa_air_m4b_defs_mv_esc_p(TopDefs, M0))) of
            true -> nil;
            false -> M1 = xa_air_m4b_seed_mv_callers(TopDefs, M0, xa_air_m4b_seed_mv_callers(Defs, M0, M0)),
            Bmap = xa_air_m4b_def_body_map(TopDefs, xa_air_m4b_def_body_map(Defs, #{})),
            Closed = xa_air_m4b_tail_bfs(maps:keys(M1), Bmap, RtM, M1),
            case (Closed =:= nil orelse Closed =:= []) of
                true -> nil;
                false -> al_cons(Closed, RtM)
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

