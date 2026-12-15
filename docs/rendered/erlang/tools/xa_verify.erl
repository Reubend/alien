% [Alien pure view (erlang) | 5 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xan_run_self_test/0, xan_print_help/0, xan_parse_args/2, xa_cli_main/0]).

%% Execute all 29 built-in self-test suites (kernel forgeries, contracts, ADTs, modules, gaps, hardening, equiv, reader, CG,
%% or-hygiene, W2 aliases/poly containers, types-audit soundness, else/or patterns, T7 types/effects, R6, typed lets, W8
%% fixes, T9A unions/pid/&rest, trap model, contract guards, R29 contract-mode exploits, R32 and R34 contract/trap-model gaps,
%% T9B effects & length vecs, T9C traits/impls/constrained generics, T11 exact int/num, module traits & traits v2,
%% T12 singleton symbol unions & exhaustive case, polymorphic length-indexed vectors, refinement aliases,
%% T15 multi-parameter traits, associated types and typed structural records,
%% T18D container-element refinements and open records, T18A record/type patterns), plus the Wave-T18 `&` borrow erasure suite
%% and the Wave-T21 closed-world dyn and inline-refinement suite.
% !caps: (!io !fs-ro !try)
xan_run_self_test() ->
    T0 = sys_time_ns(),
    P1 = xan_st_kernel_forgeries(),
    P2 = xan_st_contracts(),
    P3 = xan_st_rec_adt(),
    P4 = xan_st_modules_laws_parity(),
    P5 = xan_st_int_gaps(),
    P6 = xan_st_hardening(),
    P7 = xan_st_opt_equiv(),
    P8 = xan_st_reader(),
    P9 = xan_st_call_graph(),
    P10 = xan_st_r5_or_hygiene(),
    P11 = xan_st_w2_aliases_poly_containers(),
    P12 = xan_st_types_audit_soundness(),
    P13 = xan_st_else_or_patterns(),
    P14 = xan_st_t7_types(),
    P15 = xan_st_r6_soundness_and_regressions(),
    P16 = xan_st_typed_lets(),
    P17 = xan_st_w8_bug_fixes(),
    P18 = xan_st_t9a_unions_pid_rest(),
    P19 = xan_st_equiv_trap_model(),
    P20 = xan_st_contract_guards(),
    P21 = xan_st_r29_contract_mode(),
    P22 = xan_st_r32_contract_equiv(),
    P23 = xan_st_r34_contract_equiv(),
    P24 = xan_st_t9b_eff_data_and_len_vecs(),
    P25 = xan_st_t9c_traits_constrained_generics(),
    P26 = xan_st_t11_int_num_modtraits_v2(),
    P27 = xan_st_t12_sym_polyvec_refine(),
    P28 = xan_st_t15_traits_records(),
    P29 = xan_st_t18_container_ref_open_rec(),
    P30 = xan_st_t18a_patterns(),
    Pt18c = xan_st_t18c_borrows(),
    Pt21 = xan_st_t21_dyn_refines(),
    Pt21a = xan_st_t21a_newtypes(),
    Pdeep = xan_st_deep_vc_scaling(),
    Pfs = ((not al_truthy(xan_regular_file_p("/dev/null"))) andalso
        (not al_truthy(xan_regular_file_p("/nonexistent_xan_reg_probe")))),
    Ok = case al_truthy(P1) of
        true ->
            case al_truthy(P2) of
                true ->
                    case al_truthy(P3) of
                        true ->
                            case al_truthy(P4) of
                                true ->
                                    case al_truthy(P5) of
                                        true ->
                                            case al_truthy(P6) of
                                                true ->
                                                    case al_truthy(P7) of
                                                        true ->
                                                            case al_truthy(P8) of
                                                                true ->
                                                                    case al_truthy(P9) of
                                                                        true ->
                                                                            case al_truthy(P10) of
                                                                                true ->
                                                                                    case al_truthy(P11) of
                                                                                        true ->
                                                                                            case al_truthy(P12) of
                                                                                                true ->
                                                                                                    case al_truthy(P13) of
                                                                                                        true ->
                                                                                                            case al_truthy(P14) of
                                                                                                                true ->
                                                                                                                    case al_truthy(P15) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(P16) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(P17) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(P18) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(P19) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(P20) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(P21) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(P22) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(P23) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(P24) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case al_truthy(P25) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case al_truthy(P26) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case al_truthy(P27) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case al_truthy(P28) of
                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                    case al_truthy(P29) of
                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                            case al_truthy(P30) of
                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                    case al_truthy(Pt18c) of
                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                            case al_truthy(Pt21) of
                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                    case al_truthy(Pt21a) of
                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                            case al_truthy(Pdeep) of true -> Pfs; false -> nil end;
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
    Ms = xan_format_ms((sys_time_ns() - T0)),
    print(
        (case al_truthy(Ok) of
            true -> "SELF-TEST ALL PASSED in ";
            false -> "SELF-TEST FAILED in "
        end ++ Ms ++ " ms")
    ),
    case al_truthy(Ok) of
        true -> 0;
        false -> 1
    end.

%% CLI Argument Parsing & Exported Entrypoint
%% Print CLI usage and summary for alien-verify.
% !caps: !io
xan_print_help() ->
    print("Usage: alien-verify --file <path> [--equiv-orig <orig.aln>] [--json] [--stats] | --self-test | --help"),
    print("  Pure-Alien certifying formal verifier (0 Lean, 0 Python, 0 libc)."),
    print("  Checks purity, caps, types, match exhaustiveness, contracts, termination, laws &"),
    print("  optimizer equivalence via an untrusted LIA/CC/poly solver gated by an independent kernel."),
    0.

%% Parse CLI flags (--file, --equiv-orig, --json, --stats, --self-test, --help) into an options map.
% -spec xan_parse_args(xan_strlist(), #{string() => any()}) -> xan_respair().
xan_parse_args(Args, Opts) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Opts);
        false ->
            A = al_car(Args),
            Rest = al_cdr(Args),
            case ((A =:= "--help") orelse (A =:= "-h")) of
                true -> xan_parse_args(Rest, al_put(Opts, "help", true));
                false -> case (A =:= "--self-test") of
                    true -> xan_parse_args(Rest, al_put(Opts, "self-test", true));
                    false -> case (A =:= "--json") of
                        true -> xan_parse_args(Rest, al_put(Opts, "json", true));
                        false -> case (A =:= "--stats") of
                            true -> xan_parse_args(Rest, al_put(Opts, "stats", true));
                            false -> case (A =:= "--file") of
                                true -> case (Rest =:= nil orelse Rest =:= []) of
                                    true -> al_cons(nil, "--file requires a path");
                                    false -> case (not al_null(al_map_get_or(Opts, "file", nil))) of
                                        true -> al_cons(nil, "duplicate --file option");
                                        false -> xan_parse_args(al_cdr(Rest), al_put(Opts, "file", al_car(Rest)))
                                    end
                                end;
                                false -> case (A =:= "--equiv-orig") of
                                    true -> case (Rest =:= nil orelse Rest =:= []) of
                                        true -> al_cons(nil, "--equiv-orig requires a path");
                                        false -> case (not al_null(al_map_get_or(Opts, "equiv-orig", nil))) of
                                            true -> al_cons(nil, "duplicate --equiv-orig option");
                                            false -> xan_parse_args(al_cdr(Rest), al_put(Opts, "equiv-orig", al_car(Rest)))
                                        end
                                    end;
                                    false -> xan_err_cat("unknown argument: ", A)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Read a regular file under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`.
% local
% !caps: (!fs-ro !try)
% -spec xan_safe_read_file(string()) -> xan_respair().
xan_safe_read_file(Fp) ->
    Rd = al_try(fun() -> read_file(Fp) end),
    case ((is_tuple(Rd) andalso element(1, Rd) =:= al_vec) andalso (al_at(Rd, 0) =:= ok)) of
        true -> al_cons(true, al_at(Rd, 1));
        false -> al_cons(nil, ("cannot read input file: " ++ Fp))
    end.

%% Exported CLI entrypoint dispatching help, self-test, single-file verification, and --equiv-orig equivalence modes.
% !caps: (!io !fs-ro !try)
xa_cli_main() ->
    T0 = sys_time_ns(),
    Argv = sys_argv(),
    Args = case (Argv =:= nil orelse Argv =:= []) of
        true -> nil;
        false -> al_cdr(Argv)
    end,
    case (Args =:= nil orelse Args =:= []) of
        true -> xan_print_help();
        false ->
            Pr = xan_parse_args(Args, #{}),
            case al_null(al_car(Pr)) of
                true -> xan_err(al_cdr(Pr));
                false ->
                    Opts = al_cdr(Pr),
                    case al_truthy(al_map_get_or(Opts, "help", nil)) of
                        true -> xan_print_help();
                        false -> case al_truthy(al_map_get_or(Opts, "self-test", nil)) of
                            true -> case (al_truthy(al_map_get_or(Opts, "file", nil)) orelse
                                al_truthy(al_map_get_or(Opts, "equiv-orig", nil)) orelse
                                al_truthy(al_map_get_or(Opts, "json", nil)) orelse
                                al_truthy(al_map_get_or(Opts, "stats", nil))) of
                                true -> xan_err("--self-test cannot be combined with --file, --equiv-orig, --json, or --stats");
                                false -> xan_run_self_test()
                            end;
                            false -> Fp = al_map_get_or(Opts, "file", nil),
                            OrigFp = al_map_get_or(Opts, "equiv-orig", nil),
                            case (Fp =:= nil orelse Fp =:= []) of
                                true -> xan_err("missing --file <path> (or --self-test)");
                                false -> case (not al_truthy(xan_regular_file_p(Fp))) of
                                    true -> xan_err(("input file not found: " ++ Fp));
                                    false -> case ((not (OrigFp =:= nil orelse OrigFp =:= [])) andalso
                                        (not al_truthy(xan_regular_file_p(OrigFp)))) of
                                        true -> xan_err(("original file not found: " ++ OrigFp));
                                        false -> case (not (OrigFp =:= nil orelse OrigFp =:= [])) of
                                            true -> RdOrig = xan_safe_read_file(OrigFp),
                                            RdOpt = case al_truthy(al_car(RdOrig)) of
                                                true -> xan_safe_read_file(Fp);
                                                false -> RdOrig
                                            end,
                                            Er = case al_truthy(al_car(RdOpt)) of
                                                true -> xan_verify_opt_equiv(al_cdr(RdOrig), al_cdr(RdOpt));
                                                false -> RdOpt
                                            end,
                                            Ms = xan_format_ms((sys_time_ns() - T0)),
                                            case al_null(al_car(Er)) of
                                                true ->
                                                    case al_truthy(maps:get("json", Opts, nil)) of
                                                        true ->
                                                            print(("{\"ok\":false,\"stage\":\"verify-native-equiv\",\"orig\":" ++ xan_json_str(OrigFp) ++ ",\"file\":" ++ xan_json_str(Fp) ++ ",\"error\":" ++ xan_json_str(al_cdr(Er)) ++ ",\"ms\":" ++ Ms ++ "}")),
                                                            1;
                                                        false -> xan_err(al_cdr(Er))
                                                    end;
                                                false ->
                                                    V = al_cdr(Er),
                                                    Dcnt = al_at(V, 0),
                                                    Rwcnt = al_at(V, 1),
                                                    Vcnt = al_at(V, 2),
                                                    Ccnt = al_at(V, 3),
                                                    case al_truthy(maps:get("json", Opts, nil)) of
                                                        true -> print(("{\"ok\":true,\"stage\":\"verify-native-equiv\",\"orig\":" ++ xan_json_str(OrigFp) ++ ",\"file\":" ++ xan_json_str(Fp) ++ ",\"defuns\":" ++ al_str(Dcnt) ++ ",\"rewritten\":" ++ al_str(Rwcnt) ++ ",\"vcs\":" ++ al_str(Vcnt) ++ ",\"kernel_certs\":" ++ al_str(Ccnt) ++ ",\"ms\":" ++ Ms ++ "}"));
                                                        false -> print(("VERIFY-NATIVE-EQUIV OK defuns=" ++ al_str(Dcnt) ++ " rewritten=" ++ al_str(Rwcnt) ++ " vcs=" ++ al_str(Vcnt) ++ " kernel_certs=" ++ al_str(Ccnt) ++ " ms=" ++ Ms))
                                                    end,
                                                    0
                                            end;
                                            false -> Rd = xan_safe_read_file(Fp),
                                            Vr = case al_truthy(al_car(Rd)) of
                                                true -> xan_verify_source(al_cdr(Rd));
                                                false -> Rd
                                            end,
                                            Ms_1 = xan_format_ms((sys_time_ns() - T0)),
                                            case al_null(al_car(Vr)) of
                                                true ->
                                                    case al_truthy(maps:get("json", Opts, nil)) of
                                                        true ->
                                                            print(("{\"ok\":false,\"stage\":\"verify-native\",\"file\":" ++ xan_json_str(Fp) ++ ",\"error\":" ++ xan_json_str(al_cdr(Vr)) ++ ",\"ms\":" ++ Ms_1 ++ "}")),
                                                            1;
                                                        false -> xan_err(al_cdr(Vr))
                                                    end;
                                                false ->
                                                    V_1 = al_cdr(Vr),
                                                    Dcnt_1 = al_at(V_1, 0),
                                                    Scnt = al_at(V_1, 1),
                                                    Lcnt = al_at(V_1, 2),
                                                    Vcnt_1 = al_at(V_1, 3),
                                                    Ccnt_1 = al_at(V_1, 4),
                                                    case al_truthy(maps:get("json", Opts, nil)) of
                                                        true -> print(("{\"ok\":true,\"stage\":\"verify-native\",\"file\":" ++ xan_json_str(Fp) ++ ",\"backend\":\"native\",\"defuns\":" ++ al_str(Dcnt_1) ++ ",\"specs\":" ++ al_str(Scnt) ++ ",\"laws\":" ++ al_str(Lcnt) ++ ",\"vcs\":" ++ al_str(Vcnt_1) ++ ",\"kernel_certs\":" ++ al_str(Ccnt_1) ++ ",\"ms\":" ++ Ms_1 ++ "}"));
                                                        false -> print(("VERIFY-NATIVE OK defuns=" ++ al_str(Dcnt_1) ++ " specs=" ++ al_str(Scnt) ++ " laws=" ++ al_str(Lcnt) ++ " vcs=" ++ al_str(Vcnt_1) ++ " kernel_certs=" ++ al_str(Ccnt_1) ++ " ms=" ++ Ms_1))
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

