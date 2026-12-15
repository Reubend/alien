% [Alien pure view (erlang) | 38 fns, 0 structs | 19 effectful]
% effects: sys-exec=6
-module(alien_mod).
-export([xal_run_self_test_in/2, xal_run_self_test/1, xal_print_help/0, xal_default_opts/0, xal_take_str/4, xal_parse_jobs_str/1, xal_take_jobs/2, xal_parse_args_loop/2, xal_format_stats/4, xal_as_verify_lean/5, xal_run_extract_file/1, xa_cli_main/0]).

%% Count CPUs visible to this process, not the caller's OpenMP thread request. Fall back to serial if unknown.
% local
% !caps: (!fs-ro !exec !try)
% -spec xal_st_cpus() -> integer().
xal_st_cpus() ->
    case (not al_truthy(xal_executable_p("/usr/bin/nproc"))) of
        true -> 1;
        false ->
            Ex = sys_exec(["/bin/sh", "-c", "unset OMP_NUM_THREADS OMP_THREAD_LIMIT; exec /usr/bin/nproc"], ""),
            Raw = xal_trim_right(al_nth(1, Ex)),
            Nbytes = al_len(Raw),
            case ((al_car(Ex) =:= 0) andalso
                (Nbytes > 0) andalso
                (Nbytes =< 9) andalso
                al_truthy(xal_all_digits(Raw, 0, Nbytes))) of
                true ->
                    N = al_int(Raw),
                    case (N > 0) of
                        true -> N;
                        false -> 1
                    end;
                false -> 1
            end
    end.

%% Resolves Lean, selects serial or parallel self-test execution, and prints the summary banner with elapsed time.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_run_self_test_in(#{string() => any()}, string()) -> integer().
xal_run_self_test_in(Opts, TmpDir) ->
    T0 = sys_time_ns(),
    Explicit = al_map_get_or(Opts, "lean", nil),
    LeanBin = xal_resolve_lean(Explicit),
    case ((not (Explicit =:= nil orelse Explicit =:= [])) andalso
        (LeanBin =:= nil orelse LeanBin =:= [])) of
        true -> xal_err(("explicit --lean binary not found or not executable: " ++ al_str(Explicit)));
        false ->
            Cpus = case (LeanBin =:= nil orelse LeanBin =:= []) of
                true -> 1;
                false -> xal_st_cpus()
            end,
            Cap = case (Cpus >= 48) of
                true -> 16;
                false -> 8
            end,
            Njobs = xal_min2(Cpus, xal_min2(Cap, al_map_get_or(Opts, "jobs", 12))),
            Threads = xal_min2(3, al_wrap(al_div(xal_min2(24, Cpus), Njobs))),
            PreOk = case al_truthy(xal_st_prelude_opaque()) of
                true ->
                    case al_truthy(xal_st_t18c_lean_erasure()) of true -> xal_st_mv_boxing(); false -> nil end;
                false -> nil
            end,
            Res = case al_truthy(PreOk) of
                true -> xal_run_self_test_suites(LeanBin, TmpDir, Njobs, Threads);
                false -> al_cons(nil, 0)
            end,
            AsRes = case al_truthy(PreOk) of
                true -> xal_st_run_alien_s(LeanBin, TmpDir);
                false -> al_cons(nil, 0)
            end,
            AllOk = case al_truthy(al_car(Res)) of true -> al_car(AsRes); false -> nil end,
            Skips = al_wrap((al_cdr(Res) + al_cdr(AsRes))),
            Ms = xal_format_ms((sys_time_ns() - T0)),
            print(
                ("SELF-TEST " ++ case (not al_truthy(AllOk)) of
                    true -> "FAILED";
                    false -> case (Skips > 0) of
                        true -> ("PASSED WITH " ++ al_str(Skips) ++ " SKIPPED CHECKS (suite-level; lean not found; not counted as PASS)");
                        false -> "ALL PASSED"
                    end
                end ++ " in " ++ Ms ++ " ms")
            ),
            case al_truthy(AllOk) of
                true -> 0;
                false -> 1
            end
    end.

%% Creates a private `0700` temp directory via `mktemp -d`, runs the self-test under `xa-try`, and cleans up unconditionally.
% !caps: (!io !fs !exec !actors !try)
xal_run_self_test(Opts) ->
    Ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
            "_",
            "/tmp/alien-lean-test.XXXXXXXX"
        ],
        ""
    ),
    TmpDir = xal_trim_right(al_nth(1, Ex)),
    case ((not (al_car(Ex) =:= 0)) orelse (al_len(TmpDir) =:= 0)) of
        true -> xal_err("could not create private Lean self-test directory");
        false ->
            Result = al_try(fun() -> xal_run_self_test_in(Opts, TmpDir) end),
            Cleanup = sys_exec(["/usr/bin/rm", "-rf", "--", TmpDir], ""),
            case (not (al_car(Cleanup) =:= 0)) of
                true -> xal_err("could not remove private Lean self-test directory");
                false -> case (al_at(Result, 0) =:= ok) of
                    true -> al_at(Result, 1);
                    false -> xal_err(("Lean self-test failed: " ++ format_sexp(al_at(Result, 1))))
                end
            end
    end.

%% Prints the `alien-lean` CLI usage summary and flags to stdout and returns exit code 0.
% !caps: !io
xal_print_help() ->
    print("Alien -> Lean 4 Mechanized Pure AST & Typed Alien-S Extractor"),
    print(""),
    print("Usage: alien-lean [options]"),
    print("  --file <in.aln>                  Input source file to translate"),
    print("  --out <out.lean>                 Output Lean 4 file path (default: stdout)"),
    print("  --module <Name>                  Lean 4 namespace name (default: AlienExtracted / AlienSExtracted)"),
    print("  --roots <a,b,...>                Extract only these definitions and their callees"),
    print("  --emit-prelude                   Emit standalone shared prelude module"),
    print("  --import-prelude                 Import shared prelude instead of inlining it"),
    print("  --alien-s                        Extract Typed Alien-S (freestanding / runtime leaves)"),
    print("  --source <path[:defs]>           Repeatable Typed Alien-S source file or quoted-def spec"),
    print("  --quoted-def <d1,d2,...>         Repeatable quoted-def list for --alien-s --file"),
    print("  --standalone-leaves              Runtime-leaf mode (no struct-layout/call-leaf, >6 ABI words)"),
    print("  --prelude-module <Mod>           Custom prelude module name (requires --alien-s --import-prelude)"),
    print("  --mmio-model <trace|ram>         MMIO model for --alien-s (default: trace)"),
    print("  --isa-oracle <x86-64|aarch64>    Enable privileged ISA oracle for --alien-s"),
    print("  --model-unchecked-as-checked     Opt-in modeling of at-unchecked as checked Slice.load 1"),
    print("  --check                          Compare generated output byte-for-byte with existing --out"),
    print("  --verify-lean                    Verify emitted Lean 4 with lean -DwarningAsError=true"),
    print("  --lean <path>                    Explicit lean4 binary path for --self-test / --verify-lean"),
    print("  --jobs <N>                       Requested Lean workers for --self-test (1..16)"),
    print("  --stats                          Print stats line"),
    print("  --self-test                      Extract suite & verify live with Lean 4 kernel (0 sorry)"),
    print("  --help, -h                       Show this help message"),
    0.

%% Default to a wide-host worker request; execution applies the affinity and thread caps.
% -spec xal_default_opts() -> #{string() => any()}.
xal_default_opts() ->
    al_put(al_put(#{}, "module", "AlienExtracted"), "jobs", 12).

%% Consumes a required string argument following a CLI flag and resumes argument parsing.
% -spec xal_take_str(string(), xal_strlist(), #{string() => any()}, string()) -> xal_respair().
xal_take_str(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag));
        false -> xal_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, al_car(Rest)))
    end.

%% Consumes a repeatable string argument and appends it to list `key` in `opts`.
% local
% -spec xal_take_list(string(), xal_strlist(), #{string() => any()}, string()) -> xal_respair().
xal_take_list(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag));
        false ->
            Cur = al_map_get_or(Opts, Key, nil),
            xal_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, xal_append_fast(Cur, [al_car(Rest)])))
    end.

%% Tail-recursively parses an integer in 1..16 without BigInt allocation (fails closed as soon as acc > 16).
% local
% -spec xal_parse_jobs_loop(string(), integer(), integer(), integer()) -> integer() | nil.
xal_parse_jobs_loop(S, I, N, Acc) ->
    case (Acc > 16) of
        true -> nil;
        false -> case (I >= N) of
            true -> case (Acc >= 1) of
                true -> Acc;
                false -> nil
            end;
            false -> C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xal_parse_jobs_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + al_wrap((C - 48)))));
                false -> nil
            end
        end
    end.

%% Parses and bounds-checks the `--jobs` worker count string as an integer in `1..16`.
% -spec xal_parse_jobs_str(string()) -> integer() | nil.
xal_parse_jobs_str(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> xal_parse_jobs_loop(S, 0, N, 0)
    end.

%% Consumes and validates the `--jobs` flag value, returning exit code 2 on missing or out-of-range values.
% -spec xal_take_jobs(xal_strlist(), #{string() => any()}) -> xal_respair().
xal_take_jobs(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> [nil | al_cons("missing value for --jobs", 2)];
        false ->
            V = xal_parse_jobs_str(al_car(Rest)),
            case (V =:= nil orelse V =:= []) of
                true -> [nil | al_cons(("invalid --jobs value (expected integer 1..16): " ++ al_car(Rest)), 2)];
                false -> xal_parse_args_loop(al_cdr(Rest), al_put(Opts, "jobs", V))
            end
    end.

%% Tail-recursively parses `alien-lean` CLI flags into an options map or an error diagnostic.
% -spec xal_parse_args_loop(xal_strlist(), #{string() => any()}) -> xal_respair().
xal_parse_args_loop(Args, Opts) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Opts);
        false ->
            A = al_car(Args),
            Rest = al_cdr(Args),
            case ((A =:= "--help") orelse (A =:= "-h")) of
                true -> xal_parse_args_loop(Rest, al_put(Opts, "help", true));
                false -> case (A =:= "--file") of
                    true -> xal_take_str(A, Rest, Opts, "file");
                    false -> case (A =:= "--out") of
                        true -> xal_take_str(A, Rest, Opts, "out");
                        false -> case (A =:= "--module") of
                            true -> case (Rest =:= nil orelse Rest =:= []) of
                                true -> al_cons(nil, "missing value for --module");
                                false -> xal_parse_args_loop(al_cdr(Rest), al_put(al_put(Opts, "module", al_car(Rest)), "module-set", true))
                            end;
                            false -> case (A =:= "--roots") of
                                true -> xal_take_str(A, Rest, Opts, "roots");
                                false -> case (A =:= "--emit-prelude") of
                                    true -> xal_parse_args_loop(Rest, al_put(Opts, "emit-prelude", true));
                                    false -> case (A =:= "--import-prelude") of
                                        true -> xal_parse_args_loop(Rest, al_put(Opts, "import-prelude", true));
                                        false -> case (A =:= "--alien-s") of
                                            true -> xal_parse_args_loop(Rest, al_put(Opts, "alien-s", true));
                                            false -> case (A =:= "--source") of
                                                true -> xal_take_list(A, Rest, Opts, "sources");
                                                false -> case (A =:= "--quoted-def") of
                                                    true -> xal_take_list(A, Rest, Opts, "quoted-defs");
                                                    false -> case (A =:= "--standalone-leaves") of
                                                        true -> xal_parse_args_loop(Rest, al_put(Opts, "standalone-leaves", true));
                                                        false -> case (A =:= "--prelude-module") of
                                                            true -> xal_take_str(A, Rest, Opts, "prelude-module");
                                                            false -> case (A =:= "--mmio-model") of
                                                                true -> xal_take_str(A, Rest, Opts, "mmio-model");
                                                                false -> case (A =:= "--isa-oracle") of
                                                                    true -> xal_take_str(A, Rest, Opts, "isa-oracle");
                                                                    false -> case (A =:= "--model-unchecked-as-checked") of
                                                                        true -> xal_parse_args_loop(Rest, al_put(Opts, "model-unchecked", true));
                                                                        false -> case (A =:= "--check") of
                                                                            true -> xal_parse_args_loop(Rest, al_put(Opts, "check", true));
                                                                            false -> case (A =:= "--verify-lean") of
                                                                                true -> xal_parse_args_loop(Rest, al_put(Opts, "verify-lean", true));
                                                                                false -> case (A =:= "--lean") of
                                                                                    true -> xal_take_str(A, Rest, Opts, "lean");
                                                                                    false -> case (A =:= "--jobs") of
                                                                                        true -> xal_take_jobs(Rest, Opts);
                                                                                        false -> case (A =:= "--stats") of
                                                                                            true -> xal_parse_args_loop(Rest, al_put(Opts, "stats", true));
                                                                                            false -> case (A =:= "--self-test") of
                                                                                                true -> xal_parse_args_loop(Rest, al_put(Opts, "self-test", true));
                                                                                                false -> case (A =:= "--") of
                                                                                                    true -> case (Rest =:= nil orelse Rest =:= []) of
                                                                                                        true -> al_cons(true, Opts);
                                                                                                        false -> al_cons(nil, ("unexpected argument after --: " ++ al_car(Rest)))
                                                                                                    end;
                                                                                                    false -> al_cons(nil, ("unknown argument: " ++ A))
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

%% Formats the single-line `LEAN defuns=... pure_ok=... lean_lines=... ms=...` metrics output for `--stats`.
xal_format_stats(Dcnt, PureOk, Lcnt, Ms) ->
    ("LEAN defuns=" ++ al_str(Dcnt) ++ " pure_ok=" ++ case al_truthy(PureOk) of
    true -> "t";
    false -> "nil"
end ++ " lean_lines=" ++ al_str(Lcnt) ++ " ms=" ++ al_str(Ms)).

%% Splits a comma-separated CLI value into non-empty tokens.
% local
% -spec xal_split_commas(string(), integer(), integer(), list(string())) -> list(string()).
xal_split_commas(S, I, Start, Acc) ->
    case (I =:= al_len(S)) of
        true -> lists:reverse(case (I > Start) of
    true -> al_cons(al_sub(S, Start, I), Acc);
    false -> Acc
end);
        false -> case (al_at(S, I) =:= 44) of
            true -> xal_split_commas(
                S,
                al_wrap((I + 1)),
                al_wrap((I + 1)),
                case (I > Start) of
                    true -> al_cons(al_sub(S, Start, I), Acc);
                    false -> Acc
                end
            );
            false -> xal_split_commas(S, al_wrap((I + 1)), Start, Acc)
        end
    end.

%% Flattens repeatable `--quoted-def <d1,d2,...>` entries into an ordered list of names, failing on empty entries.
% local
% -spec xal_as_flatten_qdefs(list(string()), list(string())) -> xal_respair().
xal_as_flatten_qdefs(Raws, Acc) ->
    case (Raws =:= nil orelse Raws =:= []) of
        true -> al_cons(true, Acc);
        false ->
            Parts = xal_split_commas(al_car(Raws), 0, 0, nil),
            case (Parts =:= nil orelse Parts =:= []) of
                true -> al_cons(nil, "--quoted-def requires at least one definition name");
                false -> xal_as_flatten_qdefs(al_cdr(Raws), xal_append_fast(Acc, Parts))
            end
    end.

%% Finds the last occurrence of byte `b` in string `s`, or `-1` if absent.
% local
% -spec xal_as_rfind_byte(string(), integer(), integer()) -> integer().
xal_as_rfind_byte(S, I, B) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= B) of
            true -> I;
            false -> xal_as_rfind_byte(S, al_wrap((I - 1)), B)
        end
    end.

%% Parses one `--source <path>` or `--source <path>:<d1,d2,...>` spec into `(cons path qdef-list)`.
%% Colons inside directory components (before the last `/`) are preserved as part of the path.
% local
% -spec xal_as_parse_source_spec(string()) -> xal_respair().
xal_as_parse_source_spec(Spec) ->
    N = al_len(Spec),
    Col = xal_as_rfind_byte(Spec, al_wrap((N - 1)), 58),
    Sl = xal_as_rfind_byte(Spec, al_wrap((N - 1)), 47),
    case ((Col < 0) orelse (Col < Sl)) of
        true ->
            case (N =:= 0) of
                true -> al_cons(nil, "empty --source path");
                false -> [true | [Spec]]
            end;
        false ->
            P = al_sub(Spec, 0, Col),
            Ds = xal_split_commas(al_sub(Spec, al_wrap((Col + 1)), N), 0, 0, nil),
            case (al_len(P) =:= 0) of
                true -> al_cons(nil, ("empty path in --source " ++ Spec));
                false -> case (Ds =:= nil orelse Ds =:= []) of
                    true -> al_cons(nil, ("empty quoted-def list in --source " ++ Spec));
                    false -> [true | al_cons(P, Ds)]
                end
            end
    end.

%% Returns directory prefix of `path` (`"."` when `path` has no `/`).
% local
% -spec xal_as_dirname(string()) -> string().
xal_as_dirname(Path) ->
    Sl = xal_as_rfind_byte(Path, al_wrap((al_len(Path) - 1)), 47),
    case (Sl < 0) of
        true -> ".";
        false -> case (Sl =:= 0) of
            true -> "/";
            false -> al_sub(Path, 0, Sl)
        end
    end.

%% Loads and parses Typed Alien-S forms from one `(path . qdefs)` entry.
% local
% !caps: (!fs-ro !try)
% -spec xal_as_load_one_source(string(), list(string()), boolean()) -> xal_respair().
xal_as_load_one_source(Path, Qdefs, StandaloneP) ->
    case (not al_truthy(xal_regular_file_p(Path))) of
        true -> al_cons(nil, ("input file not found: " ++ Path));
        false ->
            Rd = xal_safe_read_file(Path),
            case al_null(al_car(Rd)) of
                true -> Rd;
                false ->
                    Pr = al_try_parse_lisp(al_cdr(Rd)),
                    case (not (al_at(Pr, 0) =:= ok)) of
                        true -> al_cons(nil, ("parse error in " ++ Path ++ ": " ++ al_str(al_at(Pr, 1))));
                        false -> case al_truthy(xal_ast_depth_exceeds_p([al_cons(al_at(Pr, 1), 0)], 2048)) of
                            true -> al_cons(nil, ("parse error in " ++ Path ++ ": AST nesting depth exceeds maximum (2048)"));
                            false -> case (Qdefs =:= nil orelse Qdefs =:= []) of
                                true -> al_cons(true, al_at(Pr, 1));
                                false -> xal_as_extract_quoted_defs(al_at(Pr, 1), Qdefs, StandaloneP)
                            end
                        end
                    end
            end
    end.

%% Loads all `--source` specs in CLI order and concatenates their extracted Typed Alien-S forms.
%% When a raw spec itself names an existing regular file (including a basename containing `:`), loads it whole.
% local
% !caps: (!fs-ro !try)
% -spec xal_as_load_sources(list(string()), boolean(), list(any())) -> xal_respair().
xal_as_load_sources(Specs, StandaloneP, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> al_cons(true, Acc);
        false ->
            Raw = al_car(Specs),
            xal_let_ok(
                (sp(
                    case ((al_len(Raw) > 0) andalso al_truthy(xal_regular_file_p(Raw))) of
                        true -> [true | [Raw]];
                        false -> xal_as_parse_source_spec(Raw)
                    end
                ))(fs(xal_as_load_one_source(al_car(sp), al_cdr(sp), StandaloneP))),
                xal_as_load_sources(al_cdr(Specs), StandaloneP, xal_append_fast(Acc, fs))
            )
    end.

%% Verifies emitted Alien-S Lean source with `lean -DwarningAsError=true` in an isolated private `0700` tmpdir.
% local
% !caps: (!fs !exec !try)
% -spec xal_as_verify_in_tmp(string(), string(), string(), string(), boolean(), string(), string() | nil) -> xal_respair().
xal_as_verify_in_tmp(LeanBin, TmpDir, ModName, Src, ImportPre, PreMod, OutPath) ->
    PreOk = case (not al_truthy(ImportPre)) of
        true -> al_cons(true, true);
        false ->
            PreLean = (TmpDir ++ "/" ++ PreMod ++ ".lean"),
            PreOlean = (TmpDir ++ "/" ++ PreMod ++ ".olean"),
            PreSrc = case (PreMod =:= "AlienSModel") of
                true -> al_cons(true, xal_as_emit_prelude_standalone("AlienSModel"));
                false ->
                    Dir = case (OutPath =:= nil orelse OutPath =:= []) of
                        true -> ".";
                        false -> xal_as_dirname(OutPath)
                    end,
                    Cand = (Dir ++ "/" ++ PreMod ++ ".lean"),
                    case al_truthy(xal_regular_file_p(Cand)) of
                        true -> xal_safe_read_file(Cand);
                        false -> al_cons(nil, ("--verify-lean: custom prelude not found at " ++ Cand))
                    end
            end,
            case al_null(al_car(PreSrc)) of
                true -> PreSrc;
                false ->
                    _W = write_file(PreLean, al_cdr(PreSrc)),
                    Ex = xal_as_run_lean_strict(LeanBin, TmpDir, PreLean, nil, PreOlean),
                    case ((al_nth(0, Ex) =:= 0) andalso al_truthy(xal_regular_file_p(PreOlean))) of
                        true -> al_cons(true, true);
                        false -> al_cons(nil, ("prelude verification failed (rc=" ++ al_str(al_nth(0, Ex)) ++ "): " ++ al_nth(1, Ex) ++ al_nth(2, Ex)))
                    end
            end
    end,
    case al_null(al_car(PreOk)) of
        true -> PreOk;
        false ->
            Target = (TmpDir ++ "/" ++ ModName ++ ".lean"),
            _Wt = write_file(Target, Src),
            Ex_1 = xal_as_run_lean_strict(LeanBin, TmpDir, Target, ImportPre, nil),
            Rc = al_nth(0, Ex_1),
            Out = al_nth(1, Ex_1),
            Err = al_nth(2, Ex_1),
            case (not (Rc =:= 0)) of
                true -> al_cons(nil, ("Lean verification failed (rc=" ++ al_str(Rc) ++ "):\n" ++ Out ++ Err));
                false -> case (not al_truthy(xal_st_no_sorry_ax_p(Out, Err))) of
                    true -> al_cons(nil, "Lean verification failed: sorryAx detected");
                    false -> al_cons(true, true)
                end
            end
    end.

%% Allocates a private `0700` temp directory, runs strict Lean 4 verification, and removes the temp directory unconditionally.
% !caps: (!fs !exec !try)
% -spec xal_as_verify_lean(#{string() => any()}, string(), string(), boolean(), string()) -> xal_respair().
xal_as_verify_lean(Opts, ModName, Src, ImportPre, PreMod) ->
    Explicit = al_map_get_or(Opts, "lean", nil),
    LeanBin = xal_resolve_lean(Explicit),
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true ->
            case (not (Explicit =:= nil orelse Explicit =:= [])) of
                true -> al_cons(nil, ("explicit --lean binary not found or not executable: " ++ al_str(Explicit)));
                false -> al_cons(nil, "--verify-lean requires a lean binary (pass --lean <path> or install ~/.local/bin/lean)")
            end;
        false ->
            Ex = sys_exec(
                [
                    "/bin/sh",
                    "-c",
                    "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
                    "_",
                    "/tmp/alien-s-verify.XXXXXXXX"
                ],
                ""
            ),
            TmpDir = xal_trim_right(al_nth(1, Ex)),
            case ((not (al_car(Ex) =:= 0)) orelse (al_len(TmpDir) =:= 0)) of
                true -> al_cons(nil, "could not create private --verify-lean temp directory");
                false ->
                    Res = al_try(fun() -> xal_as_verify_in_tmp(
        LeanBin,
        TmpDir,
        ModName,
        Src,
        ImportPre,
        PreMod,
        al_map_get_or(Opts, "out", nil)
    ) end),
                    Clean = sys_exec(["/usr/bin/rm", "-rf", "--", TmpDir], ""),
                    case (not (al_car(Clean) =:= 0)) of
                        true -> al_cons(nil, "could not remove private --verify-lean temp directory");
                        false -> case (al_at(Res, 0) =:= ok) of
                            true -> al_at(Res, 1);
                            false -> al_cons(nil, ("--verify-lean failed: " ++ format_sexp(al_at(Res, 1))))
                        end
                    end
            end
    end.

%% Finalizes `--alien-s` output: runs `--verify-lean` and `--check` or writes `--out`/stdout and optional `--stats`.
% local
% !caps: (!io !fs !exec !try)
% -spec xal_as_finish_output(#{string() => any()}, string(), string(), boolean(), string(), list() | nil, integer()) -> integer().
xal_as_finish_output(Opts, ModName, Res, ImportPre, PreMod, Stats, T0) ->
    OutPath = al_map_get_or(Opts, "out", nil),
    CheckP = al_map_get_or(Opts, "check", nil),
    VerifyP = al_map_get_or(Opts, "verify-lean", nil),
    WantStats = al_map_get_or(Opts, "stats", nil),
    Vres = case al_truthy(VerifyP) of
        true -> xal_as_verify_lean(Opts, ModName, Res, ImportPre, PreMod);
        false -> al_cons(true, true)
    end,
    case al_null(al_car(Vres)) of
        true -> xal_err(al_cdr(Vres));
        false -> case al_truthy(CheckP) of
            true -> case (OutPath =:= nil orelse OutPath =:= []) of
                true -> xal_err("--check requires --out <existing.lean>");
                false -> case (not al_truthy(xal_regular_file_p(OutPath))) of
                    true -> xal_err(("--check target not found: " ++ OutPath));
                    false -> Rd = xal_safe_read_file(OutPath),
                    case al_null(al_car(Rd)) of
                        true -> xal_err(al_cdr(Rd));
                        false -> case (not (al_cdr(Rd) =:= Res)) of
                            true -> xal_err(("--check drift detected: " ++ OutPath ++ " differs from freshly extracted Lean 4"));
                            false -> 0
                        end
                    end
                end
            end;
            false -> StLine = case (Stats =:= nil orelse Stats =:= []) of
                true -> ("ALIEN-S prelude=1 lines=" ++ al_str(xal_count_lines(Res)) ++ " ms=" ++ al_str(xal_ms_since(T0)));
                false -> ("ALIEN-S structs=" ++ al_str(al_at(Stats, 0)) ++ " leaves=" ++ al_str(al_at(Stats, 1)) ++ " isr_leaves=" ++ al_str(al_at(Stats, 2)) ++ " priv_leaves=" ++ al_str(al_at(Stats, 3)) ++ " lines=" ++ al_str(al_at(Stats, 4)) ++ " ms=" ++ al_str(xal_ms_since(T0)))
            end,
            Inputs = begin
                F = al_map_get_or(Opts, "file", nil),
                Srcs = xal_source_paths(al_map_get_or(Opts, "sources", nil), nil),
                case (F =:= nil orelse F =:= []) of
                    true -> Srcs;
                    false -> al_cons(F, Srcs)
                end
            end,
            case (not (OutPath =:= nil orelse OutPath =:= [])) of
                true ->
                    Werr = xal_safe_write_out(OutPath, Res, Inputs),
                    case (not (Werr =:= nil orelse Werr =:= [])) of
                        true -> xal_err(Werr);
                        false ->
                            case al_truthy(WantStats) of
                                true -> print(StLine);
                                false -> nil
                            end,
                            0
                    end;
                false ->
                    xal_write_stdout(Res),
                    case al_truthy(WantStats) of
                        true -> xal_write_stderr((StLine ++ "\n"));
                        false -> nil
                    end,
                    0
            end
        end
    end.

%% Validates `--alien-s` CLI options and dispatches prelude emission or Typed Alien-S module extraction.
% local
% !caps: (!io !fs !exec !try)
% -spec xal_run_alien_s(#{string() => any()}) -> integer().
xal_run_alien_s(Opts) ->
    T0 = sys_time_ns(),
    EmitPre = al_map_get_or(Opts, "emit-prelude", nil),
    ImportPre = al_map_get_or(Opts, "import-prelude", nil),
    PreModRaw = al_map_get_or(Opts, "prelude-module", nil),
    PreMod = case (PreModRaw =:= nil orelse PreModRaw =:= []) of
        true -> "AlienSModel";
        false -> PreModRaw
    end,
    ModName = case al_truthy(al_map_get_or(Opts, "module-set", nil)) of
        true -> al_map_get_or(Opts, "module", "AlienSExtracted");
        false -> case al_truthy(EmitPre) of
            true -> "AlienSModel";
            false -> "AlienSExtracted"
        end
    end,
    MmioModel = al_map_get_or(Opts, "mmio-model", "trace"),
    IsaOracle = al_map_get_or(Opts, "isa-oracle", nil),
    InFile = al_map_get_or(Opts, "file", nil),
    Sources = al_map_get_or(Opts, "sources", nil),
    QdefsRaw = al_map_get_or(Opts, "quoted-defs", nil),
    StandaloneP = al_map_get_or(Opts, "standalone-leaves", nil),
    ExplicitLean = al_map_get_or(Opts, "lean", nil),
    case ((not (ExplicitLean =:= nil orelse ExplicitLean =:= [])) andalso
        al_null(xal_resolve_lean(ExplicitLean))) of
        true -> xal_err(("explicit --lean binary not found or not executable: " ++ al_str(ExplicitLean)));
        false -> case (not al_truthy(xal_as_valid_lean_mod_p(ModName))) of
            true -> xal_err(("invalid Lean --module name: " ++ ModName));
            false -> case ((not (PreModRaw =:= nil orelse PreModRaw =:= [])) andalso (not al_truthy(ImportPre))) of
                true -> xal_err("--prelude-module requires --import-prelude");
                false -> case (not al_truthy(xal_as_valid_lean_seg_p(PreMod))) of
                    true -> xal_err(("invalid --prelude-module name (single non-keyword identifier required): " ++ PreMod));
                    false -> case (not ((MmioModel =:= "trace") orelse (MmioModel =:= "ram"))) of
                        true -> xal_err(("invalid --mmio-model (expected trace or ram): " ++ MmioModel));
                        false -> case ((not (IsaOracle =:= nil orelse IsaOracle =:= [])) andalso
                            (not ((IsaOracle =:= "x86-64") orelse (IsaOracle =:= "aarch64")))) of
                            true -> xal_err(("invalid --isa-oracle (expected x86-64 or aarch64): " ++ IsaOracle));
                            false -> case al_truthy(EmitPre) of
                                true -> case ((not (InFile =:= nil orelse InFile =:= [])) orelse
                                    (not (Sources =:= nil orelse Sources =:= [])) orelse
                                    al_truthy(ImportPre)) of
                                    true -> xal_err("--emit-prelude cannot be combined with --file, --source, or --import-prelude");
                                    false -> xal_as_finish_output(Opts, ModName, xal_as_emit_prelude_standalone(ModName), nil, PreMod, nil, T0)
                                end;
                                false -> case ((not (InFile =:= nil orelse InFile =:= [])) andalso
                                    (not (Sources =:= nil orelse Sources =:= []))) of
                                    true -> xal_err("--file and --source are mutually exclusive");
                                    false -> case ((not (Sources =:= nil orelse Sources =:= [])) andalso
                                        (not (QdefsRaw =:= nil orelse QdefsRaw =:= []))) of
                                        true -> xal_err("--quoted-def cannot be combined with --source (use --source <path>:<d1,d2>)");
                                        false -> case ((InFile =:= nil orelse InFile =:= []) andalso (Sources =:= nil orelse Sources =:= [])) of
                                            true -> xal_err("--alien-s requires --file <in.aln>, --source <path[:defs]>, or --emit-prelude");
                                            false -> RootsS = al_map_get_or(Opts, "roots", nil),
                                            Roots = case (RootsS =:= nil orelse RootsS =:= []) of
                                                true -> nil;
                                                false -> xal_split_commas(RootsS, 0, 0, nil)
                                            end,
                                            case ((not (RootsS =:= nil orelse RootsS =:= [])) andalso (Roots =:= nil orelse Roots =:= [])) of
                                                true -> xal_err("--roots needs at least one name");
                                                false ->
                                                    FormsRes = case (not (Sources =:= nil orelse Sources =:= [])) of
                                                        true -> xal_as_load_sources(Sources, StandaloneP, nil);
                                                        false -> case (QdefsRaw =:= nil orelse QdefsRaw =:= []) of
                                                            true -> xal_as_load_one_source(InFile, nil, StandaloneP);
                                                            false -> Qf = xal_as_flatten_qdefs(QdefsRaw, nil),
                                                            case al_null(al_car(Qf)) of
                                                                true -> Qf;
                                                                false -> xal_as_load_one_source(InFile, al_cdr(Qf), StandaloneP)
                                                            end
                                                        end
                                                    end,
                                                    case al_null(al_car(FormsRes)) of
                                                        true -> xal_err(al_cdr(FormsRes));
                                                        false ->
                                                            Cfg = al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(#{}, "module", ModName), "import-prelude", ImportPre), "prelude-module", PreMod), "mmio-model", MmioModel), "isa-oracle", IsaOracle), "standalone-leaves", StandaloneP), "model-unchecked", al_map_get_or(Opts, "model-unchecked", nil)), "roots", Roots),
                                                            Ares = xal_as_analyze_module(al_cdr(FormsRes), Cfg),
                                                            case al_null(al_car(Ares)) of
                                                                true -> xal_err(al_cdr(Ares));
                                                                false ->
                                                                    Em = xal_as_emit_module(al_cdr(Ares), Cfg),
                                                                    xal_as_finish_output(Opts, ModName, al_at(Em, 0), ImportPre, PreMod, al_at(Em, 1), T0)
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

%% Parses for `--roots` slicing: depth and f64 checks run now, the non-UTF-8 check after pruning (xal-roots-prune).
% local
% -spec xal_parse_lisp_for_roots(string()) -> xal_respair().
xal_parse_lisp_for_roots(Src) ->
    R = al_try_parse_lisp(Src),
    case (not (al_at(R, 0) =:= ok)) of
        true -> al_cons(nil, ("parse error: " ++ al_str(al_at(R, 1))));
        false -> case al_truthy(xal_ast_depth_exceeds_p([al_cons(al_at(R, 1), 0)], 2048)) of
            true -> al_cons(nil, "AST nesting depth exceeds maximum (2048)");
            false -> case al_truthy(xal_has_f64_p([al_at(R, 1)])) of
                true -> al_cons(nil, "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)");
                false -> al_cons(true, al_at(R, 1))
            end
        end
    end.

%% Returns an error message when `--self-test` is combined with extraction or `--alien-s` options (only `--lean` and `--jobs` are allowed).
% local
% -spec xal_check_self_test_conflicts(#{string() => any()}) -> string() | nil.
xal_check_self_test_conflicts(Opts) ->
    case (al_truthy(al_map_get_or(Opts, "file", nil)) orelse
        al_truthy(al_map_get_or(Opts, "out", nil)) orelse
        al_truthy(al_map_get_or(Opts, "module-set", nil)) orelse
        al_truthy(al_map_get_or(Opts, "roots", nil)) orelse
        al_truthy(al_map_get_or(Opts, "emit-prelude", nil)) orelse
        al_truthy(al_map_get_or(Opts, "import-prelude", nil)) orelse
        al_truthy(al_map_get_or(Opts, "alien-s", nil)) orelse
        al_truthy(al_map_get_or(Opts, "stats", nil)) orelse
        al_truthy(xal_check_no_alien_s_flags(Opts))) of
        true -> "--self-test cannot be combined with extraction options (only --lean and --jobs are allowed)";
        false -> nil
    end.

%% Returns an error message if any `--alien-s`-only option was passed without `--alien-s`.
% local
% -spec xal_check_no_alien_s_flags(#{string() => any()}) -> string() | nil.
xal_check_no_alien_s_flags(Opts) ->
    case (not al_null(al_map_get_or(Opts, "sources", nil))) of
        true -> "--source requires --alien-s";
        false -> case (not al_null(al_map_get_or(Opts, "quoted-defs", nil))) of
            true -> "--quoted-def requires --alien-s";
            false -> case al_truthy(al_map_get_or(Opts, "standalone-leaves", nil)) of
                true -> "--standalone-leaves requires --alien-s";
                false -> case (not al_null(al_map_get_or(Opts, "prelude-module", nil))) of
                    true -> "--prelude-module requires --alien-s";
                    false -> case (not al_null(al_map_get_or(Opts, "mmio-model", nil))) of
                        true -> "--mmio-model requires --alien-s";
                        false -> case (not al_null(al_map_get_or(Opts, "isa-oracle", nil))) of
                            true -> "--isa-oracle requires --alien-s";
                            false -> case al_truthy(al_map_get_or(Opts, "model-unchecked", nil)) of
                                true -> "--model-unchecked-as-checked requires --alien-s";
                                false -> case al_truthy(al_map_get_or(Opts, "check", nil)) of
                                    true -> "--check requires --alien-s";
                                    false -> case al_truthy(al_map_get_or(Opts, "verify-lean", nil)) of
                                        true -> "--verify-lean requires --alien-s";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Return true when `p` contains ASCII control bytes unsafe in file paths.
% local
% -spec xal_path_bad_ctrl_p(string(), integer(), integer()) -> boolean().
xal_path_bad_ctrl_p(P, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            C = al_at(P, I),
            ((C < 32) orelse (C =:= 127))
        end) of
            true -> true;
            false -> xal_path_bad_ctrl_p(P, al_wrap((I + 1)), N)
        end
    end.

%% Strip trailing slashes from a path while preserving `"/"`.
% local
% -spec xal_strip_slashes(string(), integer()) -> string().
xal_strip_slashes(P, N) ->
    case ((N > 1) andalso (al_at(P, al_wrap((N - 1))) =:= 47)) of
        true -> xal_strip_slashes(P, al_wrap((N - 1)));
        false -> al_sub(P, 0, N)
    end.

%% Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
% local
% !caps: (!fs-ro !try)
% -spec xal_out_symlink_hit_loop(string(), integer(), integer()) -> any().
xal_out_symlink_hit_loop(P, I, N) ->
    case (I > N) of
        true -> nil;
        false -> case ((I < N) andalso (not (al_at(P, I) =:= 47))) of
            true -> xal_out_symlink_hit_loop(P, al_wrap((I + 1)), N);
            false -> Pfx = al_sub(P, 0, I),
            case ((al_len(Pfx) =:= 0) orelse (Pfx =:= ".") orelse (Pfx =:= "..")) of
                true -> xal_out_symlink_hit_loop(P, al_wrap((I + 1)), N);
                false ->
                    Lr = al_try(fun() -> sys_lstat(Pfx) end),
                    St = case ((is_tuple(Lr) andalso element(1, Lr) =:= al_vec) andalso (al_at(Lr, 0) =:= ok)) of
                        true -> al_at(Lr, 1);
                        false -> nil
                    end,
                    case ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 40960)) of
                        true -> Pfx;
                        false -> xal_out_symlink_hit_loop(P, al_wrap((I + 1)), N)
                    end
            end
        end
    end.

%% Return true when two existing paths refer to the same file (via fast stat pre-filter plus `-ef`).
% local
% !caps: (!fs-ro !exec !try)
% -spec xal_same_file_p(string(), string()) -> boolean().
xal_same_file_p(A, B) ->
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

%% Check whether `out-path` aliases any input path in `inputs`.
% local
% !caps: (!fs-ro !exec !try)
% -spec xal_aliases_any_p(string(), any()) -> boolean().
xal_aliases_any_p(OutPath, Inputs) ->
    case (Inputs =:= nil orelse Inputs =:= []) of
        true -> nil;
        false -> case (is_list(al_car(Inputs)) andalso al_truthy(xal_same_file_p(OutPath, al_car(Inputs)))) of
            true -> true;
            false -> xal_aliases_any_p(OutPath, al_cdr(Inputs))
        end
    end.

%% Validate `--out` against control bytes, symlinks, input aliasing, directories, and non-regular files (e.g. FIFOs); return error string or nil.
% local
% !caps: (!fs-ro !exec !try)
xal_validate_out_path(OutPath, Inputs) ->
    case (OutPath =:= nil orelse OutPath =:= []) of
        true -> nil;
        false -> case ((al_len(OutPath) =:= 0) orelse al_truthy(xal_path_bad_ctrl_p(OutPath, 0, al_len(OutPath)))) of
            true -> ("invalid --out path: " ++ OutPath);
            false -> P = xal_strip_slashes(OutPath, al_len(OutPath)),
            Shit = xal_out_symlink_hit_loop(
                P,
                case ((al_len(P) > 0) andalso (al_at(P, 0) =:= 47)) of
                    true -> 1;
                    false -> 0
                end,
                al_len(P)
            ),
            case (not (Shit =:= nil orelse Shit =:= [])) of
                true -> ("Security error: refusing symlinked --out path: " ++ Shit);
                false -> case al_truthy(xal_aliases_any_p(OutPath, Inputs)) of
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

%% Extract path portion from `--source <path[:defs]>` entries for output alias checking (matching `xal-as-parse-source-spec`).
% local
xal_source_paths(Srcs, Acc) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Srcs),
            N = al_len(S),
            C = xal_as_rfind_byte(S, al_wrap((N - 1)), 58),
            Sl = xal_as_rfind_byte(S, al_wrap((N - 1)), 47),
            P = case ((C > 0) andalso (C > Sl)) of
                true -> al_sub(S, 0, C);
                false -> S
            end,
            xal_source_paths(al_cdr(Srcs), [P | al_cons(S, Acc)])
    end.

%% Write `text` to `out-path` after validating safety, returning nil on success or an error message string.
% local
% !caps: (!fs !fs-ro !exec !try)
% -spec xal_safe_write_out(string(), string(), any()) -> any().
xal_safe_write_out(OutPath, Text, Inputs) ->
    Oerr = xal_validate_out_path(OutPath, Inputs),
    case (not (Oerr =:= nil orelse Oerr =:= [])) of
        true -> Oerr;
        false ->
            Wr = al_try(fun() -> write_file(OutPath, Text) end),
            case ((is_tuple(Wr) andalso element(1, Wr) =:= al_vec) andalso (al_at(Wr, 0) =:= ok)) of
                true -> nil;
                false -> ("cannot write output file: " ++ OutPath)
            end
    end.

%% Read `path` under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`.
% local
% !caps: (!fs-ro !try)
% -spec xal_safe_read_file(string()) -> any().
xal_safe_read_file(Path) ->
    Rd = al_try(fun() -> read_file(Path) end),
    case ((is_tuple(Rd) andalso element(1, Rd) =:= al_vec) andalso (al_at(Rd, 0) =:= ok)) of
        true -> al_cons(true, al_at(Rd, 1));
        false -> al_cons(nil, ("cannot read file: " ++ Path))
    end.

%% Reads an Alien source file, extracts it to Lean 4, writes to `--out` or stdout, and optionally prints stats.
% !caps: (!io !fs !exec !try)
% -spec xal_run_extract_file(#{string() => any()}) -> integer().
xal_run_extract_file(Opts) ->
    InPath = al_map_get_or(Opts, "file", nil),
    OutPath = al_map_get_or(Opts, "out", nil),
    Oerr = case (InPath =:= nil orelse InPath =:= []) of
        true -> nil;
        false -> xal_validate_out_path(OutPath, [InPath])
    end,
    case (InPath =:= nil orelse InPath =:= []) of
        true -> xal_err("missing --file <in.aln> (or pass --self-test / --help)");
        false -> case (not al_truthy(xal_regular_file_p(InPath))) of
            true -> xal_err(("input file not found: " ++ InPath));
            false -> case (not (Oerr =:= nil orelse Oerr =:= [])) of
                true -> xal_err(Oerr);
                false -> T0 = sys_time_ns(),
                RootsS = al_map_get_or(Opts, "roots", nil),
                Roots = case (RootsS =:= nil orelse RootsS =:= []) of
                    true -> nil;
                    false -> xal_split_commas(RootsS, 0, 0, nil)
                end,
                Rd = xal_safe_read_file(InPath),
                case al_null(al_car(Rd)) of
                    true -> xal_err(al_cdr(Rd));
                    false ->
                        Src = al_cdr(Rd),
                        Pres = case ((not (RootsS =:= nil orelse RootsS =:= [])) andalso (Roots =:= nil orelse Roots =:= [])) of
                            true -> al_cons(nil, "--roots needs at least one name");
                            false -> case (Roots =:= nil orelse Roots =:= []) of
                                true -> xal_parse_lisp_guarded(Src);
                                false -> xal_parse_lisp_for_roots(Src)
                            end
                        end,
                        case al_null(al_car(Pres)) of
                            true -> xal_err(("parse error in " ++ InPath ++ ": " ++ al_cdr(Pres)));
                            false ->
                                ModName = al_map_get_or(Opts, "module", "AlienExtracted"),
                                WantStats = al_map_get_or(Opts, "stats", nil),
                                case (not al_truthy(xal_as_valid_lean_mod_p(ModName))) of
                                    true -> xal_err(("invalid Lean --module name: " ++ ModName));
                                    false ->
                                        {values, Ok, Res, Dcnt, Lcnt} = xal_translate_program_roots(
                                            xal_t18c_lean_erase_forms(al_cdr(Pres), nil),
                                            ModName,
                                            case al_truthy(maps:get("import-prelude", Opts, nil)) of
                                                true -> open;
                                                false -> nil
                                            end,
                                            Roots
                                        ),
                                        case (Ok =:= nil orelse Ok =:= []) of
                                            true -> xal_err(Res);
                                            false ->
                                                Ms = xal_ms_since(T0),
                                                StLine = xal_format_stats(Dcnt, true, Lcnt, Ms),
                                                case (not (OutPath =:= nil orelse OutPath =:= [])) of
                                                    true ->
                                                        Werr = xal_safe_write_out(OutPath, Res, [InPath]),
                                                        case (not (Werr =:= nil orelse Werr =:= [])) of
                                                            true -> xal_err(Werr);
                                                            false ->
                                                                case al_truthy(WantStats) of
                                                                    true -> print(StLine);
                                                                    false -> nil
                                                                end,
                                                                0
                                                        end;
                                                    false ->
                                                        xal_write_stdout(Res),
                                                        case al_truthy(WantStats) of
                                                            true -> xal_write_stderr((StLine ++ "\n"));
                                                            false -> nil
                                                        end,
                                                        0
                                                end
                                        end
                                end
                        end
                end
            end
        end
    end.

%% Emits the standalone shared AlienPrelude.lean module to `--out` or stdout.
% local
% !caps: (!io !fs !exec !try)
% -spec xal_run_emit_prelude(#{string() => any()}) -> integer().
xal_run_emit_prelude(Opts) ->
    OutPath = al_map_get_or(Opts, "out", nil),
    Res = xal_emit_prelude_standalone(),
    case (not (OutPath =:= nil orelse OutPath =:= [])) of
        true ->
            Werr = xal_safe_write_out(OutPath, Res, nil),
            case (not (Werr =:= nil orelse Werr =:= [])) of
                true -> xal_err(Werr);
                false -> 0
            end;
        false ->
            xal_write_stdout(Res),
            0
    end.

%% Exported `alien-lean` CLI entrypoint dispatching `--help`, `--self-test`, `--alien-s`, `--emit-prelude`, and file extraction.
% !caps: (!io !fs !exec !actors !try)
xa_cli_main() ->
    Argv = sys_argv(),
    Args = case (Argv =:= nil orelse Argv =:= []) of
        true -> nil;
        false -> al_cdr(Argv)
    end,
    case (Args =:= nil orelse Args =:= []) of
        true -> xal_err("no arguments given (use --help for usage)");
        false ->
            Pres = xal_parse_args_loop(Args, xal_default_opts()),
            case al_null(al_car(Pres)) of
                true ->
                    case al_pairp(al_cdr(Pres)) of
                        true -> xal_err_code(al_car(al_cdr(Pres)), al_cdr(al_cdr(Pres)));
                        false -> xal_err(al_cdr(Pres))
                    end;
                false ->
                    Opts = al_cdr(Pres),
                    case al_truthy(maps:get("help", Opts, nil)) of
                        true -> xal_print_help();
                        false -> case al_truthy(maps:get("self-test", Opts, nil)) of
                            true -> Serr = xal_check_self_test_conflicts(Opts),
                            case (not (Serr =:= nil orelse Serr =:= [])) of
                                true -> xal_err(Serr);
                                false -> xal_run_self_test(Opts)
                            end;
                            false -> case al_truthy(maps:get("alien-s", Opts, nil)) of
                                true -> xal_run_alien_s(Opts);
                                false -> Bad = xal_check_no_alien_s_flags(Opts),
                                case (not (Bad =:= nil orelse Bad =:= [])) of
                                    true -> xal_err(Bad);
                                    false -> case al_truthy(maps:get("emit-prelude", Opts, nil)) of
                                        true -> xal_run_emit_prelude(Opts);
                                        false -> xal_run_extract_file(Opts)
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

