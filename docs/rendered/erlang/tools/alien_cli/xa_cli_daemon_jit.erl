% [Alien pure view (erlang) | 60 fns, 0 structs | 46 effectful]
% effects: sys-exec=30, io=3
-module(alien_mod).
-export([xac_read_modules_loop/4, xac_do_assemble/4, xac_resolve_daemon_dir/2, xac_check_daemon_sock/2, xac_read_trusted_pid/1, xac_do_daemon/3, xac_ux_rpc_worker/3, xac_ux_rpc/4, xac_ux_rpc_control/2, xac_compiler_fingerprint/1, xac_daemon_identity_matches_p/2, xac_daemon_matches_p/2, xac_wait_daemon_loop/4, xac_emit_daemon_start_ok/5, xac_acquire_start_lock/2, xac_release_start_lock/1, xac_daemon_entry/0, xac_launch_daemon/5, xac_daemon_socket_id/1, xac_reap_stale_daemon_sock/2, xac_daemon_start_locked/5, xac_do_daemon_start/3, xac_stop_managed_daemon/2, xac_daemon_stop_locked/3, xac_do_daemon_stop/2, xac_do_daemon_status/2, xac_gitattributes_unsafe_p/0, xac_ensure_gitattributes/1, xac_in_git_work_tree_p/0, xac_do_setup_git_diff/3, xac_unsupported_sec_flags_err/2, xac_unsupported_xao_flags_err/2, xac_sjit_args_expr/2, xac_sjit_driver_src/8, xac_jit_host_a64_p/0, xac_host_darwin_p/0, xac_host_macos_arm64_p/0, xac_host_darwin_opts/1, xac_host_darwin_result/1, xac_jit_safe_exec_p/1, xac_jit_find_qemu_one/1, xac_jit_find_qemu/0, xac_jit_u16_at/2, xac_jit_u64_at/2, xac_jit_align4/1, xac_jit_collect_loads/6, xac_jit_in_loads_p/3, xac_jit_scan_note_entries/4, xac_jit_scan_note_phdrs/7, xac_jit_inspect_bin/1, xac_jit_resolve_comp_for/3, xac_jit_abs_comp/1, xac_jit_resolve_runner/2, xac_sjit_run_driver/12, xac_do_jit_sandboxed/4, xac_do_jit/3]).

%% Read all compiler module files in order, inserting newline separators and verifying each exists.
% !caps: (!fs-ro !try)
% -spec xac_read_modules_loop(string(), xac_strlist(), boolean(), xac_strlist()) -> xac_result(any()).
xac_read_modules_loop(Dir, Mods, First, AccRev) ->
    case (Mods =:= nil orelse Mods =:= []) of
        true -> al_cons(true, lists:reverse(AccRev));
        false ->
            Mfile = al_car(Mods),
            Mpath = xac_path_join(Dir, Mfile),
            case (not al_truthy(xac_regular_file_p(Mpath))) of
                true -> al_cons(nil, ("missing compiler module: " ++ Mpath));
                false ->
                    Txt = read_file(Mpath),
                    Acc1 = case al_truthy(First) of
                        true -> AccRev;
                        false -> al_cons("\n", AccRev)
                    end,
                    Acc2 = al_cons(Txt, Acc1),
                    Rem = al_cdr(Mods),
                    case (Rem =:= nil orelse Rem =:= []) of
                        true ->
                            N = al_len(Txt),
                            Acc3 = case ((N > 0) andalso (al_at(Txt, -1) =:= 10)) of
                                true -> Acc2;
                                false -> al_cons("\n", Acc2)
                            end,
                            al_cons(true, lists:reverse(Acc3));
                        false -> xac_read_modules_loop(Dir, Rem, nil, Acc2)
                    end
            end
    end.

%% Concatenate modular compiler sources and atomically publish xa_compiler_all.aln via temp-file rename.
% !caps: (!io !fs !exec !try)
% -spec xac_do_assemble(string(), xac_opts(), boolean(), integer()) -> integer().
xac_do_assemble(Dir, Opts, EmitOk, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "assemble", e, 1, T0)),
        (parts(xac_read_modules_loop(Dir, xac_compiler_modules(), true, nil)))(),
        begin
            Prog = bytes_concat(parts),
            OutPath = xac_path_join(Dir, "xa_compiler_all.aln"),
            Script = ("set -eu; PATH=/usr/bin:/bin; " ++ xac_sh_portable_fns() ++ "t=$(mktemp -- \"$1/.xa_compiler_all.XXXXXXXX\"); " ++ "trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; chmod -- 644 \"$t\"; " ++ "mv_t \"$t\" \"$2\""),
            Run = sys_exec(["/bin/sh", "-c", Script, "_", Dir, OutPath], Prog),
            case (not (al_car(Run) =:= 0)) of
                true -> xac_err_opts(Opts, "assemble", "failed to publish assembled compiler source", 1, T0);
                false ->
                    case al_truthy(EmitOk) of
                        true ->
                            T1 = sys_time_ns(),
                            Ms = xac_format_ms((T1 - T0)),
                            case al_truthy(maps:get("json", Opts, nil)) of
                                true ->
                                    print(
                                        bytes_concat(
                                            [
                                                "{\"ok\":true,\"stage\":\"assemble\",\"out\":",
                                                xac_json_str(OutPath),
                                                ",\"bytes\":",
                                                al_str(al_len(Prog)),
                                                ",\"ms\":",
                                                Ms,
                                                "}"
                                            ]
                                        )
                                    );
                                false -> print(("Assembled " ++ al_str(al_len(xac_compiler_modules())) ++ " modules -> " ++ OutPath ++ " (" ++ al_str(al_len(Prog)) ++ " B) in " ++ Ms ++ " ms"))
                            end;
                        false -> nil
                    end,
                    0
            end
        end
    ).

%% Resolve and ownership/mode-verify (0700, non-symlink) the background compile daemon directory.
% !caps: (!fs-ro !exec !try)
% -spec xac_resolve_daemon_dir(xac_opts(), boolean()) -> xac_result(string()).
xac_resolve_daemon_dir(Opts, CreateP) ->
    D = maps:get("daemon-dir", Opts, nil),
    Xdg = case (D =:= nil orelse D =:= []) of
        true -> xac_getenv("XDG_RUNTIME_DIR");
        false -> nil
    end,
    XdgNe = ((not (Xdg =:= nil orelse Xdg =:= [])) andalso (al_len(Xdg) > 0)),
    case ((not (D =:= nil orelse D =:= [])) andalso
        ((al_len(D) =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(D)))) of
        true -> al_cons(nil, "invalid --daemon-dir path");
        false -> case ((not (D =:= nil orelse D =:= [])) andalso (not al_null(xac_path_symlink_hit(D)))) of
            true -> al_cons(nil, ("Security error: refusing symlinked --daemon-dir path: " ++ xac_path_symlink_hit(D)));
            false -> case (al_truthy(XdgNe) andalso al_truthy(xac_has_bad_path_ctrl_p(Xdg))) of
                true -> al_cons(nil, "invalid XDG_RUNTIME_DIR path");
                false -> case (al_truthy(XdgNe) andalso (not al_null(xac_path_symlink_hit(Xdg)))) of
                    true -> al_cons(nil, ("Security error: refusing symlinked daemon runtime directory: " ++ xac_path_symlink_hit(Xdg)));
                    false -> ShPfx = (xac_sh_portable_fns() ++ "chk_pfx() { p=\"$1\"; " ++ "while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; " ++ "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; " ++ "cur=\"/\"; p=\"${p#/}\"; " ++ "while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; " ++ "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; " ++ "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; " ++ "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; " ++ "while [ \"${#d}\" -gt 1 ]; do case \"$d\" in */) d=\"${d%/}\";; *) break;; esac; done; " ++ "chk_pfx \"$d\" || exit 1; "),
                    ShDef = "PATH=/usr/bin:/bin; d=\"${XDG_RUNTIME_DIR:-/tmp}/alien_daemon_$(id -u)\"",
                    ShChk = case al_truthy(CreateP) of
                        true -> (ShPfx ++ "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); ow=$(st '%u' -- \"$d\" 2>/dev/null) || exit 1; [ \"$ow\" = \"$me\" ] || exit 1; else (umask 077 && mkdir -p -- \"$d\") || exit 1; chk_pfx \"$d\" || exit 1; [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; fi; cm_d 0700 \"$d\" || exit 1; [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$(id -u):700\" ] || exit 1; printf %s \"$d\"");
                        false -> (ShPfx ++ "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$me:700\" ] || exit 1; fi; printf %s \"$d\"")
                    end,
                    Ex = case (D =:= nil orelse D =:= []) of
                        true -> sys_exec(["/bin/sh", "-c", (ShDef ++ "; " ++ ShChk)], "");
                        false ->
                            sys_exec(
                                ["/bin/sh", "-c", ("PATH=/usr/bin:/bin; d=\"$1\"; [ -n \"$d\" ] || exit 1; " ++ ShChk), "_", D],
                                ""
                            )
                    end,
                    Rc = al_nth(0, Ex),
                    Out = al_nth(1, Ex),
                    case ((Rc =:= 0) andalso (al_len(Out) > 0)) of
                        true ->
                            Cwd = case al_truthy(xac_abs_path_p(Out)) of
                                true -> nil;
                                false -> xac_current_dir()
                            end,
                            case (al_truthy(xac_abs_path_p(Out)) orelse al_truthy(Cwd)) of
                                true -> al_cons(true, xac_caller_path(Cwd, Out));
                                false -> al_cons(nil, "could not resolve daemon directory")
                            end;
                        false -> al_cons(nil, "untrusted or inaccessible daemon directory")
                    end
                end
            end
        end
    end.

%% Classify the daemon AF_UNIX socket path as ok, missing, or untrusted based on owner and non-symlink checks.
% !caps: !exec
% -spec xac_check_daemon_sock(string(), string()) -> string().
xac_check_daemon_sock(Ddir, Sock) ->
    ShCmd = ("PATH=/usr/bin:/bin; " ++ xac_sh_portable_fns() ++ "if [ -e \"$2\" ] || [ -L \"$2\" ]; then [ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -S \"$2\" ] && [ ! -L \"$2\" ] || exit 2; me=$(id -u); owners=$(st '%u' -- \"$1\" \"$2\" 2>/dev/null) || exit 2; [ \"$owners\" = \"$me\n$me\" ] || exit 2; exit 0; fi; exit 1"),
    Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Ddir, Sock], ""),
    Rc = al_nth(0, Ex),
    case (Rc =:= 0) of
        true -> "ok";
        false -> case (Rc =:= 1) of
            true -> "missing";
            false -> "untrusted"
        end
    end.

%% Resolve the client endpoint without a shell, keeping the managed start/stop path separate.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_daemon_client_dir(xac_opts(), string()) -> xac_result(string()).
xac_daemon_client_dir(Opts, Uid) ->
    Explicit = maps:get("daemon-dir", Opts, nil),
    Xdg = case al_truthy(Explicit) of
        true -> nil;
        false -> xac_getenv("XDG_RUNTIME_DIR")
    end,
    Runtime = case (al_truthy(Xdg) andalso (al_len(Xdg) > 0)) of
        true -> Xdg;
        false -> nil
    end,
    Raw = case Explicit of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xac_path_join(
                case Runtime of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> "/tmp" end,
                ("alien_daemon_" ++ Uid)
            )
    end,
    case (al_truthy(Explicit) andalso
        ((al_len(Explicit) =:= 0) orelse al_truthy(xac_has_bad_path_ctrl_p(Explicit)))) of
        true -> al_cons(nil, "invalid --daemon-dir path");
        false -> case (al_truthy(Runtime) andalso al_truthy(xac_has_bad_path_ctrl_p(Runtime))) of
            true -> al_cons(nil, "invalid XDG_RUNTIME_DIR path");
            false -> XdgLink = case al_truthy(Runtime) of
                true -> xac_path_symlink_hit(Runtime);
                false -> nil
            end,
            Link = case al_truthy(XdgLink) of
                true -> nil;
                false -> xac_path_symlink_hit(Raw)
            end,
            Cwd = case al_truthy(xac_abs_path_p(Raw)) of
                true -> nil;
                false -> xac_current_dir()
            end,
            case al_truthy(XdgLink) of
                true -> al_cons(nil, ("Security error: refusing symlinked daemon runtime directory: " ++ XdgLink));
                false -> case al_truthy(Link) of
                    true -> al_cons(nil, case al_truthy(Explicit) of
    true -> ("Security error: refusing symlinked --daemon-dir path: " ++ Link);
    false -> "untrusted or inaccessible daemon directory"
end);
                    false -> case (al_truthy(Cwd) orelse al_truthy(xac_abs_path_p(Raw))) of
                        true -> al_cons(true, xac_caller_path(Cwd, xac_strip_trailing_slashes(Raw)));
                        false -> al_cons(nil, "could not resolve daemon directory")
                    end
                end
            end
        end
    end.

%% Fetch ownership, socket mode and the compiler identity in one no-follow stat batch.
%% sys-lstat lacks uid/dev/ino; canonicalize only the compiler, never the endpoint entries.
% local
% !caps: (!fs-ro !exec !try)
% -spec xac_daemon_client_endpoint(xac_opts(), any()) -> xac_result(any()).
xac_daemon_client_endpoint(Opts, Compiler) ->
    Uid = case xac_proc_euid() of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                R = sys_exec(["/usr/bin/id", "-u"], ""),
                case (al_car(R) =:= 0) of
                    true -> xac_trim(al_car(al_cdr(R)));
                    false -> nil
                end
            end
    end,
    Comp = case al_truthy(Compiler) of
        true -> xac_realpath(Compiler);
        false -> nil
    end,
    case ((Uid =:= nil orelse Uid =:= []) orelse
        (al_truthy(Compiler) andalso (Comp =:= nil orelse Comp =:= []))) of
        true -> al_cons(nil, "could not determine daemon client identity");
        false ->
            xac_let_ok(
                (dir(xac_daemon_client_dir(Opts, Uid)))(),
                begin
                    Sock = xac_path_join(dir, "alien.sock"),
                    Paths = case al_truthy(Comp) of
                        true -> [dir, Sock, Comp];
                        false -> [dir, Sock]
                    end,
                    Res = sys_exec((["/usr/bin/stat", "-c", "%u:%f:%d:%i:%s:%Y", "--"] ++ Paths), ""),
                    Out = al_car(al_cdr(Res)),
                    Nl1 = bytes_find_byte(Out, 0, 10),
                    Nl2 = case (Nl1 < 0) of
                        true -> -1;
                        false -> bytes_find_byte(Out, al_wrap((Nl1 + 1)), 10)
                    end,
                    case ((Nl1 < 0) orelse (not al_truthy(string_eq_at(Out, 0, (Uid ++ ":41c0:"))))) of
                        true -> al_cons(nil, case al_null(xac_try_lstat(dir)) of
                    true -> "daemon not running";
                    false -> "untrusted or inaccessible daemon directory"
                end);
                        false -> case ((Nl2 < 0) orelse (not al_truthy(string_eq_at(Out, al_wrap((Nl1 + 1)), (Uid ++ ":c180:"))))) of
                            true -> al_cons(nil, case al_null(xac_try_lstat(Sock)) of
                    true -> "daemon not running";
                    false -> "untrusted daemon socket ownership or symlink"
                end);
                            false -> case (not (al_car(Res) =:= 0)) of
                                true -> al_cons(nil, "could not fingerprint compiler");
                                false -> case (Comp =:= nil orelse Comp =:= []) of
                                    true -> [true | [Sock]];
                                    false -> OwnerEnd = bytes_find_byte(Out, al_wrap((Nl2 + 1)), 58),
                                    ModeEnd = case (OwnerEnd < 0) of
                                        true -> -1;
                                        false -> bytes_find_byte(Out, al_wrap((OwnerEnd + 1)), 58)
                                    end,
                                    End = al_wrap((al_len(Out) - 1)),
                                    case ((OwnerEnd >= 0) andalso
                                        (ModeEnd >= 0) andalso
                                        (al_wrap((ModeEnd + 1)) < End) andalso
                                        (al_at(Out, End) =:= 10)) of
                                        true -> [true | al_cons(Sock, al_sub(Out, al_wrap((ModeEnd + 1)), End))];
                                        false -> al_cons(nil, "could not fingerprint compiler")
                                    end
                                end
                            end
                        end
                    end
                end
            )
    end.

%% Read a numeric daemon PID only from a regular, non-symlink, user-owned pidfile.
% !caps: !exec
% -spec xac_read_trusted_pid(string()) -> string().
xac_read_trusted_pid(Pidfile) ->
    ShCmd = ("PATH=/usr/bin:/bin; " ++ xac_sh_portable_fns() ++ "[ -f \"$1\" ] && [ ! -L \"$1\" ] && [ \"$(st '%u' \"$1\" 2>/dev/null)\" = \"$(id -u)\" ] && cat \"$1\""),
    Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Pidfile], ""),
    Rc = al_nth(0, Ex),
    Raw = xac_trim(al_nth(1, Ex)),
    Pv = xac_parse_uint(Raw),
    case ((Rc =:= 0) andalso (not (Pv =:= nil orelse Pv =:= []))) of
        true -> Raw;
        false -> "0"
    end.

%% Invoke the native compiler's one-shot --compile-daemon mode with optional --daemon-input batch stdin.
% !caps: (!io !fs !exec !try)
% -spec xac_do_daemon(xac_opts(), string(), integer()) -> integer().
xac_do_daemon(Opts, SelfDir, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "compile-daemon", e, 1, T0)),
        (compiler(xac_resolve_compiler(Opts, SelfDir)))(),
        begin
            DinPath = maps:get("daemon-input", Opts, nil),
            case ((not (DinPath =:= nil orelse DinPath =:= [])) andalso
                (not al_truthy(xac_regular_file_p(DinPath)))) of
                true -> xac_err_opts(Opts, "compile-daemon", ("daemon input file not found: " ++ DinPath), 1, T0);
                false ->
                    xac_let_ok_with(
                        e(xac_err_opts(Opts, "compile-daemon", e, 1, T0)),
                        (in_str(
                            case (DinPath =:= nil orelse DinPath =:= []) of
                                true -> al_cons(true, "");
                                false -> xac_try_read_file(DinPath)
                            end
                        ))(),
                        begin
                            R0 = ["--compile-daemon", compiler],
                            R1 = xac_push_opt_flag(R0, "--gc-stats", maps:get("gc-stats", Opts, nil)),
                            GcszS = maps:get("gc-size", Opts, nil),
                            R2 = case al_truthy(xac_pos_uint_str(GcszS)) of
                                true -> xac_push_opt_kv(R1, "--gc-size", GcszS);
                                false -> R1
                            end,
                            R3 = xac_push_opt_flag(R2, "--no-typecheck", maps:get("no-typecheck", Opts, nil)),
                            R4 = xac_push_opt_flag(R3, "--strict-types", maps:get("strict-types", Opts, nil)),
                            Cmd = lists:reverse(R4),
                            Ex = sys_exec(Cmd, 'in-str'),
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
                                                        "{\"ok\":true,\"stage\":\"compile-daemon\",\"stdout\":",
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
                                        false -> xac_emit_json_err("compile-daemon", xac_pick_err_msg(Out, Err, "compile-daemon failed"), Nrc, T0)
                                    end;
                                false ->
                                    xac_forward_io(Out, Err),
                                    case ((DinPath =:= nil orelse DinPath =:= []) andalso (Rc =:= 0) andalso (al_len(Out) =:= 0)) of
                                        true -> xac_write_stderr("Note: --compile-daemon invoked with empty stdin; pass --daemon-input <file> for batch requests.\n");
                                        false -> nil
                                    end,
                                    Nrc
                            end
                        end
                    )
            end
        end
    ).

%% Read the private pipe in chunks, avoiding one syscall per byte of RPC frame.
% local
% !caps: (!io !fs-ro !try)
% -spec xac_ux_rpc_read_request(boolean()) -> any().
xac_ux_rpc_read_request(PipeP) ->
    case al_truthy(PipeP) of
        true ->
            R = al_try(fun() -> read_file("/proc/self/fd/0") end),
            case (al_at(R, 0) =:= ok) of
                true ->
                    Frame = al_at(R, 1),
                    N = al_len(Frame),
                    case ((N > 0) andalso (N =< 65536) andalso (bytes_find_byte(Frame, 0, 10) =:= al_wrap((N - 1)))) of
                        true -> Frame;
                        false -> nil
                    end;
                false -> nil
            end;
        false ->
            Ln = read_line(),
            case is_list(Ln) of
                true -> (Ln ++ "\n");
                false -> nil
            end
    end.

%% The watchdog covers connect, send and receive together. A full accept queue
%% can block unix-connect even before the bounded read and write operations.
% !caps: (!io !fs-ro !net !try)
% -spec xac_ux_rpc_worker(string(), integer(), boolean()) -> integer().
xac_ux_rpc_worker(Sock, WaitMs, PipeP) ->
    Frame = xac_ux_rpc_read_request(PipeP),
    Fd = case al_truthy(Frame) of
        true -> unix_connect(Sock);
        false -> nil
    end,
    case (Fd =:= nil orelse Fd =:= []) of
        true -> 2;
        false ->
            Sent = unix_write_bounded(Fd, Frame, WaitMs),
            Reply = case al_truthy(Sent) of
                true -> unix_read_line_bounded(Fd, 262144, WaitMs);
                false -> nil
            end,
            unix_close(Fd),
            case (Reply =:= nil orelse Reply =:= []) of
                true -> 3;
                false ->
                    print(Reply),
                    0
            end
    end.

%% Keep the watchdog and the running executable, resolving its procfs path without a shell when possible.
% !caps: (!fs-ro !exec)
% -spec xac_ux_rpc(string(), string(), string(), string()) -> xac_result(string()).
xac_ux_rpc(Sock, ReqStr, Deadline, WaitMs) ->
    case (al_truthy(xac_has_bad_ctrl_p(ReqStr)) orelse
        al_truthy(xac_str_contains_p(ReqStr, "\n")) orelse
        al_truthy(xac_str_contains_p(ReqStr, "\r"))) of
        true -> al_cons(nil, "unsafe control character in daemon request");
        false -> case (al_len(ReqStr) > 65535) of
            true -> al_cons(nil, "daemon request too large");
            false -> Self = sys_readlink("/proc/self"),
            Ex = sys_exec(
                case (al_truthy(Self) andalso al_truthy(xac_pos_uint_str(Self))) of
                    true ->
                        [
                            "/usr/bin/timeout",
                            "--kill-after=0.1s",
                            Deadline,
                            ("/proc/" ++ Self ++ "/exe"),
                            "--internal-daemon-rpc",
                            Sock,
                            WaitMs,
                            "pipe"
                        ];
                    false ->
                        [
                            "/bin/sh",
                            "-c",
                            "exec /usr/bin/timeout --kill-after=0.1s \"$1\" \"/proc/$PPID/exe\" --internal-daemon-rpc \"$2\" \"$3\"",
                            "_",
                            Deadline,
                            Sock,
                            WaitMs
                        ]
                end,
                (ReqStr ++ "\n")
            ),
            Rc = al_car(Ex),
            case (Rc =:= 0) of
                true -> Out = al_car(al_cdr(Ex)),
                al_cons(true, al_sub(Out, 0, al_wrap((al_len(Out) - 1))));
                false -> case (Rc =:= 2) of
                    true -> al_cons(nil, "daemon not running");
                    false -> case ((Rc =:= 124) orelse (Rc =:= 137)) of
                        true -> al_cons(nil, "daemon RPC deadline exceeded");
                        false -> al_cons(nil, "daemon closed connection or timed out")
                    end
                end
            end
        end
    end.

%% Send a short-timeout (0.5s) daemon control RPC such as (ping), (identity), or (quit).
% !caps: (!fs-ro !exec)
% -spec xac_ux_rpc_control(string(), string()) -> xac_result(string()).
xac_ux_rpc_control(Sock, Req) ->
    xac_ux_rpc(Sock, Req, "0.5s", "500").

%% Fingerprint a compiler binary via stat device/inode/size/mtime to detect stale daemons.
% !caps: !exec
% -spec xac_compiler_fingerprint(string()) -> any().
xac_compiler_fingerprint(Compiler) ->
    Ex = sys_exec(["/usr/bin/stat", "-Lc", "%d:%i:%s:%Y", "--", Compiler], ""),
    Fingerprint = xac_trim(al_car(al_cdr(Ex))),
    case ((al_car(Ex) =:= 0) andalso (al_len(Fingerprint) > 0)) of
        true -> Fingerprint;
        false -> nil
    end.

%% Compare an identity RPC reply with the selected compiler fingerprint.
% -spec xac_daemon_identity_matches_p(xac_result(string()), string()) -> boolean().
xac_daemon_identity_matches_p(Reply, Fingerprint) ->
    case al_truthy(al_car(Reply)) of
        true ->
            (al_cdr(Reply) =:= ("PONG " ++ Fingerprint));
        false -> nil
    end.

%% Confirm the selected compiler fingerprint before sending a build request.
% !caps: (!fs-ro !exec)
% -spec xac_daemon_matches_p(string(), string()) -> boolean().
xac_daemon_matches_p(Sock, Fingerprint) ->
    xac_daemon_identity_matches_p(xac_ux_rpc_control(Sock, "(identity)"), Fingerprint).

%% Poll briefly until a newly spawned compile daemon binds, listens, and reports the expected compiler identity.
% !caps: (!fs-ro !exec)
% -spec xac_wait_daemon_loop(string(), string(), string(), integer()) -> boolean().
xac_wait_daemon_loop(Ddir, Sock, Fingerprint, Tries) ->
    St = xac_check_daemon_sock(Ddir, Sock),
    case (St =:= "ok") of
        true -> case xac_daemon_matches_p(Sock, Fingerprint) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                begin
                    sys_exec(["/bin/sleep", "0.02"], ""),
                    xac_daemon_matches_p(Sock, Fingerprint)
                end
        end;
        false -> case ((St =:= "untrusted") orelse (Tries =< 0)) of
            true -> nil;
            false -> sys_exec(["/bin/sleep", "0.02"], ""),
            xac_wait_daemon_loop(Ddir, Sock, Fingerprint, al_wrap((Tries - 1)))
        end
    end.

%% Print the --daemon-start success summary in either JSON or human-readable format.
% !caps: !io
% -spec xac_emit_daemon_start_ok(xac_opts(), string(), string(), string(), integer()) -> integer().
xac_emit_daemon_start_ok(Opts, PidVal, Sock, Ddir, T0) ->
    Ms = xac_format_ms((sys_time_ns() - T0)),
    case al_truthy(maps:get("json", Opts, nil)) of
        true ->
            print(
                bytes_concat(
                    [
                        "{\"ok\":true,\"stage\":\"daemon-start\",\"pid\":",
                        PidVal,
                        ",\"sock\":",
                        xac_json_str(Sock),
                        ",\"dir\":",
                        xac_json_str(Ddir),
                        ",\"ms\":",
                        Ms,
                        "}"
                    ]
                )
            );
        false -> print(("Daemon started (pid=" ++ PidVal ++ ", sock=" ++ Sock ++ ", dir=" ++ Ddir ++ ") in " ++ Ms ++ " ms"))
    end,
    0.

%% Acquire an atomic mkdir lock directory for daemon start/stop, reaping locks stale for >= 10 seconds.
% !caps: !exec
% -spec xac_acquire_start_lock(string(), integer()) -> boolean().
xac_acquire_start_lock(Lockdir, Tries) ->
    Ex = sys_exec(["/bin/mkdir", Lockdir], ""),
    Rc = al_nth(0, Ex),
    case (Rc =:= 0) of
        true -> true;
        false -> case (Tries =< 0) of
            true -> ShStale = ("PATH=/usr/bin:/bin; " ++ xac_sh_portable_fns() ++ "if [ -d \"$1\" ] && [ ! -L \"$1\" ]; then mt=$(st '%Y' \"$1\" 2>/dev/null || echo 0); now=$(date +%s 2>/dev/null || echo 0); if [ \"$((now - mt))\" -ge 10 ]; then rmdir \"$1\" 2>/dev/null || true; fi; fi; mkdir \"$1\" 2>/dev/null"),
            Ex2 = sys_exec(["/bin/sh", "-c", ShStale, "_", Lockdir], ""),
            (al_nth(0, Ex2) =:= 0);
            false -> _ = sys_exec(["/bin/sleep", "0.02"], ""),
            xac_acquire_start_lock(Lockdir, al_wrap((Tries - 1)))
        end
    end.

%% Release the daemon start/stop mkdir lock directory.
% !caps: !exec
% -spec xac_release_start_lock(string()) -> any().
xac_release_start_lock(Lockdir) ->
    _ = sys_exec(["/bin/rmdir", Lockdir], ""),
    nil.

%% Compiler entry `--daemon-start` launches: the warm AIR x86-64 compile daemon.
% -spec xac_daemon_entry() -> string().
xac_daemon_entry() ->
    "xa-unix-daemon-serve-air".

%% Start the compile daemon (`xac-daemon-entry`) detached in the background, record its PID, and await identity readiness.
% !caps: (!fs !exec)
% -spec xac_launch_daemon(string(), string(), string(), string(), string()) -> xac_result(any()).
xac_launch_daemon(Ddir, Sock, Pidfile, Compiler, Fingerprint) ->
    ShCmd = "\"$1\" --call \"$4\" --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; /bin/rm -f -- \"$3\" && printf '%s\\n' \"$pid\" > \"$3\"",
    Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Compiler, Sock, Pidfile, xac_daemon_entry()], ""),
    case (not (al_car(Ex) =:= 0)) of
        true -> al_cons(nil, xac_pick_err_msg(al_car(al_cdr(Ex)), al_nth(2, Ex), "failed to launch compile daemon"));
        false -> case al_truthy(xac_wait_daemon_loop(Ddir, Sock, Fingerprint, 40)) of
            true -> [true];
            false -> al_cons(nil, "compile daemon failed to report its compiler identity")
        end
    end.

%% The start lock serializes CLI writers. Recheck the socket inode before unlinking it.
% !caps: !exec
% -spec xac_daemon_socket_id(string()) -> any().
xac_daemon_socket_id(Sock) ->
    R = sys_exec(
        [
            "/bin/sh",
            "-c",
            ("PATH=/usr/bin:/bin; " ++ xac_sh_portable_fns() ++ "st '%d:%i:%u:%f' -- \"$1\""),
            "_",
            Sock
        ],
        ""
    ),
    case (al_car(R) =:= 0) of
        true -> al_car(al_cdr(R));
        false -> nil
    end.

%% A failed unix-connect conflates several errors. Also require the trusted inode to have no
%% bound socket in the kernel table (including a daemon that has bound but not called listen).
% !caps: !exec
% -spec xac_reap_stale_daemon_sock(string(), string()) -> boolean().
xac_reap_stale_daemon_sock(Sock, SocketId) ->
    Cmd = ("set -eu; PATH=/usr/bin:/bin; " ++ xac_sh_portable_fns() ++ "[ -S \"$1\" ] && [ ! -L \"$1\" ] && [ -w \"$1\" ] || exit 1; " ++ "[ \"$(st '%u' -- \"$1\")\" = \"$(id -u)\" ] || exit 1; " ++ "paths=$(awk 'NR>1 && index($0,\"alien.sock\") && NF>=8 {for(i=0;i<7;i++) sub(/^[^[:space:]]+[[:space:]]+/,\"\"); print}' /proc/net/unix) || exit 1; " ++ "while IFS= read -r p; do case \"$p\" in " ++ "/*) if [ \"$p\" = \"$1\" ] || [ \"$p\" -ef \"$1\" ]; then exit 1; fi ;; " ++ "alien.sock|*/alien.sock) exit 1 ;; esac; done <<EOF\n$paths\nEOF\n" ++ "[ \"$(st '%d:%i:%u:%f' -- \"$1\")\" = \"$2\" ] && [ ! -L \"$1\" ] && [ -S \"$1\" ] && rm -- \"$1\""),
    Ex = sys_exec(["/bin/sh", "-c", Cmd, "_", Sock, xac_trim(SocketId)], ""),
    (al_car(Ex) =:= 0).

%% Under the start lock, reuse a matching daemon or replace only a confirmed stale socket.
% !caps: (!fs !exec)
% -spec xac_daemon_start_locked(string(), string(), string(), string(), string()) -> xac_result(any()).
xac_daemon_start_locked(Ddir, Sock, Pidfile, Compiler, Fingerprint) ->
    SockSt = xac_check_daemon_sock(Ddir, Sock),
    case (SockSt =:= "untrusted") of
        true -> al_cons(nil, "untrusted daemon socket ownership or symlink");
        false -> case (SockSt =:= "missing") of
            true -> xac_launch_daemon(Ddir, Sock, Pidfile, Compiler, Fingerprint);
            false -> SocketId = xac_daemon_socket_id(Sock),
            Reply = xac_ux_rpc_control(Sock, "(identity)"),
            case al_truthy(xac_daemon_identity_matches_p(Reply, Fingerprint)) of
                true -> [true];
                false -> case (al_null(al_car(Reply)) andalso
                    (al_cdr(Reply) =:= "daemon not running") andalso
                    al_truthy(SocketId) andalso
                    al_truthy(xac_reap_stale_daemon_sock(Sock, SocketId))) of
                    true -> xac_launch_daemon(Ddir, Sock, Pidfile, Compiler, Fingerprint);
                    false -> al_cons(nil, "daemon identity mismatch or daemon unresponsive (use --daemon-stop before retrying)")
                end
            end
        end
    end.

%% Handle --daemon-start: validate AF_UNIX sun_path length, acquire start lock, launch daemon, and report status.
% !caps: (!io !fs !exec !try)
% -spec xac_do_daemon_start(xac_opts(), string(), integer()) -> integer().
xac_do_daemon_start(Opts, SelfDir, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "daemon-start", e, 1, T0)),
        (compiler(xac_resolve_compiler(Opts, SelfDir)))(ddir(xac_resolve_daemon_dir(Opts, true))),
        begin
            Fingerprint = xac_compiler_fingerprint(compiler),
            Sock = xac_path_join(ddir, "alien.sock"),
            Pidfile = xac_path_join(ddir, "daemon.pid"),
            Lockdir = xac_path_join(ddir, "start.lock"),
            case (al_len(Sock) > 107) of
                true -> xac_err_opts(
                    Opts,
                    "daemon-start",
                    ("daemon socket path is " ++ al_str(al_len(Sock)) ++ " bytes, over the 107-byte AF_UNIX sun_path limit: " ++ Sock ++ " -- pass a shorter --daemon-dir or a shorter XDG_RUNTIME_DIR"),
                    1,
                    T0
                );
                false -> case (Fingerprint =:= nil orelse Fingerprint =:= []) of
                    true -> xac_err_opts(Opts, "daemon-start", "could not fingerprint compiler", 1, T0);
                    false -> case (not al_truthy(xac_acquire_start_lock(Lockdir, 100))) of
                        true -> xac_err_opts(Opts, "daemon-start", "timeout waiting for daemon start lock", 1, T0);
                        false -> Res = xac_daemon_start_locked(ddir, Sock, Pidfile, compiler, Fingerprint),
                        xac_release_start_lock(Lockdir),
                        case al_truthy(al_car(Res)) of
                            true -> xac_emit_daemon_start_ok(Opts, xac_read_trusted_pid(Pidfile), Sock, ddir, T0);
                            false -> xac_err_opts(Opts, "daemon-start", al_cdr(Res), 1, T0)
                        end
                    end
                end
            end
        end
    ).

%% Confirm /proc/<pid>/cmdline is the managed daemon on this socket before waiting for exit or sending SIGTERM.
% !caps: !exec
% -spec xac_stop_managed_daemon(string(), string()) -> boolean().
xac_stop_managed_daemon(PidStr, Sock) ->
    Pid = xac_parse_uint(PidStr),
    case al_truthy(Pid) of
        true ->
            case (Pid > 1) of
                true ->
                    begin
                        ShCmd = ("PATH=/usr/bin:/bin; " ++ "is_daemon() { ALIEN_DAEMON_SOCKET=\"$2\" awk 'BEGIN {RS=\"\\0\"} " ++ "NR==2 {a=$0} NR==3 {b=$0} NR==4 {c=$0} NR==5 {d=$0} " ++ "END {exit !(NR==5 && a==\"--call\" && b==\"xa-unix-daemon-serve-air\" && c==\"--arg\" && d==ENVIRON[\"ALIEN_DAEMON_SOCKET\"])}' \"/proc/$1/cmdline\" 2>/dev/null; }; " ++ "wait_daemon() { i=0; while is_daemon \"$1\" \"$2\"; do " ++ "[ \"$i\" -lt 15 ] || return 1; sleep 0.02; i=$((i+1)); done; }; " ++ "is_daemon \"$1\" \"$2\" || exit 1; " ++ "wait_daemon \"$1\" \"$2\" || { is_daemon \"$1\" \"$2\" && kill \"$1\" 2>/dev/null; wait_daemon \"$1\" \"$2\"; }"),
                        Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", PidStr, Sock], ""),
                        (al_car(Ex) =:= 0)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Under the start lock, send (quit), stop any managed daemon process, and unlink pidfile and socket.
% !caps: (!fs !exec)
% -spec xac_daemon_stop_locked(string(), string(), string()) -> xac_result(any()).
xac_daemon_stop_locked(Ddir, Sock, Pidfile) ->
    SockSt = xac_check_daemon_sock(Ddir, Sock),
    case (SockSt =:= "untrusted") of
        true -> al_cons(nil, "untrusted daemon socket ownership or symlink");
        false -> Pid = xac_read_trusted_pid(Pidfile),
        Reply = case (SockSt =:= "ok") of
            true -> xac_ux_rpc_control(Sock, "(quit)");
            false -> nil
        end,
        ManagedStopped = xac_stop_managed_daemon(Pid, Sock),
        case (al_truthy(ManagedStopped) orelse
            (xac_check_daemon_sock(Ddir, Sock) =:= "missing") orelse
            (al_truthy(Reply) andalso
                al_null(al_car(Reply)) andalso
                (al_cdr(Reply) =:= "daemon not running"))) of
            true -> sys_unlink(Pidfile),
            sys_unlink(Sock),
            [true];
            false -> al_cons(nil, "daemon did not stop before the RPC deadline")
        end
    end.

%% Handle --daemon-stop: lock the daemon directory, shut down the managed daemon cleanly, and report result.
% !caps: (!io !fs !exec !try)
% -spec xac_do_daemon_stop(xac_opts(), integer()) -> integer().
xac_do_daemon_stop(Opts, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "daemon-stop", e, 1, T0)),
        (ddir(xac_resolve_daemon_dir(Opts, nil)))(),
        begin
            Sock = xac_path_join(ddir, "alien.sock"),
            Pidfile = xac_path_join(ddir, "daemon.pid"),
            Lockdir = xac_path_join(ddir, "start.lock"),
            Locked = case al_truthy(xac_try_stat(ddir)) of
                true ->
                    xac_acquire_start_lock(Lockdir, 100);
                false -> nil
            end,
            Res = case al_truthy(Locked) of
                true -> xac_daemon_stop_locked(ddir, Sock, Pidfile);
                false -> case al_null(xac_try_stat(ddir)) of
                    true -> [true];
                    false -> al_cons(nil, "timeout waiting for daemon start lock")
                end
            end,
            Ms = xac_format_ms((sys_time_ns() - T0)),
            case al_truthy(Locked) of
                true -> xac_release_start_lock(Lockdir);
                false -> nil
            end,
            case al_null(al_car(Res)) of
                true -> xac_err_opts(Opts, "daemon-stop", al_cdr(Res), 1, T0);
                false ->
                    case al_truthy(maps:get("json", Opts, nil)) of
                        true -> print(bytes_concat(["{\"ok\":true,\"stage\":\"daemon-stop\",\"dir\":", xac_json_str(ddir), ",\"ms\":", Ms, "}"]));
                        false -> print(("Daemon stopped (dir=" ++ ddir ++ ") in " ++ Ms ++ " ms"))
                    end,
                    0
            end
        end
    ).

%% Handle --daemon-status: verify socket ownership, probe (ping), and report running/stopped status.
% !caps: (!io !fs !net !exec !try)
% -spec xac_do_daemon_status(xac_opts(), integer()) -> integer().
xac_do_daemon_status(Opts, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "daemon-status", e, 1, T0)),
        (ddir(xac_resolve_daemon_dir(Opts, nil)))(),
        begin
            Sock = xac_path_join(ddir, "alien.sock"),
            SockSt = xac_check_daemon_sock(ddir, Sock),
            case (SockSt =:= "untrusted") of
                true -> xac_err_opts(Opts, "daemon-status", "untrusted daemon socket ownership or symlink", 1, T0);
                false ->
                    R = case (SockSt =:= "ok") of
                        true -> xac_ux_rpc_control(Sock, "(ping)");
                        false -> al_cons(nil, "missing")
                    end,
                    Running = case al_truthy(al_car(R)) of true -> (al_cdr(R) =:= "PONG"); false -> nil end,
                    case al_truthy(maps:get("json", Opts, nil)) of
                        true -> print(
                            bytes_concat(
                                [
                                    "{\"ok\":true,\"stage\":\"daemon-status\",\"running\":",
                                    case al_truthy(Running) of
                                        true -> "true";
                                        false -> "false"
                                    end,
                                    ",\"sock\":",
                                    xac_json_str(Sock),
                                    ",\"dir\":",
                                    xac_json_str(ddir),
                                    "}"
                                ]
                            )
                        );
                        false -> case al_truthy(Running) of
                            true -> print(("Daemon running (sock=" ++ Sock ++ ", dir=" ++ ddir ++ ")"));
                            false -> print(("Daemon stopped (dir=" ++ ddir ++ ")"))
                        end
                    end,
                    0
            end
        end
    ).

%% True when .gitattributes exists via lstat but is a symlink or not a regular file.
% !caps: (!fs-ro !try)
% -spec xac_gitattributes_unsafe_p() -> boolean().
xac_gitattributes_unsafe_p() ->
    St = xac_try_lstat(".gitattributes"),
    ((not (St =:= nil orelse St =:= [])) andalso (not ((al_nth(2, St) band 61440) =:= 32768))).

%% The new content is built in a fresh O_EXCL temp file (mktemp) in the same directory and
%% rename(2)d over .gitattributes, so a symlink/hardlink swapped in at .gitattributes is
%% replaced, never written through.  Preserves the original mode; refuses a read-only file.
%% Returns the sys-exec result (rc out err); rc 0 = success.
% !caps: !exec
% -spec xac_ensure_gitattributes(string()) -> list(any()).
xac_ensure_gitattributes(AttrLine) ->
    Ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            ("PATH=/usr/bin:/bin; " ++ xac_sh_portable_fns() ++ "if [ -L .gitattributes ]; then exit 1; fi; if [ -e .gitattributes ] && grep -qxF -- \"$1\" .gitattributes 2>/dev/null; then exit 0; fi; if [ -e .gitattributes ] && [ ! -w .gitattributes ]; then echo \".gitattributes is not writable\" >&2; exit 1; fi; t=$(mktemp ./.gitattributes.XXXXXX) || exit 1; if [ -f .gitattributes ]; then cat .gitattributes > \"$t\" || { rm -f \"$t\"; exit 1; }; if [ -s \"$t\" ] && [ \"$(tail -c 1 \"$t\" | od -An -tx1 | tr -d ' ')\" != 0a ]; then printf '\\n' >> \"$t\"; fi; fi; printf '%s\\n' \"$1\" >> \"$t\" && { if [ -f .gitattributes ]; then cp_mode .gitattributes \"$t\"; else chmod -- 644 \"$t\"; fi; } && mv_t \"$t\" .gitattributes || { rm -f \"$t\"; exit 1; }"),
            "_",
            AttrLine
        ],
        ""
    ),
    Ex.

%% Check whether the current working directory is inside a Git work tree.
% !caps: !exec
% -spec xac_in_git_work_tree_p() -> boolean().
xac_in_git_work_tree_p() ->
    Ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; [ \"$(git rev-parse --is-inside-work-tree 2>/dev/null)\" = true ]"
        ],
        ""
    ),
    (al_nth(0, Ex) =:= 0).

%% Handle --setup-git-diff: configure diff.alien.textconv with a canonical render path and safely update .gitattributes.
% !caps: (!io !fs !exec !try)
% -spec xac_do_setup_git_diff(xac_opts(), string(), integer()) -> integer().
xac_do_setup_git_diff(Opts, SelfDir, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "setup-git-diff", e, 1, T0)),
        (render_bin0(xac_resolve_render_bin(Opts, SelfDir)))(),
        begin
            RenderBin = xac_realpath('render-bin0'),
            Lang = maps:get("setup-git-diff", Opts, nil),
            Textconv = (xac_sh_quote(RenderBin) ++ " --lang " ++ xac_sh_quote(Lang) ++ " --file"),
            AttrLine = "*.aln diff=alien",
            Dry = (not al_null(maps:get("dry-run", Opts, nil))),
            case ((RenderBin =:= nil orelse RenderBin =:= []) orelse (not al_truthy(xac_abs_path_p(RenderBin)))) of
                true -> xac_err_opts(
                    Opts,
                    "setup-git-diff",
                    ("refusing to store a non-absolute render path in git config: " ++ 'render-bin0'),
                    1,
                    T0
                );
                false -> case al_truthy(xac_gitattributes_unsafe_p()) of
                    true -> xac_err_opts(
                        Opts,
                        "setup-git-diff",
                        ".gitattributes is a symlink or not a regular file; refusing to modify it",
                        1,
                        T0
                    );
                    false -> case ((not al_truthy(Dry)) andalso (not al_truthy(xac_in_git_work_tree_p()))) of
                        true -> xac_err_opts(
                            Opts,
                            "setup-git-diff",
                            "not inside a git work tree (run --setup-git-diff from within a git repository); nothing was written",
                            1,
                            T0
                        );
                        false -> case al_truthy(Dry) of
                            true -> Ms = xac_format_ms((sys_time_ns() - T0)),
                            case al_truthy(maps:get("json", Opts, nil)) of
                                true ->
                                    print(
                                        bytes_concat(
                                            [
                                                "{\"ok\":true,\"stage\":\"setup-git-diff\",\"dry_run\":true,\"lang\":",
                                                xac_json_str(Lang),
                                                ",\"config_key\":\"diff.alien.textconv\"",
                                                ",\"textconv\":",
                                                xac_json_str(Textconv),
                                                ",\"attr\":",
                                                xac_json_str(AttrLine),
                                                ",\"ms\":",
                                                Ms,
                                                "}"
                                            ]
                                        )
                                    );
                                false ->
                                    print(("Would run: git config diff.alien.textconv \"" ++ Textconv ++ "\"")),
                                    print(("Would ensure .gitattributes contains: " ++ AttrLine))
                            end,
                            0;
                            false -> Ga = xac_ensure_gitattributes(AttrLine),
                            case (not (al_nth(0, Ga) =:= 0)) of
                                true ->
                                    xac_err_opts(
                                        Opts,
                                        "setup-git-diff",
                                        xac_pick_err_msg(al_nth(1, Ga), al_nth(2, Ga), "failed to update .gitattributes"),
                                        1,
                                        T0
                                    );
                                false ->
                                    Ex = sys_exec(["git", "config", "diff.alien.textconv", Textconv], ""),
                                    Rc = al_nth(0, Ex),
                                    Out = al_nth(1, Ex),
                                    Err = al_nth(2, Ex),
                                    case (not (Rc =:= 0)) of
                                        true ->
                                            xac_err_opts(
                                                Opts,
                                                "setup-git-diff",
                                                xac_pick_err_msg(Out, Err, "git config diff.alien.textconv failed"),
                                                xac_norm_rc(Rc),
                                                T0
                                            );
                                        false ->
                                            Ms_1 = xac_format_ms((sys_time_ns() - T0)),
                                            case al_truthy(maps:get("json", Opts, nil)) of
                                                true ->
                                                    print(
                                                        bytes_concat(
                                                            [
                                                                "{\"ok\":true,\"stage\":\"setup-git-diff\",\"dry_run\":false,\"lang\":",
                                                                xac_json_str(Lang),
                                                                ",\"config_key\":\"diff.alien.textconv\"",
                                                                ",\"textconv\":",
                                                                xac_json_str(Textconv),
                                                                ",\"attr\":",
                                                                xac_json_str(AttrLine),
                                                                ",\"ms\":",
                                                                Ms_1,
                                                                "}"
                                                            ]
                                                        )
                                                    );
                                                false ->
                                                    print(("Configured git diff.alien.textconv -> " ++ Textconv)),
                                                    print(("Ensured .gitattributes contains: " ++ AttrLine))
                                            end,
                                            0
                                    end
                            end
                        end
                    end
                end
            end
        end
    ).

%% Reject --caps and --check-contracts when invoked in a mode that does not enforce them.
% -spec xac_unsupported_sec_flags_err(xac_opts(), string()) -> any().
xac_unsupported_sec_flags_err(Opts, Mode) ->
    case (not al_null(maps:get("caps", Opts, nil))) of
        true -> (Mode ++ " does not support --caps");
        false -> case al_truthy(maps:get("check-contracts", Opts, nil)) of
            true -> (Mode ++ " does not support --check-contracts");
            false -> nil
        end
    end.

%% Reject compiler flags (--caps, --check-contracts, --shake, --profile, --trace, --minos, --sdk-version, --lib-prefix,
%% or non-x86-64-linux --acr) unsupported by XAO linker mode.
% -spec xac_unsupported_xao_flags_err(xac_opts(), string()) -> any().
xac_unsupported_xao_flags_err(Opts, Mode) ->
    SecErr = xac_unsupported_sec_flags_err(Opts, Mode),
    case (not (SecErr =:= nil orelse SecErr =:= [])) of
        true -> SecErr;
        false -> case (al_truthy(maps:get("acr", Opts, nil)) andalso
            (not (xac_xao_link_target(Opts) =:= "x86_64-linux"))) of
            true -> (Mode ++ " does not support --acr for non-x86-64-linux targets");
            false -> case (al_truthy(maps:get("acr", Opts, nil)) andalso al_truthy(maps:get("acr-rt-qos", Opts, nil))) of
                true -> (Mode ++ " does not support --acr-rt-qos");
                false -> case al_truthy(maps:get("shake", Opts, nil)) of
                    true -> (Mode ++ " does not support --shake");
                    false -> case al_truthy(maps:get("profile", Opts, nil)) of
                        true -> (Mode ++ " does not support --profile / --profile-json");
                        false -> case (not al_null(maps:get("trace", Opts, nil))) of
                            true -> (Mode ++ " does not support --trace");
                            false -> case (not al_null(maps:get("minos", Opts, nil))) of
                                true -> (Mode ++ " does not support --minos");
                                false -> case (not al_null(maps:get("sdk-version", Opts, nil))) of
                                    true -> (Mode ++ " does not support --sdk-version");
                                    false -> case (not al_null(maps:get("lib-prefix", Opts, nil))) of
                                        true -> (Mode ++ " does not support --lib-prefix");
                                        false -> case (not al_null(maps:get("lib-tc", Opts, nil))) of
                                            true -> (Mode ++ " does not support --lib-tc");
                                            false -> case al_truthy(maps:get("win64-leaf-tier2", Opts, nil)) of
                                                true -> (Mode ++ " does not support --win64-leaf-tier2");
                                                false -> case al_truthy(maps:get("freestanding", Opts, nil)) of
                                                    true -> (Mode ++ " does not support --freestanding");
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

%% Build the Alien expression that unpacks validated --args and appends optional --file-arg/--aln-file-arg values.
% -spec xac_sjit_args_expr(any(), boolean()) -> string().
xac_sjit_args_expr(FargSnap, HasLfarg) ->
    E0 = "(if (and (pairp raw-args) (null (cdr raw-args)) (let ((a0 (car raw-args))) (or (null a0) (and (pairp a0) (xac-proper-list-p a0))))) (car raw-args) (error \"invalid --args: expected single proper list\"))",
    E1 = case (FargSnap =:= nil orelse FargSnap =:= []) of
        true -> E0;
        false -> ("(append " ++ E0 ++ " (list (read-file " ++ xac_lisp_str(FargSnap) ++ ")))")
    end,
    E2 = case (HasLfarg =:= nil orelse HasLfarg =:= []) of
        true -> E1;
        false -> ("(append " ++ E1 ++ " (list lfval))")
    end,
    E2.

%% Generate the temporary Alien driver module invoking xa-jit-sandbox or xa-jit-sandbox-isolated (Tier-2 seccomp).
% -spec xac_sjit_driver_src(any(), boolean(), string(), string(), string(), string(), string(), boolean()) -> string().
xac_sjit_driver_src(FargSnap, HasLfarg, FnName, CapsStr, MaxBytes, MaxSteps, TimeoutMs, SafeJit) ->
    ArgsExpr = xac_sjit_args_expr(FargSnap, HasLfarg),
    Hdr = case (al_truthy(SafeJit) andalso al_truthy(HasLfarg)) of
        true -> "(xac-safe-jit-run b c r)";
        false -> case al_truthy(SafeJit) of
            true -> "(xac-safe-jit-run b r)";
            false -> case al_truthy(HasLfarg) of
                true -> "(xac-safe-jit-run a b c r)";
                false -> "(xac-safe-jit-run a b r)"
            end
        end
    end,
    ProgParam = case al_truthy(SafeJit) of
        true -> "(src-str str)";
        false -> "(forms (list a))"
    end,
    Params = case al_truthy(HasLfarg) of
        true -> ("(" ++ ProgParam ++ " (raw-args (list (list b))) (lfval (list c)))");
        false -> ("(" ++ ProgParam ++ " (raw-args (list (list b))))")
    end,
    CapsAnn = case (FargSnap =:= nil orelse FargSnap =:= []) of
        true -> "!jit";
        false -> "(!jit !fs-ro)"
    end,
    SbCall = case al_truthy(SafeJit) of
        true -> ("(xa-jit-sandbox-isolated src-str " ++ xac_lisp_str(FnName) ++ " args \"none\" " ++ MaxBytes ++ " " ++ MaxSteps ++ " " ++ TimeoutMs ++ ")");
        false -> ("(xa-jit-sandbox forms " ++ xac_lisp_str(FnName) ++ " args " ++ xac_lisp_str(CapsStr) ++ " " ++ MaxBytes ++ " " ++ MaxSteps ++ ")")
    end,
    bytes_concat(
        [
            "(def (xac-proper-list-p a) ((xs (list a))) -> bool\n",
            "  (if (null xs) t (let ((tl (cdr xs))) (if (null tl) t (if (pairp tl) (xac-proper-list-p tl) nil)))))\n",
            "(def ",
            Hdr,
            " ",
            Params,
            " -> r ",
            CapsAnn,
            "\n",
            "  (let* ((args ",
            ArgsExpr,
            ")\n",
            "         (res ",
            SbCall,
            "))\n",
            "    (if (and (vecp res) (fx>= (len res) 2) (eq (at res 0) 'ok))\n",
            "      (at res 1)\n",
            "      (let ((emsg (if (and (vecp res) (fx>= (len res) 2)) (at res 1) \"sandbox execution failed\")))\n",
            "        (error (if (stringp emsg) emsg (format-sexp emsg)))))))\n"
        ]
    ).

%% Report whether the host kernel runs natively on AArch64 (`uname -m` is aarch64 or arm64).
% !caps: !exec
% -spec xac_jit_host_a64_p() -> boolean().
xac_jit_host_a64_p() ->
    Ex = sys_exec(["uname", "-m"], ""),
    M = case (al_nth(0, Ex) =:= 0) of
        true -> xac_trim(al_nth(1, Ex));
        false -> ""
    end,
    ((M =:= "aarch64") orelse (M =:= "arm64")).

%% Report whether the host OS kernel is Darwin (`uname -s` is Darwin).
% !caps: !exec
% -spec xac_host_darwin_p() -> boolean().
xac_host_darwin_p() ->
    Ex = sys_exec(["uname", "-s"], ""),
    S = case (al_nth(0, Ex) =:= 0) of
        true -> xac_trim(al_nth(1, Ex));
        false -> ""
    end,
    (S =:= "Darwin").

%% Report whether this CLI runs on a macOS Apple Silicon host: a zero-fork stat of the macOS SystemVersion.plist
%% gates the `uname -sm` check, so a Linux host only pays one failed stat and never forks.
% !caps: (!fs-ro !exec !try)
% -spec xac_host_macos_arm64_p() -> boolean().
xac_host_macos_arm64_p() ->
    case al_truthy(xac_regular_file_p("/System/Library/CoreServices/SystemVersion.plist")) of
        true ->
            begin
                Ex = sys_exec(["uname", "-sm"], ""),
                ((al_nth(0, Ex) =:= 0) andalso (xac_trim(al_nth(1, Ex)) =:= "Darwin arm64"))
            end;
        false -> nil
    end.

%% True when opts describe a source build (a --file/--aln-manifest input with no non-compile mode such as --fmt,
%% --lean, --verify, --emit-air or --jit-aln), the only invocations whose default target follows the host.
% local
% -spec xac_source_build_p(xac_opts()) -> boolean().
xac_source_build_p(Opts) ->
    (((not al_null(maps:get("file", Opts, nil))) orelse
            (not al_null(maps:get("manifest", Opts, nil)))) andalso
        al_null(maps:get("help", Opts, nil)) andalso
        al_null(xac_active_non_compile_flag(Opts))).

%% Native macOS Apple Silicon host defaults: a source build without --target targets aarch64-apple-darwin, and an
%% aarch64-apple-darwin build links through host clang: --bin/--out-elf <path> becomes --link-exe <path>, and a build
%% without any output flag links a private temporary executable (`darwin-tmp-link`; run under --run or --acr, then
%% removed). Linux hosts and explicit non-Darwin targets keep their options unchanged.
% !caps: (!fs-ro !exec !try)
% -spec xac_host_darwin_opts(xac_opts()) -> xac_opts().
xac_host_darwin_opts(Opts) ->
    Tgt = maps:get("target", Opts, nil),
    case ((not al_truthy(xac_source_build_p(Opts))) orelse
        (not ((Tgt =:= nil orelse Tgt =:= []) orelse (Tgt =:= "aarch64-apple-darwin"))) orelse
        (not al_truthy(xac_host_macos_arm64_p()))) of
        true -> Opts;
        false ->
            O1 = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> al_put(Opts, "target", "aarch64-apple-darwin");
                false -> Opts
            end,
            case al_truthy(maps:get("lib", O1, nil)) of
                true -> O1;
                false -> case ((not al_null(maps:get("bin", O1, nil))) andalso (xac_output_mode_count(O1) =:= 1)) of
                    true -> al_put(maps:remove("bin", O1), "link-exe", maps:get("bin", O1, nil));
                    false -> case (xac_output_mode_count(O1) =:= 0) of
                        true -> al_put(O1, "darwin-tmp-link", true);
                        false -> O1
                    end
                end
            end
    end.

%% Apply `xac-host-darwin-opts` to a successful option parse, passing parse errors through unchanged.
% !caps: (!fs-ro !exec !try)
% -spec xac_host_darwin_result(xac_result(any())) -> xac_result(any()).
xac_host_darwin_result(R) ->
    case al_truthy(al_car(R)) of
        true -> al_cons(true, xac_host_darwin_opts(al_cdr(R)));
        false -> R
    end.

%% Validate a PATH-discovered helper before exec: absolute, regular, executable and free of control characters, then
%% `chk_hit`: neither it nor its directory is world-writable, every ancestor of the path and of its readlink -f target
%% passes `anc_ok`, and entries under $HOME are owned by the current user.
% !caps: (!fs-ro !exec !try)
% -spec xac_jit_safe_exec_p(any()) -> boolean().
xac_jit_safe_exec_p(Path) ->
    case ((not is_list(Path)) orelse
        (not al_truthy(xac_abs_path_p(Path))) orelse
        (not al_truthy(xac_regular_file_p(Path))) orelse
        (not al_truthy(xac_executable_p(Path))) orelse
        al_truthy(xac_has_bad_path_ctrl_p(Path))) of
        true -> nil;
        false -> (al_nth(0, sys_exec(["/bin/sh", "-c", (xac_sh_trust_fns() ++ "; chk_hit \"$1\""), "_", Path], "")) =:= 0)
    end.

%% Locate one qemu binary: a system bin dir or verified ~/.local/bin first, else the first vetted absolute-$PATH hit
%% (`path_hit`) that also passes `xac-jit-safe-exec-p`; nil when absent or unsafe.
% !caps: (!fs-ro !exec !try)
% -spec xac_jit_find_qemu_one(string()) -> any().
xac_jit_find_qemu_one(Name) ->
    Q1 = xac_resolve_ext_bin(Name),
    case (al_truthy(xac_abs_path_p(Q1)) andalso
        al_truthy(xac_regular_file_p(Q1)) andalso
        al_truthy(xac_executable_p(Q1))) of
        true -> Q1;
        false ->
            Ex = sys_exec(["/bin/sh", "-c", (xac_sh_trust_fns() ++ "; path_hit \"$1\""), "_", Name], ""),
            Q2 = case (al_nth(0, Ex) =:= 0) of
                true -> al_nth(1, Ex);
                false -> nil
            end,
            case al_truthy(xac_jit_safe_exec_p(Q2)) of
                true -> Q2;
                false -> nil
            end
    end.

%% Locate qemu-aarch64 (or qemu-aarch64-static) used to run AArch64 compiler binaries on non-AArch64 hosts.
% !caps: (!fs-ro !exec !try)
% -spec xac_jit_find_qemu() -> any().
xac_jit_find_qemu() ->
    Q1 = xac_jit_find_qemu_one("qemu-aarch64"),
    case (not (Q1 =:= nil orelse Q1 =:= [])) of
        true -> Q1;
        false -> xac_jit_find_qemu_one("qemu-aarch64-static")
    end.

%% Read a little-endian u16 at `off` of a raw byte string.
% -spec xac_jit_u16_at(any(), integer()) -> integer().
xac_jit_u16_at(Raw, Off) ->
    (al_at(Raw, Off) bor al_wrap((al_at(Raw, al_wrap((Off + 1))) bsl 8))).

%% Read a little-endian u64 at `off`, returning -1 for values >= 2^60 (never valid ELF offsets or sizes here).
% -spec xac_jit_u64_at(any(), integer()) -> integer().
xac_jit_u64_at(Raw, Off) ->
    Lo = bytes_u32_at(Raw, Off),
    Hi = bytes_u32_at(Raw, al_wrap((Off + 4))),
    case (Hi < 268435456) of
        true -> al_wrap((Lo + al_wrap((Hi bsl 32))));
        false -> -1
    end.

%% Round a note field size up to the ELF 4-byte note alignment.
% -spec xac_jit_align4(integer()) -> integer().
xac_jit_align4(N) ->
    R = (N band 3),
    case (R =:= 0) of
        true -> N;
        false -> al_wrap((N + al_wrap((4 - R))))
    end.

%% Collect `(file-start . file-end)` ranges of non-empty PT_LOAD segments, or 'invalid when any PT_LOAD lies
%% outside the file or has memsz < filesz.
% -spec xac_jit_collect_loads(any(), integer(), integer(), integer(), integer(), any()) -> any().
xac_jit_collect_loads(Raw, Flen, Phoff, I, Phnum, Acc) ->
    case (I >= Phnum) of
        true -> Acc;
        false ->
            Ph = al_wrap((Phoff + al_wrap((I * 56)))),
            Pty = bytes_u32_at(Raw, Ph),
            case (Pty =:= 1) of
                true ->
                    Poff = xac_jit_u64_at(Raw, al_wrap((Ph + 8))),
                    Pfsz = xac_jit_u64_at(Raw, al_wrap((Ph + 32))),
                    Pmsz = xac_jit_u64_at(Raw, al_wrap((Ph + 40))),
                    case ((Poff < 0) orelse
                        (Pfsz < 0) orelse
                        (Pmsz < Pfsz) orelse
                        (Poff > Flen) orelse
                        (Pfsz > al_wrap((Flen - Poff)))) of
                        true -> invalid;
                        false ->
                            xac_jit_collect_loads(
                                Raw,
                                Flen,
                                Phoff,
                                al_wrap((I + 1)),
                                Phnum,
                                case (Pfsz > 0) of
                                    true -> al_cons(al_cons(Poff, al_wrap((Poff + Pfsz))), Acc);
                                    false -> Acc
                                end
                            )
                    end;
                false -> xac_jit_collect_loads(Raw, Flen, Phoff, al_wrap((I + 1)), Phnum, Acc)
            end
    end.

%% True iff the file range [lo, hi) lies entirely inside one collected PT_LOAD range.
% -spec xac_jit_in_loads_p(integer(), integer(), any()) -> boolean().
xac_jit_in_loads_p(Lo, Hi, Loads) ->
    case (Loads =:= nil orelse Loads =:= []) of
        true -> nil;
        false -> case ((Lo >= al_car(al_car(Loads))) andalso (Hi =< al_cdr(al_car(Loads)))) of
            true -> true;
            false -> xac_jit_in_loads_p(Lo, Hi, al_cdr(Loads))
        end
    end.

%% Walk the ELF notes in [pos, end) for the `ALIEN_AIR_1` JIT capability note (type 0x41495201) whose descriptor
%% matches the ELF machine: 'm4b-x64-jit (EM_X86_64) or 'a64-air-jit (EM_AARCH64); nil if none is present.
% -spec xac_jit_scan_note_entries(any(), integer(), integer(), integer()) -> any().
xac_jit_scan_note_entries(Raw, Pos, End, Emach) ->
    case (al_wrap((Pos + 12)) > End) of
        true -> nil;
        false ->
            Nsz = bytes_u32_at(Raw, Pos),
            Dsz = bytes_u32_at(Raw, al_wrap((Pos + 4))),
            Nty = bytes_u32_at(Raw, al_wrap((Pos + 8))),
            case ((Nsz > 1024) orelse (Dsz > 4096)) of
                true -> nil;
                false ->
                    Npad = xac_jit_align4(Nsz),
                    Dpad = xac_jit_align4(Dsz),
                    Nxt = al_wrap((al_wrap((Pos + 12)) + al_wrap((Npad + Dpad)))),
                    case ((Nxt =< Pos) orelse (Nxt > End)) of
                        true -> nil;
                        false -> case ((Nty =:= 1095324161) andalso
                            (Nsz =:= 12) andalso
                            (Dsz =:= 16) andalso
                            (al_sub(Raw, al_wrap((Pos + 12)), al_wrap((Pos + 24))) =:= ("ALIEN_" ++ "AIR_1" ++ bytes_byte(0)))) of
                            true -> Desc = al_sub(Raw, al_wrap((Pos + 24)), al_wrap((Pos + 40))),
                            case ((Emach =:= 62) andalso (Desc =:= ("M4B_X64_" ++ "JIT_V01" ++ bytes_byte(0)))) of
                                true -> 'm4b-x64-jit';
                                false -> case ((Emach =:= 183) andalso (Desc =:= ("A64_AIR_" ++ "JIT_V01" ++ bytes_byte(0)))) of
                                    true -> 'a64-air-jit';
                                    false -> xac_jit_scan_note_entries(Raw, Nxt, End, Emach)
                                end
                            end;
                            false -> xac_jit_scan_note_entries(Raw, Nxt, End, Emach)
                        end
                    end
            end
    end.

%% Scan every PT_NOTE program header lying inside a PT_LOAD segment for the AIR JIT capability note.
% -spec xac_jit_scan_note_phdrs(any(), integer(), integer(), integer(), integer(), any(), integer()) -> any().
xac_jit_scan_note_phdrs(Raw, Flen, Phoff, I, Phnum, Loads, Emach) ->
    case (I >= Phnum) of
        true -> nil;
        false ->
            Ph = al_wrap((Phoff + al_wrap((I * 56)))),
            Pty = bytes_u32_at(Raw, Ph),
            case (Pty =:= 4) of
                true ->
                    Poff = xac_jit_u64_at(Raw, al_wrap((Ph + 8))),
                    Pfsz = xac_jit_u64_at(Raw, al_wrap((Ph + 32))),
                    Pmsz = xac_jit_u64_at(Raw, al_wrap((Ph + 40))),
                    Hit = case ((Poff >= 64) andalso
                        (Pfsz >= 12) andalso
                        (Pfsz =< 65536) andalso
                        (Pmsz >= Pfsz) andalso
                        (Poff =< Flen) andalso
                        (Pfsz =< al_wrap((Flen - Poff))) andalso
                        al_truthy(xac_jit_in_loads_p(Poff, al_wrap((Poff + Pfsz)), Loads))) of
                        true -> xac_jit_scan_note_entries(Raw, Poff, al_wrap((Poff + Pfsz)), Emach);
                        false -> nil
                    end,
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> Hit;
                        false -> xac_jit_scan_note_phdrs(Raw, Flen, Phoff, al_wrap((I + 1)), Phnum, Loads, Emach)
                    end;
                false -> xac_jit_scan_note_phdrs(Raw, Flen, Phoff, al_wrap((I + 1)), Phnum, Loads, Emach)
            end
    end.

%% Structurally inspect a static ELF64 LE executable (ET_EXEC, EV_CURRENT, 64-byte header) and return (e_machine .
%% note-kind) where note-kind is the AIR JIT capability found via PT_NOTE (or nil); (0 . nil) for unreadable, non-ELF
%% or malformed files. Marker bytes appended to a file or stored in user data never count: only a bounded PT_NOTE
%% inside a PT_LOAD does.
% !caps: (!fs-ro !try)
% -spec xac_jit_inspect_bin(string()) -> {integer(), any()}.
xac_jit_inspect_bin(Path) ->
    case ((not al_truthy(xac_regular_file_p(Path))) orelse (xac_file_size(Path) > 268435456)) of
        true -> [0];
        false ->
            Tr = al_try(fun() -> mmap_file(Path) end),
            case ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso
                (al_len(Tr) >= 2) andalso
                (al_at(Tr, 0) =:= ok)) of
                true ->
                    Raw = al_at(Tr, 1),
                    Flen = case is_list(Raw) of
                        true -> al_len(Raw);
                        false -> 0
                    end,
                    case ((Flen >= 64) andalso
                        (al_at(Raw, 0) =:= 127) andalso
                        (al_at(Raw, 1) =:= 69) andalso
                        (al_at(Raw, 2) =:= 76) andalso
                        (al_at(Raw, 3) =:= 70) andalso
                        (al_at(Raw, 4) =:= 2) andalso
                        (al_at(Raw, 5) =:= 1) andalso
                        (al_at(Raw, 6) =:= 1)) of
                        true ->
                            Etype = xac_jit_u16_at(Raw, 16),
                            Emach = xac_jit_u16_at(Raw, 18),
                            Phoff = xac_jit_u64_at(Raw, 32),
                            Phent = xac_jit_u16_at(Raw, 54),
                            Phnum = xac_jit_u16_at(Raw, 56),
                            case ((Etype =:= 2) andalso
                                (bytes_u32_at(Raw, 20) =:= 1) andalso
                                (xac_jit_u16_at(Raw, 52) =:= 64) andalso
                                (Phent =:= 56) andalso
                                (Phnum >= 1) andalso
                                (Phnum =< 128) andalso
                                (Phoff >= 64) andalso
                                (Phoff =< Flen) andalso
                                (al_wrap((Phnum * 56)) =< al_wrap((Flen - Phoff)))) of
                                true ->
                                    Loads = xac_jit_collect_loads(Raw, Flen, Phoff, 0, Phnum, nil),
                                    case ((Loads =:= invalid) orelse (Loads =:= nil orelse Loads =:= [])) of
                                        true -> [0];
                                        false -> al_cons(Emach, xac_jit_scan_note_phdrs(Raw, Flen, Phoff, 0, Phnum, Loads, Emach))
                                    end;
                                false -> [0]
                            end;
                        false -> [0]
                    end;
                false -> [0]
            end
    end.

%% Resolve the JIT compiler: an explicit --compiler wins; otherwise prefer an `alt-name` build (e.g.
%% alien-compiler-a64) next to the CLI's real executable, or on an absolute $PATH entry when it passes
%% `xac-jit-safe-exec-p`, before the default alien-compiler.
% !caps: (!fs-ro !exec !try)
% -spec xac_jit_resolve_comp_for(xac_opts(), string(), any()) -> xac_result(string()).
xac_jit_resolve_comp_for(Opts, SelfDir, AltName) ->
    case (al_null(maps:get("compiler", Opts, nil)) andalso is_list(AltName)) of
        true ->
            Sib = xac_probe_exec(xac_join_all(xac_real_self_dir(SelfDir), [AltName])),
            Hit = case (Sib =:= nil orelse Sib =:= []) of
                true ->
                    Ph = xac_which(AltName),
                    case al_truthy(xac_jit_safe_exec_p(Ph)) of
                        true -> Ph;
                        false -> nil
                    end;
                false -> Sib
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xac_resolve_compiler(Opts, SelfDir);
                false -> al_cons(true, Hit)
            end;
        false -> xac_resolve_compiler(Opts, SelfDir)
    end.

%% Absolute, symlink-resolved form of a compiler path for running it under qemu-aarch64, whose option parser would
%% otherwise take a relative path such as `-x/comp` for a flag; the path itself when it cannot be resolved.
% !caps: (!fs-ro !try)
% -spec xac_jit_abs_comp(string()) -> string().
xac_jit_abs_comp(Comp) ->
    Rp = xac_realpath(Comp),
    case (is_list(Rp) andalso al_truthy(xac_abs_path_p(Rp))) of
        true -> Rp;
        false -> Comp
    end.

%% Resolve how to run a --jit-aln compiler as (exec-prefix . compiler): AArch64 targets need an AArch64 AIR binary
%% carrying the A64 JIT note (through qemu-aarch64 off-host); x86-64 needs a compiler carrying the M4B x86-64 JIT note.
% !caps: (!fs-ro !exec !try)
% -spec xac_jit_resolve_runner(xac_opts(), string()) -> xac_result(any()).
xac_jit_resolve_runner(Opts, SelfDir) ->
    case al_truthy(xac_a64_target_p(Opts)) of
        true -> HostA64 = xac_jit_host_a64_p(),
        Qbin = case al_truthy(HostA64) of
            true -> nil;
            false -> xac_jit_find_qemu()
        end,
        case ((not al_truthy(HostA64)) andalso (Qbin =:= nil orelse Qbin =:= [])) of
            true -> al_cons(nil, "--jit-aln --target aarch64-linux requires qemu-aarch64 on this host (not found)");
            false ->
                Cr = xac_jit_resolve_comp_for(Opts, SelfDir, "alien-compiler-a64"),
                case al_null(al_car(Cr)) of
                    true -> Cr;
                    false ->
                        Comp = al_cdr(Cr),
                        Info = xac_jit_inspect_bin(Comp),
                        case (al_cdr(Info) =:= 'a64-air-jit') of
                            true -> case (Qbin =:= nil orelse Qbin =:= []) of
                                true -> [true | al_cons(nil, Comp)];
                                false -> [true | al_cons([Qbin], xac_jit_abs_comp(Comp))]
                            end;
                            false -> case (al_car(Info) =:= 183) of
                                true -> al_cons(nil, ("--jit-aln --target aarch64-linux requires a JIT-capable AArch64 AIR compiler binary (missing A64 AIR JIT ELF note in: " ++ Comp ++ ")"));
                                false -> al_cons(nil, ("--jit-aln --target aarch64-linux requires an AArch64 AIR compiler binary (pass --compiler <aarch64-compiler>; got non-AArch64 binary: " ++ Comp ++ ")"))
                            end
                        end
                end
        end;
        false -> Cr_1 = xac_resolve_compiler(Opts, SelfDir),
        case al_null(al_car(Cr_1)) of
            true -> Cr_1;
            false ->
                Comp_1 = al_cdr(Cr_1),
                case (al_cdr(xac_jit_inspect_bin(Comp_1)) =:= 'm4b-x64-jit') of
                    true -> [true | al_cons(nil, Comp_1)];
                    false -> al_cons(nil, ("--jit-aln requires a JIT-capable x86-64 compiler binary (missing M4B x86-64 JIT ELF note in: " ++ Comp_1 ++ ")"))
                end
        end
    end.

%% Snapshot inputs into a private temp dir, execute the generated Tier-1/Tier-2 JIT sandbox driver (behind `exec-pfx`,
%% e.g. qemu-aarch64, when non-nil), and format output.
% !caps: (!io !fs !exec !try)
% -spec xac_sjit_run_driver(xac_opts(), xac_strlist(), string(), string(), list(any()), string(), string(), string(), string(), string(), boolean(), integer()) -> integer().
xac_sjit_run_driver(Opts, ExecPfx, Compiler, JitPath, IoPack, FnName, CapsStr, MaxBytes, MaxSteps, TimeoutMs, SafeJit, T0) ->
    xac_let_ok_with(
        e(xac_err_opts(Opts, "jit", e, 1, T0)),
        (tmp_dir(xac_mktemp_dir("xa_cli_sjit")))(),
        begin
            InputPath = xac_path_join('tmp-dir', "input.aln"),
            DriverPath = xac_path_join('tmp-dir', "driver.aln"),
            Src = al_nth(0, IoPack),
            ArgsSrc = al_nth(1, IoPack),
            ArgsBody = case al_truthy(ArgsSrc) of
                true ->
                    Sb = xac_skip_shebang(ArgsSrc, al_len(ArgsSrc)),
                    case (Sb > 0) of
                        true -> al_sub(ArgsSrc, Sb, al_len(ArgsSrc));
                        false -> ArgsSrc
                    end;
                false -> nil
            end,
            FargData = al_nth(2, IoPack),
            LfargData = al_nth(3, IoPack),
            WrappedArgs = case al_truthy(ArgsBody) of
                true -> ("((" ++ ArgsBody ++ "\n))");
                false -> "((nil))"
            end,
            HasFarg = (not (FargData =:= nil orelse FargData =:= [])),
            HasLfarg = (not (LfargData =:= nil orelse LfargData =:= [])),
            FargSnap = case al_truthy(HasFarg) of
                true -> xac_path_join('tmp-dir', "file_arg.dat");
                false -> nil
            end,
            LfargSnap = case al_truthy(HasLfarg) of
                true -> xac_path_join('tmp-dir', "aln_file_arg.aln");
                false -> nil
            end,
            _W1 = write_file(InputPath, Src),
            _W1b = case al_truthy(HasFarg) of
                true -> write_file(FargSnap, FargData);
                false -> nil
            end,
            _W1c = case al_truthy(HasLfarg) of
                true -> write_file(LfargSnap, LfargData);
                false -> nil
            end,
            Drv = xac_sjit_driver_src(FargSnap, HasLfarg, FnName, CapsStr, MaxBytes, MaxSteps, TimeoutMs, SafeJit),
            _W3 = write_file(DriverPath, Drv),
            InFlag = case al_truthy(SafeJit) of
                true -> "--file-arg";
                false -> "--aln-file-arg"
            end,
            R0 = lists:reverse((ExecPfx ++ [
            Compiler,
            "--jit-aln",
            DriverPath,
            "--call",
            "xac-safe-jit-run",
            InFlag,
            InputPath,
            "--args",
            WrappedArgs
        ])),
            R0b = case al_truthy(HasLfarg) of
                true -> xac_push_opt_kv(R0, "--aln-file-arg", LfargSnap);
                false -> R0
            end,
            R1 = xac_push_opt_flag(R0b, "--raw", maps:get("raw", Opts, nil)),
            R2 = xac_push_opt_flag(R1, "--format-program", maps:get("format-program", Opts, nil)),
            R3 = xac_push_opt_flag(R2, "--gc-stats", maps:get("gc-stats", Opts, nil)),
            GcszS = maps:get("gc-size", Opts, nil),
            R4 = case al_truthy(xac_pos_uint_str(GcszS)) of
                true -> xac_push_opt_kv(R3, "--gc-size", GcszS);
                false -> R3
            end,
            R5 = xac_push_opt_flag(R4, "--no-typecheck", maps:get("no-typecheck", Opts, nil)),
            R6 = xac_push_opt_flag(R5, "--strict-types", maps:get("strict-types", Opts, nil)),
            Cmd = lists:reverse(R6),
            Ex = sys_exec(Cmd, ""),
            _Rm = xac_rm_temp_dir('tmp-dir'),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            Nrc = xac_norm_rc(Rc),
            ModeS = case al_truthy(SafeJit) of
                true -> "safe-jit";
                false -> "sandbox"
            end,
            case al_truthy(maps:get("json", Opts, nil)) of
                true ->
                    case (Rc =:= 0) of
                        true ->
                            print(
                                bytes_concat(
                                    [
                                        "{\"ok\":true,\"stage\":\"jit\",\"mode\":",
                                        xac_json_str(ModeS),
                                        ",\"file\":",
                                        xac_json_str(JitPath),
                                        ",\"fn\":",
                                        xac_json_str(FnName),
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
                        false ->
                            xac_emit_json_err_fn(
                                "jit",
                                xac_pick_err_msg(Out, Err, "JIT sandbox execution failed"),
                                FnName,
                                Nrc,
                                T0
                            )
                    end;
                false ->
                    xac_forward_io(Out, Err),
                    Nrc
            end
        end
    ).

%% Handle --jit-aln with --sandbox or --safe-jit: enforce size/limit/caps guards, read inputs, and launch the sandbox driver.
% !caps: (!io !fs !exec !try)
% -spec xac_do_jit_sandboxed(xac_opts(), string(), boolean(), integer()) -> integer().
xac_do_jit_sandboxed(Opts, SelfDir, SafeJit, T0) ->
    CapsStr = al_map_get_or(Opts, "caps", "none"),
    MaxBytes = al_map_get_or(Opts, "max-bytes", "4194304"),
    MaxSteps = al_map_get_or(Opts, "max-steps", "1000000"),
    TimeoutMs = al_map_get_or(Opts, "timeout-ms", "5000"),
    FnName = al_map_get_or(Opts, "run", "main"),
    JitPath = maps:get("jit-aln", Opts, nil),
    ArgsRaw = maps:get("args", Opts, nil),
    Farg = maps:get("file-arg", Opts, nil),
    Lfarg = maps:get("aln-file-arg", Opts, nil),
    case al_truthy(maps:get("check-contracts", Opts, nil)) of
        true -> xac_err_opts(
            Opts,
            "jit",
            "--jit-aln --sandbox/--safe-jit does not support --check-contracts",
            1,
            T0
        );
        false -> case (al_truthy(SafeJit) andalso (not (CapsStr =:= "none"))) of
            true -> xac_err_opts(Opts, "jit", "--safe-jit requires --caps none (fail closed)", 1, T0);
            false -> case (not (al_truthy(xac_eval_limit_ok_p(MaxBytes)) andalso
                al_truthy(xac_eval_limit_ok_p(MaxSteps)) andalso
                al_truthy(xac_eval_limit_ok_p(TimeoutMs)))) of
                true -> xac_err_opts(
                    Opts,
                    "jit",
                    "--max-bytes, --max-steps, and --timeout-ms must be positive decimal integers (at most 18 digits)",
                    1,
                    T0
                );
                false -> case ((al_len(FnName) =:= 0) orelse
                    al_truthy(xac_has_bad_ctrl_p(FnName)) orelse
                    al_truthy(xac_has_bad_ctrl_p(CapsStr)) orelse
                    al_truthy(xac_has_bad_ctrl_p(JitPath)) orelse
                    al_truthy(xac_has_bad_ctrl_p(ArgsRaw)) orelse
                    al_truthy(xac_has_bad_ctrl_p(Farg)) orelse
                    al_truthy(xac_has_bad_ctrl_p(Lfarg))) of
                    true -> xac_err_opts(
                        Opts,
                        "jit",
                        "unsafe control character or empty function name in safe-jit input",
                        1,
                        T0
                    );
                    false -> case ((not (ArgsRaw =:= nil orelse ArgsRaw =:= [])) andalso (al_len(ArgsRaw) > 1048576)) of
                        true -> xac_err_opts(Opts, "jit", "--args exceeds 1048576 byte limit", 1, T0);
                        false -> case (not al_truthy(xac_regular_file_p(JitPath))) of
                            true -> xac_err_opts(Opts, "jit", ("JIT input file not found: " ++ JitPath), 1, T0);
                            false -> case (xac_file_size(JitPath) > 1048576) of
                                true -> xac_err_opts(Opts, "jit", ("JIT input file exceeds 1048576 byte limit: " ++ JitPath), 1, T0);
                                false -> case ((not (Farg =:= nil orelse Farg =:= [])) andalso
                                    ((not al_truthy(xac_regular_file_p(Farg))) orelse (xac_file_size(Farg) > 1048576))) of
                                    true -> xac_err_opts(Opts, "jit", ("--file-arg missing or exceeds 1048576 byte limit: " ++ Farg), 1, T0);
                                    false -> case ((not (Lfarg =:= nil orelse Lfarg =:= [])) andalso
                                        ((not al_truthy(xac_regular_file_p(Lfarg))) orelse (xac_file_size(Lfarg) > 1048576))) of
                                        true -> xac_err_opts(
                                            Opts,
                                            "jit",
                                            ("--aln-file-arg missing or exceeds 1048576 byte limit: " ++ Lfarg),
                                            1,
                                            T0
                                        );
                                        false -> xac_let_ok_with(
                                            e(xac_err_opts(Opts, "jit", e, 1, T0)),
                                            (args_src(xac_validate_args(ArgsRaw)))(runner(xac_jit_resolve_runner(Opts, SelfDir)), src(xac_try_read_file(JitPath)), farg_data(
                                                case (Farg =:= nil orelse Farg =:= []) of
                                                    true -> [true];
                                                    false -> xac_try_read_file(Farg)
                                                end
                                            ), lfarg_data(
                                                case (Lfarg =:= nil orelse Lfarg =:= []) of
                                                    true -> [true];
                                                    false -> xac_try_read_file(Lfarg)
                                                end
                                            )),
                                            case (al_len(src) > 1048576) of
                                                true -> xac_err_opts(Opts, "jit", ("JIT input file exceeds 1048576 byte limit: " ++ JitPath), 1, T0);
                                                false -> case ((not ('farg-data' =:= nil orelse 'farg-data' =:= [])) andalso (al_len('farg-data') > 1048576)) of
                                                    true -> xac_err_opts(Opts, "jit", ("--file-arg exceeds 1048576 byte limit: " ++ Farg), 1, T0);
                                                    false -> case ((not ('lfarg-data' =:= nil orelse 'lfarg-data' =:= [])) andalso
                                                        (al_len('lfarg-data') > 1048576)) of
                                                        true -> xac_err_opts(Opts, "jit", ("--aln-file-arg exceeds 1048576 byte limit: " ++ Lfarg), 1, T0);
                                                        false -> xac_sjit_run_driver(
                                                            Opts,
                                                            al_car(runner),
                                                            al_cdr(runner),
                                                            JitPath,
                                                            [src, 'args-src', 'farg-data', 'lfarg-data'],
                                                            FnName,
                                                            CapsStr,
                                                            MaxBytes,
                                                            MaxSteps,
                                                            TimeoutMs,
                                                            SafeJit,
                                                            T0
                                                        )
                                                    end
                                                end
                                            end
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Handle --jit-aln: validate the target (x86-64, or aarch64-linux through qemu off-host), then route --sandbox/--safe-jit to the
%% sandboxed driver or direct JIT; --fp-contract=fast is rejected for every JIT mode (no JIT frontend stamps it; off is its behavior).
% !caps: (!io !fs !exec !try)
% -spec xac_do_jit(xac_opts(), string(), integer()) -> integer().
xac_do_jit(Opts, SelfDir, T0) ->
    SafeJit = (not al_null(maps:get("safe-jit", Opts, nil))),
    Sandbox = (not al_null(maps:get("sandbox", Opts, nil))),
    A64 = xac_a64_target_p(Opts),
    case (maps:get("fp-contract", Opts, nil) =:= "fast") of
        true -> xac_err_opts(
            Opts,
            "jit",
            "--jit-aln does not support --fp-contract=fast (including --sandbox, --safe-jit, and --target aarch64-linux); use --fp-contract=off, or compile an ELF, XAO, or object build",
            1,
            T0
        );
        false -> case (not al_null(maps:get("bench", Opts, nil))) of
            true -> xac_err_opts(Opts, "jit", "--jit-aln does not support --bench", 1, T0);
            false -> case al_truthy(maps:get("profile", Opts, nil)) of
                true -> xac_err_opts(Opts, "jit", "--jit-aln does not support --profile / --profile-json", 1, T0);
                false -> case (not al_null(maps:get("trace", Opts, nil))) of
                    true -> xac_err_opts(Opts, "jit", "--jit-aln does not support --trace", 1, T0);
                    false -> case al_truthy(maps:get("format-program", Opts, nil)) of
                        true -> xac_err_opts(Opts, "jit", "--jit-aln does not support --format-program", 1, T0);
                        false -> case (al_truthy(A64) andalso al_truthy(SafeJit) andalso (not al_truthy(xac_jit_host_a64_p()))) of
                            true -> xac_err_opts(
                                Opts,
                                "jit",
                                "--jit-aln --target aarch64-linux --safe-jit requires a native aarch64 host (seccomp-bpf is unsupported under qemu-aarch64; use --sandbox for Tier-1 in-process sandboxing)",
                                1,
                                T0
                            );
                            false -> case (al_truthy(SafeJit) orelse al_truthy(Sandbox)) of
                                true -> xac_do_jit_sandboxed(Opts, SelfDir, SafeJit, T0);
                                false -> SecErr = xac_unsupported_sec_flags_err(Opts, "--jit-aln"),
                                case (not (SecErr =:= nil orelse SecErr =:= [])) of
                                    true -> xac_err_opts(Opts, "jit", SecErr, 1, T0);
                                    false ->
                                        JitPath = maps:get("jit-aln", Opts, nil),
                                        case (not al_truthy(xac_regular_file_p(JitPath))) of
                                            true -> xac_err_opts(Opts, "jit", ("JIT input file not found: " ++ JitPath), 1, T0);
                                            false ->
                                                xac_let_ok_with(
                                                    e(xac_err_opts(Opts, "jit", e, 1, T0)),
                                                    (runner(xac_jit_resolve_runner(Opts, SelfDir)))(),
                                                    xac_let_tagged(
                                                        e(xac_err_opts(Opts, "jit", e, 1, T0)),
                                                        bundled,
                                                        'bundled-path',
                                                        bpair,
                                                        xac_prepare_bundled_file_ex(Opts, JitPath, nil, SelfDir, runner),
                                                        begin
                                                            Mac = xac_macro_compile_input(Opts, runner, 'bundled-path', bpair),
                                                            Mpair = case (al_car(Mac) =:= expanded) of
                                                                true -> al_cdr(Mac);
                                                                false -> nil
                                                            end,
                                                            WorkPath = case al_truthy(Mpair) of
                                                                true -> al_cdr(Mpair);
                                                                false -> 'bundled-path'
                                                            end,
                                                            Compiler = al_cdr(runner),
                                                            RunFn = maps:get("run", Opts, nil),
                                                            Base0 = (al_car(runner) ++ case al_truthy(maps:get("no-typecheck", Opts, nil)) of
                                                            true -> [Compiler, "--no-typecheck", "--jit-aln", WorkPath];
                                                            false -> case al_truthy(maps:get("strict-types", Opts, nil)) of
                                                                true -> [Compiler, "--strict-types", "--jit-aln", WorkPath];
                                                                false -> [Compiler, "--jit-aln", WorkPath]
                                                            end
                                                        end),
                                                            Base1 = case (RunFn =:= nil orelse RunFn =:= []) of
                                                                true -> Base0;
                                                                false -> (Base0 ++ ["--call", RunFn])
                                                            end,
                                                            Cmd = xac_append_run_flags(Base1, Opts),
                                                            Ex = sys_exec(Cmd, ""),
                                                            Rc = al_nth(0, Ex),
                                                            Out = al_nth(1, Ex),
                                                            Err = al_nth(2, Ex),
                                                            Nrc = xac_norm_rc(Rc),
                                                            xac_cleanup_mac(Mpair),
                                                            xac_cleanup_bundle(bpair),
                                                            case al_truthy(maps:get("json", Opts, nil)) of
                                                                true ->
                                                                    case (Rc =:= 0) of
                                                                        true ->
                                                                            print(
                                                                                bytes_concat(
                                                                                    [
                                                                                        "{\"ok\":true,\"stage\":\"jit\",\"file\":",
                                                                                        xac_json_str(JitPath),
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
                                                                        false -> xac_emit_json_err("jit", xac_pick_err_msg(Out, Err, "JIT execution failed"), Nrc, T0)
                                                                    end;
                                                                false ->
                                                                    xac_forward_io(Out, Err),
                                                                    Nrc
                                                            end
                                                        end
                                                    )
                                                )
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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

