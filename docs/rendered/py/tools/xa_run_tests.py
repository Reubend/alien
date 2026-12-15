# [Alien pure view (python) | 181 fns, 0 structs | 96 effectful]
# effects: sys-exec=1, spawn=1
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

import str as s

import cli as cli

import sh as sh

import testkit as tk

import xa_run_tests_lib as exp_manifest

# List of string tokens (argv, lines, file paths, tool names).
type XrtStrList = list[str]

# Fixed-arity command result triple #(rc stdout stderr).
type XrtCmdRes = tuple[int, str, str]

# Timed job execution result #(rc stdout stderr elapsed-ms).
type XrtJobRes = tuple[int, str, str, int]

# Immutable runner accounting state #(fails-rev skipped-rev skiplines-rev capture-p captured-rev).
type XrtState = tuple[XrtStrList, XrtStrList, XrtStrList, bool, XrtStrList]

# Tagged job specification #(kind label log-save payload).
type XrtJob = tuple[str, str, str, Any]

# Indexed actor-wave work item #(idx job).
type XrtIdxJob = tuple[int, XrtJob]

# Map from string keys to boolean membership flags.
type XrtStrSet = dict[str, bool]

# Map from worker actor PID to boolean live-monitor membership.
type XrtPidSet = dict[Pid, bool]

# Map from worker actor PID to its active indexed job item.
type XrtActiveMap = dict[Pid, XrtIdxJob]

# Map from 0-based submission index to settled timed job result.
type XrtResMap = dict[int, XrtJobRes]

# Immutable runner configuration map.
type XrtCfg = dict[str, Any]

# Convert a dynamic sh ExecRes vector into a statically checked #(rc stdout stderr) tuple.
def xrt_as_cmd_res(r: list[Any]) -> XrtCmdRes:
    return [al_at(r, 0), al_at(r, 1), al_at(r, 2)]

# Write non-empty text to stdout without adding a duplicate trailing newline.
# !caps: !io
def xrt_write_stdout(text: str):
    n = al_len(text)
    if al_num_eq(n, 0):
        return None
    elif al_num_eq(al_at(text, al_wrap((n - 1))), 10):
        return print(al_sub(text, 0, al_wrap((n - 1))))
    else:
        return print(text)

# Write non-empty text to stderr via print-err without adding a duplicate trailing newline.
# !caps: !io
def xrt_write_stderr(text: str):
    n = al_len(text)
    if al_num_eq(n, 0):
        return None
    elif al_num_eq(al_at(text, al_wrap((n - 1))), 10):
        return print_err(al_sub(text, 0, al_wrap((n - 1))))
    else:
        return print_err(text)

# Combine captured stdout and stderr strings without gluing adjacent lines when stdout lacks a trailing LF.
def xrt_combine_output(out: str, err: str) -> str:
    if al_num_eq(al_len(err), 0):
        return out
    elif al_num_eq(al_len(out), 0):
        return err
    elif al_num_eq(al_at(out, al_wrap((al_len(out) - 1))), 10):
        return (out + err)
    else:
        return (out + "\n" + err)

# Check whether a string contains no unsafe control bytes (CR, LF, NUL) or '..' path segments.
def xrt_safe_home_p(home):
    return (
        stringp(home) and
        (
            al_bool((al_len(home) > 0)) and
            (
                al_bool(al_num_eq(al_at(home, 0), 47)) and
                (
                    al_bool((bytes_find_byte(home, 0, 0) < 0)) and
                    (
                        al_bool((bytes_find_byte(home, 0, 10) < 0)) and
                        (
                            al_bool((bytes_find_byte(home, 0, 13) < 0)) and
                            (
                                al_bool((not al_truthy(s.ends_with(home, "/..")))) and
                                al_bool((not al_truthy(s.contains(home, "/../"))))
                            )
                        )
                    )
                )
            )
        )
    )

# Build the augmented PATH including rootless user tool directories.
def xrt_augment_path(home, base_path):
    base = (base_path if stringp(base_path) else "/usr/bin:/bin")
    if (not al_truthy(xrt_safe_home_p(home))):
        return base
    else:
        return s.join_nonempty(
            [
                (home + "/.local/bin"),
                (home + "/.local/lean4/bin"),
                (home + "/.elan/bin"),
                (home + "/.cargo/bin"),
                base
            ],
            ":"
        )

# Test whether dir looks like an Alien repository root containing compiler sources and CLI tool.
# !caps: !fs-ro
def xrt_repo_root_p(dir):
    return (
        (
            (
                sh.file_p(sh.path_join(dir, "tools/xa_cli.aln"))
                if al_truthy(sh.file_p(sh.path_join(dir, "src/xa_ir_asm.aln")))
                else None
            )
            if (al_len(dir) > 0)
            else None
        )
        if stringp(dir)
        else None
    )

# Walk upward from dir (bounded to 16 levels) to locate an enclosing Alien repository root, or nil.
# !caps: !fs-ro
def xrt_walk_up_repo(dir: str | None, depth: int) -> str | None:
    if ((dir is None) or (depth <= 0)):
        return None
    elif al_truthy(xrt_repo_root_p(dir)):
        return dir
    else:
        parent = sh.dirname(dir)
        if al_equal(parent, dir):
            return None
        else:
            return xrt_walk_up_repo(parent, al_wrap((depth - 1)))

# Scan colon-separated absolute PATH directories in order for an executable regular file matching name.
# !caps: !fs-ro
def xrt_which_in_dirs(name: str, dirs: XrtStrList) -> str | None:
    if (dirs is None):
        return None
    else:
        d = head(dirs)
        if (al_num_eq(al_len(d), 0) or (not al_num_eq(al_at(d, 0), 47))):
            return xrt_which_in_dirs(name, tail(dirs))
        else:
            p = sh.path_join(d, name)
            if (al_truthy(sh.file_p(p)) and al_truthy(sh.exec_p(p))):
                return p
            else:
                return xrt_which_in_dirs(name, tail(dirs))

# Locate a bare executable strictly along search-path in PATH precedence order with zero forks.
# !caps: !fs-ro
def xrt_which_in_path(name, search_path) -> str | None:
    if ((not stringp(name)) or
        al_num_eq(al_len(name), 0) or
        al_equal(name, ".") or
        al_equal(name, "..") or
        al_truthy(s.contains(name, "/"))):
        return None
    elif ((not stringp(search_path)) or al_num_eq(al_len(search_path), 0)):
        return None
    else:
        return xrt_which_in_dirs(name, s.split_char(search_path, ":"))

# Resolve the canonical path of the running executable via /proc/self/exe with PATH/slash-safe argv0 fallback.
# !caps: (!fs-ro !exec)
def xrt_self_exe(argv0: str, base_path: str) -> str:
    lnk = sys_readlink("/proc/self/exe")
    if (stringp(lnk) and
        (al_len(lnk) > 1) and
        al_num_eq(al_at(lnk, 0), 47) and
        al_truthy(sh.file_p(lnk))):
        return lnk
    elif ((al_len(argv0) > 0) and al_truthy(s.contains(argv0, "/"))):
        rp = sh.realpath(argv0)
        if (stringp(rp) and al_truthy(sh.file_p(rp))):
            return rp
        else:
            return ""
    elif (al_len(argv0) > 0):
        hit = xrt_which_in_path(argv0, base_path)
        if (not (hit is None)):
            return hit
        else:
            return ""
    else:
        return ""

# Detect the Alien repository root from ALIEN_REPO_ROOT, CWD, ALIEN_SCRIPT_PATH ancestors, executable ancestors, or CWD ancestors.
# !caps: !fs-ro
def xrt_detect_repo_root(env_repo: str | None, cur_dir: str, self_exe: str, env_script: str | None) -> str:
    d_sp = (sh.dirname(env_script) if ((not (env_script is None)) and (al_len(env_script) > 0)) else "")
    d1 = (sh.dirname(self_exe) if (al_len(self_exe) > 0) else "")
    if ((not (env_repo is None)) and (al_len(env_repo) > 0) and al_truthy(xrt_repo_root_p(env_repo))):
        return env_repo
    elif al_truthy(xrt_repo_root_p(cur_dir)):
        return cur_dir
    else:
        from_sp = (xrt_walk_up_repo(d_sp, 16) if (al_len(d_sp) > 0) else None)
        if (not (from_sp is None)):
            return from_sp
        else:
            from_exe = (xrt_walk_up_repo(d1, 16) if (al_len(d1) > 0) else None)
            if (not (from_exe is None)):
                return from_exe
            else:
                up = xrt_walk_up_repo(cur_dir, 16)
                if (not (up is None)):
                    return up
                else:
                    return cur_dir

# Test whether path is a non-symlink regular file with at least one read permission bit via sys-lstat.
# !caps: !fs-ro
def xrt_plain_reg_file_p(path):
    if ((not stringp(path)) or al_num_eq(al_len(path), 0)):
        return None
    else:
        st = sys_lstat(path)
        return (
            al_bool((not (st is None))) and
            (
                al_bool((not al_truthy(nth(3, st)))) and
                (
                    al_bool(al_num_eq((nth(2, st) & 61440), 32768)) and
                    al_bool((not al_num_eq((nth(2, st) & 292), 0)))
                )
            )
        )

# Filter sys-readdir entries (excluding hidden dotfiles) by prefix, suffix, exclusion, and regular-file status.
# !caps: !fs-ro
def xrt_filter_dir_files(abs_dir, rel_dir, entries, pfx, sfx, excl, acc):
    if (entries is None):
        return s.sort_strings(acc)
    else:
        nm = head(entries)
        if ((al_len(nm) > 0) and
            (not al_num_eq(al_at(nm, 0), 46)) and
            (al_num_eq(al_len(pfx), 0) or al_truthy(s.starts_with(nm, pfx))) and
            (al_num_eq(al_len(sfx), 0) or al_truthy(s.ends_with(nm, sfx))) and
            ((excl is None) or (not al_equal(nm, excl))) and
            al_truthy(sh.file_p(sh.path_join(abs_dir, nm)))):
            return xrt_filter_dir_files(abs_dir, rel_dir, tail(entries), pfx, sfx, excl, cons(sh.path_join(rel_dir, nm), acc))
        else:
            return xrt_filter_dir_files(abs_dir, rel_dir, tail(entries), pfx, sfx, excl, acc)

# List sorted repo-relative regular files under rel-dir matching optional prefix, suffix, and exclusion.
# !caps: !fs-ro
def xrt_list_matching_files(repo_root, rel_dir, pfx, sfx, excl):
    abs_dir = sh.path_join(repo_root, rel_dir)
    if (not al_truthy(sh.dir_p(abs_dir))):
        return None
    else:
        return xrt_filter_dir_files(abs_dir, rel_dir, sys_readdir(abs_dir), pfx, sfx, excl, None)

# Parse NUL-delimited /proc/self/environ into a map keeping only keys in want-set (zero forks).
# local
def xrt_parse_proc_env_loop(buf: str, pos: int, n: int, want: XrtStrSet, acc: dict[str, str]) -> dict[str, str]:
    if (pos >= n):
        return acc
    else:
        nul = bytes_find_byte(buf, pos, 0)
        end = (n if (nul < 0) else nul)
        eqp = bytes_find_byte(buf, pos, 61)
        if ((eqp > pos) and (eqp < end)):
            k = al_sub(buf, pos, eqp)
            if (k in want):
                return xrt_parse_proc_env_loop(buf, al_wrap((end + 1)), n, want, map_put(acc, k, al_sub(buf, al_wrap((eqp + 1)), end)))
            else:
                return xrt_parse_proc_env_loop(buf, al_wrap((end + 1)), n, want, acc)
        else:
            return xrt_parse_proc_env_loop(buf, al_wrap((end + 1)), n, want, acc)

# Build a membership map from a list of environment variable names.
# local
def xrt_str_list_to_set(xs: XrtStrList, acc: XrtStrSet) -> XrtStrSet:
    if (xs is None):
        return acc
    else:
        return xrt_str_list_to_set(tail(xs), map_put(acc, head(xs), True))

# Read requested environment variables directly from /proc/self/environ without forking, falling back to sh/getenv-many.
# local
# !caps: (!fs-ro !exec !try)
def xrt_getenv_many(names: XrtStrList) -> dict[str, str]:
    r = xa_try((lambda : read_file("/proc/self/environ")))
    if (vecp(r) and al_eq(al_at(r, 0), sym("ok"))):
        buf = al_at(r, 1)
        return xrt_parse_proc_env_loop(buf, 0, al_len(buf), xrt_str_list_to_set(names, {}), {})
    else:
        return sh.getenv_many(names)

# Load runner environment variables without forking when procfs is available and construct the immutable config map.
# !caps: (!fs-ro !exec !try)
def xrt_build_config(argv0):
    envm = xrt_getenv_many([
        "HOME",
        "PATH",
        "ALIEN_TEST_JOBS",
        "ALIEN_DEPS_DONE",
        "CC",
        "MAKE",
        "FULL_A64_COMPILER",
        "ALIEN_REPO_ROOT",
        "ALIEN_SCRIPT_PATH",
        "OMP_NUM_THREADS",
        "OMP_THREAD_LIMIT"
    ])
    cur = sys_getcwd()
    home = (envm.get("HOME") if ("HOME" in envm) else "")
    base_path = (envm.get("PATH") if ("PATH" in envm) else "/usr/bin:/bin")
    aug_path = xrt_augment_path(home, base_path)
    self_exe = xrt_self_exe(argv0, aug_path)
    env_repo = (envm.get("ALIEN_REPO_ROOT") if ("ALIEN_REPO_ROOT" in envm) else None)
    env_script = (envm.get("ALIEN_SCRIPT_PATH") if ("ALIEN_SCRIPT_PATH" in envm) else None)
    repo = xrt_detect_repo_root(env_repo, cur, self_exe, env_script)
    script_path = s.join_nonempty([sh.path_join(repo, "build"), aug_path], ":")
    cc_val = (envm.get("CC") if ("CC" in envm) else "cc")
    make_val = (envm.get("MAKE") if ("MAKE" in envm) else "make")
    full_a64 = (
        envm.get("FULL_A64_COMPILER")
        if (("FULL_A64_COMPILER" in envm) and (al_len(envm.get("FULL_A64_COMPILER")) > 0))
        else "1"
    )
    deps_done = (al_bool(("ALIEN_DEPS_DONE" in envm)) and al_bool((al_len(envm.get("ALIEN_DEPS_DONE")) > 0)))
    has_env_jobs = al_bool(("ALIEN_TEST_JOBS" in envm))
    env_jobs = (envm.get("ALIEN_TEST_JOBS") if al_truthy(has_env_jobs) else None)
    has_omp_env = (
        (al_bool(("OMP_NUM_THREADS" in envm)) and al_bool((al_len(envm.get("OMP_NUM_THREADS")) > 0))) or
        (al_bool(("OMP_THREAD_LIMIT" in envm)) and al_bool((al_len(envm.get("OMP_THREAD_LIMIT")) > 0)))
    )
    need_cd = al_bool((not al_equal(cur, repo)))
    return {
        "repo": repo,
        "cwd": cur,
        "need-cd": need_cd,
        "self-exe": self_exe,
        "home": home,
        "aug-path": aug_path,
        "script-path": script_path,
        "cc": cc_val,
        "make": make_val,
        "full-a64": full_a64,
        "deps-done": deps_done,
        "has-env-jobs": has_env_jobs,
        "env-jobs": env_jobs,
        "has-omp-env": has_omp_env
    }

# Declare CLI option specs parsed by cli (keeping jobs as string for strict 1..9999 validation).
def xrt_cli_specs():
    return [
        ["jobs", sym("str"), "-j", None, "Max parallel jobs (1..9999; default auto 1..8)"],
        ["gc-size", sym("str"), None, None, "Runtime GC nursery size in bytes (ELF _start flag)"],
        ["gc-thresh", sym("str"), None, None, "Runtime GC threshold in bytes (ELF _start flag)"],
        ["fast", sym("flag"), None, None, "Run the default AlienWeb suite (web only)"],
        ["full", sym("flag"), None, None, "Include long fuzz and DST suites (web only)"]
    ]

# Format the concise usage string plus cli option details.
def xrt_usage_text(prog):
    p = (prog if (stringp(prog) and (al_len(prog) > 0)) else "alien-runner")
    return ("usage: " + p + " [-j N|--jobs N] [deps|test|web|examples|verify|all|fuzz|summary-selftest]\n\n" + cli.format_usage(p, "Native Alien test, examples, and verification runner.", xrt_cli_specs()))

# Scan past leading '0' bytes in an all-digit string, returning the index of the first non-zero digit.
def xrt_skip_zeros(raw, i, n):
    if (i >= n):
        return n
    elif al_num_eq(al_at(raw, i), 48):
        return xrt_skip_zeros(raw, al_wrap((i + 1)), n)
    else:
        return i

# Strictly validate a jobs string (digits only, 1..9999 after stripping leading zeros) without huge-int noise.
def xrt_validate_jobs(raw):
    if ((not stringp(raw)) or (not al_truthy(s.digits_p(raw)))):
        return cli.err(("ERROR: invalid jobs value '" + (raw if stringp(raw) else "") + "' (expected positive integer >= 1)"))
    else:
        n = al_len(raw)
        nz = xrt_skip_zeros(raw, 0, n)
        norm = al_sub(raw, nz, n)
        nl = al_len(norm)
        if (nl > 4):
            return cli.err(("ERROR: invalid jobs value '" + raw + "' (expected positive integer 1..9999)"))
        elif al_num_eq(nl, 0):
            return cli.err(("ERROR: invalid jobs value '" + raw + "' (expected positive integer >= 1)"))
        else:
            v = string_to_number(norm)
            if (v < 1):
                return cli.err(("ERROR: invalid jobs value '" + raw + "' (expected positive integer >= 1)"))
            else:
                return cli.ok(v)

# Strictly validate a --gc-size or --gc-thresh value (unsigned decimal integer 0..4294967296).
def xrt_validate_gc_opt(flag, raw):
    if (raw is None):
        return cli.ok(None)
    elif ((not stringp(raw)) or (not al_truthy(s.digits_p(raw)))):
        return cli.err(("ERROR: invalid value '" + (raw if stringp(raw) else "") + "' for '" + flag + "' (expected integer 0..4294967296)"))
    else:
        n = al_len(raw)
        nz = xrt_skip_zeros(raw, 0, n)
        norm = al_sub(raw, nz, n)
        if al_num_eq(al_len(norm), 0):
            return cli.ok(0)
        elif (al_len(norm) > 10):
            return cli.err(("ERROR: invalid value '" + raw + "' for '" + flag + "' (expected integer 0..4294967296)"))
        else:
            v = string_to_number(norm)
            if (v > 4294967296):
                return cli.err(("ERROR: invalid value '" + raw + "' for '" + flag + "' (expected integer 0..4294967296)"))
            else:
                return cli.ok(v)

# Reject `--gc-size=...` or `--gc-thresh=...` forms before `--` because ELF `_start` only accepts space-separated values.
def xrt_check_raw_gc_eq(args):
    if (args is None):
        return cli.ok(True)
    elif al_equal(head(args), "--"):
        return cli.ok(True)
    elif (al_truthy(s.starts_with(head(args), "--gc-size=")) or
        al_truthy(s.starts_with(head(args), "--gc-thresh="))):
        return cli.err(("ERROR: unsupported syntax '" + head(args) + "' (use space-separated --gc-size N / --gc-thresh N)"))
    else:
        return xrt_check_raw_gc_eq(tail(args))

# Parse comma-separated strictly ascending Linux CPU range tokens (e.g. "0,2-3") into inclusive (lo . hi) pairs, or nil on invalid syntax.
# local
def xrt_parse_cpu_range_list(parts: XrtStrList, prev_hi: int, acc: list[tuple[int, int]]) -> list[tuple[int, int]] | None:
    if (parts is None):
        if (acc is None):
            return None
        else:
            return reverse(acc)
    else:
        seg = s.trim(head(parts))
        dash = s.index_of(seg, "-")
        if al_num_eq(al_len(seg), 0):
            return None
        elif (dash < 0):
            if al_truthy(s.digits_p(seg)):
                v = string_to_number(seg)
                if ((v >= 0) and (v <= 65536) and (v > prev_hi)):
                    return xrt_parse_cpu_range_list(tail(parts), v, cons(cons(v, v), acc))
                else:
                    return None
            else:
                return None
        else:
            lo_s = al_sub(seg, 0, dash)
            hi_s = al_sub(seg, al_wrap((dash + 1)), al_len(seg))
            if ((al_len(lo_s) > 0) and
                (al_len(hi_s) > 0) and
                al_truthy(s.digits_p(lo_s)) and
                al_truthy(s.digits_p(hi_s))):
                lo = string_to_number(lo_s)
                hi = string_to_number(hi_s)
                if ((lo >= 0) and (hi >= lo) and (hi <= 65536) and (lo > prev_hi)):
                    return xrt_parse_cpu_range_list(tail(parts), hi, cons(cons(lo, hi), acc))
                else:
                    return None
            else:
                return None

# Sum the number of CPUs covered by a list of inclusive (lo . hi) ranges.
# local
def xrt_sum_cpu_ranges(rs: list[tuple[int, int]], acc: int) -> int:
    if (rs is None):
        return acc
    else:
        r = head(rs)
        return xrt_sum_cpu_ranges(tail(rs), al_wrap((acc + al_wrap((al_wrap((tail(r) - head(r))) + 1)))))

# Count CPUs in the intersection of two sorted disjoint inclusive (lo . hi) range lists in O(|a| + |b|).
# local
def xrt_intersect_cpu_ranges(a: list[tuple[int, int]], b: list[tuple[int, int]], acc: int) -> int:
    if ((a is None) or (b is None)):
        return acc
    else:
        ra = head(a)
        rb = head(b)
        alo = head(ra)
        ahi = tail(ra)
        blo = head(rb)
        bhi = tail(rb)
        lo = (alo if (alo > blo) else blo)
        hi = (ahi if (ahi < bhi) else bhi)
        add = (al_wrap((al_wrap((hi - lo)) + 1)) if (lo <= hi) else 0)
        if (ahi <= bhi):
            return xrt_intersect_cpu_ranges(tail(a), b, al_wrap((acc + add)))
        else:
            return xrt_intersect_cpu_ranges(a, tail(b), al_wrap((acc + add)))

# Extract the trimmed Cpus_allowed_list value from /proc/self/status text, or nil.
# local
def xrt_extract_cpus_allowed(txt: str) -> str | None:
    key = "\nCpus_allowed_list:"
    klen = al_len(key)
    p0 = (
        18
        if al_truthy(s.starts_with(txt, "Cpus_allowed_list:"))
        else (lambda hit: (-1 if (hit < 0) else al_wrap((hit + klen))))(string_find(txt, key, 0))
    )
    if (p0 < 0):
        return None
    else:
        nl = bytes_find_byte(txt, p0, 10)
        end = (al_len(txt) if (nl < 0) else nl)
        val = s.trim(al_sub(txt, p0, end))
        if (al_len(val) > 0):
            return val
        else:
            return None

# Count effective affinity-allowed online CPUs via /proc/self/status Cpus_allowed_list intersected with sysfs online, or -1 if unavailable.
# local
# !caps: (!fs-ro !try)
def xrt_detect_affinity_cpus() -> int:
    rs = xa_try((lambda : read_file("/proc/self/status")))
    if (not (vecp(rs) and al_eq(al_at(rs, 0), sym("ok")))):
        return -1
    else:
        allowed_s = xrt_extract_cpus_allowed(al_at(rs, 1))
        if (allowed_s is None):
            return -1
        else:
            allowed = xrt_parse_cpu_range_list(s.split_char(allowed_s, ","), -1, None)
            if (allowed is None):
                return -1
            else:
                ro = xa_try((lambda : read_file("/sys/devices/system/cpu/online")))
                online = (
                    (
                        lambda ot:
                            (xrt_parse_cpu_range_list(s.split_char(ot, ","), -1, None) if (al_len(ot) > 0) else None)
                    )(s.trim(al_at(ro, 1)))
                    if (vecp(ro) and al_eq(al_at(ro, 0), sym("ok")))
                    else None
                )
                if (not (online is None)):
                    return xrt_intersect_cpu_ranges(allowed, online, 0)
                else:
                    return xrt_sum_cpu_ranges(allowed, 0)

# Auto-detect default parallel job count honoring process CPU affinity (taskset/cpuset) and OMP_* env vars, clamped to 1..8.
# local
# !caps: (!fs-ro !exec !try)
def xrt_detect_jobs_with(has_omp_env: bool) -> int:
    fast_n = (-1 if al_truthy(has_omp_env) else xrt_detect_affinity_cpus())
    n = (fast_n if (fast_n > 0) else sh.nproc())
    if (n < 1):
        return 4
    elif (n > 8):
        return 8
    else:
        return n

# Auto-detect default parallel job count honoring process CPU affinity (falling back to sh/nproc), clamped to 1..8.
# !caps: (!fs-ro !exec !try)
def xrt_detect_jobs():
    return xrt_detect_jobs_with(None)

# Clamp a parallel worker count to the 1..16 range accepted by Alien tool --jobs flags.
def xrt_cap16(n):
    if (n > 16):
        return 16
    elif (n < 1):
        return 1
    else:
        return n

# Clamp a parallel worker count to the 1..64 range accepted by alien-test --jobs.
def xrt_cap64(n):
    if (n > 64):
        return 64
    elif (n < 1):
        return 1
    else:
        return n

# Recognize a supported subcommand before probing the toolchain.
def xrt_valid_cmd_p(cmd):
    return (
        al_equal(cmd, "deps") or
        (
            al_equal(cmd, "test") or
            (
                al_equal(cmd, "web") or
                (
                    al_equal(cmd, "examples") or
                    (
                        al_equal(cmd, "verify") or
                        (al_equal(cmd, "all") or (al_equal(cmd, "fuzz") or al_equal(cmd, "summary-selftest")))
                    )
                )
            )
        )
    )

# System-path optional tools probed strictly via sh/sys-which.
def xrt_sys_tools():
    return ["as", "ld", "objdump", "ldd", "python3", "node", "gcc"]

# PATH/user-dir optional tools probed via sh/which (with specialized probes for lean and qemu-aarch64).
def xrt_path_tools():
    return ["rustc", "cargo", "lean", "make", "timeout", "qemu-aarch64", "go", "erlc", "erl"]

# Required native binaries under build/ that must exist and be executable for any gate to run.
def xrt_required_bins():
    return [
        "alien-compiler",
        "alien",
        "alien-link",
        "alien-eval",
        "alien-air-eval",
        "alien-opt",
        "alien-test",
        "alien-lean",
        "alien-verify",
        "alien-render",
        "alien-fuzz",
        "alien-ir-verify",
        "alien-fmt",
        "alien-run",
        "alien-runner"
    ]

# Probe an optional tool along aug-path in PATH order (checking qemu-aarch64-static fallback for qemu-aarch64).
# !caps: !fs-ro
def xrt_probe_path_tool(name: str, aug_path: str) -> str | None:
    hit = xrt_which_in_path(name, aug_path)
    if (not (hit is None)):
        return hit
    elif al_equal(name, "qemu-aarch64"):
        return xrt_which_in_path("qemu-aarch64-static", aug_path)
    else:
        return None

# Probe and print status lines for system-path optional host tools.
# !caps: (!io !fs-ro !exec)
def xrt_deps_sys_loop(tools):
    if (tools is None):
        return None
    else:
        tname = head(tools)
        hit = sh.sys_which(tname)
        if stringp(hit):
            print(("  found    " + tname + ": " + hit))
        else:
            print(("  MISSING  " + tname + " (dependent checks will [SKIP]; checked /usr/bin, /bin, /usr/local/bin, ~/.local/bin)"))
        return xrt_deps_sys_loop(tail(tools))

# Probe and print status lines for PATH/user-dir optional host tools in PATH precedence order.
# !caps: (!io !fs-ro)
def xrt_deps_path_loop(tools, aug_path):
    if (tools is None):
        return None
    else:
        tname = head(tools)
        hit = xrt_probe_path_tool(tname, aug_path)
        if stringp(hit):
            print(("  found    " + tname + ": " + hit))
        else:
            print(("  MISSING  " + tname + " (dependent checks will [SKIP])"))
        return xrt_deps_path_loop(tail(tools), aug_path)

# Check that every required build/<bin> artifact exists and is executable, returning missing names.
# !caps: (!io !fs-ro)
def xrt_deps_bins_loop(repo_root, bins, missing_rev):
    if (bins is None):
        return reverse(missing_rev)
    else:
        b = head(bins)
        p = sh.path_join(repo_root, ("build/" + b))
        if (al_truthy(sh.file_p(p)) and al_truthy(sh.exec_p(p))):
            return xrt_deps_bins_loop(repo_root, tail(bins), missing_rev)
        else:
            print(("  MISSING  build/" + b + " (REQUIRED: build it first, see Makefile)"))
            return xrt_deps_bins_loop(repo_root, tail(bins), cons(b, missing_rev))

# Run the full dependency preflight; fail closed (exit 1) if any required build/ binary is missing.
# !caps: (!io !fs-ro !exec)
def xrt_run_deps(repo_root, aug_path):
    print("--- dependency preflight (kernel-only core; everything below is OPTIONAL) ---")
    xrt_deps_sys_loop(xrt_sys_tools())
    xrt_deps_path_loop(xrt_path_tools(), aug_path)
    missing = xrt_deps_bins_loop(repo_root, xrt_required_bins(), None)
    print("--- end preflight ---")
    if (missing is None):
        return 0
    else:
        print_err(("FATAL: required build artifacts missing: " + string_join(missing, " ") + " (not optional tools; nothing was verified)"))
        return 1

# Construct a fresh immutable runner state #(fails-rev skipped-rev skiplines-rev capture-p captured-rev).
def xrt_new_state(capture_p: bool) -> XrtState:
    return [None, None, None, capture_p, None]

# Emit one line either directly to stdout (normal mode) or into the state capture buffer (selftest mode).
# !caps: !io
def xrt_emit_line(st: XrtState, line: str) -> XrtState:
    if al_truthy(al_at(st, 3)):
        return [al_at(st, 0), al_at(st, 1), al_at(st, 2), True, cons(line, al_at(st, 4))]
    else:
        print(line)
        return st

# Emit captured multi-line step output directly to stdout or append its lines to the state capture buffer.
def xrt_emit_output_lines(lines: XrtStrList, cap_rev: XrtStrList) -> XrtStrList:
    if (lines is None):
        return cap_rev
    else:
        return xrt_emit_output_lines(tail(lines), cons(head(lines), cap_rev))

# Emit a step's combined output string to stdout or into the selftest capture buffer without extra blank lines.
# !caps: !io
def xrt_emit_output(st: XrtState, text: str) -> XrtState:
    if al_num_eq(al_len(text), 0):
        return st
    elif al_truthy(al_at(st, 3)):
        return [
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            True,
            xrt_emit_output_lines(s.split_lines(text), al_at(st, 4))
        ]
    else:
        xrt_write_stdout(text)
        return st

# Return the full newline-joined text captured in a selftest state.
def xrt_captured_text(st: XrtState) -> str:
    return string_join(reverse(al_at(st, 4)), "\n")

# Prepend formatted "  (<label>) <skip-line>" entries onto skiplines-rev in submission order.
def xrt_append_skiplines(label: str, skips: XrtStrList, skiplines_rev: XrtStrList) -> XrtStrList:
    if (skips is None):
        return skiplines_rev
    else:
        return xrt_append_skiplines(label, tail(skips), cons(("  (" + label + ") " + head(skips)), skiplines_rev))

# Test whether path is a symbolic link without following it via sys-lstat (zero forks).
# !caps: !fs-ro
def xrt_symlink_p(path) -> bool:
    if ((not stringp(path)) or al_num_eq(al_len(path), 0)):
        return None
    else:
        st = sys_lstat(path)
        return (al_bool((not (st is None))) and al_bool(al_num_eq((nth(2, st) & 61440), 40960)))

# Save step output and exit code sidecar (<path> and <path>.rc) safely, refusing symlinks and catching I/O errors.
# !caps: (!io !fs !try)
def xrt_save_log(log_save: str, text: str, rc: int):
    if (al_len(log_save) > 0):
        rc_path = (log_save + ".rc")
        if (al_truthy(xrt_symlink_p(log_save)) or al_truthy(xrt_symlink_p(rc_path))):
            print_err(("WARNING: refusing to write log through symlink: " + log_save))
            return None
        else:
            tr = xa_try((lambda : (write_file(log_save, text), write_file(rc_path, (str(rc) + "\n")), True)[-1]))
            if al_eq(al_at(tr, 0), sym("ok")):
                return None
            else:
                print_err(("WARNING: failed to save log " + log_save + ": " + str(al_at(tr, 1))))
                return None
    else:
        return None

# Emit a step's header, output, and [PASS]/[PASS-WITH-SKIPS]/[FAIL] verdict, updating runner state.
# !caps: (!io !fs !try)
def xrt_record_step(st: XrtState, label: str, combined: str, rc: int, dur_str: str, log_save: str) -> XrtState:
    _sv = xrt_save_log(log_save, combined, rc)
    st1 = xrt_emit_line(st, (">>> " + label))
    st2 = xrt_emit_output(st1, combined)
    skips = (
        tk.skip_scan(combined)
        if ((string_find(combined, "[SKIP]", 0) >= 0) or
            (string_find(combined, "elf_vs_gas=SKIPPED(", 0) >= 0))
        else None
    )
    nsk = al_len(skips)
    dur_sfx = ((" (" + dur_str + ")") if (al_len(dur_str) > 0) else "")
    if (not al_num_eq(rc, 0)):
        st3 = xrt_emit_line(st2, ("[FAIL] " + label + " (rc=" + str(rc) + ")"))
        return [cons(label, al_at(st3, 0)), al_at(st3, 1), al_at(st3, 2), al_at(st3, 3), al_at(st3, 4)]
    elif (nsk > 0):
        tools = tk.skip_tools(skips)
        tools_disp = (tools if (al_len(tools) > 0) else "see [SKIP] lines")
        tools_sum = (tools if (al_len(tools) > 0) else "unspecified")
        verdict = ("[PASS-WITH-SKIPS] " + label + " (" + str(nsk) + " skipped: " + tools_disp + "; skipped checks are NOT verified)" + dur_sfx)
        step_rec = ("  " + label + ": " + str(nsk) + " skipped (" + tools_sum + ")")
        st3 = xrt_emit_line(st2, verdict)
        return [
            al_at(st3, 0),
            cons(step_rec, al_at(st3, 1)),
            xrt_append_skiplines(label, skips, al_at(st3, 2)),
            al_at(st3, 3),
            al_at(st3, 4)
        ]
    else:
        return xrt_emit_line(st2, ("[PASS] " + label + dur_sfx))

# Emit every string in xs sequentially through xrt-emit-line.
# !caps: !io
def xrt_emit_list(st: XrtState, xs: XrtStrList) -> XrtState:
    if (xs is None):
        return st
    else:
        return xrt_emit_list(xrt_emit_line(st, head(xs)), tail(xs))

# Emit failure labels prefixed with two spaces through xrt-emit-line.
# !caps: !io
def xrt_emit_fails(st: XrtState, xs: XrtStrList) -> XrtState:
    if (xs is None):
        return st
    else:
        return xrt_emit_fails(xrt_emit_line(st, ("  " + head(xs))), tail(xs))

# Print the honest final runner summary and return (cons rc final-state); skips never yield plain all-passed.
# !caps: !io
def xrt_summary(st: XrtState) -> tuple[int, XrtState]:
    fails = reverse(al_at(st, 0))
    skipped = reverse(al_at(st, 1))
    skiplines = reverse(al_at(st, 2))
    nsteps = al_len(skipped)
    nskips = al_len(skiplines)
    st1 = xrt_emit_line(st, "=== alien-runner summary ===")
    st2 = (
        (
            lambda sa:
                (lambda sb: xrt_emit_list(sb, skiplines))(xrt_emit_list(sa, skipped))
        )(xrt_emit_line(st1, ("SKIPPED: " + str(nskips) + " skipped check(s) in " + str(nsteps) + " step(s) (optional tools missing; NOT verified):")))
        if (nsteps > 0)
        else st1
    )
    if (not (fails is None)):
        st3 = xrt_emit_line(st2, "FAILED steps:")
        st4 = xrt_emit_fails(st3, fails)
        return cons(1, st4)
    elif (nsteps > 0):
        st3 = xrt_emit_line(st2, ("PASSED-WITH-SKIPS: all executed steps passed, but " + str(nskips) + " check(s) were skipped (see SKIPPED list above); this is NOT a full pass"))
        return cons(0, st3)
    else:
        st3 = xrt_emit_line(st2, "all steps passed (0 checks skipped)")
        return cons(0, st3)

# Whitelist of intentionally allowed duplicate top-level definitions (currently empty).
def xrt_dup_defs_allow():
    return None

# Test whether byte c is ASCII horizontal/vertical whitespace (space, tab, VT, FF, CR).
def xrt_hws_byte_p(c):
    return (
        al_bool(al_num_eq(c, 32)) or
        (
            al_bool(al_num_eq(c, 9)) or
            (al_bool(al_num_eq(c, 11)) or (al_bool(al_num_eq(c, 12)) or al_bool(al_num_eq(c, 13))))
        )
    )

# Test whether byte c belongs to [a-z0-9-] for matching def-* definition form keywords.
def xrt_def_dash_byte_p(c):
    return (
        (al_bool((c >= 97)) and al_bool((c <= 122))) or
        ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_bool(al_num_eq(c, 45)))
    )

# Verify every byte in kw[i..n) is in [a-z0-9-].
def xrt_all_def_dash_p(kw, i, n):
    if (i >= n):
        return True
    elif al_truthy(xrt_def_dash_byte_p(al_at(kw, i))):
        return xrt_all_def_dash_p(kw, al_wrap((i + 1)), n)
    else:
        return None

# Test whether a column-0 form head matches def|defun|defun-local|defmacro|defvar|defconst|defstruct|defn|def-[a-z0-9-]*.
def xrt_def_keyword_p(kw):
    return (
        True
        if al_equal(kw, "def")
        else (
            True
            if al_equal(kw, "defun")
            else (
                True
                if al_equal(kw, "defun-local")
                else (
                    True
                    if al_equal(kw, "defmacro")
                    else (
                        True
                        if al_equal(kw, "defvar")
                        else (
                            True
                            if al_equal(kw, "defconst")
                            else (
                                True
                                if al_equal(kw, "defstruct")
                                else (
                                    True
                                    if al_equal(kw, "defn")
                                    else (
                                        (xrt_all_def_dash_p(kw, 4, al_len(kw)) if al_truthy(s.starts_with(kw, "def-")) else None)
                                        if (al_len(kw) >= 4)
                                        else None
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Test whether byte c terminates the defined name token in dup_defs_check (whitespace or []()).
def xrt_name_delim_p(c):
    return al_or(
        xrt_hws_byte_p(c),
        lambda: (
            al_bool(al_num_eq(c, 10)) or
            (
                al_bool(al_num_eq(c, 40)) or
                (al_bool(al_num_eq(c, 41)) or (al_bool(al_num_eq(c, 91)) or al_bool(al_num_eq(c, 93))))
            )
        )
    )

# Scan forward over non-whitespace bytes to find the end of a column-0 form keyword.
def xrt_scan_kw_end(ln, i, n):
    if ((i < n) and
        (not al_truthy(xrt_hws_byte_p(al_at(ln, i)))) and
        (not al_num_eq(al_at(ln, i), 40)) and
        (not al_num_eq(al_at(ln, i), 41)) and
        (not al_num_eq(al_at(ln, i), 91)) and
        (not al_num_eq(al_at(ln, i), 93))):
        return xrt_scan_kw_end(ln, al_wrap((i + 1)), n)
    else:
        return i

# Scan forward past horizontal whitespace bytes.
def xrt_skip_hws(ln, i, n):
    if ((i < n) and al_truthy(xrt_hws_byte_p(al_at(ln, i)))):
        return xrt_skip_hws(ln, al_wrap((i + 1)), n)
    else:
        return i

# Scan forward over name token bytes (anything except whitespace, '[', ']', '(', ')').
def xrt_scan_name_end(ln, i, n):
    if ((i < n) and (not al_truthy(xrt_name_delim_p(al_at(ln, i))))):
        return xrt_scan_name_end(ln, al_wrap((i + 1)), n)
    else:
        return i

# Extract the top-level defined symbol name from a column-0 source line (plain or generic header), or return nil if not a definition.
def xrt_extract_def_name(ln: str) -> str | None:
    n = al_len(ln)
    if ((n < 5) or (not al_num_eq(al_at(ln, 0), 40))):
        return None
    else:
        kw_end = xrt_scan_kw_end(ln, 1, n)
        kw = al_sub(ln, 1, kw_end)
        if ((not al_truthy(xrt_def_keyword_p(kw))) or
            (kw_end >= n) or
            (not al_truthy(xrt_hws_byte_p(al_at(ln, kw_end))))):
            return None
        else:
            nm0 = xrt_skip_hws(ln, kw_end, n)
            nm_start = (
                xrt_skip_hws(ln, al_wrap((nm0 + 1)), n)
                if ((nm0 < n) and al_num_eq(al_at(ln, nm0), 40))
                else nm0
            )
            nm_end = xrt_scan_name_end(ln, nm_start, n)
            if (nm_end > nm_start):
                return al_sub(ln, nm_start, nm_end)
            else:
                return None

# Test whether byte c ends a bare atom for the builtin reader (xa-std-is-delim: tab, LF, CR, space, `"`, `'`, `(`,
# `)`, `,`, `;`, backtick), so the duplicate-definition scanner opens literals exactly where parse-lisp does.
def xrt_reader_delim_p(c: int) -> bool:
    return (
        al_bool(al_num_eq(c, 9)) or
        (
            al_bool(al_num_eq(c, 10)) or
            (
                al_bool(al_num_eq(c, 13)) or
                (
                    al_bool(al_num_eq(c, 32)) or
                    (
                        al_bool(al_num_eq(c, 34)) or
                        (
                            al_bool(al_num_eq(c, 39)) or
                            (
                                al_bool(al_num_eq(c, 40)) or
                                (
                                    al_bool(al_num_eq(c, 41)) or
                                    (al_bool(al_num_eq(c, 44)) or (al_bool(al_num_eq(c, 59)) or al_bool(al_num_eq(c, 96))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Test whether ln[i] exists and is byte b.
def xrt_byte_at_p(ln: str, i: int, n: int, b: int) -> bool:
    return (al_bool((i < n)) and al_bool(al_num_eq(al_at(ln, i), b)))

# Advance the reader's lexical state over ln[i..n): 0 = code, 34 = inside a "string", 124 = inside a |symbol| (both
# span lines; a backslash escapes one byte). `at-tok` marks a token start, the only place `|` opens a symbol.
def xrt_lex_line_state(ln: str, i: int, n: int, st: int, at_tok: bool) -> int:
    if (i >= n):
        return st
    else:
        c = al_at(ln, i)
        if (not al_num_eq(st, 0)):
            if al_num_eq(c, 92):
                return xrt_lex_line_state(ln, al_wrap((i + 2)), n, st, None)
            elif al_num_eq(c, st):
                return xrt_lex_line_state(ln, al_wrap((i + 1)), n, 0, True)
            else:
                return xrt_lex_line_state(ln, al_wrap((i + 1)), n, st, None)
        elif (not al_truthy(at_tok)):
            if al_truthy(xrt_reader_delim_p(c)):
                return xrt_lex_line_state(ln, i, n, 0, True)
            else:
                return xrt_lex_line_state(ln, al_wrap((i + 1)), n, 0, None)
        elif al_num_eq(c, 59):
            return 0
        elif (al_num_eq(c, 34) or al_num_eq(c, 124)):
            return xrt_lex_line_state(ln, al_wrap((i + 1)), n, c, None)
        elif ((al_num_eq(c, 44) and al_truthy(xrt_byte_at_p(ln, al_wrap((i + 1)), n, 64))) or
            (al_num_eq(c, 35) and al_truthy(xrt_byte_at_p(ln, al_wrap((i + 1)), n, 40)))):
            return xrt_lex_line_state(ln, al_wrap((i + 2)), n, 0, True)
        elif al_truthy(xrt_reader_delim_p(c)):
            return xrt_lex_line_state(ln, al_wrap((i + 1)), n, 0, True)
        else:
            return xrt_lex_line_state(ln, al_wrap((i + 1)), n, 0, None)

# Return the lexical state after one whole line, skipping the byte walk when no byte can change it.
def xrt_line_end_state(ln: str, st: int) -> int:
    if al_num_eq(st, 0):
        if ((bytes_find_byte(ln, 0, 34) < 0) and (bytes_find_byte(ln, 0, 124) < 0)):
            return 0
        else:
            return xrt_lex_line_state(ln, 0, al_len(ln), 0, True)
    elif ((bytes_find_byte(ln, 0, st) < 0) and (bytes_find_byte(ln, 0, 92) < 0)):
        return st
    else:
        return xrt_lex_line_state(ln, 0, al_len(ln), st, None)

# Collect column-0 definition names from lines that start outside every multi-line string or |symbol| literal
# (embedded source payloads hold column-0 `(defun ...` text), returning (values names state-at-EOF).
def xrt_collect_def_names_lines(lines: XrtStrList, st: int, acc: XrtStrList) -> tuple[XrtStrList, int]:
    if (lines is None):
        return (acc, st)
    else:
        ln = head(lines)
        nm = (xrt_extract_def_name(ln) if al_num_eq(st, 0) else None)
        return xrt_collect_def_names_lines(tail(lines), xrt_line_end_state(ln, st), (acc if (nm is None) else cons(nm, acc)))

# Drop a line-0 `#!` shebang, which the builtin reader skips as a comment.
def xrt_drop_shebang(lines: XrtStrList) -> XrtStrList:
    if ((not (lines is None)) and al_truthy(s.starts_with(head(lines), "#!"))):
        return tail(lines)
    else:
        return lines

# Collect column-0 definition names across repo-relative files via pure read-file, returning (values names bad)
# where bad lists the files that end inside a string or |symbol| literal (their line states cannot be trusted).
# !caps: !fs-ro
def xrt_collect_def_names_files(root_dir: str, rel_files: XrtStrList, acc: XrtStrList, bad: XrtStrList) -> tuple[XrtStrList, XrtStrList]:
    if (rel_files is None):
        return (acc, bad)
    else:
        rel = head(rel_files)
        full = sh.path_join(root_dir, rel)
        src = (read_file(full) if al_truthy(sh.file_p(full)) else "")
        acc2, st = xrt_collect_def_names_lines(xrt_drop_shebang(s.split_lines(src)), 0, acc)
        return xrt_collect_def_names_files(root_dir, tail(rel_files), acc2, (bad if al_num_eq(st, 0) else cons(rel, bad)))

# Format the failure for files whose source ends inside a string or |symbol| literal.
def xrt_unterminated_msg(files: XrtStrList) -> str:
    return ("unterminated string or |symbol| literal (duplicate-definition scan cannot trust its line state) in:\n" + string_join(reverse(files), "\n") + "\n")

# Scan a sorted list of strings and return sorted unique names that appear at least twice (excluding whitelist).
def xrt_find_sorted_dups(xs: XrtStrList, prev: str | None, prev_dup: bool, allow: XrtStrList, acc: XrtStrList) -> XrtStrList:
    if (xs is None):
        return reverse(acc)
    else:
        cur = head(xs)
        if ((not (prev is None)) and al_equal(cur, prev)):
            if (al_truthy(prev_dup) or (not (member(cur, allow) is None))):
                return xrt_find_sorted_dups(tail(xs), cur, True, allow, acc)
            else:
                return xrt_find_sorted_dups(tail(xs), cur, True, allow, cons(cur, acc))
        else:
            return xrt_find_sorted_dups(tail(xs), cur, None, allow, acc)

# Compute sorted unique duplicate definition names from an unsorted list of extracted names.
def xrt_dup_names_only(names: XrtStrList) -> XrtStrList:
    return xrt_find_sorted_dups(s.sort_strings(names), None, None, xrt_dup_defs_allow(), None)

# Check each tools/*.aln file individually for duplicate top-level definitions and unterminated literals.
# !caps: !fs-ro
def xrt_dup_defs_tools_loop(root_dir: str, files: XrtStrList, out_rev: XrtStrList, fail_p: bool) -> tuple[bool, XrtStrList]:
    if (files is None):
        return (fail_p, out_rev)
    else:
        rel = head(files)
        names, bad = xrt_collect_def_names_files(root_dir, [rel], None, None)
        dups = xrt_dup_names_only(names)
        out1 = (out_rev if (bad is None) else cons(xrt_unterminated_msg(bad), out_rev))
        out2 = (
            out1
            if (dups is None)
            else cons(("duplicate top-level definition in " + rel + ":\n" + string_join(dups, "\n") + "\n"), out1)
        )
        return xrt_dup_defs_tools_loop(root_dir, tail(files), out2, (
            fail_p
            if al_truthy(fail_p)
            else (al_bool((not (bad is None))) or al_bool((not (dups is None))))
        ))

# Check tools/*.aln (per file) and src/xa_*.aln (across modules, excluding xa_compiler_all.aln) for duplicate defs.
# !caps: !fs-ro
def xrt_dup_defs_check(root_dir: str) -> XrtCmdRes:
    tool_files = xrt_list_matching_files(root_dir, "tools", "", ".aln", None)
    src_files = xrt_list_matching_files(root_dir, "src", "xa_", ".aln", "xa_compiler_all.aln")
    fail1, out1 = xrt_dup_defs_tools_loop(root_dir, tool_files, None, None)
    src_names, src_bad = xrt_collect_def_names_files(root_dir, src_files, None, None)
    src_dups = xrt_dup_names_only(src_names)
    out1b = (out1 if (src_bad is None) else cons(xrt_unterminated_msg(src_bad), out1))
    fail2 = (
        fail1
        if al_truthy(fail1)
        else (al_bool((not (src_bad is None))) or al_bool((not (src_dups is None))))
    )
    out2 = (
        out1b
        if (src_dups is None)
        else cons(
            ("duplicate top-level definition across src/xa_*.aln:\n" + string_join(src_dups, "\n") + "\n"),
            out1b
        )
    )
    return [(1 if al_truthy(fail2) else 0), bytes_concat(reverse(out2)), ""]

# Scan one line of tools/bootstrap/stage0_vm.c for every `reg_builtin(vm, "<nonempty>"` registration.
def xrt_scan_vm_builtins_line(ln, pos, n, have):
    hit = string_find(ln, "reg_builtin(vm,", pos)
    if (hit < 0):
        return have
    else:
        p1 = xrt_skip_hws(ln, al_wrap((hit + 15)), n)
        if ((p1 < n) and al_num_eq(al_at(ln, p1), 34)):
            q2 = bytes_find_byte(ln, al_wrap((p1 + 1)), 34)
            if (q2 < 0):
                return have
            elif (q2 > al_wrap((p1 + 1))):
                nm = al_sub(ln, al_wrap((p1 + 1)), q2)
                return xrt_scan_vm_builtins_line(ln, al_wrap((q2 + 1)), n, map_put(have, nm, True))
            else:
                return xrt_scan_vm_builtins_line(ln, al_wrap((q2 + 1)), n, have)
        else:
            return xrt_scan_vm_builtins_line(ln, al_wrap((hit + 15)), n, have)

# Scan tools/bootstrap/stage0_vm.c line-by-line for every `reg_builtin(vm, "<name>"` registration and return a HAMT set.
def xrt_scan_vm_builtins_lines(lines, have):
    if (lines is None):
        return have
    else:
        ln = head(lines)
        return xrt_scan_vm_builtins_lines(tail(lines), xrt_scan_vm_builtins_line(ln, 0, al_len(ln), have))

# Find the byte offset of the first unquoted ';' comment character on a Lisp line, or n if absent.
def xrt_lisp_comment_cut(ln, i, n, in_str, esc):
    if (i >= n):
        return n
    else:
        c = al_at(ln, i)
        if al_truthy(in_str):
            if al_truthy(esc):
                return xrt_lisp_comment_cut(ln, al_wrap((i + 1)), n, True, None)
            elif al_num_eq(c, 92):
                return xrt_lisp_comment_cut(ln, al_wrap((i + 1)), n, True, True)
            elif al_num_eq(c, 34):
                return xrt_lisp_comment_cut(ln, al_wrap((i + 1)), n, None, None)
            else:
                return xrt_lisp_comment_cut(ln, al_wrap((i + 1)), n, True, None)
        elif al_num_eq(c, 34):
            return xrt_lisp_comment_cut(ln, al_wrap((i + 1)), n, True, None)
        elif al_num_eq(c, 59):
            return i
        else:
            return xrt_lisp_comment_cut(ln, al_wrap((i + 1)), n, None, None)

# Extract every double-quoted string literal on a comment-stripped line, deduplicating via seen map.
def xrt_extract_quoted_loop(ln: str, pos: int, n: int, seen: XrtStrSet, acc_rev: XrtStrList) -> tuple[XrtStrSet, XrtStrList]:
    q1 = bytes_find_byte(ln, pos, 34)
    if ((q1 < 0) or (al_wrap((q1 + 1)) >= n)):
        return (seen, acc_rev)
    else:
        q2 = bytes_find_byte(ln, al_wrap((q1 + 1)), 34)
        if (q2 < 0):
            return (seen, acc_rev)
        else:
            nm = al_sub(ln, al_wrap((q1 + 1)), q2)
            if ((al_len(nm) > 0) and (not (nm in seen))):
                return xrt_extract_quoted_loop(ln, al_wrap((q2 + 1)), n, map_put(seen, nm, True), cons(nm, acc_rev))
            else:
                return xrt_extract_quoted_loop(ln, al_wrap((q2 + 1)), n, seen, acc_rev)

# Parse xat-stage0-vm-names and xat-stage0-native-only-names from tools/xa_self_test.aln lines.
def xrt_parse_stage0_lists(lines: XrtStrList, sec: int, seen_v: XrtStrSet, vmn_rev: XrtStrList, seen_n: XrtStrSet, nat_rev: XrtStrList) -> tuple[XrtStrList, XrtStrList]:
    if (lines is None):
        return (reverse(vmn_rev), reverse(nat_rev))
    else:
        ln = head(lines)
        sec2 = (1 if al_truthy(s.contains(ln, "(def xat-stage0-vm-names")) else (2 if al_truthy(s.contains(ln, "(def xat-stage0-native-only-names")) else (0 if al_truthy(s.contains(ln, "(def xat-stage0-builtins-map")) else sec)))
        if (al_num_eq(sec2, 1) or al_num_eq(sec2, 2)):
            n = al_len(ln)
            cut = xrt_lisp_comment_cut(ln, 0, n, None, None)
            clean = (al_sub(ln, 0, cut) if (cut < n) else ln)
            if al_num_eq(sec2, 1):
                sv2, vr2 = xrt_extract_quoted_loop(clean, 0, al_len(clean), seen_v, vmn_rev)
                return xrt_parse_stage0_lists(tail(lines), sec2, sv2, vr2, seen_n, nat_rev)
            else:
                sn2, nr2 = xrt_extract_quoted_loop(clean, 0, al_len(clean), seen_n, nat_rev)
                return xrt_parse_stage0_lists(tail(lines), sec2, seen_v, vmn_rev, sn2, nr2)
        else:
            return xrt_parse_stage0_lists(tail(lines), sec2, seen_v, vmn_rev, seen_n, nat_rev)

# Partition names into those missing from have (want-present = nil) or unexpectedly present (want-present = t).
def xrt_filter_have(names: XrtStrList, have: XrtStrSet, want_present: bool, acc: XrtStrList) -> XrtStrList:
    if (names is None):
        return reverse(acc)
    else:
        nm = head(names)
        in_h = al_bool((nm in have))
        if al_truthy((in_h if al_truthy(want_present) else al_bool((not al_truthy(in_h))))):
            return xrt_filter_have(tail(names), have, want_present, cons(nm, acc))
        else:
            return xrt_filter_have(tail(names), have, want_present, acc)

# Pure Alien port of stage0_map_check: verify xat-stage0-vm-names vs tools/bootstrap/stage0_vm.c builtins.
# !caps: !fs-ro
def xrt_stage0_map_check(repo_root: str) -> XrtCmdRes:
    vm_path = sh.path_join(repo_root, "tools/bootstrap/stage0_vm.c")
    st_path = sh.path_join(repo_root, "tools/self_test/xa_st_core.aln")
    if (not al_truthy(sh.file_p(vm_path))):
        return [1, "", ("missing " + vm_path + "\n")]
    elif (not al_truthy(sh.file_p(st_path))):
        return [1, "", ("missing " + st_path + "\n")]
    else:
        vm_src = read_file(vm_path)
        have = xrt_scan_vm_builtins_lines(s.split_lines(vm_src), {})
        st_src = read_file(st_path)
        vmn, nat = xrt_parse_stage0_lists(s.split_lines(st_src), 0, {}, None, {}, None)
        miss = xrt_filter_have(vmn, have, None, None)
        both = xrt_filter_have(nat, have, True, None)
        m1 = (
            None
            if (miss is None)
            else [("names in xat-stage0-vm-names missing from stage0_vm.c: " + string_join(miss, " "))]
        )
        m2 = (
            m1
            if (both is None)
            else append(
                m1,
                [("names in xat-stage0-native-only-names that stage0_vm.c provides (move them): " + string_join(both, " "))]
            )
        )
        m3 = (
            append(m2, ["could not parse the stage0 name lists"])
            if ((vmn is None) or (nat is None))
            else m2
        )
        if (m3 is None):
            return [0, "", ""]
        else:
            return [1, (string_join(m3, "\n") + "\n"), ""]

# Resolve an executable command token (slash path or strict PATH-order lookup along search-path).
# !caps: !fs-ro
def xrt_resolve_bin_in_path(bin, search_path: str) -> str | None:
    if ((not stringp(bin)) or al_num_eq(al_len(bin), 0)):
        return None
    elif al_truthy(s.contains(bin, "/")):
        if (al_truthy(sh.file_p(bin)) and al_truthy(sh.exec_p(bin))):
            return bin
        else:
            return None
    else:
        return xrt_which_in_path(bin, search_path)

# Compile tools/bootstrap/stage0_vm.c with CC into a private temp dir and run --self-test ([SKIP] if CC absent).
# !caps: (!fs !exec)
def xrt_stage0_vm_selftest(repo_root: str, cc_cmd, aug_path: str) -> XrtCmdRes:
    parts0 = s.split_ws((cc_cmd if stringp(cc_cmd) else ""))
    parts = (["cc"] if (parts0 is None) else parts0)
    cc_bin = head(parts)
    resolved = xrt_resolve_bin_in_path(cc_bin, aug_path)
    if (resolved is None):
        return [0, ("[SKIP] stage0_vm --self-test: " + cc_bin + " not found\n"), ""]
    else:
        s0d = sh.mktemp_dir("alien-s0vm")
        if (s0d is None):
            return [1, "", "stage0_vm_selftest: failed to create temp dir\n"]
        else:
            out_bin = sh.path_join(s0d, "stage0_vm")
            src_c = sh.path_join(repo_root, "tools/bootstrap/stage0_vm.c")
            envp = [cons("PATH", aug_path)]
            compile_argv = append(
                cons(resolved, tail(parts)),
                ["-O2", "-std=c11", "-Wall", "-Wextra", "-o", out_bin, src_c, "-lm"]
            )
            cr = xrt_as_cmd_res(sh.exec_env(envp, compile_argv, ""))
            if (not al_num_eq(al_at(cr, 0), 0)):
                sh.rm_rf(s0d)
                return cr
            else:
                rr = xrt_as_cmd_res(sh.exec_env(envp, [out_bin, "--self-test"], ""))
                sh.rm_rf(s0d)
                return [
                    al_at(rr, 0),
                    xrt_combine_output(xrt_combine_output(al_at(cr, 1), al_at(cr, 2)), al_at(rr, 1)),
                    al_at(rr, 2)
                ]

# Canonical ordered list of the compiler modules matching Makefile COMPILER_MODULES.
def xrt_compiler_modules():
    return [
        "src/xa_ir_asm.aln",
        "src/xa_ir_asm_enc.aln",
        "src/xa_obj_elf.aln",
        "src/xa_obj_macho.aln",
        "src/xa_obj_coff.aln",
        "src/xa_obj_wasm.aln",
        "src/xa_stdlib.aln",
        "src/xa_stdlib_embed.aln",
        "src/xa_air.aln",
        "src/xa_air_fmt.aln",
        "src/xa_air_verify.aln",
        "src/xa_air_verify_term.aln",
        "src/xa_air_verify_b.aln",
        "src/xa_air_lower.aln",
        "src/xa_air_lower_plan.aln",
        "src/xa_air_lower_expr.aln",
        "src/xa_air_lower_mod.aln",
        "src/xa_air_lower_dual.aln",
        "src/xa_air_lower_h2l.aln",
        "src/xa_air_lower_h2l_ops.aln",
        "src/xa_air_lower_h2l_flow.aln",
        "src/xa_air_lower_tvec.aln",
        "src/xa_ffi_abi.aln",
        "src/xa_air_rt.aln",
        "src/xa_air_rt_expand.aln",
        "src/xa_air_rt_core.aln",
        "src/xa_air_rt_core_str.aln",
        "src/xa_air_rt_link.aln",
        "src/xa_air_rt_link_b.aln",
        "src/xa_air_rt_pal.aln",
        "src/xa_air_rt_pal_ffi.aln",
        "src/xa_air_rt_pal_lib.aln",
        "src/xa_air_rt_pal_win.aln",
        "src/xa_air_rt_w1_num.aln",
        "src/xa_air_rt_w1_num_big.aln",
        "src/xa_air_rt_w1_data.aln",
        "src/xa_air_rt_w1_data_hamt_a.aln",
        "src/xa_air_rt_w1_data_hamt_b.aln",
        "src/xa_air_rt_w1_data_str.aln",
        "src/xa_air_rt_w1_data_pvec.aln",
        "src/xa_air_rt_w1_data_bytes.aln",
        "src/xa_air_rt_w1_data_poly.aln",
        "src/xa_air_rt_w1_data_aead.aln",
        "src/xa_air_rt_w1_data_blake2b.aln",
        "src/xa_air_rt_w1_data_sha1.aln",
        "src/xa_air_rt_w1_data_hmac.aln",
        "src/xa_air_rt_w1_data_modexp.aln",
        "src/xa_air_rt_w1_data_siv.aln",
        "src/xa_air_rt_w1_sys.aln",
        "src/xa_air_rt_w1_sys_gc.aln",
        "src/xa_air_rt_w1_sys_gc_b.aln",
        "src/xa_air_rt_w1_sys_io.aln",
        "src/xa_air_rt_w1_fd.aln",
        "src/xa_air_rt_w1_r5.aln",
        "src/xa_air_rt_w1_uring.aln",
        "src/xa_air_rt_w2_sb.aln",
        "src/xa_air_rt_w2_sb_iso.aln",
        "src/xa_air_rt_w2_par.aln",
        "src/xa_air_rt_w2_par_lock.aln",
        "src/xa_air_rt_w2_par_pool.aln",
        "src/xa_air_rt_w2_par_tcp.aln",
        "src/xa_air_rt_x64_tmpl.aln",
        "src/xa_air_rt_x64_tmpl_core.aln",
        "src/xa_air_rt_x64_tmpl_num.aln",
        "src/xa_air_rt_x64_tmpl_data.aln",
        "src/xa_air_rt_x64_tmpl_sys.aln",
        "src/xa_air_rt_x64_tmpl_sb.aln",
        "src/xa_air_rt_x64_tmpl_par.aln",
        "src/xa_air_rt_x64_tmpl_pal.aln",
        "src/xa_air_opt.aln",
        "src/xa_air_opt_b.aln",
        "src/xa_air_opt_airh.aln",
        "src/xa_air_opt_sroa.aln",
        "src/xa_air_opt_ipa.aln",
        "src/xa_air_opt_ipa_ret.aln",
        "src/xa_air_opt_airl_a.aln",
        "src/xa_air_opt_airl_a2.aln",
        "src/xa_air_opt_licm.aln",
        "src/xa_air_opt_loop.aln",
        "src/xa_air_opt_loop_vec.aln",
        "src/xa_air_opt_loop_vec_u8.aln",
        "src/xa_air_opt_loop_slp.aln",
        "src/xa_air_opt_loop_bw.aln",
        "src/xa_air_opt_kb.aln",
        "src/xa_air_opt_airl_c.aln",
        "src/xa_air_opt_airl_b.aln",
        "src/xa_air_opt_pwf.aln",
        "src/xa_air_ra.aln",
        "src/xa_air_ra_live.aln",
        "src/xa_air_ra_alloc.aln",
        "src/xa_air_ra_emit.aln",
        "src/xa_be_x64.aln",
        "src/xa_be_x64_isel_a.aln",
        "src/xa_be_x64_isel_a2.aln",
        "src/xa_be_x64_isel_b.aln",
        "src/xa_be_x64_isel_c.aln",
        "src/xa_be_x64_term.aln",
        "src/xa_be_x64_peep.aln",
        "src/xa_be_x64_peep_b.aln",
        "src/xa_be_x64_opts_a.aln",
        "src/xa_be_x64_opts_a2.aln",
        "src/xa_be_x64_opts_b.aln",
        "src/xa_be_x64_api.aln",
        "src/xa_be_x64_api_b.aln",
        "src/xa_be_x64_tramp.aln",
        "src/xa_be_x64_leaf.aln",
        "src/xa_be_leaf_iv.aln",
        "src/xa_be_leaf_rw.aln",
        "src/xa_be_leaf_rw2.aln",
        "src/xa_be_leaf_rw3.aln",
        "src/xa_be_leaf_unify.aln",
        "src/xa_be_leaf_splice.aln",
        "src/xa_be_leaf_frame.aln",
        "src/xa_be_leaf_mir.aln",
        "src/xa_be_leaf_a64.aln",
        "src/xa_be_leaf_unwind.aln",
        "src/xa_be_leaf_meta.aln",
        "src/xa_be_x64_media_leaf.aln",
        "src/xa_be_x64_r5_leaf.aln",
        "src/xa_be_a64.aln",
        "src/xa_be_a64_asm_a.aln",
        "src/xa_be_a64_asm_b.aln",
        "src/xa_be_a64_elf.aln",
        "src/xa_be_a64_abi.aln",
        "src/xa_be_a64_isel_a.aln",
        "src/xa_be_a64_isel_b.aln",
        "src/xa_be_a64_term.aln",
        "src/xa_be_a64_api_a.aln",
        "src/xa_be_a64_api_b.aln",
        "src/xa_be_a64_peep.aln",
        "src/xa_be_a64_prog_a.aln",
        "src/xa_be_a64_prog_b.aln",
        "src/xa_be_a64_media_leaf.aln",
        "src/xa_be_a64_r5_leaf.aln",
        "src/xa_be_a64_r5_leaf_b.aln",
        "src/xa_be_a64_tramp.aln",
        "src/xa_be_wasm.aln",
        "src/xa_be_wasm_isel.aln",
        "src/xa_be_wasm_isel_b.aln",
        "src/xa_be_wasm_vec.aln",
        "src/xa_be_wasm_vec_b.aln",
        "src/xa_be_wasm_diet.aln",
        "src/xa_be_wasm_cfg.aln",
        "src/xa_be_wasm_media_leaf.aln",
        "src/xa_be_wasm_r5_leaf.aln",
        "src/xa_comp_mac.aln",
        "src/xa_comp_mac_struct.aln",
        "src/xa_comp_newtype.aln",
        "src/xa_comp_mac_match.aln",
        "src/xa_comp_mpat.aln",
        "src/xa_comp_mac_expand.aln",
        "src/xa_comp_mac_expand_b.aln",
        "src/xa_comp_mac_hygiene.aln",
        "src/xa_comp_mac_module.aln",
        "src/xa_comp_traits.aln",
        "src/xa_comp_traits_mono.aln",
        "src/xa_comp_traits_prepass.aln",
        "src/xa_comp_traits_mp.aln",
        "src/xa_comp_traits_at.aln",
        "src/xa_comp_traits_xu.aln",
        "src/xa_comp_tref.aln",
        "src/xa_comp_trdyn.aln",
        "src/xa_comp_types.aln",
        "src/xa_comp_types_unify.aln",
        "src/xa_comp_types_join.aln",
        "src/xa_comp_types_bipoly.aln",
        "src/xa_comp_types_apply.aln",
        "src/xa_comp_types_chk.aln",
        "src/xa_comp_types_strict.aln",
        "src/xa_comp_nt_erase.aln",
        "src/xa_comp_o2.aln",
        "src/xa_comp_o2_rewrite.aln",
        "src/xa_comp_o2_fbip.aln",
        "src/xa_air_opt_r2.aln",
        "src/xa_air_opt_r3.aln",
        "src/xa_air_opt_r4.aln",
        "src/xa_air_opt_lsr.aln",
        "src/xa_air_opt_r5.aln",
        "src/xa_air_opt_r6.aln",
        "src/xa_air_opt_r7.aln",
        "src/xa_air_opt_r8.aln",
        "src/xa_comp_o2_noalloc.aln",
        "src/xa_comp_caps.aln",
        "src/xa_comp_caps_check.aln",
        "src/xa_comp_borrow.aln",
        "src/xa_comp_effclaim.aln",
        "src/xa_comp_sym.aln",
        "src/xa_comp_vecn.aln",
        "src/xa_comp_vecn_lin.aln",
        "src/xa_comp_vecn_unify.aln",
        "src/xa_comp_refine.aln",
        "src/xa_comp_refine_ctr.aln",
        "src/xa_comp_rec.aln",
        "src/xa_comp_rec_ty.aln",
        "src/xa_comp_mty.aln",
        "src/xa_comp_mod.aln",
        "src/xa_comp_mod_b.aln",
        "src/xa_comp_mod_xao.aln",
        "src/xa_comp_mod_iface.aln",
        "src/xa_comp_mod_macro.aln",
        "src/xa_comp_mod_mprelude.aln",
        "src/xa_comp_mod_mir.aln",
        "src/xa_comp_mod_tramp.aln",
        "src/xa_comp_mod_m4b.aln",
        "src/xa_comp_mod_m4b_b.aln",
        "src/xa_comp_mod_obj.aln",
        "src/xa_comp_mod_freestanding.aln",
        "src/xa_comp_modscope.aln",
        "src/xa_comp_word.aln",
        "src/xa_comp_aead_x64.aln",
        "src/xa_comp_aead_simd_x64.aln",
        "src/xa_comp_aead_a64.aln",
        "src/xa_dwarf_cfi.aln",
        "src/xa_dwarf.aln",
        "src/xa_dwarf_obj.aln",
        "src/xa_dwarf_stmt.aln",
        "src/xa_dwarf_a64.aln",
        "src/xa_dwarf_loc.aln",
        "src/xa_acr_driver.aln",
        "src/xa_acr_x64_switch.aln",
        "src/xa_acr_a64_switch.aln",
        "src/xa_acr_links.aln",
        "src/xa_acr_runtime.aln",
        "src/xa_acr_runtime_core.aln",
        "src/xa_acr_runtime_sched.aln",
        "src/xa_acr_dirty_io.aln",
        "src/xa_acr_dirty_io_pool.aln",
        "src/xa_acr_reactor.aln",
        "src/xa_acr_reactor_uring.aln",
        "src/xa_acr_reactor_core.aln",
        "src/xa_acr_reactor_net.aln",
        "src/xa_acr_reactor_node.aln",
        "src/xa_acr_reactor_tcp.aln",
        "src/xa_acr_uring_pbuf.aln",
        "src/xa_acr_par.aln",
        "src/xa_acr_pass.aln",
        "src/xa_acr_compile.aln",
        "src/xa_acr_compile_a64.aln"
    ]

# Populate stub compiler module files under temp-dir/src for assemble atomicity verification.
# !caps: !fs
def xrt_write_stub_modules(dir, mods):
    if (mods is None):
        return None
    else:
        m = head(mods)
        write_file(sh.path_join(dir, m), (";; " + m + "\n"))
        return xrt_write_stub_modules(dir, tail(mods))

# Compare two regular files byte-for-byte without nesting xa-try (caller provides error boundary).
# !caps: !fs-ro
def xrt_files_eq_raw(p1, p2):
    return (
        (al_equal(read_file(p1), read_file(p2)) if al_truthy(sh.file_p(p2)) else None)
        if al_truthy(sh.file_p(p1))
        else None
    )

# Run optional Makefile assemble stale-rebuild, failure-preservation, and SIGTERM interruption checks.
# !caps: (!fs !exec)
def xrt_assemble_make_checks(repo_root: str, d: str, out: str, expected: str, last: str, make_parts: XrtStrList, make_resolved: str, to_resolved: str, aug_path: str) -> XrtCmdRes:
    envp = [cons("PATH", aug_path), cons("MAKEFLAGS", None), cons("MFLAGS", None), cons("MAKELEVEL", None)]
    mk_argv = append(cons(make_resolved, tail(make_parts)), ["--no-print-directory", "-s", "-C", d, "assemble"])
    cp_ok = sh.cp_file(sh.path_join(repo_root, "Makefile"), sh.path_join(d, "Makefile"))
    if (not al_truthy(cp_ok)):
        return [1, "", "assemble-atomicity: failed to copy Makefile\n"]
    else:
        r1 = xrt_as_cmd_res(sh.exec_env(envp, mk_argv, ""))
        if (not al_num_eq(al_at(r1, 0), 0)):
            return r1
        elif (not al_truthy(xrt_files_eq_raw(out, expected))):
            return [1, "", "assemble-atomicity: make assemble output mismatch\n"]
        else:
            write_file(out, "stale\n")
            r2 = xrt_as_cmd_res(sh.exec_env(envp, mk_argv, ""))
            if (not al_num_eq(al_at(r2, 0), 0)):
                return r2
            elif (not al_truthy(xrt_files_eq_raw(out, expected))):
                return [1, "", "assemble-atomicity: make assemble failed to rebuild stale output\n"]
            else:
                last_bak = sh.path_join(d, "last-module")
                if (not (al_truthy(sys_rename(last, last_bak)) and al_truthy(sys_mkdir(last)))):
                    return [1, "", "assemble-atomicity: failed to replace last module with directory\n"]
                else:
                    r3 = xrt_as_cmd_res(sh.exec_env(envp, mk_argv, ""))
                    if al_num_eq(al_at(r3, 0), 0):
                        return [1, "", "make assemble unexpectedly succeeded on directory module\n"]
                    elif (not al_truthy(xrt_files_eq_raw(out, expected))):
                        return [1, "", "assemble-atomicity: make assemble clobbered output on error\n"]
                    else:
                        sh.rm_rf(last)
                        sig_sh = ("set -eu; d=\"$1\"; last=\"$2\"; out=\"$3\"; exp=\"$4\"; to_bin=\"$5\"; shift 5; " + "writer=\"\"; cleanup_sig() { [ -z \"$writer\" ] || { kill -TERM \"$writer\" 2>/dev/null || true; wait \"$writer\" 2>/dev/null || true; }; rm -f -- \"$last\"; }; " + "trap 'cleanup_sig' EXIT; trap 'cleanup_sig; trap - EXIT; exit 1' HUP INT TERM; " + "mkfifo \"$last\"; " + "\"$to_bin\" 10s \"$@\" > \"$d/interruption\" 2>&1 & writer=$!; " + "while :; do set -- \"$d/src\"/.xa_compiler_all.*; [ ! -s \"$1\" ] || break; " + "if ! kill -0 \"$writer\" 2>/dev/null; then cat \"$d/interruption\"; exit 1; fi; " + "sleep 0.05 2>/dev/null || sleep 1; done; " + "kill -TERM \"$writer\"; if wait \"$writer\" 2>/dev/null; then exit 1; fi; writer=\"\"; " + "rm -f -- \"$last\"; cmp \"$out\" \"$exp\"")
                        sig_argv = append(["/bin/sh", "-c", sig_sh, "_", d, last, out, expected, to_resolved], mk_argv)
                        r4 = xrt_as_cmd_res(sh.exec_env(envp, sig_argv, ""))
                        sys_rename(last_bak, last)
                        return r4

# Return the final element of a non-empty list, or nil if empty.
# local
def xrt_last_item(xs):
    if (xs is None):
        return None
    elif (tail(xs) is None):
        return head(xs)
    else:
        return xrt_last_item(tail(xs))

# Port of assemble_atomicity_check: test build/alien --assemble atomicity + optional make assemble checks.
# !caps: (!fs !exec)
def xrt_assemble_atomicity_check(repo_root: str, make_cmd, aug_path: str) -> XrtCmdRes:
    d = sh.mktemp_dir("alien-asm")
    if (d is None):
        return [1, "", "assemble-atomicity: failed to create temp dir\n"]
    else:
        src_dir = sh.path_join(d, "src")
        alien_bin = sh.path_join(repo_root, "build/alien")
        out = sh.path_join(d, "src/xa_compiler_all.aln")
        expected = sh.path_join(d, "expected")
        mods = xrt_compiler_modules()
        last_mod = xrt_last_item(mods)
        last = sh.path_join(d, last_mod)
        last_bak = sh.path_join(d, "last-module")
        old_link = sh.path_join(d, "old")
        if (not al_truthy(sys_mkdir(src_dir))):
            sh.rm_rf(d)
            return [1, "", "assemble-atomicity: failed to create src dir\n"]
        else:
            xrt_write_stub_modules(d, mods)
            r0 = xrt_as_cmd_res(sh.exec_cmd([alien_bin, "--assemble", src_dir], ""))
            if (not al_num_eq(al_at(r0, 0), 0)):
                sh.rm_rf(d)
                return r0
            elif (not al_truthy(sh.file_p(out))):
                sh.rm_rf(d)
                return [1, "", "assemble-atomicity: build/alien --assemble produced no output\n"]
            else:
                write_file(expected, read_file(out))
                if (not (al_truthy(sys_rename(last, last_bak)) and al_truthy(sys_mkdir(last)))):
                    sh.rm_rf(d)
                    return [1, "", "assemble-atomicity: failed to stage directory module\n"]
                else:
                    r1 = xrt_as_cmd_res(sh.exec_cmd([alien_bin, "--assemble", src_dir], ""))
                    if al_num_eq(al_at(r1, 0), 0):
                        sh.rm_rf(d)
                        return [1, "", "build/alien --assemble unexpectedly succeeded on directory module\n"]
                    elif (not al_truthy(xrt_files_eq_raw(out, expected))):
                        sh.rm_rf(d)
                        return [1, "", "assemble-atomicity: build/alien --assemble clobbered output on error\n"]
                    else:
                        sh.rm_rf(last)
                        if (not al_truthy(sys_rename(last_bak, last))):
                            sh.rm_rf(d)
                            return [1, "", "assemble-atomicity: failed to restore last module\n"]
                        else:
                            write_file(out, "previous\n")
                            hl_ok = sh.hardlink(out, old_link)
                            r2 = (
                                xrt_as_cmd_res(sh.exec_cmd([alien_bin, "--assemble", src_dir], ""))
                                if al_truthy(hl_ok)
                                else [1, "", "assemble-atomicity: hardlink failed\n"]
                            )
                            if (not al_num_eq(al_at(r2, 0), 0)):
                                sh.rm_rf(d)
                                return r2
                            elif ((not al_truthy(sh.file_p(old_link))) or (not al_equal(read_file(old_link), "previous\n"))):
                                sh.rm_rf(d)
                                return [1, "", "assemble-atomicity: build/alien --assemble overwrote hardlink in place\n"]
                            elif (not al_truthy(xrt_files_eq_raw(out, expected))):
                                sh.rm_rf(d)
                                return [1, "", "assemble-atomicity: hardlink replacement output mismatch\n"]
                            else:
                                mp0 = s.split_ws((make_cmd if stringp(make_cmd) else ""))
                                mp = (["make"] if (mp0 is None) else mp0)
                                mbin = head(mp)
                                mres = xrt_resolve_bin_in_path(mbin, aug_path)
                                tres = xrt_which_in_path("timeout", aug_path)
                                if ((not (mres is None)) and (not (tres is None))):
                                    rm = xrt_assemble_make_checks(repo_root, d, out, expected, last, mp, mres, tres, aug_path)
                                    sh.rm_rf(d)
                                    return rm
                                else:
                                    sk = ((
                                        ("[SKIP] assemble-atomicity (make assemble checks): " + mbin + " not found\n")
                                        if (mres is None)
                                        else ""
                                    ) + (
                                        "[SKIP] assemble-atomicity (make assemble checks): timeout not found\n"
                                        if (tres is None)
                                        else ""
                                    ))
                                    sh.rm_rf(d)
                                    return [0, sk, ""]

# Build argv invoking a ported executable Alien script through build/alien-run.
def xrt_aln_script(repo_root, aln_rel, extra_args):
    return cons(sh.path_join(repo_root, "build/alien-run"), cons(aln_rel, extra_args))

# Build argv invoking one of the kept POSIX shell scripts through /bin/sh.
def xrt_sh_script(sh_rel, extra_args):
    return cons("/bin/sh", cons(sh_rel, extra_args))

# Execute argv inside repo-root with env-pairs, skipping the cd shell wrapper when already in repo-root.
# !caps: !exec
def xrt_exec_in_repo(repo_root: str, need_cd: bool, env_pairs, argv: XrtStrList) -> XrtCmdRes:
    return xrt_as_cmd_res((
        sh.exec_in_dir(repo_root, env_pairs, argv, "")
        if al_truthy(need_cd)
        else sh.exec_env(env_pairs, argv, "")
    ))

# Run bench/verify/run_verify.aln --summary-selftest directly via build/alien-run (zero bash dependency).
# !caps: (!fs-ro !exec)
def xrt_verify_summary_selftest(repo_root: str, need_cd: bool, script_path: str) -> XrtCmdRes:
    aln_abs = sh.path_join(repo_root, "bench/verify/run_verify.aln")
    envp = [cons("PATH", script_path)]
    if (not al_truthy(sh.file_p(aln_abs))):
        return [1, "", "[FAIL] bench/verify/run_verify.aln: file not found\n"]
    else:
        return xrt_exec_in_repo(repo_root, need_cd, envp, xrt_aln_script(repo_root, "bench/verify/run_verify.aln", ["--summary-selftest"]))

# Run bench/verify/run_verify.aln directly via build/alien-run (zero bash dependency; fails closed if missing).
# extra-env pairs are appended after PATH, e.g. UPDATE_BENCH_DOCS=0 so gate runs never rewrite tracked results or docs.
# !caps: (!fs-ro !exec)
def xrt_run_verify_cmd(repo_root: str, need_cd: bool, script_path: str, extra_args: XrtStrList, extra_env) -> XrtCmdRes:
    aln_abs = sh.path_join(repo_root, "bench/verify/run_verify.aln")
    envp = cons(cons("PATH", script_path), extra_env)
    if (not al_truthy(sh.file_p(aln_abs))):
        return [1, "", "[FAIL] bench/verify/run_verify.aln: file not found\n"]
    else:
        return xrt_exec_in_repo(repo_root, need_cd, envp, xrt_aln_script(repo_root, "bench/verify/run_verify.aln", extra_args))

# Build the pure-Alien raw-socket TCP wire/auth harness (tests/act_tcp_check.aln or tests/act_auth_check.aln) with
# build/alien --acr into a private temp dir and run it for target be; the harness prints its own [SKIP] lines.
# !caps: (!fs-ro !exec)
def xrt_tcp_check(repo_root: str, need_cd: bool, script_path: str, kind: str, be: str) -> XrtCmdRes:
    is_wire = al_equal(kind, "wire")
    label_base = ("tcp-wire-and-mailbox-cap" if al_truthy(is_wire) else "tcp-handshake-negative-auth")
    src_rel = ("tests/act_tcp_check.aln" if al_truthy(is_wire) else "tests/act_auth_check.aln")
    pfx = ("acttcp" if al_truthy(is_wire) else "actauth")
    td = sh.mktemp_dir(pfx)
    if (td is None):
        return [1, "", (label_base + ": failed to create temp dir\n")]
    else:
        bin = sh.path_join(td, "harness")
        envp = [cons("PATH", script_path), cons("TARGET", be)]
        cres = xrt_exec_in_repo(repo_root, need_cd, envp, [
            sh.path_join(repo_root, "build/alien"),
            "--acr",
            "--lib-dir",
            "lib",
            "--file",
            src_rel,
            "--out-elf",
            bin
        ])
        res = (
            xrt_exec_in_repo(repo_root, need_cd, envp, [bin, "--target", be, td])
            if al_num_eq(al_at(cres, 0), 0)
            else [
                al_at(cres, 0),
                al_at(cres, 1),
                (label_base + " (" + be + "): failed to build " + src_rel + "\n" + al_at(cres, 2))
            ]
        )
        sh.rm_rf(td)
        return res

# Run a script inside a private temp dir passed as its final argument, removing the temp dir afterward.
# !caps: (!fs-ro !exec)
def xrt_temp_cmd(repo_root: str, need_cd: bool, pfx: str, argv_prefix: XrtStrList, env_pairs) -> XrtCmdRes:
    td = sh.mktemp_dir(pfx)
    if (td is None):
        return [1, "", (pfx + ": failed to create temp dir\n")]
    else:
        res = xrt_exec_in_repo(repo_root, need_cd, env_pairs, append(argv_prefix, [td]))
        sh.rm_rf(td)
        return res

# Run the ELF showcase after delaying the compiler beyond the old fixed startup wait.
# !caps: (!fs !exec !try)
def xrt_run_remote_jit_elf(repo_root: str, need_cd: bool, script_path: str, bin: str, work: str) -> XrtCmdRes:
    ck = sh.rand_hex(24)
    env = [cons("PATH", script_path), cons("ALIEN_NODE_COOKIE", ck)]
    sleep_bin = sh.sys_which("sleep")
    if (sleep_bin is None):
        r = xrt_exec_in_repo(repo_root, need_cd, env, [bin, "--call", "demo", "--args", "(\"build/alien-compiler\")"])
        return [al_at(r, 0), ("[SKIP] delayed remote JIT startup: sleep not found\n" + al_at(r, 1)), al_at(r, 2)]
    else:
        comp = sh.path_join(work, "remote_jit_delayed_compiler")
        wrapper = ("#!/bin/sh\n" + sleep_bin + " 1 || exit $?\nexec build/alien-compiler \"$@\"\n")
        if al_truthy(sh.write_atomic(comp, wrapper, 448)):
            return xrt_exec_in_repo(repo_root, need_cd, env, [bin, "--call", "demo", "--args", format_sexp([comp])])
        else:
            return [1, "", "remote_jit_tcp: failed to stage delayed compiler\n"]

# Check that a server launch failure reports the child exit and leaves no staged files behind.
# !caps: (!fs-ro !exec)
def xrt_ex_remote_jit_cleanup(repo_root: str, need_cd: bool, script_path: str, bin: str) -> XrtCmdRes:
    td = sh.mktemp_dir("rjitfail")
    if (td is None):
        return [1, "", "remote_jit_tcp cleanup: failed to create temp dir"]
    else:
        env = [
            cons("PATH", script_path),
            cons("TMPDIR", td),
            cons("ALIEN_NODE_BIND", "127.0.0.1"),
            cons("ALIEN_NODE_COOKIE", sh.rand_hex(24))
        ]
        r = xrt_exec_in_repo(repo_root, need_cd, env, [bin, "--call", "demo", "--args", format_sexp([sh.path_join(td, "missing-compiler")])])
        left = sys_readdir(td)
        cleaned = sh.rm_rf(td)
        if (not (al_num_eq(al_at(r, 0), 1) and
            al_truthy(s.contains(al_at(r, 2), "Remote JIT server exited (rc=127):")))):
            return [1, al_at(r, 1), ("remote_jit_tcp cleanup: expected the server's launch failure: " + al_at(r, 2))]
        elif al_truthy(left):
            return [1, "", ("remote_jit_tcp cleanup: staging directory leaked: " + format_sexp(left))]
        elif (cleaned is None):
            return [1, "", "remote_jit_tcp cleanup: failed to remove test temp dir"]
        else:
            return [0, "", ""]

# Compile examples/remote_jit_tcp.aln into the runner's private work directory and run it against a delayed
# build/alien-compiler JIT server, requiring the exact shipped-AST reply.
# !caps: (!fs !exec !try)
def xrt_ex_remote_jit(repo_root: str, need_cd: bool, script_path: str, work: str) -> XrtCmdRes:
    want = "(remote-jit-ok #<pid:1.1> (shipped-ast 2000000000000000000000000000000 4))"
    bin = sh.path_join(work, "ex_remote_jit")
    env0 = [cons("PATH", script_path)]
    r1 = xrt_exec_in_repo(repo_root, need_cd, env0, ["build/alien", "--file", "examples/remote_jit_tcp.aln", "--out-elf", bin])
    if (not al_num_eq(al_at(r1, 0), 0)):
        return r1
    else:
        r2 = xrt_run_remote_jit_elf(repo_root, need_cd, script_path, bin, work)
        out2 = s.rstrip_nl(al_at(r2, 1))
        base_out = xrt_combine_output(al_at(r1, 1), (out2 + "\n"))
        base_err = xrt_combine_output(al_at(r1, 2), al_at(r2, 2))
        if (not al_num_eq(al_at(r2, 0), 0)):
            return [al_at(r2, 0), xrt_combine_output(al_at(r1, 1), al_at(r2, 1)), base_err]
        elif (not al_truthy(s.ends_with(out2, want))):
            return [
                1,
                xrt_combine_output(al_at(r1, 1), ("FAIL: remote_jit_tcp unexpected output: " + out2 + "\n")),
                base_err
            ]
        else:
            r3 = xrt_ex_remote_jit_cleanup(repo_root, need_cd, script_path, bin)
            return [
                al_at(r3, 0),
                xrt_combine_output(base_out, al_at(r3, 1)),
                xrt_combine_output(base_err, al_at(r3, 2))
            ]

# Compile and run the loopback exchange in both a native binary and two evaluator processes.
# !caps: (!fs-ro !exec)
def xrt_ex_tcp_actors(repo_root: str, need_cd: bool, script_path: str, work: str) -> XrtCmdRes:
    bin = sh.path_join(work, "ex_tcp_actors")
    env0 = [cons("PATH", script_path)]
    r1 = xrt_exec_in_repo(repo_root, need_cd, env0, ["build/alien", "--file", "examples/tcp_actors.aln", "--out-elf", bin])
    if (not al_num_eq(al_at(r1, 0), 0)):
        return r1
    else:
        env = cons(cons("ALIEN_NODE_BIND", "127.0.0.1"), cons(cons("ALIEN_NODE_COOKIE", sh.rand_hex(24)), env0))
        r2 = xrt_exec_in_repo(repo_root, need_cd, env, [bin, "--call", "demo"])
        if (not al_num_eq(al_at(r2, 0), 0)):
            return r2
        else:
            r3 = xrt_exec_in_repo(repo_root, need_cd, env, [
                "build/alien-eval",
                "--eval-file",
                "examples/tcp_actors.aln",
                "--call",
                "demo-with-server",
                "--args",
                "((\"build/alien-eval\" \"--eval-file\" \"examples/tcp_actors.aln\"))"
            ])
            want = "(tcp-actors-ok 2000000000000000000000000000000 4)"
            if (not al_num_eq(al_at(r3, 0), 0)):
                return r3
            elif (not (al_equal(s.rstrip_nl(al_at(r2, 1)), want) and al_equal(s.rstrip_nl(al_at(r3, 1)), want))):
                return [
                    1,
                    xrt_combine_output(al_at(r2, 1), al_at(r3, 1)),
                    "TCP actor exchange returned an unexpected result"
                ]
            else:
                return [0, xrt_combine_output(al_at(r1, 1), al_at(r2, 1)), xrt_combine_output(al_at(r1, 2), al_at(r2, 2))]

# Construct a tagged job spec vector #(kind label log-save payload).
def xrt_mk_job(kind: str, label: str, log_save: str, payload) -> XrtJob:
    return [kind, label, log_save, payload]

# Construct a plain external command job spec #(cmd label log-save #(argv env-pairs cwd timeout-secs)).
def xrt_cmd_job(label: str, log_save: str, argv: XrtStrList, env_pairs, cwd, timeout_secs) -> XrtJob:
    return xrt_mk_job(sym("cmd"), label, log_save, [argv, env_pairs, cwd, timeout_secs])

# Return the first n elements of xs in order.
# local
def xrt_take_n(xs, n: int, acc):
    if ((xs is None) or (n <= 0)):
        return reverse(acc)
    else:
        return xrt_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Drop the first n elements of xs and return the remaining tail.
# local
def xrt_drop_n(xs, n: int):
    if ((xs is None) or (n <= 0)):
        return xs
    else:
        return xrt_drop_n(tail(xs), al_wrap((n - 1)))

# Run build/alien-fmt --check in bounded argv batches so large shard counts never overflow sys-exec argv limits.
# local
# !caps: !exec
def xrt_fmt_check_batched(files, envp, dir, out_acc: str, err_acc: str, rc_acc: int) -> XrtCmdRes:
    if (files is None):
        return [rc_acc, out_acc, err_acc]
    else:
        batch = xrt_take_n(files, 100, None)
        rest = xrt_drop_n(files, 100)
        argv = cons("build/alien-fmt", cons("--check", batch))
        r = xrt_as_cmd_res((sh.exec_env(envp, argv, "") if (dir is None) else sh.exec_in_dir(dir, envp, argv, "")))
        rc2 = (al_at(r, 0) if (not al_num_eq(al_at(r, 0), 0)) else rc_acc)
        return xrt_fmt_check_batched(rest, envp, dir, xrt_combine_output(out_acc, al_at(r, 1)), xrt_combine_output(err_acc, al_at(r, 2)), rc2)

# Execute one tagged job; the caller owns the outer error boundary for reporting unhandled failures.
# !caps: (!io !fs !exec !try)
def xrt_exec_job(job: XrtJob) -> XrtJobRes:
    kind = al_at(job, 0)
    pay = al_at(job, 3)
    t0 = sys_time_ns()
    res = ((
        lambda argv, envp, dir, tsecs:
            xrt_as_cmd_res((sh.exec_env(envp, argv, "") if ((dir is None) and (tsecs is None)) else (sh.exec_timeout(tsecs, envp, argv, "") if (dir is None) else (sh.exec_in_dir(dir, envp, argv, "") if (tsecs is None) else (
                lambda sh_argv:
                    sh.exec_timeout(tsecs, envp, sh_argv, "")
            )(cons(
                    "/bin/sh",
                    cons(
                        "-c",
                        cons(
                            "CDPATH=; d=\"$1\"; case \"$d\" in -) d=\"./-\";; esac; cd -- \"$d\" && shift && exec -- \"$@\"",
                            cons("_", cons(dir, argv))
                        )
                    )
                ))))))
    )(al_at(pay, 0), al_at(pay, 1), al_at(pay, 2), al_at(pay, 3)) if al_eq(kind, sym("cmd")) else (xrt_temp_cmd(al_at(pay, 0), al_at(pay, 1), al_at(pay, 2), al_at(pay, 3), al_at(pay, 4)) if al_eq(kind, sym("temp-cmd")) else (xrt_dup_defs_check(pay) if al_eq(kind, sym("dup-defs")) else (xrt_stage0_map_check(pay) if al_eq(kind, sym("stage0-map")) else (xrt_stage0_vm_selftest(al_at(pay, 0), al_at(pay, 1), al_at(pay, 2)) if al_eq(kind, sym("stage0-vm")) else (xrt_assemble_atomicity_check(al_at(pay, 0), al_at(pay, 1), al_at(pay, 2)) if al_eq(kind, sym("assemble-atomicity")) else (xrt_fmt_check_batched(al_at(pay, 0), al_at(pay, 1), al_at(pay, 2), "", "", 0) if al_eq(kind, sym("fmt-check")) else (xrt_verify_summary_selftest(al_at(pay, 0), al_at(pay, 1), al_at(pay, 2)) if al_eq(kind, sym("verify-selftest")) else (xrt_run_verify_cmd(al_at(pay, 0), al_at(pay, 1), al_at(pay, 2), al_at(pay, 3), al_at(pay, 4)) if al_eq(kind, sym("verify-cmd")) else (xrt_tcp_check(al_at(pay, 0), al_at(pay, 1), al_at(pay, 2), al_at(pay, 3), al_at(pay, 4)) if al_eq(kind, sym("tcp-check")) else (xrt_ex_remote_jit(al_at(pay, 0), al_at(pay, 1), al_at(pay, 2), al_at(pay, 3)) if al_eq(kind, sym("ex-remote-jit")) else (xrt_ex_tcp_actors(al_at(pay, 0), al_at(pay, 1), al_at(pay, 2), al_at(pay, 3)) if al_eq(kind, sym("ex-tcp-actors")) else [1, "", ("alien-runner: unknown job kind: " + str(kind))]))))))))))))
    t1 = sys_time_ns()
    ms = (al_div((t1 - t0), 1000000) if (t1 > t0) else 0)
    return [al_at(res, 0), al_at(res, 1), al_at(res, 2), ms]

# Execute one job spec guarded by a single-depth xa-try boundary, returning #(rc out err elapsed-ms).
# !caps: (!io !fs !exec !try)
def xrt_exec_job_safe(job: XrtJob) -> XrtJobRes:
    t0 = sys_time_ns()
    tr = xa_try((lambda : xrt_exec_job(job)))
    if al_eq(al_at(tr, 0), sym("ok")):
        return al_at(tr, 1)
    else:
        t1 = sys_time_ns()
        ms = (al_div((t1 - t0), 1000000) if (t1 > t0) else 0)
        return [1, "", ("alien-runner: unhandled step error: " + str(al_at(tr, 1)) + "\n"), ms]

# Run one job serially and record its output and verdict in runner state (no duration suffix on serial runs).
# !caps: (!io !fs !exec !try)
def xrt_run_serial_step(st: XrtState, job: XrtJob) -> XrtState:
    res = xrt_exec_job_safe(job)
    comb = xrt_combine_output(al_at(res, 1), al_at(res, 2))
    return xrt_record_step(st, al_at(job, 1), comb, al_at(res, 0), "", al_at(job, 2))

# Run a list of jobs serially in order, threading runner state.
# !caps: (!io !fs !exec !try)
def xrt_run_serial_list(st: XrtState, jobs: list[XrtJob]) -> XrtState:
    if (jobs is None):
        return st
    else:
        return xrt_run_serial_list(xrt_run_serial_step(st, head(jobs)), tail(jobs))

# Test whether every job in jobs has kind 'cmd so the wave can delegate directly to sh/run-parallel.
def xrt_all_cmd_jobs_p(jobs: list[XrtJob]) -> bool:
    if (jobs is None):
        return True
    elif al_eq(al_at(head(jobs), 0), sym("cmd")):
        return xrt_all_cmd_jobs_p(tail(jobs))
    else:
        return None

# Convert a list of 'cmd jobs into sh/run-parallel 5-element spec vectors #(id argv env-pairs cwd timeout-secs).
def xrt_jobs_to_sh_specs(jobs: list[XrtJob], acc):
    if (jobs is None):
        return reverse(acc)
    else:
        j = head(jobs)
        pay = al_at(j, 3)
        return xrt_jobs_to_sh_specs(tail(jobs), cons([al_at(j, 1), al_at(pay, 0), al_at(pay, 1), al_at(pay, 2), al_at(pay, 3)], acc))

# Replay ordered subprocess results; missing or mismatched records must never turn into a passing wave.
# !caps: (!io !fs !try)
def xrt_record_sh_results(st: XrtState, jobs: list[XrtJob], results) -> XrtState:
    if (jobs is None):
        if (results is None):
            return st
        else:
            return xrt_record_step(st, "unexpected extra wave result", "", 1, "", "")
    else:
        j = head(jobs)
        label = al_at(j, 1)
        r = head(results)
        st2 = (xrt_record_step(st, label, "[FAIL] wave job produced no result\n", 1, "", al_at(j, 2)) if (results is None) else (xrt_record_step(st, label, "[FAIL] wave result does not match its job\n", 1, "", al_at(j, 2)) if (not al_equal(al_at(r, 0), label)) else (
            lambda comb, sec_str:
                xrt_record_step(st, label, comb, al_at(r, 1), sec_str, al_at(j, 2))
        )(xrt_combine_output(al_at(r, 2), al_at(r, 3)), (str(al_div(al_at(r, 4), 1000)) + "s"))))
        return xrt_record_sh_results(st2, tail(jobs), tail(results))

# OS-thread worker actor loop executing heterogeneous wave jobs until receiving a nil shutdown sentinel.
# !caps: (!io !fs !exec !actors !try)
def xrt_wave_worker_loop(parent: Pid):
    msg = recv()
    if (msg is None):
        return None
    else:
        idx = al_at(msg, 0)
        job = al_at(msg, 1)
        res = xrt_exec_job_safe(job)
        send(parent, [sym("xrt-done"), self(), idx, res])
        return xrt_wave_worker_loop(parent)

# Tag each job with its 0-based submission index, returning (values total indexed-items).
def xrt_index_jobs(jobs: list[XrtJob], idx: int, acc: list[XrtIdxJob]) -> tuple[int, list[XrtIdxJob]]:
    if (jobs is None):
        return (idx, reverse(acc))
    else:
        return xrt_index_jobs(tail(jobs), al_wrap((idx + 1)), cons([idx, head(jobs)], acc))

# Spawn and monitor nw bounded OS-thread worker actors reporting back to parent.
# !caps: (!io !fs !exec !actors !try)
def xrt_spawn_workers(parent: Pid, nw: int, acc: list[Pid]) -> list[Pid]:
    if (nw <= 0):
        return acc
    else:
        pid = spawn(xrt_wave_worker_loop, [parent])
        monitor(pid)
        return xrt_spawn_workers(parent, al_wrap((nw - 1)), cons(pid, acc))

# Build a HAMT membership set tracking monitored worker PIDs whose DOWN notices have not yet been drained.
def xrt_init_live(pids: list[Pid], acc: XrtPidSet) -> XrtPidSet:
    if (pids is None):
        return acc
    else:
        return xrt_init_live(tail(pids), map_put(acc, head(pids), True))

# Dispatch one initial job to each worker actor and return (values rem-jobs pending active-map).
# !caps: !actors
def xrt_dispatch_init(pids: list[Pid], items: list[XrtIdxJob], pending: int, active: XrtActiveMap) -> tuple[list[XrtIdxJob], int, XrtActiveMap]:
    if ((pids is None) or (items is None)):
        return (items, pending, active)
    else:
        wpid = head(pids)
        item = head(items)
        send(wpid, item)
        return xrt_dispatch_init(tail(pids), tail(items), al_wrap((pending + 1)), map_put(active, wpid, item))

# Synthesize failure results for queued items if every monitored worker crashes unexpectedly.
def xrt_fail_remaining(rem_items: list[XrtIdxJob], reason, results: XrtResMap) -> XrtResMap:
    if (rem_items is None):
        return results
    else:
        item = head(rem_items)
        idx = al_at(item, 0)
        err_res = [1, "", ("[FAIL] wave job wrapper died without reporting a result: " + str(reason) + "\n"), 0]
        return xrt_fail_remaining(tail(rem_items), reason, map_put(results, idx, err_res))

# Coordinator loop collecting OS-thread worker results and monitor DOWN notices while feeding queued jobs.
# !caps: !actors
def xrt_wave_coord_loop(rem_items: list[XrtIdxJob], pending: int, results: XrtResMap, active: XrtActiveMap, live: XrtPidSet) -> tuple[XrtResMap, XrtPidSet]:
    if (pending <= 0):
        return (results, live)
    else:
        ev = (
            lambda __xar_m:
                (
                    (lambda wpid, idx, res: [sym("done"), wpid, idx, res])(__xar_m[1], __xar_m[2], __xar_m[3])
                    if ((isinstance(__xar_m, list) and len(__xar_m) == 4 and al_equal(__xar_m[0], sym("xrt-done")) and True and True and True) and (lambda wpid, idx, res: (wpid in live))(__xar_m[1], __xar_m[2], __xar_m[3]))
                    else (
                        (lambda wpid, reason: [sym("down"), wpid, reason])(head(tail(__xar_m)), head(tail(tail(__xar_m))))
                        if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda wpid, reason: (wpid in live))(head(tail(__xar_m)), head(tail(tail(__xar_m)))))
                        else None
                    )
                )
        )(recv())
        if al_eq(al_at(ev, 0), sym("done")):
            wpid = al_at(ev, 1)
            idx = al_at(ev, 2)
            res = al_at(ev, 3)
            results1 = map_put(results, idx, res)
            active1 = (map_del(active, wpid) if (wpid in active) else active)
            if (rem_items is None):
                send(wpid, None)
                return xrt_wave_coord_loop(None, al_wrap((pending - 1)), results1, active1, live)
            else:
                nxt = head(rem_items)
                send(wpid, nxt)
                return xrt_wave_coord_loop(tail(rem_items), pending, results1, map_put(active1, wpid, nxt), live)
        else:
            wpid = al_at(ev, 1)
            reason = al_at(ev, 2)
            live1 = map_del(live, wpid)
            if (not (wpid in active)):
                return xrt_wave_coord_loop(rem_items, pending, results, active, live1)
            else:
                item = active.get(wpid)
                idx = al_at(item, 0)
                err_res = [1, "", ("[FAIL] wave job wrapper died without reporting a result: " + str(reason) + "\n"), 0]
                results1 = map_put(results, idx, err_res)
                active1 = map_del(active, wpid)
                pending1 = al_wrap((pending - 1))
                if ((pending1 <= 0) and pairp(rem_items)):
                    return (xrt_fail_remaining(rem_items, reason, results1), live1)
                else:
                    return xrt_wave_coord_loop(rem_items, pending1, results1, active1, live1)

# Drain remaining worker monitor DOWN notices so none leak into subsequent wave calls.
# !caps: !actors
def xrt_drain_downs(live: XrtPidSet):
    if (al_len(live) <= 0):
        return None
    else:
        wpid = (
            lambda __xar_m:
                (
                    (lambda p: p)(head(tail(__xar_m)))
                    if ((is_pair(__xar_m) and al_equal(head(__xar_m), sym("down")) and (is_pair(tail(__xar_m)) and True and (is_pair(tail(tail(__xar_m))) and True and (tail(tail(tail(__xar_m))) is None)))) and (lambda p: (p in live))(head(tail(__xar_m))))
                    else None
                )
        )(recv())
        return xrt_drain_downs(map_del(live, wpid))

# Replay indexed actor-pool results 0..total-1 in deterministic submission order into runner state.
# !caps: (!io !fs !try)
def xrt_record_actor_results(st: XrtState, jobs: list[XrtJob], idx: int, results: XrtResMap) -> XrtState:
    if (jobs is None):
        return st
    else:
        j = head(jobs)
        raw = (results.get(idx) if (idx in results) else None)
        r = (raw if (not (raw is None)) else [1, "", "[FAIL] wave job produced no result\n", 0])
        comb = xrt_combine_output(al_at(r, 1), al_at(r, 2))
        sec_str = (str(al_div(al_at(r, 3), 1000)) + "s")
        st2 = xrt_record_step(st, al_at(j, 1), comb, al_at(r, 0), sec_str, al_at(j, 2))
        return xrt_record_actor_results(st2, tail(jobs), al_wrap((idx + 1)), results)

# Clamp a wave worker count to 1..64 so high -j values are not artificially capped to 16 on Wave 1.
def xrt_clamp_wave_jobs(n) -> int:
    if (not numberp(n)):
        return 1
    elif (n < 1):
        return 1
    elif (n > 64):
        return 64
    else:
        return n

# Identify known multi-second Wave 1 and example jobs so LPT scheduling dispatches them first to minimize straggler tails.
# local
def xrt_heavy_job_p(label: str) -> bool:
    return (
        al_equal(label, "air-m6-selfhost") or
        (
            al_equal(label, "air-m4b-selftest") or
            (
                al_equal(label, "air-m5b-selftest") or
                (
                    al_equal(label, "alien-fmt --check") or
                    (
                        al_equal(label, "alien-ir-verify --self-test") or
                        (
                            al_equal(label, "cli-flag-handling") or
                            (
                                al_equal(label, "air-m3-selftest") or
                                (
                                    al_equal(label, "air-m4b-jit-selftest") or
                                    (
                                        al_equal(label, "air-m6-features") or
                                        (
                                            al_equal(label, "alien-s-selftest") or
                                            (
                                                al_equal(label, "alien-s-num-selftest") or
                                                (
                                                    al_equal(label, "sync-doc-links --check") or
                                                    (
                                                        al_equal(label, "stage0_vm --self-test") or
                                                        (
                                                            al_equal(label, "alien-opt --self-test") or
                                                            (
                                                                al_equal(label, "alien-render --self-test") or
                                                                (
                                                                    al_equal(label, "alien-verify --self-test") or
                                                                    (
                                                                        al_equal(label, "run_sanitizers_test") or
                                                                        (
                                                                            al_equal(label, "fuzz_opt_parity (bounded)") or
                                                                            (
                                                                                al_equal(label, "p12-typefacts") or
                                                                                (
                                                                                    al_equal(label, "example: remote_jit_tcp.aln") or
                                                                                    (al_equal(label, "example: macros_demo.aln") or al_equal(label, "example: tcp_actors.aln"))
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
                )
            )
        )
    )

# Partition indexed wave items into heavy-first LPT dispatch order while keeping original 0-based indices for deterministic replay.
# local
def xrt_prioritize_items(items: list[XrtIdxJob], heavy: list[XrtIdxJob], light: list[XrtIdxJob]) -> list[XrtIdxJob]:
    if (items is None):
        return append(reverse(heavy), reverse(light))
    else:
        it = head(items)
        lbl = al_at(al_at(it, 1), 1)
        if al_truthy(xrt_heavy_job_p(lbl)):
            return xrt_prioritize_items(tail(items), cons(it, heavy), light)
        else:
            return xrt_prioritize_items(tail(items), heavy, cons(it, light))

# Execute a wave of jobs using the monitored OS-thread actor pool with LPT dispatch and deterministic submission-order replay.
# !caps: (!io !fs !exec !actors !try)
def xrt_run_wave_actors(st: XrtState, max_jobs, jobs: list[XrtJob]) -> XrtState:
    if (jobs is None):
        return st
    else:
        mj = xrt_clamp_wave_jobs(max_jobs)
        total, items = xrt_index_jobs(jobs, 0, None)
        dispatch_items = xrt_prioritize_items(items, None, None)
        nw = (mj if (mj < total) else total)
        pids = xrt_spawn_workers(self(), nw, None)
        live0 = xrt_init_live(pids, {})
        rem, pend, active = xrt_dispatch_init(pids, dispatch_items, 0, {})
        res_map, live_rem = xrt_wave_coord_loop(rem, pend, {}, active, live0)
        _drain = xrt_drain_downs(live_rem)
        return xrt_record_actor_results(st, jobs, 0, res_map)

# Execute a wave of jobs with bounded concurrency (delegating pure-cmd waves to sh/run-parallel).
# !caps: (!io !fs !exec !actors !try)
def xrt_run_wave(st: XrtState, max_jobs, jobs: list[XrtJob]) -> XrtState:
    if (jobs is None):
        return st
    elif al_truthy(xrt_all_cmd_jobs_p(jobs)):
        mj = xrt_cap16((max_jobs if numberp(max_jobs) else 1))
        specs = xrt_jobs_to_sh_specs(jobs, None)
        results = sh.run_parallel(mj, specs)
        return xrt_record_sh_results(st, jobs, results)
    else:
        return xrt_run_wave_actors(st, max_jobs, jobs)

# Collect xa_*.aln files from tool shard subdirectories under tools/ (excluding cli, scripts, bootstrap, ci).
# local
# !caps: !fs-ro
def xrt_tool_shard_files_loop(repo_root, tools_abs, entries, acc):
    if (entries is None):
        return acc
    else:
        e = head(entries)
        if (al_equal(e, ".") or
            al_equal(e, "..") or
            al_truthy(s.starts_with(e, ".")) or
            al_equal(e, "cli") or
            al_equal(e, "scripts") or
            al_equal(e, "bootstrap") or
            al_equal(e, "ci")):
            return xrt_tool_shard_files_loop(repo_root, tools_abs, tail(entries), acc)
        else:
            sub_abs = sh.path_join(tools_abs, e)
            if al_truthy(sh.dir_p(sub_abs)):
                rel_dir = ("tools/" + e)
                return xrt_tool_shard_files_loop(repo_root, tools_abs, tail(entries), append(acc, xrt_list_matching_files(repo_root, rel_dir, "xa_", ".aln", None)))
            else:
                return xrt_tool_shard_files_loop(repo_root, tools_abs, tail(entries), acc)

# Discover all xa_*.aln tool shard files across tools/<subdir>/ (excluding tools/cli/).
# local
# !caps: !fs-ro
def xrt_tool_shard_files(repo_root):
    tools_abs = sh.path_join(repo_root, "tools")
    if (not al_truthy(sh.dir_p(tools_abs))):
        return None
    else:
        return xrt_tool_shard_files_loop(repo_root, tools_abs, s.sort_strings(sys_readdir(tools_abs)), None)

# Collect all source files checked by alien-fmt --check (excluding the generated src/xa_compiler_all.aln). The
# stack pillar lib dirs and tool entrypoints listed here are already formatter-clean; lib/dw is not yet.
# !caps: !fs-ro
def xrt_fmt_check_files(repo_root):
    src_fs = xrt_list_matching_files(repo_root, "src", "xa_", ".aln", "xa_compiler_all.aln")
    tool_fs = xrt_list_matching_files(repo_root, "tools", "xa_", ".aln", None)
    tool_shard_fs = xrt_tool_shard_files(repo_root)
    tool_main_fs = [
        "tools/cli/xa_compiler_main.aln",
        "tools/mvc/alien_mvc.aln",
        "tools/ml/alien_serve.aln",
        "tools/os_lean_extract.aln"
    ]
    lib_fs = xrt_list_matching_files(repo_root, "lib", "", ".aln", None)
    ml_fs = xrt_list_matching_files(repo_root, "lib/ml", "", ".aln", None)
    pillar_fs = append(
        xrt_list_matching_files(repo_root, "lib/db", "", ".aln", None),
        xrt_list_matching_files(repo_root, "lib/mvc", "", ".aln", None),
        xrt_list_matching_files(repo_root, "lib/web", "", ".aln", None),
        xrt_list_matching_files(repo_root, "lib/browser", "", ".aln", None),
        xrt_list_matching_files(repo_root, "lib/touch", "", ".aln", None)
    )
    ex_fs = xrt_list_matching_files(repo_root, "examples", "", ".aln", None)
    bench_fs = exp_manifest.xrt_fmt_check_bench_files()
    script_fs = xrt_list_matching_files(repo_root, "tools/scripts", "", ".aln", None)
    test_fs = exp_manifest.xrt_fmt_check_test_files()
    return append(
        src_fs,
        tool_fs,
        tool_shard_fs,
        tool_main_fs,
        lib_fs,
        ml_fs,
        pillar_fs,
        ex_fs,
        bench_fs,
        script_fs,
        test_fs
    )

# Turn pure library rows into ordinary runner command jobs, keeping submission order.
# local
def xrt_lib_cmd_jobs(repo: str, env_pairs, cwd, specs: list[exp_manifest.Xrtlibjobspec], acc: list[XrtJob]) -> list[XrtJob]:
    if (specs is None):
        return reverse(acc)
    else:
        spec = head(specs)
        job = xrt_cmd_job(al_at(spec, 0), "", xrt_aln_script(repo, al_at(spec, 1), al_at(spec, 2)), env_pairs, cwd, None)
        return xrt_lib_cmd_jobs(repo, env_pairs, cwd, tail(specs), cons(job, acc))

# Add the library compression gates after the regular test wave.
def xrt_compression_jobs(cfg):
    repo = cfg.get("repo")
    wd = (repo if al_truthy(cfg.get("need-cd")) else None)
    env = [cons("PATH", cfg.get("script-path"))]
    return xrt_lib_cmd_jobs(repo, env, wd, exp_manifest.xrt_compression_manifest(), None)

# Adds P10-MT1/P11-MT1 multi-target ML and P12-C3 wasm32 optimization checks.
def xrt_mt_ml_jobs(cfg):
    repo = cfg.get("repo")
    wd = (repo if al_truthy(cfg.get("need-cd")) else None)
    env = [cons("PATH", cfg.get("script-path"))]
    return [
        xrt_cmd_job("p10-mt-apple-android-ml", "", xrt_aln_script(repo, "tests/multi_target/p10_mt_apple_android_ml_test.aln", None), env, wd, 300),
        xrt_cmd_job("p11-mt-gpu-fp16-wasm", "", xrt_aln_script(repo, "tests/multi_target/p11_mt_gpu_fp16_wasm_test.aln", None), env, wd, 300),
        xrt_cmd_job("p12-wasm32-opt-w2", "", xrt_aln_script(repo, "tests/multi_target/p12_wasm32_opt_w2_test.aln", None), env, wd, 120),
        xrt_cmd_job("p2b-wasm-diet-speed", "", xrt_aln_script(repo, "tests/multi_target/p2b_wasm_diet_speed_test.aln", None), env, wd, 120),
        xrt_cmd_job("p3-wasm-cfg-loop", "", xrt_aln_script(repo, "tests/multi_target/p3_wasm_cfg_loop_test.aln", None), env, wd, 120),
        xrt_cmd_job("p4-wasm-quotes-dwarf", "", xrt_aln_script(repo, "tests/multi_target/p4_wasm_quotes_dwarf_test.aln", None), env, wd, 120),
        xrt_cmd_job("p5-wasm-par-size", "", xrt_aln_script(repo, "tests/multi_target/p5_wasm_par_size_test.aln", None), env, wd, 120),
        xrt_cmd_job("p6-wasm-exact-liveness-size", "", xrt_aln_script(repo, "tests/multi_target/p6_wasm_exact_liveness_size_test.aln", None), env, wd, 120),
        xrt_cmd_job("p7-wasm-loadx-memlim", "", xrt_aln_script(repo, "tests/multi_target/p7_wasm_loadx_memlim_test.aln", None), env, wd, 120),
        xrt_cmd_job("wasm32-rt-diet", "", xrt_aln_script(repo, "tests/multi_target/wasm32_rt_diet_test.aln", None), env, wd, 180),
        xrt_cmd_job("wasm32-codegen-opt", "", xrt_aln_script(repo, "tests/multi_target/wasm32_codegen_opt_test.aln", None), env, wd, 180),
        xrt_cmd_job("wasm32-simd-2x128", "", xrt_aln_script(repo, "tests/multi_target/wasm32_simd_2x128_test.aln", None), env, wd, 300),
        xrt_cmd_job("native-elf-diet", "", xrt_aln_script(repo, "tests/multi_target/native_elf_diet_test.aln", None), env, wd, 180),
        xrt_cmd_job("wasm32-serial-par-r6", "", xrt_aln_script(repo, "tests/multi_target/wasm32_serial_par_r6_test.aln", None), env, wd, 180),
        xrt_cmd_job("r2-r3-crc32-adler32", "", xrt_aln_script(repo, "tests/multi_target/r2_r3_crc32_adler32_test.aln", None), env, wd, 180),
        xrt_cmd_job("w13a-csp-targets", "", xrt_aln_script(repo, "tests/multi_target/w13a_csp_targets_test.aln", None), env, wd, 300),
        xrt_cmd_job("a64-neon-autovec", "", xrt_aln_script(repo, "tests/multi_target/a64_neon_autovec_test.aln", None), env, wd, 300),
        xrt_cmd_job("a64-scalar-codegen", "", xrt_aln_script(repo, "tests/multi_target/a64_scalar_codegen_test.aln", None), env, wd, 300),
        xrt_cmd_job("a64-branch-mulovf-pairing", "", xrt_aln_script(repo, "tests/multi_target/a64_branch_mulovf_pairing_test.aln", None), env, wd, 300),
        xrt_cmd_job("a64-wasm32-codegen-opt", "", xrt_aln_script(repo, "tests/multi_target/a64_wasm32_codegen_opt_test.aln", None), env, wd, 300),
        xrt_cmd_job("r1-u8-vec-word-copy-fill", "", xrt_aln_script(repo, "tests/multi_target/r1_u8_vec_word_copy_fill_test.aln", None), env, wd, 180),
        xrt_cmd_job("gc-los-nonmoving", "", xrt_aln_script(repo, "tests/multi_target/gc_los_nonmoving_test.aln", None), env, wd, 180),
        xrt_cmd_job("rt-hamt-str-perf", "", xrt_aln_script(repo, "tests/multi_target/rt_hamt_str_perf_test.aln", None), env, wd, 180),
        xrt_cmd_job("rt-gc-num-perf", "", xrt_aln_script(repo, "tests/multi_target/rt_gc_num_perf_test.aln", None), env, wd, 180),
        xrt_cmd_job("rt-scan-strbuf-gc-fastpath", "", xrt_aln_script(repo, "tests/multi_target/rt_scan_strbuf_gc_fastpath_test.aln", None), env, wd, 180),
        xrt_cmd_job("rt-gc-hamt-pvec-speed", "", xrt_aln_script(repo, "tests/multi_target/rt_gc_hamt_pvec_speed_test.aln", None), env, wd, 180),
        xrt_cmd_job("r2-ext-bytes", "", xrt_aln_script(repo, "tests/multi_target/r2_ext_bytes_test.aln", None), env, wd, 180),
        xrt_cmd_job("lib-bss-gc-cap", "", xrt_aln_script(repo, "tests/multi_target/lib_bss_gc_cap_test.aln", None), env, wd, 180),
        xrt_cmd_job("p5-a64-leaf-export", "", xrt_aln_script(repo, "tests/multi_target/p5_a64_leaf_export_test.aln", None), env, wd, 180),
        xrt_cmd_job("p7-leaf-export-parity", "", xrt_aln_script(repo, "tests/multi_target/p7_leaf_export_parity_test.aln", None), env, wd, 180),
        xrt_cmd_job("leaf-cabi", "", xrt_aln_script(repo, "tests/multi_target/leaf_cabi_test.aln", None), env, wd, 180),
        xrt_cmd_job("export-c-zerocopy-cstr", "", xrt_aln_script(repo, "tests/multi_target/export_c_zerocopy_cstr_test.aln", None), env, wd, 180),
        xrt_cmd_job("export-c-mut-bytes", "", xrt_aln_script(repo, "tests/multi_target/export_c_mut_bytes_test.aln", None), env, wd, 180),
        xrt_cmd_job("lib-thread-trim", "", xrt_aln_script(repo, "tests/multi_target/lib_thread_trim_test.aln", None), env, wd, 180),
        xrt_cmd_job("a64-os-size-and-tramp", "", xrt_aln_script(repo, "tests/multi_target/a64_os_size_and_tramp_test.aln", None), env, wd, 180),
        xrt_cmd_job("alien-s-freestanding-core", "", xrt_aln_script(repo, "tests/multi_target/alien_s_freestanding_core_test.aln", None), env, wd, 180),
        xrt_cmd_job("alien-s-freestanding-e2e", "", xrt_aln_script(repo, "tests/multi_target/alien_s_freestanding_e2e_test.aln", None), env, wd, 180),
        xrt_cmd_job("lib-cold-attach-syscall", "", xrt_aln_script(repo, "tests/multi_target/lib_cold_attach_syscall_test.aln", None), env, wd, 180),
        xrt_cmd_job("lib-tc-r15-borrow", "", xrt_aln_script(repo, "tests/multi_target/lib_tc_r15_borrow_test.aln", None), env, wd, 180)
    ]

# Build Wave 1 DWARF debug-info and compiler-maturation jobs in deterministic order.
# local
def xrt_wave1_dwarf_jobs(repo, need_cd, env_s):
    return [
        xrt_mk_job(sym("temp-cmd"), "dwarf-debuginfo (-g)", "", [repo, need_cd, "dwarf", xrt_aln_script(repo, "tests/dwarf_debuginfo_test.aln", None), env_s]),
        xrt_mk_job(sym("temp-cmd"), "p3-dwarf-a64-macho (-g)", "", [
            repo,
            need_cd,
            "p3dwarf",
            xrt_aln_script(repo, "tests/compiler/p3_dwarf_a64_macho_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "p4-dwarf-locals-inlined (-g)", "", [
            repo,
            need_cd,
            "p4dwarf",
            xrt_aln_script(repo, "tests/compiler/p4_dwarf_locals_inlined_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "p5-high-arity-leaf-inline", "", [
            repo,
            need_cd,
            "p5arity",
            xrt_aln_script(repo, "tests/compiler/p5_high_arity_leaf_inline_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "p6-a64-x64-ovf-mv", "", [
            repo,
            need_cd,
            "p6ovfmv",
            xrt_aln_script(repo, "tests/compiler/p6_a64_x64_ovf_mv_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "p5-dwarf-10target-structs (-g)", "", [
            repo,
            need_cd,
            "p5dwarf",
            xrt_aln_script(repo, "tests/compiler/p5_dwarf_10target_structs_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "p6-dwarf-param-ffi-cfi (-g)", "", [
            repo,
            need_cd,
            "p6dwarf",
            xrt_aln_script(repo, "tests/compiler/p6_dwarf_param_ffi_cfi_test.aln", None),
            env_s
        ])
    ]

# Build Wave 1 core, actor, TLS, Alien-S, and AIR selftest jobs in deterministic order.
# local
def xrt_wave1_core_jobs(repo, need_cd, wd, self_exe, script_path, env_s, env_m5b):
    return append(
        xrt_wave1_dwarf_jobs(repo, need_cd, env_s),
        [
            xrt_cmd_job("alien-runner summary-selftest", "", [self_exe, "summary-selftest"], [cons("PATH", script_path), cons("ALIEN_TEST_JOBS", None)], wd, None),
            xrt_mk_job(sym("verify-selftest"), "run_verify --summary-selftest", "", [repo, need_cd, script_path]),
            xrt_mk_job(sym("dup-defs"), "no-duplicate-toplevel-defs", "", repo),
            xrt_cmd_job("cli-flag-handling", "", xrt_aln_script(repo, "tests/t2_cli_flags.aln", None), env_s, wd, None),
            xrt_mk_job(sym("tcp-check"), "tcp-wire-and-mailbox-cap", "", [repo, need_cd, script_path, "wire", "x86-64"]),
            xrt_mk_job(sym("tcp-check"), "tcp-wire-and-mailbox-cap (aarch64)", "", [repo, need_cd, script_path, "wire", "aarch64"]),
            xrt_mk_job(sym("tcp-check"), "tcp-handshake-negative-auth", "", [repo, need_cd, script_path, "auth", "x86-64"]),
            xrt_mk_job(sym("tcp-check"), "tcp-handshake-negative-auth (aarch64)", "", [repo, need_cd, script_path, "auth", "aarch64"]),
            xrt_mk_job(sym("temp-cmd"), "actor-oom-isolation", "", [
                repo,
                need_cd,
                "actoom",
                xrt_aln_script(repo, "tests/act2_oom_check.aln", None),
                [cons("PATH", script_path), cons("TARGET", "x86-64")]
            ]),
            xrt_mk_job(sym("temp-cmd"), "actor-oom-isolation (aarch64)", "", [
                repo,
                need_cd,
                "actoom",
                xrt_aln_script(repo, "tests/act2_oom_check.aln", None),
                [cons("PATH", script_path), cons("TARGET", "aarch64")]
            ]),
            xrt_mk_job(sym("temp-cmd"), "tls-layout-sandbox", "", [repo, need_cd, "tlschk", xrt_aln_script(repo, "tests/rt3_tls_check.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "alien-s-selftest", "", [repo, need_cd, "alien-s", xrt_aln_script(repo, "tests/run_alien_s_selftest.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "alien-s-s2-mmio-test", "", [
                repo,
                need_cd,
                "alien-s-mmio",
                xrt_aln_script(repo, "tests/run_alien_s_s2_mmio_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "alien-s-s2-atomics-test", "", [
                repo,
                need_cd,
                "alien-s-atomics",
                xrt_aln_script(repo, "tests/run_alien_s_s2_atomics_test.aln", None),
                env_s
            ]),
            xrt_cmd_job("alien-s-num-selftest", "", xrt_aln_script(repo, "tests/run_alien_s_num_selftest.aln", ["--use-compiler", "build/alien-compiler"]), env_s, wd, None),
            xrt_cmd_job("alien-s-lean-extract", "", xrt_aln_script(repo, "tests/run_alien_s_lean_extract_test.aln", None), env_s, wd, 180),
            xrt_mk_job(sym("temp-cmd"), "air-selftest", "", [repo, need_cd, "air-st", xrt_aln_script(repo, "tests/run_air_selftest.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "air-m1-selftest", "", [repo, need_cd, "air-m1", xrt_aln_script(repo, "tests/run_air_m1_selftest.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "air-m2-selftest", "", [repo, need_cd, "air-m2", xrt_aln_script(repo, "tests/run_air_m2_selftest.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "air-m3-selftest", "", [repo, need_cd, "air-m3", xrt_aln_script(repo, "tests/run_air_m3_selftest.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "air-m4b-selftest", "", [repo, need_cd, "air-m4b", xrt_aln_script(repo, "tests/run_air_m4b_selftest.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "air-m4b-jit-selftest", "", [
                repo,
                need_cd,
                "air-m4b-jit",
                xrt_aln_script(repo, "tests/run_air_m4b_jit_selftest.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "air-m5a-selftest", "", [repo, need_cd, "air-m5a", xrt_aln_script(repo, "tests/run_air_m5a_selftest.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "air-m5b-selftest", "", [repo, need_cd, "air-m5b", xrt_aln_script(repo, "tests/run_air_m5b_selftest.aln", None), env_m5b]),
            xrt_mk_job(sym("temp-cmd"), "air-m6-features", "", [repo, need_cd, "air-m6f", xrt_aln_script(repo, "tests/air_m6_features_test.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "air-m6-selfhost", "", [repo, need_cd, "air-m6s", xrt_aln_script(repo, "tests/air_m6_selfhost.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "p10-autovec-v3", "", [
                repo,
                need_cd,
                "p10-autovec-v3",
                xrt_aln_script(repo, "tests/compiler/p10_autovec_v3_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p10-phi-clo-sroa", "", [
                repo,
                need_cd,
                "p10pcs",
                xrt_aln_script(repo, "tests/compiler/p10_phi_clo_sroa_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p11-ipa-ret-sroa", "", [
                repo,
                need_cd,
                "p11ipa",
                xrt_aln_script(repo, "tests/compiler/p11_ipa_ret_sroa_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p11-autovec-v4-wasm-simd", "", [
                repo,
                need_cd,
                "p11-autovec-v4",
                xrt_aln_script(repo, "tests/compiler/p11_autovec_v4_wasm_simd_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p11-ra-loop-opt", "", [
                repo,
                need_cd,
                "p11rlo",
                xrt_aln_script(repo, "tests/compiler/p11_ra_loop_opt_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p13-slp-divsqrt", "", [
                repo,
                need_cd,
                "p13sds",
                xrt_aln_script(repo, "tests/compiler/p13_slp_divsqrt_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "r16-f64vec-raw-entries", "", [
                repo,
                need_cd,
                "r16fre",
                xrt_aln_script(repo, "tests/compiler/r16_f64vec_raw_entries_airl_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p13-simd-lane-emul", "", [
                repo,
                need_cd,
                "p13sle",
                xrt_aln_script(repo, "tests/compiler/p13_simd_lane_emul_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "x64-sib-vec", "", [
                repo,
                need_cd,
                "x64sibvec",
                xrt_aln_script(repo, "tests/compiler/x64_sib_vec_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "avx2-v4f64", "", [
                repo,
                need_cd,
                "avx2v4f64",
                xrt_aln_script(repo, "tests/compiler/avx2_v4f64_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "w13-x64-edge-table", "", [
                repo,
                need_cd,
                "w13edge",
                xrt_aln_script(repo, "tests/compiler/w13_x64_edge_table_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "avx2-wide-map", "", [
                repo,
                need_cd,
                "avx2wide",
                xrt_aln_script(repo, "tests/compiler/avx2_wide_map_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "w13a-a64-cold-call", "", [
                repo,
                need_cd,
                "w13acsp",
                xrt_aln_script(repo, "tests/compiler/w13a_a64_cold_call_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "w13c-wproof-airl", "", [
                repo,
                need_cd,
                "w13cwp",
                xrt_aln_script(repo, "tests/compiler/w13c_wproof_airl_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "w13c-abi-entry", "", [
                repo,
                need_cd,
                "w13cae",
                xrt_aln_script(repo, "tests/compiler/w13c_abi_entry_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "w13d-sdot", "", [repo, need_cd, "w13dsdot", xrt_aln_script(repo, "tests/compiler/w13d_sdot_test.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "w13d-builtins", "", [
                repo,
                need_cd,
                "w13dbi",
                xrt_aln_script(repo, "tests/compiler/w13d_builtins_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "w13d-contract", "", [
                repo,
                need_cd,
                "w13dfpc",
                xrt_aln_script(repo, "tests/compiler/w13d_contract_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "w13d-fpre-verify", "", [
                repo,
                need_cd,
                "w13dfpre",
                xrt_aln_script(repo, "tests/compiler/w13d_fpre_verify_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p2-rt-shake", "", [
                repo,
                need_cd,
                "p2rtshake",
                xrt_aln_script(repo, "tests/compiler/p2_rt_shake_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p2b-compile-speed-quote", "", [
                repo,
                need_cd,
                "p2bcsq",
                xrt_aln_script(repo, "tests/compiler/p2b_compile_speed_quote_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p2b-native-diet", "", [
                repo,
                need_cd,
                "p2bdiet",
                xrt_aln_script(repo, "tests/compiler/p2b_native_diet_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p3-a64-static-quote", "", [
                repo,
                need_cd,
                "p3a64qs",
                xrt_aln_script(repo, "tests/compiler/p3_a64_static_quote_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "w13b-layout-sites", "", [
                repo,
                need_cd,
                "w13bsite",
                xrt_aln_script(repo, "tests/compiler/w13b_layout_sites_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "w13b-mv-f64-abi", "", [
                repo,
                need_cd,
                "w13bmv",
                xrt_aln_script(repo, "tests/multi_target/w13b_mv_f64_abi_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p12-typefacts", "", [
                repo,
                need_cd,
                "p12tf",
                xrt_aln_script(repo, "tests/compiler/p12_typefacts_debug_compat_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p12-scalar-fp-los", "", [
                repo,
                need_cd,
                "p12sfl",
                xrt_aln_script(repo, "tests/compiler/p12_scalar_fp_los_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p12-compile-speed-inliner", "", [
                repo,
                need_cd,
                "p12csi",
                xrt_aln_script(repo, "tests/compiler/p12_compile_speed_inliner_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "mt6-licm-remat", "", [
                repo,
                need_cd,
                "mt6lr",
                xrt_aln_script(repo, "tests/compiler/mt6_licm_remat_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p8-struct-inline", "", [
                repo,
                need_cd,
                "p8si",
                xrt_aln_script(repo, "tests/compiler/p8_struct_inline_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p9-sroa-inline", "", [repo, need_cd, "p9si", xrt_aln_script(repo, "tests/compiler/p9_sroa_inline_test.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "r16-fbip-if-join-airl", "", [
                repo,
                need_cd,
                "r16fbip",
                xrt_aln_script(repo, "tests/compiler/r16_fbip_if_join_airl_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "t14-vecn-bce-airl", "", [
                repo,
                need_cd,
                "t14bce",
                xrt_aln_script(repo, "tests/compiler/t14_vecn_bce_airl_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "t18c-fbip-join-airl", "", [
                repo,
                need_cd,
                "t18cfb",
                xrt_aln_script(repo, "tests/compiler/t18c_fbip_join_airl_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "t21c-bce-airl", "", [
                repo,
                need_cd,
                "t21cbce",
                xrt_aln_script(repo, "tests/compiler/t21c_bce_airl_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p8-loop-opt", "", [repo, need_cd, "p8lo", xrt_aln_script(repo, "tests/compiler/p8_loop_opt_test.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "p9-loop-v2", "", [repo, need_cd, "p9lv2", xrt_aln_script(repo, "tests/compiler/p9_loop_v2_test.aln", None), env_s]),
            xrt_mk_job(sym("temp-cmd"), "r16-bce-window-airl", "", [
                repo,
                need_cd,
                "r16bw",
                xrt_aln_script(repo, "tests/compiler/r16_bce_window_airl_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "u8-vec-blit-2d", "", [
                repo,
                need_cd,
                "u8blit2d",
                xrt_aln_script(repo, "tests/compiler/u8_vec_blit_2d_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "bytes-find-html-special", "", [
                repo,
                need_cd,
                "htmlspc",
                xrt_aln_script(repo, "tests/compiler/bytes_find_html_special_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p3-par-o2-a64-xao", "", [
                repo,
                need_cd,
                "p3t4",
                xrt_aln_script(repo, "tests/compiler/p3_par_o2_a64_xao_test.aln", None),
                env_s
            ]),
            xrt_mk_job(sym("temp-cmd"), "p4-modcache-macho", "", [
                repo,
                need_cd,
                "p4t3",
                xrt_aln_script(repo, "tests/compiler/p4_modcache_macho_test.aln", None),
                env_s
            ])
        ]
    )

# Build Wave 1 tail compiler hardening and microarchitecture verification jobs in deterministic order.
# local
def xrt_wave1_core_tail_jobs(repo, need_cd, env_s):
    return [
        xrt_mk_job(sym("temp-cmd"), "p5-diag-macro-link", "", [
            repo,
            need_cd,
            "p5t4",
            xrt_aln_script(repo, "tests/compiler/p5_diag_macro_link_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "p6-warn-zero-waiver-xao-dbg", "", [
            repo,
            need_cd,
            "p6t4",
            xrt_aln_script(repo, "tests/compiler/p6_warn_zero_waiver_xao_dbg_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "p7-alien-link-dbg-parity", "", [
            repo,
            need_cd,
            "p7t3",
            xrt_aln_script(repo, "tests/multi_target/p7_alien_link_dbg_parity_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "p7-headroom-warn-unreach", "", [
            repo,
            need_cd,
            "p7t4",
            xrt_aln_script(repo, "tests/compiler/p7_headroom_warn_unreach_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "m8-opt-diff-fuzz", "", [
            repo,
            need_cd,
            "m8t2",
            xrt_aln_script(repo, "tests/compiler/m8_opt_diff_fuzz_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "m8-irv-parity-wasm", "", [
            repo,
            need_cd,
            "m8t1",
            xrt_aln_script(repo, "tests/compiler/m8_irv_parity_wasm_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "m8-xao-wasm-stack-warn", "", [
            repo,
            need_cd,
            "m8t3",
            xrt_aln_script(repo, "tests/multi_target/m8_xao_wasm_stack_warn_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "cache-conc-elf-parity", "", [
            repo,
            need_cd,
            "ccelf",
            xrt_aln_script(repo, "tests/multi_target/cache_concurrency_elf_parity_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "p9-a64-lib-simd-ffi", "", [
            repo,
            need_cd,
            "p9a64lib",
            xrt_aln_script(repo, "tests/multi_target/p9_a64_lib_simd_ffi_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "p9-wasm-frame-f64-acr-obj", "", [
            repo,
            need_cd,
            "p9t1",
            xrt_aln_script(repo, "tests/multi_target/p9_wasm_frame_f64_acr_obj_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "m8-simd-copy-bce-a64", "", [
            repo,
            need_cd,
            "m8t4",
            xrt_aln_script(repo, "tests/compiler/m8_simd_copy_bce_a64_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "o2-licm-loopsroa-soundness", "", [
            repo,
            need_cd,
            "o2licmsroa",
            xrt_aln_script(repo, "tests/multi_target/o2_licm_loopsroa_soundness_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "o2-gvn-shl3-gcd-opt", "", [
            repo,
            need_cd,
            "o2gvnshl3",
            xrt_aln_script(repo, "tests/multi_target/o2_gvn_shl3_gcd_opt_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "o2-air-midlevel-opt", "", [
            repo,
            need_cd,
            "o2airmid",
            xrt_aln_script(repo, "tests/multi_target/o2_air_midlevel_opt_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "o2-air-rel-bce-uiv", "", [
            repo,
            need_cd,
            "o2airrelbce",
            xrt_aln_script(repo, "tests/multi_target/o2_air_rel_bce_uiv_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "o2-raw-i64vec-unbox", "", [
            repo,
            need_cd,
            "o2rawi64u",
            xrt_aln_script(repo, "tests/multi_target/o2_raw_i64vec_unbox_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "o2-multi-latch-iv-bce", "", [
            repo,
            need_cd,
            "o2mlivbce",
            xrt_aln_script(repo, "tests/multi_target/o2_multi_latch_iv_bce_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "x64-uarch-codegen", "", [
            repo,
            need_cd,
            "x64uarch",
            xrt_aln_script(repo, "tests/multi_target/x64_uarch_codegen_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "zero-gap-codegen", "", [
            repo,
            need_cd,
            "zerogapcg",
            xrt_aln_script(repo, "tests/multi_target/zero_gap_codegen_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "x64-avx2-u64-loop-vec", "", [
            repo,
            need_cd,
            "x64avx2u64",
            xrt_aln_script(repo, "tests/multi_target/x64_avx2_u64_loop_vec_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "o2-loop-vec-fma-mv", "", [
            repo,
            need_cd,
            "o2lvfmamv",
            xrt_aln_script(repo, "tests/multi_target/o2_loop_vec_fma_mv_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "o2-a64-w256-u64peel-r1w", "", [
            repo,
            need_cd,
            "o2w256u64r1",
            xrt_aln_script(repo, "tests/multi_target/o2_a64_w256_u64peel_r1w_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "r434-frontend-soundness-hygiene", "", [
            repo,
            need_cd,
            "r434fe",
            xrt_aln_script(repo, "tests/compiler/r434_frontend_soundness_hygiene_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "o0-target-gating", "", [
            repo,
            need_cd,
            "o0tgt",
            xrt_aln_script(repo, "tests/compiler/o0_target_gating_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "o1-mv-leaf-abi-r4", "", [
            repo,
            need_cd,
            "o1mvleaf",
            xrt_aln_script(repo, "tests/multi_target/o1_mv_leaf_and_abi_r4_test.aln", None),
            env_s
        ]),
        xrt_mk_job(sym("temp-cmd"), "ra-coalesce-loop-spills", "", [
            repo,
            need_cd,
            "racoal",
            xrt_aln_script(repo, "tests/multi_target/ra_coalesce_loop_spills_test.aln", None),
            env_s
        ])
    ]

# Build Wave 1 tool self-test, stage0, sanitizer, bounded fuzz, formatting, hygiene, and doc-link check jobs in
# deterministic order; alien-ir-verify gets an explicit worker count so it does not oversubscribe the wave.
# local
def xrt_wave1_tool_jobs(cfg, repo, need_cd, wd, aug_path, script_path, env_s, irv_log, fmt_files):
    return [
        xrt_cmd_job("alien-run --self-test", "", ["build/alien-run", "--self-test"], env_s, wd, None),
        xrt_cmd_job("alien-air-eval --self-test", "", ["build/alien-air-eval", "--self-test"], env_s, wd, None),
        xrt_cmd_job("tooling-harness-check", "", xrt_aln_script(repo, "tests/tooling_harness_check.aln", None), env_s, wd, None),
        xrt_mk_job(sym("temp-cmd"), "node-auth-negative", "", [
            repo,
            need_cd,
            "nodeauth",
            xrt_sh_script("tests/node_auth_check.sh", None),
            [cons("PATH", script_path), cons("TARGET", "x86-64")]
        ]),
        xrt_mk_job(sym("temp-cmd"), "node-auth-negative (aarch64)", "", [
            repo,
            need_cd,
            "nodeauth",
            xrt_sh_script("tests/node_auth_check.sh", None),
            [cons("PATH", script_path), cons("TARGET", "aarch64")]
        ]),
        xrt_mk_job(sym("assemble-atomicity"), "assemble-atomicity", "", [repo, cfg.get("make"), aug_path]),
        xrt_mk_job(sym("stage0-map"), "stage0-map-vs-vm", "", repo),
        xrt_mk_job(sym("stage0-vm"), "stage0_vm --self-test", "", [repo, cfg.get("cc"), aug_path]),
        xrt_cmd_job("alien-opt --self-test", "", ["build/alien-opt", "--self-test"], env_s, wd, None),
        xrt_cmd_job("alien-render --self-test", "", ["build/alien-render", "--self-test"], env_s, wd, None),
        xrt_cmd_job("alien --reader-self-test", "", ["build/alien", "--reader-self-test"], env_s, wd, None),
        xrt_cmd_job("alien-ir-verify --self-test", irv_log, ["build/alien-ir-verify", "--self-test", "--jobs", "4"], env_s, wd, None),
        xrt_cmd_job("loop-bce-eq-ct-o2 (x64)", "", [
            "build/alien-ir-verify",
            "--compiler",
            "build/alien-compiler",
            "--file",
            "tests/regress/loop_bce_eq_ct_o2.aln",
            "--ct-check",
            "ct-load-fold:0s",
            "--ct-check",
            "ct-load-fold-ne:0s",
            "--ct-check",
            "ct-load-fold-swap:0s"
        ], env_s, wd, None),
        xrt_cmd_job("loop-bce-eq-ct-o2 (a64)", "", [
            "build/alien-ir-verify",
            "--arch",
            "aarch64",
            "--compiler",
            "build/alien-compiler",
            "--file",
            "tests/regress/loop_bce_eq_ct_o2.aln",
            "--ct-check",
            "ct-load-fold:0s",
            "--ct-check",
            "ct-load-fold-ne:0s",
            "--ct-check",
            "ct-load-fold-swap:0s"
        ], env_s, wd, None),
        xrt_cmd_job("alien-verify --self-test", "", ["build/alien-verify", "--self-test"], env_s, wd, None),
        xrt_cmd_job("alien-fmt --self-test", "", ["build/alien-fmt", "--self-test"], env_s, wd, None),
        xrt_mk_job(sym("fmt-check"), "alien-fmt --check", "", [fmt_files, env_s, wd]),
        xrt_cmd_job("run_sanitizers_test", "", xrt_aln_script(repo, "tests/run_sanitizers_test.aln", None), env_s, wd, 600),
        xrt_cmd_job("fuzz_opt_parity (bounded)", "", xrt_aln_script(repo, "tests/fuzz_opt_parity.aln", ["--per-area", "2", "--batch", "2"]), env_s, wd, 300),
        xrt_cmd_job("check-test-hygiene", "", xrt_aln_script(repo, "tools/scripts/check-test-hygiene.aln", None), env_s, wd, None),
        xrt_cmd_job("render_iteration_gif --check", "", xrt_aln_script(repo, "bench/touch/render_iteration_gif.aln", ["--check"]), env_s, wd, None),
        xrt_cmd_job("sync-doc-links --check", "", xrt_aln_script(repo, "tools/scripts/sync-doc-links.aln", ["--check"]), env_s, wd, None),
        xrt_cmd_job("update-bench-docs --check", "", xrt_aln_script(repo, "tools/scripts/update-bench-docs.aln", ["--check"]), env_s, wd, None)
    ]

# Build the complete Wave 1 fast-check job list with exact parity plus Wave 1/2 scripting suites.
# !caps: !fs-ro
def xrt_wave1_jobs(cfg, irv_log):
    repo = cfg.get("repo")
    need_cd = cfg.get("need-cd")
    wd = (repo if al_truthy(need_cd) else None)
    self_exe = cfg.get("self-exe")
    aug_path = cfg.get("aug-path")
    script_path = cfg.get("script-path")
    env_s = [cons("PATH", script_path)]
    env_m5b = [cons("PATH", script_path), cons("FULL_A64_COMPILER", cfg.get("full-a64"))]
    fmt_files = xrt_fmt_check_files(repo)
    return append(
        xrt_wave1_core_jobs(repo, need_cd, wd, self_exe, script_path, env_s, env_m5b),
        append(
            xrt_wave1_core_tail_jobs(repo, need_cd, env_s),
            append(
                xrt_lib_cmd_jobs(repo, env_s, wd, exp_manifest.xrt_wave1_lib_jobs(), None),
                xrt_wave1_tool_jobs(cfg, repo, need_cd, wd, aug_path, script_path, env_s, irv_log, fmt_files)
            )
        )
    )

# Build the Wave 2 heavy suite job list (alien-test, alien-lean, alien-fuzz) with per-suite sub-job counts and a fresh cookie.
# !caps: !fs-ro
def xrt_wave2_jobs(cfg, test_config, test_jobs, lean_jobs, fuzz_jobs, lean_log):
    repo = cfg.get("repo")
    wd = (repo if al_truthy(cfg.get("need-cd")) else None)
    script_path = cfg.get("script-path")
    tj_str = str(xrt_cap64(test_jobs))
    lj_str = str(xrt_cap16(lean_jobs))
    fj_str = str(xrt_cap16(fuzz_jobs))
    env_s = [cons("PATH", script_path)]
    env_test = [
        cons("PATH", script_path),
        cons("XDG_CONFIG_HOME", test_config),
        cons("ALIEN_XAO_KEY_FILE", ""),
        cons("ALIEN_NODE_COOKIE", sh.rand_hex(24))
    ]
    return [
        xrt_cmd_job("alien-test", "", [
            "build/alien-test",
            "--jobs",
            tj_str,
            "--dir",
            "src",
            "--compiler",
            "build/alien-compiler",
            "--eval",
            "build/alien-eval",
            "--linker",
            "build/alien-link",
            "--cli",
            "build/alien"
        ], env_test, wd, None),
        xrt_cmd_job("alien-lean --self-test", lean_log, ["build/alien-lean", "--self-test", "--jobs", lj_str], env_s, wd, None),
        xrt_cmd_job("alien-fuzz --self-test --ir-verify", "", ["build/alien-fuzz", "--self-test", "--ir-verify", "--jobs", fj_str], env_s, wd, None)
    ]

# Select native Mach-O tests only on the host for which the compiler and tools are built as Mach-O.
# local
# !caps: !exec
def xrt_darwin_arm64_p() -> bool:
    r = sys_exec(["/usr/bin/uname", "-sm"], "")
    return (al_bool(al_num_eq(head(r), 0)) and al_equal(head(tail(r)), "Darwin arm64\n"))

# Run the native phases, the host-independent tool self-tests, and source hygiene instead of executing Linux ELF
# test drivers; the lean and ir-verify logs feed the same verified log reuse as the Linux suite.
# local
# !caps: (!io !fs !exec !try)
def xrt_darwin_test_body(st: XrtState, cfg, lean_log: str, irv_log: str) -> XrtState:
    repo = cfg.get("repo")
    wd = (repo if al_truthy(cfg.get("need-cd")) else None)
    envp = [cons("PATH", cfg.get("script-path"))]
    return xrt_run_serial_list(st, [
        xrt_cmd_job("alien-test (native Mach-O phases)", "", ["build/alien-test"], envp, wd, None),
        xrt_cmd_job("alien-ir-verify --self-test", irv_log, ["build/alien-ir-verify", "--self-test", "--jobs", "4"], envp, wd, None),
        xrt_cmd_job("alien-verify --self-test", "", ["build/alien-verify", "--self-test"], envp, wd, None),
        xrt_cmd_job("alien-lean --self-test", lean_log, ["build/alien-lean", "--self-test", "--jobs", "4"], envp, wd, None),
        xrt_cmd_job("check-test-hygiene", "", xrt_aln_script(repo, "tools/scripts/check-test-hygiene.aln", None), envp, wd, None),
        xrt_mk_job(sym("fmt-check"), "alien-fmt --check", "", [xrt_fmt_check_files(repo), envp, wd]),
        xrt_cmd_job("sync-doc-links --check", "", xrt_aln_script(repo, "tools/scripts/sync-doc-links.aln", ["--check"]), envp, wd, None),
        xrt_cmd_job("update-bench-docs --check", "", xrt_aln_script(repo, "tools/scripts/update-bench-docs.aln", ["--check"]), envp, wd, None)
    ])

# Run Wave 1 and Wave 2 test suites with CPU partitioning (3-way Wave 2 concurrency when jobs >= 6), returning updated runner state.
# !caps: (!io !fs !exec !actors !try)
def xrt_do_linux_test_body(st, cfg, jobs, lean_log, irv_log):
    test_config = sh.mktemp_dir("alien-tcfg")
    if (test_config is None):
        return xrt_record_step(st, "test-config", "failed to create temp XDG_CONFIG_HOME dir\n", 1, "", "")
    else:
        w1 = append(xrt_wave1_jobs(cfg, irv_log), append(xrt_compression_jobs(cfg), xrt_mt_ml_jobs(cfg)))
        st1 = (xrt_run_wave(st, jobs, w1) if (jobs > 1) else xrt_run_serial_list(st, w1))
        st2 = ((
            lambda q:
                (
                    lambda lj:
                        (
                            lambda fj:
                                (
                                    lambda r:
                                        (
                                            lambda tj:
                                                xrt_run_wave(st1, 3, xrt_wave2_jobs(cfg, test_config, tj, lj, fj, lean_log))
                                        )((2 if (r < 2) else r))
                                )((jobs - (lj + fj)))
                        )(lj)
                )((2 if (q < 2) else q))
        )(al_div(jobs, 4)) if (jobs >= 6) else ((
            lambda sj:
                xrt_run_wave(st1, 2, xrt_wave2_jobs(cfg, test_config, sj, sj, sj, lean_log))
        )(al_div(jobs, 2)) if (jobs >= 4) else (xrt_run_wave(st1, 1, xrt_wave2_jobs(cfg, test_config, jobs, jobs, jobs, lean_log)) if (jobs >= 2) else xrt_run_serial_list(st1, xrt_wave2_jobs(cfg, test_config, 1, 1, 1, lean_log)))))
        sh.rm_rf(test_config)
        return st2

# Ordered list of evicted compiler selftest modules matching Makefile COMPILER_SELFTEST_MODULES.
# local
def xrt_compiler_selftest_modules():
    return [
        "tests/compiler/selftest/xa_air_selftest.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_a.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_b.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_c.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_d.aln",
        "tests/compiler/selftest/xa_air_ra_rt_selftest.aln",
        "tests/compiler/selftest/xa_be_x64_selftest_a.aln",
        "tests/compiler/selftest/xa_be_x64_selftest_b.aln",
        "tests/compiler/selftest/xa_be_a64_selftest_a.aln",
        "tests/compiler/selftest/xa_be_a64_selftest_b.aln",
        "tests/compiler/selftest/xa_be_wasm_selftest.aln",
        "tests/compiler/selftest/xa_be_misc_selftest.aln",
        "tests/compiler/selftest/xa_be_leaf_fixtures.aln",
        "tests/compiler/selftest/xa_be_leaf_tests.aln",
        "tests/compiler/selftest/xa_be_leaf_tests_b.aln",
        "tests/compiler/selftest/xa_be_leaf_tests_c.aln",
        "tests/compiler/selftest/xa_acr_selftest.aln"
    ]

# Concatenate `files` relative to `repo` with newline separators into one string.
# local
# !caps: !fs-ro
def xrt_concat_files_loop(repo, files, acc):
    if (files is None):
        joined = string_join(reverse(acc), "\n")
        n = al_len(joined)
        if ((n > 0) and al_num_eq(al_at(joined, al_wrap((n - 1))), 10)):
            return joined
        else:
            return (joined + "\n")
    else:
        return xrt_concat_files_loop(repo, tail(files), cons(read_file(sh.path_join(repo, head(files))), acc))

# Return the mtime (seconds) of `path` via sys-stat, or -1 if absent/unreadable.
# local
# !caps: (!fs-ro !try)
def xrt_path_mtime(path):
    r = xa_try((lambda : sys_stat(path)))
    st = (al_at(r, 1) if al_eq(al_at(r, 0), sym("ok")) else None)
    if (st is None):
        return -1
    else:
        return nth(1, st)

# True when every repo-relative path in `inputs` exists and has mtime strictly older than `bin-mt`.
# local
# !caps: (!fs-ro !try)
def xrt_inputs_older_p(repo, inputs, bin_mt):
    if (inputs is None):
        return True
    else:
        mt = xrt_path_mtime(sh.path_join(repo, head(inputs)))
        if ((mt < 0) or (mt >= bin_mt)):
            return None
        else:
            return xrt_inputs_older_p(repo, tail(inputs), bin_mt)

# True when `st-bin` exists, is executable, and is strictly newer than the compiler and all selftest sources.
# local
# !caps: (!fs-ro !try)
def xrt_selftest_fresh_p(repo, st_bin):
    if (not (al_truthy(sh.file_p(st_bin)) and al_truthy(sh.exec_p(st_bin)))):
        return None
    else:
        bin_mt = xrt_path_mtime(st_bin)
        inputs = cons("build/alien-compiler", cons("src/xa_compiler_all.aln", xrt_compiler_selftest_modules()))
        return (xrt_inputs_older_p(repo, inputs, bin_mt) if (bin_mt > 0) else None)

# Atomically rename src to dst via sys-rename (fails closed if dst is an existing directory).
# local
# !caps: (!fs !try)
def xrt_rename_exact(src, dst):
    r = xa_try((lambda : sys_rename(src, dst)))
    return (al_at(r, 1) if al_eq(al_at(r, 0), sym("ok")) else None)

# Ensure build/alien-compiler-selftest exists and is fresh before compiler selftest waves (atomic Make-free build).
# local
# !caps: (!io !fs !exec !try)
def xrt_ensure_selftest_compiler(st, cfg):
    repo = cfg.get("repo")
    st_bin = sh.path_join(repo, "build/alien-compiler-selftest")
    if al_truthy(xrt_selftest_fresh_p(repo, st_bin)):
        return st
    else:
        bdir = sh.path_join(repo, "build")
        all_src = sh.path_join(repo, "build/xa_compiler_selftest_all.aln")
        tmp_src = sh.mktemp_file(bdir, ".st_all")
        tmp_bin = sh.mktemp_file(bdir, ".st_bin")
        comp = sh.path_join(repo, "build/alien-compiler")
        files = cons("src/xa_compiler_all.aln", xrt_compiler_selftest_modules())
        if ((tmp_src is None) or (tmp_bin is None)):
            if (not (tmp_src is None)):
                sh.rm_rf(tmp_src)
            if (not (tmp_bin is None)):
                sh.rm_rf(tmp_bin)
            return xrt_record_step(st, "build alien-compiler-selftest", ("failed to create temp files under " + bdir), 1, "", "")
        else:
            _ = write_file(tmp_src, xrt_concat_files_loop(repo, files, None))
            res = xrt_exec_in_repo(repo, cfg.get("need-cd"), [cons("PATH", cfg.get("script-path"))], [comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", tmp_src, "--out-elf", tmp_bin])
            if (not al_num_eq(al_at(res, 0), 0)):
                sh.rm_rf(tmp_src)
                sh.rm_rf(tmp_bin)
                return xrt_record_step(st, "build alien-compiler-selftest", ("failed to build " + st_bin + "\n" + al_at(res, 1) + al_at(res, 2)), al_at(res, 0), "", "")
            else:
                cm = sh.exec_cmd(["chmod", "0755", tmp_bin], "")
                ok_cm = al_bool(al_num_eq(al_at(cm, 0), 0))
                ok_s = (xrt_rename_exact(tmp_src, all_src) if al_truthy(ok_cm) else None)
                ok_b = (xrt_rename_exact(tmp_bin, st_bin) if al_truthy(ok_s) else None)
                if al_truthy(ok_b):
                    return st
                else:
                    sh.rm_rf(tmp_src)
                    sh.rm_rf(tmp_bin)
                    return xrt_record_step(st, "build alien-compiler-selftest", ("failed to install " + st_bin + " (exact rename refused or chmod failed)\n" + al_at(cm, 1) + al_at(cm, 2)), 1, "", "")

# Use the native phase dispatcher on Darwin and retain the full Linux suite elsewhere.
# !caps: (!io !fs !exec !actors !try)
def xrt_do_test_body(st, cfg, jobs, lean_log, irv_log):
    st0 = (st if al_truthy(xrt_darwin_arm64_p()) else xrt_ensure_selftest_compiler(st, cfg))
    if al_truthy(xrt_darwin_arm64_p()):
        return xrt_darwin_test_body(st0, cfg, lean_log, irv_log)
    else:
        return xrt_do_linux_test_body(st0, cfg, jobs, lean_log, irv_log)

# Build and execute the six showcase jobs inside a caller-owned private run directory, parallelizing when jobs > 1.
# !caps: (!io !fs !exec !actors !try)
def xrt_run_examples_work(st, cfg, work, jobs):
    repo = cfg.get("repo")
    need_cd = cfg.get("need-cd")
    wd = (repo if al_truthy(need_cd) else None)
    script_path = cfg.get("script-path")
    env_s = [cons("PATH", script_path)]
    ex_jobs = [
        xrt_cmd_job("example: hello_pure.aln", "", ["build/alien", "--strict-types", "--file", "examples/hello_pure.aln", "--run", "demo"], env_s, wd, None),
        xrt_cmd_job("example: macros_demo.aln", "", ["build/alien", "--lib-dir", "lib", "--file", "examples/macros_demo.aln", "--run", "demo"], env_s, wd, None),
        xrt_cmd_job("example: traits_demo.aln", "", [
            "build/alien",
            "--strict-types",
            "--caps",
            "none",
            "--file",
            "examples/traits_demo.aln",
            "--run",
            "main"
        ], env_s, wd, None),
        xrt_cmd_job("example: multicore_actors.aln", "", ["build/alien", "--strict-types", "--file", "examples/multicore_actors.aln", "--run", "demo"], env_s, wd, None),
        xrt_mk_job(sym("ex-remote-jit"), "example: remote_jit_tcp.aln", "", [repo, need_cd, script_path, work]),
        xrt_mk_job(sym("ex-tcp-actors"), "example: tcp_actors.aln", "", [repo, need_cd, script_path, work])
    ]
    if (jobs > 1):
        return xrt_run_wave(st, jobs, ex_jobs)
    else:
        return xrt_run_serial_list(st, ex_jobs)

# Clean example binaries on both passing and failing steps, keeping concurrent runs independent.
# !caps: (!io !fs !exec !actors !try)
def xrt_do_examples_body(st, cfg, jobs):
    work = sh.mktemp_dir("alien-examples")
    if (work is None):
        return xrt_record_step(st, "examples workspace", "failed to create temp dir", 1, "", "")
    else:
        out = xrt_run_examples_work(st, cfg, work, jobs)
        if al_truthy(sh.rm_rf(work)):
            return out
        else:
            return xrt_record_step(out, "examples workspace", ("could not clean " + work), 1, "", "")

# Validate that a string is a decimal number matching ^[0-9]+(\.[0-9]+)?$.
def xrt_dec_num_str_p(txt):
    dot = s.index_of(txt, ".")
    if (dot < 0):
        return s.digits_p(txt)
    else:
        return (
            s.digits_p(al_sub(txt, al_wrap((dot + 1)), al_len(txt)))
            if al_truthy(s.digits_p(al_sub(txt, 0, dot)))
            else None
        )

# Match anchored `^SELF-TEST ALL PASSED in [0-9]+(\.[0-9]+)? ms$` in an alien-lean log.
def xrt_lean_all_passed_line_p(ln):
    pfx = "SELF-TEST ALL PASSED in "
    sfx = " ms"
    return (
        (
            (
                lambda start:
                    (
                        lambda end:
                            (xrt_dec_num_str_p(al_sub(ln, start, end)) if (end > start) else None)
                    )(al_wrap((al_len(ln) - al_len(sfx))))
            )(al_len(pfx))
            if al_truthy(s.ends_with(ln, sfx))
            else None
        )
        if al_truthy(s.starts_with(ln, pfx))
        else None
    )

# Scan lines to check whether any line satisfies xrt-lean-all-passed-line-p.
def xrt_any_lean_all_passed_p(lines):
    if (lines is None):
        return None
    elif al_truthy(xrt_lean_all_passed_line_p(head(lines))):
        return True
    else:
        return xrt_any_lean_all_passed_p(tail(lines))

# Verify that a saved alien-lean log represents a complete, skip-free, passing run eligible for reuse in `all`.
# !caps: (!fs-ro !try)
def xrt_lean_log_reusable_p(log_path):
    rc_path = (log_path + ".rc")
    if (not (al_truthy(xrt_plain_reg_file_p(log_path)) and al_truthy(xrt_plain_reg_file_p(rc_path)))):
        return None
    else:
        rc_raw = sh.read_file_or(rc_path, None)
        if ((rc_raw is None) or (not al_equal(s.trim(rc_raw), "0"))):
            return None
        else:
            body = sh.read_file_or(log_path, None)
            return (
                (
                    (
                        al_bool((not al_truthy(s.contains(body, "[SKIP]")))) and
                        (
                            al_bool((not al_truthy(s.contains(body, "[FAIL]")))) and
                            (
                                al_bool((not al_truthy(s.contains(body, "SELF-TEST FAILED")))) and
                                al_bool((not al_truthy(s.contains(body, "SKIPPED CHECKS"))))
                            )
                        )
                    )
                    if al_truthy(xrt_any_lean_all_passed_p(s.split_lines(body)))
                    else None
                )
                if stringp(body)
                else None
            )

# Verify that a saved alien-ir-verify log represents a clean passing run eligible for reuse in `all`.
# !caps: (!fs-ro !try)
def xrt_irv_log_reusable_p(log_path):
    rc_path = (log_path + ".rc")
    if (not (al_truthy(xrt_plain_reg_file_p(log_path)) and al_truthy(xrt_plain_reg_file_p(rc_path)))):
        return None
    else:
        rc_raw = sh.read_file_or(rc_path, None)
        if ((rc_raw is None) or (not al_equal(s.trim(rc_raw), "0"))):
            return None
        else:
            body = sh.read_file_or(log_path, None)
            return (
                stringp(body) and
                (
                    al_bool((not al_truthy(s.contains(body, "IR-VERIFY FAIL")))) and
                    al_bool((not al_truthy(s.contains(body, "[FAIL]"))))
                )
            )

# Run deps preflight unless ALIEN_DEPS_DONE is set, returning 0 on success or 1 on fatal missing binaries.
# !caps: (!io !fs-ro !exec)
def xrt_ensure_deps(cfg):
    if al_truthy(cfg.get("deps-done")):
        return 0
    else:
        return xrt_run_deps(cfg.get("repo"), cfg.get("aug-path"))

# Run the `test` command: deps preflight, Wave 1 + Wave 2 test suites, and summary.
# !caps: (!io !fs !exec !actors !try)
def xrt_cmd_test(cfg, jobs):
    drc = xrt_ensure_deps(cfg)
    if (not al_num_eq(drc, 0)):
        return drc
    else:
        st = xrt_do_test_body(xrt_new_state(None), cfg, jobs, "", "")
        return head(xrt_summary(st))

# Delegate the opt-in web gate without requiring the compiler self-test or proof tools.
# local
# !caps: (!io !fs-ro !exec)
def xrt_cmd_web(cfg, jobs, opts):
    repo = cfg.get("repo")
    runner = sh.path_join(repo, "build/alien-run")
    script = "tests/web/run_web_tests.aln"
    args = append(
        ["--lib-dir", "lib", script, "--jobs", str(xrt_cap16(jobs))],
        (["--fast"] if al_truthy(opts.get("fast")) else None),
        (["--full"] if al_truthy(opts.get("full")) else None)
    )
    if (not (al_truthy(sh.file_p(runner)) and al_truthy(sh.exec_p(runner)))):
        print_err("[FAIL] web: build/alien-run not found or not executable")
        return 1
    else:
        r = xrt_exec_in_repo(repo, cfg.get("need-cd"), [cons("PATH", cfg.get("script-path"))], cons(runner, args))
        xrt_write_stdout(al_at(r, 1))
        xrt_write_stderr(al_at(r, 2))
        return al_at(r, 0)

# Run the `examples` command: deps preflight, all examples (parallel when jobs > 1), and summary.
# !caps: (!io !fs !exec !actors !try)
def xrt_cmd_examples(cfg, jobs):
    drc = xrt_ensure_deps(cfg)
    if (not al_num_eq(drc, 0)):
        return drc
    else:
        st = xrt_do_examples_body(xrt_new_state(None), cfg, jobs)
        return head(xrt_summary(st))

# Run the `verify` command: deps preflight, bench/verify/run_verify, verify-alien-s-extract, and summary.
# !caps: (!io !fs !exec !try)
def xrt_cmd_verify(cfg):
    drc = xrt_ensure_deps(cfg)
    if (not al_num_eq(drc, 0)):
        return drc
    else:
        job = xrt_mk_job(sym("verify-cmd"), "bench/verify/run_verify", "", [cfg.get("repo"), cfg.get("need-cd"), cfg.get("script-path"), None, None])
        st1 = xrt_run_serial_step(xrt_new_state(None), job)
        as_job = xrt_mk_job(sym("verify-cmd"), "verify-alien-s-extract", "", [cfg.get("repo"), cfg.get("need-cd"), cfg.get("script-path"), ["--alien-s-extract"], None])
        st2 = (
            xrt_record_step(st1, "verify-alien-s-extract", "", 0, "[SKIP] verify-alien-s-extract: lean not found\n", "")
            if (sh.find_lean() is None)
            else xrt_run_serial_step(st1, as_job)
        )
        return head(xrt_summary(st2))

# Run the `all` command: deps once, test + examples + verify with verified log reuse, and summary. Verify runs in
# gate mode (UPDATE_BENCH_DOCS=0) so `make check` never rewrites verif_results.json, SVGs, or Markdown.
# !caps: (!io !fs !exec !actors !try)
def xrt_cmd_all(cfg, jobs):
    drc = xrt_ensure_deps(cfg)
    if (not al_num_eq(drc, 0)):
        return drc
    else:
        vdir = sh.mktemp_dir("alien-vlogs")
        if (vdir is None):
            print_err("FATAL: failed to create verify logs temp dir")
            return 1
        else:
            lean_log = sh.path_join(vdir, "alien_lean_selftest.log")
            irv_log = sh.path_join(vdir, "alien_ir_verify_selftest.log")
            st1 = xrt_do_test_body(xrt_new_state(None), cfg, jobs, lean_log, irv_log)
            st2 = xrt_do_examples_body(st1, cfg, jobs)
            vargs1 = (["--lean-selftest-log", lean_log] if al_truthy(xrt_lean_log_reusable_p(lean_log)) else None)
            vargs2 = (
                append(vargs1, ["--ir-verify-log", irv_log])
                if al_truthy(xrt_irv_log_reusable_p(irv_log))
                else vargs1
            )
            vjob = xrt_mk_job(sym("verify-cmd"), "bench/verify/run_verify", "", [
                cfg.get("repo"),
                cfg.get("need-cd"),
                cfg.get("script-path"),
                vargs2,
                [cons("UPDATE_BENCH_DOCS", "0")]
            ])
            st3 = xrt_run_serial_step(st2, vjob)
            as_job = xrt_mk_job(sym("verify-cmd"), "verify-alien-s-extract", "", [cfg.get("repo"), cfg.get("need-cd"), cfg.get("script-path"), ["--alien-s-extract"], None])
            st4 = (
                xrt_record_step(st3, "verify-alien-s-extract", "", 0, "[SKIP] verify-alien-s-extract: lean not found\n", "")
                if (sh.find_lean() is None)
                else xrt_run_serial_step(st3, as_job)
            )
            sh.rm_rf(vdir)
            return head(xrt_summary(st4))

# Run the `fuzz` command: deps preflight, alien-fuzz --self-test --lean-oracle --ir-verify, and summary.
# !caps: (!io !fs !exec !try)
def xrt_cmd_fuzz(cfg, jobs):
    drc = xrt_ensure_deps(cfg)
    if (not al_num_eq(drc, 0)):
        return drc
    else:
        wd = (cfg.get("repo") if al_truthy(cfg.get("need-cd")) else None)
        env_s = [cons("PATH", cfg.get("script-path"))]
        job = xrt_cmd_job("alien-fuzz --self-test --lean-oracle --ir-verify", "", ["build/alien-fuzz", "--self-test", "--lean-oracle", "--ir-verify", "--jobs", str(xrt_cap16(jobs))], env_s, wd, None)
        st = xrt_run_serial_step(xrt_new_state(None), job)
        return head(xrt_summary(st))

# Scan lines to test whether any line equals exact-str.
def xrt_has_exact_line_p(lines, exact_str):
    if (lines is None):
        return None
    elif al_equal(head(lines), exact_str):
        return True
    else:
        return xrt_has_exact_line_p(tail(lines), exact_str)

# Scan lines to test whether any line starts with pfx.
def xrt_has_prefix_line_p(lines, pfx):
    if (lines is None):
        return None
    elif al_truthy(s.starts_with(head(lines), pfx)):
        return True
    else:
        return xrt_has_prefix_line_p(tail(lines), pfx)

# Test whether line matches `[PASS] <label> (<digits>s)`.
def xrt_pass_dur_line_p(ln, label):
    pfx = ("[PASS] " + label + " (")
    return (
        (
            (lambda mid: s.digits_p(mid))(al_sub(ln, al_len(pfx), al_wrap((al_len(ln) - 2))))
            if al_truthy(s.ends_with(ln, "s)"))
            else None
        )
        if al_truthy(s.starts_with(ln, pfx))
        else None
    )

# Scan lines to test whether any line matches `[PASS] <label> (<digits>s)`.
def xrt_has_pass_dur_line_p(lines, label):
    if (lines is None):
        return None
    elif al_truthy(xrt_pass_dur_line_p(head(lines), label)):
        return True
    else:
        return xrt_has_pass_dur_line_p(tail(lines), label)

# Test whether line matches `[FAIL] <label> (rc=<positive-int>)`.
def xrt_fail_pos_rc_line_p(ln, label):
    pfx = ("[FAIL] " + label + " (rc=")
    return (
        (
            (
                lambda mid:
                    (lambda v: al_bool((not (v is None))))(s.parse_pos_int(mid))
            )(al_sub(ln, al_len(pfx), al_wrap((al_len(ln) - 1))))
            if al_truthy(s.ends_with(ln, ")"))
            else None
        )
        if al_truthy(s.starts_with(ln, pfx))
        else None
    )

# Scan lines to test whether any line matches `[FAIL] <label> (rc=<positive-int>)`.
def xrt_has_fail_pos_rc_line_p(lines, label):
    if (lines is None):
        return None
    elif al_truthy(xrt_fail_pos_rc_line_p(head(lines), label)):
        return True
    else:
        return xrt_has_fail_pos_rc_line_p(tail(lines), label)

# Return the 0-based line index of exact-str in lines, or -1 if not found.
def xrt_line_index(lines, exact_str, idx):
    if (lines is None):
        return -1
    elif al_equal(head(lines), exact_str):
        return idx
    else:
        return xrt_line_index(tail(lines), exact_str, al_wrap((idx + 1)))

# Assert condition ok in summary-selftest, printing a [FAIL] line on mismatch and returning updated fail count.
# !caps: !io
def xrt_st_check(ok, desc, fail):
    if al_truthy(ok):
        return fail
    else:
        print(("[FAIL] summary-selftest: " + desc))
        return al_wrap((fail + 1))

# Run all invalid CLI flag tests against self-exe, verifying exit code 2 and zero arithmetic noise.
# !caps: (!io !exec)
def xrt_st_bad_cli_loop(self_exe, cases, fail):
    if (cases is None):
        return fail
    else:
        c = head(cases)
        desc = head(c)
        argv = cons(self_exe, tail(c))
        res = sh.exec_cmd(argv, "")
        rc = al_at(res, 0)
        comb = xrt_combine_output(al_at(res, 1), al_at(res, 2))
        __th_1 = fail
        __th_2 = xrt_st_check(al_bool(al_num_eq(rc, 2)), ("'" + desc + "' must exit 2 (got " + str(rc) + ")"), __th_1)
        __th_3 = xrt_st_check((
            al_bool((not al_truthy(s.contains(comb, "Illegal number")))) and
            al_bool((not al_truthy(s.contains(comb, "integer expression"))))
        ), ("no arithmetic noise for '" + desc + "'"), __th_2)
        return xrt_st_bad_cli_loop(self_exe, tail(cases), __th_3)

# Run summary-selftest Cases 1-3 covering serial clean, skip-aware, and failing step accounting.
# local
# !caps: (!io !fs !exec !try)
def xrt_st_serial_cases(f):
    s1a = xrt_run_serial_step(xrt_new_state(True), xrt_cmd_job("fake-clean", "", ["/bin/sh", "-c", "echo ok"], None, None, None))
    r1 = xrt_summary(s1a)
    l1 = s.split_lines(xrt_captured_text(tail(r1)))
    f0 = xrt_st_check(xrt_has_exact_line_p(l1, "[PASS] fake-clean"), "case1 clean PASS", f)
    f1 = xrt_st_check(xrt_has_exact_line_p(l1, "all steps passed (0 checks skipped)"), "case1 clean headline", f0)
    f2 = xrt_st_check(al_bool(al_num_eq(head(r1), 0)), "case1 clean rc", f1)
    s2a = xrt_run_serial_step(xrt_new_state(True), xrt_cmd_job("fake-ir", "", ["/bin/sh", "-c", "echo \"IR-VERIFY PASS (1 ms): elf_vs_gas=SKIPPED(objdump not found)\""], None, None, None))
    s2b = xrt_run_serial_step(s2a, xrt_cmd_job("fake-skip", "", [
        "/bin/sh",
        "-c",
        "echo \"  [SKIP] a check: node not found\"; echo \"  [SKIP] b check: as not found\""
    ], None, None, None))
    r2 = xrt_summary(s2b)
    l2 = s.split_lines(xrt_captured_text(tail(r2)))
    f3 = xrt_st_check(xrt_has_prefix_line_p(l2, "[PASS-WITH-SKIPS] fake-ir (1 skipped: objdump"), "case2 ir skip not PASS", f2)
    f4 = xrt_st_check(al_bool((not al_truthy(xrt_has_prefix_line_p(l2, "[PASS] fake-ir")))), "case2 ir plain PASS absent", f3)
    f5 = xrt_st_check(xrt_has_prefix_line_p(l2, "[PASS-WITH-SKIPS] fake-skip (2 skipped: as, node"), "case2 count and tools", f4)
    f6 = xrt_st_check(xrt_has_prefix_line_p(l2, "SKIPPED: 3 skipped check(s) in 2 step(s)"), "case2 SKIPPED list", f5)
    f7 = xrt_st_check(xrt_has_prefix_line_p(l2, "PASSED-WITH-SKIPS: "), "case2 final headline", f6)
    f8 = xrt_st_check(al_bool((not al_truthy(xrt_has_prefix_line_p(l2, "all steps passed")))), "case2 no plain all-passed", f7)
    f9 = xrt_st_check(al_bool(al_num_eq(head(r2), 0)), "case2 skip rc must stay 0", f8)
    s3a = xrt_run_serial_step(xrt_new_state(True), xrt_cmd_job("fake-bad", "", ["/bin/sh", "-c", "exit 3"], None, None, None))
    r3 = xrt_summary(s3a)
    l3 = s.split_lines(xrt_captured_text(tail(r3)))
    f10 = xrt_st_check(xrt_has_exact_line_p(l3, "[FAIL] fake-bad (rc=3)"), "case3 fail line", f9)
    return xrt_st_check(al_bool(al_num_eq(head(r3), 1)), "case3 fail rc", f10)

# Run summary-selftest Cases 3b-3e covering dup-defs-check on clean, duplicate, multiline-literal, and unterminated trees.
# local
# !caps: (!io !fs)
def xrt_st_dup_defs_cases(dd_root, dd_tools, dd_src, f):
    _m1 = sh.mkdir_p(dd_tools)
    _m2 = sh.mkdir_p(dd_src)
    _w1 = write_file(sh.path_join(dd_tools, "t.aln"), "(def a (x) 1)\n(defun b () 1)\n")
    _w2 = write_file(sh.path_join(dd_src, "xa_a.aln"), "(def q () 1)\n")
    _w3 = write_file(sh.path_join(dd_src, "xa_b.aln"), "(def r () 2)\n")
    _w4 = write_file(sh.path_join(dd_src, "xa_compiler_all.aln"), "(def q () 1)\n(def r () 2)\n")
    dd1 = xrt_dup_defs_check(dd_root)
    f12 = xrt_st_check(al_bool(al_num_eq(al_at(dd1, 0), 0)), "case3b dup_defs_check rejected a clean tree", f)
    _w5 = write_file(sh.path_join(dd_tools, "t.aln"), "(def a (x) 1)\n(defun b () 1)\n(defmacro a (y) 2)\n")
    dd2 = xrt_dup_defs_check(dd_root)
    f13 = xrt_st_check(al_bool((not al_num_eq(al_at(dd2, 0), 0))), "case3b dup_defs_check missed a def/defmacro repeat in tools/", f12)
    _w6 = write_file(sh.path_join(dd_tools, "t.aln"), "(def (g a) ((x a)) -> a x)\n(defun-local g (x) x)\n")
    dd2b = xrt_dup_defs_check(dd_root)
    f13b = xrt_st_check(al_bool((not al_num_eq(al_at(dd2b, 0), 0))), "case3b dup_defs_check missed generic def / defun-local repeat in tools/", f13)
    _w6b = write_file(sh.path_join(dd_tools, "t.aln"), "(def (g a) ((x a)) -> a x)\n")
    _w7 = write_file(sh.path_join(dd_src, "xa_b.aln"), "(def r () 2)\n(defun q () 2)\n")
    dd3 = xrt_dup_defs_check(dd_root)
    f14a = xrt_st_check(al_bool((not al_num_eq(al_at(dd3, 0), 0))), "case3b dup_defs_check missed a cross-module repeat in src/", f13b)
    _w7b = write_file(sh.path_join(dd_src, "xa_b.aln"), "(def (q a) ((x a)) -> a x)\n")
    dd3b = xrt_dup_defs_check(dd_root)
    f14 = xrt_st_check(al_bool((not al_num_eq(al_at(dd3b, 0), 0))), "case3b dup_defs_check missed a generic cross-module repeat in src/", f14a)
    _w7c = write_file(sh.path_join(dd_src, "xa_b.aln"), "(def r () 2)\n")
    dd_embed = (";; payload whose column-0 lines are string bytes\n" + "(def xa-c-embed () -> str\n" + "  \"(def q () 1)\n" + "(defun r () \\\"x\\\")\n" + "(def s () \\\"(\\\")\")\n" + ";; |bar| in a comment: \"quote\n" + "(def xa-c-sym () '|a\n" + "(def q () 2)|)\n" + "(def xa-c-after () 1)\n")
    _w7d = write_file(sh.path_join(dd_src, "xa_c.aln"), dd_embed)
    dd3c = xrt_dup_defs_check(dd_root)
    f14c = xrt_st_check(al_bool(al_num_eq(al_at(dd3c, 0), 0)), "case3c dup_defs_check counted text inside a multi-line literal", f14)
    _w7e = write_file(sh.path_join(dd_src, "xa_c.aln"), (dd_embed + "(def q () 9)\n"))
    dd3d = xrt_dup_defs_check(dd_root)
    f14d = xrt_st_check((s.contains(al_at(dd3d, 1), "\nq\n") if (not al_num_eq(al_at(dd3d, 0), 0)) else None), "case3d dup_defs_check missed a repeat after a multi-line literal", f14c)
    _w7f = write_file(sh.path_join(dd_src, "xa_c.aln"), "(def xa-c-bad () \"never closed\n(def q () 1)\n")
    dd3e = xrt_dup_defs_check(dd_root)
    f14e = xrt_st_check((
        s.contains(al_at(dd3e, 1), "unterminated string")
        if (not al_num_eq(al_at(dd3e, 0), 0))
        else None
    ), "case3e dup_defs_check accepted a file that ends inside a string literal", f14d)
    _w7g = write_file(sh.path_join(dd_src, "xa_c.aln"), dd_embed)
    return f14e

# Run summary-selftest Cases 4-6b covering parallel wave throttling, ordering, LOG_SAVE_PATH, failures, SIGKILL, and mixed actors.
# local
# !caps: (!io !fs !exec !actors !try)
def xrt_st_wave_cases(tdir, dd_root, dd_src, f):
    p4_log = sh.path_join(tdir, "p4.log")
    s4a = xrt_run_wave(xrt_new_state(True), 2, [
        xrt_cmd_job("fake-p1", "", ["/bin/sh", "-c", "sleep 0.25 2>/dev/null || true; echo ok1"], None, None, None),
        xrt_cmd_job("fake-p2", "", [
            "/bin/sh",
            "-c",
            "sleep 0.1 2>/dev/null || true; echo \"IR-VERIFY PASS (1 ms): elf_vs_gas=SKIPPED(objdump not found)\""
        ], None, None, None),
        xrt_cmd_job("fake-p3", "", [
            "/bin/sh",
            "-c",
            "echo \"  [SKIP] a check: node not found\"; echo \"  [SKIP] b check: as not found\""
        ], None, None, None),
        xrt_cmd_job("fake-p4", p4_log, ["/bin/sh", "-c", "echo saved-line; exit 0"], None, None, None)
    ])
    r4 = xrt_summary(s4a)
    l4 = s.split_lines(xrt_captured_text(tail(r4)))
    i4a = xrt_line_index(l4, ">>> fake-p1", 0)
    i4b = xrt_line_index(l4, ">>> fake-p2", 0)
    i4c = xrt_line_index(l4, ">>> fake-p3", 0)
    i4d = xrt_line_index(l4, ">>> fake-p4", 0)
    f15 = xrt_st_check(xrt_has_pass_dur_line_p(l4, "fake-p1"), "case4 wave clean PASS", f)
    f16 = xrt_st_check(xrt_has_prefix_line_p(l4, "[PASS-WITH-SKIPS] fake-p2 (1 skipped: objdump"), "case4 wave ir skip", f15)
    f17 = xrt_st_check(xrt_has_prefix_line_p(l4, "[PASS-WITH-SKIPS] fake-p3 (2 skipped: as, node"), "case4 wave two skips", f16)
    f18 = xrt_st_check(xrt_has_pass_dur_line_p(l4, "fake-p4"), "case4 wave throttled 4th job", f17)
    f19 = xrt_st_check(xrt_has_prefix_line_p(l4, "SKIPPED: 3 skipped check(s) in 2 step(s)"), "case4 wave SKIPPED list", f18)
    f20 = xrt_st_check(xrt_has_prefix_line_p(l4, "PASSED-WITH-SKIPS: "), "case4 wave final headline", f19)
    f21 = xrt_st_check(al_bool((not al_truthy(xrt_has_prefix_line_p(l4, "all steps passed")))), "case4 wave no plain all-passed", f20)
    f22 = xrt_st_check(al_bool(al_num_eq(head(r4), 0)), "case4 wave skip rc must stay 0", f21)
    f23 = xrt_st_check((
        al_bool((i4a >= 0)) and
        (al_bool((i4b > i4a)) and (al_bool((i4c > i4b)) and al_bool((i4d > i4c))))
    ), "case4 wave ordering broken", f22)
    p4_body = sh.read_file_or(p4_log, None)
    p4_rc = sh.read_file_or((p4_log + ".rc"), None)
    p4_ok = (
        (
            (
                al_equal(s.trim(p4_rc), "0")
                if al_truthy(xrt_has_exact_line_p(s.split_lines(p4_body), "saved-line"))
                else None
            )
            if stringp(p4_rc)
            else None
        )
        if stringp(p4_body)
        else None
    )
    f24 = xrt_st_check(p4_ok, "case4 wave LOG_SAVE_PATH not captured", f23)
    s5a = xrt_run_wave(xrt_new_state(True), 3, [
        xrt_cmd_job("fake-ok1", "", ["/bin/sh", "-c", "sleep 0.2 2>/dev/null || true; echo ok1"], None, None, None),
        xrt_cmd_job("fake-bad2", "", ["/bin/sh", "-c", "sleep 0.05 2>/dev/null || true; echo boom; exit 3"], None, None, None),
        xrt_cmd_job("fake-ok3", "", ["/bin/sh", "-c", "echo ok3"], None, None, None)
    ])
    r5 = xrt_summary(s5a)
    l5 = s.split_lines(xrt_captured_text(tail(r5)))
    i5a = xrt_line_index(l5, ">>> fake-ok1", 0)
    i5b = xrt_line_index(l5, ">>> fake-bad2", 0)
    i5c = xrt_line_index(l5, ">>> fake-ok3", 0)
    f25 = xrt_st_check(xrt_has_pass_dur_line_p(l5, "fake-ok1"), "case5 ok1", f24)
    f26 = xrt_st_check(xrt_has_exact_line_p(l5, "[FAIL] fake-bad2 (rc=3)"), "case5 bad2", f25)
    f27 = xrt_st_check(xrt_has_pass_dur_line_p(l5, "fake-ok3"), "case5 ok3", f26)
    f28 = xrt_st_check(xrt_has_exact_line_p(l5, "FAILED steps:"), "case5 failed headline", f27)
    f29 = xrt_st_check(al_bool(al_num_eq(head(r5), 1)), "case5 wave fail rc must be 1", f28)
    f30 = xrt_st_check((al_bool((i5a >= 0)) and (al_bool((i5b > i5a)) and al_bool((i5c > i5b)))), "case5 wave ordering broken", f29)
    s6a = xrt_run_wave(xrt_new_state(True), 0, [
        xrt_cmd_job("fake-killed", "", ["/bin/sh", "-c", "kill -9 $$"], None, None, None),
        xrt_cmd_job("fake-ok6", "", ["/bin/sh", "-c", "echo ok6"], None, None, None)
    ])
    r6 = xrt_summary(s6a)
    l6 = s.split_lines(xrt_captured_text(tail(r6)))
    f31 = xrt_st_check(xrt_has_fail_pos_rc_line_p(l6, "fake-killed"), "case6 killed FAIL", f30)
    f32 = xrt_st_check(xrt_has_pass_dur_line_p(l6, "fake-ok6"), "case6 ok PASS", f31)
    f33 = xrt_st_check(al_bool(al_num_eq(head(r6), 1)), "case6 SIGKILLed job rc must be 1", f32)
    _w8 = write_file(sh.path_join(dd_src, "xa_b.aln"), "(def r () 2)\n")
    s6b = xrt_run_wave(xrt_new_state(True), 2, [
        xrt_cmd_job("actor-cmd1", "", ["/bin/sh", "-c", "sleep 0.1 2>/dev/null || true; echo a1"], None, None, None),
        xrt_mk_job(sym("dup-defs"), "actor-dup-clean", "", dd_root),
        xrt_cmd_job("actor-cmd2", "", ["/bin/sh", "-c", "echo a2"], None, None, None)
    ])
    r6b = xrt_summary(s6b)
    l6b = s.split_lines(xrt_captured_text(tail(r6b)))
    i6a = xrt_line_index(l6b, ">>> actor-cmd1", 0)
    i6b = xrt_line_index(l6b, ">>> actor-dup-clean", 0)
    i6c = xrt_line_index(l6b, ">>> actor-cmd2", 0)
    return xrt_st_check((
        (
            (al_bool((i6a >= 0)) and (al_bool((i6b > i6a)) and al_bool((i6c > i6b))))
            if al_truthy(xrt_has_pass_dur_line_p(l6b, "actor-dup-clean"))
            else None
        )
        if al_num_eq(head(r6b), 0)
        else None
    ), "case6b heterogeneous actor wave", f33)

# Run summary-selftest Cases 7-8 covering invalid CLI flags, empty ALIEN_TEST_JOBS, cap16, and result-list mismatches.
# local
# !caps: (!io !fs !exec !try)
def xrt_st_cli_and_accounting_cases(self_exe, f):
    bad_cases = [
        cons("-j ''", ["-j", "", "deps"]),
        cons("--jobs ''", ["--jobs", "", "deps"]),
        cons("-j 0", ["-j", "0", "deps"]),
        cons("-j0", ["-j0", "deps"]),
        cons("-j abc", ["-j", "abc", "deps"]),
        cons("-j huge", ["-j", "100000000000000000000", "deps"]),
        cons("--jobs=", ["--jobs=", "deps"]),
        cons("--jobs 10000", ["--jobs", "10000", "deps"]),
        cons("-j missing", ["-j"]),
        cons("--jobs missing", ["--jobs"]),
        cons("--gc-size abc", ["--gc-size", "abc", "deps"]),
        cons("--gc-thresh -1", ["--gc-thresh", "-1", "deps"]),
        cons("--gc-size=65536", ["--gc-size=65536", "deps"])
    ]
    f35 = xrt_st_bad_cli_loop(self_exe, bad_cases, f)
    r7_env = sh.exec_env([cons("ALIEN_TEST_JOBS", "")], [self_exe, "deps"], "")
    f36 = xrt_st_check(al_bool(al_num_eq(al_at(r7_env, 0), 2)), ("case7 empty ALIEN_TEST_JOBS must exit 2 (got " + str(al_at(r7_env, 0)) + ")"), f35)
    f37 = xrt_st_check((
        al_bool(al_num_eq(xrt_cap16(34), 16)) and
        (
            al_bool(al_num_eq(xrt_cap16(3), 3)) and
            (al_bool(al_num_eq(xrt_cap16(0), 1)) and al_bool(al_num_eq(xrt_cap16(-5), 1)))
        )
    ), "case7 cap16 broken", f36)
    probe_jobs = [xrt_cmd_job("expected", "", None, None, None, None)]
    probe_results = [["wrong", 0, "", "", 0]]
    probe_state = xrt_new_state(True)
    return xrt_st_check((
        al_bool(al_num_eq(head(xrt_summary(xrt_record_sh_results(probe_state, probe_jobs, None))), 1)) and
        (
            al_bool(al_num_eq(head(xrt_summary(xrt_record_sh_results(probe_state, probe_jobs, probe_results))), 1)) and
            al_bool(al_num_eq(head(xrt_summary(xrt_record_sh_results(probe_state, None, probe_results))), 1))
        )
    ), "case8 missing, mismatched, or extra results must fail", f37)

# Comprehensive regression test of serial/parallel accounting, dup_defs, SIGKILL, LOG_SAVE_PATH, and CLI exit 2.
# !caps: (!io !fs !exec !actors !try)
def xrt_cmd_summary_selftest(cfg):
    tdir = sh.mktemp_dir("alien-sst")
    if (tdir is None):
        print("[FAIL] summary-selftest: failed to create temp dir")
        return 1
    else:
        self_exe = cfg.get("self-exe")
        dd_root = sh.path_join(tdir, "dd")
        dd_tools = sh.path_join(dd_root, "tools")
        dd_src = sh.path_join(dd_root, "src")
        f1 = xrt_st_serial_cases(0)
        f2 = xrt_st_dup_defs_cases(dd_root, dd_tools, dd_src, f1)
        f3 = xrt_st_wave_cases(tdir, dd_root, dd_src, f2)
        f4 = xrt_st_cli_and_accounting_cases(self_exe, f3)
        sh.rm_rf(tdir)
        if al_num_eq(f4, 0):
            print("[PASS] alien-runner summary-selftest (serial+parallel clean/skip/fail/throttle/SIGKILL/CLI accounting)")
            return 0
        else:
            return 1

# Standalone entrypoint supporting both build/alien-run invocation and native ELF64 compilation.
# !caps: (!io !fs !exec !actors !try)
def xa_cli_main():
    argv = sys_argv()
    prog = ("alien-runner" if (argv is None) else head(argv))
    args = (None if (argv is None) else tail(argv))
    gc_eq_res = xrt_check_raw_gc_eq(args)
    if (not al_truthy(cli.ok_p(gc_eq_res))):
        print_err(tail(gc_eq_res))
        print_err(xrt_usage_text(prog))
        return 2
    else:
        parsed = cli.parse_args(args, xrt_cli_specs())
        if (not al_truthy(cli.ok_p(parsed))):
            print_err(("ERROR: " + tail(parsed)))
            print_err(xrt_usage_text(prog))
            return 2
        else:
            opts = tail(parsed)
            if al_truthy(opts.get("help")):
                print(xrt_usage_text(prog))
                return 0
            else:
                gc_sz_res = xrt_validate_gc_opt("--gc-size", opts.get("gc-size"))
                gc_th_res = xrt_validate_gc_opt("--gc-thresh", opts.get("gc-thresh"))
                if (not al_truthy(cli.ok_p(gc_sz_res))):
                    print_err(tail(gc_sz_res))
                    return 2
                elif (not al_truthy(cli.ok_p(gc_th_res))):
                    print_err(tail(gc_th_res))
                    return 2
                else:
                    pos = opts.get("_pos")
                    if (pairp(pos) and (not (tail(pos) is None))):
                        print_err(("ERROR: unexpected extra argument '" + head(tail(pos)) + "'"))
                        print_err(xrt_usage_text(prog))
                        return 2
                    else:
                        cmd = ("test" if (pos is None) else head(pos))
                        if (not al_truthy(xrt_valid_cmd_p(cmd))):
                            print_err(("ERROR: unknown command '" + cmd + "'"))
                            print_err(xrt_usage_text(prog))
                            return 2
                        else:
                            cfg = xrt_build_config(prog)
                            cli_jobs = opts.get("jobs")
                            jobs_res = (xrt_validate_jobs(cli_jobs) if (not (cli_jobs is None)) else (xrt_validate_jobs(cfg.get("env-jobs")) if al_truthy(cfg.get("has-env-jobs")) else cli.ok(xrt_detect_jobs_with(cfg.get("has-omp-env")))))
                            if (not al_truthy(cli.ok_p(jobs_res))):
                                print_err(tail(jobs_res))
                                return 2
                            else:
                                jobs = tail(jobs_res)
                                if al_equal(cmd, "web"):
                                    return xrt_cmd_web(cfg, jobs, opts)
                                elif (al_truthy(opts.get("fast")) or al_truthy(opts.get("full"))):
                                    print_err("ERROR: --fast and --full are only supported by web")
                                    return 2
                                elif al_equal(cmd, "deps"):
                                    return xrt_run_deps(cfg.get("repo"), cfg.get("aug-path"))
                                elif al_equal(cmd, "summary-selftest"):
                                    return xrt_cmd_summary_selftest(cfg)
                                elif al_equal(cmd, "test"):
                                    return xrt_cmd_test(cfg, jobs)
                                elif al_equal(cmd, "examples"):
                                    return xrt_cmd_examples(cfg, jobs)
                                elif al_equal(cmd, "verify"):
                                    return xrt_cmd_verify(cfg)
                                elif al_equal(cmd, "all"):
                                    return xrt_cmd_all(cfg, jobs)
                                elif al_equal(cmd, "fuzz"):
                                    return xrt_cmd_fuzz(cfg, jobs)
                                else:
                                    print_err(xrt_usage_text(prog))
                                    return 2

