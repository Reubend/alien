% [Alien pure view (erlang) | 41 fns, 0 structs | 18 effectful]
% effects: sys-exec=3
-module(alien_mod).
-export([xac_take_rep_str/4, xac_print_help_freestanding/0, xac_fs_flag_name/2, xac_fs_allowed_key_p/1, xac_hosted_fs_flag_err/1, xac_fs_validate_opts/1, xac_fs_paths_alias_p/2, xac_fs_pre_err/1, xac_dispatch_freestanding/3, xac_lean_alien_s_allowed_key_p/1, xac_lean_alien_s_pre_err/1, xac_do_lean_alien_s/3]).

%% Consume a repeatable non-empty string flag (--quoted-def, --source), rejecting control chars.
% -spec xac_take_rep_str(string(), xac_strlist(), xac_opts(), string()) -> xac_result(any()).
xac_take_rep_str(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag));
        false ->
            Val = al_car(Rest),
            case ((al_len(Val) =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(Val))) of
                true -> al_cons(nil, ("invalid " ++ Flag ++ " value (empty or contains control characters)"));
                false -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, al_cons(Val, al_map_get_or(Opts, Key, nil))))
            end
    end.

%% Print freestanding Typed Alien-S compilation and --lean --alien-s passthrough CLI flags.
% !caps: !io
% -spec xac_print_help_freestanding() -> integer().
xac_print_help_freestanding() ->
    print(""),
    print("Freestanding Typed Alien-S (--target x86-64-none / aarch64-none) & --lean --alien-s:"),
    print("  --alien-s                 Explicit Typed Alien-S mode (implied on *-none; selects Alien-S in --lean)"),
    print("  --quoted-def <d1,d2,...>  Extract Typed Alien-S forms from 0-arg quoted defs in --file (repeatable)"),
    print("  --out-bin <path>          Emit flat position-independent machine code bytes"),
    print("  --emit-symmap <path>      Emit deterministic symbol/layout/reloc/SHA-256 manifest (.json for JSON)"),
    print("  --emit-mir <path>         Emit canonical post-RA MIR dump"),
    print("  --base-addr <addr>        Page-aligned virtual load address for --out-elf (decimal or 0x-hex)"),
    print("  --phys-addr <addr>        Page-aligned physical load address for --out-elf (required for high-half VA)"),
    print("  --entry <leaf>            Entry leaf name for --out-elf e_entry (default: first leaf)"),
    print("  --section <name>          Executable section name for --out-obj (default: .text)"),
    print("  --sym-prefix <pfx>        Optional symbol prefix for emitted ELF/C/symmap leaf names"),
    print("  --leaf-align <1|4|16|32|64> Per-leaf alignment in bytes (default: 32; 1 rejected on aarch64-none)"),
    print("  --trap-mode <inline|extern|sym:NAME> Bounds-trap lowering (default: inline; extern/sym: --out-obj only)"),
    print("  --allow-priv-isa          Permit target-matching privileged ISA intrinsics (off by default)"),
    print("  --allow-fp-simd           Permit hardware popcnt in non-ISR leaves (off by default)"),
    print("  --ir-verify-bin <path>    Path to native alien-ir-verify binary for --verify-ir"),
    print("  --source <file[:d1,...]>  Repeatable multi-source input for --lean --alien-s (excludes --file)"),
    print("  --standalone-leaves       Allow standalone runtime-leaf quoted defs in --lean --alien-s"),
    print("  --roots <a,b,...>         Extract only listed roots and transitive callees in --lean --alien-s"),
    print("  --emit-prelude            Emit versioned Init-only AlienSModel.lean prelude in --lean --alien-s"),
    print("  --import-prelude          Import shared prelude module in --lean --alien-s"),
    print("  --prelude-module <Mod>    Override imported prelude module name (requires --import-prelude)"),
    print("  --mmio-model <trace|ram>  MMIO semantics for --lean --alien-s (default: trace)"),
    print("  --isa-oracle <x86-64|aarch64> Target-gated privileged ISA oracle for --lean --alien-s"),
    print("  --model-unchecked-as-checked Model at-unchecked as checked loads in --lean --alien-s"),
    print("  --check                   Drift-check extracted Lean output against --out in --lean --alien-s"),
    print("  --verify-lean             Run Lean elaboration check on extracted output in --lean --alien-s"),
    print("  --lean-exe <path>         Path to lean executable forwarded as alien-lean --lean <path>"),
    0.

%% Map any internal CLI options key back to its user-facing flag spelling for fail-closed diagnostics.
% -spec xac_fs_flag_name(xac_opts(), string()) -> string().
xac_fs_flag_name(Opts, K) ->
    case (K =:= "bin") of
        true -> "--out-elf";
        false -> case (K =:= "manifest") of
            true -> "--aln-manifest";
            false -> case (K =:= "o2") of
                true -> "-O2";
                false -> case (K =:= "o1-set") of
                    true -> "-O1";
                    false -> case (K =:= "debug-info") of
                        true -> "-g";
                        false -> case (K =:= "warn-mask") of
                            true -> "--warn";
                            false -> case (K =:= "warn-error") of
                                true -> "-Werror";
                                false -> case (K =:= "runtime-set") of
                                    true -> "--runtime";
                                    false -> case (K =:= "quoted-defs-rev") of
                                        true -> "--quoted-def";
                                        false -> case (K =:= "sources-rev") of
                                            true -> "--source";
                                            false -> case (K =:= "debug-prefix-map-rev") of
                                                true -> "--debug-prefix-map";
                                                false -> case (K =:= "target-set") of
                                                    true -> "--target";
                                                    false -> case (K =:= "freestanding") of
                                                        true -> "--freestanding";
                                                        false -> xac_flag_for_key(Opts, K)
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

%% Strict positive allowlist of CLI option keys permitted on freestanding (*-none) compile targets.
% -spec xac_fs_allowed_key_p(string()) -> boolean().
xac_fs_allowed_key_p(K) ->
    ((K =:= "target") orelse
        (K =:= "target-set") orelse
        (K =:= "alien-s") orelse
        (K =:= "file") orelse
        (K =:= "orig-file") orelse
        (K =:= "quoted-defs-rev") orelse
        (K =:= "o1-set") orelse
        (K =:= "o2") orelse
        (K =:= "caps") orelse
        (K =:= "compiler") orelse
        (K =:= "ir-verify-bin") orelse
        (K =:= "json") orelse
        (K =:= "out-obj") orelse
        (K =:= "bin") orelse
        (K =:= "out-bin") orelse
        (K =:= "emit-header") orelse
        (K =:= "emit-symmap") orelse
        (K =:= "emit-mir") orelse
        (K =:= "base-addr") orelse
        (K =:= "phys-addr") orelse
        (K =:= "entry") orelse
        (K =:= "section") orelse
        (K =:= "sym-prefix") orelse
        (K =:= "leaf-align") orelse
        (K =:= "trap-mode") orelse
        (K =:= "allow-priv-isa") orelse
        (K =:= "allow-fp-simd") orelse
        (K =:= "verify-ir")).

%% Find the first active option key from keys and return its user-facing flag spelling, or nil.
% local
% -spec xac_first_active_key(xac_opts(), xac_strlist()) -> any().
xac_first_active_key(Opts, Keys) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> nil;
        false -> case (not al_null(maps:get(al_car(Keys), Opts, nil))) of
            true -> xac_fs_flag_name(Opts, al_car(Keys));
            false -> xac_first_active_key(Opts, al_cdr(Keys))
        end
    end.

%% Reject freestanding-only or --lean --alien-s-only flags when invoked on a hosted target/mode.
% -spec xac_hosted_fs_flag_err(xac_opts()) -> any().
xac_hosted_fs_flag_err(Opts) ->
    FsF = xac_first_active_key(
        Opts,
        [
            "out-bin",
            "emit-symmap",
            "emit-mir",
            "base-addr",
            "phys-addr",
            "entry",
            "section",
            "sym-prefix",
            "leaf-align",
            "trap-mode",
            "allow-priv-isa",
            "allow-fp-simd",
            "ir-verify-bin"
        ]
    ),
    LnF = xac_first_active_key(
        Opts,
        [
            "sources-rev",
            "standalone-leaves",
            "roots",
            "emit-prelude",
            "import-prelude",
            "prelude-module",
            "mmio-model",
            "isa-oracle",
            "model-unchecked-as-checked",
            "check",
            "verify-lean",
            "lean-exe"
        ]
    ),
    case (not (FsF =:= nil orelse FsF =:= [])) of
        true -> al_cons("cli", (FsF ++ " is only valid with freestanding targets (--target x86-64-none or --target aarch64-none)"));
        false -> case al_truthy(maps:get("alien-s", Opts, nil)) of
            true -> al_cons("cli", "--alien-s requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s");
            false -> case (not al_null(maps:get("quoted-defs-rev", Opts, nil))) of
                true -> al_cons("cli", "--quoted-def requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s");
                false -> case (not (LnF =:= nil orelse LnF =:= [])) of
                    true -> al_cons("cli", (LnF ++ " requires --lean --alien-s"));
                    false -> nil
                end
            end
        end
    end.

%% Validate --leaf-align (1|4|16|32|64; 1 forbidden on aarch64-none).
% local
% -spec xac_fs_leaf_align_err(xac_opts()) -> any().
xac_fs_leaf_align_err(Opts) ->
    La = maps:get("leaf-align", Opts, nil),
    Tgt = xac_target_name(Opts),
    case (La =:= nil orelse La =:= []) of
        true -> nil;
        false -> case ((La =:= "1") andalso (Tgt =:= "aarch64-none")) of
            true -> "--leaf-align 1 is not supported on aarch64-none (minimum alignment is 4)";
            false -> case ((La =:= "1") orelse
                (La =:= "4") orelse
                (La =:= "16") orelse
                (La =:= "32") orelse
                (La =:= "64")) of
                true -> nil;
                false -> ("invalid --leaf-align value: " ++ La ++ " (expected 1, 4, 16, 32, or 64)")
            end
        end
    end.

%% Validate --trap-mode (inline, extern, or sym:<NAME>; extern/sym: allowed only with --out-obj).
% local
% -spec xac_fs_trap_mode_err(xac_opts()) -> any().
xac_fs_trap_mode_err(Opts) ->
    Tm = maps:get("trap-mode", Opts, nil),
    case ((Tm =:= nil orelse Tm =:= []) orelse (Tm =:= "inline")) of
        true -> nil;
        false -> case ((Tm =:= "extern") orelse
            (al_truthy(xac_starts_with_p(Tm, "sym:")) andalso
                (al_len(Tm) > 4) andalso
                (not al_truthy(xac_has_bad_path_ctrl_p(Tm))))) of
            true -> case al_null(maps:get("out-obj", Opts, nil)) of
                true -> ("--trap-mode " ++ Tm ++ " requires --out-obj");
                false -> case ((not al_null(maps:get("bin", Opts, nil))) orelse (not al_null(maps:get("out-bin", Opts, nil)))) of
                    true -> ("--trap-mode " ++ Tm ++ " cannot be combined with --out-elf or --out-bin");
                    false -> nil
                end
            end;
            false -> ("invalid --trap-mode value: " ++ Tm ++ " (expected inline, extern, or sym:<NAME>)")
        end
    end.

%% Validate a list of non-empty control-char-free string option keys, returning the first error or nil.
% local
% -spec xac_fs_check_str_opts(xac_opts(), xac_strlist()) -> any().
xac_fs_check_str_opts(Opts, Keys) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> nil;
        false ->
            K = al_car(Keys),
            V = maps:get(K, Opts, nil),
            case ((not (V =:= nil orelse V =:= [])) andalso
                ((al_len(V) =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(V)))) of
                true -> ("invalid " ++ xac_fs_flag_name(Opts, K) ++ " value (empty or contains control characters)");
                false -> xac_fs_check_str_opts(Opts, al_cdr(Keys))
            end
    end.

%% Validate all freestanding compile options against the Section 2.2 positive allowlist and flag dependencies.
% -spec xac_fs_validate_opts(xac_opts()) -> any().
xac_fs_validate_opts(Opts) ->
    Tgt = xac_target_name(Opts),
    Badk = xac_find_bad_opt_key(maps:keys(Opts), Opts, fun xac_fs_allowed_key_p/1),
    Caps = maps:get("caps", Opts, nil),
    HasPrimary = ((not al_null(maps:get("out-obj", Opts, nil))) orelse
        (not al_null(maps:get("bin", Opts, nil))) orelse
        (not al_null(maps:get("out-bin", Opts, nil)))),
    Serr = xac_fs_check_str_opts(Opts, ["base-addr", "phys-addr", "entry", "section"]),
    case (not (Badk =:= nil orelse Badk =:= [])) of
        true -> ("freestanding target " ++ Tgt ++ " does not support " ++ xac_fs_flag_name(Opts, Badk));
        false -> case ((not (Caps =:= nil orelse Caps =:= [])) andalso (not (Caps =:= "none"))) of
            true -> ("freestanding target " ++ Tgt ++ " only supports --caps none (got --caps " ++ Caps ++ ")");
            false -> case al_null(maps:get("file", Opts, nil)) of
                true -> "freestanding compilation requires --file <path>";
                false -> case ((al_len(maps:get("file", Opts, nil)) =:= 0) orelse
                    al_truthy(xac_has_bad_path_ctrl_p(maps:get("file", Opts, nil)))) of
                    true -> "invalid --file path";
                    false -> case (not al_truthy(HasPrimary)) of
                        true -> "freestanding compilation requires at least one primary output (--out-obj, --out-elf, or --out-bin)";
                        false -> case ((not al_null(maps:get("base-addr", Opts, nil))) andalso al_null(maps:get("bin", Opts, nil))) of
                            true -> "--base-addr requires --out-elf";
                            false -> case ((not al_null(maps:get("phys-addr", Opts, nil))) andalso al_null(maps:get("bin", Opts, nil))) of
                                true -> "--phys-addr requires --out-elf";
                                false -> case ((not al_null(maps:get("entry", Opts, nil))) andalso al_null(maps:get("bin", Opts, nil))) of
                                    true -> "--entry requires --out-elf";
                                    false -> case ((not al_null(maps:get("section", Opts, nil))) andalso al_null(maps:get("out-obj", Opts, nil))) of
                                        true -> "--section requires --out-obj";
                                        false -> case ((not al_null(maps:get("ir-verify-bin", Opts, nil))) andalso
                                            (not al_truthy(maps:get("verify-ir", Opts, nil)))) of
                                            true -> "--ir-verify-bin requires --verify-ir";
                                            false -> case (not al_null(xac_fs_leaf_align_err(Opts))) of
                                                true -> xac_fs_leaf_align_err(Opts);
                                                false -> case (not al_null(xac_fs_trap_mode_err(Opts))) of
                                                    true -> xac_fs_trap_mode_err(Opts);
                                                    false -> case (not (Serr =:= nil orelse Serr =:= [])) of
                                                        true -> Serr;
                                                        false -> case ((not al_null(maps:get("sym-prefix", Opts, nil))) andalso
                                                            al_truthy(xac_has_bad_path_ctrl_p(maps:get("sym-prefix", Opts, nil)))) of
                                                            true -> "invalid --sym-prefix value (contains control characters)";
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
                    end
                end
            end
        end
    end.

%% Extract the final filename component of a POSIX path.
% local
% -spec xac_fs_basename(string()) -> string().
xac_fs_basename(Path) ->
    N = al_len(Path),
    Idx = case (N > 0) of
        true -> xac_last_slash(Path, al_wrap((N - 1)));
        false -> -1
    end,
    case (Idx < 0) of
        true -> Path;
        false -> al_sub(Path, al_wrap((Idx + 1)), N)
    end.

%% Collect active freestanding outputs as #(key flag dest) entries in deterministic order.
% local
% -spec xac_fs_collect_specs(xac_opts(), list(xac_strpair()), list(list(any()))) -> list(list(any())).
xac_fs_collect_specs(Opts, Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Pairs),
            V = maps:get(al_car(P), Opts, nil),
            xac_fs_collect_specs(
                Opts,
                al_cdr(Pairs),
                case (V =:= nil orelse V =:= []) of
                    true -> Acc;
                    false -> al_cons(al_vec([al_car(P), al_cdr(P), V]), Acc)
                end
            )
    end.

%% Return active freestanding output specs across all 6 output flags.
% local
% -spec xac_fs_output_specs(xac_opts()) -> list(list(any())).
xac_fs_output_specs(Opts) ->
    xac_fs_collect_specs(
        Opts,
        [
            al_cons("out-obj", "--out-obj"),
            al_cons("bin", "--out-elf"),
            al_cons("out-bin", "--out-bin"),
            al_cons("emit-header", "--emit-header"),
            al_cons("emit-symmap", "--emit-symmap"),
            al_cons("emit-mir", "--emit-mir")
        ],
        nil
    ).

%% Check whether two paths refer to the same file via raw equality, canonicalized path, or hard link.
% !caps: (!fs-ro !exec !try)
% -spec xac_fs_paths_alias_p(string(), string()) -> boolean().
xac_fs_paths_alias_p(P1, P2) ->
    case (P1 =:= P2) of
        true -> true;
        false ->
            R1 = xac_realpath_missing(P1),
            R2 = xac_realpath_missing(P2),
            case (is_list(R1) andalso is_list(R2) andalso (R1 =:= R2)) of
                true -> true;
                false -> xac_output_alias_p(P1, P2)
            end
    end.

%% Validate each output path against empty/control bytes, trailing slashes, symlinks, and directories.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_fs_check_out_paths(list(list(any()))) -> any().
xac_fs_check_out_paths(Specs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> nil;
        false ->
            Sp = al_car(Specs),
            Flag = al_at(Sp, 1),
            OutP = al_at(Sp, 2),
            N = al_len(OutP),
            case ((N =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(OutP))) of
                true -> ("invalid " ++ Flag ++ " path: " ++ OutP);
                false -> case (al_at(OutP, al_wrap((N - 1))) =:= 47) of
                    true -> (Flag ++ " path is a directory: " ++ OutP);
                    false -> case al_truthy(begin
                        Bn = xac_fs_basename(OutP),
                        ((al_len(Bn) =:= 0) orelse (Bn =:= ".") orelse (Bn =:= ".."))
                    end) of
                        true -> ("invalid " ++ Flag ++ " path: " ++ OutP);
                        false -> Shit = xac_path_symlink_hit(OutP),
                        case (not (Shit =:= nil orelse Shit =:= [])) of
                            true -> ("Security error: refusing symlinked " ++ Flag ++ " path: " ++ Shit);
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
                                    false -> xac_fs_check_out_paths(al_cdr(Specs))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Compare one (flag . path) entry against every later entry for path aliasing.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_fs_check_alias_one(xac_strpair(), list(xac_strpair())) -> any().
xac_fs_check_alias_one(Entry, Rest) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> nil;
        false ->
            Other = al_car(Rest),
            case al_truthy(xac_fs_paths_alias_p(al_cdr(Entry), al_cdr(Other))) of
                true -> ("path alias: " ++ al_car(Entry) ++ " and " ++ al_car(Other) ++ " refer to the same path (" ++ al_cdr(Entry) ++ ")");
                false -> xac_fs_check_alias_one(Entry, al_cdr(Rest))
            end
    end.

%% Pairwise path-alias scan across all active input and output paths.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_fs_check_alias_loop(list(xac_strpair())) -> any().
xac_fs_check_alias_loop(Entries) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> nil;
        false ->
            E = xac_fs_check_alias_one(al_car(Entries), al_cdr(Entries)),
            case (not (E =:= nil orelse E =:= [])) of
                true -> E;
                false -> xac_fs_check_alias_loop(al_cdr(Entries))
            end
    end.

%% Convert #(key flag dest) output specs into (flag . dest) pairs for pairwise alias checking.
% local
% -spec xac_fs_specs_to_pairs(list(list(any())), list(xac_strpair())) -> list(xac_strpair()).
xac_fs_specs_to_pairs(Specs, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sp = al_car(Specs),
            xac_fs_specs_to_pairs(al_cdr(Specs), al_cons(al_cons(al_at(Sp, 1), al_at(Sp, 2)), Acc))
    end.

%% Check all freestanding output paths and pairwise aliases across --file and every requested output.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_fs_check_paths_and_aliases(xac_opts(), list(list(any()))) -> any().
xac_fs_check_paths_and_aliases(Opts, Specs) ->
    Oerr = xac_fs_check_out_paths(Specs),
    case (not (Oerr =:= nil orelse Oerr =:= [])) of
        true -> Oerr;
        false ->
            OutPairs = xac_fs_specs_to_pairs(Specs, nil),
            FileP = maps:get("file", Opts, nil),
            OrigF = maps:get("orig-file", Opts, nil),
            E1 = xac_fs_check_alias_loop(al_cons(al_cons("--file", FileP), OutPairs)),
            case ((not (E1 =:= nil orelse E1 =:= [])) orelse
                (OrigF =:= nil orelse OrigF =:= []) orelse
                (OrigF =:= FileP)) of
                true -> E1;
                false -> xac_fs_check_alias_one(al_cons("--file", OrigF), OutPairs)
            end
    end.

%% Check that no freestanding output path aliases a resolved tool binary (compiler or alien-ir-verify).
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_fs_check_tool_alias(list(list(any())), string(), string()) -> any().
xac_fs_check_tool_alias(Specs, ToolPath, Label) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> nil;
        false -> case al_truthy(xac_fs_paths_alias_p(al_at(al_car(Specs), 2), ToolPath)) of
            true -> (al_at(al_car(Specs), 1) ++ " aliases the " ++ Label ++ " binary (" ++ ToolPath ++ ")");
            false -> xac_fs_check_tool_alias(al_cdr(Specs), ToolPath, Label)
        end
    end.

%% Pre-dispatch freestanding validation hook called from xa-cli-main before hosted conflict checks.
% !caps: (!fs-ro !exec !try)
% -spec xac_fs_pre_err(xac_opts()) -> any().
xac_fs_pre_err(Opts) ->
    Verr = xac_fs_validate_opts(Opts),
    case (not (Verr =:= nil orelse Verr =:= [])) of
        true -> al_cons("cli", Verr);
        false ->
            Perr = xac_fs_check_paths_and_aliases(Opts, xac_fs_output_specs(Opts)),
            case (not (Perr =:= nil orelse Perr =:= [])) of
                true -> al_cons("cli", Perr);
                false -> nil
            end
    end.

%% Clean up every temporary staging directory in dirs.
% local
% !caps: !exec
% -spec xac_fs_rm_dirs(xac_strlist()) -> any().
xac_fs_rm_dirs(Dirs) ->
    case (Dirs =:= nil orelse Dirs =:= []) of
        true -> nil;
        false ->
            xac_rm_temp_dir(al_car(Dirs)),
            xac_fs_rm_dirs(al_cdr(Dirs))
    end.

%% Allocate private sibling staging dirs and paths (#(key flag dest staged)) for every requested output.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_fs_stage_alloc(list(list(any())), xac_strmap(), xac_strlist(), xac_strset(), list(list(any()))) -> xac_result(any()).
xac_fs_stage_alloc(Specs, Dmap, Dirs, Used, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> [true | al_cons(Dirs, lists:reverse(Acc))];
        false ->
            Sp = al_car(Specs),
            Dest = al_at(Sp, 2),
            Dkey = xac_dirname(Dest),
            Bn = xac_fs_basename(Dest),
            ExistingSd = maps:get(Dkey, Dmap, nil),
            ReuseOk = (is_list(ExistingSd) andalso (not maps:is_key(xac_path_join(ExistingSd, Bn), Used))),
            case al_truthy(ReuseOk) of
                true ->
                    Spath = xac_path_join(ExistingSd, Bn),
                    xac_fs_stage_alloc(
                        al_cdr(Specs),
                        Dmap,
                        Dirs,
                        al_put(Used, Spath, true),
                        al_cons(al_vec([al_at(Sp, 0), al_at(Sp, 1), Dest, Spath]), Acc)
                    );
                false ->
                    Dr = xac_build_staging_dir(Dest),
                    case al_null(al_car(Dr)) of
                        true ->
                            xac_fs_rm_dirs(Dirs),
                            Dr;
                        false ->
                            Sd = al_cdr(Dr),
                            Spath_1 = xac_path_join(Sd, Bn),
                            Dmap2 = case (ExistingSd =:= nil orelse ExistingSd =:= []) of
                                true -> al_put(Dmap, Dkey, Sd);
                                false -> Dmap
                            end,
                            xac_fs_stage_alloc(
                                al_cdr(Specs),
                                Dmap2,
                                al_cons(Sd, Dirs),
                                al_put(Used, Spath_1, true),
                                al_cons(al_vec([al_at(Sp, 0), al_at(Sp, 1), Dest, Spath_1]), Acc)
                            )
                    end
            end
    end.

%% Find the staged path for an output key in staged specs, or nil if absent.
% local
% -spec xac_fs_find_staged(list(list(any())), string()) -> any().
xac_fs_find_staged(Staged, Key) ->
    case (Staged =:= nil orelse Staged =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Staged), 0) =:= Key) of
            true -> al_at(al_car(Staged), 3);
            false -> xac_fs_find_staged(al_cdr(Staged), Key)
        end
    end.

%% Append repeated flag/value pairs onto a reversed argv accumulator in original CLI order.
% local
% -spec xac_fs_push_rep(xac_strlist(), string(), xac_strlist()) -> xac_strlist().
xac_fs_push_rep(Rev, Flag, Items) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Rev;
        false -> xac_fs_push_rep([al_car(Items) | al_cons(Flag, Rev)], Flag, al_cdr(Items))
    end.

%% Append staged output flag/path pairs onto a reversed argv accumulator.
% local
% -spec xac_fs_push_staged(xac_strlist(), list(list(any()))) -> xac_strlist().
xac_fs_push_staged(Rev, Staged) ->
    case (Staged =:= nil orelse Staged =:= []) of
        true -> Rev;
        false ->
            Sp = al_car(Staged),
            xac_fs_push_staged([al_at(Sp, 3) | al_cons(al_at(Sp, 1), Rev)], al_cdr(Staged))
    end.

%% Append a list of optional (key . flag) string options onto a reversed argv accumulator.
% local
% -spec xac_fs_push_kvs(xac_opts(), list(xac_strpair()), xac_strlist()) -> xac_strlist().
xac_fs_push_kvs(Opts, Pairs, Rev) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Rev;
        false ->
            P = al_car(Pairs),
            xac_fs_push_kvs(
                Opts,
                al_cdr(Pairs),
                xac_push_opt_kv(Rev, al_cdr(P), maps:get(al_car(P), Opts, nil))
            )
    end.

%% Append a list of optional (key . flag) boolean options onto a reversed argv accumulator.
% local
% -spec xac_fs_push_flags(xac_opts(), list(xac_strpair()), xac_strlist()) -> xac_strlist().
xac_fs_push_flags(Opts, Pairs, Rev) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Rev;
        false ->
            P = al_car(Pairs),
            xac_fs_push_flags(
                Opts,
                al_cdr(Pairs),
                xac_push_opt_flag(Rev, al_cdr(P), maps:get(al_car(P), Opts, nil))
            )
    end.

%% Build the compiler argv for freestanding xa-compile-air-obj-cli using staged output paths.
% local
% -spec xac_fs_compile_argv(xac_opts(), string(), list(list(any())), any()) -> xac_strlist().
xac_fs_compile_argv(Opts, Compiler, Staged, TmpMir) ->
    R0 = lists:reverse([
    Compiler,
    "--call",
    "xa-compile-air-obj-cli",
    "--",
    "--target",
    xac_target_name(Opts),
    "--file",
    maps:get("file", Opts, nil)
]),
    R1 = xac_push_opt_flag(R0, "--alien-s", maps:get("alien-s", Opts, nil)),
    R2 = xac_fs_push_rep(R1, "--quoted-def", lists:reverse(al_map_get_or(Opts, "quoted-defs-rev", nil))),
    R3 = xac_push_opt_kv(
        al_cons(case al_truthy(maps:get("o2", Opts, nil)) of
            true -> "-O2";
            false -> "-O1"
        end, R2),
        "--caps",
        maps:get("caps", Opts, nil)
    ),
    R4 = xac_fs_push_staged(R3, Staged),
    _Th1 = case (not (TmpMir =:= nil orelse TmpMir =:= [])) of
        true -> xac_push_opt_kv(R4, "--emit-mir", TmpMir);
        false -> R4
    end,
    _Th2 = xac_fs_push_kvs(
        Opts,
        [
            al_cons("base-addr", "--base-addr"),
            al_cons("phys-addr", "--phys-addr"),
            al_cons("entry", "--entry"),
            al_cons("section", "--section"),
            al_cons("sym-prefix", "--sym-prefix"),
            al_cons("leaf-align", "--leaf-align"),
            al_cons("trap-mode", "--trap-mode")
        ],
        _Th1
    ),
    _Th3 = xac_fs_push_flags(
        Opts,
        [
            al_cons("allow-priv-isa", "--allow-priv-isa"),
            al_cons("allow-fp-simd", "--allow-fp-simd"),
            al_cons("verify-ir", "--verify-ir")
        ],
        _Th2
    ),
    lists:reverse(_Th3).

%% Confirm every requested output was written as a regular staged file before publication.
% local
% !caps: (!fs-ro !try)
% -spec xac_fs_check_staged_files(list(list(any()))) -> any().
xac_fs_check_staged_files(Staged) ->
    case (Staged =:= nil orelse Staged =:= []) of
        true -> nil;
        false -> case (not al_truthy(xac_regular_file_p(al_at(al_car(Staged), 3)))) of
            true -> ("compiler produced no output for " ++ al_at(al_car(Staged), 1));
            false -> xac_fs_check_staged_files(al_cdr(Staged))
        end
    end.

%% Publish every staged output to its destination via atomic sys-rename.
% local
% !caps: (!fs !try)
% -spec xac_fs_publish_staged(list(list(any()))) -> any().
xac_fs_publish_staged(Staged) ->
    case (Staged =:= nil orelse Staged =:= []) of
        true -> nil;
        false -> case (not al_truthy(sys_rename(al_at(al_car(Staged), 3), al_at(al_car(Staged), 2)))) of
            true -> ("could not publish output: " ++ al_at(al_car(Staged), 2));
            false -> xac_fs_publish_staged(al_cdr(Staged))
        end
    end.

%% Run independent Tier-B alien-ir-verify over the staged MIR dump before publishing any output.
% local
% !caps: (!io !fs !exec !try)
% -spec xac_fs_run_ir_verify(xac_opts(), string(), string(), integer()) -> xac_result(integer()).
xac_fs_run_ir_verify(Opts, IrvBin, MirPath, T0) ->
    case (not al_truthy(xac_regular_file_p(MirPath))) of
        true -> al_cons(nil, xac_err_opts(Opts, "verify-ir", "compiler produced no MIR dump for --verify-ir", 1, T0));
        false ->
            R0 = lists:reverse([IrvBin, "--target", xac_target_name(Opts), "--air-file", MirPath, "--strict-unpriv"]),
            Ex = sys_exec(
                lists:reverse(xac_push_opt_flag(R0, "--allow-priv-isa", maps:get("allow-priv-isa", Opts, nil))),
                ""
            ),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            Nrc = xac_norm_rc(Rc),
            case (Rc =:= 0) of
                true -> al_cons(true, 0);
                false ->
                    Frc = case (Nrc =:= 0) of
                        true -> 1;
                        false -> Nrc
                    end,
                    al_cons(nil, case al_truthy(maps:get("json", Opts, nil)) of
    true -> xac_emit_json_err("verify-ir", xac_pick_err_msg(Out, Err, "alien-ir-verify failed"), Frc, T0);
    false ->
        xac_forward_io(Out, Err),
        Frc
end)
            end
    end.

%% Execute staged freestanding compile, optional independent MIR verification, and atomic publication.
% local
% !caps: (!io !fs !exec !try)
% -spec xac_fs_exec_staged(xac_opts(), string(), any(), list(list(any())), xac_strlist(), any(), integer()) -> integer().
xac_fs_exec_staged(Opts, Compiler, IrvBin, Staged, AllDirs, TmpMir, T0) ->
    Ex = sys_exec(xac_fs_compile_argv(Opts, Compiler, Staged, TmpMir), ""),
    Rc = al_nth(0, Ex),
    Out = al_nth(1, Ex),
    Err = al_nth(2, Ex),
    case (not (Rc =:= 0)) of
        true ->
            xac_fs_rm_dirs(AllDirs),
            xac_emit_build_fail(Opts, Out, Err, Rc, "freestanding compilation failed", T0);
        false ->
            MissErr = xac_fs_check_staged_files(Staged),
            case (not (MissErr =:= nil orelse MissErr =:= [])) of
                true ->
                    xac_fs_rm_dirs(AllDirs),
                    case al_truthy(maps:get("json", Opts, nil)) of
                        true -> xac_emit_json_err("compile", xac_pick_err_msg(Out, Err, MissErr), 1, T0);
                        false ->
                            xac_forward_io(Out, Err),
                            xac_err(MissErr)
                    end;
                false ->
                    MirPath = case TmpMir of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xac_fs_find_staged(Staged, "emit-mir")
                    end,
                    IvRes = case al_truthy(maps:get("verify-ir", Opts, nil)) of
                        true -> xac_fs_run_ir_verify(Opts, IrvBin, MirPath, T0);
                        false -> al_cons(true, 0)
                    end,
                    case al_null(al_car(IvRes)) of
                        true ->
                            xac_fs_rm_dirs(AllDirs),
                            al_cdr(IvRes);
                        false ->
                            PubErr = xac_fs_publish_staged(Staged),
                            xac_fs_rm_dirs(AllDirs),
                            case (not (PubErr =:= nil orelse PubErr =:= [])) of
                                true -> xac_err_opts(Opts, "compile", PubErr, 1, T0);
                                false ->
                                    Primary = case maps:get("out-obj", Opts, nil) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case maps:get("bin", Opts, nil) of
                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                _ ->
                                                    maps:get("out-bin", Opts, nil)
                                            end
                                    end,
                                    xac_emit_build_ok(Opts, Primary, "freestanding", Err, T0),
                                    0
                            end
                    end
            end
    end.

%% Top-level freestanding target dispatcher: validate allowlist/aliases, resolve tools, stage, verify, and publish.
% !caps: (!io !fs !exec !try)
% -spec xac_dispatch_freestanding(xac_opts(), string(), integer()) -> integer().
xac_dispatch_freestanding(Opts, SelfDir, T0) ->
    Pre = xac_fs_pre_err(Opts),
    case (not (Pre =:= nil orelse Pre =:= [])) of
        true -> xac_err_opts(Opts, al_car(Pre), al_cdr(Pre), 1, T0);
        false ->
            FileP = maps:get("file", Opts, nil),
            case (not al_truthy(xac_regular_file_p(FileP))) of
                true -> xac_err_opts(Opts, "cli", ("input file not found: " ++ FileP), 1, T0);
                false ->
                    Specs = xac_fs_output_specs(Opts),
                    xac_let_ok_with(
                        e(xac_err_opts(Opts, "compile", e, 1, T0)),
                        (compiler(xac_resolve_compiler(Opts, SelfDir)))(),
                        xac_let_ok_with(
                            e(xac_err_opts(Opts, "verify-ir", e, 1, T0)),
                            (irv_bin(
                                case al_truthy(maps:get("verify-ir", Opts, nil)) of
                                    true -> xac_resolve_ir_verify_bin(Opts, SelfDir);
                                    false -> [true]
                                end
                            ))(),
                            begin
                                TErr = case xac_fs_check_tool_alias(Specs, compiler, "compiler") of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case is_list('irv-bin') of
                                            true -> xac_fs_check_tool_alias(Specs, 'irv-bin', "ir verifier");
                                            false -> nil
                                        end
                                end,
                                case (not (TErr =:= nil orelse TErr =:= [])) of
                                    true -> xac_err_opts(Opts, "compile", TErr, 1, T0);
                                    false ->
                                        xac_let_ok_with(
                                            e(xac_err_opts(Opts, "compile", e, 1, T0)),
                                            (st_pair(xac_fs_stage_alloc(Specs, #{}, nil, #{}, nil)))(),
                                            begin
                                                Sdirs = al_car('st-pair'),
                                                Staged = al_cdr('st-pair'),
                                                xac_let_ok_with(
                                                    e(
                                                        begin
                                                            xac_fs_rm_dirs(Sdirs),
                                                            xac_err_opts(Opts, "compile", e, 1, T0)
                                                        end
                                                    ),
                                                    (tmir(
                                                        case (al_truthy(maps:get("verify-ir", Opts, nil)) andalso al_null(maps:get("emit-mir", Opts, nil))) of
                                                            true ->
                                                                xac_let_ok(
                                                                    (mdir(xac_mktemp_dir("xa_cli_fs_mir")))(),
                                                                    [true | al_cons(mdir, xac_path_join(mdir, "verify.mir"))]
                                                                );
                                                            false -> [true]
                                                        end
                                                    ))(),
                                                    begin
                                                        AllDirs = case (tmir =:= nil orelse tmir =:= []) of
                                                            true -> Sdirs;
                                                            false -> al_cons(al_car(tmir), Sdirs)
                                                        end,
                                                        TmpMir = case (tmir =:= nil orelse tmir =:= []) of
                                                            true -> nil;
                                                            false -> al_cdr(tmir)
                                                        end,
                                                        xac_fs_exec_staged(Opts, compiler, 'irv-bin', Staged, AllDirs, TmpMir, T0)
                                                    end
                                                )
                                            end
                                        )
                                end
                            end
                        )
                    )
            end
    end.

%% Positive allowlist of CLI option keys permitted for --lean --alien-s passthrough.
% -spec xac_lean_alien_s_allowed_key_p(string()) -> boolean().
xac_lean_alien_s_allowed_key_p(K) ->
    ((K =:= "lean") orelse
        (K =:= "alien-s") orelse
        (K =:= "file") orelse
        (K =:= "orig-file") orelse
        (K =:= "sources-rev") orelse
        (K =:= "quoted-defs-rev") orelse
        (K =:= "standalone-leaves") orelse
        (K =:= "roots") orelse
        (K =:= "lean-out") orelse
        (K =:= "lean-out-flag") orelse
        (K =:= "lean-module") orelse
        (K =:= "emit-prelude") orelse
        (K =:= "import-prelude") orelse
        (K =:= "prelude-module") orelse
        (K =:= "mmio-model") orelse
        (K =:= "isa-oracle") orelse
        (K =:= "model-unchecked-as-checked") orelse
        (K =:= "check") orelse
        (K =:= "verify-lean") orelse
        (K =:= "lean-exe") orelse
        (K =:= "lean-bin") orelse
        (K =:= "stats") orelse
        (K =:= "target") orelse
        (K =:= "target-set") orelse
        (K =:= "json")).

%% Validate --target and --isa-oracle consistency for --lean --alien-s (accepting only *-none targets).
% local
% -spec xac_lean_alien_s_target_err(xac_opts()) -> any().
xac_lean_alien_s_target_err(Opts) ->
    Tgt = maps:get("target", Opts, nil),
    Oracle = maps:get("isa-oracle", Opts, nil),
    case ((not (Oracle =:= nil orelse Oracle =:= [])) andalso
        (not (Oracle =:= "x86-64")) andalso
        (not (Oracle =:= "aarch64"))) of
        true -> ("invalid --isa-oracle value: " ++ Oracle ++ " (expected x86-64 or aarch64)");
        false -> case (Tgt =:= nil orelse Tgt =:= []) of
            true -> nil;
            false -> case (not al_truthy(xac_freestanding_target_p(Opts))) of
                true -> ("--lean --alien-s does not support hosted --target " ++ Tgt ++ " (use x86-64-none or aarch64-none)");
                false -> case ((Tgt =:= "x86-64-none") andalso (Oracle =:= "aarch64")) of
                    true -> "--target x86-64-none conflicts with --isa-oracle aarch64";
                    false -> case ((Tgt =:= "aarch64-none") andalso (Oracle =:= "x86-64")) of
                        true -> "--target aarch64-none conflicts with --isa-oracle x86-64";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Find the last index `<= i` of byte `b` in string `s`, or `-1` when absent.
% local
% -spec xac_rfind_byte(string(), integer(), integer()) -> integer().
xac_rfind_byte(S, I, B) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= B) of
            true -> I;
            false -> xac_rfind_byte(S, al_wrap((I - 1)), B)
        end
    end.

%% Extract the file path prefix from a --source <path[:defs]> entry (splitting at the last `:`) and check if it aliases out-p.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_lean_sources_alias_err(xac_strlist(), string()) -> any().
xac_lean_sources_alias_err(Srcs, OutP) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> nil;
        false ->
            S = al_car(Srcs),
            Colon = xac_rfind_byte(S, al_wrap((al_len(S) - 1)), 58),
            P = case (Colon > 0) of
                true -> al_sub(S, 0, Colon);
                false -> S
            end,
            case (al_truthy(xac_fs_paths_alias_p(S, OutP)) orelse al_truthy(xac_fs_paths_alias_p(P, OutP))) of
                true -> ("path alias: --source and --out refer to the same path (" ++ P ++ ")");
                false -> xac_lean_sources_alias_err(al_cdr(Srcs), OutP)
            end
    end.

%% Validate all --lean --alien-s options fail-closed (rejecting --opt, --no-typecheck, --strict-types, hosted --target).
% !caps: (!fs-ro !exec !try)
% -spec xac_lean_alien_s_pre_err(xac_opts()) -> any().
xac_lean_alien_s_pre_err(Opts) ->
    Terr = xac_lean_alien_s_target_err(Opts),
    Badk = xac_find_bad_opt_key(maps:keys(Opts), Opts, fun xac_lean_alien_s_allowed_key_p/1),
    Mmio = maps:get("mmio-model", Opts, nil),
    FileP = maps:get("file", Opts, nil),
    Srcs = maps:get("sources-rev", Opts, nil),
    OutP = maps:get("lean-out", Opts, nil),
    Serr = xac_fs_check_str_opts(Opts, ["roots", "prelude-module", "lean-exe"]),
    case al_truthy(maps:get("no-typecheck", Opts, nil)) of
        true -> al_cons("lean", "--lean --alien-s cannot be combined with --no-typecheck");
        false -> case al_truthy(maps:get("strict-types", Opts, nil)) of
            true -> al_cons("lean", "--lean --alien-s cannot be combined with --strict-types");
            false -> case al_truthy(maps:get("opt", Opts, nil)) of
                true -> al_cons("lean", "--lean --alien-s cannot be combined with --opt");
                false -> case (not (Terr =:= nil orelse Terr =:= [])) of
                    true -> al_cons("lean", Terr);
                    false -> case (not (Badk =:= nil orelse Badk =:= [])) of
                        true -> al_cons("lean", ("--lean --alien-s cannot be combined with " ++ xac_fs_flag_name(Opts, Badk)));
                        false -> case (not (Serr =:= nil orelse Serr =:= [])) of
                            true -> al_cons("lean", Serr);
                            false -> case ((not (Mmio =:= nil orelse Mmio =:= [])) andalso
                                (not (Mmio =:= "trace")) andalso
                                (not (Mmio =:= "ram"))) of
                                true -> al_cons("lean", ("invalid --mmio-model value: " ++ Mmio ++ " (expected trace or ram)"));
                                false -> case ((not al_null(maps:get("prelude-module", Opts, nil))) andalso
                                    (not al_truthy(maps:get("import-prelude", Opts, nil)))) of
                                    true -> al_cons("lean", "--prelude-module requires --import-prelude");
                                    false -> case ((not (FileP =:= nil orelse FileP =:= [])) andalso (not (Srcs =:= nil orelse Srcs =:= []))) of
                                        true -> al_cons("lean", "--file and --source are mutually exclusive");
                                        false -> case ((not al_truthy(maps:get("emit-prelude", Opts, nil))) andalso
                                            (FileP =:= nil orelse FileP =:= []) andalso
                                            (Srcs =:= nil orelse Srcs =:= [])) of
                                            true -> al_cons("lean", "--lean --alien-s requires --file <path>, --source <spec>, or --emit-prelude");
                                            false -> case (al_truthy(maps:get("check", Opts, nil)) andalso (OutP =:= nil orelse OutP =:= [])) of
                                                true -> al_cons("lean", "--check requires --out <path>");
                                                false -> case ((not al_null(maps:get("lean-out-flag", Opts, nil))) andalso
                                                    (not (maps:get("lean-out-flag", Opts, nil) =:= "--out"))) of
                                                    true -> al_cons("lean", ("--lean --alien-s accepts only --out (got " ++ maps:get("lean-out-flag", Opts, nil) ++ ")"));
                                                    false -> case ((not (OutP =:= nil orelse OutP =:= [])) andalso
                                                        ((al_len(OutP) =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(OutP)))) of
                                                        true -> al_cons("lean", ("invalid --out path: " ++ OutP));
                                                        false -> case ((not (OutP =:= nil orelse OutP =:= [])) andalso
                                                            (not al_truthy(maps:get("check", Opts, nil))) andalso
                                                            (not al_null(xac_path_symlink_hit(OutP)))) of
                                                            true -> al_cons("lean", ("Security error: refusing symlinked --out path: " ++ xac_path_symlink_hit(OutP)));
                                                            false -> case ((not (OutP =:= nil orelse OutP =:= [])) andalso
                                                                (not al_truthy(maps:get("check", Opts, nil))) andalso
                                                                al_truthy(begin
                                                                    St = xac_try_stat(OutP),
                                                                    case al_truthy(St) of true -> al_nth(3, St); false -> nil end
                                                                end)) of
                                                                true -> al_cons("lean", ("--out path is a directory: " ++ OutP));
                                                                false -> case ((not (FileP =:= nil orelse FileP =:= [])) andalso
                                                                    (not (OutP =:= nil orelse OutP =:= [])) andalso
                                                                    al_truthy(xac_fs_paths_alias_p(FileP, OutP))) of
                                                                    true -> al_cons("lean", ("path alias: --file and --out refer to the same path (" ++ FileP ++ ")"));
                                                                    false -> case ((not (Srcs =:= nil orelse Srcs =:= [])) andalso
                                                                        (not (OutP =:= nil orelse OutP =:= [])) andalso
                                                                        (not al_null(xac_lean_sources_alias_err(Srcs, OutP)))) of
                                                                        true -> al_cons("lean", xac_lean_sources_alias_err(Srcs, OutP));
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
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Build direct alien-lean argv for --lean --alien-s (mapping --lean-exe to alien-lean --lean and forwarding --target as --isa-oracle).
% local
% -spec xac_lean_alien_s_argv(xac_opts(), string()) -> xac_strlist().
xac_lean_alien_s_argv(Opts, LeanBin) ->
    R0 = lists:reverse([LeanBin, "--alien-s"]),
    R1 = xac_push_opt_kv(R0, "--file", maps:get("file", Opts, nil)),
    R2 = xac_fs_push_rep(R1, "--source", lists:reverse(al_map_get_or(Opts, "sources-rev", nil))),
    Tgt = maps:get("target", Opts, nil),
    Oracle = case maps:get("isa-oracle", Opts, nil) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Tgt =:= "x86-64-none") of
                true -> "x86-64";
                false -> case (Tgt =:= "aarch64-none") of
                    true -> "aarch64";
                    false -> nil
                end
            end
    end,
    Opts2 = case (Oracle =:= nil orelse Oracle =:= []) of
        true -> Opts;
        false -> al_put(Opts, "isa-oracle", Oracle)
    end,
    _Th1 = nil,
    _Th2 = al_map_get_or(Opts, "quoted-defs-rev", _Th1),
    _Th3 = lists:reverse(_Th2),
    _Th4 = xac_fs_push_rep(R2, "--quoted-def", _Th3),
    _Th5 = xac_fs_push_kvs(
        Opts2,
        [
            al_cons("roots", "--roots"),
            al_cons("lean-out", "--out"),
            al_cons("lean-module", "--module"),
            al_cons("prelude-module", "--prelude-module"),
            al_cons("mmio-model", "--mmio-model"),
            al_cons("isa-oracle", "--isa-oracle"),
            al_cons("lean-exe", "--lean")
        ],
        _Th4
    ),
    _Th6 = xac_fs_push_flags(
        Opts,
        [
            al_cons("standalone-leaves", "--standalone-leaves"),
            al_cons("emit-prelude", "--emit-prelude"),
            al_cons("import-prelude", "--import-prelude"),
            al_cons("model-unchecked-as-checked", "--model-unchecked-as-checked"),
            al_cons("check", "--check"),
            al_cons("verify-lean", "--verify-lean"),
            al_cons("stats", "--stats")
        ],
        _Th5
    ),
    lists:reverse(_Th6).

%% Handle --lean --alien-s directly by forwarding all Typed Alien-S flags to build/alien-lean.
% !caps: (!io !fs !exec !try)
% -spec xac_do_lean_alien_s(xac_opts(), string(), integer()) -> integer().
xac_do_lean_alien_s(Opts, SelfDir, T0) ->
    Pre = xac_lean_alien_s_pre_err(Opts),
    case (not (Pre =:= nil orelse Pre =:= [])) of
        true -> xac_err_opts(Opts, al_car(Pre), al_cdr(Pre), 1, T0);
        false ->
            FileP = maps:get("file", Opts, nil),
            case ((not (FileP =:= nil orelse FileP =:= [])) andalso (not al_truthy(xac_regular_file_p(FileP)))) of
                true -> xac_err_opts(Opts, "lean", ("input file not found: " ++ FileP), 1, T0);
                false ->
                    xac_let_ok_with(
                        e(xac_err_opts(Opts, "lean", e, 1, T0)),
                        (lean_bin(xac_resolve_lean_bin(Opts, SelfDir)))(),
                        begin
                            Ex = sys_exec(xac_lean_alien_s_argv(Opts, 'lean-bin'), ""),
                            Rc = al_nth(0, Ex),
                            Out = al_nth(1, Ex),
                            Err = al_nth(2, Ex),
                            Nrc = xac_norm_rc(Rc),
                            Label = case xac_orig_label(Opts, "file") of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    ""
                            end,
                            case al_truthy(maps:get("json", Opts, nil)) of
                                true ->
                                    case (Rc =:= 0) of
                                        true ->
                                            print(
                                                bytes_concat(
                                                    [
                                                        "{\"ok\":true,\"stage\":\"lean\",\"file\":",
                                                        xac_json_str(Label),
                                                        ",\"stdout\":",
                                                        xac_json_str(Out),
                                                        ",\"stderr\":",
                                                        xac_json_str(Err),
                                                        ",\"rc\":0,\"ms\":",
                                                        xac_format_ms((sys_time_ns() - T0)),
                                                        "}"
                                                    ]
                                                )
                                            ),
                                            0;
                                        false -> xac_emit_json_err("lean", xac_pick_err_msg(Out, Err, "alien-lean failed"), Nrc, T0)
                                    end;
                                false ->
                                    xac_forward_io(Out, Err),
                                    Nrc
                            end
                        end
                    )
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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

