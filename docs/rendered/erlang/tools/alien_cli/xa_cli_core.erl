% [Alien pure view (erlang) | 251 fns, 0 structs | 55 effectful]
% effects: sys-exec=7
-module(alien_mod).
-export([xac_write_stdout/1, xac_print_err_raw/2, xac_write_stderr/1, xac_err/1, xac_norm_rc/1, xac_forward_io/2, xac_hex_nibble/1, xac_json_esc_char/1, xac_cont_at_p/5, xac_utf8_len/3, xac_json_esc_loop/5, xac_json_esc/1, xac_json_str/1, xac_bad_ctrl_byte_p/1, xac_has_bad_ctrl_loop/3, xac_has_bad_ctrl_p/1, xac_bad_path_ctrl_byte_p/1, xac_has_bad_path_ctrl_loop/3, xac_has_bad_path_ctrl_p/1, xac_lisp_esc_char/1, xac_lisp_esc_loop/5, xac_lisp_esc/1, xac_lisp_str/1, xac_sh_quote_loop/5, xac_sh_quote/1, xac_list_contains_p/2, xac_ws_byte_p/1, xac_trim_left/3, xac_trim_right/3, xac_trim/1, xac_starts_with_p/2, xac_match_at_loop/5, xac_str_find_loop/5, xac_str_find_from/3, xac_str_contains_p/2, xac_find_nl/3, xac_skip_ws_nl/3, xac_first_err_line/1, xac_classify_err/1, xac_fn_end_loop/3, xac_extract_err_fn/1, xac_emit_json_err_fn/5, xac_emit_json_err/4, xac_err_opts/5, xac_pick_err_msg/3, xac_find_line_with/4, xac_pick_lean_err_msg/3, xac_format_ms/1, xac_parse_uint_loop/4, xac_parse_uint/1, xac_last_slash/2, xac_dirname/1, xac_path_join/2, xac_starts_with_dash/1, xac_try_stat/1, xac_try_lstat/1, xac_try_read_file/1, xac_regular_file_p/1, xac_executable_p/1, xac_file_size/1, xac_abs_path_p/1, xac_regular_exec_p/1, xac_probe_exec/1, xac_which/1, xac_sh_trust_fns/0, xac_strip_trailing_slashes_loop/2, xac_strip_trailing_slashes/1, xac_lstat_symlink_p/1, xac_lstat_regular_p/1, xac_split_path_segs_loop/5, xac_split_path_segs/1, xac_path_parent/1, xac_realpath_loop/5, xac_realpath_core/2, xac_realpath/1, xac_realpath_missing/1, xac_real_self_dir/1, xac_host_is_macos_p/0, xac_apple_os_symlink_target/1, xac_sh_portable_fns/0, xac_abs_join/2, xac_join_all_loop/3, xac_join_all/2, xac_find_tool/2, xac_which_first/1, xac_mktemp_dir/1, xac_rm_temp_dir/1, xac_explicit_path/1, xac_exec_ok_p/1, xac_resolve_tool/6, xac_resolve_compiler/2, xac_resolve_xao_linker/2, xac_resolve_opt_bin/2, xac_resolve_lean_bin/2, xac_resolve_verify_bin/2, xac_resolve_render_bin/2, xac_resolve_fmt_bin/2, xac_resolve_ir_verify_bin/2, xac_rev_append/2, xac_safe_unlink/1, xac_print_help/0, xac_print_help_wasm/0, xac_print_help_run/0, xac_default_opts/0, xac_take_str/4, xac_validate_args/1, xac_take_uint/4, xac_take_gc_bytes/4, xac_take_gc_size/3, xac_set_fp_contract/3, xac_set_diag_format/3, xac_take_diag_format/2, xac_set_runtime/3, xac_take_runtime/2, xac_set_acr_workers/3, xac_take_acr_workers/2, xac_target_name/1, xac_a64_target_p/1, xac_any_a64_target_p/1, xac_darwin_target_p/1, xac_ios_target_p/1, xac_apple_target_p/1, xac_non_x64_target_p/1, xac_obj_mode_p/1, xac_effective_lib_p/1, xac_target_table/0, xac_normalize_target_loop/2, xac_normalize_target/1, xac_target_expected_msg/0, xac_take_target/2, xac_take_android_api/2, xac_android_api/1, xac_android_target_p/1, xac_windows_target_p/1, xac_wasm_target_p/1, xac_freestanding_target_p/1, xac_wasm_flags_p/1, xac_xao_link_target/1, xac_xao_target_p/1, xac_elf_exe_target_p/1, xac_obj_only_hint/1, xac_c_ident_head_p/1, xac_c_ident_body_p/1, xac_c_ident_loop/3, xac_c_ident_p/1, xac_take_lib_prefix/2, xac_set_lib_tc/3, xac_take_lib_tc/2, xac_split_dots_loop/5, xac_apple_ver_part_ok_p/2, xac_valid_apple_ver_p/1, xac_take_apple_ver/4, xac_take_link_arg/4, xac_valid_render_lang_p/1, xac_take_render/2, xac_normalize_git_diff_lang/1, xac_take_git_diff/2, xac_caps_flag_name_ok_p/1, xac_caps_parts_valid_loop/4, xac_caps_valid_p/1, xac_take_caps/2, xac_take_assemble/2, xac_take_mod_cache/2, xac_take_wasm_pages/4, xac_take_wasm_stack/3, xac_parse_args_loop/2, xac_pos_uint_str/1, xac_push_opt_kv/3, xac_push_opt_flag/3, xac_append_run_flags/2, xac_warn_analyze_src/2, xac_warn_format_text/5, xac_warn_json_array/3]).
-export_type([xac_strlist/0, xac_opts/0, xac_strset/0, xac_symset/0, xac_strintmap/0, xac_strmap/0, xac_modtypemap/0, xac_dupseenmap/0, xac_strpair/0, xac_result/1, xac_tagged/1]).

%% List of string tokens, paths, or lines.
-type xac_strlist() :: list(string()).

%% CLI options map keyed by option name.
-type xac_opts() :: #{string() => any()}.

%% String set represented as a map from key to boolean presence.
-type xac_strset() :: #{string() => boolean()}.

%% Symbol set represented as a map from symbol to boolean presence.
-type xac_symset() :: #{atom() => boolean()}.

%% String-to-integer map (e.g., declared type arity table).
-type xac_strintmap() :: #{string() => integer()}.

%% String-to-string map.
-type xac_strmap() :: #{string() => string()}.

%% Per-module exported type sets indexed by lowercased module name.
-type xac_modtypemap() :: #{string() => xac_strset()}.

%% Duplicate-definition tracker mapping symbol name to (first-path . public-path-or-nil).
-type xac_dupseenmap() :: #{string() => {string(), any()}}.

%% Pair of strings (e.g., (tmpdir . filepath) or (path . source)).
-type xac_strpair() :: {string(), string()}.

%% Standard (ok-flag . value-or-error) result pair.
-type xac_result(A) :: {boolean(), A}.

%% Tagged (tag . payload) result pair (e.g., 'ok/'err/'sec/'direct/'bundled/'expanded).
-type xac_tagged(A) :: {atom(), A}.

%% Short-circuiting Result binder: (cons t val) binds val, (cons nil err) returns early.
% @macro
xac_let_ok(Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> ([progn] ++ Body)
            end;
        false ->
            B = al_car(Bnds),
            ['let', [['res#', al_nth(1, B)]], ['if', [null, [car, 'res#']], 'res#', ['let', [[al_car(B), [cdr, 'res#']]], (['xac-let-ok'] ++ [al_cdr(Bnds)] ++ Body)]]]
    end.

%% Result binder with custom error handler (err-var err-expr) on (cons nil err).
% @macro
xac_let_ok_with(ErrSpec, Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> ([progn] ++ Body)
            end;
        false ->
            B = al_car(Bnds),
            Evar = al_car(ErrSpec),
            Ebody = al_car(al_cdr(ErrSpec)),
            ['let', [['res#', al_nth(1, B)]], ['if', [null, [car, 'res#']], ['let', [[Evar, [cdr, 'res#']]], Ebody], ['let', [[al_car(B), [cdr, 'res#']]], (['xac-let-ok-with'] ++ [ErrSpec] ++ [al_cdr(Bnds)] ++ Body)]]]
    end.

%% Tagged-error binder with custom error handler (err-var err-expr) on ('err . msg).
% @macro
xac_let_err_with(ErrSpec, Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> ([progn] ++ Body)
            end;
        false ->
            B = al_car(Bnds),
            Evar = al_car(ErrSpec),
            Ebody = al_car(al_cdr(ErrSpec)),
            ['let', [['res#', al_nth(1, B)]], ['if', [eq, [car, 'res#'], [quote, err]], ['let', [[Evar, [cdr, 'res#']]], Ebody], ['let', [[al_car(B), [cdr, 'res#']]], (['xac-let-err-with'] ++ [ErrSpec] ++ [al_cdr(Bnds)] ++ Body)]]]
    end.

%% Tagged-pair binder for ('err . msg) | (pair-tag . (pair . val)) | (_ . val).
% @macro
xac_let_tagged(ErrSpec, PairTag, ValVar, PairVar, Expr, Body) ->
    Evar = al_car(ErrSpec),
    Ebody = al_car(al_cdr(ErrSpec)),
    Bforms = case (Body =:= nil orelse Body =:= []) of
        true -> [nil];
        false -> Body
    end,
    ['let', [['res#', Expr]], ['if', [eq, [car, 'res#'], [quote, err]], ['let', [[Evar, [cdr, 'res#']]], Ebody], (['let*'] ++ [[['ptag#', PairTag], ['hit#', [eq, [car, 'res#'], 'ptag#']], [ValVar, ['if', 'hit#', [cdr, [cdr, 'res#']], [cdr, 'res#']]], [PairVar, ['if', 'hit#', [cdr, 'res#'], nil]]]] ++ Bforms)]].

%% Write non-empty text to stdout without duplicating a trailing newline.
% !caps: !io
% -spec xac_write_stdout(string()) -> any().
xac_write_stdout(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (al_at(S, -1) =:= 10) of
            true -> print(al_sub(S, 0, al_wrap((N - 1))));
            false -> print(S)
        end
    end.

%% print-err writes to fd 2 without truncating/seeking (unlike write-file on
%% /dev/stderr) and appends one newline; drop a trailing newline so the text
%% is emitted exactly once.
% !caps: !io
% -spec xac_print_err_raw(string(), integer()) -> any().
xac_print_err_raw(S, N) ->
    case (al_at(S, -1) =:= 10) of
        true -> print_err(al_sub(S, 0, al_wrap((N - 1))));
        false -> print_err(S)
    end.

%% Write text to stderr when /dev/stderr is present, falling back to stdout otherwise.
% !caps: (!io !fs)
% -spec xac_write_stderr(string()) -> any().
xac_write_stderr(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (not al_null(sys_stat("/dev/stderr"))) of
            true -> xac_print_err_raw(S, N);
            false -> xac_write_stdout(S)
        end
    end.

%% Print a formatted xa_cli error line to stderr and return exit code 1.
% !caps: (!io !fs)
% -spec xac_err(string()) -> integer().
xac_err(Msg) ->
    xac_write_stderr(("xa_cli: error: " ++ Msg ++ "\n")),
    1.

%% Convert negative signal exit codes from sys-exec into standard POSIX 128+sig status codes.
% -spec xac_norm_rc(integer()) -> integer().
xac_norm_rc(Rc) ->
    case (Rc < 0) of
        true -> al_wrap((128 + al_wrap((0 - Rc))));
        false -> Rc
    end.

%% Relay captured child stdout and stderr verbatim to the CLI's own streams.
% !caps: (!io !fs)
% -spec xac_forward_io(string(), string()) -> any().
xac_forward_io(Out, Err) ->
    xac_write_stdout(Out),
    xac_write_stderr(Err),
    nil.

%% Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte.
% -spec xac_hex_nibble(integer()) -> string().
xac_hex_nibble(V) ->
    case (V < 10) of
        true -> bytes_byte(al_wrap((48 + V)));
        false -> bytes_byte(al_wrap((87 + V)))
    end.

%% Escape a single special or invalid byte into its JSON string escape sequence.
% -spec xac_json_esc_char(integer()) -> string().
xac_json_esc_char(Cc) ->
    case (Cc =:= 92) of
        true -> "\\\\";
        false -> case (Cc =:= 34) of
            true -> "\\\"";
            false -> case (Cc =:= 10) of
                true -> "\\n";
                false -> case (Cc =:= 13) of
                    true -> "\\r";
                    false -> case (Cc =:= 9) of
                        true -> "\\t";
                        false -> ("\\u00" ++ xac_hex_nibble(((Cc bsr 4) band 15)) ++ xac_hex_nibble((Cc band 15)))
                    end
                end
            end
        end
    end.

%% Check whether the byte at index i is in bounds and within the UTF-8 continuation range [lo, hi].
% -spec xac_cont_at_p(string(), integer(), integer(), integer(), integer()) -> boolean().
xac_cont_at_p(S, I, N, Lo, Hi) ->
    ((I < N) andalso (al_at(S, I) >= Lo) andalso (al_at(S, I) =< Hi)).

%% Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
%% byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
%% surrogate, > U+10FFFF, truncated, lone continuation).
% -spec xac_utf8_len(string(), integer(), integer()) -> integer().
xac_utf8_len(S, I, N) ->
    C = al_at(S, I),
    case ((C >= 194) andalso (C =< 223)) of
        true -> case al_truthy(xac_cont_at_p(S, al_wrap((I + 1)), N, 128, 191)) of
            true -> 2;
            false -> 0
        end;
        false -> case (C =:= 224) of
            true -> case (al_truthy(xac_cont_at_p(S, al_wrap((I + 1)), N, 160, 191)) andalso
                al_truthy(xac_cont_at_p(S, al_wrap((I + 2)), N, 128, 191))) of
                true -> 3;
                false -> 0
            end;
            false -> case (C =:= 237) of
                true -> case (al_truthy(xac_cont_at_p(S, al_wrap((I + 1)), N, 128, 159)) andalso
                    al_truthy(xac_cont_at_p(S, al_wrap((I + 2)), N, 128, 191))) of
                    true -> 3;
                    false -> 0
                end;
                false -> case ((C >= 225) andalso (C =< 239)) of
                    true -> case (al_truthy(xac_cont_at_p(S, al_wrap((I + 1)), N, 128, 191)) andalso
                        al_truthy(xac_cont_at_p(S, al_wrap((I + 2)), N, 128, 191))) of
                        true -> 3;
                        false -> 0
                    end;
                    false -> case (C =:= 240) of
                        true -> case (al_truthy(xac_cont_at_p(S, al_wrap((I + 1)), N, 144, 191)) andalso
                            al_truthy(xac_cont_at_p(S, al_wrap((I + 2)), N, 128, 191)) andalso
                            al_truthy(xac_cont_at_p(S, al_wrap((I + 3)), N, 128, 191))) of
                            true -> 4;
                            false -> 0
                        end;
                        false -> case (C =:= 244) of
                            true -> case (al_truthy(xac_cont_at_p(S, al_wrap((I + 1)), N, 128, 143)) andalso
                                al_truthy(xac_cont_at_p(S, al_wrap((I + 2)), N, 128, 191)) andalso
                                al_truthy(xac_cont_at_p(S, al_wrap((I + 3)), N, 128, 191))) of
                                true -> 4;
                                false -> 0
                            end;
                            false -> case ((C >= 241) andalso (C =< 243)) of
                                true -> case (al_truthy(xac_cont_at_p(S, al_wrap((I + 1)), N, 128, 191)) andalso
                                    al_truthy(xac_cont_at_p(S, al_wrap((I + 2)), N, 128, 191)) andalso
                                    al_truthy(xac_cont_at_p(S, al_wrap((I + 3)), N, 128, 191))) of
                                    true -> 4;
                                    false -> 0
                                end;
                                false -> 0
                            end
                        end
                    end
                end
            end
        end
    end.

%% Valid UTF-8 passes through unchanged; every byte of an invalid sequence
%% becomes \u00XX; quote, backslash and controls are escaped.
% -spec xac_json_esc_loop(string(), integer(), integer(), integer(), xac_strlist()) -> string().
xac_json_esc_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true ->
            Acc2 = case (I > Seg) of
                true -> al_cons(al_sub(S, Seg, I), Acc);
                false -> Acc
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cc = al_at(S, I),
            case (Cc < 128) of
                true ->
                    case ((Cc =:= 34) orelse (Cc =:= 92) orelse (Cc < 32)) of
                        true ->
                            Acc2_1 = case (I > Seg) of
                                true -> al_cons(al_sub(S, Seg, I), Acc);
                                false -> Acc
                            end,
                            xac_json_esc_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(xac_json_esc_char(Cc), Acc2_1));
                        false -> xac_json_esc_loop(S, al_wrap((I + 1)), N, Seg, Acc)
                    end;
                false ->
                    Ul = xac_utf8_len(S, I, N),
                    case (Ul > 0) of
                        true -> xac_json_esc_loop(S, al_wrap((I + Ul)), N, Seg, Acc);
                        false ->
                            Acc2_2 = case (I > Seg) of
                                true -> al_cons(al_sub(S, Seg, I), Acc);
                                false -> Acc
                            end,
                            xac_json_esc_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(xac_json_esc_char(Cc), Acc2_2))
                    end
            end
    end.

%% Escape an arbitrary byte string for safe inclusion inside a JSON string literal.
% -spec xac_json_esc(any()) -> string().
xac_json_esc(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> "";
        false ->
            N = al_len(S),
            case (N =:= 0) of
                true -> "";
                false -> xac_json_esc_loop(S, 0, N, 0, nil)
            end
    end.

%% Wrap a JSON-escaped string in double quotes.
% -spec xac_json_str(any()) -> string().
xac_json_str(S) ->
    ("\"" ++ xac_json_esc(S) ++ "\"").

%% Identify unsafe ASCII control bytes (NUL..US except tab/LF/CR, plus DEL) rejected in IPC/CLI inputs.
% -spec xac_bad_ctrl_byte_p(integer()) -> boolean().
xac_bad_ctrl_byte_p(Cc) ->
    ((Cc =:= 127) orelse
        ((Cc < 32) andalso (not ((Cc =:= 9) orelse (Cc =:= 10) orelse (Cc =:= 13))))).

%% Tail-recursively scan a string for disallowed ASCII control bytes.
% -spec xac_has_bad_ctrl_loop(string(), integer(), integer()) -> boolean().
xac_has_bad_ctrl_loop(S, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xac_bad_ctrl_byte_p(al_at(S, I))) of
            true -> true;
            false -> xac_has_bad_ctrl_loop(S, al_wrap((I + 1)), N)
        end
    end.

%% Return true if a string contains any unsafe control byte that could corrupt IPC or generated code.
% -spec xac_has_bad_ctrl_p(any()) -> boolean().
xac_has_bad_ctrl_p(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> nil;
        false -> xac_has_bad_ctrl_loop(S, 0, al_len(S))
    end.

%% Identify any ASCII control byte (NUL..US including tab/LF/CR, plus DEL) forbidden in filesystem paths.
% -spec xac_bad_path_ctrl_byte_p(integer()) -> boolean().
xac_bad_path_ctrl_byte_p(Cc) ->
    ((Cc < 32) orelse (Cc =:= 127)).

%% Tail-recursively scan a path string for disallowed ASCII control bytes (including tab/LF/CR).
% -spec xac_has_bad_path_ctrl_loop(string(), integer(), integer()) -> boolean().
xac_has_bad_path_ctrl_loop(S, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xac_bad_path_ctrl_byte_p(al_at(S, I))) of
            true -> true;
            false -> xac_has_bad_path_ctrl_loop(S, al_wrap((I + 1)), N)
        end
    end.

%% Return true if a filesystem path contains any ASCII control byte (NUL..US or DEL).
% -spec xac_has_bad_path_ctrl_p(any()) -> boolean().
xac_has_bad_path_ctrl_p(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> nil;
        false -> xac_has_bad_path_ctrl_loop(S, 0, al_len(S))
    end.

%% Map a special byte to its Alien string literal escape sequence, dropping raw control bytes.
% -spec xac_lisp_esc_char(integer()) -> string().
xac_lisp_esc_char(Cc) ->
    case (Cc =:= 92) of
        true -> "\\\\";
        false -> case (Cc =:= 34) of
            true -> "\\\"";
            false -> case (Cc =:= 10) of
                true -> "\\n";
                false -> case (Cc =:= 13) of
                    true -> "\\r";
                    false -> case (Cc =:= 9) of
                        true -> "\\t";
                        false -> ""
                    end
                end
            end
        end
    end.

%% Tail-recursively accumulate escaped chunks for an Alien string literal.
% -spec xac_lisp_esc_loop(string(), integer(), integer(), integer(), xac_strlist()) -> string().
xac_lisp_esc_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true ->
            Acc2 = case (I > Seg) of
                true -> al_cons(al_sub(S, Seg, I), Acc);
                false -> Acc
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 34) orelse (Cc =:= 92) orelse (Cc < 32) orelse (Cc =:= 127)) of
                true ->
                    Acc2_1 = case (I > Seg) of
                        true -> al_cons(al_sub(S, Seg, I), Acc);
                        false -> Acc
                    end,
                    Rep = xac_lisp_esc_char(Cc),
                    Acc3 = case (al_len(Rep) > 0) of
                        true -> al_cons(Rep, Acc2_1);
                        false -> Acc2_1
                    end,
                    xac_lisp_esc_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), Acc3);
                false -> xac_lisp_esc_loop(S, al_wrap((I + 1)), N, Seg, Acc)
            end
    end.

%% Escape quotes, backslashes, and control bytes for embedding a string inside generated Alien source.
% -spec xac_lisp_esc(any()) -> string().
xac_lisp_esc(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> "";
        false ->
            N = al_len(S),
            case (N =:= 0) of
                true -> "";
                false -> xac_lisp_esc_loop(S, 0, N, 0, nil)
            end
    end.

%% Format a string as a double-quoted Alien string literal.
% -spec xac_lisp_str(any()) -> string().
xac_lisp_str(S) ->
    ("\"" ++ xac_lisp_esc(S) ++ "\"").

%% Tail-recursively escape embedded single quotes for POSIX single-quoted shell strings.
% -spec xac_sh_quote_loop(string(), integer(), integer(), integer(), xac_strlist()) -> string().
xac_sh_quote_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true -> Acc2 = case (I > Seg) of
            true -> al_cons(al_sub(S, Seg, I), Acc);
            false -> Acc
        end,
        bytes_concat(lists:reverse(Acc2));
        false -> case (al_at(S, I) =:= 39) of
            true -> Acc2_1 = case (I > Seg) of
                true -> al_cons(al_sub(S, Seg, I), Acc);
                false -> Acc
            end,
            xac_sh_quote_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons("'\\''", Acc2_1));
            false -> xac_sh_quote_loop(S, al_wrap((I + 1)), N, Seg, Acc)
        end
    end.

%% Safely wrap a string in POSIX single quotes for shell commands and git textconv config.
% -spec xac_sh_quote(any()) -> string().
xac_sh_quote(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> "''";
        false -> ("'" ++ xac_sh_quote_loop(S, 0, al_len(S), 0, nil) ++ "'")
    end.

%% Test list membership by structural equality.
% -spec xac_list_contains_p(list(A), A) -> boolean().
xac_list_contains_p(Xs, Target) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= Target) of
            true -> true;
            false -> xac_list_contains_p(al_cdr(Xs), Target)
        end
    end.

%% Check whether a byte code is ASCII whitespace (space, tab, LF, CR).
% -spec xac_ws_byte_p(integer()) -> boolean().
xac_ws_byte_p(Cc) ->
    ((Cc =:= 32) orelse (Cc =:= 9) orelse (Cc =:= 10) orelse (Cc =:= 13)).

%% Advance past leading ASCII whitespace to find the first non-blank index.
% -spec xac_trim_left(string(), integer(), integer()) -> integer().
xac_trim_left(S, I, N) ->
    case (I >= N) of
        true -> I;
        false -> case al_truthy(xac_ws_byte_p(al_at(S, I))) of
            true -> xac_trim_left(S, al_wrap((I + 1)), N);
            false -> I
        end
    end.

%% Retreat past trailing ASCII whitespace to find the trimmed exclusive end index.
% -spec xac_trim_right(string(), integer(), integer()) -> integer().
xac_trim_right(S, Lo, Hi) ->
    case (Hi =< Lo) of
        true -> Lo;
        false -> case al_truthy(xac_ws_byte_p(al_at(S, al_wrap((Hi - 1))))) of
            true -> xac_trim_right(S, Lo, al_wrap((Hi - 1)));
            false -> Hi
        end
    end.

%% Strip leading and trailing ASCII whitespace, returning empty string for nil.
% -spec xac_trim(any()) -> string().
xac_trim(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> "";
        false ->
            N = al_len(S),
            Lo = xac_trim_left(S, 0, N),
            Hi = xac_trim_right(S, Lo, N),
            al_sub(S, Lo, Hi)
    end.

%% Check whether a string begins with the given prefix.
% -spec xac_starts_with_p(any(), any()) -> boolean().
xac_starts_with_p(S, Pfx) ->
    case ((S =:= nil orelse S =:= []) orelse (Pfx =:= nil orelse Pfx =:= [])) of
        true -> nil;
        false ->
            Sn = al_len(S),
            Pn = al_len(Pfx),
            ((Sn >= Pn) andalso (al_sub(S, 0, Pn) =:= Pfx))
    end.

%% Compare needle bytes against haystack starting at pos.
% -spec xac_match_at_loop(string(), integer(), string(), integer(), integer()) -> boolean().
xac_match_at_loop(Hay, Pos, Needle, J, Nlen) ->
    case (J >= Nlen) of
        true -> true;
        false -> case (al_at(Hay, al_wrap((Pos + J))) =:= al_at(Needle, J)) of
            true -> xac_match_at_loop(Hay, Pos, Needle, al_wrap((J + 1)), Nlen);
            false -> nil
        end
    end.

%% Linearly scan haystack positions for the first occurrence of needle.
% -spec xac_str_find_loop(string(), integer(), integer(), string(), integer()) -> integer().
xac_str_find_loop(Hay, Pos, Maxpos, Needle, Nlen) ->
    case (Pos > Maxpos) of
        true -> -1;
        false -> case al_truthy(xac_match_at_loop(Hay, Pos, Needle, 0, Nlen)) of
            true -> Pos;
            false -> xac_str_find_loop(Hay, al_wrap((Pos + 1)), Maxpos, Needle, Nlen)
        end
    end.

%% Find the first index of needle in hay at or after start, returning -1 if absent.
% -spec xac_str_find_from(any(), any(), integer()) -> integer().
xac_str_find_from(Hay, Needle, Start) ->
    case ((Hay =:= nil orelse Hay =:= []) orelse (Needle =:= nil orelse Needle =:= [])) of
        true -> -1;
        false ->
            Hlen = al_len(Hay),
            Nlen = al_len(Needle),
            case (Nlen =:= 0) of
                true -> Start;
                false -> case ((Start < 0) orelse (al_wrap((Start + Nlen)) > Hlen)) of
                    true -> -1;
                    false -> xac_str_find_loop(Hay, Start, al_wrap((Hlen - Nlen)), Needle, Nlen)
                end
            end
    end.

%% Return true if needle occurs anywhere in hay.
% -spec xac_str_contains_p(any(), any()) -> boolean().
xac_str_contains_p(Hay, Needle) ->
    (xac_str_find_from(Hay, Needle, 0) >= 0).

%% Scan forward to the next LF or CR line break, or end of string.
% -spec xac_find_nl(string(), integer(), integer()) -> integer().
xac_find_nl(S, I, N) ->
    case (I >= N) of
        true -> N;
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 10) orelse (Cc =:= 13)) of
                true -> I;
                false -> xac_find_nl(S, al_wrap((I + 1)), N)
            end
    end.

%% Advance past leading whitespace and blank lines before extracting an error summary.
% -spec xac_skip_ws_nl(string(), integer(), integer()) -> integer().
xac_skip_ws_nl(S, I, N) ->
    case (I >= N) of
        true -> I;
        false -> case al_truthy(xac_ws_byte_p(al_at(S, I))) of
            true -> xac_skip_ws_nl(S, al_wrap((I + 1)), N);
            false -> I
        end
    end.

%% Extract the headline diagnostic line before any Backtrace section, stripping a leading LispError prefix.
% -spec xac_first_err_line(any()) -> string().
xac_first_err_line(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> "";
        false ->
            N = al_len(S),
            St = xac_skip_ws_nl(S, 0, N),
            S1 = al_sub(S, St, N),
            Bt = xac_str_find_from(S1, "\nBacktrace:", 0),
            S2 = case (Bt >= 0) of
                true -> al_sub(S1, 0, Bt);
                false -> S1
            end,
            Nl = xac_find_nl(S2, 0, al_len(S2)),
            Line = al_sub(S2, 0, Nl),
            Ln = al_len(Line),
            case ((Ln >= 11) andalso (al_sub(Line, 0, 11) =:= "LispError: ")) of
                true -> al_sub(Line, 11, Ln);
                false -> Line
            end
    end.

%% Map a compiler or runtime error message to a structured JSON diagnostic error kind.
% -spec xac_classify_err(string()) -> string().
xac_classify_err(Msg) ->
    case al_truthy(xac_str_contains_p(Msg, "Security error")) of
        true -> "security_error";
        false -> case al_truthy(xac_str_contains_p(Msg, "Module error")) of
            true -> "module_error";
            false -> case (al_truthy(xac_str_contains_p(Msg, "Type error")) orelse
                al_truthy(xac_str_contains_p(Msg, "Strict type error")) orelse
                al_truthy(xac_str_contains_p(Msg, "type error"))) of
                true -> "type_error";
                false -> case al_truthy(xac_str_contains_p(Msg, "Capability error")) of
                    true -> "capability_error";
                    false -> case (al_truthy(xac_str_contains_p(Msg, "Pure error")) orelse
                        al_truthy(xac_str_contains_p(Msg, "Pure mode forbids"))) of
                        true -> "pure_error";
                        false -> case al_truthy(xac_str_contains_p(Msg, "Contract violation")) of
                            true -> "contract_violation";
                            false -> case (al_truthy(xac_str_contains_p(Msg, "Non-exhaustive match")) orelse
                                al_truthy(xac_str_contains_p(Msg, "Match error"))) of
                                true -> "match_error";
                                false -> case (al_truthy(xac_str_contains_p(Msg, "parse error")) orelse
                                    al_truthy(xac_str_contains_p(Msg, "Parse error"))) of
                                    true -> "parse_error";
                                    false -> case (al_truthy(xac_str_contains_p(Msg, "Unbound variable")) orelse
                                        al_truthy(xac_str_contains_p(Msg, "Unbound function")) orelse
                                        al_truthy(xac_str_contains_p(Msg, "Undefined function"))) of
                                        true -> "name_error";
                                        false -> "runtime_error"
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Scan forward to the delimiter ending a function name inside an error diagnostic.
% -spec xac_fn_end_loop(string(), integer(), integer()) -> integer().
xac_fn_end_loop(S, I, N) ->
    case (I >= N) of
        true -> I;
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 58) orelse
                (Cc =:= 32) orelse
                (Cc =:= 9) orelse
                (Cc =:= 10) orelse
                (Cc =:= 13) orelse
                (Cc =:= 41) orelse
                (Cc =:= 44)) of
                true -> I;
                false -> xac_fn_end_loop(S, al_wrap((I + 1)), N)
            end
    end.

%% Parse the failing function name following 'in ' in a compiler or runtime error headline.
% -spec xac_extract_err_fn(any()) -> string().
xac_extract_err_fn(Msg) ->
    case (Msg =:= nil orelse Msg =:= []) of
        true -> "";
        false ->
            P0 = xac_str_find_from(Msg, " in ", 0),
            Start = case (P0 >= 0) of
                true -> al_wrap((P0 + 4));
                false -> case al_truthy(xac_starts_with_p(Msg, "in ")) of
                    true -> 3;
                    false -> -1
                end
            end,
            case (Start < 0) of
                true -> "";
                false ->
                    End = xac_fn_end_loop(Msg, Start, al_len(Msg)),
                    case (End > Start) of
                        true -> al_sub(Msg, Start, End);
                        false -> ""
                    end
            end
    end.

%% Print a single-line JSON error envelope with stage, kind, function name, exit code, and elapsed ms.
% !caps: !io
% -spec xac_emit_json_err_fn(string(), string(), string(), integer(), integer()) -> integer().
xac_emit_json_err_fn(Stage, Msg, DefaultFn, Rc, T0) ->
    Core = xac_first_err_line(Msg),
    Kind = case (Stage =:= "cli") of
        true -> "cli_error";
        false -> xac_classify_err(Core)
    end,
    Efn = xac_extract_err_fn(Core),
    Fn = case (al_len(Efn) > 0) of
        true -> Efn;
        false -> DefaultFn
    end,
    Ms = xac_format_ms((sys_time_ns() - T0)),
    print(
        bytes_concat(
            [
                "{\"ok\":false,\"stage\":",
                xac_json_str(Stage),
                ",\"kind\":",
                xac_json_str(Kind),
                ",\"fn\":",
                xac_json_str(Fn),
                ",\"error\":",
                xac_json_str(Core),
                ",\"rc\":",
                al_str(Rc),
                ",\"ms\":",
                Ms,
                "}"
            ]
        )
    ),
    Rc.

%% Emit a JSON error envelope without a default function name.
% !caps: !io
% -spec xac_emit_json_err(string(), string(), integer(), integer()) -> integer().
xac_emit_json_err(Stage, Msg, Rc, T0) ->
    xac_emit_json_err_fn(Stage, Msg, "", Rc, T0).

%% Report a CLI error as structured JSON when --json is set, or as a stderr message otherwise.
% !caps: (!io !fs)
% -spec xac_err_opts(xac_opts(), string(), string(), integer(), integer()) -> integer().
xac_err_opts(Opts, Stage, Msg, Rc, T0) ->
    case al_truthy(maps:get("json", Opts, nil)) of
        true -> xac_emit_json_err(Stage, Msg, Rc, T0);
        false ->
            xac_write_stderr(("xa_cli: error: " ++ Msg ++ "\n")),
            Rc
    end.

%% Choose the best available failure message, preferring non-empty stderr, then stdout, then a fallback.
% -spec xac_pick_err_msg(string(), string(), string()) -> string().
xac_pick_err_msg(Out, Err, Fallback) ->
    Te = xac_trim(Err),
    case (al_len(Te) > 0) of
        true -> Err;
        false ->
            To = xac_trim(Out),
            case (al_len(To) > 0) of
                true -> Out;
                false -> Fallback
            end
    end.

%% Scan newline-separated output for the first line matching a Lean diagnostic needle (`: error:`, `: warning:`, `sorryAx`).
% -spec xac_find_line_with(string(), integer(), integer(), string()) -> any().
xac_find_line_with(S, Pos, N, Needle) ->
    case (Pos >= N) of
        true -> nil;
        false ->
            Nl = xac_find_nl(S, Pos, N),
            Line = xac_trim(al_sub(S, Pos, Nl)),
            Nxt = case (Nl < N) of
                true -> al_wrap((Nl + 1));
                false -> N
            end,
            case ((al_len(Line) > 0) andalso al_truthy(xac_str_contains_p(Line, Needle))) of
                true -> Line;
                false -> xac_find_line_with(S, Nxt, N, Needle)
            end
    end.

%% Pick the actual Lean 4 error/warning diagnostic line ahead of informational `#print axioms` stdout lines.
% -spec xac_pick_lean_err_msg(string(), string(), string()) -> string().
xac_pick_lean_err_msg(Out, Err, Fallback) ->
    Full = (Err ++ "\n" ++ Out),
    case xac_find_line_with(Full, 0, al_len(Full), ": error:") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xac_find_line_with(Full, 0, al_len(Full), "error:") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xac_find_line_with(Full, 0, al_len(Full), "sorryAx") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xac_find_line_with(Full, 0, al_len(Full), ": warning:") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xac_pick_err_msg(Out, Err, Fallback)
                            end
                    end
            end
    end.

%% Format a nanosecond duration as milliseconds rounded to one decimal place.
% -spec xac_format_ms(integer()) -> string().
xac_format_ms(DtNs) ->
    SafeDt = case (DtNs < 0) of
        true -> 0;
        false -> DtNs
    end,
    Tenths = al_div((SafeDt + 50000), 100000),
    Whole = al_div(Tenths, 10),
    Frac = al_mod(Tenths, 10),
    (al_str(Whole) ++ "." ++ al_str(Frac)).

%% Tail-recursively parse unsigned base-10 ASCII digits in signed 61-bit fixnum range, returning nil on non-digits or overflow.
% -spec xac_parse_uint_loop(string(), integer(), integer(), integer()) -> any().
xac_parse_uint_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true ->
                    D = al_wrap((C - 48)),
                    case ((Acc > 115292150460684697) orelse ((Acc =:= 115292150460684697) andalso (D > 5))) of
                        true -> nil;
                        false -> xac_parse_uint_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + D)))
                    end;
                false -> nil
            end
    end.

%% Parse a non-empty unsigned decimal integer string for numeric CLI flags and PIDs.
% -spec xac_parse_uint(any()) -> any().
xac_parse_uint(S) ->
    case ((S =:= nil orelse S =:= []) orelse (not is_list(S))) of
        true -> nil;
        false ->
            N = al_len(S),
            case (N =:= 0) of
                true -> nil;
                false -> xac_parse_uint_loop(S, 0, N, 0)
            end
    end.

%% Scan backward to find the last '/' separator in a path, or -1 if none.
% -spec xac_last_slash(string(), integer()) -> integer().
xac_last_slash(S, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= 47) of
            true -> I;
            false -> xac_last_slash(S, al_wrap((I - 1)))
        end
    end.

%% Return the parent directory portion of a POSIX path.
% -spec xac_dirname(string()) -> string().
xac_dirname(Path) ->
    N = al_len(Path),
    Idx = xac_last_slash(Path, al_wrap((N - 1))),
    case (Idx < 0) of
        true -> ".";
        false -> case (Idx =:= 0) of
            true -> "/";
            false -> al_sub(Path, 0, Idx)
        end
    end.

%% Join a directory and filename with a single slash separator.
% -spec xac_path_join(string(), string()) -> string().
xac_path_join(Dir, Name) ->
    N = al_len(Dir),
    case (N =:= 0) of
        true -> Name;
        false -> case (al_at(Dir, -1) =:= 47) of
            true -> (Dir ++ Name);
            false -> (Dir ++ "/" ++ Name)
        end
    end.

%% Test whether a CLI token starts with '-', indicating an option flag.
% -spec xac_starts_with_dash(string()) -> boolean().
xac_starts_with_dash(S) ->
    ((al_len(S) > 0) andalso (al_at(S, 0) =:= 45)).

%% Probe sys-stat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so CLI file checks emit diagnostics.
% !caps: (!fs-ro !try)
% -spec xac_try_stat(string()) -> any().
xac_try_stat(Path) ->
    R = al_try(fun() -> sys_stat(Path) end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% Probe sys-lstat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so symlink/path checks fail closed.
% !caps: (!fs-ro !try)
% -spec xac_try_lstat(string()) -> any().
xac_try_lstat(Path) ->
    R = al_try(fun() -> sys_lstat(Path) end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% Read a file under xa-try, returning `(cons t bytes)` or `(cons nil err-msg)` so CLI/JSON modes never backtrace on EACCES.
% !caps: (!fs-ro !try)
% -spec xac_try_read_file(string()) -> xac_result(any()).
xac_try_read_file(Path) ->
    R = al_try(fun() -> read_file(Path) end),
    case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)) of
        true -> al_cons(true, al_at(R, 1));
        false -> al_cons(nil, ("cannot read file: " ++ Path))
    end.

%% Check via sys-stat that a path exists and is a regular file (S_IFREG).
% !caps: (!fs-ro !try)
% -spec xac_regular_file_p(string()) -> boolean().
xac_regular_file_p(Path) ->
    St = xac_try_stat(Path),
    ((not (St =:= nil orelse St =:= [])) andalso
        (not al_truthy(al_nth(3, St))) andalso
        ((al_nth(2, St) band 61440) =:= 32768)).

%% Check via sys-stat that a non-directory path has at least one execute permission bit.
% !caps: (!fs-ro !try)
% -spec xac_executable_p(string()) -> boolean().
xac_executable_p(Path) ->
    St = xac_try_stat(Path),
    ((not (St =:= nil orelse St =:= [])) andalso
        (not al_truthy(al_nth(3, St))) andalso
        (not ((al_nth(2, St) band 73) =:= 0))).

%% Return a file's byte length from sys-stat, or 0 if stat fails.
% !caps: (!fs-ro !try)
% -spec xac_file_size(string()) -> integer().
xac_file_size(Path) ->
    al_list_head_or(xac_try_stat(Path), 0).

%% Check whether a path is non-empty and starts with '/'.
% -spec xac_abs_path_p(any()) -> boolean().
xac_abs_path_p(P) ->
    ((not (P =:= nil orelse P =:= [])) andalso (al_len(P) > 0) andalso (al_at(P, 0) =:= 47)).

%% Check via a precomputed sys-stat tuple whether a path is a regular file (S_IFREG).
% local
% -spec xac_stat_regular_p(any()) -> boolean().
xac_stat_regular_p(St) ->
    ((not (St =:= nil orelse St =:= [])) andalso
        (not al_truthy(al_nth(3, St))) andalso
        ((al_nth(2, St) band 61440) =:= 32768)).

%% Check via a precomputed sys-stat tuple whether a path is an executable regular file (S_IFREG + x-bit).
% local
% -spec xac_stat_regular_exec_p(any()) -> boolean().
xac_stat_regular_exec_p(St) ->
    case (not (St =:= nil orelse St =:= [])) of
        true ->
            case (not al_truthy(al_nth(3, St))) of
                true ->
                    begin
                        Mode = al_nth(2, St),
                        (((Mode band 61440) =:= 32768) andalso (not ((Mode band 73) =:= 0)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Check via a single sys-stat that a path exists, is a regular file (S_IFREG), and has an execute bit.
% !caps: (!fs-ro !try)
% -spec xac_regular_exec_p(string()) -> boolean().
xac_regular_exec_p(Path) ->
    xac_stat_regular_exec_p(xac_try_stat(Path)).

%% Return (path . stat-tuple) for the first absolute, regular, executable path from a candidate list, or nil.
% local
% !caps: (!fs-ro !try)
% -spec xac_probe_exec_st(xac_strlist()) -> any().
xac_probe_exec_st(Paths) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false ->
            P = al_car(Paths),
            case al_truthy(xac_abs_path_p(P)) of
                true ->
                    St = xac_try_stat(P),
                    case al_truthy(xac_stat_regular_exec_p(St)) of
                        true -> al_cons(P, St);
                        false -> xac_probe_exec_st(al_cdr(Paths))
                    end;
                false -> xac_probe_exec_st(al_cdr(Paths))
            end
    end.

%% Return the first absolute, regular, executable path from a candidate list.
% !caps: (!fs-ro !try)
% -spec xac_probe_exec(xac_strlist()) -> any().
xac_probe_exec(Paths) ->
    Hit = xac_probe_exec_st(Paths),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false -> al_car(Hit)
    end.

%% Security: only absolute $PATH entries without "."/".." segments are searched (never `command -v`, which in bash's
%% POSIX mode turns an empty or "." entry into "$PWD/./tool"), so a CWD-relative or repo-planted tool is never run.
% !caps: (!fs-ro !exec !try)
% -spec xac_which(string()) -> any().
xac_which(Name) ->
    Ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            "set -f; unset -f printf test 2>/dev/null; case \"$1\" in ''|*/*) exit 1;; esac; IFS=:; for _d in $PATH; do case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ]; then printf %s \"$_p\"; exit 0; fi; done; exit 1",
            "_",
            Name
        ],
        ""
    ),
    Rc = al_nth(0, Ex),
    Out = xac_trim(al_nth(1, Ex)),
    case ((Rc =:= 0) andalso al_truthy(xac_abs_path_p(Out)) andalso al_truthy(xac_executable_p(Out))) of
        true -> Out;
        false -> nil
    end.

%% POSIX shell trust predicates for tool discovery (the lib/sh.aln policy): same-named shell functions are unset
%% and external tools run with PATH pinned; upg_ok/chk/anc_ok vet ownership and writability of every ancestor up to /,
%% chk_hit vets a hit and its readlink -f target, and path_hit prints the first vetted absolute-$PATH match.
% -spec xac_sh_trust_fns() -> string().
xac_sh_trust_fns() ->
    "set -f; unset -f ls id getent readlink printf test 2>/dev/null; upg_ok() { u=$(PATH=/usr/bin:/bin id -un 2>/dev/null) || return 1; [ \"$1\" = \"$u\" ] || return 1; ent=$(PATH=/usr/bin:/bin getent group \"$1\" 2>/dev/null) || return 1; mem=\"${ent##*:}\"; [ -z \"$mem\" ] || [ \"$mem\" = \"$u\" ]; }; chk() { [ -O \"$1\" ] || return 1; m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; upg_ok \"$5\" || return 1;; esac; return 0; }; anc_ok() { d=\"$1\"; while :; do m=$(PATH=/usr/bin:/bin ls -ldL -- \"$d\" 2>/dev/null) || return 1; case \"$m\" in ????????w[tT]*) ;; ????????w*) return 1;; ?????w*) set -- \"$d\" $m; upg_ok \"$5\" || return 1; d=\"$1\";; esac; [ \"$d\" = / ] && return 0; n=\"${d%/*}\"; [ -n \"$n\" ] || n=/; d=\"$n\"; done; }; no_ww() { m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; esac; return 0; }; under_home() { case \"$HOME\" in /*) ;; *) return 1;; esac; h=\"$HOME\"; while [ \"${#h}\" -gt 1 ]; do case \"$h\" in */) h=\"${h%/}\";; *) break;; esac; done; [ \"$h\" != \"/\" ] || return 1; case \"$1\" in \"$h\"|\"$h\"/*) return 0;; esac; rh=$(PATH=/usr/bin:/bin readlink -f -- \"$h\" 2>/dev/null || true); rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null || true); if [ -n \"$rh\" ] && [ \"$rh\" != \"/\" ] && [ -n \"$rp\" ]; then case \"$rp\" in \"$rh\"|\"$rh\"/*) return 0;; esac; fi; return 1; }; chk_hit() { [ -f \"$1\" ] && [ -x \"$1\" ] || return 1; hd=\"${1%/*}\"; [ -n \"$hd\" ] || hd=\"/\"; no_ww \"$hd\" && no_ww \"$1\" && anc_ok \"$hd\" || return 1; rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null) || return 1; [ -n \"$rp\" ] || return 1; rhd=\"${rp%/*}\"; [ -n \"$rhd\" ] || rhd=\"/\"; no_ww \"$rhd\" && no_ww \"$rp\" && anc_ok \"$rhd\" || return 1; if under_home \"$1\"; then chk \"$hd\" && chk \"$1\" || return 1; fi; if under_home \"$rp\"; then chk \"$rhd\" && chk \"$rp\" || return 1; fi; return 0; }; path_hit() ( _ifs=\"$IFS\"; IFS=:; set -f; for _d in $PATH; do IFS=\"$_ifs\"; case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ] && chk_hit \"$_p\"; then printf '%s' \"$_p\"; exit 0; fi; done; exit 1 )".

%% Strip trailing '/' characters from a non-root path so lstat inspects the link itself.
% -spec xac_strip_trailing_slashes_loop(string(), integer()) -> string().
xac_strip_trailing_slashes_loop(P, Hi) ->
    case ((Hi > 1) andalso (al_at(P, al_wrap((Hi - 1))) =:= 47)) of
        true -> xac_strip_trailing_slashes_loop(P, al_wrap((Hi - 1)));
        false -> al_sub(P, 0, Hi)
    end.

%% Return path with any redundant trailing slashes removed while preserving root "/".
% -spec xac_strip_trailing_slashes(string()) -> string().
xac_strip_trailing_slashes(P) ->
    N = al_len(P),
    case (N =< 1) of
        true -> P;
        false -> xac_strip_trailing_slashes_loop(P, N)
    end.

%% Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK = 0120000).
% !caps: (!fs-ro !try)
% -spec xac_lstat_symlink_p(string()) -> boolean().
xac_lstat_symlink_p(P) ->
    St = xac_try_lstat(P),
    ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 40960)).

%% Check via sys-lstat whether a path entry itself is a non-symlink regular file (S_IFREG = 0100000).
% !caps: (!fs-ro !try)
% -spec xac_lstat_regular_p(string()) -> boolean().
xac_lstat_regular_p(P) ->
    St = xac_try_lstat(P),
    ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 32768)).

%% Tail-recursively split a path string on '/' into non-empty path segments.
% -spec xac_split_path_segs_loop(string(), integer(), integer(), integer(), xac_strlist()) -> xac_strlist().
xac_split_path_segs_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true -> lists:reverse(case (I > Start) of
    true -> al_cons(al_sub(S, Start, I), Acc);
    false -> Acc
end);
        false -> case (al_at(S, I) =:= 47) of
            true -> Acc2 = case (I > Start) of
                true -> al_cons(al_sub(S, Start, I), Acc);
                false -> Acc
            end,
            xac_split_path_segs_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), Acc2);
            false -> xac_split_path_segs_loop(S, al_wrap((I + 1)), N, Start, Acc)
        end
    end.

%% Split a POSIX path into its non-empty '/' delimited segments.
% -spec xac_split_path_segs(string()) -> xac_strlist().
xac_split_path_segs(S) ->
    xac_split_path_segs_loop(S, 0, al_len(S), 0, nil).

%% Pop the last component of a canonical absolute path, clamping at root "/".
% -spec xac_path_parent(string()) -> string().
xac_path_parent(Cur) ->
    N = al_len(Cur),
    case (N =< 1) of
        true -> "/";
        false ->
            Idx = xac_last_slash(Cur, al_wrap((N - 1))),
            case (Idx =< 0) of
                true -> "/";
                false -> al_sub(Cur, 0, Idx)
            end
    end.

%% Walk canonical path segments via sys-lstat and sys-readlink (capped at 40 hops), matching readlink -f or -m.
% !caps: (!fs-ro !try)
% -spec xac_realpath_loop(string(), xac_strlist(), integer(), boolean(), boolean()) -> any().
xac_realpath_loop(Cur, Segs, Hops, AllowMissing, Trail) ->
    case (Hops > 40) of
        true -> nil;
        false -> case (Segs =:= nil orelse Segs =:= []) of
            true -> case ((not al_truthy(AllowMissing)) andalso al_truthy(Trail) andalso (not (Cur =:= "/"))) of
                true ->
                    St = xac_try_lstat(Cur),
                    case ((not (St =:= nil orelse St =:= [])) andalso al_null(al_nth(3, St))) of
                        true -> nil;
                        false -> Cur
                    end;
                false -> Cur
            end;
            false -> Seg = al_car(Segs),
            Rem = al_cdr(Segs),
            case ((Seg =:= "") orelse (Seg =:= ".")) of
                true -> xac_realpath_loop(Cur, Rem, Hops, AllowMissing, Trail);
                false -> case (Seg =:= "..") of
                    true -> xac_realpath_loop(xac_path_parent(Cur), Rem, Hops, AllowMissing, Trail);
                    false -> NextP = case (Cur =:= "/") of
                        true -> ("/" ++ Seg);
                        false -> (Cur ++ "/" ++ Seg)
                    end,
                    St_1 = xac_try_lstat(NextP),
                    case ((not (St_1 =:= nil orelse St_1 =:= [])) andalso ((al_nth(2, St_1) band 61440) =:= 40960)) of
                        true -> Target = sys_readlink(NextP),
                        case ((Target =:= nil orelse Target =:= []) orelse
                            (al_len(Target) =:= 0) orelse
                            al_truthy(xac_has_bad_ctrl_p(Target))) of
                            true -> nil;
                            false ->
                                Ttrail = ((al_len(Target) > 1) andalso (al_at(Target, -1) =:= 47)),
                                Tsegs = xac_split_path_segs(Target),
                                Ntrail = case (Rem =:= nil orelse Rem =:= []) of
                                    true -> case Trail of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Ttrail end;
                                    false -> Trail
                                end,
                                Base = case al_truthy(xac_abs_path_p(Target)) of
                                    true -> "/";
                                    false -> Cur
                                end,
                                xac_realpath_loop(Base, (Tsegs ++ Rem), al_wrap((Hops + 1)), AllowMissing, Ntrail)
                        end;
                        false -> case al_truthy(AllowMissing) of
                            true -> xac_realpath_loop(NextP, Rem, Hops, true, Trail);
                            false -> case (Rem =:= nil orelse Rem =:= []) of
                                true -> xac_realpath_loop(NextP, nil, Hops, nil, Trail);
                                false -> case ((not (St_1 =:= nil orelse St_1 =:= [])) andalso (not al_null(al_nth(3, St_1)))) of
                                    true -> xac_realpath_loop(NextP, Rem, Hops, nil, Trail);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Canonicalize path using native syscalls without forking; allow-missing selects readlink -m vs -f rules.
% !caps: (!fs-ro !try)
% -spec xac_realpath_core(any(), boolean()) -> any().
xac_realpath_core(Path, AllowMissing) ->
    case ((Path =:= nil orelse Path =:= []) orelse
        (al_len(Path) =:= 0) orelse
        al_truthy(xac_has_bad_ctrl_p(Path))) of
        true -> nil;
        false ->
            Trail = ((al_len(Path) > 1) andalso (al_at(Path, -1) =:= 47)),
            AbsP = case al_truthy(xac_abs_path_p(Path)) of
                true -> Path;
                false ->
                    Cwd = xac_current_dir(),
                    case (Cwd =:= nil orelse Cwd =:= []) of
                        true -> nil;
                        false -> xac_path_join(Cwd, Path)
                    end
            end,
            case (AbsP =:= nil orelse AbsP =:= []) of
                true -> nil;
                false -> xac_realpath_loop("/", xac_split_path_segs(AbsP), 0, AllowMissing, Trail)
            end
    end.

%% Canonical absolute path of PATH (symlinks resolved, matching readlink -f) or nil.
% !caps: (!fs-ro !try)
% -spec xac_realpath(any()) -> any().
xac_realpath(Path) ->
    xac_realpath_core(Path, nil).

%% Canonical absolute path of PATH allowing missing components (matching readlink -m) or nil.
% !caps: (!fs-ro !try)
% -spec xac_realpath_missing(any()) -> any().
xac_realpath_missing(Path) ->
    xac_realpath_core(Path, true).

%% Directory of the running binary, read from /proc/self/exe without forking (Linux, never argv[0]/CWD); without
%% /proc (macOS) an absolute argv[0], or a relative one containing '/' (`build/alien`) canonicalized against the CWD.
% !caps: (!fs-ro !try)
% -spec xac_real_self_dir(string()) -> string().
xac_real_self_dir(Argv0) ->
    Out = sys_readlink("/proc/self/exe"),
    case ((not (Out =:= nil orelse Out =:= [])) andalso
        (al_len(Out) > 1) andalso
        al_truthy(xac_abs_path_p(Out))) of
        true -> xac_dirname(Out);
        false -> case al_truthy(xac_abs_path_p(Argv0)) of
            true -> xac_dirname(Argv0);
            false -> case ((al_len(Argv0) > 0) andalso (string_find(Argv0, "/", 0) >= 0)) of
                true -> Rp = xac_realpath(Argv0),
                case (is_list(Rp) andalso al_truthy(xac_abs_path_p(Rp))) of
                    true -> xac_dirname(Rp);
                    false -> ""
                end;
                false -> ""
            end
        end
    end.

%% Zero-fork macOS host probe for the BSD userland and Apple OS symlink rules: no /proc and the SystemVersion.plist
%% every macOS install ships is a regular file, so every Linux code path stays unchanged.
% !caps: (!fs-ro !try)
% -spec xac_host_is_macos_p() -> boolean().
xac_host_is_macos_p() ->
    case al_null(xac_try_lstat("/proc/self")) of
        true ->
            xac_regular_file_p("/System/Library/CoreServices/SystemVersion.plist");
        false -> nil
    end.

%% Physical directory ("/private/tmp" or "/private/var") behind the two root-owned Apple OS symlinks /tmp and /var
%% on a macOS host, or nil for every other path, link target or host (which the symlink guards keep refusing).
% !caps: (!fs-ro !try)
% -spec xac_apple_os_symlink_target(string()) -> any().
xac_apple_os_symlink_target(P) ->
    case (((P =:= "/tmp") orelse (P =:= "/var")) andalso al_truthy(xac_host_is_macos_p())) of
        true ->
            R = al_try(fun() -> sys_readlink(P) end),
            Tg = case (al_at(R, 0) =:= ok) of
                true -> al_at(R, 1);
                false -> nil
            end,
            Phys = ("/private" ++ P),
            case (is_list(Tg) andalso
                ((Tg =:= ("private" ++ P)) orelse (Tg =:= Phys)) andalso
                (not al_truthy(xac_lstat_symlink_p("/private"))) andalso
                (not al_truthy(xac_lstat_symlink_p(Phys))) andalso
                al_truthy(xac_dir_p(Phys))) of
                true -> Phys;
                false -> nil
            end;
        false -> nil
    end.

%% POSIX shell prelude for macOS-reachable scripts (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
%% runs GNU `stat -c FMT` or the BSD `stat -f` translation (%a %h %Y %Z %s %f %A), `cm_d` applies a directory mode
%% clearing setgid (GNU 5-digit form), `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`), `cp_mode` copies a
%% mode (`chmod --reference`), `os_lnk` admits only the Apple /tmp and /var root symlinks, `sha256_` hashes stdin.
% -spec xac_sh_portable_fns() -> string().
xac_sh_portable_fns() ->
    "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#??}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#??}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; ".

%% Join a candidate binary name onto dir only when dir is an absolute path.
% -spec xac_abs_join(string(), string()) -> string().
xac_abs_join(Dir, Name) ->
    case al_truthy(xac_abs_path_p(Dir)) of
        true -> xac_path_join(Dir, Name);
        false -> ""
    end.

%% Tail-recursively join candidate tool binary names onto an absolute directory path.
% -spec xac_join_all_loop(string(), xac_strlist(), xac_strlist()) -> xac_strlist().
xac_join_all_loop(Dir, Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> xac_join_all_loop(Dir, al_cdr(Names), al_cons(xac_abs_join(Dir, al_car(Names)), Acc))
    end.

%% NOTE: the "self-dir" parameter threaded through the CLI is really argv[0]; the
%% real directory of the running binary is computed lazily via /proc/$PPID/exe.
%% Map candidate tool binary names onto an absolute directory path for sibling probing.
% -spec xac_join_all(string(), xac_strlist()) -> xac_strlist().
xac_join_all(Dir, Names) ->
    xac_join_all_loop(Dir, Names, nil).

%% The real executable (kernel view, symlinks resolved) is always consulted first;
%% argv0 is only a fallback when /proc is unavailable.  Never trust a dir next to a symlink.
%% Returns (path . stat-tuple-or-nil), or nil if no tool is found.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_find_tool_st(string(), xac_strlist()) -> any().
xac_find_tool_st(Argv0, Names) ->
    D = xac_real_self_dir(Argv0),
    Hit = xac_probe_exec_st(xac_join_all(D, Names)),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> Hit;
        false ->
            W = xac_which_first(Names),
            case (W =:= nil orelse W =:= []) of
                true -> nil;
                false -> [W]
            end
    end.

%% Resolve a sibling tool next to the running binary or via trusted PATH lookup.
% !caps: (!fs-ro !exec !try)
% -spec xac_find_tool(string(), xac_strlist()) -> any().
xac_find_tool(Argv0, Names) ->
    Hit = xac_find_tool_st(Argv0, Names),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false -> al_car(Hit)
    end.

%% Resolve the first candidate tool name available via trusted absolute PATH lookup.
% !caps: (!fs-ro !exec !try)
% -spec xac_which_first(xac_strlist()) -> any().
xac_which_first(Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            Hit = xac_which(al_car(Names)),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xac_which_first(al_cdr(Names))
            end
    end.

%% Read $TMPDIR without forking via /proc/self/environ, defaulting to /tmp when unset or empty.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_tmp_base() -> string().
xac_tmp_base() ->
    Td = xac_getenv("TMPDIR"),
    case (is_list(Td) andalso (al_len(Td) > 0)) of
        true -> Td;
        false -> "/tmp"
    end.

%% Create a mode-0700 private temporary directory under $TMPDIR or /tmp using a single mktemp exec when possible.
% !caps: (!fs-ro !exec !try)
% -spec xac_mktemp_dir(string()) -> xac_result(string()).
xac_mktemp_dir(Pfx) ->
    Template = xac_path_join(xac_tmp_base(), (Pfx ++ ".XXXXXX")),
    Ex = sys_exec(["mktemp", "-d", "--", Template], ""),
    Rc = al_nth(0, Ex),
    Out = xac_trim(al_nth(1, Ex)),
    case ((Rc =:= 0) andalso (al_len(Out) > 0)) of
        true ->
            St = xac_try_lstat(Out),
            case ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 4095) =:= 448)) of
                true -> al_cons(true, Out);
                false ->
                    Ch0 = sys_exec(["chmod", "--", "00700", Out], ""),
                    Ch = case (al_nth(0, Ch0) =:= 0) of
                        true -> Ch0;
                        false -> sys_exec(["chmod", "--", "0700", Out], "")
                    end,
                    case (al_nth(0, Ch) =:= 0) of
                        true -> al_cons(true, Out);
                        false ->
                            xac_rm_temp_dir(Out),
                            al_cons(nil, "failed to create private temporary directory")
                    end
            end;
        false -> al_cons(nil, "failed to create private temporary directory")
    end.

%% Recursively delete a temporary directory created by the CLI.
% !caps: !exec
% -spec xac_rm_temp_dir(any()) -> any().
xac_rm_temp_dir(Dir) ->
    case ((not (Dir =:= nil orelse Dir =:= [])) andalso (al_len(Dir) > 0)) of
        true ->
            _ = sys_exec(["/bin/rm", "-rf", "--", Dir], ""),
            nil;
        false -> nil
    end.

%% Return true when every byte of s is an ASCII hex digit or '-'.
% local
% -spec xac_uuid_chars_p(string(), integer(), integer()) -> boolean().
xac_uuid_chars_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            case (((C >= 48) andalso (C =< 57)) orelse
                ((C >= 97) andalso (C =< 102)) orelse
                ((C >= 65) andalso (C =< 70)) orelse
                (C =:= 45)) of
                true -> xac_uuid_chars_p(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Read a 36-byte kernel CSPRNG UUID from /proc/sys/kernel/random/uuid without forking, or nil if unavailable.
% local
% !caps: (!fs-ro !try)
% -spec xac_read_proc_uuid() -> any().
xac_read_proc_uuid() ->
    R = al_try(fun() -> read_file("/proc/sys/kernel/random/uuid") end),
    case (not (al_at(R, 0) =:= ok)) of
        true -> nil;
        false ->
            S = xac_trim(al_at(R, 1)),
            N = al_len(S),
            case ((N >= 36) andalso (N =< 64) andalso al_truthy(xac_uuid_chars_p(S, 0, N))) of
                true -> S;
                false -> nil
            end
    end.

%% Read the effective UID from procfs, or return nil if it cannot be established without a fork.
% local
% !caps: (!fs-ro !try)
% -spec xac_proc_euid() -> any().
xac_proc_euid() ->
    R = al_try(fun() -> read_file("/proc/self/status") end),
    case (not (al_at(R, 0) =:= ok)) of
        true -> nil;
        false ->
            Txt = al_at(R, 1),
            N = al_len(Txt),
            Pos = string_find(Txt, "\nUid:\t", 0),
            case (Pos < 0) of
                true -> nil;
                false ->
                    P0 = al_wrap((Pos + 6)),
                    T1 = bytes_find_byte(Txt, P0, 9),
                    case ((T1 < 0) orelse (al_wrap((T1 + 1)) >= N)) of
                        true -> nil;
                        false ->
                            P1 = al_wrap((T1 + 1)),
                            T2 = bytes_find_byte(Txt, P1, 9),
                            Euid = case (T2 > P1) of
                                true -> al_sub(Txt, P1, T2);
                                false -> ""
                            end,
                            case ((al_len(Euid) > 0) andalso al_truthy(xac_all_digits_p(Euid))) of
                                true -> Euid;
                                false -> nil
                            end
                    end
            end
    end.

%% Restrict the pre-created staging-file path to callers proven not to be root.
% local
% !caps: (!fs-ro !try)
% -spec xac_proc_euid_nonzero_p() -> boolean().
xac_proc_euid_nonzero_p() ->
    Euid = xac_proc_euid(),
    case al_truthy(Euid) of true -> (not (Euid =:= "0")); false -> nil end.

%% Check whether Linux kernel fs.protected_symlinks is enabled ("1") via /proc without forking.
% local
% !caps: (!fs-ro !try)
% -spec xac_protected_symlinks_p() -> boolean().
xac_protected_symlinks_p() ->
    R = al_try(fun() -> read_file("/proc/sys/fs/protected_symlinks") end),
    ((al_at(R, 0) =:= ok) andalso (xac_trim(al_at(R, 1)) =:= "1")).

%% Verify dir is safe for a pre-created mode-0600 CSPRNG staging file without a staging subdirectory:
%% standard root-owned sticky temp dirs (/tmp, /var/tmp, /dev/shm) verified via lstat (non-symlink + sticky bit)
%% under a non-root EUID with kernel protected_symlinks enabled, or a non-group/world-writable dir under a non-root EUID.
% local
% !caps: (!fs-ro !try)
% -spec xac_staging_dir_safe_for_file_p(string()) -> boolean().
xac_staging_dir_safe_for_file_p(Dir) ->
    case ((Dir =:= "/tmp") orelse (Dir =:= "/var/tmp") orelse (Dir =:= "/dev/shm")) of
        true -> St = xac_try_lstat(Dir),
        case (not (St =:= nil orelse St =:= [])) of
            true ->
                case (not al_null(al_nth(3, St))) of
                    true ->
                        begin
                            Mode = al_nth(2, St),
                            case ((Mode band 61440) =:= 16384) of
                                true ->
                                    case (not ((Mode band 512) =:= 0)) of
                                        true ->
                                            case al_truthy(xac_proc_euid_nonzero_p()) of
                                                true ->
                                                    xac_protected_symlinks_p();
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        false -> St_1 = xac_try_stat(Dir),
        case (not (St_1 =:= nil orelse St_1 =:= [])) of
            true ->
                case (not al_null(al_nth(3, St_1))) of
                    true ->
                        begin
                            Mode_1 = al_nth(2, St_1),
                            case ((Mode_1 band 61440) =:= 16384) of
                                true ->
                                    case ((Mode_1 band 18) =:= 0) of true -> xac_proc_euid_nonzero_p(); false -> nil end;
                                false -> nil
                            end
                        end;
                    false -> nil
                end;
            false -> nil
        end
    end.

%% Write a private mode-0600 staging file with a kernel CSPRNG name, or return nil for directory staging.
% local
% !caps: (!fs !try)
% -spec xac_alloc_staging_file(string(), string()) -> any().
xac_alloc_staging_file(Dir, Body) ->
    case ((al_len(Dir) =:= 0) orelse (not al_truthy(xac_staging_dir_safe_for_file_p(Dir)))) of
        true -> nil;
        false ->
            Uuid = xac_read_proc_uuid(),
            case (Uuid =:= nil orelse Uuid =:= []) of
                true -> nil;
                false ->
                    Path = xac_path_join(Dir, (".alien-build." ++ Uuid)),
                    case (not al_null(xac_try_lstat(Path))) of
                        true -> nil;
                        false ->
                            W = al_try(fun() -> bytes_write_file(Body, Path, 384) end),
                            case (not (al_at(W, 0) =:= ok)) of
                                true ->
                                    StFail = xac_try_lstat(Path),
                                    case ((not (StFail =:= nil orelse StFail =:= [])) andalso
                                        al_null(al_nth(3, StFail)) andalso
                                        ((al_nth(2, StFail) band 61440) =:= 32768)) of
                                        true ->
                                            _ = al_try(fun() -> sys_unlink(Path) end),
                                            nil;
                                        false -> nil
                                    end;
                                false ->
                                    St = xac_try_lstat(Path),
                                    case ((not (St =:= nil orelse St =:= [])) andalso
                                        al_null(al_nth(3, St)) andalso
                                        ((al_nth(2, St) band 61440) =:= 32768) andalso
                                        (al_nth(0, St) =:= al_len(Body)) andalso
                                        ((al_nth(2, St) band 511) =:= 384)) of
                                        true -> al_cons(file, Path);
                                        false ->
                                            case ((not (St =:= nil orelse St =:= [])) andalso
                                                al_null(al_nth(3, St)) andalso
                                                ((al_nth(2, St) band 61440) =:= 32768)) of
                                                true ->
                                                    _ = al_try(fun() -> sys_unlink(Path) end),
                                                    nil;
                                                false -> nil
                                            end,
                                            nil
                                    end
                            end
                    end
            end
    end.

%% An explicit tool path without a slash is taken relative to the CWD ("./name"): the
%% runtime never execs a bare name from the CWD, so make the intent explicit.
% -spec xac_explicit_path(any()) -> any().
xac_explicit_path(P) ->
    case ((P =:= nil orelse P =:= []) orelse
        (al_len(P) =:= 0) orelse
        (xac_last_slash(P, al_wrap((al_len(P) - 1))) >= 0)) of
        true -> P;
        false -> ("./" ++ P)
    end.

%% Verify via kernel eaccess (test -x) that the current user can execute path, respecting noexec mounts and POSIX ACLs.
% !caps: (!fs-ro !exec !try)
% -spec xac_exec_ok_p(string()) -> boolean().
xac_exec_ok_p(Path) ->
    St = xac_try_stat(Path),
    case ((St =:= nil orelse St =:= []) orelse
        al_truthy(al_nth(3, St)) orelse
        (not ((al_nth(2, St) band 61440) =:= 32768)) orelse
        ((al_nth(2, St) band 73) =:= 0)) of
        true -> nil;
        false ->
            Rc = al_nth(0, sys_exec(["test", "-x", Path], "")),
            case (Rc =:= 127) of
                true -> (al_nth(0, sys_exec(["/bin/sh", "-c", "[ -x \"$1\" ]", "_", Path], "")) =:= 0);
                false -> (Rc =:= 0)
            end
    end.

%% Resolve a helper tool binary from an explicit CLI override, sibling executable dir, or trusted PATH.
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_tool(xac_opts(), string(), string(), xac_strlist(), string(), string()) -> xac_result(string()).
xac_resolve_tool(Opts, Key, SelfDir, Names, Label, Flag) ->
    Explicit = xac_explicit_path(maps:get(Key, Opts, nil)),
    case (not (Explicit =:= nil orelse Explicit =:= [])) of
        true ->
            case (al_len(Explicit) =:= 0) of
                true -> al_cons(nil, (Label ++ " binary path cannot be empty"));
                false ->
                    St = xac_try_stat(Explicit),
                    case (not al_truthy(xac_stat_regular_p(St))) of
                        true -> al_cons(nil, (Label ++ " binary not found: " ++ Explicit));
                        false -> case (not (al_truthy(xac_stat_regular_exec_p(St)) andalso al_truthy(xac_exec_ok_p(Explicit)))) of
                            true -> al_cons(nil, (Label ++ " binary is not executable: " ++ Explicit));
                            false -> al_cons(true, Explicit)
                        end
                    end
            end;
        false ->
            Hit = xac_find_tool(SelfDir, Names),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> al_cons(true, Hit);
                false -> al_cons(nil, ("no native " ++ al_car(Names) ++ " found (pass " ++ Flag ++ " <path> or run 'make all')"))
            end
    end.

%% Resolve the native Alien compiler binary along with its cached stat tuple (when probed), avoiding redundant stats.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_compiler_st(xac_opts(), string()) -> xac_result(any()).
xac_resolve_compiler_st(Opts, SelfDir) ->
    Explicit = xac_explicit_path(maps:get("compiler", Opts, nil)),
    case (not (Explicit =:= nil orelse Explicit =:= [])) of
        true ->
            case (al_len(Explicit) =:= 0) of
                true -> al_cons(nil, "compiler binary path cannot be empty");
                false ->
                    St = xac_try_stat(Explicit),
                    case (not al_truthy(xac_stat_regular_p(St))) of
                        true -> al_cons(nil, ("compiler binary not found: " ++ Explicit));
                        false -> case (not (al_truthy(xac_stat_regular_exec_p(St)) andalso al_truthy(xac_exec_ok_p(Explicit)))) of
                            true -> al_cons(nil, ("compiler binary is not executable: " ++ Explicit));
                            false -> [true | al_cons(Explicit, St)]
                        end
                    end
            end;
        false ->
            Hit = xac_find_tool_st(SelfDir, ["alien-compiler", "xa_stage2"]),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> al_cons(true, Hit);
                false -> al_cons(nil, "no native compiler found (pass --compiler <path> or run 'make all')")
            end
    end.

%% Resolve the native Alien compiler binary (alien-compiler or xa_stage2) from --compiler, sibling dir, or PATH.
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_compiler(xac_opts(), string()) -> xac_result(string()).
xac_resolve_compiler(Opts, SelfDir) ->
    R = xac_resolve_compiler_st(Opts, SelfDir),
    case al_truthy(al_car(R)) of
        true -> al_cons(true, al_car(al_cdr(R)));
        false -> R
    end.

%% Resolve the native incremental XAO linker binary (alien-link or xa_xao_linker).
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_xao_linker(xac_opts(), string()) -> xac_result(string()).
xac_resolve_xao_linker(Opts, SelfDir) ->
    xac_resolve_tool(
        Opts,
        "xao-linker",
        SelfDir,
        ["alien-link", "xa_xao_linker"],
        "xao linker",
        "--xao-linker"
    ).

%% Resolve the native E-Graph optimizer binary (alien-opt).
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_opt_bin(xac_opts(), string()) -> xac_result(string()).
xac_resolve_opt_bin(Opts, SelfDir) ->
    xac_resolve_tool(Opts, "opt-bin", SelfDir, ["alien-opt"], "optimizer", "--opt-bin").

%% Resolve the native Lean 4 extractor binary (alien-lean).
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_lean_bin(xac_opts(), string()) -> xac_result(string()).
xac_resolve_lean_bin(Opts, SelfDir) ->
    xac_resolve_tool(Opts, "lean-bin", SelfDir, ["alien-lean"], "lean extractor", "--lean-bin").

%% Resolve the native zero-dependency certifying verifier binary (alien-verify).
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_verify_bin(xac_opts(), string()) -> xac_result(string()).
xac_resolve_verify_bin(Opts, SelfDir) ->
    xac_resolve_tool(Opts, "verify-bin", SelfDir, ["alien-verify"], "native verifier", "--verify-bin").

%% Resolve the native Alien source renderer binary (alien-render).
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_render_bin(xac_opts(), string()) -> xac_result(string()).
xac_resolve_render_bin(Opts, SelfDir) ->
    xac_resolve_tool(Opts, "render-bin", SelfDir, ["alien-render"], "render", "--render-bin").

%% Resolve the native Alien formatter binary (alien-fmt).
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_fmt_bin(xac_opts(), string()) -> xac_result(string()).
xac_resolve_fmt_bin(Opts, SelfDir) ->
    xac_resolve_tool(Opts, "fmt-bin", SelfDir, ["alien-fmt"], "formatter", "--fmt-bin").

%% Resolve the native AIR/MIR verifier binary (alien-ir-verify).
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_ir_verify_bin(xac_opts(), string()) -> xac_result(string()).
xac_resolve_ir_verify_bin(Opts, SelfDir) ->
    xac_resolve_tool(
        Opts,
        "ir-verify-bin",
        SelfDir,
        ["alien-ir-verify"],
        "ir verifier",
        "--ir-verify-bin"
    ).

%% Reverse-append a reversed prefix list onto a tail list in O(n) tail-recursive steps.
% -spec xac_rev_append(list(A), list(A)) -> list(A).
xac_rev_append(Rxs, Tail) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Tail;
        false -> xac_rev_append(al_cdr(Rxs), al_cons(al_car(Rxs), Tail))
    end.

%% Unlink a path only if it exists as a regular file.
% !caps: (!fs !try)
% -spec xac_safe_unlink(any()) -> any().
xac_safe_unlink(Path) ->
    case ((not (Path =:= nil orelse Path =:= [])) andalso al_truthy(xac_regular_file_p(Path))) of
        true -> sys_unlink(Path);
        false -> nil
    end.

%% Print complete CLI usage, mode flags, backend options, and execution flags.
% !caps: !io
% -spec xac_print_help() -> integer().
xac_print_help() ->
    print(" .-- --.   Alien -- Agent Language: Immutable, Effect-safe, Native"),
    print("(  \\ /  )  Pure-by-Default Native x86-64 / AArch64 / ELF64 Compiler CLI"),
    print(" \\     /"),
    print("  `- -'"),
    print(""),
    print("Usage: alien [options]"),
    print(""),
    print("Modes:"),
    print(("  --assemble [dir]          Assemble " ++ al_str(al_len(xac_compiler_modules())) ++ " compiler .aln modules -> <dir>/xa_compiler_all.aln")),
    print("  --file <path>             Input .aln source file to compile or extract"),
    print("  --aln-manifest <path>     Manifest file listing .aln sources to compile"),
    print("  --check-only              Run every compile check (types, uniqueness, caps), discard the artifact, never run"),
    print("  --jit-aln <path>          Run in-process W^X JIT directly via native compiler"),
    print("  --no-macro-cache          Bypass the private macro expansion cache"),
    print("  --sandbox                 Run --jit-aln in Tier 1 hardened in-process sandbox"),
    print("  --safe-jit                Run --jit-aln in Tier 2 OS-isolated seccomp-bpf sandbox (--caps none)"),
    print("  --compile-daemon          Invoke native compiler --compile-daemon"),
    print("  --daemon-input <file>     Batch stdin file for --compile-daemon"),
    print("  --daemon-start            Start persistent background compile daemon in --daemon-dir"),
    print("  --daemon-stop             Stop persistent background compile daemon"),
    print("  --daemon-status           Report persistent compile daemon status"),
    print("  --daemon-dir <dir>        Daemon socket/PID directory (default: private per-user 0700 dir)"),
    print("  --eval-fast <code-str>    Evaluate Lisp snippet in warm daemon sandbox (with --run <fn>)"),
    print("  --reader-self-test        Check the source readers against the compiler reader (tests/reader_corpus.aln)"),
    print("  --verify                  Verify pure compilation + Lean 4 extraction + Lean 4 kernel"),
    print("  --verify-native           Verify pure compilation + zero-dep native certifying verifier (alien-verify)"),
    print("  --native                  Use native verifier backend with --verify (alias for --verify-native)"),
    print("  --lean                    Extract pure Alien --file to Lean 4 via alien-lean"),
    print("  --render <py|js|ts|rust|go|erl|cpp|compact>"),
    print("                            Render Alien --file to human-readable or compact Alien syntax via alien-render"),
    print("  --fmt                     Format/flatten Alien --file (let->let*, ->>, cond, and/or) via alien-fmt"),
    print("  --fmt-in-place, -i        Format --file in place (implies --fmt; requires regular file)"),
    print("  --fmt-check               Check if --file needs formatting (implies --fmt; exits non-zero on diff)"),
    print("  --expand-macros           Expand pure defmacro forms in --file via native sandbox (stdout or --out <path>)"),
    print("  --macroexpand             Alias for --expand-macros"),
    print("  --emit-air                Emit verified AIR-H IR for --file (stdout or --out <path>)"),
    print("  --emit-air-l              Emit verified AIR-L IR for --file (stdout or --out <path>)"),
    print("  --setup-git-diff <py|js|ts|rust|go|erl>"),
    print("                            Configure git diff.alien.textconv + .gitattributes for Alien files"),
    print(""),
    print("Target & Output:"),
    print("  --acr                     Opt-in ACR M:N preemptive green-actor runtime (zero stock overhead)"),
    print("  --runtime <stock|acr>     Actor runtime: stock (default) or acr (alias for --acr)"),
    print("  --acr-coop                Cooperative ACR mode without preemption checkpoints (with --acr)"),
    print("  --acr-rt-qos              Opt-in soft-real-time QoS build: stamps lib/acr_qos.aln enabled (with --acr)"),
    print("  --acr-workers <N>         ACR worker thread count 1..256 (sets ALIEN_ACR_WORKERS=<N>)"),
    print("  --no-actor-fastpath       Disable automatic stock delegation for actor-free programs under --acr"),
    print("  --target <triple>         Target OS/arch (default: x86-64-linux; aarch64-apple-darwin on a macOS arm64 host)"),
    print("                            Supported: x86-64-linux (x86_64-linux, x86-64), aarch64-linux (arm64-linux, aarch64),"),
    print("                            aarch64-apple-darwin (arm64-apple-darwin, arm64-macos, arm64-apple-macos),"),
    print("                            aarch64-apple-ios (arm64-ios), aarch64-apple-ios-sim (arm64-ios-sim),"),
    print("                            aarch64-linux-android (arm64-android, android-arm64),"),
    print("                            x86-64-linux-android (x86_64-linux-android, android-x64),"),
    print("                            x86-64-pc-windows-msvc (x86_64-pc-windows-msvc, x86-64-windows, win64),"),
    print("                            wasm32-unknown-unknown (wasm32, wasm32-web), wasm32-wasi (wasm32-wasip1),"),
    print("                            x86-64-none (x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf),"),
    print("                            aarch64-none (arm64-none, aarch64-unknown-none, aarch64-none-elf)"),
    print("  --a64-lse                 Force ARMv8.1-A LSE atomics on any AArch64 target (auto-ON on macOS, iOS-sim, iOS >= 16)"),
    print("  --no-a64-lse              Force ARMv8.0 LL/SC atomics on any AArch64 target (overrides auto-LSE and ALIEN_A64_LSE)"),
    print("  --a64-dotprod             Emit ARMv8.2-A +dotprod sdot on AArch64 (OFF by default on every AArch64 target)"),
    print("  --no-a64-dotprod          Force ARMv8.0 baseline NEON for v.sdot on AArch64 (default on every AArch64 target)"),
    print("  --bin, --out-elf <path>   Output ELF64 path (x86-64-linux/aarch64-linux; a clang-linked Mach-O on a macOS host;"),
    print("                            default: temp file cleaned up after run)"),
    print("  --out-obj <path>          Emit a relocatable object: ELF64 .o (Linux/Android), Mach-O .o (Apple),"),
    print("                            COFF .obj (Windows) or a .wasm module (wasm32); zero external tools"),
    print("  --lib                     Library mode (valid with --out-obj/--link-*; required on iOS targets, implied there)"),
    print("  --lib-prefix <ident>      ASCII C identifier prefix for the 5 library lifecycle exports"),
    print("  --lib-tc=gs|r15           x86-64-linux --lib TC base register: gs (default) or r15 (closed bundle, no %gs/arch_prctl)"),
    print("  --freestanding            native --lib --out-obj (x86-64/aarch64-linux): zero-GC, zero-libc, 0-undef leaf .o"),
    print("  --strict-c-abi            Reject narrow 61-bit i64/fixnum Alien params for C i64/int64_t export-c/callback entries"),
    print("  --win64-leaf-tier2        x86-64-pc-windows-msvc --lib: allow Tier-2 bailout leaf exports (live-qualified baseline)"),
    xac_print_help_wasm(),
    print("  --emit-header <path>      Emit deterministic C99/C++ header for exported C-ABI symbols"),
    print("  --emit-modulemap <path>   Emit a Clang/Swift module.modulemap for the --emit-header header"),
    print("  --android-api <N>         Android API level 21..99 for NDK linking (default: 26)"),
    print("  --minos <ver>             Apple LC_BUILD_VERSION minos (major.minor[.patch], Apple targets only)"),
    print("  --sdk-version <ver>       Apple LC_BUILD_VERSION sdk (major.minor[.patch], Apple targets only)"),
    print("  --link-exe <path>         Emit temp .o and link native executable via host cc"),
    print("  --link-shared <path>      Emit temp .o (--lib) and link shared library (.so/.dylib) via host cc"),
    print("                            Android: <arch>-linux-android<N>-clang (NDK); Windows: lld-link or link.exe"),
    print("                            with kernel32.lib ws2_32.lib bcrypt.lib; wasm32 has no link step (.wasm is final)"),
    print("  --link-staticlib <path>   Emit temp .o (--lib) and archive static library (.a/.lib) via host ar"),
    print("                            Apple: llvm-ar rcsD --format=darwin ($LLVM_AR or PATH; host ar only on macOS)"),
    print("  --soname <name>           ELF DT_SONAME for --link-shared (Android: default output name, -z noexecstack -z text)"),
    print("  --link-lib <name>         Repeatable library name (-l<name>) for --link-exe/--link-shared"),
    print("  --link-dir <dir>          Repeatable library search dir (-L<dir>) for --link-exe/--link-shared"),
    print("  --check-contracts         Enable runtime requires/ensures contract checks"),
    print("  --verify-ir               Verify user AIR and backend invariants for ELF, native object, XAO, and Wasm32 builds"),
    print("  --no-typecheck            Skip offline static type checking for fast scripting/JIT iteration"),
    print("                            (preserves runtime type/memory safety guards and capability checks)"),
    print("  --strict-types            Require explicit type annotations on all top-level defs and reject implicit any"),
    print("  --caps <list>             Restrict static capabilities: none, all, or a comma list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi"),
    print("                            Valid names: io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi (unknown names are an error)"),
    print("  --                        End of options; arguments after -- are rejected (use --args for function arguments)"),
    print("  --fast                    Use warm background compile daemon when eligible (x86-64; falls back to cold)"),
    print("  --json                    Emit machine-readable single-line JSON output and diagnostics"),
    print("  --dry-run                 Preview --setup-git-diff changes without writing config or files"),
    print("  --opt                     Run proof-carrying E-Graph AST optimizer (alien-opt) before compile"),
    print("  --opt-laws <path>         Custom agent rewrite laws file for --opt"),
    print("  --opt-stats               Pass --stats to alien-opt and print OPT summary before compile"),
    print("  --opt-bin <path>          Path to native alien-opt binary"),
    print("  --out, --lean-out, --render-out <path>"),
    print("                            Output path for --lean, --render, --expand-macros, --emit-air* (default: stdout)"),
    print("  --module, --lean-module <Name>"),
    print("                            Lean 4 namespace name for --lean (default: AlienExtracted)"),
    print("  --stats                   Print stats summary in --lean or --render mode"),
    print("  --lean-bin <path>         Path to native alien-lean binary"),
    print("  --verify-bin <path>       Path to native alien-verify binary"),
    print("  --annotate                Include original Alien signature comments in --render output"),
    print("  --render-bin <path>       Path to native alien-render binary"),
    print("  --fmt-bin <path>          Path to native alien-fmt binary"),
    print("  --no-letstar              Disable nested let -> let* in --fmt mode"),
    print("  --no-thread               Disable linear let* -> ->> in --fmt mode"),
    print("  --no-cond                 Disable else-if -> cond in --fmt mode"),
    print("  --no-and                  Disable then-guard/and/or flattening in --fmt mode"),
    print("  --shake                   Dead-code elimination (tree-shaken ELF64; the default)"),
    print("  --no-shake                Disable dead-code elimination"),
    print("  -O1, --O1                 Default fast optimization tier (~45 ms cold compile)"),
    print("  -O2, --O2                 Release optimization tier (leaf loops, peel inline, escape, FBIP, O2 peephole)"),
    print("  -g, --debug-info          Add DWARF debug info, unwind tables and symbols (x86-64/AArch64 Linux, Apple Mach-O, wasm32); docs/DEBUG-INFO.md"),
    print("  --debug-prefix-map O=N    With -g, write source paths under O as under N (repeatable; O may be relative)"),
    print("  --diag-format=FMT         Diagnostic format: rich (source snippets + carets, default) or plain (also ALIEN_DIAG_PLAIN=1)"),
    print("  --warn=KIND               Opt-in static warnings: unused, shadow, unreachable, non-exhaustive, implicit-any, or all (off by default; comma-list or repeatable)"),
    print("  -Werror, --warn-error     Treat any emitted compiler warning as a fatal compile error"),
    print("  --profile                 Compile instrumented ELF64 and pass --profile on run"),
    print("  --profile-json            Compile instrumented ELF64 and pass --profile-json on run"),
    print("  --trace <fn>              Trace function calls (or \"*\") during compiled execution"),
    print("  --max-bytes <N>           Sandbox heap limit in bytes (--eval-fast: 1048576, --sandbox/--safe-jit: 4194304)"),
    print("  --max-steps <N>           Sandbox step limit (default: 1000000)"),
    print("  --timeout-ms <N>          Wall-clock timeout in ms for --safe-jit (default: 5000)"),
    print("  --xao-cache <dir>         Incremental .xao object cache via native alien-link (xa_xao_linker)"),
    print("  --auto-xao                Auto incremental .xao cache in <entry_dir>/.alien_xao_cache"),
    print("  --mod-cache [dir]         All-target content-addressed module frontend cache (or ALIEN_MOD_CACHE)"),
    print("  --lib-dir <dir>           Additional trusted search root for (import ...) modules"),
    print("  --xao-linker <path>       Path to native alien-link (xa_xao_linker) binary"),
    print("  --workers <N>             Parallel compile workers for --xao-cache"),
    print("  --compiler, --native-compiler <path>"),
    print("                            Native stage-2 compiler binary (auto-probes alien-compiler, xa_stage2)"),
    xac_print_help_freestanding(),
    xac_print_help_run(),
    print("  --help, -h                Show this help message"),
    0.

%% Print the opt-in freestanding wasm32 flags of the Target & Output help section (all off by default).
% !caps: !io
% -spec xac_print_help_wasm() -> integer().
xac_print_help_wasm() ->
    print("  --wasm-no-eh              wasm32: emit no exception handling (no tag section, try or throw; errors trap)"),
    print("                            a host exception thrown out of an extern-c import needs alien_wasm_reset()"),
    print("                            from top level before the instance is reused"),
    print("  --wasm-no-simd            wasm32: emit no v128 (runtime copies lowered to i64; loops stay scalar)"),
    print("  --wasm-no-tail-call       wasm32: emit call + return instead of return_call / return_call_indirect"),
    print("                            (self tail loops stay in constant stack; other tail-call chains use the host stack)"),
    print("  --wasm-compact            wasm32: 192 KiB shadow stack, 4 KiB output buffer, 64 KiB FFI arena and nursery"),
    print("  --wasm-strip              wasm32: omit the custom name section"),
    print("  --wasm-min-pages <N>      wasm32: initial memory floor in 64 KiB pages, 1..65536 (default: min(128, max-pages))"),
    print("  --wasm-max-pages <N>      wasm32: linear memory maximum in 64 KiB pages, 1..65536 (default: 4096)"),
    print("  --wasm-stack-size <KiB>   wasm32: shadow root stack size in KiB, 128..16384 (default: 1024; 192 compact)"),
    print("  --wasm-import-memory      wasm32-web: import non-shared env.memory (min/max pages) and omit section 5"),
    print("  --wasm-embedded           wasm32: --wasm-no-eh --wasm-no-simd --wasm-no-tail-call --wasm-compact --wasm-strip"),
    print("                            --wasm-min-pages 1 (no exception-handling, SIMD or tail-call proposal needed)"),
    0.

%% Print the Execution help section (run-time flags forwarded to --run / --call / --jit-aln).
% !caps: !io
% -spec xac_print_help_run() -> integer().
xac_print_help_run() ->
    print(""),
    print("Execution (--run / --call / --jit-aln):"),
    print("  --run, --call <fn>        Exported function to invoke on compiled binary or JIT"),
    print("  --args <sexp>             S-expression argument list for --run/--call"),
    print("  --file-arg <path>         Pass file contents as string arg to --run/--call"),
    print("  --aln-file-arg <path>     Pass parsed Alien forms from file as arg to --run/--call"),
    print("  --raw                     Print raw string return value"),
    print("  --format-program          Format returned Lisp forms as program"),
    print("  --bench <N>               Run benchmark loop N iterations"),
    print("  --gc-stats                Print GC statistics"),
    print("  --gc-size <bytes>         Override the GC nursery size (1..4294967296 bytes; clamped to 64 KiB..1 GiB)"),
    print("  --gc-max-heap <bytes>     Hard old-gen heap cap for native ELFs (1..4294967296 bytes; env ALIEN_MAX_HEAP)"),
    0.

%% Construct the initial (empty) CLI options map.
% -spec xac_default_opts() -> xac_opts().
xac_default_opts() ->
    #{}.

%% Consume a required string flag argument and continue parsing CLI options.
% -spec xac_take_str(string(), xac_strlist(), xac_opts(), string()) -> xac_result(any()).
xac_take_str(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag));
        false -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, al_car(Rest)))
    end.

%% Validates one proper argument list, preserving its spelling and treating whitespace or comments as no arguments.
% -spec xac_validate_args(any()) -> xac_result(any()).
xac_validate_args(Raw) ->
    case (Raw =:= nil orelse Raw =:= []) of
        true -> [true];
        false ->
            Parsed = xac_parse_lisp(Raw),
            Forms = al_cdr(Parsed),
            case al_null(al_car(Parsed)) of
                true -> al_cons(nil, ("invalid --args: " ++ Forms));
                false -> case (Forms =:= nil orelse Forms =:= []) of
                    true -> [true];
                    false -> case ((is_list(Forms) andalso Forms =/= []) andalso
                        al_null(al_cdr(Forms)) andalso
                        (xac_proper_list_len_loop(al_car(Forms), 0) >= 0)) of
                        true -> al_cons(true, Raw);
                        false -> al_cons(nil, "invalid --args: expected exactly one proper list")
                    end
                end
            end
    end.

%% Consume and validate a non-negative decimal integer flag argument and continue parsing.
% -spec xac_take_uint(string(), xac_strlist(), xac_opts(), string()) -> xac_result(any()).
xac_take_uint(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing integer value for " ++ Flag));
        false ->
            Raw = al_car(Rest),
            Val = xac_parse_uint(Raw),
            case (Val =:= nil orelse Val =:= []) of
                true ->
                    case ((Key =:= "max-bytes") orelse (Key =:= "max-steps") orelse (Key =:= "timeout-ms")) of
                        true -> al_cons(nil, (Flag ++ " must be a positive decimal integer (in 61-bit range): " ++ Raw));
                        false -> al_cons(nil, ("invalid non-negative integer for " ++ Flag ++ ": " ++ Raw))
                    end;
                false -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, Raw))
            end
    end.

%% Consume a positive byte count up to 4294967296 into option `key` (shared by `--gc-size` and `--gc-max-heap`).
% -spec xac_take_gc_bytes(string(), xac_strlist(), xac_opts(), string()) -> xac_result(any()).
xac_take_gc_bytes(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing integer value for " ++ Flag));
        false ->
            Raw = al_car(Rest),
            Val = xac_parse_uint(Raw),
            case ((Val =:= nil orelse Val =:= []) orelse (Val < 1) orelse (Val > 4294967296)) of
                true -> al_cons(nil, ("invalid " ++ Flag ++ " (expected a byte count from 1 to 4294967296): " ++ Raw));
                false -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, Raw))
            end
    end.

%% Consume --gc-size: a positive byte count up to 4294967296, forwarded unchanged to every build and run mode, each
%% of which clamps it to the runtime's 64 KiB..1 GiB nursery range. 0 is rejected (it used to mean the default heap for
%% --file / --jit-aln runs but a 64 KiB nursery for --out-obj objects).
% -spec xac_take_gc_size(string(), xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_gc_size(Flag, Rest, Opts) ->
    xac_take_gc_bytes(Flag, Rest, Opts, "gc-size").

%% Record the hidden `--fp-contract=fast|off` float-contraction mode (forwarded to the compiler, inert until W13-D).
% -spec xac_set_fp_contract(string(), xac_strlist(), xac_opts()) -> xac_result(any()).
xac_set_fp_contract(Val, Rest, Opts) ->
    case ((Val =:= "fast") orelse (Val =:= "off")) of
        true -> xac_parse_args_loop(Rest, al_put(Opts, "fp-contract", Val));
        false -> al_cons(nil, ("invalid --fp-contract value: " ++ Val ++ " (expected fast or off)"))
    end.

%% Validate and store `--diag-format=rich|plain` into opts.
% -spec xac_set_diag_format(string(), xac_strlist(), xac_opts()) -> xac_result(any()).
xac_set_diag_format(Val, Rest, Opts) ->
    case ((Val =:= "rich") orelse (Val =:= "plain")) of
        true -> xac_parse_args_loop(Rest, al_put(Opts, "diag-format", Val));
        false -> al_cons(nil, ("invalid --diag-format value: " ++ Val ++ " (expected rich or plain)"))
    end.

%% Consume and validate `--diag-format <rich|plain>`.
% -spec xac_take_diag_format(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_diag_format(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, "missing value for --diag-format");
        false -> xac_set_diag_format(al_car(Rest), al_cdr(Rest), Opts)
    end.

%% Validate and store a --runtime value ("stock" or "acr") into opts.
% -spec xac_set_runtime(string(), xac_strlist(), xac_opts()) -> xac_result(any()).
xac_set_runtime(Val, Rest, Opts) ->
    case (Val =:= "acr") of
        true -> xac_parse_args_loop(Rest, al_put(al_put(Opts, "acr", true), "runtime-set", true));
        false -> case (Val =:= "stock") of
            true -> xac_parse_args_loop(Rest, al_put(al_put(Opts, "acr", nil), "runtime-set", true));
            false -> al_cons(nil, ("invalid --runtime value: " ++ Val ++ " (expected stock or acr)"))
        end
    end.

%% Consume and validate the --runtime <stock|acr> flag.
% -spec xac_take_runtime(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_runtime(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, "missing value for --runtime (expected stock or acr)");
        false -> xac_set_runtime(al_car(Rest), al_cdr(Rest), Opts)
    end.

%% Validate and store an --acr-workers integer in 1..256 into opts.
% -spec xac_set_acr_workers(string(), xac_strlist(), xac_opts()) -> xac_result(any()).
xac_set_acr_workers(Raw, Rest, Opts) ->
    Val = xac_parse_uint(Raw),
    case ((Val =:= nil orelse Val =:= []) orelse (Val < 1) orelse (Val > 256)) of
        true -> al_cons(nil, ("invalid --acr-workers value: " ++ Raw ++ " (expected integer 1..256)"));
        false -> xac_parse_args_loop(Rest, al_put(Opts, "acr-workers", al_str(Val)))
    end.

%% Consume and validate the --acr-workers <1..256> flag.
% -spec xac_take_acr_workers(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_acr_workers(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, "missing integer value for --acr-workers (expected 1..256)");
        false -> xac_set_acr_workers(al_car(Rest), al_cdr(Rest), Opts)
    end.

%% Return the canonical target triple selected in opts (defaulting to x86-64-linux).
% -spec xac_target_name(xac_opts()) -> string().
xac_target_name(Opts) ->
    al_map_get_or(Opts, "target", "x86-64-linux").

%% Check whether the parsed CLI options target aarch64-linux.
% -spec xac_a64_target_p(xac_opts()) -> boolean().
xac_a64_target_p(Opts) ->
    (maps:get("target", Opts, nil) =:= "aarch64-linux").

%% Check whether the parsed CLI options target any AArch64 platform (Linux, Android, Darwin, iOS, or iOS Simulator).
% -spec xac_any_a64_target_p(xac_opts()) -> boolean().
xac_any_a64_target_p(Opts) ->
    xac_starts_with_p(xac_target_name(Opts), "aarch64-").

%% Check whether the parsed CLI options target aarch64-apple-darwin.
% -spec xac_darwin_target_p(xac_opts()) -> boolean().
xac_darwin_target_p(Opts) ->
    (maps:get("target", Opts, nil) =:= "aarch64-apple-darwin").

%% Check whether the parsed CLI options target iOS or iOS Simulator.
% -spec xac_ios_target_p(xac_opts()) -> boolean().
xac_ios_target_p(Opts) ->
    ((maps:get("target", Opts, nil) =:= "aarch64-apple-ios") orelse
        (maps:get("target", Opts, nil) =:= "aarch64-apple-ios-sim")).

%% Check whether the parsed CLI options target any Apple Silicon platform (Darwin, iOS, or iOS Simulator).
% -spec xac_apple_target_p(xac_opts()) -> boolean().
xac_apple_target_p(Opts) ->
    case xac_darwin_target_p(Opts) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xac_ios_target_p(Opts)
    end.

%% Check whether the parsed CLI options explicitly select a non-x86-64-linux target.
% -spec xac_non_x64_target_p(xac_opts()) -> boolean().
xac_non_x64_target_p(Opts) ->
    Tgt = maps:get("target", Opts, nil),
    ((not (Tgt =:= nil orelse Tgt =:= [])) andalso (not (Tgt =:= "x86-64-linux"))).

%% Check whether any object-emission or host-linking output flag is active (including the native macOS temporary
%% link `darwin-tmp-link`).
% -spec xac_obj_mode_p(xac_opts()) -> boolean().
xac_obj_mode_p(Opts) ->
    case (not al_null(maps:get("out-obj", Opts, nil))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case maps:get("darwin-tmp-link", Opts, nil) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((not al_null(maps:get("link-exe", Opts, nil))) orelse
                        (not al_null(maps:get("link-shared", Opts, nil))) orelse
                        (not al_null(maps:get("link-staticlib", Opts, nil))))
            end
    end.

%% Check whether library mode is active (explicit --lib, iOS target, or --link-shared/--link-staticlib).
% -spec xac_effective_lib_p(xac_opts()) -> boolean().
xac_effective_lib_p(Opts) ->
    case (not al_null(maps:get("lib", Opts, nil))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xac_ios_target_p(Opts) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((not al_null(maps:get("link-shared", Opts, nil))) orelse
                        (not al_null(maps:get("link-staticlib", Opts, nil))))
            end
    end.

%% Normalize target aliases to canonical triples before invoking the compiler.
% -spec xac_target_table() -> any().
xac_target_table() ->
    [
        ["x86-64-linux", "x86_64-linux", "x86-64"],
        ["aarch64-linux", "arm64-linux", "aarch64"],
        ["aarch64-apple-darwin", "arm64-apple-darwin", "arm64-macos", "arm64-apple-macos", "aarch64-darwin"],
        ["aarch64-apple-ios", "arm64-ios"],
        ["aarch64-apple-ios-sim", "arm64-ios-sim"],
        ["aarch64-linux-android", "aarch64-android", "arm64-android", "android-arm64"],
        ["x86-64-linux-android", "x86_64-linux-android", "android-x64"],
        ["x86-64-pc-windows-msvc", "x86_64-pc-windows-msvc", "x86-64-windows", "win64"],
        ["wasm32-unknown-unknown", "wasm32", "wasm32-web"],
        ["wasm32-wasi", "wasm32-wasip1"],
        ["x86-64-none", "x86_64-none", "x86_64-unknown-none", "x86-64-unknown-none", "x86_64-none-elf"],
        ["aarch64-none", "arm64-none", "aarch64-unknown-none", "aarch64-none-elf"]
    ].

%% Scan the target table for a row whose canonical name or alias equals tgt, returning the canonical triple or nil.
% -spec xac_normalize_target_loop(any(), string()) -> any().
xac_normalize_target_loop(Rows, Tgt) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> nil;
        false -> case al_truthy(xac_list_contains_p(al_car(Rows), Tgt)) of
            true -> al_car(al_car(Rows));
            false -> xac_normalize_target_loop(al_cdr(Rows), Tgt)
        end
    end.

%% Normalize a --target triple or accepted alias to its canonical triple, or nil if unsupported.
% -spec xac_normalize_target(string()) -> any().
xac_normalize_target(Tgt) ->
    xac_normalize_target_loop(xac_target_table(), Tgt).

%% Human-readable list of the 12 canonical --target triples for diagnostics.
% -spec xac_target_expected_msg() -> string().
xac_target_expected_msg() ->
    "expected x86-64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, aarch64-linux-android, x86-64-linux-android, x86-64-pc-windows-msvc, wasm32-unknown-unknown, wasm32-wasi, x86-64-none, or aarch64-none".

%% Consume and normalize the --target flag against all supported canonical triples and aliases, rejecting duplicates.
% -spec xac_take_target(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_target(Rest, Opts) ->
    case al_truthy(maps:get("target-set", Opts, nil)) of
        true -> al_cons(nil, "duplicate --target flag");
        false -> case (Rest =:= nil orelse Rest =:= []) of
            true -> al_cons(nil, ("missing value for --target (" ++ xac_target_expected_msg() ++ ")"));
            false -> Tgt = al_car(Rest),
            Canon = xac_normalize_target(Tgt),
            case (Canon =:= nil orelse Canon =:= []) of
                true -> al_cons(nil, ("invalid --target value: " ++ Tgt ++ " (" ++ xac_target_expected_msg() ++ ")"));
                false -> xac_parse_args_loop(al_cdr(Rest), al_put(al_put(Opts, "target", Canon), "target-set", true))
            end
        end
    end.

%% Consume and validate --android-api <N> (Android API level 21..99; 64-bit NDK targets start at API 21).
% -spec xac_take_android_api(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_android_api(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, "missing value for --android-api (expected an integer API level 21..99)");
        false ->
            N = xac_parse_uint(al_car(Rest)),
            case ((not (N =:= nil orelse N =:= [])) andalso
                (N >= 21) andalso
                (N =< 99) andalso
                (al_len(al_car(Rest)) =< 2)) of
                true -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, "android-api", al_car(Rest)));
                false -> al_cons(nil, ("invalid --android-api value: " ++ al_car(Rest) ++ " (expected an integer API level 21..99)"))
            end
    end.

%% Return the selected Android API level string (default 26, Android 8.0).
% -spec xac_android_api(xac_opts()) -> string().
xac_android_api(Opts) ->
    al_map_get_or(Opts, "android-api", "26").

%% Check whether the parsed CLI options target Android (aarch64-linux-android or x86-64-linux-android).
% -spec xac_android_target_p(xac_opts()) -> boolean().
xac_android_target_p(Opts) ->
    ((maps:get("target", Opts, nil) =:= "aarch64-linux-android") orelse
        (maps:get("target", Opts, nil) =:= "x86-64-linux-android")).

%% Check whether the parsed CLI options target Windows x64 (x86-64-pc-windows-msvc).
% -spec xac_windows_target_p(xac_opts()) -> boolean().
xac_windows_target_p(Opts) ->
    (maps:get("target", Opts, nil) =:= "x86-64-pc-windows-msvc").

%% Check whether the parsed CLI options target WebAssembly (wasm32-unknown-unknown or wasm32-wasi).
% -spec xac_wasm_target_p(xac_opts()) -> boolean().
xac_wasm_target_p(Opts) ->
    ((maps:get("target", Opts, nil) =:= "wasm32-unknown-unknown") orelse
        (maps:get("target", Opts, nil) =:= "wasm32-wasi")).

%% Check whether the parsed CLI options target a freestanding bare-metal platform (x86-64-none or aarch64-none).
% -spec xac_freestanding_target_p(xac_opts()) -> boolean().
xac_freestanding_target_p(Opts) ->
    ((maps:get("target", Opts, nil) =:= "x86-64-none") orelse
        (maps:get("target", Opts, nil) =:= "aarch64-none")).

%% Check whether any opt-in wasm32 flag (--wasm-no-eh/-no-simd/-no-tail-call/-compact/-strip/-embedded/
%% -import-memory/-min-pages/-max-pages/-stack-size) is set.
% -spec xac_wasm_flags_p(xac_opts()) -> boolean().
xac_wasm_flags_p(Opts) ->
    case maps:get("wasm-no-eh", Opts, nil) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case maps:get("wasm-no-simd", Opts, nil) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case maps:get("wasm-no-tail-call", Opts, nil) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case maps:get("wasm-compact", Opts, nil) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case maps:get("wasm-strip", Opts, nil) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case maps:get("wasm-embedded", Opts, nil) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case maps:get("wasm-import-memory", Opts, nil) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            ((not al_null(maps:get("wasm-min-pages", Opts, nil))) orelse
                                                                (not al_null(maps:get("wasm-max-pages", Opts, nil))) orelse
                                                                (not al_null(maps:get("wasm-stack-size", Opts, nil))))
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Canonical `alien-link --target` triple for the 6 XAO-capable targets (Linux, Apple Silicon, Win64), or nil.
% -spec xac_xao_link_target(xac_opts()) -> any().
xac_xao_link_target(Opts) ->
    Tgt = xac_target_name(Opts),
    case (Tgt =:= "x86-64-linux") of
        true -> "x86_64-linux";
        false -> case (Tgt =:= "aarch64-linux") of
            true -> "aarch64-linux";
            false -> case (Tgt =:= "aarch64-apple-darwin") of
                true -> "aarch64-apple-darwin";
                false -> case (Tgt =:= "aarch64-apple-ios") of
                    true -> "aarch64-apple-ios";
                    false -> case (Tgt =:= "aarch64-apple-ios-sim") of
                        true -> "aarch64-apple-ios-sim";
                        false -> case (Tgt =:= "x86-64-pc-windows-msvc") of
                            true -> "x86_64-pc-windows-msvc";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% True when the selected target is supported by `alien-link` (`--xao-cache` / `--auto-xao`).
% -spec xac_xao_target_p(xac_opts()) -> boolean().
xac_xao_target_p(Opts) ->
    (not al_null(xac_xao_link_target(Opts))).

%% Check whether the selected target can build a static --out-elf executable directly (Linux glibc-free ELF only).
% -spec xac_elf_exe_target_p(xac_opts()) -> boolean().
xac_elf_exe_target_p(Opts) ->
    Tgt = xac_target_name(Opts),
    ((Tgt =:= "x86-64-linux") orelse (Tgt =:= "aarch64-linux")).

%% Return the object-only artifact hint used when a target cannot emit --out-elf executables.
% -spec xac_obj_only_hint(xac_opts()) -> string().
xac_obj_only_hint(Opts) ->
    case al_truthy(xac_wasm_target_p(Opts)) of
        true -> "use --out-obj <path.wasm>";
        false -> case al_truthy(xac_windows_target_p(Opts)) of
            true -> "use --out-obj <path.obj>, --link-exe, --link-shared, or --link-staticlib";
            false -> case al_truthy(xac_android_target_p(Opts)) of
                true -> "use --out-obj <path.o>, --link-shared, --link-exe, or --link-staticlib";
                false -> "use --out-obj <path.o>"
            end
        end
    end.

%% Return true if byte cc is an ASCII letter or underscore ([A-Za-z_]).
% -spec xac_c_ident_head_p(integer()) -> boolean().
xac_c_ident_head_p(Cc) ->
    (((Cc >= 65) andalso (Cc =< 90)) orelse ((Cc >= 97) andalso (Cc =< 122)) orelse (Cc =:= 95)).

%% Return true if byte cc is an ASCII alphanumeric or underscore ([A-Za-z0-9_]).
% -spec xac_c_ident_body_p(integer()) -> boolean().
xac_c_ident_body_p(Cc) ->
    case xac_c_ident_head_p(Cc) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Cc >= 48) andalso (Cc =< 57))
    end.

%% Tail-recursively verify all remaining bytes in a C identifier satisfy [A-Za-z0-9_].
% -spec xac_c_ident_loop(string(), integer(), integer()) -> boolean().
xac_c_ident_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xac_c_ident_body_p(al_at(S, I))) of
            true -> xac_c_ident_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Return true iff s matches the strict ASCII C identifier grammar ^[A-Za-z_][A-Za-z0-9_]*$.
% -spec xac_c_ident_p(string()) -> boolean().
xac_c_ident_p(S) ->
    N = al_len(S),
    case (N > 0) of
        true ->
            case al_truthy(xac_c_ident_head_p(al_at(S, 0))) of
                true ->
                    xac_c_ident_loop(S, 1, N);
                false -> nil
            end;
        false -> nil
    end.

%% Consume and validate --lib-prefix <ident> against ^[A-Za-z_][A-Za-z0-9_]*$.
% -spec xac_take_lib_prefix(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_lib_prefix(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, "missing value for --lib-prefix");
        false ->
            Pfx = al_car(Rest),
            case al_truthy(xac_c_ident_p(Pfx)) of
                true -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, "lib-prefix", Pfx));
                false -> al_cons(nil, ("invalid --lib-prefix value: " ++ Pfx ++ " (must match ^[A-Za-z_][A-Za-z0-9_]*$)"))
            end
    end.

%% Validate and record --lib-tc value (`gs` or `r15`).
% -spec xac_set_lib_tc(string(), xac_strlist(), xac_opts()) -> xac_result(any()).
xac_set_lib_tc(V, Rest, Opts) ->
    case ((V =:= "gs") orelse (V =:= "r15")) of
        true -> xac_parse_args_loop(Rest, al_put(Opts, "lib-tc", V));
        false -> al_cons(nil, ("invalid --lib-tc value: " ++ V ++ " (expected gs or r15)"))
    end.

%% Consume and validate space-separated --lib-tc gs|r15.
% -spec xac_take_lib_tc(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_lib_tc(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, "missing value for --lib-tc (expected gs or r15)");
        false -> xac_set_lib_tc(al_car(Rest), al_cdr(Rest), Opts)
    end.

%% Split a dot-separated Apple version string into raw component strings without empty-segment loss.
% -spec xac_split_dots_loop(string(), integer(), integer(), integer(), xac_strlist()) -> xac_strlist().
xac_split_dots_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true -> lists:reverse(al_cons(al_sub(S, Start, N), Acc));
        false -> case (al_at(S, I) =:= 46) of
            true -> xac_split_dots_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(al_sub(S, Start, I), Acc));
            false -> xac_split_dots_loop(S, al_wrap((I + 1)), N, Start, Acc)
        end
    end.

%% Parse a numeric Apple version component and check that it lies within [0, maxv].
% -spec xac_apple_ver_part_ok_p(string(), integer()) -> boolean().
xac_apple_ver_part_ok_p(Part, Maxv) ->
    V = xac_parse_uint(Part),
    ((not (V =:= nil orelse V =:= [])) andalso (V >= 0) andalso (V =< Maxv)).

%% Validate an Apple version string major.minor[.patch] against Mach-O LC_BUILD_VERSION ranges.
% -spec xac_valid_apple_ver_p(string()) -> boolean().
xac_valid_apple_ver_p(S) ->
    case ((al_len(S) =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(S))) of
        true -> nil;
        false ->
            Parts = xac_split_dots_loop(S, 0, al_len(S), 0, nil),
            Cnt = al_len(Parts),
            case (Cnt =:= 2) of
                true -> case al_truthy(xac_apple_ver_part_ok_p(al_nth(0, Parts), 65535)) of
                    true ->
                        xac_apple_ver_part_ok_p(al_nth(1, Parts), 255);
                    false -> nil
                end;
                false -> case (Cnt =:= 3) of
                    true -> case al_truthy(xac_apple_ver_part_ok_p(al_nth(0, Parts), 65535)) of
                        true ->
                            case al_truthy(xac_apple_ver_part_ok_p(al_nth(1, Parts), 255)) of
                                true ->
                                    xac_apple_ver_part_ok_p(al_nth(2, Parts), 255);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Consume and validate --minos or --sdk-version as major.minor[.patch].
% -spec xac_take_apple_ver(string(), xac_strlist(), xac_opts(), string()) -> xac_result(any()).
xac_take_apple_ver(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag ++ " (expected major.minor[.patch])"));
        false ->
            Ver = al_car(Rest),
            case al_truthy(xac_valid_apple_ver_p(Ver)) of
                true -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, Ver));
                false -> al_cons(nil, ("invalid " ++ Flag ++ " value: " ++ Ver ++ " (expected numeric major.minor[.patch])"))
            end
    end.

%% Consume and validate repeatable --link-lib / --link-dir arguments, rejecting empty, control-char, or flag-injecting prefixes.
% -spec xac_take_link_arg(string(), xac_strlist(), xac_opts(), string()) -> xac_result(any()).
xac_take_link_arg(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag));
        false ->
            Val = al_car(Rest),
            C0 = case (al_len(Val) > 0) of
                true -> al_at(Val, 0);
                false -> -1
            end,
            case ((al_len(Val) =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(Val))) of
                true -> al_cons(nil, ("invalid " ++ Flag ++ " value (empty or contains control characters)"));
                false -> case (C0 =:= 45) of
                    true -> al_cons(nil, ("invalid " ++ Flag ++ " value: " ++ Val ++ " (leading '-' is forbidden)"));
                    false -> case ((Flag =:= "--link-lib") andalso ((C0 =:= 47) orelse (C0 =:= 92) orelse (C0 =:= 64))) of
                        true -> al_cons(nil, ("invalid --link-lib value: " ++ Val ++ " (leading '/', '\\', or '@' is forbidden)"));
                        false -> Prev = al_map_get_or(Opts, Key, nil),
                        xac_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, al_cons(Val, Prev)))
                    end
                end
            end
    end.

%% Validate a --render target language alias (py, js, ts, rust, go, erl, cpp/c++/cxx, compact/alien).
% -spec xac_valid_render_lang_p(string()) -> boolean().
xac_valid_render_lang_p(Raw) ->
    Low = string:lowercase(Raw),
    ((Low =:= "py") orelse
        (Low =:= "python") orelse
        (Low =:= "js") orelse
        (Low =:= "javascript") orelse
        (Low =:= "ts") orelse
        (Low =:= "typescript") orelse
        (Low =:= "rust") orelse
        (Low =:= "rs") orelse
        (Low =:= "go") orelse
        (Low =:= "golang") orelse
        (Low =:= "erl") orelse
        (Low =:= "erlang") orelse
        (Low =:= "cpp") orelse
        (Low =:= "c++") orelse
        (Low =:= "cxx") orelse
        (Low =:= "compact") orelse
        (Low =:= "alien")).

%% Consume and validate the --render language option.
% -spec xac_take_render(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_render(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, "missing value for --render (expected py, js, ts, rust, go, erl, cpp, or compact)");
        false ->
            Lang = al_car(Rest),
            case al_truthy(xac_valid_render_lang_p(Lang)) of
                true -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, "render", Lang));
                false -> al_cons(nil, ("invalid --render value: " ++ Lang ++ " (expected py, js, ts, rust, go, erl, cpp, or compact)"))
            end
    end.

%% Normalize a --setup-git-diff language alias to its canonical short name (py, js, ts, rust, go, erl).
% -spec xac_normalize_git_diff_lang(string()) -> any().
xac_normalize_git_diff_lang(Raw) ->
    Low = string:lowercase(Raw),
    case ((Low =:= "py") orelse (Low =:= "python")) of
        true -> "py";
        false -> case ((Low =:= "js") orelse (Low =:= "javascript")) of
            true -> "js";
            false -> case ((Low =:= "ts") orelse (Low =:= "typescript")) of
                true -> "ts";
                false -> case ((Low =:= "rust") orelse (Low =:= "rs")) of
                    true -> "rust";
                    false -> case ((Low =:= "go") orelse (Low =:= "golang")) of
                        true -> "go";
                        false -> case ((Low =:= "erl") orelse (Low =:= "erlang")) of
                            true -> "erl";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Consume and validate the --setup-git-diff language option.
% -spec xac_take_git_diff(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_git_diff(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, "missing value for --setup-git-diff (expected py, js, ts, rust, go, or erl)");
        false ->
            Raw = al_car(Rest),
            Norm = xac_normalize_git_diff_lang(Raw),
            case (Norm =:= nil orelse Norm =:= []) of
                true -> al_cons(nil, ("invalid --setup-git-diff value: " ++ Raw ++ " (expected py, js, ts, rust, go, or erl)"));
                false -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, "setup-git-diff", Norm))
            end
    end.

%% Check whether a single capability token is one of the 10 supported static capability names.
% -spec xac_caps_flag_name_ok_p(string()) -> boolean().
xac_caps_flag_name_ok_p(S) ->
    ((S =:= "io") orelse
        (S =:= "fs-ro") orelse
        (S =:= "fs-rw") orelse
        (S =:= "fs") orelse
        (S =:= "net") orelse
        (S =:= "exec") orelse
        (S =:= "actors") orelse
        (S =:= "jit") orelse
        (S =:= "try") orelse
        (S =:= "ffi")).

%% Validate each comma-separated capability name in a --caps list.
% -spec xac_caps_parts_valid_loop(string(), integer(), integer(), integer()) -> boolean().
xac_caps_parts_valid_loop(S, N, Start, I) ->
    case (I >= N) of
        true -> xac_caps_flag_name_ok_p(al_sub(S, Start, N));
        false -> case (al_at(S, I) =:= 44) of
            true -> case al_truthy(xac_caps_flag_name_ok_p(al_sub(S, Start, I))) of
                true ->
                    xac_caps_parts_valid_loop(S, N, al_wrap((I + 1)), al_wrap((I + 1)));
                false -> nil
            end;
            false -> xac_caps_parts_valid_loop(S, N, Start, al_wrap((I + 1)))
        end
    end.

%% "none" / "all" / "*" / "" stand alone; otherwise every comma-separated name must be a known capability.
% -spec xac_caps_valid_p(string()) -> boolean().
xac_caps_valid_p(S) ->
    case (S =:= "") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (S =:= "none") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (S =:= "all") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (S =:= "*") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xac_caps_parts_valid_loop(S, al_len(S), 0, 0)
                            end
                    end
            end
    end.

%% Consume, lowercase, and validate the --caps static capability specification.
% -spec xac_take_caps(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_caps(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, "missing value for --caps");
        false ->
            V = string:lowercase(al_car(Rest)),
            case al_truthy(xac_caps_valid_p(V)) of
                true -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, "caps", V));
                false -> al_cons(nil, ("invalid --caps value: " ++ al_car(Rest) ++ " (valid: none, all, or a comma-separated list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi)"))
            end
    end.

%% Consume the --assemble flag and its optional directory argument (defaulting to '.').
% -spec xac_take_assemble(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_assemble(Rest, Opts) ->
    case ((not (Rest =:= nil orelse Rest =:= [])) andalso
        (not al_truthy(xac_starts_with_dash(al_car(Rest))))) of
        true -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, "assemble", al_car(Rest)));
        false -> xac_parse_args_loop(Rest, al_put(Opts, "assemble", "."))
    end.

%% Consume the --mod-cache flag and its optional directory argument ("" means auto-default dir).
% -spec xac_take_mod_cache(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_mod_cache(Rest, Opts) ->
    case ((not (Rest =:= nil orelse Rest =:= [])) andalso
        (not al_truthy(xac_starts_with_dash(al_car(Rest))))) of
        true -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, "mod-cache", al_car(Rest)));
        false -> xac_parse_args_loop(Rest, al_put(Opts, "mod-cache", ""))
    end.

%% Map simple single-key boolean CLI flags to their options map key, or nil when not a simple boolean flag.
% local
% -spec xac_bool_flag_key(string()) -> any().
xac_bool_flag_key(A) ->
    case ((A =:= "--help") orelse (A =:= "-h")) of
        true -> "help";
        false -> case (A =:= "--no-macro-cache") of
            true -> "no-macro-cache";
            false -> case (A =:= "--reader-self-test") of
                true -> "reader-self-test";
                false -> case (A =:= "--sandbox") of
                    true -> "sandbox";
                    false -> case (A =:= "--safe-jit") of
                        true -> "safe-jit";
                        false -> case (A =:= "--compile-daemon") of
                            true -> "compile-daemon";
                            false -> case (A =:= "--daemon-start") of
                                true -> "daemon-start";
                                false -> case (A =:= "--daemon-stop") of
                                    true -> "daemon-stop";
                                    false -> case (A =:= "--daemon-status") of
                                        true -> "daemon-status";
                                        false -> case (A =:= "--fast") of
                                            true -> "fast";
                                            false -> case (A =:= "--verify") of
                                                true -> "verify";
                                                false -> case (A =:= "--verify-native") of
                                                    true -> "verify-native";
                                                    false -> case ((A =:= "--expand-macros") orelse (A =:= "--macroexpand")) of
                                                        true -> "expand-macros";
                                                        false -> case (A =:= "--emit-air") of
                                                            true -> "emit-air";
                                                            false -> case (A =:= "--emit-air-l") of
                                                                true -> "emit-air-l";
                                                                false -> case (A =:= "--native") of
                                                                    true -> "native";
                                                                    false -> case (A =:= "--json") of
                                                                        true -> "json";
                                                                        false -> case (A =:= "--dry-run") of
                                                                            true -> "dry-run";
                                                                            false -> case (A =:= "--check-only") of
                                                                                true -> "check-only";
                                                                                false -> case (A =:= "--check-contracts") of
                                                                                    true -> "check-contracts";
                                                                                    false -> case (A =:= "--verify-ir") of
                                                                                        true -> "verify-ir";
                                                                                        false -> case (A =:= "--no-typecheck") of
                                                                                            true -> "no-typecheck";
                                                                                            false -> case (A =:= "--strict-types") of
                                                                                                true -> "strict-types";
                                                                                                false -> case (A =:= "--strict-c-abi") of
                                                                                                    true -> "strict-c-abi";
                                                                                                    false -> case (A =:= "--win64-leaf-tier2") of
                                                                                                        true -> "win64-leaf-tier2";
                                                                                                        false -> case (A =:= "--acr-coop") of
                                                                                                            true -> "acr-coop";
                                                                                                            false -> case (A =:= "--acr-rt-qos") of
                                                                                                                true -> "acr-rt-qos";
                                                                                                                false -> case (A =:= "--no-actor-fastpath") of
                                                                                                                    true -> "no-actor-fastpath";
                                                                                                                    false -> case (A =:= "--lib") of
                                                                                                                        true -> "lib";
                                                                                                                        false -> case (A =:= "--freestanding") of
                                                                                                                            true -> "freestanding";
                                                                                                                            false -> case (A =:= "--wasm-no-eh") of
                                                                                                                                true -> "wasm-no-eh";
                                                                                                                                false -> case (A =:= "--wasm-no-simd") of
                                                                                                                                    true -> "wasm-no-simd";
                                                                                                                                    false -> case (A =:= "--wasm-no-tail-call") of
                                                                                                                                        true -> "wasm-no-tail-call";
                                                                                                                                        false -> case (A =:= "--wasm-compact") of
                                                                                                                                            true -> "wasm-compact";
                                                                                                                                            false -> case (A =:= "--wasm-strip") of
                                                                                                                                                true -> "wasm-strip";
                                                                                                                                                false -> case (A =:= "--wasm-import-memory") of
                                                                                                                                                    true -> "wasm-import-memory";
                                                                                                                                                    false -> case (A =:= "--wasm-embedded") of
                                                                                                                                                        true -> "wasm-embedded";
                                                                                                                                                        false -> case (A =:= "--auto-xao") of
                                                                                                                                                            true -> "auto-xao";
                                                                                                                                                            false -> case (A =:= "--raw") of
                                                                                                                                                                true -> "raw";
                                                                                                                                                                false -> case (A =:= "--format-program") of
                                                                                                                                                                    true -> "format-program";
                                                                                                                                                                    false -> case (A =:= "--gc-stats") of
                                                                                                                                                                        true -> "gc-stats";
                                                                                                                                                                        false -> case (A =:= "--opt") of
                                                                                                                                                                            true -> "opt";
                                                                                                                                                                            false -> case (A =:= "--opt-stats") of
                                                                                                                                                                                true -> "opt-stats";
                                                                                                                                                                                false -> case (A =:= "--lean") of
                                                                                                                                                                                    true -> "lean";
                                                                                                                                                                                    false -> case (A =:= "--annotate") of
                                                                                                                                                                                        true -> "annotate";
                                                                                                                                                                                        false -> case (A =:= "--fmt") of
                                                                                                                                                                                            true -> "fmt";
                                                                                                                                                                                            false -> case (A =:= "--no-letstar") of
                                                                                                                                                                                                true -> "no-letstar";
                                                                                                                                                                                                false -> case (A =:= "--no-thread") of
                                                                                                                                                                                                    true -> "no-thread";
                                                                                                                                                                                                    false -> case (A =:= "--no-cond") of
                                                                                                                                                                                                        true -> "no-cond";
                                                                                                                                                                                                        false -> case (A =:= "--no-and") of
                                                                                                                                                                                                            true -> "no-and";
                                                                                                                                                                                                            false -> case (A =:= "--stats") of
                                                                                                                                                                                                                true -> "stats";
                                                                                                                                                                                                                false -> case (A =:= "--profile") of
                                                                                                                                                                                                                    true -> "profile";
                                                                                                                                                                                                                    false -> case ((A =:= "-g") orelse (A =:= "--debug-info")) of
                                                                                                                                                                                                                        true -> "debug-info";
                                                                                                                                                                                                                        false -> case ((A =:= "-Werror") orelse (A =:= "--warn-error")) of
                                                                                                                                                                                                                            true -> "warn-error";
                                                                                                                                                                                                                            false -> case (A =:= "--alien-s") of
                                                                                                                                                                                                                                true -> "alien-s";
                                                                                                                                                                                                                                false -> case (A =:= "--allow-priv-isa") of
                                                                                                                                                                                                                                    true -> "allow-priv-isa";
                                                                                                                                                                                                                                    false -> case (A =:= "--allow-fp-simd") of
                                                                                                                                                                                                                                        true -> "allow-fp-simd";
                                                                                                                                                                                                                                        false -> case (A =:= "--standalone-leaves") of
                                                                                                                                                                                                                                            true -> "standalone-leaves";
                                                                                                                                                                                                                                            false -> case (A =:= "--emit-prelude") of
                                                                                                                                                                                                                                                true -> "emit-prelude";
                                                                                                                                                                                                                                                false -> case (A =:= "--import-prelude") of
                                                                                                                                                                                                                                                    true -> "import-prelude";
                                                                                                                                                                                                                                                    false -> case (A =:= "--model-unchecked-as-checked") of
                                                                                                                                                                                                                                                        true -> "model-unchecked-as-checked";
                                                                                                                                                                                                                                                        false -> case (A =:= "--check") of
                                                                                                                                                                                                                                                            true -> "check";
                                                                                                                                                                                                                                                            false -> case (A =:= "--verify-lean") of
                                                                                                                                                                                                                                                                true -> "verify-lean";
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

%% Map simple string-valued CLI flags to their options map key, or nil when not a simple string flag.
% local
% -spec xac_str_flag_key(string()) -> any().
xac_str_flag_key(A) ->
    case (A =:= "--file") of
        true -> "file";
        false -> case (A =:= "--aln-manifest") of
            true -> "manifest";
            false -> case (A =:= "--jit-aln") of
                true -> "jit-aln";
                false -> case (A =:= "--daemon-input") of
                    true -> "daemon-input";
                    false -> case (A =:= "--daemon-dir") of
                        true -> "daemon-dir";
                        false -> case (A =:= "--eval-fast") of
                            true -> "eval-fast";
                            false -> case (A =:= "--verify-bin") of
                                true -> "verify-bin";
                                false -> case (A =:= "--trace") of
                                    true -> "trace";
                                    false -> case ((A =:= "--bin") orelse (A =:= "--out-elf")) of
                                        true -> "bin";
                                        false -> case (A =:= "--out-obj") of
                                            true -> "out-obj";
                                            false -> case (A =:= "--emit-header") of
                                                true -> "emit-header";
                                                false -> case (A =:= "--emit-modulemap") of
                                                    true -> "emit-modulemap";
                                                    false -> case (A =:= "--link-exe") of
                                                        true -> "link-exe";
                                                        false -> case (A =:= "--link-shared") of
                                                            true -> "link-shared";
                                                            false -> case (A =:= "--link-staticlib") of
                                                                true -> "link-staticlib";
                                                                false -> case (A =:= "--soname") of
                                                                    true -> "soname";
                                                                    false -> case ((A =:= "--native-compiler") orelse (A =:= "--compiler")) of
                                                                        true -> "compiler";
                                                                        false -> case (A =:= "--xao-cache") of
                                                                            true -> "xao-cache";
                                                                            false -> case (A =:= "--lib-dir") of
                                                                                true -> "lib-dir";
                                                                                false -> case (A =:= "--xao-linker") of
                                                                                    true -> "xao-linker";
                                                                                    false -> case ((A =:= "--run") orelse (A =:= "--call")) of
                                                                                        true -> "run";
                                                                                        false -> case (A =:= "--args") of
                                                                                            true -> "args";
                                                                                            false -> case (A =:= "--file-arg") of
                                                                                                true -> "file-arg";
                                                                                                false -> case (A =:= "--aln-file-arg") of
                                                                                                    true -> "aln-file-arg";
                                                                                                    false -> case (A =:= "--opt-laws") of
                                                                                                        true -> "opt-laws";
                                                                                                        false -> case (A =:= "--opt-bin") of
                                                                                                            true -> "opt-bin";
                                                                                                            false -> case ((A =:= "--lean-module") orelse (A =:= "--module")) of
                                                                                                                true -> "lean-module";
                                                                                                                false -> case (A =:= "--lean-bin") of
                                                                                                                    true -> "lean-bin";
                                                                                                                    false -> case (A =:= "--render-bin") of
                                                                                                                        true -> "render-bin";
                                                                                                                        false -> case (A =:= "--fmt-bin") of
                                                                                                                            true -> "fmt-bin";
                                                                                                                            false -> case (A =:= "--out-bin") of
                                                                                                                                true -> "out-bin";
                                                                                                                                false -> case (A =:= "--emit-symmap") of
                                                                                                                                    true -> "emit-symmap";
                                                                                                                                    false -> case (A =:= "--emit-mir") of
                                                                                                                                        true -> "emit-mir";
                                                                                                                                        false -> case (A =:= "--base-addr") of
                                                                                                                                            true -> "base-addr";
                                                                                                                                            false -> case (A =:= "--phys-addr") of
                                                                                                                                                true -> "phys-addr";
                                                                                                                                                false -> case (A =:= "--entry") of
                                                                                                                                                    true -> "entry";
                                                                                                                                                    false -> case (A =:= "--section") of
                                                                                                                                                        true -> "section";
                                                                                                                                                        false -> case (A =:= "--sym-prefix") of
                                                                                                                                                            true -> "sym-prefix";
                                                                                                                                                            false -> case (A =:= "--leaf-align") of
                                                                                                                                                                true -> "leaf-align";
                                                                                                                                                                false -> case (A =:= "--trap-mode") of
                                                                                                                                                                    true -> "trap-mode";
                                                                                                                                                                    false -> case (A =:= "--ir-verify-bin") of
                                                                                                                                                                        true -> "ir-verify-bin";
                                                                                                                                                                        false -> case (A =:= "--roots") of
                                                                                                                                                                            true -> "roots";
                                                                                                                                                                            false -> case (A =:= "--prelude-module") of
                                                                                                                                                                                true -> "prelude-module";
                                                                                                                                                                                false -> case (A =:= "--mmio-model") of
                                                                                                                                                                                    true -> "mmio-model";
                                                                                                                                                                                    false -> case (A =:= "--isa-oracle") of
                                                                                                                                                                                        true -> "isa-oracle";
                                                                                                                                                                                        false -> case (A =:= "--lean-exe") of
                                                                                                                                                                                            true -> "lean-exe";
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
                end
            end
        end
    end.

%% Consume and validate --wasm-min-pages / --wasm-max-pages as an integer in 1..65536.
% -spec xac_take_wasm_pages(string(), xac_strlist(), xac_opts(), string()) -> xac_result(any()).
xac_take_wasm_pages(Flag, Rest, Opts, Key) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag ++ " (expected integer 1..65536)"));
        false ->
            Raw = al_car(Rest),
            N = xac_parse_uint(Raw),
            case ((not (N =:= nil orelse N =:= [])) andalso (N >= 1) andalso (N =< 65536)) of
                true -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, Key, al_str(N)));
                false -> al_cons(nil, (Flag ++ " expects a page count from 1 to 65536, got: " ++ Raw))
            end
    end.

%% Consume and validate --wasm-stack-size as a KiB integer in 128..16384.
% -spec xac_take_wasm_stack(string(), xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_wasm_stack(Flag, Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, ("missing value for " ++ Flag ++ " (expected integer KiB 128..16384)"));
        false ->
            Raw = al_car(Rest),
            N = xac_parse_uint(Raw),
            case ((not (N =:= nil orelse N =:= [])) andalso (N >= 128) andalso (N =< 16384)) of
                true -> xac_parse_args_loop(al_cdr(Rest), al_put(Opts, "wasm-stack-size", al_str(N)));
                false -> al_cons(nil, (Flag ++ " expects a KiB stack size from 128 to 16384, got: " ++ Raw))
            end
    end.

%% Map one --warn category token to its bitmask (0 on unknown).
% local
% -spec xac_warn_cat_bit(string()) -> integer().
xac_warn_cat_bit(Val) ->
    case (Val =:= "unused") of
        true -> 1;
        false -> case (Val =:= "shadow") of
            true -> 2;
            false -> case (Val =:= "unreachable") of
                true -> 4;
                false -> case (Val =:= "non-exhaustive") of
                    true -> 8;
                    false -> case (Val =:= "implicit-any") of
                        true -> 16;
                        false -> case (Val =:= "all") of
                            true -> 15;
                            false -> 0
                        end
                    end
                end
            end
        end
    end.

%% Merge a comma-separated --warn list into `cur`, returning `(cons t mask)` or `(cons nil err)`.
% local
% -spec xac_warn_parse_list(string(), integer(), integer(), integer()) -> xac_result(any()).
xac_warn_parse_list(Val, I, N, Cur) ->
    Cm = string_find(Val, ",", I),
    End = case (Cm < 0) of
        true -> N;
        false -> Cm
    end,
    Tok = al_sub(Val, I, End),
    Bit = xac_warn_cat_bit(Tok),
    case (Bit =:= 0) of
        true -> al_cons(nil, ("unknown --warn category (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all): " ++ Tok));
        false -> case (Cm < 0) of
            true -> al_cons(true, (Cur bor Bit));
            false -> xac_warn_parse_list(Val, al_wrap((Cm + 1)), N, (Cur bor Bit))
        end
    end.

%% Validate and merge one or more comma-separated --warn categories into the options warn-mask bitset.
% local
% -spec xac_set_warn(string(), xac_strlist(), xac_opts()) -> xac_result(any()).
xac_set_warn(Val, Rest, Opts) ->
    Cur = al_map_get_or(Opts, "warn-mask", 0),
    R = xac_warn_parse_list(Val, 0, al_len(Val), Cur),
    case al_truthy(al_car(R)) of
        true -> xac_parse_args_loop(Rest, al_put(Opts, "warn-mask", al_cdr(R)));
        false -> R
    end.

%% Consume the argument following --warn and merge it into the options warn-mask bitset.
% local
% -spec xac_take_warn(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_take_warn(Rest, Opts) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> al_cons(nil, "missing value for --warn (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all)");
        false -> xac_set_warn(al_car(Rest), al_cdr(Rest), Opts)
    end.

%% Map unsigned-integer CLI flags to their options map key, or nil when not a simple uint flag.
% local
% -spec xac_uint_flag_key(string()) -> any().
xac_uint_flag_key(A) ->
    case (A =:= "--timeout-ms") of
        true -> "timeout-ms";
        false -> case (A =:= "--max-bytes") of
            true -> "max-bytes";
            false -> case (A =:= "--max-steps") of
                true -> "max-steps";
                false -> case (A =:= "--workers") of
                    true -> "workers";
                    false -> case (A =:= "--bench") of
                        true -> "bench";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Parse all CLI argv tokens into a HAMT options map, rejecting unknown flags and post-'--' args.
% -spec xac_parse_args_loop(xac_strlist(), xac_opts()) -> xac_result(any()).
xac_parse_args_loop(Args, Opts) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Opts);
        false ->
            A = al_car(Args),
            Rest = al_cdr(Args),
            Bk = xac_bool_flag_key(A),
            Sk = case (Bk =:= nil orelse Bk =:= []) of
                true -> xac_str_flag_key(A);
                false -> nil
            end,
            Uk = case ((Bk =:= nil orelse Bk =:= []) andalso (Sk =:= nil orelse Sk =:= [])) of
                true -> xac_uint_flag_key(A);
                false -> nil
            end,
            case (not (Bk =:= nil orelse Bk =:= [])) of
                true -> xac_parse_args_loop(Rest, al_put(Opts, Bk, true));
                false -> case (not (Sk =:= nil orelse Sk =:= [])) of
                    true -> xac_take_str(A, Rest, Opts, Sk);
                    false -> case (not (Uk =:= nil orelse Uk =:= [])) of
                        true -> xac_take_uint(A, Rest, Opts, Uk);
                        false -> case (A =:= "--assemble") of
                            true -> xac_take_assemble(Rest, Opts);
                            false -> case (A =:= "--mod-cache") of
                                true -> xac_take_mod_cache(Rest, Opts);
                                false -> case (A =:= "--setup-git-diff") of
                                    true -> xac_take_git_diff(Rest, Opts);
                                    false -> case (A =:= "--caps") of
                                        true -> xac_take_caps(Rest, Opts);
                                        false -> case (A =:= "--acr") of
                                            true -> xac_parse_args_loop(Rest, al_put(al_put(Opts, "acr", true), "runtime-set", true));
                                            false -> case (A =:= "--runtime") of
                                                true -> xac_take_runtime(Rest, Opts);
                                                false -> case al_truthy(xac_starts_with_p(A, "--runtime=")) of
                                                    true -> xac_set_runtime(al_sub(A, 10, al_len(A)), Rest, Opts);
                                                    false -> case al_truthy(xac_starts_with_p(A, "--fp-contract=")) of
                                                        true -> xac_set_fp_contract(al_sub(A, 14, al_len(A)), Rest, Opts);
                                                        false -> case (A =:= "--diag-format") of
                                                            true -> xac_take_diag_format(Rest, Opts);
                                                            false -> case al_truthy(xac_starts_with_p(A, "--diag-format=")) of
                                                                true -> xac_set_diag_format(al_sub(A, 14, al_len(A)), Rest, Opts);
                                                                false -> case (A =:= "--warn") of
                                                                    true -> xac_take_warn(Rest, Opts);
                                                                    false -> case al_truthy(xac_starts_with_p(A, "--warn=")) of
                                                                        true -> xac_set_warn(al_sub(A, 7, al_len(A)), Rest, Opts);
                                                                        false -> case (A =:= "--acr-workers") of
                                                                            true -> xac_take_acr_workers(Rest, Opts);
                                                                            false -> case al_truthy(xac_starts_with_p(A, "--acr-workers=")) of
                                                                                true -> xac_set_acr_workers(al_sub(A, 14, al_len(A)), Rest, Opts);
                                                                                false -> case (A =:= "--target") of
                                                                                    true -> xac_take_target(Rest, Opts);
                                                                                    false -> case (A =:= "--wasm-min-pages") of
                                                                                        true -> xac_take_wasm_pages(A, Rest, Opts, "wasm-min-pages");
                                                                                        false -> case (A =:= "--wasm-max-pages") of
                                                                                            true -> xac_take_wasm_pages(A, Rest, Opts, "wasm-max-pages");
                                                                                            false -> case (A =:= "--wasm-stack-size") of
                                                                                                true -> xac_take_wasm_stack(A, Rest, Opts);
                                                                                                false -> case (A =:= "--a64-lse") of
                                                                                                    true -> xac_parse_args_loop(Rest, al_put(Opts, "a64-lse", "on"));
                                                                                                    false -> case (A =:= "--no-a64-lse") of
                                                                                                        true -> xac_parse_args_loop(Rest, al_put(Opts, "a64-lse", "off"));
                                                                                                        false -> case (A =:= "--a64-dotprod") of
                                                                                                            true -> xac_parse_args_loop(Rest, al_put(Opts, "a64-dotprod", "on"));
                                                                                                            false -> case (A =:= "--no-a64-dotprod") of
                                                                                                                true -> xac_parse_args_loop(Rest, al_put(Opts, "a64-dotprod", "off"));
                                                                                                                false -> case (A =:= "--lib-prefix") of
                                                                                                                    true -> xac_take_lib_prefix(Rest, Opts);
                                                                                                                    false -> case (A =:= "--lib-tc") of
                                                                                                                        true -> xac_take_lib_tc(Rest, Opts);
                                                                                                                        false -> case al_truthy(xac_starts_with_p(A, "--lib-tc=")) of
                                                                                                                            true -> xac_set_lib_tc(al_sub(A, 9, al_len(A)), Rest, Opts);
                                                                                                                            false -> case (A =:= "--android-api") of
                                                                                                                                true -> xac_take_android_api(Rest, Opts);
                                                                                                                                false -> case (A =:= "--minos") of
                                                                                                                                    true -> xac_take_apple_ver(A, Rest, Opts, "minos");
                                                                                                                                    false -> case (A =:= "--sdk-version") of
                                                                                                                                        true -> xac_take_apple_ver(A, Rest, Opts, "sdk-version");
                                                                                                                                        false -> case (A =:= "--link-lib") of
                                                                                                                                            true -> xac_take_link_arg(A, Rest, Opts, "link-libs-rev");
                                                                                                                                            false -> case (A =:= "--link-dir") of
                                                                                                                                                true -> xac_take_link_arg(A, Rest, Opts, "link-dirs-rev");
                                                                                                                                                false -> case (A =:= "--debug-prefix-map") of
                                                                                                                                                    true -> xac_take_link_arg(A, Rest, Opts, "debug-prefix-map-rev");
                                                                                                                                                    false -> case (A =:= "--quoted-def") of
                                                                                                                                                        true -> xac_take_rep_str(A, Rest, Opts, "quoted-defs-rev");
                                                                                                                                                        false -> case (A =:= "--source") of
                                                                                                                                                            true -> xac_take_rep_str(A, Rest, Opts, "sources-rev");
                                                                                                                                                            false -> case (A =:= "--gc-size") of
                                                                                                                                                                true -> xac_take_gc_size(A, Rest, Opts);
                                                                                                                                                                false -> case (A =:= "--gc-max-heap") of
                                                                                                                                                                    true -> xac_take_gc_bytes(A, Rest, Opts, "gc-max-heap");
                                                                                                                                                                    false -> case ((A =:= "--lean-out") orelse (A =:= "--out") orelse (A =:= "--render-out")) of
                                                                                                                                                                        true -> Prev = maps:get("lean-out-flag", Opts, nil),
                                                                                                                                                                        Flg = case ((not (Prev =:= nil orelse Prev =:= [])) andalso (not (Prev =:= "--out"))) of
                                                                                                                                                                            true -> Prev;
                                                                                                                                                                            false -> A
                                                                                                                                                                        end,
                                                                                                                                                                        xac_take_str(A, Rest, al_put(Opts, "lean-out-flag", Flg), "lean-out");
                                                                                                                                                                        false -> case (A =:= "--render") of
                                                                                                                                                                            true -> xac_take_render(Rest, Opts);
                                                                                                                                                                            false -> case ((A =:= "--fmt-in-place") orelse (A =:= "-i")) of
                                                                                                                                                                                true -> xac_parse_args_loop(Rest, al_put(al_put(Opts, "fmt", true), "fmt-in-place", true));
                                                                                                                                                                                false -> case (A =:= "--fmt-check") of
                                                                                                                                                                                    true -> xac_parse_args_loop(Rest, al_put(al_put(Opts, "fmt", true), "fmt-check", true));
                                                                                                                                                                                    false -> case (A =:= "--shake") of
                                                                                                                                                                                        true -> xac_parse_args_loop(Rest, al_put(al_put(Opts, "shake", true), "no-shake", nil));
                                                                                                                                                                                        false -> case (A =:= "--no-shake") of
                                                                                                                                                                                            true -> xac_parse_args_loop(Rest, al_put(al_put(Opts, "shake", nil), "no-shake", true));
                                                                                                                                                                                            false -> case ((A =:= "-O0") orelse (A =:= "--O0")) of
                                                                                                                                                                                                true -> xac_parse_args_loop(
                                                                                                                                                                                                    Rest,
                                                                                                                                                                                                    al_put(al_put(al_put(al_put(Opts, "o0", true), "o2", nil), "opt-size", nil), "o1-set", nil)
                                                                                                                                                                                                );
                                                                                                                                                                                                false -> case ((A =:= "-O1") orelse (A =:= "--O1")) of
                                                                                                                                                                                                    true -> xac_parse_args_loop(
                                                                                                                                                                                                        Rest,
                                                                                                                                                                                                        al_put(al_put(al_put(al_put(Opts, "o0", nil), "o2", nil), "opt-size", nil), "o1-set", true)
                                                                                                                                                                                                    );
                                                                                                                                                                                                    false -> case ((A =:= "-O2") orelse (A =:= "--O2")) of
                                                                                                                                                                                                        true -> xac_parse_args_loop(Rest, al_put(al_put(al_put(Opts, "o0", nil), "o2", true), "opt-size", nil));
                                                                                                                                                                                                        false -> case ((A =:= "-Os") orelse (A =:= "--Os")) of
                                                                                                                                                                                                            true -> xac_parse_args_loop(Rest, al_put(al_put(al_put(Opts, "o0", nil), "o2", true), "opt-size", true));
                                                                                                                                                                                                            false -> case (A =:= "--profile-json") of
                                                                                                                                                                                                                true -> xac_parse_args_loop(Rest, al_put(al_put(Opts, "profile", true), "profile-json", true));
                                                                                                                                                                                                                false -> case (A =:= "--") of
                                                                                                                                                                                                                    true -> case (Rest =:= nil orelse Rest =:= []) of
                                                                                                                                                                                                                        true -> al_cons(true, Opts);
                                                                                                                                                                                                                        false -> al_cons(nil, ("arguments after -- are not supported (they would be silently ignored): " ++ al_car(Rest) ++ " (use --args for function arguments)"))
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
                end
            end
    end.

%% Return true when a numeric option string parses to a strictly positive integer.
% -spec xac_pos_uint_str(any()) -> boolean().
xac_pos_uint_str(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> nil;
        false ->
            V = xac_parse_uint(S),
            ((not (V =:= nil orelse V =:= [])) andalso (V > 0))
    end.

%% Prepend a flag/value pair onto a reversed argv accumulator when val is non-nil.
% -spec xac_push_opt_kv(xac_strlist(), string(), any()) -> xac_strlist().
xac_push_opt_kv(Rev, Flag, Val) ->
    case (Val =:= nil orelse Val =:= []) of
        true -> Rev;
        false -> [Val | al_cons(Flag, Rev)]
    end.

%% Prepend a boolean flag onto a reversed argv accumulator when enabled.
% -spec xac_push_opt_flag(xac_strlist(), string(), any()) -> xac_strlist().
xac_push_opt_flag(Rev, Flag, On) ->
    case (On =:= nil orelse On =:= []) of
        true -> Rev;
        false -> al_cons(Flag, Rev)
    end.

%% Append execution-time flags (--args, --file-arg, --bench, GC, profiling) to a compiled binary command.
% -spec xac_append_run_flags(xac_strlist(), xac_opts()) -> xac_strlist().
xac_append_run_flags(BaseCmd, Opts) ->
    R0 = lists:reverse(BaseCmd),
    R1 = xac_push_opt_kv(R0, "--args", maps:get("args", Opts, nil)),
    R2 = xac_push_opt_kv(R1, "--file-arg", maps:get("file-arg", Opts, nil)),
    R3 = xac_push_opt_kv(R2, "--aln-file-arg", maps:get("aln-file-arg", Opts, nil)),
    R4 = xac_push_opt_flag(R3, "--raw", maps:get("raw", Opts, nil)),
    R5 = xac_push_opt_flag(R4, "--format-program", maps:get("format-program", Opts, nil)),
    BenchS = maps:get("bench", Opts, nil),
    R6 = case al_truthy(xac_pos_uint_str(BenchS)) of
        true -> xac_push_opt_kv(R5, "--bench", BenchS);
        false -> R5
    end,
    R7 = xac_push_opt_flag(R6, "--gc-stats", maps:get("gc-stats", Opts, nil)),
    GcszS = maps:get("gc-size", Opts, nil),
    R8 = case al_truthy(xac_pos_uint_str(GcszS)) of
        true -> xac_push_opt_kv(R7, "--gc-size", GcszS);
        false -> R7
    end,
    R9 = case al_truthy(maps:get("profile-json", Opts, nil)) of
        true -> xac_push_opt_flag(R8, "--profile-json", true);
        false -> case al_truthy(maps:get("profile", Opts, nil)) of
            true -> xac_push_opt_flag(R8, "--profile", true);
            false -> R8
        end
    end,
    lists:reverse(R9).

%% True when identifier name should be ignored by unused/shadow warnings (_-prefixed or keywords).
% local
% -spec xac_warn_ignored_p(string()) -> boolean().
xac_warn_ignored_p(S) ->
    ((al_len(S) =:= 0) orelse
        (al_at(S, 0) =:= 95) orelse
        (S =:= "&rest") orelse
        (S =:= "->") orelse
        (S =:= "t") orelse
        (S =:= "nil")).

%% Lowercased symbol string for non-nil symbols, or "" for all other values.
% local
% -spec xac_warn_sym_str(any()) -> string().
xac_warn_sym_str(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> string:lowercase(al_str(X));
        false -> ""
    end.

%% Lowercased head symbol name of a pair form, or "".
% local
% -spec xac_warn_head(any()) -> string().
xac_warn_head(F) ->
    case (is_list(F) andalso F =/= []) of
        true -> xac_warn_sym_str(al_car(F));
        false -> ""
    end.

%% Extract lowercased definition name from `foo` or `(foo a !e)`.
% local
% -spec xac_warn_def_name(any()) -> string().
xac_warn_def_name(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        true -> string:lowercase(al_str(Hdr));
        false -> case (is_list(Hdr) andalso Hdr =/= []) of
            true -> xac_warn_sym_str(al_car(Hdr));
            false -> ""
        end
    end.

%% Extract binder symbol name from `x` or `(x T)`.
% local
% -spec xac_warn_binder_name(any()) -> string().
xac_warn_binder_name(B) ->
    case (is_atom(B) andalso (not (B =:= nil orelse B =:= []))) of
        true -> string:lowercase(al_str(B));
        false -> case (is_list(B) andalso B =/= []) of
            true -> xac_warn_sym_str(al_car(B));
            false -> ""
        end
    end.

%% Add parameter names from a parameter list into `env`.
% local
% -spec xac_warn_bind_params(any(), xac_strset()) -> xac_strset().
xac_warn_bind_params(Ps, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            Nm = xac_warn_binder_name(al_car(Ps)),
            xac_warn_bind_params(
                al_cdr(Ps),
                case ((Nm =:= "") orelse (Nm =:= "&rest")) of
                    true -> Env;
                    false -> al_put(Env, Nm, true)
                end
            )
    end.

%% True when every element of `xs` is a `!`-prefixed capability/effect symbol (e.g. `(!io !fs)`).
% local
% -spec xac_warn_eff_list_loop(any()) -> boolean().
xac_warn_eff_list_loop(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> S = xac_warn_sym_str(al_car(Xs)),
            case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
                true -> xac_warn_eff_list_loop(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% True when `xs` is a non-empty proper list of `!`-prefixed effect symbols, never a function call like `(!fn x)`.
% local
% -spec xac_warn_eff_list_p(any()) -> boolean().
xac_warn_eff_list_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> xac_warn_eff_list_loop(Xs)
    end.

%% Skip an optional `-> RetType` before a lambda body: lambdas take no body effect tag, so a leading `!x` or `(!f !x)` is an expression.
% local
% -spec xac_warn_skip_ret(any()) -> any().
xac_warn_skip_ret(Body) ->
    case ((is_list(Body) andalso Body =/= []) andalso
        (xac_warn_sym_str(al_car(Body)) =:= "->") andalso
        al_pairp(al_cdr(Body))) of
        true -> al_cdr(al_cdr(Body));
        false -> Body
    end.

%% Skip optional `-> RetType` and optional effect tag (`!io` or `(!io !fs)`) before a function body.
% local
% -spec xac_warn_skip_ret_eff(any()) -> any().
xac_warn_skip_ret_eff(Body) ->
    B1 = case ((is_list(Body) andalso Body =/= []) andalso
        (xac_warn_sym_str(al_car(Body)) =:= "->") andalso
        al_pairp(al_cdr(Body))) of
        true -> al_cdr(al_cdr(Body));
        false -> Body
    end,
    H = case (is_list(B1) andalso B1 =/= []) of
        true -> al_car(B1);
        false -> nil
    end,
    Hs = xac_warn_sym_str(H),
    IsEff = case ((al_len(Hs) > 1) andalso (al_at(Hs, 0) =:= 33)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xac_warn_eff_list_p(H)
    end,
    case (al_truthy(IsEff) andalso al_pairp(al_cdr(B1))) of
        true -> al_cdr(B1);
        false -> B1
    end.

%% Push all elements of a list onto worklist `stk`.
% local
% -spec xac_warn_push_list(any(), list(any())) -> list(any()).
xac_warn_push_list(Xs, Stk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false -> xac_warn_push_list(al_cdr(Xs), al_cons(al_car(Xs), Stk))
    end.

%% Push all elements of vector `v` from `i` to `n` onto worklist `stk`.
% local
% -spec xac_warn_push_vec(list(), integer(), integer(), list(any())) -> list(any()).
xac_warn_push_vec(V, I, N, Stk) ->
    case (I >= N) of
        true -> Stk;
        false -> xac_warn_push_vec(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Stk))
    end.

%% Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus `alias/` prefixes.
%% Index of the last `/` byte in `s`, or -1 when absent.
% local
% -spec xac_warn_last_slash(string(), integer(), integer(), integer()) -> integer().
xac_warn_last_slash(S, I, N, Last) ->
    case (I >= N) of
        true -> Last;
        false ->
            xac_warn_last_slash(
                S,
                al_wrap((I + 1)),
                N,
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus module qualifiers.
% local
% -spec xac_warn_collect_syms_stk(list(any()), xac_strset()) -> xac_strset().
xac_warn_collect_syms_stk(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                true -> S = string:lowercase(al_str(X)),
                Sl = xac_warn_last_slash(S, 0, al_len(S), -1),
                A1 = al_put(Acc, S, true),
                A2 = case (Sl > 0) of
                    true -> al_put(A1, ("@pfx:" ++ al_sub(S, 0, al_wrap((Sl + 1)))), true);
                    false -> A1
                end,
                xac_warn_collect_syms_stk(Rest, A2);
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xac_warn_collect_syms_stk([al_car(X) | al_cons(al_cdr(X), Rest)], Acc);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xac_warn_collect_syms_stk(xac_warn_push_vec(X, 0, al_len(X), Rest), Acc);
                        false -> xac_warn_collect_syms_stk(Rest, Acc)
                    end
                end
            end
    end.

%% Increment counts in `cnts` for every key in `ks`.
% local
% -spec xac_warn_bump_counts(xac_strlist(), xac_strintmap()) -> xac_strintmap().
xac_warn_bump_counts(Ks, Cnts) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Cnts;
        false ->
            K = al_car(Ks),
            xac_warn_bump_counts(al_cdr(Ks), al_put(Cnts, K, al_wrap((al_map_get_or(Cnts, K, 0) + 1))))
    end.

%% Flatten top-level forms (unpacking `(module M ...)` bodies) while collecting `(export ...)` symbols.
% local
% -spec xac_warn_flatten_top(any(), list(any()), xac_strset()) -> {list(any()), xac_strset()}.
xac_warn_flatten_top(Forms, Acc, Exps) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(lists:reverse(Acc), Exps);
        false ->
            F = al_car(Forms),
            H = xac_warn_head(F),
            case ((H =:= "module") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                true -> xac_warn_flatten_top((al_cdr(al_cdr(F)) ++ al_cdr(Forms)), Acc, Exps);
                false -> case (H =:= "export") of
                    true -> xac_warn_flatten_top(al_cdr(Forms), al_cons(F, Acc), xac_warn_collect_syms_stk(al_cdr(F), Exps));
                    false -> xac_warn_flatten_top(al_cdr(Forms), al_cons(F, Acc), Exps)
                end
            end
    end.

%% Build per-form symbol presence counts across all non-import top-level forms so imports never self-count.
% local
% -spec xac_warn_count_forms(list(any()), xac_strintmap()) -> xac_strintmap().
xac_warn_count_forms(Forms, Cnts) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Cnts;
        false -> case (xac_warn_head(al_car(Forms)) =:= "import") of
            true -> xac_warn_count_forms(al_cdr(Forms), Cnts);
            false -> Fset = xac_warn_collect_syms_stk([al_car(Forms)], #{}),
            xac_warn_count_forms(al_cdr(Forms), xac_warn_bump_counts(maps:keys(Fset), Cnts))
        end
    end.

%% True when any symbol in `:only` list `xs` appears in at least one non-import top-level form.
% local
% -spec xac_warn_any_only_used_p(any(), xac_strintmap()) -> boolean().
xac_warn_any_only_used_p(Xs, Cnts) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false ->
            Nm = xac_warn_sym_str(al_car(Xs)),
            case ((al_len(Nm) > 0) andalso (al_map_get_or(Cnts, Nm, 0) > 0)) of
                true -> true;
                false -> xac_warn_any_only_used_p(al_cdr(Xs), Cnts)
            end
    end.

%% Inspect one `(import ...)` form and return a warning tuple `(vec "unused" sym msg "" 'import)` or nil.
% local
% -spec xac_warn_check_import(any(), xac_strintmap(), xac_strset()) -> any().
xac_warn_check_import(F, Cnts, Exps) ->
    case (not (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F))))) of
        true -> nil;
        false ->
            ModNm = xac_warn_sym_str(al_nth(1, F)),
            Kw = xac_warn_sym_str(al_nth(2, F)),
            Arg = case al_pairp(al_cdr(al_cdr(al_cdr(F)))) of
                true -> al_nth(3, F);
                false -> nil
            end,
            case (Kw =:= ":as") of
                true -> Al = xac_warn_sym_str(Arg),
                case ((not al_truthy(xac_warn_ignored_p(Al))) andalso
                    (al_map_get_or(Cnts, ("@pfx:" ++ Al ++ "/"), 0) =:= 0) andalso
                    (not maps:is_key(Al, Exps))) of
                    true -> al_vec(["unused", ModNm, ("unused import '" ++ ModNm ++ "' (alias '" ++ Al ++ "')"), "", import]);
                    false -> nil
                end;
                false -> case ((Kw =:= ":only") andalso (is_list(Arg) andalso Arg =/= [])) of
                    true -> case ((not al_truthy(xac_warn_any_only_used_p(Arg, Cnts))) andalso
                        (al_map_get_or(Cnts, ("@pfx:" ++ ModNm ++ "/"), 0) =:= 0)) of
                        true -> al_vec(["unused", ModNm, ("unused import '" ++ ModNm ++ "'"), "", import]);
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Check top-level private `def-`/`defun-local` definitions and explicit imports for unused items.
% local
% -spec xac_warn_top_unused(list(any()), xac_strintmap(), xac_strset(), list(list())) -> list(list()).
xac_warn_top_unused(Forms, Cnts, Exps, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            H = xac_warn_head(F),
            case (((H =:= "def-") orelse (H =:= "defun-local")) andalso al_pairp(al_cdr(F))) of
                true -> Nm = xac_warn_def_name(al_nth(1, F)),
                case ((not al_truthy(xac_warn_ignored_p(Nm))) andalso
                    (not (Nm =:= "main")) andalso
                    (not (Nm =:= "xa-cli-main")) andalso
                    (not maps:is_key(Nm, Exps)) andalso
                    (al_map_get_or(Cnts, Nm, 0) =< 1)) of
                    true ->
                        xac_warn_top_unused(
                            al_cdr(Forms),
                            Cnts,
                            Exps,
                            al_cons(al_vec(["unused", Nm, ("unused private function '" ++ Nm ++ "'"), "", def]), Acc)
                        );
                    false -> xac_warn_top_unused(al_cdr(Forms), Cnts, Exps, Acc)
                end;
                false -> case (H =:= "import") of
                    true -> W = xac_warn_check_import(F, Cnts, Exps),
                    xac_warn_top_unused(
                        al_cdr(Forms),
                        Cnts,
                        Exps,
                        case al_truthy(W) of
                            true -> al_cons(W, Acc);
                            false -> Acc
                        end
                    );
                    false -> xac_warn_top_unused(al_cdr(Forms), Cnts, Exps, Acc)
                end
            end
    end.

%% Collect bare nullary constructor names from `(data TypeName Ctor1 (Ctor2 ...) ...)` clauses into `acc`.
% local
% -spec xac_warn_add_data_ctors(any(), xac_strset()) -> xac_strset().
xac_warn_add_data_ctors(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Acc;
        false ->
            C = al_car(Cs),
            xac_warn_add_data_ctors(
                al_cdr(Cs),
                case (is_atom(C) andalso (not (C =:= nil orelse C =:= []))) of
                    true -> al_put(Acc, string:lowercase(al_str(C)), true);
                    false -> Acc
                end
            )
    end.

%% Collect all nullary `(data ...)` constructor names declared in `forms` into a lowercase name set.
% local
% -spec xac_warn_collect_ctors(list(any()), xac_strset()) -> xac_strset().
xac_warn_collect_ctors(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            H = xac_warn_head(F),
            case ((H =:= "data") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                true -> xac_warn_collect_ctors(al_cdr(Forms), xac_warn_add_data_ctors(al_cdr(al_cdr(F)), Acc));
                false -> xac_warn_collect_ctors(al_cdr(Forms), Acc)
            end
    end.

%% True when symbol `p` in a `match` pattern binds a local variable (not wildcard, bool, keyword, qualified, or nullary ctor).
% local
% -spec xac_warn_pat_var_p(any(), xac_strset()) -> boolean().
xac_warn_pat_var_p(P, Ctors) ->
    case (not (is_atom(P) andalso (not (P =:= nil orelse P =:= [])))) of
        true -> nil;
        false ->
            Raw = al_str(P),
            case (al_len(Raw) =:= 0) of
                true -> nil;
                false ->
                    C0 = al_at(Raw, 0),
                    Low = string:lowercase(Raw),
                    ((not (C0 =:= 58)) andalso
                        (string_find(Raw, "/", 0) < 0) andalso
                        (not maps:is_key(Low, Ctors)) andalso
                        (not (Low =:= "_")) andalso
                        (not (Low =:= "t")) andalso
                        (not (Low =:= "nil")) andalso
                        (not (Low =:= "else")) andalso
                        (not (Low =:= "&rest")))
            end
    end.

%% Extract binders and sub-patterns from `(record ...)` field specs, ignoring `:opt` default expressions.
% local
% -spec xac_warn_bind_rec_fields(any(), list(any()), xac_strset()) -> {list(any()), xac_strset()}.
xac_warn_bind_rec_fields(Fs, Stk, Env) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> al_cons(Stk, Env);
        false ->
            F = al_car(Fs),
            case (not (is_list(F) andalso F =/= [])) of
                true -> xac_warn_bind_rec_fields(al_cdr(Fs), Stk, Env);
                false ->
                    Ks = xac_warn_sym_str(al_car(F)),
                    R = al_cdr(F),
                    case (R =:= nil orelse R =:= []) of
                        true -> E1 = case ((al_len(Ks) > 1) andalso (al_at(Ks, 0) =:= 58)) of
                            true -> al_put(Env, al_sub(Ks, 1, al_len(Ks)), true);
                            false -> Env
                        end,
                        xac_warn_bind_rec_fields(al_cdr(Fs), Stk, E1);
                        false -> case ((xac_warn_sym_str(al_car(R)) =:= ":opt") andalso al_pairp(al_cdr(R))) of
                            true -> xac_warn_bind_rec_fields(al_cdr(Fs), al_cons(al_nth(1, R), Stk), Env);
                            false -> xac_warn_bind_rec_fields(al_cdr(Fs), al_cons(al_car(R), Stk), Env)
                        end
                    end
            end
    end.

%% Collect `:opt` default expressions and nested sub-patterns from `(record ...)` field specs.
% local
% -spec xac_warn_rec_dflts(any(), list(any()), list(any())) -> {list(any()), list(any())}.
xac_warn_rec_dflts(Fs, Stk, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> al_cons(Stk, Acc);
        false ->
            F = al_car(Fs),
            case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F))) of
                true ->
                    R = al_cdr(F),
                    case ((xac_warn_sym_str(al_car(R)) =:= ":opt") andalso al_pairp(al_cdr(R))) of
                        true ->
                            Acc1 = case al_pairp(al_cdr(al_cdr(R))) of
                                true -> al_cons(al_nth(2, R), Acc);
                                false -> Acc
                            end,
                            xac_warn_rec_dflts(al_cdr(Fs), al_cons(al_nth(1, R), Stk), Acc1);
                        false -> xac_warn_rec_dflts(al_cdr(Fs), al_cons(al_car(R), Stk), Acc)
                    end;
                false -> xac_warn_rec_dflts(al_cdr(Fs), Stk, Acc)
            end
    end.

%% Collect all `:opt` default expressions embedded in `(record ...)` patterns so free-var and shadow walks visit them.
% local
% -spec xac_warn_collect_pat_dflts(list(any()), list(any())) -> list(any()).
xac_warn_collect_pat_dflts(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            P = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not (is_list(P) andalso P =/= [])) of
                true -> xac_warn_collect_pat_dflts(Rest, Acc);
                false ->
                    H = xac_warn_sym_str(al_car(P)),
                    case ((H =:= "quote") orelse (H =:= "quasiquote")) of
                        true -> xac_warn_collect_pat_dflts(Rest, Acc);
                        false -> case (H =:= ":") of
                            true -> xac_warn_collect_pat_dflts(
                                case al_pairp(al_cdr(P)) of
                                    true -> al_cons(al_nth(1, P), Rest);
                                    false -> Rest
                                end,
                                Acc
                            );
                            false -> case (H =:= "record") of
                                true -> R = xac_warn_rec_dflts(al_cdr(P), Rest, Acc),
                                xac_warn_collect_pat_dflts(al_car(R), al_cdr(R));
                                false -> xac_warn_collect_pat_dflts(xac_warn_push_list(al_cdr(P), Rest), Acc)
                            end
                        end
                    end
            end
    end.

%% Bind pattern variables from a `match` pattern into `env`.
% local
% -spec xac_warn_bind_pat_stk(list(any()), xac_strset(), xac_strset()) -> xac_strset().
xac_warn_bind_pat_stk(Stk, Ctors, Env) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Env;
        false ->
            P = al_car(Stk),
            Rest = al_cdr(Stk),
            case al_truthy(xac_warn_pat_var_p(P, Ctors)) of
                true -> xac_warn_bind_pat_stk(Rest, Ctors, al_put(Env, string:lowercase(al_str(P)), true));
                false -> case (is_list(P) andalso P =/= []) of
                    true -> H = xac_warn_sym_str(al_car(P)),
                    case ((H =:= "quote") orelse (H =:= "quasiquote")) of
                        true -> xac_warn_bind_pat_stk(Rest, Ctors, Env);
                        false -> case (H =:= ":") of
                            true -> xac_warn_bind_pat_stk(
                                case al_pairp(al_cdr(P)) of
                                    true -> al_cons(al_nth(1, P), Rest);
                                    false -> Rest
                                end,
                                Ctors,
                                Env
                            );
                            false -> case (H =:= "record") of
                                true -> R = xac_warn_bind_rec_fields(al_cdr(P), Rest, Env),
                                xac_warn_bind_pat_stk(al_car(R), Ctors, al_cdr(R));
                                false -> xac_warn_bind_pat_stk(xac_warn_push_list(al_cdr(P), Rest), Ctors, Env)
                            end
                        end
                    end;
                    false -> xac_warn_bind_pat_stk(Rest, Ctors, Env)
                end
            end
    end.

%% True when `target` is bound by any pair in `bnds` (let binding list).
% local
% -spec xac_warn_bnds_bind_p(any(), string()) -> boolean().
xac_warn_bnds_bind_p(Bnds, Target) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> nil;
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso (xac_warn_binder_name(al_car(B)) =:= Target)) of
                true -> true;
                false -> xac_warn_bnds_bind_p(al_cdr(Bnds), Target)
            end
    end.

%% Push binding init expressions of `let` onto `stk` with `qq=0`.
% local
% -spec xac_warn_push_let_inits(any(), list(any())) -> list(any()).
xac_warn_push_let_inits(Bnds, Stk) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Stk;
        false ->
            B = al_car(Bnds),
            xac_warn_push_let_inits(
                al_cdr(Bnds),
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true -> al_cons(al_cons(al_nth(1, B), 0), Stk);
                    false -> Stk
                end
            )
    end.

%% Push `let*` init expressions (and `body` if `target` is never rebound) onto `stk` until `target` is shadowed.
% local
% -spec xac_warn_push_letstar_free(any(), any(), string(), list(any())) -> list(any()).
xac_warn_push_letstar_free(Bnds, Body, Target, Stk) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> xac_warn_push_qlist(Body, 0, Stk);
        false ->
            B = al_car(Bnds),
            S1 = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons(al_cons(al_nth(1, B), 0), Stk);
                false -> Stk
            end,
            case ((is_list(B) andalso B =/= []) andalso (xac_warn_binder_name(al_car(B)) =:= Target)) of
                true -> S1;
                false -> xac_warn_push_letstar_free(al_cdr(Bnds), Body, Target, S1)
            end
    end.

%% Push list elements paired with quasiquote depth `qq` onto `stk`.
% local
% -spec xac_warn_push_qlist(any(), integer(), list(any())) -> list(any()).
xac_warn_push_qlist(Xs, Qq, Stk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false -> xac_warn_push_qlist(al_cdr(Xs), Qq, al_cons(al_cons(al_car(Xs), Qq), Stk))
    end.

%% Push `case` clause body expressions onto `stk`, skipping quoted key datums.
% local
% -spec xac_warn_push_case_free(any(), list(any())) -> list(any()).
xac_warn_push_case_free(Cls, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            xac_warn_push_case_free(
                al_cdr(Cls),
                case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                    true -> xac_warn_push_qlist(al_cdr(Cl), 0, Stk);
                    false -> Stk
                end
            )
    end.

%% Push `match` record-pattern defaults and non-shadowed clause bodies onto `stk`.
% local
% -spec xac_warn_push_match_free(any(), string(), xac_strset(), list(any())) -> list(any()).
xac_warn_push_match_free(Cls, Target, Ctors, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    Dflts = xac_warn_collect_pat_dflts([al_car(Cl)], nil),
                    S1 = xac_warn_push_qlist(Dflts, 0, Stk),
                    S2 = case (not maps:is_key(Target, xac_warn_bind_pat_stk([al_car(Cl)], Ctors, #{}))) of
                        true -> xac_warn_push_qlist(al_cdr(Cl), 0, S1);
                        false -> S1
                    end,
                    xac_warn_push_match_free(al_cdr(Cls), Target, Ctors, S2);
                false -> xac_warn_push_match_free(al_cdr(Cls), Target, Ctors, Stk)
            end
    end.

%% Collect all locally defined `defmacro` names in `forms` into a lowercase name set.
% local
% -spec xac_warn_collect_local_macros(list(any()), xac_strset()) -> xac_strset().
xac_warn_collect_local_macros(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            H = xac_warn_head(F),
            case ((H =:= "defmacro") andalso al_pairp(al_cdr(F))) of
                true ->
                    Nm = xac_warn_def_name(al_nth(1, F)),
                    xac_warn_collect_local_macros(
                        al_cdr(Forms),
                        case (Nm =:= "") of
                            true -> Acc;
                            false -> al_put(Acc, Nm, true)
                        end
                    );
                false -> xac_warn_collect_local_macros(al_cdr(Forms), Acc)
            end
    end.

%% Explicit-stack lexical free-variable check: true when `target` appears free in `stk` (or a local macro call could capture it).
% local
% -spec xac_warn_free_stk(string(), {xac_strset(), xac_strset()}, list(any())) -> boolean().
xac_warn_free_stk(Target, Ctx, Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            It = al_car(Stk),
            Ex = al_car(It),
            Qq = al_cdr(It),
            Rest = al_cdr(Stk),
            case (is_atom(Ex) andalso (not (Ex =:= nil orelse Ex =:= []))) of
                true -> case ((Qq =:= 0) andalso (string:lowercase(al_str(Ex)) =:= Target)) of
                    true -> true;
                    false -> xac_warn_free_stk(Target, Ctx, Rest)
                end;
                false -> case (not (is_list(Ex) andalso Ex =/= [])) of
                    true -> xac_warn_free_stk(Target, Ctx, Rest);
                    false -> H = xac_warn_sym_str(al_car(Ex)),
                    Args = al_cdr(Ex),
                    case ((Qq =:= 0) andalso (H =:= "quote")) of
                        true -> xac_warn_free_stk(Target, Ctx, Rest);
                        false -> case (H =:= "quasiquote") of
                            true -> xac_warn_free_stk(Target, Ctx, xac_warn_push_qlist(Args, al_wrap((Qq + 1)), Rest));
                            false -> case ((H =:= "unquote") orelse (H =:= "unquote-splicing")) of
                                true -> case (Qq > 0) of
                                    true -> xac_warn_free_stk(Target, Ctx, xac_warn_push_qlist(Args, al_wrap((Qq - 1)), Rest));
                                    false -> xac_warn_free_stk(Target, Ctx, Rest)
                                end;
                                false -> case (Qq > 0) of
                                    true -> xac_warn_free_stk(Target, Ctx, [al_cons(al_car(Ex), Qq) | al_cons(al_cons(al_cdr(Ex), Qq), Rest)]);
                                    false -> case maps:is_key(H, al_car(Ctx)) of
                                        true -> true;
                                        false -> case (((H =:= "let") orelse (H =:= "par-let")) andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> Named = ((H =:= "let") andalso
                                                is_atom(al_car(Args)) andalso
                                                (not al_null(al_car(Args))) andalso
                                                al_pairp(al_cdr(Args))),
                                            Lname = case al_truthy(Named) of
                                                true -> xac_warn_sym_str(al_car(Args));
                                                false -> ""
                                            end,
                                            Bnds = case al_truthy(Named) of
                                                true -> al_nth(1, Args);
                                                false -> al_car(Args)
                                            end,
                                            Body = case al_truthy(Named) of
                                                true -> al_cdr(al_cdr(Args));
                                                false -> al_cdr(Args)
                                            end,
                                            S1 = xac_warn_push_let_inits(Bnds, Rest),
                                            S2 = case ((Lname =:= Target) orelse al_truthy(xac_warn_bnds_bind_p(Bnds, Target))) of
                                                true -> S1;
                                                false -> xac_warn_push_qlist(Body, 0, S1)
                                            end,
                                            xac_warn_free_stk(Target, Ctx, S2);
                                            false -> case ((H =:= "let*") andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> xac_warn_free_stk(Target, Ctx, xac_warn_push_letstar_free(al_car(Args), al_cdr(Args), Target, Rest));
                                                false -> case ((H =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                                    true -> case maps:is_key(Target, xac_warn_bind_params(al_car(Args), #{})) of
                                                        true -> xac_warn_free_stk(Target, Ctx, Rest);
                                                        false -> xac_warn_free_stk(Target, Ctx, xac_warn_push_qlist(xac_warn_skip_ret(al_cdr(Args)), 0, Rest))
                                                    end;
                                                    false -> case (((H =:= "bind") orelse (H =:= "mv-let")) andalso
                                                        (is_list(Args) andalso Args =/= []) andalso
                                                        al_pairp(al_cdr(Args))) of
                                                        true -> S1_1 = al_cons(al_cons(al_nth(1, Args), 0), Rest),
                                                        S2_1 = case maps:is_key(Target, xac_warn_bind_params(al_car(Args), #{})) of
                                                            true -> S1_1;
                                                            false -> xac_warn_push_qlist(al_cdr(al_cdr(Args)), 0, S1_1)
                                                        end,
                                                        xac_warn_free_stk(Target, Ctx, S2_1);
                                                        false -> case ((H =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                            true -> xac_warn_free_stk(
                                                                Target,
                                                                Ctx,
                                                                al_cons(al_cons(al_car(Args), 0), xac_warn_push_case_free(al_cdr(Args), Rest))
                                                            );
                                                            false -> case (((H =:= "match") orelse (H =:= "recv-match-timeout")) andalso
                                                                (is_list(Args) andalso Args =/= [])) of
                                                                true -> xac_warn_free_stk(
                                                                    Target,
                                                                    Ctx,
                                                                    al_cons(al_cons(al_car(Args), 0), xac_warn_push_match_free(al_cdr(Args), Target, al_cdr(Ctx), Rest))
                                                                );
                                                                false -> case (H =:= "recv-match") of
                                                                    true -> xac_warn_free_stk(Target, Ctx, xac_warn_push_match_free(Args, Target, al_cdr(Ctx), Rest));
                                                                    false -> xac_warn_free_stk(Target, Ctx, xac_warn_push_qlist(Ex, 0, Rest))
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

%% Push `(vec expr env qq lenv)` frames for a list of expressions onto `stk`.
% local
% -spec xac_warn_push_frames(any(), xac_strset(), integer(), xac_strset(), list(list())) -> list(list()).
xac_warn_push_frames(Xs, Env, Qq, Lenv, Stk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false -> xac_warn_push_frames(al_cdr(Xs), Env, Qq, Lenv, al_cons(al_vec([al_car(Xs), Env, Qq, Lenv]), Stk))
    end.

%% Check all bindings of one `let`/`par-let` form for unused/shadow warnings and return `(vec body-env new-stk new-warns)`.
% local
% -spec xac_warn_check_let(any(), any(), xac_strset(), xac_strset(), xac_strset(), xac_strset(), integer(), {xac_strset(), xac_strset()}, string(), string(), list(list()), list(list())) -> list().
xac_warn_check_let(Bnds, Body, Env, Benv, Lenv, Blenv, Mask, Ctx, Fn, Lbl, Stk, Warns) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_vec([Benv, xac_warn_push_frames(Body, Benv, 0, Blenv, Stk), Warns]);
        false ->
            B = al_car(Bnds),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xac_warn_check_let(al_cdr(Bnds), Body, Env, Benv, Lenv, Blenv, Mask, Ctx, Fn, Lbl, Stk, Warns);
                false ->
                    Nm = xac_warn_binder_name(al_car(B)),
                    Ign = xac_warn_ignored_p(Nm),
                    Stag = case maps:is_key(Nm, Lenv) of
                        true -> 'shadow-local';
                        false -> 'shadow-param'
                    end,
                    W1 = case ((not al_truthy(Ign)) andalso (not ((Mask band 2) =:= 0)) andalso maps:is_key(Nm, Env)) of
                        true -> al_cons(al_vec(["shadow", Nm, ("variable '" ++ Nm ++ "' shadows outer binding"), Fn, Stag]), Warns);
                        false -> Warns
                    end,
                    W2 = case ((not al_truthy(Ign)) andalso
                        (not ((Mask band 1) =:= 0)) andalso
                        (not al_truthy(xac_warn_free_stk(Nm, Ctx, xac_warn_push_qlist(Body, 0, nil))))) of
                        true -> al_cons(al_vec(["unused", Nm, ("unused variable '" ++ Nm ++ "' in " ++ Lbl), Fn, unused]), W1);
                        false -> W1
                    end,
                    Benv2 = case (Nm =:= "") of
                        true -> Benv;
                        false -> al_put(Benv, Nm, true)
                    end,
                    Blenv2 = case (Nm =:= "") of
                        true -> Blenv;
                        false -> al_put(Blenv, Nm, true)
                    end,
                    xac_warn_check_let(
                        al_cdr(Bnds),
                        Body,
                        Env,
                        Benv2,
                        Lenv,
                        Blenv2,
                        Mask,
                        Ctx,
                        Fn,
                        Lbl,
                        al_cons(al_vec([al_nth(1, B), Env, 0, Lenv]), Stk),
                        W2
                    )
            end
    end.

%% Check all bindings of one `let*` form sequentially for unused/shadow warnings and return `(vec new-stk new-warns)`.
% local
% -spec xac_warn_check_letstar(any(), any(), xac_strset(), xac_strset(), integer(), {xac_strset(), xac_strset()}, string(), list(list()), list(list())) -> list().
xac_warn_check_letstar(Bnds, Body, Env, Lenv, Mask, Ctx, Fn, Stk, Warns) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_vec([xac_warn_push_frames(Body, Env, 0, Lenv, Stk), Warns]);
        false ->
            B = al_car(Bnds),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xac_warn_check_letstar(al_cdr(Bnds), Body, Env, Lenv, Mask, Ctx, Fn, Stk, Warns);
                false ->
                    Nm = xac_warn_binder_name(al_car(B)),
                    Ign = xac_warn_ignored_p(Nm),
                    Stag = case maps:is_key(Nm, Lenv) of
                        true -> 'shadow-local';
                        false -> 'shadow-param'
                    end,
                    W1 = case ((not al_truthy(Ign)) andalso (not ((Mask band 2) =:= 0)) andalso maps:is_key(Nm, Env)) of
                        true -> al_cons(al_vec(["shadow", Nm, ("variable '" ++ Nm ++ "' shadows outer binding"), Fn, Stag]), Warns);
                        false -> Warns
                    end,
                    W2 = case ((not al_truthy(Ign)) andalso
                        (not ((Mask band 1) =:= 0)) andalso
                        (not al_truthy(xac_warn_free_stk(Nm, Ctx, xac_warn_push_letstar_free(al_cdr(Bnds), Body, Nm, nil))))) of
                        true -> al_cons(al_vec(["unused", Nm, ("unused variable '" ++ Nm ++ "' in let*"), Fn, unused]), W1);
                        false -> W1
                    end,
                    Env2 = case (Nm =:= "") of
                        true -> Env;
                        false -> al_put(Env, Nm, true)
                    end,
                    Lenv2 = case (Nm =:= "") of
                        true -> Lenv;
                        false -> al_put(Lenv, Nm, true)
                    end,
                    xac_warn_check_letstar(
                        al_cdr(Bnds),
                        Body,
                        Env2,
                        Lenv2,
                        Mask,
                        Ctx,
                        Fn,
                        al_cons(al_vec([al_nth(1, B), Env, 0, Lenv]), Stk),
                        W2
                    )
            end
    end.

%% Push `case` clause body frames onto `stk`, skipping quoted key datums.
% local
% -spec xac_warn_push_case_frames(any(), xac_strset(), xac_strset(), list(list())) -> list(list()).
xac_warn_push_case_frames(Cls, Env, Lenv, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            xac_warn_push_case_frames(
                al_cdr(Cls),
                Env,
                Lenv,
                case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                    true -> xac_warn_push_frames(al_cdr(Cl), Env, 0, Lenv, Stk);
                    false -> Stk
                end
            )
    end.

%% Push `match` record-pattern defaults (in outer `env`/`lenv`) and clause bodies (with pattern vars bound) onto `stk`.
% local
% -spec xac_warn_push_match_frames(any(), xac_strset(), xac_strset(), xac_strset(), list(list())) -> list(list()).
xac_warn_push_match_frames(Cls, Env, Lenv, Ctors, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    Dflts = xac_warn_collect_pat_dflts([al_car(Cl)], nil),
                    S1 = xac_warn_push_frames(Dflts, Env, 0, Lenv, Stk),
                    Env2 = xac_warn_bind_pat_stk([al_car(Cl)], Ctors, Env),
                    Lenv2 = xac_warn_bind_pat_stk([al_car(Cl)], Ctors, Lenv),
                    xac_warn_push_match_frames(
                        al_cdr(Cls),
                        Env,
                        Lenv,
                        Ctors,
                        xac_warn_push_frames(al_cdr(Cl), Env2, 0, Lenv2, S1)
                    );
                false -> xac_warn_push_match_frames(al_cdr(Cls), Env, Lenv, Ctors, Stk)
            end
    end.

%% Explicit-stack body walker collecting unused/shadow warnings for one function.
% local
% -spec xac_warn_walk_fn(list(list()), integer(), {xac_strset(), xac_strset()}, string(), list(list())) -> list(list()).
xac_warn_walk_fn(Stk, Mask, Ctx, Fn, Warns) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Warns;
        false ->
            Fr = al_car(Stk),
            Ex = al_at(Fr, 0),
            Env = al_at(Fr, 1),
            Qq = al_at(Fr, 2),
            Lenv = al_at(Fr, 3),
            Rest = al_cdr(Stk),
            case (not (is_list(Ex) andalso Ex =/= [])) of
                true -> xac_warn_walk_fn(Rest, Mask, Ctx, Fn, Warns);
                false ->
                    H = xac_warn_sym_str(al_car(Ex)),
                    Args = al_cdr(Ex),
                    case ((Qq =:= 0) andalso (H =:= "quote")) of
                        true -> xac_warn_walk_fn(Rest, Mask, Ctx, Fn, Warns);
                        false -> case (H =:= "quasiquote") of
                            true -> xac_warn_walk_fn(
                                xac_warn_push_frames(Args, Env, al_wrap((Qq + 1)), Lenv, Rest),
                                Mask,
                                Ctx,
                                Fn,
                                Warns
                            );
                            false -> case ((H =:= "unquote") orelse (H =:= "unquote-splicing")) of
                                true -> case (Qq > 0) of
                                    true ->
                                        xac_warn_walk_fn(
                                            xac_warn_push_frames(Args, Env, al_wrap((Qq - 1)), Lenv, Rest),
                                            Mask,
                                            Ctx,
                                            Fn,
                                            Warns
                                        );
                                    false -> xac_warn_walk_fn(Rest, Mask, Ctx, Fn, Warns)
                                end;
                                false -> case (Qq > 0) of
                                    true -> xac_warn_walk_fn(
                                        [al_vec([al_car(Ex), Env, Qq, Lenv]) | al_cons(al_vec([al_cdr(Ex), Env, Qq, Lenv]), Rest)],
                                        Mask,
                                        Ctx,
                                        Fn,
                                        Warns
                                    );
                                    false -> case (((H =:= "let") orelse (H =:= "par-let")) andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> Named = ((H =:= "let") andalso
                                            is_atom(al_car(Args)) andalso
                                            (not al_null(al_car(Args))) andalso
                                            al_pairp(al_cdr(Args))),
                                        Lname = case al_truthy(Named) of
                                            true -> xac_warn_sym_str(al_car(Args));
                                            false -> ""
                                        end,
                                        Bnds = case al_truthy(Named) of
                                            true -> al_nth(1, Args);
                                            false -> al_car(Args)
                                        end,
                                        Body = case al_truthy(Named) of
                                            true -> al_cdr(al_cdr(Args));
                                            false -> al_cdr(Args)
                                        end,
                                        Benv0 = case (Lname =:= "") of
                                            true -> Env;
                                            false -> al_put(Env, Lname, true)
                                        end,
                                        Blenv0 = case (Lname =:= "") of
                                            true -> Lenv;
                                            false -> al_put(Lenv, Lname, true)
                                        end,
                                        R = xac_warn_check_let(Bnds, Body, Env, Benv0, Lenv, Blenv0, Mask, Ctx, Fn, H, Rest, Warns),
                                        xac_warn_walk_fn(al_at(R, 1), Mask, Ctx, Fn, al_at(R, 2));
                                        false -> case ((H =:= "let*") andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> R_1 = xac_warn_check_letstar(al_car(Args), al_cdr(Args), Env, Lenv, Mask, Ctx, Fn, Rest, Warns),
                                            xac_warn_walk_fn(al_at(R_1, 0), Mask, Ctx, Fn, al_at(R_1, 1));
                                            false -> case ((H =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> Env2 = xac_warn_bind_params(al_car(Args), Env),
                                                Lenv2 = xac_warn_bind_params(al_car(Args), Lenv),
                                                xac_warn_walk_fn(
                                                    xac_warn_push_frames(xac_warn_skip_ret(al_cdr(Args)), Env2, 0, Lenv2, Rest),
                                                    Mask,
                                                    Ctx,
                                                    Fn,
                                                    Warns
                                                );
                                                false -> case (((H =:= "bind") orelse (H =:= "mv-let")) andalso
                                                    (is_list(Args) andalso Args =/= []) andalso
                                                    al_pairp(al_cdr(Args))) of
                                                    true -> Env2_1 = xac_warn_bind_params(al_car(Args), Env),
                                                    Lenv2_1 = xac_warn_bind_params(al_car(Args), Lenv),
                                                    xac_warn_walk_fn(
                                                        al_cons(al_vec([al_nth(1, Args), Env, 0, Lenv]), xac_warn_push_frames(al_cdr(al_cdr(Args)), Env2_1, 0, Lenv2_1, Rest)),
                                                        Mask,
                                                        Ctx,
                                                        Fn,
                                                        Warns
                                                    );
                                                    false -> case ((H =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> xac_warn_walk_fn(
                                                            al_cons(al_vec([al_car(Args), Env, 0, Lenv]), xac_warn_push_case_frames(al_cdr(Args), Env, Lenv, Rest)),
                                                            Mask,
                                                            Ctx,
                                                            Fn,
                                                            Warns
                                                        );
                                                        false -> case (((H =:= "match") orelse (H =:= "recv-match-timeout")) andalso
                                                            (is_list(Args) andalso Args =/= [])) of
                                                            true -> xac_warn_walk_fn(
                                                                al_cons(al_vec([al_car(Args), Env, 0, Lenv]), xac_warn_push_match_frames(al_cdr(Args), Env, Lenv, al_cdr(Ctx), Rest)),
                                                                Mask,
                                                                Ctx,
                                                                Fn,
                                                                Warns
                                                            );
                                                            false -> case (H =:= "recv-match") of
                                                                true -> xac_warn_walk_fn(
                                                                    xac_warn_push_match_frames(Args, Env, Lenv, al_cdr(Ctx), Rest),
                                                                    Mask,
                                                                    Ctx,
                                                                    Fn,
                                                                    Warns
                                                                );
                                                                false -> xac_warn_walk_fn(xac_warn_push_frames(Ex, Env, 0, Lenv, Rest), Mask, Ctx, Fn, Warns)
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

%% Walk all function definitions (including `(impl ...)` bodies) to collect local unused/shadow warnings.
% local
% -spec xac_warn_walk_defs(list(any()), integer(), {xac_strset(), xac_strset()}, list(list())) -> list(list()).
xac_warn_walk_defs(Forms, Mask, Ctx, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            H = xac_warn_head(F),
            case (((H =:= "def") orelse
                    (H =:= "def-") orelse
                    (H =:= "defun") orelse
                    (H =:= "defun-local") orelse
                    (H =:= "defmacro")) andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_cdr(al_cdr(F)))) of
                true -> Fn = xac_warn_def_name(al_nth(1, F)),
                Env0 = xac_warn_bind_params(al_nth(2, F), #{}),
                Body = xac_warn_skip_ret_eff(al_cdr(al_cdr(al_cdr(F)))),
                Ws = xac_warn_walk_fn(xac_warn_push_frames(Body, Env0, 0, #{}, nil), Mask, Ctx, Fn, Acc),
                xac_warn_walk_defs(al_cdr(Forms), Mask, Ctx, Ws);
                false -> case ((H =:= "impl") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                    true -> xac_warn_walk_defs((al_cdr(al_cdr(F)) ++ al_cdr(Forms)), Mask, Ctx, Acc);
                    false -> xac_warn_walk_defs(al_cdr(Forms), Mask, Ctx, Acc)
                end
            end
    end.

%% True for ASCII bytes that belong to a bare Lisp symbol token.
% local
% -spec xac_warn_sym_ch_p(integer()) -> boolean().
xac_warn_sym_ch_p(C) ->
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
        (not (C =:= 96)) andalso
        (not (C =:= 124))).

%% Skip a double-quoted string literal starting at `i`, returning `(vec next-i next-ln next-ls)`.
% local
% -spec xac_warn_skip_str(string(), integer(), integer(), integer(), integer()) -> list().
xac_warn_skip_str(S, I, N, Ln, Ls) ->
    case (I >= N) of
        true -> al_vec([I, Ln, Ls]);
        false -> case (al_at(S, I) =:= 92) of
            true -> case ((al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 10)) of
                true -> xac_warn_skip_str(S, al_wrap((I + 2)), N, al_wrap((Ln + 1)), al_wrap((I + 2)));
                false -> xac_warn_skip_str(S, al_wrap((I + 2)), N, Ln, Ls)
            end;
            false -> case (al_at(S, I) =:= 34) of
                true -> al_vec([al_wrap((I + 1)), Ln, Ls]);
                false -> case (al_at(S, I) =:= 10) of
                    true -> xac_warn_skip_str(S, al_wrap((I + 1)), N, al_wrap((Ln + 1)), al_wrap((I + 1)));
                    false -> xac_warn_skip_str(S, al_wrap((I + 1)), N, Ln, Ls)
                end
            end
        end
    end.

%% Scan a `|...|` escaped symbol starting right after the opening `|`, returning `(vec next-i next-ln next-ls content)`.
% local
% -spec xac_warn_read_pipe_sym(string(), integer(), integer(), integer(), integer(), xac_strlist()) -> list().
xac_warn_read_pipe_sym(S, I, N, Ln, Ls, Acc) ->
    case (I >= N) of
        true -> al_vec([I, Ln, Ls, bytes_concat(lists:reverse(Acc))]);
        false ->
            C = al_at(S, I),
            case ((C =:= 92) andalso (al_wrap((I + 1)) < N)) of
                true -> Nc = al_at(S, al_wrap((I + 1))),
                Nln = case (Nc =:= 10) of
                    true -> al_wrap((Ln + 1));
                    false -> Ln
                end,
                Nls = case (Nc =:= 10) of
                    true -> al_wrap((I + 2));
                    false -> Ls
                end,
                xac_warn_read_pipe_sym(S, al_wrap((I + 2)), N, Nln, Nls, al_cons(bytes_byte(Nc), Acc));
                false -> case (C =:= 124) of
                    true -> al_vec([al_wrap((I + 1)), Ln, Ls, bytes_concat(lists:reverse(Acc))]);
                    false -> case (C =:= 10) of
                        true -> xac_warn_read_pipe_sym(
                            S,
                            al_wrap((I + 1)),
                            N,
                            al_wrap((Ln + 1)),
                            al_wrap((I + 1)),
                            al_cons("\n", Acc)
                        );
                        false -> xac_warn_read_pipe_sym(S, al_wrap((I + 1)), N, Ln, Ls, al_cons(bytes_byte(C), Acc))
                    end
                end
            end
    end.

%% Advance to the end of a bare symbol token starting at `i`.
% local
% -spec xac_warn_sym_end(string(), integer(), integer()) -> integer().
xac_warn_sym_end(S, I, N) ->
    case ((I < N) andalso al_truthy(xac_warn_sym_ch_p(al_at(S, I)))) of
        true -> xac_warn_sym_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Skip ASCII whitespace and `;` line comments from `i`, returning `(vec next-i next-ln next-ls)`.
% local
% -spec xac_warn_skip_ws(string(), integer(), integer(), integer(), integer()) -> list().
xac_warn_skip_ws(S, I, N, Ln, Ls) ->
    case (I >= N) of
        true -> al_vec([I, Ln, Ls]);
        false ->
            C = al_at(S, I),
            case (C =:= 10) of
                true -> xac_warn_skip_ws(S, al_wrap((I + 1)), N, al_wrap((Ln + 1)), al_wrap((I + 1)));
                false -> case (C =< 32) of
                    true -> xac_warn_skip_ws(S, al_wrap((I + 1)), N, Ln, Ls);
                    false -> case (C =:= 59) of
                        true -> Nl = string_find(S, "\n", I),
                        case (Nl < 0) of
                            true -> al_vec([N, Ln, Ls]);
                            false -> xac_warn_skip_ws(S, al_wrap((Nl + 1)), N, al_wrap((Ln + 1)), al_wrap((Nl + 1)))
                        end;
                        false -> al_vec([I, Ln, Ls])
                    end
                end
            end
    end.

%% Read one bare or `|...|` symbol at `i`, returning `(vec low start-i ln col end-i end-ln end-ls)` or nil.
% local
% -spec xac_warn_read_sym(string(), integer(), integer(), integer(), integer()) -> any().
xac_warn_read_sym(S, I, N, Ln, Ls) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case (C =:= 124) of
                true -> R = xac_warn_read_pipe_sym(S, al_wrap((I + 1)), N, Ln, Ls, nil),
                al_vec([
                    string:lowercase(al_at(R, 3)),
                    I,
                    Ln,
                    al_wrap((al_wrap((I - Ls)) + 1)),
                    al_at(R, 0),
                    al_at(R, 1),
                    al_at(R, 2)
                ]);
                false -> case al_truthy(xac_warn_sym_ch_p(C)) of
                    true -> E = xac_warn_sym_end(S, I, N),
                    al_vec([string:lowercase(al_sub(S, I, E)), I, Ln, al_wrap((al_wrap((I - Ls)) + 1)), E, Ln, Ls]);
                    false -> nil
                end
            end
    end.

%% Skip one balanced S-expression starting at `i` (call with `depth=0`), returning `(vec next-i next-ln next-ls)`.
% local
% -spec xac_warn_skip_sexp(string(), integer(), integer(), integer(), integer(), integer()) -> list().
xac_warn_skip_sexp(S, I, N, Ln, Ls, Depth) ->
    case (I >= N) of
        true -> al_vec([I, Ln, Ls]);
        false ->
            C = al_at(S, I),
            case (Depth =:= 0) of
                true -> case ((C =:= 40) orelse (C =:= 91)) of
                    true -> xac_warn_skip_sexp(S, al_wrap((I + 1)), N, Ln, Ls, 1);
                    false -> case (C =:= 34) of
                        true -> xac_warn_skip_str(S, al_wrap((I + 1)), N, Ln, Ls);
                        false -> case (C =:= 124) of
                            true -> R = xac_warn_read_pipe_sym(S, al_wrap((I + 1)), N, Ln, Ls, nil),
                            al_vec([al_at(R, 0), al_at(R, 1), al_at(R, 2)]);
                            false -> case al_truthy(xac_warn_sym_ch_p(C)) of
                                true -> al_vec([xac_warn_sym_end(S, I, N), Ln, Ls]);
                                false -> al_vec([al_wrap((I + 1)), Ln, Ls])
                            end
                        end
                    end
                end;
                false -> case (C =:= 10) of
                    true -> xac_warn_skip_sexp(S, al_wrap((I + 1)), N, al_wrap((Ln + 1)), al_wrap((I + 1)), Depth);
                    false -> case (C =:= 59) of
                        true -> Nl = string_find(S, "\n", I),
                        case (Nl < 0) of
                            true -> al_vec([N, Ln, Ls]);
                            false -> xac_warn_skip_sexp(S, al_wrap((Nl + 1)), N, al_wrap((Ln + 1)), al_wrap((Nl + 1)), Depth)
                        end;
                        false -> case (C =:= 34) of
                            true -> R_1 = xac_warn_skip_str(S, al_wrap((I + 1)), N, Ln, Ls),
                            xac_warn_skip_sexp(S, al_at(R_1, 0), N, al_at(R_1, 1), al_at(R_1, 2), Depth);
                            false -> case (C =:= 124) of
                                true -> R_2 = xac_warn_read_pipe_sym(S, al_wrap((I + 1)), N, Ln, Ls, nil),
                                xac_warn_skip_sexp(S, al_at(R_2, 0), N, al_at(R_2, 1), al_at(R_2, 2), Depth);
                                false -> case ((C =:= 40) orelse (C =:= 91)) of
                                    true -> xac_warn_skip_sexp(S, al_wrap((I + 1)), N, Ln, Ls, al_wrap((Depth + 1)));
                                    false -> case ((C =:= 41) orelse (C =:= 93)) of
                                        true -> case (Depth =:= 1) of
                                            true -> al_vec([al_wrap((I + 1)), Ln, Ls]);
                                            false -> xac_warn_skip_sexp(S, al_wrap((I + 1)), N, Ln, Ls, al_wrap((Depth - 1)))
                                        end;
                                        false -> xac_warn_skip_sexp(S, al_wrap((I + 1)), N, Ln, Ls, Depth)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when `kw` introduces a top-level or impl function/macro definition.
% local
% -spec xac_warn_def_kw_p(string()) -> boolean().
xac_warn_def_kw_p(Kw) ->
    ((Kw =:= "def") orelse
        (Kw =:= "def-") orelse
        (Kw =:= "defun") orelse
        (Kw =:= "defun-local") orelse
        (Kw =:= "defmacro")).

%% Match `(def <fn> ...)` or `(def (<fn> ...) ...)` at opening `(` offset `i`, returning header loc or body start `(vec i ln ls)`.
% local
% -spec xac_warn_match_def_at(string(), string(), boolean(), integer(), integer(), integer(), integer()) -> any().
xac_warn_match_def_at(S, Fn, WantHdr, I, N, Ln, Ls) ->
    W1 = xac_warn_skip_ws(S, al_wrap((I + 1)), N, Ln, Ls),
    Kw = xac_warn_read_sym(S, al_at(W1, 0), N, al_at(W1, 1), al_at(W1, 2)),
    case ((Kw =:= nil orelse Kw =:= []) orelse (not al_truthy(xac_warn_def_kw_p(al_at(Kw, 0))))) of
        true -> nil;
        false ->
            W2 = xac_warn_skip_ws(S, al_at(Kw, 4), N, al_at(Kw, 5), al_at(Kw, 6)),
            J = al_at(W2, 0),
            Gen = ((J < N) andalso (al_at(S, J) =:= 40)),
            W3 = case al_truthy(Gen) of
                true -> xac_warn_skip_ws(S, al_wrap((J + 1)), N, al_at(W2, 1), al_at(W2, 2));
                false -> W2
            end,
            Nm = xac_warn_read_sym(S, al_at(W3, 0), N, al_at(W3, 1), al_at(W3, 2)),
            case ((Nm =:= nil orelse Nm =:= []) orelse (not (al_at(Nm, 0) =:= Fn))) of
                true -> nil;
                false -> case al_truthy(WantHdr) of
                    true -> al_vec([al_at(Nm, 1), al_at(Nm, 2), al_at(Nm, 3)]);
                    false -> AfterHdr = case al_truthy(Gen) of
                        true -> xac_warn_skip_sexp(S, J, N, al_at(W2, 1), al_at(W2, 2), 0);
                        false -> al_vec([al_at(Nm, 4), al_at(Nm, 5), al_at(Nm, 6)])
                    end,
                    Wp = xac_warn_skip_ws(S, al_at(AfterHdr, 0), N, al_at(AfterHdr, 1), al_at(AfterHdr, 2)),
                    xac_warn_skip_sexp(S, al_at(Wp, 0), N, al_at(Wp, 1), al_at(Wp, 2), 0)
                end
            end
    end.

%% Scan `s` for `(def* fn ...)` (respecting strings/comments/`|...|`), returning header loc or post-params body start.
% local
% -spec xac_warn_find_def(string(), string(), boolean(), integer(), integer(), integer(), integer()) -> any().
xac_warn_find_def(S, Fn, WantHdr, I, N, Ln, Ls) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case (C =:= 10) of
                true -> xac_warn_find_def(S, Fn, WantHdr, al_wrap((I + 1)), N, al_wrap((Ln + 1)), al_wrap((I + 1)));
                false -> case (C =:= 59) of
                    true -> Nl = string_find(S, "\n", I),
                    case (Nl < 0) of
                        true -> nil;
                        false -> xac_warn_find_def(S, Fn, WantHdr, al_wrap((Nl + 1)), N, al_wrap((Ln + 1)), al_wrap((Nl + 1)))
                    end;
                    false -> case (C =:= 34) of
                        true -> R = xac_warn_skip_str(S, al_wrap((I + 1)), N, Ln, Ls),
                        xac_warn_find_def(S, Fn, WantHdr, al_at(R, 0), N, al_at(R, 1), al_at(R, 2));
                        false -> case (C =:= 124) of
                            true -> R_1 = xac_warn_read_pipe_sym(S, al_wrap((I + 1)), N, Ln, Ls, nil),
                            xac_warn_find_def(S, Fn, WantHdr, al_at(R_1, 0), N, al_at(R_1, 1), al_at(R_1, 2));
                            false -> case (C =:= 40) of
                                true -> Hit = xac_warn_match_def_at(S, Fn, WantHdr, I, N, Ln, Ls),
                                case al_truthy(Hit) of
                                    true -> Hit;
                                    false -> xac_warn_find_def(S, Fn, WantHdr, al_wrap((I + 1)), N, Ln, Ls)
                                end;
                                false -> xac_warn_find_def(S, Fn, WantHdr, al_wrap((I + 1)), N, Ln, Ls)
                            end
                        end
                    end
                end
            end
    end.

%% Scan `s` for `(import mod-nm ...)`, returning `(vec start-i ln col)` of `mod-nm` or nil.
% local
% -spec xac_warn_find_import(string(), string(), integer(), integer(), integer(), integer()) -> any().
xac_warn_find_import(S, ModNm, I, N, Ln, Ls) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case (C =:= 10) of
                true -> xac_warn_find_import(S, ModNm, al_wrap((I + 1)), N, al_wrap((Ln + 1)), al_wrap((I + 1)));
                false -> case (C =:= 59) of
                    true -> Nl = string_find(S, "\n", I),
                    case (Nl < 0) of
                        true -> nil;
                        false -> xac_warn_find_import(S, ModNm, al_wrap((Nl + 1)), N, al_wrap((Ln + 1)), al_wrap((Nl + 1)))
                    end;
                    false -> case (C =:= 34) of
                        true -> R = xac_warn_skip_str(S, al_wrap((I + 1)), N, Ln, Ls),
                        xac_warn_find_import(S, ModNm, al_at(R, 0), N, al_at(R, 1), al_at(R, 2));
                        false -> case (C =:= 124) of
                            true -> R_1 = xac_warn_read_pipe_sym(S, al_wrap((I + 1)), N, Ln, Ls, nil),
                            xac_warn_find_import(S, ModNm, al_at(R_1, 0), N, al_at(R_1, 1), al_at(R_1, 2));
                            false -> case (C =:= 40) of
                                true -> W1 = xac_warn_skip_ws(S, al_wrap((I + 1)), N, Ln, Ls),
                                Kw = xac_warn_read_sym(S, al_at(W1, 0), N, al_at(W1, 1), al_at(W1, 2)),
                                case (al_truthy(Kw) andalso (al_at(Kw, 0) =:= "import")) of
                                    true ->
                                        W2 = xac_warn_skip_ws(S, al_at(Kw, 4), N, al_at(Kw, 5), al_at(Kw, 6)),
                                        Nm = xac_warn_read_sym(S, al_at(W2, 0), N, al_at(W2, 1), al_at(W2, 2)),
                                        case (al_truthy(Nm) andalso (al_at(Nm, 0) =:= ModNm)) of
                                            true -> al_vec([al_at(Nm, 1), al_at(Nm, 2), al_at(Nm, 3)]);
                                            false -> xac_warn_find_import(S, ModNm, al_wrap((I + 1)), N, Ln, Ls)
                                        end;
                                    false -> xac_warn_find_import(S, ModNm, al_wrap((I + 1)), N, Ln, Ls)
                                end;
                                false -> xac_warn_find_import(S, ModNm, al_wrap((I + 1)), N, Ln, Ls)
                            end
                        end
                    end
                end
            end
    end.

%% Find `(vec start-i line col end-i end-ln end-ls)` of standalone symbol `sym` (bare or `|...|`) starting at `i`.
% local
% -spec xac_warn_find_tok(string(), string(), integer(), integer(), integer(), integer(), boolean()) -> any().
xac_warn_find_tok(S, Sym, I, N, Ln, Ls, NeedLp) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case (C =:= 10) of
                true -> xac_warn_find_tok(S, Sym, al_wrap((I + 1)), N, al_wrap((Ln + 1)), al_wrap((I + 1)), NeedLp);
                false -> case (C =:= 59) of
                    true -> Nl = string_find(S, "\n", I),
                    case (Nl < 0) of
                        true -> nil;
                        false -> xac_warn_find_tok(S, Sym, al_wrap((Nl + 1)), N, al_wrap((Ln + 1)), al_wrap((Nl + 1)), NeedLp)
                    end;
                    false -> case (C =:= 34) of
                        true -> R = xac_warn_skip_str(S, al_wrap((I + 1)), N, Ln, Ls),
                        xac_warn_find_tok(S, Sym, al_at(R, 0), N, al_at(R, 1), al_at(R, 2), NeedLp);
                        false -> case (C =:= 124) of
                            true -> R_1 = xac_warn_read_pipe_sym(S, al_wrap((I + 1)), N, Ln, Ls, nil),
                            Tok = string:lowercase(al_at(R_1, 3)),
                            case ((Tok =:= Sym) andalso
                                ((not al_truthy(NeedLp)) orelse ((I > 0) andalso (al_at(S, al_wrap((I - 1))) =:= 40)))) of
                                true -> al_vec([I, Ln, al_wrap((al_wrap((I - Ls)) + 1)), al_at(R_1, 0), al_at(R_1, 1), al_at(R_1, 2)]);
                                false -> xac_warn_find_tok(S, Sym, al_at(R_1, 0), N, al_at(R_1, 1), al_at(R_1, 2), NeedLp)
                            end;
                            false -> case al_truthy(xac_warn_sym_ch_p(C)) of
                                true -> E = xac_warn_sym_end(S, I, N),
                                Tok_1 = string:lowercase(al_sub(S, I, E)),
                                case ((Tok_1 =:= Sym) andalso
                                    ((not al_truthy(NeedLp)) orelse ((I > 0) andalso (al_at(S, al_wrap((I - 1))) =:= 40)))) of
                                    true -> al_vec([I, Ln, al_wrap((al_wrap((I - Ls)) + 1)), E, Ln, Ls]);
                                    false -> xac_warn_find_tok(S, Sym, E, N, Ln, Ls, NeedLp)
                                end;
                                false -> xac_warn_find_tok(S, Sym, al_wrap((I + 1)), N, Ln, Ls, NeedLp)
                            end
                        end
                    end
                end
            end
    end.

%% Locate `(vec line col)` for a warning `(vec kind sym msg fn tag)` in source text `src`.
% local
% -spec xac_warn_locate(string(), list()) -> list().
xac_warn_locate(Src, W) ->
    N = al_len(Src),
    Sym = al_at(W, 1),
    Fn = al_at(W, 3),
    Tag = al_at(W, 4),
    case (Tag =:= import) of
        true -> Hit = case xac_warn_find_import(Src, Sym, 0, N, 1, 0) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xac_warn_find_tok(Src, Sym, 0, N, 1, 0, nil)
        end,
        case al_truthy(Hit) of
            true -> al_vec([al_at(Hit, 1), al_at(Hit, 2)]);
            false -> al_vec([1, 1])
        end;
        false -> case (Tag =:= def) of
            true -> Hit_1 = case xac_warn_find_def(Src, Sym, true, 0, N, 1, 0) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xac_warn_find_tok(Src, Sym, 0, N, 1, 0, nil)
            end,
            case al_truthy(Hit_1) of
                true -> al_vec([al_at(Hit_1, 1), al_at(Hit_1, 2)]);
                false -> al_vec([1, 1])
            end;
            false -> Bpos = case (al_len(Fn) > 0) of
                true -> xac_warn_find_def(Src, Fn, nil, 0, N, 1, 0);
                false -> nil
            end,
            I0 = case al_truthy(Bpos) of
                true -> al_at(Bpos, 0);
                false -> 0
            end,
            Ln0 = case al_truthy(Bpos) of
                true -> al_at(Bpos, 1);
                false -> 1
            end,
            Ls0 = case al_truthy(Bpos) of
                true -> al_at(Bpos, 2);
                false -> 0
            end,
            H1 = xac_warn_find_tok(Src, Sym, I0, N, Ln0, Ls0, (al_len(Fn) > 0)),
            Hit_2 = case ((Tag =:= 'shadow-local') andalso al_truthy(H1)) of
                true ->
                    case xac_warn_find_tok(Src, Sym, al_at(H1, 3), N, al_at(H1, 4), al_at(H1, 5), true) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            H1
                    end;
                false ->
                    case H1 of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case xac_warn_find_tok(Src, Sym, I0, N, Ln0, Ls0, nil) of
                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                _ ->
                                    xac_warn_find_tok(Src, Sym, 0, N, 1, 0, nil)
                            end
                    end
            end,
            case al_truthy(Hit_2) of
                true -> al_vec([al_at(Hit_2, 1), al_at(Hit_2, 2)]);
                false -> al_vec([1, 1])
            end
        end
    end.

%% Attach `(line, col)` spans to raw warnings, returning `(vec kind sym msg line col)` entries.
% local
% -spec xac_warn_attach_locs(string(), list(list()), list(list())) -> list(list()).
xac_warn_attach_locs(Src, Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> lists:reverse(Acc);
        false ->
            W = al_car(Ws),
            Loc = xac_warn_locate(Src, W),
            xac_warn_attach_locs(
                Src,
                al_cdr(Ws),
                al_cons(al_vec([al_at(W, 0), al_at(W, 1), al_at(W, 2), al_at(Loc, 0), al_at(Loc, 1)]), Acc)
            )
    end.

%% Analyze entry source `src` under `warn-mask` (bit 0 = unused, bit 1 = shadow, bit 2 = unreachable) and return located warning vectors.
% !caps: !try
% -spec xac_warn_analyze_src(string(), integer()) -> list(list()).
xac_warn_analyze_src(Src, Mask) ->
    case (Mask =:= 0) of
        true -> nil;
        false ->
            BaseWs = case ((Mask band 3) =:= 0) of
                true -> nil;
                false ->
                    Pr = al_try(fun() -> xa_std_parse_lisp(Src) end),
                    case (not (al_at(Pr, 0) =:= ok)) of
                        true -> nil;
                        false ->
                            Fl = xac_warn_flatten_top(al_at(Pr, 1), nil, #{}),
                            Forms = al_car(Fl),
                            Exps = al_cdr(Fl),
                            Macs = xac_warn_collect_local_macros(Forms, #{}),
                            Ctors = xac_warn_collect_ctors(Forms, #{}),
                            TopWs = case (not ((Mask band 1) =:= 0)) of
                                true -> xac_warn_top_unused(Forms, xac_warn_count_forms(Forms, #{}), Exps, nil);
                                false -> nil
                            end,
                            FnWs = xac_warn_walk_defs(Forms, Mask, al_cons(Macs, Ctors), nil),
                            xac_warn_attach_locs(Src, (TopWs ++ FnWs), nil)
                    end
            end,
            UnreachWs = case (not ((Mask band 4) =:= 0)) of
                true -> xac_warn_analyze_unreachable(Src);
                false -> nil
            end,
            NonexWs = case (not ((Mask band 8) =:= 0)) of
                true -> xac_warn_analyze_non_exhaustive(Src);
                false -> nil
            end,
            ImpanyWs = case (not ((Mask band 16) =:= 0)) of
                true -> xac_warn_analyze_implicit_any(Src);
                false -> nil
            end,
            (BaseWs ++ (UnreachWs ++ (NonexWs ++ ImpanyWs)))
    end.

%% Extract 1-based line `target` from `text` for warning caret rendering.
% local
% -spec xac_warn_line_at(string(), integer(), integer(), integer(), integer()) -> string().
xac_warn_line_at(Text, I, N, Cur, Target) ->
    case (I > N) of
        true -> "";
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
                    true -> "";
                    false -> xac_warn_line_at(Text, al_wrap((Nl + 1)), N, al_wrap((Cur + 1)), Target)
                end
            end
    end.

%% Repeat single-character string `ch` `n` times (clamped to 0..256).
% local
% -spec xac_warn_rep(string(), integer(), xac_strlist()) -> string().
xac_warn_rep(Ch, N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false ->
            xac_warn_rep(
                Ch,
                al_wrap((case (N > 256) of
                    true -> 256;
                    false -> N
                end - 1)),
                al_cons(Ch, Acc)
            )
    end.

%% Format located warnings for stderr in rich caret format or plain single-line format.
% -spec xac_warn_format_text(string(), string(), list(list()), boolean(), xac_strlist()) -> string().
xac_warn_format_text(File, Src, Ws, Plain, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            W = al_car(Ws),
            Kind = al_at(W, 0),
            Sym = al_at(W, 1),
            Msg = al_at(W, 2),
            Ln = al_at(W, 3),
            Col = al_at(W, 4),
            Lstr = al_str(Ln),
            Cstr = al_str(Col),
            Txt = case al_truthy(Plain) of
                true -> (File ++ ":" ++ Lstr ++ ":" ++ Cstr ++ ": warning[" ++ Kind ++ "]: " ++ Msg ++ "\n");
                false ->
                    Lt = xac_warn_line_at(Src, 0, al_len(Src), 1, Ln),
                    C0 = case (Col > 0) of
                        true -> al_wrap((Col - 1));
                        false -> 0
                    end,
                    C1 = case (C0 > al_len(Lt)) of
                        true -> al_len(Lt);
                        false -> C0
                    end,
                    NlInSym = string_find(Sym, "\n", 0),
                    W0 = case (NlInSym >= 0) of
                        true -> al_wrap((NlInSym + 1));
                        false -> al_len(Sym)
                    end,
                    Wlen = case (W0 > 0) of
                        true -> W0;
                        false -> 1
                    end,
                    Avail = case (al_len(Lt) > C1) of
                        true -> al_wrap((al_len(Lt) - C1));
                        false -> 1
                    end,
                    W1 = case (Wlen > Avail) of
                        true -> Avail;
                        false -> Wlen
                    end,
                    W2 = case (W1 > 64) of
                        true -> 64;
                        false -> W1
                    end,
                    ("warning[" ++ Kind ++ "]: " ++ Msg ++ "\n" ++ "  --> " ++ File ++ ":" ++ Lstr ++ ":" ++ Cstr ++ "\n" ++ "  " ++ Lstr ++ " | " ++ Lt ++ "\n" ++ "  " ++ xac_warn_rep(" ", al_len(Lstr), nil) ++ " | " ++ xac_warn_rep(" ", C1, nil) ++ xac_warn_rep("^", W2, nil) ++ "\n")
            end,
            xac_warn_format_text(File, Src, al_cdr(Ws), Plain, al_cons(Txt, Acc))
    end.

%% Serialize located warnings as a JSON array string `[{...},...]`.
% -spec xac_warn_json_array(string(), list(list()), xac_strlist()) -> string().
xac_warn_json_array(File, Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> ("[" ++ bytes_concat(lists:reverse(Acc)) ++ "]");
        false ->
            W = al_car(Ws),
            Item = bytes_concat(
                [
                    case (Acc =:= nil orelse Acc =:= []) of
                        true -> "";
                        false -> ","
                    end,
                    "{\"kind\":",
                    xac_json_str(al_at(W, 0)),
                    ",\"message\":",
                    xac_json_str(al_at(W, 2)),
                    ",\"file\":",
                    xac_json_str(File),
                    ",\"line\":",
                    al_str(al_at(W, 3)),
                    ",\"col\":",
                    al_str(al_at(W, 4)),
                    ",\"symbol\":",
                    xac_json_str(al_at(W, 1)),
                    "}"
                ]
            ),
            xac_warn_json_array(File, al_cdr(Ws), al_cons(Item, Acc))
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

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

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

