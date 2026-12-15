% [Alien pure view (erlang) | 2 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xa_cli_main/0]).

%% Exported standalone alien-run entrypoint: parse options, resolve toolchain, and dispatch run or self-test.
% !caps: (!io !fs !exec !try)
% -spec xa_cli_main() -> integer().
xa_cli_main() ->
    Argv = sys_argv(),
    Argv0 = al_list_head_or(Argv, ""),
    Args = case (Argv =:= nil orelse Argv =:= []) of
        true -> nil;
        false -> al_cdr(Argv)
    end,
    case (Args =:= nil orelse Args =:= []) of
        true -> xar_err("no script given (use --help for usage)", 2);
        false ->
            xar_let_ok_with(
                e(xar_err(e, 2)),
                (opts(xar_parse_args_loop(Args, xar_default_opts())))(),
                case al_truthy(al_map_get_or(opts, "help", nil)) of
                    true -> xar_print_help();
                    false -> case al_truthy(al_map_get_or(opts, "self-test", nil)) of
                        true -> case al_truthy(xar_self_test_conflict_p(opts)) of
                            true -> xar_err("--self-test cannot be combined with a script or execution options", 2);
                            false ->
                                SelfExe = xar_real_self_exe(Argv0),
                                SelfDir = case al_truthy(xar_abs_path_p(SelfExe)) of
                                    true -> xar_dirname(SelfExe);
                                    false -> ""
                                end,
                                Mnts = xar_load_mountinfo(),
                                xar_run_self_test(opts, SelfExe, SelfDir, Mnts)
                        end;
                        false -> case (al_truthy(al_map_get_or(opts, "strict-types", nil)) andalso
                            al_truthy(al_map_get_or(opts, "no-typecheck", nil))) of
                            true -> xar_err("--strict-types cannot be combined with --no-typecheck", 2);
                            false -> case (al_truthy(al_map_get_or(opts, "build-only", nil)) andalso
                                al_truthy(al_map_get_or(opts, "no-cache", nil))) of
                                true -> xar_err("--build-only cannot be combined with --no-cache", 2);
                                false -> case al_null(al_map_get_or(opts, "script", nil)) of
                                    true -> xar_err("missing <script.aln> (use --help for usage)", 2);
                                    false -> ScriptPath = al_map_get_or(opts, "script", ""),
                                    case ((al_len(ScriptPath) =:= 0) orelse al_truthy(xar_has_bad_ctrl_p(ScriptPath))) of
                                        true -> xar_err("invalid script path", 1);
                                        false -> case (not al_truthy(xar_regular_file_p(ScriptPath))) of
                                            true -> xar_err(("script file not found or not a regular file: " ++ ScriptPath), 1);
                                            false -> SelfDir_1 = xar_real_self_dir(Argv0),
                                            ProcEnv = xar_load_proc_env(),
                                            ProcSt = xar_load_proc_status(),
                                            Mnts_1 = xar_load_mountinfo(),
                                            xar_let_ok_with(
                                                e(xar_err(e, 1)),
                                                (cli(
                                                    xar_resolve_tool(
                                                        al_map_get_or(opts, "cli", nil),
                                                        SelfDir_1,
                                                        ["alien"],
                                                        "alien CLI",
                                                        "--cli",
                                                        Mnts_1
                                                    )
                                                ))(compiler(
                                                    xar_resolve_tool(
                                                        al_map_get_or(opts, "compiler", nil),
                                                        SelfDir_1,
                                                        ["alien-compiler", "xa_stage2"],
                                                        "compiler",
                                                        "--compiler",
                                                        Mnts_1
                                                    )
                                                )),
                                                begin
                                                    RepoRoot = xar_detect_repo_root(SelfDir_1, cli),
                                                    xar_let_ok_with(
                                                        e(xar_err(e, 1)),
                                                        (lib_dir(xar_resolve_lib_dir(al_map_get_or(opts, "lib-dir", nil), RepoRoot)))(),
                                                        begin
                                                            EnvNoCache = (xar_getenv(ProcEnv, "ALIEN_SCRIPT_NO_CACHE") =:= "1"),
                                                            NoCache = case al_map_get_or(opts, "no-cache", nil) of
                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                _ ->
                                                                    case al_truthy(EnvNoCache) of
                                                                        true ->
                                                                            (not al_truthy(al_map_get_or(opts, "build-only", nil)));
                                                                        false -> nil
                                                                    end
                                                            end,
                                                            case al_truthy(NoCache) of
                                                                true -> xar_run_no_cache(opts, cli, compiler, 'lib-dir');
                                                                false -> xar_run_cached(opts, cli, compiler, 'lib-dir', RepoRoot, ProcEnv, ProcSt, Mnts_1)
                                                            end
                                                        end
                                                    )
                                                end
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            )
    end.

%% Return true when `--self-test` is combined with a script path or script-execution flags (only `--cli`, `--compiler`, and `--gc-size`/`--gc-thresh` are allowed).
% local
% -spec xar_self_test_conflict_p(xar_opts()) -> boolean().
xar_self_test_conflict_p(Opts) ->
    case (not al_null(al_map_get_or(Opts, "script", nil))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_map_get_or(Opts, "build-only", nil) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_map_get_or(Opts, "no-cache", nil) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case al_map_get_or(Opts, "no-typecheck", nil) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case al_map_get_or(Opts, "strict-types", nil) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case al_map_get_or(Opts, "o2", nil) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case al_map_get_or(Opts, "check-contracts", nil) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case al_map_get_or(Opts, "fast", nil) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case al_map_get_or(Opts, "shake", nil) of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            ((not al_null(al_map_get_or(Opts, "caps", nil))) orelse
                                                                                (not al_null(al_map_get_or(Opts, "lib-dir", nil))) orelse
                                                                                (not al_null(al_map_get_or(Opts, "cache-dir", nil))))
                                                                    end
                                                            end
                                                    end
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

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

