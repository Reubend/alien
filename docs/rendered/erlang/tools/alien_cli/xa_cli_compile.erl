% [Alien pure view (erlang) | 148 fns, 0 structs | 60 effectful]
% effects: sys-exec=13
-module(alien_mod).
-export([xac_input_flags/1, xac_build_summary/4, xac_emit_build_ok/5, xac_build_staging_dir/1, xac_finish_build/6, xac_emit_build_fail/6, xac_build_xao/6, xac_air_full_prof_args/1, xac_air_dbg_args/2, xac_debug_info_err/1, xac_debug_bad_map/1, xac_o0_conflict_err/1, xac_o0_mode_err/1, xac_debug_info_mode_err/1, xac_debug_maps/2, xac_abs_paths/3, xac_debug_import_paths/3, xac_debug_pair_paths/4, xac_str_insert/2, xac_str_lt_p/3, xac_debug_rt_names/3, xac_debug_rt_sources/3, xac_lisp_str_list/2, xac_debug_parts/2, xac_lisp_pair_list/2, xac_debug_spec/2, xac_debug_obj_flags/2, xac_debug_map_strs/2, xac_debug_push_each/3, xac_acr_opts_entry_p/1, xac_acr_opts_args/1, xac_run_elf_compile/3, xac_patch_elf_gc_size/2, xac_patch_elf_max_heap/2, xac_build_elf_as/6, xac_build_elf/5, xac_fast_eligible_p/1, xac_current_dir/0, xac_caller_path/2, xac_try_build_fast/3, xac_resolve_ext_bin/1, xac_run_built/5, xac_acr_obj_target_p/1, xac_acr_obj_kind/1, xac_apple_acr_obj_argv/3, xac_obj_compile_argv/3, xac_stock_obj_compile_argv/3, xac_prefix_link_args_loop/3, xac_find_host_bin/1, xac_android_clang_name/1, xac_ndk_env_probe/2, xac_find_android_clang/1, xac_find_win_linker/0, xac_llvm_ar_path_p/1, xac_find_apple_ar/0, xac_link_mode/1, xac_argv_quote_loop/2, xac_argv_to_cmdline/1, xac_preflight_link_tool/1, xac_wrap_link_args_loop/4, xac_build_win_link_argv/4, xac_build_host_link_argv/4, xac_link_soname/1, xac_soname_err/1, xac_staged_obj_name/1, xac_echo_cross_link_cmd/2, xac_do_compile_obj/3, xac_do_compile_with/4, xac_cleanup_opt_pair/1, xac_run_egraph_opt/3, xac_run_lean_on/5, xac_do_lean/3, xac_run_render_on/5, xac_do_render/3, xac_path_not_regular_p/1, xac_replace_all_loop/5, xac_replace_all/3, xac_do_fmt/3, xac_ensure_bundle_cached/2]).

%% Build the compiler CLI input flags for either --aln-manifest or --aln-file-arg.
% -spec xac_input_flags(xac_opts()) -> xac_strlist().
xac_input_flags(Opts) ->
    Man = maps:get("manifest", Opts, nil),
    case (not (Man =:= nil orelse Man =:= [])) of
        true -> ["--aln-manifest", Man];
        false -> ["--aln-file-arg", maps:get("file", Opts, nil)]
    end.

%% Print the human-readable build summary line using a precomputed byte size when >= 0 to avoid re-statting output.
% local
% !caps: (!io !fs-ro !try)
% -spec xac_build_summary_sized(xac_opts(), string(), string(), integer(), integer()) -> any().
xac_build_summary_sized(Opts, BinPath, Backend, T0, KnownSz) ->
    T1 = sys_time_ns(),
    Sz = case (KnownSz >= 0) of
        true -> KnownSz;
        false -> xac_file_size(BinPath)
    end,
    Ms = xac_format_ms((T1 - T0)),
    Desc = case al_truthy(xac_non_x64_target_p(Opts)) of
        true -> ("target=" ++ maps:get("target", Opts, nil));
        false -> ("backend=" ++ Backend)
    end,
    print(("Built " ++ BinPath ++ " (" ++ al_str(Sz) ++ " B, " ++ Desc ++ ") in " ++ Ms ++ " ms")).

%% Print the human-readable build summary line with output size, backend/target, and elapsed ms.
% !caps: (!io !fs-ro !try)
% -spec xac_build_summary(xac_opts(), string(), string(), integer()) -> any().
xac_build_summary(Opts, BinPath, Backend, T0) ->
    xac_build_summary_sized(Opts, BinPath, Backend, T0, -1).

%% Emit compile-stage success output as single-line JSON or stderr diagnostics plus build summary, reusing known-sz when >= 0.
% local
% !caps: (!io !fs !try)
% -spec xac_emit_build_ok_sized(xac_opts(), string(), string(), string(), integer(), integer()) -> any().
xac_emit_build_ok_sized(Opts, BinPath, Backend, Err, T0, KnownSz) ->
    case al_truthy(maps:get("json", Opts, nil)) of
        true ->
            T1 = sys_time_ns(),
            Sz = case (KnownSz >= 0) of
                true -> KnownSz;
                false -> xac_file_size(BinPath)
            end,
            Ms = xac_format_ms((T1 - T0)),
            TgtJson = case al_truthy(xac_non_x64_target_p(Opts)) of
                true -> (",\"target\":" ++ xac_json_str(maps:get("target", Opts, nil)));
                false -> ""
            end,
            Wjson = maps:get("warn-json", Opts, nil),
            WarnFld = case is_list(Wjson) of
                true -> (",\"warnings\":" ++ Wjson);
                false -> ""
            end,
            print(
                bytes_concat(
                    [
                        "{\"ok\":true,\"stage\":\"compile\",\"bin\":",
                        xac_json_str(BinPath),
                        ",\"bytes\":",
                        al_str(Sz),
                        ",\"backend\":",
                        xac_json_str(Backend),
                        TgtJson,
                        WarnFld,
                        ",\"ms\":",
                        Ms,
                        "}"
                    ]
                )
            );
        false ->
            xac_write_stderr(Err),
            xac_build_summary_sized(Opts, BinPath, Backend, T0, KnownSz)
    end.

%% Emit compile-stage success output as single-line JSON or stderr diagnostics plus a build summary.
% !caps: (!io !fs !try)
% -spec xac_emit_build_ok(xac_opts(), string(), string(), string(), integer()) -> any().
xac_emit_build_ok(Opts, BinPath, Backend, Err, T0) ->
    xac_emit_build_ok_sized(Opts, BinPath, Backend, Err, T0, -1).

%% Build next to the destination so publication is a same-filesystem rename.
% !caps: (!fs-ro !exec !try)
% -spec xac_build_staging_dir(any()) -> xac_result(string()).
xac_build_staging_dir(Destination) ->
    case (Destination =:= nil orelse Destination =:= []) of
        true -> xac_mktemp_dir("xa_cli_bin");
        false ->
            Template = xac_path_join(xac_dirname(Destination), ".alien-build.XXXXXX"),
            Ex = sys_exec(["mktemp", "-d", "--", Template], ""),
            Out = al_car(al_cdr(Ex)),
            case ((al_car(Ex) =:= 0) andalso (al_len(Out) > 1)) of
                true -> al_cons(true, al_sub(Out, 0, al_wrap((al_len(Out) - 1))));
                false -> al_cons(nil, "failed to create private staging directory next to output")
            end
    end.

%% Atomically rename a staged binary into the requested --bin destination and emit build success output with known byte size.
% local
% !caps: (!io !fs !try)
% -spec xac_finish_build_sized(xac_opts(), string(), string(), string(), integer(), boolean(), integer()) -> integer().
xac_finish_build_sized(Opts, Staged, Backend, Err, T0, EmitOk, KnownSz) ->
    Destination = maps:get("bin", Opts, nil),
    case (al_truthy(Destination) andalso (not al_truthy(sys_rename(Staged, Destination)))) of
        true -> xac_err_opts(Opts, "compile", ("could not publish output: " ++ Destination), 1, T0);
        false ->
            case al_truthy(EmitOk) of
                true ->
                    xac_emit_build_ok_sized(
                        Opts,
                        case Destination of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Staged end,
                        Backend,
                        Err,
                        T0,
                        KnownSz
                    );
                false -> nil
            end,
            0
    end.

%% Atomically rename a staged binary into the requested --bin destination and emit build success output.
% !caps: (!io !fs !try)
% -spec xac_finish_build(xac_opts(), string(), string(), string(), integer(), boolean()) -> integer().
xac_finish_build(Opts, Staged, Backend, Err, T0, EmitOk) ->
    xac_finish_build_sized(Opts, Staged, Backend, Err, T0, EmitOk, -1).

%% True when rich diagnostic snippets/carets are disabled via `--diag-format=plain` or `ALIEN_DIAG_PLAIN=1`.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_diag_plain_p(xac_opts()) -> boolean().
xac_diag_plain_p(Opts) ->
    ((maps:get("diag-format", Opts, nil) =:= "plain") orelse
        (xac_getenv("ALIEN_DIAG_PLAIN") =:= "1")).

%% Tail-recursive helper repeating single-char string `ch` `n` times.
% local
% -spec xac_diag_rep_loop(string(), integer(), xac_strlist()) -> string().
xac_diag_rep_loop(Ch, N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> xac_diag_rep_loop(Ch, al_wrap((N - 1)), al_cons(Ch, Acc))
    end.

%% Repeat a single-char string `ch` `n` times (clamped to `0..256`).
% local
% -spec xac_diag_rep(string(), integer()) -> string().
xac_diag_rep(Ch, N) ->
    C = case (N < 0) of
        true -> 0;
        false -> case (N > 256) of
            true -> 256;
            false -> N
        end
    end,
    xac_diag_rep_loop(Ch, C, nil).

%% True for ASCII bytes that belong to a Lisp symbol token.
% local
% -spec xac_diag_sym_ch_p(integer()) -> boolean().
xac_diag_sym_ch_p(C) ->
    ((C > 32) andalso
        (C < 127) andalso
        (not (C =:= 40)) andalso
        (not (C =:= 41)) andalso
        (not (C =:= 91)) andalso
        (not (C =:= 93)) andalso
        (not (C =:= 34)) andalso
        (not (C =:= 39)) andalso
        (not (C =:= 59)) andalso
        (not (C =:= 44)) andalso
        (not (C =:= 96))).

%% Extract 1-based line `target` from `text` (stripping trailing `\r`), or nil when out of range.
% local
% -spec xac_diag_line_loop(string(), integer(), integer(), integer(), integer()) -> any().
xac_diag_line_loop(Text, I, N, Cur, Target) ->
    case (I > N) of
        true -> nil;
        false ->
            Nl = string_find(Text, "\n", I),
            End = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            case (Cur =:= Target) of
                true -> E2 = case ((End > I) andalso (al_at(Text, al_wrap((End - 1))) =:= 13)) of
                    true -> al_wrap((End - 1));
                    false -> End
                end,
                al_sub(Text, I, E2);
                false -> case (Nl < 0) of
                    true -> nil;
                    false -> xac_diag_line_loop(Text, al_wrap((Nl + 1)), N, al_wrap((Cur + 1)), Target)
                end
            end
    end.

%% First non-space/tab byte offset in `s` (or `len(s)` if blank).
% local
% -spec xac_diag_first_nonws(string(), integer(), integer()) -> integer().
xac_diag_first_nonws(S, I, N) ->
    case ((I >= N) orelse ((not (al_at(S, I) =:= 32)) andalso (not (al_at(S, I) =:= 9)))) of
        true -> I;
        false -> xac_diag_first_nonws(S, al_wrap((I + 1)), N)
    end.

%% Format a source-line snippet and caret underline block for `<file>:<lineno>[:<col>]`.
% local
% -spec xac_diag_render_span(string(), integer(), integer(), integer(), string()) -> string().
xac_diag_render_span(File, Lineno, Col, Tlen, LineText) ->
    Lnum = al_str(Lineno),
    Pad = xac_diag_rep(" ", al_len(Lnum)),
    Ln = al_len(LineText),
    C0 = case (Col > 0) of
        true -> al_wrap((Col - 1));
        false -> xac_diag_first_nonws(LineText, 0, Ln)
    end,
    C1 = case (C0 > Ln) of
        true -> Ln;
        false -> C0
    end,
    W0 = case (Tlen > 0) of
        true -> Tlen;
        false -> al_wrap((Ln - C1))
    end,
    W = case (W0 < 1) of
        true -> 1;
        false -> case (W0 > 64) of
            true -> 64;
            false -> W0
        end
    end,
    Loc = case (Col > 0) of
        true -> (File ++ ":" ++ Lnum ++ ":" ++ al_str(Col));
        false -> (File ++ ":" ++ Lnum)
    end,
    ("  --> " ++ Loc ++ "\n" ++ "  " ++ Lnum ++ " | " ++ LineText ++ "\n" ++ "  " ++ Pad ++ " | " ++ xac_diag_rep(" ", C1) ++ xac_diag_rep("^", W) ++ "\n").

%% Walk backwards from `i` to find the start of a file path token in an error message.
% local
% -spec xac_diag_path_start(string(), integer()) -> integer().
xac_diag_path_start(S, I) ->
    case (I =< 0) of
        true -> 0;
        false ->
            C = al_at(S, al_wrap((I - 1))),
            case ((C =< 32) orelse
                (C =:= 34) orelse
                (C =:= 39) orelse
                (C =:= 40) orelse
                (C =:= 41) orelse
                (C =:= 91)) of
                true -> I;
                false -> xac_diag_path_start(S, al_wrap((I - 1)))
            end
    end.

%% Scan decimal digits starting at `i` in `s`, returning `(cons value next-idx)` or `nil`.
% local
% -spec xac_diag_scan_digits(string(), integer(), integer(), integer(), integer()) -> any().
xac_diag_scan_digits(S, I, N, Acc, Cnt) ->
    case ((I < N) andalso (al_at(S, I) >= 48) andalso (al_at(S, I) =< 57) andalso (Cnt < 9)) of
        true -> xac_diag_scan_digits(
            S,
            al_wrap((I + 1)),
            N,
            al_wrap((al_wrap((Acc * 10)) + al_wrap((al_at(S, I) - 48)))),
            al_wrap((Cnt + 1))
        );
        false -> case (Cnt > 0) of
            true -> al_cons(Acc, I);
            false -> nil
        end
    end.

%% Parse the first `<path>.aln:<line>[:<col>]` span from `err`, returning `(vec path line col)` or `nil`.
% local
% -spec xac_diag_parse_span(string(), integer()) -> any().
xac_diag_parse_span(Err, From) ->
    Hit = string_find(Err, ".aln:", From),
    case (Hit < 0) of
        true -> nil;
        false ->
            N = al_len(Err),
            D1 = xac_diag_scan_digits(Err, al_wrap((Hit + 5)), N, 0, 0),
            case (D1 =:= nil orelse D1 =:= []) of
                true -> xac_diag_parse_span(Err, al_wrap((Hit + 5)));
                false ->
                    Ps = xac_diag_path_start(Err, Hit),
                    Path = al_sub(Err, Ps, al_wrap((Hit + 4))),
                    Line = al_car(D1),
                    P2 = al_cdr(D1),
                    D2 = case ((P2 < N) andalso (al_at(Err, P2) =:= 58)) of
                        true -> xac_diag_scan_digits(Err, al_wrap((P2 + 1)), N, 0, 0);
                        false -> nil
                    end,
                    Col = case (D2 =:= nil orelse D2 =:= []) of
                        true -> 0;
                        false -> al_car(D2)
                    end,
                    case (Line > 0) of
                        true -> al_vec([Path, Line, Col]);
                        false -> xac_diag_parse_span(Err, al_wrap((Hit + 5)))
                    end
            end
    end.

%% Skip a string literal starting at `i` (just after opening `"`) and return `(cons next-i next-line)`.
% local
% -spec xac_diag_skip_str(string(), integer(), integer(), integer()) -> any().
xac_diag_skip_str(S, I, N, Ln) ->
    case (I >= N) of
        true -> al_cons(I, Ln);
        false -> case (al_at(S, I) =:= 92) of
            true -> Nl = case ((al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 10)) of
                true -> al_wrap((Ln + 1));
                false -> Ln
            end,
            xac_diag_skip_str(S, al_wrap((I + 2)), N, Nl);
            false -> case (al_at(S, I) =:= 34) of
                true -> al_cons(al_wrap((I + 1)), Ln);
                false -> case (al_at(S, I) =:= 10) of
                    true -> xac_diag_skip_str(S, al_wrap((I + 1)), N, al_wrap((Ln + 1)));
                    false -> xac_diag_skip_str(S, al_wrap((I + 1)), N, Ln)
                end
            end
        end
    end.

%% Find the end of a symbol token starting at `i` in `s`.
% local
% -spec xac_diag_sym_end(string(), integer(), integer()) -> integer().
xac_diag_sym_end(S, I, N) ->
    case ((I < N) andalso al_truthy(xac_diag_sym_ch_p(al_at(S, I)))) of
        true -> xac_diag_sym_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Find the first occurrence of standalone symbol `sym` in `text` (skipping comments/strings; optionally only after `(`).
% local
% -spec xac_diag_find_tok(string(), integer(), integer(), integer(), integer(), string(), boolean(), boolean()) -> any().
xac_diag_find_tok(Text, I, N, Ln, Lstart, Sym, CallOnly, PrevLp) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(Text, I),
            case (C =:= 10) of
                true -> xac_diag_find_tok(
                    Text,
                    al_wrap((I + 1)),
                    N,
                    al_wrap((Ln + 1)),
                    al_wrap((I + 1)),
                    Sym,
                    CallOnly,
                    nil
                );
                false -> case (C =:= 59) of
                    true -> Nl = string_find(Text, "\n", I),
                    case (Nl < 0) of
                        true -> nil;
                        false ->
                            xac_diag_find_tok(
                                Text,
                                al_wrap((Nl + 1)),
                                N,
                                al_wrap((Ln + 1)),
                                al_wrap((Nl + 1)),
                                Sym,
                                CallOnly,
                                nil
                            )
                    end;
                    false -> case (C =:= 34) of
                        true -> Sr = xac_diag_skip_str(Text, al_wrap((I + 1)), N, Ln),
                        xac_diag_find_tok(
                            Text,
                            al_car(Sr),
                            N,
                            al_cdr(Sr),
                            case (al_cdr(Sr) =:= Ln) of
                                true -> Lstart;
                                false -> al_car(Sr)
                            end,
                            Sym,
                            CallOnly,
                            nil
                        );
                        false -> case (C =:= 40) of
                            true -> xac_diag_find_tok(Text, al_wrap((I + 1)), N, Ln, Lstart, Sym, CallOnly, true);
                            false -> case al_truthy(xac_diag_sym_ch_p(C)) of
                                true -> E = xac_diag_sym_end(Text, I, N),
                                Tok = al_sub(Text, I, E),
                                case ((Tok =:= Sym) andalso ((not al_truthy(CallOnly)) orelse al_truthy(PrevLp))) of
                                    true -> al_vec([Ln, al_wrap((al_wrap((I - Lstart)) + 1)), al_len(Sym)]);
                                    false -> xac_diag_find_tok(Text, E, N, Ln, Lstart, Sym, CallOnly, nil)
                                end;
                                false -> case ((C =:= 32) orelse (C =:= 9) orelse (C =:= 13)) of
                                    true -> xac_diag_find_tok(Text, al_wrap((I + 1)), N, Ln, Lstart, Sym, CallOnly, PrevLp);
                                    false -> xac_diag_find_tok(Text, al_wrap((I + 1)), N, Ln, Lstart, Sym, CallOnly, nil)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Advance `(i, j)` past matching bytes of `a` and `b` for CLI bounded edit distance.
% local
% -spec xac_diag_skip_eq(string(), integer(), integer(), string(), integer(), integer()) -> any().
xac_diag_skip_eq(A, I, Na, B, J, Nb) ->
    case ((I < Na) andalso (J < Nb) andalso (al_at(A, I) =:= al_at(B, J))) of
        true -> xac_diag_skip_eq(A, al_wrap((I + 1)), Na, B, al_wrap((J + 1)), Nb);
        false -> al_cons(I, J)
    end.

%% Tail-recursive bounded Damerau-Levenshtein distance (`<= lim`, `lim <= 2`) for CLI typo hints.
% local
% -spec xac_diag_ed2_loop(any(), string(), integer(), string(), integer(), integer(), integer()) -> integer().
xac_diag_ed2_loop(Stk, A, Na, B, Nb, Lim, Best) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (Best =:= 0)) of
        true -> Best;
        false ->
            It = al_car(Stk),
            Rest = al_cdr(Stk),
            Used = al_at(It, 2),
            case (Used >= Best) of
                true -> xac_diag_ed2_loop(Rest, A, Na, B, Nb, Lim, Best);
                false ->
                    Ij = xac_diag_skip_eq(A, al_at(It, 0), Na, B, al_at(It, 1), Nb),
                    I = al_car(Ij),
                    J = al_cdr(Ij),
                    case ((I =:= Na) andalso (J =:= Nb)) of
                        true -> xac_diag_ed2_loop(
                            Rest,
                            A,
                            Na,
                            B,
                            Nb,
                            Lim,
                            case (Used < Best) of
                                true -> Used;
                                false -> Best
                            end
                        );
                        false -> case (al_wrap((Used + 1)) >= Best) of
                            true -> xac_diag_ed2_loop(Rest, A, Na, B, Nb, Lim, Best);
                            false -> U1 = al_wrap((Used + 1)),
                            S1 = case ((I < Na) andalso (J < Nb)) of
                                true -> al_cons(al_vec([al_wrap((I + 1)), al_wrap((J + 1)), U1]), Rest);
                                false -> Rest
                            end,
                            S2 = case (I < Na) of
                                true -> al_cons(al_vec([al_wrap((I + 1)), J, U1]), S1);
                                false -> S1
                            end,
                            S3 = case (J < Nb) of
                                true -> al_cons(al_vec([I, al_wrap((J + 1)), U1]), S2);
                                false -> S2
                            end,
                            S4 = case ((al_wrap((I + 1)) < Na) andalso
                                (al_wrap((J + 1)) < Nb) andalso
                                (al_at(A, I) =:= al_at(B, al_wrap((J + 1)))) andalso
                                (al_at(A, al_wrap((I + 1))) =:= al_at(B, J))) of
                                true -> al_cons(al_vec([al_wrap((I + 2)), al_wrap((J + 2)), U1]), S3);
                                false -> S3
                            end,
                            xac_diag_ed2_loop(S4, A, Na, B, Nb, Lim, Best)
                        end
                    end
            end
    end.

%% Lexicographical byte comparison `a < b` for deterministic CLI suggestion tie-breaking.
% local
% -spec xac_diag_str_lt(string(), string(), integer(), integer(), integer()) -> boolean().
xac_diag_str_lt(A, B, I, Na, Nb) ->
    case ((I >= Na) andalso (I >= Nb)) of
        true -> nil;
        false -> case (I >= Na) of
            true -> true;
            false -> case (I >= Nb) of
                true -> nil;
                false -> case (al_at(A, I) < al_at(B, I)) of
                    true -> true;
                    false -> case (al_at(A, I) > al_at(B, I)) of
                        true -> nil;
                        false -> xac_diag_str_lt(A, B, al_wrap((I + 1)), Na, Nb)
                    end
                end
            end
        end
    end.

%% True when `s` is an internal compiler-generated symbol that should never be suggested.
% local
% -spec xac_diag_internal_sym_p(string()) -> boolean().
xac_diag_internal_sym_p(S) ->
    case (al_len(S) =:= 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (al_len(S) >= 5) of true -> string_eq_at(S, 0, "__xa_"); false -> nil end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case case (al_len(S) >= 6) of true -> string_eq_at(S, 0, "__xam_"); false -> nil end of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (al_len(S) >= 5) of true -> string_eq_at(S, 0, "__mg_"); false -> nil end
                    end
            end
    end.

%% Scan `text` for the closest distinct symbol to `sym` within edit distance `<= lim`, returning `(cons best-d best-s)`.
% local
% -spec xac_diag_suggest_in_src(string(), integer(), integer(), string(), integer(), integer(), any()) -> any().
xac_diag_suggest_in_src(Text, I, N, Sym, Lim, BestD, BestS) ->
    case (I >= N) of
        true -> al_cons(BestD, BestS);
        false ->
            C = al_at(Text, I),
            case (C =:= 59) of
                true -> Nl = string_find(Text, "\n", I),
                case (Nl < 0) of
                    true -> al_cons(BestD, BestS);
                    false -> xac_diag_suggest_in_src(Text, al_wrap((Nl + 1)), N, Sym, Lim, BestD, BestS)
                end;
                false -> case (C =:= 34) of
                    true -> Sr = xac_diag_skip_str(Text, al_wrap((I + 1)), N, 1),
                    xac_diag_suggest_in_src(Text, al_car(Sr), N, Sym, Lim, BestD, BestS);
                    false -> case al_truthy(xac_diag_sym_ch_p(C)) of
                        true -> E = xac_diag_sym_end(Text, I, N),
                        Tok = al_sub(Text, I, E),
                        Na = al_len(Sym),
                        Nb = al_len(Tok),
                        Df = case (Na >= Nb) of
                            true -> al_wrap((Na - Nb));
                            false -> al_wrap((Nb - Na))
                        end,
                        case ((Tok =:= Sym) orelse
                            (Df > Lim) orelse
                            al_truthy(xac_diag_internal_sym_p(Tok)) orelse
                            ((Nb >= 1) andalso (al_at(Tok, 0) >= 48) andalso (al_at(Tok, 0) =< 57))) of
                            true -> xac_diag_suggest_in_src(Text, E, N, Sym, Lim, BestD, BestS);
                            false ->
                                D = xac_diag_ed2_loop([al_vec([0, 0, 0])], Sym, Na, Tok, Nb, Lim, al_wrap((Lim + 1))),
                                case ((D =< Lim) andalso
                                    ((D < BestD) orelse
                                        ((D =:= BestD) andalso
                                            ((BestS =:= nil orelse BestS =:= []) orelse
                                                al_truthy(xac_diag_str_lt(Tok, BestS, 0, Nb, al_len(BestS))))))) of
                                    true -> xac_diag_suggest_in_src(Text, E, N, Sym, Lim, D, Tok);
                                    false -> xac_diag_suggest_in_src(Text, E, N, Sym, Lim, BestD, BestS)
                                end
                        end;
                        false -> xac_diag_suggest_in_src(Text, al_wrap((I + 1)), N, Sym, Lim, BestD, BestS)
                    end
                end
            end
    end.

%% Scan a candidate list for the closest distinct symbol to `sym` within edit distance `<= lim`.
% local
% -spec xac_diag_best_in_list(string(), xac_strlist(), integer(), integer(), any()) -> any().
xac_diag_best_in_list(Sym, Cands, Lim, BestD, BestS) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> al_cons(BestD, BestS);
        false ->
            C = al_car(Cands),
            Na = al_len(Sym),
            Nb = al_len(C),
            Df = case (Na >= Nb) of
                true -> al_wrap((Na - Nb));
                false -> al_wrap((Nb - Na))
            end,
            case ((C =:= Sym) orelse (Df > Lim) orelse al_truthy(xac_diag_internal_sym_p(C))) of
                true -> xac_diag_best_in_list(Sym, al_cdr(Cands), Lim, BestD, BestS);
                false ->
                    D = xac_diag_ed2_loop([al_vec([0, 0, 0])], Sym, Na, C, Nb, Lim, al_wrap((Lim + 1))),
                    case ((D =< Lim) andalso
                        ((D < BestD) orelse
                            ((D =:= BestD) andalso
                                ((BestS =:= nil orelse BestS =:= []) orelse
                                    al_truthy(xac_diag_str_lt(C, BestS, 0, Nb, al_len(BestS))))))) of
                        true -> xac_diag_best_in_list(Sym, al_cdr(Cands), Lim, D, C);
                        false -> xac_diag_best_in_list(Sym, al_cdr(Cands), Lim, BestD, BestS)
                    end
            end
    end.

%% Collect `<sname>-<field>` accessor names from a `struct`/`defstruct` field list.
% local
% -spec xac_diag_struct_fields(string(), any(), xac_strlist()) -> xac_strlist().
xac_diag_struct_fields(Sname, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Fields),
            Fn = case (is_atom(F) andalso (not (F =:= nil orelse F =:= []))) of
                true -> string:lowercase(al_str(F));
                false -> case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                    true -> string:lowercase(al_str(al_car(F)));
                    false -> nil
                end
            end,
            xac_diag_struct_fields(
                Sname,
                al_cdr(Fields),
                case al_truthy(Fn) of
                    true -> al_cons((Sname ++ "-" ++ Fn), Acc);
                    false -> Acc
                end
            )
    end.

%% Collect generated `make-<S>`, `<S>?`, and `<S>-<field>` names from top-level `struct`/`defstruct` forms.
% local
% -spec xac_diag_struct_cands_loop(any(), xac_strlist()) -> xac_strlist().
xac_diag_struct_cands_loop(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            H = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            case (((H =:= "struct") orelse (H =:= "defstruct")) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (not al_null(al_car(al_cdr(F))))) of
                true ->
                    Sn = string:lowercase(al_str(al_car(al_cdr(F)))),
                    _Th1 = [("make-" ++ Sn) | al_cons((Sn ++ "?"), Acc)],
                    _Th2 = xac_diag_struct_fields(Sn, al_cdr(al_cdr(F)), _Th1),
                    xac_diag_struct_cands_loop(al_cdr(Forms), _Th2);
                false -> xac_diag_struct_cands_loop(al_cdr(Forms), Acc)
            end
    end.

%% Best-effort parse of `src` to collect generated struct accessor candidates (returns nil on parse errors).
% local
% !caps: !try
% -spec xac_diag_struct_cands(string()) -> xac_strlist().
xac_diag_struct_cands(Src) ->
    Tr = al_try(fun() -> parse_lisp(Src) end),
    case (al_at(Tr, 0) =:= ok) of
        true -> xac_diag_struct_cands_loop(al_at(Tr, 1), nil);
        false -> nil
    end.

%% Choose the closest "did you mean" candidate for `sym`: prefer user-defined / in-file symbols and struct
%% accessors over builtins, require edit distance `<= 1` for length `<= 3`, and skip short builtin false positives.
% local
% !caps: !try
% -spec xac_diag_suggest(string(), string()) -> any().
xac_diag_suggest(Src, Sym) ->
    N = al_len(Sym),
    Lim = case (N =< 3) of
        true -> 1;
        false -> 2
    end,
    R1 = xac_diag_suggest_in_src(Src, 0, al_len(Src), Sym, Lim, 3, nil),
    R2 = xac_diag_best_in_list(Sym, xac_diag_struct_cands(Src), Lim, al_car(R1), al_cdr(R1)),
    case (not al_null(al_cdr(R2))) of
        true -> al_cdr(R2);
        false -> case (N < 3) of
            true -> nil;
            false -> al_cdr(xac_diag_best_in_list(
    Sym,
    [
        "let",
        "let*",
        "cond",
        "case",
        "progn",
        "lambda",
        "list",
        "vec",
        "map",
        "cat",
        "str",
        "len",
        "put",
        "get",
        "has",
        "del",
        "sub",
        "car",
        "cdr",
        "cons",
        "null",
        "not",
        "and",
        "equal",
        "print",
        "println",
        "error",
        "append",
        "reverse",
        "nth",
        "vec-len",
        "vec-ref",
        "map-get",
        "map-put",
        "string-append",
        "string-find"
    ],
    Lim,
    3,
    nil
))
        end
    end.

%% Extract the symbol token immediately following `needle` in `err`, or nil when absent.
% local
% -spec xac_diag_ident_after(string(), string()) -> any().
xac_diag_ident_after(Err, Needle) ->
    P = string_find(Err, Needle, 0),
    case (P < 0) of
        true -> nil;
        false ->
            S0 = al_wrap((P + al_len(Needle))),
            E = xac_diag_sym_end(Err, S0, al_len(Err)),
            case (E > S0) of
                true -> al_sub(Err, S0, E);
                false -> nil
            end
    end.

%% Stat first and safely read a small regular source file (<= 2 MiB) for diagnostic snippet rendering, or nil.
% local
% !caps: (!fs-ro !try)
% -spec xac_diag_read_src(any()) -> any().
xac_diag_read_src(Path) ->
    case ((Path =:= nil orelse Path =:= []) orelse (not is_list(Path))) of
        true -> nil;
        false ->
            St = xac_try_stat(Path),
            case ((St =:= nil orelse St =:= []) orelse
                al_truthy(al_nth(3, St)) orelse
                (not ((al_nth(2, St) band 61440) =:= 32768)) orelse
                (al_car(St) < 0) orelse
                (al_car(St) > 2097152)) of
                true -> nil;
                false ->
                    Tr = al_try(fun() -> read_file(Path) end),
                    case ((al_at(Tr, 0) =:= ok) andalso is_list(al_at(Tr, 1)) andalso (al_len(al_at(Tr, 1)) =< 2097152)) of
                        true -> al_at(Tr, 1);
                        false -> nil
                    end
            end
    end.

%% True when `p` looks like an internal CLI temp/staged/bundled/macro-expanded source file.
% local
% -spec xac_diag_temp_path_p(string()) -> boolean().
xac_diag_temp_path_p(P) ->
    ((string_find(P, "/.alien-build.", 0) >= 0) orelse
        (string_find(P, "/xa_mac_", 0) >= 0) orelse
        (string_find(P, "/xa_bundle_", 0) >= 0) orelse
        (string_find(P, "/xa_src_", 0) >= 0)).

%% True when span path `sp-path` refers to the user's original source file (never a synthetic temp file).
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_diag_span_user_p(string(), any()) -> boolean().
xac_diag_span_user_p(SpPath, UserFp) ->
    case al_truthy(xac_diag_temp_path_p(SpPath)) of
        true -> nil;
        false -> case ((UserFp =:= nil orelse UserFp =:= []) orelse (not is_list(UserFp))) of
            true -> true;
            false -> case (SpPath =:= UserFp) of
                true -> true;
                false -> R1 = xac_realpath(SpPath),
                R2 = xac_realpath(UserFp),
                (is_list(R1) andalso is_list(R2) andalso (R1 =:= R2))
            end
        end
    end.

%% Render caret snippet and optional "did you mean" hint by searching the user's original source file `fp`.
% local
% !caps: (!fs-ro !try)
% -spec xac_enrich_diag_from_user(any(), string(), string()) -> string().
xac_enrich_diag_from_user(Fp, Base, Err) ->
    Src = xac_diag_read_src(Fp),
    case ((Src =:= nil orelse Src =:= []) orelse
        (not is_list(Fp)) orelse
        al_truthy(xac_diag_temp_path_p(Fp))) of
        true -> Err;
        false ->
            Ub = xac_diag_ident_after(Err, "Unbound variable: "),
            Ar = case al_truthy(Ub) of
                true -> nil;
                false -> xac_diag_ident_after(Err, "Arity mismatch: ")
            end,
            Te = case (al_truthy(Ub) orelse al_truthy(Ar)) of
                true -> nil;
                false -> xac_diag_ident_after(Err, "Type error in ")
            end,
            Te2 = case (al_truthy(Te) andalso (al_len(Te) > 0) andalso (al_at(Te, al_wrap((al_len(Te) - 1))) =:= 58)) of
                true -> al_sub(Te, 0, al_wrap((al_len(Te) - 1)));
                false -> Te
            end,
            Tok = case Ub of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case Ar of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Te2 end
            end,
            Loc = case al_truthy(Tok) of
                true -> xac_diag_find_tok(Src, 0, al_len(Src), 1, 0, Tok, (not (Ar =:= nil orelse Ar =:= [])), nil);
                false -> nil
            end,
            Ltxt = case al_truthy(Loc) of
                true -> xac_diag_line_loop(Src, 0, al_len(Src), 1, al_at(Loc, 0));
                false -> nil
            end,
            Snip = case al_truthy(Ltxt) of
                true -> xac_diag_render_span(Fp, al_at(Loc, 0), al_at(Loc, 1), al_at(Loc, 2), Ltxt);
                false -> ""
            end,
            Cand = case (al_truthy(Ub) andalso (string_find(Err, "did you mean", 0) < 0)) of
                true -> xac_diag_suggest(Src, Ub);
                false -> nil
            end,
            Hint = case al_truthy(Cand) of
                true -> ("  hint: did you mean '" ++ Cand ++ "'?\n");
                false -> ""
            end,
            case ((al_len(Snip) =:= 0) andalso (al_len(Hint) =:= 0)) of
                true -> Err;
                false -> (Base ++ Snip ++ Hint)
            end
    end.

%% Append a source-line caret snippet and optional "did you mean" hint to `err` while preserving `err` intact.
%% Always uses the original user `--file` path (`orig-file`) and never renders internal temp/expanded files.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_enrich_diag(xac_opts(), string()) -> string().
xac_enrich_diag(Opts, Err) ->
    case (al_truthy(xac_diag_plain_p(Opts)) orelse (al_len(Err) =:= 0)) of
        true -> Err;
        false ->
            Base = case (al_at(Err, al_wrap((al_len(Err) - 1))) =:= 10) of
                true -> Err;
                false -> (Err ++ "\n")
            end,
            UserFp = xac_orig_label(Opts, "file"),
            Sp = xac_diag_parse_span(Err, 0),
            case ((not (Sp =:= nil orelse Sp =:= [])) andalso
                al_truthy(xac_diag_span_user_p(al_at(Sp, 0), UserFp))) of
                true ->
                    Disp = case (is_list(UserFp) andalso (not al_truthy(xac_diag_temp_path_p(UserFp)))) of
                        true -> UserFp;
                        false -> al_at(Sp, 0)
                    end,
                    Src = xac_diag_read_src(Disp),
                    Ltxt = case al_truthy(Src) of
                        true -> xac_diag_line_loop(Src, 0, al_len(Src), 1, al_at(Sp, 1));
                        false -> nil
                    end,
                    case al_truthy(Ltxt) of
                        true -> (Base ++ xac_diag_render_span(Disp, al_at(Sp, 1), al_at(Sp, 2), 0, Ltxt));
                        false -> Err
                    end;
                false -> xac_enrich_diag_from_user(UserFp, Base, Err)
            end
    end.

%% Report a compile-stage failure via structured JSON or forwarded child stdout/stderr (with rich carets/hints).
% !caps: (!io !fs !exec !try)
% -spec xac_emit_build_fail(xac_opts(), string(), string(), integer(), string(), integer()) -> integer().
xac_emit_build_fail(Opts, Out, Err, Rc, Fallback, T0) ->
    Nrc = xac_norm_rc(Rc),
    case al_truthy(maps:get("json", Opts, nil)) of
        true -> xac_emit_json_err("compile", xac_pick_err_msg(Out, Err, Fallback), Nrc, T0);
        false ->
            xac_forward_io(Out, xac_enrich_diag(Opts, Err)),
            Nrc
    end.

%% Push repeatable `--debug-prefix-map <val>` flags onto a reversed argv list.
% local
% -spec xac_push_debug_prefix_maps(xac_strlist(), xac_strlist()) -> xac_strlist().
xac_push_debug_prefix_maps(Maps, Rev) ->
    case (Maps =:= nil orelse Maps =:= []) of
        true -> Rev;
        false -> xac_push_debug_prefix_maps(al_cdr(Maps), [al_car(Maps) | al_cons("--debug-prefix-map", Rev)])
    end.

%% Compile and link via the incremental XAO linker (alien-link), generating a temp manifest for single/bundled files.
% !caps: (!io !fs !exec !try)
% -spec xac_build_xao(xac_opts(), string(), string(), string(), integer(), boolean()) -> integer().
xac_build_xao(Opts, Compiler, SelfDir, BinPath, T0, EmitOk) ->
    SecErr = xac_unsupported_xao_flags_err(Opts, "--xao-cache"),
    XaoDir = maps:get("xao-cache", Opts, nil),
    BadXao = case (not (XaoDir =:= nil orelse XaoDir =:= [])) of
        true ->
            case (al_len(XaoDir) =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xac_has_bad_path_ctrl_p(XaoDir)
            end;
        false -> nil
    end,
    XaoHit = case ((not (SecErr =:= nil orelse SecErr =:= [])) orelse
        (XaoDir =:= nil orelse XaoDir =:= []) orelse
        al_truthy(BadXao)) of
        true -> nil;
        false -> xac_path_symlink_hit(XaoDir)
    end,
    case (not (SecErr =:= nil orelse SecErr =:= [])) of
        true -> xac_err_opts(Opts, "compile", SecErr, 1, T0);
        false -> case al_truthy(BadXao) of
            true -> xac_err_opts(Opts, "compile", "invalid --xao-cache path", 1, T0);
            false -> case (not (XaoHit =:= nil orelse XaoHit =:= [])) of
                true -> xac_err_opts(
                    Opts,
                    "compile",
                    ("Security error: refusing symlinked --xao-cache path: " ++ XaoHit),
                    1,
                    T0
                );
                false -> xac_let_ok_with(
                    e(xac_err_opts(Opts, "compile", e, 1, T0)),
                    (linker(xac_resolve_xao_linker(Opts, SelfDir)))(),
                    case al_truthy(xac_output_alias_p(BinPath, linker)) of
                        true -> xac_err_opts(Opts, "compile", "output aliases the XAO linker", 1, T0);
                        false ->
                            ManOpt = maps:get("manifest", Opts, nil),
                            Mtxt = case (ManOpt =:= nil orelse ManOpt =:= []) of
                                true ->
                                    Xfiles = maps:get("xao-files", Opts, nil),
                                    case (Xfiles =:= nil orelse Xfiles =:= []) of
                                        true -> (maps:get("file", Opts, nil) ++ "\n");
                                        false -> (string_join(Xfiles, "\n") ++ "\n")
                                    end;
                                false -> nil
                            end,
                            xac_let_ok_with(
                                e(xac_err_opts(Opts, "compile", e, 1, T0)),
                                (man_stage(
                                    case (ManOpt =:= nil orelse ManOpt =:= []) of
                                        true -> xac_stage_source(Mtxt);
                                        false -> [true]
                                    end
                                ))(),
                                begin
                                    ManPath = case (ManOpt =:= nil orelse ManOpt =:= []) of
                                        true -> al_cdr('man-stage');
                                        false -> ManOpt
                                    end,
                                    WorkersS = maps:get("workers", Opts, nil),
                                    R0 = lists:reverse([linker, "--manifest", ManPath, "--out-elf", BinPath, "--compiler", Compiler, "--cache-dir", XaoDir]),
                                    R1 = case al_truthy(xac_pos_uint_str(WorkersS)) of
                                        true -> xac_push_opt_kv(R0, "--workers", WorkersS);
                                        false -> R0
                                    end,
                                    Xtgt = xac_xao_link_target(Opts),
                                    R2 = case (is_list(Xtgt) andalso (not (Xtgt =:= "x86_64-linux"))) of
                                        true -> xac_push_opt_kv(R1, "--target", Xtgt);
                                        false -> R1
                                    end,
                                    R3 = xac_push_opt_flag(R2, "--verify-ir", maps:get("verify-ir", Opts, nil)),
                                    R4 = xac_push_opt_flag(R3, "--strict-types", maps:get("strict-types", Opts, nil)),
                                    R5 = xac_push_opt_flag(R4, "--no-typecheck", maps:get("no-typecheck", Opts, nil)),
                                    R6 = xac_push_opt_flag(R5, "-O2", maps:get("o2", Opts, nil)),
                                    R7 = case al_truthy(maps:get("acr-coop", Opts, nil)) of
                                        true -> al_cons("--acr-coop", R6);
                                        false -> case al_truthy(maps:get("acr", Opts, nil)) of
                                            true -> al_cons("--acr", R6);
                                            false -> R6
                                        end
                                    end,
                                    Fpc = maps:get("fp-contract", Opts, nil),
                                    R8 = case (Fpc =:= nil orelse Fpc =:= []) of
                                        true -> R7;
                                        false -> al_cons(("--fp-contract=" ++ Fpc), R7)
                                    end,
                                    LseF = case al_truthy(xac_any_a64_target_p(Opts)) of
                                        true -> xac_a64_lse_flag(Opts);
                                        false -> nil
                                    end,
                                    DpF = case al_truthy(xac_any_a64_target_p(Opts)) of
                                        true -> xac_a64_dotprod_flag(Opts);
                                        false -> nil
                                    end,
                                    R9 = case (LseF =:= nil orelse LseF =:= []) of
                                        true -> R8;
                                        false -> al_cons(LseF, R8)
                                    end,
                                    R9b = case (DpF =:= nil orelse DpF =:= []) of
                                        true -> R9;
                                        false -> al_cons(DpF, R9)
                                    end,
                                    R10 = xac_push_opt_flag(R9b, "-g", maps:get("debug-info", Opts, nil)),
                                    R11 = xac_push_debug_prefix_maps(lists:reverse(maps:get("debug-prefix-map-rev", Opts, nil)), R10),
                                    Cmd = lists:reverse(R11),
                                    Ex = sys_exec(Cmd, ""),
                                    Rc = al_nth(0, Ex),
                                    Out = al_nth(1, Ex),
                                    Err = al_nth(2, Ex),
                                    xac_cleanup_source_stage('man-stage'),
                                    case ((not (Rc =:= 0)) andalso
                                        al_truthy(xac_elf_exe_target_p(Opts)) andalso
                                        al_truthy(maps:get("xao-nan-fallback", Opts, nil)) andalso
                                        (ManOpt =:= nil orelse ManOpt =:= []) andalso
                                        al_truthy(begin
                                            Comb = (Out ++ Err),
                                            ((string_find(Comb, "Cannot serialize f64 NaN as Alien source", 0) >= 0) orelse
                                                (string_find(Comb, "defined in a separately compiled unit", 0) >= 0))
                                        end)) of
                                        true -> -2;
                                        false -> case (not (Rc =:= 0)) of
                                            true -> xac_emit_build_fail(Opts, Out, Err, Rc, "xao linker failed", T0);
                                            false -> case (not al_truthy(xac_regular_file_p(BinPath))) of
                                                true -> case al_truthy(maps:get("json", Opts, nil)) of
                                                    true ->
                                                        xac_emit_json_err(
                                                            "compile",
                                                            xac_pick_err_msg(Out, Err, ("xao linker produced no output: " ++ BinPath)),
                                                            1,
                                                            T0
                                                        );
                                                    false ->
                                                        xac_forward_io(Out, Err),
                                                        xac_err(("xao linker produced no output: " ++ BinPath))
                                                end;
                                                false -> GcszS = maps:get("gc-size", Opts, nil),
                                                GcmhS = maps:get("gc-max-heap", Opts, nil),
                                                Pr0 = case (al_truthy(xac_elf_exe_target_p(Opts)) andalso al_truthy(xac_pos_uint_str(GcszS))) of
                                                    true -> xac_patch_elf_gc_size(BinPath, GcszS);
                                                    false -> al_cons(true, "")
                                                end,
                                                Pr = case (al_truthy(al_car(Pr0)) andalso
                                                    al_truthy(xac_elf_exe_target_p(Opts)) andalso
                                                    al_truthy(xac_pos_uint_str(GcmhS))) of
                                                    true -> xac_patch_elf_max_heap(BinPath, GcmhS);
                                                    false -> Pr0
                                                end,
                                                case al_null(al_car(Pr)) of
                                                    true -> xac_err_opts(Opts, "compile", al_cdr(Pr), 1, T0);
                                                    false ->
                                                        case al_truthy(EmitOk) of
                                                            true -> xac_emit_build_ok(Opts, BinPath, "xao", Err, T0);
                                                            false -> nil
                                                        end,
                                                        0
                                                end
                                            end
                                        end
                                    end
                                end
                            )
                    end
                )
            end
        end
    end.

%% Return the effective optimization flag (`-O0`, `-O1`, `-O2`, or `-Os`) from CLI options `opts`.
% local
% -spec xac_opt_flag(xac_opts()) -> string().
xac_opt_flag(Opts) ->
    case al_truthy(maps:get("o0", Opts, nil)) of
        true -> "-O0";
        false -> case al_truthy(maps:get("opt-size", Opts, nil)) of
            true -> "-Os";
            false -> case al_truthy(maps:get("o2", Opts, nil)) of
                true -> "-O2";
                false -> "-O1"
            end
        end
    end.

%% Return the S-expression encoding of the optimization level (`size`, `t`, or `nil`) for compiler `--args`.
% local
% -spec xac_o2_sexp(xac_opts()) -> string().
xac_o2_sexp(Opts) ->
    case al_truthy(maps:get("opt-size", Opts, nil)) of
        true -> "size";
        false -> case al_truthy(maps:get("o2", Opts, nil)) of
            true -> "t";
            false -> "nil"
        end
    end.

%% Build the argument S-expression for the x86-64 and AArch64 `*-full-prof` entrypoints: caps, shake unless
%% `--no-shake` (matching their packed defaults), profile, packed, O2, contract checks, trace target.
% -spec xac_air_full_prof_args(xac_opts()) -> string().
xac_air_full_prof_args(Opts) ->
    TraceRaw = maps:get("trace", Opts, nil),
    TraceEnc = case (TraceRaw =:= nil orelse TraceRaw =:= []) of
        true -> "nil";
        false -> xac_lisp_str(TraceRaw)
    end,
    ("(" ++ xac_lisp_str(al_map_get_or(Opts, "caps", "all")) ++ " " ++ case al_truthy(maps:get("no-shake", Opts, nil)) of
    true -> "nil ";
    false -> "t "
end ++ case al_truthy(maps:get("profile", Opts, nil)) of
    true -> "t ";
    false -> "nil "
end ++ "t " ++ xac_o2_sexp(Opts) ++ " " ++ case al_truthy(maps:get("check-contracts", Opts, nil)) of
    true -> "t ";
    false -> "nil "
end ++ TraceEnc ++ ")").

%% Return `"--a64-lse"`, `"--no-a64-lse"`, or `nil` for the effective AArch64 LSE override in `opts`.
% local
% -spec xac_a64_lse_flag(xac_opts()) -> any().
xac_a64_lse_flag(Opts) ->
    V = maps:get("a64-lse", Opts, nil),
    case (V =:= "on") of
        true -> "--a64-lse";
        false -> case (V =:= "off") of
            true -> "--no-a64-lse";
            false -> nil
        end
    end.

%% Return `"--a64-dotprod"`, `"--no-a64-dotprod"`, or `nil` for the effective AArch64 dotprod override in `opts`.
% local
% -spec xac_a64_dotprod_flag(xac_opts()) -> any().
xac_a64_dotprod_flag(Opts) ->
    V = maps:get("a64-dotprod", Opts, nil),
    case (V =:= "on") of
        true -> "--a64-dotprod";
        false -> case (V =:= "off") of
            true -> "--no-a64-dotprod";
            false -> nil
        end
    end.

%% Argument S-expression of `xa-compile-air-m4b-elf-dbg` (`-g`): the `*-full-prof` arguments followed by the
%% `xac-debug-spec` source description.
% -spec xac_air_dbg_args(xac_opts(), string()) -> string().
xac_air_dbg_args(Opts, Spec) ->
    Full = xac_air_full_prof_args(Opts),
    (al_sub(Full, 0, al_wrap((al_len(Full) - 1))) ++ " " ++ Spec ++ ")").

%% True when `-g` is linking a Mach-O executable or shared library on an Apple target (needs `dsymutil` before `.o` removal).
% local
% -spec xac_apple_debug_link_p(xac_opts()) -> boolean().
xac_apple_debug_link_p(Opts) ->
    case (not al_null(maps:get("debug-info", Opts, nil))) of
        true ->
            case al_truthy(xac_apple_target_p(Opts)) of
                true ->
                    ((not al_null(maps:get("link-exe", Opts, nil))) orelse
                        (not al_null(maps:get("link-shared", Opts, nil))) orelse
                        (not al_null(maps:get("darwin-tmp-link", Opts, nil))));
                false -> nil
            end;
        false -> nil
    end.

%% True when Apple Mach-O linking can run on this host (native macOS, or explicit `ALIEN_APPLE_DSYM_TEST=1`
%% test hook with both `$CC` and `$DSYMUTIL` set). Arbitrary `CC=gcc` on Linux is NOT treated as an Apple host.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_apple_link_host_ok_p() -> boolean().
xac_apple_link_host_ok_p() ->
    case xac_host_darwin_p() of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (xac_getenv("ALIEN_APPLE_DSYM_TEST") =:= "1") of
                true ->
                    begin
                        Cc = xac_getenv("CC"),
                        Ds = xac_getenv("DSYMUTIL"),
                        (is_list(Cc) andalso (al_len(Cc) > 0) andalso is_list(Ds) andalso (al_len(Ds) > 0))
                    end;
                false -> nil
            end
    end.

%% Why `-g` cannot serve these build options (x86-64/AArch64 Linux static ELF/objects, Apple Silicon Mach-O
%% objects/archives/linked binaries on macOS, and Windows x64 COFF `--out-obj` / `--link-staticlib`), or nil when it
%% can or was not given. A `--debug-prefix-map` needs `-g` and the form OLD=NEW with a non-empty OLD.
% !caps: (!fs-ro !exec !try)
% -spec xac_debug_info_err(xac_opts()) -> any().
xac_debug_info_err(Opts) ->
    BadMap = xac_debug_bad_map(maps:get("debug-prefix-map-rev", Opts, nil)),
    case ((not al_null(maps:get("debug-prefix-map-rev", Opts, nil))) andalso
        al_null(maps:get("debug-info", Opts, nil))) of
        true -> "--debug-prefix-map requires -g";
        false -> case (not (BadMap =:= nil orelse BadMap =:= [])) of
            true -> ("--debug-prefix-map expects OLD=NEW with a non-empty OLD, got: " ++ BadMap);
            false -> case al_null(maps:get("debug-info", Opts, nil)) of
                true -> nil;
                false -> case (al_truthy(xac_non_x64_target_p(Opts)) andalso
                    (not al_truthy(xac_a64_target_p(Opts))) andalso
                    (not al_truthy(xac_apple_target_p(Opts))) andalso
                    (not al_truthy(xac_android_target_p(Opts))) andalso
                    (not al_truthy(xac_windows_target_p(Opts))) andalso
                    (not al_truthy(xac_wasm_target_p(Opts)))) of
                    true -> ("-g is not supported for --target " ++ maps:get("target", Opts, nil) ++ " yet (x86-64/AArch64 Linux & Android, Apple Silicon Mach-O, Windows x64 COFF, and wasm32 only, see docs/DEBUG-INFO.md)");
                    false -> case (al_truthy(xac_apple_debug_link_p(Opts)) andalso (not al_truthy(xac_apple_link_host_ok_p()))) of
                        true -> ("-g with " ++ case (not al_null(maps:get("link-shared", Opts, nil))) of
    true -> "--link-shared";
    false -> case (not al_null(maps:get("link-exe", Opts, nil))) of
        true -> "--link-exe";
        false -> "temporary linking"
    end
end ++ " on Apple targets requires a macOS host with Apple clang and dsymutil (on Linux cross-compilation, use --out-obj <path.o> -g or --link-staticlib <path.a> -g)");
                        false -> case (al_truthy(xac_windows_target_p(Opts)) andalso
                            ((not al_null(maps:get("link-exe", Opts, nil))) orelse
                                (not al_null(maps:get("link-shared", Opts, nil))))) of
                            true -> ("-g is not supported with " ++ case (not al_null(maps:get("link-shared", Opts, nil))) of
    true -> "--link-shared";
    false -> "--link-exe"
end ++ " on Windows targets (use --out-obj <path.obj> -g and link with lld-link /debug:dwarf, or --link-staticlib <path.lib> -g)");
                            false -> case ((al_truthy(maps:get("xao-cache", Opts, nil)) orelse al_truthy(maps:get("auto-xao", Opts, nil))) andalso
                                (not al_truthy(xac_xao_target_p(Opts)))) of
                                true -> "-g with --xao-cache or --auto-xao is supported on Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% The first `--debug-prefix-map` value without an `=` after a non-empty OLD, or nil.
% -spec xac_debug_bad_map(any()) -> any().
xac_debug_bad_map(Vals) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> nil;
        false -> case (string_find(al_car(Vals), "=", 0) =< 0) of
            true -> al_car(Vals);
            false -> xac_debug_bad_map(al_cdr(Vals))
        end
    end.

%% Reject `-O0` combinations that would otherwise silently fall back to `-O1` or `-O2`.
% -spec xac_o0_conflict_err(xac_opts()) -> any().
xac_o0_conflict_err(Opts) ->
    case al_null(maps:get("o0", Opts, nil)) of
        true -> nil;
        false ->
            Bad = case al_truthy(maps:get("acr", Opts, nil)) of
                true -> "--acr";
                false -> case al_truthy(maps:get("verify-ir", Opts, nil)) of
                    true -> "--verify-ir";
                    false -> case al_truthy(maps:get("debug-info", Opts, nil)) of
                        true -> "-g";
                        false -> case (not al_null(maps:get("debug-prefix-map-rev", Opts, nil))) of
                            true -> "--debug-prefix-map";
                            false -> case al_truthy(maps:get("xao-cache", Opts, nil)) of
                                true -> "--xao-cache";
                                false -> case al_truthy(maps:get("auto-xao", Opts, nil)) of
                                    true -> "--auto-xao";
                                    false -> case al_truthy(maps:get("fast", Opts, nil)) of
                                        true -> "--fast";
                                        false -> case al_truthy(maps:get("profile", Opts, nil)) of
                                            true -> "--profile";
                                            false -> case (not al_null(maps:get("trace", Opts, nil))) of
                                                true -> "--trace";
                                                false -> case (not al_null(maps:get("check-contracts", Opts, nil))) of
                                                    true -> "--check-contracts";
                                                    false -> case (not al_null(maps:get("caps", Opts, nil))) of
                                                        true -> "--caps";
                                                        false -> case al_truthy(maps:get("no-shake", Opts, nil)) of
                                                            true -> "--no-shake";
                                                            false -> case al_truthy(maps:get("freestanding", Opts, nil)) of
                                                                true -> "--freestanding";
                                                                false -> case al_truthy(xac_freestanding_target_p(Opts)) of
                                                                    true -> "--target freestanding";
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
            end,
            case (Bad =:= nil orelse Bad =:= []) of
                true -> nil;
                false -> ("-O0 cannot be combined with " ++ Bad ++ " (use -O1 or -O2)")
            end
    end.

%% Reject `-O0` when paired with a non-compile CLI mode (eval, JIT, verify, fmt, render, lean, daemons)
%% or any unsupported `-O0` build flag.
% -spec xac_o0_mode_err(xac_opts()) -> any().
xac_o0_mode_err(Opts) ->
    case al_null(maps:get("o0", Opts, nil)) of
        true -> nil;
        false ->
            Nc = xac_active_non_compile_flag(Opts),
            Ce = xac_o0_conflict_err(Opts),
            case (not (Nc =:= nil orelse Nc =:= [])) of
                true -> al_cons("cli", ("-O0 cannot be combined with " ++ Nc ++ " (-O0 applies only to AOT builds)"));
                false -> case (not (Ce =:= nil orelse Ce =:= [])) of
                    true -> al_cons("cli", Ce);
                    false -> nil
                end
            end
    end.

%% `(mode . message)` when `-g` or `--debug-prefix-map` reaches a mode that builds no binary or object (render, lean,
%% verify, the JIT, the daemons, fmt, emit-air ...), which would otherwise drop it silently; nil when none applies.
% -spec xac_debug_info_mode_err(xac_opts()) -> any().
xac_debug_info_mode_err(Opts) ->
    Nc = xac_active_non_compile_flag(Opts),
    case ((not (Nc =:= nil orelse Nc =:= [])) andalso
        (al_truthy(maps:get("debug-info", Opts, nil)) orelse
            (not al_null(maps:get("debug-prefix-map-rev", Opts, nil))))) of
        true ->
            al_cons("cli", (case al_truthy(maps:get("debug-info", Opts, nil)) of
    true -> "-g";
    false -> "--debug-prefix-map"
end ++ " cannot be combined with " ++ Nc ++ " (debug info is only produced by builds)"));
        false -> nil
    end.

%% `(old . new)` pairs of the `--debug-prefix-map OLD=NEW` values in command-line order, OLD kept as given: the
%% compiler resolves it against the compilation directory, while an OLD made absolute here could gain an `=` from
%% that directory and match nothing once the object path re-splits `--debug-map OLD=NEW` at its first `=`.
% -spec xac_debug_maps(any(), any()) -> any().
xac_debug_maps(Rev, Acc) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Acc;
        false ->
            V = al_car(Rev),
            E = string_find(V, "=", 0),
            xac_debug_maps(
                al_cdr(Rev),
                al_cons(al_cons(al_sub(V, 0, E), al_sub(V, al_wrap((E + 1)), al_len(V))), Acc)
            )
    end.

%% Absolute forms of `paths` against `cwd`.
% -spec xac_abs_paths(string(), xac_strlist(), xac_strlist()) -> xac_strlist().
xac_abs_paths(Cwd, Paths, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> lists:reverse(Acc);
        false -> xac_abs_paths(Cwd, al_cdr(Paths), al_cons(xac_caller_path(Cwd, al_car(Paths)), Acc))
    end.

%% Paths of the modules an entry file imports (after the entry itself, without duplicates), or nil when it has none.
% !caps: (!fs !exec !try)
% -spec xac_debug_import_paths(xac_opts(), string(), string()) -> xac_strlist().
xac_debug_import_paths(Opts, Cwd, Entry) ->
    R = al_try(fun() -> xac_resolve_entry_deps_ex(Opts, Entry, true) end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1)) andalso (al_car(al_at(R, 1)) =:= mods)) of
        true -> xac_debug_pair_paths(Cwd, al_cdr(al_at(R, 1)), Entry, nil);
        false -> nil
    end.

%% Absolute paths of `(path . source)` pairs, skipping `entry`.
% -spec xac_debug_pair_paths(string(), any(), string(), xac_strlist()) -> xac_strlist().
xac_debug_pair_paths(Cwd, Pairs, Entry, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = xac_caller_path(Cwd, al_car(al_car(Pairs))),
            xac_debug_pair_paths(
                Cwd,
                al_cdr(Pairs),
                Entry,
                case (P =:= Entry) of
                    true -> Acc;
                    false -> al_cons(P, Acc)
                end
            )
    end.

%% Insert string `s` into the ascending list `xs`.
% -spec xac_str_insert(string(), xac_strlist()) -> xac_strlist().
xac_str_insert(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [S];
        false -> case al_truthy(xac_str_lt_p(S, al_car(Xs), 0)) of
            true -> al_cons(S, Xs);
            false -> al_cons(al_car(Xs), xac_str_insert(S, al_cdr(Xs)))
        end
    end.

%% Byte-wise lexicographic `a < b` from index `i`.
% -spec xac_str_lt_p(string(), string(), integer()) -> boolean().
xac_str_lt_p(A, B, I) ->
    case (I >= al_len(B)) of
        true -> nil;
        false -> case (I >= al_len(A)) of
            true -> true;
            false -> case (al_at(A, I) < al_at(B, I)) of
                true -> true;
                false -> case (al_at(A, I) > al_at(B, I)) of
                    true -> nil;
                    false -> xac_str_lt_p(A, B, al_wrap((I + 1)))
                end
            end
        end
    end.

%% Runtime source files among directory entries `names` (sorted): `xa_air_rt*.aln` except the generated template
%% shards, plus `xa_comp_mod.aln`, its `xa_comp_mod_*.aln` shards (trampolines, init program, runtime data labels),
%% and `xa_stdlib_embed.aln` (the embedded standard library functions); with `acr-p` (`--acr`) also the ACR runtime
%% sources `xa_acr_*.aln` except the routine-free `xa_acr_pass.aln`.
% -spec xac_debug_rt_names(any(), boolean(), xac_strlist()) -> xac_strlist().
xac_debug_rt_names(Names, AcrP, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            N = al_car(Names),
            xac_debug_rt_names(
                al_cdr(Names),
                AcrP,
                case (is_list(N) andalso
                    al_truthy(xac_str_ends_with_p(N, ".aln")) andalso
                    ((N =:= "xa_comp_mod.aln") orelse
                        al_truthy(xac_starts_with_p(N, "xa_comp_mod_")) orelse
                        (N =:= "xa_stdlib_embed.aln") orelse
                        (al_truthy(AcrP) andalso
                            al_truthy(xac_starts_with_p(N, "xa_acr_")) andalso
                            (not (N =:= "xa_acr_pass.aln"))) orelse
                        (al_truthy(xac_starts_with_p(N, "xa_air_rt")) andalso (string_find(N, "_tmpl", 0) < 0)))) of
                    true -> xac_str_insert(N, Acc);
                    false -> Acc
                end
            )
    end.

%% Runtime sources for `-g` line info as `(checkout-root . paths)`: those of `<checkout>/src` when the compiler is
%% `<checkout>/build/...`, else `(nil)` (runtime routines are then lined to a pseudo file).
% !caps: (!fs-ro !try)
% -spec xac_debug_rt_sources(string(), string(), boolean()) -> any().
xac_debug_rt_sources(Cwd, Compiler, AcrP) ->
    Root = xac_dirname(xac_dirname(xac_caller_path(Cwd, Compiler))),
    Src = xac_path_join(Root, "src"),
    R = al_try(fun() -> sys_readdir(Src) end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> al_cons(Root, xac_abs_paths(Src, xac_debug_rt_names(al_at(R, 1), AcrP, nil), nil));
        false -> [nil]
    end.

%% Alien list literal of strings.
% -spec xac_lisp_str_list(xac_strlist(), xac_strlist()) -> string().
xac_lisp_str_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> ("(" ++ bytes_concat(lists:reverse(Acc)) ++ ")");
        false ->
            xac_lisp_str_list(
                al_cdr(Xs),
                al_cons((case (Acc =:= nil orelse Acc =:= []) of
                    true -> "";
                    false -> " "
                end ++ xac_lisp_str(al_car(Xs))), Acc)
            )
    end.

%% `-g` source description `(comp-dir program-sources runtime-sources prefix-maps runtime-root)`: the original entry
%% file (not its bundle or macro-expanded copy) and its imports, or the manifest's files, then the runtime sources,
%% the `--debug-prefix-map` pairs and the checkout root the runtime sources are named relative to.
% !caps: (!fs !exec !try)
% -spec xac_debug_parts(xac_opts(), string()) -> list(any()).
xac_debug_parts(Opts, Compiler) ->
    Cwd = case xac_current_dir() of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "/" end,
    Man = maps:get("manifest", Opts, nil),
    Entry = xac_caller_path(
        Cwd,
        case xac_orig_label(Opts, "file") of
            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
            _ ->
                case Man of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> "" end
        end
    ),
    Prog = case al_truthy(Man) of
        true ->
            Mr = xac_try_read_file(Man),
            case al_truthy(al_car(Mr)) of
                true -> xac_abs_paths(Cwd, xac_manifest_dup_paths(al_cdr(Mr), 0, xac_dirname(Man), nil), nil);
                false -> nil
            end;
        false -> al_cons(Entry, xac_debug_import_paths(Opts, Cwd, Entry))
    end,
    Rt = xac_debug_rt_sources(Cwd, Compiler, (not al_null(maps:get("acr", Opts, nil)))),
    [
        Cwd,
        Prog,
        al_cdr(Rt),
        xac_debug_maps(maps:get("debug-prefix-map-rev", Opts, nil), nil),
        al_car(Rt)
    ].

%% Alien list literal of `(old . new)` string pairs.
% -spec xac_lisp_pair_list(any(), xac_strlist()) -> string().
xac_lisp_pair_list(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> ("(" ++ bytes_concat(lists:reverse(Acc)) ++ ")");
        false ->
            xac_lisp_pair_list(
                al_cdr(Ps),
                al_cons((case (Acc =:= nil orelse Acc =:= []) of
                    true -> "";
                    false -> " "
                end ++ "(" ++ xac_lisp_str(al_car(al_car(Ps))) ++ " . " ++ xac_lisp_str(al_cdr(al_car(Ps))) ++ ")"), Acc)
            )
    end.

%% The `-g` source description as the Alien source text `xa-compile-air-m4b-elf-dbg` takes.
% !caps: (!fs !exec !try)
% -spec xac_debug_spec(xac_opts(), string()) -> string().
xac_debug_spec(Opts, Compiler) ->
    P = xac_debug_parts(Opts, Compiler),
    ("(" ++ xac_lisp_str(al_nth(0, P)) ++ " " ++ xac_lisp_str_list(al_nth(1, P), nil) ++ " " ++ xac_lisp_str_list(al_nth(2, P), nil) ++ " " ++ xac_lisp_pair_list(al_nth(3, P), nil) ++ " " ++ case al_null(al_nth(4, P)) of
    true -> "nil";
    false -> xac_lisp_str(al_nth(4, P))
end ++ ")").

%% Push the `-g` source description as `xa-compile-air-obj-cli` flags onto the reversed argv `acc` (unchanged for
%% nil): `--debug-comp-dir`, `--debug-src`, `--debug-rt` and `--debug-map` per entry, and `--debug-rt-root`.
% -spec xac_debug_obj_flags(any(), xac_strlist()) -> xac_strlist().
xac_debug_obj_flags(Parts, Acc) ->
    case (Parts =:= nil orelse Parts =:= []) of
        true -> Acc;
        false ->
            A1 = xac_debug_push_each(
                "--debug-rt",
                al_nth(2, Parts),
                xac_debug_push_each(
                    "--debug-src",
                    al_nth(1, Parts),
                    [al_nth(0, Parts) | al_cons("--debug-comp-dir", Acc)]
                )
            ),
            xac_push_opt_kv(
                xac_debug_push_each("--debug-map", xac_debug_map_strs(al_nth(3, Parts), nil), A1),
                "--debug-rt-root",
                al_nth(4, Parts)
            )
    end.

%% `OLD=NEW` strings of `(old . new)` pairs, in order.
% -spec xac_debug_map_strs(any(), xac_strlist()) -> xac_strlist().
xac_debug_map_strs(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xac_debug_map_strs(al_cdr(Ps), al_cons((al_car(al_car(Ps)) ++ "=" ++ al_cdr(al_car(Ps))), Acc))
    end.

%% Push `flag path` for every path onto the reversed argv `acc`.
% -spec xac_debug_push_each(string(), xac_strlist(), xac_strlist()) -> xac_strlist().
xac_debug_push_each(Flag, Paths, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> Acc;
        false -> xac_debug_push_each(Flag, al_cdr(Paths), [al_car(Paths) | al_cons(Flag, Acc)])
    end.

%% True when an `--acr` ELF build needs the ACR options entry (`xa-acr-compile-elf-opts` / `-a64-elf-opts`): a `--caps`
%% other than `all`, `--check-contracts`, or `-g`; any other build keeps its byte-identical packed ACR entry.
% -spec xac_acr_opts_entry_p(xac_opts()) -> boolean().
xac_acr_opts_entry_p(Opts) ->
    Caps = maps:get("caps", Opts, nil),
    (((not (Caps =:= nil orelse Caps =:= [])) andalso (not (Caps =:= "all"))) orelse
        (not al_null(maps:get("check-contracts", Opts, nil))) orelse
        (not al_null(maps:get("debug-spec", Opts, nil))) orelse
        (not al_null(maps:get("opt-size", Opts, nil)))).

%% Argument S-expression of the ACR options entry: `(o2 preempt rt-qos caps contracts dbg)`, dbg being the
%% `xac-debug-spec` source description or nil.
% -spec xac_acr_opts_args(xac_opts()) -> string().
xac_acr_opts_args(Opts) ->
    Spec = maps:get("debug-spec", Opts, nil),
    ("(" ++ xac_o2_sexp(Opts) ++ " " ++ case al_truthy(maps:get("acr-coop", Opts, nil)) of
    true -> "nil ";
    false -> "t "
end ++ case al_truthy(maps:get("acr-rt-qos", Opts, nil)) of
    true -> "t ";
    false -> "nil "
end ++ xac_lisp_str(al_map_get_or(Opts, "caps", "all")) ++ " " ++ case al_truthy(maps:get("check-contracts", Opts, nil)) of
    true -> "t ";
    false -> "nil "
end ++ case (Spec =:= nil orelse Spec =:= []) of
    true -> "nil";
    false -> Spec
end ++ ")").

%% Add the ISA and optional DWARF spec to the arguments of the verified-only ELF entry.
% local
% -spec xac_air_verified_args(xac_opts(), boolean()) -> string().
xac_air_verified_args(Opts, IsA64) ->
    Full = xac_air_full_prof_args(Opts),
    (al_sub(Full, 0, al_wrap((al_len(Full) - 1))) ++ case al_truthy(IsA64) of
    true -> " t ";
    false -> " nil "
end ++ case maps:get("debug-spec", Opts, nil) of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        "nil"
end ++ ")").

%% Dispatch ELF compilation to the native backend, requiring a verified-only entry for --verify-ir.
% !caps: !exec
% -spec xac_run_elf_compile(xac_opts(), string(), string()) -> list(any()).
xac_run_elf_compile(Opts, Compiler, BinPath) ->
    case (al_truthy(xac_has_bad_ctrl_p(maps:get("caps", Opts, nil))) orelse
        al_truthy(xac_has_bad_ctrl_p(maps:get("trace", Opts, nil)))) of
        true -> [1, "", "unsafe control character in compiler option"];
        false ->
            IsA64 = xac_a64_target_p(Opts),
            UseFull = case maps:get("profile", Opts, nil) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not al_null(maps:get("caps", Opts, nil))) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (not al_null(maps:get("check-contracts", Opts, nil))) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (not al_null(maps:get("trace", Opts, nil))) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (not al_null(maps:get("opt-size", Opts, nil))) of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    maps:get("no-shake", Opts, nil)
                                            end
                                    end
                            end
                    end
            end,
            InFlags = xac_input_flags(Opts),
            Tail0 = ["--out-elf", BinPath],
            Tail1 = case al_truthy(maps:get("no-typecheck", Opts, nil)) of
                true -> (Tail0 ++ ["--no-typecheck"]);
                false -> case al_truthy(maps:get("strict-types", Opts, nil)) of
                    true -> (Tail0 ++ ["--strict-types"]);
                    false -> Tail0
                end
            end,
            LseF = case al_truthy(IsA64) of
                true -> xac_a64_lse_flag(Opts);
                false -> nil
            end,
            DpF = case al_truthy(IsA64) of
                true -> xac_a64_dotprod_flag(Opts);
                false -> nil
            end,
            VerifyIr = maps:get("verify-ir", Opts, nil),
            Fpc = maps:get("fp-contract", Opts, nil),
            Extra = append(
                case al_truthy(VerifyIr) of
                    true -> ["--verify-ir"];
                    false -> nil
                end,
                case al_truthy(LseF) of
                    true -> [LseF];
                    false -> nil
                end,
                case al_truthy(DpF) of
                    true -> [DpF];
                    false -> nil
                end,
                case (Fpc =:= nil orelse Fpc =:= []) of
                    true -> nil;
                    false -> [("--fp-contract=" ++ Fpc)]
                end
            ),
            Tail = case al_truthy(Extra) of
                true -> (Tail1 ++ al_cons("--", Extra));
                false -> Tail1
            end,
            Cmd = case (al_truthy(maps:get("acr", Opts, nil)) andalso al_null(maps:get("acr-fastpath", Opts, nil))) of
                true -> Coop = maps:get("acr-coop", Opts, nil),
                O2 = maps:get("o2", Opts, nil),
                Base = case (al_truthy(IsA64) andalso al_truthy(Coop)) of
                    true -> "xa-acr-compile-a64-elf-coop-packed";
                    false -> case (al_truthy(IsA64) andalso al_truthy(O2)) of
                        true -> "xa-acr-compile-a64-elf-o2-packed";
                        false -> case al_truthy(IsA64) of
                            true -> "xa-acr-compile-a64-elf-packed";
                            false -> case al_truthy(Coop) of
                                true -> "xa-acr-compile-elf-coop-packed";
                                false -> case al_truthy(O2) of
                                    true -> "xa-acr-compile-elf-o2-packed";
                                    false -> "xa-acr-compile-elf-packed"
                                end
                            end
                        end
                    end
                end,
                Entry = case al_truthy(maps:get("acr-rt-qos", Opts, nil)) of
                    true -> xac_acr_rt_qos_entry(Base);
                    false -> Base
                end,
                case al_truthy(xac_acr_opts_entry_p(Opts)) of
                    true ->
                        append(
                            [
                                Compiler,
                                "--call",
                                case al_truthy(IsA64) of
                                    true -> "xa-acr-compile-a64-elf-opts";
                                    false -> "xa-acr-compile-elf-opts"
                                end
                            ],
                            InFlags,
                            ["--args", xac_acr_opts_args(Opts)],
                            Tail
                        );
                    false -> append([Compiler, "--call", Entry], InFlags, Tail)
                end;
                false -> case al_truthy(VerifyIr) of
                    true -> append(
                        [Compiler, "--call", "xa-compile-air-elf-verified"],
                        InFlags,
                        ["--args", xac_air_verified_args(Opts, IsA64)],
                        Tail
                    );
                    false -> case al_truthy(maps:get("debug-spec", Opts, nil)) of
                        true -> append(
                            [
                                Compiler,
                                "--call",
                                case al_truthy(IsA64) of
                                    true -> "xa-compile-air-a64-elf-dbg";
                                    false -> "xa-compile-air-m4b-elf-dbg"
                                end
                            ],
                            InFlags,
                            ["--args", xac_air_dbg_args(Opts, maps:get("debug-spec", Opts, nil))],
                            Tail
                        );
                        false -> case al_truthy(UseFull) of
                            true -> append(
                                [
                                    Compiler,
                                    "--call",
                                    case al_truthy(IsA64) of
                                        true -> "xa-compile-air-a64-to-elf-full-prof";
                                        false -> "xa-compile-air-m4b-elf-full-prof"
                                    end
                                ],
                                InFlags,
                                ["--args", xac_air_full_prof_args(Opts)],
                                Tail
                            );
                            false -> case al_truthy(maps:get("o0", Opts, nil)) of
                                true -> append(
                                    [
                                        Compiler,
                                        "--call",
                                        case al_truthy(IsA64) of
                                            true -> "xa-compile-air-a64-to-elf-o0";
                                            false -> "xa-compile-air-m4b-elf-o0"
                                        end
                                    ],
                                    InFlags,
                                    Tail
                                );
                                false -> case al_truthy(maps:get("o2", Opts, nil)) of
                                    true -> append(
                                        [
                                            Compiler,
                                            "--call",
                                            case al_truthy(IsA64) of
                                                true -> "xa-compile-air-a64-to-elf-o2";
                                                false -> "xa-compile-air-m4b-elf-o2"
                                            end
                                        ],
                                        InFlags,
                                        Tail
                                    );
                                    false -> append(
                                        [
                                            Compiler,
                                            "--call",
                                            case al_truthy(IsA64) of
                                                true -> "xa-compile-air-a64-to-elf-packed";
                                                false -> "xa-compile-air-m4b-elf-packed"
                                            end
                                        ],
                                        InFlags,
                                        Tail
                                    )
                                end
                            end
                        end
                    end
                end
            end,
            sys_exec(Cmd, "")
    end.

%% Read a little-endian unsigned 16-bit integer from byte string `s` at `off`.
% local
% -spec xac_elf_u16(string(), integer()) -> integer().
xac_elf_u16(S, Off) ->
    (al_at(S, Off) bor al_wrap((al_at(S, al_wrap((Off + 1))) bsl 8))).

%% Read a little-endian unsigned 32-bit integer from byte string `s` at `off`.
% local
% -spec xac_elf_u32(string(), integer()) -> integer().
xac_elf_u32(S, Off) ->
    ((al_at(S, Off) bor al_wrap((al_at(S, al_wrap((Off + 1))) bsl 8))) bor (al_wrap((al_at(S, al_wrap((Off + 2))) bsl 16)) bor al_wrap((al_at(S, al_wrap((Off + 3))) bsl 24)))).

%% Read a little-endian 64-bit integer from byte string `s` at `off` (valid for file offsets, sizes, and user vaddrs).
% local
% -spec xac_elf_u64_lo(string(), integer()) -> integer().
xac_elf_u64_lo(S, Off) ->
    (xac_elf_u32(S, Off) + (xac_elf_u32(S, al_wrap((Off + 4))) * 4294967296)).

%% Return true when `rem` consecutive bytes of `s` starting at `off` are all zero.
% local
% -spec xac_elf_zeros_p(string(), integer(), integer()) -> boolean().
xac_elf_zeros_p(S, Off, Rem) ->
    case (Rem =< 0) of
        true -> true;
        false -> case (not (al_at(S, Off) =:= 0)) of
            true -> nil;
            false -> xac_elf_zeros_p(S, al_wrap((Off + 1)), al_wrap((Rem - 1)))
        end
    end.

%% Match the 416-byte runtime global scalar layout around `rt_semi_size` (`33554432`) in RW PT_LOAD: 80 zero bytes, the
%% slot, zero `rt_multicore_active`/`rt_weak_swept`/`rt_node_id`, `rt_next_local_id` = 2, then 296 zero bytes (the
%% split-`.bss` scalars of a direct link, or the inline `rt_actor_buckets` zeros of an XAO link).
% local
% -spec xac_elf_semi_match_p(string(), integer()) -> boolean().
xac_elf_semi_match_p(Seg, Pos) ->
    case (Pos >= 80) of
        true ->
            case (al_wrap((Pos + 336)) =< al_len(Seg)) of
                true ->
                    case (xac_elf_u32(Seg, Pos) =:= 33554432) of
                        true ->
                            case (xac_elf_u32(Seg, al_wrap((Pos + 4))) =:= 0) of
                                true ->
                                    case (xac_elf_u32(Seg, al_wrap((Pos + 32))) =:= 2) of
                                        true ->
                                            case (xac_elf_u32(Seg, al_wrap((Pos + 36))) =:= 0) of
                                                true ->
                                                    case al_truthy(xac_elf_zeros_p(Seg, al_wrap((Pos - 80)), 80)) of
                                                        true ->
                                                            case al_truthy(xac_elf_zeros_p(Seg, al_wrap((Pos + 8)), 24)) of
                                                                true ->
                                                                    xac_elf_zeros_p(Seg, al_wrap((Pos + 40)), 296);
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
    end.

%% Scan 8-byte aligned offsets in RW PT_LOAD for a unique `rt_semi_size` structural match; returns offset or -1.
% local
% -spec xac_elf_find_semi_loop(string(), integer(), integer(), integer()) -> integer().
xac_elf_find_semi_loop(Seg, Pos, Lim, Found) ->
    case (Pos > Lim) of
        true -> Found;
        false -> case al_truthy(xac_elf_semi_match_p(Seg, Pos)) of
            true -> case (Found >= 0) of
                true -> -1;
                false -> xac_elf_find_semi_loop(Seg, al_wrap((Pos + 8)), Lim, Pos)
            end;
            false -> xac_elf_find_semi_loop(Seg, al_wrap((Pos + 8)), Lim, Found)
        end
    end.

%% Locate `rt_semi_size` in RW PT_LOAD bytes `seg` (fast path at the canonical direct-link offset, else unique scan).
% local
% -spec xac_elf_find_semi(string(), boolean()) -> integer().
xac_elf_find_semi(Seg, IsA64) ->
    Fast = case al_truthy(IsA64) of
        true -> 1040;
        false -> 456
    end,
    case al_truthy(xac_elf_semi_match_p(Seg, Fast)) of
        true -> Fast;
        false -> xac_elf_find_semi_loop(Seg, 80, al_wrap((al_len(Seg) - 336)), -1)
    end.

%% Read the RW PT_LOAD bytes to search: the first page when the canonical slot matches there, else the whole
%% file-backed segment (XAO links place about 68 KiB of unit data ahead of the x86-64 runtime globals), up to 256 MiB.
% local
% !caps: !fs
% -spec xac_elf_semi_seg(integer(), integer(), integer(), boolean()) -> string().
xac_elf_semi_seg(Fd, RwOff, RwSz, IsA64) ->
    Head = fd_pread(
        Fd,
        case (RwSz > 4096) of
            true -> 4096;
            false -> RwSz
        end,
        RwOff
    ),
    case ((RwSz =< 4096) orelse
        al_truthy(xac_elf_semi_match_p(
            Head,
            case al_truthy(IsA64) of
                true -> 1040;
                false -> 456
            end
        ))) of
        true -> Head;
        false ->
            fd_pread(
                Fd,
                case (RwSz > 268435456) of
                    true -> 268435456;
                    false -> RwSz
                end,
                RwOff
            )
    end.

%% Locate AArch64 `_start`'s default `movz x21, #64, lsl #16` (0xd2a00815) followed by x23=0, x22=1, cmp x22, x19.
% local
% -spec xac_elf_find_a64_movz(string(), integer()) -> integer().
xac_elf_find_a64_movz(Chunk, Pos) ->
    case (al_wrap((Pos + 16)) > al_len(Chunk)) of
        true -> -1;
        false -> case ((xac_elf_u32(Chunk, Pos) =:= 3533703189) andalso
            (xac_elf_u32(Chunk, al_wrap((Pos + 4))) =:= 3531603991) andalso
            (xac_elf_u32(Chunk, al_wrap((Pos + 8))) =:= 3531604022) andalso
            (xac_elf_u32(Chunk, al_wrap((Pos + 12))) =:= 3943891679)) of
            true -> Pos;
            false -> xac_elf_find_a64_movz(Chunk, al_wrap((Pos + 4)))
        end
    end.

%% Scan ELF64 program headers to find the RX PT_LOAD `(p_offset . p_vaddr)` and RW PT_LOAD `(p_offset . p_filesz)`.
% local
% -spec xac_elf_scan_phdrs(string(), integer(), integer(), integer(), any(), any()) -> {any(), any()}.
xac_elf_scan_phdrs(Ph, Idx, Phnum, Phent, Rx, Rw) ->
    case (Idx >= Phnum) of
        true -> al_cons(Rx, Rw);
        false ->
            Off = al_wrap((Idx * Phent)),
            Ptype = xac_elf_u32(Ph, Off),
            Pflags = xac_elf_u32(Ph, al_wrap((Off + 4))),
            Poff = xac_elf_u64_lo(Ph, al_wrap((Off + 8))),
            Pvaddr = xac_elf_u64_lo(Ph, al_wrap((Off + 16))),
            Pfsz = xac_elf_u64_lo(Ph, al_wrap((Off + 32))),
            Rx1 = case ((Rx =:= nil orelse Rx =:= []) andalso (Ptype =:= 1) andalso (not ((Pflags band 1) =:= 0))) of
                true -> al_cons(Poff, Pvaddr);
                false -> Rx
            end,
            Rw1 = case ((Rw =:= nil orelse Rw =:= []) andalso (Ptype =:= 1) andalso (not ((Pflags band 2) =:= 0))) of
                true -> al_cons(Poff, Pfsz);
                false -> Rw
            end,
            xac_elf_scan_phdrs(Ph, al_wrap((Idx + 1)), Phnum, Phent, Rx1, Rw1)
    end.

%% Clamp and align compile-time `--gc-size` into `[65536, 1073741824]` (4 KiB on x86-64, 64 KiB on AArch64).
% local
% -spec xac_clamp_elf_gc_size(string(), boolean()) -> integer().
xac_clamp_elf_gc_size(Raw, IsA64) ->
    V0 = xac_parse_uint(Raw),
    V1 = case (V0 =:= nil orelse V0 =:= []) of
        true -> 65536;
        false -> case (V0 < 65536) of
            true -> 65536;
            false -> case (V0 > 1073741824) of
                true -> 1073741824;
                false -> V0
            end
        end
    end,
    V2 = case al_truthy(IsA64) of
        true -> (al_wrap((V1 + 65535)) band -65536);
        false -> (al_wrap((V1 + 4095)) band -4096)
    end,
    case (V2 > 1073741824) of
        true -> 1073741824;
        false -> V2
    end.

%% Patch an open ELF64 executable fd in place with compile-time `--gc-size` (x86-64 `rt_semi_size`, AArch64 `rt_semi_size` + `_start` x21).
% local
% !caps: !fs
% -spec xac_patch_elf_gc_size_fd(integer(), string()) -> xac_result(string()).
xac_patch_elf_gc_size_fd(Fd, GcszS) ->
    Hdr = fd_pread(Fd, 64, 0),
    case ((al_len(Hdr) < 64) orelse
        (not (al_at(Hdr, 0) =:= 127)) orelse
        (not (al_at(Hdr, 1) =:= 69)) orelse
        (not (al_at(Hdr, 2) =:= 76)) orelse
        (not (al_at(Hdr, 3) =:= 70)) orelse
        (not (al_at(Hdr, 4) =:= 2))) of
        true -> al_cons(nil, "cannot apply --gc-size: output is not an ELF64 executable");
        false ->
            Mach = xac_elf_u16(Hdr, 18),
            IsA64 = (Mach =:= 183),
            EEntry = xac_elf_u64_lo(Hdr, 24),
            Phoff = xac_elf_u64_lo(Hdr, 32),
            Phent = xac_elf_u16(Hdr, 54),
            Phnum = xac_elf_u16(Hdr, 56),
            case (((not (Mach =:= 62)) andalso (not al_truthy(IsA64))) orelse
                (Phent < 56) orelse
                (Phnum =< 0) orelse
                (Phnum > 64)) of
                true -> al_cons(nil, "cannot apply --gc-size: unsupported ELF64 header layout");
                false ->
                    Ph = fd_pread(Fd, al_wrap((Phent * Phnum)), Phoff),
                    Segs = case (al_len(Ph) < al_wrap((Phent * Phnum))) of
                        true -> [nil];
                        false -> xac_elf_scan_phdrs(Ph, 0, Phnum, Phent, nil, nil)
                    end,
                    Rx = al_car(Segs),
                    Rw = al_cdr(Segs),
                    case ((Rx =:= nil orelse Rx =:= []) orelse (Rw =:= nil orelse Rw =:= [])) of
                        true -> al_cons(nil, "cannot apply --gc-size: missing ELF64 PT_LOAD segments");
                        false ->
                            RwOff = al_car(Rw),
                            RwSz = al_cdr(Rw),
                            SemiRel = xac_elf_find_semi(xac_elf_semi_seg(Fd, RwOff, RwSz, IsA64), IsA64),
                            case (SemiRel < 0) of
                                true -> al_cons(nil, "cannot apply --gc-size: rt_semi_size slot not found in ELF64 image");
                                false ->
                                    Sz = xac_clamp_elf_gc_size(GcszS, IsA64),
                                    SzBytes = bytes_concat([bytes_u32((Sz band 4294967295)), bytes_u32(0)]),
                                    W1 = fd_pwrite(Fd, SzBytes, al_wrap((RwOff + SemiRel))),
                                    case (not (W1 =:= 8)) of
                                        true -> al_cons(nil, "cannot apply --gc-size: failed writing rt_semi_size");
                                        false -> case (not al_truthy(IsA64)) of
                                            true -> al_cons(true, "");
                                            false -> EntryOff = al_wrap((al_car(Rx) + al_wrap((EEntry - al_cdr(Rx))))),
                                            Chunk = fd_pread(Fd, 256, EntryOff),
                                            Mrel = case (xac_elf_find_a64_movz(Chunk, 56) =:= 56) of
                                                true -> 56;
                                                false -> xac_elf_find_a64_movz(Chunk, 0)
                                            end,
                                            case (Mrel < 0) of
                                                true -> al_cons(nil, "cannot apply --gc-size: AArch64 _start nursery immediate not found");
                                                false ->
                                                    K = (Sz bsr 16),
                                                    Insn = (3533701141 bor al_wrap(((K band 65535) bsl 5))),
                                                    W2 = fd_pwrite(Fd, bytes_u32(Insn), al_wrap((EntryOff + Mrel))),
                                                    case (W2 =:= 4) of
                                                        true -> al_cons(true, "");
                                                        false -> al_cons(nil, "cannot apply --gc-size: failed writing AArch64 _start nursery immediate")
                                                    end
                                            end
                                        end
                                    end
                            end
                    end
            end
    end.

%% Propagate compile-time `--gc-size` into a staged ELF64 executable without altering file permissions.
%% Uses portable `fd-open` flags 66 = O_RDWR (2) | O_NOFOLLOW (64) (`O_CREAT` is bit 4 in `rt_w1f_flags`).
% !caps: (!fs !try)
% -spec xac_patch_elf_gc_size(string(), string()) -> xac_result(string()).
xac_patch_elf_gc_size(BinPath, GcszS) ->
    Fd = fd_open(BinPath, 66, 0),
    case (Fd < 0) of
        true -> al_cons(nil, ("cannot open staged ELF for --gc-size propagation: " ++ BinPath));
        false ->
            Tr = al_try(fun() -> xac_patch_elf_gc_size_fd(Fd, GcszS) end),
            _Cl = fd_close(Fd),
            case (al_at(Tr, 0) =:= ok) of
                true -> al_at(Tr, 1);
                false -> al_cons(nil, ("failed applying --gc-size to ELF64 output: " ++ al_str(al_at(Tr, 1))))
            end
    end.

%% Clamp and align compile-time `--gc-max-heap` into `[65536, 4294967296]` and return 4 KiB units `16..1048576`.
% local
% -spec xac_clamp_elf_max_heap_4k(string(), boolean()) -> integer().
xac_clamp_elf_max_heap_4k(Raw, IsA64) ->
    V0 = xac_parse_uint(Raw),
    V1 = case (V0 =:= nil orelse V0 =:= []) of
        true -> 65536;
        false -> case (V0 < 65536) of
            true -> 65536;
            false -> case (V0 > 4294967296) of
                true -> 4294967296;
                false -> V0
            end
        end
    end,
    V2 = case al_truthy(IsA64) of
        true -> (al_wrap((V1 + 16383)) band -16384);
        false -> (al_wrap((V1 + 4095)) band -4096)
    end,
    V3 = case (V2 > 4294967296) of
        true -> 4294967296;
        false -> V2
    end,
    (V3 bsr 12).

%% Scan ELF64 program headers for the first executable PT_LOAD segment `(p_offset . p_filesz)`, or nil.
% local
% -spec xac_elf_find_rx_span(string(), integer(), integer(), integer()) -> any().
xac_elf_find_rx_span(Ph, Idx, Phnum, Phent) ->
    case (Idx >= Phnum) of
        true -> nil;
        false ->
            Off = al_wrap((Idx * Phent)),
            Ptype = xac_elf_u32(Ph, Off),
            Pflags = xac_elf_u32(Ph, al_wrap((Off + 4))),
            case ((Ptype =:= 1) andalso (not ((Pflags band 1) =:= 0))) of
                true -> al_cons(xac_elf_u64_lo(Ph, al_wrap((Off + 8))), xac_elf_u64_lo(Ph, al_wrap((Off + 32))));
                false -> xac_elf_find_rx_span(Ph, al_wrap((Idx + 1)), Phnum, Phent)
            end
    end.

%% Find a unique paired `rt_w1s_baked_max_heap` constant pair (`n1` followed by `n2` within `[min-gap, max-gap]`) in `seg`.
%% Returns offset (>= 0), -1 if dead-stripped (zero matches), or -2 if ambiguous (multiple matches).
% local
% -spec xac_elf_find_mh_loop(string(), string(), string(), integer(), integer(), boolean(), integer(), integer()) -> integer().
xac_elf_find_mh_loop(Seg, N1, N2, MinGap, MaxGap, Align4, Pos, Found) ->
    P = string_find(Seg, N1, Pos),
    case (P < 0) of
        true -> Found;
        false ->
            Hi = al_wrap((P + MaxGap)),
            HiC = case (Hi > al_len(Seg)) of
                true -> al_len(Seg);
                false -> Hi
            end,
            Lo = al_wrap((P + MinGap)),
            Ok = (((not al_truthy(Align4)) orelse ((P band 3) =:= 0)) andalso
                (Lo < HiC) andalso
                (string_find(Seg, N2, Lo) >= Lo) andalso
                (string_find(Seg, N2, Lo) =< al_wrap((HiC - al_len(N2))))),
            case (al_truthy(Ok) andalso (Found >= 0)) of
                true -> -2;
                false -> case al_truthy(Ok) of
                    true -> xac_elf_find_mh_loop(Seg, N1, N2, MinGap, MaxGap, Align4, al_wrap((P + 1)), P);
                    false -> xac_elf_find_mh_loop(Seg, N1, N2, MinGap, MaxGap, Align4, al_wrap((P + 1)), Found)
                end
            end
    end.

%% Patch an open ELF64 executable fd in place with compile-time `--gc-max-heap` in `rt_w1s_baked_max_heap`.
% local
% !caps: !fs
% -spec xac_patch_elf_max_heap_fd(integer(), string()) -> xac_result(string()).
xac_patch_elf_max_heap_fd(Fd, GcmhS) ->
    Hdr = fd_pread(Fd, 64, 0),
    case ((al_len(Hdr) < 64) orelse
        (not (al_at(Hdr, 0) =:= 127)) orelse
        (not (al_at(Hdr, 1) =:= 69)) orelse
        (not (al_at(Hdr, 2) =:= 76)) orelse
        (not (al_at(Hdr, 3) =:= 70)) orelse
        (not (al_at(Hdr, 4) =:= 2))) of
        true -> al_cons(nil, "cannot apply --gc-max-heap: output is not an ELF64 executable");
        false ->
            Mach = xac_elf_u16(Hdr, 18),
            IsA64 = (Mach =:= 183),
            Phoff = xac_elf_u64_lo(Hdr, 32),
            Phent = xac_elf_u16(Hdr, 54),
            Phnum = xac_elf_u16(Hdr, 56),
            case (((not (Mach =:= 62)) andalso (not al_truthy(IsA64))) orelse
                (Phent < 56) orelse
                (Phnum =< 0) orelse
                (Phnum > 64)) of
                true -> al_cons(nil, "cannot apply --gc-max-heap: unsupported ELF64 header layout");
                false ->
                    Ph = fd_pread(Fd, al_wrap((Phent * Phnum)), Phoff),
                    Rx = case (al_len(Ph) < al_wrap((Phent * Phnum))) of
                        true -> nil;
                        false -> xac_elf_find_rx_span(Ph, 0, Phnum, Phent)
                    end,
                    case (Rx =:= nil orelse Rx =:= []) of
                        true -> al_cons(nil, "cannot apply --gc-max-heap: missing executable PT_LOAD segment");
                        false ->
                            RxOff = al_car(Rx),
                            RxSz = case (al_cdr(Rx) > 134217728) of
                                true -> 134217728;
                                false -> al_cdr(Rx)
                            end,
                            Seg = fd_pread(Fd, RxSz, RxOff),
                            Raw4k = xac_clamp_elf_max_heap_4k(GcmhS, IsA64),
                            N1 = case al_truthy(IsA64) of
                                true -> bytes_concat([bytes_u32(3531604000), bytes_u32(4071271072), bytes_u32(4073302272), bytes_u32(4074850912)]);
                                false -> bytes_concat([bytes_byte(72), bytes_byte(184), bytes_u32(1431633921), bytes_u32(173231432)])
                            end,
                            N2 = case al_truthy(IsA64) of
                                true -> bytes_concat([bytes_u32(3531604032), bytes_u32(4071271072), bytes_u32(4073302272), bytes_u32(4074850912)]);
                                false -> bytes_concat([bytes_byte(72), bytes_byte(184), bytes_u32(1431633922), bytes_u32(173231432)])
                            end,
                            Pos = xac_elf_find_mh_loop(
                                Seg,
                                N1,
                                N2,
                                case al_truthy(IsA64) of
                                    true -> 16;
                                    false -> 10
                                end,
                                case al_truthy(IsA64) of
                                    true -> 44;
                                    false -> 36
                                end,
                                IsA64,
                                0,
                                -1
                            ),
                            case (Pos =:= -1) of
                                true -> al_cons(true, "");
                                false -> case (Pos < 0) of
                                    true -> al_cons(nil, "cannot apply --gc-max-heap: ambiguous rt_w1s_baked_max_heap site");
                                    false -> case al_truthy(IsA64) of
                                        true -> I0 = (3531603968 bor al_wrap(((Raw4k band 65535) bsl 5))),
                                        I1 = (4070572032 bor al_wrap((((Raw4k bsr 16) band 65535) bsl 5))),
                                        W = fd_pwrite(Fd, bytes_concat([bytes_u32(I0), bytes_u32(I1)]), al_wrap((RxOff + Pos))),
                                        case (W =:= 8) of
                                            true -> al_cons(true, "");
                                            false -> al_cons(nil, "cannot apply --gc-max-heap: failed patching AArch64 cap")
                                        end;
                                        false -> W_1 = fd_pwrite(Fd, bytes_u32(Raw4k), al_wrap((RxOff + al_wrap((Pos + 2))))),
                                        case (W_1 =:= 4) of
                                            true -> al_cons(true, "");
                                            false -> al_cons(nil, "cannot apply --gc-max-heap: failed patching x86-64 cap")
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Propagate compile-time `--gc-max-heap` into a staged ELF64 executable without altering file permissions.
% !caps: (!fs !try)
% -spec xac_patch_elf_max_heap(string(), string()) -> xac_result(string()).
xac_patch_elf_max_heap(BinPath, GcmhS) ->
    Fd = fd_open(BinPath, 66, 0),
    case (Fd < 0) of
        true -> al_cons(nil, ("cannot open staged ELF for --gc-max-heap propagation: " ++ BinPath));
        false ->
            Tr = al_try(fun() -> xac_patch_elf_max_heap_fd(Fd, GcmhS) end),
            _Cl = fd_close(Fd),
            case (al_at(Tr, 0) =:= ok) of
                true -> al_at(Tr, 1);
                false -> al_cons(nil, ("failed applying --gc-max-heap to ELF64 output: " ++ al_str(al_at(Tr, 1))))
            end
    end.

%% Invoke ELF compilation, verify the non-empty staged regular output file via lstat, and publish it with known byte size.
% !caps: (!io !fs !exec !try)
% -spec xac_build_elf_as(xac_opts(), string(), string(), string(), integer(), boolean()) -> integer().
xac_build_elf_as(Opts, Compiler, BinPath, Bname, T0, EmitOk) ->
    Ex = xac_run_elf_compile(
        case al_truthy(maps:get("debug-info", Opts, nil)) of
            true -> al_put(Opts, "debug-spec", xac_debug_spec(Opts, Compiler));
            false -> Opts
        end,
        Compiler,
        BinPath
    ),
    Rc = al_nth(0, Ex),
    Out = al_nth(1, Ex),
    Err = al_nth(2, Ex),
    case (not (Rc =:= 0)) of
        true -> xac_emit_build_fail(Opts, Out, Err, Rc, "compiler failed", T0);
        false ->
            St = xac_try_lstat(BinPath),
            case ((St =:= nil orelse St =:= []) orelse
                al_truthy(al_nth(3, St)) orelse
                (not ((al_nth(2, St) band 61440) =:= 32768)) orelse
                (al_nth(0, St) =< 0)) of
                true ->
                    case al_truthy(maps:get("json", Opts, nil)) of
                        true -> xac_emit_json_err("compile", xac_pick_err_msg(Out, Err, "compiler produced no output"), 1, T0);
                        false ->
                            xac_forward_io(Out, Err),
                            xac_err("compiler produced no output")
                    end;
                false ->
                    GcszS = maps:get("gc-size", Opts, nil),
                    GcmhS = maps:get("gc-max-heap", Opts, nil),
                    Pr0 = case al_truthy(xac_pos_uint_str(GcszS)) of
                        true -> xac_patch_elf_gc_size(BinPath, GcszS);
                        false -> al_cons(true, "")
                    end,
                    Pr = case (al_truthy(al_car(Pr0)) andalso al_truthy(xac_pos_uint_str(GcmhS))) of
                        true -> xac_patch_elf_max_heap(BinPath, GcmhS);
                        false -> Pr0
                    end,
                    case al_null(al_car(Pr)) of
                        true -> xac_err_opts(Opts, "compile", al_cdr(Pr), 1, T0);
                        false -> xac_finish_build_sized(Opts, BinPath, Bname, Err, T0, EmitOk, al_nth(0, St))
                    end
            end
    end.

%% Compile an Alien source or manifest to an x86-64 ELF64 binary under the `x86-64` backend label.
% !caps: (!io !fs !exec !try)
% -spec xac_build_elf(xac_opts(), string(), string(), integer(), boolean()) -> integer().
xac_build_elf(Opts, Compiler, BinPath, T0, EmitOk) ->
    xac_build_elf_as(Opts, Compiler, BinPath, "x86-64", T0, EmitOk).

%% Check whether the requested build options are eligible for the warm AF_UNIX background compile daemon
%% (x86-64-linux ELF, without --out-obj/--link-*, XAO, `--gc-size`, `--gc-max-heap`, or profiling).
% -spec xac_fast_eligible_p(xac_opts()) -> boolean().
xac_fast_eligible_p(Opts) ->
    ((not al_null(maps:get("fast", Opts, nil))) andalso
        (not al_truthy(xac_non_x64_target_p(Opts))) andalso
        (not al_truthy(xac_obj_mode_p(Opts))) andalso
        al_null(maps:get("emit-air", Opts, nil)) andalso
        al_null(maps:get("emit-air-l", Opts, nil)) andalso
        al_null(maps:get("xao-cache", Opts, nil)) andalso
        al_null(maps:get("gc-size", Opts, nil)) andalso
        al_null(maps:get("gc-max-heap", Opts, nil)) andalso
        al_null(maps:get("verify-ir", Opts, nil)) andalso
        al_null(maps:get("opt-size", Opts, nil)) andalso
        (not (maps:get("fp-contract", Opts, nil) =:= "fast")) andalso
        al_null(maps:get("profile", Opts, nil)) andalso
        al_null(maps:get("debug-info", Opts, nil))).

%% Resolve the caller's physical working directory via getcwd(2) under xa-try, returning nil on failure.
% !caps: (!fs-ro !try)
% -spec xac_current_dir() -> any().
xac_current_dir() ->
    R = al_try(fun() -> sys_getcwd() end),
    case ((al_at(R, 0) =:= ok) andalso al_truthy(xac_abs_path_p(al_at(R, 1)))) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% Absolutize a relative path against the caller's working directory for daemon IPC requests.
% -spec xac_caller_path(any(), string()) -> string().
xac_caller_path(Cwd, Path) ->
    case al_truthy(xac_abs_path_p(Path)) of
        true -> Path;
        false -> xac_path_join(Cwd, Path)
    end.

%% Attempt a warm AF_UNIX compile-v2 RPC against a fingerprint-verified daemon, returning nil to fall back to cold compile.
%% Requests carry the explicit `--no-typecheck` slot (14 elements) and shake unless `--no-shake`, mirroring the cold
%% `xa-compile-air-m4b-*` entries.
% !caps: (!fs !exec !try)
% -spec xac_try_build_fast(xac_opts(), string(), string()) -> boolean().
xac_try_build_fast(Opts, Compiler, BinPath) ->
    Man = maps:get("manifest", Opts, nil),
    Src = case Man of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            maps:get("file", Opts, nil)
    end,
    Cwd = xac_current_dir(),
    Caps = al_map_get_or(Opts, "caps", "all"),
    Trace = maps:get("trace", Opts, nil),
    case ((Cwd =:= nil orelse Cwd =:= []) orelse
        al_truthy(xac_has_bad_ctrl_p(Src)) orelse
        al_truthy(xac_has_bad_ctrl_p(Cwd)) orelse
        al_truthy(xac_has_bad_ctrl_p(BinPath)) orelse
        al_truthy(xac_has_bad_ctrl_p(Caps)) orelse
        al_truthy(xac_has_bad_ctrl_p(Trace))) of
        true -> nil;
        false ->
            Endpoint = xac_daemon_client_endpoint(Opts, Compiler),
            case al_null(al_car(Endpoint)) of
                true -> nil;
                false ->
                    Sock = al_car(al_cdr(Endpoint)),
                    Fingerprint = al_cdr(al_cdr(Endpoint)),
                    case (not al_truthy(xac_daemon_matches_p(Sock, Fingerprint))) of
                        true -> nil;
                        false ->
                            NoTcPart = case al_truthy(maps:get("no-typecheck", Opts, nil)) of
                                true -> " t";
                                false -> case al_truthy(maps:get("strict-types", Opts, nil)) of
                                    true -> " strict";
                                    false -> " nil"
                                end
                            end,
                            Shk = al_null(maps:get("no-shake", Opts, nil)),
                            Req = bytes_concat(
                                [
                                    "(compile-v2 ",
                                    xac_lisp_str(xac_caller_path(Cwd, Src)),
                                    " ",
                                    xac_lisp_str(xac_caller_path(Cwd, BinPath)),
                                    " ",
                                    xac_lisp_str(Caps),
                                    " ",
                                    case al_truthy(Shk) of
                                        true -> "t";
                                        false -> "nil"
                                    end,
                                    " t ",
                                    case al_truthy(maps:get("o2", Opts, nil)) of
                                        true -> "t";
                                        false -> "nil"
                                    end,
                                    " ",
                                    case al_truthy(maps:get("check-contracts", Opts, nil)) of
                                        true -> "t";
                                        false -> "nil"
                                    end,
                                    " ",
                                    case al_truthy(Trace) of
                                        true -> xac_lisp_str(Trace);
                                        false -> "nil"
                                    end,
                                    " ",
                                    case al_truthy(Man) of
                                        true -> "t";
                                        false -> "nil"
                                    end,
                                    " nil ",
                                    xac_lisp_str(Fingerprint),
                                    " ",
                                    xac_lisp_str(Cwd),
                                    NoTcPart,
                                    ")"
                                ]
                            ),
                            Res = xac_ux_rpc(Sock, Req, "30s", "30000"),
                            case al_truthy(al_car(Res)) of
                                true ->
                                    case al_truthy(xac_starts_with_p(al_cdr(Res), "OK ")) of
                                        true ->
                                            xac_regular_file_p(BinPath);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end
    end.

%% Locate an external host tool (qemu) in standard system bin dirs or an owner-, mode- and ancestor-verified
%% ~/.local/bin (`xac-sh-trust-fns`); the bare name when neither has it.
% !caps: !exec
% -spec xac_resolve_ext_bin(string()) -> string().
xac_resolve_ext_bin(Name) ->
    ShCmd = (xac_sh_trust_fns() ++ "; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; for d in /usr/bin /bin /usr/local/bin; do p=\"$d/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; exit 0; fi; done; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\" && chk_hit \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac"),
    Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Name], ""),
    P = case (al_car(Ex) =:= 0) of
        true -> al_car(al_cdr(Ex));
        false -> ""
    end,
    case (al_len(P) > 0) of
        true -> P;
        false -> Name
    end.

%% Execute the built binary's --run/--call entrypoint (or direct standalone execution for --acr without --bin),
%% applying optional ALIEN_ACR_WORKERS and qemu-aarch64 emulation, and cleaning up temporary executables afterward.
% !caps: (!io !fs !exec !try)
% -spec xac_run_built(xac_opts(), string(), boolean(), string(), integer()) -> integer().
xac_run_built(Opts, BinPath, TmpBin, UsedBackend, T0) ->
    RunFn = maps:get("run", Opts, nil),
    AcrAutoRun = case al_truthy(maps:get("acr", Opts, nil)) of
        true ->
            case al_truthy(TmpBin) of true -> (RunFn =:= nil orelse RunFn =:= []); false -> nil end;
        false -> nil
    end,
    case ((RunFn =:= nil orelse RunFn =:= []) andalso (not al_truthy(AcrAutoRun))) of
        true ->
            case al_truthy(TmpBin) of
                true -> xac_safe_unlink(BinPath);
                false -> nil
            end,
            0;
        false ->
            NeedQemu = case al_truthy(maps:get("acr", Opts, nil)) of
                true ->
                    case al_truthy(xac_a64_target_p(Opts)) of
                        true ->
                            (not al_truthy(xac_jit_host_a64_p()));
                        false -> nil
                    end;
                false -> nil
            end,
            Qbin = case al_truthy(NeedQemu) of
                true -> xac_jit_find_qemu();
                false -> nil
            end,
            case (al_truthy(NeedQemu) andalso (Qbin =:= nil orelse Qbin =:= [])) of
                true ->
                    case al_truthy(TmpBin) of
                        true -> xac_safe_unlink(BinPath);
                        false -> nil
                    end,
                    xac_err_opts(
                        Opts,
                        "run",
                        "--acr --target aarch64-linux execution requires qemu-aarch64 (not found)",
                        1,
                        T0
                    );
                false ->
                    ExePath = case al_truthy(NeedQemu) of
                        true -> xac_jit_abs_comp(BinPath);
                        false -> xac_explicit_path(BinPath)
                    end,
                    BaseCmd = case (RunFn =:= nil orelse RunFn =:= []) of
                        true -> [ExePath];
                        false -> [ExePath, "--call", RunFn]
                    end,
                    Cmd0 = xac_append_run_flags(BaseCmd, Opts),
                    Cmd1 = case al_truthy(NeedQemu) of
                        true -> al_cons(Qbin, Cmd0);
                        false -> Cmd0
                    end,
                    AcrW = maps:get("acr-workers", Opts, nil),
                    Cmd = case (not (AcrW =:= nil orelse AcrW =:= [])) of
                        true -> ["/bin/sh" | ["-c" | ["ALIEN_ACR_WORKERS=\"$1\"; shift; export ALIEN_ACR_WORKERS; exec \"$@\"" | ["alien-acr" | al_cons(AcrW, Cmd1)]]]];
                        false -> Cmd1
                    end,
                    Ex = sys_exec(Cmd, ""),
                    Rc = al_nth(0, Ex),
                    Out = al_nth(1, Ex),
                    Err = al_nth(2, Ex),
                    Nrc = xac_norm_rc(Rc),
                    case al_truthy(maps:get("json", Opts, nil)) of
                        true ->
                            case (Rc =:= 0) of
                                true ->
                                    print(
                                        bytes_concat(
                                            [
                                                "{\"ok\":true,\"stage\":\"run\",\"bin\":",
                                                xac_json_str(
                                                    case al_truthy(TmpBin) of
                                                        true -> "";
                                                        false -> BinPath
                                                    end
                                                ),
                                                ",\"backend\":",
                                                xac_json_str(UsedBackend),
                                                ",\"stdout\":",
                                                xac_json_str(Out),
                                                ",\"stderr\":",
                                                xac_json_str(Err),
                                                ",\"rc\":0,\"ms\":",
                                                xac_format_ms((sys_time_ns() - T0)),
                                                "}"
                                            ]
                                        )
                                    );
                                false -> xac_emit_json_err("run", xac_pick_err_msg(Out, Err, "program exited with non-zero status"), Nrc, T0)
                            end;
                        false -> xac_forward_io(Out, Err)
                    end,
                    case al_truthy(TmpBin) of
                        true -> xac_safe_unlink(BinPath);
                        false -> nil
                    end,
                    Nrc
            end
    end.

%% Check whether --acr builds an object: Apple Mach-O, Android ELF64, or an x86-64-linux / aarch64-linux ELF64 object.
% -spec xac_acr_obj_target_p(xac_opts()) -> boolean().
xac_acr_obj_target_p(Opts) ->
    case xac_apple_target_p(Opts) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xac_android_target_p(Opts) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (al_truthy(xac_effective_lib_p(Opts)) orelse al_truthy(xac_obj_mode_p(Opts))) of
                        true ->
                            case (xac_target_name(Opts) =:= "x86-64-linux") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xac_a64_target_p(Opts)
                            end;
                        false -> nil
                    end
            end
    end.

%% Object format named in --acr object diagnostics ("a Mach-O" on Apple, "an ELF64" on Android).
% -spec xac_acr_obj_kind(xac_opts()) -> string().
xac_acr_obj_kind(Opts) ->
    case al_truthy(xac_apple_target_p(Opts)) of
        true -> "a Mach-O";
        false -> "an ELF64"
    end.

%% Compiler argv for an Apple or Android --acr object: the AArch64 ACR object compiler (Mach-O with the kqueue reactor on
%% Apple, ELF64 with the Linux epoll reactor and Bionic pthreads on aarch64-linux-android) or the tc-r15 x86-64 ACR
%% object compiler (x86-64-linux-android). iOS targets always build a library, like the stock object path.
% -spec xac_apple_acr_obj_argv(xac_opts(), string(), string()) -> xac_strlist().
xac_apple_acr_obj_argv(Opts, Compiler, ObjPath) ->
    Entry = case ((xac_target_name(Opts) =:= "x86-64-linux-android") orelse
        (xac_target_name(Opts) =:= "x86-64-linux")) of
        true -> "xa-acr-compile-x64-obj-cli";
        false -> "xa-acr-compile-a64-obj-cli"
    end,
    RBase = lists:reverse([Compiler, "--call", Entry]),
    RTc = xac_push_opt_flag(RBase, "--strict-types", maps:get("strict-types", Opts, nil)),
    R0 = ([ObjPath, "--out-obj", xac_target_name(Opts), "--target", "--"] ++ RTc),
    R1 = xac_push_opt_flag(R0, "--lib", xac_effective_lib_p(Opts)),
    R1f = xac_push_opt_flag(R1, "--freestanding", maps:get("freestanding", Opts, nil)),
    R2 = xac_push_opt_kv(R1f, "--lib-prefix", maps:get("lib-prefix", Opts, nil)),
    R2a = xac_push_opt_kv(R2, "--gc-size", maps:get("gc-size", Opts, nil)),
    R2b = xac_push_opt_kv(R2a, "--emit-header", maps:get("emit-header", Opts, nil)),
    R2c = xac_push_opt_kv(R2b, "--emit-modulemap", maps:get("emit-modulemap", Opts, nil)),
    R2s = xac_push_opt_flag(R2c, "--strict-c-abi", maps:get("strict-c-abi", Opts, nil)),
    LseF = case al_truthy(xac_any_a64_target_p(Opts)) of
        true -> xac_a64_lse_flag(Opts);
        false -> nil
    end,
    DpF = case al_truthy(xac_any_a64_target_p(Opts)) of
        true -> xac_a64_dotprod_flag(Opts);
        false -> nil
    end,
    R2d0 = case (not (LseF =:= nil orelse LseF =:= [])) of
        true -> al_cons(LseF, R2s);
        false -> R2s
    end,
    R2d = case (not (DpF =:= nil orelse DpF =:= [])) of
        true -> al_cons(DpF, R2d0);
        false -> R2d0
    end,
    Fpc = maps:get("fp-contract", Opts, nil),
    R2e = case (Fpc =:= nil orelse Fpc =:= []) of
        true -> R2d;
        false -> al_cons(("--fp-contract=" ++ Fpc), R2d)
    end,
    R3 = al_cons(xac_opt_flag(Opts), R2e),
    R4 = xac_push_opt_kv(R3, "--file", maps:get("file", Opts, nil)),
    lists:reverse(R4).

%% Build deterministic compiler argv for --out-obj compilation (and --link-* temp object emission).
% -spec xac_obj_compile_argv(xac_opts(), string(), string()) -> xac_strlist().
xac_obj_compile_argv(Opts, Compiler, ObjPath) ->
    case (al_truthy(maps:get("acr", Opts, nil)) andalso al_truthy(xac_acr_obj_target_p(Opts))) of
        true -> xac_apple_acr_obj_argv(Opts, Compiler, ObjPath);
        false -> xac_stock_obj_compile_argv(Opts, Compiler, ObjPath)
    end.

%% Build the stock-runtime compiler argv for --out-obj compilation.
% -spec xac_stock_obj_compile_argv(xac_opts(), string(), string()) -> xac_strlist().
xac_stock_obj_compile_argv(Opts, Compiler, ObjPath) ->
    R0 = lists:reverse([
    Compiler,
    "--call",
    "xa-compile-air-obj-cli",
    "--",
    "--target",
    xac_target_name(Opts),
    "--out-obj",
    ObjPath
]),
    R1 = xac_push_opt_flag(R0, "--lib", xac_effective_lib_p(Opts)),
    R1f = xac_push_opt_flag(R1, "--freestanding", maps:get("freestanding", Opts, nil)),
    R1t = xac_push_opt_kv(R1f, "--lib-tc", maps:get("lib-tc", Opts, nil)),
    R2 = xac_push_opt_kv(R1t, "--lib-prefix", maps:get("lib-prefix", Opts, nil)),
    R3a = xac_push_opt_kv(R2, "--emit-header", maps:get("emit-header", Opts, nil)),
    R3 = xac_push_opt_kv(R3a, "--emit-modulemap", maps:get("emit-modulemap", Opts, nil)),
    R4 = xac_push_opt_kv(R3, "--minos", maps:get("minos", Opts, nil)),
    R5 = xac_push_opt_kv(R4, "--sdk-version", maps:get("sdk-version", Opts, nil)),
    R5a = xac_push_opt_kv(R5, "--gc-size", maps:get("gc-size", Opts, nil)),
    R6 = al_cons(xac_opt_flag(Opts), R5a),
    R7 = xac_push_opt_kv(R6, "--caps", maps:get("caps", Opts, nil)),
    R8 = case al_truthy(maps:get("no-typecheck", Opts, nil)) of
        true -> al_cons("--no-typecheck", R7);
        false -> case al_truthy(maps:get("strict-types", Opts, nil)) of
            true -> al_cons("--strict-types", R7);
            false -> R7
        end
    end,
    R9 = al_cons(case al_truthy(maps:get("no-shake", Opts, nil)) of
    true -> "--no-shake";
    false -> "--shake"
end, R8),
    R10 = xac_push_opt_flag(
        xac_push_opt_flag(
            xac_push_opt_flag(
                xac_push_opt_flag(R9, "--strict-c-abi", maps:get("strict-c-abi", Opts, nil)),
                "--win64-leaf-tier2",
                maps:get("win64-leaf-tier2", Opts, nil)
            ),
            "--check-contracts",
            maps:get("check-contracts", Opts, nil)
        ),
        "--verify-ir",
        maps:get("verify-ir", Opts, nil)
    ),
    LseF = xac_a64_lse_flag(Opts),
    DpF = xac_a64_dotprod_flag(Opts),
    R10l = case (not (LseF =:= nil orelse LseF =:= [])) of
        true -> al_cons(LseF, R10);
        false -> R10
    end,
    R10a = xac_push_wasm_flags(
        Opts,
        case (not (DpF =:= nil orelse DpF =:= [])) of
            true -> al_cons(DpF, R10l);
            false -> R10l
        end
    ),
    Fpc = maps:get("fp-contract", Opts, nil),
    R10b = case (Fpc =:= nil orelse Fpc =:= []) of
        true -> R10a;
        false -> al_cons(("--fp-contract=" ++ Fpc), R10a)
    end,
    Man = maps:get("manifest", Opts, nil),
    R10c = xac_push_opt_kv(
        xac_push_opt_kv(R10b, "--mod-cache", maps:get("_mc-dir", Opts, nil)),
        "--mod-cache-comp-fp",
        maps:get("_mc-comp-fp", Opts, nil)
    ),
    R11 = case (not (Man =:= nil orelse Man =:= [])) of
        true -> xac_push_opt_kv(R10c, "--aln-manifest", Man);
        false -> xac_push_opt_kv(R10c, "--file", maps:get("file", Opts, nil))
    end,
    lists:reverse(xac_debug_obj_flags(maps:get("debug-parts", Opts, nil), R11)).

%% Prefix each item in a reversed list with pfx in original CLI order (e.g. "-L" or "-l").
% -spec xac_prefix_link_args_loop(xac_strlist(), string(), xac_strlist()) -> xac_strlist().
xac_prefix_link_args_loop(Items, Pfx, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false -> xac_prefix_link_args_loop(al_cdr(Items), Pfx, al_cons((Pfx ++ al_car(Items)), Acc))
    end.

%% Locate a host linking tool (cc or ar) in vetted system/user directories, returning its path or nil.
% !caps: (!fs-ro !exec !try)
% -spec xac_find_host_bin(string()) -> any().
xac_find_host_bin(Name) ->
    xac_jit_find_qemu_one(Name).

%% Return the Android NDK clang driver name for the selected target and --android-api (e.g. aarch64-linux-android26-clang).
% -spec xac_android_clang_name(xac_opts()) -> string().
xac_android_clang_name(Opts) ->
    Arch = case (maps:get("target", Opts, nil) =:= "x86-64-linux-android") of
        true -> "x86_64";
        false -> "aarch64"
    end,
    (Arch ++ "-linux-android" ++ xac_android_api(Opts) ++ "-clang").

%% Probe one NDK root env var for toolchains/llvm/prebuilt/linux-x86_64/bin/<name>, returning a vetted path or nil.
% !caps: (!fs-ro !exec !try)
% -spec xac_ndk_env_probe(string(), string()) -> any().
xac_ndk_env_probe(Var, Name) ->
    Root = xac_getenv(Var),
    case ((Root =:= nil orelse Root =:= []) orelse
        (al_len(Root) =:= 0) orelse
        (not al_truthy(xac_abs_path_p(Root)))) of
        true -> nil;
        false ->
            P = xac_path_join(Root, ("toolchains/llvm/prebuilt/linux-x86_64/bin/" ++ Name)),
            case (al_truthy(xac_regular_file_p(P)) andalso al_truthy(xac_executable_p(P))) of
                true -> P;
                false -> nil
            end
    end.

%% Locate the Android NDK clang driver via ANDROID_NDK_HOME/ANDROID_NDK_ROOT/ANDROID_NDK or vetted PATH dirs.
% !caps: (!fs-ro !exec !try)
% -spec xac_find_android_clang(xac_opts()) -> any().
xac_find_android_clang(Opts) ->
    Name = xac_android_clang_name(Opts),
    P1 = xac_ndk_env_probe("ANDROID_NDK_HOME", Name),
    P2 = case (P1 =:= nil orelse P1 =:= []) of
        true -> xac_ndk_env_probe("ANDROID_NDK_ROOT", Name);
        false -> P1
    end,
    P3 = case (P2 =:= nil orelse P2 =:= []) of
        true -> xac_ndk_env_probe("ANDROID_NDK", Name);
        false -> P2
    end,
    case (P3 =:= nil orelse P3 =:= []) of
        true -> xac_find_host_bin(Name);
        false -> P3
    end.

%% Locate a Windows COFF linker (lld-link preferred, then link.exe), returning its path or nil.
% !caps: (!fs-ro !exec !try)
% -spec xac_find_win_linker() -> any().
xac_find_win_linker() ->
    L1 = xac_find_host_bin("lld-link"),
    case (L1 =:= nil orelse L1 =:= []) of
        true -> xac_find_host_bin("link.exe");
        false -> L1
    end.

%% Return t when an archiver path names llvm-ar (so Apple archives get `--format=darwin` and a symbol table).
% -spec xac_llvm_ar_path_p(string()) -> boolean().
xac_llvm_ar_path_p(P) ->
    (string_find(P, "llvm-ar", 0) >= 0).

%% Locate an archiver that writes a Darwin-format symbol table for Apple --link-staticlib: $LLVM_AR (absolute llvm-ar),
%% llvm-ar in vetted dirs, else the host BSD ar only on a macOS host; nil when none qualifies (GNU ar cannot index Mach-O).
% !caps: (!fs-ro !exec !try)
% -spec xac_find_apple_ar() -> any().
xac_find_apple_ar() ->
    Ev = xac_getenv("LLVM_AR"),
    P1 = case (is_list(Ev) andalso
        al_truthy(xac_abs_path_p(Ev)) andalso
        al_truthy(xac_llvm_ar_path_p(Ev)) andalso
        al_truthy(xac_regular_file_p(Ev)) andalso
        al_truthy(xac_executable_p(Ev))) of
        true -> Ev;
        false -> nil
    end,
    P2 = case (P1 =:= nil orelse P1 =:= []) of
        true -> xac_find_host_bin("llvm-ar");
        false -> P1
    end,
    case ((P2 =:= nil orelse P2 =:= []) andalso al_truthy(xac_host_darwin_p())) of
        true -> xac_find_host_bin("ar");
        false -> P2
    end.

%% Return the active link mode label (link-staticlib, link-shared, link-exe) or nil.
% -spec xac_link_mode(xac_opts()) -> any().
xac_link_mode(Opts) ->
    case (not al_null(maps:get("link-staticlib", Opts, nil))) of
        true -> "link-staticlib";
        false -> case (not al_null(maps:get("link-shared", Opts, nil))) of
            true -> "link-shared";
            false -> case (not al_null(maps:get("link-exe", Opts, nil))) of
                true -> "link-exe";
                false -> nil
            end
        end
    end.

%% Shell-quote each argv entry in order for a copy-pasteable diagnostic command line.
% -spec xac_argv_quote_loop(xac_strlist(), xac_strlist()) -> xac_strlist().
xac_argv_quote_loop(Argv, Acc) ->
    case (Argv =:= nil orelse Argv =:= []) of
        true -> lists:reverse(Acc);
        false -> xac_argv_quote_loop(al_cdr(Argv), al_cons(xac_sh_quote(al_car(Argv)), Acc))
    end.

%% Render an argv list as a single shell-quoted command line for diagnostics.
% -spec xac_argv_to_cmdline(xac_strlist()) -> string().
xac_argv_to_cmdline(Argv) ->
    string_join(xac_argv_quote_loop(Argv, nil), " ").

%% Check that the host or cross linker/archiver required by --link-exe/--link-shared/--link-staticlib exists.
%% Android needs the NDK clang driver and Windows needs lld-link/link.exe; missing tools fail with the exact command.
% !caps: (!fs-ro !exec !try)
% -spec xac_preflight_link_tool(xac_opts()) -> xac_result(any()).
xac_preflight_link_tool(Opts) ->
    Mode = xac_link_mode(Opts),
    Tgt = xac_target_name(Opts),
    Dest = case maps:get("link-exe", Opts, nil) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case maps:get("link-shared", Opts, nil) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    maps:get("link-staticlib", Opts, nil)
            end
    end,
    case (Mode =:= nil orelse Mode =:= []) of
        true -> [true];
        false -> case ((Mode =:= "link-staticlib") andalso al_truthy(xac_apple_target_p(Opts))) of
            true -> Ar = xac_find_apple_ar(),
            case (Ar =:= nil orelse Ar =:= []) of
                true -> al_cons(nil, ("--link-staticlib for " ++ Tgt ++ " requires llvm-ar (Darwin-format archive symbol table; GNU ar cannot index Mach-O):" ++ " set LLVM_AR=/abs/path/llvm-ar or install llvm-ar on PATH; exact command: " ++ xac_argv_to_cmdline(xac_build_host_link_argv(Opts, "llvm-ar", "<staged>/out.o", Dest))));
                false -> al_cons(true, Ar)
            end;
            false -> case (Mode =:= "link-staticlib") of
                true -> Ar_1 = xac_find_host_bin("ar"),
                case (Ar_1 =:= nil orelse Ar_1 =:= []) of
                    true -> al_cons(nil, "--link-staticlib requires host archiver 'ar' (not found on PATH)");
                    false -> al_cons(true, Ar_1)
                end;
                false -> case al_truthy(xac_android_target_p(Opts)) of
                    true -> Name = xac_android_clang_name(Opts),
                    Cl = xac_find_android_clang(Opts),
                    case (Cl =:= nil orelse Cl =:= []) of
                        true -> al_cons(nil, ("--" ++ Mode ++ " for " ++ Tgt ++ " requires Android NDK clang '" ++ Name ++ "' (not found on PATH or under $ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin);" ++ " exact command: " ++ xac_argv_to_cmdline(xac_build_host_link_argv(Opts, Name, "<staged>/out.o", Dest))));
                        false -> al_cons(true, Cl)
                    end;
                    false -> case al_truthy(xac_windows_target_p(Opts)) of
                        true -> Ln = xac_find_win_linker(),
                        case (Ln =:= nil orelse Ln =:= []) of
                            true -> al_cons(nil, ("--" ++ Mode ++ " for " ++ Tgt ++ " requires lld-link or link.exe (not found on PATH);" ++ " exact command: " ++ xac_argv_to_cmdline(xac_build_host_link_argv(Opts, "lld-link", "<staged>/out.obj", Dest))));
                            false -> al_cons(true, Ln)
                        end;
                        false -> Cc = case al_truthy(xac_apple_target_p(Opts)) of
                            true -> xac_find_apple_cc();
                            false -> xac_find_host_bin("cc")
                        end,
                        case (Cc =:= nil orelse Cc =:= []) of
                            true -> al_cons(nil, ("--" ++ Mode ++ " requires host C compiler 'cc' (not found on PATH)"));
                            false -> al_cons(true, Cc)
                        end
                    end
                end
            end
        end
    end.

%% Host C driver for Apple links: $CC when it names a vetted absolute executable or a bare tool name found by
%% `xac-find-host-bin` (as `cc` is), else `cc` (Apple clang on macOS; SDKROOT reaches it through the environment).
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_find_apple_cc() -> any().
xac_find_apple_cc() ->
    Ev = xac_getenv("CC"),
    Hit = case ((Ev =:= nil orelse Ev =:= []) orelse
        (al_len(Ev) =:= 0) orelse
        al_truthy(xac_has_bad_path_ctrl_p(Ev))) of
        true -> nil;
        false -> case al_truthy(xac_abs_path_p(Ev)) of
            true -> case al_truthy(xac_jit_safe_exec_p(Ev)) of
                true -> Ev;
                false -> nil
            end;
            false -> case (string_find(Ev, "/", 0) >= 0) of
                true -> nil;
                false -> xac_find_host_bin(Ev)
            end
        end
    end,
    case (Hit =:= nil orelse Hit =:= []) of
        true -> xac_find_host_bin("cc");
        false -> Hit
    end.

%% Prefix each item in a reversed list with pfx and append sfx in original CLI order (Windows /libpath: and .lib).
% -spec xac_wrap_link_args_loop(xac_strlist(), string(), string(), xac_strlist()) -> xac_strlist().
xac_wrap_link_args_loop(Items, Pfx, Sfx, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false -> xac_wrap_link_args_loop(al_cdr(Items), Pfx, Sfx, al_cons((Pfx ++ al_car(Items) ++ Sfx), Acc))
    end.

%% Build Windows lld-link/link.exe argv for a DLL (/dll /noentry) or console EXE against the staged COFF object.
% -spec xac_build_win_link_argv(xac_opts(), string(), string(), string()) -> xac_strlist().
xac_build_win_link_argv(Opts, Tool, ObjPath, OutPath) ->
    DirArgs = xac_wrap_link_args_loop(al_map_get_or(Opts, "link-dirs-rev", nil), "/libpath:", "", nil),
    LibArgs = xac_wrap_link_args_loop(al_map_get_or(Opts, "link-libs-rev", nil), "", ".lib", nil),
    SysLibs = ["kernel32.lib", "ws2_32.lib", "bcrypt.lib"],
    Head = case (not al_null(maps:get("link-shared", Opts, nil))) of
        true -> [Tool, "/nologo", "/dll", "/noentry", ("/out:" ++ OutPath), ObjPath];
        false -> [Tool, "/nologo", "/subsystem:console", ("/out:" ++ OutPath), ObjPath]
    end,
    append(
        Head,
        DirArgs,
        LibArgs,
        SysLibs,
        case (not al_null(maps:get("link-shared", Opts, nil))) of
            true -> nil;
            false -> ["libcmt.lib"]
        end
    ).

%% Build linker argv for --link-exe, --link-shared, or --link-staticlib against a staged object file
%% (host cc on Linux/Apple, NDK clang on Android, lld-link/link.exe on Windows, ar for static archives).
% -spec xac_build_host_link_argv(xac_opts(), string(), string(), string()) -> xac_strlist().
xac_build_host_link_argv(Opts, Tool, ObjPath, OutPath) ->
    DirArgs = xac_prefix_link_args_loop(al_map_get_or(Opts, "link-dirs-rev", nil), "-L", nil),
    LibArgs = xac_prefix_link_args_loop(al_map_get_or(Opts, "link-libs-rev", nil), "-l", nil),
    Apple = xac_apple_target_p(Opts),
    Android = xac_android_target_p(Opts),
    case ((not al_null(maps:get("link-staticlib", Opts, nil))) andalso
        al_truthy(Apple) andalso
        al_truthy(xac_llvm_ar_path_p(Tool))) of
        true -> [Tool, "rcsD", "--format=darwin", OutPath, ObjPath];
        false -> case (not al_null(maps:get("link-staticlib", Opts, nil))) of
            true -> [Tool, "rcs", OutPath, ObjPath];
            false -> case al_truthy(xac_windows_target_p(Opts)) of
                true -> xac_build_win_link_argv(Opts, Tool, ObjPath, OutPath);
                false -> case (not al_null(maps:get("link-shared", Opts, nil))) of
                    true -> Head = case al_truthy(Apple) of
                        true -> append([Tool, "-dynamiclib"], xac_darwin_link_arch_args(Opts), [ObjPath]);
                        false -> case al_truthy(Android) of
                            true -> ([Tool, "-shared", ObjPath] ++ xac_android_shared_args(Opts));
                            false -> ([Tool, "-shared", ObjPath, "-pthread"] ++ xac_soname_args(Opts))
                        end
                    end,
                    append(
                        Head,
                        DirArgs,
                        LibArgs,
                        case al_truthy(Android) of
                            true -> ["-llog", "-o", OutPath];
                            false -> ["-o", OutPath]
                        end
                    );
                    false -> Head_1 = case al_truthy(Apple) of
                        true -> append([Tool], xac_darwin_link_arch_args(Opts), [ObjPath]);
                        false -> case al_truthy(Android) of
                            true -> [Tool, ObjPath];
                            false -> [Tool, ObjPath, "-pthread"]
                        end
                    end,
                    append(
                        Head_1,
                        DirArgs,
                        LibArgs,
                        ["-o", OutPath],
                        case al_truthy(xac_darwin_target_p(Opts)) of
                            true -> ["-lpthread", "-lm"];
                            false -> nil
                        end
                    )
                end
            end
        end
    end.

%% Return the final path component of a POSIX path (the whole path when it has no slash).
% local
% -spec xac_path_basename(string()) -> string().
xac_path_basename(Path) ->
    al_sub(Path, al_wrap((xac_last_slash(Path, al_wrap((al_len(Path) - 1))) + 1)), al_len(Path)).

%% Return t when every byte from i on is in the portable DT_SONAME set [A-Za-z0-9._+-] (no '/', ',', blanks or controls).
% local
% -spec xac_soname_chars_ok_p(string(), integer()) -> boolean().
xac_soname_chars_ok_p(S, I) ->
    case (I >= al_len(S)) of
        true -> true;
        false ->
            C = al_at(S, I),
            case (((C >= 48) andalso (C =< 57)) orelse
                ((C >= 65) andalso (C =< 90)) orelse
                ((C >= 97) andalso (C =< 122)) orelse
                (C =:= 46) orelse
                (C =:= 95) orelse
                (C =:= 43) orelse
                (C =:= 45)) of
                true -> xac_soname_chars_ok_p(S, al_wrap((I + 1)));
                false -> nil
            end
    end.

%% DT_SONAME of an ELF --link-shared output: --soname when given, else the --link-shared basename on Android
%% (Bionic's loader and Gradle jniLibs resolve libraries by soname); nil when the link sets no soname.
% -spec xac_link_soname(xac_opts()) -> any().
xac_link_soname(Opts) ->
    Explicit = maps:get("soname", Opts, nil),
    Dest = maps:get("link-shared", Opts, nil),
    case (not (Explicit =:= nil orelse Explicit =:= [])) of
        true -> Explicit;
        false -> case ((not (Dest =:= nil orelse Dest =:= [])) andalso al_truthy(xac_android_target_p(Opts))) of
            true -> xac_path_basename(Dest);
            false -> nil
        end
    end.

%% Diagnostic for an unusable --soname (or derived Android soname), or nil: it needs an ELF --link-shared output
%% and 1..255 portable bytes other than "." and "..".
% -spec xac_soname_err(xac_opts()) -> any().
xac_soname_err(Opts) ->
    So = xac_link_soname(Opts),
    Explicit = (not al_null(maps:get("soname", Opts, nil))),
    case (al_truthy(Explicit) andalso al_null(maps:get("link-shared", Opts, nil))) of
        true -> "--soname requires --link-shared";
        false -> case (al_truthy(Explicit) andalso
            (al_truthy(xac_apple_target_p(Opts)) orelse
                al_truthy(xac_windows_target_p(Opts)) orelse
                al_truthy(xac_wasm_target_p(Opts)))) of
            true -> "--soname applies only to ELF (Linux / Android) --link-shared outputs";
            false -> case (So =:= nil orelse So =:= []) of
                true -> nil;
                false -> case ((al_len(So) =:= 0) orelse
                    (al_len(So) > 255) orelse
                    (So =:= ".") orelse
                    (So =:= "..") orelse
                    (not al_truthy(xac_soname_chars_ok_p(So, 0)))) of
                    true -> ("invalid " ++ case al_truthy(Explicit) of
    true -> "--soname";
    false -> "Android soname derived from the --link-shared file name"
end ++ " value: '" ++ So ++ "' (expected 1..255 bytes of [A-Za-z0-9._+-]" ++ case al_truthy(Explicit) of
    true -> ")";
    false -> "; pass --soname <name>)"
end);
                    false -> nil
                end
            end
        end
    end.

%% `-Xlinker -soname -Xlinker <name>` (the -Wl, form would split a name on commas), or nil without a soname.
% local
% -spec xac_soname_args(xac_opts()) -> xac_strlist().
xac_soname_args(Opts) ->
    So = xac_link_soname(Opts),
    case (So =:= nil orelse So =:= []) of
        true -> nil;
        false -> ["-Xlinker", "-soname", "-Xlinker", So]
    end.

%% Android .so hardening flags: DT_SONAME, a non-executable PT_GNU_STACK and a hard link error on any text
%% relocation (DF_TEXTREL), which Android 6.0+ refuses to load for 64-bit libraries.
% local
% -spec xac_android_shared_args(xac_opts()) -> xac_strlist().
xac_android_shared_args(Opts) ->
    (xac_soname_args(Opts) ++ ["-Wl,-z,noexecstack", "-Wl,-z,text"]).

%% clang driver flags pinning a macOS link to arm64 and to the object's LC_BUILD_VERSION minos (--minos, else 14.0), so
%% ld64 never warns that the object targets a newer macOS than the link; iOS links keep the toolchain defaults.
% local
% -spec xac_darwin_link_arch_args(xac_opts()) -> xac_strlist().
xac_darwin_link_arch_args(Opts) ->
    case al_truthy(xac_darwin_target_p(Opts)) of
        true -> ["-arch", "arm64", ("-mmacosx-version-min=" ++ al_map_get_or(Opts, "minos", "14.0"))];
        false -> nil
    end.

%% Return the staged object filename matching the target's object format (out.o, out.obj, or out.wasm).
% -spec xac_staged_obj_name(xac_opts()) -> string().
xac_staged_obj_name(Opts) ->
    case al_truthy(xac_windows_target_p(Opts)) of
        true -> "out.obj";
        false -> case al_truthy(xac_wasm_target_p(Opts)) of
            true -> "out.wasm";
            false -> "out.o"
        end
    end.

%% Print the exact Android NDK / Windows cross-link command line to stderr before running it (skipped under --json).
% !caps: (!io !fs)
% -spec xac_echo_cross_link_cmd(xac_opts(), xac_strlist()) -> any().
xac_echo_cross_link_cmd(Opts, Argv) ->
    case (al_null(maps:get("json", Opts, nil)) andalso
        al_null(maps:get("link-staticlib", Opts, nil)) andalso
        (al_truthy(xac_android_target_p(Opts)) orelse al_truthy(xac_windows_target_p(Opts)))) of
        true -> xac_write_stderr(("xa_cli: link: " ++ xac_argv_to_cmdline(Argv) ++ "\n"));
        false -> nil
    end.

%% Compile to a staged .o file and either publish --out-obj or invoke host cc/ar for --link-exe/--link-shared/--link-staticlib.
%% A native macOS `darwin-tmp-link` build links into a private temporary directory that is removed afterwards.
% !caps: (!io !fs !exec !try)
% -spec xac_do_compile_obj(xac_opts(), string(), integer()) -> integer().
xac_do_compile_obj(Opts, Compiler, T0) ->
    case al_truthy(maps:get("darwin-tmp-link", Opts, nil)) of
        true ->
            xac_let_ok_with(
                e(xac_err_opts(Opts, "compile", e, 1, T0)),
                (dir(xac_mktemp_dir("xa_cli_bin")))(),
                begin
                    Rc = xac_do_compile_obj_at(al_put(Opts, "link-exe", xac_path_join(dir, "a.out")), Compiler, T0),
                    xac_rm_temp_dir(dir),
                    Rc
                end
            );
        false -> xac_do_compile_obj_at(Opts, Compiler, T0)
    end.

%% Host dsymutil tool for Apple `-g` links: `$DSYMUTIL` when vetted, else `dsymutil` on PATH.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_find_apple_dsymutil() -> any().
xac_find_apple_dsymutil() ->
    Ev = xac_getenv("DSYMUTIL"),
    Hit = case ((Ev =:= nil orelse Ev =:= []) orelse
        (al_len(Ev) =:= 0) orelse
        al_truthy(xac_has_bad_path_ctrl_p(Ev))) of
        true -> nil;
        false -> case al_truthy(xac_abs_path_p(Ev)) of
            true -> case al_truthy(xac_jit_safe_exec_p(Ev)) of
                true -> Ev;
                false -> nil
            end;
            false -> case (string_find(Ev, "/", 0) >= 0) of
                true -> nil;
                false -> xac_find_host_bin(Ev)
            end
        end
    end,
    case (Hit =:= nil orelse Hit =:= []) of
        true -> xac_find_host_bin("dsymutil");
        false -> Hit
    end.

%% Preflight `dsymutil` when Apple `-g` linking needs `.dSYM` bundle generation before deleting the temp `.o`.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_preflight_apple_dsymutil(xac_opts()) -> xac_result(any()).
xac_preflight_apple_dsymutil(Opts) ->
    case (not al_truthy(xac_apple_debug_link_p(Opts))) of
        true -> [true];
        false ->
            Ds = xac_find_apple_dsymutil(),
            case (Ds =:= nil orelse Ds =:= []) of
                true ->
                    al_cons(nil, ("-g with --" ++ case xac_link_mode(Opts) of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        "link-exe"
end ++ " on Apple targets requires 'dsymutil' to generate <out>.dSYM" ++ " (not found on PATH; install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)"));
                false -> al_cons(true, Ds)
            end
    end.

%% True when `path` exists as a symbolic link (via `lstat`, S_IFLNK = 0120000 = 40960).
% local
% !caps: (!fs-ro !try)
% -spec xac_apple_symlink_p(string()) -> boolean().
xac_apple_symlink_p(Path) ->
    Lst = xac_try_lstat(Path),
    ((not (Lst =:= nil orelse Lst =:= [])) andalso ((al_nth(2, Lst) band 61440) =:= 40960)).

%% Run `dsymutil` into private `tmp-dir` while `staged-obj` exists, guard leading-`-` paths and symlinks, and publish atomically.
% local
% !caps: (!io !fs !exec !try)
% -spec xac_finish_apple_dsym(xac_opts(), string(), string(), string(), string(), boolean(), boolean(), boolean(), string(), string(), integer()) -> integer().
xac_finish_apple_dsym(Opts, Dsymutil, Dest, StagedObj, TmpDir, EmitOk, WillRun, TmpLink, Bname, Lerr, T0) ->
    DsymOut = (Dest ++ ".dSYM"),
    StagedDsym = xac_path_join(TmpDir, "out.dSYM"),
    DestArg = case ((al_len(Dest) > 0) andalso (al_at(Dest, 0) =:= 45)) of
        true -> ("./" ++ Dest);
        false -> Dest
    end,
    case al_truthy(xac_apple_symlink_p(DsymOut)) of
        true ->
            xac_safe_unlink(StagedObj),
            xac_rm_temp_dir(TmpDir),
            xac_safe_unlink(Dest),
            xac_err_opts(Opts, "compile", ("refusing symlinked dSYM output: " ++ DsymOut), 1, T0);
        false ->
            Dex = sys_exec([Dsymutil, DestArg, "-o", StagedDsym], ""),
            Drc = al_nth(0, Dex),
            Dout = al_nth(1, Dex),
            Derr = al_nth(2, Dex),
            xac_safe_unlink(StagedObj),
            case (not (Drc =:= 0)) of
                true -> xac_rm_temp_dir(TmpDir),
                xac_safe_unlink(Dest),
                xac_emit_build_fail(Opts, Dout, Derr, Drc, "dsymutil failed", T0);
                false -> case al_null(xac_try_stat(StagedDsym)) of
                    true -> xac_rm_temp_dir(TmpDir),
                    xac_safe_unlink(Dest),
                    xac_err_opts(Opts, "compile", ("dsymutil did not produce expected bundle: " ++ DsymOut), 1, T0);
                    false -> case al_truthy(xac_apple_symlink_p(DsymOut)) of
                        true -> xac_rm_temp_dir(TmpDir),
                        xac_safe_unlink(Dest),
                        xac_err_opts(Opts, "compile", ("refusing symlinked dSYM output: " ++ DsymOut), 1, T0);
                        false -> case (not al_null(xac_try_lstat(DsymOut))) of
                            true -> xac_rm_temp_dir(DsymOut);
                            false -> nil
                        end,
                        PubOk = sys_rename(StagedDsym, DsymOut),
                        xac_rm_temp_dir(TmpDir),
                        case (not al_truthy(PubOk)) of
                            true ->
                                xac_safe_unlink(Dest),
                                xac_err_opts(Opts, "compile", ("could not publish dSYM bundle: " ++ DsymOut), 1, T0);
                            false ->
                                case al_truthy(EmitOk) of
                                    true -> xac_emit_build_ok(Opts, Dest, Bname, Lerr, T0);
                                    false -> nil
                                end,
                                case al_truthy(WillRun) of
                                    true -> xac_run_built(Opts, Dest, TmpLink, Bname, T0);
                                    false -> 0
                                end
                        end
                    end
                end
            end
    end.

%% `xac-do-compile-obj` for a resolved destination: a temporary macOS link runs only under --run or --acr (like the
%% Linux temporary ELF), prints no build line, and its executable is unlinked after the run.
% local
% !caps: (!io !fs !exec !try)
% -spec xac_do_compile_obj_at(xac_opts(), string(), integer()) -> integer().
xac_do_compile_obj_at(Opts, Compiler, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "compile", e, 1, T0)),
        (link_tool(xac_preflight_link_tool(Opts)))(dsymutil_tool(xac_preflight_apple_dsymutil(Opts))),
        begin
            OutObj = maps:get("out-obj", Opts, nil),
            LinkExe = maps:get("link-exe", Opts, nil),
            LinkShared = maps:get("link-shared", Opts, nil),
            LinkStatic = maps:get("link-staticlib", Opts, nil),
            Dest = case OutObj of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case LinkExe of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case LinkShared of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> LinkStatic end
                    end
            end,
            TmpLink = (not al_null(maps:get("darwin-tmp-link", Opts, nil))),
            WillRun = case (not (LinkExe =:= nil orelse LinkExe =:= [])) of
                true ->
                    case (not al_null(maps:get("run", Opts, nil))) of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case al_truthy(TmpLink) of true -> (not al_null(maps:get("acr", Opts, nil))); false -> nil end
                    end;
                false -> nil
            end,
            EmitOk = case al_truthy(maps:get("json", Opts, nil)) of
                true -> (not al_truthy(WillRun));
                false -> case al_truthy(TmpLink) of
                    true -> nil;
                    false -> true
                end
            end,
            xac_let_ok_with(
                e(xac_err_opts(Opts, "compile", e, 1, T0)),
                (tmp_dir(xac_build_staging_dir(Dest)))(),
                begin
                    StagedObj = xac_path_join('tmp-dir', xac_staged_obj_name(Opts)),
                    Cmd = xac_obj_compile_argv(
                        case al_truthy(maps:get("debug-info", Opts, nil)) of
                            true -> al_put(Opts, "debug-parts", xac_debug_parts(Opts, Compiler));
                            false -> Opts
                        end,
                        Compiler,
                        StagedObj
                    ),
                    Ex = sys_exec(Cmd, ""),
                    Rc = al_nth(0, Ex),
                    Out = al_nth(1, Ex),
                    Err = al_nth(2, Ex),
                    case (not (Rc =:= 0)) of
                        true -> xac_rm_temp_dir('tmp-dir'),
                        xac_emit_build_fail(Opts, Out, Err, Rc, "compiler failed", T0);
                        false -> case (not al_truthy(xac_regular_file_p(StagedObj))) of
                            true -> xac_rm_temp_dir('tmp-dir'),
                            case al_truthy(maps:get("json", Opts, nil)) of
                                true ->
                                    xac_emit_json_err(
                                        "compile",
                                        xac_pick_err_msg(Out, Err, "compiler produced no object output"),
                                        1,
                                        T0
                                    );
                                false ->
                                    xac_forward_io(Out, Err),
                                    xac_err("compiler produced no object output")
                            end;
                            false -> case (not (OutObj =:= nil orelse OutObj =:= [])) of
                                true -> PubOk = sys_rename(StagedObj, OutObj),
                                xac_rm_temp_dir('tmp-dir'),
                                case (not al_truthy(PubOk)) of
                                    true -> xac_err_opts(Opts, "compile", ("could not publish output: " ++ OutObj), 1, T0);
                                    false ->
                                        case al_truthy(EmitOk) of
                                            true -> xac_emit_build_ok(Opts, OutObj, "obj", Err, T0);
                                            false -> nil
                                        end,
                                        0
                                end;
                                false -> StagedLink = xac_path_join('tmp-dir', "out_linked"),
                                Lcmd = xac_build_host_link_argv(Opts, 'link-tool', StagedObj, StagedLink),
                                _Echo = xac_echo_cross_link_cmd(Opts, Lcmd),
                                Lex = sys_exec(Lcmd, ""),
                                Lrc = al_nth(0, Lex),
                                Lout = al_nth(1, Lex),
                                Lerr = al_nth(2, Lex),
                                Bname = case (not (LinkStatic =:= nil orelse LinkStatic =:= [])) of
                                    true -> "link-staticlib";
                                    false -> case (not (LinkShared =:= nil orelse LinkShared =:= [])) of
                                        true -> "link-shared";
                                        false -> "link-exe"
                                    end
                                end,
                                NeedDsym = (not ('dsymutil-tool' =:= nil orelse 'dsymutil-tool' =:= [])),
                                case (not al_truthy(NeedDsym)) of
                                    true -> xac_safe_unlink(StagedObj);
                                    false -> nil
                                end,
                                case (not (Lrc =:= 0)) of
                                    true -> case al_truthy(NeedDsym) of
                                        true -> xac_safe_unlink(StagedObj);
                                        false -> nil
                                    end,
                                    xac_rm_temp_dir('tmp-dir'),
                                    xac_emit_build_fail(Opts, Lout, Lerr, Lrc, (Bname ++ " failed"), T0);
                                    false -> case (not al_truthy(xac_regular_file_p(StagedLink))) of
                                        true -> case al_truthy(NeedDsym) of
                                            true -> xac_safe_unlink(StagedObj);
                                            false -> nil
                                        end,
                                        xac_rm_temp_dir('tmp-dir'),
                                        case al_truthy(maps:get("json", Opts, nil)) of
                                            true -> xac_emit_json_err("compile", xac_pick_err_msg(Lout, Lerr, (Bname ++ " produced no output")), 1, T0);
                                            false ->
                                                xac_forward_io(Lout, Lerr),
                                                xac_err((Bname ++ " produced no output"))
                                        end;
                                        false -> case (not al_truthy(sys_rename(StagedLink, Dest))) of
                                            true -> case al_truthy(NeedDsym) of
                                                true -> xac_safe_unlink(StagedObj);
                                                false -> nil
                                            end,
                                            xac_rm_temp_dir('tmp-dir'),
                                            xac_err_opts(Opts, "compile", ("could not publish output: " ++ Dest), 1, T0);
                                            false -> case al_truthy(NeedDsym) of
                                                true -> xac_finish_apple_dsym(
                                                    Opts,
                                                    'dsymutil-tool',
                                                    Dest,
                                                    StagedObj,
                                                    'tmp-dir',
                                                    EmitOk,
                                                    WillRun,
                                                    TmpLink,
                                                    Bname,
                                                    Lerr,
                                                    T0
                                                );
                                                false -> xac_rm_temp_dir('tmp-dir'),
                                                case al_truthy(EmitOk) of
                                                    true -> xac_emit_build_ok(Opts, Dest, Bname, Lerr, T0);
                                                    false -> nil
                                                end,
                                                case al_truthy(WillRun) of
                                                    true -> xac_run_built(Opts, Dest, TmpLink, Bname, T0);
                                                    false -> 0
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            )
        end
    ).

%% Allocate staging for a build: returns (cons t (vec tmp-dir staged-file)) or (cons nil err).
% local
% !caps: (!fs !exec !try)
% -spec xac_alloc_build_stage(xac_opts(), any(), any()) -> xac_result(any()).
xac_alloc_build_stage(Opts, Destination, XaoDestination) ->
    case al_truthy(XaoDestination) of
        true -> al_cons(true, al_vec([nil, nil]));
        false -> case ((not (Destination =:= nil orelse Destination =:= [])) andalso
            al_null(maps:get("xao-cache", Opts, nil)) andalso
            (not al_truthy(xac_fast_eligible_p(Opts)))) of
            true -> StageDir = xac_dirname(Destination),
            Sf = xac_alloc_staging_file(StageDir, ""),
            case ((is_list(Sf) andalso Sf =/= []) andalso (al_car(Sf) =:= file)) of
                true -> al_cons(true, al_vec([nil, al_cdr(Sf)]));
                false ->
                    Dr = xac_build_staging_dir(Destination),
                    case al_truthy(al_car(Dr)) of
                        true -> al_cons(true, al_vec([al_cdr(Dr), nil]));
                        false -> Dr
                    end
            end;
            false -> Dr_1 = xac_build_staging_dir(Destination),
            case al_truthy(al_car(Dr_1)) of
                true -> al_cons(true, al_vec([al_cdr(Dr_1), nil]));
                false -> Dr_1
            end
        end
    end.

%% Stage and execute the selected build (freestanding, object/link, ACR, XAO, AArch64, fast daemon, or cold x86-64) and optionally run it.
% !caps: (!io !fs !net !exec !try)
% -spec xac_do_compile_with(xac_opts(), string(), string(), integer()) -> integer().
xac_do_compile_with(Opts, Compiler, SelfDir, T0) ->
    case al_truthy(xac_freestanding_target_p(Opts)) of
        true -> xac_dispatch_freestanding(Opts, SelfDir, T0);
        false -> case al_truthy(xac_obj_mode_p(Opts)) of
            true -> xac_do_compile_obj(Opts, Compiler, T0);
            false -> Destination = maps:get("bin", Opts, nil),
            XaoDestination = case al_truthy(maps:get("xao-cache", Opts, nil)) of true -> Destination; false -> nil end,
            xac_let_ok_with(
                e(xac_err_opts(Opts, "compile", e, 1, T0)),
                (stage(xac_alloc_build_stage(Opts, Destination, XaoDestination)))(),
                begin
                    TmpDir = al_at(stage, 0),
                    StagedFile = al_at(stage, 1),
                    Staged = case XaoDestination of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case StagedFile of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xac_path_join(TmpDir, "out_bin")
                            end
                    end,
                    FastStaged = case al_truthy(TmpDir) of
                        true -> xac_path_join(TmpDir, "out_fast");
                        false -> nil
                    end,
                    WillRun = case (not al_null(maps:get("run", Opts, nil))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case al_truthy(maps:get("acr", Opts, nil)) of
                                true ->
                                    (Destination =:= nil orelse Destination =:= []);
                                false -> nil
                            end
                    end,
                    EmitOk = case al_truthy(maps:get("check-only", Opts, nil)) of
                        true -> nil;
                        false -> case al_truthy(maps:get("json", Opts, nil)) of
                            true -> (not al_truthy(WillRun));
                            false -> case (al_truthy(maps:get("acr", Opts, nil)) andalso (Destination =:= nil orelse Destination =:= [])) of
                                true -> nil;
                                false -> true
                            end
                        end
                    end,
                    Res = case al_truthy(maps:get("xao-cache", Opts, nil)) of
                        true -> al_cons(xac_build_xao(Opts, Compiler, SelfDir, Staged, T0, EmitOk), "xao");
                        false -> case (al_truthy(maps:get("acr", Opts, nil)) andalso al_null(maps:get("acr-fastpath", Opts, nil))) of
                            true -> Bname = case al_truthy(xac_a64_target_p(Opts)) of
                                true -> "acr-a64";
                                false -> "acr"
                            end,
                            al_cons(xac_build_elf_as(Opts, Compiler, Staged, Bname, T0, EmitOk), Bname);
                            false -> case al_truthy(xac_a64_target_p(Opts)) of
                                true -> al_cons(xac_build_elf_as(Opts, Compiler, Staged, "aarch64", T0, EmitOk), "aarch64");
                                false -> case (al_truthy(xac_fast_eligible_p(Opts)) andalso
                                    al_truthy(xac_try_build_fast(Opts, Compiler, FastStaged))) of
                                    true -> al_cons(xac_finish_build(Opts, FastStaged, "daemon", "", T0, EmitOk), "daemon");
                                    false -> al_cons(xac_build_elf(Opts, Compiler, Staged, T0, EmitOk), "x86-64")
                                end
                            end
                        end
                    end,
                    Brc = al_car(Res),
                    UsedBackend = al_cdr(Res),
                    case (Brc =:= -2) of
                        true ->
                            Xfiles = maps:get("xao-files", Opts, nil),
                            MultiX = ((is_list(Xfiles) andalso Xfiles =/= []) andalso al_pairp(al_cdr(Xfiles))),
                            FbFile = case ((is_list(Xfiles) andalso Xfiles =/= []) andalso (not al_truthy(MultiX))) of
                                true -> al_car(Xfiles);
                                false -> maps:get("file", Opts, nil)
                            end,
                            FbOpts = al_put(maps:remove("xao-nan-fallback", maps:remove("xao-files", maps:remove("auto-xao", maps:remove("xao-cache", Opts)))), "file", FbFile),
                            case (not (TmpDir =:= nil orelse TmpDir =:= [])) of
                                true -> xac_rm_temp_dir(TmpDir);
                                false -> case (not (StagedFile =:= nil orelse StagedFile =:= [])) of
                                    true -> _ = al_try(fun() -> sys_unlink(StagedFile) end),
                                    nil;
                                    false -> nil
                                end
                            end,
                            case al_truthy(MultiX) of
                                true -> xac_do_compile_file(FbOpts, FbFile, Compiler, SelfDir, T0);
                                false -> xac_do_compile_with(FbOpts, Compiler, SelfDir, T0)
                            end;
                        false ->
                            RunPath = case Destination of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (UsedBackend =:= "daemon") of
                                        true -> FastStaged;
                                        false -> Staged
                                    end
                            end,
                            Rc = case (Brc =:= 0) of
                                true -> xac_run_built(Opts, RunPath, (Destination =:= nil orelse Destination =:= []), UsedBackend, T0);
                                false -> Brc
                            end,
                            case (not (TmpDir =:= nil orelse TmpDir =:= [])) of
                                true -> xac_rm_temp_dir(TmpDir);
                                false -> case ((not (StagedFile =:= nil orelse StagedFile =:= [])) andalso (not (Brc =:= 0))) of
                                    true -> _ = al_try(fun() -> sys_unlink(StagedFile) end),
                                    nil;
                                    false -> nil
                                end
                            end,
                            case ((Rc =:= 0) andalso al_truthy(maps:get("check-only", Opts, nil))) of
                                true -> xac_emit_check_ok(Opts, T0);
                                false -> Rc
                            end
                    end
                end
            )
        end
    end.

%% Report a successful --check-only compile (every front-end and back-end check passed; no artifact kept).
% local
% !caps: !io
% -spec xac_emit_check_ok(xac_opts(), integer()) -> integer().
xac_emit_check_ok(Opts, T0) ->
    Src = case maps:get("orig-file", Opts, nil) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case maps:get("file", Opts, nil) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case maps:get("manifest", Opts, nil) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            ""
                    end
            end
    end,
    Ms = xac_format_ms((sys_time_ns() - T0)),
    case al_truthy(maps:get("json", Opts, nil)) of
        true -> print(("{\"ok\":true,\"stage\":\"check\",\"file\":" ++ xac_json_str(Src) ++ ",\"ms\":" ++ Ms ++ "}"));
        false -> print(("Checked " ++ Src ++ " (no errors, no artifact) in " ++ Ms ++ " ms"))
    end,
    0.

%% Remove the temporary optimized source file and temp directory produced by alien-opt.
% !caps: (!fs !exec !try)
% -spec xac_cleanup_opt_pair(any()) -> any().
xac_cleanup_opt_pair(OptPair) ->
    case (not (OptPair =:= nil orelse OptPair =:= [])) of
        true ->
            xac_safe_unlink(al_cdr(OptPair)),
            xac_rm_temp_dir(al_car(OptPair));
        false -> nil
    end.

%% Run the proof-carrying E-Graph optimizer (alien-opt) into a private temp file before compilation or extraction.
% !caps: (!io !fs !exec !try)
% -spec xac_run_egraph_opt(xac_opts(), string(), string()) -> xac_result(any()).
xac_run_egraph_opt(Opts, SelfDir, SrcPath) ->
    xac_let_ok(
        (opt_bin(xac_resolve_opt_bin(Opts, SelfDir)))(tmp_dir(xac_mktemp_dir("xa_cli_opt"))),
        begin
            TmpOpt = xac_path_join('tmp-dir', "opt.aln"),
            LawsP = maps:get("opt-laws", Opts, nil),
            WantStats = maps:get("opt-stats", Opts, nil),
            R0 = lists:reverse(['opt-bin', "--file", SrcPath, "--out", TmpOpt]),
            R1 = case (WantStats =:= nil orelse WantStats =:= []) of
                true -> R0;
                false -> xac_push_opt_flag(R0, "--stats", true)
            end,
            R2 = case (LawsP =:= nil orelse LawsP =:= []) of
                true -> R1;
                false -> xac_push_opt_kv(R1, "--laws", LawsP)
            end,
            Cmd = lists:reverse(R2),
            Ex = sys_exec(Cmd, ""),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            case (not (Rc =:= 0)) of
                true ->
                    xac_rm_temp_dir('tmp-dir'),
                    case al_null(maps:get("json", Opts, nil)) of
                        true -> xac_forward_io(Out, Err);
                        false -> nil
                    end,
                    al_cons(nil, case al_truthy(maps:get("json", Opts, nil)) of
            true -> xac_pick_err_msg(Out, Err, "alien-opt failed");
            false -> "alien-opt failed"
        end);
                false ->
                    case al_null(maps:get("json", Opts, nil)) of
                        true ->
                            case al_truthy(WantStats) of
                                true -> xac_write_stdout(Out);
                                false -> nil
                            end,
                            xac_write_stderr(Err);
                        false -> nil
                    end,
                    [true | al_cons('tmp-dir', TmpOpt)]
            end
        end
    ).

%% Invoke alien-lean on a prepared source file with optional --out, --module, and --stats flags.
% !caps: (!io !fs !exec !try)
% -spec xac_run_lean_on(xac_opts(), string(), string(), string(), integer()) -> integer().
xac_run_lean_on(Opts, SelfDir, SrcPath, OrigPath, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "lean", e, 1, T0)),
        (lean_bin(xac_resolve_lean_bin(Opts, SelfDir)))(),
        begin
            OutP = maps:get("lean-out", Opts, nil),
            ModP = maps:get("lean-module", Opts, nil),
            StatsP = maps:get("stats", Opts, nil),
            R0 = lists:reverse(['lean-bin', "--file", SrcPath]),
            R1 = case (OutP =:= nil orelse OutP =:= []) of
                true -> R0;
                false -> xac_push_opt_kv(R0, "--out", OutP)
            end,
            R2 = case (ModP =:= nil orelse ModP =:= []) of
                true -> R1;
                false -> xac_push_opt_kv(R1, "--module", ModP)
            end,
            R3 = case (StatsP =:= nil orelse StatsP =:= []) of
                true -> R2;
                false -> xac_push_opt_flag(R2, "--stats", true)
            end,
            Cmd = lists:reverse(R3),
            Ex = sys_exec(Cmd, ""),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            Nrc = xac_norm_rc(Rc),
            case al_truthy(maps:get("json", Opts, nil)) of
                true ->
                    case (Rc =:= 0) of
                        true ->
                            print(
                                bytes_concat(
                                    [
                                        "{\"ok\":true,\"stage\":\"lean\",\"file\":",
                                        xac_json_str(OrigPath),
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
    ).

%% Handle --lean mode: bypass hosted bundling under --alien-s, or bundle imports, expand macros, opt, and extract to Lean 4.
% !caps: (!io !fs !exec !try)
% -spec xac_do_lean(xac_opts(), string(), integer()) -> integer().
xac_do_lean(Opts, SelfDir, T0) ->
    FileP = maps:get("file", Opts, nil),
    case al_truthy(maps:get("alien-s", Opts, nil)) of
        true -> xac_do_lean_alien_s(Opts, SelfDir, T0);
        false -> case al_truthy(maps:get("no-typecheck", Opts, nil)) of
            true -> xac_err_opts(
                Opts,
                "lean",
                "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)",
                1,
                T0
            );
            false -> case al_truthy(xac_non_x64_target_p(Opts)) of
                true -> xac_err_opts(
                    Opts,
                    "lean",
                    ("--lean does not support --target " ++ maps:get("target", Opts, nil)),
                    1,
                    T0
                );
                false -> case (FileP =:= nil orelse FileP =:= []) of
                    true -> xac_err_opts(Opts, "lean", "--lean requires --file <path>", 1, T0);
                    false -> case (not al_truthy(xac_regular_file_p(FileP))) of
                        true -> xac_err_opts(Opts, "lean", ("input file not found: " ++ FileP), 1, T0);
                        false -> case (not al_null(xac_validate_expand_out(Opts, maps:get("lean-out", Opts, nil), ""))) of
                            true -> xac_err_opts(
                                Opts,
                                "lean",
                                xac_validate_expand_out(Opts, maps:get("lean-out", Opts, nil), ""),
                                1,
                                T0
                            );
                            false -> xac_let_tagged(
                                e(xac_err_opts(Opts, "lean", e, 1, T0)),
                                bundled,
                                'work-path0',
                                bpair,
                                xac_prepare_bundled_file(Opts, FileP, SelfDir),
                                xac_let_tagged(
                                    e(
                                        begin
                                            xac_cleanup_bundle(bpair),
                                            xac_err_opts(Opts, "lean", e, 1, T0)
                                        end
                                    ),
                                    expanded,
                                    'work-path',
                                    mpair,
                                    xac_maybe_expand_macros(Opts, SelfDir, 'work-path0', bpair),
                                    case al_truthy(maps:get("opt", Opts, nil)) of
                                        true ->
                                            xac_let_ok_with(
                                                e(
                                                    begin
                                                        xac_cleanup_mac(mpair),
                                                        xac_cleanup_bundle(bpair),
                                                        xac_err_opts(Opts, "opt", e, 1, T0)
                                                    end
                                                ),
                                                (opt_pair(xac_run_egraph_opt(Opts, SelfDir, 'work-path')))(),
                                                begin
                                                    Rc = xac_run_lean_on(Opts, SelfDir, al_cdr('opt-pair'), FileP, T0),
                                                    xac_cleanup_opt_pair('opt-pair'),
                                                    xac_cleanup_mac(mpair),
                                                    xac_cleanup_bundle(bpair),
                                                    Rc
                                                end
                                            );
                                        false ->
                                            Rc_1 = xac_run_lean_on(Opts, SelfDir, 'work-path', FileP, T0),
                                            xac_cleanup_mac(mpair),
                                            xac_cleanup_bundle(bpair),
                                            Rc_1
                                    end
                                )
                            )
                        end
                    end
                end
            end
        end
    end.

%% Invoke alien-render on a prepared source file to translate Alien into py, js, ts, rust, go, erl, cpp, or compact syntax.
% !caps: (!io !fs !exec !try)
% -spec xac_run_render_on(xac_opts(), string(), string(), string(), integer()) -> integer().
xac_run_render_on(Opts, SelfDir, SrcPath, OrigPath, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "render", e, 1, T0)),
        (render_bin(xac_resolve_render_bin(Opts, SelfDir)))(),
        begin
            LangP = maps:get("render", Opts, nil),
            OutP = maps:get("lean-out", Opts, nil),
            AnnP = maps:get("annotate", Opts, nil),
            StatsP = maps:get("stats", Opts, nil),
            R0 = lists:reverse(['render-bin', "--file", SrcPath, "--lang", LangP]),
            R1 = case (OutP =:= nil orelse OutP =:= []) of
                true -> R0;
                false -> xac_push_opt_kv(R0, "--out", OutP)
            end,
            R2 = case (AnnP =:= nil orelse AnnP =:= []) of
                true -> R1;
                false -> xac_push_opt_flag(R1, "--annotate", true)
            end,
            R3 = case (StatsP =:= nil orelse StatsP =:= []) of
                true -> R2;
                false -> xac_push_opt_flag(R2, "--stats", true)
            end,
            Cmd = lists:reverse(R3),
            Ex = sys_exec(Cmd, ""),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            Nrc = xac_norm_rc(Rc),
            case al_truthy(maps:get("json", Opts, nil)) of
                true ->
                    case (Rc =:= 0) of
                        true ->
                            print(
                                bytes_concat(
                                    [
                                        "{\"ok\":true,\"stage\":\"render\",\"file\":",
                                        xac_json_str(OrigPath),
                                        ",\"lang\":",
                                        xac_json_str(LangP),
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
                        false -> xac_emit_json_err("render", xac_pick_err_msg(Out, Err, "alien-render failed"), Nrc, T0)
                    end;
                false ->
                    xac_forward_io(Out, Err),
                    Nrc
            end
        end
    ).

%% Handle --render mode: bundle imports, expand macros, optionally run alien-opt, and render to the target syntax.
% !caps: (!io !fs !exec !try)
% -spec xac_do_render(xac_opts(), string(), integer()) -> integer().
xac_do_render(Opts, SelfDir, T0) ->
    FileP = maps:get("file", Opts, nil),
    case al_truthy(xac_non_x64_target_p(Opts)) of
        true -> xac_err_opts(
            Opts,
            "render",
            ("--render does not support --target " ++ maps:get("target", Opts, nil)),
            1,
            T0
        );
        false -> case (FileP =:= nil orelse FileP =:= []) of
            true -> xac_err_opts(Opts, "render", "--render requires --file <path>", 1, T0);
            false -> case (not al_truthy(xac_regular_file_p(FileP))) of
                true -> xac_err_opts(Opts, "render", ("input file not found: " ++ FileP), 1, T0);
                false -> case (not al_null(xac_validate_expand_out(Opts, maps:get("lean-out", Opts, nil), ""))) of
                    true -> xac_err_opts(
                        Opts,
                        "render",
                        xac_validate_expand_out(Opts, maps:get("lean-out", Opts, nil), ""),
                        1,
                        T0
                    );
                    false -> xac_let_tagged(
                        e(xac_err_opts(Opts, "render", e, 1, T0)),
                        bundled,
                        'work-path0',
                        bpair,
                        xac_prepare_bundled_file(Opts, FileP, SelfDir),
                        xac_let_tagged(
                            e(
                                begin
                                    xac_cleanup_bundle(bpair),
                                    xac_err_opts(Opts, "render", e, 1, T0)
                                end
                            ),
                            expanded,
                            'work-path',
                            mpair,
                            xac_maybe_expand_macros(Opts, SelfDir, 'work-path0', bpair),
                            case al_truthy(maps:get("opt", Opts, nil)) of
                                true ->
                                    xac_let_ok_with(
                                        e(
                                            begin
                                                xac_cleanup_mac(mpair),
                                                xac_cleanup_bundle(bpair),
                                                xac_err_opts(Opts, "opt", e, 1, T0)
                                            end
                                        ),
                                        (opt_pair(xac_run_egraph_opt(Opts, SelfDir, 'work-path')))(),
                                        begin
                                            Rc = xac_run_render_on(Opts, SelfDir, al_cdr('opt-pair'), FileP, T0),
                                            xac_cleanup_opt_pair('opt-pair'),
                                            xac_cleanup_mac(mpair),
                                            xac_cleanup_bundle(bpair),
                                            Rc
                                        end
                                    );
                                false ->
                                    Rc_1 = xac_run_render_on(Opts, SelfDir, 'work-path', FileP, T0),
                                    xac_cleanup_mac(mpair),
                                    xac_cleanup_bundle(bpair),
                                    Rc_1
                            end
                        )
                    )
                end
            end
        end
    end.

%% Return true if a path is a symlink or not a regular file via sys-lstat (guards --fmt-in-place without forking).
% !caps: (!fs-ro !try)
% -spec xac_path_not_regular_p(any()) -> boolean().
xac_path_not_regular_p(Path) ->
    case (Path =:= nil orelse Path =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_len(Path) =:= 0) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xac_has_bad_ctrl_p(Path) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            (not al_truthy(xac_lstat_regular_p(Path)))
                    end
            end
    end.

%% Tail-recursively replace every occurrence of needle in text with repl.
% -spec xac_replace_all_loop(string(), string(), string(), integer(), xac_strlist()) -> string().
xac_replace_all_loop(Text, Needle, Repl, Pos, Acc) ->
    Hit = string_find(Text, Needle, Pos),
    case (Hit < 0) of
        true -> bytes_concat(lists:reverse(al_cons(al_sub(Text, Pos, al_len(Text)), Acc)));
        false ->
            xac_replace_all_loop(
                Text,
                Needle,
                Repl,
                al_wrap((Hit + al_len(Needle))),
                [Repl | al_cons(al_sub(Text, Pos, Hit), Acc)]
            )
    end.

%% Rewrite temporary snapshot paths back to the user's original filename in formatter diagnostics.
% -spec xac_replace_all(string(), string(), string()) -> string().
xac_replace_all(Text, Needle, Repl) ->
    case ((al_len(Needle) =:= 0) orelse (Needle =:= Repl)) of
        true -> Text;
        false -> xac_replace_all_loop(Text, Needle, Repl, 0, nil)
    end.

%% Handle --fmt / --fmt-in-place / --fmt-check: validate safety constraints and invoke alien-fmt with requested pass toggles.
% !caps: (!io !fs !exec !try)
% -spec xac_do_fmt(xac_opts(), string(), integer()) -> integer().
xac_do_fmt(Opts, SelfDir, T0) ->
    FileP = maps:get("file", Opts, nil),
    OrigP = xac_orig_label(Opts, "file"),
    InPlace = maps:get("fmt-in-place", Opts, nil),
    CheckOnly = maps:get("fmt-check", Opts, nil),
    case (FileP =:= nil orelse FileP =:= []) of
        true -> xac_err_opts(Opts, "fmt", "--fmt requires --file <path>", 1, T0);
        false -> case (al_truthy(InPlace) andalso al_truthy(CheckOnly)) of
            true -> xac_err_opts(Opts, "fmt", "--fmt-in-place and --fmt-check are mutually exclusive", 1, T0);
            false -> case (al_truthy(InPlace) andalso (not al_null(maps:get("orig-file", Opts, nil)))) of
                true -> xac_err_opts(
                    Opts,
                    "fmt",
                    "--fmt-in-place requires a regular file path (not a pipe/fd stream)",
                    1,
                    T0
                );
                false -> case (al_truthy(InPlace) andalso al_truthy(xac_path_not_regular_p(FileP))) of
                    true -> xac_err_opts(
                        Opts,
                        "fmt",
                        ("--fmt-in-place refuses to overwrite symlink or non-regular file: " ++ OrigP),
                        1,
                        T0
                    );
                    false -> case (not al_truthy(xac_regular_file_p(FileP))) of
                        true -> xac_err_opts(Opts, "fmt", ("input file not found: " ++ OrigP), 1, T0);
                        false -> Fres = xac_resolve_fmt_bin(Opts, SelfDir),
                        case al_null(al_car(Fres)) of
                            true -> xac_err_opts(Opts, "fmt", al_cdr(Fres), 1, T0);
                            false ->
                                FmtBin = al_cdr(Fres),
                                R0 = [FmtBin],
                                R1 = case al_truthy(InPlace) of
                                    true -> al_cons("-i", R0);
                                    false -> R0
                                end,
                                R2 = case al_truthy(CheckOnly) of
                                    true -> al_cons("--check", R1);
                                    false -> R1
                                end,
                                R3 = case al_truthy(maps:get("no-letstar", Opts, nil)) of
                                    true -> al_cons("--no-letstar", R2);
                                    false -> R2
                                end,
                                R4 = case al_truthy(maps:get("no-thread", Opts, nil)) of
                                    true -> al_cons("--no-thread", R3);
                                    false -> R3
                                end,
                                R5 = case al_truthy(maps:get("no-cond", Opts, nil)) of
                                    true -> al_cons("--no-cond", R4);
                                    false -> R4
                                end,
                                R6 = case al_truthy(maps:get("no-and", Opts, nil)) of
                                    true -> al_cons("--no-and", R5);
                                    false -> R5
                                end,
                                Cmd = lists:reverse([FileP | al_cons("--", R6)]),
                                Ex = sys_exec(Cmd, ""),
                                Rc = al_nth(0, Ex),
                                Out = xac_replace_all(al_nth(1, Ex), FileP, OrigP),
                                Err = xac_replace_all(al_nth(2, Ex), FileP, OrigP),
                                Nrc = xac_norm_rc(Rc),
                                case al_truthy(maps:get("json", Opts, nil)) of
                                    true ->
                                        case (Rc =:= 0) of
                                            true ->
                                                print(
                                                    bytes_concat(
                                                        [
                                                            "{\"ok\":true,\"stage\":\"fmt\",\"file\":",
                                                            xac_json_str(OrigP),
                                                            ",\"in_place\":",
                                                            case al_truthy(InPlace) of
                                                                true -> "true";
                                                                false -> "false"
                                                            end,
                                                            ",\"check\":",
                                                            case al_truthy(CheckOnly) of
                                                                true -> "true";
                                                                false -> "false"
                                                            end,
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
                                            false -> xac_emit_json_err("fmt", xac_pick_err_msg(Out, Err, "alien-fmt failed"), Nrc, T0)
                                        end;
                                    false ->
                                        xac_forward_io(Out, Err),
                                        Nrc
                                end
                        end
                    end
                end
            end
        end
    end.

%% Validate ownership/permissions along --xao-cache ancestors and atomically cache a SHA-256-keyed multi-file bundle; pgdecide/pgsafe stay byte-identical to the linker's self-contained xal-pgsafe-defs-script (Phase 22 runs them without the st prelude; no /usr/bin/getent, e.g. macOS, rejects).
% !caps: (!fs-ro !exec !try)
% -spec xac_ensure_bundle_cached(any(), string()) -> xac_result(string()).
xac_ensure_bundle_cached(XaoDir, BundleSrc) ->
    case ((XaoDir =:= nil orelse XaoDir =:= []) orelse
        (al_len(XaoDir) =:= 0) orelse
        al_truthy(xac_has_bad_path_ctrl_p(XaoDir))) of
        true -> al_cons(nil, "invalid --xao-cache path");
        false -> Shit = xac_path_symlink_hit(XaoDir),
        case (not (Shit =:= nil orelse Shit =:= [])) of
            true -> al_cons(nil, ("Security error: refusing symlinked --xao-cache path: " ++ Shit));
            false ->
                Script = ("set -eu; PATH=/usr/bin:/bin; umask 077; " ++ xac_sh_portable_fns() ++ "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; " ++ "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; " ++ "cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; " ++ "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; " ++ "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; " ++ "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; " ++ "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$2; case $directory in /*) ;; *) exit 1;; esac; chk_pfx \"$directory\"; me=$(id -u); " ++ "pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; " ++ "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; " ++ "parent=$directory; while :; do " ++ "if [ -e \"$parent\" ]; then " ++ "owner=$(st %u -- \"$parent\"); [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; " ++ "mode=$(st %a -- \"$parent\"); " ++ "[ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pgsafe \"$parent\" \"$mode\"; fi; " ++ "[ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; " ++ "mkdir -p -- \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; _ua=$(st %u:%a -- \"$directory\"); { [ \"$_ua\" = \"$me:700\" ] || [ \"$_ua\" = \"$me:2700\" ]; }; " ++ "t=$(mktemp -- \"$directory/.bundle.XXXXXXXX\"); trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; " ++ "digest=$(sha256_ < \"$t\"); f=$directory/_bundle_${digest%% *}.aln; " ++ "if [ ! -L \"$f\" ] && [ -f \"$f\" ] && [ \"$(st %u:%a:%h -- \"$f\")\" = \"$me:600:1\" ] && cmp -s -- \"$t\" \"$f\"; then :; " ++ "else mv_t \"$t\" \"$f\"; fi; printf %s \"$f\""),
                Phys = xac_realpath_missing(XaoDir),
                Ex = case is_list(Phys) of
                    true -> sys_exec(["/bin/sh", "-c", Script, "_", XaoDir, Phys], BundleSrc);
                    false -> [1, "", ""]
                end,
                case (al_car(Ex) =:= 0) of
                    true -> al_cons(true, al_car(al_cdr(Ex)));
                    false -> al_cons(nil, ("Cannot prepare source bundle in private XAO cache: " ++ XaoDir))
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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

