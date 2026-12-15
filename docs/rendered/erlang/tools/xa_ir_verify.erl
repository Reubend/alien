% [Alien pure view (erlang) | 40 fns, 0 structs | 18 effectful]
% effects: sys-exec=1
-module(alien_mod).
-export([xav_self_test_usage/0, xav_print_help/0, xav_last_slash/2, xav_self_dir/0, xav_default_path/2, xav_fill_defaults/1, xav_default_cfg/0, xav_parse_pos_int_loop/4, xav_parse_target_triple/1, xav_parse_args_loop/2, xav_finish/4, xav_sym_name/1, xav_mod_names/3, xav_names_missing_p/2, xav_file_imports_p/1, xav_sibling_cli/1, xav_lib_dir/1, xav_resolve_file_cfg/2, xav_file_label/1, xav_run_file_mode/3, xav_run_file_modes/3, xav_run_ct_mode/2, xav_dump_root_isa_kind/1, xav_verify_dump_form_bound_rt/4, xav_verify_air_file_bound_rt/4, xa_cli_main/0]).

%% The --self-test usage line, counted from the live suites so it cannot drift: AIR/M4b targets, -O2 AIR targets,
%% the AIR regress jobs (each xav-air-reg3-tags source air/m4b/-O2, plus reg_gql and reg_tailfall air/m4b), AIR
%% negatives (including the 2 extra trailing-form and handler-omit checks), gcd units and stub-hoist pass units.
% -spec xav_self_test_usage() -> string().
xav_self_test_usage() ->
    ("  --self-test         Run AIR/MIR (" ++ al_str(xav_list_len(xav_air_self_test_targets())) ++ "x2+" ++ al_str(xav_list_len(xav_air_o2_self_test_targets())) ++ "xO2 + " ++ al_str(al_wrap((al_wrap((3 * xav_list_len(xav_air_reg3_tags()))) + 4))) ++ " regress + " ++ al_str(al_wrap((xav_list_len(xav_air_negative_tests()) + 2))) ++ " neg), " ++ al_str(xav_list_len(xav_gcd_unit_cases())) ++ " gcd + " ++ al_str(xav_list_len(xav_sh_unit_cases())) ++ " stub-hoist + " ++ al_str(xav_list_len(xcl_unit_cases())) ++ " ct-leaf units & encoder cross-check").

%% Print CLI usage and option descriptions for alien-ir-verify.
% !caps: !io
xav_print_help() ->
    print("Alien Pure Native AIR/MIR CFG Verifier & 0..179 (177-Opcode) Encoder Cross-Checker"),
    print(""),
    print("Usage: alien-ir-verify [options]"),
    print("  --file <aln>        Dump & verify AIR-H/AIR-L CFG/SSA/P1 and x86-64/AArch64 MIR at -O1 and -O2"),
    print("  --lib-dir <dir>     Library modules of a --file importing modules it does not define (flattened by the"),
    print("                      sibling alien CLI, modules beside the file first; default: the lib/ beside this tool)"),
    print("  --arch <arch>       Target architecture for --file / --air-file: x86-64 (default) or aarch64"),
    print("  --target <triple>   Target triple: hosted (x86_64-linux, x86-64-linux, aarch64-linux) or freestanding"),
    print("                      (x86-64-none, x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf,"),
    print("                       aarch64-none, arm64-none, aarch64-unknown-none, aarch64-none-elf)"),
    print("  --air-file <dump>   Directly verify a dumped AIR, x86-64 MIR, or AArch64 MIR S-expression file"),
    print("  --verify-elf-mir <elf>  Bind a closed packed x86-64 ELF to --air-file <mir> under strict MIR policy"),
    print("  --strict-unpriv     Enforce Tier B capability-free MIR policy (reject FFI, JIT, I/O, and effectful closures)"),
    print("  --allow-priv-isa    With --strict-unpriv: permit only the narrow Typed Alien-S l.isa MIR lowering matrix"),
    print("  --check-encoder     Run exhaustive opcode size + ELF64 vs GAS cross-check"),
    print("  --ct-check <fn>:<i,j,...>"),
    print("                      Two-level constant-time taint check of <fn> with secret parameters i,j,... over"),
    print("                      AIR-L (Level A) and post-RA x86-64 or AArch64 (--arch aarch64) MIR (Level B) of --file"),
    print("                      (-O1 and -O2) or --air-file (an xa-air-a64-mir-dump selects the AArch64 model)"),
    print("                      Repeatable; one value may also list several specs (a:0s,1s,b:0x). Each report shows"),
    print("                      ISA, -O level, function, secret parameters and, per violation, its class and a fix hint;"),
    print("                      the exit code is nonzero on any violation, so one line can gate CI"),
    print("  --ct-check-all      With --file: check every def whose ;; docblock has a ';; ct-check: <i,j,...>' line"),
    print("                      (a ';; ct-declassify' docblock line declassifies that def)"),
    print("  --ct-declassify <fn> Allow secret branches in <fn> that only select its returned value (repeatable)"),
    print("  --ct-level <a|b|both> Restrict --ct-check to one level (default: both)"),
    print("  --ct-leaf <elf>     Decode and audit the machine code of every hand-emitted crypto leaf symbol of a -g"),
    print("                      x86-64 or AArch64 ELF: allowlisted opcodes, no secret branches or addresses, wiped"),
    print("                      vector registers and stack frame at every ret"),
    print("  --ct-leaf-hex <hex> Audit a raw instruction stream for --arch (default x86-64)"),
    print("  --leaf <sym>        With --ct-leaf: audit exactly these symbols (repeatable, each must exist); with"),
    print("                      --ct-leaf-hex: use the policy of this known leaf"),
    print(xav_self_test_usage()),
    print("  --selftest          Alias for --self-test"),
    print("  --jobs <N>          Parallel worker threads for --self-test (1..16, default: 8)"),
    print("  --compiler <path>   Compiler binary (default: next to this executable)"),
    print("  --legacy-dump       Accept historical -v1 MIR dump roots (reserved; no gate passes it)"),
    print("  --strict-binding    Reject an AArch64 csp-v1 AIR binding the post-emission passes left inconsistent"),
    print("  --image <exe>       Verify linked x86-64 ELF against --air-file <dump> (rt-air-v1) or inspect layout with --x64-edge-table"),
    print("  --x64-edge-table    Print the x86-64 lowering edge table and check that every row is well formed"),
    print("  --verbose, -v       Print per-target verification details"),
    print("  --help, -h          Show this help message"),
    0.

%% Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
%% resolved), never CWD-relative: running a tool inside an untrusted checkout must not
%% execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
%% Find the index of the final '/' separator in a path string, or -1 if none.
% -spec xav_last_slash(string(), integer()) -> integer().
xav_last_slash(S, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= 47) of
            true -> I;
            false -> xav_last_slash(S, al_wrap((I - 1)))
        end
    end.

%% Resolve the directory containing the running verifier binary via /proc/$PPID/exe.
% !caps: !exec
xav_self_dir() ->
    Ex = sys_exec(["/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"], ""),
    Raw = al_nth(1, Ex),
    N0 = al_len(Raw),
    Out = case ((N0 > 0) andalso (al_at(Raw, al_wrap((N0 - 1))) =:= 10)) of
        true -> al_sub(Raw, 0, al_wrap((N0 - 1)));
        false -> Raw
    end,
    N = al_len(Out),
    case ((al_nth(0, Ex) =:= 0) andalso (N > 1) andalso (al_at(Out, 0) =:= 47)) of
        true ->
            I = xav_last_slash(Out, al_wrap((N - 1))),
            case (I > 0) of
                true -> al_sub(Out, 0, I);
                false -> "/"
            end;
        false -> nil
    end.

%% Build a sibling binary path under the verifier's own install directory.
% -spec xav_default_path(any(), string()) -> string().
xav_default_path(Dir, Name) ->
    case (Dir =:= nil orelse Dir =:= []) of
        true -> "";
        false -> case (Dir =:= "/") of
            true -> ("/" ++ Name);
            false -> (Dir ++ "/" ++ Name)
        end
    end.

%% Populate the default sibling alien-compiler path when --compiler was not supplied.
% !caps: !exec
% -spec xav_fill_defaults(xai_cfg_map()) -> xai_cfg_map().
xav_fill_defaults(Cfg) ->
    case al_null(maps:get("compiler", Cfg, nil)) of
        true -> al_put(Cfg, "compiler", xav_default_path(xav_self_dir(), "alien-compiler"));
        false -> Cfg
    end.

%% Construct the default CLI configuration map before argument parsing.
% -spec xav_default_cfg() -> xai_cfg_map().
xav_default_cfg() ->
    M = #{},
    M_1 = al_put(M, "file", nil),
    M_2 = al_put(M_1, "lib-dir", nil),
    M_3 = al_put(M_2, "air-file", nil),
    M_4 = al_put(M_3, "elf-mir", nil),
    M_5 = al_put(M_4, "check-encoder", nil),
    M_6 = al_put(M_5, "self-test", nil),
    M_7 = al_put(M_6, "compiler", nil),
    M_8 = al_put(M_7, "jobs", 8),
    M_9 = al_put(M_8, "verbose", nil),
    M_10 = al_put(M_9, "strict-unpriv", nil),
    M_11 = al_put(M_10, "allow-priv-isa", nil),
    M_12 = al_put(M_11, "arch", "x86-64"),
    M_13 = al_put(M_12, "arch-explicit", nil),
    M_14 = al_put(M_13, "arch-val", nil),
    M_15 = al_put(M_14, "target-val", nil),
    M_16 = al_put(M_15, "target-arch", nil),
    M_17 = al_put(M_16, "fs-target", nil),
    M_18 = al_put(M_17, "help", nil),
    M_19 = al_put(M_18, "ct-specs", nil),
    M_20 = al_put(M_19, "ct-declass", nil),
    M_21 = al_put(M_20, "ct-level", "both"),
    M_22 = al_put(M_21, "ct-leaf", nil),
    M_23 = al_put(M_22, "ct-leaf-hex", nil),
    M_24 = al_put(M_23, "leaves", nil),
    M_24.

%% Parse a strictly positive decimal integer string for --jobs (capped at 16 to avoid 61-bit wraparound), returning nil on non-digits or overflow.
% -spec xav_parse_pos_int_loop(string(), integer(), integer(), integer()) -> any().
xav_parse_pos_int_loop(S, I, N, Acc) ->
    case (Acc > 16) of
        true -> nil;
        false -> case (I >= N) of
            true -> Acc;
            false -> C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xav_parse_pos_int_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + al_wrap((C - 48)))));
                false -> nil
            end
        end
    end.

%% Map a supported hosted or freestanding `--target` triple string to `(arch . fs-target-p)`, or nil when unknown.
% -spec xav_parse_target_triple(string()) -> {string(), boolean()} | nil.
xav_parse_target_triple(S) ->
    case ((S =:= "x86_64-linux") orelse (S =:= "x86-64-linux")) of
        true -> ["x86-64"];
        false -> case (S =:= "aarch64-linux") of
            true -> ["aarch64"];
            false -> case ((S =:= "x86-64-none") orelse
                (S =:= "x86_64-none") orelse
                (S =:= "x86_64-unknown-none") orelse
                (S =:= "x86-64-unknown-none") orelse
                (S =:= "x86_64-none-elf")) of
                true -> al_cons("x86-64", true);
                false -> case ((S =:= "aarch64-none") orelse
                    (S =:= "arm64-none") orelse
                    (S =:= "aarch64-unknown-none") orelse
                    (S =:= "aarch64-none-elf")) of
                    true -> al_cons("aarch64", true);
                    false -> nil
                end
            end
        end
    end.

%% Parse CLI flags and option values into the configuration map, rejecting unknown or incomplete flags.
% -spec xav_parse_args_loop(xai_str_list(), xai_cfg_map()) -> {boolean(), any()}.
xav_parse_args_loop(Args, Cfg) ->
    case (Args =:= nil orelse Args =:= []) of
        true ->
            case al_truthy(maps:get("help", Cfg, nil)) of
                true -> al_cons(true, Cfg);
                false -> case (al_truthy(maps:get("allow-priv-isa", Cfg, nil)) andalso
                    (not al_truthy(maps:get("strict-unpriv", Cfg, nil)))) of
                    true -> al_cons(nil, "--allow-priv-isa requires --strict-unpriv");
                    false -> case (al_truthy(maps:get("allow-priv-isa", Cfg, nil)) andalso
                        (not al_truthy(maps:get("fs-target", Cfg, nil)))) of
                        true -> al_cons(nil, "--allow-priv-isa requires a freestanding *-none --target (x86-64-none or aarch64-none)");
                        false -> case (al_truthy(maps:get("fs-target", Cfg, nil)) andalso
                            (not al_truthy(maps:get("strict-unpriv", Cfg, nil)))) of
                            true -> al_cons(nil, ("freestanding --target " ++ al_str(maps:get("target-val", Cfg, nil)) ++ " requires --strict-unpriv"));
                            false -> al_cons(true, Cfg)
                        end
                    end
                end
            end;
        false ->
            A = al_car(Args),
            Rem = al_cdr(Args),
            case ((A =:= "--help") orelse (A =:= "-h")) of
                true -> xav_parse_args_loop(Rem, al_put(Cfg, "help", true));
                false -> case (A =:= "--verbose") of
                    true -> xav_parse_args_loop(Rem, al_put(Cfg, "verbose", true));
                    false -> case (A =:= "-v") of
                        true -> xav_parse_args_loop(Rem, al_put(Cfg, "verbose", true));
                        false -> case (A =:= "--strict-unpriv") of
                            true -> xav_parse_args_loop(Rem, al_put(Cfg, "strict-unpriv", true));
                            false -> case (A =:= "--allow-priv-isa") of
                                true -> xav_parse_args_loop(Rem, al_put(Cfg, "allow-priv-isa", true));
                                false -> case (A =:= "--arch") of
                                    true -> case ((Rem =:= nil orelse Rem =:= []) orelse
                                        (not ((al_car(Rem) =:= "x86-64") orelse (al_car(Rem) =:= "aarch64")))) of
                                        true -> al_cons(nil, "invalid --arch value (expected x86-64 or aarch64)");
                                        false ->
                                            Av = al_car(Rem),
                                            Tv = maps:get("target-val", Cfg, nil),
                                            case (not al_null(maps:get("arch-val", Cfg, nil))) of
                                                true -> al_cons(nil, "duplicate --arch flag");
                                                false -> case ((not (Tv =:= nil orelse Tv =:= [])) andalso (not (Av =:= maps:get("target-arch", Cfg, nil)))) of
                                                    true -> al_cons(nil, ("--arch " ++ Av ++ " conflicts with --target " ++ Tv));
                                                    false -> case ((not (Tv =:= nil orelse Tv =:= [])) andalso al_truthy(maps:get("fs-target", Cfg, nil))) of
                                                        true -> al_cons(nil, ("--arch cannot override freestanding --target " ++ Tv));
                                                        false -> xav_parse_args_loop(
                                                            al_cdr(Rem),
                                                            al_put(al_put(al_put(Cfg, "arch", Av), "arch-explicit", true), "arch-val", Av)
                                                        )
                                                    end
                                                end
                                            end
                                    end;
                                    false -> case (A =:= "--target") of
                                        true -> Tp = case (is_list(Rem) andalso Rem =/= []) of
                                            true -> xav_parse_target_triple(al_car(Rem));
                                            false -> nil
                                        end,
                                        case (Tp =:= nil orelse Tp =:= []) of
                                            true -> al_cons(nil, "invalid --target value (expected x86_64-linux, x86-64-linux, aarch64-linux, x86-64-none, or aarch64-none)");
                                            false ->
                                                Tv_1 = al_car(Rem),
                                                Av_1 = maps:get("arch-val", Cfg, nil),
                                                case (not al_null(maps:get("target-val", Cfg, nil))) of
                                                    true -> al_cons(nil, "duplicate --target flag");
                                                    false -> case ((not (Av_1 =:= nil orelse Av_1 =:= [])) andalso (not (al_car(Tp) =:= Av_1))) of
                                                        true -> al_cons(nil, ("--target " ++ Tv_1 ++ " conflicts with --arch " ++ Av_1));
                                                        false -> case ((not (Av_1 =:= nil orelse Av_1 =:= [])) andalso al_truthy(al_cdr(Tp))) of
                                                            true -> al_cons(nil, ("--arch cannot be combined with freestanding --target " ++ Tv_1));
                                                            false -> xav_parse_args_loop(
                                                                al_cdr(Rem),
                                                                al_put(al_put(al_put(al_put(al_put(Cfg, "arch", al_car(Tp)), "arch-explicit", true), "fs-target", al_cdr(Tp)), "target-val", Tv_1), "target-arch", al_car(Tp))
                                                            )
                                                        end
                                                    end
                                                end
                                        end;
                                        false -> case (A =:= "--check-encoder") of
                                            true -> xav_parse_args_loop(Rem, al_put(Cfg, "check-encoder", true));
                                            false -> case ((A =:= "--self-test") orelse (A =:= "--selftest")) of
                                                true -> xav_parse_args_loop(Rem, al_put(Cfg, "self-test", true));
                                                false -> case (A =:= "--jobs") of
                                                    true -> case (Rem =:= nil orelse Rem =:= []) of
                                                        true -> al_cons(nil, "missing value for --jobs");
                                                        false ->
                                                            Sv = al_car(Rem),
                                                            Jv = case (al_len(Sv) =:= 0) of
                                                                true -> nil;
                                                                false -> xav_parse_pos_int_loop(Sv, 0, al_len(Sv), 0)
                                                            end,
                                                            case ((Jv =:= nil orelse Jv =:= []) orelse (Jv < 1) orelse (Jv > 16)) of
                                                                true -> al_cons(nil, ("invalid --jobs value (expected 1..16): " ++ Sv));
                                                                false -> xav_parse_args_loop(al_cdr(Rem), al_put(Cfg, "jobs", Jv))
                                                            end
                                                    end;
                                                    false -> case (A =:= "--file") of
                                                        true -> case (Rem =:= nil orelse Rem =:= []) of
                                                            true -> al_cons(nil, "missing value for --file");
                                                            false -> xav_parse_args_loop(al_cdr(Rem), al_put(Cfg, "file", al_car(Rem)))
                                                        end;
                                                        false -> case (A =:= "--lib-dir") of
                                                            true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                true -> al_cons(nil, "missing value for --lib-dir");
                                                                false -> xav_parse_args_loop(al_cdr(Rem), al_put(Cfg, "lib-dir", al_car(Rem)))
                                                            end;
                                                            false -> case (A =:= "--air-file") of
                                                                true -> case ((Rem =:= nil orelse Rem =:= []) orelse al_truthy(maps:get("air-file", Cfg, nil))) of
                                                                    true -> al_cons(nil, "expected one --air-file <dump>");
                                                                    false -> xav_parse_args_loop(al_cdr(Rem), al_put(Cfg, "air-file", al_car(Rem)))
                                                                end;
                                                                false -> case (A =:= "--verify-elf-mir") of
                                                                    true -> case ((Rem =:= nil orelse Rem =:= []) orelse al_truthy(maps:get("elf-mir", Cfg, nil))) of
                                                                        true -> al_cons(nil, "expected one --verify-elf-mir <elf>");
                                                                        false -> xav_parse_args_loop(al_cdr(Rem), al_put(Cfg, "elf-mir", al_car(Rem)))
                                                                    end;
                                                                    false -> case (A =:= "--ct-check") of
                                                                        true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                            true -> al_cons(nil, "missing value for --ct-check");
                                                                            false ->
                                                                                xav_parse_args_loop(
                                                                                    al_cdr(Rem),
                                                                                    al_put(Cfg, "ct-specs", xav_append_fast(maps:get("ct-specs", Cfg, nil), xav_ct_split_specs(al_car(Rem))))
                                                                                )
                                                                        end;
                                                                        false -> case (A =:= "--ct-check-all") of
                                                                            true -> xav_parse_args_loop(Rem, al_put(Cfg, "ct-all", true));
                                                                            false -> case (A =:= "--ct-declassify") of
                                                                                true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                    true -> al_cons(nil, "missing value for --ct-declassify");
                                                                                    false ->
                                                                                        xav_parse_args_loop(
                                                                                            al_cdr(Rem),
                                                                                            al_put(Cfg, "ct-declass", al_cons(al_car(Rem), maps:get("ct-declass", Cfg, nil)))
                                                                                        )
                                                                                end;
                                                                                false -> case (A =:= "--ct-level") of
                                                                                    true -> case ((Rem =:= nil orelse Rem =:= []) orelse
                                                                                        (not ((al_car(Rem) =:= "a") orelse (al_car(Rem) =:= "b") orelse (al_car(Rem) =:= "both")))) of
                                                                                        true -> al_cons(nil, "invalid --ct-level value (expected a, b or both)");
                                                                                        false -> xav_parse_args_loop(al_cdr(Rem), al_put(Cfg, "ct-level", al_car(Rem)))
                                                                                    end;
                                                                                    false -> case (A =:= "--ct-leaf") of
                                                                                        true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                            true -> al_cons(nil, "missing value for --ct-leaf");
                                                                                            false -> xav_parse_args_loop(al_cdr(Rem), al_put(Cfg, "ct-leaf", al_car(Rem)))
                                                                                        end;
                                                                                        false -> case (A =:= "--ct-leaf-hex") of
                                                                                            true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                                true -> al_cons(nil, "missing value for --ct-leaf-hex");
                                                                                                false -> xav_parse_args_loop(al_cdr(Rem), al_put(Cfg, "ct-leaf-hex", al_car(Rem)))
                                                                                            end;
                                                                                            false -> case (A =:= "--leaf") of
                                                                                                true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                                    true -> al_cons(nil, "missing value for --leaf");
                                                                                                    false ->
                                                                                                        xav_parse_args_loop(
                                                                                                            al_cdr(Rem),
                                                                                                            al_put(Cfg, "leaves", xav_append_fast(maps:get("leaves", Cfg, nil), [al_car(Rem)]))
                                                                                                        )
                                                                                                end;
                                                                                                false -> case (A =:= "--compiler") of
                                                                                                    true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                                        true -> al_cons(nil, "missing value for --compiler");
                                                                                                        false -> xav_parse_args_loop(al_cdr(Rem), al_put(Cfg, "compiler", al_car(Rem)))
                                                                                                    end;
                                                                                                    false -> case (A =:= "--legacy-dump") of
                                                                                                        true -> xav_parse_args_loop(Rem, al_put(Cfg, "legacy-dump", true));
                                                                                                        false -> case (A =:= "--strict-binding") of
                                                                                                            true -> xav_parse_args_loop(Rem, al_put(Cfg, "strict-binding", true));
                                                                                                            false -> case (A =:= "--image") of
                                                                                                                true -> case ((Rem =:= nil orelse Rem =:= []) orelse al_truthy(maps:get("image", Cfg, nil))) of
                                                                                                                    true -> al_cons(nil, "expected one --image <exe>");
                                                                                                                    false -> xav_parse_args_loop(al_cdr(Rem), al_put(Cfg, "image", al_car(Rem)))
                                                                                                                end;
                                                                                                                false -> case (A =:= "--x64-edge-table") of
                                                                                                                    true -> xav_parse_args_loop(Rem, al_put(Cfg, "x64-edge-table", true));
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
                        end
                    end
                end
            end
    end.

%% Clean up the scratch directory, print timed PASS/FAIL summary, and return exit code 0 or 1.
% !caps: (!io !fs-ro !exec)
% -spec xav_finish(any(), any(), boolean(), string()) -> integer().
xav_finish(Td, T0, OkP, Msg) ->
    _Rm = xav_rm_rf(Td),
    Ms = xav_ms_since(T0),
    case al_truthy(OkP) of
        true ->
            print(("IR-VERIFY PASS (" ++ al_str(Ms) ++ " ms): " ++ Msg)),
            0;
        false ->
            xav_write_stderr(("IR-VERIFY FAIL (" ++ al_str(Ms) ++ " ms): " ++ Msg ++ "\n")),
            1
    end.

%% Lowercase name of the symbol `x`, or nil.
% -spec xav_sym_name(any()) -> string() | nil.
xav_sym_name(X) ->
    case is_atom(X) of
        true -> string:lowercase(al_str(X));
        false -> nil
    end.

%% Explicit-stack collector for module names defined and imported across nested `(module ...)` forms.
% local
% -spec xav_mod_names_stk(any(), any(), #{string() => boolean()}, list()) -> {#{string() => boolean()}, list()}.
xav_mod_names_stk(Fs, Stk, Dm, Im) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true ->
            case (Stk =:= nil orelse Stk =:= []) of
                true -> al_cons(Dm, Im);
                false -> xav_mod_names_stk(al_car(Stk), al_cdr(Stk), Dm, Im)
            end;
        false ->
            F = al_car(Fs),
            Rem = al_cdr(Fs),
            H = case (is_list(F) andalso F =/= []) of
                true -> xav_sym_name(al_car(F));
                false -> nil
            end,
            Nm = case (is_list(H) andalso al_pairp(al_cdr(F))) of
                true -> xav_sym_name(al_nth(1, F));
                false -> nil
            end,
            case ((H =:= "import") andalso is_list(Nm)) of
                true -> xav_mod_names_stk(Rem, Stk, Dm, al_cons(Nm, Im));
                false -> case ((H =:= "module") andalso is_list(Nm)) of
                    true -> xav_mod_names_stk(
                        al_cdr(al_cdr(F)),
                        case (is_list(Rem) andalso Rem =/= []) of
                            true -> al_cons(Rem, Stk);
                            false -> Stk
                        end,
                        al_put(Dm, Nm, true),
                        Im
                    );
                    false -> xav_mod_names_stk(Rem, Stk, Dm, Im)
                end
            end
    end.

%% Module names the forms `fs` define and import, as (defined-set . imported-list).
% -spec xav_mod_names(any(), #{string() => boolean()}, list()) -> {#{string() => boolean()}, list()}.
xav_mod_names(Fs, Dm, Im) ->
    xav_mod_names_stk(Fs, nil, Dm, Im).

%% True when some name of `im` is missing from defined-module set `dm`.
% -spec xav_names_missing_p(any(), #{string() => boolean()}) -> boolean().
xav_names_missing_p(Im, Dm) ->
    case (Im =:= nil orelse Im =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Im), Dm) of
            true -> xav_names_missing_p(al_cdr(Im), Dm);
            false -> true
        end
    end.

%% True when the source file `lp` reads and parses and imports a module that it does not define itself (modules
%% defined in the same file are resolved by the compiler, so such a file is verified as is).
% !caps: (!fs-ro !try)
% -spec xav_file_imports_p(string()) -> boolean().
xav_file_imports_p(Lp) ->
    Rf = al_try(fun() -> read_file(Lp) end),
    case (is_tuple(Rf) andalso element(1, Rf) =:= al_vec) of
        true ->
            case (al_at(Rf, 0) =:= ok) of
                true ->
                    begin
                        Pr = al_try(fun() -> parse_lisp(al_at(Rf, 1)) end),
                        case (is_tuple(Pr) andalso element(1, Pr) =:= al_vec) of
                            true ->
                                case (al_at(Pr, 0) =:= ok) of
                                    true ->
                                        begin
                                            R = xav_mod_names(al_at(Pr, 1), #{}, nil),
                                            xav_names_missing_p(al_cdr(R), al_car(R))
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Executable `alien` CLI beside the compiler `comp`, else beside this verifier, else nil (never a CWD-relative
%% binary, like every other default helper of this tool).
% !caps: (!fs-ro !exec !try)
% -spec xav_sibling_cli(string()) -> string() | nil.
xav_sibling_cli(Comp) ->
    I = xav_last_slash(Comp, al_wrap((al_len(Comp) - 1))),
    P1 = case (I > 0) of
        true -> (al_sub(Comp, 0, I) ++ "/alien");
        false -> case (I =:= 0) of
            true -> "/alien";
            false -> ""
        end
    end,
    P2 = xav_default_path(xav_self_dir(), "alien"),
    case ((al_len(P1) > 0) andalso al_truthy(xav_executable_p(P1))) of
        true -> P1;
        false -> case ((al_len(P2) > 0) andalso al_truthy(xav_executable_p(P2))) of
            true -> P2;
            false -> nil
        end
    end.

%% Library directory for flattening imports: --lib-dir, else the `lib` directory beside this verifier's directory (the
%% repository's lib/ for build/alien-ir-verify) when it exists, else nil (modules beside the source only).
% !caps: (!fs-ro !exec !try)
% -spec xav_lib_dir(xai_cfg_map()) -> string() | nil.
xav_lib_dir(Cfg) ->
    case (not al_null(maps:get("lib-dir", Cfg, nil))) of
        true -> maps:get("lib-dir", Cfg, nil);
        false ->
            Sd = xav_self_dir(),
            I = case (Sd =:= nil orelse Sd =:= []) of
                true -> -1;
                false -> xav_last_slash(Sd, al_wrap((al_len(Sd) - 1)))
            end,
            P = case (I > 0) of
                true -> (al_sub(Sd, 0, I) ++ "/lib");
                false -> ""
            end,
            Sr = case (al_len(P) > 0) of
                true -> al_try(fun() -> sys_stat(P) end);
                false -> nil
            end,
            St = case ((is_tuple(Sr) andalso element(1, Sr) =:= al_vec) andalso (al_at(Sr, 0) =:= ok)) of
                true -> al_at(Sr, 1);
                false -> nil
            end,
            case ((not (St =:= nil orelse St =:= [])) andalso al_truthy(al_nth(3, St))) of
                true -> P;
                false -> nil
            end
    end.

%% The configuration the --file dump steps use. The compiler resolves no module paths, so a source that imports a
%% module it does not define is first flattened to one file by the `alien` CLI (`--expand-macros`, modules beside the
%% source, then the library directory) under `td`; "file" then names that copy and "file-label" the original. Returns
%% (ok . cfg-or-msg).
% !caps: (!fs-ro !exec !try)
% -spec xav_resolve_file_cfg(xai_cfg_map(), string()) -> {boolean(), any()}.
xav_resolve_file_cfg(Cfg, Td) ->
    Lp = maps:get("file", Cfg, nil),
    case ((Lp =:= nil orelse Lp =:= []) orelse
        (not al_truthy(xav_file_exists_p(Lp))) orelse
        (not al_truthy(xav_file_imports_p(Lp)))) of
        true -> al_cons(true, Cfg);
        false ->
            Cli = xav_sibling_cli(maps:get("compiler", Cfg, nil)),
            Ld = xav_lib_dir(Cfg),
            Out = xav_path_join(Td, "flat_src.aln"),
            case (Cli =:= nil orelse Cli =:= []) of
                true -> al_cons(nil, (Lp ++ " imports modules, but no alien CLI was found next to the compiler or this verifier"));
                false ->
                    {values, Ok, Msg} = xav_run_cmd(
                        append(
                            [Cli, "--compiler", maps:get("compiler", Cfg, nil)],
                            case (Ld =:= nil orelse Ld =:= []) of
                                true -> nil;
                                false -> ["--lib-dir", Ld]
                            end,
                            ["--file", Lp, "--expand-macros", "--out", Out]
                        ),
                        ("flatten imports of " ++ Lp)
                    ),
                    case al_truthy(Ok) of
                        true -> al_cons(true, al_put(al_put(Cfg, "file", Out), "file-label", Lp));
                        false ->
                            al_cons(nil, case (Ld =:= nil orelse Ld =:= []) of
    true -> (Msg ++ " (pass --lib-dir <dir> for library modules)");
    false -> Msg
end)
                    end
            end
    end.

%% The --file path to report: the original source when its flattened copy is the one verified.
% -spec xav_file_label(xai_cfg_map()) -> string().
xav_file_label(Cfg) ->
    case al_null(maps:get("file-label", Cfg, nil)) of
        true -> maps:get("file", Cfg, nil);
        false -> maps:get("file-label", Cfg, nil)
    end.

%% Verify a source file's AIR-H, AIR-L, and MIR in both baseline and shaken -O2 builds.
% !caps: (!io !fs-ro !exec !try)
% -spec xav_run_file_mode(xai_cfg_map(), string(), any()) -> integer().
xav_run_file_mode(Cfg, Td, T0) ->
    Comp = maps:get("compiler", Cfg, nil),
    Lp = maps:get("file", Cfg, nil),
    Lbl = xav_file_label(Cfg),
    case (not al_truthy(xav_file_exists_p(Lp))) of
        true -> xav_finish(Td, T0, nil, ("source file not found: " ++ Lp));
        false ->
            RtTbls = xav_make_rt_tables_opts(maps:get("strict-unpriv", Cfg, nil)),
            {values, Ok1, M1, Af1, Mf1, Mi1} = xav_verify_lisp_air_rt(Comp, Lp, Td, "file_air", nil, RtTbls),
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> xav_finish(Td, T0, nil, (Lbl ++ " (AIR): " ++ M1));
                false ->
                    {values, Ok2, M2, Af2, Mf2, Mi2} = xav_verify_lisp_air_rt(Comp, Lp, Td, "file_m4b", true, RtTbls),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> xav_finish(Td, T0, nil, (Lbl ++ " (AIR m4b): " ++ M2));
                        false ->
                            {values, Ok3, M3, Af3, Mf3, Mi3} = xav_verify_lisp_air_o2_rt(Comp, Lp, Td, "file_air_o2", RtTbls),
                            case (Ok3 =:= nil orelse Ok3 =:= []) of
                                true -> xav_finish(Td, T0, nil, (Lbl ++ " (AIR -O2): " ++ M3));
                                false ->
                                    {values, Ok4, M4, Af4, Mf4, Mi4} = xav_verify_lisp_air_m4b_o2_rt(Comp, Lp, Td, "file_air_m4b_o2", RtTbls),
                                    case (Ok4 =:= nil orelse Ok4 =:= []) of
                                        true -> xav_finish(Td, T0, nil, (Lbl ++ " (AIR m4b -O2): " ++ M4));
                                        false ->
                                            xav_finish(
                                                Td,
                                                T0,
                                                true,
                                                ("file=" ++ Lbl ++ " air(air_fns=" ++ al_str(Af1) ++ ",mir_fns=" ++ al_str(Mf1) ++ ",mir_insts=" ++ al_str(Mi1) ++ ")" ++ " air-m4b(air_fns=" ++ al_str(Af2) ++ ",mir_fns=" ++ al_str(Mf2) ++ ",mir_insts=" ++ al_str(Mi2) ++ ")" ++ " air-o2(air_fns=" ++ al_str(Af3) ++ ",mir_fns=" ++ al_str(Mf3) ++ ",mir_insts=" ++ al_str(Mi3) ++ ")" ++ " air-m4b-o2(air_fns=" ++ al_str(Af4) ++ ",mir_fns=" ++ al_str(Mf4) ++ ",mir_insts=" ++ al_str(Mi4) ++ ")")
                                            )
                                    end
                            end
                    end
            end
    end.

%% Source-file mode for the selected --arch, after imports are resolved (xav-resolve-file-cfg).
% !caps: (!io !fs-ro !exec !try)
% -spec xav_run_file_modes(xai_cfg_map(), string(), any()) -> integer().
xav_run_file_modes(Cfg, Td, T0) ->
    Rc = xav_resolve_file_cfg(Cfg, Td),
    case (not al_truthy(al_car(Rc))) of
        true -> xav_finish(Td, T0, nil, al_cdr(Rc));
        false -> case (maps:get("arch", Cfg, nil) =:= "aarch64") of
            true -> xav_a64_run_file_mode(al_cdr(Rc), Td, T0);
            false -> xav_run_file_mode(al_cdr(Rc), Td, T0)
        end
    end.

%% Split one --ct-check value into specs: a comma at bracket depth 0 starts a new spec only when the next segment
%% names a function ("fn:..."), so "f:0s,1s" stays one spec and "f:0s,1s,g:0x" yields two.
% local
% -spec xav_ct_split_specs(string()) -> xai_str_list().
xav_ct_split_specs(S) ->
    xav_ct_merge_segs(xav_ct_segs(S, 0, 0, 0, nil), nil).

%% Depth-0 comma segments of s from i (start = current segment start).
% local
% -spec xav_ct_segs(string(), integer(), integer(), integer(), xai_str_list()) -> xai_str_list().
xav_ct_segs(S, I, Start, Depth, Acc) ->
    case (I >= al_len(S)) of
        true -> lists:reverse(al_cons(al_sub(S, Start, I), Acc));
        false -> case (al_at(S, I) =:= 91) of
            true -> xav_ct_segs(S, al_wrap((I + 1)), Start, al_wrap((Depth + 1)), Acc);
            false -> case (al_at(S, I) =:= 93) of
                true -> xav_ct_segs(S, al_wrap((I + 1)), Start, al_wrap((Depth - 1)), Acc);
                false -> case ((al_at(S, I) =:= 44) andalso (Depth =:= 0)) of
                    true -> xav_ct_segs(S, al_wrap((I + 1)), al_wrap((I + 1)), Depth, al_cons(al_sub(S, Start, I), Acc));
                    false -> xav_ct_segs(S, al_wrap((I + 1)), Start, Depth, Acc)
                end
            end
        end
    end.

%% Rejoin segments: a segment with ':' opens a spec, any other segment continues the open spec's index list.
% local
% -spec xav_ct_merge_segs(xai_str_list(), xai_str_list()) -> xai_str_list().
xav_ct_merge_segs(Segs, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((Acc =:= nil orelse Acc =:= []) orelse (string_find(al_car(Segs), ":", 0) >= 0)) of
            true -> xav_ct_merge_segs(al_cdr(Segs), al_cons(al_car(Segs), Acc));
            false -> xav_ct_merge_segs(al_cdr(Segs), al_cons((al_car(Acc) ++ "," ++ al_car(Segs)), al_cdr(Acc)))
        end
    end.

%% Name defined by a trimmed source line "(def name ..." / "(def- name ..." (non-generic headers), else nil.
% local
% -spec xav_ct_def_name(string()) -> any().
xav_ct_def_name(Ln) ->
    K = case al_truthy(xav_str_starts_with_p(Ln, "(def ")) of
        true -> 5;
        false -> case al_truthy(xav_str_starts_with_p(Ln, "(def- ")) of
            true -> 6;
            false -> -1
        end
    end,
    case ((K < 0) orelse (K >= al_len(Ln)) orelse (al_at(Ln, K) =:= 40)) of
        true -> nil;
        false ->
            E = xav_ct_tok_end(Ln, K),
            case (E > K) of
                true -> al_sub(Ln, K, E);
                false -> nil
            end
    end.

%% End of the symbol token of s starting at i (stops at whitespace or a paren).
% local
% -spec xav_ct_tok_end(string(), integer()) -> integer().
xav_ct_tok_end(S, I) ->
    case ((I >= al_len(S)) orelse
        al_truthy(xav_is_ws(al_at(S, I))) orelse
        (al_at(S, I) =:= 40) orelse
        (al_at(S, I) =:= 41)) of
        true -> I;
        false -> xav_ct_tok_end(S, al_wrap((I + 1)))
    end.

%% Scan source lines for ';; ct-check: <indices>' and ';; ct-declassify' docblock lines and attach them to the def that
%% follows: (values specs declassified-names orphan-line). An annotation whose docblock does not end at a
%% "(def name" / "(def- name" header is an orphan (orphan-line = its 1-based line, else 0), so it fails closed; an
%% empty or duplicate ';; ct-check:' line returns -line. ';; ct-declassify' must match exactly; at = newest annotation line.
% local
% -spec xav_ct_annots(xai_str_list(), integer(), integer(), string(), boolean(), xai_str_list(), xai_str_list(), integer()) -> any().
xav_ct_annots(Lines, No, At, Pend, Dc, Specs, Decl, Orph) ->
    OpenP = case Dc of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (al_len(Pend) > 0) end,
    case (Lines =:= nil orelse Lines =:= []) of
        true ->
            {values, lists:reverse(Specs), Decl, case ((Orph =:= 0) andalso al_truthy(OpenP)) of
    true -> At;
    false -> Orph
end};
        false ->
            Ln = xav_trim(al_car(Lines)),
            N1 = al_wrap((No + 1)),
            case al_truthy(xav_str_starts_with_p(Ln, ";; ct-check:")) of
                true -> P = xav_trim(al_sub(Ln, 12, al_len(Ln))),
                case ((al_len(P) =:= 0) orelse (al_len(Pend) > 0)) of
                    true -> {values, nil, nil, al_wrap((0 - N1))};
                    false -> xav_ct_annots(al_cdr(Lines), N1, N1, P, Dc, Specs, Decl, Orph)
                end;
                false -> case (Ln =:= ";; ct-declassify") of
                    true -> xav_ct_annots(al_cdr(Lines), N1, N1, Pend, true, Specs, Decl, Orph);
                    false -> case al_truthy(xav_str_starts_with_p(Ln, ";")) of
                        true -> xav_ct_annots(al_cdr(Lines), N1, At, Pend, Dc, Specs, Decl, Orph);
                        false -> Nm = xav_ct_def_name(Ln),
                        xav_ct_annots(
                            al_cdr(Lines),
                            N1,
                            0,
                            "",
                            nil,
                            case (is_list(Nm) andalso (al_len(Pend) > 0)) of
                                true -> al_cons((Nm ++ ":" ++ Pend), Specs);
                                false -> Specs
                            end,
                            case (is_list(Nm) andalso al_truthy(Dc)) of
                                true -> al_cons(Nm, Decl);
                                false -> Decl
                            end,
                            case ((Orph =:= 0) andalso (Nm =:= nil orelse Nm =:= []) andalso al_truthy(OpenP)) of
                                true -> At;
                                false -> Orph
                            end
                        )
                    end
                end
            end
    end.

%% Add the --ct-check-all source annotations of --file to the spec and declassify lists: (pair ok-p cfg-or-error).
% local
% !caps: (!fs-ro !try)
% -spec xav_ct_add_annots(xai_cfg_map()) -> {boolean(), any()}.
xav_ct_add_annots(Cfg) ->
    F = maps:get("file", Cfg, nil),
    case (not al_truthy(maps:get("ct-all", Cfg, nil))) of
        true -> al_cons(true, Cfg);
        false -> case ((F =:= nil orelse F =:= []) orelse (not al_truthy(xav_file_exists_p(F)))) of
            true -> al_cons(nil, "--ct-check-all requires an existing --file <aln>");
            false -> Rf = al_try(fun() -> read_file(F) end),
            case (not ((is_tuple(Rf) andalso element(1, Rf) =:= al_vec) andalso (al_at(Rf, 0) =:= ok))) of
                true ->
                    al_cons(nil, ("--ct-check-all: cannot read " ++ F ++ ": " ++ al_str(case (is_tuple(Rf) andalso element(1, Rf) =:= al_vec) of
    true -> al_at(Rf, 1);
    false -> Rf
end)));
                false ->
                    {values, Specs, Decl, Orph} = xav_ct_annots(xav_split_lines(al_at(Rf, 1)), 0, 0, "", nil, nil, nil, 0),
                    case (Orph < 0) of
                        true -> al_cons(nil, ("--ct-check-all: " ++ F ++ ":" ++ al_str(al_wrap((0 - Orph))) ++ ": empty ';; ct-check:' annotation or a second " ++ "';; ct-check:' line in the same docblock (put every spec on one line: ';; ct-check: 0s,1s')"));
                        false -> case (Orph > 0) of
                            true -> al_cons(nil, ("--ct-check-all: " ++ F ++ ":" ++ al_str(Orph) ++ ": ct-check / ct-declassify annotation is not attached to a " ++ "(def name ...) or (def- name ...) header (the docblock must end directly above it)"));
                            false -> case (Specs =:= nil orelse Specs =:= []) of
                                true -> al_cons(nil, ("--ct-check-all: no ';; ct-check: <i,j,...>' docblock annotations in " ++ F));
                                false -> al_cons(true, al_put(al_put(Cfg, "ct-specs", xav_append_fast(maps:get("ct-specs", Cfg, nil), Specs)), "ct-declass", xav_append_fast(Decl, maps:get("ct-declass", Cfg, nil))))
                            end
                        end
                    end
            end
        end
    end.

%% Final CI verdict line over all reports: "CT-CHECK SUMMARY PASS|FAIL: ..." naming the ISA, -O levels and CT levels.
% local
% !caps: !io
% -spec xav_ct_summary({integer(), integer()}, string(), string(), string()) -> integer().
xav_ct_summary(R, Isa, Opts, Lvl) ->
    N = al_wrap((al_car(R) + al_cdr(R))),
    Lv = case (Lvl =:= "a") of
        true -> "Level A AIR-L";
        false -> case (Lvl =:= "b") of
            true -> "Level B post-RA MIR";
            false -> "Level A AIR-L + Level B post-RA MIR"
        end
    end,
    print(
        ("CT-CHECK SUMMARY " ++ case (al_cdr(R) =:= 0) of
            true -> "PASS";
            false -> "FAIL"
        end ++ ": " ++ al_str(al_car(R)) ++ " of " ++ al_str(N) ++ " checks passed, " ++ al_str(al_cdr(R)) ++ " failed (isa=" ++ Isa ++ ", " ++ Opts ++ ", " ++ Lv ++ ")")
    ),
    case (al_cdr(R) =:= 0) of
        true -> 0;
        false -> 1
    end.

%% Constant-time taint mode: check every --ct-check spec (and --ct-check-all annotation) against --air-file, or against
%% the -O1 and -O2 dumps of --file produced by the compiler; prints a summary and exits 0 only when every check passes.
% !caps: (!io !fs-ro !exec !try)
% -spec xav_run_ct_mode(xai_cfg_map(), any()) -> integer().
xav_run_ct_mode(Cfg0, T0) ->
    Ar = xav_ct_add_annots(Cfg0),
    case al_null(al_car(Ar)) of
        true -> xav_err(al_cdr(Ar));
        false ->
            Cfg = al_cdr(Ar),
            Specs = maps:get("ct-specs", Cfg, nil),
            Lvl = maps:get("ct-level", Cfg, nil),
            Dc = maps:get("ct-declass", Cfg, nil),
            Isa = case (maps:get("arch", Cfg, nil) =:= "aarch64") of
                true -> "aarch64";
                false -> "x86-64"
            end,
            case (not al_null(maps:get("air-file", Cfg, nil))) of
                true -> xav_ct_summary(
                    xcb_run_dump(maps:get("air-file", Cfg, nil), Specs, "dump", Lvl, Dc, xav_make_rt_tables()),
                    "from dump",
                    "dump",
                    Lvl
                );
                false -> case al_null(maps:get("file", Cfg, nil)) of
                    true -> xav_err("--ct-check requires --file <aln> or --air-file <dump>");
                    false -> case (not al_truthy(xav_file_exists_p(maps:get("file", Cfg, nil)))) of
                        true -> xav_err(("source file not found: " ++ maps:get("file", Cfg, nil)));
                        false -> case (not al_truthy(xav_file_exists_p(maps:get("compiler", Cfg, nil)))) of
                            true -> xav_err(("compiler not found: " ++ maps:get("compiler", Cfg, nil)));
                            false -> TdRes = xav_mktemp_dir(),
                            case al_null(al_car(TdRes)) of
                                true -> xav_err(al_cdr(TdRes));
                                false ->
                                    Rc = xav_resolve_file_cfg(Cfg, al_cdr(TdRes)),
                                    R = case al_truthy(al_car(Rc)) of
                                        true ->
                                            xcb_run_file(
                                                maps:get("compiler", Cfg, nil),
                                                maps:get("file", al_cdr(Rc), nil),
                                                al_cdr(TdRes),
                                                Specs,
                                                Lvl,
                                                Dc,
                                                (Isa =:= "aarch64")
                                            );
                                        false -> nil
                                    end,
                                    xav_rm_rf(al_cdr(TdRes)),
                                    case al_truthy(al_car(Rc)) of
                                        true -> xav_ct_summary(R, Isa, "-O1 and -O2", Lvl);
                                        false -> xav_err(al_cdr(Rc))
                                    end
                            end
                        end
                    end
                end
            end
    end.

%% Dispatch binary binding before the dump-only and CT modes so it cannot accidentally report their PASS.
% local
% !caps: (!io !fs !exec !try)
% -spec xav_run_elf_mir_mode(xai_cfg_map(), any()) -> integer().
xav_run_elf_mir_mode(Cfg, T0) ->
    Elf = maps:get("elf-mir", Cfg, nil),
    Mir = maps:get("air-file", Cfg, nil),
    Comp = maps:get("compiler", Cfg, nil),
    case ((Mir =:= nil orelse Mir =:= []) orelse
        (not (maps:get("arch", Cfg, nil) =:= "x86-64")) orelse
        al_truthy(maps:get("file", Cfg, nil)) orelse
        al_truthy(maps:get("check-encoder", Cfg, nil)) orelse
        al_truthy(maps:get("self-test", Cfg, nil)) orelse
        al_truthy(maps:get("ct-leaf", Cfg, nil)) orelse
        al_truthy(maps:get("ct-leaf-hex", Cfg, nil)) orelse
        al_truthy(maps:get("ct-specs", Cfg, nil)) orelse
        al_truthy(maps:get("ct-all", Cfg, nil))) of
        true -> xav_err("--verify-elf-mir requires --air-file <x86-64 MIR dump> and no other verifier mode");
        false -> case (not al_truthy(xav_file_exists_p(Elf))) of
            true -> xav_err(("ELF file not found: " ++ Elf));
            false -> case (not al_truthy(xav_file_exists_p(Mir))) of
                true -> xav_err(("MIR dump not found: " ++ Mir));
                false -> case (not al_truthy(xav_executable_p(Comp))) of
                    true -> xav_err(("encoder compiler not executable: " ++ Comp));
                    false -> Td = xav_mktemp_dir(),
                    case (not al_truthy(al_car(Td))) of
                        true -> xav_err(al_cdr(Td));
                        false ->
                            Err = xav_elf_bind_files(Elf, Mir, Comp, al_cdr(Td)),
                            xav_finish(
                                al_cdr(Td),
                                T0,
                                (Err =:= ""),
                                case (Err =:= "") of
                                    true -> "packed ELF text and jump-table bytes match verified MIR";
                                    false -> Err
                                end
                            )
                    end
                end
            end
        end
    end.

%% `--x64-edge-table`: print the x86-64 lowering edge table and every runtime name it accounts for as S-expressions
%% (read by tests/compiler/w13_x64_edge_table_test.aln), passing only when every row is well formed; with
%% `--image <exe>` also print the linked-image layout (xav-elf-image-layout) and require a supported one.
% local
% !caps: (!io !fs-ro !exec !try)
% -spec xav_run_x64_edge_table_mode(xai_cfg_map(), any()) -> integer().
xav_run_x64_edge_table_mode(Cfg, T0) ->
    Rows = xav_x64_lower_edges(),
    Err0 = xav_x64_lower_edges_err(Rows),
    Img = maps:get("image", Cfg, nil),
    Uerr = case ((Err0 =:= "") andalso (Img =:= nil orelse Img =:= [])) of
        true -> xav_fpre_decoder_unit_tests();
        false -> ""
    end,
    ImgRf = case ((Img =:= nil orelse Img =:= []) orelse (not al_truthy(xav_file_exists_p(Img)))) of
        true -> nil;
        false -> al_try(fun() -> read_file(Img) end)
    end,
    Lay = case ((is_tuple(ImgRf) andalso element(1, ImgRf) =:= al_vec) andalso (al_at(ImgRf, 0) =:= ok)) of
        true -> xav_elf_image_layout(al_at(ImgRf, 1));
        false -> nil
    end,
    Err = case (not (Err0 =:= "")) of
        true -> Err0;
        false -> case (not (Uerr =:= "")) of
            true -> Uerr;
            false -> case ((not (Img =:= nil orelse Img =:= [])) andalso
                ((Lay =:= nil orelse Lay =:= []) orelse (al_at(Lay, 0) =:= 0))) of
                true -> ("unsupported linked image layout: " ++ Img);
                false -> ""
            end
        end
    end,
    print(format_sexp(['x64-lower-edges', al_cons(rows, Rows), al_cons(names, xav_x64_lower_edge_names(Rows, nil))])),
    case (Lay =:= nil orelse Lay =:= []) of
        true -> nil;
        false -> print(format_sexp(['image-layout', al_at(Lay, 0), al_at(Lay, 1), al_at(Lay, 2), al_at(Lay, 3), al_at(Lay, 4)]))
    end,
    xav_finish(
        nil,
        T0,
        (Err =:= ""),
        case (Err =:= "") of
            true -> ("x64-edge-table rows=" ++ al_str(xav_list_len(Rows)));
            false -> Err
        end
    ).

%% `--air-file <dump> --image <exe>`: verify a linked x86-64 ELF against its `(rt-air-v1 ...)` MIR dump.
% local
% !caps: (!io !fs !exec !try)
% -spec xav_run_image_mode(xai_cfg_map(), any()) -> integer().
xav_run_image_mode(Cfg, T0) ->
    Img = maps:get("image", Cfg, nil),
    Ap = maps:get("air-file", Cfg, nil),
    Comp = maps:get("compiler", Cfg, nil),
    case (Ap =:= nil orelse Ap =:= []) of
        true -> xav_err("--image requires --air-file <dump> or --x64-edge-table");
        false -> case (not al_truthy(xav_file_exists_p(Img))) of
            true -> xav_err(("ELF image not found: " ++ Img));
            false -> case (not al_truthy(xav_file_exists_p(Ap))) of
                true -> xav_err(("MIR dump not found: " ++ Ap));
                false -> case (not al_truthy(xav_executable_p(Comp))) of
                    true -> xav_err(("encoder compiler not executable: " ++ Comp));
                    false -> Td = xav_mktemp_dir(),
                    case (not al_truthy(al_car(Td))) of
                        true -> xav_err(al_cdr(Td));
                        false ->
                            Err = xav_fpre_verify_image_files(Img, Ap, Comp, al_cdr(Td)),
                            xav_finish(
                                al_cdr(Td),
                                T0,
                                (Err =:= ""),
                                case (Err =:= "") of
                                    true -> ("linked image verified: " ++ Img);
                                    false -> Err
                                end
                            )
                    end
                end
            end
        end
    end.

%% Decode a dump root form once into `(isa . kind)` (`("x86-64" . "mir")`, `("aarch64" . "mir")`, `("any" . "air")`), or nil.
% -spec xav_dump_root_isa_kind(any()) -> {string(), string()} | nil.
xav_dump_root_isa_kind(Form) ->
    case (not (is_list(Form) andalso Form =/= [])) of
        true -> nil;
        false ->
            Id = xav_air_id(al_car(Form)),
            case ((Id =:= "xa-air-mir-dump") orelse (Id =:= "xa-air-mir-dump-v2")) of
                true -> al_cons("x86-64", "mir");
                false -> case ((Id =:= "xa-air-a64-mir-dump-v2") orelse (Id =:= "xa-air-a64-mir-dump")) of
                    true -> al_cons("aarch64", "mir");
                    false -> case (Id =:= "air-module") of
                        true -> al_cons("any", "air");
                        false -> nil
                    end
                end
            end
    end.

%% Verify one parsed dump form with format-preserving `(isa, kind)` binding when `req-arch` is non-nil (`fs-target-p` enforces MIR root).
% -spec xav_verify_dump_form_bound_rt(any(), list(), any(), boolean()) -> {boolean(), string(), integer(), integer(), integer()}.
xav_verify_dump_form_bound_rt(Form, RtTbls, ReqArch, FsTargetP) ->
    Rk = xav_dump_root_isa_kind(Form),
    case ((not (ReqArch =:= nil orelse ReqArch =:= [])) andalso
        al_truthy(FsTargetP) andalso
        ((Rk =:= nil orelse Rk =:= []) orelse (not (al_cdr(Rk) =:= "mir")))) of
        true -> {values, nil, ("freestanding target " ++ al_str(ReqArch) ++ " requires a MIR dump (got " ++ case (Rk =:= nil orelse Rk =:= []) of
    true ->
        case (is_list(Form) andalso Form =/= []) of
            true -> al_str(al_car(Form));
            false -> "non-list"
        end;
    false -> al_cdr(Rk)
end ++ ")"), 0, 0, 0};
        false -> case ((not (ReqArch =:= nil orelse ReqArch =:= [])) andalso
            (not (Rk =:= nil orelse Rk =:= [])) andalso
            (not (al_car(Rk) =:= "any")) andalso
            (not (al_car(Rk) =:= ReqArch))) of
            true -> {values, nil, ("dump root ISA " ++ al_car(Rk) ++ " does not match requested target/arch " ++ al_str(ReqArch)), 0, 0, 0};
            false -> case ((not (ReqArch =:= nil orelse ReqArch =:= [])) andalso
                al_truthy(FsTargetP) andalso
                (not (Rk =:= nil orelse Rk =:= [])) andalso
                (al_cdr(Rk) =:= "mir") andalso
                (xav_list_len(Form) >= 5) andalso
                al_null(al_nth(4, Form))) of
                true -> {values, nil, ("freestanding target " ++ al_str(ReqArch) ++ " requires MIR functions in dump"), 0, 0, 0};
                false -> case ((not (Rk =:= nil orelse Rk =:= [])) andalso (al_car(Rk) =:= "aarch64")) of
                    true -> xav_a64_verify_form_rt(Form, RtTbls);
                    false -> xav_verify_air_form_rt(Form, RtTbls)
                end
            end
        end
    end.

%% Read, parse once, and verify an `--air-file` dump with optional explicit ISA / freestanding MIR-root binding.
% !caps: (!fs-ro !try)
% -spec xav_verify_air_file_bound_rt(string(), list(), any(), boolean()) -> {boolean(), string(), integer(), integer(), integer()}.
xav_verify_air_file_bound_rt(AirPath, RtTbls, ReqArch, FsTargetP) ->
    case (not al_truthy(xav_file_exists_p(AirPath))) of
        true -> {values, nil, ("AIR file not found: " ++ AirPath), 0, 0, 0};
        false ->
            Rf = al_try(fun() -> read_file(AirPath) end),
            case (not ((is_tuple(Rf) andalso element(1, Rf) =:= al_vec) andalso (al_at(Rf, 0) =:= ok))) of
                true -> {values, nil, ("AIR read error in " ++ AirPath ++ ": " ++ al_str(al_at(Rf, 1))), 0, 0, 0};
                false ->
                    Pr = al_try_parse_lisp(al_at(Rf, 1)),
                    case (not ((is_tuple(Pr) andalso element(1, Pr) =:= al_vec) andalso (al_at(Pr, 0) =:= ok))) of
                        true -> {values, nil, ("AIR parse error in " ++ AirPath ++ ": " ++ al_str(al_at(Pr, 1))), 0, 0, 0};
                        false ->
                            Forms = al_at(Pr, 1),
                            case (Forms =:= nil orelse Forms =:= []) of
                                true -> {values, nil, ("empty AIR file: " ++ AirPath), 0, 0, 0};
                                false -> case (not al_null(al_cdr(Forms))) of
                                    true -> {values, nil, ("unexpected top-level forms after the AIR dump in " ++ AirPath), 0, 0, 0};
                                    false -> xav_verify_dump_form_bound_rt(al_car(Forms), RtTbls, ReqArch, FsTargetP)
                                end
                            end
                    end
            end
    end.

%% Build a D-deep nested `(module mN ...)` form in O(1) stack for `xav-mod-names` regression testing.
% local
% -spec xav_nest_mod_form(integer(), any()) -> any().
xav_nest_mod_form(N, Inner) ->
    case (N =< 0) of
        true -> Inner;
        false -> xav_nest_mod_form(al_wrap((N - 1)), [module, al_sym(("m" ++ al_str(N))), Inner])
    end.

%% Verify explicit-stack O(N) `xav-mod-names` on 2000-deep nested modules and missing-import detection.
% local
% -spec xav_cli_hardening_ok_p() -> boolean().
xav_cli_hardening_ok_p() ->
    FOk = [xav_nest_mod_form(2000, [import, m1])],
    ROk = xav_mod_names(FOk, #{}, nil),
    FMiss = [xav_nest_mod_form(2000, [import, ext_mod])],
    RMiss = xav_mod_names(FMiss, #{}, nil),
    case (not al_truthy(xav_names_missing_p(al_cdr(ROk), al_car(ROk)))) of
        true ->
            xav_names_missing_p(al_cdr(RMiss), al_car(RMiss));
        false -> nil
    end.

%% Exported CLI entrypoint dispatching dump, binary binding, source and self-test modes.
% !caps: (!io !fs !exec !actors !try)
xa_cli_main() ->
    T0 = sys_time_ns(),
    Pres = xav_parse_args_loop(al_cdr(sys_argv()), xav_default_cfg()),
    case al_null(al_car(Pres)) of
        true -> xav_err(al_cdr(Pres));
        false ->
            Cfg = xav_fill_defaults(al_cdr(Pres)),
            case al_truthy(maps:get("help", Cfg, nil)) of
                true -> xav_print_help();
                false -> case (al_truthy(maps:get("x64-edge-table", Cfg, nil)) andalso
                    (al_truthy(maps:get("air-file", Cfg, nil)) orelse
                        al_truthy(maps:get("elf-mir", Cfg, nil)) orelse
                        al_truthy(maps:get("file", Cfg, nil)))) of
                    true -> xav_err("--x64-edge-table cannot verify a MIR dump or Alien source");
                    false -> case al_truthy(maps:get("x64-edge-table", Cfg, nil)) of
                        true -> xav_run_x64_edge_table_mode(Cfg, T0);
                        false -> case al_truthy(maps:get("image", Cfg, nil)) of
                            true -> xav_run_image_mode(Cfg, T0);
                            false -> case al_truthy(maps:get("elf-mir", Cfg, nil)) of
                                true -> xav_run_elf_mir_mode(Cfg, T0);
                                false -> case (not al_null(maps:get("ct-leaf", Cfg, nil))) of
                                    true -> case (not al_truthy(xav_file_exists_p(maps:get("ct-leaf", Cfg, nil)))) of
                                        true -> xav_err(("ELF file not found: " ++ maps:get("ct-leaf", Cfg, nil)));
                                        false ->
                                            xav_finish(
                                                nil,
                                                T0,
                                                xcl_run_elf(maps:get("ct-leaf", Cfg, nil), maps:get("leaves", Cfg, nil)),
                                                ("ct-leaf " ++ maps:get("ct-leaf", Cfg, nil))
                                            )
                                    end;
                                    false -> case (not al_null(maps:get("ct-leaf-hex", Cfg, nil))) of
                                        true -> xav_finish(
                                            nil,
                                            T0,
                                            xcl_run_hex(
                                                maps:get("ct-leaf-hex", Cfg, nil),
                                                maps:get("arch", Cfg, nil),
                                                case al_null(maps:get("leaves", Cfg, nil)) of
                                                    true -> nil;
                                                    false -> al_car(maps:get("leaves", Cfg, nil))
                                                end
                                            ),
                                            "ct-leaf-hex"
                                        );
                                        false -> case (al_truthy(maps:get("ct-all", Cfg, nil)) orelse (not al_null(maps:get("ct-specs", Cfg, nil)))) of
                                            true -> xav_run_ct_mode(Cfg, T0);
                                            false -> case (not al_null(maps:get("air-file", Cfg, nil))) of
                                                true -> Ap = maps:get("air-file", Cfg, nil),
                                                Rt0 = xav_make_rt_tables_opts(maps:get("strict-unpriv", Cfg, nil)),
                                                Rt1 = case al_truthy(maps:get("allow-priv-isa", Cfg, nil)) of
                                                    true -> xav_rt_with_allow_priv_isa(Rt0);
                                                    false -> Rt0
                                                end,
                                                Rt2 = case al_truthy(maps:get("legacy-dump", Cfg, nil)) of
                                                    true -> xav_a64_csp_legacy_tbls(Rt1);
                                                    false -> Rt1
                                                end,
                                                RtTbls = case al_truthy(maps:get("strict-binding", Cfg, nil)) of
                                                    true -> xav_a64_csp_strict_tbls(Rt2);
                                                    false -> Rt2
                                                end,
                                                ReqArch = case al_truthy(maps:get("arch-explicit", Cfg, nil)) of
                                                    true -> maps:get("arch", Cfg, nil);
                                                    false -> nil
                                                end,
                                                FsP = (not al_null(maps:get("fs-target", Cfg, nil))),
                                                {values, Ok, Msg, Af, Mf, Mi} = xav_verify_air_file_bound_rt(Ap, RtTbls, ReqArch, FsP),
                                                case al_truthy(Ok) of
                                                    true ->
                                                        xav_finish(
                                                            nil,
                                                            T0,
                                                            true,
                                                            ("air-file=" ++ Ap ++ " air_fns=" ++ al_str(Af) ++ " mir_fns=" ++ al_str(Mf) ++ " mir_insts=" ++ al_str(Mi))
                                                        );
                                                    false -> xav_finish(nil, T0, nil, (Ap ++ ": " ++ Msg))
                                                end;
                                                false -> case (al_truthy(maps:get("self-test", Cfg, nil)) orelse
                                                    al_truthy(maps:get("check-encoder", Cfg, nil)) orelse
                                                    (not al_null(maps:get("file", Cfg, nil)))) of
                                                    true -> Comp = maps:get("compiler", Cfg, nil),
                                                    case (not al_truthy(xav_file_exists_p(Comp))) of
                                                        true -> xav_err(("compiler not found: " ++ Comp));
                                                        false ->
                                                            TdRes = xav_mktemp_dir(),
                                                            case al_null(al_car(TdRes)) of
                                                                true -> xav_err(al_cdr(TdRes));
                                                                false ->
                                                                    Td = al_cdr(TdRes),
                                                                    case al_truthy(maps:get("self-test", Cfg, nil)) of
                                                                        true -> case (not al_truthy(xav_cli_hardening_ok_p())) of
                                                                            true -> xav_finish(Td, T0, nil, "xav-mod-names deep module regression check failed");
                                                                            false ->
                                                                                {values, Ok_1, Msg_1} = xav_run_self_test(Comp, Td, maps:get("verbose", Cfg, nil), maps:get("jobs", Cfg, nil)),
                                                                                xav_finish(Td, T0, Ok_1, Msg_1)
                                                                        end;
                                                                        false -> case al_truthy(maps:get("check-encoder", Cfg, nil)) of
                                                                            true -> {values, Ok_2, Msg_2} = xav_run_check_encoder(Comp, Td),
                                                                            xav_finish(Td, T0, Ok_2, Msg_2);
                                                                            false -> xav_run_file_modes(Cfg, Td, T0)
                                                                        end
                                                                    end
                                                            end
                                                    end;
                                                    false -> xav_print_help(),
                                                    1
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

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

