# [Alien pure view (python) | 37 fns, 0 structs | 13 effectful]
# effects: sys-exec=1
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# module acr_qos_affinity

# export: qos-parse-uint, qos-environ-get, qos-read-proc, qos-parse-cpu-list, qos-format-cpu-list, qos-affinity-syscall-nr, qos-get-affinity, qos-thread-affinity, qos-cpu-count, qos-threads, qos-thread-cpu, qos-set-thread-affinity, qos-pin-worker, qos-pin-workers, qos-pin-tool

import result as res

import common_util as _cu

# Parse a non-negative decimal integer at [i, n) of s, returning -1 on an empty, non-digit, or
# oversized (> 12 digits) field; the bound is checked before multiplying, so it never wraps.
# local
def acr_qos_affinity__qos_parse_uint_loop(s: str, i: int, n: int, acc: int) -> int:
    if (i >= n):
        return acc
    elif ((al_at(s, i) >= 48) and (al_at(s, i) <= 57) and (acc < 100000000000)):
        return acr_qos_affinity__qos_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap(((0 if (acc < 0) else acc) * 10)) + al_wrap((al_at(s, i) - 48)))))
    else:
        return -1

# Parse a whole string as a non-negative decimal integer, or -1 when it is malformed or empty.
def acr_qos_affinity__qos_parse_uint(s: str | None) -> int:
    if ((s is None) or al_num_eq(al_len(s), 0)):
        return -1
    else:
        return acr_qos_affinity__qos_parse_uint_loop(s, 0, al_len(s), -1)

# Index of the first NUL byte at or after i in s, or n when none remains.
# local
def acr_qos_affinity__qos_nul_at(s: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    elif al_num_eq(al_at(s, i), 0):
        return i
    else:
        return acr_qos_affinity__qos_nul_at(s, al_wrap((i + 1)), n)

# Scan NUL-separated KEY=VALUE records from i for the exact prefix pfx.
# local
def acr_qos_affinity__qos_environ_scan(env: str, pfx: str, i: int, n: int) -> str | None:
    if (i >= n):
        return None
    else:
        e = acr_qos_affinity__qos_nul_at(env, i, n)
        if al_truthy(string_eq_at(env, i, pfx)):
            return al_sub(env, al_wrap((i + al_len(pfx))), e)
        else:
            return acr_qos_affinity__qos_environ_scan(env, pfx, al_wrap((e + 1)), n)

# Look up one variable in a raw /proc/self/environ image (exact name match), or nil.
def acr_qos_affinity__qos_environ_get(env: str, name: str) -> str | None:
    return acr_qos_affinity__qos_environ_scan(env, (name + "="), 0, al_len(env))

# Largest CPU id and largest CPU count a cpulist may name (Linux NR_CPUS tops out far below).
# local
def acr_qos_affinity__qos_cpu_id_max() -> int:
    return 65535

# Push lo..hi (inclusive, ascending) onto a reversed accumulator.
# local
def acr_qos_affinity__qos_add_range(lo: int, hi: int, acc: list[int]) -> list[int]:
    if (lo > hi):
        return acc
    else:
        return acr_qos_affinity__qos_add_range(al_wrap((lo + 1)), hi, cons(lo, acc))

# Parse one decimal CPU id at [i, n) as (pair value end); value -1 when there is no digit or the id
# exceeds qos-cpu-id-max (checked before each multiply, so accumulation never wraps).
# local
def acr_qos_affinity__qos_cpu_num(s: str, i: int, n: int, acc: int, any: bool) -> tuple[int, int]:
    if ((i < n) and (al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        v = al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48))))
        if (v > acr_qos_affinity__qos_cpu_id_max()):
            return cons(-1, i)
        else:
            return acr_qos_affinity__qos_cpu_num(s, al_wrap((i + 1)), n, v, True)
    else:
        return cons((acc if al_truthy(any) else -1), i)

# Parse comma-separated `a` / `a-b` tokens strictly from i; nil on any malformed token (signs,
# stray bytes, empty fields, reversed ranges) or once more than qos-cpu-id-max + 1 ids accumulate.
# local
def acr_qos_affinity__qos_cpu_tokens(s: str, i: int, n: int, acc: list[int], cnt: int) -> list[int] | None:
    a = acr_qos_affinity__qos_cpu_num(s, i, n, 0, None)
    lo = head(a)
    j = tail(a)
    if (lo < 0):
        return None
    else:
        rng = (al_bool((j < n)) and al_bool(al_num_eq(al_at(s, j), 45)))
        b = (
            acr_qos_affinity__qos_cpu_num(s, al_wrap((j + 1)), n, 0, None)
            if al_truthy(rng)
            else cons(lo, j)
        )
        hi = head(b)
        k = tail(b)
        cnt1 = al_wrap((cnt + al_wrap((al_wrap((hi - lo)) + 1))))
        if ((hi < 0) or (lo > hi) or (cnt1 > al_wrap((acr_qos_affinity__qos_cpu_id_max() + 1)))):
            return None
        elif al_num_eq(k, n):
            return acr_qos_affinity__qos_add_range(lo, hi, acc)
        elif (al_num_eq(al_at(s, k), 44) and (al_wrap((k + 1)) < n)):
            return acr_qos_affinity__qos_cpu_tokens(s, al_wrap((k + 1)), n, acr_qos_affinity__qos_add_range(lo, hi, acc), cnt1)
        else:
            return None

# End of s with trailing newline, carriage return, space, and tab bytes trimmed.
# local
def acr_qos_affinity__qos_trim_end(s: str, n: int) -> int:
    if ((n > 0) and
        (al_num_eq(al_at(s, al_wrap((n - 1))), 10) or
            al_num_eq(al_at(s, al_wrap((n - 1))), 13) or
            al_num_eq(al_at(s, al_wrap((n - 1))), 32) or
            al_num_eq(al_at(s, al_wrap((n - 1))), 9))):
        return acr_qos_affinity__qos_trim_end(s, al_wrap((n - 1)))
    else:
        return n

# Deal a list alternately into two halves.
# local
def acr_qos_affinity__qos_split(xs: list[int], a: list[int], b: list[int]) -> tuple[list[int], list[int]]:
    if (xs is None):
        return cons(a, b)
    else:
        return acr_qos_affinity__qos_split(tail(xs), cons(head(xs), b), a)

# O(n log n) merge sort of an id list (recursion depth is log2 n).
# local
def acr_qos_affinity__qos_msort(xs: list[int]) -> list[int]:
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        p = acr_qos_affinity__qos_split(xs, None, None)
        return _cu.qos_merge(acr_qos_affinity__qos_msort(head(p)), acr_qos_affinity__qos_msort(tail(p)), None)

# Drop adjacent duplicates of an ascending list.
# local
def acr_qos_affinity__qos_dedup(xs: list[int], acc: list[int]) -> list[int]:
    if (xs is None):
        return reverse(acc)
    elif ((not (acc is None)) and al_num_eq(head(xs), head(acc))):
        return acr_qos_affinity__qos_dedup(tail(xs), acc)
    else:
        return acr_qos_affinity__qos_dedup(tail(xs), cons(head(xs), acc))

# Canonical CPU set: ascending with duplicates removed, so procfs readback compares exactly.
# local
def acr_qos_affinity__qos_cpu_set(xs: list[int]) -> list[int]:
    return acr_qos_affinity__qos_dedup(acr_qos_affinity__qos_msort(xs), None)

# Parse a Linux cpulist (`0-3,8,10-11`, trailing newline allowed) into an ascending, duplicate-free
# CPU id list; a malformed list (`-1`, `2x3`, `1--4`, empty fields, reversed ranges) yields nil.
def acr_qos_affinity__qos_parse_cpu_list(s: str) -> list[int]:
    n = acr_qos_affinity__qos_trim_end(s, al_len(s))
    if al_num_eq(n, 0):
        return None
    else:
        r = acr_qos_affinity__qos_cpu_tokens(s, 0, n, None, 0)
        if (r is None):
            return None
        else:
            return acr_qos_affinity__qos_cpu_set(r)

# Render a CPU id list as a comma-separated cpulist accepted by taskset -c.
def acr_qos_affinity__qos_format_cpu_list(cpus: list[int]) -> str:
    return string_join(_cu.join_ints_loop(cpus, None), ",")

# Verified Linux syscall numbers for affinity work: x86-64 203/204/309, AArch64 122/123/168
# (asm-generic); -1 for unknown names or targets. Mirrors xa-acr-rt-qos-syscall-nr in the driver.
def acr_qos_affinity__qos_affinity_syscall_nr(target: str, name: str) -> int:
    if al_eq(target, sym(":x86-64")):
        if al_eq(name, sym(":sched_setaffinity")):
            return 203
        elif al_eq(name, sym(":sched_getaffinity")):
            return 204
        elif al_eq(name, sym(":getcpu")):
            return 309
        else:
            return -1
    elif al_eq(target, sym(":aarch64")):
        if al_eq(name, sym(":sched_setaffinity")):
            return 122
        elif al_eq(name, sym(":sched_getaffinity")):
            return 123
        elif al_eq(name, sym(":getcpu")):
            return 168
        else:
            return -1
    else:
        return -1

# Value of a `Key:\tvalue` line in a /proc status image, or nil when the key is absent.
# local
def acr_qos_affinity__qos_status_field(text: str, key: str) -> str | None:
    pfx = (key + ":")
    p0 = (0 if al_truthy(string_eq_at(text, 0, pfx)) else string_find(text, ("\n" + pfx), 0))
    start = (-1 if (p0 < 0) else (al_len(pfx) if al_num_eq(p0, 0) else al_wrap((p0 + al_wrap((1 + al_len(pfx)))))))
    if (start < 0):
        return None
    else:
        n = al_len(text)
        v0 = _cu.md_left(text, start, n)
        nl = string_find(text, "\n", v0)
        return al_sub(text, v0, (n if (nl < 0) else nl))

# Read a procfs file, or nil when it is missing or vanishes between lookup and read (a thread that
# exited, a missing mount): the read is trapped, so no I/O error escapes the Result API.
# !caps: (!fs-ro !try)
def acr_qos_affinity__qos_read_proc(path: str) -> str | None:
    r = xa_try((lambda : read_file(path)))
    if (vecp(r) and al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1))):
        return al_at(r, 1)
    else:
        return None

# Parse Cpus_allowed_list from a status image into an Ok CPU list, or Err :affinity_unavailable.
# local
def acr_qos_affinity__qos_affinity_of(text: str | None) -> res.Result[list[int], str]:
    v = (None if (text is None) else acr_qos_affinity__qos_status_field(text, "Cpus_allowed_list"))
    if (v is None):
        return res.err(sym(":affinity_unavailable"))
    else:
        cpus = acr_qos_affinity__qos_parse_cpu_list(v)
        if (cpus is None):
            return res.err(sym(":affinity_unavailable"))
        else:
            return res.ok(cpus)

# CPUs this process may run on (sched_getaffinity view honoring cgroup cpusets).
# !caps: (!fs-ro !try)
def acr_qos_affinity__qos_get_affinity() -> res.Result[list[int], str]:
    return acr_qos_affinity__qos_affinity_of(acr_qos_affinity__qos_read_proc("/proc/self/status"))

# CPUs one OS thread of this process may run on, or Err :no_such_thread.
# !caps: (!fs-ro !try)
def acr_qos_affinity__qos_thread_affinity(tid: int) -> res.Result[list[int], str]:
    text = acr_qos_affinity__qos_read_proc(("/proc/self/task/" + str(tid) + "/status"))
    if (text is None):
        return res.err(sym(":no_such_thread"))
    else:
        return acr_qos_affinity__qos_affinity_of(text)

# Number of CPUs usable by this process (affinity mask, then sysfs online list, then 1).
# !caps: (!fs-ro !try)
def acr_qos_affinity__qos_cpu_count() -> int:
    __xar_m = acr_qos_affinity__qos_get_affinity()
    if False:
        return al_len(cpus)
    elif False:
        on = acr_qos_affinity__qos_read_proc("/sys/devices/system/cpu/online")
        n = (0 if (on is None) else al_len(acr_qos_affinity__qos_parse_cpu_list(on)))
        if (n > 0):
            return n
        else:
            return 1
    else:
        return None

# Parse decimal directory names into thread ids, ignoring anything else.
# local
def acr_qos_affinity__qos_tids_of(names: list[str], acc: list[int]) -> list[int]:
    if (names is None):
        return acc
    else:
        v = acr_qos_affinity__qos_parse_uint(head(names))
        return acr_qos_affinity__qos_tids_of(tail(names), (cons(v, acc) if (v > 0) else acc))

# Ascending OS thread ids of this process (main thread, ACR workers, dirty I/O, reactor).
# !caps: (!fs-ro !try)
def acr_qos_affinity__qos_threads() -> list[int]:
    r = xa_try((lambda : sys_readdir("/proc/self/task")))
    if (vecp(r) and al_eq(al_at(r, 0), sym("ok"))):
        return acr_qos_affinity__qos_cpu_set(acr_qos_affinity__qos_tids_of(al_at(r, 1), None))
    else:
        return None

# Index of the last ')' in s (end of the comm field of a stat line), or -1.
# local
def acr_qos_affinity__qos_last_paren(s: str, i: int) -> int:
    if (i < 0):
        return -1
    elif al_num_eq(al_at(s, i), 41):
        return i
    else:
        return acr_qos_affinity__qos_last_paren(s, al_wrap((i - 1)))

# Return the k-th space-separated field of s starting at i, or nil.
# local
def acr_qos_affinity__qos_nth_field(s: str, i: int, n: int, k: int) -> str | None:
    b = _cu.md_left(s, i, n)
    e = string_find(s, " ", b)
    e1 = (n if (e < 0) else e)
    if (b >= n):
        return None
    elif al_num_eq(k, 0):
        return al_sub(s, b, e1)
    else:
        return acr_qos_affinity__qos_nth_field(s, e1, n, al_wrap((k - 1)))

# CPU a thread last ran on (`/proc/self/task/<tid>/stat` field 39, the getcpu view), or -1.
# !caps: (!fs-ro !try)
def acr_qos_affinity__qos_thread_cpu(tid: int) -> int:
    st = acr_qos_affinity__qos_read_proc(("/proc/self/task/" + str(tid) + "/stat"))
    if (st is None):
        return -1
    else:
        rp = acr_qos_affinity__qos_last_paren(st, al_wrap((al_len(st) - 1)))
        if (rp < 0):
            return -1
        else:
            f = acr_qos_affinity__qos_nth_field(st, al_wrap((rp + 1)), al_len(st), 36)
            return acr_qos_affinity__qos_parse_uint(f)

# True when path is a regular file with at least one execute bit (directories never qualify).
# local
# !caps: (!fs-ro !try)
def acr_qos_affinity__qos_exec_file_p(path: str) -> bool:
    r = xa_try((lambda : sys_stat(path)))
    if (vecp(r) and al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1))):
        mode = nth(2, al_at(r, 1))
        return (
            numberp(mode) and
            (al_bool(al_num_eq((mode & 61440), 32768)) and al_bool((not al_num_eq((mode & 73), 0))))
        )
    else:
        return None

# First executable regular taskset among the trusted system bin directories, or nil.
# !caps: (!fs-ro !try)
def acr_qos_affinity__qos_pin_tool() -> str | None:
    if al_truthy(acr_qos_affinity__qos_exec_file_p("/usr/bin/taskset")):
        return "/usr/bin/taskset"
    elif al_truthy(acr_qos_affinity__qos_exec_file_p("/bin/taskset")):
        return "/bin/taskset"
    elif al_truthy(acr_qos_affinity__qos_exec_file_p("/usr/local/bin/taskset")):
        return "/usr/local/bin/taskset"
    else:
        return None

# True when every element of xs is a member of allowed.
# local
def acr_qos_affinity__qos_all_member(xs: list[int], allowed: list[int]) -> bool:
    if (xs is None):
        return True
    elif (member(head(xs), allowed) is None):
        return None
    else:
        return acr_qos_affinity__qos_all_member(tail(xs), allowed)

# Restrict one OS thread to cpus (sched_setaffinity via taskset), verifying the canonical (sorted,
# deduplicated) set through procfs. Errors: :empty_cpu_set, :affinity_unavailable,
# :cpu_not_allowed (outside the container cpuset), :no_such_thread, :pin_tool_missing,
# :pin_denied, :pin_unverified.
# !caps: (!fs-ro !exec !try)
def acr_qos_affinity__qos_set_thread_affinity(tid: int, cpus0: list[int]) -> res.Result[list[int], str]:
    cpus = acr_qos_affinity__qos_cpu_set(cpus0)
    if (cpus is None):
        return res.err(sym(":empty_cpu_set"))
    else:
        __xar_m = acr_qos_affinity__qos_get_affinity()
        if False:
            return res.err(e)
        elif False:
            if (not al_truthy(acr_qos_affinity__qos_all_member(cpus, allowed))):
                return res.err(sym(":cpu_not_allowed"))
            elif al_truthy(res.err_p(acr_qos_affinity__qos_thread_affinity(tid))):
                return res.err(sym(":no_such_thread"))
            else:
                tool = acr_qos_affinity__qos_pin_tool()
                if (tool is None):
                    return res.err(sym(":pin_tool_missing"))
                else:
                    ex = sys_exec([tool, "-p", "-c", acr_qos_affinity__qos_format_cpu_list(cpus), str(tid)], "")
                    if (not al_num_eq(nth(0, ex), 0)):
                        if al_truthy(res.err_p(acr_qos_affinity__qos_thread_affinity(tid))):
                            return res.err(sym(":no_such_thread"))
                        else:
                            return res.err(sym(":pin_denied"))
                    else:
                        __xar_m_2 = acr_qos_affinity__qos_thread_affinity(tid)
                        if False:
                            if al_equal(now, cpus):
                                return res.ok(now)
                            else:
                                return res.err(sym(":pin_unverified"))
                        elif False:
                            return res.err(e)
                        else:
                            return None
        else:
            return None

# Pin one OS thread (an ACR worker) to a single CPU.
# !caps: (!fs-ro !exec !try)
def acr_qos_affinity__qos_pin_worker(tid: int, cpu: int) -> res.Result[int, str]:
    __xar_m = acr_qos_affinity__qos_set_thread_affinity(tid, [cpu])
    if False:
        return res.ok(cpu)
    elif False:
        return res.err(e)
    else:
        return None

# Best-effort restore of saved (tid . original-cpus) affinities after a partial pin failure.
# local
# !caps: (!fs-ro !exec !try)
def acr_qos_affinity__qos_pin_rollback(saved: list[tuple[int, list[int]]]) -> bool:
    if (saved is None):
        return True
    else:
        acr_qos_affinity__qos_set_thread_affinity(head(head(saved)), tail(head(saved)))
        return acr_qos_affinity__qos_pin_rollback(tail(saved))

# Pin each thread in tids round-robin over allowed CPUs. A thread that exits meanwhile is skipped;
# any other error restores every thread already pinned to its original mask and is returned.
# local
# !caps: (!fs-ro !exec !try)
def acr_qos_affinity__qos_pin_loop(tids: list[int], cpus: list[int], all: list[int], acc: list[tuple[int, int]], saved: list[tuple[int, list[int]]]) -> res.Result[list[tuple[int, int]], str]:
    if (tids is None):
        return res.ok(reverse(acc))
    else:
        tid = head(tids)
        cpu = (head(all) if (cpus is None) else head(cpus))
        rest = (tail(all) if (cpus is None) else tail(cpus))
        __xar_m = acr_qos_affinity__qos_thread_affinity(tid)
        if False:
            return acr_qos_affinity__qos_pin_loop(tail(tids), cpus, all, acc, saved)
        elif False:
            __xar_m_2 = acr_qos_affinity__qos_pin_worker(tid, cpu)
            if False:
                return acr_qos_affinity__qos_pin_loop(tail(tids), rest, all, cons(cons(tid, cpu), acc), cons(cons(tid, orig), saved))
            elif False:
                if al_eq(e, sym(":no_such_thread")):
                    return acr_qos_affinity__qos_pin_loop(tail(tids), cpus, all, acc, saved)
                else:
                    acr_qos_affinity__qos_pin_rollback(cons(cons(tid, orig), saved))
                    return res.err(e)
            else:
                return None
        else:
            return None

# Remove one id from an ascending id list.
# local
def acr_qos_affinity__qos_drop_id(xs: list[int], id: int, acc: list[int]) -> list[int]:
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(head(xs), id):
        return acr_qos_affinity__qos_drop_id(tail(xs), id, acc)
    else:
        return acr_qos_affinity__qos_drop_id(tail(xs), id, cons(head(xs), acc))

# Pin every non-main OS thread (ACR scheduler workers plus I/O helpers) to its own allowed CPU,
# returning (tid . cpu) pairs; a failure leaves no thread partially pinned (see qos-pin-loop).
# !caps: (!fs-ro !exec !try)
def acr_qos_affinity__qos_pin_workers() -> res.Result[list[tuple[int, int]], str]:
    __xar_m = acr_qos_affinity__qos_get_affinity()
    if False:
        return res.err(e)
    elif False:
        self_link = sys_readlink("/proc/self")
        main_tid = (-1 if (self_link is None) else acr_qos_affinity__qos_parse_uint(self_link))
        all = acr_qos_affinity__qos_threads()
        tids = (acr_qos_affinity__qos_drop_id(all, main_tid, None) if (main_tid > 0) else (None if (all is None) else tail(all)))
        if (all is None):
            return res.err(sym(":no_such_thread"))
        else:
            return acr_qos_affinity__qos_pin_loop(tids, allowed, allowed, None, None)
    else:
        return None

