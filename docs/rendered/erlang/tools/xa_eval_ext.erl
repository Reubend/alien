% [Alien pure view (erlang) | 9 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xae_cli_parse/9, xae_print_result/2, xae_cli_eval_file/5, xae_cli_eval_expr/3, xae_usage_line/0, xa_cli_main/0]).

%% Format a user-facing CLI flag name for an alien-eval mode symbol.
% local
% -spec xae_mode_flag(any()) -> string().
xae_mode_flag(M) ->
    case (M =:= 'self-test') of
        true -> "--self-test";
        false -> case (M =:= 'eval-file') of
            true -> "--eval-file";
            false -> case (M =:= 'eval-expr') of
                true -> "--eval";
                false -> case (M =:= 'dist-node2') of
                    true -> "--dist-node2";
                    false -> ""
                end
            end
        end
    end.

%% Reject conflicting or repeated mode flags, otherwise continue parsing with `new-mode`.
% local
xae_cli_set_mode(Cur, NewMode) ->
    case (Cur =:= nil orelse Cur =:= []) of
        true -> nil;
        false ->
            al_vec([
                err,
                ("Conflicting mode flags: " ++ xae_mode_flag(Cur) ++ " and " ++ xae_mode_flag(NewMode))
            ])
    end.

%% Reject CLI options that the selected mode cannot honor so flags are never silently dropped.
% local
xae_cli_mode_err(Cfg) ->
    Mode = al_at(Cfg, 0),
    CallFn = al_at(Cfg, 2),
    ArgsStr = al_at(Cfg, 3),
    RawFlag = al_at(Cfg, 4),
    Contracts = al_at(Cfg, 7),
    case ((Mode =:= nil orelse Mode =:= []) orelse (Mode =:= err) orelse (Mode =:= help)) of
        true -> nil;
        false -> case ((not (CallFn =:= nil orelse CallFn =:= [])) andalso (not (Mode =:= 'eval-file'))) of
            true -> ("--call cannot be combined with " ++ xae_mode_flag(Mode));
            false -> case ((not (ArgsStr =:= nil orelse ArgsStr =:= [])) andalso (not (Mode =:= 'eval-file'))) of
                true -> ("--args cannot be combined with " ++ xae_mode_flag(Mode));
                false -> case ((not (ArgsStr =:= nil orelse ArgsStr =:= [])) andalso (CallFn =:= nil orelse CallFn =:= [])) of
                    true -> "--args requires --call <fn>";
                    false -> case (((Mode =:= 'self-test') orelse (Mode =:= 'dist-node2')) andalso
                        (al_truthy(RawFlag) orelse al_truthy(Contracts))) of
                        true -> (case al_truthy(RawFlag) of
    true -> "--raw";
    false -> "--check-contracts"
end ++ " cannot be combined with " ++ xae_mode_flag(Mode));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Parse flags once so a path or argument that spells --check-contracts stays data.
% -spec xae_cli_parse(xae_str_list(), any(), any(), any(), any(), boolean(), any(), any(), boolean()) -> list().
xae_cli_parse(Argv, Mode, EvalFile, CallFn, ArgsStr, RawFlag, EvalExpr, DistArgs, Contracts) ->
    case (Argv =:= nil orelse Argv =:= []) of
        true ->
            Cfg = al_vec([Mode, EvalFile, CallFn, ArgsStr, RawFlag, EvalExpr, DistArgs, Contracts]),
            Merr = xae_cli_mode_err(Cfg),
            case (Merr =:= nil orelse Merr =:= []) of
                true -> Cfg;
                false -> al_vec([err, Merr])
            end;
        false ->
            A = al_car(Argv),
            Rem = al_cdr(Argv),
            case (A =:= "--") of
                true -> Cfg_1 = al_vec([Mode, EvalFile, CallFn, ArgsStr, RawFlag, EvalExpr, DistArgs, Contracts]),
                Merr_1 = xae_cli_mode_err(Cfg_1),
                case (Merr_1 =:= nil orelse Merr_1 =:= []) of
                    true -> Cfg_1;
                    false -> al_vec([err, Merr_1])
                end;
                false -> case ((A =:= "--gc-size") orelse (A =:= "--gc-thresh")) of
                    true -> case (is_list(Rem) andalso Rem =/= []) of
                        true -> xae_cli_parse(al_cdr(Rem), Mode, EvalFile, CallFn, ArgsStr, RawFlag, EvalExpr, DistArgs, Contracts);
                        false -> al_vec([err, ("Missing value for " ++ A)])
                    end;
                    false -> case ((A =:= "--gc-stats") orelse (A =:= "--profile")) of
                        true -> xae_cli_parse(Rem, Mode, EvalFile, CallFn, ArgsStr, RawFlag, EvalExpr, DistArgs, Contracts);
                        false -> case (A =:= "--check-contracts") of
                            true -> xae_cli_parse(Rem, Mode, EvalFile, CallFn, ArgsStr, RawFlag, EvalExpr, DistArgs, true);
                            false -> case ((A =:= "--help") orelse (A =:= "-h")) of
                                true -> al_vec([help]);
                                false -> case (A =:= "--self-test") of
                                    true -> Ce = xae_cli_set_mode(Mode, 'self-test'),
                                    case (Ce =:= nil orelse Ce =:= []) of
                                        true -> xae_cli_parse(Rem, 'self-test', EvalFile, CallFn, ArgsStr, RawFlag, EvalExpr, DistArgs, Contracts);
                                        false -> Ce
                                    end;
                                    false -> case (A =:= "--raw") of
                                        true -> xae_cli_parse(Rem, Mode, EvalFile, CallFn, ArgsStr, true, EvalExpr, DistArgs, Contracts);
                                        false -> case (A =:= "--eval-file") of
                                            true -> Ce_1 = xae_cli_set_mode(Mode, 'eval-file'),
                                            case (not (Ce_1 =:= nil orelse Ce_1 =:= [])) of
                                                true -> Ce_1;
                                                false -> case (is_list(Rem) andalso Rem =/= []) of
                                                    true -> xae_cli_parse(
                                                        al_cdr(Rem),
                                                        'eval-file',
                                                        al_car(Rem),
                                                        CallFn,
                                                        ArgsStr,
                                                        RawFlag,
                                                        EvalExpr,
                                                        DistArgs,
                                                        Contracts
                                                    );
                                                    false -> al_vec([err, "Missing path for --eval-file"])
                                                end
                                            end;
                                            false -> case (A =:= "--call") of
                                                true -> case (is_list(Rem) andalso Rem =/= []) of
                                                    true ->
                                                        xae_cli_parse(
                                                            al_cdr(Rem),
                                                            Mode,
                                                            EvalFile,
                                                            al_car(Rem),
                                                            ArgsStr,
                                                            RawFlag,
                                                            EvalExpr,
                                                            DistArgs,
                                                            Contracts
                                                        );
                                                    false -> al_vec([err, "Missing fn for --call"])
                                                end;
                                                false -> case (A =:= "--args") of
                                                    true -> case (is_list(Rem) andalso Rem =/= []) of
                                                        true ->
                                                            xae_cli_parse(
                                                                al_cdr(Rem),
                                                                Mode,
                                                                EvalFile,
                                                                CallFn,
                                                                al_car(Rem),
                                                                RawFlag,
                                                                EvalExpr,
                                                                DistArgs,
                                                                Contracts
                                                            );
                                                        false -> al_vec([err, "Missing sexp for --args"])
                                                    end;
                                                    false -> case (A =:= "--eval") of
                                                        true -> Ce_2 = xae_cli_set_mode(Mode, 'eval-expr'),
                                                        case (not (Ce_2 =:= nil orelse Ce_2 =:= [])) of
                                                            true -> Ce_2;
                                                            false -> case (is_list(Rem) andalso Rem =/= []) of
                                                                true -> xae_cli_parse(
                                                                    al_cdr(Rem),
                                                                    'eval-expr',
                                                                    EvalFile,
                                                                    CallFn,
                                                                    ArgsStr,
                                                                    RawFlag,
                                                                    al_car(Rem),
                                                                    DistArgs,
                                                                    Contracts
                                                                );
                                                                false -> al_vec([err, "Missing expr for --eval"])
                                                            end
                                                        end;
                                                        false -> case (A =:= "--dist-node2") of
                                                            true -> Ce_3 = xae_cli_set_mode(Mode, 'dist-node2'),
                                                            case (not (Ce_3 =:= nil orelse Ce_3 =:= [])) of
                                                                true -> Ce_3;
                                                                false -> case ((is_list(Rem) andalso Rem =/= []) andalso
                                                                    al_pairp(al_cdr(Rem)) andalso
                                                                    al_pairp(al_cdr(al_cdr(Rem)))) of
                                                                    true -> xae_cli_parse(
                                                                        al_cdr(al_cdr(al_cdr(Rem))),
                                                                        'dist-node2',
                                                                        EvalFile,
                                                                        CallFn,
                                                                        ArgsStr,
                                                                        RawFlag,
                                                                        EvalExpr,
                                                                        [al_car(Rem), al_car(al_cdr(Rem)), al_nth(2, Rem)],
                                                                        Contracts
                                                                    );
                                                                    false -> al_vec([err, "Missing args for --dist-node2"])
                                                                end
                                                            end;
                                                            false -> al_vec([err, ("Unknown CLI option: " ++ A)])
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

%% Prints an evaluation result either raw (for strings under --raw) or formatted via xae-format-sexp.
% !caps: !io
xae_print_result(Val, RawFlag) ->
    case (al_truthy(RawFlag) andalso is_list(Val)) of
        true -> print(Val);
        false -> print(xae_format_sexp(Val))
    end.

%% Loads and evaluates a regular source file from disk, optionally invoking --call with parsed --args, and returns a process exit code.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_cli_eval_file(any(), any(), any(), any(), boolean()) -> any().
xae_cli_eval_file(Path, CallFn, ArgsStr, RawFlag, Contracts) ->
    StR = al_try(fun() -> sys_stat(Path) end),
    case (not ((is_tuple(StR) andalso element(1, StR) =:= al_vec) andalso (al_at(StR, 0) =:= ok))) of
        true ->
            print("Error: cannot read file:", Path),
            1;
        false ->
            St = al_at(StR, 1),
            case (St =:= nil orelse St =:= []) of
                true -> print("Error: file not found:", Path),
                1;
                false -> case (al_truthy(al_nth(3, St)) orelse (not ((al_nth(2, St) band 61440) =:= 32768))) of
                    true -> print("Error: cannot read file:", Path),
                    1;
                    false -> Rd = al_try(fun() -> read_file(Path) end),
                    case (not ((is_tuple(Rd) andalso element(1, Rd) =:= al_vec) andalso (al_at(Rd, 0) =:= ok))) of
                        true ->
                            print("Error: cannot read file:", Path),
                            1;
                        false ->
                            Src = al_at(Rd, 1),
                            Env = al_put(case al_truthy(Contracts) of
    true -> xae_make_env_ct();
    false -> xae_make_env()
end, 17, 'check-maps'),
                            {values, LoadOk, LoadVal, Env1} = xae_try_run_ex(Src, Env),
                            case (not al_truthy(LoadOk)) of
                                true -> print("LispError:", LoadVal),
                                1;
                                false -> case (CallFn =:= nil orelse CallFn =:= []) of
                                    true -> xae_print_result(LoadVal, RawFlag),
                                    0;
                                    false -> case maps:is_key('xa-cli-main', xae_genv_bindings(Env1)) of
                                        true -> CallR = xae_try_call(Env1, "xa-cli-main", nil),
                                        case (not al_truthy(al_car(CallR))) of
                                            true ->
                                                print("LispError:", al_cdr(CallR)),
                                                1;
                                            false ->
                                                V = al_cdr(CallR),
                                                case al_truthy(fixnump(V)) of
                                                    true -> (V band 255);
                                                    false -> 0
                                                end
                                        end;
                                        false -> ParsedA = case (ArgsStr =:= nil orelse ArgsStr =:= []) of
                                            true -> [true];
                                            false -> xae_try_parse_args(ArgsStr)
                                        end,
                                        case (not al_truthy(al_car(ParsedA))) of
                                            true ->
                                                print("LispError:", al_cdr(ParsedA)),
                                                1;
                                            false ->
                                                CallR_1 = xae_try_call(Env1, CallFn, al_cdr(ParsedA)),
                                                case (not al_truthy(al_car(CallR_1))) of
                                                    true ->
                                                        print("LispError:", al_cdr(CallR_1)),
                                                        1;
                                                    false ->
                                                        xae_print_result(al_cdr(CallR_1), RawFlag),
                                                        0
                                                end
                                        end
                                    end
                                end
                            end
                    end
                end
            end
    end.

%% Evaluates an inline --eval expression string (honoring --check-contracts and --raw) and returns a process exit code.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_cli_eval_expr(any(), any(), boolean()) -> any().
xae_cli_eval_expr(Src, RawFlag, Contracts) ->
    Env = al_put(case al_truthy(Contracts) of
    true -> xae_make_env_ct();
    false -> xae_make_env()
end, 17, 'check-maps'),
    R = xae_try_run(Src, Env),
    case al_truthy(al_car(R)) of
        true ->
            xae_print_result(al_cdr(R), RawFlag),
            0;
        false ->
            print("LispError:", al_cdr(R)),
            1
    end.

%% Returns the canonical CLI usage line for alien-eval.
% -spec xae_usage_line() -> string().
xae_usage_line() ->
    "Usage: alien-eval --self-test | --eval-file <path> [--call <fn>] [--args <sexp>] [--raw] [--check-contracts] | --eval <expr> [--raw] [--check-contracts] | --help".

%% Standalone CLI entry point for alien-eval dispatching self-test, file/expr evaluation, distributed test worker, and help.
% !caps: (!io !fs !net !exec !actors !jit !try)
xa_cli_main() ->
    Cfg = xae_cli_parse(al_cdr(sys_argv()), nil, nil, nil, nil, nil, nil, nil, nil),
    Mode = al_at(Cfg, 0),
    case (Mode =:= 'self-test') of
        true -> xae_run_self_test();
        false -> case (Mode =:= 'eval-file') of
            true -> xae_cli_eval_file(al_at(Cfg, 1), al_at(Cfg, 2), al_at(Cfg, 3), al_at(Cfg, 4), al_at(Cfg, 7));
            false -> case (Mode =:= 'eval-expr') of
                true -> xae_cli_eval_expr(al_at(Cfg, 5), al_at(Cfg, 4), al_at(Cfg, 7));
                false -> case (Mode =:= 'dist-node2') of
                    true -> Da = al_at(Cfg, 6),
                    xae_run_dist_node2(al_nth(0, Da), al_nth(1, Da), al_nth(2, Da));
                    false -> case (Mode =:= err) of
                        true -> print("Error:", al_at(Cfg, 1)),
                        1;
                        false -> case (Mode =:= help) of
                            true -> print(xae_usage_line()),
                            0;
                            false -> print(xae_usage_line()),
                            1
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

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

