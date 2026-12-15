% [Alien pure view (erlang) | 7 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xaire_print_help/0, xaire_default_cfg/0, xaire_parse_cli/2, xaire_parse_cli_args_str/1, xaire_usage_err/1, xaire_read_cli_file/1, xa_cli_main/0]).

%% Prints `alien-air-eval` CLI usage and supported flags to stdout and returns exit code 0.
% !caps: !io
% -spec xaire_print_help() -> integer().
xaire_print_help() ->
    print("Usage: alien-air-eval [OPTIONS]"),
    print("  --self-test           Run built-in AIR-H + AIR-L + fact-check self-test suite"),
    print("  --file <path>         Load AIR module from file"),
    print("  --eval '<air-mod>'    Load AIR module from string"),
    print("  --call <fn>           Entry function (default: xa_main or main)"),
    print("  --args '(<arg> ...)'  Optional ALIEN literal args"),
    print("  --check-facts         Assert dynamic facts (§4.2) at defs, h.refine & params"),
    print("  --fuel <N>            Execution fuel limit (default: 10000000)"),
    print("  --expect-trap <KIND>  Exit 0 when execution traps with KIND"),
    print("  --help, -h            Show this help message"),
    0.

%% Constructs the default CLI option map (including the default 10,000,000 fuel limit).
% -spec xaire_default_cfg() -> xaae_str_map().
xaire_default_cfg() ->
    M = #{},
    M_1 = al_put(M, "self-test", nil),
    M_2 = al_put(M_1, "file", nil),
    M_3 = al_put(M_2, "eval", nil),
    M_4 = al_put(M_3, "call", nil),
    M_5 = al_put(M_4, "args", nil),
    M_6 = al_put(M_5, "check-facts", nil),
    M_7 = al_put(M_6, "fuel", 10000000),
    M_8 = al_put(M_7, "expect-trap", nil),
    M_9 = al_put(M_8, "help", nil),
    M_9.

%% Tail-recursively parses CLI flags (`--self-test`, `--file`, `--eval`, `--call`, `--args`,
%% `--check-facts`, `--fuel`, `--expect-trap`, `--help`).
% -spec xaire_parse_cli(xaae_str_list(), xaae_str_map()) -> xaae_parse_res().
xaire_parse_cli(Args, Cfg) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Cfg);
        false ->
            A = al_car(Args),
            Rem = al_cdr(Args),
            case ((A =:= "--help") orelse (A =:= "-h")) of
                true -> xaire_parse_cli(Rem, al_put(Cfg, "help", true));
                false -> case (A =:= "--self-test") of
                    true -> xaire_parse_cli(Rem, al_put(Cfg, "self-test", true));
                    false -> case (A =:= "--check-facts") of
                        true -> xaire_parse_cli(Rem, al_put(Cfg, "check-facts", true));
                        false -> case (A =:= "--file") of
                            true -> case (Rem =:= nil orelse Rem =:= []) of
                                true -> al_cons(nil, "missing value for --file");
                                false -> xaire_parse_cli(al_cdr(Rem), al_put(Cfg, "file", al_car(Rem)))
                            end;
                            false -> case (A =:= "--eval") of
                                true -> case (Rem =:= nil orelse Rem =:= []) of
                                    true -> al_cons(nil, "missing value for --eval");
                                    false -> xaire_parse_cli(al_cdr(Rem), al_put(Cfg, "eval", al_car(Rem)))
                                end;
                                false -> case (A =:= "--call") of
                                    true -> case (Rem =:= nil orelse Rem =:= []) of
                                        true -> al_cons(nil, "missing value for --call");
                                        false -> xaire_parse_cli(al_cdr(Rem), al_put(Cfg, "call", al_car(Rem)))
                                    end;
                                    false -> case (A =:= "--args") of
                                        true -> case (Rem =:= nil orelse Rem =:= []) of
                                            true -> al_cons(nil, "missing value for --args");
                                            false -> xaire_parse_cli(al_cdr(Rem), al_put(Cfg, "args", al_car(Rem)))
                                        end;
                                        false -> case (A =:= "--fuel") of
                                            true -> case (Rem =:= nil orelse Rem =:= []) of
                                                true -> al_cons(nil, "missing value for --fuel");
                                                false ->
                                                    Fs = al_car(Rem),
                                                    Fv = case ((al_len(Fs) =:= 0) orelse (al_len(Fs) > 19) orelse (al_at(Fs, 0) =:= 45)) of
                                                        true -> nil;
                                                        false -> xaire_parse_int_str(Fs)
                                                    end,
                                                    case ((Fv =:= nil orelse Fv =:= []) orelse (not al_truthy(fixnump(Fv))) orelse (Fv < 0)) of
                                                        true -> al_cons(nil, ("invalid --fuel value: " ++ Fs));
                                                        false -> xaire_parse_cli(al_cdr(Rem), al_put(al_put(Cfg, "fuel", Fv), "fuel-set", true))
                                                    end
                                            end;
                                            false -> case (A =:= "--expect-trap") of
                                                true -> case (Rem =:= nil orelse Rem =:= []) of
                                                    true -> al_cons(nil, "missing value for --expect-trap");
                                                    false -> xaire_parse_cli(al_cdr(Rem), al_put(Cfg, "expect-trap", al_car(Rem)))
                                                end;
                                                false -> al_cons(nil, ("unknown option: " ++ A))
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

%% Parses the `--args` S-expression string into a proper list of entry arguments, rejecting malformed or dotted lists.
% -spec xaire_parse_cli_args_str(string() | nil) -> xaae_parse_res().
xaire_parse_cli_args_str(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> xaire_ok(nil);
        false ->
            Pr = xaire_safe_parse_lisp(S),
            case al_truthy(xaire_err_p(Pr)) of
                true -> Pr;
                false ->
                    Fs = al_cdr(Pr),
                    case (Fs =:= nil orelse Fs =:= []) of
                        true -> xaire_ok(nil);
                        false -> case (al_null(al_cdr(Fs)) andalso al_truthy(xaire_proper_list_p(al_car(Fs)))) of
                            true -> xaire_ok(al_car(Fs));
                            false -> xaire_err("invalid --args: expected exactly one proper list")
                        end
                    end
            end
    end.

%% Prints a CLI usage error to stderr and returns exit code 2.
% !caps: !io
% -spec xaire_usage_err(string()) -> integer().
xaire_usage_err(Msg) ->
    print_err(("alien-air-eval: error: " ++ Msg)),
    2.

%% Read an AIR module from a regular file, mapping stat/read failures to a CLI diagnostic.
% !caps: (!fs-ro !try)
% -spec xaire_read_cli_file(string()) -> xaae_parse_res().
xaire_read_cli_file(Fp) ->
    R = al_try(fun() -> St = sys_stat(Fp),
    case (St =:= nil orelse St =:= []) of
        true -> xaire_err(("file not found: " ++ Fp));
        false -> case (not ((al_nth(2, St) band 61440) =:= 32768)) of
            true -> xaire_err(("not a regular file: " ++ Fp));
            false -> xaire_ok(read_file(Fp))
        end
    end end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> xaire_err(("could not read file: " ++ Fp ++ ": " ++ al_str(al_at(R, 1))))
    end.

%% Exported CLI entrypoint dispatching --help, --self-test, or a module run with --expect-trap.
% !caps: (!io !fs-ro !try)
% -spec xa_cli_main() -> integer().
xa_cli_main() ->
    Pres = xaire_parse_cli(al_cdr(sys_argv()), xaire_default_cfg()),
    case al_null(al_car(Pres)) of
        true -> xaire_usage_err(al_cdr(Pres));
        false ->
            Cfg = al_cdr(Pres),
            case al_truthy(maps:get("help", Cfg, nil)) of
                true -> xaire_print_help();
                false -> case al_truthy(maps:get("self-test", Cfg, nil)) of
                    true -> case (al_truthy(maps:get("file", Cfg, nil)) orelse
                        al_truthy(maps:get("eval", Cfg, nil)) orelse
                        al_truthy(maps:get("call", Cfg, nil)) orelse
                        al_truthy(maps:get("args", Cfg, nil)) orelse
                        al_truthy(maps:get("check-facts", Cfg, nil)) orelse
                        al_truthy(maps:get("expect-trap", Cfg, nil)) orelse
                        al_truthy(maps:get("fuel-set", Cfg, nil))) of
                        true -> xaire_usage_err("--self-test cannot be combined with execution options");
                        false -> xaire_report_self_tests(xaire_run_all_self_tests(), 0, 0)
                    end;
                    false -> case (al_null(maps:get("file", Cfg, nil)) andalso al_null(maps:get("eval", Cfg, nil))) of
                        true -> xaire_usage_err("must specify --self-test, --file <path>, or --eval '<air-module>'");
                        false -> case ((not al_null(maps:get("file", Cfg, nil))) andalso (not al_null(maps:get("eval", Cfg, nil)))) of
                            true -> xaire_usage_err("cannot specify both --file and --eval");
                            false -> SrcRes = case (not al_null(maps:get("eval", Cfg, nil))) of
                                true -> xaire_ok(maps:get("eval", Cfg, nil));
                                false -> xaire_read_cli_file(maps:get("file", Cfg, nil))
                            end,
                            case al_truthy(xaire_err_p(SrcRes)) of
                                true ->
                                    print_err(("alien-air-eval: error: " ++ al_cdr(SrcRes))),
                                    1;
                                false ->
                                    Ar = xaire_parse_cli_args_str(maps:get("args", Cfg, nil)),
                                    case al_truthy(xaire_err_p(Ar)) of
                                        true -> xaire_usage_err(al_cdr(Ar));
                                        false ->
                                            Res = xaire_run_src(
                                                al_cdr(SrcRes),
                                                maps:get("call", Cfg, nil),
                                                al_cdr(Ar),
                                                maps:get("fuel", Cfg, nil),
                                                maps:get("check-facts", Cfg, nil)
                                            ),
                                            Out = xaire_res_ok_str(Res),
                                            ExpTrap = maps:get("expect-trap", Cfg, nil),
                                            print(Out),
                                            case (al_car(Res) =:= done) of
                                                true -> case (ExpTrap =:= nil orelse ExpTrap =:= []) of
                                                    true -> 0;
                                                    false -> 1
                                                end;
                                                false -> case (al_car(Res) =:= trap) of
                                                    true -> case ((not (ExpTrap =:= nil orelse ExpTrap =:= [])) andalso (al_nth(1, Res) =:= ExpTrap)) of
                                                        true -> 0;
                                                        false -> 1
                                                    end;
                                                    false -> case (al_car(Res) =:= 'fact-fail') of
                                                        true -> case ((not (ExpTrap =:= nil orelse ExpTrap =:= [])) andalso (ExpTrap =:= "fact-fail")) of
                                                            true -> 0;
                                                            false -> 1
                                                        end;
                                                        false -> 1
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

