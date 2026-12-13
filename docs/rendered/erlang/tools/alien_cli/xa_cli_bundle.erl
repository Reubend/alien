% [Alien pure view (erlang) | 223 fns, 0 structs | 96 effectful]
% effects: sys-exec=5, io=2
-module(alien_mod).
-export([xac_ascii_tolower/1, xac_match_defmacro_at_p/3, xac_bar_unesc_char/1, xac_defmacro_byte/1, xac_scan_bar_defmacro/5, xac_may_have_defmacro_loop/4, xac_skip_shebang/2, xac_may_have_defmacro_p/1, xac_macro_digest/1, xac_cleanup_source_stage/1, xac_stage_source/1, xac_cleanup_mac/1, xac_maybe_expand_macros/4, xac_find_bad_opt_key/3, xac_expand_macros_allowed_key_p/1, xac_expand_macros_bad_key/2, xac_expand_macros_conflict_err/1, xac_validate_expand_out/3, xac_do_expand_macros/3, xac_emit_air_allowed_key_p/1, xac_emit_air_bad_key/2, xac_emit_air_conflict_err/1, xac_emit_air_args_str/1, xac_do_emit_air/3, xac_find_import_case/4, xac_skip_str_body/3, xac_src_may_have_import_code_p/1, xac_may_have_import_p/1, xac_mod_seg_start_p/1, xac_mod_seg_char_p/1, xac_valid_mod_name_loop/5, xac_valid_mod_name_p/1, xac_split_mod_segs_loop/5, xac_split_mod_segs/1, xac_symlink_p/1, xac_dir_p/1, xac_proc_env_find_loop/5, xac_getenv/1, xac_has_dot_seg_p/1, xac_logical_cwd/0, xac_walk_abs_symlink_stack/2, xac_walk_rel_symlink_stack/2, xac_check_abs_symlink_hit/1, xac_check_rel_symlink_hit/1, xac_mod_path_symlink_hit/1, xac_path_symlink_hit_ex/2, xac_path_symlink_hit/1, xac_validate_lib_dir/1, xac_probe_mod_segs_loop/2, xac_probe_mod_in_root/2, xac_find_mod_file/3, xac_format_bad_mod_arg/1, xac_check_import_form/4, xac_scan_mod_children/4, xac_scan_ast_mods_loop/4, xac_scan_ast_mods_imports/1, xac_filter_ext_imports_loop/3, xac_format_cycle_loop/3, xac_push_visit_frames/3, xac_mc_resolve_dir_checked/1, xac_mc_dual_fps/2, xac_mc_comp_fp/2, xac_mc_self_fp/1, xac_mc_prune_dir/2, xac_scan_file_imports/2, xac_resolve_dfs_loop/9, xac_module_output_alias_loop/3, xac_module_output_alias_p/2, xac_resolve_entry_deps/2, xac_concat_pair_contents_loop/2, xac_prepare_bundled_file/3, xac_cleanup_bundle/1]).

%% Fold an ASCII uppercase byte (A-Z) to lowercase (a-z).
% -spec xac_ascii_tolower(integer()) -> integer().
xac_ascii_tolower(C) ->
    case ((C >= 65) andalso (C =< 90)) of
        true -> al_wrap((C + 32));
        false -> C
    end.

%% Test whether index i begins a case-insensitive delimiter-terminated 'defmacro' token.
% -spec xac_match_defmacro_at_p(string(), integer(), integer()) -> boolean().
xac_match_defmacro_at_p(S, I, N) ->
    case (al_wrap((I + 8)) =< N) of
        true ->
            case (xac_ascii_tolower(al_at(S, I)) =:= 100) of
                true ->
                    case (xac_ascii_tolower(al_at(S, al_wrap((I + 1)))) =:= 101) of
                        true ->
                            case (xac_ascii_tolower(al_at(S, al_wrap((I + 2)))) =:= 102) of
                                true ->
                                    case (xac_ascii_tolower(al_at(S, al_wrap((I + 3)))) =:= 109) of
                                        true ->
                                            case (xac_ascii_tolower(al_at(S, al_wrap((I + 4)))) =:= 97) of
                                                true ->
                                                    case (xac_ascii_tolower(al_at(S, al_wrap((I + 5)))) =:= 99) of
                                                        true ->
                                                            case (xac_ascii_tolower(al_at(S, al_wrap((I + 6)))) =:= 114) of
                                                                true ->
                                                                    case (xac_ascii_tolower(al_at(S, al_wrap((I + 7)))) =:= 111) of
                                                                        true ->
                                                                            case (al_wrap((I + 8)) =:= N) of
                                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                _ ->
                                                                                    xac_is_delim(al_at(S, al_wrap((I + 8))))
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
    end.

%% Decode a backslash escape character inside a '|...|' escaped Alien symbol.
% -spec xac_bar_unesc_char(integer()) -> integer().
xac_bar_unesc_char(C) ->
    case (C =:= 110) of
        true -> 10;
        false -> case (C =:= 116) of
            true -> 9;
            false -> case (C =:= 114) of
                true -> 13;
                false -> case (C =:= 34) of
                    true -> 34;
                    false -> case (C =:= 92) of
                        true -> 92;
                        false -> C
                    end
                end
            end
        end
    end.

%% Return the expected lowercase ASCII byte at position pos of the keyword 'defmacro'.
% -spec xac_defmacro_byte(integer()) -> integer().
xac_defmacro_byte(Pos) ->
    case (Pos =:= 0) of
        true -> 100;
        false -> case (Pos =:= 1) of
            true -> 101;
            false -> case (Pos =:= 2) of
                true -> 102;
                false -> case (Pos =:= 3) of
                    true -> 109;
                    false -> case (Pos =:= 4) of
                        true -> 97;
                        false -> case (Pos =:= 5) of
                            true -> 99;
                            false -> case (Pos =:= 6) of
                                true -> 114;
                                false -> case (Pos =:= 7) of
                                    true -> 111;
                                    false -> -1
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Scan a '|...|' escaped symbol to check whether its unescaped spelling is 'defmacro'.
% -spec xac_scan_bar_defmacro(string(), integer(), integer(), integer(), boolean()) -> {boolean(), integer()}.
xac_scan_bar_defmacro(S, Idx, N, Pos, Ok) ->
    case (Idx >= N) of
        true -> al_cons(nil, N);
        false ->
            Cc = al_at(S, Idx),
            case (Cc =:= 124) of
                true -> al_cons(case al_truthy(Ok) of true -> (Pos =:= 8); false -> nil end, al_wrap((Idx + 1)));
                false -> case (Cc =:= 92) of
                    true -> case (al_wrap((Idx + 1)) >= N) of
                        true -> al_cons(nil, N);
                        false ->
                            Uc = xac_bar_unesc_char(al_at(S, al_wrap((Idx + 1)))),
                            Nok = case al_truthy(Ok) of
                                true ->
                                    ((Pos < 8) andalso (xac_ascii_tolower(Uc) =:= xac_defmacro_byte(Pos)));
                                false -> nil
                            end,
                            xac_scan_bar_defmacro(S, al_wrap((Idx + 2)), N, al_wrap((Pos + 1)), Nok)
                    end;
                    false -> Nok_1 = case al_truthy(Ok) of
                        true ->
                            ((Pos < 8) andalso (xac_ascii_tolower(Cc) =:= xac_defmacro_byte(Pos)));
                        false -> nil
                    end,
                    xac_scan_bar_defmacro(S, al_wrap((Idx + 1)), N, al_wrap((Pos + 1)), Nok_1)
                end
            end
    end.

%% Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro token.
% -spec xac_may_have_defmacro_loop(string(), integer(), integer(), boolean()) -> boolean().
xac_may_have_defmacro_loop(S, I, N, PrevDelim) ->
    case (I >= N) of
        true -> nil;
        false ->
            Cc = al_at(S, I),
            case (Cc =:= 59) of
                true -> xac_may_have_defmacro_loop(S, xac_skip_comment(S, al_wrap((I + 1)), N), N, true);
                false -> case (Cc =:= 34) of
                    true -> xac_may_have_defmacro_loop(S, xac_skip_str_bytes(S, al_wrap((I + 1)), N), N, true);
                    false -> case (al_truthy(PrevDelim) andalso (Cc =:= 124)) of
                        true -> Res = xac_scan_bar_defmacro(S, al_wrap((I + 1)), N, 0, true),
                        case al_truthy(al_car(Res)) of
                            true -> true;
                            false -> xac_may_have_defmacro_loop(S, al_cdr(Res), N, true)
                        end;
                        false -> case al_truthy(xac_is_delim(Cc)) of
                            true -> xac_may_have_defmacro_loop(S, al_wrap((I + 1)), N, true);
                            false -> case (al_truthy(PrevDelim) andalso al_truthy(xac_match_defmacro_at_p(S, I, N))) of
                                true -> true;
                                false -> xac_may_have_defmacro_loop(S, al_wrap((I + 1)), N, nil)
                            end
                        end
                    end
                end
            end
    end.

%% Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
% -spec xac_skip_shebang(string(), integer()) -> integer().
xac_skip_shebang(S, N) ->
    case ((N >= 2) andalso (al_at(S, 0) =:= 35) andalso (al_at(S, 1) =:= 33)) of
        true ->
            Nl = bytes_find_byte(S, 2, 10),
            case (Nl < 0) of
                true -> N;
                false -> al_wrap((Nl + 1))
            end;
        false -> 0
    end.

%% Conservative fast check determining whether a source file may contain a defmacro form needing expansion.
% -spec xac_may_have_defmacro_p(any()) -> boolean().
xac_may_have_defmacro_p(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> nil;
        false -> case ((bytes_find_byte(S, 0, 124) < 0) andalso (string_find(string:lowercase(S), "defmacro", 0) < 0)) of
            true -> nil;
            false -> N = al_len(S),
            xac_may_have_defmacro_loop(S, xac_skip_shebang(S, N), N, true)
        end
    end.

%% Check the CLI and environment bypasses using a single /proc/self/environ read before looking at the cache filesystem.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_macro_cache_enabled_p(xac_opts()) -> boolean().
xac_macro_cache_enabled_p(Opts) ->
    case al_truthy(maps:get("no-macro-cache", Opts, nil)) of
        true -> nil;
        false ->
            Eb = xac_read_proc_env(),
            ((not (xac_env_in_buf(Eb, "NO_CACHE") =:= "1")) andalso
                (not (xac_env_in_buf(Eb, "ALIEN_NO_MACRO_CACHE") =:= "1")) andalso
                (not (xac_env_in_buf(Eb, "ALIEN_NO_DERIVED_CACHE") =:= "1")) andalso
                (not (xac_env_in_buf(Eb, "ALIEN_SCRIPT_NO_CACHE") =:= "1")))
    end.

%% Treat an empty override as unset so cache directory precedence is unambiguous.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_macro_cache_env(string()) -> any().
xac_macro_cache_env(Name) ->
    Value = xac_getenv(Name),
    case (al_truthy(Value) andalso (al_len(Value) > 0)) of
        true -> Value;
        false -> nil
    end.

%% Build the ordered list of `(abs-path . make-parent)` macro-cache directory candidates.
%% Explicit overrides return at most one candidate (no silent fallback on an unsafe/relative override).
%% Default discovery prefers `$HOME/.cache/alien-macros`, falling back to `$HOME/.alien-macros` and
%% `$XDG_RUNTIME_DIR/alien-macros` when `$HOME/.cache` is group/world-writable (e.g., mode 2775).
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_macro_cache_roots() -> list(any()).
xac_macro_cache_roots() ->
    Direct = xac_macro_cache_env("ALIEN_MACRO_CACHE"),
    case al_truthy(Direct) of
        true ->
            case al_truthy(xac_abs_path_p(Direct)) of
                true -> [[Direct]];
                false -> nil
            end;
        false ->
            Derived = xac_macro_cache_env("ALIEN_DERIVED_CACHE"),
            case al_truthy(Derived) of
                true ->
                    case al_truthy(xac_abs_path_p(Derived)) of
                        true -> [al_cons(xac_path_join(Derived, "macros"), true)];
                        false -> nil
                    end;
                false ->
                    Xdg = xac_macro_cache_env("XDG_CACHE_HOME"),
                    case al_truthy(xac_abs_path_p(Xdg)) of
                        true -> [[xac_path_join(Xdg, "alien-macros")]];
                        false ->
                            Home = xac_macro_cache_env("HOME"),
                            Rt = xac_macro_cache_env("XDG_RUNTIME_DIR"),
                            C2 = case al_truthy(xac_abs_path_p(Rt)) of
                                true -> [[xac_path_join(Rt, "alien-macros")]];
                                false -> nil
                            end,
                            C1 = case al_truthy(xac_abs_path_p(Home)) of
                                true -> [al_cons(xac_path_join(Home, ".cache/alien-macros"), true) | al_cons([xac_path_join(Home, ".alien-macros")], C2)];
                                false -> C2
                            end,
                            C1
                    end
            end
    end.

%% Linux only exposes mode through sys-lstat. Without DAC bypass, successful search of
%% a mode-0700 directory proves ownership (POSIX ACL masks also exclude group/named users).
% local
% !caps: (!fs-ro !try)
% -spec xac_macro_cache_dac_p() -> boolean().
xac_macro_cache_dac_p() ->
    R = al_try(fun() -> read_file("/proc/self/status") end),
    case (al_at(R, 0) =:= ok) of
        true ->
            S = al_at(R, 1),
            I = string_find(S, "\nCapEff:\t", 0),
            End = case (I < 0) of
                true -> -1;
                false -> bytes_find_byte(S, al_wrap((I + 9)), 10)
            end,
            case (End =:= al_wrap((I + 25))) of
                true ->
                    case (I >= 0) of
                        true ->
                            begin
                                C = al_at(S, al_wrap((End - 1))),
                                ((C =:= 48) orelse (C =:= 49) orelse (C =:= 56) orelse (C =:= 57))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Verify every directory component, returning the first missing path if safe to create.
%% A standard sticky temp directory must be followed by a private, searchable directory.
% local
% !caps: (!fs-ro !try)
% -spec xac_macro_dir_state(string(), xac_strlist(), boolean()) -> any().
xac_macro_dir_state(Parent, Segs, Sticky) ->
    Dir = xac_path_join(Parent, al_car(Segs)),
    St = xac_try_lstat(Dir),
    case (St =:= nil orelse St =:= []) of
        true -> Dir;
        false ->
            Mode = al_nth(2, St),
            case (not al_truthy(al_nth(3, St))) of
                true -> unsafe;
                false -> case ((al_truthy(Sticky) orelse al_null(al_cdr(Segs))) andalso
                    (not (((Mode band 4095) =:= 448) andalso al_truthy(xac_try_lstat((Dir ++ "/.")))))) of
                    true -> unsafe;
                    false -> case al_null(al_cdr(Segs)) of
                        true -> ready;
                        false -> case ((Mode band 18) =:= 0) of
                            true -> xac_macro_dir_state(Dir, al_cdr(Segs), nil);
                            false -> case (((Dir =:= "/tmp") orelse (Dir =:= "/var/tmp") orelse (Dir =:= "/dev/shm")) andalso
                                (not ((Mode band 512) =:= 0)) andalso
                                al_truthy(xac_protected_symlinks_p())) of
                                true -> xac_macro_dir_state(Dir, al_cdr(Segs), true);
                                false -> unsafe
                            end
                        end
                    end
                end
            end
    end.

%% Create one component at a time; never chmod or mark an existing user directory.
% local
% !caps: !exec
% -spec xac_macro_create_dir(string(), boolean()) -> any().
xac_macro_create_dir(Dir, Leaf) ->
    sys_exec(
        [
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin:/usr/local/bin; unset -f mkdir chmod printf 2>/dev/null; umask 077; if mkdir -- \"$1\"; then chmod -- 00700 \"$1\" 2>/dev/null || chmod -- 0700 \"$1\" || exit; if [ \"$2\" = yes ]; then printf '%s\\n' 'Alien macro cache' > \"$1/.alien-cache-marker\"; fi; fi",
            "_",
            Dir,
            case al_truthy(Leaf) of
                true -> "yes";
                false -> "no"
            end
        ],
        ""
    ).

%% Only create the leaf and, for a managed path, its immediate parent. Recheck after each creation.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_macro_ensure_dir(string(), xac_strlist(), boolean()) -> any().
xac_macro_ensure_dir(Dir, Segs, MakeParent) ->
    State = xac_macro_dir_state("/", Segs, nil),
    case (State =:= ready) of
        true -> Dir;
        false -> case (State =:= Dir) of
            true -> al_try(fun() -> xac_macro_create_dir(Dir, true) end),
            case (xac_macro_dir_state("/", Segs, nil) =:= ready) of
                true -> Dir;
                false -> nil
            end;
            false -> case (al_truthy(MakeParent) andalso (State =:= xac_path_parent(Dir))) of
                true -> al_try(fun() -> xac_macro_create_dir(State, nil) end),
                xac_macro_ensure_dir(Dir, Segs, nil);
                false -> nil
            end
        end
    end.

%% Try each `(abs-path . make-parent)` candidate in order until one passes every safety check.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_macro_try_roots(list(any())) -> any().
xac_macro_try_roots(Roots) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> nil;
        false ->
            Root = al_car(Roots),
            Abs = al_car(Root),
            Segs = xac_split_path_segs(Abs),
            Ready = case (al_truthy(Segs) andalso
                (not al_truthy(xac_has_bad_path_ctrl_p(Abs))) andalso
                (not al_truthy(xac_has_dot_seg_p(Segs)))) of
                true -> xac_macro_ensure_dir(("/" ++ string_join(Segs, "/")), Segs, al_cdr(Root));
                false -> nil
            end,
            case al_truthy(Ready) of
                true -> Ready;
                false -> xac_macro_try_roots(al_cdr(Roots))
            end
    end.

%% Return a private, searchable cache directory or nil. Unsafe and unsupported hosts miss silently.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_macro_cache_dir(xac_opts()) -> any().
xac_macro_cache_dir(Opts) ->
    case (al_truthy(xac_macro_cache_enabled_p(Opts)) andalso al_truthy(xac_macro_cache_dac_p())) of
        true -> xac_macro_try_roots(xac_macro_cache_roots());
        false -> nil
    end.

%% Encode a raw SHA-256 digest as 64 lowercase hexadecimal bytes for filenames and sidecars.
% local
% -spec xac_macro_hex_loop(string(), integer(), xac_strlist()) -> string().
xac_macro_hex_loop(Raw, I, Acc) ->
    case (I =:= 32) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            B = al_at(Raw, I),
            xac_macro_hex_loop(
                Raw,
                al_wrap((I + 1)),
                [xac_hex_nibble((B band 15)) | al_cons(xac_hex_nibble((B bsr 4)), Acc)]
            )
    end.

%% Format the SHA-256 of source bytes without delegating to a subprocess.
% -spec xac_macro_digest(string()) -> string().
xac_macro_digest(Src) ->
    xac_macro_hex_loop(sha256(Src), 0, nil).

%% Test whether `s` is exactly 64 lowercase hexadecimal digits (`0-9a-f`).
% local
% -spec xac_macro_hex64_loop(string(), integer()) -> boolean().
xac_macro_hex64_loop(S, I) ->
    case (I =:= 64) of
        true -> true;
        false ->
            C = al_at(S, I),
            case (((C >= 48) andalso (C =< 57)) orelse ((C >= 97) andalso (C =< 102))) of
                true -> xac_macro_hex64_loop(S, al_wrap((I + 1)));
                false -> nil
            end
    end.

%% Split stdout lines from a batched stat invocation, ignoring a single trailing newline.
% local
% -spec xac_stat_split_lines(string(), integer(), integer(), xac_strlist()) -> xac_strlist().
xac_stat_split_lines(S, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Nl = bytes_find_byte(S, I, 10),
            End = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Ln = xac_trim(al_sub(S, I, End)),
            xac_stat_split_lines(
                S,
                case (Nl < 0) of
                    true -> N;
                    false -> al_wrap((Nl + 1))
                end,
                N,
                al_cons(Ln, Acc)
            )
    end.

%% Stat metadata for multiple paths in one `/usr/bin/stat` call, returning matching lines or nil on error.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_macro_stat_fps(xac_strlist()) -> any().
xac_macro_stat_fps(Paths) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false ->
            Cmd = case al_truthy(xac_host_is_macos_p()) of
                true -> (["/usr/bin/stat", "-L", "-f", "%d:%i:%z:%m:%c:%Xp", "--"] ++ Paths);
                false -> (["/usr/bin/stat", "-Lc", "%d:%i:%s:%y:%z:%f", "--"] ++ Paths)
            end,
            Ex = sys_exec(Cmd, ""),
            case (not (al_car(Ex) =:= 0)) of
                true -> nil;
                false ->
                    Raw = al_nth(1, Ex),
                    Lines = xac_stat_split_lines(Raw, 0, al_len(Raw), nil),
                    case (al_len(Lines) =:= al_len(Paths)) of
                        true -> Lines;
                        false -> nil
                    end
            end
    end.

%% Stat metadata for large (>256 KiB) compiler binaries capturing device, inode, size, mtime/ctime (ns on Linux), and mode.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_macro_compiler_stat_fp(string()) -> any().
xac_macro_compiler_stat_fp(Path) ->
    Lines = xac_macro_stat_fps([Path]),
    case ((is_list(Lines) andalso Lines =/= []) andalso (al_len(al_car(Lines)) > 0)) of
        true -> al_car(Lines);
        false -> nil
    end.

%% Read a verified private 64-hex cached compiler SHA-256 sidecar, or nil on miss/corruption.
% local
% !caps: (!fs-ro !try)
% -spec xac_macro_read_comp_sha(string()) -> any().
xac_macro_read_comp_sha(Cf) ->
    St = xac_try_lstat(Cf),
    case (al_truthy(St) andalso (al_nth(2, St) =:= 33152) andalso (al_car(St) =:= 64)) of
        true ->
            R = al_try(fun() -> read_file(Cf) end),
            case ((al_at(R, 0) =:= ok) andalso
                is_list(al_at(R, 1)) andalso
                (al_len(al_at(R, 1)) =:= 64) andalso
                al_truthy(xac_macro_hex64_loop(al_at(R, 1), 0))) of
                true -> al_at(R, 1);
                false -> nil
            end;
        false -> nil
    end.

%% Collect `comp_<64hex>.sha256` sidecar filenames in the macro cache dir for bounded pruning.
% local
% -spec xac_macro_comp_files(xac_strlist(), xac_strlist()) -> xac_strlist().
xac_macro_comp_files(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Name = al_car(Names),
            Ok = case (al_len(Name) =:= 76) of
                true ->
                    case al_truthy(xac_starts_with_p(Name, "comp_")) of
                        true ->
                            case al_truthy(xac_str_ends_with_p(Name, ".sha256")) of
                                true ->
                                    xac_macro_hex64_loop(al_sub(Name, 5, 69), 0);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xac_macro_comp_files(
                al_cdr(Names),
                case al_truthy(Ok) of
                    true -> al_cons(Name, Acc);
                    false -> Acc
                end
            )
    end.

%% Unlink excess `comp_*.sha256` sidecars beyond the small per-directory cap, never removing `keep`.
% local
% !caps: !fs
% -spec xac_macro_prune_comp_loop(string(), xac_strlist(), string(), integer()) -> any().
xac_macro_prune_comp_loop(Dir, Files, Keep, Excess) ->
    case ((Files =:= nil orelse Files =:= []) orelse (Excess =< 0)) of
        true -> nil;
        false ->
            P = xac_path_join(Dir, al_car(Files)),
            Rm = case (P =:= Keep) of
                true -> 0;
                false -> case al_truthy(sys_unlink(P)) of
                    true -> 1;
                    false -> 0
                end
            end,
            xac_macro_prune_comp_loop(Dir, al_cdr(Files), Keep, al_wrap((Excess - Rm)))
    end.

%% Atomically publish a cached compiler SHA-256 sidecar (mode 0600) and cap total `comp_*.sha256` files at 16.
% local
% !caps: (!fs !try)
% -spec xac_macro_publish_comp_sha(string(), string(), string()) -> any().
xac_macro_publish_comp_sha(Dir, Cf, Digest) ->
    Id = xac_read_proc_uuid(),
    case al_truthy(Id) of
        true ->
            Tmp = xac_path_join(Dir, (".tmp." ++ Id ++ ".sha256")),
            _ = al_try(fun() -> case (al_truthy(bytes_write_file(Digest, Tmp, 384)) andalso al_truthy(sys_rename(Tmp, Cf))) of
        true ->
            Cfs = xac_macro_comp_files(sys_readdir(Dir), nil),
            N = al_len(Cfs),
            case (N > 16) of
                true -> xac_macro_prune_comp_loop(Dir, Cfs, Cf, al_wrap((N - 16)));
                false -> nil
            end;
        false -> nil
    end end),
            sys_unlink(Tmp),
            nil;
        false -> nil
    end.

%% Hash small compilers/wrappers (<=256 KiB) directly in-process with zero forks; cache full SHA-256 of larger
%% binaries (<=64 MiB) in a private `comp_*.sha256` sidecar keyed by `(path, dev:ino:size:mtime_ns:ctime_ns:mode)`,
%% reusing an optional precomputed stat fingerprint `pre-sfp` to avoid duplicate `/usr/bin/stat` forks.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_compiler_digest_fp(string(), string(), integer(), any()) -> any().
xac_macro_compiler_digest_fp(Dir, Path, Size, PreSfp) ->
    R = al_try(fun() -> case (Size =< 262144) of
        true ->
            Body = read_file(Path),
            case (al_len(Body) =:= Size) of
                true -> xac_macro_digest(Body);
                false -> nil
            end;
        false ->
            Sfp = case (is_list(PreSfp) andalso (al_len(PreSfp) > 0)) of
                true -> PreSfp;
                false -> xac_macro_compiler_stat_fp(Path)
            end,
            case (Sfp =:= nil orelse Sfp =:= []) of
                true -> nil;
                false -> case (Size > 67108864) of
                    true -> ("stat:" ++ Sfp);
                    false -> Cf = xac_path_join(
                        Dir,
                        ("comp_" ++ xac_macro_digest(("comp-sha-v1\n" ++ Path ++ "\n" ++ Sfp)) ++ ".sha256")
                    ),
                    Hit = xac_macro_read_comp_sha(Cf),
                    case is_list(Hit) of
                        true -> Hit;
                        false ->
                            Body_1 = read_file(Path),
                            case ((al_len(Body_1) =:= Size) andalso (Sfp =:= xac_macro_compiler_stat_fp(Path))) of
                                true ->
                                    H = xac_macro_digest(Body_1),
                                    xac_macro_publish_comp_sha(Dir, Cf, H),
                                    H;
                                false -> nil
                            end
                    end
                end
            end
    end end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% Compute or load the verified compiler binary SHA-256 digest without a precomputed stat fingerprint.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_compiler_digest(string(), string(), integer()) -> any().
xac_macro_compiler_digest(Dir, Path, Size) ->
    xac_macro_compiler_digest_fp(Dir, Path, Size, nil).

%% Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`),
%% optionally reusing a pre-verified `#(real-path stat-tuple digest)` record to avoid a second `/usr/bin/stat` fork.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_context_with(xac_opts(), string(), any()) -> any().
xac_macro_context_with(Opts, Compiler, PreComp) ->
    Dir = xac_macro_cache_dir(Opts),
    Reuse = case al_truthy(Dir) of
        true ->
            case al_truthy(PreComp) of
                true ->
                    (is_list(al_at(PreComp, 0)) andalso
                        is_list(al_at(PreComp, 2)) andalso
                        (al_at(PreComp, 1) =:= xac_try_stat(al_at(PreComp, 0))));
                false -> nil
            end;
        false -> nil
    end,
    Path = case (Dir =:= nil orelse Dir =:= []) of
        true -> nil;
        false -> case al_truthy(Reuse) of
            true -> al_at(PreComp, 0);
            false -> xac_realpath(Compiler)
        end
    end,
    St = case (Path =:= nil orelse Path =:= []) of
        true -> nil;
        false -> case al_truthy(Reuse) of
            true -> al_at(PreComp, 1);
            false -> xac_try_stat(Path)
        end
    end,
    Digest = case (St =:= nil orelse St =:= []) of
        true -> nil;
        false -> case al_truthy(Reuse) of
            true -> al_at(PreComp, 2);
            false -> case al_truthy(xac_stat_regular_p(St)) of
                true -> xac_macro_compiler_digest(Dir, Path, al_car(St));
                false -> nil
            end
        end
    end,
    Mode = case al_truthy(maps:get("acr", Opts, nil)) of
        true -> "acr";
        false -> "stock"
    end,
    case (al_truthy(Digest) andalso (St =:= xac_try_stat(Path))) of
        true -> al_cons(Dir, format_sexp([Path, St, Digest, Mode]));
        false -> nil
    end.

%% Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`).
%% Failed probes bypass caching, and ACR vs non-ACR cache entries stay strictly isolated.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_context(xac_opts(), string()) -> any().
xac_macro_context(Opts, Compiler) ->
    xac_macro_context_with(Opts, Compiler, nil).

%% Invalidate pre-fix cache entries while keeping whole-program and private-module namespaces distinct.
% local
% -spec xac_macro_key(any(), string(), string()) -> string().
xac_macro_key(Ctx, Kind, Src) ->
    xac_macro_digest(
        (case (Kind =:= "prog") of
            true -> "alien-macro-cache-v7\n";
            false -> "alien-macro-cache-v5\n"
        end ++ Kind ++ "\n" ++ al_cdr(Ctx) ++ "\n" ++ Src)
    ).

%% Give an entry's payload and sidecar the same basename.
% local
% -spec xac_macro_entry(any(), string(), string()) -> string().
xac_macro_entry(Ctx, Kind, Key) ->
    xac_path_join(al_car(Ctx), (Kind ++ "_" ++ Key)).

%% Verify a private regular payload and its exact digest; return bytes, never an unchecked path.
% local
% !caps: (!fs-ro !try)
% -spec xac_macro_read(string()) -> any().
xac_macro_read(Entry) ->
    Src = (Entry ++ ".aln"),
    Sum = (Entry ++ ".sha256"),
    Ss = xac_try_lstat(Sum),
    Ps = case (al_truthy(Ss) andalso (al_nth(2, Ss) =:= 33152) andalso (al_car(Ss) =:= 64)) of
        true -> xac_try_lstat(Src);
        false -> nil
    end,
    case (al_truthy(Ps) andalso (al_nth(2, Ps) =:= 33152) andalso (al_car(Ps) =< 33554432)) of
        true ->
            R = al_try(fun() -> Body = read_file(Src),
    case (read_file(Sum) =:= xac_macro_digest(Body)) of
        true -> Body;
        false -> nil
    end end),
            case (al_at(R, 0) =:= ok) of
                true -> al_at(R, 1);
                false -> nil
            end;
        false -> nil
    end.

%% Identify only entries in this cache's namespace for best-effort bounded pruning.
% local
% -spec xac_macro_prune_stems(xac_strlist(), xac_strlist()) -> xac_strlist().
xac_macro_prune_stems(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Name = al_car(Names),
            N = al_len(Name),
            Suffix = case al_truthy(xac_str_ends_with_p(Name, ".aln")) of
                true -> 4;
                false -> case al_truthy(xac_str_ends_with_p(Name, ".sha256")) of
                    true -> 7;
                    false -> 0
                end
            end,
            Stem = al_sub(Name, 0, al_wrap((N - Suffix))),
            Valid = case (Suffix > 0) of
                true ->
                    case (((al_len(Stem) =:= 68) andalso al_truthy(xac_starts_with_p(Stem, "mod_"))) orelse
                        ((al_len(Stem) =:= 69) andalso
                            (al_truthy(xac_starts_with_p(Stem, "skip_")) orelse al_truthy(xac_starts_with_p(Stem, "prog_"))))) of
                        true ->
                            xac_uuid_chars_p(Stem, al_wrap((al_len(Stem) - 64)), al_len(Stem));
                        false -> nil
                    end;
                false -> nil
            end,
            xac_macro_prune_stems(
                al_cdr(Names),
                case al_truthy(Valid) of
                    true -> al_cons(Stem, Acc);
                    false -> Acc
                end
            )
    end.

%% Remove cache pairs when the number of artifact files exceeds twice the entry budget.
% local
% !caps: !fs
% -spec xac_macro_prune_loop(string(), xac_strlist(), string(), integer()) -> any().
xac_macro_prune_loop(Dir, Stems, Keep, Excess) ->
    case ((Stems =:= nil orelse Stems =:= []) orelse (Excess =< 0)) of
        true -> nil;
        false ->
            Entry = xac_path_join(Dir, al_car(Stems)),
            Removed = case (Entry =:= Keep) of
                true -> 0;
                false ->
                    al_wrap((case al_truthy(sys_unlink((Entry ++ ".aln"))) of
    true -> 1;
    false -> 0
end + case al_truthy(sys_unlink((Entry ++ ".sha256"))) of
    true -> 1;
    false -> 0
end))
            end,
            xac_macro_prune_loop(Dir, al_cdr(Stems), Keep, al_wrap((Excess - Removed)))
    end.

%% Reap only regular staging files in our namespace that predate this publication by at least a day.
% local
% !caps: (!fs !try)
% -spec xac_macro_prune_temps(string(), xac_strlist(), integer()) -> any().
xac_macro_prune_temps(Dir, Names, Cutoff) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            Name = al_car(Names),
            N = al_len(Name),
            End = case al_truthy(xac_str_ends_with_p(Name, ".aln")) of
                true -> al_wrap((N - 4));
                false -> case al_truthy(xac_str_ends_with_p(Name, ".sha256")) of
                    true -> al_wrap((N - 7));
                    false -> 0
                end
            end,
            case ((End >= 41) andalso
                (End =< 69) andalso
                al_truthy(xac_starts_with_p(Name, ".tmp.")) andalso
                al_truthy(xac_uuid_chars_p(Name, 5, End))) of
                true ->
                    Path = xac_path_join(Dir, Name),
                    St = xac_try_lstat(Path),
                    case (al_truthy(xac_stat_regular_p(St)) andalso (al_nth(1, St) < Cutoff)) of
                        true -> sys_unlink(Path);
                        false -> nil
                    end;
                false -> nil
            end,
            xac_macro_prune_temps(Dir, al_cdr(Names), Cutoff)
    end.

%% Publish checked pairs atomically. A corrupt pair is replaced, not unlinked by racing readers.
% local
% !caps: (!fs !try)
% -spec xac_macro_publish(any(), string(), string()) -> any().
xac_macro_publish(Ctx, Entry, Body) ->
    Id = case (al_len(Body) =< 33554432) of
        true -> xac_read_proc_uuid();
        false -> nil
    end,
    case al_truthy(Id) of
        true ->
            Dir = al_car(Ctx),
            Tmp = xac_path_join(Dir, (".tmp." ++ Id)),
            S = (Tmp ++ ".sha256"),
            P = (Tmp ++ ".aln"),
            _ = al_try(fun() -> case (al_truthy(bytes_write_file(xac_macro_digest(Body), S, 384)) andalso
        al_truthy(bytes_write_file(Body, P, 384)) andalso
        al_truthy(sys_rename(S, (Entry ++ ".sha256"))) andalso
        al_truthy(sys_rename(P, (Entry ++ ".aln")))) of
        true ->
            Names = sys_readdir(Dir),
            Published = xac_try_lstat((Entry ++ ".aln")),
            Stems = xac_macro_prune_stems(Names, nil),
            N = al_len(Stems),
            case al_truthy(Published) of
                true -> xac_macro_prune_temps(Dir, Names, (al_nth(1, Published) - 86400));
                false -> nil
            end,
            case (N > 1024) of
                true -> xac_macro_prune_loop(Dir, Stems, Entry, al_wrap((N - 1024)));
                false -> nil
            end;
        false -> nil
    end end),
            sys_unlink(S),
            sys_unlink(P),
            nil;
        false -> nil
    end.

%% Delete only private staging files or directories. Cache entries are never passed to cleanup.
% !caps: (!fs !exec !try)
% -spec xac_cleanup_source_stage(any()) -> any().
xac_cleanup_source_stage(Pair) ->
    case al_truthy(Pair) of
        true ->
            Tok = al_car(Pair),
            case (Tok =:= file) of
                true ->
                    _ = al_try(fun() -> sys_unlink(al_cdr(Pair)) end),
                    nil;
                false -> xac_rm_temp_dir(Tok)
            end;
        false -> nil
    end.

%% Snapshot source in private staging so a later cache replacement or prune cannot change compiler input.
% !caps: (!fs !exec !try)
% -spec xac_stage_source(string()) -> xac_result(any()).
xac_stage_source(Src) ->
    Sf = xac_alloc_staging_file(xac_tmp_base(), Src),
    case al_truthy(Sf) of
        true -> al_cons(true, Sf);
        false ->
            xac_let_ok_with(
                e(al_cons(nil, e)),
                (dir(xac_mktemp_dir("xa_cli_src")))(),
                begin
                    Path = xac_path_join(dir, "source.aln"),
                    R = al_try(fun() -> bytes_write_file(Src, Path, 384) end),
                    case (al_at(R, 0) =:= ok) of
                        true -> [true | al_cons(dir, Path)];
                        false ->
                            xac_rm_temp_dir(dir),
                            al_cons(nil, "cannot write temporary source")
                    end
                end
            )
    end.

%% Run the native pure macro expander, preserving the subprocess's status and diagnostics.
% local
% !caps: !exec
% -spec xac_macro_run(any(), string(), string()) -> any().
xac_macro_run(Runner, Entry, Path) ->
    sys_exec((al_car(Runner) ++ [al_cdr(Runner), "--call", Entry, "--aln-file-arg", Path, "--raw"]), "").

%% Expand the exact bytes used as the cache key, not an input path that may have changed.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_run_snapshot(any(), string(), string()) -> any().
xac_macro_run_snapshot(Runner, Entry, Src) ->
    St = xac_stage_source(Src),
    case al_truthy(al_car(St)) of
        true ->
            Pair = al_cdr(St),
            R = al_try(fun() -> xac_macro_run(Runner, Entry, al_cdr(Pair)) end),
            xac_cleanup_source_stage(Pair),
            case (al_at(R, 0) =:= ok) of
                true -> al_at(R, 1);
                false -> [1, "", format_sexp(al_at(R, 1))]
            end;
        false -> [1, "", al_cdr(St)]
    end.

%% Collect exported macro names of a module from its `(export ...)` headers and local macro set `mset`.
% local
% -spec xac_t2_exported_macs(list(any()), xac_strset(), xac_strlist()) -> xac_strlist().
xac_t2_exported_macs(Hdrs, Mset, Acc) ->
    case ((Hdrs =:= nil orelse Hdrs =:= []) orelse (al_len(Mset) =:= 0)) of
        true -> Acc;
        false ->
            H = al_car(Hdrs),
            case ((is_list(H) andalso H =/= []) andalso
                is_atom(al_car(H)) andalso
                (string:lowercase(al_str(al_car(H))) =:= "export")) of
                true ->
                    Syms = al_cdr(H),
                    case ((is_list(Syms) andalso Syms =/= []) andalso
                        is_atom(al_car(Syms)) andalso
                        (al_str(al_car(Syms)) =:= "*")) of
                        true -> maps:keys(Mset);
                        false -> xac_t2_exported_macs(al_cdr(Hdrs), Mset, xac_t2_filter_macs(Syms, Mset, Acc))
                    end;
                false -> xac_t2_exported_macs(al_cdr(Hdrs), Mset, Acc)
            end
    end.

%% Keep symbols in `syms` that belong to `mset`.
% local
% -spec xac_t2_filter_macs(any(), xac_strset(), xac_strlist()) -> xac_strlist().
xac_t2_filter_macs(Syms, Mset, Acc) ->
    case (not (is_list(Syms) andalso Syms =/= [])) of
        true -> Acc;
        false ->
            S = al_car(Syms),
            xac_t2_filter_macs(
                al_cdr(Syms),
                Mset,
                case (is_atom(S) andalso
                    (not (S =:= nil orelse S =:= [])) andalso
                    maps:is_key(string:lowercase(al_str(S)), Mset)) of
                    true -> al_cons(string:lowercase(al_str(S)), Acc);
                    false -> Acc
                end
            )
    end.

%% Add `<pfx>/<m>` (or bare `<m>` when `pfx` is `""`) for each macro name `m` in `ms` into `acc`.
% local
% -spec xac_t2_put_mac_targets(xac_strlist(), string(), any(), xac_strset()) -> xac_strset().
xac_t2_put_mac_targets(Ms, Pfx, OnlySet, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false ->
            M = al_car(Ms),
            Keep = ((OnlySet =:= nil orelse OnlySet =:= []) orelse maps:is_key(M, OnlySet)),
            K = case (al_len(Pfx) =:= 0) of
                true -> M;
                false -> (Pfx ++ "/" ++ M)
            end,
            xac_t2_put_mac_targets(
                al_cdr(Ms),
                Pfx,
                OnlySet,
                case al_truthy(Keep) of
                    true -> al_put(Acc, K, true);
                    false -> Acc
                end
            )
    end.

%% Parse `(import D [:as A] [:only (...)])` options into `(cons alias-or-nil only-set-or-nil)` for Tier-2 analysis.
% local
% -spec xac_t2_imp_opts(any(), any(), any()) -> {any(), any()}.
xac_t2_imp_opts(Opts, Alias, OnlySet) ->
    case (not ((is_list(Opts) andalso Opts =/= []) andalso
        is_atom(al_car(Opts)) andalso
        al_pairp(al_cdr(Opts)))) of
        true -> al_cons(Alias, OnlySet);
        false ->
            K = string:lowercase(al_str(al_car(Opts))),
            case ((K =:= ":as") andalso
                is_atom(al_car(al_cdr(Opts))) andalso
                (not al_null(al_car(al_cdr(Opts))))) of
                true -> xac_t2_imp_opts(al_cdr(al_cdr(Opts)), string:lowercase(al_str(al_car(al_cdr(Opts)))), OnlySet);
                false -> case (K =:= ":only") of
                    true -> xac_t2_imp_opts(al_cdr(al_cdr(Opts)), Alias, xac_mac_add_sym_list(al_car(al_cdr(Opts)), #{}));
                    false -> xac_t2_imp_opts(al_cdr(al_cdr(Opts)), Alias, OnlySet)
                end
            end
    end.

%% Collect all qualified and unqualified target symbols by which `hdrs` imports exported macros from `exp-macs`.
% local
% -spec xac_t2_imp_targets(list(any()), #{string() => xac_strlist()}, xac_strset()) -> xac_strset().
xac_t2_imp_targets(Hdrs, ExpMacs, Acc) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> Acc;
        false ->
            H = al_car(Hdrs),
            case ((is_list(H) andalso H =/= []) andalso
                is_atom(al_car(H)) andalso
                (string:lowercase(al_str(al_car(H))) =:= "import") andalso
                al_pairp(al_cdr(H)) andalso
                is_atom(al_car(al_cdr(H))) andalso
                (not al_null(al_car(al_cdr(H))))) of
                true ->
                    Dname = string:lowercase(al_str(al_car(al_cdr(H)))),
                    case (not maps:is_key(Dname, ExpMacs)) of
                        true -> xac_t2_imp_targets(al_cdr(Hdrs), ExpMacs, Acc);
                        false ->
                            Ms = maps:get(Dname, ExpMacs, nil),
                            Io = xac_t2_imp_opts(al_cdr(al_cdr(H)), nil, nil),
                            Alias = al_car(Io),
                            Oset = al_cdr(Io),
                            A1 = xac_t2_put_mac_targets(Ms, Dname, nil, Acc),
                            A2 = case is_list(Alias) of
                                true -> xac_t2_put_mac_targets(Ms, Alias, nil, A1);
                                false -> case (not (Oset =:= nil orelse Oset =:= [])) of
                                    true -> xac_t2_put_mac_targets(Ms, "", Oset, A1);
                                    false -> xac_t2_put_mac_targets(Ms, "", nil, A1)
                                end
                            end,
                            xac_t2_imp_targets(al_cdr(Hdrs), ExpMacs, A2)
                    end;
                false -> xac_t2_imp_targets(al_cdr(Hdrs), ExpMacs, Acc)
            end
    end.

%% Return true when any symbol token in AST worklist `stk` matches a key in `targets`.
% local
% -spec xac_t2_any_sym_hit_p(list(any()), xac_strset()) -> boolean().
xac_t2_any_sym_hit_p(Stk, Targets) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case ((not (X =:= nil orelse X =:= [])) andalso maps:is_key(string:lowercase(al_str(X)), Targets)) of
                    true -> true;
                    false -> xac_t2_any_sym_hit_p(Rem, Targets)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xac_t2_any_sym_hit_p([al_car(X) | al_cons(al_cdr(X), Rem)], Targets);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xac_t2_any_sym_hit_p(xac_macro_push_vec(X, 0, al_len(X), Rem), Targets);
                        false -> xac_t2_any_sym_hit_p(Rem, Targets)
                    end
                end
            end
    end.

%% Return true when module `body` has both a private `def-`/`defun-local` and a `struct`/`data`/`trait`/`impl` decl
%% (guaranteed to trigger `xa-mod-flat-drops-privacy-p` when flattened).
% local
% -spec xac_t2_mod_priv_decl_p(any(), boolean(), boolean()) -> boolean().
xac_t2_mod_priv_decl_p(Body, HasPriv, HasDecl) ->
    case (al_truthy(HasPriv) andalso al_truthy(HasDecl)) of
        true -> true;
        false -> case (not (is_list(Body) andalso Body =/= [])) of
            true -> nil;
            false -> F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    xac_t2_mod_priv_decl_p(
                        al_cdr(Body),
                        case HasPriv of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                ((Hn =:= "def-") orelse (Hn =:= "defun-local"))
                        end,
                        case HasDecl of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                ((Hn =:= "struct") orelse
                                    (Hn =:= "defstruct") orelse
                                    (Hn =:= "data") orelse
                                    (Hn =:= "trait") orelse
                                    (Hn =:= "impl"))
                        end
                    );
                false -> xac_t2_mod_priv_decl_p(al_cdr(Body), HasPriv, HasDecl)
            end
        end
    end.

%% Scan top-level `forms` to prove `xa-expand-program-source-cacheable` must return `;; xa-nocache: flattened module privacy`.
% local
% -spec xac_t2_flat_priv_scan(any(), boolean(), boolean(), boolean(), #{string() => xac_strlist()}) -> boolean().
xac_t2_flat_priv_scan(Forms, SeenNonMod, MppFails, HasPrivDecl, ExpMacs) ->
    case (al_truthy(MppFails) andalso al_truthy(HasPrivDecl)) of
        true -> true;
        false -> case (not (is_list(Forms) andalso Forms =/= [])) of
            true -> nil;
            false -> F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (not al_null(al_car(al_cdr(F))))) of
                true ->
                    Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                    Sp = xac_mpm_split_hdrs(al_cdr(al_cdr(F)), nil),
                    Hdrs = al_car(Sp),
                    Body = al_cdr(Sp),
                    Pd = case HasPrivDecl of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xac_t2_mod_priv_decl_p(Body, nil, nil)
                    end,
                    Mf0 = case MppFails of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> SeenNonMod end,
                    Mf = case (al_truthy(Mf0) orelse (al_len(ExpMacs) =:= 0)) of
                        true -> Mf0;
                        false ->
                            Tgts = xac_t2_imp_targets(Hdrs, ExpMacs, #{}),
                            case (al_len(Tgts) > 0) of true -> xac_t2_any_sym_hit_p([Body], Tgts); false -> nil end
                    end,
                    Mset = case al_truthy(SeenNonMod) of
                        true -> #{};
                        false -> xac_mpm_collect_macs(Body, #{})
                    end,
                    Ems = case (al_len(Mset) =:= 0) of
                        true -> nil;
                        false -> xac_t2_exported_macs(Hdrs, Mset, nil)
                    end,
                    Em2 = case (Ems =:= nil orelse Ems =:= []) of
                        true -> ExpMacs;
                        false -> al_put(ExpMacs, Mname, Ems)
                    end,
                    xac_t2_flat_priv_scan(al_cdr(Forms), SeenNonMod, Mf, Pd, Em2);
                false -> xac_t2_flat_priv_scan(al_cdr(Forms), true, MppFails, HasPrivDecl, ExpMacs)
            end
        end
    end.

%% Fast in-process check matching `xa-expand-program-source-cacheable`'s flattened-module-privacy nocache rejection,
%% avoiding a wasted 0.7-1.1s subprocess fork on every cold or edited multi-module build.
% local
% -spec xac_macro_prog_flat_priv_nocache_p(string()) -> boolean().
xac_macro_prog_flat_priv_nocache_p(Src) ->
    case ((string_find(Src, "(module", 0) < 0) andalso
        (string_find(string:lowercase(Src), "(module", 0) < 0)) of
        true -> nil;
        false ->
            R = xac_parse_lisp(Src),
            case al_truthy(al_car(R)) of
                true ->
                    xac_t2_flat_priv_scan(al_cdr(R), nil, nil, nil, #{});
                false -> nil
            end
    end.

%% Cache reusable expansions and negative skips (privacy or shared literals); required tooling can still print either.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_program(any(), any(), string(), string(), boolean()) -> any().
xac_macro_program(Runner, Ctx, Path, Src, Required) ->
    case (Ctx =:= nil orelse Ctx =:= []) of
        true -> xac_macro_run(Runner, "xa-expand-program-source", Path);
        false ->
            Entry = xac_macro_entry(Ctx, "prog", xac_macro_key(Ctx, "prog", Src)),
            Hit = xac_macro_read(Entry),
            case is_list(Hit) of
                true -> [0, Hit, ""];
                false ->
                    Skip = xac_macro_entry(Ctx, "skip", xac_macro_key(Ctx, "prog-skip", Src)),
                    R = case (xac_macro_read(Skip) =:= "skip") of
                        true -> [1, "", ""];
                        false -> case ((not al_truthy(Required)) andalso al_truthy(xac_macro_prog_flat_priv_nocache_p(Src))) of
                            true -> [1, "", ""];
                            false -> xac_macro_run_snapshot(Runner, "xa-expand-program-source-cacheable", Src)
                        end
                    end,
                    case ((al_nth(0, R) =:= 0) andalso (not al_truthy(string_eq_at(al_nth(1, R), 0, ";; xa-nocache:")))) of
                        true -> xac_macro_publish(Ctx, Entry, al_nth(1, R)),
                        R;
                        false -> case (al_nth(0, R) =:= 0) of
                            true -> xac_macro_publish(Ctx, Skip, "skip");
                            false -> nil
                        end,
                        case al_truthy(Required) of
                            true -> xac_macro_run_snapshot(Runner, "xa-expand-program-source", Src);
                            false -> [1, "", ""]
                        end
                    end
            end
    end.

%% Release the staging snapshot of an expansion. It never points at a cache entry.
% !caps: (!fs !exec !try)
% -spec xac_cleanup_mac(any()) -> any().
xac_cleanup_mac(Mpair) ->
    xac_cleanup_source_stage(Mpair).

%% Check whether any top-level form in `forms` is a surviving `(defmacro ...)`.
% local
% -spec xac_forms_have_defmacro_p(any()) -> boolean().
xac_forms_have_defmacro_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "defmacro")) of
                true -> true;
                false -> xac_forms_have_defmacro_p(al_cdr(Forms))
            end
    end.

%% Detect surviving top-level `defmacro` forms in an expanded payload so compile/JIT never runs a spurious second pass.
% local
% -spec xac_expanded_has_defmacro_p(string()) -> boolean().
xac_expanded_has_defmacro_p(Txt) ->
    case al_truthy(xac_may_have_defmacro_p(Txt)) of
        true ->
            begin
                R = xac_parse_lisp(Txt),
                case al_truthy(al_car(R)) of
                    true -> xac_forms_have_defmacro_p(al_cdr(R));
                    false -> true
                end
            end;
        false -> nil
    end.

%% For compile/JIT, only split out expansion when caching is available. Tooling must expand even without it.
% local
% !caps: (!fs !exec !try)
% -spec xac_expand_macro_input(xac_opts(), any(), string(), string(), any(), boolean()) -> xac_tagged(any()).
xac_expand_macro_input(Opts, Runner, SrcPath, Src, Bundle, Required) ->
    Ctx = case al_truthy(Bundle) of
        true -> al_at(al_car(Bundle), 1);
        false -> xac_macro_context(Opts, al_cdr(Runner))
    end,
    case (al_truthy(Ctx) orelse al_truthy(Required)) of
        true ->
            R = xac_macro_program(Runner, Ctx, SrcPath, Src, Required),
            case (al_nth(0, R) =:= 0) of
                true -> case ((not al_truthy(Required)) andalso al_truthy(xac_expanded_has_defmacro_p(al_nth(1, R)))) of
                    true -> al_cons(direct, SrcPath);
                    false ->
                        xac_let_ok_with(
                            e(
                                case al_truthy(Required) of
                                    true -> al_cons(err, e);
                                    false -> al_cons(direct, SrcPath)
                                end
                            ),
                            (stage(xac_stage_source(al_nth(1, R))))(),
                            al_cons(expanded, stage)
                        )
                end;
                false -> case al_truthy(Required) of
                    true -> al_cons(err, xac_pick_err_msg(al_nth(1, R), al_nth(2, R), "macro expansion failed"));
                    false -> al_cons(direct, SrcPath)
                end
            end;
        false -> al_cons(direct, SrcPath)
    end.

%% Reuse the validated compiler when the bundler already resolved it for Tier 1.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_bundle_compiler(xac_opts(), string(), any()) -> xac_result(string()).
xac_bundle_compiler(Opts, SelfDir, Bundle) ->
    Runner = case al_truthy(Bundle) of
        true -> al_at(al_car(Bundle), 2);
        false -> nil
    end,
    case al_truthy(Runner) of
        true -> al_cons(true, al_cdr(Runner));
        false -> xac_resolve_compiler(Opts, SelfDir)
    end.

%% Expand likely macro sources for tooling; return tagged read failures for the caller's bundle cleanup.
% !caps: (!fs !exec !try)
% -spec xac_maybe_expand_macros(xac_opts(), string(), string(), any()) -> xac_tagged(any()).
xac_maybe_expand_macros(Opts, SelfDir, SrcPath, Bundle) ->
    R = al_try(fun() -> read_file(SrcPath) end),
    case (not (al_at(R, 0) =:= ok)) of
        true -> al_cons(err, format_sexp(al_at(R, 1)));
        false -> case (not al_truthy(xac_may_have_defmacro_p(al_at(R, 1)))) of
            true -> al_cons(direct, SrcPath);
            false -> xac_let_ok_with(
                e(al_cons(err, e)),
                (compiler(xac_bundle_compiler(Opts, SelfDir, Bundle)))(),
                xac_expand_macro_input(Opts, al_cons(nil, compiler), SrcPath, al_at(R, 1), Bundle, true)
            )
        end
    end.

%% Skip expansion when the source has no macro token, reusing pre-read text `pre-src` when non-nil.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_source_input_src(xac_opts(), any(), string(), any(), boolean(), any()) -> xac_tagged(any()).
xac_macro_source_input_src(Opts, Runner, SrcPath, Bundle, Required, PreSrc) ->
    Src = case is_list(PreSrc) of
        true -> PreSrc;
        false -> nil
    end,
    case is_list(Src) of
        true ->
            case al_truthy(xac_may_have_defmacro_p(Src)) of
                true -> xac_expand_macro_input(Opts, Runner, SrcPath, Src, Bundle, Required);
                false -> al_cons(direct, SrcPath)
            end;
        false ->
            R = al_try(fun() -> read_file(SrcPath) end),
            case (not (al_at(R, 0) =:= ok)) of
                true -> case al_truthy(Required) of
                    true -> al_cons(err, format_sexp(al_at(R, 1)));
                    false -> al_cons(direct, SrcPath)
                end;
                false -> case al_truthy(xac_may_have_defmacro_p(al_at(R, 1))) of
                    true -> xac_expand_macro_input(Opts, Runner, SrcPath, al_at(R, 1), Bundle, Required);
                    false -> al_cons(direct, SrcPath)
                end
            end
    end.

%% Skip expansion when the source has no macro token. Report required reads as tagged errors so callers can clean up.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_source_input(xac_opts(), any(), string(), any(), boolean()) -> xac_tagged(any()).
xac_macro_source_input(Opts, Runner, SrcPath, Bundle, Required) ->
    xac_macro_source_input_src(Opts, Runner, SrcPath, Bundle, Required, nil).

%% Opportunistically expand for compile/JIT using pre-read `pre-src` when available, avoiding env/file I/O on macro-free files.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_compile_input_src(xac_opts(), any(), string(), any(), any()) -> xac_tagged(any()).
xac_macro_compile_input_src(Opts, Runner, SrcPath, Bundle, PreSrc) ->
    case (is_list(PreSrc) andalso (not al_truthy(xac_may_have_defmacro_p(PreSrc)))) of
        true -> al_cons(direct, SrcPath);
        false -> case al_truthy(xac_macro_cache_enabled_p(Opts)) of
            true -> R = al_try(fun() -> xac_macro_source_input_src(Opts, Runner, SrcPath, Bundle, nil, PreSrc) end),
            case (al_at(R, 0) =:= ok) of
                true -> al_at(R, 1);
                false -> al_cons(direct, SrcPath)
            end;
            false -> al_cons(direct, SrcPath)
        end
    end.

%% Opportunistically expand for compile/JIT, falling back to the original compiler path after a failed cache probe.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_compile_input(xac_opts(), any(), string(), any()) -> xac_tagged(any()).
xac_macro_compile_input(Opts, Runner, SrcPath, Bundle) ->
    xac_macro_compile_input_src(Opts, Runner, SrcPath, Bundle, nil).

%% Find the first active CLI option key in ks rejected by a mode's allowed-key predicate.
% -spec xac_find_bad_opt_key(xac_strlist(), xac_opts(), fun((string()) -> boolean())) -> any().
xac_find_bad_opt_key(Ks, Opts, AllowedP) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            K = al_car(Ks),
            case ((not al_null(maps:get(K, Opts, nil))) andalso (not al_truthy(AllowedP(K)))) of
                true -> K;
                false -> xac_find_bad_opt_key(al_cdr(Ks), Opts, AllowedP)
            end
    end.

%% Whitelist option keys permitted alongside --expand-macros.
% -spec xac_expand_macros_allowed_key_p(string()) -> boolean().
xac_expand_macros_allowed_key_p(K) ->
    ((K =:= "lean-out-flag") orelse
        (K =:= "expand-macros") orelse
        (K =:= "file") orelse
        (K =:= "orig-file") orelse
        (K =:= "lean-out") orelse
        (K =:= "compiler") orelse
        (K =:= "lib-dir") orelse
        (K =:= "mod-cache") orelse
        (K =:= "no-macro-cache") orelse
        (K =:= "json") orelse
        (K =:= "assemble")).

%% Find the first active CLI option key incompatible with --expand-macros.
% -spec xac_expand_macros_bad_key(xac_strlist(), xac_opts()) -> any().
xac_expand_macros_bad_key(Ks, Opts) ->
    xac_find_bad_opt_key(Ks, Opts, fun xac_expand_macros_allowed_key_p/1).

%% Validate that --expand-macros is not combined with conflicting flags.
% -spec xac_expand_macros_conflict_err(xac_opts()) -> any().
xac_expand_macros_conflict_err(Opts) ->
    Badk = xac_expand_macros_bad_key(maps:keys(Opts), Opts),
    case (Badk =:= nil orelse Badk =:= []) of
        true -> nil;
        false -> ("--expand-macros cannot be combined with " ++ xac_flag_for_key(Opts, Badk))
    end.

%% Guard --out for --expand-macros/--emit-air against control chars, symlinks, input aliasing, directories, and FIFOs/sockets.
% !caps: (!fs-ro !exec !try)
% -spec xac_validate_expand_out(xac_opts(), any(), string()) -> any().
xac_validate_expand_out(Opts, OutP, Compiler) ->
    case (OutP =:= nil orelse OutP =:= []) of
        true -> nil;
        false -> case ((al_len(OutP) =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(OutP))) of
            true -> ("invalid --out path: " ++ OutP);
            false -> Shit = xac_path_symlink_hit(OutP),
            case (not (Shit =:= nil orelse Shit =:= [])) of
                true -> ("Security error: refusing symlinked --out path: " ++ Shit);
                false -> case al_truthy(xac_build_output_alias_p(Opts, OutP, Compiler)) of
                    true -> "output aliases a compiler input";
                    false -> case al_truthy(begin
                        St = xac_try_stat(OutP),
                        case al_truthy(St) of true -> al_nth(3, St); false -> nil end
                    end) of
                        true -> ("--out path is a directory: " ++ OutP);
                        false -> case ((not (OutP =:= "/dev/null")) andalso
                            al_truthy(begin
                                Lst = xac_try_lstat(OutP),
                                case al_truthy(Lst) of true -> (not ((al_nth(2, Lst) band 61440) =:= 32768)); false -> nil end
                            end)) of
                            true -> ("Security error: refusing non-regular --out path: " ++ OutP);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Handle --expand-macros: bundle imports, run xa-expand-program-source in the compiler, and emit to stdout or --out.
% !caps: (!io !fs !exec !try)
% -spec xac_do_expand_macros(xac_opts(), string(), integer()) -> integer().
xac_do_expand_macros(Opts, SelfDir, T0) ->
    FileP = maps:get("file", Opts, nil),
    ConfErr = xac_expand_macros_conflict_err(Opts),
    case (not (ConfErr =:= nil orelse ConfErr =:= [])) of
        true -> xac_err_opts(Opts, "expand-macros", ConfErr, 1, T0);
        false -> case (FileP =:= nil orelse FileP =:= []) of
            true -> xac_err_opts(Opts, "expand-macros", "--expand-macros requires --file <path>", 1, T0);
            false -> case (not al_truthy(xac_regular_file_p(FileP))) of
                true -> xac_err_opts(Opts, "expand-macros", ("input file not found: " ++ FileP), 1, T0);
                false -> xac_let_tagged(
                    e(xac_err_opts(Opts, "expand-macros", e, 1, T0)),
                    bundled,
                    'work-path',
                    bpair,
                    xac_prepare_bundled_file(Opts, FileP, SelfDir),
                    xac_let_ok_with(
                        e(
                            begin
                                xac_cleanup_bundle(bpair),
                                xac_err_opts(Opts, "expand-macros", e, 1, T0)
                            end
                        ),
                        (compiler(xac_bundle_compiler(Opts, SelfDir, bpair)))(),
                        begin
                            OutP = maps:get("lean-out", Opts, nil),
                            Oerr = xac_validate_expand_out(Opts, OutP, compiler),
                            case (not (Oerr =:= nil orelse Oerr =:= [])) of
                                true ->
                                    xac_cleanup_bundle(bpair),
                                    xac_err_opts(Opts, "expand-macros", Oerr, 1, T0);
                                false ->
                                    Probe = al_try(fun() -> Src = read_file('work-path'),
                            Ctx = case al_truthy(bpair) of
                                true -> al_at(al_car(bpair), 1);
                                false -> case al_truthy(xac_may_have_defmacro_p(Src)) of
                                    true -> xac_macro_context(Opts, compiler);
                                    false -> nil
                                end
                            end,
                            xac_macro_program(al_cons(nil, compiler), Ctx, 'work-path', Src, true) end),
                                    Ex = case (al_at(Probe, 0) =:= ok) of
                                        true -> al_at(Probe, 1);
                                        false -> [1, "", format_sexp(al_at(Probe, 1))]
                                    end,
                                    Rc = al_nth(0, Ex),
                                    Out = al_nth(1, Ex),
                                    Err = al_nth(2, Ex),
                                    Nrc = xac_norm_rc(Rc),
                                    xac_cleanup_bundle(bpair),
                                    case (not (Rc =:= 0)) of
                                        true ->
                                            case al_truthy(maps:get("json", Opts, nil)) of
                                                true -> xac_emit_json_err("expand-macros", xac_pick_err_msg(Out, Err, "macro expansion failed"), Nrc, T0);
                                                false ->
                                                    xac_forward_io(Out, Err),
                                                    Nrc
                                            end;
                                        false ->
                                            OutTxt = case ((al_len(Out) > 0) andalso (not (al_at(Out, -1) =:= 10))) of
                                                true -> (Out ++ "\n");
                                                false -> Out
                                            end,
                                            Wres = case (OutP =:= nil orelse OutP =:= []) of
                                                true -> al_vec([ok, nil]);
                                                false -> al_try(fun() -> write_file(OutP, OutTxt) end)
                                            end,
                                            case (not (al_at(Wres, 0) =:= ok)) of
                                                true -> xac_err_opts(
                                                    Opts,
                                                    "expand-macros",
                                                    ("cannot write --out file " ++ OutP ++ ": " ++ case is_list(al_at(Wres, 1)) of
                                                        true -> al_at(Wres, 1);
                                                        false -> format_sexp(al_at(Wres, 1))
                                                    end),
                                                    1,
                                                    T0
                                                );
                                                false -> case al_truthy(maps:get("json", Opts, nil)) of
                                                    true -> print(
                                                        bytes_concat(
                                                            [
                                                                "{\"ok\":true,\"stage\":\"expand-macros\",\"file\":",
                                                                xac_json_str(xac_orig_label(Opts, "file")),
                                                                case (OutP =:= nil orelse OutP =:= []) of
                                                                    true -> (",\"stdout\":" ++ xac_json_str(Out));
                                                                    false -> (",\"out\":" ++ xac_json_str(OutP))
                                                                end,
                                                                ",\"rc\":0,\"ms\":",
                                                                xac_format_ms((sys_time_ns() - T0)),
                                                                "}"
                                                            ]
                                                        )
                                                    ),
                                                    0;
                                                    false -> case (OutP =:= nil orelse OutP =:= []) of
                                                        true -> xac_forward_io(Out, Err);
                                                        false -> nil
                                                    end,
                                                    0
                                                end
                                            end
                                    end
                            end
                        end
                    )
                )
            end
        end
    end.

%% Whitelist option keys permitted alongside --emit-air / --emit-air-l.
% -spec xac_emit_air_allowed_key_p(string()) -> boolean().
xac_emit_air_allowed_key_p(K) ->
    ((K =:= "lean-out-flag") orelse
        (K =:= "lean-out") orelse
        (K =:= "emit-air") orelse
        (K =:= "emit-air-l") orelse
        (K =:= "no-macro-cache") orelse
        (K =:= "mod-cache") orelse
        (K =:= "file") orelse
        (K =:= "orig-file") orelse
        (K =:= "compiler") orelse
        (K =:= "lib-dir") orelse
        (K =:= "caps") orelse
        (K =:= "shake") orelse
        (K =:= "no-shake") orelse
        (K =:= "o2") orelse
        (K =:= "o1-set") orelse
        (K =:= "strict-types") orelse
        (K =:= "fp-contract") orelse
        (K =:= "json") orelse
        (K =:= "assemble")).

%% Find the first active CLI option key incompatible with --emit-air / --emit-air-l.
% -spec xac_emit_air_bad_key(xac_strlist(), xac_opts()) -> any().
xac_emit_air_bad_key(Ks, Opts) ->
    xac_find_bad_opt_key(Ks, Opts, fun xac_emit_air_allowed_key_p/1).

%% Reject mutually exclusive or unsupported flag combinations with --emit-air / --emit-air-l.
% -spec xac_emit_air_conflict_err(xac_opts()) -> any().
xac_emit_air_conflict_err(Opts) ->
    case (al_truthy(maps:get("emit-air", Opts, nil)) andalso
        al_truthy(maps:get("emit-air-l", Opts, nil))) of
        true -> "--emit-air and --emit-air-l are mutually exclusive";
        false -> case (not al_null(maps:get("manifest", Opts, nil))) of
            true -> "--emit-air/--emit-air-l does not support --aln-manifest (use --file <path>)";
            false -> case al_truthy(xac_has_bad_ctrl_p(maps:get("caps", Opts, nil))) of
                true -> "unsafe control character in --caps";
                false -> Badk = xac_emit_air_bad_key(maps:keys(Opts), Opts),
                case (Badk =:= nil orelse Badk =:= []) of
                    true -> nil;
                    false ->
                        (case al_truthy(maps:get("emit-air-l", Opts, nil)) of
    true -> "--emit-air-l";
    false -> "--emit-air"
end ++ " cannot be combined with " ++ xac_flag_for_key(Opts, Badk))
                end
            end
        end
    end.

%% Serialize caps, shake, and O2 options into the S-expression arg list for AIR text emission.
% -spec xac_emit_air_args_str(xac_opts()) -> string().
xac_emit_air_args_str(Opts) ->
    CapsStr = al_map_get_or(Opts, "caps", "all"),
    ("(" ++ xac_lisp_str(CapsStr) ++ " " ++ case al_truthy(maps:get("shake", Opts, nil)) of
    true -> "t ";
    false -> "nil "
end ++ case al_truthy(maps:get("o2", Opts, nil)) of
    true -> "t)";
    false -> "nil)"
end).

%% Handle --emit-air and --emit-air-l: bundle imports, invoke the compiler's AIR text emitter, and write stdout or --out.
% !caps: (!io !fs !exec !try)
% -spec xac_do_emit_air(xac_opts(), string(), integer()) -> integer().
xac_do_emit_air(Opts, SelfDir, T0) ->
    IsL = maps:get("emit-air-l", Opts, nil),
    Stage = case al_truthy(IsL) of
        true -> "emit-air-l";
        false -> "emit-air"
    end,
    FileP = maps:get("file", Opts, nil),
    ConfErr = xac_emit_air_conflict_err(Opts),
    case (not (ConfErr =:= nil orelse ConfErr =:= [])) of
        true -> xac_err_opts(Opts, Stage, ConfErr, 1, T0);
        false -> case (FileP =:= nil orelse FileP =:= []) of
            true -> xac_err_opts(Opts, Stage, ("--" ++ Stage ++ " requires --file <path>"), 1, T0);
            false -> case (not al_truthy(xac_regular_file_p(FileP))) of
                true -> xac_err_opts(Opts, Stage, ("input file not found: " ++ FileP), 1, T0);
                false -> xac_let_tagged(
                    e(xac_err_opts(Opts, Stage, e, 1, T0)),
                    bundled,
                    'work-path',
                    bpair,
                    xac_prepare_bundled_file(Opts, FileP, SelfDir),
                    xac_let_ok_with(
                        e(
                            begin
                                xac_cleanup_bundle(bpair),
                                xac_err_opts(Opts, Stage, e, 1, T0)
                            end
                        ),
                        (compiler(xac_bundle_compiler(Opts, SelfDir, bpair)))(),
                        begin
                            OutP = maps:get("lean-out", Opts, nil),
                            Oerr = xac_validate_expand_out(Opts, OutP, compiler),
                            case (not (Oerr =:= nil orelse Oerr =:= [])) of
                                true ->
                                    xac_cleanup_bundle(bpair),
                                    xac_err_opts(Opts, Stage, Oerr, 1, T0);
                                false ->
                                    Entry = case al_truthy(IsL) of
                                        true -> "xa-emit-air-l-text";
                                        false -> "xa-emit-air-text"
                                    end,
                                    Cmd0 = [
                                        compiler,
                                        "--call",
                                        Entry,
                                        "--aln-file-arg",
                                        'work-path',
                                        "--args",
                                        xac_emit_air_args_str(Opts),
                                        "--raw"
                                    ],
                                    Cmd1 = case al_truthy(maps:get("strict-types", Opts, nil)) of
                                        true -> (Cmd0 ++ ["--strict-types"]);
                                        false -> Cmd0
                                    end,
                                    Fpc = maps:get("fp-contract", Opts, nil),
                                    Cmd = case (Fpc =:= nil orelse Fpc =:= []) of
                                        true -> Cmd1;
                                        false -> (Cmd1 ++ ["--", ("--fp-contract=" ++ Fpc)])
                                    end,
                                    Ex = sys_exec(Cmd, ""),
                                    Rc = al_nth(0, Ex),
                                    Out = al_nth(1, Ex),
                                    Err = al_nth(2, Ex),
                                    Nrc = xac_norm_rc(Rc),
                                    xac_cleanup_bundle(bpair),
                                    case (not (Rc =:= 0)) of
                                        true ->
                                            case al_truthy(maps:get("json", Opts, nil)) of
                                                true -> xac_emit_json_err(Stage, xac_pick_err_msg(Out, Err, "AIR emission failed"), Nrc, T0);
                                                false ->
                                                    xac_forward_io(Out, Err),
                                                    Nrc
                                            end;
                                        false ->
                                            OutTxt = case ((al_len(Out) > 0) andalso (not (al_at(Out, -1) =:= 10))) of
                                                true -> (Out ++ "\n");
                                                false -> Out
                                            end,
                                            Wres = case (OutP =:= nil orelse OutP =:= []) of
                                                true -> al_vec([ok, nil]);
                                                false -> al_try(fun() -> write_file(OutP, OutTxt) end)
                                            end,
                                            case (not (al_at(Wres, 0) =:= ok)) of
                                                true -> xac_err_opts(
                                                    Opts,
                                                    Stage,
                                                    ("cannot write --out file " ++ OutP ++ ": " ++ case is_list(al_at(Wres, 1)) of
                                                        true -> al_at(Wres, 1);
                                                        false -> format_sexp(al_at(Wres, 1))
                                                    end),
                                                    1,
                                                    T0
                                                );
                                                false -> case al_truthy(maps:get("json", Opts, nil)) of
                                                    true -> print(
                                                        bytes_concat(
                                                            [
                                                                "{\"ok\":true,\"stage\":",
                                                                xac_json_str(Stage),
                                                                ",\"file\":",
                                                                xac_json_str(xac_orig_label(Opts, "file")),
                                                                case (OutP =:= nil orelse OutP =:= []) of
                                                                    true -> (",\"stdout\":" ++ xac_json_str(OutTxt));
                                                                    false -> (",\"out\":" ++ xac_json_str(OutP))
                                                                end,
                                                                ",\"rc\":0,\"ms\":",
                                                                xac_format_ms((sys_time_ns() - T0)),
                                                                "}"
                                                            ]
                                                        )
                                                    ),
                                                    0;
                                                    false -> case (OutP =:= nil orelse OutP =:= []) of
                                                        true -> xac_forward_io(OutTxt, Err);
                                                        false -> nil
                                                    end,
                                                    0
                                                end
                                            end
                                    end
                            end
                        end
                    )
                )
            end
        end
    end.

%% Return the smaller non-negative position of a and b, or -1 when both are negative.
% local
% -spec xac_min_pos(integer(), integer()) -> integer().
xac_min_pos(A, B) ->
    case ((A >= 0) andalso (B >= 0)) of
        true -> case (A < B) of
            true -> A;
            false -> B
        end;
        false -> case (A >= 0) of
            true -> A;
            false -> B
        end
    end.

%% Find earliest index >= start where s[st..st+5] matches ASCII case-insensitive "import",
%% scanning on the rarer 'p'/'P' byte at offset +2 to minimize candidate probes.
% local
% -spec xac_find_import_ci_from(string(), integer(), integer(), integer(), integer()) -> integer().
xac_find_import_ci_from(S, I, Last, PLo, PHi) ->
    P1 = case ((PLo =:= -2) orelse ((PLo >= 0) andalso (PLo < I))) of
        true -> bytes_find_byte(S, I, 112);
        false -> PLo
    end,
    P2 = case ((PHi =:= -2) orelse ((PHi >= 0) andalso (PHi < I))) of
        true -> bytes_find_byte(S, I, 80);
        false -> PHi
    end,
    Hit = xac_min_pos(P1, P2),
    case ((Hit < 0) orelse (Hit > Last)) of
        true -> -1;
        false ->
            St = al_wrap((Hit - 2)),
            case (((bytes_u32_at(S, St) band 3755991007) =:= 1330662729) andalso
                ((bytes_u32_at(S, Hit) band 3755991007) =:= 1414680400)) of
                true -> St;
                false -> xac_find_import_ci_from(S, al_wrap((Hit + 1)), Last, P1, P2)
            end
    end.

%% Return earliest index >= start where case-insensitive "import" occurs in s, or -1.
% local
% -spec xac_find_import_pos(string(), integer(), integer()) -> integer().
xac_find_import_pos(S, Start, N) ->
    case (al_wrap((Start + 6)) > N) of
        true -> -1;
        false -> xac_find_import_ci_from(S, al_wrap((Start + 2)), al_wrap((N - 4)), -2, -2)
    end.

%% Search only at a candidate i/I. Folding bit 5 matches ASCII case pairs without copying the source.
% -spec xac_find_import_case(string(), integer(), integer(), integer()) -> boolean().
xac_find_import_case(S, I, Last, Lead) ->
    P = bytes_find_byte(S, I, Lead),
    case (P >= 0) of
        true ->
            case (P =< Last) of
                true ->
                    case (((bytes_u32_at(S, P) band 3755991007) =:= 1330662729) andalso
                        ((bytes_u32_at(S, al_wrap((P + 2))) band 3755991007) =:= 1414680400)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xac_find_import_case(S, al_wrap((P + 1)), Last, Lead)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Strictly O(n) string-body skipper retaining the next '"' position across non-quote escapes (\n, \\, etc.).
% local
% -spec xac_skip_str_body_q(string(), integer(), integer(), integer()) -> integer().
xac_skip_str_body_q(S, I, N, Q) ->
    case (I >= N) of
        true -> -1;
        false ->
            Q1 = case ((Q =:= -2) orelse ((Q >= 0) andalso (Q < I))) of
                true -> bytes_find_byte(S, I, 34);
                false -> Q
            end,
            case (Q1 < 0) of
                true -> -1;
                false ->
                    Bs = bytes_find_byte(S, I, 92),
                    case ((Bs < 0) orelse (Bs > Q1)) of
                        true -> al_wrap((Q1 + 1));
                        false -> case (al_wrap((Bs + 1)) >= N) of
                            true -> -1;
                            false -> xac_skip_str_body_q(S, al_wrap((Bs + 2)), N, Q1)
                        end
                    end
            end
    end.

%% Advance past a double-quoted string literal body starting at i in O(n) time, returning index after closing '"' or -1 on EOF.
% -spec xac_skip_str_body(string(), integer(), integer()) -> integer().
xac_skip_str_body(S, I, N) ->
    xac_skip_str_body_q(S, I, N, -2).

%% Jump-scan outside strings and ';' comments for '|' or case-insensitive "import" using cached native byte-search cursors.
% local
% -spec xac_scan_code_import_fast(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> boolean().
xac_scan_code_import_fast(S, I, N, Nq, Ns, Nb, Ni) ->
    case (I >= N) of
        true -> nil;
        false ->
            B1 = case ((Nb =:= -2) orelse ((Nb >= 0) andalso (Nb < I))) of
                true -> bytes_find_byte(S, I, 124);
                false -> Nb
            end,
            I1 = case ((Ni =:= -2) orelse ((Ni >= 0) andalso (Ni < I))) of
                true -> xac_find_import_pos(S, I, N);
                false -> Ni
            end,
            Hit = xac_min_pos(B1, I1),
            case (Hit < 0) of
                true -> nil;
                false ->
                    Q1 = case ((Nq =:= -2) orelse ((Nq >= 0) andalso (Nq < I))) of
                        true -> bytes_find_byte(S, I, 34);
                        false -> Nq
                    end,
                    S1 = case ((Ns =:= -2) orelse ((Ns >= 0) andalso (Ns < I))) of
                        true -> bytes_find_byte(S, I, 59);
                        false -> Ns
                    end,
                    Delim = xac_min_pos(Q1, S1),
                    case ((Delim < 0) orelse (Hit < Delim)) of
                        true -> true;
                        false -> case (Delim =:= Q1) of
                            true -> Nxt = xac_skip_str_body(S, al_wrap((Delim + 1)), N),
                            case (Nxt < 0) of
                                true -> true;
                                false -> xac_scan_code_import_fast(S, Nxt, N, -2, S1, B1, I1)
                            end;
                            false -> Nl = bytes_find_byte(S, al_wrap((Delim + 1)), 10),
                            case (Nl < 0) of
                                true -> nil;
                                false -> xac_scan_code_import_fast(S, al_wrap((Nl + 1)), N, Q1, -2, B1, I1)
                            end
                        end
                    end
            end
    end.

%% Return nil when no '|' or case-insensitive "import" occurs outside strings and comments, skipping full AST parse.
% -spec xac_src_may_have_import_code_p(string()) -> boolean().
xac_src_may_have_import_code_p(S) ->
    N = al_len(S),
    St = xac_skip_shebang(S, N),
    xac_scan_code_import_fast(S, St, N, -2, -2, -2, -2).

%% Preserve the conservative reader gate: import text anywhere, bars, or backslashes trigger the full parse.
% -spec xac_may_have_import_p(any()) -> boolean().
xac_may_have_import_p(S) ->
    ((not (S =:= nil orelse S =:= [])) andalso
        ((bytes_find_byte(S, 0, 124) >= 0) orelse
            (bytes_find_byte(S, 0, 92) >= 0) orelse
            (xac_find_import_pos(S, 0, al_len(S)) >= 0))).

%% Check whether a byte is a valid leading character of a dotted module path segment (letter or underscore).
% -spec xac_mod_seg_start_p(integer()) -> boolean().
xac_mod_seg_start_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse ((C >= 97) andalso (C =< 122)) orelse (C =:= 95)).

%% Check whether a byte is valid inside a module path segment (alphanumeric, underscore, or hyphen).
% -spec xac_mod_seg_char_p(integer()) -> boolean().
xac_mod_seg_char_p(C) ->
    case xac_mod_seg_start_p(C) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((C >= 48) andalso (C =< 57)) orelse (C =:= 45))
    end.

%% Validate dot-separated module segments (at most 8 segments, no empty segments, safe identifier charset).
% -spec xac_valid_mod_name_loop(string(), integer(), integer(), integer(), integer()) -> boolean().
xac_valid_mod_name_loop(S, I, N, SegLen, SegCnt) ->
    case (I >= N) of
        true -> ((SegLen > 0) andalso (SegCnt =< 8));
        false ->
            C = al_at(S, I),
            case (C =:= 46) of
                true -> case ((SegLen =:= 0) orelse (SegCnt >= 8)) of
                    true -> nil;
                    false -> xac_valid_mod_name_loop(S, al_wrap((I + 1)), N, 0, al_wrap((SegCnt + 1)))
                end;
                false -> case (SegLen =:= 0) of
                    true -> case al_truthy(xac_mod_seg_start_p(C)) of
                        true -> xac_valid_mod_name_loop(S, al_wrap((I + 1)), N, 1, SegCnt);
                        false -> nil
                    end;
                    false -> case al_truthy(xac_mod_seg_char_p(C)) of
                        true -> xac_valid_mod_name_loop(S, al_wrap((I + 1)), N, al_wrap((SegLen + 1)), SegCnt);
                        false -> nil
                    end
                end
            end
    end.

%% Enforce module name syntax (1..64 bytes, safe dotted segments) to block path traversal in (import ...).
% -spec xac_valid_mod_name_p(any()) -> boolean().
xac_valid_mod_name_p(Name) ->
    case ((Name =:= nil orelse Name =:= []) orelse (not is_list(Name))) of
        true -> nil;
        false ->
            N = al_len(Name),
            case ((N =:= 0) orelse (N > 64)) of
                true -> nil;
                false -> xac_valid_mod_name_loop(Name, 0, N, 0, 1)
            end
    end.

%% Tail-recursively split a validated dotted module name on '.' into path segments.
% -spec xac_split_mod_segs_loop(string(), integer(), integer(), integer(), xac_strlist()) -> xac_strlist().
xac_split_mod_segs_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true -> lists:reverse(al_cons(al_sub(S, Start, N), Acc));
        false -> case (al_at(S, I) =:= 46) of
            true -> xac_split_mod_segs_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(al_sub(S, Start, I), Acc));
            false -> xac_split_mod_segs_loop(S, al_wrap((I + 1)), N, Start, Acc)
        end
    end.

%% Split a module name like 'a.b.c' into relative directory/file segments.
% -spec xac_split_mod_segs(string()) -> xac_strlist().
xac_split_mod_segs(Name) ->
    xac_split_mod_segs_loop(Name, 0, al_len(Name), 0, nil).

%% Test via sys-lstat whether a path (with trailing slashes stripped) is itself a symbolic link.
% !caps: (!fs-ro !try)
% -spec xac_symlink_p(any()) -> boolean().
xac_symlink_p(Path) ->
    case ((Path =:= nil orelse Path =:= []) orelse
        (al_len(Path) =:= 0) orelse
        al_truthy(xac_has_bad_path_ctrl_p(Path))) of
        true -> nil;
        false -> xac_lstat_symlink_p(xac_strip_trailing_slashes(Path))
    end.

%% Check via sys-stat that a path exists and is a directory.
% !caps: (!fs-ro !try)
% -spec xac_dir_p(string()) -> boolean().
xac_dir_p(P) ->
    St = xac_try_stat(P),
    ((not (St =:= nil orelse St =:= [])) andalso (not al_null(al_nth(3, St)))).

%% Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match.
% -spec xac_proc_env_find_loop(string(), integer(), integer(), string(), integer()) -> any().
xac_proc_env_find_loop(Buf, Pos, N, Name, Nlen) ->
    case (Pos >= N) of
        true -> nil;
        false ->
            Nul = bytes_find_byte(Buf, Pos, 0),
            End = case (Nul < 0) of
                true -> N;
                false -> Nul
            end,
            Elen = al_wrap((End - Pos)),
            case ((Elen > Nlen) andalso
                (al_at(Buf, al_wrap((Pos + Nlen))) =:= 61) andalso
                al_truthy(xac_match_at_loop(Buf, Pos, Name, 0, Nlen))) of
                true -> al_cons(true, al_sub(Buf, al_wrap((Pos + al_wrap((Nlen + 1)))), End));
                false -> xac_proc_env_find_loop(Buf, al_wrap((End + 1)), N, Name, Nlen)
            end
    end.

%% Read /proc/self/environ once into a reusable buffer (or nil when procfs is absent).
% local
% !caps: (!fs-ro !try)
% -spec xac_read_proc_env() -> any().
xac_read_proc_env() ->
    Pr = al_try(fun() -> read_file("/proc/self/environ") end),
    case (al_at(Pr, 0) =:= ok) of
        true -> al_at(Pr, 1);
        false -> nil
    end.

%% Look up an environment variable in a pre-read /proc/self/environ buffer, falling back to xac-getenv when nil.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_env_in_buf(any(), string()) -> any().
xac_env_in_buf(Buf, Name) ->
    case is_list(Buf) of
        true ->
            Hit = xac_proc_env_find_loop(Buf, 0, al_len(Buf), Name, al_len(Name)),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false -> al_cdr(Hit)
            end;
        false -> xac_getenv(Name)
    end.

%% Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent.
% !caps: (!fs-ro !exec !try)
% -spec xac_getenv(string()) -> any().
xac_getenv(Name) ->
    Pr = al_try(fun() -> read_file("/proc/self/environ") end),
    case (al_at(Pr, 0) =:= ok) of
        true ->
            Buf = al_at(Pr, 1),
            Hit = xac_proc_env_find_loop(Buf, 0, al_len(Buf), Name, al_len(Name)),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false -> al_cdr(Hit)
            end;
        false ->
            ShCmd = "case \"$1\" in ''|[!A-Za-z_]*|*[!A-Za-z0-9_]*) exit 2;; esac; eval \"if [ \\\"\\${$1+x}\\\" = x ]; then printf '%s' \\\"\\$$1\\\"; exit 0; else exit 1; fi\"",
            Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Name], ""),
            case (al_nth(0, Ex) =:= 0) of
                true -> al_nth(1, Ex);
                false -> nil
            end
    end.

%% Check whether a segment list contains "." or ".." traversal components.
% -spec xac_has_dot_seg_p(xac_strlist()) -> boolean().
xac_has_dot_seg_p(Segs) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> nil;
        false -> case ((al_car(Segs) =:= ".") orelse (al_car(Segs) =:= "..")) of
            true -> true;
            false -> xac_has_dot_seg_p(al_cdr(Segs))
        end
    end.

%% Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else sys-getcwd) or nil on error.
% !caps: (!fs-ro !exec !try)
% -spec xac_logical_cwd() -> any().
xac_logical_cwd() ->
    Phys = xac_current_dir(),
    case (Phys =:= nil orelse Phys =:= []) of
        true -> nil;
        false ->
            PwdRaw = xac_getenv("PWD"),
            case ((not (PwdRaw =:= nil orelse PwdRaw =:= [])) andalso
                al_truthy(xac_abs_path_p(PwdRaw)) andalso
                (not al_truthy(xac_has_bad_ctrl_p(PwdRaw)))) of
                true ->
                    PwdClean = xac_strip_trailing_slashes(PwdRaw),
                    case ((not al_truthy(xac_has_dot_seg_p(xac_split_path_segs(PwdClean)))) andalso
                        al_truthy(xac_dir_p(PwdClean)) andalso
                        (xac_realpath(PwdClean) =:= Phys)) of
                        true -> PwdClean;
                        false -> Phys
                    end;
                false -> Phys
            end
    end.

%% Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it.
% !caps: (!fs-ro !try)
% -spec xac_walk_abs_symlink_stack(xac_strlist(), xac_strlist()) -> any().
xac_walk_abs_symlink_stack(Segs, Stk) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> nil;
        false ->
            Seg = al_car(Segs),
            Rem = al_cdr(Segs),
            case ((Seg =:= "") orelse (Seg =:= ".")) of
                true -> xac_walk_abs_symlink_stack(Rem, Stk);
                false -> case (Seg =:= "..") of
                    true -> xac_walk_abs_symlink_stack(
                        Rem,
                        case (Stk =:= nil orelse Stk =:= []) of
                            true -> nil;
                            false -> al_cdr(Stk)
                        end
                    );
                    false -> NextP = case (Stk =:= nil orelse Stk =:= []) of
                        true -> ("/" ++ Seg);
                        false -> (al_car(Stk) ++ "/" ++ Seg)
                    end,
                    case al_truthy(xac_lstat_symlink_p(NextP)) of
                        true ->
                            Os = case (Stk =:= nil orelse Stk =:= []) of
                                true -> xac_apple_os_symlink_target(NextP);
                                false -> nil
                            end,
                            case (Os =:= nil orelse Os =:= []) of
                                true -> NextP;
                                false -> xac_walk_abs_symlink_stack(Rem, [Os, "/private"])
                            end;
                        false -> xac_walk_abs_symlink_stack(Rem, al_cons(NextP, Stk))
                    end
                end
            end
    end.

%% Incrementally walk a relative path's segments with a normalized stack (preserving leading '..'), lstat-checking every pushed component before '..' can pop it.
% !caps: (!fs-ro !try)
% -spec xac_walk_rel_symlink_stack(xac_strlist(), any()) -> any().
xac_walk_rel_symlink_stack(Segs, Stk) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> nil;
        false ->
            Seg = al_car(Segs),
            Rem = al_cdr(Segs),
            case ((Seg =:= "") orelse (Seg =:= ".")) of
                true -> xac_walk_rel_symlink_stack(Rem, Stk);
                false -> case (Seg =:= "..") of
                    true -> case ((not (Stk =:= nil orelse Stk =:= [])) andalso (not (al_car(al_car(Stk)) =:= ".."))) of
                        true -> xac_walk_rel_symlink_stack(Rem, al_cdr(Stk));
                        false ->
                            NextP = case (Stk =:= nil orelse Stk =:= []) of
                                true -> "..";
                                false -> (al_cdr(al_car(Stk)) ++ "/..")
                            end,
                            xac_walk_rel_symlink_stack(Rem, al_cons(al_cons("..", NextP), Stk))
                    end;
                    false -> NextP_1 = case (Stk =:= nil orelse Stk =:= []) of
                        true -> Seg;
                        false -> (al_cdr(al_car(Stk)) ++ "/" ++ Seg)
                    end,
                    case al_truthy(xac_lstat_symlink_p(NextP_1)) of
                        true -> NextP_1;
                        false -> xac_walk_rel_symlink_stack(Rem, al_cons(al_cons(Seg, NextP_1), Stk))
                    end
                end
            end
    end.

%% Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot evade symlink guards.
% !caps: (!fs-ro !try)
% -spec xac_check_abs_symlink_hit(string()) -> any().
xac_check_abs_symlink_hit(AbsPath) ->
    xac_walk_abs_symlink_stack(xac_split_path_segs(AbsPath), nil).

%% Check every incrementally-pushed prefix of a relative path without prepending $PWD.
% !caps: (!fs-ro !try)
% -spec xac_check_rel_symlink_hit(string()) -> any().
xac_check_rel_symlink_hit(RelPath) ->
    xac_walk_rel_symlink_stack(xac_split_path_segs(RelPath), nil).

%% Walk prefix components of a read-only module or --lib-dir path via sys-lstat without prepending $PWD for relative paths.
% !caps: (!fs-ro !try)
% -spec xac_mod_path_symlink_hit(any()) -> any().
xac_mod_path_symlink_hit(Path) ->
    case ((Path =:= nil orelse Path =:= []) orelse (al_len(Path) =:= 0)) of
        true -> nil;
        false -> case al_truthy(xac_has_bad_path_ctrl_p(Path)) of
            true -> Path;
            false -> P = xac_strip_trailing_slashes(Path),
            case al_truthy(xac_abs_path_p(P)) of
                true -> xac_check_abs_symlink_hit(P);
                false -> xac_check_rel_symlink_hit(P)
            end
        end
    end.

%% Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat, optionally permitting legal POSIX tab/LF/CR bytes.
% !caps: (!fs-ro !exec !try)
% -spec xac_path_symlink_hit_ex(any(), boolean()) -> any().
xac_path_symlink_hit_ex(Path, AllowWsCtrl) ->
    case ((Path =:= nil orelse Path =:= []) orelse (al_len(Path) =:= 0)) of
        true -> nil;
        false -> case al_truthy(case al_truthy(AllowWsCtrl) of
            true -> xac_has_bad_ctrl_p(Path);
            false -> xac_has_bad_path_ctrl_p(Path)
        end) of
            true -> Path;
            false -> P = xac_strip_trailing_slashes(Path),
            case al_truthy(xac_abs_path_p(P)) of
                true -> xac_check_abs_symlink_hit(P);
                false ->
                    Lcwd = xac_logical_cwd(),
                    case (Lcwd =:= nil orelse Lcwd =:= []) of
                        true -> Path;
                        false -> xac_check_abs_symlink_hit(xac_path_join(Lcwd, P))
                    end
            end
        end
    end.

%% Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat.
% !caps: (!fs-ro !exec !try)
% -spec xac_path_symlink_hit(any()) -> any().
xac_path_symlink_hit(Path) ->
    xac_path_symlink_hit_ex(Path, nil).

%% Validate that --lib-dir has no control chars, contains no symlinks along its path, and is an existing directory.
% !caps: (!fs-ro !try)
% -spec xac_validate_lib_dir(xac_opts()) -> any().
xac_validate_lib_dir(Opts) ->
    Ld = maps:get("lib-dir", Opts, nil),
    case (Ld =:= nil orelse Ld =:= []) of
        true -> nil;
        false -> case ((al_len(Ld) =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(Ld))) of
            true -> ("--lib-dir is invalid: " ++ Ld);
            false -> Shit = xac_mod_path_symlink_hit(Ld),
            case (not (Shit =:= nil orelse Shit =:= [])) of
                true -> ("Security error: refusing symlinked --lib-dir path: " ++ Shit);
                false ->
                    St = xac_try_stat(Ld),
                    case ((St =:= nil orelse St =:= []) orelse al_null(al_nth(3, St))) of
                        true -> ("--lib-dir is not an existing directory: " ++ Ld);
                        false -> nil
                    end
            end
        end
    end.

%% Walk module segments under a verified root via sys-lstat, refusing symlinks and non-regular leaf files.
% !caps: (!fs-ro !try)
% -spec xac_probe_mod_segs_loop(string(), xac_strlist()) -> xac_tagged(any()).
xac_probe_mod_segs_loop(Cur, Segs) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> [missing];
        false ->
            LastP = al_null(al_cdr(Segs)),
            Seg = case al_truthy(LastP) of
                true -> (al_car(Segs) ++ ".aln");
                false -> al_car(Segs)
            end,
            NextP = case (al_at(Cur, -1) =:= 47) of
                true -> (Cur ++ Seg);
                false -> (Cur ++ "/" ++ Seg)
            end,
            St = xac_try_lstat(NextP),
            case (St =:= nil orelse St =:= []) of
                true -> [missing];
                false -> case ((al_nth(2, St) band 61440) =:= 40960) of
                    true -> al_cons(sec, ("Security error: refusing symlinked module path: " ++ NextP));
                    false -> case al_truthy(LastP) of
                        true -> case ((al_nth(2, St) band 61440) =:= 32768) of
                            true -> al_cons(ok, NextP);
                            false -> al_cons(sec, ("Security error: module path is not a regular file: " ++ NextP))
                        end;
                        false -> case al_null(al_nth(3, St)) of
                            true -> [missing];
                            false -> xac_probe_mod_segs_loop(NextP, al_cdr(Segs))
                        end
                    end
                end
            end
    end.

%% Pre-validate a module search root once (control chars, symlink-free prefix, and directory check) for repeated DFS lookups.
% local
% !caps: (!fs-ro !try)
% -spec xac_prep_mod_root(any()) -> xac_tagged(any()).
xac_prep_mod_root(Root) ->
    case ((Root =:= nil orelse Root =:= []) orelse (al_len(Root) =:= 0)) of
        true -> [missing];
        false -> case al_truthy(xac_has_bad_path_ctrl_p(Root)) of
            true -> al_cons(sec, ("Security error: invalid search root: " ++ Root));
            false -> R = xac_strip_trailing_slashes(Root),
            case (al_len(R) =:= 0) of
                true -> [missing];
                false ->
                    Shit = xac_mod_path_symlink_hit(R),
                    case (not (Shit =:= nil orelse Shit =:= [])) of
                        true -> al_cons(sec, ("Security error: refusing symlinked module path: " ++ Shit));
                        false ->
                            Rst = xac_try_lstat(R),
                            case ((Rst =:= nil orelse Rst =:= []) orelse al_null(al_nth(3, Rst))) of
                                true -> [missing];
                                false -> al_cons(ok, R)
                            end
                    end
            end
        end
    end.

%% Probe a module under an already-validated search root descriptor without repeating ancestor lstat walks.
% local
% !caps: (!fs-ro !try)
% -spec xac_probe_prepped_root(xac_tagged(any()), xac_strlist()) -> xac_tagged(any()).
xac_probe_prepped_root(Prep, Segs) ->
    case (al_car(Prep) =:= ok) of
        true -> xac_probe_mod_segs_loop(al_cdr(Prep), Segs);
        false -> Prep
    end.

%% Locate an imported module file using pre-validated entry-dir and lib-dir descriptors.
% local
% !caps: (!fs-ro !try)
% -spec xac_find_mod_file_prepped(string(), xac_tagged(any()), xac_tagged(any()), string(), any()) -> xac_tagged(string()).
xac_find_mod_file_prepped(ModName, EntryR, LibR, EntryDir, LibDir) ->
    case (not al_truthy(xac_valid_mod_name_p(ModName))) of
        true -> al_cons(err, ("Security error: invalid module name: " ++ ModName));
        false ->
            Segs = xac_split_mod_segs(ModName),
            R1 = xac_probe_prepped_root(EntryR, Segs),
            case (al_car(R1) =:= ok) of
                true -> R1;
                false -> case (al_car(R1) =:= sec) of
                    true -> al_cons(err, al_cdr(R1));
                    false -> case (not (LibDir =:= nil orelse LibDir =:= [])) of
                        true -> R2 = xac_probe_prepped_root(LibR, Segs),
                        case (al_car(R2) =:= ok) of
                            true -> R2;
                            false -> case (al_car(R2) =:= sec) of
                                true -> al_cons(err, al_cdr(R2));
                                false -> al_cons(err, ("Module error: module '" ++ ModName ++ "' not found in " ++ EntryDir ++ " or " ++ LibDir))
                            end
                        end;
                        false -> al_cons(err, ("Module error: module '" ++ ModName ++ "' not found in " ++ EntryDir))
                    end
                end
            end
    end.

%% Safely resolve a module under a trusted root via native sys-lstat, refusing symlinks at any ancestor or leaf and requiring a regular file.
% !caps: (!fs-ro !try)
% -spec xac_probe_mod_in_root(string(), xac_strlist()) -> xac_tagged(any()).
xac_probe_mod_in_root(Root, Segs) ->
    xac_probe_prepped_root(xac_prep_mod_root(Root), Segs).

%% Locate an imported module file by probing the entry directory first and optional --lib-dir second.
% !caps: (!fs-ro !try)
% -spec xac_find_mod_file(string(), string(), any()) -> xac_tagged(string()).
xac_find_mod_file(ModName, EntryDir, LibDir) ->
    xac_find_mod_file_prepped(
        ModName,
        xac_prep_mod_root(EntryDir),
        xac_prep_mod_root(LibDir),
        EntryDir,
        LibDir
    ).

%% Format a non-symbol (import ...) argument for security error reporting.
% -spec xac_format_bad_mod_arg(any()) -> string().
xac_format_bad_mod_arg(Arg) ->
    case is_list(Arg) of
        true -> Arg;
        false -> case (Arg =:= nil orelse Arg =:= []) of
            true -> "nil";
            false -> case (Arg =:= true) of
                true -> "t";
                false -> case is_atom(Arg) of
                    true -> al_str(Arg);
                    false -> format_sexp(Arg)
                end
            end
        end
    end.

%% Validate one (import <sym>) form against module naming rules and self-import cycles, deduplicating seen imports.
% -spec xac_check_import_form({any(), any()}, any(), xac_strset(), xac_strlist()) -> xac_result(any()).
xac_check_import_form(Form, CurMod, SeenImps, ImpsRev) ->
    case (not al_pairp(al_cdr(Form))) of
        true -> al_cons(nil, "Security error: invalid module name: ");
        false ->
            Arg = al_car(al_cdr(Form)),
            case (not is_atom(Arg)) of
                true -> al_cons(nil, ("Security error: invalid module name: " ++ xac_format_bad_mod_arg(Arg)));
                false ->
                    Nm = al_str(Arg),
                    case (not al_truthy(xac_valid_mod_name_p(Nm))) of
                        true -> al_cons(nil, ("Security error: invalid module name: " ++ Nm));
                        false -> case ((not (CurMod =:= nil orelse CurMod =:= [])) andalso (Nm =:= CurMod)) of
                            true -> al_cons(nil, ("Module error: circular import detected: " ++ CurMod ++ " -> " ++ CurMod));
                            false -> case maps:is_key(Nm, SeenImps) of
                                true -> [true | al_cons(SeenImps, ImpsRev)];
                                false -> [true | [al_put(SeenImps, Nm, true) | al_cons(Nm, ImpsRev)]]
                            end
                        end
                    end
            end
    end.

%% Scan direct child forms inside a (module ...) block to collect and validate its (import ...) declarations.
% -spec xac_scan_mod_children(any(), any(), xac_strset(), xac_strlist()) -> xac_result(any()).
xac_scan_mod_children(Forms, CurMod, SeenImps, ImpsRev) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> [true | al_cons(SeenImps, ImpsRev)];
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= import)) of
                true ->
                    xac_let_ok(
                        (ir(xac_check_import_form(F, CurMod, SeenImps, ImpsRev)))(),
                        xac_scan_mod_children(al_cdr(Forms), CurMod, al_car(ir), al_cdr(ir))
                    );
                false -> xac_scan_mod_children(al_cdr(Forms), CurMod, SeenImps, ImpsRev)
            end
    end.

%% Walk top-level forms of a file to collect inline (module ...) names and deduplicated (import ...) dependencies.
% -spec xac_scan_ast_mods_loop(any(), xac_strset(), xac_strset(), xac_strlist()) -> xac_result(any()).
xac_scan_ast_mods_loop(Forms, Inlines, SeenImps, ImpsRev) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(true, al_vec([Inlines, lists:reverse(ImpsRev)]));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= module)) of
                true -> Mname = case (al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                    true -> al_str(al_car(al_cdr(F)));
                    false -> nil
                end,
                In2 = case (not (Mname =:= nil orelse Mname =:= [])) of
                    true -> al_put(Inlines, Mname, true);
                    false -> Inlines
                end,
                xac_let_ok(
                    (cr(
                        case al_pairp(al_cdr(F)) of
                            true -> xac_scan_mod_children(al_cdr(al_cdr(F)), Mname, SeenImps, ImpsRev);
                            false -> [true | al_cons(SeenImps, ImpsRev)]
                        end
                    ))(),
                    xac_scan_ast_mods_loop(al_cdr(Forms), In2, al_car(cr), al_cdr(cr))
                );
                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= import)) of
                    true -> xac_let_ok(
                        (ir(xac_check_import_form(F, nil, SeenImps, ImpsRev)))(),
                        xac_scan_ast_mods_loop(al_cdr(Forms), Inlines, al_car(ir), al_cdr(ir))
                    );
                    false -> xac_scan_ast_mods_loop(al_cdr(Forms), Inlines, SeenImps, ImpsRev)
                end
            end
    end.

%% Scan a parsed file's top-level forms for inline module declarations and imported module names.
% -spec xac_scan_ast_mods_imports(any()) -> xac_result(any()).
xac_scan_ast_mods_imports(Forms) ->
    xac_scan_ast_mods_loop(Forms, #{}, #{}, nil).

%% Filter out inline-defined modules from an import list, retaining only external file dependencies.
% -spec xac_filter_ext_imports_loop(xac_strlist(), xac_strset(), xac_strlist()) -> xac_strlist().
xac_filter_ext_imports_loop(Imps, Inlines, Acc) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(Imps),
            case maps:is_key(M, Inlines) of
                true -> xac_filter_ext_imports_loop(al_cdr(Imps), Inlines, Acc);
                false -> xac_filter_ext_imports_loop(al_cdr(Imps), Inlines, al_cons(M, Acc))
            end
    end.

%% Format a circular (import ...) chain from the active DFS stack for module error diagnostics.
% -spec xac_format_cycle_loop(xac_strlist(), string(), xac_strlist()) -> string().
xac_format_cycle_loop(Active, Target, Acc) ->
    case (Active =:= nil orelse Active =:= []) of
        true -> string_join(al_cons(Target, Acc), " -> ");
        false ->
            M = al_car(Active),
            case (M =:= Target) of
                true -> string_join(al_cons(M, Acc), " -> ");
                false -> xac_format_cycle_loop(al_cdr(Active), Target, al_cons(M, Acc))
            end
    end.

%% Push pending ('visit mod depth) frames onto the explicit iterative DFS stack.
% -spec xac_push_visit_frames(xac_strlist(), integer(), list(any())) -> list(any()).
xac_push_visit_frames(Imps, Depth, Stack) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> Stack;
        false -> xac_push_visit_frames(al_cdr(Imps), Depth, al_cons([visit, al_car(Imps), Depth], Stack))
    end.

%% Return true when `--mod-cache` is not disabled by global or script cache bypass env vars in `eb`.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_mc_enabled_buf_p(any()) -> boolean().
xac_mc_enabled_buf_p(Eb) ->
    ((not (xac_env_in_buf(Eb, "NO_CACHE") =:= "1")) andalso
        (not (xac_env_in_buf(Eb, "ALIEN_NO_MOD_CACHE") =:= "1")) andalso
        (not (xac_env_in_buf(Eb, "ALIEN_NO_DERIVED_CACHE") =:= "1")) andalso
        (not (xac_env_in_buf(Eb, "ALIEN_SCRIPT_NO_CACHE") =:= "1"))).

%% Return true when `--mod-cache` is not disabled by global or script cache bypass env vars.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_mc_enabled_p() -> boolean().
xac_mc_enabled_p() ->
    xac_mc_enabled_buf_p(xac_read_proc_env()).

%% Build private user-owned candidate roots for bare `--mod-cache` (never falling back to world-shared `/tmp`).
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_mc_default_roots() -> list(any()).
xac_mc_default_roots() ->
    Direct = xac_macro_cache_env("ALIEN_MOD_CACHE"),
    case al_truthy(Direct) of
        true ->
            case al_truthy(xac_abs_path_p(Direct)) of
                true -> [[Direct]];
                false -> nil
            end;
        false ->
            Derived = xac_macro_cache_env("ALIEN_DERIVED_CACHE"),
            case al_truthy(Derived) of
                true ->
                    case al_truthy(xac_abs_path_p(Derived)) of
                        true -> [al_cons(xac_path_join(Derived, "modcache"), true)];
                        false -> nil
                    end;
                false ->
                    Xdg = xac_macro_cache_env("XDG_CACHE_HOME"),
                    case al_truthy(xac_abs_path_p(Xdg)) of
                        true -> [[xac_path_join(Xdg, "alien-modcache")]];
                        false ->
                            Home = xac_macro_cache_env("HOME"),
                            Rt = xac_macro_cache_env("XDG_RUNTIME_DIR"),
                            C2 = case al_truthy(xac_abs_path_p(Rt)) of
                                true -> [[xac_path_join(Rt, "alien-modcache")]];
                                false -> nil
                            end,
                            case al_truthy(xac_abs_path_p(Home)) of
                                true -> [al_cons(xac_path_join(Home, ".cache/alien-modcache"), true) | al_cons([xac_path_join(Home, ".alien-modcache")], C2)];
                                false -> C2
                            end
                    end
            end
    end.

%% Filter out `.` segments while rejecting `..` segments; returns `(cons t segs)` or `(cons nil nil)`.
% local
% -spec xac_mc_clean_segs(xac_strlist(), xac_strlist()) -> {boolean(), any()}.
xac_mc_clean_segs(Segs, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (al_car(Segs) =:= ".") of
            true -> xac_mc_clean_segs(al_cdr(Segs), Acc);
            false -> case (al_car(Segs) =:= "..") of
                true -> [nil];
                false -> xac_mc_clean_segs(al_cdr(Segs), al_cons(al_car(Segs), Acc))
            end
        end
    end.

%% Normalize an explicit `--mod-cache` directory to a clean absolute path (resolving relative paths against CWD).
% local
% !caps: (!fs-ro !try)
% -spec xac_mc_norm_abs(string()) -> any().
xac_mc_norm_abs(Raw) ->
    case ((al_len(Raw) =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(Raw))) of
        true -> nil;
        false ->
            Abs = case al_truthy(xac_abs_path_p(Raw)) of
                true -> Raw;
                false ->
                    Cr = al_try(fun() -> sys_getcwd() end),
                    case ((al_at(Cr, 0) =:= ok) andalso
                        is_list(al_at(Cr, 1)) andalso
                        al_truthy(xac_abs_path_p(al_at(Cr, 1)))) of
                        true -> xac_path_join(al_at(Cr, 1), Raw);
                        false -> nil
                    end
            end,
            Segs = case is_list(Abs) of
                true -> xac_split_path_segs(Abs);
                false -> nil
            end,
            Cln = case (is_list(Segs) andalso Segs =/= []) of
                true -> xac_mc_clean_segs(Segs, nil);
                false -> [nil]
            end,
            case (al_truthy(al_car(Cln)) andalso al_pairp(al_cdr(Cln))) of
                true -> al_cons(("/" ++ string_join(al_cdr(Cln), "/")), al_cdr(Cln));
                false -> nil
            end
    end.

%% Resolve and strictly validate the `--mod-cache` directory via mode-0700 non-symlink DAC checks using one env read.
%% Returns `('ok . abs-dir)`, `('off . nil)` when disabled/unavailable, or `('err . msg)` on unsafe explicit `--mod-cache`.
% !caps: (!fs !exec !try)
% -spec xac_mc_resolve_dir_checked(xac_opts()) -> xac_tagged(any()).
xac_mc_resolve_dir_checked(Opts) ->
    OptV = maps:get("mod-cache", Opts, nil),
    Eb = xac_read_proc_env(),
    case (not is_list(OptV)) of
        true -> EnvV = xac_env_in_buf(Eb, "ALIEN_MOD_CACHE"),
        case ((EnvV =:= nil orelse EnvV =:= []) orelse
            (al_len(EnvV) =:= 0) orelse
            (not al_truthy(xac_abs_path_p(EnvV))) orelse
            (not al_truthy(xac_mc_enabled_buf_p(Eb)))) of
            true -> [off];
            false ->
                Ready = case al_truthy(xac_macro_cache_dac_p()) of
                    true -> xac_macro_try_roots([[EnvV]]);
                    false -> nil
                end,
                case is_list(Ready) of
                    true -> al_cons(ok, Ready);
                    false -> [off]
                end
        end;
        false -> case (not al_truthy(xac_mc_enabled_buf_p(Eb))) of
            true -> [off];
            false -> case (al_len(OptV) > 0) of
                true -> case (not al_truthy(al_car(xac_mc_clean_segs(xac_split_path_segs(OptV), nil)))) of
                    true -> al_cons(err, ("unsafe --mod-cache directory: " ++ OptV ++ " (--mod-cache path must not contain '..')"));
                    false ->
                        Norm = case al_truthy(xac_macro_cache_dac_p()) of
                            true -> xac_mc_norm_abs(OptV);
                            false -> nil
                        end,
                        case (Norm =:= nil orelse Norm =:= []) of
                            true -> al_cons(err, ("unsafe --mod-cache directory: " ++ OptV ++ " (must be a private mode-0700 non-symlink directory)"));
                            false ->
                                Ready_1 = xac_macro_ensure_dir(al_car(Norm), al_cdr(Norm), nil),
                                case is_list(Ready_1) of
                                    true -> al_cons(ok, Ready_1);
                                    false -> al_cons(err, ("unsafe --mod-cache directory: " ++ OptV ++ " (must be a private mode-0700 non-symlink directory)"))
                                end
                        end
                end;
                false -> Ready_2 = case al_truthy(xac_macro_cache_dac_p()) of
                    true -> xac_macro_try_roots(xac_mc_default_roots());
                    false -> nil
                end,
                case is_list(Ready_2) of
                    true -> al_cons(ok, Ready_2);
                    false -> [off]
                end
            end
        end
    end.

%% Compute verified SHA-256 fingerprints for both compiler and CLI self-exe in ONE batched `/usr/bin/stat` call.
%% Returns `(vec comp-rec self-fp)` where `comp-rec` is `#(comp-real comp-st comp-fp)` or nil.
% !caps: (!fs !exec !try)
% -spec xac_mc_dual_fps(string(), any()) -> list(any()).
xac_mc_dual_fps(McDir, Compiler) ->
    Cpath = case (is_list(Compiler) andalso (al_len(Compiler) > 0)) of
        true -> xac_realpath(Compiler);
        false -> nil
    end,
    Spath = xac_mc_self_exe_path(nil),
    Cst = case is_list(Cpath) of
        true -> xac_try_stat(Cpath);
        false -> nil
    end,
    Sst = case is_list(Spath) of
        true -> xac_try_stat(Spath);
        false -> nil
    end,
    CBig = case al_truthy(xac_stat_regular_p(Cst)) of true -> (al_car(Cst) > 262144); false -> nil end,
    SBig = case al_truthy(xac_stat_regular_p(Sst)) of true -> (al_car(Sst) > 262144); false -> nil end,
    Fps = case (al_truthy(CBig) andalso al_truthy(SBig)) of
        true -> xac_macro_stat_fps([Cpath, Spath]);
        false -> case al_truthy(CBig) of
            true -> xac_macro_stat_fps([Cpath]);
            false -> case al_truthy(SBig) of
                true -> xac_macro_stat_fps([Spath]);
                false -> nil
            end
        end
    end,
    Csfp = case (al_truthy(CBig) andalso (is_list(Fps) andalso Fps =/= [])) of
        true -> al_car(Fps);
        false -> nil
    end,
    Ssfp = case (al_truthy(CBig) andalso
        al_truthy(SBig) andalso
        (is_list(Fps) andalso Fps =/= []) andalso
        al_pairp(al_cdr(Fps))) of
        true -> al_car(al_cdr(Fps));
        false -> case ((not al_truthy(CBig)) andalso al_truthy(SBig) andalso (is_list(Fps) andalso Fps =/= [])) of
            true -> al_car(Fps);
            false -> nil
        end
    end,
    Cdig = case al_truthy(xac_stat_regular_p(Cst)) of
        true -> xac_macro_compiler_digest_fp(McDir, Cpath, al_car(Cst), Csfp);
        false -> nil
    end,
    Sdig = case al_truthy(xac_stat_regular_p(Sst)) of
        true -> xac_macro_compiler_digest_fp(McDir, Spath, al_car(Sst), Ssfp);
        false -> nil
    end,
    Crec = case (is_list(Cdig) andalso (al_len(Cdig) =:= 64) andalso (Cst =:= xac_try_stat(Cpath))) of
        true -> al_vec([Cpath, Cst, Cdig]);
        false -> nil
    end,
    Sfp = case (is_list(Sdig) andalso (al_len(Sdig) =:= 64) andalso (Sst =:= xac_try_stat(Spath))) of
        true -> Sdig;
        false -> nil
    end,
    al_vec([Crec, Sfp]).

%% Compute a verified compiler binary SHA-256 fingerprint cached inside `mc-dir`, failing closed (nil) on any error.
% !caps: (!fs !exec !try)
% -spec xac_mc_comp_fp(string(), any()) -> any().
xac_mc_comp_fp(McDir, Compiler) ->
    case (not (is_list(Compiler) andalso (al_len(Compiler) > 0))) of
        true -> nil;
        false ->
            Path = xac_realpath(Compiler),
            St = case is_list(Path) of
                true -> xac_try_stat(Path);
                false -> nil
            end,
            Dig = case al_truthy(xac_stat_regular_p(St)) of
                true -> xac_macro_compiler_digest(McDir, Path, al_car(St));
                false -> nil
            end,
            case (is_list(Dig) andalso (al_len(Dig) =:= 64) andalso (St =:= xac_try_stat(Path))) of
                true -> Dig;
                false -> nil
            end
    end.

%% Resolve the running CLI binary path via `/proc/self/exe` (zero `!io`, Linux) or `argv0` fallback (macOS).
% local
% !caps: (!fs-ro !try)
% -spec xac_mc_self_exe_path(any()) -> any().
xac_mc_self_exe_path(Argv0) ->
    Out = sys_readlink("/proc/self/exe"),
    case (is_list(Out) andalso (al_len(Out) > 1) andalso al_truthy(xac_abs_path_p(Out))) of
        true -> Out;
        false -> case (is_list(Argv0) andalso (al_len(Argv0) > 0)) of
            true -> xac_realpath(Argv0);
            false -> nil
        end
    end.

%% Compute the verified SHA-256 fingerprint of the running `alien` CLI driver binary, failing closed (nil) on error.
% !caps: (!fs !exec !try)
% -spec xac_mc_self_fp(string()) -> any().
xac_mc_self_fp(McDir) ->
    xac_mc_comp_fp(McDir, xac_mc_self_exe_path(nil)).

%% Build a Layer-1 `--mod-cache` metadata context keyed on the CLI self-exe digest, propagating unsafe explicit dir errors.
% local
% !caps: (!fs !exec !try)
% -spec xac_mc_meta_context(xac_opts()) -> xac_tagged(any()).
xac_mc_meta_context(Opts) ->
    Dr = xac_mc_resolve_dir_checked(Opts),
    case (al_car(Dr) =:= err) of
        true -> Dr;
        false -> case (not (al_car(Dr) =:= ok)) of
            true -> [off];
            false -> Dir = al_cdr(Dr),
            Sfp = xac_mc_self_fp(Dir),
            case is_list(Sfp) of
                true -> [ok | al_cons(Dir, Sfp)];
                false -> [off]
            end
        end
    end.

%% Collect `--mod-cache` artifact filenames (`.mc1`, `.mc2`, `.mc3`) for bounded pruning.
% local
% -spec xac_mc_prune_files(xac_strlist(), xac_strlist()) -> xac_strlist().
xac_mc_prune_files(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Names),
            N = al_len(Nm),
            Ok = case case (N =:= 72) of
                true ->
                    case al_truthy(xac_starts_with_p(Nm, "mod_")) of
                        true ->
                            case al_truthy(xac_str_ends_with_p(Nm, ".mc1")) of
                                true ->
                                    xac_macro_hex64_loop(al_sub(Nm, 4, 68), 0);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (N =:= 71) of
                        true ->
                            case al_truthy(xac_starts_with_p(Nm, "pf_")) of
                                true ->
                                    case al_truthy(xac_str_ends_with_p(Nm, ".mc2")) of
                                        true ->
                                            xac_macro_hex64_loop(al_sub(Nm, 3, 67), 0);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (N =:= 72) of
                                true ->
                                    case al_truthy(xac_starts_with_p(Nm, "art_")) of
                                        true ->
                                            case al_truthy(xac_str_ends_with_p(Nm, ".mc3")) of
                                                true ->
                                                    xac_macro_hex64_loop(al_sub(Nm, 4, 68), 0);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end,
            xac_mc_prune_files(
                al_cdr(Names),
                case al_truthy(Ok) of
                    true -> al_cons(Nm, Acc);
                    false -> Acc
                end
            )
    end.

%% Unlink excess `--mod-cache` files beyond the per-directory cap, never removing `keep`.
% local
% !caps: !fs
% -spec xac_mc_prune_loop(string(), xac_strlist(), string(), integer()) -> any().
xac_mc_prune_loop(Dir, Files, Keep, Excess) ->
    case ((Files =:= nil orelse Files =:= []) orelse (Excess =< 0)) of
        true -> nil;
        false ->
            P = xac_path_join(Dir, al_car(Files)),
            Rm = case (P =:= Keep) of
                true -> 0;
                false -> case al_truthy(sys_unlink(P)) of
                    true -> 1;
                    false -> 0
                end
            end,
            xac_mc_prune_loop(Dir, al_cdr(Files), Keep, al_wrap((Excess - Rm)))
    end.

%% Best-effort bounded pruning of `--mod-cache` entries (cap 1024 entries) after publication.
% !caps: (!fs !try)
% -spec xac_mc_prune_dir(string(), string()) -> any().
xac_mc_prune_dir(Dir, Keep) ->
    al_try(fun() -> Names = sys_readdir(Dir),
    Files = xac_mc_prune_files(Names, nil),
    N = al_len(Files),
    case (N > 1024) of
        true -> xac_mc_prune_loop(Dir, Files, Keep, al_wrap((N - 1024)));
        false -> nil
    end end),
    nil.

%% Verify that every element of `xs` is a string.
% local
% -spec xac_mc_str_list_p(any()) -> boolean().
xac_mc_str_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_list(al_car(Xs))) of
            true -> xac_mc_str_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Convert a list of strings into a `xac-StrSet` map.
% local
% -spec xac_mc_strs_to_set(xac_strlist(), xac_strset()) -> xac_strset().
xac_mc_strs_to_set(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xac_mc_strs_to_set(al_cdr(Xs), al_put(Acc, al_car(Xs), true))
    end.

%% Read and verify a private mode-0600 `ALNMC1` per-module metadata entry bound to `key`; returns vec or nil.
% local
% !caps: (!fs-ro !try)
% -spec xac_mc_read_meta(string(), string()) -> any().
xac_mc_read_meta(Path, Key) ->
    St = xac_try_lstat(Path),
    case (not (al_truthy(St) andalso (al_nth(2, St) =:= 33152) andalso (al_car(St) =< 4194304))) of
        true -> nil;
        false ->
            R = al_try(fun() -> read_file(Path) end),
            case (not ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1)))) of
                true -> nil;
                false ->
                    Raw = al_at(R, 1),
                    N = al_len(Raw),
                    case ((N < 74) orelse (not (al_sub(Raw, 0, 7) =:= "ALNMC1\n")) orelse (not (al_at(Raw, 71) =:= 10))) of
                        true -> nil;
                        false ->
                            Csum = al_sub(Raw, 7, 71),
                            Payload = al_sub(Raw, 72, N),
                            Want = xac_macro_digest(("ALNMC1-SUM\n" ++ Key ++ "\n" ++ Payload)),
                            case (not (Want =:= Csum)) of
                                true -> nil;
                                false ->
                                    Pr = al_try_parse_lisp(Payload),
                                    case (not ((al_at(Pr, 0) =:= ok) andalso al_pairp(al_at(Pr, 1)) andalso al_null(al_cdr(al_at(Pr, 1))))) of
                                        true -> nil;
                                        false ->
                                            Rec = al_car(al_at(Pr, 1)),
                                            case ((is_list(Rec) andalso Rec =/= []) andalso
                                                al_pairp(al_cdr(Rec)) andalso
                                                al_pairp(al_cdr(al_cdr(Rec))) andalso
                                                al_null(al_cdr(al_cdr(al_cdr(Rec)))) andalso
                                                al_truthy(xac_mc_str_list_p(al_car(Rec))) andalso
                                                al_truthy(xac_mc_str_list_p(al_car(al_cdr(Rec))))) of
                                                true -> al_vec([xac_mc_strs_to_set(al_car(Rec), #{}), al_car(al_cdr(Rec)), (not al_null(al_nth(2, Rec)))]);
                                                false -> nil
                                            end
                                    end
                            end
                    end
            end
    end.

%% Atomically write a key-bound mode-0600 `ALNMC1` metadata entry via random UUID temp + `sys-rename` + pruning.
% local
% !caps: (!fs !try)
% -spec xac_mc_write_meta(string(), string(), string(), xac_strset(), xac_strlist(), boolean()) -> any().
xac_mc_write_meta(Dir, Path, Key, Inlines, Imps, SingleP) ->
    Id = xac_read_proc_uuid(),
    case (Id =:= nil orelse Id =:= []) of
        true -> nil;
        false ->
            Payload = format_sexp(
                [
                    maps:keys(Inlines),
                    Imps,
                    case al_truthy(SingleP) of
                        true -> true;
                        false -> nil
                    end
                ]
            ),
            Csum = xac_macro_digest(("ALNMC1-SUM\n" ++ Key ++ "\n" ++ Payload)),
            Body = ("ALNMC1\n" ++ Csum ++ "\n" ++ Payload),
            Tmp = xac_path_join(Dir, (".tmp." ++ Id ++ ".mc1")),
            Wr = al_try(fun() -> case al_truthy(bytes_write_file(Body, Tmp, 384)) of
        true ->
            sys_rename(Tmp, Path);
        false -> nil
    end end),
            case ((al_at(Wr, 0) =:= ok) andalso al_truthy(al_at(Wr, 1))) of
                true -> xac_mc_prune_dir(Dir, Path);
                false ->
                    al_try(fun() -> sys_unlink(Tmp) end),
                    nil
            end
    end.

%% Scan imports for one file, serving from `--mod-cache` when `mc-ctx` is active and valid.
% local
% !caps: (!fs !try)
% -spec xac_mc_scan_file_imports(any(), string(), string()) -> xac_result(any()).
xac_mc_scan_file_imports(McCtx, Path, Txt) ->
    case (McCtx =:= nil orelse McCtx =:= []) of
        true -> xac_scan_file_imports(Path, Txt);
        false ->
            Key = xac_macro_digest(("ALNMC1-META\n" ++ al_cdr(McCtx) ++ "\n" ++ al_str(al_len(Txt)) ++ "\n" ++ Txt)),
            Cpath = xac_path_join(al_car(McCtx), ("mod_" ++ Key ++ ".mc1")),
            Hit = xac_mc_read_meta(Cpath, Key),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> al_cons(true, Hit);
                false ->
                    Res = xac_scan_file_imports(Path, Txt),
                    case al_truthy(al_car(Res)) of
                        true ->
                            Info = al_cdr(Res),
                            xac_mc_write_meta(al_car(McCtx), Cpath, Key, al_at(Info, 0), al_at(Info, 1), al_at(Info, 2)),
                            Res;
                        false -> Res
                    end
            end
    end.

%% Scan an Alien source file for inline module names, external imports, and single-module flag using the zero-AST fast scanner,
%% falling back to full `xac-parse-lisp` on malformed syntax, nested modules, or `|...|` heads.
% -spec xac_scan_file_imports(string(), string()) -> xac_result(any()).
xac_scan_file_imports(Path, Txt) ->
    Fr = xac_fast_scan_imports(Txt),
    case (al_at(Fr, 0) =:= ok) of
        true -> al_cons(true, al_vec([al_at(Fr, 1), al_at(Fr, 2), al_at(Fr, 3), nil]));
        false -> case (al_at(Fr, 0) =:= err) of
            true -> al_cons(nil, al_at(Fr, 1));
            false -> xac_let_ok_with(
                e(al_cons(nil, ("parse error in " ++ Path ++ ": " ++ e))),
                (forms(xac_parse_lisp(Txt)))(),
                xac_let_ok(
                    (info(xac_scan_ast_mods_imports(forms)))(),
                    al_cons(true, al_vec([
                        al_at(info, 0),
                        al_at(info, 1),
                        ((is_list(forms) andalso forms =/= []) andalso
                            al_null(al_cdr(forms)) andalso
                            al_pairp(al_car(forms)) andalso
                            (al_car(al_car(forms)) =:= module)),
                        forms
                    ]))
                )
            )
        end
    end.

%% Resolve dependencies in topological order using pre-validated search roots, retaining parsed forms for Tier 1.
% local
% !caps: (!fs !exec !try)
% -spec xac_resolve_dfs_prepped(list(any()), xac_strset(), xac_strlist(), xac_strset(), integer(), list(any()), string(), any(), xac_tagged(any()), xac_tagged(any()), any()) -> xac_result(any()).
xac_resolve_dfs_prepped(Stack, Visiting, Active, Visited, Cnt, OrderedRev, EntryDir, LibDir, EntryR, LibR, McCtx) ->
    case (Stack =:= nil orelse Stack =:= []) of
        true -> al_cons(true, lists:reverse(OrderedRev));
        false ->
            Fr = al_car(Stack),
            Rem = al_cdr(Stack),
            Tag = al_car(Fr),
            Mname = al_nth(1, Fr),
            case (Tag =:= finish) of
                true ->
                    xac_resolve_dfs_prepped(
                        Rem,
                        maps:remove(Mname, Visiting),
                        al_cdr(Active),
                        al_put(Visited, Mname, true),
                        Cnt,
                        al_cons(al_nth(2, Fr), OrderedRev),
                        EntryDir,
                        LibDir,
                        EntryR,
                        LibR,
                        McCtx
                    );
                false ->
                    Depth = al_nth(2, Fr),
                    case maps:is_key(Mname, Visited) of
                        true -> xac_resolve_dfs_prepped(
                            Rem,
                            Visiting,
                            Active,
                            Visited,
                            Cnt,
                            OrderedRev,
                            EntryDir,
                            LibDir,
                            EntryR,
                            LibR,
                            McCtx
                        );
                        false -> case maps:is_key(Mname, Visiting) of
                            true -> al_cons(nil, ("Module error: circular import detected: " ++ xac_format_cycle_loop(Active, Mname, [Mname])));
                            false -> case (Depth > 64) of
                                true -> al_cons(nil, "Module error: import recursion depth exceeds limit (64)");
                                false -> case (Cnt >= 256) of
                                    true -> al_cons(nil, "Module error: resolved module count exceeds limit (256)");
                                    false -> xac_let_err_with(
                                        e(al_cons(nil, e)),
                                        (mpath(xac_find_mod_file_prepped(Mname, EntryR, LibR, EntryDir, LibDir)))(),
                                        xac_let_ok_with(
                                            e(al_cons(nil, ("Module error: " ++ e))),
                                            (mtxt(xac_try_read_file(mpath)))(),
                                            xac_let_ok(
                                                (info(xac_mc_scan_file_imports(McCtx, mpath, mtxt)))(),
                                                begin
                                                    Inlines = al_at(info, 0),
                                                    Imps = al_at(info, 1),
                                                    case (not maps:is_key(Mname, Inlines)) of
                                                        true -> al_cons(nil, ("Module error: file " ++ mpath ++ " must declare (module " ++ Mname ++ " ...)"));
                                                        false -> case al_truthy(xac_str_list_contains_p(Imps, Mname)) of
                                                            true -> al_cons(nil, ("Module error: circular import detected: " ++ Mname ++ " -> " ++ Mname));
                                                            false -> ExtImps = xac_filter_ext_imports_loop(Imps, Inlines, nil),
                                                            Part = al_vec([al_cons(mpath, mtxt), Mname, ExtImps, al_at(info, 2), al_vec_get_or(info, 3, nil)]),
                                                            St1 = al_cons([finish, Mname, Part], Rem),
                                                            St2 = xac_push_visit_frames(lists:reverse(ExtImps), al_wrap((Depth + 1)), St1),
                                                            xac_resolve_dfs_prepped(
                                                                St2,
                                                                al_put(Visiting, Mname, true),
                                                                al_cons(Mname, Active),
                                                                Visited,
                                                                al_wrap((Cnt + 1)),
                                                                OrderedRev,
                                                                EntryDir,
                                                                LibDir,
                                                                EntryR,
                                                                LibR,
                                                                McCtx
                                                            )
                                                        end
                                                    end
                                                end
                                            )
                                        )
                                    )
                                end
                            end
                        end
                    end
            end
    end.

%% Resolve dependencies in topological order, retaining each file's name, imports and single-module flag for Tier 1.
% !caps: (!fs !exec !try)
% -spec xac_resolve_dfs_loop(list(any()), xac_strset(), xac_strlist(), xac_strset(), integer(), list(any()), string(), any(), any()) -> xac_result(any()).
xac_resolve_dfs_loop(Stack, Visiting, Active, Visited, Cnt, OrderedRev, EntryDir, LibDir, McCtx) ->
    xac_resolve_dfs_prepped(
        Stack,
        Visiting,
        Active,
        Visited,
        Cnt,
        OrderedRev,
        EntryDir,
        LibDir,
        xac_prep_mod_root(EntryDir),
        xac_prep_mod_root(LibDir),
        McCtx
    ).

%% Tail-recursively check whether output (with precomputed sys-stat tuple out-st) aliases any resolved module path.
% !caps: (!fs-ro !exec !try)
xac_module_output_alias_loop(Output, OutSt, Modules) ->
    case (Modules =:= nil orelse Modules =:= []) of
        true -> nil;
        false ->
            case xac_output_alias_st_p(Output, OutSt, al_car(al_car(Modules))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xac_module_output_alias_loop(Output, OutSt, al_cdr(Modules))
            end
    end.

%% Check whether a build output path aliases any resolved imported module file.
% !caps: (!fs-ro !exec !try)
% -spec xac_module_output_alias_p(any(), list(xac_strpair())) -> boolean().
xac_module_output_alias_p(Output, Modules) ->
    case ((Output =:= nil orelse Output =:= []) orelse (Modules =:= nil orelse Modules =:= [])) of
        true -> nil;
        false ->
            OutSt = xac_try_stat(Output),
            case (OutSt =:= nil orelse OutSt =:= []) of
                true -> nil;
                false -> xac_module_output_alias_loop(Output, OutSt, Modules)
            end
    end.

%% Project resolved records back to source pairs for bundling and output-alias checks.
% local
% -spec xac_dep_source_pairs(list(any()), list(xac_strpair())) -> list(xac_strpair()).
xac_dep_source_pairs(Parts, Acc) ->
    case (Parts =:= nil orelse Parts =:= []) of
        true -> lists:reverse(Acc);
        false -> xac_dep_source_pairs(al_cdr(Parts), al_cons(al_at(al_car(Parts), 0), Acc))
    end.

%% Resolve transitive imports with optional precomputed `--mod-cache` metadata context `pre-mc` (`'probe` to probe).
% local
% !caps: (!fs !exec !try)
% -spec xac_resolve_entry_deps_info_mc(xac_opts(), string(), boolean(), any()) -> xac_tagged(any()).
xac_resolve_entry_deps_info_mc(Opts, EntryPath, LibOk, PreMc) ->
    LibErr = case al_truthy(LibOk) of
        true -> nil;
        false -> xac_validate_lib_dir(Opts)
    end,
    case (not (LibErr =:= nil orelse LibErr =:= [])) of
        true -> al_cons(err, LibErr);
        false ->
            McRes = case (PreMc =:= probe) of
                true -> xac_mc_meta_context(Opts);
                false -> PreMc
            end,
            case (al_car(McRes) =:= err) of
                true -> McRes;
                false ->
                    xac_let_ok_with(
                        e(al_cons(err, e)),
                        (src(xac_try_read_file(EntryPath)))(),
                        begin
                            McCtx = case (al_car(McRes) =:= ok) of
                                true -> al_cdr(McRes);
                                false -> nil
                            end,
                            case (not al_truthy(xac_src_may_have_import_code_p(src))) of
                                true -> [direct | al_cons(EntryPath, src)];
                                false ->
                                    xac_let_ok_with(
                                        e(al_cons(err, e)),
                                        (info(xac_mc_scan_file_imports(McCtx, EntryPath, src)))(),
                                        begin
                                            Inlines = al_at(info, 0),
                                            Imps = al_at(info, 1),
                                            ExtImps = xac_filter_ext_imports_loop(Imps, Inlines, nil),
                                            case (ExtImps =:= nil orelse ExtImps =:= []) of
                                                true -> [direct | al_cons(EntryPath, src)];
                                                false ->
                                                    EntryDir = xac_dirname(EntryPath),
                                                    LibDir = maps:get("lib-dir", Opts, nil),
                                                    EntryR = xac_prep_mod_root(EntryDir),
                                                    LibR = xac_prep_mod_root(LibDir),
                                                    InitSt = xac_push_visit_frames(lists:reverse(ExtImps), 1, nil),
                                                    xac_let_ok_with(
                                                        e(al_cons(err, e)),
                                                        (mods(xac_resolve_dfs_prepped(InitSt, #{}, nil, #{}, 0, nil, EntryDir, LibDir, EntryR, LibR, McCtx)))(),
                                                        begin
                                                            Pairs = xac_dep_source_pairs(mods, nil),
                                                            case (al_truthy(xac_module_output_alias_p(maps:get("bin", Opts, nil), Pairs)) orelse
                                                                al_truthy(xac_module_output_alias_p(maps:get("out-obj", Opts, nil), Pairs)) orelse
                                                                al_truthy(xac_module_output_alias_p(maps:get("link-exe", Opts, nil), Pairs)) orelse
                                                                al_truthy(xac_module_output_alias_p(maps:get("link-shared", Opts, nil), Pairs)) orelse
                                                                al_truthy(xac_module_output_alias_p(maps:get("link-staticlib", Opts, nil), Pairs)) orelse
                                                                al_truthy(xac_module_output_alias_p(maps:get("emit-header", Opts, nil), Pairs)) orelse
                                                                al_truthy(xac_module_output_alias_p(maps:get("emit-modulemap", Opts, nil), Pairs)) orelse
                                                                ((al_truthy(maps:get("expand-macros", Opts, nil)) orelse
                                                                        al_truthy(maps:get("emit-air", Opts, nil)) orelse
                                                                        al_truthy(maps:get("emit-air-l", Opts, nil))) andalso
                                                                    al_truthy(xac_module_output_alias_p(maps:get("lean-out", Opts, nil), Pairs)))) of
                                                                true -> al_cons(err, "output aliases an imported source");
                                                                false -> al_cons(mods, (mods ++ [al_vec([al_cons(EntryPath, src), nil, nil, nil, al_vec_get_or(info, 3, nil)])]))
                                                            end
                                                        end
                                                    )
                                            end
                                        end
                                    )
                            end
                        end
                    )
            end
    end.

%% Resolve transitive imports and retain their metadata for macro expansion, with the entry record last.
% local
% !caps: (!fs !exec !try)
% -spec xac_resolve_entry_deps_info(xac_opts(), string(), boolean()) -> xac_tagged(any()).
xac_resolve_entry_deps_info(Opts, EntryPath, LibOk) ->
    xac_resolve_entry_deps_info_mc(Opts, EntryPath, LibOk, probe).

%% Return the original source pairs to callers that do not need Tier 1 dependency metadata.
% local
% !caps: (!fs !exec !try)
% -spec xac_resolve_entry_deps_ex(xac_opts(), string(), boolean()) -> xac_tagged(any()).
xac_resolve_entry_deps_ex(Opts, EntryPath, LibOk) ->
    R = xac_resolve_entry_deps_info(Opts, EntryPath, LibOk),
    case (al_car(R) =:= mods) of
        true -> al_cons(mods, xac_dep_source_pairs(al_cdr(R), nil));
        false -> R
    end.

%% Resolve transitive external imports for an entry file, guarding --lib-dir and output aliasing.
% !caps: (!fs !exec !try)
% -spec xac_resolve_entry_deps(xac_opts(), string()) -> xac_tagged(any()).
xac_resolve_entry_deps(Opts, EntryPath) ->
    xac_resolve_entry_deps_ex(Opts, EntryPath, nil).

%% Concatenate ordered (path . source) module pairs with trailing newlines into a single bundle string,
%% stripping any byte-0 `#!` shebang from each file (replacing with LF so line 2 cannot become a shebang).
% -spec xac_concat_pair_contents_loop(list(xac_strpair()), xac_strlist()) -> string().
xac_concat_pair_contents_loop(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Raw = al_cdr(al_car(Pairs)),
            N = al_len(Raw),
            Sb = xac_skip_shebang(Raw, N),
            Txt = case (Sb > 0) of
                true -> ("\n" ++ al_sub(Raw, Sb, N));
                false -> Raw
            end,
            Tn = al_len(Txt),
            Acc1 = al_cons(Txt, Acc),
            Acc2 = case ((Tn > 0) andalso (al_at(Txt, -1) =:= 10)) of
                true -> Acc1;
                false -> al_cons("\n", Acc1)
            end,
            xac_concat_pair_contents_loop(al_cdr(Pairs), Acc2)
    end.

%% Check raw bundle parts so macro-free builds never resolve or hash a compiler for the cache.
% local
% -spec xac_macro_pairs_p(list(xac_strpair())) -> boolean().
xac_macro_pairs_p(Pairs) ->
    case al_truthy(Pairs) of
        true ->
            case xac_may_have_defmacro_p(al_cdr(al_car(Pairs))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xac_macro_pairs_p(al_cdr(Pairs))
            end;
        false -> nil
    end.

%% Extract the lowercased declared name from a bare symbol or generic `(name ...)` header, or nil if invalid.
% local
% -spec xac_macro_hdr_name(any()) -> any().
xac_macro_hdr_name(Hdr) ->
    S = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_car(Hdr);
        false -> Hdr
    end,
    case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
        true -> string:lowercase(al_str(S));
        false -> nil
    end.

%% Record a lowercased ambient top-level name unless it is missing or collides with reserved `__mg_` gensyms.
% local
% -spec xac_macro_add_name(any(), xac_strset()) -> any().
xac_macro_add_name(Nm, Names) ->
    case (is_list(Nm) andalso (al_len(Nm) > 0) andalso (not al_truthy(xac_starts_with_p(Nm, "__mg_")))) of
        true -> al_put(Names, Nm, true);
        false -> nil
    end.

%% Record conservative `<struct>-<sym>` and `<struct>-with-<sym>` names for every symbol in a struct's field specs.
% local
% -spec xac_macro_add_struct_fields(string(), list(any()), xac_strset()) -> any().
xac_macro_add_struct_fields(Sname, Stk, Names) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Names;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xac_macro_add_struct_fields(Sname, Rem, Names);
                false -> case is_atom(X) of
                    true -> Fn = string:lowercase(al_str(X)),
                    A = xac_macro_add_name((Sname ++ "-" ++ Fn), Names),
                    B = case al_truthy(A) of
                        true -> xac_macro_add_name((Sname ++ "-with-" ++ Fn), A);
                        false -> nil
                    end,
                    case al_truthy(B) of
                        true -> xac_macro_add_struct_fields(Sname, Rem, B);
                        false -> nil
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xac_macro_add_struct_fields(Sname, [al_car(X) | al_cons(al_cdr(X), Rem)], Names);
                        false -> xac_macro_add_struct_fields(Sname, Rem, Names)
                    end
                end
            end
    end.

%% Record `<variant>-<field>` accessor names for a top-level `data` variant's field list.
% local
% -spec xac_macro_add_data_fields(string(), any(), xac_strset()) -> any().
xac_macro_add_data_fields(Vname, Fields, Names) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Names;
        false -> case (not (is_list(Fields) andalso Fields =/= [])) of
            true -> nil;
            false -> Fl = al_car(Fields),
            Fs = case (is_list(Fl) andalso Fl =/= []) of
                true -> al_car(Fl);
                false -> Fl
            end,
            N1 = case (is_atom(Fs) andalso (not (Fs =:= nil orelse Fs =:= []))) of
                true -> xac_macro_add_name((Vname ++ "-" ++ string:lowercase(al_str(Fs))), Names);
                false -> Names
            end,
            case al_truthy(N1) of
                true -> xac_macro_add_data_fields(Vname, al_cdr(Fields), N1);
                false -> nil
            end
        end
    end.

%% Record constructor, predicate, field-accessor, and nullary variant names for every variant of a top-level `data` form.
% local
% -spec xac_macro_add_data_vars_ex(any(), xac_strset(), xac_strset()) -> any().
xac_macro_add_data_vars_ex(Vars, Names, Nulls) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(Names, Nulls);
        false -> case (not (is_list(Vars) andalso Vars =/= [])) of
            true -> nil;
            false -> V = al_car(Vars),
            Vs = case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> V
            end,
            Vn = case (is_atom(Vs) andalso (not (Vs =:= nil orelse Vs =:= []))) of
                true -> string:lowercase(al_str(Vs));
                false -> nil
            end,
            N1 = case al_truthy(Vn) of
                true -> xac_macro_add_name(Vn, Names);
                false -> nil
            end,
            N2 = case al_truthy(N1) of
                true -> xac_macro_add_name((Vn ++ "-p"), N1);
                false -> nil
            end,
            N3 = case (al_truthy(N2) andalso (is_list(V) andalso V =/= [])) of
                true -> xac_macro_add_data_fields(Vn, al_cdr(V), N2);
                false -> N2
            end,
            IsNullary = (is_atom(V) orelse ((is_list(V) andalso V =/= []) andalso al_null(al_cdr(V)))),
            Nu1 = case (al_truthy(N3) andalso al_truthy(IsNullary) andalso al_truthy(Vn)) of
                true -> al_put(Nulls, Vn, true);
                false -> Nulls
            end,
            case al_truthy(N3) of
                true -> xac_macro_add_data_vars_ex(al_cdr(Vars), N3, Nu1);
                false -> nil
            end
        end
    end.

%% Record method names declared by a top-level `trait` form.
% local
% -spec xac_macro_add_trait_methods(any(), xac_strset()) -> any().
xac_macro_add_trait_methods(Ms, Names) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Names;
        false -> case (not (is_list(Ms) andalso Ms =/= [])) of
            true -> nil;
            false -> M = al_car(Ms),
            Mn = case ((is_list(M) andalso M =/= []) andalso is_atom(al_car(M)) andalso (not al_null(al_car(M)))) of
                true -> string:lowercase(al_str(al_car(M)));
                false -> nil
            end,
            N1 = case al_truthy(Mn) of
                true -> xac_macro_add_name(Mn, Names);
                false -> nil
            end,
            case al_truthy(N1) of
                true -> xac_macro_add_trait_methods(al_cdr(Ms), N1);
                false -> nil
            end
        end
    end.

%% Collect top-level `(vec all-names type-names nullary-variants)` outside `(module ...)` blocks; return nil on
%% top-level `defmacro`, `progn`, bare expressions, or malformed forms.
% local
% -spec xac_macro_ambient_forms(any(), xac_strset(), xac_strset(), xac_strset()) -> any().
xac_macro_ambient_forms(Forms, Names, Typs, Nulls) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_vec([Names, Typs, Nulls]);
        false -> case (not (is_list(Forms) andalso Forms =/= [])) of
            true -> nil;
            false -> F = al_car(Forms),
            case ((not (is_list(F) andalso F =/= [])) orelse
                (not is_atom(al_car(F))) orelse
                al_null(al_car(F)) orelse
                (xac_proper_list_len_loop(F, 0) < 2)) of
                true -> nil;
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    St = case ((Hn =:= "module") orelse
                        (Hn =:= "import") orelse
                        (Hn =:= "export") orelse
                        (Hn =:= "impl") orelse
                        (Hn =:= "export-c")) of
                        true -> al_vec([Names, Typs, Nulls]);
                        false -> case ((Hn =:= "def") orelse
                            (Hn =:= "def-") orelse
                            (Hn =:= "defun") orelse
                            (Hn =:= "defun-local") orelse
                            (Hn =:= "defvar") orelse
                            (Hn =:= "extern-c")) of
                            true -> N1 = xac_macro_add_name(xac_macro_hdr_name(al_car(al_cdr(F))), Names),
                            case al_truthy(N1) of
                                true -> al_vec([N1, Typs, Nulls]);
                                false -> nil
                            end;
                            false -> case (Hn =:= "type") of
                                true -> Tn = xac_macro_hdr_name(al_car(al_cdr(F))),
                                N1_1 = case al_truthy(Tn) of
                                    true -> xac_macro_add_name(Tn, Names);
                                    false -> nil
                                end,
                                case al_truthy(N1_1) of
                                    true -> al_vec([N1_1, al_put(Typs, Tn, true), Nulls]);
                                    false -> nil
                                end;
                                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                    true -> Sn = xac_macro_hdr_name(al_car(al_cdr(F))),
                                    A = case al_truthy(Sn) of
                                        true -> xac_macro_add_name(Sn, Names);
                                        false -> nil
                                    end,
                                    B = case al_truthy(A) of
                                        true -> xac_macro_add_name(("make-" ++ Sn), A);
                                        false -> nil
                                    end,
                                    C = case al_truthy(B) of
                                        true -> xac_macro_add_name((Sn ++ "-p"), B);
                                        false -> nil
                                    end,
                                    D = case al_truthy(C) of
                                        true -> xac_macro_add_struct_fields(Sn, al_cdr(al_cdr(F)), C);
                                        false -> nil
                                    end,
                                    case al_truthy(D) of
                                        true -> al_vec([D, al_put(Typs, Sn, true), Nulls]);
                                        false -> nil
                                    end;
                                    false -> case (Hn =:= "data") of
                                        true -> Dn = xac_macro_hdr_name(al_car(al_cdr(F))),
                                        A_1 = case al_truthy(Dn) of
                                            true -> xac_macro_add_name(Dn, Names);
                                            false -> nil
                                        end,
                                        B_1 = case al_truthy(A_1) of
                                            true -> xac_macro_add_name((Dn ++ "-p"), A_1);
                                            false -> nil
                                        end,
                                        Pr = case al_truthy(B_1) of
                                            true -> xac_macro_add_data_vars_ex(al_cdr(al_cdr(F)), B_1, Nulls);
                                            false -> nil
                                        end,
                                        case al_truthy(Pr) of
                                            true -> al_vec([al_car(Pr), al_put(Typs, Dn, true), al_cdr(Pr)]);
                                            false -> nil
                                        end;
                                        false -> case (Hn =:= "trait") of
                                            true -> Tn_1 = xac_macro_hdr_name(al_car(al_cdr(F))),
                                            A_2 = case al_truthy(Tn_1) of
                                                true -> xac_macro_add_name(Tn_1, Names);
                                                false -> nil
                                            end,
                                            B_2 = case al_truthy(A_2) of
                                                true -> xac_macro_add_trait_methods(al_cdr(al_cdr(F)), A_2);
                                                false -> nil
                                            end,
                                            case al_truthy(B_2) of
                                                true -> al_vec([B_2, Typs, Nulls]);
                                                false -> nil
                                            end;
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end,
                    case al_truthy(St) of
                        true -> xac_macro_ambient_forms(al_cdr(Forms), al_at(St, 0), al_at(St, 1), al_at(St, 2));
                        false -> nil
                    end
            end
        end
    end.

%% Scan all non-single-module bundle parts (entry file and multi-form files) for ambient top-level names;
%% return `(vec amb-all amb-types amb-nullaries)` or nil if any part is unparseable or holds a top-level macro/progn/expr.
% local
% -spec xac_macro_ambient_scope(list(any()), xac_strset(), xac_strset(), xac_strset()) -> any().
xac_macro_ambient_scope(Parts, Names, Typs, Nulls) ->
    case (Parts =:= nil orelse Parts =:= []) of
        true -> al_vec([Names, Typs, Nulls]);
        false ->
            Part = al_car(Parts),
            case al_truthy(al_at(Part, 3)) of
                true -> xac_macro_ambient_scope(al_cdr(Parts), Names, Typs, Nulls);
                false ->
                    Cached = al_vec_get_or(Part, 4, nil),
                    R = case (not (Cached =:= nil orelse Cached =:= [])) of
                        true -> al_cons(true, Cached);
                        false -> xac_parse_lisp(al_cdr(al_at(Part, 0)))
                    end,
                    case al_truthy(al_car(R)) of
                        true ->
                            St = xac_macro_ambient_forms(al_cdr(R), Names, Typs, Nulls),
                            case al_truthy(St) of
                                true -> xac_macro_ambient_scope(al_cdr(Parts), al_at(St, 0), al_at(St, 1), al_at(St, 2));
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Push vector elements onto an iterative AST worklist.
% local
% -spec xac_macro_push_vec(any(), integer(), integer(), list(any())) -> list(any()).
xac_macro_push_vec(V, I, N, Stk) ->
    case (I >= N) of
        true -> Stk;
        false -> xac_macro_push_vec(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Stk))
    end.

%% Collect all lowercased symbol names appearing anywhere in an AST worklist.
% local
% -spec xac_mac_all_syms(list(any()), xac_strlist()) -> xac_strlist().
xac_mac_all_syms(Stk, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Out;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> xac_mac_all_syms(Rem, al_cons(string:lowercase(al_str(X)), Out));
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xac_mac_all_syms([al_car(X) | al_cons(al_cdr(X), Rem)], Out);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xac_mac_all_syms(xac_macro_push_vec(X, 0, al_len(X), Rem), Out);
                        false -> xac_mac_all_syms(Rem, Out)
                    end
                end
            end
    end.

%% Add one parameter or binder name (ignoring `&rest`) into a lexical-shadowing set.
% local
% -spec xac_mac_bind_one(any(), xac_strset()) -> xac_strset().
xac_mac_bind_one(P, Lex) ->
    S = case (is_list(P) andalso P =/= []) of
        true -> al_car(P);
        false -> P
    end,
    case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
        true ->
            Sn = string:lowercase(al_str(S)),
            case (Sn =:= "&rest") of
                true -> Lex;
                false -> al_put(Lex, Sn, true)
            end;
        false -> Lex
    end.

%% Add all parameter names from a proper or dotted parameter list into a lexical-shadowing set.
% local
% -spec xac_mac_bind_ps(any(), xac_strset()) -> xac_strset().
xac_mac_bind_ps(Ps, Lex) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Lex;
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> xac_mac_bind_ps(al_cdr(Ps), xac_mac_bind_one(al_car(Ps), Lex));
            false -> xac_mac_bind_one(Ps, Lex)
        end
    end.

%% Push proper or dotted list elements paired with lexical set `lex` onto the eval-symbol worklist.
% local
% -spec xac_mac_push_lex(any(), xac_strset(), list(any())) -> list(any()).
xac_mac_push_lex(Xs, Lex, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xac_mac_push_lex(al_cdr(Xs), Lex, al_cons(al_cons(al_car(Xs), Lex), Stk));
            false -> al_cons(al_cons(Xs, Lex), Stk)
        end
    end.

%% Push all elements (including dotted tail) onto a plain AST worklist.
% local
% -spec xac_mac_push_any(any(), list(any())) -> list(any()).
xac_mac_push_any(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xac_mac_push_any(al_cdr(Xs), al_cons(al_car(Xs), Stk));
            false -> al_cons(Xs, Stk)
        end
    end.

%% Push vector elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack.
% local
% -spec xac_mac_push_qq_vec(any(), integer(), integer(), integer(), list(any())) -> list(any()).
xac_mac_push_qq_vec(V, I, N, D, Stk) ->
    case (I >= N) of
        true -> Stk;
        false -> xac_mac_push_qq_vec(V, al_wrap((I + 1)), N, D, al_cons(al_cons(al_at(V, I), D), Stk))
    end.

%% Push list elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack.
% local
% -spec xac_mac_push_qq_list(any(), integer(), list(any())) -> list(any()).
xac_mac_push_qq_list(Xs, D, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xac_mac_push_qq_list(al_cdr(Xs), D, al_cons(al_cons(al_car(Xs), D), Stk));
            false -> al_cons(al_cons(Xs, D), Stk)
        end
    end.

%% Walk a quasiquote template (including `#(...)` vectors) and enqueue only depth-0 `unquote`/`unquote-splicing` expressions.
% local
% -spec xac_mac_push_qq_unq(list(any()), xac_strset(), list(any())) -> list(any()).
xac_mac_push_qq_unq(Stk, Lex, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Out;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_car(It),
            D = al_cdr(It),
            case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                true -> xac_mac_push_qq_unq(xac_mac_push_qq_vec(E, 0, al_len(E), D, Rem), Lex, Out);
                false -> case (not (is_list(E) andalso E =/= [])) of
                    true -> xac_mac_push_qq_unq(Rem, Lex, Out);
                    false -> Hd = al_car(E),
                    Tl = al_cdr(E),
                    case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                        true -> xac_mac_push_qq_unq(xac_mac_push_qq_list(Tl, D, Rem), Lex, Out);
                        false -> case (is_atom(Hd) andalso
                            ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                                (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                            (is_list(Tl) andalso Tl =/= []) andalso
                            al_null(al_cdr(Tl))) of
                            true -> case (D =:= 0) of
                                true -> xac_mac_push_qq_unq(Rem, Lex, al_cons(al_cons(al_car(Tl), Lex), Out));
                                false -> xac_mac_push_qq_unq(al_cons(al_cons(al_car(Tl), al_wrap((D - 1))), Rem), Lex, Out)
                            end;
                            false -> case (is_atom(Hd) andalso
                                (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                                (is_list(Tl) andalso Tl =/= []) andalso
                                al_null(al_cdr(Tl))) of
                                true -> xac_mac_push_qq_unq(al_cons(al_cons(al_car(Tl), al_wrap((D + 1))), Rem), Lex, Out);
                                false -> xac_mac_push_qq_unq([al_cons(Hd, D) | al_cons(al_cons(Tl, D), Rem)], Lex, Out)
                            end
                        end
                    end
                end
            end
    end.

%% Collect pattern-bound variable names (excluding `_`) from a `match`/`recv-match` pattern.
% local
% -spec xac_mac_pat_lex(list(any()), xac_strset()) -> xac_strset().
xac_mac_pat_lex(Stk, Lex) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Lex;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((P =:= nil orelse P =:= []) orelse
                (P =:= true) orelse
                is_number(P) orelse
                is_float(P) orelse
                is_list(P)) of
                true -> xac_mac_pat_lex(Rem, Lex);
                false -> case is_atom(P) of
                    true -> Sn = string:lowercase(al_str(P)),
                    case (Sn =:= "_") of
                        true -> xac_mac_pat_lex(Rem, Lex);
                        false -> xac_mac_pat_lex(Rem, al_put(Lex, Sn, true))
                    end;
                    false -> case (is_list(P) andalso P =/= []) of
                        true -> case (is_atom(al_car(P)) andalso
                            ((string:lowercase(al_str(al_car(P))) =:= "quote") orelse
                                (string:lowercase(al_str(al_car(P))) =:= "__xa_vec_lit"))) of
                            true -> xac_mac_pat_lex(Rem, Lex);
                            false -> xac_mac_pat_lex(xac_mac_push_any(al_cdr(P), Rem), Lex)
                        end;
                        false -> xac_mac_pat_lex(Rem, Lex)
                    end
                end
            end
    end.

%% Shadowing set of one `match` clause pattern (bare top-level `else` binds nothing).
% local
% -spec xac_mac_clause_pat_lex(any(), xac_strset()) -> xac_strset().
xac_mac_clause_pat_lex(Pat, Lex) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> Lex;
        false -> xac_mac_pat_lex([Pat], Lex)
    end.

%% Enqueue constructor heads appearing inside `match` patterns so top-level/module ADTs are tracked.
% local
% -spec xac_mac_push_pat_ctors(list(any()), xac_strset(), list(any())) -> list(any()).
xac_mac_push_pat_ctors(Pstk, Lex, Stk) ->
    case (Pstk =:= nil orelse Pstk =:= []) of
        true -> Stk;
        false ->
            P = al_car(Pstk),
            Rem = al_cdr(Pstk),
            case (not (is_list(P) andalso P =/= [])) of
                true -> xac_mac_push_pat_ctors(Rem, Lex, Stk);
                false ->
                    Hd = al_car(P),
                    case (not is_atom(Hd)) of
                        true -> xac_mac_push_pat_ctors(Rem, Lex, Stk);
                        false ->
                            Hn = string:lowercase(al_str(Hd)),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xac_mac_push_pat_ctors(Rem, Lex, Stk);
                                false -> case ((Hn =:= "or") orelse
                                    (Hn =:= "cons") orelse
                                    (Hn =:= "list") orelse
                                    (Hn =:= "vec") orelse
                                    (Hn =:= "and") orelse
                                    (Hn =:= "as")) of
                                    true -> xac_mac_push_pat_ctors(xac_mac_push_any(al_cdr(P), Rem), Lex, Stk);
                                    false -> xac_mac_push_pat_ctors(xac_mac_push_any(al_cdr(P), Rem), Lex, al_cons(al_cons(Hd, Lex), Stk))
                                end
                            end
                    end
            end
    end.

%% Enqueue `let`/`let*`/`par-let` binding RHSs and typed-binder type annotations, returning `(vec stk blex out)`.
% local
% -spec xac_mac_scan_let_bnds(any(), xac_strset(), xac_strset(), boolean(), list(any()), xac_strlist()) -> any().
xac_mac_scan_let_bnds(Bnds, Lex, Blex, IsSt, Stk, Out) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_vec([Stk, Blex, Out]);
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true ->
                    Lhs = al_car(B),
                    S1 = al_cons(al_cons(al_car(al_cdr(B)), case al_truthy(IsSt) of
    true -> Blex;
    false -> Lex
end), Stk),
                    Nb = xac_mac_bind_one(Lhs, Blex),
                    Out1 = case ((is_list(Lhs) andalso Lhs =/= []) andalso al_pairp(al_cdr(Lhs))) of
                        true -> xac_mac_all_syms([al_cdr(Lhs)], Out);
                        false -> Out
                    end,
                    xac_mac_scan_let_bnds(al_cdr(Bnds), Lex, Nb, IsSt, S1, Out1);
                false ->
                    Nb_1 = xac_mac_bind_one(
                        case (is_list(B) andalso B =/= []) of
                            true -> al_car(B);
                            false -> B
                        end,
                        Blex
                    ),
                    xac_mac_scan_let_bnds(al_cdr(Bnds), Lex, Nb_1, IsSt, Stk, Out)
            end
    end.

%% Enqueue parameter type annotations and refinement predicates of a `def*` or `lambda` parameter list.
% local
% -spec xac_mac_scan_param_meta(any(), xac_strset(), list(any()), xac_strlist()) -> {list(any()), xac_strlist()}.
xac_mac_scan_param_meta(Ps, Lex, Stk, Out) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(Stk, Out);
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true ->
                    Out1 = xac_mac_all_syms([al_car(al_cdr(P))], Out),
                    Stk1 = case al_pairp(al_cdr(al_cdr(P))) of
                        true -> al_cons(al_cons(al_nth(2, P), Lex), Stk);
                        false -> Stk
                    end,
                    xac_mac_scan_param_meta(al_cdr(Ps), Lex, Stk1, Out1);
                false -> xac_mac_scan_param_meta(al_cdr(Ps), Lex, Stk, Out)
            end
    end.

%% Enqueue `case` clause bodies (skipping datum keys) for free-symbol scanning.
% local
% -spec xac_mac_scan_case_cls(any(), xac_strset(), list(any())) -> list(any()).
xac_mac_scan_case_cls(Cls, Lex, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xac_mac_scan_case_cls(al_cdr(Cls), Lex, xac_mac_push_lex(al_cdr(Cl), Lex, Stk));
                false -> xac_mac_scan_case_cls(al_cdr(Cls), Lex, Stk)
            end
    end.

%% Enqueue `match`/`recv-match` pattern constructors, `:after` timeouts, and arm bodies with pattern vars shadowed.
% local
% -spec xac_mac_scan_match_cls(any(), boolean(), xac_strset(), list(any())) -> list(any()).
xac_mac_scan_match_cls(Cls, Isrecv, Lex, Stk) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xac_mac_scan_match_cls(al_cdr(Cls), Isrecv, Lex, Stk);
                false ->
                    Pat = al_car(Cl),
                    Crem = al_cdr(Cl),
                    case (al_truthy(Isrecv) andalso
                        (is_list(Pat) andalso Pat =/= []) andalso
                        is_atom(al_car(Pat)) andalso
                        (string:lowercase(al_str(al_car(Pat))) =:= ":after") andalso
                        al_pairp(al_cdr(Pat))) of
                        true ->
                            xac_mac_scan_match_cls(
                                al_cdr(Cls),
                                Isrecv,
                                Lex,
                                al_cons(al_cons(al_car(al_cdr(Pat)), Lex), xac_mac_push_lex(Crem, Lex, Stk))
                            );
                        false ->
                            Nlex = xac_mac_clause_pat_lex(Pat, Lex),
                            Stk1 = xac_mac_push_pat_ctors([Pat], Lex, xac_mac_push_lex(Crem, Nlex, Stk)),
                            xac_mac_scan_match_cls(al_cdr(Cls), Isrecv, Lex, Stk1)
                    end
            end
    end.

%% Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`, `case`).
% local
% -spec xac_mac_scan_eval_syms(list(any()), xac_strlist()) -> xac_strlist().
xac_mac_scan_eval_syms(Stk, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Out;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_car(It),
            Lex = al_cdr(It),
            case is_atom(E) of
                true -> Sn = string:lowercase(al_str(E)),
                case maps:is_key(Sn, Lex) of
                    true -> xac_mac_scan_eval_syms(Rem, Out);
                    false -> xac_mac_scan_eval_syms(Rem, al_cons(Sn, Out))
                end;
                false -> case (not (is_list(E) andalso E =/= [])) of
                    true -> xac_mac_scan_eval_syms(Rem, Out);
                    false -> case (not is_atom(al_car(E))) of
                        true -> xac_mac_scan_eval_syms(xac_mac_push_lex(E, Lex, Rem), Out);
                        false -> Hd = al_car(E),
                        Args = al_cdr(E),
                        Hn = string:lowercase(al_str(al_car(E))),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> xac_mac_scan_eval_syms(Rem, Out);
                            false -> case ((Hn =:= "quasiquote") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_null(al_cdr(Args))) of
                                true -> xac_mac_scan_eval_syms(xac_mac_push_qq_unq([al_cons(al_car(Args), 0)], Lex, Rem), Out);
                                false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                    (is_list(Args) andalso Args =/= [])) of
                                    true -> Pr = xac_mac_scan_let_bnds(al_car(Args), Lex, Lex, (Hn =:= "let*"), Rem, Out),
                                    xac_mac_scan_eval_syms(xac_mac_push_lex(al_cdr(Args), al_at(Pr, 1), al_at(Pr, 0)), al_at(Pr, 2));
                                    false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args))) of
                                        true -> Nlex = xac_mac_bind_ps(al_car(Args), Lex),
                                        xac_mac_scan_eval_syms(
                                            al_cons(al_cons(al_car(al_cdr(Args)), Lex), xac_mac_push_lex(al_cdr(al_cdr(Args)), Nlex, Rem)),
                                            Out
                                        );
                                        false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> Nlex_1 = xac_mac_bind_ps(al_car(Args), Lex),
                                            Pm = xac_mac_scan_param_meta(al_car(Args), Nlex_1, Rem, Out),
                                            Aft0 = al_cdr(Args),
                                            HasRet = case (is_list(Aft0) andalso Aft0 =/= []) of
                                                true ->
                                                    case al_truthy(xac_arrow_sym_p(al_car(Aft0))) of
                                                        true ->
                                                            al_pairp(al_cdr(Aft0));
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end,
                                            Out1 = case al_truthy(HasRet) of
                                                true -> xac_mac_all_syms([al_car(al_cdr(Aft0))], al_cdr(Pm));
                                                false -> al_cdr(Pm)
                                            end,
                                            Stk1 = case (al_truthy(HasRet) andalso
                                                al_pairp(al_car(al_cdr(Aft0))) andalso
                                                al_pairp(al_cdr(al_car(al_cdr(Aft0))))) of
                                                true -> al_cons(al_cons(al_car(al_cdr(al_car(al_cdr(Aft0)))), al_put(Nlex_1, "result", true)), al_car(Pm));
                                                false -> al_car(Pm)
                                            end,
                                            Aft1 = case al_truthy(HasRet) of
                                                true -> al_cdr(al_cdr(Aft0));
                                                false -> Aft0
                                            end,
                                            Body = xac_skip_cap_spec(Aft1),
                                            xac_mac_scan_eval_syms(xac_mac_push_lex(Body, Nlex_1, Stk1), Out1);
                                            false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> xac_mac_scan_eval_syms(
                                                    al_cons(al_cons(al_car(Args), Lex), xac_mac_scan_case_cls(al_cdr(Args), Lex, Rem)),
                                                    Out
                                                );
                                                false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                                    true -> xac_mac_scan_eval_syms(
                                                        al_cons(al_cons(al_car(Args), Lex), xac_mac_scan_match_cls(al_cdr(Args), nil, Lex, Rem)),
                                                        Out
                                                    );
                                                    false -> case (Hn =:= "recv-match") of
                                                        true -> xac_mac_scan_eval_syms(xac_mac_scan_match_cls(Args, true, Lex, Rem), Out);
                                                        false -> xac_mac_scan_eval_syms(al_cons(al_cons(Hd, Lex), xac_mac_push_lex(Args, Lex, Rem)), Out)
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

%% Add lowercased symbols from an `(export ...)` or `:only (...)` list into an `xac-StrSet`.
% local
% -spec xac_mac_add_sym_list(any(), xac_strset()) -> xac_strset().
xac_mac_add_sym_list(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            S = al_car(Xs),
            xac_mac_add_sym_list(
                al_cdr(Xs),
                case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
                    true -> al_put(Acc, string:lowercase(al_str(S)), true);
                    false -> Acc
                end
            )
    end.

%% Collect all names defined inside one module body (used for local def sets and `(export *)` resolution).
% local
% -spec xac_mac_mod_def_set(any(), xac_strset(), xac_strset()) -> {xac_strset(), xac_strset()}.
xac_mac_mod_def_set(Body, Defs, Typs) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> al_cons(Defs, Typs);
        false ->
            F = al_car(Body),
            case ((not (is_list(F) andalso F =/= [])) orelse
                (not is_atom(al_car(F))) orelse
                (not al_pairp(al_cdr(F)))) of
                true -> xac_mac_mod_def_set(al_cdr(Body), Defs, Typs);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "def") orelse
                        (Hn =:= "def-") orelse
                        (Hn =:= "defun") orelse
                        (Hn =:= "defun-local") orelse
                        (Hn =:= "defmacro")) of
                        true -> Nm = xac_macro_hdr_name(al_car(al_cdr(F))),
                        xac_mac_mod_def_set(
                            al_cdr(Body),
                            case al_truthy(Nm) of
                                true -> al_put(Defs, Nm, true);
                                false -> Defs
                            end,
                            Typs
                        );
                        false -> case (Hn =:= "type") of
                            true -> Tn = xac_macro_hdr_name(al_car(al_cdr(F))),
                            xac_mac_mod_def_set(
                                al_cdr(Body),
                                case al_truthy(Tn) of
                                    true -> al_put(Defs, Tn, true);
                                    false -> Defs
                                end,
                                case al_truthy(Tn) of
                                    true -> al_put(Typs, Tn, true);
                                    false -> Typs
                                end
                            );
                            false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                true -> Sn = xac_macro_hdr_name(al_car(al_cdr(F))),
                                D1 = case al_truthy(Sn) of
                                    true -> al_put(al_put(al_put(Defs, Sn, true), ("make-" ++ Sn), true), (Sn ++ "-p"), true);
                                    false -> Defs
                                end,
                                D2 = case al_truthy(Sn) of
                                    true ->
                                        case xac_macro_add_struct_fields(Sn, al_cdr(al_cdr(F)), D1) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                D1
                                        end;
                                    false -> D1
                                end,
                                xac_mac_mod_def_set(
                                    al_cdr(Body),
                                    D2,
                                    case al_truthy(Sn) of
                                        true -> al_put(Typs, Sn, true);
                                        false -> Typs
                                    end
                                );
                                false -> case (Hn =:= "data") of
                                    true -> Dn = xac_macro_hdr_name(al_car(al_cdr(F))),
                                    D1_1 = case al_truthy(Dn) of
                                        true -> al_put(al_put(Defs, Dn, true), (Dn ++ "-p"), true);
                                        false -> Defs
                                    end,
                                    Pr = case al_truthy(Dn) of
                                        true -> xac_macro_add_data_vars_ex(al_cdr(al_cdr(F)), D1_1, #{});
                                        false -> nil
                                    end,
                                    D2_1 = case al_truthy(Pr) of
                                        true -> al_car(Pr);
                                        false -> D1_1
                                    end,
                                    xac_mac_mod_def_set(
                                        al_cdr(Body),
                                        D2_1,
                                        case al_truthy(Dn) of
                                            true -> al_put(Typs, Dn, true);
                                            false -> Typs
                                        end
                                    );
                                    false -> case (Hn =:= "trait") of
                                        true -> Tn_1 = xac_macro_hdr_name(al_car(al_cdr(F))),
                                        D1_2 = case al_truthy(Tn_1) of
                                            true -> al_put(Defs, Tn_1, true);
                                            false -> Defs
                                        end,
                                        D2_2 = case al_truthy(Tn_1) of
                                            true ->
                                                case xac_macro_add_trait_methods(al_cdr(al_cdr(F)), D1_2) of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        D1_2
                                                end;
                                            false -> D1_2
                                        end,
                                        xac_mac_mod_def_set(al_cdr(Body), D2_2, Typs);
                                        false -> xac_mac_mod_def_set(al_cdr(Body), Defs, Typs)
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Collect exported names of a dependency `(module dname ...)` form into an `xac-StrSet`.
% local
% -spec xac_mac_mod_exports(any(), xac_strset(), xac_strset()) -> xac_strset().
xac_mac_mod_exports(Body, AllDefs, Exps) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Exps;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "export")) of
                true ->
                    Syms = al_cdr(F),
                    case ((is_list(Syms) andalso Syms =/= []) andalso
                        is_atom(al_car(Syms)) andalso
                        (al_str(al_car(Syms)) =:= "*")) of
                        true -> AllDefs;
                        false -> xac_mac_mod_exports(al_cdr(Body), AllDefs, xac_mac_add_sym_list(Syms, Exps))
                    end;
                false -> xac_mac_mod_exports(al_cdr(Body), AllDefs, Exps)
            end
    end.

%% Check whether an `(import mod ...)` clause is unqualified (no `:as`), returning `(cons t only-list-or-nil)` or `nil`.
% local
% -spec xac_mac_unqual_imp_opts(any(), any()) -> any().
xac_mac_unqual_imp_opts(Opts, Only) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> al_cons(true, Only);
        false -> case (not (is_list(Opts) andalso Opts =/= [])) of
            true -> nil;
            false -> case (not is_atom(al_car(Opts))) of
                true -> nil;
                false -> K = string:lowercase(al_str(al_car(Opts))),
                case (K =:= ":as") of
                    true -> nil;
                    false -> case ((K =:= ":only") andalso al_pairp(al_cdr(Opts))) of
                        true -> xac_mac_unqual_imp_opts(al_cdr(al_cdr(Opts)), al_car(al_cdr(Opts)));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Put every key from `src` into `dst`.
% local
% -spec xac_mac_union_set(xac_strlist(), xac_strset()) -> xac_strset().
xac_mac_union_set(Ks, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xac_mac_union_set(al_cdr(Ks), al_put(Dst, al_car(Ks), true))
    end.

%% Index struct generated accessors/updaters into `vmap` pointing to the defining `struct` form.
% local
% -spec xac_mac_put_struct_vmap(string(), list(any()), any(), #{string() => any()}) -> #{string() => any()}.
xac_mac_put_struct_vmap(Sname, Stk, F, Vmap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Vmap;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xac_mac_put_struct_vmap(Sname, Rem, F, Vmap);
                false -> case is_atom(X) of
                    true -> Fn = string:lowercase(al_str(X)),
                    xac_mac_put_struct_vmap(
                        Sname,
                        Rem,
                        F,
                        al_put(al_put(Vmap, (Sname ++ "-" ++ Fn), F), (Sname ++ "-with-" ++ Fn), F)
                    );
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xac_mac_put_struct_vmap(Sname, [al_car(X) | al_cons(al_cdr(X), Rem)], F, Vmap);
                        false -> xac_mac_put_struct_vmap(Sname, Rem, F, Vmap)
                    end
                end
            end
    end.

%% Index data variant constructors/predicates into `vmap` pointing to the defining `data` form.
% local
% -spec xac_mac_put_data_vmap(any(), any(), #{string() => any()}) -> #{string() => any()}.
xac_mac_put_data_vmap(Vars, F, Vmap) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Vmap;
        false ->
            V = al_car(Vars),
            Vs = case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> V
            end,
            V1 = case (is_atom(Vs) andalso (not (Vs =:= nil orelse Vs =:= []))) of
                true ->
                    Vn = string:lowercase(al_str(Vs)),
                    al_put(al_put(Vmap, Vn, F), (Vn ++ "-p"), F);
                false -> Vmap
            end,
            xac_mac_put_data_vmap(al_cdr(Vars), F, V1)
    end.

%% Index target module macros, local+imported defs, pure helper value map, and type map in one body pass.
% local
% -spec xac_mac_index_target(any(), #{string() => xac_strset()}, list(any()), xac_strset(), xac_strset(), #{string() => any()}, #{string() => any()}) -> any().
xac_mac_index_target(Body, DepExps, Macs, Mset, Defs, Vmap, Tmap) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> al_vec([lists:reverse(Macs), Mset, Defs, Vmap, Tmap]);
        false ->
            F = al_car(Body),
            case ((not (is_list(F) andalso F =/= [])) orelse
                (not is_atom(al_car(F))) orelse
                (not al_pairp(al_cdr(F)))) of
                true -> xac_mac_index_target(al_cdr(Body), DepExps, Macs, Mset, Defs, Vmap, Tmap);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "defmacro") of
                        true -> Mn = xac_macro_hdr_name(al_car(al_cdr(F))),
                        xac_mac_index_target(
                            al_cdr(Body),
                            DepExps,
                            al_cons(F, Macs),
                            case al_truthy(Mn) of
                                true -> al_put(Mset, Mn, true);
                                false -> Mset
                            end,
                            case al_truthy(Mn) of
                                true -> al_put(Defs, Mn, true);
                                false -> Defs
                            end,
                            Vmap,
                            Tmap
                        );
                        false -> case (Hn =:= "import") of
                            true -> Dn = case is_atom(al_car(al_cdr(F))) of
                                true -> string:lowercase(al_str(al_car(al_cdr(F))));
                                false -> nil
                            end,
                            Uo = case al_truthy(Dn) of
                                true -> xac_mac_unqual_imp_opts(al_cdr(al_cdr(F)), nil);
                                false -> nil
                            end,
                            Defs1 = case (Uo =:= nil orelse Uo =:= []) of
                                true -> Defs;
                                false -> case (not al_null(al_cdr(Uo))) of
                                    true -> xac_mac_add_sym_list(al_cdr(Uo), Defs);
                                    false -> case (al_truthy(Dn) andalso maps:is_key(Dn, DepExps)) of
                                        true -> xac_mac_union_set(maps:keys(maps:get(Dn, DepExps, nil)), Defs);
                                        false -> Defs
                                    end
                                end
                            end,
                            xac_mac_index_target(al_cdr(Body), DepExps, Macs, Mset, Defs1, Vmap, Tmap);
                            false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                true -> Nm = xac_macro_hdr_name(al_car(al_cdr(F))),
                                xac_mac_index_target(
                                    al_cdr(Body),
                                    DepExps,
                                    Macs,
                                    Mset,
                                    case al_truthy(Nm) of
                                        true -> al_put(Defs, Nm, true);
                                        false -> Defs
                                    end,
                                    case (al_truthy(Nm) andalso (xac_proper_list_len_loop(F, 0) >= 4)) of
                                        true -> al_put(Vmap, Nm, F);
                                        false -> Vmap
                                    end,
                                    Tmap
                                );
                                false -> case (Hn =:= "type") of
                                    true -> Tn = xac_macro_hdr_name(al_car(al_cdr(F))),
                                    xac_mac_index_target(
                                        al_cdr(Body),
                                        DepExps,
                                        Macs,
                                        Mset,
                                        case al_truthy(Tn) of
                                            true -> al_put(Defs, Tn, true);
                                            false -> Defs
                                        end,
                                        Vmap,
                                        case al_truthy(Tn) of
                                            true -> al_put(Tmap, Tn, F);
                                            false -> Tmap
                                        end
                                    );
                                    false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                        true -> Sn = xac_macro_hdr_name(al_car(al_cdr(F))),
                                        D1 = case al_truthy(Sn) of
                                            true -> al_put(al_put(al_put(Defs, Sn, true), ("make-" ++ Sn), true), (Sn ++ "-p"), true);
                                            false -> Defs
                                        end,
                                        D2 = case al_truthy(Sn) of
                                            true ->
                                                case xac_macro_add_struct_fields(Sn, al_cdr(al_cdr(F)), D1) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        D1
                                                end;
                                            false -> D1
                                        end,
                                        V1 = case al_truthy(Sn) of
                                            true ->
                                                xac_mac_put_struct_vmap(
                                                    Sn,
                                                    al_cdr(al_cdr(F)),
                                                    F,
                                                    al_put(al_put(Vmap, ("make-" ++ Sn), F), (Sn ++ "-p"), F)
                                                );
                                            false -> Vmap
                                        end,
                                        xac_mac_index_target(
                                            al_cdr(Body),
                                            DepExps,
                                            Macs,
                                            Mset,
                                            D2,
                                            V1,
                                            case al_truthy(Sn) of
                                                true -> al_put(Tmap, Sn, F);
                                                false -> Tmap
                                            end
                                        );
                                        false -> case (Hn =:= "data") of
                                            true -> Dn_1 = xac_macro_hdr_name(al_car(al_cdr(F))),
                                            D1_1 = case al_truthy(Dn_1) of
                                                true -> al_put(al_put(Defs, Dn_1, true), (Dn_1 ++ "-p"), true);
                                                false -> Defs
                                            end,
                                            Pr = case al_truthy(Dn_1) of
                                                true -> xac_macro_add_data_vars_ex(al_cdr(al_cdr(F)), D1_1, #{});
                                                false -> nil
                                            end,
                                            D2_1 = case al_truthy(Pr) of
                                                true -> al_car(Pr);
                                                false -> D1_1
                                            end,
                                            V1_1 = case al_truthy(Dn_1) of
                                                true -> xac_mac_put_data_vmap(al_cdr(al_cdr(F)), F, al_put(Vmap, (Dn_1 ++ "-p"), F));
                                                false -> Vmap
                                            end,
                                            xac_mac_index_target(
                                                al_cdr(Body),
                                                DepExps,
                                                Macs,
                                                Mset,
                                                D2_1,
                                                V1_1,
                                                case al_truthy(Dn_1) of
                                                    true -> al_put(Tmap, Dn_1, F);
                                                    false -> Tmap
                                                end
                                            );
                                            false -> case (Hn =:= "trait") of
                                                true -> Tn_1 = xac_macro_hdr_name(al_car(al_cdr(F))),
                                                D1_2 = case al_truthy(Tn_1) of
                                                    true -> al_put(Defs, Tn_1, true);
                                                    false -> Defs
                                                end,
                                                D2_2 = case al_truthy(Tn_1) of
                                                    true ->
                                                        case xac_macro_add_trait_methods(al_cdr(al_cdr(F)), D1_2) of
                                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                            _ ->
                                                                D1_2
                                                        end;
                                                    false -> D1_2
                                                end,
                                                xac_mac_index_target(al_cdr(Body), DepExps, Macs, Mset, D2_2, Vmap, Tmap);
                                                false -> xac_mac_index_target(al_cdr(Body), DepExps, Macs, Mset, Defs, Vmap, Tmap)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Collect symbols from `all-s` that appear in `vmap` (ADT constructors) or `tmap` (local types).
% local
% -spec xac_mac_filter_local_refs(xac_strlist(), #{string() => any()}, #{string() => any()}, xac_strlist()) -> xac_strlist().
xac_mac_filter_local_refs(AllS, Vmap, Tmap, Acc) ->
    case (AllS =:= nil orelse AllS =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(AllS),
            case (maps:is_key(Nm, Tmap) orelse
                (maps:is_key(Nm, Vmap) andalso
                    al_truthy(begin
                        Hf = maps:get(Nm, Vmap, nil),
                        ((is_list(Hf) andalso Hf =/= []) andalso
                            is_atom(al_car(Hf)) andalso
                            (string:lowercase(al_str(al_car(Hf))) =:= "data"))
                    end))) of
                true -> xac_mac_filter_local_refs(al_cdr(AllS), Vmap, Tmap, al_cons(Nm, Acc));
                false -> xac_mac_filter_local_refs(al_cdr(AllS), Vmap, Tmap, Acc)
            end
    end.

%% Test whether any symbol in `xs` is present in `sset`.
% local
% -spec xac_mac_any_in_set_p(xac_strlist(), xac_strset()) -> boolean().
xac_mac_any_in_set_p(Xs, Sset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Xs), Sset) of
            true -> true;
            false -> xac_mac_any_in_set_p(al_cdr(Xs), Sset)
        end
    end.

%% Check whether any `defmacro` in `macs` is multi-wave (evaluates another module macro or mentions `defmacro`).
% local
% -spec xac_mac_any_multi_wave_p(list(any()), xac_strset()) -> boolean().
xac_mac_any_multi_wave_p(Macs, Mset) ->
    case (Macs =:= nil orelse Macs =:= []) of
        true -> nil;
        false ->
            Mf = al_car(Macs),
            case (xac_proper_list_len_loop(Mf, 0) < 4) of
                true -> true;
                false ->
                    Ps = al_nth(2, Mf),
                    Body = al_cdr(al_cdr(al_cdr(Mf))),
                    Mlex = xac_mac_bind_ps(Ps, #{}),
                    Esyms = xac_mac_scan_eval_syms(xac_mac_push_lex(Body, Mlex, nil), nil),
                    AllS = xac_mac_all_syms([Body], nil),
                    case (al_truthy(xac_mac_any_in_set_p(Esyms, Mset)) orelse
                        al_truthy(xac_str_list_contains_p(AllS, "defmacro"))) of
                        true -> true;
                        false -> xac_mac_any_multi_wave_p(al_cdr(Macs), Mset)
                    end
            end
    end.

%% Extract all compile-time referenced symbols (evaluated body, param/return types & refinements) of a module helper form.
%% When `multi-wave` is true, include all symbols in the helper body so quoted Wave-2 code cannot bypass conflict checks.
% local
% -spec xac_mac_helper_syms(any(), #{string() => any()}, #{string() => any()}, boolean()) -> xac_strlist().
xac_mac_helper_syms(Hf, Vmap, Tmap, MultiWave) ->
    Hhd = string:lowercase(al_str(al_car(Hf))),
    case ((Hhd =:= "struct") orelse
        (Hhd =:= "defstruct") orelse
        (Hhd =:= "data") orelse
        (Hhd =:= "type")) of
        true -> xac_mac_all_syms([al_cdr(al_cdr(Hf))], nil);
        false -> case (((Hhd =:= "def") orelse
                (Hhd =:= "defun") orelse
                (Hhd =:= "def-") orelse
                (Hhd =:= "defun-local")) andalso
            (xac_proper_list_len_loop(Hf, 0) >= 4)) of
            true -> Ps = al_nth(2, Hf),
            Hlex = xac_mac_bind_ps(Ps, #{}),
            Pm = xac_mac_scan_param_meta(Ps, Hlex, nil, nil),
            Rest0 = al_cdr(al_cdr(al_cdr(Hf))),
            HasRet = case (is_list(Rest0) andalso Rest0 =/= []) of
                true ->
                    case al_truthy(xac_arrow_sym_p(al_car(Rest0))) of
                        true ->
                            al_pairp(al_cdr(Rest0));
                        false -> nil
                    end;
                false -> nil
            end,
            Out1 = case al_truthy(HasRet) of
                true -> xac_mac_all_syms([al_car(al_cdr(Rest0))], al_cdr(Pm));
                false -> al_cdr(Pm)
            end,
            Stk1 = case (al_truthy(HasRet) andalso
                al_pairp(al_car(al_cdr(Rest0))) andalso
                al_pairp(al_cdr(al_car(al_cdr(Rest0))))) of
                true -> al_cons(al_cons(al_car(al_cdr(al_car(al_cdr(Rest0)))), al_put(Hlex, "result", true)), al_car(Pm));
                false -> al_car(Pm)
            end,
            Rest1 = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(Rest0));
                false -> Rest0
            end,
            Hbody = xac_skip_cap_spec(Rest1),
            Es = xac_mac_scan_eval_syms(xac_mac_push_lex(Hbody, Hlex, Stk1), Out1),
            AllB = xac_mac_all_syms([Hbody], nil),
            case al_truthy(MultiWave) of
                true -> (AllB ++ Es);
                false -> xac_mac_filter_local_refs(AllB, Vmap, Tmap, Es)
            end;
            false -> nil
        end
    end.

%% Collect initial compile-time symbol roots from all `defmacro` bodies in `macs`.
% local
% -spec xac_mac_macro_roots(list(any()), #{string() => any()}, #{string() => any()}, boolean(), xac_strlist()) -> xac_strlist().
xac_mac_macro_roots(Macs, Vmap, Tmap, MultiWave, Acc) ->
    case (Macs =:= nil orelse Macs =:= []) of
        true -> Acc;
        false ->
            Mf = al_car(Macs),
            case (xac_proper_list_len_loop(Mf, 0) < 4) of
                true -> xac_mac_macro_roots(al_cdr(Macs), Vmap, Tmap, MultiWave, xac_mac_all_syms([Mf], Acc));
                false ->
                    Ps = al_nth(2, Mf),
                    Body = al_cdr(al_cdr(al_cdr(Mf))),
                    Mlex = xac_mac_bind_ps(Ps, #{}),
                    Esyms = xac_mac_scan_eval_syms(xac_mac_push_lex(Body, Mlex, nil), nil),
                    AllS = xac_mac_all_syms([Body], nil),
                    Acc1 = case al_truthy(MultiWave) of
                        true -> (AllS ++ Acc);
                        false -> xac_mac_filter_local_refs(AllS, Vmap, Tmap, (Esyms ++ Acc))
                    end,
                    xac_mac_macro_roots(al_cdr(Macs), Vmap, Tmap, MultiWave, Acc1)
            end
    end.

%% Follow reachable module-internal macro helpers and return true iff any genuinely free compile-time symbol hits
%% `amb-all`; if a reachable helper calls another module macro (indirect multi-wave), restart conservatively.
% local
% -spec xac_mac_reach_conflict_loop(xac_strlist(), list(any()), xac_strset(), xac_strset(), #{string() => any()}, #{string() => any()}, xac_strset(), boolean(), xac_strset()) -> boolean().
xac_mac_reach_conflict_loop(Todo, Macs, Mset, MDefs, Vmap, Tmap, AmbAll, MultiWave, Seen) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> nil;
        false ->
            Nm = al_car(Todo),
            Rem = al_cdr(Todo),
            case ((string_find(Nm, "/", 0) >= 0) orelse maps:is_key(Nm, Seen)) of
                true -> xac_mac_reach_conflict_loop(Rem, Macs, Mset, MDefs, Vmap, Tmap, AmbAll, MultiWave, Seen);
                false -> case ((not al_truthy(MultiWave)) andalso maps:is_key(Nm, Mset)) of
                    true -> xac_mac_reach_conflict_loop(
                        xac_mac_macro_roots(Macs, Vmap, Tmap, true, nil),
                        Macs,
                        Mset,
                        MDefs,
                        Vmap,
                        Tmap,
                        AmbAll,
                        true,
                        #{}
                    );
                    false -> case (not maps:is_key(Nm, MDefs)) of
                        true -> case maps:is_key(Nm, AmbAll) of
                            true -> true;
                            false ->
                                xac_mac_reach_conflict_loop(
                                    Rem,
                                    Macs,
                                    Mset,
                                    MDefs,
                                    Vmap,
                                    Tmap,
                                    AmbAll,
                                    MultiWave,
                                    al_put(Seen, Nm, true)
                                )
                        end;
                        false -> S1 = al_put(Seen, Nm, true),
                        T1 = case maps:is_key(Nm, Vmap) of
                            true -> (xac_mac_helper_syms(maps:get(Nm, Vmap, nil), Vmap, Tmap, MultiWave) ++ Rem);
                            false -> Rem
                        end,
                        T2 = case maps:is_key(Nm, Tmap) of
                            true -> (xac_mac_helper_syms(maps:get(Nm, Tmap, nil), Vmap, Tmap, MultiWave) ++ T1);
                            false -> T1
                        end,
                        xac_mac_reach_conflict_loop(T2, Macs, Mset, MDefs, Vmap, Tmap, AmbAll, MultiWave, S1)
                    end
                end
            end
    end.

%% Check whether any `(struct ...)`/`(defstruct ...)` field spec in `body` references an ambient type not defined locally.
% local
% -spec xac_mac_struct_type_conflict_p(any(), xac_strset(), xac_strset()) -> boolean().
xac_mac_struct_type_conflict_p(Body, LocalTyps, AmbTyps) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> nil;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_truthy(begin
                    Hn = string:lowercase(al_str(al_car(F))),
                    ((Hn =:= "struct") orelse (Hn =:= "defstruct"))
                end) andalso
                al_pairp(al_cdr(F))) of
                true ->
                    Syms = xac_mac_all_syms([al_cdr(al_cdr(F))], nil),
                    case al_truthy(xac_mac_any_outside_p(Syms, LocalTyps, AmbTyps)) of
                        true -> true;
                        false -> xac_mac_struct_type_conflict_p(al_cdr(Body), LocalTyps, AmbTyps)
                    end;
                false -> xac_mac_struct_type_conflict_p(al_cdr(Body), LocalTyps, AmbTyps)
            end
    end.

%% Return true iff any symbol in `syms` is in `target` and NOT in `local`.
% local
% -spec xac_mac_any_outside_p(xac_strlist(), xac_strset(), xac_strset()) -> boolean().
xac_mac_any_outside_p(Syms, Local, Target) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> nil;
        false ->
            S = al_car(Syms),
            case (maps:is_key(S, Target) andalso (not maps:is_key(S, Local))) of
                true -> true;
                false -> xac_mac_any_outside_p(al_cdr(Syms), Local, Target)
            end
    end.

%% Check whether any `match`/`recv-match` pattern in `stk` mentions an ambient nullary ADT variant not defined in `m-defs`.
% local
% -spec xac_mac_match_nullary_conflict_p(list(any()), xac_strset(), xac_strset()) -> boolean().
xac_mac_match_nullary_conflict_p(Stk, MDefs, AmbNulls) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xac_mac_match_nullary_conflict_p(Rem, MDefs, AmbNulls);
                false ->
                    Hd = al_car(X),
                    case (is_atom(Hd) andalso
                        al_truthy(begin
                            Hn = string:lowercase(al_str(Hd)),
                            ((Hn =:= "match") orelse (Hn =:= "recv-match"))
                        end)) of
                        true ->
                            Cls = case (string:lowercase(al_str(Hd)) =:= "match") of
                                true ->
                                    case al_pairp(al_cdr(X)) of
                                        true -> al_cdr(al_cdr(X));
                                        false -> nil
                                    end;
                                false -> al_cdr(X)
                            end,
                            case al_truthy(xac_mac_match_cls_nullary_p(Cls, MDefs, AmbNulls)) of
                                true -> true;
                                false -> xac_mac_match_nullary_conflict_p(xac_mac_push_any(al_cdr(X), Rem), MDefs, AmbNulls)
                            end;
                        false -> xac_mac_match_nullary_conflict_p([Hd | al_cons(al_cdr(X), Rem)], MDefs, AmbNulls)
                    end
            end
    end.

%% Check clause heads of one `match`/`recv-match` against `amb-nulls` (ignoring local defs).
% local
% -spec xac_mac_match_cls_nullary_p(any(), xac_strset(), xac_strset()) -> boolean().
xac_mac_match_cls_nullary_p(Cls, MDefs, AmbNulls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xac_mac_any_outside_p(xac_mac_all_syms([al_car(Cl)], nil), MDefs, AmbNulls))) of
                true -> true;
                false -> xac_mac_match_cls_nullary_p(al_cdr(Cls), MDefs, AmbNulls)
            end
    end.

%% Parse a single-module part once (reusing cached forms in slot 4 when present) into `#(mod-form typ-conflict-p dname exps)` or nil.
% local
% -spec xac_mac_part_meta(string(), any(), xac_strset()) -> any().
xac_mac_part_meta(Src, CachedForms, AmbTyps) ->
    R = case (not (CachedForms =:= nil orelse CachedForms =:= [])) of
        true -> al_cons(true, CachedForms);
        false -> xac_parse_lisp(Src)
    end,
    Forms = case al_truthy(al_car(R)) of
        true -> al_cdr(R);
        false -> nil
    end,
    M = case ((is_list(Forms) andalso Forms =/= []) andalso al_null(al_cdr(Forms))) of
        true -> al_car(Forms);
        false -> nil
    end,
    case ((not (is_list(M) andalso M =/= [])) orelse
        (not is_atom(al_car(M))) orelse
        (not (string:lowercase(al_str(al_car(M))) =:= "module")) orelse
        (not al_pairp(al_cdr(M))) orelse
        (not is_atom(al_car(al_cdr(M))))) of
        true -> nil;
        false ->
            Body = al_cdr(al_cdr(M)),
            Dt = xac_mac_mod_def_set(Body, #{}, #{}),
            Tconf = case (al_len(AmbTyps) > 0) of
                true ->
                    xac_mac_struct_type_conflict_p(Body, al_cdr(Dt), AmbTyps);
                false -> nil
            end,
            Dname = string:lowercase(al_str(al_car(al_cdr(M)))),
            Exps = xac_mac_mod_exports(Body, al_car(Dt), #{}),
            al_vec([M, Tconf, Dname, Exps])
    end.

%% Check whether target `part` (and its clean dependency closure `deps`) can observe any ambient top-level declaration in `amb`,
%% reusing per-module parsed metadata in O(M) instead of re-parsing concatenated closures.
% local
% -spec xac_macro_part_conflicts_p(any(), #{string() => xac_strset()}, any()) -> boolean().
xac_macro_part_conflicts_p(Part, DepExps, Amb) ->
    AmbAll = al_at(Amb, 0),
    AmbTyps = al_at(Amb, 1),
    AmbNulls = al_at(Amb, 2),
    case (al_len(AmbAll) =:= 0) of
        true -> nil;
        false ->
            Pm = xac_mac_part_meta(al_cdr(al_at(Part, 0)), al_vec_get_or(Part, 4, nil), AmbTyps),
            case ((Pm =:= nil orelse Pm =:= []) orelse al_truthy(al_at(Pm, 1))) of
                true -> true;
                false ->
                    Body = al_cdr(al_cdr(al_at(Pm, 0))),
                    Idx = xac_mac_index_target(Body, DepExps, nil, #{}, #{}, #{}, #{}),
                    Macs = al_at(Idx, 0),
                    Mset = al_at(Idx, 1),
                    MDefs = al_at(Idx, 2),
                    Vmap = al_at(Idx, 3),
                    Tmap = al_at(Idx, 4),
                    case case (al_len(AmbNulls) > 0) of
                        true ->
                            xac_mac_match_nullary_conflict_p(Body, MDefs, AmbNulls);
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            begin
                                Mw = xac_mac_any_multi_wave_p(Macs, Mset),
                                Roots = xac_mac_macro_roots(Macs, Vmap, Tmap, Mw, nil),
                                xac_mac_reach_conflict_loop(Roots, Macs, Mset, MDefs, Vmap, Tmap, AmbAll, Mw, #{})
                            end
                    end
            end
    end.

%% Order a target's clean dependency closure and accumulate cached `dep-exps` (returning `'conflict` on any bypassed or type-conflicting dep).
% local
% -spec xac_macro_deps_loop(list(any()), #{string() => any()}, xac_strset(), xac_strset(), list(xac_strpair()), #{string() => xac_strset()}, xac_strset(), boolean()) -> xac_tagged(any()).
xac_macro_deps_loop(Pending, CleanDeps, ConflictDeps, Seen, Acc, DepExps, AmbTyps, NeedExps) ->
    case (Pending =:= nil orelse Pending =:= []) of
        true -> [ok | al_cons(lists:reverse(Acc), DepExps)];
        false ->
            Item = al_car(Pending),
            Rest = al_cdr(Pending),
            case (is_list(Item) andalso Item =/= []) of
                true -> xac_macro_deps_loop(
                    Rest,
                    CleanDeps,
                    ConflictDeps,
                    Seen,
                    al_cons(Item, Acc),
                    DepExps,
                    AmbTyps,
                    NeedExps
                );
                false -> case maps:is_key(Item, Seen) of
                    true -> xac_macro_deps_loop(Rest, CleanDeps, ConflictDeps, Seen, Acc, DepExps, AmbTyps, NeedExps);
                    false -> case maps:is_key(Item, ConflictDeps) of
                        true -> [conflict];
                        false -> case maps:is_key(Item, CleanDeps) of
                            true -> Dep = maps:get(Item, CleanDeps, nil),
                            Dm = case al_truthy(NeedExps) of
                                true ->
                                    case al_at(Dep, 2) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xac_mac_part_meta(al_cdr(al_at(Dep, 0)), al_at(Dep, 3), AmbTyps)
                                    end;
                                false -> nil
                            end,
                            case (al_truthy(NeedExps) andalso ((Dm =:= nil orelse Dm =:= []) orelse al_truthy(al_at(Dm, 1)))) of
                                true -> [conflict];
                                false ->
                                    xac_macro_deps_loop(
                                        (al_at(Dep, 1) ++ al_cons(al_at(Dep, 0), Rest)),
                                        CleanDeps,
                                        ConflictDeps,
                                        al_put(Seen, Item, true),
                                        Acc,
                                        case al_truthy(NeedExps) of
                                            true -> al_put(DepExps, al_at(Dm, 2), al_at(Dm, 3));
                                            false -> DepExps
                                        end,
                                        AmbTyps,
                                        NeedExps
                                    )
                            end;
                            false -> [miss]
                        end
                    end
                end
            end
    end.

%% Build `(cons input dep-exps)` for a target module, `'conflict` on caller shadowing, or `nil` when closure is incomplete.
% local
% -spec xac_macro_module_input_ex(any(), #{string() => any()}, xac_strset(), any()) -> any().
xac_macro_module_input_ex(Part, CleanDeps, ConflictDeps, Amb) ->
    case al_truthy(al_at(Part, 3)) of
        true ->
            Imports = al_at(Part, 2),
            Pair = al_at(Part, 0),
            NeedExps = (al_len(al_at(Amb, 0)) > 0),
            case (Imports =:= nil orelse Imports =:= []) of
                true -> al_cons(al_cdr(Pair), #{});
                false ->
                    Deps = xac_macro_deps_loop(Imports, CleanDeps, ConflictDeps, #{}, nil, #{}, al_at(Amb, 1), NeedExps),
                    case (al_car(Deps) =:= ok) of
                        true -> al_cons(xac_concat_pair_contents_loop((al_car(al_cdr(Deps)) ++ [Pair]), nil), al_cdr(al_cdr(Deps)));
                        false -> case (al_car(Deps) =:= conflict) of
                            true -> conflict;
                            false -> nil
                        end
                    end
            end;
        false -> nil
    end.

%% Only a single macro-free module with the target name can replace one source pair in the bundle.
% local
% -spec xac_macro_module_output_p(string(), string()) -> boolean().
xac_macro_module_output_p(Out, Name) ->
    case (not al_truthy(xac_may_have_defmacro_p(Out))) of
        true ->
            begin
                R = xac_parse_lisp(Out),
                Forms = al_cdr(R),
                Form = case (is_list(Forms) andalso Forms =/= []) of
                    true -> al_car(Forms);
                    false -> nil
                end,
                case al_truthy(al_car(R)) of
                    true ->
                        ((is_list(Form) andalso Form =/= []) andalso
                            al_null(al_cdr(Forms)) andalso
                            (al_car(Form) =:= module) andalso
                            al_pairp(al_cdr(Form)) andalso
                            is_atom(al_car(al_cdr(Form))) andalso
                            (al_str(al_car(al_cdr(Form))) =:= Name) andalso
                            (xac_proper_list_len_loop(Form, 0) >= 2));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Split leading `(import ...)`/`(export ...)` headers from body forms inside a module form.
% local
% -spec xac_mpm_split_hdrs(any(), list(any())) -> {list(any()), any()}.
xac_mpm_split_hdrs(Xs, Hdrs) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_car(Xs)) andalso
        is_atom(al_car(al_car(Xs))) andalso
        al_truthy(begin
            H = string:lowercase(al_str(al_car(al_car(Xs)))),
            ((H =:= "import") orelse (H =:= "export"))
        end)) of
        true -> xac_mpm_split_hdrs(al_cdr(Xs), al_cons(al_car(Xs), Hdrs));
        false -> al_cons(lists:reverse(Hdrs), Xs)
    end.

%% Collect lowercase names of top-level `(defmacro <name> ...)` forms in a module body.
% local
% -spec xac_mpm_collect_macs(any(), xac_strset()) -> xac_strset().
xac_mpm_collect_macs(Body, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Body),
            xac_mpm_collect_macs(
                al_cdr(Body),
                case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (string:lowercase(al_str(al_car(F))) =:= "defmacro") andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_car(al_cdr(F))) andalso
                    (not al_null(al_car(al_cdr(F))))) of
                    true -> al_put(Acc, string:lowercase(al_str(al_car(al_cdr(F)))), true);
                    false -> Acc
                end
            )
    end.

%% True when an `(export ...)` symbol list contains `*` or any macro name in `mset`.
% local
% -spec xac_mpm_exports_mac_syms_p(any(), xac_strset()) -> boolean().
xac_mpm_exports_mac_syms_p(Syms, Mset) ->
    case (not (is_list(Syms) andalso Syms =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Syms)) andalso
            (not al_null(al_car(Syms))) andalso
            al_truthy(begin
                S = string:lowercase(al_str(al_car(Syms))),
                ((S =:= "*") orelse maps:is_key(S, Mset))
            end)) of
            true -> true;
            false -> xac_mpm_exports_mac_syms_p(al_cdr(Syms), Mset)
        end
    end.

%% True when any `(export ...)` clause in `hdrs` exports `*` or a macro in `mset`.
% local
% -spec xac_mpm_hdrs_export_mac_p(list(any()), xac_strset()) -> boolean().
xac_mpm_hdrs_export_mac_p(Hdrs, Mset) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Hdrs)) andalso
            is_atom(al_car(al_car(Hdrs))) andalso
            (string:lowercase(al_str(al_car(al_car(Hdrs)))) =:= "export") andalso
            al_truthy(xac_mpm_exports_mac_syms_p(al_cdr(al_car(Hdrs)), Mset))) of
            true -> true;
            false -> xac_mpm_hdrs_export_mac_p(al_cdr(Hdrs), Mset)
        end
    end.

%% Fast in-process check matching `xa-expand-module-private-macros-source`'s `NOT_PRIVATE_MODULE` rejection using optional cached forms.
% local
% -spec xac_macro_not_private_forms_p(string(), any()) -> boolean().
xac_macro_not_private_forms_p(Src, CachedForms) ->
    R = case (not (CachedForms =:= nil orelse CachedForms =:= [])) of
        true -> al_cons(true, CachedForms);
        false -> xac_parse_lisp(Src)
    end,
    Forms = al_cdr(R),
    Mf = case (al_truthy(al_car(R)) andalso
        (is_list(Forms) andalso Forms =/= []) andalso
        al_null(al_cdr(Forms))) of
        true -> al_car(Forms);
        false -> nil
    end,
    case ((is_list(Mf) andalso Mf =/= []) andalso
        is_atom(al_car(Mf)) andalso
        (string:lowercase(al_str(al_car(Mf))) =:= "module") andalso
        al_pairp(al_cdr(Mf)) andalso
        is_atom(al_car(al_cdr(Mf)))) of
        true ->
            Sp = xac_mpm_split_hdrs(al_cdr(al_cdr(Mf)), nil),
            Mset = xac_mpm_collect_macs(al_cdr(Sp), #{}),
            case (al_len(Mset) =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xac_mpm_hdrs_export_mac_p(al_car(Sp), Mset)
            end;
        false -> nil
    end.

%% Finalize one Tier-1 compiler run `(rc out err)`, publishing a valid `mod_` expansion or `skip_` marker.
% local
% !caps: (!fs !try)
% -spec xac_macro_finish_mod_run(any(), string(), string(), string(), string(), any()) -> string().
xac_macro_finish_mod_run(Ctx, Src, Name, Entry, Skip, R) ->
    Rc = al_nth(0, R),
    Out = al_nth(1, R),
    case ((Rc =:= 0) andalso al_truthy(xac_macro_module_output_p(Out, Name))) of
        true ->
            xac_macro_publish(Ctx, Entry, Out),
            Out;
        false ->
            Msg = (Out ++ al_nth(2, R)),
            case ((Rc =:= 0) orelse
                (string_find(Msg, "NOT_PRIVATE_MODULE:", 0) >= 0) orelse
                (string_find(Msg, "Unknown exported function", 0) >= 0)) of
                true -> xac_macro_publish(Ctx, Skip, "skip");
                false -> nil
            end,
            Src
    end.

%% Spawn one Tier-1 expansion job asynchronously via `proc-spawn` into private staging files, or return nil to run sequentially.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_spawn_par_job(string(), list()) -> any().
xac_macro_spawn_par_job(Compiler, Job) ->
    Base = xac_tmp_base(),
    InSf = xac_alloc_staging_file(Base, al_at(Job, 2)),
    OutSf = case al_truthy(InSf) of
        true -> xac_alloc_staging_file(Base, "");
        false -> nil
    end,
    ErrSf = case al_truthy(OutSf) of
        true -> xac_alloc_staging_file(Base, "");
        false -> nil
    end,
    case (ErrSf =:= nil orelse ErrSf =:= []) of
        true ->
            xac_cleanup_source_stage(OutSf),
            xac_cleanup_source_stage(InSf),
            nil;
        false ->
            Sr = al_try(fun() -> proc_spawn(
        [
            "/bin/sh",
            "-c",
            "exec \"$1\" --call xa-expand-module-private-macros-source --aln-file-arg \"$2\" --raw >\"$3\" 2>\"$4\"",
            "_",
            Compiler,
            al_cdr(InSf),
            al_cdr(OutSf),
            al_cdr(ErrSf)
        ]
    ) end),
            case (al_at(Sr, 0) =:= ok) of
                true -> al_vec([al_at(Sr, 1), InSf, OutSf, ErrSf, Job]);
                false ->
                    xac_cleanup_source_stage(ErrSf),
                    xac_cleanup_source_stage(OutSf),
                    xac_cleanup_source_stage(InSf),
                    nil
            end
    end.

%% Spawn up to `lim` jobs from `jobs` concurrently; returns `(cons spawned-rev remaining-jobs)`.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_spawn_batch(string(), list(list()), integer(), list(any())) -> {list(any()), list(list())}.
xac_macro_spawn_batch(Compiler, Jobs, Lim, Acc) ->
    case ((Jobs =:= nil orelse Jobs =:= []) orelse (Lim =< 0)) of
        true -> al_cons(Acc, Jobs);
        false ->
            Sp = xac_macro_spawn_par_job(Compiler, al_car(Jobs)),
            xac_macro_spawn_batch(
                Compiler,
                al_cdr(Jobs),
                al_wrap((Lim - 1)),
                al_cons(case al_truthy(Sp) of
                    true -> al_cons(par, Sp);
                    false -> al_cons(seq, al_car(Jobs))
                end, Acc)
            )
    end.

%% Wait for one spawned/fallback Tier-1 job, clean up staging files, and return `(cons idx expanded-src)`.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_wait_one(any(), any(), any()) -> {integer(), string()}.
xac_macro_wait_one(Runner, Ctx, Item) ->
    case (al_car(Item) =:= seq) of
        true ->
            Job = al_cdr(Item),
            Part = al_at(Job, 1),
            Src = al_cdr(al_at(Part, 0)),
            R = xac_macro_run_snapshot(Runner, "xa-expand-module-private-macros-source", al_at(Job, 2)),
            al_cons(al_at(Job, 0), xac_macro_finish_mod_run(Ctx, Src, al_at(Part, 1), al_at(Job, 3), al_at(Job, 4), R));
        false ->
            Sp = al_cdr(Item),
            H = al_at(Sp, 0),
            InSf = al_at(Sp, 1),
            OutSf = al_at(Sp, 2),
            ErrSf = al_at(Sp, 3),
            Job_1 = al_at(Sp, 4),
            Part_1 = al_at(Job_1, 1),
            Src_1 = al_cdr(al_at(Part_1, 0)),
            Wr = al_try(fun() -> proc_wait(H) end),
            Rc = case (al_at(Wr, 0) =:= ok) of
                true -> al_at(Wr, 1);
                false -> 1
            end,
            Ro = al_try(fun() -> read_file(al_cdr(OutSf)) end),
            Re = al_try(fun() -> read_file(al_cdr(ErrSf)) end),
            Out = case ((al_at(Ro, 0) =:= ok) andalso is_list(al_at(Ro, 1))) of
                true -> al_at(Ro, 1);
                false -> ""
            end,
            Err = case ((al_at(Re, 0) =:= ok) andalso is_list(al_at(Re, 1))) of
                true -> al_at(Re, 1);
                false -> ""
            end,
            xac_cleanup_source_stage(ErrSf),
            xac_cleanup_source_stage(OutSf),
            xac_cleanup_source_stage(InSf),
            al_cons(al_at(Job_1, 0), xac_macro_finish_mod_run(
    Ctx,
    Src_1,
    al_at(Part_1, 1),
    al_at(Job_1, 3),
    al_at(Job_1, 4),
    [Rc, Out, Err]
))
    end.

%% Run a wave of Tier-1 cache misses in parallel batches of up to 8 workers, returning `idx -> expanded-src` map.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_run_wave(any(), any(), list(list()), #{integer() => string()}) -> #{integer() => string()}.
xac_macro_run_wave(Runner, Ctx, Jobs, ResM) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> ResM;
        false -> case (al_null(al_cdr(Jobs)) orelse (not al_null(al_car(Runner)))) of
            true -> One = xac_macro_wait_one(Runner, Ctx, al_cons(seq, al_car(Jobs))),
            xac_macro_run_wave(Runner, Ctx, al_cdr(Jobs), al_put(ResM, al_car(One), al_cdr(One)));
            false -> Sp = xac_macro_spawn_batch(al_cdr(Runner), Jobs, 8, nil),
            Res2 = xac_macro_wait_batch(Runner, Ctx, lists:reverse(al_car(Sp)), ResM),
            xac_macro_run_wave(Runner, Ctx, al_cdr(Sp), Res2)
        end
    end.

%% Drain a spawned batch of Tier-1 jobs into `res-m`.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_wait_batch(any(), any(), list(any()), #{integer() => string()}) -> #{integer() => string()}.
xac_macro_wait_batch(Runner, Ctx, Items, ResM) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> ResM;
        false ->
            One = xac_macro_wait_one(Runner, Ctx, al_car(Items)),
            xac_macro_wait_batch(Runner, Ctx, al_cdr(Items), al_put(ResM, al_car(One), al_cdr(One)))
    end.

%% True when every import name in `imps` is present in `done-set`.
% local
% -spec xac_mac_all_in_set_p(xac_strlist(), xac_strset()) -> boolean().
xac_mac_all_in_set_p(Imps, DoneSet) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Imps), DoneSet) of
            true -> xac_mac_all_in_set_p(al_cdr(Imps), DoneSet);
            false -> nil
        end
    end.

%% Record a finished module `part` with final text `txt` into `(vec out-m clean-deps conflict-deps done-set)`.
% local
% -spec xac_mac_record_done(integer(), any(), string(), boolean(), xac_strset(), #{integer() => xac_strpair()}, #{string() => any()}, xac_strset(), xac_strset()) -> list().
xac_mac_record_done(Idx, Part, Txt, Conflict, AmbTyps, OutM, CleanDeps, ConflictDeps, DoneSet) ->
    Item = al_at(Part, 0),
    Next = case (Txt =:= al_cdr(Item)) of
        true -> Item;
        false -> al_cons(al_car(Item), Txt)
    end,
    Mname = al_at(Part, 1),
    Cdeps = case (al_truthy(Conflict) andalso is_list(Mname)) of
        true -> al_put(ConflictDeps, Mname, true);
        false -> ConflictDeps
    end,
    Dset = case is_list(Mname) of
        true -> al_put(DoneSet, Mname, true);
        false -> DoneSet
    end,
    Clean = case (al_truthy(al_at(Part, 3)) andalso
        is_list(Mname) andalso
        al_null(xac_may_have_defmacro_p(al_cdr(Next)))) of
        true ->
            Dm = case (al_len(AmbTyps) > 0) of
                true ->
                    xac_mac_part_meta(
                        al_cdr(Next),
                        case (Txt =:= al_cdr(Item)) of
                            true -> al_vec_get_or(Part, 4, nil);
                            false -> nil
                        end,
                        AmbTyps
                    );
                false -> nil
            end,
            al_put(CleanDeps, Mname, al_vec([
    Next,
    al_at(Part, 2),
    Dm,
    case (Txt =:= al_cdr(Item)) of
        true -> al_vec_get_or(Part, 4, nil);
        false -> nil
    end
]));
        false -> CleanDeps
    end,
    al_vec([al_put(OutM, Idx, Next), Clean, Cdeps, Dset]).

%% Scan remaining indexed non-entry parts for one topological wave: handle hits/skips/conflicts in-process and collect misses into `jobs`.
% local
% !caps: (!fs !try)
% -spec xac_mac_wave_step(any(), list({integer(), any()}), any(), #{integer() => xac_strpair()}, #{string() => any()}, xac_strset(), xac_strset(), list(list()), list({integer(), any()})) -> list().
xac_mac_wave_step(Ctx, Rem, Amb, OutM, CleanDeps, ConflictDeps, DoneSet, Jobs, Later) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> al_vec([OutM, CleanDeps, ConflictDeps, DoneSet, lists:reverse(Jobs), lists:reverse(Later)]);
        false ->
            Ip = al_car(Rem),
            Idx = al_car(Ip),
            Part = al_cdr(Ip),
            Item = al_at(Part, 0),
            Src = al_cdr(Item),
            Imps = al_at(Part, 2),
            case (not al_truthy(xac_mac_all_in_set_p(Imps, DoneSet))) of
                true ->
                    xac_mac_wave_step(
                        Ctx,
                        al_cdr(Rem),
                        Amb,
                        OutM,
                        CleanDeps,
                        ConflictDeps,
                        DoneSet,
                        Jobs,
                        al_cons(Ip, Later)
                    );
                false ->
                    HasMac = xac_may_have_defmacro_p(Src),
                    case (not al_truthy(HasMac)) of
                        true ->
                            St = xac_mac_record_done(Idx, Part, Src, nil, al_at(Amb, 1), OutM, CleanDeps, ConflictDeps, DoneSet),
                            xac_mac_wave_step(
                                Ctx,
                                al_cdr(Rem),
                                Amb,
                                al_at(St, 0),
                                al_at(St, 1),
                                al_at(St, 2),
                                al_at(St, 3),
                                Jobs,
                                Later
                            );
                        false ->
                            Ires = xac_macro_module_input_ex(Part, CleanDeps, ConflictDeps, Amb),
                            Input = case (is_list(Ires) andalso Ires =/= []) of
                                true -> al_car(Ires);
                                false -> nil
                            end,
                            Conflict = case (Ires =:= conflict) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (is_list(Ires) andalso Ires =/= []) of
                                        true ->
                                            xac_macro_part_conflicts_p(Part, al_cdr(Ires), Amb);
                                        false -> nil
                                    end
                            end,
                            case al_truthy(Conflict) of
                                true ->
                                    St_1 = xac_mac_record_done(Idx, Part, Src, true, al_at(Amb, 1), OutM, CleanDeps, ConflictDeps, DoneSet),
                                    xac_mac_wave_step(
                                        Ctx,
                                        al_cdr(Rem),
                                        Amb,
                                        al_at(St_1, 0),
                                        al_at(St_1, 1),
                                        al_at(St_1, 2),
                                        al_at(St_1, 3),
                                        Jobs,
                                        Later
                                    );
                                false ->
                                    Entry = case al_truthy(Input) of
                                        true -> xac_macro_entry(Ctx, "mod", xac_macro_key(Ctx, "mod", Input));
                                        false -> nil
                                    end,
                                    Hit = case al_truthy(Entry) of
                                        true -> xac_macro_read(Entry);
                                        false -> nil
                                    end,
                                    case is_list(Hit) of
                                        true ->
                                            St_2 = xac_mac_record_done(Idx, Part, Hit, nil, al_at(Amb, 1), OutM, CleanDeps, ConflictDeps, DoneSet),
                                            xac_mac_wave_step(
                                                Ctx,
                                                al_cdr(Rem),
                                                Amb,
                                                al_at(St_2, 0),
                                                al_at(St_2, 1),
                                                al_at(St_2, 2),
                                                al_at(St_2, 3),
                                                Jobs,
                                                Later
                                            );
                                        false ->
                                            Skip = xac_macro_entry(
                                                Ctx,
                                                "skip",
                                                xac_macro_key(
                                                    Ctx,
                                                    "skip",
                                                    case al_truthy(Input) of
                                                        true -> Input;
                                                        false -> Src
                                                    end
                                                )
                                            ),
                                            case (xac_macro_read(Skip) =:= "skip") of
                                                true -> St_3 = xac_mac_record_done(Idx, Part, Src, nil, al_at(Amb, 1), OutM, CleanDeps, ConflictDeps, DoneSet),
                                                xac_mac_wave_step(
                                                    Ctx,
                                                    al_cdr(Rem),
                                                    Amb,
                                                    al_at(St_3, 0),
                                                    al_at(St_3, 1),
                                                    al_at(St_3, 2),
                                                    al_at(St_3, 3),
                                                    Jobs,
                                                    Later
                                                );
                                                false -> case ((Input =:= nil orelse Input =:= []) orelse
                                                    al_truthy(xac_macro_not_private_forms_p(Src, al_vec_get_or(Part, 4, nil)))) of
                                                    true -> xac_macro_publish(Ctx, Skip, "skip"),
                                                    St_4 = xac_mac_record_done(Idx, Part, Src, nil, al_at(Amb, 1), OutM, CleanDeps, ConflictDeps, DoneSet),
                                                    xac_mac_wave_step(
                                                        Ctx,
                                                        al_cdr(Rem),
                                                        Amb,
                                                        al_at(St_4, 0),
                                                        al_at(St_4, 1),
                                                        al_at(St_4, 2),
                                                        al_at(St_4, 3),
                                                        Jobs,
                                                        Later
                                                    );
                                                    false -> xac_mac_wave_step(
                                                        Ctx,
                                                        al_cdr(Rem),
                                                        Amb,
                                                        OutM,
                                                        CleanDeps,
                                                        ConflictDeps,
                                                        DoneSet,
                                                        al_cons(al_vec([Idx, Part, Input, Entry, Skip]), Jobs),
                                                        Later
                                                    )
                                                end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Commit completed parallel wave job outputs into `(vec out-m clean-deps conflict-deps done-set)`.
% local
% -spec xac_mac_commit_wave(list(list()), #{integer() => string()}, xac_strset(), #{integer() => xac_strpair()}, #{string() => any()}, xac_strset(), xac_strset()) -> list().
xac_mac_commit_wave(Jobs, ResM, AmbTyps, OutM, CleanDeps, ConflictDeps, DoneSet) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> al_vec([OutM, CleanDeps, ConflictDeps, DoneSet]);
        false ->
            Job = al_car(Jobs),
            Idx = al_at(Job, 0),
            Part = al_at(Job, 1),
            Txt = al_map_get_or(ResM, Idx, al_cdr(al_at(Part, 0))),
            St = xac_mac_record_done(Idx, Part, Txt, nil, AmbTyps, OutM, CleanDeps, ConflictDeps, DoneSet),
            xac_mac_commit_wave(
                al_cdr(Jobs),
                ResM,
                AmbTyps,
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3)
            )
    end.

%% Populate any remaining stalled wave items with their raw `(path . src)` pairs so `out-m` never has missing indices.
% local
% -spec xac_mac_fill_raw(list({integer(), any()}), #{integer() => xac_strpair()}) -> #{integer() => xac_strpair()}.
xac_mac_fill_raw(Rem, OutM) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> OutM;
        false ->
            Ip = al_car(Rem),
            xac_mac_fill_raw(al_cdr(Rem), al_put(OutM, al_car(Ip), al_at(al_cdr(Ip), 0)))
    end.

%% Execute Tier-1 private-macro pre-expansion in parallel topological waves while preserving exact bundle order.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_modules_waves(any(), any(), list({integer(), any()}), any(), #{integer() => xac_strpair()}, #{string() => any()}, xac_strset(), xac_strset()) -> #{integer() => xac_strpair()}.
xac_macro_modules_waves(Runner, Ctx, Rem, Amb, OutM, CleanDeps, ConflictDeps, DoneSet) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> OutM;
        false ->
            Ws = xac_mac_wave_step(Ctx, Rem, Amb, OutM, CleanDeps, ConflictDeps, DoneSet, nil, nil),
            Jobs = al_at(Ws, 4),
            Later = al_at(Ws, 5),
            case (Jobs =:= nil orelse Jobs =:= []) of
                true ->
                    case ((Later =:= nil orelse Later =:= []) orelse (al_len(Later) =:= al_len(Rem))) of
                        true -> xac_mac_fill_raw(Later, al_at(Ws, 0));
                        false ->
                            xac_macro_modules_waves(
                                Runner,
                                Ctx,
                                Later,
                                Amb,
                                al_at(Ws, 0),
                                al_at(Ws, 1),
                                al_at(Ws, 2),
                                al_at(Ws, 3)
                            )
                    end;
                false ->
                    ResM = xac_macro_run_wave(Runner, Ctx, Jobs, #{}),
                    St = xac_mac_commit_wave(
                        Jobs,
                        ResM,
                        al_at(Amb, 1),
                        al_at(Ws, 0),
                        al_at(Ws, 1),
                        al_at(Ws, 2),
                        al_at(Ws, 3)
                    ),
                    xac_macro_modules_waves(
                        Runner,
                        Ctx,
                        Later,
                        Amb,
                        al_at(St, 0),
                        al_at(St, 1),
                        al_at(St, 2),
                        al_at(St, 3)
                    )
            end
    end.

%% Index non-entry parts as `(idx . part)` and return `(cons indexed-non-entry entry-pair)`.
% local
% -spec xac_mac_index_non_entry(list(any()), integer(), list({integer(), any()})) -> {list({integer(), any()}), xac_strpair()}.
xac_mac_index_non_entry(Parts, Idx, Acc) ->
    case al_null(al_cdr(Parts)) of
        true -> al_cons(lists:reverse(Acc), al_at(al_car(Parts), 0));
        false ->
            xac_mac_index_non_entry(
                al_cdr(Parts),
                al_wrap((Idx + 1)),
                al_cons(al_cons(Idx, al_car(Parts)), Acc)
            )
    end.

%% Rebuild ordered `(list xac-StrPair)` from `out-m` (`0..n-1`) plus trailing `entry-item`.
% local
% -spec xac_mac_collect_ordered(integer(), integer(), #{integer() => xac_strpair()}, xac_strpair(), list(xac_strpair())) -> list(xac_strpair()).
xac_mac_collect_ordered(Idx, N, OutM, EntryItem, Acc) ->
    case (Idx >= N) of
        true -> lists:reverse(al_cons(EntryItem, Acc));
        false ->
            xac_mac_collect_ordered(
                al_wrap((Idx + 1)),
                N,
                OutM,
                EntryItem,
                al_cons(maps:get(Idx, OutM, nil), Acc)
            )
    end.

%% Preserve bundle order and index preceding macro-free modules, bypassing Tier 1 without publishing `skip_` when
%% caller top-level names overlap free compile-time references of the target's macros or its type/pattern scopes.
% local
% !caps: (!fs !exec !try)
% -spec xac_macro_modules_loop(any(), any(), list(any()), any()) -> list(xac_strpair()).
xac_macro_modules_loop(Runner, Ctx, Parts, Amb) ->
    Ix = xac_mac_index_non_entry(Parts, 0, nil),
    NonEntry = al_car(Ix),
    EntryItem = al_cdr(Ix),
    OutM = xac_macro_modules_waves(Runner, Ctx, NonEntry, Amb, #{}, #{}, #{}, #{}),
    xac_mac_collect_ordered(0, al_len(NonEntry), OutM, EntryItem, nil).

%% Run Tier-1 private-macro pre-expansion over `resolved` bundle records and return `#(ctx mac-runner entry-txt work-src)`.
% local
% !caps: (!fs !exec !try)
% -spec xac_finish_bundle_macros(xac_opts(), string(), any(), any(), list(any()), list(xac_strpair())) -> list().
xac_finish_bundle_macros(Opts, SelfDir, Runner, PreComp, Resolved, Pairs) ->
    MacRunner = case (al_truthy(xac_macro_cache_enabled_p(Opts)) andalso al_truthy(xac_macro_pairs_p(Pairs))) of
        true ->
            case al_truthy(Runner) of
                true -> Runner;
                false ->
                    R = xac_resolve_compiler(Opts, SelfDir),
                    case al_truthy(al_car(R)) of
                        true -> al_cons(nil, al_cdr(R));
                        false -> nil
                    end
            end;
        false -> nil
    end,
    Ctx = case al_truthy(MacRunner) of
        true -> xac_macro_context_with(Opts, al_cdr(MacRunner), PreComp);
        false -> nil
    end,
    Amb = case al_truthy(Ctx) of
        true -> xac_macro_ambient_scope(Resolved, #{}, #{}, #{});
        false -> nil
    end,
    Parts = case al_truthy(Amb) of
        true -> xac_macro_modules_loop(MacRunner, Ctx, Resolved, Amb);
        false -> Pairs
    end,
    Src = xac_concat_pair_contents_loop(Parts, nil),
    EntryTxt = al_cdr(al_car(lists:reverse(Pairs))),
    al_vec([Ctx, MacRunner, EntryTxt, Src]).

%% Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
%% `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))`), and `keep-direct-src`
%% (when true, returns `('direct-fast . (entry-path . src))` for standalone files so callers avoid re-reading `entry-path`).
% local
% !caps: (!fs !exec !try)
% -spec xac_prepare_bundle_src_opt(xac_opts(), string(), boolean(), string(), any(), any(), any(), boolean(), boolean()) -> xac_tagged(any()).
xac_prepare_bundle_src_opt(Opts, EntryPath, LibOk, SelfDir, Runner, PreMc, PreComp, StageP, KeepDirectSrc) ->
    Dres = xac_resolve_entry_deps_info_mc(Opts, EntryPath, LibOk, PreMc),
    case (al_car(Dres) =:= err) of
        true -> Dres;
        false -> case (al_car(Dres) =:= direct) of
            true -> case (not al_truthy(StageP)) of
                true -> al_cons('direct-src', al_cdr(Dres));
                false -> case al_truthy(KeepDirectSrc) of
                    true -> al_cons('direct-fast', al_cdr(Dres));
                    false -> al_cons(direct, EntryPath)
                end
            end;
            false -> Resolved = al_cdr(Dres),
            Pairs = xac_dep_source_pairs(Resolved, nil),
            case (not al_truthy(StageP)) of
                true -> al_cons(raw, al_vec([Resolved, Pairs, xac_concat_pair_contents_loop(Pairs, nil)]));
                false ->
                    Mv = xac_finish_bundle_macros(Opts, SelfDir, Runner, PreComp, Resolved, Pairs),
                    xac_let_ok_with(
                        e(al_cons(err, e)),
                        (stage(xac_stage_source(al_at(Mv, 3))))(),
                        [bundled | al_cons(al_vec([stage, al_at(Mv, 0), al_at(Mv, 1), al_at(Mv, 2)]), al_cdr(stage))]
                    )
            end
        end
    end.

%% Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
%% and `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))` for zero-macro Layer-3 hits).
% local
% !caps: (!fs !exec !try)
% -spec xac_prepare_bundle_src_ex(xac_opts(), string(), boolean(), string(), any(), any(), any(), boolean()) -> xac_tagged(any()).
xac_prepare_bundle_src_ex(Opts, EntryPath, LibOk, SelfDir, Runner, PreMc, PreComp, StageP) ->
    xac_prepare_bundle_src_opt(Opts, EntryPath, LibOk, SelfDir, Runner, PreMc, PreComp, StageP, nil).

%% Materialize imports and carry one cache context through both expansion tiers. The bundle record is
%% (vec stage ctx mac-runner entry-text): entry-text is the in-memory entry source the bundle ends with, so
%% `--verify` can tell entry modules from library modules without re-reading the entry file.
% local
% !caps: (!fs !exec !try)
% -spec xac_prepare_bundled_file_ex(xac_opts(), string(), boolean(), string(), any()) -> xac_tagged(any()).
xac_prepare_bundled_file_ex(Opts, EntryPath, LibOk, SelfDir, Runner) ->
    xac_prepare_bundle_src_ex(Opts, EntryPath, LibOk, SelfDir, Runner, probe, nil, true).

%% Return a self-contained entry directly or snapshot resolved imports for source tooling.
% !caps: (!fs !exec !try)
% -spec xac_prepare_bundled_file(xac_opts(), string(), string()) -> xac_tagged(any()).
xac_prepare_bundled_file(Opts, EntryPath, SelfDir) ->
    xac_prepare_bundled_file_ex(Opts, EntryPath, nil, SelfDir, nil).

%% Release only the staging snapshot, not the cache context or any of its entries.
% !caps: (!fs !exec !try)
% -spec xac_cleanup_bundle(any()) -> any().
xac_cleanup_bundle(Bpair) ->
    case al_truthy(Bpair) of
        true -> xac_cleanup_source_stage(al_at(al_car(Bpair), 0));
        false -> nil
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

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

