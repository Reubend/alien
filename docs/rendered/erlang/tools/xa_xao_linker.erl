% [Alien pure view (erlang) | 5 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xal_usage_line/0, xal_help_arg_p/1, xa_cli_main/0]).

%% Return the single-line CLI usage string for alien-link.
% -spec xal_usage_line() -> string().
xal_usage_line() ->
    "Usage: alien-link --manifest <file> --out-elf|--out <path> --compiler <path> [--cache-dir <dir>] [--target x86_64-linux|aarch64-linux|aarch64-apple-darwin|aarch64-apple-ios|aarch64-apple-ios-sim|x86_64-pc-windows-msvc] [--workers 0..64] [--bss-size N] [--strict-types|--no-typecheck] [-O2] [--acr|--acr-coop] [--verify-ir] [-g|--debug-info] [--debug-prefix-map OLD=NEW] [--fp-contract=fast|off] [--a64-lse|--no-a64-lse] [--a64-dotprod|--no-a64-dotprod] [--json] | --self-test | --help".

%% Check whether the leading CLI argument requests help (--help or -h).
% -spec xal_help_arg_p(xal_strlist()) -> boolean().
xal_help_arg_p(CliArgs) ->
    Arg0 = al_list_head_or(CliArgs, ""),
    ((Arg0 =:= "--help") orelse (Arg0 =:= "-h")).

%% Print full CLI help text covering usage and `-g` / `--debug-prefix-map` target parity.
% local
% !caps: !io
xal_print_help() ->
    print(xal_usage_line()),
    print("Debug info (-g/--debug-info, --debug-prefix-map OLD=NEW): supported on x86_64-linux, aarch64-linux (ELF64 with synced PT_LOAD/.bss sh_size, including --acr/--acr-coop), aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim (BSD .a + link plan, or macOS clang + dsymutil <out>.dSYM), and x86_64-pc-windows-msvc (COFF .lib + .win64-link.json); Apple Silicon and Win64 reject --acr/--acr-coop.").

%% Reject build-only flags combined with `--self-test` (only `--compiler` is accepted with `--self-test`).
% local
% -spec xal_selftest_extra_flag_err(list()) -> string().
xal_selftest_extra_flag_err(Opts) ->
    case al_truthy(al_at(Opts, 10)) of
        true -> "--verify-ir cannot be combined with --self-test";
        false -> case (not (al_at(Opts, 0) =:= "")) of
            true -> "--manifest cannot be combined with --self-test";
            false -> case (not (al_at(Opts, 1) =:= "")) of
                true -> "--out-elf/--out cannot be combined with --self-test";
                false -> case (not (al_at(Opts, 3) =:= "")) of
                    true -> "--cache-dir cannot be combined with --self-test";
                    false -> case (not (al_at(Opts, 4) =:= 0)) of
                        true -> "--workers cannot be combined with --self-test";
                        false -> case (not (al_at(Opts, 5) =:= 180224)) of
                            true -> "--bss-size cannot be combined with --self-test";
                            false -> case al_truthy(al_at(Opts, 6)) of
                                true -> "--json cannot be combined with --self-test";
                                false -> case (not (al_at(Opts, 8) =:= "x86_64-linux")) of
                                    true -> "--target cannot be combined with --self-test";
                                    false -> case (not (al_at(Opts, 9) =:= "")) of
                                        true -> "typecheck/debug flags cannot be combined with --self-test";
                                        false -> case (not (al_vec_get_or(Opts, 11, "") =:= "")) of
                                            true -> "--fp-contract cannot be combined with --self-test";
                                            false -> case al_truthy(al_vec_get_or(Opts, 12, nil)) of
                                                true -> "-O2 cannot be combined with --self-test";
                                                false -> case (not (al_vec_get_or(Opts, 13, "") =:= "")) of
                                                    true -> "--acr/--acr-coop cannot be combined with --self-test";
                                                    false -> case (not (al_vec_get_or(Opts, 14, "") =:= "")) of
                                                        true -> "--a64-lse/--no-a64-lse cannot be combined with --self-test";
                                                        false -> case (not (al_vec_get_or(Opts, 15, "") =:= "")) of
                                                            true -> "--a64-dotprod/--no-a64-dotprod cannot be combined with --self-test";
                                                            false -> ""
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

%% Exported standalone alien-link entrypoint: parse CLI args, run --self-test or incremental manifest build, and print stats.
% !caps: (!io !fs !exec !actors !try)
% -spec xa_cli_main() -> integer().
xa_cli_main() ->
    Argv = sys_argv(),
    CliArgs = case (Argv =:= nil orelse Argv =:= []) of
        true -> nil;
        false -> al_cdr(Argv)
    end,
    case al_truthy(xal_help_arg_p(CliArgs)) of
        true ->
            xal_print_help(),
            0;
        false ->
            {values, Opts, Perr} = xal_parse_cli(CliArgs, xal_default_cli_opts()),
            case al_truthy(Perr) of
                true -> print(("ERROR: " ++ Perr)),
                1;
                false -> case (Opts =:= help) of
                    true -> xal_print_help(),
                    0;
                    false -> case (al_truthy(al_at(Opts, 7)) andalso (not (xal_selftest_extra_flag_err(Opts) =:= ""))) of
                        true -> print(("ERROR: " ++ xal_selftest_extra_flag_err(Opts))),
                        1;
                        false -> case al_truthy(al_at(Opts, 7)) of
                            true -> {values, Stats, Serr} = xal_run_self_test_all(al_at(Opts, 2)),
                            case al_truthy(Serr) of
                                true ->
                                    print(("FAIL: " ++ Serr)),
                                    1;
                                false ->
                                    print(
                                        bytes_concat(
                                            [
                                                "[PASS] xa_xao_linker self-test: linked ELF64 (",
                                                al_str(al_at(Stats, 1)),
                                                " B, code=",
                                                al_str(al_at(Stats, 2)),
                                                " B, data=",
                                                al_str(al_at(Stats, 3)),
                                                " B, rel32=",
                                                al_str(al_at(Stats, 7)),
                                                ", rel64=",
                                                al_str(al_at(Stats, 8)),
                                                ", exports=",
                                                al_str(al_at(Stats, 6)),
                                                ") executed with exit code 42!"
                                            ]
                                        )
                                    ),
                                    0
                            end;
                            false -> Man = al_at(Opts, 0),
                            OutElf = al_at(Opts, 1),
                            Comp = al_at(Opts, 2),
                            Cdir0 = al_at(Opts, 3),
                            Workers = al_at(Opts, 4),
                            BssSz = al_at(Opts, 5),
                            AsJson = al_at(Opts, 6),
                            A64Lse = al_vec_get_or(Opts, 14, ""),
                            A64Dp = al_vec_get_or(Opts, 15, ""),
                            Mode = xal_compiler_build_mode_dp(
                                xal_compiler_build_mode_ex(
                                    al_at(Opts, 9),
                                    al_at(Opts, 10),
                                    al_vec_get_or(Opts, 11, ""),
                                    al_vec_get_or(Opts, 12, nil),
                                    al_vec_get_or(Opts, 13, ""),
                                    A64Lse
                                ),
                                A64Dp
                            ),
                            Target = al_at(Opts, 8),
                            case ((not (A64Lse =:= "")) andalso
                                (not ((Target =:= "aarch64-linux") orelse
                                    (Target =:= "aarch64-apple-darwin") orelse
                                    (Target =:= "aarch64-apple-ios") orelse
                                    (Target =:= "aarch64-apple-ios-sim")))) of
                                true -> print(
                                    ("ERROR: " ++ case (A64Lse =:= "off") of
                                        true -> "--no-a64-lse";
                                        false -> "--a64-lse"
                                    end ++ " is only supported on AArch64 targets (aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)")
                                ),
                                1;
                                false -> case ((not (A64Dp =:= "")) andalso
                                    (not ((Target =:= "aarch64-linux") orelse
                                        (Target =:= "aarch64-apple-darwin") orelse
                                        (Target =:= "aarch64-apple-ios") orelse
                                        (Target =:= "aarch64-apple-ios-sim")))) of
                                    true -> print(
                                        ("ERROR: " ++ case (A64Dp =:= "off") of
                                            true -> "--no-a64-dotprod";
                                            false -> "--a64-dotprod"
                                        end ++ " is only supported on AArch64 targets (aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)")
                                    ),
                                    1;
                                    false -> case ((Target =:= "aarch64-apple-darwin") andalso (not (al_vec_get_or(Opts, 13, "") =:= ""))) of
                                        true -> print("ERROR: --acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link"),
                                        1;
                                        false -> case ((Man =:= "") orelse (OutElf =:= "") orelse (Comp =:= "")) of
                                            true -> print("ERROR: --manifest, --out-elf/--out, and --compiler are required unless --self-test is set"),
                                            1;
                                            false -> Cdir = case (Cdir0 =:= "") of
                                                true -> xal_path_join(xal_path_dirname(OutElf), ".xao_cache");
                                                false -> Cdir0
                                            end,
                                            {values, St, Berr} = xal_build_manifest_target_tc(Man, OutElf, Comp, Cdir, al_cons(Workers, BssSz), Target, Mode),
                                            case al_truthy(Berr) of
                                                true ->
                                                    print(("ERROR: " ++ Berr)),
                                                    1;
                                                false ->
                                                    case al_truthy(AsJson) of
                                                        true -> xal_print_build_json(St);
                                                        false -> xal_print_build_text(St)
                                                    end,
                                                    0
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

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

