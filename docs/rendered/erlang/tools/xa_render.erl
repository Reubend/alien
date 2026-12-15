% [Alien pure view (erlang) | 14 fns, 0 structs | 6 effectful]
% effects: sys-exec=1
-module(alien_mod).
-export([xar_print_help/0, xar_norm_lang/1, xar_default_opts/0, xar_take_str/4, xar_parse_args_loop/2, xar_format_stats/6, xar_run_render_file/1, xar_digits_only_p/3, xa_cli_main/0]).

%% Print CLI usage and flag documentation for `alien-render --help` and return exit code 0.
% !caps: !io
xar_print_help() ->
    print("Alien -> Python / JS / TS / Rust / Go / Erlang / C++20 / Swift / Kotlin / Compact Alien Pure Code-Review Renderer"),
    print(""),
    print("Usage: alien-render [options] [<in.aln>]"),
    print("  --file <in.aln>     Input Alien source file (or pass positional <in.aln>)"),
    print("  --lang <L>           Target: py|python|js|javascript|ts|typescript|rust|rs|go|golang|erl|erlang|cpp|c++|cxx|swift|kotlin|kt|compact|alien (default: py)"),
    print("  --out <out-file>     Output file path (default: stdout)"),
    print("  --annotate           Emit # Alien: / // Alien: / % Alien: / ; Alien: comments above top-level defs"),
    print("  --stats              Emit RENDER stats line (stderr if stdout, stdout if --out)"),
    print("  --self-test          Run built-in Python ast.parse, Node --check, gofmt -e, Erlang, C++20 g++, Swift, Kotlin & compact self-test suite"),
    print("  --help, -h           Show this help message"),
    0.

%% Normalize CLI `--lang` target aliases (`python`->`py`, `javascript`->`js`, `typescript`->`ts`,
%% `rs`->`rust`, `c++`/`cxx`->`cpp`, `kt`->`kotlin`, `alien`->`compact`).
xar_norm_lang(Raw) ->
    Low = string:lowercase(Raw),
    case al_truthy(xar_str_eq2(Low, "py", "python")) of
        true -> "py";
        false -> case al_truthy(xar_str_eq2(Low, "js", "javascript")) of
            true -> "js";
            false -> case al_truthy(xar_str_eq2(Low, "ts", "typescript")) of
                true -> "ts";
                false -> case al_truthy(xar_str_eq2(Low, "rust", "rs")) of
                    true -> "rust";
                    false -> case al_truthy(xar_str_eq2(Low, "go", "golang")) of
                        true -> "go";
                        false -> case al_truthy(xar_str_eq2(Low, "erl", "erlang")) of
                            true -> "erl";
                            false -> case ((Low =:= "cpp") orelse (Low =:= "c++") orelse (Low =:= "cxx")) of
                                true -> "cpp";
                                false -> case (Low =:= "swift") of
                                    true -> "swift";
                                    false -> case al_truthy(xar_str_eq2(Low, "kotlin", "kt")) of
                                        true -> "kotlin";
                                        false -> case al_truthy(xar_str_eq2(Low, "compact", "alien")) of
                                            true -> "compact";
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

%% Return the default CLI options map (`--lang py`).
xar_default_opts() ->
    al_put(#{}, "lang", "py").

%% Consume a required string argument following a CLI flag or return a missing-value error.
% -spec xar_take_str(string(), xar_strlist(), map(), string()) -> xar_parseres().
xar_take_str(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag));
        false -> xar_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, al_car(Rest)))
    end.

%% Tail-recursive CLI argument parser supporting flags, `--` end-of-options, and a single positional
%% input path.
% -spec xar_parse_args_loop(xar_strlist(), map()) -> xar_parseres().
xar_parse_args_loop(Args, Opts) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Opts);
        false ->
            A = al_car(Args),
            Rest = al_cdr(Args),
            case al_truthy(xar_str_eq2(A, "--help", "-h")) of
                true -> xar_parse_args_loop(Rest, al_put(Opts, "help", true));
                false -> case (A =:= "--file") of
                    true -> case (not al_null(maps:get("file", Opts, nil))) of
                        true -> al_cons(nil, "duplicate --file / input file argument");
                        false -> xar_take_str(A, Rest, Opts, "file")
                    end;
                    false -> case (A =:= "--lang") of
                        true -> case (Rest =:= nil orelse Rest =:= []) of
                            true -> al_cons(nil, "missing value for --lang");
                            false ->
                                Nl = xar_norm_lang(al_car(Rest)),
                                case (Nl =:= nil orelse Nl =:= []) of
                                    true -> al_cons(nil, ("unsupported --lang: " ++ al_car(Rest)));
                                    false -> xar_parse_args_loop(al_cdr(Rest), al_put(al_put(Opts, "lang", Nl), "lang-set", true))
                                end
                        end;
                        false -> case (A =:= "--out") of
                            true -> case (not al_null(maps:get("out", Opts, nil))) of
                                true -> al_cons(nil, "duplicate --out option");
                                false -> xar_take_str(A, Rest, Opts, "out")
                            end;
                            false -> case (A =:= "--annotate") of
                                true -> xar_parse_args_loop(Rest, al_put(Opts, "annotate", true));
                                false -> case (A =:= "--stats") of
                                    true -> xar_parse_args_loop(Rest, al_put(Opts, "stats", true));
                                    false -> case (A =:= "--self-test") of
                                        true -> xar_parse_args_loop(Rest, al_put(Opts, "self-test", true));
                                        false -> case (A =:= "--") of
                                            true -> case (Rest =:= nil orelse Rest =:= []) of
                                                true -> al_cons(true, Opts);
                                                false -> case (al_null(al_cdr(Rest)) andalso al_null(maps:get("file", Opts, nil))) of
                                                    true -> al_cons(true, al_put(Opts, "file", al_car(Rest)));
                                                    false -> al_cons(nil, "unexpected extra positional arguments after --")
                                                end
                                            end;
                                            false -> case ((al_len(A) > 0) andalso (al_at(A, 0) =:= 45)) of
                                                true -> al_cons(nil, ("unknown option: " ++ A));
                                                false -> case al_null(maps:get("file", Opts, nil)) of
                                                    true -> xar_parse_args_loop(Rest, al_put(Opts, "file", A));
                                                    false -> al_cons(nil, ("unexpected positional argument: " ++ A))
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

%% Format the single-line `RENDER lang=... defuns=... structs=... effectful=... lines=... ms=...`
%% summary for `--stats`.
% -spec xar_format_stats(string(), integer(), integer(), integer(), integer(), integer()) -> string().
xar_format_stats(Lang, Df, St, Ef, Lines, Ms) ->
    ("RENDER lang=" ++ Lang ++ " defuns=" ++ al_str(Df) ++ " structs=" ++ al_str(St) ++ " effectful=" ++ al_str(Ef) ++ " lines=" ++ al_str(Lines) ++ " ms=" ++ al_str(Ms)).

%% Return true when `p` contains ASCII control bytes (NUL, LF, CR, etc.) unsafe in file paths.
% local
% -spec xar_path_bad_ctrl_p(string(), integer(), integer()) -> boolean().
xar_path_bad_ctrl_p(P, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            C = al_at(P, I),
            ((C < 32) orelse (C =:= 127))
        end) of
            true -> true;
            false -> xar_path_bad_ctrl_p(P, al_wrap((I + 1)), N)
        end
    end.

%% Strip trailing slashes from a path while preserving `"/"`.
% local
% -spec xar_strip_slashes(string(), integer()) -> string().
xar_strip_slashes(P, N) ->
    case ((N > 1) andalso (al_at(P, al_wrap((N - 1))) =:= 47)) of
        true -> xar_strip_slashes(P, al_wrap((N - 1)));
        false -> al_sub(P, 0, N)
    end.

%% Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
% local
% !caps: (!fs-ro !try)
% -spec xar_out_symlink_hit_loop(string(), integer(), integer()) -> any().
xar_out_symlink_hit_loop(P, I, N) ->
    case (I > N) of
        true -> nil;
        false -> case ((I < N) andalso (not (al_at(P, I) =:= 47))) of
            true -> xar_out_symlink_hit_loop(P, al_wrap((I + 1)), N);
            false -> Pfx = al_sub(P, 0, I),
            case ((al_len(Pfx) =:= 0) orelse (Pfx =:= ".") orelse (Pfx =:= "..")) of
                true -> xar_out_symlink_hit_loop(P, al_wrap((I + 1)), N);
                false ->
                    Lr = al_try(fun() -> sys_lstat(Pfx) end),
                    St = case ((is_tuple(Lr) andalso element(1, Lr) =:= al_vec) andalso (al_at(Lr, 0) =:= ok)) of
                        true -> al_at(Lr, 1);
                        false -> nil
                    end,
                    case ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 40960)) of
                        true -> Pfx;
                        false -> xar_out_symlink_hit_loop(P, al_wrap((I + 1)), N)
                    end
            end
        end
    end.

%% Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`).
% local
% !caps: (!fs-ro !exec !try)
% -spec xar_same_file_p(string(), string()) -> boolean().
xar_same_file_p(A, B) ->
    Ra = al_try(fun() -> sys_stat(A) end),
    Rb = al_try(fun() -> sys_stat(B) end),
    Sa = case ((is_tuple(Ra) andalso element(1, Ra) =:= al_vec) andalso (al_at(Ra, 0) =:= ok)) of
        true -> al_at(Ra, 1);
        false -> nil
    end,
    Sb = case ((is_tuple(Rb) andalso element(1, Rb) =:= al_vec) andalso (al_at(Rb, 0) =:= ok)) of
        true -> al_at(Rb, 1);
        false -> nil
    end,
    case ((Sa =:= nil orelse Sa =:= []) orelse (Sb =:= nil orelse Sb =:= [])) of
        true -> nil;
        false -> case ((not (al_nth(0, Sa) =:= al_nth(0, Sb))) orelse
            (not (al_nth(1, Sa) =:= al_nth(1, Sb))) orelse
            (not (al_nth(2, Sa) =:= al_nth(2, Sb)))) of
            true -> nil;
            false -> case (A =:= B) of
                true -> true;
                false -> (al_car(sys_exec(["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", A, B], "")) =:= 0)
            end
        end
    end.

%% Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil.
% local
% !caps: (!fs-ro !exec !try)
% -spec xar_validate_out_path(any(), string()) -> any().
xar_validate_out_path(OutPath, InPath) ->
    case (OutPath =:= nil orelse OutPath =:= []) of
        true -> nil;
        false -> case ((al_len(OutPath) =:= 0) orelse al_truthy(xar_path_bad_ctrl_p(OutPath, 0, al_len(OutPath)))) of
            true -> ("invalid --out path: " ++ OutPath);
            false -> P = xar_strip_slashes(OutPath, al_len(OutPath)),
            Shit = xar_out_symlink_hit_loop(
                P,
                case ((al_len(P) > 0) andalso (al_at(P, 0) =:= 47)) of
                    true -> 1;
                    false -> 0
                end,
                al_len(P)
            ),
            case (not (Shit =:= nil orelse Shit =:= [])) of
                true -> ("Security error: refusing symlinked --out path: " ++ Shit);
                false -> case al_truthy(xar_same_file_p(OutPath, InPath)) of
                    true -> ("refusing to overwrite input file: " ++ OutPath);
                    false -> Sr = al_try(fun() -> sys_stat(OutPath) end),
                    St = case ((is_tuple(Sr) andalso element(1, Sr) =:= al_vec) andalso (al_at(Sr, 0) =:= ok)) of
                        true -> al_at(Sr, 1);
                        false -> nil
                    end,
                    case (St =:= nil orelse St =:= []) of
                        true -> nil;
                        false -> case al_truthy(al_nth(3, St)) of
                            true -> ("--out path is a directory: " ++ OutPath);
                            false -> case ((not ((al_nth(2, St) band 61440) =:= 32768)) andalso (not (OutPath =:= "/dev/null"))) of
                                true -> ("--out path is not a regular file: " ++ OutPath);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Read, parse, and render the input `.aln` file to stdout or `--out`, emitting optional `--stats`,
%% catching render errors cleanly as `alien-render: error:`, and returning CLI exit code 0 or 1.
% !caps: (!io !fs !exec !try)
% -spec xar_run_render_file(map()) -> integer().
xar_run_render_file(Opts) ->
    InPath = maps:get("file", Opts, nil),
    OutPath = maps:get("out", Opts, nil),
    Oerr = case (InPath =:= nil orelse InPath =:= []) of
        true -> nil;
        false -> xar_validate_out_path(OutPath, InPath)
    end,
    case (InPath =:= nil orelse InPath =:= []) of
        true -> xar_err("missing --file <in.aln> or <in.aln> (use --help for usage)");
        false -> case (not al_truthy(xar_try_regular_file_p(InPath))) of
            true -> xar_err(("input file not found: " ++ InPath));
            false -> case (not (Oerr =:= nil orelse Oerr =:= [])) of
                true -> xar_err(Oerr);
                false -> T0 = sys_time_ns(),
                Rd = al_try(fun() -> read_file(InPath) end),
                case (not ((is_tuple(Rd) andalso element(1, Rd) =:= al_vec) andalso (al_at(Rd, 0) =:= ok))) of
                    true -> xar_err(("cannot read input file: " ++ InPath));
                    false ->
                        Src = al_at(Rd, 1),
                        Pres = xar_parse_lisp(Src),
                        case al_null(al_car(Pres)) of
                            true -> xar_err(("parse error in " ++ InPath ++ ": " ++ al_cdr(Pres)));
                            false ->
                                Lang = al_map_get_or(Opts, "lang", "py"),
                                OutPath_1 = maps:get("out", Opts, nil),
                                WantAnn = maps:get("annotate", Opts, nil),
                                WantStats = maps:get("stats", Opts, nil),
                                Tr = al_try(fun() -> {values, Out, Df, St, Ef, Lines} = case (Lang =:= "compact") of
        true -> xar_render_compact_src(Src, al_cdr(Pres), Opts);
        false -> xar_render_program_src(Src, al_cdr(Pres), Lang, WantAnn)
    end,
    al_vec([Out, Df, St, Ef, Lines]) end),
                                case (not ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_at(Tr, 0) =:= ok))) of
                                    true ->
                                        xar_err(
                                            ("render error in " ++ InPath ++ ": " ++ al_str(case (is_tuple(Tr) andalso element(1, Tr) =:= al_vec) of
                                                true -> al_at(Tr, 1);
                                                false -> Tr
                                            end))
                                        );
                                    false ->
                                        Res = al_at(Tr, 1),
                                        Out_1 = al_at(Res, 0),
                                        Df_1 = al_at(Res, 1),
                                        St_1 = al_at(Res, 2),
                                        Ef_1 = al_at(Res, 3),
                                        Lines_1 = al_at(Res, 4),
                                        Ms = xar_ms_since(T0),
                                        StLine = xar_format_stats(Lang, Df_1, St_1, Ef_1, Lines_1, Ms),
                                        case (not (OutPath_1 =:= nil orelse OutPath_1 =:= [])) of
                                            true ->
                                                Wr = al_try(fun() -> write_file(OutPath_1, Out_1) end),
                                                case (not ((is_tuple(Wr) andalso element(1, Wr) =:= al_vec) andalso (al_at(Wr, 0) =:= ok))) of
                                                    true -> xar_err(("cannot write output file: " ++ OutPath_1));
                                                    false ->
                                                        case al_truthy(WantStats) of
                                                            true -> print(StLine);
                                                            false -> nil
                                                        end,
                                                        0
                                                end;
                                            false ->
                                                xar_write_stdout(Out_1),
                                                case al_truthy(WantStats) of
                                                    true -> xar_write_stderr((StLine ++ "\n"));
                                                    false -> nil
                                                end,
                                                0
                                        end
                                end
                        end
                end
            end
        end
    end.

%% Check that a non-empty CLI argument contains only ASCII digits before converting it as a `--st-case` index.
% -spec xar_digits_only_p(string(), integer(), integer()) -> boolean().
xar_digits_only_p(S, I, N) ->
    case (N =:= 0) of
        true -> nil;
        false -> case (I >= N) of
            true -> true;
            false -> case ((al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
                true -> xar_digits_only_p(S, al_wrap((I + 1)), N);
                false -> nil
            end
        end
    end.

%% Exported CLI entrypoint for `alien-render`: parse `sys-argv` and dispatch to `--help`,
%% `--self-test`, or single-file rendering.
% !caps: (!io !fs !exec !actors !try)
xa_cli_main() ->
    Argv = sys_argv(),
    Args = case (Argv =:= nil orelse Argv =:= []) of
        true -> nil;
        false -> al_cdr(Argv)
    end,
    case (Args =:= nil orelse Args =:= []) of
        true -> xar_err("no arguments given (use --help for usage)");
        false -> case ((al_car(Args) =:= "--st-case") andalso
            al_pairp(al_cdr(Args)) andalso
            al_pairp(al_cdr(al_cdr(Args)))) of
            true -> Sidx = al_car(al_cdr(Args)),
            case ((al_len(Sidx) > 9) orelse (not al_truthy(xar_digits_only_p(Sidx, 0, al_len(Sidx))))) of
                true -> xar_err(("invalid --st-case index: " ++ Sidx));
                false ->
                    Idx = al_int(Sidx),
                    case ((Idx < 1) orelse (Idx > 52)) of
                        true -> xar_err(("invalid --st-case index (expected 1..52): " ++ Sidx));
                        false -> case al_truthy(xar_st_run_one(Idx, al_nth(2, Args))) of
                            true -> 0;
                            false -> 1
                        end
                    end
            end;
            false -> Pres = xar_parse_args_loop(Args, xar_default_opts()),
            case al_null(al_car(Pres)) of
                true -> xar_err(al_cdr(Pres));
                false ->
                    Opts = al_cdr(Pres),
                    case al_truthy(maps:get("help", Opts, nil)) of
                        true -> xar_print_help();
                        false -> case al_truthy(maps:get("self-test", Opts, nil)) of
                            true -> case (al_truthy(maps:get("file", Opts, nil)) orelse
                                al_truthy(maps:get("out", Opts, nil)) orelse
                                al_truthy(maps:get("lang-set", Opts, nil)) orelse
                                al_truthy(maps:get("annotate", Opts, nil)) orelse
                                al_truthy(maps:get("stats", Opts, nil))) of
                                true -> xar_err("--self-test cannot be combined with other options or input files");
                                false -> xar_run_self_test()
                            end;
                            false -> xar_run_render_file(Opts)
                        end
                    end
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

