# [Alien pure view (python) | 75 fns, 0 structs | 58 effectful]
# effects: sys-exec=28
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
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Cold/fallback cache directory creator, symlink verifier, stale-foreign-entry purger, and mode-0700/ownership sentinel enforcer.
# !caps: !exec
def xar_ensure_cache_dir_slow(dir: str) -> XarResult:
    sh_cmd = ("IFS=' \t\n'; set -f; unset -f '[' test true pwd umask id stat chmod mkdir rm mktemp printf mv readlink 2>/dev/null; " + "unset GLOBIGNORE; PATH=/usr/bin:/bin; d=\"$1\"; " + xar_sh_portable_fns() + "chk_pfx() { " + "p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; " + "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 2; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; " + "cur=\"/\"; p=\"${p#/}\"; " + "while [ -n \"$p\" ]; do " + "seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; " + "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; " + "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; " + "if [ -L \"$cur\" ]; then if os_lnk \"$cur\"; then cur=\"/private$cur\"; else printf '%s' \"$cur\"; return 2; fi; fi; " + "done; return 0; }; " + "chk_pfx \"$d\" || exit 2; " + "if [ -L \"$d\" ]; then printf '%s' \"$d\"; exit 2; fi; " + "need_purge=0; me=$(id -u) || exit 1; " + "if [ -e \"$d\" ]; then " + "[ -d \"$d\" ] || exit 3; " + "ow=$(st '%u' -- \"$d\" 2>/dev/null) || exit 1; " + "[ \"$ow\" = \"$me\" ] || exit 4; " + "if [ \"$(st '%a' -- \"$d\" 2>/dev/null)\" != \"700\" ]; then need_purge=1; fi; " + "cm_d 0700 \"$d\" 2>/dev/null || exit 5; " + "else " + "(umask 077 && mkdir -p -- \"$d\") 2>/dev/null || exit 6; " + "chk_pfx \"$d\" || exit 2; " + "[ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 2; " + "cm_d 0700 \"$d\" 2>/dev/null || exit 5; " + "need_purge=1; " + "fi; " + "chk_pfx \"$d\" || exit 2; " + "[ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 2; " + "[ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$me:700\" ] || exit 5; " + "sent=\"$d/.alien-run-v2-owner\"; " + "if [ ! -f \"$sent\" ] || [ -L \"$sent\" ] || [ \"$(st '%u:%a:%h' -- \"$sent\" 2>/dev/null)\" != \"$me:600:1\" ]; then need_purge=1; fi; " + "if [ \"$need_purge\" = 1 ]; then " + "set +f; for f in \"$d\"/script-* \"$d\"/.hint-*; do set -f; " + "[ -e \"$f\" ] || [ -L \"$f\" ] || continue; " + "if [ -L \"$f\" ] || [ \"$(st '%u:%h' -- \"$f\" 2>/dev/null)\" != \"$me:1\" ]; then rm -f -- \"$f\" 2>/dev/null || true; fi; " + "done; set -f; " + "tmp_s=$(mktemp -- \"$d/.tmp.owner.XXXXXX\" 2>/dev/null) || exit 5; " + "chmod -- 0600 \"$tmp_s\" 2>/dev/null && printf '%s\\n' \"$me\" > \"$tmp_s\" && mv -f -- \"$tmp_s\" \"$sent\" 2>/dev/null || { rm -f -- \"$tmp_s\" 2>/dev/null; exit 5; }; " + "fi; " + "readlink -f -- \"$d\"")
    ex = sys_exec(xar_safe_sh_argv(sh_cmd, ["_", dir]), "")
    rc = nth(0, ex)
    out = xar_strip_one_nl(nth(1, ex))
    if (al_num_eq(rc, 0) and al_truthy(xar_abs_path_p(out))):
        return cons(True, out)
    elif al_num_eq(rc, 2):
        return cons(
            None,
            ("Security error: refusing symlinked cache directory: " + (out if (al_len(out) > 0) else dir))
        )
    elif al_num_eq(rc, 3):
        return cons(None, ("cache directory path is not a directory: " + dir))
    elif al_num_eq(rc, 4):
        return cons(None, ("Security error: cache directory not owned by current user: " + dir))
    elif al_num_eq(rc, 5):
        return cons(None, ("Security error: failed to enforce mode 0700 on cache directory: " + dir))
    elif al_num_eq(rc, 6):
        return cons(None, ("failed to create cache directory: " + dir))
    else:
        return cons(None, ("failed to validate cache directory: " + dir))

# Check whether a mode-0600 nlink=1 ownership sentinel inside cache-dir matches the current euid on a POSIX-DAC mount.
# !caps: (!fs-ro !exec !try)
def xar_cache_sentinel_ok_p(canon_dir: str, proc_st: XarVecres, mnts: Any) -> bool:
    if (not (al_truthy(al_vec_get_or(proc_st, 2, None)) and
        al_truthy(xar_posix_dac_mount_p(mnts, canon_dir)))):
        return None
    else:
        uid_str = al_vec_get_or(proc_st, 1, "")
        sent = xar_path_join(canon_dir, ".alien-run-v2-owner")
        st1 = sys_lstat(sent)
        if (not (al_truthy(xar_reg_stat_p(st1)) and al_num_eq((nth(2, st1) & 4095), 384))):
            return None
        else:
            bs = xar_stat_batch(None, [canon_dir, sent])
            if ((head(bs) is None) or
                (not al_truthy(xar_stat_rec_dir_0700_p(nth(0, tail(bs)), uid_str))) or
                (not al_truthy(xar_stat_rec_reg_p(nth(1, tail(bs)), uid_str, 384)))):
                return None
            else:
                sr = xar_try_mmap_file(sent)
                if (head(sr) is None):
                    return None
                else:
                    st2 = sys_lstat(sent)
                    return (al_equal(st1, st2) and al_equal(xar_trim(tail(sr)), uid_str))

# Validate or create a mode-0700 user-owned non-symlink cache directory; verified hits avoid the shell via lstat + direct stat + sentinel.
# !caps: (!fs-ro !exec !try)
def xar_ensure_cache_dir(dir: Any, proc_env: Any, proc_st: XarVecres, mnts: Any) -> XarResult:
    if ((dir is None) or al_num_eq(al_len(dir), 0) or al_truthy(xar_has_bad_ctrl_p(dir))):
        return cons(None, "invalid cache directory path")
    else:
        shit = xar_path_symlink_hit(dir, proc_env)
        if (not (shit is None)):
            return cons(None, ("Security error: refusing symlinked cache directory: " + shit))
        else:
            clean = xar_strip_trailing_slashes(dir, al_len(dir))
            st = sys_lstat(clean)
            if (al_truthy(xar_dir_stat_p(st)) and
                al_num_eq((nth(2, st) & 4095), 448) and
                al_truthy(al_vec_get_or(proc_st, 2, None))):
                rp = xar_realpath(clean)
                if ((not (rp is None)) and al_truthy(xar_cache_sentinel_ok_p(rp, proc_st, mnts))):
                    return cons(True, rp)
                else:
                    return xar_ensure_cache_dir_slow(dir)
            else:
                return xar_ensure_cache_dir_slow(dir)

# Compute the per-user fallback cache path ${TMPDIR:-/tmp}/alien-script-cache-<uid> using /proc/self data (zero forks).
# !caps: !exec
def xar_default_tmp_cache(proc_env: Any, proc_st: XarVecres) -> XarResult:
    if (al_truthy(al_vec_get_or(proc_st, 0, None)) and (not (al_vec_get_or(proc_st, 1, None) is None))):
        td_raw = xar_getenv(proc_env, "TMPDIR")
        td = (td_raw if ((not (td_raw is None)) and (al_len(td_raw) > 0)) else "/tmp")
        return cons(True, (td + "/alien-script-cache-" + al_vec_get_or(proc_st, 1, "")))
    else:
        ex = sys_exec(
            xar_safe_sh_argv(
                "IFS=' \t\n'; set -f; unset -f id printf 2>/dev/null; PATH=/usr/bin:/bin; printf '%s/alien-script-cache-%s' \"${TMPDIR:-/tmp}\" \"$(id -u)\"",
                None
            ),
            ""
        )
        out = nth(1, ex)
        if (al_num_eq(nth(0, ex), 0) and (al_len(out) > 0)):
            return cons(True, out)
        else:
            return cons(None, "failed to determine default temporary cache directory")

# Resolve and validate the binary cache directory from --cache-dir, $ALIEN_SCRIPT_CACHE, <repo>/.build_cache/scripts, or $TMPDIR.
# !caps: (!fs-ro !exec !try)
def xar_resolve_cache_dir(explicit: Any, repo_root: Any, proc_env: Any, proc_st: XarVecres, mnts: Any) -> XarResult:
    if (not (explicit is None)):
        return xar_ensure_cache_dir(explicit, proc_env, proc_st, mnts)
    else:
        env_c = xar_getenv(proc_env, "ALIEN_SCRIPT_CACHE")
        if ((not (env_c is None)) and (al_len(env_c) > 0)):
            return xar_ensure_cache_dir(env_c, proc_env, proc_st, mnts)
        elif (not (repo_root is None)):
            repo_c = xar_path_join(xar_path_join(repo_root, ".build_cache"), "scripts")
            r = xar_ensure_cache_dir(repo_c, proc_env, proc_st, mnts)
            if al_truthy(head(r)):
                return r
            elif al_truthy(xar_str_contains_p(tail(r), "Security error")):
                return r
            else:
                return xar_let_ok(
                    (tmp_c(xar_default_tmp_cache(proc_env, proc_st)))(),
                    xar_ensure_cache_dir(tmp_c, proc_env, proc_st, mnts)
                )
        else:
            return xar_let_ok(
                (tmp_c(xar_default_tmp_cache(proc_env, proc_st)))(),
                xar_ensure_cache_dir(tmp_c, proc_env, proc_st, mnts)
            )

# Privileged/non-POSIX-mount ownership check verifying cache-dir, entry, and sidecar are owned by current uid with nlink=1.
# !caps: !exec
def xar_cache_check_owners_slow(cache_dir: str, entry: str, sidecar: str) -> bool:
    sh_cmd = ("IFS=' \t\n'; set -f; unset -f '[' test id stat 2>/dev/null; PATH=/usr/bin:/bin; " + xar_sh_portable_fns() + "me=$(id -u) || exit 1; " + "[ -d \"$1\" ] && [ ! -L \"$1\" ] && [ \"$(st '%u:%a' -- \"$1\" 2>/dev/null)\" = \"$me:700\" ] || exit 1; " + "[ -f \"$2\" ] && [ ! -L \"$2\" ] && [ -x \"$2\" ] && [ \"$(st '%u:%h' -- \"$2\" 2>/dev/null)\" = \"$me:1\" ] || exit 1; " + "[ -f \"$3\" ] && [ ! -L \"$3\" ] && [ \"$(st '%u:%h' -- \"$3\" 2>/dev/null)\" = \"$me:1\" ] || exit 1; exit 0")
    ex = sys_exec(xar_safe_sh_argv(sh_cmd, ["_", cache_dir, entry, sidecar]), "")
    return al_bool(al_num_eq(nth(0, ex), 0))

# Verify an existing cached binary and its .sha256 sidecar, enforcing uid ownership and nlink == 1 plus sha256 integrity.
# !caps: (!fs-ro !exec !try)
def xar_cache_check(cache_dir: str, key: str, proc_st: XarVecres, mnts: Any) -> Any:
    entry = xar_path_join(cache_dir, ("script-" + key))
    sidecar = (entry + ".sha256")
    st_dir = sys_lstat(cache_dir)
    st_bin = sys_lstat(entry)
    st_sha = sys_lstat(sidecar)
    if (not (al_truthy(xar_dir_stat_p(st_dir)) and
        al_num_eq((nth(2, st_dir) & 4095), 448) and
        al_truthy(xar_reg_stat_p(st_bin)) and
        al_num_eq((nth(2, st_bin) & 4095), 448) and
        al_truthy(xar_reg_stat_p(st_sha)) and
        al_num_eq((nth(2, st_sha) & 4095), 384))):
        return None
    else:
        own_ok = (
            (
                lambda uid_str, bs:
                    (
                        (
                            (
                                xar_stat_rec_reg_p(nth(2, tail(bs)), uid_str, 384)
                                if al_truthy(xar_stat_rec_reg_p(nth(1, tail(bs)), uid_str, 448))
                                else None
                            )
                            if al_truthy(xar_stat_rec_dir_0700_p(nth(0, tail(bs)), uid_str))
                            else None
                        )
                        if al_truthy(head(bs))
                        else None
                    )
            )(al_vec_get_or(proc_st, 1, ""), xar_stat_batch(None, [cache_dir, entry, sidecar]))
            if (al_truthy(al_vec_get_or(proc_st, 2, None)) and
                al_truthy(xar_posix_dac_mount_p(mnts, cache_dir)))
            else xar_cache_check_owners_slow(cache_dir, entry, sidecar)
        )
        if (not al_truthy(own_ok)):
            return None
        else:
            sr = xar_try_mmap_file(sidecar)
            if ((head(sr) is None) or (not al_equal(st_sha, sys_lstat(sidecar)))):
                return None
            else:
                want = xar_trim(tail(sr))
                if (not al_truthy(xar_hex64_p(want))):
                    return None
                else:
                    br = xar_try_mmap_file(entry)
                    if ((head(br) is None) or (not al_equal(st_bin, sys_lstat(entry)))):
                        return None
                    elif al_equal(want, xar_sha256_hex(tail(br))):
                        return cons(True, entry)
                    else:
                        return None

# Build the argv list for invoking the alien CLI to compile a script with all safety, typecheck, and optimization flags.
def xar_build_alien_cmd(cli: str, compiler: str, lib_dir: Any, opts: XarOpts, script_path: str, out_bin: str) -> XarStrlist:
    p0 = [cli, "--compiler", compiler]
    p1 = (append(p0, ["--lib-dir", lib_dir]) if (not (lib_dir is None)) else p0)
    p2 = (append(p1, ["-O2"]) if al_truthy(al_map_get_or(opts, "o2", None)) else p1)
    p3 = (append(p2, ["--no-typecheck"]) if al_truthy(al_map_get_or(opts, "no-typecheck", None)) else (append(p2, ["--strict-types"]) if al_truthy(al_map_get_or(opts, "strict-types", None)) else p2))
    caps = al_map_get_or(opts, "caps", None)
    p4 = (append(p3, ["--caps", caps]) if (not (caps is None)) else p3)
    p5 = (
        append(p4, ["--check-contracts"])
        if al_truthy(al_map_get_or(opts, "check-contracts", None))
        else p4
    )
    p6 = (append(p5, ["--fast"]) if al_truthy(al_map_get_or(opts, "fast", None)) else p5)
    p7 = (append(p6, ["--shake"]) if al_truthy(al_map_get_or(opts, "shake", None)) else p6)
    safe_script = (
        ("./" + script_path)
        if (al_truthy(xar_starts_with_dash_p(script_path)) and
            (xar_last_slash(script_path, al_wrap((al_len(script_path) - 1))) < 0))
        else script_path
    )
    return append(p7, ["--file", safe_script, "--bin", out_bin])

# Invoke the alien CLI to compile script-path into out-bin, returning #(ok nil) or #(err rc out err).
# !caps: !exec
def xar_compile_to_bin(cli: str, compiler: str, lib_dir: Any, opts: XarOpts, script_path: str, out_bin: str) -> XarVecres:
    cmd = xar_build_alien_cmd(cli, compiler, lib_dir, opts, script_path, out_bin)
    argv = xar_shell_argv(append(["exec \"$@\"", "_"], cmd))
    ex = sys_exec(argv, "")
    rc = nth(0, ex)
    out = nth(1, ex)
    err = nth(2, ex)
    if al_num_eq(rc, 0):
        return [sym("ok"), None]
    else:
        return [sym("err"), xar_norm_rc(rc), out, err]

# Enforce an exact permission mode on a staged regular file and re-verify via sys-lstat after chmod.
# !caps: (!fs-ro !exec)
def xar_ensure_file_mode(path: str, want_mode: int, oct_str: str) -> bool:
    st = sys_lstat(path)
    if (not al_truthy(xar_reg_stat_p(st))):
        return None
    elif al_num_eq((nth(2, st) & 4095), want_mode):
        return True
    elif (not al_num_eq(nth(0, sys_exec(["chmod", "--", oct_str, path], "")), 0)):
        return None
    else:
        st2 = sys_lstat(path)
        return (
            al_bool(al_num_eq((nth(2, st2) & 4095), want_mode))
            if al_truthy(xar_reg_stat_p(st2))
            else None
        )

# Best-effort atomically write a mode-0600 speculative hint file inside stage-dir and rename it into cache-dir.
# !caps: (!fs !exec !try)
def xar_publish_hint_in_stage(stage_dir: str, cache_dir: str, hint_key: Any, full_key: str) -> Any:
    if ((hint_key is None) or al_num_eq(al_len(hint_key), 0)):
        return None
    else:
        staged_hint = xar_path_join(stage_dir, "script.hint")
        hint_path = xar_path_join(cache_dir, (".hint-" + hint_key))
        wh = xa_try((lambda : bytes_write_file((full_key + "\n"), staged_hint, 384)))
        if (al_eq(al_vec_get_or(wh, 0, sym("err")), sym("ok")) and
            al_truthy(xar_ensure_file_mode(staged_hint, 384, "00600"))):
            _r = xa_try((lambda : sys_rename(staged_hint, hint_path)))
            return None
        else:
            return None

# Best-effort atomically refresh a missing or stale mode-0600 speculative hint file inside cache-dir without forking.
# !caps: (!io !fs !try)
def xar_refresh_hint_best_effort(cache_dir: str, hint_key: Any, full_key: str) -> Any:
    if ((hint_key is None) or al_num_eq(al_len(hint_key), 0)):
        return None
    else:
        hint_path = xar_path_join(cache_dir, (".hint-" + hint_key))
        tmp_path = xar_path_join(cache_dir, (".tmp.hint-" + str(sys_time_ns())))
        wh = xa_try((lambda : bytes_write_file((full_key + "\n"), tmp_path, 384)))
        if al_eq(al_vec_get_or(wh, 0, sym("err")), sym("ok")):
            st = sys_lstat(tmp_path)
            if (al_truthy(xar_reg_stat_p(st)) and al_num_eq((nth(2, st) & 4095), 384)):
                rn = xa_try((lambda : sys_rename(tmp_path, hint_path)))
                if (al_eq(al_vec_get_or(rn, 0, sym("err")), sym("ok")) and al_truthy(al_vec_get_or(rn, 1, None))):
                    return None
                else:
                    _u = xa_try((lambda : sys_unlink(tmp_path)))
                    return None
            else:
                _u = xa_try((lambda : sys_unlink(tmp_path)))
                return None
        else:
            return None

# True when the script and every transitively imported module still hash to key after compilation, proving the
# compiler read the exact sources the key covers (a concurrent edit must never be cached under the old key).
# local
# !caps: (!fs-ro !try)
def xar_sources_still_match_p(key: str, opts: XarOpts, tool_fp: str, script_path: str, lib_dir: Any) -> bool:
    dr = xar_collect_script_deps(script_path, lib_dir)
    return (
        al_equal(xar_compute_cache_key(
            opts,
            tool_fp,
            al_vec_get_or(tail(dr), 0, ""),
            al_vec_get_or(tail(dr), 1, None)
        ), key)
        if al_truthy(head(dr))
        else None
    )

# Push the path of each resolved module file onto acc.
# local
def xar_stamp_mod_paths(mods: list[XarVecres], acc: XarStrlist) -> XarStrlist:
    if (mods is None):
        return acc
    else:
        return xar_stamp_mod_paths(tail(mods), cons(al_vec_get_or(head(mods), 1, ""), acc))

# Kernel identity stamps (dev, inode, size, and mtime and ctime in ns) of every file a compile reads, the script and
# each transitively resolved module, or nil when the sources or their metadata cannot be read. Any write updates
# ctime, which no user call can set back (a rename-over save also changes the inode), so equal stamps before and
# after a compile prove no source changed in between, even an edit undone before the content re-hash (an A-B-A edit
# that a content check alone would miss): such a compile is retried on the new sources. Directories are not stamped:
# unrelated files coming and going in a busy script directory such as /tmp must not force recompiles.
# local
# !caps: (!fs-ro !exec !try)
def xar_source_stamps(script_path: str, lib_dir: Any) -> Any:
    dr = xar_collect_script_deps(script_path, lib_dir)
    if (not al_truthy(head(dr))):
        return None
    else:
        sr = xar_stat_batch(True, xar_stamp_mod_paths(al_vec_get_or(tail(dr), 1, None), [script_path]))
        if al_truthy(head(sr)):
            return xar_stamp_fps(tail(sr), None)
        else:
            return None

# The fingerprint field of each stat record, in order.
# local
def xar_stamp_fps(recs: Any, acc: XarStrlist) -> XarStrlist:
    if (recs is None):
        return reverse(acc)
    else:
        return xar_stamp_fps(tail(recs), cons(al_at(head(recs), 3), acc))

# Create directory `dir` below a private staging directory unless it already exists; true when it is a directory.
# local
# !caps: (!fs !try)
def xar_snap_mkdir(dir: str) -> bool:
    return al_or(
        xar_dir_stat_p(xar_try_lstat(dir)),
        lambda: (lambda _r: xar_dir_stat_p(xar_try_lstat(dir)))(xa_try((lambda : sys_mkdir(dir))))
    )

# Write the source bytes `txt` to the new mode-0600 file `path`; true on success.
# local
# !caps: (!fs !try)
def xar_snap_write(path: str, txt: str) -> bool:
    return al_eq(al_vec_get_or(xa_try((lambda : bytes_write_file(txt, path, 384))), 0, sym("err")), sym("ok"))

# Snapshot path of the module with name segments `segs` below `dir` (`a.b.c` -> dir/a/b/c.aln), creating its
# directories; nil when one cannot be created.
# local
# !caps: (!fs !try)
def xar_snap_mod_path(dir: str, segs: XarStrlist) -> Any:
    if (segs is None):
        return None
    elif (tail(segs) is None):
        return xar_path_join(dir, (head(segs) + ".aln"))
    else:
        sub = xar_path_join(dir, head(segs))
        if al_truthy(xar_snap_mkdir(sub)):
            return xar_snap_mod_path(sub, tail(segs))
        else:
            return None

# Write each resolved module's bytes at its module path below `root`; nil, or the error.
# local
# !caps: (!fs !try)
def xar_snap_write_mods(root: str, mods: list[XarVecres]) -> Any:
    if (mods is None):
        return None
    else:
        name = al_vec_get_or(head(mods), 0, "")
        path = xar_snap_mod_path(root, xar_split_mod_segs(name))
        if (path is None):
            return ("cannot stage module " + name)
        elif (not al_truthy(xar_snap_write(path, al_vec_get_or(head(mods), 2, "")))):
            return ("cannot stage module file " + path)
        else:
            return xar_snap_write_mods(root, tail(mods))

# Write the compile snapshot into stage-dir/src: the script bytes `src` as `0-entry.aln` (a name no module path
# segment can take) and each resolved module (`mods`) at its module path, the exact bytes the cache key hashes. The
# compiler then resolves every import inside this private directory first, so no symlink retarget, module created in
# the script's directory (shadowing a --lib-dir module) or edit of a user file can change what it compiles. Returns
# (t . entry-path) or (nil . error).
# local
# !caps: (!fs !try)
def xar_write_snapshot(stage_dir: str, src: str, mods: list[XarVecres]) -> XarResult:
    root = xar_path_join(stage_dir, "src")
    if (not al_truthy(xar_snap_mkdir(root))):
        return cons(None, ("cannot create compile snapshot directory " + root))
    else:
        err = xar_snap_write_mods(root, mods)
        entry = xar_path_join(root, "0-entry.aln")
        if (not (err is None)):
            return cons(None, err)
        elif (not al_truthy(xar_snap_write(entry, src))):
            return cons(None, ("cannot stage script file " + entry))
        else:
            return cons(True, entry)

# True for cache-dir temporaries that only a killed alien-run leaves behind (staging dirs, hint and owner temps).
# local
def xar_stale_temp_name_p(name: str) -> bool:
    return (
        (
            al_or(
                string_eq_at(name, 5, "stage."),
                lambda: al_or(string_eq_at(name, 5, "hint-"), lambda: string_eq_at(name, 5, "owner."))
            )
            if al_truthy(string_eq_at(name, 0, ".tmp."))
            else None
        )
        if (al_len(name) > 5)
        else None
    )

# Remove listed alien-run temporaries whose mtime is over a day older than now-sec (no live compile runs that long).
# local
# !caps: (!fs !exec !try)
def xar_sweep_stale_loop(cache_dir: str, names: XarStrlist, now_sec: int) -> Any:
    if (names is None):
        return None
    else:
        nm = head(names)
        if (not al_truthy(xar_stale_temp_name_p(nm))):
            return xar_sweep_stale_loop(cache_dir, tail(names), now_sec)
        else:
            p = xar_path_join(cache_dir, nm)
            st = xar_try_lstat(p)
            if ((st is None) or (not ((nth(1, st) + 86400) < now_sec))):
                return xar_sweep_stale_loop(cache_dir, tail(names), now_sec)
            elif al_truthy(xar_dir_stat_p(st)):
                xar_rm_temp_dir(p)
                return xar_sweep_stale_loop(cache_dir, tail(names), now_sec)
            else:
                _u = xa_try((lambda : sys_unlink(p)))
                return xar_sweep_stale_loop(cache_dir, tail(names), now_sec)

# Best-effort sweep of day-old temporaries left in cache-dir by runs killed mid-compile, timed by the fresh stage dir.
# local
# !caps: (!fs !exec !try)
def xar_sweep_stale_temps(cache_dir: str, stage_dir: str) -> Any:
    st = xar_try_lstat(stage_dir)
    r = xa_try((lambda : sys_readdir(cache_dir)))
    if (al_truthy(xar_dir_stat_p(st)) and al_eq(al_vec_get_or(r, 0, sym("err")), sym("ok"))):
        return xar_sweep_stale_loop(cache_dir, al_vec_get_or(r, 1, None), nth(1, st))
    else:
        return None

# Compile a snapshot of exactly the script and module bytes `key` hashes (`src`, `mods`, see xar-write-snapshot) into a
# private staging directory inside cache-dir and atomically publish sidecar, binary, and optional hint, so the binary
# cached under `key` is always built from the sources `key` names. Returns #(changed) without publishing when a user
# source changed while compiling (its content no longer hashes to key, or its stamps moved or could not be read, see
# xar-source-stamps), so the caller re-hashes and compiles the new sources.
# !caps: (!fs !exec !try)
def xar_cache_compile_store(cache_dir: str, key: str, hint_key: Any, cli: str, compiler: str, lib_dir: Any, opts: XarOpts, script_path: str, tool_fp: str, src: str, mods: list[XarVecres]) -> XarVecres:
    return xar_let_ok_with(
        e([sym("sys-err"), e]),
        (stage_dir(xar_mktemp_dir_in(cache_dir, ".tmp.stage")))(),
        (
            lambda _sw:
                (
                    lambda staged_bin:
                        (
                            lambda staged_sha:
                                (
                                    lambda entry:
                                        (
                                            lambda sidecar:
                                                (
                                                    lambda stamps:
                                                        (
                                                            lambda snap:
                                                                (
                                                                    lambda cres:
                                                                        ((xar_rm_temp_dir(stage_dir), cres)[-1] if (not al_eq(al_vec_get_or(cres, 0, sym("err")), sym("ok"))) else ((xar_rm_temp_dir(stage_dir), [sym("changed"), None])[-1] if (not ((not (stamps is None)) and
                                                                            al_truthy(xar_sources_still_match_p(key, opts, tool_fp, script_path, lib_dir)) and
                                                                            al_equal(xar_source_stamps(script_path, lib_dir), stamps))) else xar_cache_publish_staged(stage_dir, staged_bin, staged_sha, entry, sidecar, cache_dir, hint_key, key)))
                                                                )((
                                                                        xar_compile_to_bin(cli, compiler, lib_dir, opts, tail(snap), staged_bin)
                                                                        if al_truthy(head(snap))
                                                                        else [sym("sys-err"), tail(snap)]
                                                                    ))
                                                        )(xar_write_snapshot(stage_dir, src, mods))
                                                )(xar_source_stamps(script_path, lib_dir))
                                        )((entry + ".sha256"))
                                )(xar_path_join(cache_dir, ("script-" + key)))
                        )(xar_path_join(stage_dir, "script.sha256"))
                )(xar_path_join(stage_dir, "script"))
        )(xar_sweep_stale_temps(cache_dir, stage_dir))
    )

# Verify the staged binary, write its mode-0600 SHA-256 sidecar, and publish sidecar, binary, and hint by atomic renames.
# local
# !caps: (!fs !exec !try)
def xar_cache_publish_staged(stage_dir: str, staged_bin: str, staged_sha: str, entry: str, sidecar: str, cache_dir: str, hint_key: Any, key: str) -> XarVecres:
    if (not al_truthy(xar_regular_file_p(staged_bin))):
        xar_rm_temp_dir(stage_dir)
        return [sym("sys-err"), "compiler succeeded but produced no binary"]
    elif (not al_truthy(xar_ensure_file_mode(staged_bin, 448, "0700"))):
        xar_rm_temp_dir(stage_dir)
        return [sym("sys-err"), "failed to chmod 0700 staged script binary"]
    else:
        br = xar_try_mmap_file(staged_bin)
        if (head(br) is None):
            xar_rm_temp_dir(stage_dir)
            return [sym("sys-err"), tail(br)]
        else:
            bsha = xar_sha256_hex(tail(br))
            wr = xa_try((lambda : bytes_write_file((bsha + "\n"), staged_sha, 384)))
            if (not al_eq(al_vec_get_or(wr, 0, sym("err")), sym("ok"))):
                xar_rm_temp_dir(stage_dir)
                return [sym("sys-err"), "failed to write cache sha256 sidecar"]
            elif (not al_truthy(xar_ensure_file_mode(staged_sha, 384, "0600"))):
                xar_rm_temp_dir(stage_dir)
                return [sym("sys-err"), "failed to chmod 0600 cache sha256 sidecar"]
            elif (not al_truthy(sys_rename(staged_sha, sidecar))):
                xar_rm_temp_dir(stage_dir)
                return [sym("sys-err"), "failed to publish cache sha256 sidecar"]
            elif (not al_truthy(sys_rename(staged_bin, entry))):
                xar_rm_temp_dir(stage_dir)
                return [sym("sys-err"), "failed to publish cached script binary"]
            else:
                xar_publish_hint_in_stage(stage_dir, cache_dir, hint_key, key)
                xar_rm_temp_dir(stage_dir)
                return [sym("ok"), entry]

# Shield an executable path containing '=' from env's NAME=VALUE argument parser.
# local
# !caps: (!fs-ro !try)
def xar_equals_safe_argv(exe: str, args: XarStrlist) -> XarStrlist:
    nice_bin = ("/usr/bin/nice" if (al_truthy(xar_regular_file_p("/usr/bin/nice")) and
        al_truthy(xar_executable_p("/usr/bin/nice"))) else ("/bin/nice" if (al_truthy(xar_regular_file_p("/bin/nice")) and al_truthy(xar_executable_p("/bin/nice"))) else None))
    if al_truthy(nice_bin):
        return cons(nice_bin, cons("-n", cons("0", cons("--", cons(exe, args)))))
    else:
        return cons("/bin/sh", cons("-c", cons("exec -- \"$@\"", cons("_", cons(exe, args)))))

# Resolve the source label and launch the compiled script without interpreting its path or modifying its options.
# !caps: (!fs-ro !try)
def xar_build_exec_argv(bin_path: str, script_path: str, script_args: XarStrlist) -> XarStrlist:
    abs_script = xar_realpath(script_path)
    have_script = (
        al_bool((not (abs_script is None))) and
        al_bool((not al_truthy(xar_has_bad_ctrl_p(abs_script))))
    )
    safe_bin = (bin_path if al_truthy(xar_abs_path_p(bin_path)) else ("./" + bin_path))
    env_bin = ("/usr/bin/env" if al_truthy(xar_regular_file_p("/usr/bin/env")) else ("/bin/env" if al_truthy(xar_regular_file_p("/bin/env")) else None))
    env_cmd = (
        xar_equals_safe_argv(safe_bin, script_args)
        if (al_truthy(env_bin) and (string_find(safe_bin, "=", 0) >= 0))
        else cons(safe_bin, script_args)
    )
    if (al_truthy(have_script) and al_truthy(env_bin)):
        return cons(env_bin, cons("--", cons(("ALIEN_SCRIPT_PATH=" + abs_script), env_cmd)))
    elif al_truthy(have_script):
        return cons(
            "/bin/sh",
            cons(
                "-c",
                cons(
                    "ALIEN_SCRIPT_PATH=\"$1\"; export ALIEN_SCRIPT_PATH; shift; exec -- \"$@\"",
                    cons("_", cons(abs_script, cons(safe_bin, script_args)))
                )
            )
        )
    elif al_truthy(env_bin):
        return cons(env_bin, cons("-u", cons("ALIEN_SCRIPT_PATH", cons("--", env_cmd))))
    else:
        return cons(
            "/bin/sh",
            cons("-c", cons("unset ALIEN_SCRIPT_PATH; exec -- \"$@\"", cons("_", cons(safe_bin, script_args))))
        )

# Execute a compiled script binary with verbatim forwarded arguments and ALIEN_SCRIPT_PATH, relaying stdout/stderr and exit code.
# !caps: (!io !fs-ro !exec !try)
def xar_run_compiled(bin_path: str, script_path: str, script_args: XarStrlist) -> int:
    cmd = xar_build_exec_argv(bin_path, script_path, script_args)
    ex = sys_exec(cmd, "")
    rc = nth(0, ex)
    out = nth(1, ex)
    err = nth(2, ex)
    xar_forward_io(out, err)
    return xar_norm_rc(rc)

# Emit compiler diagnostics on failed script compilation and return its normalized exit code.
# !caps: (!io !fs-ro !exec !try)
def xar_report_compile_fail(cres: XarVecres) -> int:
    rc = al_vec_get_or(cres, 1, 1)
    out = al_vec_get_or(cres, 2, "")
    err = al_vec_get_or(cres, 3, "")
    xar_forward_io(out, err)
    if al_num_eq(rc, 0):
        return 1
    else:
        return rc

# Entrypoint diagnostic for --no-cache runs, which compile without alien-run's import resolver: when that resolver
# fails, only the import-independent cases are diagnosed and the compiler still reports the real error.
# local
# !caps: (!fs-ro !try)
def xar_no_cache_entry_diagnostic(script_path: str, lib_dir: Any) -> Any:
    dr = xar_collect_script_deps(script_path, lib_dir)
    if al_truthy(head(dr)):
        return xar_entry_diagnostic(
            script_path,
            al_vec_get_or(tail(dr), 0, ""),
            al_vec_get_or(tail(dr), 1, None),
            True
        )
    else:
        sr = xar_try_read_file(script_path)
        if al_truthy(head(sr)):
            return xar_entry_diagnostic(script_path, tail(sr), None, None)
        else:
            return None

# Execute a script in --no-cache mode inside a private temp directory that is always removed after execution.
# !caps: (!io !fs !exec !try)
def xar_run_no_cache(opts: XarOpts, cli: str, compiler: str, lib_dir: Any) -> int:
    script_path = al_map_get_or(opts, "script", "")
    script_args = al_map_get_or(opts, "script-args", None)
    diag = xar_no_cache_entry_diagnostic(script_path, lib_dir)
    if (not (diag is None)):
        return xar_err(diag, 1)
    else:
        return xar_let_ok_with(
            e(xar_err(e, 1)),
            tmp_dir(xar_mktemp_dir("alien-run"))(),
            (
                lambda tmp_bin:
                    (
                        lambda cres:
                            (
                                (xar_rm_temp_dir(tmp_dir), xar_report_compile_fail(cres))[-1]
                                if (not al_eq(al_vec_get_or(cres, 0, sym("err")), sym("ok")))
                                else (
                                    lambda rc:
                                        (xar_rm_temp_dir(tmp_dir), rc)[-1]
                                )(xar_run_compiled(tmp_bin, script_path, script_args))
                            )
                    )(xar_compile_to_bin(cli, compiler, lib_dir, opts, script_path, tmp_bin))
            )(xar_path_join(tmp_dir, "script"))
        )

# Compute the candidate raw cache directory path without creating or mutating anything, for single-stat warm-hit probing.
# !caps: !exec
def xar_pick_fast_cache_dir(explicit: Any, repo_root: Any, proc_env: Any, proc_st: XarVecres) -> Any:
    if (not (explicit is None)):
        return explicit
    else:
        env_c = xar_getenv(proc_env, "ALIEN_SCRIPT_CACHE")
        if ((not (env_c is None)) and (al_len(env_c) > 0)):
            return env_c
        elif (not (repo_root is None)):
            return xar_path_join(xar_path_join(repo_root, ".build_cache"), "scripts")
        elif (al_truthy(al_vec_get_or(proc_st, 0, None)) and (not (al_vec_get_or(proc_st, 1, None) is None))):
            td_raw = xar_getenv(proc_env, "TMPDIR")
            td = (td_raw if ((not (td_raw is None)) and (al_len(td_raw) > 0)) else "/tmp")
            return (td + "/alien-script-cache-" + al_vec_get_or(proc_st, 1, ""))
        else:
            return None

# Compute the speculative hint key for (opts, compiler, cli, src, mods) using zero-fork sys-lstat on canonical tool paths.
# !caps: (!fs-ro !try)
def xar_make_hint_key(opts: XarOpts, compiler: str, cli: str, src: str, mods: list[XarVecres]) -> Any:
    rp1 = xar_realpath(compiler)
    rp2 = xar_realpath(cli)
    if ((rp1 is None) or (rp2 is None)):
        return None
    else:
        st1 = sys_lstat(rp1)
        st2 = sys_lstat(rp2)
        if (al_truthy(xar_reg_stat_p(st1)) and al_truthy(xar_reg_stat_p(st2))):
            return xar_compute_hint_key(opts, rp1, st1, rp2, st2, src, mods)
        else:
            return None

# Read an untrusted speculative 64-hex hint key from canon-dir/.hint-<hkey> when it is a small 0600 regular file.
# !caps: (!fs-ro !try)
def xar_read_valid_hint_key(canon_dir: str, hkey: str) -> Any:
    hpath = xar_path_join(canon_dir, (".hint-" + hkey))
    st_h = sys_lstat(hpath)
    if (not (al_truthy(xar_reg_stat_p(st_h)) and
        al_num_eq((nth(2, st_h) & 4095), 384) and
        (nth(0, st_h) <= 128))):
        return None
    else:
        hr = xar_try_mmap_file(hpath)
        if (head(hr) is None):
            return None
        else:
            cand_key = xar_trim(tail(hr))
            if al_truthy(xar_hex64_p(cand_key)):
                return cand_key
            else:
                return None

# Return `(cons canon-path lstat-tuple)` avoiding redundant ancestor `xar-realpath` walks when `p` is already clean & non-symlink.
# local
# !caps: (!fs-ro !try)
def xar_fast_canon_reg(p: str) -> Any:
    st0 = (sys_lstat(p) if al_truthy(xar_abs_clean_p(p)) else None)
    if al_truthy(xar_reg_stat_p(st0)):
        return cons(p, st0)
    else:
        rp = xar_realpath(p)
        if (rp is None):
            return None
        else:
            st = sys_lstat(rp)
            if al_truthy(xar_reg_stat_p(st)):
                return cons(rp, st)
            else:
                return None

# Execute the single combined stat check + sentinel/sidecar/binary mmap verification for a speculative warm-hit candidate.
# !caps: (!fs-ro !exec !try)
def xar_verify_fast_warm_entry(canon_dir: str, st_dir0: Any, sent: str, st_sent: Any, rp_comp: str, st_c1: Any, rp_cli: str, st_c2: Any, cand_key: str, opts: XarOpts, body_sha: str, uid_str: str) -> XarTagresult:
    entry = xar_path_join(canon_dir, ("script-" + cand_key))
    sidecar = (entry + ".sha256")
    st_bin = sys_lstat(entry)
    st_sha = sys_lstat(sidecar)
    if (not (al_truthy(xar_reg_stat_p(st_bin)) and
        al_num_eq((nth(2, st_bin) & 4095), 448) and
        al_truthy(xar_reg_stat_p(st_sha)) and
        al_num_eq((nth(2, st_sha) & 4095), 384))):
        return cons(sym("miss"), None)
    else:
        bs = xar_stat_batch(None, [canon_dir, sent, rp_comp, rp_cli, entry, sidecar])
        if (head(bs) is None):
            return cons(sym("miss"), None)
        else:
            recs = tail(bs)
            r_dir = nth(0, recs)
            r_sent = nth(1, recs)
            r_comp = nth(2, recs)
            r_cli = nth(3, recs)
            r_bin = nth(4, recs)
            r_sha = nth(5, recs)
            if (not (al_truthy(xar_stat_rec_dir_0700_p(r_dir, uid_str)) and
                al_truthy(xar_stat_rec_reg_p(r_sent, uid_str, 384)) and
                al_truthy(xar_stat_rec_any_reg_p(r_comp)) and
                al_truthy(xar_stat_rec_any_reg_p(r_cli)) and
                al_truthy(xar_stat_rec_reg_p(r_bin, uid_str, 448)) and
                al_truthy(xar_stat_rec_reg_p(r_sha, uid_str, 384)))):
                return cons(sym("miss"), None)
            else:
                tool_fp = (rp_comp + ":" + al_at(r_comp, 3) + "\n" + rp_cli + ":" + al_at(r_cli, 3))
                real_key = xar_compute_cache_key_sha(opts, tool_fp, body_sha)
                if (not al_equal(real_key, cand_key)):
                    return cons(sym("miss"), None)
                else:
                    sent_r = xar_try_mmap_file(sent)
                    sr = xar_try_mmap_file(sidecar)
                    br = xar_try_mmap_file(entry)
                    if (al_truthy(head(sent_r)) and
                        al_equal(st_sent, sys_lstat(sent)) and
                        al_equal(xar_trim(tail(sent_r)), uid_str) and
                        al_truthy(head(sr)) and
                        al_equal(st_sha, sys_lstat(sidecar)) and
                        al_truthy(xar_hex64_p(xar_trim(tail(sr)))) and
                        al_truthy(head(br)) and
                        al_equal(st_bin, sys_lstat(entry)) and
                        al_equal(st_c1, sys_lstat(rp_comp)) and
                        al_equal(st_c2, sys_lstat(rp_cli)) and
                        al_equal(st_dir0, sys_lstat(canon_dir)) and
                        al_equal(xar_trim(tail(sr)), xar_sha256_hex(tail(br)))):
                        return cons(sym("hit"), entry)
                    else:
                        return cons(sym("miss"), None)

# Attempt a single-stat warm cache hit verifying cache-dir, sentinel (nlink=1), compiler/cli (dev/ino/ctime), entry (nlink=1), sidecar (nlink=1), and SHA-256.
# Returns ('hit . bin-path), ('sec . err-msg), or ('miss . nil).
# !caps: (!fs-ro !exec !try)
def xar_try_fast_warm_hit(raw_dir: Any, opts: XarOpts, compiler: str, cli: str, src: str, mods: list[XarVecres], proc_env: Any, proc_st: XarVecres, mnts: Any) -> XarTagresult:
    if ((raw_dir is None) or al_num_eq(al_len(raw_dir), 0) or al_truthy(xar_has_bad_ctrl_p(raw_dir))):
        return cons(sym("miss"), None)
    else:
        shit = xar_path_symlink_hit(raw_dir, proc_env)
        if (not (shit is None)):
            return cons(sym("sec"), ("Security error: refusing symlinked cache directory: " + shit))
        elif (not al_truthy(al_vec_get_or(proc_st, 2, None))):
            return cons(sym("miss"), None)
        else:
            uid_str = al_vec_get_or(proc_st, 1, "")
            clean = xar_strip_trailing_slashes(raw_dir, al_len(raw_dir))
            st_dir0 = sys_lstat(clean)
            if (not (al_truthy(xar_dir_stat_p(st_dir0)) and al_num_eq((nth(2, st_dir0) & 4095), 448))):
                return cons(sym("miss"), None)
            else:
                canon_dir = (clean if al_truthy(xar_abs_clean_p(clean)) else xar_realpath(clean))
                if ((canon_dir is None) or (not al_truthy(xar_posix_dac_mount_p(mnts, canon_dir)))):
                    return cons(sym("miss"), None)
                else:
                    sent = xar_path_join(canon_dir, ".alien-run-v2-owner")
                    st_sent = sys_lstat(sent)
                    c1 = (
                        xar_fast_canon_reg(compiler)
                        if (al_truthy(xar_reg_stat_p(st_sent)) and al_num_eq((nth(2, st_sent) & 4095), 384))
                        else None
                    )
                    c2 = (xar_fast_canon_reg(cli) if (not (c1 is None)) else None)
                    if (c2 is None):
                        return cons(sym("miss"), None)
                    else:
                        rp_comp = head(c1)
                        st_c1 = tail(c1)
                        rp_cli = head(c2)
                        st_c2 = tail(c2)
                        body_sha = xar_build_key_body_sha(src, mods)
                        hkey = xar_compute_hint_key_sha(opts, rp_comp, st_c1, rp_cli, st_c2, body_sha)
                        cand_key = xar_read_valid_hint_key(canon_dir, hkey)
                        if (cand_key is None):
                            return cons(sym("miss"), None)
                        else:
                            return xar_verify_fast_warm_entry(canon_dir, st_dir0, sent, st_sent, rp_comp, st_c1, rp_cli, st_c2, cand_key, opts, body_sha, uid_str)

# Compile/fetch a script in cached mode, then either print the binary path (--build-only) or execute it.
# !caps: (!io !fs !exec !try)
def xar_run_cached(opts: XarOpts, cli: str, compiler: str, lib_dir: Any, repo_root: Any, proc_env: Any, proc_st: XarVecres, mnts: Any) -> int:
    return xar_run_cached_try(opts, cli, compiler, lib_dir, repo_root, proc_env, proc_st, mnts, 1)

# One cached-mode attempt; re-hashes and recompiles (at most 3 attempts) when a source changed during compilation.
# local
# !caps: (!io !fs !exec !try)
def xar_run_cached_try(opts: XarOpts, cli: str, compiler: str, lib_dir: Any, repo_root: Any, proc_env: Any, proc_st: XarVecres, mnts: Any, attempt: int) -> int:
    script_path = al_map_get_or(opts, "script", "")
    script_args = al_map_get_or(opts, "script-args", None)
    build_only = al_map_get_or(opts, "build-only", None)
    return xar_let_ok_with(
        e(xar_err(e, 1)),
        (deps(xar_collect_script_deps(script_path, lib_dir)))(),
        (
            lambda src:
                (
                    lambda mods:
                        (
                            lambda raw_cdir:
                                (
                                    lambda fast:
                                        (xar_err(tail(fast), 1) if al_eq(head(fast), sym("sec")) else ((
                                            lambda bin_path:
                                                (
                                                    (print(bin_path), 0)[-1]
                                                    if al_truthy(build_only)
                                                    else xar_run_compiled(bin_path, script_path, script_args)
                                                )
                                        )(tail(fast)) if al_eq(head(fast), sym("hit")) else xar_let_ok_with(
                                            e(xar_err(e, 1)),
                                            (cache_dir(xar_resolve_cache_dir(al_map_get_or(opts, "cache-dir", None), repo_root, proc_env, proc_st, mnts)))(tool_fp(xar_stat_fingerprint(compiler, cli))),
                                            (
                                                lambda key:
                                                    (
                                                        lambda hkey:
                                                            (
                                                                lambda hit:
                                                                    (
                                                                        (
                                                                            lambda bin_path:
                                                                                (xar_refresh_hint_best_effort(cache_dir, hkey, key), (
                                                                                    (print(bin_path), 0)[-1]
                                                                                    if al_truthy(build_only)
                                                                                    else xar_run_compiled(bin_path, script_path, script_args)
                                                                                ))[-1]
                                                                        )(tail(hit))
                                                                        if (not (hit is None))
                                                                        else (
                                                                            lambda diag:
                                                                                (
                                                                                    xar_err(diag, 1)
                                                                                    if (not (diag is None))
                                                                                    else (
                                                                                        lambda sres:
                                                                                            ((
                                                                                                lambda bin_path:
                                                                                                    (
                                                                                                        (print(bin_path), 0)[-1]
                                                                                                        if al_truthy(build_only)
                                                                                                        else xar_run_compiled(bin_path, script_path, script_args)
                                                                                                    )
                                                                                            )(al_vec_get_or(sres, 1, "")) if al_eq(al_vec_get_or(sres, 0, sym("sys-err")), sym("ok")) else (xar_report_compile_fail(sres) if al_eq(al_vec_get_or(sres, 0, sym("sys-err")), sym("err")) else (xar_run_cached_try(opts, cli, compiler, lib_dir, repo_root, proc_env, proc_st, mnts, al_wrap((attempt + 1))) if (al_eq(al_vec_get_or(sres, 0, sym("sys-err")), sym("changed")) and (attempt < 3)) else (xar_err(
                                                                                                ("script or imported module sources kept changing during compilation (" + str(attempt) + " attempts); refusing to cache a binary that does not match them"),
                                                                                                1
                                                                                            ) if al_eq(al_vec_get_or(sres, 0, sym("sys-err")), sym("changed")) else xar_err(al_vec_get_or(sres, 1, "cache compile error"), 1)))))
                                                                                    )(xar_cache_compile_store(cache_dir, key, hkey, cli, compiler, lib_dir, opts, script_path, tool_fp, src, mods))
                                                                                )
                                                                        )(xar_entry_diagnostic(script_path, src, mods, True))
                                                                    )
                                                            )(xar_cache_check(cache_dir, key, proc_st, mnts))
                                                    )(xar_make_hint_key(opts, compiler, cli, src, mods))
                                            )(xar_compute_cache_key(opts, tool_fp, src, mods))
                                        )))
                                )(xar_try_fast_warm_hit(raw_cdir, opts, compiler, cli, src, mods, proc_env, proc_st, mnts))
                        )(xar_pick_fast_cache_dir(al_map_get_or(opts, "cache-dir", None), repo_root, proc_env, proc_st))
                )(al_vec_get_or(deps, 1, None))
        )(al_vec_get_or(deps, 0, ""))
    )

# Check whether a single capability token is one of the 9 supported static capability names.
def xar_caps_name_ok_p(s):
    return (
        al_equal(s, "io") or
        (
            al_equal(s, "fs-ro") or
            (
                al_equal(s, "fs-rw") or
                (
                    al_equal(s, "fs") or
                    (
                        al_equal(s, "net") or
                        (al_equal(s, "exec") or (al_equal(s, "actors") or (al_equal(s, "jit") or al_equal(s, "try"))))
                    )
                )
            )
        )
    )

# Validate each comma-separated capability token inside a --caps specification.
def xar_caps_parts_valid_loop(s, n, start, i):
    if (i >= n):
        return xar_caps_name_ok_p(al_sub(s, start, n))
    elif al_num_eq(al_at(s, i), 44):
        return (
            xar_caps_parts_valid_loop(s, n, al_wrap((i + 1)), al_wrap((i + 1)))
            if al_truthy(xar_caps_name_ok_p(al_sub(s, start, i)))
            else None
        )
    else:
        return xar_caps_parts_valid_loop(s, n, start, al_wrap((i + 1)))

# Accept none, all, *, empty string, or a comma-separated list of known capability names.
def xar_caps_valid_p(s):
    return (
        True
        if al_equal(s, "")
        else (
            True
            if al_equal(s, "none")
            else (
                True
                if al_equal(s, "all")
                else (True if al_equal(s, "*") else xar_caps_parts_valid_loop(s, al_len(s), 0, 0))
            )
        )
    )

# Print alien-run usage and option reference to stdout.
# !caps: !io
def xar_print_help() -> int:
    print("Usage: alien-run [options] [--] <script.aln> [script-args...]")
    print("Options:")
    print("  --lib-dir <dir>       Module library root (default: auto-detected <repo>/lib from runner/CLI build/ parent)")
    print("  --compiler <path>     Path to alien-compiler (default: sibling of alien-run or PATH)")
    print("  --cli <path>          Path to alien CLI (default: sibling of alien-run or PATH)")
    print("  --cache-dir <dir>     Binary cache directory (default: $ALIEN_SCRIPT_CACHE, else <repo>/.build_cache/scripts, else ${TMPDIR:-/tmp}/alien-script-cache-<uid>)")
    print("  --caps <list>         Enforce static capability isolation at compile time (none, all, *, or comma list)")
    print("  --check-contracts     Enable runtime requires/ensures contract checks")
    print("  --fast                Use warm compile daemon when running (falls back to cold)")
    print("  --shake               Enable dead-code elimination for smaller cached binaries")
    print("  --build-only          Compile/fetch cached ELF binary and print its path (do not execute)")
    print("  --no-cache            Bypass binary cache and compile into a private temp dir (also via ALIEN_SCRIPT_NO_CACHE=1)")
    print("  --no-typecheck        Skip offline static type checking for faster script launch")
    print("  --strict-types        Require explicit type annotations on all top-level defs and reject implicit any")
    print("  -O2, --O2, --o2       Compile script with -O2 optimization")
    print("  --gc-size <N>, --gc-thresh <N>  Tune alien-run's own runtime GC heap (and --self-test children); pass after <script.aln> to tune the script's heap")
    print("  --self-test           Run the built-in self-test suite")
    print("  -h, --help            Print usage and exit 0")
    return 0

# Initialize the default CLI option map.
def xar_default_opts() -> XarOpts:
    return {}

# Consume a required string value for flag and continue parsing alien-run options.
def xar_take_opt(flag: str, rest: XarStrlist, opts: XarOpts, key: str) -> XarResult:
    if (rest is None):
        return cons(None, ("missing value for " + flag))
    else:
        return xar_parse_args_loop(tail(rest), map_put(opts, key, head(rest)))

# Consume, lowercase, and validate a --caps argument before continuing option parsing.
def xar_take_caps(rest, opts):
    if (rest is None):
        return cons(None, "missing value for --caps")
    else:
        v = string_downcase(head(rest))
        if al_truthy(xar_caps_valid_p(v)):
            return xar_parse_args_loop(tail(rest), map_put(opts, "caps", v))
        else:
            return cons(
                None,
                ("invalid --caps value: " + head(rest) + " (valid: none, all, or a comma-separated list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try)")
            )

# Accumulate ASCII decimal digits in [0, 4294967296] without 61-bit fixnum wraparound or BigInt allocation.
# local
def xar_gc_size_loop(s: str, i: int, n: int, acc: int) -> bool:
    if (i >= n):
        return True
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            d = al_wrap((c - 48))
            if ((acc > 429496729) or (al_num_eq(acc, 429496729) and (d > 6))):
                return None
            else:
                return xar_gc_size_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return None

# Return true when `s` is a non-empty unsigned decimal integer in 0..4294967296 (matching alien-runner and alien).
# local
def xar_gc_size_ok_p(s: str) -> bool:
    n = al_len(s)
    return (xar_gc_size_loop(s, 0, n, 0) if (n > 0) else None)

# Parse alien-run options up to '--' or the first positional <script.aln>, forwarding all subsequent args verbatim.
def xar_parse_args_loop(args: XarStrlist, opts: XarOpts) -> XarResult:
    if (args is None):
        return cons(True, opts)
    else:
        a = head(args)
        rest = tail(args)
        if al_equal(a, "--"):
            if (rest is None):
                return cons(None, "missing <script.aln> after --")
            else:
                return cons(True, map_put(map_put(opts, "script", head(rest)), "script-args", tail(rest)))
        elif (al_equal(a, "-h") or al_equal(a, "--help")):
            return cons(True, map_put(opts, "help", True))
        elif al_equal(a, "--self-test"):
            return xar_parse_args_loop(rest, map_put(opts, "self-test", True))
        elif al_equal(a, "--build-only"):
            return xar_parse_args_loop(rest, map_put(opts, "build-only", True))
        elif al_equal(a, "--no-cache"):
            return xar_parse_args_loop(rest, map_put(opts, "no-cache", True))
        elif al_equal(a, "--no-typecheck"):
            return xar_parse_args_loop(rest, map_put(opts, "no-typecheck", True))
        elif al_equal(a, "--strict-types"):
            return xar_parse_args_loop(rest, map_put(opts, "strict-types", True))
        elif (al_equal(a, "-O2") or al_equal(a, "--o2") or al_equal(a, "--O2")):
            return xar_parse_args_loop(rest, map_put(opts, "o2", True))
        elif al_equal(a, "--check-contracts"):
            return xar_parse_args_loop(rest, map_put(opts, "check-contracts", True))
        elif al_equal(a, "--fast"):
            return xar_parse_args_loop(rest, map_put(opts, "fast", True))
        elif al_equal(a, "--shake"):
            return xar_parse_args_loop(rest, map_put(opts, "shake", True))
        elif al_equal(a, "--caps"):
            return xar_take_caps(rest, opts)
        elif al_equal(a, "--lib-dir"):
            return xar_take_opt(a, rest, opts, "lib-dir")
        elif al_equal(a, "--compiler"):
            return xar_take_opt(a, rest, opts, "compiler")
        elif al_equal(a, "--cli"):
            return xar_take_opt(a, rest, opts, "cli")
        elif al_equal(a, "--cache-dir"):
            return xar_take_opt(a, rest, opts, "cache-dir")
        elif (al_equal(a, "--gc-size") or al_equal(a, "--gc-thresh")):
            if (rest is None):
                return cons(None, ("missing value for " + a))
            elif (not al_truthy(xar_gc_size_ok_p(head(rest)))):
                return cons(None, ("invalid integer for " + a + " (expected 0..4294967296): " + head(rest)))
            else:
                return xar_parse_args_loop(tail(rest), map_put(opts, "gc-size", head(rest)))
        elif al_truthy(xar_starts_with_dash_p(a)):
            return cons(None, ("unknown option: " + a))
        else:
            return cons(True, map_put(map_put(opts, "script", a), "script-args", rest))

# Number each check from both counters so adding a check cannot duplicate or skip a diagnostic ID.
# !caps: !io
def xar_st_record(ok: bool, name: str, detail: str, st: list[int]) -> list[int]:
    passed = al_vec_get_or(st, 0, 0)
    failed = al_vec_get_or(st, 1, 0)
    label = (str(al_wrap((al_wrap((passed + failed)) + 1))) + ". " + name)
    if al_truthy(ok):
        print(("[PASS] " + label + ((" (" + detail + ")") if (al_len(detail) > 0) else "")))
        return [al_wrap((passed + 1)), failed]
    else:
        print(("[FAIL] " + label + ((": " + detail) if (al_len(detail) > 0) else "")))
        return [passed, al_wrap((failed + 1))]

# Read a portable stat stamp for self-tests that compare cached inode metadata.
# !caps: !exec
def xar_st_stamp(fmt: str, path: str) -> str:
    cmd = ("PATH=/usr/bin:/bin; " + xar_sh_portable_fns() + "st \"$1\" -- \"$2\"")
    ex = sys_exec(["/bin/sh", "-c", cmd, "_", fmt, path], "")
    out = xar_trim(nth(1, ex))
    if al_num_eq(nth(0, ex), 0):
        return out
    else:
        return ""

# Count non-dot entries in a directory (used to confirm --no-cache leaves zero temp directories behind).
# !caps: !fs-ro
def xar_st_dir_entry_count(dir: str) -> int:
    xs = sys_readdir(dir)
    return xar_st_count_real_entries(xs, 0)

# Tail-recursively count directory entries excluding "." and "..".
def xar_st_count_real_entries(xs: XarStrlist, acc: int) -> int:
    if (xs is None):
        return acc
    else:
        e = head(xs)
        if (al_equal(e, ".") or al_equal(e, "..")):
            return xar_st_count_real_entries(tail(xs), acc)
        else:
            return xar_st_count_real_entries(tail(xs), al_wrap((acc + 1)))

# Verify that every element of a string list is pairwise distinct (for cache key separation checks).
def xar_st_all_distinct_p(xs):
    if (xs is None):
        return True
    elif al_truthy(xar_str_list_contains_p(tail(xs), head(xs))):
        return None
    else:
        return xar_st_all_distinct_p(tail(xs))

# Build base invocation prefix for child self-test runs, forwarding resolved --cli, --compiler, and optional --gc-size.
def xar_st_base_cmd(self_exe: str, cli: str, compiler: str, gc_size: Any) -> XarStrlist:
    if (not (gc_size is None)):
        return [self_exe, "--gc-size", gc_size, "--cli", cli, "--compiler", compiler]
    else:
        return [self_exe, "--cli", cli, "--compiler", compiler]

# Run a child alien-run invocation and return #(rc out err elapsed-ns).
# !caps: (!io !exec)
def xar_st_exec(cmd: XarStrlist) -> XarVecres:
    t0 = sys_time_ns()
    ex = sys_exec(cmd, "")
    t1 = sys_time_ns()
    return [xar_norm_rc(nth(0, ex)), nth(1, ex), nth(2, ex), (t1 - t0)]

# Run a child alien-run invocation with a custom TMPDIR to test --no-cache cleanup isolation.
# !caps: (!io !exec)
def xar_st_exec_tmpdir(tmpdir: str, cmd: XarStrlist) -> XarVecres:
    return xar_st_exec(append(["/bin/sh", "-c", "TMPDIR=\"$1\"; export TMPDIR; shift; exec -- \"$@\"", "_", tmpdir], cmd))

# Run a child alien-run invocation with custom TMPDIR and ALIEN_SCRIPT_NO_CACHE=1 for env bypass tests.
# !caps: (!io !exec)
def xar_st_exec_env_nocache(tmpdir: str, cmd: XarStrlist) -> XarVecres:
    return xar_st_exec(append(
        [
            "/bin/sh",
            "-c",
            "TMPDIR=\"$1\"; ALIEN_SCRIPT_NO_CACHE=1; export TMPDIR ALIEN_SCRIPT_NO_CACHE; shift; exec -- \"$@\"",
            "_",
            tmpdir
        ],
        cmd
    ))

# Return t iff string s ends with exact suffix sfx.
def xar_ends_with_p(s: str, sfx: str) -> bool:
    slen = al_len(s)
    flen = al_len(sfx)
    return (xar_match_at_loop(s, al_wrap((slen - flen)), sfx, 0, flen) if (slen >= flen) else None)

# Read inode:nlink to verify hardlink rejection and inode replacement.
# !caps: !exec
def xar_st_ino_nlink(path: str) -> str:
    return xar_st_stamp("%i:%h", path)

# Check mountinfo over-mount guards, hardlink nlink == 1 enforcement, and realpath trailing-slash rules.
# local
# !caps: (!io !fs !exec !try)
def xar_st_audit_fs_checks(base: XarStrlist, work: str, st0: list[int]) -> list[int]:
    mi1 = ("100 1 0:30 / / rw,relatime - ext4 /dev/vda1 rw\n" + "101 100 0:79 / /a/parent/sub rw,relatime - tmpfs tmpfs rw\n" + "102 100 0:80 / /a/parent rw,noexec,relatime - tmpfs tmpfs rw\n")
    mi2 = (mi1 + "103 102 0:81 / /a/parent/sub rw,relatime - tmpfs tmpfs rw\n")
    mi3 = (mi2 + "104 102 0:82 / /a/parent rw,noexec,relatime - tmpfs tmpfs rw\n")
    mi4 = ("100 1 0:30 / / rw,relatime - ext4 /dev/vda1 rw\n" + "101 100 0:79 / /a/parent/sub rw,relatime - ext4 /dev/vda2 rw\n" + "102 100 0:80 / /a/parent rw,relatime - fuse fuse rw\n")
    mi5 = ("100 1 0:30 / / rw,relatime - ext4 /dev/vda1 rw\n" + "101 100 0:79 / /a/parent/sub rw,relatime - tmpfs tmpfs rw\n" + "102 100 0:80 / /a/parent rw,relatime - vfat /dev/vda3 rw\n")
    ok15 = (
        (
            (
                al_bool((not al_truthy(xar_mount_exec_ok_p(mi3, "/a/parent/sub/comp")))) and
                (
                    al_bool((not al_truthy(xar_posix_dac_mount_p(mi4, "/a/parent/sub/c")))) and
                    al_bool((not al_truthy(xar_posix_dac_mount_p(mi5, "/a/parent/sub/c"))))
                )
            )
            if al_truthy(xar_mount_exec_ok_p(mi2, "/a/parent/sub/comp"))
            else None
        )
        if (not al_truthy(xar_mount_exec_ok_p(mi1, "/a/parent/sub/comp")))
        else None
    )
    st15 = xar_st_record(ok15, "mountinfo hierarchy/over-mount guards (noexec & non-POSIX-DAC)", ("5 over-mount cases verified" if al_truthy(ok15) else "over-mount bypassed"), st0)
    hl_cache = xar_path_join(work, "hl_cache")
    hl_other = xar_path_join(work, "hl_other")
    hl_script = xar_path_join(work, "hl_s.aln")
    _mhl = sys_mkdir(hl_other)
    _whl = write_file(hl_script, "(def xa-cli-main () !io (print \"hl-ok\") 0)\n")
    r16_0 = xar_m_st_run(base, "--cache-dir", hl_cache, "--build-only", hl_script)
    hl_bin = xar_trim(al_vec_get_or(r16_0, 1, ""))
    hl_sha = (hl_bin + ".sha256")
    hl_sent = xar_path_join(hl_cache, ".alien-run-v2-owner")
    in1 = xar_st_ino_nlink(hl_bin)
    _l1 = sys_exec(["ln", "--", hl_bin, xar_path_join(hl_other, "b1")], "")
    _l2 = sys_exec(["ln", "--", hl_sent, xar_path_join(hl_other, "s1")], "")
    r16_1 = xar_m_st_run(base, "--cache-dir", hl_cache, hl_script)
    in2 = xar_st_ino_nlink(hl_bin)
    sn2 = xar_st_ino_nlink(hl_sent)
    _l3 = sys_exec(["ln", "--", hl_bin, xar_path_join(hl_other, "b2")], "")
    r16_2 = xar_m_st_run(base, "--cache-dir", hl_cache, hl_script)
    in3 = xar_st_ino_nlink(hl_bin)
    sh3 = xar_st_ino_nlink(hl_sha)
    _l4 = sys_exec(["ln", "--", hl_sha, xar_path_join(hl_other, "h4")], "")
    r16_3 = xar_m_st_run(base, "--cache-dir", hl_cache, hl_script)
    sh4 = xar_st_ino_nlink(hl_sha)
    ok16 = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (xar_ends_with_p(sh4, ":1") if (not al_equal(sh3, sh4)) else None)
                                        if al_truthy(xar_m_ok_out(r16_3, "hl-ok\n"))
                                        else None
                                    )
                                    if al_truthy(xar_ends_with_p(in3, ":1"))
                                    else None
                                )
                                if (not al_equal(in2, in3))
                                else None
                            )
                            if al_truthy(xar_m_ok_out(r16_2, "hl-ok\n"))
                            else None
                        )
                        if al_truthy(xar_ends_with_p(sn2, ":1"))
                        else None
                    )
                    if al_truthy(xar_ends_with_p(in2, ":1"))
                    else None
                )
                if (not al_equal(in1, in2))
                else None
            )
            if al_truthy(xar_m_ok_out(r16_1, "hl-ok\n"))
            else None
        )
        if al_truthy(xar_m_rc0(r16_0))
        else None
    )
    st16 = xar_st_record(ok16, "cache fast path enforces nlink == 1 on sentinel/binary/sidecar", (
        "hardlinks rejected & replaced"
        if al_truthy(ok16)
        else (in1 + " -> " + in2 + " -> " + in3 + " / " + sh3 + " -> " + sh4)
    ), st15)
    rp_file = xar_path_join(work, "rp_reg_file")
    rp_dir = xar_path_join(work, "rp_real_dir")
    rp_bad = xar_path_join(work, "rp_bad_slash")
    rp_flink = xar_path_join(work, "rp_file_link")
    rp_bad_ch = xar_path_join(work, "rp_bad_chain")
    rp_good = xar_path_join(work, "rp_good_slash")
    rp_dlink = xar_path_join(work, "rp_dir_link")
    rp_good_ch = xar_path_join(work, "rp_good_chain")
    _wrf = write_file(rp_file, "x")
    _mrd = sys_mkdir(rp_dir)
    _rl1 = sys_exec(["ln", "-s", (rp_file + "/"), rp_bad], "")
    _rl2 = sys_exec(["ln", "-s", rp_file, rp_flink], "")
    _rl3 = sys_exec(["ln", "-s", (rp_flink + "/"), rp_bad_ch], "")
    _rl4 = sys_exec(["ln", "-s", (rp_dir + "/"), rp_good], "")
    _rl5 = sys_exec(["ln", "-s", rp_dir, rp_dlink], "")
    _rl6 = sys_exec(["ln", "-s", (rp_dlink + "/"), rp_good_ch], "")
    rp_dir_c = xar_realpath(rp_dir)
    ok17 = (
        al_bool((xar_realpath(rp_bad) is None)) and
        (
            al_bool((xar_realpath(rp_bad_ch) is None)) and
            (
                al_bool((not (rp_dir_c is None))) and
                (al_equal(xar_realpath(rp_good), rp_dir_c) and al_equal(xar_realpath(rp_good_ch), rp_dir_c))
            )
        )
    )
    return xar_st_record(ok17, "xar-realpath preserves trailing '/' on symlink targets", ("file/ -> nil, dir/ -> dir" if al_truthy(ok17) else "trailing-slash mismatch"), st16)

# Check tool discovery, dev:ino:ctime fingerprinting, ALIEN_SCRIPT_PATH sanitizing, and hostile shell envs.
# local
# !caps: (!io !fs !exec !try)
def xar_st_audit_env_checks(self_exe: str, cli: str, compiler: str, base: XarStrlist, work: str, cache_dir: str, fast_script: str, st17: list[int]) -> list[int]:
    f3_sh = ("set -eu; w=\"$1\"; self=\"$2\"; cli=\"$3\"; comp=\"$4\"; fast=\"$5\"; cdir=\"$6\"; " + "mkdir -p \"$w/inst1/bin\" \"$w/evil1/build\" \"$w/inst2/bin\" \"$w/evil2/lib\"; " + "cp -- \"$self\" \"$w/inst1/bin/alien-run\"; " + "printf '#!/bin/sh\\ntouch -- \"%s/PWNED_TOOL\"\\nexit 1\\n' \"$w/evil1\" > \"$w/evil1/build/alien\"; " + "cp -- \"$w/evil1/build/alien\" \"$w/evil1/build/alien-compiler\"; " + "chmod -- 755 \"$w/evil1/build/alien\" \"$w/evil1/build/alien-compiler\"; " + "cli_dir=$(dirname -- \"$cli\"); comp_dir=$(dirname -- \"$comp\"); " + "out1=$(cd \"$w/evil1\" && PATH=\"$cli_dir:$comp_dir:/usr/bin:/bin\" \"$w/inst1/bin/alien-run\" --cache-dir \"$cdir\" \"$fast\"); " + "[ \"$out1\" = \"fast-ok\" ]; [ ! -e \"$w/evil1/PWNED_TOOL\" ]; " + "cp -- \"$self\" \"$w/inst2/bin/alien-run\"; cp -- \"$cli\" \"$w/inst2/bin/alien\"; cp -- \"$comp\" \"$w/inst2/bin/alien-compiler\"; " + "printf '; marker\\n' > \"$w/evil2/lib/macros.aln\"; " + "printf '(module evilmod (export evil-val) (def evil-val () 99))\\n' > \"$w/evil2/lib/evilmod.aln\"; " + "printf '(import evilmod)\\n(def xa-cli-main () !io (print (evil-val)) 0)\\n' > \"$w/imp_evil.aln\"; " + "if (cd \"$w/evil2\" && \"$w/inst2/bin/alien-run\" --cache-dir \"$w/c_evil2\" \"$w/imp_evil.aln\" >/dev/null 2>&1); then exit 9; fi; " + "exit 0")
    r18 = xar_st_exec(["/bin/sh", "-c", f3_sh, "_", work, self_exe, cli, compiler, fast_script, cache_dir])
    ok18 = xar_m_rc0(r18)
    st18 = xar_st_record(ok18, "no untrusted CWD ./build/ tool or ./lib/ fallback (F3)", (
        "CWD hijack & lib injection blocked"
        if al_truthy(ok18)
        else ("rc=" + xar_m_rc_str(r18) + " " + al_vec_get_or(r18, 2, ""))
    ), st17)
    f4_sh = ("set -eu; " + xar_sh_portable_fns() + "w=\"$1\"; self=\"$2\"; cli=\"$3\"; comp=\"$4\"; " + "mkdir -p \"$w/fp/build\"; " + "cp -- \"$self\" \"$w/fp/build/alien-run\"; cp -- \"$cli\" \"$w/fp/build/alien\"; cp -- \"$comp\" \"$w/fp/build/alien-compiler\"; " + "printf '(def xa-cli-main () !io (print \"fp-v1\") 0)\\n' > \"$w/fp/s.aln\"; " + "out1=$(\"$w/fp/build/alien-run\" --cache-dir \"$w/fp/cache\" \"$w/fp/s.aln\"); [ \"$out1\" = \"fp-v1\" ]; " + "sz=$(st %s -- \"$w/fp/build/alien-compiler\"); " + "head -c \"$sz\" /dev/zero > \"$w/fp/build/c.new\"; chmod -- 0755 \"$w/fp/build/c.new\"; " + "touch -r \"$w/fp/build/alien-compiler\" \"$w/fp/build/c.new\"; mv_t \"$w/fp/build/c.new\" \"$w/fp/build/alien-compiler\"; " + "if \"$w/fp/build/alien-run\" --cache-dir \"$w/fp/cache\" \"$w/fp/s.aln\" >/dev/null 2>&1; then exit 9; fi; " + "exit 0")
    r19 = xar_st_exec(["/bin/sh", "-c", f4_sh, "_", work, self_exe, cli, compiler])
    ok19 = xar_m_rc0(r19)
    st19 = xar_st_record(ok19, "compiler dev:ino:ctime fingerprint invalidates same-size swap (F4)", ("same-size/mtime swap caused cache miss" if al_truthy(ok19) else ("rc=" + xar_m_rc_str(r19))), st18)
    f11_sh = ("set -eu; w=\"$1\"; cdir=\"$2\"; shift 2; " + "d=\"$w/d$(printf '\\001')x\"; mkdir -p -- \"$d\"; ln -s -- \"d$(printf '\\001')x\" \"$w/ctrl_link\"; " + "printf '(def xa-cli-main () (!io !exec) (let ((ex (sys-exec (list \"/bin/sh\" \"-c\" \"printf %%s \\\\\\\"\\${ALIEN_SCRIPT_PATH-UNSET}\\\\\\\"\") \"\"))) (print (nth 1 ex)) 0))\\n' > \"$d/s.aln\"; " + "out=$(cd \"$w\" && ALIEN_SCRIPT_PATH=/outer/stale/caller.aln \"$@\" --cache-dir \"$cdir\" ctrl_link/s.aln); " + "[ \"$out\" = \"UNSET\" ]")
    r20 = xar_st_exec(append(["/bin/sh", "-c", f11_sh, "_", work, cache_dir], base))
    ok20 = xar_m_rc0(r20)
    st20 = xar_st_record(ok20, "stale inherited ALIEN_SCRIPT_PATH unset on unresolvable script path (F11)", (
        "ALIEN_SCRIPT_PATH=UNSET"
        if al_truthy(ok20)
        else ("rc=" + xar_m_rc_str(r20) + " " + al_vec_get_or(r20, 2, ""))
    ), st19)
    bf_sh = ("set -eu; " + xar_sh_portable_fns() + "w=\"$1\"; self=\"$2\"; cli=\"$3\"; comp=\"$4\"; scr=\"$5\"; " + "decoy=\"$w/bf_decoy\"; mkdir -p -m 700 -- \"$decoy\"; printf ok > \"$decoy/keep\"; " + "c0777=\"$w/bf_cache777\"; mkdir -p -- \"$c0777\"; chmod -- 777 \"$c0777\"; " + "pbin=\"$w/bf_priv\"; mkdir -p -m 700 -- \"$pbin\"; " + "cp -- \"$cli\" \"$pbin/alien\"; cp -- \"$comp\" \"$pbin/alien-compiler\"; " + "chmod -- 700 \"$pbin/alien\" \"$pbin/alien-compiler\"; " + "out1=$(env \"BASH_FUNC_mktemp%%=() { printf '%s' '$decoy'; }\" \"BASH_FUNC_chmod%%=() { return 0; }\" " + "  \"SHELLOPTS=noexec:nounset\" \"$self\" --no-cache --cli \"$cli\" --compiler \"$comp\" \"$scr\"); " + "[ \"$out1\" = \"fast-ok\" ]; [ -f \"$decoy/keep\" ]; " + "out2=$(env \"BASH_FUNC_stat%%=() { case \\\"\\$2\\\" in '%u') /usr/bin/id -u;; '%a') echo 700;; '%u:%a') printf '%s:700' \\\"\\$(/usr/bin/id -u)\\\";; '%u:%a:%h') printf '%s:600:1' \\\"\\$(/usr/bin/id -u)\\\";; '%u:%h') printf '%s:1' \\\"\\$(/usr/bin/id -u)\\\";; esac; }\" " + "  \"BASH_FUNC_chmod%%=() { return 0; }\" \"SHELLOPTS=noexec\" " + "  \"$self\" --cache-dir \"$c0777\" --cli \"$cli\" --compiler \"$comp\" \"$scr\"); " + "[ \"$out2\" = \"fast-ok\" ]; [ \"$(st '%a' -- \"$c0777\")\" = \"700\" ]; " + "out3=$(env \"BASH_FUNC_[%%=() { return 1; }\" \"SHELLOPTS=noexec\" " + "  \"$self\" --no-cache --cli \"$pbin/alien\" --compiler \"$pbin/alien-compiler\" \"$scr\"); " + "[ \"$out3\" = \"fast-ok\" ]")
    r21 = xar_st_exec(["/bin/sh", "-c", bf_sh, "_", work, self_exe, cli, compiler, fast_script])
    ok21 = xar_m_rc0(r21)
    st21 = xar_st_record(ok21, "BASH_FUNC_* & SHELLOPTS=noexec cannot hijack mktemp, 0700 cache, or [ -x ]", (
        "mktemp/0700/exec-ok hardened"
        if al_truthy(ok21)
        else ("rc=" + xar_m_rc_str(r21) + " " + al_vec_get_or(r21, 2, ""))
    ), st20)
    eq_sh = ("set -eu; w=\"$1\"; self=\"$2\"; cli=\"$3\"; comp=\"$4\"; scr=\"$5\"; " + "ceq=\"$w/cache=eq\"; errf=\"$w/eq.err\"; " + "out=$(env SHELLOPTS=xtrace \"$self\" --cache-dir \"$ceq\" --cli \"$cli\" --compiler \"$comp\" \"$scr\" 2>\"$errf\"); " + "[ \"$out\" = \"fast-ok\" ]; [ ! -s \"$errf\" ]")
    r22 = xar_st_exec(["/bin/sh", "-c", eq_sh, "_", work, self_exe, cli, compiler, fast_script])
    ok22 = xar_m_rc0(r22)
    return xar_st_record(ok22, "SHELLOPTS=xtrace does not pollute stderr on '=' cache paths", (
        "stderr clean on '=' cache path"
        if al_truthy(ok22)
        else ("rc=" + xar_m_rc_str(r22) + " " + al_vec_get_or(r22, 2, ""))
    ), st21)

# Check filesystem, tool discovery, script path, and environment invariants after the core runner checks.
# !caps: (!io !fs !exec !try)
def xar_st_run_audit_checks(self_exe: str, cli: str, compiler: str, base: XarStrlist, work: str, cache_dir: str, fast_script: str, st0: list[int]) -> list[int]:
    st17 = xar_st_audit_fs_checks(base, work, st0)
    return xar_st_audit_env_checks(self_exe, cli, compiler, base, work, cache_dir, fast_script, st17)

# Run one entrypoint-diagnostic case and require exit status 1 with diag-sub on stderr and empty stdout.
# local
# !caps: (!io !exec)
def xar_st_entry_rejected_p(base: XarStrlist, flags: XarStrlist, script: str, diag_sub: str) -> bool:
    r = xar_st_exec(append(base, append(flags, [script])))
    return (
        (
            xar_str_contains_p(al_vec_get_or(r, 2, ""), diag_sub)
            if al_equal(al_vec_get_or(r, 1, "x"), "")
            else None
        )
        if al_num_eq(al_vec_get_or(r, 0, 0), 1)
        else None
    )

# Run self-test checks 24..26: scripts lacking an exported xa-cli-main fail closed instead of silently exiting 0,
# a source edited while it compiles is never cached under the key alien-run hashed, and killed runs' temps are swept.
# !caps: (!io !fs !exec !try)
def xar_st_run_entry_checks(cli: str, base: XarStrlist, work: str, st0: list[int]) -> list[int]:
    ep_main = xar_path_join(work, "ep_main.aln")
    ep_priv = xar_path_join(work, "ep_priv.aln")
    ep_unexp = xar_path_join(work, "ep_unexported.aln")
    ep_mod = xar_path_join(work, "ep_module.aln")
    ep_none = xar_path_join(work, "ep_none.aln")
    ep_top = xar_path_join(work, "ep_toplevel.aln")
    ep_call = xar_path_join(work, "ep_main_called.aln")
    ep_mac = xar_path_join(work, "ep_macro.aln")
    ep_gen = xar_path_join(work, "ep_generic.aln")
    ep_cache = xar_path_join(work, "ep_cache")
    _w1 = write_file(ep_main, "(def main () -> i64 !io (print \"main-ran\") 7)\n")
    _w2 = write_file(ep_priv, "(def- xa-cli-main () -> i64 !io (print \"priv-ran\") 7)\n")
    _w3 = write_file(
        ep_unexp,
        "(export helper)\n(def helper () 1)\n(def xa-cli-main () -> i64 !io (print \"unexp-ran\") 7)\n"
    )
    _w4 = write_file(
        ep_mod,
        "(module m (export xa-cli-main) (def xa-cli-main () -> i64 !io (print \"mod-ran\") 7))\n"
    )
    _w5 = write_file(ep_none, "(def helper () 1)\n(def run () -> i64 !io (print \"run-ran\") 7)\n")
    _w6 = write_file(ep_top, "(def helper () 1)\n(print \"top-ran\")\n")
    _w7 = write_file(ep_call, "(def main () -> i64 !io (print \"called-ran\") 0)\n(main)\n")
    _w8 = write_file(
        ep_mac,
        "(defmacro mk () '(def xa-cli-main () -> i64 !io (print \"macro-ran\") 5))\n(mk)\n"
    )
    _w9 = write_file(ep_gen, "(def (xa-cli-main a) () -> i64 !io (print \"generic-ran\") 6)\n")
    cf = ["--cache-dir", ep_cache]
    rej_ok = (
        (
            (
                (
                    (
                        (
                            xar_st_entry_rejected_p(base, cf, ep_none, "defines no xa-cli-main entrypoint")
                            if al_truthy(xar_st_entry_rejected_p(base, cf, ep_mod, "module-scoped"))
                            else None
                        )
                        if al_truthy(xar_st_entry_rejected_p(base, cf, ep_unexp, "omits xa-cli-main"))
                        else None
                    )
                    if al_truthy(xar_st_entry_rejected_p(base, cf, ep_priv, "defined with def- or defun-local"))
                    else None
                )
                if al_truthy(xar_st_entry_rejected_p(base, append(cf, ["--build-only"]), ep_main, "defines main but no xa-cli-main"))
                else None
            )
            if al_truthy(xar_st_entry_rejected_p(base, ["--no-cache"], ep_main, "defines main but no xa-cli-main entrypoint"))
            else None
        )
        if al_truthy(xar_st_entry_rejected_p(base, cf, ep_main, "defines main but no xa-cli-main entrypoint"))
        else None
    )
    r_top = xar_st_exec(append(base, append(cf, [ep_top])))
    r_call = xar_st_exec(append(base, append(cf, [ep_call])))
    r_mac = xar_st_exec(append(base, append(cf, [ep_mac])))
    r_gen = xar_st_exec(append(base, append(cf, [ep_gen])))
    left = (xar_st_dir_entry_count(ep_cache) if al_truthy(xar_dir_p(ep_cache)) else 0)
    ok24 = (
        (
            (
                (
                    al_bool(al_num_eq(al_vec_get_or(r_mac, 0, 1), 5)) and
                    (
                        al_equal(al_vec_get_or(r_mac, 1, ""), "macro-ran\n") and
                        (
                            al_bool(al_num_eq(al_vec_get_or(r_gen, 0, 1), 6)) and
                            al_equal(al_vec_get_or(r_gen, 1, ""), "generic-ran\n")
                        )
                    )
                )
                if al_truthy(xar_m_ok_out(r_call, "called-ran\n"))
                else None
            )
            if al_truthy(xar_m_ok_out(r_top, "top-ran\n"))
            else None
        )
        if al_truthy(rej_ok)
        else None
    )
    st24 = xar_st_record(ok24, "missing/private/unexported xa-cli-main fails closed (rc=1) instead of a silent exit 0", (
        "5 no-op entrypoints rejected; top-level, (main) call, macro & generic entrypoints still run"
        if al_truthy(ok24)
        else ("rejected=" + ("ok" if al_truthy(rej_ok) else "FAIL") + " top=" + xar_m_rc_str(r_top) + " call=" + xar_m_rc_str(r_call) + " macro=" + xar_m_rc_str(r_mac) + " generic=" + xar_m_rc_str(r_gen) + " cache-entries=" + str(left))
    ), st0)
    tt_dir = xar_path_join(work, "toctou")
    _md = sys_mkdir(tt_dir)
    tt_script = xar_path_join(tt_dir, "s.aln")
    tt_cli = xar_path_join(tt_dir, "fakecli")
    tt_cache = xar_path_join(tt_dir, "cache")
    v1_src = "(def xa-cli-main () -> i64 !io (print \"v1\") 0)\n"
    _wv1 = write_file(tt_script, v1_src)
    _wfc = write_file(
        tt_cli,
        ("#!/bin/sh\n" + "if [ ! -e \"$XAR_TT_DIR/marker\" ]; then : > \"$XAR_TT_DIR/marker\"; " + "printf '%s\\n' '(def xa-cli-main () -> i64 !io (print \"v2\") 0)' > \"$XAR_TT_DIR/s.aln\"; fi\n" + "exec \"$XAR_TT_CLI\" \"$@\"\n")
    )
    _cfc = sys_exec(["chmod", "--", "755", tt_cli], "")
    tt_env = ["/usr/bin/env", ("XAR_TT_DIR=" + tt_dir), ("XAR_TT_CLI=" + cli)]
    tt_cmd = append(tt_env, append(base, ["--cli", tt_cli, "--cache-dir", tt_cache, tt_script]))
    r25a = xar_st_exec(tt_cmd)
    _wv2 = write_file(tt_script, v1_src)
    r25b = xar_st_exec(tt_cmd)
    ok25 = (xar_m_ok_out(r25b, "v1\n") if al_truthy(xar_m_ok_out(r25a, "v2\n")) else None)
    st25 = xar_st_record(ok25, "source edited mid-compile is never cached under the pre-edit key", (
        "edit re-hashed & recompiled; restored source recompiled"
        if al_truthy(ok25)
        else ("run1=" + xar_m_out1(r25a) + " run2=" + xar_m_out1(r25b) + " " + al_vec_get_or(r25a, 2, "") + al_vec_get_or(r25b, 2, ""))
    ), st24)
    sw_cache = xar_path_join(work, "sweep_cache")
    sw_script = xar_path_join(work, "sweep_s.aln")
    _ws1 = write_file(sw_script, "(def xa-cli-main () -> i64 !io (print \"sw1\") 0)\n")
    r26a = xar_m_st_run(base, "--cache-dir", sw_cache, sw_script)
    sw_sh = ("set -eu; c=\"$1\"; mkdir -- \"$c/.tmp.stage.OLDX\" \"$c/.tmp.stage.NEWX\"; : > \"$c/.tmp.stage.OLDX/script\"; " + ": > \"$c/.tmp.hint-1\"; : > \"$c/.tmp.keep\"; " + "touch -t 200001010000 -- \"$c/.tmp.stage.OLDX\" \"$c/.tmp.hint-1\" \"$c/.tmp.keep\"")
    r26s = xar_st_exec(["/bin/sh", "-c", sw_sh, "_", sw_cache])
    _ws2 = write_file(sw_script, "(def xa-cli-main () -> i64 !io (print \"sw2\") 0)\n")
    r26b = xar_m_st_run(base, "--cache-dir", sw_cache, sw_script)
    ok26 = (
        (
            (
                (
                    (
                        (
                            al_bool((not (xar_try_lstat(xar_path_join(sw_cache, ".tmp.keep")) is None)))
                            if al_truthy(xar_dir_p(xar_path_join(sw_cache, ".tmp.stage.NEWX")))
                            else None
                        )
                        if (xar_try_lstat(xar_path_join(sw_cache, ".tmp.hint-1")) is None)
                        else None
                    )
                    if (xar_try_lstat(xar_path_join(sw_cache, ".tmp.stage.OLDX")) is None)
                    else None
                )
                if al_truthy(xar_m_ok_out(r26b, "sw2\n"))
                else None
            )
            if al_truthy(xar_m_rc0(r26s))
            else None
        )
        if al_truthy(xar_m_rc0(r26a))
        else None
    )
    st26 = xar_st_record(ok26, "day-old staging dirs/temps of killed runs are swept on the next cold compile", (
        "stale stage dir & hint temp removed; fresh stage dir kept"
        if al_truthy(ok26)
        else ("rc=" + xar_m_rc_str(r26a) + "/" + xar_m_rc_str(r26s) + "/" + xar_m_rc_str(r26b) + " " + al_vec_get_or(r26s, 2, ""))
    ), st25)
    return st26

# Run self-test checks 27 and 28: an edit to only a transitively imported --lib-dir module (same size, mtime put back) is
# seen at once by a run, by --build-only and by the built binary; and a module edited and restored while the compiler
# runs (an A-B-A edit whose content re-hash matches; only its ctime moves) never caches the binary of the transient
# content under the restored content's key.
# local
# !caps: (!io !fs !exec !try)
def xar_st_run_libcache_checks(cli: str, base: XarStrlist, work: str, st0: list[int]) -> list[int]:
    lc_dir = xar_path_join(work, "libcache")
    lc_lib = xar_path_join(lc_dir, "lib")
    lc_cache = xar_path_join(lc_dir, "cache")
    lc_script = xar_path_join(lc_dir, "app.aln")
    lc_leaf = xar_path_join(xar_path_join(lc_lib, "ab"), "leaf.aln")
    _md = (sys_mkdir(lc_dir), sys_mkdir(lc_lib), sys_mkdir(xar_path_join(lc_lib, "ab")))[-1]
    _wl = write_file(lc_leaf, "(module ab.leaf\n  (export leaf)\n  (def leaf () 1))\n")
    _wm = write_file(
        xar_path_join(lc_lib, "ab.aln"),
        "(module ab\n  (export ab-val)\n  (import ab.leaf)\n  (def ab-val () (+ (leaf) 40)))\n"
    )
    _ws = write_file(
        lc_script,
        "(import ab)\n(def xa-cli-main () !io\n  (print (cat \"ab=\" (str (ab-val))))\n  0)\n"
    )
    lc_args = ["--lib-dir", lc_lib, "--cache-dir", lc_cache]
    r27a = xar_st_exec(append(base, append(lc_args, [lc_script])))
    r27e = xar_st_exec([
        "/bin/sh",
        "-c",
        ("set -eu; f=\"$1\"; cp -p -- \"$f\" \"$f.ref\"; " + "printf '%s\\n' '(module ab.leaf' '  (export leaf)' '  (def leaf () 2))' > \"$f\"; " + "touch -r \"$f.ref\" -- \"$f\"; rm -f -- \"$f.ref\""),
        "_",
        lc_leaf
    ])
    r27b = xar_st_exec(append(base, append(lc_args, [lc_script])))
    b27 = xar_st_exec(append(base, append(lc_args, ["--build-only", lc_script])))
    d27 = (xar_st_exec([xar_m_out1(b27)]) if al_truthy(xar_m_rc0(b27)) else [1, "", "", 0])
    ok27 = (
        (
            (xar_m_ok_out(d27, "ab=42\n") if al_truthy(xar_m_ok_out(r27b, "ab=42\n")) else None)
            if al_truthy(xar_m_rc0(r27e))
            else None
        )
        if al_truthy(xar_m_ok_out(r27a, "ab=41\n"))
        else None
    )
    st27 = xar_st_record(ok27, "edit to only an imported --lib-dir module is seen by run, --build-only and its binary", (
        "same-size leaf edit with mtime restored recompiled"
        if al_truthy(ok27)
        else ("run1=" + xar_m_out1(r27a) + " edit=" + xar_m_rc_str(r27e) + " run2=" + xar_m_out1(r27b) + " built=" + xar_m_out1(d27) + " " + al_vec_get_or(r27b, 2, ""))
    ), st0)
    ab_cli = xar_path_join(lc_dir, "abacli")
    _wc = write_file(
        ab_cli,
        ("#!/bin/sh\n" + "if [ ! -e \"$XAR_AB_DIR/marker\" ]; then : > \"$XAR_AB_DIR/marker\"; f=\"$XAR_AB_LEAF\"; " + "cp -p -- \"$f\" \"$f.keep\"; " + "printf '%s\\n' '(module ab.leaf' '  (export leaf)' '  (def leaf () 7))' > \"$f\"; " + "\"$XAR_AB_CLI\" \"$@\"; rc=$?; cp -p -- \"$f.keep\" \"$f\"; rm -f -- \"$f.keep\"; exit $rc; fi\n" + "exec \"$XAR_AB_CLI\" \"$@\"\n")
    )
    _cc = sys_exec(["chmod", "--", "755", ab_cli], "")
    ab_env = ["/usr/bin/env", ("XAR_AB_DIR=" + lc_dir), ("XAR_AB_LEAF=" + lc_leaf), ("XAR_AB_CLI=" + cli)]
    ab_args = ["--cli", ab_cli, "--lib-dir", lc_lib, "--cache-dir", xar_path_join(lc_dir, "abacache")]
    r28a = xar_st_exec(append(ab_env, append(base, append(ab_args, [lc_script]))))
    r28b = xar_st_exec(append(ab_env, append(base, append(ab_args, [lc_script]))))
    b28 = xar_st_exec(append(ab_env, append(base, append(ab_args, ["--build-only", lc_script]))))
    d28 = (xar_st_exec([xar_m_out1(b28)]) if al_truthy(xar_m_rc0(b28)) else [1, "", "", 0])
    ok28 = (
        (xar_m_ok_out(d28, "ab=42\n") if al_truthy(xar_m_ok_out(r28b, "ab=42\n")) else None)
        if al_truthy(xar_m_ok_out(r28a, "ab=42\n"))
        else None
    )
    return xar_st_record(ok28, "module edited and restored mid-compile (A-B-A, same content hash) is never cached stale", (
        "ctime stamp mismatch re-hashed & recompiled the restored source"
        if al_truthy(ok28)
        else ("run1=" + xar_m_out1(r28a) + " run2=" + xar_m_out1(r28b) + " built=" + xar_m_out1(d28) + " " + al_vec_get_or(r28a, 2, ""))
    ), st27)

# Write an executable wrapper CLI that runs the shell fragments `once-pre` before and `once-post` after the first real
# compile only (with $D the case directory), then delegates every later compile unchanged to $XAR_SN_CLI.
# local
# !caps: (!fs !exec)
def xar_st_write_once_cli(path: str, once_pre: str, once_post: str) -> Any:
    _w = write_file(
        path,
        ("#!/bin/sh\n" + "D=\"$XAR_SN_DIR\"\n" + "if [ ! -e \"$D/marker\" ]; then : > \"$D/marker\"; " + once_pre + " \"$XAR_SN_CLI\" \"$@\"; rc=$?; " + once_post + " exit $rc; fi\n" + "exec \"$XAR_SN_CLI\" \"$@\"\n")
    )
    return sys_exec(["chmod", "--", "755", path], "")

# Run one snapshot case with wrapper `wcli` (run, run again, --build-only and the built binary), true when every run
# prints `want`; `detail` collects the outputs for the failure report.
# local
# !caps: (!io !fs !exec !try)
def xar_st_snap_case(cli: str, base: XarStrlist, dir: str, wcli: str, extra: XarStrlist, script: str, want: str) -> Any:
    env = ["/usr/bin/env", ("XAR_SN_DIR=" + dir), ("XAR_SN_CLI=" + cli)]
    args = append(["--cli", wcli, "--cache-dir", xar_path_join(dir, "cache")], extra)
    r1 = xar_st_exec(append(env, append(base, append(args, [script]))))
    r2 = xar_st_exec(append(env, append(base, append(args, [script]))))
    b = xar_st_exec(append(env, append(base, append(args, ["--build-only", script]))))
    d = (xar_st_exec([xar_m_out1(b)]) if al_truthy(xar_m_rc0(b)) else [1, "", "", 0])
    return cons(
        (
            (xar_m_ok_out(d, want) if al_truthy(xar_m_ok_out(r2, want)) else None)
            if al_truthy(xar_m_ok_out(r1, want))
            else None
        ),
        ("run1=" + xar_m_out1(r1) + " run2=" + xar_m_out1(r2) + " built=" + xar_m_out1(d) + " " + al_vec_get_or(r1, 2, ""))
    )

# Run self-test checks 29 and 30: the binary cached under a key is built from exactly the sources the key hashes, even
# when, during the first compile only, the symlinked script is retargeted to another file and back (#29) or a module
# shadowing the --lib-dir one appears in the script's directory and is removed again (#30).
# local
# !caps: (!io !fs !exec !try)
def xar_st_run_snapshot_checks(cli: str, base: XarStrlist, work: str, st0: list[int]) -> list[int]:
    sl_dir = xar_path_join(work, "snaplink")
    sh_dir = xar_path_join(work, "snapshadow")
    sh_lib = xar_path_join(sh_dir, "lib")
    _md = (sys_mkdir(sl_dir), sys_mkdir(sh_dir), sys_mkdir(sh_lib), sys_mkdir(xar_path_join(sh_lib, "ab")))[-1]
    _w1 = write_file(xar_path_join(sl_dir, "s1.aln"), "(def xa-cli-main () !io\n  (print \"S1\")\n  0)\n")
    _w2 = write_file(xar_path_join(sl_dir, "s2.aln"), "(def xa-cli-main () !io\n  (print \"S2\")\n  0)\n")
    _ln = sys_exec(["ln", "-s", "--", "s1.aln", xar_path_join(sl_dir, "app.aln")], "")
    sl_cli = xar_path_join(sl_dir, "swapcli")
    _c1 = xar_st_write_once_cli(sl_cli, "ln -sfn s2.aln \"$D/app.aln\";", "ln -sfn s1.aln \"$D/app.aln\";")
    r29 = xar_st_snap_case(cli, base, sl_dir, sl_cli, None, xar_path_join(sl_dir, "app.aln"), "S1\n")
    st29 = xar_st_record(head(r29), "script symlink retargeted and restored mid-compile never caches the other file", ("compiled the hashed snapshot of the symlink target" if al_truthy(head(r29)) else tail(r29)), st0)
    _wl = write_file(
        xar_path_join(xar_path_join(sh_lib, "ab"), "leaf.aln"),
        "(module ab.leaf\n  (export leaf)\n  (def leaf () 10))\n"
    )
    _ws = write_file(
        xar_path_join(sh_dir, "app.aln"),
        "(import ab.leaf)\n(def xa-cli-main () !io\n  (print (str (leaf)))\n  0)\n"
    )
    sh_cli = xar_path_join(sh_dir, "shadowcli")
    _c2 = xar_st_write_once_cli(sh_cli, "mkdir -p -- \"$D/ab\"; printf '%s\\n' '(module ab.leaf' '  (export leaf)' '  (def leaf () 99))' > \"$D/ab/leaf.aln\";", "rm -rf -- \"$D/ab\";")
    r30 = xar_st_snap_case(cli, base, sh_dir, sh_cli, ["--lib-dir", sh_lib], xar_path_join(sh_dir, "app.aln"), "10\n")
    return xar_st_record(head(r30), "module shadowing a --lib-dir module in the script directory mid-compile never caches it", ("compiled the hashed --lib-dir module snapshot" if al_truthy(head(r30)) else tail(r30)), st29)

# Run self-test checks 10..13 covering --caps, --check-contracts, flag cache separation, and warm cache latency.
# !caps: (!io !fs !exec !try)
def xar_st_run_safety_and_speed(base: XarStrlist, work: str, cache_dir: str, st0: list[int]) -> list[int]:
    pure_script = xar_path_join(work, "pure_ok.aln")
    io_script = xar_path_join(work, "io_need.aln")
    cc_script = xar_path_join(work, "contracts.aln")
    fast_script = xar_path_join(work, "fast_hello.aln")
    write_file(pure_script, "(def xa-cli-main ()\n  0)\n")
    write_file(io_script, "(def xa-cli-main () !io\n  (print \"io-ok\")\n  0)\n")
    write_file(
        cc_script,
        ("(def pos-inc (x)\n" + "  (requires (> x 0))\n" + "  (ensures (> result 0))\n" + "  (+ x 1))\n" + "(def bad-ens (x)\n" + "  (requires (> x 0))\n" + "  (ensures (> result 100))\n" + "  (+ x 1))\n" + "(def xa-cli-main () !io\n" + "  (let ((a (cdr (sys-argv))))\n" + "    (cond\n" + "      ((and (not (null a)) (equal (car a) \"ens\")) (print (bad-ens 5)) 0)\n" + "      ((and (not (null a)) (equal (car a) \"req\")) (print (pos-inc -2)) 0)\n" + "      (t (print (pos-inc 5)) 0))))\n")
    )
    write_file(fast_script, "(def xa-cli-main () !io\n  (print \"fast-ok\")\n  0)\n")
    r10_pure = xar_m_st_run(base, "--cache-dir", cache_dir, "--caps", "none", pure_script)
    r10_io = xar_m_st_run(base, "--cache-dir", cache_dir, "--caps", "none", io_script)
    r10_io_ok = xar_m_st_run(base, "--cache-dir", cache_dir, "--caps", "io", io_script)
    ok10 = (
        (
            xar_m_ok_out(r10_io_ok, "io-ok\n")
            if al_truthy(xar_m_fail_has(r10_io, "Capability error"))
            else None
        )
        if al_truthy(xar_m_rc0(r10_pure))
        else None
    )
    st10 = xar_st_record(ok10, "--caps static isolation (pure ok, !io rejected under none)", ("pure=" + xar_m_rc_str(r10_pure) + ", io/none=" + xar_m_rc_str(r10_io) + ", io/io=" + xar_m_rc_str(r10_io_ok)), st0)
    r11_ok = xar_m_st_run(base, "--cache-dir", cache_dir, "--check-contracts", cc_script)
    r11_req = xar_m_st_run(base, "--cache-dir", cache_dir, "--check-contracts", cc_script, "req")
    r11_ens = xar_m_st_run(base, "--cache-dir", cache_dir, "--check-contracts", cc_script, "ens")
    ok11 = (
        (
            xar_m_fail_has(r11_ens, "Contract violation")
            if al_truthy(xar_m_fail_has(r11_req, "Contract violation"))
            else None
        )
        if al_truthy(xar_m_ok_out(r11_ok, "6\n"))
        else None
    )
    st11 = xar_st_record(ok11, "--check-contracts catches requires & ensures violations", ("ok=" + xar_m_rc_str(r11_ok) + ", req=" + xar_m_rc_str(r11_req) + ", ens=" + xar_m_rc_str(r11_ens)), st10)
    b_base = xar_m_st_run(base, "--cache-dir", cache_dir, "--build-only", io_script)
    b_o2 = xar_m_st_run(base, "--cache-dir", cache_dir, "-O2", "--build-only", io_script)
    b_caps = xar_m_st_run(base, "--cache-dir", cache_dir, "--caps", "io", "--build-only", io_script)
    b_cc = xar_m_st_run(base, "--cache-dir", cache_dir, "--check-contracts", "--build-only", io_script)
    b_shk = xar_m_st_run(base, "--cache-dir", cache_dir, "--shake", "--build-only", io_script)
    b_fst = xar_m_st_run(base, "--cache-dir", cache_dir, "--fast", "--build-only", io_script)
    paths12 = [
        xar_m_out1(b_base),
        xar_m_out1(b_o2),
        xar_m_out1(b_caps),
        xar_m_out1(b_cc),
        xar_m_out1(b_shk),
        xar_m_out1(b_fst)
    ]
    st_b0 = sys_lstat(head(paths12))
    st_s0 = sys_lstat((head(paths12) + ".sha256"))
    ok12 = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (al_bool(al_num_eq((nth(2, st_s0) & 4095), 384)) if al_truthy(xar_reg_stat_p(st_s0)) else None)
                                        if al_num_eq((nth(2, st_b0) & 4095), 448)
                                        else None
                                    )
                                    if al_truthy(xar_reg_stat_p(st_b0))
                                    else None
                                )
                                if al_truthy(xar_st_all_distinct_p(paths12))
                                else None
                            )
                            if al_truthy(xar_m_rc0(b_fst))
                            else None
                        )
                        if al_truthy(xar_m_rc0(b_shk))
                        else None
                    )
                    if al_truthy(xar_m_rc0(b_cc))
                    else None
                )
                if al_truthy(xar_m_rc0(b_caps))
                else None
            )
            if al_truthy(xar_m_rc0(b_o2))
            else None
        )
        if al_truthy(xar_m_rc0(b_base))
        else None
    )
    st12 = xar_st_record(ok12, "distinct cache entries across -O2/--caps/--check-contracts/--shake/--fast", ("6 distinct 0700/0600 entries" if al_truthy(ok12) else "cache key collision or build error"), st11)
    sp_script = xar_path_join(work, "script_path_check.aln")
    _wsp = write_file(
        sp_script,
        "(def xa-cli-main () (!io !exec)\n  (let ((ex (sys-exec (list \"/bin/sh\" \"-c\" \"printf '%s' \\\"$ALIEN_SCRIPT_PATH\\\"\") \"\")))\n    (print (nth 1 ex))\n    0))\n"
    )
    r13_sp = xar_m_st_run(base, "--cache-dir", cache_dir, sp_script)
    want_sp = xar_realpath(sp_script)
    r13_cold = xar_m_st_run(base, "--cache-dir", cache_dir, fast_script)
    r13_warm = xar_m_st_run(base, "--cache-dir", cache_dir, fast_script)
    ok13 = (
        (
            (
                (
                    (
                        (
                            al_bool((al_vec_get_or(r13_warm, 3, 0) < al_vec_get_or(r13_cold, 3, 0))) and
                            al_bool((al_vec_get_or(r13_warm, 3, 0) < 50000000))
                        )
                        if al_truthy(xar_m_ok_out(r13_warm, "fast-ok\n"))
                        else None
                    )
                    if al_truthy(xar_m_ok_out(r13_cold, "fast-ok\n"))
                    else None
                )
                if al_equal(xar_m_out1(r13_sp), want_sp)
                else None
            )
            if (not (want_sp is None))
            else None
        )
        if al_truthy(xar_m_rc0(r13_sp))
        else None
    )
    st13 = xar_st_record(ok13, "fast warm cache hit latency (<50ms) + ALIEN_SCRIPT_PATH", ("cold=" + xar_format_ms(al_vec_get_or(r13_cold, 3, 0)) + "ms, warm=" + xar_format_ms(al_vec_get_or(r13_warm, 3, 0)) + "ms"), st12)
    return st13

# Run core self-tests 1-8: cold/warm caching, invalidation, args, exit codes, --build-only, and --no-cache.
# local
# !caps: (!io !fs !exec !try)
def xar_st_run_core_checks(base: XarStrlist, raw_base: XarStrlist, work: str, lib_dir: str, cache_dir: str, tmp_root: str, mod_leaf: str, app_script: str, args_script: str, exit_script: str) -> list[int]:
    unused_cache = xar_path_join(work, "unused_nocache_dir")
    cmd_app = append(base, ["--lib-dir", lib_dir, "--cache-dir", cache_dir, app_script])
    r1 = xar_st_exec(cmd_app)
    b1 = xar_m_st_run(base, "--lib-dir", lib_dir, "--cache-dir", cache_dir, "--build-only", app_script)
    bin1 = xar_trim(al_vec_get_or(b1, 1, ""))
    stamp1 = xar_st_stamp("%i:%Z", bin1)
    ok1 = (
        (
            (xar_regular_file_p((bin1 + ".sha256")) if al_truthy(xar_regular_file_p(bin1)) else None)
            if al_truthy(xar_m_rc0(b1))
            else None
        )
        if al_truthy(xar_m_ok_out(r1, "val=15\n"))
        else None
    )
    st1 = xar_st_record(ok1, "cold compile + transitive --lib-dir import", ("cold=" + xar_format_ms(al_vec_get_or(r1, 3, 0)) + "ms"), [0, 0])
    r2 = xar_st_exec(cmd_app)
    stamp2 = xar_st_stamp("%i:%Z", bin1)
    ok2 = (
        (
            al_bool((al_len(stamp1) > 0)) and
            (al_equal(stamp1, stamp2) and al_bool((al_vec_get_or(r2, 3, 0) < al_vec_get_or(r1, 3, 0))))
        )
        if al_truthy(xar_m_ok_out(r2, "val=15\n"))
        else None
    )
    st2 = xar_st_record(ok2, "warm cache hit (reused + faster)", ("warm=" + xar_format_ms(al_vec_get_or(r2, 3, 0)) + "ms vs cold=" + xar_format_ms(al_vec_get_or(r1, 3, 0)) + "ms"), st1)
    write_file(
        app_script,
        "(import wrap)\n(def xa-cli-main () !io\n  (print (cat \"val2=\" (str (wrap-val))))\n  0)\n"
    )
    r3 = xar_st_exec(cmd_app)
    b3 = xar_m_st_run(base, "--lib-dir", lib_dir, "--cache-dir", cache_dir, "--build-only", app_script)
    bin3 = xar_trim(al_vec_get_or(b3, 1, ""))
    ok3 = (al_bool((not al_equal(bin3, bin1))) if al_truthy(xar_m_ok_out(r3, "val2=15\n")) else None)
    st3 = xar_st_record(ok3, "cache invalidation on script change", ("new cache key" if al_truthy(ok3) else ("out=" + al_vec_get_or(r3, 1, ""))), st2)
    write_file(mod_leaf, "(module sub.leaf\n  (export leaf-val)\n  (def leaf-val () 37))\n")
    r4 = xar_st_exec(cmd_app)
    b4 = xar_m_st_run(base, "--lib-dir", lib_dir, "--cache-dir", cache_dir, "--build-only", app_script)
    bin4 = xar_trim(al_vec_get_or(b4, 1, ""))
    ok4 = (al_bool((not al_equal(bin4, bin3))) if al_truthy(xar_m_ok_out(r4, "val2=42\n")) else None)
    st4 = xar_st_record(ok4, "cache invalidation on transitive module change", ("new cache key" if al_truthy(ok4) else ("out=" + al_vec_get_or(r4, 1, ""))), st3)
    r5a = xar_m_st_run(
        base,
        "--cache-dir",
        cache_dir,
        args_script,
        "--help",
        "--unknown",
        "-h",
        "--",
        "-j",
        "4"
    )
    r5b = xar_m_st_run(base, "--cache-dir", cache_dir, "--", args_script, "--help")
    ok5 = (
        xar_m_ok_out(r5b, "(\"--help\")\n")
        if al_truthy(xar_m_ok_out(r5a, "(\"--help\" \"--unknown\" \"-h\" \"--\" \"-j\" \"4\")\n"))
        else None
    )
    st5 = xar_st_record(ok5, "verbatim argument forwarding (--help/--unknown/--)", ("forwarded exact" if al_truthy(ok5) else ("out=" + al_vec_get_or(r5a, 1, ""))), st4)
    e0 = xar_m_st_run(base, "--cache-dir", cache_dir, exit_script, "0")
    e1 = xar_m_st_run(base, "--cache-dir", cache_dir, exit_script, "1")
    e2 = xar_m_st_run(base, "--cache-dir", cache_dir, exit_script, "2")
    e42 = xar_m_st_run(base, "--cache-dir", cache_dir, exit_script, "42")
    ok6 = (
        (
            al_bool(al_num_eq(al_vec_get_or(e1, 0, 0), 1)) and
            (
                al_bool(al_num_eq(al_vec_get_or(e2, 0, 0), 2)) and
                al_bool(al_num_eq(al_vec_get_or(e42, 0, 0), 42))
            )
        )
        if al_truthy(xar_m_rc0(e0))
        else None
    )
    st6 = xar_st_record(ok6, "exact exit code propagation (0, 1, 2, 42)", (xar_m_rc_str(e0) + "," + xar_m_rc_str(e1) + "," + xar_m_rc_str(e2) + "," + xar_m_rc_str(e42)), st5)
    b7 = xar_m_st_run(base, "--cache-dir", cache_dir, "--build-only", args_script)
    bin7 = xar_m_out1(b7)
    d7 = (
        xar_st_exec([bin7, "direct", "--ok"])
        if (al_truthy(xar_m_rc0(b7)) and
            al_truthy(xar_abs_path_p(bin7)) and
            al_truthy(xar_executable_p(bin7)))
        else [1, "", "", 0]
    )
    bad7 = xar_m_st_run(base, "--build-only", "--no-cache", args_script)
    gc_ok = (
        (
            (
                al_bool((head(xar_parse_args_loop(["--gc-size", "4294967297", args_script], xar_default_opts())) is None)) and
                (
                    al_bool((head(xar_parse_args_loop(["--gc-size", "2305843009213693953", args_script], xar_default_opts())) is None)) and
                    al_bool((head(xar_parse_args_loop(["--gc-thresh", "999999999999999999999999", args_script], xar_default_opts())) is None))
                )
            )
            if al_truthy(head(xar_parse_args_loop(["--gc-size", "0", args_script], xar_default_opts())))
            else None
        )
        if al_truthy(head(xar_parse_args_loop(["--gc-size", "4294967296", args_script], xar_default_opts())))
        else None
    )
    ok7 = (
        (
            (gc_ok if al_num_eq(al_vec_get_or(bad7, 0, 0), 2) else None)
            if al_truthy(xar_m_ok_out(d7, "(\"direct\" \"--ok\")\n"))
            else None
        )
        if al_truthy(xar_m_rc0(b7))
        else None
    )
    st7 = xar_st_record(ok7, "--build-only direct exec, --no-cache conflict & --gc-size 0..4294967296 bound", (
        "verified"
        if al_truthy(ok7)
        else ("rc=" + xar_m_rc_str(b7) + "/" + xar_m_rc_str(d7) + "/" + xar_m_rc_str(bad7))
    ), st6)
    r8a = xar_st_exec_tmpdir(tmp_root, append(base, ["--no-cache", args_script, "nocache"]))
    left8a = xar_st_dir_entry_count(tmp_root)
    r8b = xar_st_exec_tmpdir(tmp_root, append(base, ["--no-cache", exit_script, "42"]))
    left8b = xar_st_dir_entry_count(tmp_root)
    r8c = xar_st_exec_env_nocache(tmp_root, append(raw_base, ["--cache-dir", unused_cache, args_script, "env-nocache"]))
    left8c = xar_st_dir_entry_count(tmp_root)
    r8d = xar_st_exec_env_nocache(tmp_root, append(raw_base, ["--cache-dir", cache_dir, "--build-only", args_script]))
    ok8 = (
        (
            (
                (
                    (
                        (
                            (
                                (xar_regular_file_p(xar_m_out1(r8d)) if al_truthy(xar_m_rc0(r8d)) else None)
                                if (not al_truthy(xar_dir_p(unused_cache)))
                                else None
                            )
                            if al_num_eq(left8c, 0)
                            else None
                        )
                        if al_truthy(xar_m_ok_out(r8c, "(\"env-nocache\")\n"))
                        else None
                    )
                    if al_num_eq(left8b, 0)
                    else None
                )
                if al_num_eq(al_vec_get_or(r8b, 0, 0), 42)
                else None
            )
            if al_num_eq(left8a, 0)
            else None
        )
        if al_truthy(xar_m_ok_out(r8a, "(\"nocache\")\n"))
        else None
    )
    return xar_st_record(ok8, "--no-cache & ALIEN_SCRIPT_NO_CACHE=1 temp dir cleanup", ("leftover=" + str(left8a) + "," + str(left8b) + "," + str(left8c)), st7)

# Run self-test 9: cache and module symlink guards (fail closed on symlinked cache/lib paths, allow symlinked CWD).
# local
# !caps: (!io !fs !exec !try)
def xar_st_run_symlink_checks(base: XarStrlist, work: str, cache_dir: str, real_sym_tgt: str, sym_cache: str, sym_work: str, args_script: str, st8: list[int]) -> list[int]:
    r9a = xar_m_st_run(base, "--cache-dir", sym_cache, args_script)
    r9b = xar_m_st_run(base, "--cache-dir", (sym_cache + " "), args_script)
    r9c = xar_m_st_run_in(sym_cache, base, "--cache-dir", "relcache", args_script)
    r9e = xar_m_st_run(base, "--cache-dir", xar_path_join(work, "ghost/../sym_cache/sub"), args_script)
    dang_sym = xar_path_join(work, "dang_sym")
    _ds9 = sys_exec(["ln", "-s", xar_path_join(real_sym_tgt, "nonexistent"), dang_sym], "")
    r9j = xar_m_st_run(base, "--cache-dir", xar_path_join(work, "ghost/../sym_cache/.."), args_script)
    r9k = xar_m_st_run(base, "--cache-dir", xar_path_join(work, "ghost/../dang_sym/.."), args_script)
    r9l = xar_m_st_run(base, "--cache-dir", xar_path_join(work, "ghost/../dang_sym/../sub"), args_script)
    sgid_parent = xar_path_join(work, "sgid_parent")
    _sg1 = sys_mkdir(sgid_parent)
    _sg2 = sys_exec(["chmod", "--", "2755", sgid_parent], "")
    r9d = xar_m_st_run(base, "--cache-dir", xar_path_join(sgid_parent, "subcache"), args_script, "sgid-ok")
    real_cwd9 = xar_path_join(work, "real_cwd9")
    dang_pwd9 = xar_path_join(work, "dangling_pwd9")
    _rc9 = sys_mkdir(real_cwd9)
    _dp9 = sys_exec(["ln", "-s", xar_path_join(work, "no_such_dir/../real_cwd9"), dang_pwd9], "")
    r9f = xar_st_exec(append(
        [
            "/bin/sh",
            "-c",
            "CDPATH=; cd -- \"$1\" && PWD=\"$2\" && export PWD && shift 2 && exec -- \"$@\"",
            "_",
            real_cwd9,
            dang_pwd9
        ],
        base,
        ["--cache-dir", "okcache", args_script, "dpwd-ok"]
    ))
    r9g = xar_m_st_run_in(sym_work, base, "--lib-dir", "lib", "--cache-dir", cache_dir, "./app.aln")
    r9h = xar_m_st_run_in(work, base, "--lib-dir", "sym_lib", "--cache-dir", cache_dir, "./app.aln")
    r9i = xar_m_st_run_in(work, base, "--lib-dir", "ghost/../sym_lib", "--cache-dir", cache_dir, "./app.aln")
    r9m = xar_m_st_run_in(
        work,
        base,
        "--lib-dir",
        "ghost/../sym_lib/../lib",
        "--cache-dir",
        cache_dir,
        "./app.aln"
    )
    tgt_cnt = xar_st_dir_entry_count(real_sym_tgt)
    ok9 = (
        (
            (
                (
                    (xar_m_ok_out(r9g, "val2=42\n") if al_truthy(xar_m_ok_out(r9f, "(\"dpwd-ok\")\n")) else None)
                    if al_truthy(xar_m_ok_out(r9d, "(\"sgid-ok\")\n"))
                    else None
                )
                if al_num_eq(tgt_cnt, 0)
                else None
            )
            if al_truthy(xar_m_rc0(r9b))
            else None
        )
        if al_truthy(xar_m_all_fail_has("symlink", r9a, r9c, r9e, r9j, r9k, r9l, r9h, r9i, r9m))
        else None
    )
    return xar_st_record(ok9, "cache & module symlink guards (cache-cwd fail-closed, mod-cwd ok)", ("rc=" + xar_m_rc_str(r9a) + "/" + xar_m_rc_str(r9c) + "/" + xar_m_rc_str(r9e) + "/" + xar_m_rc_str(r9g) + "/" + xar_m_rc_str(r9h) + "/" + xar_m_rc_str(r9i) + ", target-entries=" + str(tgt_cnt)), st8)

# Run self-tests 14-15: --no-typecheck bypass, --strict-types conflict, and typecheck-mode cache key separation.
# local
# !caps: (!io !fs !exec !try)
def xar_st_run_typecheck_checks(base: XarStrlist, work: str, cache_dir: str, tmp_root: str, args_script: str, notc_script: str, st13: list[int]) -> list[int]:
    r14a = xar_m_st_run(base, "--cache-dir", cache_dir, notc_script)
    r14b = xar_m_st_run(base, "--cache-dir", cache_dir, "--no-typecheck", notc_script)
    r14c = xar_st_exec_tmpdir(tmp_root, append(base, ["--no-cache", "--no-typecheck", notc_script]))
    b14a = xar_m_st_run(base, "--cache-dir", cache_dir, "--build-only", args_script)
    b14b = xar_m_st_run(base, "--cache-dir", cache_dir, "--no-typecheck", "--build-only", args_script)
    bin14a = xar_m_out1(b14a)
    bin14b = xar_m_out1(b14b)
    ok14 = (
        (
            (
                (
                    (
                        (
                            (
                                (al_bool((not al_equal(bin14a, bin14b))) if al_truthy(xar_regular_file_p(bin14b)) else None)
                                if al_truthy(xar_regular_file_p(bin14a))
                                else None
                            )
                            if al_truthy(xar_m_rc0(b14b))
                            else None
                        )
                        if al_truthy(xar_m_rc0(b14a))
                        else None
                    )
                    if al_truthy(xar_m_ok_out(r14c, "2\n"))
                    else None
                )
                if al_truthy(xar_m_ok_out(r14b, "2\n"))
                else None
            )
            if al_truthy(al_or(
                xar_str_contains_p(al_vec_get_or(r14a, 2, ""), "Type error"),
                lambda: xar_str_contains_p(al_vec_get_or(r14a, 1, ""), "Type error")
            ))
            else None
        )
        if (not al_num_eq(al_vec_get_or(r14a, 0, 0), 0))
        else None
    )
    st14 = xar_st_record(ok14, "--no-typecheck bypass + cache key separation", (
        "distinct cache keys"
        if al_truthy(ok14)
        else ("rc=" + xar_m_rc_str(r14a) + "/" + xar_m_rc_str(r14b) + "/" + xar_m_rc_str(r14c))
    ), st13)
    strict_script = xar_path_join(work, "strict_ok.aln")
    _w15 = write_file(strict_script, "(def xa-cli-main () -> i64 !io (print \"strict-ok\") 0)\n")
    r15_cf = xar_m_st_run(base, "--strict-types", "--no-typecheck", strict_script)
    r15_run = xar_m_st_run(base, "--cache-dir", cache_dir, "--strict-types", strict_script)
    b15d = xar_m_st_run(base, "--cache-dir", cache_dir, "--build-only", strict_script)
    b15n = xar_m_st_run(base, "--cache-dir", cache_dir, "--no-typecheck", "--build-only", strict_script)
    b15s = xar_m_st_run(base, "--cache-dir", cache_dir, "--strict-types", "--build-only", strict_script)
    bin15d = xar_m_out1(b15d)
    bin15n = xar_m_out1(b15n)
    bin15s = xar_m_out1(b15s)
    ok15s = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (al_bool((not al_equal(bin15s, bin15d))) and al_bool((not al_equal(bin15s, bin15n))))
                                    if al_truthy(xar_regular_file_p(bin15s))
                                    else None
                                )
                                if al_truthy(xar_regular_file_p(bin15n))
                                else None
                            )
                            if al_truthy(xar_regular_file_p(bin15d))
                            else None
                        )
                        if al_truthy(xar_m_rc0(b15s))
                        else None
                    )
                    if al_truthy(xar_m_rc0(b15n))
                    else None
                )
                if al_truthy(xar_m_rc0(b15d))
                else None
            )
            if al_truthy(xar_m_ok_out(r15_run, "strict-ok\n"))
            else None
        )
        if al_truthy(xar_m_fail_has(r15_cf, "--strict-types cannot be combined with --no-typecheck"))
        else None
    )
    return xar_st_record(ok15s, "--strict-types flag parsing, --no-typecheck conflict, and distinct cache key", (
        "3 distinct tc/no-tc/strict cache keys"
        if al_truthy(ok15s)
        else ("cf=" + xar_m_rc_str(r15_cf) + " run=" + xar_m_rc_str(r15_run))
    ), st14)

# Execute the 30-check built-in self-test suite in an isolated temporary workspace.
# !caps: (!io !fs !exec !try)
def xar_run_self_test(opts: XarOpts, self_exe: str, self_dir: str, mnts: Any) -> int:
    return xar_let_ok_with(e(xar_err(e, 1)), (cli(xar_resolve_tool(al_map_get_or(opts, "cli", None), self_dir, ["alien"], "alien CLI", "--cli", mnts)))(
        compiler(
            xar_resolve_tool(
                al_map_get_or(opts, "compiler", None),
                self_dir,
                ["alien-compiler", "xa_stage2"],
                "compiler",
                "--compiler",
                mnts
            )
        ),
        work(xar_mktemp_dir("alien-run-selftest"))
    ), (
        lambda proc_env:
            (
                lambda gc_size:
                    (
                        lambda cli_rp:
                            (
                                lambda comp_rp:
                                    (
                                        lambda cli_abs:
                                            (
                                                lambda comp_abs:
                                                    (
                                                        lambda raw_base:
                                                            (
                                                                lambda base:
                                                                    (
                                                                        lambda lib_dir:
                                                                            (
                                                                                lambda sub_dir:
                                                                                    (
                                                                                        lambda cache_dir:
                                                                                            (
                                                                                                lambda tmp_root:
                                                                                                    (
                                                                                                        lambda real_sym_tgt:
                                                                                                            (
                                                                                                                lambda sym_cache:
                                                                                                                    (
                                                                                                                        lambda sym_work:
                                                                                                                            (
                                                                                                                                lambda sym_lib:
                                                                                                                                    (
                                                                                                                                        lambda mod_leaf:
                                                                                                                                            (
                                                                                                                                                lambda mod_wrap:
                                                                                                                                                    (
                                                                                                                                                        lambda app_script:
                                                                                                                                                            (
                                                                                                                                                                lambda args_script:
                                                                                                                                                                    (
                                                                                                                                                                        lambda exit_script:
                                                                                                                                                                            (
                                                                                                                                                                                lambda notc_script:
                                                                                                                                                                                    (sys_mkdir(lib_dir), sys_mkdir(sub_dir), sys_mkdir(tmp_root), sys_mkdir(real_sym_tgt), sys_exec(["ln", "-s", real_sym_tgt, sym_cache], ""), sys_exec(["ln", "-s", work, sym_work], ""), sys_exec(["ln", "-s", lib_dir, sym_lib], ""), write_file(mod_leaf, "(module sub.leaf\n  (export leaf-val)\n  (def leaf-val () 10))\n"), write_file(
                                                                                                                                                                                        mod_wrap,
                                                                                                                                                                                        "(module wrap\n  (export wrap-val)\n  (import sub.leaf)\n  (def wrap-val () (+ (leaf-val) 5)))\n"
                                                                                                                                                                                    ), write_file(
                                                                                                                                                                                        app_script,
                                                                                                                                                                                        "(import wrap)\n(def xa-cli-main () !io\n  (print (cat \"val=\" (str (wrap-val))))\n  0)\n"
                                                                                                                                                                                    ), write_file(args_script, "(def xa-cli-main () !io\n  (print (format-sexp (cdr (sys-argv))))\n  0)\n"), write_file(
                                                                                                                                                                                        exit_script,
                                                                                                                                                                                        "(def xa-cli-main () !io\n  (let ((a (cdr (sys-argv))))\n    (if (null a) 0 (string-to-number (car a)))))\n"
                                                                                                                                                                                    ), write_file(
                                                                                                                                                                                        notc_script,
                                                                                                                                                                                        "(def f ((xs (list i64))) -> i64 (len xs))\n(def xa-cli-main () !io\n  (print (str (f (list \"a\" \"b\"))))\n  0)\n"
                                                                                                                                                                                    ), (
                                                                                                                                                                                        lambda st8:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda st9:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda st13:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda st15s:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda st23:
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda st_final:
                                                                                                                                                                                                                                    (xar_rm_temp_dir(work), print(("alien-run self-test: " + str(al_vec_get_or(st_final, 0, 0)) + " passed, " + str(al_vec_get_or(st_final, 1, 1)) + " failed")), (0 if al_num_eq(al_vec_get_or(st_final, 1, 1), 0) else 1))[-1]
                                                                                                                                                                                                                            )(xar_st_run_snapshot_checks(cli_abs, base, work, xar_st_run_libcache_checks(cli_abs, base, work, xar_st_run_entry_checks(cli_abs, base, work, st23))))
                                                                                                                                                                                                                    )(xar_st_run_audit_checks(self_exe, cli_abs, comp_abs, base, work, cache_dir, xar_path_join(work, "fast_hello.aln"), st15s))
                                                                                                                                                                                                            )(xar_st_run_typecheck_checks(base, work, cache_dir, tmp_root, args_script, notc_script, st13))
                                                                                                                                                                                                    )(xar_st_run_safety_and_speed(base, work, cache_dir, st9))
                                                                                                                                                                                            )(xar_st_run_symlink_checks(base, work, cache_dir, real_sym_tgt, sym_cache, sym_work, args_script, st8))
                                                                                                                                                                                    )(xar_st_run_core_checks(base, raw_base, work, lib_dir, cache_dir, tmp_root, mod_leaf, app_script, args_script, exit_script)))[-1]
                                                                                                                                                                            )(xar_path_join(work, "notc.aln"))
                                                                                                                                                                    )(xar_path_join(work, "exit_code.aln"))
                                                                                                                                                            )(xar_path_join(work, "args.aln"))
                                                                                                                                                    )(xar_path_join(work, "app.aln"))
                                                                                                                                            )(xar_path_join(lib_dir, "wrap.aln"))
                                                                                                                                    )(xar_path_join(sub_dir, "leaf.aln"))
                                                                                                                            )(xar_path_join(work, "sym_lib"))
                                                                                                                    )(xar_path_join(work, "sym_work"))
                                                                                                            )(xar_path_join(work, "sym_cache"))
                                                                                                    )(xar_path_join(work, "real_cache"))
                                                                                            )(xar_path_join(work, "tmproot"))
                                                                                    )(xar_path_join(work, "cache"))
                                                                            )(xar_path_join(lib_dir, "sub"))
                                                                    )(xar_path_join(work, "lib"))
                                                            )((
                                                                    append(["/usr/bin/env", "-u", "ALIEN_SCRIPT_NO_CACHE"], raw_base)
                                                                    if al_equal(xar_getenv(proc_env, "ALIEN_SCRIPT_NO_CACHE"), "1")
                                                                    else raw_base
                                                                ))
                                                    )(xar_st_base_cmd(self_exe, cli_abs, comp_abs, gc_size))
                                            )((comp_rp if (not (comp_rp is None)) else compiler))
                                    )((cli_rp if (not (cli_rp is None)) else cli))
                            )(xar_realpath(compiler))
                    )(xar_realpath(cli))
            )(al_map_get_or(opts, "gc-size", None))
    )(xar_load_proc_env()))

