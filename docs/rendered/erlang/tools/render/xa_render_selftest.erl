% [Alien pure view (erlang) | 93 fns, 0 structs | 70 effectful]
% effects: sys-exec=20
-module(alien_mod).
-export([xar_st_report/3, xar_exec_file_p/1, xar_trusted_sys_path_p/1, xar_which_loop/2, xar_which_local/1, xar_py310_ok_p/1, xar_which_py_loop/3, xar_which_py/0, xar_which/1, xar_trusted_cached_tool_p/2, xar_cache_dir_safe_p/1, xar_write_tool_cache/3, xar_which_cached/2, xar_td_of/1, xar_skip_td_of/1, xar_skip/3, xar_count_nl/3, xar_skip_count/1, xar_okstr/2, xar_exec_expect/7, xar_exec_expect_ok/7, xar_live_skip_note/2, xar_preflight_td/1, xar_preflight/0, xar_validate_py/1, xar_validate_js/1, xar_validate_ts/1, xar_validate_rust/2, xar_validate_go/1, xar_validate_erl/2, xar_validate_cpp/1, xar_compile_run_cpp/4, xar_st_synthetic_src/0, xar_trim_ws_end/2, xar_trim/1, xar_make_temp_dir/0, xar_rm_temp_dir/1, xar_st_synthetic/1, xar_st_effects_pure_by_default/1, xar_st_mini_alien/1, xar_st_typed_hints/1, xar_st_compact/0, xar_st_contracts/1, xar_st_adt_and_decreases/1, xar_st_security_fixes/1, xar_st_sprint234/1, xar_st_fid_src/0, xar_st_fidelity/1, xar_st_cf_kept/1, xar_st_cf_safe/1, xar_st_compact_fidelity/0, xar_st_mod_scope_and_refinements/1, xar_st_float_src/0, xar_st_float_literals/1, xar_st_float_check/5, xar_st_js_ints/1, xar_st_bytes_case/1, xar_st_shadowing/1, xar_st_thread_last/1, xar_rc_snippets/0, xar_rc_same/2, xar_rc_check/1, xar_rc_check_all/2, xar_rc_corpus_path/0, xar_rc_py_def_names/4, xar_rc_distinct_p/2, xar_st_reader_parity/1, xar_st_render_py/1, xar_st_run_py/5, xar_st_fix3/1, xar_st_sym_case/1, xar_st_docblocks/1, xar_st_go_check_one/3, xar_st_go/1, xar_st_erl/1, xar_st_compact_shadow_kept_p/1, xar_st_containers_and_helpers/1, xar_st_r4_10_match/1, xar_st_render_raises_p/2, xar_st_render_raises_all_p/2, xar_st_else_or_patterns/1, xar_st_r4_11_sem/1, xar_st_rev_parity/1, xar_st_sol_5_compact/0, xar_st_wave2_edge_checks/1]).

%% Assert that none of `needles` appear in pre-bound haystack `h`.
% @macro
xar_st_m_has_none_in(H, Needles) ->
    case (Needles =:= nil orelse Needles =:= []) of
        true -> ['not', nil];
        false ->
            case al_null(al_cdr(Needles)) of
                true -> ['not', ['xar-str-contains-p', H, al_car(Needles)]];
                false -> ['and', ['not', ['xar-str-contains-p', H, al_car(Needles)]], (['xar-st-m-has-none-in'] ++ [H] ++ al_cdr(Needles))]
            end
    end.

%% Evaluate `hay` once and assert that none of the listed substrings appear in it.
% @macro
xar_st_m_has_none(Hay, Needles) ->
    case (Needles =:= nil orelse Needles =:= []) of
        true -> [progn, Hay, ['not', nil]];
        false -> ['let', [['h#', Hay]], (['xar-st-m-has-none-in'] ++ ['h#'] ++ Needles)]
    end.

%% Evaluate `hay` once and check `(:has s1 ...)` and `(:no s1 ...)` substring assertions.
% @macro
xar_st_m_chk(Hay, Clauses) ->
    Go = fun(Self, H, Cls, Acc) -> case (Cls =:= nil orelse Cls =:= []) of
            true -> lists:reverse(Acc);
            false ->
                Cl = al_car(Cls),
                Chk = case (al_car(Cl) =:= ':no') of
                    true -> (['xar-st-m-has-none-in'] ++ [H] ++ al_cdr(Cl));
                    false -> (['xar-has-all-in'] ++ [H] ++ al_cdr(Cl))
                end,
                Self(Self, H, al_cdr(Cls), al_cons(Chk, Acc))
        end end,
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> [progn, Hay, ['not', nil]];
        false -> ['let', [['h#', Hay]], (['and'] ++ Go(Go, 'h#', Clauses, nil))]
    end.

%% Render `forms` to one or more targets `(var lang [ann])`, binding each output string in a flat `let`.
% @macro
xar_st_m_render(Forms, Specs, Body) ->
    Bforms = case (Body =:= nil orelse Body =:= []) of
        true -> [nil];
        false -> Body
    end,
    Go = fun(Self, F, Sp, Acc) -> case (Sp =:= nil orelse Sp =:= []) of
            true -> lists:reverse(Acc);
            false ->
                It = al_car(Sp),
                V = al_car(It),
                Lg = al_car(al_cdr(It)),
                An = case al_null(al_cdr(al_cdr(It))) of
                    true -> nil;
                    false -> al_car(al_cdr(al_cdr(It)))
                end,
                Self(Self, F, al_cdr(Sp), al_cons([V, ['xar-st-m-r', F, Lg, An]], Acc))
        end end,
    ['let', [['fs#', Forms]], (['let'] ++ [Go(Go, 'fs#', Specs, nil)] ++ Bforms)].

%% Render `forms` with original `src` to one or more targets, binding each output string in a flat `let`.
% @macro
xar_st_m_render_src(Src, Forms, Specs, Body) ->
    Bforms = case (Body =:= nil orelse Body =:= []) of
        true -> [nil];
        false -> Body
    end,
    Go = fun(Self, S, F, Sp, Acc) -> case (Sp =:= nil orelse Sp =:= []) of
            true -> lists:reverse(Acc);
            false ->
                It = al_car(Sp),
                V = al_car(It),
                Lg = al_car(al_cdr(It)),
                An = case al_null(al_cdr(al_cdr(It))) of
                    true -> nil;
                    false -> al_car(al_cdr(al_cdr(It)))
                end,
                Rhs = case (Lg =:= ':go') of
                    true -> ['xar-st-m-rgo', S, F, An];
                    false -> case (Lg =:= ':cmp-src') of
                        true -> ['xar-st-m-rcmp-src', S, F, case (An =:= nil orelse An =:= []) of
    true -> [map];
    false -> An
end];
                        false -> case (Lg =:= ':cmp') of
                            true -> ['xar-st-m-rcmp', F, case (An =:= nil orelse An =:= []) of
    true -> "";
    false -> An
end, [map]];
                            false -> ['xar-st-m-rs', S, F, Lg, An]
                        end
                    end
                end,
                Self(Self, S, F, al_cdr(Sp), al_cons([V, Rhs], Acc))
        end end,
    ['let', [['src#', Src], ['fs#', Forms]], (['let'] ++ [Go(Go, 'src#', 'fs#', Specs, nil)] ++ Bforms)].

%% Validate one or more `(ok-var err-var fname content kind)` specs in `td` with automatic unlink.
% @macro
xar_st_m_with_val(Td, Specs, Body) ->
    Bforms = case (Body =:= nil orelse Body =:= []) of
        true -> [nil];
        false -> Body
    end,
    Go = fun(Self, Tdv, Sp) -> case (Sp =:= nil orelse Sp =:= []) of
            true -> ([progn] ++ Bforms);
            false ->
                It = al_car(Sp),
                Okv = al_car(It),
                Errv = al_car(al_cdr(It)),
                Fn = al_car(al_cdr(al_cdr(It))),
                Cnt = al_car(al_cdr(al_cdr(al_cdr(It)))),
                Knd = al_car(al_cdr(al_cdr(al_cdr(al_cdr(It))))),
                [bind, [Okv, Errv], ['xar-st-m-val', Tdv, Fn, Cnt, Knd], Self(Self, Tdv, al_cdr(Sp))]
        end end,
    ['let', [['td#', Td]], Go(Go, 'td#', Specs)].

%% Format boolean diagnostic flags `((label expr) ...)` into `" k1=<t|nil> k2=<t|nil>..."`.
% @macro
xar_st_m_flags(Pairs) ->
    Go = fun(Self, Ps, Acc) -> case (Ps =:= nil orelse Ps =:= []) of
            true -> lists:reverse(Acc);
            false ->
                P = al_car(Ps),
                Self(Self, al_cdr(Ps), [['xar-st-m-tf', al_car(al_cdr(P))] | al_cons((" " ++ al_car(P) ++ "="), Acc)])
        end end,
    ([cat] ++ Go(Go, Pairs, nil)).

%% Format validator result triples `((label ok err) ...)` using `xar-okstr`.
% @macro
xar_st_m_okstrs(Triples) ->
    Go = fun(Self, Ts, First, Acc) -> case (Ts =:= nil orelse Ts =:= []) of
            true -> lists:reverse(Acc);
            false ->
                It = al_car(Ts),
                Lbl = case al_truthy(First) of
                    true -> (al_car(It) ++ "=");
                    false -> (" " ++ al_car(It) ++ "=")
                end,
                Self(Self, al_cdr(Ts), nil, [['xar-okstr', al_car(al_cdr(It)), al_car(al_cdr(al_cdr(It)))] | al_cons(Lbl, Acc)])
        end end,
    ([cat] ++ Go(Go, Triples, true, nil)).

%% Return `"t"` for truthy and `"nil"` for nil in self-test diagnostic strings.
% local
xar_st_m_tf(B) ->
    case al_truthy(B) of
        true -> "t";
        false -> "nil"
    end.

%% Render `forms` to `lang` and return only the rendered output string.
% local
xar_st_m_r(Forms, Lang, Ann) ->
    {values, Out, _D, _S, _I, _L} = xar_render_program(Forms, Lang, Ann),
    Out.

%% Render `forms` with original `src` to `lang` and return only the rendered output string.
% local
xar_st_m_rs(Src, Forms, Lang, Ann) ->
    {values, Out, _D, _S, _I, _L} = xar_render_program_src(Src, Forms, Lang, Ann),
    Out.

%% Render `forms` with original `src` to Go and return only the rendered output string.
% local
xar_st_m_rgo(Src, Forms, Ann) ->
    {values, Out, _D, _S, _I, _L} = xar_render_go_program_src(Src, Forms, Ann),
    Out.

%% Render `forms` with original `src` to Compact Alien and return only the rendered output string.
% local
xar_st_m_rcmp_src(Src, Forms, Docmap) ->
    {values, Out, _D, _S, _I, _L} = xar_render_compact_src(Src, Forms, Docmap),
    Out.

%% Render `forms` from AST to Compact Alien and return only the rendered output string.
% local
xar_st_m_rcmp(Forms, Pfx, Docmap) ->
    {values, Out, _D, _S, _I, _L} = xar_render_compact(Forms, Pfx, Docmap),
    Out.

%% Write `content` to `td/fname`, validate with `kind`, unlink temp files, and return `(values ok err)`.
% local
% !caps: (!io !fs !exec)
xar_st_m_val(Td, Fname, Content, Kind) ->
    P = xar_path_join(Td, Fname),
    write_file(P, Content),
    {values, Ok, Err} = case (Kind =:= "py") of
        true -> xar_validate_py(P);
        false -> case (Kind =:= "js") of
            true -> xar_validate_js(P);
            false -> case (Kind =:= "ts") of
                true -> xar_validate_ts(P);
                false -> case (Kind =:= "rust") of
                    true -> xar_validate_rust(P, Td);
                    false -> case (Kind =:= "go") of
                        true -> xar_validate_go(P);
                        false -> case (Kind =:= "erl") of
                            true -> xar_validate_erl(P, Td);
                            false -> xar_validate_cpp(P)
                        end
                    end
                end
            end
        end
    end,
    xar_safe_unlink(P),
    case ((Kind =:= "erl") andalso (al_len(Fname) > 4)) of
        true -> xar_safe_unlink(xar_path_join(Td, (al_sub(Fname, 0, al_wrap((al_len(Fname) - 4))) ++ ".beam")));
        false -> nil
    end,
    {values, Ok, Err}.

%% Print a `[PASS]` or `[FAIL]` self-test status line with optional detail text and return the boolean
%% outcome.
% !caps: !io
xar_st_report(Name, Ok, Detail) ->
    print(
        (case al_truthy(Ok) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ Name ++ case (al_len(Detail) =:= 0) of
            true -> "";
            false -> (" -- " ++ Detail)
        end)
    ),
    Ok.

%% ---- Optional-tool preflight (python3/node are OPTIONAL; missing => explicit [SKIP]) ----
%% sys-exec resolves bare names only in /usr/bin:/bin:/usr/local/bin: probe those dirs in that
%% exact order (preferring Python >= 3.10 for PEP 634 match/case checks) plus validated
%% $HOME/.local/bin and exec by absolute path. Skips are appended to <td>/skips.log.
% !caps: !fs-ro
xar_exec_file_p(P) ->
    St = sys_stat(P),
    ((not (St =:= nil orelse St =:= [])) andalso
        (not al_truthy(al_nth(3, St))) andalso
        (not ((al_nth(2, St) band 73) =:= 0))).

%% Check that a system directory/binary (e.g. /usr/local/bin/python3) is not world-writable and
%% (if group-writable) is owned by root or current user's group.
% !caps: !exec
xar_trusted_sys_path_p(P) ->
    ShCmd = "chk() { m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; [ \"$4\" = root ] || [ -O \"$1\" ] || return 1;; esac; return 0; }; d=$(dirname -- \"$1\"); [ -f \"$1\" ] && [ -x \"$1\" ] && chk \"$d\" && chk \"$1\"",
    Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", P], ""),
    (al_car(Ex) =:= 0).

%% Probe a list of standard binary directories for an executable regular file matching the requested
%% tool name.
% !caps: !fs-ro
xar_which_loop(Name, Dirs) ->
    case (Dirs =:= nil orelse Dirs =:= []) of
        true -> "";
        false ->
            P = (al_car(Dirs) ++ "/" ++ Name),
            case al_truthy(xar_exec_file_p(P)) of
                true -> P;
                false -> xar_which_loop(Name, al_cdr(Dirs))
            end
    end.

%% Safely locate an executable in `$HOME/.local/bin` only if both directory and binary pass ownership
%% and non-world-writable checks.
% !caps: !exec
xar_which_local(Name) ->
    ShCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac",
    Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Name], ""),
    case (al_car(Ex) =:= 0) of
        true -> al_car(al_cdr(Ex));
        false -> ""
    end.

%% Probe a candidate Python binary to ensure its version is >= 3.10 as required by rendered Python code.
% !caps: !exec
xar_py310_ok_p(P) ->
    Ex = sys_exec([P, "-c", "import sys; sys.exit(0 if sys.version_info >= (3, 10) else 1)"], ""),
    (al_car(Ex) =:= 0).

%% Scan candidate Python paths with executable and optional `/usr/local/` trust checks, preferring the first >= 3.10 interpreter while keeping an older fallback.
% !caps: (!fs-ro !exec)
xar_which_py_loop(Cands, FirstAny, CheckTrust) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> {values, nil, FirstAny};
        false ->
            P = al_car(Cands),
            case ((al_len(P) > 0) andalso
                al_truthy(xar_exec_file_p(P)) andalso
                ((not al_truthy(CheckTrust)) orelse
                    (not al_truthy(string_eq_at(P, 0, "/usr/local/"))) orelse
                    al_truthy(xar_trusted_sys_path_p(P)))) of
                true ->
                    case al_truthy(xar_py310_ok_p(P)) of
                        true -> {values, true, P};
                        false ->
                            xar_which_py_loop(
                                al_cdr(Cands),
                                case (FirstAny =:= "") of
                                    true -> P;
                                    false -> FirstAny
                                end,
                                CheckTrust
                            )
                    end;
                false -> xar_which_py_loop(al_cdr(Cands), FirstAny, CheckTrust)
            end
    end.

%% Resolve the best available `python3` binary across trusted system paths first, then user-owned `~/.local/bin` versioned candidates.
% !caps: (!fs-ro !exec)
xar_which_py() ->
    {values, Ok0, P0} = xar_which_py_loop(["/usr/bin/python3", "/bin/python3", "/usr/local/bin/python3"], "", true),
    case al_truthy(Ok0) of
        true -> P0;
        false ->
            LocCands = [
                xar_which_local("python3"),
                xar_which_local("python3.12"),
                xar_which_local("python3.11"),
                xar_which_local("python3.10")
            ],
            {values, _Ok1, P1} = xar_which_py_loop(LocCands, P0, nil),
            P1
    end.

%% Resolve an optional host tool (`python3`/`node`) to its absolute path across standard bin dirs and
%% validated `$HOME/.local/bin`.
% !caps: (!fs-ro !exec)
xar_which(Name) ->
    case (Name =:= "python3") of
        true -> xar_which_py();
        false ->
            P = xar_which_loop(Name, ["/usr/bin", "/bin", "/usr/local/bin"]),
            case (P =:= "") of
                true -> xar_which_local(Name);
                false -> P
            end
    end.

%% Verify that a cached tool path from the self-test temp directory still points to a trusted system or owned `~/.local/bin` executable.
% !caps: (!fs-ro !exec)
xar_trusted_cached_tool_p(Name, P) ->
    case (P =:= "") of
        true -> true;
        false -> case ((P =:= ("/usr/bin/" ++ Name)) orelse (P =:= ("/bin/" ++ Name))) of
            true -> xar_exec_file_p(P);
            false -> case (P =:= ("/usr/local/bin/" ++ Name)) of
                true -> case al_truthy(xar_exec_file_p(P)) of true -> xar_trusted_sys_path_p(P); false -> nil end;
                false -> case (Name =:= "python3") of
                    true -> ((P =:= xar_which_local("python3")) orelse
                        (P =:= xar_which_local("python3.12")) orelse
                        (P =:= xar_which_local("python3.11")) orelse
                        (P =:= xar_which_local("python3.10")));
                    false -> (P =:= xar_which_local(Name))
                end
            end
        end
    end.

%% Confirm that a self-test cache directory is a non-symlink, user-owned `0700` directory before trusting cached tool paths inside it.
% !caps: !exec
xar_cache_dir_safe_p(Td) ->
    ShCmd = "[ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -O \"$1\" ] && [ \"$(stat -c '%a' -- \"$1\" 2>/dev/null)\" = 700 ]",
    Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Td], ""),
    (al_car(Ex) =:= 0).

%% Atomically write a resolved tool path (`chmod 600` + rename) into `td` so parallel self-test workers skip redundant tool discovery.
% !caps: !exec
xar_write_tool_cache(Td, Name, P) ->
    ShCmd = "t=$(mktemp \"$1/.tmp.tool.XXXXXX\") || exit 1; printf '%s' \"$3\" > \"$t\" && chmod 600 -- \"$t\" && mv -f -- \"$t\" \"$1/tool_$2.path\" || { rm -f -- \"$t\"; exit 1; }",
    sys_exec(["/bin/sh", "-c", ShCmd, "_", Td, Name, P], "").

%% Read-only cached lookup inside self-test temp dir (written atomically by xar-preflight-td before
%% spawning workers). Strictly validates both td ownership/mode and the cached executable against
%% the trusted system/$HOME/.local/bin allowlist; refuses any untrusted path.
% !caps: (!fs !exec)
xar_which_cached(Name, RefPath) ->
    Td = xar_td_of(RefPath),
    Cf = case (Td =:= "") of
        true -> "";
        false -> (Td ++ "/tool_" ++ Name ++ ".path")
    end,
    case ((al_len(Cf) > 0) andalso
        (not al_null(sys_stat(Cf))) andalso
        al_truthy(xar_cache_dir_safe_p(Td))) of
        true ->
            P = read_file(Cf),
            case al_truthy(xar_trusted_cached_tool_p(Name, P)) of
                true -> P;
                false -> xar_which(Name)
            end;
        false -> xar_which(Name)
    end.

%% Extract the `xa_render_st_*` self-test temporary directory prefix from a test file path for skip
%% logging.
xar_td_of(Path) ->
    Pos = string_find(Path, "xa_render_st_", 0),
    case (Pos < 0) of
        true -> "";
        false ->
            Sl = string_find(Path, "/", Pos),
            case (Sl < 0) of
                true -> Path;
                false -> al_sub(Path, 0, Sl)
            end
    end.

%% Extract the enclosing self-test temp directory (including per-case `c_<idx>` subdirectories) from a path so `[SKIP]` notices log to the right `skips.log`.
xar_skip_td_of(Path) ->
    Pos = string_find(Path, "xa_render_st_", 0),
    case (Pos < 0) of
        true -> "";
        false ->
            Sl = string_find(Path, "/", Pos),
            case (Sl < 0) of
                true -> Path;
                false ->
                    Nxt = al_wrap((Sl + 1)),
                    case al_truthy(string_eq_at(Path, Nxt, "c_")) of
                        true ->
                            Sl2 = string_find(Path, "/", Nxt),
                            case (Sl2 < 0) of
                                true -> Path;
                                false -> al_sub(Path, 0, Sl2)
                            end;
                        false -> al_sub(Path, 0, Sl)
                    end
            end
    end.

%% Emit an explicit `[SKIP]` line for a missing optional tool and record it in the self-test
%% `skips.log`.
% !caps: (!io !fs)
xar_skip(Tool, Label, RefPath) ->
    Td = xar_skip_td_of(RefPath),
    print(("[SKIP] " ++ Label ++ ": " ++ Tool ++ " not found")),
    case (Td =:= "") of
        true -> nil;
        false ->
            Lp = (Td ++ "/skips.log"),
            Old = case al_null(sys_stat(Lp)) of
                true -> "";
                false -> read_file(Lp)
            end,
            write_file(Lp, (Old ++ Tool ++ "|" ++ Label ++ "\n"))
    end,
    nil.

%% Count newline characters in a string (used to tally recorded `[SKIP]` entries in `skips.log`).
xar_count_nl(S, Idx, Acc) ->
    case (Idx >= al_len(S)) of
        true -> Acc;
        false ->
            xar_count_nl(
                S,
                al_wrap((Idx + 1)),
                case (al_at(S, Idx) =:= 10) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Read `skips.log` from the self-test temp directory and return the total number of skipped
%% optional-tool checks.
% !caps: !fs
xar_skip_count(Td) ->
    Lp = (Td ++ "/skips.log"),
    case al_null(sys_stat(Lp)) of
        true -> 0;
        false -> xar_count_nl(read_file(Lp), 0, 0)
    end.

%% "t" / "nil" / "skip" for report details
xar_okstr(Ok, Err) ->
    case (Err =:= "SKIPPED") of
        true -> "skip";
        false -> case al_truthy(Ok) of
            true -> "t";
            false -> "nil"
        end
    end.

%% Run an optional tool and compare trimmed stdout against `want`, returning (values ok-p detail-str).
%% When `tool-path` is empty, logs `[SKIP]` and returns `(values t "SKIPPED")` without substituting expected stdout.
% !caps: (!io !fs !exec)
xar_exec_expect(ToolName, ToolPath, Argv, StdinS, Want, Label, RefPath) ->
    case (ToolPath =:= "") of
        true ->
            xar_skip(ToolName, Label, RefPath),
            {values, true, "SKIPPED"};
        false ->
            Res = sys_exec(Argv, StdinS),
            Rc = al_car(Res),
            Got = xar_trim(al_car(al_cdr(Res))),
            Err = xar_trim(al_nth(2, Res)),
            case ((Rc =:= 0) andalso (Got =:= Want)) of
                true -> {values, true, Got};
                false -> {values, nil, ("rc=" ++ al_str(Rc) ++ " got=" ++ Got ++ " err=" ++ Err)}
            end
    end.

%% Boolean form of `xar-exec-expect` for `let*` bindings: true when the live run matched `want` or the
%% optional tool is absent (an explicit `[SKIP]` is logged; expected stdout is never substituted).
% !caps: (!io !fs !exec)
xar_exec_expect_ok(ToolName, ToolPath, Argv, StdinS, Want, Label, RefPath) ->
    {values, Ok, _Det} = xar_exec_expect(ToolName, ToolPath, Argv, StdinS, Want, Label, RefPath),
    Ok.

%% Return a parenthetical note when either optional live-execution detail is "SKIPPED", or "" when both ran.
xar_live_skip_note(D1, D2) ->
    case ((D1 =:= "SKIPPED") orelse (D2 =:= "SKIPPED")) of
        true -> " (optional live exec SKIPPED)";
        false -> ""
    end.

%% Run dependency preflight for optional external validator tools, print availability, and cache resolved paths in `td` for parallel workers.
% !caps: (!io !fs !exec)
xar_preflight_td(Td) ->
    print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/rustc/g++/go/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---"),
    begin
        Py = xar_which("python3"),
        Nd = xar_which("node"),
        Tsc = xar_which("tsc"),
        Gf = xar_which("gofmt"),
        El = xar_which("erlc"),
        Erl = xar_which("erl"),
        Rs = xar_which("rustc"),
        Gp = xar_which("g++"),
        Go = xar_which("go"),
        Sw = xar_which("swiftc"),
        Kt = xar_which("kotlinc"),
        xar_write_tool_cache(Td, "go", Go),
        xar_write_tool_cache(Td, "python3", Py),
        xar_write_tool_cache(Td, "node", Nd),
        xar_write_tool_cache(Td, "tsc", Tsc),
        xar_write_tool_cache(Td, "gofmt", Gf),
        xar_write_tool_cache(Td, "erlc", El),
        xar_write_tool_cache(Td, "erl", Erl),
        xar_write_tool_cache(Td, "rustc", Rs),
        xar_write_tool_cache(Td, "g++", Gp),
        xar_write_tool_cache(Td, "swiftc", Sw),
        xar_write_tool_cache(Td, "kotlinc", Kt),
        print(
            ("  python3: " ++ case (Py =:= "") of
                true -> "MISSING";
                false -> Py
            end)
        ),
        print(
            ("  node: " ++ case (Nd =:= "") of
                true -> "MISSING";
                false -> Nd
            end)
        ),
        print(
            ("  tsc: " ++ case (Tsc =:= "") of
                true -> "MISSING";
                false -> Tsc
            end)
        ),
        print(
            ("  gofmt: " ++ case (Gf =:= "") of
                true -> "MISSING";
                false -> Gf
            end)
        ),
        print(
            ("  erlc: " ++ case (El =:= "") of
                true -> "MISSING";
                false -> El
            end)
        ),
        print(
            ("  erl: " ++ case (Erl =:= "") of
                true -> "MISSING";
                false -> Erl
            end)
        ),
        print(
            ("  rustc: " ++ case (Rs =:= "") of
                true -> "MISSING";
                false -> Rs
            end)
        ),
        print(
            ("  g++: " ++ case (Gp =:= "") of
                true -> "MISSING";
                false -> Gp
            end)
        ),
        print(
            ("  go: " ++ case (Go =:= "") of
                true -> "MISSING";
                false -> Go
            end)
        ),
        print(
            ("  swiftc: " ++ case (Sw =:= "") of
                true -> "MISSING";
                false -> Sw
            end)
        ),
        print(
            ("  kotlinc: " ++ case (Kt =:= "") of
                true -> "MISSING";
                false -> Kt
            end)
        )
    end,
    print("--- end preflight ---").

%% Print the startup dependency preflight banner reporting whether optional host validator tools
%% were found.
% !caps: (!io !fs-ro !exec)
xar_preflight() ->
    print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/g++/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---"),
    begin
        Py = xar_which("python3"),
        Nd = xar_which("node"),
        Tsc = xar_which("tsc"),
        Gf = xar_which("gofmt"),
        El = xar_which("erlc"),
        Erl = xar_which("erl"),
        Gp = xar_which("g++"),
        Sw = xar_which("swiftc"),
        Kt = xar_which("kotlinc"),
        print(
            ("  python3: " ++ case (Py =:= "") of
                true -> "MISSING";
                false -> Py
            end)
        ),
        print(
            ("  node: " ++ case (Nd =:= "") of
                true -> "MISSING";
                false -> Nd
            end)
        ),
        print(
            ("  tsc: " ++ case (Tsc =:= "") of
                true -> "MISSING";
                false -> Tsc
            end)
        ),
        print(
            ("  gofmt: " ++ case (Gf =:= "") of
                true -> "MISSING";
                false -> Gf
            end)
        ),
        print(
            ("  erlc: " ++ case (El =:= "") of
                true -> "MISSING";
                false -> El
            end)
        ),
        print(
            ("  erl: " ++ case (Erl =:= "") of
                true -> "MISSING";
                false -> Erl
            end)
        ),
        print(
            ("  g++: " ++ case (Gp =:= "") of
                true -> "MISSING";
                false -> Gp
            end)
        ),
        print(
            ("  swiftc: " ++ case (Sw =:= "") of
                true -> "MISSING";
                false -> Sw
            end)
        ),
        print(
            ("  kotlinc: " ++ case (Kt =:= "") of
                true -> "MISSING";
                false -> Kt
            end)
        )
    end,
    print("--- end preflight ---").

%% Syntax-check a rendered Python file via `python3 -c 'import ast...'`, returning `(values t
%% "SKIPPED")` if `python3` is absent.
% !caps: (!io !fs !exec)
xar_validate_py(Path) ->
    Py = xar_which_cached("python3", Path),
    case (Py =:= "") of
        true ->
            xar_skip("python3", ("python syntax check " ++ Path), Path),
            {values, true, "SKIPPED"};
        false ->
            Res = sys_exec([Py, "-c", "import ast, sys; ast.parse(open(sys.argv[1]).read())", Path], ""),
            {values, (al_car(Res) =:= 0), al_nth(2, Res)}
    end.

%% Syntax-check a rendered JS file via `node --check`, returning `(values t "SKIPPED")` if `node` is
%% absent.
% !caps: (!io !fs !exec)
xar_validate_js(Path) ->
    Node = xar_which_cached("node", Path),
    case (Node =:= "") of
        true ->
            xar_skip("node", ("javascript syntax check " ++ Path), Path),
            {values, true, "SKIPPED"};
        false ->
            Res = sys_exec([Node, "--check", Path], ""),
            {values, (al_car(Res) =:= 0), al_nth(2, Res)}
    end.

%% Validate rendered TypeScript via Node `stripTypeScriptTypes` plus ESM `--check`, returning
%% `(values t "SKIPPED")` if `node` or `stripTypeScriptTypes` is unavailable.
% !caps: (!io !fs !exec)
xar_validate_ts(Path) ->
    Node = xar_which_cached("node", Path),
    case (Node =:= "") of
        true ->
            xar_skip("node", ("typescript syntax check " ++ Path), Path),
            {values, true, "SKIPPED"};
        false ->
            JsCmd = ("const fs=require('fs'), m=require('module'), cp=require('child_process');" ++ "if(typeof m.stripTypeScriptTypes!=='function'){process.stdout.write('NO_STRIP_TS');process.exit(0);}" ++ "const out=m.stripTypeScriptTypes(fs.readFileSync(process.argv[1],'utf8'),{mode:'transform'});" ++ "const r=cp.spawnSync(process.execPath,['--input-type=module','--check'],{input:out,encoding:'utf8'});" ++ "if(r.status!==0){process.stderr.write(r.stderr||'esm check failed');process.exit(r.status||1);}"),
            Res = sys_exec([Node, "-e", JsCmd, Path], ""),
            case ((al_car(Res) =:= 0) andalso (al_nth(1, Res) =:= "NO_STRIP_TS")) of
                true ->
                    xar_skip("node(stripTypeScriptTypes)", ("typescript syntax check " ++ Path), Path),
                    {values, true, "SKIPPED"};
                false -> {values, (al_car(Res) =:= 0), al_nth(2, Res)}
            end
    end.

%% Validate self-contained rendered Rust via `rustc --edition=2021 --crate-type=lib --emit=metadata`,
%% returning `(values t "SKIPPED")` if `rustc` is absent.
% !caps: (!io !fs !exec)
xar_validate_rust(Path, Td) ->
    Rs = xar_which_cached("rustc", Path),
    case (Rs =:= "") of
        true ->
            xar_skip("rustc", ("rust syntax check " ++ Path), Path),
            {values, true, "SKIPPED"};
        false ->
            Rmeta = xar_path_join(Td, "check.rmeta"),
            Res = sys_exec([Rs, "--edition=2021", "--crate-type=lib", "--emit=metadata", "-o", Rmeta, Path], ""),
            xar_safe_unlink(Rmeta),
            {values, (al_car(Res) =:= 0), al_nth(2, Res)}
    end.

%% Validate rendered Go output syntax via `gofmt -e`, reporting an explicit `[SKIP]` when `gofmt` is absent.
% !caps: (!io !fs !exec)
xar_validate_go(Path) ->
    Gf = xar_which_cached("gofmt", Path),
    case (Gf =:= "") of
        true ->
            xar_skip("gofmt", "go syntax check", Path),
            {values, true, "SKIPPED"};
        false ->
            Res = sys_exec([Gf, "-e", Path], ""),
            {values, (al_car(Res) =:= 0), al_nth(2, Res)}
    end.

%% Validate rendered Erlang output by compiling with `erlc` into a temp directory, reporting an explicit `[SKIP]` when `erlc` is absent.
% !caps: (!io !fs !exec)
xar_validate_erl(Path, Td) ->
    Erlc = xar_which_cached("erlc", Path),
    case (Erlc =:= "") of
        true ->
            xar_skip("erlc", "erlang erlc check", Path),
            {values, true, "SKIPPED"};
        false ->
            Res = sys_exec([Erlc, "-o", Td, Path], ""),
            {values, (al_car(Res) =:= 0), (al_nth(1, Res) ++ al_nth(2, Res))}
    end.

%% Validate rendered C++20 output via `g++ -std=c++20 -Wall -Wextra -Werror -fsyntax-only`, reporting an explicit `[SKIP]` when `g++` is absent.
% !caps: (!io !fs !exec)
xar_validate_cpp(Path) ->
    Gpp = xar_which_cached("g++", Path),
    case (Gpp =:= "") of
        true ->
            xar_skip("g++", "c++20 syntax check", Path),
            {values, true, "SKIPPED"};
        false ->
            Res = sys_exec([Gpp, "-std=c++20", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", Path], ""),
            {values, (al_car(Res) =:= 0), al_nth(2, Res)}
    end.

%% Compile a rendered C++20 program with `tool` (`g++` or `clang++`) under `-std=c++20 -Wall -Wextra -Werror` and execute it, expecting exit 0 and `want-out`.
% !caps: (!io !fs !exec)
xar_compile_run_cpp(Tool, Path, Td, WantOut) ->
    Bin = xar_which_cached(Tool, Path),
    case (Bin =:= "") of
        true ->
            xar_skip(Tool, ("c++20 compile+run (" ++ Tool ++ ")"), Path),
            {values, true, "SKIPPED"};
        false ->
            Exe = xar_path_join(Td, ("run_" ++ Tool)),
            Cres = sys_exec([Bin, "-std=c++20", "-Wall", "-Wextra", "-Werror", Path, "-o", Exe], ""),
            case (not (al_car(Cres) =:= 0)) of
                true ->
                    xar_safe_unlink(Exe),
                    {values, nil, (Tool ++ " compile: " ++ al_nth(2, Cres))};
                false ->
                    Rres = sys_exec([Exe], ""),
                    xar_safe_unlink(Exe),
                    case ((al_car(Rres) =:= 0) andalso (al_nth(1, Rres) =:= WantOut)) of
                        true -> {values, true, ""};
                        false -> {values, nil, (Tool ++ " run rc=" ++ al_str(al_car(Rres)) ++ " out=" ++ al_nth(1, Rres) ++ " err=" ++ al_nth(2, Rres))}
                    end
            end
    end.

%% Synthetic Alien program exercising exports, structs, shadowing `let*`, `mv-let`, `case`, `cond`,
%% `match`, f64, vectors, and quotes.
xar_st_synthetic_src() ->
    ("(export calc-pt)\n" ++ "(defstruct pt x y)\n" ++ "(defstruct box tag inner)\n" ++ "(defun-local helper-inc (x)\n" ++ "  (let* ((x (fx+ x 1))\n" ++ "         (y (fx* x 2))\n" ++ "         (x (fx+ y 3)))\n" ++ "    x))\n" ++ "(defun match-stmt-demo (bx)\n" ++ "  (match bx\n" ++ "    ((box 'ok (pt px py)) (fx+ px py))\n" ++ "    (_ 0)))\n" ++ "(defun calc-pt (a b s m v)\n" ++ "  (let ((pt1 (make-pt a b))\n" ++ "        (a (fx+ a 10)))\n" ++ "    (mv-let (q r) (values (fx+ a b) (mod a 3))\n" ++ "      (let* ((fn (lambda (k) (fx+ k q)))\n" ++ "             (sub (slice s 0 2))\n" ++ "             (ch (char-code-at sub 0))\n" ++ "             (mv1 (map-put (make-map) 'k r))\n" ++ "             (has (map-has mv1 'k))\n" ++ "             (got (map-get mv1 'k))\n" ++ "             (v0 (vec-ref v 0))\n" ++ "             (fv (f64+ (f64 1) (f64 \"2.5\")))\n" ++ "             (c1 (case got ((0 1) 'low) (2 'two) (else 'other)))\n" ++ "             (c2 (cond ((null has) (error \"missing\")) ((fx> ch 0) (funcall fn r)) (t 0)))\n" ++ "             (m1 (match (make-box 'ok pt1)\n" ++ "                   ((box 'ok (pt px py)) (fx+ px py))\n" ++ "                   (_ (error \"bad box\")))))\n" ++ "        (let ((e1 (+ 1 (let ((z 2)) (if (fx= z 2) (fx+ m1 c2) (error \"never\"))))))\n" ++ "          (values e1 v0 fv c1 (helper-inc 4) #(1 2 3) '(a 1 \"x\")))))))\n").

%% Strip trailing ASCII whitespace and newlines from a string.
xar_trim_ws_end(S, I) ->
    case (I =< 0) of
        true -> "";
        false ->
            Cc = al_at(S, al_wrap((I - 1))),
            case ((Cc =:= 10) orelse (Cc =:= 13) orelse (Cc =:= 32) orelse (Cc =:= 9)) of
                true -> xar_trim_ws_end(S, al_wrap((I - 1)));
                false -> al_sub(S, 0, I)
            end
    end.

%% Convenience wrapper trimming trailing whitespace from a string (e.g. `sys-exec` stdout).
xar_trim(S) ->
    xar_trim_ws_end(S, al_len(S)).

%% Create a scratch `/tmp/xa_render_st_XXXXXX` directory via `mktemp -d` for self-test syntax and
%% execution checks.
% !caps: !exec
xar_make_temp_dir() ->
    Res = sys_exec(["mktemp", "-d", "/tmp/xa_render_st_XXXXXX"], ""),
    case (al_car(Res) =:= 0) of
        true ->
            Raw = al_nth(1, Res),
            Td = xar_trim_ws_end(Raw, al_len(Raw)),
            case (al_len(Td) > 0) of
                true -> Td;
                false -> nil
            end;
        false -> nil
    end.

%% Remove `skips.log` and the self-test temporary directory once all checks complete.
% !caps: (!fs-rw !exec)
xar_rm_temp_dir(Td) ->
    case (not (Td =:= nil orelse Td =:= [])) of
        true -> sys_exec(["/bin/rm", "-rf", "--", Td], "");
        false -> nil
    end.

%% Self-test rendering the synthetic all-features program to py/js/ts/rust and validating Python/JS
%% syntax and idioms.
% !caps: (!io !fs !exec)
xar_st_synthetic(Td) ->
    xar_with_parsed(
        "synthetic-all-features",
        forms,
        xar_st_synthetic_src(),
        xar_st_m_render(
            forms,
            (py_out("py", true))(js_out("js", true), ts_out("ts"), rs_out("rust")),
            [xar_with_py_js_check(
                Td,
                "syn",
                'py-out',
                'js-out',
                'py-ok',
                'py-err',
                'js-ok',
                'js-err',
                begin
                    HasPure = case al_truthy(xar_has_all('py-out', "pure view (python)", "0 effectful")) of
                        true ->
                            xar_has_all('js-out', "pure view (js)", "0 effectful");
                        false -> nil
                    end,
                    HasIdioms = case al_truthy(xar_has_all('py-out', "@dataclass(frozen=True)", "match ")) of
                        true ->
                            case al_truthy(xar_str_contains_p('js-out', "function ")) of
                                true ->
                                    case al_truthy(xar_str_contains_p('ts-out', "export interface ")) of
                                        true ->
                                            xar_str_contains_p('rs-out', "pub struct ");
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Ok = case al_truthy('py-ok') of
                        true ->
                            case al_truthy('js-ok') of
                                true ->
                                    case al_truthy(HasPure) of true -> HasIdioms; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xar_st_report(
                        "synthetic-all-features",
                        Ok,
                        case al_truthy(Ok) of
                            true -> "py ast.parse=0, js node--check=0, ts/rust idioms ok";
                            false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ xar_st_m_flags([("pure")(HasPure), ("idioms")(HasIdioms)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                        end
                    )
                end
            )]
        )
    ).

%% Self-test verifying pure-by-default banners, static capability comments/tags (`!io`, `!fs-ro`,
%% `!dyn`, `!exec`), and absence of legacy `!pure`/`!IMPURE` markers.
% !caps: (!io !fs !exec)
xar_st_effects_pure_by_default(Td) ->
    Src = ("(def pure-add ((x i64) (y i64)) -> i64 (+ x y))\n" ++ "(def log-msg ((s str)) -> i64 !io (print s) 0)\n" ++ "(def read-and-log ((p str)) -> i64 (!io !fs-ro) (print (read-file p)) 0)\n" ++ "(def apply-dyn ((f (fn (i64) i64)) (x i64)) -> i64 !dyn (funcall f x))\n" ++ "(def run-cmd ((cmd str)) -> i64 !exec (car (sys-exec (list cmd) \"\")))\n"),
    xar_with_parsed(
        "effects-pure-by-default",
        forms,
        Src,
        begin
            {values, PyOut, _D1, _S1, Ef1, _L1} = xar_render_program(forms, "py", nil),
            xar_st_m_render(
                forms,
                (js_out("js"))(ts_out("ts"), rs_out("rust")),
                [begin
                    {values, CmpOut, _D5, _S5, Ef5, _L5} = xar_render_program(forms, "compact", nil),
                    xar_with_py_js_check(
                        Td,
                        "eff",
                        PyOut,
                        'js-out',
                        'py-ok',
                        'py-err',
                        'js-ok',
                        'js-err',
                        begin
                            ReCmp = xar_parse_lisp(CmpOut),
                            NoLegacy = ((not al_truthy(xar_str_contains_p(PyOut, "!IMPURE"))) andalso
                                (not al_truthy(xar_str_contains_p('js-out', "!IMPURE"))) andalso
                                (not al_truthy(xar_str_contains_p(PyOut, "!pure"))) andalso
                                (not al_truthy(xar_str_contains_p('js-out', "@pure")))),
                            HasBanner = case (Ef1 =:= 4) of
                                true ->
                                    case (Ef5 =:= 4) of
                                        true ->
                                            case al_truthy(xar_has_all(
                                                PyOut,
                                                "[Alien pure view (python) | 5 fns, 0 structs | 4 effectful]",
                                                "effects: sys-exec=1"
                                            )) of
                                                true ->
                                                    xar_str_contains_p('js-out', "[Alien pure view (js) | 5 fns, 0 structs | 4 effectful]");
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            HasCaps = case al_truthy(xar_has_all(
                                PyOut,
                                "# !caps: !io\n",
                                "# !caps: (!io !fs-ro)\n",
                                "# !caps: !dyn\n",
                                "# !caps: !exec\n"
                            )) of
                                true ->
                                    case al_truthy(xar_has_all('js-out', "@caps !io", "@caps (!io !fs-ro)", "@caps !dyn")) of
                                        true ->
                                            case al_truthy(xar_str_contains_p('ts-out', "@caps !dyn")) of
                                                true ->
                                                    case al_truthy(xar_has_all('rs-out', "// !caps: !dyn\n", "// !caps: (!io !fs-ro)\n")) of
                                                        true ->
                                                            case (not al_null(al_car(ReCmp))) of
                                                                true ->
                                                                    xar_has_all(CmpOut, "-> i64 !io", "-> i64 (!io !fs-ro)", "-> i64 !dyn");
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
                            Ok = case al_truthy('py-ok') of
                                true ->
                                    case al_truthy('js-ok') of
                                        true ->
                                            case al_truthy(NoLegacy) of
                                                true ->
                                                    case al_truthy(HasBanner) of true -> HasCaps; false -> nil end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            xar_st_report(
                                "effects-pure-by-default",
                                Ok,
                                case al_truthy(Ok) of
                                    true -> "py ast.parse=0, js node--check=0, pure-by-default & !io/!fs-ro/!dyn/!exec ok";
                                    false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ xar_st_m_flags([("leg")(NoLegacy), ("bnr")(HasBanner), ("caps")(HasCaps)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                                end
                            )
                        end
                    )
                end]
            )
        end
    ).

%% Stress self-test rendering `bench/mini_alien.aln` (when present) to Python and JS and
%% syntax-checking both.
% !caps: (!io !fs !exec)
xar_st_mini_alien(Td) ->
    case (not al_truthy(xar_regular_file_p("bench/mini_alien.aln"))) of
        true ->
            xar_skip("bench/mini_alien.aln", "stress-mini-alien", (Td ++ "/x")),
            true;
        false ->
            T0 = sys_time_ns(),
            xar_with_parsed(
                "stress-mini-alien",
                forms,
                read_file("bench/mini_alien.aln"),
                begin
                    {values, PyOut, Df, _St, _Imp, Pyl} = xar_render_program(forms, "py", nil),
                    {values, JsOut, _Df2, _St2, _Imp2, Jsl} = xar_render_program(forms, "js", nil),
                    DtMs = xar_format_ms((sys_time_ns() - T0)),
                    xar_with_py_js_check(
                        Td,
                        "mini",
                        PyOut,
                        JsOut,
                        'py-ok',
                        'py-err',
                        'js-ok',
                        'js-err',
                        begin
                            Ok = case al_truthy('py-ok') of true -> 'js-ok'; false -> nil end,
                            xar_st_report(
                                "stress-mini-alien",
                                Ok,
                                case al_truthy(Ok) of
                                    true -> ("defuns=" ++ al_str(Df) ++ " py_lines=" ++ al_str(Pyl) ++ " js_lines=" ++ al_str(Jsl) ++ " render_ms=" ++ DtMs);
                                    false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                                end
                            )
                        end
                    )
                end
            )
    end.

%% Self-test checking gradual type hints, PEP 484 / JSDoc / TS / Rust signatures, typed containers,
%% and short alias ops across all 4 target languages.
% !caps: (!io !fs !exec)
xar_st_typed_hints(Td) ->
    Src = ("(defstruct point (x i64) (y i64))\n" ++ "(defstruct box (val f64))\n" ++ "(defstruct legacy-pt (x y))\n" ++ "(defstruct node (tag sym) val (next any))\n" ++ "(struct pair-box (a i64) (b str))\n" ++ "(defun add-pts ((a point) (b point)) -> point\n" ++ "  (let (((x i64) (fx+ (point-x a) (point-x b)))\n" ++ "        ((y i64) (fx+ (point-y a) (point-y b))))\n" ++ "    (make-point x y)))\n" ++ "(defun-local stats-fn ((xs (list i64)) (m (map str i64)) (fv f64-vec) n (f (fn (i64) i64))) -> (values i64 str)\n" ++ "  (let* (((k i64) (funcall f (vec-ref xs 0)))\n" ++ "         (v (f64-vec-ref fv 0)))\n" ++ "    (values (fx+ k (map-get m \"a\")) (number-to-string n))))\n" ++ "(def short-ops ((s str) (xs (list i64)) (v f64)) -> (values i64 str)\n" ++ "  (bind (k c) (values (len xs) (byte s 0))\n" ++ "    (let* ((m0 (map))\n" ++ "           (m1 (map \"a\" k \"b\" c))\n" ++ "           (m2 (put m1 \"c\" (int v)))\n" ++ "           (m3 (del m2 \"b\"))\n" ++ "           (ok (has m3 \"a\"))\n" ++ "           (g (get m3 \"a\"))\n" ++ "           (s1 (cat (sub s 0 1) (str g)))\n" ++ "           (x0 (at xs 0))\n" ++ "           (sy (sym s1)))\n" ++ "      (values (if ok (+ x0 g) 0) (str sy)))))\n" ++ "(def- local-inc ((x i64)) -> i64 (+ x 1))\n"),
    xar_with_parsed(
        "typed-hints-all-langs",
        forms,
        Src,
        xar_st_m_render(
            forms,
            (py_out("py"))(js_out("js"), ts_out("ts"), rs_out("rust")),
            [xar_with_py_js_check(
                Td,
                "ty",
                'py-out',
                'js-out',
                'py-ok',
                'py-err',
                'js-ok',
                'js-err',
                begin
                    PyChk = xar_has_all(
                        'py-out',
                        "def add_pts(a: Point, b: Point) -> Point:",
                        "x: int",
                        "val: float",
                        "list[int]",
                        "dict[str, int]",
                        "list[float]",
                        "tuple[int, str]",
                        "y: object",
                        "class PairBox:",
                        "def short_ops(s: str, xs: list[int], v: float) -> tuple[int, str]:",
                        "al_at(s, 0)",
                        "al_int(v)",
                        "map_del(m2, \"b\")",
                        "def local_inc(x: int) -> int:"
                    ),
                    JsChk = xar_has_all(
                        'js-out',
                        "@param {Point}",
                        "@returns {Point}",
                        "new Map([[\"a\", k], [\"b\", c]])",
                        "al_at(s, 0n)",
                        "al_int(v)"
                    ),
                    TsChk = xar_has_all(
                        'ts-out',
                        "export function addPts(a: Point, b: Point): Point",
                        "readonly x: bigint;",
                        "readonly val: number;",
                        "ReadonlyMap<string, bigint>",
                        "Float64Array",
                        "export interface PairBox",
                        "export function shortOps(s: string, xs: readonly bigint[], v: number): [bigint, string]",
                        "new Map()",
                        "al_len(xs)"
                    ),
                    RsChk = xar_has_all(
                        'rs-out',
                        "pub fn add_pts(a: Point, b: Point) -> Point",
                        "pub x: i64,",
                        "pub val: f64,",
                        "HashMap<String, i64>",
                        "Vec<f64>",
                        "pub struct PairBox",
                        "pub fn short_ops(s: String, xs: Vec<i64>, v: f64) -> (i64, String)",
                        "HashMap::new()",
                        "HashMap::from([(\"a\", k), (\"b\", c)])",
                        "al_at(s, 0)",
                        "(v as i64)",
                        "g.to_string()"
                    ),
                    Ok = case al_truthy('py-ok') of
                        true ->
                            case al_truthy('js-ok') of
                                true ->
                                    case al_truthy(PyChk) of
                                        true ->
                                            case al_truthy(JsChk) of
                                                true ->
                                                    case al_truthy(TsChk) of true -> RsChk; false -> nil end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xar_st_report(
                        "typed-hints-all-langs",
                        Ok,
                        case al_truthy(Ok) of
                            true -> "py ast.parse=0 + PEP484, js node--check=0 + JSDoc, ts/rust typed ok";
                            false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ xar_st_m_flags([("py_chk")(PyChk), ("js_chk")(JsChk), ("ts_chk")(TsChk), ("rs_chk")(RsChk)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                        end
                    )
                end
            )]
        )
    ).

%% Self-test verifying source-preserving compact rewriting: canonical renames, preserved
%% comments/quotes, shadowing safety, size shrink, and re-parse parity.
% !caps: !io
xar_st_compact() ->
    Src = ("; keep-this-comment!\n" ++ "(defstruct pt (x i64) (y i64))\n" ++ "(defun-local helper ((n i64)) -> i64 (fx+ n 1))\n" ++ "(defun process ((s str) (i i64) (v vec) (fv f64-vec)) -> i64\n" ++ "  (mv-let (a b) (values (string-length s) (vec-ref v 0))\n" ++ "    (let* ((m0 (make-map))\n" ++ "           (m1 (map-put m0 \"k\" (number-to-string a)))\n" ++ "           (g (map-get m1 \"k\"))\n" ++ "           (c (char-code-at s i))\n" ++ "           (msg (string-append g \"\\n\\\"ok\\\"\"))\n" ++ "           (q '(defun string-append map-get))\n" ++ "           (fv-ok (fx+ (f64-vec-len fv) (f64->int (f64-vec-ref fv 0))))\n" ++ "           (sh1 (let ((str \"x\")) (number-to-string 5)))\n" ++ "           (sh2 (let ((sub (lambda (x) x))) (sub 1)))\n" ++ "           (sh3 (let ((string-length (lambda (x) x)) (sub 1))\n" ++ "                  (fx+ (string-length sub) (len msg)))))\n" ++ "      (fx+ (helper b) (fx+ c (fx+ (string-length (car q)) (fx+ fv-ok (fx+ (string-length sh1) (fx+ sh2 sh3)))))))))\n"),
    xar_with_parsed(
        "compact-rerender-roundtrip",
        forms,
        Src,
        begin
            CmpOut = xar_st_m_rcmp_src(Src, forms, #{}),
            HasRenames = xar_has_all(
                CmpOut,
                "(def ",
                "(def- ",
                "(struct ",
                "(bind ",
                "(map)",
                "(cat ",
                "(get ",
                "(number-to-string a)",
                "(vec-ref v 0)",
                "(char-code-at s i)"
            ),
            HasComment = xar_str_contains_p(CmpOut, "; keep-this-comment!"),
            HasQuote = xar_str_contains_p(CmpOut, "'(defun string-append map-get)"),
            HasF64vec = xar_has_all(CmpOut, "(f64-vec-len fv)", "(f64-vec-ref fv 0)"),
            HasShadow = xar_has_all(CmpOut, "(number-to-string 5)", "(sub 1)", "(string-length sub)"),
            HasTypes = xar_str_contains_p(CmpOut, "((s str) (i i64) (v vec) (fv f64-vec)) -> i64"),
            ShrankOk = ((al_len(CmpOut) < al_len(Src)) andalso (xar_count_lines(CmpOut) =:= xar_count_lines(Src))),
            ReparsedStd = xa_std_parse_lisp(CmpOut),
            ReparsedFast = xar_parse_lisp(CmpOut),
            ParseOk = ((not al_null(al_car(ReparsedFast))) andalso
                (xar_proper_list_len(ReparsedStd) =:= 3) andalso
                (xar_proper_list_len(al_cdr(ReparsedFast)) =:= 3)),
            Ok = case al_truthy(HasRenames) of
                true ->
                    case al_truthy(HasComment) of
                        true ->
                            case al_truthy(HasQuote) of
                                true ->
                                    case al_truthy(HasF64vec) of
                                        true ->
                                            case al_truthy(HasShadow) of
                                                true ->
                                                    case al_truthy(HasTypes) of
                                                        true ->
                                                            case al_truthy(ShrankOk) of true -> ParseOk; false -> nil end;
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
            xar_st_report(
                "compact-rerender-roundtrip",
                Ok,
                case al_truthy(Ok) of
                    true -> "renames, comments, f64-vec, quote-safety, shadowing, shrink, and parse-lisp ok";
                    false -> ("renames=" ++ xar_st_m_tf(HasRenames) ++ xar_st_m_flags([("comment")(HasComment), ("quote")(HasQuote), ("f64vec")(HasF64vec), ("shadow")(HasShadow), ("types")(HasTypes), ("shrink")(ShrankOk), ("parse")(ParseOk)]))
                end
            )
        end
    ).

%% Self-test checking `(requires ...)` / `(ensures ...)` contract emission plus `i64-vec`, `f64-vec`,
%% and `xa-jit-sandbox` rendering across all 5 targets.
% !caps: (!io !fs !exec)
xar_st_contracts(Td) ->
    Src = ("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n" ++ "  (requires (<= lo hi))\n" ++ "  (ensures (and (>= result lo) (<= result hi)))\n" ++ "  (if (< x lo) lo (if (> x hi) hi x)))\n" ++ "(def vec-op-demo ((xs i64-vec) (fv f64-vec) (g f64-vec)) -> i64\n" ++ "  (requires (> (vec-len xs) 0))\n" ++ "  (ensures (>= result 0))\n" ++ "  (let* ((v1 (i64-vec-make 3 1))\n" ++ "         (v2 (i64-vec-from-list '(1 2 3)))\n" ++ "         (v3 (i64-vec-set v1 0 9))\n" ++ "         (s1 (i64-vec-sum v3))\n" ++ "         (fv2 (f64-vec-set fv 0 (f64 1)))\n" ++ "         (fsum (f64-vec-sum (f64-vec-scale (f64-vec-mul (f64-vec-add fv2 g) fv) (f64 2))))\n" ++ "         (jb (xa-jit-sandbox '((def id (z) z)) \"id\" '(1))))\n" ++ "    (if (and (i64-vecp v2) (f64-vecp fv)) (+ (i64-vec-len xs) (+ (i64-vec-ref v2 0) (+ s1 (int fsum)))) jb)))\n"),
    xar_with_parsed(
        "contracts-and-wave1",
        forms,
        Src,
        xar_st_m_render(
            forms,
            (py_out("py"))(js_out("js"), ts_out("ts"), rs_out("rust")),
            [begin
                CmpOut = xar_st_m_rcmp_src(Src, forms, #{}),
                xar_with_py_js_check(
                    Td,
                    "ctr",
                    'py-out',
                    'js-out',
                    'py-ok',
                    'py-err',
                    'js-ok',
                    'js-err',
                    begin
                        PyChk = xar_has_all(
                            'py-out',
                            "assert (lo <= hi), \"requires\"",
                            "assert ((result >= lo) and (result <= hi)), \"ensures\"",
                            "return result",
                            "xs: list[int]",
                            "f64_vec_set(",
                            "isinstance(fv, list)",
                            "sum("
                        ),
                        JsChk = xar_has_all(
                            'js-out',
                            "@requires (lo <= hi)",
                            "@ensures ((result >= lo) && (result <= hi))",
                            "f64VecSet(",
                            "(fv instanceof Float64Array)",
                            "@param {bigint[]} xs"
                        ),
                        TsChk = xar_has_all(
                            'ts-out',
                            "@requires (lo <= hi)",
                            "@ensures ((result >= lo) && (result <= hi))",
                            "f64VecSet(",
                            "xs: bigint[]"
                        ),
                        RsChk = xar_has_all(
                            'rs-out',
                            "debug_assert!((lo <= hi));",
                            "debug_assert!(((result >= lo) && (result <= hi)));",
                            "xs: Vec<i64>",
                            "f64_vec_set(",
                            "let result ="
                        ),
                        CmpChk = xar_has_all(
                            CmpOut,
                            "(requires (<= lo hi))",
                            "(requires (> (vec-len xs) 0))",
                            "(f64-vec-set ",
                            "(f64-vecp fv)",
                            "(ensures (>= result 0))"
                        ),
                        Ok = case al_truthy('py-ok') of
                            true ->
                                case al_truthy('js-ok') of
                                    true ->
                                        case al_truthy(PyChk) of
                                            true ->
                                                case al_truthy(JsChk) of
                                                    true ->
                                                        case al_truthy(TsChk) of
                                                            true ->
                                                                case al_truthy(RsChk) of true -> CmpChk; false -> nil end;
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
                        xar_st_report(
                            "contracts-and-wave1",
                            Ok,
                            case al_truthy(Ok) of
                                true -> "py/js/ts/rust/compact contracts + i64-vec/f64-vec/sandbox ok";
                                false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ xar_st_m_flags([("py_chk")(PyChk), ("js_chk")(JsChk), ("ts_chk")(TsChk), ("rs_chk")(RsChk), ("cmp_chk")(CmpChk)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                            end
                        )
                    end
                )
            end]
        )
    ).

%% Self-test checking `(data ...)` ADTs, recursive Rust `Box<T>`, `t`/`else` match defaults,
%% `(decreases ...)` comments, and mmap/Unix-socket I/O accounting.
% !caps: (!io !fs !exec)
xar_st_adt_and_decreases(Td) ->
    Src = ("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n" ++ "(def eval-expr ((e Expr)) -> i64\n" ++ "  (match e\n" ++ "    ((Lit n) n)\n" ++ "    ((Add a b) (+ (eval-expr a) (eval-expr b)))))\n" ++ "(def sample-expr () -> Expr\n" ++ "  (Add (Lit 2) (Lit 3)))\n" ++ "(def is-lit ((e Expr)) -> i64\n" ++ "  (match e\n" ++ "    ((Lit _) 1)\n" ++ "    (t 0)))\n" ++ "(def is-lit-expr ((e Expr)) -> i64\n" ++ "  (+ 0 (match e\n" ++ "         ((Lit _) 1)\n" ++ "         (t 0))))\n" ++ "(def is-add ((e Expr)) -> i64\n" ++ "  (match e\n" ++ "    ((Add _ _) 1)\n" ++ "    (else 0)))\n" ++ "(def bool-t ((b bool)) -> i64\n" ++ "  (match b\n" ++ "    (t 1)\n" ++ "    (else 0)))\n" ++ "(def sum-to ((n i64)) -> i64\n" ++ "  (requires (>= n 0))\n" ++ "  (decreases n)\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n" ++ "(def wave1-demo ((p str) (a f64) (x f64-vec) (y f64-vec)) -> i64\n" ++ "  (let* ((raw (mmap-file p))\n" ++ "         (ax (f64-vec-axpy a x y))\n" ++ "         (st (xa-jit-sandbox-stats))\n" ++ "         (srv (unix-listen \"/tmp/s\"))\n" ++ "         (cli (unix-connect \"/tmp/s\"))\n" ++ "         (acc (unix-accept srv))\n" ++ "         (ln (unix-read-line acc))\n" ++ "         (wr (unix-write cli \"ok\")))\n" ++ "    (unix-close acc)\n" ++ "    (unix-close cli)\n" ++ "    (unix-close srv)\n" ++ "    (+ (len raw) (+ (f64-vec-len ax) (+ (len st) (+ (len ln) wr))))))\n"),
    xar_with_parsed(
        "adt-and-decreases",
        forms,
        Src,
        xar_st_m_render(
            forms,
            (py_out("py"))(js_out("js"), ts_out("ts"), rs_out("rust")),
            [begin
                CmpOut = xar_st_m_rcmp_src(Src, forms, #{}),
                xar_with_py_js_check(
                    Td,
                    "adt",
                    'py-out',
                    'js-out',
                    'py-ok',
                    'py-err',
                    'js-ok',
                    'js-err',
                    begin
                        PyChk = xar_has_all(
                            'py-out',
                            "@dataclass(frozen=True)",
                            "class Lit:",
                            "class Add:",
                            "Expr = Lit | Add",
                            "case _:",
                            "case True:",
                            "(1 if isinstance(",
                            "# decreases: n",
                            "assert (n >= 0), \"requires\"",
                            "assert (result >= 0), \"ensures\"",
                            "mmap_file(",
                            "f64_vec_axpy(",
                            "xa_jit_sandbox_stats(",
                            "unix_listen(",
                            "effects: xa-jit-call=1, io=9"
                        ),
                        JsChk = xar_has_all(
                            'js-out',
                            "@typedef",
                            "function Lit(n)",
                            "function Add(a, b)",
                            "} else {",
                            "(__xar_m === true)",
                            "// decreases: n",
                            "mmapFile(",
                            "f64VecAxpy("
                        ),
                        TsChk = xar_has_all(
                            'ts-out',
                            "export type Expr = ",
                            "export function Lit(",
                            "export function Add(",
                            "} else {",
                            "(__xar_m === true)",
                            "// decreases: n"
                        ),
                        RsChk = xar_has_all(
                            'rs-out',
                            "#[derive(Debug, Clone, PartialEq)]",
                            "pub enum Expr",
                            "Lit(i64),",
                            "Add(Box<Expr>, Box<Expr>),",
                            "Expr::Add(Box::new(Expr::Lit(2)), Box::new(Expr::Lit(3)))",
                            "_ => {",
                            "true => {",
                            "// decreases: n"
                        ),
                        CmpFast = xar_parse_lisp(CmpOut),
                        CmpChk = case (not al_null(al_car(CmpFast))) of
                            true ->
                                xar_has_all(CmpOut, "(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))", "(decreases n)");
                            false -> nil
                        end,
                        Ok = case al_truthy('py-ok') of
                            true ->
                                case al_truthy('js-ok') of
                                    true ->
                                        case al_truthy(PyChk) of
                                            true ->
                                                case al_truthy(JsChk) of
                                                    true ->
                                                        case al_truthy(TsChk) of
                                                            true ->
                                                                case al_truthy(RsChk) of true -> CmpChk; false -> nil end;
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
                        xar_st_report(
                            "adt-and-decreases",
                            Ok,
                            case al_truthy(Ok) of
                                true -> "py ast.parse=0, js node--check=0, ts/rust/compact data + decreases + wave1 ok";
                                false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ xar_st_m_flags([("py_chk")(PyChk), ("js_chk")(JsChk), ("ts_chk")(TsChk), ("rs_chk")(RsChk), ("cmp_chk")(CmpChk)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                            end
                        )
                    end
                )
            end]
        )
    ).

%% Self-test checking 0-field ADT constructors, original-case PascalCase preservation, collision-free
%% JS/TS `_tag`, comment `*/`/newline sanitization, and `_xa_m0` hygiene.
% !caps: (!io !fs !exec)
xar_st_security_fixes(Td) ->
    Src = ("(data Opt (None) (Some (val i64)))\n" ++ "(data TagNode (Leaf (tag sym)) (EmptyVal))\n" ++ "(def opt-or ((o Opt) (d i64)) -> i64\n" ++ "  (match o (None d) ((Some v) v)))\n" ++ "(def mk-none () -> Opt None)\n" ++ "(def mk-empty-tag () -> TagNode EmptyVal)\n" ++ "(def match-tag ((n TagNode)) -> sym\n" ++ "  (match n (EmptyVal 'empty) ((Leaf v) v)))\n" ++ "(def cmt-safe ((s str) (n i64)) -> i64\n" ++ "  (requires (equal s \"*/ alert(1) /*\"))\n" ++ "  (decreases \"a\\nb\")\n" ++ "  n)\n" ++ "(def py-sym-match ((_g0 i64) (x any)) -> i64\n" ++ "  (match x ('ok _g0) (_ 0)))\n"),
    xar_with_parsed(
        "security-fixes",
        forms,
        Src,
        xar_st_m_render_src(
            Src,
            forms,
            (py_out("py"))(js_out("js"), ts_out("ts"), rs_out("rust")),
            [xar_with_py_js_check(
                Td,
                "sec",
                'py-out',
                'js-out',
                'py-ok',
                'py-err',
                'js-ok',
                'js-err',
                begin
                    SanNl = (xar_sanitize_comment("a\nb*/c", true) =:= "a b* /c"),
                    PyChk = case al_truthy(SanNl) of
                        true ->
                            xar_has_all(
                                'py-out',
                                "return None_()",
                                "case None_():",
                                "class EmptyVal:",
                                "TagNode = Leaf | EmptyVal",
                                "return EmptyVal()",
                                "case EmptyVal():",
                                "_xa_m0",
                                "# decreases: \"a\\nb\""
                            );
                        false -> nil
                    end,
                    JsChk = xar_st_m_chk(
                        'js-out',
                        [a__has(
                            "return None();",
                            "=== \"None\"",
                            "_tag: \"Leaf\", tag",
                            "return EmptyVal();",
                            "_tag === \"EmptyVal\"",
                            "// decreases: \"a\\nb\"",
                            "* / alert(1)"
                        ), a__no("*/ alert(1)")]
                    ),
                    TsChk = xar_st_m_chk(
                        'ts-out',
                        [a__has(
                            "return None();",
                            "export type TagNode =",
                            "return EmptyVal();",
                            "{ _tag: \"Leaf\"; tag:",
                            "_tag === \"EmptyVal\"",
                            "// decreases: \"a\\nb\"",
                            "* / alert(1)"
                        ), a__no("*/ alert(1)")]
                    ),
                    RsChk = xar_has_all(
                        'rs-out',
                        "Opt::None",
                        "pub enum TagNode",
                        "TagNode::EmptyVal =>",
                        "// decreases: \"a\\nb\""
                    ),
                    Ok = case al_truthy('py-ok') of
                        true ->
                            case al_truthy('js-ok') of
                                true ->
                                    case al_truthy(PyChk) of
                                        true ->
                                            case al_truthy(JsChk) of
                                                true ->
                                                    case al_truthy(TsChk) of true -> RsChk; false -> nil end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xar_st_report(
                        "security-fixes",
                        Ok,
                        case al_truthy(Ok) of
                            true -> "0-field ADT, CamelCase TagNode/EmptyVal, JS/TS _tag, comment sanitize, py _xa_m0 ok";
                            false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ xar_st_m_flags([("py_chk")(PyChk), ("js_chk")(JsChk), ("ts_chk")(TsChk), ("rs_chk")(RsChk)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                        end
                    )
                end
            )]
        )
    ).

%% Self-test covering generic ADTs/structs, parameter/return refinements, `:when` guards,
%% `with-arena`, `par-let`, `recv-match`, typed arrays, and `(module ...)`.
% !caps: (!io !fs !exec)
xar_st_sprint234(Td) ->
    Src = ("(data (Option a) (None) (Some (val a)))\n" ++ "(data (Result a e) (Ok (val a)) (Err (err e)))\n" ++ "(struct (Box a) (val a))\n" ++ "(data Msg (Ping (n i64)))\n" ++ "(def mk-opt ((x i64 (> x 0))) -> (Option i64)\n" ++ "  (Some x))\n" ++ "(def unwrap-pos ((o (Option i64))) -> (i64 (>= result 0)) (!io !fs-ro)\n" ++ "  (match o\n" ++ "    ((Some v) :when (> v 0) v)\n" ++ "    ((Some v) 0)\n" ++ "    (None 0)))\n" ++ "(def dyn-apply ((f (fn (i64) i64)) (x i64)) -> i64 !dyn\n" ++ "  (funcall f x))\n" ++ "(def vec-work ((a !f32-vec) (b i32-vec) (c u8-vec)) -> f64\n" ++ "  (with-arena\n" ++ "    (let (((tmp !f32-vec) (f32-vec-make 4 (f64 \"1.0\"))))\n" ++ "      (let ((d (f32-vec-dot a tmp))\n" ++ "            (s1 (i32-vec-sum b))\n" ++ "            (idx (u8-vec-find c 65 0)))\n" ++ "        (if (>= idx 0) (+ d (f64 s1)) d)))))\n" ++ "(def check-res ((r (Result i64 str))) -> i64\n" ++ "  (match r\n" ++ "    ((Ok v) :when (> v 10) v)\n" ++ "    ((Ok v) (unwrap-pos (Some v)))\n" ++ "    ((Err _) -1)))\n" ++ "(def guard-fall ((x i64)) -> i64\n" ++ "  (match x\n" ++ "    (n :when (> n 5) n)\n" ++ "    (_ 0)))\n" ++ "(def wait-msg () -> i64\n" ++ "  (recv-match\n" ++ "    ((Ping v) :when (> v 0) v)\n" ++ "    ((:after 50) 0)))\n" ++ "(def par-demo ((xs (list i64)) (f (fn (i64) i64))) -> i64\n" ++ "  (par-let (((a i64) (force (future 10)))\n" ++ "            (b (if (futurep (future 1)) 1 0)))\n" ++ "    (let ((ys (pmap-vec f xs)))\n" ++ "      (+ (+ a b) (pfold (lambda (x) x) (lambda (acc v) (+ acc v)) 0 ys)))))\n" ++ "(module Geo\n" ++ "  (export norm2)\n" ++ "  (import Extra :only (helper) :as ex)\n" ++ "  (def norm2 ((x i64)) -> i64\n" ++ "    (+ (ex/helper x) 1)))\n"),
    xar_with_parsed(
        "sprint234",
        forms,
        Src,
        xar_st_m_render_src(
            Src,
            forms,
            (py_out("py"))(js_out("js"), ts_out("ts"), rs_out("rust"), cmp_src(':cmp-src', nil)),
            [begin
                CmpAst = xar_st_m_r(forms, "compact", nil),
                xar_with_py_js_check(
                    Td,
                    "sp234",
                    'py-out',
                    'js-out',
                    'py-ok',
                    'py-err',
                    'js-ok',
                    'js-err',
                    begin
                        ReSrc = xar_parse_lisp('cmp-src'),
                        ReAst = xar_parse_lisp(CmpAst),
                        PyChk = xar_st_m_chk(
                            'py-out',
                            [a__has(
                                "Generic[A]",
                                "Option[int]",
                                "Result[int, str]",
                                "f32_vec_dot",
                                "if (v > 0):",
                                "if (n > 5):",
                                "# with-arena",
                                "# par-let",
                                "pmap_vec",
                                "pfold",
                                "futurep",
                                "force(future(10))",
                                "# recv-match",
                                "pure view (python)",
                                "2 effectful",
                                "# !caps: (!io !fs-ro)",
                                "# !caps: !dyn",
                                "ex.helper",
                                "!unique"
                            ), a__no("!pure")]
                        ),
                        JsChk = xar_st_m_chk(
                            'js-out',
                            [a__has(
                                "f32VecDot",
                                "@caps (!io !fs-ro)",
                                "@caps !dyn",
                                "with-arena",
                                "// par-let",
                                "pmapVec",
                                "pfold",
                                "recv-match",
                                "ex.helper",
                                "&&"
                            ), a__no("@pure")]
                        ),
                        TsChk = xar_has_all(
                            'ts-out',
                            "type Option<A> =",
                            "type Result<A, E> =",
                            "interface Box<A>",
                            "Option<bigint>",
                            "Result<bigint, string>",
                            "@caps !dyn",
                            "namespace geo",
                            "ex.helper",
                            "// par-let",
                            "pmapVec",
                            "Float32Array"
                        ),
                        RsChk = xar_has_all(
                            'rs-out',
                            "pub enum Option<A>",
                            "pub struct Box<A>",
                            "Option<i64>",
                            "Result<i64, String>",
                            "// !caps: !dyn",
                            "if (v > 0) =>",
                            "pub mod geo",
                            "ex::helper",
                            "// par-let",
                            "pmap_vec",
                            "Vec<f32>"
                        ),
                        CmpChk = case (not al_null(al_car(ReSrc))) of
                            true ->
                                case (not al_null(al_car(ReAst))) of
                                    true ->
                                        case al_truthy(xar_has_all(
                                            'cmp-src',
                                            "(Option a)",
                                            "!f32-vec",
                                            "(!io !fs-ro)",
                                            "-> i64 !dyn",
                                            "(x i64 (> x 0))",
                                            "-> (i64 (>= result 0))",
                                            ":when",
                                            "(with-arena",
                                            "(par-let",
                                            "(recv-match",
                                            "(module Geo"
                                        )) of
                                            true ->
                                                xar_has_all(
                                                    CmpAst,
                                                    "!f32-vec",
                                                    "(!io !fs-ro)",
                                                    "-> i64 !dyn",
                                                    ":when",
                                                    "(with-arena",
                                                    "(par-let",
                                                    "(pmap-vec",
                                                    "(pfold",
                                                    "(recv-match",
                                                    "(module geo"
                                                );
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        Ok = case al_truthy('py-ok') of
                            true ->
                                case al_truthy('js-ok') of
                                    true ->
                                        case al_truthy(PyChk) of
                                            true ->
                                                case al_truthy(JsChk) of
                                                    true ->
                                                        case al_truthy(TsChk) of
                                                            true ->
                                                                case al_truthy(RsChk) of true -> CmpChk; false -> nil end;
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
                        xar_st_report(
                            "sprint234",
                            Ok,
                            case al_truthy(Ok) of
                                true -> "py ast.parse=0, js node--check=0, generics/caps/refinements/vecs/when/arena/recv/module ok";
                                false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ xar_st_m_flags([("py_chk")(PyChk), ("js_chk")(JsChk), ("ts_chk")(TsChk), ("rs_chk")(RsChk), ("cmp_chk")(CmpChk)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                            end
                        )
                    end
                )
            end]
        )
    ).

%% Alien fixture program exercising injective mangling, floored `/`/`mod`, parallel `let`, Alien
%% truthiness, `eq`/`equal`, negative `at`, `fx` wrap, and BigInt literals.
xar_st_fid_src() ->
    ("(def foo-bar (x) (+ x 1))\n" ++ "(def foo_bar (x) (+ x 1000))\n" ++ "(def a? (x) x)\n" ++ "(def a-p (x) x)\n" ++ "(def class (x) x)\n" ++ "(def class_ (x) x)\n" ++ "(def calls () (list (foo-bar 1) (foo_bar 1) (a? 1) (a-p 1) (class 1) (class_ 1)))\n" ++ "(def divs (a b) (list (/ a b) (mod a b) (fx/ a b) (fxmod a b)))\n" ++ "(def lets () (let ((x 1) (y 2)) (let ((x y) (y x)) (list x y))))\n" ++ "(def lets2 () (let ((x 1)) (let* ((f (lambda () x)) (x 2)) (list (f) x))))\n" ++ "(def truthy (x) (if x 'yes 'no))\n" ++ "(def andor (a b) (list (and a b) (or a b) (not a) (or (f a) 0) (and (= a 1) 42) (if (and (< a 1) (g b)) 1 2)))\n" ++ "(def idx (v) (list (at v -1) (at v 0) (vec-ref v -2) (vec-ref v 1)))\n" ++ "(def fxs (a) (list (fx+ a 1) (fx* a a) (fxshl a 3) (fx- a)))\n" ++ "(def eqs (a b) (list (equal a b) (eq a b) (= a b)))\n" ++ "(def big () 100000000000000000000)\n").

%% Self-test verifying semantics-preserving rendering of injective mangling, floored division/modulo,
%% parallel `let`, truthiness, equality, indexing, 61-bit wrap, and BigInts.
% !caps: (!io !fs !exec)
xar_st_fidelity(Td) ->
    xar_with_parsed(
        "render-fidelity",
        forms,
        xar_st_fid_src(),
        xar_st_m_render(
            forms,
            (py("py"))(js("js"), ts("ts"), rs("rust")),
            [xar_with_py_js_check(
                Td,
                "fid",
                py,
                js,
                'py-ok',
                'py-err',
                'js-ok',
                'js-err',
                begin
                    MPy = xar_has_all(
                        py,
                        "def foo_bar(x)",
                        "def foo_bar_2(x)",
                        "foo_bar_2(1)",
                        "def a_p_2(x)",
                        "def class__2(x)"
                    ),
                    MJs = xar_has_all(js, "function fooBar(x)", "function foo_bar(x)", "function aP(x)", "function aP_2(x)"),
                    MRs = xar_has_all(rs, "fn foo_bar(x", "fn foo_bar_2(x", "fn a_p_2(x"),
                    DPy = xar_has_all(py, "al_div(a, b)", "def al_div(a, b):", "(a % b)", "al_wrap((a // b))"),
                    DJs = xar_st_m_chk(
                        js,
                        [a__has("al_div(a, b)", "al_mod(a, b)", "function al_div(a, b)", "function al_mod(a, b)"), a__no("(a / b)", "(a % b)")]
                    ),
                    DTs = xar_has_all(ts, "al_div(a, b)", "function al_mod(a: any, b: any)"),
                    DRs = xar_st_m_chk(
                        rs,
                        [a__has(
                            "al_div(a, b)",
                            "al_mod(a, b)",
                            "fn al_div(a: i64, b: i64)",
                            "(if (a == 1) { 42 } else { None })"
                        ), a__no("(a / b)")]
                    ),
                    LRs = xar_has_all(rs, "let x_2 = y;", "let y_2 = x;"),
                    LPy = xar_has_all(py, "x_2 = y", "y_2 = x", "x_2 = 2"),
                    TPy = xar_st_m_chk(
                        py,
                        [a__has(
                            "if al_truthy(x):",
                            "def al_truthy(x)",
                            "al_truthy(a)",
                            "al_or(",
                            "((a < 1) and al_truthy(g(b)))"
                        ), a__no("if x:")]
                    ),
                    TJs = xar_st_m_chk(js, [a__has("if (al_truthy(x))", "const al_truthy ="), a__no("if (x)")]),
                    TTs = xar_str_contains_p(ts, "al_truthy(x)"),
                    EJs = xar_has_all(js, "al_equal(a, b)", "al_eq(a, b)", "function al_equal(a, b)"),
                    EPy = xar_has_all(py, "al_eq(a, b)", "def al_eq(a, b)"),
                    IAll = case al_truthy(xar_str_contains_p(py, "al_at(v, -1)")) of
                        true ->
                            case al_truthy(xar_str_contains_p(js, "al_at(v, -1n)")) of
                                true ->
                                    case al_truthy(xar_str_contains_p(rs, "al_vec_ref(v, -2)")) of
                                        true ->
                                            case al_truthy(xar_str_contains_p(js, "al_vec_ref(v, 1n)")) of
                                                true ->
                                                    xar_str_contains_p(py, "v[1]");
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    WAll = case al_truthy(xar_has_all(py, "al_wrap((a + 1))", "def al_wrap(x)")) of
                        true ->
                            case al_truthy(xar_str_contains_p(js, "al_wrap((a * a))")) of
                                true ->
                                    case al_truthy(xar_str_contains_p(rs, "al_wrap((a << 3))")) of
                                        true ->
                                            xar_str_contains_p(ts, "al_wrap((-a))");
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    BAll = case al_truthy(xar_str_contains_p(js, "100000000000000000000n")) of
                        true ->
                            case al_truthy(xar_str_contains_p(py, "return 100000000000000000000")) of
                                true ->
                                    xar_str_contains_p(rs, "100000000000000000000i128");
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Ok = case al_truthy('py-ok') of
                        true ->
                            case al_truthy('js-ok') of
                                true ->
                                    case al_truthy(MPy) of
                                        true ->
                                            case al_truthy(MJs) of
                                                true ->
                                                    case al_truthy(MRs) of
                                                        true ->
                                                            case al_truthy(DPy) of
                                                                true ->
                                                                    case al_truthy(DJs) of
                                                                        true ->
                                                                            case al_truthy(DTs) of
                                                                                true ->
                                                                                    case al_truthy(DRs) of
                                                                                        true ->
                                                                                            case al_truthy(LRs) of
                                                                                                true ->
                                                                                                    case al_truthy(LPy) of
                                                                                                        true ->
                                                                                                            case al_truthy(TPy) of
                                                                                                                true ->
                                                                                                                    case al_truthy(TJs) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(TTs) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(EJs) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(EPy) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(IAll) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(WAll) of true -> BAll; false -> nil end;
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
                    xar_st_report(
                        "render-fidelity",
                        Ok,
                        case al_truthy(Ok) of
                            true -> "injective names, floored div/mod, parallel let, truthiness, equality, negative at, fx wrap, bigint ok";
                            false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ " mangle=" ++ xar_st_m_tf(MPy) ++ xar_st_m_tf(MJs) ++ xar_st_m_tf(MRs) ++ " div=" ++ xar_st_m_tf(DPy) ++ xar_st_m_tf(DJs) ++ xar_st_m_tf(DTs) ++ xar_st_m_tf(DRs) ++ " let=" ++ xar_st_m_tf(LRs) ++ xar_st_m_tf(LPy) ++ " truthy=" ++ xar_st_m_tf(TPy) ++ xar_st_m_tf(TJs) ++ xar_st_m_tf(TTs) ++ " eq=" ++ xar_st_m_tf(EJs) ++ xar_st_m_tf(EPy) ++ xar_st_m_flags([("at")(IAll), ("wrap")(WAll), ("big")(BAll)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                        end
                    )
                end
            )]
        )
    ).

%% Assert that typed builtins (`string-length`, `vec-ref`, `number-to-string`, etc.) are never
%% rewritten to non-equivalent polymorphic aliases.
xar_st_cf_kept(O) ->
    xar_has_all(
        O,
        "(number-to-string a)",
        "(symbol-to-string a)",
        "(string-length s)",
        "(vec-ref a 0)",
        "(char-code-at s 0)",
        "(map-put a b 1)",
        "(vec-set a 0 1)",
        "(string-to-number s)",
        "(f64->str a)",
        "(f64->int a)",
        "(string-to-symbol s)",
        "(map-len a)",
        "(vec-len a)"
    ).

%% Assert that provably identical aliases (`string-append`->`cat`, `substring`->`sub`,
%% `map-get`/`has`/`del`) still canonicalize.
xar_st_cf_safe(O) ->
    xar_has_all(O, "(cat s s)", "(sub s 0 1)", "(get a b)", "(has a b)", "(del a b)").

%% Self-test confirming both source and AST compact rewriters preserve typed builtins, canonicalize
%% exact aliases, and respect pattern-bound shadowing.
% !caps: !io
xar_st_compact_fidelity() ->
    Src = ("(def f (a b s)\n" ++ "  (list (number-to-string a) (symbol-to-string a) (string-length s) (vec-ref a 0)\n" ++ "        (char-code-at s 0) (map-put a b 1) (vec-set a 0 1) (string-to-number s)\n" ++ "        (f64->str a) (f64->int a) (string-to-symbol s) (map-len a) (vec-len a)\n" ++ "        (string-append s s) (substring s 0 1) (map-get a b) (map-has a b) (map-del a b)))\n" ++ "(def g (e) (match e ((or (Some sub) (Other sub)) (substring \"ab\" 0 1))))\n"),
    xar_with_parsed(
        "compact-fidelity",
        forms,
        Src,
        xar_st_m_render_src(
            Src,
            forms,
            (out(':cmp-src'))(out2(':cmp')),
            [begin
                Ok = case al_truthy(xar_st_cf_kept(out)) of
                    true ->
                        case al_truthy(xar_st_cf_kept(out2)) of
                            true ->
                                case al_truthy(xar_st_cf_safe(out)) of
                                    true ->
                                        case al_truthy(xar_st_cf_safe(out2)) of
                                            true ->
                                                case al_truthy(xar_str_contains_p(out, "(substring \"ab\" 0 1)")) of
                                                    true ->
                                                        xar_str_contains_p(out2, "(substring \"ab\" 0 1)");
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
                xar_st_report(
                    "compact-fidelity",
                    Ok,
                    case al_truthy(Ok) of
                        true -> "typed builtins are never rewritten to polymorphic ops; provably identical aliases still canonicalize";
                        false -> ("src-rewriter=" ++ out ++ " ast-rewriter=" ++ out2)
                    end
                )
            end]
        )
    ).

%% Self-test verifying inline module flattening/scoping in Py/JS, TS namespaces, Rust `pub mod`, and
%% generic-arity vs refinement return-type disambiguation.
% !caps: (!io !fs !exec)
xar_st_mod_scope_and_refinements(Td) ->
    Src = ("(struct Point (x i64) (y i64))\n" ++ "(struct (Box a) (val a))\n" ++ "(data (Option a) (None) (Some (val a)))\n" ++ "(def use-list-ref ((xs (list i64))) -> (list (not (null result))) xs)\n" ++ "(def use-point-ref ((x i64)) -> (Point (> (point-x result) 0)) (make-point x 1))\n" ++ "(def use-box-opt ((x i64)) -> (Box (Option i64)) (make-box (Some x)))\n" ++ "(def use-box-ref ((x i64)) -> ((Box i64) (> (box-val result) 0)) (make-box x))\n" ++ "(module Alpha\n" ++ "  (export helper Tag MakeTag EmptyTag)\n" ++ "  (struct Tag (v i64))\n" ++ "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n" ++ "  (def helper ((x i64)) -> i64 (+ x 1))\n" ++ "  (def use-tag ((tv TagAdt)) -> (Tag (> (tag-v result) 0))\n" ++ "    (match tv ((MakeTag n) (make-tag n)) (EmptyTag (make-tag 1)))))\n" ++ "(module Beta\n" ++ "  (export helper Tag MakeTag EmptyTag)\n" ++ "  (struct Tag (v i64))\n" ++ "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n" ++ "  (def helper ((x i64)) -> i64 (+ x 10))\n" ++ "  (def use-beta ((x i64)) -> i64 (helper x)))\n" ++ "(module foo-bar (export k) (def k () -> i64 1))\n" ++ "(module foo_bar (export k) (def k () -> i64 2))\n" ++ "(import Alpha :as al)\n" ++ "(import Beta :only (helper))\n" ++ "(import ExtMod :only (extfn))\n" ++ "(def test-mods () -> i64 (+ (+ (al/helper 5) (helper 5)) (extfn 1)))\n"),
    xar_with_parsed(
        "mod-scope-and-refinements",
        forms,
        Src,
        xar_st_m_render_src(
            Src,
            forms,
            (py_out("py"))(js_out("js"), ts_out("ts"), rs_out("rust")),
            [begin
                CmpAst = xar_st_m_r(forms, "compact", nil),
                xar_with_py_js_check(
                    Td,
                    "r3m2h1",
                    'py-out',
                    'js-out',
                    'py-ok',
                    'py-err',
                    'js-ok',
                    'js-err',
                    begin
                        PyChk = xar_st_m_chk(
                            'py-out',
                            [a__has(
                                "def use_box_opt(x: int) -> Box[Option[int]]:",
                                "def use_box_ref(x: int) -> Box[int]:",
                                "def use_point_ref(x: int) -> Point:",
                                "assert (point_x(result) > 0), \"ensures\"",
                                "assert (not (result is None)), \"ensures\"",
                                "assert (box_val(result) > 0), \"ensures\"",
                                "def alpha__helper(",
                                "def beta__helper(",
                                "class Alpha__Tag:",
                                "class Beta__Tag:",
                                "class Alpha__MakeTag:",
                                "class Beta__MakeTag:",
                                "alpha__helper(5)",
                                "beta__helper(5)",
                                "return beta__helper(x)",
                                "from extmod import extfn"
                            ), a__no("import alpha", "from beta import")]
                        ),
                        JsChk = xar_st_m_chk(
                            'js-out',
                            [a__has(
                                "@returns {Box<Option<bigint>>}",
                                "@ensures (pointX(result) > 0n)",
                                "@ensures (!(result === null))",
                                "function alpha__helper(",
                                "function beta__helper(",
                                "class Alpha__Tag",
                                "class Beta__Tag",
                                "alpha__helper(5n)",
                                "beta__helper(5n)",
                                "// import extmod (extfn)"
                            ), a__no("// import alpha", "// import beta")]
                        ),
                        TsRsCmpChk = case al_truthy(xar_has_all('ts-out', "Box<Option<bigint>>", "@ensures (pointX(result) > 0n)", "import al = alpha;")) of
                            true ->
                                case al_truthy(xar_has_all(
                                    'rs-out',
                                    "Box<Option<i64>>",
                                    "pub mod foo_bar",
                                    "pub mod foo_bar_2",
                                    "use crate::alpha as al;",
                                    "debug_assert!((point_x(result) > 0));"
                                )) of
                                    true ->
                                        xar_has_all(
                                            CmpAst,
                                            "-> (box (option i64))",
                                            "-> (point (> (point-x result) 0))",
                                            "-> (list (not (null result)))"
                                        );
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        Ok = case al_truthy('py-ok') of
                            true ->
                                case al_truthy('js-ok') of
                                    true ->
                                        case al_truthy(PyChk) of
                                            true ->
                                                case al_truthy(JsChk) of true -> TsRsCmpChk; false -> nil end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        xar_st_report(
                            "mod-scope-and-refinements",
                            Ok,
                            case al_truthy(Ok) of
                                true -> "inline module scoping (py/js) & generic-arity refinements ok";
                                false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ xar_st_m_flags([("py_chk")(PyChk), ("js_chk")(JsChk), ("trc")(TsRsCmpChk)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                            end
                        )
                    end
                )
            end]
        )
    ).

%% Review fix: byte-string semantics for len/at/byte/sub and `case` with a nil key.
%% Alien fixture program exercising finite/subnormal/signed-zero f64 literals, quoted floats, float
%% match patterns, and non-literal symbol tokens.
xar_st_float_src() ->
    ("(def area ((r f64)) -> f64 (f64* 3.14159 (f64* r r)))\n" ++ "(def lits () (list 1.5 -0.0 1e22 5e-324 0.1 100000.0 '(2.5 a) #(1.5 2)))\n" ++ "(def odd () (list 'a.b '1e 'e5 '1. '.5 '1.2.3 '1/2 '0x1f))\n" ++ "(def pick ((x f64)) (match x (1.5 'half) (_ 'other)))\n" ++ "(def plain () (list 1.5 1e22 5e-324 0.1 100000.0 0.25))\n").

%% f64 literals render as host float literals in every language, quoted floats stay floats, tokens that are not
%% literals (a.b 1e e5 1. .5 1.2.3 1/2 0x1f) stay symbols; python3 / node execution checks SKIP when the tool is missing.
% !caps: (!io !fs !exec)
xar_st_float_literals(Td) ->
    xar_with_parsed(
        "float-literals",
        forms,
        xar_st_float_src(),
        xar_st_m_render(
            forms,
            (py("py"))(js("js"), ts("ts"), rs("rust")),
            [begin
                LitsOk = xar_st_float_check(Td, py, js, ts, rs),
                BuiltinsOk = xar_st_fpx_check(Td),
                case al_truthy(LitsOk) of true -> BuiltinsOk; false -> nil end
            end]
        )
    ).

%% Syntax-check and optionally execute rendered Python and JS float-literal output, asserting exact
%% literal rendering and non-literal symbol preservation.
% !caps: (!io !fs !exec)
xar_st_float_check(Td, Py, Js, Ts, Rs) ->
    Pyp = xar_path_join(Td, "fl.py"),
    Jsp = xar_path_join(Td, "fl.js"),
    write_file(Pyp, Py),
    write_file(Jsp, Js),
    {values, PyOk, PyErr} = xar_validate_py(Pyp),
    {values, JsOk, JsErr} = xar_validate_js(Jsp),
    Pyb = xar_which_cached("python3", Td),
    Nodeb = xar_which_cached("node", Td),
    {values, PyRun, PyDet} = xar_exec_expect(
        "python3",
        Pyb,
        [Pyb, "-"],
        (Py ++ "\nprint(plain())\n"),
        "[1.5, 1e+22, 5e-324, 0.1, 100000.0, 0.25]",
        "float-literals python execution",
        Pyp
    ),
    {values, JsRun, JsDet} = xar_exec_expect(
        "node",
        Nodeb,
        [Nodeb, "-"],
        (Js ++ "\nconsole.log(plain().join(\",\"));\n"),
        "1.5,1e+22,5e-324,0.1,100000,0.25",
        "float-literals node execution",
        Jsp
    ),
    TxtOk = case al_truthy(xar_has_all(
        Py,
        "(3.14159 * (r * r))",
        "[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0, [2.5, sym(\"a\")], [1.5, 2]]",
        "al_equal(__xar_m, 1.5)",
        "sym(\"a.b\"), sym(\"1e\"), sym(\"e5\"), sym(\"1.\"), sym(\".5\"), sym(\"1.2.3\"), sym(\"1/2\"), sym(\"0x1f\")"
    )) of
        true ->
            case al_truthy(xar_has_all(
                Js,
                "(3.14159 * (r * r))",
                "[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
                "(__xar_m === 1.5)"
            )) of
                true ->
                    case al_truthy(xar_has_all(Ts, "(3.14159 * (r * r))", "-0.0")) of
                        true ->
                            xar_has_all(
                                Rs,
                                "(3.14159 * (r * r))",
                                "vec![1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
                                "1.5 =>"
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    RunOk = case al_truthy(PyRun) of true -> JsRun; false -> nil end,
    Ok = case al_truthy(PyOk) of
        true ->
            case al_truthy(JsOk) of
                true ->
                    case al_truthy(TxtOk) of true -> RunOk; false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    xar_safe_unlink(Pyp),
    xar_safe_unlink(Jsp),
    xar_st_report(
        "float-literals",
        Ok,
        case al_truthy(Ok) of
            true -> ("f64 literals render as py/js/ts/rust float literals (quoted + match patterns too); non-literal tokens stay symbols" ++ xar_live_skip_note(PyDet, JsDet));
            false -> ("txt=" ++ xar_st_m_tf(TxtOk) ++ " run=" ++ xar_st_m_tf(RunOk) ++ " py_err=" ++ PyErr ++ " js_err=" ++ JsErr ++ " py=" ++ PyDet ++ " js=" ++ JsDet ++ "\n" ++ Py)
        end
    ).

%% Exercise each float builtin in every supported renderer, and run the double-rounding traps on Node and Python.
% local
% !caps: (!io !fs !exec)
xar_st_fpx_check(Td) ->
    xar_with_parsed(
        "float-builtins",
        forms,
        ("(def dfma ((a f64) (b f64) (c f64)) -> f64 (f64-fma a b c))\n" ++ "(def sfma ((a f64) (b f64) (c f64)) -> f64 (f32-fma a b c))\n" ++ "(def rfl ((x f64)) -> f64 (f64-floor x))\n" ++ "(def rcl ((x f64)) -> f64 (f64-ceil x))\n" ++ "(def rtr ((x f64)) -> f64 (f64-trunc x))\n" ++ "(def widen-half ((h i64)) -> f64 (f16-bits->f32 h))\n" ++ "(def narrow-half ((x f64)) -> i64 (f32->f16-bits x))\n" ++ "(def negative-zero-bits () -> i64 (f32->f16-bits -0.0))\n"),
        xar_st_m_render(
            forms,
            (py("py"))(ts("ts"), js("js"), rs("rust"), cpp("cpp"), go("go"), sw("swift"), kt("kotlin"), erl("erl")),
            [begin
                TxtOk = case al_truthy(xar_has_all(
                    py,
                    "from math import fma",
                    "return al_round_f32(s)",
                    "struct.pack('>e', x)",
                    "def al_f64_floor(x):",
                    "def al_f64_ceil(x):",
                    "def al_f64_trunc(x):"
                )) of
                    true ->
                        case al_truthy(xar_has_all(
                            ts,
                            "function al_soft_fma(a: number",
                            "Math.fround",
                            "h: bigint",
                            "return 0x7e00n",
                            "Math.floor(x)",
                            "Math.ceil(x)",
                            "Math.trunc(x)"
                        )) of
                            true ->
                                case al_truthy(xar_has_all(
                                    rs,
                                    "f64::mul_add",
                                    "f32::mul_add",
                                    "f64::from_bits",
                                    "(x as f32).to_bits()",
                                    "f64::floor(x)",
                                    "f64::ceil(x)",
                                    "f64::trunc(x)"
                                )) of
                                    true ->
                                        case al_truthy(xar_has_all(
                                            cpp,
                                            "#include <bit>",
                                            "#include <cmath>",
                                            "std::fma(static_cast<float>(a)",
                                            "std::floor(x)",
                                            "std::ceil(x)",
                                            "std::trunc(x)"
                                        )) of
                                            true ->
                                                case al_truthy(xar_has_all(
                                                    go,
                                                    "import alMath \"math\"",
                                                    "alMath.FMA",
                                                    "alMath.Nextafter",
                                                    "alMath.Float32bits",
                                                    "alF16Narrow(alNegZero())",
                                                    "alMath.Floor(x)",
                                                    "alMath.Ceil(x)",
                                                    "alMath.Trunc(x)"
                                                )) of
                                                    true ->
                                                        case al_truthy(xar_has_all(sw, "x.rounded(.down)", "x.rounded(.up)", "x.rounded(.towardZero)")) of
                                                            true ->
                                                                case al_truthy(xar_has_all(kt, "kotlin.math.floor(x)", "kotlin.math.ceil(x)", "kotlin.math.truncate(x)")) of
                                                                    true ->
                                                                        xar_has_all(erl, "math:floor(X)", "math:ceil(X)", "al_f64_trunc(X)");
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
                Nodeb = xar_which_cached("node", Td),
                Pyb = xar_which_cached("python3", Td),
                {values, JsOk, JsDet} = xar_exec_expect(
                    "node",
                    Nodeb,
                    [Nodeb, "-"],
                    (js ++ "\nconsole.log(dfma(1 + 2**-27, 1 - 2**-27, -1) === -(2**-54)\n" ++ "  && sfma(1 + 2**-12, 1 + 2**-12, 2**-80) === 1 + 2**-11 + 2**-23\n" ++ "  && Object.is(widenHalf(0x18000n), -0) && narrowHalf(NaN) === 0x7e00n\n" ++ "  && narrowHalf(1 + 2**-11 + 2**-30) === 0x3c00n);\n"),
                    "true",
                    "float-builtins node execution",
                    xar_path_join(Td, "fpx.js")
                ),
                {values, PyOk, PyDet} = xar_exec_expect(
                    "python3",
                    Pyb,
                    [Pyb, "-"],
                    (py ++ "\nimport math\nassert sfma(1 + 2**-12, 1 + 2**-12, 2**-80) == 1 + 2**-11 + 2**-23\n" ++ "assert math.copysign(1, widen_half(0x18000)) == -1\n" ++ "assert narrow_half(math.nan) == 0x7e00 and narrow_half(1 + 2**-11 + 2**-30) == 0x3c00\n" ++ "print('ok')\n"),
                    "ok",
                    "float-builtins python execution",
                    xar_path_join(Td, "fpx.py")
                ),
                PyFma = case (Pyb =:= "") of
                    true -> "";
                    false ->
                        Probe = sys_exec([Pyb, "-c", "from math import fma"], ""),
                        case (al_car(Probe) =:= 0) of
                            true -> Pyb;
                            false -> ""
                        end
                end,
                DfmaOk = xar_exec_expect_ok(
                    "Python 3.13+ with math.fma",
                    PyFma,
                    [PyFma, "-"],
                    (py ++ "\nassert dfma(1 + 2**-27, 1 - 2**-27, -1) == -2**-54\nprint('ok')\n"),
                    "ok",
                    "float-builtins Python f64-fma execution",
                    xar_path_join(Td, "fpx-f64.py")
                ),
                xar_st_report(
                    "float-builtins",
                    case al_truthy(TxtOk) of
                        true ->
                            case al_truthy(JsOk) of
                                true ->
                                    case al_truthy(PyOk) of true -> DfmaOk; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    ("mappings=" ++ xar_st_m_tf(TxtOk) ++ "; Python=" ++ PyDet ++ "; Node=" ++ JsDet)
                )
            end]
        )
    ).

%% JS/TS integers are BigInt: exact beyond 2^53, floored `/` and `mod` on negatives, 61-bit fx wrap,
%% and mixing an integer with an f64 is an error as in Alien.  Executes the rendered JS with node (SKIP when absent).
% !caps: (!io !fs !exec)
xar_st_js_ints(Td) ->
    Src = ("(def fact (n) (if (<= n 1) 1 (* n (fact (- n 1)))))\n" ++ "(def main () (list (fact 25) (+ 9007199254740993 1) (/ -7 2) (mod -7 2) (/ 7 -2) (mod 7 -2)" ++ " (vec-ref #(10 20 30) (- 3 2)) (at \"abc\" (+ 1 0)) (len \"héllo\") (+ 9007199254740993 1 -5)" ++ " (int \"12abc\") (int 3.7) (fx+ 1152921504606846975 1) (fxshl 1 62)" ++ " (if (= 9007199254740993 (+ 9007199254740992 1)) 1 0) (str (* 99999999999 99999999999))" ++ " (int \" 5\") (int \"\\t5\") (int \"\\n5\") (int \" +5x\") (int \"- 5\") (int \"1e3\")" ++ " (case 7 (1 \"one\") (2 \"two\") (t \"other\")) (case 2 (1 \"one\") (2 \"two\") (t \"other\"))))\n" ++ "(def bad () (+ 1 1.5))\n" ++ "(def idx ((i i64)) (vec-ref #(10 20 30) i))\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("js-integers", nil, al_cdr(Pres));
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render(
                Forms,
                (js("js"))(ts("ts")),
                [begin
                    Nodeb = xar_which_cached("node", Td),
                    Want = "15511210043330985984000000,9007199254740994,-4,1,-4,-1,20,98,6,9007199254740989,12,3,-1152921504606846976,0,1,9999999999800000000001,5,5,5,5,0,1,other,two TypeError 30",
                    {values, JsRun, JsDet} = xar_exec_expect(
                        "node",
                        Nodeb,
                        [Nodeb, "-"],
                        (js ++ "\nlet e = \"none\"; try { bad(); } catch (x) { e = x.constructor.name; }\n" ++ "console.log(main().map(String).join(\",\"), e, String(idx(2n)));\n"),
                        Want,
                        "js-integers execution",
                        (Td ++ "/x")
                    ),
                    Ok = case al_truthy(JsRun) of
                        true ->
                            case al_truthy(xar_has_all(js, "9007199254740993n", "integer model: every Alien integer is a BigInt")) of
                                true ->
                                    xar_str_contains_p(ts, "bigint");
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xar_st_report(
                        "js-integers",
                        Ok,
                        case al_truthy(Ok) of
                            true -> ("js/ts integers are exact BigInt (fact 25, 2^53+1, floored negative div/mod, index use, fx wrap); int+f64 throws" ++ xar_live_skip_note(JsDet, ""));
                            false -> ("js=" ++ JsDet)
                        end
                    )
                end]
            )
    end.

%% Self-test verifying UTF-8 byte-string semantics for `len`/`at`/`byte`/`sub` under Python/Node and
%% confirming a `nil` `case` key never matches.
% !caps: (!io !fs !exec)
xar_st_bytes_case(Td) ->
    Src = ("(def main () (let ((s \"héllo\")) (list (len s) (at s 1) (byte s 1) (len (sub s 0 3)))))\n" ++ "(def cs (x) (case x ((1 2) 1) (nil 0) (else 9)))\n" ++ "(def cm (x) (case x (nil 0) (else 3)))\n"),
    xar_with_parsed(
        "bytes-and-nil-case",
        forms,
        Src,
        xar_st_m_render(
            forms,
            (py("py"))(js("js"), rs("rust")),
            [begin
                Pyb = xar_which_cached("python3", Td),
                Nodeb = xar_which_cached("node", Td),
                {values, PyRun, PyDet} = xar_exec_expect(
                    "python3",
                    Pyb,
                    [Pyb, "-"],
                    (py ++ "\nprint(main(), cs(None), cm(None), cs(1), cs(2), cs(5))\n"),
                    "[6, 195, 195, 3] 9 3 1 1 9",
                    "bytes-and-nil-case python execution",
                    (Td ++ "/x")
                ),
                {values, JsRun, JsDet} = xar_exec_expect(
                    "node",
                    Nodeb,
                    [Nodeb, "-"],
                    (js ++ "\nconsole.log(main().join(\",\"), String(cs(null)), String(cm(null)), String(cs(1n)), String(cs(2n)), String(cs(5n)));\n"),
                    "6,195,195,3 9 3 1 1 9",
                    "bytes-and-nil-case javascript execution",
                    (Td ++ "/x")
                ),
                Ok = case al_truthy(PyRun) of
                    true ->
                        case al_truthy(JsRun) of
                            true ->
                                case (not al_truthy(xar_str_contains_p(py, "case None"))) of
                                    true ->
                                        case (not al_truthy(xar_str_contains_p(js, "case null"))) of
                                            true ->
                                                xar_st_m_chk(rs, [a__has("approximate: byte-string sub"), a__no("None =>")]);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end,
                xar_st_report(
                    "bytes-and-nil-case",
                    Ok,
                    case al_truthy(Ok) of
                        true -> ("py/js len/at/byte/sub use UTF-8 byte semantics; rust marks sub approximate; nil case key never matches" ++ xar_live_skip_note(PyDet, JsDet));
                        false -> ("py=" ++ PyDet ++ " js=" ++ JsDet)
                    end
                )
            end]
        )
    ).

%% Self-test verifying that `let`/`par-let` bindings never capture outer top-level or imported module
%% defs and deduplicate across all 4 targets.
% !caps: (!io !fs !exec)
xar_st_shadowing(Td) ->
    Src = ("(def g () 10)\n" ++ "(def- h () 5)\n" ++ "(def f () (par-let ((g 20) (y (+ (g) 1))) (+ g y)))\n" ++ "(def f1 () (let ((x (h))) (let ((h 20)) (+ x h))))\n" ++ "(def f2 (x) (let ((x 20) (y (+ x 1))) y))\n" ++ "(def f3 (g) (+ g 1))\n" ++ "(def f4 (par-let) (+ 1 (par-let ((x 2)) x)))\n" ++ "(module ShMod\n" ++ "  (export mg mf)\n" ++ "  (def mg () 10)\n" ++ "  (def mf () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y))))\n" ++ "(import ShMod)\n" ++ "(def mf-imp () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y)))\n"),
    xar_with_parsed(
        "shadowing-dedup",
        forms,
        Src,
        xar_st_m_render_src(
            Src,
            forms,
            (py_out("py"))(js_out("js"), ts_out("ts"), rs_out("rust")),
            [xar_with_py_js_check(
                Td,
                "shad",
                'py-out',
                'js-out',
                'py-ok',
                'py-err',
                'js-ok',
                'js-err',
                begin
                    PyChk = xar_st_m_chk(
                        'py-out',
                        [a__has(
                            "g_2 = 20",
                            "y = (g() + 1)",
                            "return (g_2 + y)",
                            "h_2 = 20",
                            "x_2 = 20",
                            "def f3(g):",
                            "def mf_imp():",
                            "mg_2 = 20"
                        ), a__no("par_let(x(")]
                    ),
                    JsChk = xar_st_m_chk(
                        'js-out',
                        [a__has(
                            "const g_2 = 20n;",
                            "const y = (g() + 1n);",
                            "return (g_2 + y);",
                            "const h_2 = 20n;",
                            "const x_2 = 20n;",
                            "function f3(g)",
                            "const mg_2 = 20n;"
                        ), a__no("parLet(x(")]
                    ),
                    TsChk = xar_st_m_chk(
                        'ts-out',
                        [a__has(
                            "const g_2 = 20n;",
                            "const y = (g() + 1n);",
                            "const h_2 = 20n;",
                            "const x_2 = 20n;",
                            "function f3(g: unknown)",
                            "const mg_2 = 20n;"
                        ), a__no("parLet(x(", "const mg = 20n;")]
                    ),
                    RsChk = xar_st_m_chk(
                        'rs-out',
                        [a__has(
                            "let g_2 = 20;",
                            "let y = (g() + 1);",
                            "(g_2 + y)",
                            "let h_2 = 20;",
                            "let x_2 = 20;",
                            "let y = (x + 1);",
                            "pub fn f3(g: Val)",
                            "let mg_2 = 20;"
                        ), a__no("par_let(x(", "let mg = 20;")]
                    ),
                    Ok = case al_truthy('py-ok') of
                        true ->
                            case al_truthy('js-ok') of
                                true ->
                                    case al_truthy(PyChk) of
                                        true ->
                                            case al_truthy(JsChk) of
                                                true ->
                                                    case al_truthy(TsChk) of true -> RsChk; false -> nil end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xar_st_report(
                        "shadowing-dedup",
                        Ok,
                        case al_truthy(Ok) of
                            true -> "top-level/module def shadowing & Rust let dedup ok";
                            false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ xar_st_m_flags([("py_chk")(PyChk), ("js_chk")(JsChk), ("ts_chk")(TsChk), ("rs_chk")(RsChk)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                        end
                    )
                end
            )]
        )
    ).

%% Self-test checking `->>` thread-last desugaring order in Python execution, hygienic `__th_1` temps
%% in JS/Rust, compact preservation, and bad-step rejection.
% !caps: (!io !fs !exec)
xar_st_thread_last(Td) ->
    Src = ("(def inc (x) (+ x 1))\n" ++ "(def g (a b) (+ a b))\n" ++ "(def h (a b) (- a b))\n" ++ "(def demo () (->> 5 inc (- 20) inc))\n" ++ "(def ord () !io (->> (progn (print 1) 10) (g (progn (print 2) 5)) (h (progn (print 3) 100))))\n" ++ "(print (demo))\n" ++ "(print (ord))\n"),
    xar_with_parsed(
        "thread-last-render",
        forms,
        Src,
        xar_st_m_render_src(
            Src,
            forms,
            (py_out("py"))(js_out("js"), rs_out("rust")),
            [begin
                CmpOut = xar_compact_src_rewrite(Src, forms),
                PyP = xar_path_join(Td, "th.py"),
                _W = write_file(PyP, 'py-out'),
                Pyb = xar_which_cached("python3", Td),
                {values, PyOk, PyDet} = xar_exec_expect(
                    "python3",
                    Pyb,
                    [Pyb, PyP],
                    "",
                    "15\n1\n2\n3\n85",
                    "thread-last-render python execution",
                    (Td ++ "/x")
                ),
                _U = xar_safe_unlink(PyP),
                JsChk = xar_has_all('js-out', "__th_1", "inc("),
                RsChk = xar_has_all('rs-out', "__th_1", "inc("),
                CmpChk = xar_str_contains_p(CmpOut, "(->> 5 inc (- 20) inc)"),
                BadChk = ((not al_truthy(xar_thread_step_ok_p(42))) andalso
                    (not al_truthy(xar_thread_step_ok_p(true))) andalso
                    (not al_truthy(xar_thread_step_ok_p([true, 1]))) andalso
                    (not al_truthy(xar_thread_step_ok_p([nil, 2]))) andalso
                    (not al_truthy(xar_thread_step_ok_p([42, 2]))) andalso
                    (not al_truthy(xar_thread_step_ok_p(['let', [[x, 1]], x])))),
                Ok = case al_truthy(PyOk) of
                    true ->
                        case al_truthy(JsChk) of
                            true ->
                                case al_truthy(RsChk) of
                                    true ->
                                        case al_truthy(CmpChk) of true -> BadChk; false -> nil end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end,
                xar_st_report(
                    "thread-last-render",
                    Ok,
                    case al_truthy(Ok) of
                        true -> ("py=15,1,2,3,85 js/rs/compact/bad-step ok" ++ xar_live_skip_note(PyDet, ""));
                        false -> ("py=" ++ PyDet ++ xar_st_m_flags([("js")(JsChk), ("rs")(RsChk), ("cmp")(CmpChk), ("bad")(BadChk)]))
                    end
                )
            end]
        )
    ).

%% ---- Reader parity: the renderer reads source with the compiler's own reader (vector literals only re-shaped to the
%% renderer's (__xa_vec_lit ...) convention) and keeps its raw-text scanners (decl-case scan, compact rewrite) in step
%% with |...| tokens. tests/reader_corpus.aln is rendered to every target and syntax-checked where python3/node exist.
%% Corpus of tricky reader edge cases (`|...|` escaped symbols, dotted pairs, floats, strings,
%% comments, and malformed inputs) for reader-parity testing.
xar_rc_snippets() ->
    [
        "(def f (x) (+ x 1) '|;| (+ x 1000))",
        "(def zz () '|nil)|) (def y () 1)",
        "(a |b c| d) |;| |\"| |)| |(| 1.5 -0.0 1e5 a.b 1. .5",
        "(a . b) (a |.| b) '|x| #(|y| 1.5) ''q",
        "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
        "(a",
        "\"abc",
        "(a |b)",
        ")",
        "#(a . b)",
        "'",
        "(a '(",
        "|"
    ].

%% Check that two parsed ASTs are structurally equal and format identically via `format-program`.
xar_rc_same(A, B) ->
    ((A =:= B) andalso (format_program(A) =:= format_program(B))).

%% Verify that `xar-parse-lisp` accepts/rejects an input identically to builtin `parse-lisp` and
%% yields the exact adapted AST.
% !caps: !try
xar_rc_check(Txt) ->
    B = al_try(fun() -> parse_lisp(Txt) end),
    M = xar_parse_lisp(Txt),
    case (al_at(B, 0) =:= ok) of
        true -> case al_null(al_car(M)) of
            true -> "tool rejects input the compiler accepts";
            false -> case al_truthy(xar_rc_same(xar_vl(al_at(B, 1)), al_cdr(M))) of
                true -> nil;
                false -> "AST differs from the compiler's reader"
            end
        end;
        false -> case al_truthy(al_car(M)) of
            true -> "tool accepts input the compiler rejects";
            false -> nil
        end
    end.

%% Run `xar-rc-check` across every snippet in the reader-parity test list, returning the first
%% mismatch or nil.
% !caps: !try
xar_rc_check_all(Items, I) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false ->
            E = xar_rc_check(al_car(Items)),
            case (E =:= nil orelse E =:= []) of
                true -> xar_rc_check_all(al_cdr(Items), al_wrap((I + 1)));
                false -> ("snippet " ++ al_str(I) ++ ": " ++ E)
            end
    end.

%% Locate `tests/reader_corpus.aln` relative to either the repo root or a subdirectory.
% !caps: !fs-ro
xar_rc_corpus_path() ->
    case (not al_null(sys_stat("tests/reader_corpus.aln"))) of
        true -> "tests/reader_corpus.aln";
        false -> case (not al_null(sys_stat("../tests/reader_corpus.aln"))) of
            true -> "../tests/reader_corpus.aln";
            false -> nil
        end
    end.

%% names defined by "def NAME(" lines of a python rendering
% -spec xar_rc_py_def_names(string(), integer(), integer(), xar_strlist()) -> xar_strlist().
xar_rc_py_def_names(Py, I, N, Acc) ->
    P = string_find(Py, "\ndef ", I),
    case (P < 0) of
        true -> lists:reverse(Acc);
        false ->
            Q = string_find(Py, "(", al_wrap((P + 5))),
            case (Q < 0) of
                true -> lists:reverse(Acc);
                false -> xar_rc_py_def_names(Py, Q, N, al_cons(al_sub(Py, al_wrap((P + 5)), Q), Acc))
            end
    end.

%% Return true when all rendered Python `def` names in a list are pairwise distinct.
% -spec xar_rc_distinct_p(xar_strlist(), xar_strset()) -> boolean().
xar_rc_distinct_p(Names, Seen) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Names), Seen) of
            true -> nil;
            false -> xar_rc_distinct_p(al_cdr(Names), al_put(Seen, al_car(Names), true))
        end
    end.

%% Self-test checking reader parity on snippets and `tests/reader_corpus.aln`, distinct mangling of
%% `|a b|`/`a_b`/`|a-b|`/`|a;b|`, and compact AST roundtrip.
% !caps: (!io !fs !exec !try)
xar_st_reader_parity(Td) ->
    E1 = xar_rc_check_all(xar_rc_snippets(), 0),
    Cp = xar_rc_corpus_path(),
    Src = case (Cp =:= nil orelse Cp =:= []) of
        true -> nil;
        false -> read_file(Cp)
    end,
    E2 = case (Src =:= nil orelse Src =:= []) of
        true -> nil;
        false -> xar_rc_check(Src)
    end,
    Pres = case (Src =:= nil orelse Src =:= []) of
        true -> [true];
        false -> xar_parse_lisp(Src)
    end,
    Forms = al_cdr(Pres),
    ClashSrc = "(def |a b| (x) x)\n(def a_b (x) (|a b| x))\n(def |a-b| (x) (a_b x))\n(def |a;b| (x) x)\n(def main () (list (|a b| 1) (a_b 2) (|a-b| 3) (|a;b| 4)))\n",
    Cres = xar_parse_lisp(ClashSrc),
    case (Cp =:= nil orelse Cp =:= []) of
        true -> xar_skip("tests/reader_corpus.aln", "reader-corpus", (Td ++ "/x"));
        false ->
            print(
                (case (E2 =:= nil orelse E2 =:= []) of
                    true -> "[PASS] ";
                    false -> "[FAIL] "
                end ++ "reader-corpus " ++ Cp ++ case (E2 =:= nil orelse E2 =:= []) of
                    true -> "";
                    false -> (": " ++ E2)
                end)
            )
    end,
    Ok1 = (E1 =:= nil orelse E1 =:= []),
    Ok2 = (E2 =:= nil orelse E2 =:= []),
    print(
        (case al_truthy(Ok1) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "reader-snippets" ++ case al_truthy(Ok1) of
            true -> "";
            false -> (": " ++ E1)
        end)
    ),
    Cpy = xar_st_m_r(al_cdr(Cres), "py", nil),
    Names = xar_rc_py_def_names(("\n" ++ Cpy), 0, al_len(Cpy), nil),
    Ok3 = case (al_len(Names) =:= 5) of true -> xar_rc_distinct_p(Names, #{}); false -> nil end,
    print(
        (case al_truthy(Ok3) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "mangled-names-distinct (|a b| a_b |a-b| |a;b|): " ++ format_sexp(Names))
    ),
    case (Src =:= nil orelse Src =:= []) of
        true -> case al_truthy(Ok1) of true -> Ok3; false -> nil end;
        false ->
            xar_st_m_render(
                Forms,
                (py("py"))(js("js"), ts("ts"), rs("rust")),
                [begin
                    Cmp = xar_compact_src_rewrite(Src, Forms),
                    CmpAst = xar_parse_lisp(Cmp),
                    Ok4 = case al_truthy(al_car(CmpAst)) of true -> xar_rc_same(al_cdr(CmpAst), Forms); false -> nil end,
                    Pyp = xar_path_join(Td, "rc.py"),
                    Jsp = xar_path_join(Td, "rc.js"),
                    write_file(Pyp, py),
                    write_file(Jsp, js),
                    {values, PyOk, PyErr} = xar_validate_py(Pyp),
                    {values, JsOk, JsErr} = xar_validate_js(Jsp),
                    All = case al_truthy(Ok1) of
                        true ->
                            case al_truthy(Ok2) of
                                true ->
                                    case al_truthy(Ok3) of
                                        true ->
                                            case al_truthy(Ok4) of
                                                true ->
                                                    case al_truthy(PyOk) of
                                                        true ->
                                                            case al_truthy(JsOk) of
                                                                true ->
                                                                    case al_truthy(xar_has_all(py, "sym(\";\")", "sym(\"a b\")", "(x + 1000)")) of
                                                                        true ->
                                                                            case al_truthy(xar_str_contains_p(js, "(x + 1000n)")) of
                                                                                true ->
                                                                                    case al_truthy(xar_str_contains_p(rs, "(x + 1000)")) of
                                                                                        true ->
                                                                                            xar_str_contains_p(ts, "(x + 1000n)");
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
                    xar_safe_unlink(Pyp),
                    xar_safe_unlink(Jsp),
                    xar_st_report(
                        "reader-render-corpus",
                        All,
                        case al_truthy(All) of
                            true -> "corpus rendered to py/js/ts/rust, compact rewrite re-reads to the same AST, code after |;| |\"| kept";
                            false -> ("compact=" ++ xar_st_m_tf(Ok4) ++ " py_err=" ++ PyErr ++ " js_err=" ++ JsErr ++ "\n" ++ py)
                        end
                    )
                end]
            )
    end.

%% Fix round 3: `/` in binder names, user defs shadowing builtins/helpers, +-inf literals, non-UTF-8 string bytes.
%% Helper rendering an Alien snippet to Python, JS, and Rust for the round-3 regression checks.
% !caps: !io
% -spec xar_st_render_py(string()) -> any().
xar_st_render_py(Src) ->
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> al_cons(nil, al_cdr(Pres));
        false -> xar_st_m_render(al_cdr(Pres), (py("py"))(js("js"), rs("rust")), [[true | [py, js, rs]]])
    end.

%% Execute rendered Python code plus a driver tail under `python3` (skipping cleanly when absent) and
%% compare stdout against expected output.
% !caps: (!io !fs !exec)
xar_st_run_py(Td, Label, Py, Tail, Want) ->
    Pyb = xar_which_cached("python3", Td),
    case (Pyb =:= "") of
        true ->
            xar_skip("python3", Label, (Td ++ "/x")),
            true;
        false ->
            R = sys_exec([Pyb, "-"], (Py ++ "\n" ++ Tail ++ "\n")),
            ((al_car(R) =:= 0) andalso (xar_trim(al_car(al_cdr(R))) =:= Want))
    end.

%% Self-test verifying `/` inside binder names, user defs shadowing builtins/helpers, `+-inf`
%% literals, and non-UTF-8 byte escaping across Py/JS/Rust.
% !caps: (!io !fs !exec)
xar_st_fix3(Td) ->
    R1 = xar_st_render_py(("(def a/b (x) (+ x 1))\n(def a_div_b (x) 100)\n" ++ "(def main () (let ((c/d 5)) (list (a/b c/d) ((lambda (e/f) (+ e/f 1)) 2) (a_div_b 3))))\n")),
    R2 = xar_st_render_py(("(def sym (x) 42)\n(def len (x) 7)\n(def list (x) 8)\n(def max (a b) 9)\n(def cons (a b) 10)\n" ++ "(def q () 'a)\n" ++ "(def main () (+ (sym 1) (+ (len 2) (+ (max 1 2) (+ (list 3) (let ((head 3) (tail 4)) (+ head tail)))))))\n")),
    R3 = xar_st_render_py("(def main () (+ 1e999 (+ -1e999 '(1e999)))) (def two () (list 1e999 -1e999 '(1e999 2.5))) (def minf (x) (match x (1e999 1) (-1e999 -1) (_ 0)))\n"),
    R4 = xar_st_render_py(("(def main () (len \"a" ++ bytes_byte(255) ++ "b" ++ bytes_byte(128) ++ "\"))\n(def u () \"caf" ++ bytes_byte(195) ++ bytes_byte(169) ++ "\")\n")),
    Ok1 = case al_truthy(al_car(R1)) of
        true ->
            case (not al_truthy(xar_str_contains_p(al_car(al_cdr(R1)), "a.b"))) of
                true ->
                    case (not al_truthy(xar_str_contains_p(al_car(al_cdr(R1)), "c.d"))) of
                        true ->
                            case (not al_truthy(xar_str_contains_p(al_nth(2, R1), "a.b"))) of
                                true ->
                                    case (not al_truthy(xar_str_contains_p(al_nth(3, R1), "a::b"))) of
                                        true ->
                                            xar_st_run_py(
                                                Td,
                                                "slash-binders python execution",
                                                al_car(al_cdr(R1)),
                                                "print(main())",
                                                "[6, 3, 100]"
                                            );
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
    Ok2 = case al_truthy(al_car(R2)) of
        true ->
            case al_truthy(xar_str_contains_p(al_car(al_cdr(R2)), "sym_2(1)")) of
                true ->
                    case (not al_truthy(xar_str_contains_p(al_car(al_cdr(R2)), "string_to_symbol"))) of
                        true ->
                            case al_truthy(xar_str_contains_p(al_car(al_cdr(R2)), "return sym(\"a\")")) of
                                true ->
                                    case al_truthy(xar_str_contains_p(al_nth(2, R2), "len_2(2n)")) of
                                        true ->
                                            case al_truthy(xar_str_contains_p(al_nth(3, R2), "len_2(2)")) of
                                                true ->
                                                    case (not al_truthy(xar_str_contains_p(al_car(al_cdr(R2)), "al_len"))) of
                                                        true ->
                                                            xar_st_run_py(
                                                                Td,
                                                                "shadowed-builtins python execution",
                                                                al_car(al_cdr(R2)),
                                                                "sym = lambda s: s\nprint(main())",
                                                                "73"
                                                            );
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
    Ok3 = case al_truthy(al_car(R3)) of
        true ->
            case al_truthy(xar_str_contains_p(al_car(al_cdr(R3)), "float('inf')")) of
                true ->
                    case al_truthy(xar_str_contains_p(al_nth(2, R3), "Infinity")) of
                        true ->
                            case al_truthy(xar_str_contains_p(al_nth(3, R3), "f64::INFINITY")) of
                                true ->
                                    case al_truthy(xar_str_contains_p(al_nth(3, R3), "f64::NEG_INFINITY")) of
                                        true ->
                                            case (not al_truthy(xar_str_contains_p(al_car(al_cdr(R3)), "case inf:"))) of
                                                true ->
                                                    case (not al_truthy(xar_str_contains_p(al_nth(3, R3), "inf =>"))) of
                                                        true ->
                                                            xar_st_run_py(
                                                                Td,
                                                                "inf-literals python execution",
                                                                al_car(al_cdr(R3)),
                                                                "print(two(), [minf(float('inf')), minf(-float('inf')), minf(42)])",
                                                                "[inf, -inf, [inf, 2.5]] [1, -1, 0]"
                                                            );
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
    Ok4 = case al_truthy(al_car(R4)) of
        true ->
            case al_truthy(xar_str_contains_p(al_car(al_cdr(R4)), "\\udcff")) of
                true ->
                    case al_truthy(xar_str_contains_p(al_car(al_cdr(R4)), "\\udc80")) of
                        true ->
                            case al_truthy(xar_str_contains_p(al_car(al_cdr(R4)), ("caf" ++ bytes_byte(195) ++ bytes_byte(169)))) of
                                true ->
                                    case al_truthy(xar_str_contains_p(al_nth(2, R4), "\\udcff")) of
                                        true ->
                                            case al_truthy(xar_str_contains_p(al_nth(3, R4), "\\u{FFFD}")) of
                                                true ->
                                                    xar_st_run_py(Td, "non-utf8-bytes python execution", al_car(al_cdr(R4)), "print(main())", "4");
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
    Ok = case al_truthy(Ok1) of
        true ->
            case al_truthy(Ok2) of
                true ->
                    case al_truthy(Ok3) of true -> Ok4; false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "fix3-slash-shadow-inf-bytes",
        Ok,
        case al_truthy(Ok) of
            true -> "slash binders, builtin shadowing, inf literals, non-UTF-8 bytes";
            false -> ("slash=" ++ xar_st_m_tf(Ok1) ++ xar_st_m_flags([("shadow")(Ok2), ("inf")(Ok3), ("bytes")(Ok4)]))
        end
    ).

%% Symbol `case` keys, a `t`/`else` default that is not the last clause, and the JS `int` helper on VT / FF / NUL.
%% The rendered code is executed under python3 / node and compared with what Alien itself returns.
% !caps: (!io !fs !exec)
xar_st_sym_case(Td) ->
    Src = ("(def c9 (x) (case x (t \"all\") (1 \"one\")))\n" ++ "(def c8 (x) (case x (else \"all\") (1 \"one\")))\n" ++ "(def c7 (x) (case x (1 \"one\") (else \"dflt\") (2 \"two\")))\n" ++ "(def cs (x) (case x (a 1) (b 2) (else 3)))\n" ++ "(def cl (x) (case x ((a b) 1) ((c) 2) (otherwise 4) (else 3)))\n" ++ "(def main () (list (c9 1) (c9 5) (c8 1) (c7 1) (c7 2) (cs 'b) (cs 'z) (cl 'b) (cl 'c) (cl 'otherwise) (cl 'q) (cs 'a) (cl 'a)))\n" ++ "(def ints () (list (int \"" ++ bytes_byte(11) ++ "12\") (int \"" ++ bytes_byte(12) ++ "12\") (int \"" ++ bytes_byte(0) ++ "12\") " ++ "(int \"12" ++ bytes_byte(0) ++ "5\") (int \" " ++ bytes_byte(11) ++ "-3\") (int \" \t-7x\") (int \"+5\") (int \"\")))\n"),
    Want = "all,all,all,one,dflt,2,3,1,2,4,3,1,1",
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("symbol-case-keys", nil, al_cdr(Pres));
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render(
                Forms,
                (py("py"))(js("js"), ts("ts"), rs("rust")),
                [begin
                    Pyb = xar_which_cached("python3", Td),
                    Nodeb = xar_which_cached("node", Td),
                    {values, PyRun, PyDet} = xar_exec_expect(
                        "python3",
                        Pyb,
                        [Pyb, "-"],
                        (py ++ "\nprint(\",\".join(map(str, main())))\n"),
                        Want,
                        "symbol-case-keys python execution",
                        (Td ++ "/x")
                    ),
                    {values, JsRun, JsDet} = xar_exec_expect(
                        "node",
                        Nodeb,
                        [Nodeb, "-"],
                        (js ++ "\nconsole.log(main().map(String).join(\",\"), ints().map(String).join(\",\"));\n"),
                        (Want ++ " 0,0,0,12,0,-7,5,0"),
                        "symbol-case-keys javascript execution",
                        (Td ++ "/x")
                    ),
                    Ok = case al_truthy(PyRun) of
                        true ->
                            case al_truthy(JsRun) of
                                true ->
                                    case al_truthy(xar_has_all(ts, "const sym = (s: string): symbol => Symbol.for(s)", "case sym(\"a\"):")) of
                                        true ->
                                            xar_st_m_chk(rs, [a__has("== sym(\"a\")"), a__no("const sym")]);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xar_st_report(
                        "symbol-case-keys",
                        Ok,
                        case al_truthy(Ok) of
                            true -> ("symbol case keys (single and list) and a non-last t/else default behave as in Alien under python3/node; js int skips only space/tab/CR/LF (VT, FF, leading NUL give 0; embedded NUL stops the number)" ++ xar_live_skip_note(PyDet, JsDet));
                            false -> ("py=" ++ PyDet ++ " js=" ++ JsDet)
                        end
                    )
                end]
            )
    end.

%% Self-test verifying `;;` docblock preservation, escaping, indentation, `--annotate` interplay, and banner/header filtering across py/js/ts/rust.
% !caps: (!io !fs !exec)
xar_st_docblocks(Td) ->
    Src = (";;; FILE-HEADER-MUST-NOT-ATTACH\n" ++ ";;; Second file header line\n" ++ "\n" ++ ";;; ========\n" ++ ";; --------\n" ++ ";; Core math module.\r\n" ++ "(module doc.math\n" ++ "  (export Box make-box Val ok-p add-safe)\n" ++ "  ;; Tagged value ADT.\n" ++ "  (data Val (Empty) (Num (v i64))) ;; TRAILING-MUST-NOT-ATTACH\n" ++ "  (struct Box (x i64))\n" ++ "\n" ++ "  ;; Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n" ++ "  ;;\n" ++ "  ;;   - preserves extra leading space\n" ++ "  (def add-safe ((x i64) (y i64)) -> i64\n" ++ "    (+ x y)))\n" ++ "\n" ++ "(import doc.math :as dm)\n" ++ "\n" ++ ";; Private helper after elided inline import.\n" ++ "(def- helper-double ((n i64)) -> i64\n" ++ "  (dm/add-safe n n))\n" ++ "\n" ++ ";;; ========\n" ++ ";;; SECTION-BANNER-MUST-NOT-ATTACH\n" ++ ";;; ========\n" ++ "(def no-doc-after-divider ((n i64)) -> i64 n)\n" ++ "\n" ++ ";; Pipe-escaped function docblock.\n" ++ "(def |pipe-fn| ((x i64)) -> i64 x)\n" ++ "\n" ++ ";; Macro docblock.\n" ++ "(defmacro id-mac (x) x)\n"),
    xar_with_parsed(
        "docblocks",
        forms,
        Src,
        xar_st_m_render_src(
            Src,
            forms,
            (py_out("py"))(js_out("js"), ts_out("ts"), rs_out("rust"), go_out("go"), erl_out("erl"), py_ann("py", true), js_ann("js", true), rs_ann("rust", true)),
            [xar_with_py_js_check(
                Td,
                "doc",
                'py-out',
                'js-out',
                'py-ok',
                'py-err',
                'js-ok',
                'js-err',
                xar_with_py_js_check(
                    Td,
                    "docann",
                    'py-ann',
                    'js-ann',
                    'pya-ok',
                    'pya-err',
                    'jsa-ok',
                    'jsa-err',
                    begin
                        PyChk = case al_truthy(xar_has_all(
                            'py-out',
                            "# Core math module.\n# module doc.math",
                            "# Tagged value ADT.\n",
                            "# Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n#\n#   - preserves extra leading space\n",
                            "# Private helper after elided inline import.\n# local\ndef helper_double",
                            "# Pipe-escaped function docblock.\n",
                            "# Macro docblock.\n"
                        )) of
                            true ->
                                case al_truthy(xar_has_all('py-ann', "# Alien: ", "# Private helper after elided inline import.")) of
                                    true ->
                                        xar_st_m_has_none(
                                            'py-out',
                                            ["FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========", "--------", "\r"]
                                        );
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        JsChk = case al_truthy(xar_has_all(
                            'js-out',
                            "/** Core math module. */\n// module doc.math",
                            "/** Tagged value ADT. */\n",
                            "/**\n * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n *\n *   - preserves extra leading space\n */\n",
                            "/** Private helper after elided inline import. */\n// local\n",
                            "/** Macro docblock. */\n"
                        )) of
                            true ->
                                case al_truthy(xar_has_all('js-ann', "// Alien: ", "/** Private helper after elided inline import. */")) of
                                    true ->
                                        xar_st_m_has_none(
                                            'js-out',
                                            ["*/ alert(1)", "FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========"]
                                        );
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        TsChk = xar_st_m_chk(
                            'ts-out',
                            [a__has(
                                "/** Core math module. */\nexport namespace doc.math",
                                "  /** Tagged value ADT. */\n",
                                "  /**\n   * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n   *\n   *   - preserves extra leading space\n   */\n",
                                "/** Private helper after elided inline import. */\n"
                            ), a__no(
                                "*/ alert(1)",
                                "FILE-HEADER-MUST-NOT-ATTACH",
                                "SECTION-BANNER-MUST-NOT-ATTACH",
                                "TRAILING-MUST-NOT-ATTACH"
                            )]
                        ),
                        RsChk = case al_truthy(xar_has_all(
                            'rs-out',
                            "/// Core math module.\npub mod doc {",
                            "        /// Tagged value ADT.\n",
                            "        /// Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n        ///\n        ///   - preserves extra leading space\n        pub fn add_safe",
                            "/// Private helper after elided inline import.\n// local\nfn helper_double",
                            "/// Macro docblock.\n"
                        )) of
                            true ->
                                case al_truthy(xar_has_all('rs-ann', "// Alien: ", "/// Private helper after elided inline import.")) of
                                    true ->
                                        xar_st_m_has_none(
                                            'rs-out',
                                            ["FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========"]
                                        );
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        GoChk = xar_st_m_chk(
                            'go-out',
                            [a__has(
                                "// Core math module.\n// module doc.math",
                                "// Pipe-escaped function docblock.\nfunc pipeFn",
                                "// Private helper after elided inline import.\n// local\nfunc helperDouble"
                            ), a__no("FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH")]
                        ),
                        ErlChk = xar_st_m_chk(
                            'erl-out',
                            [a__has(
                                "%% Core math module.\n% module doc.math",
                                "%% Pipe-escaped function docblock.\n% -spec pipe_fn(",
                                "%% Private helper after elided inline import.\n% local\n"
                            ), a__no("FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH")]
                        ),
                        Ok = case al_truthy('py-ok') of
                            true ->
                                case al_truthy('js-ok') of
                                    true ->
                                        case al_truthy('pya-ok') of
                                            true ->
                                                case al_truthy('jsa-ok') of
                                                    true ->
                                                        case al_truthy(PyChk) of
                                                            true ->
                                                                case al_truthy(JsChk) of
                                                                    true ->
                                                                        case al_truthy(TsChk) of
                                                                            true ->
                                                                                case al_truthy(RsChk) of
                                                                                    true ->
                                                                                        case al_truthy(GoChk) of true -> ErlChk; false -> nil end;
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
                        xar_st_report(
                            "docblocks",
                            Ok,
                            case al_truthy(Ok) of
                                true -> "docblocks preserved in py/js/ts/rust/go/erl (nested module indent, */ escape, |pipe-fn|, --annotate, banners/dividers/trailing skipped)";
                                false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err'), ("pya_ok")('pya-ok', 'pya-err'), ("jsa_ok")('jsa-ok', 'jsa-err')]) ++ xar_st_m_flags([("py_chk")(PyChk), ("js_chk")(JsChk), ("ts_chk")(TsChk), ("rs_chk")(RsChk), ("go_chk")(GoChk), ("erl_chk")(ErlChk)]) ++ " py_err=" ++ 'py-err' ++ " js_err=" ++ 'js-err')
                            end
                        )
                    end
                )
            )]
        )
    ).

%% Write one rendered Go test program to a temporary `.go` file, syntax-check it via `gofmt`, and unlink it.
% !caps: (!io !fs !exec)
xar_st_go_check_one(Td, Stem, SrcGo) ->
    xar_st_m_with_val(Td, (ok(err, (Stem ++ ".go"), SrcGo, "go"))(), [{values, ok, err}]).

%% Self-test verifying the Go renderer across `go`/`golang` aliases, ADTs, generics, injective mangling, docblocks, actors, contracts, and `gofmt`.
% !caps: (!io !fs !exec)
xar_st_go(Td) ->
    NormOk = ((xar_norm_lang("go") =:= "go") andalso
        (xar_norm_lang("golang") =:= "go") andalso
        (xar_norm_lang("GoLang") =:= "go")),
    RichSrc = (";;; ============================================================================\n" ++ ";;; Section 1: Should NOT attach as docblock\n" ++ ";;; ============================================================================\n" ++ "(def no-banner-doc ((x i64)) -> i64 x)\n\n" ++ ";; Detached comment before blank line.\n\n" ++ "(def detached-doc ((x i64)) -> i64 x)\n\n" ++ ";; Core ADT module.\n" ++ "(module adt.core\n" ++ "  ;; Generic option sum type.\n" ++ "  (data (Option a) (None) (Some (val a)))\n" ++ "  (data (Result ok err) (Ok (val ok)) (Err (msg err)))\n" ++ "  ;; Boxed value struct.\n" ++ "  (struct (Box a) (val a))\n" ++ "  ;; Unwraps positive option values.\n" ++ "  ;; Falls back when None or non-positive.\n" ++ "  (def unwrap-pos ((opt (Option i64)) (fb i64 (>= fb 0))) -> (i64 (>= result 0))\n" ++ "    (decreases fb)\n" ++ "    (match opt\n" ++ "      (None fb)\n" ++ "      ((Some v) :when (> v 0) v)\n" ++ "      ((Some _) fb)))\n" ++ "  ;; Pure macro inside module.\n" ++ "  (defmacro when-ok (c &rest body)\n" ++ "    `(if ,c (progn ,@body) nil)))\n\n" ++ "(import adt.core :as adt)\n\n" ++ ";; Injective mangling + Go keywords + literals + actors.\n" ++ "(def foo-bar ((type i64) (func i64) (range i64) (select i64)) -> i64\n" ++ "  (+ type func range select))\n" ++ "(def foo_bar ((chan i64) (defer i64) (go i64) (map map)) -> any !actors\n" ++ "  (let* ((big 1000000000000000000000000000000)\n" ++ "         (inf 1e999)\n" ++ "         (ninf -1e999)\n" ++ "         (nan (f64/ (f64 0) (f64 0)))\n" ++ "         (raw \"a\\nb\\t\\\"" ++ bytes_byte(255) ++ bytes_byte(128) ++ "caf" ++ bytes_byte(195) ++ bytes_byte(169) ++ "\")\n" ++ "         (opt (adt/Some (adt/box-val (adt/make-box 42))))\n" ++ "         (res (adt/unwrap-pos opt 0))\n" ++ "         (fut (par-let ((a (force (future 10))) (b 20)) (+ a b)))\n" ++ "         (rm (recv-match\n" ++ "               ((or 'ping 'pong) 1)\n" ++ "               ((:after 100) 0))))\n" ++ "    (with-arena\n" ++ "      (catch-return\n" ++ "        (if (> res 0)\n" ++ "          (return-val (list big inf ninf nan raw fut rm chan defer go (get map 'k)))\n" ++ "          (foo-bar 1 2 3 4))))))\n" ++ "(def punct-arg (|-|) (+ |-| 1))\n"),
    Pres1 = xar_parse_lisp(xar_st_synthetic_src()),
    Pres2 = xar_parse_lisp(RichSrc),
    case (al_null(al_car(Pres1)) orelse al_null(al_car(Pres2))) of
        true -> xar_st_report("go-renderer", nil, "failed to parse go self-test sources");
        false ->
            GoSyn = xar_st_m_r(al_cdr(Pres1), "go", true),
            xar_st_m_render_src(
                RichSrc,
                al_cdr(Pres2),
                (go_rich("go"))(go_rich_ann("go", true)),
                [begin
                    {values, Ok1, Err1} = xar_st_go_check_one(Td, "go_syn", GoSyn),
                    {values, Ok2, Err2} = xar_st_go_check_one(Td, "go_rich", 'go-rich'),
                    {values, Ok3, Err3} = xar_st_go_check_one(Td, "go_rich_ann", 'go-rich-ann'),
                    SynChk = xar_has_all(
                        GoSyn,
                        "// [Alien pure view (go)",
                        "package alien",
                        "// Alien: ",
                        "type Pt struct",
                        "func makePt(",
                        "switch ",
                        "alSym(",
                        "alWrap("
                    ),
                    RichChk = xar_st_m_chk(
                        'go-rich',
                        [a__has(
                            "type AdtCore__Option[A any] interface",
                            "type AdtCore__None[A any] struct{}",
                            "type AdtCore__Some[A any] struct",
                            "type AdtCore__Result[Ok any, Err any] interface",
                            "\tVal Ok\n",
                            "\tMsg Err\n",
                            "type AdtCore__Box[A any] struct",
                            "func adt_core__whenOk(c any, body ...any)",
                            "func fooBar(",
                            "func foo_bar(",
                            "type_ int64",
                            "func_ int64",
                            "range_ int64",
                            "select_ int64",
                            "alBigInt(\"1000000000000000000000000000000\")",
                            "alInf(1)",
                            "alInf(-1)",
                            "\\xff\\x80",
                            "alAssert(",
                            "// decreases: ",
                            "// !caps: !actors",
                            "alFuture(",
                            "alRecvTimeout(",
                            "alCatchReturn(",
                            "alQuasiquote(",
                            "_, ok := __xar_m.(AdtCore__None[int64])",
                            "_, ok := __xar_m.(AdtCore__Some[int64])",
                            "if r := recover(); r != nil"
                        ), a__no("alIsStruct", "func punctArg(_ ", "import \"")]
                    ),
                    DocChk = case al_truthy(xar_st_m_chk(
                        'go-rich',
                        [a__has(
                            "// Core ADT module.\n// module adt.core\n",
                            "// Generic option sum type.\ntype AdtCore__Option",
                            "// Boxed value struct.\ntype AdtCore__Box",
                            "// Unwraps positive option values.\n// Falls back when None or non-positive.\nfunc adt_core__unwrapPos",
                            "// Pure macro inside module.\n// macro\nfunc adt_core__whenOk",
                            "// Injective mangling + Go keywords + literals + actors.\nfunc fooBar"
                        ), a__no("Should NOT attach", "Detached comment")]
                    )) of
                        true ->
                            xar_has_all(
                                'go-rich-ann',
                                "// Alien: ",
                                "// Injective mangling + Go keywords + literals + actors.\nfunc fooBar"
                            );
                        false -> nil
                    end,
                    Ok = case al_truthy(NormOk) of
                        true ->
                            case al_truthy(Ok1) of
                                true ->
                                    case al_truthy(Ok2) of
                                        true ->
                                            case al_truthy(Ok3) of
                                                true ->
                                                    case al_truthy(SynChk) of
                                                        true ->
                                                            case al_truthy(RichChk) of true -> DocChk; false -> nil end;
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
                    xar_st_report(
                        "go-renderer",
                        Ok,
                        case al_truthy(Ok) of
                            true -> ("gofmt=" ++ xar_okstr(Ok1, Err1) ++ "/" ++ xar_okstr(Ok2, Err2) ++ "/" ++ xar_okstr(Ok3, Err3) ++ ", go/golang norm, ADT/generics, injective mangling, docblocks & --annotate ok");
                            false -> ("norm=" ++ xar_st_m_tf(NormOk) ++ " ok1=" ++ xar_okstr(Ok1, Err1) ++ " ok2=" ++ xar_okstr(Ok2, Err2) ++ " ok3=" ++ xar_okstr(Ok3, Err3) ++ xar_st_m_flags([("syn")(SynChk), ("rich")(RichChk), ("doc")(DocChk)]) ++ " e1=" ++ Err1 ++ " e2=" ++ Err2 ++ " e3=" ++ Err3)
                        end
                    )
                end]
            )
    end.

%% Self-test verifying the Erlang renderer across `-module`/`-export`, records, ADTs, shadowing, actors, injective mangling, docblocks, and `erlc`.
% !caps: (!io !fs !exec)
xar_st_erl(Td) ->
    Src = (";;; ============================================================================\n" ++ ";;; Section 1: Erlang self-test\n" ++ ";;; ============================================================================\n" ++ "\n" ++ ";; Detached comment followed by blank line must NOT attach.\n" ++ "\n" ++ ";; Option ADT for testing tagged tuples.\n" ++ "(data (Option a) (None) (Some (val a)))\n" ++ ";; Point record.\n" ++ "(defstruct pt x y)\n" ++ ";; Helper with shadowed let* bindings.\n" ++ "(def- helper-inc ((x i64))\n" ++ "  (let* ((x (fx+ x 1))\n" ++ "         (y (fx* x 2))\n" ++ "         (x (fx+ y 3)))\n" ++ "    x))\n" ++ ";; Actor demo with spawn, send, recv-match, and timeout.\n" ++ "(def actor-demo ((opt (Option i64))) !actors\n" ++ "  (let* ((me (self))\n" ++ "         (_p (spawn helper-inc (list 5)))\n" ++ "         (_s (send me (Some 42)))\n" ++ "         (v (match opt\n" ++ "              (None 0)\n" ++ "              ((Some n) :when (> n 0) n)\n" ++ "              ((Some _) 0)))\n" ++ "         (r (recv-match\n" ++ "              ((Some m) :when (> m 0) m)\n" ++ "              ((:after 100) nil))))\n" ++ "    (if (and r (> v 0))\n" ++ "      (+ r v 1000000000000000000000000000000)\n" ++ "      (list (f64 \"nan\") (f64 \"inf\") (f64 \"-inf\") #(1 2) (map 'k 1)))))\n" ++ "(def foo-bar (x) x)\n" ++ "(def foo_bar (x) (+ x 1))\n" ++ "(def case (after) (if after 1 2))\n" ++ "(def guard-truthy (v) (match v (x :when x 1) (x :when (and x (> x 0)) 2) (_ 0)))\n" ++ "(def under-arg (__) (+ __ 1))\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("erlang-renderer", nil, al_cdr(Pres));
        false ->
            Forms = al_cdr(Pres),
            {values, Out, Df, St, Ef, _Lines} = xar_render_program_src(Src, Forms, "erl", nil),
            OutAnn = xar_st_m_rs(Src, Forms, "erl", true),
            OutNodoc = xar_st_m_r(Forms, "erl", nil),
            Ep = xar_path_join(Td, "alien_mod.erl"),
            write_file(Ep, Out),
            {values, ErlcOk, ErlcErr} = xar_validate_erl(Ep, Td),
            xar_safe_unlink(Ep),
            xar_safe_unlink(xar_path_join(Td, "alien_mod.beam")),
            OkHdr = xar_has_all(
                Out,
                "% [Alien pure view (erlang) | 7 fns, 2 structs | 1 effectful]",
                "-module(alien_mod).",
                "-export([actor_demo/1, foo_bar/1, foo_bar_2/1, case_/1, guard_truthy/1, under_arg/1])."
            ),
            OkNoPriv = (not al_truthy(xar_str_contains_p(Out, "helper_inc/1"))),
            OkStructs = xar_has_all(
                Out,
                "-record(pt, {x, y}).",
                "%% -type option(A) :: {none} | {some, A}.",
                "make_pt(X, Y) -> #pt{x = X, y = Y}."
            ),
            OkShadow = xar_has_all(Out, "X_1 = al_wrap((X + 1))", "X_2 = al_wrap((Y + 3))"),
            OkActors = xar_has_all(
                Out,
                "self()",
                "spawn(fun() -> helper_inc(5) end)",
                "(Me ! {some, 42})",
                "receive",
                "{some, M} when (M > 0) -> M",
                "after 100 ->"
            ),
            OkExprs = xar_st_m_chk(
                Out,
                [a__has(
                    "case ",
                    "true -> ",
                    "false -> ",
                    "1000000000000000000000000000000",
                    "al_vec([1, 2])",
                    "#{k => 1}",
                    "al_wrap(",
                    "al_truthy(",
                    "case_(After) ->",
                    "when ((X =/= nil) andalso (X =/= false)) -> 1",
                    "when (((X_1 =/= nil) andalso (X_1 =/= false)) andalso (X_1 > 0)) -> 2",
                    "under_arg(_V) ->"
                ), a__no("when al_truthy(", "when (al_truthy(", "under_arg(_)")]
            ),
            OkNoUnusedHelpers = (not al_truthy(xar_str_contains_p(Out, "al_div("))),
            OkDocs = case al_truthy(xar_st_m_chk(
                Out,
                [a__has(
                    "%% Option ADT for testing tagged tuples.\n%% -type option(A)",
                    "%% Point record.\n-record(pt, {x, y}).",
                    "%% Helper with shadowed let* bindings.\n% local\n",
                    "%% Actor demo with spawn, send, recv-match, and timeout.\n% !caps: !actors"
                ), a__no("Detached comment", "Section 1: Erlang self-test")]
            )) of
                true ->
                    case al_truthy(xar_has_all(OutAnn, "% Alien: (def actor-demo", "%% Actor demo with spawn")) of
                        true ->
                            xar_st_m_chk(OutNodoc, [a__has("-module(alien_mod)."), a__no("%% Actor demo with spawn")]);
                        false -> nil
                    end;
                false -> nil
            end,
            OkCounts = ((Df =:= 7) andalso (St =:= 2) andalso (Ef =:= 1)),
            Ok = case al_truthy(ErlcOk) of
                true ->
                    case al_truthy(OkHdr) of
                        true ->
                            case al_truthy(OkNoPriv) of
                                true ->
                                    case al_truthy(OkStructs) of
                                        true ->
                                            case al_truthy(OkShadow) of
                                                true ->
                                                    case al_truthy(OkActors) of
                                                        true ->
                                                            case al_truthy(OkExprs) of
                                                                true ->
                                                                    case al_truthy(OkNoUnusedHelpers) of
                                                                        true ->
                                                                            case al_truthy(OkDocs) of true -> OkCounts; false -> nil end;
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
            xar_st_report(
                "erlang-renderer",
                Ok,
                case al_truthy(Ok) of
                    true -> ("erlc=" ++ xar_okstr(ErlcOk, ErlcErr) ++ " header/export/records/ADTs/shadowing/actors/mangling/docblocks+annotate ok");
                    false -> ("erlc=" ++ xar_okstr(ErlcOk, ErlcErr) ++ " err=" ++ xar_trim(ErlcErr) ++ " hdr=" ++ al_str(OkHdr) ++ " nopriv=" ++ al_str(OkNoPriv) ++ " structs=" ++ al_str(OkStructs) ++ " shadow=" ++ al_str(OkShadow) ++ " actors=" ++ al_str(OkActors) ++ " exprs=" ++ al_str(OkExprs) ++ " unused=" ++ al_str(OkNoUnusedHelpers) ++ " docs=" ++ al_str(OkDocs) ++ " counts=" ++ al_str(OkCounts))
                end
            )
    end.

%% Verify that both AST-level and source-preserving compact renderers keep `map-get-or` un-renamed when `get-or` is shadowed.
% -spec xar_st_compact_shadow_kept_p(string()) -> boolean().
xar_st_compact_shadow_kept_p(Src) ->
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> nil;
        false ->
            Forms = al_cdr(Pres),
            {values, Cmp, _A, _B, _C, _D} = xar_render_compact(Forms, "", nil),
            Cs = xar_st_m_rcmp_src(Src, Forms, nil),
            case al_truthy(xar_str_contains_p(Cmp, "(map-get-or m")) of
                true ->
                    xar_str_contains_p(Cs, "(map-get-or m");
                false -> nil
            end
    end.

%% Self-test verifying parameterized containers (`pvec`/`!vec`/`!map`/`pair`), `@unique` annotations,
%% container/index guards for `map-get-or`/`get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or`/`try-parse-lisp`,
%% compact shadow protection across 7 targets, and the Wave-T15 renderer self-test suite.
% !caps: (!io !fs !exec !try)
xar_st_containers_and_helpers(Td) ->
    Src = ("(struct Bag (pv (pvec i64)) (uv (!vec str)) (um (!map str i64)) (pr (pair str i64)) (nested (pvec (vec i64))))\n" ++ "(def lookup ((m (!map str i64)) (v (!vec i64)) (p (pvec i64)) (xs (list i64))) -> (pair str i64)\n" ++ "  (let* (((u (!vec i64)) v)\n" ++ "         (a (map-get-or m \"a\" 99))\n" ++ "         (b (get-or m \"nilk\" 99))\n" ++ "         (c (map-get-or m \"missing\" 7))\n" ++ "         (d (vec-get-or u -1 -1))\n" ++ "         (e (vec-get-or u 9 -5))\n" ++ "         (f (pvec-get-or p 0 -2))\n" ++ "         (g (pvec-get-or p -9 -3))\n" ++ "         (h (list-head-or xs 11))\n" ++ "         (k (list-head-or nil 13)))\n" ++ "    (list a b c d e f g h k)))\n" ++ "(def parse-demo ((s str)) (try-parse-lisp s))\n" ++ "(def run-demo ()\n" ++ "  (lookup (map \"a\" 1 \"nilk\" nil) #(10 20) #(30 40) '(5 6)))\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("containers-and-helpers", nil, al_cdr(Pres));
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render(
                Forms,
                (py("py"))(js("js"), ts("ts"), rs("rust"), go_out("go"), erl_out("erl")),
                [begin
                    {values, Cmp, _A7, _B7, _C7, _D7} = xar_render_compact(Forms, "", nil),
                    xar_st_m_with_val(
                        Td,
                        (go_fmt_ok('go-fmt-err', "ct_helpers.go", 'go-out', "go"))(erlc_ok('erlc-err', "alien_mod.erl", 'erl-out', "erl")),
                        [begin
                            Pyb = xar_which_cached("python3", Td),
                            Nodeb = xar_which_cached("node", Td),
                            PyWant = "1,None,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok",
                            JsWant = "1,null,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok",
                            PyDrv = (py ++ "\ndef _chk(fn):\n" ++ "    try:\n" ++ "        fn()\n" ++ "        return 'bad'\n" ++ "    except TypeError:\n" ++ "        return 'ok'\n" ++ "print(\",\".join(map(str, run_demo()))" ++ " + '|' + _chk(lambda: al_vec_get_or([10,20], 5.5, -1))" ++ " + '|' + _chk(lambda: al_vec_get_or([10,20], True, -1))" ++ " + '|' + _chk(lambda: al_vec_get_or('hello', 0, -1))" ++ " + '|' + _chk(lambda: al_map_get_or([0, 20], 0, 99))" ++ " + '|' + _chk(lambda: al_list_head_or('abc', -1))" ++ " + '|' + _chk(lambda: al_list_head_or(42, -1)))\n"),
                            JsDrv = (js ++ "\nfunction _chk(fn) { try { fn(); return 'bad'; } catch (e) { return e instanceof TypeError ? 'ok' : 'bad:' + e; } }\n" ++ "console.log(runDemo().map(String).join(',')" ++ " + '|' + _chk(() => al_vec_get_or([10n, 20n], 5.5, -1n))" ++ " + '|' + _chk(() => al_vec_get_or([10n, 20n], true, -1n))" ++ " + '|' + _chk(() => al_vec_get_or('hello', 0n, -1n))" ++ " + '|' + _chk(() => al_map_get_or([0n, 20n], 0n, 99n))" ++ " + '|' + _chk(() => al_list_head_or('abc', -1n))" ++ " + '|' + _chk(() => al_list_head_or(42n, -1n)));\n"),
                            {values, PyRun, PyDet} = xar_exec_expect(
                                "python3",
                                Pyb,
                                [Pyb, "-"],
                                PyDrv,
                                PyWant,
                                "containers-and-helpers python",
                                (Td ++ "/x")
                            ),
                            {values, JsRun, JsDet} = xar_exec_expect(
                                "node",
                                Nodeb,
                                [Nodeb, "-"],
                                JsDrv,
                                JsWant,
                                "containers-and-helpers node",
                                (Td ++ "/x")
                            ),
                            PyOk = case al_truthy(PyRun) of
                                true ->
                                    xar_has_all(
                                        py,
                                        "pv: list[int]",
                                        "uv: list[str]",
                                        "um: dict[str, int]",
                                        "pr: tuple[str, int]",
                                        "u: list[int] = v  # !unique",
                                        "try_parse_lisp(s)"
                                    );
                                false -> nil
                            end,
                            JsOk = case al_truthy(JsRun) of true -> xar_str_contains_p(js, "tryParseLisp(s)"); false -> nil end,
                            TsOk = xar_has_all(
                                ts,
                                "pv: readonly bigint[]",
                                "uv: readonly string[]",
                                "um: ReadonlyMap<string, bigint>",
                                "pr: [string, bigint]",
                                "nested: readonly (readonly bigint[])[]",
                                "const u: readonly bigint[] = v; // !unique",
                                "al_map_get_or",
                                "al_vec_get_or",
                                "al_list_head_or"
                            ),
                            RsOk = xar_has_all(
                                rs,
                                "pv: Vec<i64>",
                                "uv: Vec<String>",
                                "um: HashMap<String, i64>",
                                "pr: (String, i64)",
                                "let u: Vec<i64> = v; // !unique",
                                "try_parse_lisp(s)"
                            ),
                            GoOk = case al_truthy('go-fmt-ok') of
                                true ->
                                    xar_has_all(
                                        'go-out',
                                        "Pv []int64",
                                        "Uv []string",
                                        "Um map[string]int64",
                                        "Nested [][]int64",
                                        "alMapGetOr(",
                                        "alVecGetOr(",
                                        "alListHeadOr(",
                                        "tryParseLisp(s)"
                                    );
                                false -> nil
                            end,
                            ErlOk = case al_truthy('erlc-ok') of
                                true ->
                                    xar_has_all(
                                        'erl-out',
                                        "list(integer())",
                                        "#{string() => integer()}",
                                        "al_map_get_or(",
                                        "al_vec_get_or(",
                                        "al_list_head_or(",
                                        "al_try_parse_lisp(S)"
                                    );
                                false -> nil
                            end,
                            CmpRe = xar_parse_lisp(Cmp),
                            ShOk = case al_truthy(xar_st_compact_shadow_kept_p("(defmacro get-or (m k d) 0)\n(def f (m) (map-get-or m \"a\" 1))\n")) of
                                true ->
                                    case al_truthy(xar_st_compact_shadow_kept_p("(data D (get-or (x i64)))\n(def f (m) (map-get-or m \"a\" 1))\n")) of
                                        true ->
                                            case al_truthy(xar_st_compact_shadow_kept_p("(struct get (or i64))\n(def f (m) (map-get-or m \"a\" 1))\n")) of
                                                true ->
                                                    xar_st_compact_shadow_kept_p("(import ext :only (get-or))\n(def f (m) (map-get-or m \"a\" 1))\n");
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            CmpOk = case (not al_null(al_car(CmpRe))) of
                                true ->
                                    case al_truthy(xar_has_all(
                                        Cmp,
                                        "(pvec i64)",
                                        "(!vec i64)",
                                        "(!map str i64)",
                                        "(get-or m",
                                        "(vec-get-or u",
                                        "(pvec-get-or p",
                                        "(list-head-or xs",
                                        "(try-parse-lisp s)"
                                    )) of
                                        true ->
                                            ShOk;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Ok = case al_truthy(PyOk) of
                                true ->
                                    case al_truthy(JsOk) of
                                        true ->
                                            case al_truthy(TsOk) of
                                                true ->
                                                    case al_truthy(RsOk) of
                                                        true ->
                                                            case al_truthy(GoOk) of
                                                                true ->
                                                                    case al_truthy(ErlOk) of true -> CmpOk; false -> nil end;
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
                            OkOrig = xar_st_report(
                                "containers-and-helpers",
                                Ok,
                                case al_truthy(Ok) of
                                    true -> ("pvec/!vec/!map types, @unique comments, py/js/go/erl container+index guards, gofmt+erlc, compact shadow guards ok" ++ xar_live_skip_note(PyDet, JsDet));
                                    false -> ("py=" ++ al_str(PyOk) ++ ":" ++ PyDet ++ " js=" ++ al_str(JsOk) ++ ":" ++ JsDet ++ " ts=" ++ al_str(TsOk) ++ " rs=" ++ al_str(RsOk) ++ " go=" ++ al_str(GoOk) ++ ":" ++ 'go-fmt-err' ++ " erl=" ++ al_str(ErlOk) ++ ":" ++ 'erlc-err' ++ " cmp=" ++ al_str(CmpOk) ++ " sh=" ++ al_str(ShOk))
                                end
                            ),
                            OkT15 = xar_t15_test_run(Td),
                            OkT18b = xar_t18b_test_run(Td),
                            OkT21a = xar_t21a_test_run(Td),
                            case al_truthy(OkOrig) of
                                true ->
                                    case al_truthy(OkT15) of
                                        true ->
                                            case al_truthy(OkT18b) of true -> OkT21a; false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end]
                    )
                end]
            )
    end.

%% R4-10: match or-patterns with bindings (py/js/ts/rust + expr + guarded), nested cons-patterns, Rust non-ADT fallback.
% !caps: (!io !fs !exec)
xar_st_r4_10_match(Td) ->
    Src = ("(data E (A (x i64) (y i64)) (B (y i64) (x i64)))\n" ++ "(def f ((e E)) -> i64 (match e ((or (A x y) (B y x)) (- x y))))\n" ++ "(def fg ((e E)) -> i64 (match e ((or (A x y) (B y x)) :when (> x y) (- x y)) (_ 0)))\n" ++ "(def fexpr ((e E)) -> i64 (+ 1 (match e ((or (A x y) (B y x)) (- x y)))))\n" ++ "(def g (xs) (match xs ((cons a (cons b rest)) (list a b rest)) ((cons a nil) (list a)) (nil 'empty) (_ 'other)))\n" ++ "(def g2 (xs) (match xs ((cons a (list b c)) (list a b c)) (_ 'nope)))\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("r4-10-match-or-cons-rust", nil, al_cdr(Pres));
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render(
                Forms,
                (py("py"))(js("js"), ts("ts"), rs("rust")),
                [xar_with_py_js_check(
                    Td,
                    "r410",
                    py,
                    js,
                    'py-ok',
                    'py-err',
                    'js-ok',
                    'js-err',
                    begin
                        Pyb = xar_which_cached("python3", Td),
                        Nodeb = xar_which_cached("node", Td),
                        PyWant = "7 7 7 0 8 8 [1, 2, [3, 4]] [9] empty other [10, 20, 30] nope",
                        JsWant = "7,7,7,0,8,8",
                        {values, PyRun, PyDet} = xar_exec_expect(
                            "python3",
                            Pyb,
                            [Pyb, "-"],
                            (py ++ "\nprint(f(A(10, 3)), f(B(3, 10)), fg(A(10, 3)), fg(B(10, 3)), " ++ "fexpr(A(10, 3)), fexpr(B(3, 10)), " ++ "g([1, 2, 3, 4]), g([9]), g(None), g(42), g2([10, 20, 30]), g2([10]))\n"),
                            PyWant,
                            "r4-10 python execution",
                            (Td ++ "/x")
                        ),
                        {values, JsRun, JsDet} = xar_exec_expect(
                            "node",
                            Nodeb,
                            [Nodeb, "-"],
                            (js ++ "\nconsole.log([f(A(10n, 3n)), f(B(3n, 10n)), fg(A(10n, 3n)), fg(B(10n, 3n)), " ++ "fexpr(A(10n, 3n)), fexpr(B(3n, 10n))].map(String).join(\",\"));\n"),
                            JsWant,
                            "r4-10 node execution",
                            (Td ++ "/x")
                        ),
                        RsOk = xar_st_m_chk(
                            rs,
                            [a__has("E::A(x, y) | E::B(y, x) =>", "is_pair(__xar_m)", ".is_none()"), a__no("y_2", "x_2", "===", "null")]
                        ),
                        TsOk = xar_has_all(ts, "const x = __xar_m.x;", "const y = __xar_m.y;"),
                        PyTxt = xar_st_m_chk(py, [a__has("case A(x, y) | B(y, x):", "case [a, b, *rest]:"), a__no("*[")]),
                        Ok = case al_truthy('py-ok') of
                            true ->
                                case al_truthy('js-ok') of
                                    true ->
                                        case al_truthy(PyRun) of
                                            true ->
                                                case al_truthy(JsRun) of
                                                    true ->
                                                        case al_truthy(RsOk) of
                                                            true ->
                                                                case al_truthy(TsOk) of true -> PyTxt; false -> nil end;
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
                        xar_st_report(
                            "r4-10-match-or-cons-rust",
                            Ok,
                            case al_truthy(Ok) of
                                true -> ("or-pattern bindings (py/js/ts/rust + guarded + expr), flattened cons patterns, Rust non-ADT fallback ok" ++ xar_live_skip_note(PyDet, JsDet));
                                false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ " py_run=" ++ PyDet ++ " js_run=" ++ JsDet ++ xar_st_m_flags([("rs")(RsOk), ("ts")(TsOk), ("py_txt")(PyTxt)]))
                            end
                        )
                    end
                )]
            )
    end.

%% Tests whether rendering a parsed program in `lang` fails closed (raises) instead of producing output.
% !caps: !try
xar_st_render_raises_p(Forms, Lang) ->
    R = al_try(fun() -> Out = xar_st_m_r(Forms, Lang, nil),
    Out end),
    (not (al_at(R, 0) =:= ok)).

%% Tests whether rendering fails closed for every language in a list.
% !caps: !try
xar_st_render_raises_all_p(Forms, Langs) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> true;
        false -> case al_truthy(xar_st_render_raises_p(Forms, al_car(Langs))) of
            true -> xar_st_render_raises_all_p(Forms, al_cdr(Langs));
            false -> nil
        end
    end.

%% Neon-audit #5: nested `else` binds and a top-level `else` head stays the catch-all (live py/node values match the
%% compiler); asymmetric or-patterns and binding ors a target cannot express faithfully fail closed.
% !caps: (!io !fs !exec !try)
xar_st_else_or_patterns(Td) ->
    Src = ("(data Wrapper (WrapElse (item any)))\n" ++ "(data Pair2 (P2 (a any) (b any)))\n" ++ "(def f ()\n" ++ "  (let ((else 1))\n" ++ "    (list (match (WrapElse 99) ((WrapElse else) else))\n" ++ "          (match (P2 3 4) ((P2 _ else) else))\n" ++ "          (match 7 (else else))\n" ++ "          (match (P2 5 6) ((or (P2 else 0) (P2 else 6)) else) (_ 0))\n" ++ "          (match (WrapElse 8) ((WrapElse else) :when (> else 5) else) (_ 0)))))\n" ++ "(def g (a b) (match (P2 a b) ((or (P2 x _) (P2 _ x)) :when (>= x 1) x) (_ 0)))\n"),
    NogoSrc = ("(data Wrapper (WrapElse (item any)))\n" ++ "(def f () (let ((else 1)) (list (match (WrapElse 99) ((WrapElse else) else)) (match 7 (else else)))))\n"),
    AsymSrc = "(data Color Red Blue)\n(def f () (let ((else 1)) (match (Blue) ((or Red else) else))))\n",
    Pres = xar_parse_lisp(Src),
    Gres = xar_parse_lisp(NogoSrc),
    Ares = xar_parse_lisp(AsymSrc),
    case (al_null(al_car(Pres)) orelse al_null(al_car(Gres)) orelse al_null(al_car(Ares))) of
        true -> xar_st_report("else-or-pattern-semantics", nil, "self-test source parse error");
        false ->
            Forms = al_cdr(Pres),
            Gforms = al_cdr(Gres),
            Aforms = al_cdr(Ares),
            xar_st_m_render(
                Forms,
                (py("py"))(js("js")),
                [xar_st_m_render(
                    Gforms,
                    (rs("rust"))(er("erl"), go("go")),
                    [xar_with_py_js_check(
                        Td,
                        "elsepat",
                        py,
                        js,
                        'py-ok',
                        'py-err',
                        'js-ok',
                        'js-err',
                        begin
                            Pyb = xar_which_cached("python3", Td),
                            Nodeb = xar_which_cached("node", Td),
                            PyWant = "[99, 4, 1, 5, 8] 0 3 0",
                            JsWant = "99,4,1,5,8 0 3 0",
                            {values, PyRun, PyDet} = xar_exec_expect(
                                "python3",
                                Pyb,
                                [Pyb, "-"],
                                (py ++ "\nprint(f(), g(0, 5), g(3, 0), g(0, 0))\n"),
                                PyWant,
                                "else-pattern python execution",
                                (Td ++ "/x")
                            ),
                            {values, JsRun, JsDet} = xar_exec_expect(
                                "node",
                                Nodeb,
                                [Nodeb, "-"],
                                (js ++ "\nconsole.log([f().map(String).join(\",\"), g(0n, 5n), g(3n, 0n), g(0n, 0n)].map(String).join(\" \"));\n"),
                                JsWant,
                                "else-pattern node execution",
                                (Td ++ "/x")
                            ),
                            RsOk = (not al_truthy(xar_str_contains_p(rs, "WrapElse(_)"))),
                            ErOk = (not al_truthy(xar_str_contains_p(er, "{wrapelse, _} -> Else"))),
                            GoOk = xar_has_all(go, "if __xar_v, ok := __xar_m.(", "else__2 := __xar_v.Item", "return else__2"),
                            RejAsym = xar_st_render_raises_all_p(Aforms, ["py", "js", "ts", "rust", "go", "erl"]),
                            RejGuard = xar_st_render_raises_all_p(Forms, ["rust", "erl"]),
                            Ok = case al_truthy('py-ok') of
                                true ->
                                    case al_truthy('js-ok') of
                                        true ->
                                            case al_truthy(PyRun) of
                                                true ->
                                                    case al_truthy(JsRun) of
                                                        true ->
                                                            case al_truthy(RsOk) of
                                                                true ->
                                                                    case al_truthy(ErOk) of
                                                                        true ->
                                                                            case al_truthy(GoOk) of
                                                                                true ->
                                                                                    case al_truthy(RejAsym) of true -> RejGuard; false -> nil end;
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
                            xar_st_report(
                                "else-or-pattern-semantics",
                                Ok,
                                case al_truthy(Ok) of
                                    true -> ("nested else binds and top-level else stays the catch-all (py/js live, rust/erl/go text); asymmetric or and unfaithful guarded rust/erl binding ors fail closed" ++ xar_live_skip_note(PyDet, JsDet));
                                    false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ " py_run=" ++ PyDet ++ " js_run=" ++ JsDet ++ xar_st_m_flags([("rs")(RsOk), ("erl")(ErOk), ("go")(GoOk), ("rej_asym")(RejAsym), ("rej_guard")(RejGuard)]))
                                end
                            )
                        end
                    )]
                )]
            )
    end.

%% R4-11: live py + node execution parity for nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63.
% !caps: (!io !fs !exec)
xar_st_r4_11_sem(Td) ->
    Src = ("(def f ()\n" ++ "  (list (eq t 1) (equal 1 1.0)\n" ++ "        (null (= 1 2)) (eq (= 1 2) nil) (eq (= 1 2) 0)\n" ++ "        (/ 5.0 2.0) (/ -5.0 2.0) (/ -7 2)\n" ++ "        (fxshl 1 64) (fxshl 1 -1) (fxshr -8 64) (fxshr 8 -1)\n" ++ "        (+ (+) 1) (* (*) 5)\n" ++ "        (not t) (not nil)\n" ++ "        (int \"12abc\") (int \"abc\") (int -3.7)\n" ++ "        (equal (list 1 2) (list 1.0 2.0)) (equal (list (= 1 2)) (list nil))\n" ++ "        (case (= 1 2) ((nil) 1) (0 3) (else 9))\n" ++ "        (case (= 1 1) (1 10) (else 20))\n" ++ "        (case 1.0 (1 10) (else 30))))\n" ++ "(def cstmt (x) (case x ((nil) 1) (0 3) (1 10) (else 9)))\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("r4-11-sem-parity", nil, al_cdr(Pres));
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render(
                Forms,
                (py("py"))(js("js"), ts("ts")),
                [xar_with_py_js_check(
                    Td,
                    "r411",
                    py,
                    js,
                    'py-ok',
                    'py-err',
                    'js-ok',
                    'js-err',
                    begin
                        Pyb = xar_which_cached("python3", Td),
                        Nodeb = xar_which_cached("node", Td),
                        PyWant = "[None, None, True, True, None, 2.5, -2.5, -4, 1, 0, -8, 0, 1, 5, None, True, 12, 0, -3, None, True, 1, 20, 30] [1, 3, 9, 9]",
                        JsWant = "null,null,true,true,null,2.5,-2.5,-4,1,0,-8,0,1,5,null,true,12,0,-3,null,true,1,20,30 1,3,9,9",
                        {values, PyRun, PyDet} = xar_exec_expect(
                            "python3",
                            Pyb,
                            [Pyb, "-"],
                            (py ++ "\nprint(f(), [cstmt(None), cstmt(0), cstmt(True), cstmt(1.0)])\n"),
                            PyWant,
                            "r4-11 python execution",
                            (Td ++ "/x")
                        ),
                        {values, JsRun, JsDet} = xar_exec_expect(
                            "node",
                            Nodeb,
                            [Nodeb, "-"],
                            (js ++ "\nconsole.log(f().map(String).join(\",\"), [cstmt(null), cstmt(0n), cstmt(true), cstmt(1.0)].map(String).join(\",\"));\n"),
                            JsWant,
                            "r4-11 node execution",
                            (Td ++ "/x")
                        ),
                        TsOk = xar_has_all(ts, "0n", "1n", "al_bool", "al_eq", "al_equal", "& 63n"),
                        Ok = case al_truthy('py-ok') of
                            true ->
                                case al_truthy('js-ok') of
                                    true ->
                                        case al_truthy(PyRun) of
                                            true ->
                                                case al_truthy(JsRun) of true -> TsOk; false -> nil end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        xar_st_report(
                            "r4-11-sem-parity",
                            Ok,
                            case al_truthy(Ok) of
                                true -> ("py/js/ts nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63 match Alien" ++ xar_live_skip_note(PyDet, JsDet));
                                false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ " py=" ++ PyDet ++ " js=" ++ JsDet ++ " ts=" ++ xar_st_m_tf(TsOk))
                            end
                        )
                    end
                )]
            )
    end.

%% Rev-FixR5R4Tools H5, M1, M3, M4, L1, L2: live Python + Node parity for numeric match patterns,
%% dict-key al_equal, shadowed-builtin expr-mode :when guards, IEEE 754 f64 div-by-zero, *rest -> None, and strict `=`.
% !caps: (!io !fs !exec)
xar_st_rev_parity(Td) ->
    Src = ("(data E (A (x any) (y any)) (B (y any) (x any)))\n" ++ "(def mnum (x) (match x (1 'one) (0 'zero) (1.0 'fone) ('1 'qone) (_ 'other)))\n" ++ "(def mcons (xs)\n" ++ "  (match xs\n" ++ "    ((cons a (cons b rest)) :when (null rest) (list 'two a b))\n" ++ "    ((cons a (cons b rest)) (list a b rest))\n" ++ "    (nil 'empty)\n" ++ "    (_ 'other)))\n" ++ "(def mcons-tail (xs) (match xs ((cons a rest) (list a (null rest) rest)) (_ 'other)))\n" ++ "(def mguard-shadow (e)\n" ++ "  (+ 10 (match e\n" ++ "          ((or (A not _) (B _ not)) :when (not 1) 5)\n" ++ "          (_ 0))))\n" ++ "(def sem-extra ()\n" ++ "  (list\n" ++ "    (mnum t) (mnum 1.0) (mnum 1) (mnum nil) (mnum 0)\n" ++ "    (equal (map 1 10) (map t 10))\n" ++ "    (equal (map 1 10) (map 1.0 10))\n" ++ "    (equal (map 1 10) (map 1 10))\n" ++ "    (mguard-shadow (A (lambda (z) 0) 99))\n" ++ "    (mguard-shadow (B 99 (lambda (z) 0)))\n" ++ "    (mguard-shadow (A (lambda (z) nil) 99))\n" ++ "    (= 1 1.0) (= t 1) (= 1 1) (= 1.5 1.5)\n" ++ "    (if (= 1 1.0) 1 0) (if (= t 1) 1 0)\n" ++ "    (/ 1.0 0.0) (/ -1.0 0.0) (/ 1.0 -0.0) (/ -1.0 -0.0) (f64= (/ 0.0 0.0) (/ 0.0 0.0))))\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("rev-h5-m1-m3-m4-l1-l2", nil, al_cdr(Pres));
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render(
                Forms,
                (py("py"))(js("js")),
                [xar_with_py_js_check(
                    Td,
                    "revp",
                    py,
                    js,
                    'py-ok',
                    'py-err',
                    'js-ok',
                    'js-err',
                    begin
                        Pyb = xar_which_cached("python3", Td),
                        Nodeb = xar_which_cached("node", Td),
                        PyWant = "[other, fone, one, other, zero, None, None, True, 15, 15, 10, None, None, True, True, 0, 0, inf, -inf, -inf, inf, None] [two, 1, 2] [1, 2, [3]] [9, True, None]",
                        JsWant = "Symbol(other),Symbol(fone),Symbol(one),Symbol(other),Symbol(zero),null,null,true,15,15,10,null,null,true,true,0,0,Infinity,-Infinity,-Infinity,Infinity,null",
                        {values, PyRun, PyDet} = xar_exec_expect(
                            "python3",
                            Pyb,
                            [Pyb, "-"],
                            (py ++ "\nprint(sem_extra(), mcons([1, 2]), mcons([1, 2, 3]), mcons_tail([9]))\n"),
                            PyWant,
                            "rev-parity python execution",
                            (Td ++ "/x")
                        ),
                        {values, JsRun, JsDet} = xar_exec_expect(
                            "node",
                            Nodeb,
                            [Nodeb, "-"],
                            (js ++ "\nconsole.log(semExtra().map(String).join(\",\"));\n"),
                            JsWant,
                            "rev-parity node execution",
                            (Td ++ "/x")
                        ),
                        PyTxt = xar_st_m_chk(py, [a__has("al_num_eq(", "rest = rest or None"), a__no("case 1:")]),
                        Ok = case al_truthy('py-ok') of
                            true ->
                                case al_truthy('js-ok') of
                                    true ->
                                        case al_truthy(PyRun) of
                                            true ->
                                                case al_truthy(JsRun) of true -> PyTxt; false -> nil end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        xar_st_report(
                            "rev-h5-m1-m3-m4-l1-l2",
                            Ok,
                            case al_truthy(Ok) of
                                true -> ("H5 numeric match, M1 dict-key al_equal, M3 shadowed expr guard, M4 IEEE f64/0, L1 *rest->None, L2 strict = ok" ++ xar_live_skip_note(PyDet, JsDet));
                                false -> (xar_st_m_okstrs([("py_ok")('py-ok', 'py-err'), ("js_ok")('js-ok', 'js-err')]) ++ " py=" ++ PyDet ++ " js=" ++ JsDet ++ " txt=" ++ xar_st_m_tf(PyTxt))
                            end
                        )
                    end
                )]
            )
    end.

%% Sol-5: compact mode must track quasiquote/unquote nesting depth and decode pipe-escaped binders like |cat|.
% !caps: !io
xar_st_sol_5_compact() ->
    Src = ("(def q () `(defun foo () (string-append \"a\" \"b\")))\n" ++ "(def q2 (x) `(defun foo () ,(string-append x \"b\") `(inner ,(string-append \"c\" \"d\") ,,(string-append x \"e\"))))\n" ++ "(def q3 () (quasiquote (defun bar () (string-append \"x\" \"y\"))))\n" ++ "(def s (|cat|) (string-append \"a\" \"b\"))\n" ++ "(def s2 () (let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n" ++ "(def s3 () (let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n" ++ "(def ok-act () (string-append \"a\" \"b\"))\n"),
    xar_with_parsed(
        "sol-5-compact-qq-bar",
        forms,
        Src,
        xar_st_m_render_src(
            Src,
            forms,
            (out_src(':cmp-src'))(out_ast(':cmp')),
            [begin
                SrcOk = xar_st_m_chk(
                    'out-src',
                    [a__has(
                        "`(defun foo () (string-append \"a\" \"b\"))",
                        ",(cat x \"b\")",
                        "`(inner ,(string-append \"c\" \"d\") ,,(cat x \"e\"))",
                        "(quasiquote (defun bar () (string-append \"x\" \"y\")))",
                        "(def s (|cat|) (string-append \"a\" \"b\"))",
                        "(let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
                        "(let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
                        "(def ok-act () (cat \"a\" \"b\"))"
                    ), a__no("`(def foo")]
                ),
                AstOk = xar_st_m_chk(
                    'out-ast',
                    [a__has(
                        "(quasiquote (defun foo nil (string-append \"a\" \"b\")))",
                        "(unquote (cat x \"b\"))",
                        "(unquote (string-append \"c\" \"d\"))",
                        "(unquote (cat x \"e\"))",
                        "(def s (cat) (string-append \"a\" \"b\"))",
                        "(let ((cat (lambda (a b) 77))) (string-append \"a\" \"b\"))",
                        "(def ok-act ()\n  (cat \"a\" \"b\"))"
                    ), a__no("(quasiquote (def foo")]
                ),
                Ok = case al_truthy(SrcOk) of true -> AstOk; false -> nil end,
                xar_st_report(
                    "sol-5-compact-qq-bar",
                    Ok,
                    case al_truthy(Ok) of
                        true -> "compact source & AST rewriters preserve quasiquote depth and decode |cat|/|\\c\\aT|/|CAT| binders";
                        false -> ("src_ok=" ++ xar_st_m_tf(SrcOk) ++ " ast_ok=" ++ xar_st_m_tf(AstOk) ++ "\nSRC:\n" ++ 'out-src' ++ "\nAST:\n" ++ 'out-ast')
                    end
                )
            end]
        )
    ).

%% Regression helper for Wave 2 adversarial findings (H1-H3, M4-M8): nested-module Erlang types,
%% colliding type params with Python `compile()`, `_`/arity-mismatch/built-in Erlang types, `!a` unique params, multiline `(fn () R)`, and Rust `Box<dyn Fn>`.
% !caps: (!io !fs !exec)
xar_st_wave2_edge_checks(Td) ->
    Src = ("(struct (ColBox a-b a_b) (x a-b) (y a_b))\n" ++ "(type (ColAlias a-b a_b) (pair a-b a_b))\n" ++ "(def (collide a-b a_b) ((x a-b) (y a_b)) -> (pair a-b a_b) (cons x y))\n" ++ "(def (take-uniq a) ((x !a)) -> !a x)\n" ++ "(def higher ((f (fn ((fn (i64) i64)) i64))) -> i64 (f (lambda (n) n)))\n" ++ "(type LongThunk (fn () (map str (map str (map str (map str (pair i64 str)))))))\n" ++ "(module Outer (module Inner (type DeepAlias i64)))\n" ++ "(type (UnderTp _) i64)\n" ++ "(type (UnderUse _) _)\n" ++ "(type (ExtraList a b) (list a b))\n" ++ "(type (ExtraPair a b c) (pair a b c))\n" ++ "(type (ExtraStruct a b) (struct a b))\n" ++ "(type (BadHead a) ((i64 a) i64))\n" ++ "(type (ImpFn a b) (fn (a . b) i64))\n" ++ "(module ValOnly (export foo) (def foo ((x i64)) -> i64 x))\n" ++ "(import ValOnly)\n" ++ "(type foo i64)\n" ++ "(type bar foo)\n" ++ "(type node i64)\n" ++ "(type (list a) a)\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> {values, nil, al_cdr(Pres)};
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render_src(
                Src,
                Forms,
                (py("py"))(js("js"), ts("ts"), rs("rust"), go_out(':go'), erl_out("erl"), cmp_ast(':cmp')),
                [begin
                    Pyp = xar_path_join(Td, "w2_edge.py"),
                    Jsp = xar_path_join(Td, "w2_edge.js"),
                    Gp = xar_path_join(Td, "w2_edge.go"),
                    Ep = xar_path_join(Td, "alien_mod.erl"),
                    write_file(Pyp, py),
                    write_file(Jsp, js),
                    write_file(Gp, 'go-out'),
                    write_file(Ep, 'erl-out'),
                    {values, JsOk, JsErr} = xar_validate_js(Jsp),
                    {values, GoOk, GoErr} = xar_validate_go(Gp),
                    {values, ErlcOk, ErlcErr} = xar_validate_erl(Ep, Td),
                    Pyb = xar_which_cached("python3", Td),
                    PycRes = case (Pyb =:= "") of
                        true ->
                            xar_skip("python3", "wave2-edge python compile", (Td ++ "/x")),
                            [0, "", "SKIPPED"];
                        false -> sys_exec([Pyb, "-c", "import sys; compile(open(sys.argv[1]).read(), sys.argv[1], 'exec')", Pyp], "")
                    end,
                    PyOk = (al_car(PycRes) =:= 0),
                    PyErr = al_nth(2, PycRes),
                    xar_safe_unlink(Pyp),
                    xar_safe_unlink(Jsp),
                    xar_safe_unlink(Gp),
                    xar_safe_unlink(Ep),
                    xar_safe_unlink(xar_path_join(Td, "alien_mod.beam")),
                    H2Ok = case al_truthy(xar_has_all(
                        py,
                        "AB = TypeVar(\"AB\")",
                        "AB2 = TypeVar(\"AB2\")",
                        "class ColBox(Generic[AB, AB2]):",
                        "type ColAlias[AB, AB2] = tuple[AB, AB2]",
                        "def collide[AB, AB2](x: AB, y: AB2) -> tuple[AB, AB2]:"
                    )) of
                        true ->
                            case al_truthy(xar_has_all(
                                ts,
                                "export type ColAlias<AB, AB2> = [AB, AB2];",
                                "export function collide<AB, AB2>(x: AB, y: AB2): [AB, AB2]"
                            )) of
                                true ->
                                    case al_truthy(xar_has_all(
                                        rs,
                                        "pub type ColAlias<AB, AB2> = (AB, AB2);",
                                        "pub fn collide<AB, AB2>(x: AB, y: AB2) -> (AB, AB2)"
                                    )) of
                                        true ->
                                            xar_has_all(
                                                'go-out',
                                                "type ColAlias[AB any, AB2 any] = struct{ Head AB; Tail AB2 }",
                                                "func collide[AB any, AB2 any](x AB, y AB2) struct{ Head AB; Tail AB2 }"
                                            );
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    M4Ok = case al_truthy(xar_str_contains_p(py, "def take_uniq[A](x: A) -> A:")) of
                        true ->
                            case al_truthy(xar_str_contains_p(js, "@template A @param {A} x @unique x: !a, -> !a @returns {A}")) of
                                true ->
                                    case al_truthy(xar_str_contains_p(ts, "export function takeUniq<A>(x: A): A")) of
                                        true ->
                                            case al_truthy(xar_str_contains_p(rs, "pub fn take_uniq<A>(x: A) -> A")) of
                                                true ->
                                                    case al_truthy(xar_str_contains_p('go-out', "func takeUniq[A any](x A) A")) of
                                                        true ->
                                                            xar_str_contains_p('erl-out', "-spec take_uniq(A) -> A.");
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
                    M6Ok = xar_st_m_chk('cmp-ast', [a__has("(fn ()"), a__no("(fn nil")]),
                    M8Ok = xar_str_contains_p(rs, "pub fn higher(f: impl Fn(Box<dyn Fn(i64) -> i64>) -> i64) -> i64"),
                    ErlOk = case al_truthy(ErlcOk) of
                        true ->
                            case (not al_truthy(xar_str_contains_p(ErlcErr, "local redefinition of built-in type"))) of
                                true ->
                                    xar_st_m_chk(
                                        'erl-out',
                                        [a__has(
                                            "inner__deepalias/0",
                                            "-type inner__deepalias() :: integer().",
                                            "-type undertp(_V) :: integer().",
                                            "-type underuse(_V) :: _V.",
                                            "-type extralist(A, _B) :: list(A).",
                                            "-type extrapair(A, B, _C) :: {A, B}.",
                                            "-type extrastruct(_A, _B) :: any().",
                                            "-type badhead(_A) :: any().",
                                            "-type impfn(_A, _B) :: fun(() -> integer()).",
                                            "-type foo() :: integer().",
                                            "-type bar() :: foo().",
                                            "%% -type node() :: integer().",
                                            "%% -type list(A) :: A."
                                        ), a__no("valonly__foo()", "node/0", "list/1")]
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Ok = case al_truthy(PyOk) of
                        true ->
                            case al_truthy(JsOk) of
                                true ->
                                    case al_truthy(GoOk) of
                                        true ->
                                            case al_truthy(ErlOk) of
                                                true ->
                                                    case al_truthy(H2Ok) of
                                                        true ->
                                                            case al_truthy(M4Ok) of
                                                                true ->
                                                                    case al_truthy(M6Ok) of true -> M8Ok; false -> nil end;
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
                    {values, Ok, case al_truthy(Ok) of
                    true -> "";
                    false -> ("edge[py=" ++ xar_okstr(PyOk, PyErr) ++ " js=" ++ xar_okstr(JsOk, JsErr) ++ " go=" ++ xar_okstr(GoOk, GoErr) ++ " erlc=" ++ xar_okstr(ErlcOk, ErlcErr) ++ xar_st_m_flags([("h2")(H2Ok), ("m4")(M4Ok), ("m6")(M6Ok), ("m8")(M8Ok), ("erl")(ErlOk)]) ++ "]")
                end}
                end]
            )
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

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_equal(A, B) -> A =:= B.

al_eq(A, B) -> A =:= B.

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

al_f64_trunc(X) when X == 0.0 -> X;
al_f64_trunc(X) when X < 0.0 -> math:ceil(X);
al_f64_trunc(X) -> math:floor(X).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

