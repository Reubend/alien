# [Alien pure view (python) | 60 fns, 0 structs | 46 effectful]
# effects: sys-exec=30, io=3
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Read all compiler module files in order, inserting newline separators and verifying each exists.
# !caps: (!fs-ro !try)
def xac_read_modules_loop(dir: str, mods: XacStrlist, first: bool, acc_rev: XacStrlist) -> XacResult[Any]:
    if (mods is None):
        return cons(True, reverse(acc_rev))
    else:
        mfile = head(mods)
        mpath = xac_path_join(dir, mfile)
        if (not al_truthy(xac_regular_file_p(mpath))):
            return cons(None, ("missing compiler module: " + mpath))
        else:
            txt = read_file(mpath)
            acc1 = (acc_rev if al_truthy(first) else cons("\n", acc_rev))
            acc2 = cons(txt, acc1)
            rem = tail(mods)
            if (rem is None):
                n = al_len(txt)
                acc3 = (acc2 if ((n > 0) and al_num_eq(al_at(txt, -1), 10)) else cons("\n", acc2))
                return cons(True, reverse(acc3))
            else:
                return xac_read_modules_loop(dir, rem, None, acc2)

# Concatenate modular compiler sources and atomically publish xa_compiler_all.aln via temp-file rename.
# !caps: (!io !fs !exec !try)
def xac_do_assemble(dir: str, opts: XacOpts, emit_ok: bool, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "assemble", e, 1, t0)),
        (parts(xac_read_modules_loop(dir, xac_compiler_modules(), True, None)))(),
        (
            lambda prog:
                (
                    lambda out_path:
                        (
                            lambda script:
                                (
                                    lambda run:
                                        (
                                            xac_err_opts(opts, "assemble", "failed to publish assembled compiler source", 1, t0)
                                            if (not al_num_eq(head(run), 0))
                                            else ((
                                                (
                                                    lambda t1:
                                                        (
                                                            lambda ms:
                                                                (
                                                                    print(
                                                                        bytes_concat(
                                                                            [
                                                                                "{\"ok\":true,\"stage\":\"assemble\",\"out\":",
                                                                                xac_json_str(out_path),
                                                                                ",\"bytes\":",
                                                                                str(al_len(prog)),
                                                                                ",\"ms\":",
                                                                                ms,
                                                                                "}"
                                                                            ]
                                                                        )
                                                                    )
                                                                    if al_truthy(opts.get("json"))
                                                                    else print(("Assembled " + str(al_len(xac_compiler_modules())) + " modules -> " + out_path + " (" + str(al_len(prog)) + " B) in " + ms + " ms"))
                                                                )
                                                        )(xac_format_ms((t1 - t0)))
                                                )(sys_time_ns())
                                                if al_truthy(emit_ok)
                                                else None
                                            ), 0)[-1]
                                        )
                                )(sys_exec(["/bin/sh", "-c", script, "_", dir, out_path], prog))
                        )(("set -eu; PATH=/usr/bin:/bin; " + xac_sh_portable_fns() + "t=$(mktemp -- \"$1/.xa_compiler_all.XXXXXXXX\"); " + "trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; chmod -- 644 \"$t\"; " + "mv_t \"$t\" \"$2\""))
                )(xac_path_join(dir, "xa_compiler_all.aln"))
        )(bytes_concat(parts))
    )

# Resolve and ownership/mode-verify (0700, non-symlink) the background compile daemon directory.
# !caps: (!fs-ro !exec !try)
def xac_resolve_daemon_dir(opts: XacOpts, create_p: bool) -> XacResult[str]:
    d = opts.get("daemon-dir")
    xdg = (xac_getenv("XDG_RUNTIME_DIR") if (d is None) else None)
    xdg_ne = (al_bool((not (xdg is None))) and al_bool((al_len(xdg) > 0)))
    if ((not (d is None)) and (al_num_eq(al_len(d), 0) or al_truthy(xac_has_bad_path_ctrl_p(d)))):
        return cons(None, "invalid --daemon-dir path")
    elif ((not (d is None)) and (not (xac_path_symlink_hit(d) is None))):
        return cons(None, ("Security error: refusing symlinked --daemon-dir path: " + xac_path_symlink_hit(d)))
    elif (al_truthy(xdg_ne) and al_truthy(xac_has_bad_path_ctrl_p(xdg))):
        return cons(None, "invalid XDG_RUNTIME_DIR path")
    elif (al_truthy(xdg_ne) and (not (xac_path_symlink_hit(xdg) is None))):
        return cons(
            None,
            ("Security error: refusing symlinked daemon runtime directory: " + xac_path_symlink_hit(xdg))
        )
    else:
        sh_pfx = (xac_sh_portable_fns() + "chk_pfx() { p=\"$1\"; " + "while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; " + "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; " + "cur=\"/\"; p=\"${p#/}\"; " + "while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; " + "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; " + "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; " + "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; " + "while [ \"${#d}\" -gt 1 ]; do case \"$d\" in */) d=\"${d%/}\";; *) break;; esac; done; " + "chk_pfx \"$d\" || exit 1; ")
        sh_def = "PATH=/usr/bin:/bin; d=\"${XDG_RUNTIME_DIR:-/tmp}/alien_daemon_$(id -u)\""
        sh_chk = (
            (sh_pfx + "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); ow=$(st '%u' -- \"$d\" 2>/dev/null) || exit 1; [ \"$ow\" = \"$me\" ] || exit 1; else (umask 077 && mkdir -p -- \"$d\") || exit 1; chk_pfx \"$d\" || exit 1; [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; fi; cm_d 0700 \"$d\" || exit 1; [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$(id -u):700\" ] || exit 1; printf %s \"$d\"")
            if al_truthy(create_p)
            else (sh_pfx + "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$me:700\" ] || exit 1; fi; printf %s \"$d\"")
        )
        ex = (
            sys_exec(["/bin/sh", "-c", (sh_def + "; " + sh_chk)], "")
            if (d is None)
            else sys_exec(
                ["/bin/sh", "-c", ("PATH=/usr/bin:/bin; d=\"$1\"; [ -n \"$d\" ] || exit 1; " + sh_chk), "_", d],
                ""
            )
        )
        rc = nth(0, ex)
        out = nth(1, ex)
        if (al_num_eq(rc, 0) and (al_len(out) > 0)):
            cwd = (None if al_truthy(xac_abs_path_p(out)) else xac_current_dir())
            if (al_truthy(xac_abs_path_p(out)) or al_truthy(cwd)):
                return cons(True, xac_caller_path(cwd, out))
            else:
                return cons(None, "could not resolve daemon directory")
        else:
            return cons(None, "untrusted or inaccessible daemon directory")

# Classify the daemon AF_UNIX socket path as ok, missing, or untrusted based on owner and non-symlink checks.
# !caps: !exec
def xac_check_daemon_sock(ddir: str, sock: str) -> str:
    sh_cmd = ("PATH=/usr/bin:/bin; " + xac_sh_portable_fns() + "if [ -e \"$2\" ] || [ -L \"$2\" ]; then [ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -S \"$2\" ] && [ ! -L \"$2\" ] || exit 2; me=$(id -u); owners=$(st '%u' -- \"$1\" \"$2\" 2>/dev/null) || exit 2; [ \"$owners\" = \"$me\n$me\" ] || exit 2; exit 0; fi; exit 1")
    ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", ddir, sock], "")
    rc = nth(0, ex)
    if al_num_eq(rc, 0):
        return "ok"
    elif al_num_eq(rc, 1):
        return "missing"
    else:
        return "untrusted"

# Resolve the client endpoint without a shell, keeping the managed start/stop path separate.
# local
# !caps: (!fs-ro !exec !try)
def xac_daemon_client_dir(opts: XacOpts, uid: str) -> XacResult[str]:
    explicit = opts.get("daemon-dir")
    xdg = (None if al_truthy(explicit) else xac_getenv("XDG_RUNTIME_DIR"))
    runtime = (xdg if (al_truthy(xdg) and (al_len(xdg) > 0)) else None)
    raw = (
        explicit
        if al_truthy(explicit)
        else xac_path_join((runtime if al_truthy(runtime) else "/tmp"), ("alien_daemon_" + uid))
    )
    if (al_truthy(explicit) and
        (al_num_eq(al_len(explicit), 0) or al_truthy(xac_has_bad_path_ctrl_p(explicit)))):
        return cons(None, "invalid --daemon-dir path")
    elif (al_truthy(runtime) and al_truthy(xac_has_bad_path_ctrl_p(runtime))):
        return cons(None, "invalid XDG_RUNTIME_DIR path")
    else:
        xdg_link = (xac_path_symlink_hit(runtime) if al_truthy(runtime) else None)
        link = (None if al_truthy(xdg_link) else xac_path_symlink_hit(raw))
        cwd = (None if al_truthy(xac_abs_path_p(raw)) else xac_current_dir())
        if al_truthy(xdg_link):
            return cons(None, ("Security error: refusing symlinked daemon runtime directory: " + xdg_link))
        elif al_truthy(link):
            return cons(
                None,
                (
                    ("Security error: refusing symlinked --daemon-dir path: " + link)
                    if al_truthy(explicit)
                    else "untrusted or inaccessible daemon directory"
                )
            )
        elif (al_truthy(cwd) or al_truthy(xac_abs_path_p(raw))):
            return cons(True, xac_caller_path(cwd, xac_strip_trailing_slashes(raw)))
        else:
            return cons(None, "could not resolve daemon directory")

# Fetch ownership, socket mode and the compiler identity in one no-follow stat batch.
# sys-lstat lacks uid/dev/ino; canonicalize only the compiler, never the endpoint entries.
# local
# !caps: (!fs-ro !exec !try)
def xac_daemon_client_endpoint(opts: XacOpts, compiler: Any) -> XacResult[Any]:
    uid = al_or(
        xac_proc_euid(),
        lambda: (
            lambda r:
                (xac_trim(head(tail(r))) if al_num_eq(head(r), 0) else None)
        )(sys_exec(["/usr/bin/id", "-u"], ""))
    )
    comp = (xac_realpath(compiler) if al_truthy(compiler) else None)
    if ((uid is None) or (al_truthy(compiler) and (comp is None))):
        return cons(None, "could not determine daemon client identity")
    else:
        return xac_let_ok(
            (dir(xac_daemon_client_dir(opts, uid)))(),
            (
                lambda sock:
                    (
                        lambda paths:
                            (
                                lambda res:
                                    (
                                        lambda out:
                                            (
                                                lambda nl1:
                                                    (
                                                        lambda nl2:
                                                            (cons(
                                                                None,
                                                                (
                                                                    "daemon not running"
                                                                    if (xac_try_lstat(dir) is None)
                                                                    else "untrusted or inaccessible daemon directory"
                                                                )
                                                            ) if ((nl1 < 0) or (not al_truthy(string_eq_at(out, 0, (uid + ":41c0:"))))) else (cons(
                                                                None,
                                                                (
                                                                    "daemon not running"
                                                                    if (xac_try_lstat(sock) is None)
                                                                    else "untrusted daemon socket ownership or symlink"
                                                                )
                                                            ) if ((nl2 < 0) or (not al_truthy(string_eq_at(out, al_wrap((nl1 + 1)), (uid + ":c180:"))))) else (cons(None, "could not fingerprint compiler") if (not al_num_eq(head(res), 0)) else (cons(True, cons(sock, None)) if (comp is None) else (
                                                                lambda owner_end:
                                                                    (
                                                                        lambda mode_end:
                                                                            (
                                                                                lambda end:
                                                                                    (
                                                                                        cons(True, cons(sock, al_sub(out, al_wrap((mode_end + 1)), end)))
                                                                                        if ((owner_end >= 0) and
                                                                                            (mode_end >= 0) and
                                                                                            (al_wrap((mode_end + 1)) < end) and
                                                                                            al_num_eq(al_at(out, end), 10))
                                                                                        else cons(None, "could not fingerprint compiler")
                                                                                    )
                                                                            )(al_wrap((al_len(out) - 1)))
                                                                    )((-1 if (owner_end < 0) else bytes_find_byte(out, al_wrap((owner_end + 1)), 58)))
                                                            )(bytes_find_byte(out, al_wrap((nl2 + 1)), 58))))))
                                                    )((-1 if (nl1 < 0) else bytes_find_byte(out, al_wrap((nl1 + 1)), 10)))
                                            )(bytes_find_byte(out, 0, 10))
                                    )(head(tail(res)))
                            )(sys_exec(append(["/usr/bin/stat", "-c", "%u:%f:%d:%i:%s:%Y", "--"], paths), ""))
                    )(([dir, sock, comp] if al_truthy(comp) else [dir, sock]))
            )(xac_path_join(dir, "alien.sock"))
        )

# Read a numeric daemon PID only from a regular, non-symlink, user-owned pidfile.
# !caps: !exec
def xac_read_trusted_pid(pidfile: str) -> str:
    sh_cmd = ("PATH=/usr/bin:/bin; " + xac_sh_portable_fns() + "[ -f \"$1\" ] && [ ! -L \"$1\" ] && [ \"$(st '%u' \"$1\" 2>/dev/null)\" = \"$(id -u)\" ] && cat \"$1\"")
    ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", pidfile], "")
    rc = nth(0, ex)
    raw = xac_trim(nth(1, ex))
    pv = xac_parse_uint(raw)
    if (al_num_eq(rc, 0) and (not (pv is None))):
        return raw
    else:
        return "0"

# Invoke the native compiler's one-shot --compile-daemon mode with optional --daemon-input batch stdin.
# !caps: (!io !fs !exec !try)
def xac_do_daemon(opts: XacOpts, self_dir: str, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "compile-daemon", e, 1, t0)),
        (compiler(xac_resolve_compiler(opts, self_dir)))(),
        (
            lambda din_path:
                (
                    xac_err_opts(opts, "compile-daemon", ("daemon input file not found: " + din_path), 1, t0)
                    if ((not (din_path is None)) and (not al_truthy(xac_regular_file_p(din_path))))
                    else xac_let_ok_with(
                        e(xac_err_opts(opts, "compile-daemon", e, 1, t0)),
                        (in_str((cons(True, "") if (din_path is None) else xac_try_read_file(din_path))))(),
                        (
                            lambda r0:
                                (
                                    lambda r1:
                                        (
                                            lambda gcsz_s:
                                                (
                                                    lambda r2:
                                                        (
                                                            lambda r3:
                                                                (
                                                                    lambda r4:
                                                                        (
                                                                            lambda cmd:
                                                                                (
                                                                                    lambda ex:
                                                                                        (
                                                                                            lambda rc:
                                                                                                (
                                                                                                    lambda out:
                                                                                                        (
                                                                                                            lambda err:
                                                                                                                (
                                                                                                                    lambda nrc:
                                                                                                                        (
                                                                                                                            (
                                                                                                                                (print(
                                                                                                                                    bytes_concat(
                                                                                                                                        [
                                                                                                                                            "{\"ok\":true,\"stage\":\"compile-daemon\",\"stdout\":",
                                                                                                                                            xac_json_str(out),
                                                                                                                                            ",\"stderr\":",
                                                                                                                                            xac_json_str(err),
                                                                                                                                            ",\"rc\":0,\"ms\":",
                                                                                                                                            xac_format_ms((sys_time_ns() - t0)),
                                                                                                                                            "}"
                                                                                                                                        ]
                                                                                                                                    )
                                                                                                                                ), 0)[-1]
                                                                                                                                if al_num_eq(rc, 0)
                                                                                                                                else xac_emit_json_err("compile-daemon", xac_pick_err_msg(out, err, "compile-daemon failed"), nrc, t0)
                                                                                                                            )
                                                                                                                            if al_truthy(opts.get("json"))
                                                                                                                            else (xac_forward_io(out, err), (
                                                                                                                                xac_write_stderr("Note: --compile-daemon invoked with empty stdin; pass --daemon-input <file> for batch requests.\n")
                                                                                                                                if ((din_path is None) and al_num_eq(rc, 0) and al_num_eq(al_len(out), 0))
                                                                                                                                else None
                                                                                                                            ), nrc)[-1]
                                                                                                                        )
                                                                                                                )(xac_norm_rc(rc))
                                                                                                        )(nth(2, ex))
                                                                                                )(nth(1, ex))
                                                                                        )(nth(0, ex))
                                                                                )(sys_exec(cmd, in_str))
                                                                        )(reverse(r4))
                                                                )(xac_push_opt_flag(r3, "--strict-types", opts.get("strict-types")))
                                                        )(xac_push_opt_flag(r2, "--no-typecheck", opts.get("no-typecheck")))
                                                )((xac_push_opt_kv(r1, "--gc-size", gcsz_s) if al_truthy(xac_pos_uint_str(gcsz_s)) else r1))
                                        )(opts.get("gc-size"))
                                )(xac_push_opt_flag(r0, "--gc-stats", opts.get("gc-stats")))
                        )(["--compile-daemon", compiler])
                    )
                )
        )(opts.get("daemon-input"))
    )

# Read the private pipe in chunks, avoiding one syscall per byte of RPC frame.
# local
# !caps: (!io !fs-ro !try)
def xac_ux_rpc_read_request(pipe_p: bool) -> Any:
    if al_truthy(pipe_p):
        r = xa_try((lambda : read_file("/proc/self/fd/0")))
        if al_eq(al_at(r, 0), sym("ok")):
            frame = al_at(r, 1)
            n = al_len(frame)
            if ((n > 0) and (n <= 65536) and al_num_eq(bytes_find_byte(frame, 0, 10), al_wrap((n - 1)))):
                return frame
            else:
                return None
        else:
            return None
    else:
        return (read_line() + "\n")

# The watchdog covers connect, send and receive together. A full accept queue
# can block unix-connect even before the bounded read and write operations.
# !caps: (!io !fs-ro !net !try)
def xac_ux_rpc_worker(sock: str, wait_ms: int, pipe_p: bool) -> int:
    frame = xac_ux_rpc_read_request(pipe_p)
    fd = (unix_connect(sock) if al_truthy(frame) else None)
    if (fd is None):
        return 2
    else:
        sent = unix_write_bounded(fd, frame, wait_ms)
        reply = (unix_read_line_bounded(fd, 262144, wait_ms) if al_truthy(sent) else None)
        unix_close(fd)
        if (reply is None):
            return 3
        else:
            print(reply)
            return 0

# Keep the watchdog and the running executable, resolving its procfs path without a shell when possible.
# !caps: (!fs-ro !exec)
def xac_ux_rpc(sock: str, req_str: str, deadline: str, wait_ms: str) -> XacResult[str]:
    if (al_truthy(xac_has_bad_ctrl_p(req_str)) or
        al_truthy(xac_str_contains_p(req_str, "\n")) or
        al_truthy(xac_str_contains_p(req_str, "\r"))):
        return cons(None, "unsafe control character in daemon request")
    elif (al_len(req_str) > 65535):
        return cons(None, "daemon request too large")
    else:
        self = sys_readlink("/proc/self")
        ex = sys_exec(
            (
                [
                    "/usr/bin/timeout",
                    "--kill-after=0.1s",
                    deadline,
                    ("/proc/" + self + "/exe"),
                    "--internal-daemon-rpc",
                    sock,
                    wait_ms,
                    "pipe"
                ]
                if (al_truthy(self) and al_truthy(xac_pos_uint_str(self)))
                else [
                    "/bin/sh",
                    "-c",
                    "exec /usr/bin/timeout --kill-after=0.1s \"$1\" \"/proc/$PPID/exe\" --internal-daemon-rpc \"$2\" \"$3\"",
                    "_",
                    deadline,
                    sock,
                    wait_ms
                ]
            ),
            (req_str + "\n")
        )
        rc = head(ex)
        if al_num_eq(rc, 0):
            out = head(tail(ex))
            return cons(True, al_sub(out, 0, al_wrap((al_len(out) - 1))))
        elif al_num_eq(rc, 2):
            return cons(None, "daemon not running")
        elif (al_num_eq(rc, 124) or al_num_eq(rc, 137)):
            return cons(None, "daemon RPC deadline exceeded")
        else:
            return cons(None, "daemon closed connection or timed out")

# Send a short-timeout (0.5s) daemon control RPC such as (ping), (identity), or (quit).
# !caps: (!fs-ro !exec)
def xac_ux_rpc_control(sock: str, req: str) -> XacResult[str]:
    return xac_ux_rpc(sock, req, "0.5s", "500")

# Fingerprint a compiler binary via stat device/inode/size/mtime to detect stale daemons.
# !caps: !exec
def xac_compiler_fingerprint(compiler: str) -> Any:
    ex = sys_exec(["/usr/bin/stat", "-Lc", "%d:%i:%s:%Y", "--", compiler], "")
    fingerprint = xac_trim(head(tail(ex)))
    if (al_num_eq(head(ex), 0) and (al_len(fingerprint) > 0)):
        return fingerprint
    else:
        return None

# Compare an identity RPC reply with the selected compiler fingerprint.
def xac_daemon_identity_matches_p(reply: XacResult[str], fingerprint: str) -> bool:
    return (al_equal(tail(reply), ("PONG " + fingerprint)) if al_truthy(head(reply)) else None)

# Confirm the selected compiler fingerprint before sending a build request.
# !caps: (!fs-ro !exec)
def xac_daemon_matches_p(sock: str, fingerprint: str) -> bool:
    return xac_daemon_identity_matches_p(xac_ux_rpc_control(sock, "(identity)"), fingerprint)

# Poll briefly until a newly spawned compile daemon binds, listens, and reports the expected compiler identity.
# !caps: (!fs-ro !exec)
def xac_wait_daemon_loop(ddir: str, sock: str, fingerprint: str, tries: int) -> bool:
    st = xac_check_daemon_sock(ddir, sock)
    if al_equal(st, "ok"):
        return al_or(
            xac_daemon_matches_p(sock, fingerprint),
            lambda: (sys_exec(["/bin/sleep", "0.02"], ""), xac_daemon_matches_p(sock, fingerprint))[-1]
        )
    elif (al_equal(st, "untrusted") or (tries <= 0)):
        return None
    else:
        sys_exec(["/bin/sleep", "0.02"], "")
        return xac_wait_daemon_loop(ddir, sock, fingerprint, al_wrap((tries - 1)))

# Print the --daemon-start success summary in either JSON or human-readable format.
# !caps: !io
def xac_emit_daemon_start_ok(opts: XacOpts, pid_val: str, sock: str, ddir: str, t0: int) -> int:
    ms = xac_format_ms((sys_time_ns() - t0))
    if al_truthy(opts.get("json")):
        print(
            bytes_concat(
                [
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
        )
    else:
        print(("Daemon started (pid=" + pid_val + ", sock=" + sock + ", dir=" + ddir + ") in " + ms + " ms"))
    return 0

# Acquire an atomic mkdir lock directory for daemon start/stop, reaping locks stale for >= 10 seconds.
# !caps: !exec
def xac_acquire_start_lock(lockdir: str, tries: int) -> bool:
    ex = sys_exec(["/bin/mkdir", lockdir], "")
    rc = nth(0, ex)
    if al_num_eq(rc, 0):
        return True
    elif (tries <= 0):
        sh_stale = ("PATH=/usr/bin:/bin; " + xac_sh_portable_fns() + "if [ -d \"$1\" ] && [ ! -L \"$1\" ]; then mt=$(st '%Y' \"$1\" 2>/dev/null || echo 0); now=$(date +%s 2>/dev/null || echo 0); if [ \"$((now - mt))\" -ge 10 ]; then rmdir \"$1\" 2>/dev/null || true; fi; fi; mkdir \"$1\" 2>/dev/null")
        ex2 = sys_exec(["/bin/sh", "-c", sh_stale, "_", lockdir], "")
        return al_bool(al_num_eq(nth(0, ex2), 0))
    else:
        _ = sys_exec(["/bin/sleep", "0.02"], "")
        return xac_acquire_start_lock(lockdir, al_wrap((tries - 1)))

# Release the daemon start/stop mkdir lock directory.
# !caps: !exec
def xac_release_start_lock(lockdir: str):
    _ = sys_exec(["/bin/rmdir", lockdir], "")
    return None

# Compiler entry `--daemon-start` launches: the warm AIR x86-64 compile daemon.
def xac_daemon_entry() -> str:
    return "xa-unix-daemon-serve-air"

# Start the compile daemon (`xac-daemon-entry`) detached in the background, record its PID, and await identity readiness.
# !caps: (!fs !exec)
def xac_launch_daemon(ddir: str, sock: str, pidfile: str, compiler: str, fingerprint: str) -> XacResult[Any]:
    sh_cmd = "\"$1\" --call \"$4\" --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; /bin/rm -f -- \"$3\" && printf '%s\\n' \"$pid\" > \"$3\""
    ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", compiler, sock, pidfile, xac_daemon_entry()], "")
    if (not al_num_eq(head(ex), 0)):
        return cons(None, xac_pick_err_msg(head(tail(ex)), nth(2, ex), "failed to launch compile daemon"))
    elif al_truthy(xac_wait_daemon_loop(ddir, sock, fingerprint, 40)):
        return cons(True, None)
    else:
        return cons(None, "compile daemon failed to report its compiler identity")

# The start lock serializes CLI writers. Recheck the socket inode before unlinking it.
# !caps: !exec
def xac_daemon_socket_id(sock: str) -> Any:
    r = sys_exec(
        [
            "/bin/sh",
            "-c",
            ("PATH=/usr/bin:/bin; " + xac_sh_portable_fns() + "st '%d:%i:%u:%f' -- \"$1\""),
            "_",
            sock
        ],
        ""
    )
    if al_num_eq(head(r), 0):
        return head(tail(r))
    else:
        return None

# A failed unix-connect conflates several errors. Also require the trusted inode to have no
# bound socket in the kernel table (including a daemon that has bound but not called listen).
# !caps: !exec
def xac_reap_stale_daemon_sock(sock: str, socket_id: str) -> bool:
    cmd = ("set -eu; PATH=/usr/bin:/bin; " + xac_sh_portable_fns() + "[ -S \"$1\" ] && [ ! -L \"$1\" ] && [ -w \"$1\" ] || exit 1; " + "[ \"$(st '%u' -- \"$1\")\" = \"$(id -u)\" ] || exit 1; " + "paths=$(awk 'NR>1 && index($0,\"alien.sock\") && NF>=8 {for(i=0;i<7;i++) sub(/^[^[:space:]]+[[:space:]]+/,\"\"); print}' /proc/net/unix) || exit 1; " + "while IFS= read -r p; do case \"$p\" in " + "/*) if [ \"$p\" = \"$1\" ] || [ \"$p\" -ef \"$1\" ]; then exit 1; fi ;; " + "alien.sock|*/alien.sock) exit 1 ;; esac; done <<EOF\n$paths\nEOF\n" + "[ \"$(st '%d:%i:%u:%f' -- \"$1\")\" = \"$2\" ] && [ ! -L \"$1\" ] && [ -S \"$1\" ] && rm -- \"$1\"")
    ex = sys_exec(["/bin/sh", "-c", cmd, "_", sock, xac_trim(socket_id)], "")
    return al_bool(al_num_eq(head(ex), 0))

# Under the start lock, reuse a matching daemon or replace only a confirmed stale socket.
# !caps: (!fs !exec)
def xac_daemon_start_locked(ddir: str, sock: str, pidfile: str, compiler: str, fingerprint: str) -> XacResult[Any]:
    sock_st = xac_check_daemon_sock(ddir, sock)
    if al_equal(sock_st, "untrusted"):
        return cons(None, "untrusted daemon socket ownership or symlink")
    elif al_equal(sock_st, "missing"):
        return xac_launch_daemon(ddir, sock, pidfile, compiler, fingerprint)
    else:
        socket_id = xac_daemon_socket_id(sock)
        reply = xac_ux_rpc_control(sock, "(identity)")
        if al_truthy(xac_daemon_identity_matches_p(reply, fingerprint)):
            return cons(True, None)
        elif ((head(reply) is None) and
            al_equal(tail(reply), "daemon not running") and
            al_truthy(socket_id) and
            al_truthy(xac_reap_stale_daemon_sock(sock, socket_id))):
            return xac_launch_daemon(ddir, sock, pidfile, compiler, fingerprint)
        else:
            return cons(None, "daemon identity mismatch or daemon unresponsive (use --daemon-stop before retrying)")

# Handle --daemon-start: validate AF_UNIX sun_path length, acquire start lock, launch daemon, and report status.
# !caps: (!io !fs !exec !try)
def xac_do_daemon_start(opts: XacOpts, self_dir: str, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "daemon-start", e, 1, t0)),
        (compiler(xac_resolve_compiler(opts, self_dir)))(ddir(xac_resolve_daemon_dir(opts, True))),
        (
            lambda fingerprint:
                (
                    lambda sock:
                        (
                            lambda pidfile:
                                (
                                    lambda lockdir:
                                        (xac_err_opts(
                                            opts,
                                            "daemon-start",
                                            ("daemon socket path is " + str(al_len(sock)) + " bytes, over the 107-byte AF_UNIX sun_path limit: " + sock + " -- pass a shorter --daemon-dir or a shorter XDG_RUNTIME_DIR"),
                                            1,
                                            t0
                                        ) if (al_len(sock) > 107) else (xac_err_opts(opts, "daemon-start", "could not fingerprint compiler", 1, t0) if (fingerprint is None) else (xac_err_opts(opts, "daemon-start", "timeout waiting for daemon start lock", 1, t0) if (not al_truthy(xac_acquire_start_lock(lockdir, 100))) else (
                                            lambda res:
                                                (xac_release_start_lock(lockdir), (
                                                    xac_emit_daemon_start_ok(opts, xac_read_trusted_pid(pidfile), sock, ddir, t0)
                                                    if al_truthy(head(res))
                                                    else xac_err_opts(opts, "daemon-start", tail(res), 1, t0)
                                                ))[-1]
                                        )(xac_daemon_start_locked(ddir, sock, pidfile, compiler, fingerprint)))))
                                )(xac_path_join(ddir, "start.lock"))
                        )(xac_path_join(ddir, "daemon.pid"))
                )(xac_path_join(ddir, "alien.sock"))
        )(xac_compiler_fingerprint(compiler))
    )

# Confirm /proc/<pid>/cmdline is the managed daemon on this socket before waiting for exit or sending SIGTERM.
# !caps: !exec
def xac_stop_managed_daemon(pid_str: str, sock: str) -> bool:
    pid = xac_parse_uint(pid_str)
    return (
        (
            (
                lambda sh_cmd:
                    (
                        lambda ex:
                            al_bool(al_num_eq(head(ex), 0))
                    )(sys_exec(["/bin/sh", "-c", sh_cmd, "_", pid_str, sock], ""))
            )(("PATH=/usr/bin:/bin; " + "is_daemon() { ALIEN_DAEMON_SOCKET=\"$2\" awk 'BEGIN {RS=\"\\0\"} " + "NR==2 {a=$0} NR==3 {b=$0} NR==4 {c=$0} NR==5 {d=$0} " + "END {exit !(NR==5 && a==\"--call\" && b==\"xa-unix-daemon-serve-air\" && c==\"--arg\" && d==ENVIRON[\"ALIEN_DAEMON_SOCKET\"])}' \"/proc/$1/cmdline\" 2>/dev/null; }; " + "wait_daemon() { i=0; while is_daemon \"$1\" \"$2\"; do " + "[ \"$i\" -lt 15 ] || return 1; sleep 0.02; i=$((i+1)); done; }; " + "is_daemon \"$1\" \"$2\" || exit 1; " + "wait_daemon \"$1\" \"$2\" || { is_daemon \"$1\" \"$2\" && kill \"$1\" 2>/dev/null; wait_daemon \"$1\" \"$2\"; }"))
            if (pid > 1)
            else None
        )
        if al_truthy(pid)
        else None
    )

# Under the start lock, send (quit), stop any managed daemon process, and unlink pidfile and socket.
# !caps: (!fs !exec)
def xac_daemon_stop_locked(ddir: str, sock: str, pidfile: str) -> XacResult[Any]:
    sock_st = xac_check_daemon_sock(ddir, sock)
    if al_equal(sock_st, "untrusted"):
        return cons(None, "untrusted daemon socket ownership or symlink")
    else:
        pid = xac_read_trusted_pid(pidfile)
        reply = (xac_ux_rpc_control(sock, "(quit)") if al_equal(sock_st, "ok") else None)
        managed_stopped = xac_stop_managed_daemon(pid, sock)
        if (al_truthy(managed_stopped) or
            al_equal(xac_check_daemon_sock(ddir, sock), "missing") or
            (al_truthy(reply) and (head(reply) is None) and al_equal(tail(reply), "daemon not running"))):
            sys_unlink(pidfile)
            sys_unlink(sock)
            return cons(True, None)
        else:
            return cons(None, "daemon did not stop before the RPC deadline")

# Handle --daemon-stop: lock the daemon directory, shut down the managed daemon cleanly, and report result.
# !caps: (!io !fs !exec !try)
def xac_do_daemon_stop(opts: XacOpts, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "daemon-stop", e, 1, t0)),
        (ddir(xac_resolve_daemon_dir(opts, None)))(),
        (
            lambda sock:
                (
                    lambda pidfile:
                        (
                            lambda lockdir:
                                (
                                    lambda locked:
                                        (
                                            lambda res:
                                                (
                                                    lambda ms:
                                                        ((xac_release_start_lock(lockdir) if al_truthy(locked) else None), (
                                                            xac_err_opts(opts, "daemon-stop", tail(res), 1, t0)
                                                            if (head(res) is None)
                                                            else ((
                                                                print(bytes_concat(["{\"ok\":true,\"stage\":\"daemon-stop\",\"dir\":", xac_json_str(ddir), ",\"ms\":", ms, "}"]))
                                                                if al_truthy(opts.get("json"))
                                                                else print(("Daemon stopped (dir=" + ddir + ") in " + ms + " ms"))
                                                            ), 0)[-1]
                                                        ))[-1]
                                                )(xac_format_ms((sys_time_ns() - t0)))
                                        )((xac_daemon_stop_locked(ddir, sock, pidfile) if al_truthy(locked) else (cons(True, None) if (xac_try_stat(ddir) is None) else cons(None, "timeout waiting for daemon start lock"))))
                                )((xac_acquire_start_lock(lockdir, 100) if al_truthy(xac_try_stat(ddir)) else None))
                        )(xac_path_join(ddir, "start.lock"))
                )(xac_path_join(ddir, "daemon.pid"))
        )(xac_path_join(ddir, "alien.sock"))
    )

# Handle --daemon-status: verify socket ownership, probe (ping), and report running/stopped status.
# !caps: (!io !fs !net !exec !try)
def xac_do_daemon_status(opts: XacOpts, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "daemon-status", e, 1, t0)),
        (ddir(xac_resolve_daemon_dir(opts, None)))(),
        (
            lambda sock:
                (
                    lambda sock_st:
                        (
                            xac_err_opts(opts, "daemon-status", "untrusted daemon socket ownership or symlink", 1, t0)
                            if al_equal(sock_st, "untrusted")
                            else (
                                lambda r:
                                    (
                                        lambda running:
                                            ((print(
                                                bytes_concat(
                                                    [
                                                        "{\"ok\":true,\"stage\":\"daemon-status\",\"running\":",
                                                        ("true" if al_truthy(running) else "false"),
                                                        ",\"sock\":",
                                                        xac_json_str(sock),
                                                        ",\"dir\":",
                                                        xac_json_str(ddir),
                                                        "}"
                                                    ]
                                                )
                                            ) if al_truthy(opts.get("json")) else (print(("Daemon running (sock=" + sock + ", dir=" + ddir + ")")) if al_truthy(running) else print(("Daemon stopped (dir=" + ddir + ")")))), 0)[-1]
                                    )((al_equal(tail(r), "PONG") if al_truthy(head(r)) else None))
                            )((xac_ux_rpc_control(sock, "(ping)") if al_equal(sock_st, "ok") else cons(None, "missing")))
                        )
                )(xac_check_daemon_sock(ddir, sock))
        )(xac_path_join(ddir, "alien.sock"))
    )

# True when .gitattributes exists via lstat but is a symlink or not a regular file.
# !caps: (!fs-ro !try)
def xac_gitattributes_unsafe_p() -> bool:
    st = xac_try_lstat(".gitattributes")
    return (al_bool((not (st is None))) and al_bool((not al_num_eq((nth(2, st) & 61440), 32768))))

# The new content is built in a fresh O_EXCL temp file (mktemp) in the same directory and
# rename(2)d over .gitattributes, so a symlink/hardlink swapped in at .gitattributes is
# replaced, never written through.  Preserves the original mode; refuses a read-only file.
# Returns the sys-exec result (rc out err); rc 0 = success.
# !caps: !exec
def xac_ensure_gitattributes(attr_line: str) -> list[Any]:
    ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            ("PATH=/usr/bin:/bin; " + xac_sh_portable_fns() + "if [ -L .gitattributes ]; then exit 1; fi; if [ -e .gitattributes ] && grep -qxF -- \"$1\" .gitattributes 2>/dev/null; then exit 0; fi; if [ -e .gitattributes ] && [ ! -w .gitattributes ]; then echo \".gitattributes is not writable\" >&2; exit 1; fi; t=$(mktemp ./.gitattributes.XXXXXX) || exit 1; if [ -f .gitattributes ]; then cat .gitattributes > \"$t\" || { rm -f \"$t\"; exit 1; }; if [ -s \"$t\" ] && [ \"$(tail -c 1 \"$t\" | od -An -tx1 | tr -d ' ')\" != 0a ]; then printf '\\n' >> \"$t\"; fi; fi; printf '%s\\n' \"$1\" >> \"$t\" && { if [ -f .gitattributes ]; then cp_mode .gitattributes \"$t\"; else chmod -- 644 \"$t\"; fi; } && mv_t \"$t\" .gitattributes || { rm -f \"$t\"; exit 1; }"),
            "_",
            attr_line
        ],
        ""
    )
    return ex

# Check whether the current working directory is inside a Git work tree.
# !caps: !exec
def xac_in_git_work_tree_p() -> bool:
    ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; [ \"$(git rev-parse --is-inside-work-tree 2>/dev/null)\" = true ]"
        ],
        ""
    )
    return al_bool(al_num_eq(nth(0, ex), 0))

# Handle --setup-git-diff: configure diff.alien.textconv with a canonical render path and safely update .gitattributes.
# !caps: (!io !fs !exec !try)
def xac_do_setup_git_diff(opts: XacOpts, self_dir: str, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "setup-git-diff", e, 1, t0)),
        (render_bin0(xac_resolve_render_bin(opts, self_dir)))(),
        (
            lambda render_bin:
                (
                    lambda lang:
                        (
                            lambda textconv:
                                (
                                    lambda attr_line:
                                        (
                                            lambda dry:
                                                (xac_err_opts(
                                                    opts,
                                                    "setup-git-diff",
                                                    ("refusing to store a non-absolute render path in git config: " + render_bin0),
                                                    1,
                                                    t0
                                                ) if ((render_bin is None) or (not al_truthy(xac_abs_path_p(render_bin)))) else (xac_err_opts(
                                                    opts,
                                                    "setup-git-diff",
                                                    ".gitattributes is a symlink or not a regular file; refusing to modify it",
                                                    1,
                                                    t0
                                                ) if al_truthy(xac_gitattributes_unsafe_p()) else (xac_err_opts(
                                                    opts,
                                                    "setup-git-diff",
                                                    "not inside a git work tree (run --setup-git-diff from within a git repository); nothing was written",
                                                    1,
                                                    t0
                                                ) if ((not al_truthy(dry)) and (not al_truthy(xac_in_git_work_tree_p()))) else ((
                                                    lambda ms:
                                                        ((
                                                            print(
                                                                bytes_concat(
                                                                    [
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
                                                            )
                                                            if al_truthy(opts.get("json"))
                                                            else (print(("Would run: git config diff.alien.textconv \"" + textconv + "\"")), print(("Would ensure .gitattributes contains: " + attr_line)))[-1]
                                                        ), 0)[-1]
                                                )(xac_format_ms((sys_time_ns() - t0))) if al_truthy(dry) else (
                                                    lambda ga:
                                                        (
                                                            xac_err_opts(
                                                                opts,
                                                                "setup-git-diff",
                                                                xac_pick_err_msg(nth(1, ga), nth(2, ga), "failed to update .gitattributes"),
                                                                1,
                                                                t0
                                                            )
                                                            if (not al_num_eq(nth(0, ga), 0))
                                                            else (
                                                                lambda ex:
                                                                    (
                                                                        lambda rc:
                                                                            (
                                                                                lambda out:
                                                                                    (
                                                                                        lambda err:
                                                                                            (
                                                                                                xac_err_opts(
                                                                                                    opts,
                                                                                                    "setup-git-diff",
                                                                                                    xac_pick_err_msg(out, err, "git config diff.alien.textconv failed"),
                                                                                                    xac_norm_rc(rc),
                                                                                                    t0
                                                                                                )
                                                                                                if (not al_num_eq(rc, 0))
                                                                                                else (
                                                                                                    lambda ms:
                                                                                                        ((
                                                                                                            print(
                                                                                                                bytes_concat(
                                                                                                                    [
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
                                                                                                            )
                                                                                                            if al_truthy(opts.get("json"))
                                                                                                            else (print(("Configured git diff.alien.textconv -> " + textconv)), print(("Ensured .gitattributes contains: " + attr_line)))[-1]
                                                                                                        ), 0)[-1]
                                                                                                )(xac_format_ms((sys_time_ns() - t0)))
                                                                                            )
                                                                                    )(nth(2, ex))
                                                                            )(nth(1, ex))
                                                                    )(nth(0, ex))
                                                            )(sys_exec(["git", "config", "diff.alien.textconv", textconv], ""))
                                                        )
                                                )(xac_ensure_gitattributes(attr_line))))))
                                        )(al_bool((not (opts.get("dry-run") is None))))
                                )("*.aln diff=alien")
                        )((xac_sh_quote(render_bin) + " --lang " + xac_sh_quote(lang) + " --file"))
                )(opts.get("setup-git-diff"))
        )(xac_realpath(render_bin0))
    )

# Reject --caps and --check-contracts when invoked in a mode that does not enforce them.
def xac_unsupported_sec_flags_err(opts: XacOpts, mode: str) -> Any:
    if (not (opts.get("caps") is None)):
        return (mode + " does not support --caps")
    elif al_truthy(opts.get("check-contracts")):
        return (mode + " does not support --check-contracts")
    else:
        return None

# Reject compiler flags (--caps, --check-contracts, --shake, --profile, --trace, --minos, --sdk-version, --lib-prefix,
# or non-x86-64-linux --acr) unsupported by XAO linker mode.
def xac_unsupported_xao_flags_err(opts: XacOpts, mode: str) -> Any:
    sec_err = xac_unsupported_sec_flags_err(opts, mode)
    if (not (sec_err is None)):
        return sec_err
    elif (al_truthy(opts.get("acr")) and (not al_equal(xac_xao_link_target(opts), "x86_64-linux"))):
        return (mode + " does not support --acr for non-x86-64-linux targets")
    elif (al_truthy(opts.get("acr")) and al_truthy(opts.get("acr-rt-qos"))):
        return (mode + " does not support --acr-rt-qos")
    elif al_truthy(opts.get("shake")):
        return (mode + " does not support --shake")
    elif al_truthy(opts.get("profile")):
        return (mode + " does not support --profile / --profile-json")
    elif (not (opts.get("trace") is None)):
        return (mode + " does not support --trace")
    elif (not (opts.get("minos") is None)):
        return (mode + " does not support --minos")
    elif (not (opts.get("sdk-version") is None)):
        return (mode + " does not support --sdk-version")
    elif (not (opts.get("lib-prefix") is None)):
        return (mode + " does not support --lib-prefix")
    elif (not (opts.get("lib-tc") is None)):
        return (mode + " does not support --lib-tc")
    elif al_truthy(opts.get("win64-leaf-tier2")):
        return (mode + " does not support --win64-leaf-tier2")
    elif al_truthy(opts.get("freestanding")):
        return (mode + " does not support --freestanding")
    else:
        return None

# Build the Alien expression that unpacks validated --args and appends optional --file-arg/--aln-file-arg values.
def xac_sjit_args_expr(farg_snap: Any, has_lfarg: bool) -> str:
    e0 = "(if (and (pairp raw-args) (null (cdr raw-args)) (let ((a0 (car raw-args))) (or (null a0) (and (pairp a0) (xac-proper-list-p a0))))) (car raw-args) (error \"invalid --args: expected single proper list\"))"
    e1 = (
        e0
        if (farg_snap is None)
        else ("(append " + e0 + " (list (read-file " + xac_lisp_str(farg_snap) + ")))")
    )
    e2 = (e1 if (has_lfarg is None) else ("(append " + e1 + " (list lfval))"))
    return e2

# Generate the temporary Alien driver module invoking xa-jit-sandbox or xa-jit-sandbox-isolated (Tier-2 seccomp).
def xac_sjit_driver_src(farg_snap: Any, has_lfarg: bool, fn_name: str, caps_str: str, max_bytes: str, max_steps: str, timeout_ms: str, safe_jit: bool) -> str:
    args_expr = xac_sjit_args_expr(farg_snap, has_lfarg)
    hdr = ("(xac-safe-jit-run b c r)" if (al_truthy(safe_jit) and al_truthy(has_lfarg)) else ("(xac-safe-jit-run b r)" if al_truthy(safe_jit) else ("(xac-safe-jit-run a b c r)" if al_truthy(has_lfarg) else "(xac-safe-jit-run a b r)")))
    prog_param = ("(src-str str)" if al_truthy(safe_jit) else "(forms (list a))")
    params = (
        ("(" + prog_param + " (raw-args (list (list b))) (lfval (list c)))")
        if al_truthy(has_lfarg)
        else ("(" + prog_param + " (raw-args (list (list b))))")
    )
    caps_ann = ("!jit" if (farg_snap is None) else "(!jit !fs-ro)")
    sb_call = (
        ("(xa-jit-sandbox-isolated src-str " + xac_lisp_str(fn_name) + " args \"none\" " + max_bytes + " " + max_steps + " " + timeout_ms + ")")
        if al_truthy(safe_jit)
        else ("(xa-jit-sandbox forms " + xac_lisp_str(fn_name) + " args " + xac_lisp_str(caps_str) + " " + max_bytes + " " + max_steps + ")")
    )
    return bytes_concat(
        [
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

# Report whether the host kernel runs natively on AArch64 (`uname -m` is aarch64 or arm64).
# !caps: !exec
def xac_jit_host_a64_p() -> bool:
    ex = sys_exec(["uname", "-m"], "")
    m = (xac_trim(nth(1, ex)) if al_num_eq(nth(0, ex), 0) else "")
    return (al_equal(m, "aarch64") or al_equal(m, "arm64"))

# Report whether the host OS kernel is Darwin (`uname -s` is Darwin).
# !caps: !exec
def xac_host_darwin_p() -> bool:
    ex = sys_exec(["uname", "-s"], "")
    s = (xac_trim(nth(1, ex)) if al_num_eq(nth(0, ex), 0) else "")
    return al_equal(s, "Darwin")

# Report whether this CLI runs on a macOS Apple Silicon host: a zero-fork stat of the macOS SystemVersion.plist
# gates the `uname -sm` check, so a Linux host only pays one failed stat and never forks.
# !caps: (!fs-ro !exec !try)
def xac_host_macos_arm64_p() -> bool:
    return (
        (
            lambda ex:
                (al_bool(al_num_eq(nth(0, ex), 0)) and al_equal(xac_trim(nth(1, ex)), "Darwin arm64"))
        )(sys_exec(["uname", "-sm"], ""))
        if al_truthy(xac_regular_file_p("/System/Library/CoreServices/SystemVersion.plist"))
        else None
    )

# True when opts describe a source build (a --file/--aln-manifest input with no non-compile mode such as --fmt,
# --lean, --verify, --emit-air or --jit-aln), the only invocations whose default target follows the host.
# local
def xac_source_build_p(opts: XacOpts) -> bool:
    return (
        (al_bool((not (opts.get("file") is None))) or al_bool((not (opts.get("manifest") is None)))) and
        (al_bool((opts.get("help") is None)) and al_bool((xac_active_non_compile_flag(opts) is None)))
    )

# Native macOS Apple Silicon host defaults: a source build without --target targets aarch64-apple-darwin, and an
# aarch64-apple-darwin build links through host clang: --bin/--out-elf <path> becomes --link-exe <path>, and a build
# without any output flag links a private temporary executable (`darwin-tmp-link`; run under --run or --acr, then
# removed). Linux hosts and explicit non-Darwin targets keep their options unchanged.
# !caps: (!fs-ro !exec !try)
def xac_host_darwin_opts(opts: XacOpts) -> XacOpts:
    tgt = opts.get("target")
    if ((not al_truthy(xac_source_build_p(opts))) or
        (not ((tgt is None) or al_equal(tgt, "aarch64-apple-darwin"))) or
        (not al_truthy(xac_host_macos_arm64_p()))):
        return opts
    else:
        o1 = (map_put(opts, "target", "aarch64-apple-darwin") if (tgt is None) else opts)
        if al_truthy(o1.get("lib")):
            return o1
        elif ((not (o1.get("bin") is None)) and al_num_eq(xac_output_mode_count(o1), 1)):
            return map_put(map_del(o1, "bin"), "link-exe", o1.get("bin"))
        elif al_num_eq(xac_output_mode_count(o1), 0):
            return map_put(o1, "darwin-tmp-link", True)
        else:
            return o1

# Apply `xac-host-darwin-opts` to a successful option parse, passing parse errors through unchanged.
# !caps: (!fs-ro !exec !try)
def xac_host_darwin_result(r: XacResult[Any]) -> XacResult[Any]:
    if al_truthy(head(r)):
        return cons(True, xac_host_darwin_opts(tail(r)))
    else:
        return r

# Validate a PATH-discovered helper before exec: absolute, regular, executable and free of control characters, then
# `chk_hit`: neither it nor its directory is world-writable, every ancestor of the path and of its readlink -f target
# passes `anc_ok`, and entries under $HOME are owned by the current user.
# !caps: (!fs-ro !exec !try)
def xac_jit_safe_exec_p(path: Any) -> bool:
    if ((not stringp(path)) or
        (not al_truthy(xac_abs_path_p(path))) or
        (not al_truthy(xac_regular_file_p(path))) or
        (not al_truthy(xac_executable_p(path))) or
        al_truthy(xac_has_bad_path_ctrl_p(path))):
        return None
    else:
        return al_bool(al_num_eq(nth(0, sys_exec(["/bin/sh", "-c", (xac_sh_trust_fns() + "; chk_hit \"$1\""), "_", path], "")), 0))

# Locate one qemu binary: a system bin dir or verified ~/.local/bin first, else the first vetted absolute-$PATH hit
# (`path_hit`) that also passes `xac-jit-safe-exec-p`; nil when absent or unsafe.
# !caps: (!fs-ro !exec !try)
def xac_jit_find_qemu_one(name: str) -> Any:
    q1 = xac_resolve_ext_bin(name)
    if (al_truthy(xac_abs_path_p(q1)) and
        al_truthy(xac_regular_file_p(q1)) and
        al_truthy(xac_executable_p(q1))):
        return q1
    else:
        ex = sys_exec(["/bin/sh", "-c", (xac_sh_trust_fns() + "; path_hit \"$1\""), "_", name], "")
        q2 = (nth(1, ex) if al_num_eq(nth(0, ex), 0) else None)
        if al_truthy(xac_jit_safe_exec_p(q2)):
            return q2
        else:
            return None

# Locate qemu-aarch64 (or qemu-aarch64-static) used to run AArch64 compiler binaries on non-AArch64 hosts.
# !caps: (!fs-ro !exec !try)
def xac_jit_find_qemu() -> Any:
    q1 = xac_jit_find_qemu_one("qemu-aarch64")
    if (not (q1 is None)):
        return q1
    else:
        return xac_jit_find_qemu_one("qemu-aarch64-static")

# Read a little-endian u16 at `off` of a raw byte string.
def xac_jit_u16_at(raw, off: int) -> int:
    return (al_at(raw, off) | al_wrap((al_at(raw, al_wrap((off + 1))) << 8)))

# Read a little-endian u64 at `off`, returning -1 for values >= 2^60 (never valid ELF offsets or sizes here).
def xac_jit_u64_at(raw, off: int) -> int:
    lo = bytes_u32_at(raw, off)
    hi = bytes_u32_at(raw, al_wrap((off + 4)))
    if (hi < 268435456):
        return al_wrap((lo + al_wrap((hi << 32))))
    else:
        return -1

# Round a note field size up to the ELF 4-byte note alignment.
def xac_jit_align4(n: int) -> int:
    r = (n & 3)
    if al_num_eq(r, 0):
        return n
    else:
        return al_wrap((n + al_wrap((4 - r))))

# Collect `(file-start . file-end)` ranges of non-empty PT_LOAD segments, or 'invalid when any PT_LOAD lies
# outside the file or has memsz < filesz.
def xac_jit_collect_loads(raw, flen: int, phoff: int, i: int, phnum: int, acc):
    if (i >= phnum):
        return acc
    else:
        ph = al_wrap((phoff + al_wrap((i * 56))))
        pty = bytes_u32_at(raw, ph)
        if al_num_eq(pty, 1):
            poff = xac_jit_u64_at(raw, al_wrap((ph + 8)))
            pfsz = xac_jit_u64_at(raw, al_wrap((ph + 32)))
            pmsz = xac_jit_u64_at(raw, al_wrap((ph + 40)))
            if ((poff < 0) or (pfsz < 0) or (pmsz < pfsz) or (poff > flen) or (pfsz > al_wrap((flen - poff)))):
                return sym("invalid")
            else:
                return xac_jit_collect_loads(raw, flen, phoff, al_wrap((i + 1)), phnum, (cons(cons(poff, al_wrap((poff + pfsz))), acc) if (pfsz > 0) else acc))
        else:
            return xac_jit_collect_loads(raw, flen, phoff, al_wrap((i + 1)), phnum, acc)

# True iff the file range [lo, hi) lies entirely inside one collected PT_LOAD range.
def xac_jit_in_loads_p(lo: int, hi: int, loads) -> bool:
    if (loads is None):
        return None
    elif ((lo >= head(head(loads))) and (hi <= tail(head(loads)))):
        return True
    else:
        return xac_jit_in_loads_p(lo, hi, tail(loads))

# Walk the ELF notes in [pos, end) for the `ALIEN_AIR_1` JIT capability note (type 0x41495201) whose descriptor
# matches the ELF machine: 'm4b-x64-jit (EM_X86_64) or 'a64-air-jit (EM_AARCH64); nil if none is present.
def xac_jit_scan_note_entries(raw, pos: int, end: int, emach: int) -> Any:
    if (al_wrap((pos + 12)) > end):
        return None
    else:
        nsz = bytes_u32_at(raw, pos)
        dsz = bytes_u32_at(raw, al_wrap((pos + 4)))
        nty = bytes_u32_at(raw, al_wrap((pos + 8)))
        if ((nsz > 1024) or (dsz > 4096)):
            return None
        else:
            npad = xac_jit_align4(nsz)
            dpad = xac_jit_align4(dsz)
            nxt = al_wrap((al_wrap((pos + 12)) + al_wrap((npad + dpad))))
            if ((nxt <= pos) or (nxt > end)):
                return None
            elif (al_num_eq(nty, 1095324161) and
                al_num_eq(nsz, 12) and
                al_num_eq(dsz, 16) and
                al_equal(al_sub(raw, al_wrap((pos + 12)), al_wrap((pos + 24))), ("ALIEN_" + "AIR_1" + bytes_byte(0)))):
                desc = al_sub(raw, al_wrap((pos + 24)), al_wrap((pos + 40)))
                if (al_num_eq(emach, 62) and al_equal(desc, ("M4B_X64_" + "JIT_V01" + bytes_byte(0)))):
                    return sym("m4b-x64-jit")
                elif (al_num_eq(emach, 183) and al_equal(desc, ("A64_AIR_" + "JIT_V01" + bytes_byte(0)))):
                    return sym("a64-air-jit")
                else:
                    return xac_jit_scan_note_entries(raw, nxt, end, emach)
            else:
                return xac_jit_scan_note_entries(raw, nxt, end, emach)

# Scan every PT_NOTE program header lying inside a PT_LOAD segment for the AIR JIT capability note.
def xac_jit_scan_note_phdrs(raw, flen: int, phoff: int, i: int, phnum: int, loads, emach: int) -> Any:
    if (i >= phnum):
        return None
    else:
        ph = al_wrap((phoff + al_wrap((i * 56))))
        pty = bytes_u32_at(raw, ph)
        if al_num_eq(pty, 4):
            poff = xac_jit_u64_at(raw, al_wrap((ph + 8)))
            pfsz = xac_jit_u64_at(raw, al_wrap((ph + 32)))
            pmsz = xac_jit_u64_at(raw, al_wrap((ph + 40)))
            hit = (
                xac_jit_scan_note_entries(raw, poff, al_wrap((poff + pfsz)), emach)
                if ((poff >= 64) and
                    (pfsz >= 12) and
                    (pfsz <= 65536) and
                    (pmsz >= pfsz) and
                    (poff <= flen) and
                    (pfsz <= al_wrap((flen - poff))) and
                    al_truthy(xac_jit_in_loads_p(poff, al_wrap((poff + pfsz)), loads)))
                else None
            )
            if (not (hit is None)):
                return hit
            else:
                return xac_jit_scan_note_phdrs(raw, flen, phoff, al_wrap((i + 1)), phnum, loads, emach)
        else:
            return xac_jit_scan_note_phdrs(raw, flen, phoff, al_wrap((i + 1)), phnum, loads, emach)

# Structurally inspect a static ELF64 LE executable (ET_EXEC, EV_CURRENT, 64-byte header) and return (e_machine .
# note-kind) where note-kind is the AIR JIT capability found via PT_NOTE (or nil); (0 . nil) for unreadable, non-ELF
# or malformed files. Marker bytes appended to a file or stored in user data never count: only a bounded PT_NOTE
# inside a PT_LOAD does.
# !caps: (!fs-ro !try)
def xac_jit_inspect_bin(path: str) -> tuple[int, Any]:
    if ((not al_truthy(xac_regular_file_p(path))) or (xac_file_size(path) > 268435456)):
        return cons(0, None)
    else:
        tr = xa_try((lambda : mmap_file(path)))
        if (vecp(tr) and (al_len(tr) >= 2) and al_eq(al_at(tr, 0), sym("ok"))):
            raw = al_at(tr, 1)
            flen = (al_len(raw) if stringp(raw) else 0)
            if ((flen >= 64) and
                al_num_eq(al_at(raw, 0), 127) and
                al_num_eq(al_at(raw, 1), 69) and
                al_num_eq(al_at(raw, 2), 76) and
                al_num_eq(al_at(raw, 3), 70) and
                al_num_eq(al_at(raw, 4), 2) and
                al_num_eq(al_at(raw, 5), 1) and
                al_num_eq(al_at(raw, 6), 1)):
                etype = xac_jit_u16_at(raw, 16)
                emach = xac_jit_u16_at(raw, 18)
                phoff = xac_jit_u64_at(raw, 32)
                phent = xac_jit_u16_at(raw, 54)
                phnum = xac_jit_u16_at(raw, 56)
                if (al_num_eq(etype, 2) and
                    al_num_eq(bytes_u32_at(raw, 20), 1) and
                    al_num_eq(xac_jit_u16_at(raw, 52), 64) and
                    al_num_eq(phent, 56) and
                    (phnum >= 1) and
                    (phnum <= 128) and
                    (phoff >= 64) and
                    (phoff <= flen) and
                    (al_wrap((phnum * 56)) <= al_wrap((flen - phoff)))):
                    loads = xac_jit_collect_loads(raw, flen, phoff, 0, phnum, None)
                    if (al_eq(loads, sym("invalid")) or (loads is None)):
                        return cons(0, None)
                    else:
                        return cons(emach, xac_jit_scan_note_phdrs(raw, flen, phoff, 0, phnum, loads, emach))
                else:
                    return cons(0, None)
            else:
                return cons(0, None)
        else:
            return cons(0, None)

# Resolve the JIT compiler: an explicit --compiler wins; otherwise prefer an `alt-name` build (e.g.
# alien-compiler-a64) next to the CLI's real executable, or on an absolute $PATH entry when it passes
# `xac-jit-safe-exec-p`, before the default alien-compiler.
# !caps: (!fs-ro !exec !try)
def xac_jit_resolve_comp_for(opts: XacOpts, self_dir: str, alt_name: Any) -> XacResult[str]:
    if ((opts.get("compiler") is None) and stringp(alt_name)):
        sib = xac_probe_exec(xac_join_all(xac_real_self_dir(self_dir), [alt_name]))
        hit = (
            (lambda ph: (ph if al_truthy(xac_jit_safe_exec_p(ph)) else None))(xac_which(alt_name))
            if (sib is None)
            else sib
        )
        if (hit is None):
            return xac_resolve_compiler(opts, self_dir)
        else:
            return cons(True, hit)
    else:
        return xac_resolve_compiler(opts, self_dir)

# Absolute, symlink-resolved form of a compiler path for running it under qemu-aarch64, whose option parser would
# otherwise take a relative path such as `-x/comp` for a flag; the path itself when it cannot be resolved.
# !caps: (!fs-ro !try)
def xac_jit_abs_comp(comp: str) -> str:
    rp = xac_realpath(comp)
    if (stringp(rp) and al_truthy(xac_abs_path_p(rp))):
        return rp
    else:
        return comp

# Resolve how to run a --jit-aln compiler as (exec-prefix . compiler): AArch64 targets need an AArch64 AIR binary
# carrying the A64 JIT note (through qemu-aarch64 off-host); x86-64 needs a compiler carrying the M4B x86-64 JIT note.
# !caps: (!fs-ro !exec !try)
def xac_jit_resolve_runner(opts: XacOpts, self_dir: str) -> XacResult[Any]:
    if al_truthy(xac_a64_target_p(opts)):
        host_a64 = xac_jit_host_a64_p()
        qbin = (None if al_truthy(host_a64) else xac_jit_find_qemu())
        if ((not al_truthy(host_a64)) and (qbin is None)):
            return cons(None, "--jit-aln --target aarch64-linux requires qemu-aarch64 on this host (not found)")
        else:
            cr = xac_jit_resolve_comp_for(opts, self_dir, "alien-compiler-a64")
            if (head(cr) is None):
                return cr
            else:
                comp = tail(cr)
                info = xac_jit_inspect_bin(comp)
                if al_eq(tail(info), sym("a64-air-jit")):
                    if (qbin is None):
                        return cons(True, cons(None, comp))
                    else:
                        return cons(True, cons([qbin], xac_jit_abs_comp(comp)))
                elif al_num_eq(head(info), 183):
                    return cons(
                        None,
                        ("--jit-aln --target aarch64-linux requires a JIT-capable AArch64 AIR compiler binary (missing A64 AIR JIT ELF note in: " + comp + ")")
                    )
                else:
                    return cons(
                        None,
                        ("--jit-aln --target aarch64-linux requires an AArch64 AIR compiler binary (pass --compiler <aarch64-compiler>; got non-AArch64 binary: " + comp + ")")
                    )
    else:
        cr = xac_resolve_compiler(opts, self_dir)
        if (head(cr) is None):
            return cr
        else:
            comp = tail(cr)
            if al_eq(tail(xac_jit_inspect_bin(comp)), sym("m4b-x64-jit")):
                return cons(True, cons(None, comp))
            else:
                return cons(
                    None,
                    ("--jit-aln requires a JIT-capable x86-64 compiler binary (missing M4B x86-64 JIT ELF note in: " + comp + ")")
                )

# Snapshot inputs into a private temp dir, execute the generated Tier-1/Tier-2 JIT sandbox driver (behind `exec-pfx`,
# e.g. qemu-aarch64, when non-nil), and format output.
# !caps: (!io !fs !exec !try)
def xac_sjit_run_driver(opts: XacOpts, exec_pfx: XacStrlist, compiler: str, jit_path: str, io_pack: list[Any], fn_name: str, caps_str: str, max_bytes: str, max_steps: str, timeout_ms: str, safe_jit: bool, t0: int) -> int:
    return xac_let_ok_with(
        e(xac_err_opts(opts, "jit", e, 1, t0)),
        tmp_dir(xac_mktemp_dir("xa_cli_sjit"))(),
        (
            lambda input_path:
                (
                    lambda driver_path:
                        (
                            lambda src:
                                (
                                    lambda args_src:
                                        (
                                            lambda args_body:
                                                (
                                                    lambda farg_data:
                                                        (
                                                            lambda lfarg_data:
                                                                (
                                                                    lambda wrapped_args:
                                                                        (
                                                                            lambda has_farg:
                                                                                (
                                                                                    lambda has_lfarg:
                                                                                        (
                                                                                            lambda farg_snap:
                                                                                                (
                                                                                                    lambda lfarg_snap:
                                                                                                        (
                                                                                                            lambda _w1:
                                                                                                                (
                                                                                                                    lambda _w1b:
                                                                                                                        (
                                                                                                                            lambda _w1c:
                                                                                                                                (
                                                                                                                                    lambda drv:
                                                                                                                                        (
                                                                                                                                            lambda _w3:
                                                                                                                                                (
                                                                                                                                                    lambda in_flag:
                                                                                                                                                        (
                                                                                                                                                            lambda r0:
                                                                                                                                                                (
                                                                                                                                                                    lambda r0b:
                                                                                                                                                                        (
                                                                                                                                                                            lambda r1:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda r2:
                                                                                                                                                                                        (
                                                                                                                                                                                            lambda r3:
                                                                                                                                                                                                (
                                                                                                                                                                                                    lambda gcsz_s:
                                                                                                                                                                                                        (
                                                                                                                                                                                                            lambda r4:
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    lambda r5:
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            lambda r6:
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    lambda cmd:
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            lambda ex:
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    lambda _rm:
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            lambda rc:
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    lambda out:
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            lambda err:
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    lambda nrc:
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            lambda mode_s:
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        (print(
                                                                                                                                                                                                                                                                                                            bytes_concat(
                                                                                                                                                                                                                                                                                                                [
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
                                                                                                                                                                                                                                                                                                        ), 0)[-1]
                                                                                                                                                                                                                                                                                                        if al_num_eq(rc, 0)
                                                                                                                                                                                                                                                                                                        else xac_emit_json_err_fn(
                                                                                                                                                                                                                                                                                                            "jit",
                                                                                                                                                                                                                                                                                                            xac_pick_err_msg(out, err, "JIT sandbox execution failed"),
                                                                                                                                                                                                                                                                                                            fn_name,
                                                                                                                                                                                                                                                                                                            nrc,
                                                                                                                                                                                                                                                                                                            t0
                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                                    if al_truthy(opts.get("json"))
                                                                                                                                                                                                                                                                                                    else (xac_forward_io(out, err), nrc)[-1]
                                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                                        )(("safe-jit" if al_truthy(safe_jit) else "sandbox"))
                                                                                                                                                                                                                                                                                )(xac_norm_rc(rc))
                                                                                                                                                                                                                                                                        )(nth(2, ex))
                                                                                                                                                                                                                                                                )(nth(1, ex))
                                                                                                                                                                                                                                                        )(nth(0, ex))
                                                                                                                                                                                                                                                )(xac_rm_temp_dir(tmp_dir))
                                                                                                                                                                                                                                        )(sys_exec(cmd, ""))
                                                                                                                                                                                                                                )(reverse(r6))
                                                                                                                                                                                                                        )(xac_push_opt_flag(r5, "--strict-types", opts.get("strict-types")))
                                                                                                                                                                                                                )(xac_push_opt_flag(r4, "--no-typecheck", opts.get("no-typecheck")))
                                                                                                                                                                                                        )((xac_push_opt_kv(r3, "--gc-size", gcsz_s) if al_truthy(xac_pos_uint_str(gcsz_s)) else r3))
                                                                                                                                                                                                )(opts.get("gc-size"))
                                                                                                                                                                                        )(xac_push_opt_flag(r2, "--gc-stats", opts.get("gc-stats")))
                                                                                                                                                                                )(xac_push_opt_flag(r1, "--format-program", opts.get("format-program")))
                                                                                                                                                                        )(xac_push_opt_flag(r0b, "--raw", opts.get("raw")))
                                                                                                                                                                )((xac_push_opt_kv(r0, "--aln-file-arg", lfarg_snap) if al_truthy(has_lfarg) else r0))
                                                                                                                                                        )(reverse(
                                                                                                                                                                append(
                                                                                                                                                                    exec_pfx,
                                                                                                                                                                    [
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
                                                                                                                                                            ))
                                                                                                                                                )(("--file-arg" if al_truthy(safe_jit) else "--aln-file-arg"))
                                                                                                                                        )(write_file(driver_path, drv))
                                                                                                                                )(xac_sjit_driver_src(farg_snap, has_lfarg, fn_name, caps_str, max_bytes, max_steps, timeout_ms, safe_jit))
                                                                                                                        )((write_file(lfarg_snap, lfarg_data) if al_truthy(has_lfarg) else None))
                                                                                                                )((write_file(farg_snap, farg_data) if al_truthy(has_farg) else None))
                                                                                                        )(write_file(input_path, src))
                                                                                                )((xac_path_join(tmp_dir, "aln_file_arg.aln") if al_truthy(has_lfarg) else None))
                                                                                        )((xac_path_join(tmp_dir, "file_arg.dat") if al_truthy(has_farg) else None))
                                                                                )(al_bool((not (lfarg_data is None))))
                                                                        )(al_bool((not (farg_data is None))))
                                                                )((("((" + args_body + "\n))") if al_truthy(args_body) else "((nil))"))
                                                        )(nth(3, io_pack))
                                                )(nth(2, io_pack))
                                        )((
                                                (
                                                    lambda sb:
                                                        (al_sub(args_src, sb, al_len(args_src)) if (sb > 0) else args_src)
                                                )(xac_skip_shebang(args_src, al_len(args_src)))
                                                if al_truthy(args_src)
                                                else None
                                            ))
                                )(nth(1, io_pack))
                        )(nth(0, io_pack))
                )(xac_path_join(tmp_dir, "driver.aln"))
        )(xac_path_join(tmp_dir, "input.aln"))
    )

# Handle --jit-aln with --sandbox or --safe-jit: enforce size/limit/caps guards, read inputs, and launch the sandbox driver.
# !caps: (!io !fs !exec !try)
def xac_do_jit_sandboxed(opts: XacOpts, self_dir: str, safe_jit: bool, t0: int) -> int:
    caps_str = al_map_get_or(opts, "caps", "none")
    max_bytes = al_map_get_or(opts, "max-bytes", "4194304")
    max_steps = al_map_get_or(opts, "max-steps", "1000000")
    timeout_ms = al_map_get_or(opts, "timeout-ms", "5000")
    fn_name = al_map_get_or(opts, "run", "main")
    jit_path = opts.get("jit-aln")
    args_raw = opts.get("args")
    farg = opts.get("file-arg")
    lfarg = opts.get("aln-file-arg")
    if al_truthy(opts.get("check-contracts")):
        return xac_err_opts(
            opts,
            "jit",
            "--jit-aln --sandbox/--safe-jit does not support --check-contracts",
            1,
            t0
        )
    elif (al_truthy(safe_jit) and (not al_equal(caps_str, "none"))):
        return xac_err_opts(opts, "jit", "--safe-jit requires --caps none (fail closed)", 1, t0)
    elif (not (al_truthy(xac_eval_limit_ok_p(max_bytes)) and
        al_truthy(xac_eval_limit_ok_p(max_steps)) and
        al_truthy(xac_eval_limit_ok_p(timeout_ms)))):
        return xac_err_opts(
            opts,
            "jit",
            "--max-bytes, --max-steps, and --timeout-ms must be positive decimal integers (at most 18 digits)",
            1,
            t0
        )
    elif (al_num_eq(al_len(fn_name), 0) or
        al_truthy(xac_has_bad_ctrl_p(fn_name)) or
        al_truthy(xac_has_bad_ctrl_p(caps_str)) or
        al_truthy(xac_has_bad_ctrl_p(jit_path)) or
        al_truthy(xac_has_bad_ctrl_p(args_raw)) or
        al_truthy(xac_has_bad_ctrl_p(farg)) or
        al_truthy(xac_has_bad_ctrl_p(lfarg))):
        return xac_err_opts(
            opts,
            "jit",
            "unsafe control character or empty function name in safe-jit input",
            1,
            t0
        )
    elif ((not (args_raw is None)) and (al_len(args_raw) > 1048576)):
        return xac_err_opts(opts, "jit", "--args exceeds 1048576 byte limit", 1, t0)
    elif (not al_truthy(xac_regular_file_p(jit_path))):
        return xac_err_opts(opts, "jit", ("JIT input file not found: " + jit_path), 1, t0)
    elif (xac_file_size(jit_path) > 1048576):
        return xac_err_opts(opts, "jit", ("JIT input file exceeds 1048576 byte limit: " + jit_path), 1, t0)
    elif ((not (farg is None)) and
        ((not al_truthy(xac_regular_file_p(farg))) or (xac_file_size(farg) > 1048576))):
        return xac_err_opts(opts, "jit", ("--file-arg missing or exceeds 1048576 byte limit: " + farg), 1, t0)
    elif ((not (lfarg is None)) and
        ((not al_truthy(xac_regular_file_p(lfarg))) or (xac_file_size(lfarg) > 1048576))):
        return xac_err_opts(opts, "jit", ("--aln-file-arg missing or exceeds 1048576 byte limit: " + lfarg), 1, t0)
    else:
        return xac_let_ok_with(
            e(xac_err_opts(opts, "jit", e, 1, t0)),
            args_src(xac_validate_args(args_raw))(
                runner(xac_jit_resolve_runner(opts, self_dir)),
                src(xac_try_read_file(jit_path)),
                farg_data((cons(True, None) if (farg is None) else xac_try_read_file(farg))),
                lfarg_data((cons(True, None) if (lfarg is None) else xac_try_read_file(lfarg)))
            ),
            (xac_err_opts(opts, "jit", ("JIT input file exceeds 1048576 byte limit: " + jit_path), 1, t0) if (al_len(src) > 1048576) else (xac_err_opts(opts, "jit", ("--file-arg exceeds 1048576 byte limit: " + farg), 1, t0) if ((not (farg_data is None)) and (al_len(farg_data) > 1048576)) else (xac_err_opts(opts, "jit", ("--aln-file-arg exceeds 1048576 byte limit: " + lfarg), 1, t0) if ((not (lfarg_data is None)) and (al_len(lfarg_data) > 1048576)) else xac_sjit_run_driver(opts, head(runner), tail(runner), jit_path, [src, args_src, farg_data, lfarg_data], fn_name, caps_str, max_bytes, max_steps, timeout_ms, safe_jit, t0))))
        )

# Handle --jit-aln: validate the target (x86-64, or aarch64-linux through qemu off-host), then route --sandbox/--safe-jit to the
# sandboxed driver or direct JIT; --fp-contract=fast is rejected for every JIT mode (no JIT frontend stamps it; off is its behavior).
# !caps: (!io !fs !exec !try)
def xac_do_jit(opts: XacOpts, self_dir: str, t0: int) -> int:
    safe_jit = al_bool((not (opts.get("safe-jit") is None)))
    sandbox = al_bool((not (opts.get("sandbox") is None)))
    a64 = xac_a64_target_p(opts)
    if al_equal(opts.get("fp-contract"), "fast"):
        return xac_err_opts(
            opts,
            "jit",
            "--jit-aln does not support --fp-contract=fast (including --sandbox, --safe-jit, and --target aarch64-linux); use --fp-contract=off, or compile an ELF, XAO, or object build",
            1,
            t0
        )
    elif (not (opts.get("bench") is None)):
        return xac_err_opts(opts, "jit", "--jit-aln does not support --bench", 1, t0)
    elif al_truthy(opts.get("profile")):
        return xac_err_opts(opts, "jit", "--jit-aln does not support --profile / --profile-json", 1, t0)
    elif (not (opts.get("trace") is None)):
        return xac_err_opts(opts, "jit", "--jit-aln does not support --trace", 1, t0)
    elif al_truthy(opts.get("format-program")):
        return xac_err_opts(opts, "jit", "--jit-aln does not support --format-program", 1, t0)
    elif (al_truthy(a64) and al_truthy(safe_jit) and (not al_truthy(xac_jit_host_a64_p()))):
        return xac_err_opts(
            opts,
            "jit",
            "--jit-aln --target aarch64-linux --safe-jit requires a native aarch64 host (seccomp-bpf is unsupported under qemu-aarch64; use --sandbox for Tier-1 in-process sandboxing)",
            1,
            t0
        )
    elif (al_truthy(safe_jit) or al_truthy(sandbox)):
        return xac_do_jit_sandboxed(opts, self_dir, safe_jit, t0)
    else:
        sec_err = xac_unsupported_sec_flags_err(opts, "--jit-aln")
        if (not (sec_err is None)):
            return xac_err_opts(opts, "jit", sec_err, 1, t0)
        else:
            jit_path = opts.get("jit-aln")
            if (not al_truthy(xac_regular_file_p(jit_path))):
                return xac_err_opts(opts, "jit", ("JIT input file not found: " + jit_path), 1, t0)
            else:
                return xac_let_ok_with(
                    e(xac_err_opts(opts, "jit", e, 1, t0)),
                    (runner(xac_jit_resolve_runner(opts, self_dir)))(),
                    xac_let_tagged(
                        e(xac_err_opts(opts, "jit", e, 1, t0)),
                        sym("bundled"),
                        bundled_path,
                        bpair,
                        xac_prepare_bundled_file_ex(opts, jit_path, None, self_dir, runner),
                        (
                            lambda mac:
                                (
                                    lambda mpair:
                                        (
                                            lambda work_path:
                                                (
                                                    lambda compiler:
                                                        (
                                                            lambda run_fn:
                                                                (
                                                                    lambda base0:
                                                                        (
                                                                            lambda base1:
                                                                                (
                                                                                    lambda cmd:
                                                                                        (
                                                                                            lambda ex:
                                                                                                (
                                                                                                    lambda rc:
                                                                                                        (
                                                                                                            lambda out:
                                                                                                                (
                                                                                                                    lambda err:
                                                                                                                        (
                                                                                                                            lambda nrc:
                                                                                                                                (xac_cleanup_mac(mpair), xac_cleanup_bundle(bpair), (
                                                                                                                                    (
                                                                                                                                        (print(
                                                                                                                                            bytes_concat(
                                                                                                                                                [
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
                                                                                                                                        ), 0)[-1]
                                                                                                                                        if al_num_eq(rc, 0)
                                                                                                                                        else xac_emit_json_err("jit", xac_pick_err_msg(out, err, "JIT execution failed"), nrc, t0)
                                                                                                                                    )
                                                                                                                                    if al_truthy(opts.get("json"))
                                                                                                                                    else (xac_forward_io(out, err), nrc)[-1]
                                                                                                                                ))[-1]
                                                                                                                        )(xac_norm_rc(rc))
                                                                                                                )(nth(2, ex))
                                                                                                        )(nth(1, ex))
                                                                                                )(nth(0, ex))
                                                                                        )(sys_exec(cmd, ""))
                                                                                )(xac_append_run_flags(base1, opts))
                                                                        )((base0 if (run_fn is None) else append(base0, ["--call", run_fn])))
                                                                )(append(
                                                                        head(runner),
                                                                        ([compiler, "--no-typecheck", "--jit-aln", work_path] if al_truthy(opts.get("no-typecheck")) else ([compiler, "--strict-types", "--jit-aln", work_path] if al_truthy(opts.get("strict-types")) else [compiler, "--jit-aln", work_path]))
                                                                    ))
                                                        )(opts.get("run"))
                                                )(tail(runner))
                                        )((tail(mpair) if al_truthy(mpair) else bundled_path))
                                )((tail(mac) if al_eq(head(mac), sym("expanded")) else None))
                        )(xac_macro_compile_input(opts, runner, bundled_path, bpair))
                    )
                )

