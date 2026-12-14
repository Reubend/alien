# [Alien pure view (python) | 128 fns, 0 structs | 41 effectful]
# effects: sys-exec=5, spawn=3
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

# Send one initial job to each spawned actor worker and return remaining queued jobs plus active count.
# !caps: !actors
def xal_dispatch_init[A](pids: list[Pid], jobs: list[A], pending: int):
    if ((pids is None) or (jobs is None)):
        return (jobs, pending)
    else:
        send(head(pids), head(jobs))
        return xal_dispatch_init(tail(pids), tail(jobs), al_wrap((pending + 1)))

# 8a. Parallel Source Content Hashing (keeps 3.5MB+ source strings OFF main thread GC heap!)
# Read a regular source file under xa-try, returning nil on missing, non-regular (dir/FIFO/device), or I/O error.
# !caps: (!fs-ro !try)
def xal_read_input(path: str):
    if (not al_truthy(xal_reg_stat_p(xal_stat_quiet(path)))):
        return None
    else:
        result = xa_try((lambda : read_file(path)))
        if al_eq(al_at(result, 0), sym("ok")):
            return al_at(result, 1)
        else:
            return None

# Stat and read a regular file without !try for worker actor contexts (rejecting directories, FIFOs, and devices).
# !caps: !fs-ro
def xal_read_input_notry(path: str):
    st = sys_stat(path)
    if (not al_truthy(xal_reg_stat_p(st))):
        return None
    else:
        return read_file(path)

# Stat, read, and SHA-256 hash a worker's assigned batch of source files off the main heap.
# !caps: (!fs-ro !try)
def xal_hash_batch_loop(items: list[XalIntstrpair], acc: XalVeclist) -> list[Any]:
    if (items is None):
        return [sym("ok"), reverse(acc)]
    else:
        it = head(items)
        idx = head(it)
        p = tail(it)
        st = xal_stat_quiet(p)
        if (not al_truthy(xal_reg_stat_p(st))):
            return [sym("err"), idx, ("Source file not found or not a regular file: " + p)]
        else:
            sz = head(st)
            mt = head(tail(st))
            src = xal_read_input(p)
            if (src is None):
                return [sym("err"), idx, ("Cannot read source file: " + p)]
            else:
                return xal_hash_batch_loop(tail(items), cons([idx, p, sz, mt, xal_hash16(src)], acc))

# Actor worker entrypoint that hashes a batch of source files and replies to the coordinator.
# !caps: (!fs-ro !actors !try)
def xal_hash_worker_fn(parent: Pid, batch: list[XalIntstrpair]):
    return send(parent, xal_hash_batch_loop(batch, None))

# Prepend an item into bucket bi of a round-robin worker batch vector.
def xal_bucket_add[A](bvec: list[list[A]], bi: int, item: A) -> list[list[A]]:
    return map_put(bvec, bi, cons(item, al_at(bvec, bi)))

# Partition manifest paths round-robin across nw worker buckets for parallel content hashing.
def xal_split_batches_loop(paths: XalStrlist, idx: int, nw: int, bvec: list[list[XalIntstrpair]]) -> list[Any]:
    if (paths is None):
        result = bvec
    else:
        bi = (idx % nw)
        result = xal_split_batches_loop(tail(paths), al_wrap((idx + 1)), nw, xal_bucket_add(bvec, bi, cons(idx, head(paths))))
    assert al_truthy([xal_intstrpair]), "ensures"
    return result

# Allocate a vector of n nil slots to hold worker job buckets.
def xal_make_nil_vec_loop(n: int, acc: list[list[XalIntstrpair]]) -> list[Any]:
    if (n <= 0):
        result = vec(*acc)
    else:
        result = xal_make_nil_vec_loop(al_wrap((n - 1)), cons(None, acc))
    assert al_truthy([xal_intstrpair]), "ensures"
    return result

# Spawn one content-hashing actor per populated bucket.
# !caps: (!fs-ro !actors !try)
def xal_spawn_hash_batches(bvec: list[list[XalIntstrpair]], i: int, nw: int, parent: Pid):
    if (i >= nw):
        return None
    else:
        spawn(xal_hash_worker_fn, [parent, reverse(al_at(bvec, i))])
        return xal_spawn_hash_batches(bvec, al_wrap((i + 1)), nw, parent)

# Merge a worker's returned (idx, path, size, mtime, hash16) records into the index map.
def xal_insert_hash_batch(ents: XalVeclist, hmap: XalIdxvecmap) -> XalIdxvecmap:
    if (ents is None):
        return hmap
    else:
        e = head(ents)
        return xal_insert_hash_batch(tail(ents), map_put(hmap, al_at(e, 0), e))

# Collect results from all spawned hashing workers, preserving the lowest-index I/O error if any.
# !caps: !actors
def xal_recv_hash_batches(rem: int, hmap: XalIdxvecmap, best_idx: int, first_err):
    if (rem <= 0):
        return (hmap, first_err)
    else:
        res = (
            lambda __xar_m:
                (
                    (lambda idx, msg: [None, idx, msg])(__xar_m[1], __xar_m[2])
                    if (isinstance(__xar_m, list) and len(__xar_m) == 3 and al_equal(__xar_m[0], sym("err")) and True and True)
                    else (
                        (lambda items: [True, -1, items])(__xar_m[1])
                        if (isinstance(__xar_m, list) and len(__xar_m) == 2 and al_equal(__xar_m[0], sym("ok")) and True)
                        else None
                    )
                )
        )(recv())
        if al_truthy(al_at(res, 0)):
            return xal_recv_hash_batches(al_wrap((rem - 1)), xal_insert_hash_batch(al_at(res, 2), hmap), best_idx, first_err)
        else:
            eidx = al_at(res, 1)
            if ((best_idx < 0) or (eidx < best_idx)):
                return xal_recv_hash_batches(al_wrap((rem - 1)), hmap, eidx, al_at(res, 2))
            else:
                return xal_recv_hash_batches(al_wrap((rem - 1)), hmap, best_idx, first_err)

# Reconstruct the manifest-ordered fstats list from the index-keyed hash result map.
def xal_collect_ordered_fstats(hmap: XalIdxvecmap, i: int, n: int, acc: XalVeclist) -> XalVeclist:
    if (i >= n):
        return reverse(acc)
    else:
        return xal_collect_ordered_fstats(hmap, al_wrap((i + 1)), n, cons(hmap.get(i), acc))

# Stat, read, and SHA-256 hash manifest source files sequentially, retaining in-memory sources up to 4 MiB total.
# !caps: (!fs-ro !try)
def xal_hash_seq_fstats_srcs(paths: XalStrlist, idx: int, acc: XalVeclist, src_map, tot_sz: int):
    if (paths is None):
        return (reverse(acc), src_map, None)
    else:
        p = head(paths)
        st = xal_stat_quiet(p)
        if (not al_truthy(xal_reg_stat_p(st))):
            return (None, None, ("Source file not found or not a regular file: " + p))
        else:
            sz = head(st)
            mt = head(tail(st))
            src = xal_read_input(p)
            if (src is None):
                return (None, None, ("Cannot read source file: " + p))
            else:
                ntot = al_wrap((tot_sz + al_len(src)))
                nsmap = (map_put(src_map, idx, src) if ((not (src_map is None)) and (ntot <= 4194304)) else None)
                return xal_hash_seq_fstats_srcs(tail(paths), al_wrap((idx + 1)), cons([idx, p, sz, mt, xal_hash16(src)], acc), nsmap, ntot)

# Hash manifest sources sequentially reusing already-probed `(path . stat)` tuples (re-statting on any size change).
# local
# !caps: (!fs-ro !try)
def xal_hash_seq_fstats_pre(psts: list[Any], idx: int, acc: XalVeclist, src_map, tot_sz: int):
    if (psts is None):
        return (reverse(acc), src_map, None)
    else:
        ps = head(psts)
        p = head(ps)
        st0 = tail(ps)
        src = xal_read_input(p)
        if (src is None):
            return (None, None, ("Cannot read source file: " + p))
        else:
            st = (st0 if al_num_eq(al_len(src), head(st0)) else xal_stat_quiet(p))
            if (not al_truthy(xal_reg_stat_p(st))):
                return (None, None, ("Cannot stat source file: " + p))
            else:
                sz = head(st)
                mt = head(tail(st))
                ntot = al_wrap((tot_sz + al_len(src)))
                nsmap = (map_put(src_map, idx, src) if ((not (src_map is None)) and (ntot <= 4194304)) else None)
                return xal_hash_seq_fstats_pre(tail(psts), al_wrap((idx + 1)), cons([idx, p, sz, mt, xal_hash16(src)], acc), nsmap, ntot)

# Collect `(path . stat)` tuples while total size stays below `remaining`; returns reversed list or nil when exceeded/missing.
# local
# !caps: (!fs-ro !try)
def xal_source_work_collect(paths: XalStrlist, remaining: int, acc):
    if (paths is None):
        return reverse(acc)
    else:
        p = head(paths)
        st = xal_stat_quiet(p)
        if ((not al_truthy(xal_reg_stat_p(st))) or (head(st) >= remaining)):
            return None
        else:
            return xal_source_work_collect(tail(paths), al_wrap((remaining - head(st))), cons(cons(p, st), acc))

# Keep low-volume sources in RAM to avoid reading and hashing them again after a plan miss.
# !caps: (!fs-ro !actors !try)
def xal_hash_all_sources_with_srcs(paths: XalStrlist, workers: int):
    n = xal_list_len(paths)
    if ((workers <= 1) or (n < 16)):
        return xal_hash_seq_fstats_srcs(paths, 0, None, {}, 0)
    elif (n <= 64):
        psts = xal_source_work_collect(paths, 1048576, None)
        if (not (psts is None)):
            return xal_hash_seq_fstats_pre(psts, 0, None, {}, 0)
        else:
            nw = xal_min2(workers, n)
            bvec = xal_split_batches_loop(paths, 0, nw, xal_make_nil_vec_loop(nw, None))
            xal_spawn_hash_batches(bvec, 0, nw, self())
            hmap, err = xal_recv_hash_batches(nw, {}, -1, None)
            if al_truthy(err):
                return (None, None, err)
            else:
                return (xal_collect_ordered_fstats(hmap, 0, n, None), None, None)
    else:
        nw = xal_min2(workers, n)
        bvec = xal_split_batches_loop(paths, 0, nw, xal_make_nil_vec_loop(nw, None))
        xal_spawn_hash_batches(bvec, 0, nw, self())
        hmap, err = xal_recv_hash_batches(nw, {}, -1, None)
        if al_truthy(err):
            return (None, None, err)
        else:
            return (xal_collect_ordered_fstats(hmap, 0, n, None), None, None)

# 8a2. Parallel Signature Scanning (workers read their own file path, zero main-heap src garbage!)
# Re-read a source file under xa-try and verify its SHA-256 still matches the pre-hashed expected digest (TOCTOU guard).
# !caps: (!fs-ro !try)
def xal_read_matching_source(path: str, expected: str):
    source = xal_read_input(path)
    if (al_truthy(source) and al_equal(xal_hash16(source), expected)):
        return source
    else:
        return None

# Re-read a source file without !try and verify its SHA-256 matches the expected digest (TOCTOU guard).
# !caps: !fs-ro
def xal_read_matching_source_notry(path: str, expected: str):
    source = xal_read_input_notry(path)
    if (al_truthy(source) and al_equal(xal_hash16(source), expected)):
        return source
    else:
        return None

# Verify a job's source file has not changed (or reuse pre-verified src-map entry) and run the signature scanner.
# !caps: (!fs-ro !try)
def xal_scan_matching_source_with(job, src_map):
    cached = (src_map.get(al_at(job, 0)) if al_truthy(src_map) else None)
    source = (cached if al_truthy(cached) else xal_read_matching_source(al_at(job, 1), al_at(job, 4)))
    if (source is None):
        return None
    else:
        return xal_scan_summary(source, al_at(job, 2), al_at(job, 3), al_at(job, 4))

# Verify a job's source file has not changed and run the signature scanner to build its XSG8 summary.
# !caps: (!fs-ro !try)
def xal_scan_matching_source(job: list[Any]):
    return xal_scan_matching_source_with(job, None)

# Actor worker loop receiving signature-scan jobs and replying with scanned summaries until nil shutdown.
# !caps: (!fs-ro !actors !try)
def xal_scan_worker_loop(parent: Pid):
    cont = (
        lambda __xar_m:
            (
                None
                if (__xar_m is None)
                else (lambda job: (send(parent, [sym("ok"), self(), al_at(job, 0), xal_scan_matching_source(job)]), True)[-1])(__xar_m)
            )
    )(recv())
    if al_truthy(cont):
        return xal_scan_worker_loop(parent)
    else:
        return None

# Coordinator loop feeding signature-scan misses to workers and collecting indexed scan results.
# !caps: !actors
def xal_scan_pool_loop(rem_jobs: XalVeclist, pending: int, res_map: dict[int, Any]) -> dict[int, Any]:
    if (pending <= 0):
        return res_map
    else:
        msg = (
            lambda __xar_m:
                (
                    (lambda wpid, idx, sum_2: [wpid, idx, sum_2])(__xar_m[1], __xar_m[2], __xar_m[3])
                    if (isinstance(__xar_m, list) and len(__xar_m) == 4 and al_equal(__xar_m[0], sym("ok")) and True and True and True)
                    else None
                )
        )(recv())
        wpid = al_at(msg, 0)
        idx = al_at(msg, 1)
        sum_2 = al_at(msg, 2)
        nmap = map_put(res_map, idx, sum_2)
        if (rem_jobs is None):
            send(wpid, None)
            return xal_scan_pool_loop(None, al_wrap((pending - 1)), nmap)
        else:
            send(wpid, head(rem_jobs))
            return xal_scan_pool_loop(tail(rem_jobs), pending, nmap)

# Scan signature-cache misses sequentially, reusing in-memory src-map entries when available.
# !caps: (!fs-ro !try)
def xal_run_scan_seq_with(misses: XalVeclist, src_map, acc: dict[int, Any]) -> dict[int, Any]:
    if (misses is None):
        return acc
    else:
        job = head(misses)
        sum_2 = xal_scan_matching_source_with(job, src_map)
        return xal_run_scan_seq_with(tail(misses), src_map, map_put(acc, al_at(job, 0), sum_2))

# Spawn n actor workers for parallel Lisp signature scanning.
# !caps: (!fs-ro !actors !try)
def xal_spawn_scan_workers(parent: Pid, n: int, acc: list[Pid]) -> list[Pid]:
    if (n <= 0):
        return acc
    else:
        return xal_spawn_scan_workers(parent, al_wrap((n - 1)), cons(spawn(xal_scan_worker_loop, [parent]), acc))

# Scan all signature-cache misses sequentially (when src-map is available or small) or via an LPT-sorted actor pool.
# !caps: (!fs-ro !actors !try)
def xal_run_scan_misses_with(misses: XalVeclist, workers: int, src_map) -> dict[int, Any]:
    if (misses is None):
        return {}
    elif ((not (src_map is None)) or (workers <= 1) or (tail(misses) is None)):
        return xal_run_scan_seq_with(misses, src_map, {})
    else:
        sorted = xal_sort_vdesc(misses, 2)
        nw = xal_min2(workers, xal_list_len(sorted))
        pids = xal_spawn_scan_workers(self(), nw, None)
        rem, pend = xal_dispatch_init(pids, sorted, 0)
        return xal_scan_pool_loop(rem, pend, {})

# 8b. Parallel XAO Compilation (sys-exec -> parse XAO1 -> encode XAO7 -> atomic write)
# Return the last maxn bytes of compiler stdout/stderr for concise error diagnostics.
def xal_tail_str(s: str, maxn: int) -> str:
    n = al_len(s)
    if (n <= maxn):
        return s
    else:
        return al_sub(s, al_wrap((n - maxn)), n)

# Map an XAO1 text compiler entrypoint name to its direct binary XAO7 counterpart.
def xal_xao6_entry_name(fn: str):
    if al_equal(fn, "xa-compile-xao-a64"):
        return "xa-compile-xao7-a64"
    elif al_equal(fn, "xa-compile-xao-air-x64"):
        return "xa-compile-xao7-air-x64"
    elif al_equal(fn, "xa-compile-xao-a64-xme"):
        return "xa-compile-xao7-a64-xme"
    elif al_equal(fn, "xa-compile-xao-air-x64-xme"):
        return "xa-compile-xao7-air-x64-xme"
    elif al_equal(fn, "xa-compile-stdlib-xao-a64"):
        return "xa-compile-stdlib-xao7-a64"
    elif al_equal(fn, "xa-compile-stdlib-xao-air-x64"):
        return "xa-compile-stdlib-xao7-air-x64"
    elif al_equal(fn, "xa-compile-rt-xao-a64"):
        return "xa-compile-rt-xao7-a64"
    elif al_equal(fn, "xa-compile-rt-xao-air-x64"):
        return "xa-compile-rt-xao7-air-x64"
    elif al_equal(fn, "xa-compile-rt-acr-xao-air-x64"):
        return "xa-compile-rt-acr-xao7-air-x64"
    else:
        return None

# Return whether a compiler argv token consumes the following argument as its value.
# local
def xal_xao6_val_flag_p(a: str) -> bool:
    return (
        al_equal(a, "--arg") or
        (
            al_equal(a, "--args") or
            (
                al_equal(a, "--int-arg") or
                (
                    al_equal(a, "--file-arg") or
                    (
                        al_equal(a, "--file-arg2") or
                        (
                            al_equal(a, "--aln-file-arg") or
                            (
                                al_equal(a, "--aln-manifest") or
                                (
                                    al_equal(a, "--out") or
                                    (
                                        al_equal(a, "--out-elf") or
                                        (
                                            al_equal(a, "--out-elf-hex") or
                                            (
                                                al_equal(a, "--out-elf-raw") or
                                                (
                                                    al_equal(a, "--jit-aln") or
                                                    (
                                                        al_equal(a, "--gc-size") or
                                                        (al_equal(a, "--gc-thresh") or (al_equal(a, "-s") or al_equal(a, "--bench")))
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

# Scan compiler argv tokens after argv[0] for `--call <fn>` and rewrite `<fn>` to its direct XAO7 entrypoint.
# local
def xal_xao6_cmd_loop(args: XalStrlist, rev_pfx: XalStrlist) -> XalStrlist:
    if (args is None):
        return None
    else:
        a = head(args)
        rest = tail(args)
        if al_equal(a, "--"):
            return None
        elif (al_equal(a, "--call") and pairp(rest)):
            x6 = xal_xao6_entry_name(head(rest))
            if al_truthy(x6):
                return append(reverse(rev_pfx), cons("--call", cons(x6, tail(rest))))
            else:
                return None
        elif (al_truthy(xal_xao6_val_flag_p(a)) and pairp(rest)):
            return xal_xao6_cmd_loop(tail(rest), cons(head(rest), cons(a, rev_pfx)))
        else:
            return xal_xao6_cmd_loop(rest, cons(a, rev_pfx))

# Rewrite a compiler argv list to try the direct binary XAO7 entrypoint when available.
def xal_xao6_cmd(cmd: XalStrlist) -> XalStrlist:
    if (pairp(cmd) is None):
        return None
    else:
        tail_2 = xal_xao6_cmd_loop(tail(cmd), None)
        if al_truthy(tail_2):
            return cons(head(cmd), tail_2)
        else:
            return None

# Detect an 'Unknown exported/--call function' error indicating an older compiler lacking direct XAO7 entrypoints.
def xal_xao6_missing_err_p(out_s: str, err_s: str) -> bool:
    return (
        al_bool((string_find(err_s, "Unknown exported function", 0) >= 0)) or
        (
            al_bool((string_find(out_s, "Unknown exported function", 0) >= 0)) or
            (
                al_bool((string_find(err_s, "Unknown --call function", 0) >= 0)) or
                al_bool((string_find(out_s, "Unknown --call function", 0) >= 0))
            )
        )
    )

# Execute the compiler to emit an object file, preferring direct XAO7 with automatic fallback to XAO1.
# `dd` lists the compiler flags passed after `--` (`--verify-ir`, `--fp-contract=fast`).
# !caps: (!io !fs !exec)
def xal_compile_one_xao_exec(cmd: XalStrlist, tmp_xao1: str, dd: XalStrlist):
    tail_2 = append(["--raw", "--out", tmp_xao1], (None if (dd is None) else cons("--", dd)))
    x6_cmd = xal_xao6_cmd(cmd)
    if (x6_cmd is None):
        return sys_exec(append(cmd, tail_2), "")
    else:
        r6 = sys_exec(append(x6_cmd, tail_2), "")
        rc6 = head(r6)
        if al_num_eq(rc6, 0):
            return r6
        elif al_truthy(xal_xao6_missing_err_p(head(tail(r6)), nth(2, r6))):
            sys_unlink(tmp_xao1)
            return sys_exec(append(cmd, tail_2), "")
        else:
            return r6

# Invoke the compiler into a temp file, convert XAO1 to XAO7 if needed, and atomically write an HMAC-signed .xao2.
# !caps: (!io !fs !exec)
def xal_compile_one_xao_nt(cmd: XalStrlist, out_xao2: str, label: str, cache_dir: str, tag: str, key: str, ts: str):
    return xal_compile_one_xao_mode(cmd, out_xao2, label, cache_dir, tag, key, ts, None)

# Compile and authenticate a cache object under the job's explicit compiler flags `dd` (passed after `--`).
# local
# !caps: (!io !fs !exec)
def xal_compile_one_xao_mode(cmd: XalStrlist, out_xao2: str, label: str, cache_dir: str, tag: str, key: str, ts: str, dd: XalStrlist):
    tmp_xao1 = xal_path_join(cache_dir, (".tmp_x1_" + tag + "_" + ts + ".xao"))
    res = xal_compile_one_xao_exec(cmd, tmp_xao1, dd)
    rc = head(res)
    out_s = head(tail(res))
    err_s = nth(2, res)
    if (not al_num_eq(rc, 0)):
        sys_unlink(tmp_xao1)
        return bytes_concat(
            [
                "Compiler failed for ",
                label,
                " (rc=",
                str(rc),
                "):\nstdout: ",
                xal_tail_str(out_s, 800),
                "\nstderr: ",
                xal_tail_str(err_s, 800)
            ]
        )
    else:
        st = sys_stat(tmp_xao1)
        if ((st is None) or (head(st) <= 0)):
            sys_unlink(tmp_xao1)
            return ("Compiler produced empty .xao for " + label)
        else:
            raw = read_file(tmp_xao1)
            if (((al_len(raw) >= 92) and al_truthy(string_eq_at(raw, 0, "XAO7"))) or
                al_truthy(xal_t18c_xao8_p(raw))):
                xal_decode_xao2(raw)
                if (al_truthy(sys_rename(tmp_xao1, out_xao2)) and
                    al_truthy(xal_atomic_write_ts(
                        hmac_sha256(key, xal_mac_msg(out_xao2, raw)),
                        xal_mac_path(out_xao2),
                        384,
                        (tag + "m"),
                        ts
                    ))):
                    return None
                else:
                    sys_unlink(tmp_xao1)
                    return ("Failed writing XAO2 for " + label)
            else:
                sys_unlink(tmp_xao1)
                obj, perr = xal_parse_xao1(raw)
                if al_truthy(perr):
                    return ("Failed parsing XAO1 for " + label + ": " + perr)
                else:
                    x2 = xal_encode_xao2(obj)
                    if al_truthy(xal_atomic_write_auth_ts(key, x2, out_xao2, 420, tag, ts)):
                        return None
                    else:
                        return ("Failed writing XAO2 for " + label)

# Compile job vec (7 slots): #(kind arg1 arg2 arg3 arg4 out-xao2 sort-size)
# Execute an 'iface' job: TOCTOU-verify source, run xa-xao-iface (or, when slot 3 carries phase-2 sibling
# `(xif-meta ...)` items, xa-xao-iface-with), and atomically write an HMAC-signed .xif file.
# !caps: (!io !fs !exec)
def xal_exec_iface_job_nt(job: list[Any], ts: str):
    comp = al_at(job, 1)
    src_path = al_at(job, 2)
    items = al_at(job, 3)
    meta = al_at(job, 4)
    out = al_at(job, 5)
    cdir = al_at(meta, 0)
    idx = al_at(meta, 1)
    orig_path = al_vec_get_or(meta, 3, src_path)
    source = xal_read_matching_source_notry(src_path, al_at(meta, 2))
    suffix = ("i" + str(idx) + "_" + ts + ".aln")
    src_tmp = xal_path_join(cdir, (".tmp_isrc_" + suffix))
    itm_tmp = xal_path_join(cdir, (".tmp_iitm_" + suffix))
    out_tmp = xal_path_join(cdir, (".tmp_xif_" + suffix))
    if (source is None):
        return ("Source changed during XAO build: " + orig_path)
    else:
        bytes_write_file(source, src_tmp, 420)
        if al_truthy(items):
            bytes_write_file(items, itm_tmp, 420)
        argv = (
            [
                comp,
                "--call",
                xal_xme_call_fn("xa-xao-iface-with", src_path),
                "--aln-file-arg",
                src_tmp,
                "--aln-file-arg",
                itm_tmp,
                "--raw",
                "--out",
                out_tmp
            ]
            if al_truthy(items)
            else [
                comp,
                "--call",
                xal_xme_call_fn("xa-xao-iface", src_path),
                "--aln-file-arg",
                src_tmp,
                "--raw",
                "--out",
                out_tmp
            ]
        )
        res = sys_exec(argv, "")
        rc = head(res)
        sys_unlink(src_tmp)
        if al_truthy(items):
            sys_unlink(itm_tmp)
        if (not al_num_eq(rc, 0)):
            sys_unlink(out_tmp)
            return bytes_concat(
                [
                    "Compiler failed for ",
                    orig_path,
                    " (interface, rc=",
                    str(rc),
                    "):\nstdout: ",
                    xal_tail_str(head(tail(res)), 800),
                    "\nstderr: ",
                    xal_tail_str(nth(2, res), 800)
                ]
            )
        else:
            st = sys_stat(out_tmp)
            if ((st is None) or (head(st) <= 0)):
                sys_unlink(out_tmp)
                return ("Compiler produced empty interface for " + orig_path)
            else:
                txt = read_file(out_tmp)
                sys_unlink(out_tmp)
                _rec, perr = xal_xif_parse(txt)
                if al_truthy(perr):
                    return ("Compiler produced malformed interface for " + orig_path + ": " + perr)
                elif al_truthy(xal_atomic_write_auth_ts(al_at(job, 7), txt, out, 420, ("xif" + str(idx)), ts)):
                    return None
                else:
                    return ("Failed writing interface for " + orig_path)

# Execute an 'mexp' job: verify source and HMAC-authenticated macro prelude, run xa-xao-expand-unit, and cache .xme.
# !caps: (!io !fs !exec)
def xal_exec_mexp_job_nt(job: list[Any], ts: str):
    comp = al_at(job, 1)
    src_path = al_at(job, 2)
    pre_path = al_at(job, 3)
    meta = al_at(job, 4)
    out = al_at(job, 5)
    secret = al_at(job, 7)
    cdir = al_at(meta, 0)
    idx = al_at(meta, 1)
    src_h16 = al_at(meta, 2)
    src_sha = al_at(meta, 3)
    pre_sha = al_at(meta, 4)
    comp_key = al_at(meta, 5)
    source = xal_read_matching_source_notry(src_path, src_h16)
    pre_src = xal_read_authentic_notry(secret, pre_path)
    suffix = ("m" + str(idx) + "_" + ts + ".aln")
    src_tmp = xal_path_join(cdir, (".tmp_msrc_" + suffix))
    pre_tmp = xal_path_join(cdir, (".tmp_mpre_" + suffix))
    out_tmp = xal_path_join(cdir, (".tmp_xme_" + suffix))
    if ((source is None) or (not al_equal(xal_sha256_hex(source), src_sha))):
        return ("Source changed during XAO build: " + src_path)
    elif ((pre_src is None) or
        (not al_equal(xal_sha256_multi_hex([comp_key, "xmac2", pre_src]), pre_sha))):
        return ("Macro prelude authentication failed: " + pre_path)
    else:
        bytes_write_file(source, src_tmp, 420)
        bytes_write_file(pre_src, pre_tmp, 420)
        res = sys_exec(
            [
                comp,
                "--call",
                "xa-xao-expand-unit-xme",
                "--aln-file-arg",
                src_tmp,
                "--aln-file-arg",
                pre_tmp,
                "--arg",
                str(idx),
                "--raw",
                "--out",
                out_tmp
            ],
            ""
        )
        rc = head(res)
        sys_unlink(src_tmp)
        sys_unlink(pre_tmp)
        if (not al_num_eq(rc, 0)):
            sys_unlink(out_tmp)
            return bytes_concat(
                [
                    "Compiler failed for ",
                    src_path,
                    " (macro expansion, rc=",
                    str(rc),
                    "):\nstdout: ",
                    xal_tail_str(head(tail(res)), 800),
                    "\nstderr: ",
                    xal_tail_str(nth(2, res), 800)
                ]
            )
        else:
            st = sys_stat(out_tmp)
            if ((st is None) or (head(st) < 0)):
                sys_unlink(out_tmp)
                return ("Compiler produced no macro expansion output for " + src_path)
            else:
                txt = ("" if al_num_eq(head(st), 0) else read_file(out_tmp))
                sys_unlink(out_tmp)
                if ((xal_parse_xme_meta(txt) is None) or (not al_eq(al_at(try_parse_lisp(txt), 0), sym("ok")))):
                    return ("Compiler produced malformed macro expansion for " + src_path)
                elif al_truthy(xal_atomic_write_auth_ts(secret, txt, out, 420, ("xme" + str(idx)), ts)):
                    return None
                else:
                    return ("Failed writing macro expansion for " + src_path)

# Encode verification and float contraction in the compiler build mode used by both cache keys and worker jobs; the
# `+fp-contract=fast` suffix mirrors the compiler's xa-xao-fp-contract-key and is absent for the default (off).
def xal_compiler_build_mode(tc_mode: str, verify_ir: bool, fpc: str) -> str:
    m = ((tc_mode + "+verify-ir") if al_truthy(verify_ir) else tc_mode)
    if al_equal(fpc, "fast"):
        return (m + "+fp-contract=fast")
    else:
        return m

# Append `+a64-lse` or `+no-a64-lse` onto a compiler build mode when an AArch64 LSE override is active.
def xal_compiler_build_mode_lse(mode: str, lse: str) -> str:
    if al_equal(lse, "on"):
        return (mode + "+a64-lse")
    elif al_equal(lse, "off"):
        return (mode + "+no-a64-lse")
    else:
        return mode

# Append `+a64-dotprod` or `+no-a64-dotprod` onto a compiler build mode when an AArch64 dotprod override is active.
def xal_compiler_build_mode_dp(mode: str, dp: str) -> str:
    if al_equal(dp, "on"):
        return (mode + "+a64-dotprod")
    elif al_equal(dp, "off"):
        return (mode + "+no-a64-dotprod")
    else:
        return mode

# Detect the verification suffix in an internally constructed compiler build mode.
def xal_verify_ir_mode_p(mode: str) -> bool:
    return al_bool((string_find(mode, "+verify-ir", 0) >= 0))

# Recover the typecheck mode (the text before the first `+` suffix) from an internally constructed build mode.
# local
def xal_build_tc_mode(mode: str) -> str:
    i = string_find(mode, "+", 0)
    if (i < 0):
        return mode
    else:
        return al_sub(mode, 0, i)

# Compiler flags after `--` that a user-unit or stdlib job of build mode `mode` forwards (`--verify-ir`, `--fp-contract=fast`, `-O2`, `--acr`/`--acr-coop`).
# local
def xal_build_dd_flags(mode: str) -> XalStrlist:
    return xal_build_dd_flags_ext(mode)

# Execute a base (_runtime/_stdlib) or user-unit XAO compilation job with TOCTOU-checked temp inputs.
# !caps: (!io !fs !exec)
def xal_exec_compile_job_xao_nt(job: list[Any], ts: str):
    kind = al_at(job, 0)
    comp = al_at(job, 1)
    out_xao2 = al_at(job, 5)
    if al_eq(kind, sym("base")):
        call_fn = al_at(job, 2)
        label = al_at(job, 3)
        cdir = al_at(job, 4)
        bmode = al_vec_get_or(job, 8, None)
        dd = (xal_build_dd_flags_ext(bmode) if stringp(bmode) else (["--verify-ir"] if al_truthy(bmode) else None))
        return xal_compile_one_xao_mode([comp, "--call", call_fn], out_xao2, label, cdir, label, al_at(job, 7), ts, dd)
    else:
        src_path = al_at(job, 2)
        obj_id = al_at(job, 3)
        meta = al_at(job, 4)
        stem = al_at(meta, 0)
        ext_b = al_at(meta, 1)
        cdir = al_at(meta, 2)
        idx = al_at(meta, 3)
        orig_path = al_vec_get_or(meta, 5, src_path)
        mode_tag = al_vec_get_or(meta, 6, None)
        mode = al_vec_get_or(meta, 7, "")
        tc_mode = xal_build_tc_mode(mode)
        call_fn = xal_xme_call_fn(
            ("xa-compile-xao-a64" if (al_eq(mode_tag, True) or al_equal(mode_tag, "aarch64-linux")) else "xa-compile-xao-air-x64"),
            src_path
        )
        source = xal_read_matching_source_notry(src_path, al_at(meta, 4))
        tag = ("u" + str(idx))
        suffix = (tag + "_" + ts + "_" + obj_id + stem + ".aln")
        ext_tmp = xal_path_join(cdir, (".tmp_ext_" + suffix))
        src_tmp = xal_path_join(cdir, (".tmp_source_" + suffix))
        tc_argv = ([
            comp,
            "--call",
            call_fn,
            "--strict-types",
            "--aln-file-arg",
            src_tmp,
            "--arg",
            obj_id,
            "--aln-file-arg",
            ext_tmp
        ] if al_equal(tc_mode, "strict") else ([
            comp,
            "--call",
            call_fn,
            "--no-typecheck",
            "--aln-file-arg",
            src_tmp,
            "--arg",
            obj_id,
            "--aln-file-arg",
            ext_tmp
        ] if al_equal(tc_mode, "notc") else [comp, "--call", call_fn, "--aln-file-arg", src_tmp, "--arg", obj_id, "--aln-file-arg", ext_tmp]))
        if (source is None):
            return ("Source changed during XAO build: " + orig_path)
        else:
            bytes_write_file(ext_b, ext_tmp, 420)
            bytes_write_file(source, src_tmp, 420)
            err = xal_compile_one_xao_mode(tc_argv, out_xao2, (stem + " (" + orig_path + ")"), cdir, tag, al_at(job, 7), ts, xal_build_dd_flags(mode))
            sys_unlink(ext_tmp)
            sys_unlink(src_tmp)
            return err

# Unlink any leftover temporary data or .mac sidecar files from an aborted atomic cache write.
# !caps: !fs
def xal_cleanup_atomic_tmps(out_path: str, tag: str, ts: str):
    dir = xal_path_dirname(out_path)
    base = xal_path_basename(out_path)
    mpath = xal_mac_path(out_path)
    mdir = xal_path_dirname(mpath)
    mbase = xal_path_basename(mpath)
    sys_unlink(xal_path_join(dir, (".tmp_" + tag + "_" + ts + "_" + base)))
    sys_unlink(xal_path_join(mdir, (".tmp_" + tag + "m_" + ts + "_" + mbase)))
    return None

# Clean up all temporary input/output/atomic files created by a failed or aborted compile/iface/mexp job.
# !caps: !fs
def xal_cleanup_job_tmps(job: list[Any], ts: str):
    kind = al_at(job, 0)
    out = al_at(job, 5)
    if al_eq(kind, sym("iface")):
        meta = al_at(job, 4)
        cdir = al_at(meta, 0)
        idx = al_at(meta, 1)
        suffix = ("i" + str(idx) + "_" + ts + ".aln")
        sys_unlink(xal_path_join(cdir, (".tmp_isrc_" + suffix)))
        sys_unlink(xal_path_join(cdir, (".tmp_iitm_" + suffix)))
        sys_unlink(xal_path_join(cdir, (".tmp_xif_" + suffix)))
        return xal_cleanup_atomic_tmps(out, ("xif" + str(idx)), ts)
    elif al_eq(kind, sym("mexp")):
        meta = al_at(job, 4)
        cdir = al_at(meta, 0)
        idx = al_at(meta, 1)
        suffix = ("m" + str(idx) + "_" + ts + ".aln")
        sys_unlink(xal_path_join(cdir, (".tmp_msrc_" + suffix)))
        sys_unlink(xal_path_join(cdir, (".tmp_mpre_" + suffix)))
        sys_unlink(xal_path_join(cdir, (".tmp_xme_" + suffix)))
        return xal_cleanup_atomic_tmps(out, ("xme" + str(idx)), ts)
    elif al_eq(kind, sym("upre")):
        return xal_cleanup_upre_tmps(job, ts)
    elif al_eq(kind, sym("base")):
        label = al_at(job, 3)
        cdir = al_at(job, 4)
        sys_unlink(xal_path_join(cdir, (".tmp_x1_" + label + "_" + ts + ".xao")))
        return xal_cleanup_atomic_tmps(out, label, ts)
    else:
        obj_id = al_at(job, 3)
        meta = al_at(job, 4)
        stem = al_at(meta, 0)
        cdir = al_at(meta, 2)
        idx = al_at(meta, 3)
        tag = ("u" + str(idx))
        suffix = (tag + "_" + ts + "_" + obj_id + stem + ".aln")
        sys_unlink(xal_path_join(cdir, (".tmp_ext_" + suffix)))
        sys_unlink(xal_path_join(cdir, (".tmp_source_" + suffix)))
        sys_unlink(xal_path_join(cdir, (".tmp_x1_" + tag + "_" + ts + ".xao")))
        return xal_cleanup_atomic_tmps(out, tag, ts)

# Dispatch a tagged compile job ('iface, 'mexp, 'upre, 'base, or 'user) without !try.
# !caps: (!io !fs !exec)
def xal_exec_compile_job_nt(job: list[Any], ts: str):
    if al_eq(al_at(job, 0), sym("iface")):
        return xal_exec_iface_job_nt(job, ts)
    elif al_eq(al_at(job, 0), sym("mexp")):
        return xal_exec_mexp_job_nt(job, ts)
    elif al_eq(al_at(job, 0), sym("upre")):
        return xal_exec_upre_job_nt(job, ts)
    else:
        return xal_exec_compile_job_xao_nt(job, ts)

# Run a compile job under xa-try, cleaning up all temporary files if an exception occurs.
# !caps: (!io !fs !exec !try)
def xal_exec_compile_job(job: list[Any]):
    ts = str(sys_time_ns())
    tr = xa_try((lambda : xal_exec_compile_job_nt(job, ts)))
    if al_eq(al_at(tr, 0), sym("ok")):
        return al_at(tr, 1)
    else:
        xal_cleanup_job_tmps(job, ts)
        return al_at(tr, 1)

# Tag each compile job with its manifest-order index and size for LPT scheduling with deterministic error reporting.
def xal_tag_comp_jobs(jobs: XalVeclist, idx: int, acc: XalVeclist) -> XalVeclist:
    if (jobs is None):
        return reverse(acc)
    else:
        j = head(jobs)
        return xal_tag_comp_jobs(tail(jobs), al_wrap((idx + 1)), cons([idx, j, al_at(j, 6)], acc))

# Extract the lowest-index queued job strictly before `limit`, dropping all queued jobs at or after `limit`.
def xal_comp_take_earliest(xs: XalVeclist, limit: int, best, rest_rev: XalVeclist) -> tuple[list[Any] | None, XalVeclist]:
    if (xs is None):
        return cons(best, reverse(rest_rev))
    else:
        it = head(xs)
        idx = al_at(it, 0)
        if (idx >= limit):
            return xal_comp_take_earliest(tail(xs), limit, best, rest_rev)
        elif ((best is None) or (idx < al_at(best, 0))):
            return xal_comp_take_earliest(tail(xs), limit, it, (rest_rev if (best is None) else cons(best, rest_rev)))
        else:
            return xal_comp_take_earliest(tail(xs), limit, best, cons(it, rest_rev))

# Actor worker loop executing indexed compile/iface/mexp jobs under xa-try and reporting ok/err with job index until nil shutdown.
# !caps: (!io !fs !exec !actors !try)
def xal_comp_worker_loop(parent: Pid):
    cont = (
        lambda __xar_m:
            (
                None
                if (__xar_m is None)
                else (lambda item: (
                    lambda idx:
                        (
                            lambda job:
                                (
                                    lambda ts:
                                        (
                                            lambda tr:
                                                (
                                                    lambda err:
                                                        ((
                                                            send(parent, [sym("err"), self(), idx, err])
                                                            if al_truthy(err)
                                                            else send(parent, [sym("ok"), self(), idx])
                                                        ), True)[-1]
                                                )((
                                                        al_at(tr, 1)
                                                        if al_eq(al_at(tr, 0), sym("ok"))
                                                        else (xal_cleanup_job_tmps(job, ts), al_at(tr, 1))[-1]
                                                    ))
                                        )(xa_try((lambda : xal_exec_compile_job_nt(job, ts))))
                                )(str(sys_time_ns()))
                        )(al_at(item, 1))
                )(al_at(item, 0)))(__xar_m)
            )
    )(recv())
    if al_truthy(cont):
        return xal_comp_worker_loop(parent)
    else:
        return None

# Coordinator loop feeding indexed compile jobs to workers and reporting the lowest-index failing job deterministically.
# !caps: !actors
def xal_comp_pool_loop(rem_jobs: XalVeclist, pending: int, best_idx: int, best_err):
    if (pending <= 0):
        return best_err
    else:
        msg = (
            lambda __xar_m:
                (
                    (lambda wpid, idx, err: [wpid, idx, err])(__xar_m[1], __xar_m[2], __xar_m[3])
                    if (isinstance(__xar_m, list) and len(__xar_m) == 4 and al_equal(__xar_m[0], sym("err")) and True and True and True)
                    else (
                        (lambda wpid, idx: [wpid, idx, None])(__xar_m[1], __xar_m[2])
                        if (isinstance(__xar_m, list) and len(__xar_m) == 3 and al_equal(__xar_m[0], sym("ok")) and True and True)
                        else None
                    )
                )
        )(recv())
        wpid = al_at(msg, 0)
        idx = al_at(msg, 1)
        err = al_at(msg, 2)
        better = (al_bool((not (err is None))) and (al_bool((best_idx < 0)) or al_bool((idx < best_idx))))
        nbest_idx = (idx if al_truthy(better) else best_idx)
        nbest_err = (err if al_truthy(better) else best_err)
        if ((rem_jobs is None) or al_num_eq(nbest_idx, 0)):
            send(wpid, None)
            return xal_comp_pool_loop(None, al_wrap((pending - 1)), nbest_idx, nbest_err)
        elif (nbest_idx < 0):
            send(wpid, head(rem_jobs))
            return xal_comp_pool_loop(tail(rem_jobs), pending, nbest_idx, nbest_err)
        else:
            pick = xal_comp_take_earliest(rem_jobs, nbest_idx, None, None)
            nxt = head(pick)
            nrem = tail(pick)
            if (nxt is None):
                send(wpid, None)
                return xal_comp_pool_loop(None, al_wrap((pending - 1)), nbest_idx, nbest_err)
            else:
                send(wpid, nxt)
                return xal_comp_pool_loop(nrem, pending, nbest_idx, nbest_err)

# Execute compile jobs sequentially, stopping on the first error.
# !caps: (!io !fs !exec !try)
def xal_run_compile_seq(jobs: XalVeclist):
    if (jobs is None):
        return None
    else:
        err = xal_exec_compile_job(head(jobs))
        if al_truthy(err):
            return err
        else:
            return xal_run_compile_seq(tail(jobs))

# Spawn n actor workers for parallel XAO/interface/macro-expansion compilation.
# !caps: (!io !fs !exec !actors !try)
def xal_spawn_comp_workers(parent: Pid, n: int, acc: list[Pid]) -> list[Pid]:
    if (n <= 0):
        return acc
    else:
        return xal_spawn_comp_workers(parent, al_wrap((n - 1)), cons(spawn(xal_comp_worker_loop, [parent]), acc))

# Run compile jobs sequentially or across an LPT-sorted multicore actor pool, reporting the lowest-index error deterministically.
# !caps: (!io !fs !exec !actors !try)
def xal_run_compile_jobs(jobs: XalVeclist, workers: int):
    if (jobs is None):
        return None
    elif ((workers <= 1) or (tail(jobs) is None)):
        return xal_run_compile_seq(jobs)
    else:
        sorted = xal_sort_vdesc(xal_tag_comp_jobs(jobs, 0, None), 2)
        nw = xal_min2(workers, xal_list_len(sorted))
        pids = xal_spawn_comp_workers(self(), nw, None)
        rem, pend = xal_dispatch_init(pids, sorted, 0)
        return xal_comp_pool_loop(rem, pend, -1, None)

# 8c. Fast Zero-Copy Direct XAO2 Loading (O(1) per file, zero actor msg copy overhead!)
# Decode cached objects in manifest order, reusing authenticated bytes from a plan-hit list or an incremental path->bytes map.
# !caps: (!fs-ro !try)
def xal_load_xao2_seq_map(key: str, paths: XalStrlist, verified_raws: XalStrlist, raws_map, acc: XalVeclist):
    if (paths is None):
        return (reverse(acc), None)
    else:
        p = head(paths)
        raw = (head(verified_raws) if al_truthy(verified_raws) else (raws_map.get(p) if al_truthy(raws_map) else None))
        obj, err = (xal_decode_xao2_safe(raw) if al_truthy(raw) else xal_load_xao2_file(key, p))
        if al_truthy(err):
            return (None, err)
        else:
            return xal_load_xao2_seq_map(key, tail(paths), (tail(verified_raws) if al_truthy(verified_raws) else None), raws_map, cons(obj, acc))

# Manifest-level content-verified plan key: hashes comp-key + every (path, src-hash16)
# Return the default x86-64 binary plan cache filename (_plan_v2.bin).
def xal_plan_file_name() -> str:
    return "_plan_v2.bin"

# Return the default x86-64 binary signature cache filename (_sigs_v8.bin).
def xal_sig_file_name() -> str:
    return "_sigs_v8.bin"

# Return the target-qualified binary plan cache filename so x86-64 and AArch64 caches stay isolated.
def xal_plan_file_name_for(target) -> str:
    if ((target is None) or al_equal(target, "x86_64-linux")):
        return "_plan_v2.bin"
    else:
        return ("_plan_v2_" + target + ".bin")

# Return the target-qualified binary signature cache filename for the active target architecture.
def xal_sig_file_name_for(target) -> str:
    if ((target is None) or al_equal(target, "x86_64-linux")):
        return "_sigs_v8.bin"
    else:
        return ("_sigs_v8_" + target + ".bin")

# Single source of truth for the .xao2 cache format version; bump whenever cached object metadata changes
# meaning (CAP_CHECKED bit 9 !ffi and bit 16 did), so every pre-existing cached object and plan misses instead of being reused.
def xal_cache_format_ver() -> str:
    return "private-xao-v9"

# Derive the compiler coherence key by SHA-256 hashing the format tag, target, and SHA-256 of compiler binary bytes (zero 16 MiB copy).
def xal_compiler_cache_key(target: str, comp_bytes: str) -> str:
    return xal_hash16_multi([xal_cache_format_ver(), target, sha256(comp_bytes)])

# Derive the compiler coherence key with optional typecheck mode isolation (`""`, `"strict"`, `"notc"`).
def xal_compiler_cache_key_tc(target: str, tc_mode: str, comp_bytes: str) -> str:
    if ((tc_mode is None) or al_equal(tc_mode, "")):
        return xal_compiler_cache_key(target, comp_bytes)
    else:
        return xal_hash16_multi([xal_cache_format_ver(), target, ("tc:" + tc_mode), sha256(comp_bytes)])

# Accumulate (path, src-hash16) pairs from fstats into a multi-part manifest content hash.
def xal_manifest_key_loop(fstats: XalVeclist, acc: XalStrlist) -> str:
    if (fstats is None):
        return xal_hash16_multi(reverse(acc))
    else:
        fs = head(fstats)
        return xal_manifest_key_loop(tail(fstats), cons(al_at(fs, 4), cons(al_at(fs, 1), acc)))

# Compute the XPL2 manifest-level cache key over the scanner version, compiler key, and every source path and content hash.
def xal_manifest_key(comp_key: str, fstats: XalVeclist) -> str:
    return xal_manifest_key_loop(fstats, ["xpl2", xal_sig_scanner_ver(), comp_key])

# Binary Plan Cache (_plan_v2.bin, magic "XPL2")
# Atomically write and HMAC-sign the XPL2 manifest plan cache (_plan_v2*.bin).
# !caps: (!io !fs)
def xal_save_plan(key: str, plan_path: str, mkey: str, include_stdlib: bool, all_x2_paths: XalStrlist) -> bool:
    hdr = [
        bytes_u32(xal_list_len(all_x2_paths)),
        bytes_u32((1 if al_truthy(include_stdlib) else 0)),
        mkey,
        "XPL2"
    ]
    blob = xal_pack_syms_loop(all_x2_paths, hdr)
    return xal_atomic_write_auth(key, blob, plan_path, 420, "plan")

# Check whether a decoded cache path string contains an embedded NUL byte.
def xal_has_nul_p(s: str, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_num_eq(al_at(s, i), 0):
        return True
    else:
        return xal_has_nul_p(s, al_wrap((i + 1)), n)

# Compare a segment by length and bytes so validation never copies the path.
# local
def xal_bad_plan_segment_p(s: str, start: int, end: int) -> bool:
    width = al_wrap((end - start))
    return (
        al_bool(al_num_eq(width, 0)) or
        (
            al_bool((width <= 2)) and
            (
                al_bool(al_num_eq(al_at(s, start), 46)) and
                (al_bool(al_num_eq(width, 1)) or al_bool(al_num_eq(al_at(s, al_wrap((start + 1))), 46)))
            )
        )
    )

# Reject empty, '.', or '..' path segments by jumping from separator to separator.
# local
def xal_bad_rel_segs_p(s: str, n: int, start: int) -> bool:
    slash = bytes_find_byte(s, start, 47)
    if (slash < 0):
        return xal_bad_plan_segment_p(s, start, n)
    else:
        return al_or(
            xal_bad_plan_segment_p(s, start, slash),
            lambda: xal_bad_rel_segs_p(s, n, al_wrap((slash + 1)))
        )

# Validate plan paths without building a prefix or copying the basename out of the packed path.
# local
def xal_valid_plan_path_p(p: str, cache_dir: str) -> bool:
    pn = al_len(p)
    cn = al_len(cache_dir)
    if (al_num_eq(pn, 0) or (bytes_find_byte(p, 0, 0) >= 0)):
        return None
    elif (al_num_eq(cn, 0) or al_equal(cache_dir, ".")):
        return al_bool((not al_truthy(xal_bad_rel_segs_p(p, pn, 0))))
    else:
        start = (cn if al_num_eq(al_at(cache_dir, al_wrap((cn - 1))), 47) else al_wrap((cn + 1)))
        return (
            (
                (
                    al_bool(al_num_eq(al_at(p, al_wrap((start - 1))), 47)) and
                    (
                        al_bool((bytes_find_byte(p, start, 47) < 0)) and
                        al_bool((not al_truthy(xal_bad_plan_segment_p(p, start, pn))))
                    )
                )
                if al_truthy(string_eq_at(p, 0, cache_dir))
                else None
            )
            if (start < pn)
            else None
        )

# Decode and validate each object path, rejecting plans copied outside their original cache directory.
# Stat only while estimating parallel work; the authenticated reader handles absence on either path.
# local
# !caps: (!fs-ro !try)
def xal_dec_plan_paths(buf: str, pos: int, n: int, rem: int, cache_dir: str, acc: XalStrlist, bytes_left: int):
    if (rem <= 0):
        if al_num_eq(pos, n):
            return (reverse(acc), True, al_bool(al_num_eq(bytes_left, 0)))
        else:
            return (None, None, None)
    elif (pos >= n):
        return (None, None, None)
    else:
        p, np = xal_read_str_at(buf, pos)
        if (not al_truthy(xal_valid_plan_path_p(p, cache_dir))):
            return (None, None, None)
        elif al_num_eq(bytes_left, 0):
            return xal_dec_plan_paths(buf, np, n, al_wrap((rem - 1)), cache_dir, cons(p, acc), 0)
        else:
            st = xal_stat_quiet(p)
            if (st is None):
                return (None, None, None)
            else:
                size = head(st)
                left = (0 if (size >= bytes_left) else al_wrap((bytes_left - size)))
                return xal_dec_plan_paths(buf, np, n, al_wrap((rem - 1)), cache_dir, cons(p, acc), left)

# Validate an authenticated _plan_v2.bin header and decode its object paths: (values ok inc-std paths parallel-work).
# A manifest-key mismatch or rejected path is a quiet miss (ok nil); a malformed header or count raises an error.
# local
# !caps: (!fs-ro !try)
def xal_plan_paths(buf: str, mkey: str, cache_dir: str, workers: int):
    if (al_len(buf) < 76):
        raise RuntimeError("Truncated _plan_v2.bin header")
    elif (not al_truthy(string_eq_at(buf, 0, "XPL2"))):
        raise RuntimeError("Invalid _plan_v2.bin header")
    elif (not al_truthy(string_eq_at(buf, 4, mkey))):
        return (None, None, None, None)
    else:
        inc_std = al_bool((not al_num_eq(xal_read_u32_at(buf, 68), 0)))
        cnt = xal_read_u32_at(buf, 72)
        if ((cnt < 0) or (cnt > 1000000)):
            raise RuntimeError("Invalid _plan_v2.bin entry count")
        else:
            paths, ok, parallel_work = xal_dec_plan_paths(buf, 76, al_len(buf), cnt, cache_dir, None, (4194304 if ((workers > 1) and (cnt >= 16)) else 0))
            return (ok, inc_std, paths, parallel_work)

# Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification in parallel.
# !caps: (!fs-ro !actors !try)
def xal_try_load_plan_par(key, plan_path, mkey, cache_dir, workers):
    buf = xal_read_authentic(key, plan_path)
    if (buf is None):
        return (None, None, None, None)
    else:
        ok, inc_std, paths, parallel_work = xal_plan_paths(buf, mkey, cache_dir, workers)
        if (not al_truthy(ok)):
            return (None, None, None, None)
        else:
            raws, authentic = xal_read_plan_objects_par(key, paths, workers, parallel_work)
            if al_truthy(authentic):
                return (True, inc_std, paths, raws)
            else:
                return (None, None, None, None)

# Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification.
# !caps: (!fs-ro !try)
def xal_try_load_plan(key: str, plan_path: str, mkey: str, cache_dir: str):
    buf = xal_read_authentic(key, plan_path)
    if (buf is None):
        return (None, None, None, None)
    else:
        ok, inc_std, paths, _parallel_work = xal_plan_paths(buf, mkey, cache_dir, 1)
        if (not al_truthy(ok)):
            return (None, None, None, None)
        else:
            raws, authentic = xal_read_plan_objects(key, paths, None)
            if al_truthy(authentic):
                return (True, inc_std, paths, raws)
            else:
                return (None, None, None, None)

# Stage 1 helper: check precomputed (idx, read-path, sz, mt, h16) against sig cache keyed by orig-path
def xal_prep_sources(orig_paths: XalStrlist, fstats: XalVeclist, sig_cache: XalVecmap, hashes_rev: XalStrlist, sizes_rev: XalIntlist, hits_map: XalIdxvecmap, misses_rev: XalVeclist) -> list[Any]:
    if (fstats is None):
        return [reverse(hashes_rev), reverse(sizes_rev), hits_map, reverse(misses_rev)]
    else:
        orig_p = head(orig_paths)
        fs = head(fstats)
        idx = al_at(fs, 0)
        read_p = al_at(fs, 1)
        sz = al_at(fs, 2)
        mt = al_at(fs, 3)
        h16 = al_at(fs, 4)
        sig_h16 = xal_sig_entry_hash(h16)
        ent = sig_cache.get(orig_p)
        if (al_truthy(ent) and
            al_equal(al_at(ent, 0), sz) and
            al_equal(al_at(ent, 1), mt) and
            al_equal(al_at(ent, 2), sig_h16)):
            return xal_prep_sources(tail(orig_paths), tail(fstats), sig_cache, cons(h16, hashes_rev), cons(sz, sizes_rev), map_put(hits_map, idx, ent), misses_rev)
        else:
            return xal_prep_sources(tail(orig_paths), tail(fstats), sig_cache, cons(h16, hashes_rev), cons(sz, sizes_rev), hits_map, cons([idx, read_p, sz, mt, h16, orig_p], misses_rev))

# Split manifest sources into signature-cache hits and scan misses using size, mtime, and SHA-256 hash16.
def xal_prep_all_sources(orig_paths: XalStrlist, fstats: XalVeclist, sig_cache: XalVecmap):
    r = xal_prep_sources(orig_paths, fstats, sig_cache, None, None, {}, None)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Combine signature-cache hits and newly scanned summaries in manifest order, updating the sig cache and stdlib flag.
def xal_merge_summaries(paths: XalStrlist, idx: int, hit_map: XalIdxvecmap, miss_map: dict[int, Any], sig_cache: XalVecmap, sums_rev: XalVeclist, has_std: bool) -> list[Any]:
    if (paths is None):
        return [reverse(sums_rev), sig_cache, has_std]
    else:
        p = head(paths)
        h = hit_map.get(idx)
        sum_2 = (h if al_truthy(h) else miss_map.get(idx))
        ncache = (sig_cache if al_truthy(h) else map_put(sig_cache, p, sum_2))
        nhstd = (has_std if al_truthy(has_std) else al_at(sum_2, 3))
        return xal_merge_summaries(tail(paths), al_wrap((idx + 1)), hit_map, miss_map, ncache, cons(sum_2, sums_rev), nhstd)

# Merge all unit signature summaries and detect whether any user file defines xa-std-parse-lisp.
def xal_merge_all_summaries(paths: XalStrlist, hit_map: XalIdxvecmap, miss_map: dict[int, Any], sig_cache: XalVecmap):
    r = xal_merge_summaries(paths, 0, hit_map, miss_map, sig_cache, None, None)
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2))

# Return the first source path whose parallel signature scan failed (e.g., source modified mid-build), or nil.
def xal_first_missing_scan(jobs: XalVeclist, scans: dict[int, Any]):
    if (jobs is None):
        return None
    else:
        job = head(jobs)
        if al_truthy(scans.get(al_at(job, 0))):
            return xal_first_missing_scan(tail(jobs), scans)
        else:
            return al_vec_get_or(job, 5, al_at(job, 1))

# Advance past one packed EXPORT closure or cstring field (either local u32 offset or length-prefixed symbol).
def xal_skip_exp_field(ebin: str, pos: int) -> int:
    off = xal_read_u32_at(ebin, pos)
    if al_num_eq(off, 4294967295):
        slen = xal_read_u32_at(ebin, al_wrap((pos + 4)))
        xal_check_range(ebin, al_wrap((pos + 8)), slen, "export field")
        return al_wrap((pos + al_wrap((8 + slen))))
    else:
        return al_wrap((pos + 4))

# Seed the global function-arity map from the compiled _stdlib .xao2 object's packed EXPORT table.
def xal_seed_stdlib_sigs(ebin: str, pos: int, n: int, gmap: XalUniqintmap) -> XalUniqintmap:
    if (pos >= n):
        return gmap
    else:
        fn, p1 = xal_read_str_at(ebin, pos)
        p2 = xal_skip_exp_field(ebin, p1)
        p3 = xal_skip_exp_field(ebin, p2)
        ar = xal_u32_to_i32(xal_read_u32_at(ebin, p3))
        return xal_seed_stdlib_sigs(ebin, al_wrap((p3 + 4)), n, map_put(gmap, string_downcase(fn), ar))

# Merge one unit's ordered public definitions into global arity, uniqueness, and capability maps (last-def-wins).
def xal_merge_top_ord_bin(tbin: str, pos: int, n: int, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap):
    if (pos >= n):
        return (gmap, umap, cmap)
    else:
        nm, p1 = xal_read_str_at(tbin, pos)
        ar = xal_u32_to_i32(xal_read_u32_at(tbin, p1))
        return xal_merge_top_ord_bin(tbin, al_wrap((p1 + 4)), n, map_put(gmap, nm, ar), (map_del(umap, nm) if (nm in umap) else umap), xal_t18c_del_bor((map_del(cmap, nm) if (nm in cmap) else cmap), nm))

# Fold every unit's packed public definitions, !unique masks, and capability masks into the global signature maps. A
# unit's Wave-T18 borrow masks ride in the capability map under the reserved `" ?b <name>"` keys (no symbol starts
# with a space), so the extern channel needs no fourth map.
def xal_merge_all_sigs_loop(sums: XalVeclist, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap):
    if (sums is None):
        return (gmap, umap, cmap)
    else:
        sum_2 = head(sums)
        tbin = al_at(sum_2, 4)
        ubin = al_at(sum_2, 8)
        cpbin = al_at(sum_2, 9)
        gm1, um1, cm1 = xal_merge_top_ord_bin(tbin, 0, al_len(tbin), gmap, umap, cmap)
        um2 = (um1 if al_num_eq(al_len(ubin), 0) else xal_unpack_u64_map_loop(ubin, 0, al_len(ubin), um1))
        __th_1 = (cm1 if al_num_eq(al_len(cpbin), 0) else xal_unpack_u64_map_loop(cpbin, 0, al_len(cpbin), cm1))
        __th_2 = xal_t18c_merge_bor(xal_t18c_sum_bor(sum_2), __th_1)
        return xal_merge_all_sigs_loop(tail(sums), gm1, um2, __th_2)

# Build the merged cross-unit global arity, uniqueness, and capability maps from all unit summaries.
def xal_merge_all_sigs(sums: XalVeclist, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap):
    return xal_merge_all_sigs_loop(sums, gmap, umap, cmap)

# Encode an extern signature entry as arity, (arity . umask), (arity umask . cmask) or, with a Wave-T18 borrow mask,
# (arity umask cmask . bmask) depending on nonzero masks.
def xal_ext_sig_val(sym_2: str, ar: int, umap: XalIntmap, cmap: XalIntmap):
    um = (lambda u: (u if (u > 0) else 0))(al_map_get_or(umap, sym_2, 0))
    cm = (lambda c: (c if (c > 0) else 0))(al_map_get_or(cmap, sym_2, 0))
    bm = xal_t18c_bor_of(cmap, sym_2)
    if (bm > 0):
        return cons(ar, cons(um, cons(cm, bm)))
    elif (cm > 0):
        return cons(ar, cons(um, cm))
    elif (um > 0):
        return cons(ar, um)
    else:
        return ar

# Resolve a unit's external candidate symbols against global signature maps into an externs alist.
def xal_collect_externs_bin(cbin: str, pos: int, n: int, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap, acc: list[XalStranypair]) -> list[XalStranypair]:
    if (pos >= n):
        return acc
    else:
        sym_2, npos = xal_read_str_at(cbin, pos)
        v = gmap.get(sym_2)
        if al_truthy(v):
            return xal_collect_externs_bin(cbin, npos, n, gmap, umap, cmap, cons(cons(sym_2, xal_ext_sig_val(sym_2, v, umap, cmap)), acc))
        else:
            return xal_collect_externs_bin(cbin, npos, n, gmap, umap, cmap, acc)

# Check whether any manifest unit declares external (import ...) dependencies.
def xal_any_imports_p(sums: XalVeclist) -> bool:
    if (sums is None):
        return None
    elif (al_len(al_at(head(sums), 6)) > 0):
        return True
    else:
        return xal_any_imports_p(tail(sums))

# Index '<module>/<fn>' global definitions by module prefix (supporting hierarchical modules a/b/fn) for fast import extern expansion.
def xal_build_mod_sig_map_loop(keys: XalStrlist, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap, msm: dict[str, list[XalStranypair]]) -> dict[str, list[XalStranypair]]:
    if (keys is None):
        return msm
    else:
        k = head(keys)
        sl = xal_xif_last_slash(k, 0, al_len(k), -1)
        if (sl <= 0):
            return xal_build_mod_sig_map_loop(tail(keys), gmap, umap, cmap, msm)
        else:
            mname = al_sub(k, 0, sl)
            ent = cons(k, xal_ext_sig_val(k, al_map_get_or(gmap, k, 0), umap, cmap))
            cur = al_map_get_or(msm, mname, None)
            return xal_build_mod_sig_map_loop(tail(keys), gmap, umap, cmap, map_put(msm, mname, cons(ent, cur)))

# Build the module->signatures index when at least one unit uses (import ...).
def xal_build_mod_sig_map(sums: XalVeclist, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap) -> dict[str, list[XalStranypair]]:
    if al_truthy(xal_any_imports_p(sums)):
        return xal_build_mod_sig_map_loop(map_keys(gmap), gmap, umap, cmap, {})
    else:
        return {}

# Build a set of a unit's own public definition names so imported module signatures never shadow self definitions.
def xal_collect_tbin_set(tbin: str, pos: int, n: int, acc: XalUniqstrset) -> XalUniqstrset:
    if (pos >= n):
        return acc
    else:
        nm, p1 = xal_read_str_at(tbin, pos)
        return xal_collect_tbin_set(tbin, al_wrap((p1 + 4)), n, map_put(acc, nm, True))

# Resolve a unit's candidate symbol references into a deduplicated externs HAMT map.
def xal_collect_externs_map(cbin: str, pos: int, n: int, gmap: XalIntmap, umap: XalIntmap, cmap: XalIntmap, acc: XalUniqanymap) -> XalUniqanymap:
    if (pos >= n):
        return acc
    else:
        sym_2, npos = xal_read_str_at(cbin, pos)
        v = gmap.get(sym_2)
        if al_truthy(v):
            return xal_collect_externs_map(cbin, npos, n, gmap, umap, cmap, map_put(acc, sym_2, xal_ext_sig_val(sym_2, v, umap, cmap)))
        else:
            return xal_collect_externs_map(cbin, npos, n, gmap, umap, cmap, acc)

# Add an imported module's exported signatures to a unit's externs map, skipping names defined by the unit itself.
def xal_add_mod_sigs(ents: list[XalStranypair], self_sigs: XalStrset, acc: XalUniqanymap) -> XalUniqanymap:
    if (ents is None):
        return acc
    else:
        e = head(ents)
        k = head(e)
        if (k in self_sigs):
            return xal_add_mod_sigs(tail(ents), self_sigs, acc)
        else:
            return xal_add_mod_sigs(tail(ents), self_sigs, map_put(acc, k, tail(e)))

# Expand all (import <mod>) declarations in a unit into its externs map.
def xal_collect_import_externs(ibin: str, pos: int, n: int, mod_sig_map: dict[str, list[XalStranypair]], self_sigs: XalStrset, acc: XalUniqanymap) -> XalUniqanymap:
    if (pos >= n):
        return acc
    else:
        imp_mod, npos = xal_read_str_at(ibin, pos)
        ents = al_map_get_or(mod_sig_map, imp_mod, None)
        return xal_collect_import_externs(ibin, npos, n, mod_sig_map, self_sigs, xal_add_mod_sigs(ents, self_sigs, acc))

# Convert a HAMT map into an association list over the given key list.
def xal_map_to_alist[K, V](keys: list[K], mp: dict[K, V], acc: list[tuple[K, V]]) -> list[tuple[K, V]]:
    if (keys is None):
        return acc
    else:
        key = head(keys)
        return xal_map_to_alist(tail(keys), mp, cons(cons(key, mp.get(key)), acc))

# The compiler itself derives each module's interface (`xa-xao-iface`, run once
# per distinct source+compiler and cached as an authenticated xif_<key>.xif
# file). Line protocol: "XIF1" / "T trig..." / "M <meta>" / "S <name> <ar> <stub>".
# A dependent module receives (xif-meta ..)/(xif-sig ..) items for exactly the
# sibling names it references; they are part of its object cache key, so a
# changed interface recompiles precisely the dependents that use it.
# Find the offset of the next LF byte or end-of-text in an XIF1 interface buffer.
def xal_xif_line_end(text: str, pos: int, n: int) -> int:
    nl = string_find(text, "\n", pos)
    if (nl < 0):
        return n
    else:
        return nl

# Split an XIF1 'T' trigger line on ASCII spaces and unescape each token, failing closed on malformed escapes.
def xal_xif_split_sp(s: str, i: int, n: int, start: int, acc: XalStrlist):
    if (i >= n):
        if (start < n):
            u = xal_unesc_slice(s, start, n)
            if (u is None):
                return (None, "Malformed interface trigger line")
            else:
                return (reverse(cons(u, acc)), None)
        else:
            return (reverse(acc), None)
    elif al_num_eq(al_at(s, i), 32):
        if (start < i):
            u = xal_unesc_slice(s, start, i)
            if (u is None):
                return (None, "Malformed interface trigger line")
            else:
                return xal_xif_split_sp(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(u, acc))
        else:
            return xal_xif_split_sp(s, al_wrap((i + 1)), n, al_wrap((i + 1)), acc)
    else:
        return xal_xif_split_sp(s, al_wrap((i + 1)), n, start, acc)

# Reverse single-line XIF1 payload escapes (\\, \n, \r) on s[a,b), returning nil on malformed escapes or raw CR/LF.
def xal_xif_unesc_line_loop(s: str, i: int, b: int, start: int, acc: XalStrlist):
    if (i >= b):
        return bytes_concat(reverse(cons(al_sub(s, start, b), acc)))
    elif (al_num_eq(al_at(s, i), 10) or al_num_eq(al_at(s, i), 13)):
        return None
    elif (not al_num_eq(al_at(s, i), 92)):
        return xal_xif_unesc_line_loop(s, al_wrap((i + 1)), b, start, acc)
    elif (al_wrap((i + 1)) >= b):
        return None
    else:
        c = al_at(s, al_wrap((i + 1)))
        rep = ("\\" if al_num_eq(c, 92) else ("\n" if al_num_eq(c, 110) else ("\r" if al_num_eq(c, 114) else None)))
        if (rep is None):
            return None
        else:
            return xal_xif_unesc_line_loop(s, al_wrap((i + 2)), b, al_wrap((i + 2)), cons(rep, cons(al_sub(s, start, i), acc)))

# Decode an escaped XIF1 'M' or 'S' payload slice, returning nil if framing escapes are malformed.
def xal_xif_unesc_line(s: str, a: int, b: int):
    if (a >= b):
        return None
    else:
        return xal_xif_unesc_line_loop(s, a, b, a, None)

# Check that xs is a proper list of non-empty strings (for validating __xa_mod_meta export/nullary/macro lists).
def xal_xif_str_list_p(xs) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and stringp(head(xs)) and (al_len(head(xs)) > 0)):
        return xal_xif_str_list_p(tail(xs))
    else:
        return None

# Check that xs is a proper list of (non-empty-string . non-neg-int) pairs (for validating __xa_mod_meta type lists).
def xal_xif_typ_list_p(xs) -> bool:
    if (xs is None):
        return True
    elif pairp(xs):
        e = head(xs)
        if (pairp(e) and
            stringp(head(e)) and
            (al_len(head(e)) > 0) and
            numberp(tail(e)) and
            (tail(e) >= 0)):
            return xal_xif_typ_list_p(tail(xs))
        else:
            return None
    else:
        return None

# Check the parameter list of one Wave-T9C trait method: `(("<param>" <type>) ...)`, never dotted pairs, so a
# record stays readable by the one reader every tool shares.
def xal_xif_trait_params_p(ps) -> bool:
    if (ps is None):
        return True
    elif pairp(ps):
        p = head(ps)
        if (pairp(p) and
            al_truthy(xal_xif_proper_list_p(p)) and
            al_num_eq(xal_list_len(p), 2) and
            stringp(head(p)) and
            (al_len(head(p)) > 0)):
            return xal_xif_trait_params_p(tail(ps))
        else:
            return None
    else:
        return None

# Check the optional contract slot of a trait method: a non-empty proper list of `(requires e ...)` /
# `(ensures e ...)` / `(decreases e ...)` clauses, mirroring the compiler's `xa-tr-valid-ctrs-p`.
def xal_xif_trait_ctrs_p(cs) -> bool:
    if (cs is None):
        return True
    elif pairp(cs):
        c = head(cs)
        if (pairp(c) and
            al_truthy(xal_xif_proper_list_p(c)) and
            symbolp(head(c)) and
            (not (head(c) is None)) and
            pairp(tail(c)) and
            al_truthy((
                lambda h:
                    (al_equal(h, "requires") or (al_equal(h, "ensures") or al_equal(h, "decreases")))
            )(string_downcase(str(head(c)))))):
            return xal_xif_trait_ctrs_p(tail(cs))
        else:
            return None
    else:
        return None

# Check the method list of a __xa_trait_meta record: each entry is
# `("<Method>" (("<param>" <type>) ...) <ret> ("<eff>" ...) [((requires ...) (ensures ...) ...)] [<default-p>])`
# with a declared return type; the fifth slot carries the method's contracts to impls in sibling units and the
# optional Wave-T11 sixth slot marks a method the trait declares a default body for.
def xal_xif_trait_methods_p(ms) -> bool:
    if (ms is None):
        return True
    elif pairp(ms):
        m = head(ms)
        if (pairp(m) and
            al_truthy(xal_xif_proper_list_p(m)) and
            al_truthy(xal_xif_trait_method_shape_p(m)) and
            stringp(nth(0, m)) and
            (al_len(nth(0, m)) > 0) and
            al_truthy(xal_xif_trait_params_p(nth(1, m))) and
            (not (nth(2, m) is None)) and
            al_truthy(xal_xif_str_list_p(nth(3, m)))):
            return xal_xif_trait_methods_p(tail(ms))
        else:
            return None
    else:
        return None

# Check the slot count and optional tail slots of one trait method entry: 4 bare slots, a 5th carrying the
# method's contract clauses, or a Wave-T11 6th marking a method the trait declares a default body for (whose
# contract slot may be empty).
def xal_xif_trait_method_shape_p(m) -> bool:
    n = xal_list_len(m)
    if al_num_eq(n, 4):
        return True
    elif al_num_eq(n, 5):
        return (xal_xif_trait_ctrs_p(nth(4, m)) if pairp(nth(4, m)) else None)
    elif al_num_eq(n, 6):
        return (
            (al_bool((nth(5, m) is None)) or al_equal(nth(5, m), True))
            if al_truthy((
                True
                if (nth(4, m) is None)
                else (xal_xif_trait_ctrs_p(nth(4, m)) if pairp(nth(4, m)) else None)
            ))
            else None
        )
    else:
        return None

# Check the optional Wave-T11 supertrait slot of a __xa_trait_meta record: a proper list of non-empty lowercased
# trait names, so `(trait (Ord a) :super (Eq a) ...)` publishes the supertraits an impl of `Ord` also owes.
def xal_xif_trait_supers_p(ss) -> bool:
    if (ss is None):
        return True
    elif pairp(ss):
        if (stringp(head(ss)) and (al_len(head(ss)) > 0)):
            return xal_xif_trait_supers_p(tail(ss))
        else:
            return None
    else:
        return None

# Check the optional Wave-T11 constraint slot of a __xa_impl_meta record: a proper list of
# `("<tparam>" "<trait>" ...)` entries, the obligations a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`
# places on its type arguments.
def xal_xif_impl_constraints_p(cs) -> bool:
    if (cs is None):
        return True
    elif pairp(cs):
        c = head(cs)
        if (pairp(c) and
            al_truthy(xal_xif_proper_list_p(c)) and
            (xal_list_len(c) >= 2) and
            al_truthy(xal_xif_str_list_p(c))):
            return xal_xif_impl_constraints_p(tail(cs))
        else:
            return None
    else:
        return None

# Check the method list of a __xa_impl_meta record: each entry is `("<method>" "<mangled>")`, pairing a trait
# method with the impl helper name the shared mangling contract gives it.
def xal_xif_impl_methods_p(ms) -> bool:
    if (ms is None):
        return True
    elif pairp(ms):
        m = head(ms)
        if (pairp(m) and
            al_truthy(xal_xif_proper_list_p(m)) and
            al_num_eq(xal_list_len(m), 2) and
            stringp(nth(0, m)) and
            (al_len(nth(0, m)) > 0) and
            stringp(nth(1, m)) and
            (al_len(nth(1, m)) > 0)):
            return xal_xif_impl_methods_p(tail(ms))
        else:
            return None
    else:
        return None

# Validate that an unescaped XIF1 'M' payload parses as one well-formed __xa_struct_meta, __xa_data_meta, __xa_data_base, __xa_type_meta, __xa_mod_meta,
# Wave-T9C trait/impl, or Wave-T14 __xa_tgen_meta (`xal-tgen-valid-p`) / __xa_tgen_none / __xa_tgen_retry form.
# A __xa_type_meta record must carry its type-parameter list (effect parameters included, as "!e") in slot
# 3 with exactly `arity` entries, so a record with tparams and target swapped is rejected here rather than
# reaching the compiler's own interface validation.
def xal_xif_valid_meta_p(m: str) -> bool:
    r = try_parse_lisp(m)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return None
    else:
        fs = al_at(r, 1)
        return (
            (
                (
                    lambda f:
                        (
                            (
                                (
                                    (
                                        lambda h:
                                            ((
                                                (
                                                    (
                                                        (
                                                            (
                                                                (xal_xif_proper_list_p(nth(3, f)) if (nth(2, f) >= 0) else None)
                                                                if (not f64p(nth(2, f)))
                                                                else None
                                                            )
                                                            if numberp(nth(2, f))
                                                            else None
                                                        )
                                                        if (al_len(nth(1, f)) > 0)
                                                        else None
                                                    )
                                                    if stringp(nth(1, f))
                                                    else None
                                                )
                                                if (xal_list_len(f) >= 4)
                                                else None
                                            ) if al_equal(h, "__xa_struct_meta") else ((
                                                (
                                                    (
                                                        (
                                                            (xal_xif_proper_list_p(nth(3, f)) if (not f64p(nth(2, f))) else None)
                                                            if numberp(nth(2, f))
                                                            else None
                                                        )
                                                        if (al_len(nth(1, f)) > 0)
                                                        else None
                                                    )
                                                    if stringp(nth(1, f))
                                                    else None
                                                )
                                                if (xal_list_len(f) >= 4)
                                                else None
                                            ) if al_equal(h, "__xa_data_meta") else ((
                                                al_bool(al_num_eq(xal_list_len(f), 3)) and
                                                (
                                                    stringp(nth(1, f)) and
                                                    (
                                                        al_bool((al_len(nth(1, f)) > 0)) and
                                                        (
                                                            numberp(nth(2, f)) and
                                                            (
                                                                al_bool((not f64p(nth(2, f)))) and
                                                                (
                                                                    al_bool((nth(2, f) >= 1000)) and
                                                                    (al_bool((nth(2, f) < 6401000)) and al_bool(al_num_eq((al_wrap((nth(2, f) - 1000)) % 64), 0)))
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            ) if al_equal(h, "__xa_data_base") else ((
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        al_bool(al_num_eq(xal_list_len(nth(3, f)), nth(2, f)))
                                                                        if al_truthy(xal_xif_str_list_p(nth(3, f)))
                                                                        else None
                                                                    )
                                                                    if (nth(2, f) >= 0)
                                                                    else None
                                                                )
                                                                if (not f64p(nth(2, f)))
                                                                else None
                                                            )
                                                            if numberp(nth(2, f))
                                                            else None
                                                        )
                                                        if (al_len(nth(1, f)) > 0)
                                                        else None
                                                    )
                                                    if stringp(nth(1, f))
                                                    else None
                                                )
                                                if al_truthy((
                                                    True
                                                    if al_num_eq(xal_list_len(f), 5)
                                                    else (
                                                        (True if al_eq(nth(5, f), True) else xal_xif_ref_mark_p(nth(5, f)))
                                                        if al_num_eq(xal_list_len(f), 6)
                                                        else None
                                                    )
                                                ))
                                                else None
                                            ) if al_equal(h, "__xa_type_meta") else ((
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            True
                                                                                            if al_num_eq(xal_list_len(f), 5)
                                                                                            else (xal_xif_trait_supers_p(nth(5, f)) if al_truthy(xal_xif_proper_list_p(nth(5, f))) else None)
                                                                                        )
                                                                                        if al_truthy(xal_xif_trait_methods_p(nth(4, f)))
                                                                                        else None
                                                                                    )
                                                                                    if pairp(nth(4, f))
                                                                                    else None
                                                                                )
                                                                                if al_truthy(xal_xif_proper_list_p(nth(4, f)))
                                                                                else None
                                                                            )
                                                                            if (al_len(nth(3, f)) > 0)
                                                                            else None
                                                                        )
                                                                        if stringp(nth(3, f))
                                                                        else None
                                                                    )
                                                                    if (al_len(nth(2, f)) > 0)
                                                                    else None
                                                                )
                                                                if stringp(nth(2, f))
                                                                else None
                                                            )
                                                            if (al_len(nth(1, f)) > 0)
                                                            else None
                                                        )
                                                        if stringp(nth(1, f))
                                                        else None
                                                    )
                                                    if (xal_list_len(f) <= 6)
                                                    else None
                                                )
                                                if (xal_list_len(f) >= 5)
                                                else None
                                            ) if al_equal(h, "__xa_trait_meta") else ((
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    True
                                                                                    if al_num_eq(xal_list_len(f), 4)
                                                                                    else (xal_xif_impl_constraints_p(nth(4, f)) if al_truthy(xal_xif_proper_list_p(nth(4, f))) else None)
                                                                                )
                                                                                if al_truthy(xal_xif_impl_methods_p(nth(3, f)))
                                                                                else None
                                                                            )
                                                                            if pairp(nth(3, f))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xal_xif_proper_list_p(nth(3, f)))
                                                                        else None
                                                                    )
                                                                    if (al_len(nth(2, f)) > 0)
                                                                    else None
                                                                )
                                                                if stringp(nth(2, f))
                                                                else None
                                                            )
                                                            if (al_len(nth(1, f)) > 0)
                                                            else None
                                                        )
                                                        if stringp(nth(1, f))
                                                        else None
                                                    )
                                                    if (xal_list_len(f) <= 5)
                                                    else None
                                                )
                                                if (xal_list_len(f) >= 4)
                                                else None
                                            ) if al_equal(h, "__xa_impl_meta") else ((xal_tgen_valid_p(f) if al_truthy(string_eq_at(m, 0, "(__xa_tgen_meta ")) else None) if al_equal(h, "__xa_tgen_meta") else ((al_equal(m, "(__xa_tgen_retry)") and al_bool(al_num_eq(xal_list_len(f), 1))) if al_equal(h, "__xa_tgen_retry") else ((
                                                (
                                                    (
                                                        (stringp(nth(2, f)) and al_bool((al_len(nth(2, f)) > 0)))
                                                        if al_truthy(xal_tgen_name_p(nth(1, f)))
                                                        else None
                                                    )
                                                    if al_num_eq(xal_list_len(f), 3)
                                                    else None
                                                )
                                                if al_truthy(string_eq_at(m, 0, "(__xa_tgen_none "))
                                                else None
                                            ) if al_equal(h, "__xa_tgen_none") else ((al_bool(al_num_eq(xal_list_len(f), 2)) if al_truthy(xal_t18_feat_marker_p(m)) else None) if al_equal(h, "__xa_xif_feat") else ((
                                                (
                                                    (
                                                        (
                                                            (
                                                                (xal_xif_str_list_p(nth(5, f)) if al_truthy(xal_xif_str_list_p(nth(4, f))) else None)
                                                                if al_truthy(xal_xif_typ_list_p(nth(3, f)))
                                                                else None
                                                            )
                                                            if al_truthy(xal_xif_str_list_p(nth(2, f)))
                                                            else None
                                                        )
                                                        if (al_len(nth(1, f)) > 0)
                                                        else None
                                                    )
                                                    if stringp(nth(1, f))
                                                    else None
                                                )
                                                if al_num_eq(xal_list_len(f), 6)
                                                else None
                                            ) if al_equal(h, "__xa_mod_meta") else (xal_xif_valid_meta2_p(h, m, f) if al_truthy(xal_t15_member_p(h, ["__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat", "__xa_newtype_meta"])) else (xal_xu_valid_p(h, m, f) if al_truthy(xal_xu_head_p(h)) else (xa_xao_abi_entry_form_ok_p(f) if al_equal(h, "abi-entry") else None))))))))))))))
                                    )(string_downcase(str(head(f))))
                                    if symbolp(head(f))
                                    else None
                                )
                                if al_truthy(xal_xif_proper_list_p(f))
                                else None
                            )
                            if pairp(f)
                            else None
                        )
                )(head(fs))
                if (tail(fs) is None)
                else None
            )
            if pairp(fs)
            else None
        )

# Check that xs is a proper list of non-nil symbols (generic/effect-polymorphic def header params).
def xal_xif_sym_list_p(xs) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and symbolp(head(xs)) and (not (head(xs) is None))):
        return xal_xif_sym_list_p(tail(xs))
    else:
        return None

# Check one def header type-parameter entry: a bare `a`/`!e` symbol, a `(a Trait ...)` constraint, or a constraint with list effect args like `(Store a (!io !fs))`.
def xal_xif_hdr_tparam_p(x) -> bool:
    return (
        True
        if (symbolp(x) and (not (x is None)))
        else (
            (
                (
                    (
                        (xal_t18_hdr_entry_args_p(tail(x)) if (not (head(x) is None)) else None)
                        if symbolp(head(x))
                        else None
                    )
                    if pairp(tail(x))
                    else None
                )
                if al_truthy(xal_xif_proper_list_p(x))
                else None
            )
            if pairp(x)
            else None
        )
    )

# Check a def header's type-parameter list, accepting trait-constrained entries and Wave-T15/T18 `:where` tails beside plain tparams.
def xal_xif_hdr_tparam_list_p(xs) -> bool:
    if (xs is None):
        return True
    elif (pairp(xs) and
        symbolp(head(xs)) and
        (not (head(xs) is None)) and
        al_equal(string_downcase(str(head(xs))), ":where")):
        return xal_t15_where_p(tail(xs))
    elif (pairp(xs) and al_truthy(xal_xif_hdr_tparam_p(head(xs)))):
        return xal_xif_hdr_tparam_list_p(tail(xs))
    else:
        return None

# True for a refinement binder symbol, exactly as the compiler's `xa-ref-binder-sym-p`: not nil, `t`, `_`, a keyword,
# a `!` effect token or a module-qualified `a/b` name (the reserved `__xa_` space is rejected by the clean check).
# local
def xal_xif_binder_p(b) -> bool:
    return (
        (
            (
                (
                    lambda s:
                        (
                            al_bool((al_len(s) > 0)) and
                            (
                                al_bool((not al_num_eq(al_at(s, 0), 58))) and
                                (
                                    al_bool((not al_num_eq(al_at(s, 0), 33))) and
                                    (
                                        al_bool((not al_equal(s, "t"))) and
                                        (
                                            al_bool((not al_equal(s, "nil"))) and
                                            (al_bool((not al_equal(s, "_"))) and al_bool((string_find(s, "/", 0) < 0)))
                                        )
                                    )
                                )
                            )
                        )
                )(string_downcase(str(b)))
                if (not al_eq(b, True))
                else None
            )
            if (not (b is None))
            else None
        )
        if symbolp(b)
        else None
    )

# True when every element of `ps` is a call-shaped predicate `(head ...)` with a symbol head.
# local
def xal_xif_preds_p(ps) -> bool:
    if (ps is None):
        return True
    elif (pairp(ps) and pairp(head(ps)) and symbolp(head(head(ps))) and (not (head(head(ps)) is None))):
        return xal_xif_preds_p(tail(ps))
    else:
        return None

# True when every chain level is `(binder pred ...)` with at least one predicate.
# local
def xal_xif_levels_p(lvs) -> bool:
    if (lvs is None):
        return True
    elif (pairp(lvs) and
        pairp(head(lvs)) and
        al_truthy(xal_xif_binder_p(head(head(lvs)))) and
        pairp(tail(head(lvs))) and
        al_truthy(xal_xif_preds_p(tail(head(lvs))))):
        return xal_xif_levels_p(tail(lvs))
    else:
        return None

# Head of a container type node of a `(ctr T)` mark (`list`, `vec`, `vector`, `pvec`, `map`), or "".
# local
def xal_xif_ctr_head(x) -> str:
    if (pairp(x) and symbolp(head(x)) and (not (head(x) is None))):
        h = string_downcase(str(head(x)))
        n = xal_list_len(x)
        if (al_num_eq(n, 2) and
            (al_equal(h, "list") or al_equal(h, "vec") or al_equal(h, "vector") or al_equal(h, "pvec"))):
            return h
        elif (al_num_eq(n, 3) and
            (al_equal(h, "vec") or al_equal(h, "vector")) and
            (symbolp(nth(2, x)) or (numberp(nth(2, x)) and (not f64p(nth(2, x)))))):
            return h
        elif (al_num_eq(n, 3) and al_equal(h, "map")):
            return h
        else:
            return ""
    else:
        return ""

# True for a record type node `(record item ...)`.
# local
def xal_xif_rec_p(x) -> bool:
    return (pairp(x) and (symbolp(head(x)) and al_equal(string_downcase(str(head(x))), "record")))

# True for a nullable type node `(? T)`.
# local
def xal_xif_opt_p(x) -> bool:
    return (
        pairp(x) and
        (symbolp(head(x)) and (al_equal(str(head(x)), "?") and al_bool(al_num_eq(xal_list_len(x), 2))))
    )

# True for the top of a `(ctr T)` mark: a container, a nullable container or alias name `(? Name)`, or a record.
# local
def xal_xif_ctr_top_p(x) -> bool:
    t0 = (nth(1, x) if al_truthy(xal_xif_opt_p(x)) else x)
    return al_or(
        xal_xif_rec_p(t0),
        lambda: (
            True
            if (not al_equal(xal_xif_ctr_head(t0), ""))
            else (
                (symbolp(t0) and (al_bool((not (t0 is None))) and al_bool((not al_eq(t0, True)))))
                if al_truthy(xal_xif_opt_p(x))
                else None
            )
        )
    )

# Field types of a record's items `(:k T)` / `(:k :opt T)` pushed onto `stk`; `&open` and its row stay out.
# local
def xal_xif_rec_items(items: Any, stk: list[Any]) -> list[Any]:
    if (not pairp(items)):
        return stk
    elif (pairp(head(items)) and (xal_list_len(head(items)) >= 2)):
        return xal_xif_rec_items(tail(items), cons(head(reverse(head(items))), stk))
    else:
        return xal_xif_rec_items(tail(items), stk)

# Validates every type node of a `(ctr T)` mark: names, length indices, containers, `(? T)`, record forms, and
# inline refinement specs `(Base binder pred ...)` with a valid binder and call-shaped predicates.
# local
def xal_xif_ctr_types_p(stk: list[Any], n: int) -> bool:
    if (stk is None):
        return True
    elif (n > 4096):
        return None
    elif (symbolp(head(stk)) or (numberp(head(stk)) and (not f64p(head(stk))))):
        return xal_xif_ctr_types_p(tail(stk), al_wrap((n + 1)))
    elif (not (pairp(head(stk)) and al_truthy(xal_xif_proper_list_p(head(stk))))):
        return None
    elif (not al_equal(xal_xif_ctr_head(head(stk)), "")):
        return xal_xif_ctr_types_p(append(tail(head(stk)), tail(stk)), al_wrap((n + 1)))
    elif al_truthy(xal_xif_opt_p(head(stk))):
        return xal_xif_ctr_types_p(cons(nth(1, head(stk)), tail(stk)), al_wrap((n + 1)))
    elif al_truthy(xal_xif_rec_p(head(stk))):
        return xal_xif_ctr_types_p(xal_xif_rec_items(tail(head(stk)), tail(stk)), al_wrap((n + 1)))
    elif ((xal_list_len(head(stk)) >= 3) and
        symbolp(head(head(stk))) and
        al_truthy(xal_xif_binder_p(nth(1, head(stk)))) and
        al_truthy(xal_xif_preds_p(tail(tail(head(stk)))))):
        return xal_xif_ctr_types_p(tail(stk), al_wrap((n + 1)))
    else:
        return None

# Strict check of slot 5 of a `__xa_type_meta` record: `(refine (binder pred ...) ...)`, the base-first chain
# levels of a refined alias, or `(ctr T)`, the raw container, nullable container or record target of an alias that
# carries a refinement inside.
# local
def xal_xif_ref_mark_p(m) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            lambda h:
                                (xal_xif_levels_p(tail(m)) if al_equal(h, "refine") else ((
                                    (xal_xif_ctr_types_p([nth(1, m)], 0) if al_truthy(xal_xif_ctr_top_p(nth(1, m))) else None)
                                    if (tail(tail(m)) is None)
                                    else None
                                ) if al_equal(h, "ctr") else None))
                        )(string_downcase(str(head(m))))
                        if al_truthy(xal_t21a_clean_p([m], 0))
                        else None
                    )
                    if pairp(tail(m))
                    else None
                )
                if symbolp(head(m))
                else None
            )
            if al_truthy(xal_xif_proper_list_p(m))
            else None
        )
        if pairp(m)
        else None
    )

# Check that xs is a proper nil-terminated list (rejecting dotted tails on XIF1 stubs).
def xal_xif_proper_list_p(xs) -> bool:
    if (xs is None):
        return True
    elif pairp(xs):
        return xal_xif_proper_list_p(tail(xs))
    else:
        return None

# Count bound parameters in an XIF1 stub parameter list, excluding the `&rest` variadic marker.
def xal_xif_param_count(ps, acc: int) -> int:
    if (ps is None):
        return acc
    elif (symbolp(head(ps)) and
        (not (head(ps) is None)) and
        al_equal(string_downcase(str(head(ps))), "&rest")):
        return xal_xif_param_count(tail(ps), acc)
    else:
        return xal_xif_param_count(tail(ps), al_wrap((acc + 1)))

# Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name, with optional expected arity (`< 0` skips arity match).
def xal_xif_valid_stub_ar_p(name: str, ar: int, stub: str) -> bool:
    r = try_parse_lisp(stub)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return None
    else:
        fs = al_at(r, 1)
        return (
            (
                (
                    lambda f:
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    lambda hdr:
                                                                        (al_equal(string_downcase(str(hdr)), string_downcase(name)) if (symbolp(hdr) and (not (hdr is None))) else (al_equal(string_downcase(str(head(hdr))), string_downcase(name)) if (pairp(hdr) and
                                                                            symbolp(head(hdr)) and
                                                                            (not (head(hdr) is None)) and
                                                                            pairp(tail(hdr)) and
                                                                            al_truthy(xal_xif_hdr_tparam_list_p(tail(hdr)))) else None))
                                                                )(nth(1, f))
                                                                if ((ar < 0) or al_num_eq(xal_xif_param_count(nth(2, f), 0), ar))
                                                                else None
                                                            )
                                                            if al_truthy(xal_xif_records_ok_p(xal_xif_stub_param_types(nth(2, f), [tail(tail(tail(f)))]), 0))
                                                            else None
                                                        )
                                                        if al_truthy(xal_xif_proper_list_p(nth(2, f)))
                                                        else None
                                                    )
                                                    if pairp(tail(tail(tail(f))))
                                                    else None
                                                )
                                                if pairp(tail(tail(f)))
                                                else None
                                            )
                                            if pairp(tail(f))
                                            else None
                                        )
                                        if al_truthy((lambda h: (al_equal(h, "def") or al_equal(h, "defun")))(string_downcase(str(head(f)))))
                                        else None
                                    )
                                    if symbolp(head(f))
                                    else None
                                )
                                if al_truthy(xal_xif_proper_list_p(f))
                                else None
                            )
                            if pairp(f)
                            else None
                        )
                )(head(fs))
                if (tail(fs) is None)
                else None
            )
            if pairp(fs)
            else None
        )

# Wave-T15: every `(record ...)` / `(!record ...)` form inside a stub's parameter list and return spec must follow
# the record grammar (keyword keys, `(:k T)` or `(:k :opt T)`, no duplicate key, `&open [r]` last), so a hand-edited
# `(record (:k))` is rejected rather than accepted as a well-formed list. Explicit stack; bounded node count.
def xal_xif_records_ok_p(stk, n: int) -> bool:
    if (stk is None):
        return True
    elif (n > 100000):
        return None
    elif (not pairp(head(stk))):
        return xal_xif_records_ok_p(tail(stk), al_wrap((n + 1)))
    elif al_truthy(xal_xif_rec_head_p(head(head(stk)))):
        return (
            (
                xal_xif_records_ok_p(xal_xif_rec_push_types(tail(head(stk)), tail(stk)), al_wrap((n + 1)))
                if al_truthy(xal_t21_rec_fields_ok_p(tail(head(stk))))
                else None
            )
            if al_truthy(xal_xif_rec_items_ok_p(tail(head(stk)), None))
            else None
        )
    elif al_truthy(xal_t18_dyn_head_p(head(head(stk)))):
        return (
            xal_xif_records_ok_p(xal_t18_dyn_push_types(head(stk), tail(stk)), al_wrap((n + 1)))
            if al_truthy(xal_t18_dyn_type_p(head(stk)))
            else None
        )
    elif al_truthy(xal_t21_vec_form_p(head(stk))):
        return (
            xal_xif_records_ok_p(xal_t21_vec_push_types(head(stk), tail(stk)), al_wrap((n + 1)))
            if al_truthy(xal_t21_vec_type_ok_p(head(stk)))
            else None
        )
    else:
        return xal_xif_records_ok_p(xal_xif_push_elems(head(stk), tail(stk)), al_wrap((n + 1)))

# Pushes every element of list `xs` (and an improper tail atom) onto the walk stack `rem`.
def xal_xif_push_elems(xs, rem):
    if (xs is None):
        return rem
    elif (not pairp(xs)):
        return cons(xs, rem)
    else:
        return xal_xif_push_elems(tail(xs), cons(head(xs), rem))

# Type positions of a stub: each typed parameter's annotation (never a binder name, so a parameter called `record`
# is not read as a type), pushed in front of `acc` (the return spec and capability tail).
def xal_xif_stub_param_types(ps, acc):
    if (not pairp(ps)):
        return acc
    elif (pairp(head(ps)) and pairp(tail(head(ps)))):
        return xal_xif_stub_param_types(tail(ps), cons(tail(head(ps)), acc))
    else:
        return xal_xif_stub_param_types(tail(ps), acc)

# True for the `record` / `!record` type heads.
def xal_xif_rec_head_p(h) -> bool:
    return (
        symbolp(h) and
        (
            al_bool((not (h is None))) and
            (al_equal(string_downcase(str(h)), "record") or al_equal(string_downcase(str(h)), "!record"))
        )
    )

# True for a keyword record key symbol (`:k`, at least one byte after the colon).
def xal_xif_rec_kw_p(k) -> bool:
    return (
        symbolp(k) and
        (
            al_bool((not (k is None))) and
            (al_bool((al_len(str(k)) >= 2)) and al_bool(al_num_eq(al_at(str(k), 0), 58)))
        )
    )

