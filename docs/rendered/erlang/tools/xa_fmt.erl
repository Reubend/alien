% [Alien pure view (erlang) | 21 fns, 0 structs | 11 effectful]
% effects: sys-exec=22
-module(alien_mod).
-export([xaf_write_stdout/1, xaf_not_regular_p/1, xaf_sh_portable_fns/0, xaf_atomic_script/0, xaf_write_atomic/2, xaf_read_source_safe/1, xaf_process_files/5, xaf_parse_cli_files/2, xaf_disc_value_missing_p/1, xaf_parse_cli/7, xaf_usage_line/0, xaf_print_help/0, xaf_cli_error/1, xaf_cli_config/1, xaf_cli_mode_error/6, xaf_st_self_test_conflict_p/1, xaf_st_cli_discovery_modes/0, xa_cli_main/0]).

%% Write formatted source bytes directly to stdout (fd 1) without appending an extraneous trailing newline.
% !caps: !io
% -spec xaf_write_stdout(string()) -> any().
xaf_write_stdout(S) ->
    case (al_len(S) =:= 0) of
        true -> nil;
        false -> write_stdout(S)
    end.

%% POSIX shell helper checking that no ancestor directory or leaf of `$1` is a symlink (allowing macOS /tmp and /var via os_lnk).
% local
% -spec xaf_sh_chk_pfx() -> string().
xaf_sh_chk_pfx() ->
    "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ".

%% Check via shell test whether a path is a symlink, traverses a symlinked ancestor, or is a non-regular file so `-i` refuses to clobber it.
% !caps: !exec
% -spec xaf_not_regular_p(string()) -> boolean().
xaf_not_regular_p(Path) ->
    Ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            ("PATH=/usr/bin:/bin; " ++ xaf_sh_portable_fns() ++ xaf_sh_chk_pfx() ++ "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then exit 0; else exit 1; fi"),
            "_",
            Path
        ],
        ""
    ),
    (al_nth(0, Ex) =:= 0).

%% POSIX shell prelude shared with alien/alien-run (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
%% runs GNU `stat -c FMT` or the BSD `stat -f` translation, `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`),
%% and `cp_mode` copies a mode (`chmod --reference`); the other helpers are unused here.
% -spec xaf_sh_portable_fns() -> string().
xaf_sh_portable_fns() ->
    "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#??}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#??}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; ".

%% Return the POSIX shell script that safely writes via temp-file + chmod + atomic rename with symlink/ancestor/hardlink/RO guards.
% -spec xaf_atomic_script() -> string().
xaf_atomic_script() ->
    ("PATH=/usr/bin:/bin; " ++ xaf_sh_portable_fns() ++ xaf_sh_chk_pfx() ++ "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then echo \"alien-fmt: refusing to overwrite symlink or non-regular file: $1\" >&2; exit 1; fi; if [ \"$(st %h -- \"$1\")\" != 1 ]; then echo \"alien-fmt: refusing to rewrite a file with multiple hard links (rename would break the link): $1\" >&2; exit 1; fi; case \"$(st %A -- \"$1\")\" in ??w*) ;; *) echo \"alien-fmt: refusing to overwrite a read-only file: $1\" >&2; exit 1;; esac; d=$(dirname -- \"$1\"); b=$(basename -- \"$1\"); t=$(mktemp -- \"$d/.${b}.fmt.XXXXXX\") || exit 1; cat > \"$t\" && cp_mode \"$1\" \"$t\" && mv_t \"$t\" \"$1\" || { rm -f -- \"$t\"; exit 1; }").

%% Print a runtime diagnostic to stderr without a Lisp backtrace and return exit code 1.
% local
% !caps: !io
% -spec xaf_fail(string()) -> integer().
xaf_fail(Msg) ->
    print_err(Msg),
    1.

%% Atomically replace a regular file in place with formatted output via `xaf-atomic-script`, returning (values ok err).
% !caps: (!fs !exec)
% -spec xaf_write_atomic(string(), string()) -> any().
xaf_write_atomic(Path, Out) ->
    Ex = sys_exec(["/bin/sh", "-c", xaf_atomic_script(), "_", Path], Out),
    Rc = al_nth(0, Ex),
    case (Rc =:= 0) of
        true -> {values, true, nil};
        false -> {values, nil, ("alien-fmt write error for " ++ Path ++ ": " ++ xaf_trim_right(al_nth(2, Ex)))}
    end.

%% Safely read a regular file under `xa-try`, rejecting stat errors, directories, FIFOs, and non-regular files.
% !caps: (!fs-ro !try)
% -spec xaf_read_source_safe(string()) -> any().
xaf_read_source_safe(Path) ->
    StR = al_try(fun() -> sys_stat(Path) end),
    case (not ((is_tuple(StR) andalso element(1, StR) =:= al_vec) andalso (al_at(StR, 0) =:= ok))) of
        true ->
            {values, nil, ("cannot stat " ++ Path ++ ": " ++ al_str(case (is_tuple(StR) andalso element(1, StR) =:= al_vec) of
    true -> al_at(StR, 1);
    false -> StR
end))};
        false ->
            St = al_at(StR, 1),
            case (St =:= nil orelse St =:= []) of
                true -> {values, nil, ("cannot read " ++ Path ++ ": file not found")};
                false -> case al_truthy(al_nth(3, St)) of
                    true -> {values, nil, ("cannot read " ++ Path ++ ": is a directory")};
                    false -> case (not ((al_nth(2, St) band 61440) =:= 32768)) of
                        true -> {values, nil, ("cannot read " ++ Path ++ ": not a regular file")};
                        false -> Rd = al_try(fun() -> read_file(Path) end),
                        case ((is_tuple(Rd) andalso element(1, Rd) =:= al_vec) andalso (al_at(Rd, 0) =:= ok)) of
                            true -> {values, true, al_at(Rd, 1)};
                            false ->
                                {values, nil, ("cannot read " ++ Path ++ ": " ++ al_str(case (is_tuple(Rd) andalso element(1, Rd) =:= al_vec) of
    true -> al_at(Rd, 1);
    false -> Rd
end))}
                        end
                    end
                end
            end
    end.

%% Format, check, or atomically rewrite each CLI input file while enforcing comment preservation.
% !caps: (!io !fs !exec !try)
% -spec xaf_process_files(xaf_strlist(), any(), any(), list(), integer()) -> integer().
xaf_process_files(Files, InPlace, CheckOnly, Flags, ChangedCnt) ->
    case (Files =:= nil orelse Files =:= []) of
        true ->
            case (al_truthy(CheckOnly) andalso (ChangedCnt > 0)) of
                true -> xaf_fail(("alien-fmt --check: " ++ al_str(ChangedCnt) ++ " file(s) need formatting"));
                false -> 0
            end;
        false ->
            Path = al_car(Files),
            case (al_truthy(InPlace) andalso al_truthy(xaf_not_regular_p(Path))) of
                true -> xaf_fail(("alien-fmt: refusing to format symlink or non-regular file in place: " ++ Path));
                false ->
                    {values, Rok, Src} = xaf_read_source_safe(Path),
                    case (Rok =:= nil orelse Rok =:= []) of
                        true -> xaf_fail(("alien-fmt: " ++ Src));
                        false ->
                            {values, Ok, Chg, Out} = xaf_format_source(Src, Flags),
                            case (Ok =:= nil orelse Ok =:= []) of
                                true -> xaf_fail(("alien-fmt parse error in " ++ Path ++ ": " ++ Chg));
                                false -> case ((not (Src =:= Out)) andalso (not al_truthy(xaf_check_comments_preserved(Src, Out)))) of
                                    true -> xaf_fail(("alien-fmt internal error: comment drift in " ++ Path));
                                    false -> case al_truthy(CheckOnly) of
                                        true -> case al_truthy(Chg) of
                                            true ->
                                                print(("[DIFF] " ++ Path)),
                                                xaf_process_files(al_cdr(Files), InPlace, CheckOnly, Flags, al_wrap((ChangedCnt + 1)));
                                            false -> xaf_process_files(al_cdr(Files), InPlace, CheckOnly, Flags, ChangedCnt)
                                        end;
                                        false -> case al_truthy(InPlace) of
                                            true -> case al_truthy(Chg) of
                                                true ->
                                                    {values, Wok, Werr} = xaf_write_atomic(Path, Out),
                                                    case (Wok =:= nil orelse Wok =:= []) of
                                                        true -> xaf_fail(Werr);
                                                        false ->
                                                            print(("[FMT] " ++ Path ++ " (" ++ al_str(al_len(Src)) ++ " -> " ++ al_str(al_len(Out)) ++ " B)")),
                                                            xaf_process_files(al_cdr(Files), InPlace, CheckOnly, Flags, al_wrap((ChangedCnt + 1)))
                                                    end;
                                                false -> xaf_process_files(al_cdr(Files), InPlace, CheckOnly, Flags, ChangedCnt)
                                            end;
                                            false -> HasMore = (not al_null(al_cdr(Files))),
                                            case (al_truthy(HasMore) andalso (al_len(Out) > 0) andalso (not (al_at(Out, -1) =:= 10))) of
                                                true -> xaf_write_stdout((Out ++ "\n"));
                                                false -> xaf_write_stdout(Out)
                                            end,
                                            xaf_process_files(al_cdr(Files), InPlace, CheckOnly, Flags, ChangedCnt)
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Collect all remaining arguments after `--` as literal file paths.
% -spec xaf_parse_cli_files(xaf_strlist(), xaf_strlist()) -> xaf_strlist().
xaf_parse_cli_files(Args, Files) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Files);
        false -> xaf_parse_cli_files(al_cdr(Args), al_cons(al_car(Args), Files))
    end.

%% Treat a following option as a missing discovery value, not as a prefix or number.
xaf_disc_value_missing_p(Args) ->
    case al_null(al_cdr(Args)) of
        true -> true;
        false ->
            Next = al_car(al_cdr(Args)),
            ((Next =:= "-i") orelse
                (Next =:= "-h") orelse
                ((al_len(Next) >= 2) andalso (al_at(Next, 0) =:= 45) andalso (al_at(Next, 1) =:= 45)))
    end.

%% Parse CLI flags (`-i`, `--check`, `--self-test`, `--no-*`, `--fold-*`, `--discover-*`) and file arguments.
%% Slot 6 of dcfg records explicit tuning (slots 4/5 track higher-order vs standard discovery), independently of the tuning values or the discovery mode.
xaf_parse_cli(Args, InPlace, CheckOnly, SelfTest, Flags, Dcfg, Files) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_vec([InPlace, CheckOnly, SelfTest, Flags, lists:reverse(Files), Dcfg]);
        false ->
            A = al_car(Args),
            case (A =:= "--") of
                true -> al_vec([InPlace, CheckOnly, SelfTest, Flags, xaf_parse_cli_files(al_cdr(Args), Files), Dcfg]);
                false -> case ((A =:= "-h") orelse (A =:= "--help")) of
                    true -> al_vec([help, nil, nil, Flags, nil, Dcfg]);
                    false -> case ((A =:= "-i") orelse (A =:= "--in-place")) of
                        true -> xaf_parse_cli(al_cdr(Args), true, CheckOnly, SelfTest, Flags, Dcfg, Files);
                        false -> case (A =:= "--check") of
                            true -> xaf_parse_cli(al_cdr(Args), InPlace, true, SelfTest, Flags, Dcfg, Files);
                            false -> case (A =:= "--self-test") of
                                true -> xaf_parse_cli(al_cdr(Args), InPlace, CheckOnly, true, Flags, Dcfg, Files);
                                false -> case (A =:= "--no-letstar") of
                                    true -> xaf_parse_cli(al_cdr(Args), InPlace, CheckOnly, SelfTest, al_put(Flags, 0, nil), Dcfg, Files);
                                    false -> case (A =:= "--no-thread") of
                                        true -> xaf_parse_cli(al_cdr(Args), InPlace, CheckOnly, SelfTest, al_put(Flags, 1, nil), Dcfg, Files);
                                        false -> case (A =:= "--no-cond") of
                                            true -> xaf_parse_cli(al_cdr(Args), InPlace, CheckOnly, SelfTest, al_put(Flags, 2, nil), Dcfg, Files);
                                            false -> case (A =:= "--no-and") of
                                                true -> xaf_parse_cli(al_cdr(Args), InPlace, CheckOnly, SelfTest, al_put(Flags, 3, nil), Dcfg, Files);
                                                false -> case (A =:= "--fold-macros") of
                                                    true -> xaf_parse_cli(al_cdr(Args), InPlace, CheckOnly, SelfTest, al_put(Flags, 4, true), Dcfg, Files);
                                                    false -> case (A =:= "--fold-discovered") of
                                                        true -> xaf_parse_cli(al_cdr(Args), InPlace, CheckOnly, SelfTest, al_put(Flags, 5, true), Dcfg, Files);
                                                        false -> case (A =:= "--discover-macros") of
                                                            true -> xaf_parse_cli(
                                                                al_cdr(Args),
                                                                InPlace,
                                                                CheckOnly,
                                                                SelfTest,
                                                                Flags,
                                                                al_put(al_put(Dcfg, 0, true), 5, true),
                                                                Files
                                                            );
                                                            false -> case (A =:= "--discover-higher-order") of
                                                                true -> xaf_parse_cli(
                                                                    al_cdr(Args),
                                                                    InPlace,
                                                                    CheckOnly,
                                                                    SelfTest,
                                                                    Flags,
                                                                    al_put(al_put(Dcfg, 0, true), 4, true),
                                                                    Files
                                                                );
                                                                false -> case (A =:= "--discover-prefix") of
                                                                    true -> case al_truthy(xaf_disc_value_missing_p(Args)) of
                                                                        true -> al_vec(['usage-error', "--discover-prefix requires an argument", nil, Flags, nil, Dcfg]);
                                                                        false ->
                                                                            Pfx = al_car(al_cdr(Args)),
                                                                            case (not al_truthy(xaf_disc_valid_prefix_p(Pfx))) of
                                                                                true -> al_vec(['usage-error', ("invalid --discover-prefix: " ++ Pfx), nil, Flags, nil, Dcfg]);
                                                                                false ->
                                                                                    xaf_parse_cli(
                                                                                        al_cdr(al_cdr(Args)),
                                                                                        InPlace,
                                                                                        CheckOnly,
                                                                                        SelfTest,
                                                                                        Flags,
                                                                                        al_put(al_put(Dcfg, 1, Pfx), 6, true),
                                                                                        Files
                                                                                    )
                                                                            end
                                                                    end;
                                                                    false -> case ((A =:= "--discover-min-gain") orelse (A =:= "--discover-max")) of
                                                                        true -> case al_truthy(xaf_disc_value_missing_p(Args)) of
                                                                            true -> al_vec(['usage-error', (A ++ " requires an argument"), nil, Flags, nil, Dcfg]);
                                                                            false ->
                                                                                {values, Ok, V} = xaf_disc_parse_nonneg_int(al_car(al_cdr(Args))),
                                                                                case (Ok =:= nil orelse Ok =:= []) of
                                                                                    true -> al_vec(['usage-error', ("invalid " ++ A ++ ": " ++ al_car(al_cdr(Args))), nil, Flags, nil, Dcfg]);
                                                                                    false ->
                                                                                        Slot = case (A =:= "--discover-min-gain") of
                                                                                            true -> 2;
                                                                                            false -> 3
                                                                                        end,
                                                                                        xaf_parse_cli(
                                                                                            al_cdr(al_cdr(Args)),
                                                                                            InPlace,
                                                                                            CheckOnly,
                                                                                            SelfTest,
                                                                                            Flags,
                                                                                            al_put(al_put(Dcfg, Slot, V), 6, true),
                                                                                            Files
                                                                                        )
                                                                                end
                                                                        end;
                                                                        false -> case ((al_len(A) > 1) andalso (al_at(A, 0) =:= 45)) of
                                                                            true -> al_vec(['usage-error', ("unknown option: " ++ A), nil, Flags, nil, Dcfg]);
                                                                            false -> xaf_parse_cli(al_cdr(Args), InPlace, CheckOnly, SelfTest, Flags, Dcfg, al_cons(A, Files))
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

%% Return the one-line CLI usage summary for `alien-fmt`.
% -spec xaf_usage_line() -> string().
xaf_usage_line() ->
    "Usage: alien-fmt [--self-test | -i | --check | --discover-macros | --discover-higher-order] [--no-letstar] [--no-thread] [--no-cond] [--no-and] [--fold-macros | --fold-discovered] [--discover-prefix <pfx>] [--discover-min-gain <n>] [--discover-max <n>] [--] <file.aln ...>".

%% Print full CLI help text describing formatting, folding, and discovery options.
% !caps: !io
% -spec xaf_print_help() -> integer().
xaf_print_help() ->
    print(xaf_usage_line()),
    print("  -i, --in-place   Rewrite files in place (atomic rename; refuses symlinks, non-regular files,"),
    print("                   read-only files and files with more than one hard link)"),
    print("  --check          Report files that need formatting; exit 1 if any"),
    print("  --self-test      Run the built-in self-test"),
    print("  --fold-macros    Fold repeated shapes into lib/macros.aln (Tier 1) and in-file macros (Tier 2) calls"),
    print("  --fold-discovered  Fold the macros defined at the top of the input (see --discover-macros) back into the code"),
    print("  --discover-macros / --discover-higher-order  Choose one; cannot combine with -i, --check, or formatting flags"),
    print("  --discover-prefix <pfx>, --discover-min-gain <n>, --discover-max <n>  Tune macro discovery"),
    print("  --help, -h       Show this help message"),
    0.

%% Reports CLI usage errors without a Lisp backtrace.
% !caps: !io
% -spec xaf_cli_error(string()) -> integer().
xaf_cli_error(Msg) ->
    print_err(("alien-fmt: " ++ Msg ++ " (try --help)")),
    2.

%% Parse argv using shared CLI defaults; discovery tracks explicit mode/tuning even when values equal defaults.
xaf_cli_config(Args) ->
    xaf_parse_cli(
        Args,
        nil,
        nil,
        nil,
        al_vec([true, true, true, true, nil, nil]),
        al_vec([nil, "auto-mac-", 25, 15, nil, nil, nil]),
        nil
    ).

%% Reject combinations that would silently ignore a requested CLI action or setting.
xaf_cli_mode_error(InPlace, CheckOnly, SelfTest, Flags, Dcfg, Files) ->
    Formatting = case (not al_truthy(al_at(Flags, 0))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_truthy(al_at(Flags, 1))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_truthy(al_at(Flags, 2))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (not al_truthy(al_at(Flags, 3))) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case al_at(Flags, 4) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            al_at(Flags, 5)
                                    end
                            end
                    end
            end
    end,
    NoPass = ((not al_truthy(al_at(Flags, 0))) orelse
        (not al_truthy(al_at(Flags, 1))) orelse
        (not al_truthy(al_at(Flags, 2))) orelse
        (not al_truthy(al_at(Flags, 3)))),
    Discovery = al_at(Dcfg, 0),
    Tuning = al_at(Dcfg, 6),
    case (al_truthy(SelfTest) andalso
        (al_truthy(InPlace) orelse
            al_truthy(CheckOnly) orelse
            al_truthy(Discovery) orelse
            al_truthy(Tuning) orelse
            al_truthy(Formatting) orelse
            (not (Files =:= nil orelse Files =:= [])))) of
        true -> "--self-test cannot be combined with formatting, discovery, or file arguments";
        false -> case (al_truthy(InPlace) andalso al_truthy(CheckOnly)) of
            true -> "-i/--in-place and --check are mutually exclusive";
            false -> case (al_truthy(al_at(Flags, 4)) andalso al_truthy(al_at(Flags, 5))) of
                true -> "--fold-macros and --fold-discovered are mutually exclusive";
                false -> case (al_truthy(al_at(Flags, 5)) andalso al_truthy(NoPass)) of
                    true -> "--fold-discovered cannot be combined with --no-* formatting flags";
                    false -> case (al_truthy(al_at(Dcfg, 4)) andalso al_truthy(al_at(Dcfg, 5))) of
                        true -> "--discover-macros and --discover-higher-order are mutually exclusive";
                        false -> case (al_truthy(Tuning) andalso (not al_truthy(Discovery))) of
                            true -> "discovery tuning requires --discover-macros or --discover-higher-order";
                            false -> case (al_truthy(Discovery) andalso
                                (al_truthy(InPlace) orelse al_truthy(CheckOnly) orelse al_truthy(Formatting))) of
                                true -> "macro discovery cannot be combined with -i/--in-place, --check, or formatting flags";
                                false -> case ((Files =:= nil orelse Files =:= []) andalso
                                    (al_truthy(InPlace) orelse
                                        al_truthy(CheckOnly) orelse
                                        al_truthy(Discovery) orelse
                                        al_truthy(Formatting))) of
                                    true -> "at least one input file is required";
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check self-test conflicts at the parser boundary to avoid recursively invoking the self-test on failure.
xaf_st_self_test_conflict_p(Args) ->
    Cfg = xaf_cli_config(al_cons("--self-test", Args)),
    (xaf_cli_mode_error(
    al_at(Cfg, 0),
    al_at(Cfg, 1),
    al_at(Cfg, 2),
    al_at(Cfg, 3),
    al_at(Cfg, 5),
    al_at(Cfg, 4)
) =:= "--self-test cannot be combined with formatting, discovery, or file arguments").

%% Checks that parse errors, --check diffs, and discovery parse errors exit 1 cleanly without a Lisp backtrace.
% local
% !caps: (!io !fs !exec !try)
% -spec xaf_st_cli_clean_errors(string()) -> boolean().
xaf_st_cli_clean_errors(Self) ->
    Mk = sys_exec(["mktemp", "-d", "/tmp/alien_fmt_ce_XXXXXX"], ""),
    RawTd = case (al_nth(0, Mk) =:= 0) of
        true -> al_nth(1, Mk);
        false -> ""
    end,
    Td = begin
        N = al_len(RawTd),
        case ((N > 0) andalso (al_at(RawTd, al_wrap((N - 1))) =:= 10)) of
            true -> al_sub(RawTd, 0, al_wrap((N - 1)));
            false -> RawTd
        end
    end,
    case (al_len(Td) =:= 0) of
        true -> nil;
        false ->
            BadF = (Td ++ "/bad.aln"),
            DirtyF = (Td ++ "/dirty.aln"),
            SymF = (Td ++ "/sym.aln"),
            RealD = (Td ++ "/reald"),
            SymD = (Td ++ "/symd"),
            AncF = (RealD ++ "/a.aln"),
            SymAncF = (SymD ++ "/a.aln"),
            _Md = sys_mkdir(RealD),
            _W1 = write_file(BadF, "(def f (x)\n"),
            _W2 = write_file(DirtyF, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n"),
            _W3 = write_file(AncF, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n"),
            _Ln = sys_exec(["/bin/ln", "-s", DirtyF, SymF], ""),
            _Ln2 = sys_exec(["/bin/ln", "-s", RealD, SymD], ""),
            RBad = sys_exec([Self, BadF], ""),
            RChk = sys_exec([Self, "--check", DirtyF], ""),
            RSym = sys_exec([Self, "-i", SymF], ""),
            RAnc = sys_exec([Self, "-i", SymAncF], ""),
            AncUntouched = (read_file(AncF) =:= "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n"),
            RDsc = sys_exec([Self, "--discover-macros", BadF], ""),
            _Rm = sys_exec(["rm", "-rf", "--", Td], ""),
            NoBt = fun(R) -> ((al_nth(0, R) =:= 1) andalso
                    (string_find(al_nth(2, R), "LispError", 0) < 0) andalso
                    (string_find(al_nth(2, R), "Backtrace:", 0) < 0)) end,
            Ok = case al_truthy(NoBt(RBad)) of
                true ->
                    case (string_find(al_nth(2, RBad), "parse error", 0) >= 0) of
                        true ->
                            case al_truthy(NoBt(RChk)) of
                                true ->
                                    case (string_find(al_nth(1, RChk), "[DIFF]", 0) >= 0) of
                                        true ->
                                            case al_truthy(NoBt(RSym)) of
                                                true ->
                                                    case (string_find(al_nth(2, RSym), "symlink", 0) >= 0) of
                                                        true ->
                                                            case al_truthy(NoBt(RAnc)) of
                                                                true ->
                                                                    case (string_find(al_nth(2, RAnc), "symlink", 0) >= 0) of
                                                                        true ->
                                                                            case al_truthy(AncUntouched) of true -> NoBt(RDsc); false -> nil end;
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
            print(
                (case al_truthy(Ok) of
                    true -> "  [PASS] ";
                    false -> "[FAIL] "
                end ++ "cli-clean-exit-1-no-backtrace")
            ),
            Ok
    end.

%% Checks that discovery cannot mask a conflicting check, rewrite, fold, or self-test request.
% !caps: (!io !fs !exec !try)
xaf_st_cli_discovery_modes() ->
    Self = sys_readlink("/proc/self/exe"),
    RCheck = sys_exec([Self, "--check", "--discover-macros", "unused.aln"], ""),
    RWrite = sys_exec([Self, "-i", "--discover-higher-order", "unused.aln"], ""),
    RFold = sys_exec([Self, "--fold-discovered", "--discover-macros", "unused.aln"], ""),
    RBoth = sys_exec([Self, "--discover-macros", "--discover-higher-order", "unused.aln"], ""),
    RReversed = sys_exec([Self, "--discover-higher-order", "--discover-macros", "unused.aln"], ""),
    RTuning = sys_exec([Self, "--discover-prefix", "foo", "unused.aln"], ""),
    REmpty = sys_exec([Self, "--check"], ""),
    RFmix1 = sys_exec([Self, "--fold-macros", "--fold-discovered", "unused.aln"], ""),
    RFmix2 = sys_exec([Self, "--fold-discovered", "--fold-macros", "unused.aln"], ""),
    RFno1 = sys_exec([Self, "--fold-discovered", "--no-letstar", "unused.aln"], ""),
    RFno2 = sys_exec([Self, "--no-letstar", "--fold-discovered", "unused.aln"], ""),
    Ok = case (al_nth(0, RCheck) =:= 2) of
        true ->
            case (string_find(al_nth(2, RCheck), "macro discovery cannot be combined", 0) >= 0) of
                true ->
                    case (al_nth(0, RWrite) =:= 2) of
                        true ->
                            case (string_find(al_nth(2, RWrite), "macro discovery cannot be combined", 0) >= 0) of
                                true ->
                                    case (al_nth(0, RFold) =:= 2) of
                                        true ->
                                            case (string_find(al_nth(2, RFold), "macro discovery cannot be combined", 0) >= 0) of
                                                true ->
                                                    case (al_nth(0, RBoth) =:= 2) of
                                                        true ->
                                                            case (string_find(al_nth(2, RBoth), "mutually exclusive", 0) >= 0) of
                                                                true ->
                                                                    case (al_nth(0, RReversed) =:= 2) of
                                                                        true ->
                                                                            case (al_nth(2, RReversed) =:= al_nth(2, RBoth)) of
                                                                                true ->
                                                                                    case (al_nth(0, RTuning) =:= 2) of
                                                                                        true ->
                                                                                            case (string_find(al_nth(2, RTuning), "discovery tuning requires", 0) >= 0) of
                                                                                                true ->
                                                                                                    case (al_nth(0, RFmix1) =:= 2) of
                                                                                                        true ->
                                                                                                            case (string_find(al_nth(2, RFmix1), "mutually exclusive", 0) >= 0) of
                                                                                                                true ->
                                                                                                                    case (al_nth(0, RFmix2) =:= 2) of
                                                                                                                        true ->
                                                                                                                            case (al_nth(2, RFmix2) =:= al_nth(2, RFmix1)) of
                                                                                                                                true ->
                                                                                                                                    case (al_nth(0, RFno1) =:= 2) of
                                                                                                                                        true ->
                                                                                                                                            case (string_find(al_nth(2, RFno1), "cannot be combined", 0) >= 0) of
                                                                                                                                                true ->
                                                                                                                                                    case (al_nth(0, RFno2) =:= 2) of
                                                                                                                                                        true ->
                                                                                                                                                            case (al_nth(2, RFno2) =:= al_nth(2, RFno1)) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xaf_st_self_test_conflict_p(["--discover-macros"])) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xaf_st_self_test_conflict_p(["--no-letstar"])) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xaf_st_self_test_conflict_p(["--discover-prefix", "foo"])) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xaf_st_self_test_conflict_p(["--discover-min-gain", "25"])) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    ((al_nth(0, REmpty) =:= 2) andalso
                                                                                                                                                                                                        (string_find(al_nth(2, REmpty), "at least one input file is required", 0) >= 0));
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
    print(
        (case al_truthy(Ok) of
            true -> "  [PASS] ";
            false -> "[FAIL] "
        end ++ "cli-discovery-modes-and-empty-check")
    ),
    case al_truthy(Ok) of true -> xaf_st_cli_clean_errors(Self); false -> nil end.

%% Top-level `alien-fmt` CLI entrypoint dispatching help, self-test, macro discovery, and file formatting.
% !caps: (!io !fs !exec !try)
% -spec xa_cli_main() -> integer().
xa_cli_main() ->
    Argv = sys_argv(),
    Args = case (Argv =:= nil orelse Argv =:= []) of
        true -> nil;
        false -> al_cdr(Argv)
    end,
    Cfg = xaf_cli_config(Args),
    InPlace = al_at(Cfg, 0),
    CheckOnly = al_at(Cfg, 1),
    SelfTest = al_at(Cfg, 2),
    Flags = al_at(Cfg, 3),
    Files = al_at(Cfg, 4),
    Dcfg = al_at(Cfg, 5),
    case (InPlace =:= help) of
        true -> xaf_print_help();
        false -> case (InPlace =:= 'usage-error') of
            true -> xaf_cli_error(CheckOnly);
            false -> Err = xaf_cli_mode_error(InPlace, CheckOnly, SelfTest, Flags, Dcfg, Files),
            case al_truthy(Err) of
                true -> xaf_cli_error(Err);
                false -> case al_truthy(SelfTest) of
                    true -> xaf_run_self_test();
                    false -> case (Files =:= nil orelse Files =:= []) of
                        true -> print(xaf_usage_line()),
                        0;
                        false -> case al_truthy(al_at(Dcfg, 0)) of
                            true -> xaf_discover_files(Files, Dcfg);
                            false -> xaf_process_files(
                                Files,
                                InPlace,
                                CheckOnly,
                                case al_truthy(al_at(Flags, 5)) of
                                    true -> al_vec([nil, nil, nil, nil, true, true]);
                                    false -> Flags
                                end,
                                0
                            )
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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

