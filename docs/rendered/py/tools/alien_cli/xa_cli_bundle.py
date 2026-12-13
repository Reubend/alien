# [Alien pure view (python) | 223 fns, 0 structs | 96 effectful]
# effects: sys-exec=5, io=2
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Fold an ASCII uppercase byte (A-Z) to lowercase (a-z).
def xac_ascii_tolower(c: int) -> int:
    if ((c >= 65) and (c <= 90)):
        return al_wrap((c + 32))
    else:
        return c

# Test whether index i begins a case-insensitive delimiter-terminated 'defmacro' token.
def xac_match_defmacro_at_p(s: str, i: int, n: int) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (True if al_num_eq(al_wrap((i + 8)), n) else xac_is_delim(al_at(s, al_wrap((i + 8)))))
                                        if al_num_eq(xac_ascii_tolower(al_at(s, al_wrap((i + 7)))), 111)
                                        else None
                                    )
                                    if al_num_eq(xac_ascii_tolower(al_at(s, al_wrap((i + 6)))), 114)
                                    else None
                                )
                                if al_num_eq(xac_ascii_tolower(al_at(s, al_wrap((i + 5)))), 99)
                                else None
                            )
                            if al_num_eq(xac_ascii_tolower(al_at(s, al_wrap((i + 4)))), 97)
                            else None
                        )
                        if al_num_eq(xac_ascii_tolower(al_at(s, al_wrap((i + 3)))), 109)
                        else None
                    )
                    if al_num_eq(xac_ascii_tolower(al_at(s, al_wrap((i + 2)))), 102)
                    else None
                )
                if al_num_eq(xac_ascii_tolower(al_at(s, al_wrap((i + 1)))), 101)
                else None
            )
            if al_num_eq(xac_ascii_tolower(al_at(s, i)), 100)
            else None
        )
        if (al_wrap((i + 8)) <= n)
        else None
    )

# Decode a backslash escape character inside a '|...|' escaped Alien symbol.
def xac_bar_unesc_char(c: int) -> int:
    if al_num_eq(c, 110):
        return 10
    elif al_num_eq(c, 116):
        return 9
    elif al_num_eq(c, 114):
        return 13
    elif al_num_eq(c, 34):
        return 34
    elif al_num_eq(c, 92):
        return 92
    else:
        return c

# Return the expected lowercase ASCII byte at position pos of the keyword 'defmacro'.
def xac_defmacro_byte(pos: int) -> int:
    if al_num_eq(pos, 0):
        return 100
    elif al_num_eq(pos, 1):
        return 101
    elif al_num_eq(pos, 2):
        return 102
    elif al_num_eq(pos, 3):
        return 109
    elif al_num_eq(pos, 4):
        return 97
    elif al_num_eq(pos, 5):
        return 99
    elif al_num_eq(pos, 6):
        return 114
    elif al_num_eq(pos, 7):
        return 111
    else:
        return -1

# Scan a '|...|' escaped symbol to check whether its unescaped spelling is 'defmacro'.
def xac_scan_bar_defmacro(s: str, idx: int, n: int, pos: int, ok: bool) -> tuple[bool, int]:
    if (idx >= n):
        return cons(None, n)
    else:
        cc = al_at(s, idx)
        if al_num_eq(cc, 124):
            return cons((al_bool(al_num_eq(pos, 8)) if al_truthy(ok) else None), al_wrap((idx + 1)))
        elif al_num_eq(cc, 92):
            if (al_wrap((idx + 1)) >= n):
                return cons(None, n)
            else:
                uc = xac_bar_unesc_char(al_at(s, al_wrap((idx + 1))))
                nok = (
                    (al_bool((pos < 8)) and al_bool(al_num_eq(xac_ascii_tolower(uc), xac_defmacro_byte(pos))))
                    if al_truthy(ok)
                    else None
                )
                return xac_scan_bar_defmacro(s, al_wrap((idx + 2)), n, al_wrap((pos + 1)), nok)
        else:
            nok = (
                (al_bool((pos < 8)) and al_bool(al_num_eq(xac_ascii_tolower(cc), xac_defmacro_byte(pos))))
                if al_truthy(ok)
                else None
            )
            return xac_scan_bar_defmacro(s, al_wrap((idx + 1)), n, al_wrap((pos + 1)), nok)

# Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro token.
def xac_may_have_defmacro_loop(s: str, i: int, n: int, prev_delim: bool) -> bool:
    if (i >= n):
        return None
    else:
        cc = al_at(s, i)
        if al_num_eq(cc, 59):
            return xac_may_have_defmacro_loop(s, xac_skip_comment(s, al_wrap((i + 1)), n), n, True)
        elif al_num_eq(cc, 34):
            return xac_may_have_defmacro_loop(s, xac_skip_str_bytes(s, al_wrap((i + 1)), n), n, True)
        elif (al_truthy(prev_delim) and al_num_eq(cc, 124)):
            res = xac_scan_bar_defmacro(s, al_wrap((i + 1)), n, 0, True)
            if al_truthy(head(res)):
                return True
            else:
                return xac_may_have_defmacro_loop(s, tail(res), n, True)
        elif al_truthy(xac_is_delim(cc)):
            return xac_may_have_defmacro_loop(s, al_wrap((i + 1)), n, True)
        elif (al_truthy(prev_delim) and al_truthy(xac_match_defmacro_at_p(s, i, n))):
            return True
        else:
            return xac_may_have_defmacro_loop(s, al_wrap((i + 1)), n, None)

# Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
def xac_skip_shebang(s: str, n: int) -> int:
    if ((n >= 2) and al_num_eq(al_at(s, 0), 35) and al_num_eq(al_at(s, 1), 33)):
        nl = bytes_find_byte(s, 2, 10)
        if (nl < 0):
            return n
        else:
            return al_wrap((nl + 1))
    else:
        return 0

# Conservative fast check determining whether a source file may contain a defmacro form needing expansion.
def xac_may_have_defmacro_p(s: Any) -> bool:
    if (s is None):
        return None
    elif ((bytes_find_byte(s, 0, 124) < 0) and (string_find(string_downcase(s), "defmacro", 0) < 0)):
        return None
    else:
        n = al_len(s)
        return xac_may_have_defmacro_loop(s, xac_skip_shebang(s, n), n, True)

# Check the CLI and environment bypasses using a single /proc/self/environ read before looking at the cache filesystem.
# local
# !caps: (!fs-ro !exec !try)
def xac_macro_cache_enabled_p(opts: XacOpts) -> bool:
    if al_truthy(opts.get("no-macro-cache")):
        return None
    else:
        eb = xac_read_proc_env()
        return (
            al_bool((not al_equal(xac_env_in_buf(eb, "NO_CACHE"), "1"))) and
            (
                al_bool((not al_equal(xac_env_in_buf(eb, "ALIEN_NO_MACRO_CACHE"), "1"))) and
                (
                    al_bool((not al_equal(xac_env_in_buf(eb, "ALIEN_NO_DERIVED_CACHE"), "1"))) and
                    al_bool((not al_equal(xac_env_in_buf(eb, "ALIEN_SCRIPT_NO_CACHE"), "1")))
                )
            )
        )

# Treat an empty override as unset so cache directory precedence is unambiguous.
# local
# !caps: (!fs-ro !exec !try)
def xac_macro_cache_env(name: str) -> Any:
    value = xac_getenv(name)
    if (al_truthy(value) and (al_len(value) > 0)):
        return value
    else:
        return None

# Build the ordered list of `(abs-path . make-parent)` macro-cache directory candidates.
# Explicit overrides return at most one candidate (no silent fallback on an unsafe/relative override).
# Default discovery prefers `$HOME/.cache/alien-macros`, falling back to `$HOME/.alien-macros` and
# `$XDG_RUNTIME_DIR/alien-macros` when `$HOME/.cache` is group/world-writable (e.g., mode 2775).
# local
# !caps: (!fs-ro !exec !try)
def xac_macro_cache_roots() -> list[Any]:
    direct = xac_macro_cache_env("ALIEN_MACRO_CACHE")
    if al_truthy(direct):
        if al_truthy(xac_abs_path_p(direct)):
            return [cons(direct, None)]
        else:
            return None
    else:
        derived = xac_macro_cache_env("ALIEN_DERIVED_CACHE")
        if al_truthy(derived):
            if al_truthy(xac_abs_path_p(derived)):
                return [cons(xac_path_join(derived, "macros"), True)]
            else:
                return None
        else:
            xdg = xac_macro_cache_env("XDG_CACHE_HOME")
            if al_truthy(xac_abs_path_p(xdg)):
                return [cons(xac_path_join(xdg, "alien-macros"), None)]
            else:
                home = xac_macro_cache_env("HOME")
                rt = xac_macro_cache_env("XDG_RUNTIME_DIR")
                c2 = ([cons(xac_path_join(rt, "alien-macros"), None)] if al_truthy(xac_abs_path_p(rt)) else None)
                c1 = (
                    cons(
                        cons(xac_path_join(home, ".cache/alien-macros"), True),
                        cons(cons(xac_path_join(home, ".alien-macros"), None), c2)
                    )
                    if al_truthy(xac_abs_path_p(home))
                    else c2
                )
                return c1

# Linux only exposes mode through sys-lstat. Without DAC bypass, successful search of
# a mode-0700 directory proves ownership (POSIX ACL masks also exclude group/named users).
# local
# !caps: (!fs-ro !try)
def xac_macro_cache_dac_p() -> bool:
    r = xa_try((lambda : read_file("/proc/self/status")))
    if al_eq(al_at(r, 0), sym("ok")):
        s = al_at(r, 1)
        i = string_find(s, "\nCapEff:\t", 0)
        end = (-1 if (i < 0) else bytes_find_byte(s, al_wrap((i + 9)), 10))
        return (
            (
                (
                    lambda c:
                        (
                            al_bool(al_num_eq(c, 48)) or
                            (al_bool(al_num_eq(c, 49)) or (al_bool(al_num_eq(c, 56)) or al_bool(al_num_eq(c, 57))))
                        )
                )(al_at(s, al_wrap((end - 1))))
                if (i >= 0)
                else None
            )
            if al_num_eq(end, al_wrap((i + 25)))
            else None
        )
    else:
        return None

# Verify every directory component, returning the first missing path if safe to create.
# A standard sticky temp directory must be followed by a private, searchable directory.
# local
# !caps: (!fs-ro !try)
def xac_macro_dir_state(parent: str, segs: XacStrlist, sticky: bool) -> Any:
    dir = xac_path_join(parent, head(segs))
    st = xac_try_lstat(dir)
    if (st is None):
        return dir
    else:
        mode = nth(2, st)
        if (not al_truthy(nth(3, st))):
            return sym("unsafe")
        elif ((al_truthy(sticky) or (tail(segs) is None)) and
            (not (al_num_eq((mode & 4095), 448) and al_truthy(xac_try_lstat((dir + "/.")))))):
            return sym("unsafe")
        elif (tail(segs) is None):
            return sym("ready")
        elif al_num_eq((mode & 18), 0):
            return xac_macro_dir_state(dir, tail(segs), None)
        elif ((al_equal(dir, "/tmp") or al_equal(dir, "/var/tmp") or al_equal(dir, "/dev/shm")) and
            (not al_num_eq((mode & 512), 0)) and
            al_truthy(xac_protected_symlinks_p())):
            return xac_macro_dir_state(dir, tail(segs), True)
        else:
            return sym("unsafe")

# Create one component at a time; never chmod or mark an existing user directory.
# local
# !caps: !exec
def xac_macro_create_dir(dir: str, leaf: bool):
    return sys_exec(
        [
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin:/usr/local/bin; unset -f mkdir chmod printf 2>/dev/null; umask 077; if mkdir -- \"$1\"; then chmod -- 00700 \"$1\" 2>/dev/null || chmod -- 0700 \"$1\" || exit; if [ \"$2\" = yes ]; then printf '%s\\n' 'Alien macro cache' > \"$1/.alien-cache-marker\"; fi; fi",
            "_",
            dir,
            ("yes" if al_truthy(leaf) else "no")
        ],
        ""
    )

# Only create the leaf and, for a managed path, its immediate parent. Recheck after each creation.
# local
# !caps: (!fs-ro !exec !try)
def xac_macro_ensure_dir(dir: str, segs: XacStrlist, make_parent: bool) -> Any:
    state = xac_macro_dir_state("/", segs, None)
    if al_eq(state, sym("ready")):
        return dir
    elif al_equal(state, dir):
        xa_try((lambda : xac_macro_create_dir(dir, True)))
        if al_eq(xac_macro_dir_state("/", segs, None), sym("ready")):
            return dir
        else:
            return None
    elif (al_truthy(make_parent) and al_equal(state, xac_path_parent(dir))):
        xa_try((lambda : xac_macro_create_dir(state, None)))
        return xac_macro_ensure_dir(dir, segs, None)
    else:
        return None

# Try each `(abs-path . make-parent)` candidate in order until one passes every safety check.
# local
# !caps: (!fs-ro !exec !try)
def xac_macro_try_roots(roots: list[Any]) -> Any:
    if (roots is None):
        return None
    else:
        root = head(roots)
        abs_2 = head(root)
        segs = xac_split_path_segs(abs_2)
        ready = (
            xac_macro_ensure_dir(("/" + string_join(segs, "/")), segs, tail(root))
            if (al_truthy(segs) and
                (not al_truthy(xac_has_bad_path_ctrl_p(abs_2))) and
                (not al_truthy(xac_has_dot_seg_p(segs))))
            else None
        )
        if al_truthy(ready):
            return ready
        else:
            return xac_macro_try_roots(tail(roots))

# Return a private, searchable cache directory or nil. Unsafe and unsupported hosts miss silently.
# local
# !caps: (!fs-ro !exec !try)
def xac_macro_cache_dir(opts: XacOpts) -> Any:
    if (al_truthy(xac_macro_cache_enabled_p(opts)) and al_truthy(xac_macro_cache_dac_p())):
        return xac_macro_try_roots(xac_macro_cache_roots())
    else:
        return None

# Encode a raw SHA-256 digest as 64 lowercase hexadecimal bytes for filenames and sidecars.
# local
def xac_macro_hex_loop(raw: str, i: int, acc: XacStrlist) -> str:
    if al_num_eq(i, 32):
        return bytes_concat(reverse(acc))
    else:
        b = al_at(raw, i)
        return xac_macro_hex_loop(raw, al_wrap((i + 1)), cons(xac_hex_nibble((b & 15)), cons(xac_hex_nibble((b >> 4)), acc)))

# Format the SHA-256 of source bytes without delegating to a subprocess.
def xac_macro_digest(src: str) -> str:
    return xac_macro_hex_loop(sha256(src), 0, None)

# Test whether `s` is exactly 64 lowercase hexadecimal digits (`0-9a-f`).
# local
def xac_macro_hex64_loop(s: str, i: int) -> bool:
    if al_num_eq(i, 64):
        return True
    else:
        c = al_at(s, i)
        if (((c >= 48) and (c <= 57)) or ((c >= 97) and (c <= 102))):
            return xac_macro_hex64_loop(s, al_wrap((i + 1)))
        else:
            return None

# Split stdout lines from a batched stat invocation, ignoring a single trailing newline.
# local
def xac_stat_split_lines(s: str, i: int, n: int, acc: XacStrlist) -> XacStrlist:
    if (i >= n):
        return reverse(acc)
    else:
        nl = bytes_find_byte(s, i, 10)
        end = (n if (nl < 0) else nl)
        ln = xac_trim(al_sub(s, i, end))
        return xac_stat_split_lines(s, (n if (nl < 0) else al_wrap((nl + 1))), n, cons(ln, acc))

# Stat metadata for multiple paths in one `/usr/bin/stat` call, returning matching lines or nil on error.
# local
# !caps: (!fs-ro !exec !try)
def xac_macro_stat_fps(paths: XacStrlist) -> Any:
    if (paths is None):
        return None
    else:
        cmd = (
            append(["/usr/bin/stat", "-L", "-f", "%d:%i:%z:%m:%c:%Xp", "--"], paths)
            if al_truthy(xac_host_is_macos_p())
            else append(["/usr/bin/stat", "-Lc", "%d:%i:%s:%y:%z:%f", "--"], paths)
        )
        ex = sys_exec(cmd, "")
        if (not al_num_eq(head(ex), 0)):
            return None
        else:
            raw = nth(1, ex)
            lines = xac_stat_split_lines(raw, 0, al_len(raw), None)
            if al_num_eq(al_len(lines), al_len(paths)):
                return lines
            else:
                return None

# Stat metadata for large (>256 KiB) compiler binaries capturing device, inode, size, mtime/ctime (ns on Linux), and mode.
# local
# !caps: (!fs-ro !exec !try)
def xac_macro_compiler_stat_fp(path: str) -> Any:
    lines = xac_macro_stat_fps([path])
    if (pairp(lines) and (al_len(head(lines)) > 0)):
        return head(lines)
    else:
        return None

# Read a verified private 64-hex cached compiler SHA-256 sidecar, or nil on miss/corruption.
# local
# !caps: (!fs-ro !try)
def xac_macro_read_comp_sha(cf: str) -> Any:
    st = xac_try_lstat(cf)
    if (al_truthy(st) and al_num_eq(nth(2, st), 33152) and al_num_eq(head(st), 64)):
        r = xa_try((lambda : read_file(cf)))
        if (al_eq(al_at(r, 0), sym("ok")) and
            stringp(al_at(r, 1)) and
            al_num_eq(al_len(al_at(r, 1)), 64) and
            al_truthy(xac_macro_hex64_loop(al_at(r, 1), 0))):
            return al_at(r, 1)
        else:
            return None
    else:
        return None

# Collect `comp_<64hex>.sha256` sidecar filenames in the macro cache dir for bounded pruning.
# local
def xac_macro_comp_files(names: XacStrlist, acc: XacStrlist) -> XacStrlist:
    if (names is None):
        return acc
    else:
        name = head(names)
        ok = (
            (
                (
                    xac_macro_hex64_loop(al_sub(name, 5, 69), 0)
                    if al_truthy(xac_str_ends_with_p(name, ".sha256"))
                    else None
                )
                if al_truthy(xac_starts_with_p(name, "comp_"))
                else None
            )
            if al_num_eq(al_len(name), 76)
            else None
        )
        return xac_macro_comp_files(tail(names), (cons(name, acc) if al_truthy(ok) else acc))

# Unlink excess `comp_*.sha256` sidecars beyond the small per-directory cap, never removing `keep`.
# local
# !caps: !fs
def xac_macro_prune_comp_loop(dir: str, files: XacStrlist, keep: str, excess: int) -> Any:
    if ((files is None) or (excess <= 0)):
        return None
    else:
        p = xac_path_join(dir, head(files))
        rm = (0 if al_equal(p, keep) else (1 if al_truthy(sys_unlink(p)) else 0))
        return xac_macro_prune_comp_loop(dir, tail(files), keep, al_wrap((excess - rm)))

# Atomically publish a cached compiler SHA-256 sidecar (mode 0600) and cap total `comp_*.sha256` files at 16.
# local
# !caps: (!fs !try)
def xac_macro_publish_comp_sha(dir: str, cf: str, digest: str) -> Any:
    id = xac_read_proc_uuid()
    if al_truthy(id):
        tmp = xac_path_join(dir, (".tmp." + id + ".sha256"))
        _ = xa_try(
            (lambda : (
                (
                    lambda cfs:
                        (
                            lambda n:
                                (xac_macro_prune_comp_loop(dir, cfs, cf, al_wrap((n - 16))) if (n > 16) else None)
                        )(al_len(cfs))
                )(xac_macro_comp_files(sys_readdir(dir), None))
                if (al_truthy(bytes_write_file(digest, tmp, 384)) and al_truthy(sys_rename(tmp, cf)))
                else None
            ))
        )
        sys_unlink(tmp)
        return None
    else:
        return None

# Hash small compilers/wrappers (<=256 KiB) directly in-process with zero forks; cache full SHA-256 of larger
# binaries (<=64 MiB) in a private `comp_*.sha256` sidecar keyed by `(path, dev:ino:size:mtime_ns:ctime_ns:mode)`,
# reusing an optional precomputed stat fingerprint `pre-sfp` to avoid duplicate `/usr/bin/stat` forks.
# local
# !caps: (!fs !exec !try)
def xac_macro_compiler_digest_fp(dir: str, path: str, size: int, pre_sfp: Any) -> Any:
    r = xa_try(
        (lambda : (
            (
                lambda body:
                    (xac_macro_digest(body) if al_num_eq(al_len(body), size) else None)
            )(read_file(path))
            if (size <= 262144)
            else (
                lambda sfp:
                    (None if (sfp is None) else (("stat:" + sfp) if (size > 67108864) else (
                        lambda cf:
                            (
                                lambda hit:
                                    (
                                        hit
                                        if stringp(hit)
                                        else (
                                            lambda body:
                                                (
                                                    (lambda h: (xac_macro_publish_comp_sha(dir, cf, h), h)[-1])(xac_macro_digest(body))
                                                    if (al_num_eq(al_len(body), size) and al_equal(sfp, xac_macro_compiler_stat_fp(path)))
                                                    else None
                                                )
                                        )(read_file(path))
                                    )
                            )(xac_macro_read_comp_sha(cf))
                    )(xac_path_join(dir, ("comp_" + xac_macro_digest(("comp-sha-v1\n" + path + "\n" + sfp)) + ".sha256")))))
            )((pre_sfp if (stringp(pre_sfp) and (al_len(pre_sfp) > 0)) else xac_macro_compiler_stat_fp(path)))
        ))
    )
    if al_eq(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return None

# Compute or load the verified compiler binary SHA-256 digest without a precomputed stat fingerprint.
# local
# !caps: (!fs !exec !try)
def xac_macro_compiler_digest(dir: str, path: str, size: int) -> Any:
    return xac_macro_compiler_digest_fp(dir, path, size, None)

# Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`),
# optionally reusing a pre-verified `#(real-path stat-tuple digest)` record to avoid a second `/usr/bin/stat` fork.
# local
# !caps: (!fs !exec !try)
def xac_macro_context_with(opts: XacOpts, compiler: str, pre_comp: Any) -> Any:
    dir = xac_macro_cache_dir(opts)
    reuse = (
        (
            (
                stringp(al_at(pre_comp, 0)) and
                (stringp(al_at(pre_comp, 2)) and al_equal(al_at(pre_comp, 1), xac_try_stat(al_at(pre_comp, 0))))
            )
            if al_truthy(pre_comp)
            else None
        )
        if al_truthy(dir)
        else None
    )
    path = (None if (dir is None) else (al_at(pre_comp, 0) if al_truthy(reuse) else xac_realpath(compiler)))
    st = (None if (path is None) else (al_at(pre_comp, 1) if al_truthy(reuse) else xac_try_stat(path)))
    digest = (None if (st is None) else (al_at(pre_comp, 2) if al_truthy(reuse) else (xac_macro_compiler_digest(dir, path, head(st)) if al_truthy(xac_stat_regular_p(st)) else None)))
    mode = ("acr" if al_truthy(opts.get("acr")) else "stock")
    if (al_truthy(digest) and al_equal(st, xac_try_stat(path))):
        return cons(dir, format_sexp([path, st, digest, mode]))
    else:
        return None

# Bind both tiers to the resolved compiler's stat tuple, full content fingerprint, and runtime mode (`acr` vs `stock`).
# Failed probes bypass caching, and ACR vs non-ACR cache entries stay strictly isolated.
# local
# !caps: (!fs !exec !try)
def xac_macro_context(opts: XacOpts, compiler: str) -> Any:
    return xac_macro_context_with(opts, compiler, None)

# Invalidate pre-fix cache entries while keeping whole-program and private-module namespaces distinct.
# local
def xac_macro_key(ctx: Any, kind: str, src: str) -> str:
    return xac_macro_digest((("alien-macro-cache-v7\n" if al_equal(kind, "prog") else "alien-macro-cache-v5\n") + kind + "\n" + tail(ctx) + "\n" + src))

# Give an entry's payload and sidecar the same basename.
# local
def xac_macro_entry(ctx: Any, kind: str, key: str) -> str:
    return xac_path_join(head(ctx), (kind + "_" + key))

# Verify a private regular payload and its exact digest; return bytes, never an unchecked path.
# local
# !caps: (!fs-ro !try)
def xac_macro_read(entry: str) -> Any:
    src = (entry + ".aln")
    sum_2 = (entry + ".sha256")
    ss = xac_try_lstat(sum_2)
    ps = (
        xac_try_lstat(src)
        if (al_truthy(ss) and al_num_eq(nth(2, ss), 33152) and al_num_eq(head(ss), 64))
        else None
    )
    if (al_truthy(ps) and al_num_eq(nth(2, ps), 33152) and (head(ps) <= 33554432)):
        r = xa_try(
            (lambda : (
                lambda body:
                    (body if al_equal(read_file(sum_2), xac_macro_digest(body)) else None)
            )(read_file(src)))
        )
        if al_eq(al_at(r, 0), sym("ok")):
            return al_at(r, 1)
        else:
            return None
    else:
        return None

# Identify only entries in this cache's namespace for best-effort bounded pruning.
# local
def xac_macro_prune_stems(names: XacStrlist, acc: XacStrlist) -> XacStrlist:
    if (names is None):
        return acc
    else:
        name = head(names)
        n = al_len(name)
        suffix = (4 if al_truthy(xac_str_ends_with_p(name, ".aln")) else (7 if al_truthy(xac_str_ends_with_p(name, ".sha256")) else 0))
        stem = al_sub(name, 0, al_wrap((n - suffix)))
        valid = (
            (
                xac_uuid_chars_p(stem, al_wrap((al_len(stem) - 64)), al_len(stem))
                if al_truthy(al_or(
                    (xac_starts_with_p(stem, "mod_") if al_num_eq(al_len(stem), 68) else None),
                    lambda: (
                        al_or(xac_starts_with_p(stem, "skip_"), lambda: xac_starts_with_p(stem, "prog_"))
                        if al_num_eq(al_len(stem), 69)
                        else None
                    )
                ))
                else None
            )
            if (suffix > 0)
            else None
        )
        return xac_macro_prune_stems(tail(names), (cons(stem, acc) if al_truthy(valid) else acc))

# Remove cache pairs when the number of artifact files exceeds twice the entry budget.
# local
# !caps: !fs
def xac_macro_prune_loop(dir: str, stems: XacStrlist, keep: str, excess: int) -> Any:
    if ((stems is None) or (excess <= 0)):
        return None
    else:
        entry = xac_path_join(dir, head(stems))
        removed = (
            0
            if al_equal(entry, keep)
            else al_wrap(((1 if al_truthy(sys_unlink((entry + ".aln"))) else 0) + (1 if al_truthy(sys_unlink((entry + ".sha256"))) else 0)))
        )
        return xac_macro_prune_loop(dir, tail(stems), keep, al_wrap((excess - removed)))

# Reap only regular staging files in our namespace that predate this publication by at least a day.
# local
# !caps: (!fs !try)
def xac_macro_prune_temps(dir: str, names: XacStrlist, cutoff: int) -> Any:
    if (names is None):
        return None
    else:
        name = head(names)
        n = al_len(name)
        end = (al_wrap((n - 4)) if al_truthy(xac_str_ends_with_p(name, ".aln")) else (al_wrap((n - 7)) if al_truthy(xac_str_ends_with_p(name, ".sha256")) else 0))
        if ((end >= 41) and
            (end <= 69) and
            al_truthy(xac_starts_with_p(name, ".tmp.")) and
            al_truthy(xac_uuid_chars_p(name, 5, end))):
            path = xac_path_join(dir, name)
            st = xac_try_lstat(path)
            if (al_truthy(xac_stat_regular_p(st)) and (nth(1, st) < cutoff)):
                sys_unlink(path)
        return xac_macro_prune_temps(dir, tail(names), cutoff)

# Publish checked pairs atomically. A corrupt pair is replaced, not unlinked by racing readers.
# local
# !caps: (!fs !try)
def xac_macro_publish(ctx: Any, entry: str, body: str) -> Any:
    id = (xac_read_proc_uuid() if (al_len(body) <= 33554432) else None)
    if al_truthy(id):
        dir = head(ctx)
        tmp = xac_path_join(dir, (".tmp." + id))
        s = (tmp + ".sha256")
        p = (tmp + ".aln")
        _ = xa_try(
            (lambda : (
                (
                    lambda names:
                        (
                            lambda published:
                                (
                                    lambda stems:
                                        (
                                            lambda n:
                                                ((
                                                    xac_macro_prune_temps(dir, names, (nth(1, published) - 86400))
                                                    if al_truthy(published)
                                                    else None
                                                ), (xac_macro_prune_loop(dir, stems, entry, al_wrap((n - 1024))) if (n > 1024) else None))[-1]
                                        )(al_len(stems))
                                )(xac_macro_prune_stems(names, None))
                        )(xac_try_lstat((entry + ".aln")))
                )(sys_readdir(dir))
                if (al_truthy(bytes_write_file(xac_macro_digest(body), s, 384)) and
                    al_truthy(bytes_write_file(body, p, 384)) and
                    al_truthy(sys_rename(s, (entry + ".sha256"))) and
                    al_truthy(sys_rename(p, (entry + ".aln"))))
                else None
            ))
        )
        sys_unlink(s)
        sys_unlink(p)
        return None
    else:
        return None

# Delete only private staging files or directories. Cache entries are never passed to cleanup.
# !caps: (!fs !exec !try)
def xac_cleanup_source_stage(pair: Any) -> Any:
    if al_truthy(pair):
        tok = head(pair)
        if al_eq(tok, sym("file")):
            _ = xa_try((lambda : sys_unlink(tail(pair))))
            return None
        else:
            return xac_rm_temp_dir(tok)
    else:
        return None

# Snapshot source in private staging so a later cache replacement or prune cannot change compiler input.
# !caps: (!fs !exec !try)
def xac_stage_source(src: str) -> XacResult[Any]:
    sf = xac_alloc_staging_file(xac_tmp_base(), src)
    if al_truthy(sf):
        return cons(True, sf)
    else:
        return xac_let_ok_with(
            e(cons(None, e)),
            dir(xac_mktemp_dir("xa_cli_src"))(),
            (
                lambda path:
                    (
                        lambda r:
                            (
                                cons(True, cons(dir, path))
                                if al_eq(al_at(r, 0), sym("ok"))
                                else (xac_rm_temp_dir(dir), cons(None, "cannot write temporary source"))[-1]
                            )
                    )(xa_try((lambda : bytes_write_file(src, path, 384))))
            )(xac_path_join(dir, "source.aln"))
        )

# Run the native pure macro expander, preserving the subprocess's status and diagnostics.
# local
# !caps: !exec
def xac_macro_run(runner: Any, entry: str, path: str) -> Any:
    return sys_exec(append(head(runner), [tail(runner), "--call", entry, "--aln-file-arg", path, "--raw"]), "")

# Expand the exact bytes used as the cache key, not an input path that may have changed.
# local
# !caps: (!fs !exec !try)
def xac_macro_run_snapshot(runner: Any, entry: str, src: str) -> Any:
    st = xac_stage_source(src)
    if al_truthy(head(st)):
        pair = tail(st)
        r = xa_try((lambda : xac_macro_run(runner, entry, tail(pair))))
        xac_cleanup_source_stage(pair)
        if al_eq(al_at(r, 0), sym("ok")):
            return al_at(r, 1)
        else:
            return [1, "", format_sexp(al_at(r, 1))]
    else:
        return [1, "", tail(st)]

# Collect exported macro names of a module from its `(export ...)` headers and local macro set `mset`.
# local
def xac_t2_exported_macs(hdrs: list[Any], mset: XacStrset, acc: XacStrlist) -> XacStrlist:
    if ((hdrs is None) or al_num_eq(al_len(mset), 0)):
        return acc
    else:
        h = head(hdrs)
        if (pairp(h) and symbolp(head(h)) and al_equal(string_downcase(str(head(h))), "export")):
            syms = tail(h)
            if (pairp(syms) and symbolp(head(syms)) and al_equal(str(head(syms)), "*")):
                return map_keys(mset)
            else:
                return xac_t2_exported_macs(tail(hdrs), mset, xac_t2_filter_macs(syms, mset, acc))
        else:
            return xac_t2_exported_macs(tail(hdrs), mset, acc)

# Keep symbols in `syms` that belong to `mset`.
# local
def xac_t2_filter_macs(syms: Any, mset: XacStrset, acc: XacStrlist) -> XacStrlist:
    if (not pairp(syms)):
        return acc
    else:
        s = head(syms)
        return xac_t2_filter_macs(tail(syms), mset, (
            cons(string_downcase(str(s)), acc)
            if (symbolp(s) and (not (s is None)) and (string_downcase(str(s)) in mset))
            else acc
        ))

# Add `<pfx>/<m>` (or bare `<m>` when `pfx` is `""`) for each macro name `m` in `ms` into `acc`.
# local
def xac_t2_put_mac_targets(ms: XacStrlist, pfx: str, only_set: Any, acc: XacStrset) -> XacStrset:
    if (ms is None):
        return acc
    else:
        m = head(ms)
        keep = (al_bool((only_set is None)) or al_bool((m in only_set)))
        k = (m if al_num_eq(al_len(pfx), 0) else (pfx + "/" + m))
        return xac_t2_put_mac_targets(tail(ms), pfx, only_set, (map_put(acc, k, True) if al_truthy(keep) else acc))

# Parse `(import D [:as A] [:only (...)])` options into `(cons alias-or-nil only-set-or-nil)` for Tier-2 analysis.
# local
def xac_t2_imp_opts(opts: Any, alias: Any, only_set: Any) -> tuple[Any, Any]:
    if (not (pairp(opts) and symbolp(head(opts)) and pairp(tail(opts)))):
        return cons(alias, only_set)
    else:
        k = string_downcase(str(head(opts)))
        if (al_equal(k, ":as") and symbolp(head(tail(opts))) and (not (head(tail(opts)) is None))):
            return xac_t2_imp_opts(tail(tail(opts)), string_downcase(str(head(tail(opts)))), only_set)
        elif al_equal(k, ":only"):
            return xac_t2_imp_opts(tail(tail(opts)), alias, xac_mac_add_sym_list(head(tail(opts)), {}))
        else:
            return xac_t2_imp_opts(tail(tail(opts)), alias, only_set)

# Collect all qualified and unqualified target symbols by which `hdrs` imports exported macros from `exp-macs`.
# local
def xac_t2_imp_targets(hdrs: list[Any], exp_macs: dict[str, XacStrlist], acc: XacStrset) -> XacStrset:
    if (hdrs is None):
        return acc
    else:
        h = head(hdrs)
        if (pairp(h) and
            symbolp(head(h)) and
            al_equal(string_downcase(str(head(h))), "import") and
            pairp(tail(h)) and
            symbolp(head(tail(h))) and
            (not (head(tail(h)) is None))):
            dname = string_downcase(str(head(tail(h))))
            if (not (dname in exp_macs)):
                return xac_t2_imp_targets(tail(hdrs), exp_macs, acc)
            else:
                ms = exp_macs.get(dname)
                io = xac_t2_imp_opts(tail(tail(h)), None, None)
                alias = head(io)
                oset = tail(io)
                a1 = xac_t2_put_mac_targets(ms, dname, None, acc)
                a2 = (xac_t2_put_mac_targets(ms, alias, None, a1) if stringp(alias) else (xac_t2_put_mac_targets(ms, "", oset, a1) if (not (oset is None)) else xac_t2_put_mac_targets(ms, "", None, a1)))
                return xac_t2_imp_targets(tail(hdrs), exp_macs, a2)
        else:
            return xac_t2_imp_targets(tail(hdrs), exp_macs, acc)

# Return true when any symbol token in AST worklist `stk` matches a key in `targets`.
# local
def xac_t2_any_sym_hit_p(stk: list[Any], targets: XacStrset) -> bool:
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            if ((not (x is None)) and (string_downcase(str(x)) in targets)):
                return True
            else:
                return xac_t2_any_sym_hit_p(rem, targets)
        elif pairp(x):
            return xac_t2_any_sym_hit_p(cons(head(x), cons(tail(x), rem)), targets)
        elif vecp(x):
            return xac_t2_any_sym_hit_p(xac_macro_push_vec(x, 0, al_len(x), rem), targets)
        else:
            return xac_t2_any_sym_hit_p(rem, targets)

# Return true when module `body` has both a private `def-`/`defun-local` and a `struct`/`data`/`trait`/`impl` decl
# (guaranteed to trigger `xa-mod-flat-drops-privacy-p` when flattened).
# local
def xac_t2_mod_priv_decl_p(body: Any, has_priv: bool, has_decl: bool) -> bool:
    if (al_truthy(has_priv) and al_truthy(has_decl)):
        return True
    elif (not pairp(body)):
        return None
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f))):
            hn = string_downcase(str(head(f)))
            return xac_t2_mod_priv_decl_p(tail(body), (has_priv if al_truthy(has_priv) else (al_equal(hn, "def-") or al_equal(hn, "defun-local"))), (
                has_decl
                if al_truthy(has_decl)
                else (
                    al_equal(hn, "struct") or
                    (
                        al_equal(hn, "defstruct") or
                        (al_equal(hn, "data") or (al_equal(hn, "trait") or al_equal(hn, "impl")))
                    )
                )
            ))
        else:
            return xac_t2_mod_priv_decl_p(tail(body), has_priv, has_decl)

# Scan top-level `forms` to prove `xa-expand-program-source-cacheable` must return `;; xa-nocache: flattened module privacy`.
# local
def xac_t2_flat_priv_scan(forms: Any, seen_non_mod: bool, mpp_fails: bool, has_priv_decl: bool, exp_macs: dict[str, XacStrlist]) -> bool:
    if (al_truthy(mpp_fails) and al_truthy(has_priv_decl)):
        return True
    elif (not pairp(forms)):
        return None
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f)) and
            symbolp(head(tail(f))) and
            (not (head(tail(f)) is None))):
            mname = string_downcase(str(head(tail(f))))
            sp = xac_mpm_split_hdrs(tail(tail(f)), None)
            hdrs = head(sp)
            body = tail(sp)
            pd = (has_priv_decl if al_truthy(has_priv_decl) else xac_t2_mod_priv_decl_p(body, None, None))
            mf0 = (mpp_fails if al_truthy(mpp_fails) else seen_non_mod)
            mf = (
                mf0
                if (al_truthy(mf0) or al_num_eq(al_len(exp_macs), 0))
                else (
                    lambda tgts:
                        (xac_t2_any_sym_hit_p([body], tgts) if (al_len(tgts) > 0) else None)
                )(xac_t2_imp_targets(hdrs, exp_macs, {}))
            )
            mset = ({} if al_truthy(seen_non_mod) else xac_mpm_collect_macs(body, {}))
            ems = (None if al_num_eq(al_len(mset), 0) else xac_t2_exported_macs(hdrs, mset, None))
            em2 = (exp_macs if (ems is None) else map_put(exp_macs, mname, ems))
            return xac_t2_flat_priv_scan(tail(forms), seen_non_mod, mf, pd, em2)
        else:
            return xac_t2_flat_priv_scan(tail(forms), True, mpp_fails, has_priv_decl, exp_macs)

# Fast in-process check matching `xa-expand-program-source-cacheable`'s flattened-module-privacy nocache rejection,
# avoiding a wasted 0.7-1.1s subprocess fork on every cold or edited multi-module build.
# local
def xac_macro_prog_flat_priv_nocache_p(src: str) -> bool:
    if ((string_find(src, "(module", 0) < 0) and (string_find(string_downcase(src), "(module", 0) < 0)):
        return None
    else:
        r = xac_parse_lisp(src)
        return (xac_t2_flat_priv_scan(tail(r), None, None, None, {}) if al_truthy(head(r)) else None)

# Cache reusable expansions and negative skips (privacy or shared literals); required tooling can still print either.
# local
# !caps: (!fs !exec !try)
def xac_macro_program(runner: Any, ctx: Any, path: str, src: str, required: bool) -> Any:
    if (ctx is None):
        return xac_macro_run(runner, "xa-expand-program-source", path)
    else:
        entry = xac_macro_entry(ctx, "prog", xac_macro_key(ctx, "prog", src))
        hit = xac_macro_read(entry)
        if stringp(hit):
            return [0, hit, ""]
        else:
            skip = xac_macro_entry(ctx, "skip", xac_macro_key(ctx, "prog-skip", src))
            r = ([1, "", ""] if al_equal(xac_macro_read(skip), "skip") else ([1, "", ""] if ((not al_truthy(required)) and al_truthy(xac_macro_prog_flat_priv_nocache_p(src))) else xac_macro_run_snapshot(runner, "xa-expand-program-source-cacheable", src)))
            if (al_num_eq(nth(0, r), 0) and (not al_truthy(string_eq_at(nth(1, r), 0, ";; xa-nocache:")))):
                xac_macro_publish(ctx, entry, nth(1, r))
                return r
            else:
                if al_num_eq(nth(0, r), 0):
                    xac_macro_publish(ctx, skip, "skip")
                if al_truthy(required):
                    return xac_macro_run_snapshot(runner, "xa-expand-program-source", src)
                else:
                    return [1, "", ""]

# Release the staging snapshot of an expansion. It never points at a cache entry.
# !caps: (!fs !exec !try)
def xac_cleanup_mac(mpair: Any) -> Any:
    return xac_cleanup_source_stage(mpair)

# Check whether any top-level form in `forms` is a surviving `(defmacro ...)`.
# local
def xac_forms_have_defmacro_p(forms: Any) -> bool:
    if (not pairp(forms)):
        return None
    else:
        f = head(forms)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "defmacro")):
            return True
        else:
            return xac_forms_have_defmacro_p(tail(forms))

# Detect surviving top-level `defmacro` forms in an expanded payload so compile/JIT never runs a spurious second pass.
# local
def xac_expanded_has_defmacro_p(txt: str) -> bool:
    return (
        (
            lambda r:
                (xac_forms_have_defmacro_p(tail(r)) if al_truthy(head(r)) else True)
        )(xac_parse_lisp(txt))
        if al_truthy(xac_may_have_defmacro_p(txt))
        else None
    )

# For compile/JIT, only split out expansion when caching is available. Tooling must expand even without it.
# local
# !caps: (!fs !exec !try)
def xac_expand_macro_input(opts: XacOpts, runner: Any, src_path: str, src: str, bundle: Any, required: bool) -> XacTagged[Any]:
    ctx = (al_at(head(bundle), 1) if al_truthy(bundle) else xac_macro_context(opts, tail(runner)))
    if (al_truthy(ctx) or al_truthy(required)):
        r = xac_macro_program(runner, ctx, src_path, src, required)
        if al_num_eq(nth(0, r), 0):
            if ((not al_truthy(required)) and al_truthy(xac_expanded_has_defmacro_p(nth(1, r)))):
                return cons(sym("direct"), src_path)
            else:
                return xac_let_ok_with(
                    e((cons(sym("err"), e) if al_truthy(required) else cons(sym("direct"), src_path))),
                    (stage(xac_stage_source(nth(1, r))))(),
                    cons(sym("expanded"), stage)
                )
        elif al_truthy(required):
            return cons(sym("err"), xac_pick_err_msg(nth(1, r), nth(2, r), "macro expansion failed"))
        else:
            return cons(sym("direct"), src_path)
    else:
        return cons(sym("direct"), src_path)

# Reuse the validated compiler when the bundler already resolved it for Tier 1.
# local
# !caps: (!fs-ro !exec !try)
def xac_bundle_compiler(opts: XacOpts, self_dir: str, bundle: Any) -> XacResult[str]:
    runner = (al_at(head(bundle), 2) if al_truthy(bundle) else None)
    if al_truthy(runner):
        return cons(True, tail(runner))
    else:
        return xac_resolve_compiler(opts, self_dir)

# Expand likely macro sources for tooling; return tagged read failures for the caller's bundle cleanup.
# !caps: (!fs !exec !try)
def xac_maybe_expand_macros(opts: XacOpts, self_dir: str, src_path: str, bundle: Any) -> XacTagged[Any]:
    r = xa_try((lambda : read_file(src_path)))
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return cons(sym("err"), format_sexp(al_at(r, 1)))
    elif (not al_truthy(xac_may_have_defmacro_p(al_at(r, 1)))):
        return cons(sym("direct"), src_path)
    else:
        return xac_let_ok_with(
            e(cons(sym("err"), e)),
            (compiler(xac_bundle_compiler(opts, self_dir, bundle)))(),
            xac_expand_macro_input(opts, cons(None, compiler), src_path, al_at(r, 1), bundle, True)
        )

# Skip expansion when the source has no macro token, reusing pre-read text `pre-src` when non-nil.
# local
# !caps: (!fs !exec !try)
def xac_macro_source_input_src(opts: XacOpts, runner: Any, src_path: str, bundle: Any, required: bool, pre_src: Any) -> XacTagged[Any]:
    src = (pre_src if stringp(pre_src) else None)
    if stringp(src):
        if al_truthy(xac_may_have_defmacro_p(src)):
            return xac_expand_macro_input(opts, runner, src_path, src, bundle, required)
        else:
            return cons(sym("direct"), src_path)
    else:
        r = xa_try((lambda : read_file(src_path)))
        if (not al_eq(al_at(r, 0), sym("ok"))):
            if al_truthy(required):
                return cons(sym("err"), format_sexp(al_at(r, 1)))
            else:
                return cons(sym("direct"), src_path)
        elif al_truthy(xac_may_have_defmacro_p(al_at(r, 1))):
            return xac_expand_macro_input(opts, runner, src_path, al_at(r, 1), bundle, required)
        else:
            return cons(sym("direct"), src_path)

# Skip expansion when the source has no macro token. Report required reads as tagged errors so callers can clean up.
# local
# !caps: (!fs !exec !try)
def xac_macro_source_input(opts: XacOpts, runner: Any, src_path: str, bundle: Any, required: bool) -> XacTagged[Any]:
    return xac_macro_source_input_src(opts, runner, src_path, bundle, required, None)

# Opportunistically expand for compile/JIT using pre-read `pre-src` when available, avoiding env/file I/O on macro-free files.
# local
# !caps: (!fs !exec !try)
def xac_macro_compile_input_src(opts: XacOpts, runner: Any, src_path: str, bundle: Any, pre_src: Any) -> XacTagged[Any]:
    if (stringp(pre_src) and (not al_truthy(xac_may_have_defmacro_p(pre_src)))):
        return cons(sym("direct"), src_path)
    elif al_truthy(xac_macro_cache_enabled_p(opts)):
        r = xa_try((lambda : xac_macro_source_input_src(opts, runner, src_path, bundle, None, pre_src)))
        if al_eq(al_at(r, 0), sym("ok")):
            return al_at(r, 1)
        else:
            return cons(sym("direct"), src_path)
    else:
        return cons(sym("direct"), src_path)

# Opportunistically expand for compile/JIT, falling back to the original compiler path after a failed cache probe.
# local
# !caps: (!fs !exec !try)
def xac_macro_compile_input(opts: XacOpts, runner: Any, src_path: str, bundle: Any) -> XacTagged[Any]:
    return xac_macro_compile_input_src(opts, runner, src_path, bundle, None)

# Find the first active CLI option key in ks rejected by a mode's allowed-key predicate.
def xac_find_bad_opt_key(ks: XacStrlist, opts: XacOpts, allowed_p: Callable[[str], bool]) -> Any:
    if (ks is None):
        return None
    else:
        k = head(ks)
        if ((not (opts.get(k) is None)) and (not al_truthy(allowed_p(k)))):
            return k
        else:
            return xac_find_bad_opt_key(tail(ks), opts, allowed_p)

# Whitelist option keys permitted alongside --expand-macros.
def xac_expand_macros_allowed_key_p(k: str) -> bool:
    return (
        al_equal(k, "lean-out-flag") or
        (
            al_equal(k, "expand-macros") or
            (
                al_equal(k, "file") or
                (
                    al_equal(k, "orig-file") or
                    (
                        al_equal(k, "lean-out") or
                        (
                            al_equal(k, "compiler") or
                            (
                                al_equal(k, "lib-dir") or
                                (
                                    al_equal(k, "mod-cache") or
                                    (al_equal(k, "no-macro-cache") or (al_equal(k, "json") or al_equal(k, "assemble")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Find the first active CLI option key incompatible with --expand-macros.
def xac_expand_macros_bad_key(ks: XacStrlist, opts: XacOpts) -> Any:
    return xac_find_bad_opt_key(ks, opts, xac_expand_macros_allowed_key_p)

# Validate that --expand-macros is not combined with conflicting flags.
def xac_expand_macros_conflict_err(opts: XacOpts) -> Any:
    badk = xac_expand_macros_bad_key(map_keys(opts), opts)
    if (badk is None):
        return None
    else:
        return ("--expand-macros cannot be combined with " + xac_flag_for_key(opts, badk))

# Guard --out for --expand-macros/--emit-air against control chars, symlinks, input aliasing, directories, and FIFOs/sockets.
# !caps: (!fs-ro !exec !try)
def xac_validate_expand_out(opts: XacOpts, out_p: Any, compiler: str) -> Any:
    if (out_p is None):
        return None
    elif (al_num_eq(al_len(out_p), 0) or al_truthy(xac_has_bad_path_ctrl_p(out_p))):
        return ("invalid --out path: " + out_p)
    else:
        shit = xac_path_symlink_hit(out_p)
        if (not (shit is None)):
            return ("Security error: refusing symlinked --out path: " + shit)
        elif al_truthy(xac_build_output_alias_p(opts, out_p, compiler)):
            return "output aliases a compiler input"
        elif al_truthy((lambda st: (nth(3, st) if al_truthy(st) else None))(xac_try_stat(out_p))):
            return ("--out path is a directory: " + out_p)
        elif ((not al_equal(out_p, "/dev/null")) and
            al_truthy((
                lambda lst:
                    (al_bool((not al_num_eq((nth(2, lst) & 61440), 32768))) if al_truthy(lst) else None)
            )(xac_try_lstat(out_p)))):
            return ("Security error: refusing non-regular --out path: " + out_p)
        else:
            return None

# Handle --expand-macros: bundle imports, run xa-expand-program-source in the compiler, and emit to stdout or --out.
# !caps: (!io !fs !exec !try)
def xac_do_expand_macros(opts: XacOpts, self_dir: str, t0: int) -> int:
    file_p = opts.get("file")
    conf_err = xac_expand_macros_conflict_err(opts)
    if (not (conf_err is None)):
        return xac_err_opts(opts, "expand-macros", conf_err, 1, t0)
    elif (file_p is None):
        return xac_err_opts(opts, "expand-macros", "--expand-macros requires --file <path>", 1, t0)
    elif (not al_truthy(xac_regular_file_p(file_p))):
        return xac_err_opts(opts, "expand-macros", ("input file not found: " + file_p), 1, t0)
    else:
        return xac_let_tagged(
            e(xac_err_opts(opts, "expand-macros", e, 1, t0)),
            sym("bundled"),
            work_path,
            bpair,
            xac_prepare_bundled_file(opts, file_p, self_dir),
            xac_let_ok_with(
                e((xac_cleanup_bundle(bpair), xac_err_opts(opts, "expand-macros", e, 1, t0))[-1]),
                (compiler(xac_bundle_compiler(opts, self_dir, bpair)))(),
                (
                    lambda out_p:
                        (
                            lambda oerr:
                                (
                                    (xac_cleanup_bundle(bpair), xac_err_opts(opts, "expand-macros", oerr, 1, t0))[-1]
                                    if (not (oerr is None))
                                    else (
                                        lambda probe:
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
                                                                                    (xac_cleanup_bundle(bpair), (
                                                                                        (
                                                                                            xac_emit_json_err("expand-macros", xac_pick_err_msg(out, err, "macro expansion failed"), nrc, t0)
                                                                                            if al_truthy(opts.get("json"))
                                                                                            else (xac_forward_io(out, err), nrc)[-1]
                                                                                        )
                                                                                        if (not al_num_eq(rc, 0))
                                                                                        else (
                                                                                            lambda out_txt:
                                                                                                (
                                                                                                    lambda wres:
                                                                                                        (xac_err_opts(
                                                                                                            opts,
                                                                                                            "expand-macros",
                                                                                                            ("cannot write --out file " + out_p + ": " + (al_at(wres, 1) if stringp(al_at(wres, 1)) else format_sexp(al_at(wres, 1)))),
                                                                                                            1,
                                                                                                            t0
                                                                                                        ) if (not al_eq(al_at(wres, 0), sym("ok"))) else ((print(
                                                                                                            bytes_concat(
                                                                                                                [
                                                                                                                    "{\"ok\":true,\"stage\":\"expand-macros\",\"file\":",
                                                                                                                    xac_json_str(xac_orig_label(opts, "file")),
                                                                                                                    (
                                                                                                                        (",\"stdout\":" + xac_json_str(out))
                                                                                                                        if (out_p is None)
                                                                                                                        else (",\"out\":" + xac_json_str(out_p))
                                                                                                                    ),
                                                                                                                    ",\"rc\":0,\"ms\":",
                                                                                                                    xac_format_ms((sys_time_ns() - t0)),
                                                                                                                    "}"
                                                                                                                ]
                                                                                                            )
                                                                                                        ), 0)[-1] if al_truthy(opts.get("json")) else ((xac_forward_io(out, err) if (out_p is None) else None), 0)[-1]))
                                                                                                )(([sym("ok"), None] if (out_p is None) else xa_try((lambda : write_file(out_p, out_txt)))))
                                                                                        )(((out + "\n") if ((al_len(out) > 0) and (not al_num_eq(al_at(out, -1), 10))) else out))
                                                                                    ))[-1]
                                                                            )(xac_norm_rc(rc))
                                                                    )(nth(2, ex))
                                                            )(nth(1, ex))
                                                    )(nth(0, ex))
                                            )((
                                                    al_at(probe, 1)
                                                    if al_eq(al_at(probe, 0), sym("ok"))
                                                    else [1, "", format_sexp(al_at(probe, 1))]
                                                ))
                                    )(xa_try(
                                            (lambda : (
                                                lambda src:
                                                    (
                                                        lambda ctx:
                                                            xac_macro_program(cons(None, compiler), ctx, work_path, src, True)
                                                    )((al_at(head(bpair), 1) if al_truthy(bpair) else (xac_macro_context(opts, compiler) if al_truthy(xac_may_have_defmacro_p(src)) else None)))
                                            )(read_file(work_path)))
                                        ))
                                )
                        )(xac_validate_expand_out(opts, out_p, compiler))
                )(opts.get("lean-out"))
            )
        )

# Whitelist option keys permitted alongside --emit-air / --emit-air-l.
def xac_emit_air_allowed_key_p(k: str) -> bool:
    return (
        al_equal(k, "lean-out-flag") or
        (
            al_equal(k, "lean-out") or
            (
                al_equal(k, "emit-air") or
                (
                    al_equal(k, "emit-air-l") or
                    (
                        al_equal(k, "no-macro-cache") or
                        (
                            al_equal(k, "mod-cache") or
                            (
                                al_equal(k, "file") or
                                (
                                    al_equal(k, "orig-file") or
                                    (
                                        al_equal(k, "compiler") or
                                        (
                                            al_equal(k, "lib-dir") or
                                            (
                                                al_equal(k, "caps") or
                                                (
                                                    al_equal(k, "shake") or
                                                    (
                                                        al_equal(k, "no-shake") or
                                                        (
                                                            al_equal(k, "o2") or
                                                            (
                                                                al_equal(k, "o1-set") or
                                                                (
                                                                    al_equal(k, "strict-types") or
                                                                    (al_equal(k, "fp-contract") or (al_equal(k, "json") or al_equal(k, "assemble")))
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Find the first active CLI option key incompatible with --emit-air / --emit-air-l.
def xac_emit_air_bad_key(ks: XacStrlist, opts: XacOpts) -> Any:
    return xac_find_bad_opt_key(ks, opts, xac_emit_air_allowed_key_p)

# Reject mutually exclusive or unsupported flag combinations with --emit-air / --emit-air-l.
def xac_emit_air_conflict_err(opts: XacOpts) -> Any:
    if (al_truthy(opts.get("emit-air")) and al_truthy(opts.get("emit-air-l"))):
        return "--emit-air and --emit-air-l are mutually exclusive"
    elif (not (opts.get("manifest") is None)):
        return "--emit-air/--emit-air-l does not support --aln-manifest (use --file <path>)"
    elif al_truthy(xac_has_bad_ctrl_p(opts.get("caps"))):
        return "unsafe control character in --caps"
    else:
        badk = xac_emit_air_bad_key(map_keys(opts), opts)
        if (badk is None):
            return None
        else:
            return (("--emit-air-l" if al_truthy(opts.get("emit-air-l")) else "--emit-air") + " cannot be combined with " + xac_flag_for_key(opts, badk))

# Serialize caps, shake, and O2 options into the S-expression arg list for AIR text emission.
def xac_emit_air_args_str(opts: XacOpts) -> str:
    caps_str = al_map_get_or(opts, "caps", "all")
    return ("(" + xac_lisp_str(caps_str) + " " + ("t " if al_truthy(opts.get("shake")) else "nil ") + ("t)" if al_truthy(opts.get("o2")) else "nil)"))

# Handle --emit-air and --emit-air-l: bundle imports, invoke the compiler's AIR text emitter, and write stdout or --out.
# !caps: (!io !fs !exec !try)
def xac_do_emit_air(opts: XacOpts, self_dir: str, t0: int) -> int:
    is_l = opts.get("emit-air-l")
    stage = ("emit-air-l" if al_truthy(is_l) else "emit-air")
    file_p = opts.get("file")
    conf_err = xac_emit_air_conflict_err(opts)
    if (not (conf_err is None)):
        return xac_err_opts(opts, stage, conf_err, 1, t0)
    elif (file_p is None):
        return xac_err_opts(opts, stage, ("--" + stage + " requires --file <path>"), 1, t0)
    elif (not al_truthy(xac_regular_file_p(file_p))):
        return xac_err_opts(opts, stage, ("input file not found: " + file_p), 1, t0)
    else:
        return xac_let_tagged(
            e(xac_err_opts(opts, stage, e, 1, t0)),
            sym("bundled"),
            work_path,
            bpair,
            xac_prepare_bundled_file(opts, file_p, self_dir),
            xac_let_ok_with(
                e((xac_cleanup_bundle(bpair), xac_err_opts(opts, stage, e, 1, t0))[-1]),
                (compiler(xac_bundle_compiler(opts, self_dir, bpair)))(),
                (
                    lambda out_p:
                        (
                            lambda oerr:
                                (
                                    (xac_cleanup_bundle(bpair), xac_err_opts(opts, stage, oerr, 1, t0))[-1]
                                    if (not (oerr is None))
                                    else (
                                        lambda entry:
                                            (
                                                lambda cmd0:
                                                    (
                                                        lambda cmd1:
                                                            (
                                                                lambda fpc:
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
                                                                                                                    (xac_cleanup_bundle(bpair), (
                                                                                                                        (
                                                                                                                            xac_emit_json_err(stage, xac_pick_err_msg(out, err, "AIR emission failed"), nrc, t0)
                                                                                                                            if al_truthy(opts.get("json"))
                                                                                                                            else (xac_forward_io(out, err), nrc)[-1]
                                                                                                                        )
                                                                                                                        if (not al_num_eq(rc, 0))
                                                                                                                        else (
                                                                                                                            lambda out_txt:
                                                                                                                                (
                                                                                                                                    lambda wres:
                                                                                                                                        (xac_err_opts(
                                                                                                                                            opts,
                                                                                                                                            stage,
                                                                                                                                            ("cannot write --out file " + out_p + ": " + (al_at(wres, 1) if stringp(al_at(wres, 1)) else format_sexp(al_at(wres, 1)))),
                                                                                                                                            1,
                                                                                                                                            t0
                                                                                                                                        ) if (not al_eq(al_at(wres, 0), sym("ok"))) else ((print(
                                                                                                                                            bytes_concat(
                                                                                                                                                [
                                                                                                                                                    "{\"ok\":true,\"stage\":",
                                                                                                                                                    xac_json_str(stage),
                                                                                                                                                    ",\"file\":",
                                                                                                                                                    xac_json_str(xac_orig_label(opts, "file")),
                                                                                                                                                    (
                                                                                                                                                        (",\"stdout\":" + xac_json_str(out_txt))
                                                                                                                                                        if (out_p is None)
                                                                                                                                                        else (",\"out\":" + xac_json_str(out_p))
                                                                                                                                                    ),
                                                                                                                                                    ",\"rc\":0,\"ms\":",
                                                                                                                                                    xac_format_ms((sys_time_ns() - t0)),
                                                                                                                                                    "}"
                                                                                                                                                ]
                                                                                                                                            )
                                                                                                                                        ), 0)[-1] if al_truthy(opts.get("json")) else ((xac_forward_io(out_txt, err) if (out_p is None) else None), 0)[-1]))
                                                                                                                                )(([sym("ok"), None] if (out_p is None) else xa_try((lambda : write_file(out_p, out_txt)))))
                                                                                                                        )(((out + "\n") if ((al_len(out) > 0) and (not al_num_eq(al_at(out, -1), 10))) else out))
                                                                                                                    ))[-1]
                                                                                                            )(xac_norm_rc(rc))
                                                                                                    )(nth(2, ex))
                                                                                            )(nth(1, ex))
                                                                                    )(nth(0, ex))
                                                                            )(sys_exec(cmd, ""))
                                                                    )((cmd1 if (fpc is None) else append(cmd1, ["--", ("--fp-contract=" + fpc)])))
                                                            )(opts.get("fp-contract"))
                                                    )((append(cmd0, ["--strict-types"]) if al_truthy(opts.get("strict-types")) else cmd0))
                                            )([
                                                    compiler,
                                                    "--call",
                                                    entry,
                                                    "--aln-file-arg",
                                                    work_path,
                                                    "--args",
                                                    xac_emit_air_args_str(opts),
                                                    "--raw"
                                                ])
                                    )(("xa-emit-air-l-text" if al_truthy(is_l) else "xa-emit-air-text"))
                                )
                        )(xac_validate_expand_out(opts, out_p, compiler))
                )(opts.get("lean-out"))
            )
        )

# Return the smaller non-negative position of a and b, or -1 when both are negative.
# local
def xac_min_pos(a: int, b: int) -> int:
    if ((a >= 0) and (b >= 0)):
        if (a < b):
            return a
        else:
            return b
    elif (a >= 0):
        return a
    else:
        return b

# Find earliest index >= start where s[st..st+5] matches ASCII case-insensitive "import",
# scanning on the rarer 'p'/'P' byte at offset +2 to minimize candidate probes.
# local
def xac_find_import_ci_from(s: str, i: int, last: int, p_lo: int, p_hi: int) -> int:
    p1 = (bytes_find_byte(s, i, 112) if (al_num_eq(p_lo, -2) or ((p_lo >= 0) and (p_lo < i))) else p_lo)
    p2 = (bytes_find_byte(s, i, 80) if (al_num_eq(p_hi, -2) or ((p_hi >= 0) and (p_hi < i))) else p_hi)
    hit = xac_min_pos(p1, p2)
    if ((hit < 0) or (hit > last)):
        return -1
    else:
        st = al_wrap((hit - 2))
        if (al_num_eq((bytes_u32_at(s, st) & 3755991007), 1330662729) and
            al_num_eq((bytes_u32_at(s, hit) & 3755991007), 1414680400)):
            return st
        else:
            return xac_find_import_ci_from(s, al_wrap((hit + 1)), last, p1, p2)

# Return earliest index >= start where case-insensitive "import" occurs in s, or -1.
# local
def xac_find_import_pos(s: str, start: int, n: int) -> int:
    if (al_wrap((start + 6)) > n):
        return -1
    else:
        return xac_find_import_ci_from(s, al_wrap((start + 2)), al_wrap((n - 4)), -2, -2)

# Search only at a candidate i/I. Folding bit 5 matches ASCII case pairs without copying the source.
def xac_find_import_case(s: str, i: int, last: int, lead: int) -> bool:
    p = bytes_find_byte(s, i, lead)
    return (
        (
            (
                True
                if (al_num_eq((bytes_u32_at(s, p) & 3755991007), 1330662729) and
                    al_num_eq((bytes_u32_at(s, al_wrap((p + 2))) & 3755991007), 1414680400))
                else xac_find_import_case(s, al_wrap((p + 1)), last, lead)
            )
            if (p <= last)
            else None
        )
        if (p >= 0)
        else None
    )

# Strictly O(n) string-body skipper retaining the next '"' position across non-quote escapes (\n, \\, etc.).
# local
def xac_skip_str_body_q(s: str, i: int, n: int, q: int) -> int:
    if (i >= n):
        return -1
    else:
        q1 = (bytes_find_byte(s, i, 34) if (al_num_eq(q, -2) or ((q >= 0) and (q < i))) else q)
        if (q1 < 0):
            return -1
        else:
            bs = bytes_find_byte(s, i, 92)
            if ((bs < 0) or (bs > q1)):
                return al_wrap((q1 + 1))
            elif (al_wrap((bs + 1)) >= n):
                return -1
            else:
                return xac_skip_str_body_q(s, al_wrap((bs + 2)), n, q1)

# Advance past a double-quoted string literal body starting at i in O(n) time, returning index after closing '"' or -1 on EOF.
def xac_skip_str_body(s: str, i: int, n: int) -> int:
    return xac_skip_str_body_q(s, i, n, -2)

# Jump-scan outside strings and ';' comments for '|' or case-insensitive "import" using cached native byte-search cursors.
# local
def xac_scan_code_import_fast(s: str, i: int, n: int, nq: int, ns: int, nb: int, ni: int) -> bool:
    if (i >= n):
        return None
    else:
        b1 = (bytes_find_byte(s, i, 124) if (al_num_eq(nb, -2) or ((nb >= 0) and (nb < i))) else nb)
        i1 = (xac_find_import_pos(s, i, n) if (al_num_eq(ni, -2) or ((ni >= 0) and (ni < i))) else ni)
        hit = xac_min_pos(b1, i1)
        if (hit < 0):
            return None
        else:
            q1 = (bytes_find_byte(s, i, 34) if (al_num_eq(nq, -2) or ((nq >= 0) and (nq < i))) else nq)
            s1 = (bytes_find_byte(s, i, 59) if (al_num_eq(ns, -2) or ((ns >= 0) and (ns < i))) else ns)
            delim = xac_min_pos(q1, s1)
            if ((delim < 0) or (hit < delim)):
                return True
            elif al_num_eq(delim, q1):
                nxt = xac_skip_str_body(s, al_wrap((delim + 1)), n)
                if (nxt < 0):
                    return True
                else:
                    return xac_scan_code_import_fast(s, nxt, n, -2, s1, b1, i1)
            else:
                nl = bytes_find_byte(s, al_wrap((delim + 1)), 10)
                if (nl < 0):
                    return None
                else:
                    return xac_scan_code_import_fast(s, al_wrap((nl + 1)), n, q1, -2, b1, i1)

# Return nil when no '|' or case-insensitive "import" occurs outside strings and comments, skipping full AST parse.
def xac_src_may_have_import_code_p(s: str) -> bool:
    n = al_len(s)
    st = xac_skip_shebang(s, n)
    return xac_scan_code_import_fast(s, st, n, -2, -2, -2, -2)

# Preserve the conservative reader gate: import text anywhere, bars, or backslashes trigger the full parse.
def xac_may_have_import_p(s: Any) -> bool:
    return (
        al_bool((not (s is None))) and
        (
            al_bool((bytes_find_byte(s, 0, 124) >= 0)) or
            (
                al_bool((bytes_find_byte(s, 0, 92) >= 0)) or
                al_bool((xac_find_import_pos(s, 0, al_len(s)) >= 0))
            )
        )
    )

# Check whether a byte is a valid leading character of a dotted module path segment (letter or underscore).
def xac_mod_seg_start_p(c: int) -> bool:
    return (
        (al_bool((c >= 65)) and al_bool((c <= 90))) or
        ((al_bool((c >= 97)) and al_bool((c <= 122))) or al_bool(al_num_eq(c, 95)))
    )

# Check whether a byte is valid inside a module path segment (alphanumeric, underscore, or hyphen).
def xac_mod_seg_char_p(c: int) -> bool:
    return al_or(
        xac_mod_seg_start_p(c),
        lambda: ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_bool(al_num_eq(c, 45)))
    )

# Validate dot-separated module segments (at most 8 segments, no empty segments, safe identifier charset).
def xac_valid_mod_name_loop(s: str, i: int, n: int, seg_len: int, seg_cnt: int) -> bool:
    if (i >= n):
        return (al_bool((seg_len > 0)) and al_bool((seg_cnt <= 8)))
    else:
        c = al_at(s, i)
        if al_num_eq(c, 46):
            if (al_num_eq(seg_len, 0) or (seg_cnt >= 8)):
                return None
            else:
                return xac_valid_mod_name_loop(s, al_wrap((i + 1)), n, 0, al_wrap((seg_cnt + 1)))
        elif al_num_eq(seg_len, 0):
            if al_truthy(xac_mod_seg_start_p(c)):
                return xac_valid_mod_name_loop(s, al_wrap((i + 1)), n, 1, seg_cnt)
            else:
                return None
        elif al_truthy(xac_mod_seg_char_p(c)):
            return xac_valid_mod_name_loop(s, al_wrap((i + 1)), n, al_wrap((seg_len + 1)), seg_cnt)
        else:
            return None

# Enforce module name syntax (1..64 bytes, safe dotted segments) to block path traversal in (import ...).
def xac_valid_mod_name_p(name: Any) -> bool:
    if ((name is None) or (not stringp(name))):
        return None
    else:
        n = al_len(name)
        if (al_num_eq(n, 0) or (n > 64)):
            return None
        else:
            return xac_valid_mod_name_loop(name, 0, n, 0, 1)

# Tail-recursively split a validated dotted module name on '.' into path segments.
def xac_split_mod_segs_loop(s: str, i: int, n: int, start: int, acc: XacStrlist) -> XacStrlist:
    if (i >= n):
        return reverse(cons(al_sub(s, start, n), acc))
    elif al_num_eq(al_at(s, i), 46):
        return xac_split_mod_segs_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(al_sub(s, start, i), acc))
    else:
        return xac_split_mod_segs_loop(s, al_wrap((i + 1)), n, start, acc)

# Split a module name like 'a.b.c' into relative directory/file segments.
def xac_split_mod_segs(name: str) -> XacStrlist:
    return xac_split_mod_segs_loop(name, 0, al_len(name), 0, None)

# Test via sys-lstat whether a path (with trailing slashes stripped) is itself a symbolic link.
# !caps: (!fs-ro !try)
def xac_symlink_p(path: Any) -> bool:
    if ((path is None) or al_num_eq(al_len(path), 0) or al_truthy(xac_has_bad_path_ctrl_p(path))):
        return None
    else:
        return xac_lstat_symlink_p(xac_strip_trailing_slashes(path))

# Check via sys-stat that a path exists and is a directory.
# !caps: (!fs-ro !try)
def xac_dir_p(p: str) -> bool:
    st = xac_try_stat(p)
    return (al_bool((not (st is None))) and al_bool((not (nth(3, st) is None))))

# Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match.
def xac_proc_env_find_loop(buf: str, pos: int, n: int, name: str, nlen: int) -> Any:
    if (pos >= n):
        return None
    else:
        nul = bytes_find_byte(buf, pos, 0)
        end = (n if (nul < 0) else nul)
        elen = al_wrap((end - pos))
        if ((elen > nlen) and
            al_num_eq(al_at(buf, al_wrap((pos + nlen))), 61) and
            al_truthy(xac_match_at_loop(buf, pos, name, 0, nlen))):
            return cons(True, al_sub(buf, al_wrap((pos + al_wrap((nlen + 1)))), end))
        else:
            return xac_proc_env_find_loop(buf, al_wrap((end + 1)), n, name, nlen)

# Read /proc/self/environ once into a reusable buffer (or nil when procfs is absent).
# local
# !caps: (!fs-ro !try)
def xac_read_proc_env() -> Any:
    pr = xa_try((lambda : read_file("/proc/self/environ")))
    if al_eq(al_at(pr, 0), sym("ok")):
        return al_at(pr, 1)
    else:
        return None

# Look up an environment variable in a pre-read /proc/self/environ buffer, falling back to xac-getenv when nil.
# local
# !caps: (!fs-ro !exec !try)
def xac_env_in_buf(buf: Any, name: str) -> Any:
    if stringp(buf):
        hit = xac_proc_env_find_loop(buf, 0, al_len(buf), name, al_len(name))
        if (hit is None):
            return None
        else:
            return tail(hit)
    else:
        return xac_getenv(name)

# Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent.
# !caps: (!fs-ro !exec !try)
def xac_getenv(name: str) -> Any:
    pr = xa_try((lambda : read_file("/proc/self/environ")))
    if al_eq(al_at(pr, 0), sym("ok")):
        buf = al_at(pr, 1)
        hit = xac_proc_env_find_loop(buf, 0, al_len(buf), name, al_len(name))
        if (hit is None):
            return None
        else:
            return tail(hit)
    else:
        sh_cmd = "case \"$1\" in ''|[!A-Za-z_]*|*[!A-Za-z0-9_]*) exit 2;; esac; eval \"if [ \\\"\\${$1+x}\\\" = x ]; then printf '%s' \\\"\\$$1\\\"; exit 0; else exit 1; fi\""
        ex = sys_exec(["/bin/sh", "-c", sh_cmd, "_", name], "")
        if al_num_eq(nth(0, ex), 0):
            return nth(1, ex)
        else:
            return None

# Check whether a segment list contains "." or ".." traversal components.
def xac_has_dot_seg_p(segs: XacStrlist) -> bool:
    if (segs is None):
        return None
    elif (al_equal(head(segs), ".") or al_equal(head(segs), "..")):
        return True
    else:
        return xac_has_dot_seg_p(tail(segs))

# Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else sys-getcwd) or nil on error.
# !caps: (!fs-ro !exec !try)
def xac_logical_cwd() -> Any:
    phys = xac_current_dir()
    if (phys is None):
        return None
    else:
        pwd_raw = xac_getenv("PWD")
        if ((not (pwd_raw is None)) and
            al_truthy(xac_abs_path_p(pwd_raw)) and
            (not al_truthy(xac_has_bad_ctrl_p(pwd_raw)))):
            pwd_clean = xac_strip_trailing_slashes(pwd_raw)
            if ((not al_truthy(xac_has_dot_seg_p(xac_split_path_segs(pwd_clean)))) and
                al_truthy(xac_dir_p(pwd_clean)) and
                al_equal(xac_realpath(pwd_clean), phys)):
                return pwd_clean
            else:
                return phys
        else:
            return phys

# Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it.
# !caps: (!fs-ro !try)
def xac_walk_abs_symlink_stack(segs: XacStrlist, stk: XacStrlist) -> Any:
    if (segs is None):
        return None
    else:
        seg = head(segs)
        rem = tail(segs)
        if (al_equal(seg, "") or al_equal(seg, ".")):
            return xac_walk_abs_symlink_stack(rem, stk)
        elif al_equal(seg, ".."):
            return xac_walk_abs_symlink_stack(rem, (None if (stk is None) else tail(stk)))
        else:
            next_p = (("/" + seg) if (stk is None) else (head(stk) + "/" + seg))
            if al_truthy(xac_lstat_symlink_p(next_p)):
                os = (xac_apple_os_symlink_target(next_p) if (stk is None) else None)
                if (os is None):
                    return next_p
                else:
                    return xac_walk_abs_symlink_stack(rem, [os, "/private"])
            else:
                return xac_walk_abs_symlink_stack(rem, cons(next_p, stk))

# Incrementally walk a relative path's segments with a normalized stack (preserving leading '..'), lstat-checking every pushed component before '..' can pop it.
# !caps: (!fs-ro !try)
def xac_walk_rel_symlink_stack(segs: XacStrlist, stk: Any) -> Any:
    if (segs is None):
        return None
    else:
        seg = head(segs)
        rem = tail(segs)
        if (al_equal(seg, "") or al_equal(seg, ".")):
            return xac_walk_rel_symlink_stack(rem, stk)
        elif al_equal(seg, ".."):
            if ((not (stk is None)) and (not al_equal(head(head(stk)), ".."))):
                return xac_walk_rel_symlink_stack(rem, tail(stk))
            else:
                next_p = (".." if (stk is None) else (tail(head(stk)) + "/.."))
                return xac_walk_rel_symlink_stack(rem, cons(cons("..", next_p), stk))
        else:
            next_p = (seg if (stk is None) else (tail(head(stk)) + "/" + seg))
            if al_truthy(xac_lstat_symlink_p(next_p)):
                return next_p
            else:
                return xac_walk_rel_symlink_stack(rem, cons(cons(seg, next_p), stk))

# Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot evade symlink guards.
# !caps: (!fs-ro !try)
def xac_check_abs_symlink_hit(abs_path: str) -> Any:
    return xac_walk_abs_symlink_stack(xac_split_path_segs(abs_path), None)

# Check every incrementally-pushed prefix of a relative path without prepending $PWD.
# !caps: (!fs-ro !try)
def xac_check_rel_symlink_hit(rel_path: str) -> Any:
    return xac_walk_rel_symlink_stack(xac_split_path_segs(rel_path), None)

# Walk prefix components of a read-only module or --lib-dir path via sys-lstat without prepending $PWD for relative paths.
# !caps: (!fs-ro !try)
def xac_mod_path_symlink_hit(path: Any) -> Any:
    if ((path is None) or al_num_eq(al_len(path), 0)):
        return None
    elif al_truthy(xac_has_bad_path_ctrl_p(path)):
        return path
    else:
        p = xac_strip_trailing_slashes(path)
        if al_truthy(xac_abs_path_p(p)):
            return xac_check_abs_symlink_hit(p)
        else:
            return xac_check_rel_symlink_hit(p)

# Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat, optionally permitting legal POSIX tab/LF/CR bytes.
# !caps: (!fs-ro !exec !try)
def xac_path_symlink_hit_ex(path: Any, allow_ws_ctrl: bool) -> Any:
    if ((path is None) or al_num_eq(al_len(path), 0)):
        return None
    elif al_truthy((xac_has_bad_ctrl_p(path) if al_truthy(allow_ws_ctrl) else xac_has_bad_path_ctrl_p(path))):
        return path
    else:
        p = xac_strip_trailing_slashes(path)
        if al_truthy(xac_abs_path_p(p)):
            return xac_check_abs_symlink_hit(p)
        else:
            lcwd = xac_logical_cwd()
            if (lcwd is None):
                return path
            else:
                return xac_check_abs_symlink_hit(xac_path_join(lcwd, p))

# Walk every prefix component of a writable path (expanding logical $PWD for relative paths and incrementally checking every segment) via sys-lstat.
# !caps: (!fs-ro !exec !try)
def xac_path_symlink_hit(path: Any) -> Any:
    return xac_path_symlink_hit_ex(path, None)

# Validate that --lib-dir has no control chars, contains no symlinks along its path, and is an existing directory.
# !caps: (!fs-ro !try)
def xac_validate_lib_dir(opts: XacOpts) -> Any:
    ld = opts.get("lib-dir")
    if (ld is None):
        return None
    elif (al_num_eq(al_len(ld), 0) or al_truthy(xac_has_bad_path_ctrl_p(ld))):
        return ("--lib-dir is invalid: " + ld)
    else:
        shit = xac_mod_path_symlink_hit(ld)
        if (not (shit is None)):
            return ("Security error: refusing symlinked --lib-dir path: " + shit)
        else:
            st = xac_try_stat(ld)
            if ((st is None) or (nth(3, st) is None)):
                return ("--lib-dir is not an existing directory: " + ld)
            else:
                return None

# Walk module segments under a verified root via sys-lstat, refusing symlinks and non-regular leaf files.
# !caps: (!fs-ro !try)
def xac_probe_mod_segs_loop(cur: str, segs: XacStrlist) -> XacTagged[Any]:
    if (segs is None):
        return cons(sym("missing"), None)
    else:
        last_p = al_bool((tail(segs) is None))
        seg = ((head(segs) + ".aln") if al_truthy(last_p) else head(segs))
        next_p = ((cur + seg) if al_num_eq(al_at(cur, -1), 47) else (cur + "/" + seg))
        st = xac_try_lstat(next_p)
        if (st is None):
            return cons(sym("missing"), None)
        elif al_num_eq((nth(2, st) & 61440), 40960):
            return cons(sym("sec"), ("Security error: refusing symlinked module path: " + next_p))
        elif al_truthy(last_p):
            if al_num_eq((nth(2, st) & 61440), 32768):
                return cons(sym("ok"), next_p)
            else:
                return cons(sym("sec"), ("Security error: module path is not a regular file: " + next_p))
        elif (nth(3, st) is None):
            return cons(sym("missing"), None)
        else:
            return xac_probe_mod_segs_loop(next_p, tail(segs))

# Pre-validate a module search root once (control chars, symlink-free prefix, and directory check) for repeated DFS lookups.
# local
# !caps: (!fs-ro !try)
def xac_prep_mod_root(root: Any) -> XacTagged[Any]:
    if ((root is None) or al_num_eq(al_len(root), 0)):
        return cons(sym("missing"), None)
    elif al_truthy(xac_has_bad_path_ctrl_p(root)):
        return cons(sym("sec"), ("Security error: invalid search root: " + root))
    else:
        r = xac_strip_trailing_slashes(root)
        if al_num_eq(al_len(r), 0):
            return cons(sym("missing"), None)
        else:
            shit = xac_mod_path_symlink_hit(r)
            if (not (shit is None)):
                return cons(sym("sec"), ("Security error: refusing symlinked module path: " + shit))
            else:
                rst = xac_try_lstat(r)
                if ((rst is None) or (nth(3, rst) is None)):
                    return cons(sym("missing"), None)
                else:
                    return cons(sym("ok"), r)

# Probe a module under an already-validated search root descriptor without repeating ancestor lstat walks.
# local
# !caps: (!fs-ro !try)
def xac_probe_prepped_root(prep: XacTagged[Any], segs: XacStrlist) -> XacTagged[Any]:
    if al_eq(head(prep), sym("ok")):
        return xac_probe_mod_segs_loop(tail(prep), segs)
    else:
        return prep

# Locate an imported module file using pre-validated entry-dir and lib-dir descriptors.
# local
# !caps: (!fs-ro !try)
def xac_find_mod_file_prepped(mod_name: str, entry_r: XacTagged[Any], lib_r: XacTagged[Any], entry_dir: str, lib_dir: Any) -> XacTagged[str]:
    if (not al_truthy(xac_valid_mod_name_p(mod_name))):
        return cons(sym("err"), ("Security error: invalid module name: " + mod_name))
    else:
        segs = xac_split_mod_segs(mod_name)
        r1 = xac_probe_prepped_root(entry_r, segs)
        if al_eq(head(r1), sym("ok")):
            return r1
        elif al_eq(head(r1), sym("sec")):
            return cons(sym("err"), tail(r1))
        elif (not (lib_dir is None)):
            r2 = xac_probe_prepped_root(lib_r, segs)
            if al_eq(head(r2), sym("ok")):
                return r2
            elif al_eq(head(r2), sym("sec")):
                return cons(sym("err"), tail(r2))
            else:
                return cons(
                    sym("err"),
                    ("Module error: module '" + mod_name + "' not found in " + entry_dir + " or " + lib_dir)
                )
        else:
            return cons(sym("err"), ("Module error: module '" + mod_name + "' not found in " + entry_dir))

# Safely resolve a module under a trusted root via native sys-lstat, refusing symlinks at any ancestor or leaf and requiring a regular file.
# !caps: (!fs-ro !try)
def xac_probe_mod_in_root(root: str, segs: XacStrlist) -> XacTagged[Any]:
    return xac_probe_prepped_root(xac_prep_mod_root(root), segs)

# Locate an imported module file by probing the entry directory first and optional --lib-dir second.
# !caps: (!fs-ro !try)
def xac_find_mod_file(mod_name: str, entry_dir: str, lib_dir: Any) -> XacTagged[str]:
    return xac_find_mod_file_prepped(mod_name, xac_prep_mod_root(entry_dir), xac_prep_mod_root(lib_dir), entry_dir, lib_dir)

# Format a non-symbol (import ...) argument for security error reporting.
def xac_format_bad_mod_arg(arg: Any) -> str:
    if stringp(arg):
        return arg
    elif (arg is None):
        return "nil"
    elif al_eq(arg, True):
        return "t"
    elif symbolp(arg):
        return str(arg)
    else:
        return format_sexp(arg)

# Validate one (import <sym>) form against module naming rules and self-import cycles, deduplicating seen imports.
def xac_check_import_form(form: tuple[Any, Any], cur_mod: Any, seen_imps: XacStrset, imps_rev: XacStrlist) -> XacResult[Any]:
    if (not pairp(form[1])):
        return cons(None, "Security error: invalid module name: ")
    else:
        arg = head(tail(form))
        if (not symbolp(arg)):
            return cons(None, ("Security error: invalid module name: " + xac_format_bad_mod_arg(arg)))
        else:
            nm = str(arg)
            if (not al_truthy(xac_valid_mod_name_p(nm))):
                return cons(None, ("Security error: invalid module name: " + nm))
            elif ((not (cur_mod is None)) and al_equal(nm, cur_mod)):
                return cons(None, ("Module error: circular import detected: " + cur_mod + " -> " + cur_mod))
            elif (nm in seen_imps):
                return cons(True, cons(seen_imps, imps_rev))
            else:
                return cons(True, cons(map_put(seen_imps, nm, True), cons(nm, imps_rev)))

# Scan direct child forms inside a (module ...) block to collect and validate its (import ...) declarations.
def xac_scan_mod_children(forms: Any, cur_mod: Any, seen_imps: XacStrset, imps_rev: XacStrlist) -> XacResult[Any]:
    if (not pairp(forms)):
        return cons(True, cons(seen_imps, imps_rev))
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("import"))):
            return xac_let_ok(
                (ir(xac_check_import_form(f, cur_mod, seen_imps, imps_rev)))(),
                xac_scan_mod_children(tail(forms), cur_mod, head(ir), tail(ir))
            )
        else:
            return xac_scan_mod_children(tail(forms), cur_mod, seen_imps, imps_rev)

# Walk top-level forms of a file to collect inline (module ...) names and deduplicated (import ...) dependencies.
def xac_scan_ast_mods_loop(forms: Any, inlines: XacStrset, seen_imps: XacStrset, imps_rev: XacStrlist) -> XacResult[Any]:
    if (not pairp(forms)):
        return cons(True, [inlines, reverse(imps_rev)])
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("module"))):
            mname = (str(head(tail(f))) if (pairp(tail(f)) and symbolp(head(tail(f)))) else None)
            in2 = (map_put(inlines, mname, True) if (not (mname is None)) else inlines)
            return xac_let_ok(
                (cr(
                    (
                        xac_scan_mod_children(tail(tail(f)), mname, seen_imps, imps_rev)
                        if pairp(tail(f))
                        else cons(True, cons(seen_imps, imps_rev))
                    )
                ))(),
                xac_scan_ast_mods_loop(tail(forms), in2, head(cr), tail(cr))
            )
        elif (pairp(f) and al_eq(head(f), sym("import"))):
            return xac_let_ok(
                (ir(xac_check_import_form(f, None, seen_imps, imps_rev)))(),
                xac_scan_ast_mods_loop(tail(forms), inlines, head(ir), tail(ir))
            )
        else:
            return xac_scan_ast_mods_loop(tail(forms), inlines, seen_imps, imps_rev)

# Scan a parsed file's top-level forms for inline module declarations and imported module names.
def xac_scan_ast_mods_imports(forms: Any) -> XacResult[Any]:
    return xac_scan_ast_mods_loop(forms, {}, {}, None)

# Filter out inline-defined modules from an import list, retaining only external file dependencies.
def xac_filter_ext_imports_loop(imps: XacStrlist, inlines: XacStrset, acc: XacStrlist) -> XacStrlist:
    if (imps is None):
        return reverse(acc)
    else:
        m = head(imps)
        if (m in inlines):
            return xac_filter_ext_imports_loop(tail(imps), inlines, acc)
        else:
            return xac_filter_ext_imports_loop(tail(imps), inlines, cons(m, acc))

# Format a circular (import ...) chain from the active DFS stack for module error diagnostics.
def xac_format_cycle_loop(active: XacStrlist, target: str, acc: XacStrlist) -> str:
    if (active is None):
        return string_join(cons(target, acc), " -> ")
    else:
        m = head(active)
        if al_equal(m, target):
            return string_join(cons(m, acc), " -> ")
        else:
            return xac_format_cycle_loop(tail(active), target, cons(m, acc))

# Push pending ('visit mod depth) frames onto the explicit iterative DFS stack.
def xac_push_visit_frames(imps: XacStrlist, depth: int, stack: list[Any]) -> list[Any]:
    if (imps is None):
        return stack
    else:
        return xac_push_visit_frames(tail(imps), depth, cons([sym("visit"), head(imps), depth], stack))

# Return true when `--mod-cache` is not disabled by global or script cache bypass env vars in `eb`.
# local
# !caps: (!fs-ro !exec !try)
def xac_mc_enabled_buf_p(eb: Any) -> bool:
    return (
        al_bool((not al_equal(xac_env_in_buf(eb, "NO_CACHE"), "1"))) and
        (
            al_bool((not al_equal(xac_env_in_buf(eb, "ALIEN_NO_MOD_CACHE"), "1"))) and
            (
                al_bool((not al_equal(xac_env_in_buf(eb, "ALIEN_NO_DERIVED_CACHE"), "1"))) and
                al_bool((not al_equal(xac_env_in_buf(eb, "ALIEN_SCRIPT_NO_CACHE"), "1")))
            )
        )
    )

# Return true when `--mod-cache` is not disabled by global or script cache bypass env vars.
# local
# !caps: (!fs-ro !exec !try)
def xac_mc_enabled_p() -> bool:
    return xac_mc_enabled_buf_p(xac_read_proc_env())

# Build private user-owned candidate roots for bare `--mod-cache` (never falling back to world-shared `/tmp`).
# local
# !caps: (!fs-ro !exec !try)
def xac_mc_default_roots() -> list[Any]:
    direct = xac_macro_cache_env("ALIEN_MOD_CACHE")
    if al_truthy(direct):
        if al_truthy(xac_abs_path_p(direct)):
            return [cons(direct, None)]
        else:
            return None
    else:
        derived = xac_macro_cache_env("ALIEN_DERIVED_CACHE")
        if al_truthy(derived):
            if al_truthy(xac_abs_path_p(derived)):
                return [cons(xac_path_join(derived, "modcache"), True)]
            else:
                return None
        else:
            xdg = xac_macro_cache_env("XDG_CACHE_HOME")
            if al_truthy(xac_abs_path_p(xdg)):
                return [cons(xac_path_join(xdg, "alien-modcache"), None)]
            else:
                home = xac_macro_cache_env("HOME")
                rt = xac_macro_cache_env("XDG_RUNTIME_DIR")
                c2 = ([cons(xac_path_join(rt, "alien-modcache"), None)] if al_truthy(xac_abs_path_p(rt)) else None)
                if al_truthy(xac_abs_path_p(home)):
                    return cons(
                        cons(xac_path_join(home, ".cache/alien-modcache"), True),
                        cons(cons(xac_path_join(home, ".alien-modcache"), None), c2)
                    )
                else:
                    return c2

# Filter out `.` segments while rejecting `..` segments; returns `(cons t segs)` or `(cons nil nil)`.
# local
def xac_mc_clean_segs(segs: XacStrlist, acc: XacStrlist) -> tuple[bool, Any]:
    if (segs is None):
        return cons(True, reverse(acc))
    elif al_equal(head(segs), "."):
        return xac_mc_clean_segs(tail(segs), acc)
    elif al_equal(head(segs), ".."):
        return cons(None, None)
    else:
        return xac_mc_clean_segs(tail(segs), cons(head(segs), acc))

# Normalize an explicit `--mod-cache` directory to a clean absolute path (resolving relative paths against CWD).
# local
# !caps: (!fs-ro !try)
def xac_mc_norm_abs(raw: str) -> Any:
    if (al_num_eq(al_len(raw), 0) or al_truthy(xac_has_bad_path_ctrl_p(raw))):
        return None
    else:
        abs_2 = (
            raw
            if al_truthy(xac_abs_path_p(raw))
            else (
                lambda cr:
                    (
                        xac_path_join(al_at(cr, 1), raw)
                        if (al_eq(al_at(cr, 0), sym("ok")) and
                            stringp(al_at(cr, 1)) and
                            al_truthy(xac_abs_path_p(al_at(cr, 1))))
                        else None
                    )
            )(xa_try((lambda : sys_getcwd())))
        )
        segs = (xac_split_path_segs(abs_2) if stringp(abs_2) else None)
        cln = (xac_mc_clean_segs(segs, None) if pairp(segs) else cons(None, None))
        if (al_truthy(head(cln)) and pairp(tail(cln))):
            return cons(("/" + string_join(tail(cln), "/")), tail(cln))
        else:
            return None

# Resolve and strictly validate the `--mod-cache` directory via mode-0700 non-symlink DAC checks using one env read.
# Returns `('ok . abs-dir)`, `('off . nil)` when disabled/unavailable, or `('err . msg)` on unsafe explicit `--mod-cache`.
# !caps: (!fs !exec !try)
def xac_mc_resolve_dir_checked(opts: XacOpts) -> XacTagged[Any]:
    opt_v = opts.get("mod-cache")
    eb = xac_read_proc_env()
    if (not stringp(opt_v)):
        env_v = xac_env_in_buf(eb, "ALIEN_MOD_CACHE")
        if ((env_v is None) or
            al_num_eq(al_len(env_v), 0) or
            (not al_truthy(xac_abs_path_p(env_v))) or
            (not al_truthy(xac_mc_enabled_buf_p(eb)))):
            return cons(sym("off"), None)
        else:
            ready = (xac_macro_try_roots([cons(env_v, None)]) if al_truthy(xac_macro_cache_dac_p()) else None)
            if stringp(ready):
                return cons(sym("ok"), ready)
            else:
                return cons(sym("off"), None)
    elif (not al_truthy(xac_mc_enabled_buf_p(eb))):
        return cons(sym("off"), None)
    elif (al_len(opt_v) > 0):
        if (not al_truthy(head(xac_mc_clean_segs(xac_split_path_segs(opt_v), None)))):
            return cons(
                sym("err"),
                ("unsafe --mod-cache directory: " + opt_v + " (--mod-cache path must not contain '..')")
            )
        else:
            norm = (xac_mc_norm_abs(opt_v) if al_truthy(xac_macro_cache_dac_p()) else None)
            if (norm is None):
                return cons(
                    sym("err"),
                    ("unsafe --mod-cache directory: " + opt_v + " (must be a private mode-0700 non-symlink directory)")
                )
            else:
                ready = xac_macro_ensure_dir(head(norm), tail(norm), None)
                if stringp(ready):
                    return cons(sym("ok"), ready)
                else:
                    return cons(
                        sym("err"),
                        ("unsafe --mod-cache directory: " + opt_v + " (must be a private mode-0700 non-symlink directory)")
                    )
    else:
        ready = (xac_macro_try_roots(xac_mc_default_roots()) if al_truthy(xac_macro_cache_dac_p()) else None)
        if stringp(ready):
            return cons(sym("ok"), ready)
        else:
            return cons(sym("off"), None)

# Compute verified SHA-256 fingerprints for both compiler and CLI self-exe in ONE batched `/usr/bin/stat` call.
# Returns `(vec comp-rec self-fp)` where `comp-rec` is `#(comp-real comp-st comp-fp)` or nil.
# !caps: (!fs !exec !try)
def xac_mc_dual_fps(mc_dir: str, compiler: Any) -> list[Any]:
    cpath = (xac_realpath(compiler) if (stringp(compiler) and (al_len(compiler) > 0)) else None)
    spath = xac_mc_self_exe_path(None)
    cst = (xac_try_stat(cpath) if stringp(cpath) else None)
    sst = (xac_try_stat(spath) if stringp(spath) else None)
    c_big = (al_bool((head(cst) > 262144)) if al_truthy(xac_stat_regular_p(cst)) else None)
    s_big = (al_bool((head(sst) > 262144)) if al_truthy(xac_stat_regular_p(sst)) else None)
    fps = (xac_macro_stat_fps([cpath, spath]) if (al_truthy(c_big) and al_truthy(s_big)) else (xac_macro_stat_fps([cpath]) if al_truthy(c_big) else (xac_macro_stat_fps([spath]) if al_truthy(s_big) else None)))
    csfp = (head(fps) if (al_truthy(c_big) and pairp(fps)) else None)
    ssfp = (head(tail(fps)) if (al_truthy(c_big) and al_truthy(s_big) and pairp(fps) and pairp(tail(fps))) else (head(fps) if ((not al_truthy(c_big)) and al_truthy(s_big) and pairp(fps)) else None))
    cdig = (
        xac_macro_compiler_digest_fp(mc_dir, cpath, head(cst), csfp)
        if al_truthy(xac_stat_regular_p(cst))
        else None
    )
    sdig = (
        xac_macro_compiler_digest_fp(mc_dir, spath, head(sst), ssfp)
        if al_truthy(xac_stat_regular_p(sst))
        else None
    )
    crec = (
        [cpath, cst, cdig]
        if (stringp(cdig) and al_num_eq(al_len(cdig), 64) and al_equal(cst, xac_try_stat(cpath)))
        else None
    )
    sfp = (
        sdig
        if (stringp(sdig) and al_num_eq(al_len(sdig), 64) and al_equal(sst, xac_try_stat(spath)))
        else None
    )
    return [crec, sfp]

# Compute a verified compiler binary SHA-256 fingerprint cached inside `mc-dir`, failing closed (nil) on any error.
# !caps: (!fs !exec !try)
def xac_mc_comp_fp(mc_dir: str, compiler: Any) -> Any:
    if (not (stringp(compiler) and (al_len(compiler) > 0))):
        return None
    else:
        path = xac_realpath(compiler)
        st = (xac_try_stat(path) if stringp(path) else None)
        dig = (
            xac_macro_compiler_digest(mc_dir, path, head(st))
            if al_truthy(xac_stat_regular_p(st))
            else None
        )
        if (stringp(dig) and al_num_eq(al_len(dig), 64) and al_equal(st, xac_try_stat(path))):
            return dig
        else:
            return None

# Resolve the running CLI binary path via `/proc/self/exe` (zero `!io`, Linux) or `argv0` fallback (macOS).
# local
# !caps: (!fs-ro !try)
def xac_mc_self_exe_path(argv0: Any) -> Any:
    out = sys_readlink("/proc/self/exe")
    if (stringp(out) and (al_len(out) > 1) and al_truthy(xac_abs_path_p(out))):
        return out
    elif (stringp(argv0) and (al_len(argv0) > 0)):
        return xac_realpath(argv0)
    else:
        return None

# Compute the verified SHA-256 fingerprint of the running `alien` CLI driver binary, failing closed (nil) on error.
# !caps: (!fs !exec !try)
def xac_mc_self_fp(mc_dir: str) -> Any:
    return xac_mc_comp_fp(mc_dir, xac_mc_self_exe_path(None))

# Build a Layer-1 `--mod-cache` metadata context keyed on the CLI self-exe digest, propagating unsafe explicit dir errors.
# local
# !caps: (!fs !exec !try)
def xac_mc_meta_context(opts: XacOpts) -> XacTagged[Any]:
    dr = xac_mc_resolve_dir_checked(opts)
    if al_eq(head(dr), sym("err")):
        return dr
    elif (not al_eq(head(dr), sym("ok"))):
        return cons(sym("off"), None)
    else:
        dir = tail(dr)
        sfp = xac_mc_self_fp(dir)
        if stringp(sfp):
            return cons(sym("ok"), cons(dir, sfp))
        else:
            return cons(sym("off"), None)

# Collect `--mod-cache` artifact filenames (`.mc1`, `.mc2`, `.mc3`) for bounded pruning.
# local
def xac_mc_prune_files(names: XacStrlist, acc: XacStrlist) -> XacStrlist:
    if (names is None):
        return acc
    else:
        nm = head(names)
        n = al_len(nm)
        ok = al_or(
            (
                (
                    (
                        xac_macro_hex64_loop(al_sub(nm, 4, 68), 0)
                        if al_truthy(xac_str_ends_with_p(nm, ".mc1"))
                        else None
                    )
                    if al_truthy(xac_starts_with_p(nm, "mod_"))
                    else None
                )
                if al_num_eq(n, 72)
                else None
            ),
            lambda: al_or(
                (
                    (
                        (
                            xac_macro_hex64_loop(al_sub(nm, 3, 67), 0)
                            if al_truthy(xac_str_ends_with_p(nm, ".mc2"))
                            else None
                        )
                        if al_truthy(xac_starts_with_p(nm, "pf_"))
                        else None
                    )
                    if al_num_eq(n, 71)
                    else None
                ),
                lambda: (
                    (
                        (
                            xac_macro_hex64_loop(al_sub(nm, 4, 68), 0)
                            if al_truthy(xac_str_ends_with_p(nm, ".mc3"))
                            else None
                        )
                        if al_truthy(xac_starts_with_p(nm, "art_"))
                        else None
                    )
                    if al_num_eq(n, 72)
                    else None
                )
            )
        )
        return xac_mc_prune_files(tail(names), (cons(nm, acc) if al_truthy(ok) else acc))

# Unlink excess `--mod-cache` files beyond the per-directory cap, never removing `keep`.
# local
# !caps: !fs
def xac_mc_prune_loop(dir: str, files: XacStrlist, keep: str, excess: int) -> Any:
    if ((files is None) or (excess <= 0)):
        return None
    else:
        p = xac_path_join(dir, head(files))
        rm = (0 if al_equal(p, keep) else (1 if al_truthy(sys_unlink(p)) else 0))
        return xac_mc_prune_loop(dir, tail(files), keep, al_wrap((excess - rm)))

# Best-effort bounded pruning of `--mod-cache` entries (cap 1024 entries) after publication.
# !caps: (!fs !try)
def xac_mc_prune_dir(dir: str, keep: str) -> Any:
    xa_try(
        (lambda : (
            lambda names:
                (
                    lambda files:
                        (
                            lambda n:
                                (xac_mc_prune_loop(dir, files, keep, al_wrap((n - 1024))) if (n > 1024) else None)
                        )(al_len(files))
                )(xac_mc_prune_files(names, None))
        )(sys_readdir(dir)))
    )
    return None

# Verify that every element of `xs` is a string.
# local
def xac_mc_str_list_p(xs: Any) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and stringp(head(xs))):
        return xac_mc_str_list_p(tail(xs))
    else:
        return None

# Convert a list of strings into a `xac-StrSet` map.
# local
def xac_mc_strs_to_set(xs: XacStrlist, acc: XacStrset) -> XacStrset:
    if (xs is None):
        return acc
    else:
        return xac_mc_strs_to_set(tail(xs), map_put(acc, head(xs), True))

# Read and verify a private mode-0600 `ALNMC1` per-module metadata entry bound to `key`; returns vec or nil.
# local
# !caps: (!fs-ro !try)
def xac_mc_read_meta(path: str, key: str) -> Any:
    st = xac_try_lstat(path)
    if (not (al_truthy(st) and al_num_eq(nth(2, st), 33152) and (head(st) <= 4194304))):
        return None
    else:
        r = xa_try((lambda : read_file(path)))
        if (not (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1)))):
            return None
        else:
            raw = al_at(r, 1)
            n = al_len(raw)
            if ((n < 74) or
                (not al_equal(al_sub(raw, 0, 7), "ALNMC1\n")) or
                (not al_num_eq(al_at(raw, 71), 10))):
                return None
            else:
                csum = al_sub(raw, 7, 71)
                payload = al_sub(raw, 72, n)
                want = xac_macro_digest(("ALNMC1-SUM\n" + key + "\n" + payload))
                if (not al_equal(want, csum)):
                    return None
                else:
                    pr = try_parse_lisp(payload)
                    if (not (al_eq(al_at(pr, 0), sym("ok")) and pairp(al_at(pr, 1)) and (tail(al_at(pr, 1)) is None))):
                        return None
                    else:
                        rec = head(al_at(pr, 1))
                        if (pairp(rec) and
                            pairp(tail(rec)) and
                            pairp(tail(tail(rec))) and
                            (tail(tail(tail(rec))) is None) and
                            al_truthy(xac_mc_str_list_p(head(rec))) and
                            al_truthy(xac_mc_str_list_p(head(tail(rec))))):
                            return [xac_mc_strs_to_set(head(rec), {}), head(tail(rec)), al_bool((not (nth(2, rec) is None)))]
                        else:
                            return None

# Atomically write a key-bound mode-0600 `ALNMC1` metadata entry via random UUID temp + `sys-rename` + pruning.
# local
# !caps: (!fs !try)
def xac_mc_write_meta(dir: str, path: str, key: str, inlines: XacStrset, imps: XacStrlist, single_p: bool) -> Any:
    id = xac_read_proc_uuid()
    if (id is None):
        return None
    else:
        payload = format_sexp([map_keys(inlines), imps, (True if al_truthy(single_p) else None)])
        csum = xac_macro_digest(("ALNMC1-SUM\n" + key + "\n" + payload))
        body = ("ALNMC1\n" + csum + "\n" + payload)
        tmp = xac_path_join(dir, (".tmp." + id + ".mc1"))
        wr = xa_try((lambda : (sys_rename(tmp, path) if al_truthy(bytes_write_file(body, tmp, 384)) else None)))
        if (al_eq(al_at(wr, 0), sym("ok")) and al_truthy(al_at(wr, 1))):
            return xac_mc_prune_dir(dir, path)
        else:
            xa_try((lambda : sys_unlink(tmp)))
            return None

# Scan imports for one file, serving from `--mod-cache` when `mc-ctx` is active and valid.
# local
# !caps: (!fs !try)
def xac_mc_scan_file_imports(mc_ctx: Any, path: str, txt: str) -> XacResult[Any]:
    if (mc_ctx is None):
        return xac_scan_file_imports(path, txt)
    else:
        key = xac_macro_digest(("ALNMC1-META\n" + tail(mc_ctx) + "\n" + str(al_len(txt)) + "\n" + txt))
        cpath = xac_path_join(head(mc_ctx), ("mod_" + key + ".mc1"))
        hit = xac_mc_read_meta(cpath, key)
        if (not (hit is None)):
            return cons(True, hit)
        else:
            res = xac_scan_file_imports(path, txt)
            if al_truthy(head(res)):
                info = tail(res)
                xac_mc_write_meta(head(mc_ctx), cpath, key, al_at(info, 0), al_at(info, 1), al_at(info, 2))
                return res
            else:
                return res

# Scan an Alien source file for inline module names, external imports, and single-module flag using the zero-AST fast scanner,
# falling back to full `xac-parse-lisp` on malformed syntax, nested modules, or `|...|` heads.
def xac_scan_file_imports(path: str, txt: str) -> XacResult[Any]:
    fr = xac_fast_scan_imports(txt)
    if al_eq(al_at(fr, 0), sym("ok")):
        return cons(True, [al_at(fr, 1), al_at(fr, 2), al_at(fr, 3), None])
    elif al_eq(al_at(fr, 0), sym("err")):
        return cons(None, al_at(fr, 1))
    else:
        return xac_let_ok_with(
            e(cons(None, ("parse error in " + path + ": " + e))),
            forms(xac_parse_lisp(txt))(),
            xac_let_ok(
                info(xac_scan_ast_mods_imports(forms))(),
                cons(
                    True,
                    [
                        al_at(info, 0),
                        al_at(info, 1),
                        (
                            pairp(forms) and
                            (
                                al_bool((tail(forms) is None)) and
                                (pairp(head(forms)) and al_eq(head(head(forms)), sym("module")))
                            )
                        ),
                        forms
                    ]
                )
            )
        )

# Resolve dependencies in topological order using pre-validated search roots, retaining parsed forms for Tier 1.
# local
# !caps: (!fs !exec !try)
def xac_resolve_dfs_prepped(stack: list[Any], visiting: XacStrset, active: XacStrlist, visited: XacStrset, cnt: int, ordered_rev: list[Any], entry_dir: str, lib_dir: Any, entry_r: XacTagged[Any], lib_r: XacTagged[Any], mc_ctx: Any) -> XacResult[Any]:
    if (stack is None):
        return cons(True, reverse(ordered_rev))
    else:
        fr = head(stack)
        rem = tail(stack)
        tag = head(fr)
        mname = nth(1, fr)
        if al_eq(tag, sym("finish")):
            return xac_resolve_dfs_prepped(rem, map_del(visiting, mname), tail(active), map_put(visited, mname, True), cnt, cons(nth(2, fr), ordered_rev), entry_dir, lib_dir, entry_r, lib_r, mc_ctx)
        else:
            depth = nth(2, fr)
            if (mname in visited):
                return xac_resolve_dfs_prepped(rem, visiting, active, visited, cnt, ordered_rev, entry_dir, lib_dir, entry_r, lib_r, mc_ctx)
            elif (mname in visiting):
                return cons(
                    None,
                    ("Module error: circular import detected: " + xac_format_cycle_loop(active, mname, [mname]))
                )
            elif (depth > 64):
                return cons(None, "Module error: import recursion depth exceeds limit (64)")
            elif (cnt >= 256):
                return cons(None, "Module error: resolved module count exceeds limit (256)")
            else:
                return xac_let_err_with(
                    e(cons(None, e)),
                    (mpath(xac_find_mod_file_prepped(mname, entry_r, lib_r, entry_dir, lib_dir)))(),
                    xac_let_ok_with(
                        e(cons(None, ("Module error: " + e))),
                        mtxt(xac_try_read_file(mpath))(),
                        xac_let_ok(
                            (info(xac_mc_scan_file_imports(mc_ctx, mpath, mtxt)))(),
                            (
                                lambda inlines, imps:
                                    (cons(None, ("Module error: file " + mpath + " must declare (module " + mname + " ...)")) if (not (mname in inlines)) else (cons(None, ("Module error: circular import detected: " + mname + " -> " + mname)) if al_truthy(xac_str_list_contains_p(imps, mname)) else (
                                        lambda ext_imps:
                                            (
                                                lambda part:
                                                    (
                                                        lambda st1:
                                                            (
                                                                lambda st2:
                                                                    xac_resolve_dfs_prepped(st2, map_put(visiting, mname, True), cons(mname, active), visited, al_wrap((cnt + 1)), ordered_rev, entry_dir, lib_dir, entry_r, lib_r, mc_ctx)
                                                            )(xac_push_visit_frames(reverse(ext_imps), al_wrap((depth + 1)), st1))
                                                    )(cons([sym("finish"), mname, part], rem))
                                            )([cons(mpath, mtxt), mname, ext_imps, al_at(info, 2), al_vec_get_or(info, 3, None)])
                                    )(xac_filter_ext_imports_loop(imps, inlines, None))))
                            )(al_at(info, 0), al_at(info, 1))
                        )
                    )
                )

# Resolve dependencies in topological order, retaining each file's name, imports and single-module flag for Tier 1.
# !caps: (!fs !exec !try)
def xac_resolve_dfs_loop(stack: list[Any], visiting: XacStrset, active: XacStrlist, visited: XacStrset, cnt: int, ordered_rev: list[Any], entry_dir: str, lib_dir: Any, mc_ctx: Any) -> XacResult[Any]:
    return xac_resolve_dfs_prepped(stack, visiting, active, visited, cnt, ordered_rev, entry_dir, lib_dir, xac_prep_mod_root(entry_dir), xac_prep_mod_root(lib_dir), mc_ctx)

# Tail-recursively check whether output (with precomputed sys-stat tuple out-st) aliases any resolved module path.
# !caps: (!fs-ro !exec !try)
def xac_module_output_alias_loop(output, out_st, modules):
    if (modules is None):
        return None
    else:
        return al_or(
            xac_output_alias_st_p(output, out_st, head(head(modules))),
            lambda: xac_module_output_alias_loop(output, out_st, tail(modules))
        )

# Check whether a build output path aliases any resolved imported module file.
# !caps: (!fs-ro !exec !try)
def xac_module_output_alias_p(output: Any, modules: list[XacStrpair]) -> bool:
    if ((output is None) or (modules is None)):
        return None
    else:
        out_st = xac_try_stat(output)
        if (out_st is None):
            return None
        else:
            return xac_module_output_alias_loop(output, out_st, modules)

# Project resolved records back to source pairs for bundling and output-alias checks.
# local
def xac_dep_source_pairs(parts: list[Any], acc: list[XacStrpair]) -> list[XacStrpair]:
    if (parts is None):
        return reverse(acc)
    else:
        return xac_dep_source_pairs(tail(parts), cons(al_at(head(parts), 0), acc))

# Resolve transitive imports with optional precomputed `--mod-cache` metadata context `pre-mc` (`'probe` to probe).
# local
# !caps: (!fs !exec !try)
def xac_resolve_entry_deps_info_mc(opts: XacOpts, entry_path: str, lib_ok: bool, pre_mc: Any) -> XacTagged[Any]:
    lib_err = (None if al_truthy(lib_ok) else xac_validate_lib_dir(opts))
    if (not (lib_err is None)):
        return cons(sym("err"), lib_err)
    else:
        mc_res = (xac_mc_meta_context(opts) if al_eq(pre_mc, sym("probe")) else pre_mc)
        if al_eq(head(mc_res), sym("err")):
            return mc_res
        else:
            return xac_let_ok_with(
                e(cons(sym("err"), e)),
                src(xac_try_read_file(entry_path))(),
                (
                    lambda mc_ctx:
                        (
                            cons(sym("direct"), cons(entry_path, src))
                            if (not al_truthy(xac_src_may_have_import_code_p(src)))
                            else xac_let_ok_with(
                                e(cons(sym("err"), e)),
                                (info(xac_mc_scan_file_imports(mc_ctx, entry_path, src)))(),
                                (
                                    lambda inlines:
                                        (
                                            lambda imps:
                                                (
                                                    lambda ext_imps:
                                                        (
                                                            cons(sym("direct"), cons(entry_path, src))
                                                            if (ext_imps is None)
                                                            else (
                                                                lambda entry_dir:
                                                                    (
                                                                        lambda lib_dir:
                                                                            (
                                                                                lambda entry_r:
                                                                                    (
                                                                                        lambda lib_r:
                                                                                            (
                                                                                                lambda init_st:
                                                                                                    xac_let_ok_with(
                                                                                                        e(cons(sym("err"), e)),
                                                                                                        (mods(xac_resolve_dfs_prepped(init_st, {}, None, {}, 0, None, entry_dir, lib_dir, entry_r, lib_r, mc_ctx)))(),
                                                                                                        (
                                                                                                            lambda pairs:
                                                                                                                (
                                                                                                                    cons(sym("err"), "output aliases an imported source")
                                                                                                                    if (al_truthy(xac_module_output_alias_p(opts.get("bin"), pairs)) or
                                                                                                                        al_truthy(xac_module_output_alias_p(opts.get("out-obj"), pairs)) or
                                                                                                                        al_truthy(xac_module_output_alias_p(opts.get("link-exe"), pairs)) or
                                                                                                                        al_truthy(xac_module_output_alias_p(opts.get("link-shared"), pairs)) or
                                                                                                                        al_truthy(xac_module_output_alias_p(opts.get("link-staticlib"), pairs)) or
                                                                                                                        al_truthy(xac_module_output_alias_p(opts.get("emit-header"), pairs)) or
                                                                                                                        al_truthy(xac_module_output_alias_p(opts.get("emit-modulemap"), pairs)) or
                                                                                                                        ((al_truthy(opts.get("expand-macros")) or
                                                                                                                                al_truthy(opts.get("emit-air")) or
                                                                                                                                al_truthy(opts.get("emit-air-l"))) and
                                                                                                                            al_truthy(xac_module_output_alias_p(opts.get("lean-out"), pairs))))
                                                                                                                    else cons(
                                                                                                                        sym("mods"),
                                                                                                                        append(mods, [[cons(entry_path, src), None, None, None, al_vec_get_or(info, 3, None)]])
                                                                                                                    )
                                                                                                                )
                                                                                                        )(xac_dep_source_pairs(mods, None))
                                                                                                    )
                                                                                            )(xac_push_visit_frames(reverse(ext_imps), 1, None))
                                                                                    )(xac_prep_mod_root(lib_dir))
                                                                            )(xac_prep_mod_root(entry_dir))
                                                                    )(opts.get("lib-dir"))
                                                            )(xac_dirname(entry_path))
                                                        )
                                                )(xac_filter_ext_imports_loop(imps, inlines, None))
                                        )(al_at(info, 1))
                                )(al_at(info, 0))
                            )
                        )
                )((tail(mc_res) if al_eq(head(mc_res), sym("ok")) else None))
            )

# Resolve transitive imports and retain their metadata for macro expansion, with the entry record last.
# local
# !caps: (!fs !exec !try)
def xac_resolve_entry_deps_info(opts: XacOpts, entry_path: str, lib_ok: bool) -> XacTagged[Any]:
    return xac_resolve_entry_deps_info_mc(opts, entry_path, lib_ok, sym("probe"))

# Return the original source pairs to callers that do not need Tier 1 dependency metadata.
# local
# !caps: (!fs !exec !try)
def xac_resolve_entry_deps_ex(opts: XacOpts, entry_path: str, lib_ok: bool) -> XacTagged[Any]:
    r = xac_resolve_entry_deps_info(opts, entry_path, lib_ok)
    if al_eq(head(r), sym("mods")):
        return cons(sym("mods"), xac_dep_source_pairs(tail(r), None))
    else:
        return r

# Resolve transitive external imports for an entry file, guarding --lib-dir and output aliasing.
# !caps: (!fs !exec !try)
def xac_resolve_entry_deps(opts: XacOpts, entry_path: str) -> XacTagged[Any]:
    return xac_resolve_entry_deps_ex(opts, entry_path, None)

# Concatenate ordered (path . source) module pairs with trailing newlines into a single bundle string,
# stripping any byte-0 `#!` shebang from each file (replacing with LF so line 2 cannot become a shebang).
def xac_concat_pair_contents_loop(pairs: list[XacStrpair], acc: XacStrlist) -> str:
    if (pairs is None):
        return bytes_concat(reverse(acc))
    else:
        raw = tail(head(pairs))
        n = al_len(raw)
        sb = xac_skip_shebang(raw, n)
        txt = (("\n" + al_sub(raw, sb, n)) if (sb > 0) else raw)
        tn = al_len(txt)
        acc1 = cons(txt, acc)
        acc2 = (acc1 if ((tn > 0) and al_num_eq(al_at(txt, -1), 10)) else cons("\n", acc1))
        return xac_concat_pair_contents_loop(tail(pairs), acc2)

# Check raw bundle parts so macro-free builds never resolve or hash a compiler for the cache.
# local
def xac_macro_pairs_p(pairs: list[XacStrpair]) -> bool:
    return (
        al_or(xac_may_have_defmacro_p(tail(head(pairs))), lambda: xac_macro_pairs_p(tail(pairs)))
        if al_truthy(pairs)
        else None
    )

# Extract the lowercased declared name from a bare symbol or generic `(name ...)` header, or nil if invalid.
# local
def xac_macro_hdr_name(hdr: Any) -> Any:
    s = (head(hdr) if pairp(hdr) else hdr)
    if (symbolp(s) and (not (s is None))):
        return string_downcase(str(s))
    else:
        return None

# Record a lowercased ambient top-level name unless it is missing or collides with reserved `__mg_` gensyms.
# local
def xac_macro_add_name(nm: Any, names: XacStrset) -> Any:
    if (stringp(nm) and (al_len(nm) > 0) and (not al_truthy(xac_starts_with_p(nm, "__mg_")))):
        return map_put(names, nm, True)
    else:
        return None

# Record conservative `<struct>-<sym>` and `<struct>-with-<sym>` names for every symbol in a struct's field specs.
# local
def xac_macro_add_struct_fields(sname: str, stk: list[Any], names: XacStrset) -> Any:
    if (stk is None):
        return names
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xac_macro_add_struct_fields(sname, rem, names)
        elif symbolp(x):
            fn = string_downcase(str(x))
            a = xac_macro_add_name((sname + "-" + fn), names)
            b = (xac_macro_add_name((sname + "-with-" + fn), a) if al_truthy(a) else None)
            if al_truthy(b):
                return xac_macro_add_struct_fields(sname, rem, b)
            else:
                return None
        elif pairp(x):
            return xac_macro_add_struct_fields(sname, cons(head(x), cons(tail(x), rem)), names)
        else:
            return xac_macro_add_struct_fields(sname, rem, names)

# Record `<variant>-<field>` accessor names for a top-level `data` variant's field list.
# local
def xac_macro_add_data_fields(vname: str, fields: Any, names: XacStrset) -> Any:
    if (fields is None):
        return names
    elif (not pairp(fields)):
        return None
    else:
        fl = head(fields)
        fs = (head(fl) if pairp(fl) else fl)
        n1 = (
            xac_macro_add_name((vname + "-" + string_downcase(str(fs))), names)
            if (symbolp(fs) and (not (fs is None)))
            else names
        )
        if al_truthy(n1):
            return xac_macro_add_data_fields(vname, tail(fields), n1)
        else:
            return None

# Record constructor, predicate, field-accessor, and nullary variant names for every variant of a top-level `data` form.
# local
def xac_macro_add_data_vars_ex(vars: Any, names: XacStrset, nulls: XacStrset) -> Any:
    if (vars is None):
        return cons(names, nulls)
    elif (not pairp(vars)):
        return None
    else:
        v = head(vars)
        vs = (head(v) if pairp(v) else v)
        vn = (string_downcase(str(vs)) if (symbolp(vs) and (not (vs is None))) else None)
        n1 = (xac_macro_add_name(vn, names) if al_truthy(vn) else None)
        n2 = (xac_macro_add_name((vn + "-p"), n1) if al_truthy(n1) else None)
        n3 = (xac_macro_add_data_fields(vn, tail(v), n2) if (al_truthy(n2) and pairp(v)) else n2)
        is_nullary = (symbolp(v) or (pairp(v) and al_bool((tail(v) is None))))
        nu1 = (
            map_put(nulls, vn, True)
            if (al_truthy(n3) and al_truthy(is_nullary) and al_truthy(vn))
            else nulls
        )
        if al_truthy(n3):
            return xac_macro_add_data_vars_ex(tail(vars), n3, nu1)
        else:
            return None

# Record method names declared by a top-level `trait` form.
# local
def xac_macro_add_trait_methods(ms: Any, names: XacStrset) -> Any:
    if (ms is None):
        return names
    elif (not pairp(ms)):
        return None
    else:
        m = head(ms)
        mn = (
            string_downcase(str(head(m)))
            if (pairp(m) and symbolp(head(m)) and (not (head(m) is None)))
            else None
        )
        n1 = (xac_macro_add_name(mn, names) if al_truthy(mn) else None)
        if al_truthy(n1):
            return xac_macro_add_trait_methods(tail(ms), n1)
        else:
            return None

# Collect top-level `(vec all-names type-names nullary-variants)` outside `(module ...)` blocks; return nil on
# top-level `defmacro`, `progn`, bare expressions, or malformed forms.
# local
def xac_macro_ambient_forms(forms: Any, names: XacStrset, typs: XacStrset, nulls: XacStrset) -> Any:
    if (forms is None):
        return [names, typs, nulls]
    elif (not pairp(forms)):
        return None
    else:
        f = head(forms)
        if ((not pairp(f)) or
            (not symbolp(head(f))) or
            (head(f) is None) or
            (xac_proper_list_len_loop(f, 0) < 2)):
            return None
        else:
            hn = string_downcase(str(head(f)))
            st = ([names, typs, nulls] if (al_equal(hn, "module") or
                al_equal(hn, "import") or
                al_equal(hn, "export") or
                al_equal(hn, "impl") or
                al_equal(hn, "export-c")) else ((
                lambda n1:
                    ([n1, typs, nulls] if al_truthy(n1) else None)
            )(xac_macro_add_name(xac_macro_hdr_name(head(tail(f))), names)) if (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local") or
                al_equal(hn, "defvar") or
                al_equal(hn, "extern-c")) else ((
                lambda tn:
                    (
                        lambda n1:
                            ([n1, map_put(typs, tn, True), nulls] if al_truthy(n1) else None)
                    )((xac_macro_add_name(tn, names) if al_truthy(tn) else None))
            )(xac_macro_hdr_name(head(tail(f)))) if al_equal(hn, "type") else ((
                lambda sn:
                    (
                        lambda a:
                            (
                                lambda b:
                                    (
                                        lambda c:
                                            (
                                                lambda d:
                                                    ([d, map_put(typs, sn, True), nulls] if al_truthy(d) else None)
                                            )((xac_macro_add_struct_fields(sn, tail(tail(f)), c) if al_truthy(c) else None))
                                    )((xac_macro_add_name((sn + "-p"), b) if al_truthy(b) else None))
                            )((xac_macro_add_name(("make-" + sn), a) if al_truthy(a) else None))
                    )((xac_macro_add_name(sn, names) if al_truthy(sn) else None))
            )(xac_macro_hdr_name(head(tail(f)))) if (al_equal(hn, "struct") or al_equal(hn, "defstruct")) else ((
                lambda dn:
                    (
                        lambda a:
                            (
                                lambda b:
                                    (
                                        lambda pr:
                                            ([head(pr), map_put(typs, dn, True), tail(pr)] if al_truthy(pr) else None)
                                    )((xac_macro_add_data_vars_ex(tail(tail(f)), b, nulls) if al_truthy(b) else None))
                            )((xac_macro_add_name((dn + "-p"), a) if al_truthy(a) else None))
                    )((xac_macro_add_name(dn, names) if al_truthy(dn) else None))
            )(xac_macro_hdr_name(head(tail(f)))) if al_equal(hn, "data") else ((
                lambda tn:
                    (
                        lambda a:
                            (
                                lambda b:
                                    ([b, typs, nulls] if al_truthy(b) else None)
                            )((xac_macro_add_trait_methods(tail(tail(f)), a) if al_truthy(a) else None))
                    )((xac_macro_add_name(tn, names) if al_truthy(tn) else None))
            )(xac_macro_hdr_name(head(tail(f)))) if al_equal(hn, "trait") else None))))))
            if al_truthy(st):
                return xac_macro_ambient_forms(tail(forms), al_at(st, 0), al_at(st, 1), al_at(st, 2))
            else:
                return None

# Scan all non-single-module bundle parts (entry file and multi-form files) for ambient top-level names;
# return `(vec amb-all amb-types amb-nullaries)` or nil if any part is unparseable or holds a top-level macro/progn/expr.
# local
def xac_macro_ambient_scope(parts: list[Any], names: XacStrset, typs: XacStrset, nulls: XacStrset) -> Any:
    if (parts is None):
        return [names, typs, nulls]
    else:
        part = head(parts)
        if al_truthy(al_at(part, 3)):
            return xac_macro_ambient_scope(tail(parts), names, typs, nulls)
        else:
            cached = al_vec_get_or(part, 4, None)
            r = (cons(True, cached) if (not (cached is None)) else xac_parse_lisp(tail(al_at(part, 0))))
            if al_truthy(head(r)):
                st = xac_macro_ambient_forms(tail(r), names, typs, nulls)
                if al_truthy(st):
                    return xac_macro_ambient_scope(tail(parts), al_at(st, 0), al_at(st, 1), al_at(st, 2))
                else:
                    return None
            else:
                return None

# Push vector elements onto an iterative AST worklist.
# local
def xac_macro_push_vec(v: Any, i: int, n: int, stk: list[Any]) -> list[Any]:
    if (i >= n):
        return stk
    else:
        return xac_macro_push_vec(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), stk))

# Collect all lowercased symbol names appearing anywhere in an AST worklist.
# local
def xac_mac_all_syms(stk: list[Any], out: XacStrlist) -> XacStrlist:
    if (stk is None):
        return out
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            return xac_mac_all_syms(rem, cons(string_downcase(str(x)), out))
        elif pairp(x):
            return xac_mac_all_syms(cons(head(x), cons(tail(x), rem)), out)
        elif vecp(x):
            return xac_mac_all_syms(xac_macro_push_vec(x, 0, al_len(x), rem), out)
        else:
            return xac_mac_all_syms(rem, out)

# Add one parameter or binder name (ignoring `&rest`) into a lexical-shadowing set.
# local
def xac_mac_bind_one(p: Any, lex: XacStrset) -> XacStrset:
    s = (head(p) if pairp(p) else p)
    if (symbolp(s) and (not (s is None))):
        sn = string_downcase(str(s))
        if al_equal(sn, "&rest"):
            return lex
        else:
            return map_put(lex, sn, True)
    else:
        return lex

# Add all parameter names from a proper or dotted parameter list into a lexical-shadowing set.
# local
def xac_mac_bind_ps(ps: Any, lex: XacStrset) -> XacStrset:
    if (ps is None):
        return lex
    elif pairp(ps):
        return xac_mac_bind_ps(tail(ps), xac_mac_bind_one(head(ps), lex))
    else:
        return xac_mac_bind_one(ps, lex)

# Push proper or dotted list elements paired with lexical set `lex` onto the eval-symbol worklist.
# local
def xac_mac_push_lex(xs: Any, lex: XacStrset, stk: list[Any]) -> list[Any]:
    if (xs is None):
        return stk
    elif pairp(xs):
        return xac_mac_push_lex(tail(xs), lex, cons(cons(head(xs), lex), stk))
    else:
        return cons(cons(xs, lex), stk)

# Push all elements (including dotted tail) onto a plain AST worklist.
# local
def xac_mac_push_any(xs: Any, stk: list[Any]) -> list[Any]:
    if (xs is None):
        return stk
    elif pairp(xs):
        return xac_mac_push_any(tail(xs), cons(head(xs), stk))
    else:
        return cons(xs, stk)

# Push vector elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack.
# local
def xac_mac_push_qq_vec(v: Any, i: int, n: int, d: int, stk: list[Any]) -> list[Any]:
    if (i >= n):
        return stk
    else:
        return xac_mac_push_qq_vec(v, al_wrap((i + 1)), n, d, cons(cons(al_vec_ref(v, i), d), stk))

# Push list elements paired with quasiquote depth `d` onto the quasiquote unquote-scanner stack.
# local
def xac_mac_push_qq_list(xs: Any, d: int, stk: list[Any]) -> list[Any]:
    if (xs is None):
        return stk
    elif pairp(xs):
        return xac_mac_push_qq_list(tail(xs), d, cons(cons(head(xs), d), stk))
    else:
        return cons(cons(xs, d), stk)

# Walk a quasiquote template (including `#(...)` vectors) and enqueue only depth-0 `unquote`/`unquote-splicing` expressions.
# local
def xac_mac_push_qq_unq(stk: list[Any], lex: XacStrset, out: list[Any]) -> list[Any]:
    if (stk is None):
        return out
    else:
        it = head(stk)
        rem = tail(stk)
        e = head(it)
        d = tail(it)
        if vecp(e):
            return xac_mac_push_qq_unq(xac_mac_push_qq_vec(e, 0, al_len(e), d, rem), lex, out)
        elif (not pairp(e)):
            return xac_mac_push_qq_unq(rem, lex, out)
        else:
            hd = head(e)
            tl = tail(e)
            if (symbolp(hd) and al_equal(string_downcase(str(hd)), "__xa_vec_lit")):
                return xac_mac_push_qq_unq(xac_mac_push_qq_list(tl, d, rem), lex, out)
            elif (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "unquote") or
                    al_equal(string_downcase(str(hd)), "unquote-splicing")) and
                pairp(tl) and
                (tail(tl) is None)):
                if al_num_eq(d, 0):
                    return xac_mac_push_qq_unq(rem, lex, cons(cons(head(tl), lex), out))
                else:
                    return xac_mac_push_qq_unq(cons(cons(head(tl), al_wrap((d - 1))), rem), lex, out)
            elif (symbolp(hd) and
                al_equal(string_downcase(str(hd)), "quasiquote") and
                pairp(tl) and
                (tail(tl) is None)):
                return xac_mac_push_qq_unq(cons(cons(head(tl), al_wrap((d + 1))), rem), lex, out)
            else:
                return xac_mac_push_qq_unq(cons(cons(hd, d), cons(cons(tl, d), rem)), lex, out)

# Collect pattern-bound variable names (excluding `_`) from a `match`/`recv-match` pattern.
# local
def xac_mac_pat_lex(stk: list[Any], lex: XacStrset) -> XacStrset:
    if (stk is None):
        return lex
    else:
        p = head(stk)
        rem = tail(stk)
        if ((p is None) or al_eq(p, True) or numberp(p) or f64p(p) or stringp(p)):
            return xac_mac_pat_lex(rem, lex)
        elif symbolp(p):
            sn = string_downcase(str(p))
            if al_equal(sn, "_"):
                return xac_mac_pat_lex(rem, lex)
            else:
                return xac_mac_pat_lex(rem, map_put(lex, sn, True))
        elif pairp(p):
            if (symbolp(head(p)) and
                (al_equal(string_downcase(str(head(p))), "quote") or
                    al_equal(string_downcase(str(head(p))), "__xa_vec_lit"))):
                return xac_mac_pat_lex(rem, lex)
            else:
                return xac_mac_pat_lex(xac_mac_push_any(tail(p), rem), lex)
        else:
            return xac_mac_pat_lex(rem, lex)

# Shadowing set of one `match` clause pattern (bare top-level `else` binds nothing).
# local
def xac_mac_clause_pat_lex(pat: Any, lex: XacStrset) -> XacStrset:
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return lex
    else:
        return xac_mac_pat_lex([pat], lex)

# Enqueue constructor heads appearing inside `match` patterns so top-level/module ADTs are tracked.
# local
def xac_mac_push_pat_ctors(pstk: list[Any], lex: XacStrset, stk: list[Any]) -> list[Any]:
    if (pstk is None):
        return stk
    else:
        p = head(pstk)
        rem = tail(pstk)
        if (not pairp(p)):
            return xac_mac_push_pat_ctors(rem, lex, stk)
        else:
            hd = head(p)
            if (not symbolp(hd)):
                return xac_mac_push_pat_ctors(rem, lex, stk)
            else:
                hn = string_downcase(str(hd))
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xac_mac_push_pat_ctors(rem, lex, stk)
                elif (al_equal(hn, "or") or
                    al_equal(hn, "cons") or
                    al_equal(hn, "list") or
                    al_equal(hn, "vec") or
                    al_equal(hn, "and") or
                    al_equal(hn, "as")):
                    return xac_mac_push_pat_ctors(xac_mac_push_any(tail(p), rem), lex, stk)
                else:
                    return xac_mac_push_pat_ctors(xac_mac_push_any(tail(p), rem), lex, cons(cons(hd, lex), stk))

# Enqueue `let`/`let*`/`par-let` binding RHSs and typed-binder type annotations, returning `(vec stk blex out)`.
# local
def xac_mac_scan_let_bnds(bnds: Any, lex: XacStrset, blex: XacStrset, is_st: bool, stk: list[Any], out: XacStrlist) -> Any:
    if (not pairp(bnds)):
        return [stk, blex, out]
    else:
        b = head(bnds)
        if (pairp(b) and pairp(tail(b)) and (tail(tail(b)) is None)):
            lhs = head(b)
            s1 = cons(cons(head(tail(b)), (blex if al_truthy(is_st) else lex)), stk)
            nb = xac_mac_bind_one(lhs, blex)
            out1 = (xac_mac_all_syms([tail(lhs)], out) if (pairp(lhs) and pairp(tail(lhs))) else out)
            return xac_mac_scan_let_bnds(tail(bnds), lex, nb, is_st, s1, out1)
        else:
            nb = xac_mac_bind_one((head(b) if pairp(b) else b), blex)
            return xac_mac_scan_let_bnds(tail(bnds), lex, nb, is_st, stk, out)

# Enqueue parameter type annotations and refinement predicates of a `def*` or `lambda` parameter list.
# local
def xac_mac_scan_param_meta(ps: Any, lex: XacStrset, stk: list[Any], out: XacStrlist) -> tuple[list[Any], XacStrlist]:
    if (not pairp(ps)):
        return cons(stk, out)
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p))):
            out1 = xac_mac_all_syms([head(tail(p))], out)
            stk1 = (cons(cons(nth(2, p), lex), stk) if pairp(tail(tail(p))) else stk)
            return xac_mac_scan_param_meta(tail(ps), lex, stk1, out1)
        else:
            return xac_mac_scan_param_meta(tail(ps), lex, stk, out)

# Enqueue `case` clause bodies (skipping datum keys) for free-symbol scanning.
# local
def xac_mac_scan_case_cls(cls: Any, lex: XacStrset, stk: list[Any]) -> list[Any]:
    if (not pairp(cls)):
        return stk
    else:
        cl = head(cls)
        if pairp(cl):
            return xac_mac_scan_case_cls(tail(cls), lex, xac_mac_push_lex(tail(cl), lex, stk))
        else:
            return xac_mac_scan_case_cls(tail(cls), lex, stk)

# Enqueue `match`/`recv-match` pattern constructors, `:after` timeouts, and arm bodies with pattern vars shadowed.
# local
def xac_mac_scan_match_cls(cls: Any, isrecv: bool, lex: XacStrset, stk: list[Any]) -> list[Any]:
    if (not pairp(cls)):
        return stk
    else:
        cl = head(cls)
        if (not pairp(cl)):
            return xac_mac_scan_match_cls(tail(cls), isrecv, lex, stk)
        else:
            pat = head(cl)
            crem = tail(cl)
            if (al_truthy(isrecv) and
                pairp(pat) and
                symbolp(head(pat)) and
                al_equal(string_downcase(str(head(pat))), ":after") and
                pairp(tail(pat))):
                return xac_mac_scan_match_cls(tail(cls), isrecv, lex, cons(cons(head(tail(pat)), lex), xac_mac_push_lex(crem, lex, stk)))
            else:
                nlex = xac_mac_clause_pat_lex(pat, lex)
                stk1 = xac_mac_push_pat_ctors([pat], lex, xac_mac_push_lex(crem, nlex, stk))
                return xac_mac_scan_match_cls(tail(cls), isrecv, lex, stk1)

# Collect free symbols referenced in evaluated positions (respecting quotes, quasiquotes, `let`, `lambda`, `match`, `case`).
# local
def xac_mac_scan_eval_syms(stk: list[Any], out: XacStrlist) -> XacStrlist:
    if (stk is None):
        return out
    else:
        it = head(stk)
        rem = tail(stk)
        e = head(it)
        lex = tail(it)
        if symbolp(e):
            sn = string_downcase(str(e))
            if (sn in lex):
                return xac_mac_scan_eval_syms(rem, out)
            else:
                return xac_mac_scan_eval_syms(rem, cons(sn, out))
        elif (not pairp(e)):
            return xac_mac_scan_eval_syms(rem, out)
        elif (not symbolp(head(e))):
            return xac_mac_scan_eval_syms(xac_mac_push_lex(e, lex, rem), out)
        else:
            hd = head(e)
            args = tail(e)
            hn = string_downcase(str(head(e)))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xac_mac_scan_eval_syms(rem, out)
            elif (al_equal(hn, "quasiquote") and pairp(args) and (tail(args) is None)):
                return xac_mac_scan_eval_syms(xac_mac_push_qq_unq([cons(head(args), 0)], lex, rem), out)
            elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and pairp(args)):
                pr = xac_mac_scan_let_bnds(head(args), lex, lex, al_equal(hn, "let*"), rem, out)
                return xac_mac_scan_eval_syms(xac_mac_push_lex(tail(args), al_at(pr, 1), al_at(pr, 0)), al_at(pr, 2))
            elif ((al_equal(hn, "mv-let") or al_equal(hn, "bind")) and pairp(args) and pairp(tail(args))):
                nlex = xac_mac_bind_ps(head(args), lex)
                return xac_mac_scan_eval_syms(cons(cons(head(tail(args)), lex), xac_mac_push_lex(tail(tail(args)), nlex, rem)), out)
            elif (al_equal(hn, "lambda") and pairp(args)):
                nlex = xac_mac_bind_ps(head(args), lex)
                pm = xac_mac_scan_param_meta(head(args), nlex, rem, out)
                aft0 = tail(args)
                has_ret = (
                    (pairp(tail(aft0)) if al_truthy(xac_arrow_sym_p(head(aft0))) else None)
                    if pairp(aft0)
                    else None
                )
                out1 = (xac_mac_all_syms([head(tail(aft0))], tail(pm)) if al_truthy(has_ret) else tail(pm))
                stk1 = (
                    cons(cons(head(tail(head(tail(aft0)))), map_put(nlex, "result", True)), head(pm))
                    if (al_truthy(has_ret) and pairp(head(tail(aft0))) and pairp(tail(head(tail(aft0)))))
                    else head(pm)
                )
                aft1 = (tail(tail(aft0)) if al_truthy(has_ret) else aft0)
                body = xac_skip_cap_spec(aft1)
                return xac_mac_scan_eval_syms(xac_mac_push_lex(body, nlex, stk1), out1)
            elif (al_equal(hn, "case") and pairp(args)):
                return xac_mac_scan_eval_syms(cons(cons(head(args), lex), xac_mac_scan_case_cls(tail(args), lex, rem)), out)
            elif (al_equal(hn, "match") and pairp(args)):
                return xac_mac_scan_eval_syms(cons(cons(head(args), lex), xac_mac_scan_match_cls(tail(args), None, lex, rem)), out)
            elif al_equal(hn, "recv-match"):
                return xac_mac_scan_eval_syms(xac_mac_scan_match_cls(args, True, lex, rem), out)
            else:
                return xac_mac_scan_eval_syms(cons(cons(hd, lex), xac_mac_push_lex(args, lex, rem)), out)

# Add lowercased symbols from an `(export ...)` or `:only (...)` list into an `xac-StrSet`.
# local
def xac_mac_add_sym_list(xs: Any, acc: XacStrset) -> XacStrset:
    if (not pairp(xs)):
        return acc
    else:
        s = head(xs)
        return xac_mac_add_sym_list(tail(xs), (map_put(acc, string_downcase(str(s)), True) if (symbolp(s) and (not (s is None))) else acc))

# Collect all names defined inside one module body (used for local def sets and `(export *)` resolution).
# local
def xac_mac_mod_def_set(body: Any, defs: XacStrset, typs: XacStrset) -> tuple[XacStrset, XacStrset]:
    if (not pairp(body)):
        return cons(defs, typs)
    else:
        f = head(body)
        if ((not pairp(f)) or (not symbolp(head(f))) or (not pairp(tail(f)))):
            return xac_mac_mod_def_set(tail(body), defs, typs)
        else:
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local") or
                al_equal(hn, "defmacro")):
                nm = xac_macro_hdr_name(head(tail(f)))
                return xac_mac_mod_def_set(tail(body), (map_put(defs, nm, True) if al_truthy(nm) else defs), typs)
            elif al_equal(hn, "type"):
                tn = xac_macro_hdr_name(head(tail(f)))
                return xac_mac_mod_def_set(tail(body), (map_put(defs, tn, True) if al_truthy(tn) else defs), (map_put(typs, tn, True) if al_truthy(tn) else typs))
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                sn = xac_macro_hdr_name(head(tail(f)))
                d1 = (
                    map_put(map_put(map_put(defs, sn, True), ("make-" + sn), True), (sn + "-p"), True)
                    if al_truthy(sn)
                    else defs
                )
                d2 = (al_or(xac_macro_add_struct_fields(sn, tail(tail(f)), d1), lambda: d1) if al_truthy(sn) else d1)
                return xac_mac_mod_def_set(tail(body), d2, (map_put(typs, sn, True) if al_truthy(sn) else typs))
            elif al_equal(hn, "data"):
                dn = xac_macro_hdr_name(head(tail(f)))
                d1 = (map_put(map_put(defs, dn, True), (dn + "-p"), True) if al_truthy(dn) else defs)
                pr = (xac_macro_add_data_vars_ex(tail(tail(f)), d1, {}) if al_truthy(dn) else None)
                d2 = (head(pr) if al_truthy(pr) else d1)
                return xac_mac_mod_def_set(tail(body), d2, (map_put(typs, dn, True) if al_truthy(dn) else typs))
            elif al_equal(hn, "trait"):
                tn = xac_macro_hdr_name(head(tail(f)))
                d1 = (map_put(defs, tn, True) if al_truthy(tn) else defs)
                d2 = (al_or(xac_macro_add_trait_methods(tail(tail(f)), d1), lambda: d1) if al_truthy(tn) else d1)
                return xac_mac_mod_def_set(tail(body), d2, typs)
            else:
                return xac_mac_mod_def_set(tail(body), defs, typs)

# Collect exported names of a dependency `(module dname ...)` form into an `xac-StrSet`.
# local
def xac_mac_mod_exports(body: Any, all_defs: XacStrset, exps: XacStrset) -> XacStrset:
    if (not pairp(body)):
        return exps
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "export")):
            syms = tail(f)
            if (pairp(syms) and symbolp(head(syms)) and al_equal(str(head(syms)), "*")):
                return all_defs
            else:
                return xac_mac_mod_exports(tail(body), all_defs, xac_mac_add_sym_list(syms, exps))
        else:
            return xac_mac_mod_exports(tail(body), all_defs, exps)

# Check whether an `(import mod ...)` clause is unqualified (no `:as`), returning `(cons t only-list-or-nil)` or `nil`.
# local
def xac_mac_unqual_imp_opts(opts: Any, only: Any) -> Any:
    if (opts is None):
        return cons(True, only)
    elif (not pairp(opts)):
        return None
    elif (not symbolp(head(opts))):
        return None
    else:
        k = string_downcase(str(head(opts)))
        if al_equal(k, ":as"):
            return None
        elif (al_equal(k, ":only") and pairp(tail(opts))):
            return xac_mac_unqual_imp_opts(tail(tail(opts)), head(tail(opts)))
        else:
            return None

# Put every key from `src` into `dst`.
# local
def xac_mac_union_set(ks: XacStrlist, dst: XacStrset) -> XacStrset:
    if (ks is None):
        return dst
    else:
        return xac_mac_union_set(tail(ks), map_put(dst, head(ks), True))

# Index struct generated accessors/updaters into `vmap` pointing to the defining `struct` form.
# local
def xac_mac_put_struct_vmap(sname: str, stk: list[Any], f: Any, vmap: dict[str, Any]) -> dict[str, Any]:
    if (stk is None):
        return vmap
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xac_mac_put_struct_vmap(sname, rem, f, vmap)
        elif symbolp(x):
            fn = string_downcase(str(x))
            return xac_mac_put_struct_vmap(sname, rem, f, map_put(map_put(vmap, (sname + "-" + fn), f), (sname + "-with-" + fn), f))
        elif pairp(x):
            return xac_mac_put_struct_vmap(sname, cons(head(x), cons(tail(x), rem)), f, vmap)
        else:
            return xac_mac_put_struct_vmap(sname, rem, f, vmap)

# Index data variant constructors/predicates into `vmap` pointing to the defining `data` form.
# local
def xac_mac_put_data_vmap(vars: Any, f: Any, vmap: dict[str, Any]) -> dict[str, Any]:
    if (not pairp(vars)):
        return vmap
    else:
        v = head(vars)
        vs = (head(v) if pairp(v) else v)
        v1 = (
            (lambda vn: map_put(map_put(vmap, vn, f), (vn + "-p"), f))(string_downcase(str(vs)))
            if (symbolp(vs) and (not (vs is None)))
            else vmap
        )
        return xac_mac_put_data_vmap(tail(vars), f, v1)

# Index target module macros, local+imported defs, pure helper value map, and type map in one body pass.
# local
def xac_mac_index_target(body: Any, dep_exps: dict[str, XacStrset], macs: list[Any], mset: XacStrset, defs: XacStrset, vmap: dict[str, Any], tmap: dict[str, Any]) -> Any:
    if (not pairp(body)):
        return [reverse(macs), mset, defs, vmap, tmap]
    else:
        f = head(body)
        if ((not pairp(f)) or (not symbolp(head(f))) or (not pairp(tail(f)))):
            return xac_mac_index_target(tail(body), dep_exps, macs, mset, defs, vmap, tmap)
        else:
            hn = string_downcase(str(head(f)))
            if al_equal(hn, "defmacro"):
                mn = xac_macro_hdr_name(head(tail(f)))
                return xac_mac_index_target(tail(body), dep_exps, cons(f, macs), (map_put(mset, mn, True) if al_truthy(mn) else mset), (map_put(defs, mn, True) if al_truthy(mn) else defs), vmap, tmap)
            elif al_equal(hn, "import"):
                dn = (string_downcase(str(head(tail(f)))) if symbolp(head(tail(f))) else None)
                uo = (xac_mac_unqual_imp_opts(tail(tail(f)), None) if al_truthy(dn) else None)
                defs1 = (defs if (uo is None) else (xac_mac_add_sym_list(tail(uo), defs) if (not (tail(uo) is None)) else (xac_mac_union_set(map_keys(dep_exps.get(dn)), defs) if (al_truthy(dn) and (dn in dep_exps)) else defs)))
                return xac_mac_index_target(tail(body), dep_exps, macs, mset, defs1, vmap, tmap)
            elif (al_equal(hn, "def") or
                al_equal(hn, "def-") or
                al_equal(hn, "defun") or
                al_equal(hn, "defun-local")):
                nm = xac_macro_hdr_name(head(tail(f)))
                return xac_mac_index_target(tail(body), dep_exps, macs, mset, (map_put(defs, nm, True) if al_truthy(nm) else defs), (map_put(vmap, nm, f) if (al_truthy(nm) and (xac_proper_list_len_loop(f, 0) >= 4)) else vmap), tmap)
            elif al_equal(hn, "type"):
                tn = xac_macro_hdr_name(head(tail(f)))
                return xac_mac_index_target(tail(body), dep_exps, macs, mset, (map_put(defs, tn, True) if al_truthy(tn) else defs), vmap, (map_put(tmap, tn, f) if al_truthy(tn) else tmap))
            elif (al_equal(hn, "struct") or al_equal(hn, "defstruct")):
                sn = xac_macro_hdr_name(head(tail(f)))
                d1 = (
                    map_put(map_put(map_put(defs, sn, True), ("make-" + sn), True), (sn + "-p"), True)
                    if al_truthy(sn)
                    else defs
                )
                d2 = (al_or(xac_macro_add_struct_fields(sn, tail(tail(f)), d1), lambda: d1) if al_truthy(sn) else d1)
                v1 = (
                    xac_mac_put_struct_vmap(sn, tail(tail(f)), f, map_put(map_put(vmap, ("make-" + sn), f), (sn + "-p"), f))
                    if al_truthy(sn)
                    else vmap
                )
                return xac_mac_index_target(tail(body), dep_exps, macs, mset, d2, v1, (map_put(tmap, sn, f) if al_truthy(sn) else tmap))
            elif al_equal(hn, "data"):
                dn = xac_macro_hdr_name(head(tail(f)))
                d1 = (map_put(map_put(defs, dn, True), (dn + "-p"), True) if al_truthy(dn) else defs)
                pr = (xac_macro_add_data_vars_ex(tail(tail(f)), d1, {}) if al_truthy(dn) else None)
                d2 = (head(pr) if al_truthy(pr) else d1)
                v1 = (
                    xac_mac_put_data_vmap(tail(tail(f)), f, map_put(vmap, (dn + "-p"), f))
                    if al_truthy(dn)
                    else vmap
                )
                return xac_mac_index_target(tail(body), dep_exps, macs, mset, d2, v1, (map_put(tmap, dn, f) if al_truthy(dn) else tmap))
            elif al_equal(hn, "trait"):
                tn = xac_macro_hdr_name(head(tail(f)))
                d1 = (map_put(defs, tn, True) if al_truthy(tn) else defs)
                d2 = (al_or(xac_macro_add_trait_methods(tail(tail(f)), d1), lambda: d1) if al_truthy(tn) else d1)
                return xac_mac_index_target(tail(body), dep_exps, macs, mset, d2, vmap, tmap)
            else:
                return xac_mac_index_target(tail(body), dep_exps, macs, mset, defs, vmap, tmap)

# Collect symbols from `all-s` that appear in `vmap` (ADT constructors) or `tmap` (local types).
# local
def xac_mac_filter_local_refs(all_s: XacStrlist, vmap: dict[str, Any], tmap: dict[str, Any], acc: XacStrlist) -> XacStrlist:
    if (all_s is None):
        return acc
    else:
        nm = head(all_s)
        if ((nm in tmap) or
            ((nm in vmap) and
                al_truthy((
                    lambda hf:
                        (pairp(hf) and (symbolp(head(hf)) and al_equal(string_downcase(str(head(hf))), "data")))
                )(vmap.get(nm))))):
            return xac_mac_filter_local_refs(tail(all_s), vmap, tmap, cons(nm, acc))
        else:
            return xac_mac_filter_local_refs(tail(all_s), vmap, tmap, acc)

# Test whether any symbol in `xs` is present in `sset`.
# local
def xac_mac_any_in_set_p(xs: XacStrlist, sset: XacStrset) -> bool:
    if (xs is None):
        return None
    elif (head(xs) in sset):
        return True
    else:
        return xac_mac_any_in_set_p(tail(xs), sset)

# Check whether any `defmacro` in `macs` is multi-wave (evaluates another module macro or mentions `defmacro`).
# local
def xac_mac_any_multi_wave_p(macs: list[Any], mset: XacStrset) -> bool:
    if (macs is None):
        return None
    else:
        mf = head(macs)
        if (xac_proper_list_len_loop(mf, 0) < 4):
            return True
        else:
            ps = nth(2, mf)
            body = tail(tail(tail(mf)))
            mlex = xac_mac_bind_ps(ps, {})
            esyms = xac_mac_scan_eval_syms(xac_mac_push_lex(body, mlex, None), None)
            all_s = xac_mac_all_syms([body], None)
            if (al_truthy(xac_mac_any_in_set_p(esyms, mset)) or
                al_truthy(xac_str_list_contains_p(all_s, "defmacro"))):
                return True
            else:
                return xac_mac_any_multi_wave_p(tail(macs), mset)

# Extract all compile-time referenced symbols (evaluated body, param/return types & refinements) of a module helper form.
# When `multi-wave` is true, include all symbols in the helper body so quoted Wave-2 code cannot bypass conflict checks.
# local
def xac_mac_helper_syms(hf: Any, vmap: dict[str, Any], tmap: dict[str, Any], multi_wave: bool) -> XacStrlist:
    hhd = string_downcase(str(head(hf)))
    if (al_equal(hhd, "struct") or
        al_equal(hhd, "defstruct") or
        al_equal(hhd, "data") or
        al_equal(hhd, "type")):
        return xac_mac_all_syms([tail(tail(hf))], None)
    elif ((al_equal(hhd, "def") or
            al_equal(hhd, "defun") or
            al_equal(hhd, "def-") or
            al_equal(hhd, "defun-local")) and
        (xac_proper_list_len_loop(hf, 0) >= 4)):
        ps = nth(2, hf)
        hlex = xac_mac_bind_ps(ps, {})
        pm = xac_mac_scan_param_meta(ps, hlex, None, None)
        rest0 = tail(tail(tail(hf)))
        has_ret = (
            (pairp(tail(rest0)) if al_truthy(xac_arrow_sym_p(head(rest0))) else None)
            if pairp(rest0)
            else None
        )
        out1 = (xac_mac_all_syms([head(tail(rest0))], tail(pm)) if al_truthy(has_ret) else tail(pm))
        stk1 = (
            cons(cons(head(tail(head(tail(rest0)))), map_put(hlex, "result", True)), head(pm))
            if (al_truthy(has_ret) and pairp(head(tail(rest0))) and pairp(tail(head(tail(rest0)))))
            else head(pm)
        )
        rest1 = (tail(tail(rest0)) if al_truthy(has_ret) else rest0)
        hbody = xac_skip_cap_spec(rest1)
        es = xac_mac_scan_eval_syms(xac_mac_push_lex(hbody, hlex, stk1), out1)
        all_b = xac_mac_all_syms([hbody], None)
        if al_truthy(multi_wave):
            return append(all_b, es)
        else:
            return xac_mac_filter_local_refs(all_b, vmap, tmap, es)
    else:
        return None

# Collect initial compile-time symbol roots from all `defmacro` bodies in `macs`.
# local
def xac_mac_macro_roots(macs: list[Any], vmap: dict[str, Any], tmap: dict[str, Any], multi_wave: bool, acc: XacStrlist) -> XacStrlist:
    if (macs is None):
        return acc
    else:
        mf = head(macs)
        if (xac_proper_list_len_loop(mf, 0) < 4):
            return xac_mac_macro_roots(tail(macs), vmap, tmap, multi_wave, xac_mac_all_syms([mf], acc))
        else:
            ps = nth(2, mf)
            body = tail(tail(tail(mf)))
            mlex = xac_mac_bind_ps(ps, {})
            esyms = xac_mac_scan_eval_syms(xac_mac_push_lex(body, mlex, None), None)
            all_s = xac_mac_all_syms([body], None)
            acc1 = (
                append(all_s, acc)
                if al_truthy(multi_wave)
                else xac_mac_filter_local_refs(all_s, vmap, tmap, append(esyms, acc))
            )
            return xac_mac_macro_roots(tail(macs), vmap, tmap, multi_wave, acc1)

# Follow reachable module-internal macro helpers and return true iff any genuinely free compile-time symbol hits
# `amb-all`; if a reachable helper calls another module macro (indirect multi-wave), restart conservatively.
# local
def xac_mac_reach_conflict_loop(todo: XacStrlist, macs: list[Any], mset: XacStrset, m_defs: XacStrset, vmap: dict[str, Any], tmap: dict[str, Any], amb_all: XacStrset, multi_wave: bool, seen: XacStrset) -> bool:
    if (todo is None):
        return None
    else:
        nm = head(todo)
        rem = tail(todo)
        if ((string_find(nm, "/", 0) >= 0) or (nm in seen)):
            return xac_mac_reach_conflict_loop(rem, macs, mset, m_defs, vmap, tmap, amb_all, multi_wave, seen)
        elif ((not al_truthy(multi_wave)) and (nm in mset)):
            return xac_mac_reach_conflict_loop(xac_mac_macro_roots(macs, vmap, tmap, True, None), macs, mset, m_defs, vmap, tmap, amb_all, True, {})
        elif (not (nm in m_defs)):
            if (nm in amb_all):
                return True
            else:
                return xac_mac_reach_conflict_loop(rem, macs, mset, m_defs, vmap, tmap, amb_all, multi_wave, map_put(seen, nm, True))
        else:
            s1 = map_put(seen, nm, True)
            t1 = (
                append(xac_mac_helper_syms(vmap.get(nm), vmap, tmap, multi_wave), rem)
                if (nm in vmap)
                else rem
            )
            t2 = (append(xac_mac_helper_syms(tmap.get(nm), vmap, tmap, multi_wave), t1) if (nm in tmap) else t1)
            return xac_mac_reach_conflict_loop(t2, macs, mset, m_defs, vmap, tmap, amb_all, multi_wave, s1)

# Check whether any `(struct ...)`/`(defstruct ...)` field spec in `body` references an ambient type not defined locally.
# local
def xac_mac_struct_type_conflict_p(body: Any, local_typs: XacStrset, amb_typs: XacStrset) -> bool:
    if (not pairp(body)):
        return None
    else:
        f = head(body)
        if (pairp(f) and
            symbolp(head(f)) and
            al_truthy((
                lambda hn:
                    (al_equal(hn, "struct") or al_equal(hn, "defstruct"))
            )(string_downcase(str(head(f))))) and
            pairp(tail(f))):
            syms = xac_mac_all_syms([tail(tail(f))], None)
            if al_truthy(xac_mac_any_outside_p(syms, local_typs, amb_typs)):
                return True
            else:
                return xac_mac_struct_type_conflict_p(tail(body), local_typs, amb_typs)
        else:
            return xac_mac_struct_type_conflict_p(tail(body), local_typs, amb_typs)

# Return true iff any symbol in `syms` is in `target` and NOT in `local`.
# local
def xac_mac_any_outside_p(syms: XacStrlist, local: XacStrset, target: XacStrset) -> bool:
    if (syms is None):
        return None
    else:
        s = head(syms)
        if ((s in target) and (not (s in local))):
            return True
        else:
            return xac_mac_any_outside_p(tail(syms), local, target)

# Check whether any `match`/`recv-match` pattern in `stk` mentions an ambient nullary ADT variant not defined in `m-defs`.
# local
def xac_mac_match_nullary_conflict_p(stk: list[Any], m_defs: XacStrset, amb_nulls: XacStrset) -> bool:
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if (not pairp(x)):
            return xac_mac_match_nullary_conflict_p(rem, m_defs, amb_nulls)
        else:
            hd = head(x)
            if (symbolp(hd) and
                al_truthy((lambda hn: (al_equal(hn, "match") or al_equal(hn, "recv-match")))(string_downcase(str(hd))))):
                cls = (
                    (tail(tail(x)) if pairp(tail(x)) else None)
                    if al_equal(string_downcase(str(hd)), "match")
                    else tail(x)
                )
                if al_truthy(xac_mac_match_cls_nullary_p(cls, m_defs, amb_nulls)):
                    return True
                else:
                    return xac_mac_match_nullary_conflict_p(xac_mac_push_any(tail(x), rem), m_defs, amb_nulls)
            else:
                return xac_mac_match_nullary_conflict_p(cons(hd, cons(tail(x), rem)), m_defs, amb_nulls)

# Check clause heads of one `match`/`recv-match` against `amb-nulls` (ignoring local defs).
# local
def xac_mac_match_cls_nullary_p(cls: Any, m_defs: XacStrset, amb_nulls: XacStrset) -> bool:
    if (not pairp(cls)):
        return None
    else:
        cl = head(cls)
        if (pairp(cl) and
            al_truthy(xac_mac_any_outside_p(xac_mac_all_syms([head(cl)], None), m_defs, amb_nulls))):
            return True
        else:
            return xac_mac_match_cls_nullary_p(tail(cls), m_defs, amb_nulls)

# Parse a single-module part once (reusing cached forms in slot 4 when present) into `#(mod-form typ-conflict-p dname exps)` or nil.
# local
def xac_mac_part_meta(src: str, cached_forms: Any, amb_typs: XacStrset) -> Any:
    r = (cons(True, cached_forms) if (not (cached_forms is None)) else xac_parse_lisp(src))
    forms = (tail(r) if al_truthy(head(r)) else None)
    m = (head(forms) if (pairp(forms) and (tail(forms) is None)) else None)
    if ((not pairp(m)) or
        (not symbolp(head(m))) or
        (not al_equal(string_downcase(str(head(m))), "module")) or
        (not pairp(tail(m))) or
        (not symbolp(head(tail(m))))):
        return None
    else:
        body = tail(tail(m))
        dt = xac_mac_mod_def_set(body, {}, {})
        tconf = (xac_mac_struct_type_conflict_p(body, tail(dt), amb_typs) if (al_len(amb_typs) > 0) else None)
        dname = string_downcase(str(head(tail(m))))
        exps = xac_mac_mod_exports(body, head(dt), {})
        return [m, tconf, dname, exps]

# Check whether target `part` (and its clean dependency closure `deps`) can observe any ambient top-level declaration in `amb`,
# reusing per-module parsed metadata in O(M) instead of re-parsing concatenated closures.
# local
def xac_macro_part_conflicts_p(part: Any, dep_exps: dict[str, XacStrset], amb: Any) -> bool:
    amb_all = al_at(amb, 0)
    amb_typs = al_at(amb, 1)
    amb_nulls = al_at(amb, 2)
    if al_num_eq(al_len(amb_all), 0):
        return None
    else:
        pm = xac_mac_part_meta(tail(al_at(part, 0)), al_vec_get_or(part, 4, None), amb_typs)
        if ((pm is None) or al_truthy(al_at(pm, 1))):
            return True
        else:
            body = tail(tail(al_at(pm, 0)))
            idx = xac_mac_index_target(body, dep_exps, None, {}, {}, {}, {})
            macs = al_at(idx, 0)
            mset = al_at(idx, 1)
            m_defs = al_at(idx, 2)
            vmap = al_at(idx, 3)
            tmap = al_at(idx, 4)
            return al_or(
                (xac_mac_match_nullary_conflict_p(body, m_defs, amb_nulls) if (al_len(amb_nulls) > 0) else None),
                lambda: (
                    lambda mw:
                        (
                            lambda roots:
                                xac_mac_reach_conflict_loop(roots, macs, mset, m_defs, vmap, tmap, amb_all, mw, {})
                        )(xac_mac_macro_roots(macs, vmap, tmap, mw, None))
                )(xac_mac_any_multi_wave_p(macs, mset))
            )

# Order a target's clean dependency closure and accumulate cached `dep-exps` (returning `'conflict` on any bypassed or type-conflicting dep).
# local
def xac_macro_deps_loop(pending: list[Any], clean_deps: dict[str, Any], conflict_deps: XacStrset, seen: XacStrset, acc: list[XacStrpair], dep_exps: dict[str, XacStrset], amb_typs: XacStrset, need_exps: bool) -> XacTagged[Any]:
    if (pending is None):
        return cons(sym("ok"), cons(reverse(acc), dep_exps))
    else:
        item = head(pending)
        rest = tail(pending)
        if pairp(item):
            return xac_macro_deps_loop(rest, clean_deps, conflict_deps, seen, cons(item, acc), dep_exps, amb_typs, need_exps)
        elif (item in seen):
            return xac_macro_deps_loop(rest, clean_deps, conflict_deps, seen, acc, dep_exps, amb_typs, need_exps)
        elif (item in conflict_deps):
            return cons(sym("conflict"), None)
        elif (item in clean_deps):
            dep = clean_deps.get(item)
            dm = (
                al_or(al_at(dep, 2), lambda: xac_mac_part_meta(tail(al_at(dep, 0)), al_at(dep, 3), amb_typs))
                if al_truthy(need_exps)
                else None
            )
            if (al_truthy(need_exps) and ((dm is None) or al_truthy(al_at(dm, 1)))):
                return cons(sym("conflict"), None)
            else:
                return xac_macro_deps_loop(append(al_at(dep, 1), cons(al_at(dep, 0), rest)), clean_deps, conflict_deps, map_put(seen, item, True), acc, (map_put(dep_exps, al_at(dm, 2), al_at(dm, 3)) if al_truthy(need_exps) else dep_exps), amb_typs, need_exps)
        else:
            return cons(sym("miss"), None)

# Build `(cons input dep-exps)` for a target module, `'conflict` on caller shadowing, or `nil` when closure is incomplete.
# local
def xac_macro_module_input_ex(part: Any, clean_deps: dict[str, Any], conflict_deps: XacStrset, amb: Any) -> Any:
    if al_truthy(al_at(part, 3)):
        imports = al_at(part, 2)
        pair = al_at(part, 0)
        need_exps = al_bool((al_len(al_at(amb, 0)) > 0))
        if (imports is None):
            return cons(tail(pair), {})
        else:
            deps = xac_macro_deps_loop(imports, clean_deps, conflict_deps, {}, None, {}, al_at(amb, 1), need_exps)
            if al_eq(head(deps), sym("ok")):
                return cons(xac_concat_pair_contents_loop(append(head(tail(deps)), [pair]), None), tail(tail(deps)))
            elif al_eq(head(deps), sym("conflict")):
                return sym("conflict")
            else:
                return None
    else:
        return None

# Only a single macro-free module with the target name can replace one source pair in the bundle.
# local
def xac_macro_module_output_p(out: str, name: str) -> bool:
    return (
        (
            lambda r:
                (
                    lambda forms:
                        (
                            lambda form:
                                (
                                    (
                                        pairp(form) and
                                        (
                                            al_bool((tail(forms) is None)) and
                                            (
                                                al_eq(head(form), sym("module")) and
                                                (
                                                    pairp(tail(form)) and
                                                    (
                                                        symbolp(head(tail(form))) and
                                                        (al_equal(str(head(tail(form))), name) and al_bool((xac_proper_list_len_loop(form, 0) >= 2)))
                                                    )
                                                )
                                            )
                                        )
                                    )
                                    if al_truthy(head(r))
                                    else None
                                )
                        )((head(forms) if pairp(forms) else None))
                )(tail(r))
        )(xac_parse_lisp(out))
        if (not al_truthy(xac_may_have_defmacro_p(out)))
        else None
    )

# Split leading `(import ...)`/`(export ...)` headers from body forms inside a module form.
# local
def xac_mpm_split_hdrs(xs: Any, hdrs: list[Any]) -> tuple[list[Any], Any]:
    if (pairp(xs) and
        pairp(head(xs)) and
        symbolp(head(head(xs))) and
        al_truthy((
            lambda h:
                (al_equal(h, "import") or al_equal(h, "export"))
        )(string_downcase(str(head(head(xs))))))):
        return xac_mpm_split_hdrs(tail(xs), cons(head(xs), hdrs))
    else:
        return cons(reverse(hdrs), xs)

# Collect lowercase names of top-level `(defmacro <name> ...)` forms in a module body.
# local
def xac_mpm_collect_macs(body: Any, acc: XacStrset) -> XacStrset:
    if (not pairp(body)):
        return acc
    else:
        f = head(body)
        return xac_mpm_collect_macs(tail(body), (
            map_put(acc, string_downcase(str(head(tail(f)))), True)
            if (pairp(f) and
                symbolp(head(f)) and
                al_equal(string_downcase(str(head(f))), "defmacro") and
                pairp(tail(f)) and
                symbolp(head(tail(f))) and
                (not (head(tail(f)) is None)))
            else acc
        ))

# True when an `(export ...)` symbol list contains `*` or any macro name in `mset`.
# local
def xac_mpm_exports_mac_syms_p(syms: Any, mset: XacStrset) -> bool:
    if (not pairp(syms)):
        return None
    elif (symbolp(head(syms)) and
        (not (head(syms) is None)) and
        al_truthy((lambda s: (al_equal(s, "*") or al_bool((s in mset))))(string_downcase(str(head(syms)))))):
        return True
    else:
        return xac_mpm_exports_mac_syms_p(tail(syms), mset)

# True when any `(export ...)` clause in `hdrs` exports `*` or a macro in `mset`.
# local
def xac_mpm_hdrs_export_mac_p(hdrs: list[Any], mset: XacStrset) -> bool:
    if (hdrs is None):
        return None
    elif (pairp(head(hdrs)) and
        symbolp(head(head(hdrs))) and
        al_equal(string_downcase(str(head(head(hdrs)))), "export") and
        al_truthy(xac_mpm_exports_mac_syms_p(tail(head(hdrs)), mset))):
        return True
    else:
        return xac_mpm_hdrs_export_mac_p(tail(hdrs), mset)

# Fast in-process check matching `xa-expand-module-private-macros-source`'s `NOT_PRIVATE_MODULE` rejection using optional cached forms.
# local
def xac_macro_not_private_forms_p(src: str, cached_forms: Any) -> bool:
    r = (cons(True, cached_forms) if (not (cached_forms is None)) else xac_parse_lisp(src))
    forms = tail(r)
    mf = (head(forms) if (al_truthy(head(r)) and pairp(forms) and (tail(forms) is None)) else None)
    if (pairp(mf) and
        symbolp(head(mf)) and
        al_equal(string_downcase(str(head(mf))), "module") and
        pairp(tail(mf)) and
        symbolp(head(tail(mf)))):
        sp = xac_mpm_split_hdrs(tail(tail(mf)), None)
        mset = xac_mpm_collect_macs(tail(sp), {})
        return (True if al_num_eq(al_len(mset), 0) else xac_mpm_hdrs_export_mac_p(head(sp), mset))
    else:
        return None

# Finalize one Tier-1 compiler run `(rc out err)`, publishing a valid `mod_` expansion or `skip_` marker.
# local
# !caps: (!fs !try)
def xac_macro_finish_mod_run(ctx: Any, src: str, name: str, entry: str, skip: str, r: Any) -> str:
    rc = nth(0, r)
    out = nth(1, r)
    if (al_num_eq(rc, 0) and al_truthy(xac_macro_module_output_p(out, name))):
        xac_macro_publish(ctx, entry, out)
        return out
    else:
        msg = (out + nth(2, r))
        if (al_num_eq(rc, 0) or
            (string_find(msg, "NOT_PRIVATE_MODULE:", 0) >= 0) or
            (string_find(msg, "Unknown exported function", 0) >= 0)):
            xac_macro_publish(ctx, skip, "skip")
        return src

# Spawn one Tier-1 expansion job asynchronously via `proc-spawn` into private staging files, or return nil to run sequentially.
# local
# !caps: (!fs !exec !try)
def xac_macro_spawn_par_job(compiler: str, job: list[Any]) -> Any:
    base = xac_tmp_base()
    in_sf = xac_alloc_staging_file(base, al_at(job, 2))
    out_sf = (xac_alloc_staging_file(base, "") if al_truthy(in_sf) else None)
    err_sf = (xac_alloc_staging_file(base, "") if al_truthy(out_sf) else None)
    if (err_sf is None):
        xac_cleanup_source_stage(out_sf)
        xac_cleanup_source_stage(in_sf)
        return None
    else:
        sr = xa_try(
            (lambda : proc_spawn(
                [
                    "/bin/sh",
                    "-c",
                    "exec \"$1\" --call xa-expand-module-private-macros-source --aln-file-arg \"$2\" --raw >\"$3\" 2>\"$4\"",
                    "_",
                    compiler,
                    tail(in_sf),
                    tail(out_sf),
                    tail(err_sf)
                ]
            ))
        )
        if al_eq(al_at(sr, 0), sym("ok")):
            return [al_at(sr, 1), in_sf, out_sf, err_sf, job]
        else:
            xac_cleanup_source_stage(err_sf)
            xac_cleanup_source_stage(out_sf)
            xac_cleanup_source_stage(in_sf)
            return None

# Spawn up to `lim` jobs from `jobs` concurrently; returns `(cons spawned-rev remaining-jobs)`.
# local
# !caps: (!fs !exec !try)
def xac_macro_spawn_batch(compiler: str, jobs: list[list[Any]], lim: int, acc: list[Any]) -> tuple[list[Any], list[list[Any]]]:
    if ((jobs is None) or (lim <= 0)):
        return cons(acc, jobs)
    else:
        sp = xac_macro_spawn_par_job(compiler, head(jobs))
        return xac_macro_spawn_batch(compiler, tail(jobs), al_wrap((lim - 1)), cons((cons(sym("par"), sp) if al_truthy(sp) else cons(sym("seq"), head(jobs))), acc))

# Wait for one spawned/fallback Tier-1 job, clean up staging files, and return `(cons idx expanded-src)`.
# local
# !caps: (!fs !exec !try)
def xac_macro_wait_one(runner: Any, ctx: Any, item: Any) -> tuple[int, str]:
    if al_eq(head(item), sym("seq")):
        job = tail(item)
        part = al_at(job, 1)
        src = tail(al_at(part, 0))
        r = xac_macro_run_snapshot(runner, "xa-expand-module-private-macros-source", al_at(job, 2))
        return cons(
            al_at(job, 0),
            xac_macro_finish_mod_run(ctx, src, al_at(part, 1), al_at(job, 3), al_at(job, 4), r)
        )
    else:
        sp = tail(item)
        h = al_at(sp, 0)
        in_sf = al_at(sp, 1)
        out_sf = al_at(sp, 2)
        err_sf = al_at(sp, 3)
        job = al_at(sp, 4)
        part = al_at(job, 1)
        src = tail(al_at(part, 0))
        wr = xa_try((lambda : proc_wait(h)))
        rc = (al_at(wr, 1) if al_eq(al_at(wr, 0), sym("ok")) else 1)
        ro = xa_try((lambda : read_file(tail(out_sf))))
        re = xa_try((lambda : read_file(tail(err_sf))))
        out = (al_at(ro, 1) if (al_eq(al_at(ro, 0), sym("ok")) and stringp(al_at(ro, 1))) else "")
        err = (al_at(re, 1) if (al_eq(al_at(re, 0), sym("ok")) and stringp(al_at(re, 1))) else "")
        xac_cleanup_source_stage(err_sf)
        xac_cleanup_source_stage(out_sf)
        xac_cleanup_source_stage(in_sf)
        return cons(
            al_at(job, 0),
            xac_macro_finish_mod_run(ctx, src, al_at(part, 1), al_at(job, 3), al_at(job, 4), [rc, out, err])
        )

# Run a wave of Tier-1 cache misses in parallel batches of up to 8 workers, returning `idx -> expanded-src` map.
# local
# !caps: (!fs !exec !try)
def xac_macro_run_wave(runner: Any, ctx: Any, jobs: list[list[Any]], res_m: dict[int, str]) -> dict[int, str]:
    if (jobs is None):
        return res_m
    elif ((tail(jobs) is None) or (not (head(runner) is None))):
        one = xac_macro_wait_one(runner, ctx, cons(sym("seq"), head(jobs)))
        return xac_macro_run_wave(runner, ctx, tail(jobs), map_put(res_m, head(one), tail(one)))
    else:
        sp = xac_macro_spawn_batch(tail(runner), jobs, 8, None)
        res2 = xac_macro_wait_batch(runner, ctx, reverse(head(sp)), res_m)
        return xac_macro_run_wave(runner, ctx, tail(sp), res2)

# Drain a spawned batch of Tier-1 jobs into `res-m`.
# local
# !caps: (!fs !exec !try)
def xac_macro_wait_batch(runner: Any, ctx: Any, items: list[Any], res_m: dict[int, str]) -> dict[int, str]:
    if (items is None):
        return res_m
    else:
        one = xac_macro_wait_one(runner, ctx, head(items))
        return xac_macro_wait_batch(runner, ctx, tail(items), map_put(res_m, head(one), tail(one)))

# True when every import name in `imps` is present in `done-set`.
# local
def xac_mac_all_in_set_p(imps: XacStrlist, done_set: XacStrset) -> bool:
    if (imps is None):
        return True
    elif (head(imps) in done_set):
        return xac_mac_all_in_set_p(tail(imps), done_set)
    else:
        return None

# Record a finished module `part` with final text `txt` into `(vec out-m clean-deps conflict-deps done-set)`.
# local
def xac_mac_record_done(idx: int, part: Any, txt: str, conflict: bool, amb_typs: XacStrset, out_m: dict[int, XacStrpair], clean_deps: dict[str, Any], conflict_deps: XacStrset, done_set: XacStrset) -> list[Any]:
    item = al_at(part, 0)
    next = (item if al_eq(txt, tail(item)) else cons(head(item), txt))
    mname = al_at(part, 1)
    cdeps = (
        map_put(conflict_deps, mname, True)
        if (al_truthy(conflict) and stringp(mname))
        else conflict_deps
    )
    dset = (map_put(done_set, mname, True) if stringp(mname) else done_set)
    clean = (
        (
            lambda dm:
                map_put(clean_deps, mname, [next, al_at(part, 2), dm, (al_vec_get_or(part, 4, None) if al_eq(txt, tail(item)) else None)])
        )((
                xac_mac_part_meta(tail(next), (al_vec_get_or(part, 4, None) if al_eq(txt, tail(item)) else None), amb_typs)
                if (al_len(amb_typs) > 0)
                else None
            ))
        if (al_truthy(al_at(part, 3)) and stringp(mname) and (xac_may_have_defmacro_p(tail(next)) is None))
        else clean_deps
    )
    return [map_put(out_m, idx, next), clean, cdeps, dset]

# Scan remaining indexed non-entry parts for one topological wave: handle hits/skips/conflicts in-process and collect misses into `jobs`.
# local
# !caps: (!fs !try)
def xac_mac_wave_step(ctx: Any, rem: list[tuple[int, Any]], amb: Any, out_m: dict[int, XacStrpair], clean_deps: dict[str, Any], conflict_deps: XacStrset, done_set: XacStrset, jobs: list[list[Any]], later: list[tuple[int, Any]]) -> list[Any]:
    if (rem is None):
        return [out_m, clean_deps, conflict_deps, done_set, reverse(jobs), reverse(later)]
    else:
        ip = head(rem)
        idx = head(ip)
        part = tail(ip)
        item = al_at(part, 0)
        src = tail(item)
        imps = al_at(part, 2)
        if (not al_truthy(xac_mac_all_in_set_p(imps, done_set))):
            return xac_mac_wave_step(ctx, tail(rem), amb, out_m, clean_deps, conflict_deps, done_set, jobs, cons(ip, later))
        else:
            has_mac = xac_may_have_defmacro_p(src)
            if (not al_truthy(has_mac)):
                st = xac_mac_record_done(idx, part, src, None, al_at(amb, 1), out_m, clean_deps, conflict_deps, done_set)
                return xac_mac_wave_step(ctx, tail(rem), amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), jobs, later)
            else:
                ires = xac_macro_module_input_ex(part, clean_deps, conflict_deps, amb)
                input = (head(ires) if pairp(ires) else None)
                conflict = (
                    True
                    if al_eq(ires, sym("conflict"))
                    else (xac_macro_part_conflicts_p(part, tail(ires), amb) if pairp(ires) else None)
                )
                if al_truthy(conflict):
                    st = xac_mac_record_done(idx, part, src, True, al_at(amb, 1), out_m, clean_deps, conflict_deps, done_set)
                    return xac_mac_wave_step(ctx, tail(rem), amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), jobs, later)
                else:
                    entry = (xac_macro_entry(ctx, "mod", xac_macro_key(ctx, "mod", input)) if al_truthy(input) else None)
                    hit = (xac_macro_read(entry) if al_truthy(entry) else None)
                    if stringp(hit):
                        st = xac_mac_record_done(idx, part, hit, None, al_at(amb, 1), out_m, clean_deps, conflict_deps, done_set)
                        return xac_mac_wave_step(ctx, tail(rem), amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), jobs, later)
                    else:
                        skip = xac_macro_entry(ctx, "skip", xac_macro_key(ctx, "skip", (input if al_truthy(input) else src)))
                        if al_equal(xac_macro_read(skip), "skip"):
                            st = xac_mac_record_done(idx, part, src, None, al_at(amb, 1), out_m, clean_deps, conflict_deps, done_set)
                            return xac_mac_wave_step(ctx, tail(rem), amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), jobs, later)
                        elif ((input is None) or al_truthy(xac_macro_not_private_forms_p(src, al_vec_get_or(part, 4, None)))):
                            xac_macro_publish(ctx, skip, "skip")
                            st = xac_mac_record_done(idx, part, src, None, al_at(amb, 1), out_m, clean_deps, conflict_deps, done_set)
                            return xac_mac_wave_step(ctx, tail(rem), amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), jobs, later)
                        else:
                            return xac_mac_wave_step(ctx, tail(rem), amb, out_m, clean_deps, conflict_deps, done_set, cons([idx, part, input, entry, skip], jobs), later)

# Commit completed parallel wave job outputs into `(vec out-m clean-deps conflict-deps done-set)`.
# local
def xac_mac_commit_wave(jobs: list[list[Any]], res_m: dict[int, str], amb_typs: XacStrset, out_m: dict[int, XacStrpair], clean_deps: dict[str, Any], conflict_deps: XacStrset, done_set: XacStrset) -> list[Any]:
    if (jobs is None):
        return [out_m, clean_deps, conflict_deps, done_set]
    else:
        job = head(jobs)
        idx = al_at(job, 0)
        part = al_at(job, 1)
        txt = al_map_get_or(res_m, idx, tail(al_at(part, 0)))
        st = xac_mac_record_done(idx, part, txt, None, amb_typs, out_m, clean_deps, conflict_deps, done_set)
        return xac_mac_commit_wave(tail(jobs), res_m, amb_typs, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3))

# Populate any remaining stalled wave items with their raw `(path . src)` pairs so `out-m` never has missing indices.
# local
def xac_mac_fill_raw(rem: list[tuple[int, Any]], out_m: dict[int, XacStrpair]) -> dict[int, XacStrpair]:
    if (rem is None):
        return out_m
    else:
        ip = head(rem)
        return xac_mac_fill_raw(tail(rem), map_put(out_m, head(ip), al_at(tail(ip), 0)))

# Execute Tier-1 private-macro pre-expansion in parallel topological waves while preserving exact bundle order.
# local
# !caps: (!fs !exec !try)
def xac_macro_modules_waves(runner: Any, ctx: Any, rem: list[tuple[int, Any]], amb: Any, out_m: dict[int, XacStrpair], clean_deps: dict[str, Any], conflict_deps: XacStrset, done_set: XacStrset) -> dict[int, XacStrpair]:
    if (rem is None):
        return out_m
    else:
        ws = xac_mac_wave_step(ctx, rem, amb, out_m, clean_deps, conflict_deps, done_set, None, None)
        jobs = al_at(ws, 4)
        later = al_at(ws, 5)
        if (jobs is None):
            if ((later is None) or al_num_eq(al_len(later), al_len(rem))):
                return xac_mac_fill_raw(later, al_at(ws, 0))
            else:
                return xac_macro_modules_waves(runner, ctx, later, amb, al_at(ws, 0), al_at(ws, 1), al_at(ws, 2), al_at(ws, 3))
        else:
            res_m = xac_macro_run_wave(runner, ctx, jobs, {})
            st = xac_mac_commit_wave(jobs, res_m, al_at(amb, 1), al_at(ws, 0), al_at(ws, 1), al_at(ws, 2), al_at(ws, 3))
            return xac_macro_modules_waves(runner, ctx, later, amb, al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3))

# Index non-entry parts as `(idx . part)` and return `(cons indexed-non-entry entry-pair)`.
# local
def xac_mac_index_non_entry(parts: list[Any], idx: int, acc: list[tuple[int, Any]]) -> tuple[list[tuple[int, Any]], XacStrpair]:
    if (tail(parts) is None):
        return cons(reverse(acc), al_at(head(parts), 0))
    else:
        return xac_mac_index_non_entry(tail(parts), al_wrap((idx + 1)), cons(cons(idx, head(parts)), acc))

# Rebuild ordered `(list xac-StrPair)` from `out-m` (`0..n-1`) plus trailing `entry-item`.
# local
def xac_mac_collect_ordered(idx: int, n: int, out_m: dict[int, XacStrpair], entry_item: XacStrpair, acc: list[XacStrpair]) -> list[XacStrpair]:
    if (idx >= n):
        return reverse(cons(entry_item, acc))
    else:
        return xac_mac_collect_ordered(al_wrap((idx + 1)), n, out_m, entry_item, cons(out_m.get(idx), acc))

# Preserve bundle order and index preceding macro-free modules, bypassing Tier 1 without publishing `skip_` when
# caller top-level names overlap free compile-time references of the target's macros or its type/pattern scopes.
# local
# !caps: (!fs !exec !try)
def xac_macro_modules_loop(runner: Any, ctx: Any, parts: list[Any], amb: Any) -> list[XacStrpair]:
    ix = xac_mac_index_non_entry(parts, 0, None)
    non_entry = head(ix)
    entry_item = tail(ix)
    out_m = xac_macro_modules_waves(runner, ctx, non_entry, amb, {}, {}, {}, {})
    return xac_mac_collect_ordered(0, al_len(non_entry), out_m, entry_item, None)

# Run Tier-1 private-macro pre-expansion over `resolved` bundle records and return `#(ctx mac-runner entry-txt work-src)`.
# local
# !caps: (!fs !exec !try)
def xac_finish_bundle_macros(opts: XacOpts, self_dir: str, runner: Any, pre_comp: Any, resolved: list[Any], pairs: list[XacStrpair]) -> list[Any]:
    mac_runner = (
        (
            runner
            if al_truthy(runner)
            else (
                lambda r:
                    (cons(None, tail(r)) if al_truthy(head(r)) else None)
            )(xac_resolve_compiler(opts, self_dir))
        )
        if (al_truthy(xac_macro_cache_enabled_p(opts)) and al_truthy(xac_macro_pairs_p(pairs)))
        else None
    )
    ctx = (xac_macro_context_with(opts, tail(mac_runner), pre_comp) if al_truthy(mac_runner) else None)
    amb = (xac_macro_ambient_scope(resolved, {}, {}, {}) if al_truthy(ctx) else None)
    parts = (xac_macro_modules_loop(mac_runner, ctx, resolved, amb) if al_truthy(amb) else pairs)
    src = xac_concat_pair_contents_loop(parts, None)
    entry_txt = tail(head(reverse(pairs)))
    return [ctx, mac_runner, entry_txt, src]

# Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
# `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))`), and `keep-direct-src`
# (when true, returns `('direct-fast . (entry-path . src))` for standalone files so callers avoid re-reading `entry-path`).
# local
# !caps: (!fs !exec !try)
def xac_prepare_bundle_src_opt(opts: XacOpts, entry_path: str, lib_ok: bool, self_dir: str, runner: Any, pre_mc: Any, pre_comp: Any, stage_p: bool, keep_direct_src: bool) -> XacTagged[Any]:
    dres = xac_resolve_entry_deps_info_mc(opts, entry_path, lib_ok, pre_mc)
    if al_eq(head(dres), sym("err")):
        return dres
    elif al_eq(head(dres), sym("direct")):
        if (not al_truthy(stage_p)):
            return cons(sym("direct-src"), tail(dres))
        elif al_truthy(keep_direct_src):
            return cons(sym("direct-fast"), tail(dres))
        else:
            return cons(sym("direct"), entry_path)
    else:
        resolved = tail(dres)
        pairs = xac_dep_source_pairs(resolved, None)
        if (not al_truthy(stage_p)):
            return cons(sym("raw"), [resolved, pairs, xac_concat_pair_contents_loop(pairs, None)])
        else:
            mv = xac_finish_bundle_macros(opts, self_dir, runner, pre_comp, resolved, pairs)
            return xac_let_ok_with(
                e(cons(sym("err"), e)),
                (stage(xac_stage_source(al_at(mv, 3))))(),
                cons(sym("bundled"), cons([stage, al_at(mv, 0), al_at(mv, 1), al_at(mv, 2)], tail(stage)))
            )

# Materialize imports with optional precomputed `--mod-cache` meta context `pre-mc`, precomputed compiler fingerprint `pre-comp`,
# and `stage-p` (when nil, defers Tier-1 macro expansion and returns `('raw . #(resolved pairs raw-src))` for zero-macro Layer-3 hits).
# local
# !caps: (!fs !exec !try)
def xac_prepare_bundle_src_ex(opts: XacOpts, entry_path: str, lib_ok: bool, self_dir: str, runner: Any, pre_mc: Any, pre_comp: Any, stage_p: bool) -> XacTagged[Any]:
    return xac_prepare_bundle_src_opt(opts, entry_path, lib_ok, self_dir, runner, pre_mc, pre_comp, stage_p, None)

# Materialize imports and carry one cache context through both expansion tiers. The bundle record is
# (vec stage ctx mac-runner entry-text): entry-text is the in-memory entry source the bundle ends with, so
# `--verify` can tell entry modules from library modules without re-reading the entry file.
# local
# !caps: (!fs !exec !try)
def xac_prepare_bundled_file_ex(opts: XacOpts, entry_path: str, lib_ok: bool, self_dir: str, runner: Any) -> XacTagged[Any]:
    return xac_prepare_bundle_src_ex(opts, entry_path, lib_ok, self_dir, runner, sym("probe"), None, True)

# Return a self-contained entry directly or snapshot resolved imports for source tooling.
# !caps: (!fs !exec !try)
def xac_prepare_bundled_file(opts: XacOpts, entry_path: str, self_dir: str) -> XacTagged[Any]:
    return xac_prepare_bundled_file_ex(opts, entry_path, None, self_dir, None)

# Release only the staging snapshot, not the cache context or any of its entries.
# !caps: (!fs !exec !try)
def xac_cleanup_bundle(bpair: Any) -> Any:
    if al_truthy(bpair):
        return xac_cleanup_source_stage(al_at(head(bpair), 0))
    else:
        return None

