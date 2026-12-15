// [Alien pure view (rust) | 60 fns, 0 structs | 46 effectful]
// effects: sys-exec=30, io=3
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Read all compiler module files in order, inserting newline separators and verifying each exists.
// !caps: (!fs-ro !try)
pub fn xac_read_modules_loop(dir: String, mods: XacStrlist, first: bool, acc_rev: XacStrlist) -> XacResult<Val> {
    if mods.is_none() {
        cons(true, reverse(acc_rev))
    } else {
        let mfile = head(mods);
        let mpath = xac_path_join(dir, mfile);
        if (!al_truthy(&(xac_regular_file_p(mpath)))) {
            cons(None, concat("missing compiler module: ", mpath))
        } else {
            let txt = read_file(mpath);
            let acc1 = (if al_truthy(&(first)) { acc_rev } else { cons("\n", acc_rev) });
            let acc2 = cons(txt, acc1);
            let rem = tail(mods);
            if rem.is_none() {
                let n = txt.len();
                let acc3 = (if ((n > 0) && (al_at(txt, -1) == 10)) { acc2 } else { cons("\n", acc2) });
                cons(true, reverse(acc3))
            } else {
                xac_read_modules_loop(dir, rem, None, acc2)
            }
        }
    }
}

/// Concatenate modular compiler sources and atomically publish xa_compiler_all.aln via temp-file rename.
// !caps: (!io !fs !exec !try)
pub fn xac_do_assemble(dir: String, opts: XacOpts, emit_ok: bool, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "assemble", e, 1, t0)),
        (parts(xac_read_modules_loop(dir, xac_compiler_modules(), true, None)))(),
        {
            let prog = bytes_concat(parts);
            let out_path = xac_path_join(dir, "xa_compiler_all.aln");
            let script = concat("set -eu; PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "t=$(mktemp -- \"$1/.xa_compiler_all.XXXXXXXX\"); ", "trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; chmod -- 644 \"$t\"; ", "mv_t \"$t\" \"$2\"");
            let run = sys_exec(vec!["/bin/sh", "-c", script, "_", dir, out_path], prog);
            if (!(head(run) == 0)) {
                xac_err_opts(opts, "assemble", "failed to publish assembled compiler source", 1, t0)
            } else {
                if al_truthy(&(emit_ok)) {
                    let t1 = sys_time_ns();
                    let ms = xac_format_ms((t1 - t0));
                    if al_truthy(&(opts.get("json"))) {
                        print(
                            bytes_concat(
                                vec![
                                    "{\"ok\":true,\"stage\":\"assemble\",\"out\":",
                                    xac_json_str(out_path),
                                    ",\"bytes\":",
                                    prog.len().to_string(),
                                    ",\"ms\":",
                                    ms,
                                    "}"
                                ]
                            )
                        );
                    } else {
                        print(concat("Assembled ", xac_compiler_modules().len().to_string(), " modules -> ", out_path, " (", prog.len().to_string(), " B) in ", ms, " ms"));
                    }
                }
                0
            }
        }
    )
}

/// Resolve and ownership/mode-verify (0700, non-symlink) the background compile daemon directory.
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_daemon_dir(opts: XacOpts, create_p: bool) -> XacResult<String> {
    let d = opts.get("daemon-dir");
    let xdg = (if d.is_none() { xac_getenv("XDG_RUNTIME_DIR") } else { None });
    let xdg_ne = ((!xdg.is_none()) && (xdg.len() > 0));
    if ((!d.is_none()) && ((d.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(d))))) {
        cons(None, "invalid --daemon-dir path")
    } else if ((!d.is_none()) && (!xac_path_symlink_hit(d).is_none())) {
        cons(
            None,
            concat("Security error: refusing symlinked --daemon-dir path: ", xac_path_symlink_hit(d))
        )
    } else if (al_truthy(&(xdg_ne)) && al_truthy(&(xac_has_bad_path_ctrl_p(xdg)))) {
        cons(None, "invalid XDG_RUNTIME_DIR path")
    } else if (al_truthy(&(xdg_ne)) && (!xac_path_symlink_hit(xdg).is_none())) {
        cons(
            None,
            concat("Security error: refusing symlinked daemon runtime directory: ", xac_path_symlink_hit(xdg))
        )
    } else {
        let sh_pfx = concat(xac_sh_portable_fns(), "chk_pfx() { p=\"$1\"; ", "while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; ", "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; ", "cur=\"/\"; p=\"${p#/}\"; ", "while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; ", "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; ", "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; ", "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ", "while [ \"${#d}\" -gt 1 ]; do case \"$d\" in */) d=\"${d%/}\";; *) break;; esac; done; ", "chk_pfx \"$d\" || exit 1; ");
        let sh_def = "PATH=/usr/bin:/bin; d=\"${XDG_RUNTIME_DIR:-/tmp}/alien_daemon_$(id -u)\"";
        let sh_chk = if al_truthy(&(create_p)) {
            concat(sh_pfx, "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); ow=$(st '%u' -- \"$d\" 2>/dev/null) || exit 1; [ \"$ow\" = \"$me\" ] || exit 1; else (umask 077 && mkdir -p -- \"$d\") || exit 1; chk_pfx \"$d\" || exit 1; [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; fi; cm_d 0700 \"$d\" || exit 1; [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$(id -u):700\" ] || exit 1; printf %s \"$d\"")
        } else {
            concat(sh_pfx, "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$me:700\" ] || exit 1; fi; printf %s \"$d\"")
        };
        let ex = if d.is_none() {
            sys_exec(vec!["/bin/sh", "-c", concat(sh_def, "; ", sh_chk)], "")
        } else {
            sys_exec(
                vec![
                    "/bin/sh",
                    "-c",
                    concat("PATH=/usr/bin:/bin; d=\"$1\"; [ -n \"$d\" ] || exit 1; ", sh_chk),
                    "_",
                    d
                ],
                ""
            )
        };
        let rc = nth(0, ex);
        let out = nth(1, ex);
        if ((rc == 0) && (out.len() > 0)) {
            let cwd = (if al_truthy(&(xac_abs_path_p(out))) { None } else { xac_current_dir() });
            if (al_truthy(&(xac_abs_path_p(out))) || al_truthy(&(cwd))) {
                cons(true, xac_caller_path(cwd, out))
            } else {
                cons(None, "could not resolve daemon directory")
            }
        } else {
            cons(None, "untrusted or inaccessible daemon directory")
        }
    }
}

/// Classify the daemon AF_UNIX socket path as ok, missing, or untrusted based on owner and non-symlink checks.
// !caps: !exec
pub fn xac_check_daemon_sock(ddir: String, sock: String) -> String {
    let sh_cmd = concat("PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "if [ -e \"$2\" ] || [ -L \"$2\" ]; then [ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -S \"$2\" ] && [ ! -L \"$2\" ] || exit 2; me=$(id -u); owners=$(st '%u' -- \"$1\" \"$2\" 2>/dev/null) || exit 2; [ \"$owners\" = \"$me\n$me\" ] || exit 2; exit 0; fi; exit 1");
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", ddir, sock], "");
    let rc = nth(0, ex);
    if (rc == 0) {
        "ok"
    } else if (rc == 1) {
        "missing"
    } else {
        "untrusted"
    }
}

/// Resolve the client endpoint without a shell, keeping the managed start/stop path separate.
// local
// !caps: (!fs-ro !exec !try)
fn xac_daemon_client_dir(opts: XacOpts, uid: String) -> XacResult<String> {
    let explicit = opts.get("daemon-dir");
    let xdg = (if al_truthy(&(explicit)) { None } else { xac_getenv("XDG_RUNTIME_DIR") });
    let runtime = (if (al_truthy(&(xdg)) && (xdg.len() > 0)) { xdg } else { None });
    let raw = if al_truthy(&(explicit)) {
        explicit
    } else {
        xac_path_join((if al_truthy(&(runtime)) { runtime } else { "/tmp" }), concat("alien_daemon_", uid))
    };
    if (al_truthy(&(explicit)) &&
        ((explicit.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(explicit))))) {
        cons(None, "invalid --daemon-dir path")
    } else if (al_truthy(&(runtime)) && al_truthy(&(xac_has_bad_path_ctrl_p(runtime)))) {
        cons(None, "invalid XDG_RUNTIME_DIR path")
    } else {
        let xdg_link = (if al_truthy(&(runtime)) { xac_path_symlink_hit(runtime) } else { None });
        let link = (if al_truthy(&(xdg_link)) { None } else { xac_path_symlink_hit(raw) });
        let cwd = (if al_truthy(&(xac_abs_path_p(raw))) { None } else { xac_current_dir() });
        if al_truthy(&(xdg_link)) {
            cons(None, concat("Security error: refusing symlinked daemon runtime directory: ", xdg_link))
        } else if al_truthy(&(link)) {
            cons(
                None,
                if al_truthy(&(explicit)) {
                    concat("Security error: refusing symlinked --daemon-dir path: ", link)
                } else {
                    "untrusted or inaccessible daemon directory"
                }
            )
        } else if (al_truthy(&(cwd)) || al_truthy(&(xac_abs_path_p(raw)))) {
            cons(true, xac_caller_path(cwd, xac_strip_trailing_slashes(raw)))
        } else {
            cons(None, "could not resolve daemon directory")
        }
    }
}

/// Fetch ownership, socket mode and the compiler identity in one no-follow stat batch.
/// sys-lstat lacks uid/dev/ino; canonicalize only the compiler, never the endpoint entries.
// local
// !caps: (!fs-ro !exec !try)
fn xac_daemon_client_endpoint(opts: XacOpts, compiler: Val) -> XacResult<Val> {
    let uid = al_or(
        xac_proc_euid(),
        || {
            let r = sys_exec(vec!["/usr/bin/id", "-u"], "");
            if (head(r) == 0) {
                xac_trim(head(tail(r)))
            } else {
                None
            }
        }
    );
    let comp = (if al_truthy(&(compiler)) { xac_realpath(compiler) } else { None });
    if (uid.is_none() || (al_truthy(&(compiler)) && comp.is_none())) {
        cons(None, "could not determine daemon client identity")
    } else {
        xac_let_ok(
            (dir(xac_daemon_client_dir(opts, uid)))(),
            {
                let sock = xac_path_join(dir, "alien.sock");
                let paths = (if al_truthy(&(comp)) { vec![dir, sock, comp] } else { vec![dir, sock] });
                let res = sys_exec(append(vec!["/usr/bin/stat", "-c", "%u:%f:%d:%i:%s:%Y", "--"], paths), "");
                let out = head(tail(res));
                let nl1 = bytes_find_byte(out, 0, 10);
                let nl2 = (if (nl1 < 0) { -1 } else { bytes_find_byte(out, al_wrap((nl1 + 1)), 10) });
                if ((nl1 < 0) || (!(al_truthy(&(string_eq_at(out, 0, concat(uid, ":41c0:"))))))) {
                    cons(
                        None,
                        if xac_try_lstat(dir).is_none() {
                            "daemon not running"
                        } else {
                            "untrusted or inaccessible daemon directory"
                        }
                    )
                } else if ((nl2 < 0) || (!(al_truthy(&(string_eq_at(out, al_wrap((nl1 + 1)), concat(uid, ":c180:"))))))) {
                    cons(
                        None,
                        if xac_try_lstat(sock).is_none() {
                            "daemon not running"
                        } else {
                            "untrusted daemon socket ownership or symlink"
                        }
                    )
                } else if (!(head(res) == 0)) {
                    cons(None, "could not fingerprint compiler")
                } else if comp.is_none() {
                    cons(true, cons(sock, None))
                } else {
                    let owner_end = bytes_find_byte(out, al_wrap((nl2 + 1)), 58);
                    let mode_end = (if (owner_end < 0) { -1 } else { bytes_find_byte(out, al_wrap((owner_end + 1)), 58) });
                    let end = al_wrap((out.len() - 1));
                    if ((owner_end >= 0) &&
                        (mode_end >= 0) &&
                        (al_wrap((mode_end + 1)) < end) &&
                        (al_at(out, end) == 10)) {
                        cons(
                            true,
                            cons(
                                sock,
                                (&out[al_wrap((mode_end + 1))..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                            )
                        )
                    } else {
                        cons(None, "could not fingerprint compiler")
                    }
                }
            }
        )
    }
}

/// Read a numeric daemon PID only from a regular, non-symlink, user-owned pidfile.
// !caps: !exec
pub fn xac_read_trusted_pid(pidfile: String) -> String {
    let sh_cmd = concat("PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "[ -f \"$1\" ] && [ ! -L \"$1\" ] && [ \"$(st '%u' \"$1\" 2>/dev/null)\" = \"$(id -u)\" ] && cat \"$1\"");
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", pidfile], "");
    let rc = nth(0, ex);
    let raw = xac_trim(nth(1, ex));
    let pv = xac_parse_uint(raw);
    if ((rc == 0) && (!pv.is_none())) {
        raw
    } else {
        "0"
    }
}

/// Invoke the native compiler's one-shot --compile-daemon mode with optional --daemon-input batch stdin.
// !caps: (!io !fs !exec !try)
pub fn xac_do_daemon(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "compile-daemon", e, 1, t0)),
        (compiler(xac_resolve_compiler(opts, self_dir)))(),
        {
            let din_path = opts.get("daemon-input");
            if ((!din_path.is_none()) && (!al_truthy(&(xac_regular_file_p(din_path))))) {
                xac_err_opts(opts, "compile-daemon", concat("daemon input file not found: ", din_path), 1, t0)
            } else {
                xac_let_ok_with(
                    e(xac_err_opts(opts, "compile-daemon", e, 1, t0)),
                    (in_str((if din_path.is_none() { cons(true, "") } else { xac_try_read_file(din_path) })))(),
                    {
                        let r0 = vec!["--compile-daemon", compiler];
                        let r1 = xac_push_opt_flag(r0, "--gc-stats", opts.get("gc-stats"));
                        let gcsz_s = opts.get("gc-size");
                        let r2 = if al_truthy(&(xac_pos_uint_str(gcsz_s))) {
                            xac_push_opt_kv(r1, "--gc-size", gcsz_s)
                        } else {
                            r1
                        };
                        let r3 = xac_push_opt_flag(r2, "--no-typecheck", opts.get("no-typecheck"));
                        let r4 = xac_push_opt_flag(r3, "--strict-types", opts.get("strict-types"));
                        let cmd = reverse(r4);
                        let ex = sys_exec(cmd, in_str);
                        let rc = nth(0, ex);
                        let out = nth(1, ex);
                        let err = nth(2, ex);
                        let nrc = xac_norm_rc(rc);
                        if al_truthy(&(opts.get("json"))) {
                            if (rc == 0) {
                                print(
                                    bytes_concat(
                                        vec![
                                            "{\"ok\":true,\"stage\":\"compile-daemon\",\"stdout\":",
                                            xac_json_str(out),
                                            ",\"stderr\":",
                                            xac_json_str(err),
                                            ",\"rc\":0,\"ms\":",
                                            xac_format_ms((sys_time_ns() - t0)),
                                            "}"
                                        ]
                                    )
                                );
                                0
                            } else {
                                xac_emit_json_err("compile-daemon", xac_pick_err_msg(out, err, "compile-daemon failed"), nrc, t0)
                            }
                        } else {
                            xac_forward_io(out, err);
                            if (din_path.is_none() && (rc == 0) && (out.len() == 0)) {
                                xac_write_stderr("Note: --compile-daemon invoked with empty stdin; pass --daemon-input <file> for batch requests.\n");
                            }
                            nrc
                        }
                    }
                )
            }
        }
    )
}

/// Read the private pipe in chunks, avoiding one syscall per byte of RPC frame.
// local
// !caps: (!io !fs-ro !try)
fn xac_ux_rpc_read_request(pipe_p: bool) -> Val {
    if al_truthy(&(pipe_p)) {
        let r = xa_try(
            (|| {
                read_file("/proc/self/fd/0")
            })
        );
        if al_eq(al_at(r, 0), sym("ok")) {
            let frame = al_at(r, 1);
            let n = frame.len();
            if ((n > 0) && (n <= 65536) && (bytes_find_byte(frame, 0, 10) == al_wrap((n - 1)))) {
                frame
            } else {
                None
            }
        } else {
            None
        }
    } else {
        let ln = read_line();
        if stringp(ln) {
            concat(ln, "\n")
        } else {
            None
        }
    }
}

/// The watchdog covers connect, send and receive together. A full accept queue
/// can block unix-connect even before the bounded read and write operations.
// !caps: (!io !fs-ro !net !try)
pub fn xac_ux_rpc_worker(sock: String, wait_ms: i64, pipe_p: bool) -> i64 {
    let frame = xac_ux_rpc_read_request(pipe_p);
    let fd = (if al_truthy(&(frame)) { unix_connect(sock) } else { None });
    if fd.is_none() {
        2
    } else {
        let sent = unix_write_bounded(fd, frame, wait_ms);
        let reply = (if al_truthy(&(sent)) { unix_read_line_bounded(fd, 262144, wait_ms) } else { None });
        unix_close(fd);
        if reply.is_none() {
            3
        } else {
            print(reply);
            0
        }
    }
}

/// Keep the watchdog and the running executable, resolving its procfs path without a shell when possible.
// !caps: (!fs-ro !exec)
pub fn xac_ux_rpc(sock: String, req_str: String, deadline: String, wait_ms: String) -> XacResult<String> {
    if (al_truthy(&(xac_has_bad_ctrl_p(req_str))) ||
        al_truthy(&(xac_str_contains_p(req_str, "\n"))) ||
        al_truthy(&(xac_str_contains_p(req_str, "\r")))) {
        cons(None, "unsafe control character in daemon request")
    } else if (req_str.len() > 65535) {
        cons(None, "daemon request too large")
    } else {
        let self_ = sys_readlink("/proc/self");
        let ex = sys_exec(
            if (al_truthy(&(self_)) && al_truthy(&(xac_pos_uint_str(self_)))) {
                vec![
                    "/usr/bin/timeout",
                    "--kill-after=0.1s",
                    deadline,
                    concat("/proc/", self_, "/exe"),
                    "--internal-daemon-rpc",
                    sock,
                    wait_ms,
                    "pipe"
                ]
            } else {
                vec![
                    "/bin/sh",
                    "-c",
                    "exec /usr/bin/timeout --kill-after=0.1s \"$1\" \"/proc/$PPID/exe\" --internal-daemon-rpc \"$2\" \"$3\"",
                    "_",
                    deadline,
                    sock,
                    wait_ms
                ]
            },
            concat(req_str, "\n")
        );
        let rc = head(ex);
        if (rc == 0) {
            let out = head(tail(ex));
            cons(
                true,
                (&out[0..al_wrap((out.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            )
        } else if (rc == 2) {
            cons(None, "daemon not running")
        } else if ((rc == 124) || (rc == 137)) {
            cons(None, "daemon RPC deadline exceeded")
        } else {
            cons(None, "daemon closed connection or timed out")
        }
    }
}

/// Send a short-timeout (0.5s) daemon control RPC such as (ping), (identity), or (quit).
// !caps: (!fs-ro !exec)
pub fn xac_ux_rpc_control(sock: String, req: String) -> XacResult<String> {
    xac_ux_rpc(sock, req, "0.5s", "500")
}

/// Fingerprint a compiler binary via stat device/inode/size/mtime to detect stale daemons.
// !caps: !exec
pub fn xac_compiler_fingerprint(compiler: String) -> Val {
    let ex = sys_exec(vec!["/usr/bin/stat", "-Lc", "%d:%i:%s:%Y", "--", compiler], "");
    let fingerprint = xac_trim(head(tail(ex)));
    if ((head(ex) == 0) && (fingerprint.len() > 0)) {
        fingerprint
    } else {
        None
    }
}

/// Compare an identity RPC reply with the selected compiler fingerprint.
pub fn xac_daemon_identity_matches_p(reply: XacResult<String>, fingerprint: String) -> bool {
    (if al_truthy(&(head(reply))) { (tail(reply) == concat("PONG ", fingerprint)) } else { None })
}

/// Confirm the selected compiler fingerprint before sending a build request.
// !caps: (!fs-ro !exec)
pub fn xac_daemon_matches_p(sock: String, fingerprint: String) -> bool {
    xac_daemon_identity_matches_p(xac_ux_rpc_control(sock, "(identity)"), fingerprint)
}

/// Poll briefly until a newly spawned compile daemon binds, listens, and reports the expected compiler identity.
// !caps: (!fs-ro !exec)
pub fn xac_wait_daemon_loop(ddir: String, sock: String, fingerprint: String, tries: i64) -> bool {
    let st = xac_check_daemon_sock(ddir, sock);
    if (st == "ok") {
        al_or(
            xac_daemon_matches_p(sock, fingerprint),
            || {
                sys_exec(vec!["/bin/sleep", "0.02"], "");
                xac_daemon_matches_p(sock, fingerprint)
            }
        )
    } else if ((st == "untrusted") || (tries <= 0)) {
        None
    } else {
        sys_exec(vec!["/bin/sleep", "0.02"], "");
        xac_wait_daemon_loop(ddir, sock, fingerprint, al_wrap((tries - 1)))
    }
}

/// Print the --daemon-start success summary in either JSON or human-readable format.
// !caps: !io
pub fn xac_emit_daemon_start_ok(opts: XacOpts, pid_val: String, sock: String, ddir: String, t0: i64) -> i64 {
    let ms = xac_format_ms((sys_time_ns() - t0));
    if al_truthy(&(opts.get("json"))) {
        print(
            bytes_concat(
                vec![
                    "{\"ok\":true,\"stage\":\"daemon-start\",\"pid\":",
                    pid_val,
                    ",\"sock\":",
                    xac_json_str(sock),
                    ",\"dir\":",
                    xac_json_str(ddir),
                    ",\"ms\":",
                    ms,
                    "}"
                ]
            )
        );
    } else {
        print(concat("Daemon started (pid=", pid_val, ", sock=", sock, ", dir=", ddir, ") in ", ms, " ms"));
    }
    0
}

/// Acquire an atomic mkdir lock directory for daemon start/stop, reaping locks stale for >= 10 seconds.
// !caps: !exec
pub fn xac_acquire_start_lock(lockdir: String, tries: i64) -> bool {
    let ex = sys_exec(vec!["/bin/mkdir", lockdir], "");
    let rc = nth(0, ex);
    if (rc == 0) {
        true
    } else if (tries <= 0) {
        let sh_stale = concat("PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "if [ -d \"$1\" ] && [ ! -L \"$1\" ]; then mt=$(st '%Y' \"$1\" 2>/dev/null || echo 0); now=$(date +%s 2>/dev/null || echo 0); if [ \"$((now - mt))\" -ge 10 ]; then rmdir \"$1\" 2>/dev/null || true; fi; fi; mkdir \"$1\" 2>/dev/null");
        let ex2 = sys_exec(vec!["/bin/sh", "-c", sh_stale, "_", lockdir], "");
        (nth(0, ex2) == 0)
    } else {
        let _ = sys_exec(vec!["/bin/sleep", "0.02"], "");
        xac_acquire_start_lock(lockdir, al_wrap((tries - 1)))
    }
}

/// Release the daemon start/stop mkdir lock directory.
// !caps: !exec
pub fn xac_release_start_lock(lockdir: String) -> Val {
    let _ = sys_exec(vec!["/bin/rmdir", lockdir], "");
    None
}

/// Compiler entry `--daemon-start` launches: the warm AIR x86-64 compile daemon.
pub fn xac_daemon_entry() -> String {
    "xa-unix-daemon-serve-air"
}

/// Start the compile daemon (`xac-daemon-entry`) detached in the background, record its PID, and await identity readiness.
// !caps: (!fs !exec)
pub fn xac_launch_daemon(ddir: String, sock: String, pidfile: String, compiler: String, fingerprint: String) -> XacResult<Val> {
    let sh_cmd = "\"$1\" --call \"$4\" --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; /bin/rm -f -- \"$3\" && printf '%s\\n' \"$pid\" > \"$3\"";
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", compiler, sock, pidfile, xac_daemon_entry()], "");
    if (!(head(ex) == 0)) {
        cons(None, xac_pick_err_msg(head(tail(ex)), nth(2, ex), "failed to launch compile daemon"))
    } else if al_truthy(&(xac_wait_daemon_loop(ddir, sock, fingerprint, 40))) {
        cons(true, None)
    } else {
        cons(None, "compile daemon failed to report its compiler identity")
    }
}

/// The start lock serializes CLI writers. Recheck the socket inode before unlinking it.
// !caps: !exec
pub fn xac_daemon_socket_id(sock: String) -> Val {
    let r = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            concat("PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "st '%d:%i:%u:%f' -- \"$1\""),
            "_",
            sock
        ],
        ""
    );
    if (head(r) == 0) {
        head(tail(r))
    } else {
        None
    }
}

/// A failed unix-connect conflates several errors. Also require the trusted inode to have no
/// bound socket in the kernel table (including a daemon that has bound but not called listen).
// !caps: !exec
pub fn xac_reap_stale_daemon_sock(sock: String, socket_id: String) -> bool {
    let cmd = concat("set -eu; PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "[ -S \"$1\" ] && [ ! -L \"$1\" ] && [ -w \"$1\" ] || exit 1; ", "[ \"$(st '%u' -- \"$1\")\" = \"$(id -u)\" ] || exit 1; ", "paths=$(awk 'NR>1 && index($0,\"alien.sock\") && NF>=8 {for(i=0;i<7;i++) sub(/^[^[:space:]]+[[:space:]]+/,\"\"); print}' /proc/net/unix) || exit 1; ", "while IFS= read -r p; do case \"$p\" in ", "/*) if [ \"$p\" = \"$1\" ] || [ \"$p\" -ef \"$1\" ]; then exit 1; fi ;; ", "alien.sock|*/alien.sock) exit 1 ;; esac; done <<EOF\n$paths\nEOF\n", "[ \"$(st '%d:%i:%u:%f' -- \"$1\")\" = \"$2\" ] && [ ! -L \"$1\" ] && [ -S \"$1\" ] && rm -- \"$1\"");
    let ex = sys_exec(vec!["/bin/sh", "-c", cmd, "_", sock, xac_trim(socket_id)], "");
    (head(ex) == 0)
}

/// Under the start lock, reuse a matching daemon or replace only a confirmed stale socket.
// !caps: (!fs !exec)
pub fn xac_daemon_start_locked(ddir: String, sock: String, pidfile: String, compiler: String, fingerprint: String) -> XacResult<Val> {
    let sock_st = xac_check_daemon_sock(ddir, sock);
    if (sock_st == "untrusted") {
        cons(None, "untrusted daemon socket ownership or symlink")
    } else if (sock_st == "missing") {
        xac_launch_daemon(ddir, sock, pidfile, compiler, fingerprint)
    } else {
        let socket_id = xac_daemon_socket_id(sock);
        let reply = xac_ux_rpc_control(sock, "(identity)");
        if al_truthy(&(xac_daemon_identity_matches_p(reply, fingerprint))) {
            cons(true, None)
        } else if (head(reply).is_none() &&
            (tail(reply) == "daemon not running") &&
            al_truthy(&(socket_id)) &&
            al_truthy(&(xac_reap_stale_daemon_sock(sock, socket_id)))) {
            xac_launch_daemon(ddir, sock, pidfile, compiler, fingerprint)
        } else {
            cons(None, "daemon identity mismatch or daemon unresponsive (use --daemon-stop before retrying)")
        }
    }
}

/// Handle --daemon-start: validate AF_UNIX sun_path length, acquire start lock, launch daemon, and report status.
// !caps: (!io !fs !exec !try)
pub fn xac_do_daemon_start(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "daemon-start", e, 1, t0)),
        (compiler(xac_resolve_compiler(opts, self_dir)))(ddir(xac_resolve_daemon_dir(opts, true))),
        {
            let fingerprint = xac_compiler_fingerprint(compiler);
            let sock = xac_path_join(ddir, "alien.sock");
            let pidfile = xac_path_join(ddir, "daemon.pid");
            let lockdir = xac_path_join(ddir, "start.lock");
            if (sock.len() > 107) {
                xac_err_opts(
                    opts,
                    "daemon-start",
                    concat("daemon socket path is ", sock.len().to_string(), " bytes, over the 107-byte AF_UNIX sun_path limit: ", sock, " -- pass a shorter --daemon-dir or a shorter XDG_RUNTIME_DIR"),
                    1,
                    t0
                )
            } else if fingerprint.is_none() {
                xac_err_opts(opts, "daemon-start", "could not fingerprint compiler", 1, t0)
            } else if (!(al_truthy(&(xac_acquire_start_lock(lockdir, 100))))) {
                xac_err_opts(opts, "daemon-start", "timeout waiting for daemon start lock", 1, t0)
            } else {
                let res = xac_daemon_start_locked(ddir, sock, pidfile, compiler, fingerprint);
                xac_release_start_lock(lockdir);
                if al_truthy(&(head(res))) {
                    xac_emit_daemon_start_ok(opts, xac_read_trusted_pid(pidfile), sock, ddir, t0)
                } else {
                    xac_err_opts(opts, "daemon-start", tail(res), 1, t0)
                }
            }
        }
    )
}

/// Confirm /proc/<pid>/cmdline is the managed daemon on this socket before waiting for exit or sending SIGTERM.
// !caps: !exec
pub fn xac_stop_managed_daemon(pid_str: String, sock: String) -> bool {
    let pid = xac_parse_uint(pid_str);
    if al_truthy(&(pid)) {
        if (pid > 1) {
            {
                let sh_cmd = concat("PATH=/usr/bin:/bin; ", "is_daemon() { ALIEN_DAEMON_SOCKET=\"$2\" awk 'BEGIN {RS=\"\\0\"} ", "NR==2 {a=$0} NR==3 {b=$0} NR==4 {c=$0} NR==5 {d=$0} ", "END {exit !(NR==5 && a==\"--call\" && b==\"xa-unix-daemon-serve-air\" && c==\"--arg\" && d==ENVIRON[\"ALIEN_DAEMON_SOCKET\"])}' \"/proc/$1/cmdline\" 2>/dev/null; }; ", "wait_daemon() { i=0; while is_daemon \"$1\" \"$2\"; do ", "[ \"$i\" -lt 15 ] || return 1; sleep 0.02; i=$((i+1)); done; }; ", "is_daemon \"$1\" \"$2\" || exit 1; ", "wait_daemon \"$1\" \"$2\" || { is_daemon \"$1\" \"$2\" && kill \"$1\" 2>/dev/null; wait_daemon \"$1\" \"$2\"; }");
                let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", pid_str, sock], "");
                (head(ex) == 0)
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Under the start lock, send (quit), stop any managed daemon process, and unlink pidfile and socket.
// !caps: (!fs !exec)
pub fn xac_daemon_stop_locked(ddir: String, sock: String, pidfile: String) -> XacResult<Val> {
    let sock_st = xac_check_daemon_sock(ddir, sock);
    if (sock_st == "untrusted") {
        cons(None, "untrusted daemon socket ownership or symlink")
    } else {
        let pid = xac_read_trusted_pid(pidfile);
        let reply = (if (sock_st == "ok") { xac_ux_rpc_control(sock, "(quit)") } else { None });
        let managed_stopped = xac_stop_managed_daemon(pid, sock);
        if (al_truthy(&(managed_stopped)) ||
            (xac_check_daemon_sock(ddir, sock) == "missing") ||
            (al_truthy(&(reply)) && head(reply).is_none() && (tail(reply) == "daemon not running"))) {
            sys_unlink(pidfile);
            sys_unlink(sock);
            cons(true, None)
        } else {
            cons(None, "daemon did not stop before the RPC deadline")
        }
    }
}

/// Handle --daemon-stop: lock the daemon directory, shut down the managed daemon cleanly, and report result.
// !caps: (!io !fs !exec !try)
pub fn xac_do_daemon_stop(opts: XacOpts, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "daemon-stop", e, 1, t0)),
        (ddir(xac_resolve_daemon_dir(opts, None)))(),
        {
            let sock = xac_path_join(ddir, "alien.sock");
            let pidfile = xac_path_join(ddir, "daemon.pid");
            let lockdir = xac_path_join(ddir, "start.lock");
            let locked = (if al_truthy(&(xac_try_stat(ddir))) { xac_acquire_start_lock(lockdir, 100) } else { None });
            let res = (if al_truthy(&(locked)) { xac_daemon_stop_locked(ddir, sock, pidfile) } else { (if xac_try_stat(ddir).is_none() { cons(true, None) } else { cons(None, "timeout waiting for daemon start lock") }) });
            let ms = xac_format_ms((sys_time_ns() - t0));
            if al_truthy(&(locked)) {
                xac_release_start_lock(lockdir);
            }
            if head(res).is_none() {
                xac_err_opts(opts, "daemon-stop", tail(res), 1, t0)
            } else {
                if al_truthy(&(opts.get("json"))) {
                    print(bytes_concat(vec!["{\"ok\":true,\"stage\":\"daemon-stop\",\"dir\":", xac_json_str(ddir), ",\"ms\":", ms, "}"]));
                } else {
                    print(concat("Daemon stopped (dir=", ddir, ") in ", ms, " ms"));
                }
                0
            }
        }
    )
}

/// Handle --daemon-status: verify socket ownership, probe (ping), and report running/stopped status.
// !caps: (!io !fs !net !exec !try)
pub fn xac_do_daemon_status(opts: XacOpts, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "daemon-status", e, 1, t0)),
        (ddir(xac_resolve_daemon_dir(opts, None)))(),
        {
            let sock = xac_path_join(ddir, "alien.sock");
            let sock_st = xac_check_daemon_sock(ddir, sock);
            if (sock_st == "untrusted") {
                xac_err_opts(opts, "daemon-status", "untrusted daemon socket ownership or symlink", 1, t0)
            } else {
                let r = (if (sock_st == "ok") { xac_ux_rpc_control(sock, "(ping)") } else { cons(None, "missing") });
                let running = (if al_truthy(&(head(r))) { (tail(r) == "PONG") } else { None });
                if al_truthy(&(opts.get("json"))) {
                    print(
                        bytes_concat(
                            vec![
                                "{\"ok\":true,\"stage\":\"daemon-status\",\"running\":",
                                (if al_truthy(&(running)) { "true" } else { "false" }),
                                ",\"sock\":",
                                xac_json_str(sock),
                                ",\"dir\":",
                                xac_json_str(ddir),
                                "}"
                            ]
                        )
                    );
                } else if al_truthy(&(running)) {
                    print(concat("Daemon running (sock=", sock, ", dir=", ddir, ")"));
                } else {
                    print(concat("Daemon stopped (dir=", ddir, ")"));
                }
                0
            }
        }
    )
}

/// True when .gitattributes exists via lstat but is a symlink or not a regular file.
// !caps: (!fs-ro !try)
pub fn xac_gitattributes_unsafe_p() -> bool {
    let st = xac_try_lstat(".gitattributes");
    ((!st.is_none()) && (!((nth(2, st) & 61440) == 32768)))
}

/// The new content is built in a fresh O_EXCL temp file (mktemp) in the same directory and
/// rename(2)d over .gitattributes, so a symlink/hardlink swapped in at .gitattributes is
/// replaced, never written through.  Preserves the original mode; refuses a read-only file.
/// Returns the sys-exec result (rc out err); rc 0 = success.
// !caps: !exec
pub fn xac_ensure_gitattributes(attr_line: String) -> Vec<Val> {
    let ex = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            concat("PATH=/usr/bin:/bin; ", xac_sh_portable_fns(), "if [ -L .gitattributes ]; then exit 1; fi; if [ -e .gitattributes ] && grep -qxF -- \"$1\" .gitattributes 2>/dev/null; then exit 0; fi; if [ -e .gitattributes ] && [ ! -w .gitattributes ]; then echo \".gitattributes is not writable\" >&2; exit 1; fi; t=$(mktemp ./.gitattributes.XXXXXX) || exit 1; if [ -f .gitattributes ]; then cat .gitattributes > \"$t\" || { rm -f \"$t\"; exit 1; }; if [ -s \"$t\" ] && [ \"$(tail -c 1 \"$t\" | od -An -tx1 | tr -d ' ')\" != 0a ]; then printf '\\n' >> \"$t\"; fi; fi; printf '%s\\n' \"$1\" >> \"$t\" && { if [ -f .gitattributes ]; then cp_mode .gitattributes \"$t\"; else chmod -- 644 \"$t\"; fi; } && mv_t \"$t\" .gitattributes || { rm -f \"$t\"; exit 1; }"),
            "_",
            attr_line
        ],
        ""
    );
    ex
}

/// Check whether the current working directory is inside a Git work tree.
// !caps: !exec
pub fn xac_in_git_work_tree_p() -> bool {
    let ex = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; [ \"$(git rev-parse --is-inside-work-tree 2>/dev/null)\" = true ]"
        ],
        ""
    );
    (nth(0, ex) == 0)
}

/// Handle --setup-git-diff: configure diff.alien.textconv with a canonical render path and safely update .gitattributes.
// !caps: (!io !fs !exec !try)
pub fn xac_do_setup_git_diff(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "setup-git-diff", e, 1, t0)),
        (render_bin0(xac_resolve_render_bin(opts, self_dir)))(),
        {
            let render_bin = xac_realpath(render_bin0);
            let lang = opts.get("setup-git-diff");
            let textconv = concat(xac_sh_quote(render_bin), " --lang ", xac_sh_quote(lang), " --file");
            let attr_line = "*.aln diff=alien";
            let dry = (!opts.get("dry-run").is_none());
            if (render_bin.is_none() || (!al_truthy(&(xac_abs_path_p(render_bin))))) {
                xac_err_opts(
                    opts,
                    "setup-git-diff",
                    concat("refusing to store a non-absolute render path in git config: ", render_bin0),
                    1,
                    t0
                )
            } else if al_truthy(&(xac_gitattributes_unsafe_p())) {
                xac_err_opts(
                    opts,
                    "setup-git-diff",
                    ".gitattributes is a symlink or not a regular file; refusing to modify it",
                    1,
                    t0
                )
            } else if ((!al_truthy(&(dry))) && (!al_truthy(&(xac_in_git_work_tree_p())))) {
                xac_err_opts(
                    opts,
                    "setup-git-diff",
                    "not inside a git work tree (run --setup-git-diff from within a git repository); nothing was written",
                    1,
                    t0
                )
            } else if al_truthy(&(dry)) {
                let ms = xac_format_ms((sys_time_ns() - t0));
                if al_truthy(&(opts.get("json"))) {
                    print(
                        bytes_concat(
                            vec![
                                "{\"ok\":true,\"stage\":\"setup-git-diff\",\"dry_run\":true,\"lang\":",
                                xac_json_str(lang),
                                ",\"config_key\":\"diff.alien.textconv\"",
                                ",\"textconv\":",
                                xac_json_str(textconv),
                                ",\"attr\":",
                                xac_json_str(attr_line),
                                ",\"ms\":",
                                ms,
                                "}"
                            ]
                        )
                    );
                } else {
                    print(concat("Would run: git config diff.alien.textconv \"", textconv, "\""));
                    print(concat("Would ensure .gitattributes contains: ", attr_line));
                }
                0
            } else {
                let ga = xac_ensure_gitattributes(attr_line);
                if (!(nth(0, ga) == 0)) {
                    xac_err_opts(
                        opts,
                        "setup-git-diff",
                        xac_pick_err_msg(nth(1, ga), nth(2, ga), "failed to update .gitattributes"),
                        1,
                        t0
                    )
                } else {
                    let ex = sys_exec(vec!["git", "config", "diff.alien.textconv", textconv], "");
                    let rc = nth(0, ex);
                    let out = nth(1, ex);
                    let err = nth(2, ex);
                    if (!(rc == 0)) {
                        xac_err_opts(
                            opts,
                            "setup-git-diff",
                            xac_pick_err_msg(out, err, "git config diff.alien.textconv failed"),
                            xac_norm_rc(rc),
                            t0
                        )
                    } else {
                        let ms = xac_format_ms((sys_time_ns() - t0));
                        if al_truthy(&(opts.get("json"))) {
                            print(
                                bytes_concat(
                                    vec![
                                        "{\"ok\":true,\"stage\":\"setup-git-diff\",\"dry_run\":false,\"lang\":",
                                        xac_json_str(lang),
                                        ",\"config_key\":\"diff.alien.textconv\"",
                                        ",\"textconv\":",
                                        xac_json_str(textconv),
                                        ",\"attr\":",
                                        xac_json_str(attr_line),
                                        ",\"ms\":",
                                        ms,
                                        "}"
                                    ]
                                )
                            );
                        } else {
                            print(concat("Configured git diff.alien.textconv -> ", textconv));
                            print(concat("Ensured .gitattributes contains: ", attr_line));
                        }
                        0
                    }
                }
            }
        }
    )
}

/// Reject --caps and --check-contracts when invoked in a mode that does not enforce them.
pub fn xac_unsupported_sec_flags_err(opts: XacOpts, mode: String) -> Val {
    if (!opts.get("caps").is_none()) {
        concat(mode, " does not support --caps")
    } else if al_truthy(&(opts.get("check-contracts"))) {
        concat(mode, " does not support --check-contracts")
    } else {
        None
    }
}

/// Reject compiler flags (--caps, --check-contracts, --shake, --profile, --trace, --minos, --sdk-version, --lib-prefix,
/// or non-x86-64-linux --acr) unsupported by XAO linker mode.
pub fn xac_unsupported_xao_flags_err(opts: XacOpts, mode: String) -> Val {
    let sec_err = xac_unsupported_sec_flags_err(opts, mode);
    if (!sec_err.is_none()) {
        sec_err
    } else if (al_truthy(&(opts.get("acr"))) && (!(xac_xao_link_target(opts) == "x86_64-linux"))) {
        concat(mode, " does not support --acr for non-x86-64-linux targets")
    } else if (al_truthy(&(opts.get("acr"))) && al_truthy(&(opts.get("acr-rt-qos")))) {
        concat(mode, " does not support --acr-rt-qos")
    } else if al_truthy(&(opts.get("shake"))) {
        concat(mode, " does not support --shake")
    } else if al_truthy(&(opts.get("profile"))) {
        concat(mode, " does not support --profile / --profile-json")
    } else if (!opts.get("trace").is_none()) {
        concat(mode, " does not support --trace")
    } else if (!opts.get("minos").is_none()) {
        concat(mode, " does not support --minos")
    } else if (!opts.get("sdk-version").is_none()) {
        concat(mode, " does not support --sdk-version")
    } else if (!opts.get("lib-prefix").is_none()) {
        concat(mode, " does not support --lib-prefix")
    } else if (!opts.get("lib-tc").is_none()) {
        concat(mode, " does not support --lib-tc")
    } else if al_truthy(&(opts.get("win64-leaf-tier2"))) {
        concat(mode, " does not support --win64-leaf-tier2")
    } else if al_truthy(&(opts.get("freestanding"))) {
        concat(mode, " does not support --freestanding")
    } else {
        None
    }
}

/// Build the Alien expression that unpacks validated --args and appends optional --file-arg/--aln-file-arg values.
pub fn xac_sjit_args_expr(farg_snap: Val, has_lfarg: bool) -> String {
    let e0 = "(if (and (pairp raw-args) (null (cdr raw-args)) (let ((a0 (car raw-args))) (or (null a0) (and (pairp a0) (xac-proper-list-p a0))))) (car raw-args) (error \"invalid --args: expected single proper list\"))";
    let e1 = if farg_snap.is_none() {
        e0
    } else {
        concat("(append ", e0, " (list (read-file ", xac_lisp_str(farg_snap), ")))")
    };
    let e2 = (if has_lfarg.is_none() { e1 } else { concat("(append ", e1, " (list lfval))") });
    e2
}

/// Generate the temporary Alien driver module invoking xa-jit-sandbox or xa-jit-sandbox-isolated (Tier-2 seccomp).
pub fn xac_sjit_driver_src(farg_snap: Val, has_lfarg: bool, fn_name: String, caps_str: String, max_bytes: String, max_steps: String, timeout_ms: String, safe_jit: bool) -> String {
    let args_expr = xac_sjit_args_expr(farg_snap, has_lfarg);
    let hdr = (if (al_truthy(&(safe_jit)) && al_truthy(&(has_lfarg))) { "(xac-safe-jit-run b c r)" } else { (if al_truthy(&(safe_jit)) { "(xac-safe-jit-run b r)" } else { (if al_truthy(&(has_lfarg)) { "(xac-safe-jit-run a b c r)" } else { "(xac-safe-jit-run a b r)" }) }) });
    let prog_param = (if al_truthy(&(safe_jit)) { "(src-str str)" } else { "(forms (list a))" });
    let params = if al_truthy(&(has_lfarg)) {
        concat("(", prog_param, " (raw-args (list (list b))) (lfval (list c)))")
    } else {
        concat("(", prog_param, " (raw-args (list (list b))))")
    };
    let caps_ann = (if farg_snap.is_none() { "!jit" } else { "(!jit !fs-ro)" });
    let sb_call = if al_truthy(&(safe_jit)) {
        concat("(xa-jit-sandbox-isolated src-str ", xac_lisp_str(fn_name), " args \"none\" ", max_bytes, " ", max_steps, " ", timeout_ms, ")")
    } else {
        concat("(xa-jit-sandbox forms ", xac_lisp_str(fn_name), " args ", xac_lisp_str(caps_str), " ", max_bytes, " ", max_steps, ")")
    };
    bytes_concat(
        vec![
            "(def (xac-proper-list-p a) ((xs (list a))) -> bool\n",
            "  (if (null xs) t (let ((tl (cdr xs))) (if (null tl) t (if (pairp tl) (xac-proper-list-p tl) nil)))))\n",
            "(def ",
            hdr,
            " ",
            params,
            " -> r ",
            caps_ann,
            "\n",
            "  (let* ((args ",
            args_expr,
            ")\n",
            "         (res ",
            sb_call,
            "))\n",
            "    (if (and (vecp res) (fx>= (len res) 2) (eq (at res 0) 'ok))\n",
            "      (at res 1)\n",
            "      (let ((emsg (if (and (vecp res) (fx>= (len res) 2)) (at res 1) \"sandbox execution failed\")))\n",
            "        (error (if (stringp emsg) emsg (format-sexp emsg)))))))\n"
        ]
    )
}

/// Report whether the host kernel runs natively on AArch64 (`uname -m` is aarch64 or arm64).
// !caps: !exec
pub fn xac_jit_host_a64_p() -> bool {
    let ex = sys_exec(vec!["uname", "-m"], "");
    let m = (if (nth(0, ex) == 0) { xac_trim(nth(1, ex)) } else { "" });
    ((m == "aarch64") || (m == "arm64"))
}

/// Report whether the host OS kernel is Darwin (`uname -s` is Darwin).
// !caps: !exec
pub fn xac_host_darwin_p() -> bool {
    let ex = sys_exec(vec!["uname", "-s"], "");
    let s = (if (nth(0, ex) == 0) { xac_trim(nth(1, ex)) } else { "" });
    (s == "Darwin")
}

/// Report whether this CLI runs on a macOS Apple Silicon host: a zero-fork stat of the macOS SystemVersion.plist
/// gates the `uname -sm` check, so a Linux host only pays one failed stat and never forks.
// !caps: (!fs-ro !exec !try)
pub fn xac_host_macos_arm64_p() -> bool {
    if al_truthy(&(xac_regular_file_p("/System/Library/CoreServices/SystemVersion.plist"))) {
        {
            let ex = sys_exec(vec!["uname", "-sm"], "");
            ((nth(0, ex) == 0) && (xac_trim(nth(1, ex)) == "Darwin arm64"))
        }
    } else {
        None
    }
}

/// True when opts describe a source build (a --file/--aln-manifest input with no non-compile mode such as --fmt,
/// --lean, --verify, --emit-air or --jit-aln), the only invocations whose default target follows the host.
// local
fn xac_source_build_p(opts: XacOpts) -> bool {
    (
        ((!opts.get("file").is_none()) || (!opts.get("manifest").is_none())) &&
        (opts.get("help").is_none() && xac_active_non_compile_flag(opts).is_none())
    )
}

/// Native macOS Apple Silicon host defaults: a source build without --target targets aarch64-apple-darwin, and an
/// aarch64-apple-darwin build links through host clang: --bin/--out-elf <path> becomes --link-exe <path>, and a build
/// without any output flag links a private temporary executable (`darwin-tmp-link`; run under --run or --acr, then
/// removed). Linux hosts and explicit non-Darwin targets keep their options unchanged.
// !caps: (!fs-ro !exec !try)
pub fn xac_host_darwin_opts(opts: XacOpts) -> XacOpts {
    let tgt = opts.get("target");
    if ((!al_truthy(&(xac_source_build_p(opts)))) ||
        (!(tgt.is_none() || (tgt == "aarch64-apple-darwin"))) ||
        (!al_truthy(&(xac_host_macos_arm64_p())))) {
        opts
    } else {
        let o1 = (if tgt.is_none() { map_put(opts, "target", "aarch64-apple-darwin") } else { opts });
        if al_truthy(&(o1.get("lib"))) {
            o1
        } else if ((!o1.get("bin").is_none()) && (xac_output_mode_count(o1) == 1)) {
            map_put(map_del(o1, "bin"), "link-exe", o1.get("bin"))
        } else if (xac_output_mode_count(o1) == 0) {
            map_put(o1, "darwin-tmp-link", true)
        } else {
            o1
        }
    }
}

/// Apply `xac-host-darwin-opts` to a successful option parse, passing parse errors through unchanged.
// !caps: (!fs-ro !exec !try)
pub fn xac_host_darwin_result(r: XacResult<Val>) -> XacResult<Val> {
    if al_truthy(&(head(r))) {
        cons(true, xac_host_darwin_opts(tail(r)))
    } else {
        r
    }
}

/// Validate a PATH-discovered helper before exec: absolute, regular, executable and free of control characters, then
/// `chk_hit`: neither it nor its directory is world-writable, every ancestor of the path and of its readlink -f target
/// passes `anc_ok`, and entries under $HOME are owned by the current user.
// !caps: (!fs-ro !exec !try)
pub fn xac_jit_safe_exec_p(path: Val) -> bool {
    if ((!stringp(path)) ||
        (!al_truthy(&(xac_abs_path_p(path)))) ||
        (!al_truthy(&(xac_regular_file_p(path)))) ||
        (!al_truthy(&(xac_executable_p(path)))) ||
        al_truthy(&(xac_has_bad_path_ctrl_p(path)))) {
        None
    } else {
        (nth(
            0,
            sys_exec(vec!["/bin/sh", "-c", concat(xac_sh_trust_fns(), "; chk_hit \"$1\""), "_", path], "")
        ) == 0)
    }
}

/// Locate one qemu binary: a system bin dir or verified ~/.local/bin first, else the first vetted absolute-$PATH hit
/// (`path_hit`) that also passes `xac-jit-safe-exec-p`; nil when absent or unsafe.
// !caps: (!fs-ro !exec !try)
pub fn xac_jit_find_qemu_one(name: String) -> Val {
    let q1 = xac_resolve_ext_bin(name);
    if (al_truthy(&(xac_abs_path_p(q1))) &&
        al_truthy(&(xac_regular_file_p(q1))) &&
        al_truthy(&(xac_executable_p(q1)))) {
        q1
    } else {
        let ex = sys_exec(vec!["/bin/sh", "-c", concat(xac_sh_trust_fns(), "; path_hit \"$1\""), "_", name], "");
        let q2 = (if (nth(0, ex) == 0) { nth(1, ex) } else { None });
        if al_truthy(&(xac_jit_safe_exec_p(q2))) {
            q2
        } else {
            None
        }
    }
}

/// Locate qemu-aarch64 (or qemu-aarch64-static) used to run AArch64 compiler binaries on non-AArch64 hosts.
// !caps: (!fs-ro !exec !try)
pub fn xac_jit_find_qemu() -> Val {
    let q1 = xac_jit_find_qemu_one("qemu-aarch64");
    if (!q1.is_none()) {
        q1
    } else {
        xac_jit_find_qemu_one("qemu-aarch64-static")
    }
}

/// Read a little-endian u16 at `off` of a raw byte string.
pub fn xac_jit_u16_at(raw: Val, off: i64) -> i64 {
    (al_at(raw, off) | al_wrap((al_at(raw, al_wrap((off + 1))) << 8)))
}

/// Read a little-endian u64 at `off`, returning -1 for values >= 2^60 (never valid ELF offsets or sizes here).
pub fn xac_jit_u64_at(raw: Val, off: i64) -> i64 {
    let lo = bytes_u32_at(raw, off);
    let hi = bytes_u32_at(raw, al_wrap((off + 4)));
    if (hi < 268435456) {
        al_wrap((lo + al_wrap((hi << 32))))
    } else {
        -1
    }
}

/// Round a note field size up to the ELF 4-byte note alignment.
pub fn xac_jit_align4(n: i64) -> i64 {
    let r = (n & 3);
    if (r == 0) {
        n
    } else {
        al_wrap((n + al_wrap((4 - r))))
    }
}

/// Collect `(file-start . file-end)` ranges of non-empty PT_LOAD segments, or 'invalid when any PT_LOAD lies
/// outside the file or has memsz < filesz.
pub fn xac_jit_collect_loads(raw: Val, flen: i64, phoff: i64, i: i64, phnum: i64, acc: Val) -> Val {
    if (i >= phnum) {
        acc
    } else {
        let ph = al_wrap((phoff + al_wrap((i * 56))));
        let pty = bytes_u32_at(raw, ph);
        if (pty == 1) {
            let poff = xac_jit_u64_at(raw, al_wrap((ph + 8)));
            let pfsz = xac_jit_u64_at(raw, al_wrap((ph + 32)));
            let pmsz = xac_jit_u64_at(raw, al_wrap((ph + 40)));
            if ((poff < 0) || (pfsz < 0) || (pmsz < pfsz) || (poff > flen) || (pfsz > al_wrap((flen - poff)))) {
                sym("invalid")
            } else {
                xac_jit_collect_loads(raw, flen, phoff, al_wrap((i + 1)), phnum, (if (pfsz > 0) { cons(cons(poff, al_wrap((poff + pfsz))), acc) } else { acc }))
            }
        } else {
            xac_jit_collect_loads(raw, flen, phoff, al_wrap((i + 1)), phnum, acc)
        }
    }
}

/// True iff the file range [lo, hi) lies entirely inside one collected PT_LOAD range.
pub fn xac_jit_in_loads_p(lo: i64, hi: i64, loads: Val) -> bool {
    if loads.is_none() {
        None
    } else if ((lo >= head(head(loads))) && (hi <= tail(head(loads)))) {
        true
    } else {
        xac_jit_in_loads_p(lo, hi, tail(loads))
    }
}

/// Walk the ELF notes in [pos, end) for the `ALIEN_AIR_1` JIT capability note (type 0x41495201) whose descriptor
/// matches the ELF machine: 'm4b-x64-jit (EM_X86_64) or 'a64-air-jit (EM_AARCH64); nil if none is present.
pub fn xac_jit_scan_note_entries(raw: Val, pos: i64, end: i64, emach: i64) -> Val {
    if (al_wrap((pos + 12)) > end) {
        None
    } else {
        let nsz = bytes_u32_at(raw, pos);
        let dsz = bytes_u32_at(raw, al_wrap((pos + 4)));
        let nty = bytes_u32_at(raw, al_wrap((pos + 8)));
        if ((nsz > 1024) || (dsz > 4096)) {
            None
        } else {
            let npad = xac_jit_align4(nsz);
            let dpad = xac_jit_align4(dsz);
            let nxt = al_wrap((al_wrap((pos + 12)) + al_wrap((npad + dpad))));
            if ((nxt <= pos) || (nxt > end)) {
                None
            } else if ((nty == 1095324161) &&
                (nsz == 12) &&
                (dsz == 16) &&
                ((&raw[al_wrap((pos + 12))..al_wrap((pos + 24))] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == concat("ALIEN_", "AIR_1", bytes_byte(0)))) {
                let desc = (&raw[al_wrap((pos + 24))..al_wrap((pos + 40))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if ((emach == 62) && (desc == concat("M4B_X64_", "JIT_V01", bytes_byte(0)))) {
                    sym("m4b-x64-jit")
                } else if ((emach == 183) && (desc == concat("A64_AIR_", "JIT_V01", bytes_byte(0)))) {
                    sym("a64-air-jit")
                } else {
                    xac_jit_scan_note_entries(raw, nxt, end, emach)
                }
            } else {
                xac_jit_scan_note_entries(raw, nxt, end, emach)
            }
        }
    }
}

/// Scan every PT_NOTE program header lying inside a PT_LOAD segment for the AIR JIT capability note.
pub fn xac_jit_scan_note_phdrs(raw: Val, flen: i64, phoff: i64, i: i64, phnum: i64, loads: Val, emach: i64) -> Val {
    if (i >= phnum) {
        None
    } else {
        let ph = al_wrap((phoff + al_wrap((i * 56))));
        let pty = bytes_u32_at(raw, ph);
        if (pty == 4) {
            let poff = xac_jit_u64_at(raw, al_wrap((ph + 8)));
            let pfsz = xac_jit_u64_at(raw, al_wrap((ph + 32)));
            let pmsz = xac_jit_u64_at(raw, al_wrap((ph + 40)));
            let hit = if ((poff >= 64) &&
                    (pfsz >= 12) &&
                    (pfsz <= 65536) &&
                    (pmsz >= pfsz) &&
                    (poff <= flen) &&
                    (pfsz <= al_wrap((flen - poff))) &&
                    al_truthy(&(xac_jit_in_loads_p(poff, al_wrap((poff + pfsz)), loads)))) {
                xac_jit_scan_note_entries(raw, poff, al_wrap((poff + pfsz)), emach)
            } else {
                None
            };
            if (!hit.is_none()) {
                hit
            } else {
                xac_jit_scan_note_phdrs(raw, flen, phoff, al_wrap((i + 1)), phnum, loads, emach)
            }
        } else {
            xac_jit_scan_note_phdrs(raw, flen, phoff, al_wrap((i + 1)), phnum, loads, emach)
        }
    }
}

/// Structurally inspect a static ELF64 LE executable (ET_EXEC, EV_CURRENT, 64-byte header) and return (e_machine .
/// note-kind) where note-kind is the AIR JIT capability found via PT_NOTE (or nil); (0 . nil) for unreadable, non-ELF
/// or malformed files. Marker bytes appended to a file or stored in user data never count: only a bounded PT_NOTE
/// inside a PT_LOAD does.
// !caps: (!fs-ro !try)
pub fn xac_jit_inspect_bin(path: String) -> (i64, Val) {
    if ((!al_truthy(&(xac_regular_file_p(path)))) || (xac_file_size(path) > 268435456)) {
        cons(0, None)
    } else {
        let tr = xa_try(
            (|| {
                mmap_file(path)
            })
        );
        if (vecp(tr) && (tr.len() >= 2) && al_eq(al_at(tr, 0), sym("ok"))) {
            let raw = al_at(tr, 1);
            let flen = (if stringp(raw) { raw.len() } else { 0 });
            if ((flen >= 64) &&
                (al_at(raw, 0) == 127) &&
                (al_at(raw, 1) == 69) &&
                (al_at(raw, 2) == 76) &&
                (al_at(raw, 3) == 70) &&
                (al_at(raw, 4) == 2) &&
                (al_at(raw, 5) == 1) &&
                (al_at(raw, 6) == 1)) {
                let etype = xac_jit_u16_at(raw, 16);
                let emach = xac_jit_u16_at(raw, 18);
                let phoff = xac_jit_u64_at(raw, 32);
                let phent = xac_jit_u16_at(raw, 54);
                let phnum = xac_jit_u16_at(raw, 56);
                if ((etype == 2) &&
                    (bytes_u32_at(raw, 20) == 1) &&
                    (xac_jit_u16_at(raw, 52) == 64) &&
                    (phent == 56) &&
                    (phnum >= 1) &&
                    (phnum <= 128) &&
                    (phoff >= 64) &&
                    (phoff <= flen) &&
                    (al_wrap((phnum * 56)) <= al_wrap((flen - phoff)))) {
                    let loads = xac_jit_collect_loads(raw, flen, phoff, 0, phnum, None);
                    if (al_eq(loads, sym("invalid")) || loads.is_none()) {
                        cons(0, None)
                    } else {
                        cons(emach, xac_jit_scan_note_phdrs(raw, flen, phoff, 0, phnum, loads, emach))
                    }
                } else {
                    cons(0, None)
                }
            } else {
                cons(0, None)
            }
        } else {
            cons(0, None)
        }
    }
}

/// Resolve the JIT compiler: an explicit --compiler wins; otherwise prefer an `alt-name` build (e.g.
/// alien-compiler-a64) next to the CLI's real executable, or on an absolute $PATH entry when it passes
/// `xac-jit-safe-exec-p`, before the default alien-compiler.
// !caps: (!fs-ro !exec !try)
pub fn xac_jit_resolve_comp_for(opts: XacOpts, self_dir: String, alt_name: Val) -> XacResult<String> {
    if (opts.get("compiler").is_none() && stringp(alt_name)) {
        let sib = xac_probe_exec(xac_join_all(xac_real_self_dir(self_dir), vec![alt_name]));
        let hit = if sib.is_none() {
            {
                let ph = xac_which(alt_name);
                if al_truthy(&(xac_jit_safe_exec_p(ph))) {
                    ph
                } else {
                    None
                }
            }
        } else {
            sib
        };
        if hit.is_none() {
            xac_resolve_compiler(opts, self_dir)
        } else {
            cons(true, hit)
        }
    } else {
        xac_resolve_compiler(opts, self_dir)
    }
}

/// Absolute, symlink-resolved form of a compiler path for running it under qemu-aarch64, whose option parser would
/// otherwise take a relative path such as `-x/comp` for a flag; the path itself when it cannot be resolved.
// !caps: (!fs-ro !try)
pub fn xac_jit_abs_comp(comp: String) -> String {
    let rp = xac_realpath(comp);
    if (stringp(rp) && al_truthy(&(xac_abs_path_p(rp)))) {
        rp
    } else {
        comp
    }
}

/// Resolve how to run a --jit-aln compiler as (exec-prefix . compiler): AArch64 targets need an AArch64 AIR binary
/// carrying the A64 JIT note (through qemu-aarch64 off-host); x86-64 needs a compiler carrying the M4B x86-64 JIT note.
// !caps: (!fs-ro !exec !try)
pub fn xac_jit_resolve_runner(opts: XacOpts, self_dir: String) -> XacResult<Val> {
    if al_truthy(&(xac_a64_target_p(opts))) {
        let host_a64 = xac_jit_host_a64_p();
        let qbin = (if al_truthy(&(host_a64)) { None } else { xac_jit_find_qemu() });
        if ((!al_truthy(&(host_a64))) && qbin.is_none()) {
            cons(None, "--jit-aln --target aarch64-linux requires qemu-aarch64 on this host (not found)")
        } else {
            let cr = xac_jit_resolve_comp_for(opts, self_dir, "alien-compiler-a64");
            if head(cr).is_none() {
                cr
            } else {
                let comp = tail(cr);
                let info = xac_jit_inspect_bin(comp);
                if al_eq(tail(info), sym("a64-air-jit")) {
                    if qbin.is_none() {
                        cons(true, cons(None, comp))
                    } else {
                        cons(true, cons(vec![qbin], xac_jit_abs_comp(comp)))
                    }
                } else if (head(info) == 183) {
                    cons(
                        None,
                        concat("--jit-aln --target aarch64-linux requires a JIT-capable AArch64 AIR compiler binary (missing A64 AIR JIT ELF note in: ", comp, ")")
                    )
                } else {
                    cons(
                        None,
                        concat("--jit-aln --target aarch64-linux requires an AArch64 AIR compiler binary (pass --compiler <aarch64-compiler>; got non-AArch64 binary: ", comp, ")")
                    )
                }
            }
        }
    } else {
        let cr = xac_resolve_compiler(opts, self_dir);
        if head(cr).is_none() {
            cr
        } else {
            let comp = tail(cr);
            if al_eq(tail(xac_jit_inspect_bin(comp)), sym("m4b-x64-jit")) {
                cons(true, cons(None, comp))
            } else {
                cons(
                    None,
                    concat("--jit-aln requires a JIT-capable x86-64 compiler binary (missing M4B x86-64 JIT ELF note in: ", comp, ")")
                )
            }
        }
    }
}

/// Snapshot inputs into a private temp dir, execute the generated Tier-1/Tier-2 JIT sandbox driver (behind `exec-pfx`,
/// e.g. qemu-aarch64, when non-nil), and format output.
// !caps: (!io !fs !exec !try)
pub fn xac_sjit_run_driver(opts: XacOpts, exec_pfx: XacStrlist, compiler: String, jit_path: String, io_pack: Vec<Val>, fn_name: String, caps_str: String, max_bytes: String, max_steps: String, timeout_ms: String, safe_jit: bool, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "jit", e, 1, t0)),
        tmp_dir(xac_mktemp_dir("xa_cli_sjit"))(),
        {
            let input_path = xac_path_join(tmp_dir, "input.aln");
            let driver_path = xac_path_join(tmp_dir, "driver.aln");
            let src = nth(0, io_pack);
            let args_src = nth(1, io_pack);
            let args_body = if al_truthy(&(args_src)) {
                {
                    let sb = xac_skip_shebang(args_src, args_src.len());
                    if (sb > 0) {
                        (&args_src[sb..args_src.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    } else {
                        args_src
                    }
                }
            } else {
                None
            };
            let farg_data = nth(2, io_pack);
            let lfarg_data = nth(3, io_pack);
            let wrapped_args = (if al_truthy(&(args_body)) { concat("((", args_body, "\n))") } else { "((nil))" });
            let has_farg = (!farg_data.is_none());
            let has_lfarg = (!lfarg_data.is_none());
            let farg_snap = (if al_truthy(&(has_farg)) { xac_path_join(tmp_dir, "file_arg.dat") } else { None });
            let lfarg_snap = (if al_truthy(&(has_lfarg)) { xac_path_join(tmp_dir, "aln_file_arg.aln") } else { None });
            let _w1 = write_file(input_path, src);
            let _w1b = (if al_truthy(&(has_farg)) { write_file(farg_snap, farg_data) } else { None });
            let _w1c = (if al_truthy(&(has_lfarg)) { write_file(lfarg_snap, lfarg_data) } else { None });
            let drv = xac_sjit_driver_src(farg_snap, has_lfarg, fn_name, caps_str, max_bytes, max_steps, timeout_ms, safe_jit);
            let _w3 = write_file(driver_path, drv);
            let in_flag = (if al_truthy(&(safe_jit)) { "--file-arg" } else { "--aln-file-arg" });
            let r0 = reverse(
                append(
                    exec_pfx,
                    vec![
                        compiler,
                        "--jit-aln",
                        driver_path,
                        "--call",
                        "xac-safe-jit-run",
                        in_flag,
                        input_path,
                        "--args",
                        wrapped_args
                    ]
                )
            );
            let r0b = (if al_truthy(&(has_lfarg)) { xac_push_opt_kv(r0, "--aln-file-arg", lfarg_snap) } else { r0 });
            let r1 = xac_push_opt_flag(r0b, "--raw", opts.get("raw"));
            let r2 = xac_push_opt_flag(r1, "--format-program", opts.get("format-program"));
            let r3 = xac_push_opt_flag(r2, "--gc-stats", opts.get("gc-stats"));
            let gcsz_s = opts.get("gc-size");
            let r4 = if al_truthy(&(xac_pos_uint_str(gcsz_s))) {
                xac_push_opt_kv(r3, "--gc-size", gcsz_s)
            } else {
                r3
            };
            let r5 = xac_push_opt_flag(r4, "--no-typecheck", opts.get("no-typecheck"));
            let r6 = xac_push_opt_flag(r5, "--strict-types", opts.get("strict-types"));
            let cmd = reverse(r6);
            let ex = sys_exec(cmd, "");
            let _rm = xac_rm_temp_dir(tmp_dir);
            let rc = nth(0, ex);
            let out = nth(1, ex);
            let err = nth(2, ex);
            let nrc = xac_norm_rc(rc);
            let mode_s = (if al_truthy(&(safe_jit)) { "safe-jit" } else { "sandbox" });
            if al_truthy(&(opts.get("json"))) {
                if (rc == 0) {
                    print(
                        bytes_concat(
                            vec![
                                "{\"ok\":true,\"stage\":\"jit\",\"mode\":",
                                xac_json_str(mode_s),
                                ",\"file\":",
                                xac_json_str(jit_path),
                                ",\"fn\":",
                                xac_json_str(fn_name),
                                ",\"stdout\":",
                                xac_json_str(out),
                                ",\"stderr\":",
                                xac_json_str(err),
                                ",\"rc\":0,\"ms\":",
                                xac_format_ms((sys_time_ns() - t0)),
                                "}"
                            ]
                        )
                    );
                    0
                } else {
                    xac_emit_json_err_fn(
                        "jit",
                        xac_pick_err_msg(out, err, "JIT sandbox execution failed"),
                        fn_name,
                        nrc,
                        t0
                    )
                }
            } else {
                xac_forward_io(out, err);
                nrc
            }
        }
    )
}

/// Handle --jit-aln with --sandbox or --safe-jit: enforce size/limit/caps guards, read inputs, and launch the sandbox driver.
// !caps: (!io !fs !exec !try)
pub fn xac_do_jit_sandboxed(opts: XacOpts, self_dir: String, safe_jit: bool, t0: i64) -> i64 {
    let caps_str = al_map_get_or(opts, "caps", "none");
    let max_bytes = al_map_get_or(opts, "max-bytes", "4194304");
    let max_steps = al_map_get_or(opts, "max-steps", "1000000");
    let timeout_ms = al_map_get_or(opts, "timeout-ms", "5000");
    let fn_name = al_map_get_or(opts, "run", "main");
    let jit_path = opts.get("jit-aln");
    let args_raw = opts.get("args");
    let farg = opts.get("file-arg");
    let lfarg = opts.get("aln-file-arg");
    if al_truthy(&(opts.get("check-contracts"))) {
        xac_err_opts(
            opts,
            "jit",
            "--jit-aln --sandbox/--safe-jit does not support --check-contracts",
            1,
            t0
        )
    } else if (al_truthy(&(safe_jit)) && (!(caps_str == "none"))) {
        xac_err_opts(opts, "jit", "--safe-jit requires --caps none (fail closed)", 1, t0)
    } else if (!(al_truthy(&(xac_eval_limit_ok_p(max_bytes))) &&
        al_truthy(&(xac_eval_limit_ok_p(max_steps))) &&
        al_truthy(&(xac_eval_limit_ok_p(timeout_ms))))) {
        xac_err_opts(
            opts,
            "jit",
            "--max-bytes, --max-steps, and --timeout-ms must be positive decimal integers (at most 18 digits)",
            1,
            t0
        )
    } else if ((fn_name.len() == 0) ||
        al_truthy(&(xac_has_bad_ctrl_p(fn_name))) ||
        al_truthy(&(xac_has_bad_ctrl_p(caps_str))) ||
        al_truthy(&(xac_has_bad_ctrl_p(jit_path))) ||
        al_truthy(&(xac_has_bad_ctrl_p(args_raw))) ||
        al_truthy(&(xac_has_bad_ctrl_p(farg))) ||
        al_truthy(&(xac_has_bad_ctrl_p(lfarg)))) {
        xac_err_opts(
            opts,
            "jit",
            "unsafe control character or empty function name in safe-jit input",
            1,
            t0
        )
    } else if ((!args_raw.is_none()) && (args_raw.len() > 1048576)) {
        xac_err_opts(opts, "jit", "--args exceeds 1048576 byte limit", 1, t0)
    } else if (!al_truthy(&(xac_regular_file_p(jit_path)))) {
        xac_err_opts(opts, "jit", concat("JIT input file not found: ", jit_path), 1, t0)
    } else if (xac_file_size(jit_path) > 1048576) {
        xac_err_opts(opts, "jit", concat("JIT input file exceeds 1048576 byte limit: ", jit_path), 1, t0)
    } else if ((!farg.is_none()) &&
        ((!al_truthy(&(xac_regular_file_p(farg)))) || (xac_file_size(farg) > 1048576))) {
        xac_err_opts(opts, "jit", concat("--file-arg missing or exceeds 1048576 byte limit: ", farg), 1, t0)
    } else if ((!lfarg.is_none()) &&
        ((!al_truthy(&(xac_regular_file_p(lfarg)))) || (xac_file_size(lfarg) > 1048576))) {
        xac_err_opts(
            opts,
            "jit",
            concat("--aln-file-arg missing or exceeds 1048576 byte limit: ", lfarg),
            1,
            t0
        )
    } else {
        xac_let_ok_with(
            e(xac_err_opts(opts, "jit", e, 1, t0)),
            args_src(xac_validate_args(args_raw))(
                runner(xac_jit_resolve_runner(opts, self_dir)),
                src(xac_try_read_file(jit_path)),
                farg_data((if farg.is_none() { cons(true, None) } else { xac_try_read_file(farg) })),
                lfarg_data((if lfarg.is_none() { cons(true, None) } else { xac_try_read_file(lfarg) }))
            ),
            (if (src.len() > 1048576) { xac_err_opts(opts, "jit", concat("JIT input file exceeds 1048576 byte limit: ", jit_path), 1, t0) } else { (if ((!farg_data.is_none()) && (farg_data.len() > 1048576)) { xac_err_opts(opts, "jit", concat("--file-arg exceeds 1048576 byte limit: ", farg), 1, t0) } else { (if ((!lfarg_data.is_none()) && (lfarg_data.len() > 1048576)) { xac_err_opts(opts, "jit", concat("--aln-file-arg exceeds 1048576 byte limit: ", lfarg), 1, t0) } else { xac_sjit_run_driver(opts, head(runner), tail(runner), jit_path, vec![src, args_src, farg_data, lfarg_data], fn_name, caps_str, max_bytes, max_steps, timeout_ms, safe_jit, t0) }) }) })
        )
    }
}

/// Handle --jit-aln: validate the target (x86-64, or aarch64-linux through qemu off-host), then route --sandbox/--safe-jit to the
/// sandboxed driver or direct JIT; --fp-contract=fast is rejected for every JIT mode (no JIT frontend stamps it; off is its behavior).
// !caps: (!io !fs !exec !try)
pub fn xac_do_jit(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    let safe_jit = (!opts.get("safe-jit").is_none());
    let sandbox = (!opts.get("sandbox").is_none());
    let a64 = xac_a64_target_p(opts);
    if (opts.get("fp-contract") == "fast") {
        xac_err_opts(
            opts,
            "jit",
            "--jit-aln does not support --fp-contract=fast (including --sandbox, --safe-jit, and --target aarch64-linux); use --fp-contract=off, or compile an ELF, XAO, or object build",
            1,
            t0
        )
    } else if (!opts.get("bench").is_none()) {
        xac_err_opts(opts, "jit", "--jit-aln does not support --bench", 1, t0)
    } else if al_truthy(&(opts.get("profile"))) {
        xac_err_opts(opts, "jit", "--jit-aln does not support --profile / --profile-json", 1, t0)
    } else if (!opts.get("trace").is_none()) {
        xac_err_opts(opts, "jit", "--jit-aln does not support --trace", 1, t0)
    } else if al_truthy(&(opts.get("format-program"))) {
        xac_err_opts(opts, "jit", "--jit-aln does not support --format-program", 1, t0)
    } else if (al_truthy(&(a64)) && al_truthy(&(safe_jit)) && (!al_truthy(&(xac_jit_host_a64_p())))) {
        xac_err_opts(
            opts,
            "jit",
            "--jit-aln --target aarch64-linux --safe-jit requires a native aarch64 host (seccomp-bpf is unsupported under qemu-aarch64; use --sandbox for Tier-1 in-process sandboxing)",
            1,
            t0
        )
    } else if (al_truthy(&(safe_jit)) || al_truthy(&(sandbox))) {
        xac_do_jit_sandboxed(opts, self_dir, safe_jit, t0)
    } else {
        let sec_err = xac_unsupported_sec_flags_err(opts, "--jit-aln");
        if (!sec_err.is_none()) {
            xac_err_opts(opts, "jit", sec_err, 1, t0)
        } else {
            let jit_path = opts.get("jit-aln");
            if (!al_truthy(&(xac_regular_file_p(jit_path)))) {
                xac_err_opts(opts, "jit", concat("JIT input file not found: ", jit_path), 1, t0)
            } else {
                xac_let_ok_with(
                    e(xac_err_opts(opts, "jit", e, 1, t0)),
                    (runner(xac_jit_resolve_runner(opts, self_dir)))(),
                    xac_let_tagged(
                        e(xac_err_opts(opts, "jit", e, 1, t0)),
                        sym("bundled"),
                        bundled_path,
                        bpair,
                        xac_prepare_bundled_file_ex(opts, jit_path, None, self_dir, runner),
                        {
                            let mac = xac_macro_compile_input(opts, runner, bundled_path, bpair);
                            let mpair = (if al_eq(head(mac), sym("expanded")) { tail(mac) } else { None });
                            let work_path = (if al_truthy(&(mpair)) { tail(mpair) } else { bundled_path });
                            let compiler = tail(runner);
                            let run_fn = opts.get("run");
                            let base0 = append(
                                head(runner),
                                (if al_truthy(&(opts.get("no-typecheck"))) { vec![compiler, "--no-typecheck", "--jit-aln", work_path] } else { (if al_truthy(&(opts.get("strict-types"))) { vec![compiler, "--strict-types", "--jit-aln", work_path] } else { vec![compiler, "--jit-aln", work_path] }) })
                            );
                            let base1 = (if run_fn.is_none() { base0 } else { append(base0, vec!["--call", run_fn]) });
                            let cmd = xac_append_run_flags(base1, opts);
                            let ex = sys_exec(cmd, "");
                            let rc = nth(0, ex);
                            let out = nth(1, ex);
                            let err = nth(2, ex);
                            let nrc = xac_norm_rc(rc);
                            xac_cleanup_mac(mpair);
                            xac_cleanup_bundle(bpair);
                            if al_truthy(&(opts.get("json"))) {
                                if (rc == 0) {
                                    print(
                                        bytes_concat(
                                            vec![
                                                "{\"ok\":true,\"stage\":\"jit\",\"file\":",
                                                xac_json_str(jit_path),
                                                ",\"stdout\":",
                                                xac_json_str(out),
                                                ",\"stderr\":",
                                                xac_json_str(err),
                                                ",\"rc\":0,\"ms\":",
                                                xac_format_ms((sys_time_ns() - t0)),
                                                "}"
                                            ]
                                        )
                                    );
                                    0
                                } else {
                                    xac_emit_json_err("jit", xac_pick_err_msg(out, err, "JIT execution failed"), nrc, t0)
                                }
                            } else {
                                xac_forward_io(out, err);
                                nrc
                            }
                        }
                    )
                )
            }
        }
    }
}

