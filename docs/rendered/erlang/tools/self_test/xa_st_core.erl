% [Alien pure view (erlang) | 171 fns, 0 structs | 38 effectful]
% effects: sys-exec=9, io=2
-module(alien_mod).
-export([xat_pass/3, xat_put_file/3, xat_contains/2, xat_startswith/2, xat_endswith/2, xat_is_ws_cc/1, xat_rstrip_nl_loop/2, xat_rstrip_nl/1, xat_trim_left/3, xat_trim_right/3, xat_trim/1, xat_last_slash_loop/2, xat_strip_trailing_slash/2, xat_dirname/1, xat_path_join/2, xat_scan_digits_end/3, xat_extract_int_after/2, xat_last_line_loop/2, xat_last_nonempty_line/1, xat_list_len_loop/2, xat_list_len/1, xat_rev_prepend/2, xat_append_list/2, xat_ms_since/1, xat_trunc/2, xat_gen_prefixed_loop/4, xat_gen_range_loop/3, xat_check_all_tokens/2, xat_map_put_list/2, xat_stat_exists/1, xat_which_loop/2, xat_which_local/1, xat_which/1, xat_td_of/1, xat_skip/3, xat_read_skips/1, xat_count_lines_loop/4, xat_lean_path/0, xat_lean_skip/2, xat_preflight_line/1, xat_preflight_loop/1, xat_preflight/0, xat_exec_check/3, xat_check_ldd_static/2, xat_min_objdump_insns/0, xat_count_insn_lines_loop/3, xat_objdump_verdict/2, xat_objdump_selfcheck/0, xat_objdump_note/0, xat_check_objdump_gas/2, xat_check_objdump_elf/2, xat_check_objdump_elf_run/3, xat_compile_elf/5, xat_dm_path_safe_loop/3, xat_dm_path_safe_p/1, xat_dm_escape_loop/5, xat_dm_escape/1, xat_dm_abs/2, xat_dm_rpc/3, xat_dm_kill_pid/3, xat_dm_start/3, xat_dm_stop/1, xat_dm_kill_leftovers/1, xat_dm_cold_compile/4, xat_dm_compile_ex/5, xat_dm_compile/5, xat_dm_compile_elf/6, xat_dm_expect_fail_tokens/7, xat_safe_unlink/1, xat_gas_available/0, xat_oracle_check/6, xat_first_err/1, xat_compiler_modules/0, xat_read_mods_loop/3, xat_stage0_vm_names/0, xat_stage0_native_only_names/0, xat_stage0_builtins_map/0, xat_specials_map/0, xat_is_defun_head/1, xat_is_trait_def_head/1, xat_is_struct_head/1, xat_is_type_head/1, xat_eff_param_valid_p/1, xat_tparams_valid_p/4, xat_syms_nonempty_p/1, xat_hdr_sym/3, xat_def_hdr_sym/1, xat_type_hdr_sym/1, xat_hdr_tparams_map_loop/2, xat_hdr_tparams_map/1, xat_is_type_spec/3, xat_struct_fields/3, xat_add_struct_field_arities/4, xat_rest_marker_p/1, xat_params_arity/2, xat_params_fixed_arity/2, xat_varfn_key/1, xat_arity_call_ok_p/3, xat_param_sym/1, xat_let_bind_sym/1, xat_type_is_unique_p/1, xat_lam_bind_sym/1, xat_lambda_body/1, xat_strip_contracts/1, xat_eff_list_p/1, xat_strip_cap/1, xat_defun_body/1, xat_super_kw_p/1, xat_trait_members/2, xat_impl_hdr/1, xat_impl_clauses_of/1, xat_add_trait_methods/3, xat_add_trait_methods_loop/3, xat_collect_arities_loop/4, xat_collect_type_names_loop/2, xat_find_dup_names_loop/3, xat_audit_params/4, xat_push_same_bound/3, xat_audit_let_binds/6, xat_audit_letstar_binds/5, xat_audit_cond_push/3, xat_audit_case_push/3, xat_audit_lam_params/5, xat_audit_mv_vars/5, xat_thread_bad_head_p/1, xat_proper_list_p/1, xat_audit_thread_steps/7, xat_push_qq_unq/3, xat_audit_walk/6, xat_static_audit_loop/5, xat_audit_trait_defaults/5, xat_audit_impl_clauses/5, xat_trait_sigs_ok_p/1, xat_trait_sigs_ok_loop/1, xat_static_audit/2, xat_tr_push_all/3, xat_tr_push_seq/3, xat_tr_push_let_rhss/2, xat_tr_push_cond/3, xat_tr_push_case/3, xat_tr_push_thread_steps/3, xat_tr_push_thread/3, xat_tr_walk/2, xat_tr_impl_clauses/2, xat_audit_tail_rec_loop/2, xat_audit_tail_rec/1, xat_check_ns_loop/2, xat_check_type_ns_loop/2, xat_skip_sp/3, xat_scan_sym_end/3, xat_scan_def_name_start/3, xat_scan_def_at/5, xat_scan_def_lines/5, xat_scan_file_defuns/3, xat_scan_siblings_loop/4, xat_scan_tool_subdirs_loop/4, xat_find_collisions_loop/3, xat_collect_strs/2, xat_find_def_forms_by_prefix/3, xat_collect_strs_forms/2, xat_decode_emb/6, xat_std_def_names/2, xat_check_std_embed_parity/1, xat_forms_has_defmacro/1, xat_check_defmacro_ns/1, xat_phase0_wave12_selfcheck/0]).

%% Discovered pure test-assertion macros (via alien-fmt --discover-macros)
%% Invoke a compiled binary's `--call` entrypoint and assert exact trimmed stdout.
% @macro
xat_call_ok(Bin, Fn, Exp, Msg) ->
    ['xat-expect-ok-exact', [list, Bin, "--call", Fn], Exp, Msg].

%% Invoke a command with two leading flags plus `--call` and assert exact trimmed stdout.
% @macro
xat_cmd_call_ok(Bin, Arg1, Arg2, Fn, Exp, Msg) ->
    ['xat-expect-ok-exact', [list, Bin, Arg1, Arg2, "--call", Fn], Exp, Msg].

%% Expand a table of subprocess assertions into one eager `xat-first-err` chain: `(:ok argv toks label)`, `(:fail ...)`,
%% `(:fail-out ...)` and `(:exact argv exp label)` rows splice into `(list ...)`, `(:lean ref row)` skips row without
%% lean (logged under the row label), and any other form passes through unchanged.
% @macro
xat_checks(Rows) ->
    Call = fun(Fn, R, Toks) -> [Fn, al_cons(list, al_nth(1, R)), Toks, al_nth(3, R)] end,
    Toks_1 = fun(R_1) -> case al_null(al_nth(2, R_1)) of
            true -> nil;
            false -> al_cons(list, al_nth(2, R_1))
        end end,
    Conv = fun(R_2) -> K = case (is_list(R_2) andalso R_2 =/= []) of
            true -> al_car(R_2);
            false -> nil
        end,
        case (K =:= ':ok') of
            true -> Call('xat-expect-ok-tokens', R_2, Toks_1(R_2));
            false -> case (K =:= ':fail') of
                true -> Call('xat-expect-fail-tokens', R_2, Toks_1(R_2));
                false -> case (K =:= ':fail-out') of
                    true -> Call('xat-expect-fail-stdout-tokens', R_2, Toks_1(R_2));
                    false -> case (K =:= ':exact') of
                        true -> Call('xat-expect-ok-exact', R_2, al_nth(2, R_2));
                        false -> R_2
                    end
                end
            end
        end end,
    Lean = fun(R_3) -> case ((is_list(R_3) andalso R_3 =/= []) andalso (al_car(R_3) =:= ':lean')) of
            true -> ['if', ['xat-lean-skip', al_nth(3, al_nth(2, R_3)), al_nth(1, R_3)], nil, Conv(al_nth(2, R_3))];
            false -> Conv(R_3)
        end end,
    Go = fun(Self, Xs, Acc) -> case (Xs =:= nil orelse Xs =:= []) of
            true -> lists:reverse(Acc);
            false -> Self(Self, al_cdr(Xs), al_cons(Lean(al_car(Xs)), Acc))
        end end,
    ['xat-first-err', al_cons(list, Go(Go, Rows, nil))].

%% Bind a `(values ok out ...)` check result and short-circuit to the `out` diagnostic unless `ok`, else evaluate body.
% @macro
xat_bind_ok(Vars, Call, Body) ->
    [bind, Vars, Call, ['if', [null, al_car(Vars)], al_car(al_cdr(Vars)), Body]].

%% Bind a `(values err ...)` result and short-circuit to `err` when it is non-nil, else evaluate body.
% @macro
xat_bind_err(Vars, Call, Body) ->
    [bind, Vars, Call, ['if', ['not', [null, al_car(Vars)]], al_car(Vars), Body]].

%% Print a phase `[PASS]` banner with the milliseconds elapsed since `t0` and return nil to end an error chain.
% !caps: !io
xat_pass(T0, Name, Msg) ->
    print(("  [PASS] " ++ Name ++ " (" ++ al_str(xat_ms_since(T0)) ++ " ms): " ++ Msg)),
    nil.

%% Write fixture text to a file under a scratch directory and return its path, so one binding names and populates it.
% !caps: !fs
xat_put_file(Dir, Name, Text) ->
    P = xat_path_join(Dir, Name),
    write_file(P, Text),
    P.

%% Test whether a substring appears anywhere inside a target string.
xat_contains(Hay, Needle) ->
    (string_find(Hay, Needle, 0) >= 0).

%% Test whether a string begins with a given prefix.
xat_startswith(S, Pfx) ->
    string_eq_at(S, 0, Pfx).

%% Test whether a string ends with a given suffix.
xat_endswith(S, Sfx) ->
    Ls = al_len(S),
    Lf = al_len(Sfx),
    case (Ls < Lf) of
        true -> nil;
        false -> string_eq_at(S, al_wrap((Ls - Lf)), Sfx)
    end.

%% Classify ASCII whitespace byte codes (space, tab, LF, CR).
xat_is_ws_cc(Cc) ->
    ((Cc =:= 32) orelse (Cc =:= 9) orelse (Cc =:= 10) orelse (Cc =:= 13)).

%% Scan backward past trailing LF/CR bytes to normalize subprocess output.
xat_rstrip_nl_loop(S, End) ->
    case (End =< 0) of
        true -> "";
        false ->
            Cc = al_at(S, al_wrap((End - 1))),
            case ((Cc =:= 10) orelse (Cc =:= 13)) of
                true -> xat_rstrip_nl_loop(S, al_wrap((End - 1)));
                false -> al_sub(S, 0, End)
            end
    end.

%% Strip trailing newline and carriage-return characters from command output.
xat_rstrip_nl(S) ->
    xat_rstrip_nl_loop(S, al_len(S)).

%% Advance past leading ASCII whitespace to find the first non-blank byte offset.
xat_trim_left(S, Idx, N) ->
    case (Idx >= N) of
        true -> N;
        false -> case al_truthy(xat_is_ws_cc(al_at(S, Idx))) of
            true -> xat_trim_left(S, al_wrap((Idx + 1)), N);
            false -> Idx
        end
    end.

%% Retreat past trailing ASCII whitespace to find the end of trimmed text.
xat_trim_right(S, End, Lo) ->
    case (End =< Lo) of
        true -> Lo;
        false -> case al_truthy(xat_is_ws_cc(al_at(S, al_wrap((End - 1))))) of
            true -> xat_trim_right(S, al_wrap((End - 1)), Lo);
            false -> End
        end
    end.

%% Remove leading and trailing ASCII whitespace for exact output comparisons.
xat_trim(S) ->
    N = al_len(S),
    Lo = xat_trim_left(S, 0, N),
    Hi = xat_trim_right(S, N, Lo),
    case (Lo >= Hi) of
        true -> "";
        false -> al_sub(S, Lo, Hi)
    end.

%% Scan backward for the final `/` separator in a filesystem path.
xat_last_slash_loop(S, Idx) ->
    case (Idx < 0) of
        true -> -1;
        false -> case (al_at(S, Idx) =:= 47) of
            true -> Idx;
            false -> xat_last_slash_loop(S, al_wrap((Idx - 1)))
        end
    end.

%% Drop redundant trailing `/` characters from a non-root directory path.
xat_strip_trailing_slash(S, End) ->
    case ((End > 1) andalso (al_at(S, al_wrap((End - 1))) =:= 47)) of
        true -> xat_strip_trailing_slash(S, al_wrap((End - 1)));
        false -> End
    end.

%% Compute a path's parent directory (returning `..` when relative without a slash).
xat_dirname(Path) ->
    End = xat_strip_trailing_slash(Path, al_len(Path)),
    Idx = xat_last_slash_loop(Path, al_wrap((End - 1))),
    case (Idx < 0) of
        true -> "..";
        false -> case (Idx =:= 0) of
            true -> "/";
            false -> al_sub(Path, 0, Idx)
        end
    end.

%% Join a directory prefix and child name with a single `/` separator.
xat_path_join(Dir, Name) ->
    N = al_len(Dir),
    case (N =:= 0) of
        true -> Name;
        false -> case (al_at(Dir, al_wrap((N - 1))) =:= 47) of
            true -> (Dir ++ Name);
            false -> (Dir ++ "/" ++ Name)
        end
    end.

%% Advance past contiguous ASCII decimal digits when parsing telemetry counters.
xat_scan_digits_end(S, Idx, N) ->
    case (Idx >= N) of
        true -> Idx;
        false ->
            Cc = al_at(S, Idx),
            case ((Cc >= 48) andalso (Cc =< 57)) of
                true -> xat_scan_digits_end(S, al_wrap((Idx + 1)), N);
                false -> Idx
            end
    end.

%% Extract the non-negative decimal integer immediately following a marker (e.g., `GC_COLLECTIONS=`), or -1.
xat_extract_int_after(S, Marker) ->
    Pos = string_find(S, Marker, 0),
    case (Pos < 0) of
        true -> -1;
        false ->
            St = al_wrap((Pos + al_len(Marker))),
            En = xat_scan_digits_end(S, St, al_len(S)),
            case (En =< St) of
                true -> -1;
                false -> al_int(al_sub(S, St, En))
            end
    end.

%% Scan backward from the end of trimmed text to locate the start of its last line.
xat_last_line_loop(S, Idx) ->
    case (Idx < 0) of
        true -> 0;
        false -> case (al_at(S, Idx) =:= 10) of
            true -> al_wrap((Idx + 1));
            false -> xat_last_line_loop(S, al_wrap((Idx - 1)))
        end
    end.

%% Extract the final non-empty trimmed line of CLI stdout for result assertions.
xat_last_nonempty_line(S) ->
    Tr = xat_trim(S),
    N = al_len(Tr),
    case (N =:= 0) of
        true -> "";
        false ->
            St = xat_last_line_loop(Tr, al_wrap((N - 1))),
            xat_trim(al_sub(Tr, St, N))
    end.

%% Tail-recursive list length counter avoiding stack overflow and improper-list crashes on large form lists.
xat_list_len_loop(Xs, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xat_list_len_loop(al_cdr(Xs), al_wrap((Acc + 1)));
        false -> Acc
    end.

%% Compute proper list length for arity and count checks.
xat_list_len(Xs) ->
    xat_list_len_loop(Xs, 0).

%% Prepend reversed elements onto a tail list in O(n) time.
xat_rev_prepend(Xs, Tail) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Tail;
        false -> xat_rev_prepend(al_cdr(Xs), al_cons(al_car(Xs), Tail))
    end.

%% Concatenate two lists tail-recursively without deep call stacks.
xat_append_list(A, B) ->
    xat_rev_prepend(lists:reverse(A), B).

%% Compute non-negative elapsed milliseconds since a `sys-time-ns` timestamp.
% !caps: !io
xat_ms_since(T0) ->
    Dt = (sys_time_ns() - T0),
    case (Dt < 0) of
        true -> 0;
        false -> al_div(Dt, 1000000)
    end.

%% Truncate long diagnostic strings so failure messages stay concise.
xat_trunc(S, Maxn) ->
    case (al_len(S) =< Maxn) of
        true -> S;
        false -> al_sub(S, 0, Maxn)
    end.

%% Generate space-separated `pfx0 pfx1 ...` parameter names for stress tests (e.g., 130-arg calls).
xat_gen_prefixed_loop(Pfx, Cur, Lim, Acc) ->
    case (Cur >= Lim) of
        true -> string_join(lists:reverse(Acc), " ");
        false -> xat_gen_prefixed_loop(Pfx, al_wrap((Cur + 1)), Lim, al_cons((Pfx ++ al_str(Cur)), Acc))
    end.

%% Generate space-separated integer literals `cur..lim` for generated call sites.
xat_gen_range_loop(Cur, Lim, Acc) ->
    case (Cur > Lim) of
        true -> string_join(lists:reverse(Acc), " ");
        false -> xat_gen_range_loop(al_wrap((Cur + 1)), Lim, al_cons(al_str(Cur), Acc))
    end.

%% Verify every required substring appears in output, returning a diagnostic for the first missing token.
xat_check_all_tokens(S, Toks) ->
    case (Toks =:= nil orelse Toks =:= []) of
        true -> nil;
        false -> case al_truthy(xat_contains(S, al_car(Toks))) of
            true -> xat_check_all_tokens(S, al_cdr(Toks));
            false -> ("missing token: " ++ al_car(Toks))
        end
    end.

%% Insert a list of string keys into a HAMT map as a membership set.
xat_map_put_list(M, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xat_map_put_list(al_put(M, al_car(Xs), true), al_cdr(Xs))
    end.

%% Check whether a filesystem path exists via `sys-stat`.
% !caps: !fs-ro
xat_stat_exists(Path) ->
    (not al_null(sys_stat(Path))).

%% Probe standard system directories for an executable regular file matching a bare tool name.
% !caps: !fs-ro
xat_which_loop(Name, Dirs) ->
    case (Dirs =:= nil orelse Dirs =:= []) of
        true -> "";
        false ->
            P = (al_car(Dirs) ++ "/" ++ Name),
            St = sys_stat(P),
            case ((not (St =:= nil orelse St =:= [])) andalso
                (not al_truthy(al_nth(3, St))) andalso
                (not ((al_nth(2, St) band 73) =:= 0))) of
                true -> P;
                false -> xat_which_loop(Name, al_cdr(Dirs))
            end
    end.

%% Safely probe `$HOME/.local/bin` for an optional tool only when owned by uid and not group/world-writable.
% !caps: !exec
xat_which_local(Name) ->
    ShCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac",
    Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Name], ""),
    case (al_car(Ex) =:= 0) of
        true -> al_car(al_cdr(Ex));
        false -> ""
    end.

%% Resolve an optional host tool's absolute path in system dirs or safe `$HOME/.local/bin`, else `""`.
% !caps: (!fs-ro !exec)
xat_which(Name) ->
    P = xat_which_loop(Name, ["/usr/bin", "/bin", "/usr/local/bin"]),
    case (P =:= "") of
        true -> xat_which_local(Name);
        false -> P
    end.

%% Recover the active `xa_self_test.*` scratch root from any temporary file path for skip logging.
xat_td_of(Path) ->
    Pos = string_find(Path, "xa_self_test.", 0),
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

%% Print a `[SKIP]` notice for a missing optional tool and record it in `skips.log` so it is never counted as PASS.
% !caps: (!io !fs)
xat_skip(Tool, Label, RefPath) ->
    Td = xat_td_of(RefPath),
    print(
        ("  [SKIP] " ++ Label ++ case (Tool =:= "=") of
            true -> "";
            false -> (": " ++ Tool ++ " not found")
        end)
    ),
    case (Td =:= "") of
        true -> nil;
        false ->
            Lp = (Td ++ "/skips.log"),
            Old = case al_truthy(xat_stat_exists(Lp)) of
                true -> read_file(Lp);
                false -> ""
            end,
            write_file(Lp, (Old ++ Tool ++ "|" ++ Label ++ "\n"))
    end,
    nil.

%% Read the accumulated `skips.log` entries from a phase's temp directory.
% !caps: !fs
xat_read_skips(Td) ->
    Lp = (Td ++ "/skips.log"),
    case al_truthy(xat_stat_exists(Lp)) of
        true -> read_file(Lp);
        false -> ""
    end.

%% Count newline-delimited entries in a string (used to tally logged skips).
xat_count_lines_loop(S, Idx, N, Acc) ->
    case (Idx >= N) of
        true -> Acc;
        false ->
            xat_count_lines_loop(
                S,
                al_wrap((Idx + 1)),
                N,
                case (al_at(S, Idx) =:= 10) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Locate an executable `lean` binary in safe user install directories or PATH for `--verify` checks.
% !caps: !exec
xat_lean_path() ->
    ShCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac",
    Ex = sys_exec(["/bin/sh", "-c", ShCmd], ""),
    xat_trim(al_car(al_cdr(Ex))).

%% Returns t (after printing/logging a [SKIP]) when lean is missing, nil when present.
% !caps: (!io !fs !exec)
xat_lean_skip(Label, RefPath) ->
    case al_truthy(xat_has_lean_p()) of
        true -> nil;
        false ->
            xat_skip("lean", Label, RefPath),
            true
    end.

%% Print the resolved path or `MISSING` status for one optional host dependency.
% !caps: (!io !fs-ro !exec)
xat_preflight_line(Name) ->
    P = xat_which(Name),
    print(
        ("  " ++ Name ++ ": " ++ case (P =:= "") of
            true -> "MISSING (dependent checks will [SKIP])";
            false -> P
        end)
    ).

%% Iterate over the optional host toolchain list and print each preflight line.
% !caps: (!io !fs-ro !exec)
xat_preflight_loop(Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            xat_preflight_line(al_car(Names)),
            xat_preflight_loop(al_cdr(Names))
    end.

%% Run the startup dependency preflight banner reporting which optional host tools are present.
% !caps: (!io !fs-ro !exec)
xat_preflight() ->
    print("--- dependency preflight (kernel-only core; these tools are optional) ---"),
    xat_preflight_loop(["as", "ld", "objdump", "ldd", "python3", "node", "gcc"]),
    begin
        Lp = xat_lean_path(),
        print(
            ("  lean: " ++ case (Lp =:= "") of
                true -> "MISSING (dependent checks will [SKIP])";
                false -> Lp
            end)
        )
    end,
    print("--- end preflight ---").

%% Execute a subprocess and return `(t stdout stderr)` on rc=0 or `(nil diagnostic stdout)` on failure.
% !caps: !exec
xat_exec_check(Argv, StdinStr, Label) ->
    Res = sys_exec(Argv, StdinStr),
    Rc = al_car(Res),
    Out = al_car(al_cdr(Res)),
    Err = al_nth(2, Res),
    case (Rc =:= 0) of
        true -> {values, true, Out, Err};
        false -> {values, nil, (Label ++ " exited rc=" ++ al_str(Rc) ++ " stdout=" ++ xat_trunc(Out, 200) ++ " stderr=" ++ xat_trunc(Err, 200)), Out}
    end.

%% Assert via `ldd` (or `[SKIP]` if absent) that an emitted ELF binary is fully static with zero libc links.
% !caps: (!io !fs !exec)
xat_check_ldd_static(Bin, Label) ->
    Ldd = xat_which("ldd"),
    case (Ldd =:= "") of
        true -> xat_skip("ldd", (Label ++ " ldd static check"), Bin);
        false ->
            Res = sys_exec([Ldd, Bin], ""),
            Comb = string:lowercase((al_car(al_cdr(Res)) ++ al_nth(2, Res))),
            case al_truthy(xat_contains(Comb, "not a dynamic executable")) of
                true -> nil;
                false -> (Label ++ " ldd not static: " ++ xat_trunc(Comb, 200))
            end
    end.

%% objdump output sanity: a present-but-silent/garbage objdump is a FAILURE, never a pass.
%% Instruction lines look like "  401000:\t48 89 e5 \tmov ..."; require >= xat-min-objdump-insns of them.
%% Minimum disassembled instruction lines required to reject silent or broken `objdump` stubs.
xat_min_objdump_insns() ->
    4.

%% Count `objdump` instruction lines (marked by `:\t`) to confirm real disassembly occurred.
xat_count_insn_lines_loop(S, Pos, Acc) ->
    I = string_find(S, ":\t", Pos),
    case (I < 0) of
        true -> Acc;
        false -> xat_count_insn_lines_loop(S, al_wrap((I + 2)), al_wrap((Acc + 1)))
    end.

%% "" when the disassembly looks sane, else the failure reason.
xat_objdump_verdict(Out, Label) ->
    case al_truthy(xat_contains(Out, "(bad)")) of
        true -> (Label ++ " objdump found (bad) opcode");
        false -> case (xat_count_insn_lines_loop(Out, 0, 0) < xat_min_objdump_insns()) of
            true -> (Label ++ " objdump produced no usable disassembly (" ++ al_str(xat_count_insn_lines_loop(Out, 0, 0)) ++ " instruction lines, expected >= " ++ al_str(xat_min_objdump_insns()) ++ "); tool present but unusable");
            false -> ""
        end
    end.

%% Phase 0 self-check of the verdict logic (stands in for a silent/garbage stub objdump).
xat_objdump_selfcheck() ->
    Good = "x:\n  401000:\t48 89 e5\tmov %rsp,%rbp\n  401003:\t90\tnop\n  401004:\t90\tnop\n  401005:\tc3\tret\n",
    case (xat_objdump_verdict("", "stub") =:= "") of
        true -> "objdump verdict accepted EMPTY output";
        false -> case (xat_objdump_verdict("Disassembly of section .text:\n", "stub") =:= "") of
            true -> "objdump verdict accepted header-only output";
            false -> case (xat_objdump_verdict((Good ++ "  401006:\t(bad)\n"), "stub") =:= "") of
                true -> "objdump verdict accepted (bad) opcode";
                false -> case (not (xat_objdump_verdict(Good, "stub") =:= "")) of
                    true -> "objdump verdict rejected plausible disassembly";
                    false -> nil
                end
            end
        end
    end.

%% Honest PASS-line text: "objdump=0 bad" only when objdump actually ran.
% !caps: (!fs-ro !exec)
xat_objdump_note() ->
    case (xat_which("objdump") =:= "") of
        true -> "objdump=SKIPPED";
        false -> "objdump=0 bad"
    end.

%% Disassemble a GAS-built binary with `objdump -d` and verify zero `(bad)` opcodes (or `[SKIP]` if missing).
% !caps: (!io !fs !exec)
xat_check_objdump_gas(Bin, Label) ->
    Od = xat_which("objdump"),
    case (Od =:= "") of
        true -> xat_skip("objdump", (Label ++ " objdump -d"), Bin);
        false ->
            {values, Ok, Out, Err} = xat_exec_check([Od, "-d", Bin], "", (Label ++ " objdump -d")),
            V = xat_objdump_verdict(Out, (Label ++ " -d")),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> Out;
                false -> case (V =:= "") of
                    true -> nil;
                    false -> V
                end
            end
    end.

%% Disassemble a direct-emitted ELF binary via `objdump` if installed, else log `[SKIP]`.
% !caps: (!io !fs !exec)
xat_check_objdump_elf(Bin, Label) ->
    Od = xat_which("objdump"),
    case (Od =:= "") of
        true -> xat_skip("objdump", (Label ++ " objdump ELF disassembly"), Bin);
        false -> xat_check_objdump_elf_run(Od, Bin, Label)
    end.

%% Read `p_filesz` from the ELF header and disassemble its `.text` slice as raw x86-64 Intel code.
% !caps: (!fs-ro !exec)
xat_check_objdump_elf_run(Od, Bin, Label) ->
    Raw = read_file(Bin),
    N = al_len(Raw),
    case (N < 176) of
        true -> (Label ++ " ELF too small: " ++ al_str(N));
        false ->
            PFilesz = bytes_u64_at(Raw, 96),
            StopArg = ("--stop-address=" ++ al_str(PFilesz)),
            {values, Ok, Out, Err} = xat_exec_check(
                [Od, "-D", "-b", "binary", "-m", "i386:x86-64", "-M", "intel", "--start-address=176", StopArg, Bin],
                "",
                (Label ++ " objdump binary")
            ),
            V = xat_objdump_verdict(Out, Label),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> Out;
                false -> case (V =:= "") of
                    true -> nil;
                    false -> V
                end
            end
    end.

%% Invoke the native Alien compiler to compile a `.aln` source file into a standalone ELF64 binary.
% !caps: !exec
xat_compile_elf(Comp, Entry, SrcPath, OutBin, Label) ->
    {values, Ok, Out, Err} = xat_exec_check([Comp, "--call", Entry, "--aln-file-arg", SrcPath, "--out-elf", OutBin], "", Label),
    case al_truthy(Ok) of
        true -> nil;
        false -> Out
    end.

%% Verify every byte of a daemon socket path is >= 0x20 so control characters cannot corrupt shell or RPC framing.
xat_dm_path_safe_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case (al_at(S, I) < 32) of
            true -> nil;
            false -> xat_dm_path_safe_loop(S, al_wrap((I + 1)), N)
        end
    end.

%% Check that a socket path is a non-empty string free of ASCII control bytes before launching a compiler daemon.
xat_dm_path_safe_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) > 0) of true -> xat_dm_path_safe_loop(S, 0, al_len(S)); false -> nil end;
        false -> nil
    end.

%% Escape `"` and `\` bytes in a string in linear slices for S-expression daemon RPC requests.
xat_dm_escape_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true ->
            Acc2 = case (I > Seg) of
                true -> al_cons(al_sub(S, Seg, I), Acc);
                false -> Acc
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            C = al_at(S, I),
            case ((C =:= 34) orelse (C =:= 92)) of
                true ->
                    Acc2_1 = case (I > Seg) of
                        true -> al_cons(al_sub(S, Seg, I), Acc);
                        false -> Acc
                    end,
                    xat_dm_escape_loop(
                        S,
                        al_wrap((I + 1)),
                        N,
                        al_wrap((I + 1)),
                        al_cons(case (C =:= 34) of
                            true -> "\\\"";
                            false -> "\\\\"
                        end, Acc2_1)
                    );
                false -> xat_dm_escape_loop(S, al_wrap((I + 1)), N, Seg, Acc)
            end
    end.

%% Escape quotes and backslashes in a path or argument for transmission over the compiler daemon line protocol.
xat_dm_escape(S) ->
    xat_dm_escape_loop(S, 0, al_len(S), 0, nil).

%% Resolve a potentially relative path against the daemon's recorded working directory `cwd`.
xat_dm_abs(P, Cwd) ->
    case ((al_len(P) > 0) andalso (al_at(P, 0) =:= 47)) of
        true -> P;
        false -> xat_path_join(Cwd, P)
    end.

%% Send one bounded RPC request over a Unix domain socket and read back a single response line within `timeout-ms`.
% !caps: !net
xat_dm_rpc(Sock, Req, TimeoutMs) ->
    Fd = unix_connect(Sock),
    case (Fd =:= nil orelse Fd =:= []) of
        true -> nil;
        false ->
            Wok = unix_write_bounded(Fd, Req, 5000),
            Line = case al_truthy(Wok) of
                true -> unix_read_line_bounded(Fd, 65535, TimeoutMs);
                false -> nil
            end,
            _Cl = unix_close(Fd),
            Line
    end.

%% Gracefully terminate a compiler daemon process (`SIGTERM`, wait up to 500ms, then `SIGKILL`) and unlink its socket and PID files.
% !caps: (!fs !exec)
xat_dm_kill_pid(Pid, Sock, Pidf) ->
    case (is_list(Pid) andalso (al_len(Pid) > 0)) of
        true ->
            sys_exec(
                [
                    "/bin/sh",
                    "-c",
                    "kill -TERM \"$1\" 2>/dev/null || true; i=0; while kill -0 \"$1\" 2>/dev/null && [ \"$i\" -lt 25 ]; do sleep 0.02; i=$((i+1)); done; kill -0 \"$1\" 2>/dev/null && kill -KILL \"$1\" 2>/dev/null || true",
                    "_",
                    Pid
                ],
                ""
            );
        false -> nil
    end,
    case (is_list(Sock) andalso (al_len(Sock) > 0) andalso al_truthy(xat_stat_exists(Sock))) of
        true -> sys_unlink(Sock);
        false -> nil
    end,
    case (is_list(Pidf) andalso (al_len(Pidf) > 0) andalso al_truthy(xat_stat_exists(Pidf))) of
        true -> sys_unlink(Pidf);
        false -> nil
    end,
    nil.

%% Spawn a persistent `xa-unix-daemon-serve-air` compiler daemon in `td`, wait for its Unix socket, verify `(ping)` -> `PONG`, and return its handle vector.
% !caps: (!fs !net !exec)
xat_dm_start(Comp, Td, Tag) ->
    Sock = xat_path_join(Td, ("dm_" ++ Tag ++ ".sock")),
    Pidf = xat_path_join(Td, ("dm_" ++ Tag ++ ".pid")),
    case ((al_len(Sock) > 100) orelse (not al_truthy(xat_dm_path_safe_p(Sock)))) of
        true -> nil;
        false ->
            ShCmd = "set -eu; c=$(readlink -f -- \"$1\" 2>/dev/null || printf '%s' \"$1\"); fp=$(stat -Lc '%d:%i:%s:%Y' -- \"$c\" 2>/dev/null); cwd=$(pwd -P); \"$c\" --call xa-unix-daemon-serve-air --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; printf '%s\\n' \"$pid\" > \"$3\"; i=0; while [ ! -S \"$2\" ] && [ \"$i\" -lt 200 ]; do kill -0 \"$pid\" 2>/dev/null || { rm -f -- \"$3\"; exit 1; }; sleep 0.01; i=$((i+1)); done; if [ ! -S \"$2\" ]; then kill -TERM \"$pid\" 2>/dev/null || true; sleep 0.05; kill -KILL \"$pid\" 2>/dev/null || true; rm -f -- \"$2\" \"$3\"; exit 1; fi; printf '%s\\n%s\\n%s\\n' \"$pid\" \"$fp\" \"$cwd\"",
            Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Comp, Sock, Pidf], ""),
            case (not (al_car(Ex) =:= 0)) of
                true -> nil;
                false ->
                    Lines = xat_split_lines_loop(al_car(al_cdr(Ex)), 0, al_len(al_car(al_cdr(Ex))), nil),
                    Pid = case (is_list(Lines) andalso Lines =/= []) of
                        true -> xat_trim(al_nth(0, Lines));
                        false -> ""
                    end,
                    Fp = case ((is_list(Lines) andalso Lines =/= []) andalso al_pairp(al_cdr(Lines))) of
                        true -> xat_trim(al_nth(1, Lines));
                        false -> ""
                    end,
                    Cwd = case ((is_list(Lines) andalso Lines =/= []) andalso
                        al_pairp(al_cdr(Lines)) andalso
                        al_pairp(al_cdr(al_cdr(Lines)))) of
                        true -> xat_trim(al_nth(2, Lines));
                        false -> ""
                    end,
                    case ((Pid =:= "") orelse (Fp =:= "") orelse (Cwd =:= "")) of
                        true ->
                            xat_dm_kill_pid(Pid, Sock, Pidf),
                            nil;
                        false ->
                            Pong = xat_dm_rpc(Sock, "(ping)\n", 5000),
                            case (is_list(Pong) andalso (xat_trim(Pong) =:= "PONG")) of
                                true -> al_vec([Sock, Pid, Fp, Cwd, Pidf]);
                                false ->
                                    xat_dm_kill_pid(Pid, Sock, Pidf),
                                    nil
                            end
                    end
            end
    end.

%% Shut down a compiler daemon cleanly via `(quit)` and remove its socket/PID files, falling back to `xat-dm-kill-pid` on failure.
% !caps: (!fs !net !exec)
xat_dm_stop(Dm) ->
    case (Dm =:= nil orelse Dm =:= []) of
        true -> nil;
        false ->
            Sock = al_at(Dm, 0),
            Pid = al_at(Dm, 1),
            Pidf = al_at(Dm, 4),
            Bye = xat_dm_rpc(Sock, "(quit)\n", 2000),
            case (is_list(Bye) andalso (xat_trim(Bye) =:= "BYE")) of
                true ->
                    case al_truthy(xat_stat_exists(Sock)) of
                        true -> sys_unlink(Sock);
                        false -> nil
                    end,
                    case al_truthy(xat_stat_exists(Pidf)) of
                        true -> sys_unlink(Pidf);
                        false -> nil
                    end,
                    nil;
                false -> xat_dm_kill_pid(Pid, Sock, Pidf)
            end
    end.

%% Sweep and kill any orphaned compiler daemon PIDs recorded in `dm_*.pid` files under `td` during suite teardown.
% !caps: !exec
xat_dm_kill_leftovers(Td) ->
    sys_exec(
        [
            "/bin/sh",
            "-c",
            "pids=''; for f in \"$1\"/dm_*.pid \"$1\"/c_*/dm_*.pid; do [ -f \"$f\" ] || continue; p=$(cat -- \"$f\" 2>/dev/null || true); case \"$p\" in ''|*[!0-9]*) ;; *) kill -TERM \"$p\" 2>/dev/null || true; pids=\"$pids $p\" ;; esac; rm -f -- \"$f\"; done; if [ -n \"$pids\" ]; then i=0; while [ \"$i\" -lt 25 ]; do alive=0; for p in $pids; do kill -0 \"$p\" 2>/dev/null && alive=1; done; [ \"$alive\" = 0 ] && break; sleep 0.02; i=$((i+1)); done; for p in $pids; do kill -0 \"$p\" 2>/dev/null && kill -KILL \"$p\" 2>/dev/null || true; done; fi",
            "_",
            Td
        ],
        ""
    ),
    nil.

%% Invoke a standalone cold compiler subprocess (`-O1` packed or `-O2`) to compile `lp` to ELF `bp`, returning `(values ok combined-output)`.
% !caps: !exec
xat_dm_cold_compile(Comp, Lp, Bp, O2) ->
    Entry = case al_truthy(O2) of
        true -> "xa-compile-air-m4b-elf-o2";
        false -> "xa-compile-air-m4b-elf-packed"
    end,
    R = sys_exec([Comp, "--call", Entry, "--aln-file-arg", Lp, "--out-elf", Bp], ""),
    {values, (al_car(R) =:= 0), (al_car(al_cdr(R)) ++ al_nth(2, R))}.

%% Compile via warm daemon if live; returns (values ok msg dm-still-healthy).
%% On transport failure / 60s timeout, immediately stops the wedged daemon and returns dm-healthy=nil
%% so callers drop it and avoid cascading 60s stalls.
% !caps: (!fs !net !exec)
xat_dm_compile_ex(Dm, Comp, Lp, Bp, O2) ->
    case (Dm =:= nil orelse Dm =:= []) of
        true ->
            {values, Ok, Msg} = xat_dm_cold_compile(Comp, Lp, Bp, O2),
            {values, Ok, Msg, nil};
        false ->
            Sock = al_at(Dm, 0),
            Fp = al_at(Dm, 2),
            Cwd = al_at(Dm, 3),
            Alp = xat_dm_abs(Lp, Cwd),
            Abp = xat_dm_abs(Bp, Cwd),
            case (not (al_truthy(xat_dm_path_safe_p(Alp)) andalso
                al_truthy(xat_dm_path_safe_p(Abp)) andalso
                al_truthy(xat_dm_path_safe_p(Cwd)))) of
                true ->
                    {values, Ok_1, Msg_1} = xat_dm_cold_compile(Comp, Lp, Bp, O2),
                    {values, Ok_1, Msg_1, true};
                false ->
                    Req = ("(compile-v2 \"" ++ xat_dm_escape(Alp) ++ "\" \"" ++ xat_dm_escape(Abp) ++ "\" nil t t " ++ case al_truthy(O2) of
    true -> "t";
    false -> "nil"
end ++ " nil nil nil nil \"" ++ Fp ++ "\" \"" ++ xat_dm_escape(Cwd) ++ "\")\n"),
                    Reply = xat_dm_rpc(Sock, Req, 60000),
                    case (is_list(Reply) andalso al_truthy(xat_startswith(Reply, "OK "))) of
                        true -> {values, true, al_sub(Reply, 3, al_len(Reply)), true};
                        false -> case (is_list(Reply) andalso al_truthy(xat_startswith(Reply, "ERR "))) of
                            true -> {values, nil, al_sub(Reply, 4, al_len(Reply)), true};
                            false -> xat_dm_stop(Dm),
                            {values, Ok_2, Msg_2} = xat_dm_cold_compile(Comp, Lp, Bp, O2),
                            {values, Ok_2, Msg_2, nil}
                        end
                    end
            end
    end.

%% Compile `lp` to ELF `bp` through the daemon when available (falling back to cold compile) and return `(values ok message)`.
% !caps: (!fs !net !exec)
xat_dm_compile(Dm, Comp, Lp, Bp, O2) ->
    {values, Ok, Msg, _H} = xat_dm_compile_ex(Dm, Comp, Lp, Bp, O2),
    {values, Ok, Msg}.

%% Compile `lp` to ELF `bp` and return `nil` on success or a labeled truncated error string on failure.
% !caps: (!fs !net !exec)
xat_dm_compile_elf(Dm, Comp, Lp, Bp, O2, Label) ->
    {values, Ok, Out} = xat_dm_compile(Dm, Comp, Lp, Bp, O2),
    case al_truthy(Ok) of
        true -> nil;
        false -> (Label ++ " failed: " ++ xat_trunc(Out, 240))
    end.

%% Assert that compiling `lp` fails with all expected error substrings, re-verifying against a cold compile if daemon error formatting stripped a prefix.
% !caps: (!fs !net !exec)
xat_dm_expect_fail_tokens(Dm, Comp, Lp, Bp, O2, Toks, Label) ->
    {values, Ok, Comb, _H} = xat_dm_compile_ex(Dm, Comp, Lp, Bp, O2),
    case al_truthy(Ok) of
        true -> (Label ++ " expected non-zero rc, got 0 (out=" ++ xat_trunc(Comb, 180) ++ ")");
        false ->
            Miss = xat_check_all_tokens(Comb, Toks),
            case (Miss =:= nil orelse Miss =:= []) of
                true -> nil;
                false -> case (Dm =:= nil orelse Dm =:= []) of
                    true -> (Label ++ " " ++ Miss ++ " in: " ++ xat_trunc(Comb, 200));
                    false -> {values, Ok2, Comb2} = xat_dm_cold_compile(Comp, Lp, Bp, O2),
                    case al_truthy(Ok2) of
                        true -> (Label ++ " expected non-zero rc, got 0 (out=" ++ xat_trunc(Comb2, 180) ++ ")");
                        false ->
                            Miss2 = xat_check_all_tokens(Comb2, Toks),
                            case (Miss2 =:= nil orelse Miss2 =:= []) of
                                true -> nil;
                                false -> (Label ++ " " ++ Miss2 ++ " in: " ++ xat_trunc(Comb2, 200))
                            end
                    end
                end
            end
    end.

%% Unlink a non-empty file path only if it currently exists on disk.
% !caps: !fs
xat_safe_unlink(Path) ->
    case (is_list(Path) andalso (al_len(Path) > 0) andalso al_truthy(xat_stat_exists(Path))) of
        true -> sys_unlink(Path);
        false -> nil
    end.

%% Check whether both optional GNU `as` and `ld` tools are installed for GAS-backend parity checks.
% !caps: (!fs-ro !exec)
xat_gas_available() ->
    ((not (xat_which("as") =:= "")) andalso (not (xat_which("ld") =:= ""))).

%% Cross-check compiled output against the reference `alien-eval` interpreter when present.
% !caps: (!fs-ro !exec)
xat_oracle_check(EvalBin, SrcPath, Fn, ArgsStr, Got, Label) ->
    case ((EvalBin =:= "") orelse al_null(xat_stat_exists(EvalBin))) of
        true -> nil;
        false ->
            Argv = case (ArgsStr =:= "") of
                true -> [EvalBin, "--eval-file", SrcPath, "--call", Fn];
                false -> [EvalBin, "--eval-file", SrcPath, "--call", Fn, "--args", ArgsStr]
            end,
            Res = sys_exec(Argv, ""),
            Rc = al_car(Res),
            Out = xat_rstrip_nl(al_car(al_cdr(Res))),
            Err = al_nth(2, Res),
            case (not (Rc =:= 0)) of
                true -> (Label ++ " eval-oracle rc=" ++ al_str(Rc) ++ " err=" ++ xat_trunc(Err, 200));
                false -> case (Out =:= Got) of
                    true -> nil;
                    false -> (Label ++ " eval-oracle mismatch got=" ++ xat_trunc(Got, 160) ++ " oracle=" ++ xat_trunc(Out, 160))
                end
            end
    end.

%% Return the first non-nil error string from a list of check outcomes, or nil if all passed.
xat_first_err(Errs) ->
    case (Errs =:= nil orelse Errs =:= []) of
        true -> nil;
        false -> case al_null(al_car(Errs)) of
            true -> xat_first_err(al_cdr(Errs));
            false -> al_car(Errs)
        end
    end.

%% Return the canonical compiler module concatenation order for assembling `src/xa_compiler_all.aln`.
xat_compiler_modules() ->
    [
        "xa_ir_asm",
        "xa_ir_asm_enc",
        "xa_obj_elf",
        "xa_obj_macho",
        "xa_obj_coff",
        "xa_obj_wasm",
        "xa_stdlib",
        "xa_stdlib_embed",
        "xa_air",
        "xa_air_fmt",
        "xa_air_verify",
        "xa_air_verify_term",
        "xa_air_selftest",
        "xa_air_lower",
        "xa_air_lower_plan",
        "xa_air_lower_expr",
        "xa_air_lower_mod",
        "xa_air_lower_dual",
        "xa_air_lower_h2l",
        "xa_air_lower_h2l_ops",
        "xa_air_lower_h2l_flow",
        "xa_air_lower_tvec",
        "xa_ffi_abi",
        "xa_air_rt",
        "xa_air_rt_expand",
        "xa_air_rt_core",
        "xa_air_rt_core_str",
        "xa_air_rt_link",
        "xa_air_rt_link_b",
        "xa_air_rt_pal",
        "xa_air_rt_pal_ffi",
        "xa_air_rt_pal_lib",
        "xa_air_rt_pal_win",
        "xa_air_rt_w1_num",
        "xa_air_rt_w1_num_big",
        "xa_air_rt_w1_data",
        "xa_air_rt_w1_data_hamt_a",
        "xa_air_rt_w1_data_hamt_b",
        "xa_air_rt_w1_data_str",
        "xa_air_rt_w1_data_pvec",
        "xa_air_rt_w1_data_bytes",
        "xa_air_rt_w1_data_poly",
        "xa_air_rt_w1_data_aead",
        "xa_air_rt_w1_data_blake2b",
        "xa_air_rt_w1_data_sha1",
        "xa_air_rt_w1_data_hmac",
        "xa_air_rt_w1_data_modexp",
        "xa_air_rt_w1_data_siv",
        "xa_air_rt_w1_sys",
        "xa_air_rt_w1_sys_gc",
        "xa_air_rt_w1_sys_gc_b",
        "xa_air_rt_w1_sys_io",
        "xa_air_rt_w1_fd",
        "xa_air_rt_w1_r5",
        "xa_air_rt_w1_uring",
        "xa_air_rt_w2_sb",
        "xa_air_rt_w2_sb_iso",
        "xa_air_rt_w2_par",
        "xa_air_rt_w2_par_lock",
        "xa_air_rt_w2_par_pool",
        "xa_air_rt_w2_par_tcp",
        "xa_air_rt_x64_tmpl",
        "xa_air_rt_x64_tmpl_core",
        "xa_air_rt_x64_tmpl_num",
        "xa_air_rt_x64_tmpl_data",
        "xa_air_rt_x64_tmpl_sys",
        "xa_air_rt_x64_tmpl_sb",
        "xa_air_rt_x64_tmpl_par",
        "xa_air_rt_x64_tmpl_pal",
        "xa_air_opt",
        "xa_air_opt_b",
        "xa_air_opt_airh",
        "xa_air_opt_sroa",
        "xa_air_opt_ipa",
        "xa_air_opt_ipa_ret",
        "xa_air_opt_airl_a",
        "xa_air_opt_airl_a2",
        "xa_air_opt_licm",
        "xa_air_opt_loop",
        "xa_air_opt_loop_vec",
        "xa_air_opt_loop_vec_u8",
        "xa_air_opt_loop_slp",
        "xa_air_opt_loop_bw",
        "xa_air_opt_kb",
        "xa_air_opt_airl_c",
        "xa_air_opt_airl_b",
        "xa_air_opt_pwf",
        "xa_air_opt_selftest",
        "xa_air_ra",
        "xa_air_ra_live",
        "xa_air_ra_alloc",
        "xa_air_ra_emit",
        "xa_be_x64",
        "xa_be_x64_isel_a",
        "xa_be_x64_isel_a2",
        "xa_be_x64_isel_b",
        "xa_be_x64_isel_c",
        "xa_be_x64_term",
        "xa_be_x64_peep",
        "xa_be_x64_peep_b",
        "xa_be_x64_opts_a",
        "xa_be_x64_opts_a2",
        "xa_be_x64_opts_b",
        "xa_be_x64_api",
        "xa_be_x64_api_b",
        "xa_be_x64_selftest_a",
        "xa_be_x64_selftest_b",
        "xa_be_x64_leaf",
        "xa_be_leaf_iv",
        "xa_be_leaf_rw",
        "xa_be_leaf_rw2",
        "xa_be_leaf_rw3",
        "xa_be_leaf_unify",
        "xa_be_leaf_splice",
        "xa_be_leaf_fixtures",
        "xa_be_leaf_tests",
        "xa_be_leaf_frame",
        "xa_be_leaf_mir",
        "xa_be_leaf_a64",
        "xa_be_leaf_unwind",
        "xa_be_leaf_meta",
        "xa_be_leaf_tests_b",
        "xa_be_leaf_tests_c",
        "xa_be_x64_media_leaf",
        "xa_be_x64_r5_leaf",
        "xa_be_a64",
        "xa_be_a64_asm_a",
        "xa_be_a64_asm_b",
        "xa_be_a64_elf",
        "xa_be_a64_abi",
        "xa_be_a64_isel_a",
        "xa_be_a64_isel_b",
        "xa_be_a64_term",
        "xa_be_a64_api_a",
        "xa_be_a64_api_b",
        "xa_be_a64_peep",
        "xa_be_a64_prog_a",
        "xa_be_a64_prog_b",
        "xa_be_a64_media_leaf",
        "xa_be_a64_r5_leaf",
        "xa_be_a64_selftest_a",
        "xa_be_a64_selftest_b",
        "xa_be_wasm",
        "xa_be_wasm_isel",
        "xa_be_wasm_isel_b",
        "xa_be_wasm_vec",
        "xa_be_wasm_vec_b",
        "xa_be_wasm_diet",
        "xa_be_wasm_cfg",
        "xa_be_wasm_media_leaf",
        "xa_be_wasm_r5_leaf",
        "xa_comp_mac",
        "xa_comp_mac_struct",
        "xa_comp_newtype",
        "xa_comp_mac_match",
        "xa_comp_mpat",
        "xa_comp_mac_expand",
        "xa_comp_mac_expand_b",
        "xa_comp_mac_hygiene",
        "xa_comp_mac_module",
        "xa_comp_traits",
        "xa_comp_traits_mono",
        "xa_comp_traits_prepass",
        "xa_comp_traits_mp",
        "xa_comp_traits_at",
        "xa_comp_traits_xu",
        "xa_comp_tref",
        "xa_comp_trdyn",
        "xa_comp_types",
        "xa_comp_types_unify",
        "xa_comp_types_join",
        "xa_comp_types_bipoly",
        "xa_comp_types_apply",
        "xa_comp_types_chk",
        "xa_comp_types_strict",
        "xa_comp_nt_erase",
        "xa_comp_o2",
        "xa_comp_o2_rewrite",
        "xa_comp_o2_fbip",
        "xa_air_opt_r2",
        "xa_air_opt_r3",
        "xa_air_opt_r4",
        "xa_air_opt_lsr",
        "xa_air_opt_r5",
        "xa_air_opt_r6",
        "xa_air_opt_r7",
        "xa_air_opt_r8",
        "xa_comp_o2_noalloc",
        "xa_comp_caps",
        "xa_comp_caps_check",
        "xa_comp_borrow",
        "xa_comp_effclaim",
        "xa_comp_sym",
        "xa_comp_vecn",
        "xa_comp_vecn_lin",
        "xa_comp_vecn_unify",
        "xa_comp_refine",
        "xa_comp_refine_ctr",
        "xa_comp_rec",
        "xa_comp_rec_ty",
        "xa_comp_mty",
        "xa_comp_mod",
        "xa_comp_mod_b",
        "xa_comp_mod_xao",
        "xa_comp_mod_iface",
        "xa_comp_mod_macro",
        "xa_comp_mod_mprelude",
        "xa_comp_mod_mir",
        "xa_comp_mod_tramp",
        "xa_comp_mod_m4b",
        "xa_comp_mod_m4b_b",
        "xa_comp_mod_obj",
        "xa_comp_mod_freestanding",
        "xa_comp_modscope",
        "xa_comp_word",
        "xa_comp_aead_x64",
        "xa_comp_aead_simd_x64",
        "xa_comp_aead_a64",
        "xa_dwarf_cfi",
        "xa_dwarf",
        "xa_dwarf_obj",
        "xa_dwarf_stmt",
        "xa_dwarf_a64",
        "xa_dwarf_loc",
        "xa_acr_driver",
        "xa_acr_x64_switch",
        "xa_acr_a64_switch",
        "xa_acr_links",
        "xa_acr_runtime",
        "xa_acr_runtime_core",
        "xa_acr_runtime_sched",
        "xa_acr_dirty_io",
        "xa_acr_dirty_io_pool",
        "xa_acr_reactor",
        "xa_acr_reactor_uring",
        "xa_acr_reactor_core",
        "xa_acr_reactor_net",
        "xa_acr_reactor_node",
        "xa_acr_reactor_tcp",
        "xa_acr_uring_pbuf",
        "xa_acr_par",
        "xa_acr_pass",
        "xa_acr_compile",
        "xa_acr_compile_a64"
    ].

%% Concatenate all compiler module `.aln` sources in order to verify parity with `xa_compiler_all.aln`.
% !caps: !fs-ro
xat_read_mods_loop(Dir, Mods, Acc) ->
    case (Mods =:= nil orelse Mods =:= []) of
        true ->
            Joined = string_join(lists:reverse(Acc), "\n"),
            N = al_len(Joined),
            case ((N > 0) andalso (al_at(Joined, al_wrap((N - 1))) =:= 10)) of
                true -> Joined;
                false -> (Joined ++ "\n")
            end;
        false ->
            P = xat_path_join(Dir, (al_car(Mods) ++ ".aln")),
            xat_read_mods_loop(Dir, al_cdr(Mods), al_cons(read_file(P), Acc))
    end.

%% Names the compiler source may call that tools/bootstrap/stage0_vm.c MUST provide: the cold Stage-0 VM evaluates
%% the compiler source, so a name missing from the VM only fails ~minutes into `make bootstrap`.
%% build/alien-runner (stage0-map-vs-vm) checks every name in this list is a key of the VM primitives table.
xat_stage0_vm_names() ->
    [
        "cons",
        "car",
        "cdr",
        "cadr",
        "cddr",
        "caar",
        "cdar",
        "list",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "functionp",
        "eq",
        "equal",
        "append",
        "reverse",
        "length",
        "nth",
        "elt",
        "assoc",
        "member",
        "+",
        "-",
        "*",
        "/",
        "mod",
        "<",
        ">",
        "<=",
        ">=",
        "=",
        "string-length",
        "string-ref",
        "substring",
        "string-append",
        "string-downcase",
        "char-code",
        "string-to-symbol",
        "symbol-to-string",
        "string-to-number",
        "number-to-string",
        "funcall",
        "apply",
        "read-file",
        "write-file",
        "read-line",
        "cli-args",
        "format-sexp",
        "format-program",
        "print",
        "print-err",
        "error",
        "vec",
        "vec-ref",
        "vec-set",
        "vec-len",
        "vecp",
        "make-map",
        "map-get",
        "map-put",
        "map-has",
        "map-del",
        "map-len",
        "map-keys",
        "map-merge",
        "map-fold",
        "mapp",
        "fx+",
        "fx-",
        "fx*",
        "fx/",
        "fxmod",
        "fx<",
        "fx>",
        "fx<=",
        "fx>=",
        "fx=",
        "fxand",
        "fxor",
        "fxxor",
        "fxshl",
        "fxshr",
        "char-code-at",
        "string-eq-at",
        "string-find",
        "string-join",
        "bytes-byte",
        "bytes-u32",
        "bytes-u64",
        "bytes-concat",
        "len",
        "at",
        "put",
        "str",
        "sym",
        "int",
        "cat",
        "sub",
        "byte",
        "get",
        "has",
        "del",
        "map",
        "i64-vec-make",
        "i64-vec-from-list",
        "i64-vec-len",
        "i64-vec-ref",
        "i64-vec-set",
        "i64-vec-sum",
        "i64-vecp",
        "f64-vec-len",
        "f64-vec-ref",
        "f64-vec-add",
        "f64-vec-mul",
        "f64-vec-scale",
        "f64-vec-sum",
        "f64-vec-axpy",
        "f64-vec-set",
        "f64",
        "f64->int",
        "f64->str",
        "f64p",
        "f64+",
        "f64-",
        "f64*",
        "f64/",
        "f64sqrt",
        "f64<",
        "f64>",
        "f64=",
        "mmap-file",
        "xa-try",
        "xa-jit-sandbox",
        "xa-jit-sandbox-stats",
        "bytes-byte",
        "bytes-u32",
        "bytes-u64",
        "bytes-concat",
        "pmap",
        "pmap-vec",
        "pfold",
        "force",
        "futurep"
    ].

%% Natively provided, never evaluated by the Stage-0 VM (daemon / JIT / sockets / fs / binary XAO7); must NOT be in the VM list.
xat_stage0_native_only_names() ->
    [
        "xa-jit-sandbox-isolated",
        "xa-write-elf-raw",
        "unix-listen",
        "unix-accept",
        "unix-connect",
        "unix-read-line",
        "unix-read-line-bounded",
        "unix-write",
        "unix-write-bounded",
        "unix-close",
        "sys-argv",
        "sys-stat",
        "sys-lstat",
        "sys-readlink",
        "sys-getcwd",
        "sys-rename",
        "sys-unlink",
        "sys-exec",
        "sys-random-bytes",
        "proc-spawn",
        "proc-write",
        "proc-read-line",
        "proc-wait",
        "append-file",
        "write-stdout"
    ].

%% Build the combined lookup set of Stage-0 VM primitives and native-only compiler builtins.
xat_stage0_builtins_map() ->
    xat_map_put_list(xat_map_put_list(#{}, xat_stage0_vm_names()), xat_stage0_native_only_names()).

%% Build the lookup set of special forms recognized by the Phase 0 static auditor.
xat_specials_map() ->
    xat_map_put_list(
        #{},
        [
            "quote",
            "quasiquote",
            "unquote",
            "unquote-splicing",
            "if",
            "let",
            "let*",
            "and",
            "or",
            "cond",
            "case",
            "lambda",
            "progn",
            "catch-return",
            "return-val",
            "values",
            "mv-let",
            "bind",
            "par-let",
            "future",
            "->>"
        ]
    ).

%% Match top-level function definition heads (`defun`, `defun-local`, `def`, `def-`).
xat_is_defun_head(Hd) ->
    ((Hd =:= defun) orelse (Hd =:= 'defun-local') orelse (Hd =:= def) orelse (Hd =:= 'def-')).

%% Match the two definition heads a `(trait ...)` body may use for a default method. The private `def-` and
%% `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in `src/xa_comp_traits.aln` is the
%% compiler's own answer), so a trait entry written with one is never audited here as a default method.
xat_is_trait_def_head(Hd) ->
    ((Hd =:= defun) orelse (Hd =:= def)).

%% Match `struct` / `defstruct` definition heads during arity collection.
xat_is_struct_head(Hd) ->
    ((Hd =:= defstruct) orelse (Hd =:= struct)).

%% Match top-level `type` alias declaration heads.
xat_is_type_head(Hd) ->
    (Hd =:= type).

%% Validate that a `!`-prefixed effect parameter has a non-empty suffix not colliding with builtin caps or unique bases.
xat_eff_param_valid_p(Nm) ->
    case ((al_len(Nm) =< 1) orelse (not (al_at(Nm, 0) =:= 33))) of
        true -> nil;
        false ->
            Suf = al_sub(Nm, 1, al_len(Nm)),
            (not ((Suf =:= "io") orelse
    (Suf =:= "fs") orelse
    (Suf =:= "fs-ro") orelse
    (Suf =:= "fs-rw") orelse
    (Suf =:= "net") orelse
    (Suf =:= "exec") orelse
    (Suf =:= "actors") orelse
    (Suf =:= "jit") orelse
    (Suf =:= "try") orelse
    (Suf =:= "dyn") orelse
    (Suf =:= "pure") orelse
    (Suf =:= "vec") orelse
    (Suf =:= "map") orelse
    (Suf =:= "i64-vec") orelse
    (Suf =:= "f64-vec") orelse
    (Suf =:= "f32-vec") orelse
    (Suf =:= "i32-vec") orelse
    (Suf =:= "u8-vec")))
    end.

%% Validate that a generic header tail is a proper list of distinct non-reserved type (and optionally effect) parameters.
%% Validate a generic header's type-parameter list: plain names, `!eff` variables when enabled, and Wave-T9C
%% `(a Trait ...)` trait-constraint entries when `allow-con` is set (never on struct/data/type headers).
xat_tparams_valid_p(Tps, Seen, AllowEff, AllowCon) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> true;
        false -> case ((is_list(Tps) andalso Tps =/= []) andalso al_pairp(al_car(Tps)) andalso al_truthy(AllowCon)) of
            true -> Ent = al_car(Tps),
            case (al_null(xat_proper_list_p(Ent)) orelse
                al_null(al_pairp(al_cdr(Ent))) orelse
                al_null(xat_syms_nonempty_p(Ent))) of
                true -> nil;
                false ->
                    Nm = string:lowercase(al_str(al_car(Ent))),
                    case ((Nm =:= "t") orelse maps:is_key(Nm, Seen) orelse (al_at(Nm, 0) =:= 33)) of
                        true -> nil;
                        false -> xat_tparams_valid_p(al_cdr(Tps), al_put(Seen, Nm, true), AllowEff, AllowCon)
                    end
            end;
            false -> case ((is_list(Tps) andalso Tps =/= []) andalso
                (not al_null(al_car(Tps))) andalso
                is_atom(al_car(Tps))) of
                true -> Nm_1 = string:lowercase(al_str(al_car(Tps))),
                case ((Nm_1 =:= "t") orelse maps:is_key(Nm_1, Seen)) of
                    true -> nil;
                    false -> case ((al_len(Nm_1) > 0) andalso (al_at(Nm_1, 0) =:= 33)) of
                        true -> case (al_truthy(AllowEff) andalso al_truthy(xat_eff_param_valid_p(Nm_1))) of
                            true -> xat_tparams_valid_p(al_cdr(Tps), al_put(Seen, Nm_1, true), AllowEff, AllowCon);
                            false -> nil
                        end;
                        false -> xat_tparams_valid_p(al_cdr(Tps), al_put(Seen, Nm_1, true), AllowEff, AllowCon)
                    end
                end;
                false -> nil
            end
        end
    end.

%% Check that every element of a list is a non-nil symbol (a trait-constraint entry carries only names).
xat_syms_nonempty_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso (not al_null(al_car(Xs))) andalso is_atom(al_car(Xs))) of
            true -> xat_syms_nonempty_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Extract the defined symbol from a plain `name` or generic `(name tp1 ...)` header, allowing `!eff` vars and
%% trait constraints when enabled.
xat_hdr_sym(Hdr, AllowEff, AllowCon) ->
    case ((not (Hdr =:= nil orelse Hdr =:= [])) andalso
        is_atom(Hdr) andalso
        (not (string:lowercase(al_str(Hdr)) =:= "t"))) of
        true -> Hdr;
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            (not al_null(al_car(Hdr))) andalso
            is_atom(al_car(Hdr)) andalso
            (not (string:lowercase(al_str(al_car(Hdr))) =:= "t")) andalso
            al_pairp(al_cdr(Hdr)) andalso
            al_truthy(xat_tparams_valid_p(al_cdr(Hdr), #{}, AllowEff, AllowCon))) of
            true -> al_car(Hdr);
            false -> nil
        end
    end.

%% Extract the defined symbol from a `def`/`defun` header, allowing valid `!`-prefixed effect parameters and
%% Wave-T9C `(a Trait ...)` constrained type parameters.
xat_def_hdr_sym(Hdr) ->
    xat_hdr_sym(Hdr, true, true).

%% Extract the defined symbol from a `type`/`struct`/`data`/`trait` header, allowing Wave-T9B `!e` effect parameters
%% (concrete capability and uniqueness sigils stay rejected by xat-eff-param-valid-p; constraints are def-only).
xat_type_hdr_sym(Hdr) ->
    xat_hdr_sym(Hdr, true, nil).

%% Collect type-parameter names from a generic `(name tp1 ...)` header into a lookup map for struct-field disambiguation.
xat_hdr_tparams_map_loop(Tps, Acc) ->
    case al_null((is_list(Tps) andalso Tps =/= [])) of
        true -> Acc;
        false ->
            xat_hdr_tparams_map_loop(
                al_cdr(Tps),
                case ((not al_null(al_car(Tps))) andalso is_atom(al_car(Tps))) of
                    true -> al_put(Acc, string:lowercase(al_str(al_car(Tps))), true);
                    false -> case (al_pairp(al_car(Tps)) andalso
                        (not al_null(al_car(al_car(Tps)))) andalso
                        is_atom(al_car(al_car(Tps)))) of
                        true -> al_put(Acc, string:lowercase(al_str(al_car(al_car(Tps)))), true);
                        false -> Acc
                    end
                end
            )
    end.

%% Build a lookup map of generic type parameters declared on a struct header, or an empty map for plain headers.
xat_hdr_tparams_map(Hdr) ->
    case (is_list(Hdr) andalso Hdr =/= []) of
        true -> xat_hdr_tparams_map_loop(al_cdr(Hdr), #{});
        false -> #{}
    end.

%% Recognize type annotations (builtins, generic params, declared aliases/structs, or compound forms) in struct field specs.
xat_is_type_spec(T0, Tpset, Tdecls) ->
    case (is_list(T0) andalso T0 =/= []) of
        true -> true;
        false -> case is_atom(T0) of
            true -> S = string:lowercase(al_str(T0)),
            ((S =:= "i64") orelse
                (S =:= "int") orelse
                (S =:= "integer") orelse
                (S =:= "fixnum") orelse
                (S =:= "num") orelse
                (S =:= "number") orelse
                (S =:= "f64") orelse
                (S =:= "float") orelse
                (S =:= "str") orelse
                (S =:= "string") orelse
                (S =:= "sym") orelse
                (S =:= "symbol") orelse
                (S =:= "bool") orelse
                (S =:= "boolean") orelse
                (S =:= "any") orelse
                (S =:= "list") orelse
                (S =:= "pair") orelse
                (S =:= "vec") orelse
                (S =:= "vector") orelse
                (S =:= "pvec") orelse
                (S =:= "!vec") orelse
                (S =:= "map") orelse
                (S =:= "!map") orelse
                (S =:= "slice") orelse
                (S =:= "f64-vec") orelse
                (S =:= "i64-vec") orelse
                (S =:= "f32-vec") orelse
                (S =:= "i32-vec") orelse
                (S =:= "u8-vec") orelse
                (S =:= "pid") orelse
                (S =:= "bytes") orelse
                (S =:= "fn") orelse
                (S =:= "function") orelse
                (S =:= "?") orelse
                (S =:= "tuple") orelse
                (S =:= "future") orelse
                (S =:= "values") orelse
                maps:is_key(S, Tpset) orelse
                maps:is_key(S, Tdecls));
            false -> nil
        end
    end.

%% Normalize both parenthesized and flat `struct`/`defstruct` field declarations into a field list.
xat_struct_fields(F, Tpset, Tdecls) ->
    R2 = al_cdr(al_cdr(F)),
    case (R2 =:= nil orelse R2 =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(R2)) of
            true -> F0 = al_car(R2),
            case (F0 =:= nil orelse F0 =:= []) of
                true -> nil;
                false -> case (is_list(F0) andalso F0 =/= []) of
                    true -> case (is_atom(al_car(F0)) andalso
                        al_pairp(al_cdr(F0)) andalso
                        al_null(al_cdr(al_cdr(F0))) andalso
                        al_truthy(xat_is_type_spec(al_nth(1, F0), Tpset, Tdecls))) of
                        true -> R2;
                        false -> F0
                    end;
                    false -> R2
                end
            end;
            false -> R2
        end
    end.

%% Register generated `struct-field` (arity 1) and `struct-with-field` (arity 2) helpers in the arity table.
xat_add_struct_field_arities(Nstr, Fields, Arities, Names) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> {values, Arities, Names};
        false ->
            Sp = al_car(Fields),
            Fsym = case (is_list(Sp) andalso Sp =/= []) of
                true -> al_car(Sp);
                false -> Sp
            end,
            case is_atom(Fsym) of
                true ->
                    Fnm = string:lowercase(al_str(Fsym)),
                    AccNm = (Nstr ++ "-" ++ Fnm),
                    UpdNm = (Nstr ++ "-with-" ++ Fnm),
                    A1 = al_put(al_put(Arities, AccNm, 1), UpdNm, 2),
                    xat_add_struct_field_arities(Nstr, al_cdr(Fields), A1, [UpdNm | al_cons(AccNm, Names)]);
                false -> xat_add_struct_field_arities(Nstr, al_cdr(Fields), Arities, Names)
            end
    end.

%% Recognize the `&rest` marker introducing a function's rest parameter (never a bound variable, never counted in arity).
xat_rest_marker_p(P) ->
    ((not (P =:= nil orelse P =:= [])) andalso
        is_atom(P) andalso
        (string:lowercase(al_str(P)) =:= "&rest")).

%% Count a parameter list's declared arity, skipping the `&rest` marker so `(a &rest (xs (list T)))` stays arity 2.
xat_params_arity(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            xat_params_arity(
                al_cdr(Ps),
                case al_truthy(xat_rest_marker_p(al_car(Ps))) of
                    true -> Acc;
                    false -> al_wrap((Acc + 1))
                end
            )
    end.

%% Count only the fixed leading parameters, stopping at `&rest`, and report whether the list declares
%% a variadic tail, so `(a &rest (xs (list T)))` is 1 fixed parameter plus any number of rest arguments.
xat_params_fixed_arity(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> {values, Acc, nil};
        false -> case al_truthy(xat_rest_marker_p(al_car(Ps))) of
            true -> {values, Acc, true};
            false -> xat_params_fixed_arity(al_cdr(Ps), al_wrap((Acc + 1)))
        end
    end.

%% Symbol-table key marking a collected function as variadic, kept out of the function namespace by
%% the embedded space (every auditable definition is a single `xa-` prefixed token).
xat_varfn_key(Nm) ->
    ("&rest " ++ Nm).

%% Check a call's argument count against the collected arity table: a variadic `&rest` callee accepts
%% its fixed leading parameters plus any number of rest arguments, a fixed callee an exact match.
xat_arity_call_ok_p(Nm, Got, Arities) ->
    Exp = maps:get(Nm, Arities, nil),
    case maps:is_key(xat_varfn_key(Nm), Arities) of
        true -> (Got >= Exp);
        false -> (Got =:= Exp)
    end.

%% Extract the parameter symbol from either a bare parameter or typed `(name Type [pred])` form, or nil if invalid.
xat_param_sym(P) ->
    case ((not (P =:= nil orelse P =:= [])) andalso is_atom(P)) of
        true -> P;
        false -> case ((is_list(P) andalso P =/= []) andalso
            (not al_null(al_car(P))) andalso
            is_atom(al_car(P)) andalso
            al_pairp(al_cdr(P)) andalso
            (al_null(al_cdr(al_cdr(P))) orelse
                (al_pairp(al_cdr(al_cdr(P))) andalso al_null(al_cdr(al_cdr(al_cdr(P))))))) of
            true -> al_car(P);
            false -> nil
        end
    end.

%% Extract the bound variable symbol from a bare `x` or typed `(x Type)` let/let* binding LHS, or nil if invalid.
xat_let_bind_sym(Lhs) ->
    case ((not (Lhs =:= nil orelse Lhs =:= [])) andalso is_atom(Lhs)) of
        true -> Lhs;
        false -> case ((is_list(Lhs) andalso Lhs =/= []) andalso
            (not al_null(al_car(Lhs))) andalso
            is_atom(al_car(Lhs)) andalso
            al_pairp(al_cdr(Lhs)) andalso
            al_null(al_cdr(al_cdr(Lhs)))) of
            true -> al_car(Lhs);
            false -> nil
        end
    end.

%% Check whether a type annotation carries a `!` uniqueness prefix (symbol, string, or parameterized `(!vec T)`).
xat_type_is_unique_p(Typ) ->
    case is_atom(Typ) of
        true -> S = al_str(Typ),
        ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33));
        false -> case is_list(Typ) of
            true -> ((al_len(Typ) > 0) andalso (al_at(Typ, 0) =:= 33));
            false -> case (is_list(Typ) andalso Typ =/= []) of
                true -> Hd = al_car(Typ),
                case is_atom(Hd) of
                    true -> S_1 = al_str(Hd),
                    ((al_len(S_1) > 0) andalso (al_at(S_1, 0) =:= 33));
                    false -> case is_list(Hd) of
                        true -> ((al_len(Hd) > 0) andalso (al_at(Hd, 0) =:= 33));
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Extract the bound variable symbol from a bare `x` or typed `(x Type)` lambda/bind spec, rejecting `!` unique types.
xat_lam_bind_sym(Spec) ->
    case ((not (Spec =:= nil orelse Spec =:= [])) andalso is_atom(Spec)) of
        true -> Spec;
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            (not al_null(al_car(Spec))) andalso
            is_atom(al_car(Spec)) andalso
            al_pairp(al_cdr(Spec)) andalso
            al_null(al_cdr(al_cdr(Spec))) andalso
            (not al_truthy(xat_type_is_unique_p(al_car(al_cdr(Spec)))))) of
            true -> al_car(Spec);
            false -> nil
        end
    end.

%% Strip an optional `-> ReturnType` annotation from a `lambda` body form list.
xat_lambda_body(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end.

%% Strip leading `requires`/`ensures`/`decreases` clauses before auditing a function body.
xat_strip_contracts(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
        true ->
            F0 = al_car(Rest),
            case ((is_list(F0) andalso F0 =/= []) andalso
                is_atom(al_car(F0)) andalso
                al_truthy(begin
                    Hn = string:lowercase(al_str(al_car(F0))),
                    ((Hn =:= "requires") orelse (Hn =:= "ensures") orelse (Hn =:= "decreases"))
                end)) of
                true -> xat_strip_contracts(al_cdr(Rest));
                false -> Rest
            end;
        false -> Rest
    end.

%% Verify every element of a parenthesized capability clause is a `!`-prefixed symbol in a proper list.
xat_eff_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            is_atom(al_car(Xs)) andalso
            al_truthy(begin
                S = al_str(al_car(Xs)),
                ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33))
            end)) of
            true -> xat_eff_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Strip an optional `!cap` or `(!cap ...)` annotation before auditing a function body.
xat_strip_cap(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
        true ->
            C0 = al_car(Rest),
            case (is_atom(C0) andalso
                al_truthy(begin
                    S = al_str(C0),
                    ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33))
                end)) of
                true -> al_cdr(Rest);
                false -> case ((is_list(C0) andalso C0 =/= []) andalso al_truthy(xat_eff_list_p(C0))) of
                    true -> al_cdr(Rest);
                    false -> Rest
                end
            end;
        false -> Rest
    end.

%% Extract the executable body forms of a `def`/`defun` after optional `-> Type`, capabilities, and contracts.
xat_defun_body(F) ->
    Rest = al_cdr(al_cdr(al_cdr(F))),
    Body0 = case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    xat_strip_contracts(xat_strip_cap(Body0)).

%% Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
xat_super_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= ":super")).

%% Trait body entries with every `:super <spec>` pair dropped, so method collection and shape checks never read
%% a supertrait specification as a method signature.
xat_trait_members(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xat_super_kw_p(al_car(Ms))) of
            true -> xat_trait_members(
                case al_pairp(al_cdr(Ms)) of
                    true -> al_cdr(al_cdr(Ms));
                    false -> nil
                end,
                Acc
            );
            false -> xat_trait_members(al_cdr(Ms), al_cons(al_car(Ms), Acc))
        end
    end.

%% The `(Trait Type)` header of an `(impl ...)` form, skipping a Wave-T11 leading constraint list
%% `((a Ord))` whose first entry is itself a pair, or nil when the form carries no header.
xat_impl_hdr(F) ->
    case al_null(((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F)) andalso al_pairp(al_car(al_cdr(F))))) of
        true -> nil;
        false -> case al_pairp(al_car(al_car(al_cdr(F)))) of
            true -> case al_pairp(al_cdr(al_cdr(F))) of
                true -> al_nth(2, F);
                false -> nil
            end;
            false -> al_car(al_cdr(F))
        end
    end.

%% The method clauses of an `(impl ...)` form, skipping its header and any Wave-T11 leading constraint list.
xat_impl_clauses_of(F) ->
    case al_null(((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F)) andalso al_pairp(al_car(al_cdr(F))))) of
        true -> nil;
        false -> case al_pairp(al_car(al_car(al_cdr(F)))) of
            true -> case al_pairp(al_cdr(al_cdr(F))) of
                true -> al_cdr(al_cdr(al_cdr(F)));
                false -> nil
            end;
            false -> al_cdr(al_cdr(F))
        end
    end.

%% Register each Wave-T9C trait method signature `(m ((x a) ...) -> T)` as a callable name with its arity, so
%% calls that dispatch through the trait are neither unbound nor mis-arity in the static audit. A Wave-T11
%% default method `(def lt ((x a) ...) -> T body)` registers under its own name, never under `def`.
xat_add_trait_methods(Sigs, Arities, Names) ->
    xat_add_trait_methods_loop(xat_trait_members(Sigs, nil), Arities, Names).

%% Fold trait body entries (already `:super`-filtered) into the arity and name tables.
xat_add_trait_methods_loop(Sigs, Arities, Names) ->
    case al_null((is_list(Sigs) andalso Sigs =/= [])) of
        true -> {values, Arities, Names};
        false ->
            Sg0 = al_car(Sigs),
            Defp = case (is_list(Sg0) andalso Sg0 =/= []) of
                true ->
                    case is_atom(al_car(Sg0)) of
                        true ->
                            case (not al_null(al_car(Sg0))) of
                                true ->
                                    case al_truthy(xat_is_defun_head(al_car(Sg0))) of
                                        true ->
                                            al_pairp(al_cdr(Sg0));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Nm = case al_truthy(Defp) of
                true -> xat_def_hdr_sym(al_car(al_cdr(Sg0)));
                false -> case (is_list(Sg0) andalso Sg0 =/= []) of
                    true -> al_car(Sg0);
                    false -> nil
                end
            end,
            Ps = case al_truthy(Defp) of
                true -> case al_pairp(al_cdr(al_cdr(Sg0))) of
                    true -> al_nth(2, Sg0);
                    false -> nil
                end;
                false -> case al_pairp(al_cdr(Sg0)) of
                    true -> al_car(al_cdr(Sg0));
                    false -> nil
                end
            end,
            case ((not (Nm =:= nil orelse Nm =:= [])) andalso
                is_atom(Nm) andalso
                (not (Ps =:= nil orelse Ps =:= []))) of
                true ->
                    {values, Ar, _Var} = xat_params_fixed_arity(Ps, 0),
                    xat_add_trait_methods_loop(
                        al_cdr(Sigs),
                        al_put(Arities, al_str(Nm), Ar),
                        al_cons(al_str(Nm), Names)
                    );
                false -> xat_add_trait_methods_loop(al_cdr(Sigs), Arities, Names)
            end
    end.

%% Collect declared arities and symbol names for all top-level functions and structs in the compiler source.
xat_collect_arities_loop(Forms, Arities, Names, Tdecls) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> {values, Arities, lists:reverse(Names)};
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    case (al_truthy(xat_is_defun_head(al_car(F))) andalso
                        al_pairp(al_cdr(F)) andalso
                        al_pairp(al_cdr(al_cdr(F)))) of
                        true -> Hsym = xat_def_hdr_sym(al_car(al_cdr(F))),
                        case (not (Hsym =:= nil orelse Hsym =:= [])) of
                            true ->
                                {values, Ar, IsVar} = xat_params_fixed_arity(al_nth(2, F), 0),
                                Nm = al_str(Hsym),
                                A1 = al_put(Arities, Nm, Ar),
                                A2 = case al_truthy(IsVar) of
                                    true -> al_put(A1, xat_varfn_key(Nm), true);
                                    false -> A1
                                end,
                                xat_collect_arities_loop(al_cdr(Forms), A2, al_cons(Nm, Names), Tdecls);
                            false -> xat_collect_arities_loop(al_cdr(Forms), Arities, Names, Tdecls)
                        end;
                        false -> case ((al_car(F) =:= trait) andalso
                            al_pairp(al_cdr(F)) andalso
                            al_pairp(al_cdr(al_cdr(F))) andalso
                            (not al_null(xat_type_hdr_sym(al_car(al_cdr(F)))))) of
                            true -> {values, A1_1, N1} = xat_add_trait_methods(al_cdr(al_cdr(F)), Arities, Names),
                            xat_collect_arities_loop(al_cdr(Forms), A1_1, N1, Tdecls);
                            false -> case (al_truthy(xat_is_struct_head(al_car(F))) andalso al_pairp(al_cdr(F))) of
                                true -> Hsym_1 = xat_type_hdr_sym(al_car(al_cdr(F))),
                                case (not (Hsym_1 =:= nil orelse Hsym_1 =:= [])) of
                                    true ->
                                        Nstr = string:lowercase(al_str(Hsym_1)),
                                        Tpset = xat_hdr_tparams_map(al_car(al_cdr(F))),
                                        Fields = xat_struct_fields(F, Tpset, Tdecls),
                                        MkNm = ("make-" ++ Nstr),
                                        PrNm = (Nstr ++ "-p"),
                                        A0 = al_put(al_put(Arities, MkNm, xat_list_len(Fields)), PrNm, 1),
                                        N0 = [PrNm | al_cons(MkNm, Names)],
                                        {values, A1_2, N1_1} = xat_add_struct_field_arities(Nstr, Fields, A0, N0),
                                        xat_collect_arities_loop(al_cdr(Forms), A1_2, N1_1, Tdecls);
                                    false -> xat_collect_arities_loop(al_cdr(Forms), Arities, Names, Tdecls)
                                end;
                                false -> xat_collect_arities_loop(al_cdr(Forms), Arities, Names, Tdecls)
                            end
                        end
                    end;
                false -> xat_collect_arities_loop(al_cdr(Forms), Arities, Names, Tdecls)
            end
    end.

%% Collect top-level `type` and `struct`/`defstruct` declared type names for namespace, uniqueness, and field-type checks.
xat_collect_type_names_loop(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    case (al_truthy(xat_is_type_head(al_car(F))) andalso
                        al_pairp(al_cdr(F)) andalso
                        al_pairp(al_cdr(al_cdr(F))) andalso
                        al_null(al_cdr(al_cdr(al_cdr(F))))) of
                        true -> Hsym = xat_type_hdr_sym(al_car(al_cdr(F))),
                        case (not (Hsym =:= nil orelse Hsym =:= [])) of
                            true -> xat_collect_type_names_loop(al_cdr(Forms), al_cons(string:lowercase(al_str(Hsym)), Acc));
                            false -> xat_collect_type_names_loop(al_cdr(Forms), Acc)
                        end;
                        false -> case (al_truthy(xat_is_struct_head(al_car(F))) andalso al_pairp(al_cdr(F))) of
                            true -> Hsym_1 = xat_type_hdr_sym(al_car(al_cdr(F))),
                            case (not (Hsym_1 =:= nil orelse Hsym_1 =:= [])) of
                                true -> xat_collect_type_names_loop(al_cdr(Forms), al_cons(string:lowercase(al_str(Hsym_1)), Acc));
                                false -> xat_collect_type_names_loop(al_cdr(Forms), Acc)
                            end;
                            false -> case ((al_car(F) =:= trait) andalso al_pairp(al_cdr(F))) of
                                true -> Hsym_2 = xat_type_hdr_sym(al_car(al_cdr(F))),
                                case (not (Hsym_2 =:= nil orelse Hsym_2 =:= [])) of
                                    true -> xat_collect_type_names_loop(al_cdr(Forms), al_cons(string:lowercase(al_str(Hsym_2)), Acc));
                                    false -> xat_collect_type_names_loop(al_cdr(Forms), Acc)
                                end;
                                false -> xat_collect_type_names_loop(al_cdr(Forms), Acc)
                            end
                        end
                    end;
                false -> xat_collect_type_names_loop(al_cdr(Forms), Acc)
            end
    end.

%% Collect duplicate names within a top-level definition list so Phase 0 catches accidental redefinitions.
xat_find_dup_names_loop(Names, Seen, Bad) ->
    case al_null((is_list(Names) andalso Names =/= [])) of
        true -> lists:reverse(Bad);
        false ->
            Nm = al_car(Names),
            case maps:is_key(Nm, Seen) of
                true -> xat_find_dup_names_loop(al_cdr(Names), Seen, al_cons(Nm, Bad));
                false -> xat_find_dup_names_loop(al_cdr(Names), al_put(Seen, Nm, true), Bad)
            end
    end.

%% Validate bare or typed parameter specs and bind their runtime variable names in the lexical scope map.
xat_audit_params(Params, Bmap, Fn, Issues) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> {values, Bmap, Issues};
        false -> case al_null((is_list(Params) andalso Params =/= [])) of
            true -> {values, Bmap, al_cons((Fn ++ ":bad_params"), Issues)};
            false -> case al_truthy(xat_rest_marker_p(al_car(Params))) of
                true -> xat_audit_params(al_cdr(Params), Bmap, Fn, Issues);
                false -> Ps = xat_param_sym(al_car(Params)),
                case (Ps =:= nil orelse Ps =:= []) of
                    true -> xat_audit_params(al_cdr(Params), Bmap, Fn, al_cons((Fn ++ ":bad_param"), Issues));
                    false -> xat_audit_params(al_cdr(Params), al_put(Bmap, al_str(Ps), true), Fn, Issues)
                end
            end
        end
    end.

%% Push multiple sub-expressions paired with the same lexical bound map onto the static-audit work stack.
xat_push_same_bound(Exprs, Bmap, Stk) ->
    case al_null((is_list(Exprs) andalso Exprs =/= [])) of
        true -> Stk;
        false -> xat_push_same_bound(al_cdr(Exprs), Bmap, al_cons(al_cons(al_car(Exprs), Bmap), Stk))
    end.

%% Validate parallel `let` binding pairs (bare or typed), scheduling RHSs under the outer scope while building the body scope.
xat_audit_let_binds(Bnds, Oldb, Newb, Fn, Stk, Issues) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Newb, Stk, Issues};
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> {values, Newb, Stk, al_cons((Fn ++ ":bad_let"), Issues)};
            false -> B = al_car(Bnds),
            Vsym = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true -> xat_let_bind_sym(al_car(B));
                false -> nil
            end,
            case (Vsym =:= nil orelse Vsym =:= []) of
                true -> xat_audit_let_binds(al_cdr(Bnds), Oldb, Newb, Fn, Stk, al_cons((Fn ++ ":bad_let"), Issues));
                false ->
                    Vnm = al_str(Vsym),
                    Rhs = al_car(al_cdr(B)),
                    xat_audit_let_binds(
                        al_cdr(Bnds),
                        Oldb,
                        al_put(Newb, Vnm, true),
                        Fn,
                        al_cons(al_cons(Rhs, Oldb), Stk),
                        Issues
                    )
            end
        end
    end.

%% Validate sequential `let*` binding pairs (bare or typed), extending scope incrementally for each subsequent RHS.
xat_audit_letstar_binds(Bnds, Curb, Fn, Stk, Issues) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Curb, Stk, Issues};
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> {values, Curb, Stk, al_cons((Fn ++ ":bad_let*"), Issues)};
            false -> B = al_car(Bnds),
            Vsym = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true -> xat_let_bind_sym(al_car(B));
                false -> nil
            end,
            case (Vsym =:= nil orelse Vsym =:= []) of
                true -> xat_audit_letstar_binds(al_cdr(Bnds), Curb, Fn, Stk, al_cons((Fn ++ ":bad_let*"), Issues));
                false ->
                    Vnm = al_str(Vsym),
                    Rhs = al_car(al_cdr(B)),
                    xat_audit_letstar_binds(
                        al_cdr(Bnds),
                        al_put(Curb, Vnm, true),
                        Fn,
                        al_cons(al_cons(Rhs, Curb), Stk),
                        Issues
                    )
            end
        end
    end.

%% Push all test and body forms from `cond` clauses onto the static-audit stack.
xat_audit_cond_push(Cls, Bmap, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xat_audit_cond_push(al_cdr(Cls), Bmap, xat_push_same_bound(Cl, Bmap, Stk));
                false -> xat_audit_cond_push(al_cdr(Cls), Bmap, Stk)
            end
    end.

%% Push only the body expressions of `case` clauses (skipping literal keys) onto the static-audit stack.
xat_audit_case_push(Cls, Bmap, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xat_audit_case_push(al_cdr(Cls), Bmap, xat_push_same_bound(al_cdr(Cl), Bmap, Stk));
                false -> xat_audit_case_push(al_cdr(Cls), Bmap, Stk)
            end
    end.

%% Validate bare or typed `(x Type)` lambda parameter specs (rejecting duplicates and `!` unique types) into scope,
%% passing over the `&rest` marker so only its trailing binder enters the lambda's lexical scope.
xat_audit_lam_params(Params, Bmap, Seen, Fn, Issues) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> {values, Bmap, Issues};
        false -> case al_null((is_list(Params) andalso Params =/= [])) of
            true -> {values, Bmap, al_cons((Fn ++ ":bad_lambda"), Issues)};
            false -> case al_truthy(xat_rest_marker_p(al_car(Params))) of
                true -> xat_audit_lam_params(al_cdr(Params), Bmap, Seen, Fn, Issues);
                false -> Ps = xat_lam_bind_sym(al_car(Params)),
                case (Ps =:= nil orelse Ps =:= []) of
                    true -> xat_audit_lam_params(al_cdr(Params), Bmap, Seen, Fn, al_cons((Fn ++ ":bad_lambda"), Issues));
                    false ->
                        Pnm = al_str(Ps),
                        case maps:is_key(Pnm, Seen) of
                            true -> xat_audit_lam_params(al_cdr(Params), Bmap, Seen, Fn, al_cons((Fn ++ ":bad_lambda"), Issues));
                            false -> xat_audit_lam_params(al_cdr(Params), al_put(Bmap, Pnm, true), al_put(Seen, Pnm, true), Fn, Issues)
                        end
                end
            end
        end
    end.

%% Validate and bind bare or typed `(var Type)` target variable names of a `mv-let`/`bind` form.
xat_audit_mv_vars(Vars, Bmap, Seen, Fn, Issues) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> {values, Bmap, Issues};
        false -> case al_null((is_list(Vars) andalso Vars =/= [])) of
            true -> {values, Bmap, al_cons((Fn ++ ":bad_mv_let"), Issues)};
            false -> Vs = xat_lam_bind_sym(al_car(Vars)),
            case (Vs =:= nil orelse Vs =:= []) of
                true -> xat_audit_mv_vars(al_cdr(Vars), Bmap, Seen, Fn, al_cons((Fn ++ ":bad_mv_let"), Issues));
                false ->
                    Vnm = al_str(Vs),
                    case maps:is_key(Vnm, Seen) of
                        true -> xat_audit_mv_vars(al_cdr(Vars), Bmap, Seen, Fn, al_cons((Fn ++ ":bad_mv_let"), Issues));
                        false -> xat_audit_mv_vars(al_cdr(Vars), al_put(Bmap, Vnm, true), al_put(Seen, Vnm, true), Fn, Issues)
                    end
            end
        end
    end.

%% Reject special forms that cannot legally appear as `->>` thread steps during static auditing.
xat_thread_bad_head_p(H) ->
    ((H =:= "quote") orelse
        (H =:= "__xa_vec_lit") orelse
        (H =:= "if") orelse
        (H =:= "cond") orelse
        (H =:= "case") orelse
        (H =:= "match") orelse
        (H =:= "recv-match") orelse
        (H =:= "if-some") orelse
        (H =:= "when-some") orelse
        (H =:= "if-match") orelse
        (H =:= "when-match") orelse
        (H =:= "pack-dyn") orelse
        (H =:= "let") orelse
        (H =:= "let*") orelse
        (H =:= "par-let") orelse
        (H =:= "mv-let") orelse
        (H =:= "bind") orelse
        (H =:= "lambda") orelse
        (H =:= "progn") orelse
        (H =:= "and") orelse
        (H =:= "or") orelse
        (H =:= "def") orelse
        (H =:= "defun") orelse
        (H =:= "def-") orelse
        (H =:= "defun-local") orelse
        (H =:= "struct") orelse
        (H =:= "defstruct") orelse
        (H =:= "data") orelse
        (H =:= "module") orelse
        (H =:= "import") orelse
        (H =:= "export") orelse
        (H =:= "setq") orelse
        (H =:= "defvar") orelse
        (H =:= "while") orelse
        (H =:= "with-arena") orelse
        (H =:= "catch-return") orelse
        (H =:= "return-val") orelse
        (H =:= "values") orelse
        (H =:= "future") orelse
        (H =:= "map") orelse
        (H =:= "->>") orelse
        (H =:= "quasiquote") orelse
        (H =:= "unquote") orelse
        (H =:= "unquote-splicing") orelse
        (H =:= "defmacro") orelse
        (H =:= "newtype")).

%% Check that a list is nil-terminated rather than dotted.
xat_proper_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xat_proper_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Audit each `->>` pipeline step for valid heads, no local shadowing, and exact arity (+1 threaded arg).
xat_audit_thread_steps(Fn, Steps, Bound, Arities, Builtins, Stk, Issues) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> {values, Stk, Issues};
        false -> case (not (is_list(Steps) andalso Steps =/= [])) of
            true -> {values, Stk, al_cons((Fn ++ ":bad_thread"), Issues)};
            false -> St = al_car(Steps),
            case is_atom(St) of
                true -> Sh = al_str(St),
                Iss1 = case ((St =:= nil orelse St =:= []) orelse al_truthy(xat_thread_bad_head_p(Sh))) of
                    true -> al_cons((Fn ++ ":bad_thread:" ++ Sh), Issues);
                    false -> case maps:is_key(Sh, Bound) of
                        true -> al_cons((Fn ++ ":call_local:" ++ Sh), Issues);
                        false -> case maps:is_key(Sh, Arities) of
                            true -> case al_truthy(xat_arity_call_ok_p(Sh, 1, Arities)) of
                                true -> Issues;
                                false -> al_cons((Fn ++ ":arity:" ++ Sh), Issues)
                            end;
                            false -> case maps:is_key(Sh, Builtins) of
                                true -> Issues;
                                false -> al_cons((Fn ++ ":unknown:" ++ Sh), Issues)
                            end
                        end
                    end
                end,
                xat_audit_thread_steps(Fn, al_cdr(Steps), Bound, Arities, Builtins, Stk, Iss1);
                false -> case ((is_list(St) andalso St =/= []) andalso al_truthy(xat_proper_list_p(St))) of
                    true -> Shd = al_car(St),
                    Sargs = al_cdr(St),
                    case al_null(is_atom(Shd)) of
                        true ->
                            xat_audit_thread_steps(
                                Fn,
                                al_cdr(Steps),
                                Bound,
                                Arities,
                                Builtins,
                                xat_push_same_bound(Sargs, Bound, Stk),
                                al_cons((Fn ++ ":non_sym_head"), Issues)
                            );
                        false ->
                            Sh_1 = al_str(Shd),
                            Iss1_1 = case ((Shd =:= nil orelse Shd =:= []) orelse al_truthy(xat_thread_bad_head_p(Sh_1))) of
                                true -> al_cons((Fn ++ ":bad_thread:" ++ Sh_1), Issues);
                                false -> case maps:is_key(Sh_1, Bound) of
                                    true -> al_cons((Fn ++ ":call_local:" ++ Sh_1), Issues);
                                    false -> case maps:is_key(Sh_1, Arities) of
                                        true -> case al_truthy(xat_arity_call_ok_p(Sh_1, al_wrap((xat_list_len(Sargs) + 1)), Arities)) of
                                            true -> Issues;
                                            false -> al_cons((Fn ++ ":arity:" ++ Sh_1), Issues)
                                        end;
                                        false -> case maps:is_key(Sh_1, Builtins) of
                                            true -> Issues;
                                            false -> al_cons((Fn ++ ":unknown:" ++ Sh_1), Issues)
                                        end
                                    end
                                end
                            end,
                            xat_audit_thread_steps(
                                Fn,
                                al_cdr(Steps),
                                Bound,
                                Arities,
                                Builtins,
                                xat_push_same_bound(Sargs, Bound, Stk),
                                Iss1_1
                            )
                    end;
                    false -> xat_audit_thread_steps(
                        Fn,
                        al_cdr(Steps),
                        Bound,
                        Arities,
                        Builtins,
                        Stk,
                        al_cons((Fn ++ ":bad_thread"), Issues)
                    )
                end
            end
        end
    end.

%% Walk a quasiquoted template and push only depth-0 `unquote`/`unquote-splicing` expressions for auditing.
xat_push_qq_unq(Qstk, Bound, Out) ->
    case (Qstk =:= nil orelse Qstk =:= []) of
        true -> Out;
        false ->
            It = al_car(Qstk),
            Rem = al_cdr(Qstk),
            E = al_car(It),
            D = al_cdr(It),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xat_push_qq_unq(Rem, Bound, Out);
                false ->
                    Hd = al_car(E),
                    Tl = al_cdr(E),
                    case (is_atom(Hd) andalso
                        ((al_str(Hd) =:= "unquote") orelse (al_str(Hd) =:= "unquote-splicing")) andalso
                        (is_list(Tl) andalso Tl =/= []) andalso
                        al_null(al_cdr(Tl))) of
                        true -> case (D =:= 0) of
                            true -> xat_push_qq_unq(Rem, Bound, al_cons(al_cons(al_car(Tl), Bound), Out));
                            false -> xat_push_qq_unq(al_cons(al_cons(al_car(Tl), al_wrap((D - 1))), Rem), Bound, Out)
                        end;
                        false -> case (is_atom(Hd) andalso
                            (al_str(Hd) =:= "quasiquote") andalso
                            (is_list(Tl) andalso Tl =/= []) andalso
                            al_null(al_cdr(Tl))) of
                            true -> xat_push_qq_unq(al_cons(al_cons(al_car(Tl), al_wrap((D + 1))), Rem), Bound, Out);
                            false -> xat_push_qq_unq([al_cons(Hd, D) | al_cons(al_cons(Tl, D), Rem)], Bound, Out)
                        end
                    end
            end
    end.

%% Explicit-stack static auditor checking unbound vars, unknown calls, arity mismatches, and form syntax.
xat_audit_walk(Fn, Stk, Arities, Builtins, Specials, Issues) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Issues;
        false ->
            Job = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Job),
            Bound = al_cdr(Job),
            case ((Expr =:= nil orelse Expr =:= []) orelse
                (Expr =:= true) orelse
                is_number(Expr) orelse
                is_list(Expr)) of
                true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, Issues);
                false -> case is_atom(Expr) of
                    true -> Nm = al_str(Expr),
                    case (maps:is_key(Nm, Bound) orelse
                        maps:is_key(Nm, Arities) orelse
                        maps:is_key(Nm, Builtins) orelse
                        (Nm =:= "t") orelse
                        (Nm =:= "nil")) of
                        true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, Issues);
                        false -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, al_cons((Fn ++ ":unbound:" ++ Nm), Issues))
                    end;
                    false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                        true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, Issues);
                        false -> Hd = al_car(Expr),
                        Args = al_cdr(Expr),
                        case al_null(is_atom(Hd)) of
                            true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, al_cons((Fn ++ ":non_sym_head"), Issues));
                            false ->
                                H = al_str(Hd),
                                case (H =:= "quote") of
                                    true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, Issues);
                                    false -> case (H =:= "quasiquote") of
                                        true -> S1 = case (is_list(Args) andalso Args =/= []) of
                                            true -> xat_push_qq_unq([al_cons(al_car(Args), 0)], Bound, Rem);
                                            false -> Rem
                                        end,
                                        xat_audit_walk(Fn, S1, Arities, Builtins, Specials, Issues);
                                        false -> case ((H =:= "let") orelse (H =:= "par-let")) of
                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                al_null(al_pairp(al_cdr(Args))) orelse
                                                (not al_truthy(xat_proper_list_p(al_cdr(Args))))) of
                                                true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, al_cons((Fn ++ ":bad_" ++ H), Issues));
                                                false ->
                                                    {values, Nb, Stk1, Iss1} = xat_audit_let_binds(al_car(Args), Bound, Bound, Fn, Rem, Issues),
                                                    xat_audit_walk(Fn, xat_push_same_bound(al_cdr(Args), Nb, Stk1), Arities, Builtins, Specials, Iss1)
                                            end;
                                            false -> case (H =:= "let*") of
                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                    al_null(al_pairp(al_cdr(Args))) orelse
                                                    (not al_truthy(xat_proper_list_p(al_cdr(Args))))) of
                                                    true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, al_cons((Fn ++ ":bad_let*"), Issues));
                                                    false ->
                                                        {values, Nb_1, Stk1_1, Iss1_1} = xat_audit_letstar_binds(al_car(Args), Bound, Fn, Rem, Issues),
                                                        xat_audit_walk(
                                                            Fn,
                                                            xat_push_same_bound(al_cdr(Args), Nb_1, Stk1_1),
                                                            Arities,
                                                            Builtins,
                                                            Specials,
                                                            Iss1_1
                                                        )
                                                end;
                                                false -> case ((H =:= "mv-let") orelse (H =:= "bind")) of
                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                        al_null(al_pairp(al_cdr(Args))) orelse
                                                        al_null(al_pairp(al_cdr(al_cdr(Args)))) orelse
                                                        (not al_truthy(xat_proper_list_p(al_cdr(al_cdr(Args)))))) of
                                                        true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, al_cons((Fn ++ ":bad_mv_let"), Issues));
                                                        false ->
                                                            {values, Nb_2, Iss1_2} = xat_audit_mv_vars(al_car(Args), Bound, #{}, Fn, Issues),
                                                            xat_audit_walk(
                                                                Fn,
                                                                al_cons(al_cons(al_car(al_cdr(Args)), Bound), xat_push_same_bound(al_cdr(al_cdr(Args)), Nb_2, Rem)),
                                                                Arities,
                                                                Builtins,
                                                                Specials,
                                                                Iss1_2
                                                            )
                                                    end;
                                                    false -> case (H =:= "lambda") of
                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                            al_null(al_pairp(al_cdr(Args))) orelse
                                                            (not al_truthy(xat_proper_list_p(al_cdr(Args))))) of
                                                            true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, al_cons((Fn ++ ":bad_lambda"), Issues));
                                                            false ->
                                                                {values, Nb_3, Iss1_3} = xat_audit_lam_params(al_car(Args), Bound, #{}, Fn, Issues),
                                                                Rest = al_cdr(Args),
                                                                HasArrow = ((is_list(Rest) andalso Rest =/= []) andalso
                                                                    is_atom(al_car(Rest)) andalso
                                                                    (al_str(al_car(Rest)) =:= "->") andalso
                                                                    al_pairp(al_cdr(Rest))),
                                                                case (al_truthy(HasArrow) andalso
                                                                    (al_null(al_pairp(al_cdr(al_cdr(Rest)))) orelse
                                                                        al_truthy(xat_type_is_unique_p(al_car(al_cdr(Rest)))))) of
                                                                    true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, al_cons((Fn ++ ":bad_lambda"), Iss1_3));
                                                                    false ->
                                                                        xat_audit_walk(
                                                                            Fn,
                                                                            xat_push_same_bound(xat_lambda_body(Rest), Nb_3, Rem),
                                                                            Arities,
                                                                            Builtins,
                                                                            Specials,
                                                                            Iss1_3
                                                                        )
                                                                end
                                                        end;
                                                        false -> case (H =:= "cond") of
                                                            true -> xat_audit_walk(Fn, xat_audit_cond_push(Args, Bound, Rem), Arities, Builtins, Specials, Issues);
                                                            false -> case (H =:= "case") of
                                                                true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                    true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, al_cons((Fn ++ ":bad_case"), Issues));
                                                                    false ->
                                                                        xat_audit_walk(
                                                                            Fn,
                                                                            al_cons(al_cons(al_car(Args), Bound), xat_audit_case_push(al_cdr(Args), Bound, Rem)),
                                                                            Arities,
                                                                            Builtins,
                                                                            Specials,
                                                                            Issues
                                                                        )
                                                                end;
                                                                false -> case (H =:= "->>") of
                                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse (not al_truthy(xat_proper_list_p(Args)))) of
                                                                        true -> xat_audit_walk(Fn, Rem, Arities, Builtins, Specials, al_cons((Fn ++ ":bad_thread"), Issues));
                                                                        false ->
                                                                            {values, Stk1_2, Iss1_4} = xat_audit_thread_steps(
                                                                                Fn,
                                                                                al_cdr(Args),
                                                                                Bound,
                                                                                Arities,
                                                                                Builtins,
                                                                                al_cons(al_cons(al_car(Args), Bound), Rem),
                                                                                Issues
                                                                            ),
                                                                            xat_audit_walk(Fn, Stk1_2, Arities, Builtins, Specials, Iss1_4)
                                                                    end;
                                                                    false -> case maps:is_key(H, Specials) of
                                                                        true -> xat_audit_walk(Fn, xat_push_same_bound(Args, Bound, Rem), Arities, Builtins, Specials, Issues);
                                                                        false -> Arity = maps:get(H, Arities, nil),
                                                                        Iss1_5 = case maps:is_key(H, Bound) of
                                                                            true -> al_cons((Fn ++ ":call_local:" ++ H), Issues);
                                                                            false -> case (not (Arity =:= nil orelse Arity =:= [])) of
                                                                                true -> case al_truthy(xat_arity_call_ok_p(H, xat_list_len(Args), Arities)) of
                                                                                    true -> Issues;
                                                                                    false -> al_cons((Fn ++ ":arity:" ++ H), Issues)
                                                                                end;
                                                                                false -> case maps:is_key(H, Builtins) of
                                                                                    true -> Issues;
                                                                                    false -> al_cons((Fn ++ ":unknown:" ++ H), Issues)
                                                                                end
                                                                            end
                                                                        end,
                                                                        xat_audit_walk(Fn, xat_push_same_bound(Args, Bound, Rem), Arities, Builtins, Specials, Iss1_5)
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

%% Run `xat-audit-walk` across every top-level function body in the assembled compiler source and validate `type` declarations.
xat_static_audit_loop(Forms, Arities, Builtins, Specials, Issues) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Issues);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    case al_truthy(xat_is_defun_head(al_car(F))) of
                        true -> Hsym = case (al_pairp(al_cdr(F)) andalso
                            al_pairp(al_cdr(al_cdr(F))) andalso
                            al_pairp(al_cdr(al_cdr(al_cdr(F))))) of
                            true -> xat_def_hdr_sym(al_car(al_cdr(F)));
                            false -> nil
                        end,
                        case (Hsym =:= nil orelse Hsym =:= []) of
                            true -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, al_cons("def:bad_hdr", Issues));
                            false ->
                                Fn = al_str(Hsym),
                                {values, B0, Iss0} = xat_audit_params(al_nth(2, F), #{}, Fn, Issues),
                                Body = xat_defun_body(F),
                                Iss0b = case al_truthy(xat_proper_list_p(Body)) of
                                    true -> Iss0;
                                    false -> al_cons((Fn ++ ":bad_body"), Iss0)
                                end,
                                Stk = xat_push_same_bound(Body, B0, nil),
                                Iss1 = xat_audit_walk(Fn, Stk, Arities, Builtins, Specials, Iss0b),
                                xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, Iss1)
                        end;
                        false -> case al_truthy(xat_is_type_head(al_car(F))) of
                            true -> case (al_pairp(al_cdr(F)) andalso
                                al_pairp(al_cdr(al_cdr(F))) andalso
                                al_null(al_cdr(al_cdr(al_cdr(F)))) andalso
                                (not al_null(xat_type_hdr_sym(al_car(al_cdr(F)))))) of
                                true -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, Issues);
                                false -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, al_cons("type:bad_decl", Issues))
                            end;
                            false -> case al_truthy(xat_is_struct_head(al_car(F))) of
                                true -> case (al_pairp(al_cdr(F)) andalso (not al_null(xat_type_hdr_sym(al_car(al_cdr(F)))))) of
                                    true -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, Issues);
                                    false -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, al_cons("struct:bad_hdr", Issues))
                                end;
                                false -> case (al_car(F) =:= data) of
                                    true -> case (al_pairp(al_cdr(F)) andalso (not al_null(xat_type_hdr_sym(al_car(al_cdr(F)))))) of
                                        true -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, Issues);
                                        false -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, al_cons("data:bad_hdr", Issues))
                                    end;
                                    false -> case (al_car(F) =:= trait) of
                                        true -> case (al_pairp(al_cdr(F)) andalso
                                            al_pairp(al_car(al_cdr(F))) andalso
                                            (not al_null(xat_type_hdr_sym(al_car(al_cdr(F))))) andalso
                                            al_pairp(al_cdr(al_cdr(F))) andalso
                                            al_truthy(xat_trait_sigs_ok_p(al_cdr(al_cdr(F))))) of
                                            true ->
                                                xat_static_audit_loop(
                                                    al_cdr(Forms),
                                                    Arities,
                                                    Builtins,
                                                    Specials,
                                                    xat_audit_trait_defaults(
                                                        xat_trait_members(al_cdr(al_cdr(F)), nil),
                                                        Arities,
                                                        Builtins,
                                                        Specials,
                                                        Issues
                                                    )
                                                );
                                            false -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, al_cons("trait:bad_hdr", Issues))
                                        end;
                                        false -> case (al_car(F) =:= impl) of
                                            true -> Ih = xat_impl_hdr(F),
                                            case ((is_list(Ih) andalso Ih =/= []) andalso
                                                (xat_list_len(Ih) =:= 2) andalso
                                                (not al_null(al_car(Ih))) andalso
                                                is_atom(al_car(Ih)) andalso
                                                (not al_null(al_car(al_cdr(Ih)))) andalso
                                                (is_atom(al_car(al_cdr(Ih))) orelse
                                                    (al_pairp(al_car(al_cdr(Ih))) andalso
                                                        is_atom(al_car(al_car(al_cdr(Ih)))) andalso
                                                        (not al_null(al_car(al_car(al_cdr(Ih))))))) andalso
                                                al_pairp(xat_impl_clauses_of(F))) of
                                                true ->
                                                    xat_static_audit_loop(
                                                        al_cdr(Forms),
                                                        Arities,
                                                        Builtins,
                                                        Specials,
                                                        xat_audit_impl_clauses(xat_impl_clauses_of(F), Arities, Builtins, Specials, Issues)
                                                    );
                                                false -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, al_cons("impl:bad_hdr", Issues))
                                            end;
                                            false -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, Issues)
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xat_static_audit_loop(al_cdr(Forms), Arities, Builtins, Specials, Issues)
            end
    end.

%% Audit the Wave-T11 default method bodies of a trait declaration exactly like impl methods, skipping the bare
%% method signatures beside them (a signature declares no body to audit).
xat_audit_trait_defaults(Ms, Arities, Builtins, Specials, Issues) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> Issues;
        false -> case (al_pairp(al_car(Ms)) andalso
            is_atom(al_car(al_car(Ms))) andalso
            al_truthy(xat_is_trait_def_head(al_car(al_car(Ms))))) of
            true -> xat_audit_trait_defaults(
                al_cdr(Ms),
                Arities,
                Builtins,
                Specials,
                xat_audit_impl_clauses([al_car(Ms)], Arities, Builtins, Specials, Issues)
            );
            false -> xat_audit_trait_defaults(al_cdr(Ms), Arities, Builtins, Specials, Issues)
        end
    end.

%% Audit the method clauses of a Wave-T9C impl declaration exactly like top-level defs: typed parameters bind the
%% body scope, bodies must be proper lists, and every callee must be a known definition or builtin.
xat_audit_impl_clauses(Cls, Arities, Builtins, Specials, Issues) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Issues;
        false ->
            F = al_car(Cls),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_truthy(xat_is_defun_head(al_car(F))) andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_cdr(al_cdr(F))) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(F)))) andalso
                (not al_null(xat_def_hdr_sym(al_car(al_cdr(F)))))) of
                true ->
                    Fn = al_str(xat_def_hdr_sym(al_car(al_cdr(F)))),
                    {values, B0, Iss0} = xat_audit_params(al_nth(2, F), #{}, Fn, Issues),
                    Body = xat_defun_body(F),
                    Iss0b = case al_truthy(xat_proper_list_p(Body)) of
                        true -> Iss0;
                        false -> al_cons((Fn ++ ":bad_body"), Iss0)
                    end,
                    Stk = xat_push_same_bound(Body, B0, nil),
                    xat_audit_impl_clauses(
                        al_cdr(Cls),
                        Arities,
                        Builtins,
                        Specials,
                        xat_audit_walk(Fn, Stk, Arities, Builtins, Specials, Iss0b)
                    );
                false -> xat_audit_impl_clauses(al_cdr(Cls), Arities, Builtins, Specials, al_cons("impl:bad_method", Issues))
            end
    end.

%% Validate the `(m ((x a) ...) -> T [!eff])` shape of every trait method signature, accepting the Wave-T11
%% `:super <spec>` entries and default `(def m ((x a) ...) -> T body)` methods a trait body may carry.
xat_trait_sigs_ok_p(Sigs) ->
    xat_trait_sigs_ok_loop(xat_trait_members(Sigs, nil)).

%% Check the shape of every `:super`-filtered trait body entry.
xat_trait_sigs_ok_loop(Sigs) ->
    case (Sigs =:= nil orelse Sigs =:= []) of
        true -> true;
        false -> case (not (is_list(Sigs) andalso Sigs =/= [])) of
            true -> nil;
            false -> Sg = al_car(Sigs),
            case (is_list(Sg) andalso Sg =/= []) of
                true ->
                    case al_truthy(xat_proper_list_p(Sg)) of
                        true ->
                            case (not al_null(al_car(Sg))) of
                                true ->
                                    case is_atom(al_car(Sg)) of
                                        true ->
                                            case al_pairp(al_cdr(Sg)) of
                                                true ->
                                                    case al_truthy(case al_truthy(xat_is_defun_head(al_car(Sg))) of
                                                        true ->
                                                            case (not al_null(xat_def_hdr_sym(al_car(al_cdr(Sg))))) of
                                                                true ->
                                                                    case al_pairp(al_cdr(al_cdr(Sg))) of
                                                                        true ->
                                                                            case al_truthy(xat_proper_list_p(al_nth(2, Sg))) of
                                                                                true ->
                                                                                    (xat_list_len(Sg) >= 4);
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false ->
                                                            case al_truthy(xat_proper_list_p(al_car(al_cdr(Sg)))) of
                                                                true ->
                                                                    (al_pairp(al_car(al_cdr(Sg))) andalso (xat_list_len(Sg) >= 4));
                                                                false -> nil
                                                            end
                                                    end) of
                                                        true ->
                                                            xat_trait_sigs_ok_loop(al_cdr(Sigs));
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
            end
        end
    end.

%% Entry point for the Phase 0 static-analysis audit over all parsed compiler forms.
xat_static_audit(Forms, Arities) ->
    xat_static_audit_loop(Forms, Arities, xat_stage0_builtins_map(), xat_specials_map(), nil).

%% Push only compound expressions: the tail auditor cannot find a direct call in an atom.
xat_tr_push_all(Xs, Flag, Stk) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false ->
            Expr = al_car(Xs),
            xat_tr_push_all(
                al_cdr(Xs),
                Flag,
                case (is_list(Expr) andalso Expr =/= []) of
                    true -> al_cons(al_cons(Expr, Flag), Stk);
                    false -> Stk
                end
            )
    end.

%% Push a sequential body onto the tail-recursion stack with only the final form inheriting tail position.
xat_tr_push_seq(Xs, TailFlag, Stk) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false -> case al_null(al_pairp(al_cdr(Xs))) of
            true -> al_cons(al_cons(al_car(Xs), TailFlag), Stk);
            false -> xat_tr_push_seq(al_cdr(Xs), TailFlag, al_cons([al_car(Xs)], Stk))
        end
    end.

%% Push `let`/`let*` binding RHSs onto the tail-recursion stack marked non-tail.
xat_tr_push_let_rhss(Bnds, Stk) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> Stk;
        false ->
            B = al_car(Bnds),
            xat_tr_push_let_rhss(
                al_cdr(Bnds),
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true -> al_cons([al_car(al_cdr(B))], Stk);
                    false -> Stk
                end
            )
    end.

%% Push `cond` tests (non-tail) and clause bodies (inheriting tail status) onto the tail-recursion stack.
xat_tr_push_cond(Cls, TailFlag, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xat_tr_push_cond(al_cdr(Cls), TailFlag, Stk);
                false ->
                    _Th1 = Stk,
                    _Th2 = al_cons([al_car(Cl)], _Th1),
                    _Th3 = xat_tr_push_seq(al_cdr(Cl), TailFlag, _Th2),
                    xat_tr_push_cond(al_cdr(Cls), TailFlag, _Th3)
            end
    end.

%% Push `case` clause bodies onto the tail-recursion stack preserving tail status.
xat_tr_push_case(Cls, TailFlag, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xat_tr_push_case(al_cdr(Cls), TailFlag, Stk);
                false -> xat_tr_push_case(al_cdr(Cls), TailFlag, xat_tr_push_seq(al_cdr(Cl), TailFlag, Stk))
            end
    end.

%% Push `->>` steps onto the tail-recursion stack with only the final step inheriting tail position.
xat_tr_push_thread_steps(Steps, TailFlag, Stk) ->
    case al_null((is_list(Steps) andalso Steps =/= [])) of
        true -> Stk;
        false ->
            St = al_car(Steps),
            Form = case is_atom(St) of
                true -> [St];
                false -> St
            end,
            Tf = case al_null(al_pairp(al_cdr(Steps))) of
                true -> TailFlag;
                false -> nil
            end,
            xat_tr_push_thread_steps(al_cdr(Steps), TailFlag, al_cons(al_cons(Form, Tf), Stk))
    end.

%% Push the initial expression and steps of a `->>` pipeline onto the tail-recursion audit stack.
xat_tr_push_thread(Args, TailFlag, Stk) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> Stk;
        false -> case al_null(al_pairp(al_cdr(Args))) of
            true -> al_cons(al_cons(al_car(Args), TailFlag), Stk);
            false -> xat_tr_push_thread_steps(al_cdr(Args), TailFlag, al_cons([al_car(Args)], Stk))
        end
    end.

%% Explicit-stack check returning true if a function contains any direct self-call outside tail position.
xat_tr_walk(Fn, Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Job = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Job),
            InTail = al_cdr(Job),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xat_tr_walk(Fn, Rem);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xat_tr_walk(Fn, xat_tr_push_all(Expr, nil, Rem));
                        false ->
                            H = al_str(Hd),
                            case (H =:= "quote") of
                                true -> xat_tr_walk(Fn, Rem);
                                false -> case (H =:= "quasiquote") of
                                    true -> S1 = case (is_list(Args) andalso Args =/= []) of
                                        true -> xat_push_qq_unq([al_cons(al_car(Args), 0)], nil, Rem);
                                        false -> Rem
                                    end,
                                    xat_tr_walk(Fn, S1);
                                    false -> case (H =:= "if") of
                                        true -> S1_1 = al_cons([al_car(Args)], Rem),
                                        S2 = case al_pairp(al_cdr(Args)) of
                                            true -> al_cons(al_cons(al_car(al_cdr(Args)), InTail), S1_1);
                                            false -> S1_1
                                        end,
                                        S3 = case al_pairp(al_cdr(al_cdr(Args))) of
                                            true -> al_cons(al_cons(al_nth(2, Args), InTail), S2);
                                            false -> S2
                                        end,
                                        xat_tr_walk(Fn, S3);
                                        false -> case ((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) of
                                            true -> _Th1 = Rem,
                                            _Th2 = xat_tr_push_let_rhss(al_car(Args), _Th1),
                                            _Th3 = xat_tr_push_seq(al_cdr(Args), InTail, _Th2),
                                            xat_tr_walk(Fn, _Th3);
                                            false -> case ((H =:= "mv-let") orelse (H =:= "bind")) of
                                                true -> S1_2 = case al_pairp(al_cdr(Args)) of
                                                    true -> al_cons([al_car(al_cdr(Args))], Rem);
                                                    false -> Rem
                                                end,
                                                S2_1 = case al_pairp(al_cdr(Args)) of
                                                    true -> xat_tr_push_seq(al_cdr(al_cdr(Args)), InTail, S1_2);
                                                    false -> S1_2
                                                end,
                                                xat_tr_walk(Fn, S2_1);
                                                false -> case ((H =:= "progn") orelse (H =:= "and") orelse (H =:= "or")) of
                                                    true -> xat_tr_walk(Fn, xat_tr_push_seq(Args, InTail, Rem));
                                                    false -> case (H =:= "cond") of
                                                        true -> xat_tr_walk(Fn, xat_tr_push_cond(Args, InTail, Rem));
                                                        false -> case (H =:= "case") of
                                                            true -> S1_3 = case (is_list(Args) andalso Args =/= []) of
                                                                true -> al_cons([al_car(Args)], Rem);
                                                                false -> Rem
                                                            end,
                                                            S2_2 = case (is_list(Args) andalso Args =/= []) of
                                                                true -> xat_tr_push_case(al_cdr(Args), InTail, S1_3);
                                                                false -> S1_3
                                                            end,
                                                            xat_tr_walk(Fn, S2_2);
                                                            false -> case (H =:= "lambda") of
                                                                true -> xat_tr_walk(Fn, xat_tr_push_all(xat_lambda_body(al_cdr(Args)), nil, Rem));
                                                                false -> case (H =:= "->>") of
                                                                    true -> xat_tr_walk(Fn, xat_tr_push_thread(Args, InTail, Rem));
                                                                    false -> case ((H =:= Fn) andalso (InTail =:= nil orelse InTail =:= [])) of
                                                                        true -> true;
                                                                        false -> xat_tr_walk(Fn, xat_tr_push_all(Args, nil, Rem))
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

%% Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant.
%% Audit the method clauses of an impl declaration for direct non-tail self-recursion, like any top-level def.
xat_tr_impl_clauses(Cls, Bad) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Bad;
        false ->
            F = al_car(Cls),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_truthy(xat_is_defun_head(al_car(F))) andalso
                al_pairp(al_cdr(F)) andalso
                (not al_null(xat_def_hdr_sym(al_car(al_cdr(F)))))) of
                true ->
                    Fn = al_str(xat_def_hdr_sym(al_car(al_cdr(F)))),
                    Body = xat_defun_body(F),
                    xat_tr_impl_clauses(
                        al_cdr(Cls),
                        case al_truthy(xat_tr_walk(Fn, xat_tr_push_seq(Body, true, nil))) of
                            true -> al_cons(Fn, Bad);
                            false -> Bad
                        end
                    );
                false -> xat_tr_impl_clauses(al_cdr(Cls), Bad)
            end
    end.

%% Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant, impl methods included.
xat_audit_tail_rec_loop(Forms, Bad) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Bad);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_car(F) =:= impl) andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_cdr(al_cdr(F)))) of
                true -> xat_audit_tail_rec_loop(al_cdr(Forms), xat_tr_impl_clauses(xat_impl_clauses_of(F), Bad));
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (al_car(F) =:= trait) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_pairp(al_cdr(al_cdr(F)))) of
                    true -> xat_audit_tail_rec_loop(
                        al_cdr(Forms),
                        xat_tr_impl_clauses(xat_trait_members(al_cdr(al_cdr(F)), nil), Bad)
                    );
                    false -> case ((is_list(F) andalso F =/= []) andalso
                        is_atom(al_car(F)) andalso
                        al_truthy(xat_is_defun_head(al_car(F))) andalso
                        al_pairp(al_cdr(F))) of
                        true -> Hsym = xat_def_hdr_sym(al_car(al_cdr(F))),
                        case (Hsym =:= nil orelse Hsym =:= []) of
                            true -> xat_audit_tail_rec_loop(al_cdr(Forms), Bad);
                            false ->
                                Fn = al_str(Hsym),
                                Body = xat_defun_body(F),
                                Stk = xat_tr_push_seq(Body, true, nil),
                                case al_truthy(xat_tr_walk(Fn, Stk)) of
                                    true -> xat_audit_tail_rec_loop(al_cdr(Forms), al_cons(Fn, Bad));
                                    false -> xat_audit_tail_rec_loop(al_cdr(Forms), Bad)
                                end
                        end;
                        false -> xat_audit_tail_rec_loop(al_cdr(Forms), Bad)
                    end
                end
            end
    end.

%% Entry point verifying zero non-tail direct self-recursion across the compiler source.
xat_audit_tail_rec(Forms) ->
    xat_audit_tail_rec_loop(Forms, nil).

%% Collect any compiler definition violating the strict `xa-` / `make-xa-` namespace prefix invariant.
xat_check_ns_loop(Names, Bad) ->
    case al_null((is_list(Names) andalso Names =/= [])) of
        true -> lists:reverse(Bad);
        false ->
            D = al_car(Names),
            case (al_truthy(xat_startswith(D, "xa-")) orelse al_truthy(xat_startswith(D, "make-xa-"))) of
                true -> xat_check_ns_loop(al_cdr(Names), Bad);
                false -> xat_check_ns_loop(al_cdr(Names), al_cons(D, Bad))
            end
    end.

%% Collect any `type`/`struct` declaration name violating the strict `xa-` namespace prefix (disallowing `make-xa-`).
xat_check_type_ns_loop(Tnames, Bad) ->
    case al_null((is_list(Tnames) andalso Tnames =/= [])) of
        true -> lists:reverse(Bad);
        false ->
            D = al_car(Tnames),
            case al_truthy(xat_startswith(D, "xa-")) of
                true -> xat_check_type_ns_loop(al_cdr(Tnames), Bad);
                false -> xat_check_type_ns_loop(al_cdr(Tnames), al_cons(D, Bad))
            end
    end.

%% Advance past ASCII spaces and tabs when scanning sibling tool files for top-level definitions.
xat_skip_sp(S, Idx, N) ->
    case (Idx >= N) of
        true -> Idx;
        false ->
            Cc = al_at(S, Idx),
            case ((Cc =:= 32) orelse (Cc =:= 9)) of
                true -> xat_skip_sp(S, al_wrap((Idx + 1)), N);
                false -> Idx
            end
    end.

%% Scan to the end of a symbol token in raw source text for fast tool-defun harvesting.
xat_scan_sym_end(S, Idx, N) ->
    case (Idx >= N) of
        true -> Idx;
        false ->
            Cc = al_at(S, Idx),
            case ((Cc =:= 32) orelse
                (Cc =:= 9) orelse
                (Cc =:= 10) orelse
                (Cc =:= 13) orelse
                (Cc =:= 40) orelse
                (Cc =:= 41)) of
                true -> Idx;
                false -> xat_scan_sym_end(S, al_wrap((Idx + 1)), N)
            end
    end.

%% Advance past whitespace and an optional `(` so generic `(def (name a) ...)` tool headers scan `name`.
xat_scan_def_name_start(S, Idx, N) ->
    I0 = xat_skip_sp(S, Idx, N),
    case ((I0 < N) andalso (al_at(S, I0) =:= 40)) of
        true -> xat_skip_sp(S, al_wrap((I0 + 1)), N);
        false -> I0
    end.

%% Record a definition at `(`, recognizing the same four literal heads in one scan.
xat_scan_def_at(Txt, Pos, N, Fname, SibMap) ->
    KwLen = case al_truthy(string_eq_at(Txt, Pos, "(def ")) of
        true -> 5;
        false -> case al_truthy(string_eq_at(Txt, Pos, "(defun ")) of
            true -> 7;
            false -> case al_truthy(string_eq_at(Txt, Pos, "(defun-local ")) of
                true -> 13;
                false -> case al_truthy(string_eq_at(Txt, Pos, "(def- ")) of
                    true -> 6;
                    false -> 0
                end
            end
        end
    end,
    case (KwLen =:= 0) of
        true -> SibMap;
        false ->
            St = xat_scan_def_name_start(Txt, al_wrap((Pos + KwLen)), N),
            En = xat_scan_sym_end(Txt, St, N),
            case (En > St) of
                true ->
                    Nm = string:lowercase(al_sub(Txt, St, En)),
                    case maps:is_key(Nm, SibMap) of
                        true -> SibMap;
                        false -> al_put(SibMap, Nm, Fname)
                    end;
                false -> SibMap
            end
    end.

%% Walk all newline-anchored definition candidates, preserving the first file for each name.
xat_scan_def_lines(Txt, Pos, N, Fname, SibMap) ->
    Hit = string_find(Txt, "\n(def", Pos),
    case (Hit < 0) of
        true -> SibMap;
        false ->
            Start = al_wrap((Hit + 1)),
            xat_scan_def_lines(Txt, Start, N, Fname, xat_scan_def_at(Txt, Start, N, Fname, SibMap))
    end.

%% Harvest definition names at byte zero and after newlines without rescanning for each head.
xat_scan_file_defuns(Txt, Fname, SibMap) ->
    N = al_len(Txt),
    xat_scan_def_lines(Txt, 0, N, Fname, xat_scan_def_at(Txt, 0, N, Fname, SibMap)).

%% Scan every `.aln` file of one tools directory into a map of tool defun names to detect collisions with `src/`.
% !caps: !fs-ro
xat_scan_siblings_loop(ParentDir, Files, SibMap, Fcnt) ->
    case (Files =:= nil orelse Files =:= []) of
        true -> {values, SibMap, Fcnt};
        false ->
            Fn = al_car(Files),
            case al_truthy(xat_endswith(Fn, ".aln")) of
                true ->
                    P = xat_path_join(ParentDir, Fn),
                    St = sys_stat(P),
                    case ((not (St =:= nil orelse St =:= [])) andalso al_null(al_nth(3, St))) of
                        true ->
                            M2 = xat_scan_file_defuns(read_file(P), Fn, SibMap),
                            xat_scan_siblings_loop(ParentDir, al_cdr(Files), M2, al_wrap((Fcnt + 1)));
                        false -> xat_scan_siblings_loop(ParentDir, al_cdr(Files), SibMap, Fcnt)
                    end;
                false -> xat_scan_siblings_loop(ParentDir, al_cdr(Files), SibMap, Fcnt)
            end
    end.

%% Fold xat-scan-siblings-loop over every `tools/<subdir>` shard directory (tools/cli holds the macOS compiler
%% entrypoint and tools/scripts holds standalone scripts, so both are skipped), so future tool shards are collision-checked.
% !caps: !fs-ro
xat_scan_tool_subdirs_loop(ToolsDir, Entries, SibMap, Fcnt) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> {values, SibMap, Fcnt};
        false ->
            E = al_car(Entries),
            P = xat_path_join(ToolsDir, E),
            St = case ((E =:= "cli") orelse (E =:= "scripts") orelse al_truthy(xat_startswith(E, "."))) of
                true -> nil;
                false -> sys_stat(P)
            end,
            case ((not (St =:= nil orelse St =:= [])) andalso al_truthy(al_nth(3, St))) of
                true ->
                    {values, M2, C2} = xat_scan_siblings_loop(P, sys_readdir(P), SibMap, Fcnt),
                    xat_scan_tool_subdirs_loop(ToolsDir, al_cdr(Entries), M2, C2);
                false -> xat_scan_tool_subdirs_loop(ToolsDir, al_cdr(Entries), SibMap, Fcnt)
            end
    end.

%% Report any compiler `src/` definition name that collides with a `tools/*.aln` definition.
xat_find_collisions_loop(Names, SibMap, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Names),
            case maps:is_key(D, SibMap) of
                true ->
                    xat_find_collisions_loop(
                        al_cdr(Names),
                        SibMap,
                        al_cons((D ++ "@" ++ maps:get(D, SibMap, nil)), Acc)
                    );
                false -> xat_find_collisions_loop(al_cdr(Names), SibMap, Acc)
            end
    end.

%% Embedded-stdlib parity: the xa-std-* names defined by src/xa_stdlib.aln must equal
%% those of the backtick-encoded chunks in src/xa_stdlib_embed.aln (xa-prep-embed-std
%% rejects the compiler's own source otherwise).
%% Recursively collect all string literals inside a parsed `xa-std-*-chunks` definition form.
xat_collect_strs(F, Acc) ->
    case is_list(F) of
        true -> al_cons(F, Acc);
        false -> case (is_list(F) andalso F =/= []) of
            true -> xat_collect_strs(al_cdr(F), xat_collect_strs(al_car(F), Acc));
            false -> Acc
        end
    end.

%% Collect, in source order, every top-level def form whose name starts with the given prefix (e.g. `xa-std-embedded-chunks`).
%% Lets `xa_stdlib_embed.aln` split its embedded chunks across multiple helper defs (`xa-std-embedded-chunks`,
%% `xa-std-embedded-chunks-a`, `xa-std-embedded-chunks-b`, etc.) without losing byte-parity in Phase 0.
xat_find_def_forms_by_prefix(Forms, Prefix, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            Hsym = case ((is_list(F) andalso F =/= []) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(F)) andalso
                al_truthy(xat_is_defun_head(al_car(F)))) of
                true -> xat_def_hdr_sym(al_nth(1, F));
                false -> nil
            end,
            Hit = case (not (Hsym =:= nil orelse Hsym =:= [])) of
                true ->
                    xat_startswith(al_str(Hsym), Prefix);
                false -> nil
            end,
            xat_find_def_forms_by_prefix(
                al_cdr(Forms),
                Prefix,
                case al_truthy(Hit) of
                    true -> al_cons(F, Acc);
                    false -> Acc
                end
            )
    end.

%% Fold `xat-collect-strs` over a list of def forms, preserving source order of the collected string literals.
xat_collect_strs_forms(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false -> xat_collect_strs_forms(al_cdr(Forms), xat_collect_strs(al_car(Forms), Acc))
    end.

%% Decode escaped parens in runs, allocating one substring per run rather than one per byte.
xat_decode_emb(S, I, N, Tick, Dollar, Acc) ->
    Hit = case (Tick < 0) of
        true -> Dollar;
        false -> case ((Dollar < 0) orelse (Tick < Dollar)) of
            true -> Tick;
            false -> Dollar
        end
    end,
    case (Hit < 0) of
        true -> bytes_concat(lists:reverse(al_cons(al_sub(S, I, N), Acc)));
        false ->
            Next = al_wrap((Hit + 1)),
            TickP = (Hit =:= Tick),
            Acc2 = [case al_truthy(TickP) of
    true -> "(";
    false -> ")"
end | al_cons(al_sub(S, I, Hit), Acc)],
            xat_decode_emb(
                S,
                Next,
                N,
                case al_truthy(TickP) of
                    true -> bytes_find_byte(S, Next, 96);
                    false -> Tick
                end,
                case al_truthy(TickP) of
                    true -> Dollar;
                    false -> bytes_find_byte(S, Next, 36)
                end,
                Acc2
            )
    end.

%% Extract all `xa-std-*` definition names from parsed stdlib forms.
xat_std_def_names(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(F)) andalso
                al_truthy(xat_is_defun_head(al_car(F)))) of
                true ->
                    Hsym = xat_def_hdr_sym(al_nth(1, F)),
                    case ((not (Hsym =:= nil orelse Hsym =:= [])) andalso
                        al_truthy(xat_startswith(al_str(Hsym), "xa-std-"))) of
                        true -> xat_std_def_names(al_cdr(Forms), al_cons(al_str(Hsym), Acc));
                        false -> xat_std_def_names(al_cdr(Forms), Acc)
                    end;
                false -> xat_std_def_names(al_cdr(Forms), Acc)
            end
    end.

%% Find the first name absent from the indexed side of the embedded-stdlib parity check.
% local
% -spec xat_first_missing(list(string()), #{string() => boolean()}) -> string() | nil.
xat_first_missing(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (not maps:is_key(al_car(Xs), Ys)) of
            true -> al_car(Xs);
            false -> xat_first_missing(al_cdr(Xs), Ys)
        end
    end.

%% Verify `src/xa_stdlib.aln` and the decoded chunks in `src/xa_stdlib_embed.aln` define the exact same `xa-std-*` set.
%% Accepts a single-def layout (`xa-std-embedded-chunks` / `xa-std-pvec-chunks`) or a multi-def split where
%% the chunk strings are spread across any set of defs whose names start with those prefixes.
% !caps: !fs-ro
xat_check_std_embed_parity(Dir) ->
    SrcForms = xa_std_parse_lisp(read_file(xat_path_join(Dir, "xa_stdlib.aln"))),
    EmbForms = xa_std_parse_lisp(read_file(xat_path_join(Dir, "xa_stdlib_embed.aln"))),
    C1s = xat_find_def_forms_by_prefix(EmbForms, "xa-std-embedded-chunks", nil),
    C2s = xat_find_def_forms_by_prefix(EmbForms, "xa-std-pvec-chunks", nil),
    case ((C1s =:= nil orelse C1s =:= []) orelse (C2s =:= nil orelse C2s =:= [])) of
        true -> "Phase 0 embedded-stdlib parity: chunk defs not found";
        false ->
            Raw = string_join(lists:reverse(xat_collect_strs_forms(C2s, xat_collect_strs_forms(C1s, nil))), ""),
            Dec = xat_decode_emb(Raw, 0, al_len(Raw), bytes_find_byte(Raw, 0, 96), bytes_find_byte(Raw, 0, 36), nil),
            En = xat_std_def_names(xa_std_parse_lisp(Dec), nil),
            Sn = xat_std_def_names(SrcForms, nil),
            M1 = xat_first_missing(En, xat_map_put_list(#{}, Sn)),
            M2 = case (M1 =:= nil orelse M1 =:= []) of
                true -> xat_first_missing(Sn, xat_map_put_list(#{}, En));
                false -> nil
            end,
            case al_truthy(M1) of
                true -> ("Phase 0 embedded-stdlib parity: " ++ M1 ++ " is in xa_stdlib_embed.aln but missing from xa_stdlib.aln");
                false -> case al_truthy(M2) of
                    true -> ("Phase 0 embedded-stdlib parity: " ++ M2 ++ " is in xa_stdlib.aln but missing from xa_stdlib_embed.aln");
                    false -> nil
                end
            end
    end.

%% Check whether assembled compiler forms contain any `defmacro` requiring pre-expansion before auditing.
xat_forms_has_defmacro(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            (string:lowercase(al_str(al_car(al_car(Forms)))) =:= "defmacro")) of
            true -> true;
            false -> xat_forms_has_defmacro(al_cdr(Forms))
        end
    end.

%% Verify every `defmacro` in the compiler source obeys the `xa-` namespace prefix.
xat_check_defmacro_ns(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            (string:lowercase(al_str(al_car(al_car(Forms)))) =:= "defmacro") andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            is_atom(al_car(al_cdr(al_car(Forms))))) of
            true -> Nm = string:lowercase(al_str(al_car(al_cdr(al_car(Forms))))),
            case al_truthy(xat_startswith(Nm, "xa-")) of
                true -> xat_check_defmacro_ns(al_cdr(Forms));
                false -> Nm
            end;
            false -> xat_check_defmacro_ns(al_cdr(Forms))
        end
    end.

%% Report whether any expected audit finding is absent from an issue list, so a selfcheck can demand several at once.
% local
xat_missing_any(Xs, Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case al_null(member(al_car(Names), Xs)) of
            true -> true;
            false -> xat_missing_any(Xs, al_cdr(Names))
        end
    end.

%% Collect a selfcheck fixture's def names (arity table discarded) for namespace and duplicate-name audits.
% local
xat_sc_names(Forms) ->
    {values, _Ar, Names} = xat_collect_arities_loop(Forms, #{}, nil, #{}),
    Names.

%% Statically audit a selfcheck fixture against its own arity table and return the issue list.
% local
xat_sc_audit(Forms) ->
    {values, Ar, _Names} = xat_collect_arities_loop(Forms, #{}, nil, #{}),
    xat_static_audit(Forms, Ar).

%% Parse a known-good auditor fixture and return `(values err arities names tnames)`, where err tags the first
%% false static, non-tail, or namespace finding (nil when the fixture audits clean).
% local
xat_sc_positive(Tag, Src) ->
    Forms = xa_std_parse_lisp(Src),
    Tnames = xat_collect_type_names_loop(Forms, nil),
    Tdecls = xat_map_put_list(#{}, Tnames),
    {values, Ar, Names} = xat_collect_arities_loop(Forms, #{}, nil, Tdecls),
    Iss = xat_static_audit(Forms, Ar),
    Tr = xat_audit_tail_rec(Forms),
    Ns = xat_append_list(xat_check_ns_loop(Names, nil), xat_check_type_ns_loop(Tnames, nil)),
    {values, case (not (Iss =:= nil orelse Iss =:= [])) of
    true -> (Tag ++ " static issues: " ++ string_join(Iss, ", "));
    false -> case (not (Tr =:= nil orelse Tr =:= [])) of
        true -> (Tag ++ " false non-tail: " ++ al_car(Tr));
        false -> case (not (Ns =:= nil orelse Ns =:= [])) of
            true -> (Tag ++ " false ns: " ++ al_car(Ns));
            false -> nil
        end
    end
end, Ar, Names, Tnames}.

%% Verify Phase 0 auditor handles Wave 1+2 syntax (generic defs, type aliases, generic structs, typed let/let*/lambda) while still catching real bugs.
xat_phase0_wave12_selfcheck() ->
    OkSrc = ("(type xa-Score i64)\n" ++ "(type (xa-Tbl v) (map str v))\n" ++ "(struct (xa-box a) (val a))\n" ++ "(struct xa-sbox (val xa-Score))\n" ++ "(struct xa-ubox (v !vec))\n" ++ "(def (xa-w2-id a) ((x a)) -> a x)\n" ++ "(def- (xa-w2-swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n" ++ "(def (xa-w2-mk a) ((x a)) -> (xa-box a) (make-xa-box x))\n" ++ "(def xa-w2-use ((xs (vec i64)) (u !vec)) -> i64\n" ++ "  (let (((v (!vec i64)) xs)\n" ++ "        ((sb xa-sbox) (make-xa-sbox 1))\n" ++ "        ((ub xa-ubox) (make-xa-ubox u))\n" ++ "        ((f (fn (i64) i64)) (lambda ((k i64)) -> i64 (+ k 1))))\n" ++ "    (let* (((n i64) (vec-len v))\n" ++ "           ((m (!map str i64)) (put (map) \"n\" (funcall f n))))\n" ++ "      (xa-w2-id (+ (xa-sbox-val sb) (+ (vec-len (xa-ubox-v ub)) (get m \"n\")))))))\n"),
    BadNsForms = xa_std_parse_lisp("(type BadAlias i64)\n(type (BadGen v) (map str v))\n(type make-xa-bad i64)\n(def (bad-fn a) ((x a)) -> a x)\n"),
    BadImpForms = xa_std_parse_lisp("(def xa-imp-p (x . y) x)\n(def xa-imp-l (x) (let ((a 1) . b) a))\n(def xa-imp-b (x) 1 . 2)\n"),
    Btr = xat_audit_tail_rec(xa_std_parse_lisp("(def (xa-bad-rec a) ((x a)) -> a (+ 1 (xa-bad-rec x)))\n")),
    Bns = xat_append_list(
        xat_check_ns_loop(xat_sc_names(BadNsForms), nil),
        xat_check_type_ns_loop(xat_collect_type_names_loop(BadNsForms, nil), nil)
    ),
    Bvar = xat_sc_audit(xa_std_parse_lisp("(type xa-Env (map str i64))\n(def (xa-bad-var a) ((x a)) -> a (xa-Env y))\n")),
    Blet = xat_sc_audit(xa_std_parse_lisp("(def xa-bad-let () (let (((123 i64) 1)) 1))\n(def xa-empty-let () (let))\n(def xa-nob-let () (let ((a 1))))\n")),
    Btp = xat_static_audit(
        xa_std_parse_lisp("(type (xa-dup-tp a a) (pair a a))\n(def (xa-bad-tp t) ((x i64)) x)\n"),
        #{}
    ),
    Bimp = xat_sc_audit(BadImpForms),
    BimpTr = xat_audit_tail_rec(BadImpForms),
    Bdup = xat_find_dup_names_loop(
        xat_sc_names(xa_std_parse_lisp("(def (xa-dup a) ((x a)) -> a x)\n(def xa-dup (x) x)\n")),
        #{},
        nil
    ),
    Bdupts = xat_find_dup_names_loop(
        xat_collect_type_names_loop(xa_std_parse_lisp("(type xa-ts i64)\n(struct xa-ts (a i64))\n"), nil),
        #{},
        nil
    ),
    ToolScan = xat_scan_file_defuns("(def (xa-coll a) ((x a)) -> a x)\n", "t.aln", #{}),
    {values, OkErr, _Ar, OkNames, OkTnames} = xat_sc_positive("positive", OkSrc),
    OkDup = xat_find_dup_names_loop(OkNames, #{}, nil),
    OkTdup = xat_find_dup_names_loop(OkTnames, #{}, nil),
    case al_truthy(OkErr) of
        true -> OkErr;
        false -> case (not (OkDup =:= nil orelse OkDup =:= [])) of
            true -> ("positive false dup: " ++ al_car(OkDup));
            false -> case (not (OkTdup =:= nil orelse OkTdup =:= [])) of
                true -> ("positive false type dup: " ++ al_car(OkTdup));
                false -> case al_null(member("xa-bad-rec", Btr)) of
                    true -> "missed non-tail self-rec in generic def";
                    false -> case al_truthy(xat_missing_any(Bns, ["bad-fn", "badalias", "badgen", "make-xa-bad"])) of
                        true -> "missed namespace violation on generic def or type alias";
                        false -> case al_truthy(xat_missing_any(Bvar, ["xa-bad-var:unknown:xa-env", "xa-bad-var:unbound:y"])) of
                            true -> "missed unknown type-alias call or unbound runtime var";
                            false -> case al_truthy(xat_missing_any(Blet, ["xa-bad-let:bad_let", "xa-empty-let:bad_let", "xa-nob-let:bad_let"])) of
                                true -> "missed malformed/empty let binding";
                                false -> case al_truthy(xat_missing_any(Btp, ["type:bad_decl", "def:bad_hdr"])) of
                                    true -> "missed duplicate/reserved type parameter";
                                    false -> case (al_truthy(xat_missing_any(Bimp, ["xa-imp-p:bad_params", "xa-imp-l:bad_let", "xa-imp-b:bad_body"])) orelse
                                        (not (BimpTr =:= nil orelse BimpTr =:= []))) of
                                        true -> "improper list audit mismatch";
                                        false -> case al_null(member("xa-dup", Bdup)) of
                                            true -> "missed duplicate def across generic/plain headers";
                                            false -> case al_null(member("xa-ts", Bdupts)) of
                                                true -> "missed type vs struct name collision";
                                                false -> case al_null(maps:is_key("xa-coll", ToolScan)) of
                                                    true -> "missed generic def in tools collision scanner";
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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

