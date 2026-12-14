% [Alien pure view (erlang) | 76 fns, 0 structs | 30 effectful]
% effects: sys-exec=2
-module(alien_mod).
-export([xac_acr_no_needles_p/2, xac_acr_source_actor_free_p/1, xac_do_compile_file/5, xac_output_alias_st_p/3, xac_output_alias_p/2, xac_manifest_output_alias_loop/5, xac_build_output_alias_p/3, xac_dup_def_name/1, xac_dup_scan_forms/4, xac_dup_scan_files/3, xac_manifest_dup_paths/4, xac_manifest_dup_err/2, xac_top_def_name/1, xac_export_names_p/2, xac_run_shadow_scan/3, xac_run_shadowed_p/2, xac_validate_out_path_ex/5, xac_validate_out_path/4, xac_validate_obj_outputs/2, xac_do_compile/3, xac_eval_limit_ok_p/1, xac_do_eval_fast/3, xac_probe_lean_exe/0, xac_count_byte_loop/4, xac_count_substr_loop/5, xac_count_substr/2, xac_count_lines/1, xac_lean_ident_start_p/1, xac_lean_ident_char_p/1, xac_lean_skip_char/3, xac_lean_forbidden_tok_p/1, xac_has_lean_warning_loop/3, xac_has_lean_warning_p/1, xac_lean_skip_line_comment/3, xac_lean_skip_block_comment/4, xac_lean_skip_str/3, xac_lean_skip_interp_str/3, xac_lean_count_hashes/4, xac_lean_match_hashes_p/4, xac_lean_skip_raw_str/4, xac_lean_scan_ident_end/3, xac_lc_first/1, xac_parse_lisp/1, xac_is_ws/1, xac_fast_scan_imports/1, xac_is_delim/1, xac_skip_comment/3, xac_skip_str_bytes/3, xac_push_wasm_flags/2]).

%% Return true iff source text src contains none of the conservative actor/import/socket needles.
% -spec xac_acr_no_needles_p(string(), xac_strlist()) -> boolean().
xac_acr_no_needles_p(Src, Needles) ->
    case (Needles =:= nil orelse Needles =:= []) of
        true -> true;
        false -> case (string_find(Src, al_car(Needles), 0) >= 0) of
            true -> nil;
            false -> xac_acr_no_needles_p(Src, al_cdr(Needles))
        end
    end.

%% Conservatively check whether single-file source path is strictly actor-free for stock delegation under --acr.
%% The reader folds ASCII case in every symbol (`SPAWN`, `|Import|` and `DefMacro` name the lowercase forms), so the
%% lowercase needles are matched against an ASCII-lowercased copy of the source.
% !caps: (!fs-ro !try)
% -spec xac_acr_source_actor_free_p(string()) -> boolean().
xac_acr_source_actor_free_p(Path) ->
    R = al_try(fun() -> read_file(Path) end),
    case (not (al_at(R, 0) =:= ok)) of
        true -> nil;
        false ->
            xac_acr_no_needles_p(
                string:lowercase(al_at(R, 1)),
                [
                    "import",
                    "load",
                    "include",
                    "require",
                    "defmacro",
                    "spawn",
                    "self",
                    "send",
                    "recv",
                    "receive",
                    "monitor",
                    "!actors",
                    "supervisor",
                    "link",
                    "unlink",
                    "trap-exit",
                    "exit-actor",
                    "epoll",
                    "__acr",
                    "acr-",
                    "acr_",
                    "unix-",
                    "node-",
                    "future",
                    "pmap",
                    "pfold",
                    "par-run",
                    "par-let",
                    "proc-",
                    "sys-exec",
                    "read-line",
                    "mmap-file",
                    "xa-jit"
                ]
            )
    end.

%% Extract canonical manifest-safe file paths from resolved `(path . src)` pairs, returning nil if any path has CR/LF.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_xao_pair_paths_loop(list(xac_strpair()), xac_strlist()) -> any().
xac_xao_pair_paths_loop(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Raw = al_car(al_car(Pairs)),
            P = case xac_realpath(Raw) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Raw end,
            case ((string_find(P, "\n", 0) >= 0) orelse (string_find(P, "\r", 0) >= 0)) of
                true -> nil;
                false -> xac_xao_pair_paths_loop(al_cdr(Pairs), al_cons(P, Acc))
            end
    end.

%% Ordered list of all output-affecting option keys hashed into `--mod-cache` Layer-3 keys.
% local
% -spec xac_mc_hashed_opt_keys() -> xac_strlist().
xac_mc_hashed_opt_keys() ->
    [
        "target",
        "o0",
        "o2",
        "opt-size",
        "o1-set",
        "shake",
        "no-shake",
        "caps",
        "pure",
        "strict-types",
        "no-typecheck",
        "strict-c-abi",
        "win64-leaf-tier2",
        "check-contracts",
        "lib",
        "lib-prefix",
        "lib-tc",
        "freestanding",
        "minos",
        "sdk-version",
        "android-api",
        "a64-lse",
        "a64-dotprod",
        "gc-size",
        "gc-max-heap",
        "fp-contract",
        "acr",
        "runtime-set",
        "acr-coop",
        "acr-rt-qos",
        "acr-workers",
        "no-actor-fastpath",
        "acr-fastpath",
        "opt",
        "opt-laws",
        "opt-bin",
        "trace",
        "wasm-no-eh",
        "wasm-no-simd",
        "wasm-no-tail-call",
        "wasm-compact",
        "wasm-strip",
        "wasm-import-memory",
        "wasm-embedded",
        "wasm-min-pages",
        "wasm-max-pages",
        "wasm-stack-size"
    ].

%% Driver/routing option keys that do not alter compiled output bytes (safe to ignore in Layer-3 keys).
% local
% -spec xac_mc_driver_opt_keys() -> xac_strlist().
xac_mc_driver_opt_keys() ->
    [
        "file",
        "bin",
        "out-obj",
        "mod-cache",
        "lib-dir",
        "compiler",
        "json",
        "no-macro-cache",
        "fast",
        "native",
        "orig-file",
        "target-set",
        "_mc-dir",
        "_mc-comp-fp"
    ].

%% Deny-by-default check: every active option in `opts` must be explicitly allowlisted for Layer-3 caching.
% local
% -spec xac_mc_opts_allowed_loop(xac_opts(), xac_strlist(), xac_strlist(), xac_strlist()) -> boolean().
xac_mc_opts_allowed_loop(Opts, Ks, Hashed, Driver) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            K = al_car(Ks),
            case al_null(maps:get(K, Opts, nil)) of
                true -> xac_mc_opts_allowed_loop(Opts, al_cdr(Ks), Hashed, Driver);
                false -> case (al_truthy(xac_str_list_contains_p(Hashed, K)) orelse
                    al_truthy(xac_str_list_contains_p(Driver, K))) of
                    true -> xac_mc_opts_allowed_loop(Opts, al_cdr(Ks), Hashed, Driver);
                    false -> nil
                end
            end
    end.

%% True when `opts` is a pure single-output build with only allowlisted keys (fails closed on `--opt-stats`, `--run`, `-g`, etc.).
% local
% -spec xac_mc_art_eligible_p(xac_opts()) -> boolean().
xac_mc_art_eligible_p(Opts) ->
    OutP = case maps:get("out-obj", Opts, nil) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            maps:get("bin", Opts, nil)
    end,
    case is_list(OutP) of
        true ->
            case (al_len(OutP) > 0) of
                true ->
                    xac_mc_opts_allowed_loop(Opts, maps:keys(Opts), xac_mc_hashed_opt_keys(), xac_mc_driver_opt_keys());
                false -> nil
            end;
        false -> nil
    end.

%% Canonical string encoding of one option key/value pair for `--mod-cache` key derivation.
% local
% -spec xac_mc_opt_str(xac_opts(), string()) -> string().
xac_mc_opt_str(Opts, K) ->
    V = maps:get(K, Opts, nil),
    case (V =:= nil orelse V =:= []) of
        true -> "";
        false -> case (V =:= true) of
            true -> (K ++ "=1\n");
            false -> case is_list(V) of
                true -> (K ++ "=" ++ V ++ "\n");
                false -> (K ++ "=" ++ al_str(V) ++ "\n")
            end
        end
    end.

%% Build the canonical frontend/target/codegen flags digest string for `--mod-cache` Layer-3 isolation.
% local
% -spec xac_mc_art_flags_loop(xac_opts(), xac_strlist(), xac_strlist()) -> string().
xac_mc_art_flags_loop(Opts, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xac_mc_art_flags_loop(Opts, al_cdr(Ks), al_cons(xac_mc_opt_str(Opts, al_car(Ks)), Acc))
    end.

%% Digest `--opt` external inputs (`alien-opt` binary SHA-256 and `--opt-laws` file content SHA-256); nil fails closed.
% local
% !caps: (!fs !exec !try)
% -spec xac_mc_opt_extra_fp(xac_opts(), string(), string()) -> any().
xac_mc_opt_extra_fp(Opts, McDir, SelfDir) ->
    case al_null(maps:get("opt", Opts, nil)) of
        true -> "";
        false ->
            Ob = xac_resolve_opt_bin(Opts, SelfDir),
            case al_null(al_car(Ob)) of
                true -> nil;
                false ->
                    Ofp = xac_mc_comp_fp(McDir, al_cdr(Ob)),
                    case (not is_list(Ofp)) of
                        true -> nil;
                        false ->
                            Lp = maps:get("opt-laws", Opts, nil),
                            case (Lp =:= nil orelse Lp =:= []) of
                                true -> ("opt-bin-fp=" ++ Ofp ++ "\n");
                                false ->
                                    Lr = al_try(fun() -> read_file(Lp) end),
                                    case ((al_at(Lr, 0) =:= ok) andalso is_list(al_at(Lr, 1))) of
                                        true -> ("opt-bin-fp=" ++ Ofp ++ "\nopt-laws-sha=" ++ xac_macro_digest(al_at(Lr, 1)) ++ "\n");
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Compute the strict SHA-256 Layer-3 cache key (binding CLI self-fp, compiler fp, opt inputs, all flags, and source bytes), or nil.
% local
% !caps: (!fs !exec !try)
% -spec xac_mc_art_key(xac_opts(), string(), string(), string(), string(), string()) -> any().
xac_mc_art_key(Opts, McDir, SelfFp, CompFp, SelfDir, Src) ->
    OptExtra = xac_mc_opt_extra_fp(Opts, McDir, SelfDir),
    case (OptExtra =:= nil orelse OptExtra =:= []) of
        true -> nil;
        false ->
            Fstr = xac_mc_art_flags_loop(
                Opts,
                xac_mc_hashed_opt_keys(),
                [
                    case (not al_null(maps:get("out-obj", Opts, nil))) of
                        true -> "kind=obj\n";
                        false -> "kind=elf\n"
                    end
                ]
            ),
            xac_macro_digest(("ALNMC3\n" ++ SelfFp ++ "\n" ++ CompFp ++ "\n" ++ OptExtra ++ Fstr ++ "\n" ++ al_str(al_len(Src)) ++ "\n" ++ xac_macro_digest(Src)))
    end.

%% Read and verify a private mode-0600 `ALNMC3` cached binary artifact bound to `key`; returns raw bytes or nil.
% local
% !caps: (!fs-ro !try)
% -spec xac_mc_art_read(string(), string()) -> any().
xac_mc_art_read(Path, Key) ->
    St = xac_try_lstat(Path),
    case (not (al_truthy(St) andalso (al_nth(2, St) =:= 33152) andalso (al_car(St) =< 134217728))) of
        true -> nil;
        false ->
            R = al_try(fun() -> read_file(Path) end),
            case (not ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1)))) of
                true -> nil;
                false ->
                    Raw = al_at(R, 1),
                    N = al_len(Raw),
                    case ((N < 74) orelse (not (al_sub(Raw, 0, 7) =:= "ALNMC3\n")) orelse (not (al_at(Raw, 71) =:= 10))) of
                        true -> nil;
                        false ->
                            Csum = al_sub(Raw, 7, 71),
                            Nl3 = bytes_find_byte(Raw, 72, 10),
                            case ((Nl3 < 73) orelse (al_wrap((Nl3 + 1)) >= N)) of
                                true -> nil;
                                false ->
                                    Dlen = al_sub(Raw, 72, Nl3),
                                    Payload = al_sub(Raw, al_wrap((Nl3 + 1)), N),
                                    Want = xac_macro_digest(("ALNMC3-SUM\n" ++ Key ++ "\n" ++ Payload)),
                                    case ((al_str(al_len(Payload)) =:= Dlen) andalso (Want =:= Csum)) of
                                        true -> Payload;
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Atomically write a key-bound mode-0600 `ALNMC3` artifact via random UUID temp + `sys-rename` + bounded pruning.
% local
% !caps: (!fs !try)
% -spec xac_mc_art_write(string(), string(), string(), string()) -> any().
xac_mc_art_write(Dir, Path, Key, Payload) ->
    Id = xac_read_proc_uuid(),
    case (Id =:= nil orelse Id =:= []) of
        true -> nil;
        false ->
            Csum = xac_macro_digest(("ALNMC3-SUM\n" ++ Key ++ "\n" ++ Payload)),
            Hdr = ("ALNMC3\n" ++ Csum ++ "\n" ++ al_str(al_len(Payload)) ++ "\n"),
            Body = bytes_concat([Hdr, Payload]),
            Tmp = xac_path_join(Dir, (".tmp." ++ Id ++ ".mc3")),
            Wr = al_try(fun() -> case al_truthy(bytes_write_file(Body, Tmp, 384)) of
        true ->
            sys_rename(Tmp, Path);
        false -> nil
    end end),
            case ((al_at(Wr, 0) =:= ok) andalso al_truthy(al_at(Wr, 1))) of
                true -> xac_mc_prune_dir(Dir, Path);
                false ->
                    al_try(fun() -> sys_unlink(Tmp) end),
                    nil
            end
    end.

%% Atomically publish a Layer-3 cache hit via zero-fork CSPRNG sibling staging + `sys-rename` when the parent directory
%% is safe (falling back to a private staging dir), never following output symlinks.
% local
% !caps: (!io !fs !exec !try)
% -spec xac_mc_publish_hit(xac_opts(), string(), any(), integer()) -> integer().
xac_mc_publish_hit(Opts, ArtHit, Bpair, T0) ->
    IsObj = (not al_null(maps:get("out-obj", Opts, nil))),
    OutP = case al_truthy(IsObj) of
        true -> maps:get("out-obj", Opts, nil);
        false -> maps:get("bin", Opts, nil)
    end,
    Mode = case al_truthy(IsObj) of
        true -> 420;
        false -> 493
    end,
    Pdir = xac_dirname(OutP),
    Uuid = case al_truthy(xac_staging_dir_safe_for_file_p(Pdir)) of
        true -> xac_read_proc_uuid();
        false -> nil
    end,
    FastTmp = case al_truthy(Uuid) of
        true -> xac_path_join(Pdir, (".alien-out." ++ Uuid));
        false -> nil
    end,
    case (is_list(FastTmp) andalso al_null(xac_try_lstat(FastTmp))) of
        true ->
            Wr = al_try(fun() -> case al_truthy(bytes_write_file(ArtHit, FastTmp, Mode)) of
        true ->
            sys_rename(FastTmp, OutP);
        false -> nil
    end end),
            Ok = case (al_at(Wr, 0) =:= ok) of true -> al_at(Wr, 1); false -> nil end,
            _Ul = case al_truthy(Ok) of
                true -> nil;
                false -> al_try(fun() -> sys_unlink(FastTmp) end)
            end,
            _Cb = xac_cleanup_bundle(Bpair),
            case al_truthy(Ok) of
                true ->
                    xac_emit_build_ok_sized(Opts, OutP, "mod-cache", "", T0, al_len(ArtHit)),
                    0;
                false -> xac_err_opts(Opts, "compile", ("could not publish output: " ++ OutP), 1, T0)
            end;
        false ->
            xac_let_ok_with(
                e(
                    begin
                        xac_cleanup_bundle(Bpair),
                        xac_err_opts(Opts, "compile", e, 1, T0)
                    end
                ),
                (tmp_dir(xac_build_staging_dir(OutP)))(),
                begin
                    Staged = xac_path_join('tmp-dir', "out.bin"),
                    Wr_1 = al_try(fun() -> case al_truthy(bytes_write_file(ArtHit, Staged, Mode)) of
                        true ->
                            sys_rename(Staged, OutP);
                        false -> nil
                    end end),
                    _Rm = xac_rm_temp_dir('tmp-dir'),
                    _Cb_1 = xac_cleanup_bundle(Bpair),
                    case ((al_at(Wr_1, 0) =:= ok) andalso al_truthy(al_at(Wr_1, 1))) of
                        true ->
                            xac_emit_build_ok_sized(Opts, OutP, "mod-cache", "", T0, al_len(ArtHit)),
                            0;
                        false -> xac_err_opts(Opts, "compile", ("could not publish output: " ++ OutP), 1, T0)
                    end
                end
            )
    end.

%% Execute the miss path for `--file`: run optional E-Graph opt / Tier-2 macro pass (reusing `pre-src` when non-nil),
%% compile, and publish Layer-3 artifact.
% local
% !caps: (!io !fs !net !exec !try)
% -spec xac_compile_staged_miss(xac_opts(), string(), string(), integer(), any(), any(), any(), any(), string(), any(), any(), any()) -> integer().
xac_compile_staged_miss(EffOpts, Compiler, SelfDir, T0, McDir, CompFp, ArtKey, ArtPath, EffWorkPath, Bpair, DirectStage, PreSrc) ->
    OptsMc = case (is_list(McDir) andalso is_list(CompFp)) of
        true -> al_put(al_put(EffOpts, "_mc-dir", McDir), "_mc-comp-fp", CompFp);
        false -> EffOpts
    end,
    OptsW = al_put(al_put(OptsMc, "orig-file", xac_orig_label(EffOpts, "file")), "file", EffWorkPath),
    Rc = case al_truthy(maps:get("opt", OptsW, nil)) of
        true ->
            xac_let_tagged(
                e(
                    begin
                        xac_cleanup_source_stage(DirectStage),
                        xac_cleanup_bundle(Bpair),
                        xac_err_opts(OptsW, "opt", e, 1, T0)
                    end
                ),
                expanded,
                'mac-path',
                mpair,
                xac_macro_source_input_src(OptsW, al_cons(nil, Compiler), EffWorkPath, Bpair, true, PreSrc),
                xac_let_ok_with(
                    e(
                        begin
                            xac_cleanup_mac(mpair),
                            xac_cleanup_source_stage(DirectStage),
                            xac_cleanup_bundle(Bpair),
                            xac_err_opts(OptsW, "opt", e, 1, T0)
                        end
                    ),
                    (opt_pair(xac_run_egraph_opt(OptsW, SelfDir, 'mac-path')))(),
                    begin
                        R2 = xac_do_compile_with(al_put(OptsW, "file", al_cdr('opt-pair')), Compiler, SelfDir, T0),
                        xac_cleanup_opt_pair('opt-pair'),
                        xac_cleanup_mac(mpair),
                        xac_cleanup_source_stage(DirectStage),
                        xac_cleanup_bundle(Bpair),
                        R2
                    end
                )
            );
        false ->
            Mac = xac_macro_compile_input_src(OptsW, al_cons(nil, Compiler), EffWorkPath, Bpair, PreSrc),
            Mpair = case (al_car(Mac) =:= expanded) of
                true -> al_cdr(Mac);
                false -> nil
            end,
            RunOpts = case al_truthy(Mpair) of
                true -> al_put(OptsW, "file", al_cdr(Mpair));
                false -> OptsW
            end,
            R2_1 = xac_do_compile_with(RunOpts, Compiler, SelfDir, T0),
            xac_cleanup_mac(Mpair),
            xac_cleanup_source_stage(DirectStage),
            xac_cleanup_bundle(Bpair),
            R2_1
    end,
    case ((Rc =:= 0) andalso is_list(ArtPath) andalso is_list(ArtKey) andalso is_list(McDir)) of
        true ->
            OutP = case maps:get("out-obj", EffOpts, nil) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:get("bin", EffOpts, nil)
            end,
            Rd = al_try(fun() -> read_file(OutP) end),
            case ((al_at(Rd, 0) =:= ok) andalso is_list(al_at(Rd, 1))) of
                true -> xac_mc_art_write(McDir, ArtPath, ArtKey, al_at(Rd, 1));
                false -> nil
            end;
        false -> nil
    end,
    Rc.

%% Compile a single --file input via import bundling + optional `--mod-cache` (single batched stat, zero-disk-write Layer-3 hit).
% local
% !caps: (!io !fs !net !exec !try)
% -spec xac_do_compile_bundled(xac_opts(), string(), string(), string(), integer(), boolean()) -> integer().
xac_do_compile_bundled(EffOpts, FileP, Compiler, SelfDir, T0, LibOk) ->
    McRes = xac_mc_resolve_dir_checked(EffOpts),
    case (al_car(McRes) =:= err) of
        true -> xac_err_opts(EffOpts, "compile", al_cdr(McRes), 1, T0);
        false ->
            McDir = case (al_car(McRes) =:= ok) of
                true -> al_cdr(McRes);
                false -> nil
            end,
            Fps = case is_list(McDir) of
                true -> xac_mc_dual_fps(McDir, Compiler);
                false -> nil
            end,
            CompRec = case al_truthy(Fps) of
                true -> al_at(Fps, 0);
                false -> nil
            end,
            CompFp = case al_truthy(CompRec) of
                true -> al_at(CompRec, 2);
                false -> nil
            end,
            SelfFp = case al_truthy(Fps) of
                true -> al_at(Fps, 1);
                false -> nil
            end,
            PreMc = case (is_list(McDir) andalso is_list(SelfFp)) of
                true -> [ok | al_cons(McDir, SelfFp)];
                false -> [off]
            end,
            ArtElig = case is_list(SelfFp) of
                true ->
                    case is_list(CompFp) of true -> xac_mc_art_eligible_p(EffOpts); false -> nil end;
                false -> nil
            end,
            Bres = xac_prepare_bundle_src_opt(
                EffOpts,
                FileP,
                LibOk,
                SelfDir,
                al_cons(nil, Compiler),
                PreMc,
                CompRec,
                (not al_truthy(ArtElig)),
                true
            ),
            case (al_car(Bres) =:= err) of
                true -> xac_err_opts(EffOpts, "compile", al_cdr(Bres), 1, T0);
                false -> case ((al_car(Bres) =:= raw) orelse (al_car(Bres) =:= 'direct-src')) of
                    true -> IsDir = (al_car(Bres) =:= 'direct-src'),
                    RawSrc = case al_truthy(IsDir) of
                        true -> al_cdr(al_cdr(Bres));
                        false -> al_at(al_cdr(Bres), 2)
                    end,
                    ArtKey = xac_mc_art_key(EffOpts, McDir, SelfFp, CompFp, SelfDir, RawSrc),
                    ArtPath = case is_list(ArtKey) of
                        true -> xac_path_join(McDir, ("art_" ++ ArtKey ++ ".mc3"));
                        false -> nil
                    end,
                    ArtHit = case is_list(ArtPath) of
                        true -> xac_mc_art_read(ArtPath, ArtKey);
                        false -> nil
                    end,
                    case is_list(ArtHit) of
                        true -> xac_mc_publish_hit(EffOpts, ArtHit, nil, T0);
                        false ->
                            Mv = case al_truthy(IsDir) of
                                true -> nil;
                                false ->
                                    Rv = al_cdr(Bres),
                                    xac_finish_bundle_macros(
                                        EffOpts,
                                        SelfDir,
                                        al_cons(nil, Compiler),
                                        CompRec,
                                        al_at(Rv, 0),
                                        al_at(Rv, 1)
                                    )
                            end,
                            WorkSrc = case al_truthy(IsDir) of
                                true -> RawSrc;
                                false -> al_at(Mv, 3)
                            end,
                            StRes = case ((not al_truthy(IsDir)) orelse is_list(ArtKey)) of
                                true -> xac_stage_source(WorkSrc);
                                false -> [true]
                            end,
                            case (not al_truthy(al_car(StRes))) of
                                true -> xac_err_opts(EffOpts, "compile", al_cdr(StRes), 1, T0);
                                false ->
                                    StPair = al_cdr(StRes),
                                    Bpair = case al_truthy(IsDir) of
                                        true -> nil;
                                        false -> al_cons(al_vec([StPair, al_at(Mv, 0), al_at(Mv, 1), al_at(Mv, 2)]), al_cdr(StPair))
                                    end,
                                    DirectStage = case al_truthy(IsDir) of
                                        true -> StPair;
                                        false -> nil
                                    end,
                                    EffWorkPath = case al_truthy(StPair) of
                                        true -> al_cdr(StPair);
                                        false -> al_car(al_cdr(Bres))
                                    end,
                                    xac_compile_staged_miss(
                                        EffOpts,
                                        Compiler,
                                        SelfDir,
                                        T0,
                                        McDir,
                                        CompFp,
                                        ArtKey,
                                        ArtPath,
                                        EffWorkPath,
                                        Bpair,
                                        DirectStage,
                                        case al_truthy(IsDir) of
                                            true -> RawSrc;
                                            false -> WorkSrc
                                        end
                                    )
                            end
                    end;
                    false -> case (al_car(Bres) =:= 'direct-fast') of
                        true -> xac_compile_staged_miss(
                            EffOpts,
                            Compiler,
                            SelfDir,
                            T0,
                            McDir,
                            CompFp,
                            nil,
                            nil,
                            al_car(al_cdr(Bres)),
                            nil,
                            nil,
                            al_cdr(al_cdr(Bres))
                        );
                        false -> IsB = (al_car(Bres) =:= bundled),
                        Bpair_1 = case al_truthy(IsB) of
                            true -> al_cdr(Bres);
                            false -> nil
                        end,
                        WorkPath = case al_truthy(IsB) of
                            true -> al_cdr(Bpair_1);
                            false -> al_cdr(Bres)
                        end,
                        xac_compile_staged_miss(
                            EffOpts,
                            Compiler,
                            SelfDir,
                            T0,
                            McDir,
                            CompFp,
                            nil,
                            nil,
                            WorkPath,
                            Bpair_1,
                            nil,
                            nil
                        )
                    end
                end
            end
    end.

%% Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes.
% local
% !caps: (!io !fs !net !exec !try)
% -spec xac_do_compile_file_ex(xac_opts(), string(), string(), string(), integer(), boolean()) -> integer().
xac_do_compile_file_ex(Opts, FileP, Compiler, SelfDir, T0, LibOk) ->
    WantXao = ((not al_null(maps:get("xao-cache", Opts, nil))) orelse
        (not al_null(maps:get("auto-xao", Opts, nil)))),
    AcrFp = case al_truthy(maps:get("acr", Opts, nil)) of
        true ->
            case (not al_truthy(WantXao)) of
                true ->
                    case al_null(maps:get("acr-coop", Opts, nil)) of
                        true ->
                            case al_null(maps:get("acr-rt-qos", Opts, nil)) of
                                true ->
                                    case al_null(maps:get("acr-workers", Opts, nil)) of
                                        true ->
                                            case al_null(maps:get("no-actor-fastpath", Opts, nil)) of
                                                true ->
                                                    case (not al_truthy(xac_a64_target_p(Opts))) of
                                                        true ->
                                                            case (not al_truthy(xac_apple_target_p(Opts))) of
                                                                true ->
                                                                    xac_acr_source_actor_free_p(FileP);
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
    Opts0 = case al_truthy(AcrFp) of
        true -> al_put(Opts, "acr-fastpath", true);
        false -> Opts
    end,
    EffOpts = case (al_truthy(maps:get("auto-xao", Opts0, nil)) andalso al_null(maps:get("xao-cache", Opts0, nil))) of
        true -> al_put(Opts0, "xao-cache", xac_path_join(xac_dirname(FileP), ".alien_xao_cache"));
        false -> Opts0
    end,
    XaoDir = maps:get("xao-cache", EffOpts, nil),
    UseXao = ((not (XaoDir =:= nil orelse XaoDir =:= [])) andalso al_null(maps:get("opt", EffOpts, nil))),
    case al_truthy(UseXao) of
        true ->
            SecErr = xac_unsupported_xao_flags_err(
                EffOpts,
                case al_truthy(maps:get("auto-xao", EffOpts, nil)) of
                    true -> "--auto-xao";
                    false -> "--xao-cache"
                end
            ),
            case (not (SecErr =:= nil orelse SecErr =:= [])) of
                true -> xac_err_opts(EffOpts, "compile", SecErr, 1, T0);
                false ->
                    Dres = xac_resolve_entry_deps_ex(EffOpts, FileP, LibOk),
                    case (al_car(Dres) =:= err) of
                        true -> xac_err_opts(EffOpts, "compile", al_cdr(Dres), 1, T0);
                        false -> case (al_car(Dres) =:= direct) of
                            true -> AbsF = case xac_realpath(FileP) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    FileP
                            end,
                            xac_do_compile_with(
                                al_put(al_put(EffOpts, "xao-files", [AbsF]), "xao-nan-fallback", true),
                                Compiler,
                                SelfDir,
                                T0
                            );
                            false -> Xpaths = xac_xao_pair_paths_loop(al_cdr(Dres), nil),
                            case (not (Xpaths =:= nil orelse Xpaths =:= [])) of
                                true ->
                                    xac_do_compile_with(
                                        al_put(al_put(al_put(EffOpts, "orig-file", xac_orig_label(EffOpts, "file")), "xao-files", Xpaths), "xao-nan-fallback", true),
                                        Compiler,
                                        SelfDir,
                                        T0
                                    );
                                false ->
                                    Bsrc = xac_concat_pair_contents_loop(al_cdr(Dres), nil),
                                    xac_let_ok_with(
                                        e(xac_err_opts(EffOpts, "compile", e, 1, T0)),
                                        (cached(xac_ensure_bundle_cached(XaoDir, Bsrc)))(),
                                        xac_do_compile_with(
                                            al_put(al_put(al_put(EffOpts, "orig-file", xac_orig_label(EffOpts, "file")), "xao-files", [cached]), "xao-nan-fallback", true),
                                            Compiler,
                                            SelfDir,
                                            T0
                                        )
                                    )
                            end
                        end
                    end
            end;
        false -> xac_do_compile_bundled(EffOpts, FileP, Compiler, SelfDir, T0, LibOk)
    end.

%% Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes.
% !caps: (!io !fs !net !exec !try)
% -spec xac_do_compile_file(xac_opts(), string(), string(), string(), integer()) -> integer().
xac_do_compile_file(Opts, FileP, Compiler, SelfDir, T0) ->
    xac_do_compile_file_ex(Opts, FileP, Compiler, SelfDir, T0, nil).

%% Compare precomputed stat tuples for output and input, falling back to realpath / test -ef only when size/mtime/mode match.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_output_alias_sts_p(any(), any(), any(), any()) -> boolean().
xac_output_alias_sts_p(Output, OutSt, Input, InSt) ->
    case ((Output =:= nil orelse Output =:= []) orelse
        (OutSt =:= nil orelse OutSt =:= []) orelse
        (Input =:= nil orelse Input =:= []) orelse
        (InSt =:= nil orelse InSt =:= [])) of
        true -> nil;
        false -> case ((not (al_nth(0, OutSt) =:= al_nth(0, InSt))) orelse
            (not (al_nth(1, OutSt) =:= al_nth(1, InSt))) orelse
            (not (al_nth(2, OutSt) =:= al_nth(2, InSt)))) of
            true -> nil;
            false -> Ro = xac_realpath(Output),
            Ri = xac_realpath(Input),
            case (al_truthy(Ro) andalso al_truthy(Ri) andalso (Ro =:= Ri)) of
                true -> true;
                false -> (al_car(sys_exec(["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", Output, Input], "")) =:= 0)
            end
        end
    end.

%% Check whether output (with precomputed sys-stat tuple out-st) aliases input, falling back to shell test -ef only for distinct canonical paths sharing size/mtime/mode (hard links).
% !caps: (!fs-ro !exec !try)
% -spec xac_output_alias_st_p(any(), any(), any()) -> boolean().
xac_output_alias_st_p(Output, OutSt, Input) ->
    case ((Output =:= nil orelse Output =:= []) orelse
        (OutSt =:= nil orelse OutSt =:= []) orelse
        (Input =:= nil orelse Input =:= [])) of
        true -> nil;
        false -> xac_output_alias_sts_p(Output, OutSt, Input, xac_try_stat(Input))
    end.

%% Check whether two existing paths refer to the same file without forking in the common non-hardlink case.
% !caps: (!fs-ro !exec !try)
% -spec xac_output_alias_p(any(), any()) -> boolean().
xac_output_alias_p(Output, Input) ->
    case ((Output =:= nil orelse Output =:= []) orelse (Input =:= nil orelse Input =:= [])) of
        true -> nil;
        false -> xac_output_alias_st_p(Output, xac_try_stat(Output), Input)
    end.

%% Scan every non-comment manifest entry to ensure a build output path does not alias any manifest input file.
% !caps: (!exec !fs-ro !try)
% -spec xac_manifest_output_alias_loop(string(), integer(), string(), any(), any()) -> boolean().
xac_manifest_output_alias_loop(Text, Pos, Output, OutSt, ManDir) ->
    case (Pos >= al_len(Text)) of
        true -> nil;
        false ->
            Nl = string_find(Text, "\n", Pos),
            End = case (Nl < 0) of
                true -> al_len(Text);
                false -> Nl
            end,
            Entry = xac_trim(al_sub(Text, Pos, End)),
            case ((al_len(Entry) > 0) andalso
                (not (al_at(Entry, 0) =:= 35)) andalso
                al_truthy(xac_output_alias_st_p(
                    Output,
                    OutSt,
                    case (al_truthy(ManDir) andalso
                        (not al_truthy(xac_abs_path_p(Entry))) andalso
                        (not al_truthy(xac_regular_file_p(Entry)))) of
                        true -> xac_path_join(ManDir, Entry);
                        false -> Entry
                    end
                ))) of
                true -> true;
                false -> xac_manifest_output_alias_loop(Text, al_wrap((End + 1)), Output, OutSt, ManDir)
            end
    end.

%% Check whether a proposed build output aliases the compiler, source, manifest, or manifest members, reusing cached stat tuples.
% local
% !caps: (!exec !fs-ro !try)
% -spec xac_build_output_alias_with_st_p(xac_opts(), any(), string(), any(), any()) -> boolean().
xac_build_output_alias_with_st_p(Opts, Output, Compiler, CompSt, FileSt) ->
    case (Output =:= nil orelse Output =:= []) of
        true -> nil;
        false ->
            OutSt = xac_try_stat(Output),
            case (OutSt =:= nil orelse OutSt =:= []) of
                true -> nil;
                false ->
                    Manifest = maps:get("manifest", Opts, nil),
                    FileP = maps:get("file", Opts, nil),
                    case case (CompSt =:= nil orelse CompSt =:= []) of
                        true -> xac_output_alias_st_p(Output, OutSt, Compiler);
                        false -> xac_output_alias_sts_p(Output, OutSt, Compiler, CompSt)
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case case (FileP =:= nil orelse FileP =:= []) of
                                true -> nil;
                                false -> case (FileSt =:= nil orelse FileSt =:= []) of
                                    true -> xac_output_alias_st_p(Output, OutSt, FileP);
                                    false -> xac_output_alias_sts_p(Output, OutSt, FileP, FileSt)
                                end
                            end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case xac_output_alias_st_p(Output, OutSt, Manifest) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case al_truthy(Manifest) of
                                                true ->
                                                    begin
                                                        Mr = xac_try_read_file(Manifest),
                                                        case al_truthy(al_car(Mr)) of
                                                            true ->
                                                                xac_manifest_output_alias_loop(
                                                                    al_cdr(Mr),
                                                                    0,
                                                                    Output,
                                                                    OutSt,
                                                                    case al_truthy(maps:get("xao-cache", Opts, nil)) of
                                                                        true -> xac_dirname(Manifest);
                                                                        false -> nil
                                                                    end
                                                                );
                                                            false -> nil
                                                        end
                                                    end;
                                                false -> nil
                                            end
                                    end
                            end
                    end
            end
    end.

%% Check whether a proposed build output aliases the compiler binary, source file, manifest, or any manifest member.
% !caps: (!exec !fs-ro !try)
% -spec xac_build_output_alias_p(xac_opts(), any(), string()) -> boolean().
xac_build_output_alias_p(Opts, Output, Compiler) ->
    xac_build_output_alias_with_st_p(Opts, Output, Compiler, nil, nil).

%% Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
%% `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
%% their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
%% `strict` (whole-program build, one flat scope) also rejects private `def-` collisions; XAO builds give every file its
%% own scope for private helpers (a private helper may shadow a public name of another file inside its own unit), so only
%% two PUBLIC definitions of one name in different files are an error there.
%% Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil for other forms.
% -spec xac_dup_def_name(any()) -> any().
xac_dup_def_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        al_pairp(al_cdr(F)) andalso
        is_atom(al_car(F)) andalso
        ((al_str(al_car(F)) =:= "def") orelse
            (al_str(al_car(F)) =:= "defun") orelse
            (al_str(al_car(F)) =:= "def-") orelse
            (al_str(al_car(F)) =:= "defun-local"))) of
        true ->
            Hdr = al_nth(1, F),
            Nm = case is_atom(Hdr) of
                true -> Hdr;
                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
                    true -> al_car(Hdr);
                    false -> nil
                end
            end,
            case al_truthy(Nm) of
                true -> al_cons(al_str(Nm), ((al_str(al_car(F)) =:= "def") orelse (al_str(al_car(F)) =:= "defun")));
                false -> nil
            end;
        false -> nil
    end.

%% Scan one file's top-level forms for cross-file duplicate definitions under strict or public-only rules.
% -spec xac_dup_scan_forms(list(any()), string(), xac_dupseenmap(), boolean()) -> any().
xac_dup_scan_forms(Forms, Path, Seen, Strict) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Seen;
        false ->
            D = xac_dup_def_name(al_car(Forms)),
            Nm = case al_truthy(D) of
                true -> al_car(D);
                false -> nil
            end,
            Prev = case al_truthy(Nm) of
                true -> maps:get(Nm, Seen, nil);
                false -> nil
            end,
            PubPath = case al_truthy(Prev) of
                true -> al_cdr(Prev);
                false -> nil
            end,
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xac_dup_scan_forms(al_cdr(Forms), Path, Seen, Strict);
                false -> case (al_truthy(Strict) andalso al_truthy(Prev) andalso (not (al_car(Prev) =:= Path))) of
                    true -> ("Duplicate definition of " ++ Nm ++ " (in " ++ al_car(Prev) ++ " and " ++ Path ++ ")");
                    false -> case (al_truthy(al_cdr(D)) andalso al_truthy(PubPath) andalso (not (PubPath =:= Path))) of
                        true -> ("Duplicate definition of " ++ Nm ++ " (in " ++ PubPath ++ " and " ++ Path ++ ")");
                        false -> xac_dup_scan_forms(
                            al_cdr(Forms),
                            Path,
                            al_put(Seen, Nm, al_cons(case al_truthy(Prev) of
                                true -> al_car(Prev);
                                false -> Path
                            end, case al_truthy(al_cdr(D)) of
                                true ->
                                    case al_truthy(PubPath) of
                                        true -> PubPath;
                                        false -> Path
                                    end;
                                false -> PubPath
                            end)),
                            Strict
                        )
                    end
                end
            end
    end.

%% Parse and check a list of manifest files for duplicate top-level definitions across files.
% !caps: (!fs-ro !try)
% -spec xac_dup_scan_files(xac_strlist(), xac_dupseenmap(), boolean()) -> any().
xac_dup_scan_files(Paths, Seen, Strict) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false ->
            Rd = xac_try_read_file(al_car(Paths)),
            case al_null(al_car(Rd)) of
                true -> al_cdr(Rd);
                false ->
                    Pr = xac_parse_lisp(al_cdr(Rd)),
                    R = case al_truthy(al_car(Pr)) of
                        true -> xac_dup_scan_forms(al_cdr(Pr), al_car(Paths), Seen, Strict);
                        false -> Seen
                    end,
                    case is_list(R) of
                        true -> R;
                        false -> xac_dup_scan_files(al_cdr(Paths), R, Strict)
                    end
            end
    end.

%% Resolve non-comment regular file paths listed in a manifest for cross-file duplicate checking.
% !caps: (!fs-ro !try)
% -spec xac_manifest_dup_paths(string(), integer(), string(), xac_strlist()) -> xac_strlist().
xac_manifest_dup_paths(Text, Pos, ManDir, Acc) ->
    case (Pos >= al_len(Text)) of
        true -> lists:reverse(Acc);
        false ->
            Nl = string_find(Text, "\n", Pos),
            End = case (Nl < 0) of
                true -> al_len(Text);
                false -> Nl
            end,
            Entry = xac_trim(al_sub(Text, Pos, End)),
            P = case ((not al_truthy(xac_abs_path_p(Entry))) andalso (not al_truthy(xac_regular_file_p(Entry)))) of
                true -> xac_path_join(ManDir, Entry);
                false -> Entry
            end,
            xac_manifest_dup_paths(
                Text,
                al_wrap((End + 1)),
                ManDir,
                case ((al_len(Entry) > 0) andalso
                    (not (al_at(Entry, 0) =:= 35)) andalso
                    al_truthy(xac_regular_file_p(P))) of
                    true -> al_cons(P, Acc);
                    false -> Acc
                end
            )
    end.

%% Run cross-file duplicate definition validation over all files referenced by a manifest.
% !caps: (!fs-ro !try)
% -spec xac_manifest_dup_err(string(), boolean()) -> any().
xac_manifest_dup_err(Manifest, Strict) ->
    Rd = xac_try_read_file(Manifest),
    case al_null(al_car(Rd)) of
        true -> al_cdr(Rd);
        false -> xac_dup_scan_files(xac_manifest_dup_paths(al_cdr(Rd), 0, xac_dirname(Manifest), nil), #{}, Strict)
    end.

%% Name defined by a top-level `def`/`defun`/`def-`/`defun-local` form (plain or generic `(name tp ...)` header), or nil.
% -spec xac_top_def_name(any()) -> any().
xac_top_def_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        al_pairp(al_cdr(F)) andalso
        al_truthy(xac_str_list_contains_p(["def", "defun", "def-", "defun-local"], al_str(al_car(F))))) of
        true ->
            Nm = al_nth(1, F),
            case is_atom(Nm) of
                true -> al_str(Nm);
                false -> case ((is_list(Nm) andalso Nm =/= []) andalso is_atom(al_car(Nm)) andalso al_pairp(al_cdr(Nm))) of
                    true -> al_str(al_car(Nm));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% True when a top-level `(export ...)` form's symbol list names `nm`.
% -spec xac_export_names_p(any(), string()) -> boolean().
xac_export_names_p(Syms, Nm) ->
    case (not (is_list(Syms) andalso Syms =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Syms)) andalso (al_str(al_car(Syms)) =:= Nm)) of
            true -> true;
            false -> xac_export_names_p(al_cdr(Syms), Nm)
        end
    end.

%% Scan top-level forms into `#(cli-main-public fn-defined exports-seen cli-main-listed)` for `xac-run-shadowed-p`.
% -spec xac_run_shadow_scan(any(), string(), list(any())) -> list(any()).
xac_run_shadow_scan(Forms, Fn, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Hd = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true -> al_str(al_car(F));
                false -> ""
            end,
            Nm = xac_top_def_name(F),
            xac_run_shadow_scan(
                al_cdr(Forms),
                Fn,
                case (Hd =:= "export") of
                    true -> al_vec([
                        al_at(Acc, 0),
                        al_at(Acc, 1),
                        true,
                        case al_at(Acc, 3) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xac_export_names_p(al_cdr(F), "xa-cli-main")
                        end
                    ]);
                    false -> case (Nm =:= nil orelse Nm =:= []) of
                        true -> Acc;
                        false -> al_vec([
                            case al_at(Acc, 0) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    ((Nm =:= "xa-cli-main") andalso ((Hd =:= "def") orelse (Hd =:= "defun")))
                            end,
                            case al_at(Acc, 1) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    (Nm =:= Fn)
                            end,
                            al_at(Acc, 2),
                            al_at(Acc, 3)
                        ])
                    end
                end
            )
    end.

%% A compiled program whose exported `xa-cli-main` owns argv ignores `--call`, so `--run <fn>` naming another
%% top-level function of the entry file would silently run `xa-cli-main` instead (`--jit-aln` calls `fn`).
% !caps: (!fs-ro !try)
% -spec xac_run_shadowed_p(string(), any()) -> boolean().
xac_run_shadowed_p(Path, Fn) ->
    case ((not is_list(Fn)) orelse (string:lowercase(Fn) =:= "xa-cli-main")) of
        true -> nil;
        false ->
            R = al_try(fun() -> read_file(Path) end),
            Txt = case (al_at(R, 0) =:= ok) of
                true -> al_at(R, 1);
                false -> ""
            end,
            case (string_find(string:lowercase(Txt), "xa-cli-main", 0) < 0) of
                true -> nil;
                false ->
                    Pr = al_try_parse_lisp(Txt),
                    case (not (al_at(Pr, 0) =:= ok)) of
                        true -> nil;
                        false ->
                            Acc = xac_run_shadow_scan(al_at(Pr, 1), string:lowercase(Fn), al_vec([nil, nil, nil, nil])),
                            case al_truthy(al_at(Acc, 0)) of
                                true ->
                                    case al_truthy(al_at(Acc, 1)) of
                                        true ->
                                            case (not al_truthy(al_at(Acc, 2))) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    al_at(Acc, 3)
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end
    end.

%% Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files, optionally permitting legal POSIX tab/LF/CR bytes.
% !caps: (!fs-ro !exec !try)
% -spec xac_validate_out_path_ex(xac_opts(), string(), any(), string(), boolean()) -> any().
xac_validate_out_path_ex(Opts, Flag, OutP, Compiler, AllowWsCtrl) ->
    case (OutP =:= nil orelse OutP =:= []) of
        true -> nil;
        false -> case ((al_len(OutP) =:= 0) orelse
            al_truthy(case al_truthy(AllowWsCtrl) of
                true -> xac_has_bad_ctrl_p(OutP);
                false -> xac_has_bad_path_ctrl_p(OutP)
            end)) of
            true -> ("invalid " ++ Flag ++ " path: " ++ OutP);
            false -> Shit = xac_path_symlink_hit_ex(OutP, AllowWsCtrl),
            case (not (Shit =:= nil orelse Shit =:= [])) of
                true -> ("Security error: refusing symlinked " ++ Flag ++ " path: " ++ Shit);
                false -> case al_truthy(xac_build_output_alias_p(Opts, OutP, Compiler)) of
                    true -> (Flag ++ " aliases a compiler input");
                    false -> case al_truthy(begin
                        St = xac_try_stat(OutP),
                        case al_truthy(St) of true -> al_nth(3, St); false -> nil end
                    end) of
                        true -> (Flag ++ " path is a directory: " ++ OutP);
                        false -> case al_truthy(begin
                            Lst = xac_try_lstat(OutP),
                            case al_truthy(Lst) of true -> (not ((al_nth(2, Lst) band 61440) =:= 32768)); false -> nil end
                        end) of
                            true -> ("Security error: refusing non-regular " ++ Flag ++ " path: " ++ OutP);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files.
% !caps: (!fs-ro !exec !try)
% -spec xac_validate_out_path(xac_opts(), string(), any(), string()) -> any().
xac_validate_out_path(Opts, Flag, OutP, Compiler) ->
    xac_validate_out_path_ex(Opts, Flag, OutP, Compiler, nil).

%% Validate all active object/link/header output paths and check for output-to-header aliasing.
% !caps: (!fs-ro !exec !try)
% -spec xac_validate_obj_outputs(xac_opts(), string()) -> any().
xac_validate_obj_outputs(Opts, Compiler) ->
    OutObj = maps:get("out-obj", Opts, nil),
    LinkExe = maps:get("link-exe", Opts, nil),
    LinkShared = maps:get("link-shared", Opts, nil),
    LinkStatic = maps:get("link-staticlib", Opts, nil),
    Hdr = maps:get("emit-header", Opts, nil),
    Primary = case OutObj of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case LinkExe of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case LinkShared of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> LinkStatic end
            end
    end,
    E1 = xac_validate_out_path(Opts, "--out-obj", OutObj, Compiler),
    E2 = case al_truthy(E1) of
        true -> E1;
        false -> xac_validate_out_path(Opts, "--link-exe", LinkExe, Compiler)
    end,
    E3 = case al_truthy(E2) of
        true -> E2;
        false -> xac_validate_out_path(Opts, "--link-shared", LinkShared, Compiler)
    end,
    E4 = case al_truthy(E3) of
        true -> E3;
        false -> xac_validate_out_path(Opts, "--link-staticlib", LinkStatic, Compiler)
    end,
    Mm = maps:get("emit-modulemap", Opts, nil),
    E5 = case al_truthy(E4) of
        true -> E4;
        false -> xac_validate_out_path(Opts, "--emit-header", Hdr, Compiler)
    end,
    E6 = case al_truthy(E5) of
        true -> E5;
        false -> xac_validate_out_path(Opts, "--emit-modulemap", Mm, Compiler)
    end,
    case (not (E6 =:= nil orelse E6 =:= [])) of
        true -> E6;
        false -> case (al_truthy(xac_wasm_flags_p(Opts)) andalso
            (not (al_truthy(xac_wasm_target_p(Opts)) andalso (not (OutObj =:= nil orelse OutObj =:= []))))) of
            true -> "--wasm-* flags require --target wasm32-unknown-unknown or wasm32-wasi with --out-obj <path.wasm>";
            false -> case (al_truthy(maps:get("wasm-import-memory", Opts, nil)) andalso
                (not (maps:get("target", Opts, nil) =:= "wasm32-unknown-unknown"))) of
                true -> "--wasm-import-memory requires --target wasm32-web (wasm32-unknown-unknown)";
                false -> case (not al_null(xac_soname_err(Opts))) of
                    true -> xac_soname_err(Opts);
                    false -> case ((not (Hdr =:= nil orelse Hdr =:= [])) andalso
                        (not (Primary =:= nil orelse Primary =:= [])) andalso
                        al_truthy(xac_fs_paths_alias_p(Hdr, Primary))) of
                        true -> "--emit-header path aliases the primary build output";
                        false -> case ((not (Mm =:= nil orelse Mm =:= [])) andalso
                            (not (Primary =:= nil orelse Primary =:= [])) andalso
                            al_truthy(xac_fs_paths_alias_p(Mm, Primary))) of
                            true -> "--emit-modulemap path aliases the primary build output";
                            false -> case ((not (Mm =:= nil orelse Mm =:= [])) andalso
                                (not (Hdr =:= nil orelse Hdr =:= [])) andalso
                                al_truthy(xac_fs_paths_alias_p(Mm, Hdr))) of
                                true -> "--emit-modulemap path aliases the --emit-header path";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Run opt-in static warnings (`--warn=...`) on `file-p`, emitting stderr/JSON output and failing under `-Werror`.
% local
% !caps: (!io !fs !exec !try)
% -spec xac_run_static_warnings(xac_opts(), string(), integer()) -> xac_result(any()).
xac_run_static_warnings(Opts, FileP, T0) ->
    Mask = al_map_get_or(Opts, "warn-mask", 0),
    case (Mask =:= 0) of
        true -> al_cons(true, Opts);
        false ->
            Rd = al_try(fun() -> read_file(FileP) end),
            Src = case ((al_at(Rd, 0) =:= ok) andalso is_list(al_at(Rd, 1))) of
                true -> al_at(Rd, 1);
                false -> ""
            end,
            Ws = xac_warn_analyze_src(Src, Mask),
            Wjson = xac_warn_json_array(FileP, Ws, nil),
            case (Ws =:= nil orelse Ws =:= []) of
                true -> al_cons(true, case al_truthy(maps:get("json", Opts, nil)) of
    true -> al_put(Opts, "warn-json", "[]");
    false -> Opts
end);
                false -> case al_truthy(maps:get("warn-error", Opts, nil)) of
                    true -> case al_truthy(maps:get("json", Opts, nil)) of
                        true ->
                            Ms = xac_format_ms((sys_time_ns() - T0)),
                            print(("{\"ok\":false,\"stage\":\"compile\",\"error\":\"warnings treated as errors (-Werror)\",\"warnings\":" ++ Wjson ++ ",\"ms\":" ++ Ms ++ "}"));
                        false ->
                            xac_write_stderr(xac_warn_format_text(FileP, Src, Ws, xac_diag_plain_p(Opts), nil)),
                            xac_write_stderr("xa_cli: error: warnings treated as errors (-Werror)\n")
                    end,
                    al_cons(nil, 1);
                    false -> case (not al_truthy(maps:get("json", Opts, nil))) of
                        true -> xac_write_stderr(xac_warn_format_text(FileP, Src, Ws, xac_diag_plain_p(Opts), nil));
                        false -> nil
                    end,
                    al_cons(true, case al_truthy(maps:get("json", Opts, nil)) of
    true -> al_put(Opts, "warn-json", Wjson);
    false -> Opts
end)
                end
            end
    end.

%% Top-level compile mode dispatcher with optional precomputed sys-stat tuple for --file.
% local
% !caps: (!io !fs !net !exec !try)
% -spec xac_do_compile_st(xac_opts(), string(), integer(), any()) -> integer().
xac_do_compile_st(Opts, SelfDir, T0, CachedFileSt) ->
    case al_truthy(xac_freestanding_target_p(Opts)) of
        true -> xac_dispatch_freestanding(Opts, SelfDir, T0);
        false ->
            FileP = maps:get("file", Opts, nil),
            ManP = maps:get("manifest", Opts, nil),
            FileSt = case (FileP =:= nil orelse FileP =:= []) of
                true -> nil;
                false ->
                    case CachedFileSt of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xac_try_stat(FileP)
                    end
            end,
            case (al_truthy(maps:get("sandbox", Opts, nil)) orelse al_truthy(maps:get("safe-jit", Opts, nil))) of
                true -> xac_err_opts(Opts, "cli", "--sandbox and --safe-jit require --jit-aln <path>", 1, T0);
                false -> case (not al_null(xac_debug_info_err(Opts))) of
                    true -> xac_err_opts(Opts, "cli", xac_debug_info_err(Opts), 1, T0);
                    false -> case (not al_null(xac_o0_conflict_err(Opts))) of
                        true -> xac_err_opts(Opts, "cli", xac_o0_conflict_err(Opts), 1, T0);
                        false -> case ((not al_null(maps:get("gc-max-heap", Opts, nil))) andalso al_truthy(xac_wasm_target_p(Opts))) of
                            true -> xac_err_opts(
                                Opts,
                                "cli",
                                "--gc-max-heap is not supported on wasm32 targets (use --wasm-max-pages <N>)",
                                1,
                                T0
                            );
                            false -> case ((not al_null(maps:get("gc-max-heap", Opts, nil))) andalso
                                (al_truthy(xac_obj_mode_p(Opts)) orelse (not al_truthy(xac_elf_exe_target_p(Opts))))) of
                                true -> xac_err_opts(
                                    Opts,
                                    "cli",
                                    "--gc-max-heap applies to native ELF executables (set ALIEN_MAX_HEAP=<bytes> at runtime for libraries)",
                                    1,
                                    T0
                                );
                                false -> case ((FileP =:= nil orelse FileP =:= []) andalso (ManP =:= nil orelse ManP =:= [])) of
                                    true -> xac_err_opts(
                                        Opts,
                                        "cli",
                                        "provide --file <path>, --aln-manifest <path>, --jit-aln <path>, --compile-daemon, or --assemble <dir>",
                                        1,
                                        T0
                                    );
                                    false -> case ((not (FileP =:= nil orelse FileP =:= [])) andalso (not al_truthy(xac_stat_regular_p(FileSt)))) of
                                        true -> xac_err_opts(Opts, "cli", ("input file not found: " ++ FileP), 1, T0);
                                        false -> case ((not (ManP =:= nil orelse ManP =:= [])) andalso (not al_truthy(xac_regular_file_p(ManP)))) of
                                            true -> xac_err_opts(Opts, "cli", ("manifest file not found: " ++ ManP), 1, T0);
                                            false -> case ((not (FileP =:= nil orelse FileP =:= [])) andalso
                                                al_truthy(xac_run_shadowed_p(FileP, maps:get("run", Opts, nil)))) of
                                                true -> xac_err_opts(
                                                    Opts,
                                                    "run",
                                                    ("--run " ++ maps:get("run", Opts, nil) ++ " would run xa-cli-main instead: the program exports xa-cli-main, which owns argv" ++ " and ignores --call (pass --run xa-cli-main to run the script entry, or use --jit-aln to call " ++ maps:get("run", Opts, nil) ++ ")"),
                                                    1,
                                                    T0
                                                );
                                                false -> DupErr = case (ManP =:= nil orelse ManP =:= []) of
                                                    true -> nil;
                                                    false -> xac_manifest_dup_err(ManP, al_null(maps:get("xao-cache", Opts, nil)))
                                                end,
                                                case is_list(DupErr) of
                                                    true -> xac_err_opts(Opts, "compile", DupErr, 1, T0);
                                                    false ->
                                                        LibErr = xac_validate_lib_dir(Opts),
                                                        case (not (LibErr =:= nil orelse LibErr =:= [])) of
                                                            true -> xac_err_opts(Opts, "cli", LibErr, 1, T0);
                                                            false ->
                                                                xac_let_ok_with(
                                                                    e(xac_err_opts(Opts, "compile", e, 1, T0)),
                                                                    (comp_pair(xac_resolve_compiler_st(Opts, SelfDir)))(),
                                                                    begin
                                                                        Compiler = al_car('comp-pair'),
                                                                        CompSt = al_cdr('comp-pair'),
                                                                        Binary = maps:get("bin", Opts, nil),
                                                                        ObjErr = xac_validate_obj_outputs(Opts, Compiler),
                                                                        BinErr = case (not (ObjErr =:= nil orelse ObjErr =:= [])) of
                                                                            true -> nil;
                                                                            false -> case al_truthy(xac_build_output_alias_with_st_p(Opts, Binary, Compiler, CompSt, FileSt)) of
                                                                                true -> "output aliases a compiler input";
                                                                                false -> xac_validate_out_path_ex(Opts, "--out-elf", Binary, Compiler, true)
                                                                            end
                                                                        end,
                                                                        case (not (ObjErr =:= nil orelse ObjErr =:= [])) of
                                                                            true -> xac_err_opts(Opts, "compile", ObjErr, 1, T0);
                                                                            false -> case (not (BinErr =:= nil orelse BinErr =:= [])) of
                                                                                true -> xac_err_opts(Opts, "compile", BinErr, 1, T0);
                                                                                false -> case al_truthy(FileP) of
                                                                                    true -> Wr = xac_run_static_warnings(Opts, FileP, T0),
                                                                                    case al_truthy(al_car(Wr)) of
                                                                                        true -> xac_do_compile_file_ex(al_cdr(Wr), FileP, Compiler, SelfDir, T0, true);
                                                                                        false -> al_cdr(Wr)
                                                                                    end;
                                                                                    false -> xac_do_compile_with(Opts, Compiler, SelfDir, T0)
                                                                                end
                                                                            end
                                                                        end
                                                                    end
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
                end
            end
    end.

%% Top-level compile mode dispatcher: validate inputs, duplicate definitions, --lib-dir, --run shadowing and output aliasing before building.
% !caps: (!io !fs !net !exec !try)
% -spec xac_do_compile(xac_opts(), string(), integer()) -> integer().
xac_do_compile(Opts, SelfDir, T0) ->
    xac_do_compile_st(Opts, SelfDir, T0, nil).

%% The limits are spliced unquoted into the daemon request: digits only, positive, no bignums.
% -spec xac_eval_limit_ok_p(any()) -> boolean().
xac_eval_limit_ok_p(S) ->
    case al_truthy(xac_pos_uint_str(S)) of true -> (al_len(S) =< 18); false -> nil end.

%% Resolve and authenticate the local endpoint, then require the daemon to run the selected compiler build before
%% sending the eval request: a daemon left over from a replaced compiler would otherwise evaluate with the stale build
%% (`--fast` builds cold in that case).
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_eval_rpc(xac_opts(), string(), string()) -> xac_result(string()).
xac_eval_rpc(Opts, Compiler, Req) ->
    xac_let_ok(
        (endpoint(xac_daemon_client_endpoint(Opts, Compiler)))(),
        begin
            Sock = al_car(endpoint),
            Idr = xac_ux_rpc(Sock, "(identity)", "7s", "7000"),
            case al_null(al_car(Idr)) of
                true -> Idr;
                false -> case al_truthy(xac_daemon_identity_matches_p(Idr, al_cdr(endpoint))) of
                    true -> xac_ux_rpc(Sock, Req, "7s", "7000");
                    false -> al_cons(nil, "the daemon runs a different compiler build (restart it: --daemon-stop, then --daemon-start)")
                end
            end
        end
    ).

%% Handle --eval-fast: validate limits/syntax, check daemon socket trust and compiler identity, and run a sandboxed
%% eval RPC over AF_UNIX.
% !caps: (!io !fs !net !exec !try)
% -spec xac_do_eval_fast(xac_opts(), string(), integer()) -> integer().
xac_do_eval_fast(Opts, SelfDir, T0) ->
    FnName = maps:get("run", Opts, nil),
    case (FnName =:= nil orelse FnName =:= []) of
        true -> xac_err_opts(Opts, "eval-fast", "--eval-fast requires --run <fn>", 1, T0);
        false ->
            CodeStr = maps:get("eval-fast", Opts, nil),
            ArgsStr = al_map_get_or(Opts, "args", "()"),
            CapsStr = al_map_get_or(Opts, "caps", "none"),
            MaxBytes = al_map_get_or(Opts, "max-bytes", "1048576"),
            MaxSteps = al_map_get_or(Opts, "max-steps", "1000000"),
            case (al_len(CodeStr) > 1048576) of
                true -> xac_err_opts(Opts, "eval-fast", "eval-fast expression exceeds 1048576 byte limit", 1, T0);
                false -> case (al_len(ArgsStr) > 1048576) of
                    true -> xac_err_opts(Opts, "eval-fast", "eval-fast --args exceeds 1048576 byte limit", 1, T0);
                    false -> case (not (al_truthy(xac_eval_limit_ok_p(MaxBytes)) andalso al_truthy(xac_eval_limit_ok_p(MaxSteps)))) of
                        true -> xac_err_opts(
                            Opts,
                            "eval-fast",
                            "--max-bytes and --max-steps must be positive decimal integers (at most 18 digits)",
                            1,
                            T0
                        );
                        false -> case (al_truthy(xac_has_bad_ctrl_p(CodeStr)) orelse
                            al_truthy(xac_has_bad_ctrl_p(FnName)) orelse
                            al_truthy(xac_has_bad_ctrl_p(ArgsStr)) orelse
                            al_truthy(xac_has_bad_ctrl_p(CapsStr))) of
                            true -> xac_err_opts(Opts, "eval-fast", "unsafe control character in eval-fast input", 1, T0);
                            false -> xac_let_ok_with(
                                e(xac_err_opts(Opts, "eval-fast", ("parse error: " ++ e), 1, T0)),
                                (a__pchk(xac_parse_lisp(CodeStr)))(),
                                begin
                                    NoTcPart = case al_truthy(maps:get("no-typecheck", Opts, nil)) of
                                        true -> " t";
                                        false -> case al_truthy(maps:get("strict-types", Opts, nil)) of
                                            true -> " strict";
                                            false -> ""
                                        end
                                    end,
                                    Req = bytes_concat(
                                        [
                                            "(eval ",
                                            xac_lisp_str(CodeStr),
                                            " ",
                                            xac_lisp_str(FnName),
                                            " ",
                                            xac_lisp_str(ArgsStr),
                                            " ",
                                            xac_lisp_str(CapsStr),
                                            " ",
                                            MaxBytes,
                                            " ",
                                            MaxSteps,
                                            NoTcPart,
                                            ")"
                                        ]
                                    ),
                                    xac_let_ok_with(
                                        e(
                                            xac_err_opts(
                                                Opts,
                                                "eval-fast",
                                                case (e =:= "daemon not running") of
                                                    true -> "eval-fast requires a running daemon (run --daemon-start first)";
                                                    false -> e
                                                end,
                                                1,
                                                T0
                                            )
                                        ),
                                        (compiler(xac_resolve_compiler(Opts, SelfDir)))(rep(xac_eval_rpc(Opts, compiler, Req))),
                                        case al_truthy(xac_starts_with_p(rep, "OK ")) of
                                            true -> ValS = al_sub(rep, 3, al_len(rep)),
                                            Ms = xac_format_ms((sys_time_ns() - T0)),
                                            case al_truthy(maps:get("json", Opts, nil)) of
                                                true ->
                                                    print(
                                                        bytes_concat(
                                                            [
                                                                "{\"ok\":true,\"stage\":\"eval-fast\",\"fn\":",
                                                                xac_json_str(FnName),
                                                                ",\"result\":",
                                                                xac_json_str(ValS),
                                                                ",\"ms\":",
                                                                Ms,
                                                                "}"
                                                            ]
                                                        )
                                                    );
                                                false -> print(ValS)
                                            end,
                                            0;
                                            false -> case al_truthy(xac_starts_with_p(rep, "ERR ")) of
                                                true -> Emsg = al_sub(rep, 4, al_len(rep)),
                                                case al_truthy(maps:get("json", Opts, nil)) of
                                                    true -> xac_emit_json_err_fn("eval-fast", Emsg, FnName, 1, T0);
                                                    false ->
                                                        xac_write_stderr(("xa_cli: error: " ++ Emsg ++ "\n")),
                                                        1
                                                end;
                                                false -> xac_err_opts(Opts, "eval-fast", ("unexpected daemon reply: " ++ rep), 1, T0)
                                            end
                                        end
                                    )
                                end
                            )
                        end
                    end
                end
            end
    end.

%% Locate a trusted Lean 4 executable in PATH or owner-verified ~/.local/~/.elan directories.
% !caps: (!fs-ro !exec !try)
% -spec xac_probe_lean_exe() -> any().
xac_probe_lean_exe() ->
    ShCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi",
    Ex = sys_exec(["/bin/sh", "-c", ShCmd], ""),
    Out = xac_trim(al_nth(1, Ex)),
    case ((al_len(Out) > 0) andalso al_truthy(xac_executable_p(Out))) of
        true -> Out;
        false -> nil
    end.

%% Tail-recursively count occurrences of a single byte value in text using bytes-find-byte.
% -spec xac_count_byte_loop(string(), integer(), integer(), integer()) -> integer().
xac_count_byte_loop(Text, B, Pos, Acc) ->
    Hit = bytes_find_byte(Text, Pos, B),
    case (Hit < 0) of
        true -> Acc;
        false -> xac_count_byte_loop(Text, B, al_wrap((Hit + 1)), al_wrap((Acc + 1)))
    end.

%% Tail-recursively count non-overlapping occurrences of a multi-byte substring.
% -spec xac_count_substr_loop(string(), string(), integer(), integer(), integer()) -> integer().
xac_count_substr_loop(Text, Needle, Pos, Nlen, Acc) ->
    Hit = string_find(Text, Needle, Pos),
    case (Hit < 0) of
        true -> Acc;
        false -> xac_count_substr_loop(Text, Needle, (Hit + Nlen), Nlen, (Acc + 1))
    end.

%% Count occurrences of needle in text, dispatching single-byte needles to the fast byte scanner.
% -spec xac_count_substr(any(), any()) -> integer().
xac_count_substr(Text, Needle) ->
    case ((Text =:= nil orelse Text =:= []) orelse
        (Needle =:= nil orelse Needle =:= []) orelse
        (al_len(Needle) =:= 0)) of
        true -> 0;
        false -> case (al_len(Needle) =:= 1) of
            true -> xac_count_byte_loop(Text, al_at(Needle, 0), 0, 0);
            false -> xac_count_substr_loop(Text, Needle, 0, al_len(Needle), 0)
        end
    end.

%% Count lines in a text buffer for verification summary metrics.
% -spec xac_count_lines(any()) -> integer().
xac_count_lines(Text) ->
    case ((Text =:= nil orelse Text =:= []) orelse (al_len(Text) =:= 0)) of
        true -> 0;
        false ->
            Nls = xac_count_substr(Text, "\n"),
            case (al_at(Text, -1) =:= 10) of
                true -> Nls;
                false -> (Nls + 1)
            end
    end.

%% Check whether a byte can start a Lean 4 identifier (ASCII letter or underscore).
% -spec xac_lean_ident_start_p(integer()) -> boolean().
xac_lean_ident_start_p(C) ->
    (((C >= 97) andalso (C =< 122)) orelse ((C >= 65) andalso (C =< 90)) orelse (C =:= 95)).

%% Check whether a byte can continue a Lean 4 identifier (alphanumeric, underscore, or prime).
% -spec xac_lean_ident_char_p(integer()) -> boolean().
xac_lean_ident_char_p(C) ->
    (((C >= 97) andalso (C =< 122)) orelse
        ((C >= 65) andalso (C =< 90)) orelse
        ((C >= 48) andalso (C =< 57)) orelse
        (C =:= 95) orelse
        (C =:= 39)).

%% Advance past a Lean 4 character literal (including escapes and UTF-8 code points) when scanning Lean source.
% -spec xac_lean_skip_char(string(), integer(), integer()) -> integer().
xac_lean_skip_char(S, I, N) ->
    case (I >= N) of
        true -> I;
        false ->
            C = al_at(S, I),
            case ((C =:= 39) orelse (C =:= 10) orelse (C =:= 13)) of
                true -> I;
                false -> case (C =:= 92) of
                    true -> case (al_wrap((I + 1)) >= N) of
                        true -> I;
                        false ->
                            E1 = al_at(S, al_wrap((I + 1))),
                            ClosePos = case (E1 =:= 120) of
                                true -> al_wrap((I + 4));
                                false -> case (E1 =:= 117) of
                                    true -> al_wrap((I + 6));
                                    false -> case (E1 =:= 85) of
                                        true -> al_wrap((I + 10));
                                        false -> al_wrap((I + 2))
                                    end
                                end
                            end,
                            case ((ClosePos < N) andalso (al_at(S, ClosePos) =:= 39)) of
                                true -> al_wrap((ClosePos + 1));
                                false -> I
                            end
                    end;
                    false -> W = case (C < 128) of
                        true -> 1;
                        false -> case ((C >= 192) andalso (C < 224)) of
                            true -> 2;
                            false -> case ((C >= 224) andalso (C < 240)) of
                                true -> 3;
                                false -> case (C >= 240) of
                                    true -> 4;
                                    false -> 1
                                end
                            end
                        end
                    end,
                    ClosePos_1 = al_wrap((I + W)),
                    case ((ClosePos_1 < N) andalso (al_at(S, ClosePos_1) =:= 39)) of
                        true -> al_wrap((ClosePos_1 + 1));
                        false -> I
                    end
                end
            end
    end.

%% Identify Lean 4 soundness-bypassing tokens (sorry, admit, sorryAx, axiom, opaque, unsafe, extern, partial, native_decide).
%% Extraction leaves unmodelled results to an explicit AValModel, so no `opaque` constant is ever legitimate output.
% -spec xac_lean_forbidden_tok_p(string()) -> boolean().
xac_lean_forbidden_tok_p(Tok) ->
    ((Tok =:= "sorry") orelse
        (Tok =:= "admit") orelse
        (Tok =:= "sorryAx") orelse
        (Tok =:= "axiom") orelse
        (Tok =:= "opaque") orelse
        (Tok =:= "unsafe") orelse
        (Tok =:= "implemented_by") orelse
        (Tok =:= "extern") orelse
        (Tok =:= "partial") orelse
        (Tok =:= "native_decide")).

%% Scan Lean 4 output lines for any case-insensitive 'warning:' diagnostic.
% -spec xac_has_lean_warning_loop(string(), integer(), integer()) -> boolean().
xac_has_lean_warning_loop(Text, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Nl = xac_find_nl(Text, I, N),
            Line = string:lowercase(al_sub(Text, I, Nl)),
            Nxt = case (Nl < N) of
                true -> al_wrap((Nl + 1));
                false -> N
            end,
            case al_truthy(xac_str_contains_p(Line, "warning:")) of
                true -> true;
                false -> xac_has_lean_warning_loop(Text, Nxt, N)
            end
    end.

%% Return true if Lean 4 kernel output contains any warning line.
% -spec xac_has_lean_warning_p(any()) -> boolean().
xac_has_lean_warning_p(Text) ->
    case (Text =:= nil orelse Text =:= []) of
        true -> nil;
        false -> xac_has_lean_warning_loop(Text, 0, al_len(Text))
    end.

%% Skip from '--' through the end of the current line in Lean 4 source.
% -spec xac_lean_skip_line_comment(string(), integer(), integer()) -> integer().
xac_lean_skip_line_comment(S, I, N) ->
    case (I >= N) of
        true -> N;
        false -> case (al_at(S, I) =:= 10) of
            true -> al_wrap((I + 1));
            false -> xac_lean_skip_line_comment(S, al_wrap((I + 1)), N)
        end
    end.

%% Skip nested Lean 4 '/- ... -/' block comments while tracking nesting depth.
% -spec xac_lean_skip_block_comment(string(), integer(), integer(), integer()) -> integer().
xac_lean_skip_block_comment(S, I, N, Depth) ->
    case ((I >= N) orelse (Depth =< 0)) of
        true -> I;
        false ->
            C = al_at(S, I),
            case ((C =:= 47) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 45)) of
                true -> xac_lean_skip_block_comment(S, al_wrap((I + 2)), N, al_wrap((Depth + 1)));
                false -> case ((C =:= 45) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 47)) of
                    true -> xac_lean_skip_block_comment(S, al_wrap((I + 2)), N, al_wrap((Depth - 1)));
                    false -> xac_lean_skip_block_comment(S, al_wrap((I + 1)), N, Depth)
                end
            end
    end.

%% Skip a double-quoted Lean 4 string literal, respecting backslash escapes.
% -spec xac_lean_skip_str(string(), integer(), integer()) -> integer().
xac_lean_skip_str(S, I, N) ->
    case (I >= N) of
        true -> N;
        false ->
            C = al_at(S, I),
            case (C =:= 34) of
                true -> al_wrap((I + 1));
                false -> case (C =:= 92) of
                    true -> xac_lean_skip_str(S, al_wrap((I + 2)), N);
                    false -> xac_lean_skip_str(S, al_wrap((I + 1)), N)
                end
            end
    end.

%% Scan inside an interpolated Lean 4 s!"..." string until closing quote or an embedded '{' expression.
% -spec xac_lean_skip_interp_str(string(), integer(), integer()) -> {boolean(), integer()}.
xac_lean_skip_interp_str(S, I, N) ->
    case (I >= N) of
        true -> al_cons(nil, N);
        false ->
            C = al_at(S, I),
            case (C =:= 34) of
                true -> al_cons(nil, al_wrap((I + 1)));
                false -> case (C =:= 92) of
                    true -> xac_lean_skip_interp_str(S, al_wrap((I + 2)), N);
                    false -> case (C =:= 123) of
                        true -> al_cons(true, al_wrap((I + 1)));
                        false -> xac_lean_skip_interp_str(S, al_wrap((I + 1)), N)
                    end
                end
            end
    end.

%% Count leading '#' delimiters of a Lean 4 raw string literal r#"..."#.
% -spec xac_lean_count_hashes(string(), integer(), integer(), integer()) -> {integer(), integer()}.
xac_lean_count_hashes(S, I, N, Cnt) ->
    case ((I < N) andalso (al_at(S, I) =:= 35)) of
        true -> xac_lean_count_hashes(S, al_wrap((I + 1)), N, al_wrap((Cnt + 1)));
        false -> al_cons(Cnt, I)
    end.

%% Check whether the exact closing count of '#' characters immediately follows a raw string quote.
% -spec xac_lean_match_hashes_p(string(), integer(), integer(), integer()) -> boolean().
xac_lean_match_hashes_p(S, I, N, Rem) ->
    case (Rem =< 0) of
        true -> true;
        false -> case (I >= N) of
            true -> nil;
            false -> case (al_at(S, I) =:= 35) of
                true -> xac_lean_match_hashes_p(S, al_wrap((I + 1)), N, al_wrap((Rem - 1)));
                false -> nil
            end
        end
    end.

%% Advance past a Lean 4 raw string literal matching its opening '#' count.
% -spec xac_lean_skip_raw_str(string(), integer(), integer(), integer()) -> integer().
xac_lean_skip_raw_str(S, I, N, Hashes) ->
    case (I >= N) of
        true -> N;
        false -> case ((al_at(S, I) =:= 34) andalso
            al_truthy(xac_lean_match_hashes_p(S, al_wrap((I + 1)), N, Hashes))) of
            true -> al_wrap((al_wrap((I + 1)) + Hashes));
            false -> xac_lean_skip_raw_str(S, al_wrap((I + 1)), N, Hashes)
        end
    end.

%% Scan to the end of a Lean 4 identifier token starting at index i.
% -spec xac_lean_scan_ident_end(string(), integer(), integer()) -> integer().
xac_lean_scan_ident_end(S, I, N) ->
    case ((I < N) andalso al_truthy(xac_lean_ident_char_p(al_at(S, I)))) of
        true -> xac_lean_scan_ident_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Source reader: the compiler's own pure try-parse-lisp (authoritative; same grammar every mode compiles with), adapted
%% to the (ok-flag . forms-or-message) convention used here.
%% the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
% -spec xac_lc_first(any()) -> any().
xac_lc_first(Msg) ->
    case (is_list(Msg) andalso (al_len(Msg) > 0)) of
        true -> (string:lowercase(al_sub(Msg, 0, 1)) ++ al_sub(Msg, 1, al_len(Msg)));
        false -> Msg
    end.

%% Parse Alien source via pure try-parse-lisp, normalizing errors to (nil . msg) without requiring !try.
% -spec xac_parse_lisp(string()) -> xac_result(any()).
xac_parse_lisp(Src) ->
    R = al_try_parse_lisp(Src),
    case (al_at(R, 0) =:= ok) of
        true -> al_cons(true, al_at(R, 1));
        false -> al_cons(nil, xac_lc_first(al_at(R, 1)))
    end.

%% Check whether a byte is Alien Lisp whitespace (space, tab, LF, CR).
% -spec xac_is_ws(integer()) -> boolean().
xac_is_ws(Cc) ->
    ((Cc =:= 32) orelse (Cc =:= 9) orelse (Cc =:= 10) orelse (Cc =:= 13)).

%% Skip whitespace and `;...\n` comments in raw Alien source bytes.
% local
% -spec xac_fs_skip_ws(string(), integer(), integer()) -> integer().
xac_fs_skip_ws(S, I, N) ->
    P = bytes_skip_ws(S, I),
    case ((P < N) andalso (al_at(S, P) =:= 59)) of
        true ->
            Nl = bytes_find_byte(S, al_wrap((P + 1)), 10),
            case (Nl < 0) of
                true -> N;
                false -> xac_fs_skip_ws(S, al_wrap((Nl + 1)), N)
            end;
        false -> P
    end.

%% Skip a `"..."` or `|...|` literal body starting after the opening quote `q`, returning index after closing `q` or -1.
% local
% -spec xac_fs_skip_lit(string(), integer(), integer(), integer()) -> integer().
xac_fs_skip_lit(S, I, N, Q) ->
    case (I >= N) of
        true -> -1;
        false ->
            C = al_at(S, I),
            case (C =:= 92) of
                true -> case (al_wrap((I + 1)) < N) of
                    true -> xac_fs_skip_lit(S, al_wrap((I + 2)), N, Q);
                    false -> -1
                end;
                false -> case (C =:= Q) of
                    true -> al_wrap((I + 1));
                    false -> xac_fs_skip_lit(S, al_wrap((I + 1)), N, Q)
                end
            end
    end.

%% Skip balanced `(...)` bytes starting at `i` with open `depth`, returning index after matching `)` or -1 on syntax/dot edge cases.
% local
% -spec xac_fs_skip_balanced(string(), integer(), integer(), integer()) -> integer().
xac_fs_skip_balanced(S, I, N, Depth) ->
    case (I >= N) of
        true -> -1;
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 9) orelse (C =:= 10) orelse (C =:= 13)) of
                true -> xac_fs_skip_balanced(S, bytes_skip_ws(S, I), N, Depth);
                false -> case (C =:= 59) of
                    true -> Nl = bytes_find_byte(S, al_wrap((I + 1)), 10),
                    case (Nl < 0) of
                        true -> -1;
                        false -> xac_fs_skip_balanced(S, al_wrap((Nl + 1)), N, Depth)
                    end;
                    false -> case (C =:= 34) of
                        true -> E = xac_fs_skip_lit(S, al_wrap((I + 1)), N, 34),
                        case (E < 0) of
                            true -> -1;
                            false -> xac_fs_skip_balanced(S, E, N, Depth)
                        end;
                        false -> case (C =:= 124) of
                            true -> E_1 = xac_fs_skip_lit(S, al_wrap((I + 1)), N, 124),
                            case (E_1 < 0) of
                                true -> -1;
                                false -> xac_fs_skip_balanced(S, E_1, N, Depth)
                            end;
                            false -> case (C =:= 40) of
                                true -> xac_fs_skip_balanced(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)));
                                false -> case (C =:= 41) of
                                    true -> case (Depth =< 1) of
                                        true -> al_wrap((I + 1));
                                        false -> xac_fs_skip_balanced(S, al_wrap((I + 1)), N, al_wrap((Depth - 1)))
                                    end;
                                    false -> case ((C =:= 39) orelse (C =:= 96) orelse (C =:= 44)) of
                                        true -> J = case ((C =:= 44) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 64)) of
                                            true -> al_wrap((I + 2));
                                            false -> al_wrap((I + 1))
                                        end,
                                        Q = xac_fs_skip_ws(S, J, N),
                                        case ((Q >= N) orelse (al_at(S, Q) =:= 41)) of
                                            true -> -1;
                                            false -> xac_fs_skip_balanced(S, J, N, Depth)
                                        end;
                                        false -> case (C =:= 35) of
                                            true -> case ((al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 40)) of
                                                true -> xac_fs_skip_balanced(S, al_wrap((I + 2)), N, al_wrap((Depth + 1)));
                                                false ->
                                                    E_2 = bytes_scan_atom(S, I),
                                                    case (E_2 =< I) of
                                                        true -> -1;
                                                        false -> xac_fs_skip_balanced(S, E_2, N, Depth)
                                                    end
                                            end;
                                            false -> E_3 = bytes_scan_atom(S, I),
                                            case ((al_wrap((E_3 - I)) =:= 1) andalso (C =:= 46)) of
                                                true -> -1;
                                                false -> xac_fs_skip_balanced(S, E_3, N, Depth)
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

%% Skip one S-expression datum starting at non-whitespace `i`, returning index after datum or -1 on malformed input.
% local
% -spec xac_fs_skip_datum(string(), integer(), integer()) -> integer().
xac_fs_skip_datum(S, I, N) ->
    P = xac_fs_skip_ws(S, I, N),
    case (P >= N) of
        true -> -1;
        false ->
            C = al_at(S, P),
            case (C =:= 41) of
                true -> -1;
                false -> case (C =:= 40) of
                    true -> xac_fs_skip_balanced(S, al_wrap((P + 1)), N, 1);
                    false -> case (C =:= 34) of
                        true -> xac_fs_skip_lit(S, al_wrap((P + 1)), N, 34);
                        false -> case (C =:= 124) of
                            true -> xac_fs_skip_lit(S, al_wrap((P + 1)), N, 124);
                            false -> case ((C =:= 39) orelse (C =:= 96)) of
                                true -> xac_fs_skip_datum(S, al_wrap((P + 1)), N);
                                false -> case (C =:= 44) of
                                    true -> Nx = case ((al_wrap((P + 1)) < N) andalso (al_at(S, al_wrap((P + 1))) =:= 64)) of
                                        true -> al_wrap((P + 2));
                                        false -> al_wrap((P + 1))
                                    end,
                                    xac_fs_skip_datum(S, Nx, N);
                                    false -> case ((C =:= 35) andalso (al_wrap((P + 1)) < N) andalso (al_at(S, al_wrap((P + 1))) =:= 40)) of
                                        true -> xac_fs_skip_balanced(S, al_wrap((P + 2)), N, 1);
                                        false -> E = bytes_scan_atom(S, P),
                                        case ((E =< P) orelse ((al_wrap((E - P)) =:= 1) andalso (C =:= 46))) of
                                            true -> -1;
                                            false -> E
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Parse a single isolated `(import ...)` slice with `xac-parse-lisp` and validate it via `xac-check-import-form`.
% local
% -spec xac_fs_parse_import(string(), any(), xac_strset(), xac_strlist()) -> list().
xac_fs_parse_import(Slice, CurMod, Seen, ImpsRev) ->
    Pr = xac_parse_lisp(Slice),
    case (not (al_truthy(al_car(Pr)) andalso al_pairp(al_cdr(Pr)) andalso al_null(al_cdr(al_cdr(Pr))))) of
        true -> al_vec([fallback, nil, nil]);
        false ->
            Ir = xac_check_import_form(al_car(al_cdr(Pr)), CurMod, Seen, ImpsRev),
            case al_truthy(al_car(Ir)) of
                true -> al_vec([ok, al_car(al_cdr(Ir)), al_cdr(al_cdr(Ir))]);
                false -> al_vec([err, al_cdr(Ir), nil])
            end
    end.

%% Scan immediate children of `(module <name> ...)` for `(import ...)` forms without constructing a full AST.
% local
% -spec xac_fs_mod_body(string(), integer(), integer(), string(), xac_strset(), xac_strlist()) -> list().
xac_fs_mod_body(S, I, N, CurMod, Seen, ImpsRev) ->
    P = xac_fs_skip_ws(S, I, N),
    case (P >= N) of
        true -> al_vec([fallback, 0, nil, nil]);
        false ->
            C = al_at(S, P),
            case (C =:= 41) of
                true -> al_vec([ok, al_wrap((P + 1)), Seen, ImpsRev]);
                false -> case (C =:= 40) of
                    true -> Hp = xac_fs_skip_ws(S, al_wrap((P + 1)), N),
                    case (Hp >= N) of
                        true -> al_vec([fallback, 0, nil, nil]);
                        false ->
                            Hc = al_at(S, Hp),
                            case (Hc =:= 124) of
                                true -> al_vec([fallback, 0, nil, nil]);
                                false -> case ((Hc =:= 41) orelse
                                    (Hc =:= 40) orelse
                                    (Hc =:= 34) orelse
                                    (Hc =:= 39) orelse
                                    (Hc =:= 96) orelse
                                    (Hc =:= 44) orelse
                                    (Hc =:= 35)) of
                                    true -> End = xac_fs_skip_balanced(S, al_wrap((P + 1)), N, 1),
                                    case (End < 0) of
                                        true -> al_vec([fallback, 0, nil, nil]);
                                        false -> xac_fs_mod_body(S, End, N, CurMod, Seen, ImpsRev)
                                    end;
                                    false -> He = bytes_scan_atom(S, Hp),
                                    Hlen = al_wrap((He - Hp)),
                                    Hd = case (Hlen =:= 6) of
                                        true -> string:lowercase(al_sub(S, Hp, He));
                                        false -> ""
                                    end,
                                    case (Hd =:= "module") of
                                        true -> al_vec([fallback, 0, nil, nil]);
                                        false -> case (Hd =:= "import") of
                                            true -> End_1 = xac_fs_skip_balanced(S, He, N, 1),
                                            case (End_1 < 0) of
                                                true -> al_vec([fallback, 0, nil, nil]);
                                                false ->
                                                    Ir = xac_fs_parse_import(al_sub(S, P, End_1), CurMod, Seen, ImpsRev),
                                                    case (al_at(Ir, 0) =:= ok) of
                                                        true -> xac_fs_mod_body(S, End_1, N, CurMod, al_at(Ir, 1), al_at(Ir, 2));
                                                        false -> case (al_at(Ir, 0) =:= err) of
                                                            true -> al_vec([err, 0, al_at(Ir, 1), nil]);
                                                            false -> al_vec([fallback, 0, nil, nil])
                                                        end
                                                    end
                                            end;
                                            false -> End_2 = xac_fs_skip_balanced(S, He, N, 1),
                                            case (End_2 < 0) of
                                                true -> al_vec([fallback, 0, nil, nil]);
                                                false -> xac_fs_mod_body(S, End_2, N, CurMod, Seen, ImpsRev)
                                            end
                                        end
                                    end
                                end
                            end
                    end;
                    false -> End_3 = xac_fs_skip_datum(S, P, N),
                    case (End_3 < 0) of
                        true -> al_vec([fallback, 0, nil, nil]);
                        false -> xac_fs_mod_body(S, End_3, N, CurMod, Seen, ImpsRev)
                    end
                end
            end
    end.

%% Scan top-level forms in raw source bytes, extracting inline module names, imports, and single-module flag without full AST allocation.
% local
% -spec xac_fs_top(string(), integer(), integer(), xac_strset(), xac_strset(), xac_strlist(), integer(), boolean()) -> list().
xac_fs_top(S, I, N, Inlines, Seen, ImpsRev, TopCnt, FirstMod) ->
    P = xac_fs_skip_ws(S, I, N),
    case (P >= N) of
        true ->
            al_vec([
                ok,
                Inlines,
                lists:reverse(ImpsRev),
                case (TopCnt =:= 1) of true -> FirstMod; false -> nil end
            ]);
        false ->
            C = al_at(S, P),
            case (C =:= 41) of
                true -> al_vec([fallback, nil, nil, nil]);
                false -> case (C =:= 40) of
                    true -> Hp = xac_fs_skip_ws(S, al_wrap((P + 1)), N),
                    case (Hp >= N) of
                        true -> al_vec([fallback, nil, nil, nil]);
                        false ->
                            Hc = al_at(S, Hp),
                            case (Hc =:= 124) of
                                true -> al_vec([fallback, nil, nil, nil]);
                                false -> case ((Hc =:= 41) orelse
                                    (Hc =:= 40) orelse
                                    (Hc =:= 34) orelse
                                    (Hc =:= 39) orelse
                                    (Hc =:= 96) orelse
                                    (Hc =:= 44) orelse
                                    (Hc =:= 35)) of
                                    true -> End = xac_fs_skip_balanced(S, al_wrap((P + 1)), N, 1),
                                    case (End < 0) of
                                        true -> al_vec([fallback, nil, nil, nil]);
                                        false -> xac_fs_top(S, End, N, Inlines, Seen, ImpsRev, al_wrap((TopCnt + 1)), FirstMod)
                                    end;
                                    false -> He = bytes_scan_atom(S, Hp),
                                    Hlen = al_wrap((He - Hp)),
                                    Hd = case (Hlen =:= 6) of
                                        true -> string:lowercase(al_sub(S, Hp, He));
                                        false -> ""
                                    end,
                                    case (Hd =:= "import") of
                                        true -> End_1 = xac_fs_skip_balanced(S, He, N, 1),
                                        case (End_1 < 0) of
                                            true -> al_vec([fallback, nil, nil, nil]);
                                            false ->
                                                Ir = xac_fs_parse_import(al_sub(S, P, End_1), nil, Seen, ImpsRev),
                                                case (al_at(Ir, 0) =:= ok) of
                                                    true -> xac_fs_top(S, End_1, N, Inlines, al_at(Ir, 1), al_at(Ir, 2), al_wrap((TopCnt + 1)), FirstMod);
                                                    false -> case (al_at(Ir, 0) =:= err) of
                                                        true -> al_vec([err, al_at(Ir, 1), nil, nil]);
                                                        false -> al_vec([fallback, nil, nil, nil])
                                                    end
                                                end
                                        end;
                                        false -> case (Hd =:= "module") of
                                            true -> Np = xac_fs_skip_ws(S, He, N),
                                            Nc = case (Np < N) of
                                                true -> al_at(S, Np);
                                                false -> 0
                                            end,
                                            case ((Np >= N) orelse
                                                al_truthy(xac_is_delim(Nc)) orelse
                                                (Nc =:= 34) orelse
                                                (Nc =:= 124) orelse
                                                (Nc =:= 39) orelse
                                                (Nc =:= 96) orelse
                                                (Nc =:= 44)) of
                                                true -> al_vec([fallback, nil, nil, nil]);
                                                false ->
                                                    Ne = bytes_scan_atom(S, Np),
                                                    Npr = xac_parse_lisp(al_sub(S, Np, Ne)),
                                                    Msym = case (al_truthy(al_car(Npr)) andalso
                                                        al_pairp(al_cdr(Npr)) andalso
                                                        al_null(al_cdr(al_cdr(Npr))) andalso
                                                        is_atom(al_car(al_cdr(Npr))) andalso
                                                        (not al_null(al_car(al_cdr(Npr))))) of
                                                        true -> al_car(al_cdr(Npr));
                                                        false -> nil
                                                    end,
                                                    case (Msym =:= nil orelse Msym =:= []) of
                                                        true -> al_vec([fallback, nil, nil, nil]);
                                                        false ->
                                                            Mnm = al_str(Msym),
                                                            Mb = xac_fs_mod_body(S, Ne, N, Mnm, Seen, ImpsRev),
                                                            case (al_at(Mb, 0) =:= ok) of
                                                                true -> xac_fs_top(
                                                                    S,
                                                                    al_at(Mb, 1),
                                                                    N,
                                                                    al_put(Inlines, Mnm, true),
                                                                    al_at(Mb, 2),
                                                                    al_at(Mb, 3),
                                                                    al_wrap((TopCnt + 1)),
                                                                    case FirstMod of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (TopCnt =:= 0) end
                                                                );
                                                                false -> case (al_at(Mb, 0) =:= err) of
                                                                    true -> al_vec([err, al_at(Mb, 2), nil, nil]);
                                                                    false -> al_vec([fallback, nil, nil, nil])
                                                                end
                                                            end
                                                    end
                                            end;
                                            false -> End_2 = xac_fs_skip_balanced(S, He, N, 1),
                                            case (End_2 < 0) of
                                                true -> al_vec([fallback, nil, nil, nil]);
                                                false -> xac_fs_top(S, End_2, N, Inlines, Seen, ImpsRev, al_wrap((TopCnt + 1)), FirstMod)
                                            end
                                        end
                                    end
                                end
                            end
                    end;
                    false -> End_3 = xac_fs_skip_datum(S, P, N),
                    case (End_3 < 0) of
                        true -> al_vec([fallback, nil, nil, nil]);
                        false -> xac_fs_top(S, End_3, N, Inlines, Seen, ImpsRev, al_wrap((TopCnt + 1)), FirstMod)
                    end
                end
            end
    end.

%% Zero-AST fast import/module header scanner returning `#('ok inlines imps single-p)`, `#('err msg ...)`, or `#('fallback ...)`.
% -spec xac_fast_scan_imports(string()) -> list().
xac_fast_scan_imports(Txt) ->
    N = al_len(Txt),
    Start = xac_skip_shebang(Txt, N),
    xac_fs_top(Txt, Start, N, #{}, #{}, nil, 0, nil).

%% Check whether a byte terminates an Alien Lisp symbol token (whitespace, parens, comment, quote, comma, backquote).
% -spec xac_is_delim(integer()) -> boolean().
xac_is_delim(Cc) ->
    case xac_is_ws(Cc) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Cc =:= 40) orelse
                (Cc =:= 41) orelse
                (Cc =:= 59) orelse
                (Cc =:= 34) orelse
                (Cc =:= 39) orelse
                (Cc =:= 44) orelse
                (Cc =:= 96))
    end.

%% Skip an Alien ';' line comment up to the next LF byte or end of buffer.
% -spec xac_skip_comment(string(), integer(), integer()) -> integer().
xac_skip_comment(S, Idx, N) ->
    Nl = bytes_find_byte(S, Idx, 10),
    case (Nl < 0) of
        true -> N;
        false -> Nl
    end.

%% Skip an Alien double-quoted string literal, honoring backslash escapes.
% -spec xac_skip_str_bytes(string(), integer(), integer()) -> integer().
xac_skip_str_bytes(S, Idx, N) ->
    case (Idx >= N) of
        true -> N;
        false ->
            Cc = al_at(S, Idx),
            case (Cc =:= 34) of
                true -> al_wrap((Idx + 1));
                false -> case ((Cc =:= 92) andalso (al_wrap((Idx + 1)) < N)) of
                    true -> xac_skip_str_bytes(S, al_wrap((Idx + 2)), N);
                    false -> xac_skip_str_bytes(S, al_wrap((Idx + 1)), N)
                end
            end
    end.

%% Forward the opt-in wasm32 flags onto a reversed compiler argv; the preset goes first so an explicit
%% --wasm-min-pages after it still overrides its page floor.
% -spec xac_push_wasm_flags(xac_opts(), xac_strlist()) -> xac_strlist().
xac_push_wasm_flags(Opts, Rev) ->
    R0 = xac_push_opt_flag(Rev, "--wasm-embedded", maps:get("wasm-embedded", Opts, nil)),
    R1 = xac_push_opt_flag(R0, "--wasm-no-eh", maps:get("wasm-no-eh", Opts, nil)),
    R2 = xac_push_opt_flag(R1, "--wasm-no-simd", maps:get("wasm-no-simd", Opts, nil)),
    R3 = xac_push_opt_flag(R2, "--wasm-no-tail-call", maps:get("wasm-no-tail-call", Opts, nil)),
    R4 = xac_push_opt_flag(R3, "--wasm-compact", maps:get("wasm-compact", Opts, nil)),
    R5 = xac_push_opt_flag(R4, "--wasm-strip", maps:get("wasm-strip", Opts, nil)),
    R6 = xac_push_opt_flag(R5, "--wasm-import-memory", maps:get("wasm-import-memory", Opts, nil)),
    R7 = xac_push_opt_kv(R6, "--wasm-min-pages", maps:get("wasm-min-pages", Opts, nil)),
    R8 = xac_push_opt_kv(R7, "--wasm-max-pages", maps:get("wasm-max-pages", Opts, nil)),
    xac_push_opt_kv(R8, "--wasm-stack-size", maps:get("wasm-stack-size", Opts, nil)).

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

